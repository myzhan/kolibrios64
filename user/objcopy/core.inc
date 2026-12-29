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
object_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 376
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
        jb objtool_LBB3_515
        cmp r9, 4094
        jg objtool_LBB3_515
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
        jne objtool_LBB3_515
        cmp r9, rsi
        je objtool_LBB3_515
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
        jmp objtool_LBB3_515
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
        mov qword[rbp - 240], rax
        lea rsi, [files]
        xor r12d, r12d
        mov dword[rbp - 200], 0
        mov dword[rbp - 208], 0
        xor ecx, ecx
objtool_LBB3_33:
        cmp r12d, r15d
        jge objtool_LBB3_441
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
        jne objtool_LBB3_483
        mov rdi, r13
        lea rsi, [objtool_L_str_30]
        call same
        test eax, eax
        jne objtool_LBB3_483
        mov rdi, r13
        lea rsi, [objtool_L_str_31]
        call same
        test eax, eax
        jne objtool_LBB3_486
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
        je objtool_LBB3_514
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
        jmp objtool_LBB3_514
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
        je objtool_LBB3_1028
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
        jge objtool_LBB3_514
        movsxd rax, r12d
        mov rax, qword[r14 + 8*rax]
        mov qword[rbp - 64], rax
        test rax, rax
        je objtool_LBB3_514
objtool_LBB3_154:
        mov rax, qword[rbp - 64]
        mov al, byte[rax]
objtool_LBB3_155:
        test al, al
        jne objtool_LBB3_157
        mov rcx, qword[rbp - 56]
        add ecx, -261
        cmp ecx, -2
        jb objtool_LBB3_514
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
        je objtool_LBB3_1030
        cmp qword[rbp - 56], 0
        je objtool_LBB3_166
        mov edx, 65535
        mov rdi, qword[rbp - 56]
        lea rsi, [minor_version]
        call pe_field
        test eax, eax
        je objtool_LBB3_1030
objtool_LBB3_166:
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_150]
        call same
        push 1
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_151]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_152]
        call same
        push 3
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_153]
        call same
        push 7
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_154]
        call same
        push 9
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_155]
        call same
        push 10
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_156]
        call same
        push 11
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_157]
        call same
        push 12
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_158]
        call same
        push 13
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_159]
        call same
        push 14
        pop rcx
        test eax, eax
        jne objtool_LBB3_179
        mov rdi, qword[rbp - 64]
        lea rsi, [rbp - 352]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1030
        mov rcx, qword[rbp - 352]
        cmp rcx, 7
        ja objtool_LBB3_423
        mov eax, 142
        bt rax, rcx
        jae objtool_LBB3_423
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
        je objtool_LBB3_1031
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
        jmp objtool_LBB3_1031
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
        jne objtool_LBB3_514
        movzx eax, al
        xor ecx, ecx
        add eax, -71
        cmp eax, 34
        ja objtool_LBB3_515
        mov rdx, 17314152481
        bt rdx, rax
        jb objtool_LBB3_151
        jmp objtool_LBB3_515
objtool_LBB3_194:
        cmp al, 45
        je objtool_LBB3_514
        mov rdi, qword[rbp - 64]
        lea rsi, [start_address]
        call symbol_value
        test eax, eax
        je objtool_LBB3_514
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
        je objtool_LBB3_515
        movzx eax, al
        cmp eax, 45
        je objtool_LBB3_515
        mov rdi, qword[rbp - 64]
        lea rsi, [start_adjust]
        call symbol_value
        test eax, eax
        je objtool_LBB3_514
        cmp dword[rbp - 56], 274
        jne objtool_LBB3_214
        movups xmm0, dqword[start_adjust]
        movups dqword[section_adjust], xmm0
        jmp objtool_LBB3_214
objtool_LBB3_206:
        cmp dword[rbp - 56], 271
        jne objtool_LBB3_216
        cmp al, 45
        je objtool_LBB3_514
        mov rdi, qword[rbp - 64]
        lea rsi, [rbp - 352]
        call symbol_value
        test eax, eax
        je objtool_LBB3_514
        mov rax, qword[rbp - 352]
        mov rcx, rax
        shr rcx, 32
        jne objtool_LBB3_514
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
        je objtool_LBB3_1041
objtool_LBB3_213:
        mov byte[short_coff_sections], 0
objtool_LBB3_214:
        xor ecx, ecx
        cmp dword[input_format], 0
        js objtool_LBB3_515
        cmp dword[output_format], 0
        lea rsi, [files]
        jns objtool_LBB3_39
        jmp objtool_LBB3_515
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
        je objtool_LBB3_1039
objtool_LBB3_227:
        mov rdi, qword[rbp - 64]
        lea rsi, [rbp - 352]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1039
        mov byte[padding], 1
        mov r13, qword[rbp - 352]
        cmp dword[rbp - 56], 266
        jne objtool_LBB3_255
        mov qword[pad_to], r13
        jmp objtool_LBB3_214
objtool_LBB3_230:
        mov r13, rcx
objtool_LBB3_231:
        test r13, r13
        je objtool_LBB3_1042
        cmp r13, qword[rbp - 64]
        je objtool_LBB3_1042
        movzx eax, byte[r13 + 1]
        cmp eax, 43
        je objtool_LBB3_1042
        cmp eax, 45
        je objtool_LBB3_1042
        cmp byte[r13], 61
        je objtool_LBB3_238
        movzx eax, byte[r13 - 1]
        cmp eax, 43
        je objtool_LBB3_1042
        cmp eax, 45
        je objtool_LBB3_1042
objtool_LBB3_238:
        lea rdi, [r13 + 1]
        lea rsi, [rbp - 352]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1042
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
        je objtool_LBB3_1040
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
        je objtool_LBB3_1036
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
        ja objtool_LBB3_1036
        mov eax, -2147483601
        sub eax, edx
        xor edx, edx
        push 10
        pop r8
        div r8d
        cmp ecx, eax
        ja objtool_LBB3_1036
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
        je objtool_LBB3_1042
        mov rcx, qword[rbp - 112]
        lea eax, [rcx + 1]
        mov dword[address_count], eax
        movsxd rax, ecx
        imul rax, rax, 24
        mov rcx, qword[rbp - 352]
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
        je objtool_LBB3_1036
objtool_LBB3_265:
        cmp dword[rbp - 56], 263
        jne objtool_LBB3_267
        mov eax, ecx
        and eax, 1
        jne objtool_LBB3_1037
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
        je objtool_LBB3_514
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
        js objtool_LBB3_1038
        cmp dword[rbp - 56], 6
        je objtool_LBB3_276
        test rax, rax
        je objtool_LBB3_1038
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
        lea rcx, [objtool_L_str_164]
        lea rdx, [objtool_L_str_163]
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
        jmp objtool_LBB3_515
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
        je objtool_LBB3_384
        cmp dword[rbp - 56], 260
        je objtool_LBB3_385
        cmp dword[rbp - 56], 261
        je objtool_LBB3_386
        cmp dword[rbp - 56], 262
        je objtool_LBB3_390
        cmp dword[rbp - 56], 258
        jne objtool_LBB3_514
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
        lea rsi, [objtool_L_str_165]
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
        mov qword[rbp - 288], rax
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
        mov rdi, qword[rbp - 288]
        push 35
        pop rsi
        call split
        lea rdi, [rbp - 288]
        call map_field
        mov qword[rbp - 80], rax
        cmp byte[rax], 0
        je objtool_LBB3_324
        lea rdi, [rbp - 288]
        call map_field
        mov r13, rax
        cmp dword[rbp - 56], 6
        jne objtool_LBB3_319
        lea rdi, [rbp - 288]
        call map_field
        cmp byte[rax], 0
        jne objtool_LBB3_514
        mov rdi, qword[rbp - 80]
        mov rsi, r13
        call rename_pair
        test eax, eax
        jne objtool_LBB3_324
        jmp objtool_LBB3_514
objtool_LBB3_319:
        cmp byte[r13], 0
        je objtool_LBB3_323
        mov byte[rbp - 341], 0
        lea r13, [rbp - 341]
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
        lea rdi, [objtool_L_str_166]
        call print
        mov rdi, qword[rbp - 64]
        call print
        lea rdi, [objtool_L_str_167]
        call print
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_168]
        call print
objtool_LBB3_323:
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 80]
        call rule
        test eax, eax
        je objtool_LBB3_1035
objtool_LBB3_324:
        inc dword[rbp - 88]
        jmp objtool_LBB3_306
objtool_LBB3_325:
        mov dword[lane], ecx
        push 1
        pop rax
        mov dword[rbp - 208], eax
        jmp objtool_LBB3_214
objtool_LBB3_326:
        mov dword[lane_width], ecx
        push 1
        pop rax
        mov dword[rbp - 200], eax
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
        je objtool_LBB3_424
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
        jne objtool_LBB3_514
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
        jmp objtool_LBB3_514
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
        jne objtool_LBB3_214
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_131]
        call same
        jmp objtool_LBB3_383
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
        je objtool_LBB3_515
        cmp qword[output_path], 0
        jne objtool_LBB3_515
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
objtool_LBB3_383:
        test eax, eax
        jne objtool_LBB3_214
        jmp objtool_LBB3_514
objtool_LBB3_384:
        mov rax, qword[rbp - 64]
        mov qword[section_prefix], rax
        jmp objtool_LBB3_214
objtool_LBB3_385:
        mov rax, qword[rbp - 64]
        mov qword[alloc_prefix], rax
        jmp objtool_LBB3_214
objtool_LBB3_386:
        movsxd r13, dword[rule_count]
        cmp r13, 128
        je objtool_LBB3_514
        push 12
        pop rdi
        lea rsi, [objtool_L_str_129]
        call find_rule
        test rax, rax
        jne objtool_LBB3_514
        push 13
        pop rdi
        lea rsi, [objtool_L_str_129]
        call find_rule
        test rax, rax
        jne objtool_LBB3_514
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
objtool_LBB3_390:
        mov rdi, qword[rbp - 64]
        push 61
        pop rsi
        call split
        mov qword[rbp - 72], rax
        test rax, rax
        je objtool_LBB3_1033
        mov rax, qword[rbp - 64]
        cmp byte[rax], 0
        je objtool_LBB3_1033
        mov rax, qword[rbp - 72]
        cmp byte[rax], 0
        je objtool_LBB3_1033
        mov eax, dword[add_count]
        cmp eax, 128
        je objtool_LBB3_1033
        imul rax, rax, 48
        add rax, 48
        mov qword[rbp - 56], rax
        xor ecx, ecx
objtool_LBB3_395:
        lea r13, [rcx + 48]
        cmp qword[rbp - 56], r13
        je objtool_LBB3_397
        lea rax, [additions]
        mov rsi, qword[rcx + rax]
        mov rdi, qword[rbp - 64]
        call same
        mov rcx, r13
        test eax, eax
        je objtool_LBB3_395
        jmp objtool_LBB3_1032
objtool_LBB3_397:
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
        lea rcx, [rbp - 344]
        and qword[rcx + 32], 0
        xorps xmm0, xmm0
        movups dqword[rcx + 16], xmm0
        movups dqword[rcx], xmm0
        mov rcx, qword[rbp - 64]
        mov qword[rbp - 352], rcx
        test rax, rax
        je objtool_LBB3_400
        mov rcx, qword[rbp - 72]
        cmp byte[rcx], 0
        je objtool_LBB3_1033
        mov rcx, qword[rbp - 72]
        mov qword[rbp - 344], rcx
        mov qword[rbp - 72], rax
objtool_LBB3_400:
        mov rdi, qword[rbp - 72]
        lea rsi, [rbp - 328]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1033
        mov dword[rbp - 64], 0
        mov rax, qword[rbp - 56]
        neg rax
        mov eax, 0
        sbb eax, eax
        or eax, 1
        mov dword[rbp - 72], eax
        mov rax, qword[rbp - 336]
        mov qword[rbp - 104], rax
objtool_LBB3_402:
        mov eax, dword[rbp - 72]
objtool_LBB3_403:
        mov dword[rbp - 72], eax
        mov r13, qword[rbp - 56]
        mov ecx, dword[rbp - 64]
objtool_LBB3_404:
        mov dword[rbp - 64], ecx
        test r13, r13
        je objtool_LBB3_422
        mov rdi, r13
        push 44
        pop rsi
        call split
        mov qword[rbp - 56], rax
        mov rdi, r13
        lea rsi, [objtool_L_str_173]
        call same
        test eax, eax
        jne objtool_LBB3_414
        mov rdi, r13
        lea rsi, [objtool_L_str_174]
        call same
        test eax, eax
        jne objtool_LBB3_413
        mov rdi, r13
        lea rsi, [objtool_L_str_175]
        call same
        test eax, eax
        jne objtool_LBB3_413
        mov rdi, r13
        lea rsi, [objtool_L_str_176]
        call same
        test eax, eax
        jne objtool_LBB3_415
        mov rdi, r13
        lea rsi, [objtool_L_str_177]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB3_411
        mov rdi, r13
        lea rsi, [objtool_L_str_178]
        call same
        push 1
        pop rcx
        test eax, eax
        je objtool_LBB3_419
objtool_LBB3_411:
        mov r13, qword[rbp - 56]
        cmp dword[rbp - 64], 0
        je objtool_LBB3_404
        mov r13, qword[rbp - 56]
        cmp dword[rbp - 64], ecx
        je objtool_LBB3_404
        jmp objtool_LBB3_1033
objtool_LBB3_413:
        push 1
        jmp objtool_LBB3_416
objtool_LBB3_414:
        xor eax, eax
        jmp objtool_LBB3_417
objtool_LBB3_415:
        push 2
objtool_LBB3_416:
        pop rax
objtool_LBB3_417:
        cmp dword[rbp - 72], 0
        js objtool_LBB3_403
        cmp dword[rbp - 72], eax
        je objtool_LBB3_403
        jmp objtool_LBB3_1033
objtool_LBB3_419:
        mov rdi, r13
        lea rsi, [objtool_L_str_179]
        call starts
        test eax, eax
        je objtool_LBB3_1033
        cmp byte[r13 + 7], 0
        je objtool_LBB3_1033
        add r13, 7
        cmp qword[rbp - 104], 0
        mov qword[rbp - 104], r13
        je objtool_LBB3_402
        jmp objtool_LBB3_1033
objtool_LBB3_422:
        mov rax, qword[rbp - 104]
        mov qword[rbp - 336], rax
        mov ecx, dword[rbp - 72]
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        shl ecx, 4
        or ecx, dword[rbp - 64]
        mov dword[rbp - 320], ecx
        mov eax, dword[add_count]
        lea ecx, [rax + 1]
        mov dword[add_count], ecx
        imul rax, rax, 48
        movups xmm0, dqword[rbp - 336]
        lea rcx, [additions]
        movups dqword[rax + rcx + 16], xmm0
        movups xmm0, dqword[rbp - 352]
        movups dqword[rax + rcx], xmm0
        movups xmm0, dqword[rbp - 320]
        movups dqword[rax + rcx + 32], xmm0
        mov byte[elf_rules], 1
        jmp objtool_LBB3_214
objtool_LBB3_423:
        mov rax, rcx
        add rax, -9
        cmp rax, 6
        jb objtool_LBB3_179
        jmp objtool_LBB3_1030
objtool_LBB3_424:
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
objtool_LBB3_441:
        mov r14d, dword[output_format]
        mov eax, r14d
        and eax, -2
        cmp eax, 4
        jne objtool_LBB3_443
        mov dword[hex_output], r14d
objtool_LBB3_443:
        mov r12d, dword[input_format]
        mov eax, r12d
        and eax, -2
        cmp eax, 4
        jne objtool_LBB3_445
        mov dword[hex_input], r12d
        mov eax, r12d
        jmp objtool_LBB3_446
objtool_LBB3_445:
        mov eax, dword[hex_input]
objtool_LBB3_446:
        mov edx, dword[hex_output]
        mov ecx, eax
        or ecx, edx
        setne sil
        mov bl, 1
        cmp dword[rbp - 128], 0
        je objtool_LBB3_448
        xor ecx, ecx
        test sil, sil
        jne objtool_LBB3_515
objtool_LBB3_448:
        cmp edx, 5
        jne objtool_LBB3_473
        xor ecx, ecx
objtool_LBB3_450:
        test eax, eax
        je objtool_LBB3_459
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
objtool_LBB3_459:
        test cl, cl
        jne objtool_LBB3_461
        mov dword[output_format], 1
        push 1
        pop r14
objtool_LBB3_461:
        test eax, eax
        je objtool_LBB3_463
        mov dword[input_format], 1
        push 1
        pop r12
objtool_LBB3_463:
        cmp dword[rbp - 128], 0
        je objtool_LBB3_466
        xor ecx, ecx
        cmp r14d, 6
        je objtool_LBB3_515
        cmp r12d, 6
        je objtool_LBB3_515
objtool_LBB3_466:
        call pe_edits
        test eax, eax
        je objtool_LBB3_469
        lea eax, [r14 - 1]
        cmp eax, 2
        jb objtool_LBB3_487
        lea eax, [r12 - 1]
        cmp eax, 1
        jbe objtool_LBB3_487
objtool_LBB3_469:
        cmp byte[extract_symbol], 1
        jne objtool_LBB3_498
        cmp r14d, 1
        jne objtool_LBB3_488
objtool_LBB3_471:
        lea rax, [objtool_L_str_136]
        jmp objtool_LBB3_513
objtool_LBB3_472:
        xor ecx, ecx
        mov bl, 1
        mov r15d, r12d
        jmp objtool_LBB3_515
objtool_LBB3_473:
        cmp byte[srec_force], 0
        jne objtool_LBB3_485
        test byte[srec_length_set], 1
        jne objtool_LBB3_485
        test edx, edx
        sete cl
        cmp r14d, 1
        jne objtool_LBB3_450
        test edx, edx
        jne objtool_LBB3_450
        cmp byte[start_set], 0
        jne objtool_LBB3_480
        cmp byte[start_adjust+8], 0
        mov cl, 1
        je objtool_LBB3_450
        cmp byte[section_adjust+8], 0
        jne objtool_LBB3_450
objtool_LBB3_480:
        lea rax, [objtool_L_str_133]
        jmp objtool_LBB3_513
objtool_LBB3_481:
        lea rax, [objtool_L_str_134]
        jmp objtool_LBB3_513
objtool_LBB3_482:
        xor ecx, ecx
        xor ebx, ebx
        jmp objtool_LBB3_516
objtool_LBB3_483:
        xor ecx, ecx
        push 3
        jmp objtool_LBB3_484
objtool_LBB3_485:
        lea rax, [objtool_L_str_132]
        jmp objtool_LBB3_513
objtool_LBB3_486:
        xor ecx, ecx
        push 4
objtool_LBB3_484:
        pop rax
objtool_LBB3_1029:
        mov dword[rbp - 44], eax
        jmp objtool_LBB3_516
objtool_LBB3_487:
        lea rax, [objtool_L_str_135]
        jmp objtool_LBB3_513
objtool_LBB3_488:
        cmp dword[reverse_group], 0
        jne objtool_LBB3_471
        cmp dword[stride], 0
        jne objtool_LBB3_471
        test byte[padding], 1
        jne objtool_LBB3_471
        cmp dword[debug_mode], 0
        jne objtool_LBB3_471
        test byte[debug_only], 1
        jne objtool_LBB3_471
        cmp dword[dwo], 2
        je objtool_LBB3_471
        mov ecx, dword[rule_count]
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        imul rcx, rcx, 48
        add rcx, 48
        lea rsi, [rules]
objtool_LBB3_495:
        lea rdx, [rax + 48]
        cmp rcx, rdx
        je objtool_LBB3_498
        cmp dword[rax + rsi], 13
        mov rax, rdx
        jne objtool_LBB3_495
        lea rax, [objtool_L_str_137]
        jmp objtool_LBB3_513
objtool_LBB3_498:
        mov eax, dword[debug_mode]
        cmp eax, 2
        jl objtool_LBB3_502
        mov rcx, qword[section_prefix]
        test rcx, rcx
        je objtool_LBB3_502
        cmp byte[rcx], 0
        je objtool_LBB3_503
        lea rax, [objtool_L_str_138]
        jmp objtool_LBB3_513
objtool_LBB3_502:
        test eax, eax
        je objtool_LBB3_508
objtool_LBB3_503:
        mov eax, r14d
        and eax, -3
        cmp eax, 1
        je objtool_LBB3_512
        cmp r12d, 1
        je objtool_LBB3_512
        cmp dword[reverse_group], 0
        jne objtool_LBB3_512
        cmp dword[stride], 0
        jne objtool_LBB3_512
        test byte[editing], 1
        jne objtool_LBB3_512
objtool_LBB3_508:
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
objtool_LBB3_509:
        lea rdi, [rcx + 24]
        cmp rdx, rdi
        je objtool_LBB3_990
        movzx r8d, byte[rcx + rsi + 17]
        mov rcx, rdi
        test eax, r8d
        jne objtool_LBB3_509
        lea rax, [objtool_L_str_140]
        jmp objtool_LBB3_513
objtool_LBB3_512:
        lea rax, [objtool_L_str_139]
objtool_LBB3_513:
        mov qword[option_error], rax
objtool_LBB3_514:
        xor ecx, ecx
objtool_LBB3_515:
        mov dword[rbp - 44], 0
objtool_LBB3_516:
        cmp dword[rbp - 128], 0
        lea rax, [objtool_L_str_1]
        lea rdx, [objtool_L_str]
        cmove rdx, rax
        mov qword[rbp - 208], rdx
        test cl, cl
        je objtool_LBB3_528
        cmp dword[response_count], 0
        je objtool_LBB3_528
        mov rdi, qword[output_path]
        test rdi, rdi
        je objtool_LBB3_521
        call response_output
        test eax, eax
        je objtool_LBB3_522
objtool_LBB3_520:
        lea rax, [objtool_L_str_2]
        mov qword[option_error], rax
        jmp objtool_LBB3_529
objtool_LBB3_521:
        call dump_only
        test eax, eax
        je objtool_LBB3_537
objtool_LBB3_522:
        lea r14, [rules+16]
        mov eax, dword[rule_count]
        xor r12d, r12d
objtool_LBB3_523:
        movsxd rcx, eax
        cmp r12, rcx
        jge objtool_LBB3_528
        cmp dword[r14 - 16], 14
        jne objtool_LBB3_527
        mov rdi, qword[r14]
        call response_output
        test eax, eax
        jne objtool_LBB3_520
        mov eax, dword[rule_count]
objtool_LBB3_527:
        inc r12
        add r14, 48
        jmp objtool_LBB3_523
objtool_LBB3_528:
        cmp qword[option_error], 0
        je objtool_LBB3_532
objtool_LBB3_529:
        mov rdi, qword[rbp - 208]
        call print
        lea rdi, [objtool_L_str_3]
        call print
        mov rdi, qword[option_error]
        call print
        lea rdi, [objtool_L_str_4]
objtool_LBB3_530:
        call print
        push 1
        pop rbx
objtool_LBB3_531:
        mov eax, ebx
        add rsp, 376
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB3_532:
        mov eax, dword[rbp - 44]
        cmp eax, 1
        mov r12, qword[rbp - 208]
        je objtool_LBB3_542
        cmp eax, 4
        je objtool_LBB3_540
        cmp eax, 3
        jne objtool_LBB3_979
        mov rdi, r12
        call print
        lea rdi, [objtool_L_str_5]
        call print
objtool_LBB3_536:
        xor ebx, ebx
        jmp objtool_LBB3_531
objtool_LBB3_537:
        lea r14, [files]
        xor r12d, r12d
objtool_LBB3_538:
        movsxd rax, dword[file_count]
        cmp r12, rax
        jge objtool_LBB3_522
        mov rdi, qword[r14]
        call response_output
        inc r12
        add r14, 8
        test eax, eax
        je objtool_LBB3_538
        jmp objtool_LBB3_520
objtool_LBB3_540:
        mov rdi, r12
        call print
        lea rdi, [objtool_L_str_6]
        call print
        xor ebx, ebx
        cmp dword[rbp - 128], 0
        jne objtool_LBB3_531
        lea rdi, [objtool_L_str_7]
        call print
        jmp objtool_LBB3_531
objtool_LBB3_542:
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
        je objtool_LBB3_989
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
        je objtool_LBB3_545
        movzx ecx, byte[editing]
        shl ecx, 26
        add rax, rcx
        mov qword[name_buffer], rax
        mov edx, dword[prefix_len]
        mov rdi, rax
        call memcpy
objtool_LBB3_545:
        lea r15, [files]
        xor r13d, r13d
        xor eax, eax
        mov qword[rbp - 56], rax
objtool_LBB3_546:
        movsxd rax, dword[file_count]
        cmp r13, rax
        jge objtool_LBB3_982
        mov qword[rbp - 128], r13
        mov r13, qword[r15 + 8*r13]
        mov rbx, qword[output_path]
        call dump_only
        test eax, eax
        sete al
        test rbx, rbx
        cmove rbx, r13
        setne cl
        or cl, al
        mov al, byte[preserve_dates]
        mov byte[rbp - 44], cl
        and al, cl
        and dword[name_conflict], 0
        mov qword[rbp - 200], rbx
        mov qword[hex_filename], rbx
        and qword[transform_error], 0
        mov byte[rbp - 240], al
        cmp al, 1
        jne objtool_LBB3_549
        push 11
        pop rdi
        push 13
        pop rsi
        mov rdx, r13
        lea rcx, [rbp - 288]
        xor r8d, r8d
        call object_call
        lea rbx, [objtool_L_str_190]
        test rax, rax
        jne objtool_LBB3_883
objtool_LBB3_549:
        mov rsi, qword[source_bytes]
        mov rdi, r13
        mov edx, 67108864
        call snapshot
        lea rbx, [objtool_L_str_191]
        test rax, rax
        js objtool_LBB3_883
        mov r14, rax
        mov dword[input_size], r14d
        call pe_edits
        mov ecx, dword[input_format]
        test eax, eax
        jne objtool_LBB3_656
        cmp ecx, 6
        je objtool_LBB3_656
        cmp dword[output_format], 6
        je objtool_LBB3_656
objtool_LBB3_553:
        cmp byte[editing], 0
        jne objtool_LBB3_659
        cmp dword[dumps], 0
        jne objtool_LBB3_659
        cmp dword[map_count], 0
        jne objtool_LBB3_659
objtool_LBB3_556:
        cmp byte[verbose], 1
        jne objtool_LBB3_558
        lea rdi, [objtool_L_str_195]
        call print
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_196]
        call print
        mov rdi, qword[rbp - 200]
        call print
        lea rdi, [objtool_L_str_4]
        call print
objtool_LBB3_558:
        cmp dword[input_format], 1
        je objtool_LBB3_667
        mov r15d, dword[input_size]
        cmp r15d, 8
        jb objtool_LBB3_667
        mov rbx, qword[source_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_197]
        call starts
        test eax, eax
        je objtool_LBB3_667
        mov qword[rbp - 64], rbx
        cmp dword[dumps], 0
        lea rax, [objtool_L_str_201]
        jne objtool_LBB3_879
        cmp dword[output_format], 1
        lea rax, [objtool_L_str_202]
        je objtool_LBB3_879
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
        mov dword[rbp - 136], 0
        mov dword[rbp - 160], 0
        mov dword[rbp - 88], 0
        xor eax, eax
        mov qword[rbp - 80], rax
        xor eax, eax
        mov qword[rbp - 144], rax
        push 4
        pop rax
        mov dword[rbp - 96], eax
        push 8
        pop rax
        mov esi, eax
objtool_LBB3_564:
        mov ebx, r15d
        sub ebx, esi
        mov qword[rbp - 104], rcx
        jbe objtool_LBB3_720
        mov qword[rbp - 72], rsi
        cmp ebx, 60
        jb objtool_LBB3_878
        mov r13d, dword[rbp - 72]
        add r13, qword[rbp - 64]
        cmp byte[r13 + 58], 96
        jne objtool_LBB3_878
        cmp byte[r13 + 59], 10
        jne objtool_LBB3_878
        lea rdi, [r13 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_878
        lea rdi, [r13 + 28]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_878
        lea rdi, [r13 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_878
        lea rdi, [r13 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_878
        lea rdi, [r13 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 164]
        call ar_number
        test eax, eax
        je objtool_LBB3_878
        mov edi, dword[rbp - 164]
        mov eax, edi
        and eax, 1
        lea edx, [rax + rdi]
        add ebx, -60
        cmp edx, ebx
        ja objtool_LBB3_878
        lea r8, [r13 + 60]
        test eax, eax
        je objtool_LBB3_576
        cmp byte[r8 + rdi], 10
        jne objtool_LBB3_878
objtool_LBB3_576:
        lea rcx, [r13 + 59]
        push 15
        pop rax
        xor r12d, r12d
objtool_LBB3_577:
        cmp r12, 16
        je objtool_LBB3_878
        mov r14d, eax
        inc r12
        dec rax
        cmp byte[r13 + r14], 32
        je objtool_LBB3_577
        cmp r12d, 16
        jne objtool_LBB3_582
        cmp byte[r13], 47
        jne objtool_LBB3_582
        mov rsi, qword[rbp - 72]
        cmp esi, 8
        je objtool_LBB3_586
        jmp objtool_LBB3_587
objtool_LBB3_582:
        mov qword[rbp - 224], rcx
        mov qword[rbp - 176], r8
        mov qword[rbp - 152], rdi
        mov qword[rbp - 192], rdx
        push 17
        pop rbx
        sub rbx, r12
        mov rdi, r13
        mov esi, ebx
        lea rdx, [objtool_L_str_210]
        call ar_label
        test eax, eax
        je objtool_LBB3_594
        mov rsi, qword[rbp - 72]
        cmp esi, 8
        mov rdx, qword[rbp - 192]
        mov rdi, qword[rbp - 152]
        mov r8, qword[rbp - 176]
        jne objtool_LBB3_587
        cmp r12d, 16
        je objtool_LBB3_586
        mov dword[archive+48], 8
        push 8
        pop rax
        mov dword[rbp - 96], eax
objtool_LBB3_586:
        mov qword[archive], r8
        mov dword[archive+24], edi
        mov rax, r8
        mov qword[rbp - 80], r8
        jmp objtool_LBB3_634
objtool_LBB3_587:
        cmp qword[rbp - 80], 0
        je objtool_LBB3_878
        cmp dword[rbp - 88], 0
        jne objtool_LBB3_878
        cmp dword[rbp - 96], 4
        jne objtool_LBB3_878
        cmp qword[rbp - 112], 0
        jne objtool_LBB3_878
        cmp r12d, 16
        jne objtool_LBB3_878
        mov rcx, qword[rbp - 104]
        mov eax, ecx
        and eax, 1
        add eax, ecx
        add eax, 68
        cmp dword[rbp - 72], eax
        jne objtool_LBB3_878
        mov qword[archive+8], r8
        mov dword[archive+28], edi
        mov dword[rbp - 88], 0
        mov rax, r8
        mov qword[rbp - 112], r8
        mov rax, qword[rbp - 104]
        mov edi, eax
        push 4
        pop rax
        mov dword[rbp - 96], eax
objtool_LBB3_655:
        mov rsi, qword[rbp - 72]
        jmp objtool_LBB3_634
objtool_LBB3_594:
        cmp r12d, 15
        mov rdx, qword[rbp - 192]
        mov rsi, qword[rbp - 152]
        mov r8, qword[rbp - 176]
        jne objtool_LBB3_605
        cmp byte[r13], 47
        jne objtool_LBB3_617
        cmp byte[r13 + 1], 47
        jne objtool_LBB3_617
        cmp qword[rbp - 144], 0
        jne objtool_LBB3_878
        cmp dword[rbp - 120], 0
        jne objtool_LBB3_878
        cmp dword[rbp - 88], 0
        jne objtool_LBB3_878
        mov qword[archive+16], r8
        mov dword[archive+32], esi
        xor eax, eax
objtool_LBB3_601:
        cmp rsi, rax
        je objtool_LBB3_639
        movzx ecx, byte[r8 + rax]
        cmp ecx, 10
        je objtool_LBB3_639
        test ecx, ecx
        je objtool_LBB3_638
        inc rax
        jmp objtool_LBB3_601
objtool_LBB3_605:
        and dword[rbp - 352], 0
        cmp ebx, 3
        jb objtool_LBB3_618
        mov rdi, r13
        lea rsi, [objtool_L_str_208]
        call starts
        test eax, eax
        je objtool_LBB3_618
        cmp qword[rbp - 144], 0
        jne objtool_LBB3_878
        cmp qword[rbp - 80], 0
        je objtool_LBB3_610
        cmp dword[rbp - 88], 0
        je objtool_LBB3_878
objtool_LBB3_610:
        lea rdi, [r13 + 3]
        push 14
        pop rsi
        sub esi, r12d
        push 10
        pop rdx
        lea rcx, [rbp - 352]
        call ar_number
        mov rdx, qword[rbp - 152]
        test eax, eax
        je objtool_LBB3_878
        mov eax, dword[rbp - 352]
        mov qword[rbp - 184], rax
        test eax, eax
        je objtool_LBB3_878
        cmp dword[rbp - 184], edx
        ja objtool_LBB3_878
        cmp dword[rbp - 184], 272
        ja objtool_LBB3_878
        mov rax, qword[rbp - 184]
        mov rcx, qword[rbp - 224]
objtool_LBB3_615:
        mov r14, rax
        sub rax, 1
        jb objtool_LBB3_635
        cmp byte[rcx + r14], 0
        je objtool_LBB3_615
        jmp objtool_LBB3_636
objtool_LBB3_617:
        and dword[rbp - 352], 0
objtool_LBB3_618:
        and dword[archive+60], 0
        push 16
        pop rax
        sub rax, r12
        cmp byte[r13 + r14], 47
        mov r14, rax
        cmovne r14d, ebx
        xor eax, eax
        mov qword[rbp - 184], rax
        mov rbx, r13
objtool_LBB3_619:
        cmp byte[r13], 47
        jne objtool_LBB3_627
        inc r13
        mov r12, r14
        lea esi, [r14 - 1]
        mov rdi, r13
        push 10
        pop rdx
        lea rcx, [rbp - 364]
        call ar_number
        test eax, eax
        je objtool_LBB3_878
        mov eax, dword[rbp - 364]
        cmp eax, dword[rbp - 136]
        jae objtool_LBB3_878
        test rax, rax
        je objtool_LBB3_624
        lea ecx, [rax - 1]
        cmp dword[rbp - 160], 0
        mov rdx, qword[rbp - 144]
        movzx ecx, byte[rdx + rcx]
        mov edx, 0
        push 10
        pop rsi
        cmove edx, esi
        cmp edx, ecx
        jne objtool_LBB3_878
objtool_LBB3_624:
        mov rcx, qword[rbp - 144]
        cmp byte[rcx + rax], 32
        jb objtool_LBB3_878
objtool_LBB3_625:
        cmp dword[rbp - 120], 4096
        mov rdi, qword[rbp - 152]
        je objtool_LBB3_878
        mov rcx, qword[rbp - 120]
        mov eax, ecx
        inc ecx
        mov dword[archive+36], ecx
        imul rax, rax, 36
        mov r8, qword[rbp - 184]
        sub edi, r8d
        lea rdx, [archive]
        mov rsi, qword[rbp - 72]
        mov dword[rax + rdx + 76], esi
        mov dword[rax + rdx + 80], edi
        and dword[rax + rdx + 84], 0
        mov dword[rax + rdx + 88], r8d
        mov dword[rax + rdx + 92], r12d
        and qword[rax + rdx + 96], 0
        and dword[rax + rdx + 104], 0
        and word[rax + rdx + 108], 0
        mov byte[rax + rdx + 110], 0
        mov eax, ecx
        mov qword[rbp - 120], rax
        mov rcx, qword[rbp - 104]
        jmp objtool_LBB3_633
objtool_LBB3_627:
        mov rdi, rbx
        mov esi, r14d
        call ar_name
        test eax, eax
        je objtool_LBB3_878
        mov rdi, rbx
        mov esi, r14d
        lea rdx, [objtool_L_str_211]
        call ar_label
        mov dword[rbp - 224], eax
        mov rdi, rbx
        mov r12, r14
        mov esi, r14d
        lea rdx, [objtool_L_str_212]
        call ar_label
        mov r13d, eax
        mov r14b, 1
        test eax, eax
        jne objtool_LBB3_631
        mov rdi, rbx
        mov rsi, r12
        mov qword[rbp - 256], r12
        lea rdx, [objtool_L_str_213]
        call ar_label
        test eax, eax
        setne r14b
        or eax, dword[rbp - 224]
        jne objtool_LBB3_631
        mov rdi, rbx
        mov rsi, qword[rbp - 256]
        lea rdx, [objtool_L_str_214]
        call ar_label
        test eax, eax
        je objtool_LBB3_625
objtool_LBB3_631:
        cmp dword[rbp - 72], 8
        mov rcx, qword[rbp - 152]
        jne objtool_LBB3_878
        mov rsi, qword[rbp - 184]
        mov eax, esi
        mov rdx, qword[rbp - 176]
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
        or r13d, dword[rbp - 224]
        mov dword[archive+52], r13d
        mov rax, rdx
        mov qword[rbp - 80], rdx
        mov rsi, qword[rbp - 72]
objtool_LBB3_633:
        mov edi, ecx
        mov rdx, qword[rbp - 192]
objtool_LBB3_634:
        add esi, edx
        add esi, 60
        mov ecx, edi
        jmp objtool_LBB3_564
objtool_LBB3_635:
        xor r14d, r14d
objtool_LBB3_636:
        mov rbx, qword[rbp - 176]
        mov dword[archive+56], 1
        mov rcx, qword[rbp - 72]
        mov rax, qword[rbp - 184]
        add eax, ecx
        add eax, 60
        add ecx, edx
        add ecx, 60
        or ecx, eax
        test cl, 7
        je objtool_LBB3_619
        and dword[archive+60], 0
        jmp objtool_LBB3_619
objtool_LBB3_638:
        mov dword[archive+68], 1
        push 1
        pop rax
        mov dword[rbp - 160], eax
objtool_LBB3_639:
        xor eax, eax
        mov qword[rbp - 120], rax
        xor ebx, ebx
        cmp dword[rbp - 160], 0
        sete bl
        mov r12d, 0
        push 10
        pop rax
        cmove r12d, eax
        neg ebx
        xor ecx, ecx
objtool_LBB3_640:
        cmp ecx, esi
        jae objtool_LBB3_654
        lea eax, [rcx + 1]
        mov edi, ecx
        cmp eax, esi
        jne objtool_LBB3_644
        mov al, byte[r8 + rdi]
        cmp al, r12b
        je objtool_LBB3_654
        cmp al, 10
        je objtool_LBB3_654
objtool_LBB3_644:
        cmp ecx, esi
        mov r14d, esi
        cmova r14d, ecx
        mov rax, rdi
objtool_LBB3_645:
        cmp rax, rsi
        jae objtool_LBB3_649
        cmp byte[r8 + rax], r12b
        je objtool_LBB3_648
        inc rax
        jmp objtool_LBB3_645
objtool_LBB3_648:
        mov r14d, eax
objtool_LBB3_649:
        cmp r14d, esi
        je objtool_LBB3_878
        cmp r14d, ecx
        je objtool_LBB3_878
        cmp dword[rbp - 160], 0
        jne objtool_LBB3_653
        lea eax, [r14 - 1]
        cmp byte[r8 + rax], 47
        jne objtool_LBB3_878
objtool_LBB3_653:
        add rdi, r8
        mov esi, ebx
        sub esi, ecx
        add esi, r14d
        call ar_name
        mov r8, qword[rbp - 176]
        mov rsi, qword[rbp - 152]
        mov rdx, qword[rbp - 192]
        add r14d, eax
        mov ecx, r14d
        test eax, eax
        jne objtool_LBB3_640
        jmp objtool_LBB3_878
objtool_LBB3_654:
        mov eax, esi
        mov dword[rbp - 136], esi
        mov rax, qword[rbp - 104]
        mov edi, eax
        mov dword[rbp - 88], 0
        mov rax, r8
        mov qword[rbp - 144], r8
        jmp objtool_LBB3_655
objtool_LBB3_656:
        lea rbx, [objtool_L_str_192]
        test r14d, -64
        je objtool_LBB3_883
        lea rbx, [objtool_L_str_192]
        cmp ecx, 1
        je objtool_LBB3_883
        mov rax, qword[source_bytes]
        cmp word[rax], 23117
        lea rbx, [objtool_L_str_192]
        je objtool_LBB3_553
        jmp objtool_LBB3_883
objtool_LBB3_659:
        cmp byte[rbp - 44], 0
        je objtool_LBB3_668
        mov rdi, qword[rbp - 200]
        call writable
        lea rbx, [objtool_L_str_193]
        test eax, eax
        je objtool_LBB3_883
        cmp dword[map_count], 0
        je objtool_LBB3_668
        mov rdi, qword[rbp - 200]
        lea rsi, [path_a]
        call normalize
        lea rbx, [objtool_L_str_193]
        test eax, eax
        je objtool_LBB3_883
        lea rbx, [map_files]
        xor r14d, r14d
objtool_LBB3_664:
        mov eax, dword[map_count]
        cmp r14, rax
        jae objtool_LBB3_668
        mov rdi, qword[rbx]
        call distinct
        inc r14
        add rbx, 8
        test eax, eax
        jne objtool_LBB3_664
        lea rbx, [objtool_L_str_193]
        jmp objtool_LBB3_883
objtool_LBB3_667:
        mov rdi, r13
        call rewrite_object
        jmp objtool_LBB3_880
objtool_LBB3_668:
        xor ebx, ebx
objtool_LBB3_669:
        movsxd rax, dword[rule_count]
        cmp rbx, rax
        jge objtool_LBB3_691
        imul r14, rbx, 48
        lea rax, [rules]
        cmp dword[r14 + rax], 12
        jl objtool_LBB3_688
        lea r15, [rules]
        mov rdi, qword[r14 + r15 + 16]
        lea rsi, [path_a]
        call normalize
        test eax, eax
        je objtool_LBB3_689
        cmp byte[rbp - 44], 0
        je objtool_LBB3_674
        mov rdi, qword[rbp - 200]
        call distinct
        test eax, eax
        je objtool_LBB3_689
objtool_LBB3_674:
        lea rax, [r15 + r14]
        cmp dword[rax], 14
        jne objtool_LBB3_688
        mov rdi, r13
        call distinct
        test eax, eax
        je objtool_LBB3_689
        lea rax, [rules]
        add rax, r14
        add rax, 16
        mov rdi, qword[rax]
        call writable
        test eax, eax
        je objtool_LBB3_689
        lea r14, [map_files]
        xor r15d, r15d
objtool_LBB3_678:
        mov eax, dword[map_count]
        cmp r15, rax
        jae objtool_LBB3_680
        mov rdi, qword[r14]
        call distinct
        inc r15
        add r14, 8
        test eax, eax
        jne objtool_LBB3_678
        jmp objtool_LBB3_689
objtool_LBB3_680:
        mov eax, dword[rule_count]
        lea r14, [rules+16]
        xor r15d, r15d
objtool_LBB3_681:
        movsxd rcx, eax
        cmp r15, rcx
        jge objtool_LBB3_688
        mov ecx, dword[r14 - 16]
        lea edx, [rcx - 12]
        cmp edx, 2
        jae objtool_LBB3_685
objtool_LBB3_683:
        mov rdi, qword[r14]
        call distinct
        test eax, eax
        je objtool_LBB3_689
        mov eax, dword[rule_count]
        jmp objtool_LBB3_687
objtool_LBB3_685:
        cmp ecx, 14
        jne objtool_LBB3_687
        cmp r15, rbx
        jb objtool_LBB3_683
objtool_LBB3_687:
        inc r15
        add r14, 48
        jmp objtool_LBB3_681
objtool_LBB3_688:
        inc rbx
        lea r15, [files]
        jmp objtool_LBB3_669
objtool_LBB3_689:
        lea rbx, [objtool_L_str_193]
objtool_LBB3_690:
        lea r15, [files]
        jmp objtool_LBB3_883
objtool_LBB3_691:
        cmp byte[editing], 1
        jne objtool_LBB3_556
        xor ebx, ebx
        xor esi, esi
objtool_LBB3_693:
        movsxd rcx, eax
        cmp rbx, rcx
        jge objtool_LBB3_556
        imul rdi, rbx, 48
        lea rdx, [rules]
        mov ecx, dword[rdi + rdx]
        and ecx, -2
        cmp ecx, 12
        jne objtool_LBB3_717
        mov eax, esi
        mov r8, qword[section_bytes]
        mov qword[rbp - 104], rax
        add r8, rax
        cmp byte[rdi + rdx + 46], 0
        mov qword[rbp - 72], rdi
        mov r14, qword[rdi + rdx + 16]
        mov dword[rbp - 64], esi
        je objtool_LBB3_715
        mov qword[rbp - 96], rbx
        lea rax, [r14 + 1]
        mov rbx, r14
objtool_LBB3_697:
        movzx ecx, byte[rax - 1]
        lea edx, [rcx - 47]
        cmp edx, 45
        ja objtool_LBB3_700
        mov rsi, 35184372090881
        bt rsi, rdx
        jae objtool_LBB3_700
        mov rbx, rax
        jmp objtool_LBB3_701
objtool_LBB3_700:
        test ecx, ecx
        je objtool_LBB3_702
objtool_LBB3_701:
        inc rax
        jmp objtool_LBB3_697
objtool_LBB3_702:
        mov qword[rbp - 80], r8
        mov rdi, rbx
        call length
        test eax, eax
        je objtool_LBB3_719
        mov r12d, eax
        and r12d, -4
        mov edx, 67108864
        sub edx, dword[rbp - 64]
        lea ecx, [r12 + 8]
        cmp ecx, edx
        ja objtool_LBB3_718
        mov dword[rbp - 88], eax
        mov dword[rbp - 112], ecx
        mov rsi, qword[result_bytes]
        mov rdi, r14
        mov edx, 67108864
        call snapshot
        test rax, rax
        js objtool_LBB3_718
        add r12d, 4
        mov rcx, qword[result_bytes]
        push -1
        pop r15
        xor edx, edx
        mov rdi, qword[rbp - 80]
objtool_LBB3_706:
        cmp rdx, rax
        je objtool_LBB3_711
        movzx esi, byte[rcx + rdx]
        xor r15d, esi
        push 8
        pop rsi
objtool_LBB3_708:
        sub esi, 1
        jb objtool_LBB3_710
        mov r8d, r15d
        shr r8d, 1
        and r15d, 1
        neg r15d
        and r15d, -306674912
        xor r15d, r8d
        jmp objtool_LBB3_708
objtool_LBB3_710:
        inc rdx
        jmp objtool_LBB3_706
objtool_LBB3_711:
        mov r14d, dword[rbp - 88]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov rdx, qword[rbp - 80]
        add r14, rdx
        mov eax, r12d
        sub eax, dword[rbp - 88]
        xor ecx, ecx
        mov rbx, qword[rbp - 96]
        mov esi, dword[rbp - 64]
objtool_LBB3_712:
        cmp rax, rcx
        je objtool_LBB3_714
        mov byte[r14 + rcx], 0
        inc rcx
        jmp objtool_LBB3_712
objtool_LBB3_714:
        mov eax, r12d
        not r15d
        mov dword[rdx + rax], r15d
        mov eax, dword[rbp - 112]
        mov r12, qword[rbp - 208]
        lea r15, [files]
        jmp objtool_LBB3_716
objtool_LBB3_715:
        mov edx, 67108864
        sub edx, esi
        mov rdi, r14
        mov rsi, r8
        call snapshot
        mov esi, dword[rbp - 64]
        test rax, rax
        js objtool_LBB3_719
objtool_LBB3_716:
        mov rdi, qword[rbp - 104]
        add rdi, qword[section_bytes]
        lea rcx, [rules]
        mov rdx, qword[rbp - 72]
        mov qword[rdx + rcx + 32], rdi
        mov dword[rdx + rcx + 40], eax
        add esi, eax
        mov eax, dword[rule_count]
objtool_LBB3_717:
        inc rbx
        jmp objtool_LBB3_693
objtool_LBB3_718:
        lea rbx, [objtool_L_str_194]
        mov r12, qword[rbp - 208]
        jmp objtool_LBB3_883
objtool_LBB3_719:
        lea rbx, [objtool_L_str_194]
        jmp objtool_LBB3_883
objtool_LBB3_720:
        cmp qword[rbp - 80], 0
        je objtool_LBB3_743
        cmp dword[rbp - 88], 0
        je objtool_LBB3_724
        push 1
        pop rdi
        call bsd_check_map
        test eax, eax
        je objtool_LBB3_738
        mov dword[archive+64], 1
        jmp objtool_LBB3_743
objtool_LBB3_724:
        mov ebx, ecx
        lea rax, [objtool_L_str_203]
        sub ebx, dword[rbp - 96]
        jb objtool_LBB3_879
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
        lea rax, [objtool_L_str_203]
        mov rdx, rsi
        mov qword[rbp - 88], rsi
        cmp esi, ecx
        mov rcx, qword[rbp - 104]
        ja objtool_LBB3_879
        mov r15d, ecx
        mov rdx, qword[rbp - 88]
        lea ebx, [rdx + 1]
        mov eax, dword[rbp - 96]
        imul ebx, eax
        mov r12d, eax
        mov rax, qword[rbp - 80]
        add r12, rax
        mov edx, edx
        mov qword[rbp - 72], rdx
        xor r13d, r13d
objtool_LBB3_727:
        mov r14d, ebx
        cmp r13, qword[rbp - 72]
        jae objtool_LBB3_867
        cmp ebx, ecx
        jae objtool_LBB3_867
        cmp byte[rax + r14], 0
        je objtool_LBB3_878
        mov esi, dword[rbp - 96]
        mov edi, esi
        imul edi, r13d
        add rdi, r12
        xor edx, edx
        call ar_read
        mov edi, eax
        call ar_target
        test eax, eax
        je objtool_LBB3_878
        mov rcx, qword[rbp - 104]
        cmp ebx, ecx
        cmovbe ebx, ecx
        mov rax, qword[rbp - 80]
objtool_LBB3_732:
        cmp r15, r14
        je objtool_LBB3_736
        cmp byte[rax + r14], 0
        je objtool_LBB3_735
        inc r14
        jmp objtool_LBB3_732
objtool_LBB3_735:
        mov ebx, r14d
objtool_LBB3_736:
        cmp ebx, r15d
        je objtool_LBB3_878
        inc ebx
        inc r13
        jmp objtool_LBB3_727
objtool_LBB3_738:
        mov eax, dword[archive+36]
        imul rax, rax, 36
        xor ecx, ecx
        lea rdx, [archive]
objtool_LBB3_739:
        cmp rax, rcx
        je objtool_LBB3_741
        mov byte[rcx + rdx + 109], 0
        add rcx, 36
        jmp objtool_LBB3_739
objtool_LBB3_741:
        xor edi, edi
        call bsd_check_map
        mov ecx, eax
objtool_LBB3_742:
        lea rax, [objtool_L_str_203]
        test ecx, ecx
        je objtool_LBB3_879
objtool_LBB3_743:
        mov r14, qword[ar_stage]
        test r14, r14
        jne objtool_LBB3_745
        mov edi, 67108864
        call workspace
        mov r14, rax
        mov qword[ar_stage], rax
        lea rax, [objtool_L_str_204]
        test r14, r14
        je objtool_LBB3_879
objtool_LBB3_745:
        mov rsi, qword[archive+16]
        test rsi, rsi
        mov qword[rbp - 160], r14
        je objtool_LBB3_747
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
        jmp objtool_LBB3_748
objtool_LBB3_747:
        xor ecx, ecx
objtool_LBB3_748:
        lea r14, [archive]
        xor r15d, r15d
objtool_LBB3_749:
        mov qword[rbp - 104], rcx
        mov eax, dword[archive+36]
        mov ecx, ecx
        mov qword[rbp - 72], rcx
        cmp r15, rax
        jae objtool_LBB3_842
        imul rdx, r15, 36
        mov esi, dword[rdx + r14 + 76]
        mov eax, dword[rdx + r14 + 88]
        mov rcx, qword[rbp - 64]
        mov qword[rbp - 96], rsi
        add rsi, rcx
        lea r12, [rax + rsi + 60]
        mov qword[source_bytes], r12
        mov r13d, dword[rdx + r14 + 80]
        mov dword[input_size], r13d
        cmp r13, 4
        mov qword[rbp - 88], rdx
        jb objtool_LBB3_752
        mov eax, dword[r12]
        cmp eax, 1179403647
        sete dl
        jmp objtool_LBB3_754
objtool_LBB3_752:
        cmp r13d, 2
        jb objtool_LBB3_755
        movzx eax, word[r12]
        xor edx, edx
objtool_LBB3_754:
        mov bl, 1
        cmp ax, -31132
        jne objtool_LBB3_756
        jmp objtool_LBB3_777
objtool_LBB3_755:
        xor edx, edx
objtool_LBB3_756:
        mov dword[rbp - 144], edx
        mov qword[rbp - 160], rsi
        call big_object
        test eax, eax
        setne bl
        cmp r13d, 4
        jb objtool_LBB3_776
        test eax, eax
        jne objtool_LBB3_776
        cmp dword[r12], -65536
        jne objtool_LBB3_776
        cmp r13d, 20
        jb objtool_LBB3_864
        cmp word[r12 + 4], 0
        jne objtool_LBB3_864
        cmp word[r12 + 6], -31132
        jne objtool_LBB3_864
        mov eax, dword[r12 + 12]
        lea ecx, [r13 - 20]
        cmp eax, ecx
        ja objtool_LBB3_864
        add rax, 20
        mov ecx, r13d
        sub ecx, eax
        jne objtool_LBB3_788
objtool_LBB3_764:
        movzx edx, word[r12 + 18]
        cmp edx, 19
        ja objtool_LBB3_897
        mov r10d, edx
        and r10d, 3
        cmp r10d, 3
        je objtool_LBB3_897
        cmp dx, 3
        ja objtool_LBB3_768
        cmp word[r12 + 16], 0
        je objtool_LBB3_897
objtool_LBB3_768:
        and edx, -4
        xor ecx, ecx
        cmp edx, 16
        sete cl
        or ecx, 2
        mov edx, eax
        xor esi, esi
        push 20
        pop rdi
objtool_LBB3_769:
        cmp esi, ecx
        je objtool_LBB3_813
        mov r9d, edi
        cmp edi, eax
        mov r8d, eax
        cmova r8d, edi
objtool_LBB3_771:
        cmp r9, rdx
        jae objtool_LBB3_775
        cmp byte[r12 + r9], 0
        je objtool_LBB3_774
        inc r9
        jmp objtool_LBB3_771
objtool_LBB3_774:
        mov r8d, r9d
objtool_LBB3_775:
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
        jne objtool_LBB3_769
        jmp objtool_LBB3_840
objtool_LBB3_776:
        test eax, eax
        sete al
        mov edx, dword[rbp - 144]
        mov ecx, edx
        not cl
        test cl, al
        mov r9, qword[rbp - 104]
        mov rsi, qword[rbp - 160]
        jne objtool_LBB3_785
objtool_LBB3_777:
        mov eax, dword[input_format]
        cmp eax, 3
        sete cl
        cmp eax, 2
        sete al
        test dl, cl
        jne objtool_LBB3_863
        and al, bl
        jne objtool_LBB3_863
        mov r13, r14
        mov r14, r15
        mov r15d, edx
        mov r12, rsi
        xor edi, edi
        call rewrite_object
        test rax, rax
        jne objtool_LBB3_879
        mov rdx, qword[result_bytes]
        mov eax, dword[used]
        mov qword[rbp - 80], rax
        test bl, bl
        mov r9, qword[rbp - 104]
        mov rsi, r12
        mov r11d, r15d
        mov qword[rbp - 120], r14
        mov qword[rbp - 112], rdx
        je objtool_LBB3_782
        mov eax, dword[coff_width]
        mov rbx, qword[rbp - 88]
        mov r14, r13
        mov byte[rbx + r13 + 108], al
        lea rcx, [rdx + 8]
        add rdx, 48
        cmp eax, 20
        cmove rcx, rdx
        mov edx, dword[rcx]
        mov dword[rbx + r13 + 96], edx
        mov ecx, dword[rcx + 4]
        mov dword[rbx + r13 + 100], ecx
        imul ecx, eax
        add ecx, edx
        mov dword[rbx + r13 + 104], ecx
        mov cl, 1
        jmp objtool_LBB3_795
objtool_LBB3_782:
        mov eax, dword[symtab]
        test rax, rax
        mov rbx, qword[rbp - 88]
        je objtool_LBB3_787
        mov rcx, qword[new_index]
        mov r10d, dword[rcx + 4*rax]
        test r10, r10
        mov r14, r13
        je objtool_LBB3_794
        mov rdi, qword[new_sections]
        shl r10, 6
        mov eax, dword[rdi + r10 + 24]
        mov dword[rbx + r14 + 96], eax
        mov rax, qword[rdi + r10 + 32]
        xor ecx, ecx
        xor edx, edx
        push 24
        pop r8
        div r8
        mov dword[rbx + r14 + 100], eax
        mov eax, dword[rdi + r10 + 40]
        shl rax, 6
        mov eax, dword[rdi + rax + 24]
        mov dword[rbx + r14 + 104], eax
        jmp objtool_LBB3_795
objtool_LBB3_785:
        mov qword[rbp - 112], r12
        mov rbx, qword[rbp - 88]
        cmp byte[rbx + r14 + 109], 0
        jne objtool_LBB3_866
        mov qword[rbp - 120], r15
        xor ecx, ecx
        xor r11d, r11d
        mov rdx, qword[rbp - 96]
        jmp objtool_LBB3_797
objtool_LBB3_787:
        xor ecx, ecx
        mov rdx, qword[rbp - 96]
        mov r14, r13
        jmp objtool_LBB3_796
objtool_LBB3_788:
        test r13b, 7
        jne objtool_LBB3_928
        cmp ecx, 7
        ja objtool_LBB3_928
        cmp dword[archive+60], 0
        je objtool_LBB3_928
        mov rdx, r13
        mov rcx, rax
objtool_LBB3_792:
        cmp rcx, r13
        jae objtool_LBB3_764
        cmp byte[r12 + rcx], 10
        lea rcx, [rcx + 1]
        je objtool_LBB3_792
        jmp objtool_LBB3_841
objtool_LBB3_794:
        xor ecx, ecx
objtool_LBB3_795:
        mov rdx, qword[rbp - 96]
objtool_LBB3_796:
        mov r13, qword[rbp - 80]
objtool_LBB3_797:
        mov rax, qword[rbp - 64]
        lea rdi, [rax + rdx]
        add rdi, 60
        lea r15, [rbx + r14]
        add r15, 88
        mov eax, dword[archive+60]
        mov edx, r13d
        neg edx
        and edx, 7
        test r11b, r11b
        mov r12d, 0
        cmovne r12d, edx
        test cl, cl
        cmovne r12d, edx
        test eax, eax
        cmove r12d, eax
        mov edx, dword[r15]
        test edx, edx
        cmove rdi, rsi
        mov qword[rbp - 96], rdi
        cmp dword[archive+56], 0
        je objtool_LBB3_799
        mov eax, dword[rbx + r14 + 92]
        push 4
        pop rdx
        sub edx, r9d
        sub edx, eax
        and edx, 7
        add edx, eax
        mov dword[r15], edx
objtool_LBB3_799:
        mov qword[rbp - 80], r13
        add edx, r12d
        add edx, r13d
        mov eax, edx
        and eax, 1
        lea r13d, [rax + rdx]
        add r13d, 60
        mov eax, 67108864
        sub eax, r9d
        cmp r13d, eax
        ja objtool_LBB3_862
        lea rax, [archive]
        mov dword[rbx + rax + 84], r9d
        mov rax, qword[ar_stage]
        mov r14, qword[rbp - 72]
        mov qword[rbp - 160], rax
        add r14, rax
        mov rdi, r14
        call ar_header
        cmp dword[r15], 0
        je objtool_LBB3_808
        mov rdi, r14
        lea rsi, [objtool_L_str_208]
        mov qword[rbp - 72], r14
        push 3
        pop r14
        mov rdx, r14
        call memcpy
        mov rax, qword[rbp - 72]
        lea rdi, [rax + 3]
        mov rax, r14
        mov r14, qword[rbp - 72]
objtool_LBB3_802:
        cmp rax, 16
        je objtool_LBB3_804
        mov byte[r14 + rax], 32
        inc rax
        jmp objtool_LBB3_802
objtool_LBB3_804:
        mov esi, dword[r15]
        call ar_decimal
        lea rdi, [r14 + 60]
        lea rax, [archive]
        mov rcx, rbx
        mov rbx, r14
        mov r14d, dword[rcx + rax + 92]
        mov rsi, qword[rbp - 96]
        mov rdx, r14
        call memcpy
        lea rax, [rbx + r14]
        add rax, 60
        mov ecx, dword[r15]
        sub ecx, r14d
        xor edx, edx
objtool_LBB3_805:
        cmp rcx, rdx
        je objtool_LBB3_807
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB3_805
objtool_LBB3_807:
        mov eax, dword[r15]
        mov r14, qword[rbp - 72]
        jmp objtool_LBB3_809
objtool_LBB3_808:
        xor eax, eax
objtool_LBB3_809:
        mov eax, eax
        lea rdi, [r14 + rax]
        add rdi, 60
        mov ebx, dword[rbp - 80]
        mov rsi, qword[rbp - 112]
        mov rdx, rbx
        call memcpy
        mov eax, dword[r15]
        add rax, r14
        add rax, 60
        add rax, rbx
        mov ecx, r12d
        xor edx, edx
        lea r14, [archive]
        mov rsi, qword[rbp - 104]
        mov r15, qword[rbp - 120]
objtool_LBB3_810:
        cmp rcx, rdx
        je objtool_LBB3_812
        mov byte[rax + rdx], 10
        inc rdx
        jmp objtool_LBB3_810
objtool_LBB3_812:
        add r13d, esi
        inc r15
        mov ecx, r13d
        jmp objtool_LBB3_749
objtool_LBB3_813:
        mov dword[rbp - 152], r10d
        mov qword[rbp - 80], r13
        mov qword[rbp - 112], r12
        mov qword[rbp - 120], r15
        cmp edi, eax
        jne objtool_LBB3_931
        cmp dword[address_count], 0
        jne objtool_LBB3_927
        cmp byte[section_adjust+8], 0
        jne objtool_LBB3_927
        cmp byte[start_set], 0
        jne objtool_LBB3_927
        cmp byte[start_adjust+8], 0
        jne objtool_LBB3_927
        cmp byte[extract_symbol], 0
        jne objtool_LBB3_934
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB3_935
        cmp dword[input_format], 2
        je objtool_LBB3_936
        cmp dword[output_format], 2
        je objtool_LBB3_936
        test byte[elf_rules], 1
        jne objtool_LBB3_936
        test byte[debug_only], 1
        jne objtool_LBB3_936
        cmp dword[dwo], 0
        jne objtool_LBB3_936
        test byte[editing], 1
        jne objtool_LBB3_936
        cmp dword[debug_mode], 0
        jne objtool_LBB3_936
        mov rax, qword[rbp - 112]
        lea r15, [rax + 20]
        mov rbx, qword[result_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_226]
        push 6
        pop rdx
        call memcpy
        mov qword[rbp - 136], rbx
        add rbx, 6
        mov rdi, r15
        call length
        lea edx, [rax + 1]
        mov rdi, rbx
        mov r14, r15
        mov rsi, r15
        call memcpy
        cmp dword[prefix_len], 0
        jne objtool_LBB3_926
        push 4
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        jne objtool_LBB3_926
        push 4
        pop rdi
        mov rsi, qword[rbp - 136]
        call find_rule
        test rax, rax
        jne objtool_LBB3_926
        mov eax, dword[rule_count]
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        imul r12, rax, 48
        xor r13d, r13d
objtool_LBB3_831:
        cmp r12, r13
        lea rax, [rules]
        je objtool_LBB3_839
        cmp dword[r13 + rax], 6
        jne objtool_LBB3_838
        lea rax, [rules]
        mov r15, qword[r13 + rax + 8]
        mov rbx, qword[r13 + rax + 16]
        mov rdi, r15
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_838
        mov rdi, r14
        mov rsi, r15
        call same
        test eax, eax
        jne objtool_LBB3_865
        mov rdi, qword[rbp - 136]
        mov rsi, r15
        call same
        test eax, eax
        jne objtool_LBB3_865
        mov rdi, r14
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_865
        mov rdi, qword[rbp - 136]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_865
objtool_LBB3_838:
        add r13, 48
        jmp objtool_LBB3_831
objtool_LBB3_839:
        mov eax, dword[rbp - 152]
        inc al
        lea r14, [archive]
        mov rbx, qword[rbp - 88]
        mov byte[rbx + r14 + 110], al
        mov dword[archive+72], 1
        xor ecx, ecx
        mov r9, qword[rbp - 104]
        mov r13, qword[rbp - 80]
        mov rsi, qword[rbp - 160]
        mov rdx, qword[rbp - 96]
        mov r11d, dword[rbp - 144]
        jmp objtool_LBB3_797
objtool_LBB3_840:
        lea rax, [objtool_L_str_220]
        jmp objtool_LBB3_879
objtool_LBB3_841:
        lea rax, [objtool_L_str_218]
        jmp objtool_LBB3_879
objtool_LBB3_842:
        mov rdi, qword[result_bytes]
        mov qword[rbp - 112], rdi
        lea rsi, [objtool_L_str_197]
        push 8
        pop rdx
        call memcpy
        cmp qword[archive], 0
        push 8
        pop rax
        mov dword[rbp - 80], eax
        je objtool_LBB3_963
        cmp byte[all], 1
        jne objtool_LBB3_847
        cmp dword[add_count], 0
        jne objtool_LBB3_847
        cmp dword[archive+72], 0
        jne objtool_LBB3_847
        cmp qword[archive+8], 0
        mov dword[rbp - 80], eax
        je objtool_LBB3_963
objtool_LBB3_847:
        cmp dword[dwo], 2
        mov dword[rbp - 80], eax
        je objtool_LBB3_963
        mov ecx, dword[archive+40]
        mov rax, qword[rbp - 112]
        add rax, 8
        mov qword[rbp - 136], rax
        mov eax, dword[archive+48]
        mov qword[rbp - 192], rax
        mov rax, rcx
        mov qword[rbp - 96], rcx
        test rcx, rcx
        je objtool_LBB3_850
        mov rax, qword[rbp - 64]
        lea rsi, [rax + 8]
        mov edx, dword[archive+44]
        add edx, 60
        mov rdi, qword[rbp - 136]
        call memcpy
objtool_LBB3_850:
        cmp qword[archive+8], 0
        je objtool_LBB3_852
        mov rsi, qword[archive]
        add rsi, -60
        mov rdi, qword[rbp - 136]
        push 60
        pop rbx
        mov rdx, rbx
        call memcpy
        mov rsi, qword[archive+8]
        add rsi, -60
        lea rdi, [rbp - 352]
        mov rdx, rbx
        call memcpy
objtool_LBB3_852:
        mov eax, dword[archive+44]
        cmp qword[rbp - 96], 0
        je objtool_LBB3_899
        mov ecx, eax
        and ecx, 7
        cmp ecx, 4
        je objtool_LBB3_899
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
objtool_LBB3_855:
        mov rcx, rax
        sub rax, 1
        jb objtool_LBB3_859
        movzx edi, byte[rdx + rcx]
        cmp rdi, 47
        ja objtool_LBB3_858
        bt r8, rdi
        jb objtool_LBB3_855
objtool_LBB3_858:
        cmp ecx, 21
        jae objtool_LBB3_925
objtool_LBB3_859:
        mov dword[archive+44], 20
        mov rax, qword[rbp - 112]
        lea rdi, [rax + 68]
        xor eax, eax
objtool_LBB3_860:
        cmp rax, 20
        je objtool_LBB3_898
        mov byte[rdi + rax], 0
        inc rax
        jmp objtool_LBB3_860
objtool_LBB3_862:
        lea rax, [objtool_L_str_207]
        jmp objtool_LBB3_879
objtool_LBB3_863:
        lea rax, [objtool_L_str_205]
        jmp objtool_LBB3_879
objtool_LBB3_864:
        lea rax, [objtool_L_str_216]
        jmp objtool_LBB3_879
objtool_LBB3_865:
        lea rax, [objtool_L_str_228]
        jmp objtool_LBB3_879
objtool_LBB3_866:
        lea rax, [objtool_L_str_206]
        jmp objtool_LBB3_879
objtool_LBB3_867:
        lea rax, [objtool_L_str_203]
        cmp r13, qword[rbp - 72]
        jb objtool_LBB3_879
        cmp ebx, ecx
        jne objtool_LBB3_932
objtool_LBB3_869:
        mov r12, qword[archive+8]
        test r12, r12
        je objtool_LBB3_743
        mov ecx, dword[archive+28]
        mov eax, dword[archive+36]
        mov qword[rbp - 104], rax
        lea edx, [4*rax + 8]
        lea rax, [objtool_L_str_203]
        mov dword[rbp - 96], ecx
        mov qword[rbp - 112], rdx
        cmp ecx, edx
        jb objtool_LBB3_879
        lea rax, [objtool_L_str_203]
        mov rcx, qword[rbp - 104]
        cmp dword[r12], ecx
        jne objtool_LBB3_879
        mov rax, qword[rbp - 104]
        lea ecx, [4*rax]
        mov esi, ecx
        lea rax, [objtool_L_str_203]
        mov rdx, qword[rbp - 88]
        mov qword[rbp - 160], rsi
        cmp dword[r12 + rsi + 4], edx
        jne objtool_LBB3_879
        lea rax, [objtool_L_str_203]
        cmp dword[rbp - 88], 8388608
        ja objtool_LBB3_879
        mov edx, dword[rbp - 96]
        sub edx, ecx
        add edx, -8
        shr edx, 1
        lea rax, [objtool_L_str_203]
        cmp edx, dword[rbp - 88]
        jb objtool_LBB3_879
        mov rax, qword[rbp - 104]
        lea rax, [4*rax + 4]
        xor ecx, ecx
        lea rdx, [archive+76]
objtool_LBB3_876:
        lea rsi, [rcx + 4]
        cmp rax, rsi
        je objtool_LBB3_965
        lea rdi, [rdx + 36]
        and ecx, -4
        mov r8d, dword[r12 + rcx + 4]
        mov rcx, rsi
        cmp r8d, dword[rdx]
        mov rdx, rdi
        je objtool_LBB3_876
objtool_LBB3_878:
        lea rax, [objtool_L_str_203]
objtool_LBB3_879:
        mov rcx, qword[rbp - 64]
        mov qword[source_bytes], rcx
        mov r12, qword[rbp - 208]
objtool_LBB3_880:
        mov rbx, qword[address_error]
        test rbx, rbx
        lea r15, [files]
        jne objtool_LBB3_883
        mov rbx, qword[transform_error]
        test rbx, rbx
        jne objtool_LBB3_883
        mov rbx, rax
        test rax, rax
        je objtool_LBB3_886
objtool_LBB3_883:
        cmp dword[name_conflict], 0
        lea rax, [objtool_L_str_13]
        cmovne rbx, rax
        test rbx, rbx
        mov r13, qword[rbp - 128]
        je objtool_LBB3_885
        mov rdi, r12
        call print
        lea r14, [objtool_L_str_3]
        mov rdi, r14
        call print
        mov rdi, qword[r15 + 8*r13]
        call print
        mov rdi, r14
        call print
        mov rdi, rbx
        call print
        lea rdi, [objtool_L_str_4]
        call print
        push 1
        pop rax
        mov qword[rbp - 56], rax
objtool_LBB3_885:
        inc r13
        jmp objtool_LBB3_546
objtool_LBB3_886:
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
objtool_LBB3_887:
        movsxd rax, dword[rule_count]
        cmp r15, rax
        jge objtool_LBB3_891
        cmp dword[r14 - 40], 14
        jne objtool_LBB3_890
        mov rdi, qword[r14 - 24]
        mov rsi, qword[r14 - 8]
        mov edx, dword[r14]
        call publish
        test eax, eax
        je objtool_LBB3_896
objtool_LBB3_890:
        inc r15
        add r14, 48
        jmp objtool_LBB3_887
objtool_LBB3_891:
        cmp byte[rbp - 44], 0
        lea r15, [files]
        je objtool_LBB3_893
        mov edx, dword[used]
        mov rdi, qword[rbp - 200]
        mov rsi, rbx
        call publish
        lea rbx, [objtool_L_str_199]
        test eax, eax
        je objtool_LBB3_883
objtool_LBB3_893:
        cmp byte[rbp - 240], 0
        je objtool_LBB3_895
        push 11
        pop rdi
        push 12
        pop rsi
        mov rdx, qword[rbp - 200]
        lea rcx, [rbp - 288]
        mov r8, rsi
        call object_call
        lea rbx, [objtool_L_str_200]
        test rax, rax
        jne objtool_LBB3_883
objtool_LBB3_895:
        xor ebx, ebx
        jmp objtool_LBB3_883
objtool_LBB3_896:
        lea rbx, [objtool_L_str_198]
        jmp objtool_LBB3_690
objtool_LBB3_897:
        lea rax, [objtool_L_str_219]
        jmp objtool_LBB3_879
objtool_LBB3_898:
        mov edx, ecx
        call memcpy
        mov rdi, qword[rbp - 136]
        lea rsi, [objtool_L_str_229]
        push 16
        pop rdx
        call memcpy
        mov eax, dword[archive+44]
objtool_LBB3_899:
        mov rcx, qword[rbp - 112]
        lea rdx, [rcx + 68]
        mov qword[rbp - 400], rdx
        mov eax, eax
        and dword[rbp - 164], 0
        add rax, rcx
        add rax, 68
        mov qword[rbp - 232], rax
        and dword[rbp - 212], 0
        mov rax, qword[new_symbols]
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 160]
        add rax, 60
        mov qword[rbp - 144], rax
        mov eax, dword[archive+36]
        mov qword[rbp - 120], rax
        xor eax, eax
objtool_LBB3_900:
        cmp rax, qword[rbp - 120]
        jae objtool_LBB3_929
        mov qword[rbp - 80], rax
        imul r14, rax, 36
        lea rcx, [archive]
        mov eax, dword[r14 + rcx + 84]
        mov ebx, dword[r14 + rcx + 88]
        add rax, qword[rbp - 144]
        add rbx, rax
        cmp byte[r14 + rcx + 110], 0
        je objtool_LBB3_906
        add rbx, 20
        mov dword[rsp], 1
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 164]
        lea rcx, [rbp - 212]
        mov r8, qword[rbp - 80]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB3_925
        lea rax, [archive]
        add rax, r14
        add rax, 110
        cmp byte[rax], 2
        je objtool_LBB3_905
        and dword[rsp], 0
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 164]
        lea rcx, [rbp - 212]
        mov r8, qword[rbp - 80]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB3_925
objtool_LBB3_905:
        mov rax, qword[rbp - 80]
        inc rax
        jmp objtool_LBB3_900
objtool_LBB3_906:
        lea rax, [archive]
        lea r12, [r14 + rax]
        add r12, 108
        mov r14d, dword[r12 - 12]
        mov r15d, dword[r12 - 8]
        add r14, rbx
        mov r13d, dword[r12 - 4]
        add r13, rbx
        xor ebx, ebx
objtool_LBB3_907:
        cmp ebx, r15d
        jae objtool_LBB3_905
        movzx eax, byte[r12]
        test eax, eax
        je objtool_LBB3_911
        mov edi, ebx
        imul edi, eax
        add rdi, r14
        cmp eax, 20
        jne objtool_LBB3_917
        mov ecx, dword[rdi + 12]
        push -2
        pop rdx
        jmp objtool_LBB3_918
objtool_LBB3_911:
        mov eax, ebx
        inc ebx
        imul rax, rax, 24
        cmp word[r14 + rax + 6], 0
        je objtool_LBB3_907
        movzx ecx, byte[r14 + rax + 4]
        mov edx, ecx
        and edx, 15
        cmp edx, 3
        je objtool_LBB3_907
        cmp edx, 4
        je objtool_LBB3_907
        shr ecx, 4
        cmp ecx, 10
        ja objtool_LBB3_907
        mov edx, 1030
        bt edx, ecx
        jae objtool_LBB3_907
        add rax, r14
        mov eax, dword[rax]
        add rax, r13
        jmp objtool_LBB3_923
objtool_LBB3_917:
        movzx ecx, word[rdi + 12]
        mov edx, 65534
objtool_LBB3_918:
        movzx esi, byte[rax + rdi - 1]
        add ebx, esi
        inc ebx
        add eax, -2
        cmp byte[rdi + rax], 2
        jne objtool_LBB3_907
        cmp ecx, edx
        je objtool_LBB3_907
        test ecx, ecx
        jne objtool_LBB3_922
        cmp dword[rdi + 8], 0
        je objtool_LBB3_907
objtool_LBB3_922:
        mov edx, dword[r13]
        mov rsi, r13
        lea rcx, [rbp - 364]
        call coff_symbol
        test rax, rax
        je objtool_LBB3_925
objtool_LBB3_923:
        cmp byte[rax], 0
        je objtool_LBB3_907
        and dword[rsp], 0
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 164]
        lea rcx, [rbp - 212]
        mov r8, qword[rbp - 80]
        mov r9, rax
        call ar_export
        test eax, eax
        jne objtool_LBB3_907
objtool_LBB3_925:
        lea rax, [objtool_L_str_209]
        jmp objtool_LBB3_879
objtool_LBB3_926:
        lea rax, [objtool_L_str_227]
        jmp objtool_LBB3_879
objtool_LBB3_927:
        lea rax, [objtool_L_str_222]
        jmp objtool_LBB3_879
objtool_LBB3_928:
        lea rax, [objtool_L_str_217]
        jmp objtool_LBB3_879
objtool_LBB3_929:
        cmp qword[rbp - 96], 0
        je objtool_LBB3_937
        mov rax, qword[rbp - 96]
        lea ecx, [rax + rax]
        mov eax, dword[rbp - 164]
        lea r14d, [rax + 1]
        jmp objtool_LBB3_938
objtool_LBB3_931:
        lea rax, [objtool_L_str_221]
        jmp objtool_LBB3_879
objtool_LBB3_932:
        inc ebx
        lea rax, [objtool_L_str_203]
        cmp ebx, ecx
        jne objtool_LBB3_879
        mov rax, qword[rbp - 80]
        cmp byte[rax + r14], 0
        lea rax, [objtool_L_str_203]
        jne objtool_LBB3_879
        jmp objtool_LBB3_869
objtool_LBB3_934:
        lea rax, [objtool_L_str_223]
        jmp objtool_LBB3_879
objtool_LBB3_935:
        lea rax, [objtool_L_str_224]
        jmp objtool_LBB3_879
objtool_LBB3_936:
        lea rax, [objtool_L_str_225]
        jmp objtool_LBB3_879
objtool_LBB3_937:
        mov eax, dword[rbp - 164]
        lea ecx, [rax + 1]
        mov rdx, qword[rbp - 192]
        mov r14d, edx
objtool_LBB3_938:
        imul r14d, ecx
        mov ecx, dword[archive+44]
        mov edi, dword[rbp - 212]
        mov qword[rbp - 384], rcx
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
        mov qword[rbp - 392], rsi
        add edx, esi
        mov r8d, edx
        and r8d, 1
        add r8d, edx
        lea ecx, [rax + rax]
        mov qword[rbp - 376], rcx
        mov rsi, qword[rbp - 120]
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
        mov dword[rbp - 80], edi
        sub ecx, edi
        jb objtool_LBB3_925
        cmp ecx, dword[rbp - 104]
        jb objtool_LBB3_925
        test rsi, rsi
        mov rdi, qword[rbp - 136]
        cmovne rsi, rdi
        mov eax, eax
        mov qword[rbp - 176], rax
        cmp qword[rbp - 96], 0
        cmovne rsi, rdi
        call ar_header
        cmp dword[archive+52], 0
        je objtool_LBB3_942
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 176]
        mov rdx, qword[rbp - 64]
        call ar_sort
objtool_LBB3_942:
        mov eax, r14d
        mov qword[rbp - 152], rax
        cmp qword[rbp - 96], 0
        je objtool_LBB3_944
        mov edx, dword[archive+64]
        mov r14, qword[rbp - 96]
        lea esi, [r14 + r14]
        mov rax, qword[rbp - 176]
        mov ecx, eax
        mov qword[rbp - 224], rsi
        imul ecx, esi
        mov r15, qword[rbp - 232]
        mov rdi, r15
        mov esi, r14d
        call ar_store
        mov rax, qword[rbp - 152]
        lea rdi, [r15 + rax]
        sub rdi, r14
        mov edx, dword[archive+64]
        mov esi, r14d
        mov rcx, qword[rbp - 248]
        call ar_store
        mov qword[rbp - 184], r14
        jmp objtool_LBB3_947
objtool_LBB3_944:
        cmp dword[rbp - 192], 8
        jne objtool_LBB3_946
        mov rdi, qword[rbp - 136]
        lea rsi, [objtool_L_str_210]
        push 7
        pop rdx
        call memcpy
objtool_LBB3_946:
        xor eax, eax
        mov qword[rbp - 224], rax
        mov rdi, qword[rbp - 232]
        mov rsi, qword[rbp - 192]
        xor edx, edx
        mov rcx, qword[rbp - 176]
        call ar_store
        xor eax, eax
        mov qword[rbp - 184], rax
objtool_LBB3_947:
        mov rax, qword[rbp - 248]
        add eax, ebx
        add eax, 8
        mov dword[rbp - 260], eax
        mov rcx, qword[rbp - 232]
        mov rax, qword[rbp - 184]
        add rax, rcx
        mov qword[rbp - 256], rax
        mov rax, qword[rbp - 192]
        add rax, rcx
        mov qword[rbp - 408], rax
        add qword[rbp - 152], rcx
        xor eax, eax
        mov qword[rbp - 120], rax
        mov eax, dword[archive+64]
        mov dword[rbp - 232], eax
        mov dword[rbp - 136], 0
        xor ebx, ebx
        xor eax, eax
        mov qword[rbp - 144], rax
objtool_LBB3_948:
        cmp qword[rbp - 176], rbx
        je objtool_LBB3_953
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 8*rbx + 4]
        imul rax, rax, 36
        lea rcx, [archive]
        mov r15d, dword[rax + rcx + 84]
        add r15d, dword[rbp - 80]
        cmp qword[rbp - 96], 0
        je objtool_LBB3_951
        mov r13d, dword[rbp - 120]
        add r13, qword[rbp - 256]
        mov rdi, r13
        mov r12, qword[rbp - 96]
        mov esi, r12d
        mov r14d, dword[rbp - 232]
        mov edx, r14d
        mov rcx, qword[rbp - 144]
        call ar_store
        add r13, qword[rbp - 184]
        mov rdi, r13
        mov esi, r12d
        mov edx, r14d
        jmp objtool_LBB3_952
objtool_LBB3_951:
        mov edi, dword[rbp - 136]
        add rdi, qword[rbp - 408]
        mov rsi, qword[rbp - 192]
        xor edx, edx
objtool_LBB3_952:
        mov ecx, r15d
        call ar_store
        mov rax, qword[rbp - 88]
        mov r15d, dword[rax + 8*rbx]
        add r15, qword[rbp - 64]
        mov rdi, r15
        call length
        mov r13d, eax
        lea edx, [r13 + 1]
        mov r14, qword[rbp - 144]
        mov edi, r14d
        add rdi, qword[rbp - 152]
        mov rsi, r15
        call memcpy
        add r14d, r13d
        inc r14d
        mov qword[rbp - 144], r14
        inc rbx
        mov eax, dword[rbp - 136]
        add eax, dword[rbp - 192]
        mov dword[rbp - 136], eax
        mov rax, qword[rbp - 120]
        add eax, dword[rbp - 224]
        mov qword[rbp - 120], rax
        jmp objtool_LBB3_948
objtool_LBB3_953:
        mov rax, qword[rbp - 152]
        add rax, qword[rbp - 248]
        mov qword[rbp - 152], rax
        mov rcx, qword[rbp - 392]
        add ecx, dword[rbp - 384]
        sub ecx, dword[archive+44]
        xor eax, eax
objtool_LBB3_954:
        cmp rcx, rax
        je objtool_LBB3_956
        mov rdx, qword[rbp - 152]
        mov byte[rdx + rax], 0
        inc rax
        jmp objtool_LBB3_954
objtool_LBB3_956:
        cmp qword[archive+8], 0
        je objtool_LBB3_963
        mov ebx, dword[rbp - 264]
        mov r14, qword[rbp - 400]
        lea rdi, [r14 + rbx]
        lea rsi, [rbp - 352]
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
objtool_LBB3_958:
        cmp rdi, rcx
        jae objtool_LBB3_960
        mov r8d, edx
        and r8d, -4
        mov r9d, dword[rsi]
        add r9d, dword[rbp - 80]
        mov dword[rax + r8 + 4], r9d
        inc rdi
        add rsi, 36
        add rdx, 4
        jmp objtool_LBB3_958
objtool_LBB3_960:
        shl ecx, 2
        mov r12, qword[rbp - 176]
        mov dword[rax + rcx + 4], r12d
        mov ecx, dword[archive+36]
        lea r15d, [4*rcx + 8]
        add r15, rax
        mov rdi, qword[rbp - 88]
        mov esi, r12d
        mov rdx, qword[rbp - 64]
        call ar_sort
        mov ebx, dword[rbp - 376]
        mov qword[rbp - 96], r15
        add rbx, r15
        add r12, r12
        xor r13d, r13d
objtool_LBB3_961:
        cmp r12, r13
        je objtool_LBB3_963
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
        jmp objtool_LBB3_961
objtool_LBB3_963:
        mov ecx, 67108864
        sub ecx, dword[rbp - 80]
        lea rax, [objtool_L_str_209]
        cmp ecx, dword[rbp - 104]
        mov rsi, qword[rbp - 160]
        jb objtool_LBB3_879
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
        jmp objtool_LBB3_879
objtool_LBB3_965:
        mov rax, qword[new_symbols]
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 88]
        lea r14d, [4*rax + 4]
        mov r13, qword[archive]
        lea rax, [r13 + 4]
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 72]
        lea rbx, [4*rax]
        xor r15d, r15d
objtool_LBB3_966:
        cmp rbx, r15
        je objtool_LBB3_968
        mov rax, qword[rbp - 120]
        lea rdi, [rax + r15]
        call ar_word
        mov rcx, qword[rbp - 80]
        mov dword[rcx + 2*r15], r14d
        mov dword[rcx + 2*r15 + 4], eax
        mov edi, r14d
        add rdi, r13
        call length
        add r14d, eax
        inc r14d
        add r15, 4
        jmp objtool_LBB3_966
objtool_LBB3_968:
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
        add rax, r12
        add rax, 8
        mov qword[rbp - 160], rax
        xor eax, eax
        mov qword[rbp - 88], rax
objtool_LBB3_969:
        mov r15d, dword[rbp - 112]
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 72], rax
        je objtool_LBB3_976
        mov rax, qword[rbp - 160]
        mov rcx, qword[rbp - 88]
        movzx r14d, word[rax + 2*rcx]
        mov rax, qword[rbp - 80]
        mov ebx, dword[rax + 8*rcx]
        add rbx, qword[rbp - 120]
        mov rdi, rbx
        call length
        test r14d, r14d
        je objtool_LBB3_878
        cmp dword[rbp - 104], r14d
        jb objtool_LBB3_878
        mov r13d, eax
        dec r14d
        imul rax, r14, 36
        lea rcx, [archive]
        mov eax, dword[rax + rcx + 76]
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 88]
        cmp eax, dword[rcx + 8*rdx + 4]
        jne objtool_LBB3_878
        inc r13d
        mov eax, dword[rbp - 96]
        sub eax, dword[rbp - 112]
        cmp r13d, eax
        ja objtool_LBB3_878
        add r15, r12
        mov rdi, rbx
        mov rsi, r15
        call same
        test eax, eax
        je objtool_LBB3_878
        add dword[rbp - 112], r13d
        inc qword[rbp - 88]
        jmp objtool_LBB3_969
objtool_LBB3_976:
        mov eax, dword[rbp - 112]
        cmp dword[rbp - 96], eax
        je objtool_LBB3_743
        mov ecx, dword[rbp - 112]
        inc ecx
        lea rax, [objtool_L_str_203]
        cmp ecx, dword[rbp - 96]
        jne objtool_LBB3_879
        xor ecx, ecx
        cmp byte[r12 + r15], 0
        sete cl
        jmp objtool_LBB3_742
objtool_LBB3_979:
        mov r14d, dword[rbp - 128]
        test r14d, r14d
        lea rax, [objtool_L_str_9]
        lea rdi, [objtool_L_str_8]
        cmove rdi, rax
        call print
        test r14d, r14d
        je objtool_LBB3_981
        lea rdi, [objtool_L_str_10]
        call print
objtool_LBB3_981:
        lea rdi, [objtool_L_str_11]
        call print
        test r15d, r15d
        setne al
        and al, bl
        movzx ebx, al
        jmp objtool_LBB3_531
objtool_LBB3_982:
        mov rbx, qword[rbp - 56]
        test ebx, ebx
        jne objtool_LBB3_531
        test byte[quiet_address], 1
        jne objtool_LBB3_531
        lea r15, [addresses]
        mov eax, dword[address_count]
        lea rbx, [objtool_L_str_14]
        lea r14, [objtool_L_str_4]
        xor r12d, r12d
objtool_LBB3_985:
        movsxd rcx, eax
        cmp r12, rcx
        jge objtool_LBB3_536
        cmp byte[r15 + 18], 0
        jne objtool_LBB3_988
        mov rdi, rbx
        call print
        mov rdi, qword[r15]
        call print
        mov rdi, r14
        call print
        mov eax, dword[address_count]
objtool_LBB3_988:
        inc r12
        add r15, 24
        jmp objtool_LBB3_985
objtool_LBB3_989:
        lea rdi, [objtool_L_str_12]
        jmp objtool_LBB3_530
objtool_LBB3_990:
        cmp r14d, 1
        je objtool_LBB3_997
        test byte[padding], 1
        je objtool_LBB3_997
        cmp r14d, 3
        je objtool_LBB3_1012
        cmp r12d, 1
        jne objtool_LBB3_1012
        test byte[editing], 1
        jne objtool_LBB3_1012
        cmp dword[dwo], 0
        jne objtool_LBB3_1012
        test byte[debug_only], 1
        jne objtool_LBB3_1012
objtool_LBB3_997:
        mov eax, dword[stride]
        test eax, eax
        mov ecx, dword[rbp - 208]
        jne objtool_LBB3_1008
        test ecx, ecx
        jne objtool_LBB3_1008
        cmp dword[rbp - 200], 0
        jne objtool_LBB3_1008
objtool_LBB3_1000:
        mov eax, dword[file_count]
        test eax, eax
        je objtool_LBB3_514
        cmp eax, 2
        jl objtool_LBB3_1004
        cmp dword[rbp - 128], 0
        je objtool_LBB3_1004
        xor ecx, ecx
        cmp qword[output_path], 0
        jne objtool_LBB3_515
objtool_LBB3_1004:
        cmp dword[rbp - 128], 0
        je objtool_LBB3_1021
        mov eax, dword[rule_count]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        imul rdx, rax, 48
        push 1
        pop rsi
        xor eax, eax
        lea rdi, [rules]
objtool_LBB3_1006:
        cmp rdx, rcx
        je objtool_LBB3_1013
        cmp dword[rcx + rdi], 4
        cmove eax, esi
        add rcx, 48
        jmp objtool_LBB3_1006
objtool_LBB3_1008:
        test ecx, ecx
        je objtool_LBB3_1011
        sub eax, dword[lane]
        jbe objtool_LBB3_1011
        cmp dword[lane_width], eax
        jbe objtool_LBB3_1000
objtool_LBB3_1011:
        lea rax, [objtool_L_str_142]
        jmp objtool_LBB3_513
objtool_LBB3_1012:
        lea rax, [objtool_L_str_141]
        jmp objtool_LBB3_513
objtool_LBB3_1013:
        cmp dword[dwo], 0
        jne objtool_LBB3_1024
        test byte[debug_only], 1
        jne objtool_LBB3_1024
        test byte[debug], 1
        jne objtool_LBB3_1024
        test byte[unused], 1
        jne objtool_LBB3_1024
        test byte[locals], 1
        jne objtool_LBB3_1024
        test byte[temporary], 1
        jne objtool_LBB3_1024
        test eax, eax
        jne objtool_LBB3_1024
        mov byte[all], 1
        jmp objtool_LBB3_1024
objtool_LBB3_1021:
        cmp eax, 2
        jne objtool_LBB3_1023
        mov dword[file_count], 1
        mov rax, qword[files+8]
        mov qword[output_path], rax
        jmp objtool_LBB3_1024
objtool_LBB3_1023:
        xor ecx, ecx
        cmp eax, 2
        jg objtool_LBB3_515
objtool_LBB3_1024:
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov cl, 1
        cmp byte[all], 0
        jne objtool_LBB3_1026
        test byte[unused], 1
        je objtool_LBB3_1027
objtool_LBB3_1026:
        mov byte[debug], 1
objtool_LBB3_1027:
        mov bl, 1
        jmp objtool_LBB3_516
objtool_LBB3_1028:
        xor ecx, ecx
        jmp objtool_LBB3_1029
objtool_LBB3_1030:
        lea rax, [objtool_L_str_117]
        jmp objtool_LBB3_513
objtool_LBB3_1031:
        lea rax, [objtool_L_str_118]
        jmp objtool_LBB3_513
objtool_LBB3_1032:
        lea rax, [objtool_L_str_172]
        jmp objtool_LBB3_513
objtool_LBB3_1033:
        xor ecx, ecx
        cmp qword[option_error], 0
        jne objtool_LBB3_515
        lea rax, [objtool_L_str_128]
        jmp objtool_LBB3_513
objtool_LBB3_1035:
        lea rax, [objtool_L_str_169]
        jmp objtool_LBB3_513
objtool_LBB3_1036:
        cmp dword[rbp - 56], 263
        lea rax, [objtool_L_str_127]
        lea rcx, [objtool_L_str_126]
        cmovne rcx, rax
        mov qword[rbp - 240], rcx
objtool_LBB3_1037:
        mov rax, qword[rbp - 240]
        jmp objtool_LBB3_513
objtool_LBB3_1038:
        cmp dword[rbp - 56], 6
        lea rax, [objtool_L_str_161]
        lea rcx, [objtool_L_str_162]
        cmove rcx, rax
        mov qword[option_error], rcx
        jmp objtool_LBB3_514
objtool_LBB3_1039:
        lea rax, [objtool_L_str_124]
        jmp objtool_LBB3_513
objtool_LBB3_1040:
        lea rax, [objtool_L_str_160]
        jmp objtool_LBB3_513
objtool_LBB3_1041:
        lea rax, [objtool_L_str_122]
        jmp objtool_LBB3_513
objtool_LBB3_1042:
        xor ecx, ecx
        cmp qword[option_error], 0
        jne objtool_LBB3_515
        lea rax, [objtool_L_str_123]
        jmp objtool_LBB3_513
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
        lea rsi, [objtool_L_str_143]
        call same
        test eax, eax
        je objtool_LBB14_3
        push 1
        jmp objtool_LBB14_2
objtool_LBB14_3:
        lea rsi, [objtool_L_str_144]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB14_5
        push 4
        jmp objtool_LBB14_2
objtool_LBB14_5:
        lea rsi, [objtool_L_str_145]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB14_7
        push 5
        jmp objtool_LBB14_2
objtool_LBB14_7:
        lea rsi, [objtool_L_str_146]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB14_9
        push 2
objtool_LBB14_2:
        pop r14
objtool_LBB14_12:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB14_9:
        lea rsi, [objtool_L_str_147]
        mov rdi, rbx
        call same
        push 3
        pop r14
        test eax, eax
        jne objtool_LBB14_12
        lea rsi, [objtool_L_str_148]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB14_12
        lea rsi, [objtool_L_str_149]
        mov rdi, rbx
        call same
        xor r14d, r14d
        cmp eax, 1
        sbb r14d, r14d
        or r14d, 6
        jmp objtool_LBB14_12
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
        lea rax, [objtool_L_str_180]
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
        lea rsi, [objtool_L_str_181]
        call same
        test eax, eax
        je objtool_LBB18_37
        or r12d, 2
        jmp objtool_LBB18_33
objtool_LBB18_37:
        mov rdi, r13
        lea rsi, [objtool_L_str_182]
        call same
        test eax, eax
        je objtool_LBB18_39
        push 1
        pop rax
        mov dword[rbp - 56], eax
        jmp objtool_LBB18_33
objtool_LBB18_39:
        mov rdi, r13
        lea rsi, [objtool_L_str_183]
        call same
        test eax, eax
        je objtool_LBB18_41
        or r12d, 4
        or dword[rbp - 44], 536870944
        jmp objtool_LBB18_33
objtool_LBB18_41:
        mov rdi, r13
        lea rsi, [objtool_L_str_184]
        call same
        test eax, eax
        je objtool_LBB18_43
        or r12d, 1
        or dword[rbp - 44], 64
        jmp objtool_LBB18_33
objtool_LBB18_43:
        mov rdi, r13
        lea rsi, [objtool_L_str_185]
        call same
        test eax, eax
        je objtool_LBB18_45
        and dword[rbp - 44], 2147483647
        jmp objtool_LBB18_33
objtool_LBB18_45:
        mov rdi, r13
        lea rsi, [objtool_L_str_186]
        call same
        test eax, eax
        je objtool_LBB18_47
        or dword[rbp - 44], 33554496
        jmp objtool_LBB18_33
objtool_LBB18_47:
        mov rdi, r13
        lea rsi, [objtool_L_str_187]
        call same
        test eax, eax
        je objtool_LBB18_49
        or dword[rbp - 44], 268435456
        jmp objtool_LBB18_33
objtool_LBB18_49:
        mov rdi, r13
        lea rsi, [objtool_L_str_188]
        call same
        test eax, eax
        je objtool_LBB18_51
        or dword[rbp - 44], 2048
        jmp objtool_LBB18_33
objtool_LBB18_51:
        mov rdi, r13
        lea rsi, [objtool_L_str_189]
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
        lea rcx, [objtool_L_str_169]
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
        lea rax, [objtool_L_str_170]
        jmp objtool_LBB21_12
objtool_LBB21_11:
        lea rax, [objtool_L_str_171]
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
        xor eax, eax
        cmp ecx, 3
        setne al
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
        sub rsp, 520
        mov qword[rbp - 48], rdi
        mov ecx, dword[rule_count]
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        imul rcx, rcx, 48
        lea rdx, [rules]
objtool_LBB26_1:
        cmp rcx, rax
        je objtool_LBB26_3
        and word[rax + rdx + 44], 0
        add rax, 48
        jmp objtool_LBB26_1
objtool_LBB26_3:
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        je objtool_LBB26_7
        lea rax, [objtool_L_str_230]
        mov qword[rbp - 80], rax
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
        mov qword[rbp - 80], rax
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
        lea rax, [objtool_L_str_231]
objtool_LBB26_12:
        mov qword[rbp - 80], rax
objtool_LBB26_13:
        mov rax, qword[rbp - 80]
        add rsp, 520
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB26_14:
        mov r13d, dword[input_size]
        cmp r13, 4
        jae objtool_LBB26_108
        xor eax, eax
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
        mov dword[rbp - 96], edx
        mov al, byte[section_adjust+8]
        mov byte[rbp - 232], al
        push 5
        pop r15
        xor edx, edx
        xor eax, eax
        mov qword[rbp - 192], rax
        xor eax, eax
        mov qword[rbp - 208], rax
        xor eax, eax
        mov qword[rbp - 224], rax
        mov qword[rbp - 168], rcx
        mov qword[rbp - 64], rbx
        mov dword[rbp - 120], edi
        mov qword[rbp - 248], r8
        mov dword[rbp - 128], r9d
objtool_LBB26_19:
        cmp edx, 2
        je objtool_LBB26_13
        mov dword[rbp - 136], edx
        xor eax, eax
        mov ecx, dword[input_size]
        mov dword[rbp - 72], ecx
        mov dword[rbp - 240], 0
        xor r11d, r11d
        mov dword[rbp - 160], 0
        mov dword[rbp - 144], 0
        mov dword[rbp - 112], 0
        xor ecx, ecx
        mov qword[rbp - 184], rcx
        xor ecx, ecx
        mov qword[rbp - 200], rcx
        xor ecx, ecx
        mov qword[rbp - 176], rcx
objtool_LBB26_21:
        cmp r11d, dword[rbp - 72]
        jae objtool_LBB26_96
        mov ecx, r11d
        mov rdx, qword[source_bytes]
        mov r11d, r11d
        mov qword[rbp - 88], rdx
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
        cmp r11d, dword[rbp - 72]
        jae objtool_LBB26_11
        mov rax, qword[rbp - 88]
        movzx eax, byte[rax + r11]
        add eax, -48
        cmp eax, 9
        ja objtool_LBB26_11
        cmp eax, 4
        je objtool_LBB26_11
        mov qword[rbp - 104], rax
        add ecx, 2
        push 1
        pop rdi
        mov r11d, ecx
        jmp objtool_LBB26_32
objtool_LBB26_31:
        mov edi, r15d
        xor eax, eax
        mov qword[rbp - 104], rax
objtool_LBB26_32:
        xor r12d, r12d
objtool_LBB26_33:
        mov edx, edi
        mov eax, r11d
        cmp r12, rdx
        jae objtool_LBB26_38
        lea r13d, [r11 + 2]
        cmp r13d, dword[rbp - 72]
        ja objtool_LBB26_11
        inc r11d
        mov r15, qword[rbp - 88]
        mov dword[rbp - 56], edi
        movzx edi, byte[r15 + rax]
        mov rbx, r11
        mov qword[rbp - 48], r10
        call ihex_digit
        mov r14d, eax
        movzx edi, byte[r15 + rbx]
        call ihex_digit
        mov edi, dword[rbp - 56]
        mov r10, qword[rbp - 48]
        test r14d, r14d
        js objtool_LBB26_11
        test eax, eax
        js objtool_LBB26_11
        shl r14d, 4
        or eax, r14d
        mov byte[rbp + r12 - 560], al
        test r12, r12
        movzx ecx, byte[rbp - 560]
        mov edx, ecx
        mov esi, 0
        cmovne edx, esi
        add edi, edx
        movzx eax, al
        add r10d, eax
        inc r12
        mov r11d, r13d
        jmp objtool_LBB26_33
objtool_LBB26_38:
        movzx edx, r10b
        cmp edx, dword[rbp - 96]
        jne objtool_LBB26_11
        cmp r11d, dword[rbp - 72]
        jae objtool_LBB26_42
        mov rdx, qword[rbp - 88]
        movzx eax, byte[rdx + rax]
        cmp eax, 13
        je objtool_LBB26_42
        cmp eax, 10
        jne objtool_LBB26_11
objtool_LBB26_42:
        movzx r12d, cl
        cmp dword[rbp - 120], 5
        jne objtool_LBB26_47
        mov rdx, qword[rbp - 104]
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
        cmp ecx, r12d
        jae objtool_LBB26_11
        mov esi, ecx
        xor eax, eax
        xor r14d, r14d
objtool_LBB26_45:
        cmp rsi, rax
        je objtool_LBB26_52
        shl r14, 8
        movzx edx, byte[rbp + rax - 559]
        or r14, rdx
        inc rax
        jmp objtool_LBB26_45
objtool_LBB26_47:
        movzx eax, word[rbp - 559]
        rol ax, 8
        movzx edx, ax
        mov al, byte[rbp - 557]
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
        mov rdx, qword[rbp - 104]
        test edx, edx
        je objtool_LBB26_59
        mov eax, ecx
        not eax
        add r12d, eax
        lea eax, [rdx - 5]
        cmp eax, 1
        ja objtool_LBB26_66
        test r12d, r12d
        jne objtool_LBB26_11
        cmp dword[rbp - 112], 0
        jne objtool_LBB26_11
        xor eax, eax
        mov ecx, dword[rbp - 144]
        push 1
        pop rdx
        mov dword[rbp - 112], edx
        cmp r14, rcx
        je objtool_LBB26_95
        jmp objtool_LBB26_11
objtool_LBB26_57:
        lea eax, [rdx + r12]
        cmp eax, 65536
        ja objtool_LBB26_11
        mov rax, qword[rbp - 200]
        mov rcx, qword[rbp - 176]
        add rax, rcx
        mov r14d, edx
        add r14, rax
        lea rax, [r12 + r14]
        lea rsi, [rbp - 556]
        mov rcx, 4294967296
        cmp rax, rcx
        jbe objtool_LBB26_75
        jmp objtool_LBB26_11
objtool_LBB26_59:
        cmp dword[rbp - 160], 0
        jne objtool_LBB26_11
        cmp dword[rbp - 144], 0
        jne objtool_LBB26_11
        cmp dword[rbp - 112], 0
        jne objtool_LBB26_11
        xor eax, eax
        push 1
        pop rcx
        mov dword[rbp - 160], ecx
        mov dword[rbp - 144], 0
        mov dword[rbp - 112], 0
        test r14, r14
        je objtool_LBB26_95
        jmp objtool_LBB26_11
objtool_LBB26_63:
        lea edx, [rax - 2]
        test dl, -3
        jne objtool_LBB26_68
        cmp cl, 2
        jne objtool_LBB26_68
        movzx ecx, word[rbp - 556]
        rol cx, 8
        movzx ecx, cx
        mov edx, ecx
        shl edx, 4
        shl ecx, 16
        cmp al, 2
        mov rax, qword[rbp - 200]
        cmovne rax, rcx
        mov qword[rbp - 200], rax
        mov rax, qword[rbp - 176]
        cmove rax, rdx
        mov qword[rbp - 176], rax
        jmp objtool_LBB26_94
objtool_LBB26_66:
        cmp edx, 7
        jb objtool_LBB26_72
        push 1
        pop rax
        mov qword[rbp - 184], r14
        test r12d, r12d
        je objtool_LBB26_95
        jmp objtool_LBB26_11
objtool_LBB26_68:
        lea edx, [rax - 3]
        test dl, -3
        jne objtool_LBB26_11
        cmp cl, 4
        jne objtool_LBB26_11
        cmp dword[rbp - 240], 0
        jne objtool_LBB26_11
        movzx ecx, word[rbp - 556]
        rol cx, 8
        cmp al, 3
        movzx eax, cx
        push 4
        pop rcx
        push 16
        pop rdx
        cmovne ecx, edx
        shl rax, cl
        movzx ecx, word[rbp - 554]
        rol cx, 8
        movzx ecx, cx
        add rcx, rax
        mov qword[rbp - 184], rcx
        xor eax, eax
        push 1
        pop rcx
        mov dword[rbp - 240], ecx
        jmp objtool_LBB26_95
objtool_LBB26_72:
        cmp dword[rbp - 112], 0
        jne objtool_LBB26_11
        mov eax, r12d
        add rax, r14
        shl ecx, 3
        push 1
        pop rdx
        shl rdx, cl
        cmp rax, rdx
        ja objtool_LBB26_11
        lea rax, [rbp - 559]
        add rsi, rax
        inc dword[rbp - 144]
        mov dword[rbp - 112], 0
objtool_LBB26_75:
        test r12d, r12d
        je objtool_LBB26_11
        mov rax, qword[section_adjust]
        cmp byte[rbp - 232], 45
        jne objtool_LBB26_78
        sub r14, rax
        jae objtool_LBB26_79
        jmp objtool_LBB26_11
objtool_LBB26_78:
        add r14, rax
        jb objtool_LBB26_11
objtool_LBB26_79:
        mov edx, r12d
        mov rax, 4294967296
        sub rax, rdx
        cmp r14, rax
        ja objtool_LBB26_11
        cmp dword[hex_output], 0
        mov r15, r11
        je objtool_LBB26_85
        mov rax, qword[rbp - 192]
        lea ebx, [r12 + rax]
        mov eax, dword[rbp - 72]
        shr eax, 1
        cmp ebx, eax
        ja objtool_LBB26_11
        mov r13d, dword[rbp - 192]
        add r13, qword[rbp - 248]
        mov rdi, r13
        call memcpy
        mov r11, r15
        mov eax, dword[input_size]
        mov dword[rbp - 72], eax
        cmp dword[rbp - 208], 0
        je objtool_LBB26_91
        mov rdi, qword[rbp - 208]
        lea eax, [rdi - 1]
        shl rax, 4
        mov rsi, qword[rbp - 64]
        mov edx, dword[rsi + rax]
        mov ecx, dword[rsi + rax + 4]
        add rdx, rcx
        cmp rdx, r14
        jne objtool_LBB26_90
        add rax, rsi
        add rax, 4
        add ecx, r12d
        mov dword[rax], ecx
        jmp objtool_LBB26_92
objtool_LBB26_85:
        cmp dword[rbp - 136], 0
        je objtool_LBB26_93
        sub r14d, dword[rbp - 168]
        mov rax, qword[result_bytes]
        xor edi, edi
objtool_LBB26_87:
        cmp rdx, rdi
        je objtool_LBB26_94
        lea r8, [r14 + rdi]
        mov ecx, r8d
        and cl, 7
        push 1
        pop r9
        shl r9d, cl
        mov ecx, r8d
        shr ecx, 3
        mov r10, qword[rbp - 64]
        movzx r10d, byte[r10 + rcx]
        mov r11d, r8d
        and r11d, 7
        bt r10d, r11d
        jb objtool_LBB26_11
        mov r11, r15
        or r9b, r10b
        mov r10, qword[rbp - 64]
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
        mov rcx, qword[rbp - 208]
        mov eax, ecx
        inc ecx
        mov qword[rbp - 208], rcx
        shl rax, 4
        mov rcx, qword[rbp - 64]
        mov dword[rcx + rax], r14d
        mov dword[rcx + rax + 4], r12d
        mov qword[rcx + rax + 8], r13
objtool_LBB26_92:
        xor eax, eax
        mov ecx, ebx
        mov qword[rbp - 192], rcx
        jmp objtool_LBB26_95
objtool_LBB26_93:
        mov rax, qword[rbp - 168]
        cmp rax, r14
        cmovae rax, r14
        mov qword[rbp - 168], rax
        add rdx, r14
        mov rax, qword[rbp - 224]
        cmp rax, rdx
        cmovbe rax, rdx
        mov qword[rbp - 224], rax
objtool_LBB26_94:
        xor eax, eax
objtool_LBB26_95:
        mov rbx, qword[rbp - 64]
        mov edi, dword[rbp - 120]
        mov r9d, dword[rbp - 128]
        push 5
        pop r15
        jmp objtool_LBB26_21
objtool_LBB26_96:
        test eax, eax
        je objtool_LBB26_11
        cmp dword[hex_output], 0
        jne objtool_LBB26_177
        mov edx, dword[rbp - 136]
        test edx, edx
        je objtool_LBB26_100
objtool_LBB26_99:
        inc edx
        jmp objtool_LBB26_19
objtool_LBB26_100:
        mov rdx, qword[rbp - 224]
        test rdx, rdx
        mov rax, qword[rbp - 168]
        cmove rax, rdx
        mov qword[rbp - 168], rax
        mov rax, qword[pad_to]
        cmp rax, rdx
        cmova rdx, rax
        mov rax, 4294967296
        mov rcx, rdx
        mov qword[rbp - 224], rdx
        cmp rdx, rax
        ja objtool_LBB26_11
        mov rax, qword[rbp - 224]
        sub rax, qword[rbp - 168]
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
        mov edx, dword[rbp - 136]
objtool_LBB26_106:
        cmp rax, rcx
        je objtool_LBB26_99
        mov byte[rbx + rcx], 0
        inc rcx
        jmp objtool_LBB26_106
objtool_LBB26_108:
        mov rax, qword[source_bytes]
        cmp dword[rax], 1179403647
        sete al
objtool_LBB26_109:
        mov ecx, dword[input_format]
        mov r15, 8589934592
        mov r14, 12884901888
        push -1
        pop rbx
        cmp ecx, 2
        je objtool_LBB26_122
        cmp ecx, 1
        jne objtool_LBB26_121
        xor eax, eax
        lea rcx, [hdr]
objtool_LBB26_112:
        cmp rax, 64
        je objtool_LBB26_114
        mov byte[rax + rcx], 0
        inc rax
        jmp objtool_LBB26_112
objtool_LBB26_114:
        lea rdi, [hdr]
        lea rsi, [objtool_L_str_253]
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
        je objtool_LBB26_155
        mov qword[rbp - 88], rbx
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
        mov qword[rbp - 72], rdx
        mov qword[rax + 96], rdx
        and qword[rax + 104], 0
        push 1
        pop rcx
        mov qword[rax + 112], rcx
        and qword[rax + 120], 0
        mov qword[rax + 128], r15
        movups dqword[rax + 136], xmm0
        and qword[rax + 152], 0
        mov qword[rax + 160], 96
        mov rdx, 4294967299
        mov qword[rax + 168], rdx
        mov qword[rax + 176], 8
        mov qword[rax + 184], 24
        mov qword[rax + 256], r14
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
        lea rcx, [objtool_L_str_254]
        mov qword[rax + 8], rcx
        lea rcx, [objtool_L_str_255]
        mov qword[rax + 16], rcx
        lea rcx, [objtool_L_str_256]
        mov qword[rax + 24], rcx
        lea rcx, [objtool_L_str_257]
        mov qword[rax + 32], rcx
        mov rax, qword[source_bytes]
        mov rcx, qword[payload]
        mov qword[rcx + 8], rax
        lea rax, [resource_sym]
        mov qword[rcx + 16], rax
        lea rax, [objtool_L_str_258]
        mov qword[resource_name], rax
        xor r12d, r12d
        push 95
        pop r13
objtool_LBB26_116:
        cmp r12, 3
        je objtool_LBB26_348
        imul rbx, r12, 4120
        lea r14, [resource_keys]
        lea rdi, [r14 + rbx]
        mov qword[rbp - 56], rdi
        lea rsi, [objtool_L_str_259]
        push 8
        pop rdx
        call memcpy
        add r14, rbx
        add r14, 8
        mov rax, qword[rbp - 48]
objtool_LBB26_118:
        mov cl, byte[rax]
        test cl, cl
        je objtool_LBB26_120
        lea edx, [rcx - 48]
        movzx esi, cl
        and cl, -33
        add cl, -65
        cmp cl, 26
        mov ecx, r13d
        cmovb ecx, esi
        cmp dl, 10
        cmovb ecx, esi
        mov byte[r14], cl
        inc r14
        inc rax
        jmp objtool_LBB26_118
objtool_LBB26_120:
        cmp r12, 1
        lea rbx, [objtool_L_str_262]
        lea rax, [objtool_L_str_261]
        cmove rbx, rax
        test r12, r12
        lea rax, [objtool_L_str_260]
        cmove rbx, rax
        mov r15, qword[rbp - 72]
        cmove r15, r12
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
        mov qword[rcx + rsi + 8], r15
        and qword[rcx + rsi + 16], 0
        mov r12, rax
        jmp objtool_LBB26_116
objtool_LBB26_121:
        test ecx, ecx
        sete cl
        and cl, al
        cmp cl, 1
        jne objtool_LBB26_144
objtool_LBB26_122:
        lea rax, [objtool_L_str_233]
        mov qword[rbp - 80], rax
        cmp r13d, 64
        jb objtool_LBB26_13
        mov qword[rbp - 88], rbx
        mov r12, qword[source_bytes]
        lea r14, [hdr]
        push 64
        pop rdx
        mov rdi, r14
        mov rsi, r12
        call memcpy
        lea rsi, [objtool_L_str_253]
        mov rdi, r14
        call starts
        test eax, eax
        je objtool_LBB26_13
        cmp word[hdr+18], 62
        jne objtool_LBB26_13
        cmp dword[hdr+20], 1
        jne objtool_LBB26_13
        cmp word[hdr+52], 64
        jne objtool_LBB26_13
        cmp word[hdr+58], 64
        jne objtool_LBB26_13
        movzx ebx, word[hdr+60]
        cmp bx, -257
        ja objtool_LBB26_13
        mov r14, qword[hdr+40]
        cmp r14, 64
        jb objtool_LBB26_13
        mov eax, r14d
        and eax, 7
        jne objtool_LBB26_13
        sub r13, r14
        jb objtool_LBB26_13
        cmp r13, 64
        jb objtool_LBB26_13
        movzx esi, word[hdr+16]
        mov r15b, byte[extract_symbol]
        cmp si, 1
        je objtool_LBB26_137
        test r15b, 1
        jne objtool_LBB26_137
        mov qword[rbp - 56], rsi
        call dump_only
        mov rsi, qword[rbp - 56]
        test eax, eax
        sete al
        cmp dword[output_format], 1
        setne cl
        lea edx, [rsi - 4]
        cmp dx, -2
        jb objtool_LBB26_13
        and al, cl
        jne objtool_LBB26_13
objtool_LBB26_137:
        cmp si, 1
        sete al
        not r15b
        or r15b, al
        test r15b, 1
        jne objtool_LBB26_141
        cmp si, 2
        jne objtool_LBB26_13
        cmp dword[address_count], 0
        jne objtool_LBB26_13
        cmp byte[section_adjust+8], 0
        jne objtool_LBB26_13
objtool_LBB26_141:
        add r12, r14
        lea r14, [rbp - 560]
        push 64
        pop rdx
        mov rdi, r14
        mov rsi, r12
        call memcpy
        cmp dword[r14 + 4], 0
        jne objtool_LBB26_13
        movzx eax, bx
        mov dword[sec_count], eax
        mov rcx, qword[rbp - 528]
        test eax, eax
        je objtool_LBB26_178
        test rcx, rcx
        jne objtool_LBB26_13
        jmp objtool_LBB26_180
objtool_LBB26_144:
        mov qword[rbp - 88], rbx
        xor r14d, r14d
        mov ebx, 0
        cmp r13d, 64
        jb objtool_LBB26_146
        mov rax, qword[source_bytes]
        cmp word[rax], 23117
        sete bl
objtool_LBB26_146:
        call big_object
        mov r12d, eax
        test bl, bl
        je objtool_LBB26_151
        mov rax, qword[source_bytes]
        mov r14d, dword[rax + 60]
        lea rcx, [objtool_L_str_234]
        mov qword[rbp - 80], rcx
        cmp r13d, r14d
        jb objtool_LBB26_13
        mov rcx, r13
        sub rcx, r14
        cmp rcx, 24
        jb objtool_LBB26_13
        cmp dword[rax + r14], 17744
        jne objtool_LBB26_13
        add r14d, 4
objtool_LBB26_151:
        xor eax, eax
        test r12d, r12d
        setne al
        push 20
        pop rdx
        push 56
        pop rcx
        cmove ecx, edx
        mov dword[coff_header], ecx
        lea eax, [rax + rax + 18]
        mov dword[coff_width], eax
        lea rax, [objtool_L_str_234]
        mov qword[rbp - 80], rax
        cmp r13d, r14d
        jb objtool_LBB26_13
        mov r9d, r14d
        mov rax, r13
        sub rax, r9
        cmp rax, rcx
        jb objtool_LBB26_13
        mov rax, qword[source_bytes]
        lea r15, [rax + r9]
        add rax, r9
        add rax, 6
        test r12d, r12d
        cmove rax, r15
        movzx r14d, word[rax]
        je objtool_LBB26_156
        mov r10d, dword[r15 + 44]
        xor eax, eax
        jmp objtool_LBB26_157
objtool_LBB26_155:
        lea rax, [objtool_L_str_232]
        jmp objtool_LBB26_12
objtool_LBB26_156:
        movzx r10d, word[r15 + 2]
        movzx eax, word[r15 + 16]
objtool_LBB26_157:
        cmp r14w, -31132
        setne dl
        cmp r14w, 332
        setne sil
        test dl, sil
        jne objtool_LBB26_13
        test r10d, r10d
        je objtool_LBB26_13
        test r12d, r12d
        je objtool_LBB26_163
        xor edx, edx
        lea rsi, [coff_read.uuid]
objtool_LBB26_161:
        cmp rdx, 16
        je objtool_LBB26_173
        mov dil, byte[r15 + rdx + 12]
        lea r8, [rdx + 1]
        cmp dil, byte[rdx + rsi]
        mov rdx, r8
        je objtool_LBB26_161
        jmp objtool_LBB26_13
objtool_LBB26_163:
        cmp r10d, 65280
        setb dl
        or dl, bl
        cmp dl, 1
        jne objtool_LBB26_13
objtool_LBB26_164:
        add r9d, ecx
        add r9d, eax
        cmp r13d, r9d
        jb objtool_LBB26_13
        mov ecx, r10d
        imul rcx, rcx, 40
        sub r13, r9
        cmp r13, rcx
        jb objtool_LBB26_13
        test bl, bl
        mov qword[rbp - 72], r10
        je objtool_LBB26_200
        cmp eax, 2
        jb objtool_LBB26_13
        xor ecx, ecx
        cmp r14w, -31132
        sete cl
        movzx edx, word[r15 + 20]
        shl ecx, 8
        add ecx, 267
        cmp ecx, edx
        jne objtool_LBB26_13
        mov qword[rbp - 56], r9
        cmp byte[padding], 0
        je objtool_LBB26_333
objtool_LBB26_170:
        cmp eax, 32
        jb objtool_LBB26_13
        mov eax, dword[r15 + 48]
        mov qword[rbp - 64], rax
        cmp r14w, -31132
        jne objtool_LBB26_337
        mov rcx, qword[rbp - 64]
        shl rcx, 32
        mov eax, dword[r15 + 44]
        or rcx, rax
        mov qword[rbp - 64], rcx
        jmp objtool_LBB26_337
objtool_LBB26_173:
        cmp dword[r15 + 28], 0
        jne objtool_LBB26_13
        cmp dword[r15 + 32], 0
        jne objtool_LBB26_13
        cmp dword[r15 + 36], 0
        jne objtool_LBB26_13
        cmp dword[r15 + 40], 0
        jne objtool_LBB26_13
        jmp objtool_LBB26_164
objtool_LBB26_177:
        xor eax, eax
        mov qword[rbp - 80], rax
        mov rdi, qword[rbp - 208]
        mov rsi, qword[rbp - 184]
        xor edx, edx
        call firmware_write
        test eax, eax
        jne objtool_LBB26_13
        jmp objtool_LBB26_11
objtool_LBB26_178:
        lea rax, [rcx - 1048577]
        cmp rax, -983297
        jb objtool_LBB26_13
        mov dword[sec_count], ecx
        mov eax, ecx
objtool_LBB26_180:
        movzx ecx, word[hdr+62]
        mov dword[shstrings], ecx
        cmp ecx, 65535
        je objtool_LBB26_183
        cmp cx, -257
        ja objtool_LBB26_13
        cmp dword[rbp - 520], 0
        je objtool_LBB26_185
        jmp objtool_LBB26_13
objtool_LBB26_183:
        mov ecx, dword[rbp - 520]
        cmp ecx, 65280
        jb objtool_LBB26_13
        mov dword[shstrings], ecx
objtool_LBB26_185:
        cmp ecx, eax
        jae objtool_LBB26_13
        cmp eax, 2
        jb objtool_LBB26_13
        test ecx, ecx
        je objtool_LBB26_13
        mov eax, eax
        shl rax, 6
        cmp r13, rax
        jb objtool_LBB26_13
        call section_tables
        test eax, eax
        je objtool_LBB26_13
        mov r12, qword[sections]
        mov r14, qword[source_bytes]
        mov rsi, qword[hdr+40]
        add rsi, r14
        mov ebx, dword[sec_count]
        mov edx, ebx
        shl edx, 6
        mov rdi, r12
        call memcpy
        mov eax, dword[input_size]
        mov rcx, qword[payload]
        mov qword[rbp - 56], rcx
        add r12, 112
        push 1
        pop rcx
objtool_LBB26_191:
        cmp rcx, rbx
        jae objtool_LBB26_247
        cmp dword[r12 - 8], ebx
        jae objtool_LBB26_13
        mov rdx, qword[r12]
        lea rsi, [rdx - 1]
        test rdx, rsi
        jne objtool_LBB26_13
        cmp dword[r12 - 44], 8
        jne objtool_LBB26_196
        xor edx, edx
        jmp objtool_LBB26_199
objtool_LBB26_196:
        mov rdx, qword[r12 - 24]
        mov rsi, rax
        sub rsi, rdx
        jb objtool_LBB26_13
        cmp rsi, qword[r12 - 16]
        jb objtool_LBB26_13
        add rdx, r14
objtool_LBB26_199:
        mov rsi, qword[rbp - 56]
        mov qword[rsi + 8*rcx], rdx
        inc rcx
        add r12, 64
        jmp objtool_LBB26_191
objtool_LBB26_200:
        mov qword[rbp - 56], r9
        xor eax, eax
        mov qword[rbp - 64], rax
objtool_LBB26_201:
        lea r13d, [r10 + 1]
        mov dword[original_count], r13d
        imul edi, r13d, 101
        call section_workspace
        test eax, eax
        je objtool_LBB26_13
        mov rcx, qword[sections]
        mov eax, r13d
        mov rdx, rax
        shl rdx, 6
        mov qword[rbp - 176], rcx
        add rdx, rcx
        mov qword[names], rdx
        mov qword[rbp - 120], rdx
        lea rcx, [rdx + 8*rax]
        mov qword[payload], rcx
        mov qword[rbp - 168], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_original], rcx
        mov qword[rbp - 200], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_index], rcx
        lea rdx, [rcx + 4*rax]
        mov qword[rbp - 160], rdx
        mov qword[coff_names], rdx
        shl rax, 2
        xor edx, edx
        mov r8, qword[rbp - 56]
        mov r9, qword[rbp - 72]
objtool_LBB26_203:
        cmp rax, rdx
        je objtool_LBB26_205
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB26_203
objtool_LBB26_205:
        movzx eax, bl
        inc eax
        xorps xmm0, xmm0
        movups dqword[hdr], xmm0
        mov word[hdr+16], ax
        mov word[hdr+18], r14w
        movups dqword[hdr+20], xmm0
        movups dqword[hdr+36], xmm0
        cmp dword[hex_output], 0
        movups dqword[hdr+48], xmm0
        setne al
        and al, bl
        cmp al, 1
        jne objtool_LBB26_208
        mov eax, dword[r15 + 36]
        test rax, rax
        je objtool_LBB26_208
        add rax, qword[rbp - 64]
        mov qword[hdr+24], rax
        jb objtool_LBB26_13
objtool_LBB26_208:
        mov eax, r8d
        lea rcx, [r15 + 48]
        add r15, 8
        test r12d, r12d
        cmovne r15, rcx
        mov ecx, dword[r15]
        mov esi, dword[r15 + 4]
        mov edx, dword[coff_width]
        imul rsi, rdx
        add rsi, rcx
        mov rcx, qword[source_bytes]
        add r8, rcx
        mov edx, dword[input_size]
        imul edi, r9d, 40
        add edi, eax
        mov dword[rbp - 248], edi
        mov rdi, rdx
        sub rdi, rsi
        setae al
        mov qword[rbp - 288], rdi
        cmp rdi, 4
        setae dil
        and dil, al
        mov byte[rbp - 232], dil
        mov qword[rbp - 192], rcx
        add rsi, rcx
        mov qword[rbp - 184], rsi
        cmp qword[alloc_prefix], 0
        setne al
        mov ecx, dword[output_format]
        mov dword[rbp - 256], ecx
        cmp ecx, 1
        setne cl
        and cl, al
        mov byte[rbp - 208], cl
        mov rcx, 4294967296
        dec rcx
        cmp r14w, -31132
        push -1
        pop rax
        cmove rcx, rax
        sub rcx, qword[rbp - 64]
        mov qword[rbp - 240], rcx
        push 1
        pop r10
        xor r15d, r15d
        mov qword[rbp - 56], r8
        mov qword[rbp - 224], rdx
objtool_LBB26_209:
        cmp r10d, r9d
        ja objtool_LBB26_338
        imul r12d, r10d, 40
        add r12d, -40
        mov r9d, dword[r8 + r12 + 16]
        mov ecx, dword[r8 + r12 + 20]
        mov edi, dword[r8 + r12 + 36]
        test rcx, rcx
        je objtool_LBB26_215
        cmp edx, ecx
        jb objtool_LBB26_13
        mov rax, rdx
        sub rax, rcx
        cmp rax, r9
        jb objtool_LBB26_13
        test r9d, r9d
        je objtool_LBB26_215
        cmp ecx, dword[rbp - 248]
        jb objtool_LBB26_13
objtool_LBB26_215:
        test r9d, r9d
        je objtool_LBB26_218
        test ecx, ecx
        jne objtool_LBB26_218
        mov eax, edi
        and eax, 128
        je objtool_LBB26_13
objtool_LBB26_218:
        add r12, r8
        test bl, bl
        mov qword[rbp - 104], r15
        mov qword[rbp - 136], rcx
        mov dword[rbp - 96], edi
        je objtool_LBB26_220
        mov eax, dword[r12 + 8]
        cmp eax, r9d
        mov ecx, r9d
        cmovb ecx, eax
        test eax, eax
        cmove ecx, r9d
        mov eax, ecx
        mov qword[rbp - 128], rax
        jmp objtool_LBB26_221
objtool_LBB26_220:
        mov qword[rbp - 128], r9
objtool_LBB26_221:
        mov dword[rbp - 144], r10d
        mov eax, r10d
        mov qword[rbp - 48], rax
        lea r15, [rax + 8*rax]
        mov r13, qword[rbp - 160]
        lea r14, [r13 + r15]
        mov rdi, r14
        mov rsi, r12
        push 8
        pop rdx
        call memcpy
        mov r10, qword[rbp - 48]
        mov byte[r13 + r15 + 8], 0
        mov rax, qword[rbp - 120]
        mov qword[rax + 8*r10], r14
        mov qword[rbp - 112], r12
        cmp byte[r12], 47
        mov r8, qword[rbp - 56]
        mov r15, qword[rbp - 104]
        mov r13d, dword[rbp - 96]
        jne objtool_LBB26_233
        mov ecx, r15d
        add rcx, r8
        xor eax, eax
        push 1
        pop rdx
        mov r9, qword[rbp - 184]
objtool_LBB26_223:
        cmp rdx, 8
        je objtool_LBB26_227
        movzx esi, byte[rcx + rdx]
        test esi, esi
        je objtool_LBB26_227
        lea edi, [rsi - 58]
        cmp dil, -10
        jb objtool_LBB26_13
        imul eax, eax, 10
        add eax, esi
        add eax, -48
        inc rdx
        jmp objtool_LBB26_223
objtool_LBB26_227:
        cmp byte[rbp - 232], 0
        je objtool_LBB26_13
        cmp eax, 4
        jb objtool_LBB26_13
        mov ecx, dword[r9]
        cmp eax, ecx
        jae objtool_LBB26_13
        cmp qword[rbp - 288], rcx
        jb objtool_LBB26_13
        cmp byte[r9 + rcx - 1], 0
        jne objtool_LBB26_13
        mov r14d, eax
        add r14, r9
        mov rax, qword[rbp - 120]
        mov qword[rax + 8*r10], r14
objtool_LBB26_233:
        mov rax, qword[rbp - 200]
        mov qword[rax + 8*r10], r14
        test r13b, 96
        setne r14b
        test r13w, 2560
        sete al
        cmp byte[rbp - 208], 0
        je objtool_LBB26_241
        mov rax, qword[rbp - 120]
        mov r12, qword[rax + 8*r10]
        mov rdi, r12
        lea rsi, [objtool_L_str_267]
        call starts
        mov r14b, 1
        mov cl, 1
        test eax, eax
        jne objtool_LBB26_239
        mov rdi, r12
        lea rsi, [objtool_L_str_266]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB26_239
        mov rdi, r12
        lea rsi, [objtool_L_str_268]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB26_239
        mov rdi, r12
        lea rsi, [objtool_L_str_269]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB26_239
        mov rdi, r12
        lea rsi, [objtool_L_str_270]
        call starts
        test eax, eax
        setne cl
objtool_LBB26_239:
        test r13b, -96
        mov r8, qword[rbp - 56]
        mov r10, qword[rbp - 48]
        jne objtool_LBB26_242
        mov eax, r13d
        shr al, 6
        xor cl, 1
        and cl, al
        mov r14d, ecx
        jmp objtool_LBB26_242
objtool_LBB26_241:
        and r14b, al
objtool_LBB26_242:
        mov rax, qword[rbp - 112]
        mov edx, dword[rax + 12]
        mov eax, dword[rbp - 128]
        cmp qword[rbp - 64], 0
        mov r9, qword[rbp - 72]
        je objtool_LBB26_246
        test edx, edx
        je objtool_LBB26_246
        mov rcx, qword[rbp - 240]
        sub rcx, rdx
        setae sil
        cmp rcx, rax
        setae dil
        and dil, sil
        mov ecx, 0
        cmovne rcx, qword[rbp - 64]
        cmp dil, 1
        jne objtool_LBB26_13
        add rdx, rcx
objtool_LBB26_246:
        shr r13d, 20
        and r13d, 15
        mov ecx, r13d
        push 1
        pop rdi
        sub ecx, edi
        mov esi, edi
        shl esi, cl
        cmp r13d, edi
        cmovb esi, edi
        mov rcx, r10
        shl rcx, 6
        mov r11, qword[rbp - 136]
        test r11, r11
        mov r12, r10
        push 8
        pop r10
        cmove edi, r10d
        mov r10, qword[rbp - 176]
        and dword[r10 + rcx], 0
        mov dword[r10 + rcx + 4], edi
        movzx edi, r14b
        add edi, edi
        mov qword[r10 + rcx + 8], rdi
        mov qword[r10 + rcx + 16], rdx
        and qword[r10 + rcx + 24], 0
        mov qword[r10 + rcx + 32], rax
        and qword[r10 + rcx + 40], 0
        mov qword[r10 + rcx + 48], rsi
        and qword[r10 + rcx + 56], 0
        add r11, qword[rbp - 192]
        mov rax, qword[rbp - 168]
        mov qword[rax + 8*r12], r11
        mov r10d, dword[rbp - 144]
        inc r10d
        add r15d, 40
        mov rdx, qword[rbp - 224]
        jmp objtool_LBB26_209
objtool_LBB26_247:
        mov edi, dword[shstrings]
        call strings
        test eax, eax
        je objtool_LBB26_13
        and dword[debug_used], 0
        push 1
        pop rax
        xor ecx, ecx
        mov qword[rbp - 96], rcx
objtool_LBB26_249:
        cmp eax, ebx
        jae objtool_LBB26_346
        mov rdx, qword[sections]
        mov dword[rbp - 64], eax
        mov ebx, eax
        mov rax, rbx
        mov qword[rbp - 72], rbx
        shl rbx, 6
        mov r12d, dword[rdx + rbx]
        mov eax, dword[shstrings]
        mov rcx, rax
        shl rcx, 6
        mov qword[rbp - 48], rdx
        cmp qword[rdx + rcx + 32], r12
        jbe objtool_LBB26_13
        mov rcx, qword[rbp - 56]
        add r12, qword[rcx + 8*rax]
        mov rax, qword[names]
        mov rcx, qword[rbp - 72]
        mov qword[rax + 8*rcx], r12
        cmp word[hdr+16], 1
        je objtool_LBB26_253
        test byte[extract_symbol], 1
        je objtool_LBB26_332
objtool_LBB26_253:
        mov rax, qword[rbp - 48]
        add rax, rbx
        add rax, 32
        mov qword[rbp - 120], rax
        mov r14, qword[rax]
        test r14, r14
        je objtool_LBB26_255
        mov rdi, r12
        lea rsi, [objtool_L_str_266]
        call starts
        mov rcx, qword[prior_size]
        mov rdx, qword[rbp - 72]
        lea r13, [rcx + 8*rdx]
        mov qword[r13], r14
        mov cl, 1
        mov dword[rbp - 104], ecx
        test eax, eax
        jne objtool_LBB26_259
        jmp objtool_LBB26_256
objtool_LBB26_255:
        mov rax, qword[prior_size]
        mov rcx, qword[rbp - 72]
        lea r13, [rax + 8*rcx]
        and qword[r13], 0
objtool_LBB26_256:
        mov rax, qword[rbp - 48]
        test byte[rax + rbx + 9], 8
        je objtool_LBB26_290
        mov rdi, r12
        lea rsi, [objtool_L_str_267]
        call starts
        test eax, eax
        je objtool_LBB26_290
        mov dword[rbp - 104], 0
objtool_LBB26_259:
        mov rax, qword[rbp - 48]
        cmp dword[rax + rbx + 4], 1
        jne objtool_LBB26_344
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + rbx + 8]
        test al, 2
        jne objtool_LBB26_344
        cmp byte[rbp - 104], 0
        push 24
        pop rcx
        mov edx, ecx
        push 12
        pop rcx
        cmovne edx, ecx
        mov qword[rbp - 128], rdx
        lea ecx, [rdx + 6]
        mov rdx, qword[rbp - 120]
        cmp qword[rdx], rcx
        jb objtool_LBB26_344
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 72]
        mov r15, qword[rcx + 8*rdx]
        cmp byte[rbp - 104], 0
        je objtool_LBB26_268
        bt eax, 11
        jb objtool_LBB26_344
        cmp dword[r15], 1112099930
        jne objtool_LBB26_344
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + rbx + 48]
        mov qword[rbp - 112], rax
        xor eax, eax
        xor r14d, r14d
objtool_LBB26_266:
        cmp rax, 8
        je objtool_LBB26_273
        shl r14, 8
        movzx ecx, byte[r15 + rax + 4]
        or r14, rcx
        inc rax
        jmp objtool_LBB26_266
objtool_LBB26_268:
        cmp dword[r15 + 4], 0
        jne objtool_LBB26_344
        mov eax, dword[debug_mode]
        test eax, eax
        je objtool_LBB26_271
        cmp dword[r15], 1
        jne objtool_LBB26_344
objtool_LBB26_271:
        mov r14, qword[r15 + 8]
        mov rdx, qword[r15 + 16]
        mov rcx, rdx
        mov qword[rbp - 112], rdx
        test rdx, rdx
        je objtool_LBB26_274
        mov rdx, qword[rbp - 112]
        lea rcx, [rdx - 1]
        test rdx, rcx
        je objtool_LBB26_275
        jmp objtool_LBB26_344
objtool_LBB26_273:
        mov eax, dword[debug_mode]
        jmp objtool_LBB26_275
objtool_LBB26_274:
        xor ecx, ecx
        mov qword[rbp - 112], rcx
objtool_LBB26_275:
        mov qword[r13], r14
        test eax, eax
        je objtool_LBB26_290
        mov r13, qword[debug_space]
        test r13, r13
        jne objtool_LBB26_279
        mov edi, 67108864
        call workspace
        mov qword[debug_space], rax
        test rax, rax
        je objtool_LBB26_344
        mov r13, rax
        mov eax, dword[debug_used]
        mov qword[rbp - 96], rax
objtool_LBB26_279:
        mov eax, 67108864
        sub eax, dword[rbp - 96]
        cmp r14, rax
        ja objtool_LBB26_344
        mov eax, dword[rbp - 128]
        add rax, r15
        mov qword[zlib_pos], rax
        mov rax, qword[rbp - 120]
        add r15, qword[rax]
        mov qword[zlib_end], r15
        call inflate_start
        test eax, eax
        jne objtool_LBB26_344
        mov rax, qword[rbp - 48]
        add rax, rbx
        add rax, 8
        mov qword[rbp - 128], rax
        mov eax, dword[rbp - 96]
        add r13, rax
        xor r15d, r15d
objtool_LBB26_282:
        call inflate_next
        cmp r14, r15
        je objtool_LBB26_285
        test eax, eax
        js objtool_LBB26_344
        mov byte[r13 + r15], al
        inc r15
        jmp objtool_LBB26_282
objtool_LBB26_285:
        cmp eax, -2
        jne objtool_LBB26_344
        mov rax, qword[zlib_pos]
        cmp rax, qword[zlib_end]
        jne objtool_LBB26_344
        mov rax, qword[payload]
        mov qword[rbp - 56], rax
        mov rcx, qword[rbp - 72]
        mov qword[rax + 8*rcx], r13
        mov eax, dword[debug_used]
        add eax, r14d
        mov qword[rbp - 96], rax
        mov dword[debug_used], eax
        mov rax, qword[rbp - 120]
        mov qword[rax], r14
        mov rcx, qword[rbp - 128]
        and byte[rcx + 1], -9
        mov rax, qword[rbp - 112]
        mov qword[rcx + 40], rax
        cmp byte[rbp - 104], 0
        je objtool_LBB26_290
        mov rdi, r12
        call length
        mov r13d, eax
        mov eax, 67108864
        sub eax, dword[rbp - 96]
        cmp r13d, eax
        ja objtool_LBB26_344
        mov rax, qword[debug_space]
        mov r15, qword[rbp - 96]
        mov ecx, r15d
        lea r14, [rax + rcx]
        lea rdi, [rax + rcx]
        inc rdi
        mov byte[rdi - 1], 46
        add r12, 2
        lea edx, [r13 - 1]
        mov rsi, r12
        call memcpy
        mov rax, qword[names]
        mov rcx, qword[rbp - 72]
        mov qword[rax + 8*rcx], r14
        add r13d, r15d
        mov dword[debug_used], r13d
        mov qword[rbp - 96], r13
objtool_LBB26_290:
        mov rax, qword[rbp - 48]
        mov ecx, dword[rax + rbx + 4]
        cmp ecx, 18
        jne objtool_LBB26_297
        cmp dword[shndx], 0
        jne objtool_LBB26_13
        mov rax, qword[rbp - 48]
        cmp qword[rax + rbx + 8], 0
        jne objtool_LBB26_13
        mov rax, qword[rbp - 48]
        cmp dword[rax + rbx + 44], 0
        jne objtool_LBB26_13
        mov rax, qword[rbp - 48]
        cmp qword[rax + rbx + 56], 4
        jne objtool_LBB26_13
        mov rax, qword[rbp - 48]
        test byte[rax + rbx + 24], 3
        jne objtool_LBB26_13
        mov eax, dword[rbp - 64]
        mov dword[shndx], eax
        jmp objtool_LBB26_332
objtool_LBB26_297:
        cmp ecx, 2
        je objtool_LBB26_299
        cmp dword[output_format], 1
        je objtool_LBB26_332
objtool_LBB26_299:
        mov rax, qword[rbp - 48]
        mov r14, qword[rax + rbx + 8]
        test r14b, 16
        je objtool_LBB26_302
        mov rax, qword[rbp - 48]
        mov rsi, qword[rax + rbx + 56]
        test rsi, rsi
        je objtool_LBB26_13
        mov rax, qword[prior_size]
        mov rdx, qword[rbp - 72]
        mov rax, qword[rax + 8*rdx]
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB26_13
objtool_LBB26_302:
        cmp ecx, 17
        ja objtool_LBB26_313
        mov eax, 131464
        bt eax, ecx
        jb objtool_LBB26_332
        mov eax, 114688
        bt eax, ecx
        jae objtool_LBB26_307
        mov rax, qword[rbp - 120]
        test byte[rax], 7
        jne objtool_LBB26_13
        mov rax, qword[rbp - 48]
        test qword[rax + rbx + 56], -9
        je objtool_LBB26_332
        jmp objtool_LBB26_13
objtool_LBB26_307:
        cmp ecx, 4
        jne objtool_LBB26_313
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + rbx + 44]
        test eax, eax
        je objtool_LBB26_13
        cmp eax, dword[sec_count]
        jae objtool_LBB26_13
        mov rax, qword[rbp - 48]
        cmp qword[rax + rbx + 56], 24
        jne objtool_LBB26_13
        mov rax, qword[rbp - 120]
        mov rax, qword[rax]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB26_13
        mov rax, qword[rbp - 48]
        test byte[rax + rbx + 24], 7
        je objtool_LBB26_332
        jmp objtool_LBB26_13
objtool_LBB26_313:
        cmp ecx, 1
        je objtool_LBB26_332
        cmp ecx, 1879048193
        je objtool_LBB26_325
        cmp ecx, 1879002115
        je objtool_LBB26_329
        cmp ecx, 2
        jne objtool_LBB26_13
        cmp dword[symtab], 0
        jne objtool_LBB26_13
        mov rax, qword[rbp - 48]
        mov r12d, dword[rax + rbx + 40]
        mov edi, r12d
        call strings
        test eax, eax
        je objtool_LBB26_13
        mov rax, qword[rbp - 120]
        mov rax, qword[rax]
        test rax, rax
        je objtool_LBB26_13
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB26_13
        mov rcx, qword[rbp - 48]
        cmp qword[rcx + rbx + 56], 24
        jne objtool_LBB26_13
        mov rcx, qword[rbp - 48]
        mov ecx, dword[rcx + rbx + 44]
        cmp rax, rcx
        jb objtool_LBB26_13
        mov rcx, qword[rbp - 48]
        test byte[rcx + rbx + 24], 7
        jne objtool_LBB26_13
        mov ecx, dword[rbp - 64]
        mov dword[symtab], ecx
        mov dword[symcount], eax
        mov dword[strtab], r12d
        jmp objtool_LBB26_332
objtool_LBB26_325:
        mov rax, qword[names]
        mov rcx, qword[rbp - 72]
        mov rdi, qword[rax + 8*rcx]
        lea rsi, [objtool_L_str_264]
        call ends
        test eax, eax
        je objtool_LBB26_13
        mov rax, qword[rbp - 48]
        cmp dword[rax + rbx + 40], 0
        jne objtool_LBB26_13
        test r14b, 5
        jne objtool_LBB26_13
        mov rax, qword[rbp - 48]
        cmp dword[rax + rbx + 44], 0
        je objtool_LBB26_332
        jmp objtool_LBB26_13
objtool_LBB26_329:
        mov rax, qword[names]
        mov rcx, qword[rbp - 72]
        mov rdi, qword[rax + 8*rcx]
        lea rsi, [objtool_L_str_265]
        call ends
        test eax, eax
        je objtool_LBB26_13
        mov rax, qword[rbp - 48]
        cmp dword[rax + rbx + 44], 0
        jne objtool_LBB26_13
        and r14d, 7
        mov rax, qword[rbp - 48]
        or r14, qword[rax + rbx + 56]
        jne objtool_LBB26_13
objtool_LBB26_332:
        mov eax, dword[rbp - 64]
        inc eax
        mov ebx, dword[sec_count]
        jmp objtool_LBB26_249
objtool_LBB26_333:
        cmp dword[address_count], 0
        jne objtool_LBB26_170
        cmp byte[section_adjust+8], 0
        jne objtool_LBB26_170
        cmp dword[hex_output], 0
        jne objtool_LBB26_170
        xor eax, eax
        mov qword[rbp - 64], rax
objtool_LBB26_337:
        mov r10, qword[rbp - 72]
        jmp objtool_LBB26_201
objtool_LBB26_338:
        mov ecx, dword[input_format]
        cmp ecx, 6
        sete al
        cmp dword[rbp - 256], 6
        sete dl
        or dl, al
        movzx eax, word[hdr+18]
        lea rsi, [objtool_L_str_235]
        mov qword[rbp - 80], rsi
        cmp dl, 1
        jne objtool_LBB26_340
        cmp ax, 332
        jne objtool_LBB26_13
objtool_LBB26_340:
        cmp ecx, 3
        sete cl
        cmp dword[rbp - 256], 3
        sete dl
        or dl, cl
        cmp dl, 1
        jne objtool_LBB26_342
        cmp ax, -31132
        jne objtool_LBB26_13
objtool_LBB26_342:
        cmp byte[elf_rules], 0
        jne objtool_LBB26_350
        mov dl, 1
        mov dword[rbp - 72], 0
        jmp objtool_LBB26_354
objtool_LBB26_344:
        lea rax, [objtool_L_str_263]
        jmp objtool_LBB26_345
objtool_LBB26_346:
        movzx edx, word[hdr+16]
        cmp dx, 1
        je objtool_LBB26_740
        test byte[extract_symbol], 1
        jne objtool_LBB26_740
objtool_LBB26_348:
        cmp byte[elf_rules], 0
        je objtool_LBB26_351
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        jne objtool_LBB26_352
objtool_LBB26_350:
        lea rax, [objtool_L_str_236]
        jmp objtool_LBB26_12
objtool_LBB26_351:
        mov dword[rbp - 72], 0
        jmp objtool_LBB26_353
objtool_LBB26_352:
        mov al, 1
        mov dword[rbp - 72], eax
objtool_LBB26_353:
        xor edx, edx
objtool_LBB26_354:
        mov eax, dword[dwo]
        mov dword[rbp - 48], eax
        test eax, eax
        je objtool_LBB26_358
        cmp dword[input_format], 1
        sete al
        or al, dl
        lea rax, [objtool_L_str_237]
        mov qword[rbp - 80], rax
        jne objtool_LBB26_13
        mov eax, dword[output_format]
        cmp eax, 1
        je objtool_LBB26_13
        cmp eax, 3
        je objtool_LBB26_13
objtool_LBB26_358:
        mov cl, byte[debug_only]
        cmp cl, 1
        jne objtool_LBB26_362
        lea rax, [objtool_L_str_238]
        mov qword[rbp - 80], rax
        test dl, dl
        jne objtool_LBB26_13
        mov byte[rbp - 96], cl
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        je objtool_LBB26_13
        mov dword[rbp - 104], edx
        cmp dword[debug_mode], 0
        setne byte[rbp - 128]
        jmp objtool_LBB26_365
objtool_LBB26_362:
        cmp dword[debug_mode], 0
        setne al
        test dl, al
        je objtool_LBB26_364
        lea rax, [objtool_L_str_239]
        jmp objtool_LBB26_12
objtool_LBB26_364:
        mov byte[rbp - 128], al
        mov byte[rbp - 96], cl
        mov dword[rbp - 104], edx
        test dl, dl
        jne objtool_LBB26_366
objtool_LBB26_365:
        mov eax, dword[sec_count]
        mov dword[original_count], eax
objtool_LBB26_366:
        mov al, byte[only]
        mov byte[rbp - 112], al
        cmp al, 1
        jne objtool_LBB26_372
        mov ebx, dword[original_count]
        mov r12, qword[names]
        push 1
        pop r13
        push 1
        pop r14
        lea rax, [objtool_L_str_240]
        mov qword[rbp - 80], rax
objtool_LBB26_368:
        cmp r13, rbx
        jae objtool_LBB26_372
        mov r15, qword[r12 + 8*r13]
        xor edi, edi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB26_371
        mov edi, r14d
        mov rsi, r15
        call find_rule
        test rax, rax
        jne objtool_LBB26_13
objtool_LBB26_371:
        inc r13
        jmp objtool_LBB26_368
objtool_LBB26_372:
        mov al, byte[editing]
        test al, al
        mov r14d, dword[rbp - 104]
        jne objtool_LBB26_378
        cmp dword[dumps], 0
        jne objtool_LBB26_378
objtool_LBB26_374:
        call dump_only
        test eax, eax
        je objtool_LBB26_411
        cmp dword[input_format], 1
        je objtool_LBB26_411
        mov eax, dword[input_size]
        mov dword[used], eax
objtool_LBB26_377:
        xor eax, eax
        jmp objtool_LBB26_12
objtool_LBB26_378:
        mov ecx, dword[output_format]
        cmp ecx, 3
        sete dl
        or dl, r14b
        cmp ecx, 1
        sete cl
        lea rsi, [objtool_L_str_241]
        mov qword[rbp - 80], rsi
        test dl, dl
        jne objtool_LBB26_13
        and al, cl
        lea rdx, [rules]
        jne objtool_LBB26_13
        mov r12d, dword[rule_count]
        mov eax, dword[sec_count]
        mov qword[rbp - 144], rax
        mov eax, dword[original_count]
        mov qword[rbp - 56], rax
        mov r15, qword[names]
        mov r13, qword[sections]
        mov rax, qword[updated]
        mov qword[rbp - 200], rax
        mov rax, qword[prior_size]
        mov qword[rbp - 168], rax
        mov rax, qword[source_bytes]
        mov qword[rbp - 208], rax
        mov rax, qword[payload]
        mov qword[rbp - 136], rax
        xor ebx, ebx
        test r12d, r12d
        cmovle r12d, ebx
        lea rax, [objtool_L_str_272]
        mov qword[rbp - 80], rax
        mov dword[rbp - 104], r14d
        mov qword[rbp - 176], r12
        mov qword[rbp - 160], r13
objtool_LBB26_381:
        cmp rbx, r12
        je objtool_LBB26_374
        mov qword[rbp - 120], rbx
        imul rax, rbx, 48
        mov qword[rbp - 64], rax
        mov ebx, dword[rax + rdx]
        cmp ebx, 12
        jge objtool_LBB26_384
        mov rbx, qword[rbp - 120]
        jmp objtool_LBB26_408
objtool_LBB26_384:
        jne objtool_LBB26_387
        mov rax, qword[rbp - 144]
        cmp eax, 1048576
        je objtool_LBB26_508
        mov r9d, eax
        inc eax
        mov dword[sec_count], eax
        mov r8, qword[rbp - 64]
        mov rcx, qword[r8 + rdx + 8]
        mov qword[r15 + 8*r9], rcx
        mov rcx, r9
        shl rcx, 6
        xor edx, edx
        lea rsi, [rules]
        cmp byte[r8 + rsi + 46], 0
        setne dl
        lea rdx, [rdx + 2*rdx + 1]
        mov rsi, 4294967296
        mov qword[r13 + rcx], rsi
        xorps xmm0, xmm0
        movups dqword[r13 + rcx + 8], xmm0
        movups dqword[r13 + rcx + 24], xmm0
        and qword[r13 + rcx + 40], 0
        mov qword[r13 + rcx + 48], rdx
        lea rdx, [rules]
        and qword[r13 + rcx + 56], 0
        mov qword[rbp - 144], rax
        mov rbx, qword[rbp - 120]
        jmp objtool_LBB26_405
objtool_LBB26_387:
        mov rax, qword[rbp - 64]
        lea r13, [rax + rdx]
        add r13, 8
        xor r12d, r12d
        push 1
        pop r14
objtool_LBB26_388:
        cmp r14, qword[rbp - 56]
        jae objtool_LBB26_393
        mov rdi, qword[r15 + 8*r14]
        mov rsi, qword[r13]
        call same
        test eax, eax
        je objtool_LBB26_392
        test r12d, r12d
        jne objtool_LBB26_414
        mov r12d, r14d
objtool_LBB26_392:
        inc r14
        lea rdx, [rules]
        jmp objtool_LBB26_388
objtool_LBB26_393:
        test r12d, r12d
        je objtool_LBB26_13
        mov r8d, r12d
        mov r12, r8
        shl r12, 6
        mov rax, qword[rbp - 160]
        mov eax, dword[rax + r12 + 4]
        cmp eax, 1
        je objtool_LBB26_397
        cmp eax, 1879048193
        je objtool_LBB26_397
        cmp eax, 7
        jne objtool_LBB26_694
objtool_LBB26_397:
        cmp ebx, 14
        mov rsi, qword[rbp - 200]
        mov rdi, qword[rbp - 64]
        jne objtool_LBB26_401
        cmp byte[rsi + r8], 0
        mov rax, qword[rbp - 168]
        lea rax, [rax + 8*r8]
        mov r13, qword[rbp - 160]
        lea rcx, [r13 + r12 + 32]
        cmovne rcx, rax
        mov eax, dword[rcx]
        mov dword[rdi + rdx + 40], eax
        test eax, eax
        mov rbx, qword[rbp - 120]
        je objtool_LBB26_667
        mov r9, r12
        cmp byte[rsi + r8], 0
        mov r14d, dword[rbp - 104]
        mov r12, qword[rbp - 176]
        je objtool_LBB26_409
        mov rax, qword[r13 + r9 + 24]
        add rax, qword[rbp - 208]
        jmp objtool_LBB26_410
objtool_LBB26_401:
        mov r14, r8
        mov rdi, qword[r13]
        call selected
        test eax, eax
        mov rbx, qword[rbp - 120]
        je objtool_LBB26_666
        mov r13, qword[rbp - 160]
        mov qword[rbp - 192], r12
        test byte[r13 + r12 + 9], 8
        mov r12, qword[rbp - 176]
        jne objtool_LBB26_559
        mov rdi, qword[r15 + 8*r14]
        lea rsi, [objtool_L_str_266]
        call starts
        test eax, eax
        jne objtool_LBB26_559
        mov rax, qword[rbp - 200]
        mov byte[rax + r14], 1
        mov rax, qword[rbp - 192]
        mov rax, qword[r13 + rax + 32]
        mov rcx, qword[rbp - 168]
        mov qword[rcx + 8*r14], rax
        lea rdx, [rules]
        mov r8, qword[rbp - 64]
        mov r9, r14
        mov r14d, dword[rbp - 104]
objtool_LBB26_405:
        mov rsi, r9
        shl rsi, 6
        mov rdi, qword[r13 + rsi + 56]
        mov ecx, dword[r8 + rdx + 40]
        test rdi, rdi
        je objtool_LBB26_407
        mov rax, rcx
        xor edx, edx
        div rdi
        test rdx, rdx
        lea rdx, [rules]
        jne objtool_LBB26_530
objtool_LBB26_407:
        mov qword[r13 + rsi + 32], rcx
        mov rax, qword[rbp - 64]
        mov rax, qword[rax + rdx + 32]
        mov rcx, qword[rbp - 136]
        mov qword[rcx + 8*r9], rax
objtool_LBB26_408:
        inc rbx
        jmp objtool_LBB26_381
objtool_LBB26_409:
        mov rax, qword[rbp - 136]
        mov rax, qword[rax + 8*r8]
objtool_LBB26_410:
        mov rcx, qword[rbp - 64]
        mov qword[rcx + rdx + 32], rax
        jmp objtool_LBB26_408
objtool_LBB26_411:
        mov eax, dword[output_format]
        cmp eax, 1
        jne objtool_LBB26_415
        cmp byte[padding], 0
        je objtool_LBB26_422
        cmp word[hdr+16], 1
        sete al
        or r14b, al
        je objtool_LBB26_424
        jmp objtool_LBB26_425
objtool_LBB26_414:
        lea rax, [objtool_L_str_271]
        jmp objtool_LBB26_12
objtool_LBB26_415:
        test r14b, r14b
        je objtool_LBB26_439
        cmp dword[address_count], 0
        lea rcx, [objtool_L_str_245]
        mov qword[rbp - 80], rcx
        jne objtool_LBB26_13
        cmp byte[section_adjust+8], 0
        jne objtool_LBB26_13
        cmp byte[start_set], 0
        jne objtool_LBB26_13
        cmp byte[start_adjust+8], 0
        jne objtool_LBB26_13
        cmp eax, 2
        jne objtool_LBB26_531
        lea rax, [objtool_L_str_246]
        jmp objtool_LBB26_12
objtool_LBB26_422:
        cmp dword[address_count], 0
        sete al
        cmp byte[section_adjust+8], 0
        sete cl
        and cl, al
        mov eax, dword[hex_output]
        test eax, eax
        sete dl
        and dl, cl
        or r14b, dl
        jne objtool_LBB26_426
        cmp word[hdr+16], 1
        je objtool_LBB26_425
objtool_LBB26_424:
        call load_addresses
        test eax, eax
        je objtool_LBB26_491
objtool_LBB26_425:
        mov eax, dword[hex_output]
objtool_LBB26_426:
        test eax, eax
        je objtool_LBB26_441
        push 64
        pop r15
        mov rax, qword[new_symbols]
        mov qword[rbp - 56], rax
        xor ebx, ebx
        push 1
        pop r14
        mov r13d, dword[original_count]
objtool_LBB26_428:
        mov eax, r13d
        cmp r14, rax
        jae objtool_LBB26_457
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB26_438
        mov r12, qword[sections]
        lea rsi, [r12 + r15]
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r14]
        call place_section
        test eax, eax
        je objtool_LBB26_507
        mov ecx, dword[stride]
        test rcx, rcx
        je objtool_LBB26_433
        mov rax, qword[r12 + r15 + 16]
        xor edx, edx
        div rcx
        mov qword[r12 + r15 + 16], rax
objtool_LBB26_433:
        mov edi, dword[r12 + r15 + 32]
        call byte_size
        mov rcx, qword[r12 + r15 + 16]
        mov rdx, rcx
        shr rdx, 32
        jne objtool_LBB26_507
        cmp eax, 33554432
        ja objtool_LBB26_507
        cmp ebx, 2097151
        ja objtool_LBB26_507
        mov r13d, dword[original_count]
        test eax, eax
        je objtool_LBB26_438
        mov eax, ebx
        inc ebx
        shl rax, 4
        mov edx, dword[r12 + r15 + 32]
        mov rsi, qword[payload]
        mov rsi, qword[rsi + 8*r14]
        mov rdi, qword[rbp - 56]
        mov dword[rdi + rax], ecx
        mov dword[rdi + rax + 4], edx
        mov qword[rdi + rax + 8], rsi
objtool_LBB26_438:
        inc r14
        add r15, 64
        jmp objtool_LBB26_428
objtool_LBB26_439:
        cmp eax, 3
        jne objtool_LBB26_455
        lea rax, [objtool_L_str_248]
        jmp objtool_LBB26_12
objtool_LBB26_441:
        mov eax, dword[stride]
        cmp eax, 1
        adc eax, 0
        xor r13d, r13d
        cmp word[hdr+16], 1
        setne cl
        mov byte[rbp - 56], 1
        cmp byte[padding], 0
        jne objtool_LBB26_443
        cmp dword[address_count], 0
        setne dl
        cmp byte[section_adjust+8], 0
        setne sil
        or sil, dl
        mov byte[rbp - 56], sil
objtool_LBB26_443:
        mov rdx, qword[new_symbols]
        mov qword[rbp - 72], rdx
        mov r13b, cl
        mov eax, eax
        mov qword[rbp - 48], rax
        xor r15d, r15d
        push 1
        pop r14
        push 64
        pop rbx
        mov r12d, dword[original_count]
        lea rax, [objtool_L_str_244]
        mov qword[rbp - 80], rax
objtool_LBB26_444:
        mov eax, r12d
        cmp r14, rax
        jae objtool_LBB26_460
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB26_454
        cmp dword[address_count], 0
        mov r15, qword[sections]
        jne objtool_LBB26_448
        cmp byte[section_adjust+8], 0
        je objtool_LBB26_449
objtool_LBB26_448:
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r14]
        lea rsi, [r15 + rbx]
        call place_section
        test eax, eax
        je objtool_LBB26_13
objtool_LBB26_449:
        cmp byte[rbp - 56], 0
        je objtool_LBB26_451
        mov rax, qword[r15 + rbx + 16]
        mov rdi, qword[r15 + rbx + 32]
        test rax, rax
        push 1
        pop rcx
        cmovne r13d, ecx
        add rax, rdi
        jae objtool_LBB26_452
        jmp objtool_LBB26_13
objtool_LBB26_451:
        mov rdi, qword[r15 + rbx + 32]
objtool_LBB26_452:
        call byte_size
        cmp eax, 67108864
        ja objtool_LBB26_13
        mov ecx, eax
        mov r12d, dword[original_count]
        mov rax, qword[sections]
        mov rax, qword[rax + rbx + 16]
        xor edx, edx
        div qword[rbp - 48]
        mov rdx, qword[rbp - 88]
        cmp rax, rdx
        cmovae rax, rdx
        test ecx, ecx
        cmovne rdx, rax
        mov qword[rbp - 88], rdx
        push 1
        pop rax
        mov r15d, eax
objtool_LBB26_454:
        inc r14
        add rbx, 64
        jmp objtool_LBB26_444
objtool_LBB26_455:
        mov al, byte[extract_symbol]
        mov byte[rbp - 64], al
        cmp al, 1
        jne objtool_LBB26_492
        and qword[hdr+24], 0
        jmp objtool_LBB26_493
objtool_LBB26_457:
        test ebx, ebx
        je objtool_LBB26_502
        mov rsi, qword[hdr+24]
        mov edi, ebx
        xor edx, edx
objtool_LBB26_459:
        call firmware_write
        test eax, eax
        jne objtool_LBB26_377
        jmp objtool_LBB26_507
objtool_LBB26_460:
        mov ecx, dword[address_count]
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        imul rcx, rcx, 24
        lea rdx, [addresses]
        push 1
        pop rsi
objtool_LBB26_461:
        cmp rcx, rax
        je objtool_LBB26_463
        cmp byte[rax + rdx + 18], 0
        cmovne r13d, esi
        add rax, 24
        jmp objtool_LBB26_461
objtool_LBB26_463:
        test r15d, r15d
        je objtool_LBB26_553
objtool_LBB26_464:
        xor eax, eax
        test r13d, r13d
        mov rcx, qword[rbp - 88]
        cmove rcx, rax
        mov qword[rbp - 88], rcx
        push 1
        pop r14
objtool_LBB26_465:
        mov eax, r12d
        cmp r14, rax
        jae objtool_LBB26_688
        mov rbx, qword[sections]
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB26_490
        mov r15, r14
        shl r15, 6
        mov edi, dword[rbx + r15 + 32]
        call byte_size
        test eax, eax
        je objtool_LBB26_490
        mov ecx, eax
        mov rax, qword[rbx + r15 + 16]
        xor edx, edx
        div qword[rbp - 48]
        test r13d, r13d
        je objtool_LBB26_470
        mov r12, rax
        sub r12, qword[rbp - 88]
        jmp objtool_LBB26_472
objtool_LBB26_470:
        mov r12, qword[rbx + r15 + 48]
        cmp r12, 67108864
        ja objtool_LBB26_13
        cmp r12, 1
        adc r12, 0
        mov eax, dword[used]
        add rax, r12
        dec rax
        neg r12
        and r12, rax
objtool_LBB26_472:
        mov r10, qword[rbp - 72]
        push 1
        pop r11
        mov qword[rbp - 64], rbx
        cmp r12, 67108864
        ja objtool_LBB26_13
        mov ebx, ecx
        mov eax, 67108864
        sub rax, r12
        cmp rax, rbx
        jb objtool_LBB26_13
        cmp dword[stride], 0
        setne cl
        mov eax, dword[used]
        test r13d, r13d
        je objtool_LBB26_484
        or cl, byte[rbp - 56]
        je objtool_LBB26_484
        lea ecx, [rax + 7]
        shr ecx, 3
        lea rdx, [r12 + rbx]
        add rdx, 7
        shr rdx, 3
        sub edx, ecx
        jbe objtool_LBB26_480
        add rcx, r10
        xor esi, esi
objtool_LBB26_478:
        cmp rdx, rsi
        je objtool_LBB26_480
        mov byte[rcx + rsi], 0
        inc rsi
        jmp objtool_LBB26_478
objtool_LBB26_480:
        lea rdx, [r12 + rbx]
        mov esi, r12d
objtool_LBB26_481:
        mov ecx, esi
        cmp rdx, rcx
        jbe objtool_LBB26_484
        mov ecx, esi
        and cl, 7
        mov edi, r11d
        shl edi, cl
        mov ecx, esi
        shr ecx, 3
        movzx r8d, byte[r10 + rcx]
        mov r9d, esi
        and r9d, 7
        bt r8d, r9d
        jb objtool_LBB26_552
        or dil, r8b
        mov byte[r10 + rcx], dil
        inc esi
        jmp objtool_LBB26_481
objtool_LBB26_484:
        mov rdi, qword[result_bytes]
        cmp r12, rax
        jbe objtool_LBB26_488
        mov cl, byte[gap_byte]
objtool_LBB26_486:
        cmp r12, rax
        je objtool_LBB26_488
        mov byte[rdi + rax], cl
        inc rax
        jmp objtool_LBB26_486
objtool_LBB26_488:
        mov rax, qword[rbp - 64]
        add rax, r15
        add rax, 32
        add rdi, r12
        mov rcx, qword[payload]
        mov rsi, qword[rcx + 8*r14]
        mov edx, dword[rax]
        call copy_bytes
        add rbx, r12
        mov eax, dword[used]
        cmp rbx, rax
        jbe objtool_LBB26_490
        mov dword[used], ebx
objtool_LBB26_490:
        inc r14
        mov r12d, dword[original_count]
        jmp objtool_LBB26_465
objtool_LBB26_491:
        lea rax, [objtool_L_str_242]
        jmp objtool_LBB26_12
objtool_LBB26_492:
        lea rdi, [hdr+24]
        call place_entry
        test eax, eax
        je objtool_LBB26_573
objtool_LBB26_493:
        mov r12d, dword[add_count]
        test r12d, r12d
        je objtool_LBB26_509
        lea rax, [objtool_L_str_250]
        mov qword[rbp - 80], rax
        cmp dword[rbp - 48], 2
        je objtool_LBB26_13
        mov ecx, dword[symtab]
        test ecx, ecx
        je objtool_LBB26_685
        mov edx, dword[sec_count]
objtool_LBB26_497:
        cmp dword[shndx], 0
        jne objtool_LBB26_501
        cmp edx, 65281
        jb objtool_LBB26_501
        cmp edx, 1048576
        je objtool_LBB26_13
        lea eax, [rdx + 1]
        mov dword[sec_count], eax
        mov dword[shndx], edx
        mov rax, qword[names]
        mov edx, edx
        lea rsi, [objtool_L_str_296]
        mov qword[rax + 8*rdx], rsi
        mov rax, qword[sections]
        mov rsi, rdx
        shl rsi, 6
        mov rdi, 77309411328
        mov qword[rax + rsi], rdi
        xorps xmm0, xmm0
        movups dqword[rax + rsi + 8], xmm0
        movups dqword[rax + rsi + 24], xmm0
        mov dword[rax + rsi + 40], ecx
        and dword[rax + rsi + 44], 0
        push 4
        pop rcx
        mov qword[rax + rsi + 48], rcx
        mov qword[rax + rsi + 56], rcx
        mov rax, qword[payload]
        and qword[rax + 8*rdx], 0
objtool_LBB26_501:
        mov eax, dword[symcount]
        lea ecx, [rax + r12]
        cmp ecx, 2796202
        ja objtool_LBB26_13
        jmp objtool_LBB26_510
objtool_LBB26_502:
        cmp dword[input_format], 1
        jne objtool_LBB26_507
        cmp dword[input_size], 0
        jne objtool_LBB26_507
        lea rdi, [objtool_L_str_254]
        call selected
        test eax, eax
        je objtool_LBB26_507
        mov rax, qword[names]
        mov rdi, qword[rax + 8]
        mov rbx, qword[sections]
        lea rsi, [rbx + 64]
        call place_section
        test eax, eax
        je objtool_LBB26_507
        mov rsi, qword[hdr+24]
        mov rdx, qword[rbx + 80]
        xor edi, edi
        jmp objtool_LBB26_459
objtool_LBB26_507:
        lea rax, [objtool_L_str_243]
        jmp objtool_LBB26_12
objtool_LBB26_508:
        lea rax, [objtool_L_str_277]
        jmp objtool_LBB26_12
objtool_LBB26_509:
        mov eax, dword[symcount]
objtool_LBB26_510:
        mov rdx, qword[required]
        mov eax, eax
        xor ecx, ecx
objtool_LBB26_511:
        cmp rax, rcx
        je objtool_LBB26_513
        mov byte[rdx + rcx], 0
        inc rcx
        jmp objtool_LBB26_511
objtool_LBB26_513:
        mov qword[rbp - 128], rdx
        mov r15d, dword[sec_count]
        mov r13d, dword[shndx]
        mov rsi, qword[sections]
        mov dil, byte[all]
        mov r9d, dword[shstrings]
        mov r8d, dword[symtab]
        mov r10d, dword[strtab]
        mov eax, dword[original_count]
        mov qword[rbp - 88], rax
        mov rax, qword[names]
        mov qword[rbp - 72], rax
        mov rbx, qword[new_index]
        cmp dword[rbp - 48], 2
        setne al
        mov ecx, edi
        xor cl, 1
        or cl, byte[keep]
        test r12d, r12d
        setne dl
        or dl, cl
        and dl, al
        movzx eax, dl
        mov dword[rbp - 104], eax
        mov qword[rbp - 56], rsi
        lea r14, [rsi + 68]
        mov dword[rbp - 120], 0
        push 1
        pop r12
        mov byte[rbp - 80], dil
        mov rax, r8
        mov qword[rbp - 96], r8
objtool_LBB26_514:
        cmp r12, r15
        jae objtool_LBB26_528
        cmp r13, r12
        je objtool_LBB26_527
        mov eax, dword[r14]
        cmp eax, 4
        je objtool_LBB26_527
        cmp eax, 17
        je objtool_LBB26_527
        cmp eax, 1879002115
        sete al
        test al, dil
        jne objtool_LBB26_527
        cmp r9, r12
        jne objtool_LBB26_521
        mov dword[rbx + 4*r9], 1
        jmp objtool_LBB26_527
objtool_LBB26_521:
        cmp r8, r12
        je objtool_LBB26_526
        cmp r10, r12
        je objtool_LBB26_526
        cmp r12, qword[rbp - 88]
        jae objtool_LBB26_525
        mov rax, qword[rbp - 72]
        mov rdi, qword[rax + 8*r12]
        mov qword[rbp - 144], r9
        mov qword[rbp - 136], r10
        call selected
        mov r10, qword[rbp - 136]
        mov r9, qword[rbp - 144]
        mov r8, qword[rbp - 96]
        mov dil, byte[rbp - 80]
        test eax, eax
        je objtool_LBB26_527
objtool_LBB26_525:
        mov dword[rbx + 4*r12], 1
        push 1
        pop rax
        mov dword[rbp - 120], eax
        jmp objtool_LBB26_527
objtool_LBB26_526:
        mov eax, dword[rbp - 104]
        mov dword[rbx + 4*r12], eax
objtool_LBB26_527:
        inc r12
        add r14, 64
        jmp objtool_LBB26_514
objtool_LBB26_528:
        cmp dword[rbp - 120], 0
        sete al
        test byte[rbp - 112], al
        je objtool_LBB26_560
objtool_LBB26_529:
        mov rax, qword[add_error]
        test rax, rax
        lea rcx, [objtool_L_str_251]
        cmovne rcx, rax
        mov qword[rbp - 80], rcx
        jmp objtool_LBB26_13
objtool_LBB26_530:
        lea rax, [objtool_L_str_278]
        jmp objtool_LBB26_12
objtool_LBB26_531:
        movzx eax, word[hdr+16]
        cmp ax, 2
        jne objtool_LBB26_662
        cmp dword[rule_count], 0
        setne al
        or al, byte[extract_symbol]
        cmp qword[symbol_prefix], 0
        setne cl
        mov edx, dword[rbp - 72]
        or dl, cl
        cmp qword[section_prefix], 0
        setne cl
        or cl, dl
        cmp qword[alloc_prefix], 0
        setne dl
        or dl, cl
        or dl, al
        or dl, byte[debug]
        or dl, byte[all]
        or dl, byte[unused]
        or dl, byte[temporary]
        or dl, byte[locals]
        or dl, byte[keep]
        cmp dword[rbp - 48], 0
        setne al
        mov cl, byte[rbp - 96]
        or cl, al
        or cl, byte[rbp - 128]
        or cl, dl
        lea rax, [objtool_L_str_285]
        mov qword[rbp - 80], rax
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
        lea rsi, [objtool_L_str_286]
        mov qword[rbp - 80], rsi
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
        jb objtool_LBB26_846
        mov eax, dword[rsi + rdx + 32]
        mov edx, dword[rsi + rdx + 36]
        mov esi, edx
        or esi, eax
        je objtool_LBB26_846
        lea rsi, [objtool_L_str_287]
        mov qword[rbp - 80], rsi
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
        je objtool_LBB26_846
        lea rax, [objtool_L_str_288]
        jmp objtool_LBB26_12
objtool_LBB26_552:
        lea rax, [objtool_L_str_283]
objtool_LBB26_345:
        mov qword[transform_error], rax
        jmp objtool_LBB26_13
objtool_LBB26_553:
        cmp byte[padding], 1
        jne objtool_LBB26_13
        cmp dword[input_format], 1
        jne objtool_LBB26_13
        cmp dword[input_size], 0
        jne objtool_LBB26_13
        lea rdi, [objtool_L_str_254]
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
        div qword[rbp - 48]
        mov qword[rbp - 88], rax
        push 1
        pop r13
        jmp objtool_LBB26_464
objtool_LBB26_559:
        lea rax, [objtool_L_str_276]
        jmp objtool_LBB26_12
objtool_LBB26_560:
        mov rax, qword[rbp - 56]
        lea r14, [rax + 68]
        push 1
        pop r12
        push 1
        pop r13
        mov edx, dword[rbp - 48]
        mov sil, byte[rbp - 64]
        mov dil, byte[rbp - 80]
objtool_LBB26_561:
        cmp r12, r15
        jae objtool_LBB26_567
        cmp edx, 2
        sete al
        cmp dword[r14], 4
        setne cl
        or al, sil
        or al, dil
        or al, cl
        test al, 1
        jne objtool_LBB26_566
        mov eax, dword[r14 + 40]
        cmp dword[rbx + 4*rax], 0
        je objtool_LBB26_566
        mov rax, qword[rbp - 72]
        mov rsi, qword[rax + 8*r12]
        mov edi, r13d
        call find_rule
        mov dil, byte[rbp - 80]
        mov sil, byte[rbp - 64]
        mov edx, dword[rbp - 48]
        test rax, rax
        jne objtool_LBB26_566
        mov dword[rbx + 4*r12], 1
objtool_LBB26_566:
        inc r12
        add r14, 64
        jmp objtool_LBB26_561
objtool_LBB26_567:
        cmp edx, 2
        jne objtool_LBB26_668
objtool_LBB26_568:
        push 1
        pop rax
        push 1
        pop rcx
objtool_LBB26_569:
        cmp rax, r15
        jae objtool_LBB26_574
        cmp dword[rbx + 4*rax], 0
        je objtool_LBB26_572
        mov dword[rbx + 4*rax], ecx
        inc ecx
objtool_LBB26_572:
        inc rax
        jmp objtool_LBB26_569
objtool_LBB26_573:
        lea rax, [objtool_L_str_249]
        jmp objtool_LBB26_12
objtool_LBB26_574:
        mov qword[rbp - 144], rcx
        push 1
        pop rdi
        lea rax, [objtool_L_str_292]
        mov qword[rbp - 136], rax
objtool_LBB26_575:
        mov eax, r15d
        cmp rdi, rax
        jae objtool_LBB26_711
        mov rax, qword[new_index]
        mov qword[rbp - 88], rax
        mov ecx, dword[rax + 4*rdi]
        test rcx, rcx
        je objtool_LBB26_651
        mov rax, rcx
        mov rsi, qword[new_sections]
        shl rcx, 6
        mov rax, qword[sections]
        mov qword[rbp - 56], rdi
        mov rdx, rdi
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
        mov qword[rbp - 72], rsi
        mov ecx, dword[rsi + rcx + 40]
        test rcx, rcx
        je objtool_LBB26_579
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 72]
        add rsi, rdi
        add rsi, 40
        mov rdi, qword[rbp - 88]
        mov ecx, dword[rdi + 4*rcx]
        mov dword[rsi], ecx
        test ecx, ecx
        je objtool_LBB26_529
objtool_LBB26_579:
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rbp - 72]
        mov ecx, dword[rsi + rcx + 4]
        cmp ecx, 4
        je objtool_LBB26_586
        cmp ecx, 17
        mov r9, qword[rbp - 56]
        mov r10, qword[rbp - 88]
        jne objtool_LBB26_597
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rbp - 72]
        add rcx, rsi
        add rcx, 32
        mov qword[rcx], 4
        lea rax, [rax + rdx + 32]
        mov rdx, qword[payload]
        push 4
        pop rsi
        push 4
        pop rdi
objtool_LBB26_582:
        mov edi, edi
        cmp qword[rax], rdi
        jbe objtool_LBB26_597
        mov r8, qword[rdx + 8*r9]
        mov r8d, dword[r8 + rdi]
        cmp dword[r10 + 4*r8], 0
        je objtool_LBB26_585
        add rsi, 4
        mov qword[rcx], rsi
objtool_LBB26_585:
        add edi, 4
        jmp objtool_LBB26_582
objtool_LBB26_586:
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        je objtool_LBB26_588
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 72]
        cmp qword[rdx + rcx + 32], 0
        jne objtool_LBB26_752
objtool_LBB26_588:
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 72]
        add rdx, rcx
        add rdx, 32
        mov esi, dword[rdx + 12]
        mov rdi, qword[updated]
        mov rcx, rsi
        shl rcx, 6
        lea r8, [8*rsi]
        add r8, qword[prior_size]
        mov qword[rbp - 96], rdi
        cmp byte[rdi + rsi], 0
        lea rax, [rax + rcx + 32]
        mov qword[rbp - 128], r8
        cmove rax, r8
        mov rax, qword[rax]
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 88]
        mov qword[rbp - 104], rsi
        mov eax, dword[rax + 4*rsi]
        mov qword[rbp - 80], rdx
        mov dword[rdx + 12], eax
        mov rax, qword[payload]
        mov rcx, qword[rbp - 56]
        mov rbx, qword[rax + 8*rcx]
        mov eax, dword[symcount]
        mov qword[rbp - 64], rax
        xor r15d, r15d
        mov rax, qword[required]
        mov qword[rbp - 112], rax
objtool_LBB26_589:
        mov r15d, r15d
        mov rax, qword[rbp - 80]
        mov rax, qword[rax]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r15
        mov r9, qword[rbp - 56]
        jbe objtool_LBB26_597
        imul rax, r15, 24
        mov rdi, qword[rbx + rax + 8]
        mov r14, rdi
        shr r14, 32
        cmp r14, qword[rbp - 64]
        jae objtool_LBB26_529
        mov rax, qword[rbx + rax]
        mov r12, qword[rbp - 120]
        sub r12, rax
        jbe objtool_LBB26_529
        mov rcx, qword[rbp - 104]
        mov rdx, qword[rbp - 96]
        cmp byte[rdx + rcx], 0
        je objtool_LBB26_596
        mov rcx, qword[rbp - 128]
        mov r13, qword[rcx]
        sub r13, rax
        jbe objtool_LBB26_529
        call reloc_width
        mov eax, eax
        cmp r12, rax
        jb objtool_LBB26_529
        cmp r13, rax
        jb objtool_LBB26_529
objtool_LBB26_596:
        mov rax, qword[rbp - 112]
        mov byte[rax + r14], 1
        inc r15d
        jmp objtool_LBB26_589
objtool_LBB26_597:
        mov eax, dword[original_count]
        mov rbx, qword[names]
        mov r15, qword[rbx + 8*r9]
        mov qword[rbp - 80], rax
        cmp r9, rax
        jae objtool_LBB26_599
        push 2
        pop rdi
        mov rsi, r15
        call find_rule
        mov r14, rax
        jmp objtool_LBB26_600
objtool_LBB26_599:
        xor r14d, r14d
objtool_LBB26_600:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        lea r12, [rcx + rax]
        add r12, 4
        mov rax, qword[rbp - 56]
        lea rax, [rbx + 8*rax]
        mov qword[rbp - 64], rax
        push 3
        pop rdi
        mov rsi, r15
        call find_rule
        mov rbx, rax
        mov r13, qword[r12 + 4]
        bt r13d, 11
        jb objtool_LBB26_602
        mov rdi, r15
        lea rsi, [objtool_L_str_266]
        call starts
        test eax, eax
        je objtool_LBB26_608
objtool_LBB26_602:
        test rbx, rbx
        jne objtool_LBB26_529
        cmp dword[reverse_group], 0
        jne objtool_LBB26_529
        cmp dword[stride], 0
        jne objtool_LBB26_529
        test r14, r14
        je objtool_LBB26_608
        cmp dword[r14 + 24], 0
        jns objtool_LBB26_529
        mov al, 1
        xor ecx, ecx
        mov rdx, r14
        jmp objtool_LBB26_610
objtool_LBB26_608:
        mov rdx, r14
        test r14, r14
        setne al
        mov rsi, rbx
        test rbx, rbx
        setne cl
        or rdx, rbx
        je objtool_LBB26_621
        mov rsi, rbx
        test rbx, rbx
        mov rdx, r14
        cmovne rdx, rbx
objtool_LBB26_610:
        test dword[rdx + 28], 301991936
        jne objtool_LBB26_751
        mov edx, dword[r12]
        cmp edx, 1
        je objtool_LBB26_615
        cmp edx, 8
        je objtool_LBB26_615
        cmp edx, 17
        setne dl
        or dl, cl
        jne objtool_LBB26_529
        cmp dword[r14 + 24], 0
        jns objtool_LBB26_529
objtool_LBB26_615:
        test al, al
        je objtool_LBB26_618
        mov rsi, r14
        mov rdx, qword[r14 + 16]
        mov rdi, qword[rbp - 64]
        mov qword[rdi], rdx
        mov edx, dword[r14 + 24]
        test edx, edx
        js objtool_LBB26_618
        mov qword[r12 + 4], rdx
        mov r13, rdx
objtool_LBB26_618:
        test cl, cl
        je objtool_LBB26_620
        movsxd r13, dword[rbx + 24]
        mov qword[r12 + 4], r13
        mov cl, 1
        jmp objtool_LBB26_622
objtool_LBB26_620:
        xor ecx, ecx
        jmp objtool_LBB26_622
objtool_LBB26_621:
        xor ecx, ecx
        xor eax, eax
objtool_LBB26_622:
        mov rdx, qword[group_of]
        mov rsi, qword[rbp - 56]
        mov edx, dword[rdx + 4*rsi]
        test rdx, rdx
        je objtool_LBB26_624
        xor esi, esi
        mov rdi, qword[rbp - 88]
        cmp dword[rdi + 4*rdx], 0
        setne sil
        and r13, -513
        shl esi, 9
        or r13, rsi
        mov qword[r12 + 4], r13
objtool_LBB26_624:
        mov dl, byte[debug_only]
        not dl
        or cl, dl
        test cl, 1
        jne objtool_LBB26_630
        and r13d, 2
        je objtool_LBB26_630
        mov ecx, dword[r12]
        cmp ecx, 16
        ja objtool_LBB26_628
        mov edx, 114690
        bt edx, ecx
        jb objtool_LBB26_629
objtool_LBB26_628:
        cmp ecx, 1879048193
        jne objtool_LBB26_630
objtool_LBB26_629:
        mov dword[r12], 8
objtool_LBB26_630:
        cmp dword[address_count], 0
        setne dil
        cmp byte[section_adjust+8], 0
        setne r8b
        mov esi, dword[symtab]
        mov edx, dword[strtab]
        mov ecx, dword[shstrings]
        mov r9, qword[rbp - 80]
        cmp qword[rbp - 56], r9
        jae objtool_LBB26_640
        or dil, r8b
        je objtool_LBB26_640
        mov rdi, qword[rbp - 56]
        cmp rdi, rsi
        je objtool_LBB26_640
        cmp rdi, rdx
        je objtool_LBB26_640
        cmp rdi, rcx
        je objtool_LBB26_640
        mov edi, dword[r12]
        cmp edi, 4
        je objtool_LBB26_640
        cmp edi, 17
        je objtool_LBB26_640
        cmp edi, 1879002115
        je objtool_LBB26_640
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 72]
        lea rsi, [rdx + rcx]
        add r14, 8
        test al, al
        mov rax, qword[rbp - 64]
        cmovne rax, r14
        mov rdi, qword[rax]
        call place_section
        test eax, eax
        je objtool_LBB26_529
        mov eax, dword[original_count]
        mov qword[rbp - 80], rax
        mov esi, dword[symtab]
        mov edx, dword[strtab]
        mov ecx, dword[shstrings]
objtool_LBB26_640:
        cmp byte[extract_symbol], 1
        mov rdi, qword[rbp - 56]
        jne objtool_LBB26_648
        cmp rdi, qword[rbp - 80]
        jae objtool_LBB26_648
        cmp rdi, rsi
        je objtool_LBB26_648
        cmp rdi, rdx
        je objtool_LBB26_648
        cmp rdi, rcx
        je objtool_LBB26_648
        mov eax, dword[shndx]
        cmp rdi, rax
        je objtool_LBB26_648
        cmp dword[r12], 17
        je objtool_LBB26_648
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        and qword[rcx + rax + 32], 0
        and byte[r12 + 5], -9
objtool_LBB26_648:
        cmp dword[reverse_group], 0
        jne objtool_LBB26_652
        cmp dword[stride], 0
        jne objtool_LBB26_652
        test byte[padding], 1
        jne objtool_LBB26_652
objtool_LBB26_651:
        inc rdi
        mov r15d, dword[sec_count]
        jmp objtool_LBB26_575
objtool_LBB26_652:
        cmp dword[r12], 1
        jne objtool_LBB26_651
        cmp rdi, qword[rbp - 80]
        jae objtool_LBB26_651
        mov rbx, qword[rbp - 48]
        mov r14, qword[rbp - 72]
        mov edi, dword[r14 + rbx + 32]
        call byte_size
        mov ecx, eax
        mov qword[r14 + rbx + 32], rcx
        mov rax, qword[pad_to]
        sub rax, qword[r14 + rbx + 16]
        jbe objtool_LBB26_657
        cmp rax, rcx
        jbe objtool_LBB26_657
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 72]
        add rcx, rdx
        add rcx, 32
        mov qword[rcx], rax
        mov rcx, rax
objtool_LBB26_657:
        cmp rcx, 67108864
        ja objtool_LBB26_529
        mov rax, qword[rbp - 48]
        mov rdx, qword[rbp - 72]
        mov rsi, qword[rdx + rax + 56]
        test rsi, rsi
        je objtool_LBB26_660
        mov rax, rcx
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB26_529
objtool_LBB26_660:
        cmp dword[input_format], 1
        mov rdi, qword[rbp - 56]
        jne objtool_LBB26_651
        mov qword[resource_sym+80], rcx
        mov qword[resource_sym+56], rcx
        jmp objtool_LBB26_651
objtool_LBB26_662:
        lea rcx, [objtool_L_str_247]
        mov qword[rbp - 80], rcx
        cmp ax, 1
        jne objtool_LBB26_13
        cmp word[hdr+18], -31132
        jne objtool_LBB26_13
        mov ecx, dword[coff_width]
        mov r8, qword[source_bytes]
        mov rax, rcx
        mov qword[rbp - 48], rcx
        cmp ecx, 20
        jne objtool_LBB26_695
        push 48
        jmp objtool_LBB26_697
objtool_LBB26_666:
        lea rax, [objtool_L_str_275]
        jmp objtool_LBB26_12
objtool_LBB26_667:
        lea rax, [objtool_L_str_274]
        jmp objtool_LBB26_12
objtool_LBB26_668:
        mov rcx, qword[payload]
        mov rax, qword[rbp - 96]
        mov qword[rbp - 48], rcx
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 64], rax
        push 1
        pop r13
objtool_LBB26_669:
        cmp r13, qword[rbp - 88]
        jae objtool_LBB26_568
        mov r12, r13
        shl r12, 6
        mov rax, qword[rbp - 56]
        cmp dword[rax + r12 + 4], 17
        jne objtool_LBB26_678
        mov rax, qword[rbp - 72]
        mov rdi, qword[rax + 8*r13]
        call selected
        test eax, eax
        je objtool_LBB26_678
        mov rax, qword[rbp - 56]
        mov r14d, dword[rax + r12 + 44]
        mov rdi, qword[rbp - 64]
        mov esi, r14d
        call symbol_section
        mov ecx, eax
        cmp r13, rcx
        je objtool_LBB26_676
        test eax, eax
        je objtool_LBB26_676
        cmp eax, r15d
        jae objtool_LBB26_676
        cmp dword[rbx + 4*rcx], 0
        je objtool_LBB26_678
objtool_LBB26_676:
        mov rdi, qword[rbp - 64]
        mov esi, r14d
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB26_529
        mov r14, rax
        push 4
        pop rdi
        mov rsi, rax
        call find_rule
        test rax, rax
        je objtool_LBB26_679
objtool_LBB26_678:
        inc r13
        jmp objtool_LBB26_669
objtool_LBB26_679:
        test byte[rbp - 80], 1
        je objtool_LBB26_681
        push 5
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        je objtool_LBB26_678
objtool_LBB26_681:
        mov rax, qword[rbp - 56]
        add rax, r12
        add rax, 44
        mov rcx, qword[rax - 12]
        push 4
        pop rdx
objtool_LBB26_682:
        mov edx, edx
        cmp rcx, rdx
        jbe objtool_LBB26_678
        mov rsi, qword[rbp - 48]
        mov rsi, qword[rsi + 8*r13]
        mov esi, dword[rsi + rdx]
        add edx, 4
        cmp dword[rbx + 4*rsi], 0
        je objtool_LBB26_682
        mov dword[rbx + 4*r13], 1
        mov eax, dword[rax]
        mov rcx, qword[rbp - 128]
        mov byte[rcx + rax], 1
        jmp objtool_LBB26_678
objtool_LBB26_685:
        mov rbx, qword[names]
        mov r14d, dword[shstrings]
        mov rdi, qword[rbx + 8*r14]
        lea r15, [objtool_L_str_256]
        mov rsi, r15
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
        je objtool_LBB26_735
        mov edx, esi
        mov esi, r14d
        jmp objtool_LBB26_736
objtool_LBB26_688:
        mov rax, qword[pad_to]
        sub rax, qword[rbp - 88]
        jbe objtool_LBB26_377
        mov ecx, dword[used]
        cmp rax, rcx
        jbe objtool_LBB26_377
        cmp rax, 67108865
        jae objtool_LBB26_738
        mov rdx, qword[result_bytes]
        mov sil, byte[gap_byte]
objtool_LBB26_692:
        cmp rax, rcx
        je objtool_LBB26_739
        mov byte[rdx + rcx], sil
        inc rcx
        jmp objtool_LBB26_692
objtool_LBB26_694:
        lea rax, [objtool_L_str_273]
        jmp objtool_LBB26_12
objtool_LBB26_695:
        cmp word[r8 + 16], 0
        jne objtool_LBB26_13
        push 8
objtool_LBB26_697:
        pop rax
        mov qword[rbp - 72], rax
        mov rax, qword[rbp - 72]
        mov esi, dword[r8 + rax + 4]
        mov eax, 67108864
        xor edx, edx
        div dword[rbp - 48]
        mov rcx, rsi
        mov qword[rbp - 56], rsi
        cmp esi, eax
        ja objtool_LBB26_13
        mov eax, dword[coff_header]
        mov qword[rbp - 88], rax
        mov ebx, dword[original_count]
        mov rax, qword[rbp - 72]
        mov eax, dword[r8 + rax]
        test rax, rax
        jne objtool_LBB26_701
        cmp dword[rbp - 56], 0
        jne objtool_LBB26_13
objtool_LBB26_701:
        mov ecx, dword[input_size]
        cmp ecx, eax
        jb objtool_LBB26_13
        mov rdx, qword[rbp - 56]
        imul edx, dword[rbp - 48]
        mov rsi, rcx
        sub rsi, rax
        cmp rsi, rdx
        jb objtool_LBB26_13
        imul edi, ebx, 40
        mov r9, qword[rbp - 88]
        add edi, r9d
        add edi, -40
        mov dword[rbp - 64], edi
        add r8, rax
        mov qword[rbp - 104], r8
        lea rdi, [r8 + rdx]
        mov qword[rbp - 120], rdi
        test rax, rax
        je objtool_LBB26_753
        cmp eax, dword[rbp - 64]
        jb objtool_LBB26_13
        lea edi, [rdx + 4]
        cmp rsi, rdi
        jb objtool_LBB26_13
        mov rsi, qword[rbp - 120]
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
        jne objtool_LBB26_965
        push 4
        pop rax
        jmp objtool_LBB26_754
objtool_LBB26_711:
        cmp dword[rbp - 144], 0
        je objtool_LBB26_529
        push 64
        pop rdi
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_529
        mov ecx, dword[symtab]
        mov rax, rcx
        mov qword[rbp - 120], rcx
        test rcx, rcx
        je objtool_LBB26_1091
        mov rcx, qword[new_index]
        mov rax, qword[rbp - 120]
        mov qword[rbp - 56], rcx
        mov eax, dword[rcx + 4*rax]
        mov qword[rbp - 128], rax
        test rax, rax
        je objtool_LBB26_1091
        mov ecx, dword[add_count]
        mov rax, qword[new_sections]
        mov qword[rbp - 72], rax
        mov qword[rbp - 104], rcx
        test rcx, rcx
        je objtool_LBB26_772
        mov eax, dword[symcount]
        mov dword[rbp - 96], eax
        mov ebx, dword[sec_count]
        mov rax, qword[names]
        mov qword[rbp - 80], rax
        xor eax, eax
        mov qword[rbp - 64], rax
        lea rax, [objtool_L_str_304]
        mov qword[rbp - 112], rax
objtool_LBB26_717:
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 104]
        je objtool_LBB26_772
        imul rax, qword[rbp - 64], 48
        lea rdx, [additions]
        cmp qword[rax + rdx + 16], 0
        mov ecx, 0
        cmove ecx, dword[rbp - 96]
        mov dword[rax + rdx + 40], ecx
        and dword[rax + rdx + 36], 0
        mov r12, qword[rax + rdx + 8]
        test r12, r12
        je objtool_LBB26_734
        lea rcx, [additions]
        add rax, rcx
        add rax, 36
        mov qword[rbp - 88], rax
        mov dword[rbp - 48], 0
        push 1
        pop r13
objtool_LBB26_720:
        cmp r13, rbx
        jae objtool_LBB26_733
        mov rax, qword[rbp - 56]
        mov r14d, dword[rax + 4*r13]
        test r14, r14
        je objtool_LBB26_731
        mov edi, r13d
        call prefix_for
        mov rsi, r12
        test rax, rax
        je objtool_LBB26_725
        mov r15, rax
        mov rdi, r12
        mov rsi, rax
        call starts
        test eax, eax
        je objtool_LBB26_731
        mov rdi, r15
        call length
        mov esi, eax
        add rsi, r12
objtool_LBB26_725:
        mov rax, qword[rbp - 80]
        mov rdi, qword[rax + 8*r13]
        call same
        test eax, eax
        je objtool_LBB26_731
        cmp dword[rbp - 48], 0
        jne objtool_LBB26_770
        mov rax, r14
        shl rax, 6
        mov rcx, qword[rbp - 72]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 16
        ja objtool_LBB26_732
        mov edx, 115074
        bt edx, ecx
        jae objtool_LBB26_732
objtool_LBB26_729:
        mov rcx, qword[rbp - 88]
        mov rcx, qword[rcx - 12]
        mov rdx, qword[rbp - 72]
        cmp rcx, qword[rdx + rax + 32]
        ja objtool_LBB26_770
        mov rax, qword[rbp - 88]
        mov dword[rax], r14d
        mov eax, r14d
        mov dword[rbp - 48], r14d
objtool_LBB26_731:
        inc r13
        jmp objtool_LBB26_720
objtool_LBB26_732:
        cmp ecx, 1879048193
        je objtool_LBB26_729
        jmp objtool_LBB26_770
objtool_LBB26_733:
        cmp dword[rbp - 48], 0
        je objtool_LBB26_771
objtool_LBB26_734:
        inc qword[rbp - 64]
        jmp objtool_LBB26_717
objtool_LBB26_735:
        lea edx, [rcx + 2]
        mov dword[sec_count], edx
objtool_LBB26_736:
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
        lea r8, [objtool_L_str_255]
        mov qword[rbx + 8*rcx], r8
        mov r8, qword[payload]
        lea r9, [prepare_additions.zero]
        mov qword[r8 + 8*rcx], r9
        test eax, eax
        jne objtool_LBB26_497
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
        lea rsi, [objtool_L_str_258]
        mov qword[r8 + 8*rax], rsi
        jmp objtool_LBB26_497
objtool_LBB26_738:
        lea rax, [objtool_L_str_284]
        jmp objtool_LBB26_345
objtool_LBB26_739:
        mov dword[used], eax
        jmp objtool_LBB26_377
objtool_LBB26_740:
        movzx ecx, word[hdr+56]
        mov rax, qword[hdr+32]
        cmp dx, 2
        jne objtool_LBB26_745
        test cx, cx
        jne objtool_LBB26_743
        test rax, rax
        jne objtool_LBB26_13
objtool_LBB26_743:
        call load_addresses
        test eax, eax
        je objtool_LBB26_13
        and qword[hdr+32], 0
        and dword[hdr+54], 0
        xor eax, eax
        xor ecx, ecx
objtool_LBB26_745:
        test cx, cx
        jne objtool_LBB26_13
        test rax, rax
        jne objtool_LBB26_13
        mov eax, dword[shndx]
        mov ecx, dword[symtab]
        mov qword[rbp - 56], rcx
        test rax, rax
        je objtool_LBB26_829
        cmp qword[rbp - 56], 0
        je objtool_LBB26_13
        mov r8, qword[sections]
        mov rsi, rax
        shl rsi, 6
        mov rcx, qword[rbp - 56]
        cmp dword[r8 + rsi + 40], ecx
        jne objtool_LBB26_13
        mov ecx, dword[symcount]
        mov rdi, rcx
        shl rdi, 2
        mov rdx, rax
        cmp qword[r8 + rsi + 32], rdi
        jne objtool_LBB26_13
        jmp objtool_LBB26_831
objtool_LBB26_751:
        lea rax, [objtool_L_str_298]
        mov qword[rbp - 136], rax
objtool_LBB26_752:
        mov rax, qword[rbp - 136]
objtool_LBB26_1163:
        mov qword[transform_error], rax
        jmp objtool_LBB26_529
objtool_LBB26_753:
        xor eax, eax
objtool_LBB26_754:
        mov qword[rbp - 96], rax
objtool_LBB26_755:
        mov rax, qword[required]
        xor ecx, ecx
objtool_LBB26_756:
        cmp qword[rbp - 56], rcx
        je objtool_LBB26_758
        mov byte[rax + rcx], 0
        inc rcx
        jmp objtool_LBB26_756
objtool_LBB26_758:
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 56]
        lea rcx, [4*rcx]
        xor edx, edx
objtool_LBB26_759:
        cmp rcx, rdx
        je objtool_LBB26_761
        mov byte[rax + rdx], -1
        inc rdx
        jmp objtool_LBB26_759
objtool_LBB26_761:
        mov r14, qword[names]
        xor r12d, r12d
        push 1
        pop r13
        mov r15, qword[coff_index]
objtool_LBB26_762:
        cmp r13, rbx
        jae objtool_LBB26_766
        mov rdi, qword[r14 + 8*r13]
        call selected
        test eax, eax
        je objtool_LBB26_765
        inc r12d
        mov dword[r15 + 4*r13], r12d
objtool_LBB26_765:
        inc r13
        jmp objtool_LBB26_762
objtool_LBB26_766:
        test r12d, r12d
        je objtool_LBB26_13
        imul eax, r12d, 40
        mov dword[rbp - 144], eax
        mov rdi, qword[rbp - 88]
        add edi, eax
        push 1
        pop rsi
        mov qword[rbp - 88], rsi
        call reserve
        test eax, eax
        js objtool_LBB26_13
        mov r14, qword[result_bytes]
        mov rsi, qword[source_bytes]
        mov edx, dword[coff_header]
        mov rdi, r14
        call memcpy
        mov eax, r12d
        shr eax, 8
        cmp dword[rbp - 48], 20
        jne objtool_LBB26_905
        mov byte[r14 + 44], r12b
        mov byte[r14 + 45], al
        mov eax, r12d
        shr eax, 16
        mov byte[r14 + 46], al
        shr r12d, 24
        push 47
        pop rcx
        mov eax, r12d
        jmp objtool_LBB26_906
objtool_LBB26_770:
        lea rax, [objtool_L_str_303]
        mov qword[rbp - 112], rax
objtool_LBB26_771:
        mov rax, qword[rbp - 112]
        jmp objtool_LBB26_868
objtool_LBB26_772:
        mov eax, dword[strtab]
        mov rcx, qword[rbp - 56]
        mov edx, dword[rcx + 4*rax]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 120]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 80], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 168], rax
        and dword[rax], 0
        xor eax, eax
        mov r15, qword[new_symbols]
objtool_LBB26_773:
        cmp rax, 24
        je objtool_LBB26_775
        mov byte[r15 + rax], 0
        inc rax
        jmp objtool_LBB26_773
objtool_LBB26_775:
        mov eax, dword[used]
        shl rdx, 6
        mov rcx, qword[rbp - 72]
        mov qword[rbp - 184], rdx
        mov qword[rcx + rdx + 24], rax
        lea rdi, [objtool_L_str_258]
        call add_string
        test eax, eax
        js objtool_LBB26_529
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 184]
        add rax, rcx
        add rax, 24
        mov qword[rbp - 232], rax
        mov eax, dword[symcount]
        mov dword[rbp - 112], eax
        mov al, byte[all]
        mov byte[rbp - 136], al
        mov al, byte[locals]
        mov byte[rbp - 160], al
        mov al, byte[unused]
        mov byte[rbp - 240], al
        mov al, byte[temporary]
        mov byte[rbp - 248], al
        mov al, byte[debug]
        mov byte[rbp - 288], al
        mov rax, qword[required]
        mov qword[rbp - 200], rax
        mov al, byte[keep_files]
        mov byte[rbp - 176], al
        mov al, byte[keep_global]
        mov byte[rbp - 256], al
        mov al, byte[localize_hidden]
        mov byte[rbp - 146], al
        mov al, byte[weaken_all]
        mov byte[rbp - 145], al
        imul rax, qword[rbp - 104], 48
        mov qword[rbp - 48], rax
        push 1
        pop rax
        mov dword[rbp - 88], eax
        mov dword[rbp - 192], eax
objtool_LBB26_777:
        mov eax, dword[rbp - 88]
        cmp eax, dword[rbp - 112]
        jae objtool_LBB26_991
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 88]
        call symbol_name
        mov r13, rax
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB26_529
        mov r12, rax
        mov ecx, dword[rbp - 88]
        mov rax, rcx
        mov qword[rbp - 64], rcx
        imul rcx, rcx, 24
        mov rax, qword[rbp - 80]
        mov qword[rbp - 104], rcx
        mov bl, byte[rax + rcx + 4]
        cmp bl, 16
        setb al
        mov ecx, ebx
        and cl, 15
        mov byte[rbp - 96], cl
        and al, byte[rbp - 160]
        or al, byte[rbp - 136]
        mov byte[rbp - 208], 1
        test al, 1
        jne objtool_LBB26_791
        test byte[rbp - 240], 1
        je objtool_LBB26_783
        cmp bl, 16
        jb objtool_LBB26_791
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 104]
        cmp word[rax + rcx + 6], 0
        jne objtool_LBB26_786
        jmp objtool_LBB26_791
objtool_LBB26_783:
        cmp bl, 16
        setb al
        and al, byte[rbp - 248]
        cmp al, 1
        jne objtool_LBB26_786
        mov rdi, r12
        lea rsi, [objtool_L_str_293]
        call starts
        test eax, eax
        jne objtool_LBB26_791
        mov rdi, r12
        lea rsi, [objtool_L_str_299]
        call starts
        test eax, eax
        jne objtool_LBB26_791
objtool_LBB26_786:
        test byte[rbp - 288], 1
        je objtool_LBB26_790
        cmp byte[rbp - 96], 4
        je objtool_LBB26_791
        cmp bl, 15
        ja objtool_LBB26_790
        mov rdi, r12
        lea rsi, [objtool_L_str_300]
        call starts
        test eax, eax
        jne objtool_LBB26_791
objtool_LBB26_790:
        push 11
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne byte[rbp - 208]
objtool_LBB26_791:
        mov rax, qword[rbp - 200]
        mov rcx, qword[rbp - 64]
        mov bl, byte[rax + rcx]
        test bl, bl
        sete byte[rbp - 224]
        push 4
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne r14b
        je objtool_LBB26_793
        test bl, bl
        jne objtool_LBB26_529
objtool_LBB26_793:
        cmp byte[rbp - 96], 4
        sete al
        test byte[rbp - 176], al
        jne objtool_LBB26_795
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB26_818
objtool_LBB26_795:
        xor r14d, r14d
objtool_LBB26_796:
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 88]
        call symbol_section
        test eax, eax
        je objtool_LBB26_798
        mov eax, eax
        mov rcx, qword[rbp - 56]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB26_800
objtool_LBB26_798:
        test r14d, r14d
        jne objtool_LBB26_800
        mov rdi, r13
        call reserve_name
        mov bl, 1
        test eax, eax
        jne objtool_LBB26_802
        jmp objtool_LBB26_529
objtool_LBB26_800:
        test bl, bl
        jne objtool_LBB26_529
        xor ebx, ebx
objtool_LBB26_802:
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 104]
        add rax, rcx
        add rax, 4
        mov qword[rbp - 96], rax
        xor r14d, r14d
objtool_LBB26_803:
        cmp qword[rbp - 48], r14
        je objtool_LBB26_810
        test bl, bl
        je objtool_LBB26_806
        lea rax, [additions]
        mov rsi, qword[r14 + rax]
        mov rdi, r12
        call same
        test eax, eax
        jne objtool_LBB26_867
objtool_LBB26_806:
        lea rax, [additions]
        cmp dword[r14 + rax + 40], 0
        jne objtool_LBB26_809
        lea rax, [additions]
        mov rsi, qword[r14 + rax + 16]
        mov rdi, r13
        call same
        test eax, eax
        je objtool_LBB26_809
        lea rax, [additions]
        mov ecx, dword[rbp - 88]
        mov dword[r14 + rax + 40], ecx
objtool_LBB26_809:
        add r14, 48
        jmp objtool_LBB26_803
objtool_LBB26_810:
        test bl, bl
        je objtool_LBB26_817
        mov rax, qword[rbp - 96]
        movzx eax, byte[rax]
        mov r14d, eax
        shr r14d, 4
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 104]
        movzx ecx, word[rcx + rdx + 6]
        test cx, cx
        je objtool_LBB26_826
        cmp cx, -14
        je objtool_LBB26_826
        mov ecx, eax
        and ecx, 15
        cmp ecx, 4
        je objtool_LBB26_826
        cmp ecx, 3
        je objtool_LBB26_826
        cmp al, 15
        ja objtool_LBB26_819
        push 8
        pop rdi
        mov rsi, r12
        call find_rule
        xor ebx, ebx
        test rax, rax
        setne bl
        jmp objtool_LBB26_827
objtool_LBB26_817:
        mov rax, qword[rbp - 168]
        mov rcx, qword[rbp - 64]
        and dword[rax + 4*rcx], 0
        jmp objtool_LBB26_828
objtool_LBB26_818:
        mov al, byte[rbp - 224]
        and al, byte[rbp - 208]
        or r14b, al
        movzx r14d, r14b
        jmp objtool_LBB26_796
objtool_LBB26_819:
        lea eax, [r14 - 1]
        cmp eax, 1
        ja objtool_LBB26_826
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 104]
        mov r13b, byte[rax + rcx + 5]
        push 7
        pop rdi
        mov rsi, r12
        call find_rule
        xor ebx, ebx
        test rax, rax
        jne objtool_LBB26_827
        test byte[rbp - 256], 1
        je objtool_LBB26_823
        push 9
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB26_827
objtool_LBB26_823:
        and r13b, 3
        dec r13b
        cmp r13b, 2
        setb al
        and al, byte[rbp - 146]
        mov ecx, eax
        or cl, byte[rbp - 145]
        test cl, 1
        je objtool_LBB26_825
        xor al, 1
        movzx ebx, al
        add ebx, ebx
        jmp objtool_LBB26_827
objtool_LBB26_825:
        push 10
        pop rdi
        mov rsi, r12
        call find_rule
        push 2
        pop rcx
        mov ebx, ecx
        test rax, rax
        jne objtool_LBB26_827
objtool_LBB26_826:
        mov ebx, r14d
objtool_LBB26_827:
        lea eax, [rbx + 1]
        mov rcx, qword[rbp - 168]
        mov rdx, qword[rbp - 64]
        mov dword[rcx + 4*rdx], eax
        cmp ebx, 1
        adc dword[rbp - 192], 0
objtool_LBB26_828:
        inc dword[rbp - 88]
        jmp objtool_LBB26_777
objtool_LBB26_829:
        cmp qword[rbp - 56], 0
        je objtool_LBB26_869
        mov ecx, dword[symcount]
        mov r8, qword[sections]
        xor edx, edx
objtool_LBB26_831:
        mov rsi, qword[payload]
        mov rdi, qword[rbp - 56]
        mov rdi, qword[rsi + 8*rdi]
        mov r9d, dword[strtab]
        shl r9, 6
        add r8, r9
        add r8, 32
        xor r9d, r9d
        mov r10d, dword[sec_count]
        xor r11d, r11d
objtool_LBB26_832:
        xor r15d, r15d
        cmp ecx, r11d
        je objtool_LBB26_870
        test rax, rax
        je objtool_LBB26_835
        mov rbx, qword[rsi + 8*rdx]
        mov r14d, r9d
        mov r15d, dword[rbx + r14]
objtool_LBB26_835:
        mov ebx, r11d
        imul rbx, rbx, 24
        lea r14, [rdi + rbx]
        mov r14d, dword[r14]
        cmp qword[r8], r14
        jbe objtool_LBB26_13
        movzx ebx, word[rdi + rbx + 6]
        test r11d, r11d
        jne objtool_LBB26_838
        test bx, bx
        jne objtool_LBB26_13
objtool_LBB26_838:
        cmp ebx, 65535
        je objtool_LBB26_843
        test r15d, r15d
        jne objtool_LBB26_13
        lea r14d, [rbx + 13]
        cmp r14w, -3
        ja objtool_LBB26_845
        cmp bx, -257
        ja objtool_LBB26_13
        cmp r10d, ebx
        ja objtool_LBB26_845
        jmp objtool_LBB26_13
objtool_LBB26_843:
        cmp r15d, 65280
        jb objtool_LBB26_13
        cmp r15d, r10d
        jae objtool_LBB26_13
objtool_LBB26_845:
        inc r11d
        add r9d, 4
        jmp objtool_LBB26_832
objtool_LBB26_846:
        mov r15, qword[result_bytes]
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        call memcpy
        mov dword[used], r14d
        call pe_edits
        test eax, eax
        je objtool_LBB26_377
        add rbx, r15
        cmp byte[subsystem.1], 1
        jne objtool_LBB26_849
        movzx eax, word[subsystem.0]
        mov word[rbx + 68], ax
objtool_LBB26_849:
        cmp dword[major_version+8], 0
        je objtool_LBB26_851
        movzx eax, word[major_version]
        mov word[rbx + 48], ax
objtool_LBB26_851:
        cmp dword[minor_version+8], 0
        je objtool_LBB26_853
        movzx eax, word[minor_version]
        mov word[rbx + 50], ax
objtool_LBB26_853:
        xor ecx, ecx
        cmp r13w, -31132
        setne cl
        xor ecx, 3
        lea rax, [pe_memory]
        xor edx, edx
        lea rsi, [objtool_L_str_290]
        lea rdi, [objtool_L_str_289]
        mov qword[rbp - 80], rdi
        xor edi, edi
objtool_LBB26_854:
        cmp rdx, 4
        je objtool_LBB26_960
        mov r9d, edx
        shl r9, cl
        mov r8d, dword[rbx + r9 + 72]
        cmp r13w, -31132
        jne objtool_LBB26_857
        mov r10d, dword[rbx + r9 + 76]
        shl r10, 32
        or r8, r10
objtool_LBB26_857:
        cmp dword[rax + 8], 0
        je objtool_LBB26_862
        mov r8, qword[rax]
        cmp r13w, -31132
        je objtool_LBB26_860
        mov r10, r8
        shr r10, 32
        jne objtool_LBB26_13
objtool_LBB26_860:
        mov dword[rbx + r9 + 72], r8d
        cmp r13w, -31132
        jne objtool_LBB26_862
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
objtool_LBB26_862:
        test dl, 1
        jne objtool_LBB26_864
        mov rdi, r8
        jmp objtool_LBB26_866
objtool_LBB26_864:
        cmp dword[rax - 8], 0
        je objtool_LBB26_866
        cmp r8, rdi
        ja objtool_LBB26_966
objtool_LBB26_866:
        inc rdx
        add rax, 16
        jmp objtool_LBB26_854
objtool_LBB26_867:
        lea rax, [objtool_L_str_301]
objtool_LBB26_868:
        mov qword[add_error], rax
        jmp objtool_LBB26_529
objtool_LBB26_869:
        mov r15b, 1
objtool_LBB26_870:
        cmp dword[output_format], 1
        je objtool_LBB26_348
        mov eax, dword[sec_count]
        mov rcx, qword[sections]
        mov qword[rbp - 48], rcx
        mov ecx, dword[symcount]
        mov qword[rbp - 96], rcx
        mov qword[rbp - 72], rax
        lea eax, [4*rax]
        mov qword[rbp - 112], rax
        mov rax, qword[payload]
        mov qword[rbp - 104], rax
        mov eax, dword[strtab]
        mov qword[rbp - 128], rax
        mov rax, qword[names]
        mov qword[rbp - 144], rax
        mov rax, qword[group_of]
        mov qword[rbp - 64], rax
        push 1
        pop r12
objtool_LBB26_872:
        cmp r12, qword[rbp - 72]
        jae objtool_LBB26_1017
        mov rax, r12
        shl rax, 6
        mov rcx, qword[rbp - 48]
        cmp dword[rcx + rax + 4], 17
        jne objtool_LBB26_904
        test r15b, r15b
        jne objtool_LBB26_13
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        cmp dword[rdx + rax + 40], ecx
        jne objtool_LBB26_13
        mov rcx, qword[rbp - 48]
        mov esi, dword[rcx + rax + 44]
        test rsi, rsi
        je objtool_LBB26_13
        cmp esi, dword[rbp - 96]
        jae objtool_LBB26_13
        mov rcx, qword[rbp - 48]
        mov r13, qword[rcx + rax + 32]
        cmp r13, 8
        jb objtool_LBB26_13
        cmp r13, qword[rbp - 112]
        ja objtool_LBB26_13
        mov ecx, r13d
        and ecx, 3
        jne objtool_LBB26_13
        mov rcx, qword[rbp - 48]
        cmp qword[rcx + rax + 56], 4
        jne objtool_LBB26_13
        mov rcx, qword[rbp - 48]
        cmp qword[rcx + rax + 48], 4
        jne objtool_LBB26_13
        mov rcx, qword[rbp - 48]
        test byte[rcx + rax + 24], 3
        jne objtool_LBB26_13
        mov rcx, qword[rbp - 48]
        cmp qword[rcx + rax + 8], 0
        jne objtool_LBB26_13
        mov rax, qword[rbp - 104]
        mov rax, qword[rax + 8*r12]
        mov qword[rbp - 120], rax
        cmp dword[rax], 1
        ja objtool_LBB26_13
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 104]
        mov r14, qword[rcx + 8*rax]
        imul rbx, rsi, 24
        mov rdi, r14
        call symbol_section
        mov dl, byte[r14 + rbx + 4]
        and dl, 15
        cmp dl, 4
        je objtool_LBB26_13
        mov ecx, eax
        cmp eax, dword[rbp - 72]
        jae objtool_LBB26_890
        cmp r12, rcx
        je objtool_LBB26_890
        mov rsi, rcx
        shl rsi, 6
        mov rdi, qword[rbp - 48]
        cmp dword[rdi + rsi + 4], 17
        je objtool_LBB26_13
objtool_LBB26_890:
        add r14, rbx
        mov rsi, qword[rbp - 104]
        mov rdi, qword[rbp - 128]
        mov rsi, qword[rsi + 8*rdi]
        mov edi, dword[r14]
        cmp byte[rsi + rdi], 0
        jne objtool_LBB26_895
        cmp dl, 3
        jne objtool_LBB26_13
        test eax, eax
        je objtool_LBB26_13
        cmp eax, dword[rbp - 72]
        jae objtool_LBB26_13
        mov rax, qword[rbp - 144]
        mov rax, qword[rax + 8*rcx]
        cmp byte[rax], 0
        je objtool_LBB26_13
objtool_LBB26_895:
        push 4
        pop rax
objtool_LBB26_896:
        mov eax, eax
        cmp r13, rax
        jbe objtool_LBB26_904
        mov rcx, qword[rbp - 120]
        mov ecx, dword[rcx + rax]
        cmp ecx, dword[rbp - 72]
        jae objtool_LBB26_13
        cmp r12, rcx
        jae objtool_LBB26_13
        mov rdx, qword[rbp - 64]
        cmp dword[rdx + 4*rcx], 0
        jne objtool_LBB26_13
        mov rdx, rcx
        shl rdx, 6
        mov rsi, qword[rbp - 48]
        mov edx, dword[rsi + rdx + 4]
        cmp edx, 18
        ja objtool_LBB26_902
        mov esi, 393228
        bt esi, edx
        jb objtool_LBB26_13
objtool_LBB26_902:
        cmp edx, 1879002115
        je objtool_LBB26_13
        mov rdx, qword[rbp - 64]
        mov dword[rdx + 4*rcx], r12d
        add eax, 4
        jmp objtool_LBB26_896
objtool_LBB26_904:
        inc r12
        jmp objtool_LBB26_872
objtool_LBB26_905:
        mov byte[r14 + 2], r12b
        push 3
        pop rcx
objtool_LBB26_906:
        mov byte[r14 + rcx], al
        lea rax, [objtool_L_str_291]
        mov qword[rbp - 136], rax
objtool_LBB26_907:
        mov r12d, dword[original_count]
        cmp qword[rbp - 88], r12
        jae objtool_LBB26_967
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 88]
        mov r13d, dword[rax + 4*rcx]
        test r13d, r13d
        je objtool_LBB26_942
        mov rdi, qword[source_bytes]
        mov r15d, dword[coff_header]
        lea rax, [rdi + r15]
        imul ecx, dword[rbp - 88], 40
        mov rdx, 4294967296
        add ecx, edx
        add ecx, -40
        and ecx, -8
        cmp word[rcx + rax + 34], 0
        jne objtool_LBB26_13
        lea rdx, [rax + rcx]
        mov ebx, dword[rcx + rax + 36]
        mov esi, dword[input_size]
        mov qword[rbp - 112], rdx
        mov ecx, dword[rbp - 64]
        lea r8, [rbp - 280]
        lea r9, [rbp - 560]
        call relocation_table
        test eax, eax
        je objtool_LBB26_13
        mov rcx, qword[names]
        mov rax, qword[rbp - 88]
        mov qword[rbp - 128], rcx
        mov r12, qword[rcx + 8*rax]
        push 2
        pop rdi
        mov rsi, r12
        call find_rule
        mov r14, rax
        push 3
        pop rdi
        mov rsi, r12
        call find_rule
        mov r12, rax
        test rax, rax
        jne objtool_LBB26_914
        test r14, r14
        je objtool_LBB26_914
        cmp dword[r14 + 24], 0
        mov r12, r14
        mov eax, 0
        cmovs r12, rax
        jmp objtool_LBB26_915
objtool_LBB26_914:
        test r14, r14
        je objtool_LBB26_916
objtool_LBB26_915:
        mov rax, qword[r14 + 16]
        mov rcx, qword[rbp - 88]
        mov rdx, qword[rbp - 128]
        mov qword[rdx + 8*rcx], rax
objtool_LBB26_916:
        add r15, qword[result_bytes]
        imul edi, r13d, 40
        add edi, -40
        add rdi, r15
        mov r15, rdi
        mov rsi, qword[rbp - 112]
        push 40
        pop rdx
        call memcpy
        xor eax, eax
objtool_LBB26_917:
        cmp rax, 16
        je objtool_LBB26_919
        mov rcx, r15
        mov byte[r15 + rax + 20], 0
        inc rax
        jmp objtool_LBB26_917
objtool_LBB26_919:
        test r12, r12
        je objtool_LBB26_925
        mov eax, dword[r12 + 28]
        test al, al
        jns objtool_LBB26_922
        mov ecx, eax
        and ecx, 96
        jne objtool_LBB26_1016
objtool_LBB26_922:
        mov rcx, qword[sections]
        mov rdx, qword[rbp - 88]
        shl rdx, 6
        cmp qword[rcx + rdx + 32], 0
        je objtool_LBB26_924
        mov ecx, eax
        xor cl, bl
        js objtool_LBB26_1016
objtool_LBB26_924:
        and ebx, 234878751
        or ebx, eax
        mov rax, r15
        mov dword[r15 + 36], ebx
objtool_LBB26_925:
        cmp byte[extract_symbol], 1
        jne objtool_LBB26_927
        mov rcx, r15
        and dword[r15 + 8], 0
        and dword[r15 + 16], 0
        mov byte[r15 + 36], bl
        mov byte[rcx + 37], bh
        mov eax, ebx
        shr eax, 16
        mov byte[r15 + 38], al
        mov eax, ebx
        shr eax, 24
        and al, -2
        mov byte[r15 + 39], al
        mov al, 1
        jmp objtool_LBB26_935
objtool_LBB26_927:
        test bl, bl
        js objtool_LBB26_934
        mov rax, qword[sections]
        mov r12, qword[rbp - 88]
        shl r12, 6
        mov rdi, qword[rax + r12 + 32]
        test rdi, rdi
        je objtool_LBB26_934
        mov eax, dword[rbp - 64]
        mov rcx, qword[rbp - 112]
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
        mov rcx, r15
        mov dword[r15 + 16], r14d
        test r14d, r14d
        je objtool_LBB26_933
        mov rcx, r15
        mov dword[r15 + 20], eax
objtool_LBB26_933:
        mov edi, eax
        add rdi, qword[result_bytes]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 88]
        mov rsi, qword[rax + 8*rcx]
        mov rax, qword[sections]
        mov edx, dword[rax + r12 + 32]
        call copy_bytes
        mov al, byte[extract_symbol]
        jmp objtool_LBB26_935
objtool_LBB26_934:
        xor eax, eax
objtool_LBB26_935:
        mov cl, byte[all]
        not cl
        or cl, al
        test cl, 1
        je objtool_LBB26_941
        mov ecx, dword[rbp - 560]
        mov qword[rbp - 128], rcx
        test ecx, ecx
        je objtool_LBB26_941
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        jne objtool_LBB26_1015
        test bl, bl
        js objtool_LBB26_13
        test al, 1
        je objtool_LBB26_943
        mov r12d, dword[rbp - 280]
        add r12, qword[source_bytes]
        mov al, 2
        jmp objtool_LBB26_945
objtool_LBB26_941:
        mov rcx, r15
        mov byte[r15 + 36], bl
        mov byte[rcx + 37], bh
        mov eax, ebx
        shr eax, 16
        mov byte[r15 + 38], al
        shr ebx, 24
        and bl, -2
        mov byte[r15 + 39], bl
objtool_LBB26_942:
        inc qword[rbp - 88]
        jmp objtool_LBB26_907
objtool_LBB26_943:
        shr ebx, 24
        and ebx, 1
        mov rax, qword[rbp - 128]
        lea r13d, [rax + rbx]
        imul rdi, r13, 10
        push 2
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_13
        mov r14d, eax
        mov edi, eax
        add rdi, qword[result_bytes]
        mov r12d, dword[rbp - 280]
        add r12, qword[source_bytes]
        imul eax, ebx, 10
        mov rsi, r12
        sub rsi, rax
        imul edx, r13d, 10
        call memcpy
        mov dword[r15 + 24], r14d
        mov rax, qword[rbp - 112]
        movzx eax, word[rax + 32]
        mov word[r15 + 32], ax
        mov al, byte[extract_symbol]
        and al, 1
        inc al
objtool_LBB26_945:
        mov rcx, qword[sections]
        mov rdx, qword[rbp - 88]
        shl rdx, 6
        add rcx, rdx
        add rcx, 32
        mov rdx, qword[required]
        imul rsi, qword[rbp - 128], 10
        xor edi, edi
objtool_LBB26_946:
        cmp rsi, rdi
        je objtool_LBB26_942
        mov r8d, edi
        and r8d, -2
        movzx r10d, word[r12 + r8 + 8]
        test r10d, r10d
        je objtool_LBB26_959
        mov r9d, dword[r12 + r8 + 4]
        push 8
        pop r11
        cmp r10d, 1
        je objtool_LBB26_955
        cmp r10d, 10
        je objtool_LBB26_953
        cmp r10d, 15
        jne objtool_LBB26_954
        test rdi, rdi
        je objtool_LBB26_13
        cmp word[r12 + r8 - 2], 14
        je objtool_LBB26_959
        jmp objtool_LBB26_13
objtool_LBB26_953:
        push 2
        pop r11
        jmp objtool_LBB26_955
objtool_LBB26_954:
        xor r11d, r11d
        cmp r10w, 12
        setne r11b
        lea r11, [r11 + 2*r11]
        inc r11
objtool_LBB26_955:
        cmp r9d, dword[rbp - 56]
        jae objtool_LBB26_13
        cmp r10w, 16
        ja objtool_LBB26_13
        mov r8d, dword[r12 + r8]
        add r11, r8
        cmp r11, qword[rcx]
        ja objtool_LBB26_13
        mov byte[rdx + r9], al
objtool_LBB26_959:
        add rdi, 10
        jmp objtool_LBB26_946
objtool_LBB26_960:
        and dword[rbx + 64], 0
        push 1
        pop rcx
        xor eax, eax
objtool_LBB26_961:
        cmp rcx, r14
        jae objtool_LBB26_963
        movzx edx, word[r15 + rcx - 1]
        add rax, rdx
        add rcx, 2
        jmp objtool_LBB26_961
objtool_LBB26_963:
        test r14b, 1
        je objtool_LBB26_1322
        lea ecx, [r14 - 1]
        movzx ecx, byte[r15 + rcx]
        jmp objtool_LBB26_1321
objtool_LBB26_965:
        mov rax, qword[rbp - 96]
        dec eax
        mov rcx, qword[rbp - 120]
        cmp byte[rcx + rax], 0
        jne objtool_LBB26_13
        jmp objtool_LBB26_755
objtool_LBB26_966:
        mov qword[rbp - 80], rsi
        jmp objtool_LBB26_13
objtool_LBB26_967:
        xor ebx, ebx
        mov rcx, qword[rbp - 48]
        cmp rcx, 20
        setne bl
        shl ebx, 16
        add ebx, -2
        lea eax, [rcx - 1]
        mov qword[rbp - 88], rax
        mov al, byte[extract_symbol]
        mov rdx, qword[required]
        add ecx, -2
        mov qword[rbp - 112], rcx
        mov cl, byte[all]
        mov byte[rbp - 200], cl
        mov qword[rbp - 64], rdx
        lea rcx, [rdx + 1]
        xor edx, edx
objtool_LBB26_968:
        cmp dword[rbp - 56], edx
        jbe objtool_LBB26_1045
        mov esi, edx
        mov rdi, qword[rbp - 48]
        imul esi, edi
        add rsi, qword[rbp - 104]
        cmp rdi, 20
        jne objtool_LBB26_971
        mov r8d, dword[rsi + 12]
        jmp objtool_LBB26_972
objtool_LBB26_971:
        movzx r8d, word[rsi + 12]
objtool_LBB26_972:
        mov rdi, qword[rbp - 88]
        movzx edi, byte[rsi + rdi]
        mov r9, qword[rbp - 56]
        sub r9d, edx
        cmp r9d, edi
        jbe objtool_LBB26_13
        cmp r8d, r12d
        jb objtool_LBB26_975
        cmp r8d, ebx
        jb objtool_LBB26_13
objtool_LBB26_975:
        test al, 1
        je objtool_LBB26_981
        mov r9d, edx
        mov r10, qword[rbp - 64]
        cmp byte[r10 + r9], 2
        jne objtool_LBB26_978
        mov r10, qword[rbp - 64]
        mov byte[r10 + r9], 0
objtool_LBB26_978:
        add r9, rcx
        mov r10d, edi
        xor r11d, r11d
objtool_LBB26_979:
        cmp r10, r11
        je objtool_LBB26_981
        cmp byte[r9 + r11], 0
        lea r11, [r11 + 1]
        je objtool_LBB26_979
        jmp objtool_LBB26_13
objtool_LBB26_981:
        mov r9, qword[rbp - 112]
        cmp byte[rsi + r9], 105
        jne objtool_LBB26_990
        test r8d, r8d
        jne objtool_LBB26_990
        cmp dword[rsi + 8], 0
        jne objtool_LBB26_990
        cmp edi, 1
        jne objtool_LBB26_13
        mov r8, qword[rbp - 48]
        mov r8d, dword[rsi + r8]
        cmp r8d, dword[rbp - 56]
        jae objtool_LBB26_13
        cmp r8d, edx
        je objtool_LBB26_13
        mov r9, qword[rbp - 48]
        mov esi, dword[rsi + r9 + 4]
        add esi, -5
        cmp esi, -4
        jb objtool_LBB26_13
        test byte[rbp - 200], 1
        jne objtool_LBB26_990
        mov rsi, qword[rbp - 64]
        mov byte[rsi + r8], 1
objtool_LBB26_990:
        add edx, edi
        inc edx
        jmp objtool_LBB26_968
objtool_LBB26_991:
        xor eax, eax
objtool_LBB26_992:
        cmp qword[rbp - 48], rax
        je objtool_LBB26_995
        lea rcx, [additions]
        cmp dword[rax + rcx + 40], 0
        je objtool_LBB26_1014
        lea rcx, [additions]
        cmp dword[rax + rcx + 32], 16
        adc dword[rbp - 192], 0
        add rax, 48
        jmp objtool_LBB26_992
objtool_LBB26_995:
        xor eax, eax
        mov qword[rbp - 88], rax
        push 1
        pop rax
        mov r12d, eax
        mov r13d, dword[rbp - 192]
        mov ebx, eax
objtool_LBB26_996:
        cmp r12d, dword[rbp - 112]
        ja objtool_LBB26_1087
        xor r14d, r14d
objtool_LBB26_998:
        cmp qword[rbp - 48], r14
        je objtool_LBB26_1003
        lea rax, [additions]
        cmp dword[r14 + rax + 40], r12d
        jne objtool_LBB26_1002
        lea rax, [additions]
        mov rdi, qword[r14 + rax]
        call add_string
        test eax, eax
        js objtool_LBB26_529
        lea r10, [additions]
        mov esi, dword[r14 + r10 + 32]
        cmp esi, 16
        mov ecx, r13d
        sbb ecx, -1
        cmp esi, 16
        mov edx, ebx
        adc edx, 0
        cmp esi, 16
        mov edi, dword[r14 + r10 + 36]
        cmovae ebx, r13d
        cmp edi, 65280
        mov r8d, 65535
        cmovae edi, r8d
        mov r8, qword[rbp - 88]
        push 1
        pop r9
        cmovae r8d, r9d
        mov qword[rbp - 88], r8
        mov dword[r14 + r10 + 44], ebx
        imul r8, rbx, 24
        mov r9, qword[rbp - 232]
        sub eax, dword[r9]
        mov r9, qword[r14 + r10 + 24]
        mov dword[r15 + r8], eax
        mov byte[r15 + r8 + 4], sil
        test edi, edi
        mov eax, 65521
        cmove edi, eax
        mov byte[r15 + r8 + 5], 0
        mov word[r15 + r8 + 6], di
        mov qword[r15 + r8 + 8], r9
        and qword[r15 + r8 + 16], 0
        mov r13d, ecx
        mov ebx, edx
objtool_LBB26_1002:
        add r14, 48
        jmp objtool_LBB26_998
objtool_LBB26_1003:
        cmp r12d, dword[rbp - 112]
        je objtool_LBB26_1013
        mov ecx, r12d
        mov rax, qword[rbp - 168]
        mov qword[rbp - 64], rcx
        mov r14d, dword[rax + 4*rcx]
        test r14d, r14d
        je objtool_LBB26_1013
        imul rax, qword[rbp - 64], 24
        mov rdi, qword[rbp - 80]
        mov cl, byte[rdi + rax + 4]
        mov byte[rbp - 136], cl
        mov cl, byte[rdi + rax + 5]
        mov byte[rbp - 96], cl
        movzx ecx, word[rdi + rax + 6]
        mov dword[rbp - 104], ecx
        movups xmm0, dqword[rdi + rax + 8]
        movaps dqword[rbp - 560], xmm0
        mov esi, r12d
        call symbol_section
        test eax, eax
        je objtool_LBB26_1007
        mov eax, eax
        mov rcx, qword[rbp - 56]
        mov ecx, dword[rcx + 4*rax]
        cmp ecx, 65280
        mov eax, 65535
        cmovae ecx, eax
        mov dword[rbp - 104], ecx
        mov rax, qword[rbp - 88]
        push 1
        pop rcx
        cmovae eax, ecx
        mov qword[rbp - 88], rax
objtool_LBB26_1007:
        mov rdi, qword[rbp - 80]
        mov esi, r12d
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB26_529
        cmp byte[rax], 0
        je objtool_LBB26_1010
        mov rdi, rax
        call add_string
        jmp objtool_LBB26_1011
objtool_LBB26_1010:
        mov rax, qword[rbp - 232]
        mov eax, dword[rax]
objtool_LBB26_1011:
        test eax, eax
        js objtool_LBB26_529
        dec r14d
        mov sil, byte[rbp - 136]
        and sil, 15
        mov ecx, r14d
        shl cl, 4
        mov rdx, qword[rbp - 232]
        sub eax, dword[rdx]
        or cl, sil
        xor edx, edx
        xor esi, esi
        test r14d, r14d
        sete dl
        mov edi, ebx
        cmovne edi, r13d
        setne sil
        add r13d, esi
        add edx, ebx
        imul rsi, rdi, 24
        mov dword[r15 + rsi], eax
        mov byte[r15 + rsi + 4], cl
        mov al, byte[rbp - 96]
        mov byte[r15 + rsi + 5], al
        mov eax, dword[rbp - 104]
        mov word[r15 + rsi + 6], ax
        movaps xmm0, dqword[rbp - 560]
        movups dqword[r15 + rsi + 8], xmm0
        mov rax, qword[rbp - 168]
        mov rcx, qword[rbp - 64]
        mov dword[rax + 4*rcx], edi
        mov ebx, edx
objtool_LBB26_1013:
        inc r12d
        jmp objtool_LBB26_996
objtool_LBB26_1014:
        lea rax, [objtool_L_str_302]
        jmp objtool_LBB26_868
objtool_LBB26_1015:
        lea rax, [objtool_L_str_292]
        mov qword[rbp - 136], rax
objtool_LBB26_1016:
        mov rax, qword[rbp - 136]
        jmp objtool_LBB26_345
objtool_LBB26_1017:
        mov rax, qword[rbp - 48]
        add rax, 68
        push 1
        pop rcx
objtool_LBB26_1018:
        cmp rcx, qword[rbp - 72]
        jae objtool_LBB26_1023
        mov rdx, qword[rbp - 64]
        mov edx, dword[rdx + 4*rcx]
        test edx, edx
        setne sil
        test byte[rax + 5], 2
        sete dil
        cmp dil, sil
        je objtool_LBB26_13
        cmp dword[rax], 4
        jne objtool_LBB26_1022
        mov esi, dword[rax + 40]
        mov rdi, qword[rbp - 64]
        cmp edx, dword[rdi + 4*rsi]
        jne objtool_LBB26_13
objtool_LBB26_1022:
        inc rcx
        add rax, 64
        jmp objtool_LBB26_1018
objtool_LBB26_1023:
        push 1
        pop rax
        mov qword[rbp - 64], rax
        mov rax, qword[prior_size]
        mov qword[rbp - 128], rax
objtool_LBB26_1024:
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 72]
        jae objtool_LBB26_348
        mov rax, qword[rbp - 64]
        shl rax, 6
        mov rcx, qword[rbp - 48]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 4
        je objtool_LBB26_1033
        cmp ecx, 1879002115
        jne objtool_LBB26_1043
        test r15b, r15b
        jne objtool_LBB26_13
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        cmp dword[rdx + rax + 40], ecx
        jne objtool_LBB26_13
        mov rcx, qword[rbp - 104]
        mov rdx, qword[rbp - 64]
        mov r14, qword[rcx + 8*rdx]
        mov qword[rbp - 280], r14
        mov rcx, qword[rbp - 48]
        add r14, qword[rcx + rax + 32]
objtool_LBB26_1030:
        cmp qword[rbp - 280], r14
        jae objtool_LBB26_1043
        lea rdi, [rbp - 280]
        mov rsi, r14
        call addrsig_next
        test eax, eax
        je objtool_LBB26_13
        cmp eax, dword[rbp - 96]
        jb objtool_LBB26_1030
        jmp objtool_LBB26_13
objtool_LBB26_1033:
        test r15b, r15b
        jne objtool_LBB26_13
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        cmp dword[rdx + rax + 40], ecx
        jne objtool_LBB26_13
        mov rsi, qword[rbp - 48]
        mov ecx, dword[rsi + rax + 44]
        mov rdx, rcx
        shl rdx, 6
        mov edx, dword[rsi + rdx + 4]
        cmp edx, 16
        ja objtool_LBB26_1044
        mov esi, 114946
        bt esi, edx
        jae objtool_LBB26_1044
objtool_LBB26_1037:
        mov rdx, qword[rbp - 128]
        mov rcx, qword[rdx + 8*rcx]
        mov qword[rbp - 112], rcx
        mov rcx, qword[rbp - 104]
        mov rdx, qword[rbp - 64]
        mov r12, qword[rcx + 8*rdx]
        mov rcx, qword[rbp - 48]
        mov rax, qword[rcx + rax + 32]
        xor r13d, r13d
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov qword[rbp - 120], rax
objtool_LBB26_1038:
        mov r13d, r13d
        cmp qword[rbp - 120], r13
        jbe objtool_LBB26_1043
        imul rbx, r13, 24
        mov r14, qword[r12 + rbx + 8]
        mov edi, r14d
        call reloc_width
        shr r14, 32
        cmp r14, qword[rbp - 96]
        jae objtool_LBB26_13
        mov rcx, qword[rbp - 112]
        sub rcx, qword[r12 + rbx]
        jb objtool_LBB26_13
        inc r13d
        cmp eax, 67108864
        ja objtool_LBB26_1038
        mov eax, eax
        cmp rcx, rax
        jae objtool_LBB26_1038
        jmp objtool_LBB26_13
objtool_LBB26_1043:
        inc qword[rbp - 64]
        jmp objtool_LBB26_1024
objtool_LBB26_1044:
        cmp edx, 1879048193
        je objtool_LBB26_1037
        jmp objtool_LBB26_13
objtool_LBB26_1045:
        mov al, byte[debug]
        mov byte[rbp - 248], al
        mov al, byte[unused]
        mov cl, byte[locals]
        mov byte[rbp - 146], al
        or cl, al
        mov byte[rbp - 145], cl
        mov al, byte[temporary]
        mov byte[rbp - 209], al
        mov al, byte[keep_files]
        mov byte[rbp - 232], al
        mov rax, qword[coff_index]
        mov qword[rbp - 288], rax
        xor eax, eax
        mov qword[rbp - 128], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 256], rax
        xor eax, eax
        mov qword[rbp - 184], rax
objtool_LBB26_1046:
        mov rax, qword[rbp - 128]
        cmp eax, dword[rbp - 56]
        jae objtool_LBB26_1262
        mov r14, qword[rbp - 128]
        mov rax, qword[rbp - 48]
        imul r14d, eax
        add r14, qword[rbp - 104]
        cmp rax, 20
        jne objtool_LBB26_1049
        mov eax, dword[r14 + 12]
        jmp objtool_LBB26_1050
objtool_LBB26_1049:
        movzx eax, word[r14 + 12]
objtool_LBB26_1050:
        mov dword[rbp - 136], eax
        mov rax, qword[rbp - 112]
        movzx eax, byte[r14 + rax]
        mov dword[rbp - 160], eax
        mov rax, qword[rbp - 88]
        movzx eax, byte[r14 + rax]
        mov qword[rbp - 176], rax
        mov rdi, r14
        mov rsi, qword[rbp - 120]
        mov rdx, qword[rbp - 96]
        lea rcx, [rbp - 560]
        call coff_symbol
        mov qword[rbp - 168], rax
        test rax, rax
        je objtool_LBB26_13
        mov rdi, qword[rbp - 168]
        call output_name
        test rax, rax
        je objtool_LBB26_13
        mov r15, rax
        mov al, 1
        mov dword[rbp - 192], eax
        test byte[rbp - 200], 1
        jne objtool_LBB26_1064
        test byte[rbp - 248], 1
        je objtool_LBB26_1056
        cmp dword[rbp - 160], 103
        je objtool_LBB26_1064
        cmp dword[rbp - 136], ebx
        je objtool_LBB26_1064
objtool_LBB26_1056:
        cmp dword[rbp - 160], 2
        je objtool_LBB26_1061
        cmp dword[rbp - 160], 105
        je objtool_LBB26_1061
        test byte[rbp - 145], 1
        jne objtool_LBB26_1064
        test byte[rbp - 209], 1
        je objtool_LBB26_1061
        mov rdi, r15
        lea rsi, [objtool_L_str_293]
        call starts
        test eax, eax
        jne objtool_LBB26_1064
objtool_LBB26_1061:
        cmp dword[rbp - 136], 0
        sete al
        and al, byte[rbp - 146]
        cmp al, 1
        jne objtool_LBB26_1063
        cmp dword[r14 + 8], 0
        sete al
        mov dword[rbp - 192], eax
        jmp objtool_LBB26_1064
objtool_LBB26_1063:
        mov dword[rbp - 192], 0
objtool_LBB26_1064:
        mov ecx, dword[rbp - 128]
        mov rax, qword[rbp - 64]
        mov qword[rbp - 224], rcx
        mov al, byte[rax + rcx]
        mov byte[rbp - 208], al
        test al, al
        sete byte[rbp - 240]
        push 4
        pop rdi
        mov rsi, r15
        call find_rule
        test rax, rax
        setne r13b
        je objtool_LBB26_1066
        cmp byte[rbp - 208], 0
        jne objtool_LBB26_13
objtool_LBB26_1066:
        cmp dword[rbp - 160], 103
        sete al
        test byte[rbp - 232], al
        jne objtool_LBB26_1068
        push 5
        pop rdi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB26_1086
objtool_LBB26_1068:
        xor eax, eax
objtool_LBB26_1069:
        cmp dword[rbp - 136], 0
        je objtool_LBB26_1072
        cmp dword[rbp - 136], r12d
        jae objtool_LBB26_1072
        mov ecx, dword[rbp - 136]
        mov rdx, qword[rbp - 288]
        cmp dword[rdx + 4*rcx], 0
        je objtool_LBB26_1084
objtool_LBB26_1072:
        test eax, eax
        jne objtool_LBB26_1084
        mov rdi, qword[rbp - 168]
        call reserve_name
        test eax, eax
        je objtool_LBB26_13
        cmp dword[rbp - 176], 0
        je objtool_LBB26_1083
        cmp byte[rbp - 160], 103
        je objtool_LBB26_1083
        cmp dword[rbp - 136], r12d
        jae objtool_LBB26_1080
        cmp dword[rbp - 136], 0
        je objtool_LBB26_1080
        cmp byte[rbp - 160], 3
        jne objtool_LBB26_1080
        cmp byte[rbp - 176], 1
        je objtool_LBB26_1083
objtool_LBB26_1080:
        cmp dword[rbp - 136], 0
        jne objtool_LBB26_13
        cmp byte[rbp - 160], 105
        jne objtool_LBB26_13
        cmp dword[r14 + 8], 0
        jne objtool_LBB26_13
objtool_LBB26_1083:
        mov rax, qword[rbp - 184]
        mov rcx, qword[rbp - 256]
        mov rdx, qword[rbp - 224]
        mov dword[rcx + 4*rdx], eax
        mov rcx, qword[rbp - 176]
        add eax, ecx
        inc eax
        mov qword[rbp - 184], rax
        jmp objtool_LBB26_1085
objtool_LBB26_1084:
        cmp byte[rbp - 208], 0
        jne objtool_LBB26_13
objtool_LBB26_1085:
        mov rax, qword[rbp - 128]
        mov rcx, qword[rbp - 176]
        add eax, ecx
        inc eax
        mov qword[rbp - 128], rax
        jmp objtool_LBB26_1046
objtool_LBB26_1086:
        mov al, byte[rbp - 240]
        and al, byte[rbp - 192]
        or r13b, al
        movzx eax, r13b
        jmp objtool_LBB26_1069
objtool_LBB26_1087:
        mov eax, dword[used]
        mov rcx, qword[rbp - 232]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 184]
        mov qword[rcx + rdx + 32], rax
        imul eax, r13d, 24
        mov rdx, qword[rbp - 128]
        shl rdx, 6
        mov qword[rcx + rdx + 32], rax
        mov eax, dword[rbp - 192]
        mov dword[rcx + rdx + 44], eax
        cmp dword[rbp - 88], 0
        je objtool_LBB26_1091
        mov eax, dword[shndx]
        test rax, rax
        je objtool_LBB26_529
        mov rcx, qword[rbp - 144]
        cmp ecx, dword[sec_count]
        jae objtool_LBB26_529
        mov rcx, qword[rbp - 144]
        mov rdi, qword[rbp - 56]
        mov dword[rdi + 4*rax], ecx
        mov eax, ecx
        inc ecx
        shl rax, 6
        mov edx, r13d
        shl rdx, 2
        mov rsi, qword[rbp - 120]
        mov esi, dword[rdi + 4*rsi]
        mov rdi, 77309411328
        mov r8, qword[rbp - 72]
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
objtool_LBB26_1091:
        mov eax, dword[debug_mode]
        mov dword[rbp - 120], eax
        cmp eax, 2
        jl objtool_LBB26_1158
        cmp dword[rbp - 120], 3
        push 24
        pop rax
        mov rcx, rax
        push 12
        pop rax
        cmove ecx, eax
        mov rax, rcx
        mov qword[rbp - 96], rcx
        lea eax, [rcx + 8]
        mov qword[rbp - 48], rax
        push 1
        pop r15
        mov dword[rbp - 72], 0
objtool_LBB26_1093:
        mov eax, dword[original_count]
        cmp r15, rax
        jae objtool_LBB26_1158
        mov rax, qword[new_index]
        mov ebx, dword[rax + 4*r15]
        test rbx, rbx
        je objtool_LBB26_1157
        mov r13, qword[new_sections]
        shl rbx, 6
        cmp dword[r13 + rbx + 4], 1
        jne objtool_LBB26_1157
        test byte[r13 + rbx + 8], 2
        jne objtool_LBB26_1157
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r15]
        lea rsi, [objtool_L_str_267]
        call starts
        test eax, eax
        je objtool_LBB26_1157
        mov rax, qword[rbp - 48]
        cmp qword[r13 + rbx + 32], rax
        jbe objtool_LBB26_1157
        mov rax, qword[pack_debug_sections.packed]
        mov qword[rbp - 104], rax
        test rax, rax
        jne objtool_LBB26_1101
        mov edi, 67108864
        call workspace
        mov qword[pack_debug_sections.packed], rax
        mov qword[rbp - 104], rax
        test rax, rax
        je objtool_LBB26_529
objtool_LBB26_1101:
        mov r12d, 67108864
        sub r12d, dword[rbp - 72]
        cmp r12d, dword[rbp - 48]
        jb objtool_LBB26_529
        lea rdx, [rbx + r13]
        add rdx, 32
        mov ecx, dword[rbp - 72]
        mov rax, qword[rbp - 104]
        mov qword[rbp - 200], rcx
        add rax, rcx
        mov qword[rbp - 112], rax
        mov qword[rbp - 128], rdx
        mov rax, qword[rdx]
        mov qword[rbp - 64], rax
        mov r14, qword[source_bytes]
        mov rax, qword[hdr+40]
        add rax, r14
        mov esi, r15d
        shl esi, 6
        add rsi, rax
        lea rdi, [rbp - 560]
        push 64
        pop rdx
        call memcpy
        test byte[rbp - 551], 8
        push 24
        pop rcx
        jne objtool_LBB26_1104
        mov rcx, qword[payload]
        mov eax, dword[shstrings]
        mov edi, dword[rbp - 560]
        mov qword[rbp - 56], rcx
        add rdi, qword[rcx + 8*rax]
        lea rsi, [objtool_L_str_266]
        call starts
        push 12
        pop rcx
        test eax, eax
        je objtool_LBB26_1116
objtool_LBB26_1104:
        mov rax, qword[rbp - 528]
        sub rax, rcx
        jb objtool_LBB26_529
        mov rdx, qword[payload]
        add r14, qword[rbp - 536]
        mov qword[rbp - 56], rdx
        cmp qword[rdx + 8*r15], r14
        je objtool_LBB26_529
        mov rdx, qword[rbp - 96]
        add edx, eax
        mov qword[rbp - 88], rdx
        cmp edx, dword[rbp - 64]
        ja objtool_LBB26_1157
        sub r12d, dword[rbp - 96]
        cmp r12d, eax
        jb objtool_LBB26_529
        mov rdx, qword[rbp - 96]
        mov rsi, qword[rbp - 112]
        lea rdi, [rsi + rdx]
        add r14, rcx
        mov edx, eax
        mov rsi, r14
        call memcpy
objtool_LBB26_1109:
        mov rax, qword[rbp - 88]
        add dword[rbp - 72], eax
        mov eax, eax
        mov rcx, qword[rbp - 128]
        mov qword[rcx], rax
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 56]
        mov qword[rcx + 8*r15], rax
        cmp dword[rbp - 120], 3
        jne objtool_LBB26_1113
        mov rdi, qword[rbp - 112]
        lea rsi, [objtool_L_str_305]
        push 4
        pop rdx
        call memcpy
        mov eax, dword[rbp - 64]
        mov rcx, qword[rbp - 104]
        mov rdx, qword[rbp - 200]
        add rdx, rcx
        add rdx, 11
        xor ecx, ecx
objtool_LBB26_1111:
        cmp rcx, 64
        je objtool_LBB26_1114
        mov rsi, rax
        shr rsi, cl
        mov byte[rdx], sil
        dec rdx
        add rcx, 8
        jmp objtool_LBB26_1111
objtool_LBB26_1113:
        mov rsi, qword[rbp - 112]
        mov qword[rsi], 1
        mov rcx, qword[rbp - 64]
        mov byte[rsi + 8], cl
        mov byte[rsi + 9], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rsi + 10], al
        shr ecx, 24
        mov byte[rsi + 11], cl
        and dword[rsi + 12], 0
        lea rax, [rbx + r13]
        add rax, 8
        mov ecx, dword[rax + 40]
        mov dword[rsi + 16], ecx
        mov rcx, qword[rax + 40]
        mov rdx, rcx
        shr rdx, 32
        mov byte[rsi + 20], dl
        mov rdx, rcx
        shr rdx, 40
        mov byte[rsi + 21], dl
        mov rdx, rcx
        shr rdx, 48
        mov byte[rsi + 22], dl
        shr rcx, 56
        mov byte[rsi + 23], cl
        or byte[rax + 1], 8
        mov qword[rax + 40], 8
        jmp objtool_LBB26_1157
objtool_LBB26_1114:
        mov rbx, qword[names]
        mov rdi, qword[rbx + 8*r15]
        call length
        lea r14d, [rax + 2]
        mov ecx, 67108864
        sub ecx, dword[rbp - 72]
        cmp r14d, ecx
        ja objtool_LBB26_529
        mov rcx, qword[pack_debug_sections.packed]
        mov r13d, dword[rbp - 72]
        mov edx, r13d
        lea r12, [rcx + rdx]
        lea rdi, [rcx + rdx]
        add rdi, 2
        mov word[rdi - 2], 31278
        mov rsi, qword[rbx + 8*r15]
        inc rsi
        mov edx, eax
        call memcpy
        mov qword[rbx + 8*r15], r12
        add r13d, r14d
        mov dword[rbp - 72], r13d
        jmp objtool_LBB26_1157
objtool_LBB26_1116:
        mov rax, qword[rbp - 64]
        dec eax
        cmp eax, r12d
        cmovb r12d, eax
        sub r12d, dword[rbp - 96]
        cmp r12d, 8
        jb objtool_LBB26_1157
        mov rax, qword[rbp - 96]
        mov rcx, qword[rbp - 112]
        add rax, rcx
        mov qword[rbp - 176], rax
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + 8*r15]
        mov qword[rbp - 88], rax
        mov eax, 16384
        mov rcx, qword[rbp - 64]
        cmp ecx, eax
        cmovb eax, ecx
        mov ecx, 256
objtool_LBB26_1118:
        mov edx, ecx
        lea ecx, [rdx + rdx]
        mov qword[rbp - 80], rdx
        cmp edx, eax
        jb objtool_LBB26_1118
        mov eax, dword[rbp - 80]
        shl rax, 2
        xor ecx, ecx
objtool_LBB26_1120:
        cmp rax, rcx
        je objtool_LBB26_1122
        lea rdx, [encode_zlib.latest]
        mov byte[rcx + rdx], 0
        inc rcx
        jmp objtool_LBB26_1120
objtool_LBB26_1122:
        mov rcx, qword[rbp - 176]
        mov word[rcx], 376
        lea rax, [rcx + 2]
        mov qword[rbp - 280], rax
        mov eax, r12d
        add rax, rcx
        add rax, -4
        mov qword[rbp - 272], rax
        and qword[rbp - 264], 0
        lea rdi, [rbp - 280]
        push 3
        pop rdx
        mov esi, edx
        call send_bits
        test eax, eax
        je objtool_LBB26_1157
        mov rax, qword[rbp - 80]
        dec eax
        mov qword[rbp - 80], rax
        xor eax, eax
        mov qword[rbp - 56], rax
objtool_LBB26_1124:
        mov rcx, qword[rbp - 64]
        sub ecx, dword[rbp - 56]
        jbe objtool_LBB26_1150
        mov eax, dword[rbp - 56]
        cmp ecx, 2
        jbe objtool_LBB26_1131
        mov rsi, qword[rbp - 56]
        lea r14d, [rsi + 1]
        mov rdi, qword[rbp - 88]
        movzx edx, word[rdi + rax]
        add esi, 2
        movzx esi, byte[rdi + rsi]
        shl esi, 16
        or esi, edx
        imul esi, esi, -1640531535
        shr esi, 8
        and esi, dword[rbp - 80]
        lea rdi, [encode_zlib.latest]
        mov edx, dword[rdi + 4*rsi]
        mov dword[rdi + 4*rsi], r14d
        test edx, edx
        je objtool_LBB26_1132
        mov esi, r14d
        sub esi, edx
        mov dword[rbp - 136], esi
        cmp esi, 32768
        ja objtool_LBB26_1132
        mov esi, 258
        cmp ecx, esi
        cmovae ecx, esi
        mov rsi, rcx
        push -1
        pop rdi
        mov r12d, edi
objtool_LBB26_1129:
        sub rsi, 1
        jb objtool_LBB26_1134
        mov rdi, qword[rbp - 56]
        add edi, r12d
        inc edi
        mov r9, qword[rbp - 88]
        mov dil, byte[r9 + rdi]
        lea r8d, [rdx + r12]
        inc r12d
        cmp dil, byte[r9 + r8]
        je objtool_LBB26_1129
        jmp objtool_LBB26_1135
objtool_LBB26_1131:
        mov rcx, qword[rbp - 56]
        inc ecx
        mov r14d, ecx
objtool_LBB26_1132:
        mov rcx, qword[rbp - 88]
        movzx esi, byte[rcx + rax]
        lea rdi, [rbp - 280]
        call send_literal
        mov ecx, r14d
        mov qword[rbp - 56], rcx
objtool_LBB26_1133:
        test eax, eax
        jne objtool_LBB26_1124
        jmp objtool_LBB26_1157
objtool_LBB26_1134:
        mov r12d, ecx
objtool_LBB26_1135:
        cmp r12d, 3
        jb objtool_LBB26_1132
        xor eax, eax
objtool_LBB26_1137:
        cmp rax, 28
        je objtool_LBB26_1140
        lea rdx, [rax + 1]
        lea rcx, [send_match.lengths]
        cmp word[rcx + 2*rax + 2], r12w
        mov rax, rdx
        mov qword[rbp - 160], rdx
        jbe objtool_LBB26_1137
        mov rax, qword[rbp - 160]
        dec eax
        jmp objtool_LBB26_1141
objtool_LBB26_1140:
        push 28
        pop rax
objtool_LBB26_1141:
        mov qword[rbp - 160], rax
        xor r14d, r14d
objtool_LBB26_1142:
        cmp r14, 29
        je objtool_LBB26_1145
        lea rax, [send_match.distances]
        movzx eax, word[rax + 2*r14 + 2]
        inc r14
        cmp dword[rbp - 136], eax
        jae objtool_LBB26_1142
        dec r14d
        jmp objtool_LBB26_1146
objtool_LBB26_1145:
        push 29
        pop rax
        mov r14d, eax
objtool_LBB26_1146:
        mov rax, qword[rbp - 160]
        lea esi, [rax + 257]
        lea rdi, [rbp - 280]
        call send_literal
        test eax, eax
        je objtool_LBB26_1157
        mov rdi, qword[rbp - 160]
        mov eax, edi
        lea rcx, [send_match.lengths]
        movzx eax, word[rcx + 2*rax]
        mov esi, r12d
        sub esi, eax
        mov edx, edi
        shr edx, 2
        dec edx
        cmp edi, 28
        mov eax, 0
        cmove edx, eax
        cmp edi, 8
        cmovb edx, eax
        lea rdi, [rbp - 280]
        call send_bits
        test eax, eax
        je objtool_LBB26_1157
        lea rdi, [rbp - 280]
        mov esi, r14d
        push 5
        pop rdx
        call send_code
        test eax, eax
        je objtool_LBB26_1157
        mov eax, r14d
        lea rcx, [send_match.distances]
        movzx eax, word[rcx + 2*rax]
        mov esi, dword[rbp - 136]
        sub esi, eax
        mov edx, r14d
        shr edx, 1
        dec edx
        cmp r14d, 4
        mov eax, 0
        cmovb edx, eax
        lea rdi, [rbp - 280]
        call send_bits
        test eax, eax
        cmove r12d, eax
        add r12d, dword[rbp - 56]
        mov qword[rbp - 56], r12
        jmp objtool_LBB26_1133
objtool_LBB26_1150:
        lea rdi, [rbp - 280]
        mov esi, 256
        call send_literal
        test eax, eax
        je objtool_LBB26_1157
        xor edx, edx
        sub edx, dword[rbp - 260]
        and edx, 7
        lea rdi, [rbp - 280]
        xor esi, esi
        call send_bits
        test eax, eax
        je objtool_LBB26_1157
        mov esi, dword[rbp - 64]
        xor ecx, ecx
        push 1
        pop rax
        xor edx, edx
objtool_LBB26_1153:
        cmp rsi, rcx
        je objtool_LBB26_1155
        mov rdi, qword[rbp - 88]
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
        jmp objtool_LBB26_1153
objtool_LBB26_1155:
        mov rcx, qword[rbp - 280]
        mov byte[rcx], dh
        mov byte[rcx + 1], dl
        mov byte[rcx + 2], ah
        mov byte[rcx + 3], al
        sub ecx, dword[rbp - 176]
        add ecx, 4
        je objtool_LBB26_1157
        mov rax, qword[payload]
        mov qword[rbp - 56], rax
        add ecx, dword[rbp - 96]
        mov qword[rbp - 88], rcx
        jmp objtool_LBB26_1109
objtool_LBB26_1157:
        inc r15
        jmp objtool_LBB26_1093
objtool_LBB26_1158:
        cmp dword[stride], 0
        je objtool_LBB26_1164
        cmp dword[input_format], 1
        je objtool_LBB26_1164
        mov rax, qword[new_index]
        mov ecx, dword[symtab]
        mov ecx, dword[rax + 4*rcx]
        mov rdx, qword[new_sections]
        mov qword[rbp - 64], rdx
        test rcx, rcx
        je objtool_LBB26_1165
        shl rcx, 6
        mov rdx, qword[rbp - 64]
        cmp qword[rdx + rcx + 32], 25
        jb objtool_LBB26_1165
        lea rax, [objtool_L_str_294]
        jmp objtool_LBB26_1163
objtool_LBB26_1164:
        mov rax, qword[new_sections]
        mov qword[rbp - 64], rax
        mov rax, qword[new_index]
objtool_LBB26_1165:
        mov ecx, dword[shstrings]
        mov ebx, dword[rax + 4*rcx]
        cmp ecx, dword[strtab]
        jne objtool_LBB26_1167
        mov ecx, dword[symtab]
        cmp dword[rax + 4*rcx], 0
        jne objtool_LBB26_1168
objtool_LBB26_1167:
        mov eax, dword[used]
        mov rcx, rbx
        shl rcx, 6
        mov rdx, qword[rbp - 64]
        mov qword[rdx + rcx + 24], rax
        lea rdi, [objtool_L_str_258]
        call add_string
        test eax, eax
        js objtool_LBB26_529
objtool_LBB26_1168:
        shl rbx, 6
        mov rax, qword[rbp - 64]
        mov qword[rbp - 120], rbx
        add rax, rbx
        add rax, 24
        mov qword[rbp - 48], rax
        push 1
        pop rbx
        mov eax, dword[sec_count]
        mov dword[rbp - 72], eax
objtool_LBB26_1169:
        mov eax, dword[rbp - 72]
        cmp rbx, rax
        jae objtool_LBB26_1195
        mov rax, qword[new_index]
        mov eax, dword[rax + 4*rbx]
        mov qword[rbp - 56], rax
        test rax, rax
        je objtool_LBB26_1188
        mov r13, qword[sections]
        mov rax, rbx
        shl rax, 6
        cmp dword[r13 + rax + 4], 4
        mov r15d, ebx
        jne objtool_LBB26_1173
        mov r15d, dword[r13 + rax + 44]
objtool_LBB26_1173:
        mov edi, r15d
        call prefix_for
        mov r12, rax
        mov eax, r15d
        cmp rbx, rax
        jne objtool_LBB26_1175
objtool_LBB26_1174:
        mov r15, qword[names]
        mov rsi, qword[r15 + 8*rbx]
        mov rdi, r12
        call add_prefixed
        mov dword[rbp - 88], eax
        jmp objtool_LBB26_1184
objtool_LBB26_1175:
        mov r14, rax
        test r12, r12
        je objtool_LBB26_1177
        cmp byte[r12], 0
        jne objtool_LBB26_1182
objtool_LBB26_1177:
        cmp dword[debug_mode], 0
        je objtool_LBB26_1180
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r14]
        lea rsi, [objtool_L_str_266]
        call starts
        test eax, eax
        jne objtool_LBB26_1182
        mov rax, qword[payload]
        mov ecx, dword[shstrings]
        mov r15, qword[rax + 8*rcx]
        mov rax, r14
        shl rax, 6
        mov r13d, dword[r13 + rax]
        lea rdi, [r15 + r13]
        lea rsi, [objtool_L_str_266]
        call starts
        test eax, eax
        jne objtool_LBB26_1182
        jmp objtool_LBB26_1181
objtool_LBB26_1180:
        mov rax, qword[payload]
        mov ecx, dword[shstrings]
        mov r15, qword[rax + 8*rcx]
        mov rax, r14
        shl rax, 6
        mov r13d, dword[r13 + rax]
objtool_LBB26_1181:
        add r13, r15
        push 2
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        je objtool_LBB26_1174
objtool_LBB26_1182:
        push 5
        pop rdi
        push 1
        pop rsi
        call reserve
        mov dword[rbp - 88], eax
        test eax, eax
        js objtool_LBB26_529
        mov eax, dword[sec_count]
        mov dword[rbp - 72], eax
        mov edi, dword[rbp - 88]
        add rdi, qword[result_bytes]
        lea rsi, [objtool_L_str_297]
        push 5
        pop rdx
        call memcpy
        mov r15, qword[names]
        mov rsi, qword[r15 + 8*r14]
        mov rdi, r12
        call add_prefixed
objtool_LBB26_1184:
        test eax, eax
        js objtool_LBB26_529
        mov eax, dword[original_count]
        cmp rbx, rax
        jae objtool_LBB26_1189
        mov rax, qword[new_sections]
        mov qword[rbp - 80], rax
objtool_LBB26_1187:
        mov rax, qword[rbp - 48]
        mov ecx, dword[rbp - 88]
        sub ecx, dword[rax]
        mov rax, qword[rbp - 56]
        shl rax, 6
        mov rdx, qword[rbp - 80]
        mov dword[rdx + rax], ecx
objtool_LBB26_1188:
        inc rbx
        jmp objtool_LBB26_1169
objtool_LBB26_1189:
        mov eax, dword[shndx]
        cmp rbx, rax
        je objtool_LBB26_1192
        mov rcx, qword[new_index]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB26_1192
        mov rdi, qword[r15 + 8*rbx]
        mov rsi, qword[r15 + 8*rax]
        call same
        test eax, eax
        jne objtool_LBB26_529
objtool_LBB26_1192:
        mov r12, qword[result_bytes]
        mov rax, qword[new_sections]
        mov qword[rbp - 80], rax
        lea r13, [rax + 64]
        xor r14d, r14d
objtool_LBB26_1193:
        inc r14
        cmp r14, qword[rbp - 56]
        jae objtool_LBB26_1187
        mov rdi, qword[r15 + 8*rbx]
        mov rax, qword[rbp - 48]
        mov rax, qword[rax]
        add rax, r12
        mov esi, dword[r13]
        add r13, 64
        add rsi, rax
        call same
        test eax, eax
        je objtool_LBB26_1193
        jmp objtool_LBB26_529
objtool_LBB26_1195:
        mov eax, dword[used]
        mov rcx, qword[rbp - 48]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 120]
        mov qword[rcx + rdx + 32], rax
        push 1
        pop rax
        mov qword[rbp - 48], rax
objtool_LBB26_1196:
        mov eax, dword[rbp - 72]
        cmp qword[rbp - 48], rax
        jae objtool_LBB26_1256
        mov rax, qword[new_index]
        mov rcx, qword[rbp - 48]
        mov ebx, dword[rax + 4*rcx]
        test rbx, rbx
        je objtool_LBB26_1208
        mov eax, dword[strtab]
        cmp qword[rbp - 48], rax
        je objtool_LBB26_1208
        mov eax, dword[shstrings]
        cmp qword[rbp - 48], rax
        je objtool_LBB26_1208
        mov r14, qword[new_sections]
        shl rbx, 6
        mov eax, dword[r14 + rbx + 4]
        cmp eax, 8
        je objtool_LBB26_1203
        mov edi, 0
        cmp eax, 1879002115
        je objtool_LBB26_1204
        mov rdi, qword[r14 + rbx + 32]
        jmp objtool_LBB26_1204
objtool_LBB26_1203:
        xor edi, edi
objtool_LBB26_1204:
        mov rsi, qword[r14 + rbx + 48]
        call reserve
        test eax, eax
        js objtool_LBB26_529
        mov r12d, eax
        mov eax, eax
        mov qword[r14 + rbx + 24], rax
        add rax, qword[result_bytes]
        mov qword[rbp - 56], rax
        mov eax, dword[symtab]
        cmp qword[rbp - 48], rax
        jne objtool_LBB26_1209
        mov rsi, qword[new_symbols]
objtool_LBB26_1207:
        mov rdx, qword[r14 + rbx + 32]
        mov rdi, qword[rbp - 56]
        call memcpy
objtool_LBB26_1208:
        inc qword[rbp - 48]
        mov eax, dword[sec_count]
        mov dword[rbp - 72], eax
        jmp objtool_LBB26_1196
objtool_LBB26_1209:
        mov ecx, dword[shndx]
        cmp qword[rbp - 48], rcx
        jne objtool_LBB26_1213
        mov rcx, qword[r14 + rbx + 32]
        xor edx, edx
objtool_LBB26_1211:
        cmp rcx, rdx
        je objtool_LBB26_1219
        mov rsi, qword[rbp - 56]
        mov byte[rsi + rdx], 0
        inc rdx
        jmp objtool_LBB26_1211
objtool_LBB26_1213:
        lea rax, [r14 + rbx]
        add rax, 4
        mov eax, dword[rax]
        cmp eax, 1879002115
        je objtool_LBB26_1230
        cmp eax, 17
        je objtool_LBB26_1237
        cmp eax, 4
        jne objtool_LBB26_1243
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov r12, qword[rax + 8*rcx]
        add rbx, r14
        add rbx, 32
        xor r14d, r14d
        mov r13, qword[sym_index]
        xor eax, eax
objtool_LBB26_1217:
        mov r15d, eax
        mov rax, qword[rbx]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r15
        jbe objtool_LBB26_1208
        imul rax, r15, 24
        movups xmm0, dqword[r12 + rax]
        movaps dqword[rbp - 560], xmm0
        mov rax, qword[r12 + rax + 16]
        mov qword[rbp - 544], rax
        mov rax, qword[rbp - 552]
        shr rax, 32
        mov eax, dword[r13 + 4*rax]
        mov dword[rbp - 548], eax
        mov edi, r14d
        add rdi, qword[rbp - 56]
        lea rsi, [rbp - 560]
        push 24
        pop rdx
        call memcpy
        lea eax, [r15 + 1]
        add r14d, 24
        jmp objtool_LBB26_1217
objtool_LBB26_1219:
        mov rcx, qword[payload]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 72], rax
        mov ebx, dword[symcount]
        mov r12, qword[sym_index]
        mov r15, qword[new_symbols]
        mov rax, qword[new_index]
        mov qword[rbp - 88], rax
        push 1
        pop r14
objtool_LBB26_1220:
        cmp r14, rbx
        jae objtool_LBB26_1225
        mov r13d, dword[r12 + 4*r14]
        test r13, r13
        je objtool_LBB26_1224
        imul rax, r13, 24
        cmp word[r15 + rax + 6], -1
        jne objtool_LBB26_1224
        shl r13d, 2
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        call symbol_section
        mov eax, eax
        mov rcx, qword[rbp - 88]
        mov eax, dword[rcx + 4*rax]
        mov rcx, qword[rbp - 56]
        mov dword[rcx + r13], eax
objtool_LBB26_1224:
        inc r14
        jmp objtool_LBB26_1220
objtool_LBB26_1225:
        mov eax, dword[add_count]
        imul rax, rax, 48
        xor ecx, ecx
objtool_LBB26_1226:
        cmp rax, rcx
        je objtool_LBB26_1208
        lea rdx, [additions]
        mov edx, dword[rcx + rdx + 36]
        cmp edx, 65280
        jb objtool_LBB26_1229
        lea rsi, [additions]
        mov esi, dword[rcx + rsi + 44]
        shl esi, 2
        mov rdi, qword[rbp - 56]
        mov dword[rdi + rsi], edx
objtool_LBB26_1229:
        add rcx, 48
        jmp objtool_LBB26_1226
objtool_LBB26_1230:
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 560], rax
        add rbx, r14
        add rbx, 32
        mov r13, qword[rbx]
        add r13, rax
objtool_LBB26_1231:
        cmp rax, r13
        jae objtool_LBB26_1255
        mov r14, qword[sym_index]
        lea rdi, [rbp - 560]
        mov rsi, r13
        call addrsig_next
        mov eax, eax
        mov r14d, dword[r14 + 4*rax]
objtool_LBB26_1233:
        test r14d, r14d
        je objtool_LBB26_1236
        push 1
        pop rdi
        mov rsi, rdi
        call reserve
        test eax, eax
        js objtool_LBB26_529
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
        jmp objtool_LBB26_1233
objtool_LBB26_1236:
        mov rax, qword[rbp - 560]
        jmp objtool_LBB26_1231
objtool_LBB26_1237:
        mov rax, qword[sym_index]
        mov ecx, dword[r14 + rbx + 44]
        mov eax, dword[rax + 4*rcx]
        mov dword[r14 + rbx + 44], eax
        test eax, eax
        je objtool_LBB26_529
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
objtool_LBB26_1239:
        mov esi, esi
        mov edi, edx
        cmp qword[rax], rsi
        jbe objtool_LBB26_1248
        mov r8, qword[rbp - 48]
        mov r8, qword[r12 + 8*r8]
        mov r8d, dword[r8 + rsi]
        mov r8d, dword[rcx + 4*r8]
        test r8d, r8d
        je objtool_LBB26_1242
        mov r9, qword[rbp - 56]
        mov dword[r9 + rdi], r8d
        add edx, 4
objtool_LBB26_1242:
        add esi, 4
        jmp objtool_LBB26_1239
objtool_LBB26_1243:
        cmp dword[reverse_group], 0
        jne objtool_LBB26_1249
        cmp dword[stride], 0
        jne objtool_LBB26_1249
        test byte[padding], 1
        jne objtool_LBB26_1249
objtool_LBB26_1246:
        cmp eax, 8
        je objtool_LBB26_1208
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rax + 8*rcx]
        jmp objtool_LBB26_1207
objtool_LBB26_1248:
        cmp qword[r14 + rbx + 32], rdi
        je objtool_LBB26_1208
        jmp objtool_LBB26_529
objtool_LBB26_1249:
        cmp eax, 1
        jne objtool_LBB26_1246
        mov ecx, dword[original_count]
        cmp qword[rbp - 48], rcx
        jae objtool_LBB26_1246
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
        jbe objtool_LBB26_1208
        mov dl, byte[gap_byte]
objtool_LBB26_1253:
        cmp rcx, rax
        je objtool_LBB26_1208
        mov rsi, qword[rbp - 56]
        mov byte[rsi + rax], dl
        inc rax
        jmp objtool_LBB26_1253
objtool_LBB26_1255:
        mov eax, dword[used]
        sub eax, r12d
        mov qword[rbx], rax
        jmp objtool_LBB26_1208
objtool_LBB26_1256:
        mov r14, qword[rbp - 144]
        shl r14d, 6
        push 8
        pop rsi
        mov rdi, r14
        call reserve
        test eax, eax
        js objtool_LBB26_529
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
        jne objtool_LBB26_1259
        mov dword[r12 + 40], eax
objtool_LBB26_1259:
        xor eax, eax
        mov rcx, qword[rbp - 144]
        cmp ecx, 65280
        cmovb eax, ecx
        mov word[hdr+60], ax
        test ax, ax
        jne objtool_LBB26_1261
        mov eax, dword[rbp - 144]
        mov qword[r12 + 32], rax
objtool_LBB26_1261:
        mov rbx, qword[result_bytes]
        lea rsi, [hdr]
        push 64
        pop rdx
        mov rdi, rbx
        call memcpy
        add r15, rbx
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        call memcpy
        jmp objtool_LBB26_377
objtool_LBB26_1262:
        cmp dword[stride], 0
        je objtool_LBB26_1265
        cmp dword[rbp - 184], 0
        je objtool_LBB26_1265
        lea rax, [objtool_L_str_294]
        jmp objtool_LBB26_345
objtool_LBB26_1265:
        mov rax, qword[rbp - 184]
        imul eax, dword[rbp - 48]
        mov qword[rbp - 64], rax
        lea edi, [rax + 4]
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_13
        mov r12d, eax
        mov rsi, qword[result_bytes]
        mov rcx, qword[rbp - 72]
        mov ebx, eax
        mov byte[rsi + rcx], bl
        mov byte[rsi + rcx + 1], bh
        shr eax, 16
        mov byte[rsi + rcx + 2], al
        mov eax, r12d
        shr eax, 24
        mov byte[rsi + rcx + 3], al
        mov rdx, qword[rbp - 184]
        mov byte[rsi + rcx + 4], dl
        mov byte[rsi + rcx + 5], dh
        mov eax, edx
        shr eax, 16
        mov byte[rsi + rcx + 6], al
        mov eax, edx
        shr eax, 24
        mov r13, rsi
        mov byte[rsi + rcx + 7], al
        mov rax, qword[rbp - 64]
        add eax, r12d
        mov qword[rbp - 64], rax
        push 1
        pop r15
        mov ebx, dword[original_count]
objtool_LBB26_1267:
        mov eax, ebx
        cmp r15, rax
        jae objtool_LBB26_1279
        mov rax, qword[coff_index]
        mov eax, dword[rax + 4*r15]
        test eax, eax
        je objtool_LBB26_1278
        mov ecx, dword[coff_header]
        add r13, rcx
        imul r14d, eax, 40
        add r14d, -40
        add r14, r13
        mov edi, r15d
        call prefix_for
        mov rcx, qword[names]
        mov rdx, qword[rcx + 8*r15]
        mov rdi, r14
        mov rsi, rax
        mov rcx, qword[rbp - 64]
        push 1
        pop r8
        call coff_put_name
        test eax, eax
        je objtool_LBB26_13
        mov ebx, dword[original_count]
        mov rdi, qword[result_bytes]
        mov esi, dword[used]
        mov ecx, dword[coff_header]
        add ecx, dword[rbp - 144]
        mov r13, rdi
        mov rdx, r14
        lea r8, [rbp - 560]
        lea r9, [rbp - 280]
        call relocation_table
        test eax, eax
        je objtool_LBB26_13
        mov edx, dword[rbp - 280]
        mov eax, dword[rbp - 560]
        mov rcx, r13
        add rax, r13
        mov rcx, qword[sym_index]
        imul rdx, rdx, 10
        xor esi, esi
objtool_LBB26_1272:
        cmp rdx, rsi
        je objtool_LBB26_1278
        mov edi, esi
        and edi, -2
        movzx r8d, word[rax + rdi + 8]
        test r8d, r8d
        je objtool_LBB26_1277
        cmp r8d, 15
        je objtool_LBB26_1277
        mov r8d, dword[rax + rdi + 4]
        mov r8d, dword[rcx + 4*r8]
        cmp r8d, dword[rbp - 184]
        jae objtool_LBB26_13
        mov dword[rax + rdi + 4], r8d
objtool_LBB26_1277:
        add rsi, 10
        jmp objtool_LBB26_1272
objtool_LBB26_1278:
        inc r15
        jmp objtool_LBB26_1267
objtool_LBB26_1279:
        mov eax, r12d
        mov qword[rbp - 160], rax
        xor eax, eax
        mov qword[rbp - 72], rax
objtool_LBB26_1280:
        mov rax, qword[rbp - 72]
        cmp eax, dword[rbp - 56]
        jae objtool_LBB26_1320
        mov r14, qword[rbp - 72]
        mov rax, qword[rbp - 48]
        imul r14d, eax
        add r14, qword[rbp - 104]
        cmp rax, 20
        jne objtool_LBB26_1283
        mov eax, dword[r14 + 12]
        jmp objtool_LBB26_1284
objtool_LBB26_1283:
        movzx eax, word[r14 + 12]
objtool_LBB26_1284:
        mov dword[rbp - 144], eax
        mov rax, qword[rbp - 88]
        movzx eax, byte[r14 + rax]
        mov qword[rbp - 128], rax
        mov rax, qword[sym_index]
        mov ecx, dword[rbp - 72]
        mov r15d, dword[rax + 4*rcx]
        cmp r15d, dword[rbp - 184]
        jae objtool_LBB26_1318
        mov rax, qword[rbp - 112]
        mov bl, byte[r14 + rax]
        mov rcx, qword[result_bytes]
        mov rax, qword[rbp - 160]
        mov qword[rbp - 200], rcx
        add rax, rcx
        mov rcx, qword[rbp - 48]
        imul r15d, ecx
        add r15, rax
        mov r13, qword[rbp - 128]
        lea edx, [r13 + 1]
        imul edx, ecx
        mov rdi, r15
        mov rsi, r14
        call memcpy
        mov rdi, r14
        mov rsi, qword[rbp - 120]
        mov rdx, qword[rbp - 96]
        lea rcx, [rbp - 560]
        call coff_symbol
        mov r14, rax
        mov rdi, rax
        call output_name
        mov r12, rax
        test r13d, r13d
        setne al
        mov r13d, ebx
        cmp bl, 3
        sete cl
        and cl, al
        mov ebx, dword[rbp - 144]
        mov byte[rbp - 136], cl
        cmp cl, 1
        jne objtool_LBB26_1288
        cmp qword[symbol_prefix], 0
        jne objtool_LBB26_1288
        push 6
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        je objtool_LBB26_1304
objtool_LBB26_1288:
        xor esi, esi
objtool_LBB26_1289:
        test r12, r12
        je objtool_LBB26_13
        mov rdi, r15
        mov rdx, r12
        mov rcx, qword[rbp - 64]
        xor r8d, r8d
        call coff_put_name
        test eax, eax
        je objtool_LBB26_13
        cmp byte[rbp - 128], 0
        je objtool_LBB26_1295
        cmp r13b, 105
        jne objtool_LBB26_1295
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 48]
        mov ecx, dword[r15 + rcx]
        mov eax, dword[rax + 4*rcx]
        cmp eax, dword[rbp - 184]
        jae objtool_LBB26_13
        mov rcx, qword[rbp - 48]
        mov dword[r15 + rcx], eax
objtool_LBB26_1295:
        cmp dword[rbp - 144], 0
        je objtool_LBB26_1318
        mov ecx, dword[original_count]
        cmp dword[rbp - 144], ecx
        jae objtool_LBB26_1318
        mov rax, qword[coff_index]
        mov edx, dword[rax + 4*rbx]
        cmp dword[rbp - 48], 20
        jne objtool_LBB26_1299
        mov esi, edx
        shr esi, 16
        mov byte[r15 + 14], sil
        mov esi, edx
        shr esi, 24
        mov byte[r15 + 15], sil
objtool_LBB26_1299:
        mov word[r15 + 12], dx
        cmp byte[rbp - 136], 0
        je objtool_LBB26_1318
        add r15, qword[rbp - 48]
        cmp byte[extract_symbol], 1
        jne objtool_LBB26_1307
        push -12
        pop rdx
objtool_LBB26_1302:
        test rdx, rdx
        je objtool_LBB26_1308
        mov byte[r15 + rdx + 12], 0
        inc rdx
        jmp objtool_LBB26_1302
objtool_LBB26_1304:
        mov rax, qword[coff_original]
        mov rsi, qword[rax + 8*rbx]
        mov rdi, r14
        call same
        test eax, eax
        je objtool_LBB26_1288
        mov rax, qword[names]
        mov r12, qword[rax + 8*rbx]
        mov edi, dword[rbp - 144]
        call prefix_for
        cmp byte[short_coff_sections], 1
        jne objtool_LBB26_1319
        mov eax, dword[coff_header]
        mov rcx, qword[rbp - 200]
        add rcx, rax
        mov rax, qword[coff_index]
        imul esi, dword[rax + 4*rbx], 40
        add esi, -40
        add rsi, rcx
        mov rdi, r15
        push 8
        pop rdx
        call memcpy
        jmp objtool_LBB26_1295
objtool_LBB26_1307:
        mov edx, dword[coff_header]
        add rdx, qword[result_bytes]
        imul esi, dword[rax + 4*rbx], 40
        add esi, -40
        movzx edx, word[rsi + rdx + 32]
        mov word[r15 + 4], dx
objtool_LBB26_1308:
        movzx edx, word[r15 + 12]
        cmp dword[rbp - 48], 20
        jne objtool_LBB26_1310
        movzx esi, word[r15 + 16]
        shl esi, 16
        or edx, esi
objtool_LBB26_1310:
        mov sil, byte[r15 + 14]
        cmp sil, 5
        je objtool_LBB26_1312
        cmp edx, dword[rbp - 144]
        jne objtool_LBB26_1318
objtool_LBB26_1312:
        test edx, edx
        je objtool_LBB26_13
        cmp edx, ecx
        jae objtool_LBB26_13
        cmp edx, dword[rbp - 144]
        sete dil
        cmp sil, 5
        sete sil
        mov ecx, edx
        mov edx, dword[rax + 4*rcx]
        test edx, edx
        je objtool_LBB26_13
        and sil, dil
        jne objtool_LBB26_13
        mov word[r15 + 12], dx
        cmp dword[rbp - 48], 20
        jne objtool_LBB26_1318
        movzx eax, word[rax + 4*rcx + 2]
        mov word[r15 + 16], ax
objtool_LBB26_1318:
        mov rax, qword[rbp - 128]
        mov rcx, qword[rbp - 72]
        add ecx, eax
        inc ecx
        mov qword[rbp - 72], rcx
        jmp objtool_LBB26_1280
objtool_LBB26_1319:
        mov rsi, rax
        jmp objtool_LBB26_1289
objtool_LBB26_1320:
        mov rax, qword[result_bytes]
        mov rsi, qword[rbp - 64]
        mov ecx, esi
        mov edx, dword[used]
        sub edx, esi
        mov dword[rax + rcx], edx
        jmp objtool_LBB26_377
objtool_LBB26_1321:
        add rax, rcx
objtool_LBB26_1322:
        cmp rax, 65536
        jb objtool_LBB26_1324
        mov rcx, rax
        shr rcx, 16
        movzx eax, ax
        jmp objtool_LBB26_1321
objtool_LBB26_1324:
        add r14d, eax
        mov dword[rbx + 64], r14d
        jmp objtool_LBB26_377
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
        lea rsi, [objtool_L_str_215]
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
        ja objtool_LBB42_5
        mov ecx, dword[r15]
        cmp rcx, 8388608
        je objtool_LBB42_5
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
        je objtool_LBB42_4
        mov edi, dword[rbx]
        add rdi, r15
        lea rsi, [objtool_L_str_226]
        push 6
        pop rdx
        call memcpy
objtool_LBB42_4:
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
objtool_LBB42_5:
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
        je objtool_LBB43_2
        mov rbx, rcx
        push 8
        pop rdx
        mov rdi, rcx
        mov rsi, rax
        call memcpy
        mov byte[rbx + 8], 0
        jmp objtool_LBB43_3
objtool_LBB43_2:
        mov eax, dword[rax + 4]
        add rsi, rax
        xor ecx, ecx
        cmp eax, edx
        cmovae rsi, rcx
        cmp eax, 4
        cmovb rsi, rcx
        mov rbx, rsi
objtool_LBB43_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ar_store:
        push rbp
        mov rbp, rsp
        test edx, edx
        je objtool_LBB44_3
        mov dword[rdi], ecx
        cmp esi, 8
        jne objtool_LBB44_6
        and dword[rdi + 4], 0
        jmp objtool_LBB44_6
objtool_LBB44_3:
        cmp esi, 8
        jne objtool_LBB44_5
        and dword[rdi], 0
objtool_LBB44_5:
        mov eax, esi
        bswap ecx
        mov dword[rdi + rax - 4], ecx
objtool_LBB44_6:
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
        sub rsp, 88
        movzx eax, word[hdr+56]
        test eax, eax
        je objtool_LBB45_1
        cmp eax, 65535
        jne objtool_LBB45_4
        mov rax, qword[sections]
        mov eax, dword[rax + 44]
objtool_LBB45_4:
        xor ebx, ebx
        test eax, eax
        je objtool_LBB45_42
        mov rcx, qword[hdr+32]
        cmp rcx, 64
        jb objtool_LBB45_42
        cmp word[hdr+54], 56
        jne objtool_LBB45_42
        mov edx, dword[input_size]
        mov qword[rbp - 64], rdx
        sub rdx, rcx
        jb objtool_LBB45_42
        mov r15d, eax
        imul rax, r15, 56
        cmp rdx, rax
        jb objtool_LBB45_42
        mov r12, qword[new_symbols]
        mov r14, qword[source_bytes]
        mov dword[rbp - 44], 0
        mov r13b, byte[extract_symbol]
        push 1
        pop rbx
        xor eax, eax
        mov qword[rbp - 56], rax
objtool_LBB45_10:
        sub r15, 1
        jb objtool_LBB45_23
        mov rsi, qword[hdr+32]
        add rsi, r14
        lea rdi, [rbp - 120]
        push 56
        pop rdx
        call memcpy
        mov eax, dword[rbp - 120]
        mov ecx, eax
        and ecx, -2
        cmp ecx, 2
        sete cl
        test r13b, cl
        jne objtool_LBB45_43
        cmp eax, 1
        jne objtool_LBB45_22
        mov rdx, qword[rbp - 88]
        mov rax, qword[rbp - 80]
        cmp rdx, rax
        ja objtool_LBB45_43
        mov rcx, qword[rbp - 64]
        sub rcx, qword[rbp - 112]
        jb objtool_LBB45_43
        cmp rcx, rdx
        jb objtool_LBB45_43
        mov rcx, qword[rbp - 104]
        mov rsi, rcx
        add rsi, rax
        jb objtool_LBB45_43
        add rdx, qword[rbp - 96]
        jb objtool_LBB45_43
        test rax, rax
        je objtool_LBB45_22
        cmp dword[rbp - 56], 0
        je objtool_LBB45_21
        mov rax, qword[rbp - 56]
        dec eax
        imul rax, rax, 56
        mov rdx, qword[r12 + rax + 40]
        add rdx, qword[r12 + rax + 16]
        cmp rcx, rdx
        jb objtool_LBB45_43
objtool_LBB45_21:
        mov rcx, qword[rbp - 56]
        mov eax, ecx
        inc ecx
        mov qword[rbp - 56], rcx
        imul rax, rax, 56
        mov rcx, qword[rbp - 72]
        mov qword[r12 + rax + 48], rcx
        movups xmm0, dqword[rbp - 120]
        movups xmm1, dqword[rbp - 104]
        movups xmm2, dqword[rbp - 88]
        movups dqword[r12 + rax + 32], xmm2
        movups dqword[r12 + rax + 16], xmm1
        movups dqword[r12 + rax], xmm0
        cmp qword[rbp - 96], 0
        mov eax, dword[rbp - 44]
        cmovne eax, ebx
        mov dword[rbp - 44], eax
objtool_LBB45_22:
        add r14, 56
        jmp objtool_LBB45_10
objtool_LBB45_1:
        push 1
        pop rbx
        jmp objtool_LBB45_42
objtool_LBB45_43:
        xor ebx, ebx
objtool_LBB45_42:
        mov eax, ebx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB45_23:
        mov rcx, qword[rbp - 56]
        test ecx, ecx
        sete al
        or al, r13b
        test al, 1
        jne objtool_LBB45_42
        mov r15d, dword[original_count]
        mov rbx, qword[sections]
        cmp dword[rbp - 44], 0
        setne al
        cmp ecx, 1
        sete cl
        or cl, al
        mov byte[rbp - 64], cl
        push 1
        pop r13
objtool_LBB45_25:
        cmp r13, r15
        jae objtool_LBB45_41
        mov r14, r13
        shl r14, 6
        test byte[rbx + r14 + 8], 2
        je objtool_LBB45_40
        mov edi, r13d
        call raw_part
        test eax, eax
        je objtool_LBB45_40
        lea rax, [rbx + r14]
        add rax, 16
        xor ecx, ecx
        mov rdx, qword[rbp - 56]
objtool_LBB45_29:
        cmp ecx, edx
        jae objtool_LBB45_33
        lea esi, [rdx + rcx]
        shr esi, 1
        imul rdi, rsi, 56
        mov rdi, qword[r12 + rdi + 16]
        cmp rdi, qword[rax]
        ja objtool_LBB45_31
        inc esi
        mov ecx, esi
        jmp objtool_LBB45_29
objtool_LBB45_31:
        mov edx, esi
        jmp objtool_LBB45_29
objtool_LBB45_33:
        test ecx, ecx
        je objtool_LBB45_41
        mov ecx, ecx
        imul rcx, rcx, 56
        mov rsi, qword[rbx + r14 + 24]
        mov rdi, qword[r12 + rcx - 48]
        mov rdx, rsi
        sub rdx, rdi
        jb objtool_LBB45_41
        add rcx, r12
        mov r8, qword[rbx + r14 + 32]
        add rsi, r8
        add rdi, qword[rcx - 24]
        cmp rsi, rdi
        ja objtool_LBB45_41
        mov rsi, qword[rcx - 16]
        sub rsi, r8
        jb objtool_LBB45_41
        mov rdi, qword[rax]
        sub rdi, qword[rcx - 40]
        cmp rdi, rsi
        ja objtool_LBB45_41
        cmp byte[rbp - 64], 0
        je objtool_LBB45_40
        add rdx, qword[rcx - 32]
        mov qword[rax], rdx
objtool_LBB45_40:
        inc r13
        jmp objtool_LBB45_25
objtool_LBB45_41:
        xor ebx, ebx
        cmp r13, r15
        setae bl
        jmp objtool_LBB45_42
place_entry:
        push rbp
        mov rbp, rsp
        cmp byte[start_set], 1
        jne objtool_LBB46_2
        mov rax, qword[start_address]
        mov qword[rdi], rax
objtool_LBB46_2:
        mov rsi, qword[start_adjust]
        mov edx, dword[start_adjust+8]
        pop rbp
        jmp adjust
ihex_digit:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 48]
        cmp eax, 10
        jb objtool_LBB47_2
        or edi, 32
        lea eax, [rdi - 97]
        add edi, -87
        cmp eax, 6
        push -1
        pop rax
        cmovb eax, edi
objtool_LBB47_2:
        pop rbp
        ret
adjust:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        xor eax, eax
        cmp dl, 45
        jne objtool_LBB48_2
        sub rcx, rsi
        jb objtool_LBB48_4
objtool_LBB48_3:
        mov qword[rdi], rcx
        push 1
        pop rax
objtool_LBB48_4:
        pop rbp
        ret
objtool_LBB48_2:
        add rcx, rsi
        jae objtool_LBB48_3
        jmp objtool_LBB48_4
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
        je objtool_LBB49_37
        mov rax, qword[rbp - 88]
        mov qword[rbp - 48], rax
        shr rax, 32
        jne objtool_LBB49_37
        mov r13, qword[pad_to]
        mov rax, 4294967296
        cmp r13, rax
        ja objtool_LBB49_37
        mov r15, qword[new_symbols]
        mov ebx, r12d
        shr ebx, 1
objtool_LBB49_4:
        dec ebx
        cmp ebx, -1
        je objtool_LBB49_6
        mov rdi, r15
        mov esi, ebx
        mov edx, r12d
        call firmware_sift
        jmp objtool_LBB49_4
objtool_LBB49_6:
        mov ebx, r12d
        mov qword[rbp - 64], rbx
objtool_LBB49_7:
        cmp rbx, 1
        jbe objtool_LBB49_9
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
        jmp objtool_LBB49_7
objtool_LBB49_9:
        and dword[hex_window], 0
        cmp dword[hex_output], 5
        jne objtool_LBB49_15
        push 1
        pop rbx
        mov rax, qword[rbp - 48]
        mov rcx, r13
        lea r13, [rax + 1]
        cmp rcx, r13
        cmova r13, rcx
        test r12d, r12d
        je objtool_LBB49_12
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
objtool_LBB49_12:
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
        jbe objtool_LBB49_14
        mov dword[srec_chunk], eax
objtool_LBB49_14:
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
        je objtool_LBB49_37
objtool_LBB49_15:
        mov rax, qword[rbp - 64]
        shl rax, 4
        mov qword[rbp - 64], rax
        add rax, r15
        mov qword[rbp - 56], rax
        xor ebx, ebx
objtool_LBB49_16:
        cmp qword[rbp - 64], rbx
        je objtool_LBB49_26
        mov r12d, dword[r15 + rbx]
        cmp r12, r14
        jb objtool_LBB49_37
        mov ecx, dword[r15 + rbx + 4]
        mov r13, qword[r15 + rbx + 8]
        test rbx, rbx
        je objtool_LBB49_22
        test byte[gap_set], 1
        je objtool_LBB49_22
        mov rdx, r12
        sub rdx, r14
        jbe objtool_LBB49_22
        mov rdi, r14
        mov r14d, ecx
        xor esi, esi
        call firmware_range
        mov ecx, r14d
        test eax, eax
        je objtool_LBB49_37
objtool_LBB49_22:
        mov r14d, ecx
        mov edi, ecx
        call byte_size
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        je objtool_LBB49_24
        mov rsi, r13
        mov r13, qword[rbp - 56]
        mov rdi, r13
        mov edx, r14d
        mov r14d, eax
        call copy_bytes
        mov eax, r14d
objtool_LBB49_24:
        mov r14d, eax
        mov rdi, r12
        mov rsi, r13
        mov rdx, r14
        call firmware_range
        test eax, eax
        je objtool_LBB49_37
        add r14, r12
        add rbx, 16
        jmp objtool_LBB49_16
objtool_LBB49_26:
        mov rdx, qword[pad_to]
        sub rdx, r14
        jbe objtool_LBB49_28
        mov rdi, r14
        xor esi, esi
        call firmware_range
        test eax, eax
        je objtool_LBB49_37
objtool_LBB49_28:
        cmp dword[hex_output], 5
        jne objtool_LBB49_30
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
objtool_LBB49_30:
        cmp qword[rbp - 48], 0
        je objtool_LBB49_36
        mov rcx, qword[rbp - 48]
        mov eax, ecx
        bswap eax
        mov dword[rbp - 80], eax
        cmp rcx, 1048575
        ja objtool_LBB49_33
        shr ecx, 12
        and cl, -16
        mov byte[rbp - 80], cl
        mov byte[rbp - 79], 0
        push 3
        jmp objtool_LBB49_34
objtool_LBB49_33:
        push 5
objtool_LBB49_34:
        pop rdi
        lea rdx, [rbp - 80]
        push 4
        pop rcx
        xor esi, esi
        call ihex_record
        test eax, eax
        je objtool_LBB49_37
objtool_LBB49_36:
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
objtool_LBB49_37:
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
objtool_LBB50_1:
        lea r8d, [2*rsi + 1]
        mov ecx, esi
        cmp r8d, edx
        jae objtool_LBB50_7
        add esi, esi
        add esi, 2
        cmp esi, edx
        jae objtool_LBB50_4
        mov r9d, r8d
        shl r9, 4
        mov r9d, dword[rdi + r9]
        mov r10d, esi
        shl r10, 4
        cmp r9d, dword[rdi + r10]
        jb objtool_LBB50_5
objtool_LBB50_4:
        mov esi, r8d
objtool_LBB50_5:
        mov r8d, esi
        shl r8, 4
        cmp eax, dword[rdi + r8]
        jae objtool_LBB50_7
        add r8, rdi
        shl rcx, 4
        movups xmm0, dqword[r8]
        movups dqword[rdi + rcx], xmm0
        jmp objtool_LBB50_1
objtool_LBB50_7:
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
        je objtool_LBB51_3
        mov eax, edi
        xor edx, edx
        div ecx
        test edx, edx
        je objtool_LBB51_3
        lea rax, [objtool_L_str_252]
        mov qword[transform_error], rax
        mov edi, 67108865
        jmp objtool_LBB51_5
objtool_LBB51_3:
        mov ecx, dword[stride]
        test ecx, ecx
        je objtool_LBB51_5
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
objtool_LBB51_5:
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
        ja objtool_LBB52_7
        mov rbx, rcx
        mov r12d, esi
        mov dword[rbp - 44], edi
        mov qword[rbp - 56], r8
        lea edi, [2*r13 + 6]
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB52_7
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
objtool_LBB52_3:
        sub r15d, 1
        jb objtool_LBB52_4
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
        jmp objtool_LBB52_3
objtool_LBB52_4:
        mov esi, r8d
        xor ecx, ecx
objtool_LBB52_5:
        cmp rsi, rcx
        je objtool_LBB52_6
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
        jmp objtool_LBB52_5
objtool_LBB52_6:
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
objtool_LBB52_7:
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
        jne objtool_LBB53_19
        xor r12d, r12d
        test al, al
        jne objtool_LBB53_28
        mov eax, 67108864
        sub eax, dword[used]
        shr eax, 1
        cmp rax, rbx
        jb objtool_LBB53_28
        test r14, r14
        je objtool_LBB53_4
objtool_LBB53_7:
        test rbx, rbx
        je objtool_LBB53_8
        mov r12, r15
        shr r12, 16
        mov eax, dword[hex_window]
        cmp eax, r12d
        je objtool_LBB53_17
        and word[rbp - 42], 0
        cmp r12d, 15
        ja objtool_LBB53_12
        mov eax, r12d
        shl al, 4
        mov byte[rbp - 42], al
        push 2
        pop rcx
        mov edi, ecx
        xor esi, esi
        lea rdx, [rbp - 42]
        jmp objtool_LBB53_15
objtool_LBB53_12:
        dec eax
        cmp eax, 14
        ja objtool_LBB53_14
        push 2
        pop rcx
        mov edi, ecx
        xor esi, esi
        lea rdx, [rbp - 42]
        call ihex_record
        test eax, eax
        je objtool_LBB53_27
objtool_LBB53_14:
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
objtool_LBB53_15:
        call ihex_record
        test eax, eax
        je objtool_LBB53_27
        mov dword[hex_window], r12d
objtool_LBB53_17:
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
        je objtool_LBB53_28
        mov eax, r13d
        add r15, rax
        sub rbx, rax
        add rax, r14
        test r14, r14
        cmovne r14, rax
        jmp objtool_LBB53_7
objtool_LBB53_19:
        xor r12d, r12d
        test al, al
        jne objtool_LBB53_28
        mov eax, 67108864
        sub eax, dword[used]
        shr eax, 1
        cmp rax, rbx
        jb objtool_LBB53_28
        test r14, r14
        je objtool_LBB53_22
objtool_LBB53_25:
        test rbx, rbx
        je objtool_LBB53_8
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
        jne objtool_LBB53_25
objtool_LBB53_27:
        xor r12d, r12d
        jmp objtool_LBB53_28
objtool_LBB53_8:
        push 1
        pop r12
objtool_LBB53_28:
        mov eax, r12d
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB53_4:
        mov al, byte[gap_byte]
        xor ecx, ecx
objtool_LBB53_5:
        cmp rcx, 16
        je objtool_LBB53_7
        mov byte[rbp + rcx - 304], al
        inc rcx
        jmp objtool_LBB53_5
objtool_LBB53_22:
        mov al, byte[gap_byte]
        xor ecx, ecx
objtool_LBB53_23:
        cmp rcx, 252
        je objtool_LBB53_25
        mov byte[rbp + rcx - 304], al
        inc rcx
        jmp objtool_LBB53_23
copy_bytes:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, edx
        mov r9d, dword[stride]
        test r9d, r9d
        je objtool_LBB54_1
        mov r10d, dword[lane]
        mov r11d, dword[lane_width]
        mov ebx, dword[reverse_group]
objtool_LBB54_9:
        mov r14d, ecx
        sub r14d, r10d
        jbe objtool_LBB54_16
        cmp r11d, r14d
        cmovb r14d, r11d
        add r14d, r10d
        mov r8d, r10d
objtool_LBB54_11:
        cmp r8d, r14d
        jae objtool_LBB54_12
        mov edx, r8d
        test ebx, ebx
        je objtool_LBB54_15
        mov eax, r8d
        xor edx, edx
        div ebx
        lea eax, [rbx + r8]
        sub eax, edx
        not edx
        add edx, eax
objtool_LBB54_15:
        mov eax, edx
        mov al, byte[rsi + rax]
        mov byte[rdi], al
        inc rdi
        inc r8d
        jmp objtool_LBB54_11
objtool_LBB54_12:
        add r10d, r9d
        jmp objtool_LBB54_9
objtool_LBB54_1:
        mov eax, dword[reverse_group]
        test rax, rax
        je objtool_LBB54_17
        xor edx, edx
        push -1
        pop r8
objtool_LBB54_3:
        cmp edx, ecx
        jae objtool_LBB54_16
        mov r10, rax
        mov r9, rax
objtool_LBB54_5:
        sub r9, 1
        jb objtool_LBB54_6
        add r10d, r8d
        mov r10b, byte[rsi + r10]
        mov byte[rdi], r10b
        inc rdi
        mov r10, r9
        jmp objtool_LBB54_5
objtool_LBB54_6:
        add edx, eax
        add r8, rax
        jmp objtool_LBB54_3
objtool_LBB54_16:
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB54_17:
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
        js objtool_LBB55_1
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
objtool_LBB55_3:
        cmp rdx, rsi
        je objtool_LBB55_4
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
        jmp objtool_LBB55_3
objtool_LBB55_4:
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
        jmp objtool_LBB55_5
objtool_LBB55_1:
        xor eax, eax
objtool_LBB55_5:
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
        ja objtool_LBB56_7
        cmp rsi, 1
        adc rsi, 0
        mov ecx, dword[used]
        mov edx, 4294967295
        add rdx, rsi
        add rdx, rcx
        neg rsi
        and rsi, rdx
        cmp esi, 67108864
        ja objtool_LBB56_7
        mov edx, 67108864
        sub edx, esi
        cmp rdx, rdi
        jb objtool_LBB56_7
        push rbp
        mov rbp, rsp
        mov edx, ecx
        add rcx, qword[result_bytes]
        mov eax, esi
        sub eax, edx
        xor edx, edx
objtool_LBB56_4:
        cmp rax, rdx
        je objtool_LBB56_6
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB56_4
objtool_LBB56_6:
        mov eax, esi
        add eax, edi
        mov dword[used], eax
        mov eax, esi
        pop rbp
objtool_LBB56_7:
        ret
section_tables:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[sec_count]
        mov eax, dword[add_count]
        cmp byte[editing], 0
        jne objtool_LBB57_2
        test eax, eax
        je objtool_LBB57_3
objtool_LBB57_2:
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
objtool_LBB57_3:
        imul edi, ebx, 161
        call section_workspace
        test eax, eax
        je objtool_LBB57_4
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
objtool_LBB57_6:
        cmp rdi, 64
        je objtool_LBB57_8
        mov byte[rsi + rdi], 0
        inc rdi
        jmp objtool_LBB57_6
objtool_LBB57_8:
        lea rcx, [rcx + 8*rcx]
        xor esi, esi
objtool_LBB57_9:
        cmp rcx, rsi
        je objtool_LBB57_11
        mov byte[rdx + rsi], 0
        inc rsi
        jmp objtool_LBB57_9
objtool_LBB57_11:
        and qword[rax], 0
        push 1
        pop rax
        jmp objtool_LBB57_12
objtool_LBB57_4:
        xor eax, eax
objtool_LBB57_12:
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
        jb objtool_LBB58_5
        xor ebx, ebx
        cmp edi, 169449922
        ja objtool_LBB58_6
        mov rax, qword[section_workspace.large]
        test rax, rax
        jne objtool_LBB58_4
        mov edi, 169449922
        call workspace
        mov qword[section_workspace.large], rax
        test rax, rax
        je objtool_LBB58_6
objtool_LBB58_4:
        mov qword[sections], rax
objtool_LBB58_5:
        mov ebx, r14d
objtool_LBB58_6:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
strings:
        xor eax, eax
        cmp dword[sec_count], edi
        jbe objtool_LBB59_6
        push rbp
        mov rbp, rsp
        mov rdx, qword[sections]
        mov ecx, edi
        mov rsi, rcx
        shl rsi, 6
        cmp dword[rdx + rsi + 4], 3
        jne objtool_LBB59_5
        mov rdx, qword[rdx + rsi + 32]
        test rdx, rdx
        je objtool_LBB59_5
        mov rsi, qword[payload]
        mov rcx, qword[rsi + 8*rcx]
        cmp byte[rcx], 0
        jne objtool_LBB59_5
        xor eax, eax
        cmp byte[rcx + rdx - 1], 0
        sete al
objtool_LBB59_5:
        pop rbp
objtool_LBB59_6:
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
        jae objtool_LBB60_2
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB60_2:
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
objtool_LBB61_1:
        cmp ecx, 21
        ja objtool_LBB61_2
        mov rdx, qword[rdi]
        cmp rdx, rsi
        jae objtool_LBB61_2
        lea r8, [rdx + 1]
        mov qword[rdi], r8
        movzx edx, byte[rdx]
        mov r8d, edx
        and r8d, 127
        shl r8d, cl
        or eax, r8d
        add ecx, 7
        test dl, dl
        js objtool_LBB61_1
        jmp objtool_LBB61_5
objtool_LBB61_2:
        xor eax, eax
objtool_LBB61_5:
        pop rbp
        ret
reloc_width:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 19]
        cmp eax, 5
        jb objtool_LBB62_21
        lea eax, [rdi - 27]
        cmp eax, 5
        jb objtool_LBB62_20
        lea eax, [rdi - 2]
        cmp eax, 3
        jb objtool_LBB62_21
        lea eax, [rdi - 6]
        cmp eax, 3
        jb objtool_LBB62_20
        lea eax, [rdi - 9]
        cmp eax, 3
        jb objtool_LBB62_21
        lea eax, [rdi - 16]
        cmp eax, 3
        jb objtool_LBB62_20
        lea eax, [rdi - 41]
        cmp eax, 3
        jb objtool_LBB62_21
        lea eax, [rdi - 12]
        cmp eax, 2
        jb objtool_LBB62_25
        lea eax, [rdi - 14]
        cmp eax, 2
        jb objtool_LBB62_24
        lea eax, [rdi - 24]
        cmp eax, 2
        jb objtool_LBB62_20
        lea eax, [rdi - 37]
        cmp eax, 2
        jb objtool_LBB62_20
        xor eax, eax
        test edi, edi
        je objtool_LBB62_23
        cmp edi, 1
        je objtool_LBB62_20
        cmp edi, 26
        je objtool_LBB62_21
        cmp edi, 32
        je objtool_LBB62_21
        cmp edi, 33
        je objtool_LBB62_20
        cmp edi, 34
        je objtool_LBB62_21
        cmp edi, 35
        je objtool_LBB62_23
        cmp edi, 36
        jne objtool_LBB62_26
        push 16
        jmp objtool_LBB62_22
objtool_LBB62_20:
        push 8
        jmp objtool_LBB62_22
objtool_LBB62_21:
        push 4
objtool_LBB62_22:
        pop rax
objtool_LBB62_23:
        pop rbp
        ret
objtool_LBB62_24:
        push 1
        jmp objtool_LBB62_22
objtool_LBB62_25:
        push 2
        jmp objtool_LBB62_22
objtool_LBB62_26:
        mov eax, 67108865
        jmp objtool_LBB62_23
symbol_section:
        mov eax, esi
        imul rax, rax, 24
        movzx eax, word[rdi + rax + 6]
        cmp ax, -1
        je objtool_LBB63_1
        xor ecx, ecx
        cmp ax, -256
        cmovae eax, ecx
        movzx eax, ax
        ret
objtool_LBB63_1:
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
        jne objtool_LBB64_11
        cmp byte[only], 1
        jne objtool_LBB64_3
        xor r14d, r14d
        xor edi, edi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB64_11
objtool_LBB64_3:
        lea rsi, [objtool_L_str_267]
        mov rdi, rbx
        call starts
        mov r14b, 1
        test eax, eax
        jne objtool_LBB64_8
        lea rsi, [objtool_L_str_266]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB64_8
        lea rsi, [objtool_L_str_268]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB64_8
        lea rsi, [objtool_L_str_279]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB64_8
        lea rsi, [objtool_L_str_280]
        mov rdi, rbx
        call same
        test eax, eax
        setne r14b
objtool_LBB64_8:
        mov r15d, dword[dwo]
        test r15d, r15d
        je objtool_LBB64_10
        lea rsi, [objtool_L_str_281]
        mov rdi, rbx
        call ends
        test eax, eax
        sete cl
        xor r14b, 1
        or r14b, cl
        cmp r15d, 2
        movzx r14d, r14b
        cmove r14d, eax
        jmp objtool_LBB64_11
objtool_LBB64_10:
        and r14b, byte[debug]
        xor r14b, 1
        movzx r14d, r14b
objtool_LBB64_11:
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
        je objtool_LBB65_8
        cmp qword[rcx + rdx + 32], 0
        je objtool_LBB65_8
        cmp byte[only], 0
        jne objtool_LBB65_4
        test byte[rcx + rdx + 8], 2
        je objtool_LBB65_8
objtool_LBB65_4:
        cmp dword[shstrings], edi
        je objtool_LBB65_8
        cmp dword[symtab], edi
        je objtool_LBB65_8
        cmp dword[strtab], edi
        je objtool_LBB65_8
        cmp dword[shndx], edi
        je objtool_LBB65_8
        mov rcx, qword[names]
        mov rdi, qword[rcx + 8*rax]
        pop rbp
        jmp selected
objtool_LBB65_8:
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
objtool_LBB66_1:
        dec ebx
        test ebx, ebx
        jle objtool_LBB66_2
        mov rdi, qword[r15 - 42]
        add r15, -24
        mov rsi, r12
        call pattern_match
        test eax, eax
        je objtool_LBB66_1
        mov byte[r15], 1
        mov r13b, byte[r15 - 2]
        mov rsi, qword[r15 - 10]
        cmp r13b, 61
        jne objtool_LBB66_3
        mov rbx, qword[rbp - 48]
        mov qword[rbx + 16], rsi
        jmp objtool_LBB66_9
objtool_LBB66_2:
        mov rsi, qword[rbp - 56]
objtool_LBB66_3:
        test r13b, r13b
        je objtool_LBB66_11
        movzx edx, r13b
        cmp edx, 61
        mov rbx, qword[rbp - 48]
        je objtool_LBB66_9
        lea rdi, [rbx + 16]
        call adjust
        test eax, eax
        je objtool_LBB66_10
objtool_LBB66_9:
        mov rax, qword[rbx + 16]
        add rax, qword[rbx + 32]
        jae objtool_LBB66_11
objtool_LBB66_10:
        lea rax, [objtool_L_str_282]
        mov qword[address_error], rax
        xor r14d, r14d
objtool_LBB66_11:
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
        jne objtool_LBB67_1
        test ebx, ebx
        je objtool_LBB67_13
objtool_LBB67_9:
        xor r10d, r10d
        cmp r11d, ecx
        jb objtool_LBB67_15
        sub esi, r11d
        jb objtool_LBB67_15
        xor r10d, r10d
        push 10
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp ebx, eax
        jbe objtool_LBB67_14
        jmp objtool_LBB67_15
objtool_LBB67_1:
        mov eax, esi
        sub eax, r11d
        setb dl
        xor r10d, r10d
        cmp ebx, 65535
        jne objtool_LBB67_15
        cmp r11d, ecx
        jb objtool_LBB67_15
        test dl, dl
        jne objtool_LBB67_15
        cmp eax, 10
        jb objtool_LBB67_15
        mov ebx, dword[rdi + r11]
        cmp ebx, 65536
        jb objtool_LBB67_15
        cmp dword[rdi + r11 + 4], 0
        jne objtool_LBB67_15
        cmp word[rdi + r11 + 8], 0
        jne objtool_LBB67_15
        dec ebx
        add r11d, 10
        jmp objtool_LBB67_9
objtool_LBB67_13:
        xor ebx, ebx
objtool_LBB67_14:
        mov dword[r8], r11d
        mov dword[r9], ebx
        push 1
        pop r10
objtool_LBB67_15:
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
        je objtool_LBB68_1
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB68_8
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB68_5
        mov rbx, qword[rax + 16]
objtool_LBB68_5:
        cmp qword[symbol_prefix], 0
        je objtool_LBB68_8
        mov rdi, rbx
        call length
        inc eax
        mov edi, dword[prefix_len]
        mov ecx, 67108864
        sub ecx, edi
        cmp eax, ecx
        jbe objtool_LBB68_7
objtool_LBB68_1:
        xor ebx, ebx
objtool_LBB68_8:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB68_7:
        mov r14, qword[name_buffer]
        add rdi, r14
        mov edx, eax
        mov rsi, rbx
        call memcpy
        mov rbx, r14
        jmp objtool_LBB68_8
reserve_name:
        push 1
        pop rax
        cmp byte[renaming], 1
        jne objtool_LBB69_14
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB69_13
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB69_4
        mov byte[rax + 44], 1
        movzx ecx, byte[rax + 45]
objtool_LBB69_11:
        mov dword[name_conflict], ecx
        jmp objtool_LBB69_12
objtool_LBB69_4:
        mov eax, dword[rule_count]
        xor r14d, r14d
        test eax, eax
        cmovle eax, r14d
        imul r12, rax, 48
        lea r15, [rules]
objtool_LBB69_5:
        cmp r12, r14
        je objtool_LBB69_9
        cmp dword[r14 + r15], 6
        jne objtool_LBB69_8
        mov rdi, qword[r14 + r15 + 16]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB69_10
objtool_LBB69_8:
        add r14, 48
        jmp objtool_LBB69_5
objtool_LBB69_9:
        mov ecx, dword[name_conflict]
objtool_LBB69_12:
        xor eax, eax
        test ecx, ecx
        sete al
objtool_LBB69_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
objtool_LBB69_14:
        ret
objtool_LBB69_10:
        mov byte[r14 + r15 + 45], 1
        movzx ecx, byte[r14 + r15 + 44]
        jmp objtool_LBB69_11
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
        je objtool_LBB70_1
        mov rdi, r15
        call length
        mov r14d, eax
        jmp objtool_LBB70_3
objtool_LBB70_1:
        xor r14d, r14d
objtool_LBB70_3:
        mov qword[rbp - 48], r12
        mov rdi, r12
        call length
        mov r12d, eax
        xor eax, eax
objtool_LBB70_4:
        cmp rax, 8
        je objtool_LBB70_6
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB70_4
objtool_LBB70_6:
        test r13d, r13d
        je objtool_LBB70_14
        test byte[short_coff_sections], 1
        je objtool_LBB70_14
        test r14d, r14d
        mov rax, r15
        cmove rax, qword[rbp - 48]
        cmp byte[rax], 47
        jne objtool_LBB70_10
        lea rax, [objtool_L_str_295]
        mov qword[transform_error], rax
        jmp objtool_LBB70_22
objtool_LBB70_14:
        lea eax, [r12 + r14]
        cmp eax, 8
        ja objtool_LBB70_21
        test r13d, r13d
        je objtool_LBB70_17
        test r14d, r14d
        mov rax, r15
        cmove rax, qword[rbp - 48]
        cmp byte[rax], 47
        jne objtool_LBB70_17
objtool_LBB70_21:
        mov rdi, r15
        mov rsi, qword[rbp - 48]
        call add_prefixed
        test eax, eax
        js objtool_LBB70_22
        mov ecx, eax
        sub ecx, dword[rbp - 52]
        test r13d, r13d
        je objtool_LBB70_30
        push 1
        pop rdi
        push 10
        pop rsi
        mov eax, ecx
objtool_LBB70_25:
        cmp eax, 9
        jbe objtool_LBB70_26
        inc edi
        xor edx, edx
        div esi
        jmp objtool_LBB70_25
objtool_LBB70_22:
        xor r14d, r14d
        jmp objtool_LBB70_32
objtool_LBB70_10:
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
        je objtool_LBB70_12
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r12
        call memcpy
objtool_LBB70_12:
        push 1
        pop r14
        test r13d, r13d
        je objtool_LBB70_32
        add rbx, r12
        mov edx, r13d
        mov rdi, rbx
        mov rsi, qword[rbp - 48]
        call memcpy
        jmp objtool_LBB70_32
objtool_LBB70_17:
        test r14d, r14d
        je objtool_LBB70_18
        mov r14d, r14d
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r14
        call memcpy
        jmp objtool_LBB70_20
objtool_LBB70_26:
        xor r14d, r14d
        cmp edi, 8
        jae objtool_LBB70_32
        mov byte[rbx], 47
        mov edi, edi
        push 1
        pop r14
        mov r8, rdi
objtool_LBB70_28:
        sub r8, 1
        jb objtool_LBB70_32
        mov eax, ecx
        xor edx, edx
        div esi
        or dl, 48
        mov byte[rbx + rdi], dl
        mov rdi, r8
        mov ecx, eax
        jmp objtool_LBB70_28
objtool_LBB70_30:
        mov dword[rbx + 4], ecx
        jmp objtool_LBB70_31
objtool_LBB70_18:
        xor r14d, r14d
objtool_LBB70_20:
        add rbx, r14
        mov edx, r12d
        mov rdi, rbx
        mov rsi, qword[rbp - 48]
        call memcpy
objtool_LBB70_31:
        push 1
        pop r14
objtool_LBB70_32:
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
        jbe objtool_LBB71_9
        cmp dword[shstrings], edi
        je objtool_LBB71_9
        cmp dword[symtab], edi
        je objtool_LBB71_9
        cmp dword[strtab], edi
        je objtool_LBB71_9
        cmp dword[shndx], edi
        je objtool_LBB71_9
        push rbp
        mov rbp, rsp
        mov rax, qword[alloc_prefix]
        test rax, rax
        je objtool_LBB71_7
        mov rcx, qword[sections]
        mov edx, edi
        shl rdx, 6
        test byte[rcx + rdx + 8], 2
        jne objtool_LBB71_8
objtool_LBB71_7:
        mov rax, qword[section_prefix]
objtool_LBB71_8:
        pop rbp
objtool_LBB71_9:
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
        je objtool_LBB72_6
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB72_6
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
        js objtool_LBB72_5
        mov r12d, eax
        mov rdi, r15
        call add_string
        test eax, eax
        js objtool_LBB72_5
        mov edi, r12d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov r13d, r12d
objtool_LBB72_5:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB72_6:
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
        js objtool_LBB73_2
        mov edi, r15d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
objtool_LBB73_2:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
symbol_name:
        cmp dword[input_format], 1
        jne objtool_LBB74_3
        mov eax, esi
        lea rcx, [resource_name]
        mov rax, qword[rcx + 8*rax]
        ret
objtool_LBB74_3:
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
objtool_LBB75_1:
        mov dword[rdi + 20], edx
        cmp edx, 8
        jb objtool_LBB75_4
        mov rcx, qword[rdi]
        cmp rcx, qword[rdi + 8]
        je objtool_LBB75_3
        lea rdx, [rcx + 1]
        mov qword[rdi], rdx
        mov byte[rcx], sil
        mov esi, dword[rdi + 16]
        mov edx, dword[rdi + 20]
        shr esi, 8
        mov dword[rdi + 16], esi
        add edx, -8
        jmp objtool_LBB75_1
objtool_LBB75_3:
        xor eax, eax
objtool_LBB75_4:
        pop rbp
        ret
send_literal:
        push rbp
        mov rbp, rsp
        cmp esi, 143
        ja objtool_LBB76_4
        add esi, 48
objtool_LBB76_2:
        push 8
        jmp objtool_LBB76_3
objtool_LBB76_4:
        cmp esi, 255
        ja objtool_LBB76_6
        or esi, 256
        push 9
        jmp objtool_LBB76_3
objtool_LBB76_6:
        cmp esi, 279
        ja objtool_LBB76_8
        add esi, -256
        push 7
objtool_LBB76_3:
        pop rdx
        pop rbp
        jmp send_code
objtool_LBB76_8:
        add esi, -88
        jmp objtool_LBB76_2
send_code:
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor esi, esi
        mov ecx, edx
objtool_LBB77_1:
        sub ecx, 1
        jb objtool_LBB77_3
        mov r8d, eax
        and r8d, 1
        lea esi, [r8 + 2*rsi]
        shr eax, 1
        jmp objtool_LBB77_1
objtool_LBB77_3:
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
        db 32,40,75,111,108,105,98,114,105,79,83,54,52,32,69,76,70,54,52,41,13,10,0
objtool_L_str_6:
        db 32,116,97,114,103,101,116,115,32,102,111,114,32,105,51,56,54,58,120,56,54,45,54,52,13,10,32,32,101,108,102,54,52,45,120,56,54,45,54,52,32,32,32,32,32,32,32,32,32,32,32,32,32,69,76,70,54,52,32,114,101,108,111,99,97,116,97,98,108,101,32,111,98,106,101,99,116,115,13,10,32,32,112,101,45,120,56,54,45,54,52,44,32,112,101,105,45,120,56,54,45,54,52,32,32,32,32,65,77,68,54,52,32,67,79,70,70,32,111,98,106,101,99,116,115,32,97,110,100,32,66,105,103,79,98,106,13,10,32,32,98,105,110,97,114,121,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,114,97,119,32,98,121,116,101,115,13,10,0
objtool_L_str_7:
        db 32,32,112,101,105,45,105,51,56,54,44,32,112,101,105,45,120,56,54,45,54,52,32,32,32,32,32,80,69,51,50,32,97,110,100,32,80,69,51,50,43,32,105,109,97,103,101,115,13,10,32,32,105,104,101,120,44,32,115,114,101,99,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,102,105,114,109,119,97,114,101,32,114,101,99,111,114,100,115,13,10,0
objtool_L_str_8:
        db 115,116,114,105,112,32,91,45,115,124,45,83,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,93,32,91,45,111,32,102,105,108,101,93,32,111,98,106,101,99,116,46,46,46,13,10,0
objtool_L_str_9:
        db 111,98,106,99,111,112,121,32,91,45,73,32,98,105,110,97,114,121,93,32,91,45,79,32,98,105,110,97,114,121,124,101,108,102,54,52,45,120,56,54,45,54,52,93,32,105,110,112,117,116,32,91,111,117,116,112,117,116,93,13,10,32,32,45,79,32,105,104,101,120,32,91,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,93,32,32,32,45,73,32,105,104,101,120,32,45,79,32,98,105,110,97,114,121,13,10,32,32,45,79,32,115,114,101,99,32,91,45,45,115,114,101,99,45,108,101,110,32,98,121,116,101,115,93,32,91,45,45,115,114,101,99,45,102,111,114,99,101,83,51,93,32,91,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,93,13,10,32,32,45,73,32,115,114,101,99,32,45,79,32,98,105,110,97,114,121,124,105,104,101,120,124,115,114,101,99,13,10,32,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,99,111,117,110,116,32,32,32,45,105,32,115,116,114,105,100,101,32,45,98,32,98,121,116,101,32,91,45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,32,119,105,100,116,104,93,13,10,32,32,45,45,103,97,112,45,102,105,108,108,32,98,121,116,101,32,32,32,45,45,112,97,100,45,116,111,32,101,110,100,45,97,100,100,114,101,115,115,13,10,32,32,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,32,32,32,45,45,99,104,97,110,103,101,45,115,116,97,114,116,32,100,101,108,116,97,32,32,32,45,45,99,104,97,110,103,101,45,97,100,100,114,101,115,115,101,115,32,100,101,108,116,97,13,10,32,32,45,45,97,100,106,117,115,116,45,115,116,97,114,116,32,100,101,108,116,97,32,32,32,45,45,97,100,106,117,115,116,45,118,109,97,32,100,101,108,116,97,13,10,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,97,100,100,114,101,115,115,32,110,97,109,101,123,61,124,43,124,45,125,118,97,108,117,101,32,32,32,45,45,110,111,45,99,104,97,110,103,101,45,119,97,114,110,105,110,103,115,13,10,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,32,40,69,76,70,54,52,41,32,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,32,40,98,105,110,97,114,121,41,13,10,32,32,45,106,32,115,101,99,116,105,111,110,32,32,32,45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,32,111,108,100,61,110,101,119,91,44,102,108,97,103,115,93,32,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,32,111,108,100,61,110,101,119,13,10,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,32,102,105,108,101,32,32,32,45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,32,112,114,101,102,105,120,13,10,32,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,108,111,99,97,108,124,103,108,111,98,97,108,124,119,101,97,107,93,91,44,102,117,110,99,116,105,111,110,124,111,98,106,101,99,116,93,91,44,98,101,102,111,114,101,61,110,97,109,101,93,13,10,32,32,45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,32,32,32,45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,13,10,32,32,45,45,108,111,110,103,45,115,101,99,116,105,111,110,45,110,97,109,101,115,32,101,110,97,98,108,101,124,100,105,115,97,98,108,101,124,107,101,101,112,32,32,40,67,79,70,70,41,13,10,32,32,45,45,115,117,98,115,121,115,116,101,109,32,110,97,109,101,91,58,109,97,106,111,114,91,46,109,105,110,111,114,93,93,32,32,40,80,69,32,105,109,97,103,101,115,41,13,10,32,32,45,45,115,116,97,99,107,32,114,101,115,101,114,118,101,91,44,99,111,109,109,105,116,93,32,32,32,45,45,104,101,97,112,32,114,101,115,101,114,118,101,91,44,99,111,109,109,105,116,93,32,32,40,80,69,32,105,109,97,103,101,115,41,13,10,32,32,45,76,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,13,10,32,32,45,71,32,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,87,32,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,119,101,97,107,101,110,13,10,32,32,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,32,110,97,109,101,13,10,32,32,45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,115,121,109,98,111,108,115,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,124,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,97,100,100,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,13,10,32,32,45,45,101,120,116,114,97,99,116,45,115,121,109,98,111,108,32,32,40,107,101,101,112,32,115,121,109,98,111,108,115,32,119,105,116,104,111,117,116,32,115,101,99,116,105,111,110,32,100,97,116,97,32,111,114,32,114,101,108,111,99,97,116,105,111,110,115,41,13,10,32,32,45,45,101,120,116,114,97,99,116,45,100,119,111,32,32,40,114,101,116,97,105,110,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,32,111,110,108,121,41,13,10,32,32,45,45,99,111,109,112,114,101,115,115,45,100,101,98,117,103,45,115,101,99,116,105,111,110,115,91,61,122,108,105,98,124,122,108,105,98,45,103,97,98,105,124,122,108,105,98,45,103,110,117,124,110,111,110,101,93,13,10,32,32,45,45,100,101,99,111,109,112,114,101,115,115,45,100,101,98,117,103,45,115,101,99,116,105,111,110,115,32,32,40,69,76,70,54,52,32,122,108,105,98,32,68,87,65,82,70,41,13,10,32,32,45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,32,102,105,108,101,13,10,32,32,45,45,100,117,109,112,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,32,110,97,109,101,61,102,108,97,103,115,13,10,0
objtool_L_str_10:
        db 32,32,45,111,44,32,45,45,111,117,116,112,117,116,45,102,105,108,101,32,102,105,108,101,32,32,32,119,114,105,116,101,32,111,110,101,32,111,98,106,101,99,116,32,116,111,32,102,105,108,101,13,10,0
objtool_L_str_11:
        db 32,32,45,70,44,32,45,45,116,97,114,103,101,116,32,102,111,114,109,97,116,32,32,32,115,101,116,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,32,116,111,103,101,116,104,101,114,32,32,32,45,45,105,110,102,111,32,108,105,115,116,115,32,116,97,114,103,101,116,115,13,10,32,32,64,102,105,108,101,32,32,114,101,97,100,32,111,112,116,105,111,110,115,32,97,110,100,32,111,112,101,114,97,110,100,115,32,102,114,111,109,32,97,32,114,101,115,112,111,110,115,101,32,102,105,108,101,13,10,32,32,45,103,32,32,45,120,32,32,45,88,32,32,45,82,32,115,101,99,116,105,111,110,32,32,45,78,32,115,121,109,98,111,108,32,32,45,75,32,115,121,109,98,111,108,32,32,45,45,107,101,101,112,45,102,105,108,101,45,115,121,109,98,111,108,115,32,32,45,118,13,10,32,32,45,112,32,32,45,45,112,114,101,115,101,114,118,101,45,100,97,116,101,115,32,32,40,99,111,112,121,32,97,99,99,101,115,115,32,100,97,116,101,32,97,110,100,32,109,111,100,105,102,105,99,97,116,105,111,110,32,116,105,109,101,41,13,10,32,32,45,119,32,32,45,45,119,105,108,100,99,97,114,100,32,32,40,101,110,97,98,108,101,32,115,121,109,98,111,108,32,112,97,116,116,101,114,110,115,44,32,33,32,101,120,99,108,117,100,101,115,32,109,97,116,99,104,101,115,41,13,10,32,32,45,45,115,116,114,105,112,45,100,119,111,32,32,40,114,101,109,111,118,101,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,41,13,10,32,32,45,45,111,110,108,121,45,107,101,101,112,45,100,101,98,117,103,32,32,40,119,114,105,116,101,32,97,32,115,101,112,97,114,97,116,101,32,69,76,70,54,52,32,100,101,98,117,103,32,111,98,106,101,99,116,41,13,10,32,32,45,68,32,32,45,85,32,32,40,101,110,97,98,108,101,32,111,114,32,100,105,115,97,98,108,101,32,100,101,116,101,114,109,105,110,105,115,116,105,99,32,97,114,99,104,105,118,101,32,104,101,97,100,101,114,115,41,13,10,0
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
        db 105,51,56,54,58,120,56,54,45,54,52,0
objtool_L_str_131:
        db 120,56,54,45,54,52,0
objtool_L_str_132:
        db 45,45,115,114,101,99,45,108,101,110,32,97,110,100,32,45,45,115,114,101,99,45,102,111,114,99,101,83,51,32,114,101,113,117,105,114,101,32,83,45,114,101,99,111,114,100,32,111,117,116,112,117,116,0
objtool_L_str_133:
        db 101,110,116,114,121,32,97,100,100,114,101,115,115,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,44,32,73,110,116,101,108,32,72,69,88,32,111,114,32,83,45,114,101,99,111,114,100,32,111,117,116,112,117,116,0
objtool_L_str_134:
        db 102,105,114,109,119,97,114,101,32,105,110,112,117,116,32,114,101,113,117,105,114,101,115,32,98,105,110,97,114,121,44,32,105,104,101,120,32,111,114,32,115,114,101,99,32,111,117,116,112,117,116,32,119,105,116,104,111,117,116,32,115,101,99,116,105,111,110,32,101,100,105,116,115,0
objtool_L_str_135:
        db 80,69,32,104,101,97,100,101,114,32,111,112,116,105,111,110,115,32,114,101,113,117,105,114,101,32,80,69,32,105,109,97,103,101,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,0
objtool_L_str_136:
        db 45,45,101,120,116,114,97,99,116,45,115,121,109,98,111,108,32,114,101,113,117,105,114,101,115,32,111,98,106,101,99,116,32,111,117,116,112,117,116,32,119,105,116,104,111,117,116,32,99,111,110,116,101,110,116,32,116,114,97,110,115,102,111,114,109,115,32,111,114,32,100,101,98,117,103,32,115,112,108,105,116,116,105,110,103,0
objtool_L_str_137:
        db 99,97,110,110,111,116,32,117,112,100,97,116,101,32,97,32,115,101,99,116,105,111,110,32,99,108,101,97,114,101,100,32,98,121,32,45,45,101,120,116,114,97,99,116,45,115,121,109,98,111,108,0
objtool_L_str_138:
        db 99,111,109,112,114,101,115,115,32,100,101,98,117,103,32,115,101,99,116,105,111,110,115,32,98,101,102,111,114,101,32,97,100,100,105,110,103,32,97,32,115,101,99,116,105,111,110,32,112,114,101,102,105,120,0
objtool_L_str_139:
        db 100,101,98,117,103,32,99,111,109,112,114,101,115,115,105,111,110,32,111,112,116,105,111,110,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,111,98,106,101,99,116,115,32,119,105,116,104,111,117,116,32,98,121,116,101,32,111,114,32,115,101,99,116,105,111,110,32,102,105,108,101,32,101,100,105,116,115,0
objtool_L_str_140:
        db 117,115,101,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,32,102,111,114,32,98,105,110,97,114,121,32,111,114,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,32,102,111,114,32,69,76,70,54,52,0
objtool_L_str_141:
        db 112,97,100,100,105,110,103,32,114,101,113,117,105,114,101,115,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,111,114,32,97,32,98,105,110,97,114,121,32,114,101,115,111,117,114,99,101,0
objtool_L_str_142:
        db 45,45,105,110,116,101,114,108,101,97,118,101,32,114,101,113,117,105,114,101,115,32,45,45,98,121,116,101,32,97,110,100,32,97,32,114,97,110,103,101,32,119,105,116,104,105,110,32,116,104,101,32,115,116,114,105,100,101,0
objtool_L_str_143:
        db 98,105,110,97,114,121,0
objtool_L_str_144:
        db 105,104,101,120,0
objtool_L_str_145:
        db 115,114,101,99,0
objtool_L_str_146:
        db 101,108,102,54,52,45,120,56,54,45,54,52,0
objtool_L_str_147:
        db 112,101,45,120,56,54,45,54,52,0
objtool_L_str_148:
        db 112,101,105,45,120,56,54,45,54,52,0
objtool_L_str_149:
        db 112,101,105,45,105,51,56,54,0
objtool_L_str_150:
        db 110,97,116,105,118,101,0
objtool_L_str_151:
        db 119,105,110,100,111,119,115,0
objtool_L_str_152:
        db 99,111,110,115,111,108,101,0
objtool_L_str_153:
        db 112,111,115,105,120,0
objtool_L_str_154:
        db 119,105,110,99,101,0
objtool_L_str_155:
        db 101,102,105,45,97,112,112,0
objtool_L_str_156:
        db 101,102,105,45,98,115,100,0
objtool_L_str_157:
        db 101,102,105,45,114,116,100,0
objtool_L_str_158:
        db 115,97,108,45,114,116,100,0
objtool_L_str_159:
        db 120,98,111,120,0
objtool_L_str_160:
        db 99,97,110,110,111,116,32,98,111,116,104,32,115,101,116,32,97,110,100,32,97,100,106,117,115,116,32,97,32,115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,0
objtool_L_str_161:
        db 99,97,110,110,111,116,32,114,101,97,100,32,114,101,110,97,109,101,32,102,105,108,101,32,111,114,32,109,97,112,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_162:
        db 101,109,112,116,121,44,32,111,118,101,114,115,105,122,101,100,32,111,114,32,117,110,114,101,97,100,97,98,108,101,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_163:
        db 101,120,112,101,99,116,101,100,32,116,119,111,32,110,97,109,101,115,32,112,101,114,32,114,101,110,97,109,101,32,108,105,110,101,0
objtool_L_str_164:
        db 105,110,118,97,108,105,100,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_165:
        db 239,187,191,0
objtool_L_str_166:
        db 111,98,106,99,111,112,121,58,32,0
objtool_L_str_167:
        db 58,0
objtool_L_str_168:
        db 58,32,105,103,110,111,114,105,110,103,32,101,120,116,114,97,32,116,101,120,116,32,105,110,32,115,121,109,98,111,108,32,108,105,115,116,13,10,0
objtool_L_str_169:
        db 116,111,111,32,109,97,110,121,32,115,121,109,98,111,108,32,114,117,108,101,115,0
objtool_L_str_170:
        db 109,117,108,116,105,112,108,101,32,114,101,100,101,102,105,110,105,116,105,111,110,115,32,111,102,32,111,110,101,32,115,121,109,98,111,108,0
objtool_L_str_171:
        db 100,117,112,108,105,99,97,116,101,32,115,121,109,98,111,108,32,114,101,110,97,109,101,32,116,97,114,103,101,116,0
objtool_L_str_172:
        db 100,117,112,108,105,99,97,116,101,32,97,100,100,101,100,32,115,121,109,98,111,108,0
objtool_L_str_173:
        db 108,111,99,97,108,0
objtool_L_str_174:
        db 103,108,111,98,97,108,0
objtool_L_str_175:
        db 101,120,112,111,114,116,0
objtool_L_str_176:
        db 119,101,97,107,0
objtool_L_str_177:
        db 102,117,110,99,116,105,111,110,0
objtool_L_str_178:
        db 111,98,106,101,99,116,0
objtool_L_str_179:
        db 98,101,102,111,114,101,61,0
objtool_L_str_180:
        db 115,101,99,116,105,111,110,32,98,111,116,104,32,99,111,112,105,101,100,32,97,110,100,32,114,101,109,111,118,101,100,0
objtool_L_str_181:
        db 97,108,108,111,99,0
objtool_L_str_182:
        db 108,111,97,100,0
objtool_L_str_183:
        db 99,111,100,101,0
objtool_L_str_184:
        db 100,97,116,97,0
objtool_L_str_185:
        db 114,101,97,100,111,110,108,121,0
objtool_L_str_186:
        db 100,101,98,117,103,0
objtool_L_str_187:
        db 115,104,97,114,101,0
objtool_L_str_188:
        db 110,111,108,111,97,100,0
objtool_L_str_189:
        db 99,111,110,116,101,110,116,115,0
objtool_L_str_190:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,100,97,116,101,115,0
objtool_L_str_191:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,111,114,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_192:
        db 101,120,112,101,99,116,101,100,32,97,32,80,69,32,105,109,97,103,101,0
objtool_L_str_193:
        db 99,111,110,102,108,105,99,116,105,110,103,32,111,114,32,112,114,111,116,101,99,116,101,100,32,111,117,116,112,117,116,32,112,97,116,104,0
objtool_L_str_194:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,101,99,116,105,111,110,32,102,105,108,101,32,111,114,32,112,97,121,108,111,97,100,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_195:
        db 99,111,112,121,32,0
objtool_L_str_196:
        db 32,45,62,32,0
objtool_L_str_197:
        db 33,60,97,114,99,104,62,10,0
objtool_L_str_198:
        db 99,97,110,110,111,116,32,115,97,118,101,32,115,101,99,116,105,111,110,32,100,117,109,112,0
objtool_L_str_199:
        db 99,97,110,110,111,116,32,115,97,118,101,32,111,117,116,112,117,116,0
objtool_L_str_200:
        db 99,97,110,110,111,116,32,115,101,116,32,111,117,116,112,117,116,32,100,97,116,101,115,0
objtool_L_str_201:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,32,115,101,99,116,105,111,110,32,102,114,111,109,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_202:
        db 99,97,110,110,111,116,32,102,108,97,116,116,101,110,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_203:
        db 105,110,118,97,108,105,100,32,83,121,115,116,101,109,32,86,32,111,114,32,66,83,68,32,97,114,99,104,105,118,101,0
objtool_L_str_204:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,97,114,99,104,105,118,101,0
objtool_L_str_205:
        db 117,110,101,120,112,101,99,116,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,32,102,111,114,109,97,116,0
objtool_L_str_206:
        db 117,110,114,101,99,111,103,110,105,122,101,100,32,105,110,100,101,120,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,0
objtool_L_str_207:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_208:
        db 35,49,47,0
objtool_L_str_209:
        db 97,114,99,104,105,118,101,32,111,114,32,115,121,109,98,111,108,32,105,110,100,101,120,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_210:
        db 47,83,89,77,54,52,47,0
objtool_L_str_211:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
objtool_L_str_212:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
objtool_L_str_213:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
objtool_L_str_214:
        db 95,95,46,83,89,77,68,69,70,0
objtool_L_str_215:
        db 49,48,48,54,52,52,0
objtool_L_str_216:
        db 105,110,118,97,108,105,100,32,65,77,68,54,52,32,115,104,111,114,116,32,105,109,112,111,114,116,32,104,101,97,100,101,114,0
objtool_L_str_217:
        db 98,97,100,32,105,109,112,111,114,116,32,115,105,122,101,0
objtool_L_str_218:
        db 98,97,100,32,105,109,112,111,114,116,32,112,97,100,100,105,110,103,0
objtool_L_str_219:
        db 98,97,100,32,105,109,112,111,114,116,32,116,121,112,101,32,111,114,32,111,114,100,105,110,97,108,0
objtool_L_str_220:
        db 105,110,118,97,108,105,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_221:
        db 117,110,101,120,112,101,99,116,101,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,100,97,116,97,0
objtool_L_str_222:
        db 99,97,110,110,111,116,32,99,104,97,110,103,101,32,97,100,100,114,101,115,115,101,115,32,105,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_223:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,115,101,99,116,105,111,110,115,32,102,114,111,109,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_224:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,105,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_225:
        db 69,76,70,32,111,112,101,114,97,116,105,111,110,32,111,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_226:
        db 95,95,105,109,112,95,0
objtool_L_str_227:
        db 99,97,110,110,111,116,32,115,116,114,105,112,32,97,32,67,79,70,70,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_228:
        db 99,97,110,110,111,116,32,114,101,110,97,109,101,32,111,114,32,115,104,97,100,111,119,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_229:
        db 35,49,47,50,48,32,32,32,32,32,32,32,32,32,32,32,0
objtool_L_str_230:
        db 99,97,110,110,111,116,32,99,111,109,98,105,110,101,32,98,121,116,101,32,116,114,97,110,115,102,111,114,109,115,32,119,105,116,104,32,115,101,99,116,105,111,110,32,102,105,108,101,115,32,111,114,32,100,101,98,117,103,32,115,112,108,105,116,116,105,110,103,0
objtool_L_str_231:
        db 105,110,118,97,108,105,100,44,32,111,118,101,114,108,97,112,112,105,110,103,32,111,114,32,111,118,101,114,115,105,122,101,100,32,102,105,114,109,119,97,114,101,32,105,110,112,117,116,0
objtool_L_str_232:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
objtool_L_str_233:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,69,76,70,54,52,32,105,110,112,117,116,0
objtool_L_str_234:
        db 117,110,115,117,112,112,111,114,116,101,100,32,105,110,112,117,116,32,102,111,114,109,97,116,0
objtool_L_str_235:
        db 80,69,32,109,97,99,104,105,110,101,32,100,111,101,115,32,110,111,116,32,109,97,116,99,104,32,116,97,114,103,101,116,0
objtool_L_str_236:
        db 115,121,109,98,111,108,32,98,105,110,100,105,110,103,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_237:
        db 115,112,108,105,116,32,68,87,65,82,70,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,0
objtool_L_str_238:
        db 115,101,112,97,114,97,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_239:
        db 100,101,98,117,103,32,99,111,109,112,114,101,115,115,105,111,110,32,111,112,116,105,111,110,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,105,110,112,117,116,0
objtool_L_str_240:
        db 115,101,99,116,105,111,110,32,109,97,116,99,104,101,115,32,98,111,116,104,32,114,101,109,111,118,101,32,97,110,100,32,99,111,112,121,32,111,112,116,105,111,110,115,0
objtool_L_str_241:
        db 115,101,99,116,105,111,110,32,102,105,108,101,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,111,98,106,101,99,116,115,0
objtool_L_str_242:
        db 105,110,118,97,108,105,100,32,111,114,32,97,109,98,105,103,117,111,117,115,32,69,76,70,32,108,111,97,100,32,115,101,103,109,101,110,116,115,0
objtool_L_str_243:
        db 105,110,118,97,108,105,100,32,111,114,32,111,118,101,114,115,105,122,101,100,32,102,105,114,109,119,97,114,101,32,108,97,121,111,117,116,0
objtool_L_str_244:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,115,101,108,101,99,116,101,100,32,115,101,99,116,105,111,110,115,0
objtool_L_str_245:
        db 99,97,110,110,111,116,32,101,100,105,116,32,97,100,100,114,101,115,115,101,115,32,105,110,32,67,79,70,70,32,111,117,116,112,117,116,0
objtool_L_str_246:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,67,79,70,70,32,116,111,32,69,76,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_247:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,67,79,70,70,32,111,98,106,101,99,116,0
objtool_L_str_248:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,69,76,70,32,116,111,32,67,79,70,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_249:
        db 101,110,116,114,121,32,97,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_250:
        db 99,97,110,110,111,116,32,97,100,100,32,115,121,109,98,111,108,115,32,116,111,32,116,104,105,115,32,111,98,106,101,99,116,0
objtool_L_str_251:
        db 105,110,118,97,108,105,100,32,115,101,99,116,105,111,110,44,32,114,101,113,117,105,114,101,100,32,115,121,109,98,111,108,32,111,114,32,111,117,116,112,117,116,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_252:
        db 115,101,99,116,105,111,110,32,108,101,110,103,116,104,32,109,117,115,116,32,98,101,32,100,105,118,105,115,105,98,108,101,32,98,121,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
        align 16
ihex_byte.digits:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
objtool_L_str_253:
        db 127,69,76,70,2,1,1,0
objtool_L_str_254:
        db 46,100,97,116,97,0
objtool_L_str_255:
        db 46,115,121,109,116,97,98,0
objtool_L_str_256:
        db 46,115,116,114,116,97,98,0
objtool_L_str_257:
        db 46,115,104,115,116,114,116,97,98,0
objtool_L_str_258:
        db 1 dup 0
objtool_L_str_259:
        db 95,98,105,110,97,114,121,95,0
objtool_L_str_260:
        db 95,115,116,97,114,116,0
objtool_L_str_261:
        db 95,101,110,100,0
objtool_L_str_262:
        db 95,115,105,122,101,0
objtool_L_str_263:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,99,111,109,112,114,101,115,115,101,100,32,100,101,98,117,103,32,115,101,99,116,105,111,110,0
objtool_L_str_264:
        db 46,101,104,95,102,114,97,109,101,0
objtool_L_str_265:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
objtool_L_str_266:
        db 46,122,100,101,98,117,103,0
objtool_L_str_267:
        db 46,100,101,98,117,103,0
        align 16
coff_read.uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
objtool_L_str_268:
        db 46,115,116,97,98,0
objtool_L_str_269:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,105,46,0
objtool_L_str_270:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,116,46,0
objtool_L_str_271:
        db 97,109,98,105,103,117,111,117,115,32,115,101,99,116,105,111,110,32,110,97,109,101,0
objtool_L_str_272:
        db 115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_273:
        db 115,101,99,116,105,111,110,32,104,97,115,32,110,111,32,101,100,105,116,97,98,108,101,32,99,111,110,116,101,110,116,115,0
objtool_L_str_274:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,110,32,101,109,112,116,121,32,115,101,99,116,105,111,110,0
objtool_L_str_275:
        db 99,97,110,110,111,116,32,117,112,100,97,116,101,32,97,110,32,101,120,99,108,117,100,101,100,32,115,101,99,116,105,111,110,0
objtool_L_str_276:
        db 100,101,99,111,109,112,114,101,115,115,32,100,101,98,117,103,32,115,101,99,116,105,111,110,115,32,98,101,102,111,114,101,32,117,112,100,97,116,105,110,103,32,116,104,101,109,0
objtool_L_str_277:
        db 116,111,111,32,109,97,110,121,32,115,101,99,116,105,111,110,115,0
objtool_L_str_278:
        db 112,97,114,116,105,97,108,32,115,101,99,116,105,111,110,32,101,110,116,114,121,0
objtool_L_str_279:
        db 46,103,100,98,95,105,110,100,101,120,0
objtool_L_str_280:
        db 46,108,105,110,101,0
objtool_L_str_281:
        db 46,100,119,111,0
objtool_L_str_282:
        db 115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_283:
        db 111,118,101,114,108,97,112,112,105,110,103,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,115,101,99,116,105,111,110,115,0
objtool_L_str_284:
        db 112,97,100,100,101,100,32,98,105,110,97,114,121,32,101,120,99,101,101,100,115,32,102,105,108,101,32,108,105,109,105,116,0
objtool_L_str_285:
        db 80,69,32,105,109,97,103,101,115,32,115,117,112,112,111,114,116,32,111,110,108,121,32,104,101,97,100,101,114,32,101,100,105,116,115,32,111,114,32,112,108,97,105,110,32,99,111,112,121,105,110,103,0
objtool_L_str_286:
        db 105,110,118,97,108,105,100,32,80,69,32,111,112,116,105,111,110,97,108,32,104,101,97,100,101,114,0
objtool_L_str_287:
        db 105,110,118,97,108,105,100,32,80,69,32,99,101,114,116,105,102,105,99,97,116,101,32,116,97,98,108,101,0
objtool_L_str_288:
        db 99,97,110,110,111,116,32,101,100,105,116,32,97,32,115,105,103,110,101,100,32,80,69,32,105,109,97,103,101,0
objtool_L_str_289:
        db 80,69,51,50,32,109,101,109,111,114,121,32,115,105,122,101,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_290:
        db 80,69,32,99,111,109,109,105,116,32,101,120,99,101,101,100,115,32,114,101,115,101,114,118,101,0
objtool_L_str_291:
        db 105,110,99,111,109,112,97,116,105,98,108,101,32,67,79,70,70,32,115,101,99,116,105,111,110,32,115,116,111,114,97,103,101,32,102,108,97,103,115,0
objtool_L_str_292:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,114,101,108,111,99,97,116,105,111,110,115,0
objtool_L_str_293:
        db 46,76,0
objtool_L_str_294:
        db 99,97,110,110,111,116,32,105,110,116,101,114,108,101,97,118,101,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,115,121,109,98,111,108,115,0
objtool_L_str_295:
        db 99,97,110,110,111,116,32,101,110,99,111,100,101,32,97,32,108,101,97,100,105,110,103,32,115,108,97,115,104,32,105,110,32,97,32,115,104,111,114,116,32,67,79,70,70,32,115,101,99,116,105,111,110,32,110,97,109,101,0
        align 8
prepare_additions.zero:
        db 24 dup 0
objtool_L_str_296:
        db 46,115,121,109,116,97,98,95,115,104,110,100,120,0
objtool_L_str_297:
        db 46,114,101,108,97,0
objtool_L_str_298:
        db 100,101,98,117,103,44,32,115,104,97,114,101,32,97,110,100,32,110,111,108,111,97,100,32,102,108,97,103,115,32,114,101,113,117,105,114,101,32,67,79,70,70,32,111,117,116,112,117,116,0
objtool_L_str_299:
        db 76,36,0
objtool_L_str_300:
        db 46,107,54,52,46,108,105,110,101,46,0
objtool_L_str_301:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,0
objtool_L_str_302:
        db 98,101,102,111,114,101,32,115,121,109,98,111,108,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_303:
        db 97,109,98,105,103,117,111,117,115,32,111,114,32,105,110,118,97,108,105,100,32,97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,111,114,32,111,102,102,115,101,116,0
objtool_L_str_304:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_305:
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
        align 8
pack_debug_sections.packed:
        rb 8
        align 16
encode_zlib.latest:
        rb 65536
end virtual
