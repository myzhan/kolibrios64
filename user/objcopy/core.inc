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
object_zlib_byte:
        mov rax, qword[zlib_pos]
        cmp rax, qword[zlib_end]
        je objtool_LBB2_1
        push rbp
        mov rbp, rsp
        lea rcx, [rax + 1]
        mov qword[zlib_pos], rcx
        movzx eax, byte[rax]
        pop rbp
        ret
objtool_LBB2_1:
        push -1
        pop rax
        ret
        align 16
objtool_LCPI3_0:
        dd 4
        dd 0
        dd 0
        dd 1
objtool_LCPI3_1:
        db 16 dup 0
object_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 392
        mov dword[rbp - 128], esi
        mov r15d, 0
        test rdi, rdi
        je objtool_LBB3_32
        push -1
        pop r15
        push 1
        pop r14
        xor r12d, r12d
        lea rax, [arguments]
        lea rdx, [paths]
        xor esi, esi
objtool_LBB3_2:
        mov r10b, byte[rdi]
        test r10b, r10b
        je objtool_LBB3_23
        lea r8, [rax + rsi]
objtool_LBB3_4:
        cmp r10b, 9
        je objtool_LBB3_6
        movzx ecx, r10b
        cmp ecx, 32
        jne objtool_LBB3_7
objtool_LBB3_6:
        mov r10b, byte[rdi + 1]
        inc rdi
        jmp objtool_LBB3_4
objtool_LBB3_7:
        test ecx, ecx
        je objtool_LBB3_23
        xor r11d, r11d
        mov r9, rsi
objtool_LBB3_9:
        test r10b, r10b
        je objtool_LBB3_20
        test r11d, r11d
        je objtool_LBB3_12
        cmp r10b, 34
        jne objtool_LBB3_15
        jmp objtool_LBB3_18
objtool_LBB3_12:
        cmp r10b, 34
        je objtool_LBB3_18
        movzx ecx, r10b
        cmp ecx, 9
        je objtool_LBB3_20
        cmp ecx, 32
        je objtool_LBB3_20
objtool_LBB3_15:
        xor ecx, ecx
        mov bl, 1
        cmp r10b, 32
        jb objtool_LBB3_499
        cmp r9, 4094
        jg objtool_LBB3_499
        mov byte[r9 + rax], r10b
        inc r9
        jmp objtool_LBB3_19
objtool_LBB3_18:
        xor ecx, ecx
        test r11d, r11d
        sete cl
        mov r11d, ecx
objtool_LBB3_19:
        mov r10b, byte[rdi + 1]
        inc rdi
        jmp objtool_LBB3_9
objtool_LBB3_20:
        xor ecx, ecx
        mov bl, 1
        test r11d, r11d
        jne objtool_LBB3_499
        cmp r9, rsi
        je objtool_LBB3_499
        mov byte[r9 + rax], 0
        inc r9
        mov qword[rdx + 8*r12], r8
        inc r12
        mov rsi, r9
        jmp objtool_LBB3_2
objtool_LBB3_23:
        test r12d, r12d
        jle objtool_LBB3_30
        mov r13d, r12d
        lea rdx, [8*r13]
        lea rbx, [files]
        lea rsi, [paths]
        mov rdi, rbx
        call memcpy
        mov r12d, r12d
objtool_LBB3_25:
        lea rax, [r12 + r14]
        cmp rax, 1
        je objtool_LBB3_29
        mov rdi, qword[rbx]
        xor esi, esi
        call expand_arg
        mov qword[option_error], rax
        dec r14
        add rbx, 8
        test rax, rax
        je objtool_LBB3_25
        neg r14
        cmp r14, r13
        jae objtool_LBB3_29
        xor ecx, ecx
        mov bl, 1
        jmp objtool_LBB3_499
objtool_LBB3_29:
        mov r12d, dword[expanded]
objtool_LBB3_30:
        test r12d, r12d
        js objtool_LBB3_472
        mov r15d, r12d
objtool_LBB3_32:
        mov dword[lane_width], 1
        mov dword[srec_chunk], 16
        lea r14, [paths]
        push 2
        pop rax
        mov dword[rbp - 44], eax
        lea rax, [objtool_L_str_126]
        mov qword[rbp - 224], rax
        lea rsi, [files]
        xor r12d, r12d
        mov dword[rbp - 192], 0
        mov dword[rbp - 232], 0
        xor ecx, ecx
objtool_LBB3_33:
        cmp r12d, r15d
        jge objtool_LBB3_443
        movsxd rax, r12d
        mov r13, qword[r14 + 8*rax]
        test ecx, ecx
        jne objtool_LBB3_38
        cmp byte[r13], 45
        jne objtool_LBB3_38
        mov rdi, r13
        lea rsi, [objtool_L_str_26]
        call same
        test eax, eax
        je objtool_LBB3_40
        push 1
        pop rcx
        jmp objtool_LBB3_52
objtool_LBB3_38:
        movsxd rax, dword[file_count]
        lea edx, [rax + 1]
        mov dword[file_count], edx
        mov qword[rsi + 8*rax], r13
objtool_LBB3_39:
        inc r12d
        jmp objtool_LBB3_33
objtool_LBB3_40:
        mov rdi, r13
        lea rsi, [objtool_L_str_27]
        call same
        test eax, eax
        jne objtool_LBB3_482
        mov rdi, r13
        lea rsi, [objtool_L_str_28]
        call same
        test eax, eax
        jne objtool_LBB3_482
        mov rdi, r13
        lea rsi, [objtool_L_str_29]
        call same
        mov bl, 1
        test eax, eax
        jne objtool_LBB3_494
        mov rdi, r13
        lea rsi, [objtool_L_str_30]
        call same
        test eax, eax
        jne objtool_LBB3_494
        mov rdi, r13
        lea rsi, [objtool_L_str_31]
        call same
        test eax, eax
        jne objtool_LBB3_983
        mov rdi, r13
        lea rsi, [objtool_L_str_32]
        call same
        test eax, eax
        je objtool_LBB3_47
        mov byte[wildcard], 1
        jmp objtool_LBB3_51
objtool_LBB3_47:
        mov rdi, r13
        lea rsi, [objtool_L_str_33]
        call same
        test eax, eax
        je objtool_LBB3_49
        mov byte[verbose], 1
        jmp objtool_LBB3_51
objtool_LBB3_49:
        mov rdi, r13
        lea rsi, [objtool_L_str_34]
        call same
        test eax, eax
        je objtool_LBB3_53
        mov byte[preserve_dates], 1
objtool_LBB3_51:
        xor ecx, ecx
objtool_LBB3_52:
        lea rsi, [files]
        jmp objtool_LBB3_39
objtool_LBB3_53:
        cmp dword[rbp - 128], 0
        je objtool_LBB3_56
objtool_LBB3_54:
        mov rdi, r13
        lea rsi, [objtool_L_str_46]
        call same
        test eax, eax
        je objtool_LBB3_58
        mov byte[deterministic], 1
        jmp objtool_LBB3_51
objtool_LBB3_56:
        mov rdi, r13
        lea rsi, [objtool_L_str_35]
        call same
        test eax, eax
        je objtool_LBB3_60
objtool_LBB3_57:
        mov dword[debug_mode], 1
        jmp objtool_LBB3_51
objtool_LBB3_58:
        mov rdi, r13
        lea rsi, [objtool_L_str_47]
        call same
        test eax, eax
        je objtool_LBB3_68
        mov byte[deterministic], 0
        jmp objtool_LBB3_51
objtool_LBB3_60:
        mov rdi, r13
        lea rsi, [objtool_L_str_36]
        call starts
        mov rdi, r13
        test eax, eax
        je objtool_LBB3_74
        push 61
        pop rsi
        call split
        mov qword[rbp - 56], rax
        mov rdi, r13
        lea rsi, [objtool_L_str_36]
        call same
        test eax, eax
        je objtool_LBB3_498
        mov r13, qword[rbp - 56]
        test r13, r13
        je objtool_LBB3_73
        mov rax, r13
objtool_LBB3_64:
        mov cl, byte[rax]
        test cl, cl
        je objtool_LBB3_71
        lea edx, [rcx - 65]
        cmp dl, 25
        ja objtool_LBB3_67
        or cl, 32
        mov byte[rax], cl
objtool_LBB3_67:
        inc rax
        jmp objtool_LBB3_64
objtool_LBB3_68:
        cmp dword[rbp - 128], 0
        je objtool_LBB3_76
objtool_LBB3_69:
        mov rdi, r13
        lea rsi, [objtool_L_str_49]
        call same
        push 1
        pop rcx
        test eax, eax
        je objtool_LBB3_78
objtool_LBB3_70:
        mov dword[dwo], ecx
        xor ecx, ecx
        mov byte[unused], cl
        mov byte[debug], cl
        mov byte[all], cl
        mov byte[debug_only], cl
        jmp objtool_LBB3_52
objtool_LBB3_71:
        mov rdi, r13
        lea rsi, [objtool_L_str_37]
        call same
        test eax, eax
        jne objtool_LBB3_73
        mov rdi, r13
        lea rsi, [objtool_L_str_38]
        call same
        test eax, eax
        je objtool_LBB3_85
objtool_LBB3_73:
        mov dword[debug_mode], 2
        jmp objtool_LBB3_51
objtool_LBB3_74:
        lea rsi, [objtool_L_str_41]
        call same
        test eax, eax
        je objtool_LBB3_81
        mov byte[srec_force], 1
        jmp objtool_LBB3_51
objtool_LBB3_76:
        mov rdi, r13
        lea rsi, [objtool_L_str_48]
        call same
        test eax, eax
        je objtool_LBB3_69
        mov byte[extract_symbol], 1
        jmp objtool_LBB3_51
objtool_LBB3_78:
        cmp dword[rbp - 128], 0
        je objtool_LBB3_84
objtool_LBB3_79:
        mov rdi, r13
        lea rsi, [objtool_L_str_51]
        call same
        test eax, eax
        je objtool_LBB3_87
        and dword[dwo], 0
        mov byte[debug_only], 1
        xor ecx, ecx
        mov byte[unused], cl
        mov byte[debug], cl
        mov byte[all], cl
        jmp objtool_LBB3_52
objtool_LBB3_81:
        mov rdi, r13
        lea rsi, [objtool_L_str_42]
        call same
        test eax, eax
        jne objtool_LBB3_83
        mov rdi, r13
        lea rsi, [objtool_L_str_43]
        call same
        test eax, eax
        je objtool_LBB3_90
objtool_LBB3_83:
        mov byte[quiet_address], 0
        jmp objtool_LBB3_51
objtool_LBB3_84:
        mov rdi, r13
        lea rsi, [objtool_L_str_50]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB3_70
        jmp objtool_LBB3_79
objtool_LBB3_85:
        mov rdi, r13
        lea rsi, [objtool_L_str_39]
        call same
        test eax, eax
        je objtool_LBB3_89
        mov dword[debug_mode], 3
        jmp objtool_LBB3_51
objtool_LBB3_87:
        mov rdi, r13
        lea rsi, [objtool_L_str_52]
        call same
        test eax, eax
        je objtool_LBB3_93
        mov byte[all], 1
        jmp objtool_LBB3_97
objtool_LBB3_89:
        mov rdi, r13
        lea rsi, [objtool_L_str_40]
        call same
        test eax, eax
        jne objtool_LBB3_57
        jmp objtool_LBB3_498
objtool_LBB3_90:
        mov rdi, r13
        lea rsi, [objtool_L_str_44]
        call same
        test eax, eax
        jne objtool_LBB3_92
        mov rdi, r13
        lea rsi, [objtool_L_str_45]
        call same
        test eax, eax
        je objtool_LBB3_54
objtool_LBB3_92:
        mov byte[quiet_address], 1
        jmp objtool_LBB3_51
objtool_LBB3_93:
        mov rdi, r13
        lea rsi, [objtool_L_str_53]
        call same
        test eax, eax
        je objtool_LBB3_95
        mov byte[debug], 1
        jmp objtool_LBB3_97
objtool_LBB3_95:
        mov rdi, r13
        lea rsi, [objtool_L_str_54]
        call same
        test eax, eax
        je objtool_LBB3_98
        mov byte[unused], 1
objtool_LBB3_97:
        mov byte[debug_only], 0
        and dword[dwo], 0
        jmp objtool_LBB3_51
objtool_LBB3_98:
        mov rdi, r13
        lea rsi, [objtool_L_str_55]
        call same
        test eax, eax
        je objtool_LBB3_100
        mov al, 1
        mov byte[keep], al
        mov byte[keep_files], al
        jmp objtool_LBB3_51
objtool_LBB3_100:
        cmp dword[rbp - 128], 0
        je objtool_LBB3_103
objtool_LBB3_101:
        mov rdi, r13
        lea rsi, [objtool_L_str_58]
        call same
        test eax, eax
        je objtool_LBB3_105
        mov byte[locals], 1
        jmp objtool_LBB3_51
objtool_LBB3_103:
        mov rdi, r13
        lea rsi, [objtool_L_str_56]
        call same
        test eax, eax
        je objtool_LBB3_107
        mov al, 1
        mov byte[elf_rules], al
        mov byte[weaken_all], al
        jmp objtool_LBB3_51
objtool_LBB3_105:
        mov rdi, r13
        lea rsi, [objtool_L_str_59]
        call same
        test eax, eax
        je objtool_LBB3_109
        mov byte[temporary], 1
        jmp objtool_LBB3_51
objtool_LBB3_107:
        mov rdi, r13
        lea rsi, [objtool_L_str_57]
        call same
        test eax, eax
        je objtool_LBB3_101
        mov al, 1
        mov byte[elf_rules], al
        mov byte[localize_hidden], al
        jmp objtool_LBB3_51
objtool_LBB3_109:
        movzx eax, byte[r13 + 1]
        cmp eax, 45
        je objtool_LBB3_139
        test eax, eax
        je objtool_LBB3_1054
        add r13, 2
        mov qword[rbp - 64], r13
objtool_LBB3_112:
        cmp al, 68
        je objtool_LBB3_132
        movzx ecx, al
        mov qword[rbp - 56], rcx
        cmp ecx, 83
        je objtool_LBB3_126
        cmp dword[rbp - 56], 85
        je objtool_LBB3_128
        cmp dword[rbp - 56], 88
        je objtool_LBB3_129
        cmp dword[rbp - 56], 112
        je objtool_LBB3_124
        cmp dword[rbp - 56], 118
        je objtool_LBB3_130
        cmp dword[rbp - 56], 119
        je objtool_LBB3_125
        cmp dword[rbp - 56], 120
        je objtool_LBB3_131
        cmp dword[rbp - 56], 0
        je objtool_LBB3_51
        cmp dword[rbp - 128], 0
        je objtool_LBB3_133
        cmp al, 115
        jne objtool_LBB3_133
        mov byte[all], 1
        jmp objtool_LBB3_136
objtool_LBB3_124:
        mov byte[preserve_dates], 1
        jmp objtool_LBB3_138
objtool_LBB3_125:
        mov byte[wildcard], 1
        jmp objtool_LBB3_138
objtool_LBB3_126:
        and dword[dwo], 0
        mov byte[debug_only], 0
        cmp dword[rbp - 128], 0
        je objtool_LBB3_137
        mov byte[debug], 1
        jmp objtool_LBB3_138
objtool_LBB3_128:
        mov byte[deterministic], 0
        jmp objtool_LBB3_138
objtool_LBB3_129:
        mov byte[temporary], 1
        jmp objtool_LBB3_138
objtool_LBB3_130:
        mov byte[verbose], 1
        jmp objtool_LBB3_138
objtool_LBB3_131:
        mov byte[locals], 1
        jmp objtool_LBB3_138
objtool_LBB3_132:
        mov byte[deterministic], 1
        jmp objtool_LBB3_138
objtool_LBB3_133:
        mov rcx, qword[rbp - 56]
        add ecx, -66
        cmp ecx, 45
        ja objtool_LBB3_191
        mov rdx, 154618822656
        bt rdx, rcx
        jae objtool_LBB3_150
        mov byte[debug], 1
objtool_LBB3_136:
        mov byte[debug_only], 0
        and dword[dwo], 0
        jmp objtool_LBB3_138
objtool_LBB3_137:
        mov byte[all], 1
objtool_LBB3_138:
        mov rcx, qword[rbp - 64]
        mov al, byte[rcx]
        inc rcx
        mov qword[rbp - 64], rcx
        jmp objtool_LBB3_112
objtool_LBB3_139:
        mov rdi, r13
        push 61
        pop rsi
        call split
        mov qword[rbp - 64], rax
        mov rdi, r13
        lea rsi, [objtool_L_str_60]
        call same
        push 82
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_61]
        call same
        push 78
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_62]
        call same
        push 75
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_63]
        call same
        push 106
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_64]
        call same
        push 70
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_65]
        call same
        push 70
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_66]
        call same
        push 73
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_67]
        call same
        push 73
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_68]
        call same
        push 79
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_69]
        call same
        push 79
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        je objtool_LBB3_328
objtool_LBB3_149:
        cmp qword[rbp - 64], 0
        jne objtool_LBB3_154
        jmp objtool_LBB3_152
objtool_LBB3_150:
        mov rdx, 36283883795089
        bt rdx, rcx
        jae objtool_LBB3_191
objtool_LBB3_151:
        mov rax, qword[rbp - 64]
        mov al, byte[rax]
        test al, al
        jne objtool_LBB3_155
objtool_LBB3_152:
        inc r12d
        cmp r12d, r15d
        jge objtool_LBB3_498
        movsxd rax, r12d
        mov rax, qword[r14 + 8*rax]
        mov qword[rbp - 64], rax
        test rax, rax
        je objtool_LBB3_498
objtool_LBB3_154:
        mov rax, qword[rbp - 64]
        mov al, byte[rax]
objtool_LBB3_155:
        test al, al
        jne objtool_LBB3_157
        mov rcx, qword[rbp - 56]
        add ecx, -261
        cmp ecx, -2
        jb objtool_LBB3_498
objtool_LBB3_157:
        cmp dword[rbp - 56], 276
        je objtool_LBB3_162
        cmp dword[rbp - 56], 73
        je objtool_LBB3_180
        cmp dword[rbp - 56], 79
        je objtool_LBB3_182
        cmp dword[rbp - 56], 70
        jne objtool_LBB3_183
        mov rdi, qword[rbp - 64]
        call format_code
        mov dword[output_format], eax
        jmp objtool_LBB3_181
objtool_LBB3_162:
        mov rdi, qword[rbp - 64]
        push 58
        pop rsi
        call split
        test rax, rax
        je objtool_LBB3_166
        mov r13, rax
        mov rdi, rax
        push 46
        pop rsi
        call split
        mov qword[rbp - 56], rax
        mov edx, 65535
        mov rdi, r13
        lea rsi, [major_version]
        call pe_field
        test eax, eax
        je objtool_LBB3_1056
        cmp qword[rbp - 56], 0
        je objtool_LBB3_166
        mov edx, 65535
        mov rdi, qword[rbp - 56]
        lea rsi, [minor_version]
        call pe_field
        test eax, eax
        je objtool_LBB3_1056
objtool_LBB3_166:
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_154]
        call same
        push 1
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_155]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_156]
        call same
        push 3
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_157]
        call same
        push 7
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_158]
        call same
        push 9
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_159]
        call same
        push 10
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_160]
        call same
        push 11
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_161]
        call same
        push 12
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_162]
        call same
        push 13
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_163]
        call same
        push 14
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [rbp - 336]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1056
        mov rcx, qword[rbp - 336]
        cmp rcx, 7
        ja objtool_LBB3_425
        mov eax, 142
        bt rax, rcx
        jae objtool_LBB3_425
objtool_LBB3_179:
        mov qword[subsystem.0], rcx
        mov byte[subsystem.1], 1
        jmp objtool_LBB3_214
objtool_LBB3_180:
        mov rdi, qword[rbp - 64]
        call format_code
objtool_LBB3_181:
        mov dword[input_format], eax
        jmp objtool_LBB3_214
objtool_LBB3_182:
        mov rdi, qword[rbp - 64]
        call format_code
        mov dword[output_format], eax
        jmp objtool_LBB3_214
objtool_LBB3_183:
        mov rcx, qword[rbp - 56]
        add ecx, -277
        cmp ecx, 1
        ja objtool_LBB3_187
        xor r13d, r13d
        cmp dword[rbp - 56], 277
        setne r13b
        shl r13d, 5
        lea rax, [pe_memory]
        add r13, rax
        mov rdi, qword[rbp - 64]
        push 44
        pop rsi
        call split
        mov qword[rbp - 56], rax
        mov rdi, qword[rbp - 64]
        mov rsi, r13
        push -1
        pop rdx
        call pe_field
        test eax, eax
        je objtool_LBB3_1057
        cmp qword[rbp - 56], 0
        je objtool_LBB3_214
        add r13, 16
        mov rdi, qword[rbp - 56]
        mov rsi, r13
        push -1
        pop rdx
        call pe_field
        test eax, eax
        jne objtool_LBB3_214
        jmp objtool_LBB3_1057
objtool_LBB3_187:
        cmp dword[rbp - 56], 270
        je objtool_LBB3_194
        cmp dword[rbp - 56], 275
        jne objtool_LBB3_197
        mov byte[coff_names_set], 1
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_119]
        call same
        test eax, eax
        je objtool_LBB3_211
        mov byte[short_coff_sections], 1
        jmp objtool_LBB3_214
objtool_LBB3_191:
        cmp dword[rbp - 128], 0
        jne objtool_LBB3_498
        movzx eax, al
        xor ecx, ecx
        add eax, -71
        cmp eax, 34
        ja objtool_LBB3_499
        mov rdx, 17314152481
        bt rdx, rax
        jb objtool_LBB3_151
        jmp objtool_LBB3_499
objtool_LBB3_194:
        cmp al, 45
        je objtool_LBB3_498
        mov rdi, qword[rbp - 64]
        lea rsi, [start_address]
        call symbol_value
        test eax, eax
        je objtool_LBB3_498
        mov byte[start_set], 1
        jmp objtool_LBB3_214
objtool_LBB3_197:
        mov rcx, qword[rbp - 56]
        add ecx, -273
        cmp ecx, 1
        ja objtool_LBB3_206
        cmp al, 45
        sete al
        add al, al
        add al, 43
        mov byte[start_adjust+8], al
        mov rax, qword[rbp - 64]
        movzx eax, byte[rax]
        cmp eax, 45
        je objtool_LBB3_200
        cmp eax, 43
        jne objtool_LBB3_201
objtool_LBB3_200:
        mov rcx, qword[rbp - 64]
        mov al, byte[rcx + 1]
        inc rcx
        mov qword[rbp - 64], rcx
objtool_LBB3_201:
        xor ecx, ecx
        cmp al, 43
        je objtool_LBB3_499
        movzx eax, al
        cmp eax, 45
        je objtool_LBB3_499
        mov rdi, qword[rbp - 64]
        lea rsi, [start_adjust]
        call symbol_value
        test eax, eax
        je objtool_LBB3_498
        cmp dword[rbp - 56], 274
        jne objtool_LBB3_214
        movups xmm0, dqword[start_adjust]
        movups dqword[section_adjust], xmm0
        jmp objtool_LBB3_214
objtool_LBB3_206:
        cmp dword[rbp - 56], 271
        jne objtool_LBB3_216
        cmp al, 45
        je objtool_LBB3_498
        mov rdi, qword[rbp - 64]
        lea rsi, [rbp - 336]
        call symbol_value
        test eax, eax
        je objtool_LBB3_498
        mov rax, qword[rbp - 336]
        mov rcx, rax
        shr rcx, 32
        jne objtool_LBB3_498
        cmp rax, 1
        adc rax, 0
        mov dword[srec_chunk], eax
        mov byte[srec_length_set], 1
        jmp objtool_LBB3_214
objtool_LBB3_211:
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_120]
        call same
        test eax, eax
        jne objtool_LBB3_213
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_121]
        call same
        test eax, eax
        je objtool_LBB3_1067
objtool_LBB3_213:
        mov byte[short_coff_sections], 0
objtool_LBB3_214:
        xor ecx, ecx
        cmp dword[input_format], 0
        js objtool_LBB3_499
        cmp dword[output_format], 0
        lea rsi, [files]
        jns objtool_LBB3_39
        jmp objtool_LBB3_499
objtool_LBB3_216:
        mov rcx, qword[rbp - 56]
        add ecx, -267
        cmp ecx, 2
        ja objtool_LBB3_224
        xor edx, edx
        mov rcx, qword[rbp - 56]
        cmp ecx, 269
        sete dl
        xor edx, 3
        cmp ecx, 268
        push 1
        pop rcx
        cmove edx, ecx
        mov dword[rbp - 80], edx
        mov r13, qword[rbp - 64]
        xor ecx, ecx
objtool_LBB3_218:
        cmp al, 43
        je objtool_LBB3_222
        movzx eax, al
        cmp eax, 45
        je objtool_LBB3_222
        test eax, eax
        je objtool_LBB3_230
        cmp eax, 61
        jne objtool_LBB3_223
        jmp objtool_LBB3_231
objtool_LBB3_222:
        mov rcx, r13
objtool_LBB3_223:
        mov al, byte[r13 + 1]
        inc r13
        jmp objtool_LBB3_218
objtool_LBB3_224:
        mov rcx, qword[rbp - 56]
        add ecx, -265
        cmp ecx, 1
        ja objtool_LBB3_246
        cmp al, 45
        jne objtool_LBB3_227
        cmp dword[rbp - 56], 266
        je objtool_LBB3_1065
objtool_LBB3_227:
        mov rdi, qword[rbp - 64]
        lea rsi, [rbp - 336]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1065
        mov byte[padding], 1
        mov r13, qword[rbp - 336]
        cmp dword[rbp - 56], 266
        jne objtool_LBB3_255
        mov qword[pad_to], r13
        jmp objtool_LBB3_214
objtool_LBB3_230:
        mov r13, rcx
objtool_LBB3_231:
        test r13, r13
        je objtool_LBB3_1068
        cmp r13, qword[rbp - 64]
        je objtool_LBB3_1068
        movzx eax, byte[r13 + 1]
        cmp eax, 43
        je objtool_LBB3_1068
        cmp eax, 45
        je objtool_LBB3_1068
        cmp byte[r13], 61
        je objtool_LBB3_238
        movzx eax, byte[r13 - 1]
        cmp eax, 43
        je objtool_LBB3_1068
        cmp eax, 45
        je objtool_LBB3_1068
objtool_LBB3_238:
        lea rdi, [r13 + 1]
        lea rsi, [rbp - 336]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1068
        mov al, byte[r13]
        mov byte[rbp - 96], al
        mov byte[r13], 0
        mov eax, dword[address_count]
        xor ecx, ecx
        mov qword[rbp - 72], rcx
        test eax, eax
        mov ecx, 0
        mov qword[rbp - 112], rax
        cmovg ecx, eax
        mov qword[rbp - 88], rcx
        lea rax, [addresses]
        mov qword[rbp - 104], rax
        lea r13, [addresses+17]
        xor eax, eax
        mov qword[rbp - 56], rax
objtool_LBB3_240:
        mov rax, qword[rbp - 88]
        cmp rax, qword[rbp - 56]
        je objtool_LBB3_261
        mov rsi, qword[r13 - 17]
        mov rdi, qword[rbp - 64]
        call same
        test eax, eax
        je objtool_LBB3_245
        movzx eax, byte[r13]
        test dword[rbp - 80], eax
        je objtool_LBB3_245
        cmp byte[rbp - 96], 61
        sete cl
        cmp byte[r13 - 1], 61
        setne dl
        cmp cl, dl
        je objtool_LBB3_1066
        cmp dword[rbp - 80], eax
        je objtool_LBB3_258
objtool_LBB3_245:
        inc qword[rbp - 56]
        add r13, 24
        add qword[rbp - 104], 24
        mov rax, qword[rbp - 72]
        inc eax
        mov qword[rbp - 72], rax
        jmp objtool_LBB3_240
objtool_LBB3_246:
        mov rcx, qword[rbp - 56]
        add ecx, -263
        cmp ecx, 2
        jb objtool_LBB3_249
        cmp dword[rbp - 56], 105
        je objtool_LBB3_249
        cmp dword[rbp - 56], 98
        jne objtool_LBB3_271
objtool_LBB3_249:
        xor ecx, ecx
        cmp al, 43
        sete cl
        mov rax, qword[rbp - 64]
        mov al, byte[rax + rcx]
        test al, al
        je objtool_LBB3_1062
        mov rdx, qword[rbp - 64]
        lea rsi, [rdx + rcx]
        inc rsi
        xor ecx, ecx
objtool_LBB3_251:
        test al, al
        je objtool_LBB3_263
        movsx edx, al
        lea edi, [rdx - 48]
        cmp edi, 9
        ja objtool_LBB3_1062
        mov eax, -2147483601
        sub eax, edx
        xor edx, edx
        push 10
        pop r8
        div r8d
        cmp ecx, eax
        ja objtool_LBB3_1062
        imul ecx, ecx, 10
        add ecx, edi
        mov al, byte[rsi]
        inc rsi
        jmp objtool_LBB3_251
objtool_LBB3_255:
        cmp r13, 256
        jb objtool_LBB3_257
        lea rdi, [objtool_L_str_125]
        call print
objtool_LBB3_257:
        mov byte[gap_set], 1
        mov byte[gap_byte], r13b
        jmp objtool_LBB3_214
objtool_LBB3_258:
        mov rax, qword[rbp - 112]
        dec eax
        mov dword[address_count], eax
        mov rcx, qword[rbp - 72]
        cmp ecx, eax
        mov qword[rbp - 112], rax
        cmovle ecx, eax
objtool_LBB3_259:
        cmp qword[rbp - 56], rcx
        je objtool_LBB3_261
        mov rdx, qword[rbp - 104]
        mov rax, qword[rdx + 40]
        mov qword[rdx + 16], rax
        movups xmm0, dqword[rdx + 24]
        movups dqword[rdx], xmm0
        lea rax, [rdx + 24]
        dec rcx
        mov qword[rbp - 104], rax
        jmp objtool_LBB3_259
objtool_LBB3_261:
        cmp dword[rbp - 112], 128
        je objtool_LBB3_1068
        mov rcx, qword[rbp - 112]
        lea eax, [rcx + 1]
        mov dword[address_count], eax
        movsxd rax, ecx
        imul rax, rax, 24
        mov rcx, qword[rbp - 336]
        lea rdx, [addresses]
        mov rsi, qword[rbp - 64]
        mov qword[rax + rdx], rsi
        mov qword[rax + rdx + 8], rcx
        mov cl, byte[rbp - 96]
        mov byte[rax + rdx + 16], cl
        mov ecx, dword[rbp - 80]
        mov byte[rax + rdx + 17], cl
        mov byte[rax + rdx + 18], 0
        jmp objtool_LBB3_214
objtool_LBB3_263:
        cmp dword[rbp - 56], 98
        je objtool_LBB3_265
        test ecx, ecx
        je objtool_LBB3_1062
objtool_LBB3_265:
        cmp dword[rbp - 56], 263
        jne objtool_LBB3_267
        mov eax, ecx
        and eax, 1
        jne objtool_LBB3_1063
objtool_LBB3_267:
        cmp dword[rbp - 56], 263
        je objtool_LBB3_279
        cmp dword[rbp - 56], 98
        je objtool_LBB3_325
        cmp dword[rbp - 56], 105
        jne objtool_LBB3_326
        mov dword[stride], ecx
        jmp objtool_LBB3_214
objtool_LBB3_271:
        cmp dword[rbp - 56], 279
        jb objtool_LBB3_280
        mov eax, dword[map_count]
        cmp rax, 128
        je objtool_LBB3_498
        mov rcx, qword[rbp - 56]
        add ecx, -279
        mov qword[rbp - 56], rcx
        mov ecx, dword[map_size]
        mov edx, 65536
        sub edx, ecx
        mov rsi, rcx
        lea rcx, [map_text]
        add rsi, rcx
        add rsi, rax
        mov rdi, qword[rbp - 64]
        mov qword[rbp - 72], rsi
        call load_bounded
        test rax, rax
        js objtool_LBB3_1064
        cmp dword[rbp - 56], 6
        je objtool_LBB3_276
        test rax, rax
        je objtool_LBB3_1064
objtool_LBB3_276:
        mov ecx, dword[map_count]
        lea edx, [rcx + 1]
        mov dword[map_count], edx
        lea rdx, [map_files]
        mov rsi, qword[rbp - 64]
        mov qword[rdx + 8*rcx], rsi
        add dword[map_size], eax
        mov rsi, qword[rbp - 72]
        lea rcx, [rsi + rax]
        mov qword[rbp - 104], rcx
        mov byte[rsi + rax], 0
        cmp dword[rbp - 56], 6
        lea rcx, [objtool_L_str_168]
        lea rdx, [objtool_L_str_167]
        cmove rcx, rdx
        mov qword[option_error], rcx
        mov rdx, rsi
objtool_LBB3_277:
        cmp rdx, qword[rbp - 104]
        jae objtool_LBB3_303
        xor ecx, ecx
        cmp byte[rdx], 0
        lea rdx, [rdx + 1]
        jne objtool_LBB3_277
        jmp objtool_LBB3_499
objtool_LBB3_279:
        mov dword[reverse_group], ecx
        jmp objtool_LBB3_214
objtool_LBB3_280:
        cmp dword[rbp - 56], 66
        je objtool_LBB3_362
        cmp dword[rbp - 56], 71
        je objtool_LBB3_364
        cmp dword[rbp - 56], 75
        je objtool_LBB3_365
        cmp dword[rbp - 56], 76
        je objtool_LBB3_366
        cmp dword[rbp - 56], 78
        je objtool_LBB3_367
        push 1
        pop rdi
        cmp dword[rbp - 56], 82
        je objtool_LBB3_382
        cmp dword[rbp - 56], 87
        je objtool_LBB3_368
        cmp dword[rbp - 56], 97
        je objtool_LBB3_369
        cmp dword[rbp - 56], 102
        je objtool_LBB3_370
        cmp dword[rbp - 56], 106
        je objtool_LBB3_371
        cmp dword[rbp - 56], 110
        je objtool_LBB3_372
        cmp dword[rbp - 56], 111
        je objtool_LBB3_373
        cmp dword[rbp - 56], 114
        je objtool_LBB3_376
        cmp dword[rbp - 56], 117
        je objtool_LBB3_377
        cmp dword[rbp - 56], 256
        je objtool_LBB3_378
        cmp dword[rbp - 56], 257
        je objtool_LBB3_379
        cmp dword[rbp - 56], 272
        je objtool_LBB3_380
        cmp dword[rbp - 56], 259
        je objtool_LBB3_383
        cmp dword[rbp - 56], 260
        je objtool_LBB3_384
        cmp dword[rbp - 56], 261
        je objtool_LBB3_385
        cmp dword[rbp - 56], 262
        je objtool_LBB3_389
        cmp dword[rbp - 56], 258
        jne objtool_LBB3_498
        mov rdi, qword[rbp - 64]
        mov qword[symbol_prefix], rdi
        call length
        mov dword[prefix_len], eax
        jmp objtool_LBB3_214
objtool_LBB3_303:
        cmp rax, 3
        jl objtool_LBB3_305
        mov r13, qword[rbp - 72]
        mov rdi, r13
        lea rsi, [objtool_L_str_169]
        call starts
        xor ecx, ecx
        test eax, eax
        setne cl
        lea rax, [rcx + 2*rcx]
        add r13, rax
        mov qword[rbp - 72], r13
objtool_LBB3_305:
        push 1
        pop rax
        mov dword[rbp - 88], eax
objtool_LBB3_306:
        mov rax, qword[rbp - 104]
        cmp qword[rbp - 72], rax
        jae objtool_LBB3_327
        mov rax, qword[rbp - 72]
        mov qword[rbp - 272], rax
objtool_LBB3_308:
        mov rax, qword[rbp - 104]
        cmp qword[rbp - 72], rax
        jae objtool_LBB3_315
        mov rax, qword[rbp - 72]
        movzx ecx, byte[rax]
        cmp ecx, 10
        je objtool_LBB3_312
        cmp ecx, 13
        je objtool_LBB3_312
        inc qword[rbp - 72]
        jmp objtool_LBB3_308
objtool_LBB3_312:
        mov rdx, qword[rbp - 72]
        lea rax, [rdx + 1]
        mov byte[rdx], 0
        cmp rax, qword[rbp - 104]
        jae objtool_LBB3_314
        mov rdi, qword[rbp - 72]
        movsx edx, byte[rdi + 1]
        xor esi, esi
        cmp cl, 13
        setne sil
        lea ecx, [rsi + 2*rsi]
        add ecx, 10
        add rdi, 2
        cmp ecx, edx
        cmovne rdi, rax
        mov qword[rbp - 72], rdi
        jmp objtool_LBB3_315
objtool_LBB3_314:
        mov qword[rbp - 72], rax
objtool_LBB3_315:
        mov rdi, qword[rbp - 272]
        push 35
        pop rsi
        call split
        lea rdi, [rbp - 272]
        call map_field
        mov qword[rbp - 80], rax
        cmp byte[rax], 0
        je objtool_LBB3_324
        lea rdi, [rbp - 272]
        call map_field
        mov r13, rax
        cmp dword[rbp - 56], 6
        jne objtool_LBB3_319
        lea rdi, [rbp - 272]
        call map_field
        cmp byte[rax], 0
        jne objtool_LBB3_498
        mov rdi, qword[rbp - 80]
        mov rsi, r13
        call rename_pair
        test eax, eax
        jne objtool_LBB3_324
        jmp objtool_LBB3_498
objtool_LBB3_319:
        cmp byte[r13], 0
        je objtool_LBB3_323
        mov byte[rbp - 325], 0
        lea r13, [rbp - 325]
        mov ecx, dword[rbp - 88]
objtool_LBB3_321:
        mov eax, ecx
        xor edx, edx
        push 10
        pop rsi
        div esi
        or dl, 48
        mov byte[r13 - 1], dl
        dec r13
        cmp ecx, 9
        mov ecx, eax
        ja objtool_LBB3_321
        lea rdi, [objtool_L_str_170]
        call print
        mov rdi, qword[rbp - 64]
        call print
        lea rdi, [objtool_L_str_171]
        call print
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_172]
        call print
objtool_LBB3_323:
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 80]
        call rule
        test eax, eax
        je objtool_LBB3_1061
objtool_LBB3_324:
        inc dword[rbp - 88]
        jmp objtool_LBB3_306
objtool_LBB3_325:
        mov dword[lane], ecx
        push 1
        pop rax
        mov dword[rbp - 232], eax
        jmp objtool_LBB3_214
objtool_LBB3_326:
        mov dword[lane_width], ecx
        push 1
        pop rax
        mov dword[rbp - 192], eax
        jmp objtool_LBB3_214
objtool_LBB3_327:
        and qword[option_error], 0
        jmp objtool_LBB3_214
objtool_LBB3_328:
        cmp dword[rbp - 128], 0
        je objtool_LBB3_358
        mov rdi, r13
        lea rsi, [objtool_L_str_70]
        call same
        push 111
        pop rcx
objtool_LBB3_330:
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_75]
        call same
        push 66
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        cmp dword[rbp - 128], 0
        je objtool_LBB3_426
objtool_LBB3_333:
        mov rdi, r13
        lea rsi, [objtool_L_str_93]
        call same
        push 114
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_94]
        call same
        push 102
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_95]
        call same
        push 110
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        cmp dword[rbp - 128], 0
        jne objtool_LBB3_498
        mov rdi, r13
        lea rsi, [objtool_L_str_96]
        call same
        mov ecx, 285
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_97]
        call same
        mov ecx, 283
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_98]
        call same
        mov ecx, 284
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_99]
        call same
        mov ecx, 290
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_100]
        call same
        mov ecx, 286
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_101]
        call same
        mov ecx, 287
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_102]
        call same
        mov ecx, 288
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_103]
        call same
        mov ecx, 289
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_104]
        call same
        mov ecx, 258
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_105]
        call same
        mov ecx, 259
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_106]
        call same
        mov ecx, 260
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_107]
        call same
        push 76
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_108]
        call same
        mov ecx, 256
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_109]
        call same
        push 71
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_110]
        call same
        push 87
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_111]
        call same
        mov ecx, 257
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_112]
        call same
        push 97
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_113]
        call same
        mov ecx, 262
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_114]
        call same
        mov ecx, 261
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_115]
        call same
        push 117
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_116]
        call same
        mov ecx, 272
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        jmp objtool_LBB3_498
objtool_LBB3_358:
        mov rdi, r13
        lea rsi, [objtool_L_str_71]
        call same
        mov ecx, 275
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_72]
        call same
        mov ecx, 276
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_73]
        call same
        mov ecx, 277
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_74]
        call same
        mov ecx, 278
        jmp objtool_LBB3_330
objtool_LBB3_362:
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_130]
        call same
        test eax, eax
        je objtool_LBB3_421
        mov dword[binary_arch], 7
        jmp objtool_LBB3_214
objtool_LBB3_364:
        push 9
        jmp objtool_LBB3_381
objtool_LBB3_365:
        push 5
        jmp objtool_LBB3_381
objtool_LBB3_366:
        push 7
        jmp objtool_LBB3_381
objtool_LBB3_367:
        push 4
        jmp objtool_LBB3_381
objtool_LBB3_368:
        push 10
        jmp objtool_LBB3_381
objtool_LBB3_369:
        push 12
        jmp objtool_LBB3_381
objtool_LBB3_370:
        push 3
        jmp objtool_LBB3_381
objtool_LBB3_371:
        xor edi, edi
        jmp objtool_LBB3_382
objtool_LBB3_372:
        push 6
        jmp objtool_LBB3_381
objtool_LBB3_373:
        xor ecx, ecx
        cmp dword[rbp - 128], 0
        je objtool_LBB3_499
        cmp qword[output_path], 0
        jne objtool_LBB3_499
        mov rax, qword[rbp - 64]
        mov qword[output_path], rax
        jmp objtool_LBB3_214
objtool_LBB3_376:
        push 2
        jmp objtool_LBB3_381
objtool_LBB3_377:
        push 13
        jmp objtool_LBB3_381
objtool_LBB3_378:
        push 8
        jmp objtool_LBB3_381
objtool_LBB3_379:
        push 11
        jmp objtool_LBB3_381
objtool_LBB3_380:
        push 14
objtool_LBB3_381:
        pop rdi
objtool_LBB3_382:
        mov rsi, qword[rbp - 64]
        call rule
        test eax, eax
        jne objtool_LBB3_214
        jmp objtool_LBB3_498
objtool_LBB3_383:
        mov rax, qword[rbp - 64]
        mov qword[section_prefix], rax
        jmp objtool_LBB3_214
objtool_LBB3_384:
        mov rax, qword[rbp - 64]
        mov qword[alloc_prefix], rax
        jmp objtool_LBB3_214
objtool_LBB3_385:
        movsxd r13, dword[rule_count]
        cmp r13, 128
        je objtool_LBB3_498
        push 12
        pop rdi
        lea rsi, [objtool_L_str_129]
        call find_rule
        test rax, rax
        jne objtool_LBB3_498
        push 13
        pop rdi
        lea rsi, [objtool_L_str_129]
        call find_rule
        test rax, rax
        jne objtool_LBB3_498
        imul rax, r13, 48
        lea rdx, [rules]
        mov dword[rax + rdx], 12
        lea rcx, [objtool_L_str_129]
        mov qword[rax + rdx + 8], rcx
        mov rcx, qword[rbp - 64]
        mov qword[rax + rdx + 16], rcx
        mov ecx, 4294967295
        mov qword[rax + rdx + 24], rcx
        and qword[rax + rdx + 32], 0
        and dword[rax + rdx + 40], 0
        and word[rax + rdx + 44], 0
        lea ecx, [r13 + 1]
        mov dword[rule_count], ecx
        mov cl, 1
        mov byte[rax + rdx + 46], cl
        mov byte[editing], cl
        jmp objtool_LBB3_214
objtool_LBB3_389:
        mov rdi, qword[rbp - 64]
        push 61
        pop rsi
        call split
        mov qword[rbp - 72], rax
        test rax, rax
        je objtool_LBB3_1059
        mov rax, qword[rbp - 64]
        cmp byte[rax], 0
        je objtool_LBB3_1059
        mov rax, qword[rbp - 72]
        cmp byte[rax], 0
        je objtool_LBB3_1059
        mov eax, dword[add_count]
        cmp eax, 128
        je objtool_LBB3_1059
        imul rax, rax, 48
        add rax, 48
        mov qword[rbp - 56], rax
        xor ecx, ecx
objtool_LBB3_394:
        lea r13, [rcx + 48]
        cmp qword[rbp - 56], r13
        je objtool_LBB3_396
        lea rax, [additions]
        mov rsi, qword[rcx + rax]
        mov rdi, qword[rbp - 64]
        call same
        mov rcx, r13
        test eax, eax
        je objtool_LBB3_394
        jmp objtool_LBB3_1058
objtool_LBB3_396:
        mov r13, qword[rbp - 72]
        mov rdi, r13
        push 44
        pop rsi
        call split
        mov qword[rbp - 56], rax
        mov rdi, r13
        push 58
        pop rsi
        call split
        lea rcx, [rbp - 328]
        and qword[rcx + 32], 0
        xorps xmm0, xmm0
        movups dqword[rcx + 16], xmm0
        movups dqword[rcx], xmm0
        mov rcx, qword[rbp - 64]
        mov qword[rbp - 336], rcx
        test rax, rax
        je objtool_LBB3_399
        mov rcx, qword[rbp - 72]
        cmp byte[rcx], 0
        je objtool_LBB3_1059
        mov rcx, qword[rbp - 72]
        mov qword[rbp - 328], rcx
        mov qword[rbp - 72], rax
objtool_LBB3_399:
        mov rdi, qword[rbp - 72]
        lea rsi, [rbp - 312]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1059
        mov dword[rbp - 64], 0
        mov rax, qword[rbp - 56]
        neg rax
        mov eax, 0
        sbb eax, eax
        or eax, 1
        mov dword[rbp - 72], eax
        mov rax, qword[rbp - 320]
        mov qword[rbp - 104], rax
objtool_LBB3_401:
        mov eax, dword[rbp - 72]
objtool_LBB3_402:
        mov dword[rbp - 72], eax
        mov r13, qword[rbp - 56]
        mov ecx, dword[rbp - 64]
objtool_LBB3_403:
        mov dword[rbp - 64], ecx
        test r13, r13
        je objtool_LBB3_424
        mov rdi, r13
        push 44
        pop rsi
        call split
        mov qword[rbp - 56], rax
        mov rdi, r13
        lea rsi, [objtool_L_str_177]
        call same
        test eax, eax
        jne objtool_LBB3_413
        mov rdi, r13
        lea rsi, [objtool_L_str_178]
        call same
        test eax, eax
        jne objtool_LBB3_412
        mov rdi, r13
        lea rsi, [objtool_L_str_179]
        call same
        test eax, eax
        jne objtool_LBB3_412
        mov rdi, r13
        lea rsi, [objtool_L_str_180]
        call same
        test eax, eax
        jne objtool_LBB3_414
        mov rdi, r13
        lea rsi, [objtool_L_str_181]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB3_410
        mov rdi, r13
        lea rsi, [objtool_L_str_182]
        call same
        push 1
        pop rcx
        test eax, eax
        je objtool_LBB3_418
objtool_LBB3_410:
        mov r13, qword[rbp - 56]
        cmp dword[rbp - 64], 0
        je objtool_LBB3_403
        mov r13, qword[rbp - 56]
        cmp dword[rbp - 64], ecx
        je objtool_LBB3_403
        jmp objtool_LBB3_1059
objtool_LBB3_412:
        push 1
        jmp objtool_LBB3_415
objtool_LBB3_413:
        xor eax, eax
        jmp objtool_LBB3_416
objtool_LBB3_414:
        push 2
objtool_LBB3_415:
        pop rax
objtool_LBB3_416:
        cmp dword[rbp - 72], 0
        js objtool_LBB3_402
        cmp dword[rbp - 72], eax
        je objtool_LBB3_402
        jmp objtool_LBB3_1059
objtool_LBB3_418:
        mov rdi, r13
        lea rsi, [objtool_L_str_183]
        call starts
        test eax, eax
        je objtool_LBB3_1059
        cmp byte[r13 + 7], 0
        je objtool_LBB3_1059
        add r13, 7
        cmp qword[rbp - 104], 0
        mov qword[rbp - 104], r13
        je objtool_LBB3_401
        jmp objtool_LBB3_1059
objtool_LBB3_421:
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_131]
        call same
        test eax, eax
        jne objtool_LBB3_423
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_132]
        call same
        test eax, eax
        je objtool_LBB3_498
objtool_LBB3_423:
        mov dword[binary_arch], 2
        jmp objtool_LBB3_214
objtool_LBB3_424:
        mov rax, qword[rbp - 104]
        mov qword[rbp - 320], rax
        mov ecx, dword[rbp - 72]
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        shl ecx, 4
        or ecx, dword[rbp - 64]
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
        jmp objtool_LBB3_214
objtool_LBB3_425:
        mov rax, rcx
        add rax, -9
        cmp rax, 6
        jb objtool_LBB3_179
        jmp objtool_LBB3_1056
objtool_LBB3_426:
        mov rdi, r13
        lea rsi, [objtool_L_str_76]
        call same
        mov ecx, 265
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_77]
        call same
        mov ecx, 266
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_78]
        call same
        mov ecx, 270
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_79]
        call same
        mov ecx, 273
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_80]
        call same
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_81]
        call same
        mov ecx, 274
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_82]
        call same
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_83]
        call same
        mov ecx, 271
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_84]
        call same
        mov ecx, 267
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_85]
        call same
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_86]
        call same
        mov ecx, 268
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_87]
        call same
        mov ecx, 269
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_88]
        call same
        mov ecx, 263
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_89]
        call same
        push 98
        pop rcx
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_90]
        call same
        mov ecx, 264
        mov qword[rbp - 56], rcx
        test eax, eax
        jne objtool_LBB3_149
        mov rdi, r13
        lea rsi, [objtool_L_str_91]
        call same
        test eax, eax
        je objtool_LBB3_333
        mov rcx, qword[rbp - 64]
        test rcx, rcx
        lea rax, [objtool_L_str_92]
        cmove rcx, rax
        mov qword[rbp - 64], rcx
        push 105
        pop rax
        mov qword[rbp - 56], rax
        jmp objtool_LBB3_154
objtool_LBB3_443:
        mov r14d, dword[output_format]
        mov eax, r14d
        and eax, -2
        cmp eax, 4
        jne objtool_LBB3_445
        mov dword[hex_output], r14d
objtool_LBB3_445:
        mov r12d, dword[input_format]
        mov eax, r12d
        and eax, -2
        cmp eax, 4
        jne objtool_LBB3_447
        mov dword[hex_input], r12d
        mov eax, r12d
        jmp objtool_LBB3_448
objtool_LBB3_447:
        mov eax, dword[hex_input]
objtool_LBB3_448:
        mov edx, dword[hex_output]
        mov ecx, eax
        or ecx, edx
        setne sil
        mov bl, 1
        cmp dword[rbp - 128], 0
        je objtool_LBB3_450
        xor ecx, ecx
        test sil, sil
        jne objtool_LBB3_499
objtool_LBB3_450:
        cmp edx, 5
        jne objtool_LBB3_473
        xor ecx, ecx
objtool_LBB3_452:
        test eax, eax
        je objtool_LBB3_461
        cmp r14d, 1
        setne dl
        test dl, cl
        jne objtool_LBB3_481
        cmp dword[rule_count], 0
        jne objtool_LBB3_481
        cmp dword[address_count], 0
        jne objtool_LBB3_481
        cmp dword[reverse_group], 0
        jne objtool_LBB3_481
        cmp dword[stride], 0
        jne objtool_LBB3_481
        test byte[elf_rules], 1
        jne objtool_LBB3_481
        test byte[debug_only], 1
        jne objtool_LBB3_481
        cmp dword[dwo], 0
        jne objtool_LBB3_481
objtool_LBB3_461:
        test cl, cl
        jne objtool_LBB3_463
        mov dword[output_format], 1
        push 1
        pop r14
objtool_LBB3_463:
        test eax, eax
        je objtool_LBB3_465
        mov dword[input_format], 1
        push 1
        pop r12
objtool_LBB3_465:
        cmp r12d, 1
        jne objtool_LBB3_483
        mov eax, dword[binary_arch]
        test eax, eax
        je objtool_LBB3_483
        test r14d, r14d
        jne objtool_LBB3_469
        mov dword[output_format], eax
        mov r14d, eax
objtool_LBB3_469:
        cmp r14d, 2
        setne cl
        cmp r14d, 7
        setne dl
        test cl, dl
        jne objtool_LBB3_483
        cmp r14d, eax
        je objtool_LBB3_483
        lea rax, [objtool_L_str_136]
        jmp objtool_LBB3_497
objtool_LBB3_472:
        xor ecx, ecx
        mov bl, 1
        mov r15d, r12d
        jmp objtool_LBB3_499
objtool_LBB3_473:
        cmp byte[srec_force], 0
        jne objtool_LBB3_496
        test byte[srec_length_set], 1
        jne objtool_LBB3_496
        test edx, edx
        sete cl
        cmp r14d, 1
        jne objtool_LBB3_452
        test edx, edx
        jne objtool_LBB3_452
        cmp byte[start_set], 0
        jne objtool_LBB3_480
        cmp byte[start_adjust+8], 0
        mov cl, 1
        je objtool_LBB3_452
        cmp byte[section_adjust+8], 0
        jne objtool_LBB3_452
objtool_LBB3_480:
        lea rax, [objtool_L_str_134]
        jmp objtool_LBB3_497
objtool_LBB3_481:
        lea rax, [objtool_L_str_135]
        jmp objtool_LBB3_497
objtool_LBB3_482:
        xor ecx, ecx
        xor ebx, ebx
        jmp objtool_LBB3_500
objtool_LBB3_483:
        cmp dword[rbp - 128], 0
        je objtool_LBB3_486
        xor ecx, ecx
        cmp r12d, 6
        je objtool_LBB3_499
        cmp r14d, 6
        je objtool_LBB3_499
objtool_LBB3_486:
        call pe_edits
        test eax, eax
        je objtool_LBB3_985
        cmp r12d, 1
        je objtool_LBB3_493
        cmp r14d, 1
        je objtool_LBB3_493
        cmp r12d, 2
        je objtool_LBB3_493
        cmp r12d, 7
        je objtool_LBB3_493
        cmp r14d, 7
        je objtool_LBB3_493
        cmp r14d, 2
        jne objtool_LBB3_985
objtool_LBB3_493:
        lea rax, [objtool_L_str_137]
        jmp objtool_LBB3_497
objtool_LBB3_494:
        xor ecx, ecx
        push 3
        jmp objtool_LBB3_495
objtool_LBB3_496:
        lea rax, [objtool_L_str_133]
objtool_LBB3_497:
        mov qword[option_error], rax
objtool_LBB3_498:
        xor ecx, ecx
objtool_LBB3_499:
        mov dword[rbp - 44], 0
objtool_LBB3_500:
        cmp dword[rbp - 128], 0
        lea rax, [objtool_L_str_1]
        lea r13, [objtool_L_str]
        cmove r13, rax
        test cl, cl
        je objtool_LBB3_512
        cmp dword[response_count], 0
        je objtool_LBB3_512
        mov rdi, qword[output_path]
        test rdi, rdi
        je objtool_LBB3_505
        call response_output
        test eax, eax
        je objtool_LBB3_506
objtool_LBB3_504:
        lea rax, [objtool_L_str_2]
        mov qword[option_error], rax
        jmp objtool_LBB3_513
objtool_LBB3_505:
        call dump_only
        test eax, eax
        je objtool_LBB3_520
objtool_LBB3_506:
        lea r14, [rules+16]
        mov eax, dword[rule_count]
        xor r12d, r12d
objtool_LBB3_507:
        movsxd rcx, eax
        cmp r12, rcx
        jge objtool_LBB3_512
        cmp dword[r14 - 16], 14
        jne objtool_LBB3_511
        mov rdi, qword[r14]
        call response_output
        test eax, eax
        jne objtool_LBB3_504
        mov eax, dword[rule_count]
objtool_LBB3_511:
        inc r12
        add r14, 48
        jmp objtool_LBB3_507
objtool_LBB3_512:
        cmp qword[option_error], 0
        je objtool_LBB3_516
objtool_LBB3_513:
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_3]
        call print
        mov rdi, qword[option_error]
        call print
        lea rdi, [objtool_L_str_4]
objtool_LBB3_514:
        call print
        push 1
        pop r13
objtool_LBB3_515:
        mov eax, r13d
        add rsp, 392
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB3_516:
        mov eax, dword[rbp - 44]
        cmp eax, 1
        je objtool_LBB3_525
        cmp eax, 4
        je objtool_LBB3_523
        cmp eax, 3
        jne objtool_LBB3_973
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_5]
        call print
        xor r13d, r13d
        jmp objtool_LBB3_515
objtool_LBB3_520:
        lea r14, [files]
        xor r12d, r12d
objtool_LBB3_521:
        movsxd rax, dword[file_count]
        cmp r12, rax
        jge objtool_LBB3_506
        mov rdi, qword[r14]
        call response_output
        inc r12
        add r14, 8
        test eax, eax
        je objtool_LBB3_521
        jmp objtool_LBB3_504
objtool_LBB3_523:
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_6]
        call print
        xor r13d, r13d
        cmp dword[rbp - 128], 0
        jne objtool_LBB3_515
        lea rdi, [objtool_L_str_7]
        call print
        jmp objtool_LBB3_515
objtool_LBB3_525:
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
        je objtool_LBB3_984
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
        je objtool_LBB3_528
        movzx ecx, byte[editing]
        shl ecx, 26
        add rax, rcx
        mov qword[name_buffer], rax
        mov edx, dword[prefix_len]
        mov rdi, rax
        call memcpy
objtool_LBB3_528:
        lea r15, [files]
        xor r12d, r12d
        xor eax, eax
        mov qword[rbp - 224], rax
        mov qword[rbp - 232], r13
objtool_LBB3_529:
        movsxd rax, dword[file_count]
        cmp r12, rax
        jge objtool_LBB3_976
        mov qword[rbp - 128], r12
        mov r13, qword[r15 + 8*r12]
        mov r12, qword[output_path]
        call dump_only
        test eax, eax
        sete al
        test r12, r12
        cmove r12, r13
        setne cl
        or cl, al
        mov al, byte[preserve_dates]
        mov byte[rbp - 44], cl
        and al, cl
        and dword[name_conflict], 0
        mov qword[hex_filename], r12
        and qword[transform_error], 0
        mov byte[rbp - 192], al
        cmp al, 1
        jne objtool_LBB3_532
        push 11
        pop rdi
        push 13
        pop rsi
        mov rdx, r13
        lea rcx, [rbp - 416]
        xor r8d, r8d
        call object_call
        lea rbx, [objtool_L_str_194]
        test rax, rax
        jne objtool_LBB3_875
objtool_LBB3_532:
        mov rsi, qword[source_bytes]
        mov rdi, r13
        mov edx, 67108864
        call snapshot
        lea rbx, [objtool_L_str_195]
        test rax, rax
        js objtool_LBB3_875
        mov r14, rax
        mov dword[input_size], r14d
        call pe_edits
        mov ecx, dword[input_format]
        test eax, eax
        jne objtool_LBB3_639
        cmp ecx, 6
        je objtool_LBB3_639
        cmp dword[output_format], 6
        je objtool_LBB3_639
objtool_LBB3_536:
        cmp byte[editing], 0
        jne objtool_LBB3_642
        cmp dword[dumps], 0
        jne objtool_LBB3_642
        cmp dword[map_count], 0
        jne objtool_LBB3_642
objtool_LBB3_539:
        cmp byte[verbose], 1
        jne objtool_LBB3_541
        lea rdi, [objtool_L_str_199]
        call print
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_200]
        call print
        mov rdi, r12
        call print
        lea rdi, [objtool_L_str_4]
        call print
objtool_LBB3_541:
        mov qword[rbp - 56], r12
        cmp dword[input_format], 1
        je objtool_LBB3_650
        mov r12d, dword[input_size]
        cmp r12d, 8
        jb objtool_LBB3_650
        mov rbx, qword[source_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_201]
        call starts
        test eax, eax
        je objtool_LBB3_650
        mov qword[rbp - 64], rbx
        cmp dword[dumps], 0
        lea rax, [objtool_L_str_205]
        jne objtool_LBB3_871
        cmp dword[output_format], 1
        lea rax, [objtool_L_str_206]
        je objtool_LBB3_871
        and qword[archive+16], 0
        xorps xmm0, xmm0
        movups dqword[archive], xmm0
        movups dqword[archive+32], xmm0
        and dword[archive+72], 0
        and qword[archive+64], 0
        movaps xmm0, dqword[objtool_LCPI3_0]
        movups dqword[archive+48], xmm0
        xor eax, eax
        mov qword[rbp - 112], rax
        mov ecx, dword[archive+24]
        xor eax, eax
        mov qword[rbp - 120], rax
        mov dword[rbp - 144], 0
        mov dword[rbp - 160], 0
        mov dword[rbp - 88], 0
        xor eax, eax
        mov qword[rbp - 80], rax
        xor eax, eax
        mov qword[rbp - 136], rax
        push 4
        pop rax
        mov dword[rbp - 96], eax
        push 8
        pop rax
        mov r15d, eax
objtool_LBB3_547:
        mov ebx, r12d
        sub ebx, r15d
        mov qword[rbp - 104], rcx
        jbe objtool_LBB3_702
        mov qword[rbp - 72], r15
        cmp ebx, 60
        jb objtool_LBB3_870
        mov r13d, dword[rbp - 72]
        add r13, qword[rbp - 64]
        cmp byte[r13 + 58], 96
        jne objtool_LBB3_870
        cmp byte[r13 + 59], 10
        jne objtool_LBB3_870
        lea rdi, [r13 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_870
        lea rdi, [r13 + 28]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_870
        lea rdi, [r13 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_870
        lea rdi, [r13 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_870
        lea rdi, [r13 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 348]
        call ar_number
        test eax, eax
        je objtool_LBB3_870
        mov esi, dword[rbp - 348]
        mov eax, esi
        and eax, 1
        lea edx, [rax + rsi]
        add ebx, -60
        cmp edx, ebx
        ja objtool_LBB3_870
        lea rdi, [r13 + 60]
        test eax, eax
        je objtool_LBB3_559
        cmp byte[rdi + rsi], 10
        jne objtool_LBB3_870
objtool_LBB3_559:
        lea rcx, [r13 + 59]
        push 15
        pop rax
        xor r14d, r14d
objtool_LBB3_560:
        cmp r14, 16
        je objtool_LBB3_870
        mov r15d, eax
        inc r14
        dec rax
        cmp byte[r13 + r15], 32
        je objtool_LBB3_560
        cmp r14d, 16
        jne objtool_LBB3_565
        cmp byte[r13], 47
        jne objtool_LBB3_565
        mov r15, qword[rbp - 72]
        cmp r15d, 8
        je objtool_LBB3_569
        jmp objtool_LBB3_570
objtool_LBB3_565:
        mov qword[rbp - 208], rcx
        mov qword[rbp - 168], rdi
        mov qword[rbp - 152], rsi
        mov qword[rbp - 184], rdx
        push 17
        pop rbx
        sub rbx, r14
        mov rdi, r13
        mov esi, ebx
        lea rdx, [objtool_L_str_214]
        call ar_label
        test eax, eax
        je objtool_LBB3_577
        mov r15, qword[rbp - 72]
        cmp r15d, 8
        mov rdx, qword[rbp - 184]
        mov rsi, qword[rbp - 152]
        mov rdi, qword[rbp - 168]
        jne objtool_LBB3_570
        cmp r14d, 16
        je objtool_LBB3_569
        mov dword[archive+48], 8
        push 8
        pop rax
        mov dword[rbp - 96], eax
objtool_LBB3_569:
        mov qword[archive], rdi
        mov dword[archive+24], esi
        mov rax, rdi
        mov qword[rbp - 80], rdi
        jmp objtool_LBB3_617
objtool_LBB3_570:
        cmp qword[rbp - 80], 0
        je objtool_LBB3_870
        cmp dword[rbp - 88], 0
        jne objtool_LBB3_870
        cmp dword[rbp - 96], 4
        jne objtool_LBB3_870
        cmp qword[rbp - 112], 0
        jne objtool_LBB3_870
        cmp r14d, 16
        jne objtool_LBB3_870
        mov rcx, qword[rbp - 104]
        mov eax, ecx
        and eax, 1
        add eax, ecx
        add eax, 68
        cmp dword[rbp - 72], eax
        jne objtool_LBB3_870
        mov qword[archive+8], rdi
        mov dword[archive+28], esi
        mov dword[rbp - 88], 0
        mov rax, rdi
        mov qword[rbp - 112], rdi
        mov rax, qword[rbp - 104]
        mov esi, eax
        push 4
        pop rax
        mov dword[rbp - 96], eax
objtool_LBB3_638:
        mov r15, qword[rbp - 72]
        jmp objtool_LBB3_617
objtool_LBB3_577:
        cmp r14d, 15
        mov rdx, qword[rbp - 184]
        mov rsi, qword[rbp - 152]
        mov r8, qword[rbp - 168]
        jne objtool_LBB3_588
        cmp byte[r13], 47
        jne objtool_LBB3_600
        cmp byte[r13 + 1], 47
        jne objtool_LBB3_600
        cmp qword[rbp - 136], 0
        jne objtool_LBB3_870
        cmp dword[rbp - 120], 0
        jne objtool_LBB3_870
        cmp dword[rbp - 88], 0
        jne objtool_LBB3_870
        mov qword[archive+16], r8
        mov dword[archive+32], esi
        xor eax, eax
objtool_LBB3_584:
        cmp rsi, rax
        je objtool_LBB3_622
        movzx ecx, byte[r8 + rax]
        cmp ecx, 10
        je objtool_LBB3_622
        test ecx, ecx
        je objtool_LBB3_621
        inc rax
        jmp objtool_LBB3_584
objtool_LBB3_588:
        and dword[rbp - 336], 0
        cmp ebx, 3
        jb objtool_LBB3_601
        mov rdi, r13
        lea rsi, [objtool_L_str_212]
        call starts
        test eax, eax
        je objtool_LBB3_601
        cmp qword[rbp - 136], 0
        mov r15, qword[rbp - 72]
        jne objtool_LBB3_870
        cmp qword[rbp - 80], 0
        je objtool_LBB3_593
        cmp dword[rbp - 88], 0
        je objtool_LBB3_870
objtool_LBB3_593:
        lea rdi, [r13 + 3]
        push 14
        pop rsi
        sub esi, r14d
        push 10
        pop rdx
        lea rcx, [rbp - 336]
        call ar_number
        mov rcx, qword[rbp - 152]
        test eax, eax
        je objtool_LBB3_870
        mov eax, dword[rbp - 336]
        mov qword[rbp - 176], rax
        test eax, eax
        je objtool_LBB3_870
        cmp dword[rbp - 176], ecx
        ja objtool_LBB3_870
        cmp dword[rbp - 176], 272
        ja objtool_LBB3_870
        mov rax, qword[rbp - 176]
        mov rdx, qword[rbp - 208]
objtool_LBB3_598:
        mov r14, rax
        sub rax, 1
        jb objtool_LBB3_618
        cmp byte[rdx + r14], 0
        je objtool_LBB3_598
        jmp objtool_LBB3_619
objtool_LBB3_600:
        and dword[rbp - 336], 0
objtool_LBB3_601:
        and dword[archive+60], 0
        push 16
        pop rax
        sub rax, r14
        mov r14, rax
        cmp byte[r13 + r15], 47
        cmovne r14d, ebx
        xor eax, eax
        mov qword[rbp - 176], rax
        mov rbx, r13
        mov r15, qword[rbp - 72]
objtool_LBB3_602:
        cmp byte[r13], 47
        mov qword[rbp - 72], r14
        jne objtool_LBB3_610
        inc r13
        lea esi, [r14 - 1]
        mov rdi, r13
        push 10
        pop rdx
        lea rcx, [rbp - 272]
        call ar_number
        test eax, eax
        je objtool_LBB3_870
        mov eax, dword[rbp - 272]
        cmp eax, dword[rbp - 144]
        jae objtool_LBB3_870
        test rax, rax
        je objtool_LBB3_607
        lea ecx, [rax - 1]
        cmp dword[rbp - 160], 0
        mov rdx, qword[rbp - 136]
        movzx ecx, byte[rdx + rcx]
        mov edx, 0
        push 10
        pop rsi
        cmove edx, esi
        cmp edx, ecx
        jne objtool_LBB3_870
objtool_LBB3_607:
        mov rcx, qword[rbp - 136]
        cmp byte[rcx + rax], 32
        jb objtool_LBB3_870
objtool_LBB3_608:
        cmp dword[rbp - 120], 4096
        mov rsi, qword[rbp - 152]
        mov r8, qword[rbp - 72]
        je objtool_LBB3_870
        mov rcx, qword[rbp - 120]
        mov eax, ecx
        inc ecx
        mov dword[archive+36], ecx
        imul rax, rax, 36
        mov rdi, qword[rbp - 176]
        sub esi, edi
        lea rdx, [archive]
        mov dword[rax + rdx + 76], r15d
        mov dword[rax + rdx + 80], esi
        and dword[rax + rdx + 84], 0
        mov dword[rax + rdx + 88], edi
        mov dword[rax + rdx + 92], r8d
        xorps xmm0, xmm0
        movups dqword[rax + rdx + 96], xmm0
        mov eax, ecx
        mov qword[rbp - 120], rax
        mov rcx, qword[rbp - 104]
        jmp objtool_LBB3_616
objtool_LBB3_610:
        mov rdi, rbx
        mov esi, r14d
        call ar_name
        test eax, eax
        je objtool_LBB3_870
        mov rdi, rbx
        mov esi, r14d
        lea rdx, [objtool_L_str_215]
        call ar_label
        mov dword[rbp - 208], eax
        mov rdi, rbx
        mov esi, r14d
        lea rdx, [objtool_L_str_216]
        call ar_label
        mov r13d, eax
        mov r14b, 1
        test eax, eax
        jne objtool_LBB3_614
        mov rdi, rbx
        mov rsi, qword[rbp - 72]
        lea rdx, [objtool_L_str_217]
        call ar_label
        test eax, eax
        setne r14b
        or eax, dword[rbp - 208]
        jne objtool_LBB3_614
        mov rdi, rbx
        mov rsi, qword[rbp - 72]
        lea rdx, [objtool_L_str_218]
        call ar_label
        test eax, eax
        je objtool_LBB3_608
objtool_LBB3_614:
        cmp r15d, 8
        mov rcx, qword[rbp - 152]
        jne objtool_LBB3_870
        mov rsi, qword[rbp - 176]
        mov eax, esi
        mov rdx, qword[rbp - 168]
        add rdx, rax
        mov qword[archive], rdx
        sub ecx, esi
        mov dword[archive+24], ecx
        movzx eax, r14b
        lea eax, [4*rax + 4]
        mov dword[rbp - 88], eax
        mov dword[archive+40], eax
        mov dword[archive+56], 1
        mov dword[archive+44], esi
        or r13d, dword[rbp - 208]
        mov dword[archive+52], r13d
        mov rax, rdx
        mov qword[rbp - 80], rdx
objtool_LBB3_616:
        mov esi, ecx
        mov rdx, qword[rbp - 184]
objtool_LBB3_617:
        add r15d, edx
        add r15d, 60
        mov ecx, esi
        jmp objtool_LBB3_547
objtool_LBB3_618:
        xor r14d, r14d
objtool_LBB3_619:
        mov rbx, qword[rbp - 168]
        mov dword[archive+56], 1
        mov rax, qword[rbp - 176]
        add eax, r15d
        add eax, 60
        add ecx, r15d
        add ecx, 60
        or ecx, eax
        test cl, 7
        je objtool_LBB3_602
        and dword[archive+60], 0
        jmp objtool_LBB3_602
objtool_LBB3_621:
        mov dword[archive+68], 1
        push 1
        pop rax
        mov dword[rbp - 160], eax
objtool_LBB3_622:
        xor eax, eax
        mov qword[rbp - 120], rax
        xor ebx, ebx
        cmp dword[rbp - 160], 0
        sete bl
        mov r14d, 0
        push 10
        pop rax
        cmove r14d, eax
        neg ebx
        xor ecx, ecx
objtool_LBB3_623:
        cmp ecx, esi
        jae objtool_LBB3_637
        lea eax, [rcx + 1]
        mov edi, ecx
        cmp eax, esi
        jne objtool_LBB3_627
        mov al, byte[r8 + rdi]
        cmp al, r14b
        je objtool_LBB3_637
        cmp al, 10
        je objtool_LBB3_637
objtool_LBB3_627:
        cmp ecx, esi
        mov r15d, esi
        cmova r15d, ecx
        mov rax, rdi
objtool_LBB3_628:
        cmp rax, rsi
        jae objtool_LBB3_632
        cmp byte[r8 + rax], r14b
        je objtool_LBB3_631
        inc rax
        jmp objtool_LBB3_628
objtool_LBB3_631:
        mov r15d, eax
objtool_LBB3_632:
        cmp r15d, esi
        je objtool_LBB3_870
        cmp r15d, ecx
        je objtool_LBB3_870
        cmp dword[rbp - 160], 0
        jne objtool_LBB3_636
        lea eax, [r15 - 1]
        cmp byte[r8 + rax], 47
        jne objtool_LBB3_870
objtool_LBB3_636:
        add rdi, r8
        mov esi, ebx
        sub esi, ecx
        add esi, r15d
        call ar_name
        mov r8, qword[rbp - 168]
        mov rsi, qword[rbp - 152]
        mov rdx, qword[rbp - 184]
        add r15d, eax
        mov ecx, r15d
        test eax, eax
        jne objtool_LBB3_623
        jmp objtool_LBB3_870
objtool_LBB3_637:
        mov eax, esi
        mov dword[rbp - 144], esi
        mov rax, qword[rbp - 104]
        mov esi, eax
        mov dword[rbp - 88], 0
        mov rax, r8
        mov qword[rbp - 136], r8
        jmp objtool_LBB3_638
objtool_LBB3_639:
        lea rbx, [objtool_L_str_196]
        test r14d, -64
        je objtool_LBB3_875
        lea rbx, [objtool_L_str_196]
        cmp ecx, 1
        je objtool_LBB3_875
        mov rax, qword[source_bytes]
        cmp word[rax], 23117
        lea rbx, [objtool_L_str_196]
        je objtool_LBB3_536
        jmp objtool_LBB3_875
objtool_LBB3_642:
        cmp byte[rbp - 44], 0
        je objtool_LBB3_651
        mov rdi, r12
        call writable
        lea rbx, [objtool_L_str_197]
        test eax, eax
        je objtool_LBB3_875
        cmp dword[map_count], 0
        je objtool_LBB3_651
        mov rdi, r12
        lea rsi, [path_a]
        call normalize
        lea rbx, [objtool_L_str_197]
        test eax, eax
        je objtool_LBB3_875
        lea rbx, [map_files]
        xor r14d, r14d
objtool_LBB3_647:
        mov eax, dword[map_count]
        cmp r14, rax
        jae objtool_LBB3_651
        mov rdi, qword[rbx]
        call distinct
        inc r14
        add rbx, 8
        test eax, eax
        jne objtool_LBB3_647
        lea rbx, [objtool_L_str_197]
        jmp objtool_LBB3_875
objtool_LBB3_650:
        mov rdi, r13
        call rewrite_object
        jmp objtool_LBB3_872
objtool_LBB3_651:
        xor ebx, ebx
objtool_LBB3_652:
        movsxd rax, dword[rule_count]
        cmp rbx, rax
        jge objtool_LBB3_674
        imul r14, rbx, 48
        lea rax, [rules]
        cmp dword[r14 + rax], 12
        jl objtool_LBB3_671
        lea r15, [rules]
        mov rdi, qword[r14 + r15 + 16]
        lea rsi, [path_a]
        call normalize
        test eax, eax
        je objtool_LBB3_672
        cmp byte[rbp - 44], 0
        je objtool_LBB3_657
        mov rdi, r12
        call distinct
        test eax, eax
        je objtool_LBB3_672
objtool_LBB3_657:
        lea rax, [r15 + r14]
        cmp dword[rax], 14
        jne objtool_LBB3_671
        mov rdi, r13
        call distinct
        test eax, eax
        je objtool_LBB3_672
        lea rax, [rules]
        add rax, r14
        add rax, 16
        mov rdi, qword[rax]
        call writable
        test eax, eax
        je objtool_LBB3_672
        lea r14, [map_files]
        xor r15d, r15d
objtool_LBB3_661:
        mov eax, dword[map_count]
        cmp r15, rax
        jae objtool_LBB3_663
        mov rdi, qword[r14]
        call distinct
        inc r15
        add r14, 8
        test eax, eax
        jne objtool_LBB3_661
        jmp objtool_LBB3_672
objtool_LBB3_663:
        mov eax, dword[rule_count]
        lea r14, [rules+16]
        xor r15d, r15d
objtool_LBB3_664:
        movsxd rcx, eax
        cmp r15, rcx
        jge objtool_LBB3_671
        mov ecx, dword[r14 - 16]
        lea edx, [rcx - 12]
        cmp edx, 2
        jae objtool_LBB3_668
objtool_LBB3_666:
        mov rdi, qword[r14]
        call distinct
        test eax, eax
        je objtool_LBB3_672
        mov eax, dword[rule_count]
        jmp objtool_LBB3_670
objtool_LBB3_668:
        cmp ecx, 14
        jne objtool_LBB3_670
        cmp r15, rbx
        jb objtool_LBB3_666
objtool_LBB3_670:
        inc r15
        add r14, 48
        jmp objtool_LBB3_664
objtool_LBB3_671:
        inc rbx
        lea r15, [files]
        jmp objtool_LBB3_652
objtool_LBB3_672:
        lea rbx, [objtool_L_str_197]
objtool_LBB3_673:
        lea r15, [files]
        jmp objtool_LBB3_875
objtool_LBB3_674:
        cmp byte[editing], 1
        jne objtool_LBB3_539
        xor r14d, r14d
        xor ebx, ebx
        mov qword[rbp - 56], r12
objtool_LBB3_676:
        movsxd rcx, eax
        cmp r14, rcx
        jge objtool_LBB3_539
        imul rdi, r14, 48
        lea rdx, [rules]
        mov ecx, dword[rdi + rdx]
        and ecx, -2
        cmp ecx, 12
        jne objtool_LBB3_700
        mov eax, ebx
        mov r8, qword[section_bytes]
        mov qword[rbp - 72], rax
        add r8, rax
        cmp byte[rdi + rdx + 46], 0
        mov r12, qword[rdi + rdx + 16]
        mov rsi, 35184372090881
        mov qword[rbp - 64], rdi
        je objtool_LBB3_698
        mov dword[rbp - 104], ebx
        lea rax, [r12 + 1]
        mov rbx, r12
objtool_LBB3_680:
        movzx ecx, byte[rax - 1]
        lea edx, [rcx - 47]
        cmp edx, 45
        ja objtool_LBB3_683
        bt rsi, rdx
        jae objtool_LBB3_683
        mov rbx, rax
        jmp objtool_LBB3_684
objtool_LBB3_683:
        test ecx, ecx
        je objtool_LBB3_685
objtool_LBB3_684:
        inc rax
        jmp objtool_LBB3_680
objtool_LBB3_685:
        mov qword[rbp - 80], r8
        mov rdi, rbx
        call length
        test eax, eax
        je objtool_LBB3_701
        mov qword[rbp - 96], r14
        mov r14d, eax
        and r14d, -4
        mov edx, 67108864
        sub edx, dword[rbp - 104]
        lea ecx, [r14 + 8]
        cmp ecx, edx
        ja objtool_LBB3_701
        mov dword[rbp - 88], eax
        mov dword[rbp - 112], ecx
        mov rsi, qword[result_bytes]
        mov rdi, r12
        mov edx, 67108864
        call snapshot
        test rax, rax
        js objtool_LBB3_701
        add r14d, 4
        mov rcx, qword[result_bytes]
        push -1
        pop r15
        xor edx, edx
        push 8
        pop r8
objtool_LBB3_689:
        cmp rdx, rax
        je objtool_LBB3_694
        movzx esi, byte[rcx + rdx]
        xor r15d, esi
        mov esi, r8d
objtool_LBB3_691:
        sub esi, 1
        jb objtool_LBB3_693
        mov edi, r15d
        shr edi, 1
        and r15d, 1
        neg r15d
        and r15d, -306674912
        xor r15d, edi
        jmp objtool_LBB3_691
objtool_LBB3_693:
        inc rdx
        jmp objtool_LBB3_689
objtool_LBB3_694:
        mov r12d, dword[rbp - 88]
        mov rdi, qword[rbp - 80]
        mov rsi, rbx
        mov rdx, r12
        call memcpy
        mov rsi, qword[rbp - 80]
        add r12, rsi
        mov eax, r14d
        sub eax, dword[rbp - 88]
        xor ecx, ecx
        mov ebx, dword[rbp - 104]
        mov rdx, qword[rbp - 64]
objtool_LBB3_695:
        cmp rax, rcx
        je objtool_LBB3_697
        mov byte[r12 + rcx], 0
        inc rcx
        jmp objtool_LBB3_695
objtool_LBB3_697:
        mov eax, r14d
        not r15d
        mov dword[rsi + rax], r15d
        mov eax, dword[rbp - 112]
        lea r15, [files]
        mov r14, qword[rbp - 96]
        jmp objtool_LBB3_699
objtool_LBB3_698:
        mov edx, 67108864
        sub edx, ebx
        mov rdi, r12
        mov rsi, r8
        call snapshot
        mov rdx, qword[rbp - 64]
        test rax, rax
        js objtool_LBB3_701
objtool_LBB3_699:
        mov rsi, qword[rbp - 72]
        add rsi, qword[section_bytes]
        lea rcx, [rules]
        mov qword[rdx + rcx + 32], rsi
        mov dword[rdx + rcx + 40], eax
        add ebx, eax
        mov eax, dword[rule_count]
        mov r12, qword[rbp - 56]
objtool_LBB3_700:
        inc r14
        jmp objtool_LBB3_676
objtool_LBB3_701:
        lea rbx, [objtool_L_str_198]
        jmp objtool_LBB3_875
objtool_LBB3_702:
        cmp qword[rbp - 80], 0
        je objtool_LBB3_725
        cmp dword[rbp - 88], 0
        je objtool_LBB3_706
        push 1
        pop rdi
        call bsd_check_map
        test eax, eax
        je objtool_LBB3_720
        mov dword[archive+64], 1
        jmp objtool_LBB3_725
objtool_LBB3_706:
        mov ebx, ecx
        lea rax, [objtool_L_str_207]
        sub ebx, dword[rbp - 96]
        jb objtool_LBB3_871
        mov rdi, qword[rbp - 80]
        mov r14d, dword[rbp - 96]
        mov esi, r14d
        xor edx, edx
        call ar_read
        mov esi, eax
        mov eax, ebx
        xor edx, edx
        div r14d
        mov ecx, eax
        lea rax, [objtool_L_str_207]
        mov rdx, rsi
        mov qword[rbp - 88], rsi
        cmp esi, ecx
        mov rcx, qword[rbp - 104]
        ja objtool_LBB3_871
        mov r15d, ecx
        mov rdx, qword[rbp - 88]
        lea r14d, [rdx + 1]
        mov eax, dword[rbp - 96]
        imul r14d, eax
        mov r12d, eax
        mov rax, qword[rbp - 80]
        add r12, rax
        mov edx, edx
        mov qword[rbp - 72], rdx
        xor r13d, r13d
objtool_LBB3_709:
        mov ebx, r14d
        cmp r13, qword[rbp - 72]
        jae objtool_LBB3_859
        cmp r14d, ecx
        jae objtool_LBB3_859
        cmp byte[rax + rbx], 0
        je objtool_LBB3_870
        mov esi, dword[rbp - 96]
        mov edi, esi
        imul edi, r13d
        add rdi, r12
        xor edx, edx
        call ar_read
        mov edi, eax
        call ar_target
        test eax, eax
        je objtool_LBB3_870
        mov rcx, qword[rbp - 104]
        cmp r14d, ecx
        cmovbe r14d, ecx
        mov rax, qword[rbp - 80]
objtool_LBB3_714:
        cmp r15, rbx
        je objtool_LBB3_718
        cmp byte[rax + rbx], 0
        je objtool_LBB3_717
        inc rbx
        jmp objtool_LBB3_714
objtool_LBB3_717:
        mov r14d, ebx
objtool_LBB3_718:
        cmp r14d, r15d
        je objtool_LBB3_870
        inc r14d
        inc r13
        jmp objtool_LBB3_709
objtool_LBB3_720:
        mov eax, dword[archive+36]
        imul rax, rax, 36
        xor ecx, ecx
        lea rdx, [archive]
objtool_LBB3_721:
        cmp rax, rcx
        je objtool_LBB3_723
        mov byte[rcx + rdx + 109], 0
        add rcx, 36
        jmp objtool_LBB3_721
objtool_LBB3_723:
        xor edi, edi
        call bsd_check_map
        mov ecx, eax
objtool_LBB3_724:
        lea rax, [objtool_L_str_207]
        test ecx, ecx
        je objtool_LBB3_871
objtool_LBB3_725:
        mov r14, qword[ar_stage]
        test r14, r14
        jne objtool_LBB3_727
        mov edi, 67108864
        call workspace
        mov r14, rax
        mov qword[ar_stage], rax
        lea rax, [objtool_L_str_208]
        test r14, r14
        je objtool_LBB3_871
objtool_LBB3_727:
        mov rsi, qword[archive+16]
        test rsi, rsi
        mov qword[rbp - 160], r14
        je objtool_LBB3_729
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
        lea ecx, [rbx + rax]
        add ecx, 60
        jmp objtool_LBB3_730
objtool_LBB3_729:
        xor ecx, ecx
objtool_LBB3_730:
        lea r14, [archive]
        xor r12d, r12d
        mov rdi, qword[rbp - 64]
objtool_LBB3_731:
        mov qword[rbp - 104], rcx
        mov eax, dword[archive+36]
        mov ecx, ecx
        mov qword[rbp - 72], rcx
        cmp r12, rax
        jae objtool_LBB3_835
        imul r13, r12, 36
        mov ecx, dword[r13 + r14 + 76]
        mov eax, dword[r13 + r14 + 88]
        mov qword[rbp - 96], rcx
        add rcx, rdi
        mov qword[rbp - 88], rcx
        lea r15, [rax + rcx + 60]
        mov qword[source_bytes], r15
        mov ebx, dword[r13 + r14 + 80]
        mov dword[input_size], ebx
        cmp rbx, 4
        jb objtool_LBB3_734
        mov eax, dword[r15]
        cmp eax, 1179403647
        sete dl
        jmp objtool_LBB3_736
objtool_LBB3_734:
        cmp ebx, 2
        jb objtool_LBB3_740
        movzx eax, word[r15]
        xor edx, edx
objtool_LBB3_736:
        cmp ax, -31132
        je objtool_LBB3_738
        movzx eax, ax
        cmp eax, 332
        jne objtool_LBB3_741
objtool_LBB3_738:
        mov cl, 1
        test dl, dl
        jne objtool_LBB3_764
        xor r14d, r14d
        jmp objtool_LBB3_770
objtool_LBB3_740:
        mov dword[rbp - 120], 0
        jmp objtool_LBB3_742
objtool_LBB3_741:
        mov dword[rbp - 120], edx
objtool_LBB3_742:
        call big_object
        test eax, eax
        setne cl
        mov r10, rbx
        cmp r10d, 4
        jb objtool_LBB3_762
        test eax, eax
        jne objtool_LBB3_762
        cmp dword[r15], -65536
        jne objtool_LBB3_762
        cmp r10d, 20
        jb objtool_LBB3_857
        mov qword[rbp - 136], r10
        cmp word[r15 + 4], 0
        jne objtool_LBB3_857
        movzx edi, word[r15 + 6]
        call coff_target
        test eax, eax
        je objtool_LBB3_857
        mov eax, dword[r15 + 12]
        mov rsi, qword[rbp - 136]
        lea ecx, [rsi - 20]
        cmp eax, ecx
        ja objtool_LBB3_857
        add rax, 20
        mov ecx, esi
        sub ecx, eax
        jne objtool_LBB3_798
objtool_LBB3_750:
        mov qword[rbp - 144], r13
        mov qword[rbp - 112], r12
        mov qword[rbp - 80], r15
        movzx edx, word[r15 + 18]
        cmp edx, 19
        ja objtool_LBB3_918
        mov ecx, edx
        and ecx, 3
        mov dword[rbp - 152], ecx
        cmp ecx, 3
        je objtool_LBB3_918
        cmp dx, 3
        mov r10, qword[rbp - 80]
        ja objtool_LBB3_754
        cmp word[r10 + 16], 0
        je objtool_LBB3_918
objtool_LBB3_754:
        and edx, -4
        xor ecx, ecx
        cmp edx, 16
        sete cl
        or ecx, 2
        mov edx, eax
        xor esi, esi
        push 20
        pop rdi
objtool_LBB3_755:
        cmp esi, ecx
        je objtool_LBB3_804
        mov r9d, edi
        cmp edi, eax
        mov r8d, eax
        cmova r8d, edi
objtool_LBB3_757:
        cmp r9, rdx
        jae objtool_LBB3_761
        cmp byte[r10 + r9], 0
        je objtool_LBB3_760
        inc r9
        jmp objtool_LBB3_757
objtool_LBB3_760:
        mov r8d, r9d
objtool_LBB3_761:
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
        jne objtool_LBB3_755
        jmp objtool_LBB3_834
objtool_LBB3_762:
        test eax, eax
        sete al
        mov esi, dword[rbp - 120]
        mov edx, esi
        not dl
        test dl, al
        mov r9, qword[rbp - 104]
        jne objtool_LBB3_766
        test sil, sil
        je objtool_LBB3_768
objtool_LBB3_764:
        mov eax, dword[input_format]
        cmp eax, 3
        je objtool_LBB3_833
        mov r14b, 1
        cmp eax, 8
        jne objtool_LBB3_769
        jmp objtool_LBB3_833
objtool_LBB3_766:
        cmp byte[r13 + r14 + 109], 0
        jne objtool_LBB3_889
        mov qword[rbp - 112], r12
        xor ecx, ecx
        xor edi, edi
        mov r11, qword[rbp - 96]
        mov rbx, qword[rbp - 64]
        jmp objtool_LBB3_782
objtool_LBB3_768:
        xor r14d, r14d
objtool_LBB3_769:
        test cl, cl
        je objtool_LBB3_772
objtool_LBB3_770:
        mov eax, dword[input_format]
        cmp eax, 2
        je objtool_LBB3_833
        mov bl, 1
        cmp eax, 7
        jne objtool_LBB3_773
        jmp objtool_LBB3_833
objtool_LBB3_772:
        xor ebx, ebx
objtool_LBB3_773:
        xor edi, edi
        call rewrite_object
        test rax, rax
        jne objtool_LBB3_871
        mov r15, qword[result_bytes]
        mov r10d, dword[used]
        test bl, bl
        mov r9, qword[rbp - 104]
        mov edi, r14d
        mov qword[rbp - 112], r12
        je objtool_LBB3_776
        mov eax, dword[coff_width]
        lea r14, [archive]
        mov byte[r13 + r14 + 108], al
        lea rcx, [r15 + 8]
        lea rdx, [r15 + 48]
        cmp eax, 20
        cmove rcx, rdx
        mov edx, dword[rcx]
        mov dword[r13 + r14 + 96], edx
        mov ecx, dword[rcx + 4]
        mov dword[r13 + r14 + 100], ecx
        imul ecx, eax
        add ecx, edx
        mov dword[r13 + r14 + 104], ecx
        mov cl, 1
        mov rbx, qword[rbp - 64]
        mov r11, qword[rbp - 96]
        jmp objtool_LBB3_782
objtool_LBB3_776:
        mov eax, dword[symtab]
        test rax, rax
        mov rbx, qword[rbp - 64]
        je objtool_LBB3_779
        mov rcx, qword[new_index]
        mov esi, dword[rcx + 4*rax]
        test rsi, rsi
        mov r11, qword[rbp - 96]
        je objtool_LBB3_780
        mov rdi, qword[new_sections]
        shl rsi, 6
        mov eax, dword[rdi + rsi + 24]
        lea rcx, [archive]
        mov r12, rbx
        mov rbx, rcx
        mov dword[r13 + rcx + 96], eax
        mov ecx, dword[elf32]
        mov byte[r13 + rbx + 111], cl
        mov rax, qword[rdi + rsi + 32]
        xor edx, edx
        test ecx, ecx
        sete dl
        lea r8, [8*rdx + 16]
        xor ecx, ecx
        xor edx, edx
        div r8
        mov dword[r13 + rbx + 100], eax
        mov eax, dword[rdi + rsi + 40]
        shl rax, 6
        mov eax, dword[rdi + rax + 24]
        mov edi, r14d
        mov r14, rbx
        mov rbx, r12
        mov dword[r13 + r14 + 104], eax
        jmp objtool_LBB3_782
objtool_LBB3_779:
        xor ecx, ecx
        mov r11, qword[rbp - 96]
        jmp objtool_LBB3_781
objtool_LBB3_780:
        xor ecx, ecx
objtool_LBB3_781:
        lea r14, [archive]
objtool_LBB3_782:
        mov qword[rbp - 80], r15
        lea r8, [rbx + r11]
        add r8, 60
        lea r15, [r14 + r13]
        add r15, 88
        mov eax, dword[archive+60]
        mov edx, r10d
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
        mov rsi, qword[rbp - 88]
        cmove r8, rsi
        mov qword[rbp - 120], r8
        cmp dword[archive+56], 0
        je objtool_LBB3_784
        mov eax, dword[r13 + r14 + 92]
        push 4
        pop rdx
        sub edx, r9d
        sub edx, eax
        and edx, 7
        add edx, eax
        mov dword[r15], edx
objtool_LBB3_784:
        add edx, r12d
        add edx, r10d
        mov eax, edx
        and eax, 1
        lea ecx, [rax + rdx]
        add ecx, 60
        mov eax, 67108864
        sub eax, r9d
        mov dword[rbp - 96], ecx
        cmp ecx, eax
        ja objtool_LBB3_856
        mov rbx, r10
        lea rax, [archive]
        mov dword[r13 + rax + 84], r9d
        mov rax, qword[ar_stage]
        mov r14, qword[rbp - 72]
        mov qword[rbp - 160], rax
        add r14, rax
        mov rdi, r14
        call ar_header
        cmp dword[r15], 0
        je objtool_LBB3_793
        mov rdi, r14
        lea rsi, [objtool_L_str_212]
        mov qword[rbp - 72], r14
        push 3
        pop r14
        mov rdx, r14
        call memcpy
        mov rax, qword[rbp - 72]
        lea rdi, [rax + 3]
        mov rax, r14
        mov r14, qword[rbp - 72]
objtool_LBB3_787:
        cmp rax, 16
        je objtool_LBB3_789
        mov byte[r14 + rax], 32
        inc rax
        jmp objtool_LBB3_787
objtool_LBB3_789:
        mov esi, dword[r15]
        call ar_decimal
        lea rdi, [r14 + 60]
        lea rax, [archive]
        mov r14d, dword[r13 + rax + 92]
        mov rsi, qword[rbp - 120]
        mov rdx, r14
        call memcpy
        mov rax, qword[rbp - 72]
        add rax, r14
        add rax, 60
        mov ecx, dword[r15]
        sub ecx, r14d
        xor edx, edx
objtool_LBB3_790:
        cmp rcx, rdx
        je objtool_LBB3_792
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB3_790
objtool_LBB3_792:
        mov eax, dword[r15]
        mov r14, qword[rbp - 72]
        jmp objtool_LBB3_794
objtool_LBB3_793:
        xor eax, eax
objtool_LBB3_794:
        mov eax, eax
        lea rdi, [r14 + rax]
        add rdi, 60
        mov ebx, ebx
        mov rsi, qword[rbp - 80]
        mov rdx, rbx
        call memcpy
        mov eax, dword[r15]
        add rax, r14
        add rax, 60
        add rax, rbx
        mov ecx, r12d
        xor edx, edx
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 104]
        mov r12, qword[rbp - 112]
objtool_LBB3_795:
        cmp rcx, rdx
        je objtool_LBB3_797
        mov byte[rax + rdx], 10
        inc rdx
        jmp objtool_LBB3_795
objtool_LBB3_797:
        mov eax, dword[rbp - 96]
        add eax, esi
        inc r12
        mov ecx, eax
        lea r14, [archive]
        jmp objtool_LBB3_731
objtool_LBB3_798:
        test sil, 7
        jne objtool_LBB3_922
        cmp ecx, 7
        ja objtool_LBB3_922
        cmp dword[archive+60], 0
        je objtool_LBB3_922
        mov rdx, r15
        mov rcx, rax
        mov rdx, qword[rbp - 136]
objtool_LBB3_802:
        cmp rcx, rdx
        jae objtool_LBB3_750
        cmp byte[r15 + rcx], 10
        lea rcx, [rcx + 1]
        je objtool_LBB3_802
        jmp objtool_LBB3_855
objtool_LBB3_804:
        cmp edi, eax
        jne objtool_LBB3_927
        cmp dword[address_count], 0
        jne objtool_LBB3_921
        cmp byte[section_adjust+8], 0
        jne objtool_LBB3_921
        cmp byte[start_set], 0
        jne objtool_LBB3_921
        cmp byte[start_adjust+8], 0
        jne objtool_LBB3_921
        cmp byte[extract_symbol], 0
        jne objtool_LBB3_928
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB3_929
        mov eax, dword[input_format]
        cmp eax, 2
        je objtool_LBB3_919
        cmp eax, 7
        je objtool_LBB3_919
        mov eax, dword[output_format]
        cmp eax, 2
        je objtool_LBB3_919
        cmp eax, 7
        je objtool_LBB3_919
        test byte[elf_rules], 1
        jne objtool_LBB3_919
        test byte[debug_only], 1
        jne objtool_LBB3_919
        cmp dword[dwo], 0
        jne objtool_LBB3_919
        test byte[editing], 1
        jne objtool_LBB3_919
        cmp dword[debug_mode], 0
        jne objtool_LBB3_919
        mov rax, qword[rbp - 80]
        lea r15, [rax + 20]
        mov rbx, qword[result_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_230]
        push 6
        pop rdx
        call memcpy
        mov r12, rbx
        add rbx, 6
        mov rdi, r15
        call length
        lea edx, [rax + 1]
        mov rdi, rbx
        mov r14, r15
        mov rsi, r15
        call memcpy
        cmp dword[prefix_len], 0
        jne objtool_LBB3_920
        push 4
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        jne objtool_LBB3_920
        push 4
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        jne objtool_LBB3_920
        mov eax, dword[rule_count]
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        imul rax, rax, 48
        mov qword[rbp - 160], rax
        xor r13d, r13d
objtool_LBB3_824:
        cmp qword[rbp - 160], r13
        lea rax, [rules]
        je objtool_LBB3_832
        cmp dword[r13 + rax], 6
        jne objtool_LBB3_831
        lea rax, [rules]
        mov r15, qword[r13 + rax + 8]
        mov rbx, qword[r13 + rax + 16]
        mov rdi, r15
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_831
        mov rdi, r14
        mov rsi, r15
        call same
        test eax, eax
        jne objtool_LBB3_858
        mov rdi, r12
        mov rsi, r15
        call same
        test eax, eax
        jne objtool_LBB3_858
        mov rdi, r14
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_858
        mov rdi, r12
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_858
objtool_LBB3_831:
        add r13, 48
        jmp objtool_LBB3_824
objtool_LBB3_832:
        mov eax, dword[rbp - 152]
        inc al
        lea r14, [archive]
        mov r13, qword[rbp - 144]
        mov byte[r13 + r14 + 110], al
        mov dword[archive+72], 1
        xor ecx, ecx
        mov rbx, qword[rbp - 64]
        mov r9, qword[rbp - 104]
        mov r15, qword[rbp - 80]
        mov r10, qword[rbp - 136]
        mov r11, qword[rbp - 96]
        mov edi, dword[rbp - 120]
        jmp objtool_LBB3_782
objtool_LBB3_833:
        lea rax, [objtool_L_str_209]
        jmp objtool_LBB3_871
objtool_LBB3_834:
        lea rax, [objtool_L_str_224]
        jmp objtool_LBB3_871
objtool_LBB3_835:
        mov rdi, qword[result_bytes]
        mov qword[rbp - 112], rdi
        lea rsi, [objtool_L_str_201]
        push 8
        pop rdx
        call memcpy
        cmp qword[archive], 0
        push 8
        pop rax
        mov dword[rbp - 80], eax
        je objtool_LBB3_957
        cmp byte[all], 1
        jne objtool_LBB3_840
        cmp dword[add_count], 0
        jne objtool_LBB3_840
        cmp dword[archive+72], 0
        jne objtool_LBB3_840
        cmp qword[archive+8], 0
        mov dword[rbp - 80], eax
        je objtool_LBB3_957
objtool_LBB3_840:
        cmp dword[dwo], 2
        mov dword[rbp - 80], eax
        je objtool_LBB3_957
        mov ecx, dword[archive+40]
        mov rax, qword[rbp - 112]
        add rax, 8
        mov qword[rbp - 144], rax
        mov eax, dword[archive+48]
        mov qword[rbp - 184], rax
        mov rax, rcx
        mov qword[rbp - 96], rcx
        test rcx, rcx
        je objtool_LBB3_843
        mov rax, qword[rbp - 64]
        lea rsi, [rax + 8]
        mov edx, dword[archive+44]
        add edx, 60
        mov rdi, qword[rbp - 144]
        call memcpy
objtool_LBB3_843:
        cmp qword[archive+8], 0
        je objtool_LBB3_845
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
objtool_LBB3_845:
        mov eax, dword[archive+44]
        cmp qword[rbp - 96], 0
        je objtool_LBB3_891
        mov ecx, eax
        and ecx, 7
        cmp ecx, 4
        je objtool_LBB3_891
        mov rsi, qword[rbp - 64]
        lea rdx, [rsi + 60]
        test eax, eax
        push 16
        pop rcx
        cmove eax, ecx
        cmove rdx, rsi
        lea rsi, [rdx + 8]
        add rdx, 7
        mov r8, 140741783322625
objtool_LBB3_848:
        mov rcx, rax
        sub rax, 1
        jb objtool_LBB3_852
        movzx edi, byte[rdx + rcx]
        cmp rdi, 47
        ja objtool_LBB3_851
        bt r8, rdi
        jb objtool_LBB3_848
objtool_LBB3_851:
        cmp ecx, 21
        jae objtool_LBB3_937
objtool_LBB3_852:
        mov dword[archive+44], 20
        mov rax, qword[rbp - 112]
        lea rdi, [rax + 68]
        xor eax, eax
objtool_LBB3_853:
        cmp rax, 20
        je objtool_LBB3_890
        mov byte[rdi + rax], 0
        inc rax
        jmp objtool_LBB3_853
objtool_LBB3_855:
        lea rax, [objtool_L_str_222]
        jmp objtool_LBB3_871
objtool_LBB3_856:
        lea rax, [objtool_L_str_211]
        jmp objtool_LBB3_871
objtool_LBB3_857:
        lea rax, [objtool_L_str_220]
        jmp objtool_LBB3_871
objtool_LBB3_858:
        lea rax, [objtool_L_str_232]
        jmp objtool_LBB3_871
objtool_LBB3_859:
        lea rax, [objtool_L_str_207]
        cmp r13, qword[rbp - 72]
        jb objtool_LBB3_871
        cmp r14d, ecx
        jne objtool_LBB3_925
objtool_LBB3_861:
        mov r14, qword[archive+8]
        test r14, r14
        je objtool_LBB3_725
        mov ecx, dword[archive+28]
        mov eax, dword[archive+36]
        mov qword[rbp - 104], rax
        lea edx, [4*rax + 8]
        lea rax, [objtool_L_str_207]
        mov dword[rbp - 96], ecx
        mov qword[rbp - 112], rdx
        cmp ecx, edx
        jb objtool_LBB3_871
        lea rax, [objtool_L_str_207]
        mov rcx, qword[rbp - 104]
        cmp dword[r14], ecx
        jne objtool_LBB3_871
        mov rax, qword[rbp - 104]
        lea ecx, [4*rax]
        mov esi, ecx
        lea rax, [objtool_L_str_207]
        mov rdx, qword[rbp - 88]
        mov qword[rbp - 160], rsi
        cmp dword[r14 + rsi + 4], edx
        jne objtool_LBB3_871
        lea rax, [objtool_L_str_207]
        cmp dword[rbp - 88], 8388608
        ja objtool_LBB3_871
        mov edx, dword[rbp - 96]
        sub edx, ecx
        add edx, -8
        shr edx, 1
        lea rax, [objtool_L_str_207]
        cmp edx, dword[rbp - 88]
        jb objtool_LBB3_871
        mov rax, qword[rbp - 104]
        lea rax, [4*rax + 4]
        xor ecx, ecx
        lea rdx, [archive+76]
objtool_LBB3_868:
        lea rsi, [rcx + 4]
        cmp rax, rsi
        je objtool_LBB3_959
        lea rdi, [rdx + 36]
        and ecx, -4
        mov r8d, dword[r14 + rcx + 4]
        mov rcx, rsi
        cmp r8d, dword[rdx]
        mov rdx, rdi
        je objtool_LBB3_868
objtool_LBB3_870:
        lea rax, [objtool_L_str_207]
objtool_LBB3_871:
        mov rcx, qword[rbp - 64]
        mov qword[source_bytes], rcx
        lea r15, [files]
objtool_LBB3_872:
        mov rbx, qword[address_error]
        test rbx, rbx
        mov r12, qword[rbp - 56]
        jne objtool_LBB3_875
        mov rbx, qword[transform_error]
        test rbx, rbx
        jne objtool_LBB3_875
        mov rbx, rax
        test rax, rax
        je objtool_LBB3_878
objtool_LBB3_875:
        cmp dword[name_conflict], 0
        lea rax, [objtool_L_str_13]
        cmovne rbx, rax
        test rbx, rbx
        mov r13, qword[rbp - 232]
        mov r12, qword[rbp - 128]
        je objtool_LBB3_877
        mov rdi, r13
        call print
        lea r14, [objtool_L_str_3]
        mov rdi, r14
        call print
        mov rdi, qword[r15 + 8*r12]
        call print
        mov rdi, r14
        call print
        mov rdi, rbx
        call print
        lea rdi, [objtool_L_str_4]
        call print
        push 1
        pop rax
        mov qword[rbp - 224], rax
objtool_LBB3_877:
        inc r12
        jmp objtool_LBB3_529
objtool_LBB3_878:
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
objtool_LBB3_879:
        movsxd rax, dword[rule_count]
        cmp r15, rax
        jge objtool_LBB3_883
        cmp dword[r14 - 40], 14
        jne objtool_LBB3_882
        mov rdi, qword[r14 - 24]
        mov rsi, qword[r14 - 8]
        mov edx, dword[r14]
        call publish
        test eax, eax
        je objtool_LBB3_888
objtool_LBB3_882:
        inc r15
        add r14, 48
        jmp objtool_LBB3_879
objtool_LBB3_883:
        cmp byte[rbp - 44], 0
        lea r15, [files]
        je objtool_LBB3_885
        mov edx, dword[used]
        mov rdi, r12
        mov rsi, rbx
        call publish
        lea rbx, [objtool_L_str_203]
        test eax, eax
        je objtool_LBB3_875
objtool_LBB3_885:
        cmp byte[rbp - 192], 0
        je objtool_LBB3_887
        push 11
        pop rdi
        push 12
        pop rsi
        mov rdx, r12
        lea rcx, [rbp - 416]
        mov r8, rsi
        call object_call
        lea rbx, [objtool_L_str_204]
        test rax, rax
        jne objtool_LBB3_875
objtool_LBB3_887:
        xor ebx, ebx
        jmp objtool_LBB3_875
objtool_LBB3_888:
        lea rbx, [objtool_L_str_202]
        jmp objtool_LBB3_673
objtool_LBB3_889:
        lea rax, [objtool_L_str_210]
        jmp objtool_LBB3_871
objtool_LBB3_890:
        mov edx, ecx
        call memcpy
        mov rdi, qword[rbp - 144]
        lea rsi, [objtool_L_str_233]
        push 16
        pop rdx
        call memcpy
        mov eax, dword[archive+44]
objtool_LBB3_891:
        mov rcx, qword[rbp - 112]
        lea rdx, [rcx + 68]
        mov qword[rbp - 384], rdx
        mov eax, eax
        and dword[rbp - 188], 0
        add rax, rcx
        add rax, 68
        mov qword[rbp - 216], rax
        and dword[rbp - 196], 0
        mov rax, qword[new_symbols]
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 160]
        add rax, 60
        mov qword[rbp - 136], rax
        mov eax, dword[archive+36]
        mov qword[rbp - 120], rax
        xor eax, eax
objtool_LBB3_892:
        cmp rax, qword[rbp - 120]
        jae objtool_LBB3_923
        mov qword[rbp - 80], rax
        imul r14, rax, 36
        lea rcx, [archive]
        mov eax, dword[r14 + rcx + 84]
        mov ebx, dword[r14 + rcx + 88]
        add rax, qword[rbp - 136]
        add rbx, rax
        cmp byte[r14 + rcx + 110], 0
        je objtool_LBB3_898
        add rbx, 20
        mov dword[rsp], 1
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 188]
        lea rcx, [rbp - 196]
        mov r8, qword[rbp - 80]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB3_937
        lea rax, [archive]
        add rax, r14
        add rax, 110
        cmp byte[rax], 2
        je objtool_LBB3_897
        and dword[rsp], 0
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 188]
        lea rcx, [rbp - 196]
        mov r8, qword[rbp - 80]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB3_937
objtool_LBB3_897:
        mov rax, qword[rbp - 80]
        inc rax
        jmp objtool_LBB3_892
objtool_LBB3_898:
        lea rax, [archive]
        lea r13, [r14 + rax]
        add r13, 108
        mov r14d, dword[r13 - 12]
        mov r15d, dword[r13 - 8]
        add r14, rbx
        mov r12d, dword[r13 - 4]
        add r12, rbx
        xor edx, edx
objtool_LBB3_899:
        cmp edx, r15d
        jae objtool_LBB3_897
        movzx eax, byte[r13]
        test eax, eax
        je objtool_LBB3_903
        mov edi, edx
        imul edi, eax
        add rdi, r14
        cmp eax, 20
        jne objtool_LBB3_909
        mov ecx, dword[rdi + 12]
        push -2
        pop rsi
        jmp objtool_LBB3_910
objtool_LBB3_903:
        lea ebx, [rdx + 1]
        movzx ecx, byte[r13 + 3]
        lea rdi, [rbp - 272]
        mov rsi, r14
        call read_symbol
        cmp word[rbp - 266], 0
        je objtool_LBB3_917
        movzx eax, byte[rbp - 268]
        mov ecx, eax
        and ecx, 15
        cmp ecx, 3
        je objtool_LBB3_917
        cmp ecx, 4
        je objtool_LBB3_917
        shr eax, 4
        cmp eax, 10
        ja objtool_LBB3_917
        mov ecx, 1030
        bt ecx, eax
        jae objtool_LBB3_917
        mov eax, dword[rbp - 272]
        add rax, r12
        jmp objtool_LBB3_915
objtool_LBB3_909:
        movzx ecx, word[rdi + 12]
        mov esi, 65534
objtool_LBB3_910:
        movzx r8d, byte[rax + rdi - 1]
        lea ebx, [rdx + r8]
        inc ebx
        add eax, -2
        cmp byte[rdi + rax], 2
        jne objtool_LBB3_917
        cmp ecx, esi
        je objtool_LBB3_917
        test ecx, ecx
        jne objtool_LBB3_914
        cmp dword[rdi + 8], 0
        je objtool_LBB3_917
objtool_LBB3_914:
        mov rsi, r12
        mov edx, dword[r12]
        lea rcx, [rbp - 348]
        call coff_symbol
        test rax, rax
        je objtool_LBB3_937
objtool_LBB3_915:
        cmp byte[rax], 0
        je objtool_LBB3_917
        and dword[rsp], 0
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 188]
        lea rcx, [rbp - 196]
        mov r8, qword[rbp - 80]
        mov r9, rax
        call ar_export
        test eax, eax
        je objtool_LBB3_937
objtool_LBB3_917:
        mov edx, ebx
        jmp objtool_LBB3_899
objtool_LBB3_918:
        lea rax, [objtool_L_str_223]
        jmp objtool_LBB3_871
objtool_LBB3_919:
        lea rax, [objtool_L_str_229]
        jmp objtool_LBB3_871
objtool_LBB3_920:
        lea rax, [objtool_L_str_231]
        jmp objtool_LBB3_871
objtool_LBB3_921:
        lea rax, [objtool_L_str_226]
        jmp objtool_LBB3_871
objtool_LBB3_922:
        lea rax, [objtool_L_str_221]
        jmp objtool_LBB3_871
objtool_LBB3_923:
        cmp qword[rbp - 96], 0
        je objtool_LBB3_930
        mov rax, qword[rbp - 96]
        lea ecx, [rax + rax]
        mov eax, dword[rbp - 188]
        lea r14d, [rax + 1]
        jmp objtool_LBB3_931
objtool_LBB3_925:
        inc r14d
        lea rax, [objtool_L_str_207]
        cmp r14d, ecx
        jne objtool_LBB3_871
        mov rax, qword[rbp - 80]
        cmp byte[rax + rbx], 0
        lea rax, [objtool_L_str_207]
        jne objtool_LBB3_871
        jmp objtool_LBB3_861
objtool_LBB3_927:
        lea rax, [objtool_L_str_225]
        jmp objtool_LBB3_871
objtool_LBB3_928:
        lea rax, [objtool_L_str_227]
        jmp objtool_LBB3_871
objtool_LBB3_929:
        lea rax, [objtool_L_str_228]
        jmp objtool_LBB3_871
objtool_LBB3_930:
        mov eax, dword[rbp - 188]
        lea ecx, [rax + 1]
        mov rdx, qword[rbp - 184]
        mov r14d, edx
objtool_LBB3_931:
        imul r14d, ecx
        mov ecx, dword[archive+44]
        mov edi, dword[rbp - 196]
        mov qword[rbp - 368], rcx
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
        mov qword[rbp - 376], rsi
        add edx, esi
        mov r8d, edx
        and r8d, 1
        add r8d, edx
        lea ecx, [rax + rax]
        mov qword[rbp - 360], rcx
        mov rsi, qword[rbp - 120]
        lea ebx, [rcx + 4*rsi]
        lea ecx, [rbx + rdi]
        mov rsi, qword[archive+8]
        mov qword[rbp - 240], rdi
        and edi, 1
        test rsi, rsi
        lea edi, [rdi + rcx + 136]
        push 68
        pop rcx
        cmove edi, ecx
        mov dword[rbp - 248], r8d
        add edi, r8d
        mov ecx, 67108864
        mov dword[rbp - 80], edi
        sub ecx, edi
        jb objtool_LBB3_937
        cmp ecx, dword[rbp - 104]
        jb objtool_LBB3_937
        test rsi, rsi
        mov rdi, qword[rbp - 144]
        cmovne rsi, rdi
        mov eax, eax
        mov qword[rbp - 168], rax
        cmp qword[rbp - 96], 0
        cmovne rsi, rdi
        call ar_header
        cmp dword[archive+52], 0
        je objtool_LBB3_935
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 168]
        mov rdx, qword[rbp - 64]
        call ar_sort
objtool_LBB3_935:
        mov eax, r14d
        mov qword[rbp - 152], rax
        cmp qword[rbp - 96], 0
        je objtool_LBB3_938
        mov edx, dword[archive+64]
        mov r14, qword[rbp - 96]
        lea esi, [r14 + r14]
        mov rax, qword[rbp - 168]
        mov ecx, eax
        mov qword[rbp - 208], rsi
        imul ecx, esi
        mov r15, qword[rbp - 216]
        mov rdi, r15
        mov esi, r14d
        call ar_store
        mov rax, qword[rbp - 152]
        lea rdi, [r15 + rax]
        sub rdi, r14
        mov edx, dword[archive+64]
        mov esi, r14d
        mov rcx, qword[rbp - 240]
        call ar_store
        mov qword[rbp - 176], r14
        jmp objtool_LBB3_941
objtool_LBB3_937:
        lea rax, [objtool_L_str_213]
        jmp objtool_LBB3_871
objtool_LBB3_938:
        cmp dword[rbp - 184], 8
        jne objtool_LBB3_940
        mov rdi, qword[rbp - 144]
        lea rsi, [objtool_L_str_214]
        push 7
        pop rdx
        call memcpy
objtool_LBB3_940:
        xor eax, eax
        mov qword[rbp - 208], rax
        mov rdi, qword[rbp - 216]
        mov rsi, qword[rbp - 184]
        xor edx, edx
        mov rcx, qword[rbp - 168]
        call ar_store
        xor eax, eax
        mov qword[rbp - 176], rax
objtool_LBB3_941:
        mov rax, qword[rbp - 240]
        add eax, ebx
        add eax, 8
        mov dword[rbp - 244], eax
        mov rcx, qword[rbp - 216]
        mov rax, qword[rbp - 176]
        add rax, rcx
        mov qword[rbp - 400], rax
        mov rax, qword[rbp - 184]
        add rax, rcx
        mov qword[rbp - 392], rax
        add qword[rbp - 152], rcx
        xor eax, eax
        mov qword[rbp - 120], rax
        mov eax, dword[archive+64]
        mov dword[rbp - 216], eax
        mov dword[rbp - 144], 0
        xor r13d, r13d
        xor eax, eax
        mov qword[rbp - 136], rax
objtool_LBB3_942:
        cmp qword[rbp - 168], r13
        je objtool_LBB3_947
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 8*r13 + 4]
        imul rax, rax, 36
        lea rcx, [archive]
        mov r15d, dword[rax + rcx + 84]
        add r15d, dword[rbp - 80]
        cmp qword[rbp - 96], 0
        je objtool_LBB3_945
        mov r12d, dword[rbp - 120]
        add r12, qword[rbp - 400]
        mov rdi, r12
        mov rbx, qword[rbp - 96]
        mov esi, ebx
        mov r14d, dword[rbp - 216]
        mov edx, r14d
        mov rcx, qword[rbp - 136]
        call ar_store
        add r12, qword[rbp - 176]
        mov rdi, r12
        mov esi, ebx
        mov edx, r14d
        jmp objtool_LBB3_946
objtool_LBB3_945:
        mov edi, dword[rbp - 144]
        add rdi, qword[rbp - 392]
        mov rsi, qword[rbp - 184]
        xor edx, edx
objtool_LBB3_946:
        mov ecx, r15d
        call ar_store
        mov rax, qword[rbp - 88]
        mov r15d, dword[rax + 8*r13]
        add r15, qword[rbp - 64]
        mov rdi, r15
        call length
        mov r12d, eax
        lea edx, [r12 + 1]
        mov rbx, qword[rbp - 136]
        mov edi, ebx
        add rdi, qword[rbp - 152]
        mov rsi, r15
        call memcpy
        add ebx, r12d
        inc ebx
        mov qword[rbp - 136], rbx
        inc r13
        mov eax, dword[rbp - 144]
        add eax, dword[rbp - 184]
        mov dword[rbp - 144], eax
        mov rax, qword[rbp - 120]
        add eax, dword[rbp - 208]
        mov qword[rbp - 120], rax
        jmp objtool_LBB3_942
objtool_LBB3_947:
        mov rax, qword[rbp - 152]
        add rax, qword[rbp - 240]
        mov qword[rbp - 152], rax
        mov rcx, qword[rbp - 376]
        add ecx, dword[rbp - 368]
        sub ecx, dword[archive+44]
        xor eax, eax
objtool_LBB3_948:
        cmp rcx, rax
        je objtool_LBB3_950
        mov rdx, qword[rbp - 152]
        mov byte[rdx + rax], 0
        inc rax
        jmp objtool_LBB3_948
objtool_LBB3_950:
        cmp qword[archive+8], 0
        je objtool_LBB3_957
        mov ebx, dword[rbp - 248]
        mov r14, qword[rbp - 384]
        lea rdi, [r14 + rbx]
        lea rsi, [rbp - 336]
        mov edx, dword[rbp - 244]
        call ar_header
        lea rax, [r14 + rbx]
        add rax, 60
        mov ecx, dword[archive+36]
        mov dword[rax], ecx
        mov ecx, dword[archive+36]
        xor edx, edx
        lea rsi, [archive+84]
        xor edi, edi
objtool_LBB3_952:
        cmp rdi, rcx
        jae objtool_LBB3_954
        mov r8d, edx
        and r8d, -4
        mov r9d, dword[rsi]
        add r9d, dword[rbp - 80]
        mov dword[rax + r8 + 4], r9d
        inc rdi
        add rsi, 36
        add rdx, 4
        jmp objtool_LBB3_952
objtool_LBB3_954:
        shl ecx, 2
        mov r12, qword[rbp - 168]
        mov dword[rax + rcx + 4], r12d
        mov ecx, dword[archive+36]
        lea r15d, [4*rcx + 8]
        add r15, rax
        mov rdi, qword[rbp - 88]
        mov esi, r12d
        mov rdx, qword[rbp - 64]
        call ar_sort
        mov ebx, dword[rbp - 360]
        mov qword[rbp - 96], r15
        add rbx, r15
        add r12, r12
        xor r13d, r13d
objtool_LBB3_955:
        cmp r12, r13
        je objtool_LBB3_957
        mov eax, r13d
        and eax, -2
        mov rdx, qword[rbp - 88]
        mov ecx, dword[rdx + 4*r13 + 4]
        inc ecx
        mov rsi, qword[rbp - 96]
        mov word[rsi + rax], cx
        mov r14d, dword[rdx + 4*r13]
        add r14, qword[rbp - 64]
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
        jmp objtool_LBB3_955
objtool_LBB3_957:
        mov ecx, 67108864
        sub ecx, dword[rbp - 80]
        lea rax, [objtool_L_str_213]
        cmp ecx, dword[rbp - 104]
        mov rsi, qword[rbp - 160]
        jb objtool_LBB3_871
        mov ebx, dword[rbp - 80]
        mov eax, ebx
        mov rdi, qword[rbp - 112]
        add rdi, rax
        mov rdx, qword[rbp - 72]
        call memcpy
        mov rax, qword[rbp - 104]
        add eax, ebx
        mov dword[used], eax
        xor eax, eax
        jmp objtool_LBB3_871
objtool_LBB3_959:
        mov rax, qword[new_symbols]
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 88]
        lea ebx, [4*rax + 4]
        mov r13, qword[archive]
        lea rax, [r13 + 4]
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 72]
        lea r15, [4*rax]
        xor r12d, r12d
objtool_LBB3_960:
        cmp r15, r12
        je objtool_LBB3_962
        mov rax, qword[rbp - 120]
        lea rdi, [rax + r12]
        call ar_word
        mov rcx, qword[rbp - 80]
        mov dword[rcx + 2*r12], ebx
        mov dword[rcx + 2*r12 + 4], eax
        mov edi, ebx
        add rdi, r13
        call length
        add ebx, eax
        inc ebx
        add r12, 4
        jmp objtool_LBB3_960
objtool_LBB3_962:
        mov rdx, qword[archive]
        mov rdi, qword[rbp - 80]
        mov rbx, qword[rbp - 88]
        mov esi, ebx
        mov qword[rbp - 120], rdx
        call ar_sort
        mov rax, qword[rbp - 112]
        lea eax, [rax + 2*rbx]
        mov dword[rbp - 112], eax
        mov rax, qword[rbp - 160]
        add rax, r14
        add rax, 8
        mov qword[rbp - 160], rax
        xor eax, eax
        mov qword[rbp - 88], rax
objtool_LBB3_963:
        mov r15d, dword[rbp - 112]
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 72], rax
        je objtool_LBB3_970
        mov rax, qword[rbp - 160]
        mov rcx, qword[rbp - 88]
        movzx ebx, word[rax + 2*rcx]
        mov rax, qword[rbp - 80]
        mov r13d, dword[rax + 8*rcx]
        add r13, qword[rbp - 120]
        mov rdi, r13
        call length
        test ebx, ebx
        je objtool_LBB3_870
        cmp dword[rbp - 104], ebx
        jb objtool_LBB3_870
        mov r12d, eax
        dec ebx
        imul rax, rbx, 36
        lea rcx, [archive]
        mov eax, dword[rax + rcx + 76]
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 88]
        cmp eax, dword[rcx + 8*rdx + 4]
        jne objtool_LBB3_870
        inc r12d
        mov eax, dword[rbp - 96]
        sub eax, dword[rbp - 112]
        cmp r12d, eax
        ja objtool_LBB3_870
        add r15, r14
        mov rdi, r13
        mov rsi, r15
        call same
        test eax, eax
        je objtool_LBB3_870
        add dword[rbp - 112], r12d
        inc qword[rbp - 88]
        jmp objtool_LBB3_963
objtool_LBB3_970:
        mov eax, dword[rbp - 112]
        cmp dword[rbp - 96], eax
        je objtool_LBB3_725
        mov ecx, dword[rbp - 112]
        inc ecx
        lea rax, [objtool_L_str_207]
        cmp ecx, dword[rbp - 96]
        jne objtool_LBB3_871
        xor ecx, ecx
        cmp byte[r14 + r15], 0
        sete cl
        jmp objtool_LBB3_724
objtool_LBB3_973:
        mov r14d, dword[rbp - 128]
        test r14d, r14d
        lea rax, [objtool_L_str_9]
        lea rdi, [objtool_L_str_8]
        cmove rdi, rax
        call print
        test r14d, r14d
        je objtool_LBB3_975
        lea rdi, [objtool_L_str_10]
        call print
objtool_LBB3_975:
        lea rdi, [objtool_L_str_11]
        call print
        test r15d, r15d
        setne al
        and al, bl
        movzx r13d, al
        jmp objtool_LBB3_515
objtool_LBB3_976:
        mov r13, qword[rbp - 224]
        test r13d, r13d
        jne objtool_LBB3_515
        test byte[quiet_address], 1
        jne objtool_LBB3_515
        lea r15, [addresses]
        mov eax, dword[address_count]
        xor r13d, r13d
        lea rbx, [objtool_L_str_14]
        lea r14, [objtool_L_str_4]
        xor r12d, r12d
objtool_LBB3_979:
        movsxd rcx, eax
        cmp r12, rcx
        jge objtool_LBB3_515
        cmp byte[r15 + 18], 0
        jne objtool_LBB3_982
        mov rdi, rbx
        call print
        mov rdi, qword[r15]
        call print
        mov rdi, r14
        call print
        mov eax, dword[address_count]
objtool_LBB3_982:
        inc r12
        add r15, 24
        jmp objtool_LBB3_979
objtool_LBB3_983:
        xor ecx, ecx
        push 4
objtool_LBB3_495:
        pop rax
objtool_LBB3_1055:
        mov dword[rbp - 44], eax
        jmp objtool_LBB3_500
objtool_LBB3_984:
        lea rdi, [objtool_L_str_12]
        jmp objtool_LBB3_514
objtool_LBB3_985:
        cmp byte[extract_symbol], 1
        jne objtool_LBB3_998
        cmp r14d, 1
        jne objtool_LBB3_988
objtool_LBB3_987:
        lea rax, [objtool_L_str_138]
        jmp objtool_LBB3_497
objtool_LBB3_988:
        cmp dword[reverse_group], 0
        jne objtool_LBB3_987
        cmp dword[stride], 0
        jne objtool_LBB3_987
        test byte[padding], 1
        jne objtool_LBB3_987
        cmp dword[debug_mode], 0
        jne objtool_LBB3_987
        test byte[debug_only], 1
        jne objtool_LBB3_987
        cmp dword[dwo], 2
        je objtool_LBB3_987
        mov ecx, dword[rule_count]
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        imul rcx, rcx, 48
        add rcx, 48
        lea rsi, [rules]
objtool_LBB3_995:
        lea rdx, [rax + 48]
        cmp rcx, rdx
        je objtool_LBB3_998
        cmp dword[rax + rsi], 13
        mov rax, rdx
        jne objtool_LBB3_995
        lea rax, [objtool_L_str_139]
        jmp objtool_LBB3_497
objtool_LBB3_998:
        mov eax, dword[debug_mode]
        cmp eax, 2
        jl objtool_LBB3_1002
        mov rcx, qword[section_prefix]
        test rcx, rcx
        je objtool_LBB3_1002
        cmp byte[rcx], 0
        je objtool_LBB3_1003
        lea rax, [objtool_L_str_140]
        jmp objtool_LBB3_497
objtool_LBB3_1002:
        test eax, eax
        je objtool_LBB3_1011
objtool_LBB3_1003:
        cmp r12d, 1
        je objtool_LBB3_1007
        cmp r14d, 1
        je objtool_LBB3_1007
        cmp r14d, 3
        je objtool_LBB3_1007
        cmp r14d, 8
        jne objtool_LBB3_1008
objtool_LBB3_1007:
        lea rax, [objtool_L_str_141]
        jmp objtool_LBB3_497
objtool_LBB3_1008:
        cmp dword[reverse_group], 0
        jne objtool_LBB3_1007
        cmp dword[stride], 0
        jne objtool_LBB3_1007
        test byte[editing], 1
        jne objtool_LBB3_1007
objtool_LBB3_1011:
        mov edx, dword[address_count]
        xor eax, eax
        cmp r14d, 1
        sete al
        inc eax
        xor ecx, ecx
        test edx, edx
        cmovle edx, ecx
        imul rdx, rdx, 24
        add rdx, 24
        lea rsi, [addresses]
objtool_LBB3_1012:
        lea rdi, [rcx + 24]
        cmp rdx, rdi
        je objtool_LBB3_1015
        movzx r8d, byte[rcx + rsi + 17]
        mov rcx, rdi
        test eax, r8d
        jne objtool_LBB3_1012
        lea rax, [objtool_L_str_142]
        jmp objtool_LBB3_497
objtool_LBB3_1015:
        cmp r14d, 1
        je objtool_LBB3_1023
        test byte[padding], 1
        je objtool_LBB3_1023
        cmp r12d, 1
        jne objtool_LBB3_1034
        cmp r14d, 3
        je objtool_LBB3_1034
        cmp r14d, 8
        je objtool_LBB3_1034
        test byte[editing], 1
        jne objtool_LBB3_1034
        cmp dword[dwo], 0
        jne objtool_LBB3_1034
        test byte[debug_only], 1
        jne objtool_LBB3_1034
objtool_LBB3_1023:
        mov eax, dword[stride]
        test eax, eax
        mov ecx, dword[rbp - 232]
        jne objtool_LBB3_1035
        test ecx, ecx
        jne objtool_LBB3_1035
        cmp dword[rbp - 192], 0
        jne objtool_LBB3_1035
objtool_LBB3_1026:
        mov eax, dword[file_count]
        test eax, eax
        je objtool_LBB3_498
        cmp eax, 2
        jl objtool_LBB3_1030
        cmp dword[rbp - 128], 0
        je objtool_LBB3_1030
        xor ecx, ecx
        cmp qword[output_path], 0
        jne objtool_LBB3_499
objtool_LBB3_1030:
        cmp dword[rbp - 128], 0
        je objtool_LBB3_1047
        mov eax, dword[rule_count]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        imul rdx, rax, 48
        push 1
        pop rsi
        xor eax, eax
        lea rdi, [rules]
objtool_LBB3_1032:
        cmp rdx, rcx
        je objtool_LBB3_1039
        cmp dword[rcx + rdi], 4
        cmove eax, esi
        add rcx, 48
        jmp objtool_LBB3_1032
objtool_LBB3_1034:
        lea rax, [objtool_L_str_143]
        jmp objtool_LBB3_497
objtool_LBB3_1035:
        test ecx, ecx
        je objtool_LBB3_1038
        sub eax, dword[lane]
        jbe objtool_LBB3_1038
        cmp dword[lane_width], eax
        jbe objtool_LBB3_1026
objtool_LBB3_1038:
        lea rax, [objtool_L_str_144]
        jmp objtool_LBB3_497
objtool_LBB3_1039:
        cmp dword[dwo], 0
        jne objtool_LBB3_1050
        test byte[debug_only], 1
        jne objtool_LBB3_1050
        test byte[debug], 1
        jne objtool_LBB3_1050
        test byte[unused], 1
        jne objtool_LBB3_1050
        test byte[locals], 1
        jne objtool_LBB3_1050
        test byte[temporary], 1
        jne objtool_LBB3_1050
        test eax, eax
        jne objtool_LBB3_1050
        mov byte[all], 1
        jmp objtool_LBB3_1050
objtool_LBB3_1047:
        cmp eax, 2
        jne objtool_LBB3_1049
        mov dword[file_count], 1
        mov rax, qword[files+8]
        mov qword[output_path], rax
        jmp objtool_LBB3_1050
objtool_LBB3_1049:
        xor ecx, ecx
        cmp eax, 2
        jg objtool_LBB3_499
objtool_LBB3_1050:
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov cl, 1
        cmp byte[all], 0
        jne objtool_LBB3_1052
        test byte[unused], 1
        je objtool_LBB3_1053
objtool_LBB3_1052:
        mov byte[debug], 1
objtool_LBB3_1053:
        mov bl, 1
        jmp objtool_LBB3_500
objtool_LBB3_1054:
        xor ecx, ecx
        jmp objtool_LBB3_1055
objtool_LBB3_1056:
        lea rax, [objtool_L_str_117]
        jmp objtool_LBB3_497
objtool_LBB3_1057:
        lea rax, [objtool_L_str_118]
        jmp objtool_LBB3_497
objtool_LBB3_1058:
        lea rax, [objtool_L_str_176]
        jmp objtool_LBB3_497
objtool_LBB3_1059:
        xor ecx, ecx
        cmp qword[option_error], 0
        jne objtool_LBB3_499
        lea rax, [objtool_L_str_128]
        jmp objtool_LBB3_497
objtool_LBB3_1061:
        lea rax, [objtool_L_str_173]
        jmp objtool_LBB3_497
objtool_LBB3_1062:
        cmp dword[rbp - 56], 263
        lea rax, [objtool_L_str_127]
        lea rcx, [objtool_L_str_126]
        cmovne rcx, rax
        mov qword[rbp - 224], rcx
objtool_LBB3_1063:
        mov rax, qword[rbp - 224]
        jmp objtool_LBB3_497
objtool_LBB3_1064:
        cmp dword[rbp - 56], 6
        lea rax, [objtool_L_str_165]
        lea rcx, [objtool_L_str_166]
        cmove rcx, rax
        mov qword[option_error], rcx
        jmp objtool_LBB3_498
objtool_LBB3_1065:
        lea rax, [objtool_L_str_124]
        jmp objtool_LBB3_497
objtool_LBB3_1066:
        lea rax, [objtool_L_str_164]
        jmp objtool_LBB3_497
objtool_LBB3_1067:
        lea rax, [objtool_L_str_122]
        jmp objtool_LBB3_497
objtool_LBB3_1068:
        xor ecx, ecx
        cmp qword[option_error], 0
        jne objtool_LBB3_499
        lea rax, [objtool_L_str_123]
        jmp objtool_LBB3_497
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call length
        mov r14d, eax
objtool_LBB4_1:
        test r14, r14
        je objtool_LBB4_3
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jg objtool_LBB4_1
objtool_LBB4_3:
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
expand_arg:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r14, rdi
        cmp byte[rdi], 64
        jne objtool_LBB6_52
        cmp byte[r14 + 1], 0
        je objtool_LBB6_52
        mov ebx, esi
        lea r15, [r14 + 1]
        lea rsi, [path_a]
        mov rdi, r15
        call normalize
        test eax, eax
        je objtool_LBB6_3
        mov qword[rbp - 88], r15
        mov dword[rbp - 44], ebx
        mov eax, ebx
        mov qword[rbp - 80], rax
        lea rbx, [8*rax]
        xor r15d, r15d
        lea r13, [active]
        lea r12, [objtool_L_str_16]
objtool_LBB6_5:
        cmp rbx, r15
        je objtool_LBB6_7
        mov rdi, qword[r15 + r13]
        call distinct
        add r15, 8
        test eax, eax
        jne objtool_LBB6_5
        jmp objtool_LBB6_56
objtool_LBB6_3:
        lea r12, [objtool_L_str_15]
        jmp objtool_LBB6_56
objtool_LBB6_7:
        push 11
        pop rdi
        push 34
        pop rsi
        lea rcx, [rbp - 128]
        push 40
        pop r8
        mov r15, qword[rbp - 88]
        mov rdx, r15
        call object_call
        mov rbx, r15
        cmp rax, -3
        jne objtool_LBB6_10
        lea rbx, [path_a]
        mov rdi, r15
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB6_52
        push 11
        pop rdi
        push 34
        pop rsi
        lea rcx, [rbp - 128]
        push 40
        pop r8
        mov rdx, rbx
        call object_call
objtool_LBB6_10:
        cmp rax, -3
        je objtool_LBB6_52
        lea r12, [objtool_L_str_17]
        test rax, rax
        jne objtool_LBB6_56
        test byte[rbp - 128], 16
        jne objtool_LBB6_56
        mov rdx, qword[rbp - 96]
        mov esi, dword[response_size]
        mov ecx, 1048576
        sub ecx, esi
        cmp rdx, rcx
        ja objtool_LBB6_56
        lea r12, [objtool_L_str_18]
        cmp dword[rbp - 44], 31
        ja objtool_LBB6_56
        mov ecx, dword[response_count]
        cmp ecx, 1999
        je objtool_LBB6_56
        mov rax, qword[response_text]
        test rax, rax
        jne objtool_LBB6_20
        mov edi, 1050575
        call workspace
        mov qword[response_text], rax
        test rax, rax
        je objtool_LBB6_18
        mov esi, dword[response_size]
        mov ecx, dword[response_count]
        mov edx, dword[rbp - 96]
objtool_LBB6_20:
        mov qword[rbp - 56], rdx
        mov qword[rbp - 64], rax
        mov r12d, esi
        lea r14, [rax + r12]
        mov rdi, rbx
        mov ecx, ecx
        mov qword[rbp - 72], rcx
        add r14, rcx
        mov ebx, edx
        mov rsi, r14
        mov rdx, rbx
        call load_bounded
        cmp rax, rbx
        jne objtool_LBB6_21
        mov rsi, rbx
        mov rdx, qword[rbp - 56]
        mov eax, edx
        add r12, qword[rbp - 72]
        mov rbx, qword[rbp - 64]
        add rbx, r12
        xor ecx, ecx
        lea r12, [objtool_L_str_21]
objtool_LBB6_23:
        cmp rax, rcx
        je objtool_LBB6_25
        cmp byte[rbx + rcx], 0
        lea rcx, [rcx + 1]
        jne objtool_LBB6_23
        jmp objtool_LBB6_56
objtool_LBB6_52:
        mov eax, dword[expanded]
        cmp rax, 2048
        jne objtool_LBB6_54
        lea r12, [objtool_L_str_24]
        jmp objtool_LBB6_56
objtool_LBB6_54:
        lea ecx, [rax + 1]
        mov dword[expanded], ecx
        lea rcx, [paths]
        mov qword[rcx + 8*rax], r14
objtool_LBB6_55:
        xor r12d, r12d
objtool_LBB6_56:
        mov rax, r12
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB6_21:
        lea r12, [objtool_L_str_20]
        jmp objtool_LBB6_56
objtool_LBB6_25:
        mov byte[r14 + rsi], 0
        add dword[response_size], edx
        call path_hash
        mov ecx, dword[response_count]
        lea rdx, [response_hash]
        mov dword[rdx + 4*rcx], eax
        mov rax, qword[rbp - 80]
        mov qword[r13 + 8*rax], r15
        lea eax, [rcx + 1]
        mov dword[response_count], eax
        lea rax, [response_files]
        mov qword[rax + 8*rcx], r15
        inc dword[rbp - 44]
        mov r15, 4294983168
        lea rbx, [objtool_L_str_23]
objtool_LBB6_26:
        mov cl, byte[r14]
        test cl, cl
        je objtool_LBB6_55
        mov rax, r14
objtool_LBB6_28:
        movzx edx, cl
        lea esi, [rdx - 9]
        cmp esi, 5
        jae objtool_LBB6_29
objtool_LBB6_57:
        mov cl, byte[r14 + 1]
        inc r14
        inc rax
        jmp objtool_LBB6_28
objtool_LBB6_29:
        cmp edx, 32
        je objtool_LBB6_57
        test edx, edx
        je objtool_LBB6_55
        xor esi, esi
        mov r13, r14
        mov rdx, r14
objtool_LBB6_32:
        test cl, cl
        je objtool_LBB6_48
        movzx r8d, cl
        test sil, sil
        jne objtool_LBB6_36
        cmp cl, 32
        ja objtool_LBB6_36
        bt r15, r8
        jb objtool_LBB6_48
objtool_LBB6_36:
        lea rdi, [r13 + 1]
        cmp cl, 92
        jne objtool_LBB6_39
        mov cl, byte[rdi]
        test cl, cl
        je objtool_LBB6_38
        add r13, 2
        mov rdi, r13
        jmp objtool_LBB6_46
objtool_LBB6_39:
        cmp cl, sil
        jne objtool_LBB6_41
        xor esi, esi
        jmp objtool_LBB6_47
objtool_LBB6_41:
        test sil, sil
        je objtool_LBB6_42
objtool_LBB6_46:
        mov byte[rdx], cl
        inc rdx
objtool_LBB6_47:
        mov cl, byte[rdi]
        mov r13, rdi
        jmp objtool_LBB6_32
objtool_LBB6_42:
        cmp cl, 34
        je objtool_LBB6_43
        cmp r8d, 39
        jne objtool_LBB6_46
objtool_LBB6_43:
        mov esi, ecx
        jmp objtool_LBB6_47
objtool_LBB6_48:
        test sil, sil
        jne objtool_LBB6_49
        mov rsi, rdx
        sub rsi, rax
        cmp rsi, 4095
        jg objtool_LBB6_49
        cmp cl, 1
        sbb r13, -1
        mov byte[rdx], 0
        mov rdi, r14
        mov esi, dword[rbp - 44]
        call expand_arg
        mov r12, rax
        mov r14, r13
        test rax, rax
        je objtool_LBB6_26
        jmp objtool_LBB6_56
objtool_LBB6_18:
        lea r12, [objtool_L_str_19]
        jmp objtool_LBB6_56
objtool_LBB6_38:
        lea r12, [objtool_L_str_22]
        jmp objtool_LBB6_56
objtool_LBB6_49:
        mov r12, rbx
        jmp objtool_LBB6_56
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
        je objtool_LBB7_6
        cmp byte[r14 + 1], 58
        jne objtool_LBB7_5
        xor r15d, r15d
        cmp al, 48
        je objtool_LBB7_4
        mov byte[rbx], al
        mov byte[rbx + 1], 58
        push 2
        pop r15
objtool_LBB7_4:
        add r14, 2
        jmp objtool_LBB7_12
objtool_LBB7_5:
        xor r15d, r15d
        cmp al, 47
        je objtool_LBB7_12
objtool_LBB7_6:
        cmp byte[obj_cwd], 0
        jne objtool_LBB7_8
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
        jle objtool_LBB7_37
objtool_LBB7_8:
        lea r15, [obj_cwd]
        lea rsi, [objtool_L_str_25]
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
objtool_LBB7_9:
        sub rax, 1
        jb objtool_LBB7_10
        dec r15d
        cmp byte[rbx + r12 - 1], 47
        mov r12, rax
        je objtool_LBB7_9
        jmp objtool_LBB7_12
objtool_LBB7_10:
        xor r15d, r15d
objtool_LBB7_12:
        mov rdx, r14
objtool_LBB7_13:
        mov r14, rdx
objtool_LBB7_14:
        movzx ecx, byte[r14]
        cmp ecx, 47
        jne objtool_LBB7_15
        inc r14
        jmp objtool_LBB7_14
objtool_LBB7_15:
        mov eax, r15d
        test ecx, ecx
        je objtool_LBB7_34
        xor r12d, r12d
        mov edx, ecx
objtool_LBB7_17:
        test dl, dl
        je objtool_LBB7_20
        movzx edx, dl
        cmp edx, 47
        je objtool_LBB7_20
        mov dl, byte[r14 + r12 + 1]
        inc r12
        jmp objtool_LBB7_17
objtool_LBB7_20:
        cmp r12d, 1
        jne objtool_LBB7_21
        lea rdx, [r14 + r12]
        cmp cl, 46
        je objtool_LBB7_13
        jmp objtool_LBB7_30
objtool_LBB7_21:
        cmp r12d, 2
        jne objtool_LBB7_30
        cmp cl, 46
        jne objtool_LBB7_30
        cmp byte[r14 + 1], 46
        jne objtool_LBB7_30
objtool_LBB7_24:
        test rax, rax
        je objtool_LBB7_25
        dec rax
        mov ecx, eax
        movzx ecx, byte[rbx + rcx]
        cmp ecx, 58
        je objtool_LBB7_28
        cmp ecx, 47
        jne objtool_LBB7_24
objtool_LBB7_28:
        lea r15d, [rax + 1]
        cmp cl, 47
        cmove r15d, eax
        jmp objtool_LBB7_33
objtool_LBB7_30:
        lea ecx, [r15 + r12]
        add ecx, -4095
        cmp ecx, -4096
        jb objtool_LBB7_31
        lea edi, [r15 + 1]
        mov byte[rbx + rax], 47
        add rdi, rbx
        mov edx, r12d
        mov rsi, r14
        call memcpy
        add r15d, r12d
        inc r15d
objtool_LBB7_33:
        add r14, r12
        jmp objtool_LBB7_12
objtool_LBB7_25:
        xor r15d, r15d
        jmp objtool_LBB7_33
objtool_LBB7_34:
        xor ecx, ecx
objtool_LBB7_35:
        cmp rax, rcx
        je objtool_LBB7_36
        mov dl, byte[rbx + rcx]
        lea esi, [rdx - 97]
        cmp sil, 25
        ja objtool_LBB7_40
        add dl, -32
        mov byte[rbx + rcx], dl
objtool_LBB7_40:
        inc rcx
        jmp objtool_LBB7_35
objtool_LBB7_36:
        mov byte[rbx + rax], 0
        xor r12d, r12d
        test r15d, r15d
        setne r12b
objtool_LBB7_37:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB7_31:
        xor r12d, r12d
        jmp objtool_LBB7_37
distinct:
        push rbp
        mov rbp, rsp
        lea rsi, [path_b]
        call normalize
        test eax, eax
        je objtool_LBB8_1
        lea rdi, [path_a]
        lea rsi, [path_b]
        call same
        xor eax, 1
        jmp objtool_LBB8_3
objtool_LBB8_1:
        xor eax, eax
objtool_LBB8_3:
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
objtool_LBB9_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je objtool_LBB9_4
        cmp cl, dl
        jne objtool_LBB9_4
        inc rax
        jmp objtool_LBB9_1
objtool_LBB9_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
path_hash:
        push rbp
        mov rbp, rsp
        lea rcx, [path_a]
        xor eax, eax
objtool_LBB10_1:
        movzx edx, byte[rcx]
        test edx, edx
        je objtool_LBB10_2
        imul eax, eax, 31
        add eax, edx
        inc rcx
        jmp objtool_LBB10_1
objtool_LBB10_2:
        pop rbp
        ret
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
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
objtool_LBB12_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne objtool_LBB12_1
        pop rbp
        ret
split:
        push rbp
        mov rbp, rsp
        mov rax, rdi
objtool_LBB13_1:
        mov cl, byte[rax]
        inc rax
        test cl, cl
        je objtool_LBB13_3
        cmp cl, sil
        jne objtool_LBB13_1
objtool_LBB13_3:
        test cl, cl
        je objtool_LBB13_4
        mov byte[rax - 1], 0
        jmp objtool_LBB13_6
objtool_LBB13_4:
        xor eax, eax
objtool_LBB13_6:
        pop rbp
        ret
format_code:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        lea rsi, [objtool_L_str_145]
        call same
        test eax, eax
        je objtool_LBB14_3
        push 1
        jmp objtool_LBB14_2
objtool_LBB14_3:
        lea rsi, [objtool_L_str_146]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB14_5
        push 4
        jmp objtool_LBB14_2
objtool_LBB14_5:
        lea rsi, [objtool_L_str_147]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB14_7
        push 5
        jmp objtool_LBB14_2
objtool_LBB14_7:
        lea rsi, [objtool_L_str_148]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB14_9
        push 2
        jmp objtool_LBB14_2
objtool_LBB14_9:
        lea rsi, [objtool_L_str_149]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB14_11
        push 7
objtool_LBB14_2:
        pop r14
objtool_LBB14_16:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB14_11:
        lea rsi, [objtool_L_str_150]
        mov rdi, rbx
        call same
        push 3
        pop r14
        test eax, eax
        jne objtool_LBB14_16
        lea rsi, [objtool_L_str_151]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB14_16
        lea rsi, [objtool_L_str_152]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB14_15
        push 8
        jmp objtool_LBB14_2
objtool_LBB14_15:
        lea rsi, [objtool_L_str_153]
        mov rdi, rbx
        call same
        xor r14d, r14d
        cmp eax, 1
        sbb r14d, r14d
        or r14d, 6
        jmp objtool_LBB14_16
pe_field:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor ebx, ebx
        cmp byte[rdi], 45
        je objtool_LBB15_4
        mov r15, rdx
        mov r14, rsi
        call symbol_value
        test eax, eax
        je objtool_LBB15_4
        cmp qword[r14], r15
        ja objtool_LBB15_4
        mov dword[r14 + 8], 1
        push 1
        pop rbx
objtool_LBB15_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
symbol_value:
        mov r8b, byte[rdi]
        lea eax, [r8 - 43]
        and al, -3
        cmp al, 1
        adc rdi, 0
        mov al, byte[rdi]
        cmp al, 48
        jne objtool_LBB16_3
        movzx eax, byte[rdi + 1]
        or eax, 32
        cmp eax, 120
        jne objtool_LBB16_7
        mov al, byte[rdi + 2]
        add rdi, 2
        push 16
        jmp objtool_LBB16_4
objtool_LBB16_3:
        push 10
objtool_LBB16_4:
        pop rcx
        test al, al
        jne objtool_LBB16_8
        xor ecx, ecx
        jmp objtool_LBB16_24
objtool_LBB16_7:
        mov al, 48
        push 8
        pop rcx
objtool_LBB16_8:
        push rbp
        mov rbp, rsp
        mov r10d, ecx
        inc rdi
        xor r9d, r9d
objtool_LBB16_9:
        test al, al
        je objtool_LBB16_20
        lea ecx, [rax - 48]
        cmp cl, 9
        ja objtool_LBB16_12
        movzx ecx, cl
        jmp objtool_LBB16_16
objtool_LBB16_12:
        lea edx, [rax - 97]
        movzx ecx, al
        cmp dl, 5
        ja objtool_LBB16_14
        add ecx, -87
        jmp objtool_LBB16_16
objtool_LBB16_14:
        add al, -65
        cmp al, 5
        ja objtool_LBB16_19
        add ecx, -55
objtool_LBB16_16:
        cmp ecx, r10d
        jae objtool_LBB16_19
        mov r11d, ecx
        mov rax, r11
        not rax
        xor ecx, ecx
        xor edx, edx
        div r10
        cmp r9, rax
        ja objtool_LBB16_23
        imul r9, r10
        add r9, r11
        mov al, byte[rdi]
        inc rdi
        jmp objtool_LBB16_9
objtool_LBB16_19:
        xor ecx, ecx
        jmp objtool_LBB16_23
objtool_LBB16_20:
        cmp r8b, 45
        jne objtool_LBB16_22
        xor ecx, ecx
        mov rax, -9223372036854775808
        cmp r9, rax
        ja objtool_LBB16_23
objtool_LBB16_22:
        mov rax, r9
        neg rax
        cmp r8b, 45
        cmovne rax, r9
        mov qword[rsi], rax
        push 1
        pop rcx
objtool_LBB16_23:
        pop rbp
objtool_LBB16_24:
        mov eax, ecx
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
        jne objtool_LBB17_1
        mov eax, r14d
        and eax, -2
        cmp eax, 4
        sete al
        lea ecx, [r14 - 7]
        cmp ecx, 5
        setb r12b
        or r12b, al
        jmp objtool_LBB17_3
objtool_LBB17_1:
        xor r12d, r12d
objtool_LBB17_3:
        mov ebx, dword[rule_count]
        lea rcx, [rules]
        xor eax, eax
        mov qword[rbp - 48], rax
objtool_LBB17_4:
        mov r13, rbx
        dec rbx
        imul rax, r13, 48
        lea r15, [rax + rcx]
        add r15, -48
objtool_LBB17_5:
        test r13d, r13d
        jle objtool_LBB17_20
        dec r13
        cmp dword[r15], r14d
        jne objtool_LBB17_12
        mov rdi, qword[r15 + 8]
        test r12b, r12b
        je objtool_LBB17_14
        cmp byte[rdi], 33
        jne objtool_LBB17_11
        inc rdi
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        je objtool_LBB17_12
        jmp objtool_LBB17_10
objtool_LBB17_14:
        cmp r14d, 3
        ja objtool_LBB17_18
        cmp r14d, 2
        je objtool_LBB17_18
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        je objtool_LBB17_12
        jmp objtool_LBB17_17
objtool_LBB17_11:
        cmp qword[rbp - 48], 0
        jne objtool_LBB17_12
        jmp objtool_LBB17_13
objtool_LBB17_18:
        mov rsi, qword[rbp - 56]
        call same
        test eax, eax
        jne objtool_LBB17_19
objtool_LBB17_12:
        dec rbx
        add r15, -48
        jmp objtool_LBB17_5
objtool_LBB17_13:
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        mov eax, 0
        cmove r15, rax
        mov qword[rbp - 48], r15
        lea rcx, [rules]
        jmp objtool_LBB17_4
objtool_LBB17_17:
        mov qword[rbp - 48], r15
        jmp objtool_LBB17_20
objtool_LBB17_10:
        xor eax, eax
        mov qword[rbp - 48], rax
        jmp objtool_LBB17_20
objtool_LBB17_19:
        imul rax, r13, 48
        lea rcx, [rules]
        add rcx, rax
        mov qword[rbp - 48], rcx
objtool_LBB17_20:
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
        xor eax, eax
        test rsi, rsi
        je objtool_LBB18_68
        mov r14, rsi
        cmp byte[rsi], 0
        je objtool_LBB18_68
        mov ebx, edi
        cmp edi, 1
        ja objtool_LBB18_9
        mov eax, dword[rule_count]
        xor r12d, r12d
        test eax, eax
        cmovle eax, r12d
        imul r13, rax, 48
        lea r15, [rules]
objtool_LBB18_4:
        cmp r13, r12
        je objtool_LBB18_9
        mov eax, dword[r12 + r15]
        xor eax, ebx
        cmp eax, 1
        jne objtool_LBB18_7
        mov rsi, qword[r12 + r15 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB18_8
objtool_LBB18_7:
        add r12, 48
        jmp objtool_LBB18_4
objtool_LBB18_9:
        cmp ebx, 11
        ja objtool_LBB18_17
        mov eax, 4016
        bt eax, ebx
        jae objtool_LBB18_17
        mov ecx, dword[rule_count]
        xor r13d, r13d
        test ecx, ecx
        mov eax, 0
        mov qword[rbp - 56], rcx
        cmovg eax, ecx
        imul r15, rax, 48
        lea r12, [rules]
objtool_LBB18_12:
        cmp r15, r13
        je objtool_LBB18_13
        cmp dword[r13 + r12], ebx
        jne objtool_LBB18_16
        mov rsi, qword[r13 + r12 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB18_67
objtool_LBB18_16:
        add r13, 48
        jmp objtool_LBB18_12
objtool_LBB18_13:
        mov rcx, qword[rbp - 56]
objtool_LBB18_18:
        cmp ecx, 128
        mov eax, 0
        je objtool_LBB18_68
        cmp ebx, 6
        jne objtool_LBB18_20
        push 61
        pop rsi
        mov rdi, r14
        call split
        mov rdi, r14
        mov rsi, rax
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rename_pair
objtool_LBB18_8:
        lea rax, [objtool_L_str_184]
        mov qword[option_error], rax
objtool_LBB18_52:
        xor eax, eax
        jmp objtool_LBB18_68
objtool_LBB18_20:
        mov r15d, ebx
        and r15d, -2
        lea eax, [rcx + 1]
        mov dword[rule_count], eax
        movsxd rax, ecx
        imul r13, rax, 48
        lea rdx, [rules]
        mov qword[r13 + rdx + 8], r14
        mov dword[r13 + rdx], ebx
        or dword[r13 + rdx + 24], -1
        cmp ebx, 11
        jg objtool_LBB18_22
        cmp r15d, 2
        je objtool_LBB18_22
objtool_LBB18_53:
        cmp r15d, 12
        jne objtool_LBB18_59
        mov eax, dword[rule_count]
        cmp eax, 2
        push 1
        pop rcx
        cmovge ecx, eax
        mov byte[editing], 1
        dec ecx
        imul r15, rcx, 48
        xor r12d, r12d
objtool_LBB18_55:
        cmp r15, r12
        je objtool_LBB18_59
        mov eax, dword[r12 + rdx]
        and eax, -2
        cmp eax, 12
        jne objtool_LBB18_58
        mov rsi, qword[r12 + rdx + 8]
        mov rdi, r14
        call same
        lea rdx, [rules]
        test eax, eax
        jne objtool_LBB18_52
objtool_LBB18_58:
        add r12, 48
        jmp objtool_LBB18_55
objtool_LBB18_17:
        mov ecx, dword[rule_count]
        jmp objtool_LBB18_18
objtool_LBB18_22:
        push 61
        pop rsi
        mov rdi, r14
        call split
        cmp byte[r14], 0
        je objtool_LBB18_52
        mov r12, rax
        test rax, rax
        je objtool_LBB18_52
        cmp byte[r12], 0
        je objtool_LBB18_52
        lea rdx, [rules]
        mov qword[rbp - 72], r13
        mov qword[r13 + rdx + 16], r12
        mov r13, r12
        cmp ebx, 3
        je objtool_LBB18_28
        cmp ebx, 2
        jne objtool_LBB18_70
        push 44
        pop rsi
        mov rdi, r12
        call split
        lea rdx, [rules]
        mov r13, rax
objtool_LBB18_28:
        cmp byte[r12], 0
        mov eax, 0
        je objtool_LBB18_68
        test r13, r13
        je objtool_LBB18_59
        mov dword[rbp - 60], r15d
        mov rax, qword[rbp - 72]
        add rax, rdx
        add rax, 24
        mov qword[rbp - 80], rax
        mov dword[rbp - 44], -1073741824
        xor r12d, r12d
        mov dword[rbp - 56], 0
objtool_LBB18_31:
        mov rdi, r13
        push 44
        pop rsi
        call split
        mov r15, rax
        mov rdi, r13
        lea rsi, [objtool_L_str_185]
        call same
        test eax, eax
        je objtool_LBB18_37
        or r12d, 2
        jmp objtool_LBB18_33
objtool_LBB18_37:
        mov rdi, r13
        lea rsi, [objtool_L_str_186]
        call same
        test eax, eax
        je objtool_LBB18_39
        push 1
        pop rax
        mov dword[rbp - 56], eax
        jmp objtool_LBB18_33
objtool_LBB18_39:
        mov rdi, r13
        lea rsi, [objtool_L_str_187]
        call same
        test eax, eax
        je objtool_LBB18_41
        or r12d, 4
        or dword[rbp - 44], 536870944
        jmp objtool_LBB18_33
objtool_LBB18_41:
        mov rdi, r13
        lea rsi, [objtool_L_str_188]
        call same
        test eax, eax
        je objtool_LBB18_43
        or r12d, 1
        or dword[rbp - 44], 64
        jmp objtool_LBB18_33
objtool_LBB18_43:
        mov rdi, r13
        lea rsi, [objtool_L_str_189]
        call same
        test eax, eax
        je objtool_LBB18_45
        and dword[rbp - 44], 2147483647
        jmp objtool_LBB18_33
objtool_LBB18_45:
        mov rdi, r13
        lea rsi, [objtool_L_str_190]
        call same
        test eax, eax
        je objtool_LBB18_47
        or dword[rbp - 44], 33554496
        jmp objtool_LBB18_33
objtool_LBB18_47:
        mov rdi, r13
        lea rsi, [objtool_L_str_191]
        call same
        test eax, eax
        je objtool_LBB18_49
        or dword[rbp - 44], 268435456
        jmp objtool_LBB18_33
objtool_LBB18_49:
        mov rdi, r13
        lea rsi, [objtool_L_str_192]
        call same
        test eax, eax
        je objtool_LBB18_51
        or dword[rbp - 44], 2048
        jmp objtool_LBB18_33
objtool_LBB18_51:
        mov rdi, r13
        lea rsi, [objtool_L_str_193]
        call same
        test eax, eax
        je objtool_LBB18_52
objtool_LBB18_33:
        mov r13, r15
        test r15, r15
        jne objtool_LBB18_31
        mov ecx, dword[rbp - 44]
        mov eax, ecx
        or eax, 128
        cmp dword[rbp - 56], 0
        cmovne eax, ecx
        test r12b, 2
        cmove eax, ecx
        lea rdx, [rules]
        mov rcx, qword[rbp - 72]
        mov dword[rcx + rdx + 28], eax
        mov ecx, r12d
        and ecx, -2
        test eax, eax
        cmovs ecx, r12d
        mov rax, qword[rbp - 80]
        mov dword[rax], ecx
        mov r15d, dword[rbp - 60]
        jmp objtool_LBB18_35
objtool_LBB18_59:
        cmp ebx, 9
        je objtool_LBB18_65
        cmp ebx, 5
        je objtool_LBB18_63
        test ebx, ebx
        jne objtool_LBB18_64
        mov byte[only], 1
        jmp objtool_LBB18_67
objtool_LBB18_63:
        mov byte[keep], 1
        jmp objtool_LBB18_67
objtool_LBB18_65:
        mov byte[keep_global], 1
        jmp objtool_LBB18_66
objtool_LBB18_64:
        add ebx, -12
        cmp ebx, -5
        jb objtool_LBB18_67
objtool_LBB18_66:
        mov byte[elf_rules], 1
objtool_LBB18_67:
        push 1
        pop rax
objtool_LBB18_68:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB18_70:
        cmp byte[r12], 0
        mov eax, 0
        je objtool_LBB18_68
objtool_LBB18_35:
        cmp ebx, 14
        jne objtool_LBB18_53
        inc dword[dumps]
        jmp objtool_LBB18_67
pe_edits:
        push rbp
        mov rbp, rsp
        cmp dword[pe_memory+8], 0
        setne al
        or al, byte[subsystem.1]
        cmp dword[pe_memory+40], 0
        setne cl
        or cl, al
        movzx eax, cl
        and eax, 1
        pop rbp
        ret
map_field:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
objtool_LBB20_1:
        mov dl, byte[rcx]
        lea eax, [rdx - 1]
        inc rcx
        cmp al, 32
        jb objtool_LBB20_1
        lea rax, [rcx - 1]
objtool_LBB20_3:
        cmp dl, 33
        jb objtool_LBB20_5
        mov dl, byte[rcx]
        inc rcx
        jmp objtool_LBB20_3
objtool_LBB20_5:
        lea rsi, [rcx - 1]
        test dl, dl
        je objtool_LBB20_6
        mov byte[rsi], 0
        jmp objtool_LBB20_8
objtool_LBB20_6:
        mov rcx, rsi
objtool_LBB20_8:
        mov qword[rdi], rcx
        pop rbp
        ret
rename_pair:
        xor eax, eax
        test rdi, rdi
        je objtool_LBB21_16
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
        je objtool_LBB21_15
        mov r14, rdi
        cmp byte[rdi], 0
        je objtool_LBB21_15
        cmp byte[rbx], 0
        je objtool_LBB21_15
        movsxd rcx, dword[rule_count]
        cmp rcx, 128
        jne objtool_LBB21_5
        lea rcx, [objtool_L_str_173]
        mov qword[option_error], rcx
        jmp objtool_LBB21_15
objtool_LBB21_5:
        xor r13d, r13d
        test ecx, ecx
        mov eax, 0
        mov qword[rbp - 48], rcx
        cmovg eax, ecx
        imul r15, rax, 48
        lea r12, [rules]
objtool_LBB21_6:
        cmp r15, r13
        je objtool_LBB21_13
        cmp dword[r13 + r12], 6
        jne objtool_LBB21_17
        mov rsi, qword[r13 + r12 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB21_9
        mov rsi, qword[r13 + r12 + 16]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB21_11
objtool_LBB21_17:
        add r13, 48
        jmp objtool_LBB21_6
objtool_LBB21_13:
        mov rcx, qword[rbp - 48]
        imul rax, rcx, 48
        mov dword[rax + r12], 6
        mov qword[rax + r12 + 8], r14
        mov qword[rax + r12 + 16], rbx
        xorps xmm0, xmm0
        movups dqword[rax + r12 + 24], xmm0
        and dword[rax + r12 + 40], 0
        inc ecx
        and word[rax + r12 + 44], 0
        mov dword[rule_count], ecx
        mov byte[rax + r12 + 46], 0
        mov byte[renaming], 1
        push 1
        pop rax
        jmp objtool_LBB21_15
objtool_LBB21_9:
        lea rax, [objtool_L_str_174]
        jmp objtool_LBB21_12
objtool_LBB21_11:
        lea rax, [objtool_L_str_175]
objtool_LBB21_12:
        mov qword[option_error], rax
        xor eax, eax
objtool_LBB21_15:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
objtool_LBB21_16:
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
objtool_LBB22_1:
        mov r10b, byte[rsi]
objtool_LBB22_3:
        test r10b, r10b
        je objtool_LBB22_32
        movzx r11d, byte[rdi]
        cmp r11d, 42
        jne objtool_LBB22_5
objtool_LBB22_13:
        movzx r8d, byte[rdi + 1]
        inc rdi
        cmp r8d, 42
        je objtool_LBB22_13
        test r8d, r8d
        je objtool_LBB22_15
        mov r8, rdi
        mov r9, rsi
        jmp objtool_LBB22_3
objtool_LBB22_5:
        test r11d, r11d
        je objtool_LBB22_11
        cmp r11d, 63
        je objtool_LBB22_30
        cmp r11d, 91
        je objtool_LBB22_16
        cmp r11d, 92
        jne objtool_LBB22_10
        mov r11b, byte[rdi + 1]
        inc rdi
objtool_LBB22_10:
        cmp r11b, r10b
        jne objtool_LBB22_11
objtool_LBB22_30:
        inc rdi
        inc rsi
        jmp objtool_LBB22_1
objtool_LBB22_16:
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
objtool_LBB22_17:
        xor r12d, r12d
        cmp r15b, 92
        sete r12b
        mov r14b, byte[rdi + r12]
        test r14b, r14b
        je objtool_LBB22_11
        add rdi, r12
        lea r13, [rdi + 1]
        mov r15b, byte[rdi + 1]
        cmp r15b, 45
        jne objtool_LBB22_19
        movzx r12d, byte[rdi + 2]
        cmp r12d, 93
        je objtool_LBB22_21
        mov r15, rax
        cmp r12d, 92
        jne objtool_LBB22_24
        mov r12b, byte[rdi + 3]
        mov r15, rcx
objtool_LBB22_24:
        test r12b, r12b
        je objtool_LBB22_11
        add rdi, r15
        inc rdi
        mov r15b, byte[rdi]
        jmp objtool_LBB22_26
objtool_LBB22_21:
        mov r15b, 45
objtool_LBB22_19:
        mov rdi, r13
        mov r12d, r14d
objtool_LBB22_26:
        mov r13d, ebx
        cmp r12b, r10b
        jb objtool_LBB22_28
        mov r13d, edx
objtool_LBB22_28:
        cmp r14b, r10b
        cmovbe ebx, r13d
        cmp r15b, 93
        jne objtool_LBB22_17
        cmp ebx, r11d
        jne objtool_LBB22_30
objtool_LBB22_11:
        test r8, r8
        je objtool_LBB22_12
        inc r9
        mov rdi, r8
        mov rsi, r9
        jmp objtool_LBB22_1
objtool_LBB22_32:
        mov cl, byte[rdi]
        inc rdi
        cmp cl, 42
        je objtool_LBB22_32
        xor eax, eax
        test cl, cl
        sete al
        jmp objtool_LBB22_34
objtool_LBB22_15:
        push 1
        pop rax
objtool_LBB22_34:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB22_12:
        xor eax, eax
        jmp objtool_LBB22_34
response_output:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rsi, [path_a]
        call normalize
        test eax, eax
        je objtool_LBB23_1
        call path_hash
        mov ebx, eax
        lea r15, [response_hash]
        lea r12, [response_files]
        xor r14d, r14d
        mov eax, dword[response_count]
objtool_LBB23_3:
        mov r13d, eax
        cmp r14, r13
        jae objtool_LBB23_8
        cmp dword[r15], ebx
        jne objtool_LBB23_7
        mov rdi, qword[r12]
        call distinct
        test eax, eax
        je objtool_LBB23_8
        mov eax, dword[response_count]
objtool_LBB23_7:
        inc r14
        add r15, 4
        add r12, 8
        jmp objtool_LBB23_3
objtool_LBB23_8:
        xor eax, eax
        cmp r14, r13
        setb al
        jmp objtool_LBB23_9
objtool_LBB23_1:
        push 1
        pop rax
objtool_LBB23_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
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
        je objtool_LBB24_24
        cmp ecx, dword[rule_count]
        jne objtool_LBB24_24
        test byte[extract_symbol], 1
        jne objtool_LBB24_24
        test byte[elf_rules], 1
        jne objtool_LBB24_24
        cmp qword[symbol_prefix], 0
        jne objtool_LBB24_24
        cmp qword[section_prefix], 0
        jne objtool_LBB24_24
        cmp qword[alloc_prefix], 0
        jne objtool_LBB24_24
        test byte[all], 1
        jne objtool_LBB24_24
        test byte[debug], 1
        jne objtool_LBB24_24
        test byte[unused], 1
        jne objtool_LBB24_24
        test byte[locals], 1
        jne objtool_LBB24_24
        test byte[temporary], 1
        jne objtool_LBB24_24
        cmp dword[dwo], 0
        jne objtool_LBB24_24
        test byte[debug_only], 1
        jne objtool_LBB24_24
        cmp dword[debug_mode], 0
        jne objtool_LBB24_24
        cmp dword[reverse_group], 0
        jne objtool_LBB24_24
        cmp dword[stride], 0
        jne objtool_LBB24_24
        test byte[padding], 1
        jne objtool_LBB24_24
        cmp dword[address_count], 0
        jne objtool_LBB24_24
        cmp byte[section_adjust+8], 0
        jne objtool_LBB24_24
        cmp byte[start_set], 1
        je objtool_LBB24_24
        cmp byte[start_adjust+8], 0
        jne objtool_LBB24_24
        mov ecx, dword[output_format]
        cmp ecx, 1
        je objtool_LBB24_24
        cmp ecx, 3
        setne al
        cmp ecx, 8
        setne cl
        and cl, al
        movzx eax, cl
objtool_LBB24_24:
        pop rbp
        ret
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
        jne objtool_LBB25_4
        test byte[rbp - 80], 16
        jne objtool_LBB25_4
        mov r12, qword[rbp - 48]
        mov ecx, r15d
        cmp r12, rcx
        ja objtool_LBB25_4
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r12
        call load_bounded
        cmp rax, r12
        push -1
        pop rax
        cmove rax, r12
objtool_LBB25_4:
        add rsp, 48
        pop rbx
        pop r12
        pop r14
        pop r15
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
        sub rsp, 568
        mov qword[rbp - 88], rdi
        movsxd rbx, dword[rule_count]
        xor eax, eax
        test ebx, ebx
        mov r15d, 0
        cmovg r15d, ebx
        imul rcx, r15, 48
        lea r13, [rules]
objtool_LBB26_1:
        cmp rcx, rax
        je objtool_LBB26_3
        and word[rax + r13 + 44], 0
        add rax, 48
        jmp objtool_LBB26_1
objtool_LBB26_3:
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        setne r14b
        je objtool_LBB26_7
        lea rax, [objtool_L_str_234]
        mov qword[rbp - 64], rax
        cmp byte[debug_only], 0
        jne objtool_LBB26_13
        test byte[editing], 1
        jne objtool_LBB26_13
        cmp dword[dwo], 0
        jne objtool_LBB26_13
objtool_LBB26_7:
        and dword[sec_count], 0
        and dword[shstrings], 0
        and dword[shndx], 0
        and dword[strtab], 0
        and dword[symtab], 0
        and dword[symcount], 0
        and dword[used], 0
        mov edi, dword[hex_input]
        test edi, edi
        je objtool_LBB26_14
        mov rbx, qword[new_symbols]
        xor eax, eax
        mov qword[rbp - 64], rax
        cmp dword[hex_output], 0
        je objtool_LBB26_16
        mov edi, dword[input_size]
        shr edi, 1
        inc edi
        call workspace
        mov r8, rax
        cmp dword[hex_output], 0
        je objtool_LBB26_17
        test r8, r8
        jne objtool_LBB26_17
objtool_LBB26_11:
        lea rax, [objtool_L_str_235]
objtool_LBB26_12:
        mov qword[rbp - 64], rax
objtool_LBB26_13:
        mov rax, qword[rbp - 64]
        add rsp, 568
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB26_14:
        mov r8d, dword[input_size]
        cmp r8, 4
        jae objtool_LBB26_108
        xor ecx, ecx
        jmp objtool_LBB26_109
objtool_LBB26_16:
        xor r8d, r8d
        jmp objtool_LBB26_18
objtool_LBB26_17:
        mov edi, dword[hex_input]
objtool_LBB26_18:
        mov rcx, 4294967296
        cmp edi, 5
        push 83
        pop rax
        push 58
        pop r9
        cmove r9d, eax
        mov edx, 255
        mov eax, 0
        cmovne edx, eax
        mov dword[rbp - 120], edx
        mov al, byte[section_adjust+8]
        mov byte[rbp - 240], al
        push 5
        pop r14
        xor edx, edx
        xor eax, eax
        mov qword[rbp - 224], rax
        xor eax, eax
        mov qword[rbp - 184], rax
        xor eax, eax
        mov qword[rbp - 208], rax
        mov qword[rbp - 192], rcx
        mov qword[rbp - 72], rbx
        mov dword[rbp - 136], edi
        mov qword[rbp - 200], r8
        mov dword[rbp - 96], r9d
objtool_LBB26_19:
        cmp edx, 2
        je objtool_LBB26_13
        mov dword[rbp - 152], edx
        xor eax, eax
        mov ecx, dword[input_size]
        mov dword[rbp - 80], ecx
        mov dword[rbp - 232], 0
        xor r11d, r11d
        mov dword[rbp - 168], 0
        mov dword[rbp - 104], 0
        mov dword[rbp - 112], 0
        xor ecx, ecx
        mov qword[rbp - 216], rcx
        xor ecx, ecx
        mov qword[rbp - 144], rcx
        xor ecx, ecx
        mov qword[rbp - 160], rcx
objtool_LBB26_21:
        cmp r11d, dword[rbp - 80]
        jae objtool_LBB26_96
        mov ecx, r11d
        mov rdx, qword[source_bytes]
        mov r11d, r11d
        mov qword[rbp - 56], rdx
        movzx edx, byte[rdx + r11]
        inc r11
        cmp edx, 10
        je objtool_LBB26_21
        cmp edx, 13
        je objtool_LBB26_21
        test eax, eax
        jne objtool_LBB26_11
        cmp r9d, edx
        jne objtool_LBB26_11
        xor r10d, r10d
        cmp edi, 5
        jne objtool_LBB26_31
        cmp r11d, dword[rbp - 80]
        jae objtool_LBB26_11
        mov rax, qword[rbp - 56]
        movzx eax, byte[rax + r11]
        add eax, -48
        cmp eax, 9
        ja objtool_LBB26_11
        cmp eax, 4
        je objtool_LBB26_11
        mov qword[rbp - 128], rax
        add ecx, 2
        push 1
        pop rdi
        mov r11d, ecx
        jmp objtool_LBB26_32
objtool_LBB26_31:
        mov edi, r14d
        xor eax, eax
        mov qword[rbp - 128], rax
objtool_LBB26_32:
        xor ebx, ebx
objtool_LBB26_33:
        mov edx, edi
        mov eax, r11d
        cmp rbx, rdx
        jae objtool_LBB26_38
        lea r12d, [r11 + 2]
        cmp r12d, dword[rbp - 80]
        ja objtool_LBB26_11
        inc r11d
        mov r14, qword[rbp - 56]
        mov dword[rbp - 48], edi
        movzx edi, byte[r14 + rax]
        mov r15, r11
        mov qword[rbp - 88], r10
        call ihex_digit
        mov r13d, eax
        movzx edi, byte[r14 + r15]
        call ihex_digit
        mov edi, dword[rbp - 48]
        mov r10, qword[rbp - 88]
        test r13d, r13d
        js objtool_LBB26_11
        test eax, eax
        js objtool_LBB26_11
        shl r13d, 4
        or eax, r13d
        mov byte[rbp + rbx - 592], al
        test rbx, rbx
        movzx ecx, byte[rbp - 592]
        mov edx, ecx
        mov esi, 0
        cmovne edx, esi
        add edi, edx
        movzx eax, al
        add r10d, eax
        inc rbx
        mov r11d, r12d
        jmp objtool_LBB26_33
objtool_LBB26_38:
        movzx edx, r10b
        cmp edx, dword[rbp - 120]
        jne objtool_LBB26_11
        cmp r11d, dword[rbp - 80]
        jae objtool_LBB26_42
        mov rdx, qword[rbp - 56]
        movzx eax, byte[rdx + rax]
        cmp eax, 13
        je objtool_LBB26_42
        cmp eax, 10
        jne objtool_LBB26_11
objtool_LBB26_42:
        movzx r15d, cl
        cmp dword[rbp - 136], 5
        jne objtool_LBB26_47
        mov rdx, qword[rbp - 128]
        mov eax, edx
        and eax, -5
        cmp eax, 2
        sete cl
        cmp edx, 8
        sete dl
        or dl, cl
        movzx ecx, dl
        or ecx, 2
        cmp eax, 3
        push 4
        pop rax
        cmove ecx, eax
        cmp ecx, r15d
        jae objtool_LBB26_11
        mov esi, ecx
        xor eax, eax
        xor r13d, r13d
objtool_LBB26_45:
        cmp rsi, rax
        je objtool_LBB26_52
        shl r13, 8
        movzx edx, byte[rbp + rax - 591]
        or r13, rdx
        inc rax
        jmp objtool_LBB26_45
objtool_LBB26_47:
        movzx eax, word[rbp - 591]
        rol ax, 8
        movzx edx, ax
        mov al, byte[rbp - 589]
        test al, al
        je objtool_LBB26_57
        test edx, edx
        jne objtool_LBB26_11
        cmp al, 1
        jne objtool_LBB26_63
        test cl, cl
        jne objtool_LBB26_63
        push 1
        pop rax
        jmp objtool_LBB26_95
objtool_LBB26_52:
        mov rdx, qword[rbp - 128]
        test edx, edx
        je objtool_LBB26_59
        mov eax, ecx
        not eax
        add r15d, eax
        lea eax, [rdx - 5]
        cmp eax, 1
        ja objtool_LBB26_66
        test r15d, r15d
        jne objtool_LBB26_11
        cmp dword[rbp - 112], 0
        jne objtool_LBB26_11
        xor eax, eax
        mov ecx, dword[rbp - 104]
        push 1
        pop rdx
        mov dword[rbp - 112], edx
        cmp r13, rcx
        je objtool_LBB26_95
        jmp objtool_LBB26_11
objtool_LBB26_57:
        lea eax, [rdx + r15]
        cmp eax, 65536
        ja objtool_LBB26_11
        mov rax, qword[rbp - 144]
        mov rcx, qword[rbp - 160]
        add rax, rcx
        mov r13d, edx
        add r13, rax
        lea rax, [r15 + r13]
        lea rsi, [rbp - 588]
        mov rcx, 4294967296
        cmp rax, rcx
        jbe objtool_LBB26_75
        jmp objtool_LBB26_11
objtool_LBB26_59:
        cmp dword[rbp - 168], 0
        jne objtool_LBB26_11
        cmp dword[rbp - 104], 0
        jne objtool_LBB26_11
        cmp dword[rbp - 112], 0
        jne objtool_LBB26_11
        xor eax, eax
        push 1
        pop rcx
        mov dword[rbp - 168], ecx
        mov dword[rbp - 104], 0
        mov dword[rbp - 112], 0
        test r13, r13
        je objtool_LBB26_95
        jmp objtool_LBB26_11
objtool_LBB26_63:
        lea edx, [rax - 2]
        test dl, -3
        jne objtool_LBB26_68
        cmp cl, 2
        jne objtool_LBB26_68
        movzx ecx, word[rbp - 588]
        rol cx, 8
        movzx ecx, cx
        mov edx, ecx
        shl edx, 4
        shl ecx, 16
        cmp al, 2
        mov rax, qword[rbp - 144]
        cmovne rax, rcx
        mov qword[rbp - 144], rax
        mov rax, qword[rbp - 160]
        cmove rax, rdx
        mov qword[rbp - 160], rax
        jmp objtool_LBB26_94
objtool_LBB26_66:
        cmp edx, 7
        jb objtool_LBB26_72
        push 1
        pop rax
        mov qword[rbp - 216], r13
        test r15d, r15d
        je objtool_LBB26_95
        jmp objtool_LBB26_11
objtool_LBB26_68:
        lea edx, [rax - 3]
        test dl, -3
        jne objtool_LBB26_11
        cmp cl, 4
        jne objtool_LBB26_11
        cmp dword[rbp - 232], 0
        jne objtool_LBB26_11
        movzx ecx, word[rbp - 588]
        rol cx, 8
        cmp al, 3
        movzx eax, cx
        push 4
        pop rcx
        push 16
        pop rdx
        cmovne ecx, edx
        shl rax, cl
        movzx ecx, word[rbp - 586]
        rol cx, 8
        movzx ecx, cx
        add rcx, rax
        mov qword[rbp - 216], rcx
        xor eax, eax
        push 1
        pop rcx
        mov dword[rbp - 232], ecx
        jmp objtool_LBB26_95
objtool_LBB26_72:
        cmp dword[rbp - 112], 0
        jne objtool_LBB26_11
        mov eax, r15d
        add rax, r13
        shl ecx, 3
        push 1
        pop rdx
        shl rdx, cl
        cmp rax, rdx
        ja objtool_LBB26_11
        lea rax, [rbp - 591]
        add rsi, rax
        inc dword[rbp - 104]
        mov dword[rbp - 112], 0
objtool_LBB26_75:
        test r15d, r15d
        je objtool_LBB26_11
        mov rax, qword[section_adjust]
        cmp byte[rbp - 240], 45
        jne objtool_LBB26_78
        sub r13, rax
        jae objtool_LBB26_79
        jmp objtool_LBB26_11
objtool_LBB26_78:
        add r13, rax
        jb objtool_LBB26_11
objtool_LBB26_79:
        mov edx, r15d
        mov rax, 4294967296
        sub rax, rdx
        cmp r13, rax
        ja objtool_LBB26_11
        cmp dword[hex_output], 0
        mov rbx, r11
        je objtool_LBB26_85
        mov rax, qword[rbp - 224]
        lea r14d, [r15 + rax]
        mov eax, dword[rbp - 80]
        shr eax, 1
        cmp r14d, eax
        ja objtool_LBB26_11
        mov r12d, dword[rbp - 224]
        add r12, qword[rbp - 200]
        mov rdi, r12
        call memcpy
        mov r11, rbx
        mov eax, dword[input_size]
        mov dword[rbp - 80], eax
        cmp dword[rbp - 184], 0
        je objtool_LBB26_91
        mov rdi, qword[rbp - 184]
        lea eax, [rdi - 1]
        shl rax, 4
        mov rsi, qword[rbp - 72]
        mov edx, dword[rsi + rax]
        mov ecx, dword[rsi + rax + 4]
        add rdx, rcx
        cmp rdx, r13
        jne objtool_LBB26_90
        add rax, rsi
        add rax, 4
        add ecx, r15d
        mov dword[rax], ecx
        jmp objtool_LBB26_92
objtool_LBB26_85:
        cmp dword[rbp - 152], 0
        je objtool_LBB26_93
        sub r13d, dword[rbp - 192]
        mov rax, qword[result_bytes]
        xor edi, edi
        mov r10, qword[rbp - 72]
objtool_LBB26_87:
        cmp rdx, rdi
        je objtool_LBB26_94
        lea r8, [rdi + r13]
        mov ecx, r8d
        and cl, 7
        push 1
        pop r9
        shl r9d, cl
        mov ecx, r8d
        shr ecx, 3
        movzx r10d, byte[r10 + rcx]
        mov r11d, r8d
        and r11d, 7
        bt r10d, r11d
        jb objtool_LBB26_11
        mov r11, rbx
        or r9b, r10b
        mov r10, qword[rbp - 72]
        mov byte[r10 + rcx], r9b
        mov cl, byte[rsi + rdi]
        mov r8d, r8d
        mov byte[rax + r8], cl
        inc rdi
        jmp objtool_LBB26_87
objtool_LBB26_90:
        cmp edi, 4194303
        ja objtool_LBB26_11
objtool_LBB26_91:
        mov rcx, qword[rbp - 184]
        mov eax, ecx
        inc ecx
        mov qword[rbp - 184], rcx
        shl rax, 4
        mov rcx, qword[rbp - 72]
        mov dword[rcx + rax], r13d
        mov dword[rcx + rax + 4], r15d
        mov qword[rcx + rax + 8], r12
objtool_LBB26_92:
        xor eax, eax
        mov ecx, r14d
        mov qword[rbp - 224], rcx
        jmp objtool_LBB26_95
objtool_LBB26_93:
        mov rax, qword[rbp - 192]
        cmp rax, r13
        cmovae rax, r13
        mov qword[rbp - 192], rax
        add rdx, r13
        mov rax, qword[rbp - 208]
        cmp rax, rdx
        cmovbe rax, rdx
        mov qword[rbp - 208], rax
objtool_LBB26_94:
        xor eax, eax
objtool_LBB26_95:
        mov rbx, qword[rbp - 72]
        mov edi, dword[rbp - 136]
        mov r9d, dword[rbp - 96]
        push 5
        pop r14
        jmp objtool_LBB26_21
objtool_LBB26_96:
        test eax, eax
        je objtool_LBB26_11
        cmp dword[hex_output], 0
        jne objtool_LBB26_201
        mov edx, dword[rbp - 152]
        test edx, edx
        je objtool_LBB26_100
objtool_LBB26_99:
        inc edx
        jmp objtool_LBB26_19
objtool_LBB26_100:
        mov rdx, qword[rbp - 208]
        test rdx, rdx
        mov rax, qword[rbp - 192]
        cmove rax, rdx
        mov qword[rbp - 192], rax
        mov rax, qword[pad_to]
        cmp rax, rdx
        cmova rdx, rax
        mov rax, 4294967296
        mov rcx, rdx
        mov qword[rbp - 208], rdx
        cmp rdx, rax
        ja objtool_LBB26_11
        mov rax, qword[rbp - 208]
        sub rax, qword[rbp - 192]
        cmp rax, 67108864
        ja objtool_LBB26_11
        mov dword[used], eax
        mov rcx, qword[result_bytes]
        mov dl, byte[gap_byte]
        xor esi, esi
objtool_LBB26_103:
        cmp rax, rsi
        je objtool_LBB26_105
        mov byte[rcx + rsi], dl
        inc rsi
        jmp objtool_LBB26_103
objtool_LBB26_105:
        add rax, 7
        shr rax, 3
        xor ecx, ecx
        mov edx, dword[rbp - 152]
objtool_LBB26_106:
        cmp rax, rcx
        je objtool_LBB26_99
        mov byte[rbx + rcx], 0
        inc rcx
        jmp objtool_LBB26_106
objtool_LBB26_108:
        mov rax, qword[source_bytes]
        cmp dword[rax], 1179403647
        sete cl
objtool_LBB26_109:
        and dword[linked_image], 0
        and dword[elf32], 0
        mov r12d, dword[input_format]
        push 52
        pop r10
        push 64
        pop r11
        push 40
        pop r9
        cmp r12d, 1
        jne objtool_LBB26_113
        push 3
        pop rbx
        mov r14d, dword[output_format]
        xor eax, eax
        cmp r14d, 7
        sete al
        mov dword[elf32], eax
        xor eax, eax
        lea rcx, [hdr]
objtool_LBB26_111:
        cmp rax, 64
        je objtool_LBB26_126
        mov byte[rax + rcx], 0
        inc rax
        jmp objtool_LBB26_111
objtool_LBB26_113:
        cmp r12d, 2
        setne dl
        cmp r12d, 7
        setne al
        and al, dl
        test r12d, r12d
        sete dl
        cmp al, 1
        jne objtool_LBB26_133
        and dl, cl
        jne objtool_LBB26_133
        xor r14d, r14d
        mov ebx, 0
        mov r13, r8
        cmp r8d, 64
        jb objtool_LBB26_117
        mov rax, qword[source_bytes]
        cmp word[rax], 23117
        sete bl
objtool_LBB26_117:
        call big_object
        mov r15d, eax
        test bl, bl
        mov r11, r13
        je objtool_LBB26_122
        mov rax, qword[source_bytes]
        mov r14d, dword[rax + 60]
        lea rcx, [objtool_L_str_240]
        mov qword[rbp - 64], rcx
        cmp r11d, r14d
        jb objtool_LBB26_13
        mov rcx, r11
        sub rcx, r14
        cmp rcx, 24
        jb objtool_LBB26_13
        cmp dword[rax + r14], 17744
        jne objtool_LBB26_13
        add r14d, 4
objtool_LBB26_122:
        xor eax, eax
        test r15d, r15d
        setne al
        push 20
        pop rdx
        push 56
        pop rcx
        cmove ecx, edx
        mov dword[coff_header], ecx
        lea eax, [rax + rax + 18]
        mov dword[coff_width], eax
        lea rax, [objtool_L_str_240]
        mov qword[rbp - 64], rax
        cmp r11d, r14d
        jb objtool_LBB26_13
        mov r9d, r14d
        mov rax, r11
        sub rax, r9
        cmp rax, rcx
        jb objtool_LBB26_13
        mov rax, qword[source_bytes]
        lea r13, [rax + r9]
        add rax, r9
        add rax, 6
        test r15d, r15d
        cmove rax, r13
        movzx r14d, word[rax]
        je objtool_LBB26_153
        mov r10d, dword[r13 + 44]
        xor eax, eax
        jmp objtool_LBB26_154
objtool_LBB26_126:
        lea rdi, [hdr]
        lea rsi, [objtool_L_str_259]
        push 7
        pop rdx
        mov r15d, r9d
        mov r12d, r10d
        mov r13d, r11d
        call memcpy
        cmp r14d, 7
        sete al
        push 62
        pop rcx
        cmove ecx, ebx
        cmovne r12d, r13d
        cmovne r15d, r13d
        mov dl, 2
        sub dl, al
        mov byte[hdr+4], dl
        mov word[hdr+16], 1
        mov word[hdr+18], cx
        mov dword[hdr+20], 1
        mov word[hdr+52], r12w
        mov word[hdr+58], r15w
        mov dword[sec_count], 5
        mov dword[shstrings], 4
        call section_tables
        test eax, eax
        je objtool_LBB26_135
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
        mov qword[rbp - 80], rdx
        mov qword[rax + 96], rdx
        and qword[rax + 104], 0
        push 1
        pop rcx
        mov qword[rax + 112], rcx
        and qword[rax + 120], 0
        xor edx, edx
        cmp dword[elf32], 0
        sete dl
        lea esi, [8*rdx + 16]
        lea edi, [8*rdx]
        lea edi, [4*rdi + 64]
        lea rdx, [4*rdx + 4]
        mov r8, 8589934592
        mov qword[rax + 128], r8
        movups dqword[rax + 136], xmm0
        and qword[rax + 152], 0
        mov qword[rax + 160], rdi
        mov rdi, 4294967299
        mov qword[rax + 168], rdi
        mov qword[rax + 176], rdx
        mov qword[rax + 184], rsi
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
        movups dqword[rax + 208], xmm0
        movdqu xmm0, dqword[rax + 288]
        mov rcx, qword[rax + 304]
        mov rdx, qword[rax + 312]
        movdqu dqword[rax + 224], xmm0
        mov qword[rax + 240], rcx
        mov qword[rax + 248], rdx
        mov rax, qword[names]
        lea rcx, [objtool_L_str_260]
        mov qword[rax + 8], rcx
        lea rcx, [objtool_L_str_261]
        mov qword[rax + 16], rcx
        lea rcx, [objtool_L_str_262]
        mov qword[rax + 24], rcx
        lea rcx, [objtool_L_str_263]
        mov qword[rax + 32], rcx
        mov rax, qword[source_bytes]
        mov rcx, qword[payload]
        mov qword[rcx + 8], rax
        lea rax, [resource_sym]
        mov qword[rcx + 16], rax
        lea rax, [objtool_L_str_264]
        mov qword[resource_name], rax
        xor r12d, r12d
        push 95
        pop rbx
objtool_LBB26_128:
        cmp r12, 3
        je objtool_LBB26_462
        imul r14, r12, 4120
        lea r15, [resource_keys]
        lea rdi, [r15 + r14]
        mov qword[rbp - 48], rdi
        lea rsi, [objtool_L_str_265]
        push 8
        pop rdx
        call memcpy
        add r14, r15
        add r14, 8
        mov rax, qword[rbp - 88]
objtool_LBB26_130:
        mov cl, byte[rax]
        test cl, cl
        je objtool_LBB26_132
        lea edx, [rcx - 48]
        movzx esi, cl
        and cl, -33
        add cl, -65
        cmp cl, 26
        mov ecx, ebx
        cmovb ecx, esi
        cmp dl, 10
        cmovb ecx, esi
        mov byte[r14], cl
        inc r14
        inc rax
        jmp objtool_LBB26_130
objtool_LBB26_132:
        cmp r12, 1
        lea r15, [objtool_L_str_268]
        lea rax, [objtool_L_str_267]
        cmove r15, rax
        test r12, r12
        lea rax, [objtool_L_str_266]
        cmove r15, rax
        mov r13, qword[rbp - 80]
        cmove r13, r12
        mov rdi, r15
        call length
        lea edx, [rax + 1]
        mov rdi, r14
        mov rsi, r15
        call memcpy
        lea rax, [r12 + 1]
        lea rcx, [resource_name]
        mov rdx, qword[rbp - 48]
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
        jmp objtool_LBB26_128
objtool_LBB26_133:
        cmp r8d, 5
        jae objtool_LBB26_136
        push 2
        pop rcx
        xor edi, edi
        jmp objtool_LBB26_137
objtool_LBB26_135:
        lea rax, [objtool_L_str_236]
        jmp objtool_LBB26_12
objtool_LBB26_136:
        mov rcx, qword[source_bytes]
        xor edi, edi
        cmp byte[rcx + 4], 1
        sete dil
        lea ecx, [rdi + 4*rdi]
        add ecx, 2
objtool_LBB26_137:
        mov dword[elf32], edi
        cmp r12d, ecx
        setne dl
        not al
        lea rsi, [objtool_L_str_237]
        mov qword[rbp - 64], rsi
        test al, dl
        jne objtool_LBB26_13
        mov qword[rbp - 48], rdi
        mov esi, dword[output_format]
        cmp esi, 2
        setne al
        cmp esi, 7
        setne dl
        mov dword[rbp - 80], esi
        cmp esi, ecx
        je objtool_LBB26_140
        and al, dl
        je objtool_LBB26_13
objtool_LBB26_140:
        mov rax, qword[rbp - 48]
        test eax, eax
        cmove r10d, r11d
        sete byte[rbp - 56]
        cmove r9d, r11d
        cmp r8d, r10d
        jae objtool_LBB26_143
objtool_LBB26_141:
        cmp dword[elf32], 0
        lea rax, [objtool_L_str_239]
        lea rcx, [objtool_L_str_238]
        cmove rcx, rax
objtool_LBB26_142:
        mov qword[rbp - 64], rcx
        jmp objtool_LBB26_13
objtool_LBB26_143:
        mov dword[rbp - 136], r10d
        mov dword[rbp - 72], r9d
        mov qword[rbp - 64], r8
        mov r12, qword[source_bytes]
        test eax, eax
        je objtool_LBB26_163
        lea rsi, [objtool_L_str_269]
        mov rdi, r12
        call starts
        test eax, eax
        je objtool_LBB26_141
        cmp word[r12 + 18], 3
        jne objtool_LBB26_141
        mov byte[rbp - 592], 0
        push 1
        pop rax
objtool_LBB26_147:
        mov byte[rbp + rax - 592], 0
        inc rax
        cmp rax, 16
        jne objtool_LBB26_147
        movzx eax, word[r12 + 16]
        mov word[rbp - 576], ax
        mov word[rbp - 574], 3
        mov eax, dword[r12 + 20]
        mov dword[rbp - 572], eax
        movq xmm0, qword[r12 + 24]
        pxor xmm1, xmm1
        punpckldq xmm0, xmm1
        movdqu dqword[rbp - 568], xmm0
        mov eax, dword[r12 + 32]
        mov qword[rbp - 552], rax
        mov eax, dword[r12 + 36]
        mov dword[rbp - 544], eax
        mov rax, qword[r12 + 40]
        mov qword[rbp - 540], rax
        mov eax, dword[r12 + 48]
        mov dword[rbp - 532], eax
        movups xmm0, dqword[rbp - 592]
        movups dqword[hdr], xmm0
        movups xmm0, dqword[rbp - 576]
        movups dqword[hdr+16], xmm0
        movups xmm0, dqword[rbp - 560]
        movups dqword[hdr+32], xmm0
        movdqu xmm0, dqword[rbp - 544]
        movdqu dqword[hdr+48], xmm0
        lea rdi, [hdr]
        push 16
        pop rdx
        mov rsi, r12
        call memcpy
        cmp dword[rbp - 80], 1
        mov rsi, qword[rbp - 64]
        mov edi, dword[rbp - 72]
        mov edx, dword[rbp - 136]
        je objtool_LBB26_165
        movzx eax, word[hdr+16]
        and eax, -2
        cmp ax, 2
        jne objtool_LBB26_165
        test byte[extract_symbol], 1
        jne objtool_LBB26_165
        call dump_only
        mov ecx, eax
        xor ecx, 1
        mov dword[linked_image], ecx
        test eax, eax
        je objtool_LBB26_208
        mov rsi, qword[rbp - 64]
        mov edi, dword[rbp - 72]
        mov edx, dword[rbp - 136]
        jmp objtool_LBB26_166
objtool_LBB26_153:
        movzx r10d, word[r13 + 2]
        movzx eax, word[r13 + 16]
objtool_LBB26_154:
        cmp r14w, -31132
        setne dl
        cmp r14w, 332
        setne sil
        test dl, sil
        jne objtool_LBB26_13
        test r10d, r10d
        je objtool_LBB26_13
        test bl, bl
        je objtool_LBB26_159
        cmp r12d, 8
        je objtool_LBB26_13
        cmp dword[output_format], 8
        je objtool_LBB26_13
objtool_LBB26_159:
        test r15d, r15d
        je objtool_LBB26_186
        xor edx, edx
        lea rsi, [coff_read.uuid]
objtool_LBB26_161:
        cmp rdx, 16
        je objtool_LBB26_197
        mov dil, byte[r13 + rdx + 12]
        lea r8, [rdx + 1]
        cmp dil, byte[rdx + rsi]
        mov rdx, r8
        je objtool_LBB26_161
        jmp objtool_LBB26_13
objtool_LBB26_163:
        lea rbx, [hdr]
        push 64
        pop rdx
        mov rdi, rbx
        mov rsi, r12
        call memcpy
        lea rsi, [objtool_L_str_259]
        mov rdi, rbx
        call starts
        test eax, eax
        mov rsi, qword[rbp - 64]
        mov edi, dword[rbp - 72]
        mov edx, dword[rbp - 136]
        je objtool_LBB26_141
        cmp word[hdr+18], 62
        jne objtool_LBB26_141
objtool_LBB26_165:
        and dword[linked_image], 0
        xor ecx, ecx
objtool_LBB26_166:
        cmp dword[hdr+20], 1
        jne objtool_LBB26_141
        movzx eax, word[hdr+52]
        cmp edx, eax
        jne objtool_LBB26_141
        movzx eax, word[hdr+58]
        cmp edi, eax
        jne objtool_LBB26_141
        cmp word[hdr+60], -257
        ja objtool_LBB26_141
        mov rax, qword[hdr+40]
        mov edx, edx
        cmp rax, rdx
        jb objtool_LBB26_141
        xor edx, edx
        mov r8b, byte[rbp - 56]
        mov dl, r8b
        mov qword[rbp - 88], rdx
        lea r15d, [4*rdx + 4]
        lea r13d, [r15 - 1]
        test eax, r13d
        jne objtool_LBB26_141
        sub rsi, rax
        jb objtool_LBB26_141
        mov eax, edi
        mov qword[rbp - 56], rax
        cmp rsi, rax
        jb objtool_LBB26_141
        movzx ebx, word[hdr+16]
        mov r14b, byte[extract_symbol]
        test ecx, ecx
        jne objtool_LBB26_179
        cmp bx, 1
        je objtool_LBB26_179
        test r14b, 1
        jne objtool_LBB26_179
        call dump_only
        test eax, eax
        sete al
        cmp dword[rbp - 80], 1
        setne cl
        lea edx, [rbx - 4]
        cmp dx, -2
        jb objtool_LBB26_141
        and cl, al
        jne objtool_LBB26_141
objtool_LBB26_179:
        cmp bx, 1
        sete al
        not r14b
        or r14b, al
        test r14b, 1
        jne objtool_LBB26_183
        cmp bx, 2
        jne objtool_LBB26_141
        cmp dword[address_count], 0
        jne objtool_LBB26_141
        cmp byte[section_adjust+8], 0
        jne objtool_LBB26_141
objtool_LBB26_183:
        mov qword[rbp - 80], r13
        lea rbx, [rbp - 328]
        mov rdi, rbx
        xor esi, esi
        call elf_section
        cmp dword[rbx + 4], 0
        jne objtool_LBB26_141
        movzx eax, word[hdr+60]
        mov dword[sec_count], eax
        mov rcx, qword[rbp - 296]
        test eax, eax
        je objtool_LBB26_278
        test rcx, rcx
        jne objtool_LBB26_141
        jmp objtool_LBB26_280
objtool_LBB26_186:
        cmp r10d, 65280
        setb dl
        or dl, bl
        cmp dl, 1
        jne objtool_LBB26_13
objtool_LBB26_187:
        add r9d, ecx
        add r9d, eax
        cmp r11d, r9d
        jb objtool_LBB26_13
        mov ecx, r10d
        imul rcx, rcx, 40
        sub r11, r9
        cmp r11, rcx
        jb objtool_LBB26_13
        test bl, bl
        mov qword[rbp - 56], r10
        je objtool_LBB26_202
        cmp eax, 2
        jb objtool_LBB26_13
        xor ecx, ecx
        cmp r14w, -31132
        sete cl
        movzx edx, word[r13 + 20]
        shl ecx, 8
        add ecx, 267
        cmp ecx, edx
        jne objtool_LBB26_13
        mov qword[rbp - 48], r9
        cmp byte[padding], 0
        je objtool_LBB26_271
objtool_LBB26_193:
        cmp eax, 32
        jb objtool_LBB26_13
        mov eax, dword[r13 + 48]
        mov qword[rbp - 80], rax
        cmp r14w, -31132
        jne objtool_LBB26_196
        mov rcx, qword[rbp - 80]
        shl rcx, 32
        mov eax, dword[r13 + 44]
        or rcx, rax
        mov qword[rbp - 80], rcx
objtool_LBB26_196:
        mov r10, qword[rbp - 56]
        jmp objtool_LBB26_204
objtool_LBB26_197:
        cmp dword[r13 + 28], 0
        jne objtool_LBB26_13
        cmp dword[r13 + 32], 0
        jne objtool_LBB26_13
        cmp dword[r13 + 36], 0
        jne objtool_LBB26_13
        cmp dword[r13 + 40], 0
        jne objtool_LBB26_13
        jmp objtool_LBB26_187
objtool_LBB26_201:
        xor eax, eax
        mov qword[rbp - 64], rax
        mov rdi, qword[rbp - 184]
        mov rsi, qword[rbp - 216]
        xor edx, edx
        call firmware_write
        test eax, eax
        jne objtool_LBB26_13
        jmp objtool_LBB26_11
objtool_LBB26_202:
        mov qword[rbp - 48], r9
objtool_LBB26_203:
        xor eax, eax
        mov qword[rbp - 80], rax
objtool_LBB26_204:
        lea r12d, [r10 + 1]
        mov dword[original_count], r12d
        imul edi, r12d, 101
        call section_workspace
        test eax, eax
        je objtool_LBB26_13
        mov rcx, qword[sections]
        mov eax, r12d
        mov rdx, rax
        shl rdx, 6
        mov qword[rbp - 144], rcx
        add rdx, rcx
        mov qword[names], rdx
        mov qword[rbp - 136], rdx
        lea rcx, [rdx + 8*rax]
        mov qword[payload], rcx
        mov qword[rbp - 160], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_original], rcx
        mov qword[rbp - 168], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_index], rcx
        lea rdx, [rcx + 4*rax]
        mov qword[rbp - 152], rdx
        mov qword[coff_names], rdx
        shl rax, 2
        xor edx, edx
        push -1
        pop rsi
        mov r8, qword[rbp - 48]
        mov r9, qword[rbp - 56]
objtool_LBB26_206:
        cmp rax, rdx
        je objtool_LBB26_229
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB26_206
objtool_LBB26_208:
        cmp qword[rbp - 88], 0
        je objtool_LBB26_141
        cmp dword[address_count], 0
        jne objtool_LBB26_141
        cmp byte[section_adjust+8], 0
        jne objtool_LBB26_141
        cmp byte[start_set], 0
        jne objtool_LBB26_141
        cmp byte[start_adjust+8], 0
        jne objtool_LBB26_141
        or r14b, byte[padding]
        test r14b, 1
        jne objtool_LBB26_141
        test byte[only], 1
        jne objtool_LBB26_141
        test byte[editing], 1
        jne objtool_LBB26_141
        cmp dword[debug_mode], 0
        jne objtool_LBB26_141
        test byte[debug_only], 1
        jne objtool_LBB26_141
        cmp dword[dwo], 2
        je objtool_LBB26_141
        cmp dword[add_count], 0
        jne objtool_LBB26_141
        cmp qword[symbol_prefix], 0
        jne objtool_LBB26_141
        cmp qword[section_prefix], 0
        jne objtool_LBB26_141
        cmp qword[alloc_prefix], 0
        jne objtool_LBB26_141
        test byte[elf_rules], 1
        jne objtool_LBB26_141
        xor eax, eax
        mov edx, 16432
objtool_LBB26_225:
        cmp r15, rax
        je objtool_LBB26_276
        mov esi, dword[r13]
        cmp esi, 14
        ja objtool_LBB26_277
        bt edx, esi
        jae objtool_LBB26_277
        inc rax
        add r13, 48
        jmp objtool_LBB26_225
objtool_LBB26_229:
        movzx eax, bl
        inc eax
        pxor xmm0, xmm0
        movdqu dqword[hdr], xmm0
        mov word[hdr+16], ax
        mov word[hdr+18], r14w
        movdqu dqword[hdr+20], xmm0
        movdqu dqword[hdr+36], xmm0
        cmp dword[hex_output], 0
        movdqu dqword[hdr+48], xmm0
        setne al
        and al, bl
        cmp al, 1
        jne objtool_LBB26_232
        mov eax, dword[r13 + 36]
        test rax, rax
        je objtool_LBB26_232
        add rax, qword[rbp - 80]
        mov qword[hdr+24], rax
        jb objtool_LBB26_13
objtool_LBB26_232:
        lea rax, [r13 + 48]
        add r13, 8
        test r15d, r15d
        cmovne r13, rax
        mov eax, r8d
        mov ecx, dword[r13]
        mov edi, dword[r13 + 4]
        mov edx, dword[coff_width]
        imul rdi, rdx
        add rdi, rcx
        mov rcx, qword[source_bytes]
        add r8, rcx
        mov edx, dword[input_size]
        imul r10d, r9d, 40
        add r10d, eax
        mov dword[rbp - 232], r10d
        mov r10, rdx
        sub r10, rdi
        setae al
        mov qword[rbp - 200], r10
        cmp r10, 4
        setae r10b
        and r10b, al
        mov byte[rbp - 216], r10b
        mov qword[rbp - 184], rcx
        add rdi, rcx
        mov qword[rbp - 240], rdi
        cmp qword[alloc_prefix], 0
        setne al
        cmp dword[output_format], 1
        setne cl
        and cl, al
        mov byte[rbp - 192], cl
        mov rax, 4294967296
        dec rax
        cmp r14w, -31132
        cmove rax, rsi
        sub rax, qword[rbp - 80]
        mov qword[rbp - 208], rax
        push 1
        pop r10
        xor r13d, r13d
        mov qword[rbp - 48], r8
        mov qword[rbp - 224], rdx
objtool_LBB26_233:
        cmp r10d, r9d
        ja objtool_LBB26_274
        imul esi, r10d, 40
        add esi, -40
        mov r9d, dword[r8 + rsi + 16]
        mov ecx, dword[r8 + rsi + 20]
        mov edi, dword[r8 + rsi + 36]
        test rcx, rcx
        je objtool_LBB26_239
        cmp edx, ecx
        jb objtool_LBB26_13
        mov rax, rdx
        sub rax, rcx
        cmp rax, r9
        jb objtool_LBB26_13
        test r9d, r9d
        je objtool_LBB26_239
        cmp ecx, dword[rbp - 232]
        jb objtool_LBB26_13
objtool_LBB26_239:
        test r9d, r9d
        je objtool_LBB26_242
        test ecx, ecx
        jne objtool_LBB26_242
        mov eax, edi
        and eax, 128
        je objtool_LBB26_13
objtool_LBB26_242:
        add rsi, r8
        test bl, bl
        mov qword[rbp - 128], r13
        mov qword[rbp - 96], rcx
        mov dword[rbp - 72], edi
        je objtool_LBB26_244
        mov eax, dword[rsi + 8]
        cmp eax, r9d
        mov ecx, r9d
        cmovb ecx, eax
        test eax, eax
        cmove ecx, r9d
        mov eax, ecx
        mov qword[rbp - 120], rax
        jmp objtool_LBB26_245
objtool_LBB26_244:
        mov qword[rbp - 120], r9
objtool_LBB26_245:
        mov dword[rbp - 112], r10d
        mov r15d, r10d
        lea r12, [r15 + 8*r15]
        mov r13, qword[rbp - 152]
        lea r14, [r12 + r13]
        mov rdi, r14
        push 8
        pop rdx
        mov qword[rbp - 88], rsi
        call memcpy
        mov r11, qword[rbp - 88]
        mov byte[r13 + r12 + 8], 0
        mov rax, qword[rbp - 136]
        mov qword[rax + 8*r15], r14
        cmp byte[r11], 47
        mov r8, qword[rbp - 48]
        mov r13, qword[rbp - 128]
        jne objtool_LBB26_257
        mov ecx, r13d
        add rcx, r8
        xor eax, eax
        push 1
        pop rdx
objtool_LBB26_247:
        cmp rdx, 8
        je objtool_LBB26_251
        movzx esi, byte[rcx + rdx]
        test esi, esi
        je objtool_LBB26_251
        lea edi, [rsi - 58]
        cmp dil, -10
        jb objtool_LBB26_13
        imul eax, eax, 10
        add eax, esi
        add eax, -48
        inc rdx
        jmp objtool_LBB26_247
objtool_LBB26_251:
        cmp byte[rbp - 216], 0
        je objtool_LBB26_13
        cmp eax, 4
        mov rdx, qword[rbp - 240]
        jb objtool_LBB26_13
        mov ecx, dword[rdx]
        cmp eax, ecx
        jae objtool_LBB26_13
        cmp qword[rbp - 200], rcx
        jb objtool_LBB26_13
        cmp byte[rdx + rcx - 1], 0
        jne objtool_LBB26_13
        mov r14d, eax
        add r14, rdx
        mov rax, qword[rbp - 136]
        mov qword[rax + 8*r15], r14
objtool_LBB26_257:
        mov rax, qword[rbp - 168]
        mov qword[rax + 8*r15], r14
        mov r10d, dword[rbp - 72]
        test r10b, 96
        setne r12b
        test r10w, 2560
        sete al
        cmp byte[rbp - 192], 0
        mov qword[rbp - 104], r15
        je objtool_LBB26_265
        mov rax, qword[rbp - 136]
        mov r14, qword[rax + 8*r15]
        mov rdi, r14
        lea rsi, [objtool_L_str_274]
        call starts
        mov r12b, 1
        mov cl, 1
        test eax, eax
        mov r15, qword[rbp - 120]
        jne objtool_LBB26_263
        mov rdi, r14
        lea rsi, [objtool_L_str_273]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB26_263
        mov rdi, r14
        lea rsi, [objtool_L_str_275]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB26_263
        mov rdi, r14
        lea rsi, [objtool_L_str_276]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB26_263
        mov rdi, r14
        lea rsi, [objtool_L_str_277]
        call starts
        test eax, eax
        setne cl
objtool_LBB26_263:
        mov r10d, dword[rbp - 72]
        test r10b, -96
        mov r8, qword[rbp - 48]
        mov r11, qword[rbp - 88]
        jne objtool_LBB26_266
        mov eax, r10d
        shr al, 6
        xor cl, 1
        and cl, al
        mov r12d, ecx
        jmp objtool_LBB26_266
objtool_LBB26_265:
        and r12b, al
        mov r15, qword[rbp - 120]
objtool_LBB26_266:
        mov edx, dword[r11 + 12]
        mov eax, r15d
        cmp qword[rbp - 80], 0
        mov r9, qword[rbp - 56]
        je objtool_LBB26_270
        test edx, edx
        je objtool_LBB26_270
        mov rcx, qword[rbp - 208]
        sub rcx, rdx
        setae sil
        cmp rcx, rax
        setae dil
        and dil, sil
        mov ecx, 0
        cmovne rcx, qword[rbp - 80]
        cmp dil, 1
        jne objtool_LBB26_13
        add rdx, rcx
objtool_LBB26_270:
        shr r10d, 20
        and r10d, 15
        mov ecx, r10d
        push 1
        pop rdi
        sub ecx, edi
        mov esi, edi
        shl esi, cl
        cmp r10d, edi
        cmovb esi, edi
        mov r14, qword[rbp - 104]
        mov rcx, r14
        shl rcx, 6
        mov r11, qword[rbp - 96]
        test r11, r11
        push 8
        pop r10
        cmove edi, r10d
        mov r10, qword[rbp - 144]
        and dword[r10 + rcx], 0
        mov dword[r10 + rcx + 4], edi
        movzx edi, r12b
        add edi, edi
        mov qword[r10 + rcx + 8], rdi
        mov qword[r10 + rcx + 16], rdx
        and qword[r10 + rcx + 24], 0
        mov qword[r10 + rcx + 32], rax
        and qword[r10 + rcx + 40], 0
        mov qword[r10 + rcx + 48], rsi
        and qword[r10 + rcx + 56], 0
        add r11, qword[rbp - 184]
        mov rax, qword[rbp - 160]
        mov qword[rax + 8*r14], r11
        mov r10d, dword[rbp - 112]
        inc r10d
        add r13d, 40
        mov rdx, qword[rbp - 224]
        jmp objtool_LBB26_233
objtool_LBB26_271:
        cmp dword[address_count], 0
        jne objtool_LBB26_193
        cmp byte[section_adjust+8], 0
        jne objtool_LBB26_193
        cmp dword[hex_output], 0
        je objtool_LBB26_203
        jmp objtool_LBB26_193
objtool_LBB26_274:
        movzx edi, word[hdr+18]
        call coff_target
        mov sil, 1
        test eax, eax
        jne objtool_LBB26_463
        lea rax, [objtool_L_str_241]
        jmp objtool_LBB26_12
objtool_LBB26_276:
        mov rax, r15
objtool_LBB26_277:
        cmp rax, rbx
        mov rsi, qword[rbp - 64]
        mov edi, dword[rbp - 72]
        mov edx, dword[rbp - 136]
        jl objtool_LBB26_141
        jmp objtool_LBB26_166
objtool_LBB26_278:
        lea rax, [rcx - 1048577]
        cmp rax, -983297
        jb objtool_LBB26_141
        mov dword[sec_count], ecx
        mov eax, ecx
objtool_LBB26_280:
        movzx ecx, word[hdr+62]
        mov dword[shstrings], ecx
        cmp ecx, 65535
        je objtool_LBB26_283
        cmp cx, -257
        ja objtool_LBB26_141
        cmp dword[rbp - 288], 0
        je objtool_LBB26_285
        jmp objtool_LBB26_141
objtool_LBB26_283:
        mov ecx, dword[rbp - 288]
        cmp ecx, 65280
        jb objtool_LBB26_141
        mov dword[shstrings], ecx
objtool_LBB26_285:
        cmp ecx, eax
        jae objtool_LBB26_141
        cmp eax, 2
        jb objtool_LBB26_141
        test ecx, ecx
        je objtool_LBB26_141
        mov ecx, dword[input_size]
        sub rcx, qword[hdr+40]
        jb objtool_LBB26_141
        mov eax, eax
        imul rax, qword[rbp - 56]
        cmp rcx, rax
        jb objtool_LBB26_141
        call section_tables
        test eax, eax
        je objtool_LBB26_141
        cmp dword[elf32], 0
        je objtool_LBB26_296
        xor r13d, r13d
        xor r14d, r14d
objtool_LBB26_293:
        mov r12d, dword[sec_count]
        mov rbx, qword[sections]
        cmp r14, r12
        jae objtool_LBB26_295
        add rbx, r13
        mov rdi, rbx
        mov esi, r14d
        call elf_section
        inc r14
        add r13, 64
        jmp objtool_LBB26_293
objtool_LBB26_295:
        mov eax, dword[elf32]
        mov r14, qword[source_bytes]
        jmp objtool_LBB26_297
objtool_LBB26_296:
        mov rbx, qword[sections]
        mov r14, qword[source_bytes]
        mov rsi, qword[hdr+40]
        add rsi, r14
        mov r12d, dword[sec_count]
        mov rdx, r12
        shl rdx, 6
        mov rdi, rbx
        call memcpy
        xor eax, eax
objtool_LBB26_297:
        mov rcx, qword[rbp - 88]
        lea rcx, [8*rcx + 16]
        mov qword[rbp - 136], rcx
        mov ecx, dword[input_size]
        mov rdx, qword[payload]
        mov qword[rbp - 88], rdx
        add rbx, 112
        push 1
        pop rdx
        mov rsi, 4294967296
objtool_LBB26_298:
        cmp rdx, r12
        jae objtool_LBB26_312
        cmp dword[rbx - 8], r12d
        jae objtool_LBB26_141
        mov rdi, qword[rbx]
        lea r8, [rdi - 1]
        test rdi, r8
        jne objtool_LBB26_141
        mov edi, dword[rbx - 44]
        cmp edi, 8
        je objtool_LBB26_304
        mov r8, rcx
        sub r8, qword[rbx - 24]
        jb objtool_LBB26_141
        cmp r8, qword[rbx - 16]
        jb objtool_LBB26_141
objtool_LBB26_304:
        test eax, eax
        je objtool_LBB26_308
        cmp word[hdr+16], 1
        je objtool_LBB26_308
        test byte[rbx - 40], 2
        je objtool_LBB26_308
        mov r8, qword[rbx - 16]
        add r8, qword[rbx - 32]
        cmp r8, rsi
        ja objtool_LBB26_141
objtool_LBB26_308:
        cmp edi, 8
        jne objtool_LBB26_310
        xor edi, edi
        jmp objtool_LBB26_311
objtool_LBB26_310:
        mov rdi, qword[rbx - 24]
        add rdi, r14
objtool_LBB26_311:
        mov r8, qword[rbp - 88]
        mov qword[r8 + 8*rdx], rdi
        inc rdx
        add rbx, 64
        jmp objtool_LBB26_298
objtool_LBB26_312:
        mov edi, dword[shstrings]
        call strings
        test eax, eax
        je objtool_LBB26_141
        and dword[debug_used], 0
        mov eax, r15d
        mov qword[rbp - 168], rax
        dec rax
        mov qword[rbp - 104], rax
        xor eax, eax
        mov qword[rbp - 112], rax
        cmp dword[rbp - 48], 1
        mov eax, 0
        adc eax, 2
        mov dword[rbp - 152], eax
        push 1
        pop rax
        mov dword[rbp - 64], eax
objtool_LBB26_314:
        cmp dword[rbp - 64], r12d
        jae objtool_LBB26_459
        mov rdx, qword[sections]
        mov eax, dword[rbp - 64]
        mov rcx, rax
        mov qword[rbp - 72], rax
        shl rax, 6
        mov qword[rbp - 56], rax
        mov r13d, dword[rdx + rax]
        mov eax, dword[shstrings]
        mov rcx, rax
        shl rcx, 6
        mov qword[rbp - 48], rdx
        cmp qword[rdx + rcx + 32], r13
        jbe objtool_LBB26_141
        mov rcx, qword[rbp - 88]
        add r13, qword[rcx + 8*rax]
        mov rcx, qword[names]
        mov rdx, qword[rbp - 72]
        mov qword[rcx + 8*rdx], r13
        cmp word[hdr+16], 1
        mov ecx, dword[linked_image]
        je objtool_LBB26_319
        test byte[extract_symbol], 1
        jne objtool_LBB26_319
        test ecx, ecx
        je objtool_LBB26_439
objtool_LBB26_319:
        test ecx, ecx
        je objtool_LBB26_348
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rcx, qword[rcx + rdx + 8]
        test cl, 2
        jne objtool_LBB26_323
        mov rax, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov eax, dword[rax + rdx + 4]
        test cl, 64
        jne objtool_LBB26_346
        cmp eax, 17
        jne objtool_LBB26_348
        jmp objtool_LBB26_141
objtool_LBB26_323:
        cmp eax, dword[rbp - 64]
        je objtool_LBB26_141
        mov eax, ecx
        and eax, 2560
        jne objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov edi, dword[rax + rdx + 40]
        mov eax, dword[rax + rdx + 4]
        cmp eax, 8
        je objtool_LBB26_328
        mov rdx, qword[rbp - 48]
        mov rsi, qword[rbp - 56]
        cmp qword[rdx + rsi + 32], 0
        je objtool_LBB26_328
        movzx edx, word[hdr+52]
        mov rsi, qword[rbp - 48]
        mov r8, qword[rbp - 56]
        cmp qword[rsi + r8 + 24], rdx
        jb objtool_LBB26_141
objtool_LBB26_328:
        test rdi, rdi
        je objtool_LBB26_330
        mov rdx, rdi
        shl rdx, 6
        mov rsi, qword[rbp - 48]
        test byte[rsi + rdx + 8], 2
        je objtool_LBB26_141
objtool_LBB26_330:
        test cl, 64
        je objtool_LBB26_332
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        cmp dword[rcx + rdx + 44], r12d
        jae objtool_LBB26_141
objtool_LBB26_332:
        lea ecx, [rax - 14]
        cmp ecx, 3
        jb objtool_LBB26_416
        lea ecx, [rax - 7]
        cmp ecx, 2
        jb objtool_LBB26_438
        lea ecx, [rax - 1879048189]
        cmp ecx, 2
        jb objtool_LBB26_418
        cmp eax, 1
        je objtool_LBB26_438
        cmp eax, 3
        je objtool_LBB26_438
        cmp eax, 4
        je objtool_LBB26_419
        cmp eax, 5
        je objtool_LBB26_345
        cmp eax, 6
        je objtool_LBB26_428
        cmp eax, 9
        je objtool_LBB26_419
        cmp eax, 11
        je objtool_LBB26_431
        cmp eax, 19
        je objtool_LBB26_436
        cmp eax, 1879048182
        je objtool_LBB26_345
        cmp eax, 1879048191
        jne objtool_LBB26_141
objtool_LBB26_345:
        shl rdi, 6
        mov rax, qword[rbp - 48]
        cmp dword[rax + rdi + 4], 11
        je objtool_LBB26_438
        jmp objtool_LBB26_141
objtool_LBB26_346:
        cmp eax, 4
        je objtool_LBB26_348
        cmp eax, 9
        jne objtool_LBB26_141
objtool_LBB26_348:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        add rax, rcx
        add rax, 32
        mov qword[rbp - 128], rax
        mov rbx, qword[rax]
        test rbx, rbx
        je objtool_LBB26_350
        mov rdi, r13
        lea rsi, [objtool_L_str_273]
        call starts
        mov rcx, qword[prior_size]
        mov rdx, qword[rbp - 72]
        lea r15, [rcx + 8*rdx]
        mov qword[r15], rbx
        mov cl, 1
        mov dword[rbp - 120], ecx
        test eax, eax
        jne objtool_LBB26_354
        jmp objtool_LBB26_351
objtool_LBB26_350:
        mov rax, qword[prior_size]
        mov rcx, qword[rbp - 72]
        lea r15, [rax + 8*rcx]
        and qword[r15], 0
objtool_LBB26_351:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        test byte[rax + rcx + 9], 8
        je objtool_LBB26_388
        mov rdi, r13
        lea rsi, [objtool_L_str_274]
        call starts
        test eax, eax
        je objtool_LBB26_388
        mov dword[rbp - 120], 0
objtool_LBB26_354:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 4], 1
        jne objtool_LBB26_458
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 8]
        test al, 2
        jne objtool_LBB26_458
        mov ecx, dword[elf32]
        test ecx, ecx
        push 24
        pop r14
        push 12
        pop rdx
        cmovne r14d, edx
        cmp byte[rbp - 120], 0
        cmovne r14d, edx
        lea edx, [r14 + 6]
        mov rsi, qword[rbp - 128]
        cmp qword[rsi], rdx
        jb objtool_LBB26_458
        mov rdx, qword[rbp - 88]
        mov rsi, qword[rbp - 72]
        mov rbx, qword[rdx + 8*rsi]
        cmp byte[rbp - 120], 0
        je objtool_LBB26_363
        bt eax, 11
        jb objtool_LBB26_458
        cmp dword[rbx], 1112099930
        jne objtool_LBB26_458
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 48]
        mov qword[rbp - 96], rax
        xor eax, eax
        xor r12d, r12d
objtool_LBB26_361:
        cmp rax, 8
        je objtool_LBB26_367
        shl r12, 8
        movzx ecx, byte[rbx + rax + 4]
        or r12, rcx
        inc rax
        jmp objtool_LBB26_361
objtool_LBB26_363:
        mov eax, dword[debug_mode]
        test eax, eax
        je objtool_LBB26_365
        cmp dword[rbx], 1
        jne objtool_LBB26_458
objtool_LBB26_365:
        mov r12d, dword[rbx + 4]
        test ecx, ecx
        je objtool_LBB26_368
        mov ecx, dword[rbx + 8]
        jmp objtool_LBB26_370
objtool_LBB26_367:
        mov eax, dword[debug_mode]
        jmp objtool_LBB26_373
objtool_LBB26_368:
        test r12, r12
        jne objtool_LBB26_458
        mov r12, qword[rbx + 8]
        mov rcx, qword[rbx + 16]
objtool_LBB26_370:
        mov qword[rbp - 96], rcx
        cmp qword[rbp - 96], 0
        je objtool_LBB26_372
        mov rdx, qword[rbp - 96]
        lea rcx, [rdx - 1]
        test rdx, rcx
        je objtool_LBB26_373
        jmp objtool_LBB26_458
objtool_LBB26_372:
        xor ecx, ecx
        mov qword[rbp - 96], rcx
objtool_LBB26_373:
        mov qword[r15], r12
        test eax, eax
        je objtool_LBB26_388
        mov r15, qword[debug_space]
        test r15, r15
        jne objtool_LBB26_377
        mov edi, 67108864
        call workspace
        mov qword[debug_space], rax
        test rax, rax
        je objtool_LBB26_458
        mov r15, rax
        mov eax, dword[debug_used]
        mov qword[rbp - 112], rax
objtool_LBB26_377:
        mov eax, 67108864
        sub eax, dword[rbp - 112]
        cmp r12, rax
        ja objtool_LBB26_458
        mov eax, r14d
        add rax, rbx
        mov qword[zlib_pos], rax
        mov rax, qword[rbp - 128]
        add rbx, qword[rax]
        mov qword[zlib_end], rbx
        call inflate_start
        test eax, eax
        jne objtool_LBB26_458
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        lea rbx, [rax + rcx]
        add rbx, 8
        mov eax, dword[rbp - 112]
        add r15, rax
        xor r14d, r14d
objtool_LBB26_380:
        call inflate_next
        cmp r12, r14
        je objtool_LBB26_383
        test eax, eax
        js objtool_LBB26_458
        mov byte[r15 + r14], al
        inc r14
        jmp objtool_LBB26_380
objtool_LBB26_383:
        cmp eax, -2
        jne objtool_LBB26_458
        mov rax, qword[zlib_pos]
        cmp rax, qword[zlib_end]
        jne objtool_LBB26_458
        mov rax, qword[payload]
        mov qword[rbp - 88], rax
        mov rcx, qword[rbp - 72]
        mov qword[rax + 8*rcx], r15
        mov eax, dword[debug_used]
        add eax, r12d
        mov qword[rbp - 112], rax
        mov dword[debug_used], eax
        mov rax, qword[rbp - 128]
        mov qword[rax], r12
        and byte[rbx + 1], -9
        mov rax, qword[rbp - 96]
        mov qword[rbx + 40], rax
        cmp byte[rbp - 120], 0
        je objtool_LBB26_388
        mov rdi, r13
        call length
        mov r15d, eax
        mov eax, 67108864
        sub eax, dword[rbp - 112]
        cmp r15d, eax
        ja objtool_LBB26_458
        mov rax, qword[debug_space]
        mov r14, qword[rbp - 112]
        mov ecx, r14d
        lea rbx, [rax + rcx]
        lea rdi, [rax + rcx]
        inc rdi
        mov byte[rdi - 1], 46
        add r13, 2
        lea edx, [r15 - 1]
        mov rsi, r13
        call memcpy
        mov rax, qword[names]
        mov rcx, qword[rbp - 72]
        mov qword[rax + 8*rcx], rbx
        add r15d, r14d
        mov dword[debug_used], r15d
        mov qword[rbp - 112], r15
objtool_LBB26_388:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov esi, dword[rax + rcx + 4]
        cmp esi, 18
        jne objtool_LBB26_395
        cmp dword[shndx], 0
        jne objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp qword[rax + rcx + 8], 0
        jne objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 44], 0
        jne objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp qword[rax + rcx + 56], 4
        jne objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        test byte[rax + rcx + 24], 3
        jne objtool_LBB26_141
        mov eax, dword[rbp - 64]
        mov dword[shndx], eax
        jmp objtool_LBB26_439
objtool_LBB26_395:
        cmp esi, 2
        je objtool_LBB26_397
        cmp dword[output_format], 1
        je objtool_LBB26_439
objtool_LBB26_397:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rbx, qword[rax + rcx + 8]
        test bl, 16
        je objtool_LBB26_400
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rax + rcx + 56]
        test rcx, rcx
        je objtool_LBB26_141
        mov rax, qword[prior_size]
        mov rdx, qword[rbp - 72]
        mov rax, qword[rax + 8*rdx]
        xor edx, edx
        div rcx
        test rdx, rdx
        jne objtool_LBB26_141
objtool_LBB26_400:
        cmp esi, 2
        jne objtool_LBB26_410
        cmp dword[symtab], 0
        jne objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov r15d, dword[rax + rcx + 40]
        mov edi, r15d
        call strings
        test eax, eax
        je objtool_LBB26_141
        mov rax, qword[rbp - 128]
        mov rax, qword[rax]
        test rax, rax
        je objtool_LBB26_141
        mov rcx, qword[rbp - 136]
        mov rdx, qword[rbp - 48]
        mov rsi, qword[rbp - 56]
        cmp qword[rdx + rsi + 56], rcx
        jne objtool_LBB26_141
        xor edx, edx
        div qword[rbp - 136]
        test rdx, rdx
        jne objtool_LBB26_141
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rcx + rdx + 44]
        cmp rax, rcx
        jb objtool_LBB26_141
        cmp rax, 2796202
        ja objtool_LBB26_141
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rcx + rdx + 24]
        and ecx, dword[rbp - 80]
        jne objtool_LBB26_141
        mov ecx, dword[rbp - 64]
        mov dword[symtab], ecx
        mov dword[symcount], eax
        mov dword[strtab], r15d
        jmp objtool_LBB26_439
objtool_LBB26_410:
        cmp esi, 17
        ja objtool_LBB26_448
        mov eax, 131466
        bt eax, esi
        jb objtool_LBB26_439
        mov eax, 114688
        bt eax, esi
        jae objtool_LBB26_440
        mov rax, qword[rbp - 104]
        mov rcx, qword[rbp - 128]
        test qword[rcx], rax
        jne objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 56]
        test rax, rax
        je objtool_LBB26_439
        cmp rax, qword[rbp - 168]
        je objtool_LBB26_439
        jmp objtool_LBB26_141
objtool_LBB26_416:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        test byte[rax + rcx + 32], 3
        jne objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        test qword[rax + rcx + 56], -5
        je objtool_LBB26_438
        jmp objtool_LBB26_141
objtool_LBB26_418:
        shl rdi, 6
        mov rax, qword[rbp - 48]
        cmp dword[rax + rdi + 4], 3
        je objtool_LBB26_438
        jmp objtool_LBB26_141
objtool_LBB26_419:
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rcx + rdx + 44]
        cmp ecx, r12d
        jae objtool_LBB26_141
        test rcx, rcx
        je objtool_LBB26_422
        shl rcx, 6
        mov rdx, qword[rbp - 48]
        test byte[rdx + rcx + 8], 2
        je objtool_LBB26_141
objtool_LBB26_422:
        shl rdi, 6
        mov rcx, qword[rbp - 48]
        cmp dword[rcx + rdi + 4], 11
        jne objtool_LBB26_141
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rsi, qword[rcx + rdx + 56]
        xor ecx, ecx
        cmp eax, 9
        setne cl
        lea rax, [4*rcx + 8]
        cmp rsi, rax
        jne objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rax + rcx + 32]
        mov rax, rcx
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB26_141
        mov rax, qword[rbp - 48]
        add rax, rdi
        add rax, 32
        xor edx, edx
objtool_LBB26_426:
        mov edx, edx
        cmp rdx, rcx
        jae objtool_LBB26_438
        mov rdi, qword[rbp - 88]
        mov r8, qword[rbp - 72]
        mov rdi, qword[rdi + 8*r8]
        mov edi, dword[rdi + rdx + 4]
        shr edi, 8
        mov r8, qword[rax]
        shr r8, 4
        add rdx, rsi
        cmp r8, rdi
        ja objtool_LBB26_426
        jmp objtool_LBB26_141
objtool_LBB26_428:
        call strings
        test eax, eax
        je objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp qword[rax + rcx + 56], 8
        jne objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        test byte[rax + rcx + 32], 7
        je objtool_LBB26_438
        jmp objtool_LBB26_141
objtool_LBB26_431:
        call strings
        test eax, eax
        je objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp qword[rax + rcx + 56], 16
        jne objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 32]
        test rax, rax
        je objtool_LBB26_141
        mov ecx, eax
        and ecx, 15
        jne objtool_LBB26_141
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rcx + rdx + 44]
        shr rax, 4
        cmp rax, rcx
        jae objtool_LBB26_438
        jmp objtool_LBB26_141
objtool_LBB26_436:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp qword[rax + rcx + 56], 4
        jne objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        test byte[rax + rcx + 32], 3
        jne objtool_LBB26_141
objtool_LBB26_438:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 32]
        mov rcx, qword[prior_size]
        mov rdx, qword[rbp - 72]
        mov qword[rcx + 8*rdx], rax
objtool_LBB26_439:
        inc dword[rbp - 64]
        mov r12d, dword[sec_count]
        jmp objtool_LBB26_314
objtool_LBB26_440:
        mov eax, 528
        bt eax, esi
        jae objtool_LBB26_448
        xor eax, eax
        cmp esi, 9
        setne al
        or eax, 2
        mov ecx, dword[rbp - 152]
        shl eax, cl
        cmp esi, 9
        jne objtool_LBB26_443
        cmp dword[elf32], 0
        je objtool_LBB26_141
objtool_LBB26_443:
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rcx + rdx + 44]
        test ecx, ecx
        je objtool_LBB26_141
        cmp ecx, dword[sec_count]
        jae objtool_LBB26_141
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rcx, qword[rcx + rdx + 56]
        mov eax, eax
        cmp rcx, rax
        jne objtool_LBB26_141
        mov rax, qword[rbp - 128]
        mov rax, qword[rax]
        xor edx, edx
        div rcx
        test rdx, rdx
        jne objtool_LBB26_141
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        test dword[rcx + rdx + 24], eax
        je objtool_LBB26_439
        jmp objtool_LBB26_141
objtool_LBB26_448:
        cmp esi, 1879002115
        je objtool_LBB26_455
        cmp esi, 1879048193
        jne objtool_LBB26_141
        cmp dword[elf32], 0
        jne objtool_LBB26_141
        mov rax, qword[names]
        mov rcx, qword[rbp - 72]
        mov rdi, qword[rax + 8*rcx]
        lea rsi, [objtool_L_str_271]
        call ends
        test eax, eax
        je objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 40], 0
        jne objtool_LBB26_141
        test bl, 5
        jne objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 44], 0
        je objtool_LBB26_439
        jmp objtool_LBB26_141
objtool_LBB26_455:
        mov rax, qword[names]
        mov rcx, qword[rbp - 72]
        mov rdi, qword[rax + 8*rcx]
        lea rsi, [objtool_L_str_272]
        call ends
        test eax, eax
        je objtool_LBB26_141
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 44], 0
        jne objtool_LBB26_141
        and ebx, 7
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        or rbx, qword[rax + rcx + 56]
        je objtool_LBB26_439
        jmp objtool_LBB26_141
objtool_LBB26_458:
        lea rax, [objtool_L_str_270]
        mov qword[transform_error], rax
        jmp objtool_LBB26_141
objtool_LBB26_459:
        movzx eax, word[hdr+16]
        mov ecx, dword[linked_image]
        cmp ax, 1
        je objtool_LBB26_1107
        test byte[extract_symbol], 1
        jne objtool_LBB26_1107
        test ecx, ecx
        jne objtool_LBB26_1107
objtool_LBB26_462:
        xor esi, esi
objtool_LBB26_463:
        mov dl, byte[elf_rules]
        cmp dl, 1
        jne objtool_LBB26_467
        mov eax, dword[output_format]
        cmp eax, 1
        sete cl
        or cl, sil
        lea rcx, [objtool_L_str_242]
        mov qword[rbp - 64], rcx
        jne objtool_LBB26_13
        cmp eax, 3
        je objtool_LBB26_13
        cmp eax, 8
        je objtool_LBB26_13
objtool_LBB26_467:
        mov eax, dword[dwo]
        mov dword[rbp - 48], eax
        test eax, eax
        je objtool_LBB26_472
        cmp dword[input_format], 1
        sete al
        or al, sil
        lea rax, [objtool_L_str_243]
        mov qword[rbp - 64], rax
        jne objtool_LBB26_13
        mov eax, dword[output_format]
        cmp eax, 1
        je objtool_LBB26_13
        cmp eax, 3
        je objtool_LBB26_13
        cmp eax, 8
        je objtool_LBB26_13
objtool_LBB26_472:
        mov al, byte[debug_only]
        mov byte[rbp - 88], al
        cmp al, 1
        jne objtool_LBB26_476
        mov eax, dword[output_format]
        cmp eax, 1
        sete cl
        or cl, sil
        lea rcx, [objtool_L_str_244]
        mov qword[rbp - 64], rcx
        jne objtool_LBB26_13
        cmp eax, 3
        je objtool_LBB26_13
        cmp eax, 8
        je objtool_LBB26_13
objtool_LBB26_476:
        mov ecx, dword[debug_mode]
        test ecx, ecx
        setne al
        test sil, al
        je objtool_LBB26_478
        lea rax, [objtool_L_str_245]
        jmp objtool_LBB26_12
objtool_LBB26_478:
        mov dword[rbp - 128], ecx
        mov byte[rbp - 120], dl
        mov dword[rbp - 80], esi
        test sil, sil
        jne objtool_LBB26_480
        mov eax, dword[sec_count]
        mov dword[original_count], eax
objtool_LBB26_480:
        mov al, byte[only]
        mov byte[rbp - 136], al
        cmp al, 1
        jne objtool_LBB26_486
        mov r12d, dword[original_count]
        mov r13, qword[names]
        push 1
        pop rbx
        push 1
        pop r14
        lea rax, [objtool_L_str_246]
        mov qword[rbp - 64], rax
objtool_LBB26_482:
        cmp rbx, r12
        jae objtool_LBB26_486
        mov r15, qword[r13 + 8*rbx]
        xor edi, edi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB26_485
        mov edi, r14d
        mov rsi, r15
        call find_rule
        test rax, rax
        jne objtool_LBB26_13
objtool_LBB26_485:
        inc rbx
        jmp objtool_LBB26_482
objtool_LBB26_486:
        mov al, byte[editing]
        test al, al
        mov ebx, dword[rbp - 80]
        jne objtool_LBB26_491
        cmp dword[dumps], 0
        jne objtool_LBB26_491
objtool_LBB26_488:
        call dump_only
        test eax, eax
        je objtool_LBB26_525
        cmp dword[input_format], 1
        je objtool_LBB26_525
        mov eax, dword[input_size]
        mov dword[used], eax
        jmp objtool_LBB26_532
objtool_LBB26_491:
        lea rcx, [objtool_L_str_247]
        mov qword[rbp - 64], rcx
        test bl, bl
        jne objtool_LBB26_13
        mov ecx, dword[output_format]
        cmp ecx, 1
        sete dl
        test al, dl
        jne objtool_LBB26_13
        cmp ecx, 3
        je objtool_LBB26_13
        cmp ecx, 8
        je objtool_LBB26_13
        mov ecx, dword[rule_count]
        mov r12d, dword[sec_count]
        mov eax, dword[original_count]
        mov qword[rbp - 72], rax
        mov rax, qword[names]
        mov qword[rbp - 56], rax
        mov r8, qword[sections]
        mov rax, qword[updated]
        mov qword[rbp - 168], rax
        mov rax, qword[prior_size]
        mov qword[rbp - 144], rax
        mov rax, qword[source_bytes]
        mov qword[rbp - 184], rax
        mov r9, qword[payload]
        xor r10d, r10d
        test ecx, ecx
        cmovle ecx, r10d
        mov qword[rbp - 112], rcx
        lea r11, [rules]
        mov r14, 4294967296
        lea rax, [objtool_L_str_279]
        mov qword[rbp - 64], rax
        mov qword[rbp - 96], r8
        mov qword[rbp - 160], r9
objtool_LBB26_496:
        cmp r10, qword[rbp - 112]
        je objtool_LBB26_488
        imul rax, r10, 48
        mov r15d, dword[rax + r11]
        cmp r15d, 12
        jl objtool_LBB26_522
        mov r13, rax
        jne objtool_LBB26_501
        cmp r12d, 1048576
        je objtool_LBB26_691
        mov r15d, r12d
        lea eax, [r12 + 1]
        mov dword[sec_count], eax
        mov rcx, qword[r13 + r11 + 8]
        mov rdx, qword[rbp - 56]
        mov qword[rdx + 8*r15], rcx
        mov rcx, r15
        shl rcx, 6
        xor edx, edx
        cmp byte[r13 + r11 + 46], 0
        setne dl
        lea rdx, [rdx + 2*rdx + 1]
        mov qword[r8 + rcx], r14
        pxor xmm0, xmm0
        movdqu dqword[r8 + rcx + 8], xmm0
        movdqu dqword[r8 + rcx + 24], xmm0
        and qword[r8 + rcx + 40], 0
        mov qword[r8 + rcx + 48], rdx
        and qword[r8 + rcx + 56], 0
        mov r12d, eax
        jmp objtool_LBB26_519
objtool_LBB26_501:
        mov qword[rbp - 152], r12
        mov qword[rbp - 104], r10
        lea r14, [r11 + r13]
        add r14, 8
        xor r12d, r12d
        push 1
        pop rbx
objtool_LBB26_502:
        cmp rbx, qword[rbp - 72]
        jae objtool_LBB26_507
        mov rax, qword[rbp - 56]
        mov rdi, qword[rax + 8*rbx]
        mov rsi, qword[r14]
        call same
        test eax, eax
        je objtool_LBB26_506
        test r12d, r12d
        jne objtool_LBB26_587
        mov r12d, ebx
objtool_LBB26_506:
        inc rbx
        jmp objtool_LBB26_502
objtool_LBB26_507:
        test r12d, r12d
        je objtool_LBB26_13
        mov eax, r12d
        mov qword[rbp - 192], rax
        mov rcx, rax
        shl rcx, 6
        mov rbx, qword[rbp - 96]
        mov eax, dword[rbx + rcx + 4]
        cmp eax, 1
        je objtool_LBB26_511
        cmp eax, 1879048193
        je objtool_LBB26_511
        cmp eax, 7
        jne objtool_LBB26_864
objtool_LBB26_511:
        cmp r15d, 14
        jne objtool_LBB26_515
        mov rdx, qword[rbp - 168]
        mov r12, qword[rbp - 192]
        cmp byte[rdx + r12], 0
        mov rax, qword[rbp - 144]
        lea rax, [rax + 8*r12]
        mov rsi, rcx
        lea rcx, [rbx + rcx + 32]
        cmovne rcx, rax
        mov eax, dword[rcx]
        lea rcx, [rules]
        mov dword[r13 + rcx + 40], eax
        test eax, eax
        je objtool_LBB26_863
        cmp byte[rdx + r12], 0
        je objtool_LBB26_523
        mov r8, qword[rbp - 96]
        mov rax, qword[r8 + rsi + 24]
        add rax, qword[rbp - 184]
        mov r9, qword[rbp - 160]
        jmp objtool_LBB26_524
objtool_LBB26_515:
        mov r12, rcx
        mov rdi, qword[r14]
        call selected
        test eax, eax
        je objtool_LBB26_862
        test byte[rbx + r12 + 9], 8
        jne objtool_LBB26_742
        mov rax, qword[rbp - 56]
        mov r15, qword[rbp - 192]
        mov rdi, qword[rax + 8*r15]
        lea rsi, [objtool_L_str_273]
        call starts
        test eax, eax
        jne objtool_LBB26_742
        mov rax, qword[rbp - 168]
        mov byte[rax + r15], 1
        mov r8, qword[rbp - 96]
        mov rax, qword[r8 + r12 + 32]
        mov rcx, qword[rbp - 144]
        mov qword[rcx + 8*r15], rax
        mov ebx, dword[rbp - 80]
        mov r9, qword[rbp - 160]
        mov r10, qword[rbp - 104]
        lea r11, [rules]
        mov r14, 4294967296
        mov r12, qword[rbp - 152]
objtool_LBB26_519:
        mov rsi, r15
        shl rsi, 6
        mov rdi, qword[r8 + rsi + 56]
        mov ecx, dword[r13 + r11 + 40]
        test rdi, rdi
        je objtool_LBB26_521
        mov rax, rcx
        xor edx, edx
        div rdi
        test rdx, rdx
        jne objtool_LBB26_718
objtool_LBB26_521:
        mov qword[r8 + rsi + 32], rcx
        mov rax, qword[r13 + r11 + 32]
        mov qword[r9 + 8*r15], rax
objtool_LBB26_522:
        inc r10
        jmp objtool_LBB26_496
objtool_LBB26_523:
        mov r9, qword[rbp - 160]
        mov rax, qword[r9 + 8*r12]
        mov r8, qword[rbp - 96]
objtool_LBB26_524:
        lea r11, [rules]
        mov qword[r13 + r11 + 32], rax
        mov ebx, dword[rbp - 80]
        mov r10, qword[rbp - 104]
        mov r14, 4294967296
        mov r12, qword[rbp - 152]
        jmp objtool_LBB26_522
objtool_LBB26_525:
        mov r15d, dword[linked_image]
        mov dl, byte[debug]
        mov cl, byte[locals]
        mov al, byte[temporary]
        mov esi, dword[rule_count]
        cmp dword[rbp - 48], 0
        jne objtool_LBB26_533
        test r15d, r15d
        je objtool_LBB26_533
        test dl, 1
        jne objtool_LBB26_533
        test cl, 1
        jne objtool_LBB26_533
        test al, 1
        jne objtool_LBB26_533
        test esi, esi
        jne objtool_LBB26_533
        mov rdi, qword[result_bytes]
        mov rsi, qword[source_bytes]
        mov ebx, dword[input_size]
        mov rdx, rbx
        call memcpy
        mov dword[used], ebx
objtool_LBB26_532:
        xor eax, eax
        jmp objtool_LBB26_12
objtool_LBB26_533:
        mov edi, dword[output_format]
        cmp edi, 1
        jne objtool_LBB26_538
        cmp dword[elf32], 0
        jne objtool_LBB26_567
        test byte[padding], 1
        jne objtool_LBB26_567
        cmp dword[address_count], 0
        sete al
        cmp byte[section_adjust+8], 0
        sete cl
        and cl, al
        mov eax, dword[hex_output]
        test eax, eax
        sete dl
        and dl, cl
        or bl, dl
        jne objtool_LBB26_570
        cmp word[hdr+16], 1
        jne objtool_LBB26_568
        jmp objtool_LBB26_569
objtool_LBB26_538:
        test bl, bl
        je objtool_LBB26_583
        cmp dword[address_count], 0
        lea r8, [objtool_L_str_251]
        mov qword[rbp - 64], r8
        jne objtool_LBB26_13
        cmp byte[section_adjust+8], 0
        jne objtool_LBB26_13
        cmp byte[start_set], 0
        jne objtool_LBB26_13
        cmp byte[start_adjust+8], 0
        jne objtool_LBB26_13
        lea r8, [objtool_L_str_252]
        mov qword[rbp - 64], r8
        cmp edi, 2
        je objtool_LBB26_13
        cmp edi, 7
        je objtool_LBB26_13
        movzx edi, word[hdr+16]
        cmp di, 2
        jne objtool_LBB26_719
        test esi, esi
        setne dil
        cmp dword[rbp - 48], 0
        setne sil
        cmp qword[symbol_prefix], 0
        setne r8b
        cmp qword[section_prefix], 0
        setne r9b
        cmp qword[alloc_prefix], 0
        setne r10b
        lea r11, [objtool_L_str_292]
        mov qword[rbp - 64], r11
        cmp dword[rbp - 128], 0
        jne objtool_LBB26_13
        or dil, byte[extract_symbol]
        mov r11b, byte[rbp - 120]
        or r11b, r8b
        or r11b, r9b
        or r11b, r10b
        or r11b, dl
        or r11b, dil
        or r11b, byte[all]
        or r11b, byte[unused]
        or al, cl
        or al, r11b
        or al, byte[keep]
        mov cl, byte[rbp - 88]
        or cl, sil
        or cl, al
        test cl, 1
        jne objtool_LBB26_13
        cmp dword[reverse_group], 0
        jne objtool_LBB26_13
        cmp dword[stride], 0
        jne objtool_LBB26_13
        test byte[padding], 1
        jne objtool_LBB26_13
        test byte[coff_names_set], 1
        jne objtool_LBB26_13
        mov r12, qword[source_bytes]
        mov edx, dword[r12 + 60]
        movzx r13d, word[hdr+18]
        xor eax, eax
        cmp r13w, -31132
        sete cl
        lea rsi, [objtool_L_str_293]
        mov qword[rbp - 64], rsi
        cmp edx, 64
        jb objtool_LBB26_13
        mov esi, edx
        and esi, 3
        jne objtool_LBB26_13
        lea ebx, [rdx + 24]
        movzx r8d, word[r12 + rbx - 4]
        mov al, cl
        shl eax, 4
        or eax, 96
        mov edi, r8d
        sub edi, eax
        jb objtool_LBB26_13
        lea rsi, [r12 + rbx]
        test byte[rsi - 2], 2
        je objtool_LBB26_13
        mov ecx, dword[rsi + 60]
        mov r14d, dword[input_size]
        cmp ecx, r14d
        ja objtool_LBB26_13
        imul r9d, dword[original_count], 40
        add edx, r8d
        add edx, r9d
        add edx, -16
        cmp ecx, edx
        jb objtool_LBB26_13
        mov edx, eax
        mov eax, dword[rsi + rdx - 4]
        shr edi, 3
        cmp eax, edi
        ja objtool_LBB26_13
        cmp eax, 5
        jb objtool_LBB26_982
        mov eax, dword[rsi + rdx + 32]
        mov edx, dword[rsi + rdx + 36]
        mov esi, edx
        or esi, eax
        je objtool_LBB26_982
        lea rsi, [objtool_L_str_294]
        mov qword[rbp - 64], rsi
        cmp eax, ecx
        jb objtool_LBB26_13
        test edx, edx
        je objtool_LBB26_13
        cmp r14d, eax
        jb objtool_LBB26_13
        mov rcx, r14
        sub rcx, rax
        cmp rcx, rdx
        jb objtool_LBB26_13
        call pe_edits
        test eax, eax
        je objtool_LBB26_982
        lea rax, [objtool_L_str_295]
        jmp objtool_LBB26_12
objtool_LBB26_567:
        cmp word[hdr+16], 1
        sete al
        or bl, al
        jne objtool_LBB26_569
objtool_LBB26_568:
        call load_addresses
        test eax, eax
        je objtool_LBB26_639
objtool_LBB26_569:
        mov eax, dword[hex_output]
objtool_LBB26_570:
        test eax, eax
        je objtool_LBB26_588
        push 64
        pop r15
        mov rax, qword[new_symbols]
        mov qword[rbp - 48], rax
        xor ebx, ebx
        push 1
        pop r14
        mov r13d, dword[original_count]
objtool_LBB26_572:
        mov eax, r13d
        cmp r14, rax
        jae objtool_LBB26_602
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB26_582
        mov r12, qword[sections]
        lea rsi, [r12 + r15]
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r14]
        call place_section
        test eax, eax
        je objtool_LBB26_645
        mov ecx, dword[stride]
        test rcx, rcx
        je objtool_LBB26_577
        mov rax, qword[r12 + r15 + 16]
        xor edx, edx
        div rcx
        mov qword[r12 + r15 + 16], rax
objtool_LBB26_577:
        mov edi, dword[r12 + r15 + 32]
        call byte_size
        mov rcx, qword[r12 + r15 + 16]
        mov rdx, rcx
        shr rdx, 32
        jne objtool_LBB26_645
        cmp eax, 33554432
        ja objtool_LBB26_645
        cmp ebx, 2097151
        ja objtool_LBB26_645
        mov r13d, dword[original_count]
        test eax, eax
        je objtool_LBB26_582
        mov eax, ebx
        inc ebx
        shl rax, 4
        mov edx, dword[r12 + r15 + 32]
        mov rsi, qword[payload]
        mov rsi, qword[rsi + 8*r14]
        mov rdi, qword[rbp - 48]
        mov dword[rdi + rax], ecx
        mov dword[rdi + rax + 4], edx
        mov qword[rdi + rax + 8], rsi
objtool_LBB26_582:
        inc r14
        add r15, 64
        jmp objtool_LBB26_572
objtool_LBB26_583:
        lea rax, [objtool_L_str_254]
        mov qword[rbp - 64], rax
        cmp edi, 3
        je objtool_LBB26_13
        cmp edi, 8
        je objtool_LBB26_13
        mov al, byte[extract_symbol]
        mov byte[rbp - 128], al
        cmp al, 1
        jne objtool_LBB26_646
        and qword[hdr+24], 0
        jmp objtool_LBB26_647
objtool_LBB26_587:
        lea rax, [objtool_L_str_278]
        jmp objtool_LBB26_12
objtool_LBB26_588:
        mov eax, dword[stride]
        cmp eax, 1
        adc eax, 0
        xor r13d, r13d
        cmp word[hdr+16], 1
        setne cl
        mov byte[rbp - 48], 1
        cmp byte[padding], 0
        jne objtool_LBB26_590
        cmp dword[address_count], 0
        setne dl
        cmp byte[section_adjust+8], 0
        setne sil
        or sil, dl
        mov byte[rbp - 48], sil
objtool_LBB26_590:
        mov rdx, qword[new_symbols]
        mov qword[rbp - 56], rdx
        mov r13b, cl
        mov eax, eax
        mov qword[rbp - 88], rax
        xor eax, eax
        mov qword[rbp - 80], rax
        push 1
        pop r15
        push 64
        pop rbx
        mov r14d, dword[original_count]
        lea rax, [objtool_L_str_250]
        mov qword[rbp - 64], rax
        push -1
        pop r12
objtool_LBB26_591:
        mov eax, r14d
        cmp r15, rax
        jae objtool_LBB26_605
        mov edi, r15d
        call raw_part
        test eax, eax
        je objtool_LBB26_601
        cmp dword[address_count], 0
        mov r14, qword[sections]
        jne objtool_LBB26_595
        cmp byte[section_adjust+8], 0
        je objtool_LBB26_596
objtool_LBB26_595:
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r15]
        lea rsi, [r14 + rbx]
        call place_section
        test eax, eax
        je objtool_LBB26_13
objtool_LBB26_596:
        cmp byte[rbp - 48], 0
        je objtool_LBB26_598
        mov rax, qword[r14 + rbx + 16]
        mov rdi, qword[r14 + rbx + 32]
        test rax, rax
        push 1
        pop rcx
        cmovne r13d, ecx
        add rax, rdi
        jae objtool_LBB26_599
        jmp objtool_LBB26_13
objtool_LBB26_598:
        mov rdi, qword[r14 + rbx + 32]
objtool_LBB26_599:
        call byte_size
        cmp eax, 67108864
        ja objtool_LBB26_13
        mov ecx, eax
        mov r14d, dword[original_count]
        mov rax, qword[sections]
        mov rax, qword[rax + rbx + 16]
        xor edx, edx
        div qword[rbp - 88]
        cmp rax, r12
        cmovae rax, r12
        test ecx, ecx
        cmovne r12, rax
        push 1
        pop rax
        mov qword[rbp - 80], rax
objtool_LBB26_601:
        inc r15
        add rbx, 64
        jmp objtool_LBB26_591
objtool_LBB26_602:
        test ebx, ebx
        je objtool_LBB26_640
        mov rsi, qword[hdr+24]
        mov edi, ebx
        xor edx, edx
objtool_LBB26_604:
        call firmware_write
        test eax, eax
        jne objtool_LBB26_532
        jmp objtool_LBB26_645
objtool_LBB26_605:
        mov ecx, dword[address_count]
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        imul rcx, rcx, 24
        lea rdx, [addresses]
        push 1
        pop rsi
objtool_LBB26_606:
        cmp rcx, rax
        je objtool_LBB26_608
        cmp byte[rax + rdx + 18], 0
        cmovne r13d, esi
        add rax, 24
        jmp objtool_LBB26_606
objtool_LBB26_608:
        cmp dword[rbp - 80], 0
        je objtool_LBB26_658
objtool_LBB26_609:
        xor eax, eax
        test r13d, r13d
        cmove r12, rax
        push 1
        pop r15
objtool_LBB26_610:
        mov eax, r14d
        cmp r15, rax
        jae objtool_LBB26_736
        mov rbx, qword[sections]
        mov edi, r15d
        call raw_part
        test eax, eax
        je objtool_LBB26_638
        mov r14, r15
        shl r14, 6
        mov edi, dword[rbx + r14 + 32]
        call byte_size
        test eax, eax
        je objtool_LBB26_638
        mov ecx, eax
        mov r11, rbx
        mov rax, qword[rbx + r14 + 16]
        xor edx, edx
        div qword[rbp - 88]
        test r13d, r13d
        je objtool_LBB26_615
        mov rbx, rax
        sub rbx, r12
        jmp objtool_LBB26_617
objtool_LBB26_615:
        mov rbx, qword[r11 + r14 + 48]
        cmp rbx, 67108864
        ja objtool_LBB26_13
        cmp rbx, 1
        adc rbx, 0
        mov eax, dword[used]
        add rax, rbx
        dec rax
        neg rbx
        and rbx, rax
objtool_LBB26_617:
        cmp rbx, 67108864
        ja objtool_LBB26_13
        mov edx, ecx
        mov eax, 67108864
        sub rax, rbx
        mov rcx, rdx
        mov qword[rbp - 80], rdx
        cmp rax, rdx
        jb objtool_LBB26_13
        cmp dword[stride], 0
        setne al
        or al, byte[rbp - 48]
        je objtool_LBB26_621
        test r13d, r13d
        jne objtool_LBB26_624
        jmp objtool_LBB26_632
objtool_LBB26_621:
        test r13d, r13d
        je objtool_LBB26_632
        cmp dword[elf32], 0
        je objtool_LBB26_632
        cmp word[hdr+16], 1
        je objtool_LBB26_632
objtool_LBB26_624:
        mov eax, dword[used]
        add eax, 7
        shr eax, 3
        mov rcx, qword[rbp - 80]
        add rcx, rbx
        add rcx, 7
        shr rcx, 3
        sub ecx, eax
        jbe objtool_LBB26_628
        add rax, qword[rbp - 56]
        xor edx, edx
objtool_LBB26_626:
        cmp rcx, rdx
        je objtool_LBB26_628
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB26_626
objtool_LBB26_628:
        mov rax, qword[rbp - 80]
        add rax, rbx
        mov edx, ebx
        mov r9, qword[rbp - 56]
        push 1
        pop r10
objtool_LBB26_629:
        mov ecx, edx
        cmp rax, rcx
        jbe objtool_LBB26_632
        mov ecx, edx
        and cl, 7
        mov esi, r10d
        shl esi, cl
        mov ecx, edx
        shr ecx, 3
        movzx edi, byte[r9 + rcx]
        mov r8d, edx
        and r8d, 7
        bt edi, r8d
        jb objtool_LBB26_656
        or sil, dil
        mov byte[r9 + rcx], sil
        inc edx
        jmp objtool_LBB26_629
objtool_LBB26_632:
        mov eax, dword[used]
        mov rdi, qword[result_bytes]
        cmp rbx, rax
        jbe objtool_LBB26_636
        mov cl, byte[gap_byte]
objtool_LBB26_634:
        cmp rbx, rax
        je objtool_LBB26_636
        mov byte[rdi + rax], cl
        inc rax
        jmp objtool_LBB26_634
objtool_LBB26_636:
        lea rax, [r11 + r14]
        add rax, 32
        add rdi, rbx
        mov rcx, qword[payload]
        mov rsi, qword[rcx + 8*r15]
        mov edx, dword[rax]
        call copy_bytes
        mov rdx, qword[rbp - 80]
        add rdx, rbx
        mov eax, dword[used]
        cmp rdx, rax
        jbe objtool_LBB26_638
        mov rcx, rdx
        mov dword[used], ecx
objtool_LBB26_638:
        inc r15
        mov r14d, dword[original_count]
        jmp objtool_LBB26_610
objtool_LBB26_639:
        lea rax, [objtool_L_str_248]
        jmp objtool_LBB26_12
objtool_LBB26_640:
        cmp dword[input_format], 1
        jne objtool_LBB26_645
        cmp dword[input_size], 0
        jne objtool_LBB26_645
        lea rdi, [objtool_L_str_260]
        call selected
        test eax, eax
        je objtool_LBB26_645
        mov rax, qword[names]
        mov rdi, qword[rax + 8]
        mov rbx, qword[sections]
        lea rsi, [rbx + 64]
        call place_section
        test eax, eax
        je objtool_LBB26_645
        mov rsi, qword[hdr+24]
        mov rdx, qword[rbx + 80]
        xor edi, edi
        jmp objtool_LBB26_604
objtool_LBB26_645:
        lea rax, [objtool_L_str_249]
        jmp objtool_LBB26_12
objtool_LBB26_646:
        lea rdi, [hdr+24]
        call place_entry
        test eax, eax
        je objtool_LBB26_717
objtool_LBB26_647:
        mov r13d, dword[add_count]
        test r13d, r13d
        je objtool_LBB26_664
        lea rax, [objtool_L_str_256]
        mov qword[rbp - 64], rax
        cmp dword[rbp - 48], 2
        je objtool_LBB26_13
        mov ecx, dword[symtab]
        test ecx, ecx
        je objtool_LBB26_743
        mov edx, dword[sec_count]
objtool_LBB26_651:
        cmp dword[shndx], 0
        jne objtool_LBB26_655
        cmp edx, 65281
        jb objtool_LBB26_655
        cmp edx, 1048576
        je objtool_LBB26_13
        lea eax, [rdx + 1]
        mov dword[sec_count], eax
        mov dword[shndx], edx
        mov rax, qword[names]
        mov edx, edx
        lea rsi, [objtool_L_str_303]
        mov qword[rax + 8*rdx], rsi
        mov rax, qword[sections]
        mov rsi, rdx
        shl rsi, 6
        mov rdi, 77309411328
        mov qword[rax + rsi], rdi
        pxor xmm0, xmm0
        movdqu dqword[rax + rsi + 8], xmm0
        movdqu dqword[rax + rsi + 24], xmm0
        mov dword[rax + rsi + 40], ecx
        and dword[rax + rsi + 44], 0
        push 4
        pop rcx
        mov qword[rax + rsi + 48], rcx
        mov qword[rax + rsi + 56], rcx
        mov rax, qword[payload]
        and qword[rax + 8*rdx], 0
objtool_LBB26_655:
        mov ecx, dword[symcount]
        lea eax, [rcx + r13]
        cmp eax, 2796202
        ja objtool_LBB26_13
        jmp objtool_LBB26_665
objtool_LBB26_656:
        lea rax, [objtool_L_str_290]
objtool_LBB26_657:
        mov qword[transform_error], rax
        jmp objtool_LBB26_13
objtool_LBB26_658:
        cmp byte[padding], 1
        jne objtool_LBB26_13
        cmp dword[input_format], 1
        jne objtool_LBB26_13
        cmp dword[input_size], 0
        jne objtool_LBB26_13
        lea rdi, [objtool_L_str_260]
        call selected
        test eax, eax
        je objtool_LBB26_13
        mov rax, qword[names]
        mov rdi, qword[rax + 8]
        mov rbx, qword[sections]
        lea rsi, [rbx + 64]
        call place_section
        test eax, eax
        je objtool_LBB26_13
        mov rax, qword[rbx + 80]
        xor edx, edx
        div qword[rbp - 88]
        mov r12, rax
        push 1
        pop r13
        jmp objtool_LBB26_609
objtool_LBB26_664:
        mov ecx, dword[symcount]
objtool_LBB26_665:
        mov rax, qword[required]
        mov ecx, ecx
        xor edx, edx
objtool_LBB26_666:
        cmp rcx, rdx
        je objtool_LBB26_668
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB26_666
objtool_LBB26_668:
        mov r12d, dword[sec_count]
        mov rbx, qword[sections]
        mov rsi, qword[new_index]
        mov edi, dword[shndx]
        mov cl, byte[all]
        mov eax, dword[shstrings]
        mov qword[rbp - 120], rax
        mov eax, dword[symtab]
        mov qword[rbp - 96], rax
        mov eax, dword[strtab]
        mov qword[rbp - 152], rax
        mov eax, dword[original_count]
        mov qword[rbp - 104], rax
        mov rax, qword[names]
        mov qword[rbp - 64], rax
        cmp dword[rbp - 48], 2
        setne al
        mov byte[rbp - 80], cl
        xor cl, 1
        or cl, byte[keep]
        test r13d, r13d
        setne dl
        or dl, cl
        and dl, al
        movzx eax, dl
        mov dword[rbp - 168], eax
        lea r13, [rbx + 72]
        mov dword[rbp - 112], 0
        push 1
        pop r14
        mov ecx, 131600
        mov qword[rbp - 56], r12
        mov qword[rbp - 88], rsi
        mov qword[rbp - 72], rdi
objtool_LBB26_669:
        cmp r14, r12
        jae objtool_LBB26_689
        test r15d, r15d
        je objtool_LBB26_672
        test byte[r13], 2
        jne objtool_LBB26_677
objtool_LBB26_672:
        cmp rdi, r14
        je objtool_LBB26_678
        mov eax, dword[r13 - 4]
        cmp eax, 17
        ja objtool_LBB26_675
        bt ecx, eax
        jb objtool_LBB26_678
objtool_LBB26_675:
        cmp eax, 1879002115
        sete al
        test byte[rbp - 80], al
        je objtool_LBB26_679
        mov r12, qword[rbp - 56]
        mov rsi, qword[rbp - 88]
        jmp objtool_LBB26_688
objtool_LBB26_677:
        mov dword[rsi + 4*r14], 1
objtool_LBB26_678:
        inc r14
        add r13, 64
        jmp objtool_LBB26_669
objtool_LBB26_679:
        cmp qword[rbp - 120], r14
        jne objtool_LBB26_681
        mov rsi, qword[rbp - 88]
        mov rax, qword[rbp - 120]
        mov dword[rsi + 4*rax], 1
        jmp objtool_LBB26_687
objtool_LBB26_681:
        cmp qword[rbp - 96], r14
        je objtool_LBB26_686
        cmp qword[rbp - 152], r14
        je objtool_LBB26_686
        cmp r14, qword[rbp - 104]
        mov r12, qword[rbp - 56]
        mov rsi, qword[rbp - 88]
        mov rdi, qword[rbp - 72]
        mov ecx, 131600
        jae objtool_LBB26_685
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax + 8*r14]
        call selected
        mov ecx, 131600
        mov rdi, qword[rbp - 72]
        mov rsi, qword[rbp - 88]
        test eax, eax
        je objtool_LBB26_678
objtool_LBB26_685:
        mov dword[rsi + 4*r14], 1
        push 1
        pop rax
        mov dword[rbp - 112], eax
        jmp objtool_LBB26_678
objtool_LBB26_686:
        mov rsi, qword[rbp - 88]
        mov eax, dword[rbp - 168]
        mov dword[rsi + 4*r14], eax
objtool_LBB26_687:
        mov r12, qword[rbp - 56]
objtool_LBB26_688:
        mov rdi, qword[rbp - 72]
        mov ecx, 131600
        jmp objtool_LBB26_678
objtool_LBB26_689:
        cmp dword[rbp - 112], 0
        sete al
        test byte[rbp - 136], al
        je objtool_LBB26_692
objtool_LBB26_690:
        mov rax, qword[add_error]
        test rax, rax
        lea rcx, [objtool_L_str_257]
        cmovne rcx, rax
        jmp objtool_LBB26_142
objtool_LBB26_691:
        lea rax, [objtool_L_str_284]
        jmp objtool_LBB26_12
objtool_LBB26_692:
        add rbx, 68
        push 1
        pop r14
        push 1
        pop r15
        mov r12, qword[rbp - 56]
        mov r13b, byte[rbp - 128]
        mov rsi, qword[rbp - 88]
        mov dil, byte[rbp - 80]
objtool_LBB26_693:
        cmp r14, r12
        jae objtool_LBB26_699
        cmp dword[rbp - 48], 2
        sete al
        mov ecx, dword[rbx]
        cmp ecx, 4
        setne dl
        cmp ecx, 9
        setne cl
        and cl, dl
        or al, r13b
        or al, dil
        or al, cl
        test al, 1
        jne objtool_LBB26_698
        mov eax, dword[rbx + 40]
        cmp dword[rsi + 4*rax], 0
        je objtool_LBB26_698
        mov rax, qword[rbp - 64]
        mov rsi, qword[rax + 8*r14]
        mov edi, r15d
        call find_rule
        mov dil, byte[rbp - 80]
        mov rsi, qword[rbp - 88]
        test rax, rax
        jne objtool_LBB26_698
        mov dword[rsi + 4*r14], 1
objtool_LBB26_698:
        inc r14
        add rbx, 64
        jmp objtool_LBB26_693
objtool_LBB26_699:
        cmp dword[rbp - 48], 2
        je objtool_LBB26_747
        push 1
        pop r15
        mov rax, qword[rbp - 104]
objtool_LBB26_701:
        mov eax, eax
        cmp r15, rax
        jae objtool_LBB26_746
        mov r13, qword[sections]
        mov rbx, r15
        shl rbx, 6
        cmp dword[r13 + rbx + 4], 17
        jne objtool_LBB26_710
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r15]
        call selected
        test eax, eax
        je objtool_LBB26_710
        mov edi, dword[r13 + rbx + 44]
        call symbol_section
        mov ecx, eax
        cmp r15, rcx
        je objtool_LBB26_708
        test eax, eax
        je objtool_LBB26_708
        cmp eax, dword[sec_count]
        jae objtool_LBB26_708
        mov rax, qword[new_index]
        cmp dword[rax + 4*rcx], 0
        je objtool_LBB26_710
objtool_LBB26_708:
        lea r14, [rbx + r13]
        add r14, 44
        mov edi, dword[r14]
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB26_690
        mov r12, rax
        push 4
        pop rdi
        mov rsi, rax
        call find_rule
        test rax, rax
        je objtool_LBB26_711
objtool_LBB26_710:
        inc r15
        mov eax, dword[original_count]
        jmp objtool_LBB26_701
objtool_LBB26_711:
        cmp byte[all], 1
        jne objtool_LBB26_713
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB26_710
objtool_LBB26_713:
        mov rcx, qword[r13 + rbx + 32]
        mov rax, qword[new_index]
        mov rdx, qword[payload]
        push 4
        pop rsi
objtool_LBB26_714:
        mov esi, esi
        cmp rcx, rsi
        jbe objtool_LBB26_710
        mov rdi, qword[rdx + 8*r15]
        mov edi, dword[rdi + rsi]
        add esi, 4
        cmp dword[rax + 4*rdi], 0
        je objtool_LBB26_714
        mov dword[rax + 4*r15], 1
        mov rax, qword[required]
        mov ecx, dword[r14]
        mov byte[rax + rcx], 1
        jmp objtool_LBB26_710
objtool_LBB26_717:
        lea rax, [objtool_L_str_255]
        jmp objtool_LBB26_12
objtool_LBB26_718:
        lea rax, [objtool_L_str_285]
        jmp objtool_LBB26_12
objtool_LBB26_719:
        lea rax, [objtool_L_str_253]
        mov qword[rbp - 64], rax
        cmp di, 1
        jne objtool_LBB26_13
        mov ecx, dword[coff_width]
        movzx eax, word[hdr+18]
        mov word[rbp - 56], ax
        mov r8, qword[source_bytes]
        mov rax, rcx
        mov qword[rbp - 88], rcx
        cmp ecx, 20
        jne objtool_LBB26_865
        push 48
objtool_LBB26_722:
        pop rax
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 80]
        mov esi, dword[r8 + rax + 4]
        mov eax, 67108864
        xor edx, edx
        div dword[rbp - 88]
        mov rcx, rsi
        mov qword[rbp - 48], rsi
        cmp esi, eax
        ja objtool_LBB26_13
        mov eax, dword[coff_header]
        mov qword[rbp - 72], rax
        mov ebx, dword[original_count]
        mov rax, qword[rbp - 80]
        mov eax, dword[r8 + rax]
        test rax, rax
        jne objtool_LBB26_726
        cmp dword[rbp - 48], 0
        jne objtool_LBB26_13
objtool_LBB26_726:
        mov ecx, dword[input_size]
        cmp ecx, eax
        jb objtool_LBB26_13
        mov rdx, qword[rbp - 48]
        imul edx, dword[rbp - 88]
        mov rsi, rcx
        sub rsi, rax
        cmp rsi, rdx
        jb objtool_LBB26_13
        imul edi, ebx, 40
        mov r9, qword[rbp - 72]
        add edi, r9d
        add edi, -40
        mov dword[rbp - 136], edi
        add r8, rax
        mov qword[rbp - 112], r8
        lea rdi, [r8 + rdx]
        mov qword[rbp - 128], rdi
        test rax, rax
        je objtool_LBB26_903
        cmp eax, dword[rbp - 136]
        jb objtool_LBB26_13
        lea edi, [rdx + 4]
        cmp rsi, rdi
        jb objtool_LBB26_13
        mov rsi, qword[rbp - 128]
        mov esi, dword[rsi]
        mov qword[rbp - 96], rsi
        cmp rsi, 4
        jb objtool_LBB26_13
        add eax, edx
        cmp ecx, eax
        jb objtool_LBB26_13
        sub rcx, rax
        cmp rcx, qword[rbp - 96]
        jb objtool_LBB26_13
        cmp dword[rbp - 96], 4
        jne objtool_LBB26_1081
        push 4
        pop rax
        jmp objtool_LBB26_904
objtool_LBB26_736:
        mov rax, qword[pad_to]
        sub rax, r12
        jbe objtool_LBB26_532
        mov ecx, dword[used]
        cmp rax, rcx
        jbe objtool_LBB26_532
        cmp rax, 67108865
        jae objtool_LBB26_898
        mov rdx, qword[result_bytes]
        mov sil, byte[gap_byte]
objtool_LBB26_740:
        cmp rax, rcx
        je objtool_LBB26_899
        mov byte[rdx + rcx], sil
        inc rcx
        jmp objtool_LBB26_740
objtool_LBB26_742:
        lea rax, [objtool_L_str_283]
        jmp objtool_LBB26_12
objtool_LBB26_743:
        mov rbx, qword[names]
        mov r12d, dword[shstrings]
        mov rdi, qword[rbx + 8*r12]
        lea r14, [objtool_L_str_262]
        mov rsi, r14
        call same
        mov ecx, dword[sec_count]
        cmp eax, 1
        mov edx, 1048575
        sbb edx, 0
        cmp ecx, edx
        ja objtool_LBB26_13
        lea esi, [rcx + 1]
        mov dword[sec_count], esi
        mov dword[symtab], ecx
        test eax, eax
        je objtool_LBB26_895
        mov edx, esi
        mov esi, r12d
        jmp objtool_LBB26_896
objtool_LBB26_746:
        mov eax, dword[sec_count]
        mov qword[rbp - 56], rax
        mov rax, qword[new_index]
        mov qword[rbp - 88], rax
objtool_LBB26_747:
        push 1
        pop rax
        push 1
        pop rcx
        mov rdx, qword[rbp - 56]
        mov rsi, qword[rbp - 88]
objtool_LBB26_748:
        cmp rax, rdx
        jae objtool_LBB26_752
        cmp dword[rsi + 4*rax], 0
        je objtool_LBB26_751
        mov dword[rsi + 4*rax], ecx
        inc ecx
objtool_LBB26_751:
        inc rax
        jmp objtool_LBB26_748
objtool_LBB26_752:
        mov qword[rbp - 136], rcx
        push 1
        pop rax
        mov qword[rbp - 48], rax
        push 1
        pop rax
        mov dword[rbp - 128], eax
objtool_LBB26_753:
        mov eax, dword[rbp - 56]
        cmp qword[rbp - 48], rax
        jae objtool_LBB26_868
        mov r15, qword[new_index]
        mov rax, qword[rbp - 48]
        mov ecx, dword[r15 + 4*rax]
        test rcx, rcx
        je objtool_LBB26_851
        mov rax, rcx
        mov rdx, qword[new_sections]
        shl rcx, 6
        mov rbx, qword[sections]
        mov rax, qword[rbp - 48]
        shl rax, 6
        movdqu xmm0, dqword[rbx + rax]
        movdqu xmm1, dqword[rbx + rax + 16]
        movdqu xmm2, dqword[rbx + rax + 32]
        movdqu xmm3, dqword[rbx + rax + 48]
        movdqu dqword[rdx + rcx + 32], xmm2
        movdqu dqword[rdx + rcx + 48], xmm3
        movdqu dqword[rdx + rcx + 16], xmm1
        movdqu dqword[rdx + rcx], xmm0
        mov qword[rbp - 80], rcx
        mov qword[rbp - 64], rdx
        mov ecx, dword[rdx + rcx + 40]
        test rcx, rcx
        je objtool_LBB26_757
        mov rdx, qword[rbp - 80]
        mov rsi, qword[rbp - 64]
        add rdx, rsi
        add rdx, 40
        mov ecx, dword[r15 + 4*rcx]
        mov dword[rdx], ecx
        test ecx, ecx
        je objtool_LBB26_690
objtool_LBB26_757:
        cmp dword[linked_image], 0
        je objtool_LBB26_759
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 64]
        mov rdx, qword[rdx + rcx + 8]
        test dl, 2
        jne objtool_LBB26_782
objtool_LBB26_759:
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 64]
        mov ecx, dword[rdx + rcx + 4]
        cmp ecx, 4
        je objtool_LBB26_767
        cmp ecx, 9
        je objtool_LBB26_767
        cmp ecx, 17
        jne objtool_LBB26_780
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 64]
        add rcx, rdx
        add rcx, 32
        mov qword[rcx], 4
        lea rax, [rbx + rax + 32]
        mov rdx, qword[payload]
        push 4
        pop rsi
        push 4
        pop rdi
objtool_LBB26_763:
        mov edi, edi
        cmp qword[rax], rdi
        jbe objtool_LBB26_780
        mov r8, qword[rbp - 48]
        mov r8, qword[rdx + 8*r8]
        mov r8d, dword[r8 + rdi]
        cmp dword[r15 + 4*r8], 0
        je objtool_LBB26_766
        add rsi, 4
        mov qword[rcx], rsi
objtool_LBB26_766:
        add edi, 4
        jmp objtool_LBB26_763
objtool_LBB26_767:
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        je objtool_LBB26_769
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 64]
        cmp qword[rcx + rax + 32], 0
        jne objtool_LBB26_901
objtool_LBB26_769:
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 64]
        lea r13, [rcx + rax]
        add r13, 32
        mov edx, dword[r13 + 12]
        mov rax, qword[updated]
        mov rsi, rdx
        shl rsi, 6
        lea rcx, [8*rdx]
        add rcx, qword[prior_size]
        cmp byte[rax + rdx], 0
        mov qword[rbp - 72], rsi
        lea rax, [rbx + rsi + 32]
        cmove rax, rcx
        mov rax, qword[rax]
        mov qword[rbp - 56], rax
        mov qword[rbp - 88], rdx
        mov eax, dword[r15 + 4*rdx]
        mov dword[r13 + 12], eax
        xor r14d, r14d
objtool_LBB26_770:
        mov ecx, r14d
        mov rax, qword[r13]
        xor edx, edx
        div qword[r13 + 24]
        cmp rax, rcx
        jbe objtool_LBB26_780
        lea rdi, [rbp - 592]
        mov rsi, qword[rbp - 48]
        mov edx, r14d
        call elf_reloc
        mov rax, qword[rbp - 592]
        cmp word[hdr+16], 1
        je objtool_LBB26_773
        mov rcx, qword[sections]
        mov rdx, qword[rbp - 72]
        sub rax, qword[rcx + rdx + 16]
objtool_LBB26_773:
        mov rdi, qword[rbp - 584]
        mov r15, rdi
        shr r15, 32
        mov ecx, dword[symcount]
        cmp r15, rcx
        jae objtool_LBB26_690
        mov rbx, qword[rbp - 56]
        sub rbx, rax
        jbe objtool_LBB26_690
        mov rcx, qword[updated]
        mov rdx, qword[rbp - 88]
        cmp byte[rcx + rdx], 0
        je objtool_LBB26_779
        mov rcx, qword[prior_size]
        mov rdx, qword[rbp - 88]
        mov r12, qword[rcx + 8*rdx]
        sub r12, rax
        jbe objtool_LBB26_690
        call reloc_width
        mov eax, eax
        cmp rbx, rax
        jb objtool_LBB26_690
        cmp r12, rax
        jb objtool_LBB26_690
objtool_LBB26_779:
        mov rax, qword[required]
        mov byte[rax + r15], 1
        inc r14d
        jmp objtool_LBB26_770
objtool_LBB26_780:
        mov ecx, dword[original_count]
        mov rbx, qword[names]
        mov rax, qword[rbp - 48]
        mov r13, qword[rbx + 8*rax]
        mov qword[rbp - 88], rcx
        cmp rax, rcx
        jae objtool_LBB26_799
        push 2
        pop rdi
        mov rsi, r13
        call find_rule
        mov r15, rax
        jmp objtool_LBB26_800
objtool_LBB26_782:
        mov rcx, qword[rbp - 80]
        mov rsi, qword[rbp - 64]
        mov ecx, dword[rsi + rcx + 4]
        test dl, 64
        jne objtool_LBB26_786
        cmp ecx, 4
        je objtool_LBB26_786
        cmp ecx, 11
        je objtool_LBB26_789
        cmp ecx, 9
        jne objtool_LBB26_851
objtool_LBB26_786:
        mov rdx, qword[rbp - 80]
        mov rsi, qword[rbp - 64]
        mov edx, dword[rsi + rdx + 44]
        test rdx, rdx
        je objtool_LBB26_788
        mov rsi, qword[rbp - 80]
        mov rdi, qword[rbp - 64]
        add rsi, rdi
        add rsi, 44
        mov edx, dword[r15 + 4*rdx]
        mov dword[rsi], edx
        test edx, edx
        je objtool_LBB26_690
objtool_LBB26_788:
        cmp ecx, 11
        jne objtool_LBB26_851
objtool_LBB26_789:
        mov eax, dword[rbx + rax + 40]
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 64]
        mov r12, qword[rdx + rcx + 32]
        shr r12, 4
        mov rcx, qword[payload]
        mov qword[rbp - 88], rcx
        shl rax, 6
        lea r13, [rbx + rax]
        add r13, 32
        xor r14d, r14d
objtool_LBB26_790:
        mov eax, r14d
        cmp r12, rax
        jbe objtool_LBB26_851
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 88]
        mov rsi, qword[rcx + 8*rax]
        lea rdi, [rbp - 592]
        mov edx, r14d
        push 1
        pop rcx
        call read_symbol
        mov eax, dword[rbp - 592]
        cmp qword[r13], rax
        jbe objtool_LBB26_690
        movzx eax, word[rbp - 586]
        lea ecx, [rax - 65521]
        cmp ecx, 2
        jb objtool_LBB26_798
        test eax, eax
        je objtool_LBB26_798
        cmp ax, -257
        ja objtool_LBB26_690
        cmp dword[rbp - 56], eax
        jbe objtool_LBB26_690
        cmp dword[r15 + 4*rax], eax
        jne objtool_LBB26_690
        shl eax, 6
        test byte[rbx + rax + 8], 2
        je objtool_LBB26_690
objtool_LBB26_798:
        inc r14d
        jmp objtool_LBB26_790
objtool_LBB26_799:
        xor r15d, r15d
objtool_LBB26_800:
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 64]
        lea r12, [rcx + rax]
        add r12, 4
        mov rax, qword[rbp - 48]
        lea rax, [rbx + 8*rax]
        mov qword[rbp - 56], rax
        push 3
        pop rdi
        mov rsi, r13
        call find_rule
        mov r14, rax
        mov rbx, qword[r12 + 4]
        bt ebx, 11
        jb objtool_LBB26_802
        mov rdi, r13
        lea rsi, [objtool_L_str_273]
        call starts
        test eax, eax
        je objtool_LBB26_808
objtool_LBB26_802:
        test r14, r14
        jne objtool_LBB26_690
        cmp dword[reverse_group], 0
        jne objtool_LBB26_690
        cmp dword[stride], 0
        jne objtool_LBB26_690
        test r15, r15
        je objtool_LBB26_808
        cmp dword[r15 + 24], 0
        jns objtool_LBB26_690
        mov al, 1
        xor ecx, ecx
        mov rdx, r15
        jmp objtool_LBB26_810
objtool_LBB26_808:
        mov rdx, r15
        test r15, r15
        setne al
        test r14, r14
        setne cl
        or rdx, r14
        je objtool_LBB26_821
        test r14, r14
        mov rdx, r15
        cmovne rdx, r14
objtool_LBB26_810:
        test dword[rdx + 28], 301991936
        jne objtool_LBB26_900
        mov edx, dword[r12]
        cmp edx, 1
        je objtool_LBB26_815
        cmp edx, 8
        je objtool_LBB26_815
        cmp edx, 17
        setne dl
        or dl, cl
        jne objtool_LBB26_690
        cmp dword[r15 + 24], 0
        jns objtool_LBB26_690
objtool_LBB26_815:
        test al, al
        je objtool_LBB26_818
        mov rsi, r15
        mov rdx, qword[r15 + 16]
        mov rdi, qword[rbp - 56]
        mov qword[rdi], rdx
        mov edx, dword[r15 + 24]
        test edx, edx
        js objtool_LBB26_818
        mov qword[r12 + 4], rdx
        mov rbx, rdx
objtool_LBB26_818:
        test cl, cl
        je objtool_LBB26_820
        movsxd rbx, dword[r14 + 24]
        mov qword[r12 + 4], rbx
        mov cl, 1
        jmp objtool_LBB26_822
objtool_LBB26_820:
        xor ecx, ecx
        jmp objtool_LBB26_822
objtool_LBB26_821:
        xor ecx, ecx
        xor eax, eax
objtool_LBB26_822:
        mov rdx, qword[group_of]
        mov rsi, qword[rbp - 48]
        mov edx, dword[rdx + 4*rsi]
        test rdx, rdx
        je objtool_LBB26_824
        mov rsi, qword[new_index]
        xor edi, edi
        cmp dword[rsi + 4*rdx], 0
        setne dil
        and rbx, -513
        shl edi, 9
        or rbx, rdi
        mov qword[r12 + 4], rbx
objtool_LBB26_824:
        mov dl, byte[debug_only]
        not dl
        or cl, dl
        test cl, 1
        jne objtool_LBB26_830
        and ebx, 2
        je objtool_LBB26_830
        mov ecx, dword[r12]
        cmp ecx, 16
        ja objtool_LBB26_828
        mov edx, 114690
        bt edx, ecx
        jb objtool_LBB26_829
objtool_LBB26_828:
        cmp ecx, 1879048193
        jne objtool_LBB26_830
objtool_LBB26_829:
        mov dword[r12], 8
objtool_LBB26_830:
        cmp dword[address_count], 0
        setne dil
        cmp byte[section_adjust+8], 0
        setne r8b
        mov esi, dword[symtab]
        mov edx, dword[strtab]
        mov ecx, dword[shstrings]
        mov r9, qword[rbp - 88]
        cmp qword[rbp - 48], r9
        jae objtool_LBB26_840
        or dil, r8b
        je objtool_LBB26_840
        cmp qword[rbp - 48], rsi
        je objtool_LBB26_840
        cmp qword[rbp - 48], rdx
        je objtool_LBB26_840
        cmp qword[rbp - 48], rcx
        je objtool_LBB26_840
        mov edi, dword[r12]
        cmp edi, 17
        ja objtool_LBB26_837
        mov r8d, 131600
        bt r8d, edi
        jb objtool_LBB26_840
objtool_LBB26_837:
        cmp edi, 1879002115
        je objtool_LBB26_840
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 64]
        lea rsi, [rdx + rcx]
        add r15, 8
        test al, al
        mov rax, qword[rbp - 56]
        cmovne rax, r15
        mov rdi, qword[rax]
        call place_section
        test eax, eax
        je objtool_LBB26_690
        mov eax, dword[original_count]
        mov qword[rbp - 88], rax
        mov esi, dword[symtab]
        mov edx, dword[strtab]
        mov ecx, dword[shstrings]
objtool_LBB26_840:
        cmp byte[extract_symbol], 1
        jne objtool_LBB26_848
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 48], rax
        jae objtool_LBB26_848
        cmp qword[rbp - 48], rsi
        je objtool_LBB26_848
        cmp qword[rbp - 48], rdx
        je objtool_LBB26_848
        cmp qword[rbp - 48], rcx
        je objtool_LBB26_848
        mov eax, dword[shndx]
        cmp qword[rbp - 48], rax
        je objtool_LBB26_848
        cmp dword[r12], 17
        je objtool_LBB26_848
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 64]
        and qword[rcx + rax + 32], 0
        and byte[r12 + 5], -9
objtool_LBB26_848:
        cmp dword[reverse_group], 0
        jne objtool_LBB26_852
        cmp dword[stride], 0
        jne objtool_LBB26_852
        test byte[padding], 1
        jne objtool_LBB26_852
objtool_LBB26_851:
        inc qword[rbp - 48]
        mov eax, dword[sec_count]
        mov qword[rbp - 56], rax
        jmp objtool_LBB26_753
objtool_LBB26_852:
        cmp dword[r12], 1
        jne objtool_LBB26_851
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 48], rax
        jae objtool_LBB26_851
        mov rbx, qword[rbp - 80]
        mov r14, qword[rbp - 64]
        mov edi, dword[r14 + rbx + 32]
        call byte_size
        mov ecx, eax
        mov qword[r14 + rbx + 32], rcx
        mov rax, qword[pad_to]
        sub rax, qword[r14 + rbx + 16]
        jbe objtool_LBB26_857
        cmp rax, rcx
        jbe objtool_LBB26_857
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 64]
        add rcx, rdx
        add rcx, 32
        mov qword[rcx], rax
        mov rcx, rax
objtool_LBB26_857:
        cmp rcx, 67108864
        ja objtool_LBB26_690
        mov rax, qword[rbp - 80]
        mov rdx, qword[rbp - 64]
        mov rsi, qword[rdx + rax + 56]
        test rsi, rsi
        je objtool_LBB26_860
        mov rax, rcx
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB26_690
objtool_LBB26_860:
        cmp dword[input_format], 1
        jne objtool_LBB26_851
        mov qword[resource_sym+80], rcx
        mov qword[resource_sym+56], rcx
        jmp objtool_LBB26_851
objtool_LBB26_862:
        lea rax, [objtool_L_str_282]
        jmp objtool_LBB26_12
objtool_LBB26_863:
        lea rax, [objtool_L_str_281]
        jmp objtool_LBB26_12
objtool_LBB26_864:
        lea rax, [objtool_L_str_280]
        jmp objtool_LBB26_12
objtool_LBB26_865:
        cmp word[r8 + 16], 0
        jne objtool_LBB26_13
        movzx eax, word[r8 + 18]
        test ax, 8194
        jne objtool_LBB26_13
        push 8
        jmp objtool_LBB26_722
objtool_LBB26_868:
        cmp dword[rbp - 136], 0
        je objtool_LBB26_690
        cmp dword[linked_image], 0
        mov eax, dword[mapped_end]
        movzx edi, word[hdr+52]
        cmovne rdi, rax
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_690
        cmp dword[linked_image], 0
        je objtool_LBB26_873
        mov rdi, qword[result_bytes]
        mov rsi, qword[source_bytes]
        mov edx, dword[mapped_end]
        call memcpy
        cmp word[hdr+56], -1
        jne objtool_LBB26_873
        mov rax, qword[sections]
        mov eax, dword[rax + 44]
        mov rcx, qword[new_sections]
        mov dword[rcx + 44], eax
objtool_LBB26_873:
        mov eax, dword[symtab]
        test rax, rax
        je objtool_LBB26_1247
        mov rcx, qword[new_index]
        mov qword[rbp - 48], rcx
        mov eax, dword[rcx + 4*rax]
        mov qword[rbp - 104], rax
        test rax, rax
        je objtool_LBB26_1247
        mov ecx, dword[add_count]
        mov rax, qword[new_sections]
        mov qword[rbp - 80], rax
        mov qword[rbp - 120], rcx
        test rcx, rcx
        je objtool_LBB26_922
        mov eax, dword[symcount]
        mov dword[rbp - 112], eax
        mov r14d, dword[sec_count]
        mov rax, qword[names]
        mov qword[rbp - 64], rax
        xor eax, eax
        mov qword[rbp - 72], rax
        lea rax, [objtool_L_str_311]
        mov qword[rbp - 96], rax
objtool_LBB26_877:
        mov rax, qword[rbp - 72]
        cmp rax, qword[rbp - 120]
        je objtool_LBB26_922
        imul rax, qword[rbp - 72], 48
        lea rdx, [additions]
        cmp qword[rax + rdx + 16], 0
        mov ecx, 0
        cmove ecx, dword[rbp - 112]
        mov dword[rax + rdx + 40], ecx
        and dword[rax + rdx + 36], 0
        mov r15, qword[rax + rdx + 8]
        test r15, r15
        je objtool_LBB26_894
        lea rcx, [additions]
        add rax, rcx
        add rax, 36
        mov qword[rbp - 56], rax
        mov dword[rbp - 88], 0
        push 1
        pop r12
objtool_LBB26_880:
        cmp r12, r14
        jae objtool_LBB26_893
        mov rax, qword[rbp - 48]
        mov ebx, dword[rax + 4*r12]
        test rbx, rbx
        je objtool_LBB26_891
        mov edi, r12d
        call prefix_for
        mov rsi, r15
        test rax, rax
        je objtool_LBB26_885
        mov r13, rax
        mov rdi, r15
        mov rsi, rax
        call starts
        test eax, eax
        je objtool_LBB26_891
        mov rdi, r13
        call length
        mov esi, eax
        add rsi, r15
objtool_LBB26_885:
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax + 8*r12]
        call same
        test eax, eax
        je objtool_LBB26_891
        cmp dword[rbp - 88], 0
        jne objtool_LBB26_920
        mov rax, rbx
        shl rax, 6
        mov rcx, qword[rbp - 80]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 16
        ja objtool_LBB26_892
        mov edx, 115074
        bt edx, ecx
        jae objtool_LBB26_892
objtool_LBB26_889:
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rcx - 12]
        mov rdx, qword[rbp - 80]
        cmp rcx, qword[rdx + rax + 32]
        ja objtool_LBB26_920
        mov rax, qword[rbp - 56]
        mov dword[rax], ebx
        mov eax, ebx
        mov dword[rbp - 88], ebx
objtool_LBB26_891:
        inc r12
        jmp objtool_LBB26_880
objtool_LBB26_892:
        cmp ecx, 1879048193
        je objtool_LBB26_889
        jmp objtool_LBB26_920
objtool_LBB26_893:
        cmp dword[rbp - 88], 0
        je objtool_LBB26_921
objtool_LBB26_894:
        inc qword[rbp - 72]
        jmp objtool_LBB26_877
objtool_LBB26_895:
        lea edx, [rcx + 2]
        mov dword[sec_count], edx
objtool_LBB26_896:
        mov dword[strtab], esi
        push 1
        pop r8
        mov dword[symcount], r8d
        mov rdi, qword[sections]
        mov r9, rcx
        shl r9, 6
        xor r10d, r10d
        cmp dword[elf32], 0
        sete r10b
        and qword[rdi + r9 + 24], 0
        mov r11, 8589934592
        mov qword[rdi + r9], r11
        lea r11, [8*r10 + 16]
        lea r10, [4*r10 + 4]
        pxor xmm0, xmm0
        movdqu dqword[rdi + r9 + 8], xmm0
        mov qword[rdi + r9 + 32], r11
        mov dword[rdi + r9 + 40], esi
        mov dword[rdi + r9 + 44], r8d
        mov qword[rdi + r9 + 48], r10
        mov qword[rdi + r9 + 56], r11
        lea r8, [objtool_L_str_261]
        mov qword[rbx + 8*rcx], r8
        mov r8, qword[payload]
        lea r9, [prepare_additions.zero]
        mov qword[r8 + 8*rcx], r9
        test eax, eax
        jne objtool_LBB26_651
        mov eax, esi
        mov rsi, rax
        shl rsi, 6
        mov r9, 12884901888
        mov qword[rdi + rsi], r9
        movdqu dqword[rdi + rsi + 8], xmm0
        movdqu dqword[rdi + rsi + 24], xmm0
        and qword[rdi + rsi + 40], 0
        mov qword[rdi + rsi + 48], 1
        and qword[rdi + rsi + 56], 0
        mov qword[rbx + 8*rax], r14
        lea rsi, [objtool_L_str_264]
        mov qword[r8 + 8*rax], rsi
        jmp objtool_LBB26_651
objtool_LBB26_898:
        lea rax, [objtool_L_str_291]
        jmp objtool_LBB26_657
objtool_LBB26_899:
        mov dword[used], eax
        jmp objtool_LBB26_532
objtool_LBB26_900:
        lea rax, [objtool_L_str_305]
        jmp objtool_LBB26_902
objtool_LBB26_901:
        lea rax, [objtool_L_str_299]
        jmp objtool_LBB26_902
objtool_LBB26_903:
        xor eax, eax
objtool_LBB26_904:
        mov qword[rbp - 96], rax
objtool_LBB26_905:
        mov rax, qword[required]
        xor ecx, ecx
objtool_LBB26_906:
        cmp qword[rbp - 48], rcx
        je objtool_LBB26_908
        mov byte[rax + rcx], 0
        inc rcx
        jmp objtool_LBB26_906
objtool_LBB26_908:
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 48]
        lea rcx, [4*rcx]
        xor edx, edx
objtool_LBB26_909:
        cmp rcx, rdx
        je objtool_LBB26_911
        mov byte[rax + rdx], -1
        inc rdx
        jmp objtool_LBB26_909
objtool_LBB26_911:
        mov r15, qword[names]
        xor r14d, r14d
        push 1
        pop r12
        mov r13, qword[coff_index]
objtool_LBB26_912:
        cmp r12, rbx
        jae objtool_LBB26_916
        mov rdi, qword[r15 + 8*r12]
        call selected
        test eax, eax
        je objtool_LBB26_915
        inc r14d
        mov dword[r13 + 4*r12], r14d
objtool_LBB26_915:
        inc r12
        jmp objtool_LBB26_912
objtool_LBB26_916:
        test r14d, r14d
        je objtool_LBB26_13
        imul eax, r14d, 40
        mov dword[rbp - 168], eax
        mov rdi, qword[rbp - 72]
        add edi, eax
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_13
        mov r15, qword[result_bytes]
        mov rsi, qword[source_bytes]
        mov edx, dword[coff_header]
        mov rdi, r15
        call memcpy
        mov eax, r14d
        shr eax, 8
        cmp dword[rbp - 88], 20
        jne objtool_LBB26_1005
        mov byte[r15 + 44], r14b
        mov byte[r15 + 45], al
        mov eax, r14d
        shr eax, 16
        mov byte[r15 + 46], al
        shr r14d, 24
        push 47
        pop rcx
        mov eax, r14d
        jmp objtool_LBB26_1006
objtool_LBB26_920:
        lea rax, [objtool_L_str_310]
        mov qword[rbp - 96], rax
objtool_LBB26_921:
        mov rax, qword[rbp - 96]
        jmp objtool_LBB26_1004
objtool_LBB26_922:
        mov eax, dword[strtab]
        mov rcx, qword[rbp - 48]
        mov edx, dword[rcx + 4*rax]
        mov rax, qword[sym_index]
        mov qword[rbp - 88], rax
        and dword[rax], 0
        xor eax, eax
        mov rcx, qword[new_symbols]
objtool_LBB26_923:
        cmp rax, 24
        je objtool_LBB26_925
        mov byte[rcx + rax], 0
        inc rax
        jmp objtool_LBB26_923
objtool_LBB26_925:
        mov eax, dword[used]
        shl rdx, 6
        mov rcx, qword[rbp - 80]
        mov qword[rbp - 112], rdx
        mov qword[rcx + rdx + 24], rax
        lea rdi, [objtool_L_str_264]
        call add_string
        test eax, eax
        js objtool_LBB26_690
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 112]
        add rax, rcx
        add rax, 24
        mov qword[rbp - 96], rax
        push 1
        pop rax
        mov dword[rbp - 64], eax
objtool_LBB26_927:
        mov r15d, dword[symcount]
        cmp dword[rbp - 128], r15d
        jae objtool_LBB26_1111
        lea rdi, [rbp - 592]
        mov ebx, dword[rbp - 128]
        mov esi, ebx
        call object_symbol
        mov edi, ebx
        call symbol_name
        mov r12, rax
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB26_690
        mov r13, rax
        movzx ecx, byte[rbp - 588]
        cmp ecx, 16
        setb al
        mov dword[rbp - 88], ecx
        and cl, 15
        mov byte[rbp - 56], cl
        mov byte[rbp - 72], 1
        cmp byte[all], 0
        jne objtool_LBB26_943
        and al, byte[locals]
        jne objtool_LBB26_943
        cmp byte[unused], 1
        jne objtool_LBB26_934
        cmp byte[rbp - 88], 16
        jb objtool_LBB26_943
        cmp word[rbp - 586], 0
        jne objtool_LBB26_938
        jmp objtool_LBB26_943
objtool_LBB26_934:
        cmp byte[rbp - 88], 15
        ja objtool_LBB26_938
        test byte[temporary], 1
        je objtool_LBB26_938
        mov rdi, r13
        lea rsi, [objtool_L_str_300]
        call starts
        test eax, eax
        jne objtool_LBB26_943
        mov rdi, r13
        lea rsi, [objtool_L_str_306]
        call starts
        test eax, eax
        jne objtool_LBB26_943
objtool_LBB26_938:
        cmp byte[debug], 1
        jne objtool_LBB26_942
        cmp byte[rbp - 56], 4
        je objtool_LBB26_943
        cmp byte[rbp - 88], 15
        ja objtool_LBB26_942
        mov rdi, r13
        lea rsi, [objtool_L_str_307]
        call starts
        test eax, eax
        jne objtool_LBB26_943
objtool_LBB26_942:
        push 11
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        setne byte[rbp - 72]
objtool_LBB26_943:
        mov rax, qword[required]
        mov ecx, dword[rbp - 128]
        mov qword[rbp - 48], rcx
        mov bl, byte[rax + rcx]
        test bl, bl
        sete r14b
        push 4
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        setne r15b
        je objtool_LBB26_945
        test bl, bl
        jne objtool_LBB26_690
objtool_LBB26_945:
        cmp byte[keep_files], 1
        jne objtool_LBB26_947
        cmp byte[rbp - 56], 4
        je objtool_LBB26_948
objtool_LBB26_947:
        push 5
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        je objtool_LBB26_970
objtool_LBB26_948:
        xor ebx, ebx
objtool_LBB26_949:
        mov edi, dword[rbp - 128]
        call symbol_section
        test eax, eax
        je objtool_LBB26_951
        mov rcx, qword[new_index]
        mov eax, eax
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB26_953
objtool_LBB26_951:
        test ebx, ebx
        jne objtool_LBB26_953
        mov rdi, r12
        call reserve_name
        mov bl, 1
        test eax, eax
        jne objtool_LBB26_955
        jmp objtool_LBB26_690
objtool_LBB26_953:
        mov rax, qword[required]
        mov rcx, qword[rbp - 48]
        cmp byte[rax + rcx], 0
        jne objtool_LBB26_690
        xor ebx, ebx
objtool_LBB26_955:
        mov eax, dword[add_count]
        mov qword[rbp - 120], rax
        imul r15, rax, 48
        xor r14d, r14d
objtool_LBB26_956:
        cmp r15, r14
        je objtool_LBB26_963
        test bl, bl
        je objtool_LBB26_959
        lea rax, [additions]
        mov rsi, qword[r14 + rax]
        mov rdi, r13
        call same
        test eax, eax
        jne objtool_LBB26_1003
objtool_LBB26_959:
        lea rax, [additions]
        cmp dword[r14 + rax + 40], 0
        jne objtool_LBB26_962
        lea rax, [additions]
        mov rsi, qword[r14 + rax + 16]
        mov rdi, r12
        call same
        test eax, eax
        je objtool_LBB26_962
        mov eax, dword[rbp - 128]
        lea rcx, [additions]
        mov dword[r14 + rcx + 40], eax
objtool_LBB26_962:
        add r14, 48
        jmp objtool_LBB26_956
objtool_LBB26_963:
        xor r12d, r12d
        test bl, bl
        je objtool_LBB26_981
        mov eax, dword[rbp - 88]
        mov ebx, eax
        shr ebx, 4
        movzx eax, word[rbp - 586]
        test ax, ax
        je objtool_LBB26_979
        cmp ax, -14
        je objtool_LBB26_979
        mov eax, dword[rbp - 88]
        and eax, 15
        cmp eax, 4
        je objtool_LBB26_979
        cmp eax, 3
        je objtool_LBB26_979
        cmp byte[rbp - 88], 15
        ja objtool_LBB26_971
        push 8
        pop rdi
        mov rsi, r13
        call find_rule
        xor r12d, r12d
        test rax, rax
        setne r12b
        jmp objtool_LBB26_980
objtool_LBB26_970:
        and r14b, byte[rbp - 72]
        or r15b, r14b
        movzx ebx, r15b
        jmp objtool_LBB26_949
objtool_LBB26_971:
        lea eax, [rbx - 1]
        cmp eax, 1
        ja objtool_LBB26_979
        mov r14b, byte[rbp - 587]
        push 7
        pop rdi
        mov rsi, r13
        call find_rule
        xor r12d, r12d
        test rax, rax
        jne objtool_LBB26_980
        cmp byte[keep_global], 1
        jne objtool_LBB26_975
        push 9
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        je objtool_LBB26_980
objtool_LBB26_975:
        cmp byte[localize_hidden], 1
        jne objtool_LBB26_977
        and r14b, 3
        dec r14b
        cmp r14b, 2
        jb objtool_LBB26_980
objtool_LBB26_977:
        cmp byte[weaken_all], 0
        push 2
        pop r12
        jne objtool_LBB26_980
        push 10
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        jne objtool_LBB26_980
objtool_LBB26_979:
        mov r12d, ebx
objtool_LBB26_980:
        inc r12d
objtool_LBB26_981:
        mov rcx, qword[sym_index]
        mov rax, qword[rbp - 48]
        mov qword[rbp - 88], rcx
        mov dword[rcx + 4*rax], r12d
        xor eax, eax
        cmp r12d, 1
        sete al
        add dword[rbp - 64], eax
        inc dword[rbp - 128]
        jmp objtool_LBB26_927
objtool_LBB26_982:
        mov r15, qword[result_bytes]
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        call memcpy
        mov dword[used], r14d
        call pe_edits
        test eax, eax
        je objtool_LBB26_532
        add rbx, r15
        cmp byte[subsystem.1], 1
        jne objtool_LBB26_985
        movzx eax, word[subsystem.0]
        mov word[rbx + 68], ax
objtool_LBB26_985:
        cmp dword[major_version+8], 0
        je objtool_LBB26_987
        movzx eax, word[major_version]
        mov word[rbx + 48], ax
objtool_LBB26_987:
        cmp dword[minor_version+8], 0
        je objtool_LBB26_989
        movzx eax, word[minor_version]
        mov word[rbx + 50], ax
objtool_LBB26_989:
        xor ecx, ecx
        cmp r13w, -31132
        setne cl
        xor ecx, 3
        lea rax, [pe_memory]
        xor edx, edx
        lea rsi, [objtool_L_str_297]
        lea rdi, [objtool_L_str_296]
        mov qword[rbp - 64], rdi
        xor edi, edi
objtool_LBB26_990:
        cmp rdx, 4
        je objtool_LBB26_1076
        mov r9d, edx
        shl r9, cl
        mov r8d, dword[rbx + r9 + 72]
        cmp r13w, -31132
        jne objtool_LBB26_993
        mov r10d, dword[rbx + r9 + 76]
        shl r10, 32
        or r8, r10
objtool_LBB26_993:
        cmp dword[rax + 8], 0
        je objtool_LBB26_998
        mov r8, qword[rax]
        cmp r13w, -31132
        je objtool_LBB26_996
        mov r10, r8
        shr r10, 32
        jne objtool_LBB26_13
objtool_LBB26_996:
        mov dword[rbx + r9 + 72], r8d
        cmp r13w, -31132
        jne objtool_LBB26_998
        mov r10, r8
        shr r10, 32
        mov byte[rbx + r9 + 76], r10b
        mov r10, r8
        shr r10, 40
        mov byte[rbx + r9 + 77], r10b
        mov r10, r8
        shr r10, 48
        mov byte[rbx + r9 + 78], r10b
        mov r10, r8
        shr r10, 56
        mov byte[rbx + r9 + 79], r10b
objtool_LBB26_998:
        test dl, 1
        jne objtool_LBB26_1000
        mov rdi, r8
        jmp objtool_LBB26_1002
objtool_LBB26_1000:
        cmp dword[rax - 8], 0
        je objtool_LBB26_1002
        cmp r8, rdi
        ja objtool_LBB26_1082
objtool_LBB26_1002:
        inc rdx
        add rax, 16
        jmp objtool_LBB26_990
objtool_LBB26_1003:
        lea rax, [objtool_L_str_308]
objtool_LBB26_1004:
        mov qword[add_error], rax
        jmp objtool_LBB26_690
objtool_LBB26_1005:
        mov byte[r15 + 2], r14b
        push 3
        pop rcx
objtool_LBB26_1006:
        mov byte[r15 + rcx], al
        lea rax, [objtool_L_str_298]
        mov qword[rbp - 144], rax
        push 1
        pop rax
        mov qword[rbp - 72], rax
objtool_LBB26_1007:
        mov r15d, dword[original_count]
        cmp qword[rbp - 72], r15
        jae objtool_LBB26_1083
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 72]
        mov ebx, dword[rax + 4*rcx]
        test ebx, ebx
        je objtool_LBB26_1075
        mov rdi, qword[source_bytes]
        mov r13d, dword[coff_header]
        lea rax, [rdi + r13]
        imul ecx, dword[rbp - 72], 40
        mov rdx, 4294967296
        add ecx, edx
        add ecx, -40
        and ecx, -8
        cmp word[rcx + rax + 34], 0
        jne objtool_LBB26_13
        lea rdx, [rax + rcx]
        mov r12d, dword[rcx + rax + 36]
        mov esi, dword[input_size]
        mov qword[rbp - 104], rdx
        mov ecx, dword[rbp - 136]
        lea r8, [rbp - 328]
        lea r9, [rbp - 592]
        call relocation_table
        test eax, eax
        je objtool_LBB26_13
        mov rcx, qword[names]
        mov rax, qword[rbp - 72]
        mov qword[rbp - 120], rcx
        mov r14, qword[rcx + 8*rax]
        mov rdi, r14
        lea rsi, [objtool_L_str_272]
        call ends
        test eax, eax
        je objtool_LBB26_1014
        mov rax, r12
        and eax, 128
        or eax, dword[rbp - 592]
        jne objtool_LBB26_13
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB26_13
objtool_LBB26_1014:
        push 2
        pop rdi
        mov rsi, r14
        call find_rule
        mov r15, rax
        push 3
        pop rdi
        mov rsi, r14
        call find_rule
        mov r14, rax
        test rax, rax
        jne objtool_LBB26_1017
        test r15, r15
        je objtool_LBB26_1017
        cmp dword[r15 + 24], 0
        mov r14, r15
        mov eax, 0
        cmovs r14, rax
        jmp objtool_LBB26_1018
objtool_LBB26_1017:
        test r15, r15
        je objtool_LBB26_1019
objtool_LBB26_1018:
        mov rax, qword[r15 + 16]
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 120]
        mov qword[rdx + 8*rcx], rax
objtool_LBB26_1019:
        add r13, qword[result_bytes]
        imul edi, ebx, 40
        add edi, -40
        add rdi, r13
        mov r13, rdi
        mov rsi, qword[rbp - 104]
        push 40
        pop rdx
        call memcpy
        xor eax, eax
objtool_LBB26_1020:
        cmp rax, 16
        je objtool_LBB26_1022
        mov rcx, r13
        mov byte[r13 + rax + 20], 0
        inc rax
        jmp objtool_LBB26_1020
objtool_LBB26_1022:
        test r14, r14
        je objtool_LBB26_1028
        mov eax, dword[r14 + 28]
        test al, al
        jns objtool_LBB26_1025
        mov ecx, eax
        and ecx, 96
        jne objtool_LBB26_1165
objtool_LBB26_1025:
        mov rcx, qword[sections]
        mov rdx, qword[rbp - 72]
        shl rdx, 6
        cmp qword[rcx + rdx + 32], 0
        je objtool_LBB26_1027
        mov ecx, eax
        mov rdx, r12
        xor cl, dl
        js objtool_LBB26_1165
objtool_LBB26_1027:
        mov rcx, r12
        and ecx, 234878751
        or ecx, eax
        mov rax, r13
        mov r12, rcx
        mov dword[r13 + 36], ecx
objtool_LBB26_1028:
        cmp byte[extract_symbol], 1
        jne objtool_LBB26_1030
        mov rcx, r13
        and dword[r13 + 8], 0
        and dword[r13 + 16], 0
        mov rdx, r12
        mov byte[r13 + 36], dl
        mov byte[rcx + 37], dh
        mov eax, edx
        shr eax, 16
        mov byte[r13 + 38], al
        mov eax, edx
        shr eax, 24
        and al, -2
        mov byte[r13 + 39], al
        mov al, 1
        jmp objtool_LBB26_1038
objtool_LBB26_1030:
        mov rax, r12
        test al, al
        js objtool_LBB26_1037
        mov rax, qword[sections]
        mov r15, qword[rbp - 72]
        shl r15, 6
        mov rdi, qword[rax + r15 + 32]
        test rdi, rdi
        je objtool_LBB26_1037
        mov eax, dword[rbp - 136]
        mov rcx, qword[rbp - 104]
        cmp dword[rcx + 20], eax
        jb objtool_LBB26_13
        call byte_size
        mov r14d, eax
        mov edi, eax
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_13
        mov rcx, r13
        mov dword[r13 + 16], r14d
        test r14d, r14d
        je objtool_LBB26_1036
        mov rcx, r13
        mov dword[r13 + 20], eax
objtool_LBB26_1036:
        mov edi, eax
        add rdi, qword[result_bytes]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 72]
        mov rsi, qword[rax + 8*rcx]
        mov rax, qword[sections]
        mov edx, dword[rax + r15 + 32]
        call copy_bytes
        mov al, byte[extract_symbol]
        jmp objtool_LBB26_1038
objtool_LBB26_1037:
        xor eax, eax
objtool_LBB26_1038:
        mov dl, byte[all]
        mov r8d, eax
        or r8b, dl
        mov ecx, dword[rbp - 592]
        mov qword[rbp - 120], rcx
        test r8b, 1
        jne objtool_LBB26_1040
        cmp dword[rbp - 120], 0
        jne objtool_LBB26_1041
objtool_LBB26_1040:
        mov rcx, r12
        mov esi, ecx
        shr esi, 16
        mov edi, ecx
        shr edi, 24
        and dil, -2
        mov rbx, r13
        mov byte[r13 + 36], cl
        mov byte[rbx + 37], ch
        mov byte[r13 + 38], sil
        mov byte[r13 + 39], dil
        cmp qword[rbp - 120], 0
        je objtool_LBB26_1075
objtool_LBB26_1041:
        cmp word[rbp - 56], 332
        sete sil
        not dl
        or al, sil
        or al, dl
        test al, 1
        je objtool_LBB26_1075
        test r8b, 1
        je objtool_LBB26_1045
        test r12b, r12b
        js objtool_LBB26_13
        mov rax, qword[source_bytes]
        mov qword[rbp - 152], rax
        mov r15d, dword[rbp - 328]
        mov al, 2
        jmp objtool_LBB26_1049
objtool_LBB26_1045:
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB26_1164
        mov rax, r12
        test al, al
        js objtool_LBB26_13
        shr r12d, 24
        and r12d, 1
        mov rbx, r12
        mov rax, qword[rbp - 120]
        add r12d, eax
        imul rdi, r12, 10
        push 2
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_13
        mov r14d, eax
        mov edi, eax
        add rdi, qword[result_bytes]
        mov rax, qword[source_bytes]
        mov r15d, dword[rbp - 328]
        mov qword[rbp - 152], rax
        lea rsi, [rax + r15]
        imul eax, ebx, 10
        sub rsi, rax
        imul edx, r12d, 10
        call memcpy
        mov dword[r13 + 24], r14d
        mov rax, qword[rbp - 104]
        movzx eax, word[rax + 32]
        mov word[r13 + 32], ax
        mov al, 1
objtool_LBB26_1049:
        add r15, qword[rbp - 152]
        mov rcx, qword[sections]
        mov rdx, qword[rbp - 72]
        shl rdx, 6
        add rcx, rdx
        add rcx, 32
        mov rdx, qword[required]
        imul rsi, qword[rbp - 120], 10
        xor edi, edi
objtool_LBB26_1050:
        cmp rsi, rdi
        je objtool_LBB26_1075
        mov r10d, edi
        and r10d, -2
        movzx r9d, word[r15 + r10 + 8]
        test r9d, r9d
        je objtool_LBB26_1074
        mov r8d, dword[r15 + r10 + 4]
        cmp word[rbp - 56], 332
        je objtool_LBB26_1056
        cmp r9w, 15
        jne objtool_LBB26_1056
        test rdi, rdi
        je objtool_LBB26_13
        cmp word[r15 + r10 - 2], 14
        je objtool_LBB26_1074
        jmp objtool_LBB26_13
objtool_LBB26_1056:
        cmp word[rbp - 56], 332
        jne objtool_LBB26_1062
        cmp r9d, 20
        ja objtool_LBB26_13
        mov r11d, 591366
        bt r11d, r9d
        jb objtool_LBB26_1065
        mov r11d, 1185984
        bt r11d, r9d
        jae objtool_LBB26_1067
        push 4
        jmp objtool_LBB26_1061
objtool_LBB26_1062:
        cmp r9w, 16
        ja objtool_LBB26_13
        push 8
        pop r11
        cmp r9d, 1
        je objtool_LBB26_1068
        cmp r9d, 10
        jne objtool_LBB26_1066
objtool_LBB26_1065:
        push 2
objtool_LBB26_1061:
        pop r11
        jmp objtool_LBB26_1068
objtool_LBB26_1066:
        xor r11d, r11d
        cmp r9d, 12
        setne r11b
        lea r11, [r11 + 2*r11]
        inc r11
        jmp objtool_LBB26_1068
objtool_LBB26_1067:
        mov r11d, 303104
        bt r11d, r9d
        push 1
        pop r11
        jae objtool_LBB26_13
objtool_LBB26_1068:
        mov r10d, dword[r15 + r10]
        add r10, r11
        cmp r10, qword[rcx]
        ja objtool_LBB26_13
        cmp word[rbp - 56], 332
        jne objtool_LBB26_1072
        cmp r9w, 20
        jne objtool_LBB26_1072
        cmp r8d, -1
        je objtool_LBB26_1074
objtool_LBB26_1072:
        cmp r8d, dword[rbp - 48]
        jae objtool_LBB26_13
        mov byte[rdx + r8], al
objtool_LBB26_1074:
        add rdi, 10
        jmp objtool_LBB26_1050
objtool_LBB26_1075:
        inc qword[rbp - 72]
        jmp objtool_LBB26_1007
objtool_LBB26_1076:
        and dword[rbx + 64], 0
        push 1
        pop rcx
        xor eax, eax
objtool_LBB26_1077:
        cmp rcx, r14
        jae objtool_LBB26_1079
        movzx edx, word[r15 + rcx - 1]
        add rax, rdx
        add rcx, 2
        jmp objtool_LBB26_1077
objtool_LBB26_1079:
        test r14b, 1
        je objtool_LBB26_1562
        lea ecx, [r14 - 1]
        movzx ecx, byte[r15 + rcx]
        jmp objtool_LBB26_1561
objtool_LBB26_1081:
        mov rax, qword[rbp - 96]
        dec eax
        mov rcx, qword[rbp - 128]
        cmp byte[rcx + rax], 0
        jne objtool_LBB26_13
        jmp objtool_LBB26_905
objtool_LBB26_1082:
        mov qword[rbp - 64], rsi
        jmp objtool_LBB26_13
objtool_LBB26_1083:
        xor ebx, ebx
        mov rax, qword[rbp - 88]
        cmp rax, 20
        setne bl
        shl ebx, 16
        add ebx, -2
        lea ecx, [rax - 1]
        mov qword[rbp - 136], rcx
        mov rcx, qword[required]
        mov rdx, qword[sym_index]
        add eax, -2
        mov qword[rbp - 120], rax
        mov al, byte[all]
        mov byte[rbp - 152], al
        mov qword[rbp - 192], rdx
        lea rax, [rdx + 4]
        mov qword[rbp - 72], rcx
        inc rcx
        xor edx, edx
objtool_LBB26_1084:
        mov rsi, qword[rbp - 48]
        mov r9d, esi
        sub r9d, edx
        jbe objtool_LBB26_1201
        mov esi, edx
        mov rdi, qword[rbp - 88]
        imul esi, edi
        add rsi, qword[rbp - 112]
        cmp rdi, 20
        jne objtool_LBB26_1087
        mov r8d, dword[rsi + 12]
        jmp objtool_LBB26_1088
objtool_LBB26_1087:
        movzx r8d, word[rsi + 12]
objtool_LBB26_1088:
        mov rdi, qword[rbp - 136]
        movzx edi, byte[rsi + rdi]
        cmp r9d, edi
        jbe objtool_LBB26_13
        cmp r8d, r15d
        jb objtool_LBB26_1091
        cmp r8d, ebx
        jb objtool_LBB26_13
objtool_LBB26_1091:
        mov r9d, edx
        mov r10, qword[rbp - 72]
        cmp byte[r10 + r9], 2
        jne objtool_LBB26_1093
        mov r10, qword[rbp - 72]
        mov byte[r10 + r9], 0
objtool_LBB26_1093:
        lea r10, [rax + 4*r9]
        add r9, rcx
        mov r11d, edi
        xor r14d, r14d
objtool_LBB26_1094:
        cmp r11, r14
        je objtool_LBB26_1097
        cmp byte[r9 + r14], 0
        jne objtool_LBB26_13
        mov dword[r10 + 4*r14], -2
        inc r14
        jmp objtool_LBB26_1094
objtool_LBB26_1097:
        mov r9, qword[rbp - 120]
        cmp byte[rsi + r9], 105
        jne objtool_LBB26_1106
        test r8d, r8d
        jne objtool_LBB26_1106
        cmp dword[rsi + 8], 0
        jne objtool_LBB26_1106
        cmp edi, 1
        jne objtool_LBB26_13
        mov r8, qword[rbp - 88]
        mov r8d, dword[rsi + r8]
        cmp r8d, dword[rbp - 48]
        jae objtool_LBB26_13
        cmp r8d, edx
        je objtool_LBB26_13
        mov r9, qword[rbp - 88]
        mov esi, dword[rsi + r9 + 4]
        add esi, -5
        cmp esi, -4
        jb objtool_LBB26_13
        test byte[rbp - 152], 1
        jne objtool_LBB26_1106
        mov rsi, qword[rbp - 72]
        mov byte[rsi + r8], 1
objtool_LBB26_1106:
        add edx, edi
        inc edx
        jmp objtool_LBB26_1084
objtool_LBB26_1107:
        test ecx, ecx
        je objtool_LBB26_1115
        mov eax, dword[strtab]
        test rax, rax
        je objtool_LBB26_1110
        mov rcx, qword[sections]
        shl rax, 6
        test byte[rcx + rax + 8], 2
        jne objtool_LBB26_141
objtool_LBB26_1110:
        call load_addresses
        test eax, eax
        jne objtool_LBB26_1120
        jmp objtool_LBB26_141
objtool_LBB26_1111:
        mov eax, dword[rbp - 120]
        imul rax, rax, 48
        xor ecx, ecx
objtool_LBB26_1112:
        cmp rax, rcx
        je objtool_LBB26_1127
        lea rdx, [additions]
        cmp dword[rcx + rdx + 40], 0
        je objtool_LBB26_1146
        lea rdx, [additions]
        cmp dword[rcx + rdx + 32], 16
        adc dword[rbp - 64], 0
        add rcx, 48
        jmp objtool_LBB26_1112
objtool_LBB26_1115:
        cmp ax, 2
        jne objtool_LBB26_1120
        cmp word[hdr+56], 0
        jne objtool_LBB26_1118
        cmp qword[hdr+32], 0
        jne objtool_LBB26_141
objtool_LBB26_1118:
        call load_addresses
        test eax, eax
        je objtool_LBB26_141
        and qword[hdr+32], 0
        and dword[hdr+54], 0
objtool_LBB26_1120:
        cmp dword[linked_image], 0
        jne objtool_LBB26_1123
        cmp word[hdr+56], 0
        jne objtool_LBB26_141
        cmp qword[hdr+32], 0
        jne objtool_LBB26_141
objtool_LBB26_1123:
        mov eax, dword[shndx]
        mov ecx, dword[symtab]
        test rax, rax
        je objtool_LBB26_1147
        test ecx, ecx
        je objtool_LBB26_141
        mov rdx, qword[sections]
        shl rax, 6
        cmp dword[rdx + rax + 40], ecx
        jne objtool_LBB26_141
        mov ecx, dword[symcount]
        shl rcx, 2
        cmp qword[rdx + rax + 32], rcx
        jne objtool_LBB26_141
        jmp objtool_LBB26_1148
objtool_LBB26_1127:
        xor eax, eax
        mov qword[rbp - 72], rax
        push 1
        pop rax
        mov dword[rbp - 48], eax
        mov r14d, dword[rbp - 64]
        mov ebx, eax
objtool_LBB26_1128:
        cmp dword[rbp - 48], r15d
        ja objtool_LBB26_1243
        mov eax, dword[add_count]
        mov r13, qword[new_symbols]
        imul rax, rax, 48
        mov qword[rbp - 56], rax
        xor r12d, r12d
objtool_LBB26_1130:
        cmp qword[rbp - 56], r12
        je objtool_LBB26_1135
        lea rax, [additions]
        mov ecx, dword[rbp - 48]
        cmp dword[r12 + rax + 40], ecx
        jne objtool_LBB26_1134
        lea rax, [additions]
        mov rdi, qword[r12 + rax]
        call add_string
        test eax, eax
        js objtool_LBB26_690
        lea r10, [additions]
        mov esi, dword[r12 + r10 + 32]
        cmp esi, 16
        mov ecx, r14d
        sbb ecx, -1
        cmp esi, 16
        mov edx, ebx
        adc edx, 0
        cmp esi, 16
        mov edi, dword[r12 + r10 + 36]
        cmovae ebx, r14d
        cmp edi, 65280
        mov r8d, 65535
        cmovae edi, r8d
        mov r8, qword[rbp - 72]
        push 1
        pop r9
        cmovae r8d, r9d
        mov qword[rbp - 72], r8
        mov dword[r12 + r10 + 44], ebx
        imul r8, rbx, 24
        mov r9, qword[rbp - 96]
        sub eax, dword[r9]
        mov r9, qword[r12 + r10 + 24]
        mov dword[r13 + r8], eax
        mov byte[r13 + r8 + 4], sil
        test edi, edi
        mov eax, 65521
        cmove edi, eax
        mov byte[r13 + r8 + 5], 0
        mov word[r13 + r8 + 6], di
        mov qword[r13 + r8 + 8], r9
        and qword[r13 + r8 + 16], 0
        mov r14d, ecx
        mov ebx, edx
objtool_LBB26_1134:
        add r12, 48
        jmp objtool_LBB26_1130
objtool_LBB26_1135:
        cmp dword[rbp - 48], r15d
        je objtool_LBB26_1145
        mov r13d, dword[rbp - 48]
        mov rax, qword[rbp - 88]
        cmp dword[rax + 4*r13], 0
        je objtool_LBB26_1145
        lea rdi, [rbp - 592]
        mov r15d, dword[rbp - 48]
        mov esi, r15d
        call object_symbol
        mov rax, qword[sym_index]
        mov r12d, dword[rax + 4*r13]
        dec r12d
        mov al, byte[rbp - 588]
        and al, 15
        mov ecx, r12d
        shl cl, 4
        or cl, al
        mov byte[rbp - 588], cl
        mov edi, r15d
        call symbol_section
        test eax, eax
        je objtool_LBB26_1139
        mov rcx, qword[new_index]
        mov eax, eax
        mov eax, dword[rcx + 4*rax]
        cmp eax, 65280
        mov ecx, 65535
        cmovae eax, ecx
        mov rcx, qword[rbp - 72]
        push 1
        pop rdx
        cmovae ecx, edx
        mov qword[rbp - 72], rcx
        mov word[rbp - 586], ax
objtool_LBB26_1139:
        mov edi, dword[rbp - 48]
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB26_690
        mov r15d, dword[symcount]
        cmp byte[rax], 0
        je objtool_LBB26_1142
        mov rdi, rax
        call add_string
        jmp objtool_LBB26_1143
objtool_LBB26_1142:
        mov rax, qword[rbp - 96]
        mov eax, dword[rax]
objtool_LBB26_1143:
        test eax, eax
        js objtool_LBB26_690
        mov rcx, qword[rbp - 96]
        sub eax, dword[rcx]
        mov dword[rbp - 592], eax
        xor eax, eax
        xor ecx, ecx
        test r12d, r12d
        sete al
        mov edx, ebx
        cmovne edx, r14d
        setne cl
        add r14d, ecx
        add eax, ebx
        mov rcx, qword[new_symbols]
        imul rsi, rdx, 24
        mov rdi, qword[rbp - 576]
        mov qword[rcx + rsi + 16], rdi
        movdqu xmm0, dqword[rbp - 592]
        movdqu dqword[rcx + rsi], xmm0
        mov rcx, qword[sym_index]
        mov qword[rbp - 88], rcx
        mov dword[rcx + 4*r13], edx
        mov ebx, eax
objtool_LBB26_1145:
        inc dword[rbp - 48]
        jmp objtool_LBB26_1128
objtool_LBB26_1146:
        lea rax, [objtool_L_str_309]
        jmp objtool_LBB26_1004
objtool_LBB26_1147:
        test ecx, ecx
        je objtool_LBB26_1166
objtool_LBB26_1148:
        xor r14d, r14d
        lea rbx, [rbp - 264]
        xor r15d, r15d
objtool_LBB26_1149:
        mov eax, dword[symcount]
        cmp r15, rax
        jae objtool_LBB26_1166
        mov rdi, rbx
        mov esi, r15d
        call object_symbol
        mov eax, dword[shndx]
        test rax, rax
        je objtool_LBB26_1152
        mov rcx, qword[payload]
        mov rax, qword[rcx + 8*rax]
        mov ecx, r14d
        and ecx, -4
        mov eax, dword[rax + rcx]
        jmp objtool_LBB26_1153
objtool_LBB26_1152:
        xor eax, eax
objtool_LBB26_1153:
        mov ecx, dword[rbp - 264]
        mov rdx, qword[sections]
        mov esi, dword[strtab]
        shl rsi, 6
        cmp qword[rdx + rsi + 32], rcx
        jbe objtool_LBB26_141
        movzx ecx, word[rbp - 258]
        test r15, r15
        jne objtool_LBB26_1156
        test cx, cx
        jne objtool_LBB26_141
objtool_LBB26_1156:
        cmp ecx, 65535
        je objtool_LBB26_1161
        test eax, eax
        jne objtool_LBB26_141
        lea eax, [rcx + 13]
        cmp ax, -3
        ja objtool_LBB26_1163
        cmp cx, -257
        ja objtool_LBB26_141
        cmp dword[sec_count], ecx
        ja objtool_LBB26_1163
        jmp objtool_LBB26_141
objtool_LBB26_1161:
        cmp eax, 65280
        jb objtool_LBB26_141
        cmp eax, dword[sec_count]
        jae objtool_LBB26_141
objtool_LBB26_1163:
        inc r15
        add r14, 4
        jmp objtool_LBB26_1149
objtool_LBB26_1164:
        lea rax, [objtool_L_str_299]
        mov qword[rbp - 144], rax
objtool_LBB26_1165:
        mov rax, qword[rbp - 144]
        jmp objtool_LBB26_657
objtool_LBB26_1166:
        cmp dword[output_format], 1
        je objtool_LBB26_462
        push 1
        pop rbx
        mov r12d, dword[sec_count]
        mov r15d, 393228
objtool_LBB26_1168:
        mov eax, r12d
        mov r13, qword[sections]
        cmp rbx, rax
        jae objtool_LBB26_1482
        mov r14, rbx
        shl r14, 6
        cmp dword[r13 + r14 + 4], 17
        jne objtool_LBB26_1200
        mov eax, dword[symtab]
        test eax, eax
        je objtool_LBB26_141
        cmp dword[r13 + r14 + 40], eax
        jne objtool_LBB26_141
        mov esi, dword[r13 + r14 + 44]
        test esi, esi
        je objtool_LBB26_141
        cmp esi, dword[symcount]
        jae objtool_LBB26_141
        mov rax, qword[r13 + r14 + 32]
        cmp rax, 8
        jb objtool_LBB26_141
        shl r12d, 2
        cmp rax, r12
        ja objtool_LBB26_141
        and eax, 3
        jne objtool_LBB26_141
        cmp qword[r13 + r14 + 56], 4
        jne objtool_LBB26_141
        cmp qword[r13 + r14 + 48], 4
        jne objtool_LBB26_141
        test byte[r13 + r14 + 24], 3
        jne objtool_LBB26_141
        cmp qword[r13 + r14 + 8], 0
        jne objtool_LBB26_141
        mov rax, qword[payload]
        mov rax, qword[rax + 8*rbx]
        cmp dword[rax], 1
        ja objtool_LBB26_141
        lea r12, [r14 + r13]
        add r12, 44
        lea rdi, [rbp - 264]
        call object_symbol
        mov edi, dword[r12]
        call symbol_section
        mov sil, byte[rbp - 260]
        and sil, 15
        cmp sil, 4
        je objtool_LBB26_141
        mov r12d, dword[sec_count]
        mov edx, eax
        cmp rbx, rdx
        je objtool_LBB26_1186
        cmp eax, r12d
        jae objtool_LBB26_1186
        mov rcx, qword[sections]
        mov rdi, rdx
        shl rdi, 6
        cmp dword[rcx + rdi + 4], 17
        je objtool_LBB26_141
objtool_LBB26_1186:
        mov rcx, qword[payload]
        mov edi, dword[strtab]
        mov rdi, qword[rcx + 8*rdi]
        mov r8d, dword[rbp - 264]
        cmp byte[rdi + r8], 0
        jne objtool_LBB26_1191
        cmp sil, 3
        jne objtool_LBB26_141
        test eax, eax
        je objtool_LBB26_141
        cmp eax, r12d
        jae objtool_LBB26_141
        mov rax, qword[names]
        mov rax, qword[rax + 8*rdx]
        cmp byte[rax], 0
        je objtool_LBB26_141
objtool_LBB26_1191:
        lea rax, [r14 + r13]
        add rax, 32
        mov rax, qword[rax]
        mov rdx, qword[group_of]
        mov rsi, qword[sections]
        push 4
        pop rdi
objtool_LBB26_1192:
        mov edi, edi
        cmp rax, rdi
        jbe objtool_LBB26_1200
        mov r8, qword[rcx + 8*rbx]
        mov r8d, dword[r8 + rdi]
        cmp r8d, r12d
        jae objtool_LBB26_141
        cmp rbx, r8
        jae objtool_LBB26_141
        cmp dword[rdx + 4*r8], 0
        jne objtool_LBB26_141
        mov r9, r8
        shl r9, 6
        mov r9d, dword[rsi + r9 + 4]
        cmp r9d, 18
        ja objtool_LBB26_1198
        bt r15d, r9d
        jb objtool_LBB26_141
objtool_LBB26_1198:
        cmp r9d, 1879002115
        je objtool_LBB26_141
        mov dword[rdx + 4*r8], ebx
        add edi, 4
        jmp objtool_LBB26_1192
objtool_LBB26_1200:
        inc rbx
        jmp objtool_LBB26_1168
objtool_LBB26_1201:
        mov al, byte[debug]
        mov byte[rbp - 172], al
        mov al, byte[unused]
        mov cl, byte[locals]
        mov byte[rbp - 171], al
        or cl, al
        mov byte[rbp - 170], cl
        mov al, byte[temporary]
        mov byte[rbp - 169], al
        mov al, byte[keep_files]
        mov byte[rbp - 173], al
        xor eax, eax
        mov qword[rbp - 104], rax
        mov rax, qword[coff_index]
        mov qword[rbp - 600], rax
        xor eax, eax
        mov qword[rbp - 200], rax
objtool_LBB26_1202:
        mov rax, qword[rbp - 104]
        cmp eax, dword[rbp - 48]
        jae objtool_LBB26_1445
        mov r13, qword[rbp - 104]
        mov rax, qword[rbp - 88]
        imul r13d, eax
        add r13, qword[rbp - 112]
        cmp rax, 20
        jne objtool_LBB26_1205
        mov eax, dword[r13 + 12]
        jmp objtool_LBB26_1206
objtool_LBB26_1205:
        movzx eax, word[r13 + 12]
objtool_LBB26_1206:
        mov dword[rbp - 144], eax
        mov rax, qword[rbp - 120]
        movzx eax, byte[r13 + rax]
        mov dword[rbp - 160], eax
        mov rax, qword[rbp - 136]
        movzx eax, byte[r13 + rax]
        mov qword[rbp - 184], rax
        mov rdi, r13
        mov rsi, qword[rbp - 128]
        mov rdx, qword[rbp - 96]
        lea rcx, [rbp - 592]
        call coff_symbol
        mov qword[rbp - 224], rax
        test rax, rax
        je objtool_LBB26_13
        mov rdi, qword[rbp - 224]
        call output_name
        test rax, rax
        je objtool_LBB26_13
        mov r14, rax
        mov al, 1
        mov dword[rbp - 216], eax
        test byte[rbp - 152], 1
        jne objtool_LBB26_1220
        test byte[rbp - 172], 1
        je objtool_LBB26_1212
        cmp dword[rbp - 160], 103
        je objtool_LBB26_1220
        cmp dword[rbp - 144], ebx
        je objtool_LBB26_1220
objtool_LBB26_1212:
        cmp dword[rbp - 160], 2
        je objtool_LBB26_1217
        cmp dword[rbp - 160], 105
        je objtool_LBB26_1217
        test byte[rbp - 170], 1
        jne objtool_LBB26_1220
        test byte[rbp - 169], 1
        je objtool_LBB26_1217
        mov rdi, r14
        lea rsi, [objtool_L_str_300]
        call starts
        test eax, eax
        jne objtool_LBB26_1220
objtool_LBB26_1217:
        cmp dword[rbp - 144], 0
        sete al
        and al, byte[rbp - 171]
        cmp al, 1
        jne objtool_LBB26_1219
        cmp dword[r13 + 8], 0
        sete al
        mov dword[rbp - 216], eax
        jmp objtool_LBB26_1220
objtool_LBB26_1219:
        mov dword[rbp - 216], 0
objtool_LBB26_1220:
        mov ecx, dword[rbp - 104]
        mov rax, qword[rbp - 72]
        mov qword[rbp - 232], rcx
        mov al, byte[rax + rcx]
        mov byte[rbp - 208], al
        test al, al
        sete byte[rbp - 240]
        push 4
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        setne r12b
        je objtool_LBB26_1222
        cmp byte[rbp - 208], 0
        jne objtool_LBB26_13
objtool_LBB26_1222:
        cmp dword[rbp - 160], 103
        sete al
        test byte[rbp - 173], al
        jne objtool_LBB26_1224
        push 5
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        je objtool_LBB26_1242
objtool_LBB26_1224:
        xor eax, eax
objtool_LBB26_1225:
        cmp dword[rbp - 144], 0
        je objtool_LBB26_1228
        cmp dword[rbp - 144], r15d
        jae objtool_LBB26_1228
        mov ecx, dword[rbp - 144]
        mov rdx, qword[rbp - 600]
        cmp dword[rdx + 4*rcx], 0
        je objtool_LBB26_1229
objtool_LBB26_1228:
        test eax, eax
        je objtool_LBB26_1230
objtool_LBB26_1229:
        cmp byte[rbp - 208], 0
        je objtool_LBB26_1241
        jmp objtool_LBB26_13
objtool_LBB26_1230:
        mov rdi, qword[rbp - 224]
        call reserve_name
        test eax, eax
        je objtool_LBB26_13
        cmp dword[rbp - 184], 0
        je objtool_LBB26_1240
        cmp byte[rbp - 160], 103
        je objtool_LBB26_1240
        cmp dword[rbp - 144], r15d
        jae objtool_LBB26_1237
        cmp dword[rbp - 144], 0
        je objtool_LBB26_1237
        cmp byte[rbp - 160], 3
        jne objtool_LBB26_1237
        cmp byte[rbp - 184], 1
        je objtool_LBB26_1240
objtool_LBB26_1237:
        cmp dword[rbp - 144], 0
        jne objtool_LBB26_13
        cmp byte[rbp - 160], 105
        jne objtool_LBB26_13
        cmp dword[r13 + 8], 0
        jne objtool_LBB26_13
objtool_LBB26_1240:
        mov rax, qword[rbp - 200]
        mov rcx, qword[rbp - 192]
        mov rdx, qword[rbp - 232]
        mov dword[rcx + 4*rdx], eax
        mov rcx, qword[rbp - 184]
        add eax, ecx
        inc eax
        mov qword[rbp - 200], rax
objtool_LBB26_1241:
        mov rax, qword[rbp - 104]
        mov rcx, qword[rbp - 184]
        add eax, ecx
        inc eax
        mov qword[rbp - 104], rax
        jmp objtool_LBB26_1202
objtool_LBB26_1242:
        mov al, byte[rbp - 240]
        and al, byte[rbp - 216]
        or r12b, al
        movzx eax, r12b
        jmp objtool_LBB26_1225
objtool_LBB26_1243:
        mov eax, dword[used]
        mov rcx, qword[rbp - 96]
        sub rax, qword[rcx]
        mov rdx, qword[rbp - 80]
        mov rcx, qword[rbp - 112]
        mov qword[rdx + rcx + 32], rax
        xor eax, eax
        cmp dword[elf32], 0
        sete al
        lea eax, [8*rax + 16]
        imul eax, r14d
        mov rcx, qword[rbp - 104]
        shl rcx, 6
        mov qword[rdx + rcx + 32], rax
        mov eax, dword[rbp - 64]
        mov dword[rdx + rcx + 44], eax
        cmp dword[rbp - 72], 0
        je objtool_LBB26_1247
        mov eax, dword[shndx]
        test rax, rax
        je objtool_LBB26_690
        mov rcx, qword[rbp - 136]
        cmp ecx, dword[sec_count]
        jae objtool_LBB26_690
        mov rcx, qword[new_index]
        mov rdx, qword[rbp - 136]
        mov dword[rcx + 4*rax], edx
        mov eax, edx
        inc edx
        mov rsi, qword[new_sections]
        shl rax, 6
        mov edi, r14d
        shl rdi, 2
        mov r8d, dword[symtab]
        mov ecx, dword[rcx + 4*r8]
        mov r8, 77309411328
        mov qword[rsi + rax], r8
        pxor xmm0, xmm0
        movdqu dqword[rsi + rax + 8], xmm0
        and qword[rsi + rax + 24], 0
        mov qword[rsi + rax + 32], rdi
        mov dword[rsi + rax + 40], ecx
        and dword[rsi + rax + 44], 0
        push 4
        pop rcx
        mov qword[rsi + rax + 48], rcx
        mov qword[rsi + rax + 56], rcx
        mov eax, edx
        mov qword[rbp - 136], rax
objtool_LBB26_1247:
        mov eax, dword[debug_mode]
        mov dword[rbp - 128], eax
        cmp eax, 2
        jl objtool_LBB26_1318
        cmp dword[elf32], 0
        push 24
        pop rax
        mov rcx, rax
        push 12
        pop rax
        cmovne ecx, eax
        cmp dword[rbp - 128], 3
        cmove ecx, eax
        mov rax, rcx
        mov qword[rbp - 112], rcx
        lea eax, [rcx + 8]
        mov qword[rbp - 88], rax
        push 1
        pop r14
        mov dword[rbp - 80], 0
objtool_LBB26_1249:
        mov eax, dword[original_count]
        cmp r14, rax
        jae objtool_LBB26_1318
        mov rax, qword[new_index]
        mov ebx, dword[rax + 4*r14]
        test rbx, rbx
        je objtool_LBB26_1310
        mov r12, qword[new_sections]
        shl rbx, 6
        cmp dword[r12 + rbx + 4], 1
        jne objtool_LBB26_1310
        test byte[r12 + rbx + 8], 2
        jne objtool_LBB26_1310
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r14]
        lea rsi, [objtool_L_str_274]
        call starts
        test eax, eax
        je objtool_LBB26_1310
        mov rax, qword[rbp - 88]
        cmp qword[r12 + rbx + 32], rax
        jbe objtool_LBB26_1310
        mov rax, qword[pack_debug_sections.packed]
        mov qword[rbp - 120], rax
        test rax, rax
        jne objtool_LBB26_1257
        mov edi, 67108864
        call workspace
        mov qword[pack_debug_sections.packed], rax
        mov qword[rbp - 120], rax
        test rax, rax
        je objtool_LBB26_690
objtool_LBB26_1257:
        mov r15d, 67108864
        sub r15d, dword[rbp - 80]
        cmp r15d, dword[rbp - 88]
        jb objtool_LBB26_690
        lea rdx, [r12 + rbx]
        add rdx, 32
        mov ecx, dword[rbp - 80]
        mov rax, qword[rbp - 120]
        mov qword[rbp - 144], rcx
        add rax, rcx
        mov qword[rbp - 96], rax
        mov qword[rbp - 104], rdx
        mov rax, qword[rdx]
        mov qword[rbp - 72], rax
        lea rdi, [rbp - 592]
        mov esi, r14d
        call elf_section
        mov r13, qword[rbp - 584]
        bt r13d, 11
        jb objtool_LBB26_1260
        mov rcx, qword[payload]
        mov eax, dword[shstrings]
        mov edi, dword[rbp - 592]
        mov qword[rbp - 48], rcx
        add rdi, qword[rcx + 8*rax]
        lea rsi, [objtool_L_str_273]
        call starts
        test eax, eax
        je objtool_LBB26_1273
objtool_LBB26_1260:
        cmp dword[elf32], 0
        mov rax, qword[rbp - 560]
        push 12
        pop rsi
        mov rcx, rsi
        push 24
        pop rdx
        cmove rcx, rdx
        test r13w, 2048
        cmove rcx, rsi
        sub rax, rcx
        jb objtool_LBB26_690
        mov r13, qword[payload]
        mov rsi, qword[source_bytes]
        add rsi, qword[rbp - 568]
        cmp qword[r13 + 8*r14], rsi
        je objtool_LBB26_690
        mov rdx, qword[rbp - 112]
        add edx, eax
        mov qword[rbp - 48], rdx
        cmp edx, dword[rbp - 72]
        ja objtool_LBB26_1310
        sub r15d, dword[rbp - 112]
        cmp r15d, eax
        jb objtool_LBB26_690
        mov rdx, qword[rbp - 112]
        mov rdi, qword[rbp - 96]
        add rdi, rdx
        add rsi, rcx
        mov edx, eax
        call memcpy
objtool_LBB26_1265:
        mov rax, qword[rbp - 48]
        add dword[rbp - 80], eax
        mov eax, eax
        mov rcx, qword[rbp - 104]
        mov qword[rcx], rax
        mov rax, qword[rbp - 96]
        mov qword[r13 + 8*r14], rax
        cmp dword[rbp - 128], 3
        jne objtool_LBB26_1269
        mov rdi, qword[rbp - 96]
        lea rsi, [objtool_L_str_312]
        push 4
        pop rdx
        call memcpy
        mov eax, dword[rbp - 72]
        mov rcx, qword[rbp - 120]
        mov rdx, qword[rbp - 144]
        add rdx, rcx
        add rdx, 11
        xor ecx, ecx
objtool_LBB26_1267:
        cmp rcx, 64
        je objtool_LBB26_1271
        mov rsi, rax
        shr rsi, cl
        mov byte[rdx], sil
        dec rdx
        add rcx, 8
        jmp objtool_LBB26_1267
objtool_LBB26_1269:
        mov rax, qword[rbp - 96]
        mov dword[rax], 1
        cmp dword[elf32], 0
        je objtool_LBB26_1307
        mov rdx, qword[rbp - 96]
        mov rax, qword[rbp - 72]
        mov dword[rdx + 4], eax
        mov rax, qword[r12 + rbx + 48]
        mov byte[rdx + 8], al
        mov byte[rdx + 9], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rdx + 10], cl
        shr rax, 24
        push 11
        pop rcx
        push 4
        jmp objtool_LBB26_1308
objtool_LBB26_1271:
        mov rbx, qword[names]
        mov rdi, qword[rbx + 8*r14]
        call length
        lea r15d, [rax + 2]
        mov ecx, 67108864
        sub ecx, dword[rbp - 80]
        cmp r15d, ecx
        ja objtool_LBB26_690
        mov rcx, qword[pack_debug_sections.packed]
        mov r13d, dword[rbp - 80]
        mov edx, r13d
        lea r12, [rcx + rdx]
        lea rdi, [rcx + rdx]
        add rdi, 2
        mov word[rdi - 2], 31278
        mov rsi, qword[rbx + 8*r14]
        inc rsi
        mov edx, eax
        call memcpy
        mov qword[rbx + 8*r14], r12
        add r13d, r15d
        mov dword[rbp - 80], r13d
        jmp objtool_LBB26_1310
objtool_LBB26_1273:
        mov rax, qword[rbp - 72]
        dec eax
        cmp eax, r15d
        cmovb r15d, eax
        sub r15d, dword[rbp - 112]
        cmp r15d, 8
        jb objtool_LBB26_1310
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 96]
        add rax, rcx
        mov qword[rbp - 160], rax
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 8*r14]
        mov qword[rbp - 56], rax
        mov eax, 16384
        mov rcx, qword[rbp - 72]
        cmp ecx, eax
        cmovb eax, ecx
        mov ecx, 256
objtool_LBB26_1275:
        mov edx, ecx
        lea ecx, [rdx + rdx]
        mov qword[rbp - 64], rdx
        cmp edx, eax
        jb objtool_LBB26_1275
        mov eax, dword[rbp - 64]
        shl rax, 2
        xor ecx, ecx
objtool_LBB26_1277:
        cmp rax, rcx
        je objtool_LBB26_1279
        lea rdx, [encode_zlib.latest]
        mov byte[rcx + rdx], 0
        inc rcx
        jmp objtool_LBB26_1277
objtool_LBB26_1279:
        mov rcx, qword[rbp - 160]
        mov word[rcx], 376
        lea rax, [rcx + 2]
        mov qword[rbp - 328], rax
        mov eax, r15d
        add rax, rcx
        add rax, -4
        mov qword[rbp - 320], rax
        and qword[rbp - 312], 0
        lea rdi, [rbp - 328]
        push 3
        pop rdx
        mov esi, edx
        call send_bits
        test eax, eax
        je objtool_LBB26_1310
        mov rax, qword[rbp - 64]
        dec eax
        mov qword[rbp - 64], rax
        xor eax, eax
        mov qword[rbp - 48], rax
objtool_LBB26_1281:
        mov rcx, qword[rbp - 72]
        sub ecx, dword[rbp - 48]
        jbe objtool_LBB26_1311
        mov eax, dword[rbp - 48]
        cmp ecx, 2
        jbe objtool_LBB26_1288
        mov rsi, qword[rbp - 48]
        lea r15d, [rsi + 1]
        mov rdi, qword[rbp - 56]
        movzx edx, word[rdi + rax]
        add esi, 2
        movzx esi, byte[rdi + rsi]
        shl esi, 16
        or esi, edx
        imul esi, esi, -1640531535
        shr esi, 8
        and esi, dword[rbp - 64]
        lea rdi, [encode_zlib.latest]
        mov edx, dword[rdi + 4*rsi]
        mov dword[rdi + 4*rsi], r15d
        test edx, edx
        je objtool_LBB26_1289
        mov esi, r15d
        sub esi, edx
        mov dword[rbp - 152], esi
        cmp esi, 32768
        ja objtool_LBB26_1289
        mov esi, 258
        cmp ecx, esi
        cmovae ecx, esi
        mov rsi, rcx
        push -1
        pop rdi
        mov r13d, edi
objtool_LBB26_1286:
        sub rsi, 1
        jb objtool_LBB26_1291
        mov rdi, qword[rbp - 48]
        add edi, r13d
        inc edi
        mov r9, qword[rbp - 56]
        mov dil, byte[r9 + rdi]
        lea r8d, [rdx + r13]
        inc r13d
        cmp dil, byte[r9 + r8]
        je objtool_LBB26_1286
        jmp objtool_LBB26_1292
objtool_LBB26_1288:
        mov rcx, qword[rbp - 48]
        inc ecx
        mov r15d, ecx
objtool_LBB26_1289:
        mov rcx, qword[rbp - 56]
        movzx esi, byte[rcx + rax]
        lea rdi, [rbp - 328]
        call send_literal
        mov ecx, r15d
        mov qword[rbp - 48], rcx
objtool_LBB26_1290:
        test eax, eax
        jne objtool_LBB26_1281
        jmp objtool_LBB26_1310
objtool_LBB26_1291:
        mov r13d, ecx
objtool_LBB26_1292:
        cmp r13d, 3
        jb objtool_LBB26_1289
        xor eax, eax
objtool_LBB26_1294:
        cmp rax, 28
        je objtool_LBB26_1297
        lea rdx, [rax + 1]
        lea rcx, [send_match.lengths]
        cmp word[rcx + 2*rax + 2], r13w
        mov rax, rdx
        mov qword[rbp - 168], rdx
        jbe objtool_LBB26_1294
        mov rax, qword[rbp - 168]
        dec eax
        jmp objtool_LBB26_1298
objtool_LBB26_1297:
        push 28
        pop rax
objtool_LBB26_1298:
        mov qword[rbp - 168], rax
        xor r15d, r15d
objtool_LBB26_1299:
        cmp r15, 29
        je objtool_LBB26_1302
        lea rax, [send_match.distances]
        movzx eax, word[rax + 2*r15 + 2]
        inc r15
        cmp dword[rbp - 152], eax
        jae objtool_LBB26_1299
        dec r15d
        jmp objtool_LBB26_1303
objtool_LBB26_1302:
        push 29
        pop rax
        mov r15d, eax
objtool_LBB26_1303:
        mov rax, qword[rbp - 168]
        lea esi, [rax + 257]
        lea rdi, [rbp - 328]
        call send_literal
        test eax, eax
        je objtool_LBB26_1310
        mov rdi, qword[rbp - 168]
        mov eax, edi
        lea rcx, [send_match.lengths]
        movzx eax, word[rcx + 2*rax]
        mov esi, r13d
        sub esi, eax
        mov edx, edi
        shr edx, 2
        dec edx
        cmp edi, 28
        mov eax, 0
        cmove edx, eax
        cmp edi, 8
        cmovb edx, eax
        lea rdi, [rbp - 328]
        call send_bits
        test eax, eax
        je objtool_LBB26_1310
        lea rdi, [rbp - 328]
        mov esi, r15d
        push 5
        pop rdx
        call send_code
        test eax, eax
        je objtool_LBB26_1310
        mov eax, r15d
        lea rcx, [send_match.distances]
        movzx eax, word[rcx + 2*rax]
        mov esi, dword[rbp - 152]
        sub esi, eax
        mov edx, r15d
        shr edx, 1
        dec edx
        cmp r15d, 4
        mov eax, 0
        cmovb edx, eax
        lea rdi, [rbp - 328]
        call send_bits
        test eax, eax
        cmove r13d, eax
        add r13d, dword[rbp - 48]
        mov qword[rbp - 48], r13
        jmp objtool_LBB26_1290
objtool_LBB26_1307:
        mov rdx, qword[rbp - 96]
        and dword[rdx + 4], 0
        mov rcx, qword[rbp - 72]
        mov byte[rdx + 8], cl
        mov byte[rdx + 9], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rdx + 10], al
        shr ecx, 24
        mov byte[rdx + 11], cl
        and dword[rdx + 12], 0
        mov eax, dword[r12 + rbx + 48]
        mov dword[rdx + 16], eax
        mov rax, qword[r12 + rbx + 48]
        mov rcx, rax
        shr rcx, 32
        mov byte[rdx + 20], cl
        mov rcx, rax
        shr rcx, 40
        mov byte[rdx + 21], cl
        mov rcx, rax
        shr rcx, 48
        mov byte[rdx + 22], cl
        shr rax, 56
        push 23
        pop rcx
        push 8
objtool_LBB26_1308:
        pop rdx
        lea rsi, [r12 + rbx]
        add rsi, 8
        mov rdi, qword[rbp - 96]
        mov byte[rdi + rcx], al
        or byte[rsi + 1], 8
        mov qword[rsi + 40], rdx
objtool_LBB26_1310:
        inc r14
        jmp objtool_LBB26_1249
objtool_LBB26_1311:
        lea rdi, [rbp - 328]
        mov esi, 256
        call send_literal
        test eax, eax
        je objtool_LBB26_1310
        xor edx, edx
        sub edx, dword[rbp - 308]
        and edx, 7
        lea rdi, [rbp - 328]
        xor esi, esi
        call send_bits
        test eax, eax
        je objtool_LBB26_1310
        mov esi, dword[rbp - 72]
        xor ecx, ecx
        push 1
        pop rax
        xor edx, edx
objtool_LBB26_1314:
        cmp rsi, rcx
        je objtool_LBB26_1316
        mov rdi, qword[rbp - 56]
        movzx edi, byte[rdi + rcx]
        add eax, edi
        mov r8d, -65521
        lea edi, [rax + r8]
        mov r9d, 65521
        cmp eax, r9d
        cmovb edi, eax
        add edx, edi
        add r8d, edx
        cmp edx, r9d
        cmovb r8d, edx
        inc rcx
        mov eax, edi
        mov edx, r8d
        jmp objtool_LBB26_1314
objtool_LBB26_1316:
        mov rcx, qword[rbp - 328]
        mov byte[rcx], dh
        mov byte[rcx + 1], dl
        mov byte[rcx + 2], ah
        mov byte[rcx + 3], al
        sub ecx, dword[rbp - 160]
        add ecx, 4
        je objtool_LBB26_1310
        mov r13, qword[payload]
        add ecx, dword[rbp - 112]
        mov qword[rbp - 48], rcx
        jmp objtool_LBB26_1265
objtool_LBB26_1318:
        cmp dword[stride], 0
        je objtool_LBB26_1323
        cmp dword[input_format], 1
        je objtool_LBB26_1323
        mov rax, qword[new_index]
        mov ecx, dword[symtab]
        mov ecx, dword[rax + 4*rcx]
        mov rdx, qword[new_sections]
        mov qword[rbp - 72], rdx
        test rcx, rcx
        je objtool_LBB26_1324
        shl rcx, 6
        xor edx, edx
        cmp dword[elf32], 0
        sete dl
        lea rdx, [8*rdx + 16]
        mov rsi, qword[rbp - 72]
        cmp qword[rsi + rcx + 32], rdx
        jbe objtool_LBB26_1324
        lea rax, [objtool_L_str_301]
objtool_LBB26_902:
        mov qword[transform_error], rax
        jmp objtool_LBB26_690
objtool_LBB26_1323:
        mov rax, qword[new_sections]
        mov qword[rbp - 72], rax
        mov rax, qword[new_index]
objtool_LBB26_1324:
        mov ecx, dword[shstrings]
        mov ebx, dword[rax + 4*rcx]
        cmp ecx, dword[strtab]
        jne objtool_LBB26_1326
        mov ecx, dword[symtab]
        cmp dword[rax + 4*rcx], 0
        jne objtool_LBB26_1327
objtool_LBB26_1326:
        mov eax, dword[used]
        mov rcx, rbx
        shl rcx, 6
        mov rdx, qword[rbp - 72]
        mov qword[rdx + rcx + 24], rax
        lea rdi, [objtool_L_str_264]
        call add_string
        test eax, eax
        js objtool_LBB26_690
objtool_LBB26_1327:
        shl rbx, 6
        mov rax, qword[rbp - 72]
        mov qword[rbp - 128], rbx
        add rax, rbx
        add rax, 24
        mov qword[rbp - 88], rax
        push 1
        pop rbx
        mov eax, dword[sec_count]
        mov dword[rbp - 80], eax
objtool_LBB26_1328:
        mov eax, dword[rbp - 80]
        cmp rbx, rax
        jae objtool_LBB26_1358
        mov rax, qword[new_index]
        mov eax, dword[rax + 4*rbx]
        mov qword[rbp - 48], rax
        test rax, rax
        je objtool_LBB26_1351
        mov r13, qword[sections]
        mov rax, rbx
        shl rax, 6
        mov ecx, dword[r13 + rax + 4]
        mov r14d, ecx
        cmp ecx, 9
        je objtool_LBB26_1332
        cmp r14d, 4
        jne objtool_LBB26_1335
objtool_LBB26_1332:
        cmp dword[linked_image], 0
        je objtool_LBB26_1334
        test byte[r13 + rax + 8], 2
        mov r15d, ebx
        jne objtool_LBB26_1336
objtool_LBB26_1334:
        mov r15d, dword[r13 + rax + 44]
        jmp objtool_LBB26_1336
objtool_LBB26_1335:
        mov r15d, ebx
objtool_LBB26_1336:
        mov edi, r15d
        call prefix_for
        mov r12, rax
        mov eax, r15d
        cmp rbx, rax
        jne objtool_LBB26_1338
objtool_LBB26_1337:
        mov r13, qword[names]
        mov rsi, qword[r13 + 8*rbx]
        mov rdi, r12
        call add_prefixed
        mov dword[rbp - 56], eax
        jmp objtool_LBB26_1347
objtool_LBB26_1338:
        mov r15, rax
        test r12, r12
        je objtool_LBB26_1340
        cmp byte[r12], 0
        jne objtool_LBB26_1345
objtool_LBB26_1340:
        cmp dword[debug_mode], 0
        je objtool_LBB26_1343
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r15]
        lea rsi, [objtool_L_str_273]
        call starts
        test eax, eax
        jne objtool_LBB26_1345
        mov rax, qword[payload]
        mov ecx, dword[shstrings]
        mov rcx, qword[rax + 8*rcx]
        mov rax, r15
        shl rax, 6
        mov r13d, dword[r13 + rax]
        mov qword[rbp - 56], rcx
        lea rdi, [rcx + r13]
        lea rsi, [objtool_L_str_273]
        call starts
        test eax, eax
        jne objtool_LBB26_1345
        jmp objtool_LBB26_1344
objtool_LBB26_1343:
        mov rax, qword[payload]
        mov ecx, dword[shstrings]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 56], rax
        mov rax, r15
        shl rax, 6
        mov r13d, dword[r13 + rax]
objtool_LBB26_1344:
        add r13, qword[rbp - 56]
        push 2
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        je objtool_LBB26_1337
objtool_LBB26_1345:
        xor r13d, r13d
        cmp r14d, 9
        sete r13b
        xor r13, 5
        mov rdi, r13
        push 1
        pop rsi
        call reserve
        mov dword[rbp - 56], eax
        test eax, eax
        js objtool_LBB26_690
        mov eax, dword[sec_count]
        mov dword[rbp - 80], eax
        mov edi, dword[rbp - 56]
        add rdi, qword[result_bytes]
        lea rsi, [objtool_L_str_304]
        mov rdx, r13
        call memcpy
        mov r13, qword[names]
        mov rsi, qword[r13 + 8*r15]
        mov rdi, r12
        call add_prefixed
objtool_LBB26_1347:
        test eax, eax
        js objtool_LBB26_690
        mov eax, dword[original_count]
        cmp rbx, rax
        jae objtool_LBB26_1352
        mov rax, qword[new_sections]
        mov qword[rbp - 64], rax
objtool_LBB26_1350:
        mov rax, qword[rbp - 88]
        mov ecx, dword[rbp - 56]
        sub ecx, dword[rax]
        mov rax, qword[rbp - 48]
        shl rax, 6
        mov rdx, qword[rbp - 64]
        mov dword[rdx + rax], ecx
objtool_LBB26_1351:
        inc rbx
        jmp objtool_LBB26_1328
objtool_LBB26_1352:
        mov eax, dword[shndx]
        cmp rbx, rax
        je objtool_LBB26_1355
        mov rcx, qword[new_index]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB26_1355
        mov rdi, qword[r13 + 8*rbx]
        mov rsi, qword[r13 + 8*rax]
        call same
        test eax, eax
        jne objtool_LBB26_690
objtool_LBB26_1355:
        mov r14, qword[result_bytes]
        mov rax, qword[new_sections]
        mov qword[rbp - 64], rax
        lea r15, [rax + 64]
        xor r12d, r12d
objtool_LBB26_1356:
        inc r12
        cmp r12, qword[rbp - 48]
        jae objtool_LBB26_1350
        mov rdi, qword[r13 + 8*rbx]
        mov rax, qword[rbp - 88]
        mov rax, qword[rax]
        add rax, r14
        mov esi, dword[r15]
        add r15, 64
        add rsi, rax
        call same
        test eax, eax
        je objtool_LBB26_1356
        jmp objtool_LBB26_690
objtool_LBB26_1358:
        mov eax, dword[used]
        mov rcx, qword[rbp - 88]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 128]
        mov qword[rcx + rdx + 32], rax
        push 1
        pop r13
objtool_LBB26_1359:
        mov eax, dword[rbp - 80]
        cmp r13, rax
        jae objtool_LBB26_1431
        mov rax, qword[new_index]
        mov ebx, dword[rax + 4*r13]
        test rbx, rbx
        je objtool_LBB26_1404
        mov eax, dword[strtab]
        cmp r13, rax
        je objtool_LBB26_1404
        mov eax, dword[shstrings]
        cmp r13, rax
        je objtool_LBB26_1404
        mov r14, qword[new_sections]
        cmp dword[linked_image], 0
        je objtool_LBB26_1365
        mov rax, rbx
        shl rax, 6
        test byte[r14 + rax + 8], 2
        jne objtool_LBB26_1404
objtool_LBB26_1365:
        shl rbx, 6
        mov eax, dword[r14 + rbx + 4]
        cmp eax, 8
        je objtool_LBB26_1368
        mov edi, 0
        cmp eax, 1879002115
        je objtool_LBB26_1369
        mov rdi, qword[r14 + rbx + 32]
        jmp objtool_LBB26_1369
objtool_LBB26_1368:
        xor edi, edi
objtool_LBB26_1369:
        mov rsi, qword[r14 + rbx + 48]
        call reserve
        test eax, eax
        js objtool_LBB26_690
        mov r15d, eax
        mov r12d, eax
        mov qword[r14 + rbx + 24], r12
        add r12, qword[result_bytes]
        mov eax, dword[symtab]
        cmp r13, rax
        jne objtool_LBB26_1376
        cmp dword[elf32], 0
        je objtool_LBB26_1402
        lea rax, [r14 + rbx]
        add rax, 32
        xor edx, edx
        mov rcx, qword[new_symbols]
objtool_LBB26_1373:
        mov edx, edx
        mov rsi, qword[rax]
        shr rsi, 4
        cmp rsi, rdx
        jbe objtool_LBB26_1404
        imul r8, rdx, 24
        mov rsi, qword[rcx + r8 + 8]
        mov rdi, qword[rcx + r8 + 16]
        mov r9, rdi
        or r9, rsi
        shr r9, 32
        jne objtool_LBB26_690
        mov r9, rdx
        shl r9, 4
        mov r10d, dword[rcx + r8]
        mov r8d, dword[rcx + r8 + 4]
        mov dword[r12 + r9], r10d
        mov dword[r12 + r9 + 4], esi
        mov dword[r12 + r9 + 8], edi
        mov dword[r12 + r9 + 12], r8d
        inc edx
        jmp objtool_LBB26_1373
objtool_LBB26_1376:
        mov eax, dword[shndx]
        cmp r13, rax
        jne objtool_LBB26_1380
        mov rax, qword[r14 + rbx + 32]
        xor ecx, ecx
objtool_LBB26_1378:
        cmp rax, rcx
        je objtool_LBB26_1391
        mov byte[r12 + rcx], 0
        inc rcx
        jmp objtool_LBB26_1378
objtool_LBB26_1380:
        lea rax, [r14 + rbx]
        add rax, 4
        mov eax, dword[rax]
        cmp eax, 4
        je objtool_LBB26_1384
        cmp eax, 1879002115
        je objtool_LBB26_1405
        cmp eax, 17
        je objtool_LBB26_1412
        cmp eax, 9
        jne objtool_LBB26_1418
objtool_LBB26_1384:
        mov rax, qword[payload]
        mov rsi, qword[rax + 8*r13]
        add rbx, r14
        add rbx, 32
        mov rdx, qword[rbx]
        mov rdi, r12
        call memcpy
        xor r15d, r15d
objtool_LBB26_1385:
        mov r15d, r15d
        mov rax, qword[rbx]
        xor edx, edx
        div qword[rbx + 24]
        cmp rax, r15
        jbe objtool_LBB26_1404
        lea rdi, [rbp - 592]
        mov esi, r13d
        mov edx, r15d
        call elf_reloc
        mov rax, qword[sym_index]
        mov rsi, qword[rbp - 584]
        mov rcx, rsi
        shr rcx, 32
        mov ecx, dword[rax + 4*rcx]
        mov rax, qword[rbx + 24]
        imul rax, r15
        add rax, r12
        cmp dword[elf32], 0
        je objtool_LBB26_1388
        mov edx, ecx
        shl ecx, 8
        mov byte[rax + 4], sil
        push 5
        pop r8
        push 6
        pop rsi
        push 7
        jmp objtool_LBB26_1389
objtool_LBB26_1388:
        mov byte[rax + 12], cl
        mov edx, ecx
        shr edx, 8
        push 13
        pop r8
        push 14
        pop rsi
        push 15
objtool_LBB26_1389:
        pop rdi
        mov byte[rax + r8], dl
        mov edx, ecx
        shr edx, 16
        mov byte[rax + rsi], dl
        shr ecx, 24
        mov byte[rax + rdi], cl
        inc r15d
        jmp objtool_LBB26_1385
objtool_LBB26_1391:
        mov eax, dword[symcount]
        push 1
        pop r15
objtool_LBB26_1392:
        mov ecx, eax
        cmp r15, rcx
        jae objtool_LBB26_1397
        mov rcx, qword[sym_index]
        mov ebx, dword[rcx + 4*r15]
        test rbx, rbx
        je objtool_LBB26_1396
        mov rcx, qword[new_symbols]
        imul rdx, rbx, 24
        cmp word[rcx + rdx + 6], -1
        jne objtool_LBB26_1396
        shl ebx, 2
        mov r14, qword[new_index]
        mov edi, r15d
        call symbol_section
        mov eax, eax
        mov eax, dword[r14 + 4*rax]
        mov dword[r12 + rbx], eax
        mov eax, dword[symcount]
objtool_LBB26_1396:
        inc r15
        jmp objtool_LBB26_1392
objtool_LBB26_1397:
        mov eax, dword[add_count]
        imul rax, rax, 48
        xor ecx, ecx
objtool_LBB26_1398:
        cmp rax, rcx
        je objtool_LBB26_1404
        lea rdx, [additions]
        mov edx, dword[rcx + rdx + 36]
        cmp edx, 65280
        jb objtool_LBB26_1401
        lea rsi, [additions]
        mov esi, dword[rcx + rsi + 44]
        shl esi, 2
        mov dword[r12 + rsi], edx
objtool_LBB26_1401:
        add rcx, 48
        jmp objtool_LBB26_1398
objtool_LBB26_1402:
        mov rsi, qword[new_symbols]
objtool_LBB26_1403:
        mov rdx, qword[r14 + rbx + 32]
        mov rdi, r12
        call memcpy
objtool_LBB26_1404:
        inc r13
        mov eax, dword[sec_count]
        mov dword[rbp - 80], eax
        jmp objtool_LBB26_1359
objtool_LBB26_1405:
        mov rax, qword[payload]
        mov rax, qword[rax + 8*r13]
        mov qword[rbp - 592], rax
        add rbx, r14
        add rbx, 32
        mov r12, qword[rbx]
        add r12, rax
objtool_LBB26_1406:
        cmp rax, r12
        jae objtool_LBB26_1430
        mov r14, qword[sym_index]
        lea rdi, [rbp - 592]
        mov rsi, r12
        call addrsig_next
        mov eax, eax
        mov r14d, dword[r14 + 4*rax]
objtool_LBB26_1408:
        test r14d, r14d
        je objtool_LBB26_1411
        push 1
        pop rdi
        mov rsi, rdi
        call reserve
        test eax, eax
        js objtool_LBB26_690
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
        jmp objtool_LBB26_1408
objtool_LBB26_1411:
        mov rax, qword[rbp - 592]
        jmp objtool_LBB26_1406
objtool_LBB26_1412:
        mov rax, qword[sym_index]
        mov ecx, dword[r14 + rbx + 44]
        mov eax, dword[rax + 4*rcx]
        mov dword[r14 + rbx + 44], eax
        test eax, eax
        je objtool_LBB26_690
        mov r15, qword[payload]
        mov rsi, qword[r15 + 8*r13]
        mov rdi, r12
        push 4
        pop rdx
        call memcpy
        mov rax, qword[sections]
        mov rcx, r13
        shl rcx, 6
        add rax, rcx
        add rax, 32
        mov rcx, qword[new_index]
        push 4
        pop rsi
        mov edx, esi
objtool_LBB26_1414:
        mov esi, esi
        mov edi, edx
        cmp qword[rax], rsi
        jbe objtool_LBB26_1423
        mov r8, qword[r15 + 8*r13]
        mov r8d, dword[r8 + rsi]
        mov r8d, dword[rcx + 4*r8]
        test r8d, r8d
        je objtool_LBB26_1417
        mov dword[r12 + rdi], r8d
        add edx, 4
objtool_LBB26_1417:
        add esi, 4
        jmp objtool_LBB26_1414
objtool_LBB26_1418:
        cmp dword[reverse_group], 0
        jne objtool_LBB26_1424
        cmp dword[stride], 0
        jne objtool_LBB26_1424
        test byte[padding], 1
        jne objtool_LBB26_1424
objtool_LBB26_1421:
        cmp eax, 8
        je objtool_LBB26_1404
        mov rax, qword[payload]
        mov rsi, qword[rax + 8*r13]
        jmp objtool_LBB26_1403
objtool_LBB26_1423:
        cmp qword[r14 + rbx + 32], rdi
        je objtool_LBB26_1404
        jmp objtool_LBB26_690
objtool_LBB26_1424:
        cmp eax, 1
        jne objtool_LBB26_1421
        mov ecx, dword[original_count]
        cmp r13, rcx
        jae objtool_LBB26_1421
        mov rax, qword[payload]
        mov rsi, qword[rax + 8*r13]
        mov rax, qword[sections]
        mov r15, r13
        shl r15, 6
        mov edx, dword[rax + r15 + 32]
        mov rdi, r12
        call copy_bytes
        mov rax, qword[sections]
        mov edi, dword[rax + r15 + 32]
        call byte_size
        mov eax, eax
        mov rcx, qword[r14 + rbx + 32]
        cmp rcx, rax
        jbe objtool_LBB26_1404
        mov dl, byte[gap_byte]
objtool_LBB26_1428:
        cmp rcx, rax
        je objtool_LBB26_1404
        mov byte[r12 + rax], dl
        inc rax
        jmp objtool_LBB26_1428
objtool_LBB26_1430:
        mov eax, dword[used]
        sub eax, r15d
        mov qword[rbx], rax
        jmp objtool_LBB26_1404
objtool_LBB26_1431:
        movzx edi, word[hdr+58]
        imul edi, dword[rbp - 136]
        xor eax, eax
        cmp dword[elf32], 0
        sete al
        lea rsi, [4*rax + 4]
        call reserve
        test eax, eax
        js objtool_LBB26_690
        mov r14d, eax
        mov qword[hdr+40], r14
        mov rcx, qword[new_index]
        mov edx, dword[shstrings]
        mov edx, dword[rcx + 4*rdx]
        cmp edx, 65280
        mov ecx, 65535
        cmovb ecx, edx
        mov word[hdr+62], cx
        cmp cx, -1
        jne objtool_LBB26_1434
        mov rsi, qword[new_sections]
        mov dword[rsi + 40], edx
objtool_LBB26_1434:
        xor edx, edx
        mov rsi, qword[rbp - 136]
        cmp esi, 65280
        cmovb edx, esi
        mov word[hdr+60], dx
        mov r15d, esi
        test dx, dx
        jne objtool_LBB26_1436
        mov rsi, qword[new_sections]
        mov qword[rsi + 32], r15
objtool_LBB26_1436:
        cmp dword[elf32], 0
        je objtool_LBB26_1444
        mov rdi, qword[hdr+24]
        mov rsi, rdi
        shr rsi, 32
        jne objtool_LBB26_690
        mov byte[rbp - 592], 0
        push 1
        pop rsi
objtool_LBB26_1439:
        mov byte[rbp + rsi - 592], 0
        inc rsi
        cmp rsi, 16
        jne objtool_LBB26_1439
        lea rsi, [hdr]
        mov r8, qword[hdr+16]
        lea rbx, [rbp - 592]
        mov qword[rbx + 16], r8
        mov dword[rbx + 24], edi
        mov edi, dword[hdr+32]
        mov dword[rbx + 28], edi
        mov dword[rbx + 32], eax
        mov eax, dword[hdr+48]
        mov dword[rbx + 36], eax
        mov rax, qword[hdr+52]
        mov qword[rbx + 40], rax
        mov word[rbx + 48], dx
        mov word[rbx + 50], cx
        push 16
        pop rdx
        mov rdi, rbx
        call memcpy
        mov r14, qword[result_bytes]
        push 52
        pop rdx
        mov rdi, r14
        mov rsi, rbx
        call memcpy
        mov rcx, qword[hdr+40]
        mov rax, qword[new_sections]
        add rax, 48
        add rcx, r14
        add rcx, 36
        imul rdx, r15, 40
        xor esi, esi
objtool_LBB26_1441:
        cmp rdx, rsi
        je objtool_LBB26_532
        mov rdi, qword[rax - 40]
        mov r8, qword[rax - 32]
        movdqu xmm1, dqword[rax - 24]
        movdqu xmm0, dqword[rax]
        movdqa xmm2, xmm1
        por xmm2, xmm0
        pshufd xmm3, xmm2, 238
        por xmm3, xmm2
        movq r9, xmm3
        mov r10, rdi
        or r10, r8
        or r10, r9
        shr r10, 32
        jne objtool_LBB26_690
        pshufd xmm2, xmm1, 238
        pshufd xmm3, xmm0, 238
        mov r9, qword[rax - 48]
        mov r10, qword[rax - 8]
        mov qword[rcx + rsi - 36], r9
        mov dword[rcx + rsi - 28], edi
        mov dword[rcx + rsi - 24], r8d
        movd dword[rcx + rsi - 20], xmm1
        movd dword[rcx + rsi - 16], xmm2
        mov qword[rcx + rsi - 12], r10
        movd dword[rcx + rsi - 4], xmm0
        movd dword[rcx + rsi], xmm3
        add rax, 64
        add rsi, 40
        jmp objtool_LBB26_1441
objtool_LBB26_1444:
        mov r15, qword[result_bytes]
        lea rsi, [hdr]
        push 64
        pop rdx
        mov rdi, r15
        call memcpy
        add r14, r15
        mov rsi, qword[new_sections]
        mov rdx, qword[rbp - 136]
        shl edx, 6
        mov rdi, r14
        call memcpy
        jmp objtool_LBB26_532
objtool_LBB26_1445:
        cmp dword[stride], 0
        je objtool_LBB26_1448
        cmp dword[rbp - 200], 0
        je objtool_LBB26_1448
        lea rax, [objtool_L_str_301]
        jmp objtool_LBB26_657
objtool_LBB26_1448:
        mov rax, qword[rbp - 200]
        imul eax, dword[rbp - 88]
        mov qword[rbp - 152], rax
        lea edi, [rax + 4]
        push 4
        pop rsi
        call reserve
        mov dword[rbp - 144], eax
        test eax, eax
        js objtool_LBB26_13
        mov rsi, qword[result_bytes]
        mov rcx, qword[rbp - 80]
        mov ebx, dword[rbp - 144]
        mov byte[rsi + rcx], bl
        mov byte[rsi + rcx + 1], bh
        mov eax, ebx
        shr eax, 16
        mov byte[rsi + rcx + 2], al
        mov eax, ebx
        shr eax, 24
        mov byte[rsi + rcx + 3], al
        mov rdx, qword[rbp - 200]
        mov byte[rsi + rcx + 4], dl
        mov byte[rsi + rcx + 5], dh
        mov eax, edx
        shr eax, 16
        mov byte[rsi + rcx + 6], al
        mov eax, edx
        shr eax, 24
        mov qword[rbp - 72], rsi
        mov byte[rsi + rcx + 7], al
        mov rax, qword[rbp - 152]
        add eax, ebx
        mov qword[rbp - 152], rax
        push 1
        pop r12
        mov eax, dword[original_count]
        mov dword[rbp - 104], eax
objtool_LBB26_1450:
        mov eax, dword[rbp - 104]
        cmp r12, rax
        jae objtool_LBB26_1518
        mov rax, qword[coff_index]
        mov eax, dword[rax + 4*r12]
        test eax, eax
        je objtool_LBB26_1481
        mov ecx, dword[coff_header]
        mov rdx, qword[rbp - 72]
        add rdx, rcx
        imul r14d, eax, 40
        add r14d, -40
        add r14, rdx
        mov rbx, r12
        mov edi, ebx
        call prefix_for
        mov rcx, qword[names]
        mov rdx, qword[rcx + 8*r12]
        mov rdi, r14
        mov rsi, rax
        mov rcx, qword[rbp - 152]
        push 1
        pop r8
        call coff_put_name
        test eax, eax
        je objtool_LBB26_13
        mov eax, dword[original_count]
        mov dword[rbp - 104], eax
        cmp byte[extract_symbol], 1
        jne objtool_LBB26_1455
        mov rax, qword[result_bytes]
        mov qword[rbp - 72], rax
        jmp objtool_LBB26_1470
objtool_LBB26_1455:
        mov rax, qword[coff_original]
        mov rdi, qword[rax + 8*r12]
        lea rsi, [objtool_L_str_272]
        call ends
        mov rcx, qword[result_bytes]
        mov qword[rbp - 72], rcx
        test eax, eax
        je objtool_LBB26_1470
        mov rax, qword[payload]
        mov rdx, r12
        mov rax, qword[rax + 8*r12]
        mov qword[rbp - 592], rax
        mov rcx, qword[sections]
        shl rdx, 6
        add rcx, rdx
        add rcx, 32
        mov qword[rbp - 160], rcx
        mov r13, qword[rcx]
        add r13, rax
        mov r15d, dword[r14 + 20]
        add r15, qword[rbp - 72]
        xor ebx, ebx
        mov rcx, qword[sym_index]
        mov qword[rbp - 80], rcx
objtool_LBB26_1457:
        cmp rax, r13
        jae objtool_LBB26_1465
        lea rdi, [rbp - 592]
        mov rsi, r13
        call addrsig_next
        cmp eax, dword[rbp - 48]
        jae objtool_LBB26_13
        mov eax, eax
        mov rcx, qword[rbp - 80]
        mov eax, dword[rcx + 4*rax]
        cmp eax, -1
        je objtool_LBB26_1463
        cmp eax, -2
        je objtool_LBB26_13
        mov ecx, eax
objtool_LBB26_1462:
        mov edx, eax
        and edx, 127
        xor esi, esi
        cmp eax, 127
        seta sil
        shl esi, 7
        or esi, edx
        lea edx, [rbx + 1]
        shr ecx, 7
        mov edi, ebx
        mov byte[r15 + rdi], sil
        mov ebx, edx
        cmp eax, 127
        mov eax, ecx
        ja objtool_LBB26_1462
        jmp objtool_LBB26_1464
objtool_LBB26_1463:
        mov edx, ebx
objtool_LBB26_1464:
        mov rax, qword[rbp - 592]
        mov ebx, edx
        jmp objtool_LBB26_1457
objtool_LBB26_1465:
        mov eax, ebx
        mov rcx, qword[rbp - 160]
        mov rcx, qword[rcx]
        cmp rcx, rax
        jbe objtool_LBB26_1468
objtool_LBB26_1466:
        cmp rcx, rax
        je objtool_LBB26_1468
        mov byte[r15 + rax], 0
        inc rax
        jmp objtool_LBB26_1466
objtool_LBB26_1468:
        mov dword[r14 + 16], ebx
        test ebx, ebx
        jne objtool_LBB26_1470
        and dword[r14 + 20], 0
objtool_LBB26_1470:
        mov esi, dword[used]
        mov ecx, dword[coff_header]
        add ecx, dword[rbp - 168]
        mov rdi, qword[rbp - 72]
        mov rdx, r14
        lea r8, [rbp - 592]
        lea r9, [rbp - 328]
        call relocation_table
        test eax, eax
        je objtool_LBB26_13
        mov edx, dword[rbp - 328]
        mov eax, dword[rbp - 592]
        add rax, qword[rbp - 72]
        mov rcx, qword[sym_index]
        imul rdx, rdx, 10
        xor esi, esi
objtool_LBB26_1472:
        cmp rdx, rsi
        je objtool_LBB26_1481
        cmp word[rbp - 56], 332
        sete r9b
        mov edi, esi
        and edi, -2
        movzx r8d, word[rax + rdi + 8]
        cmp r8w, 15
        setne r10b
        test r8w, r8w
        je objtool_LBB26_1480
        or r9b, r10b
        je objtool_LBB26_1480
        mov r9d, dword[rax + rdi + 4]
        cmp word[rbp - 56], 332
        jne objtool_LBB26_1478
        cmp r8w, 20
        jne objtool_LBB26_1478
        cmp r9d, -1
        je objtool_LBB26_1480
objtool_LBB26_1478:
        mov r8d, dword[rcx + 4*r9]
        cmp r8d, dword[rbp - 200]
        jae objtool_LBB26_13
        mov dword[rax + rdi + 4], r8d
objtool_LBB26_1480:
        add rsi, 10
        jmp objtool_LBB26_1472
objtool_LBB26_1481:
        inc r12
        jmp objtool_LBB26_1450
objtool_LBB26_1482:
        mov rcx, qword[group_of]
        add r13, 68
        push 1
        pop rdx
objtool_LBB26_1483:
        cmp rdx, rax
        jae objtool_LBB26_1489
        mov esi, dword[rcx + 4*rdx]
        test esi, esi
        setne dil
        test byte[r13 + 5], 2
        sete r8b
        cmp r8b, dil
        je objtool_LBB26_141
        mov edi, dword[r13]
        cmp edi, 9
        je objtool_LBB26_1487
        cmp edi, 4
        jne objtool_LBB26_1488
objtool_LBB26_1487:
        mov edi, dword[r13 + 40]
        cmp esi, dword[rcx + 4*rdi]
        jne objtool_LBB26_141
objtool_LBB26_1488:
        inc rdx
        add r13, 64
        jmp objtool_LBB26_1483
objtool_LBB26_1489:
        push 1
        pop rbx
objtool_LBB26_1490:
        mov eax, r12d
        cmp rbx, rax
        jae objtool_LBB26_462
        mov rax, qword[sections]
        mov rcx, rbx
        shl rcx, 6
        mov edx, dword[rax + rcx + 4]
        cmp edx, 4
        je objtool_LBB26_1500
        cmp edx, 9
        je objtool_LBB26_1500
        cmp edx, 1879002115
        jne objtool_LBB26_1516
        mov edx, dword[symtab]
        test edx, edx
        je objtool_LBB26_141
        cmp dword[rax + rcx + 40], edx
        jne objtool_LBB26_141
        mov rdx, qword[payload]
        mov r14, qword[rdx + 8*rbx]
        mov qword[rbp - 264], r14
        add r14, qword[rax + rcx + 32]
        mov r15d, dword[symcount]
objtool_LBB26_1497:
        cmp qword[rbp - 264], r14
        jae objtool_LBB26_1516
        lea rdi, [rbp - 264]
        mov rsi, r14
        call addrsig_next
        test eax, eax
        je objtool_LBB26_141
        cmp eax, r15d
        jb objtool_LBB26_1497
        jmp objtool_LBB26_141
objtool_LBB26_1500:
        cmp dword[linked_image], 0
        je objtool_LBB26_1502
        test byte[rax + rcx + 8], 2
        jne objtool_LBB26_1516
objtool_LBB26_1502:
        mov edx, dword[symtab]
        test edx, edx
        je objtool_LBB26_141
        cmp dword[rax + rcx + 40], edx
        jne objtool_LBB26_141
        mov edx, dword[rax + rcx + 44]
        mov rsi, rdx
        shl rsi, 6
        mov esi, dword[rax + rsi + 4]
        cmp esi, 16
        ja objtool_LBB26_1517
        mov edi, 114946
        bt edi, esi
        jae objtool_LBB26_1517
objtool_LBB26_1506:
        lea r13, [rax + rcx]
        add r13, 44
        mov rax, qword[prior_size]
        mov r15, qword[rax + 8*rdx]
        xor r12d, r12d
objtool_LBB26_1507:
        mov ecx, r12d
        mov rax, qword[r13 - 12]
        xor edx, edx
        div qword[r13 + 12]
        cmp rax, rcx
        jbe objtool_LBB26_1515
        lea rdi, [rbp - 264]
        mov esi, ebx
        mov edx, r12d
        call elf_reloc
        mov r14, qword[rbp - 256]
        mov edi, r14d
        call reloc_width
        cmp word[hdr+16], 1
        mov rcx, qword[rbp - 264]
        je objtool_LBB26_1510
        mov edx, dword[r13]
        mov rsi, qword[sections]
        shl rdx, 6
        sub rcx, qword[rsi + rdx + 16]
objtool_LBB26_1510:
        shr r14, 32
        mov edx, dword[symcount]
        cmp r14, rdx
        jae objtool_LBB26_141
        mov rdx, r15
        sub rdx, rcx
        jb objtool_LBB26_141
        cmp eax, 67108864
        ja objtool_LBB26_1514
        mov eax, eax
        cmp rdx, rax
        jb objtool_LBB26_141
objtool_LBB26_1514:
        inc r12d
        jmp objtool_LBB26_1507
objtool_LBB26_1515:
        mov r12d, dword[sec_count]
objtool_LBB26_1516:
        inc rbx
        jmp objtool_LBB26_1490
objtool_LBB26_1517:
        cmp esi, 1879048193
        je objtool_LBB26_1506
        jmp objtool_LBB26_141
objtool_LBB26_1518:
        mov eax, dword[rbp - 144]
        mov qword[rbp - 168], rax
        xor r15d, r15d
objtool_LBB26_1519:
        cmp r15d, dword[rbp - 48]
        jae objtool_LBB26_1560
        mov r14d, r15d
        mov rax, qword[rbp - 88]
        imul r14d, eax
        add r14, qword[rbp - 112]
        cmp rax, 20
        jne objtool_LBB26_1522
        mov eax, dword[r14 + 12]
        jmp objtool_LBB26_1523
objtool_LBB26_1522:
        movzx eax, word[r14 + 12]
objtool_LBB26_1523:
        mov dword[rbp - 56], eax
        mov rax, qword[rbp - 136]
        movzx eax, byte[r14 + rax]
        mov qword[rbp - 80], rax
        mov rax, qword[sym_index]
        mov ecx, r15d
        mov eax, dword[rax + 4*rcx]
        cmp eax, dword[rbp - 200]
        jae objtool_LBB26_1558
        mov rdi, rax
        mov rax, qword[rbp - 120]
        mov r12b, byte[r14 + rax]
        mov rcx, qword[result_bytes]
        mov rax, qword[rbp - 168]
        mov qword[rbp - 144], rcx
        add rax, rcx
        mov rcx, qword[rbp - 88]
        imul edi, ecx
        add rdi, rax
        mov rbx, qword[rbp - 80]
        lea edx, [rbx + 1]
        imul edx, ecx
        mov qword[rbp - 72], rdi
        mov rsi, r14
        call memcpy
        mov rdi, r14
        mov rsi, qword[rbp - 128]
        mov rdx, qword[rbp - 96]
        lea rcx, [rbp - 592]
        call coff_symbol
        mov r13, rax
        mov rdi, rax
        call output_name
        mov r14, rax
        test ebx, ebx
        setne al
        mov byte[rbp - 104], r12b
        cmp r12b, 3
        sete bl
        and bl, al
        mov r12d, dword[rbp - 56]
        cmp bl, 1
        jne objtool_LBB26_1527
        cmp qword[symbol_prefix], 0
        jne objtool_LBB26_1527
        push 6
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        je objtool_LBB26_1543
objtool_LBB26_1527:
        xor esi, esi
objtool_LBB26_1528:
        test r14, r14
        je objtool_LBB26_13
        mov rdi, qword[rbp - 72]
        mov rdx, r14
        mov rcx, qword[rbp - 152]
        xor r8d, r8d
        call coff_put_name
        test eax, eax
        je objtool_LBB26_13
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 72]
        lea r14, [rcx + rax]
        cmp byte[rbp - 80], 0
        je objtool_LBB26_1534
        cmp byte[rbp - 104], 105
        jne objtool_LBB26_1534
        mov rax, qword[sym_index]
        mov ecx, dword[r14]
        mov eax, dword[rax + 4*rcx]
        cmp eax, dword[rbp - 200]
        jae objtool_LBB26_13
        mov dword[r14], eax
objtool_LBB26_1534:
        cmp dword[rbp - 56], 0
        je objtool_LBB26_1558
        mov eax, dword[original_count]
        mov dword[rbp - 144], eax
        cmp dword[rbp - 56], eax
        jae objtool_LBB26_1558
        mov rax, qword[coff_index]
        mov qword[rbp - 104], rax
        mov eax, dword[rax + 4*r12]
        cmp dword[rbp - 88], 20
        jne objtool_LBB26_1538
        mov ecx, eax
        shr ecx, 16
        mov rdx, qword[rbp - 72]
        mov byte[rdx + 14], cl
        mov ecx, eax
        shr ecx, 24
        mov byte[rdx + 15], cl
objtool_LBB26_1538:
        mov rcx, qword[rbp - 72]
        mov word[rcx + 12], ax
        test bl, bl
        je objtool_LBB26_1558
        mov r13, qword[rbp - 72]
        add r13, qword[rbp - 88]
        cmp byte[extract_symbol], 1
        jne objtool_LBB26_1546
        push -12
        pop rax
objtool_LBB26_1541:
        test rax, rax
        je objtool_LBB26_1548
        mov rcx, r13
        mov byte[r13 + rax + 12], 0
        inc rax
        jmp objtool_LBB26_1541
objtool_LBB26_1543:
        mov rax, qword[coff_original]
        mov rsi, qword[rax + 8*r12]
        mov rdi, r13
        call same
        test eax, eax
        je objtool_LBB26_1527
        mov rax, qword[names]
        mov r14, qword[rax + 8*r12]
        mov edi, dword[rbp - 56]
        call prefix_for
        cmp byte[short_coff_sections], 1
        jne objtool_LBB26_1559
        mov eax, dword[coff_header]
        mov rcx, qword[rbp - 144]
        add rcx, rax
        mov rax, qword[coff_index]
        imul esi, dword[rax + 4*r12], 40
        add esi, -40
        add rsi, rcx
        mov r14, qword[rbp - 72]
        mov rdi, r14
        push 8
        pop rdx
        call memcpy
        mov rax, qword[rbp - 88]
        add r14, rax
        jmp objtool_LBB26_1534
objtool_LBB26_1546:
        mov ebx, dword[coff_header]
        add rbx, qword[result_bytes]
        mov rax, qword[rbp - 104]
        imul eax, dword[rax + 4*r12], 40
        add eax, -40
        movzx eax, word[rax + rbx + 32]
        mov word[r13 + 4], ax
        mov rax, qword[coff_original]
        mov rdi, qword[rax + 8*r12]
        lea rsi, [objtool_L_str_272]
        call ends
        test eax, eax
        je objtool_LBB26_1548
        mov rax, qword[rbp - 104]
        imul eax, dword[rax + 4*r12], 40
        add eax, -40
        mov eax, dword[rbx + rax + 16]
        mov byte[r14], al
        mov rdx, r13
        mov byte[rdx + 1], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[r13 + 2], cl
        shr eax, 24
        mov byte[r13 + 3], al
        and dword[r13 + 8], 0
objtool_LBB26_1548:
        mov rax, r13
        movzx eax, word[r13 + 12]
        cmp dword[rbp - 88], 20
        jne objtool_LBB26_1550
        mov rcx, r13
        movzx ecx, word[r13 + 16]
        shl ecx, 16
        or eax, ecx
objtool_LBB26_1550:
        mov rcx, r13
        mov cl, byte[r13 + 14]
        cmp cl, 5
        je objtool_LBB26_1552
        cmp eax, dword[rbp - 56]
        jne objtool_LBB26_1558
objtool_LBB26_1552:
        test eax, eax
        je objtool_LBB26_13
        cmp eax, dword[rbp - 144]
        jae objtool_LBB26_13
        cmp eax, dword[rbp - 56]
        sete dl
        cmp cl, 5
        sete sil
        mov eax, eax
        mov rcx, qword[rbp - 104]
        mov ecx, dword[rcx + 4*rax]
        test ecx, ecx
        je objtool_LBB26_13
        and sil, dl
        jne objtool_LBB26_13
        mov rdx, r13
        mov word[r13 + 12], cx
        cmp dword[rbp - 88], 20
        jne objtool_LBB26_1558
        mov rcx, qword[rbp - 104]
        movzx eax, word[rcx + 4*rax + 2]
        mov word[r13 + 16], ax
objtool_LBB26_1558:
        mov rax, qword[rbp - 80]
        add r15d, eax
        inc r15d
        jmp objtool_LBB26_1519
objtool_LBB26_1559:
        mov rsi, rax
        jmp objtool_LBB26_1528
objtool_LBB26_1560:
        mov rax, qword[result_bytes]
        mov rsi, qword[rbp - 152]
        mov ecx, esi
        mov edx, dword[used]
        sub edx, esi
        mov dword[rax + rcx], edx
        jmp objtool_LBB26_532
objtool_LBB26_1561:
        add rax, rcx
objtool_LBB26_1562:
        cmp rax, 65536
        jb objtool_LBB26_1564
        mov rcx, rax
        shr rcx, 16
        movzx eax, ax
        jmp objtool_LBB26_1561
objtool_LBB26_1564:
        add r14d, eax
        mov dword[rbx + 64], r14d
        jmp objtool_LBB26_532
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
        jne objtool_LBB27_7
        xor r12d, r12d
        mov r15d, 16384
objtool_LBB27_2:
        mov r13d, ebx
        sub r13d, r12d
        jbe objtool_LBB27_5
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
        je objtool_LBB27_2
        jmp objtool_LBB27_4
objtool_LBB27_5:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call object_call
        test rax, rax
        je objtool_LBB27_6
objtool_LBB27_4:
        xor r15d, r15d
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call object_call
objtool_LBB27_7:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB27_6:
        push 1
        pop r15
        jmp objtool_LBB27_7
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
        jne objtool_LBB28_2
        push 1
        pop rax
        jmp objtool_LBB28_3
objtool_LBB28_2:
        mov rcx, rax
        mov rdx, qword[rbp - 56]
        and edx, 17
        xor eax, eax
        or rcx, rdx
        sete al
objtool_LBB28_3:
        add rsp, 64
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
        je objtool_LBB29_1
        cmp r14, r15
        je objtool_LBB29_7
        push 48
        pop rdx
        mov rdi, r14
        mov rsi, r15
        call memcpy
        jmp objtool_LBB29_7
objtool_LBB29_1:
        xor eax, eax
objtool_LBB29_2:
        cmp rax, 48
        je objtool_LBB29_4
        mov byte[r14 + rax], 32
        inc rax
        jmp objtool_LBB29_2
objtool_LBB29_4:
        mov byte[r14], 47
objtool_LBB29_7:
        test r15, r15
        je objtool_LBB29_9
        test byte[deterministic], 1
        je objtool_LBB29_13
objtool_LBB29_9:
        xor eax, eax
objtool_LBB29_10:
        cmp rax, 32
        je objtool_LBB29_12
        mov byte[r14 + rax + 16], 32
        inc rax
        jmp objtool_LBB29_10
objtool_LBB29_12:
        mov al, 48
        mov byte[r14 + 34], al
        mov byte[r14 + 28], al
        mov byte[r14 + 16], al
        lea rdi, [r14 + 40]
        lea rsi, [objtool_L_str_219]
        push 6
        pop rdx
        call memcpy
objtool_LBB29_13:
        lea rdi, [r14 + 48]
        xor eax, eax
objtool_LBB29_14:
        cmp rax, 10
        je objtool_LBB29_16
        mov byte[rdi + rax], 32
        inc rax
        jmp objtool_LBB29_14
objtool_LBB29_16:
        mov word[r14 + 58], 2656
        test bl, 1
        je objtool_LBB29_18
        lea eax, [rbx + 60]
        mov byte[r14 + rax], 10
objtool_LBB29_18:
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
        jb objtool_LBB30_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[source_bytes]
        cmp dword[rcx], -65536
        jne objtool_LBB30_3
        xor eax, eax
        cmp word[rcx + 4], 2
        setae al
objtool_LBB30_3:
        pop rbp
objtool_LBB30_4:
        ret
ar_decimal:
        push rbp
        mov rbp, rsp
        push 1
        pop r8
        push 10
        pop rcx
        mov eax, esi
objtool_LBB31_1:
        cmp eax, 9
        jbe objtool_LBB31_2
        inc r8d
        xor edx, edx
        div ecx
        jmp objtool_LBB31_1
objtool_LBB31_2:
        mov r8d, r8d
        mov r9, r8
objtool_LBB31_3:
        sub r9, 1
        jb objtool_LBB31_5
        mov eax, esi
        xor edx, edx
        div ecx
        or dl, 48
        mov byte[rdi + r8 - 1], dl
        mov r8, r9
        mov esi, eax
        jmp objtool_LBB31_3
objtool_LBB31_5:
        pop rbp
        ret
ar_number:
        push rbp
        mov rbp, rsp
        mov eax, edx
        mov esi, esi
        xor r8d, r8d
        xor r9d, r9d
objtool_LBB32_1:
        cmp rsi, r8
        je objtool_LBB32_4
        movzx r10d, byte[rdi + r8]
        lea r11d, [r10 - 48]
        cmp r11d, edx
        jae objtool_LBB32_5
        imul r9, rax
        inc r8
        add r9, r10
        add r9, -48
        jmp objtool_LBB32_1
objtool_LBB32_4:
        mov r8d, esi
objtool_LBB32_5:
        test rcx, rcx
        je objtool_LBB32_9
        xor eax, eax
        test r8d, r8d
        je objtool_LBB32_13
        cmp r9, 67108864
        ja objtool_LBB32_13
        mov dword[rcx], r9d
objtool_LBB32_9:
        mov ecx, r8d
        push 1
        pop rax
objtool_LBB32_10:
        cmp rcx, rsi
        jae objtool_LBB32_13
        cmp byte[rdi + rcx], 32
        lea rcx, [rcx + 1]
        je objtool_LBB32_10
        xor eax, eax
objtool_LBB32_13:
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
        jne objtool_LBB33_1
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp starts
objtool_LBB33_1:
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
        jb objtool_LBB34_11
        mov ecx, esi
        movzx edx, byte[rdi + rcx - 1]
        cmp edx, 32
        je objtool_LBB34_11
        cmp edx, 46
        je objtool_LBB34_11
        xor edx, edx
        mov rax, 35184372090881
objtool_LBB34_4:
        cmp rcx, rdx
        je objtool_LBB34_10
        mov sil, byte[rdi + rdx]
        cmp sil, 32
        jb objtool_LBB34_10
        movzx esi, sil
        lea r8d, [rsi - 47]
        cmp r8d, 45
        ja objtool_LBB34_7
        bt rax, r8
        jb objtool_LBB34_10
objtool_LBB34_7:
        cmp esi, 127
        je objtool_LBB34_10
        inc rdx
        jmp objtool_LBB34_4
objtool_LBB34_10:
        xor eax, eax
        cmp rdx, rcx
        setae al
objtool_LBB34_11:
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
        jb objtool_LBB35_18
        mov ebx, edi
        mov rdi, qword[archive]
        mov qword[rbp - 64], rdi
        mov esi, r14d
        mov edx, ebx
        call ar_read
        sub r12d, eax
        jb objtool_LBB35_18
        mov ecx, eax
        xor r13d, r13d
        xor edx, edx
        div r15d
        test edx, edx
        je objtool_LBB35_3
objtool_LBB35_18:
        mov eax, r13d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB35_3:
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
        jb objtool_LBB35_18
        cmp eax, 7
        ja objtool_LBB35_18
        mov eax, r15d
        mov rcx, qword[rbp - 64]
        add rcx, rax
        mov qword[rbp - 64], rcx
        mov rdx, qword[rbp - 56]
        add rdx, rcx
        test esi, esi
        je objtool_LBB35_7
        lea eax, [rsi - 1]
        cmp byte[rdx + rax], 0
        jne objtool_LBB35_18
objtool_LBB35_7:
        mov eax, esi
        mov ecx, r12d
objtool_LBB35_8:
        cmp rax, rcx
        jae objtool_LBB35_9
        cmp byte[rdx + rax], 0
        lea rax, [rax + 1]
        je objtool_LBB35_8
        jmp objtool_LBB35_18
objtool_LBB35_9:
        mov qword[rbp - 72], rsi
        mov qword[rbp - 56], rdx
        xor ecx, ecx
objtool_LBB35_10:
        mov r12d, ecx
        cmp ecx, dword[rbp - 44]
        jae objtool_LBB35_16
        mov r13d, r12d
        mov rax, qword[rbp - 80]
        lea rdi, [rax + r13]
        mov esi, r14d
        mov edx, ebx
        call ar_read
        cmp eax, dword[rbp - 72]
        jae objtool_LBB35_16
        mov ecx, eax
        mov rdx, qword[rbp - 56]
        cmp byte[rdx + rcx], 0
        je objtool_LBB35_16
        test eax, eax
        je objtool_LBB35_15
        dec eax
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + rax], 0
        jne objtool_LBB35_16
objtool_LBB35_15:
        add r13, qword[rbp - 64]
        mov rdi, r13
        mov esi, r14d
        mov edx, ebx
        call ar_read
        mov edi, eax
        call ar_target
        lea ecx, [r12 + r15]
        test eax, eax
        jne objtool_LBB35_10
objtool_LBB35_16:
        xor r13d, r13d
        cmp r12d, dword[rbp - 44]
        setae r13b
        jmp objtool_LBB35_18
ar_read:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        test edx, edx
        je objtool_LBB36_4
        cmp r14d, 8
        jne objtool_LBB36_7
        cmp dword[rbx + 4], 0
        jne objtool_LBB36_3
objtool_LBB36_7:
        mov eax, dword[rbx]
        jmp objtool_LBB36_8
objtool_LBB36_4:
        cmp r14d, 8
        jne objtool_LBB36_6
        mov rdi, rbx
        call ar_word
        test eax, eax
        je objtool_LBB36_6
objtool_LBB36_3:
        push -1
        pop rax
objtool_LBB36_8:
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB36_6:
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
objtool_LBB37_1:
        cmp edx, eax
        jae objtool_LBB37_5
        lea r8d, [rax + rdx]
        shr r8d, 1
        imul r9, r8, 36
        cmp dword[r9 + rcx + 76], edi
        jb objtool_LBB37_3
        mov eax, r8d
        jmp objtool_LBB37_1
objtool_LBB37_3:
        inc r8d
        mov edx, r8d
        jmp objtool_LBB37_1
objtool_LBB37_5:
        xor eax, eax
        cmp edx, esi
        je objtool_LBB37_8
        mov edx, edx
        imul rdx, rdx, 36
        cmp dword[rdx + rcx + 76], edi
        jne objtool_LBB37_8
        mov byte[rdx + rcx + 109], 1
        push 1
        pop rax
objtool_LBB37_8:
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
objtool_LBB39_1:
        dec r12d
        cmp r12d, -1
        je objtool_LBB39_2
        mov rdi, r14
        mov esi, r12d
        mov edx, r15d
        mov rcx, rbx
        call ar_sift
        jmp objtool_LBB39_1
objtool_LBB39_2:
        mov r15d, r15d
objtool_LBB39_3:
        cmp r15, 2
        jb objtool_LBB39_5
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
        jmp objtool_LBB39_3
objtool_LBB39_5:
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
objtool_LBB40_1:
        lea r12d, [2*r13 + 1]
        mov ebx, r13d
        cmp r12d, r15d
        jae objtool_LBB40_7
        add r13d, r13d
        add r13d, 2
        cmp r13d, r15d
        jae objtool_LBB40_5
        mov eax, r12d
        mov ecx, r13d
        mov rdi, qword[r14 + 8*rax]
        mov rsi, qword[r14 + 8*rcx]
        mov rdx, qword[rbp - 56]
        call ar_less
        test eax, eax
        je objtool_LBB40_5
        mov r12d, r13d
objtool_LBB40_5:
        mov r13d, r12d
        mov eax, r12d
        mov r12, qword[r14 + 8*rax]
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        mov rdx, qword[rbp - 56]
        call ar_less
        test eax, eax
        je objtool_LBB40_7
        mov qword[r14 + 8*rbx], r12
        jmp objtool_LBB40_1
objtool_LBB40_7:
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
objtool_LBB41_1:
        mov r8b, byte[rdx + rax]
        mov r9b, byte[rdx + rcx]
        test r8b, r8b
        je objtool_LBB41_4
        cmp r8b, r9b
        jne objtool_LBB41_4
        inc rdx
        jmp objtool_LBB41_1
objtool_LBB41_4:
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
coff_target:
        push rbp
        mov rbp, rsp
        mov ecx, dword[input_format]
        cmp ecx, 6
        sete sil
        mov edx, dword[output_format]
        cmp edx, 6
        sete r9b
        cmp ecx, 8
        sete r8b
        cmp edx, 8
        sete r10b
        xor eax, eax
        cmp edi, 332
        je objtool_LBB42_2
        or sil, r9b
        or r8b, r10b
        or r8b, sil
        jne objtool_LBB42_5
objtool_LBB42_2:
        cmp ecx, 3
        sete cl
        cmp edx, 3
        sete dl
        cmp edi, 34404
        je objtool_LBB42_4
        or cl, dl
        jne objtool_LBB42_5
objtool_LBB42_4:
        cmp edi, 34404
        sete al
        cmp edi, 332
        sete cl
        or cl, al
        movzx eax, cl
objtool_LBB42_5:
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
        ja objtool_LBB43_5
        mov ecx, dword[r15]
        cmp rcx, 8388608
        je objtool_LBB43_5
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
        je objtool_LBB43_4
        mov edi, dword[rbx]
        add rdi, r15
        lea rsi, [objtool_L_str_230]
        push 6
        pop rdx
        call memcpy
objtool_LBB43_4:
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
objtool_LBB43_5:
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
        je objtool_LBB44_2
        mov rbx, rcx
        push 8
        pop rdx
        mov rdi, rcx
        mov rsi, rax
        call memcpy
        mov byte[rbx + 8], 0
        jmp objtool_LBB44_3
objtool_LBB44_2:
        mov eax, dword[rax + 4]
        add rsi, rax
        xor ecx, ecx
        cmp eax, edx
        cmovae rsi, rcx
        cmp eax, 4
        cmovb rsi, rcx
        mov rbx, rsi
objtool_LBB44_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
read_symbol:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov edx, edx
        test ecx, ecx
        je objtool_LBB45_1
        shl rdx, 4
        mov ecx, dword[rsi + rdx]
        mov dword[rax], ecx
        mov cl, byte[rsi + rdx + 12]
        mov byte[rax + 4], cl
        mov cl, byte[rsi + rdx + 13]
        mov byte[rax + 5], cl
        movzx ecx, word[rsi + rdx + 14]
        mov word[rax + 6], cx
        movsd xmm0, qword[rsi + rdx + 4]
        xorps xmm1, xmm1
        unpcklps xmm0, xmm1
        movups dqword[rax + 8], xmm0
        pop rbp
        ret
objtool_LBB45_1:
        imul rcx, rdx, 24
        mov rdx, qword[rsi + rcx + 16]
        mov qword[rax + 16], rdx
        movups xmm0, dqword[rsi + rcx]
        movups dqword[rax], xmm0
        pop rbp
        ret
ar_store:
        push rbp
        mov rbp, rsp
        test edx, edx
        je objtool_LBB46_3
        mov dword[rdi], ecx
        cmp esi, 8
        jne objtool_LBB46_6
        and dword[rdi + 4], 0
        jmp objtool_LBB46_6
objtool_LBB46_3:
        cmp esi, 8
        jne objtool_LBB46_5
        and dword[rdi], 0
objtool_LBB46_5:
        mov eax, esi
        bswap ecx
        mov dword[rdi + rax - 4], ecx
objtool_LBB46_6:
        pop rbp
        ret
load_addresses:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        movzx eax, word[hdr+56]
        cmp eax, 65535
        je objtool_LBB47_4
        test eax, eax
        jne objtool_LBB47_5
        cmp dword[elf32], 0
        je objtool_LBB47_3
        cmp qword[hdr+32], 0
        sete r13b
        and r13b, byte[extract_symbol]
        jmp objtool_LBB47_84
objtool_LBB47_4:
        mov rax, qword[sections]
        mov eax, dword[rax + 44]
objtool_LBB47_5:
        mov r8d, dword[elf32]
        test r8d, r8d
        push 56
        pop rcx
        push 32
        pop r12
        cmove r12d, ecx
        test eax, eax
        je objtool_LBB47_6
        mov rbx, qword[hdr+32]
        movzx ecx, word[hdr+52]
        xor r13d, r13d
        cmp rbx, rcx
        jb objtool_LBB47_84
        movzx ecx, word[hdr+54]
        cmp r12d, ecx
        jne objtool_LBB47_84
        mov r15d, dword[input_size]
        xor r13d, r13d
        mov rcx, r15
        sub rcx, rbx
        jb objtool_LBB47_84
        mov r14d, eax
        mov edx, r12d
        imul rdx, r14
        cmp rcx, rdx
        jb objtool_LBB47_84
        imul eax, r12d
        add ebx, eax
        mov dword[mapped_end], ebx
        mov rdi, qword[new_symbols]
        mov rax, qword[source_bytes]
        mov qword[rbp - 56], rax
        mov r13b, byte[extract_symbol]
        xor ecx, ecx
        mov eax, dword[linked_image]
        mov dword[rbp - 60], eax
        xorps xmm3, xmm3
        mov dword[rbp - 44], 0
        xor r10d, r10d
        mov dword[rbp - 84], r8d
        mov qword[rbp - 72], rdi
        mov dword[rbp - 96], r12d
objtool_LBB47_12:
        mov r11d, ebx
        mov esi, r10d
        sub r14, 1
        jb objtool_LBB47_42
        mov qword[rbp - 80], rsi
        mov rax, qword[hdr+32]
        add rax, qword[rbp - 56]
        mov dword[rbp - 112], ecx
        mov esi, ecx
        add rsi, rax
        test r8d, r8d
        je objtool_LBB47_15
        mov eax, dword[rsi + 24]
        mov ecx, dword[rsi]
        mov edx, dword[rsi + 20]
        mov r9d, dword[rsi + 28]
        movsd xmm0, qword[rsi + 4]
        unpcklps xmm0, xmm3
        movsd xmm1, qword[rsi + 12]
        unpcklps xmm1, xmm3
        mov dword[rbp - 176], ecx
        mov dword[rbp - 172], eax
        movups dqword[rbp - 168], xmm0
        movups dqword[rbp - 152], xmm1
        mov qword[rbp - 136], rdx
        mov qword[rbp - 128], r9
        jmp objtool_LBB47_16
objtool_LBB47_15:
        lea rdi, [rbp - 176]
        push 56
        pop rdx
        mov qword[rbp - 104], r14
        mov r12, r15
        mov r15, rbx
        mov rbx, r11
        mov r14d, r13d
        mov r13, r10
        call memcpy
        xorps xmm3, xmm3
        mov r10, r13
        mov r13d, r14d
        mov r11, rbx
        mov rbx, r15
        mov r15, r12
        mov r12d, dword[rbp - 96]
        mov r14, qword[rbp - 104]
        mov rdi, qword[rbp - 72]
        mov r8d, dword[rbp - 84]
objtool_LBB47_16:
        mov ecx, dword[rbp - 176]
        mov eax, ecx
        and eax, -2
        cmp eax, 2
        sete al
        test r13b, al
        jne objtool_LBB47_6
        mov rax, qword[rbp - 144]
        cmp dword[rbp - 60], 0
        je objtool_LBB47_24
        test ecx, ecx
        je objtool_LBB47_24
        test rax, rax
        je objtool_LBB47_24
        mov rdx, qword[rbp - 168]
        mov rsi, r15
        sub rsi, rdx
        jb objtool_LBB47_6
        cmp rsi, rax
        jb objtool_LBB47_6
        add rdx, rax
        cmp rdx, r11
        jbe objtool_LBB47_24
        mov dword[mapped_end], edx
        mov ebx, edx
objtool_LBB47_24:
        cmp ecx, 1
        jne objtool_LBB47_41
        mov rdx, qword[rbp - 136]
        cmp rax, rdx
        ja objtool_LBB47_6
        mov rsi, qword[rbp - 168]
        mov rcx, r15
        sub rcx, rsi
        jb objtool_LBB47_6
        cmp rcx, rax
        jb objtool_LBB47_6
        mov rcx, qword[rbp - 160]
        mov r9, rcx
        add r9, rdx
        jb objtool_LBB47_6
        add rax, qword[rbp - 152]
        jb objtool_LBB47_6
        test r8d, r8d
        je objtool_LBB47_36
        mov r11, 4294967296
        cmp r9, r11
        ja objtool_LBB47_6
        mov r9, 4294967296
        cmp rax, r9
        ja objtool_LBB47_6
        mov r9, qword[rbp - 128]
        cmp r9, 2
        jb objtool_LBB47_36
        lea rax, [r9 - 1]
        test r9, rax
        jne objtool_LBB47_6
        xor rsi, rcx
        test rax, rsi
        jne objtool_LBB47_6
objtool_LBB47_36:
        test rdx, rdx
        je objtool_LBB47_41
        cmp r10d, 1198371
        ja objtool_LBB47_6
        test r10d, r10d
        je objtool_LBB47_40
        lea eax, [r10 - 1]
        imul rax, rax, 56
        mov rdx, qword[rdi + rax + 40]
        add rdx, qword[rdi + rax + 16]
        cmp rcx, rdx
        jb objtool_LBB47_6
objtool_LBB47_40:
        inc r10d
        imul rax, qword[rbp - 80], 56
        mov rcx, qword[rbp - 128]
        mov qword[rdi + rax + 48], rcx
        movups xmm0, dqword[rbp - 176]
        movups xmm1, dqword[rbp - 160]
        movups xmm2, dqword[rbp - 144]
        movups dqword[rdi + rax + 32], xmm2
        movups dqword[rdi + rax + 16], xmm1
        movups dqword[rdi + rax], xmm0
        cmp qword[rbp - 152], 0
        push 1
        pop rax
        mov ecx, dword[rbp - 44]
        cmovne ecx, eax
        mov dword[rbp - 44], ecx
objtool_LBB47_41:
        mov ecx, dword[rbp - 112]
        add ecx, r12d
        jmp objtool_LBB47_12
objtool_LBB47_42:
        mov qword[rbp - 96], r11
        test r8d, r8d
        sete al
        test r10d, r10d
        mov edx, r13d
        setne r13b
        sete cl
        or cl, dl
        test cl, 1
        je objtool_LBB47_44
        or r13b, al
        jmp objtool_LBB47_84
objtool_LBB47_44:
        cmp dword[rbp - 60], 0
        je objtool_LBB47_53
        mov rax, qword[rbp - 96]
        cmp qword[hdr+40], rax
        jae objtool_LBB47_46
objtool_LBB47_6:
        xor r13d, r13d
        jmp objtool_LBB47_84
objtool_LBB47_46:
        cmp dword[rbp - 44], 0
        je objtool_LBB47_53
        imul rax, rsi, 56
        xor ecx, ecx
        xor edx, edx
objtool_LBB47_48:
        cmp rax, rcx
        je objtool_LBB47_53
        mov rsi, qword[rdi + rcx + 32]
        test rsi, rsi
        je objtool_LBB47_52
        mov r8, qword[rdi + rcx + 24]
        cmp r8, rdx
        jb objtool_LBB47_6
        add r8, rsi
        mov rdx, r8
objtool_LBB47_52:
        add rcx, 56
        jmp objtool_LBB47_48
objtool_LBB47_53:
        cmp dword[rbp - 44], 0
        sete al
        cmp r10d, 1
        setne cl
        and cl, al
        cmp dword[rbp - 60], 0
        setne r8b
        lea rax, [sec_count]
        lea rdx, [original_count]
        mov rsi, qword[sections]
        cmovne rdx, rax
        mov rax, qword[payload]
        mov qword[rbp - 112], rax
        mov eax, dword[rdx]
        mov qword[rbp - 104], rax
        or r8b, cl
        mov byte[rbp - 44], r8b
        push 1
        pop r8
        mov qword[rbp - 56], rsi
        mov qword[rbp - 120], r10
objtool_LBB47_54:
        cmp r8, qword[rbp - 104]
        setae r13b
        jae objtool_LBB47_3
        cmp dword[rbp - 60], 0
        je objtool_LBB47_69
        mov rax, r8
        shl rax, 6
        mov r9, qword[rsi + rax + 32]
        test r9, r9
        je objtool_LBB47_82
        mov rcx, qword[rbp - 56]
        test byte[rcx + rax + 8], 2
        mov ecx, dword[rcx + rax + 4]
        jne objtool_LBB47_60
        cmp ecx, 8
        je objtool_LBB47_82
        mov rcx, qword[rbp - 96]
        mov rdx, qword[rbp - 56]
        cmp qword[rdx + rax + 24], rcx
        jae objtool_LBB47_82
        jmp objtool_LBB47_6
objtool_LBB47_69:
        mov rbx, r8
        shl rbx, 6
        test byte[rsi + rbx + 8], 2
        je objtool_LBB47_82
        mov edi, r8d
        mov r14, r10
        mov r15, r8
        call raw_part
        mov r8, r15
        mov r10, r14
        mov rdi, qword[rbp - 72]
        test eax, eax
        je objtool_LBB47_82
        mov rax, qword[rbp - 56]
        mov r9, qword[rax + rbx + 32]
        jmp objtool_LBB47_72
objtool_LBB47_60:
        cmp ecx, 9
        je objtool_LBB47_63
        cmp ecx, 4
        jne objtool_LBB47_62
objtool_LBB47_63:
        mov rcx, qword[rbp - 56]
        add rax, rcx
        add rax, 56
        mov qword[rbp - 80], rax
        xor r15d, r15d
objtool_LBB47_64:
        mov r15d, r15d
        cmp r15, r9
        jae objtool_LBB47_65
        mov rbx, r9
        mov rax, qword[rbp - 112]
        mov r12, r8
        mov r14, qword[rax + 8*r8]
        movzx edi, byte[r14 + r15 + 4]
        call reloc_width
        test eax, eax
        je objtool_LBB47_68
        mov edx, dword[r14 + r15]
        cmp eax, 67108865
        push 1
        pop rcx
        cmovae eax, ecx
        mov rdi, qword[rbp - 72]
        mov rsi, qword[rbp - 120]
        mov rcx, rax
        call mapped_span
        test rax, rax
        je objtool_LBB47_6
objtool_LBB47_68:
        mov rax, qword[rbp - 80]
        add r15, qword[rax]
        mov r8, r12
        mov r9, rbx
        jmp objtool_LBB47_64
objtool_LBB47_65:
        mov rdi, qword[rbp - 72]
        mov r10, qword[rbp - 120]
objtool_LBB47_62:
        mov rax, qword[rbp - 56]
objtool_LBB47_72:
        mov qword[rbp - 80], r8
        mov rbx, r8
        shl rbx, 6
        mov rdx, qword[rax + rbx + 16]
        mov r14, r10
        mov esi, r10d
        mov r15, rdx
        mov r12, r9
        mov rcx, r9
        call mapped_span
        test rax, rax
        je objtool_LBB47_84
        cmp dword[rbp - 60], 0
        je objtool_LBB47_76
        mov rcx, qword[rbp - 56]
        cmp dword[rcx + rbx + 4], 8
        jne objtool_LBB47_76
        sub r15, qword[rax + 16]
        cmp r15, qword[rax + 32]
        mov rdi, qword[rbp - 72]
        mov r10, r14
        mov r8, qword[rbp - 80]
        jae objtool_LBB47_82
        jmp objtool_LBB47_84
objtool_LBB47_76:
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rcx + rbx + 24]
        mov rsi, qword[rax + 8]
        mov rcx, rdx
        sub rcx, rsi
        mov r8d, dword[rbp - 84]
        jb objtool_LBB47_84
        add rdx, r12
        add rsi, qword[rax + 32]
        cmp rdx, rsi
        mov rdi, qword[rbp - 72]
        ja objtool_LBB47_84
        mov r10, r14
        test r8d, r8d
        mov r8, qword[rbp - 80]
        je objtool_LBB47_80
        sub r15, qword[rax + 16]
        cmp r15, rcx
        jne objtool_LBB47_84
objtool_LBB47_80:
        cmp byte[rbp - 44], 0
        jne objtool_LBB47_82
        mov rdx, qword[rbp - 56]
        add rdx, rbx
        add rdx, 16
        add rcx, qword[rax + 24]
        mov qword[rdx], rcx
objtool_LBB47_82:
        inc r8
        mov rsi, qword[rbp - 56]
        jmp objtool_LBB47_54
objtool_LBB47_3:
        mov r13b, 1
objtool_LBB47_84:
        movzx eax, r13b
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
place_entry:
        push rbp
        mov rbp, rsp
        cmp byte[start_set], 1
        jne objtool_LBB48_2
        mov rax, qword[start_address]
        mov qword[rdi], rax
objtool_LBB48_2:
        mov rsi, qword[start_adjust]
        mov edx, dword[start_adjust+8]
        pop rbp
        jmp adjust
ihex_digit:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 48]
        cmp eax, 10
        jb objtool_LBB49_2
        or edi, 32
        lea eax, [rdi - 97]
        add edi, -87
        cmp eax, 6
        push -1
        pop rax
        cmovb eax, edi
objtool_LBB49_2:
        pop rbp
        ret
adjust:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        xor eax, eax
        cmp dl, 45
        jne objtool_LBB50_2
        sub rcx, rsi
        jb objtool_LBB50_4
objtool_LBB50_3:
        mov qword[rdi], rcx
        push 1
        pop rax
objtool_LBB50_4:
        pop rbp
        ret
objtool_LBB50_2:
        add rcx, rsi
        jae objtool_LBB50_3
        jmp objtool_LBB50_4
firmware_write:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14, rdx
        mov r12d, edi
        lea rdi, [rbp - 88]
        mov qword[rdi], rsi
        call place_entry
        test eax, eax
        je objtool_LBB51_37
        mov rax, qword[rbp - 88]
        mov qword[rbp - 48], rax
        shr rax, 32
        jne objtool_LBB51_37
        mov r13, qword[pad_to]
        mov rax, 4294967296
        cmp r13, rax
        ja objtool_LBB51_37
        mov r15, qword[new_symbols]
        mov ebx, r12d
        shr ebx, 1
objtool_LBB51_4:
        dec ebx
        cmp ebx, -1
        je objtool_LBB51_6
        mov rdi, r15
        mov esi, ebx
        mov edx, r12d
        call firmware_sift
        jmp objtool_LBB51_4
objtool_LBB51_6:
        mov ebx, r12d
        mov qword[rbp - 64], rbx
objtool_LBB51_7:
        cmp rbx, 1
        jbe objtool_LBB51_9
        movups xmm0, dqword[r15]
        movaps dqword[rbp - 80], xmm0
        dec rbx
        mov eax, ebx
        shl rax, 4
        movups xmm0, dqword[r15 + rax]
        movups dqword[r15], xmm0
        movaps xmm0, dqword[rbp - 80]
        movups dqword[r15 + rax], xmm0
        mov rdi, r15
        xor esi, esi
        mov edx, ebx
        call firmware_sift
        jmp objtool_LBB51_7
objtool_LBB51_9:
        and dword[hex_window], 0
        cmp dword[hex_output], 5
        jne objtool_LBB51_15
        push 1
        pop rbx
        mov rax, qword[rbp - 48]
        mov rcx, r13
        lea r13, [rax + 1]
        cmp rcx, r13
        cmova r13, rcx
        test r12d, r12d
        je objtool_LBB51_12
        dec r12d
        shl r12, 4
        mov eax, dword[r15 + r12]
        mov qword[rbp - 56], rax
        mov edi, dword[r15 + r12 + 4]
        call byte_size
        mov eax, eax
        add rax, qword[rbp - 56]
        cmp rax, r13
        cmova r13, rax
objtool_LBB51_12:
        cmp r13, 65537
        sbb ebx, -1
        cmp r13, 16777217
        push 3
        pop rax
        cmovae ebx, eax
        cmp byte[srec_force], 0
        cmovne ebx, eax
        mov dword[srec_type], ebx
        mov eax, 253
        sub eax, ebx
        cmp dword[srec_chunk], eax
        jbe objtool_LBB51_14
        mov dword[srec_chunk], eax
objtool_LBB51_14:
        mov rbx, qword[hex_filename]
        mov rdi, rbx
        call length
        cmp eax, 40
        push 40
        pop r8
        cmovb r8d, eax
        push 2
        pop rdx
        xor edi, edi
        xor esi, esi
        mov rcx, rbx
        call srec_record
        test eax, eax
        je objtool_LBB51_37
objtool_LBB51_15:
        mov rax, qword[rbp - 64]
        shl rax, 4
        mov qword[rbp - 64], rax
        add rax, r15
        mov qword[rbp - 56], rax
        xor ebx, ebx
objtool_LBB51_16:
        cmp qword[rbp - 64], rbx
        je objtool_LBB51_26
        mov r12d, dword[r15 + rbx]
        cmp r12, r14
        jb objtool_LBB51_37
        mov ecx, dword[r15 + rbx + 4]
        mov r13, qword[r15 + rbx + 8]
        test rbx, rbx
        je objtool_LBB51_22
        test byte[gap_set], 1
        je objtool_LBB51_22
        mov rdx, r12
        sub rdx, r14
        jbe objtool_LBB51_22
        mov rdi, r14
        mov r14d, ecx
        xor esi, esi
        call firmware_range
        mov ecx, r14d
        test eax, eax
        je objtool_LBB51_37
objtool_LBB51_22:
        mov r14d, ecx
        mov edi, ecx
        call byte_size
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        je objtool_LBB51_24
        mov rsi, r13
        mov r13, qword[rbp - 56]
        mov rdi, r13
        mov edx, r14d
        mov r14d, eax
        call copy_bytes
        mov eax, r14d
objtool_LBB51_24:
        mov r14d, eax
        mov rdi, r12
        mov rsi, r13
        mov rdx, r14
        call firmware_range
        test eax, eax
        je objtool_LBB51_37
        add r14, r12
        add rbx, 16
        jmp objtool_LBB51_16
objtool_LBB51_26:
        mov rdx, qword[pad_to]
        sub rdx, r14
        jbe objtool_LBB51_28
        mov rdi, r14
        xor esi, esi
        call firmware_range
        test eax, eax
        je objtool_LBB51_37
objtool_LBB51_28:
        cmp dword[hex_output], 5
        jne objtool_LBB51_30
        mov edx, dword[srec_type]
        push 10
        pop rdi
        sub edi, edx
        inc edx
        mov rsi, qword[rbp - 48]
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp srec_record
objtool_LBB51_30:
        cmp qword[rbp - 48], 0
        je objtool_LBB51_36
        mov rcx, qword[rbp - 48]
        mov eax, ecx
        bswap eax
        mov dword[rbp - 80], eax
        cmp rcx, 1048575
        ja objtool_LBB51_33
        shr ecx, 12
        and cl, -16
        mov byte[rbp - 80], cl
        mov byte[rbp - 79], 0
        push 3
        jmp objtool_LBB51_34
objtool_LBB51_33:
        push 5
objtool_LBB51_34:
        pop rdi
        lea rdx, [rbp - 80]
        push 4
        pop rcx
        xor esi, esi
        call ihex_record
        test eax, eax
        je objtool_LBB51_37
objtool_LBB51_36:
        push 1
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp ihex_record
objtool_LBB51_37:
        xor eax, eax
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
firmware_sift:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov ecx, esi
        shl rcx, 4
        mov eax, dword[rdi + rcx]
        mov r8d, dword[rdi + rcx + 12]
        mov dword[rbp - 8], r8d
        mov rcx, qword[rdi + rcx + 4]
        mov qword[rbp - 16], rcx
objtool_LBB52_1:
        lea r8d, [2*rsi + 1]
        mov ecx, esi
        cmp r8d, edx
        jae objtool_LBB52_7
        add esi, esi
        add esi, 2
        cmp esi, edx
        jae objtool_LBB52_4
        mov r9d, r8d
        shl r9, 4
        mov r9d, dword[rdi + r9]
        mov r10d, esi
        shl r10, 4
        cmp r9d, dword[rdi + r10]
        jb objtool_LBB52_5
objtool_LBB52_4:
        mov esi, r8d
objtool_LBB52_5:
        mov r8d, esi
        shl r8, 4
        cmp eax, dword[rdi + r8]
        jae objtool_LBB52_7
        add r8, rdi
        shl rcx, 4
        movups xmm0, dqword[r8]
        movups dqword[rdi + rcx], xmm0
        jmp objtool_LBB52_1
objtool_LBB52_7:
        shl rcx, 4
        mov dword[rdi + rcx], eax
        mov rax, qword[rbp - 16]
        mov qword[rdi + rcx + 4], rax
        mov eax, dword[rbp - 8]
        mov dword[rdi + rcx + 12], eax
        add rsp, 16
        pop rbp
        ret
byte_size:
        push rbp
        mov rbp, rsp
        mov ecx, dword[reverse_group]
        test ecx, ecx
        je objtool_LBB53_3
        mov eax, edi
        xor edx, edx
        div ecx
        test edx, edx
        je objtool_LBB53_3
        lea rax, [objtool_L_str_258]
        mov qword[transform_error], rax
        mov edi, 67108865
        jmp objtool_LBB53_5
objtool_LBB53_3:
        mov ecx, dword[stride]
        test ecx, ecx
        je objtool_LBB53_5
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
objtool_LBB53_5:
        mov eax, edi
        pop rbp
        ret
srec_record:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15d, edx
        lea r13d, [r15 + r8]
        inc r13d
        xor r14d, r14d
        cmp r13d, 255
        ja objtool_LBB54_7
        mov rbx, rcx
        mov r12d, esi
        mov dword[rbp - 44], edi
        mov qword[rbp - 56], r8
        lea edi, [2*r13 + 6]
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB54_7
        mov rcx, qword[result_bytes]
        mov eax, eax
        add rax, rcx
        add rax, 4
        mov byte[rax - 4], 83
        mov ecx, dword[rbp - 44]
        add cl, 48
        mov byte[rax - 3], cl
        mov ecx, r13d
        shr ecx, 4
        lea rdx, [ihex_byte.digits]
        mov cl, byte[rcx + rdx]
        mov byte[rax - 2], cl
        mov ecx, r13d
        and ecx, 15
        mov cl, byte[rcx + rdx]
        mov byte[rax - 1], cl
        lea ecx, [8*r15 - 8]
        mov r8, qword[rbp - 56]
objtool_LBB54_3:
        sub r15d, 1
        jb objtool_LBB54_4
        mov esi, r12d
        shr esi, cl
        movzx edi, sil
        add r13d, edi
        shr edi, 4
        mov dil, byte[rdi + rdx]
        mov byte[rax], dil
        and esi, 15
        mov sil, byte[rsi + rdx]
        mov byte[rax + 1], sil
        add rax, 2
        add ecx, -8
        jmp objtool_LBB54_3
objtool_LBB54_4:
        mov esi, r8d
        xor ecx, ecx
objtool_LBB54_5:
        cmp rsi, rcx
        je objtool_LBB54_6
        movzx edi, byte[rbx + rcx]
        mov r8d, edi
        shr r8d, 4
        mov r8b, byte[r8 + rdx]
        mov byte[rax + 2*rcx], r8b
        and edi, 15
        mov dil, byte[rdi + rdx]
        mov byte[rax + 2*rcx + 1], dil
        movzx edi, byte[rbx + rcx]
        add r13d, edi
        inc rcx
        jmp objtool_LBB54_5
objtool_LBB54_6:
        not r13d
        mov esi, r13d
        shr esi, 4
        and esi, 15
        mov sil, byte[rsi + rdx]
        mov byte[rax + 2*rcx], sil
        and r13d, 15
        mov dl, byte[r13 + rdx]
        mov byte[rax + 2*rcx + 1], dl
        mov word[rax + 2*rcx + 2], 2573
        push 1
        pop r14
objtool_LBB54_7:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
firmware_range:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        mov rax, rdi
        shr rax, 32
        setne cl
        mov rax, 4294967296
        sub rax, rdi
        cmp rax, rdx
        setb al
        or al, cl
        cmp dword[hex_output], 4
        jne objtool_LBB55_19
        xor r12d, r12d
        test al, al
        jne objtool_LBB55_28
        mov eax, 67108864
        sub eax, dword[used]
        shr eax, 1
        cmp rax, rbx
        jb objtool_LBB55_28
        test r14, r14
        je objtool_LBB55_4
objtool_LBB55_7:
        test rbx, rbx
        je objtool_LBB55_8
        mov r12, r15
        shr r12, 16
        mov eax, dword[hex_window]
        cmp eax, r12d
        je objtool_LBB55_17
        and word[rbp - 42], 0
        cmp r12d, 15
        ja objtool_LBB55_12
        mov eax, r12d
        shl al, 4
        mov byte[rbp - 42], al
        push 2
        pop rcx
        mov edi, ecx
        xor esi, esi
        lea rdx, [rbp - 42]
        jmp objtool_LBB55_15
objtool_LBB55_12:
        dec eax
        cmp eax, 14
        ja objtool_LBB55_14
        push 2
        pop rcx
        mov edi, ecx
        xor esi, esi
        lea rdx, [rbp - 42]
        call ihex_record
        test eax, eax
        je objtool_LBB55_27
objtool_LBB55_14:
        mov eax, r15d
        shr eax, 24
        mov byte[rbp - 42], al
        mov byte[rbp - 41], r12b
        push 4
        pop rdi
        xor esi, esi
        lea rdx, [rbp - 42]
        push 2
        pop rcx
objtool_LBB55_15:
        call ihex_record
        test eax, eax
        je objtool_LBB55_27
        mov dword[hex_window], r12d
objtool_LBB55_17:
        movzx esi, r15w
        cmp rbx, 16
        push 16
        pop rax
        cmovb rax, rbx
        mov r13d, 65536
        sub r13d, esi
        cmp r13d, eax
        cmovae r13d, eax
        test r14, r14
        mov rdx, r14
        lea rax, [rbp - 304]
        cmove rdx, rax
        xor r12d, r12d
        xor edi, edi
        mov ecx, r13d
        call ihex_record
        test eax, eax
        je objtool_LBB55_28
        mov eax, r13d
        add r15, rax
        sub rbx, rax
        add rax, r14
        test r14, r14
        cmovne r14, rax
        jmp objtool_LBB55_7
objtool_LBB55_19:
        xor r12d, r12d
        test al, al
        jne objtool_LBB55_28
        mov eax, 67108864
        sub eax, dword[used]
        shr eax, 1
        cmp rax, rbx
        jb objtool_LBB55_28
        test r14, r14
        je objtool_LBB55_22
objtool_LBB55_25:
        test rbx, rbx
        je objtool_LBB55_8
        mov r12d, dword[srec_chunk]
        cmp rbx, r12
        cmovb r12, rbx
        mov edi, dword[srec_type]
        lea edx, [rdi + 1]
        test r14, r14
        lea rcx, [rbp - 304]
        cmovne rcx, r14
        lea rax, [r14 + r12]
        cmovne r14, rax
        mov esi, r15d
        mov r8d, r12d
        call srec_record
        add r15, r12
        sub rbx, r12
        test eax, eax
        jne objtool_LBB55_25
objtool_LBB55_27:
        xor r12d, r12d
        jmp objtool_LBB55_28
objtool_LBB55_8:
        push 1
        pop r12
objtool_LBB55_28:
        mov eax, r12d
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB55_4:
        mov al, byte[gap_byte]
        xor ecx, ecx
objtool_LBB55_5:
        cmp rcx, 16
        je objtool_LBB55_7
        mov byte[rbp + rcx - 304], al
        inc rcx
        jmp objtool_LBB55_5
objtool_LBB55_22:
        mov al, byte[gap_byte]
        xor ecx, ecx
objtool_LBB55_23:
        cmp rcx, 252
        je objtool_LBB55_25
        mov byte[rbp + rcx - 304], al
        inc rcx
        jmp objtool_LBB55_23
copy_bytes:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, edx
        mov r9d, dword[stride]
        test r9d, r9d
        je objtool_LBB56_1
        mov r10d, dword[lane]
        mov r11d, dword[lane_width]
        mov ebx, dword[reverse_group]
objtool_LBB56_9:
        mov r14d, ecx
        sub r14d, r10d
        jbe objtool_LBB56_16
        cmp r11d, r14d
        cmovb r14d, r11d
        add r14d, r10d
        mov r8d, r10d
objtool_LBB56_11:
        cmp r8d, r14d
        jae objtool_LBB56_12
        mov edx, r8d
        test ebx, ebx
        je objtool_LBB56_15
        mov eax, r8d
        xor edx, edx
        div ebx
        lea eax, [rbx + r8]
        sub eax, edx
        not edx
        add edx, eax
objtool_LBB56_15:
        mov eax, edx
        mov al, byte[rsi + rax]
        mov byte[rdi], al
        inc rdi
        inc r8d
        jmp objtool_LBB56_11
objtool_LBB56_12:
        add r10d, r9d
        jmp objtool_LBB56_9
objtool_LBB56_1:
        mov eax, dword[reverse_group]
        test rax, rax
        je objtool_LBB56_17
        xor edx, edx
        push -1
        pop r8
objtool_LBB56_3:
        cmp edx, ecx
        jae objtool_LBB56_16
        mov r10, rax
        mov r9, rax
objtool_LBB56_5:
        sub r9, 1
        jb objtool_LBB56_6
        add r10d, r8d
        mov r10b, byte[rsi + r10]
        mov byte[rdi], r10b
        inc rdi
        mov r10, r9
        jmp objtool_LBB56_5
objtool_LBB56_6:
        add edx, eax
        add r8, rax
        jmp objtool_LBB56_3
objtool_LBB56_16:
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB56_17:
        mov edx, ecx
        pop rbx
        pop r14
        pop rbp
        jmp memcpy
ihex_record:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15d, ecx
        mov r14, rdx
        mov ebx, esi
        mov r12d, edi
        lea edi, [2*r15 + 13]
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB57_1
        mov rcx, qword[result_bytes]
        mov eax, eax
        add rax, rcx
        add rax, 9
        mov byte[rax - 9], 58
        mov edx, r15d
        shr edx, 4
        and edx, 15
        lea rcx, [ihex_byte.digits]
        mov dl, byte[rdx + rcx]
        mov byte[rax - 8], dl
        mov edx, r15d
        mov esi, edx
        and esi, 15
        mov sil, byte[rsi + rcx]
        mov byte[rax - 7], sil
        mov esi, ebx
        shr esi, 8
        mov edi, ebx
        shr edi, 12
        and edi, 15
        mov dil, byte[rdi + rcx]
        mov byte[rax - 6], dil
        mov edi, ebx
        mov r8d, ebx
        add ebx, r12d
        add ebx, esi
        and esi, 15
        mov sil, byte[rsi + rcx]
        mov byte[rax - 5], sil
        shr edi, 4
        and edi, 15
        mov sil, byte[rdi + rcx]
        mov byte[rax - 4], sil
        and r8d, 15
        mov sil, byte[r8 + rcx]
        mov byte[rax - 3], sil
        mov esi, r12d
        shr esi, 4
        and esi, 15
        mov sil, byte[rsi + rcx]
        mov byte[rax - 2], sil
        and r12d, 15
        mov sil, byte[r12 + rcx]
        mov byte[rax - 1], sil
        add ebx, r15d
        xor esi, esi
objtool_LBB57_3:
        cmp rdx, rsi
        je objtool_LBB57_4
        movzx edi, byte[r14 + rsi]
        add ebx, edi
        mov r8d, edi
        shr r8d, 4
        mov r8b, byte[r8 + rcx]
        mov byte[rax + 2*rsi], r8b
        and edi, 15
        mov dil, byte[rdi + rcx]
        mov byte[rax + 2*rsi + 1], dil
        inc rsi
        jmp objtool_LBB57_3
objtool_LBB57_4:
        neg ebx
        mov edx, ebx
        shr edx, 4
        and edx, 15
        mov dl, byte[rdx + rcx]
        mov byte[rax + 2*rsi], dl
        and ebx, 15
        mov cl, byte[rbx + rcx]
        mov byte[rax + 2*rsi + 1], cl
        mov word[rax + 2*rsi + 2], 2573
        push 1
        pop rax
        jmp objtool_LBB57_5
objtool_LBB57_1:
        xor eax, eax
objtool_LBB57_5:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
reserve:
        push -1
        pop rax
        cmp rsi, 67108864
        ja objtool_LBB58_7
        cmp rsi, 1
        adc rsi, 0
        mov ecx, dword[used]
        mov edx, 4294967295
        add rdx, rsi
        add rdx, rcx
        neg rsi
        and rsi, rdx
        cmp esi, 67108864
        ja objtool_LBB58_7
        mov edx, 67108864
        sub edx, esi
        cmp rdx, rdi
        jb objtool_LBB58_7
        push rbp
        mov rbp, rsp
        mov edx, ecx
        add rcx, qword[result_bytes]
        mov eax, esi
        sub eax, edx
        xor edx, edx
objtool_LBB58_4:
        cmp rax, rdx
        je objtool_LBB58_6
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB58_4
objtool_LBB58_6:
        mov eax, esi
        add eax, edi
        mov dword[used], eax
        mov eax, esi
        pop rbp
objtool_LBB58_7:
        ret
section_tables:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[sec_count]
        mov eax, dword[add_count]
        cmp byte[editing], 0
        jne objtool_LBB59_2
        test eax, eax
        je objtool_LBB59_3
objtool_LBB59_2:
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
objtool_LBB59_3:
        imul edi, ebx, 161
        call section_workspace
        test eax, eax
        je objtool_LBB59_4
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
objtool_LBB59_6:
        cmp rdi, 64
        je objtool_LBB59_8
        mov byte[rsi + rdi], 0
        inc rdi
        jmp objtool_LBB59_6
objtool_LBB59_8:
        lea rcx, [rcx + 8*rcx]
        xor esi, esi
objtool_LBB59_9:
        cmp rcx, rsi
        je objtool_LBB59_11
        mov byte[rdx + rsi], 0
        inc rsi
        jmp objtool_LBB59_9
objtool_LBB59_11:
        and qword[rax], 0
        push 1
        pop rax
        jmp objtool_LBB59_12
objtool_LBB59_4:
        xor eax, eax
objtool_LBB59_12:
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
        jb objtool_LBB60_5
        xor ebx, ebx
        cmp edi, 169449922
        ja objtool_LBB60_6
        mov rax, qword[section_workspace.large]
        test rax, rax
        jne objtool_LBB60_4
        mov edi, 169449922
        call workspace
        mov qword[section_workspace.large], rax
        test rax, rax
        je objtool_LBB60_6
objtool_LBB60_4:
        mov qword[sections], rax
objtool_LBB60_5:
        mov ebx, r14d
objtool_LBB60_6:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
elf_section:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov rsi, qword[source_bytes]
        mov eax, eax
        add rsi, qword[hdr+40]
        cmp dword[elf32], 0
        je objtool_LBB61_2
        imul rax, rax, 40
        mov rcx, qword[rsi + rax]
        mov rdx, qword[rsi + rax + 24]
        movsd xmm0, qword[rsi + rax + 8]
        xorps xmm1, xmm1
        unpcklps xmm0, xmm1
        movsd xmm2, qword[rsi + rax + 16]
        unpcklps xmm2, xmm1
        movsd xmm3, qword[rsi + rax + 32]
        unpcklps xmm3, xmm1
        mov qword[rdi], rcx
        movups dqword[rdi + 8], xmm0
        movups dqword[rdi + 24], xmm2
        mov qword[rdi + 40], rdx
        movups dqword[rdi + 48], xmm3
        pop rbp
        ret
objtool_LBB61_2:
        shl rax, 6
        add rsi, rax
        push 64
        pop rdx
        pop rbp
        jmp memcpy
strings:
        xor eax, eax
        cmp dword[sec_count], edi
        jbe objtool_LBB62_6
        push rbp
        mov rbp, rsp
        mov rdx, qword[sections]
        mov ecx, edi
        mov rsi, rcx
        shl rsi, 6
        cmp dword[rdx + rsi + 4], 3
        jne objtool_LBB62_5
        mov rdx, qword[rdx + rsi + 32]
        test rdx, rdx
        je objtool_LBB62_5
        mov rsi, qword[payload]
        mov rcx, qword[rsi + 8*rcx]
        cmp byte[rcx], 0
        jne objtool_LBB62_5
        xor eax, eax
        cmp byte[rcx + rdx - 1], 0
        sete al
objtool_LBB62_5:
        pop rbp
objtool_LBB62_6:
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
        jae objtool_LBB63_2
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB63_2:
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
object_symbol:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edx, esi
        mov rbx, rdi
        mov rax, qword[payload]
        cmp dword[elf32], 0
        mov ecx, dword[symtab]
        setne dil
        cmp dword[input_format], 1
        mov rsi, qword[rax + 8*rcx]
        setne al
        and al, dil
        movzx ecx, al
        mov rdi, rbx
        call read_symbol
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
addrsig_next:
        push rbp
        mov rbp, rsp
        xor eax, eax
        push -1
        pop rdx
        xor ecx, ecx
objtool_LBB65_1:
        cmp ecx, 21
        ja objtool_LBB65_2
        mov r8, qword[rdi]
        cmp r8, rsi
        jae objtool_LBB65_2
        lea r9, [r8 + 1]
        mov qword[rdi], r9
        movzx r8d, byte[r8]
        mov r9d, r8d
        and r9d, 127
        shl r9d, cl
        or eax, r9d
        add ecx, 7
        test r8b, r8b
        js objtool_LBB65_1
        jmp objtool_LBB65_5
objtool_LBB65_2:
        mov eax, edx
objtool_LBB65_5:
        pop rbp
        ret
elf_reloc:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        cmp dword[elf32], 0
        mov rcx, qword[payload]
        mov esi, esi
        mov rcx, qword[rcx + 8*rsi]
        mov edx, edx
        je objtool_LBB66_1
        mov rdi, qword[sections]
        shl rsi, 6
        imul rdx, qword[rdi + rsi + 56]
        mov esi, dword[rcx + rdx]
        mov ecx, dword[rcx + rdx + 4]
        mov qword[rax], rsi
        movzx edx, cl
        shr ecx, 8
        shl rcx, 32
        or rdx, rcx
        mov qword[rax + 8], rdx
        and qword[rax + 16], 0
        pop rbp
        ret
objtool_LBB66_1:
        imul rdx, rdx, 24
        mov rsi, qword[rcx + rdx + 16]
        mov qword[rax + 16], rsi
        movups xmm0, dqword[rcx + rdx]
        movups dqword[rax], xmm0
        pop rbp
        ret
reloc_width:
        push rbp
        mov rbp, rsp
        cmp dword[elf32], 0
        je objtool_LBB67_12
        xor eax, eax
        test edi, edi
        je objtool_LBB67_37
        cmp edi, 40
        je objtool_LBB67_37
        mov ecx, edi
        and ecx, -2
        cmp ecx, 20
        je objtool_LBB67_35
        cmp ecx, 22
        je objtool_LBB67_34
        cmp edi, 41
        je objtool_LBB67_32
        push 4
        pop rax
        cmp edi, 5
        jb objtool_LBB67_37
        je objtool_LBB67_9
        cmp edi, 12
        jb objtool_LBB67_37
objtool_LBB67_9:
        cmp edi, 28
        ja objtool_LBB67_11
        mov edx, 286244864
        bt edx, edi
        jb objtool_LBB67_37
objtool_LBB67_11:
        and edi, -8
        cmp ecx, 42
        push 4
        pop rcx
        mov eax, 67108865
        cmove eax, ecx
        cmp edi, 32
        cmove eax, ecx
        jmp objtool_LBB67_37
objtool_LBB67_12:
        lea eax, [rdi - 19]
        cmp eax, 5
        jb objtool_LBB67_33
        lea eax, [rdi - 27]
        cmp eax, 5
        jb objtool_LBB67_32
        lea eax, [rdi - 2]
        cmp eax, 3
        jb objtool_LBB67_33
        lea eax, [rdi - 6]
        cmp eax, 3
        jb objtool_LBB67_32
        lea eax, [rdi - 9]
        cmp eax, 3
        jb objtool_LBB67_33
        lea eax, [rdi - 16]
        cmp eax, 3
        jb objtool_LBB67_32
        lea eax, [rdi - 41]
        cmp eax, 3
        jb objtool_LBB67_33
        lea eax, [rdi - 12]
        cmp eax, 2
        jb objtool_LBB67_35
        lea eax, [rdi - 14]
        cmp eax, 2
        jb objtool_LBB67_34
        lea eax, [rdi - 24]
        cmp eax, 2
        jb objtool_LBB67_32
        lea eax, [rdi - 37]
        cmp eax, 2
        jb objtool_LBB67_32
        xor eax, eax
        test edi, edi
        je objtool_LBB67_37
        cmp edi, 1
        je objtool_LBB67_32
        cmp edi, 26
        je objtool_LBB67_33
        cmp edi, 32
        je objtool_LBB67_33
        cmp edi, 33
        je objtool_LBB67_32
        cmp edi, 34
        je objtool_LBB67_33
        cmp edi, 35
        je objtool_LBB67_37
        cmp edi, 36
        jne objtool_LBB67_38
        push 16
        jmp objtool_LBB67_36
objtool_LBB67_32:
        push 8
        jmp objtool_LBB67_36
objtool_LBB67_33:
        push 4
        jmp objtool_LBB67_36
objtool_LBB67_34:
        push 1
        jmp objtool_LBB67_36
objtool_LBB67_35:
        push 2
objtool_LBB67_36:
        pop rax
objtool_LBB67_37:
        pop rbp
        ret
objtool_LBB67_38:
        mov eax, 67108865
        jmp objtool_LBB67_37
symbol_section:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov ebx, edi
        lea r14, [rbp - 40]
        mov rdi, r14
        mov esi, ebx
        call object_symbol
        movzx eax, word[r14 + 6]
        cmp ax, -1
        je objtool_LBB68_1
        xor ecx, ecx
        cmp ax, -256
        cmovae eax, ecx
        movzx eax, ax
        jmp objtool_LBB68_3
objtool_LBB68_1:
        mov rax, qword[payload]
        mov ecx, dword[shndx]
        mov rax, qword[rax + 8*rcx]
        shl ebx, 2
        mov eax, dword[rax + rbx]
objtool_LBB68_3:
        add rsp, 32
        pop rbx
        pop r14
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
        jne objtool_LBB69_11
        cmp byte[only], 1
        jne objtool_LBB69_3
        xor r14d, r14d
        xor edi, edi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB69_11
objtool_LBB69_3:
        lea rsi, [objtool_L_str_274]
        mov rdi, rbx
        call starts
        mov r14b, 1
        test eax, eax
        jne objtool_LBB69_8
        lea rsi, [objtool_L_str_273]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB69_8
        lea rsi, [objtool_L_str_275]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB69_8
        lea rsi, [objtool_L_str_286]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB69_8
        lea rsi, [objtool_L_str_287]
        mov rdi, rbx
        call same
        test eax, eax
        setne r14b
objtool_LBB69_8:
        mov r15d, dword[dwo]
        test r15d, r15d
        je objtool_LBB69_10
        lea rsi, [objtool_L_str_288]
        mov rdi, rbx
        call ends
        test eax, eax
        sete cl
        xor r14b, 1
        or r14b, cl
        cmp r15d, 2
        movzx r14d, r14b
        cmove r14d, eax
        jmp objtool_LBB69_11
objtool_LBB69_10:
        and r14b, byte[debug]
        xor r14b, 1
        movzx r14d, r14b
objtool_LBB69_11:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
mapped_span:
        push rbp
        mov rbp, rsp
        xor eax, eax
objtool_LBB70_1:
        cmp eax, esi
        jae objtool_LBB70_5
        lea r8d, [rax + rsi]
        shr r8d, 1
        imul r9, r8, 56
        cmp qword[rdi + r9 + 16], rdx
        ja objtool_LBB70_3
        inc r8d
        mov eax, r8d
        jmp objtool_LBB70_1
objtool_LBB70_3:
        mov esi, r8d
        jmp objtool_LBB70_1
objtool_LBB70_5:
        test eax, eax
        je objtool_LBB70_6
        mov eax, eax
        imul rax, rax, 56
        mov rsi, qword[rdi + rax - 16]
        sub rsi, rcx
        jae objtool_LBB70_8
objtool_LBB70_6:
        xor eax, eax
        jmp objtool_LBB70_9
objtool_LBB70_8:
        add rdi, rax
        sub rdx, qword[rdi - 40]
        add rdi, -56
        xor eax, eax
        cmp rdx, rsi
        cmovbe rax, rdi
objtool_LBB70_9:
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
        je objtool_LBB71_8
        cmp qword[rcx + rdx + 32], 0
        je objtool_LBB71_8
        cmp byte[only], 0
        jne objtool_LBB71_4
        test byte[rcx + rdx + 8], 2
        je objtool_LBB71_8
objtool_LBB71_4:
        cmp dword[shstrings], edi
        je objtool_LBB71_8
        cmp dword[symtab], edi
        je objtool_LBB71_8
        cmp dword[strtab], edi
        je objtool_LBB71_8
        cmp dword[shndx], edi
        je objtool_LBB71_8
        mov rcx, qword[names]
        mov rdi, qword[rcx + 8*rax]
        pop rbp
        jmp selected
objtool_LBB71_8:
        xor eax, eax
        pop rbp
        ret
place_section:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 48], rsi
        mov r12, rdi
        mov rax, qword[section_adjust]
        mov qword[rbp - 56], rax
        mov r13b, byte[section_adjust+8]
        mov eax, dword[address_count]
        lea ebx, [rax + 1]
        imul rax, rax, 24
        lea rcx, [addresses]
        lea r15, [rax + rcx]
        add r15, 18
        push 1
        pop r14
objtool_LBB72_1:
        dec ebx
        test ebx, ebx
        jle objtool_LBB72_2
        mov rdi, qword[r15 - 42]
        add r15, -24
        mov rsi, r12
        call pattern_match
        test eax, eax
        je objtool_LBB72_1
        mov byte[r15], 1
        mov r13b, byte[r15 - 2]
        mov rsi, qword[r15 - 10]
        cmp r13b, 61
        jne objtool_LBB72_3
        mov rbx, qword[rbp - 48]
        mov qword[rbx + 16], rsi
        jmp objtool_LBB72_9
objtool_LBB72_2:
        mov rsi, qword[rbp - 56]
objtool_LBB72_3:
        test r13b, r13b
        je objtool_LBB72_11
        movzx edx, r13b
        cmp edx, 61
        mov rbx, qword[rbp - 48]
        je objtool_LBB72_9
        lea rdi, [rbx + 16]
        call adjust
        test eax, eax
        je objtool_LBB72_10
objtool_LBB72_9:
        mov rax, qword[rbx + 16]
        add rax, qword[rbx + 32]
        jae objtool_LBB72_11
objtool_LBB72_10:
        lea rax, [objtool_L_str_289]
        mov qword[address_error], rax
        xor r14d, r14d
objtool_LBB72_11:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
relocation_table:
        push rbp
        mov rbp, rsp
        push rbx
        mov r11d, dword[rdx + 24]
        movzx ebx, word[rdx + 32]
        test byte[rdx + 39], 1
        jne objtool_LBB73_1
        test ebx, ebx
        je objtool_LBB73_13
objtool_LBB73_9:
        xor r10d, r10d
        cmp r11d, ecx
        jb objtool_LBB73_15
        sub esi, r11d
        jb objtool_LBB73_15
        xor r10d, r10d
        push 10
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp ebx, eax
        jbe objtool_LBB73_14
        jmp objtool_LBB73_15
objtool_LBB73_1:
        mov eax, esi
        sub eax, r11d
        setb dl
        xor r10d, r10d
        cmp ebx, 65535
        jne objtool_LBB73_15
        cmp r11d, ecx
        jb objtool_LBB73_15
        test dl, dl
        jne objtool_LBB73_15
        cmp eax, 10
        jb objtool_LBB73_15
        mov ebx, dword[rdi + r11]
        cmp ebx, 65536
        jb objtool_LBB73_15
        cmp dword[rdi + r11 + 4], 0
        jne objtool_LBB73_15
        cmp word[rdi + r11 + 8], 0
        jne objtool_LBB73_15
        dec ebx
        add r11d, 10
        jmp objtool_LBB73_9
objtool_LBB73_13:
        xor ebx, ebx
objtool_LBB73_14:
        mov dword[r8], r11d
        mov dword[r9], ebx
        push 1
        pop r10
objtool_LBB73_15:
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
        je objtool_LBB74_1
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB74_8
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB74_5
        mov rbx, qword[rax + 16]
objtool_LBB74_5:
        cmp qword[symbol_prefix], 0
        je objtool_LBB74_8
        mov rdi, rbx
        call length
        inc eax
        mov edi, dword[prefix_len]
        mov ecx, 67108864
        sub ecx, edi
        cmp eax, ecx
        jbe objtool_LBB74_7
objtool_LBB74_1:
        xor ebx, ebx
objtool_LBB74_8:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB74_7:
        mov r14, qword[name_buffer]
        add rdi, r14
        mov edx, eax
        mov rsi, rbx
        call memcpy
        mov rbx, r14
        jmp objtool_LBB74_8
reserve_name:
        push 1
        pop rax
        cmp byte[renaming], 1
        jne objtool_LBB75_14
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB75_13
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB75_4
        mov byte[rax + 44], 1
        movzx ecx, byte[rax + 45]
objtool_LBB75_11:
        mov dword[name_conflict], ecx
        jmp objtool_LBB75_12
objtool_LBB75_4:
        mov eax, dword[rule_count]
        xor r14d, r14d
        test eax, eax
        cmovle eax, r14d
        imul r12, rax, 48
        lea r15, [rules]
objtool_LBB75_5:
        cmp r12, r14
        je objtool_LBB75_9
        cmp dword[r14 + r15], 6
        jne objtool_LBB75_8
        mov rdi, qword[r14 + r15 + 16]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB75_10
objtool_LBB75_8:
        add r14, 48
        jmp objtool_LBB75_5
objtool_LBB75_9:
        mov ecx, dword[name_conflict]
objtool_LBB75_12:
        xor eax, eax
        test ecx, ecx
        sete al
objtool_LBB75_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
objtool_LBB75_14:
        ret
objtool_LBB75_10:
        mov byte[r14 + r15 + 45], 1
        movzx ecx, byte[r14 + r15 + 44]
        jmp objtool_LBB75_11
coff_put_name:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r13d, r8d
        mov dword[rbp - 52], ecx
        mov r12, rdx
        mov r15, rsi
        mov rbx, rdi
        test rsi, rsi
        je objtool_LBB76_1
        mov rdi, r15
        call length
        mov r14d, eax
        jmp objtool_LBB76_3
objtool_LBB76_1:
        xor r14d, r14d
objtool_LBB76_3:
        mov qword[rbp - 48], r12
        mov rdi, r12
        call length
        mov r12d, eax
        xor eax, eax
objtool_LBB76_4:
        cmp rax, 8
        je objtool_LBB76_6
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB76_4
objtool_LBB76_6:
        test r13d, r13d
        je objtool_LBB76_14
        test byte[short_coff_sections], 1
        je objtool_LBB76_14
        test r14d, r14d
        mov rax, r15
        cmove rax, qword[rbp - 48]
        cmp byte[rax], 47
        jne objtool_LBB76_10
        lea rax, [objtool_L_str_302]
        mov qword[transform_error], rax
        jmp objtool_LBB76_22
objtool_LBB76_14:
        lea eax, [r12 + r14]
        cmp eax, 8
        ja objtool_LBB76_21
        test r13d, r13d
        je objtool_LBB76_17
        test r14d, r14d
        mov rax, r15
        cmove rax, qword[rbp - 48]
        cmp byte[rax], 47
        jne objtool_LBB76_17
objtool_LBB76_21:
        mov rdi, r15
        mov rsi, qword[rbp - 48]
        call add_prefixed
        test eax, eax
        js objtool_LBB76_22
        mov ecx, eax
        sub ecx, dword[rbp - 52]
        test r13d, r13d
        je objtool_LBB76_30
        push 1
        pop rdi
        push 10
        pop rsi
        mov eax, ecx
objtool_LBB76_25:
        cmp eax, 9
        jbe objtool_LBB76_26
        inc edi
        xor edx, edx
        div esi
        jmp objtool_LBB76_25
objtool_LBB76_22:
        xor r14d, r14d
        jmp objtool_LBB76_32
objtool_LBB76_10:
        push 8
        pop r13
        cmp r14d, r13d
        mov eax, r13d
        cmovb eax, r14d
        sub r13d, eax
        cmp r12d, r13d
        cmovb r13d, r12d
        mov r12d, eax
        test r14d, r14d
        je objtool_LBB76_12
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r12
        call memcpy
objtool_LBB76_12:
        push 1
        pop r14
        test r13d, r13d
        je objtool_LBB76_32
        add rbx, r12
        mov edx, r13d
        mov rdi, rbx
        mov rsi, qword[rbp - 48]
        call memcpy
        jmp objtool_LBB76_32
objtool_LBB76_17:
        test r14d, r14d
        je objtool_LBB76_18
        mov r14d, r14d
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r14
        call memcpy
        jmp objtool_LBB76_20
objtool_LBB76_26:
        xor r14d, r14d
        cmp edi, 8
        jae objtool_LBB76_32
        mov byte[rbx], 47
        mov edi, edi
        push 1
        pop r14
        mov r8, rdi
objtool_LBB76_28:
        sub r8, 1
        jb objtool_LBB76_32
        mov eax, ecx
        xor edx, edx
        div esi
        or dl, 48
        mov byte[rbx + rdi], dl
        mov rdi, r8
        mov ecx, eax
        jmp objtool_LBB76_28
objtool_LBB76_30:
        mov dword[rbx + 4], ecx
        jmp objtool_LBB76_31
objtool_LBB76_18:
        xor r14d, r14d
objtool_LBB76_20:
        add rbx, r14
        mov edx, r12d
        mov rdi, rbx
        mov rsi, qword[rbp - 48]
        call memcpy
objtool_LBB76_31:
        push 1
        pop r14
objtool_LBB76_32:
        mov eax, r14d
        add rsp, 24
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
        jbe objtool_LBB77_9
        cmp dword[shstrings], edi
        je objtool_LBB77_9
        cmp dword[symtab], edi
        je objtool_LBB77_9
        cmp dword[strtab], edi
        je objtool_LBB77_9
        cmp dword[shndx], edi
        je objtool_LBB77_9
        push rbp
        mov rbp, rsp
        mov rax, qword[alloc_prefix]
        test rax, rax
        je objtool_LBB77_7
        mov rcx, qword[sections]
        mov edx, edi
        shl rdx, 6
        test byte[rcx + rdx + 8], 2
        jne objtool_LBB77_8
objtool_LBB77_7:
        mov rax, qword[section_prefix]
objtool_LBB77_8:
        pop rbp
objtool_LBB77_9:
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
        je objtool_LBB78_6
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB78_6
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
        js objtool_LBB78_5
        mov r12d, eax
        mov rdi, r15
        call add_string
        test eax, eax
        js objtool_LBB78_5
        mov edi, r12d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov r13d, r12d
objtool_LBB78_5:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB78_6:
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
        js objtool_LBB79_2
        mov edi, r15d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
objtool_LBB79_2:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
symbol_name:
        mov esi, edi
        cmp dword[input_format], 1
        jne objtool_LBB80_2
        mov eax, esi
        lea rcx, [resource_name]
        mov rax, qword[rcx + 8*rax]
        ret
objtool_LBB80_2:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov rax, qword[payload]
        mov ecx, dword[strtab]
        mov r14, qword[rax + 8*rcx]
        lea rbx, [rbp - 40]
        mov rdi, rbx
        call object_symbol
        mov eax, dword[rbx]
        add rax, r14
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
send_bits:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 20]
        shl esi, cl
        or esi, dword[rdi + 16]
        mov dword[rdi + 16], esi
        add edx, ecx
        push 1
        pop rax
objtool_LBB81_1:
        mov dword[rdi + 20], edx
        cmp edx, 8
        jb objtool_LBB81_4
        mov rcx, qword[rdi]
        cmp rcx, qword[rdi + 8]
        je objtool_LBB81_3
        lea rdx, [rcx + 1]
        mov qword[rdi], rdx
        mov byte[rcx], sil
        mov esi, dword[rdi + 16]
        mov edx, dword[rdi + 20]
        shr esi, 8
        mov dword[rdi + 16], esi
        add edx, -8
        jmp objtool_LBB81_1
objtool_LBB81_3:
        xor eax, eax
objtool_LBB81_4:
        pop rbp
        ret
send_literal:
        push rbp
        mov rbp, rsp
        cmp esi, 143
        ja objtool_LBB82_4
        add esi, 48
objtool_LBB82_2:
        push 8
        jmp objtool_LBB82_3
objtool_LBB82_4:
        cmp esi, 255
        ja objtool_LBB82_6
        or esi, 256
        push 9
        jmp objtool_LBB82_3
objtool_LBB82_6:
        cmp esi, 279
        ja objtool_LBB82_8
        add esi, -256
        push 7
objtool_LBB82_3:
        pop rdx
        pop rbp
        jmp send_code
objtool_LBB82_8:
        add esi, -88
        jmp objtool_LBB82_2
send_code:
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor esi, esi
        mov ecx, edx
objtool_LBB83_1:
        sub ecx, 1
        jb objtool_LBB83_3
        mov r8d, eax
        and r8d, 1
        lea esi, [r8 + 2*rsi]
        shr eax, 1
        jmp objtool_LBB83_1
objtool_LBB83_3:
        pop rbp
        jmp send_bits
objtool_L_str:
        db 115,116,114,105,112,0
objtool_L_str_1:
        db 111,98,106,99,111,112,121,0
objtool_L_str_2:
        db 119,111,117,108,100,32,114,101,112,108,97,99,101,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
objtool_L_str_3:
        db 58,32,0
objtool_L_str_4:
        db 13,10,0
objtool_L_str_5:
        db 32,40,75,111,108,105,98,114,105,79,83,54,52,32,69,76,70,51,50,47,69,76,70,54,52,41,13,10,0
objtool_L_str_6:
        db 32,116,97,114,103,101,116,115,32,102,111,114,32,105,51,56,54,32,97,110,100,32,105,51,56,54,58,120,56,54,45,54,52,13,10,32,32,101,108,102,51,50,45,105,51,56,54,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,76,70,51,50,32,114,101,108,111,99,97,116,97,98,108,101,32,111,98,106,101,99,116,115,13,10,32,32,101,108,102,51,50,45,105,51,56,54,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,108,105,110,107,101,100,32,105,109,97,103,101,32,115,116,114,105,112,112,105,110,103,13,10,32,32,101,108,102,54,52,45,120,56,54,45,54,52,32,32,32,32,32,32,32,32,32,32,32,32,32,69,76,70,54,52,32,114,101,108,111,99,97,116,97,98,108,101,32,111,98,106,101,99,116,115,13,10,32,32,112,101,45,105,51,56,54,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,51,56,54,32,67,79,70,70,32,111,98,106,101,99,116,115,32,97,110,100,32,66,105,103,79,98,106,13,10,32,32,112,101,45,120,56,54,45,54,52,44,32,112,101,105,45,120,56,54,45,54,52,32,32,32,32,65,77,68,54,52,32,67,79,70,70,32,111,98,106,101,99,116,115,32,97,110,100,32,66,105,103,79,98,106,13,10,32,32,98,105,110,97,114,121,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,114,97,119,32,98,121,116,101,115,13,10,0
objtool_L_str_7:
        db 32,32,101,108,102,51,50,45,105,51,56,54,44,32,101,108,102,54,52,45,120,56,54,45,54,52,32,108,105,110,107,101,100,32,105,109,97,103,101,32,101,120,116,114,97,99,116,105,111,110,13,10,32,32,112,101,105,45,105,51,56,54,44,32,112,101,105,45,120,56,54,45,54,52,32,32,32,32,32,80,69,51,50,32,97,110,100,32,80,69,51,50,43,32,105,109,97,103,101,115,13,10,32,32,105,104,101,120,44,32,115,114,101,99,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,102,105,114,109,119,97,114,101,32,114,101,99,111,114,100,115,13,10,0
objtool_L_str_8:
        db 115,116,114,105,112,32,91,45,115,124,45,83,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,93,32,91,45,111,32,102,105,108,101,93,32,111,98,106,101,99,116,46,46,46,13,10,0
objtool_L_str_9:
        db 111,98,106,99,111,112,121,32,91,45,73,32,98,105,110,97,114,121,93,32,91,45,79,32,98,105,110,97,114,121,124,101,108,102,51,50,45,105,51,56,54,124,101,108,102,54,52,45,120,56,54,45,54,52,93,32,105,110,112,117,116,32,91,111,117,116,112,117,116,93,13,10,32,32,45,79,32,105,104,101,120,32,91,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,93,32,32,32,45,73,32,105,104,101,120,32,45,79,32,98,105,110,97,114,121,13,10,32,32,45,79,32,115,114,101,99,32,91,45,45,115,114,101,99,45,108,101,110,32,98,121,116,101,115,93,32,91,45,45,115,114,101,99,45,102,111,114,99,101,83,51,93,32,91,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,93,13,10,32,32,45,73,32,115,114,101,99,32,45,79,32,98,105,110,97,114,121,124,105,104,101,120,124,115,114,101,99,13,10,32,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,99,111,117,110,116,32,32,32,45,105,32,115,116,114,105,100,101,32,45,98,32,98,121,116,101,32,91,45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,32,119,105,100,116,104,93,13,10,32,32,45,45,103,97,112,45,102,105,108,108,32,98,121,116,101,32,32,32,45,45,112,97,100,45,116,111,32,101,110,100,45,97,100,100,114,101,115,115,13,10,32,32,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,32,32,32,45,45,99,104,97,110,103,101,45,115,116,97,114,116,32,100,101,108,116,97,32,32,32,45,45,99,104,97,110,103,101,45,97,100,100,114,101,115,115,101,115,32,100,101,108,116,97,13,10,32,32,45,45,97,100,106,117,115,116,45,115,116,97,114,116,32,100,101,108,116,97,32,32,32,45,45,97,100,106,117,115,116,45,118,109,97,32,100,101,108,116,97,13,10,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,97,100,100,114,101,115,115,32,110,97,109,101,123,61,124,43,124,45,125,118,97,108,117,101,32,32,32,45,45,110,111,45,99,104,97,110,103,101,45,119,97,114,110,105,110,103,115,13,10,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,32,40,69,76,70,41,32,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,32,40,98,105,110,97,114,121,41,13,10,32,32,45,106,32,115,101,99,116,105,111,110,32,32,32,45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,32,111,108,100,61,110,101,119,91,44,102,108,97,103,115,93,32,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,32,111,108,100,61,110,101,119,13,10,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,32,102,105,108,101,32,32,32,45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,32,112,114,101,102,105,120,13,10,32,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,108,111,99,97,108,124,103,108,111,98,97,108,124,119,101,97,107,93,91,44,102,117,110,99,116,105,111,110,124,111,98,106,101,99,116,93,91,44,98,101,102,111,114,101,61,110,97,109,101,93,13,10,32,32,45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,32,32,32,45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,13,10,32,32,45,45,108,111,110,103,45,115,101,99,116,105,111,110,45,110,97,109,101,115,32,101,110,97,98,108,101,124,100,105,115,97,98,108,101,124,107,101,101,112,32,32,40,67,79,70,70,41,13,10,32,32,45,45,115,117,98,115,121,115,116,101,109,32,110,97,109,101,91,58,109,97,106,111,114,91,46,109,105,110,111,114,93,93,32,32,40,80,69,32,105,109,97,103,101,115,41,13,10,32,32,45,45,115,116,97,99,107,32,114,101,115,101,114,118,101,91,44,99,111,109,109,105,116,93,32,32,32,45,45,104,101,97,112,32,114,101,115,101,114,118,101,91,44,99,111,109,109,105,116,93,32,32,40,80,69,32,105,109,97,103,101,115,41,13,10,32,32,45,76,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,13,10,32,32,45,71,32,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,87,32,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,119,101,97,107,101,110,13,10,32,32,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,32,110,97,109,101,13,10,32,32,45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,115,121,109,98,111,108,115,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,124,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,97,100,100,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,13,10,32,32,45,45,101,120,116,114,97,99,116,45,115,121,109,98,111,108,32,32,40,107,101,101,112,32,115,121,109,98,111,108,115,32,119,105,116,104,111,117,116,32,115,101,99,116,105,111,110,32,100,97,116,97,32,111,114,32,114,101,108,111,99,97,116,105,111,110,115,41,13,10,32,32,45,45,101,120,116,114,97,99,116,45,100,119,111,32,32,40,114,101,116,97,105,110,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,32,111,110,108,121,41,13,10,32,32,45,45,99,111,109,112,114,101,115,115,45,100,101,98,117,103,45,115,101,99,116,105,111,110,115,91,61,122,108,105,98,124,122,108,105,98,45,103,97,98,105,124,122,108,105,98,45,103,110,117,124,110,111,110,101,93,13,10,32,32,45,45,100,101,99,111,109,112,114,101,115,115,45,100,101,98,117,103,45,115,101,99,116,105,111,110,115,32,32,40,69,76,70,32,122,108,105,98,32,68,87,65,82,70,41,13,10,32,32,45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,32,102,105,108,101,13,10,32,32,45,45,100,117,109,112,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,32,110,97,109,101,61,102,108,97,103,115,13,10,0
objtool_L_str_10:
        db 32,32,45,111,44,32,45,45,111,117,116,112,117,116,45,102,105,108,101,32,102,105,108,101,32,32,32,119,114,105,116,101,32,111,110,101,32,111,98,106,101,99,116,32,116,111,32,102,105,108,101,13,10,0
objtool_L_str_11:
        db 32,32,45,70,44,32,45,45,116,97,114,103,101,116,32,102,111,114,109,97,116,32,32,32,115,101,116,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,32,116,111,103,101,116,104,101,114,32,32,32,45,45,105,110,102,111,32,108,105,115,116,115,32,116,97,114,103,101,116,115,13,10,32,32,64,102,105,108,101,32,32,114,101,97,100,32,111,112,116,105,111,110,115,32,97,110,100,32,111,112,101,114,97,110,100,115,32,102,114,111,109,32,97,32,114,101,115,112,111,110,115,101,32,102,105,108,101,13,10,32,32,45,103,32,32,45,120,32,32,45,88,32,32,45,82,32,115,101,99,116,105,111,110,32,32,45,78,32,115,121,109,98,111,108,32,32,45,75,32,115,121,109,98,111,108,32,32,45,45,107,101,101,112,45,102,105,108,101,45,115,121,109,98,111,108,115,32,32,45,118,13,10,32,32,45,112,32,32,45,45,112,114,101,115,101,114,118,101,45,100,97,116,101,115,32,32,40,99,111,112,121,32,97,99,99,101,115,115,32,100,97,116,101,32,97,110,100,32,109,111,100,105,102,105,99,97,116,105,111,110,32,116,105,109,101,41,13,10,32,32,45,119,32,32,45,45,119,105,108,100,99,97,114,100,32,32,40,101,110,97,98,108,101,32,115,121,109,98,111,108,32,112,97,116,116,101,114,110,115,44,32,33,32,101,120,99,108,117,100,101,115,32,109,97,116,99,104,101,115,41,13,10,32,32,45,45,115,116,114,105,112,45,100,119,111,32,32,40,114,101,109,111,118,101,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,41,13,10,32,32,45,45,111,110,108,121,45,107,101,101,112,45,100,101,98,117,103,32,32,40,119,114,105,116,101,32,97,32,115,101,112,97,114,97,116,101,32,69,76,70,32,100,101,98,117,103,32,111,98,106,101,99,116,41,13,10,32,32,45,68,32,32,45,85,32,32,40,101,110,97,98,108,101,32,111,114,32,100,105,115,97,98,108,101,32,100,101,116,101,114,109,105,110,105,115,116,105,99,32,97,114,99,104,105,118,101,32,104,101,97,100,101,114,115,41,13,10,0
objtool_L_str_12:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,13,10,0
objtool_L_str_13:
        db 114,101,110,97,109,101,32,116,97,114,103,101,116,32,97,108,114,101,97,100,121,32,105,110,32,117,115,101,0
objtool_L_str_14:
        db 111,98,106,99,111,112,121,58,32,115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,32,110,111,116,32,97,112,112,108,105,101,100,58,32,0
objtool_L_str_15:
        db 105,110,118,97,108,105,100,32,114,101,115,112,111,110,115,101,32,112,97,116,104,0
objtool_L_str_16:
        db 114,101,99,117,114,115,105,118,101,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
objtool_L_str_17:
        db 117,110,114,101,97,100,97,98,108,101,32,111,114,32,111,118,101,114,115,105,122,101,100,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
objtool_L_str_18:
        db 116,111,111,32,109,97,110,121,32,114,101,115,112,111,110,115,101,32,102,105,108,101,115,0
objtool_L_str_19:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,114,101,115,112,111,110,115,101,32,102,105,108,101,115,0
objtool_L_str_20:
        db 99,97,110,110,111,116,32,114,101,97,100,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
objtool_L_str_21:
        db 78,85,76,32,105,110,32,114,101,115,112,111,110,115,101,32,102,105,108,101,0
objtool_L_str_22:
        db 100,97,110,103,108,105,110,103,32,114,101,115,112,111,110,115,101,32,101,115,99,97,112,101,0
objtool_L_str_23:
        db 105,110,118,97,108,105,100,32,114,101,115,112,111,110,115,101,32,97,114,103,117,109,101,110,116,0
objtool_L_str_24:
        db 116,111,111,32,109,97,110,121,32,97,114,103,117,109,101,110,116,115,0
objtool_L_str_25:
        db 48,58,0
objtool_L_str_26:
        db 45,45,0
objtool_L_str_27:
        db 45,45,104,101,108,112,0
objtool_L_str_28:
        db 45,104,0
objtool_L_str_29:
        db 45,45,118,101,114,115,105,111,110,0
objtool_L_str_30:
        db 45,86,0
objtool_L_str_31:
        db 45,45,105,110,102,111,0
objtool_L_str_32:
        db 45,45,119,105,108,100,99,97,114,100,0
objtool_L_str_33:
        db 45,45,118,101,114,98,111,115,101,0
objtool_L_str_34:
        db 45,45,112,114,101,115,101,114,118,101,45,100,97,116,101,115,0
objtool_L_str_35:
        db 45,45,100,101,99,111,109,112,114,101,115,115,45,100,101,98,117,103,45,115,101,99,116,105,111,110,115,0
objtool_L_str_36:
        db 45,45,99,111,109,112,114,101,115,115,45,100,101,98,117,103,45,115,101,99,116,105,111,110,115,0
objtool_L_str_37:
        db 122,108,105,98,0
objtool_L_str_38:
        db 122,108,105,98,45,103,97,98,105,0
objtool_L_str_39:
        db 122,108,105,98,45,103,110,117,0
objtool_L_str_40:
        db 110,111,110,101,0
objtool_L_str_41:
        db 45,45,115,114,101,99,45,102,111,114,99,101,83,51,0
objtool_L_str_42:
        db 45,45,99,104,97,110,103,101,45,119,97,114,110,105,110,103,115,0
objtool_L_str_43:
        db 45,45,97,100,106,117,115,116,45,119,97,114,110,105,110,103,115,0
objtool_L_str_44:
        db 45,45,110,111,45,99,104,97,110,103,101,45,119,97,114,110,105,110,103,115,0
objtool_L_str_45:
        db 45,45,110,111,45,97,100,106,117,115,116,45,119,97,114,110,105,110,103,115,0
objtool_L_str_46:
        db 45,45,101,110,97,98,108,101,45,100,101,116,101,114,109,105,110,105,115,116,105,99,45,97,114,99,104,105,118,101,115,0
objtool_L_str_47:
        db 45,45,100,105,115,97,98,108,101,45,100,101,116,101,114,109,105,110,105,115,116,105,99,45,97,114,99,104,105,118,101,115,0
objtool_L_str_48:
        db 45,45,101,120,116,114,97,99,116,45,115,121,109,98,111,108,0
objtool_L_str_49:
        db 45,45,115,116,114,105,112,45,100,119,111,0
objtool_L_str_50:
        db 45,45,101,120,116,114,97,99,116,45,100,119,111,0
objtool_L_str_51:
        db 45,45,111,110,108,121,45,107,101,101,112,45,100,101,98,117,103,0
objtool_L_str_52:
        db 45,45,115,116,114,105,112,45,97,108,108,0
objtool_L_str_53:
        db 45,45,115,116,114,105,112,45,100,101,98,117,103,0
objtool_L_str_54:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,0
objtool_L_str_55:
        db 45,45,107,101,101,112,45,102,105,108,101,45,115,121,109,98,111,108,115,0
objtool_L_str_56:
        db 45,45,119,101,97,107,101,110,0
objtool_L_str_57:
        db 45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,0
objtool_L_str_58:
        db 45,45,100,105,115,99,97,114,100,45,97,108,108,0
objtool_L_str_59:
        db 45,45,100,105,115,99,97,114,100,45,108,111,99,97,108,115,0
objtool_L_str_60:
        db 45,45,114,101,109,111,118,101,45,115,101,99,116,105,111,110,0
objtool_L_str_61:
        db 45,45,115,116,114,105,112,45,115,121,109,98,111,108,0
objtool_L_str_62:
        db 45,45,107,101,101,112,45,115,121,109,98,111,108,0
objtool_L_str_63:
        db 45,45,111,110,108,121,45,115,101,99,116,105,111,110,0
objtool_L_str_64:
        db 45,45,116,97,114,103,101,116,0
objtool_L_str_65:
        db 45,45,102,111,114,109,97,116,0
objtool_L_str_66:
        db 45,45,105,110,112,117,116,45,116,97,114,103,101,116,0
objtool_L_str_67:
        db 45,45,105,110,112,117,116,45,102,111,114,109,97,116,0
objtool_L_str_68:
        db 45,45,111,117,116,112,117,116,45,116,97,114,103,101,116,0
objtool_L_str_69:
        db 45,45,111,117,116,112,117,116,45,102,111,114,109,97,116,0
objtool_L_str_70:
        db 45,45,111,117,116,112,117,116,45,102,105,108,101,0
objtool_L_str_71:
        db 45,45,108,111,110,103,45,115,101,99,116,105,111,110,45,110,97,109,101,115,0
objtool_L_str_72:
        db 45,45,115,117,98,115,121,115,116,101,109,0
objtool_L_str_73:
        db 45,45,115,116,97,99,107,0
objtool_L_str_74:
        db 45,45,104,101,97,112,0
objtool_L_str_75:
        db 45,45,98,105,110,97,114,121,45,97,114,99,104,105,116,101,99,116,117,114,101,0
objtool_L_str_76:
        db 45,45,103,97,112,45,102,105,108,108,0
objtool_L_str_77:
        db 45,45,112,97,100,45,116,111,0
objtool_L_str_78:
        db 45,45,115,101,116,45,115,116,97,114,116,0
objtool_L_str_79:
        db 45,45,99,104,97,110,103,101,45,115,116,97,114,116,0
objtool_L_str_80:
        db 45,45,97,100,106,117,115,116,45,115,116,97,114,116,0
objtool_L_str_81:
        db 45,45,99,104,97,110,103,101,45,97,100,100,114,101,115,115,101,115,0
objtool_L_str_82:
        db 45,45,97,100,106,117,115,116,45,118,109,97,0
objtool_L_str_83:
        db 45,45,115,114,101,99,45,108,101,110,0
objtool_L_str_84:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,97,100,100,114,101,115,115,0
objtool_L_str_85:
        db 45,45,97,100,106,117,115,116,45,115,101,99,116,105,111,110,45,118,109,97,0
objtool_L_str_86:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,0
objtool_L_str_87:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,0
objtool_L_str_88:
        db 45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
objtool_L_str_89:
        db 45,45,98,121,116,101,0
objtool_L_str_90:
        db 45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,0
objtool_L_str_91:
        db 45,45,105,110,116,101,114,108,101,97,118,101,0
objtool_L_str_92:
        db 52,0
objtool_L_str_93:
        db 45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,0
objtool_L_str_94:
        db 45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,0
objtool_L_str_95:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,0
objtool_L_str_96:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,0
objtool_L_str_97:
        db 45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,0
objtool_L_str_98:
        db 45,45,107,101,101,112,45,115,121,109,98,111,108,115,0
objtool_L_str_99:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,0
objtool_L_str_100:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_101:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_102:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,0
objtool_L_str_103:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,0
objtool_L_str_104:
        db 45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,0
objtool_L_str_105:
        db 45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,0
objtool_L_str_106:
        db 45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,0
objtool_L_str_107:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_108:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_109:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,0
objtool_L_str_110:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,0
objtool_L_str_111:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,0
objtool_L_str_112:
        db 45,45,97,100,100,45,115,101,99,116,105,111,110,0
objtool_L_str_113:
        db 45,45,97,100,100,45,115,121,109,98,111,108,0
objtool_L_str_114:
        db 45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,0
objtool_L_str_115:
        db 45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,0
objtool_L_str_116:
        db 45,45,100,117,109,112,45,115,101,99,116,105,111,110,0
objtool_L_str_117:
        db 105,110,118,97,108,105,100,32,80,69,32,115,117,98,115,121,115,116,101,109,32,111,114,32,118,101,114,115,105,111,110,0
objtool_L_str_118:
        db 105,110,118,97,108,105,100,32,80,69,32,114,101,115,101,114,118,101,32,111,114,32,99,111,109,109,105,116,32,115,105,122,101,0
objtool_L_str_119:
        db 100,105,115,97,98,108,101,0
objtool_L_str_120:
        db 101,110,97,98,108,101,0
objtool_L_str_121:
        db 107,101,101,112,0
objtool_L_str_122:
        db 117,110,107,110,111,119,110,32,108,111,110,103,32,115,101,99,116,105,111,110,32,110,97,109,101,115,32,111,112,116,105,111,110,0
objtool_L_str_123:
        db 101,120,112,101,99,116,101,100,32,115,101,99,116,105,111,110,123,61,124,43,124,45,125,97,100,100,114,101,115,115,0
objtool_L_str_124:
        db 105,110,118,97,108,105,100,32,102,105,108,108,32,118,97,108,117,101,32,111,114,32,112,97,100,100,105,110,103,32,97,100,100,114,101,115,115,0
objtool_L_str_125:
        db 111,98,106,99,111,112,121,58,32,119,97,114,110,105,110,103,58,32,116,114,117,110,99,97,116,105,110,103,32,45,45,103,97,112,45,102,105,108,108,32,116,111,32,111,110,101,32,98,121,116,101,13,10,0
objtool_L_str_126:
        db 45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,114,101,113,117,105,114,101,115,32,97,32,112,111,115,105,116,105,118,101,32,101,118,101,110,32,110,117,109,98,101,114,0
objtool_L_str_127:
        db 105,110,118,97,108,105,100,32,105,110,116,101,114,108,101,97,118,101,32,112,97,114,97,109,101,116,101,114,0
objtool_L_str_128:
        db 98,97,100,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,102,108,97,103,115,93,0
objtool_L_str_129:
        db 46,103,110,117,95,100,101,98,117,103,108,105,110,107,0
objtool_L_str_130:
        db 105,51,56,54,0
objtool_L_str_131:
        db 105,51,56,54,58,120,56,54,45,54,52,0
objtool_L_str_132:
        db 120,56,54,45,54,52,0
objtool_L_str_133:
        db 45,45,115,114,101,99,45,108,101,110,32,97,110,100,32,45,45,115,114,101,99,45,102,111,114,99,101,83,51,32,114,101,113,117,105,114,101,32,83,45,114,101,99,111,114,100,32,111,117,116,112,117,116,0
objtool_L_str_134:
        db 101,110,116,114,121,32,97,100,100,114,101,115,115,32,114,101,113,117,105,114,101,115,32,69,76,70,44,32,73,110,116,101,108,32,72,69,88,32,111,114,32,83,45,114,101,99,111,114,100,32,111,117,116,112,117,116,0
objtool_L_str_135:
        db 102,105,114,109,119,97,114,101,32,105,110,112,117,116,32,114,101,113,117,105,114,101,115,32,98,105,110,97,114,121,44,32,105,104,101,120,32,111,114,32,115,114,101,99,32,111,117,116,112,117,116,32,119,105,116,104,111,117,116,32,115,101,99,116,105,111,110,32,101,100,105,116,115,0
objtool_L_str_136:
        db 98,105,110,97,114,121,32,97,114,99,104,105,116,101,99,116,117,114,101,32,100,111,101,115,32,110,111,116,32,109,97,116,99,104,32,111,117,116,112,117,116,32,116,97,114,103,101,116,0
objtool_L_str_137:
        db 80,69,32,104,101,97,100,101,114,32,111,112,116,105,111,110,115,32,114,101,113,117,105,114,101,32,80,69,32,105,109,97,103,101,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,0
objtool_L_str_138:
        db 45,45,101,120,116,114,97,99,116,45,115,121,109,98,111,108,32,114,101,113,117,105,114,101,115,32,111,98,106,101,99,116,32,111,117,116,112,117,116,32,119,105,116,104,111,117,116,32,99,111,110,116,101,110,116,32,116,114,97,110,115,102,111,114,109,115,32,111,114,32,100,101,98,117,103,32,115,112,108,105,116,116,105,110,103,0
objtool_L_str_139:
        db 99,97,110,110,111,116,32,117,112,100,97,116,101,32,97,32,115,101,99,116,105,111,110,32,99,108,101,97,114,101,100,32,98,121,32,45,45,101,120,116,114,97,99,116,45,115,121,109,98,111,108,0
objtool_L_str_140:
        db 99,111,109,112,114,101,115,115,32,100,101,98,117,103,32,115,101,99,116,105,111,110,115,32,98,101,102,111,114,101,32,97,100,100,105,110,103,32,97,32,115,101,99,116,105,111,110,32,112,114,101,102,105,120,0
objtool_L_str_141:
        db 100,101,98,117,103,32,99,111,109,112,114,101,115,115,105,111,110,32,111,112,116,105,111,110,115,32,114,101,113,117,105,114,101,32,69,76,70,32,111,98,106,101,99,116,115,32,119,105,116,104,111,117,116,32,98,121,116,101,32,111,114,32,115,101,99,116,105,111,110,32,102,105,108,101,32,101,100,105,116,115,0
objtool_L_str_142:
        db 117,115,101,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,32,102,111,114,32,98,105,110,97,114,121,32,111,114,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,32,102,111,114,32,69,76,70,0
objtool_L_str_143:
        db 112,97,100,100,105,110,103,32,114,101,113,117,105,114,101,115,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,111,114,32,97,32,98,105,110,97,114,121,32,114,101,115,111,117,114,99,101,0
objtool_L_str_144:
        db 45,45,105,110,116,101,114,108,101,97,118,101,32,114,101,113,117,105,114,101,115,32,45,45,98,121,116,101,32,97,110,100,32,97,32,114,97,110,103,101,32,119,105,116,104,105,110,32,116,104,101,32,115,116,114,105,100,101,0
objtool_L_str_145:
        db 98,105,110,97,114,121,0
objtool_L_str_146:
        db 105,104,101,120,0
objtool_L_str_147:
        db 115,114,101,99,0
objtool_L_str_148:
        db 101,108,102,54,52,45,120,56,54,45,54,52,0
objtool_L_str_149:
        db 101,108,102,51,50,45,105,51,56,54,0
objtool_L_str_150:
        db 112,101,45,120,56,54,45,54,52,0
objtool_L_str_151:
        db 112,101,105,45,120,56,54,45,54,52,0
objtool_L_str_152:
        db 112,101,45,105,51,56,54,0
objtool_L_str_153:
        db 112,101,105,45,105,51,56,54,0
objtool_L_str_154:
        db 110,97,116,105,118,101,0
objtool_L_str_155:
        db 119,105,110,100,111,119,115,0
objtool_L_str_156:
        db 99,111,110,115,111,108,101,0
objtool_L_str_157:
        db 112,111,115,105,120,0
objtool_L_str_158:
        db 119,105,110,99,101,0
objtool_L_str_159:
        db 101,102,105,45,97,112,112,0
objtool_L_str_160:
        db 101,102,105,45,98,115,100,0
objtool_L_str_161:
        db 101,102,105,45,114,116,100,0
objtool_L_str_162:
        db 115,97,108,45,114,116,100,0
objtool_L_str_163:
        db 120,98,111,120,0
objtool_L_str_164:
        db 99,97,110,110,111,116,32,98,111,116,104,32,115,101,116,32,97,110,100,32,97,100,106,117,115,116,32,97,32,115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,0
objtool_L_str_165:
        db 99,97,110,110,111,116,32,114,101,97,100,32,114,101,110,97,109,101,32,102,105,108,101,32,111,114,32,109,97,112,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_166:
        db 101,109,112,116,121,44,32,111,118,101,114,115,105,122,101,100,32,111,114,32,117,110,114,101,97,100,97,98,108,101,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_167:
        db 101,120,112,101,99,116,101,100,32,116,119,111,32,110,97,109,101,115,32,112,101,114,32,114,101,110,97,109,101,32,108,105,110,101,0
objtool_L_str_168:
        db 105,110,118,97,108,105,100,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_169:
        db 239,187,191,0
objtool_L_str_170:
        db 111,98,106,99,111,112,121,58,32,0
objtool_L_str_171:
        db 58,0
objtool_L_str_172:
        db 58,32,105,103,110,111,114,105,110,103,32,101,120,116,114,97,32,116,101,120,116,32,105,110,32,115,121,109,98,111,108,32,108,105,115,116,13,10,0
objtool_L_str_173:
        db 116,111,111,32,109,97,110,121,32,115,121,109,98,111,108,32,114,117,108,101,115,0
objtool_L_str_174:
        db 109,117,108,116,105,112,108,101,32,114,101,100,101,102,105,110,105,116,105,111,110,115,32,111,102,32,111,110,101,32,115,121,109,98,111,108,0
objtool_L_str_175:
        db 100,117,112,108,105,99,97,116,101,32,115,121,109,98,111,108,32,114,101,110,97,109,101,32,116,97,114,103,101,116,0
objtool_L_str_176:
        db 100,117,112,108,105,99,97,116,101,32,97,100,100,101,100,32,115,121,109,98,111,108,0
objtool_L_str_177:
        db 108,111,99,97,108,0
objtool_L_str_178:
        db 103,108,111,98,97,108,0
objtool_L_str_179:
        db 101,120,112,111,114,116,0
objtool_L_str_180:
        db 119,101,97,107,0
objtool_L_str_181:
        db 102,117,110,99,116,105,111,110,0
objtool_L_str_182:
        db 111,98,106,101,99,116,0
objtool_L_str_183:
        db 98,101,102,111,114,101,61,0
objtool_L_str_184:
        db 115,101,99,116,105,111,110,32,98,111,116,104,32,99,111,112,105,101,100,32,97,110,100,32,114,101,109,111,118,101,100,0
objtool_L_str_185:
        db 97,108,108,111,99,0
objtool_L_str_186:
        db 108,111,97,100,0
objtool_L_str_187:
        db 99,111,100,101,0
objtool_L_str_188:
        db 100,97,116,97,0
objtool_L_str_189:
        db 114,101,97,100,111,110,108,121,0
objtool_L_str_190:
        db 100,101,98,117,103,0
objtool_L_str_191:
        db 115,104,97,114,101,0
objtool_L_str_192:
        db 110,111,108,111,97,100,0
objtool_L_str_193:
        db 99,111,110,116,101,110,116,115,0
objtool_L_str_194:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,100,97,116,101,115,0
objtool_L_str_195:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,111,114,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_196:
        db 101,120,112,101,99,116,101,100,32,97,32,80,69,32,105,109,97,103,101,0
objtool_L_str_197:
        db 99,111,110,102,108,105,99,116,105,110,103,32,111,114,32,112,114,111,116,101,99,116,101,100,32,111,117,116,112,117,116,32,112,97,116,104,0
objtool_L_str_198:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,101,99,116,105,111,110,32,102,105,108,101,32,111,114,32,112,97,121,108,111,97,100,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_199:
        db 99,111,112,121,32,0
objtool_L_str_200:
        db 32,45,62,32,0
objtool_L_str_201:
        db 33,60,97,114,99,104,62,10,0
objtool_L_str_202:
        db 99,97,110,110,111,116,32,115,97,118,101,32,115,101,99,116,105,111,110,32,100,117,109,112,0
objtool_L_str_203:
        db 99,97,110,110,111,116,32,115,97,118,101,32,111,117,116,112,117,116,0
objtool_L_str_204:
        db 99,97,110,110,111,116,32,115,101,116,32,111,117,116,112,117,116,32,100,97,116,101,115,0
objtool_L_str_205:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,32,115,101,99,116,105,111,110,32,102,114,111,109,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_206:
        db 99,97,110,110,111,116,32,102,108,97,116,116,101,110,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_207:
        db 105,110,118,97,108,105,100,32,83,121,115,116,101,109,32,86,32,111,114,32,66,83,68,32,97,114,99,104,105,118,101,0
objtool_L_str_208:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,97,114,99,104,105,118,101,0
objtool_L_str_209:
        db 117,110,101,120,112,101,99,116,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,32,102,111,114,109,97,116,0
objtool_L_str_210:
        db 117,110,114,101,99,111,103,110,105,122,101,100,32,105,110,100,101,120,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,0
objtool_L_str_211:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_212:
        db 35,49,47,0
objtool_L_str_213:
        db 97,114,99,104,105,118,101,32,111,114,32,115,121,109,98,111,108,32,105,110,100,101,120,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_214:
        db 47,83,89,77,54,52,47,0
objtool_L_str_215:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
objtool_L_str_216:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
objtool_L_str_217:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
objtool_L_str_218:
        db 95,95,46,83,89,77,68,69,70,0
objtool_L_str_219:
        db 49,48,48,54,52,52,0
objtool_L_str_220:
        db 105,110,118,97,108,105,100,32,120,56,54,32,115,104,111,114,116,32,105,109,112,111,114,116,32,104,101,97,100,101,114,0
objtool_L_str_221:
        db 98,97,100,32,105,109,112,111,114,116,32,115,105,122,101,0
objtool_L_str_222:
        db 98,97,100,32,105,109,112,111,114,116,32,112,97,100,100,105,110,103,0
objtool_L_str_223:
        db 98,97,100,32,105,109,112,111,114,116,32,116,121,112,101,32,111,114,32,111,114,100,105,110,97,108,0
objtool_L_str_224:
        db 105,110,118,97,108,105,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_225:
        db 117,110,101,120,112,101,99,116,101,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,100,97,116,97,0
objtool_L_str_226:
        db 99,97,110,110,111,116,32,99,104,97,110,103,101,32,97,100,100,114,101,115,115,101,115,32,105,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_227:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,115,101,99,116,105,111,110,115,32,102,114,111,109,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_228:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,105,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_229:
        db 69,76,70,32,111,112,101,114,97,116,105,111,110,32,111,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_230:
        db 95,95,105,109,112,95,0
objtool_L_str_231:
        db 99,97,110,110,111,116,32,115,116,114,105,112,32,97,32,67,79,70,70,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_232:
        db 99,97,110,110,111,116,32,114,101,110,97,109,101,32,111,114,32,115,104,97,100,111,119,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_233:
        db 35,49,47,50,48,32,32,32,32,32,32,32,32,32,32,32,0
objtool_L_str_234:
        db 99,97,110,110,111,116,32,99,111,109,98,105,110,101,32,98,121,116,101,32,116,114,97,110,115,102,111,114,109,115,32,119,105,116,104,32,115,101,99,116,105,111,110,32,102,105,108,101,115,32,111,114,32,100,101,98,117,103,32,115,112,108,105,116,116,105,110,103,0
objtool_L_str_235:
        db 105,110,118,97,108,105,100,44,32,111,118,101,114,108,97,112,112,105,110,103,32,111,114,32,111,118,101,114,115,105,122,101,100,32,102,105,114,109,119,97,114,101,32,105,110,112,117,116,0
objtool_L_str_236:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
objtool_L_str_237:
        db 69,76,70,32,99,108,97,115,115,32,100,111,101,115,32,110,111,116,32,109,97,116,99,104,32,116,97,114,103,101,116,0
objtool_L_str_238:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,69,76,70,51,50,32,105,110,112,117,116,0
objtool_L_str_239:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,69,76,70,54,52,32,105,110,112,117,116,0
objtool_L_str_240:
        db 117,110,115,117,112,112,111,114,116,101,100,32,105,110,112,117,116,32,102,111,114,109,97,116,0
objtool_L_str_241:
        db 80,69,32,109,97,99,104,105,110,101,32,100,111,101,115,32,110,111,116,32,109,97,116,99,104,32,116,97,114,103,101,116,0
objtool_L_str_242:
        db 115,121,109,98,111,108,32,98,105,110,100,105,110,103,32,114,101,113,117,105,114,101,115,32,69,76,70,32,111,117,116,112,117,116,0
objtool_L_str_243:
        db 115,112,108,105,116,32,68,87,65,82,70,32,114,101,113,117,105,114,101,115,32,69,76,70,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,0
objtool_L_str_244:
        db 115,101,112,97,114,97,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,32,114,101,113,117,105,114,101,115,32,69,76,70,32,111,117,116,112,117,116,0
objtool_L_str_245:
        db 100,101,98,117,103,32,99,111,109,112,114,101,115,115,105,111,110,32,111,112,116,105,111,110,115,32,114,101,113,117,105,114,101,32,69,76,70,32,105,110,112,117,116,0
objtool_L_str_246:
        db 115,101,99,116,105,111,110,32,109,97,116,99,104,101,115,32,98,111,116,104,32,114,101,109,111,118,101,32,97,110,100,32,99,111,112,121,32,111,112,116,105,111,110,115,0
objtool_L_str_247:
        db 115,101,99,116,105,111,110,32,102,105,108,101,115,32,114,101,113,117,105,114,101,32,69,76,70,32,111,98,106,101,99,116,115,0
objtool_L_str_248:
        db 105,110,118,97,108,105,100,32,111,114,32,97,109,98,105,103,117,111,117,115,32,69,76,70,32,108,111,97,100,32,115,101,103,109,101,110,116,115,0
objtool_L_str_249:
        db 105,110,118,97,108,105,100,32,111,114,32,111,118,101,114,115,105,122,101,100,32,102,105,114,109,119,97,114,101,32,108,97,121,111,117,116,0
objtool_L_str_250:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,115,101,108,101,99,116,101,100,32,115,101,99,116,105,111,110,115,0
objtool_L_str_251:
        db 99,97,110,110,111,116,32,101,100,105,116,32,97,100,100,114,101,115,115,101,115,32,105,110,32,67,79,70,70,32,111,117,116,112,117,116,0
objtool_L_str_252:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,67,79,70,70,32,116,111,32,69,76,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_253:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,67,79,70,70,32,111,98,106,101,99,116,0
objtool_L_str_254:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,69,76,70,32,116,111,32,67,79,70,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_255:
        db 101,110,116,114,121,32,97,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_256:
        db 99,97,110,110,111,116,32,97,100,100,32,115,121,109,98,111,108,115,32,116,111,32,116,104,105,115,32,111,98,106,101,99,116,0
objtool_L_str_257:
        db 105,110,118,97,108,105,100,32,115,101,99,116,105,111,110,44,32,114,101,113,117,105,114,101,100,32,115,121,109,98,111,108,32,111,114,32,111,117,116,112,117,116,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_258:
        db 115,101,99,116,105,111,110,32,108,101,110,103,116,104,32,109,117,115,116,32,98,101,32,100,105,118,105,115,105,98,108,101,32,98,121,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
        align 16
ihex_byte.digits:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
objtool_L_str_259:
        db 127,69,76,70,2,1,1,0
objtool_L_str_260:
        db 46,100,97,116,97,0
objtool_L_str_261:
        db 46,115,121,109,116,97,98,0
objtool_L_str_262:
        db 46,115,116,114,116,97,98,0
objtool_L_str_263:
        db 46,115,104,115,116,114,116,97,98,0
objtool_L_str_264:
        db 1 dup 0
objtool_L_str_265:
        db 95,98,105,110,97,114,121,95,0
objtool_L_str_266:
        db 95,115,116,97,114,116,0
objtool_L_str_267:
        db 95,101,110,100,0
objtool_L_str_268:
        db 95,115,105,122,101,0
objtool_L_str_269:
        db 127,69,76,70,1,1,1,0
objtool_L_str_270:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,99,111,109,112,114,101,115,115,101,100,32,100,101,98,117,103,32,115,101,99,116,105,111,110,0
objtool_L_str_271:
        db 46,101,104,95,102,114,97,109,101,0
objtool_L_str_272:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
objtool_L_str_273:
        db 46,122,100,101,98,117,103,0
objtool_L_str_274:
        db 46,100,101,98,117,103,0
        align 16
coff_read.uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
objtool_L_str_275:
        db 46,115,116,97,98,0
objtool_L_str_276:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,105,46,0
objtool_L_str_277:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,116,46,0
objtool_L_str_278:
        db 97,109,98,105,103,117,111,117,115,32,115,101,99,116,105,111,110,32,110,97,109,101,0
objtool_L_str_279:
        db 115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_280:
        db 115,101,99,116,105,111,110,32,104,97,115,32,110,111,32,101,100,105,116,97,98,108,101,32,99,111,110,116,101,110,116,115,0
objtool_L_str_281:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,110,32,101,109,112,116,121,32,115,101,99,116,105,111,110,0
objtool_L_str_282:
        db 99,97,110,110,111,116,32,117,112,100,97,116,101,32,97,110,32,101,120,99,108,117,100,101,100,32,115,101,99,116,105,111,110,0
objtool_L_str_283:
        db 100,101,99,111,109,112,114,101,115,115,32,100,101,98,117,103,32,115,101,99,116,105,111,110,115,32,98,101,102,111,114,101,32,117,112,100,97,116,105,110,103,32,116,104,101,109,0
objtool_L_str_284:
        db 116,111,111,32,109,97,110,121,32,115,101,99,116,105,111,110,115,0
objtool_L_str_285:
        db 112,97,114,116,105,97,108,32,115,101,99,116,105,111,110,32,101,110,116,114,121,0
objtool_L_str_286:
        db 46,103,100,98,95,105,110,100,101,120,0
objtool_L_str_287:
        db 46,108,105,110,101,0
objtool_L_str_288:
        db 46,100,119,111,0
objtool_L_str_289:
        db 115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_290:
        db 111,118,101,114,108,97,112,112,105,110,103,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,115,101,99,116,105,111,110,115,0
objtool_L_str_291:
        db 112,97,100,100,101,100,32,98,105,110,97,114,121,32,101,120,99,101,101,100,115,32,102,105,108,101,32,108,105,109,105,116,0
objtool_L_str_292:
        db 80,69,32,105,109,97,103,101,115,32,115,117,112,112,111,114,116,32,111,110,108,121,32,104,101,97,100,101,114,32,101,100,105,116,115,32,111,114,32,112,108,97,105,110,32,99,111,112,121,105,110,103,0
objtool_L_str_293:
        db 105,110,118,97,108,105,100,32,80,69,32,111,112,116,105,111,110,97,108,32,104,101,97,100,101,114,0
objtool_L_str_294:
        db 105,110,118,97,108,105,100,32,80,69,32,99,101,114,116,105,102,105,99,97,116,101,32,116,97,98,108,101,0
objtool_L_str_295:
        db 99,97,110,110,111,116,32,101,100,105,116,32,97,32,115,105,103,110,101,100,32,80,69,32,105,109,97,103,101,0
objtool_L_str_296:
        db 80,69,51,50,32,109,101,109,111,114,121,32,115,105,122,101,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_297:
        db 80,69,32,99,111,109,109,105,116,32,101,120,99,101,101,100,115,32,114,101,115,101,114,118,101,0
objtool_L_str_298:
        db 105,110,99,111,109,112,97,116,105,98,108,101,32,67,79,70,70,32,115,101,99,116,105,111,110,32,115,116,111,114,97,103,101,32,102,108,97,103,115,0
objtool_L_str_299:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,114,101,108,111,99,97,116,105,111,110,115,0
objtool_L_str_300:
        db 46,76,0
objtool_L_str_301:
        db 99,97,110,110,111,116,32,105,110,116,101,114,108,101,97,118,101,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,115,121,109,98,111,108,115,0
objtool_L_str_302:
        db 99,97,110,110,111,116,32,101,110,99,111,100,101,32,97,32,108,101,97,100,105,110,103,32,115,108,97,115,104,32,105,110,32,97,32,115,104,111,114,116,32,67,79,70,70,32,115,101,99,116,105,111,110,32,110,97,109,101,0
        align 8
prepare_additions.zero:
        db 24 dup 0
objtool_L_str_303:
        db 46,115,121,109,116,97,98,95,115,104,110,100,120,0
objtool_L_str_304:
        db 46,114,101,108,97,0
objtool_L_str_305:
        db 100,101,98,117,103,44,32,115,104,97,114,101,32,97,110,100,32,110,111,108,111,97,100,32,102,108,97,103,115,32,114,101,113,117,105,114,101,32,67,79,70,70,32,111,117,116,112,117,116,0
objtool_L_str_306:
        db 76,36,0
objtool_L_str_307:
        db 46,107,54,52,46,108,105,110,101,46,0
objtool_L_str_308:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,0
objtool_L_str_309:
        db 98,101,102,111,114,101,32,115,121,109,98,111,108,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_310:
        db 97,109,98,105,103,117,111,117,115,32,111,114,32,105,110,118,97,108,105,100,32,97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,111,114,32,111,102,102,115,101,116,0
objtool_L_str_311:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_312:
        db 90,76,73,66,0
        align 16
send_match.lengths:
        dw 3
        dw 4
        dw 5
        dw 6
        dw 7
        dw 8
        dw 9
        dw 10
        dw 11
        dw 13
        dw 15
        dw 17
        dw 19
        dw 23
        dw 27
        dw 31
        dw 35
        dw 43
        dw 51
        dw 59
        dw 67
        dw 83
        dw 99
        dw 115
        dw 131
        dw 163
        dw 195
        dw 227
        dw 258
        align 16
send_match.distances:
        dw 1
        dw 2
        dw 3
        dw 4
        dw 5
        dw 7
        dw 9
        dw 13
        dw 17
        dw 25
        dw 33
        dw 49
        dw 65
        dw 97
        dw 129
        dw 193
        dw 257
        dw 385
        dw 513
        dw 769
        dw 1025
        dw 1537
        dw 2049
        dw 3073
        dw 4097
        dw 6145
        dw 8193
        dw 12289
        dw 16385
        dw 24577
virtual at object_bss
        align 8
zlib_pos:
        rb 8
        align 8
zlib_end:
        rb 8
        align 4
response_count:
        rb 4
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
        align 4
quiet_address:
        rb 1
        align 4
address_count:
        rb 4
        align 16
addresses:
        rb 3072
        align 16
arguments:
        rb 4096
        align 16
paths:
        rb 16384
        align 4
expanded:
        rb 4
        align 16
path_a:
        rb 4096
        align 16
active:
        rb 256
        align 4
response_size:
        rb 4
        align 8
response_text:
        rb 8
        align 16
response_hash:
        rb 7996
        align 16
response_files:
        rb 15992
        align 16
obj_cwd:
        rb 4096
        align 16
path_b:
        rb 4096
        align 4
lane_width:
        rb 4
        align 4
srec_chunk:
        rb 4
        align 4
wildcard:
        rb 1
        align 4
verbose:
        rb 1
        align 4
preserve_dates:
        rb 1
        align 4
debug_mode:
        rb 4
        align 4
srec_force:
        rb 1
        align 4
deterministic:
        rb 1
        align 4
extract_symbol:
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
output_format:
        rb 4
        align 4
input_format:
        rb 4
        align 16
pe_memory:
        rb 64
        align 4
coff_names_set:
        rb 1
        align 4
short_coff_sections:
        rb 1
        align 8
start_address:
        rb 8
        align 4
start_set:
        rb 1
        align 8
start_adjust:
        rb 16
        align 8
section_adjust:
        rb 16
        align 4
srec_length_set:
        rb 1
        align 4
padding:
        rb 1
        align 8
pad_to:
        rb 8
        align 4
gap_set:
        rb 1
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
binary_arch:
        rb 4
        align 4
hex_output:
        rb 4
        align 4
hex_input:
        rb 4
        align 8
major_version:
        rb 16
        align 8
minor_version:
        rb 16
        align 8
subsystem.0:
        rb 8
        align 8
subsystem.1:
        rb 1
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
hex_filename:
        rb 8
        align 8
transform_error:
        rb 8
        align 4
input_size:
        rb 4
        align 8
address_error:
        rb 8
        align 4
used:
        rb 4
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
elf32:
        rb 4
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
linked_image:
        rb 4
        align 8
hdr:
        rb 64
        align 4
original_count:
        rb 4
        align 8
names:
        rb 8
        align 8
add_error:
        rb 8
        align 4
hex_window:
        rb 4
        align 4
srec_type:
        rb 4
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
debug_used:
        rb 4
        align 8
debug_space:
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
        align 4
mapped_end:
        rb 4
        align 8
pack_debug_sections.packed:
        rb 8
        align 16
encode_zlib.latest:
        rb 65536
end virtual
