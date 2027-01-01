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
        dd 0
        dd 4
        dd 0
        dd 0
objtool_LCPI3_1:
        dd 1
        dd 0
        dd 0
        dd 0
objtool_LCPI3_2:
        db 16 dup 0
object_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 408
        mov dword[rbp - 136], esi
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
        jb objtool_LBB3_496
        cmp r9, 4094
        jg objtool_LBB3_496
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
        jne objtool_LBB3_496
        cmp r9, rsi
        je objtool_LBB3_496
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
        jmp objtool_LBB3_496
objtool_LBB3_29:
        mov r12d, dword[expanded]
objtool_LBB3_30:
        test r12d, r12d
        js objtool_LBB3_473
        mov r15d, r12d
objtool_LBB3_32:
        mov dword[lane_width], 1
        mov dword[srec_chunk], 16
        lea r14, [paths]
        push 3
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
        jne objtool_LBB3_483
        mov rdi, r13
        lea rsi, [objtool_L_str_28]
        call same
        test eax, eax
        jne objtool_LBB3_483
        mov rdi, r13
        lea rsi, [objtool_L_str_29]
        call same
        mov bl, 1
        test eax, eax
        jne objtool_LBB3_492
        mov rdi, r13
        lea rsi, [objtool_L_str_30]
        call same
        test eax, eax
        jne objtool_LBB3_492
        mov rdi, r13
        lea rsi, [objtool_L_str_31]
        call same
        test eax, eax
        jne objtool_LBB3_1003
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
        cmp dword[rbp - 136], 0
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
        je objtool_LBB3_495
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
        cmp dword[rbp - 136], 0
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
        cmp dword[rbp - 136], 0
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
        jmp objtool_LBB3_495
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
        cmp dword[rbp - 136], 0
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
        je objtool_LBB3_1075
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
        cmp dword[rbp - 136], 0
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
        cmp dword[rbp - 136], 0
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
        jge objtool_LBB3_495
        movsxd rax, r12d
        mov rax, qword[r14 + 8*rax]
        mov qword[rbp - 64], rax
        test rax, rax
        je objtool_LBB3_495
objtool_LBB3_154:
        mov rax, qword[rbp - 64]
        mov al, byte[rax]
objtool_LBB3_155:
        test al, al
        jne objtool_LBB3_157
        mov rcx, qword[rbp - 56]
        add ecx, -261
        cmp ecx, -2
        jb objtool_LBB3_495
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
        je objtool_LBB3_1077
        cmp qword[rbp - 56], 0
        je objtool_LBB3_166
        mov edx, 65535
        mov rdi, qword[rbp - 56]
        lea rsi, [minor_version]
        call pe_field
        test eax, eax
        je objtool_LBB3_1077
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
        lea rsi, [rbp - 320]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1077
        mov rcx, qword[rbp - 320]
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
        je objtool_LBB3_1078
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
        jmp objtool_LBB3_1078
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
        cmp dword[rbp - 136], 0
        jne objtool_LBB3_495
        movzx eax, al
        xor ecx, ecx
        add eax, -71
        cmp eax, 34
        ja objtool_LBB3_496
        mov rdx, 17314152481
        bt rdx, rax
        jb objtool_LBB3_151
        jmp objtool_LBB3_496
objtool_LBB3_194:
        cmp al, 45
        je objtool_LBB3_495
        mov rdi, qword[rbp - 64]
        lea rsi, [start_address]
        call symbol_value
        test eax, eax
        je objtool_LBB3_495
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
        je objtool_LBB3_496
        movzx eax, al
        cmp eax, 45
        je objtool_LBB3_496
        mov rdi, qword[rbp - 64]
        lea rsi, [start_adjust]
        call symbol_value
        test eax, eax
        je objtool_LBB3_495
        cmp dword[rbp - 56], 274
        jne objtool_LBB3_214
        movups xmm0, dqword[start_adjust]
        movups dqword[section_adjust], xmm0
        jmp objtool_LBB3_214
objtool_LBB3_206:
        cmp dword[rbp - 56], 271
        jne objtool_LBB3_216
        cmp al, 45
        je objtool_LBB3_495
        mov rdi, qword[rbp - 64]
        lea rsi, [rbp - 320]
        call symbol_value
        test eax, eax
        je objtool_LBB3_495
        mov rax, qword[rbp - 320]
        mov rcx, rax
        shr rcx, 32
        jne objtool_LBB3_495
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
        je objtool_LBB3_1088
objtool_LBB3_213:
        mov byte[short_coff_sections], 0
objtool_LBB3_214:
        xor ecx, ecx
        cmp dword[input_format], 0
        js objtool_LBB3_496
        cmp dword[output_format], 0
        lea rsi, [files]
        jns objtool_LBB3_39
        jmp objtool_LBB3_496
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
        mov dword[rbp - 112], edx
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
        je objtool_LBB3_1086
objtool_LBB3_227:
        mov rdi, qword[rbp - 64]
        lea rsi, [rbp - 320]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1086
        mov byte[padding], 1
        mov r13, qword[rbp - 320]
        cmp dword[rbp - 56], 266
        jne objtool_LBB3_255
        mov qword[pad_to], r13
        jmp objtool_LBB3_214
objtool_LBB3_230:
        mov r13, rcx
objtool_LBB3_231:
        test r13, r13
        je objtool_LBB3_1089
        cmp r13, qword[rbp - 64]
        je objtool_LBB3_1089
        movzx eax, byte[r13 + 1]
        cmp eax, 43
        je objtool_LBB3_1089
        cmp eax, 45
        je objtool_LBB3_1089
        cmp byte[r13], 61
        je objtool_LBB3_238
        movzx eax, byte[r13 - 1]
        cmp eax, 43
        je objtool_LBB3_1089
        cmp eax, 45
        je objtool_LBB3_1089
objtool_LBB3_238:
        lea rdi, [r13 + 1]
        lea rsi, [rbp - 320]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1089
        mov al, byte[r13]
        mov byte[rbp - 104], al
        mov byte[r13], 0
        mov eax, dword[address_count]
        xor ecx, ecx
        mov qword[rbp - 72], rcx
        test eax, eax
        mov ecx, 0
        mov qword[rbp - 96], rax
        cmovg ecx, eax
        mov qword[rbp - 88], rcx
        lea rax, [addresses]
        mov qword[rbp - 80], rax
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
        test dword[rbp - 112], eax
        je objtool_LBB3_245
        cmp byte[rbp - 104], 61
        sete cl
        cmp byte[r13 - 1], 61
        setne dl
        cmp cl, dl
        je objtool_LBB3_1087
        cmp dword[rbp - 112], eax
        je objtool_LBB3_258
objtool_LBB3_245:
        inc qword[rbp - 56]
        add r13, 24
        add qword[rbp - 80], 24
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
        je objtool_LBB3_1083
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
        ja objtool_LBB3_1083
        mov eax, -2147483601
        sub eax, edx
        xor edx, edx
        push 10
        pop r8
        div r8d
        cmp ecx, eax
        ja objtool_LBB3_1083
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
        mov rax, qword[rbp - 96]
        dec eax
        mov dword[address_count], eax
        mov rcx, qword[rbp - 72]
        cmp ecx, eax
        mov qword[rbp - 96], rax
        cmovle ecx, eax
objtool_LBB3_259:
        cmp qword[rbp - 56], rcx
        je objtool_LBB3_261
        mov rdx, qword[rbp - 80]
        mov rax, qword[rdx + 40]
        mov qword[rdx + 16], rax
        movups xmm0, dqword[rdx + 24]
        movups dqword[rdx], xmm0
        lea rax, [rdx + 24]
        dec rcx
        mov qword[rbp - 80], rax
        jmp objtool_LBB3_259
objtool_LBB3_261:
        cmp dword[rbp - 96], 128
        je objtool_LBB3_1089
        mov rcx, qword[rbp - 96]
        lea eax, [rcx + 1]
        mov dword[address_count], eax
        movsxd rax, ecx
        imul rax, rax, 24
        mov rcx, qword[rbp - 320]
        lea rdx, [addresses]
        mov rsi, qword[rbp - 64]
        mov qword[rax + rdx], rsi
        mov qword[rax + rdx + 8], rcx
        mov cl, byte[rbp - 104]
        mov byte[rax + rdx + 16], cl
        mov ecx, dword[rbp - 112]
        mov byte[rax + rdx + 17], cl
        mov byte[rax + rdx + 18], 0
        jmp objtool_LBB3_214
objtool_LBB3_263:
        cmp dword[rbp - 56], 98
        je objtool_LBB3_265
        test ecx, ecx
        je objtool_LBB3_1083
objtool_LBB3_265:
        cmp dword[rbp - 56], 263
        jne objtool_LBB3_267
        mov eax, ecx
        and eax, 1
        jne objtool_LBB3_1084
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
        je objtool_LBB3_495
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
        js objtool_LBB3_1085
        cmp dword[rbp - 56], 6
        je objtool_LBB3_276
        test rax, rax
        je objtool_LBB3_1085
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
        mov qword[rbp - 80], rcx
        mov byte[rsi + rax], 0
        cmp dword[rbp - 56], 6
        lea rcx, [objtool_L_str_168]
        lea rdx, [objtool_L_str_167]
        cmove rcx, rdx
        mov qword[option_error], rcx
        mov rdx, rsi
objtool_LBB3_277:
        cmp rdx, qword[rbp - 80]
        jae objtool_LBB3_303
        xor ecx, ecx
        cmp byte[rdx], 0
        lea rdx, [rdx + 1]
        jne objtool_LBB3_277
        jmp objtool_LBB3_496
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
        jne objtool_LBB3_495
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
        mov rax, qword[rbp - 80]
        cmp qword[rbp - 72], rax
        jae objtool_LBB3_327
        mov rax, qword[rbp - 72]
        mov qword[rbp - 344], rax
objtool_LBB3_308:
        mov rax, qword[rbp - 80]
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
        cmp rax, qword[rbp - 80]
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
        mov rdi, qword[rbp - 344]
        push 35
        pop rsi
        call split
        lea rdi, [rbp - 344]
        call map_field
        mov qword[rbp - 112], rax
        cmp byte[rax], 0
        je objtool_LBB3_324
        lea rdi, [rbp - 344]
        call map_field
        mov r13, rax
        cmp dword[rbp - 56], 6
        jne objtool_LBB3_319
        lea rdi, [rbp - 344]
        call map_field
        cmp byte[rax], 0
        jne objtool_LBB3_495
        mov rdi, qword[rbp - 112]
        mov rsi, r13
        call rename_pair
        test eax, eax
        jne objtool_LBB3_324
        jmp objtool_LBB3_495
objtool_LBB3_319:
        cmp byte[r13], 0
        je objtool_LBB3_323
        mov byte[rbp - 309], 0
        lea r13, [rbp - 309]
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
        mov rsi, qword[rbp - 112]
        call rule
        test eax, eax
        je objtool_LBB3_1082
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
        cmp dword[rbp - 136], 0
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
        cmp dword[rbp - 136], 0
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
        cmp dword[rbp - 136], 0
        jne objtool_LBB3_495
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
        jmp objtool_LBB3_495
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
        cmp dword[rbp - 136], 0
        je objtool_LBB3_496
        cmp qword[output_path], 0
        jne objtool_LBB3_496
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
        jmp objtool_LBB3_495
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
        je objtool_LBB3_495
        push 12
        pop rdi
        lea rsi, [objtool_L_str_129]
        call find_rule
        test rax, rax
        jne objtool_LBB3_495
        push 13
        pop rdi
        lea rsi, [objtool_L_str_129]
        call find_rule
        test rax, rax
        jne objtool_LBB3_495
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
        je objtool_LBB3_1080
        mov rax, qword[rbp - 64]
        cmp byte[rax], 0
        je objtool_LBB3_1080
        mov rax, qword[rbp - 72]
        cmp byte[rax], 0
        je objtool_LBB3_1080
        mov eax, dword[add_count]
        cmp eax, 128
        je objtool_LBB3_1080
        imul rax, rax, 56
        add rax, 56
        mov qword[rbp - 56], rax
        xor ecx, ecx
objtool_LBB3_394:
        lea r13, [rcx + 56]
        cmp qword[rbp - 56], r13
        je objtool_LBB3_396
        lea rax, [additions]
        mov rsi, qword[rcx + rax]
        mov rdi, qword[rbp - 64]
        call same
        mov rcx, r13
        test eax, eax
        je objtool_LBB3_394
        jmp objtool_LBB3_1079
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
        lea rcx, [rbp - 312]
        xorps xmm0, xmm0
        movups dqword[rcx + 32], xmm0
        movups dqword[rcx + 16], xmm0
        movups dqword[rcx], xmm0
        mov rcx, qword[rbp - 64]
        mov qword[rbp - 320], rcx
        test rax, rax
        je objtool_LBB3_399
        mov rcx, qword[rbp - 72]
        cmp byte[rcx], 0
        je objtool_LBB3_1080
        mov rcx, qword[rbp - 72]
        mov qword[rbp - 312], rcx
        mov qword[rbp - 72], rax
objtool_LBB3_399:
        mov rdi, qword[rbp - 72]
        lea rsi, [rbp - 296]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1080
        xor eax, eax
        mov rcx, qword[rbp - 72]
        cmp byte[rcx], 45
        sete al
        mov dword[rbp - 272], eax
        mov dword[rbp - 64], 0
        mov rax, qword[rbp - 56]
        neg rax
        mov eax, 0
        sbb eax, eax
        or eax, 1
        mov dword[rbp - 72], eax
        mov rax, qword[rbp - 304]
        mov qword[rbp - 80], rax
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
        jmp objtool_LBB3_1080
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
        jmp objtool_LBB3_1080
objtool_LBB3_418:
        mov rdi, r13
        lea rsi, [objtool_L_str_183]
        call starts
        test eax, eax
        je objtool_LBB3_1080
        cmp byte[r13 + 7], 0
        je objtool_LBB3_1080
        add r13, 7
        cmp qword[rbp - 80], 0
        mov qword[rbp - 80], r13
        je objtool_LBB3_401
        jmp objtool_LBB3_1080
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
        je objtool_LBB3_495
objtool_LBB3_423:
        mov dword[binary_arch], 2
        jmp objtool_LBB3_214
objtool_LBB3_424:
        mov ecx, dword[rbp - 72]
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        mov rax, qword[rbp - 80]
        mov qword[rbp - 304], rax
        shl ecx, 4
        or ecx, dword[rbp - 64]
        mov dword[rbp - 288], ecx
        mov eax, dword[add_count]
        lea ecx, [rax + 1]
        mov dword[add_count], ecx
        imul rax, rax, 56
        mov rcx, qword[rbp - 272]
        lea rdx, [additions]
        mov qword[rax + rdx + 48], rcx
        movups xmm0, dqword[rbp - 304]
        movups dqword[rax + rdx + 16], xmm0
        movups xmm0, dqword[rbp - 320]
        movups dqword[rax + rdx], xmm0
        movups xmm0, dqword[rbp - 288]
        movups dqword[rax + rdx + 32], xmm0
        jmp objtool_LBB3_214
objtool_LBB3_425:
        mov rax, rcx
        add rax, -9
        cmp rax, 6
        jb objtool_LBB3_179
        jmp objtool_LBB3_1077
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
        cmp dword[rbp - 136], 0
        je objtool_LBB3_450
        xor ecx, ecx
        test sil, sil
        jne objtool_LBB3_496
objtool_LBB3_450:
        cmp edx, 5
        jne objtool_LBB3_474
        xor ecx, ecx
objtool_LBB3_452:
        test eax, eax
        je objtool_LBB3_462
        cmp r14d, 1
        setne dl
        test dl, cl
        jne objtool_LBB3_482
        cmp dword[rule_count], 0
        jne objtool_LBB3_482
        cmp dword[address_count], 0
        jne objtool_LBB3_482
        cmp dword[reverse_group], 0
        jne objtool_LBB3_482
        cmp dword[stride], 0
        jne objtool_LBB3_482
        cmp dword[add_count], 0
        jne objtool_LBB3_482
        test byte[elf_rules], 1
        jne objtool_LBB3_482
        test byte[debug_only], 1
        jne objtool_LBB3_482
        cmp dword[dwo], 0
        jne objtool_LBB3_482
objtool_LBB3_462:
        test cl, cl
        jne objtool_LBB3_464
        mov dword[output_format], 1
        push 1
        pop r14
objtool_LBB3_464:
        test eax, eax
        je objtool_LBB3_466
        mov dword[input_format], 1
        push 1
        pop r12
objtool_LBB3_466:
        cmp r12d, 1
        jne objtool_LBB3_484
        mov eax, dword[binary_arch]
        test eax, eax
        je objtool_LBB3_484
        test r14d, r14d
        jne objtool_LBB3_470
        mov dword[output_format], eax
        mov r14d, eax
objtool_LBB3_470:
        cmp r14d, 2
        setne cl
        cmp r14d, 7
        setne dl
        test cl, dl
        jne objtool_LBB3_484
        cmp r14d, eax
        je objtool_LBB3_484
        lea rax, [objtool_L_str_136]
        jmp objtool_LBB3_494
objtool_LBB3_473:
        xor ecx, ecx
        mov bl, 1
        mov r15d, r12d
        jmp objtool_LBB3_496
objtool_LBB3_474:
        cmp byte[srec_force], 0
        jne objtool_LBB3_493
        test byte[srec_length_set], 1
        jne objtool_LBB3_493
        test edx, edx
        sete cl
        cmp r14d, 1
        jne objtool_LBB3_452
        test edx, edx
        jne objtool_LBB3_452
        cmp byte[start_set], 0
        jne objtool_LBB3_481
        cmp byte[start_adjust+8], 0
        mov cl, 1
        je objtool_LBB3_452
        cmp byte[section_adjust+8], 0
        jne objtool_LBB3_452
objtool_LBB3_481:
        lea rax, [objtool_L_str_134]
        jmp objtool_LBB3_494
objtool_LBB3_482:
        lea rax, [objtool_L_str_135]
        jmp objtool_LBB3_494
objtool_LBB3_483:
        xor ecx, ecx
        xor ebx, ebx
        push 2
        jmp objtool_LBB3_1004
objtool_LBB3_484:
        call pe_edits
        test eax, eax
        je objtool_LBB3_1005
        cmp r12d, 1
        je objtool_LBB3_491
        cmp r14d, 1
        je objtool_LBB3_491
        cmp r12d, 2
        je objtool_LBB3_491
        cmp r12d, 7
        je objtool_LBB3_491
        cmp r14d, 7
        je objtool_LBB3_491
        cmp r14d, 2
        jne objtool_LBB3_1005
objtool_LBB3_491:
        lea rax, [objtool_L_str_137]
        jmp objtool_LBB3_494
objtool_LBB3_492:
        xor ecx, ecx
        jmp objtool_LBB3_497
objtool_LBB3_493:
        lea rax, [objtool_L_str_133]
objtool_LBB3_494:
        mov qword[option_error], rax
objtool_LBB3_495:
        xor ecx, ecx
objtool_LBB3_496:
        mov dword[rbp - 44], 0
objtool_LBB3_497:
        cmp dword[rbp - 136], 0
        lea rax, [objtool_L_str_1]
        lea r13, [objtool_L_str]
        cmove r13, rax
        test cl, cl
        je objtool_LBB3_509
        cmp dword[response_count], 0
        je objtool_LBB3_509
        mov rdi, qword[output_path]
        test rdi, rdi
        je objtool_LBB3_502
        call response_output
        test eax, eax
        je objtool_LBB3_503
objtool_LBB3_501:
        lea rax, [objtool_L_str_2]
        mov qword[option_error], rax
        jmp objtool_LBB3_510
objtool_LBB3_502:
        call dump_only
        test eax, eax
        je objtool_LBB3_517
objtool_LBB3_503:
        lea r14, [rules+16]
        mov eax, dword[rule_count]
        xor r12d, r12d
objtool_LBB3_504:
        movsxd rcx, eax
        cmp r12, rcx
        jge objtool_LBB3_509
        cmp dword[r14 - 16], 14
        jne objtool_LBB3_508
        mov rdi, qword[r14]
        call response_output
        test eax, eax
        jne objtool_LBB3_501
        mov eax, dword[rule_count]
objtool_LBB3_508:
        inc r12
        add r14, 48
        jmp objtool_LBB3_504
objtool_LBB3_509:
        cmp qword[option_error], 0
        je objtool_LBB3_513
objtool_LBB3_510:
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_3]
        call print
        mov rdi, qword[option_error]
        call print
        lea rdi, [objtool_L_str_4]
objtool_LBB3_511:
        call print
        push 1
        pop r13
objtool_LBB3_512:
        mov eax, r13d
        add rsp, 408
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB3_513:
        mov eax, dword[rbp - 44]
        cmp eax, 1
        je objtool_LBB3_522
        cmp eax, 4
        je objtool_LBB3_520
        cmp eax, 3
        jne objtool_LBB3_993
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_5]
        call print
        xor r13d, r13d
        jmp objtool_LBB3_512
objtool_LBB3_517:
        lea r14, [files]
        xor r12d, r12d
objtool_LBB3_518:
        movsxd rax, dword[file_count]
        cmp r12, rax
        jge objtool_LBB3_503
        mov rdi, qword[r14]
        call response_output
        inc r12
        add r14, 8
        test eax, eax
        je objtool_LBB3_518
        jmp objtool_LBB3_501
objtool_LBB3_520:
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_6]
        call print
        xor r13d, r13d
        cmp dword[rbp - 136], 0
        jne objtool_LBB3_512
        lea rdi, [objtool_L_str_7]
        call print
        jmp objtool_LBB3_512
objtool_LBB3_522:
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
        je objtool_LBB3_1008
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
        je objtool_LBB3_525
        movzx ecx, byte[editing]
        shl ecx, 26
        add rax, rcx
        mov qword[name_buffer], rax
        mov edx, dword[prefix_len]
        mov rdi, rax
        call memcpy
objtool_LBB3_525:
        lea r15, [files]
        xor r12d, r12d
        xor eax, eax
        mov qword[rbp - 224], rax
        mov qword[rbp - 232], r13
objtool_LBB3_526:
        movsxd rax, dword[file_count]
        cmp r12, rax
        jge objtool_LBB3_996
        mov qword[rbp - 136], r12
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
        jne objtool_LBB3_529
        push 11
        pop rdi
        push 13
        pop rsi
        mov rdx, r13
        lea rcx, [rbp - 432]
        xor r8d, r8d
        call object_call
        lea rbx, [objtool_L_str_194]
        test rax, rax
        jne objtool_LBB3_894
objtool_LBB3_529:
        mov rsi, qword[source_bytes]
        mov rdi, r13
        mov edx, 67108864
        call snapshot
        lea rbx, [objtool_L_str_195]
        test rax, rax
        js objtool_LBB3_894
        mov r14, rax
        mov dword[input_size], r14d
        call pe_edits
        mov ecx, dword[input_format]
        test eax, eax
        jne objtool_LBB3_637
        cmp ecx, 6
        je objtool_LBB3_637
        cmp dword[output_format], 6
        je objtool_LBB3_637
objtool_LBB3_533:
        cmp byte[editing], 0
        jne objtool_LBB3_640
        cmp dword[dumps], 0
        jne objtool_LBB3_640
        cmp dword[map_count], 0
        jne objtool_LBB3_640
objtool_LBB3_536:
        cmp byte[verbose], 1
        jne objtool_LBB3_538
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
objtool_LBB3_538:
        mov qword[rbp - 56], r12
        cmp dword[input_format], 1
        je objtool_LBB3_648
        mov r12d, dword[input_size]
        cmp r12d, 8
        jb objtool_LBB3_648
        mov rbx, qword[source_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_201]
        call starts
        test eax, eax
        je objtool_LBB3_648
        mov qword[rbp - 64], rbx
        cmp dword[dumps], 0
        lea rax, [objtool_L_str_205]
        jne objtool_LBB3_890
        cmp dword[output_format], 1
        lea rax, [objtool_L_str_206]
        je objtool_LBB3_890
        and qword[archive+16], 0
        xorps xmm0, xmm0
        movups dqword[archive], xmm0
        movups dqword[archive+32], xmm0
        movaps xmm0, dqword[objtool_LCPI3_0]
        movups dqword[archive+48], xmm0
        movaps xmm0, dqword[objtool_LCPI3_1]
        movups dqword[archive+64], xmm0
        xor eax, eax
        mov qword[rbp - 96], rax
        mov ecx, dword[archive+24]
        xor eax, eax
        mov qword[rbp - 128], rax
        mov dword[rbp - 144], 0
        mov dword[rbp - 120], 0
        mov dword[rbp - 88], 0
        xor eax, eax
        mov qword[rbp - 112], rax
        xor eax, eax
        mov qword[rbp - 152], rax
        push 4
        pop rax
        mov dword[rbp - 104], eax
        push 8
        pop rax
        mov r15d, eax
objtool_LBB3_544:
        mov ebx, r12d
        sub ebx, r15d
        mov qword[rbp - 80], rcx
        jbe objtool_LBB3_700
        mov qword[rbp - 72], r15
        cmp ebx, 60
        jb objtool_LBB3_889
        mov r13d, dword[rbp - 72]
        add r13, qword[rbp - 64]
        cmp byte[r13 + 58], 96
        jne objtool_LBB3_889
        cmp byte[r13 + 59], 10
        jne objtool_LBB3_889
        lea rdi, [r13 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_889
        lea rdi, [r13 + 28]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_889
        lea rdi, [r13 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_889
        lea rdi, [r13 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_889
        lea rdi, [r13 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 356]
        call ar_number
        test eax, eax
        je objtool_LBB3_889
        mov esi, dword[rbp - 356]
        mov eax, esi
        and eax, 1
        lea edx, [rax + rsi]
        add ebx, -60
        cmp edx, ebx
        ja objtool_LBB3_889
        lea rdi, [r13 + 60]
        test eax, eax
        je objtool_LBB3_556
        cmp byte[rdi + rsi], 10
        jne objtool_LBB3_889
objtool_LBB3_556:
        lea rcx, [r13 + 59]
        push 15
        pop rax
        xor r14d, r14d
objtool_LBB3_557:
        cmp r14, 16
        je objtool_LBB3_889
        mov r15d, eax
        inc r14
        dec rax
        cmp byte[r13 + r15], 32
        je objtool_LBB3_557
        cmp r14d, 16
        jne objtool_LBB3_562
        cmp byte[r13], 47
        jne objtool_LBB3_562
        mov r15, qword[rbp - 72]
        cmp r15d, 8
        je objtool_LBB3_566
        jmp objtool_LBB3_567
objtool_LBB3_562:
        mov qword[rbp - 208], rcx
        mov qword[rbp - 168], rdi
        mov qword[rbp - 160], rsi
        mov qword[rbp - 176], rdx
        push 17
        pop rbx
        sub rbx, r14
        mov rdi, r13
        mov esi, ebx
        lea rdx, [objtool_L_str_215]
        call ar_label
        test eax, eax
        je objtool_LBB3_574
        mov r15, qword[rbp - 72]
        cmp r15d, 8
        mov rdx, qword[rbp - 176]
        mov rsi, qword[rbp - 160]
        mov rdi, qword[rbp - 168]
        jne objtool_LBB3_567
        cmp r14d, 16
        je objtool_LBB3_566
        mov dword[archive+52], 8
        push 8
        pop rax
        mov dword[rbp - 104], eax
objtool_LBB3_566:
        mov qword[archive], rdi
        mov dword[archive+24], esi
        mov rax, rdi
        mov qword[rbp - 112], rdi
        jmp objtool_LBB3_614
objtool_LBB3_567:
        cmp qword[rbp - 112], 0
        je objtool_LBB3_889
        cmp dword[rbp - 88], 0
        jne objtool_LBB3_889
        cmp dword[rbp - 104], 4
        jne objtool_LBB3_889
        cmp qword[rbp - 96], 0
        jne objtool_LBB3_889
        cmp r14d, 16
        jne objtool_LBB3_889
        mov rcx, qword[rbp - 80]
        mov eax, ecx
        and eax, 1
        add eax, ecx
        add eax, 68
        cmp dword[rbp - 72], eax
        jne objtool_LBB3_889
        mov qword[archive+8], rdi
        mov dword[archive+28], esi
        mov dword[rbp - 88], 0
        mov rax, rdi
        mov qword[rbp - 96], rdi
        mov rax, qword[rbp - 80]
        mov esi, eax
        push 4
        pop rax
        mov dword[rbp - 104], eax
objtool_LBB3_636:
        mov r15, qword[rbp - 72]
        jmp objtool_LBB3_614
objtool_LBB3_574:
        cmp r14d, 15
        mov rdx, qword[rbp - 176]
        mov rsi, qword[rbp - 160]
        mov r8, qword[rbp - 168]
        jne objtool_LBB3_585
        cmp byte[r13], 47
        jne objtool_LBB3_597
        cmp byte[r13 + 1], 47
        jne objtool_LBB3_597
        cmp qword[rbp - 152], 0
        jne objtool_LBB3_889
        cmp dword[rbp - 128], 0
        jne objtool_LBB3_889
        cmp dword[rbp - 88], 0
        jne objtool_LBB3_889
        mov qword[archive+16], r8
        mov dword[archive+36], esi
        mov dword[archive+32], esi
        xor eax, eax
objtool_LBB3_581:
        cmp rsi, rax
        je objtool_LBB3_619
        movzx ecx, byte[r8 + rax]
        cmp ecx, 10
        je objtool_LBB3_619
        test ecx, ecx
        je objtool_LBB3_618
        inc rax
        jmp objtool_LBB3_581
objtool_LBB3_585:
        and dword[rbp - 320], 0
        cmp ebx, 3
        jb objtool_LBB3_598
        mov rdi, r13
        lea rsi, [objtool_L_str_213]
        call starts
        test eax, eax
        je objtool_LBB3_598
        cmp qword[rbp - 152], 0
        mov r15, qword[rbp - 72]
        jne objtool_LBB3_889
        cmp qword[rbp - 112], 0
        je objtool_LBB3_590
        cmp dword[rbp - 88], 0
        je objtool_LBB3_889
objtool_LBB3_590:
        lea rdi, [r13 + 3]
        push 14
        pop rsi
        sub esi, r14d
        push 10
        pop rdx
        lea rcx, [rbp - 320]
        call ar_number
        mov rcx, qword[rbp - 160]
        test eax, eax
        je objtool_LBB3_889
        mov eax, dword[rbp - 320]
        mov qword[rbp - 184], rax
        test eax, eax
        je objtool_LBB3_889
        cmp dword[rbp - 184], ecx
        ja objtool_LBB3_889
        cmp dword[rbp - 184], 272
        ja objtool_LBB3_889
        mov rax, qword[rbp - 184]
        mov rdx, qword[rbp - 208]
objtool_LBB3_595:
        mov r14, rax
        sub rax, 1
        jb objtool_LBB3_615
        cmp byte[rdx + r14], 0
        je objtool_LBB3_595
        jmp objtool_LBB3_616
objtool_LBB3_597:
        and dword[rbp - 320], 0
objtool_LBB3_598:
        and dword[archive+64], 0
        push 16
        pop rax
        sub rax, r14
        mov r14, rax
        cmp byte[r13 + r15], 47
        cmovne r14d, ebx
        xor eax, eax
        mov qword[rbp - 184], rax
        mov rbx, r13
        mov r15, qword[rbp - 72]
objtool_LBB3_599:
        cmp byte[r13], 47
        mov qword[rbp - 72], r14
        jne objtool_LBB3_607
        inc r13
        lea esi, [r14 - 1]
        mov rdi, r13
        push 10
        pop rdx
        lea rcx, [rbp - 344]
        call ar_number
        test eax, eax
        je objtool_LBB3_889
        mov eax, dword[rbp - 344]
        cmp eax, dword[rbp - 144]
        jae objtool_LBB3_889
        test rax, rax
        je objtool_LBB3_604
        lea ecx, [rax - 1]
        cmp dword[rbp - 120], 0
        mov rdx, qword[rbp - 152]
        movzx ecx, byte[rdx + rcx]
        mov edx, 0
        push 10
        pop rsi
        cmove edx, esi
        cmp edx, ecx
        jne objtool_LBB3_889
objtool_LBB3_604:
        mov rcx, qword[rbp - 152]
        cmp byte[rcx + rax], 32
        jb objtool_LBB3_889
objtool_LBB3_605:
        cmp dword[rbp - 128], 4096
        mov rsi, qword[rbp - 160]
        mov r8, qword[rbp - 72]
        je objtool_LBB3_889
        mov rcx, qword[rbp - 128]
        mov eax, ecx
        inc ecx
        mov dword[archive+40], ecx
        imul rax, rax, 40
        mov rdi, qword[rbp - 184]
        sub esi, edi
        lea rdx, [archive]
        mov dword[rax + rdx + 80], r15d
        mov dword[rax + rdx + 84], esi
        and dword[rax + rdx + 88], 0
        mov dword[rax + rdx + 92], edi
        mov dword[rax + rdx + 96], r8d
        xorps xmm0, xmm0
        movups dqword[rax + rdx + 100], xmm0
        and dword[rax + rdx + 116], 0
        mov eax, ecx
        mov qword[rbp - 128], rax
        mov rcx, qword[rbp - 80]
        jmp objtool_LBB3_613
objtool_LBB3_607:
        mov rdi, rbx
        mov esi, r14d
        call ar_name
        test eax, eax
        je objtool_LBB3_889
        mov rdi, rbx
        mov esi, r14d
        lea rdx, [objtool_L_str_216]
        call ar_label
        mov dword[rbp - 208], eax
        mov rdi, rbx
        mov esi, r14d
        lea rdx, [objtool_L_str_217]
        call ar_label
        mov r13d, eax
        mov r14b, 1
        test eax, eax
        jne objtool_LBB3_611
        mov rdi, rbx
        mov rsi, qword[rbp - 72]
        lea rdx, [objtool_L_str_218]
        call ar_label
        test eax, eax
        setne r14b
        or eax, dword[rbp - 208]
        jne objtool_LBB3_611
        mov rdi, rbx
        mov rsi, qword[rbp - 72]
        lea rdx, [objtool_L_str_219]
        call ar_label
        test eax, eax
        je objtool_LBB3_605
objtool_LBB3_611:
        cmp r15d, 8
        mov rcx, qword[rbp - 160]
        jne objtool_LBB3_889
        mov rsi, qword[rbp - 184]
        mov eax, esi
        mov rdx, qword[rbp - 168]
        add rdx, rax
        mov qword[archive], rdx
        sub ecx, esi
        mov dword[archive+24], ecx
        movzx eax, r14b
        lea eax, [4*rax + 4]
        mov dword[rbp - 88], eax
        mov dword[archive+44], eax
        mov dword[archive+60], 1
        mov dword[archive+48], esi
        or r13d, dword[rbp - 208]
        mov dword[archive+56], r13d
        mov rax, rdx
        mov qword[rbp - 112], rdx
objtool_LBB3_613:
        mov rdx, qword[rbp - 176]
        mov esi, ecx
objtool_LBB3_614:
        add r15d, edx
        add r15d, 60
        mov ecx, esi
        jmp objtool_LBB3_544
objtool_LBB3_615:
        xor r14d, r14d
objtool_LBB3_616:
        mov rbx, qword[rbp - 168]
        mov dword[archive+60], 1
        mov rax, qword[rbp - 184]
        add eax, r15d
        add eax, 60
        add ecx, r15d
        add ecx, 60
        or ecx, eax
        test cl, 7
        je objtool_LBB3_599
        and dword[archive+64], 0
        jmp objtool_LBB3_599
objtool_LBB3_618:
        mov dword[archive+72], 1
        push 1
        pop rax
        mov dword[rbp - 120], eax
objtool_LBB3_619:
        xor eax, eax
        mov qword[rbp - 128], rax
        xor ebx, ebx
        cmp dword[rbp - 120], 0
        sete bl
        mov r14d, 0
        push 10
        pop rax
        cmove r14d, eax
        neg ebx
        xor ecx, ecx
objtool_LBB3_620:
        cmp ecx, esi
        jae objtool_LBB3_635
        lea eax, [rcx + 1]
        mov edi, ecx
        cmp eax, esi
        jne objtool_LBB3_624
        mov al, byte[r8 + rdi]
        cmp al, r14b
        je objtool_LBB3_634
        cmp al, 10
        je objtool_LBB3_634
objtool_LBB3_624:
        cmp ecx, esi
        mov r15d, esi
        cmova r15d, ecx
        mov rax, rdi
objtool_LBB3_625:
        cmp rax, rsi
        jae objtool_LBB3_629
        cmp byte[r8 + rax], r14b
        je objtool_LBB3_628
        inc rax
        jmp objtool_LBB3_625
objtool_LBB3_628:
        mov r15d, eax
objtool_LBB3_629:
        cmp r15d, esi
        je objtool_LBB3_889
        cmp r15d, ecx
        je objtool_LBB3_889
        cmp dword[rbp - 120], 0
        jne objtool_LBB3_633
        lea eax, [r15 - 1]
        cmp byte[r8 + rax], 47
        jne objtool_LBB3_889
objtool_LBB3_633:
        add rdi, r8
        mov esi, ebx
        sub esi, ecx
        add esi, r15d
        call ar_name
        mov r8, qword[rbp - 168]
        mov rsi, qword[rbp - 160]
        mov rdx, qword[rbp - 176]
        xor ecx, ecx
        test eax, eax
        setne cl
        add ecx, r15d
        test eax, eax
        jne objtool_LBB3_620
        jmp objtool_LBB3_889
objtool_LBB3_634:
        mov dword[archive+36], ecx
objtool_LBB3_635:
        mov eax, esi
        mov dword[rbp - 144], esi
        mov rax, qword[rbp - 80]
        mov esi, eax
        mov dword[rbp - 88], 0
        mov rax, r8
        mov qword[rbp - 152], r8
        jmp objtool_LBB3_636
objtool_LBB3_637:
        lea rbx, [objtool_L_str_196]
        test r14d, -64
        je objtool_LBB3_894
        lea rbx, [objtool_L_str_196]
        cmp ecx, 1
        je objtool_LBB3_894
        mov rax, qword[source_bytes]
        cmp word[rax], 23117
        lea rbx, [objtool_L_str_196]
        je objtool_LBB3_533
        jmp objtool_LBB3_894
objtool_LBB3_640:
        cmp byte[rbp - 44], 0
        je objtool_LBB3_649
        mov rdi, r12
        call writable
        lea rbx, [objtool_L_str_197]
        test eax, eax
        je objtool_LBB3_894
        cmp dword[map_count], 0
        je objtool_LBB3_649
        mov rdi, r12
        lea rsi, [path_a]
        call normalize
        lea rbx, [objtool_L_str_197]
        test eax, eax
        je objtool_LBB3_894
        lea rbx, [map_files]
        xor r14d, r14d
objtool_LBB3_645:
        mov eax, dword[map_count]
        cmp r14, rax
        jae objtool_LBB3_649
        mov rdi, qword[rbx]
        call distinct
        inc r14
        add rbx, 8
        test eax, eax
        jne objtool_LBB3_645
        lea rbx, [objtool_L_str_197]
        jmp objtool_LBB3_894
objtool_LBB3_648:
        mov rdi, r13
        call rewrite_object
        jmp objtool_LBB3_891
objtool_LBB3_649:
        xor ebx, ebx
objtool_LBB3_650:
        movsxd rax, dword[rule_count]
        cmp rbx, rax
        jge objtool_LBB3_672
        imul r14, rbx, 48
        lea rax, [rules]
        cmp dword[r14 + rax], 12
        jl objtool_LBB3_669
        lea r15, [rules]
        mov rdi, qword[r14 + r15 + 16]
        lea rsi, [path_a]
        call normalize
        test eax, eax
        je objtool_LBB3_670
        cmp byte[rbp - 44], 0
        je objtool_LBB3_655
        mov rdi, r12
        call distinct
        test eax, eax
        je objtool_LBB3_670
objtool_LBB3_655:
        lea rax, [r15 + r14]
        cmp dword[rax], 14
        jne objtool_LBB3_669
        mov rdi, r13
        call distinct
        test eax, eax
        je objtool_LBB3_670
        lea rax, [rules]
        add rax, r14
        add rax, 16
        mov rdi, qword[rax]
        call writable
        test eax, eax
        je objtool_LBB3_670
        lea r14, [map_files]
        xor r15d, r15d
objtool_LBB3_659:
        mov eax, dword[map_count]
        cmp r15, rax
        jae objtool_LBB3_661
        mov rdi, qword[r14]
        call distinct
        inc r15
        add r14, 8
        test eax, eax
        jne objtool_LBB3_659
        jmp objtool_LBB3_670
objtool_LBB3_661:
        mov eax, dword[rule_count]
        lea r14, [rules+16]
        xor r15d, r15d
objtool_LBB3_662:
        movsxd rcx, eax
        cmp r15, rcx
        jge objtool_LBB3_669
        mov ecx, dword[r14 - 16]
        lea edx, [rcx - 12]
        cmp edx, 2
        jae objtool_LBB3_666
objtool_LBB3_664:
        mov rdi, qword[r14]
        call distinct
        test eax, eax
        je objtool_LBB3_670
        mov eax, dword[rule_count]
        jmp objtool_LBB3_668
objtool_LBB3_666:
        cmp ecx, 14
        jne objtool_LBB3_668
        cmp r15, rbx
        jb objtool_LBB3_664
objtool_LBB3_668:
        inc r15
        add r14, 48
        jmp objtool_LBB3_662
objtool_LBB3_669:
        inc rbx
        lea r15, [files]
        jmp objtool_LBB3_650
objtool_LBB3_670:
        lea rbx, [objtool_L_str_197]
objtool_LBB3_671:
        lea r15, [files]
        jmp objtool_LBB3_894
objtool_LBB3_672:
        cmp byte[editing], 1
        jne objtool_LBB3_536
        xor r14d, r14d
        xor ebx, ebx
        mov qword[rbp - 56], r12
objtool_LBB3_674:
        movsxd rcx, eax
        cmp r14, rcx
        jge objtool_LBB3_536
        imul rdi, r14, 48
        lea rdx, [rules]
        mov ecx, dword[rdi + rdx]
        and ecx, -2
        cmp ecx, 12
        jne objtool_LBB3_698
        mov eax, ebx
        mov r8, qword[section_bytes]
        mov qword[rbp - 72], rax
        add r8, rax
        cmp byte[rdi + rdx + 46], 0
        mov r12, qword[rdi + rdx + 16]
        mov rsi, 35184372090881
        mov qword[rbp - 64], rdi
        je objtool_LBB3_696
        mov dword[rbp - 80], ebx
        lea rax, [r12 + 1]
        mov rbx, r12
objtool_LBB3_678:
        movzx ecx, byte[rax - 1]
        lea edx, [rcx - 47]
        cmp edx, 45
        ja objtool_LBB3_681
        bt rsi, rdx
        jae objtool_LBB3_681
        mov rbx, rax
        jmp objtool_LBB3_682
objtool_LBB3_681:
        test ecx, ecx
        je objtool_LBB3_683
objtool_LBB3_682:
        inc rax
        jmp objtool_LBB3_678
objtool_LBB3_683:
        mov qword[rbp - 112], r8
        mov rdi, rbx
        call length
        test eax, eax
        je objtool_LBB3_699
        mov qword[rbp - 104], r14
        mov r14d, eax
        and r14d, -4
        mov edx, 67108864
        sub edx, dword[rbp - 80]
        lea ecx, [r14 + 8]
        cmp ecx, edx
        ja objtool_LBB3_699
        mov dword[rbp - 88], eax
        mov dword[rbp - 96], ecx
        mov rsi, qword[result_bytes]
        mov rdi, r12
        mov edx, 67108864
        call snapshot
        test rax, rax
        js objtool_LBB3_699
        add r14d, 4
        mov rcx, qword[result_bytes]
        push -1
        pop r15
        xor edx, edx
        push 8
        pop r8
objtool_LBB3_687:
        cmp rdx, rax
        je objtool_LBB3_692
        movzx esi, byte[rcx + rdx]
        xor r15d, esi
        mov esi, r8d
objtool_LBB3_689:
        sub esi, 1
        jb objtool_LBB3_691
        mov edi, r15d
        shr edi, 1
        and r15d, 1
        neg r15d
        and r15d, -306674912
        xor r15d, edi
        jmp objtool_LBB3_689
objtool_LBB3_691:
        inc rdx
        jmp objtool_LBB3_687
objtool_LBB3_692:
        mov r12d, dword[rbp - 88]
        mov rdi, qword[rbp - 112]
        mov rsi, rbx
        mov rdx, r12
        call memcpy
        mov rsi, qword[rbp - 112]
        add r12, rsi
        mov eax, r14d
        sub eax, dword[rbp - 88]
        xor ecx, ecx
        mov ebx, dword[rbp - 80]
        mov rdx, qword[rbp - 64]
objtool_LBB3_693:
        cmp rax, rcx
        je objtool_LBB3_695
        mov byte[r12 + rcx], 0
        inc rcx
        jmp objtool_LBB3_693
objtool_LBB3_695:
        mov eax, r14d
        not r15d
        mov dword[rsi + rax], r15d
        mov eax, dword[rbp - 96]
        lea r15, [files]
        mov r14, qword[rbp - 104]
        jmp objtool_LBB3_697
objtool_LBB3_696:
        mov edx, 67108864
        sub edx, ebx
        mov rdi, r12
        mov rsi, r8
        call snapshot
        mov rdx, qword[rbp - 64]
        test rax, rax
        js objtool_LBB3_699
objtool_LBB3_697:
        mov rsi, qword[rbp - 72]
        add rsi, qword[section_bytes]
        lea rcx, [rules]
        mov qword[rdx + rcx + 32], rsi
        mov dword[rdx + rcx + 40], eax
        add ebx, eax
        mov eax, dword[rule_count]
        mov r12, qword[rbp - 56]
objtool_LBB3_698:
        inc r14
        jmp objtool_LBB3_674
objtool_LBB3_699:
        lea rbx, [objtool_L_str_198]
        jmp objtool_LBB3_894
objtool_LBB3_700:
        cmp qword[rbp - 112], 0
        je objtool_LBB3_723
        cmp dword[rbp - 88], 0
        je objtool_LBB3_704
        push 1
        pop rdi
        call bsd_check_map
        test eax, eax
        je objtool_LBB3_718
        mov dword[archive+68], 1
        jmp objtool_LBB3_723
objtool_LBB3_704:
        mov ebx, ecx
        lea rax, [objtool_L_str_207]
        sub ebx, dword[rbp - 104]
        jb objtool_LBB3_890
        mov rdi, qword[rbp - 112]
        mov r14d, dword[rbp - 104]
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
        mov rcx, qword[rbp - 80]
        ja objtool_LBB3_890
        mov r15d, ecx
        mov rdx, qword[rbp - 88]
        lea r14d, [rdx + 1]
        mov eax, dword[rbp - 104]
        imul r14d, eax
        mov r12d, eax
        mov rax, qword[rbp - 112]
        add r12, rax
        mov edx, edx
        mov qword[rbp - 72], rdx
        xor r13d, r13d
objtool_LBB3_707:
        mov ebx, r14d
        cmp r13, qword[rbp - 72]
        jae objtool_LBB3_878
        cmp r14d, ecx
        jae objtool_LBB3_878
        cmp byte[rax + rbx], 0
        je objtool_LBB3_889
        mov esi, dword[rbp - 104]
        mov edi, esi
        imul edi, r13d
        add rdi, r12
        xor edx, edx
        call ar_read
        mov edi, eax
        call ar_target
        test eax, eax
        je objtool_LBB3_889
        mov rcx, qword[rbp - 80]
        cmp r14d, ecx
        cmovbe r14d, ecx
        mov rax, qword[rbp - 112]
objtool_LBB3_712:
        cmp r15, rbx
        je objtool_LBB3_716
        cmp byte[rax + rbx], 0
        je objtool_LBB3_715
        inc rbx
        jmp objtool_LBB3_712
objtool_LBB3_715:
        mov r14d, ebx
objtool_LBB3_716:
        cmp r14d, r15d
        je objtool_LBB3_889
        inc r14d
        inc r13
        jmp objtool_LBB3_707
objtool_LBB3_718:
        mov eax, dword[archive+40]
        imul rax, rax, 40
        xor ecx, ecx
        lea rdx, [archive]
objtool_LBB3_719:
        cmp rax, rcx
        je objtool_LBB3_721
        mov byte[rcx + rdx + 117], 0
        add rcx, 40
        jmp objtool_LBB3_719
objtool_LBB3_721:
        xor edi, edi
        call bsd_check_map
        mov ecx, eax
objtool_LBB3_722:
        lea rax, [objtool_L_str_207]
        test ecx, ecx
        je objtool_LBB3_890
objtool_LBB3_723:
        mov r15, qword[ar_stage]
        test r15, r15
        jne objtool_LBB3_725
        mov edi, 67108864
        call workspace
        mov r15, rax
        mov qword[ar_stage], rax
        lea rax, [objtool_L_str_208]
        test r15, r15
        je objtool_LBB3_890
objtool_LBB3_725:
        xor r14d, r14d
        cmp dword[archive+60], 0
        mov qword[rbp - 104], r15
        jne objtool_LBB3_746
        xor ebx, ebx
        cmp dword[archive+72], 0
        setne bl
        mov rsi, qword[archive+16]
        xor r14d, r14d
        test rsi, rsi
        sete r14b
        cmp qword[archive+8], 0
        cmove r14d, ebx
        mov r13d, dword[archive+32]
        test rsi, rsi
        je objtool_LBB3_728
        lea rdi, [r15 + 60]
        mov rdx, r13
        call memcpy
objtool_LBB3_728:
        or bl, r14b
        movzx eax, bl
        push 2
        pop rcx
        sub ecx, eax
        mov qword[rbp - 72], rcx
        lea rax, [r15 + 60]
        mov qword[rbp - 88], rax
        mov eax, dword[archive+32]
        mov dword[rbp - 80], eax
        mov eax, dword[archive+36]
        mov dword[rbp - 112], eax
        mov r12d, dword[archive+40]
        xor r15d, r15d
        mov rdx, qword[rbp - 64]
objtool_LBB3_729:
        cmp r15, r12
        jae objtool_LBB3_743
        imul rax, r15, 40
        lea rcx, [archive]
        mov esi, dword[rax + rcx + 80]
        cmp byte[rdx + rsi], 47
        je objtool_LBB3_742
        add rsi, rdx
        lea r14, [rax + rcx]
        add r14, 96
        mov edx, dword[r14]
        xor ecx, ecx
objtool_LBB3_732:
        cmp rdx, rcx
        je objtool_LBB3_736
        cmp byte[rsi + rcx], 47
        je objtool_LBB3_735
        inc rcx
        jmp objtool_LBB3_732
objtool_LBB3_735:
        cmp edx, ecx
        jne objtool_LBB3_737
objtool_LBB3_736:
        mov rdx, qword[rbp - 64]
        jmp objtool_LBB3_742
objtool_LBB3_737:
        cmp r13d, dword[rbp - 80]
        cmove r13d, dword[rbp - 112]
        mov rcx, qword[rbp - 72]
        add ecx, edx
        mov edi, 67108804
        sub edi, r13d
        cmp ecx, edi
        ja objtool_LBB3_877
        lea ecx, [r13 + 1]
        lea rdi, [archive]
        mov dword[rax + rdi + 100], ecx
        mov edi, r13d
        add rdi, qword[rbp - 88]
        call memcpy
        add r13d, dword[r14]
        test bl, bl
        je objtool_LBB3_740
        xor eax, eax
        mov rdx, qword[rbp - 64]
        mov rsi, qword[rbp - 104]
        jmp objtool_LBB3_741
objtool_LBB3_740:
        lea ecx, [r13 + 1]
        add r13d, 60
        mov rsi, qword[rbp - 104]
        mov byte[rsi + r13], 47
        mov al, 10
        mov r13d, ecx
        mov rdx, qword[rbp - 64]
objtool_LBB3_741:
        lea ecx, [r13 + 1]
        add r13d, 60
        mov byte[rsi + r13], al
        mov r13d, ecx
objtool_LBB3_742:
        inc r15
        jmp objtool_LBB3_729
objtool_LBB3_743:
        mov rax, qword[archive+16]
        test r13d, r13d
        mov r14d, 0
        mov rbx, qword[rbp - 104]
        jne objtool_LBB3_745
        test rax, rax
        je objtool_LBB3_746
objtool_LBB3_745:
        lea rsi, [rax - 60]
        test rax, rax
        cmove rsi, rax
        mov rdi, rbx
        mov edx, r13d
        call ar_header
        mov byte[rbx + 1], 47
        mov eax, r13d
        and eax, 1
        lea r14d, [rax + r13]
        add r14d, 60
        lea rax, [objtool_L_str_209]
        cmp r14d, 67108856
        ja objtool_LBB3_890
objtool_LBB3_746:
        xor r12d, r12d
        lea r15, [archive]
        mov rdi, qword[rbp - 64]
objtool_LBB3_747:
        mov eax, dword[archive+40]
        mov ecx, r14d
        mov qword[rbp - 88], rcx
        cmp r12, rax
        mov qword[rbp - 112], r14
        jae objtool_LBB3_853
        imul rcx, r12, 40
        mov qword[rbp - 72], rcx
        mov edx, dword[rcx + r15 + 80]
        mov eax, dword[rcx + r15 + 92]
        mov qword[rbp - 104], rdx
        lea rsi, [rdi + rdx]
        lea r13, [rax + rsi + 60]
        mov qword[source_bytes], r13
        mov ebx, dword[rcx + r15 + 84]
        mov dword[input_size], ebx
        cmp rbx, 4
        mov qword[rbp - 96], r12
        jb objtool_LBB3_750
        mov eax, dword[r13]
        cmp eax, 1179403647
        sete dl
        jmp objtool_LBB3_752
objtool_LBB3_750:
        cmp ebx, 2
        jb objtool_LBB3_756
        movzx eax, word[r13]
        xor edx, edx
objtool_LBB3_752:
        cmp ax, -31132
        je objtool_LBB3_754
        movzx eax, ax
        cmp eax, 332
        jne objtool_LBB3_757
objtool_LBB3_754:
        mov cl, 1
        test dl, dl
        jne objtool_LBB3_780
        mov r12, r14
        xor r14d, r14d
        jmp objtool_LBB3_786
objtool_LBB3_756:
        mov qword[rbp - 120], rsi
        mov dword[rbp - 152], 0
        jmp objtool_LBB3_758
objtool_LBB3_757:
        mov dword[rbp - 152], edx
        mov qword[rbp - 120], rsi
objtool_LBB3_758:
        call big_object
        test eax, eax
        setne cl
        mov rdi, rbx
        cmp edi, 4
        jb objtool_LBB3_778
        test eax, eax
        jne objtool_LBB3_778
        cmp dword[r13], -65536
        jne objtool_LBB3_778
        cmp edi, 20
        jb objtool_LBB3_875
        mov qword[rbp - 80], rdi
        cmp word[r13 + 4], 0
        jne objtool_LBB3_875
        movzx edi, word[r13 + 6]
        call coff_target
        test eax, eax
        je objtool_LBB3_875
        mov eax, dword[r13 + 12]
        mov rdx, qword[rbp - 80]
        lea ecx, [rdx - 20]
        cmp eax, ecx
        ja objtool_LBB3_875
        add rax, 20
        mov ecx, edx
        sub ecx, eax
        jne objtool_LBB3_815
objtool_LBB3_766:
        mov qword[rbp - 128], r13
        movzx edx, word[r13 + 18]
        cmp edx, 19
        ja objtool_LBB3_937
        mov ecx, edx
        and ecx, 3
        mov dword[rbp - 160], ecx
        cmp ecx, 3
        je objtool_LBB3_937
        cmp dx, 3
        mov r10, qword[rbp - 128]
        ja objtool_LBB3_770
        cmp word[r10 + 16], 0
        je objtool_LBB3_937
objtool_LBB3_770:
        and edx, -4
        xor ecx, ecx
        cmp edx, 16
        sete cl
        or ecx, 2
        mov edx, eax
        xor esi, esi
        push 20
        pop rdi
objtool_LBB3_771:
        cmp esi, ecx
        je objtool_LBB3_821
        mov r9d, edi
        cmp edi, eax
        mov r8d, eax
        cmova r8d, edi
objtool_LBB3_773:
        cmp r9, rdx
        jae objtool_LBB3_777
        cmp byte[r10 + r9], 0
        je objtool_LBB3_776
        inc r9
        jmp objtool_LBB3_773
objtool_LBB3_776:
        mov r8d, r9d
objtool_LBB3_777:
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
        jne objtool_LBB3_771
        jmp objtool_LBB3_852
objtool_LBB3_778:
        test eax, eax
        sete al
        mov r9d, dword[rbp - 152]
        mov edx, r9d
        not dl
        test dl, al
        mov r8, qword[rbp - 72]
        mov rsi, qword[rbp - 120]
        jne objtool_LBB3_782
        test r9b, r9b
        je objtool_LBB3_784
objtool_LBB3_780:
        mov eax, dword[input_format]
        cmp eax, 3
        je objtool_LBB3_851
        mov r12, r14
        mov r14b, 1
        cmp eax, 8
        jne objtool_LBB3_785
        jmp objtool_LBB3_851
objtool_LBB3_782:
        mov qword[rbp - 128], r13
        cmp byte[r8 + r15 + 117], 0
        mov rbx, qword[rbp - 64]
        jne objtool_LBB3_908
        xor r13d, r13d
        xor r11d, r11d
        jmp objtool_LBB3_795
objtool_LBB3_784:
        mov r12, r14
        xor r14d, r14d
objtool_LBB3_785:
        test cl, cl
        je objtool_LBB3_788
objtool_LBB3_786:
        mov eax, dword[input_format]
        cmp eax, 2
        je objtool_LBB3_851
        mov rbx, rsi
        mov r13b, 1
        cmp eax, 7
        jne objtool_LBB3_789
        jmp objtool_LBB3_851
objtool_LBB3_788:
        mov rbx, rsi
        xor r13d, r13d
objtool_LBB3_789:
        xor edi, edi
        call rewrite_object
        test rax, rax
        jne objtool_LBB3_890
        mov rdx, qword[result_bytes]
        mov edi, dword[used]
        mov eax, dword[elf32]
        test eax, eax
        sete cl
        and cl, r13b
        cmp cl, 1
        mov r8, qword[rbp - 72]
        mov rsi, rbx
        mov r11d, r14d
        mov qword[rbp - 128], rdx
        jne objtool_LBB3_792
        mov eax, dword[coff_width]
        mov byte[r8 + r15 + 116], al
        lea rcx, [rdx + 8]
        add rdx, 48
        cmp eax, 20
        cmove rcx, rdx
        mov edx, dword[rcx]
        mov dword[r8 + r15 + 104], edx
        mov ecx, dword[rcx + 4]
        mov dword[r8 + r15 + 108], ecx
        imul ecx, eax
        add ecx, edx
        mov dword[r8 + r15 + 112], ecx
        mov r13b, 1
        mov rax, qword[rbp - 104]
        mov r14, r12
        mov rbx, qword[rbp - 64]
        jmp objtool_LBB3_796
objtool_LBB3_792:
        mov ecx, dword[symtab]
        test rcx, rcx
        mov r14, r12
        mov rbx, qword[rbp - 64]
        je objtool_LBB3_795
        mov rdx, qword[new_index]
        mov ecx, dword[rdx + 4*rcx]
        test rcx, rcx
        je objtool_LBB3_795
        xor edx, edx
        test eax, eax
        sete dl
        mov r10, qword[new_sections]
        shl rcx, 6
        mov r9, rdi
        mov edi, dword[r10 + rcx + 24]
        mov dword[r8 + r15 + 104], edi
        mov byte[r8 + r15 + 119], al
        mov rax, qword[r10 + rcx + 32]
        lea rdi, [8*rdx + 16]
        xor edx, edx
        div rdi
        mov rdi, r9
        mov dword[r8 + r15 + 108], eax
        mov eax, dword[r10 + rcx + 40]
        shl rax, 6
        mov eax, dword[r10 + rax + 24]
        mov dword[r8 + r15 + 112], eax
objtool_LBB3_795:
        mov rax, qword[rbp - 104]
objtool_LBB3_796:
        lea r10, [rbx + rax]
        add r10, 60
        mov r9, r15
        lea rbx, [r8 + r15]
        add rbx, 92
        mov eax, dword[archive+64]
        mov ecx, edi
        neg ecx
        and ecx, 7
        test r11b, r11b
        mov r15d, 0
        cmovne r15d, ecx
        test r13b, r13b
        cmovne r15d, ecx
        test eax, eax
        cmove r15d, eax
        mov edx, dword[rbx]
        test edx, edx
        cmove r10, rsi
        mov qword[rbp - 120], r10
        cmp dword[archive+60], 0
        je objtool_LBB3_798
        mov eax, dword[r8 + r9 + 96]
        push 4
        pop rdx
        sub edx, r14d
        sub edx, eax
        and edx, 7
        add edx, eax
        mov dword[rbx], edx
objtool_LBB3_798:
        mov qword[rbp - 80], rdi
        add edx, r15d
        add edx, edi
        mov eax, edx
        and eax, 1
        lea r13d, [rax + rdx]
        add r13d, 60
        mov eax, 67108864
        sub eax, r14d
        cmp r13d, eax
        ja objtool_LBB3_874
        mov rax, r14
        lea r14, [archive]
        mov dword[r8 + r14 + 88], eax
        mov rax, qword[ar_stage]
        mov rdi, qword[rbp - 88]
        mov qword[rbp - 104], rax
        add rdi, rax
        mov r12, rdi
        call ar_header
        mov rax, qword[rbp - 72]
        cmp dword[rax + r14 + 100], 0
        je objtool_LBB3_808
        add rax, r14
        add rax, 100
        xor ecx, ecx
        mov r14, r12
objtool_LBB3_801:
        cmp rcx, 16
        je objtool_LBB3_803
        mov byte[r14 + rcx], 32
        inc rcx
        jmp objtool_LBB3_801
objtool_LBB3_803:
        mov byte[r14], 47
        lea rdi, [r14 + 1]
        mov esi, dword[rax]
        dec esi
        call ar_decimal
        mov rsi, rbx
objtool_LBB3_804:
        mov eax, dword[rsi]
        mov rcx, r14
        add r14, rax
        lea rdi, [rcx + rax + 60]
        mov ebx, dword[rbp - 80]
        mov rsi, qword[rbp - 128]
        mov rdx, rbx
        call memcpy
        lea rax, [rbx + r14]
        add rax, 60
        mov ecx, r15d
        xor edx, edx
        lea r15, [archive]
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 112]
        mov r12, qword[rbp - 96]
objtool_LBB3_805:
        cmp rcx, rdx
        je objtool_LBB3_807
        mov byte[rax + rdx], 10
        inc rdx
        jmp objtool_LBB3_805
objtool_LBB3_807:
        add r13d, esi
        inc r12
        mov r14d, r13d
        jmp objtool_LBB3_747
objtool_LBB3_808:
        mov rsi, rbx
        cmp dword[rbx], 0
        mov r14, r12
        je objtool_LBB3_804
        mov rdi, r14
        lea rsi, [objtool_L_str_213]
        push 3
        pop rdx
        call memcpy
        mov rcx, rbx
        lea rdi, [r14 + 3]
        push 3
        pop rax
objtool_LBB3_810:
        cmp rax, 16
        je objtool_LBB3_812
        mov byte[r14 + rax], 32
        inc rax
        jmp objtool_LBB3_810
objtool_LBB3_812:
        mov esi, dword[rcx]
        call ar_decimal
        lea rdi, [r14 + 60]
        lea rax, [archive]
        mov rcx, qword[rbp - 72]
        mov r14d, dword[rcx + rax + 96]
        mov rsi, qword[rbp - 120]
        mov rdx, r14
        call memcpy
        mov rsi, rbx
        lea rax, [r12 + r14]
        add rax, 60
        mov ecx, dword[rbx]
        sub ecx, r14d
        mov r14, r12
        xor edx, edx
objtool_LBB3_813:
        cmp rcx, rdx
        je objtool_LBB3_804
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB3_813
objtool_LBB3_815:
        test dl, 7
        jne objtool_LBB3_943
        cmp ecx, 7
        ja objtool_LBB3_943
        cmp dword[archive+64], 0
        je objtool_LBB3_943
        mov rcx, rax
        mov rdx, qword[rbp - 80]
objtool_LBB3_819:
        cmp rcx, rdx
        jae objtool_LBB3_766
        cmp byte[r13 + rcx], 10
        lea rcx, [rcx + 1]
        je objtool_LBB3_819
        jmp objtool_LBB3_873
objtool_LBB3_821:
        cmp edi, eax
        jne objtool_LBB3_946
        cmp dword[address_count], 0
        jne objtool_LBB3_940
        cmp byte[section_adjust+8], 0
        jne objtool_LBB3_940
        cmp byte[start_set], 0
        jne objtool_LBB3_940
        cmp byte[start_adjust+8], 0
        jne objtool_LBB3_940
        cmp byte[extract_symbol], 0
        jne objtool_LBB3_947
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB3_948
        cmp dword[add_count], 0
        jne objtool_LBB3_949
        mov eax, dword[input_format]
        cmp eax, 2
        je objtool_LBB3_938
        cmp eax, 7
        je objtool_LBB3_938
        mov eax, dword[output_format]
        cmp eax, 2
        je objtool_LBB3_938
        cmp eax, 7
        je objtool_LBB3_938
        test byte[elf_rules], 1
        jne objtool_LBB3_938
        test byte[debug_only], 1
        jne objtool_LBB3_938
        cmp dword[dwo], 0
        jne objtool_LBB3_938
        test byte[editing], 1
        jne objtool_LBB3_938
        cmp dword[debug_mode], 0
        jne objtool_LBB3_938
        mov rax, qword[rbp - 128]
        lea r15, [rax + 20]
        mov rbx, qword[result_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_231]
        push 6
        pop rdx
        call memcpy
        mov qword[rbp - 144], rbx
        add rbx, 6
        mov rdi, r15
        call length
        lea edx, [rax + 1]
        mov rdi, rbx
        mov r14, r15
        mov rsi, r15
        call memcpy
        cmp dword[prefix_len], 0
        jne objtool_LBB3_939
        push 4
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        jne objtool_LBB3_939
        push 4
        pop rdi
        mov rsi, qword[rbp - 144]
        call find_rule
        test rax, rax
        jne objtool_LBB3_939
        mov eax, dword[rule_count]
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        imul r12, rax, 48
        xor r13d, r13d
objtool_LBB3_842:
        cmp r12, r13
        lea rax, [rules]
        je objtool_LBB3_850
        cmp dword[r13 + rax], 6
        jne objtool_LBB3_849
        lea rax, [rules]
        mov r15, qword[r13 + rax + 8]
        mov rbx, qword[r13 + rax + 16]
        mov rdi, r15
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_849
        mov rdi, r14
        mov rsi, r15
        call same
        test eax, eax
        jne objtool_LBB3_876
        mov rdi, qword[rbp - 144]
        mov rsi, r15
        call same
        test eax, eax
        jne objtool_LBB3_876
        mov rdi, r14
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_876
        mov rdi, qword[rbp - 144]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_876
objtool_LBB3_849:
        add r13, 48
        jmp objtool_LBB3_842
objtool_LBB3_850:
        mov r14d, dword[rbp - 160]
        inc r14b
        lea r15, [archive]
        mov r8, qword[rbp - 72]
        mov byte[r8 + r15 + 118], r14b
        mov dword[archive+76], 1
        xor r13d, r13d
        mov rbx, qword[rbp - 64]
        mov r14, qword[rbp - 112]
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 120]
        mov rax, qword[rbp - 104]
        mov r11d, dword[rbp - 152]
        jmp objtool_LBB3_796
objtool_LBB3_851:
        lea rax, [objtool_L_str_210]
        jmp objtool_LBB3_890
objtool_LBB3_852:
        lea rax, [objtool_L_str_224]
        jmp objtool_LBB3_890
objtool_LBB3_853:
        mov rdi, qword[result_bytes]
        mov qword[rbp - 128], rdi
        lea rsi, [objtool_L_str_201]
        push 8
        pop rdx
        call memcpy
        cmp qword[archive], 0
        push 8
        pop rax
        mov dword[rbp - 72], eax
        je objtool_LBB3_977
        cmp byte[all], 1
        jne objtool_LBB3_858
        cmp dword[add_count], 0
        jne objtool_LBB3_858
        cmp dword[archive+76], 0
        jne objtool_LBB3_858
        cmp qword[archive+8], 0
        mov dword[rbp - 72], eax
        je objtool_LBB3_977
objtool_LBB3_858:
        cmp dword[dwo], 2
        mov dword[rbp - 72], eax
        je objtool_LBB3_977
        mov ecx, dword[archive+44]
        mov rax, qword[rbp - 128]
        add rax, 8
        mov qword[rbp - 144], rax
        mov eax, dword[archive+52]
        mov qword[rbp - 176], rax
        mov rax, rcx
        mov qword[rbp - 96], rcx
        test rcx, rcx
        je objtool_LBB3_861
        mov rax, qword[rbp - 64]
        lea rsi, [rax + 8]
        mov edx, dword[archive+48]
        add edx, 60
        mov rdi, qword[rbp - 144]
        call memcpy
objtool_LBB3_861:
        cmp qword[archive+8], 0
        je objtool_LBB3_863
        mov rsi, qword[archive]
        add rsi, -60
        mov rdi, qword[rbp - 144]
        push 60
        pop rbx
        mov rdx, rbx
        call memcpy
        mov rsi, qword[archive+8]
        add rsi, -60
        lea rdi, [rbp - 320]
        mov rdx, rbx
        call memcpy
objtool_LBB3_863:
        mov eax, dword[archive+48]
        cmp qword[rbp - 96], 0
        je objtool_LBB3_910
        mov ecx, eax
        and ecx, 7
        cmp ecx, 4
        je objtool_LBB3_910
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
objtool_LBB3_866:
        mov rcx, rax
        sub rax, 1
        jb objtool_LBB3_870
        movzx edi, byte[rdx + rcx]
        cmp rdi, 47
        ja objtool_LBB3_869
        bt r8, rdi
        jb objtool_LBB3_866
objtool_LBB3_869:
        cmp ecx, 21
        jae objtool_LBB3_957
objtool_LBB3_870:
        mov dword[archive+48], 20
        mov rax, qword[rbp - 128]
        lea rdi, [rax + 68]
        xor eax, eax
objtool_LBB3_871:
        cmp rax, 20
        je objtool_LBB3_909
        mov byte[rdi + rax], 0
        inc rax
        jmp objtool_LBB3_871
objtool_LBB3_873:
        lea rax, [objtool_L_str_222]
        jmp objtool_LBB3_890
objtool_LBB3_874:
        lea rax, [objtool_L_str_212]
        jmp objtool_LBB3_890
objtool_LBB3_875:
        lea rax, [objtool_L_str_220]
        jmp objtool_LBB3_890
objtool_LBB3_876:
        lea rax, [objtool_L_str_233]
        jmp objtool_LBB3_890
objtool_LBB3_877:
        lea rax, [objtool_L_str_209]
        jmp objtool_LBB3_890
objtool_LBB3_878:
        lea rax, [objtool_L_str_207]
        cmp r13, qword[rbp - 72]
        jb objtool_LBB3_890
        cmp r14d, ecx
        jne objtool_LBB3_941
objtool_LBB3_880:
        mov r14, qword[archive+8]
        test r14, r14
        je objtool_LBB3_723
        mov ecx, dword[archive+28]
        mov eax, dword[archive+40]
        mov qword[rbp - 80], rax
        lea edx, [4*rax + 8]
        lea rax, [objtool_L_str_207]
        mov dword[rbp - 104], ecx
        mov qword[rbp - 96], rdx
        cmp ecx, edx
        jb objtool_LBB3_890
        lea rax, [objtool_L_str_207]
        mov rcx, qword[rbp - 80]
        cmp dword[r14], ecx
        jne objtool_LBB3_890
        mov rax, qword[rbp - 80]
        lea ecx, [4*rax]
        mov esi, ecx
        lea rax, [objtool_L_str_207]
        mov rdx, qword[rbp - 88]
        mov qword[rbp - 120], rsi
        cmp dword[r14 + rsi + 4], edx
        jne objtool_LBB3_890
        lea rax, [objtool_L_str_207]
        cmp dword[rbp - 88], 8388608
        ja objtool_LBB3_890
        mov edx, dword[rbp - 104]
        sub edx, ecx
        add edx, -8
        shr edx, 1
        lea rax, [objtool_L_str_207]
        cmp edx, dword[rbp - 88]
        jb objtool_LBB3_890
        mov rax, qword[rbp - 80]
        lea rax, [4*rax + 4]
        xor ecx, ecx
        lea rdx, [archive+80]
objtool_LBB3_887:
        lea rsi, [rcx + 4]
        cmp rax, rsi
        je objtool_LBB3_979
        lea rdi, [rdx + 40]
        and ecx, -4
        mov r8d, dword[r14 + rcx + 4]
        mov rcx, rsi
        cmp r8d, dword[rdx]
        mov rdx, rdi
        je objtool_LBB3_887
objtool_LBB3_889:
        lea rax, [objtool_L_str_207]
objtool_LBB3_890:
        mov rcx, qword[rbp - 64]
        mov qword[source_bytes], rcx
        lea r15, [files]
objtool_LBB3_891:
        mov rbx, qword[address_error]
        test rbx, rbx
        mov r12, qword[rbp - 56]
        jne objtool_LBB3_894
        mov rbx, qword[transform_error]
        test rbx, rbx
        jne objtool_LBB3_894
        mov rbx, rax
        test rax, rax
        je objtool_LBB3_897
objtool_LBB3_894:
        cmp dword[name_conflict], 0
        lea rax, [objtool_L_str_13]
        cmovne rbx, rax
        test rbx, rbx
        mov r13, qword[rbp - 232]
        mov r12, qword[rbp - 136]
        je objtool_LBB3_896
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
objtool_LBB3_896:
        inc r12
        jmp objtool_LBB3_526
objtool_LBB3_897:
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
objtool_LBB3_898:
        movsxd rax, dword[rule_count]
        cmp r15, rax
        jge objtool_LBB3_902
        cmp dword[r14 - 40], 14
        jne objtool_LBB3_901
        mov rdi, qword[r14 - 24]
        mov rsi, qword[r14 - 8]
        mov edx, dword[r14]
        call publish
        test eax, eax
        je objtool_LBB3_907
objtool_LBB3_901:
        inc r15
        add r14, 48
        jmp objtool_LBB3_898
objtool_LBB3_902:
        cmp byte[rbp - 44], 0
        lea r15, [files]
        je objtool_LBB3_904
        mov edx, dword[used]
        mov rdi, r12
        mov rsi, rbx
        call publish
        lea rbx, [objtool_L_str_203]
        test eax, eax
        je objtool_LBB3_894
objtool_LBB3_904:
        cmp byte[rbp - 192], 0
        je objtool_LBB3_906
        push 11
        pop rdi
        push 12
        pop rsi
        mov rdx, r12
        lea rcx, [rbp - 432]
        mov r8, rsi
        call object_call
        lea rbx, [objtool_L_str_204]
        test rax, rax
        jne objtool_LBB3_894
objtool_LBB3_906:
        xor ebx, ebx
        jmp objtool_LBB3_894
objtool_LBB3_907:
        lea rbx, [objtool_L_str_202]
        jmp objtool_LBB3_671
objtool_LBB3_908:
        lea rax, [objtool_L_str_211]
        jmp objtool_LBB3_890
objtool_LBB3_909:
        mov edx, ecx
        call memcpy
        mov rdi, qword[rbp - 144]
        lea rsi, [objtool_L_str_235]
        push 16
        pop rdx
        call memcpy
        mov eax, dword[archive+48]
objtool_LBB3_910:
        mov rcx, qword[rbp - 128]
        lea rdx, [rcx + 68]
        mov qword[rbp - 392], rdx
        mov eax, eax
        and dword[rbp - 188], 0
        add rax, rcx
        add rax, 68
        mov qword[rbp - 216], rax
        and dword[rbp - 196], 0
        mov rax, qword[new_symbols]
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 104]
        add rax, 60
        mov qword[rbp - 152], rax
        mov eax, dword[archive+40]
        mov qword[rbp - 120], rax
        xor eax, eax
        mov qword[rbp - 72], rax
objtool_LBB3_911:
        mov rax, qword[rbp - 72]
        cmp rax, qword[rbp - 120]
        jae objtool_LBB3_944
        imul r14, qword[rbp - 72], 40
        lea rcx, [archive]
        mov eax, dword[r14 + rcx + 88]
        mov ebx, dword[r14 + rcx + 92]
        add rax, qword[rbp - 152]
        add rbx, rax
        cmp byte[r14 + rcx + 118], 0
        je objtool_LBB3_917
        add rbx, 20
        mov dword[rsp], 1
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 188]
        lea rcx, [rbp - 196]
        mov r8, qword[rbp - 72]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB3_957
        lea rax, [archive]
        add rax, r14
        add rax, 118
        cmp byte[rax], 2
        je objtool_LBB3_916
        and dword[rsp], 0
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 188]
        lea rcx, [rbp - 196]
        mov r8, qword[rbp - 72]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB3_957
objtool_LBB3_916:
        inc qword[rbp - 72]
        jmp objtool_LBB3_911
objtool_LBB3_917:
        lea rax, [archive]
        lea r12, [r14 + rax]
        add r12, 116
        mov r13d, dword[r12 - 12]
        mov r14d, dword[r12 - 8]
        add r13, rbx
        mov r15d, dword[r12 - 4]
        add r15, rbx
        xor edx, edx
objtool_LBB3_918:
        cmp edx, r14d
        jae objtool_LBB3_916
        movzx eax, byte[r12]
        test eax, eax
        je objtool_LBB3_922
        mov edi, edx
        imul edi, eax
        add rdi, r13
        cmp eax, 20
        jne objtool_LBB3_928
        mov ecx, dword[rdi + 12]
        push -2
        pop rsi
        jmp objtool_LBB3_929
objtool_LBB3_922:
        lea ebx, [rdx + 1]
        movzx ecx, byte[r12 + 3]
        lea rdi, [rbp - 344]
        mov rsi, r13
        call read_symbol
        cmp word[rbp - 338], 0
        je objtool_LBB3_936
        movzx eax, byte[rbp - 340]
        mov ecx, eax
        and ecx, 15
        cmp ecx, 3
        je objtool_LBB3_936
        cmp ecx, 4
        je objtool_LBB3_936
        shr eax, 4
        cmp eax, 10
        ja objtool_LBB3_936
        mov ecx, 1030
        bt ecx, eax
        jae objtool_LBB3_936
        mov eax, dword[rbp - 344]
        add rax, r15
        jmp objtool_LBB3_934
objtool_LBB3_928:
        movzx ecx, word[rdi + 12]
        mov esi, 65534
objtool_LBB3_929:
        movzx r8d, byte[rax + rdi - 1]
        lea ebx, [rdx + r8]
        inc ebx
        add eax, -2
        cmp byte[rdi + rax], 2
        jne objtool_LBB3_936
        cmp ecx, esi
        je objtool_LBB3_936
        test ecx, ecx
        jne objtool_LBB3_933
        cmp dword[rdi + 8], 0
        je objtool_LBB3_936
objtool_LBB3_933:
        mov rsi, r15
        mov edx, dword[r15]
        lea rcx, [rbp - 356]
        call coff_symbol
        test rax, rax
        je objtool_LBB3_957
objtool_LBB3_934:
        cmp byte[rax], 0
        je objtool_LBB3_936
        and dword[rsp], 0
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 188]
        lea rcx, [rbp - 196]
        mov r8, qword[rbp - 72]
        mov r9, rax
        call ar_export
        test eax, eax
        je objtool_LBB3_957
objtool_LBB3_936:
        mov edx, ebx
        jmp objtool_LBB3_918
objtool_LBB3_937:
        lea rax, [objtool_L_str_223]
        jmp objtool_LBB3_890
objtool_LBB3_938:
        lea rax, [objtool_L_str_230]
        jmp objtool_LBB3_890
objtool_LBB3_939:
        lea rax, [objtool_L_str_232]
        jmp objtool_LBB3_890
objtool_LBB3_940:
        lea rax, [objtool_L_str_226]
        jmp objtool_LBB3_890
objtool_LBB3_941:
        inc r14d
        lea rax, [objtool_L_str_207]
        cmp r14d, ecx
        jne objtool_LBB3_890
        mov rax, qword[rbp - 112]
        cmp byte[rax + rbx], 0
        lea rax, [objtool_L_str_207]
        jne objtool_LBB3_890
        jmp objtool_LBB3_880
objtool_LBB3_943:
        lea rax, [objtool_L_str_221]
        jmp objtool_LBB3_890
objtool_LBB3_944:
        cmp qword[rbp - 96], 0
        je objtool_LBB3_950
        mov rax, qword[rbp - 96]
        lea ecx, [rax + rax]
        mov eax, dword[rbp - 188]
        lea r14d, [rax + 1]
        jmp objtool_LBB3_951
objtool_LBB3_946:
        lea rax, [objtool_L_str_225]
        jmp objtool_LBB3_890
objtool_LBB3_947:
        lea rax, [objtool_L_str_227]
        jmp objtool_LBB3_890
objtool_LBB3_948:
        lea rax, [objtool_L_str_228]
        jmp objtool_LBB3_890
objtool_LBB3_949:
        lea rax, [objtool_L_str_229]
        jmp objtool_LBB3_890
objtool_LBB3_950:
        mov eax, dword[rbp - 188]
        lea ecx, [rax + 1]
        mov rdx, qword[rbp - 176]
        mov r14d, edx
objtool_LBB3_951:
        imul r14d, ecx
        mov ecx, dword[archive+48]
        mov edi, dword[rbp - 196]
        mov qword[rbp - 376], rcx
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
        mov qword[rbp - 384], rsi
        add edx, esi
        mov r8d, edx
        and r8d, 1
        add r8d, edx
        lea ecx, [rax + rax]
        mov qword[rbp - 368], rcx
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
        mov dword[rbp - 72], edi
        sub ecx, edi
        jb objtool_LBB3_957
        cmp ecx, dword[rbp - 112]
        jb objtool_LBB3_957
        test rsi, rsi
        mov rdi, qword[rbp - 144]
        cmovne rsi, rdi
        mov eax, eax
        mov qword[rbp - 168], rax
        cmp qword[rbp - 96], 0
        cmovne rsi, rdi
        call ar_header
        cmp dword[archive+56], 0
        je objtool_LBB3_955
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 168]
        mov rdx, qword[rbp - 64]
        call ar_sort
objtool_LBB3_955:
        mov eax, r14d
        mov qword[rbp - 160], rax
        cmp qword[rbp - 96], 0
        je objtool_LBB3_958
        mov edx, dword[archive+68]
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
        mov rax, qword[rbp - 160]
        lea rdi, [r15 + rax]
        sub rdi, r14
        mov edx, dword[archive+68]
        mov esi, r14d
        mov rcx, qword[rbp - 240]
        call ar_store
        mov qword[rbp - 184], r14
        jmp objtool_LBB3_961
objtool_LBB3_957:
        lea rax, [objtool_L_str_214]
        jmp objtool_LBB3_890
objtool_LBB3_958:
        cmp dword[rbp - 176], 8
        jne objtool_LBB3_960
        mov rdi, qword[rbp - 144]
        lea rsi, [objtool_L_str_215]
        push 7
        pop rdx
        call memcpy
objtool_LBB3_960:
        xor eax, eax
        mov qword[rbp - 208], rax
        mov rdi, qword[rbp - 216]
        mov rsi, qword[rbp - 176]
        xor edx, edx
        mov rcx, qword[rbp - 168]
        call ar_store
        xor eax, eax
        mov qword[rbp - 184], rax
objtool_LBB3_961:
        mov rax, qword[rbp - 240]
        add eax, ebx
        add eax, 8
        mov dword[rbp - 244], eax
        mov rcx, qword[rbp - 216]
        mov rax, qword[rbp - 184]
        add rax, rcx
        mov qword[rbp - 408], rax
        mov rax, qword[rbp - 176]
        add rax, rcx
        mov qword[rbp - 400], rax
        add qword[rbp - 160], rcx
        xor eax, eax
        mov qword[rbp - 120], rax
        mov eax, dword[archive+68]
        mov dword[rbp - 216], eax
        mov dword[rbp - 144], 0
        xor r13d, r13d
        xor eax, eax
        mov qword[rbp - 152], rax
objtool_LBB3_962:
        cmp qword[rbp - 168], r13
        je objtool_LBB3_967
        mov rax, qword[rbp - 80]
        mov eax, dword[rax + 8*r13 + 4]
        imul rax, rax, 40
        lea rcx, [archive]
        mov r15d, dword[rax + rcx + 88]
        add r15d, dword[rbp - 72]
        cmp qword[rbp - 96], 0
        je objtool_LBB3_965
        mov r12d, dword[rbp - 120]
        add r12, qword[rbp - 408]
        mov rdi, r12
        mov rbx, qword[rbp - 96]
        mov esi, ebx
        mov r14d, dword[rbp - 216]
        mov edx, r14d
        mov rcx, qword[rbp - 152]
        call ar_store
        add r12, qword[rbp - 184]
        mov rdi, r12
        mov esi, ebx
        mov edx, r14d
        jmp objtool_LBB3_966
objtool_LBB3_965:
        mov edi, dword[rbp - 144]
        add rdi, qword[rbp - 400]
        mov rsi, qword[rbp - 176]
        xor edx, edx
objtool_LBB3_966:
        mov ecx, r15d
        call ar_store
        mov rax, qword[rbp - 80]
        mov r15d, dword[rax + 8*r13]
        add r15, qword[rbp - 64]
        mov rdi, r15
        call length
        mov r12d, eax
        lea edx, [r12 + 1]
        mov rbx, qword[rbp - 152]
        mov edi, ebx
        add rdi, qword[rbp - 160]
        mov rsi, r15
        call memcpy
        add ebx, r12d
        inc ebx
        mov qword[rbp - 152], rbx
        inc r13
        mov eax, dword[rbp - 144]
        add eax, dword[rbp - 176]
        mov dword[rbp - 144], eax
        mov rax, qword[rbp - 120]
        add eax, dword[rbp - 208]
        mov qword[rbp - 120], rax
        jmp objtool_LBB3_962
objtool_LBB3_967:
        mov rax, qword[rbp - 160]
        add rax, qword[rbp - 240]
        mov qword[rbp - 160], rax
        mov rcx, qword[rbp - 384]
        add ecx, dword[rbp - 376]
        sub ecx, dword[archive+48]
        xor eax, eax
objtool_LBB3_968:
        cmp rcx, rax
        je objtool_LBB3_970
        mov rdx, qword[rbp - 160]
        mov byte[rdx + rax], 0
        inc rax
        jmp objtool_LBB3_968
objtool_LBB3_970:
        cmp qword[archive+8], 0
        je objtool_LBB3_977
        mov ebx, dword[rbp - 248]
        mov r14, qword[rbp - 392]
        lea rdi, [r14 + rbx]
        lea rsi, [rbp - 320]
        mov edx, dword[rbp - 244]
        call ar_header
        lea rax, [r14 + rbx]
        add rax, 60
        mov ecx, dword[archive+40]
        mov dword[rax], ecx
        mov ecx, dword[archive+40]
        xor edx, edx
        lea rsi, [archive+88]
        xor edi, edi
objtool_LBB3_972:
        cmp rdi, rcx
        jae objtool_LBB3_974
        mov r8d, edx
        and r8d, -4
        mov r9d, dword[rsi]
        add r9d, dword[rbp - 72]
        mov dword[rax + r8 + 4], r9d
        inc rdi
        add rsi, 40
        add rdx, 4
        jmp objtool_LBB3_972
objtool_LBB3_974:
        shl ecx, 2
        mov r12, qword[rbp - 168]
        mov dword[rax + rcx + 4], r12d
        mov ecx, dword[archive+40]
        lea r15d, [4*rcx + 8]
        add r15, rax
        mov rdi, qword[rbp - 80]
        mov esi, r12d
        mov rdx, qword[rbp - 64]
        call ar_sort
        mov ebx, dword[rbp - 368]
        mov qword[rbp - 96], r15
        add rbx, r15
        add r12, r12
        xor r13d, r13d
objtool_LBB3_975:
        cmp r12, r13
        je objtool_LBB3_977
        mov eax, r13d
        and eax, -2
        mov rdx, qword[rbp - 80]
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
        jmp objtool_LBB3_975
objtool_LBB3_977:
        mov ecx, 67108864
        sub ecx, dword[rbp - 72]
        lea rax, [objtool_L_str_214]
        mov rbx, qword[rbp - 112]
        cmp ecx, ebx
        mov rsi, qword[rbp - 104]
        jb objtool_LBB3_890
        mov r14d, dword[rbp - 72]
        mov eax, r14d
        mov rdi, qword[rbp - 128]
        add rdi, rax
        mov rdx, qword[rbp - 88]
        call memcpy
        add ebx, r14d
        mov dword[used], ebx
        xor eax, eax
        jmp objtool_LBB3_890
objtool_LBB3_979:
        mov rax, qword[new_symbols]
        mov qword[rbp - 112], rax
        mov rax, qword[rbp - 88]
        lea ebx, [4*rax + 4]
        mov r13, qword[archive]
        lea rax, [r13 + 4]
        mov qword[rbp - 128], rax
        mov rax, qword[rbp - 72]
        lea r15, [4*rax]
        xor r12d, r12d
objtool_LBB3_980:
        cmp r15, r12
        je objtool_LBB3_982
        mov rax, qword[rbp - 128]
        lea rdi, [rax + r12]
        call ar_word
        mov rcx, qword[rbp - 112]
        mov dword[rcx + 2*r12], ebx
        mov dword[rcx + 2*r12 + 4], eax
        mov edi, ebx
        add rdi, r13
        call length
        add ebx, eax
        inc ebx
        add r12, 4
        jmp objtool_LBB3_980
objtool_LBB3_982:
        mov rdx, qword[archive]
        mov rdi, qword[rbp - 112]
        mov rbx, qword[rbp - 88]
        mov esi, ebx
        mov qword[rbp - 128], rdx
        call ar_sort
        mov rax, qword[rbp - 96]
        lea eax, [rax + 2*rbx]
        mov dword[rbp - 96], eax
        mov rax, qword[rbp - 120]
        add rax, r14
        add rax, 8
        mov qword[rbp - 120], rax
        xor eax, eax
        mov qword[rbp - 88], rax
objtool_LBB3_983:
        mov r15d, dword[rbp - 96]
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 72], rax
        je objtool_LBB3_990
        mov rax, qword[rbp - 120]
        mov rcx, qword[rbp - 88]
        movzx ebx, word[rax + 2*rcx]
        mov rax, qword[rbp - 112]
        mov r13d, dword[rax + 8*rcx]
        add r13, qword[rbp - 128]
        mov rdi, r13
        call length
        test ebx, ebx
        je objtool_LBB3_889
        cmp dword[rbp - 80], ebx
        jb objtool_LBB3_889
        mov r12d, eax
        dec ebx
        imul rax, rbx, 40
        lea rcx, [archive]
        mov eax, dword[rax + rcx + 80]
        mov rcx, qword[rbp - 112]
        mov rdx, qword[rbp - 88]
        cmp eax, dword[rcx + 8*rdx + 4]
        jne objtool_LBB3_889
        inc r12d
        mov eax, dword[rbp - 104]
        sub eax, dword[rbp - 96]
        cmp r12d, eax
        ja objtool_LBB3_889
        add r15, r14
        mov rdi, r13
        mov rsi, r15
        call same
        test eax, eax
        je objtool_LBB3_889
        add dword[rbp - 96], r12d
        inc qword[rbp - 88]
        jmp objtool_LBB3_983
objtool_LBB3_990:
        mov eax, dword[rbp - 96]
        cmp dword[rbp - 104], eax
        je objtool_LBB3_723
        mov ecx, dword[rbp - 96]
        inc ecx
        lea rax, [objtool_L_str_207]
        cmp ecx, dword[rbp - 104]
        jne objtool_LBB3_890
        xor ecx, ecx
        cmp byte[r14 + r15], 0
        sete cl
        jmp objtool_LBB3_722
objtool_LBB3_993:
        mov r14d, dword[rbp - 136]
        test r14d, r14d
        lea rax, [objtool_L_str_9]
        lea rdi, [objtool_L_str_8]
        cmove rdi, rax
        call print
        test r14d, r14d
        je objtool_LBB3_995
        lea rdi, [objtool_L_str_10]
        call print
objtool_LBB3_995:
        lea rdi, [objtool_L_str_11]
        call print
        test r15d, r15d
        setne al
        and al, bl
        movzx r13d, al
        jmp objtool_LBB3_512
objtool_LBB3_996:
        mov r13, qword[rbp - 224]
        test r13d, r13d
        jne objtool_LBB3_512
        test byte[quiet_address], 1
        jne objtool_LBB3_512
        lea r15, [addresses]
        mov eax, dword[address_count]
        xor r13d, r13d
        lea rbx, [objtool_L_str_14]
        lea r14, [objtool_L_str_4]
        xor r12d, r12d
objtool_LBB3_999:
        movsxd rcx, eax
        cmp r12, rcx
        jge objtool_LBB3_512
        cmp byte[r15 + 18], 0
        jne objtool_LBB3_1002
        mov rdi, rbx
        call print
        mov rdi, qword[r15]
        call print
        mov rdi, r14
        call print
        mov eax, dword[address_count]
objtool_LBB3_1002:
        inc r12
        add r15, 24
        jmp objtool_LBB3_999
objtool_LBB3_1003:
        xor ecx, ecx
        push 4
objtool_LBB3_1004:
        pop rax
objtool_LBB3_1076:
        mov dword[rbp - 44], eax
        jmp objtool_LBB3_497
objtool_LBB3_1005:
        cmp byte[extract_symbol], 1
        jne objtool_LBB3_1019
        cmp r14d, 1
        jne objtool_LBB3_1009
objtool_LBB3_1007:
        lea rax, [objtool_L_str_138]
        jmp objtool_LBB3_494
objtool_LBB3_1008:
        lea rdi, [objtool_L_str_12]
        jmp objtool_LBB3_511
objtool_LBB3_1009:
        cmp dword[reverse_group], 0
        jne objtool_LBB3_1007
        cmp dword[stride], 0
        jne objtool_LBB3_1007
        test byte[padding], 1
        jne objtool_LBB3_1007
        cmp dword[debug_mode], 0
        jne objtool_LBB3_1007
        test byte[debug_only], 1
        jne objtool_LBB3_1007
        cmp dword[dwo], 2
        je objtool_LBB3_1007
        mov ecx, dword[rule_count]
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        imul rcx, rcx, 48
        add rcx, 48
        lea rsi, [rules]
objtool_LBB3_1016:
        lea rdx, [rax + 48]
        cmp rcx, rdx
        je objtool_LBB3_1019
        cmp dword[rax + rsi], 13
        mov rax, rdx
        jne objtool_LBB3_1016
        lea rax, [objtool_L_str_139]
        jmp objtool_LBB3_494
objtool_LBB3_1019:
        mov eax, dword[debug_mode]
        cmp eax, 2
        jl objtool_LBB3_1023
        mov rcx, qword[section_prefix]
        test rcx, rcx
        je objtool_LBB3_1023
        cmp byte[rcx], 0
        je objtool_LBB3_1024
        lea rax, [objtool_L_str_140]
        jmp objtool_LBB3_494
objtool_LBB3_1023:
        test eax, eax
        je objtool_LBB3_1032
objtool_LBB3_1024:
        cmp r12d, 1
        je objtool_LBB3_1028
        cmp r14d, 1
        je objtool_LBB3_1028
        cmp r14d, 3
        je objtool_LBB3_1028
        cmp r14d, 8
        jne objtool_LBB3_1029
objtool_LBB3_1028:
        lea rax, [objtool_L_str_141]
        jmp objtool_LBB3_494
objtool_LBB3_1029:
        cmp dword[reverse_group], 0
        jne objtool_LBB3_1028
        cmp dword[stride], 0
        jne objtool_LBB3_1028
        test byte[editing], 1
        jne objtool_LBB3_1028
objtool_LBB3_1032:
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
objtool_LBB3_1033:
        lea rdi, [rcx + 24]
        cmp rdx, rdi
        je objtool_LBB3_1036
        movzx r8d, byte[rcx + rsi + 17]
        mov rcx, rdi
        test eax, r8d
        jne objtool_LBB3_1033
        lea rax, [objtool_L_str_142]
        jmp objtool_LBB3_494
objtool_LBB3_1036:
        cmp r14d, 1
        je objtool_LBB3_1044
        test byte[padding], 1
        je objtool_LBB3_1044
        cmp r12d, 1
        jne objtool_LBB3_1055
        cmp r14d, 3
        je objtool_LBB3_1055
        cmp r14d, 8
        je objtool_LBB3_1055
        test byte[editing], 1
        jne objtool_LBB3_1055
        cmp dword[dwo], 0
        jne objtool_LBB3_1055
        test byte[debug_only], 1
        jne objtool_LBB3_1055
objtool_LBB3_1044:
        mov eax, dword[stride]
        test eax, eax
        mov ecx, dword[rbp - 232]
        jne objtool_LBB3_1056
        test ecx, ecx
        jne objtool_LBB3_1056
        cmp dword[rbp - 192], 0
        jne objtool_LBB3_1056
objtool_LBB3_1047:
        mov eax, dword[file_count]
        test eax, eax
        je objtool_LBB3_495
        cmp eax, 2
        jl objtool_LBB3_1051
        cmp dword[rbp - 136], 0
        je objtool_LBB3_1051
        xor ecx, ecx
        cmp qword[output_path], 0
        jne objtool_LBB3_496
objtool_LBB3_1051:
        cmp dword[rbp - 136], 0
        je objtool_LBB3_1068
        mov eax, dword[rule_count]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        imul rdx, rax, 48
        push 1
        pop rsi
        xor eax, eax
        lea rdi, [rules]
objtool_LBB3_1053:
        cmp rdx, rcx
        je objtool_LBB3_1060
        cmp dword[rcx + rdi], 4
        cmove eax, esi
        add rcx, 48
        jmp objtool_LBB3_1053
objtool_LBB3_1055:
        lea rax, [objtool_L_str_143]
        jmp objtool_LBB3_494
objtool_LBB3_1056:
        test ecx, ecx
        je objtool_LBB3_1059
        sub eax, dword[lane]
        jbe objtool_LBB3_1059
        cmp dword[lane_width], eax
        jbe objtool_LBB3_1047
objtool_LBB3_1059:
        lea rax, [objtool_L_str_144]
        jmp objtool_LBB3_494
objtool_LBB3_1060:
        cmp dword[dwo], 0
        jne objtool_LBB3_1071
        test byte[debug_only], 1
        jne objtool_LBB3_1071
        test byte[debug], 1
        jne objtool_LBB3_1071
        test byte[unused], 1
        jne objtool_LBB3_1071
        test byte[locals], 1
        jne objtool_LBB3_1071
        test byte[temporary], 1
        jne objtool_LBB3_1071
        test eax, eax
        jne objtool_LBB3_1071
        mov byte[all], 1
        jmp objtool_LBB3_1071
objtool_LBB3_1068:
        cmp eax, 2
        jne objtool_LBB3_1070
        mov dword[file_count], 1
        mov rax, qword[files+8]
        mov qword[output_path], rax
        jmp objtool_LBB3_1071
objtool_LBB3_1070:
        xor ecx, ecx
        cmp eax, 2
        jg objtool_LBB3_496
objtool_LBB3_1071:
        push 1
        pop rax
        mov dword[rbp - 44], eax
        mov cl, 1
        cmp byte[all], 0
        jne objtool_LBB3_1073
        test byte[unused], 1
        je objtool_LBB3_1074
objtool_LBB3_1073:
        mov byte[debug], 1
objtool_LBB3_1074:
        mov bl, 1
        jmp objtool_LBB3_497
objtool_LBB3_1075:
        xor ecx, ecx
        jmp objtool_LBB3_1076
objtool_LBB3_1077:
        lea rax, [objtool_L_str_117]
        jmp objtool_LBB3_494
objtool_LBB3_1078:
        lea rax, [objtool_L_str_118]
        jmp objtool_LBB3_494
objtool_LBB3_1079:
        lea rax, [objtool_L_str_176]
        jmp objtool_LBB3_494
objtool_LBB3_1080:
        xor ecx, ecx
        cmp qword[option_error], 0
        jne objtool_LBB3_496
        lea rax, [objtool_L_str_128]
        jmp objtool_LBB3_494
objtool_LBB3_1082:
        lea rax, [objtool_L_str_173]
        jmp objtool_LBB3_494
objtool_LBB3_1083:
        cmp dword[rbp - 56], 263
        lea rax, [objtool_L_str_127]
        lea rcx, [objtool_L_str_126]
        cmovne rcx, rax
        mov qword[rbp - 224], rcx
objtool_LBB3_1084:
        mov rax, qword[rbp - 224]
        jmp objtool_LBB3_494
objtool_LBB3_1085:
        cmp dword[rbp - 56], 6
        lea rax, [objtool_L_str_165]
        lea rcx, [objtool_L_str_166]
        cmove rcx, rax
        mov qword[option_error], rcx
        jmp objtool_LBB3_495
objtool_LBB3_1086:
        lea rax, [objtool_L_str_124]
        jmp objtool_LBB3_494
objtool_LBB3_1087:
        lea rax, [objtool_L_str_164]
        jmp objtool_LBB3_494
objtool_LBB3_1088:
        lea rax, [objtool_L_str_122]
        jmp objtool_LBB3_494
objtool_LBB3_1089:
        xor ecx, ecx
        cmp qword[option_error], 0
        jne objtool_LBB3_496
        lea rax, [objtool_L_str_123]
        jmp objtool_LBB3_494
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
        je objtool_LBB24_25
        cmp ecx, dword[rule_count]
        jne objtool_LBB24_25
        test byte[extract_symbol], 1
        jne objtool_LBB24_25
        cmp dword[add_count], 0
        jne objtool_LBB24_25
        test byte[elf_rules], 1
        jne objtool_LBB24_25
        cmp qword[symbol_prefix], 0
        jne objtool_LBB24_25
        cmp qword[section_prefix], 0
        jne objtool_LBB24_25
        cmp qword[alloc_prefix], 0
        jne objtool_LBB24_25
        test byte[all], 1
        jne objtool_LBB24_25
        test byte[debug], 1
        jne objtool_LBB24_25
        test byte[unused], 1
        jne objtool_LBB24_25
        test byte[locals], 1
        jne objtool_LBB24_25
        test byte[temporary], 1
        jne objtool_LBB24_25
        cmp dword[dwo], 0
        jne objtool_LBB24_25
        test byte[debug_only], 1
        jne objtool_LBB24_25
        cmp dword[debug_mode], 0
        jne objtool_LBB24_25
        cmp dword[reverse_group], 0
        jne objtool_LBB24_25
        cmp dword[stride], 0
        jne objtool_LBB24_25
        test byte[padding], 1
        jne objtool_LBB24_25
        cmp dword[address_count], 0
        jne objtool_LBB24_25
        cmp byte[section_adjust+8], 0
        jne objtool_LBB24_25
        cmp byte[start_set], 1
        je objtool_LBB24_25
        cmp byte[start_adjust+8], 0
        jne objtool_LBB24_25
        mov ecx, dword[output_format]
        cmp ecx, 1
        je objtool_LBB24_25
        cmp ecx, 3
        setne al
        cmp ecx, 8
        setne cl
        and cl, al
        movzx eax, cl
objtool_LBB24_25:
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
        align 16
objtool_LCPI26_0:
        dd 0
        dd 0
        dd 1
        dd 0
objtool_LCPI26_1:
        dd 0
        dd 0
        dd 0
        dd 1
objtool_LCPI26_2:
        dd 9
        dd 64
        dd 0
        dd 0
rewrite_object:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 552
        mov qword[rbp - 72], rdi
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
        lea rax, [objtool_L_str_236]
        mov qword[rbp - 48], rax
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
        push 4
        pop rax
        mov dword[rbp - 112], eax
        push 16
        pop rax
        mov dword[rbp - 80], eax
        test edi, edi
        je objtool_LBB26_14
        mov rbx, qword[new_symbols]
        xor eax, eax
        mov qword[rbp - 48], rax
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
        lea rax, [objtool_L_str_237]
objtool_LBB26_12:
        mov qword[rbp - 48], rax
objtool_LBB26_13:
        mov rax, qword[rbp - 48]
        add rsp, 552
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB26_14:
        mov r15d, dword[input_size]
        cmp r15, 4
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
        mov dword[rbp - 96], edx
        mov al, byte[section_adjust+8]
        mov byte[rbp - 264], al
        push 5
        pop r14
        xor edx, edx
        xor eax, eax
        mov qword[rbp - 216], rax
        xor eax, eax
        mov qword[rbp - 168], rax
        xor eax, eax
        mov qword[rbp - 208], rax
        mov qword[rbp - 192], rcx
        mov qword[rbp - 128], rbx
        mov dword[rbp - 144], edi
        mov qword[rbp - 280], r8
        mov dword[rbp - 184], r9d
objtool_LBB26_19:
        cmp edx, 2
        je objtool_LBB26_13
        mov dword[rbp - 152], edx
        xor eax, eax
        mov ecx, dword[input_size]
        mov dword[rbp - 64], ecx
        mov dword[rbp - 232], 0
        xor r11d, r11d
        mov dword[rbp - 160], 0
        mov dword[rbp - 136], 0
        mov dword[rbp - 104], 0
        xor ecx, ecx
        mov qword[rbp - 240], rcx
        xor ecx, ecx
        mov qword[rbp - 200], rcx
        xor ecx, ecx
        mov qword[rbp - 176], rcx
objtool_LBB26_21:
        cmp r11d, dword[rbp - 64]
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
        cmp r11d, dword[rbp - 64]
        jae objtool_LBB26_11
        mov rax, qword[rbp - 88]
        movzx eax, byte[rax + r11]
        add eax, -48
        cmp eax, 9
        ja objtool_LBB26_11
        cmp eax, 4
        je objtool_LBB26_11
        mov qword[rbp - 120], rax
        add ecx, 2
        push 1
        pop rdi
        mov r11d, ecx
        jmp objtool_LBB26_32
objtool_LBB26_31:
        mov edi, r14d
        xor eax, eax
        mov qword[rbp - 120], rax
objtool_LBB26_32:
        xor ebx, ebx
objtool_LBB26_33:
        mov edx, edi
        mov eax, r11d
        cmp rbx, rdx
        jae objtool_LBB26_38
        lea r13d, [r11 + 2]
        cmp r13d, dword[rbp - 64]
        ja objtool_LBB26_11
        inc r11d
        mov r14, qword[rbp - 88]
        mov dword[rbp - 56], edi
        movzx edi, byte[r14 + rax]
        mov r12, r11
        mov qword[rbp - 72], r10
        call ihex_digit
        mov r15d, eax
        movzx edi, byte[r14 + r12]
        call ihex_digit
        mov edi, dword[rbp - 56]
        mov r10, qword[rbp - 72]
        test r15d, r15d
        js objtool_LBB26_11
        test eax, eax
        js objtool_LBB26_11
        shl r15d, 4
        or eax, r15d
        mov byte[rbp + rbx - 576], al
        test rbx, rbx
        movzx ecx, byte[rbp - 576]
        mov edx, ecx
        mov esi, 0
        cmovne edx, esi
        add edi, edx
        movzx eax, al
        add r10d, eax
        inc rbx
        mov r11d, r13d
        jmp objtool_LBB26_33
objtool_LBB26_38:
        movzx edx, r10b
        cmp edx, dword[rbp - 96]
        jne objtool_LBB26_11
        cmp r11d, dword[rbp - 64]
        jae objtool_LBB26_42
        mov rdx, qword[rbp - 88]
        movzx eax, byte[rdx + rax]
        cmp eax, 13
        je objtool_LBB26_42
        cmp eax, 10
        jne objtool_LBB26_11
objtool_LBB26_42:
        movzx r12d, cl
        cmp dword[rbp - 144], 5
        jne objtool_LBB26_47
        mov rdx, qword[rbp - 120]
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
        xor r15d, r15d
objtool_LBB26_45:
        cmp rsi, rax
        je objtool_LBB26_52
        shl r15, 8
        movzx edx, byte[rbp + rax - 575]
        or r15, rdx
        inc rax
        jmp objtool_LBB26_45
objtool_LBB26_47:
        movzx eax, word[rbp - 575]
        rol ax, 8
        movzx edx, ax
        mov al, byte[rbp - 573]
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
        mov rdx, qword[rbp - 120]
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
        cmp dword[rbp - 104], 0
        jne objtool_LBB26_11
        xor eax, eax
        mov ecx, dword[rbp - 136]
        push 1
        pop rdx
        mov dword[rbp - 104], edx
        cmp r15, rcx
        je objtool_LBB26_95
        jmp objtool_LBB26_11
objtool_LBB26_57:
        lea eax, [rdx + r12]
        cmp eax, 65536
        ja objtool_LBB26_11
        mov rax, qword[rbp - 200]
        mov rcx, qword[rbp - 176]
        add rax, rcx
        mov r15d, edx
        add r15, rax
        lea rax, [r12 + r15]
        lea rsi, [rbp - 572]
        mov rcx, 4294967296
        cmp rax, rcx
        jbe objtool_LBB26_75
        jmp objtool_LBB26_11
objtool_LBB26_59:
        cmp dword[rbp - 160], 0
        jne objtool_LBB26_11
        cmp dword[rbp - 136], 0
        jne objtool_LBB26_11
        cmp dword[rbp - 104], 0
        jne objtool_LBB26_11
        xor eax, eax
        push 1
        pop rcx
        mov dword[rbp - 160], ecx
        mov dword[rbp - 136], 0
        mov dword[rbp - 104], 0
        test r15, r15
        je objtool_LBB26_95
        jmp objtool_LBB26_11
objtool_LBB26_63:
        lea edx, [rax - 2]
        test dl, -3
        jne objtool_LBB26_68
        cmp cl, 2
        jne objtool_LBB26_68
        movzx ecx, word[rbp - 572]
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
        mov qword[rbp - 240], r15
        test r12d, r12d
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
        movzx ecx, word[rbp - 572]
        rol cx, 8
        cmp al, 3
        movzx eax, cx
        push 4
        pop rcx
        push 16
        pop rdx
        cmovne ecx, edx
        shl rax, cl
        movzx ecx, word[rbp - 570]
        rol cx, 8
        movzx ecx, cx
        add rcx, rax
        mov qword[rbp - 240], rcx
        xor eax, eax
        push 1
        pop rcx
        mov dword[rbp - 232], ecx
        jmp objtool_LBB26_95
objtool_LBB26_72:
        cmp dword[rbp - 104], 0
        jne objtool_LBB26_11
        mov eax, r12d
        add rax, r15
        shl ecx, 3
        push 1
        pop rdx
        shl rdx, cl
        cmp rax, rdx
        ja objtool_LBB26_11
        lea rax, [rbp - 575]
        add rsi, rax
        inc dword[rbp - 136]
        mov dword[rbp - 104], 0
objtool_LBB26_75:
        test r12d, r12d
        je objtool_LBB26_11
        mov rax, qword[section_adjust]
        cmp byte[rbp - 264], 45
        jne objtool_LBB26_78
        sub r15, rax
        jae objtool_LBB26_79
        jmp objtool_LBB26_11
objtool_LBB26_78:
        add r15, rax
        jb objtool_LBB26_11
objtool_LBB26_79:
        mov edx, r12d
        mov rax, 4294967296
        sub rax, rdx
        cmp r15, rax
        ja objtool_LBB26_11
        cmp dword[hex_output], 0
        mov rbx, r11
        je objtool_LBB26_85
        mov rax, qword[rbp - 216]
        lea r14d, [r12 + rax]
        mov eax, dword[rbp - 64]
        shr eax, 1
        cmp r14d, eax
        ja objtool_LBB26_11
        mov r13d, dword[rbp - 216]
        add r13, qword[rbp - 280]
        mov rdi, r13
        call memcpy
        mov r11, rbx
        mov eax, dword[input_size]
        mov dword[rbp - 64], eax
        cmp dword[rbp - 168], 0
        je objtool_LBB26_91
        mov rdi, qword[rbp - 168]
        lea eax, [rdi - 1]
        shl rax, 4
        mov rsi, qword[rbp - 128]
        mov edx, dword[rsi + rax]
        mov ecx, dword[rsi + rax + 4]
        add rdx, rcx
        cmp rdx, r15
        jne objtool_LBB26_90
        add rax, rsi
        add rax, 4
        add ecx, r12d
        mov dword[rax], ecx
        jmp objtool_LBB26_92
objtool_LBB26_85:
        cmp dword[rbp - 152], 0
        je objtool_LBB26_93
        sub r15d, dword[rbp - 192]
        mov rax, qword[result_bytes]
        xor edi, edi
        mov r10, qword[rbp - 128]
objtool_LBB26_87:
        cmp rdx, rdi
        je objtool_LBB26_94
        lea r8, [r15 + rdi]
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
        mov r10, qword[rbp - 128]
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
        mov rcx, qword[rbp - 168]
        mov eax, ecx
        inc ecx
        mov qword[rbp - 168], rcx
        shl rax, 4
        mov rcx, qword[rbp - 128]
        mov dword[rcx + rax], r15d
        mov dword[rcx + rax + 4], r12d
        mov qword[rcx + rax + 8], r13
objtool_LBB26_92:
        xor eax, eax
        mov ecx, r14d
        mov qword[rbp - 216], rcx
        jmp objtool_LBB26_95
objtool_LBB26_93:
        mov rax, qword[rbp - 192]
        cmp rax, r15
        cmovae rax, r15
        mov qword[rbp - 192], rax
        add rdx, r15
        mov rax, qword[rbp - 208]
        cmp rax, rdx
        cmovbe rax, rdx
        mov qword[rbp - 208], rax
objtool_LBB26_94:
        xor eax, eax
objtool_LBB26_95:
        mov rbx, qword[rbp - 128]
        mov edi, dword[rbp - 144]
        mov r9d, dword[rbp - 184]
        push 5
        pop r14
        jmp objtool_LBB26_21
objtool_LBB26_96:
        test eax, eax
        je objtool_LBB26_11
        cmp dword[hex_output], 0
        jne objtool_LBB26_234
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
        mov r14d, dword[input_format]
        push 48
        pop rdi
        push -1
        pop r12
        mov r13, 12884901888
        cmp r14d, 1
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
        cmp r14d, 2
        setne dl
        cmp r14d, 7
        setne al
        and al, dl
        test r14d, r14d
        sete dl
        cmp al, 1
        jne objtool_LBB26_133
        and dl, cl
        jne objtool_LBB26_133
        mov qword[rbp - 128], r12
        mov qword[rbp - 88], rdi
        xor r13d, r13d
        mov ebx, 0
        cmp r15d, 64
        jb objtool_LBB26_117
        mov rax, qword[source_bytes]
        cmp word[rax], 23117
        sete bl
objtool_LBB26_117:
        call big_object
        mov r12d, eax
        test bl, bl
        je objtool_LBB26_122
        mov rax, qword[source_bytes]
        mov r13d, dword[rax + 60]
        lea rcx, [objtool_L_str_242]
        mov qword[rbp - 48], rcx
        cmp r15d, r13d
        jb objtool_LBB26_13
        mov rcx, r15
        sub rcx, r13
        cmp rcx, 24
        jb objtool_LBB26_13
        cmp dword[rax + r13], 17744
        jne objtool_LBB26_13
        add r13d, 4
objtool_LBB26_122:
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
        lea rax, [objtool_L_str_242]
        mov qword[rbp - 48], rax
        cmp r15d, r13d
        jb objtool_LBB26_13
        mov r9d, r13d
        mov rax, r15
        sub rax, r9
        cmp rax, rcx
        jb objtool_LBB26_13
        mov rax, qword[source_bytes]
        lea r13, [rax + r9]
        add rax, r9
        add rax, 6
        test r12d, r12d
        cmove rax, r13
        movzx r11d, word[rax]
        je objtool_LBB26_160
        mov r10d, dword[r13 + 44]
        xor eax, eax
        jmp objtool_LBB26_161
objtool_LBB26_126:
        mov qword[rbp - 88], rdi
        lea rdi, [hdr]
        lea rsi, [objtool_L_str_263]
        push 7
        pop rdx
        call memcpy
        cmp r14d, 7
        sete al
        push 62
        pop rcx
        cmove ecx, ebx
        push 52
        pop rdx
        push 64
        pop rsi
        cmovne edx, esi
        push 40
        pop rdi
        cmovne edi, esi
        mov sil, 2
        sub sil, al
        mov byte[hdr+4], sil
        mov word[hdr+16], 1
        mov word[hdr+18], cx
        mov dword[hdr+20], 1
        mov word[hdr+52], dx
        mov word[hdr+58], di
        mov dword[sec_count], 5
        mov dword[shstrings], 4
        call section_tables
        test eax, eax
        je objtool_LBB26_135
        mov qword[rbp - 128], r12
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
        mov qword[rbp - 64], rdx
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
        mov qword[rax + 256], r13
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
        lea rcx, [objtool_L_str_264]
        mov qword[rax + 8], rcx
        lea rcx, [objtool_L_str_265]
        mov qword[rax + 16], rcx
        lea rcx, [objtool_L_str_266]
        mov qword[rax + 24], rcx
        lea rcx, [objtool_L_str_267]
        mov qword[rax + 32], rcx
        mov rax, qword[source_bytes]
        mov rcx, qword[payload]
        mov qword[rcx + 8], rax
        lea rax, [resource_sym]
        mov qword[rcx + 16], rax
        lea rax, [objtool_L_str_268]
        mov qword[resource_name], rax
        xor r15d, r15d
        push 95
        pop rbx
objtool_LBB26_128:
        cmp r15, 3
        je objtool_LBB26_141
        imul r14, r15, 4120
        lea r12, [resource_keys]
        lea rdi, [r12 + r14]
        mov qword[rbp - 56], rdi
        lea rsi, [objtool_L_str_269]
        push 8
        pop rdx
        call memcpy
        add r14, r12
        add r14, 8
        mov rax, qword[rbp - 72]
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
        cmp r15, 1
        lea r12, [objtool_L_str_272]
        lea rax, [objtool_L_str_271]
        cmove r12, rax
        test r15, r15
        lea rax, [objtool_L_str_270]
        cmove r12, rax
        mov r13, qword[rbp - 64]
        cmove r13, r15
        mov rdi, r12
        call length
        lea edx, [rax + 1]
        mov rdi, r14
        mov rsi, r12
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
        jmp objtool_LBB26_128
objtool_LBB26_133:
        cmp r15d, 5
        jae objtool_LBB26_136
        push 2
        pop rcx
        xor edx, edx
        jmp objtool_LBB26_137
objtool_LBB26_135:
        lea rax, [objtool_L_str_238]
        jmp objtool_LBB26_12
objtool_LBB26_136:
        mov rcx, qword[source_bytes]
        xor edx, edx
        cmp byte[rcx + 4], 1
        sete dl
        lea ecx, [rdx + 4*rdx]
        add ecx, 2
objtool_LBB26_137:
        mov dword[elf32], edx
        cmp r14d, ecx
        setne dl
        not al
        lea rsi, [objtool_L_str_239]
        mov qword[rbp - 48], rsi
        test al, dl
        jne objtool_LBB26_13
        mov qword[rbp - 128], r12
        mov qword[rbp - 88], rdi
        mov esi, dword[output_format]
        cmp esi, 2
        setne al
        cmp esi, 7
        setne dl
        cmp esi, ecx
        je objtool_LBB26_140
        and al, dl
        je objtool_LBB26_13
objtool_LBB26_140:
        xor edi, edi
        cmp qword[rbp - 72], 0
        setne dil
        call elf_read
        test eax, eax
        je objtool_LBB26_170
objtool_LBB26_141:
        mov ecx, dword[output_format]
        xor r12d, r12d
objtool_LBB26_142:
        mov eax, dword[add_count]
        test eax, eax
        je objtool_LBB26_145
        cmp ecx, 1
        jne objtool_LBB26_145
        lea rax, [objtool_L_str_245]
        jmp objtool_LBB26_12
objtool_LBB26_145:
        mov qword[rbp - 56], rax
        mov al, byte[elf_rules]
        mov byte[rbp - 72], al
        cmp al, 1
        jne objtool_LBB26_149
        cmp ecx, 1
        sete al
        or al, r12b
        lea rax, [objtool_L_str_246]
        mov qword[rbp - 48], rax
        jne objtool_LBB26_13
        cmp ecx, 3
        je objtool_LBB26_13
        cmp ecx, 8
        je objtool_LBB26_13
objtool_LBB26_149:
        mov eax, dword[dwo]
        mov dword[rbp - 64], eax
        test eax, eax
        je objtool_LBB26_154
        cmp dword[input_format], 1
        sete al
        or al, r12b
        lea rax, [objtool_L_str_247]
        mov qword[rbp - 48], rax
        jne objtool_LBB26_13
        cmp ecx, 1
        je objtool_LBB26_13
        cmp ecx, 3
        je objtool_LBB26_13
        cmp ecx, 8
        je objtool_LBB26_13
objtool_LBB26_154:
        mov al, byte[debug_only]
        mov byte[rbp - 80], al
        cmp al, 1
        jne objtool_LBB26_158
        cmp ecx, 1
        sete al
        or al, r12b
        lea rax, [objtool_L_str_248]
        mov qword[rbp - 48], rax
        jne objtool_LBB26_13
        cmp ecx, 3
        je objtool_LBB26_13
        cmp ecx, 8
        je objtool_LBB26_13
objtool_LBB26_158:
        mov edx, dword[debug_mode]
        test edx, edx
        setne al
        test r12b, al
        je objtool_LBB26_172
        lea rax, [objtool_L_str_249]
        jmp objtool_LBB26_12
objtool_LBB26_160:
        movzx r10d, word[r13 + 2]
        movzx eax, word[r13 + 16]
objtool_LBB26_161:
        cmp r11w, -31132
        setne dl
        cmp r11w, 332
        setne sil
        test dl, sil
        jne objtool_LBB26_13
        test r10d, r10d
        je objtool_LBB26_13
        test bl, bl
        je objtool_LBB26_166
        cmp r14d, 8
        je objtool_LBB26_13
        cmp dword[output_format], 8
        je objtool_LBB26_13
objtool_LBB26_166:
        test r12d, r12d
        je objtool_LBB26_185
        xor edx, edx
        lea rsi, [coff_read.uuid]
objtool_LBB26_168:
        cmp rdx, 16
        je objtool_LBB26_196
        mov dil, byte[r13 + rdx + 12]
        lea r8, [rdx + 1]
        cmp dil, byte[rdx + rsi]
        mov rdx, r8
        je objtool_LBB26_168
        jmp objtool_LBB26_13
objtool_LBB26_170:
        cmp dword[elf32], 0
        lea rax, [objtool_L_str_241]
        lea rcx, [objtool_L_str_240]
        cmove rcx, rax
objtool_LBB26_171:
        mov qword[rbp - 48], rcx
        jmp objtool_LBB26_13
objtool_LBB26_172:
        mov dword[rbp - 112], edx
        mov dword[rbp - 144], ecx
        test r12b, r12b
        jne objtool_LBB26_174
        mov eax, dword[sec_count]
        mov dword[original_count], eax
objtool_LBB26_174:
        mov al, byte[only]
        mov byte[rbp - 104], al
        cmp al, 1
        jne objtool_LBB26_180
        mov r14d, dword[original_count]
        mov rbx, qword[names]
        push 1
        pop r13
        lea rax, [objtool_L_str_250]
        mov qword[rbp - 48], rax
objtool_LBB26_176:
        cmp r13, r14
        jae objtool_LBB26_180
        mov r15, qword[rbx + 8*r13]
        xor edi, edi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB26_179
        push 1
        pop rdi
        mov rsi, r15
        call find_rule
        test rax, rax
        jne objtool_LBB26_13
objtool_LBB26_179:
        inc r13
        jmp objtool_LBB26_176
objtool_LBB26_180:
        mov al, byte[editing]
        test al, al
        jne objtool_LBB26_200
        cmp dword[dumps], 0
        jne objtool_LBB26_200
objtool_LBB26_182:
        call dump_only
        test eax, eax
        je objtool_LBB26_235
        cmp dword[input_format], 1
        je objtool_LBB26_235
        mov eax, dword[input_size]
        mov dword[used], eax
        jmp objtool_LBB26_242
objtool_LBB26_185:
        cmp r10d, 65280
        setb dl
        or dl, bl
        cmp dl, 1
        jne objtool_LBB26_13
objtool_LBB26_186:
        add r9d, ecx
        add r9d, eax
        cmp r15d, r9d
        jb objtool_LBB26_13
        mov ecx, r10d
        imul rcx, rcx, 40
        sub r15, r9
        cmp r15, rcx
        jb objtool_LBB26_13
        test bl, bl
        mov qword[rbp - 120], r10
        je objtool_LBB26_248
        cmp eax, 2
        jb objtool_LBB26_13
        xor ecx, ecx
        cmp r11w, -31132
        sete cl
        movzx edx, word[r13 + 20]
        shl ecx, 8
        add ecx, 267
        cmp ecx, edx
        jne objtool_LBB26_13
        mov r15d, r11d
        mov qword[rbp - 56], r9
        cmp byte[padding], 0
        je objtool_LBB26_348
objtool_LBB26_192:
        cmp eax, 32
        jb objtool_LBB26_13
        mov eax, dword[r13 + 48]
        mov qword[rbp - 64], rax
        cmp r15w, -31132
        jne objtool_LBB26_195
        mov rcx, qword[rbp - 64]
        shl rcx, 32
        mov eax, dword[r13 + 44]
        or rcx, rax
        mov qword[rbp - 64], rcx
objtool_LBB26_195:
        mov r10, qword[rbp - 120]
        jmp objtool_LBB26_250
objtool_LBB26_196:
        cmp dword[r13 + 28], 0
        jne objtool_LBB26_13
        cmp dword[r13 + 32], 0
        jne objtool_LBB26_13
        cmp dword[r13 + 36], 0
        jne objtool_LBB26_13
        cmp dword[r13 + 40], 0
        jne objtool_LBB26_13
        jmp objtool_LBB26_186
objtool_LBB26_200:
        lea rcx, [objtool_L_str_251]
        mov qword[rbp - 48], rcx
        test r12b, r12b
        jne objtool_LBB26_13
        mov edx, dword[rbp - 144]
        cmp edx, 1
        sete cl
        test al, cl
        jne objtool_LBB26_13
        cmp edx, 3
        je objtool_LBB26_13
        cmp edx, 8
        je objtool_LBB26_13
        mov r8d, dword[rule_count]
        mov r14d, dword[sec_count]
        mov eax, dword[original_count]
        mov qword[rbp - 96], rax
        mov rax, qword[names]
        mov qword[rbp - 120], rax
        mov r9, qword[sections]
        mov rax, qword[updated]
        mov qword[rbp - 192], rax
        mov rax, qword[prior_size]
        mov qword[rbp - 168], rax
        mov rax, qword[source_bytes]
        mov qword[rbp - 208], rax
        mov r10, qword[payload]
        xor r11d, r11d
        test r8d, r8d
        cmovle r8d, r11d
        lea rax, [objtool_L_str_285]
        mov qword[rbp - 48], rax
        lea r13, [rules]
        mov qword[rbp - 216], r8
        mov qword[rbp - 184], r9
        mov qword[rbp - 176], r10
objtool_LBB26_205:
        cmp r11, r8
        je objtool_LBB26_182
        imul r15, r11, 48
        mov eax, dword[r15 + r13]
        cmp eax, 12
        jl objtool_LBB26_231
        jne objtool_LBB26_210
        cmp r14d, 1048576
        je objtool_LBB26_465
        mov esi, r14d
        lea eax, [r14 + 1]
        mov dword[sec_count], eax
        mov rcx, qword[r15 + r13 + 8]
        mov rdx, qword[rbp - 120]
        mov qword[rdx + 8*rsi], rcx
        mov rcx, rsi
        shl rcx, 6
        xor edx, edx
        cmp byte[r15 + r13 + 46], 0
        setne dl
        lea rdx, [rdx + 2*rdx + 1]
        mov rdi, 4294967296
        mov qword[r9 + rcx], rdi
        pxor xmm0, xmm0
        movdqu dqword[r9 + rcx + 8], xmm0
        movdqu dqword[r9 + rcx + 24], xmm0
        and qword[r9 + rcx + 40], 0
        mov qword[r9 + rcx + 48], rdx
        and qword[r9 + rcx + 56], 0
        mov r14d, eax
        jmp objtool_LBB26_228
objtool_LBB26_210:
        mov dword[rbp - 152], eax
        mov qword[rbp - 200], r14
        mov qword[rbp - 160], r11
        mov qword[rbp - 136], r15
        lea r14, [r15 + r13]
        add r14, 8
        xor r15d, r15d
        push 1
        pop rbx
objtool_LBB26_211:
        cmp rbx, qword[rbp - 96]
        jae objtool_LBB26_216
        mov rax, qword[rbp - 120]
        mov rdi, qword[rax + 8*rbx]
        mov rsi, qword[r14]
        call same
        test eax, eax
        je objtool_LBB26_215
        test r15d, r15d
        jne objtool_LBB26_330
        mov r15d, ebx
objtool_LBB26_215:
        inc rbx
        jmp objtool_LBB26_211
objtool_LBB26_216:
        test r15d, r15d
        je objtool_LBB26_13
        mov esi, r15d
        mov rcx, rsi
        shl rcx, 6
        mov rbx, qword[rbp - 184]
        mov eax, dword[rbx + rcx + 4]
        cmp eax, 1
        je objtool_LBB26_220
        cmp eax, 1879048193
        je objtool_LBB26_220
        cmp eax, 7
        jne objtool_LBB26_636
objtool_LBB26_220:
        cmp dword[rbp - 152], 14
        jne objtool_LBB26_224
        mov rdx, qword[rbp - 192]
        cmp byte[rdx + rsi], 0
        mov rax, qword[rbp - 168]
        lea rax, [rax + 8*rsi]
        mov rdi, rcx
        lea rcx, [rbx + rcx + 32]
        cmovne rcx, rax
        mov eax, dword[rcx]
        mov rcx, qword[rbp - 136]
        mov dword[rcx + r13 + 40], eax
        test eax, eax
        je objtool_LBB26_635
        cmp byte[rdx + rsi], 0
        je objtool_LBB26_232
        mov rax, qword[rbp - 184]
        mov rax, qword[rax + rdi + 24]
        add rax, qword[rbp - 208]
        jmp objtool_LBB26_233
objtool_LBB26_224:
        mov r13, rcx
        mov r15, rsi
        mov rdi, qword[r14]
        call selected
        test eax, eax
        je objtool_LBB26_634
        test byte[rbx + r13 + 9], 8
        jne objtool_LBB26_514
        mov rax, qword[rbp - 120]
        mov rdi, qword[rax + 8*r15]
        lea rsi, [objtool_L_str_277]
        call starts
        test eax, eax
        jne objtool_LBB26_514
        mov rax, qword[rbp - 192]
        mov rsi, r15
        mov byte[rax + r15], 1
        mov r9, qword[rbp - 184]
        mov rax, qword[r9 + r13 + 32]
        mov rcx, qword[rbp - 168]
        mov qword[rcx + 8*r15], rax
        lea r13, [rules]
        mov r8, qword[rbp - 216]
        mov r10, qword[rbp - 176]
        mov r11, qword[rbp - 160]
        mov r14, qword[rbp - 200]
        mov r15, qword[rbp - 136]
objtool_LBB26_228:
        mov rbx, rsi
        shl rsi, 6
        mov rdi, qword[r9 + rsi + 56]
        mov ecx, dword[r15 + r13 + 40]
        test rdi, rdi
        je objtool_LBB26_230
        mov rax, rcx
        xor edx, edx
        div rdi
        test rdx, rdx
        jne objtool_LBB26_492
objtool_LBB26_230:
        mov qword[r9 + rsi + 32], rcx
        mov rax, qword[r15 + r13 + 32]
        mov qword[r10 + 8*rbx], rax
objtool_LBB26_231:
        inc r11
        jmp objtool_LBB26_205
objtool_LBB26_232:
        mov rcx, rsi
        mov rax, qword[rbp - 176]
        mov rax, qword[rax + 8*rsi]
objtool_LBB26_233:
        lea r13, [rules]
        mov rcx, qword[rbp - 136]
        mov qword[rcx + r13 + 32], rax
        mov r8, qword[rbp - 216]
        mov r9, qword[rbp - 184]
        mov r10, qword[rbp - 176]
        mov r11, qword[rbp - 160]
        mov r14, qword[rbp - 200]
        jmp objtool_LBB26_231
objtool_LBB26_234:
        xor eax, eax
        mov qword[rbp - 48], rax
        mov rdi, qword[rbp - 168]
        mov rsi, qword[rbp - 240]
        xor edx, edx
        call firmware_write
        test eax, eax
        jne objtool_LBB26_13
        jmp objtool_LBB26_11
objtool_LBB26_235:
        cmp dword[rbp - 112], 0
        setne cl
        mov esi, dword[linked_image]
        test esi, esi
        sete dl
        mov dil, byte[debug]
        mov r14b, byte[locals]
        mov r15b, byte[temporary]
        mov eax, dword[rule_count]
        cmp dword[rbp - 64], 0
        jne objtool_LBB26_243
        or cl, byte[rbp - 80]
        or cl, dl
        jne objtool_LBB26_243
        test dil, 1
        jne objtool_LBB26_243
        test r14b, 1
        jne objtool_LBB26_243
        test r15b, 1
        jne objtool_LBB26_243
        test eax, eax
        jne objtool_LBB26_243
        mov rdi, qword[result_bytes]
        mov rsi, qword[source_bytes]
        mov ebx, dword[input_size]
        mov rdx, rbx
        call memcpy
        mov dword[used], ebx
objtool_LBB26_242:
        xor eax, eax
        jmp objtool_LBB26_12
objtool_LBB26_243:
        mov ecx, dword[rbp - 144]
        cmp ecx, 1
        jne objtool_LBB26_296
        cmp dword[elf32], 0
        jne objtool_LBB26_310
        test byte[padding], 1
        jne objtool_LBB26_310
        cmp dword[address_count], 0
        sete al
        cmp byte[section_adjust+8], 0
        sete cl
        and cl, al
        mov eax, dword[hex_output]
        test eax, eax
        sete dl
        and dl, cl
        or r12b, dl
        jne objtool_LBB26_313
        cmp word[hdr+16], 1
        jne objtool_LBB26_311
        jmp objtool_LBB26_312
objtool_LBB26_248:
        mov r15d, r11d
        mov qword[rbp - 56], r9
objtool_LBB26_249:
        xor eax, eax
        mov qword[rbp - 64], rax
objtool_LBB26_250:
        lea r14d, [r10 + 1]
        mov dword[original_count], r14d
        imul edi, r14d, 101
        call section_workspace
        test eax, eax
        je objtool_LBB26_13
        mov rcx, qword[sections]
        mov eax, r14d
        mov rdx, rax
        shl rdx, 6
        mov qword[rbp - 168], rcx
        add rdx, rcx
        mov qword[names], rdx
        mov qword[rbp - 104], rdx
        lea rcx, [rdx + 8*rax]
        mov qword[payload], rcx
        mov qword[rbp - 216], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_original], rcx
        mov qword[rbp - 192], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_index], rcx
        lea rdx, [rcx + 4*rax]
        mov qword[rbp - 176], rdx
        mov qword[coff_names], rdx
        shl rax, 2
        xor edx, edx
        mov r9, qword[rbp - 56]
        mov r10, qword[rbp - 120]
objtool_LBB26_252:
        cmp rax, rdx
        je objtool_LBB26_254
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB26_252
objtool_LBB26_254:
        movzx eax, bl
        inc eax
        pxor xmm0, xmm0
        movdqu dqword[hdr], xmm0
        mov word[hdr+16], ax
        mov word[hdr+18], r15w
        movdqu dqword[hdr+20], xmm0
        movdqu dqword[hdr+36], xmm0
        cmp dword[hex_output], 0
        movdqu dqword[hdr+48], xmm0
        setne al
        and al, bl
        cmp al, 1
        jne objtool_LBB26_257
        mov eax, dword[r13 + 36]
        test rax, rax
        je objtool_LBB26_257
        add rax, qword[rbp - 64]
        mov qword[hdr+24], rax
        jb objtool_LBB26_13
objtool_LBB26_257:
        mov eax, r9d
        lea rcx, [r13 + 48]
        add r13, 8
        test r12d, r12d
        cmovne r13, rcx
        mov ecx, dword[r13]
        mov esi, dword[r13 + 4]
        mov edx, dword[coff_width]
        mov qword[rbp - 256], rdx
        imul rsi, rdx
        add rsi, rcx
        mov rdx, qword[source_bytes]
        add r9, rdx
        mov ecx, dword[input_size]
        imul edi, r10d, 40
        add edi, eax
        mov dword[rbp - 288], edi
        mov rdi, rcx
        sub rdi, rsi
        setae al
        mov qword[rbp - 272], rdi
        cmp rdi, 4
        setae dil
        and dil, al
        mov byte[rbp - 280], dil
        mov qword[rbp - 208], rdx
        add rsi, rdx
        mov qword[rbp - 224], rsi
        cmp qword[alloc_prefix], 0
        setne al
        mov edx, dword[output_format]
        mov dword[rbp - 144], edx
        cmp edx, 1
        setne dl
        and dl, al
        mov byte[rbp - 240], dl
        mov rax, 4294967296
        lea rdx, [rax - 1]
        cmp r15w, -31132
        push -1
        pop rax
        cmove rdx, rax
        sub rdx, qword[rbp - 64]
        mov qword[rbp - 264], rdx
        push 1
        pop rdx
        xor r13d, r13d
        push 8
        pop rax
        mov qword[rbp - 248], rax
        mov qword[rbp - 232], rcx
        mov qword[rbp - 56], r9
objtool_LBB26_258:
        cmp edx, r10d
        ja objtool_LBB26_386
        imul esi, edx, 40
        add esi, -40
        mov r10d, dword[r9 + rsi + 16]
        mov r8d, dword[r9 + rsi + 20]
        mov edi, dword[r9 + rsi + 36]
        test r8, r8
        je objtool_LBB26_264
        cmp ecx, r8d
        jb objtool_LBB26_13
        mov rax, rcx
        sub rax, r8
        cmp rax, r10
        jb objtool_LBB26_13
        test r10d, r10d
        je objtool_LBB26_264
        cmp r8d, dword[rbp - 288]
        jb objtool_LBB26_13
objtool_LBB26_264:
        test r10d, r10d
        je objtool_LBB26_267
        test r8d, r8d
        jne objtool_LBB26_267
        mov eax, edi
        and eax, 128
        je objtool_LBB26_13
objtool_LBB26_267:
        add rsi, r9
        test bl, bl
        mov qword[rbp - 184], r13
        mov qword[rbp - 160], r8
        mov dword[rbp - 96], edi
        je objtool_LBB26_269
        mov eax, dword[rsi + 8]
        cmp eax, r10d
        mov ecx, r10d
        cmovb ecx, eax
        test eax, eax
        cmove ecx, r10d
        mov eax, ecx
        mov qword[rbp - 136], rax
        jmp objtool_LBB26_270
objtool_LBB26_269:
        mov qword[rbp - 136], r10
objtool_LBB26_270:
        mov dword[rbp - 152], edx
        mov r12d, edx
        lea r15, [r12 + 8*r12]
        mov r13, qword[rbp - 176]
        lea r14, [r15 + r13]
        mov rdi, r14
        push 8
        pop rdx
        mov qword[rbp - 72], rsi
        call memcpy
        mov r11, qword[rbp - 72]
        mov byte[r13 + r15 + 8], 0
        mov rax, qword[rbp - 104]
        mov qword[rax + 8*r12], r14
        cmp byte[r11], 47
        mov r9, qword[rbp - 56]
        mov r13, qword[rbp - 184]
        jne objtool_LBB26_282
        mov ecx, r13d
        add rcx, r9
        xor eax, eax
        push 1
        pop rdx
objtool_LBB26_272:
        cmp rdx, 8
        je objtool_LBB26_276
        movzx esi, byte[rcx + rdx]
        test esi, esi
        je objtool_LBB26_276
        lea edi, [rsi - 58]
        cmp dil, -10
        jb objtool_LBB26_13
        imul eax, eax, 10
        add eax, esi
        add eax, -48
        inc rdx
        jmp objtool_LBB26_272
objtool_LBB26_276:
        cmp byte[rbp - 280], 0
        je objtool_LBB26_13
        cmp eax, 4
        mov rdx, qword[rbp - 224]
        jb objtool_LBB26_13
        mov ecx, dword[rdx]
        cmp eax, ecx
        jae objtool_LBB26_13
        cmp qword[rbp - 272], rcx
        jb objtool_LBB26_13
        cmp byte[rdx + rcx - 1], 0
        jne objtool_LBB26_13
        mov r14d, eax
        add r14, rdx
        mov rax, qword[rbp - 104]
        mov qword[rax + 8*r12], r14
objtool_LBB26_282:
        mov rax, qword[rbp - 192]
        mov qword[rax + 8*r12], r14
        mov r8d, dword[rbp - 96]
        test r8b, 96
        setne r15b
        test r8w, 2560
        sete al
        cmp byte[rbp - 240], 0
        mov qword[rbp - 200], r12
        je objtool_LBB26_290
        mov rax, qword[rbp - 104]
        mov r14, qword[rax + 8*r12]
        mov rdi, r14
        lea rsi, [objtool_L_str_278]
        call starts
        mov r15b, 1
        mov cl, 1
        test eax, eax
        mov r12, qword[rbp - 136]
        jne objtool_LBB26_288
        mov rdi, r14
        lea rsi, [objtool_L_str_277]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB26_288
        mov rdi, r14
        lea rsi, [objtool_L_str_279]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB26_288
        mov rdi, r14
        lea rsi, [objtool_L_str_280]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB26_288
        mov rdi, r14
        lea rsi, [objtool_L_str_281]
        call starts
        test eax, eax
        setne cl
objtool_LBB26_288:
        mov r8d, dword[rbp - 96]
        test r8b, -96
        mov r9, qword[rbp - 56]
        mov r11, qword[rbp - 72]
        jne objtool_LBB26_291
        mov eax, r8d
        shr al, 6
        xor cl, 1
        and cl, al
        mov r15d, ecx
        jmp objtool_LBB26_291
objtool_LBB26_290:
        and r15b, al
        mov r12, qword[rbp - 136]
objtool_LBB26_291:
        mov edx, dword[r11 + 12]
        mov eax, r12d
        cmp qword[rbp - 64], 0
        mov r10, qword[rbp - 120]
        je objtool_LBB26_295
        test edx, edx
        je objtool_LBB26_295
        mov rcx, qword[rbp - 264]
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
objtool_LBB26_295:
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
        mov r14, qword[rbp - 200]
        mov rcx, r14
        shl rcx, 6
        mov r11, qword[rbp - 160]
        test r11, r11
        push 8
        pop r8
        cmove edi, r8d
        mov r8, qword[rbp - 168]
        and dword[r8 + rcx], 0
        mov dword[r8 + rcx + 4], edi
        movzx edi, r15b
        add edi, edi
        mov qword[r8 + rcx + 8], rdi
        mov qword[r8 + rcx + 16], rdx
        and qword[r8 + rcx + 24], 0
        mov qword[r8 + rcx + 32], rax
        and qword[r8 + rcx + 40], 0
        mov qword[r8 + rcx + 48], rsi
        and qword[r8 + rcx + 56], 0
        add r11, qword[rbp - 208]
        mov rax, qword[rbp - 216]
        mov qword[rax + 8*r14], r11
        mov edx, dword[rbp - 152]
        inc edx
        add r13d, 40
        mov rcx, qword[rbp - 232]
        jmp objtool_LBB26_258
objtool_LBB26_296:
        test r12b, r12b
        je objtool_LBB26_326
        cmp dword[address_count], 0
        lea rcx, [objtool_L_str_255]
        mov qword[rbp - 48], rcx
        jne objtool_LBB26_13
        cmp byte[section_adjust+8], 0
        jne objtool_LBB26_13
        cmp byte[start_set], 0
        jne objtool_LBB26_13
        cmp byte[start_adjust+8], 0
        mov edx, dword[rbp - 144]
        jne objtool_LBB26_13
        lea rcx, [objtool_L_str_256]
        mov qword[rbp - 48], rcx
        cmp edx, 2
        je objtool_LBB26_13
        cmp dword[rbp - 144], 7
        je objtool_LBB26_13
        movzx ecx, word[hdr+16]
        cmp cx, 2
        jne objtool_LBB26_493
        test eax, eax
        setne al
        cmp dword[rbp - 56], 0
        setne cl
        or al, byte[extract_symbol]
        mov dl, byte[rbp - 72]
        or dl, cl
        or dl, al
        lea rax, [objtool_L_str_298]
        mov qword[rbp - 48], rax
        test dl, 1
        jne objtool_LBB26_13
        cmp qword[symbol_prefix], 0
        jne objtool_LBB26_13
        cmp qword[section_prefix], 0
        jne objtool_LBB26_13
        cmp qword[alloc_prefix], 0
        jne objtool_LBB26_13
        mov r12d, edi
        test dil, 1
        je objtool_LBB26_641
        call pe_edits
        test eax, eax
        setne al
        or al, r15b
        test al, 1
        jne objtool_LBB26_13
        jmp objtool_LBB26_642
objtool_LBB26_310:
        cmp word[hdr+16], 1
        sete al
        or r12b, al
        jne objtool_LBB26_312
objtool_LBB26_311:
        call load_addresses
        test eax, eax
        je objtool_LBB26_385
objtool_LBB26_312:
        mov eax, dword[hex_output]
objtool_LBB26_313:
        test eax, eax
        je objtool_LBB26_331
        push 64
        pop r15
        mov rax, qword[new_symbols]
        mov qword[rbp - 56], rax
        xor ebx, ebx
        push 1
        pop r14
        mov r13d, dword[original_count]
objtool_LBB26_315:
        mov eax, r13d
        cmp r14, rax
        jae objtool_LBB26_345
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB26_325
        mov r12, qword[sections]
        lea rsi, [r12 + r15]
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r14]
        call place_section
        test eax, eax
        je objtool_LBB26_420
        mov ecx, dword[stride]
        test rcx, rcx
        je objtool_LBB26_320
        mov rax, qword[r12 + r15 + 16]
        xor edx, edx
        div rcx
        mov qword[r12 + r15 + 16], rax
objtool_LBB26_320:
        mov edi, dword[r12 + r15 + 32]
        call byte_size
        mov rcx, qword[r12 + r15 + 16]
        mov rdx, rcx
        shr rdx, 32
        jne objtool_LBB26_420
        cmp eax, 33554432
        ja objtool_LBB26_420
        cmp ebx, 2097151
        ja objtool_LBB26_420
        mov r13d, dword[original_count]
        test eax, eax
        je objtool_LBB26_325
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
objtool_LBB26_325:
        inc r14
        add r15, 64
        jmp objtool_LBB26_315
objtool_LBB26_326:
        mov dword[rbp - 72], esi
        lea rax, [objtool_L_str_258]
        mov qword[rbp - 48], rax
        cmp ecx, 3
        je objtool_LBB26_13
        cmp ecx, 8
        je objtool_LBB26_13
        mov al, byte[extract_symbol]
        mov byte[rbp - 88], al
        cmp al, 1
        jne objtool_LBB26_421
        and qword[hdr+24], 0
        jmp objtool_LBB26_422
objtool_LBB26_330:
        lea rax, [objtool_L_str_284]
        jmp objtool_LBB26_12
objtool_LBB26_331:
        mov eax, dword[stride]
        cmp eax, 1
        adc eax, 0
        xor r13d, r13d
        cmp word[hdr+16], 1
        setne cl
        mov byte[rbp - 56], 1
        cmp byte[padding], 0
        jne objtool_LBB26_333
        cmp dword[address_count], 0
        setne dl
        cmp byte[section_adjust+8], 0
        setne sil
        or sil, dl
        mov byte[rbp - 56], sil
objtool_LBB26_333:
        mov rdx, qword[new_symbols]
        mov qword[rbp - 64], rdx
        mov r13b, cl
        mov eax, eax
        mov qword[rbp - 72], rax
        xor r12d, r12d
        push 1
        pop r15
        push 64
        pop rbx
        mov r14d, dword[original_count]
        lea rax, [objtool_L_str_254]
        mov qword[rbp - 48], rax
objtool_LBB26_334:
        mov eax, r14d
        cmp r15, rax
        jae objtool_LBB26_351
        mov edi, r15d
        call raw_part
        test eax, eax
        je objtool_LBB26_344
        cmp dword[address_count], 0
        mov r14, qword[sections]
        jne objtool_LBB26_338
        cmp byte[section_adjust+8], 0
        je objtool_LBB26_339
objtool_LBB26_338:
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r15]
        lea rsi, [r14 + rbx]
        call place_section
        test eax, eax
        je objtool_LBB26_13
objtool_LBB26_339:
        cmp byte[rbp - 56], 0
        je objtool_LBB26_341
        mov rax, qword[r14 + rbx + 16]
        mov rdi, qword[r14 + rbx + 32]
        test rax, rax
        push 1
        pop rcx
        cmovne r13d, ecx
        add rax, rdi
        jae objtool_LBB26_342
        jmp objtool_LBB26_13
objtool_LBB26_341:
        mov rdi, qword[r14 + rbx + 32]
objtool_LBB26_342:
        call byte_size
        cmp eax, 67108864
        ja objtool_LBB26_13
        mov ecx, eax
        mov r14d, dword[original_count]
        mov rax, qword[sections]
        mov rax, qword[rax + rbx + 16]
        xor edx, edx
        div qword[rbp - 72]
        mov rdx, qword[rbp - 128]
        cmp rax, rdx
        cmovae rax, rdx
        test ecx, ecx
        cmovne rdx, rax
        mov qword[rbp - 128], rdx
        push 1
        pop rax
        mov r12d, eax
objtool_LBB26_344:
        inc r15
        add rbx, 64
        jmp objtool_LBB26_334
objtool_LBB26_345:
        test ebx, ebx
        je objtool_LBB26_415
        mov rsi, qword[hdr+24]
        mov edi, ebx
        xor edx, edx
objtool_LBB26_347:
        call firmware_write
        test eax, eax
        jne objtool_LBB26_242
        jmp objtool_LBB26_420
objtool_LBB26_348:
        cmp dword[address_count], 0
        jne objtool_LBB26_192
        cmp byte[section_adjust+8], 0
        jne objtool_LBB26_192
        cmp dword[hex_output], 0
        je objtool_LBB26_249
        jmp objtool_LBB26_192
objtool_LBB26_351:
        mov ecx, dword[address_count]
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        imul rcx, rcx, 24
        lea rdx, [addresses]
        push 1
        pop rsi
objtool_LBB26_352:
        cmp rcx, rax
        je objtool_LBB26_354
        cmp byte[rax + rdx + 18], 0
        cmovne r13d, esi
        add rax, 24
        jmp objtool_LBB26_352
objtool_LBB26_354:
        test r12d, r12d
        je objtool_LBB26_433
objtool_LBB26_355:
        xor eax, eax
        test r13d, r13d
        mov rcx, qword[rbp - 128]
        cmove rcx, rax
        mov qword[rbp - 128], rcx
        push 1
        pop r15
objtool_LBB26_356:
        mov eax, r14d
        cmp r15, rax
        jae objtool_LBB26_508
        mov rbx, qword[sections]
        mov edi, r15d
        call raw_part
        test eax, eax
        je objtool_LBB26_384
        mov r14, r15
        shl r14, 6
        mov edi, dword[rbx + r14 + 32]
        call byte_size
        test eax, eax
        je objtool_LBB26_384
        mov ecx, eax
        mov r11, rbx
        mov rax, qword[rbx + r14 + 16]
        xor edx, edx
        div qword[rbp - 72]
        test r13d, r13d
        je objtool_LBB26_361
        mov r12, rax
        sub r12, qword[rbp - 128]
        jmp objtool_LBB26_363
objtool_LBB26_361:
        mov r12, qword[r11 + r14 + 48]
        cmp r12, 67108864
        ja objtool_LBB26_13
        cmp r12, 1
        adc r12, 0
        mov eax, dword[used]
        add rax, r12
        dec rax
        neg r12
        and r12, rax
objtool_LBB26_363:
        cmp r12, 67108864
        ja objtool_LBB26_13
        mov ebx, ecx
        mov eax, 67108864
        sub rax, r12
        cmp rax, rbx
        jb objtool_LBB26_13
        cmp dword[stride], 0
        setne al
        or al, byte[rbp - 56]
        je objtool_LBB26_367
        test r13d, r13d
        jne objtool_LBB26_370
        jmp objtool_LBB26_378
objtool_LBB26_367:
        test r13d, r13d
        je objtool_LBB26_378
        cmp dword[elf32], 0
        je objtool_LBB26_378
        cmp word[hdr+16], 1
        je objtool_LBB26_378
objtool_LBB26_370:
        mov eax, dword[used]
        add eax, 7
        shr eax, 3
        lea rcx, [r12 + rbx]
        add rcx, 7
        shr rcx, 3
        sub ecx, eax
        jbe objtool_LBB26_374
        add rax, qword[rbp - 64]
        xor edx, edx
objtool_LBB26_372:
        cmp rcx, rdx
        je objtool_LBB26_374
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB26_372
objtool_LBB26_374:
        lea rax, [r12 + rbx]
        mov edx, r12d
        mov r9, qword[rbp - 64]
        push 1
        pop r10
objtool_LBB26_375:
        mov ecx, edx
        cmp rax, rcx
        jbe objtool_LBB26_378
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
        jb objtool_LBB26_431
        or sil, dil
        mov byte[r9 + rcx], sil
        inc edx
        jmp objtool_LBB26_375
objtool_LBB26_378:
        mov eax, dword[used]
        mov rdi, qword[result_bytes]
        cmp r12, rax
        jbe objtool_LBB26_382
        mov cl, byte[gap_byte]
objtool_LBB26_380:
        cmp r12, rax
        je objtool_LBB26_382
        mov byte[rdi + rax], cl
        inc rax
        jmp objtool_LBB26_380
objtool_LBB26_382:
        lea rax, [r11 + r14]
        add rax, 32
        add rdi, r12
        mov rcx, qword[payload]
        mov rsi, qword[rcx + 8*r15]
        mov edx, dword[rax]
        call copy_bytes
        add rbx, r12
        mov eax, dword[used]
        cmp rbx, rax
        jbe objtool_LBB26_384
        mov dword[used], ebx
objtool_LBB26_384:
        inc r15
        mov r14d, dword[original_count]
        jmp objtool_LBB26_356
objtool_LBB26_385:
        lea rax, [objtool_L_str_252]
        jmp objtool_LBB26_12
objtool_LBB26_386:
        mov r15, qword[rbp - 208]
        movzx ebx, word[hdr+18]
        movzx edi, bx
        call coff_target
        test eax, eax
        je objtool_LBB26_464
        mov r12b, 1
        mov ecx, dword[rbp - 144]
        cmp ecx, 7
        jne objtool_LBB26_142
        lea rax, [objtool_L_str_244]
        mov qword[rbp - 48], rax
        cmp byte[editing], 0
        jne objtool_LBB26_13
        cmp dword[dumps], 0
        jne objtool_LBB26_13
        cmp dword[debug_mode], 0
        jne objtool_LBB26_13
        test byte[coff_names_set], 1
        jne objtool_LBB26_13
        test byte[extract_symbol], 1
        jne objtool_LBB26_13
        test byte[debug_only], 1
        jne objtool_LBB26_13
        cmp dword[dwo], 0
        jne objtool_LBB26_13
        cmp dword[reverse_group], 0
        jne objtool_LBB26_13
        cmp dword[stride], 0
        jne objtool_LBB26_13
        test byte[padding], 1
        jne objtool_LBB26_13
        cmp dword[address_count], 0
        jne objtool_LBB26_13
        cmp byte[section_adjust+8], 0
        jne objtool_LBB26_13
        cmp byte[start_set], 0
        jne objtool_LBB26_13
        cmp byte[start_adjust+8], 0
        jne objtool_LBB26_13
        mov rax, qword[normalize_coff32.image]
        test rax, rax
        jne objtool_LBB26_405
        mov edi, 67108864
        call workspace
        mov qword[normalize_coff32.image], rax
        test rax, rax
        je objtool_LBB26_13
        mov r15, qword[source_bytes]
        mov ecx, dword[input_size]
        mov qword[rbp - 232], rcx
        mov ecx, dword[coff_width]
        mov qword[rbp - 256], rcx
        movzx ebx, word[hdr+18]
objtool_LBB26_405:
        mov r14, qword[result_bytes]
        mov qword[result_bytes], rax
        cmp dword[rbp - 256], 20
        push 48
        pop rax
        mov rcx, qword[rbp - 248]
        cmove rcx, rax
        mov qword[rbp - 248], rcx
        cmp bx, 332
        jne objtool_LBB26_414
        cmp word[hdr+16], 1
        jne objtool_LBB26_414
        mov eax, dword[original_count]
        cmp eax, 65276
        ja objtool_LBB26_414
        cmp dword[rbp - 256], 18
        jne objtool_LBB26_411
        cmp word[r15 + 16], 0
        jne objtool_LBB26_414
        movzx ecx, word[r15 + 18]
        test cx, 8194
        jne objtool_LBB26_414
objtool_LBB26_411:
        mov rcx, qword[rbp - 248]
        mov edx, dword[r15 + rcx + 4]
        mov rcx, rdx
        mov qword[rbp - 56], rdx
        cmp rdx, 2796201
        ja objtool_LBB26_414
        mov ecx, dword[coff_header]
        mov rdx, qword[rbp - 248]
        mov edx, dword[r15 + rdx]
        test rdx, rdx
        jne objtool_LBB26_738
        cmp dword[rbp - 56], 0
        je objtool_LBB26_738
objtool_LBB26_414:
        mov qword[result_bytes], r14
        jmp objtool_LBB26_13
objtool_LBB26_415:
        cmp dword[input_format], 1
        jne objtool_LBB26_420
        cmp dword[input_size], 0
        jne objtool_LBB26_420
        lea rdi, [objtool_L_str_264]
        call selected
        test eax, eax
        je objtool_LBB26_420
        mov rax, qword[names]
        mov rdi, qword[rax + 8]
        mov rbx, qword[sections]
        lea rsi, [rbx + 64]
        call place_section
        test eax, eax
        je objtool_LBB26_420
        mov rsi, qword[hdr+24]
        mov rdx, qword[rbx + 80]
        xor edi, edi
        jmp objtool_LBB26_347
objtool_LBB26_420:
        lea rax, [objtool_L_str_253]
        jmp objtool_LBB26_12
objtool_LBB26_421:
        lea rdi, [hdr+24]
        call place_entry
        test eax, eax
        je objtool_LBB26_491
objtool_LBB26_422:
        cmp dword[rbp - 56], 0
        je objtool_LBB26_439
        lea rax, [objtool_L_str_260]
        mov qword[rbp - 48], rax
        cmp dword[rbp - 64], 2
        je objtool_LBB26_13
        mov ecx, dword[symtab]
        test ecx, ecx
        je objtool_LBB26_515
        mov edx, dword[sec_count]
objtool_LBB26_426:
        cmp dword[shndx], 0
        jne objtool_LBB26_430
        cmp edx, 65281
        jb objtool_LBB26_430
        cmp edx, 1048576
        je objtool_LBB26_13
        lea eax, [rdx + 1]
        mov dword[sec_count], eax
        mov dword[shndx], edx
        mov rax, qword[names]
        mov edx, edx
        lea rsi, [objtool_L_str_317]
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
objtool_LBB26_430:
        mov eax, dword[symcount]
        mov rcx, qword[rbp - 56]
        add ecx, eax
        cmp ecx, 2796202
        ja objtool_LBB26_13
        jmp objtool_LBB26_440
objtool_LBB26_431:
        lea rax, [objtool_L_str_296]
objtool_LBB26_432:
        mov qword[transform_error], rax
        jmp objtool_LBB26_13
objtool_LBB26_433:
        cmp byte[padding], 1
        jne objtool_LBB26_13
        cmp dword[input_format], 1
        jne objtool_LBB26_13
        cmp dword[input_size], 0
        jne objtool_LBB26_13
        lea rdi, [objtool_L_str_264]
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
        div qword[rbp - 72]
        mov qword[rbp - 128], rax
        push 1
        pop r13
        jmp objtool_LBB26_355
objtool_LBB26_439:
        mov eax, dword[symcount]
objtool_LBB26_440:
        mov rcx, qword[required]
        mov eax, eax
        xor edx, edx
objtool_LBB26_441:
        cmp rax, rdx
        je objtool_LBB26_443
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB26_441
objtool_LBB26_443:
        cmp dword[rbp - 56], 0
        setne al
        mov ebx, dword[sec_count]
        mov r15, qword[sections]
        mov r12, qword[new_index]
        mov esi, dword[shndx]
        mov dl, byte[all]
        mov ecx, dword[shstrings]
        mov qword[rbp - 112], rcx
        mov ecx, dword[symtab]
        mov qword[rbp - 144], rcx
        mov ecx, dword[strtab]
        mov qword[rbp - 96], rcx
        mov ecx, dword[original_count]
        mov qword[rbp - 120], rcx
        mov rcx, qword[names]
        mov qword[rbp - 48], rcx
        cmp dword[rbp - 64], 2
        setne cl
        mov byte[rbp - 56], dl
        xor dl, 1
        or dl, byte[keep]
        or dl, al
        and dl, cl
        movzx eax, dl
        mov dword[rbp - 184], eax
        lea r14, [r15 + 72]
        mov dword[rbp - 128], 0
        push 1
        pop r13
        mov edx, 131600
        mov ecx, dword[rbp - 72]
        mov qword[rbp - 80], rsi
objtool_LBB26_444:
        cmp r13, rbx
        jae objtool_LBB26_462
        test ecx, ecx
        je objtool_LBB26_447
        test byte[r14], 2
        jne objtool_LBB26_453
objtool_LBB26_447:
        cmp rsi, r13
        je objtool_LBB26_454
        mov eax, dword[r14 - 4]
        cmp eax, 17
        ja objtool_LBB26_450
        bt edx, eax
        jb objtool_LBB26_454
objtool_LBB26_450:
        cmp eax, 1879002115
        sete al
        test byte[rbp - 56], al
        jne objtool_LBB26_461
        cmp qword[rbp - 112], r13
        jne objtool_LBB26_455
        mov rax, qword[rbp - 112]
        mov dword[r12 + 4*rax], 1
        jmp objtool_LBB26_461
objtool_LBB26_453:
        mov dword[r12 + 4*r13], 1
objtool_LBB26_454:
        inc r13
        add r14, 64
        jmp objtool_LBB26_444
objtool_LBB26_455:
        cmp qword[rbp - 144], r13
        je objtool_LBB26_460
        cmp qword[rbp - 96], r13
        je objtool_LBB26_460
        cmp r13, qword[rbp - 120]
        mov ecx, dword[rbp - 72]
        mov rsi, qword[rbp - 80]
        mov edx, 131600
        jae objtool_LBB26_459
        mov rax, qword[rbp - 48]
        mov rdi, qword[rax + 8*r13]
        call selected
        mov edx, 131600
        mov rsi, qword[rbp - 80]
        mov ecx, dword[rbp - 72]
        test eax, eax
        je objtool_LBB26_454
objtool_LBB26_459:
        mov dword[r12 + 4*r13], 1
        push 1
        pop rax
        mov dword[rbp - 128], eax
        jmp objtool_LBB26_454
objtool_LBB26_460:
        mov eax, dword[rbp - 184]
        mov dword[r12 + 4*r13], eax
objtool_LBB26_461:
        mov ecx, dword[rbp - 72]
        mov rsi, qword[rbp - 80]
        mov edx, 131600
        jmp objtool_LBB26_454
objtool_LBB26_462:
        cmp dword[rbp - 128], 0
        sete al
        test byte[rbp - 104], al
        je objtool_LBB26_466
objtool_LBB26_463:
        mov rax, qword[add_error]
        test rax, rax
        lea rcx, [objtool_L_str_261]
        jmp objtool_LBB26_640
objtool_LBB26_464:
        lea rax, [objtool_L_str_243]
        jmp objtool_LBB26_12
objtool_LBB26_465:
        lea rax, [objtool_L_str_290]
        jmp objtool_LBB26_12
objtool_LBB26_466:
        add r15, 68
        push 1
        pop r14
        push 1
        pop r13
        mov sil, byte[rbp - 88]
        mov dil, byte[rbp - 56]
objtool_LBB26_467:
        cmp r14, rbx
        jae objtool_LBB26_473
        cmp dword[rbp - 64], 2
        sete al
        mov ecx, dword[r15]
        cmp ecx, 4
        setne dl
        cmp ecx, 9
        setne cl
        and cl, dl
        or al, sil
        or al, dil
        or al, cl
        test al, 1
        jne objtool_LBB26_472
        mov eax, dword[r15 + 40]
        cmp dword[r12 + 4*rax], 0
        je objtool_LBB26_472
        mov rax, qword[rbp - 48]
        mov rsi, qword[rax + 8*r14]
        mov edi, r13d
        call find_rule
        mov dil, byte[rbp - 56]
        mov sil, byte[rbp - 88]
        test rax, rax
        jne objtool_LBB26_472
        mov dword[r12 + 4*r14], 1
objtool_LBB26_472:
        inc r14
        add r15, 64
        jmp objtool_LBB26_467
objtool_LBB26_473:
        mov qword[rbp - 72], r13
        cmp dword[rbp - 64], 2
        je objtool_LBB26_519
        push 1
        pop r15
        mov rax, qword[rbp - 120]
objtool_LBB26_475:
        mov eax, eax
        cmp r15, rax
        jae objtool_LBB26_518
        mov r13, qword[sections]
        mov rbx, r15
        shl rbx, 6
        cmp dword[r13 + rbx + 4], 17
        jne objtool_LBB26_484
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r15]
        call selected
        test eax, eax
        je objtool_LBB26_484
        mov edi, dword[r13 + rbx + 44]
        call symbol_section
        mov ecx, eax
        cmp r15, rcx
        je objtool_LBB26_482
        test eax, eax
        je objtool_LBB26_482
        cmp eax, dword[sec_count]
        jae objtool_LBB26_482
        mov rax, qword[new_index]
        cmp dword[rax + 4*rcx], 0
        je objtool_LBB26_484
objtool_LBB26_482:
        lea r14, [rbx + r13]
        add r14, 44
        mov edi, dword[r14]
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB26_463
        mov r12, rax
        push 4
        pop rdi
        mov rsi, rax
        call find_rule
        test rax, rax
        je objtool_LBB26_485
objtool_LBB26_484:
        inc r15
        mov eax, dword[original_count]
        jmp objtool_LBB26_475
objtool_LBB26_485:
        cmp byte[all], 1
        jne objtool_LBB26_487
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB26_484
objtool_LBB26_487:
        mov rcx, qword[r13 + rbx + 32]
        mov rax, qword[new_index]
        mov rdx, qword[payload]
        push 4
        pop rsi
objtool_LBB26_488:
        mov esi, esi
        cmp rcx, rsi
        jbe objtool_LBB26_484
        mov rdi, qword[rdx + 8*r15]
        mov edi, dword[rdi + rsi]
        add esi, 4
        cmp dword[rax + 4*rdi], 0
        je objtool_LBB26_488
        mov dword[rax + 4*r15], 1
        mov rax, qword[required]
        mov ecx, dword[r14]
        mov byte[rax + rcx], 1
        jmp objtool_LBB26_484
objtool_LBB26_491:
        lea rax, [objtool_L_str_259]
        jmp objtool_LBB26_12
objtool_LBB26_492:
        lea rax, [objtool_L_str_291]
        jmp objtool_LBB26_12
objtool_LBB26_493:
        cmp cx, 1
        jne objtool_LBB26_639
        mov ecx, dword[coff_width]
        movzx eax, word[hdr+18]
        mov word[rbp - 64], ax
        mov r8, qword[source_bytes]
        mov rax, rcx
        mov qword[rbp - 72], rcx
        cmp ecx, 20
        jne objtool_LBB26_637
objtool_LBB26_495:
        mov rax, qword[rbp - 88]
        mov esi, dword[r8 + rax + 4]
        mov eax, 67108864
        xor edx, edx
        div dword[rbp - 72]
        mov rcx, rsi
        mov qword[rbp - 56], rsi
        cmp esi, eax
        ja objtool_LBB26_639
        mov eax, dword[coff_header]
        mov qword[rbp - 48], rax
        mov r14d, dword[original_count]
        mov rax, qword[rbp - 88]
        mov eax, dword[r8 + rax]
        test rax, rax
        jne objtool_LBB26_498
        cmp dword[rbp - 56], 0
        jne objtool_LBB26_639
objtool_LBB26_498:
        mov ecx, dword[input_size]
        cmp ecx, eax
        jb objtool_LBB26_639
        mov rdx, qword[rbp - 56]
        imul edx, dword[rbp - 72]
        mov rsi, rcx
        sub rsi, rax
        cmp rsi, rdx
        jb objtool_LBB26_639
        imul edi, r14d, 40
        mov r9, qword[rbp - 48]
        add edi, r9d
        add edi, -40
        mov dword[rbp - 80], edi
        add r8, rax
        mov qword[rbp - 144], r8
        lea rdi, [r8 + rdx]
        mov qword[rbp - 112], rdi
        test rax, rax
        je objtool_LBB26_695
        cmp eax, dword[rbp - 80]
        jb objtool_LBB26_639
        lea edi, [rdx + 4]
        cmp rsi, rdi
        jb objtool_LBB26_639
        mov rsi, qword[rbp - 112]
        mov esi, dword[rsi]
        mov qword[rbp - 96], rsi
        cmp rsi, 4
        jb objtool_LBB26_639
        add eax, edx
        cmp ecx, eax
        jb objtool_LBB26_639
        sub rcx, rax
        cmp rcx, qword[rbp - 96]
        jb objtool_LBB26_639
        cmp dword[rbp - 96], 4
        jne objtool_LBB26_900
        push 4
        pop rax
        jmp objtool_LBB26_696
objtool_LBB26_508:
        mov rax, qword[pad_to]
        sub rax, qword[rbp - 128]
        jbe objtool_LBB26_242
        mov ecx, dword[used]
        cmp rax, rcx
        jbe objtool_LBB26_242
        cmp rax, 67108865
        jae objtool_LBB26_681
        mov rdx, qword[result_bytes]
        mov sil, byte[gap_byte]
objtool_LBB26_512:
        cmp rax, rcx
        je objtool_LBB26_682
        mov byte[rdx + rcx], sil
        inc rcx
        jmp objtool_LBB26_512
objtool_LBB26_514:
        lea rax, [objtool_L_str_289]
        jmp objtool_LBB26_12
objtool_LBB26_515:
        mov r14, qword[names]
        mov ebx, dword[shstrings]
        mov rdi, qword[r14 + 8*rbx]
        lea r12, [objtool_L_str_266]
        mov rsi, r12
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
        je objtool_LBB26_678
        mov edx, esi
        mov esi, ebx
        jmp objtool_LBB26_679
objtool_LBB26_518:
        mov ebx, dword[sec_count]
        mov r12, qword[new_index]
objtool_LBB26_519:
        push 1
        pop rax
objtool_LBB26_520:
        cmp rax, rbx
        jae objtool_LBB26_524
        cmp dword[r12 + 4*rax], 0
        je objtool_LBB26_523
        mov rcx, qword[rbp - 72]
        mov dword[r12 + 4*rax], ecx
        inc ecx
        mov qword[rbp - 72], rcx
objtool_LBB26_523:
        inc rax
        jmp objtool_LBB26_520
objtool_LBB26_524:
        push 1
        pop rax
        mov qword[rbp - 56], rax
objtool_LBB26_525:
        mov r14d, ebx
        cmp qword[rbp - 56], r14
        jae objtool_LBB26_663
        mov rbx, qword[new_index]
        mov rax, qword[rbp - 56]
        mov ecx, dword[rbx + 4*rax]
        test rcx, rcx
        je objtool_LBB26_623
        mov rax, rcx
        mov rdx, qword[new_sections]
        shl rcx, 6
        mov r12, qword[sections]
        mov rax, qword[rbp - 56]
        shl rax, 6
        movdqu xmm0, dqword[r12 + rax]
        movdqu xmm1, dqword[r12 + rax + 16]
        movdqu xmm2, dqword[r12 + rax + 32]
        movdqu xmm3, dqword[r12 + rax + 48]
        movdqu dqword[rdx + rcx + 32], xmm2
        movdqu dqword[rdx + rcx + 48], xmm3
        movdqu dqword[rdx + rcx + 16], xmm1
        movdqu dqword[rdx + rcx], xmm0
        mov qword[rbp - 88], rcx
        mov qword[rbp - 48], rdx
        mov ecx, dword[rdx + rcx + 40]
        test rcx, rcx
        je objtool_LBB26_529
        mov rdx, qword[rbp - 88]
        mov rsi, qword[rbp - 48]
        add rdx, rsi
        add rdx, 40
        mov ecx, dword[rbx + 4*rcx]
        mov dword[rdx], ecx
        test ecx, ecx
        je objtool_LBB26_463
objtool_LBB26_529:
        cmp dword[linked_image], 0
        je objtool_LBB26_531
        mov rcx, qword[rbp - 88]
        mov rdx, qword[rbp - 48]
        mov rdx, qword[rdx + rcx + 8]
        test dl, 2
        jne objtool_LBB26_554
objtool_LBB26_531:
        mov rcx, qword[rbp - 88]
        mov rdx, qword[rbp - 48]
        mov ecx, dword[rdx + rcx + 4]
        cmp ecx, 4
        je objtool_LBB26_539
        cmp ecx, 9
        je objtool_LBB26_539
        cmp ecx, 17
        jne objtool_LBB26_552
        mov rcx, qword[rbp - 88]
        mov rdx, qword[rbp - 48]
        add rcx, rdx
        add rcx, 32
        mov qword[rcx], 4
        lea rax, [r12 + rax + 32]
        mov rdx, qword[payload]
        push 4
        pop rsi
        push 4
        pop rdi
objtool_LBB26_535:
        mov edi, edi
        cmp qword[rax], rdi
        jbe objtool_LBB26_552
        mov r8, qword[rbp - 56]
        mov r8, qword[rdx + 8*r8]
        mov r8d, dword[r8 + rdi]
        cmp dword[rbx + 4*r8], 0
        je objtool_LBB26_538
        add rsi, 4
        mov qword[rcx], rsi
objtool_LBB26_538:
        add edi, 4
        jmp objtool_LBB26_535
objtool_LBB26_539:
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        je objtool_LBB26_541
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 48]
        cmp qword[rcx + rax + 32], 0
        jne objtool_LBB26_688
objtool_LBB26_541:
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 48]
        lea r13, [rcx + rax]
        add r13, 32
        mov edx, dword[r13 + 12]
        mov rax, qword[updated]
        mov rsi, rdx
        shl rsi, 6
        lea rcx, [8*rdx]
        add rcx, qword[prior_size]
        cmp byte[rax + rdx], 0
        mov qword[rbp - 112], rsi
        lea rax, [r12 + rsi + 32]
        cmove rax, rcx
        mov rax, qword[rax]
        mov qword[rbp - 80], rax
        mov qword[rbp - 64], rdx
        mov eax, dword[rbx + 4*rdx]
        mov dword[r13 + 12], eax
        xor r14d, r14d
objtool_LBB26_542:
        mov ecx, r14d
        mov rax, qword[r13]
        xor edx, edx
        div qword[r13 + 24]
        cmp rax, rcx
        jbe objtool_LBB26_552
        lea rdi, [rbp - 576]
        mov rsi, qword[rbp - 56]
        mov edx, r14d
        call elf_reloc
        mov rax, qword[rbp - 576]
        cmp word[hdr+16], 1
        je objtool_LBB26_545
        mov rcx, qword[sections]
        mov rdx, qword[rbp - 112]
        sub rax, qword[rcx + rdx + 16]
objtool_LBB26_545:
        mov rdi, qword[rbp - 568]
        mov rbx, rdi
        shr rbx, 32
        mov ecx, dword[symcount]
        cmp rbx, rcx
        jae objtool_LBB26_463
        mov r12, qword[rbp - 80]
        sub r12, rax
        jbe objtool_LBB26_463
        mov rcx, qword[updated]
        mov rdx, qword[rbp - 64]
        cmp byte[rcx + rdx], 0
        je objtool_LBB26_551
        mov rcx, qword[prior_size]
        mov rdx, qword[rbp - 64]
        mov r15, qword[rcx + 8*rdx]
        sub r15, rax
        jbe objtool_LBB26_463
        call reloc_width
        mov eax, eax
        cmp r12, rax
        jb objtool_LBB26_463
        cmp r15, rax
        jb objtool_LBB26_463
objtool_LBB26_551:
        mov rax, qword[required]
        mov byte[rax + rbx], 1
        inc r14d
        jmp objtool_LBB26_542
objtool_LBB26_552:
        mov ecx, dword[original_count]
        mov rbx, qword[names]
        mov rax, qword[rbp - 56]
        mov r12, qword[rbx + 8*rax]
        mov qword[rbp - 64], rcx
        cmp rax, rcx
        jae objtool_LBB26_571
        push 2
        pop rdi
        mov rsi, r12
        call find_rule
        mov r15, rax
        jmp objtool_LBB26_572
objtool_LBB26_554:
        mov rcx, qword[rbp - 88]
        mov rsi, qword[rbp - 48]
        mov ecx, dword[rsi + rcx + 4]
        test dl, 64
        jne objtool_LBB26_558
        cmp ecx, 4
        je objtool_LBB26_558
        cmp ecx, 11
        je objtool_LBB26_561
        cmp ecx, 9
        jne objtool_LBB26_623
objtool_LBB26_558:
        mov rdx, qword[rbp - 88]
        mov rsi, qword[rbp - 48]
        mov edx, dword[rsi + rdx + 44]
        test rdx, rdx
        je objtool_LBB26_560
        mov rsi, qword[rbp - 88]
        mov rdi, qword[rbp - 48]
        add rsi, rdi
        add rsi, 44
        mov edx, dword[rbx + 4*rdx]
        mov dword[rsi], edx
        test edx, edx
        je objtool_LBB26_463
objtool_LBB26_560:
        cmp ecx, 11
        jne objtool_LBB26_623
objtool_LBB26_561:
        mov ecx, dword[r12 + rax + 40]
        mov rax, qword[rbp - 88]
        mov rdx, qword[rbp - 48]
        mov rax, qword[rdx + rax + 32]
        mov esi, dword[elf32]
        xor edx, edx
        mov dword[rbp - 88], esi
        test esi, esi
        sete dl
        lea rsi, [8*rdx + 16]
        xor r13d, r13d
        xor edx, edx
        div rsi
        mov qword[rbp - 64], rax
        mov rax, qword[payload]
        mov qword[rbp - 48], rax
        shl rcx, 6
        lea r15, [r12 + rcx]
        add r15, 32
objtool_LBB26_562:
        mov eax, r13d
        cmp qword[rbp - 64], rax
        jbe objtool_LBB26_623
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rcx + 8*rax]
        lea rdi, [rbp - 576]
        mov edx, r13d
        mov ecx, dword[rbp - 88]
        call read_symbol
        mov eax, dword[rbp - 576]
        cmp qword[r15], rax
        jbe objtool_LBB26_463
        movzx eax, word[rbp - 570]
        lea ecx, [rax - 65521]
        cmp ecx, 2
        jb objtool_LBB26_570
        test eax, eax
        je objtool_LBB26_570
        cmp ax, -257
        ja objtool_LBB26_463
        cmp r14d, eax
        jbe objtool_LBB26_463
        cmp dword[rbx + 4*rax], eax
        jne objtool_LBB26_463
        shl eax, 6
        test byte[r12 + rax + 8], 2
        je objtool_LBB26_463
objtool_LBB26_570:
        inc r13d
        jmp objtool_LBB26_562
objtool_LBB26_571:
        xor r15d, r15d
objtool_LBB26_572:
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 48]
        lea r13, [rcx + rax]
        add r13, 4
        mov rax, qword[rbp - 56]
        lea rax, [rbx + 8*rax]
        mov qword[rbp - 80], rax
        push 3
        pop rdi
        mov rsi, r12
        call find_rule
        mov r14, rax
        mov rbx, qword[r13 + 4]
        bt ebx, 11
        jb objtool_LBB26_574
        mov rdi, r12
        lea rsi, [objtool_L_str_277]
        call starts
        test eax, eax
        je objtool_LBB26_580
objtool_LBB26_574:
        test r14, r14
        jne objtool_LBB26_463
        cmp dword[reverse_group], 0
        jne objtool_LBB26_463
        cmp dword[stride], 0
        jne objtool_LBB26_463
        test r15, r15
        je objtool_LBB26_580
        cmp dword[r15 + 24], 0
        jns objtool_LBB26_463
        mov al, 1
        xor ecx, ecx
        mov rdx, r15
        jmp objtool_LBB26_582
objtool_LBB26_580:
        mov rdx, r15
        test r15, r15
        setne al
        test r14, r14
        setne cl
        or rdx, r14
        je objtool_LBB26_593
        test r14, r14
        mov rdx, r15
        cmovne rdx, r14
objtool_LBB26_582:
        test dword[rdx + 28], 301991936
        jne objtool_LBB26_687
        mov edx, dword[r13]
        cmp edx, 1
        je objtool_LBB26_587
        cmp edx, 8
        je objtool_LBB26_587
        cmp edx, 17
        setne dl
        or dl, cl
        jne objtool_LBB26_463
        cmp dword[r15 + 24], 0
        jns objtool_LBB26_463
objtool_LBB26_587:
        test al, al
        je objtool_LBB26_590
        mov rsi, r15
        mov rdx, qword[r15 + 16]
        mov rdi, qword[rbp - 80]
        mov qword[rdi], rdx
        mov edx, dword[r15 + 24]
        test edx, edx
        js objtool_LBB26_590
        mov qword[r13 + 4], rdx
        mov rbx, rdx
objtool_LBB26_590:
        test cl, cl
        je objtool_LBB26_592
        movsxd rbx, dword[r14 + 24]
        mov qword[r13 + 4], rbx
        mov cl, 1
        jmp objtool_LBB26_594
objtool_LBB26_592:
        xor ecx, ecx
        jmp objtool_LBB26_594
objtool_LBB26_593:
        xor ecx, ecx
        xor eax, eax
objtool_LBB26_594:
        mov rdx, qword[group_of]
        mov rsi, qword[rbp - 56]
        mov edx, dword[rdx + 4*rsi]
        test rdx, rdx
        je objtool_LBB26_596
        mov rsi, qword[new_index]
        xor edi, edi
        cmp dword[rsi + 4*rdx], 0
        setne dil
        and rbx, -513
        shl edi, 9
        or rbx, rdi
        mov qword[r13 + 4], rbx
objtool_LBB26_596:
        mov dl, byte[debug_only]
        not dl
        or cl, dl
        test cl, 1
        jne objtool_LBB26_602
        and ebx, 2
        je objtool_LBB26_602
        mov ecx, dword[r13]
        cmp ecx, 16
        ja objtool_LBB26_600
        mov edx, 114690
        bt edx, ecx
        jb objtool_LBB26_601
objtool_LBB26_600:
        cmp ecx, 1879048193
        jne objtool_LBB26_602
objtool_LBB26_601:
        mov dword[r13], 8
objtool_LBB26_602:
        cmp dword[address_count], 0
        setne dil
        cmp byte[section_adjust+8], 0
        setne r8b
        mov esi, dword[symtab]
        mov edx, dword[strtab]
        mov ecx, dword[shstrings]
        mov r9, qword[rbp - 64]
        cmp qword[rbp - 56], r9
        jae objtool_LBB26_612
        or dil, r8b
        je objtool_LBB26_612
        cmp qword[rbp - 56], rsi
        je objtool_LBB26_612
        cmp qword[rbp - 56], rdx
        je objtool_LBB26_612
        cmp qword[rbp - 56], rcx
        je objtool_LBB26_612
        mov edi, dword[r13]
        cmp edi, 17
        ja objtool_LBB26_609
        mov r8d, 131600
        bt r8d, edi
        jb objtool_LBB26_612
objtool_LBB26_609:
        cmp edi, 1879002115
        je objtool_LBB26_612
        mov rcx, qword[rbp - 88]
        mov rdx, qword[rbp - 48]
        lea rsi, [rdx + rcx]
        add r15, 8
        test al, al
        mov rax, qword[rbp - 80]
        cmovne rax, r15
        mov rdi, qword[rax]
        call place_section
        test eax, eax
        je objtool_LBB26_463
        mov eax, dword[original_count]
        mov qword[rbp - 64], rax
        mov esi, dword[symtab]
        mov edx, dword[strtab]
        mov ecx, dword[shstrings]
objtool_LBB26_612:
        cmp byte[extract_symbol], 1
        jne objtool_LBB26_620
        mov rax, qword[rbp - 64]
        cmp qword[rbp - 56], rax
        jae objtool_LBB26_620
        cmp qword[rbp - 56], rsi
        je objtool_LBB26_620
        cmp qword[rbp - 56], rdx
        je objtool_LBB26_620
        cmp qword[rbp - 56], rcx
        je objtool_LBB26_620
        mov eax, dword[shndx]
        cmp qword[rbp - 56], rax
        je objtool_LBB26_620
        cmp dword[r13], 17
        je objtool_LBB26_620
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 48]
        and qword[rcx + rax + 32], 0
        and byte[r13 + 5], -9
objtool_LBB26_620:
        cmp dword[reverse_group], 0
        jne objtool_LBB26_624
        cmp dword[stride], 0
        jne objtool_LBB26_624
        test byte[padding], 1
        jne objtool_LBB26_624
objtool_LBB26_623:
        inc qword[rbp - 56]
        mov ebx, dword[sec_count]
        jmp objtool_LBB26_525
objtool_LBB26_624:
        cmp dword[r13], 1
        jne objtool_LBB26_623
        mov rax, qword[rbp - 64]
        cmp qword[rbp - 56], rax
        jae objtool_LBB26_623
        mov rbx, qword[rbp - 88]
        mov r14, qword[rbp - 48]
        mov edi, dword[r14 + rbx + 32]
        call byte_size
        mov ecx, eax
        mov qword[r14 + rbx + 32], rcx
        mov rax, qword[pad_to]
        sub rax, qword[r14 + rbx + 16]
        jbe objtool_LBB26_629
        cmp rax, rcx
        jbe objtool_LBB26_629
        mov rcx, qword[rbp - 88]
        mov rdx, qword[rbp - 48]
        add rcx, rdx
        add rcx, 32
        mov qword[rcx], rax
        mov rcx, rax
objtool_LBB26_629:
        cmp rcx, 67108864
        ja objtool_LBB26_463
        mov rax, qword[rbp - 88]
        mov rdx, qword[rbp - 48]
        mov rsi, qword[rdx + rax + 56]
        test rsi, rsi
        je objtool_LBB26_632
        mov rax, rcx
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB26_463
objtool_LBB26_632:
        cmp dword[input_format], 1
        jne objtool_LBB26_623
        mov qword[resource_sym+80], rcx
        mov qword[resource_sym+56], rcx
        jmp objtool_LBB26_623
objtool_LBB26_634:
        lea rax, [objtool_L_str_288]
        jmp objtool_LBB26_12
objtool_LBB26_635:
        lea rax, [objtool_L_str_287]
        jmp objtool_LBB26_12
objtool_LBB26_636:
        lea rax, [objtool_L_str_286]
        jmp objtool_LBB26_12
objtool_LBB26_637:
        cmp word[r8 + 16], 0
        jne objtool_LBB26_639
        movzx eax, word[r8 + 18]
        test ax, 8194
        je objtool_LBB26_686
objtool_LBB26_639:
        mov rax, qword[add_error]
        test rax, rax
        lea rcx, [objtool_L_str_257]
objtool_LBB26_640:
        cmovne rcx, rax
        jmp objtool_LBB26_171
objtool_LBB26_641:
        test r15b, 1
        jne objtool_LBB26_13
objtool_LBB26_642:
        cmp dword[rbp - 64], 0
        setne al
        cmp dword[rbp - 112], 0
        jne objtool_LBB26_13
        or r14b, byte[keep]
        mov cl, byte[rbp - 80]
        or cl, al
        or cl, r14b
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
        mov r14, qword[source_bytes]
        mov edx, dword[r14 + 60]
        movzx r13d, word[hdr+18]
        xor ecx, ecx
        cmp r13w, -31132
        sete al
        lea rsi, [objtool_L_str_299]
        mov qword[rbp - 48], rsi
        cmp edx, 64
        jb objtool_LBB26_13
        mov esi, edx
        and esi, 3
        jne objtool_LBB26_13
        lea esi, [rdx + 24]
        mov qword[rbp - 56], rsi
        movzx edi, word[r14 + rsi - 4]
        mov cl, al
        shl ecx, 4
        or ecx, 96
        mov esi, edi
        sub esi, ecx
        jb objtool_LBB26_13
        mov rax, qword[rbp - 56]
        lea rbx, [r14 + rax]
        test byte[rbx - 2], 2
        je objtool_LBB26_13
        mov eax, dword[rbx + 60]
        mov r8d, dword[input_size]
        mov qword[rbp - 72], r8
        cmp eax, r8d
        ja objtool_LBB26_13
        mov r8d, dword[original_count]
        mov dword[rbp - 88], r8d
        imul r8d, r8d, 40
        add edx, edi
        add edx, r8d
        add edx, -16
        cmp eax, edx
        jb objtool_LBB26_13
        mov ecx, ecx
        mov qword[rbp - 64], rcx
        mov ecx, dword[rbx + rcx - 4]
        shr esi, 3
        cmp ecx, esi
        ja objtool_LBB26_13
        add qword[rbp - 64], rbx
        cmp ecx, 5
        jb objtool_LBB26_859
        mov rdx, qword[rbp - 64]
        mov ecx, dword[rdx + 32]
        mov edx, dword[rdx + 36]
        mov esi, edx
        or esi, ecx
        je objtool_LBB26_859
        lea rsi, [objtool_L_str_300]
        mov qword[rbp - 48], rsi
        cmp ecx, eax
        jb objtool_LBB26_13
        test edx, edx
        je objtool_LBB26_13
        cmp dword[rbp - 72], ecx
        jb objtool_LBB26_13
        mov rax, qword[rbp - 72]
        sub rax, rcx
        cmp rax, rdx
        jb objtool_LBB26_13
        call pe_edits
        test eax, eax
        setne al
        or al, r12b
        test al, 1
        je objtool_LBB26_859
        lea rax, [objtool_L_str_301]
        jmp objtool_LBB26_12
objtool_LBB26_663:
        cmp dword[rbp - 72], 0
        je objtool_LBB26_463
        mov eax, dword[linked_image]
        test eax, eax
        je objtool_LBB26_683
        test byte[debug_only], 1
        je objtool_LBB26_683
        movzx r15d, word[hdr+56]
        cmp r15d, 65535
        jne objtool_LBB26_668
        mov rax, qword[sections]
        mov r15d, dword[rax + 44]
objtool_LBB26_668:
        xor ecx, ecx
        cmp dword[elf32], 0
        mov rax, qword[hdr+32]
        sete cl
        lea ecx, [4*rcx + 3]
        test ecx, eax
        jne objtool_LBB26_463
        movzx r12d, word[hdr+54]
        imul r12d, r15d
        lea esi, [rax + r12]
        mov rcx, qword[sections]
        add rcx, 96
        push 1
        pop rdx
        mov qword[rbp - 64], rsi
objtool_LBB26_670:
        mov ebx, esi
        cmp rdx, r14
        jae objtool_LBB26_690
        test byte[rcx - 24], 2
        je objtool_LBB26_677
        cmp dword[rcx - 28], 7
        jne objtool_LBB26_677
        mov rdi, qword[rcx]
        test rdi, rdi
        je objtool_LBB26_677
        mov r8, qword[rcx - 8]
        add rdi, r8
        cmp r8, qword[rbp - 64]
        jae objtool_LBB26_676
        cmp rdi, rax
        ja objtool_LBB26_463
objtool_LBB26_676:
        cmp rdi, rbx
        cmova esi, edi
objtool_LBB26_677:
        inc rdx
        add rcx, 64
        jmp objtool_LBB26_670
objtool_LBB26_678:
        lea edx, [rcx + 2]
        mov dword[sec_count], edx
objtool_LBB26_679:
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
        lea r8, [objtool_L_str_265]
        mov qword[r14 + 8*rcx], r8
        mov r8, qword[payload]
        lea r9, [prepare_additions.zero]
        mov qword[r8 + 8*rcx], r9
        test eax, eax
        jne objtool_LBB26_426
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
        mov qword[r14 + 8*rax], r12
        lea rsi, [objtool_L_str_268]
        mov qword[r8 + 8*rax], rsi
        jmp objtool_LBB26_426
objtool_LBB26_681:
        lea rax, [objtool_L_str_297]
        jmp objtool_LBB26_432
objtool_LBB26_682:
        mov dword[used], eax
        jmp objtool_LBB26_242
objtool_LBB26_683:
        test eax, eax
        mov eax, dword[mapped_end]
        movzx edi, word[hdr+52]
        cmovne rdi, rax
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_463
        cmp dword[linked_image], 0
        je objtool_LBB26_712
        mov rdi, qword[result_bytes]
        mov rsi, qword[source_bytes]
        mov edx, dword[mapped_end]
        call memcpy
        push 1
        pop rax
        jmp objtool_LBB26_713
objtool_LBB26_686:
        push 8
        pop rax
        mov qword[rbp - 88], rax
        jmp objtool_LBB26_495
objtool_LBB26_687:
        lea rax, [objtool_L_str_319]
        jmp objtool_LBB26_689
objtool_LBB26_688:
        lea rax, [objtool_L_str_307]
objtool_LBB26_689:
        mov qword[transform_error], rax
        jmp objtool_LBB26_463
objtool_LBB26_690:
        cmp esi, dword[mapped_end]
        ja objtool_LBB26_463
        push 1
        pop rsi
        mov rdi, rbx
        mov qword[rbp - 56], rsi
        call reserve
        test eax, eax
        js objtool_LBB26_463
        mov rdi, qword[result_bytes]
        xor eax, eax
objtool_LBB26_693:
        cmp rbx, rax
        je objtool_LBB26_750
        mov byte[rdi + rax], 0
        inc rax
        jmp objtool_LBB26_693
objtool_LBB26_695:
        xor eax, eax
objtool_LBB26_696:
        mov qword[rbp - 96], rax
objtool_LBB26_697:
        mov rax, qword[required]
        xor ecx, ecx
objtool_LBB26_698:
        cmp qword[rbp - 56], rcx
        je objtool_LBB26_700
        mov byte[rax + rcx], 0
        inc rcx
        jmp objtool_LBB26_698
objtool_LBB26_700:
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 56]
        lea rcx, [4*rcx]
        xor edx, edx
objtool_LBB26_701:
        cmp rcx, rdx
        je objtool_LBB26_703
        mov byte[rax + rdx], -1
        inc rdx
        jmp objtool_LBB26_701
objtool_LBB26_703:
        mov r12, qword[names]
        xor r15d, r15d
        push 1
        pop r13
        mov rbx, qword[coff_index]
objtool_LBB26_704:
        cmp r13, r14
        jae objtool_LBB26_708
        mov rdi, qword[r12 + 8*r13]
        call selected
        test eax, eax
        je objtool_LBB26_707
        inc r15d
        mov dword[rbx + 4*r13], r15d
objtool_LBB26_707:
        inc r13
        jmp objtool_LBB26_704
objtool_LBB26_708:
        test r15d, r15d
        je objtool_LBB26_639
        imul eax, r15d, 40
        mov dword[rbp - 184], eax
        mov rdi, qword[rbp - 48]
        add edi, eax
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_639
        mov rbx, qword[result_bytes]
        mov rsi, qword[source_bytes]
        mov edx, dword[coff_header]
        mov rdi, rbx
        call memcpy
        mov eax, r15d
        shr eax, 8
        cmp dword[rbp - 72], 20
        jne objtool_LBB26_772
        mov byte[rbx + 44], r15b
        mov byte[rbx + 45], al
        mov eax, r15d
        shr eax, 16
        mov byte[rbx + 46], al
        shr r15d, 24
        push 47
        pop rcx
        mov eax, r15d
        jmp objtool_LBB26_773
objtool_LBB26_712:
        xor eax, eax
objtool_LBB26_713:
        test eax, eax
        je objtool_LBB26_716
        cmp word[hdr+56], -1
        jne objtool_LBB26_716
        mov rax, qword[sections]
        mov eax, dword[rax + 44]
        mov rcx, qword[new_sections]
        mov dword[rcx + 44], eax
objtool_LBB26_716:
        mov ecx, dword[symtab]
        mov rax, rcx
        mov qword[rbp - 128], rcx
        test rcx, rcx
        je objtool_LBB26_1087
        mov rax, qword[new_index]
        mov qword[rbp - 56], rax
        mov rcx, qword[rbp - 128]
        mov ebx, dword[rax + 4*rcx]
        test ebx, ebx
        je objtool_LBB26_1087
        mov ecx, dword[add_count]
        mov rax, qword[new_sections]
        mov qword[rbp - 88], rax
        mov qword[rbp - 144], rcx
        test rcx, rcx
        je objtool_LBB26_913
        mov eax, dword[symcount]
        mov dword[rbp - 120], eax
        mov ebx, dword[sec_count]
        mov rax, qword[names]
        mov qword[rbp - 80], rax
        xor eax, eax
        mov qword[rbp - 112], rax
        lea rax, [objtool_L_str_315]
        mov qword[rbp - 96], rax
objtool_LBB26_720:
        mov rax, qword[rbp - 112]
        cmp rax, qword[rbp - 144]
        je objtool_LBB26_912
        imul rax, qword[rbp - 112], 56
        lea rdx, [additions]
        cmp qword[rax + rdx + 16], 0
        mov ecx, 0
        cmove ecx, dword[rbp - 120]
        mov dword[rax + rdx + 40], ecx
        and dword[rax + rdx + 36], 0
        mov r14, qword[rax + rdx + 8]
        test r14, r14
        je objtool_LBB26_737
        lea rcx, [additions]
        add rax, rcx
        add rax, 36
        mov qword[rbp - 48], rax
        mov dword[rbp - 64], 0
        push 1
        pop r15
objtool_LBB26_723:
        cmp r15, rbx
        jae objtool_LBB26_736
        mov rax, qword[rbp - 56]
        mov r13d, dword[rax + 4*r15]
        test r13, r13
        je objtool_LBB26_734
        mov edi, r15d
        call prefix_for
        mov rsi, r14
        test rax, rax
        je objtool_LBB26_728
        mov r12, rax
        mov rdi, r14
        mov rsi, rax
        call starts
        test eax, eax
        je objtool_LBB26_734
        mov rdi, r12
        call length
        mov esi, eax
        add rsi, r14
objtool_LBB26_728:
        mov rax, qword[rbp - 80]
        mov rdi, qword[rax + 8*r15]
        call same
        test eax, eax
        je objtool_LBB26_734
        cmp dword[rbp - 64], 0
        jne objtool_LBB26_748
        mov rax, r13
        shl rax, 6
        mov rcx, qword[rbp - 88]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 16
        ja objtool_LBB26_735
        mov edx, 115074
        bt edx, ecx
        jae objtool_LBB26_735
objtool_LBB26_732:
        mov rcx, qword[rbp - 48]
        mov rcx, qword[rcx - 12]
        mov rdx, qword[rbp - 88]
        cmp rcx, qword[rdx + rax + 32]
        ja objtool_LBB26_748
        mov rax, qword[rbp - 48]
        mov dword[rax], r13d
        mov eax, r13d
        mov dword[rbp - 64], r13d
objtool_LBB26_734:
        inc r15
        jmp objtool_LBB26_723
objtool_LBB26_735:
        cmp ecx, 1879048193
        je objtool_LBB26_732
        jmp objtool_LBB26_748
objtool_LBB26_736:
        cmp dword[rbp - 64], 0
        je objtool_LBB26_749
objtool_LBB26_737:
        inc qword[rbp - 112]
        jmp objtool_LBB26_720
objtool_LBB26_738:
        cmp dword[rbp - 232], edx
        jb objtool_LBB26_414
        mov rsi, qword[rbp - 56]
        imul esi, dword[rbp - 256]
        mov edi, dword[rbp - 232]
        mov r8, rdi
        sub r8, rdx
        cmp r8, rsi
        jb objtool_LBB26_414
        imul r9d, eax, 40
        add r9d, ecx
        add r9d, -40
        mov dword[rbp - 64], r9d
        lea r9, [r15 + rdx]
        mov qword[rbp - 184], r9
        add r9, rsi
        mov qword[rbp - 120], r9
        test rdx, rdx
        je objtool_LBB26_901
        cmp edx, dword[rbp - 64]
        jb objtool_LBB26_414
        lea r9d, [rsi + 4]
        cmp r8, r9
        jb objtool_LBB26_414
        mov r8, qword[rbp - 120]
        mov r8d, dword[r8]
        cmp r8, 4
        jb objtool_LBB26_414
        add esi, edx
        cmp dword[rbp - 232], esi
        jb objtool_LBB26_414
        sub rdi, rsi
        cmp rdi, r8
        jb objtool_LBB26_414
        cmp r8d, 4
        je objtool_LBB26_902
        lea edx, [r8 - 1]
        mov rsi, qword[rbp - 120]
        cmp byte[rsi + rdx], 0
        mov edx, r8d
        mov dword[rbp - 112], r8d
        jne objtool_LBB26_414
        jmp objtool_LBB26_902
objtool_LBB26_748:
        lea rax, [objtool_L_str_314]
        mov qword[rbp - 96], rax
objtool_LBB26_749:
        mov rax, qword[rbp - 96]
        jmp objtool_LBB26_974
objtool_LBB26_750:
        mov rsi, qword[hdr+32]
        add rdi, rsi
        add rsi, qword[source_bytes]
        mov rdx, r12
        call memcpy
        xor eax, eax
        mov qword[rbp - 88], rax
        mov rax, qword[new_symbols]
        mov qword[rbp - 48], rax
        lea r12, [rbp - 576]
        xor r13d, r13d
objtool_LBB26_751:
        mov r14d, dword[rbp - 88]
        cmp r15d, r13d
        je objtool_LBB26_845
        mov rdi, r12
        mov esi, r13d
        call read_segment
        mov eax, dword[rbp - 576]
        cmp eax, 1685382483
        je objtool_LBB26_758
        cmp eax, 4
        je objtool_LBB26_758
        cmp eax, 6
        je objtool_LBB26_761
        cmp eax, 1
        jne objtool_LBB26_764
        mov rax, qword[rbp - 64]
        sub rax, qword[rbp - 568]
        jbe objtool_LBB26_765
        cmp qword[rbp - 544], rax
        ja objtool_LBB26_766
        jmp objtool_LBB26_767
objtool_LBB26_758:
        mov rax, qword[rbp - 544]
        test rax, rax
        je objtool_LBB26_770
        mov rcx, rbx
        sub rcx, qword[rbp - 568]
        jb objtool_LBB26_463
        cmp rax, rcx
        jbe objtool_LBB26_770
        jmp objtool_LBB26_463
objtool_LBB26_761:
        mov rax, qword[rbp - 568]
        cmp rax, qword[hdr+32]
        jb objtool_LBB26_463
        mov rcx, qword[rbp - 64]
        sub rcx, rax
        jb objtool_LBB26_463
        cmp qword[rbp - 544], rcx
        jbe objtool_LBB26_770
        jmp objtool_LBB26_463
objtool_LBB26_764:
        and qword[rbp - 544], 0
        jmp objtool_LBB26_770
objtool_LBB26_765:
        xor eax, eax
objtool_LBB26_766:
        mov qword[rbp - 544], rax
objtool_LBB26_767:
        cmp qword[rbp - 536], 0
        je objtool_LBB26_770
        cmp dword[rbp - 88], 1198371
        ja objtool_LBB26_463
        imul rax, r14, 56
        movdqu xmm0, dqword[rbp - 576]
        movdqu xmm1, dqword[rbp - 560]
        movdqu xmm2, dqword[rbp - 544]
        mov rdx, qword[rbp - 48]
        movdqu dqword[rdx + rax], xmm0
        mov rcx, qword[rbp - 528]
        mov qword[rdx + rax + 48], rcx
        movdqu dqword[rdx + rax + 32], xmm2
        movdqu dqword[rdx + rax + 16], xmm1
        mov rcx, qword[rbp - 88]
        inc ecx
        mov qword[rbp - 88], rcx
        mov dword[rdx + rax + 4], r13d
        jmp objtool_LBB26_771
objtool_LBB26_770:
        mov edi, r13d
        mov rsi, r12
        call debug_extent
        test eax, eax
        je objtool_LBB26_463
objtool_LBB26_771:
        inc r13d
        jmp objtool_LBB26_751
objtool_LBB26_772:
        mov byte[rbx + 2], r15b
        push 3
        pop rcx
objtool_LBB26_773:
        mov byte[rbx + rcx], al
        lea rax, [objtool_L_str_306]
        mov qword[rbp - 136], rax
        push 1
        pop rax
        mov qword[rbp - 48], rax
objtool_LBB26_774:
        mov r12d, dword[original_count]
        cmp qword[rbp - 48], r12
        jae objtool_LBB26_976
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 48]
        mov eax, dword[rax + 4*rcx]
        mov dword[rbp - 128], eax
        test eax, eax
        je objtool_LBB26_844
        mov rdi, qword[source_bytes]
        mov r15d, dword[coff_header]
        lea rax, [rdi + r15]
        imul ecx, dword[rbp - 48], 40
        mov rdx, 4294967296
        add ecx, edx
        add ecx, -40
        and ecx, -8
        cmp word[rcx + rax + 34], 0
        jne objtool_LBB26_639
        lea rdx, [rax + rcx]
        mov r13d, dword[rcx + rax + 36]
        mov esi, dword[input_size]
        mov qword[rbp - 120], rdx
        mov ecx, dword[rbp - 80]
        lea r8, [rbp - 312]
        lea r9, [rbp - 576]
        call relocation_table
        test eax, eax
        je objtool_LBB26_639
        mov rcx, qword[names]
        mov rax, qword[rbp - 48]
        mov qword[rbp - 104], rcx
        mov rbx, qword[rcx + 8*rax]
        mov rdi, rbx
        lea rsi, [objtool_L_str_276]
        call ends
        test eax, eax
        je objtool_LBB26_781
        mov rax, r13
        and eax, 128
        or eax, dword[rbp - 576]
        jne objtool_LBB26_639
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB26_639
objtool_LBB26_781:
        push 2
        pop rdi
        mov rsi, rbx
        call find_rule
        mov r12, rax
        push 3
        pop rdi
        mov rsi, rbx
        call find_rule
        mov r14, rax
        test rax, rax
        jne objtool_LBB26_784
        test r12, r12
        je objtool_LBB26_784
        cmp dword[r12 + 24], 0
        mov r14, r12
        mov eax, 0
        cmovs r14, rax
        jmp objtool_LBB26_785
objtool_LBB26_784:
        test r12, r12
        je objtool_LBB26_786
objtool_LBB26_785:
        mov rax, qword[r12 + 16]
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 104]
        mov qword[rdx + 8*rcx], rax
objtool_LBB26_786:
        add r15, qword[result_bytes]
        imul ebx, dword[rbp - 128], 40
        add ebx, -40
        add rbx, r15
        mov rdi, rbx
        mov rsi, qword[rbp - 120]
        push 40
        pop rdx
        call memcpy
        xor eax, eax
objtool_LBB26_787:
        cmp rax, 16
        je objtool_LBB26_789
        mov byte[rbx + rax + 20], 0
        inc rax
        jmp objtool_LBB26_787
objtool_LBB26_789:
        test r14, r14
        je objtool_LBB26_795
        mov eax, dword[r14 + 28]
        test al, al
        jns objtool_LBB26_792
        mov ecx, eax
        and ecx, 96
        jne objtool_LBB26_1046
objtool_LBB26_792:
        mov rcx, qword[sections]
        mov rdx, qword[rbp - 48]
        shl rdx, 6
        cmp qword[rcx + rdx + 32], 0
        je objtool_LBB26_794
        mov ecx, eax
        mov rdx, r13
        xor cl, dl
        js objtool_LBB26_1046
objtool_LBB26_794:
        mov rcx, r13
        and ecx, 234878751
        or ecx, eax
        mov r13, rcx
        mov dword[rbx + 36], ecx
objtool_LBB26_795:
        cmp byte[extract_symbol], 1
        jne objtool_LBB26_797
        and dword[rbx + 8], 0
        and dword[rbx + 16], 0
        mov rcx, r13
        mov byte[rbx + 36], cl
        mov byte[rbx + 37], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rbx + 38], al
        mov eax, ecx
        shr eax, 24
        and al, -2
        mov byte[rbx + 39], al
        mov al, 1
        jmp objtool_LBB26_807
objtool_LBB26_797:
        mov rax, r13
        test al, al
        js objtool_LBB26_806
        mov rax, qword[sections]
        mov r15, qword[rbp - 48]
        shl r15, 6
        mov r14, qword[rax + r15 + 32]
        test r14, r14
        je objtool_LBB26_806
        mov eax, dword[rbp - 80]
        mov rcx, qword[rbp - 120]
        cmp dword[rcx + 20], eax
        jb objtool_LBB26_639
        cmp dword[add_count], 0
        je objtool_LBB26_802
        mov rax, qword[coff_original]
        mov rcx, qword[rbp - 48]
        mov rdi, qword[rax + 8*rcx]
        lea rsi, [objtool_L_str_276]
        call ends
        test eax, eax
        jne objtool_LBB26_844
objtool_LBB26_802:
        mov edi, r14d
        call byte_size
        mov r14d, eax
        mov edi, eax
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_639
        mov dword[rbx + 16], r14d
        test r14d, r14d
        je objtool_LBB26_805
        mov dword[rbx + 20], eax
objtool_LBB26_805:
        mov edi, eax
        add rdi, qword[result_bytes]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rax + 8*rcx]
        mov rax, qword[sections]
        mov edx, dword[rax + r15 + 32]
        call copy_bytes
        mov al, byte[extract_symbol]
        jmp objtool_LBB26_807
objtool_LBB26_806:
        xor eax, eax
objtool_LBB26_807:
        mov dl, byte[all]
        mov r8d, eax
        or r8b, dl
        mov ecx, dword[rbp - 576]
        mov qword[rbp - 128], rcx
        test r8b, 1
        jne objtool_LBB26_809
        cmp dword[rbp - 128], 0
        jne objtool_LBB26_810
objtool_LBB26_809:
        mov rcx, r13
        mov esi, ecx
        shr esi, 16
        mov edi, ecx
        shr edi, 24
        and dil, -2
        mov byte[rbx + 36], cl
        mov byte[rbx + 37], ch
        mov byte[rbx + 38], sil
        mov byte[rbx + 39], dil
        cmp qword[rbp - 128], 0
        je objtool_LBB26_844
objtool_LBB26_810:
        cmp word[rbp - 64], 332
        sete sil
        not dl
        or al, sil
        or al, dl
        test al, 1
        je objtool_LBB26_844
        test r8b, 1
        je objtool_LBB26_814
        test r13b, r13b
        js objtool_LBB26_639
        mov rax, qword[source_bytes]
        mov qword[rbp - 104], rax
        mov r12d, dword[rbp - 312]
        mov al, 2
        jmp objtool_LBB26_818
objtool_LBB26_814:
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB26_1045
        mov rax, r13
        test al, al
        js objtool_LBB26_639
        shr r13d, 24
        and r13d, 1
        mov r15, r13
        mov rax, qword[rbp - 128]
        add r13d, eax
        imul rdi, r13, 10
        push 2
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_639
        mov r14d, eax
        mov edi, eax
        add rdi, qword[result_bytes]
        mov rax, qword[source_bytes]
        mov r12d, dword[rbp - 312]
        mov qword[rbp - 104], rax
        lea rsi, [rax + r12]
        imul eax, r15d, 10
        sub rsi, rax
        imul edx, r13d, 10
        call memcpy
        mov dword[rbx + 24], r14d
        mov rax, qword[rbp - 120]
        movzx eax, word[rax + 32]
        mov word[rbx + 32], ax
        mov al, 1
objtool_LBB26_818:
        add r12, qword[rbp - 104]
        mov rcx, qword[sections]
        mov rdx, qword[rbp - 48]
        shl rdx, 6
        add rcx, rdx
        add rcx, 32
        mov rdx, qword[required]
        imul rsi, qword[rbp - 128], 10
        xor edi, edi
objtool_LBB26_819:
        cmp rsi, rdi
        je objtool_LBB26_844
        mov r10d, edi
        and r10d, -2
        movzx r9d, word[r12 + r10 + 8]
        test r9d, r9d
        je objtool_LBB26_843
        mov r8d, dword[r12 + r10 + 4]
        cmp word[rbp - 64], 332
        je objtool_LBB26_825
        cmp r9w, 15
        jne objtool_LBB26_825
        test rdi, rdi
        je objtool_LBB26_639
        cmp word[r12 + r10 - 2], 14
        je objtool_LBB26_843
        jmp objtool_LBB26_639
objtool_LBB26_825:
        cmp word[rbp - 64], 332
        jne objtool_LBB26_831
        cmp r9d, 20
        ja objtool_LBB26_639
        mov r11d, 591366
        bt r11d, r9d
        jb objtool_LBB26_834
        mov r11d, 1185984
        bt r11d, r9d
        jae objtool_LBB26_836
        push 4
        jmp objtool_LBB26_830
objtool_LBB26_831:
        cmp r9w, 16
        ja objtool_LBB26_639
        push 8
        pop r11
        cmp r9d, 1
        je objtool_LBB26_837
        cmp r9d, 10
        jne objtool_LBB26_835
objtool_LBB26_834:
        push 2
objtool_LBB26_830:
        pop r11
        jmp objtool_LBB26_837
objtool_LBB26_835:
        xor r11d, r11d
        cmp r9d, 12
        setne r11b
        lea r11, [r11 + 2*r11]
        inc r11
        jmp objtool_LBB26_837
objtool_LBB26_836:
        mov r11d, 303104
        bt r11d, r9d
        push 1
        pop r11
        jae objtool_LBB26_639
objtool_LBB26_837:
        mov r10d, dword[r12 + r10]
        add r10, r11
        cmp r10, qword[rcx]
        ja objtool_LBB26_639
        cmp word[rbp - 64], 332
        jne objtool_LBB26_841
        cmp r9w, 20
        jne objtool_LBB26_841
        cmp r8d, -1
        je objtool_LBB26_843
objtool_LBB26_841:
        cmp r8d, dword[rbp - 56]
        jae objtool_LBB26_639
        mov byte[rdx + r8], al
objtool_LBB26_843:
        add rdi, 10
        jmp objtool_LBB26_819
objtool_LBB26_844:
        inc qword[rbp - 48]
        jmp objtool_LBB26_774
objtool_LBB26_845:
        mov rax, 4294967296
        mov ecx, dword[sec_count]
        mov qword[rbp - 80], rcx
        mov r15, qword[sections]
        mov rcx, qword[new_sections]
        mov qword[rbp - 64], rcx
        mov rcx, qword[new_index]
        mov qword[rbp - 112], rcx
        mov rcx, qword[result_bytes]
        mov qword[rbp - 144], rcx
        mov rcx, qword[payload]
        mov qword[rbp - 120], rcx
        add r15, 72
        dec eax
        mov qword[rbp - 128], rax
objtool_LBB26_846:
        mov rax, qword[rbp - 80]
        cmp qword[rbp - 56], rax
        jae objtool_LBB26_856
        test byte[r15], 2
        je objtool_LBB26_855
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 112]
        mov r12d, dword[rcx + 4*rax]
        shl r12, 6
        mov rax, qword[rbp - 64]
        cmp dword[rax + r12 + 4], 7
        jne objtool_LBB26_854
        mov rax, qword[rbp - 64]
        mov r13, qword[rax + r12 + 32]
        test r13, r13
        je objtool_LBB26_855
        mov rax, qword[rbp - 64]
        mov rdx, qword[rax + r12 + 16]
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 88]
        mov rcx, r13
        call mapped_span
        test rax, rax
        je objtool_LBB26_463
        mov rcx, qword[rbp - 64]
        mov rdi, qword[rcx + r12 + 24]
        mov rcx, rdi
        sub rcx, qword[rax + 8]
        add rcx, r13
        cmp rcx, qword[rax + 32]
        jbe objtool_LBB26_853
        mov qword[rax + 32], rcx
objtool_LBB26_853:
        add rdi, qword[rbp - 144]
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 120]
        mov rsi, qword[rcx + 8*rax]
        mov rdx, r13
        call memcpy
        jmp objtool_LBB26_855
objtool_LBB26_854:
        mov rax, qword[rbp - 64]
        add rax, r12
        add rax, 4
        mov dword[rax], 8
        mov rcx, qword[rax + 44]
        mov edx, ecx
        neg edx
        test rcx, rcx
        cmove edx, dword[rbp - 128]
        mov ecx, ebx
        and ecx, edx
        mov qword[rax + 20], rcx
objtool_LBB26_855:
        inc qword[rbp - 56]
        add r15, 64
        jmp objtool_LBB26_846
objtool_LBB26_856:
        inc r14
objtool_LBB26_857:
        dec r14
        je objtool_LBB26_975
        mov rsi, qword[rbp - 48]
        lea rbx, [rsi + 56]
        mov edi, dword[rsi + 4]
        call debug_extent
        mov qword[rbp - 48], rbx
        test eax, eax
        jne objtool_LBB26_857
        jmp objtool_LBB26_463
objtool_LBB26_859:
        mov rdi, qword[result_bytes]
        mov qword[rbp - 80], rdi
        mov rsi, r14
        mov r15, qword[rbp - 72]
        mov rdx, r15
        call memcpy
        mov dword[used], r15d
        call pe_edits
        test eax, eax
        sete al
        mov ecx, r12d
        not cl
        test cl, al
        jne objtool_LBB26_242
        test r12b, 1
        je objtool_LBB26_1477
        mov ecx, dword[rbx + 32]
        lea eax, [rcx - 1]
        mov qword[rbp - 152], rcx
        xor ecx, eax
        lea rdx, [objtool_L_str_302]
        mov qword[rbp - 48], rdx
        cmp ecx, eax
        jbe objtool_LBB26_13
        mov ecx, dword[rbx - 12]
        mov edx, dword[rbx - 8]
        test rdx, rdx
        sete al
        mov qword[rbp - 160], rcx
        test rcx, rcx
        setne cl
        mov qword[rbp - 176], rdx
        cmp edx, 3728270
        ja objtool_LBB26_13
        or al, cl
        je objtool_LBB26_13
        movzx eax, word[rbx - 4]
        mov rcx, qword[rbp - 64]
        mov edx, dword[rcx - 4]
        mov ecx, dword[rbx + 60]
        mov qword[rbp - 136], rcx
        mov qword[rbp - 112], rdx
        cmp edx, 7
        jb objtool_LBB26_867
        mov rcx, qword[rbp - 64]
        cmp dword[rcx + 48], 0
        jne objtool_LBB26_13
        mov rcx, qword[rbp - 64]
        cmp dword[rcx + 52], 0
        jne objtool_LBB26_13
objtool_LBB26_867:
        dec dword[rbp - 88]
        add eax, dword[rbp - 56]
        mov ecx, eax
        lea rax, [r14 + rcx]
        mov qword[rbp - 96], rax
        mov rax, qword[names]
        mov qword[rbp - 264], rax
        mov rax, qword[rbp - 80]
        mov qword[rbp - 584], rcx
        add rax, rcx
        mov qword[rbp - 128], rax
        mov rax, qword[coff_index]
        mov qword[rbp - 256], rax
        shl qword[rbp - 112], 3
        push 1
        pop rax
        mov dword[rbp - 120], eax
        mov rax, qword[rbp - 136]
        mov rcx, rax
        mov qword[rbp - 272], rax
        mov qword[rbp - 192], rax
        mov dword[rbp - 248], 0
        mov dword[rbp - 224], 0
        mov dword[rbp - 216], 0
        mov dword[rbp - 208], 0
        mov dword[rbp - 168], 0
objtool_LBB26_868:
        mov eax, dword[rbp - 120]
        cmp eax, dword[rbp - 88]
        ja objtool_LBB26_1047
        imul eax, dword[rbp - 120], 40
        add eax, -40
        mov rdx, qword[rbp - 96]
        mov ecx, dword[rdx + rax + 8]
        mov r15d, dword[rdx + rax + 16]
        test ecx, ecx
        mov r12d, r15d
        cmovne r12d, ecx
        cmp dword[rdx + rax + 24], 0
        jne objtool_LBB26_1047
        mov rcx, qword[rbp - 96]
        add rcx, rax
        mov qword[rbp - 184], rcx
        cmp dword[rcx + 28], 0
        jne objtool_LBB26_1047
        mov rcx, qword[rbp - 184]
        cmp dword[rcx + 32], 0
        jne objtool_LBB26_1047
        mov rcx, qword[rbp - 96]
        mov ecx, dword[rcx + rax + 12]
        mov qword[rbp - 144], rcx
        add r12, rcx
        mov rcx, r12
        shr rcx, 32
        jne objtool_LBB26_1047
        mov rcx, qword[rbp - 96]
        mov edx, dword[rcx + rax + 20]
        mov qword[rbp - 104], rdx
        mov eax, dword[rcx + rax + 36]
        mov dword[rbp - 200], eax
        mov rax, qword[rbp - 184]
        mov al, byte[rax]
        mov byte[rbp - 280], al
        cmp al, 47
        jne objtool_LBB26_875
        cmp dword[rbp - 160], 0
        je objtool_LBB26_1047
objtool_LBB26_875:
        test r15, r15
        je objtool_LBB26_880
        mov rax, qword[rbp - 104]
        cmp eax, dword[rbp - 136]
        jb objtool_LBB26_1047
        mov rax, qword[rbp - 104]
        cmp dword[rbp - 72], eax
        jb objtool_LBB26_1047
        mov rax, qword[rbp - 72]
        sub rax, qword[rbp - 104]
        cmp rax, r15
        jb objtool_LBB26_1047
        mov rax, qword[rbp - 104]
        add eax, r15d
        mov qword[rbp - 136], rax
objtool_LBB26_880:
        mov rax, qword[rbp - 192]
        cmp r12, rax
        cmova rax, r12
        mov qword[rbp - 192], rax
        mov eax, dword[rbp - 200]
        shl eax, 25
        sar eax, 31
        and eax, r15d
        mov dword[rbp - 232], eax
        add dword[rbp - 216], eax
        mov ecx, dword[rbp - 120]
        mov rax, qword[rbp - 264]
        mov qword[rbp - 288], rcx
        mov rdi, qword[rax + 8*rcx]
        mov qword[rbp - 240], rdi
        call selected
        test eax, eax
        je objtool_LBB26_882
        mov rdi, qword[rbp - 240]
        lea rsi, [objtool_L_str_129]
        call same
        test eax, eax
        je objtool_LBB26_898
objtool_LBB26_882:
        test dword[rbp - 200], -1610612576
        jne objtool_LBB26_1047
        mov eax, dword[rbx + 16]
        test rax, rax
        je objtool_LBB26_886
        cmp eax, dword[rbp - 144]
        jb objtool_LBB26_886
        cmp r12, rax
        ja objtool_LBB26_1047
objtool_LBB26_886:
        xor eax, eax
objtool_LBB26_887:
        cmp qword[rbp - 112], rax
        je objtool_LBB26_892
        mov edx, eax
        and edx, -8
        mov rsi, qword[rbp - 64]
        mov ecx, dword[rsi + rdx]
        mov edx, dword[rsi + rdx + 4]
        mov esi, ecx
        or esi, edx
        je objtool_LBB26_891
        cmp r12, rcx
        jbe objtool_LBB26_891
        test edx, edx
        push 1
        pop rsi
        cmove edx, esi
        add rdx, rcx
        cmp rdx, qword[rbp - 144]
        ja objtool_LBB26_1047
objtool_LBB26_891:
        add rax, 8
        jmp objtool_LBB26_887
objtool_LBB26_892:
        test r15, r15
        je objtool_LBB26_897
        mov rax, qword[rbp - 104]
        add rax, qword[rbp - 80]
        xor ecx, ecx
objtool_LBB26_894:
        cmp r15, rcx
        je objtool_LBB26_896
        mov byte[rax + rcx], 0
        inc rcx
        jmp objtool_LBB26_894
objtool_LBB26_896:
        mov eax, dword[rbp - 168]
        test eax, eax
        mov rcx, qword[rbp - 104]
        cmovne ecx, eax
        mov eax, ecx
        mov dword[rbp - 168], ecx
objtool_LBB26_897:
        mov eax, dword[rbp - 232]
        add dword[rbp - 224], eax
        jmp objtool_LBB26_899
objtool_LBB26_898:
        test r15, r15
        mov eax, dword[rbp - 168]
        mov ecx, 0
        cmovne eax, ecx
        mov dword[rbp - 168], eax
        cmp byte[rbp - 280], 47
        mov eax, dword[rbp - 248]
        push 1
        pop rcx
        cmove eax, ecx
        mov dword[rbp - 248], eax
        mov rax, qword[rbp - 272]
        cmp r12, rax
        cmova rax, r12
        mov qword[rbp - 272], rax
        mov r15d, dword[rbp - 208]
        imul edi, r15d, 40
        add rdi, qword[rbp - 128]
        mov rsi, qword[rbp - 184]
        push 40
        pop rdx
        call memcpy
        inc r15d
        mov dword[rbp - 208], r15d
        mov rax, qword[rbp - 256]
        mov rcx, qword[rbp - 288]
        mov dword[rax + 4*rcx], r15d
objtool_LBB26_899:
        inc dword[rbp - 120]
        jmp objtool_LBB26_868
objtool_LBB26_900:
        mov rax, qword[rbp - 96]
        dec eax
        mov rcx, qword[rbp - 112]
        cmp byte[rcx + rax], 0
        jne objtool_LBB26_639
        jmp objtool_LBB26_697
objtool_LBB26_901:
        mov dword[rbp - 112], 0
objtool_LBB26_902:
        add rcx, r15
        add rcx, 32
        push 1
        pop rdx
        mov rsi, qword[coff_index]
        mov rdi, 4294967296
        mov ebx, eax
objtool_LBB26_903:
        cmp rdx, rax
        jae objtool_LBB26_907
        mov r8d, edi
        and r8d, -8
        cmp word[rcx + r8], 0
        je objtool_LBB26_906
        mov dword[rsi + 4*rdx], ebx
        inc ebx
objtool_LBB26_906:
        inc rdx
        add rdi, 40
        jmp objtool_LBB26_903
objtool_LBB26_907:
        lea r12d, [rbx + 3]
        cmp r12d, 65279
        ja objtool_LBB26_414
        imul edi, r12d, 40
        add edi, 52
        push 1
        pop rsi
        mov qword[rbp - 144], rsi
        call reserve
        test eax, eax
        js objtool_LBB26_414
        lea eax, [rbx + 1]
        mov dword[rbp - 216], eax
        lea eax, [rbx + 2]
        mov dword[rbp - 192], eax
        mov r13, qword[result_bytes]
        mov eax, dword[used]
        mov qword[rbp - 72], rax
        xor eax, eax
objtool_LBB26_910:
        cmp qword[rbp - 72], rax
        je objtool_LBB26_1000
        mov byte[r13 + rax], 0
        inc rax
        jmp objtool_LBB26_910
objtool_LBB26_912:
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 128]
        mov ebx, dword[rax + 4*rcx]
objtool_LBB26_913:
        mov eax, dword[strtab]
        mov rcx, qword[rbp - 56]
        mov edx, dword[rcx + 4*rax]
        mov rax, qword[sym_index]
        mov qword[rbp - 48], rax
        and dword[rax], 0
        xor eax, eax
        mov rcx, qword[new_symbols]
objtool_LBB26_914:
        cmp rax, 24
        je objtool_LBB26_916
        mov byte[rcx + rax], 0
        inc rax
        jmp objtool_LBB26_914
objtool_LBB26_916:
        mov eax, dword[used]
        shl rdx, 6
        mov rcx, qword[rbp - 88]
        mov qword[rbp - 120], rdx
        mov qword[rcx + rdx + 24], rax
        lea rdi, [objtool_L_str_268]
        call add_string
        test eax, eax
        js objtool_LBB26_463
        mov eax, ebx
        mov qword[rbp - 104], rax
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 120]
        add rax, rcx
        add rax, 24
        mov qword[rbp - 96], rax
        push 1
        pop rax
        mov dword[rbp - 56], eax
        mov dword[rbp - 112], eax
objtool_LBB26_918:
        mov r13d, dword[symcount]
        cmp dword[rbp - 56], r13d
        jae objtool_LBB26_1021
        lea rdi, [rbp - 576]
        mov ebx, dword[rbp - 56]
        mov esi, ebx
        call object_symbol
        mov edi, ebx
        call symbol_name
        mov r12, rax
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB26_463
        mov r13, rax
        movzx ecx, byte[rbp - 572]
        cmp ecx, 16
        setb al
        mov dword[rbp - 48], ecx
        and cl, 15
        mov byte[rbp - 80], cl
        mov byte[rbp - 128], 1
        cmp byte[all], 0
        jne objtool_LBB26_934
        and al, byte[locals]
        jne objtool_LBB26_934
        cmp byte[unused], 1
        jne objtool_LBB26_925
        cmp byte[rbp - 48], 16
        jb objtool_LBB26_934
        cmp word[rbp - 570], 0
        jne objtool_LBB26_929
        jmp objtool_LBB26_934
objtool_LBB26_925:
        cmp byte[rbp - 48], 15
        ja objtool_LBB26_929
        test byte[temporary], 1
        je objtool_LBB26_929
        mov rdi, r13
        lea rsi, [objtool_L_str_310]
        call starts
        test eax, eax
        jne objtool_LBB26_934
        mov rdi, r13
        lea rsi, [objtool_L_str_320]
        call starts
        test eax, eax
        jne objtool_LBB26_934
objtool_LBB26_929:
        cmp byte[debug], 1
        jne objtool_LBB26_933
        cmp byte[rbp - 80], 4
        je objtool_LBB26_934
        cmp byte[rbp - 48], 15
        ja objtool_LBB26_933
        mov rdi, r13
        lea rsi, [objtool_L_str_321]
        call starts
        test eax, eax
        jne objtool_LBB26_934
objtool_LBB26_933:
        push 11
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        setne byte[rbp - 128]
objtool_LBB26_934:
        mov rax, qword[required]
        mov ecx, dword[rbp - 56]
        mov qword[rbp - 64], rcx
        mov bl, byte[rax + rcx]
        test bl, bl
        sete r14b
        push 4
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        setne r15b
        je objtool_LBB26_936
        test bl, bl
        jne objtool_LBB26_463
objtool_LBB26_936:
        cmp byte[keep_files], 1
        jne objtool_LBB26_938
        cmp byte[rbp - 80], 4
        je objtool_LBB26_939
objtool_LBB26_938:
        push 5
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        je objtool_LBB26_961
objtool_LBB26_939:
        xor ebx, ebx
objtool_LBB26_940:
        mov edi, dword[rbp - 56]
        call symbol_section
        test eax, eax
        je objtool_LBB26_942
        mov rcx, qword[new_index]
        mov eax, eax
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB26_944
objtool_LBB26_942:
        test ebx, ebx
        jne objtool_LBB26_944
        mov rdi, r12
        call reserve_name
        mov bl, 1
        test eax, eax
        jne objtool_LBB26_946
        jmp objtool_LBB26_463
objtool_LBB26_944:
        mov rax, qword[required]
        mov rcx, qword[rbp - 64]
        cmp byte[rax + rcx], 0
        jne objtool_LBB26_463
        xor ebx, ebx
objtool_LBB26_946:
        mov eax, dword[add_count]
        mov qword[rbp - 144], rax
        imul r14, rax, 56
        xor r15d, r15d
objtool_LBB26_947:
        cmp r14, r15
        je objtool_LBB26_954
        test bl, bl
        je objtool_LBB26_950
        lea rax, [additions]
        mov rsi, qword[r15 + rax]
        mov rdi, r13
        call same
        test eax, eax
        jne objtool_LBB26_973
objtool_LBB26_950:
        lea rax, [additions]
        cmp dword[r15 + rax + 40], 0
        jne objtool_LBB26_953
        lea rax, [additions]
        mov rsi, qword[r15 + rax + 16]
        mov rdi, r12
        call same
        test eax, eax
        je objtool_LBB26_953
        lea rax, [additions]
        mov ecx, dword[rbp - 56]
        mov dword[r15 + rax + 40], ecx
objtool_LBB26_953:
        add r15, 56
        jmp objtool_LBB26_947
objtool_LBB26_954:
        xor r12d, r12d
        test bl, bl
        je objtool_LBB26_972
        mov eax, dword[rbp - 48]
        mov ebx, eax
        shr ebx, 4
        movzx eax, word[rbp - 570]
        test ax, ax
        je objtool_LBB26_970
        cmp ax, -14
        je objtool_LBB26_970
        mov eax, dword[rbp - 48]
        and eax, 15
        cmp eax, 4
        je objtool_LBB26_970
        cmp eax, 3
        je objtool_LBB26_970
        cmp byte[rbp - 48], 15
        ja objtool_LBB26_962
        push 8
        pop rdi
        mov rsi, r13
        call find_rule
        xor r12d, r12d
        test rax, rax
        setne r12b
        jmp objtool_LBB26_971
objtool_LBB26_961:
        and r14b, byte[rbp - 128]
        or r15b, r14b
        movzx ebx, r15b
        jmp objtool_LBB26_940
objtool_LBB26_962:
        lea eax, [rbx - 1]
        cmp eax, 1
        ja objtool_LBB26_970
        mov r14b, byte[rbp - 571]
        push 7
        pop rdi
        mov rsi, r13
        call find_rule
        xor r12d, r12d
        test rax, rax
        jne objtool_LBB26_971
        cmp byte[keep_global], 1
        jne objtool_LBB26_966
        push 9
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        je objtool_LBB26_971
objtool_LBB26_966:
        cmp byte[localize_hidden], 1
        jne objtool_LBB26_968
        and r14b, 3
        dec r14b
        cmp r14b, 2
        jb objtool_LBB26_971
objtool_LBB26_968:
        cmp byte[weaken_all], 0
        push 2
        pop r12
        jne objtool_LBB26_971
        push 10
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        jne objtool_LBB26_971
objtool_LBB26_970:
        mov r12d, ebx
objtool_LBB26_971:
        inc r12d
objtool_LBB26_972:
        mov rcx, qword[sym_index]
        mov rax, qword[rbp - 64]
        mov qword[rbp - 48], rcx
        mov dword[rcx + 4*rax], r12d
        xor eax, eax
        cmp r12d, 1
        sete al
        add dword[rbp - 112], eax
        inc dword[rbp - 56]
        jmp objtool_LBB26_918
objtool_LBB26_973:
        lea rax, [objtool_L_str_313]
objtool_LBB26_974:
        mov qword[add_error], rax
        jmp objtool_LBB26_463
objtool_LBB26_975:
        mov eax, dword[linked_image]
        jmp objtool_LBB26_713
objtool_LBB26_976:
        xor ebx, ebx
        mov rax, qword[rbp - 72]
        cmp rax, 20
        setne bl
        shl ebx, 16
        add ebx, -2
        lea ecx, [rax - 1]
        mov qword[rbp - 128], rcx
        mov rcx, qword[required]
        mov rdx, qword[sym_index]
        add eax, -2
        mov qword[rbp - 120], rax
        mov al, byte[all]
        mov byte[rbp - 104], al
        mov qword[rbp - 136], rdx
        lea rax, [rdx + 4]
        mov qword[rbp - 80], rcx
        inc rcx
        xor edx, edx
objtool_LBB26_977:
        mov rsi, qword[rbp - 56]
        mov r9d, esi
        sub r9d, edx
        jbe objtool_LBB26_1053
        mov esi, edx
        mov rdi, qword[rbp - 72]
        imul esi, edi
        add rsi, qword[rbp - 144]
        cmp rdi, 20
        jne objtool_LBB26_980
        mov r8d, dword[rsi + 12]
        jmp objtool_LBB26_981
objtool_LBB26_980:
        movzx r8d, word[rsi + 12]
objtool_LBB26_981:
        mov rdi, qword[rbp - 128]
        movzx edi, byte[rsi + rdi]
        cmp r9d, edi
        jbe objtool_LBB26_639
        cmp r8d, r12d
        jb objtool_LBB26_984
        cmp r8d, ebx
        jb objtool_LBB26_639
objtool_LBB26_984:
        mov r9d, edx
        mov r10, qword[rbp - 80]
        cmp byte[r10 + r9], 2
        jne objtool_LBB26_986
        mov r10, qword[rbp - 80]
        mov byte[r10 + r9], 0
objtool_LBB26_986:
        lea r10, [rax + 4*r9]
        add r9, rcx
        mov r11d, edi
        xor r14d, r14d
objtool_LBB26_987:
        cmp r11, r14
        je objtool_LBB26_990
        cmp byte[r9 + r14], 0
        jne objtool_LBB26_639
        mov dword[r10 + 4*r14], -2
        inc r14
        jmp objtool_LBB26_987
objtool_LBB26_990:
        mov r9, qword[rbp - 120]
        cmp byte[rsi + r9], 105
        jne objtool_LBB26_999
        test r8d, r8d
        jne objtool_LBB26_999
        cmp dword[rsi + 8], 0
        jne objtool_LBB26_999
        cmp edi, 1
        jne objtool_LBB26_639
        mov r8, qword[rbp - 72]
        mov r8d, dword[rsi + r8]
        cmp r8d, dword[rbp - 56]
        jae objtool_LBB26_639
        cmp r8d, edx
        je objtool_LBB26_639
        mov r9, qword[rbp - 72]
        mov esi, dword[rsi + r9 + 4]
        add esi, -5
        cmp esi, -4
        jb objtool_LBB26_639
        test byte[rbp - 104], 1
        jne objtool_LBB26_999
        mov rsi, qword[rbp - 80]
        mov byte[rsi + r8], 1
objtool_LBB26_999:
        add edx, edi
        inc edx
        jmp objtool_LBB26_977
objtool_LBB26_1000:
        lea rsi, [objtool_L_str_273]
        push 7
        pop rdx
        mov rdi, r13
        call memcpy
        mov rax, 4295163905
        mov qword[r13 + 16], rax
        mov word[r13 + 40], 52
        mov dword[r13 + 32], 52
        mov word[r13 + 46], 40
        mov word[r13 + 48], r12w
        mov eax, dword[rbp - 192]
        mov word[r13 + 50], ax
        lea rdi, [objtool_L_str_268]
        call add_string
        test eax, eax
        js objtool_LBB26_414
        lea rax, [r13 + 52]
        mov qword[rbp - 168], rax
        mov eax, dword[original_count]
        mov qword[rbp - 176], rax
        mov eax, dword[coff_header]
        add rax, qword[source_bytes]
        mov qword[rbp - 96], rax
        mov rax, qword[names]
        mov qword[rbp - 160], rax
        mov rax, qword[sections]
        mov rcx, qword[coff_index]
        mov qword[rbp - 200], rcx
        add rax, 112
        mov qword[rbp - 136], rax
        sub r13, -128
        push 1
        pop rax
        mov dword[rbp - 208], eax
        mov rax, 4294967296
        mov qword[rbp - 152], rax
objtool_LBB26_1002:
        mov rax, qword[rbp - 176]
        cmp qword[rbp - 144], rax
        jae objtool_LBB26_1064
        mov rax, qword[rbp - 144]
        mov rcx, qword[rbp - 160]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 104], rax
        cmp byte[rax], 0
        je objtool_LBB26_414
        mov rax, qword[rbp - 136]
        cmp qword[rax - 32], 0
        jne objtool_LBB26_414
        mov rax, qword[rbp - 152]
        and eax, -8
        mov rcx, qword[rbp - 96]
        cmp dword[rcx + rax + 8], 0
        jne objtool_LBB26_414
        mov rcx, qword[rbp - 96]
        cmp dword[rcx + rax + 28], 0
        jne objtool_LBB26_414
        mov rcx, qword[rbp - 96]
        cmp word[rcx + rax + 34], 0
        jne objtool_LBB26_414
        mov rcx, qword[rbp - 96]
        mov r12d, dword[rcx + rax + 36]
        mov ecx, r12d
        and ecx, 504364831
        jne objtool_LBB26_414
        mov ecx, r12d
        and ecx, 15728640
        cmp ecx, 15728640
        je objtool_LBB26_414
        mov ecx, r12d
        and ecx, 224
        je objtool_LBB26_414
        test r12b, r12b
        jns objtool_LBB26_1013
        mov rcx, qword[rbp - 96]
        cmp dword[rcx + rax + 20], 0
        jne objtool_LBB26_414
objtool_LBB26_1013:
        mov rdi, qword[rbp - 104]
        lea rsi, [objtool_L_str_282]
        call starts
        test eax, eax
        jne objtool_LBB26_414
        mov rdi, qword[rbp - 104]
        lea rsi, [objtool_L_str_278]
        call starts
        test eax, eax
        jne objtool_LBB26_414
        mov rdi, qword[rbp - 104]
        lea rsi, [objtool_L_str_277]
        call starts
        test eax, eax
        jne objtool_LBB26_414
        mov rdi, qword[rbp - 104]
        call add_string
        test eax, eax
        js objtool_LBB26_414
        sub eax, dword[rbp - 72]
        test r12b, r12b
        push 8
        pop rcx
        push 1
        pop rdx
        cmovns ecx, edx
        mov edx, r12d
        shr edx, 31
        xor esi, esi
        test r12d, 536870944
        setne sil
        lea edx, [rdx + 4*rsi + 2]
        mov rdi, qword[rbp - 136]
        mov esi, dword[rdi - 16]
        mov edi, dword[rdi]
        mov dword[r13 - 36], eax
        mov dword[r13 - 32], ecx
        mov dword[r13 - 28], edx
        and qword[r13 - 24], 0
        mov dword[r13 - 16], esi
        and qword[r13 - 12], 0
        mov dword[r13 - 4], edi
        and dword[r13], 0
        mov rax, qword[rbp - 144]
        mov rcx, qword[rbp - 200]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB26_1020
        mov rax, qword[rbp - 144]
        mov rcx, qword[rbp - 160]
        mov rsi, qword[rcx + 8*rax]
        lea rdi, [objtool_L_str_283]
        call add_prefixed
        test eax, eax
        js objtool_LBB26_414
        mov rsi, qword[rbp - 144]
        mov rcx, qword[rbp - 200]
        mov ecx, dword[rcx + 4*rsi]
        imul rcx, rcx, 40
        sub eax, dword[rbp - 72]
        mov rdx, qword[rbp - 168]
        mov dword[rdx + rcx], eax
        movdqa xmm0, dqword[objtool_LCPI26_2]
        movdqu dqword[rdx + rcx + 4], xmm0
        and dword[rdx + rcx + 20], 0
        mov dword[rdx + rcx + 24], ebx
        mov dword[rdx + rcx + 28], esi
        mov rax, 34359738372
        mov qword[rdx + rcx + 32], rax
objtool_LBB26_1020:
        inc qword[rbp - 144]
        add qword[rbp - 136], 64
        add r13, 40
        add qword[rbp - 152], 40
        jmp objtool_LBB26_1002
objtool_LBB26_1021:
        mov eax, dword[rbp - 144]
        imul rax, rax, 56
        xor ecx, ecx
objtool_LBB26_1022:
        cmp rax, rcx
        je objtool_LBB26_1025
        lea rdx, [additions]
        cmp dword[rcx + rdx + 40], 0
        je objtool_LBB26_1044
        lea rdx, [additions]
        cmp dword[rcx + rdx + 32], 16
        adc dword[rbp - 112], 0
        add rcx, 56
        jmp objtool_LBB26_1022
objtool_LBB26_1025:
        xor eax, eax
        mov qword[rbp - 80], rax
        push 1
        pop rax
        mov dword[rbp - 56], eax
        mov r15d, dword[rbp - 112]
        mov r14d, eax
objtool_LBB26_1026:
        cmp dword[rbp - 56], r13d
        ja objtool_LBB26_1083
        mov eax, dword[add_count]
        mov rbx, qword[new_symbols]
        imul rax, rax, 56
        mov qword[rbp - 64], rax
        xor r12d, r12d
objtool_LBB26_1028:
        cmp qword[rbp - 64], r12
        je objtool_LBB26_1033
        lea rax, [additions]
        mov ecx, dword[rbp - 56]
        cmp dword[r12 + rax + 40], ecx
        jne objtool_LBB26_1032
        lea rax, [additions]
        mov rdi, qword[r12 + rax]
        call add_string
        test eax, eax
        js objtool_LBB26_463
        lea r10, [additions]
        mov esi, dword[r12 + r10 + 32]
        cmp esi, 16
        mov ecx, r15d
        sbb ecx, -1
        cmp esi, 16
        mov edx, r14d
        adc edx, 0
        cmp esi, 16
        mov edi, dword[r12 + r10 + 36]
        cmovae r14d, r15d
        cmp edi, 65280
        mov r8d, 65535
        cmovae edi, r8d
        mov r8, qword[rbp - 80]
        push 1
        pop r9
        cmovae r8d, r9d
        mov qword[rbp - 80], r8
        mov dword[r12 + r10 + 44], r14d
        imul r8, r14, 24
        mov r9, qword[rbp - 96]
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
        mov r15d, ecx
        mov r14d, edx
objtool_LBB26_1032:
        add r12, 56
        jmp objtool_LBB26_1028
objtool_LBB26_1033:
        cmp dword[rbp - 56], r13d
        je objtool_LBB26_1043
        mov ecx, dword[rbp - 56]
        mov rax, qword[rbp - 48]
        mov qword[rbp - 64], rcx
        cmp dword[rax + 4*rcx], 0
        je objtool_LBB26_1043
        lea rdi, [rbp - 576]
        mov r12d, dword[rbp - 56]
        mov esi, r12d
        call object_symbol
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 64]
        mov ebx, dword[rax + 4*rcx]
        dec ebx
        mov al, byte[rbp - 572]
        and al, 15
        mov ecx, ebx
        shl cl, 4
        or cl, al
        mov byte[rbp - 572], cl
        mov edi, r12d
        call symbol_section
        test eax, eax
        je objtool_LBB26_1037
        mov rcx, qword[new_index]
        mov eax, eax
        mov eax, dword[rcx + 4*rax]
        cmp eax, 65280
        mov ecx, 65535
        cmovae eax, ecx
        mov rcx, qword[rbp - 80]
        push 1
        pop rdx
        cmovae ecx, edx
        mov qword[rbp - 80], rcx
        mov word[rbp - 570], ax
objtool_LBB26_1037:
        mov edi, dword[rbp - 56]
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB26_463
        mov r13d, dword[symcount]
        cmp byte[rax], 0
        je objtool_LBB26_1040
        mov rdi, rax
        call add_string
        jmp objtool_LBB26_1041
objtool_LBB26_1040:
        mov rax, qword[rbp - 96]
        mov eax, dword[rax]
objtool_LBB26_1041:
        test eax, eax
        js objtool_LBB26_463
        mov rcx, qword[rbp - 96]
        sub eax, dword[rcx]
        mov dword[rbp - 576], eax
        xor eax, eax
        xor ecx, ecx
        test ebx, ebx
        sete al
        mov edx, r14d
        cmovne edx, r15d
        setne cl
        add r15d, ecx
        add eax, r14d
        mov rcx, qword[new_symbols]
        imul rsi, rdx, 24
        mov rdi, qword[rbp - 560]
        mov qword[rcx + rsi + 16], rdi
        movdqu xmm0, dqword[rbp - 576]
        movdqu dqword[rcx + rsi], xmm0
        mov rcx, qword[sym_index]
        mov qword[rbp - 48], rcx
        mov rsi, qword[rbp - 64]
        mov dword[rcx + 4*rsi], edx
        mov r14d, eax
objtool_LBB26_1043:
        inc dword[rbp - 56]
        jmp objtool_LBB26_1026
objtool_LBB26_1044:
        lea rax, [objtool_L_str_311]
        jmp objtool_LBB26_974
objtool_LBB26_1045:
        lea rax, [objtool_L_str_307]
        mov qword[rbp - 136], rax
objtool_LBB26_1046:
        mov rax, qword[rbp - 136]
objtool_LBB26_1448:
        mov qword[transform_error], rax
        jmp objtool_LBB26_639
objtool_LBB26_1047:
        mov rcx, qword[rbp - 160]
        test rcx, rcx
        setne al
        cmp ecx, dword[rbp - 136]
        setb cl
        mov edx, dword[rbp - 120]
        cmp edx, dword[rbp - 88]
        jbe objtool_LBB26_13
        cmp dword[rbp - 208], 0
        je objtool_LBB26_13
        and al, cl
        jne objtool_LBB26_13
        mov ecx, dword[rbp - 208]
        imul eax, ecx, 40
        add qword[rbp - 128], rax
        mov eax, dword[rbp - 88]
        sub eax, ecx
        imul eax, eax, 40
        xor ecx, ecx
        mov rdx, qword[rbp - 128]
objtool_LBB26_1051:
        cmp rax, rcx
        je objtool_LBB26_1071
        mov byte[rdx + rcx], 0
        inc rcx
        jmp objtool_LBB26_1051
objtool_LBB26_1053:
        mov eax, dword[add_count]
        mov qword[rbp - 200], rax
        imul rax, rax, 56
        mov qword[rbp - 48], rax
        xor r15d, r15d
objtool_LBB26_1054:
        cmp r15, qword[rbp - 200]
        je objtool_LBB26_1353
        imul rax, r15, 56
        lea rcx, [additions]
        or dword[rax + rcx + 40], -1
        mov r14, qword[rax + rcx]
        mov rdi, r14
        lea rsi, [objtool_L_str_308]
        call starts
        test eax, eax
        je objtool_LBB26_1061
        add r14, 6
        xor r13d, r13d
objtool_LBB26_1057:
        cmp qword[rbp - 48], r13
        je objtool_LBB26_1061
        lea rax, [additions]
        mov eax, dword[r13 + rax + 32]
        and eax, -16
        cmp eax, 32
        jne objtool_LBB26_1060
        lea rax, [additions]
        mov rsi, qword[r13 + rax]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB26_1062
objtool_LBB26_1060:
        add r13, 56
        jmp objtool_LBB26_1057
objtool_LBB26_1061:
        inc r15
        jmp objtool_LBB26_1054
objtool_LBB26_1062:
        lea rax, [objtool_L_str_309]
objtool_LBB26_1063:
        mov qword[add_error], rax
        jmp objtool_LBB26_639
objtool_LBB26_1064:
        lea rdi, [objtool_L_str_265]
        call add_string
        mov r13d, eax
        lea rdi, [objtool_L_str_266]
        call add_string
        mov r12d, eax
        lea rdi, [objtool_L_str_267]
        call add_string
        test r13d, r13d
        js objtool_LBB26_414
        test r12d, r12d
        js objtool_LBB26_414
        test eax, eax
        js objtool_LBB26_414
        mov ecx, dword[rbp - 192]
        imul rcx, rcx, 40
        mov rdi, qword[rbp - 72]
        sub eax, edi
        mov edx, dword[used]
        mov rsi, qword[rbp - 168]
        mov dword[rsi + rcx], eax
        mov qword[rsi + rcx + 4], 3
        and dword[rsi + rcx + 12], 0
        sub edx, edi
        mov dword[rsi + rcx + 16], edi
        mov dword[rsi + rcx + 20], edx
        movaps xmm0, dqword[objtool_LCPI26_0]
        movups dqword[rsi + rcx + 24], xmm0
        mov rdi, qword[rbp - 56]
        shl rdi, 4
        add rdi, 16
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_414
        mov ecx, ebx
        imul rcx, rcx, 40
        mov rsi, qword[rbp - 72]
        sub r13d, esi
        mov rdi, qword[rbp - 168]
        mov dword[rdi + rcx], r13d
        mov qword[rdi + rcx + 4], 2
        and dword[rdi + rcx + 12], 0
        mov dword[rdi + rcx + 16], eax
        and dword[rdi + rcx + 20], 0
        mov r8d, dword[rbp - 216]
        mov dword[rdi + rcx + 24], r8d
        mov rdx, 17179869185
        mov qword[rdi + rcx + 28], rdx
        mov dword[rdi + rcx + 36], 16
        mov edx, r8d
        imul rdx, rdx, 40
        sub r12d, esi
        mov esi, dword[used]
        mov dword[rdi + rdx], r12d
        mov qword[rdi + rdx + 4], 3
        and dword[rdi + rdx + 12], 0
        add rcx, rdi
        mov qword[rbp - 272], rcx
        lea rcx, [rdi + rdx]
        mov qword[rbp - 264], rcx
        mov dword[rdi + rdx + 16], esi
        movdqa xmm0, dqword[objtool_LCPI26_1]
        movdqu dqword[rdi + rdx + 20], xmm0
        and dword[rdi + rdx + 36], 0
        mov rcx, qword[result_bytes]
        mov eax, eax
        lea rdx, [rcx + rax]
        mov qword[rbp - 240], rdx
        pxor xmm0, xmm0
        movdqu dqword[rcx + rax], xmm0
        mov rax, qword[sym_index]
        mov qword[rbp - 72], rax
        mov rax, qword[rbp - 56]
        lea rax, [4*rax]
        xor ecx, ecx
        mov rdx, qword[rbp - 72]
objtool_LBB26_1069:
        cmp rax, rcx
        je objtool_LBB26_1316
        mov byte[rdx + rcx], 0
        inc rcx
        jmp objtool_LBB26_1069
objtool_LBB26_1071:
        mov rdx, qword[rbp - 56]
        mov rsi, qword[rbp - 80]
        mov eax, dword[rbp - 208]
        mov word[rsi + rdx - 18], ax
        movzx eax, word[rbx - 2]
        mov cl, byte[all]
        or cl, byte[unused]
        movzx ecx, cl
        and ecx, 1
        shl ecx, 3
        or eax, 516
        or ecx, eax
        mov byte[rsi + rdx - 2], cl
        mov byte[rsi + rdx - 1], ah
        mov eax, dword[rbp - 216]
        cmp eax, dword[rbx + 8]
        jne objtool_LBB26_1073
        mov edx, dword[rbp - 216]
        sub edx, dword[rbp - 224]
        mov rcx, qword[rbp - 80]
        mov rax, qword[rbp - 56]
        mov dword[rcx + rax + 8], edx
objtool_LBB26_1073:
        mov rax, qword[rbp - 152]
        mov rcx, qword[rbp - 192]
        add rcx, rax
        dec rcx
        neg rax
        and rcx, rax
        mov edx, dword[rbx + 56]
        cmp rcx, rdx
        jne objtool_LBB26_1075
        mov rcx, qword[rbp - 152]
        mov rdx, qword[rbp - 272]
        add ecx, edx
        dec ecx
        and eax, ecx
        mov rdx, qword[rbp - 80]
        mov rcx, qword[rbp - 56]
        mov dword[rdx + rcx + 56], eax
objtool_LBB26_1075:
        mov rax, qword[rbp - 136]
        mov ecx, eax
        mov rax, qword[rbp - 160]
        test rax, rax
        cmovne ecx, eax
        mov qword[rbp - 112], rcx
        je objtool_LBB26_1285
        mov rax, qword[rbp - 72]
        cmp eax, dword[rbp - 160]
        jb objtool_LBB26_13
        imul rax, qword[rbp - 176], 18
        lea rcx, [rax + 4]
        mov rdx, qword[rbp - 72]
        sub rdx, qword[rbp - 160]
        cmp rdx, rcx
        jb objtool_LBB26_13
        mov rcx, qword[rbp - 160]
        add ecx, eax
        mov qword[rbp - 152], rcx
        mov ecx, dword[r14 + rcx]
        mov qword[rbp - 120], rcx
        cmp rcx, 4
        jb objtool_LBB26_13
        mov rcx, qword[rbp - 72]
        cmp ecx, dword[rbp - 152]
        jb objtool_LBB26_13
        mov rcx, qword[rbp - 72]
        sub rcx, qword[rbp - 152]
        cmp rcx, qword[rbp - 120]
        jb objtool_LBB26_13
        mov rcx, qword[rbp - 152]
        mov rdx, qword[rbp - 120]
        add ecx, edx
        mov qword[rbp - 152], rcx
        cmp edx, 4
        jne objtool_LBB26_1444
        push 4
        pop rcx
        mov qword[rbp - 120], rcx
        jmp objtool_LBB26_1286
objtool_LBB26_1083:
        mov eax, dword[used]
        mov rcx, qword[rbp - 96]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 88]
        mov rdx, qword[rbp - 120]
        mov qword[rcx + rdx + 32], rax
        xor eax, eax
        cmp dword[elf32], 0
        sete al
        lea eax, [8*rax + 16]
        imul eax, r15d
        mov rdx, qword[rbp - 104]
        shl rdx, 6
        mov qword[rcx + rdx + 32], rax
        mov eax, dword[rbp - 112]
        mov dword[rcx + rdx + 44], eax
        cmp dword[rbp - 80], 0
        je objtool_LBB26_1087
        mov eax, dword[shndx]
        test rax, rax
        je objtool_LBB26_463
        mov rcx, qword[rbp - 72]
        cmp ecx, dword[sec_count]
        jae objtool_LBB26_463
        mov rcx, qword[new_index]
        mov rdx, qword[rbp - 72]
        mov dword[rcx + 4*rax], edx
        mov eax, edx
        inc edx
        mov rsi, qword[new_sections]
        shl rax, 6
        mov edi, r15d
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
        mov qword[rbp - 72], rax
objtool_LBB26_1087:
        mov eax, dword[debug_mode]
        mov dword[rbp - 128], eax
        cmp eax, 2
        jl objtool_LBB26_1158
        cmp dword[elf32], 0
        push 12
        pop rax
        push 24
        pop rcx
        cmovne ecx, eax
        cmp dword[rbp - 128], 3
        cmove ecx, eax
        mov rax, rcx
        mov qword[rbp - 120], rcx
        lea eax, [rcx + 8]
        mov qword[rbp - 64], rax
        push 1
        pop r14
        mov dword[rbp - 88], 0
objtool_LBB26_1089:
        mov eax, dword[original_count]
        cmp r14, rax
        jae objtool_LBB26_1158
        mov rax, qword[new_index]
        mov ebx, dword[rax + 4*r14]
        test rbx, rbx
        je objtool_LBB26_1150
        mov r12, qword[new_sections]
        shl rbx, 6
        cmp dword[r12 + rbx + 4], 1
        jne objtool_LBB26_1150
        test byte[r12 + rbx + 8], 2
        jne objtool_LBB26_1150
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r14]
        lea rsi, [objtool_L_str_278]
        call starts
        test eax, eax
        je objtool_LBB26_1150
        mov rax, qword[rbp - 64]
        cmp qword[r12 + rbx + 32], rax
        jbe objtool_LBB26_1150
        mov rax, qword[pack_debug_sections.packed]
        mov qword[rbp - 144], rax
        test rax, rax
        jne objtool_LBB26_1097
        mov edi, 67108864
        call workspace
        mov qword[pack_debug_sections.packed], rax
        mov qword[rbp - 144], rax
        test rax, rax
        je objtool_LBB26_463
objtool_LBB26_1097:
        mov r15d, 67108864
        sub r15d, dword[rbp - 88]
        cmp r15d, dword[rbp - 64]
        jb objtool_LBB26_463
        lea rdx, [r12 + rbx]
        add rdx, 32
        mov ecx, dword[rbp - 88]
        mov rax, qword[rbp - 144]
        mov qword[rbp - 152], rcx
        add rax, rcx
        mov qword[rbp - 96], rax
        mov qword[rbp - 104], rdx
        mov rax, qword[rdx]
        mov qword[rbp - 112], rax
        lea rdi, [rbp - 576]
        mov esi, r14d
        call elf_section
        mov r13, qword[rbp - 568]
        bt r13d, 11
        jb objtool_LBB26_1100
        mov rcx, qword[payload]
        mov eax, dword[shstrings]
        mov edi, dword[rbp - 576]
        mov qword[rbp - 56], rcx
        add rdi, qword[rcx + 8*rax]
        lea rsi, [objtool_L_str_277]
        call starts
        test eax, eax
        je objtool_LBB26_1113
objtool_LBB26_1100:
        cmp dword[elf32], 0
        mov rax, qword[rbp - 544]
        push 12
        pop rsi
        mov rcx, rsi
        push 24
        pop rdx
        cmove rcx, rdx
        test r13w, 2048
        cmove rcx, rsi
        sub rax, rcx
        jb objtool_LBB26_463
        mov r13, qword[payload]
        mov rsi, qword[source_bytes]
        add rsi, qword[rbp - 552]
        cmp qword[r13 + 8*r14], rsi
        je objtool_LBB26_463
        mov rdx, qword[rbp - 120]
        add edx, eax
        mov qword[rbp - 56], rdx
        cmp edx, dword[rbp - 112]
        ja objtool_LBB26_1150
        sub r15d, dword[rbp - 120]
        cmp r15d, eax
        jb objtool_LBB26_463
        mov rdx, qword[rbp - 120]
        mov rdi, qword[rbp - 96]
        add rdi, rdx
        add rsi, rcx
        mov edx, eax
        call memcpy
objtool_LBB26_1105:
        mov rax, qword[rbp - 56]
        add dword[rbp - 88], eax
        mov eax, eax
        mov rcx, qword[rbp - 104]
        mov qword[rcx], rax
        mov rax, qword[rbp - 96]
        mov qword[r13 + 8*r14], rax
        cmp dword[rbp - 128], 3
        jne objtool_LBB26_1109
        mov rdi, qword[rbp - 96]
        lea rsi, [objtool_L_str_322]
        push 4
        pop rdx
        call memcpy
        mov eax, dword[rbp - 112]
        mov rcx, qword[rbp - 144]
        mov rdx, qword[rbp - 152]
        add rdx, rcx
        add rdx, 11
        xor ecx, ecx
objtool_LBB26_1107:
        cmp rcx, 64
        je objtool_LBB26_1111
        mov rsi, rax
        shr rsi, cl
        mov byte[rdx], sil
        dec rdx
        add rcx, 8
        jmp objtool_LBB26_1107
objtool_LBB26_1109:
        mov rax, qword[rbp - 96]
        mov dword[rax], 1
        cmp dword[elf32], 0
        je objtool_LBB26_1147
        mov rdx, qword[rbp - 96]
        mov rax, qword[rbp - 112]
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
        jmp objtool_LBB26_1148
objtool_LBB26_1111:
        mov rbx, qword[names]
        mov rdi, qword[rbx + 8*r14]
        call length
        lea r15d, [rax + 2]
        mov ecx, 67108864
        sub ecx, dword[rbp - 88]
        cmp r15d, ecx
        ja objtool_LBB26_463
        mov rcx, qword[pack_debug_sections.packed]
        mov r13d, dword[rbp - 88]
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
        mov dword[rbp - 88], r13d
        jmp objtool_LBB26_1150
objtool_LBB26_1113:
        mov rax, qword[rbp - 112]
        dec eax
        cmp eax, r15d
        cmovb r15d, eax
        sub r15d, dword[rbp - 120]
        cmp r15d, 8
        jb objtool_LBB26_1150
        mov rax, qword[rbp - 120]
        mov rcx, qword[rbp - 96]
        add rax, rcx
        mov qword[rbp - 160], rax
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + 8*r14]
        mov qword[rbp - 48], rax
        mov eax, 16384
        mov rcx, qword[rbp - 112]
        cmp ecx, eax
        cmovb eax, ecx
        mov ecx, 256
objtool_LBB26_1115:
        mov edx, ecx
        lea ecx, [rdx + rdx]
        mov qword[rbp - 80], rdx
        cmp edx, eax
        jb objtool_LBB26_1115
        mov eax, dword[rbp - 80]
        shl rax, 2
        xor ecx, ecx
objtool_LBB26_1117:
        cmp rax, rcx
        je objtool_LBB26_1119
        lea rdx, [encode_zlib.latest]
        mov byte[rcx + rdx], 0
        inc rcx
        jmp objtool_LBB26_1117
objtool_LBB26_1119:
        mov rcx, qword[rbp - 160]
        mov word[rcx], 376
        lea rax, [rcx + 2]
        mov qword[rbp - 312], rax
        mov eax, r15d
        add rax, rcx
        add rax, -4
        mov qword[rbp - 304], rax
        and qword[rbp - 296], 0
        lea rdi, [rbp - 312]
        push 3
        pop rdx
        mov esi, edx
        call send_bits
        test eax, eax
        je objtool_LBB26_1150
        mov rax, qword[rbp - 80]
        dec eax
        mov qword[rbp - 80], rax
        xor eax, eax
        mov qword[rbp - 56], rax
objtool_LBB26_1121:
        mov rcx, qword[rbp - 112]
        sub ecx, dword[rbp - 56]
        jbe objtool_LBB26_1151
        mov eax, dword[rbp - 56]
        cmp ecx, 2
        jbe objtool_LBB26_1128
        mov rsi, qword[rbp - 56]
        lea r15d, [rsi + 1]
        mov rdi, qword[rbp - 48]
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
        mov dword[rdi + 4*rsi], r15d
        test edx, edx
        je objtool_LBB26_1129
        mov esi, r15d
        sub esi, edx
        mov dword[rbp - 184], esi
        cmp esi, 32768
        ja objtool_LBB26_1129
        mov esi, 258
        cmp ecx, esi
        cmovae ecx, esi
        mov rsi, rcx
        push -1
        pop rdi
        mov r13d, edi
objtool_LBB26_1126:
        sub rsi, 1
        jb objtool_LBB26_1131
        mov rdi, qword[rbp - 56]
        add edi, r13d
        inc edi
        mov r9, qword[rbp - 48]
        mov dil, byte[r9 + rdi]
        lea r8d, [rdx + r13]
        inc r13d
        cmp dil, byte[r9 + r8]
        je objtool_LBB26_1126
        jmp objtool_LBB26_1132
objtool_LBB26_1128:
        mov rcx, qword[rbp - 56]
        inc ecx
        mov r15d, ecx
objtool_LBB26_1129:
        mov rcx, qword[rbp - 48]
        movzx esi, byte[rcx + rax]
        lea rdi, [rbp - 312]
        call send_literal
        mov ecx, r15d
        mov qword[rbp - 56], rcx
objtool_LBB26_1130:
        test eax, eax
        jne objtool_LBB26_1121
        jmp objtool_LBB26_1150
objtool_LBB26_1131:
        mov r13d, ecx
objtool_LBB26_1132:
        cmp r13d, 3
        jb objtool_LBB26_1129
        xor eax, eax
objtool_LBB26_1134:
        cmp rax, 28
        je objtool_LBB26_1137
        lea rdx, [rax + 1]
        lea rcx, [send_match.lengths]
        cmp word[rcx + 2*rax + 2], r13w
        mov rax, rdx
        mov qword[rbp - 136], rdx
        jbe objtool_LBB26_1134
        mov rax, qword[rbp - 136]
        dec eax
        jmp objtool_LBB26_1138
objtool_LBB26_1137:
        push 28
        pop rax
objtool_LBB26_1138:
        mov qword[rbp - 136], rax
        xor r15d, r15d
objtool_LBB26_1139:
        cmp r15, 29
        je objtool_LBB26_1142
        lea rax, [send_match.distances]
        movzx eax, word[rax + 2*r15 + 2]
        inc r15
        cmp dword[rbp - 184], eax
        jae objtool_LBB26_1139
        dec r15d
        jmp objtool_LBB26_1143
objtool_LBB26_1142:
        push 29
        pop rax
        mov r15d, eax
objtool_LBB26_1143:
        mov rax, qword[rbp - 136]
        lea esi, [rax + 257]
        lea rdi, [rbp - 312]
        call send_literal
        test eax, eax
        je objtool_LBB26_1150
        mov rdi, qword[rbp - 136]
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
        lea rdi, [rbp - 312]
        call send_bits
        test eax, eax
        je objtool_LBB26_1150
        lea rdi, [rbp - 312]
        mov esi, r15d
        push 5
        pop rdx
        call send_code
        test eax, eax
        je objtool_LBB26_1150
        mov eax, r15d
        lea rcx, [send_match.distances]
        movzx eax, word[rcx + 2*rax]
        mov esi, dword[rbp - 184]
        sub esi, eax
        mov edx, r15d
        shr edx, 1
        dec edx
        cmp r15d, 4
        mov eax, 0
        cmovb edx, eax
        lea rdi, [rbp - 312]
        call send_bits
        test eax, eax
        cmove r13d, eax
        add r13d, dword[rbp - 56]
        mov qword[rbp - 56], r13
        jmp objtool_LBB26_1130
objtool_LBB26_1147:
        mov rdx, qword[rbp - 96]
        and dword[rdx + 4], 0
        mov rcx, qword[rbp - 112]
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
objtool_LBB26_1148:
        pop rdx
        lea rsi, [r12 + rbx]
        add rsi, 8
        mov rdi, qword[rbp - 96]
        mov byte[rdi + rcx], al
        or byte[rsi + 1], 8
        mov qword[rsi + 40], rdx
objtool_LBB26_1150:
        inc r14
        jmp objtool_LBB26_1089
objtool_LBB26_1151:
        lea rdi, [rbp - 312]
        mov esi, 256
        call send_literal
        test eax, eax
        je objtool_LBB26_1150
        xor edx, edx
        sub edx, dword[rbp - 292]
        and edx, 7
        lea rdi, [rbp - 312]
        xor esi, esi
        call send_bits
        test eax, eax
        je objtool_LBB26_1150
        mov esi, dword[rbp - 112]
        xor ecx, ecx
        push 1
        pop rax
        xor edx, edx
objtool_LBB26_1154:
        cmp rsi, rcx
        je objtool_LBB26_1156
        mov rdi, qword[rbp - 48]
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
        jmp objtool_LBB26_1154
objtool_LBB26_1156:
        mov rcx, qword[rbp - 312]
        mov byte[rcx], dh
        mov byte[rcx + 1], dl
        mov byte[rcx + 2], ah
        mov byte[rcx + 3], al
        sub ecx, dword[rbp - 160]
        add ecx, 4
        je objtool_LBB26_1150
        mov r13, qword[payload]
        add ecx, dword[rbp - 120]
        mov qword[rbp - 56], rcx
        jmp objtool_LBB26_1105
objtool_LBB26_1158:
        cmp dword[stride], 0
        je objtool_LBB26_1163
        cmp dword[input_format], 1
        je objtool_LBB26_1163
        mov rax, qword[new_index]
        mov ecx, dword[symtab]
        mov ecx, dword[rax + 4*rcx]
        mov rdx, qword[new_sections]
        mov qword[rbp - 112], rdx
        test rcx, rcx
        je objtool_LBB26_1164
        shl rcx, 6
        xor edx, edx
        cmp dword[elf32], 0
        sete dl
        lea rdx, [8*rdx + 16]
        mov rsi, qword[rbp - 112]
        cmp qword[rsi + rcx + 32], rdx
        jbe objtool_LBB26_1164
        lea rax, [objtool_L_str_312]
        jmp objtool_LBB26_689
objtool_LBB26_1163:
        mov rax, qword[new_sections]
        mov qword[rbp - 112], rax
        mov rax, qword[new_index]
objtool_LBB26_1164:
        mov ecx, dword[shstrings]
        mov ebx, dword[rax + 4*rcx]
        cmp ecx, dword[strtab]
        jne objtool_LBB26_1166
        mov ecx, dword[symtab]
        cmp dword[rax + 4*rcx], 0
        jne objtool_LBB26_1167
objtool_LBB26_1166:
        mov eax, dword[used]
        mov rcx, rbx
        shl rcx, 6
        mov rdx, qword[rbp - 112]
        mov qword[rdx + rcx + 24], rax
        lea rdi, [objtool_L_str_268]
        call add_string
        test eax, eax
        js objtool_LBB26_463
objtool_LBB26_1167:
        shl rbx, 6
        mov rax, qword[rbp - 112]
        mov qword[rbp - 128], rbx
        add rax, rbx
        add rax, 24
        mov qword[rbp - 64], rax
        push 1
        pop r14
        mov eax, dword[sec_count]
        mov dword[rbp - 88], eax
objtool_LBB26_1168:
        mov eax, dword[rbp - 88]
        cmp r14, rax
        jae objtool_LBB26_1198
        mov rax, qword[new_index]
        mov eax, dword[rax + 4*r14]
        mov qword[rbp - 56], rax
        test rax, rax
        je objtool_LBB26_1191
        mov r13, qword[sections]
        mov rax, r14
        shl rax, 6
        mov ecx, dword[r13 + rax + 4]
        mov ebx, ecx
        cmp ecx, 9
        je objtool_LBB26_1172
        cmp ebx, 4
        jne objtool_LBB26_1175
objtool_LBB26_1172:
        cmp dword[linked_image], 0
        je objtool_LBB26_1174
        test byte[r13 + rax + 8], 2
        mov r15d, r14d
        jne objtool_LBB26_1176
objtool_LBB26_1174:
        mov r15d, dword[r13 + rax + 44]
        jmp objtool_LBB26_1176
objtool_LBB26_1175:
        mov r15d, r14d
objtool_LBB26_1176:
        mov edi, r15d
        call prefix_for
        mov r12, rax
        mov eax, r15d
        cmp r14, rax
        jne objtool_LBB26_1178
objtool_LBB26_1177:
        mov r13, qword[names]
        mov rsi, qword[r13 + 8*r14]
        mov rdi, r12
        call add_prefixed
        mov dword[rbp - 48], eax
        jmp objtool_LBB26_1187
objtool_LBB26_1178:
        mov r15, rax
        test r12, r12
        je objtool_LBB26_1180
        cmp byte[r12], 0
        jne objtool_LBB26_1185
objtool_LBB26_1180:
        cmp dword[debug_mode], 0
        je objtool_LBB26_1183
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r15]
        lea rsi, [objtool_L_str_277]
        call starts
        test eax, eax
        jne objtool_LBB26_1185
        mov rax, qword[payload]
        mov ecx, dword[shstrings]
        mov rcx, qword[rax + 8*rcx]
        mov rax, r15
        shl rax, 6
        mov r13d, dword[r13 + rax]
        mov qword[rbp - 48], rcx
        lea rdi, [rcx + r13]
        lea rsi, [objtool_L_str_277]
        call starts
        test eax, eax
        jne objtool_LBB26_1185
        jmp objtool_LBB26_1184
objtool_LBB26_1183:
        mov rax, qword[payload]
        mov ecx, dword[shstrings]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 48], rax
        mov rax, r15
        shl rax, 6
        mov r13d, dword[r13 + rax]
objtool_LBB26_1184:
        add r13, qword[rbp - 48]
        push 2
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        je objtool_LBB26_1177
objtool_LBB26_1185:
        xor r13d, r13d
        cmp ebx, 9
        sete r13b
        xor r13, 5
        mov rdi, r13
        push 1
        pop rsi
        call reserve
        mov dword[rbp - 48], eax
        test eax, eax
        js objtool_LBB26_463
        mov eax, dword[sec_count]
        mov dword[rbp - 88], eax
        mov edi, dword[rbp - 48]
        add rdi, qword[result_bytes]
        lea rsi, [objtool_L_str_318]
        mov rdx, r13
        call memcpy
        mov r13, qword[names]
        mov rsi, qword[r13 + 8*r15]
        mov rdi, r12
        call add_prefixed
objtool_LBB26_1187:
        test eax, eax
        js objtool_LBB26_463
        mov eax, dword[original_count]
        cmp r14, rax
        jae objtool_LBB26_1192
        mov rax, qword[new_sections]
        mov qword[rbp - 80], rax
objtool_LBB26_1190:
        mov rax, qword[rbp - 64]
        mov ecx, dword[rbp - 48]
        sub ecx, dword[rax]
        mov rax, qword[rbp - 56]
        shl rax, 6
        mov rdx, qword[rbp - 80]
        mov dword[rdx + rax], ecx
objtool_LBB26_1191:
        inc r14
        jmp objtool_LBB26_1168
objtool_LBB26_1192:
        mov eax, dword[shndx]
        cmp r14, rax
        je objtool_LBB26_1195
        mov rcx, qword[new_index]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB26_1195
        mov rdi, qword[r13 + 8*r14]
        mov rsi, qword[r13 + 8*rax]
        call same
        test eax, eax
        jne objtool_LBB26_463
objtool_LBB26_1195:
        mov rbx, qword[result_bytes]
        mov rax, qword[new_sections]
        mov qword[rbp - 80], rax
        lea r15, [rax + 64]
        xor r12d, r12d
objtool_LBB26_1196:
        inc r12
        cmp r12, qword[rbp - 56]
        jae objtool_LBB26_1190
        mov rdi, qword[r13 + 8*r14]
        mov rax, qword[rbp - 64]
        mov rax, qword[rax]
        add rax, rbx
        mov esi, dword[r15]
        add r15, 64
        add rsi, rax
        call same
        test eax, eax
        je objtool_LBB26_1196
        jmp objtool_LBB26_463
objtool_LBB26_1198:
        mov eax, dword[used]
        mov rcx, qword[rbp - 64]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 112]
        mov rdx, qword[rbp - 128]
        mov qword[rcx + rdx + 32], rax
        push 1
        pop r13
objtool_LBB26_1199:
        mov eax, dword[rbp - 88]
        cmp r13, rax
        jae objtool_LBB26_1271
        mov rax, qword[new_index]
        mov r14d, dword[rax + 4*r13]
        test r14, r14
        je objtool_LBB26_1244
        mov eax, dword[strtab]
        cmp r13, rax
        je objtool_LBB26_1244
        mov eax, dword[shstrings]
        cmp r13, rax
        je objtool_LBB26_1244
        mov rbx, qword[new_sections]
        cmp dword[linked_image], 0
        je objtool_LBB26_1205
        mov rax, r14
        shl rax, 6
        test byte[rbx + rax + 8], 2
        jne objtool_LBB26_1244
objtool_LBB26_1205:
        shl r14, 6
        mov eax, dword[rbx + r14 + 4]
        cmp eax, 8
        je objtool_LBB26_1208
        mov edi, 0
        cmp eax, 1879002115
        je objtool_LBB26_1209
        mov rdi, qword[rbx + r14 + 32]
        jmp objtool_LBB26_1209
objtool_LBB26_1208:
        xor edi, edi
objtool_LBB26_1209:
        mov rsi, qword[rbx + r14 + 48]
        call reserve
        test eax, eax
        js objtool_LBB26_463
        mov r15d, eax
        mov r12d, eax
        mov qword[rbx + r14 + 24], r12
        add r12, qword[result_bytes]
        mov eax, dword[symtab]
        cmp r13, rax
        jne objtool_LBB26_1216
        cmp dword[elf32], 0
        je objtool_LBB26_1242
        lea rax, [rbx + r14]
        add rax, 32
        xor edx, edx
        mov rcx, qword[new_symbols]
objtool_LBB26_1213:
        mov edx, edx
        mov rsi, qword[rax]
        shr rsi, 4
        cmp rsi, rdx
        jbe objtool_LBB26_1244
        imul r8, rdx, 24
        mov rsi, qword[rcx + r8 + 8]
        mov rdi, qword[rcx + r8 + 16]
        mov r9, rdi
        or r9, rsi
        shr r9, 32
        jne objtool_LBB26_463
        mov r9, rdx
        shl r9, 4
        mov r10d, dword[rcx + r8]
        mov r8d, dword[rcx + r8 + 4]
        mov dword[r12 + r9], r10d
        mov dword[r12 + r9 + 4], esi
        mov dword[r12 + r9 + 8], edi
        mov dword[r12 + r9 + 12], r8d
        inc edx
        jmp objtool_LBB26_1213
objtool_LBB26_1216:
        mov eax, dword[shndx]
        cmp r13, rax
        jne objtool_LBB26_1220
        mov rax, qword[rbx + r14 + 32]
        xor ecx, ecx
objtool_LBB26_1218:
        cmp rax, rcx
        je objtool_LBB26_1231
        mov byte[r12 + rcx], 0
        inc rcx
        jmp objtool_LBB26_1218
objtool_LBB26_1220:
        lea rax, [rbx + r14]
        add rax, 4
        mov eax, dword[rax]
        cmp eax, 4
        je objtool_LBB26_1224
        cmp eax, 1879002115
        je objtool_LBB26_1245
        cmp eax, 17
        je objtool_LBB26_1252
        cmp eax, 9
        jne objtool_LBB26_1258
objtool_LBB26_1224:
        mov rax, qword[payload]
        mov rsi, qword[rax + 8*r13]
        add rbx, r14
        add rbx, 32
        mov rdx, qword[rbx]
        mov rdi, r12
        call memcpy
        xor r15d, r15d
objtool_LBB26_1225:
        mov r15d, r15d
        mov rax, qword[rbx]
        xor edx, edx
        div qword[rbx + 24]
        cmp rax, r15
        jbe objtool_LBB26_1244
        lea rdi, [rbp - 576]
        mov esi, r13d
        mov edx, r15d
        call elf_reloc
        mov rax, qword[sym_index]
        mov rsi, qword[rbp - 568]
        mov rcx, rsi
        shr rcx, 32
        mov ecx, dword[rax + 4*rcx]
        mov rax, qword[rbx + 24]
        imul rax, r15
        add rax, r12
        cmp dword[elf32], 0
        je objtool_LBB26_1228
        mov edx, ecx
        shl ecx, 8
        mov byte[rax + 4], sil
        push 5
        pop r8
        push 6
        pop rsi
        push 7
        jmp objtool_LBB26_1229
objtool_LBB26_1228:
        mov byte[rax + 12], cl
        mov edx, ecx
        shr edx, 8
        push 13
        pop r8
        push 14
        pop rsi
        push 15
objtool_LBB26_1229:
        pop rdi
        mov byte[rax + r8], dl
        mov edx, ecx
        shr edx, 16
        mov byte[rax + rsi], dl
        shr ecx, 24
        mov byte[rax + rdi], cl
        inc r15d
        jmp objtool_LBB26_1225
objtool_LBB26_1231:
        mov eax, dword[symcount]
        push 1
        pop r15
objtool_LBB26_1232:
        mov ecx, eax
        cmp r15, rcx
        jae objtool_LBB26_1237
        mov rcx, qword[sym_index]
        mov ebx, dword[rcx + 4*r15]
        test rbx, rbx
        je objtool_LBB26_1236
        mov rcx, qword[new_symbols]
        imul rdx, rbx, 24
        cmp word[rcx + rdx + 6], -1
        jne objtool_LBB26_1236
        shl ebx, 2
        mov r14, qword[new_index]
        mov edi, r15d
        call symbol_section
        mov eax, eax
        mov eax, dword[r14 + 4*rax]
        mov dword[r12 + rbx], eax
        mov eax, dword[symcount]
objtool_LBB26_1236:
        inc r15
        jmp objtool_LBB26_1232
objtool_LBB26_1237:
        mov eax, dword[add_count]
        imul rax, rax, 56
        xor ecx, ecx
objtool_LBB26_1238:
        cmp rax, rcx
        je objtool_LBB26_1244
        lea rdx, [additions]
        mov edx, dword[rcx + rdx + 36]
        cmp edx, 65280
        jb objtool_LBB26_1241
        lea rsi, [additions]
        mov esi, dword[rcx + rsi + 44]
        shl esi, 2
        mov dword[r12 + rsi], edx
objtool_LBB26_1241:
        add rcx, 56
        jmp objtool_LBB26_1238
objtool_LBB26_1242:
        mov rsi, qword[new_symbols]
objtool_LBB26_1243:
        mov rdx, qword[rbx + r14 + 32]
        mov rdi, r12
        call memcpy
objtool_LBB26_1244:
        inc r13
        mov eax, dword[sec_count]
        mov dword[rbp - 88], eax
        jmp objtool_LBB26_1199
objtool_LBB26_1245:
        mov rax, qword[payload]
        mov rax, qword[rax + 8*r13]
        mov qword[rbp - 576], rax
        add rbx, r14
        add rbx, 32
        mov r12, qword[rbx]
        add r12, rax
objtool_LBB26_1246:
        cmp rax, r12
        jae objtool_LBB26_1270
        mov r14, qword[sym_index]
        lea rdi, [rbp - 576]
        mov rsi, r12
        call addrsig_next
        mov eax, eax
        mov r14d, dword[r14 + 4*rax]
objtool_LBB26_1248:
        test r14d, r14d
        je objtool_LBB26_1251
        push 1
        pop rdi
        mov rsi, rdi
        call reserve
        test eax, eax
        js objtool_LBB26_463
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
        jmp objtool_LBB26_1248
objtool_LBB26_1251:
        mov rax, qword[rbp - 576]
        jmp objtool_LBB26_1246
objtool_LBB26_1252:
        mov rax, qword[sym_index]
        mov ecx, dword[rbx + r14 + 44]
        mov eax, dword[rax + 4*rcx]
        mov dword[rbx + r14 + 44], eax
        test eax, eax
        je objtool_LBB26_463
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
objtool_LBB26_1254:
        mov esi, esi
        mov edi, edx
        cmp qword[rax], rsi
        jbe objtool_LBB26_1267
        mov r8, qword[r15 + 8*r13]
        mov r8d, dword[r8 + rsi]
        mov r8d, dword[rcx + 4*r8]
        test r8d, r8d
        je objtool_LBB26_1257
        mov dword[r12 + rdi], r8d
        add edx, 4
objtool_LBB26_1257:
        add esi, 4
        jmp objtool_LBB26_1254
objtool_LBB26_1258:
        cmp dword[reverse_group], 0
        jne objtool_LBB26_1261
        cmp dword[stride], 0
        jne objtool_LBB26_1261
        test byte[padding], 1
        je objtool_LBB26_1268
objtool_LBB26_1261:
        cmp eax, 1
        jne objtool_LBB26_1268
        mov ecx, dword[original_count]
        cmp r13, rcx
        jae objtool_LBB26_1268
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
        mov rcx, qword[rbx + r14 + 32]
        cmp rcx, rax
        jbe objtool_LBB26_1244
        mov dl, byte[gap_byte]
objtool_LBB26_1265:
        cmp rcx, rax
        je objtool_LBB26_1244
        mov byte[r12 + rax], dl
        inc rax
        jmp objtool_LBB26_1265
objtool_LBB26_1267:
        cmp qword[rbx + r14 + 32], rdi
        je objtool_LBB26_1244
        jmp objtool_LBB26_463
objtool_LBB26_1268:
        cmp eax, 8
        je objtool_LBB26_1244
        mov rax, qword[payload]
        mov rsi, qword[rax + 8*r13]
        jmp objtool_LBB26_1243
objtool_LBB26_1270:
        mov eax, dword[used]
        sub eax, r15d
        mov qword[rbx], rax
        jmp objtool_LBB26_1244
objtool_LBB26_1271:
        movzx edi, word[hdr+58]
        imul edi, dword[rbp - 72]
        xor eax, eax
        cmp dword[elf32], 0
        sete al
        lea rsi, [4*rax + 4]
        call reserve
        test eax, eax
        js objtool_LBB26_463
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
        jne objtool_LBB26_1274
        mov rsi, qword[new_sections]
        mov dword[rsi + 40], edx
objtool_LBB26_1274:
        xor edx, edx
        mov rsi, qword[rbp - 72]
        cmp esi, 65280
        cmovb edx, esi
        mov word[hdr+60], dx
        mov r15d, esi
        test dx, dx
        jne objtool_LBB26_1276
        mov rsi, qword[new_sections]
        mov qword[rsi + 32], r15
objtool_LBB26_1276:
        cmp dword[elf32], 0
        je objtool_LBB26_1284
        mov rdi, qword[hdr+24]
        mov rsi, rdi
        shr rsi, 32
        jne objtool_LBB26_463
        mov byte[rbp - 576], 0
        push 1
        pop rsi
objtool_LBB26_1279:
        mov byte[rbp + rsi - 576], 0
        inc rsi
        cmp rsi, 16
        jne objtool_LBB26_1279
        lea rsi, [hdr]
        mov r8, qword[hdr+16]
        lea rbx, [rbp - 576]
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
objtool_LBB26_1281:
        cmp rdx, rsi
        je objtool_LBB26_242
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
        jne objtool_LBB26_463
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
        jmp objtool_LBB26_1281
objtool_LBB26_1284:
        mov r15, qword[result_bytes]
        lea rsi, [hdr]
        push 64
        pop rdx
        mov rdi, r15
        call memcpy
        add r14, r15
        mov rsi, qword[new_sections]
        mov rdx, qword[rbp - 72]
        shl edx, 6
        mov rdi, r14
        call memcpy
        jmp objtool_LBB26_242
objtool_LBB26_1285:
        imul eax, dword[rbp - 176], 18
        xor ecx, ecx
        mov qword[rbp - 120], rcx
        mov rcx, qword[rbp - 136]
        mov qword[rbp - 152], rcx
objtool_LBB26_1286:
        add qword[rbp - 112], r14
        mov eax, eax
        mov qword[rbp - 144], rax
        mov eax, dword[rbp - 168]
        test eax, eax
        cmove eax, dword[rbp - 136]
        mov dword[rbp - 168], eax
        mov dword[used], eax
        cmp qword[rbp - 160], 0
        je objtool_LBB26_1289
        mov rax, qword[rbp - 136]
        cmp dword[rbp - 160], eax
        jbe objtool_LBB26_1289
        mov ebx, dword[rbp - 168]
        mov edi, ebx
        add rdi, qword[rbp - 80]
        mov rcx, qword[rbp - 136]
        mov eax, ecx
        add r14, rax
        mov r12, qword[rbp - 160]
        sub r12d, ecx
        mov rsi, r14
        mov rdx, r12
        call memcpy
        add r12d, ebx
        mov dword[used], r12d
        mov eax, r12d
        mov dword[rbp - 168], r12d
objtool_LBB26_1289:
        mov rax, qword[rbp - 112]
        add qword[rbp - 144], rax
        xor eax, eax
objtool_LBB26_1290:
        mov qword[rbp - 72], rax
        mov rax, qword[rbp - 72]
        cmp eax, dword[rbp - 176]
        jae objtool_LBB26_1402
        mov rdx, qword[rbp - 72]
        mov eax, edx
        imul r14, rax, 18
        mov rax, qword[rbp - 112]
        movzx ecx, byte[rax + r14 + 17]
        mov rax, qword[rbp - 176]
        sub eax, edx
        cmp eax, ecx
        jbe objtool_LBB26_13
        mov r15, rcx
        mov rax, qword[rbp - 112]
        movzx ecx, word[rax + r14 + 12]
        movzx edx, word[rax + r14 + 14]
        mov dword[rbp - 128], edx
        mov r12b, byte[rax + r14 + 16]
        mov rax, rcx
        mov qword[rbp - 64], rcx
        cmp cx, -3
        ja objtool_LBB26_1294
        mov rax, qword[rbp - 64]
        cmp dword[rbp - 88], eax
        jb objtool_LBB26_13
objtool_LBB26_1294:
        add r14, qword[rbp - 112]
        mov rdi, r14
        mov rsi, qword[rbp - 144]
        mov rdx, qword[rbp - 120]
        lea rcx, [rbp - 576]
        call coff_symbol
        test rax, rax
        je objtool_LBB26_13
        cmp byte[all], 0
        jne objtool_LBB26_1315
        test byte[unused], 1
        jne objtool_LBB26_1315
        cmp word[rbp - 64], -2
        je objtool_LBB26_1315
        mov eax, r12d
        and al, -4
        cmp al, 100
        je objtool_LBB26_1315
        mov rcx, qword[rbp - 64]
        cmp dword[rbp - 88], ecx
        setb al
        test rcx, rcx
        sete cl
        or cl, al
        mov byte[rbp - 96], cl
        jne objtool_LBB26_1301
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 64]
        cmp dword[rax + 4*rcx], 0
        je objtool_LBB26_1315
objtool_LBB26_1301:
        mov rdi, qword[rbp - 64]
        test rdi, rdi
        setne al
        cmp r12b, 3
        sete cl
        cmp word[rbp - 128], 0
        sete dl
        and dl, cl
        mov rsi, r15
        cmp esi, 1
        sete cl
        cmp dword[rbp - 88], edi
        setae bl
        and bl, cl
        and bl, dl
        and bl, al
        test esi, esi
        je objtool_LBB26_1306
        test bl, bl
        jne objtool_LBB26_1306
        cmp r15d, 1
        jne objtool_LBB26_13
        and r12b, -2
        cmp r12b, 2
        jne objtool_LBB26_13
        mov eax, dword[rbp - 128]
        and eax, 48
        cmp ax, 32
        jne objtool_LBB26_13
objtool_LBB26_1306:
        test bl, bl
        push 18
        pop r12
        push 36
        pop rax
        cmovne r12, rax
        mov rdi, r12
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_13
        mov rcx, qword[result_bytes]
        mov qword[rbp - 184], rcx
        mov eax, eax
        mov qword[rbp - 104], rax
        lea rdi, [rcx + rax]
        mov qword[rbp - 128], rdi
        mov rsi, r14
        mov rdx, r12
        call memcpy
        mov rax, qword[rbp - 104]
        mov rcx, qword[rbp - 184]
        mov byte[rcx + rax + 17], bl
        cmp byte[rbp - 96], 0
        jne objtool_LBB26_1309
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 64]
        movzx eax, word[rax + 4*rcx]
        mov rcx, qword[rbp - 128]
        mov word[rcx + 12], ax
objtool_LBB26_1309:
        test bl, bl
        je objtool_LBB26_1315
        mov rax, qword[rbp - 128]
        cmp byte[rax + 32], 0
        jne objtool_LBB26_13
        mov rax, qword[rbp - 128]
        movzx eax, word[rax + 30]
        test ax, ax
        je objtool_LBB26_1314
        cmp ax, word[rbp - 64]
        jne objtool_LBB26_13
        mov rax, qword[coff_index]
        mov ecx, dword[rbp - 64]
        movzx eax, word[rax + 4*rcx]
        mov rcx, qword[rbp - 128]
        mov word[rcx + 30], ax
objtool_LBB26_1314:
        mov rax, qword[rbp - 128]
        and word[rax + 24], 0
objtool_LBB26_1315:
        mov rax, qword[rbp - 72]
        add eax, r15d
        inc eax
        jmp objtool_LBB26_1290
objtool_LBB26_1316:
        lea rdi, [objtool_L_str_268]
        call add_string
        test eax, eax
        js objtool_LBB26_414
        xor ecx, ecx
        xor edx, edx
        mov rax, qword[rbp - 256]
        cmp eax, 20
        sete cl
        setne dl
        lea esi, [rax - 1]
        mov qword[rbp - 192], rsi
        lea esi, [rax - 2]
        mov qword[rbp - 216], rsi
        mov esi, eax
        mov qword[rbp - 176], rsi
        shl edx, 16
        add edx, -2
        mov dword[rbp - 280], edx
        neg ecx
        or ecx, 65535
        mov dword[rbp - 288], ecx
        cdqe
        mov qword[rbp - 248], rax
        xor eax, eax
        mov qword[rbp - 144], rax
        push 1
        pop rax
        mov qword[rbp - 224], rax
objtool_LBB26_1318:
        mov rax, qword[rbp - 144]
        cmp eax, dword[rbp - 56]
        jae objtool_LBB26_1416
        mov r12, qword[rbp - 144]
        mov rax, qword[rbp - 256]
        imul r12d, eax
        add r12, qword[rbp - 184]
        cmp eax, 20
        jne objtool_LBB26_1321
        mov eax, dword[r12 + 12]
        jmp objtool_LBB26_1322
objtool_LBB26_1321:
        movzx eax, word[r12 + 12]
objtool_LBB26_1322:
        mov dword[rbp - 104], eax
        mov rax, qword[rbp - 192]
        movzx eax, byte[r12 + rax]
        mov qword[rbp - 96], rax
        mov rax, qword[rbp - 216]
        mov bl, byte[r12 + rax]
        mov eax, dword[r12 + 8]
        mov dword[rbp - 136], eax
        mov rax, qword[rbp - 176]
        movzx r13d, word[r12 + rax - 4]
        mov rdi, r12
        mov rsi, qword[rbp - 120]
        mov edx, dword[rbp - 112]
        lea rcx, [rbp - 576]
        call coff_symbol
        mov qword[rbp - 152], rax
        test rax, rax
        je objtool_LBB26_414
        mov rax, qword[rbp - 152]
        cmp byte[rax], 0
        je objtool_LBB26_414
        mov rax, qword[rbp - 56]
        sub eax, dword[rbp - 144]
        cmp eax, dword[rbp - 96]
        jbe objtool_LBB26_414
        test r13w, -33
        jne objtool_LBB26_414
        test r13d, r13d
        setne al
        cmp bl, 103
        jne objtool_LBB26_1331
        cmp byte[rbp - 96], 0
        je objtool_LBB26_1331
        mov ecx, dword[rbp - 104]
        cmp ecx, dword[rbp - 280]
        jne objtool_LBB26_1331
        mov rbx, qword[rbp - 256]
        imul ebx, dword[rbp - 96]
        lea edi, [rbx + 1]
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_414
        mov ecx, eax
        add r12, qword[rbp - 176]
        mov rax, qword[result_bytes]
        mov qword[rbp - 104], rax
        mov dword[rbp - 72], ecx
        mov r13d, ecx
        lea rdi, [rax + r13]
        mov ebx, ebx
        mov rsi, r12
        mov rdx, rbx
        call memcpy
        add r13, rbx
        mov rax, qword[rbp - 104]
        mov byte[rax + r13], 0
        mov rax, qword[rbp - 264]
        mov eax, dword[rax + 16]
        mov esi, dword[rbp - 72]
        sub esi, eax
        mov ax, -15
        mov dword[rbp - 160], eax
        mov al, 4
        mov dword[rbp - 200], eax
        mov dword[rbp - 136], 0
        mov rax, qword[sym_index]
        mov qword[rbp - 72], rax
        jmp objtool_LBB26_1351
objtool_LBB26_1331:
        lea ecx, [rbx - 4]
        cmp cl, -2
        jb objtool_LBB26_414
        add al, al
        lea ecx, [rax + 16]
        cmp bl, 2
        movzx eax, al
        movzx ecx, cl
        cmovne ecx, eax
        mov dword[rbp - 200], ecx
        mov ax, -15
        mov dword[rbp - 160], eax
        mov ecx, dword[rbp - 104]
        mov eax, ecx
        cmp ecx, dword[rbp - 288]
        je objtool_LBB26_1337
        mov ecx, dword[rbp - 104]
        cmp ecx, dword[original_count]
        jae objtool_LBB26_414
        cmp dword[rbp - 104], 0
        je objtool_LBB26_1345
        imul rcx, rax, 40
        mov rdx, qword[rbp - 168]
        mov esi, dword[rbp - 136]
        cmp esi, dword[rdx + rcx + 20]
        ja objtool_LBB26_414
        mov ecx, dword[rbp - 104]
        mov dword[rbp - 160], ecx
objtool_LBB26_1337:
        cmp bl, 3
        jne objtool_LBB26_1348
        cmp dword[rbp - 104], 0
        je objtool_LBB26_1348
        mov ecx, dword[rbp - 104]
        cmp ecx, dword[original_count]
        jae objtool_LBB26_1348
        or r13d, dword[rbp - 136]
        jne objtool_LBB26_1348
        mov rcx, qword[names]
        mov rsi, qword[rcx + 8*rax]
        mov rdi, qword[rbp - 152]
        call same
        test eax, eax
        je objtool_LBB26_1348
        mov al, 3
        mov dword[rbp - 200], eax
        xor esi, esi
        cmp dword[rbp - 96], 0
        je objtool_LBB26_1352
        cmp dword[rbp - 96], 1
        jne objtool_LBB26_414
        mov rax, qword[rbp - 248]
        cmp byte[r12 + rax + 14], 0
        mov dword[rbp - 136], 0
        je objtool_LBB26_1351
        jmp objtool_LBB26_414
objtool_LBB26_1345:
        cmp bl, 2
        jne objtool_LBB26_414
        cmp dword[rbp - 136], 0
        jne objtool_LBB26_414
        mov dword[rbp - 160], 0
objtool_LBB26_1348:
        cmp dword[rbp - 96], 0
        jne objtool_LBB26_414
        mov rdi, qword[rbp - 152]
        call add_string
        test eax, eax
        js objtool_LBB26_414
        mov esi, eax
        mov rax, qword[rbp - 264]
        sub esi, dword[rax + 16]
objtool_LBB26_1351:
        mov ecx, dword[rbp - 208]
        mov eax, ecx
        shl rax, 4
        mov rdx, qword[rbp - 240]
        mov dword[rdx + rax], esi
        mov esi, dword[rbp - 136]
        mov dword[rdx + rax + 4], esi
        and dword[rdx + rax + 8], 0
        mov esi, dword[rbp - 200]
        mov byte[rdx + rax + 12], sil
        mov byte[rdx + rax + 13], 0
        mov esi, dword[rbp - 160]
        mov word[rdx + rax + 14], si
        mov rsi, qword[rbp - 144]
        mov eax, esi
        mov rdx, qword[rbp - 72]
        mov dword[rdx + 4*rax], ecx
        inc ecx
        mov dword[rbp - 208], ecx
        mov rax, qword[rbp - 96]
        add esi, eax
        inc esi
        mov qword[rbp - 144], rsi
        add dword[rbp - 80], 16
        jmp objtool_LBB26_1318
objtool_LBB26_1352:
        mov dword[rbp - 136], 0
        jmp objtool_LBB26_1351
objtool_LBB26_1353:
        mov al, byte[debug]
        mov byte[rbp - 288], al
        mov al, byte[unused]
        mov cl, byte[locals]
        mov byte[rbp - 272], al
        or cl, al
        mov byte[rbp - 248], cl
        mov al, byte[temporary]
        mov byte[rbp - 256], al
        mov al, byte[keep_files]
        mov byte[rbp - 280], al
        mov rax, qword[coff_index]
        mov qword[rbp - 224], rax
        xor eax, eax
        mov qword[rbp - 160], rax
        xor eax, eax
        mov qword[rbp - 152], rax
objtool_LBB26_1354:
        mov rax, qword[rbp - 160]
        cmp eax, dword[rbp - 56]
        jae objtool_LBB26_1410
        mov rax, qword[rbp - 160]
        mov ecx, eax
        mov rax, qword[rbp - 72]
        imul ecx, eax
        add rcx, qword[rbp - 144]
        mov qword[rbp - 168], rcx
        cmp rax, 20
        jne objtool_LBB26_1357
        mov rax, qword[rbp - 168]
        mov eax, dword[rax + 12]
        jmp objtool_LBB26_1358
objtool_LBB26_1357:
        mov rax, qword[rbp - 168]
        movzx eax, word[rax + 12]
objtool_LBB26_1358:
        mov dword[rbp - 176], eax
        mov rax, qword[rbp - 120]
        mov rdi, qword[rbp - 168]
        movzx eax, byte[rdi + rax]
        mov dword[rbp - 192], eax
        mov rax, qword[rbp - 128]
        movzx eax, byte[rdi + rax]
        mov qword[rbp - 216], rax
        mov rsi, qword[rbp - 112]
        mov rdx, qword[rbp - 96]
        lea rcx, [rbp - 576]
        call coff_symbol
        test rax, rax
        je objtool_LBB26_639
        mov r14, rax
        mov rdi, rax
        call output_name
        mov qword[rbp - 208], rax
        test rax, rax
        je objtool_LBB26_639
        xor r15d, r15d
objtool_LBB26_1361:
        cmp qword[rbp - 48], r15
        je objtool_LBB26_1367
        lea rax, [additions]
        mov rdi, qword[r15 + rax + 16]
        test rdi, rdi
        je objtool_LBB26_1366
        lea rax, [additions]
        cmp dword[r15 + rax + 40], -1
        jne objtool_LBB26_1366
        mov rsi, r14
        call same
        test eax, eax
        je objtool_LBB26_1366
        lea rax, [additions]
        mov rcx, qword[rbp - 160]
        mov dword[r15 + rax + 40], ecx
        mov rdx, qword[rbp - 152]
        mov dword[r15 + rax + 44], edx
        mov eax, dword[r15 + rax + 32]
        and eax, -16
        xor ecx, ecx
        cmp eax, 32
        sete cl
        lea edx, [rdx + 2*rcx]
        inc edx
        mov qword[rbp - 152], rdx
objtool_LBB26_1366:
        add r15, 56
        jmp objtool_LBB26_1361
objtool_LBB26_1367:
        mov al, 1
        mov dword[rbp - 240], eax
        test byte[rbp - 104], 1
        jne objtool_LBB26_1379
        test byte[rbp - 288], 1
        je objtool_LBB26_1371
        cmp dword[rbp - 192], 103
        je objtool_LBB26_1379
        cmp dword[rbp - 176], ebx
        je objtool_LBB26_1379
objtool_LBB26_1371:
        cmp dword[rbp - 192], 2
        je objtool_LBB26_1373
        cmp dword[rbp - 192], 105
        jne objtool_LBB26_1376
objtool_LBB26_1373:
        cmp dword[rbp - 176], 0
        sete al
        and al, byte[rbp - 272]
        cmp al, 1
        jne objtool_LBB26_1375
        mov rax, qword[rbp - 168]
        cmp dword[rax + 8], 0
        sete al
        mov dword[rbp - 240], eax
        jmp objtool_LBB26_1379
objtool_LBB26_1375:
        mov dword[rbp - 240], 0
        jmp objtool_LBB26_1379
objtool_LBB26_1376:
        test byte[rbp - 248], 1
        jne objtool_LBB26_1379
        test byte[rbp - 256], 1
        je objtool_LBB26_1373
        mov rdi, qword[rbp - 208]
        lea rsi, [objtool_L_str_310]
        call starts
        test eax, eax
        je objtool_LBB26_1373
objtool_LBB26_1379:
        mov ecx, dword[rbp - 160]
        mov rax, qword[rbp - 80]
        mov qword[rbp - 232], rcx
        mov r15b, byte[rax + rcx]
        test r15b, r15b
        sete byte[rbp - 264]
        push 4
        pop rdi
        mov rsi, qword[rbp - 208]
        call find_rule
        test rax, rax
        setne r13b
        je objtool_LBB26_1381
        test r15b, r15b
        jne objtool_LBB26_639
objtool_LBB26_1381:
        cmp dword[rbp - 192], 103
        sete al
        test byte[rbp - 280], al
        jne objtool_LBB26_1383
        push 5
        pop rdi
        mov rsi, qword[rbp - 208]
        call find_rule
        test rax, rax
        je objtool_LBB26_1401
objtool_LBB26_1383:
        xor eax, eax
objtool_LBB26_1384:
        cmp dword[rbp - 176], 0
        je objtool_LBB26_1387
        cmp dword[rbp - 176], r12d
        jae objtool_LBB26_1387
        mov ecx, dword[rbp - 176]
        mov rdx, qword[rbp - 224]
        cmp dword[rdx + 4*rcx], 0
        je objtool_LBB26_1388
objtool_LBB26_1387:
        test eax, eax
        je objtool_LBB26_1389
objtool_LBB26_1388:
        test r15b, r15b
        je objtool_LBB26_1400
        jmp objtool_LBB26_639
objtool_LBB26_1389:
        mov rdi, r14
        call reserve_name
        test eax, eax
        je objtool_LBB26_639
        cmp dword[rbp - 216], 0
        je objtool_LBB26_1399
        cmp byte[rbp - 192], 103
        je objtool_LBB26_1399
        cmp dword[rbp - 176], r12d
        jae objtool_LBB26_1396
        cmp dword[rbp - 176], 0
        je objtool_LBB26_1396
        cmp byte[rbp - 192], 3
        jne objtool_LBB26_1396
        cmp byte[rbp - 216], 1
        je objtool_LBB26_1399
objtool_LBB26_1396:
        cmp dword[rbp - 176], 0
        jne objtool_LBB26_639
        cmp byte[rbp - 192], 105
        jne objtool_LBB26_639
        mov rax, qword[rbp - 168]
        cmp dword[rax + 8], 0
        jne objtool_LBB26_639
objtool_LBB26_1399:
        mov rax, qword[rbp - 152]
        mov rcx, qword[rbp - 136]
        mov rdx, qword[rbp - 232]
        mov dword[rcx + 4*rdx], eax
        mov rcx, qword[rbp - 216]
        add eax, ecx
        inc eax
        mov qword[rbp - 152], rax
objtool_LBB26_1400:
        mov rax, qword[rbp - 160]
        mov rcx, qword[rbp - 216]
        add eax, ecx
        inc eax
        mov qword[rbp - 160], rax
        jmp objtool_LBB26_1354
objtool_LBB26_1401:
        mov al, byte[rbp - 264]
        and al, byte[rbp - 240]
        or r13b, al
        movzx eax, r13b
        jmp objtool_LBB26_1384
objtool_LBB26_1402:
        mov r14d, dword[used]
        cmp r14d, dword[rbp - 168]
        jne objtool_LBB26_1404
        xor eax, eax
        cmp dword[rbp - 248], 0
        je objtool_LBB26_1475
objtool_LBB26_1404:
        push 4
        pop rdi
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_13
        push 1
        pop r12
        mov ebx, r12d
objtool_LBB26_1406:
        cmp ebx, dword[rbp - 88]
        ja objtool_LBB26_1450
        mov rcx, qword[coff_index]
        mov eax, ebx
        mov ecx, dword[rcx + 4*rax]
        test ecx, ecx
        je objtool_LBB26_1409
        mov rdx, qword[result_bytes]
        add rdx, qword[rbp - 584]
        imul edi, ecx, 40
        add edi, -40
        add rdi, rdx
        mov rcx, qword[names]
        mov rdx, qword[rcx + 8*rax]
        xor esi, esi
        mov ecx, r14d
        mov r8d, r12d
        call coff_put_name
        test eax, eax
        je objtool_LBB26_13
objtool_LBB26_1409:
        inc ebx
        jmp objtool_LBB26_1406
objtool_LBB26_1410:
        xor eax, eax
objtool_LBB26_1411:
        cmp qword[rbp - 48], rax
        je objtool_LBB26_1445
        lea rcx, [additions]
        cmp qword[rax + rcx + 16], 0
        je objtool_LBB26_1414
        lea rcx, [additions]
        cmp dword[rax + rcx + 40], -1
        jne objtool_LBB26_1415
        jmp objtool_LBB26_1449
objtool_LBB26_1414:
        lea rcx, [additions]
        mov rsi, qword[rbp - 152]
        mov dword[rax + rcx + 44], esi
        mov ecx, dword[rax + rcx + 32]
        and ecx, -16
        xor edx, edx
        cmp ecx, 32
        sete dl
        lea esi, [rsi + 2*rdx]
        inc esi
        mov qword[rbp - 152], rsi
objtool_LBB26_1415:
        add rax, 56
        jmp objtool_LBB26_1411
objtool_LBB26_1416:
        mov eax, dword[rbp - 80]
        mov rcx, qword[rbp - 272]
        mov dword[rcx + 20], eax
        mov eax, dword[used]
        mov rcx, qword[rbp - 264]
        sub eax, dword[rcx + 16]
        mov dword[rcx + 20], eax
objtool_LBB26_1417:
        mov eax, dword[original_count]
        cmp qword[rbp - 224], rax
        jae objtool_LBB26_1528
        mov rdi, qword[source_bytes]
        mov eax, dword[coff_header]
        add rax, rdi
        imul ecx, dword[rbp - 224], 40
        mov rdx, 4294967296
        add edx, ecx
        add edx, -40
        and edx, -8
        add rdx, rax
        mov esi, dword[input_size]
        mov ecx, dword[rbp - 64]
        lea r8, [rbp - 576]
        lea r9, [rbp - 312]
        call relocation_table
        test eax, eax
        je objtool_LBB26_414
        imul rbx, qword[rbp - 224], 40
        mov rax, qword[rbp - 168]
        cmp dword[rax + rbx + 4], 8
        jne objtool_LBB26_1421
        cmp dword[rbp - 312], 0
        je objtool_LBB26_1443
        jmp objtool_LBB26_414
objtool_LBB26_1421:
        mov rax, qword[rbp - 168]
        mov edi, dword[rax + rbx + 20]
        mov esi, dword[rax + rbx + 32]
        call reserve
        test eax, eax
        js objtool_LBB26_414
        mov rcx, qword[rbp - 168]
        lea rdx, [rcx + rbx]
        add rdx, 20
        mov dword[rdx - 4], eax
        mov edi, eax
        add rdi, qword[result_bytes]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 224]
        mov rsi, qword[rax + 8*rcx]
        mov qword[rbp - 80], rdx
        mov edx, dword[rdx]
        mov qword[rbp - 144], rdi
        call memcpy
        mov ecx, dword[rbp - 312]
        mov rax, rcx
        mov qword[rbp - 72], rcx
        test rcx, rcx
        je objtool_LBB26_1443
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 224]
        mov ebx, dword[rax + 4*rcx]
        mov rax, qword[rbp - 72]
        lea rdi, [8*rax]
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_414
        imul rcx, rbx, 40
        mov rdx, qword[rbp - 168]
        mov dword[rdx + rcx + 16], eax
        mov rdx, qword[new_symbols]
        mov rsi, qword[rbp - 80]
        mov esi, dword[rsi]
        add esi, 7
        shr esi, 3
        xor edi, edi
objtool_LBB26_1425:
        cmp rsi, rdi
        je objtool_LBB26_1427
        mov byte[rdx + rdi], 0
        inc rdi
        jmp objtool_LBB26_1425
objtool_LBB26_1427:
        mov esi, dword[rbp - 576]
        add rsi, qword[source_bytes]
        mov rdi, qword[sym_index]
        mov qword[rbp - 112], rdi
        mov eax, eax
        add rax, qword[result_bytes]
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 168]
        add rax, rcx
        add rax, 20
        mov qword[rbp - 96], rax
        xor r9d, r9d
objtool_LBB26_1428:
        cmp r9, qword[rbp - 72]
        je objtool_LBB26_1443
        imul ecx, r9d, 10
        movzx r10d, word[rsi + rcx + 8]
        test r10d, r10d
        je objtool_LBB26_1442
        mov r8d, dword[rsi + rcx]
        mov r11d, dword[rsi + rcx + 4]
        cmp r10d, 20
        je objtool_LBB26_1432
        cmp r10d, 6
        jne objtool_LBB26_414
objtool_LBB26_1432:
        cmp r11d, dword[rbp - 56]
        jae objtool_LBB26_414
        mov rax, qword[rbp - 112]
        cmp dword[rax + 4*r11], 0
        je objtool_LBB26_414
        lea rcx, [r8 + 4]
        mov rax, qword[rbp - 80]
        mov edi, dword[rax]
        cmp rcx, rdi
        ja objtool_LBB26_414
        lea edi, [r8 + 4]
        mov r13d, r8d
objtool_LBB26_1436:
        cmp r13d, edi
        jae objtool_LBB26_1439
        mov ecx, r13d
        and cl, 7
        push 1
        pop rbx
        shl ebx, cl
        mov ecx, r13d
        shr ecx, 3
        movzx eax, byte[rdx + rcx]
        mov r12d, r13d
        and r12d, 7
        bt eax, r12d
        jb objtool_LBB26_414
        or bl, al
        mov byte[rdx + rcx], bl
        inc r13d
        jmp objtool_LBB26_1436
objtool_LBB26_1439:
        cmp r10w, 20
        jne objtool_LBB26_1441
        mov rax, qword[rbp - 144]
        add dword[rax + r8], -4
objtool_LBB26_1441:
        mov r12, qword[rbp - 96]
        mov ecx, dword[r12]
        mov rdi, qword[rbp - 120]
        mov dword[rdi + rcx], r8d
        mov rax, qword[rbp - 112]
        mov ebx, dword[rax + 4*r11]
        cmp r10w, 6
        sete al
        mov r8b, 2
        sub r8b, al
        mov byte[rdi + rcx + 4], r8b
        mov byte[rdi + rcx + 5], bl
        mov byte[rdi + rcx + 6], bh
        shr ebx, 16
        mov byte[rdi + rcx + 7], bl
        add dword[r12], 8
objtool_LBB26_1442:
        inc r9
        jmp objtool_LBB26_1428
objtool_LBB26_1443:
        inc qword[rbp - 224]
        jmp objtool_LBB26_1417
objtool_LBB26_1444:
        mov rcx, qword[rbp - 152]
        dec ecx
        cmp byte[r14 + rcx], 0
        jne objtool_LBB26_13
        jmp objtool_LBB26_1286
objtool_LBB26_1445:
        cmp dword[stride], 0
        je objtool_LBB26_1456
        cmp dword[rbp - 152], 0
        je objtool_LBB26_1456
        lea rax, [objtool_L_str_312]
        jmp objtool_LBB26_1448
objtool_LBB26_1449:
        lea rax, [objtool_L_str_311]
        jmp objtool_LBB26_1063
objtool_LBB26_1450:
        mov rax, qword[result_bytes]
        mov ecx, dword[rbp - 168]
        mov ebx, ecx
objtool_LBB26_1451:
        cmp ebx, r14d
        jae objtool_LBB26_1474
        mov ecx, ebx
        lea r12, [rax + rcx]
        cmp dword[rax + rcx], 0
        jne objtool_LBB26_1455
        mov edx, dword[r12 + 4]
        add rdx, qword[rbp - 144]
        mov rdi, r12
        xor esi, esi
        mov ecx, r14d
        xor r8d, r8d
        call coff_put_name
        test eax, eax
        je objtool_LBB26_13
        mov rax, qword[result_bytes]
objtool_LBB26_1455:
        movzx ecx, byte[r12 + 17]
        imul ecx, ecx, 18
        add ebx, ecx
        add ebx, 18
        jmp objtool_LBB26_1451
objtool_LBB26_1456:
        cmp byte[extract_symbol], 0
        je objtool_LBB26_1503
objtool_LBB26_1457:
        mov rax, qword[rbp - 152]
        imul eax, dword[rbp - 72]
        mov qword[rbp - 48], rax
        lea edi, [rax + 4]
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_639
        mov r15d, eax
        mov rbx, qword[result_bytes]
        mov rcx, qword[rbp - 88]
        mov edx, eax
        mov byte[rbx + rcx], dl
        mov byte[rbx + rcx + 1], dh
        shr eax, 16
        mov byte[rbx + rcx + 2], al
        mov eax, r15d
        mov esi, r15d
        shr eax, 24
        mov byte[rbx + rcx + 3], al
        mov rdx, qword[rbp - 152]
        mov byte[rbx + rcx + 4], dl
        mov byte[rbx + rcx + 5], dh
        mov eax, edx
        shr eax, 16
        mov byte[rbx + rcx + 6], al
        mov eax, edx
        shr eax, 24
        mov byte[rbx + rcx + 7], al
        mov rax, qword[rbp - 48]
        add eax, r15d
        mov qword[rbp - 48], rax
        push 1
        pop r13
        mov r12d, dword[original_count]
objtool_LBB26_1459:
        mov eax, r12d
        cmp r13, rax
        jae objtool_LBB26_1529
        mov rax, qword[coff_index]
        mov eax, dword[rax + 4*r13]
        test eax, eax
        je objtool_LBB26_1473
        mov ecx, dword[coff_header]
        add rbx, rcx
        imul r14d, eax, 40
        add r14d, -40
        add r14, rbx
        mov rbx, r13
        mov edi, ebx
        call prefix_for
        mov rcx, qword[names]
        mov rdx, qword[rcx + 8*r13]
        mov rdi, r14
        mov rsi, rax
        mov rcx, qword[rbp - 48]
        push 1
        pop r8
        call coff_put_name
        test eax, eax
        je objtool_LBB26_639
        mov r12d, dword[original_count]
        mov rbx, qword[result_bytes]
        mov esi, dword[used]
        mov ecx, dword[coff_header]
        add ecx, dword[rbp - 184]
        mov rdi, rbx
        mov rdx, r14
        lea r8, [rbp - 576]
        lea r9, [rbp - 312]
        call relocation_table
        test eax, eax
        je objtool_LBB26_639
        mov edx, dword[rbp - 312]
        mov eax, dword[rbp - 576]
        add rax, rbx
        mov rcx, qword[sym_index]
        imul rdx, rdx, 10
        xor esi, esi
objtool_LBB26_1464:
        cmp rdx, rsi
        je objtool_LBB26_1473
        cmp word[rbp - 64], 332
        sete r9b
        mov edi, esi
        and edi, -2
        movzx r8d, word[rax + rdi + 8]
        cmp r8w, 15
        setne r10b
        test r8w, r8w
        je objtool_LBB26_1472
        or r9b, r10b
        je objtool_LBB26_1472
        mov r9d, dword[rax + rdi + 4]
        cmp word[rbp - 64], 332
        jne objtool_LBB26_1470
        cmp r8w, 20
        jne objtool_LBB26_1470
        cmp r9d, -1
        je objtool_LBB26_1472
objtool_LBB26_1470:
        mov r8d, dword[rcx + 4*r9]
        cmp r8d, dword[rbp - 152]
        jae objtool_LBB26_639
        mov dword[rax + rdi + 4], r8d
objtool_LBB26_1472:
        add rsi, 10
        jmp objtool_LBB26_1464
objtool_LBB26_1473:
        inc r13
        jmp objtool_LBB26_1459
objtool_LBB26_1474:
        mov ecx, dword[used]
        sub ecx, r14d
        mov dword[rax + r14], ecx
        mov eax, dword[rbp - 168]
objtool_LBB26_1475:
        mov rsi, qword[rbp - 56]
        mov rdi, qword[rbp - 80]
        mov byte[rdi + rsi - 12], al
        mov byte[rdi + rsi - 11], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rdi + rsi - 10], cl
        shr eax, 24
        mov byte[rdi + rsi - 9], al
        sub r14d, dword[rbp - 168]
        push 18
        pop rcx
        mov eax, r14d
        xor edx, edx
        div ecx
        mov byte[rdi + rsi - 8], al
        mov byte[rdi + rsi - 7], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rdi + rsi - 6], cl
        shr eax, 24
        mov byte[rdi + rsi - 5], al
        mov edi, dword[input_size]
        sub edi, dword[rbp - 152]
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB26_13
        mov rcx, qword[result_bytes]
        mov edi, eax
        mov qword[rbp - 80], rcx
        add rdi, rcx
        mov rax, qword[rbp - 152]
        mov esi, eax
        add rsi, qword[source_bytes]
        mov edx, dword[input_size]
        sub edx, eax
        call memcpy
objtool_LBB26_1477:
        mov r15, qword[rbp - 56]
        add r15, qword[rbp - 80]
        mov r11, r15
        cmp byte[subsystem.1], 1
        jne objtool_LBB26_1479
        movzx eax, word[subsystem.0]
        mov rcx, r11
        mov word[r11 + 68], ax
objtool_LBB26_1479:
        cmp dword[major_version+8], 0
        je objtool_LBB26_1481
        movzx eax, word[major_version]
        mov rcx, r11
        mov word[r11 + 48], ax
objtool_LBB26_1481:
        cmp dword[minor_version+8], 0
        je objtool_LBB26_1483
        movzx eax, word[minor_version]
        mov rcx, r11
        mov word[r11 + 50], ax
objtool_LBB26_1483:
        xor ecx, ecx
        cmp r13w, -31132
        setne cl
        xor ecx, 3
        lea rax, [pe_memory]
        xor edx, edx
        lea rsi, [objtool_L_str_304]
        lea rdi, [objtool_L_str_303]
        mov qword[rbp - 48], rdi
        xor edi, edi
objtool_LBB26_1484:
        cmp rdx, 4
        je objtool_LBB26_1497
        mov r9d, edx
        shl r9, cl
        mov r8, r11
        mov r8d, dword[r11 + r9 + 72]
        cmp r13w, -31132
        jne objtool_LBB26_1487
        mov r10, r11
        mov r10d, dword[r11 + r9 + 76]
        shl r10, 32
        or r8, r10
objtool_LBB26_1487:
        cmp dword[rax + 8], 0
        je objtool_LBB26_1492
        mov r8, qword[rax]
        cmp r13w, -31132
        je objtool_LBB26_1490
        mov r10, r8
        shr r10, 32
        jne objtool_LBB26_13
objtool_LBB26_1490:
        mov r10, r11
        mov dword[r11 + r9 + 72], r8d
        cmp r13w, -31132
        jne objtool_LBB26_1492
        mov r10, r8
        shr r10, 32
        mov rbx, r11
        mov byte[r11 + r9 + 76], r10b
        mov r10, r8
        shr r10, 40
        mov byte[r11 + r9 + 77], r10b
        mov r10, r8
        shr r10, 48
        mov byte[r11 + r9 + 78], r10b
        mov r10, r8
        shr r10, 56
        mov byte[r11 + r9 + 79], r10b
objtool_LBB26_1492:
        test dl, 1
        jne objtool_LBB26_1494
        mov rdi, r8
        jmp objtool_LBB26_1496
objtool_LBB26_1494:
        cmp dword[rax - 8], 0
        je objtool_LBB26_1496
        cmp r8, rdi
        ja objtool_LBB26_1502
objtool_LBB26_1496:
        inc rdx
        add rax, 16
        jmp objtool_LBB26_1484
objtool_LBB26_1497:
        mov rax, r11
        and dword[r11 + 64], 0
        mov eax, dword[used]
        push 1
        pop rdx
        xor ecx, ecx
objtool_LBB26_1498:
        cmp rdx, rax
        jae objtool_LBB26_1500
        mov rsi, qword[rbp - 80]
        movzx esi, word[rsi + rdx - 1]
        add rcx, rsi
        add rdx, 2
        jmp objtool_LBB26_1498
objtool_LBB26_1500:
        test al, 1
        je objtool_LBB26_1617
        lea edx, [rax - 1]
        mov rsi, qword[rbp - 80]
        movzx edx, byte[rsi + rdx]
        jmp objtool_LBB26_1616
objtool_LBB26_1502:
        mov qword[rbp - 48], rsi
        jmp objtool_LBB26_13
objtool_LBB26_1503:
        push 1
        pop rax
        mov qword[rbp - 48], rax
objtool_LBB26_1504:
        mov eax, r12d
        cmp qword[rbp - 48], rax
        jae objtool_LBB26_1457
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 48]
        mov ebx, dword[rax + 4*rcx]
        test ebx, ebx
        je objtool_LBB26_1527
        mov rax, qword[coff_original]
        mov rcx, qword[rbp - 48]
        mov rdi, qword[rax + 8*rcx]
        lea rsi, [objtool_L_str_276]
        call ends
        test eax, eax
        je objtool_LBB26_1527
        mov eax, dword[coff_header]
        add rax, qword[result_bytes]
        mov qword[rbp - 160], rax
        imul eax, ebx, 40
        add eax, -40
        mov qword[rbp - 176], rax
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rax + 8*rcx]
        mov qword[rbp - 576], rdx
        mov rax, qword[sections]
        shl rcx, 6
        mov qword[rbp - 192], rcx
        mov r13, qword[rax + rcx + 32]
        mov qword[rbp - 80], rdx
        add r13, rdx
        cmp dword[rbp - 200], 0
        je objtool_LBB26_1509
        xor edi, edi
        push 4
        pop rsi
        call reserve
        mov dword[rbp - 136], eax
        mov r12d, dword[original_count]
        jmp objtool_LBB26_1510
objtool_LBB26_1509:
        mov rax, qword[rbp - 160]
        mov rcx, qword[rbp - 176]
        mov eax, dword[rax + rcx + 20]
        mov dword[rbp - 136], eax
objtool_LBB26_1510:
        cmp dword[rbp - 136], 0
        js objtool_LBB26_639
        mov ecx, dword[rbp - 136]
        mov r14d, ecx
        add r14, qword[result_bytes]
        mov rax, qword[sym_index]
        mov qword[rbp - 104], rax
        mov eax, dword[add_count]
        mov qword[rbp - 200], rax
        mov r15d, 67108864
        sub r15d, ecx
        xor ebx, ebx
objtool_LBB26_1512:
        cmp qword[rbp - 80], r13
        jae objtool_LBB26_1521
        lea rdi, [rbp - 576]
        mov rsi, r13
        call addrsig_next
        cmp eax, dword[rbp - 56]
        jae objtool_LBB26_639
        mov eax, eax
        mov rcx, qword[rbp - 104]
        mov eax, dword[rcx + 4*rax]
        cmp eax, -1
        je objtool_LBB26_1519
        cmp eax, -2
        je objtool_LBB26_639
objtool_LBB26_1516:
        cmp dword[rbp - 200], 0
        je objtool_LBB26_1518
        cmp ebx, r15d
        jae objtool_LBB26_639
objtool_LBB26_1518:
        mov ecx, eax
        and ecx, 127
        xor edx, edx
        cmp eax, 127
        seta dl
        shl edx, 7
        or edx, ecx
        lea ecx, [rbx + 1]
        mov esi, eax
        shr esi, 7
        mov edi, ebx
        mov byte[r14 + rdi], dl
        mov ebx, ecx
        cmp eax, 127
        mov eax, esi
        ja objtool_LBB26_1516
        jmp objtool_LBB26_1520
objtool_LBB26_1519:
        mov ecx, ebx
objtool_LBB26_1520:
        mov rax, qword[rbp - 576]
        mov qword[rbp - 80], rax
        mov ebx, ecx
        jmp objtool_LBB26_1512
objtool_LBB26_1521:
        cmp dword[rbp - 200], 0
        je objtool_LBB26_1523
        add dword[used], ebx
        jmp objtool_LBB26_1526
objtool_LBB26_1523:
        mov eax, ebx
        mov rcx, qword[sections]
        mov rdx, qword[rbp - 192]
        mov rcx, qword[rcx + rdx + 32]
        cmp rcx, rax
        jbe objtool_LBB26_1526
objtool_LBB26_1524:
        cmp rcx, rax
        je objtool_LBB26_1526
        mov byte[r14 + rax], 0
        inc rax
        jmp objtool_LBB26_1524
objtool_LBB26_1526:
        mov rsi, qword[rbp - 160]
        mov rdx, qword[rbp - 176]
        mov byte[rsi + rdx + 16], bl
        mov byte[rsi + rdx + 17], bh
        mov eax, ebx
        shr eax, 16
        mov byte[rsi + rdx + 18], al
        mov eax, ebx
        shr eax, 24
        test ebx, ebx
        mov ecx, dword[rbp - 136]
        cmove ecx, ebx
        mov byte[rsi + rdx + 19], al
        mov byte[rsi + rdx + 20], cl
        mov byte[rsi + rdx + 21], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rsi + rdx + 22], al
        shr ecx, 24
        mov byte[rsi + rdx + 23], cl
objtool_LBB26_1527:
        inc qword[rbp - 48]
        jmp objtool_LBB26_1504
objtool_LBB26_1528:
        mov qword[result_bytes], r14
        mov dword[elf32], 1
        mov rax, qword[normalize_coff32.image]
        mov qword[source_bytes], rax
        mov eax, dword[used]
        mov dword[input_size], eax
        and dword[used], 0
        xor edi, edi
        call elf_read
        mov qword[source_bytes], r15
        mov rcx, qword[rbp - 232]
        mov dword[input_size], ecx
        test eax, eax
        jne objtool_LBB26_141
        jmp objtool_LBB26_13
objtool_LBB26_1529:
        mov eax, r15d
        mov qword[rbp - 136], rax
        mov eax, dword[rbp - 48]
        mov qword[rbp - 176], rax
        xor eax, eax
objtool_LBB26_1530:
        mov qword[rbp - 64], rax
        mov rax, qword[rbp - 64]
        cmp eax, dword[rbp - 56]
        jae objtool_LBB26_1581
        mov rbx, qword[rbp - 64]
        mov rax, qword[rbp - 72]
        imul ebx, eax
        add rbx, qword[rbp - 144]
        cmp rax, 20
        jne objtool_LBB26_1533
        mov eax, dword[rbx + 12]
        jmp objtool_LBB26_1534
objtool_LBB26_1533:
        movzx eax, word[rbx + 12]
objtool_LBB26_1534:
        mov dword[rbp - 80], eax
        mov rax, qword[rbp - 128]
        movzx eax, byte[rbx + rax]
        mov qword[rbp - 88], rax
        mov rax, qword[sym_index]
        mov ecx, dword[rbp - 64]
        mov eax, dword[rax + 4*rcx]
        cmp eax, dword[rbp - 152]
        jae objtool_LBB26_1578
        mov rdi, rax
        mov rax, qword[rbp - 120]
        mov r15b, byte[rbx + rax]
        mov r13, qword[result_bytes]
        mov rax, qword[rbp - 136]
        add rax, r13
        mov rcx, qword[rbp - 72]
        imul edi, ecx
        add rdi, rax
        mov r12, qword[rbp - 88]
        lea edx, [r12 + 1]
        imul edx, ecx
        mov qword[rbp - 104], rdi
        mov rsi, rbx
        call memcpy
        mov rdi, rbx
        mov rsi, qword[rbp - 112]
        mov rdx, qword[rbp - 96]
        lea rcx, [rbp - 576]
        call coff_symbol
        mov rbx, rax
        mov rdi, rax
        call output_name
        mov r14, rax
        test r12d, r12d
        setne al
        mov byte[rbp - 160], r15b
        cmp r15b, 3
        sete cl
        and cl, al
        mov eax, dword[rbp - 80]
        mov qword[rbp - 184], rax
        mov byte[rbp - 200], cl
        cmp cl, 1
        jne objtool_LBB26_1541
        cmp qword[symbol_prefix], 0
        jne objtool_LBB26_1541
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        jne objtool_LBB26_1541
        mov rax, qword[coff_original]
        mov rcx, qword[rbp - 184]
        mov rsi, qword[rax + 8*rcx]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB26_1541
        mov rax, qword[names]
        mov rcx, qword[rbp - 184]
        mov r14, qword[rax + 8*rcx]
        mov edi, dword[rbp - 80]
        call prefix_for
        cmp byte[short_coff_sections], 1
        jne objtool_LBB26_1579
        mov eax, dword[coff_header]
        add r13, rax
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 184]
        imul esi, dword[rax + 4*rcx], 40
        add esi, -40
        add rsi, r13
        mov rdi, qword[rbp - 104]
        push 8
        pop rdx
        call memcpy
        jmp objtool_LBB26_1544
objtool_LBB26_1541:
        xor esi, esi
objtool_LBB26_1542:
        test r14, r14
        je objtool_LBB26_639
        mov rdi, qword[rbp - 104]
        mov rdx, r14
        mov rcx, qword[rbp - 48]
        xor r8d, r8d
        call coff_put_name
        test eax, eax
        je objtool_LBB26_639
objtool_LBB26_1544:
        mov r14d, dword[add_count]
        test r14, r14
        je objtool_LBB26_1553
        mov rsi, qword[result_bytes]
        add rsi, qword[rbp - 176]
        mov edx, dword[used]
        sub edx, dword[rbp - 48]
        mov rdi, qword[rbp - 104]
        lea rcx, [rbp - 576]
        call coff_symbol
        test rax, rax
        je objtool_LBB26_639
        mov rbx, rax
        mov r13, rax
        add r13, 6
        imul r15, r14, 56
        xor r12d, r12d
objtool_LBB26_1547:
        cmp r15, r12
        je objtool_LBB26_1553
        lea rax, [additions]
        mov r14, qword[r12 + rax]
        mov rdi, rbx
        mov rsi, r14
        call same
        test eax, eax
        jne objtool_LBB26_1580
        lea rax, [additions]
        mov eax, dword[r12 + rax + 32]
        and eax, -16
        cmp eax, 32
        jne objtool_LBB26_1552
        mov rdi, rbx
        lea rsi, [objtool_L_str_308]
        call starts
        test eax, eax
        je objtool_LBB26_1552
        mov rdi, r13
        mov rsi, r14
        call same
        test eax, eax
        jne objtool_LBB26_1580
objtool_LBB26_1552:
        add r12, 56
        jmp objtool_LBB26_1547
objtool_LBB26_1553:
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 104]
        lea rbx, [rcx + rax]
        cmp byte[rbp - 88], 0
        je objtool_LBB26_1557
        cmp byte[rbp - 160], 105
        jne objtool_LBB26_1557
        mov rax, qword[sym_index]
        mov ecx, dword[rbx]
        mov eax, dword[rax + 4*rcx]
        cmp eax, dword[rbp - 152]
        jae objtool_LBB26_639
        mov dword[rbx], eax
objtool_LBB26_1557:
        cmp dword[rbp - 80], 0
        je objtool_LBB26_1578
        mov r14d, dword[original_count]
        cmp dword[rbp - 80], r14d
        jae objtool_LBB26_1578
        mov r12, qword[coff_index]
        mov rax, qword[rbp - 184]
        mov eax, dword[r12 + 4*rax]
        cmp dword[rbp - 72], 20
        jne objtool_LBB26_1561
        mov ecx, eax
        shr ecx, 16
        mov rdx, qword[rbp - 104]
        mov byte[rdx + 14], cl
        mov ecx, eax
        shr ecx, 24
        mov byte[rdx + 15], cl
objtool_LBB26_1561:
        mov rcx, qword[rbp - 104]
        mov word[rcx + 12], ax
        cmp byte[rbp - 200], 0
        je objtool_LBB26_1578
        cmp byte[extract_symbol], 1
        jne objtool_LBB26_1566
        push -12
        pop rax
objtool_LBB26_1564:
        test rax, rax
        je objtool_LBB26_1568
        mov byte[rbx + rax + 12], 0
        inc rax
        jmp objtool_LBB26_1564
objtool_LBB26_1566:
        mov r15d, dword[coff_header]
        add r15, qword[result_bytes]
        mov rcx, qword[rbp - 184]
        imul eax, dword[r12 + 4*rcx], 40
        add eax, -40
        movzx eax, word[rax + r15 + 32]
        mov word[rbx + 4], ax
        mov rax, qword[coff_original]
        mov rdi, qword[rax + 8*rcx]
        lea rsi, [objtool_L_str_276]
        call ends
        test eax, eax
        je objtool_LBB26_1568
        mov rax, qword[rbp - 184]
        imul eax, dword[r12 + 4*rax], 40
        add eax, -40
        mov eax, dword[r15 + rax + 16]
        mov byte[rbx], al
        mov byte[rbx + 1], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rbx + 2], cl
        shr eax, 24
        mov byte[rbx + 3], al
        and dword[rbx + 8], 0
objtool_LBB26_1568:
        movzx eax, word[rbx + 12]
        cmp dword[rbp - 72], 20
        jne objtool_LBB26_1570
        movzx ecx, word[rbx + 16]
        shl ecx, 16
        or eax, ecx
objtool_LBB26_1570:
        mov cl, byte[rbx + 14]
        cmp cl, 5
        je objtool_LBB26_1572
        cmp eax, dword[rbp - 80]
        jne objtool_LBB26_1578
objtool_LBB26_1572:
        test eax, eax
        je objtool_LBB26_639
        cmp eax, r14d
        jae objtool_LBB26_639
        cmp eax, dword[rbp - 80]
        sete dl
        cmp cl, 5
        sete sil
        mov eax, eax
        mov ecx, dword[r12 + 4*rax]
        test ecx, ecx
        je objtool_LBB26_639
        and sil, dl
        jne objtool_LBB26_639
        mov word[rbx + 12], cx
        cmp dword[rbp - 72], 20
        jne objtool_LBB26_1578
        movzx eax, word[r12 + 4*rax + 2]
        mov word[rbx + 16], ax
objtool_LBB26_1578:
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 88]
        add eax, ecx
        inc eax
        jmp objtool_LBB26_1530
objtool_LBB26_1579:
        mov rsi, rax
        jmp objtool_LBB26_1542
objtool_LBB26_1580:
        lea rax, [objtool_L_str_313]
        jmp objtool_LBB26_1063
objtool_LBB26_1581:
        mov eax, dword[coff_width]
        lea ecx, [rax - 2]
        mov qword[rbp - 104], rcx
        lea ecx, [rax - 1]
        mov qword[rbp - 184], rcx
        mov qword[rbp - 120], rax
        add rax, rax
        mov qword[rbp - 152], rax
        xor eax, eax
        mov qword[rbp - 144], rax
objtool_LBB26_1582:
        mov eax, dword[add_count]
        mov rdi, qword[result_bytes]
        cmp qword[rbp - 144], rax
        jae objtool_LBB26_1613
        mov rax, qword[rbp - 136]
        add rax, rdi
        imul rsi, qword[rbp - 144], 56
        lea rcx, [additions]
        mov rdx, rsi
        mov qword[rbp - 112], rsi
        add rcx, rsi
        add rcx, 44
        mov ebx, dword[rcx]
        mov rdx, qword[rbp - 120]
        imul ebx, edx
        add rbx, rax
        mov qword[rbp - 96], rcx
        mov eax, dword[rcx - 12]
        and eax, -16
        xor ecx, ecx
        cmp eax, 32
        sete cl
        lea eax, [2*rcx + 1]
        imul eax, edx
        xor ecx, ecx
objtool_LBB26_1584:
        cmp rax, rcx
        je objtool_LBB26_1586
        mov byte[rbx + rcx], 0
        inc rcx
        jmp objtool_LBB26_1584
objtool_LBB26_1586:
        lea rax, [additions]
        mov rcx, qword[rbp - 112]
        mov r13, qword[rcx + rax + 8]
        test r13, r13
        je objtool_LBB26_1602
        mov eax, dword[original_count]
        mov qword[rbp - 72], rax
        mov rax, qword[coff_index]
        mov qword[rbp - 56], rax
        mov eax, dword[coff_header]
        add rax, rdi
        mov qword[rbp - 88], rax
        add rdi, qword[rbp - 176]
        mov qword[rbp - 128], rdi
        lea rax, [additions]
        mov rcx, qword[rbp - 112]
        add rax, rcx
        add rax, 24
        mov qword[rbp - 80], rax
        mov dword[rbp - 64], 0
        push 1
        pop r12
objtool_LBB26_1588:
        cmp r12, qword[rbp - 72]
        jae objtool_LBB26_1605
        mov rax, qword[rbp - 56]
        mov eax, dword[rax + 4*r12]
        test eax, eax
        je objtool_LBB26_1601
        imul eax, eax, 40
        add eax, -40
        mov rcx, qword[rbp - 88]
        lea r15, [rcx + rax]
        cmp byte[rcx + rax], 47
        jne objtool_LBB26_1595
        xor ecx, ecx
        push 1
        pop rax
objtool_LBB26_1592:
        cmp rax, 8
        je objtool_LBB26_1596
        movzx edx, byte[r15 + rax]
        test edx, edx
        je objtool_LBB26_1596
        imul ecx, ecx, 10
        add ecx, edx
        add ecx, -48
        inc rax
        jmp objtool_LBB26_1592
objtool_LBB26_1595:
        lea r14, [rbp - 576]
        mov rdi, r14
        mov rsi, r15
        push 8
        pop rdx
        call memcpy
        mov byte[rbp - 568], 0
        mov rsi, r14
        jmp objtool_LBB26_1597
objtool_LBB26_1596:
        mov esi, ecx
        add rsi, qword[rbp - 128]
objtool_LBB26_1597:
        mov rdi, r13
        call same
        test eax, eax
        je objtool_LBB26_1601
        cmp dword[rbp - 64], 0
        jne objtool_LBB26_1612
        mov eax, dword[r15 + 16]
        mov rcx, qword[rbp - 80]
        cmp qword[rcx], rax
        ja objtool_LBB26_1612
        mov rax, qword[rbp - 56]
        mov eax, dword[rax + 4*r12]
        mov dword[rbp - 64], eax
objtool_LBB26_1601:
        inc r12
        jmp objtool_LBB26_1588
objtool_LBB26_1602:
        lea rax, [additions]
        mov rcx, qword[rbp - 112]
        mov rax, qword[rcx + rax + 24]
        mov rcx, rax
        shr rcx, 32
        push -1
        pop rcx
        mov dword[rbp - 64], ecx
        je objtool_LBB26_1606
        cmp rax, -2147483648
        jb objtool_LBB26_1614
        lea rax, [additions]
        mov rcx, qword[rbp - 112]
        cmp dword[rcx + rax + 48], 0
        push -1
        pop rax
        mov dword[rbp - 64], eax
        jne objtool_LBB26_1606
        jmp objtool_LBB26_1614
objtool_LBB26_1605:
        cmp dword[rbp - 64], 0
        je objtool_LBB26_1615
objtool_LBB26_1606:
        lea rax, [additions]
        mov rcx, qword[rbp - 112]
        lea r15, [rax + rcx]
        mov rdx, qword[r15]
        mov rdi, rbx
        xor esi, esi
        mov rcx, qword[rbp - 48]
        xor r8d, r8d
        call coff_put_name
        test eax, eax
        je objtool_LBB26_639
        mov rax, qword[rbp - 96]
        mov eax, dword[rax - 12]
        mov ecx, eax
        and ecx, 15
        xor r14d, r14d
        cmp ecx, 2
        sete r14b
        shl r14d, 5
        and eax, -16
        cmp eax, 32
        jne objtool_LBB26_1609
        mov rdx, qword[rbp - 120]
        mov byte[rbx + rdx - 4], r14b
        mov byte[rbx + rdx - 3], 0
        mov rax, qword[rbp - 104]
        mov byte[rbx + rax], 105
        mov rax, qword[rbp - 184]
        mov byte[rbx + rax], 1
        mov rax, qword[rbp - 96]
        mov eax, dword[rax]
        add eax, 2
        mov byte[rbx + rdx], al
        mov byte[rbx + rdx + 1], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rbx + rdx + 2], cl
        shr eax, 24
        mov byte[rbx + rdx + 3], al
        mov dword[rbx + rdx + 4], 3
        add rbx, qword[rbp - 152]
        mov rdx, qword[r15]
        mov rdi, rbx
        lea rsi, [objtool_L_str_308]
        mov rcx, qword[rbp - 48]
        xor r8d, r8d
        call coff_put_name
        test eax, eax
        je objtool_LBB26_639
objtool_LBB26_1609:
        lea rax, [additions]
        mov rcx, qword[rbp - 112]
        mov eax, dword[rcx + rax + 24]
        mov dword[rbx + 8], eax
        cmp dword[rbp - 120], 20
        jne objtool_LBB26_1611
        mov ecx, dword[rbp - 64]
        mov eax, ecx
        shr eax, 16
        mov byte[rbx + 14], al
        mov eax, ecx
        shr eax, 24
        mov byte[rbx + 15], al
objtool_LBB26_1611:
        mov eax, dword[rbp - 64]
        mov word[rbx + 12], ax
        mov rax, qword[rbp - 120]
        mov byte[rbx + rax - 4], r14b
        mov byte[rbx + rax - 3], 0
        mov rax, qword[rbp - 96]
        mov eax, dword[rax - 12]
        and eax, -16
        cmp eax, 16
        sete al
        xor al, 3
        mov rcx, qword[rbp - 104]
        mov byte[rbx + rcx], al
        inc qword[rbp - 144]
        jmp objtool_LBB26_1582
objtool_LBB26_1612:
        lea rax, [objtool_L_str_314]
        jmp objtool_LBB26_1063
objtool_LBB26_1613:
        mov eax, dword[used]
        sub eax, dword[rbp - 48]
        mov rcx, qword[rbp - 176]
        mov dword[rdi + rcx], eax
        jmp objtool_LBB26_242
objtool_LBB26_1614:
        lea rax, [objtool_L_str_316]
        jmp objtool_LBB26_1063
objtool_LBB26_1615:
        lea rax, [objtool_L_str_315]
        jmp objtool_LBB26_1063
objtool_LBB26_1616:
        add rcx, rdx
objtool_LBB26_1617:
        cmp rcx, 65536
        jb objtool_LBB26_1619
        mov rdx, rcx
        shr rdx, 16
        movzx ecx, cx
        jmp objtool_LBB26_1616
objtool_LBB26_1619:
        add ecx, eax
        mov dword[r11 + 64], ecx
        jmp objtool_LBB26_242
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
big_object:
        xor eax, eax
        cmp dword[input_size], 6
        jb objtool_LBB29_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[source_bytes]
        cmp dword[rcx], -65536
        jne objtool_LBB29_3
        xor eax, eax
        cmp word[rcx + 4], 2
        setae al
objtool_LBB29_3:
        pop rbp
objtool_LBB29_4:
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
        je objtool_LBB30_1
        cmp r14, r15
        je objtool_LBB30_7
        push 48
        pop rdx
        mov rdi, r14
        mov rsi, r15
        call memcpy
        jmp objtool_LBB30_7
objtool_LBB30_1:
        xor eax, eax
objtool_LBB30_2:
        cmp rax, 48
        je objtool_LBB30_4
        mov byte[r14 + rax], 32
        inc rax
        jmp objtool_LBB30_2
objtool_LBB30_4:
        mov byte[r14], 47
objtool_LBB30_7:
        test r15, r15
        je objtool_LBB30_9
        test byte[deterministic], 1
        je objtool_LBB30_13
objtool_LBB30_9:
        xor eax, eax
objtool_LBB30_10:
        cmp rax, 32
        je objtool_LBB30_12
        mov byte[r14 + rax + 16], 32
        inc rax
        jmp objtool_LBB30_10
objtool_LBB30_12:
        mov al, 48
        mov byte[r14 + 34], al
        mov byte[r14 + 28], al
        mov byte[r14 + 16], al
        lea rdi, [r14 + 40]
        lea rsi, [objtool_L_str_234]
        push 6
        pop rdx
        call memcpy
objtool_LBB30_13:
        lea rdi, [r14 + 48]
        xor eax, eax
objtool_LBB30_14:
        cmp rax, 10
        je objtool_LBB30_16
        mov byte[rdi + rax], 32
        inc rax
        jmp objtool_LBB30_14
objtool_LBB30_16:
        mov word[r14 + 58], 2656
        test bl, 1
        je objtool_LBB30_18
        lea eax, [rbx + 60]
        mov byte[r14 + rax], 10
objtool_LBB30_18:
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
        jb objtool_LBB34_18
        mov ecx, esi
        cmp byte[rdi + rcx - 1], 47
        jne objtool_LBB34_2
objtool_LBB34_18:
        pop rbp
        ret
objtool_LBB34_2:
        xor edx, edx
objtool_LBB34_3:
        cmp edx, esi
        jae objtool_LBB34_17
        mov r8d, edx
objtool_LBB34_5:
        cmp rcx, r8
        je objtool_LBB34_13
        mov r9b, byte[rdi + r8]
        cmp r9b, 47
        je objtool_LBB34_12
        xor eax, eax
        cmp r9b, 32
        jb objtool_LBB34_18
        cmp r9b, 58
        je objtool_LBB34_18
        movzx r9d, r9b
        cmp r9d, 92
        je objtool_LBB34_18
        cmp r9d, 127
        je objtool_LBB34_18
        inc r8
        jmp objtool_LBB34_5
objtool_LBB34_13:
        xor eax, eax
        mov r8d, ecx
        jmp objtool_LBB34_14
objtool_LBB34_12:
        cmp r8, rcx
        setb al
objtool_LBB34_14:
        cmp r8d, edx
        je objtool_LBB34_17
        lea r9d, [r8 - 1]
        movzx r9d, byte[rdi + r9]
        cmp r9d, 46
        je objtool_LBB34_19
        cmp r9d, 32
        jne objtool_LBB34_20
        jmp objtool_LBB34_17
objtool_LBB34_19:
        lea r9d, [rdx + 1]
        cmp r8d, r9d
        sete r9b
        and al, r9b
        cmp al, 1
        jne objtool_LBB34_17
objtool_LBB34_20:
        inc r8d
        mov edx, r8d
        jmp objtool_LBB34_3
objtool_LBB34_17:
        xor eax, eax
        cmp edx, esi
        setae al
        jmp objtool_LBB34_18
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
        mov r14d, dword[archive+44]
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
        mov esi, dword[archive+40]
        lea rcx, [archive]
        mov eax, esi
objtool_LBB37_1:
        cmp edx, eax
        jae objtool_LBB37_5
        lea r8d, [rax + rdx]
        shr r8d, 1
        imul r9, r8, 40
        cmp dword[r9 + rcx + 80], edi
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
        imul rdx, rdx, 40
        cmp dword[rdx + rcx + 80], edi
        jne objtool_LBB37_8
        mov byte[rdx + rcx + 117], 1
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
        lea rsi, [objtool_L_str_231]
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
elf_read:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        mov r15d, dword[elf32]
        test r15d, r15d
        sete cl
        push 64
        pop rax
        push 52
        pop rbx
        cmove ebx, eax
        push 40
        pop r13
        cmove r13d, eax
        mov r12d, dword[input_size]
        cmp r12d, ebx
        jae objtool_LBB47_2
objtool_LBB47_1:
        xor r14d, r14d
objtool_LBB47_36:
        mov eax, r14d
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB47_2:
        mov dword[rbp - 48], edi
        mov byte[rbp - 104], cl
        mov r14, qword[source_bytes]
        test r15d, r15d
        je objtool_LBB47_8
        lea rsi, [objtool_L_str_273]
        mov rdi, r14
        call starts
        test eax, eax
        je objtool_LBB47_1
        cmp word[r14 + 18], 3
        jne objtool_LBB47_1
        mov dword[rbp - 56], r15d
        push 1
        pop rax
        mov byte[rbp - 240], 0
objtool_LBB47_6:
        mov byte[rbp + rax - 240], 0
        inc rax
        cmp rax, 16
        jne objtool_LBB47_6
        movzx eax, word[r14 + 16]
        mov word[rbp - 224], ax
        mov word[rbp - 222], 3
        mov eax, dword[r14 + 20]
        mov dword[rbp - 220], eax
        movsd xmm0, qword[r14 + 24]
        xorps xmm1, xmm1
        unpcklps xmm0, xmm1
        movups dqword[rbp - 216], xmm0
        mov eax, dword[r14 + 32]
        mov qword[rbp - 200], rax
        mov eax, dword[r14 + 36]
        mov dword[rbp - 192], eax
        mov rax, qword[r14 + 40]
        mov qword[rbp - 188], rax
        mov eax, dword[r14 + 48]
        mov dword[rbp - 180], eax
        movups xmm0, dqword[rbp - 240]
        movups dqword[hdr], xmm0
        movups xmm0, dqword[rbp - 224]
        movups dqword[hdr+16], xmm0
        movups xmm0, dqword[rbp - 208]
        movups dqword[hdr+32], xmm0
        movups xmm0, dqword[rbp - 192]
        movups dqword[hdr+48], xmm0
        lea rdi, [hdr]
        push 16
        pop rdx
        mov rsi, r14
        call memcpy
        jmp objtool_LBB47_10
objtool_LBB47_8:
        mov dword[rbp - 56], r15d
        lea r15, [hdr]
        push 64
        pop rdx
        mov rdi, r15
        mov rsi, r14
        call memcpy
        lea rsi, [objtool_L_str_263]
        mov rdi, r15
        call starts
        test eax, eax
        je objtool_LBB47_1
        cmp word[hdr+18], 62
        jne objtool_LBB47_1
objtool_LBB47_10:
        movzx edi, word[hdr+16]
        mov eax, edi
        and eax, -2
        mov r8b, byte[extract_symbol]
        mov r15d, dword[output_format]
        cmp ax, 2
        jne objtool_LBB47_42
        test r8b, 1
        jne objtool_LBB47_42
        cmp r15d, 1
        je objtool_LBB47_42
        mov byte[rbp - 64], r8b
        mov qword[rbp - 72], rdi
        call dump_only
        mov ecx, eax
        xor ecx, 1
        mov dword[linked_image], ecx
        test eax, eax
        je objtool_LBB47_15
        mov rdi, qword[rbp - 72]
        mov r8b, byte[rbp - 64]
        jmp objtool_LBB47_43
objtool_LBB47_42:
        and dword[linked_image], 0
        xor ecx, ecx
objtool_LBB47_43:
        cmp dword[hdr+20], 1
        jne objtool_LBB47_1
        movzx eax, word[hdr+52]
        cmp ebx, eax
        jne objtool_LBB47_1
        movzx eax, word[hdr+58]
        cmp r13d, eax
        jne objtool_LBB47_1
        cmp word[hdr+60], -257
        ja objtool_LBB47_1
        mov rax, qword[hdr+40]
        mov edx, ebx
        cmp rax, rdx
        jb objtool_LBB47_1
        xor edx, edx
        mov sil, byte[rbp - 104]
        mov dl, sil
        lea ebx, [4*rdx + 4]
        lea r14d, [rbx - 1]
        test eax, r14d
        jne objtool_LBB47_1
        mov qword[rbp - 48], rdx
        sub r12, rax
        jb objtool_LBB47_1
        mov r13d, r13d
        cmp r12, r13
        jb objtool_LBB47_1
        cmp di, 1
        sete al
        or al, r8b
        test al, 1
        jne objtool_LBB47_55
        test ecx, ecx
        jne objtool_LBB47_55
        mov qword[rbp - 104], r13
        mov r13d, r8d
        mov r12, rdi
        call dump_only
        test eax, eax
        sete al
        cmp r15d, 1
        setne cl
        lea edx, [r12 - 4]
        cmp dx, -2
        jb objtool_LBB47_1
        mov rdi, r12
        and al, cl
        mov r8d, r13d
        mov r13, qword[rbp - 104]
        jne objtool_LBB47_1
objtool_LBB47_55:
        mov qword[rbp - 104], r14
        cmp di, 1
        sete al
        not r8b
        or r8b, al
        test r8b, 1
        jne objtool_LBB47_59
        cmp di, 2
        jne objtool_LBB47_1
        cmp dword[address_count], 0
        jne objtool_LBB47_1
        cmp byte[section_adjust+8], 0
        mov r14d, 0
        jne objtool_LBB47_36
objtool_LBB47_59:
        lea r15, [rbp - 304]
        xor r14d, r14d
        mov rdi, r15
        xor esi, esi
        call elf_section
        cmp dword[r15 + 4], 0
        jne objtool_LBB47_36
        movzx eax, word[hdr+60]
        mov dword[sec_count], eax
        mov rcx, qword[rbp - 272]
        test eax, eax
        je objtool_LBB47_61
        test rcx, rcx
        jne objtool_LBB47_36
        jmp objtool_LBB47_64
objtool_LBB47_15:
        cmp dword[rbp - 48], 0
        je objtool_LBB47_1
        cmp r15d, 3
        je objtool_LBB47_1
        cmp r15d, 8
        je objtool_LBB47_1
        cmp dword[address_count], 0
        jne objtool_LBB47_1
        cmp byte[section_adjust+8], 0
        jne objtool_LBB47_1
        cmp byte[start_set], 0
        jne objtool_LBB47_1
        cmp byte[start_adjust+8], 0
        jne objtool_LBB47_1
        cmp dword[reverse_group], 0
        jne objtool_LBB47_1
        cmp dword[stride], 0
        jne objtool_LBB47_1
        test byte[padding], 1
        jne objtool_LBB47_1
        test byte[only], 1
        jne objtool_LBB47_1
        cmp dword[dwo], 2
        je objtool_LBB47_1
        cmp dword[add_count], 0
        jne objtool_LBB47_1
        cmp qword[symbol_prefix], 0
        jne objtool_LBB47_1
        cmp qword[section_prefix], 0
        jne objtool_LBB47_1
        cmp qword[alloc_prefix], 0
        jne objtool_LBB47_1
        test byte[elf_rules], 1
        jne objtool_LBB47_1
        movsxd rax, dword[rule_count]
        mov sil, byte[debug_only]
        xor edx, edx
        test eax, eax
        mov edi, 0
        cmovg edi, eax
        lea r8, [rules]
        mov r9d, 16432
objtool_LBB47_33:
        cmp rdi, rdx
        je objtool_LBB47_34
        test sil, 1
        jne objtool_LBB47_39
        cmp byte[r8 + 46], 0
        jne objtool_LBB47_41
objtool_LBB47_39:
        mov r10d, dword[r8]
        cmp r10d, 14
        ja objtool_LBB47_35
        bt r9d, r10d
        jae objtool_LBB47_35
objtool_LBB47_41:
        inc rdx
        add r8, 48
        jmp objtool_LBB47_33
objtool_LBB47_34:
        mov rdx, rdi
objtool_LBB47_35:
        xor r14d, r14d
        cmp rdx, rax
        mov rdi, qword[rbp - 72]
        mov r8b, byte[rbp - 64]
        jl objtool_LBB47_36
        jmp objtool_LBB47_43
objtool_LBB47_61:
        lea rax, [rcx - 1048577]
        cmp rax, -983297
        jb objtool_LBB47_36
        mov dword[sec_count], ecx
        mov eax, ecx
objtool_LBB47_64:
        movzx ecx, word[hdr+62]
        mov dword[shstrings], ecx
        cmp ecx, 65535
        je objtool_LBB47_65
        cmp cx, -257
        ja objtool_LBB47_36
        cmp dword[rbp - 264], 0
        je objtool_LBB47_69
        jmp objtool_LBB47_36
objtool_LBB47_65:
        mov ecx, dword[rbp - 264]
        cmp ecx, 65280
        jb objtool_LBB47_36
        mov dword[shstrings], ecx
objtool_LBB47_69:
        cmp eax, 2
        jb objtool_LBB47_36
        test ecx, ecx
        je objtool_LBB47_36
        cmp ecx, eax
        jae objtool_LBB47_36
        mov ecx, dword[input_size]
        sub rcx, qword[hdr+40]
        jb objtool_LBB47_36
        mov eax, eax
        imul rax, r13
        cmp rcx, rax
        jb objtool_LBB47_36
        call section_tables
        test eax, eax
        je objtool_LBB47_36
        cmp dword[elf32], 0
        je objtool_LBB47_79
        xor r15d, r15d
        xor r14d, r14d
objtool_LBB47_77:
        mov r13d, dword[sec_count]
        mov r12, qword[sections]
        cmp r14, r13
        jae objtool_LBB47_80
        add r12, r15
        mov rdi, r12
        mov esi, r14d
        call elf_section
        inc r14
        add r15, 64
        jmp objtool_LBB47_77
objtool_LBB47_80:
        mov eax, dword[elf32]
        mov r15, qword[source_bytes]
        jmp objtool_LBB47_81
objtool_LBB47_79:
        mov r12, qword[sections]
        mov r15, qword[source_bytes]
        mov rsi, qword[hdr+40]
        add rsi, r15
        mov edx, dword[sec_count]
        mov r13, rdx
        shl rdx, 6
        mov rdi, r12
        call memcpy
        xor eax, eax
objtool_LBB47_81:
        mov rcx, qword[rbp - 48]
        lea rcx, [8*rcx + 16]
        mov qword[rbp - 144], rcx
        mov ecx, dword[input_size]
        mov rdx, qword[payload]
        add r12, 112
        push 1
        pop rsi
        mov rdi, 4294967296
        mov r9, r13
objtool_LBB47_82:
        cmp rsi, r9
        jae objtool_LBB47_96
        xor r14d, r14d
        cmp dword[r12 - 8], r9d
        jae objtool_LBB47_36
        mov r8, qword[r12]
        lea r9, [r8 - 1]
        test r8, r9
        jne objtool_LBB47_36
        mov r8d, dword[r12 - 44]
        cmp r8d, 8
        je objtool_LBB47_88
        mov r9, rcx
        sub r9, qword[r12 - 24]
        jb objtool_LBB47_36
        cmp r9, qword[r12 - 16]
        jb objtool_LBB47_36
objtool_LBB47_88:
        test eax, eax
        je objtool_LBB47_92
        cmp word[hdr+16], 1
        je objtool_LBB47_92
        test byte[r12 - 40], 2
        je objtool_LBB47_92
        mov r9, qword[r12 - 16]
        add r9, qword[r12 - 32]
        cmp r9, rdi
        ja objtool_LBB47_36
objtool_LBB47_92:
        cmp r8d, 8
        mov r9, r13
        jne objtool_LBB47_94
        xor r8d, r8d
        jmp objtool_LBB47_95
objtool_LBB47_94:
        mov r8, qword[r12 - 24]
        add r8, r15
objtool_LBB47_95:
        mov qword[rdx + 8*rsi], r8
        inc rsi
        add r12, 64
        jmp objtool_LBB47_82
objtool_LBB47_96:
        mov edi, dword[shstrings]
        call strings
        test eax, eax
        je objtool_LBB47_1
        and dword[debug_used], 0
        mov eax, ebx
        xor ecx, ecx
        cmp dword[rbp - 56], 1
        adc ecx, 2
        mov qword[rbp - 168], rcx
        mov qword[rbp - 160], rax
        dec rax
        mov qword[rbp - 176], rax
        push 1
        pop rax
        mov dword[rbp - 72], eax
objtool_LBB47_98:
        cmp dword[rbp - 72], r13d
        jae objtool_LBB47_253
        mov rdx, qword[sections]
        mov eax, dword[rbp - 72]
        mov rcx, rax
        mov qword[rbp - 64], rax
        shl rax, 6
        mov qword[rbp - 56], rax
        mov edi, dword[rdx + rax]
        mov ecx, dword[shstrings]
        mov rax, rcx
        shl rax, 6
        xor r14d, r14d
        mov qword[rbp - 48], rdx
        cmp qword[rdx + rax + 32], rdi
        jbe objtool_LBB47_1
        mov rsi, rdi
        mov rbx, qword[payload]
        add rsi, qword[rbx + 8*rcx]
        mov rax, qword[names]
        mov rdx, qword[rbp - 64]
        mov qword[rbp - 112], rsi
        mov qword[rax + 8*rdx], rsi
        cmp word[hdr+16], 1
        mov eax, dword[linked_image]
        je objtool_LBB47_103
        test byte[extract_symbol], 1
        jne objtool_LBB47_103
        test eax, eax
        je objtool_LBB47_252
objtool_LBB47_103:
        test eax, eax
        je objtool_LBB47_165
        mov rax, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov r12, qword[rax + rdx + 8]
        test r12b, 2
        jne objtool_LBB47_105
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov eax, dword[rax + rcx + 4]
        test r12b, 64
        jne objtool_LBB47_162
        cmp eax, 17
        jne objtool_LBB47_165
        jmp objtool_LBB47_1
objtool_LBB47_105:
        mov eax, dword[elf32]
        xor edx, edx
        test eax, eax
        sete sil
        cmp ecx, dword[rbp - 72]
        je objtool_LBB47_1
        mov ecx, r12d
        and ecx, 2560
        jne objtool_LBB47_1
        mov rcx, qword[rbp - 48]
        mov rdi, qword[rbp - 56]
        mov ebx, dword[rcx + rdi + 40]
        mov ecx, dword[rcx + rdi + 4]
        cmp ecx, 8
        je objtool_LBB47_110
        mov rdi, qword[rbp - 48]
        mov r8, qword[rbp - 56]
        cmp qword[rdi + r8 + 32], 0
        je objtool_LBB47_110
        movzx edi, word[hdr+52]
        mov r8, qword[rbp - 48]
        mov r9, qword[rbp - 56]
        cmp qword[r8 + r9 + 24], rdi
        jb objtool_LBB47_1
objtool_LBB47_110:
        test rbx, rbx
        je objtool_LBB47_112
        mov rdi, rbx
        shl rdi, 6
        mov r8, qword[rbp - 48]
        test byte[r8 + rdi + 8], 2
        je objtool_LBB47_1
objtool_LBB47_112:
        test r12b, 64
        je objtool_LBB47_114
        mov rdi, qword[rbp - 48]
        mov r8, qword[rbp - 56]
        cmp dword[rdi + r8 + 44], r13d
        jae objtool_LBB47_1
objtool_LBB47_114:
        mov dl, sil
        lea r15d, [4*rdx + 4]
        lea edi, [rcx - 14]
        mov esi, r15d
        cmp edi, 3
        jb objtool_LBB47_157
        lea edi, [rcx - 7]
        cmp edi, 2
        jb objtool_LBB47_160
        lea edi, [rcx - 1879048189]
        cmp edi, 2
        jb objtool_LBB47_135
        cmp ecx, 1
        je objtool_LBB47_160
        cmp ecx, 3
        je objtool_LBB47_160
        lea edx, [8*rdx + 16]
        mov r14d, edx
        cmp ecx, 4
        je objtool_LBB47_146
        cmp ecx, 5
        je objtool_LBB47_133
        cmp ecx, 6
        je objtool_LBB47_136
        cmp ecx, 9
        je objtool_LBB47_146
        cmp ecx, 11
        je objtool_LBB47_139
        cmp ecx, 19
        je objtool_LBB47_144
        cmp ecx, 1879048182
        je objtool_LBB47_133
        cmp ecx, 1879048191
        je objtool_LBB47_133
        cmp ecx, 1879048193
        jne objtool_LBB47_1
        test eax, eax
        jne objtool_LBB47_1
        mov rdi, qword[rbp - 112]
        lea rsi, [objtool_L_str_275]
        call ends
        test rbx, rbx
        jne objtool_LBB47_1
        test eax, eax
        je objtool_LBB47_1
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 44], 0
        jne objtool_LBB47_1
        mov r14d, 0
        test r12b, 5
        je objtool_LBB47_160
        jmp objtool_LBB47_36
objtool_LBB47_162:
        cmp eax, 4
        je objtool_LBB47_165
        cmp eax, 9
        jne objtool_LBB47_1
objtool_LBB47_165:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        add rax, rcx
        add rax, 32
        mov qword[rbp - 96], rax
        mov r15, qword[rax]
        test r15, r15
        je objtool_LBB47_166
        mov rdi, qword[rbp - 112]
        lea rsi, [objtool_L_str_277]
        call starts
        mov rcx, qword[prior_size]
        mov rdx, qword[rbp - 64]
        lea r13, [rcx + 8*rdx]
        mov qword[r13], r15
        mov cl, 1
        mov dword[rbp - 76], ecx
        test eax, eax
        jne objtool_LBB47_171
        jmp objtool_LBB47_168
objtool_LBB47_166:
        mov rax, qword[prior_size]
        mov rcx, qword[rbp - 64]
        lea r13, [rax + 8*rcx]
        and qword[r13], 0
objtool_LBB47_168:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        test byte[rax + rcx + 9], 8
        je objtool_LBB47_203
        mov rdi, qword[rbp - 112]
        lea rsi, [objtool_L_str_278]
        call starts
        test eax, eax
        je objtool_LBB47_203
        mov dword[rbp - 76], 0
objtool_LBB47_171:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 4], 1
        jne objtool_LBB47_211
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 8]
        test al, 2
        jne objtool_LBB47_211
        mov ecx, dword[elf32]
        test ecx, ecx
        push 24
        pop rdx
        mov r15d, edx
        push 12
        pop rdx
        cmovne r15d, edx
        cmp byte[rbp - 76], 0
        cmovne r15d, edx
        lea edx, [r15 + 6]
        mov rsi, qword[rbp - 96]
        cmp qword[rsi], rdx
        jb objtool_LBB47_211
        mov rdx, qword[rbp - 64]
        mov r12, qword[rbx + 8*rdx]
        cmp byte[rbp - 76], 0
        je objtool_LBB47_180
        bt eax, 11
        jb objtool_LBB47_211
        cmp dword[r12], 1112099930
        jne objtool_LBB47_211
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 48]
        mov qword[rbp - 88], rax
        xor eax, eax
        xor ebx, ebx
objtool_LBB47_178:
        cmp rax, 8
        je objtool_LBB47_188
        shl rbx, 8
        movzx ecx, byte[r12 + rax + 4]
        or rbx, rcx
        inc rax
        jmp objtool_LBB47_178
objtool_LBB47_180:
        mov eax, dword[debug_mode]
        test eax, eax
        je objtool_LBB47_182
        cmp dword[r12], 1
        jne objtool_LBB47_211
objtool_LBB47_182:
        mov ebx, dword[r12 + 4]
        test ecx, ecx
        je objtool_LBB47_184
        mov ecx, dword[r12 + 8]
        jmp objtool_LBB47_186
objtool_LBB47_188:
        mov eax, dword[debug_mode]
        jmp objtool_LBB47_189
objtool_LBB47_184:
        test rbx, rbx
        jne objtool_LBB47_211
        mov rbx, qword[r12 + 8]
        mov rcx, qword[r12 + 16]
objtool_LBB47_186:
        mov qword[rbp - 88], rcx
        cmp qword[rbp - 88], 0
        je objtool_LBB47_187
        mov rdx, qword[rbp - 88]
        lea rcx, [rdx - 1]
        test rdx, rcx
        je objtool_LBB47_189
        jmp objtool_LBB47_211
objtool_LBB47_187:
        xor ecx, ecx
        mov qword[rbp - 88], rcx
objtool_LBB47_189:
        mov qword[r13], rbx
        test eax, eax
        je objtool_LBB47_203
        mov r13, qword[debug_space]
        test r13, r13
        jne objtool_LBB47_192
        mov edi, 67108864
        call workspace
        mov r13, rax
        mov qword[debug_space], rax
        test rax, rax
        je objtool_LBB47_211
objtool_LBB47_192:
        mov ecx, dword[debug_used]
        mov eax, 67108864
        mov qword[rbp - 152], rcx
        sub eax, ecx
        cmp rbx, rax
        ja objtool_LBB47_211
        mov eax, r15d
        add rax, r12
        mov qword[zlib_pos], rax
        mov rax, qword[rbp - 96]
        add r12, qword[rax]
        mov qword[zlib_end], r12
        call inflate_start
        test eax, eax
        jne objtool_LBB47_211
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        lea r15, [rax + rcx]
        add r15, 8
        add r13, qword[rbp - 152]
        xor r12d, r12d
objtool_LBB47_195:
        call inflate_next
        cmp rbx, r12
        je objtool_LBB47_198
        test eax, eax
        js objtool_LBB47_211
        mov byte[r13 + r12], al
        inc r12
        jmp objtool_LBB47_195
objtool_LBB47_198:
        cmp eax, -2
        jne objtool_LBB47_211
        mov rax, qword[zlib_pos]
        cmp rax, qword[zlib_end]
        jne objtool_LBB47_211
        mov rax, qword[payload]
        mov rcx, qword[rbp - 64]
        mov qword[rax + 8*rcx], r13
        mov r12d, dword[debug_used]
        add r12d, ebx
        mov dword[debug_used], r12d
        mov rax, qword[rbp - 96]
        mov qword[rax], rbx
        and byte[r15 + 1], -9
        mov rax, qword[rbp - 88]
        mov qword[r15 + 40], rax
        cmp byte[rbp - 76], 0
        je objtool_LBB47_203
        mov rdi, qword[rbp - 112]
        call length
        mov r13d, eax
        mov eax, 67108864
        sub eax, r12d
        cmp r13d, eax
        ja objtool_LBB47_211
        mov rax, qword[debug_space]
        mov ecx, r12d
        lea rbx, [rax + rcx]
        lea rdi, [rax + rcx]
        inc rdi
        mov byte[rdi - 1], 46
        mov rsi, qword[rbp - 112]
        add rsi, 2
        lea edx, [r13 - 1]
        call memcpy
        mov rax, qword[names]
        mov rcx, qword[rbp - 64]
        mov qword[rax + 8*rcx], rbx
        add r13d, r12d
        mov dword[debug_used], r13d
objtool_LBB47_203:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov esi, dword[rax + rcx + 4]
        cmp esi, 18
        jne objtool_LBB47_212
        cmp dword[shndx], 0
        jne objtool_LBB47_36
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp qword[rax + rcx + 8], 0
        jne objtool_LBB47_36
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 44], 0
        jne objtool_LBB47_36
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp qword[rax + rcx + 56], 4
        jne objtool_LBB47_36
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        test byte[rax + rcx + 24], 3
        mov r14d, 0
        jne objtool_LBB47_36
        mov eax, dword[rbp - 72]
        mov dword[shndx], eax
        jmp objtool_LBB47_252
objtool_LBB47_212:
        cmp esi, 2
        je objtool_LBB47_214
        cmp dword[output_format], 1
        je objtool_LBB47_252
objtool_LBB47_214:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rbx, qword[rax + rcx + 8]
        test bl, 16
        je objtool_LBB47_217
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rax + rcx + 56]
        test rcx, rcx
        je objtool_LBB47_1
        mov rax, qword[prior_size]
        mov rdx, qword[rbp - 64]
        mov rax, qword[rax + 8*rdx]
        xor r14d, r14d
        xor edx, edx
        div rcx
        test rdx, rdx
        jne objtool_LBB47_36
objtool_LBB47_217:
        cmp esi, 2
        jne objtool_LBB47_227
        cmp dword[symtab], 0
        jne objtool_LBB47_1
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov r12d, dword[rax + rcx + 40]
        mov edi, r12d
        call strings
        test eax, eax
        je objtool_LBB47_1
        mov rax, qword[rbp - 96]
        mov rax, qword[rax]
        test rax, rax
        je objtool_LBB47_1
        mov r14d, 0
        mov rcx, qword[rbp - 144]
        mov rdx, qword[rbp - 48]
        mov rsi, qword[rbp - 56]
        cmp qword[rdx + rsi + 56], rcx
        jne objtool_LBB47_36
        xor r14d, r14d
        xor edx, edx
        div qword[rbp - 144]
        test rdx, rdx
        jne objtool_LBB47_36
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rcx + rdx + 44]
        cmp rax, rcx
        jb objtool_LBB47_36
        cmp rax, 2796202
        ja objtool_LBB47_36
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rcx + rdx + 24]
        and ecx, dword[rbp - 104]
        jne objtool_LBB47_36
        mov ecx, dword[rbp - 72]
        mov dword[symtab], ecx
        mov dword[symcount], eax
        mov dword[strtab], r12d
        jmp objtool_LBB47_252
objtool_LBB47_227:
        cmp esi, 17
        ja objtool_LBB47_228
        mov eax, 131466
        bt eax, esi
        jb objtool_LBB47_252
        mov eax, 114688
        bt eax, esi
        jae objtool_LBB47_238
        mov rax, qword[rbp - 176]
        mov rcx, qword[rbp - 96]
        test qword[rcx], rax
        jne objtool_LBB47_1
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 56]
        test rax, rax
        je objtool_LBB47_252
        mov r14d, 0
        cmp rax, qword[rbp - 160]
        je objtool_LBB47_252
        jmp objtool_LBB47_36
objtool_LBB47_157:
        lea rax, [rsi - 1]
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        test qword[rcx + rdx + 32], rax
        jne objtool_LBB47_1
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 56]
        test rax, rax
        je objtool_LBB47_160
        mov r14d, 0
        cmp rax, rsi
        je objtool_LBB47_160
        jmp objtool_LBB47_36
objtool_LBB47_133:
        shl rbx, 6
        mov rax, qword[rbp - 48]
        cmp dword[rax + rbx + 4], 11
        jmp objtool_LBB47_134
objtool_LBB47_135:
        shl rbx, 6
        mov rax, qword[rbp - 48]
        cmp dword[rax + rbx + 4], 3
objtool_LBB47_134:
        mov r14d, 0
        jne objtool_LBB47_36
objtool_LBB47_160:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 32]
        mov rcx, qword[prior_size]
        mov rdx, qword[rbp - 64]
        mov qword[rcx + 8*rdx], rax
objtool_LBB47_252:
        inc dword[rbp - 72]
        mov r13d, dword[sec_count]
        jmp objtool_LBB47_98
objtool_LBB47_146:
        test eax, eax
        jne objtool_LBB47_148
        cmp ecx, 9
        je objtool_LBB47_1
objtool_LBB47_148:
        mov rdx, qword[rbp - 48]
        mov rsi, qword[rbp - 56]
        mov edx, dword[rdx + rsi + 44]
        cmp edx, r13d
        jae objtool_LBB47_1
        test rdx, rdx
        je objtool_LBB47_151
        shl rdx, 6
        mov rsi, qword[rbp - 48]
        test byte[rsi + rdx + 8], 2
        je objtool_LBB47_1
objtool_LBB47_151:
        shl rbx, 6
        mov rdx, qword[rbp - 48]
        cmp dword[rdx + rbx + 4], 11
        jne objtool_LBB47_1
        xor edx, edx
        cmp ecx, 9
        sete dl
        test eax, eax
        sete cl
        mov rax, qword[rbp - 48]
        mov rsi, qword[rbp - 56]
        mov rsi, qword[rax + rsi + 56]
        xor edx, 3
        or cl, 2
        shl edx, cl
        cmp rsi, rdx
        jne objtool_LBB47_1
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 32]
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB47_1
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        lea r15, [rax + rcx]
        add r15, 56
        lea r12, [rax + rbx]
        add r12, 32
        xor ebx, ebx
objtool_LBB47_155:
        mov ecx, ebx
        mov rax, qword[r15 - 24]
        xor edx, edx
        div qword[r15]
        cmp rax, rcx
        jbe objtool_LBB47_160
        lea rdi, [rbp - 136]
        mov esi, dword[rbp - 72]
        mov edx, ebx
        call elf_reloc
        mov ecx, dword[rbp - 124]
        mov rax, qword[r12]
        xor edx, edx
        div r14
        inc ebx
        cmp rcx, rax
        jb objtool_LBB47_155
        jmp objtool_LBB47_1
objtool_LBB47_139:
        mov edi, ebx
        call strings
        test eax, eax
        je objtool_LBB47_1
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp qword[rax + rcx + 56], r14
        jne objtool_LBB47_1
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 32]
        test rax, rax
        je objtool_LBB47_1
        xor edx, edx
        div r14
        test rdx, rdx
        jne objtool_LBB47_1
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rcx + rdx + 44]
        mov r14d, 0
        cmp rax, rcx
        jae objtool_LBB47_160
        jmp objtool_LBB47_36
objtool_LBB47_136:
        mov edi, ebx
        call strings
        test eax, eax
        je objtool_LBB47_1
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rax + rcx + 56]
        add r15d, r15d
        cmp rcx, r15
        jne objtool_LBB47_1
        mov rax, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rax, qword[rax + rdx + 32]
        xor r14d, r14d
        xor edx, edx
        div rcx
        test rdx, rdx
        je objtool_LBB47_160
        jmp objtool_LBB47_36
objtool_LBB47_144:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 56]
        cmp rax, rsi
        jne objtool_LBB47_1
        dec rax
        mov r14d, 0
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        test qword[rcx + rdx + 32], rax
        je objtool_LBB47_160
        jmp objtool_LBB47_36
objtool_LBB47_238:
        mov eax, 528
        bt eax, esi
        jae objtool_LBB47_228
        xor eax, eax
        cmp esi, 9
        setne al
        or eax, 2
        mov rcx, qword[rbp - 168]
        shl eax, cl
        cmp esi, 9
        jne objtool_LBB47_241
        cmp dword[elf32], 0
        je objtool_LBB47_1
objtool_LBB47_241:
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rcx + rdx + 44]
        test ecx, ecx
        je objtool_LBB47_1
        cmp ecx, dword[sec_count]
        jae objtool_LBB47_1
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rcx, qword[rcx + rdx + 56]
        mov eax, eax
        mov r14d, 0
        cmp rcx, rax
        jne objtool_LBB47_36
        mov rax, qword[rbp - 96]
        mov rax, qword[rax]
        xor r14d, r14d
        xor edx, edx
        div rcx
        test rdx, rdx
        jne objtool_LBB47_36
        mov rax, qword[rbp - 104]
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        test dword[rcx + rdx + 24], eax
        je objtool_LBB47_252
        jmp objtool_LBB47_36
objtool_LBB47_228:
        cmp esi, 1879002115
        je objtool_LBB47_246
        cmp esi, 1879048193
        jne objtool_LBB47_1
        cmp dword[elf32], 0
        jne objtool_LBB47_1
        mov rax, qword[names]
        mov rcx, qword[rbp - 64]
        mov rdi, qword[rax + 8*rcx]
        lea rsi, [objtool_L_str_275]
        call ends
        test eax, eax
        je objtool_LBB47_1
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 40], 0
        jne objtool_LBB47_1
        test bl, 5
        jne objtool_LBB47_1
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 44], 0
        jmp objtool_LBB47_235
objtool_LBB47_246:
        mov rax, qword[names]
        mov rcx, qword[rbp - 64]
        mov rdi, qword[rax + 8*rcx]
        lea rsi, [objtool_L_str_276]
        call ends
        test eax, eax
        je objtool_LBB47_1
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 44], 0
        jne objtool_LBB47_1
        and ebx, 7
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        or rbx, qword[rax + rcx + 56]
objtool_LBB47_235:
        mov r14d, 0
        je objtool_LBB47_252
        jmp objtool_LBB47_36
objtool_LBB47_211:
        lea rax, [objtool_L_str_274]
        mov qword[transform_error], rax
        jmp objtool_LBB47_1
objtool_LBB47_253:
        movzx eax, word[hdr+16]
        mov ecx, dword[linked_image]
        push 1
        pop r15
        cmp ax, 1
        je objtool_LBB47_257
        test byte[extract_symbol], 1
        jne objtool_LBB47_257
        test ecx, ecx
        jne objtool_LBB47_257
        mov r14d, r15d
        jmp objtool_LBB47_36
objtool_LBB47_257:
        test ecx, ecx
        je objtool_LBB47_261
        mov eax, dword[strtab]
        test rax, rax
        je objtool_LBB47_260
        mov rcx, qword[sections]
        shl rax, 6
        xor r14d, r14d
        test byte[rcx + rax + 8], 2
        jne objtool_LBB47_36
objtool_LBB47_260:
        call load_addresses
        test eax, eax
        jne objtool_LBB47_266
        jmp objtool_LBB47_1
objtool_LBB47_261:
        cmp ax, 2
        jne objtool_LBB47_266
        xor r14d, r14d
        cmp word[hdr+56], 0
        jne objtool_LBB47_264
        cmp qword[hdr+32], 0
        jne objtool_LBB47_36
objtool_LBB47_264:
        call load_addresses
        test eax, eax
        je objtool_LBB47_36
        and qword[hdr+32], 0
        and dword[hdr+54], 0
objtool_LBB47_266:
        cmp dword[linked_image], 0
        jne objtool_LBB47_269
        xor r14d, r14d
        cmp word[hdr+56], 0
        jne objtool_LBB47_36
        cmp qword[hdr+32], 0
        jne objtool_LBB47_36
objtool_LBB47_269:
        mov eax, dword[shndx]
        mov ecx, dword[symtab]
        test rax, rax
        je objtool_LBB47_273
        xor r14d, r14d
        test ecx, ecx
        je objtool_LBB47_36
        mov rdx, qword[sections]
        shl rax, 6
        cmp dword[rdx + rax + 40], ecx
        jne objtool_LBB47_36
        mov ecx, dword[symcount]
        shl rcx, 2
        cmp qword[rdx + rax + 32], rcx
        jne objtool_LBB47_36
        jmp objtool_LBB47_274
objtool_LBB47_273:
        test ecx, ecx
        je objtool_LBB47_290
objtool_LBB47_274:
        xor r12d, r12d
        lea rbx, [rbp - 136]
        xor r14d, r14d
objtool_LBB47_275:
        mov eax, dword[symcount]
        cmp r14, rax
        jae objtool_LBB47_290
        mov rdi, rbx
        mov esi, r14d
        call object_symbol
        mov eax, dword[shndx]
        test rax, rax
        je objtool_LBB47_277
        mov rcx, qword[payload]
        mov rax, qword[rcx + 8*rax]
        mov ecx, r12d
        and ecx, -4
        mov eax, dword[rax + rcx]
        jmp objtool_LBB47_279
objtool_LBB47_277:
        xor eax, eax
objtool_LBB47_279:
        mov ecx, dword[rbp - 136]
        mov rdx, qword[sections]
        mov esi, dword[strtab]
        shl rsi, 6
        cmp qword[rdx + rsi + 32], rcx
        jbe objtool_LBB47_1
        movzx ecx, word[rbp - 130]
        test r14, r14
        jne objtool_LBB47_282
        test cx, cx
        jne objtool_LBB47_1
objtool_LBB47_282:
        cmp ecx, 65535
        je objtool_LBB47_283
        test eax, eax
        jne objtool_LBB47_1
        lea eax, [rcx + 13]
        cmp ax, -3
        ja objtool_LBB47_289
        cmp cx, -257
        ja objtool_LBB47_1
        cmp dword[sec_count], ecx
        ja objtool_LBB47_289
        jmp objtool_LBB47_1
objtool_LBB47_283:
        cmp eax, 65280
        jb objtool_LBB47_1
        cmp eax, dword[sec_count]
        jae objtool_LBB47_1
objtool_LBB47_289:
        inc r14
        add r12, 4
        jmp objtool_LBB47_275
objtool_LBB47_290:
        cmp dword[output_format], 1
        mov r14d, r15d
        je objtool_LBB47_36
        push 1
        pop r13
        mov r12d, dword[sec_count]
objtool_LBB47_292:
        mov eax, r12d
        mov rbx, qword[sections]
        cmp r13, rax
        jae objtool_LBB47_293
        mov r15, r13
        shl r15, 6
        cmp dword[rbx + r15 + 4], 17
        jne objtool_LBB47_337
        mov eax, dword[symtab]
        xor r14d, r14d
        test eax, eax
        je objtool_LBB47_36
        cmp dword[rbx + r15 + 40], eax
        jne objtool_LBB47_36
        mov esi, dword[rbx + r15 + 44]
        test esi, esi
        je objtool_LBB47_36
        cmp esi, dword[symcount]
        jae objtool_LBB47_36
        mov rax, qword[rbx + r15 + 32]
        cmp rax, 8
        jb objtool_LBB47_36
        shl r12d, 2
        cmp rax, r12
        ja objtool_LBB47_36
        and eax, 3
        jne objtool_LBB47_36
        cmp qword[rbx + r15 + 56], 4
        jne objtool_LBB47_36
        cmp qword[rbx + r15 + 48], 4
        jne objtool_LBB47_36
        test byte[rbx + r15 + 24], 3
        jne objtool_LBB47_36
        cmp qword[rbx + r15 + 8], 0
        jne objtool_LBB47_36
        mov rax, qword[payload]
        mov rax, qword[rax + 8*r13]
        cmp dword[rax], 1
        ja objtool_LBB47_36
        lea r12, [rbx + r15]
        add r12, 44
        lea rdi, [rbp - 136]
        call object_symbol
        mov edi, dword[r12]
        call symbol_section
        mov sil, byte[rbp - 132]
        and sil, 15
        cmp sil, 4
        je objtool_LBB47_36
        mov r12d, dword[sec_count]
        mov edx, eax
        cmp r13, rdx
        je objtool_LBB47_323
        cmp eax, r12d
        jae objtool_LBB47_323
        mov rcx, qword[sections]
        mov rdi, rdx
        shl rdi, 6
        cmp dword[rcx + rdi + 4], 17
        je objtool_LBB47_36
objtool_LBB47_323:
        mov rcx, qword[payload]
        mov edi, dword[strtab]
        mov rdi, qword[rcx + 8*rdi]
        mov r8d, dword[rbp - 136]
        cmp byte[rdi + r8], 0
        jne objtool_LBB47_328
        cmp sil, 3
        jne objtool_LBB47_36
        test eax, eax
        je objtool_LBB47_36
        cmp eax, r12d
        jae objtool_LBB47_36
        mov rax, qword[names]
        mov rax, qword[rax + 8*rdx]
        cmp byte[rax], 0
        je objtool_LBB47_36
objtool_LBB47_328:
        lea rax, [rbx + r15]
        add rax, 32
        mov rax, qword[rax]
        mov rdx, qword[group_of]
        mov rsi, qword[sections]
        push 4
        pop rdi
objtool_LBB47_329:
        mov edi, edi
        cmp rax, rdi
        jbe objtool_LBB47_337
        mov r8, qword[rcx + 8*r13]
        mov r8d, dword[r8 + rdi]
        cmp r8d, r12d
        jae objtool_LBB47_36
        cmp r13, r8
        jae objtool_LBB47_36
        cmp dword[rdx + 4*r8], 0
        jne objtool_LBB47_36
        mov r9, r8
        shl r9, 6
        mov r9d, dword[rsi + r9 + 4]
        cmp r9d, 18
        ja objtool_LBB47_334
        mov r10d, 393228
        bt r10d, r9d
        jb objtool_LBB47_36
objtool_LBB47_334:
        cmp r9d, 1879002115
        je objtool_LBB47_36
        mov dword[rdx + 4*r8], r13d
        add edi, 4
        jmp objtool_LBB47_329
objtool_LBB47_337:
        inc r13
        jmp objtool_LBB47_292
objtool_LBB47_293:
        mov rcx, qword[group_of]
        add rbx, 68
        push 1
        pop rdx
objtool_LBB47_294:
        cmp rdx, rax
        jae objtool_LBB47_295
        mov esi, dword[rcx + 4*rdx]
        test esi, esi
        setne dil
        test byte[rbx + 5], 2
        sete r8b
        xor r14d, r14d
        cmp r8b, dil
        je objtool_LBB47_36
        mov edi, dword[rbx]
        cmp edi, 9
        je objtool_LBB47_341
        cmp edi, 4
        jne objtool_LBB47_342
objtool_LBB47_341:
        mov edi, dword[rbx + 40]
        cmp esi, dword[rcx + 4*rdi]
        jne objtool_LBB47_36
objtool_LBB47_342:
        inc rdx
        add rbx, 64
        jmp objtool_LBB47_294
objtool_LBB47_295:
        push 1
        pop r13
objtool_LBB47_296:
        mov eax, r12d
        cmp r13, rax
        jae objtool_LBB47_349
        mov rcx, qword[sections]
        mov rdx, r13
        shl rdx, 6
        mov esi, dword[rcx + rdx + 4]
        cmp esi, 4
        je objtool_LBB47_343
        cmp esi, 9
        je objtool_LBB47_343
        cmp esi, 1879002115
        jne objtool_LBB47_361
        mov esi, dword[symtab]
        test esi, esi
        je objtool_LBB47_349
        cmp dword[rcx + rdx + 40], esi
        jne objtool_LBB47_349
        mov rax, qword[payload]
        mov r15, qword[rax + 8*r13]
        mov qword[rbp - 136], r15
        add r15, qword[rcx + rdx + 32]
        mov ebx, dword[symcount]
objtool_LBB47_303:
        cmp qword[rbp - 136], r15
        jae objtool_LBB47_361
        lea rdi, [rbp - 136]
        mov rsi, r15
        call addrsig_next
        test eax, eax
        je objtool_LBB47_1
        cmp eax, ebx
        jb objtool_LBB47_303
        jmp objtool_LBB47_1
objtool_LBB47_343:
        cmp dword[linked_image], 0
        je objtool_LBB47_345
        test byte[rcx + rdx + 8], 2
        jne objtool_LBB47_361
objtool_LBB47_345:
        mov esi, dword[symtab]
        test esi, esi
        je objtool_LBB47_349
        cmp dword[rcx + rdx + 40], esi
        jne objtool_LBB47_349
        mov esi, dword[rcx + rdx + 44]
        mov rdi, rsi
        shl rdi, 6
        mov edi, dword[rcx + rdi + 4]
        cmp edi, 16
        ja objtool_LBB47_348
        mov r8d, 114946
        bt r8d, edi
        jae objtool_LBB47_348
objtool_LBB47_351:
        lea r14, [rcx + rdx]
        add r14, 44
        mov rax, qword[prior_size]
        mov rbx, qword[rax + 8*rsi]
        xor r15d, r15d
objtool_LBB47_352:
        mov ecx, r15d
        mov rax, qword[r14 - 12]
        xor edx, edx
        div qword[r14 + 12]
        cmp rax, rcx
        jbe objtool_LBB47_360
        lea rdi, [rbp - 136]
        mov esi, r13d
        mov edx, r15d
        call elf_reloc
        mov r12, qword[rbp - 128]
        mov edi, r12d
        call reloc_width
        cmp word[hdr+16], 1
        mov rcx, qword[rbp - 136]
        je objtool_LBB47_355
        mov edx, dword[r14]
        mov rsi, qword[sections]
        shl rdx, 6
        sub rcx, qword[rsi + rdx + 16]
objtool_LBB47_355:
        shr r12, 32
        mov edx, dword[symcount]
        cmp r12, rdx
        jae objtool_LBB47_1
        mov rdx, rbx
        sub rdx, rcx
        jb objtool_LBB47_1
        cmp eax, 67108864
        ja objtool_LBB47_359
        mov eax, eax
        cmp rdx, rax
        jb objtool_LBB47_1
objtool_LBB47_359:
        inc r15d
        jmp objtool_LBB47_352
objtool_LBB47_360:
        mov r12d, dword[sec_count]
objtool_LBB47_361:
        inc r13
        jmp objtool_LBB47_296
objtool_LBB47_348:
        cmp edi, 1879048193
        je objtool_LBB47_351
objtool_LBB47_349:
        xor r14d, r14d
        cmp r13, rax
        setae r14b
        jmp objtool_LBB47_36
load_addresses:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        movzx r13d, word[hdr+56]
        cmp r13d, 65535
        je objtool_LBB48_5
        test r13d, r13d
        jne objtool_LBB48_6
        cmp dword[linked_image], 0
        jne objtool_LBB48_47
        cmp dword[elf32], 0
        je objtool_LBB48_43
        cmp qword[hdr+32], 0
        sete r15b
        and r15b, byte[extract_symbol]
        jmp objtool_LBB48_48
objtool_LBB48_5:
        mov rax, qword[sections]
        mov r13d, dword[rax + 44]
objtool_LBB48_6:
        cmp dword[elf32], 0
        push 56
        pop rcx
        push 32
        pop rax
        cmove eax, ecx
        test r13d, r13d
        je objtool_LBB48_47
        mov rcx, qword[hdr+32]
        movzx edx, word[hdr+52]
        xor r15d, r15d
        cmp rcx, rdx
        jb objtool_LBB48_48
        movzx edx, word[hdr+54]
        cmp eax, edx
        jne objtool_LBB48_48
        mov edx, dword[input_size]
        xor r15d, r15d
        sub rdx, rcx
        jb objtool_LBB48_48
        mov esi, r13d
        mov edi, eax
        imul rdi, rsi
        cmp rdx, rdi
        jb objtool_LBB48_48
        imul eax, r13d
        add ecx, eax
        mov dword[mapped_end], ecx
        mov dword[rbp - 56], 0
        mov rax, qword[new_symbols]
        mov qword[rbp - 72], rax
        lea r15, [rbp - 168]
        xor r12d, r12d
        xor r14d, r14d
objtool_LBB48_12:
        mov ebx, r14d
        cmp r13d, r12d
        je objtool_LBB48_41
        mov rdi, r15
        mov esi, r12d
        call read_segment
        mov edx, dword[rbp - 168]
        cmp byte[extract_symbol], 1
        jne objtool_LBB48_15
        mov eax, edx
        and eax, -2
        cmp eax, 2
        je objtool_LBB48_47
objtool_LBB48_15:
        mov eax, dword[linked_image]
        mov rcx, qword[rbp - 136]
        test eax, eax
        je objtool_LBB48_22
        test edx, edx
        je objtool_LBB48_22
        test rcx, rcx
        je objtool_LBB48_22
        mov rsi, qword[rbp - 160]
        mov edi, dword[input_size]
        sub rdi, rsi
        jb objtool_LBB48_47
        cmp rdi, rcx
        jb objtool_LBB48_47
        mov edi, dword[mapped_end]
        add rsi, rcx
        cmp rsi, rdi
        jbe objtool_LBB48_22
        mov dword[mapped_end], esi
objtool_LBB48_22:
        cmp edx, 1
        jne objtool_LBB48_40
        mov rsi, qword[rbp - 128]
        cmp rcx, rsi
        ja objtool_LBB48_47
        mov rdi, qword[rbp - 160]
        mov edx, dword[input_size]
        sub rdx, rdi
        jb objtool_LBB48_47
        cmp rdx, rcx
        jb objtool_LBB48_47
        mov rdx, qword[rbp - 152]
        mov r8, rdx
        add r8, rsi
        jb objtool_LBB48_47
        add rcx, qword[rbp - 144]
        jb objtool_LBB48_47
        mov r9d, dword[elf32]
        test r9d, r9d
        je objtool_LBB48_31
        mov r10, 4294967296
        cmp r8, r10
        ja objtool_LBB48_47
        mov r8, 4294967296
        cmp rcx, r8
        ja objtool_LBB48_47
objtool_LBB48_31:
        or r9d, eax
        je objtool_LBB48_35
        mov rcx, qword[rbp - 120]
        cmp rcx, 2
        jb objtool_LBB48_35
        lea rax, [rcx - 1]
        test rcx, rax
        jne objtool_LBB48_47
        xor rdi, rdx
        test rax, rdi
        jne objtool_LBB48_47
objtool_LBB48_35:
        test rsi, rsi
        je objtool_LBB48_40
        cmp r14d, 1198371
        ja objtool_LBB48_47
        test r14d, r14d
        je objtool_LBB48_39
        lea eax, [r14 - 1]
        imul rax, rax, 56
        mov rsi, qword[rbp - 72]
        mov rcx, qword[rsi + rax + 40]
        add rcx, qword[rsi + rax + 16]
        cmp rdx, rcx
        jb objtool_LBB48_47
objtool_LBB48_39:
        inc r14d
        imul rax, rbx, 56
        mov rcx, qword[rbp - 120]
        mov rdx, qword[rbp - 72]
        mov qword[rdx + rax + 48], rcx
        movups xmm0, dqword[rbp - 168]
        movups xmm1, dqword[rbp - 152]
        movups xmm2, dqword[rbp - 136]
        movups dqword[rdx + rax + 32], xmm2
        movups dqword[rdx + rax + 16], xmm1
        movups dqword[rdx + rax], xmm0
        cmp qword[rbp - 144], 0
        mov eax, dword[rbp - 56]
        push 1
        pop rcx
        cmovne eax, ecx
        mov dword[rbp - 56], eax
objtool_LBB48_40:
        inc r12d
        jmp objtool_LBB48_12
objtool_LBB48_41:
        test r14d, r14d
        je objtool_LBB48_44
        cmp byte[extract_symbol], 0
        je objtool_LBB48_45
objtool_LBB48_43:
        mov r15b, 1
        jmp objtool_LBB48_48
objtool_LBB48_44:
        mov eax, dword[linked_image]
        or eax, dword[elf32]
        sete r15b
        jmp objtool_LBB48_48
objtool_LBB48_45:
        mov r13d, dword[linked_image]
        test r13d, r13d
        mov r8, qword[rbp - 72]
        je objtool_LBB48_56
        mov eax, dword[mapped_end]
        cmp qword[hdr+40], rax
        jae objtool_LBB48_49
objtool_LBB48_47:
        xor r15d, r15d
objtool_LBB48_48:
        movzx eax, r15b
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB48_49:
        cmp dword[rbp - 56], 0
        je objtool_LBB48_56
        imul rax, rbx, 56
        xor ecx, ecx
        xor edx, edx
objtool_LBB48_51:
        cmp rax, rcx
        je objtool_LBB48_56
        mov rsi, qword[r8 + rcx + 32]
        test rsi, rsi
        je objtool_LBB48_55
        mov rdi, qword[r8 + rcx + 24]
        cmp rdi, rdx
        jb objtool_LBB48_47
        add rdi, rsi
        mov rdx, rdi
objtool_LBB48_55:
        add rcx, 56
        jmp objtool_LBB48_51
objtool_LBB48_56:
        cmp dword[rbp - 56], 0
        sete al
        cmp r14d, 1
        setne cl
        and cl, al
        mov byte[rbp - 41], cl
        push 1
        pop r12
objtool_LBB48_57:
        test r13d, r13d
        lea rax, [sec_count]
        lea rcx, [original_count]
        cmove rax, rcx
        mov eax, dword[rax]
        cmp r12, rax
        setae r15b
        jae objtool_LBB48_43
        mov rbx, r12
        shl rbx, 6
        mov rax, qword[sections]
        mov qword[rbp - 64], rax
        mov rax, qword[rax + rbx + 8]
        test r13d, r13d
        je objtool_LBB48_64
        test al, 2
        jne objtool_LBB48_67
        mov rcx, qword[rbp - 64]
        cmp dword[rcx + rbx + 4], 8
        je objtool_LBB48_117
        mov eax, dword[mapped_end]
        cmp qword[rcx + rbx + 24], rax
        jae objtool_LBB48_117
        lea rdi, [rbp - 168]
        mov esi, r12d
        call elf_section
        cmp qword[rbp - 136], 0
        jne objtool_LBB48_47
        mov r13d, dword[linked_image]
        jmp objtool_LBB48_117
objtool_LBB48_64:
        xor r13d, r13d
        test al, 2
        je objtool_LBB48_117
        mov edi, r12d
        call raw_part
        test eax, eax
        je objtool_LBB48_117
        mov rax, rbx
        mov qword[rbp - 56], r12
        mov rcx, qword[rbp - 64]
        mov r13, qword[rcx + rbx + 32]
        jmp objtool_LBB48_104
objtool_LBB48_67:
        mov rax, qword[rbp - 64]
        mov rax, qword[rax + rbx + 32]
        test rax, rax
        je objtool_LBB48_117
        mov rcx, rax
        mov rax, qword[rbp - 64]
        mov eax, dword[rax + rbx + 4]
        cmp eax, 9
        mov qword[rbp - 56], r12
        mov qword[rbp - 88], rbx
        je objtool_LBB48_70
        cmp eax, 4
        jne objtool_LBB48_82
objtool_LBB48_70:
        mov rax, qword[rbp - 64]
        add rbx, rax
        add rbx, 32
        xor r12d, r12d
        mov r13, rcx
objtool_LBB48_71:
        mov ecx, r12d
        mov rax, r13
        xor edx, edx
        div qword[rbx + 24]
        cmp rax, rcx
        jbe objtool_LBB48_83
        lea rdi, [rbp - 168]
        mov rsi, qword[rbp - 56]
        mov edx, r12d
        call elf_reloc
        mov rdi, qword[rbp - 160]
        mov r13d, dword[elf32]
        test r13d, r13d
        jne objtool_LBB48_76
        mov eax, edi
        cmp eax, 5
        jne objtool_LBB48_76
        shr rdi, 32
        je objtool_LBB48_47
        mov rax, qword[payload]
        mov ecx, dword[rbx + 8]
        mov rax, qword[rax + 8*rcx]
        imul rcx, rdi, 24
        mov rcx, qword[rax + rcx + 16]
        jmp objtool_LBB48_79
objtool_LBB48_76:
        call reloc_width
        cmp eax, 67108865
        jb objtool_LBB48_78
        push 1
        pop rcx
        test r13d, r13d
        jne objtool_LBB48_80
        jmp objtool_LBB48_47
objtool_LBB48_78:
        mov ecx, eax
objtool_LBB48_79:
        test rcx, rcx
        je objtool_LBB48_81
objtool_LBB48_80:
        mov rdx, qword[rbp - 168]
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        call mapped_span
        test rax, rax
        je objtool_LBB48_47
objtool_LBB48_81:
        inc r12d
        mov r13, qword[rbx]
        jmp objtool_LBB48_71
objtool_LBB48_82:
        mov r13, rcx
        jmp objtool_LBB48_84
objtool_LBB48_83:
        mov eax, dword[rbx - 28]
        mov r12, qword[rbp - 56]
        mov rbx, qword[rbp - 88]
objtool_LBB48_84:
        cmp eax, 19
        jne objtool_LBB48_102
        mov eax, dword[elf32]
        xor edx, edx
        mov dword[rbp - 76], eax
        test eax, eax
        sete dl
        lea eax, [4*rdx]
        lea esi, [8*rax + 31]
        lea ecx, [rdx + 2]
        shl esi, cl
        lea ecx, [4*rdx + 4]
        neg rdx
        bts rdx, 32
        mov rax, qword[sections]
        mov rax, qword[rax + rbx + 32]
        mov qword[rbp - 208], rax
        mov rax, qword[payload]
        mov qword[rbp - 200], rax
        mov rax, rdx
        mov qword[rbp - 96], rsi
        sub rax, rsi
        mov qword[rbp - 184], rax
        sub rdx, rcx
        mov qword[rbp - 192], rdx
        xor edx, edx
        xor eax, eax
        mov qword[rbp - 176], r13
objtool_LBB48_86:
        mov esi, eax
        cmp qword[rbp - 208], rsi
        jbe objtool_LBB48_118
        mov rax, qword[rbp - 200]
        mov rax, qword[rax + 8*r12]
        mov r12d, dword[rax + rsi]
        cmp dword[rbp - 76], 0
        jne objtool_LBB48_89
        mov eax, dword[rax + rsi + 4]
        shl rax, 32
        or r12, rax
objtool_LBB48_89:
        test r12b, 1
        mov qword[rbp - 216], rsi
        jne objtool_LBB48_93
        cmp r12, qword[rbp - 192]
        ja objtool_LBB48_47
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        mov rdx, r12
        mov rbx, rcx
        call mapped_span
        test rax, rax
        je objtool_LBB48_47
        add r12, rbx
        mov rcx, rbx
        mov rdx, r12
        jmp objtool_LBB48_96
objtool_LBB48_93:
        lea rax, [rdx - 1]
        cmp rax, qword[rbp - 184]
        jae objtool_LBB48_47
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        mov qword[rbp - 104], rdx
        mov rbx, rcx
        mov rcx, qword[rbp - 96]
        call mapped_span
        mov rcx, rbx
        test rax, rax
        je objtool_LBB48_97
objtool_LBB48_95:
        mov rdx, qword[rbp - 104]
        add rdx, qword[rbp - 96]
        mov r13, qword[rbp - 176]
objtool_LBB48_96:
        mov rax, qword[rbp - 216]
        add eax, ecx
        mov r12, qword[rbp - 56]
        jmp objtool_LBB48_86
objtool_LBB48_97:
        mov r13, qword[rbp - 104]
objtool_LBB48_98:
        cmp r12, 2
        jb objtool_LBB48_95
        test r12b, 2
        je objtool_LBB48_101
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        mov rdx, r13
        mov rcx, rbx
        call mapped_span
        mov rcx, rbx
        test rax, rax
        je objtool_LBB48_47
objtool_LBB48_101:
        shr r12, 1
        add r13, rcx
        jmp objtool_LBB48_98
objtool_LBB48_102:
        mov rax, rbx
objtool_LBB48_103:
        mov rcx, qword[rbp - 64]
objtool_LBB48_104:
        mov rbx, rax
        mov r12, qword[rcx + rax + 16]
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        mov rdx, r12
        mov rcx, r13
        call mapped_span
        test rax, rax
        je objtool_LBB48_48
        mov rdi, r13
        mov r13d, dword[linked_image]
        test r13d, r13d
        je objtool_LBB48_108
        mov rcx, qword[rbp - 64]
        cmp dword[rcx + rbx + 4], 8
        jne objtool_LBB48_108
        sub r12, qword[rax + 16]
        cmp r12, qword[rax + 32]
        mov r12, qword[rbp - 56]
        jae objtool_LBB48_117
        jmp objtool_LBB48_48
objtool_LBB48_108:
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rcx + rbx + 24]
        mov rsi, qword[rax + 8]
        mov rcx, rdx
        sub rcx, rsi
        jb objtool_LBB48_48
        add rdx, rdi
        add rsi, qword[rax + 32]
        cmp rdx, rsi
        ja objtool_LBB48_48
        mov edx, dword[elf32]
        or edx, r13d
        je objtool_LBB48_113
        sub r12, qword[rax + 16]
        cmp r12, rcx
        mov r12, qword[rbp - 56]
        jne objtool_LBB48_48
        test r13d, r13d
        setne dl
        or dl, byte[rbp - 41]
        je objtool_LBB48_116
        jmp objtool_LBB48_117
objtool_LBB48_113:
        cmp byte[rbp - 41], 0
        je objtool_LBB48_115
        mov r12, qword[rbp - 56]
        jmp objtool_LBB48_117
objtool_LBB48_115:
        mov r12, qword[rbp - 56]
objtool_LBB48_116:
        mov rdx, qword[rbp - 64]
        add rdx, rbx
        add rdx, 16
        add rcx, qword[rax + 24]
        mov qword[rdx], rcx
objtool_LBB48_117:
        inc r12
        jmp objtool_LBB48_57
objtool_LBB48_118:
        mov rax, qword[rbp - 88]
        jmp objtool_LBB48_103
place_entry:
        push rbp
        mov rbp, rsp
        cmp byte[start_set], 1
        jne objtool_LBB49_2
        mov rax, qword[start_address]
        mov qword[rdi], rax
objtool_LBB49_2:
        mov rsi, qword[start_adjust]
        mov edx, dword[start_adjust+8]
        pop rbp
        jmp adjust
ihex_digit:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 48]
        cmp eax, 10
        jb objtool_LBB50_2
        or edi, 32
        lea eax, [rdi - 97]
        add edi, -87
        cmp eax, 6
        push -1
        pop rax
        cmovb eax, edi
objtool_LBB50_2:
        pop rbp
        ret
adjust:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        xor eax, eax
        cmp dl, 45
        jne objtool_LBB51_2
        sub rcx, rsi
        jb objtool_LBB51_4
objtool_LBB51_3:
        mov qword[rdi], rcx
        push 1
        pop rax
objtool_LBB51_4:
        pop rbp
        ret
objtool_LBB51_2:
        add rcx, rsi
        jae objtool_LBB51_3
        jmp objtool_LBB51_4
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
        je objtool_LBB52_37
        mov rax, qword[rbp - 88]
        mov qword[rbp - 48], rax
        shr rax, 32
        jne objtool_LBB52_37
        mov r13, qword[pad_to]
        mov rax, 4294967296
        cmp r13, rax
        ja objtool_LBB52_37
        mov r15, qword[new_symbols]
        mov ebx, r12d
        shr ebx, 1
objtool_LBB52_4:
        dec ebx
        cmp ebx, -1
        je objtool_LBB52_6
        mov rdi, r15
        mov esi, ebx
        mov edx, r12d
        call firmware_sift
        jmp objtool_LBB52_4
objtool_LBB52_6:
        mov ebx, r12d
        mov qword[rbp - 64], rbx
objtool_LBB52_7:
        cmp rbx, 1
        jbe objtool_LBB52_9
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
        jmp objtool_LBB52_7
objtool_LBB52_9:
        and dword[hex_window], 0
        cmp dword[hex_output], 5
        jne objtool_LBB52_15
        push 1
        pop rbx
        mov rax, qword[rbp - 48]
        mov rcx, r13
        lea r13, [rax + 1]
        cmp rcx, r13
        cmova r13, rcx
        test r12d, r12d
        je objtool_LBB52_12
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
objtool_LBB52_12:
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
        jbe objtool_LBB52_14
        mov dword[srec_chunk], eax
objtool_LBB52_14:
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
        je objtool_LBB52_37
objtool_LBB52_15:
        mov rax, qword[rbp - 64]
        shl rax, 4
        mov qword[rbp - 64], rax
        add rax, r15
        mov qword[rbp - 56], rax
        xor ebx, ebx
objtool_LBB52_16:
        cmp qword[rbp - 64], rbx
        je objtool_LBB52_26
        mov r12d, dword[r15 + rbx]
        cmp r12, r14
        jb objtool_LBB52_37
        mov ecx, dword[r15 + rbx + 4]
        mov r13, qword[r15 + rbx + 8]
        test rbx, rbx
        je objtool_LBB52_22
        test byte[gap_set], 1
        je objtool_LBB52_22
        mov rdx, r12
        sub rdx, r14
        jbe objtool_LBB52_22
        mov rdi, r14
        mov r14d, ecx
        xor esi, esi
        call firmware_range
        mov ecx, r14d
        test eax, eax
        je objtool_LBB52_37
objtool_LBB52_22:
        mov r14d, ecx
        mov edi, ecx
        call byte_size
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        je objtool_LBB52_24
        mov rsi, r13
        mov r13, qword[rbp - 56]
        mov rdi, r13
        mov edx, r14d
        mov r14d, eax
        call copy_bytes
        mov eax, r14d
objtool_LBB52_24:
        mov r14d, eax
        mov rdi, r12
        mov rsi, r13
        mov rdx, r14
        call firmware_range
        test eax, eax
        je objtool_LBB52_37
        add r14, r12
        add rbx, 16
        jmp objtool_LBB52_16
objtool_LBB52_26:
        mov rdx, qword[pad_to]
        sub rdx, r14
        jbe objtool_LBB52_28
        mov rdi, r14
        xor esi, esi
        call firmware_range
        test eax, eax
        je objtool_LBB52_37
objtool_LBB52_28:
        cmp dword[hex_output], 5
        jne objtool_LBB52_30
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
objtool_LBB52_30:
        cmp qword[rbp - 48], 0
        je objtool_LBB52_36
        mov rcx, qword[rbp - 48]
        mov eax, ecx
        bswap eax
        mov dword[rbp - 80], eax
        cmp rcx, 1048575
        ja objtool_LBB52_33
        shr ecx, 12
        and cl, -16
        mov byte[rbp - 80], cl
        mov byte[rbp - 79], 0
        push 3
        jmp objtool_LBB52_34
objtool_LBB52_33:
        push 5
objtool_LBB52_34:
        pop rdi
        lea rdx, [rbp - 80]
        push 4
        pop rcx
        xor esi, esi
        call ihex_record
        test eax, eax
        je objtool_LBB52_37
objtool_LBB52_36:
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
objtool_LBB52_37:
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
objtool_LBB53_1:
        lea r8d, [2*rsi + 1]
        mov ecx, esi
        cmp r8d, edx
        jae objtool_LBB53_7
        add esi, esi
        add esi, 2
        cmp esi, edx
        jae objtool_LBB53_4
        mov r9d, r8d
        shl r9, 4
        mov r9d, dword[rdi + r9]
        mov r10d, esi
        shl r10, 4
        cmp r9d, dword[rdi + r10]
        jb objtool_LBB53_5
objtool_LBB53_4:
        mov esi, r8d
objtool_LBB53_5:
        mov r8d, esi
        shl r8, 4
        cmp eax, dword[rdi + r8]
        jae objtool_LBB53_7
        add r8, rdi
        shl rcx, 4
        movups xmm0, dqword[r8]
        movups dqword[rdi + rcx], xmm0
        jmp objtool_LBB53_1
objtool_LBB53_7:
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
        je objtool_LBB54_3
        mov eax, edi
        xor edx, edx
        div ecx
        test edx, edx
        je objtool_LBB54_3
        lea rax, [objtool_L_str_262]
        mov qword[transform_error], rax
        mov edi, 67108865
        jmp objtool_LBB54_5
objtool_LBB54_3:
        mov ecx, dword[stride]
        test ecx, ecx
        je objtool_LBB54_5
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
objtool_LBB54_5:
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
        ja objtool_LBB55_7
        mov rbx, rcx
        mov r12d, esi
        mov dword[rbp - 44], edi
        mov qword[rbp - 56], r8
        lea edi, [2*r13 + 6]
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB55_7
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
objtool_LBB55_3:
        sub r15d, 1
        jb objtool_LBB55_4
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
        jmp objtool_LBB55_3
objtool_LBB55_4:
        mov esi, r8d
        xor ecx, ecx
objtool_LBB55_5:
        cmp rsi, rcx
        je objtool_LBB55_6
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
        jmp objtool_LBB55_5
objtool_LBB55_6:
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
objtool_LBB55_7:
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
        jne objtool_LBB56_19
        xor r12d, r12d
        test al, al
        jne objtool_LBB56_28
        mov eax, 67108864
        sub eax, dword[used]
        shr eax, 1
        cmp rax, rbx
        jb objtool_LBB56_28
        test r14, r14
        je objtool_LBB56_4
objtool_LBB56_7:
        test rbx, rbx
        je objtool_LBB56_8
        mov r12, r15
        shr r12, 16
        mov eax, dword[hex_window]
        cmp eax, r12d
        je objtool_LBB56_17
        and word[rbp - 42], 0
        cmp r12d, 15
        ja objtool_LBB56_12
        mov eax, r12d
        shl al, 4
        mov byte[rbp - 42], al
        push 2
        pop rcx
        mov edi, ecx
        xor esi, esi
        lea rdx, [rbp - 42]
        jmp objtool_LBB56_15
objtool_LBB56_12:
        dec eax
        cmp eax, 14
        ja objtool_LBB56_14
        push 2
        pop rcx
        mov edi, ecx
        xor esi, esi
        lea rdx, [rbp - 42]
        call ihex_record
        test eax, eax
        je objtool_LBB56_27
objtool_LBB56_14:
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
objtool_LBB56_15:
        call ihex_record
        test eax, eax
        je objtool_LBB56_27
        mov dword[hex_window], r12d
objtool_LBB56_17:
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
        je objtool_LBB56_28
        mov eax, r13d
        add r15, rax
        sub rbx, rax
        add rax, r14
        test r14, r14
        cmovne r14, rax
        jmp objtool_LBB56_7
objtool_LBB56_19:
        xor r12d, r12d
        test al, al
        jne objtool_LBB56_28
        mov eax, 67108864
        sub eax, dword[used]
        shr eax, 1
        cmp rax, rbx
        jb objtool_LBB56_28
        test r14, r14
        je objtool_LBB56_22
objtool_LBB56_25:
        test rbx, rbx
        je objtool_LBB56_8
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
        jne objtool_LBB56_25
objtool_LBB56_27:
        xor r12d, r12d
        jmp objtool_LBB56_28
objtool_LBB56_8:
        push 1
        pop r12
objtool_LBB56_28:
        mov eax, r12d
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB56_4:
        mov al, byte[gap_byte]
        xor ecx, ecx
objtool_LBB56_5:
        cmp rcx, 16
        je objtool_LBB56_7
        mov byte[rbp + rcx - 304], al
        inc rcx
        jmp objtool_LBB56_5
objtool_LBB56_22:
        mov al, byte[gap_byte]
        xor ecx, ecx
objtool_LBB56_23:
        cmp rcx, 252
        je objtool_LBB56_25
        mov byte[rbp + rcx - 304], al
        inc rcx
        jmp objtool_LBB56_23
copy_bytes:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, edx
        mov r9d, dword[stride]
        test r9d, r9d
        je objtool_LBB57_1
        mov r10d, dword[lane]
        mov r11d, dword[lane_width]
        mov ebx, dword[reverse_group]
objtool_LBB57_9:
        mov r14d, ecx
        sub r14d, r10d
        jbe objtool_LBB57_16
        cmp r11d, r14d
        cmovb r14d, r11d
        add r14d, r10d
        mov r8d, r10d
objtool_LBB57_11:
        cmp r8d, r14d
        jae objtool_LBB57_12
        mov edx, r8d
        test ebx, ebx
        je objtool_LBB57_15
        mov eax, r8d
        xor edx, edx
        div ebx
        lea eax, [rbx + r8]
        sub eax, edx
        not edx
        add edx, eax
objtool_LBB57_15:
        mov eax, edx
        mov al, byte[rsi + rax]
        mov byte[rdi], al
        inc rdi
        inc r8d
        jmp objtool_LBB57_11
objtool_LBB57_12:
        add r10d, r9d
        jmp objtool_LBB57_9
objtool_LBB57_1:
        mov eax, dword[reverse_group]
        test rax, rax
        je objtool_LBB57_17
        xor edx, edx
        push -1
        pop r8
objtool_LBB57_3:
        cmp edx, ecx
        jae objtool_LBB57_16
        mov r10, rax
        mov r9, rax
objtool_LBB57_5:
        sub r9, 1
        jb objtool_LBB57_6
        add r10d, r8d
        mov r10b, byte[rsi + r10]
        mov byte[rdi], r10b
        inc rdi
        mov r10, r9
        jmp objtool_LBB57_5
objtool_LBB57_6:
        add edx, eax
        add r8, rax
        jmp objtool_LBB57_3
objtool_LBB57_16:
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB57_17:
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
        js objtool_LBB58_1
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
objtool_LBB58_3:
        cmp rdx, rsi
        je objtool_LBB58_4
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
        jmp objtool_LBB58_3
objtool_LBB58_4:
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
        jmp objtool_LBB58_5
objtool_LBB58_1:
        xor eax, eax
objtool_LBB58_5:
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
        ja objtool_LBB59_7
        cmp rsi, 1
        adc rsi, 0
        mov ecx, dword[used]
        mov edx, 4294967295
        add rdx, rsi
        add rdx, rcx
        neg rsi
        and rsi, rdx
        cmp esi, 67108864
        ja objtool_LBB59_7
        mov edx, 67108864
        sub edx, esi
        cmp rdx, rdi
        jb objtool_LBB59_7
        push rbp
        mov rbp, rsp
        mov edx, ecx
        add rcx, qword[result_bytes]
        mov eax, esi
        sub eax, edx
        xor edx, edx
objtool_LBB59_4:
        cmp rax, rdx
        je objtool_LBB59_6
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB59_4
objtool_LBB59_6:
        mov eax, esi
        add eax, edi
        mov dword[used], eax
        mov eax, esi
        pop rbp
objtool_LBB59_7:
        ret
section_tables:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[sec_count]
        mov eax, dword[add_count]
        cmp byte[editing], 0
        jne objtool_LBB60_2
        test eax, eax
        je objtool_LBB60_3
objtool_LBB60_2:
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
objtool_LBB60_3:
        imul edi, ebx, 161
        call section_workspace
        test eax, eax
        je objtool_LBB60_4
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
objtool_LBB60_6:
        cmp rdi, 64
        je objtool_LBB60_8
        mov byte[rsi + rdi], 0
        inc rdi
        jmp objtool_LBB60_6
objtool_LBB60_8:
        lea rcx, [rcx + 8*rcx]
        xor esi, esi
objtool_LBB60_9:
        cmp rcx, rsi
        je objtool_LBB60_11
        mov byte[rdx + rsi], 0
        inc rsi
        jmp objtool_LBB60_9
objtool_LBB60_11:
        and qword[rax], 0
        push 1
        pop rax
        jmp objtool_LBB60_12
objtool_LBB60_4:
        xor eax, eax
objtool_LBB60_12:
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
        jb objtool_LBB61_5
        xor ebx, ebx
        cmp edi, 169449922
        ja objtool_LBB61_6
        mov rax, qword[section_workspace.large]
        test rax, rax
        jne objtool_LBB61_4
        mov edi, 169449922
        call workspace
        mov qword[section_workspace.large], rax
        test rax, rax
        je objtool_LBB61_6
objtool_LBB61_4:
        mov qword[sections], rax
objtool_LBB61_5:
        mov ebx, r14d
objtool_LBB61_6:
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
        je objtool_LBB62_2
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
objtool_LBB62_2:
        shl rax, 6
        add rsi, rax
        push 64
        pop rdx
        pop rbp
        jmp memcpy
strings:
        xor eax, eax
        cmp dword[sec_count], edi
        jbe objtool_LBB63_6
        push rbp
        mov rbp, rsp
        mov rdx, qword[sections]
        mov ecx, edi
        mov rsi, rcx
        shl rsi, 6
        cmp dword[rdx + rsi + 4], 3
        jne objtool_LBB63_5
        mov rdx, qword[rdx + rsi + 32]
        test rdx, rdx
        je objtool_LBB63_5
        mov rsi, qword[payload]
        mov rcx, qword[rsi + 8*rcx]
        cmp byte[rcx], 0
        jne objtool_LBB63_5
        xor eax, eax
        cmp byte[rcx + rdx - 1], 0
        sete al
objtool_LBB63_5:
        pop rbp
objtool_LBB63_6:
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
        jae objtool_LBB64_2
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB64_2:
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
objtool_LBB66_1:
        cmp ecx, 21
        ja objtool_LBB66_2
        mov r8, qword[rdi]
        cmp r8, rsi
        jae objtool_LBB66_2
        lea r9, [r8 + 1]
        mov qword[rdi], r9
        movzx r8d, byte[r8]
        mov r9d, r8d
        and r9d, 127
        shl r9d, cl
        or eax, r9d
        add ecx, 7
        test r8b, r8b
        js objtool_LBB66_1
        jmp objtool_LBB66_5
objtool_LBB66_2:
        mov eax, edx
objtool_LBB66_5:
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
        je objtool_LBB67_1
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
objtool_LBB67_1:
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
        je objtool_LBB68_12
        xor eax, eax
        test edi, edi
        je objtool_LBB68_37
        cmp edi, 40
        je objtool_LBB68_37
        mov ecx, edi
        and ecx, -2
        cmp ecx, 20
        je objtool_LBB68_35
        cmp ecx, 22
        je objtool_LBB68_34
        cmp edi, 41
        je objtool_LBB68_32
        push 4
        pop rax
        cmp edi, 5
        jb objtool_LBB68_37
        je objtool_LBB68_9
        cmp edi, 12
        jb objtool_LBB68_37
objtool_LBB68_9:
        cmp edi, 28
        ja objtool_LBB68_11
        mov edx, 286244864
        bt edx, edi
        jb objtool_LBB68_37
objtool_LBB68_11:
        and edi, -8
        cmp ecx, 42
        push 4
        pop rcx
        mov eax, 67108865
        cmove eax, ecx
        cmp edi, 32
        cmove eax, ecx
        jmp objtool_LBB68_37
objtool_LBB68_12:
        lea eax, [rdi - 19]
        cmp eax, 5
        jb objtool_LBB68_33
        lea eax, [rdi - 27]
        cmp eax, 5
        jb objtool_LBB68_32
        lea eax, [rdi - 2]
        cmp eax, 3
        jb objtool_LBB68_33
        lea eax, [rdi - 6]
        cmp eax, 3
        jb objtool_LBB68_32
        lea eax, [rdi - 9]
        cmp eax, 3
        jb objtool_LBB68_33
        lea eax, [rdi - 16]
        cmp eax, 3
        jb objtool_LBB68_32
        lea eax, [rdi - 41]
        cmp eax, 3
        jb objtool_LBB68_33
        lea eax, [rdi - 12]
        cmp eax, 2
        jb objtool_LBB68_35
        lea eax, [rdi - 14]
        cmp eax, 2
        jb objtool_LBB68_34
        lea eax, [rdi - 24]
        cmp eax, 2
        jb objtool_LBB68_32
        lea eax, [rdi - 37]
        cmp eax, 2
        jb objtool_LBB68_32
        xor eax, eax
        test edi, edi
        je objtool_LBB68_37
        cmp edi, 1
        je objtool_LBB68_32
        cmp edi, 26
        je objtool_LBB68_33
        cmp edi, 32
        je objtool_LBB68_33
        cmp edi, 33
        je objtool_LBB68_32
        cmp edi, 34
        je objtool_LBB68_33
        cmp edi, 35
        je objtool_LBB68_37
        cmp edi, 36
        jne objtool_LBB68_38
        push 16
        jmp objtool_LBB68_36
objtool_LBB68_32:
        push 8
        jmp objtool_LBB68_36
objtool_LBB68_33:
        push 4
        jmp objtool_LBB68_36
objtool_LBB68_34:
        push 1
        jmp objtool_LBB68_36
objtool_LBB68_35:
        push 2
objtool_LBB68_36:
        pop rax
objtool_LBB68_37:
        pop rbp
        ret
objtool_LBB68_38:
        mov eax, 67108865
        jmp objtool_LBB68_37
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
        je objtool_LBB69_1
        xor ecx, ecx
        cmp ax, -256
        cmovae eax, ecx
        movzx eax, ax
        jmp objtool_LBB69_3
objtool_LBB69_1:
        mov rax, qword[payload]
        mov ecx, dword[shndx]
        mov rax, qword[rax + 8*rcx]
        shl ebx, 2
        mov eax, dword[rax + rbx]
objtool_LBB69_3:
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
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
        js objtool_LBB70_2
        mov edi, r15d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
objtool_LBB70_2:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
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
        je objtool_LBB71_6
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB71_6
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
        js objtool_LBB71_5
        mov r12d, eax
        mov rdi, r15
        call add_string
        test eax, eax
        js objtool_LBB71_5
        mov edi, r12d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov r13d, r12d
objtool_LBB71_5:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB71_6:
        mov rdi, r15
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp add_string
relocation_table:
        push rbp
        mov rbp, rsp
        push rbx
        mov r11d, dword[rdx + 24]
        movzx ebx, word[rdx + 32]
        test byte[rdx + 39], 1
        jne objtool_LBB72_1
        test ebx, ebx
        je objtool_LBB72_13
objtool_LBB72_9:
        xor r10d, r10d
        cmp r11d, ecx
        jb objtool_LBB72_15
        sub esi, r11d
        jb objtool_LBB72_15
        xor r10d, r10d
        push 10
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp ebx, eax
        jbe objtool_LBB72_14
        jmp objtool_LBB72_15
objtool_LBB72_1:
        mov eax, esi
        sub eax, r11d
        setb dl
        xor r10d, r10d
        cmp ebx, 65535
        jne objtool_LBB72_15
        cmp r11d, ecx
        jb objtool_LBB72_15
        test dl, dl
        jne objtool_LBB72_15
        cmp eax, 10
        jb objtool_LBB72_15
        mov ebx, dword[rdi + r11]
        cmp ebx, 65536
        jb objtool_LBB72_15
        cmp dword[rdi + r11 + 4], 0
        jne objtool_LBB72_15
        cmp word[rdi + r11 + 8], 0
        jne objtool_LBB72_15
        dec ebx
        add r11d, 10
        jmp objtool_LBB72_9
objtool_LBB72_13:
        xor ebx, ebx
objtool_LBB72_14:
        mov dword[r8], r11d
        mov dword[r9], ebx
        push 1
        pop r10
objtool_LBB72_15:
        mov eax, r10d
        pop rbx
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
        jne objtool_LBB73_11
        cmp byte[only], 1
        jne objtool_LBB73_3
        xor r14d, r14d
        xor edi, edi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB73_11
objtool_LBB73_3:
        lea rsi, [objtool_L_str_278]
        mov rdi, rbx
        call starts
        mov r14b, 1
        test eax, eax
        jne objtool_LBB73_8
        lea rsi, [objtool_L_str_277]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB73_8
        lea rsi, [objtool_L_str_279]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB73_8
        lea rsi, [objtool_L_str_292]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB73_8
        lea rsi, [objtool_L_str_293]
        mov rdi, rbx
        call same
        test eax, eax
        setne r14b
objtool_LBB73_8:
        mov r15d, dword[dwo]
        test r15d, r15d
        je objtool_LBB73_10
        lea rsi, [objtool_L_str_294]
        mov rdi, rbx
        call ends
        test eax, eax
        sete cl
        xor r14b, 1
        or r14b, cl
        cmp r15d, 2
        movzx r14d, r14b
        cmove r14d, eax
        jmp objtool_LBB73_11
objtool_LBB73_10:
        and r14b, byte[debug]
        xor r14b, 1
        movzx r14d, r14b
objtool_LBB73_11:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
read_segment:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, esi
        mov rbx, rdi
        mov rcx, qword[source_bytes]
        add rcx, qword[hdr+32]
        movzx esi, word[hdr+54]
        imul esi, eax
        add rsi, rcx
        cmp dword[elf32], 0
        je objtool_LBB74_2
        mov eax, dword[rsi]
        mov dword[rbx], eax
        mov eax, dword[rsi + 24]
        mov dword[rbx + 4], eax
        movsd xmm0, qword[rsi + 4]
        xorps xmm1, xmm1
        unpcklps xmm0, xmm1
        movups dqword[rbx + 8], xmm0
        movsd xmm0, qword[rsi + 12]
        unpcklps xmm0, xmm1
        movups dqword[rbx + 24], xmm0
        mov eax, dword[rsi + 20]
        mov qword[rbx + 40], rax
        mov eax, dword[rsi + 28]
        mov qword[rbx + 48], rax
        jmp objtool_LBB74_3
objtool_LBB74_2:
        push 56
        pop rdx
        mov rdi, rbx
        call memcpy
objtool_LBB74_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
mapped_span:
        push rbp
        mov rbp, rsp
        xor eax, eax
objtool_LBB75_1:
        cmp eax, esi
        jae objtool_LBB75_5
        lea r8d, [rax + rsi]
        shr r8d, 1
        imul r9, r8, 56
        cmp qword[rdi + r9 + 16], rdx
        ja objtool_LBB75_3
        inc r8d
        mov eax, r8d
        jmp objtool_LBB75_1
objtool_LBB75_3:
        mov esi, r8d
        jmp objtool_LBB75_1
objtool_LBB75_5:
        test eax, eax
        je objtool_LBB75_6
        mov eax, eax
        imul rax, rax, 56
        mov rsi, qword[rdi + rax - 16]
        sub rsi, rcx
        jae objtool_LBB75_8
objtool_LBB75_6:
        xor eax, eax
        jmp objtool_LBB75_9
objtool_LBB75_8:
        add rdi, rax
        sub rdx, qword[rdi - 40]
        add rdi, -56
        xor eax, eax
        cmp rdx, rsi
        cmovbe rax, rdi
objtool_LBB75_9:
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
        je objtool_LBB76_8
        cmp qword[rcx + rdx + 32], 0
        je objtool_LBB76_8
        cmp byte[only], 0
        jne objtool_LBB76_4
        test byte[rcx + rdx + 8], 2
        je objtool_LBB76_8
objtool_LBB76_4:
        cmp dword[shstrings], edi
        je objtool_LBB76_8
        cmp dword[symtab], edi
        je objtool_LBB76_8
        cmp dword[strtab], edi
        je objtool_LBB76_8
        cmp dword[shndx], edi
        je objtool_LBB76_8
        mov rcx, qword[names]
        mov rdi, qword[rcx + 8*rax]
        pop rbp
        jmp selected
objtool_LBB76_8:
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
objtool_LBB77_1:
        dec ebx
        test ebx, ebx
        jle objtool_LBB77_2
        mov rdi, qword[r15 - 42]
        add r15, -24
        mov rsi, r12
        call pattern_match
        test eax, eax
        je objtool_LBB77_1
        mov byte[r15], 1
        mov r13b, byte[r15 - 2]
        mov rsi, qword[r15 - 10]
        cmp r13b, 61
        jne objtool_LBB77_3
        mov rbx, qword[rbp - 48]
        mov qword[rbx + 16], rsi
        jmp objtool_LBB77_9
objtool_LBB77_2:
        mov rsi, qword[rbp - 56]
objtool_LBB77_3:
        test r13b, r13b
        je objtool_LBB77_11
        movzx edx, r13b
        cmp edx, 61
        mov rbx, qword[rbp - 48]
        je objtool_LBB77_9
        lea rdi, [rbx + 16]
        call adjust
        test eax, eax
        je objtool_LBB77_10
objtool_LBB77_9:
        mov rax, qword[rbx + 16]
        add rax, qword[rbx + 32]
        jae objtool_LBB77_11
objtool_LBB77_10:
        lea rax, [objtool_L_str_295]
        mov qword[address_error], rax
        xor r14d, r14d
objtool_LBB77_11:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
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
        je objtool_LBB78_1
        mov rdi, r15
        call length
        mov r14d, eax
        jmp objtool_LBB78_3
objtool_LBB78_1:
        xor r14d, r14d
objtool_LBB78_3:
        mov qword[rbp - 48], r12
        mov rdi, r12
        call length
        mov r12d, eax
        xor eax, eax
objtool_LBB78_4:
        cmp rax, 8
        je objtool_LBB78_6
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB78_4
objtool_LBB78_6:
        test r13d, r13d
        je objtool_LBB78_14
        test byte[short_coff_sections], 1
        je objtool_LBB78_14
        test r14d, r14d
        mov rax, r15
        cmove rax, qword[rbp - 48]
        cmp byte[rax], 47
        jne objtool_LBB78_10
        lea rax, [objtool_L_str_305]
        mov qword[transform_error], rax
        jmp objtool_LBB78_22
objtool_LBB78_14:
        lea eax, [r12 + r14]
        cmp eax, 8
        ja objtool_LBB78_21
        test r13d, r13d
        je objtool_LBB78_17
        test r14d, r14d
        mov rax, r15
        cmove rax, qword[rbp - 48]
        cmp byte[rax], 47
        jne objtool_LBB78_17
objtool_LBB78_21:
        mov rdi, r15
        mov rsi, qword[rbp - 48]
        call add_prefixed
        test eax, eax
        js objtool_LBB78_22
        mov ecx, eax
        sub ecx, dword[rbp - 52]
        test r13d, r13d
        je objtool_LBB78_30
        push 1
        pop rdi
        push 10
        pop rsi
        mov eax, ecx
objtool_LBB78_25:
        cmp eax, 9
        jbe objtool_LBB78_26
        inc edi
        xor edx, edx
        div esi
        jmp objtool_LBB78_25
objtool_LBB78_22:
        xor r14d, r14d
        jmp objtool_LBB78_32
objtool_LBB78_10:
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
        je objtool_LBB78_12
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r12
        call memcpy
objtool_LBB78_12:
        push 1
        pop r14
        test r13d, r13d
        je objtool_LBB78_32
        add rbx, r12
        mov edx, r13d
        mov rdi, rbx
        mov rsi, qword[rbp - 48]
        call memcpy
        jmp objtool_LBB78_32
objtool_LBB78_17:
        test r14d, r14d
        je objtool_LBB78_18
        mov r14d, r14d
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r14
        call memcpy
        jmp objtool_LBB78_20
objtool_LBB78_26:
        xor r14d, r14d
        cmp edi, 8
        jae objtool_LBB78_32
        mov byte[rbx], 47
        mov edi, edi
        push 1
        pop r14
        mov r8, rdi
objtool_LBB78_28:
        sub r8, 1
        jb objtool_LBB78_32
        mov eax, ecx
        xor edx, edx
        div esi
        or dl, 48
        mov byte[rbx + rdi], dl
        mov rdi, r8
        mov ecx, eax
        jmp objtool_LBB78_28
objtool_LBB78_30:
        mov dword[rbx + 4], ecx
        jmp objtool_LBB78_31
objtool_LBB78_18:
        xor r14d, r14d
objtool_LBB78_20:
        add rbx, r14
        mov edx, r12d
        mov rdi, rbx
        mov rsi, qword[rbp - 48]
        call memcpy
objtool_LBB78_31:
        push 1
        pop r14
objtool_LBB78_32:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
output_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test rdi, rdi
        je objtool_LBB79_1
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB79_8
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB79_5
        mov rbx, qword[rax + 16]
objtool_LBB79_5:
        cmp qword[symbol_prefix], 0
        je objtool_LBB79_8
        mov rdi, rbx
        call length
        inc eax
        mov edi, dword[prefix_len]
        mov ecx, 67108864
        sub ecx, edi
        cmp eax, ecx
        jbe objtool_LBB79_7
objtool_LBB79_1:
        xor ebx, ebx
objtool_LBB79_8:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB79_7:
        mov r14, qword[name_buffer]
        add rdi, r14
        mov edx, eax
        mov rsi, rbx
        call memcpy
        mov rbx, r14
        jmp objtool_LBB79_8
reserve_name:
        push 1
        pop rax
        cmp byte[renaming], 1
        jne objtool_LBB80_14
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB80_13
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB80_4
        mov byte[rax + 44], 1
        movzx ecx, byte[rax + 45]
objtool_LBB80_11:
        mov dword[name_conflict], ecx
        jmp objtool_LBB80_12
objtool_LBB80_4:
        mov eax, dword[rule_count]
        xor r14d, r14d
        test eax, eax
        cmovle eax, r14d
        imul r12, rax, 48
        lea r15, [rules]
objtool_LBB80_5:
        cmp r12, r14
        je objtool_LBB80_9
        cmp dword[r14 + r15], 6
        jne objtool_LBB80_8
        mov rdi, qword[r14 + r15 + 16]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB80_10
objtool_LBB80_8:
        add r14, 48
        jmp objtool_LBB80_5
objtool_LBB80_9:
        mov ecx, dword[name_conflict]
objtool_LBB80_12:
        xor eax, eax
        test ecx, ecx
        sete al
objtool_LBB80_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
objtool_LBB80_14:
        ret
objtool_LBB80_10:
        mov byte[r14 + r15 + 45], 1
        movzx ecx, byte[r14 + r15 + 44]
        jmp objtool_LBB80_11
prefix_for:
        xor eax, eax
        cmp dword[original_count], edi
        jbe objtool_LBB81_9
        cmp dword[shstrings], edi
        je objtool_LBB81_9
        cmp dword[symtab], edi
        je objtool_LBB81_9
        cmp dword[strtab], edi
        je objtool_LBB81_9
        cmp dword[shndx], edi
        je objtool_LBB81_9
        push rbp
        mov rbp, rsp
        mov rax, qword[alloc_prefix]
        test rax, rax
        je objtool_LBB81_7
        mov rcx, qword[sections]
        mov edx, edi
        shl rdx, 6
        test byte[rcx + rdx + 8], 2
        jne objtool_LBB81_8
objtool_LBB81_7:
        mov rax, qword[section_prefix]
objtool_LBB81_8:
        pop rbp
objtool_LBB81_9:
        ret
symbol_name:
        mov esi, edi
        cmp dword[input_format], 1
        jne objtool_LBB82_2
        mov eax, esi
        lea rcx, [resource_name]
        mov rax, qword[rcx + 8*rax]
        ret
objtool_LBB82_2:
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
debug_extent:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov eax, edi
        mov r15, qword[result_bytes]
        movzx r12d, word[hdr+54]
        add r15, qword[hdr+32]
        cmp qword[rsi + 32], 0
        je objtool_LBB83_2
        mov r13, qword[rbx + 8]
        jmp objtool_LBB83_11
objtool_LBB83_2:
        cmp dword[rbx], 1
        jne objtool_LBB83_3
        mov r13, qword[rbx + 48]
        cmp r13, 2
        jb objtool_LBB83_3
        dec r13
        and r13, qword[rbx + 16]
        mov r14d, dword[used]
        mov rdi, r13
        sub rdi, r14
        jbe objtool_LBB83_11
        mov dword[rbp - 44], eax
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB83_7
        mov ecx, r14d
        add r14, qword[result_bytes]
        mov eax, dword[used]
        sub eax, ecx
        xor ecx, ecx
objtool_LBB83_9:
        cmp rax, rcx
        je objtool_LBB83_10
        mov byte[r14 + rcx], 0
        inc rcx
        jmp objtool_LBB83_9
objtool_LBB83_3:
        xor r13d, r13d
objtool_LBB83_11:
        imul r12d, eax
        cmp dword[elf32], 0
        je objtool_LBB83_14
        mov rcx, qword[rbx + 32]
        mov rdx, rcx
        or rdx, r13
        xor eax, eax
        shr rdx, 32
        jne objtool_LBB83_16
        mov dword[r15 + r12 + 4], r13d
        mov dword[r15 + r12 + 16], ecx
        jmp objtool_LBB83_15
objtool_LBB83_14:
        mov qword[r15 + r12 + 8], r13
        mov rax, qword[rbx + 32]
        mov qword[r15 + r12 + 32], rax
objtool_LBB83_15:
        push 1
        pop rax
objtool_LBB83_16:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB83_10:
        mov eax, dword[rbp - 44]
        jmp objtool_LBB83_11
objtool_LBB83_7:
        xor eax, eax
        jmp objtool_LBB83_16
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
objtool_LBB84_1:
        mov dword[rdi + 20], edx
        cmp edx, 8
        jb objtool_LBB84_4
        mov rcx, qword[rdi]
        cmp rcx, qword[rdi + 8]
        je objtool_LBB84_3
        lea rdx, [rcx + 1]
        mov qword[rdi], rdx
        mov byte[rcx], sil
        mov esi, dword[rdi + 16]
        mov edx, dword[rdi + 20]
        shr esi, 8
        mov dword[rdi + 16], esi
        add edx, -8
        jmp objtool_LBB84_1
objtool_LBB84_3:
        xor eax, eax
objtool_LBB84_4:
        pop rbp
        ret
send_literal:
        push rbp
        mov rbp, rsp
        cmp esi, 143
        ja objtool_LBB85_4
        add esi, 48
objtool_LBB85_2:
        push 8
        jmp objtool_LBB85_3
objtool_LBB85_4:
        cmp esi, 255
        ja objtool_LBB85_6
        or esi, 256
        push 9
        jmp objtool_LBB85_3
objtool_LBB85_6:
        cmp esi, 279
        ja objtool_LBB85_8
        add esi, -256
        push 7
objtool_LBB85_3:
        pop rdx
        pop rbp
        jmp send_code
objtool_LBB85_8:
        add esi, -88
        jmp objtool_LBB85_2
send_code:
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor esi, esi
        mov ecx, edx
objtool_LBB86_1:
        sub ecx, 1
        jb objtool_LBB86_3
        mov r8d, eax
        and r8d, 1
        lea esi, [r8 + 2*rsi]
        shr eax, 1
        jmp objtool_LBB86_1
objtool_LBB86_3:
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
        db 32,116,97,114,103,101,116,115,32,102,111,114,32,105,51,56,54,32,97,110,100,32,105,51,56,54,58,120,56,54,45,54,52,13,10,32,32,101,108,102,51,50,45,105,51,56,54,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,76,70,51,50,32,114,101,108,111,99,97,116,97,98,108,101,32,111,98,106,101,99,116,115,13,10,32,32,101,108,102,54,52,45,120,56,54,45,54,52,32,32,32,32,32,32,32,32,32,32,32,32,32,69,76,70,54,52,32,114,101,108,111,99,97,116,97,98,108,101,32,111,98,106,101,99,116,115,13,10,32,32,101,108,102,51,50,45,105,51,56,54,44,32,101,108,102,54,52,45,120,56,54,45,54,52,32,108,105,110,107,101,100,32,105,109,97,103,101,32,115,116,114,105,112,112,105,110,103,13,10,32,32,112,101,45,105,51,56,54,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,105,51,56,54,32,67,79,70,70,32,111,98,106,101,99,116,115,32,97,110,100,32,66,105,103,79,98,106,13,10,32,32,112,101,45,120,56,54,45,54,52,44,32,112,101,105,45,120,56,54,45,54,52,32,32,32,32,65,77,68,54,52,32,67,79,70,70,32,111,98,106,101,99,116,115,32,97,110,100,32,66,105,103,79,98,106,13,10,32,32,112,101,105,45,105,51,56,54,44,32,112,101,105,45,120,56,54,45,54,52,32,32,32,32,32,80,69,51,50,32,97,110,100,32,80,69,51,50,43,32,105,109,97,103,101,32,115,116,114,105,112,112,105,110,103,13,10,32,32,98,105,110,97,114,121,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,114,97,119,32,98,121,116,101,115,13,10,0
objtool_L_str_7:
        db 32,32,112,101,45,105,51,56,54,32,116,111,32,101,108,102,51,50,45,105,51,56,54,32,32,32,32,77,83,32,67,79,70,70,32,111,98,106,101,99,116,115,32,97,110,100,32,97,114,99,104,105,118,101,115,13,10,32,32,101,108,102,51,50,45,105,51,56,54,44,32,101,108,102,54,52,45,120,56,54,45,54,52,32,108,105,110,107,101,100,32,105,109,97,103,101,32,101,120,116,114,97,99,116,105,111,110,13,10,32,32,112,101,105,45,105,51,56,54,44,32,112,101,105,45,120,56,54,45,54,52,32,32,32,32,32,80,69,51,50,32,97,110,100,32,80,69,51,50,43,32,105,109,97,103,101,115,13,10,32,32,105,104,101,120,44,32,115,114,101,99,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,102,105,114,109,119,97,114,101,32,114,101,99,111,114,100,115,13,10,0
objtool_L_str_8:
        db 115,116,114,105,112,32,91,45,115,124,45,83,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,93,32,91,45,111,32,102,105,108,101,93,32,111,98,106,101,99,116,46,46,46,13,10,0
objtool_L_str_9:
        db 111,98,106,99,111,112,121,32,91,45,73,32,98,105,110,97,114,121,93,32,91,45,79,32,98,105,110,97,114,121,124,101,108,102,51,50,45,105,51,56,54,124,101,108,102,54,52,45,120,56,54,45,54,52,93,32,105,110,112,117,116,32,91,111,117,116,112,117,116,93,13,10,32,32,45,79,32,105,104,101,120,32,91,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,93,32,32,32,45,73,32,105,104,101,120,32,45,79,32,98,105,110,97,114,121,13,10,32,32,45,79,32,115,114,101,99,32,91,45,45,115,114,101,99,45,108,101,110,32,98,121,116,101,115,93,32,91,45,45,115,114,101,99,45,102,111,114,99,101,83,51,93,32,91,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,93,13,10,32,32,45,73,32,115,114,101,99,32,45,79,32,98,105,110,97,114,121,124,105,104,101,120,124,115,114,101,99,13,10,32,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,99,111,117,110,116,32,32,32,45,105,32,115,116,114,105,100,101,32,45,98,32,98,121,116,101,32,91,45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,32,119,105,100,116,104,93,13,10,32,32,45,45,103,97,112,45,102,105,108,108,32,98,121,116,101,32,32,32,45,45,112,97,100,45,116,111,32,101,110,100,45,97,100,100,114,101,115,115,13,10,32,32,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,32,32,32,45,45,99,104,97,110,103,101,45,115,116,97,114,116,32,100,101,108,116,97,32,32,32,45,45,99,104,97,110,103,101,45,97,100,100,114,101,115,115,101,115,32,100,101,108,116,97,13,10,32,32,45,45,97,100,106,117,115,116,45,115,116,97,114,116,32,100,101,108,116,97,32,32,32,45,45,97,100,106,117,115,116,45,118,109,97,32,100,101,108,116,97,13,10,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,97,100,100,114,101,115,115,32,110,97,109,101,123,61,124,43,124,45,125,118,97,108,117,101,32,32,32,45,45,110,111,45,99,104,97,110,103,101,45,119,97,114,110,105,110,103,115,13,10,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,32,40,69,76,70,41,32,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,32,40,98,105,110,97,114,121,41,13,10,32,32,45,106,32,115,101,99,116,105,111,110,32,32,32,45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,32,111,108,100,61,110,101,119,91,44,102,108,97,103,115,93,32,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,32,111,108,100,61,110,101,119,13,10,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,32,102,105,108,101,32,32,32,45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,32,112,114,101,102,105,120,13,10,32,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,108,111,99,97,108,124,103,108,111,98,97,108,124,119,101,97,107,93,91,44,102,117,110,99,116,105,111,110,124,111,98,106,101,99,116,93,91,44,98,101,102,111,114,101,61,110,97,109,101,93,13,10,32,32,45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,32,32,32,45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,13,10,32,32,45,45,108,111,110,103,45,115,101,99,116,105,111,110,45,110,97,109,101,115,32,101,110,97,98,108,101,124,100,105,115,97,98,108,101,124,107,101,101,112,32,32,40,67,79,70,70,41,13,10,32,32,45,45,115,117,98,115,121,115,116,101,109,32,110,97,109,101,91,58,109,97,106,111,114,91,46,109,105,110,111,114,93,93,32,32,40,80,69,32,105,109,97,103,101,115,41,13,10,32,32,45,45,115,116,97,99,107,32,114,101,115,101,114,118,101,91,44,99,111,109,109,105,116,93,32,32,32,45,45,104,101,97,112,32,114,101,115,101,114,118,101,91,44,99,111,109,109,105,116,93,32,32,40,80,69,32,105,109,97,103,101,115,41,13,10,32,32,45,76,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,13,10,32,32,45,71,32,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,87,32,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,119,101,97,107,101,110,13,10,32,32,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,32,110,97,109,101,13,10,32,32,45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,115,121,109,98,111,108,115,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,124,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,97,100,100,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,13,10,32,32,45,45,101,120,116,114,97,99,116,45,115,121,109,98,111,108,32,32,40,107,101,101,112,32,115,121,109,98,111,108,115,32,119,105,116,104,111,117,116,32,115,101,99,116,105,111,110,32,100,97,116,97,32,111,114,32,114,101,108,111,99,97,116,105,111,110,115,41,13,10,32,32,45,45,101,120,116,114,97,99,116,45,100,119,111,32,32,40,114,101,116,97,105,110,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,32,111,110,108,121,41,13,10,32,32,45,45,99,111,109,112,114,101,115,115,45,100,101,98,117,103,45,115,101,99,116,105,111,110,115,91,61,122,108,105,98,124,122,108,105,98,45,103,97,98,105,124,122,108,105,98,45,103,110,117,124,110,111,110,101,93,13,10,32,32,45,45,100,101,99,111,109,112,114,101,115,115,45,100,101,98,117,103,45,115,101,99,116,105,111,110,115,32,32,40,69,76,70,32,111,98,106,101,99,116,115,32,97,110,100,32,108,105,110,107,101,100,32,105,109,97,103,101,115,41,13,10,32,32,45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,32,102,105,108,101,13,10,32,32,45,45,100,117,109,112,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,32,110,97,109,101,61,102,108,97,103,115,13,10,0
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
        db 97,114,99,104,105,118,101,32,110,97,109,101,32,116,97,98,108,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_210:
        db 117,110,101,120,112,101,99,116,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,32,102,111,114,109,97,116,0
objtool_L_str_211:
        db 117,110,114,101,99,111,103,110,105,122,101,100,32,105,110,100,101,120,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,0
objtool_L_str_212:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_213:
        db 35,49,47,0
objtool_L_str_214:
        db 97,114,99,104,105,118,101,32,111,114,32,115,121,109,98,111,108,32,105,110,100,101,120,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_215:
        db 47,83,89,77,54,52,47,0
objtool_L_str_216:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
objtool_L_str_217:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
objtool_L_str_218:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
objtool_L_str_219:
        db 95,95,46,83,89,77,68,69,70,0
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
        db 99,97,110,110,111,116,32,97,100,100,32,115,121,109,98,111,108,115,32,116,111,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_230:
        db 69,76,70,32,111,112,101,114,97,116,105,111,110,32,111,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_231:
        db 95,95,105,109,112,95,0
objtool_L_str_232:
        db 99,97,110,110,111,116,32,115,116,114,105,112,32,97,32,67,79,70,70,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_233:
        db 99,97,110,110,111,116,32,114,101,110,97,109,101,32,111,114,32,115,104,97,100,111,119,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_234:
        db 49,48,48,54,52,52,0
objtool_L_str_235:
        db 35,49,47,50,48,32,32,32,32,32,32,32,32,32,32,32,0
objtool_L_str_236:
        db 99,97,110,110,111,116,32,99,111,109,98,105,110,101,32,98,121,116,101,32,116,114,97,110,115,102,111,114,109,115,32,119,105,116,104,32,115,101,99,116,105,111,110,32,102,105,108,101,115,32,111,114,32,100,101,98,117,103,32,115,112,108,105,116,116,105,110,103,0
objtool_L_str_237:
        db 105,110,118,97,108,105,100,44,32,111,118,101,114,108,97,112,112,105,110,103,32,111,114,32,111,118,101,114,115,105,122,101,100,32,102,105,114,109,119,97,114,101,32,105,110,112,117,116,0
objtool_L_str_238:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
objtool_L_str_239:
        db 69,76,70,32,99,108,97,115,115,32,100,111,101,115,32,110,111,116,32,109,97,116,99,104,32,116,97,114,103,101,116,0
objtool_L_str_240:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,69,76,70,51,50,32,105,110,112,117,116,0
objtool_L_str_241:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,69,76,70,54,52,32,105,110,112,117,116,0
objtool_L_str_242:
        db 117,110,115,117,112,112,111,114,116,101,100,32,105,110,112,117,116,32,102,111,114,109,97,116,0
objtool_L_str_243:
        db 80,69,32,109,97,99,104,105,110,101,32,100,111,101,115,32,110,111,116,32,109,97,116,99,104,32,116,97,114,103,101,116,0
objtool_L_str_244:
        db 117,110,115,117,112,112,111,114,116,101,100,32,105,51,56,54,32,67,79,70,70,32,116,111,32,69,76,70,51,50,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_245:
        db 97,100,100,105,110,103,32,115,121,109,98,111,108,115,32,114,101,113,117,105,114,101,115,32,111,98,106,101,99,116,32,111,117,116,112,117,116,0
objtool_L_str_246:
        db 115,121,109,98,111,108,32,98,105,110,100,105,110,103,32,114,101,113,117,105,114,101,115,32,69,76,70,32,111,117,116,112,117,116,0
objtool_L_str_247:
        db 115,112,108,105,116,32,68,87,65,82,70,32,114,101,113,117,105,114,101,115,32,69,76,70,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,0
objtool_L_str_248:
        db 115,101,112,97,114,97,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,32,114,101,113,117,105,114,101,115,32,69,76,70,32,111,117,116,112,117,116,0
objtool_L_str_249:
        db 100,101,98,117,103,32,99,111,109,112,114,101,115,115,105,111,110,32,111,112,116,105,111,110,115,32,114,101,113,117,105,114,101,32,69,76,70,32,105,110,112,117,116,0
objtool_L_str_250:
        db 115,101,99,116,105,111,110,32,109,97,116,99,104,101,115,32,98,111,116,104,32,114,101,109,111,118,101,32,97,110,100,32,99,111,112,121,32,111,112,116,105,111,110,115,0
objtool_L_str_251:
        db 115,101,99,116,105,111,110,32,102,105,108,101,115,32,114,101,113,117,105,114,101,32,69,76,70,32,111,98,106,101,99,116,115,0
objtool_L_str_252:
        db 105,110,118,97,108,105,100,32,111,114,32,97,109,98,105,103,117,111,117,115,32,69,76,70,32,108,111,97,100,32,115,101,103,109,101,110,116,115,0
objtool_L_str_253:
        db 105,110,118,97,108,105,100,32,111,114,32,111,118,101,114,115,105,122,101,100,32,102,105,114,109,119,97,114,101,32,108,97,121,111,117,116,0
objtool_L_str_254:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,115,101,108,101,99,116,101,100,32,115,101,99,116,105,111,110,115,0
objtool_L_str_255:
        db 99,97,110,110,111,116,32,101,100,105,116,32,97,100,100,114,101,115,115,101,115,32,105,110,32,67,79,70,70,32,111,117,116,112,117,116,0
objtool_L_str_256:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,67,79,70,70,32,116,111,32,69,76,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_257:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,67,79,70,70,32,111,98,106,101,99,116,0
objtool_L_str_258:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,69,76,70,32,116,111,32,67,79,70,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_259:
        db 101,110,116,114,121,32,97,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_260:
        db 99,97,110,110,111,116,32,97,100,100,32,115,121,109,98,111,108,115,32,116,111,32,116,104,105,115,32,111,98,106,101,99,116,0
objtool_L_str_261:
        db 105,110,118,97,108,105,100,32,115,101,99,116,105,111,110,44,32,114,101,113,117,105,114,101,100,32,115,121,109,98,111,108,32,111,114,32,111,117,116,112,117,116,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_262:
        db 115,101,99,116,105,111,110,32,108,101,110,103,116,104,32,109,117,115,116,32,98,101,32,100,105,118,105,115,105,98,108,101,32,98,121,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
        align 16
ihex_byte.digits:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
objtool_L_str_263:
        db 127,69,76,70,2,1,1,0
objtool_L_str_264:
        db 46,100,97,116,97,0
objtool_L_str_265:
        db 46,115,121,109,116,97,98,0
objtool_L_str_266:
        db 46,115,116,114,116,97,98,0
objtool_L_str_267:
        db 46,115,104,115,116,114,116,97,98,0
objtool_L_str_268:
        db 1 dup 0
objtool_L_str_269:
        db 95,98,105,110,97,114,121,95,0
objtool_L_str_270:
        db 95,115,116,97,114,116,0
objtool_L_str_271:
        db 95,101,110,100,0
objtool_L_str_272:
        db 95,115,105,122,101,0
objtool_L_str_273:
        db 127,69,76,70,1,1,1,0
objtool_L_str_274:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,99,111,109,112,114,101,115,115,101,100,32,100,101,98,117,103,32,115,101,99,116,105,111,110,0
objtool_L_str_275:
        db 46,101,104,95,102,114,97,109,101,0
objtool_L_str_276:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
objtool_L_str_277:
        db 46,122,100,101,98,117,103,0
objtool_L_str_278:
        db 46,100,101,98,117,103,0
        align 16
coff_read.uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
objtool_L_str_279:
        db 46,115,116,97,98,0
objtool_L_str_280:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,105,46,0
objtool_L_str_281:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,116,46,0
objtool_L_str_282:
        db 46,116,108,115,0
objtool_L_str_283:
        db 46,114,101,108,0
objtool_L_str_284:
        db 97,109,98,105,103,117,111,117,115,32,115,101,99,116,105,111,110,32,110,97,109,101,0
objtool_L_str_285:
        db 115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_286:
        db 115,101,99,116,105,111,110,32,104,97,115,32,110,111,32,101,100,105,116,97,98,108,101,32,99,111,110,116,101,110,116,115,0
objtool_L_str_287:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,110,32,101,109,112,116,121,32,115,101,99,116,105,111,110,0
objtool_L_str_288:
        db 99,97,110,110,111,116,32,117,112,100,97,116,101,32,97,110,32,101,120,99,108,117,100,101,100,32,115,101,99,116,105,111,110,0
objtool_L_str_289:
        db 100,101,99,111,109,112,114,101,115,115,32,100,101,98,117,103,32,115,101,99,116,105,111,110,115,32,98,101,102,111,114,101,32,117,112,100,97,116,105,110,103,32,116,104,101,109,0
objtool_L_str_290:
        db 116,111,111,32,109,97,110,121,32,115,101,99,116,105,111,110,115,0
objtool_L_str_291:
        db 112,97,114,116,105,97,108,32,115,101,99,116,105,111,110,32,101,110,116,114,121,0
objtool_L_str_292:
        db 46,103,100,98,95,105,110,100,101,120,0
objtool_L_str_293:
        db 46,108,105,110,101,0
objtool_L_str_294:
        db 46,100,119,111,0
objtool_L_str_295:
        db 115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_296:
        db 111,118,101,114,108,97,112,112,105,110,103,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,115,101,99,116,105,111,110,115,0
objtool_L_str_297:
        db 112,97,100,100,101,100,32,98,105,110,97,114,121,32,101,120,99,101,101,100,115,32,102,105,108,101,32,108,105,109,105,116,0
objtool_L_str_298:
        db 117,115,101,32,97,32,112,108,97,105,110,32,80,69,32,99,111,112,121,44,32,104,101,97,100,101,114,32,101,100,105,116,115,32,111,114,32,115,116,114,105,112,112,105,110,103,32,115,101,112,97,114,97,116,101,108,121,0
objtool_L_str_299:
        db 105,110,118,97,108,105,100,32,80,69,32,111,112,116,105,111,110,97,108,32,104,101,97,100,101,114,0
objtool_L_str_300:
        db 105,110,118,97,108,105,100,32,80,69,32,99,101,114,116,105,102,105,99,97,116,101,32,116,97,98,108,101,0
objtool_L_str_301:
        db 99,97,110,110,111,116,32,101,100,105,116,32,97,32,115,105,103,110,101,100,32,80,69,32,105,109,97,103,101,0
objtool_L_str_302:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,80,69,32,115,116,114,105,112,32,108,97,121,111,117,116,0
objtool_L_str_303:
        db 80,69,51,50,32,109,101,109,111,114,121,32,115,105,122,101,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_304:
        db 80,69,32,99,111,109,109,105,116,32,101,120,99,101,101,100,115,32,114,101,115,101,114,118,101,0
objtool_L_str_305:
        db 99,97,110,110,111,116,32,101,110,99,111,100,101,32,97,32,108,101,97,100,105,110,103,32,115,108,97,115,104,32,105,110,32,97,32,115,104,111,114,116,32,67,79,70,70,32,115,101,99,116,105,111,110,32,110,97,109,101,0
objtool_L_str_306:
        db 105,110,99,111,109,112,97,116,105,98,108,101,32,67,79,70,70,32,115,101,99,116,105,111,110,32,115,116,111,114,97,103,101,32,102,108,97,103,115,0
objtool_L_str_307:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,114,101,108,111,99,97,116,105,111,110,115,0
objtool_L_str_308:
        db 46,119,101,97,107,46,0
objtool_L_str_309:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,99,111,110,102,108,105,99,116,115,32,119,105,116,104,32,119,101,97,107,32,102,97,108,108,98,97,99,107,0
objtool_L_str_310:
        db 46,76,0
objtool_L_str_311:
        db 98,101,102,111,114,101,32,115,121,109,98,111,108,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_312:
        db 99,97,110,110,111,116,32,105,110,116,101,114,108,101,97,118,101,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,115,121,109,98,111,108,115,0
objtool_L_str_313:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,0
objtool_L_str_314:
        db 97,109,98,105,103,117,111,117,115,32,111,114,32,105,110,118,97,108,105,100,32,97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,111,114,32,111,102,102,115,101,116,0
objtool_L_str_315:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_316:
        db 67,79,70,70,32,115,121,109,98,111,108,32,118,97,108,117,101,32,101,120,99,101,101,100,115,32,51,50,32,98,105,116,115,0
        align 8
prepare_additions.zero:
        db 24 dup 0
objtool_L_str_317:
        db 46,115,121,109,116,97,98,95,115,104,110,100,120,0
objtool_L_str_318:
        db 46,114,101,108,97,0
objtool_L_str_319:
        db 100,101,98,117,103,44,32,115,104,97,114,101,32,97,110,100,32,110,111,108,111,97,100,32,102,108,97,103,115,32,114,101,113,117,105,114,101,32,67,79,70,70,32,111,117,116,112,117,116,0
objtool_L_str_320:
        db 76,36,0
objtool_L_str_321:
        db 46,107,54,52,46,108,105,110,101,46,0
objtool_L_str_322:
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
        align 4
add_count:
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
        align 16
additions:
        rb 7168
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
        rb 163920
        align 8
ar_stage:
        rb 8
        align 4
elf32:
        rb 4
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
        align 8
normalize_coff32.image:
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
