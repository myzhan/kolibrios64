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
        sub rsp, 360
        mov r12d, esi
        mov r15d, 0
        test rdi, rdi
        je objtool_LBB3_32
        push -1
        pop r15
        xor r14d, r14d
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
        mov r13b, 1
        cmp r10b, 32
        jb objtool_LBB3_484
        cmp r9, 4094
        jg objtool_LBB3_484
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
        mov r13b, 1
        test r11d, r11d
        jne objtool_LBB3_484
        cmp r9, rsi
        je objtool_LBB3_484
        mov byte[r9 + rax], 0
        inc r9
        mov qword[rdx + 8*r14], r8
        inc r14
        mov rsi, r9
        jmp objtool_LBB3_2
objtool_LBB3_23:
        test r14d, r14d
        jle objtool_LBB3_30
        mov r15d, r12d
        mov r12d, r14d
        lea rdx, [8*r12]
        lea rbx, [files]
        lea rsi, [paths]
        mov rdi, rbx
        call memcpy
        mov r13d, r14d
        push 1
        pop r14
objtool_LBB3_25:
        lea rax, [r14 + r13]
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
        cmp r14, r12
        jae objtool_LBB3_29
        xor ecx, ecx
        mov r13b, 1
        mov dword[rbp - 64], 0
        mov r12d, r15d
        push -1
        pop r15
        jmp objtool_LBB3_485
objtool_LBB3_29:
        mov r14d, dword[expanded]
        mov r12d, r15d
objtool_LBB3_30:
        test r14d, r14d
        js objtool_LBB3_440
        mov r15d, r14d
objtool_LBB3_32:
        mov dword[rbp - 44], r12d
        mov dword[lane_width], 1
        mov dword[srec_chunk], 16
        lea r14, [paths]
        push 2
        pop rax
        mov dword[rbp - 64], eax
        lea rax, [objtool_L_str_121]
        mov qword[rbp - 232], rax
        lea rsi, [files]
        xor r12d, r12d
        mov dword[rbp - 196], 0
        mov dword[rbp - 216], 0
        xor ecx, ecx
objtool_LBB3_33:
        cmp r12d, r15d
        jge objtool_LBB3_415
        movsxd rax, r12d
        mov rbx, qword[r14 + 8*rax]
        test ecx, ecx
        jne objtool_LBB3_38
        cmp byte[rbx], 45
        jne objtool_LBB3_38
        mov rdi, rbx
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
        mov qword[rsi + 8*rax], rbx
objtool_LBB3_39:
        inc r12d
        jmp objtool_LBB3_33
objtool_LBB3_40:
        mov rdi, rbx
        lea rsi, [objtool_L_str_27]
        call same
        test eax, eax
        jne objtool_LBB3_450
        mov rdi, rbx
        lea rsi, [objtool_L_str_28]
        call same
        test eax, eax
        jne objtool_LBB3_450
        mov rdi, rbx
        lea rsi, [objtool_L_str_29]
        call same
        mov r13b, 1
        test eax, eax
        jne objtool_LBB3_452
        mov rdi, rbx
        lea rsi, [objtool_L_str_30]
        call same
        test eax, eax
        jne objtool_LBB3_452
        mov rdi, rbx
        lea rsi, [objtool_L_str_31]
        call same
        test eax, eax
        jne objtool_LBB3_454
        mov rdi, rbx
        lea rsi, [objtool_L_str_32]
        call same
        test eax, eax
        je objtool_LBB3_47
        mov byte[wildcard], 1
        jmp objtool_LBB3_51
objtool_LBB3_47:
        mov rdi, rbx
        lea rsi, [objtool_L_str_33]
        call same
        test eax, eax
        je objtool_LBB3_49
        mov byte[verbose], 1
        jmp objtool_LBB3_51
objtool_LBB3_49:
        mov rdi, rbx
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
        cmp dword[rbp - 44], 0
        je objtool_LBB3_56
objtool_LBB3_54:
        mov rdi, rbx
        lea rsi, [objtool_L_str_46]
        call same
        test eax, eax
        je objtool_LBB3_58
        mov byte[deterministic], 1
        jmp objtool_LBB3_51
objtool_LBB3_56:
        mov rdi, rbx
        lea rsi, [objtool_L_str_35]
        call same
        test eax, eax
        je objtool_LBB3_60
objtool_LBB3_57:
        mov dword[debug_mode], 1
        jmp objtool_LBB3_51
objtool_LBB3_58:
        mov rdi, rbx
        lea rsi, [objtool_L_str_47]
        call same
        test eax, eax
        je objtool_LBB3_68
        mov byte[deterministic], 0
        jmp objtool_LBB3_51
objtool_LBB3_60:
        mov rdi, rbx
        lea rsi, [objtool_L_str_36]
        call starts
        mov rdi, rbx
        test eax, eax
        je objtool_LBB3_74
        push 61
        pop rsi
        call split
        mov qword[rbp - 80], rax
        mov rdi, rbx
        lea rsi, [objtool_L_str_36]
        call same
        test eax, eax
        je objtool_LBB3_992
        mov rbx, qword[rbp - 80]
        test rbx, rbx
        je objtool_LBB3_73
        mov rax, rbx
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
        cmp dword[rbp - 44], 0
        je objtool_LBB3_76
objtool_LBB3_69:
        mov rdi, rbx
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
        mov rdi, rbx
        lea rsi, [objtool_L_str_37]
        call same
        test eax, eax
        jne objtool_LBB3_73
        mov rdi, rbx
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
        mov rdi, rbx
        lea rsi, [objtool_L_str_48]
        call same
        test eax, eax
        je objtool_LBB3_69
        mov byte[extract_symbol], 1
        jmp objtool_LBB3_51
objtool_LBB3_78:
        cmp dword[rbp - 44], 0
        je objtool_LBB3_84
objtool_LBB3_79:
        mov rdi, rbx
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
        mov rdi, rbx
        lea rsi, [objtool_L_str_42]
        call same
        test eax, eax
        jne objtool_LBB3_83
        mov rdi, rbx
        lea rsi, [objtool_L_str_43]
        call same
        test eax, eax
        je objtool_LBB3_90
objtool_LBB3_83:
        mov byte[quiet_address], 0
        jmp objtool_LBB3_51
objtool_LBB3_84:
        mov rdi, rbx
        lea rsi, [objtool_L_str_50]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB3_70
        jmp objtool_LBB3_79
objtool_LBB3_85:
        mov rdi, rbx
        lea rsi, [objtool_L_str_39]
        call same
        test eax, eax
        je objtool_LBB3_89
        mov dword[debug_mode], 3
        jmp objtool_LBB3_51
objtool_LBB3_87:
        mov rdi, rbx
        lea rsi, [objtool_L_str_52]
        call same
        test eax, eax
        je objtool_LBB3_93
        mov byte[all], 1
        jmp objtool_LBB3_95
objtool_LBB3_89:
        mov rdi, rbx
        lea rsi, [objtool_L_str_40]
        call same
        test eax, eax
        jne objtool_LBB3_57
        jmp objtool_LBB3_992
objtool_LBB3_90:
        mov rdi, rbx
        lea rsi, [objtool_L_str_44]
        call same
        test eax, eax
        jne objtool_LBB3_92
        mov rdi, rbx
        lea rsi, [objtool_L_str_45]
        call same
        test eax, eax
        je objtool_LBB3_54
objtool_LBB3_92:
        mov byte[quiet_address], 1
        jmp objtool_LBB3_51
objtool_LBB3_93:
        mov rdi, rbx
        lea rsi, [objtool_L_str_53]
        call same
        test eax, eax
        je objtool_LBB3_96
        mov byte[debug], 1
objtool_LBB3_95:
        mov byte[debug_only], 0
        and dword[dwo], 0
        jmp objtool_LBB3_51
objtool_LBB3_96:
        mov dword[rbp - 80], r15d
        mov rdi, rbx
        lea rsi, [objtool_L_str_54]
        call same
        test eax, eax
        je objtool_LBB3_98
        mov byte[unused], 1
        mov byte[debug_only], 0
        and dword[dwo], 0
        jmp objtool_LBB3_109
objtool_LBB3_98:
        mov rdi, rbx
        lea rsi, [objtool_L_str_55]
        call same
        test eax, eax
        je objtool_LBB3_100
        mov al, 1
        mov byte[keep], al
        mov byte[keep_files], al
        jmp objtool_LBB3_109
objtool_LBB3_100:
        cmp dword[rbp - 44], 0
        je objtool_LBB3_103
objtool_LBB3_101:
        mov rdi, rbx
        lea rsi, [objtool_L_str_58]
        call same
        test eax, eax
        je objtool_LBB3_105
        mov byte[locals], 1
        jmp objtool_LBB3_109
objtool_LBB3_103:
        mov rdi, rbx
        lea rsi, [objtool_L_str_56]
        call same
        test eax, eax
        je objtool_LBB3_107
        mov al, 1
        mov byte[elf_rules], al
        mov byte[weaken_all], al
        jmp objtool_LBB3_109
objtool_LBB3_105:
        mov rdi, rbx
        lea rsi, [objtool_L_str_59]
        call same
        test eax, eax
        je objtool_LBB3_110
        mov byte[temporary], 1
        jmp objtool_LBB3_109
objtool_LBB3_107:
        mov rdi, rbx
        lea rsi, [objtool_L_str_57]
        call same
        test eax, eax
        je objtool_LBB3_101
        mov al, 1
        mov byte[elf_rules], al
        mov byte[localize_hidden], al
objtool_LBB3_109:
        xor ecx, ecx
        mov r15d, dword[rbp - 80]
        jmp objtool_LBB3_52
objtool_LBB3_110:
        movzx eax, byte[rbx + 1]
        cmp eax, 45
        je objtool_LBB3_140
        test eax, eax
        je objtool_LBB3_994
        add rbx, 2
        mov qword[rbp - 56], rbx
objtool_LBB3_113:
        cmp al, 68
        je objtool_LBB3_133
        movzx ecx, al
        cmp ecx, 83
        je objtool_LBB3_128
        mov r15, rcx
        cmp r15d, 85
        je objtool_LBB3_130
        cmp r15d, 88
        je objtool_LBB3_131
        cmp r15d, 112
        je objtool_LBB3_125
        cmp r15d, 118
        je objtool_LBB3_126
        cmp r15d, 119
        je objtool_LBB3_127
        cmp r15d, 120
        je objtool_LBB3_132
        test r15d, r15d
        je objtool_LBB3_109
        cmp dword[rbp - 44], 0
        je objtool_LBB3_134
        cmp al, 115
        jne objtool_LBB3_134
        mov byte[all], 1
        jmp objtool_LBB3_137
objtool_LBB3_125:
        mov byte[preserve_dates], 1
        jmp objtool_LBB3_139
objtool_LBB3_126:
        mov byte[verbose], 1
        jmp objtool_LBB3_139
objtool_LBB3_127:
        mov byte[wildcard], 1
        jmp objtool_LBB3_139
objtool_LBB3_128:
        and dword[dwo], 0
        mov byte[debug_only], 0
        cmp dword[rbp - 44], 0
        je objtool_LBB3_138
        mov byte[debug], 1
        jmp objtool_LBB3_139
objtool_LBB3_130:
        mov byte[deterministic], 0
        jmp objtool_LBB3_139
objtool_LBB3_131:
        mov byte[temporary], 1
        jmp objtool_LBB3_139
objtool_LBB3_132:
        mov byte[locals], 1
        jmp objtool_LBB3_139
objtool_LBB3_133:
        mov byte[deterministic], 1
        jmp objtool_LBB3_139
objtool_LBB3_134:
        lea ecx, [r15 - 66]
        cmp ecx, 45
        ja objtool_LBB3_154
        mov rdx, 154618822656
        bt rdx, rcx
        jae objtool_LBB3_152
        mov byte[debug], 1
objtool_LBB3_137:
        mov byte[debug_only], 0
        and dword[dwo], 0
        jmp objtool_LBB3_139
objtool_LBB3_138:
        mov byte[all], 1
objtool_LBB3_139:
        mov rcx, qword[rbp - 56]
        mov al, byte[rcx]
        inc rcx
        mov qword[rbp - 56], rcx
        jmp objtool_LBB3_113
objtool_LBB3_140:
        mov rdi, rbx
        push 61
        pop rsi
        call split
        mov qword[rbp - 56], rax
        mov rdi, rbx
        lea rsi, [objtool_L_str_60]
        call same
        push 82
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_61]
        call same
        push 78
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_62]
        call same
        push 75
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_63]
        call same
        push 106
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_64]
        call same
        push 70
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_65]
        call same
        push 70
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_66]
        call same
        push 73
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_67]
        call same
        push 73
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_68]
        call same
        push 79
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_69]
        call same
        push 79
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        cmp dword[rbp - 44], 0
        je objtool_LBB3_157
        mov rdi, rbx
        lea rsi, [objtool_L_str_70]
        call same
        push 111
        pop rcx
        mov r15d, ecx
        jmp objtool_LBB3_158
objtool_LBB3_152:
        mov rdx, 36283883795089
        bt rdx, rcx
        jae objtool_LBB3_154
objtool_LBB3_153:
        mov rax, qword[rbp - 56]
        mov al, byte[rax]
        test al, al
        jne objtool_LBB3_164
        jmp objtool_LBB3_161
objtool_LBB3_154:
        cmp dword[rbp - 44], 0
        jne objtool_LBB3_1008
        movzx eax, al
        xor ecx, ecx
        add eax, -71
        cmp eax, 34
        ja objtool_LBB3_1009
        mov rdx, 17314152481
        bt rdx, rax
        jb objtool_LBB3_153
        jmp objtool_LBB3_1009
objtool_LBB3_157:
        mov rdi, rbx
        lea rsi, [objtool_L_str_71]
        call same
        mov r15d, 275
objtool_LBB3_158:
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_72]
        call same
        push 66
        pop rcx
        mov r15d, ecx
        test eax, eax
        je objtool_LBB3_372
objtool_LBB3_160:
        cmp qword[rbp - 56], 0
        jne objtool_LBB3_163
objtool_LBB3_161:
        inc r12d
        cmp r12d, dword[rbp - 80]
        jge objtool_LBB3_1008
        movsxd rax, r12d
        mov rax, qword[r14 + 8*rax]
        mov qword[rbp - 56], rax
        test rax, rax
        je objtool_LBB3_1008
objtool_LBB3_163:
        mov rax, qword[rbp - 56]
        mov al, byte[rax]
objtool_LBB3_164:
        test al, al
        jne objtool_LBB3_166
        lea ecx, [r15 - 261]
        cmp ecx, -2
        jb objtool_LBB3_1008
objtool_LBB3_166:
        cmp r15d, 275
        je objtool_LBB3_172
        cmp r15d, 73
        je objtool_LBB3_174
        cmp r15d, 79
        je objtool_LBB3_176
        cmp r15d, 270
        je objtool_LBB3_177
        cmp r15d, 70
        jne objtool_LBB3_180
        mov rdi, qword[rbp - 56]
        call format_code
        mov dword[output_format], eax
        jmp objtool_LBB3_175
objtool_LBB3_172:
        mov rdi, qword[rbp - 56]
        lea rsi, [objtool_L_str_114]
        call same
        test eax, eax
        je objtool_LBB3_194
        mov byte[short_coff_sections], 1
        jmp objtool_LBB3_197
objtool_LBB3_174:
        mov rdi, qword[rbp - 56]
        call format_code
objtool_LBB3_175:
        mov dword[input_format], eax
        jmp objtool_LBB3_197
objtool_LBB3_176:
        mov rdi, qword[rbp - 56]
        call format_code
        mov dword[output_format], eax
        jmp objtool_LBB3_197
objtool_LBB3_177:
        cmp al, 45
        je objtool_LBB3_1008
        mov rdi, qword[rbp - 56]
        lea rsi, [start_address]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1008
        mov byte[start_set], 1
        jmp objtool_LBB3_197
objtool_LBB3_180:
        lea ecx, [r15 - 273]
        cmp ecx, 1
        ja objtool_LBB3_189
        cmp al, 45
        sete al
        add al, al
        add al, 43
        mov byte[start_adjust+8], al
        mov rax, qword[rbp - 56]
        movzx eax, byte[rax]
        cmp eax, 45
        je objtool_LBB3_183
        cmp eax, 43
        jne objtool_LBB3_184
objtool_LBB3_183:
        mov rcx, qword[rbp - 56]
        mov al, byte[rcx + 1]
        inc rcx
        mov qword[rbp - 56], rcx
objtool_LBB3_184:
        xor ecx, ecx
        cmp al, 43
        je objtool_LBB3_1009
        movzx eax, al
        cmp eax, 45
        je objtool_LBB3_1009
        mov rdi, qword[rbp - 56]
        lea rsi, [start_adjust]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1008
        cmp r15d, 274
        jne objtool_LBB3_197
        movups xmm0, dqword[start_adjust]
        movups dqword[section_adjust], xmm0
        jmp objtool_LBB3_197
objtool_LBB3_189:
        cmp r15d, 271
        jne objtool_LBB3_199
        cmp al, 45
        je objtool_LBB3_1008
        mov rdi, qword[rbp - 56]
        lea rsi, [rbp - 336]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1008
        mov rax, qword[rbp - 336]
        mov rcx, rax
        shr rcx, 32
        jne objtool_LBB3_1008
        cmp rax, 1
        adc rax, 0
        mov dword[srec_chunk], eax
        mov byte[srec_length_set], 1
        jmp objtool_LBB3_197
objtool_LBB3_194:
        mov rdi, qword[rbp - 56]
        lea rsi, [objtool_L_str_115]
        call same
        test eax, eax
        jne objtool_LBB3_196
        mov rdi, qword[rbp - 56]
        lea rsi, [objtool_L_str_116]
        call same
        test eax, eax
        je objtool_LBB3_1000
objtool_LBB3_196:
        mov byte[short_coff_sections], 0
objtool_LBB3_197:
        xor ecx, ecx
        cmp dword[input_format], 0
        js objtool_LBB3_1009
        cmp dword[output_format], 0
        mov r15d, dword[rbp - 80]
        lea rsi, [files]
        jns objtool_LBB3_39
        jmp objtool_LBB3_993
objtool_LBB3_199:
        lea ecx, [r15 - 267]
        cmp ecx, 2
        ja objtool_LBB3_207
        xor edx, edx
        cmp r15d, 269
        sete dl
        xor edx, 3
        cmp r15d, 268
        push 1
        pop rcx
        cmove edx, ecx
        mov dword[rbp - 104], edx
        mov rbx, qword[rbp - 56]
        xor ecx, ecx
objtool_LBB3_201:
        cmp al, 43
        je objtool_LBB3_205
        movzx eax, al
        cmp eax, 45
        je objtool_LBB3_205
        test eax, eax
        je objtool_LBB3_213
        cmp eax, 61
        jne objtool_LBB3_206
        jmp objtool_LBB3_214
objtool_LBB3_205:
        mov rcx, rbx
objtool_LBB3_206:
        mov al, byte[rbx + 1]
        inc rbx
        jmp objtool_LBB3_201
objtool_LBB3_207:
        lea ecx, [r15 - 265]
        cmp ecx, 1
        ja objtool_LBB3_229
        cmp al, 45
        jne objtool_LBB3_210
        cmp r15d, 266
        je objtool_LBB3_1001
objtool_LBB3_210:
        mov rdi, qword[rbp - 56]
        lea rsi, [rbp - 336]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1001
        mov byte[padding], 1
        mov rbx, qword[rbp - 336]
        cmp r15d, 266
        jne objtool_LBB3_238
        mov qword[pad_to], rbx
        jmp objtool_LBB3_197
objtool_LBB3_213:
        mov rbx, rcx
objtool_LBB3_214:
        test rbx, rbx
        je objtool_LBB3_998
        cmp rbx, qword[rbp - 56]
        je objtool_LBB3_998
        movzx eax, byte[rbx + 1]
        cmp eax, 43
        je objtool_LBB3_998
        cmp eax, 45
        je objtool_LBB3_998
        cmp byte[rbx], 61
        je objtool_LBB3_221
        movzx eax, byte[rbx - 1]
        cmp eax, 43
        je objtool_LBB3_998
        cmp eax, 45
        je objtool_LBB3_998
objtool_LBB3_221:
        lea rdi, [rbx + 1]
        lea rsi, [rbp - 336]
        call symbol_value
        test eax, eax
        je objtool_LBB3_998
        mov al, byte[rbx]
        mov byte[rbp - 112], al
        mov byte[rbx], 0
        mov eax, dword[address_count]
        xor ecx, ecx
        mov qword[rbp - 88], rcx
        test eax, eax
        mov ecx, 0
        mov qword[rbp - 128], rax
        cmovg ecx, eax
        mov qword[rbp - 96], rcx
        lea r15, [addresses]
        lea rbx, [addresses+17]
        xor eax, eax
        mov qword[rbp - 72], rax
objtool_LBB3_223:
        mov rax, qword[rbp - 96]
        cmp rax, qword[rbp - 72]
        je objtool_LBB3_244
        mov rsi, qword[rbx - 17]
        mov rdi, qword[rbp - 56]
        call same
        test eax, eax
        je objtool_LBB3_228
        movzx eax, byte[rbx]
        test dword[rbp - 104], eax
        je objtool_LBB3_228
        cmp byte[rbp - 112], 61
        sete cl
        cmp byte[rbx - 1], 61
        setne dl
        cmp cl, dl
        je objtool_LBB3_997
        cmp dword[rbp - 104], eax
        je objtool_LBB3_241
objtool_LBB3_228:
        inc qword[rbp - 72]
        add rbx, 24
        add r15, 24
        mov rax, qword[rbp - 88]
        inc eax
        mov qword[rbp - 88], rax
        jmp objtool_LBB3_223
objtool_LBB3_229:
        lea ecx, [r15 - 263]
        cmp ecx, 2
        jb objtool_LBB3_232
        cmp r15d, 105
        je objtool_LBB3_232
        cmp r15d, 98
        jne objtool_LBB3_254
objtool_LBB3_232:
        xor ecx, ecx
        cmp al, 43
        sete cl
        mov rax, qword[rbp - 56]
        mov al, byte[rax + rcx]
        test al, al
        je objtool_LBB3_995
        mov rdx, qword[rbp - 56]
        lea rsi, [rdx + rcx]
        inc rsi
        xor ecx, ecx
objtool_LBB3_234:
        test al, al
        je objtool_LBB3_246
        movsx edx, al
        lea edi, [rdx - 48]
        cmp edi, 9
        ja objtool_LBB3_995
        mov eax, -2147483601
        sub eax, edx
        xor edx, edx
        push 10
        pop r8
        div r8d
        cmp ecx, eax
        ja objtool_LBB3_995
        imul ecx, ecx, 10
        add ecx, edi
        mov al, byte[rsi]
        inc rsi
        jmp objtool_LBB3_234
objtool_LBB3_238:
        cmp rbx, 256
        jb objtool_LBB3_240
        lea rdi, [objtool_L_str_120]
        call print
objtool_LBB3_240:
        mov byte[gap_set], 1
        mov byte[gap_byte], bl
        jmp objtool_LBB3_197
objtool_LBB3_241:
        mov rax, qword[rbp - 128]
        dec eax
        mov dword[address_count], eax
        mov rcx, qword[rbp - 88]
        cmp ecx, eax
        mov qword[rbp - 128], rax
        cmovle ecx, eax
objtool_LBB3_242:
        cmp qword[rbp - 72], rcx
        je objtool_LBB3_244
        mov rax, qword[r15 + 40]
        mov qword[r15 + 16], rax
        movups xmm0, dqword[r15 + 24]
        movups dqword[r15], xmm0
        add r15, 24
        dec rcx
        jmp objtool_LBB3_242
objtool_LBB3_244:
        cmp dword[rbp - 128], 128
        je objtool_LBB3_998
        mov rcx, qword[rbp - 128]
        lea eax, [rcx + 1]
        mov dword[address_count], eax
        movsxd rax, ecx
        imul rax, rax, 24
        mov rcx, qword[rbp - 336]
        lea rdx, [addresses]
        mov rsi, qword[rbp - 56]
        mov qword[rax + rdx], rsi
        mov qword[rax + rdx + 8], rcx
        mov cl, byte[rbp - 112]
        mov byte[rax + rdx + 16], cl
        mov ecx, dword[rbp - 104]
        mov byte[rax + rdx + 17], cl
        mov byte[rax + rdx + 18], 0
        jmp objtool_LBB3_197
objtool_LBB3_246:
        cmp r15d, 98
        je objtool_LBB3_248
        test ecx, ecx
        je objtool_LBB3_995
objtool_LBB3_248:
        cmp r15d, 263
        jne objtool_LBB3_250
        mov eax, ecx
        and eax, 1
        jne objtool_LBB3_996
objtool_LBB3_250:
        cmp r15d, 263
        je objtool_LBB3_262
        cmp r15d, 98
        je objtool_LBB3_308
        cmp r15d, 105
        jne objtool_LBB3_309
        mov dword[stride], ecx
        jmp objtool_LBB3_197
objtool_LBB3_254:
        cmp r15d, 276
        jb objtool_LBB3_263
        mov eax, dword[map_count]
        cmp rax, 128
        je objtool_LBB3_1008
        add r15d, -276
        mov ecx, dword[map_size]
        mov edx, 65536
        sub edx, ecx
        mov rsi, rcx
        lea rcx, [map_text]
        add rsi, rcx
        add rsi, rax
        mov rdi, qword[rbp - 56]
        mov qword[rbp - 72], rsi
        call load_bounded
        test rax, rax
        js objtool_LBB3_1002
        cmp r15d, 6
        je objtool_LBB3_259
        test rax, rax
        je objtool_LBB3_1002
objtool_LBB3_259:
        mov ecx, dword[map_count]
        lea edx, [rcx + 1]
        mov dword[map_count], edx
        lea rdx, [map_files]
        mov rsi, qword[rbp - 56]
        mov qword[rdx + 8*rcx], rsi
        add dword[map_size], eax
        mov rsi, qword[rbp - 72]
        lea rcx, [rsi + rax]
        mov qword[rbp - 88], rcx
        mov byte[rsi + rax], 0
        cmp r15d, 6
        lea rcx, [objtool_L_str_147]
        lea rdx, [objtool_L_str_146]
        cmove rcx, rdx
        mov qword[option_error], rcx
        mov rdx, rsi
objtool_LBB3_260:
        cmp rdx, qword[rbp - 88]
        jae objtool_LBB3_286
        xor ecx, ecx
        cmp byte[rdx], 0
        lea rdx, [rdx + 1]
        jne objtool_LBB3_260
        jmp objtool_LBB3_1009
objtool_LBB3_262:
        mov dword[reverse_group], ecx
        jmp objtool_LBB3_197
objtool_LBB3_263:
        cmp r15d, 66
        je objtool_LBB3_311
        cmp r15d, 71
        je objtool_LBB3_313
        cmp r15d, 75
        je objtool_LBB3_314
        cmp r15d, 76
        je objtool_LBB3_315
        cmp r15d, 78
        je objtool_LBB3_316
        push 1
        pop rdi
        cmp r15d, 82
        je objtool_LBB3_331
        cmp r15d, 87
        je objtool_LBB3_317
        cmp r15d, 97
        je objtool_LBB3_318
        cmp r15d, 102
        je objtool_LBB3_319
        cmp r15d, 106
        je objtool_LBB3_320
        cmp r15d, 110
        je objtool_LBB3_321
        cmp r15d, 111
        je objtool_LBB3_322
        cmp r15d, 114
        je objtool_LBB3_325
        cmp r15d, 117
        je objtool_LBB3_326
        cmp r15d, 256
        je objtool_LBB3_327
        cmp r15d, 257
        je objtool_LBB3_328
        cmp r15d, 272
        je objtool_LBB3_329
        cmp r15d, 259
        je objtool_LBB3_333
        cmp r15d, 260
        je objtool_LBB3_334
        cmp r15d, 261
        je objtool_LBB3_335
        cmp r15d, 262
        je objtool_LBB3_339
        cmp r15d, 258
        jne objtool_LBB3_1008
        mov rdi, qword[rbp - 56]
        mov qword[symbol_prefix], rdi
        call length
        mov dword[prefix_len], eax
        jmp objtool_LBB3_197
objtool_LBB3_286:
        cmp rax, 3
        jl objtool_LBB3_288
        mov rbx, qword[rbp - 72]
        mov rdi, rbx
        lea rsi, [objtool_L_str_148]
        call starts
        xor ecx, ecx
        test eax, eax
        setne cl
        lea rax, [rcx + 2*rcx]
        add rbx, rax
        mov qword[rbp - 72], rbx
objtool_LBB3_288:
        push 1
        pop rax
        mov dword[rbp - 96], eax
objtool_LBB3_289:
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 72], rax
        jae objtool_LBB3_310
        mov rax, qword[rbp - 72]
        mov qword[rbp - 272], rax
objtool_LBB3_291:
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 72], rax
        jae objtool_LBB3_298
        mov rax, qword[rbp - 72]
        movzx ecx, byte[rax]
        cmp ecx, 10
        je objtool_LBB3_295
        cmp ecx, 13
        je objtool_LBB3_295
        inc qword[rbp - 72]
        jmp objtool_LBB3_291
objtool_LBB3_295:
        mov rdx, qword[rbp - 72]
        lea rax, [rdx + 1]
        mov byte[rdx], 0
        cmp rax, qword[rbp - 88]
        jae objtool_LBB3_297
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
        jmp objtool_LBB3_298
objtool_LBB3_297:
        mov qword[rbp - 72], rax
objtool_LBB3_298:
        mov rdi, qword[rbp - 272]
        push 35
        pop rsi
        call split
        lea rdi, [rbp - 272]
        call map_field
        mov qword[rbp - 104], rax
        cmp byte[rax], 0
        je objtool_LBB3_307
        lea rdi, [rbp - 272]
        call map_field
        mov rbx, rax
        cmp r15d, 6
        jne objtool_LBB3_302
        lea rdi, [rbp - 272]
        call map_field
        cmp byte[rax], 0
        jne objtool_LBB3_1008
        mov rdi, qword[rbp - 104]
        mov rsi, rbx
        call rename_pair
        test eax, eax
        jne objtool_LBB3_307
        jmp objtool_LBB3_1008
objtool_LBB3_302:
        cmp byte[rbx], 0
        je objtool_LBB3_306
        mov byte[rbp - 325], 0
        lea rbx, [rbp - 325]
        mov ecx, dword[rbp - 96]
objtool_LBB3_304:
        mov eax, ecx
        xor edx, edx
        push 10
        pop rsi
        div esi
        or dl, 48
        mov byte[rbx - 1], dl
        dec rbx
        cmp ecx, 9
        mov ecx, eax
        ja objtool_LBB3_304
        lea rdi, [objtool_L_str_149]
        call print
        mov rdi, qword[rbp - 56]
        call print
        lea rdi, [objtool_L_str_150]
        call print
        mov rdi, rbx
        call print
        lea rdi, [objtool_L_str_151]
        call print
objtool_LBB3_306:
        mov edi, r15d
        mov rsi, qword[rbp - 104]
        call rule
        test eax, eax
        je objtool_LBB3_1003
objtool_LBB3_307:
        inc dword[rbp - 96]
        jmp objtool_LBB3_289
objtool_LBB3_308:
        mov dword[lane], ecx
        push 1
        pop rax
        mov dword[rbp - 216], eax
        jmp objtool_LBB3_197
objtool_LBB3_309:
        mov dword[lane_width], ecx
        push 1
        pop rax
        mov dword[rbp - 196], eax
        jmp objtool_LBB3_197
objtool_LBB3_310:
        and qword[option_error], 0
        jmp objtool_LBB3_197
objtool_LBB3_311:
        mov rdi, qword[rbp - 56]
        lea rsi, [objtool_L_str_125]
        call same
        test eax, eax
        jne objtool_LBB3_197
        mov rdi, qword[rbp - 56]
        lea rsi, [objtool_L_str_126]
        call same
        jmp objtool_LBB3_332
objtool_LBB3_313:
        push 9
        jmp objtool_LBB3_330
objtool_LBB3_314:
        push 5
        jmp objtool_LBB3_330
objtool_LBB3_315:
        push 7
        jmp objtool_LBB3_330
objtool_LBB3_316:
        push 4
        jmp objtool_LBB3_330
objtool_LBB3_317:
        push 10
        jmp objtool_LBB3_330
objtool_LBB3_318:
        push 12
        jmp objtool_LBB3_330
objtool_LBB3_319:
        push 3
        jmp objtool_LBB3_330
objtool_LBB3_320:
        xor edi, edi
        jmp objtool_LBB3_331
objtool_LBB3_321:
        push 6
        jmp objtool_LBB3_330
objtool_LBB3_322:
        xor ecx, ecx
        cmp dword[rbp - 44], 0
        je objtool_LBB3_1009
        cmp qword[output_path], 0
        jne objtool_LBB3_1009
        mov rax, qword[rbp - 56]
        mov qword[output_path], rax
        jmp objtool_LBB3_197
objtool_LBB3_325:
        push 2
        jmp objtool_LBB3_330
objtool_LBB3_326:
        push 13
        jmp objtool_LBB3_330
objtool_LBB3_327:
        push 8
        jmp objtool_LBB3_330
objtool_LBB3_328:
        push 11
        jmp objtool_LBB3_330
objtool_LBB3_329:
        push 14
objtool_LBB3_330:
        pop rdi
objtool_LBB3_331:
        mov rsi, qword[rbp - 56]
        call rule
objtool_LBB3_332:
        test eax, eax
        jne objtool_LBB3_197
        jmp objtool_LBB3_1008
objtool_LBB3_333:
        mov rax, qword[rbp - 56]
        mov qword[section_prefix], rax
        jmp objtool_LBB3_197
objtool_LBB3_334:
        mov rax, qword[rbp - 56]
        mov qword[alloc_prefix], rax
        jmp objtool_LBB3_197
objtool_LBB3_335:
        movsxd rbx, dword[rule_count]
        cmp rbx, 128
        je objtool_LBB3_1008
        push 12
        pop rdi
        lea rsi, [objtool_L_str_124]
        call find_rule
        test rax, rax
        jne objtool_LBB3_1008
        push 13
        pop rdi
        lea rsi, [objtool_L_str_124]
        call find_rule
        test rax, rax
        jne objtool_LBB3_1008
        imul rax, rbx, 48
        lea rdx, [rules]
        mov dword[rax + rdx], 12
        lea rcx, [objtool_L_str_124]
        mov qword[rax + rdx + 8], rcx
        mov rcx, qword[rbp - 56]
        mov qword[rax + rdx + 16], rcx
        mov ecx, 4294967295
        mov qword[rax + rdx + 24], rcx
        and qword[rax + rdx + 32], 0
        and dword[rax + rdx + 40], 0
        and word[rax + rdx + 44], 0
        lea ecx, [rbx + 1]
        mov dword[rule_count], ecx
        mov cl, 1
        mov byte[rax + rdx + 46], cl
        mov byte[editing], cl
        jmp objtool_LBB3_197
objtool_LBB3_339:
        mov rdi, qword[rbp - 56]
        push 61
        pop rsi
        call split
        mov qword[rbp - 72], rax
        test rax, rax
        je objtool_LBB3_1005
        mov rax, qword[rbp - 56]
        cmp byte[rax], 0
        je objtool_LBB3_1005
        mov rax, qword[rbp - 72]
        cmp byte[rax], 0
        je objtool_LBB3_1005
        mov eax, dword[add_count]
        cmp eax, 128
        je objtool_LBB3_1005
        imul r15, rax, 48
        add r15, 48
        xor ecx, ecx
objtool_LBB3_344:
        lea rbx, [rcx + 48]
        cmp r15, rbx
        je objtool_LBB3_346
        lea rax, [additions]
        mov rsi, qword[rcx + rax]
        mov rdi, qword[rbp - 56]
        call same
        mov rcx, rbx
        test eax, eax
        je objtool_LBB3_344
        jmp objtool_LBB3_1004
objtool_LBB3_346:
        mov rbx, qword[rbp - 72]
        mov rdi, rbx
        push 44
        pop rsi
        call split
        mov r15, rax
        mov rdi, rbx
        push 58
        pop rsi
        call split
        lea rcx, [rbp - 328]
        and qword[rcx + 32], 0
        xorps xmm0, xmm0
        movups dqword[rcx + 16], xmm0
        movups dqword[rcx], xmm0
        mov rcx, qword[rbp - 56]
        mov qword[rbp - 336], rcx
        test rax, rax
        je objtool_LBB3_349
        mov rcx, qword[rbp - 72]
        cmp byte[rcx], 0
        je objtool_LBB3_1005
        mov rcx, qword[rbp - 72]
        mov qword[rbp - 328], rcx
        mov qword[rbp - 72], rax
objtool_LBB3_349:
        mov rdi, qword[rbp - 72]
        lea rsi, [rbp - 312]
        call symbol_value
        test eax, eax
        je objtool_LBB3_1005
        mov dword[rbp - 56], 0
        mov rax, r15
        neg rax
        mov eax, 0
        sbb eax, eax
        or eax, 1
        mov dword[rbp - 72], eax
        mov rax, qword[rbp - 320]
        mov qword[rbp - 88], rax
objtool_LBB3_351:
        mov eax, dword[rbp - 72]
objtool_LBB3_352:
        mov dword[rbp - 72], eax
        mov rbx, r15
        mov ecx, dword[rbp - 56]
objtool_LBB3_353:
        mov dword[rbp - 56], ecx
        test rbx, rbx
        je objtool_LBB3_371
        mov rdi, rbx
        push 44
        pop rsi
        call split
        mov r15, rax
        mov rdi, rbx
        lea rsi, [objtool_L_str_156]
        call same
        test eax, eax
        jne objtool_LBB3_363
        mov rdi, rbx
        lea rsi, [objtool_L_str_157]
        call same
        test eax, eax
        jne objtool_LBB3_362
        mov rdi, rbx
        lea rsi, [objtool_L_str_158]
        call same
        test eax, eax
        jne objtool_LBB3_362
        mov rdi, rbx
        lea rsi, [objtool_L_str_159]
        call same
        test eax, eax
        jne objtool_LBB3_364
        mov rdi, rbx
        lea rsi, [objtool_L_str_160]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB3_360
        mov rdi, rbx
        lea rsi, [objtool_L_str_161]
        call same
        push 1
        pop rcx
        test eax, eax
        je objtool_LBB3_368
objtool_LBB3_360:
        mov rbx, r15
        cmp dword[rbp - 56], 0
        je objtool_LBB3_353
        mov rbx, r15
        cmp dword[rbp - 56], ecx
        je objtool_LBB3_353
        jmp objtool_LBB3_1005
objtool_LBB3_362:
        push 1
        jmp objtool_LBB3_365
objtool_LBB3_363:
        xor eax, eax
        jmp objtool_LBB3_366
objtool_LBB3_364:
        push 2
objtool_LBB3_365:
        pop rax
objtool_LBB3_366:
        cmp dword[rbp - 72], 0
        js objtool_LBB3_352
        cmp dword[rbp - 72], eax
        je objtool_LBB3_352
        jmp objtool_LBB3_1005
objtool_LBB3_368:
        mov rdi, rbx
        lea rsi, [objtool_L_str_162]
        call starts
        test eax, eax
        je objtool_LBB3_1005
        cmp byte[rbx + 7], 0
        je objtool_LBB3_1005
        add rbx, 7
        cmp qword[rbp - 88], 0
        mov qword[rbp - 88], rbx
        je objtool_LBB3_351
        jmp objtool_LBB3_1005
objtool_LBB3_371:
        mov rax, qword[rbp - 88]
        mov qword[rbp - 320], rax
        mov ecx, dword[rbp - 72]
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        shl ecx, 4
        or ecx, dword[rbp - 56]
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
        jmp objtool_LBB3_197
objtool_LBB3_372:
        cmp dword[rbp - 44], 0
        je objtool_LBB3_398
objtool_LBB3_373:
        mov rdi, rbx
        lea rsi, [objtool_L_str_90]
        call same
        push 114
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_91]
        call same
        push 102
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_92]
        call same
        push 110
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        cmp dword[rbp - 44], 0
        jne objtool_LBB3_1008
        mov rdi, rbx
        lea rsi, [objtool_L_str_93]
        call same
        mov r15d, 282
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_94]
        call same
        mov r15d, 280
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_95]
        call same
        mov r15d, 281
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_96]
        call same
        mov r15d, 287
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_97]
        call same
        mov r15d, 283
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_98]
        call same
        mov r15d, 284
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_99]
        call same
        mov r15d, 285
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_100]
        call same
        mov r15d, 286
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_101]
        call same
        mov r15d, 258
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_102]
        call same
        mov r15d, 259
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_103]
        call same
        mov r15d, 260
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_104]
        call same
        push 76
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_105]
        call same
        mov r15d, 256
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_106]
        call same
        push 71
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_107]
        call same
        push 87
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_108]
        call same
        mov r15d, 257
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_109]
        call same
        push 97
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_110]
        call same
        mov r15d, 262
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_111]
        call same
        mov r15d, 261
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_112]
        call same
        push 117
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_113]
        call same
        mov r15d, 272
        test eax, eax
        jne objtool_LBB3_160
        jmp objtool_LBB3_1008
objtool_LBB3_398:
        mov rdi, rbx
        lea rsi, [objtool_L_str_73]
        call same
        mov r15d, 265
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_74]
        call same
        mov r15d, 266
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_75]
        call same
        mov r15d, 270
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_76]
        call same
        mov r15d, 273
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_77]
        call same
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_78]
        call same
        mov r15d, 274
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_79]
        call same
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_80]
        call same
        mov r15d, 271
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_81]
        call same
        mov r15d, 267
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_82]
        call same
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_83]
        call same
        mov r15d, 268
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_84]
        call same
        mov r15d, 269
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_85]
        call same
        mov r15d, 263
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_86]
        call same
        push 98
        pop rcx
        mov r15d, ecx
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_87]
        call same
        mov r15d, 264
        test eax, eax
        jne objtool_LBB3_160
        mov rdi, rbx
        lea rsi, [objtool_L_str_88]
        call same
        test eax, eax
        je objtool_LBB3_373
        mov rcx, qword[rbp - 56]
        test rcx, rcx
        lea rax, [objtool_L_str_89]
        cmove rcx, rax
        mov qword[rbp - 56], rcx
        push 105
        pop rax
        mov r15d, eax
        jmp objtool_LBB3_163
objtool_LBB3_415:
        mov eax, dword[output_format]
        mov ecx, eax
        and ecx, -2
        cmp ecx, 4
        jne objtool_LBB3_417
        mov dword[hex_output], eax
objtool_LBB3_417:
        mov edx, dword[input_format]
        mov ecx, edx
        and ecx, -2
        cmp ecx, 4
        mov r12d, dword[rbp - 44]
        jne objtool_LBB3_419
        mov dword[hex_input], edx
        mov esi, edx
        jmp objtool_LBB3_420
objtool_LBB3_419:
        mov esi, dword[hex_input]
objtool_LBB3_420:
        mov edi, dword[hex_output]
        mov ecx, esi
        or ecx, edi
        setne r8b
        mov r13b, 1
        test r12d, r12d
        je objtool_LBB3_422
        xor ecx, ecx
        test r8b, r8b
        jne objtool_LBB3_484
objtool_LBB3_422:
        cmp edi, 5
        jne objtool_LBB3_441
        xor ecx, ecx
objtool_LBB3_424:
        test esi, esi
        je objtool_LBB3_433
        cmp eax, 1
        setne dil
        test dil, cl
        jne objtool_LBB3_449
        cmp dword[rule_count], 0
        jne objtool_LBB3_449
        cmp dword[address_count], 0
        jne objtool_LBB3_449
        cmp dword[reverse_group], 0
        jne objtool_LBB3_449
        cmp dword[stride], 0
        jne objtool_LBB3_449
        test byte[elf_rules], 1
        jne objtool_LBB3_449
        test byte[debug_only], 1
        jne objtool_LBB3_449
        cmp dword[dwo], 0
        jne objtool_LBB3_449
objtool_LBB3_433:
        test cl, cl
        jne objtool_LBB3_435
        mov dword[output_format], 1
        push 1
        pop rax
objtool_LBB3_435:
        test esi, esi
        je objtool_LBB3_437
        mov dword[input_format], 1
        push 1
        pop rdx
objtool_LBB3_437:
        cmp byte[extract_symbol], 1
        jne objtool_LBB3_467
        cmp eax, 1
        jne objtool_LBB3_457
objtool_LBB3_439:
        lea rax, [objtool_L_str_130]
        jmp objtool_LBB3_482
objtool_LBB3_440:
        xor ecx, ecx
        mov r13b, 1
        mov r15d, r14d
        jmp objtool_LBB3_484
objtool_LBB3_441:
        cmp byte[srec_force], 0
        jne objtool_LBB3_453
        test byte[srec_length_set], 1
        jne objtool_LBB3_453
        test edi, edi
        sete cl
        cmp eax, 1
        jne objtool_LBB3_424
        test edi, edi
        jne objtool_LBB3_424
        cmp byte[start_set], 0
        jne objtool_LBB3_448
        cmp byte[start_adjust+8], 0
        mov cl, 1
        je objtool_LBB3_424
        cmp byte[section_adjust+8], 0
        jne objtool_LBB3_424
objtool_LBB3_448:
        lea rax, [objtool_L_str_128]
        jmp objtool_LBB3_482
objtool_LBB3_449:
        lea rax, [objtool_L_str_129]
        jmp objtool_LBB3_482
objtool_LBB3_450:
        xor ecx, ecx
        xor r13d, r13d
        jmp objtool_LBB3_451
objtool_LBB3_452:
        xor ecx, ecx
        push 3
        jmp objtool_LBB3_455
objtool_LBB3_453:
        lea rax, [objtool_L_str_127]
        jmp objtool_LBB3_482
objtool_LBB3_454:
        xor ecx, ecx
        push 4
objtool_LBB3_455:
        pop rax
        mov dword[rbp - 64], eax
objtool_LBB3_451:
        mov r12d, dword[rbp - 44]
        jmp objtool_LBB3_485
objtool_LBB3_457:
        cmp dword[reverse_group], 0
        jne objtool_LBB3_439
        cmp dword[stride], 0
        jne objtool_LBB3_439
        test byte[padding], 1
        jne objtool_LBB3_439
        cmp dword[debug_mode], 0
        jne objtool_LBB3_439
        test byte[debug_only], 1
        jne objtool_LBB3_439
        cmp dword[dwo], 2
        je objtool_LBB3_439
        mov esi, dword[rule_count]
        xor ecx, ecx
        test esi, esi
        cmovle esi, ecx
        imul rsi, rsi, 48
        add rsi, 48
        lea r8, [rules]
objtool_LBB3_464:
        lea rdi, [rcx + 48]
        cmp rsi, rdi
        je objtool_LBB3_467
        cmp dword[rcx + r8], 13
        mov rcx, rdi
        jne objtool_LBB3_464
        lea rax, [objtool_L_str_131]
        jmp objtool_LBB3_482
objtool_LBB3_467:
        mov ecx, dword[debug_mode]
        cmp ecx, 2
        jl objtool_LBB3_471
        mov rsi, qword[section_prefix]
        test rsi, rsi
        je objtool_LBB3_471
        cmp byte[rsi], 0
        je objtool_LBB3_472
        lea rax, [objtool_L_str_132]
        jmp objtool_LBB3_482
objtool_LBB3_471:
        test ecx, ecx
        je objtool_LBB3_477
objtool_LBB3_472:
        mov ecx, eax
        and ecx, -3
        cmp ecx, 1
        je objtool_LBB3_481
        cmp edx, 1
        je objtool_LBB3_481
        cmp dword[reverse_group], 0
        jne objtool_LBB3_481
        cmp dword[stride], 0
        jne objtool_LBB3_481
        test byte[editing], 1
        jne objtool_LBB3_481
objtool_LBB3_477:
        mov edi, dword[address_count]
        xor ecx, ecx
        cmp eax, 1
        sete cl
        inc ecx
        xor esi, esi
        test edi, edi
        cmovle edi, esi
        imul rdi, rdi, 24
        add rdi, 24
        lea r8, [addresses]
objtool_LBB3_478:
        lea r9, [rsi + 24]
        cmp rdi, r9
        je objtool_LBB3_954
        movzx r10d, byte[rsi + r8 + 17]
        mov rsi, r9
        test ecx, r10d
        jne objtool_LBB3_478
        lea rax, [objtool_L_str_134]
        jmp objtool_LBB3_482
objtool_LBB3_481:
        lea rax, [objtool_L_str_133]
objtool_LBB3_482:
        mov qword[option_error], rax
objtool_LBB3_483:
        xor ecx, ecx
objtool_LBB3_484:
        mov dword[rbp - 64], 0
objtool_LBB3_485:
        test r12d, r12d
        lea rax, [objtool_L_str_1]
        lea rdx, [objtool_L_str]
        cmove rdx, rax
        mov qword[rbp - 216], rdx
        test cl, cl
        je objtool_LBB3_497
        cmp dword[response_count], 0
        je objtool_LBB3_497
        mov rdi, qword[output_path]
        test rdi, rdi
        je objtool_LBB3_490
        call response_output
        test eax, eax
        je objtool_LBB3_491
objtool_LBB3_489:
        lea rax, [objtool_L_str_2]
        mov qword[option_error], rax
        jmp objtool_LBB3_498
objtool_LBB3_490:
        call dump_only
        test eax, eax
        je objtool_LBB3_505
objtool_LBB3_491:
        lea rbx, [rules+16]
        mov eax, dword[rule_count]
        xor r14d, r14d
objtool_LBB3_492:
        movsxd rcx, eax
        cmp r14, rcx
        jge objtool_LBB3_497
        cmp dword[rbx - 16], 14
        jne objtool_LBB3_496
        mov rdi, qword[rbx]
        call response_output
        test eax, eax
        jne objtool_LBB3_489
        mov eax, dword[rule_count]
objtool_LBB3_496:
        inc r14
        add rbx, 48
        jmp objtool_LBB3_492
objtool_LBB3_497:
        cmp qword[option_error], 0
        je objtool_LBB3_501
objtool_LBB3_498:
        mov rdi, qword[rbp - 216]
        call print
        lea rdi, [objtool_L_str_3]
        call print
        mov rdi, qword[option_error]
        call print
        lea rdi, [objtool_L_str_4]
objtool_LBB3_499:
        call print
        push 1
        pop r13
objtool_LBB3_500:
        mov eax, r13d
        add rsp, 360
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB3_501:
        mov eax, dword[rbp - 64]
        cmp eax, 1
        je objtool_LBB3_510
        cmp eax, 4
        je objtool_LBB3_508
        cmp eax, 3
        jne objtool_LBB3_943
        mov rdi, qword[rbp - 216]
        call print
        lea rdi, [objtool_L_str_5]
        call print
        xor r13d, r13d
        jmp objtool_LBB3_500
objtool_LBB3_505:
        lea rbx, [files]
        xor r14d, r14d
objtool_LBB3_506:
        movsxd rax, dword[file_count]
        cmp r14, rax
        jge objtool_LBB3_491
        mov rdi, qword[rbx]
        call response_output
        inc r14
        add rbx, 8
        test eax, eax
        je objtool_LBB3_506
        jmp objtool_LBB3_489
objtool_LBB3_508:
        mov rdi, qword[rbp - 216]
        call print
        lea rdi, [objtool_L_str_6]
        call print
        xor r13d, r13d
        test r12d, r12d
        jne objtool_LBB3_500
        lea rdi, [objtool_L_str_7]
        call print
        jmp objtool_LBB3_500
objtool_LBB3_510:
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
        je objtool_LBB3_953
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
        je objtool_LBB3_513
        movzx ecx, byte[editing]
        shl ecx, 26
        add rax, rcx
        mov qword[name_buffer], rax
        mov edx, dword[prefix_len]
        mov rdi, rax
        call memcpy
objtool_LBB3_513:
        lea r15, [files]
        lea r12, [rules]
        xor r13d, r13d
        xor eax, eax
        mov qword[rbp - 232], rax
objtool_LBB3_514:
        movsxd rax, dword[file_count]
        cmp r13, rax
        jge objtool_LBB3_946
        mov qword[rbp - 64], r13
        mov r14, qword[r15 + 8*r13]
        mov r13, qword[output_path]
        call dump_only
        test eax, eax
        sete al
        test r13, r13
        cmove r13, r14
        setne cl
        or cl, al
        mov al, byte[preserve_dates]
        mov byte[rbp - 44], cl
        and al, cl
        and dword[name_conflict], 0
        mov qword[hex_filename], r13
        and qword[transform_error], 0
        mov byte[rbp - 196], al
        cmp al, 1
        jne objtool_LBB3_517
        push 11
        pop rdi
        push 13
        pop rsi
        mov rdx, r14
        lea rcx, [rbp - 272]
        xor r8d, r8d
        call object_call
        lea rbx, [objtool_L_str_173]
        test rax, rax
        jne objtool_LBB3_846
objtool_LBB3_517:
        mov rsi, qword[source_bytes]
        mov rdi, r14
        mov edx, 67108864
        call snapshot
        lea rbx, [objtool_L_str_174]
        test rax, rax
        js objtool_LBB3_846
        mov dword[input_size], eax
        cmp byte[editing], 0
        jne objtool_LBB3_623
        cmp dword[dumps], 0
        jne objtool_LBB3_623
        cmp dword[map_count], 0
        jne objtool_LBB3_623
objtool_LBB3_521:
        cmp byte[verbose], 1
        jne objtool_LBB3_523
        lea rdi, [objtool_L_str_177]
        call print
        mov rdi, r14
        call print
        lea rdi, [objtool_L_str_178]
        call print
        mov rdi, r13
        call print
        lea rdi, [objtool_L_str_4]
        call print
objtool_LBB3_523:
        mov qword[rbp - 80], r13
        cmp dword[input_format], 1
        je objtool_LBB3_632
        mov r13d, dword[input_size]
        cmp r13d, 8
        jb objtool_LBB3_632
        mov rbx, qword[source_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_179]
        call starts
        test eax, eax
        je objtool_LBB3_632
        mov qword[rbp - 56], rbx
        cmp dword[dumps], 0
        lea rax, [objtool_L_str_183]
        jne objtool_LBB3_842
        cmp dword[output_format], 1
        lea rax, [objtool_L_str_184]
        je objtool_LBB3_842
        and qword[archive+16], 0
        xorps xmm0, xmm0
        movups dqword[archive], xmm0
        movups dqword[archive+32], xmm0
        and dword[archive+72], 0
        and qword[archive+64], 0
        movaps xmm0, dqword[objtool_LCPI3_0]
        movups dqword[archive+48], xmm0
        xor eax, eax
        mov qword[rbp - 128], rax
        mov ecx, dword[archive+24]
        xor eax, eax
        mov qword[rbp - 120], rax
        mov dword[rbp - 176], 0
        mov dword[rbp - 144], 0
        mov dword[rbp - 96], 0
        xor eax, eax
        mov qword[rbp - 104], rax
        xor eax, eax
        mov qword[rbp - 160], rax
        push 4
        pop rax
        mov dword[rbp - 112], eax
        push 8
        pop rax
        mov esi, eax
objtool_LBB3_529:
        mov ebx, r13d
        sub ebx, esi
        mov qword[rbp - 88], rcx
        jbe objtool_LBB3_684
        mov qword[rbp - 72], rsi
        cmp ebx, 60
        jb objtool_LBB3_840
        mov r14d, dword[rbp - 72]
        add r14, qword[rbp - 56]
        cmp byte[r14 + 58], 96
        jne objtool_LBB3_840
        cmp byte[r14 + 59], 10
        jne objtool_LBB3_840
        lea rdi, [r14 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_840
        lea rdi, [r14 + 28]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_840
        lea rdi, [r14 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_840
        lea rdi, [r14 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_840
        lea rdi, [r14 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 148]
        call ar_number
        test eax, eax
        je objtool_LBB3_840
        mov edi, dword[rbp - 148]
        mov eax, edi
        and eax, 1
        lea edx, [rax + rdi]
        add ebx, -60
        cmp edx, ebx
        ja objtool_LBB3_840
        lea r8, [r14 + 60]
        test eax, eax
        je objtool_LBB3_541
        cmp byte[r8 + rdi], 10
        jne objtool_LBB3_840
objtool_LBB3_541:
        lea rcx, [r14 + 59]
        push 15
        pop rax
        xor r15d, r15d
objtool_LBB3_542:
        cmp r15, 16
        je objtool_LBB3_840
        mov r12d, eax
        inc r15
        dec rax
        cmp byte[r14 + r12], 32
        je objtool_LBB3_542
        cmp r15d, 16
        jne objtool_LBB3_547
        cmp byte[r14], 47
        jne objtool_LBB3_547
        mov rsi, qword[rbp - 72]
        cmp esi, 8
        je objtool_LBB3_551
        jmp objtool_LBB3_552
objtool_LBB3_547:
        mov qword[rbp - 168], rcx
        mov qword[rbp - 184], r8
        mov qword[rbp - 136], rdi
        mov qword[rbp - 208], rdx
        push 17
        pop rbx
        sub rbx, r15
        mov rdi, r14
        mov esi, ebx
        lea rdx, [objtool_L_str_192]
        call ar_label
        test eax, eax
        je objtool_LBB3_560
        mov rsi, qword[rbp - 72]
        cmp esi, 8
        mov rdx, qword[rbp - 208]
        mov rdi, qword[rbp - 136]
        mov r8, qword[rbp - 184]
        jne objtool_LBB3_552
        cmp r15d, 16
        je objtool_LBB3_551
        mov dword[archive+48], 8
        push 8
        pop rax
        mov dword[rbp - 112], eax
objtool_LBB3_551:
        mov qword[archive], r8
        mov dword[archive+24], edi
        mov rax, r8
        mov qword[rbp - 104], r8
        lea r12, [rules]
        jmp objtool_LBB3_605
objtool_LBB3_552:
        cmp qword[rbp - 104], 0
        je objtool_LBB3_840
        cmp dword[rbp - 96], 0
        jne objtool_LBB3_840
        cmp dword[rbp - 112], 4
        jne objtool_LBB3_840
        cmp qword[rbp - 128], 0
        jne objtool_LBB3_840
        cmp r15d, 16
        jne objtool_LBB3_840
        mov rcx, qword[rbp - 88]
        mov eax, ecx
        and eax, 1
        add eax, ecx
        add eax, 68
        cmp dword[rbp - 72], eax
        jne objtool_LBB3_840
        mov qword[archive+8], r8
        mov dword[archive+28], edi
        mov dword[rbp - 96], 0
        mov rax, r8
        mov qword[rbp - 128], r8
        mov rax, qword[rbp - 88]
        mov edi, eax
        push 4
        pop rax
        mov dword[rbp - 112], eax
objtool_LBB3_559:
        lea r12, [rules]
        mov rsi, qword[rbp - 72]
        jmp objtool_LBB3_605
objtool_LBB3_560:
        cmp r15d, 15
        mov rdx, qword[rbp - 208]
        mov rsi, qword[rbp - 136]
        mov r8, qword[rbp - 184]
        jne objtool_LBB3_571
        cmp byte[r14], 47
        jne objtool_LBB3_583
        cmp byte[r14 + 1], 47
        jne objtool_LBB3_583
        cmp qword[rbp - 160], 0
        jne objtool_LBB3_840
        cmp dword[rbp - 120], 0
        jne objtool_LBB3_840
        cmp dword[rbp - 96], 0
        jne objtool_LBB3_840
        mov qword[archive+16], r8
        mov dword[archive+32], esi
        xor eax, eax
objtool_LBB3_567:
        cmp rsi, rax
        je objtool_LBB3_607
        movzx ecx, byte[r8 + rax]
        cmp ecx, 10
        je objtool_LBB3_607
        test ecx, ecx
        je objtool_LBB3_606
        inc rax
        jmp objtool_LBB3_567
objtool_LBB3_571:
        and dword[rbp - 336], 0
        cmp ebx, 3
        jb objtool_LBB3_584
        mov rdi, r14
        lea rsi, [objtool_L_str_190]
        call starts
        test eax, eax
        je objtool_LBB3_584
        cmp qword[rbp - 160], 0
        jne objtool_LBB3_840
        cmp qword[rbp - 104], 0
        je objtool_LBB3_576
        cmp dword[rbp - 96], 0
        je objtool_LBB3_840
objtool_LBB3_576:
        lea rdi, [r14 + 3]
        push 14
        pop rsi
        sub esi, r15d
        push 10
        pop rdx
        lea rcx, [rbp - 336]
        call ar_number
        mov rdx, qword[rbp - 136]
        test eax, eax
        je objtool_LBB3_840
        mov eax, dword[rbp - 336]
        mov qword[rbp - 192], rax
        test eax, eax
        je objtool_LBB3_840
        cmp dword[rbp - 192], edx
        ja objtool_LBB3_840
        cmp dword[rbp - 192], 272
        ja objtool_LBB3_840
        mov rax, qword[rbp - 192]
        mov rcx, qword[rbp - 168]
objtool_LBB3_581:
        mov r15, rax
        sub rax, 1
        jb objtool_LBB3_598
        cmp byte[rcx + r15], 0
        je objtool_LBB3_581
        jmp objtool_LBB3_599
objtool_LBB3_583:
        and dword[rbp - 336], 0
objtool_LBB3_584:
        and dword[archive+60], 0
        push 16
        pop rax
        sub rax, r15
        mov r15, rax
        cmp byte[r14 + r12], 47
        cmovne r15d, ebx
        xor eax, eax
        mov qword[rbp - 192], rax
        mov rbx, r14
objtool_LBB3_585:
        cmp byte[r14], 47
        jne objtool_LBB3_594
        inc r14
        mov r12, r15
        lea esi, [r15 - 1]
        mov rdi, r14
        push 10
        pop rdx
        lea rcx, [rbp - 348]
        call ar_number
        test eax, eax
        je objtool_LBB3_840
        mov eax, dword[rbp - 348]
        cmp eax, dword[rbp - 176]
        jae objtool_LBB3_840
        test rax, rax
        je objtool_LBB3_590
        lea ecx, [rax - 1]
        cmp dword[rbp - 144], 0
        mov rdx, qword[rbp - 160]
        movzx ecx, byte[rdx + rcx]
        mov edx, 0
        push 10
        pop rsi
        cmove edx, esi
        cmp edx, ecx
        jne objtool_LBB3_840
objtool_LBB3_590:
        mov rcx, qword[rbp - 160]
        cmp byte[rcx + rax], 32
        jb objtool_LBB3_840
        mov rdi, qword[rbp - 136]
objtool_LBB3_592:
        cmp dword[rbp - 120], 4096
        je objtool_LBB3_840
        mov rcx, qword[rbp - 120]
        mov eax, ecx
        inc ecx
        mov dword[archive+36], ecx
        imul rax, rax, 36
        mov r8, qword[rbp - 192]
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
        mov rcx, qword[rbp - 88]
        jmp objtool_LBB3_604
objtool_LBB3_594:
        mov rdi, rbx
        mov esi, r15d
        call ar_name
        test eax, eax
        je objtool_LBB3_840
        mov rdi, rbx
        mov esi, r15d
        lea rdx, [objtool_L_str_193]
        call ar_label
        mov dword[rbp - 168], eax
        mov rdi, rbx
        mov r12, r15
        mov esi, r15d
        lea rdx, [objtool_L_str_194]
        call ar_label
        mov rdi, qword[rbp - 136]
        mov r14d, eax
        mov r15b, 1
        test eax, eax
        jne objtool_LBB3_602
        mov rdi, rbx
        mov rsi, r12
        mov qword[rbp - 248], r12
        lea rdx, [objtool_L_str_195]
        call ar_label
        test eax, eax
        setne r15b
        or eax, dword[rbp - 168]
        je objtool_LBB3_601
        mov rdi, qword[rbp - 136]
        jmp objtool_LBB3_602
objtool_LBB3_598:
        xor r15d, r15d
objtool_LBB3_599:
        mov rbx, qword[rbp - 184]
        mov dword[archive+56], 1
        mov rcx, qword[rbp - 72]
        mov rax, qword[rbp - 192]
        add eax, ecx
        add eax, 60
        add ecx, edx
        add ecx, 60
        or ecx, eax
        test cl, 7
        je objtool_LBB3_585
        and dword[archive+60], 0
        jmp objtool_LBB3_585
objtool_LBB3_601:
        mov rdi, rbx
        mov rsi, qword[rbp - 248]
        lea rdx, [objtool_L_str_196]
        call ar_label
        test eax, eax
        mov rdi, qword[rbp - 136]
        je objtool_LBB3_592
objtool_LBB3_602:
        cmp dword[rbp - 72], 8
        jne objtool_LBB3_840
        mov rcx, qword[rbp - 192]
        mov eax, ecx
        mov rdx, qword[rbp - 184]
        add rdx, rax
        mov qword[archive], rdx
        sub edi, ecx
        mov dword[archive+24], edi
        movzx eax, r15b
        lea eax, [4*rax + 4]
        mov dword[rbp - 96], eax
        mov dword[archive+40], eax
        mov dword[archive+56], 1
        mov dword[archive+44], ecx
        or r14d, dword[rbp - 168]
        mov dword[archive+52], r14d
        mov ecx, edi
        mov rax, rdx
        mov qword[rbp - 104], rdx
        mov rsi, qword[rbp - 72]
objtool_LBB3_604:
        mov edi, ecx
        lea r12, [rules]
        mov rdx, qword[rbp - 208]
objtool_LBB3_605:
        add esi, edx
        add esi, 60
        mov ecx, edi
        jmp objtool_LBB3_529
objtool_LBB3_606:
        mov dword[archive+68], 1
        push 1
        pop rax
        mov dword[rbp - 144], eax
objtool_LBB3_607:
        xor eax, eax
        mov qword[rbp - 120], rax
        xor ebx, ebx
        cmp dword[rbp - 144], 0
        sete bl
        mov r14d, 0
        push 10
        pop rax
        cmove r14d, eax
        neg ebx
        xor ecx, ecx
objtool_LBB3_608:
        cmp ecx, esi
        jae objtool_LBB3_622
        lea eax, [rcx + 1]
        mov edi, ecx
        cmp eax, esi
        jne objtool_LBB3_612
        mov al, byte[r8 + rdi]
        cmp al, r14b
        je objtool_LBB3_622
        cmp al, 10
        je objtool_LBB3_622
objtool_LBB3_612:
        cmp ecx, esi
        mov r15d, esi
        cmova r15d, ecx
        mov rax, rdi
objtool_LBB3_613:
        cmp rax, rsi
        jae objtool_LBB3_617
        cmp byte[r8 + rax], r14b
        je objtool_LBB3_616
        inc rax
        jmp objtool_LBB3_613
objtool_LBB3_616:
        mov r15d, eax
objtool_LBB3_617:
        cmp r15d, esi
        je objtool_LBB3_840
        cmp r15d, ecx
        je objtool_LBB3_840
        cmp dword[rbp - 144], 0
        jne objtool_LBB3_621
        lea eax, [r15 - 1]
        cmp byte[r8 + rax], 47
        jne objtool_LBB3_840
objtool_LBB3_621:
        add rdi, r8
        mov esi, ebx
        sub esi, ecx
        add esi, r15d
        call ar_name
        mov r8, qword[rbp - 184]
        mov rsi, qword[rbp - 136]
        mov rdx, qword[rbp - 208]
        add r15d, eax
        mov ecx, r15d
        test eax, eax
        jne objtool_LBB3_608
        jmp objtool_LBB3_840
objtool_LBB3_622:
        mov eax, esi
        mov dword[rbp - 176], esi
        mov rax, qword[rbp - 88]
        mov edi, eax
        mov dword[rbp - 96], 0
        mov rax, r8
        mov qword[rbp - 160], r8
        jmp objtool_LBB3_559
objtool_LBB3_623:
        cmp byte[rbp - 44], 0
        je objtool_LBB3_633
        mov rdi, r13
        call writable
        lea rbx, [objtool_L_str_175]
        test eax, eax
        lea r15, [files]
        je objtool_LBB3_846
        cmp dword[map_count], 0
        je objtool_LBB3_633
        mov rdi, r13
        lea rsi, [path_a]
        call normalize
        lea rbx, [objtool_L_str_175]
        test eax, eax
        lea r15, [files]
        je objtool_LBB3_846
        lea rbx, [map_files]
        xor r15d, r15d
objtool_LBB3_628:
        mov eax, dword[map_count]
        cmp r15, rax
        jae objtool_LBB3_633
        mov rdi, qword[rbx]
        call distinct
        inc r15
        add rbx, 8
        test eax, eax
        jne objtool_LBB3_628
objtool_LBB3_630:
        lea rbx, [objtool_L_str_175]
objtool_LBB3_631:
        lea r15, [files]
        jmp objtool_LBB3_846
objtool_LBB3_632:
        mov rdi, r14
        call rewrite_object
        jmp objtool_LBB3_843
objtool_LBB3_633:
        xor ebx, ebx
objtool_LBB3_634:
        movsxd rax, dword[rule_count]
        cmp rbx, rax
        jge objtool_LBB3_655
        imul r15, rbx, 48
        cmp dword[r15 + r12], 12
        jl objtool_LBB3_653
        lea r12, [rules]
        mov rdi, qword[r15 + r12 + 16]
        lea rsi, [path_a]
        call normalize
        test eax, eax
        je objtool_LBB3_630
        cmp byte[rbp - 44], 0
        je objtool_LBB3_639
        mov rdi, r13
        call distinct
        test eax, eax
        je objtool_LBB3_630
objtool_LBB3_639:
        lea rax, [r12 + r15]
        cmp dword[rax], 14
        jne objtool_LBB3_653
        mov rdi, r14
        call distinct
        test eax, eax
        je objtool_LBB3_654
        lea r12, [rules]
        lea rax, [r15 + r12]
        add rax, 16
        mov rdi, qword[rax]
        call writable
        test eax, eax
        je objtool_LBB3_630
        lea r15, [map_files]
        xor r12d, r12d
objtool_LBB3_643:
        mov eax, dword[map_count]
        cmp r12, rax
        jae objtool_LBB3_645
        mov rdi, qword[r15]
        call distinct
        inc r12
        add r15, 8
        test eax, eax
        jne objtool_LBB3_643
        jmp objtool_LBB3_654
objtool_LBB3_645:
        mov eax, dword[rule_count]
        lea r15, [rules+16]
        xor r12d, r12d
objtool_LBB3_646:
        movsxd rcx, eax
        cmp r12, rcx
        jge objtool_LBB3_653
        mov ecx, dword[r15 - 16]
        lea edx, [rcx - 12]
        cmp edx, 2
        jae objtool_LBB3_650
objtool_LBB3_648:
        mov rdi, qword[r15]
        call distinct
        test eax, eax
        je objtool_LBB3_654
        mov eax, dword[rule_count]
        jmp objtool_LBB3_652
objtool_LBB3_650:
        cmp ecx, 14
        jne objtool_LBB3_652
        cmp r12, rbx
        jb objtool_LBB3_648
objtool_LBB3_652:
        inc r12
        add r15, 48
        jmp objtool_LBB3_646
objtool_LBB3_653:
        inc rbx
        lea r12, [rules]
        jmp objtool_LBB3_634
objtool_LBB3_654:
        lea rbx, [objtool_L_str_175]
        lea r15, [files]
objtool_LBB3_683:
        lea r12, [rules]
        jmp objtool_LBB3_846
objtool_LBB3_655:
        cmp byte[editing], 1
        lea r15, [files]
        jne objtool_LBB3_521
        xor ebx, ebx
        xor esi, esi
        mov qword[rbp - 80], r13
objtool_LBB3_657:
        movsxd rcx, eax
        cmp rbx, rcx
        jge objtool_LBB3_521
        imul rdx, rbx, 48
        mov ecx, dword[rdx + r12]
        and ecx, -2
        cmp ecx, 12
        jne objtool_LBB3_681
        mov eax, esi
        mov r8, qword[section_bytes]
        add r8, rax
        cmp byte[rdx + r12 + 46], 0
        mov r12, qword[rdx + r12 + 16]
        mov dword[rbp - 56], esi
        mov qword[rbp - 72], rdx
        mov qword[rbp - 88], rax
        je objtool_LBB3_679
        mov qword[rbp - 112], rbx
        lea rax, [r12 + 1]
        mov rbx, r12
        mov rsi, 35184372090881
objtool_LBB3_661:
        movzx ecx, byte[rax - 1]
        lea edx, [rcx - 47]
        cmp edx, 45
        ja objtool_LBB3_664
        bt rsi, rdx
        jae objtool_LBB3_664
        mov rbx, rax
        jmp objtool_LBB3_665
objtool_LBB3_664:
        test ecx, ecx
        je objtool_LBB3_666
objtool_LBB3_665:
        inc rax
        jmp objtool_LBB3_661
objtool_LBB3_666:
        mov qword[rbp - 104], r8
        mov rdi, rbx
        call length
        test eax, eax
        je objtool_LBB3_682
        mov r13d, eax
        and r13d, -4
        mov edx, 67108864
        sub edx, dword[rbp - 56]
        lea ecx, [r13 + 8]
        cmp ecx, edx
        ja objtool_LBB3_682
        mov dword[rbp - 96], eax
        mov dword[rbp - 128], ecx
        mov rsi, qword[result_bytes]
        mov rdi, r12
        mov edx, 67108864
        call snapshot
        test rax, rax
        js objtool_LBB3_682
        add r13d, 4
        mov rcx, qword[result_bytes]
        push -1
        pop r15
        xor edx, edx
        mov rdi, qword[rbp - 104]
objtool_LBB3_670:
        cmp rdx, rax
        je objtool_LBB3_675
        movzx esi, byte[rcx + rdx]
        xor r15d, esi
        push 8
        pop rsi
objtool_LBB3_672:
        sub esi, 1
        jb objtool_LBB3_674
        mov r8d, r15d
        shr r8d, 1
        and r15d, 1
        neg r15d
        and r15d, -306674912
        xor r15d, r8d
        jmp objtool_LBB3_672
objtool_LBB3_674:
        inc rdx
        jmp objtool_LBB3_670
objtool_LBB3_675:
        mov r12d, dword[rbp - 96]
        mov rsi, rbx
        mov rdx, r12
        call memcpy
        mov rdi, qword[rbp - 104]
        add r12, rdi
        mov eax, r13d
        sub eax, dword[rbp - 96]
        xor ecx, ecx
        mov rbx, qword[rbp - 112]
        mov esi, dword[rbp - 56]
        mov rdx, qword[rbp - 72]
objtool_LBB3_676:
        cmp rax, rcx
        je objtool_LBB3_678
        mov byte[r12 + rcx], 0
        inc rcx
        jmp objtool_LBB3_676
objtool_LBB3_678:
        mov eax, r13d
        not r15d
        mov dword[rdi + rax], r15d
        mov eax, dword[rbp - 128]
        lea r15, [files]
        mov r13, qword[rbp - 80]
        jmp objtool_LBB3_680
objtool_LBB3_679:
        mov edx, 67108864
        sub edx, esi
        mov rdi, r12
        mov rsi, r8
        call snapshot
        mov rdx, qword[rbp - 72]
        mov esi, dword[rbp - 56]
        test rax, rax
        js objtool_LBB3_682
objtool_LBB3_680:
        mov rcx, qword[rbp - 88]
        add rcx, qword[section_bytes]
        lea r12, [rules]
        mov qword[rdx + r12 + 32], rcx
        mov dword[rdx + r12 + 40], eax
        add esi, eax
        mov eax, dword[rule_count]
objtool_LBB3_681:
        inc rbx
        jmp objtool_LBB3_657
objtool_LBB3_682:
        lea rbx, [objtool_L_str_176]
        jmp objtool_LBB3_683
objtool_LBB3_684:
        cmp qword[rbp - 104], 0
        je objtool_LBB3_707
        cmp dword[rbp - 96], 0
        je objtool_LBB3_688
        push 1
        pop rdi
        call bsd_check_map
        test eax, eax
        je objtool_LBB3_702
        mov dword[archive+64], 1
        jmp objtool_LBB3_707
objtool_LBB3_688:
        mov ebx, ecx
        lea rax, [objtool_L_str_185]
        sub ebx, dword[rbp - 112]
        jb objtool_LBB3_842
        mov rdi, qword[rbp - 104]
        mov r14d, dword[rbp - 112]
        mov esi, r14d
        xor edx, edx
        call ar_read
        mov esi, eax
        mov eax, ebx
        xor edx, edx
        div r14d
        mov ecx, eax
        lea rax, [objtool_L_str_185]
        cmp esi, ecx
        mov rcx, qword[rbp - 88]
        ja objtool_LBB3_842
        mov r12d, ecx
        lea r15d, [rsi + 1]
        mov eax, dword[rbp - 112]
        imul r15d, eax
        mov r13d, eax
        mov rax, qword[rbp - 104]
        add r13, rax
        mov rdx, rsi
        mov qword[rbp - 96], rsi
        mov edx, esi
        mov qword[rbp - 72], rdx
        xor r14d, r14d
objtool_LBB3_691:
        mov ebx, r15d
        cmp r14, qword[rbp - 72]
        jae objtool_LBB3_829
        cmp r15d, ecx
        jae objtool_LBB3_829
        cmp byte[rax + rbx], 0
        je objtool_LBB3_840
        mov esi, dword[rbp - 112]
        mov edi, esi
        imul edi, r14d
        add rdi, r13
        xor edx, edx
        call ar_read
        mov edi, eax
        call ar_target
        test eax, eax
        je objtool_LBB3_840
        mov rcx, qword[rbp - 88]
        cmp r15d, ecx
        cmovbe r15d, ecx
        mov rax, qword[rbp - 104]
objtool_LBB3_696:
        cmp r12, rbx
        je objtool_LBB3_700
        cmp byte[rax + rbx], 0
        je objtool_LBB3_699
        inc rbx
        jmp objtool_LBB3_696
objtool_LBB3_699:
        mov r15d, ebx
objtool_LBB3_700:
        cmp r15d, r12d
        je objtool_LBB3_840
        inc r15d
        inc r14
        jmp objtool_LBB3_691
objtool_LBB3_702:
        mov eax, dword[archive+36]
        imul rax, rax, 36
        xor ecx, ecx
        lea rdx, [archive]
objtool_LBB3_703:
        cmp rax, rcx
        je objtool_LBB3_705
        mov byte[rcx + rdx + 109], 0
        add rcx, 36
        jmp objtool_LBB3_703
objtool_LBB3_705:
        xor edi, edi
        call bsd_check_map
        mov ecx, eax
objtool_LBB3_706:
        lea rax, [objtool_L_str_185]
        test ecx, ecx
        lea r12, [rules]
        je objtool_LBB3_842
objtool_LBB3_707:
        mov r14, qword[ar_stage]
        test r14, r14
        jne objtool_LBB3_709
        mov edi, 67108864
        call workspace
        mov r14, rax
        mov qword[ar_stage], rax
        lea rax, [objtool_L_str_186]
        test r14, r14
        je objtool_LBB3_842
objtool_LBB3_709:
        mov rsi, qword[archive+16]
        test rsi, rsi
        mov qword[rbp - 160], r14
        je objtool_LBB3_711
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
        lea edx, [rbx + rax]
        add edx, 60
        jmp objtool_LBB3_712
objtool_LBB3_711:
        xor edx, edx
objtool_LBB3_712:
        lea r15, [archive]
        xor r14d, r14d
        mov rsi, qword[rbp - 56]
objtool_LBB3_713:
        mov eax, dword[archive+36]
        mov ecx, edx
        mov qword[rbp - 128], rcx
        cmp r14, rax
        mov qword[rbp - 104], rdx
        jae objtool_LBB3_804
        imul rdi, r14, 36
        mov ecx, dword[rdi + r15 + 76]
        mov eax, dword[rdi + r15 + 88]
        mov qword[rbp - 120], rcx
        add rcx, rsi
        mov qword[rbp - 112], rcx
        lea rcx, [rax + rcx + 60]
        mov qword[source_bytes], rcx
        mov edx, dword[rdi + r15 + 80]
        mov dword[input_size], edx
        cmp rdx, 4
        mov qword[rbp - 96], rdi
        jb objtool_LBB3_716
        mov eax, dword[rcx]
        cmp eax, 1179403647
        sete r13b
        jmp objtool_LBB3_718
objtool_LBB3_716:
        cmp edx, 2
        jb objtool_LBB3_719
        movzx eax, word[rcx]
        xor r13d, r13d
objtool_LBB3_718:
        mov bl, 1
        cmp ax, -31132
        jne objtool_LBB3_720
        jmp objtool_LBB3_741
objtool_LBB3_719:
        xor r13d, r13d
objtool_LBB3_720:
        mov dword[rbp - 160], r13d
        mov qword[rbp - 72], rcx
        mov qword[rbp - 88], rdx
        call big_object
        mov r11, qword[rbp - 88]
        mov r10, qword[rbp - 72]
        test eax, eax
        setne bl
        cmp r11d, 4
        jb objtool_LBB3_740
        test eax, eax
        jne objtool_LBB3_740
        cmp dword[r10], -65536
        jne objtool_LBB3_740
        cmp r11d, 20
        jb objtool_LBB3_826
        cmp word[r10 + 4], 0
        jne objtool_LBB3_826
        cmp word[r10 + 6], -31132
        jne objtool_LBB3_826
        mov eax, dword[r10 + 12]
        lea ecx, [r11 - 20]
        cmp eax, ecx
        ja objtool_LBB3_826
        add rax, 20
        mov ecx, r11d
        sub ecx, eax
        jne objtool_LBB3_769
objtool_LBB3_728:
        movzx edx, word[r10 + 18]
        cmp edx, 19
        ja objtool_LBB3_860
        mov r11d, edx
        and r11d, 3
        cmp r11d, 3
        je objtool_LBB3_860
        cmp dx, 3
        ja objtool_LBB3_732
        cmp word[r10 + 16], 0
        je objtool_LBB3_860
objtool_LBB3_732:
        and edx, -4
        xor ecx, ecx
        cmp edx, 16
        sete cl
        or ecx, 2
        mov edx, eax
        xor esi, esi
        push 20
        pop rdi
objtool_LBB3_733:
        cmp esi, ecx
        je objtool_LBB3_775
        mov r9d, edi
        cmp edi, eax
        mov r8d, eax
        cmova r8d, edi
objtool_LBB3_735:
        cmp r9, rdx
        jae objtool_LBB3_739
        cmp byte[r10 + r9], 0
        je objtool_LBB3_738
        inc r9
        jmp objtool_LBB3_735
objtool_LBB3_738:
        mov r8d, r9d
objtool_LBB3_739:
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
        jne objtool_LBB3_733
        jmp objtool_LBB3_802
objtool_LBB3_740:
        test eax, eax
        sete al
        mov r13d, dword[rbp - 160]
        mov ecx, r13d
        not cl
        test cl, al
        mov rsi, qword[rbp - 112]
        jne objtool_LBB3_749
objtool_LBB3_741:
        mov eax, dword[input_format]
        cmp eax, 3
        sete cl
        cmp eax, 2
        sete al
        test r13b, cl
        jne objtool_LBB3_825
        and al, bl
        jne objtool_LBB3_825
        xor edi, edi
        call rewrite_object
        test rax, rax
        jne objtool_LBB3_842
        mov r10, qword[result_bytes]
        mov r11d, dword[used]
        test bl, bl
        mov rsi, qword[rbp - 112]
        mov rdi, qword[rbp - 104]
        mov r8d, r13d
        je objtool_LBB3_746
        mov eax, dword[coff_width]
        mov rbx, qword[rbp - 96]
        mov byte[rbx + r15 + 108], al
        lea rcx, [r10 + 8]
        lea rdx, [r10 + 48]
        cmp eax, 20
        cmove rcx, rdx
        mov edx, dword[rcx]
        mov dword[rbx + r15 + 96], edx
        mov ecx, dword[rcx + 4]
        mov dword[rbx + r15 + 100], ecx
        imul ecx, eax
        add ecx, edx
        mov dword[rbx + r15 + 104], ecx
        mov cl, 1
        mov r9, qword[rbp - 56]
        jmp objtool_LBB3_752
objtool_LBB3_746:
        mov eax, dword[symtab]
        test rax, rax
        mov r9, qword[rbp - 56]
        mov rbx, qword[rbp - 96]
        je objtool_LBB3_751
        mov rcx, qword[new_index]
        mov r12d, dword[rcx + 4*rax]
        test r12, r12
        je objtool_LBB3_751
        mov rdi, qword[new_sections]
        shl r12, 6
        mov eax, dword[rdi + r12 + 24]
        mov dword[rbx + r15 + 96], eax
        mov rax, qword[rdi + r12 + 32]
        xor ecx, ecx
        xor edx, edx
        push 24
        pop r8
        div r8
        mov r8d, r13d
        mov rsi, qword[rbp - 112]
        mov dword[rbx + r15 + 100], eax
        mov eax, dword[rdi + r12 + 40]
        shl rax, 6
        mov eax, dword[rdi + rax + 24]
        mov rdi, qword[rbp - 104]
        mov dword[rbx + r15 + 104], eax
        jmp objtool_LBB3_752
objtool_LBB3_749:
        mov rbx, qword[rbp - 96]
        cmp byte[rbx + r15 + 109], 0
        mov r9, qword[rbp - 56]
        jne objtool_LBB3_828
        xor ecx, ecx
        xor r8d, r8d
        mov rax, qword[rbp - 120]
        mov rdi, qword[rbp - 104]
        jmp objtool_LBB3_753
objtool_LBB3_751:
        xor ecx, ecx
objtool_LBB3_752:
        mov rax, qword[rbp - 120]
objtool_LBB3_753:
        lea r13, [r9 + rax]
        add r13, 60
        lea r9, [rbx + r15]
        add r9, 88
        mov eax, dword[archive+60]
        mov edx, r11d
        neg edx
        and edx, 7
        test r8b, r8b
        mov r12d, 0
        cmovne r12d, edx
        test cl, cl
        cmovne r12d, edx
        test eax, eax
        cmove r12d, eax
        mov edx, dword[r9]
        test edx, edx
        cmove r13, rsi
        mov qword[rbp - 120], r13
        cmp dword[archive+56], 0
        je objtool_LBB3_755
        mov eax, dword[rbx + r15 + 92]
        push 4
        pop rdx
        sub edx, edi
        sub edx, eax
        and edx, 7
        add edx, eax
        mov dword[r9], edx
objtool_LBB3_755:
        mov qword[rbp - 72], r10
        mov qword[rbp - 88], r11
        add edx, r12d
        add edx, r11d
        mov eax, edx
        and eax, 1
        lea r13d, [rax + rdx]
        add r13d, 60
        mov eax, 67108864
        sub eax, edi
        cmp r13d, eax
        ja objtool_LBB3_824
        mov r15, r9
        mov qword[rbp - 144], r14
        lea rax, [archive]
        mov dword[rbx + rax + 84], edi
        mov rax, qword[ar_stage]
        mov rbx, qword[rbp - 128]
        mov qword[rbp - 160], rax
        add rbx, rax
        mov rdi, rbx
        call ar_header
        cmp dword[r15], 0
        je objtool_LBB3_764
        mov rdi, rbx
        lea rsi, [objtool_L_str_190]
        push 3
        pop r14
        mov rdx, r14
        call memcpy
        mov rcx, r15
        lea rdi, [rbx + 3]
objtool_LBB3_758:
        cmp r14, 16
        je objtool_LBB3_760
        mov byte[rbx + r14], 32
        inc r14
        jmp objtool_LBB3_758
objtool_LBB3_760:
        mov esi, dword[rcx]
        call ar_decimal
        lea rdi, [rbx + 60]
        lea rax, [archive]
        mov rcx, qword[rbp - 96]
        mov r14d, dword[rcx + rax + 92]
        mov rsi, qword[rbp - 120]
        mov rdx, r14
        call memcpy
        mov rdi, rbx
        lea rax, [rbx + r14]
        add rax, 60
        mov ecx, dword[r15]
        sub ecx, r14d
        xor edx, edx
        mov rsi, qword[rbp - 72]
        mov r8, qword[rbp - 88]
objtool_LBB3_761:
        cmp rcx, rdx
        je objtool_LBB3_763
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB3_761
objtool_LBB3_763:
        mov eax, dword[r15]
        jmp objtool_LBB3_765
objtool_LBB3_764:
        mov rcx, r15
        mov rdi, rbx
        xor eax, eax
        mov rsi, qword[rbp - 72]
        mov r8, qword[rbp - 88]
objtool_LBB3_765:
        mov eax, eax
        mov r14, rdi
        add rdi, rax
        add rdi, 60
        mov ebx, r8d
        mov rdx, rbx
        call memcpy
        mov eax, dword[r15]
        add rax, r14
        add rax, 60
        add rax, rbx
        mov ecx, r12d
        xor edx, edx
        lea r12, [rules]
        lea r15, [archive]
        mov rsi, qword[rbp - 56]
        mov r14, qword[rbp - 144]
        mov rdi, qword[rbp - 104]
objtool_LBB3_766:
        cmp rcx, rdx
        je objtool_LBB3_768
        mov byte[rax + rdx], 10
        inc rdx
        jmp objtool_LBB3_766
objtool_LBB3_768:
        add r13d, edi
        inc r14
        mov edx, r13d
        jmp objtool_LBB3_713
objtool_LBB3_769:
        test r11b, 7
        jne objtool_LBB3_891
        cmp ecx, 7
        ja objtool_LBB3_891
        cmp dword[archive+60], 0
        je objtool_LBB3_891
        mov rcx, rax
objtool_LBB3_773:
        cmp rcx, r11
        jae objtool_LBB3_728
        cmp byte[r10 + rcx], 10
        lea rcx, [rcx + 1]
        je objtool_LBB3_773
        jmp objtool_LBB3_803
objtool_LBB3_775:
        mov dword[rbp - 176], r11d
        mov qword[rbp - 144], r14
        cmp edi, eax
        jne objtool_LBB3_894
        cmp dword[address_count], 0
        jne objtool_LBB3_890
        cmp byte[section_adjust+8], 0
        jne objtool_LBB3_890
        cmp byte[start_set], 0
        jne objtool_LBB3_890
        cmp byte[start_adjust+8], 0
        jne objtool_LBB3_890
        cmp byte[extract_symbol], 0
        jne objtool_LBB3_897
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB3_898
        cmp dword[input_format], 2
        je objtool_LBB3_899
        cmp dword[output_format], 2
        je objtool_LBB3_899
        test byte[elf_rules], 1
        jne objtool_LBB3_899
        test byte[debug_only], 1
        jne objtool_LBB3_899
        cmp dword[dwo], 0
        jne objtool_LBB3_899
        test byte[editing], 1
        jne objtool_LBB3_899
        cmp dword[debug_mode], 0
        jne objtool_LBB3_899
        mov rax, qword[rbp - 72]
        lea r15, [rax + 20]
        mov rbx, qword[result_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_208]
        push 6
        pop rdx
        call memcpy
        mov qword[rbp - 136], rbx
        add rbx, 6
        mov rdi, r15
        call length
        lea edx, [rax + 1]
        mov rdi, rbx
        mov rsi, r15
        call memcpy
        cmp dword[prefix_len], 0
        jne objtool_LBB3_889
        push 4
        pop rbx
        mov edi, ebx
        mov r14, r15
        mov rsi, r15
        call find_rule
        test rax, rax
        jne objtool_LBB3_889
        mov edi, ebx
        mov rsi, qword[rbp - 136]
        call find_rule
        test rax, rax
        jne objtool_LBB3_889
        mov eax, dword[rule_count]
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        imul r13, rax, 48
        xor r12d, r12d
objtool_LBB3_793:
        cmp r13, r12
        je objtool_LBB3_801
        lea rax, [rules]
        cmp dword[r12 + rax], 6
        jne objtool_LBB3_800
        lea rax, [rules]
        mov r15, qword[r12 + rax + 8]
        mov rbx, qword[r12 + rax + 16]
        mov rdi, r15
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_800
        mov rdi, r14
        mov rsi, r15
        call same
        test eax, eax
        jne objtool_LBB3_827
        mov rdi, qword[rbp - 136]
        mov rsi, r15
        call same
        test eax, eax
        jne objtool_LBB3_827
        mov rdi, r14
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_827
        mov rdi, qword[rbp - 136]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_827
objtool_LBB3_800:
        add r12, 48
        jmp objtool_LBB3_793
objtool_LBB3_801:
        mov eax, dword[rbp - 176]
        inc al
        lea r15, [archive]
        mov rbx, qword[rbp - 96]
        mov byte[rbx + r15 + 110], al
        mov dword[archive+72], 1
        xor ecx, ecx
        mov r9, qword[rbp - 56]
        mov rdi, qword[rbp - 104]
        mov r14, qword[rbp - 144]
        mov r10, qword[rbp - 72]
        mov r11, qword[rbp - 88]
        mov rsi, qword[rbp - 112]
        mov rax, qword[rbp - 120]
        mov r8d, dword[rbp - 160]
        jmp objtool_LBB3_753
objtool_LBB3_802:
        lea rax, [objtool_L_str_202]
        jmp objtool_LBB3_842
objtool_LBB3_803:
        lea rax, [objtool_L_str_200]
        jmp objtool_LBB3_842
objtool_LBB3_804:
        mov rdi, qword[result_bytes]
        mov qword[rbp - 112], rdi
        lea rsi, [objtool_L_str_179]
        push 8
        pop rdx
        call memcpy
        cmp qword[archive], 0
        push 8
        pop rax
        je objtool_LBB3_927
        cmp byte[all], 1
        jne objtool_LBB3_809
        cmp dword[add_count], 0
        jne objtool_LBB3_809
        cmp dword[archive+72], 0
        jne objtool_LBB3_809
        cmp qword[archive+8], 0
        je objtool_LBB3_927
objtool_LBB3_809:
        cmp dword[dwo], 2
        je objtool_LBB3_927
        mov ecx, dword[archive+40]
        mov rax, qword[rbp - 112]
        add rax, 8
        mov qword[rbp - 168], rax
        mov eax, dword[archive+48]
        mov qword[rbp - 176], rax
        mov rax, rcx
        mov qword[rbp - 96], rcx
        test rcx, rcx
        je objtool_LBB3_812
        mov rax, qword[rbp - 56]
        lea rsi, [rax + 8]
        mov edx, dword[archive+44]
        add edx, 60
        mov rdi, qword[rbp - 168]
        call memcpy
objtool_LBB3_812:
        cmp qword[archive+8], 0
        je objtool_LBB3_814
        mov rsi, qword[archive]
        add rsi, -60
        mov rdi, qword[rbp - 168]
        push 60
        pop rbx
        mov rdx, rbx
        call memcpy
        mov rsi, qword[archive+8]
        add rsi, -60
        lea rdi, [rbp - 336]
        mov rdx, rbx
        call memcpy
objtool_LBB3_814:
        mov eax, dword[archive+44]
        cmp qword[rbp - 96], 0
        je objtool_LBB3_862
        mov ecx, eax
        and ecx, 7
        cmp ecx, 4
        je objtool_LBB3_862
        mov rsi, qword[rbp - 56]
        lea rdx, [rsi + 60]
        test eax, eax
        push 16
        pop rcx
        cmove eax, ecx
        cmove rdx, rsi
        lea rsi, [rdx + 8]
        add rdx, 7
        mov r8, 140741783322625
objtool_LBB3_817:
        mov rcx, rax
        sub rax, 1
        jb objtool_LBB3_821
        movzx edi, byte[rdx + rcx]
        cmp rdi, 47
        ja objtool_LBB3_820
        bt r8, rdi
        jb objtool_LBB3_817
objtool_LBB3_820:
        cmp ecx, 21
        jae objtool_LBB3_888
objtool_LBB3_821:
        mov dword[archive+44], 20
        mov rax, qword[rbp - 112]
        lea rdi, [rax + 68]
        xor eax, eax
objtool_LBB3_822:
        cmp rax, 20
        je objtool_LBB3_861
        mov byte[rdi + rax], 0
        inc rax
        jmp objtool_LBB3_822
objtool_LBB3_824:
        lea rax, [objtool_L_str_189]
        jmp objtool_LBB3_841
objtool_LBB3_825:
        lea rax, [objtool_L_str_187]
        jmp objtool_LBB3_842
objtool_LBB3_826:
        lea rax, [objtool_L_str_198]
        jmp objtool_LBB3_842
objtool_LBB3_827:
        lea rax, [objtool_L_str_210]
        jmp objtool_LBB3_841
objtool_LBB3_828:
        lea rax, [objtool_L_str_188]
        jmp objtool_LBB3_842
objtool_LBB3_829:
        lea rax, [objtool_L_str_185]
        cmp r14, qword[rbp - 72]
        lea r12, [rules]
        mov rsi, qword[rbp - 96]
        jb objtool_LBB3_842
        cmp r15d, ecx
        jne objtool_LBB3_895
objtool_LBB3_831:
        mov r13, qword[archive+8]
        test r13, r13
        je objtool_LBB3_707
        mov ecx, dword[archive+28]
        mov eax, dword[archive+36]
        mov qword[rbp - 88], rax
        lea edx, [4*rax + 8]
        lea rax, [objtool_L_str_185]
        mov dword[rbp - 112], ecx
        mov qword[rbp - 128], rdx
        cmp ecx, edx
        jb objtool_LBB3_842
        lea rax, [objtool_L_str_185]
        mov rcx, qword[rbp - 88]
        cmp dword[r13], ecx
        jne objtool_LBB3_842
        mov rax, qword[rbp - 88]
        lea ecx, [4*rax]
        mov edx, ecx
        lea rax, [objtool_L_str_185]
        mov qword[rbp - 144], rdx
        cmp dword[r13 + rdx + 4], esi
        jne objtool_LBB3_842
        lea rax, [objtool_L_str_185]
        cmp esi, 8388608
        ja objtool_LBB3_842
        mov edx, dword[rbp - 112]
        sub edx, ecx
        add edx, -8
        shr edx, 1
        lea rax, [objtool_L_str_185]
        cmp edx, esi
        jb objtool_LBB3_842
        mov rax, qword[rbp - 88]
        lea rax, [4*rax + 4]
        xor ecx, ecx
        lea rdx, [archive+76]
objtool_LBB3_838:
        lea rsi, [rcx + 4]
        cmp rax, rsi
        je objtool_LBB3_929
        lea rdi, [rdx + 36]
        and ecx, -4
        mov r8d, dword[r13 + rcx + 4]
        mov rcx, rsi
        cmp r8d, dword[rdx]
        mov rdx, rdi
        je objtool_LBB3_838
objtool_LBB3_840:
        lea rax, [objtool_L_str_185]
objtool_LBB3_841:
        lea r12, [rules]
objtool_LBB3_842:
        mov rcx, qword[rbp - 56]
        mov qword[source_bytes], rcx
        lea r15, [files]
objtool_LBB3_843:
        mov rbx, qword[address_error]
        test rbx, rbx
        mov r13, qword[rbp - 80]
        jne objtool_LBB3_846
        mov rbx, qword[transform_error]
        test rbx, rbx
        jne objtool_LBB3_846
        mov rbx, rax
        test rax, rax
        je objtool_LBB3_849
objtool_LBB3_846:
        cmp dword[name_conflict], 0
        lea rax, [objtool_L_str_13]
        cmovne rbx, rax
        test rbx, rbx
        mov r13, qword[rbp - 64]
        je objtool_LBB3_848
        mov rdi, qword[rbp - 216]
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
        mov qword[rbp - 232], rax
objtool_LBB3_848:
        inc r13
        jmp objtool_LBB3_514
objtool_LBB3_849:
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
objtool_LBB3_850:
        movsxd rax, dword[rule_count]
        cmp r15, rax
        jge objtool_LBB3_854
        cmp dword[r14 - 40], 14
        jne objtool_LBB3_853
        mov rdi, qword[r14 - 24]
        mov rsi, qword[r14 - 8]
        mov edx, dword[r14]
        call publish
        test eax, eax
        je objtool_LBB3_859
objtool_LBB3_853:
        inc r15
        add r14, 48
        jmp objtool_LBB3_850
objtool_LBB3_854:
        cmp byte[rbp - 44], 0
        lea r15, [files]
        je objtool_LBB3_856
        mov edx, dword[used]
        mov rdi, r13
        mov rsi, rbx
        call publish
        lea rbx, [objtool_L_str_181]
        test eax, eax
        je objtool_LBB3_846
objtool_LBB3_856:
        cmp byte[rbp - 196], 0
        je objtool_LBB3_858
        push 11
        pop rdi
        push 12
        pop rsi
        mov rdx, r13
        lea rcx, [rbp - 272]
        mov r8, rsi
        call object_call
        lea rbx, [objtool_L_str_182]
        test rax, rax
        jne objtool_LBB3_846
objtool_LBB3_858:
        xor ebx, ebx
        jmp objtool_LBB3_846
objtool_LBB3_859:
        lea rbx, [objtool_L_str_180]
        jmp objtool_LBB3_631
objtool_LBB3_860:
        lea rax, [objtool_L_str_201]
        jmp objtool_LBB3_842
objtool_LBB3_861:
        mov edx, ecx
        call memcpy
        mov rdi, qword[rbp - 168]
        lea rsi, [objtool_L_str_211]
        push 16
        pop rdx
        call memcpy
        mov eax, dword[archive+44]
objtool_LBB3_862:
        mov rcx, qword[rbp - 112]
        lea rdx, [rcx + 68]
        mov qword[rbp - 384], rdx
        mov eax, eax
        and dword[rbp - 148], 0
        add rax, rcx
        add rax, 68
        mov qword[rbp - 224], rax
        and dword[rbp - 200], 0
        mov rax, qword[new_symbols]
        mov qword[rbp - 72], rax
        mov rax, qword[rbp - 160]
        add rax, 60
        mov qword[rbp - 144], rax
        mov eax, dword[archive+36]
        mov qword[rbp - 120], rax
        xor r8d, r8d
objtool_LBB3_863:
        cmp r8, qword[rbp - 120]
        jae objtool_LBB3_892
        imul r14, r8, 36
        lea rcx, [archive]
        mov eax, dword[r14 + rcx + 84]
        mov ebx, dword[r14 + rcx + 88]
        add rax, qword[rbp - 144]
        add rbx, rax
        cmp byte[r14 + rcx + 110], 0
        mov qword[rbp - 88], r8
        je objtool_LBB3_869
        add rbx, 20
        mov dword[rsp], 1
        mov rdi, qword[rbp - 72]
        mov rsi, qword[rbp - 56]
        lea rdx, [rbp - 148]
        lea rcx, [rbp - 200]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB3_888
        lea rax, [archive]
        add rax, r14
        add rax, 110
        cmp byte[rax], 2
        je objtool_LBB3_868
        and dword[rsp], 0
        mov rdi, qword[rbp - 72]
        mov rsi, qword[rbp - 56]
        lea rdx, [rbp - 148]
        lea rcx, [rbp - 200]
        mov r8, qword[rbp - 88]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB3_888
objtool_LBB3_868:
        mov r8, qword[rbp - 88]
        inc r8
        jmp objtool_LBB3_863
objtool_LBB3_869:
        lea rax, [archive]
        lea r13, [r14 + rax]
        add r13, 108
        mov r15d, dword[r13 - 12]
        mov r12d, dword[r13 - 8]
        add r15, rbx
        mov r14d, dword[r13 - 4]
        add r14, rbx
        xor ebx, ebx
objtool_LBB3_870:
        cmp ebx, r12d
        jae objtool_LBB3_868
        movzx eax, byte[r13]
        test eax, eax
        je objtool_LBB3_874
        mov edi, ebx
        imul edi, eax
        add rdi, r15
        cmp eax, 20
        jne objtool_LBB3_880
        mov ecx, dword[rdi + 12]
        push -2
        pop rdx
        jmp objtool_LBB3_881
objtool_LBB3_874:
        mov eax, ebx
        inc ebx
        imul rax, rax, 24
        cmp word[r15 + rax + 6], 0
        je objtool_LBB3_870
        movzx ecx, byte[r15 + rax + 4]
        mov edx, ecx
        and edx, 15
        cmp edx, 3
        je objtool_LBB3_870
        cmp edx, 4
        je objtool_LBB3_870
        shr ecx, 4
        cmp ecx, 10
        ja objtool_LBB3_870
        mov edx, 1030
        bt edx, ecx
        jae objtool_LBB3_870
        add rax, r15
        mov eax, dword[rax]
        add rax, r14
        jmp objtool_LBB3_886
objtool_LBB3_880:
        movzx ecx, word[rdi + 12]
        mov edx, 65534
objtool_LBB3_881:
        movzx esi, byte[rax + rdi - 1]
        add ebx, esi
        inc ebx
        add eax, -2
        cmp byte[rdi + rax], 2
        jne objtool_LBB3_870
        cmp ecx, edx
        je objtool_LBB3_870
        test ecx, ecx
        jne objtool_LBB3_885
        cmp dword[rdi + 8], 0
        je objtool_LBB3_870
objtool_LBB3_885:
        mov edx, dword[r14]
        mov rsi, r14
        lea rcx, [rbp - 348]
        call coff_symbol
        test rax, rax
        je objtool_LBB3_888
objtool_LBB3_886:
        cmp byte[rax], 0
        je objtool_LBB3_870
        and dword[rsp], 0
        mov rdi, qword[rbp - 72]
        mov rsi, qword[rbp - 56]
        lea rdx, [rbp - 148]
        lea rcx, [rbp - 200]
        mov r8, qword[rbp - 88]
        mov r9, rax
        call ar_export
        test eax, eax
        jne objtool_LBB3_870
objtool_LBB3_888:
        lea rax, [objtool_L_str_191]
        jmp objtool_LBB3_841
objtool_LBB3_889:
        lea rax, [objtool_L_str_209]
        jmp objtool_LBB3_841
objtool_LBB3_890:
        lea rax, [objtool_L_str_204]
        jmp objtool_LBB3_841
objtool_LBB3_891:
        lea rax, [objtool_L_str_199]
        jmp objtool_LBB3_842
objtool_LBB3_892:
        cmp qword[rbp - 96], 0
        je objtool_LBB3_900
        mov rax, qword[rbp - 96]
        lea ecx, [rax + rax]
        mov eax, dword[rbp - 148]
        lea r14d, [rax + 1]
        jmp objtool_LBB3_901
objtool_LBB3_894:
        lea rax, [objtool_L_str_203]
        jmp objtool_LBB3_841
objtool_LBB3_895:
        inc r15d
        lea rax, [objtool_L_str_185]
        cmp r15d, ecx
        jne objtool_LBB3_842
        mov rax, qword[rbp - 104]
        cmp byte[rax + rbx], 0
        lea rax, [objtool_L_str_185]
        jne objtool_LBB3_842
        jmp objtool_LBB3_831
objtool_LBB3_897:
        lea rax, [objtool_L_str_205]
        jmp objtool_LBB3_841
objtool_LBB3_898:
        lea rax, [objtool_L_str_206]
        jmp objtool_LBB3_841
objtool_LBB3_899:
        lea rax, [objtool_L_str_207]
        jmp objtool_LBB3_841
objtool_LBB3_900:
        mov eax, dword[rbp - 148]
        lea ecx, [rax + 1]
        mov rdx, qword[rbp - 176]
        mov r14d, edx
objtool_LBB3_901:
        imul r14d, ecx
        mov ecx, dword[archive+44]
        mov edi, dword[rbp - 200]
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
        mov dword[rbp - 256], r8d
        add edi, r8d
        mov ecx, 67108864
        mov dword[rbp - 208], edi
        sub ecx, edi
        jb objtool_LBB3_888
        cmp ecx, dword[rbp - 104]
        jb objtool_LBB3_888
        test rsi, rsi
        mov rdi, qword[rbp - 168]
        cmovne rsi, rdi
        mov eax, eax
        mov qword[rbp - 184], rax
        cmp qword[rbp - 96], 0
        cmovne rsi, rdi
        call ar_header
        cmp dword[archive+52], 0
        je objtool_LBB3_905
        mov rdi, qword[rbp - 72]
        mov rsi, qword[rbp - 184]
        mov rdx, qword[rbp - 56]
        call ar_sort
objtool_LBB3_905:
        mov eax, r14d
        mov qword[rbp - 136], rax
        cmp qword[rbp - 96], 0
        je objtool_LBB3_907
        mov edx, dword[archive+64]
        mov r14, qword[rbp - 96]
        lea esi, [r14 + r14]
        mov rax, qword[rbp - 184]
        mov ecx, eax
        mov qword[rbp - 168], rsi
        imul ecx, esi
        mov r15, qword[rbp - 224]
        mov rdi, r15
        mov esi, r14d
        call ar_store
        mov rax, qword[rbp - 136]
        lea rdi, [r15 + rax]
        sub rdi, r14
        mov edx, dword[archive+64]
        mov esi, r14d
        mov rcx, qword[rbp - 240]
        call ar_store
        mov qword[rbp - 192], r14
        jmp objtool_LBB3_910
objtool_LBB3_907:
        cmp dword[rbp - 176], 8
        jne objtool_LBB3_909
        mov rdi, qword[rbp - 168]
        lea rsi, [objtool_L_str_192]
        push 7
        pop rdx
        call memcpy
objtool_LBB3_909:
        xor eax, eax
        mov qword[rbp - 168], rax
        mov rdi, qword[rbp - 224]
        mov rsi, qword[rbp - 176]
        xor edx, edx
        mov rcx, qword[rbp - 184]
        call ar_store
        xor eax, eax
        mov qword[rbp - 192], rax
objtool_LBB3_910:
        mov rax, qword[rbp - 240]
        add eax, ebx
        add eax, 8
        mov dword[rbp - 252], eax
        mov rcx, qword[rbp - 224]
        mov rax, qword[rbp - 192]
        add rax, rcx
        mov qword[rbp - 248], rax
        mov rax, qword[rbp - 176]
        add rax, rcx
        mov qword[rbp - 392], rax
        add qword[rbp - 136], rcx
        xor eax, eax
        mov qword[rbp - 88], rax
        mov eax, dword[archive+64]
        mov dword[rbp - 224], eax
        mov dword[rbp - 144], 0
        xor r12d, r12d
        xor eax, eax
        mov qword[rbp - 120], rax
objtool_LBB3_911:
        cmp qword[rbp - 184], r12
        je objtool_LBB3_916
        mov rax, qword[rbp - 72]
        mov eax, dword[rax + 8*r12 + 4]
        imul rax, rax, 36
        lea rcx, [archive]
        mov r15d, dword[rax + rcx + 84]
        add r15d, dword[rbp - 208]
        cmp qword[rbp - 96], 0
        je objtool_LBB3_914
        mov r14d, dword[rbp - 88]
        add r14, qword[rbp - 248]
        mov rdi, r14
        mov rbx, qword[rbp - 96]
        mov esi, ebx
        mov r13d, dword[rbp - 224]
        mov edx, r13d
        mov rcx, qword[rbp - 120]
        call ar_store
        add r14, qword[rbp - 192]
        mov rdi, r14
        mov esi, ebx
        mov edx, r13d
        jmp objtool_LBB3_915
objtool_LBB3_914:
        mov edi, dword[rbp - 144]
        add rdi, qword[rbp - 392]
        mov rsi, qword[rbp - 176]
        xor edx, edx
objtool_LBB3_915:
        mov ecx, r15d
        call ar_store
        mov rax, qword[rbp - 72]
        mov r15d, dword[rax + 8*r12]
        add r15, qword[rbp - 56]
        mov rdi, r15
        call length
        mov r14d, eax
        lea edx, [r14 + 1]
        mov rbx, qword[rbp - 120]
        mov edi, ebx
        add rdi, qword[rbp - 136]
        mov rsi, r15
        call memcpy
        add ebx, r14d
        inc ebx
        mov qword[rbp - 120], rbx
        inc r12
        mov eax, dword[rbp - 144]
        add eax, dword[rbp - 176]
        mov dword[rbp - 144], eax
        mov rax, qword[rbp - 88]
        add eax, dword[rbp - 168]
        mov qword[rbp - 88], rax
        jmp objtool_LBB3_911
objtool_LBB3_916:
        mov rax, qword[rbp - 136]
        add rax, qword[rbp - 240]
        mov qword[rbp - 136], rax
        mov rcx, qword[rbp - 376]
        add ecx, dword[rbp - 368]
        sub ecx, dword[archive+44]
        xor eax, eax
objtool_LBB3_917:
        cmp rcx, rax
        je objtool_LBB3_919
        mov rdx, qword[rbp - 136]
        mov byte[rdx + rax], 0
        inc rax
        jmp objtool_LBB3_917
objtool_LBB3_919:
        cmp qword[archive+8], 0
        je objtool_LBB3_926
        mov ebx, dword[rbp - 256]
        mov r14, qword[rbp - 384]
        lea rdi, [r14 + rbx]
        lea rsi, [rbp - 336]
        mov edx, dword[rbp - 252]
        call ar_header
        lea rax, [r14 + rbx]
        add rax, 60
        mov ecx, dword[archive+36]
        mov dword[rax], ecx
        mov ecx, dword[archive+36]
        xor edx, edx
        lea rsi, [archive+84]
        xor edi, edi
objtool_LBB3_921:
        cmp rdi, rcx
        jae objtool_LBB3_923
        mov r8d, edx
        and r8d, -4
        mov r9d, dword[rsi]
        add r9d, dword[rbp - 208]
        mov dword[rax + r8 + 4], r9d
        inc rdi
        add rsi, 36
        add rdx, 4
        jmp objtool_LBB3_921
objtool_LBB3_923:
        shl ecx, 2
        mov r12, qword[rbp - 184]
        mov dword[rax + rcx + 4], r12d
        mov ecx, dword[archive+36]
        lea r15d, [4*rcx + 8]
        add r15, rax
        mov rdi, qword[rbp - 72]
        mov esi, r12d
        mov rdx, qword[rbp - 56]
        call ar_sort
        mov ebx, dword[rbp - 360]
        mov qword[rbp - 88], r15
        add rbx, r15
        add r12, r12
        xor r13d, r13d
objtool_LBB3_924:
        cmp r12, r13
        je objtool_LBB3_926
        mov eax, r13d
        and eax, -2
        mov rdx, qword[rbp - 72]
        mov ecx, dword[rdx + 4*r13 + 4]
        inc ecx
        mov rsi, qword[rbp - 88]
        mov word[rsi + rax], cx
        mov r15d, dword[rdx + 4*r13]
        add r15, qword[rbp - 56]
        mov rdi, r15
        call length
        mov r14d, eax
        inc r14d
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r14
        call memcpy
        add rbx, r14
        add r13, 2
        jmp objtool_LBB3_924
objtool_LBB3_926:
        mov eax, dword[rbp - 208]
objtool_LBB3_927:
        mov ecx, 67108864
        mov edx, eax
        sub ecx, eax
        lea rax, [objtool_L_str_191]
        cmp ecx, dword[rbp - 104]
        lea r12, [rules]
        mov rsi, qword[rbp - 160]
        jb objtool_LBB3_842
        mov ebx, edx
        mov eax, edx
        mov rdi, qword[rbp - 112]
        add rdi, rax
        mov rdx, qword[rbp - 128]
        call memcpy
        mov rax, qword[rbp - 104]
        add eax, ebx
        mov dword[used], eax
        xor eax, eax
        jmp objtool_LBB3_842
objtool_LBB3_929:
        mov rax, qword[new_symbols]
        mov qword[rbp - 104], rax
        mov rax, qword[rbp - 96]
        lea ebx, [4*rax + 4]
        mov r14, qword[archive]
        lea rax, [r14 + 4]
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 72]
        lea r15, [4*rax]
        xor r12d, r12d
objtool_LBB3_930:
        cmp r15, r12
        je objtool_LBB3_932
        mov rax, qword[rbp - 120]
        lea rdi, [rax + r12]
        call ar_word
        mov rcx, qword[rbp - 104]
        mov dword[rcx + 2*r12], ebx
        mov dword[rcx + 2*r12 + 4], eax
        mov edi, ebx
        add rdi, r14
        call length
        add ebx, eax
        inc ebx
        add r12, 4
        jmp objtool_LBB3_930
objtool_LBB3_932:
        mov rdx, qword[archive]
        mov rdi, qword[rbp - 104]
        mov rbx, qword[rbp - 96]
        mov esi, ebx
        mov qword[rbp - 120], rdx
        call ar_sort
        mov rax, qword[rbp - 128]
        lea eax, [rax + 2*rbx]
        mov dword[rbp - 128], eax
        mov rax, qword[rbp - 144]
        add rax, r13
        add rax, 8
        mov qword[rbp - 144], rax
        xor eax, eax
        mov qword[rbp - 96], rax
objtool_LBB3_933:
        mov r14d, dword[rbp - 128]
        mov rax, qword[rbp - 96]
        cmp qword[rbp - 72], rax
        je objtool_LBB3_940
        mov rax, qword[rbp - 144]
        mov rcx, qword[rbp - 96]
        movzx ebx, word[rax + 2*rcx]
        mov rax, qword[rbp - 104]
        mov r12d, dword[rax + 8*rcx]
        add r12, qword[rbp - 120]
        mov rdi, r12
        call length
        test ebx, ebx
        je objtool_LBB3_840
        cmp dword[rbp - 88], ebx
        jb objtool_LBB3_840
        mov r15d, eax
        dec ebx
        imul rax, rbx, 36
        lea rcx, [archive]
        mov eax, dword[rax + rcx + 76]
        mov rcx, qword[rbp - 104]
        mov rdx, qword[rbp - 96]
        cmp eax, dword[rcx + 8*rdx + 4]
        jne objtool_LBB3_840
        inc r15d
        mov eax, dword[rbp - 112]
        sub eax, dword[rbp - 128]
        cmp r15d, eax
        ja objtool_LBB3_840
        add r14, r13
        mov rdi, r12
        mov rsi, r14
        call same
        test eax, eax
        je objtool_LBB3_840
        add dword[rbp - 128], r15d
        inc qword[rbp - 96]
        jmp objtool_LBB3_933
objtool_LBB3_940:
        mov eax, dword[rbp - 128]
        cmp dword[rbp - 112], eax
        lea r12, [rules]
        je objtool_LBB3_707
        mov ecx, dword[rbp - 128]
        inc ecx
        lea rax, [objtool_L_str_185]
        cmp ecx, dword[rbp - 112]
        jne objtool_LBB3_842
        xor ecx, ecx
        cmp byte[r13 + r14], 0
        sete cl
        jmp objtool_LBB3_706
objtool_LBB3_943:
        test r12d, r12d
        lea rax, [objtool_L_str_9]
        lea rdi, [objtool_L_str_8]
        cmove rdi, rax
        call print
        test r12d, r12d
        je objtool_LBB3_945
        lea rdi, [objtool_L_str_10]
        call print
objtool_LBB3_945:
        lea rdi, [objtool_L_str_11]
        call print
        test r15d, r15d
        setne al
        and al, r13b
        movzx r13d, al
        jmp objtool_LBB3_500
objtool_LBB3_946:
        mov r13, qword[rbp - 232]
        test r13d, r13d
        jne objtool_LBB3_500
        test byte[quiet_address], 1
        jne objtool_LBB3_500
        lea r15, [addresses]
        mov eax, dword[address_count]
        xor r13d, r13d
        lea rbx, [objtool_L_str_14]
        lea r14, [objtool_L_str_4]
        xor r12d, r12d
objtool_LBB3_949:
        movsxd rcx, eax
        cmp r12, rcx
        jge objtool_LBB3_500
        cmp byte[r15 + 18], 0
        jne objtool_LBB3_952
        mov rdi, rbx
        call print
        mov rdi, qword[r15]
        call print
        mov rdi, r14
        call print
        mov eax, dword[address_count]
objtool_LBB3_952:
        inc r12
        add r15, 24
        jmp objtool_LBB3_949
objtool_LBB3_953:
        lea rdi, [objtool_L_str_12]
        jmp objtool_LBB3_499
objtool_LBB3_954:
        cmp eax, 1
        je objtool_LBB3_961
        test byte[padding], 1
        je objtool_LBB3_961
        cmp eax, 3
        je objtool_LBB3_976
        cmp edx, 1
        jne objtool_LBB3_976
        test byte[editing], 1
        jne objtool_LBB3_976
        cmp dword[dwo], 0
        jne objtool_LBB3_976
        test byte[debug_only], 1
        jne objtool_LBB3_976
objtool_LBB3_961:
        mov eax, dword[stride]
        test eax, eax
        mov ecx, dword[rbp - 216]
        jne objtool_LBB3_972
        test ecx, ecx
        jne objtool_LBB3_972
        cmp dword[rbp - 196], 0
        jne objtool_LBB3_972
objtool_LBB3_964:
        mov eax, dword[file_count]
        test eax, eax
        je objtool_LBB3_483
        cmp eax, 2
        jl objtool_LBB3_968
        test r12d, r12d
        je objtool_LBB3_968
        xor ecx, ecx
        cmp qword[output_path], 0
        jne objtool_LBB3_484
objtool_LBB3_968:
        test r12d, r12d
        je objtool_LBB3_985
        mov eax, dword[rule_count]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        imul rdx, rax, 48
        push 1
        pop rsi
        xor eax, eax
        lea rdi, [rules]
objtool_LBB3_970:
        cmp rdx, rcx
        je objtool_LBB3_977
        cmp dword[rcx + rdi], 4
        cmove eax, esi
        add rcx, 48
        jmp objtool_LBB3_970
objtool_LBB3_972:
        test ecx, ecx
        je objtool_LBB3_975
        sub eax, dword[lane]
        jbe objtool_LBB3_975
        cmp dword[lane_width], eax
        jbe objtool_LBB3_964
objtool_LBB3_975:
        lea rax, [objtool_L_str_136]
        jmp objtool_LBB3_482
objtool_LBB3_976:
        lea rax, [objtool_L_str_135]
        jmp objtool_LBB3_482
objtool_LBB3_977:
        cmp dword[dwo], 0
        jne objtool_LBB3_988
        test byte[debug_only], 1
        jne objtool_LBB3_988
        test byte[debug], 1
        jne objtool_LBB3_988
        test byte[unused], 1
        jne objtool_LBB3_988
        test byte[locals], 1
        jne objtool_LBB3_988
        test byte[temporary], 1
        jne objtool_LBB3_988
        test eax, eax
        jne objtool_LBB3_988
        mov byte[all], 1
        jmp objtool_LBB3_988
objtool_LBB3_985:
        cmp eax, 2
        jne objtool_LBB3_987
        mov dword[file_count], 1
        mov rax, qword[files+8]
        mov qword[output_path], rax
        jmp objtool_LBB3_988
objtool_LBB3_987:
        xor ecx, ecx
        cmp eax, 2
        jg objtool_LBB3_484
objtool_LBB3_988:
        push 1
        pop rax
        mov dword[rbp - 64], eax
        mov cl, 1
        cmp byte[all], 0
        jne objtool_LBB3_990
        test byte[unused], 1
        je objtool_LBB3_991
objtool_LBB3_990:
        mov byte[debug], 1
objtool_LBB3_991:
        mov r13b, 1
        jmp objtool_LBB3_485
objtool_LBB3_992:
        xor ecx, ecx
objtool_LBB3_993:
        mov dword[rbp - 64], 0
        jmp objtool_LBB3_451
objtool_LBB3_994:
        xor ecx, ecx
        mov dword[rbp - 64], eax
        jmp objtool_LBB3_1010
objtool_LBB3_995:
        cmp r15d, 263
        lea rax, [objtool_L_str_122]
        lea rcx, [objtool_L_str_121]
        cmovne rcx, rax
        mov qword[rbp - 232], rcx
objtool_LBB3_996:
        mov rax, qword[rbp - 232]
        jmp objtool_LBB3_1007
objtool_LBB3_997:
        lea rax, [objtool_L_str_143]
        jmp objtool_LBB3_1007
objtool_LBB3_998:
        xor ecx, ecx
        cmp qword[option_error], 0
        jne objtool_LBB3_1009
        lea rax, [objtool_L_str_118]
        jmp objtool_LBB3_1007
objtool_LBB3_1000:
        lea rax, [objtool_L_str_117]
        jmp objtool_LBB3_1007
objtool_LBB3_1001:
        lea rax, [objtool_L_str_119]
        jmp objtool_LBB3_1007
objtool_LBB3_1002:
        cmp r15d, 6
        lea rax, [objtool_L_str_144]
        lea rcx, [objtool_L_str_145]
        cmove rcx, rax
        mov qword[option_error], rcx
        jmp objtool_LBB3_1008
objtool_LBB3_1003:
        lea rax, [objtool_L_str_152]
        jmp objtool_LBB3_1007
objtool_LBB3_1004:
        lea rax, [objtool_L_str_155]
        jmp objtool_LBB3_1007
objtool_LBB3_1005:
        xor ecx, ecx
        cmp qword[option_error], 0
        jne objtool_LBB3_1009
        lea rax, [objtool_L_str_123]
objtool_LBB3_1007:
        mov qword[option_error], rax
objtool_LBB3_1008:
        xor ecx, ecx
objtool_LBB3_1009:
        mov dword[rbp - 64], 0
objtool_LBB3_1010:
        mov r12d, dword[rbp - 44]
        mov r15d, dword[rbp - 80]
        jmp objtool_LBB3_485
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
        push rbx
        push rax
        mov rbx, rdi
        lea rsi, [objtool_L_str_137]
        call same
        test eax, eax
        je objtool_LBB14_3
        push 1
        jmp objtool_LBB14_2
objtool_LBB14_3:
        lea rsi, [objtool_L_str_138]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB14_5
        push 4
        jmp objtool_LBB14_2
objtool_LBB14_5:
        lea rsi, [objtool_L_str_139]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB14_7
        push 5
        jmp objtool_LBB14_2
objtool_LBB14_7:
        lea rsi, [objtool_L_str_140]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB14_9
        push 2
        jmp objtool_LBB14_2
objtool_LBB14_9:
        lea rsi, [objtool_L_str_141]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB14_11
        push 3
objtool_LBB14_2:
        pop rax
objtool_LBB14_12:
        add rsp, 8
        pop rbx
        pop rbp
        ret
objtool_LBB14_11:
        lea rsi, [objtool_L_str_142]
        mov rdi, rbx
        call same
        mov ecx, eax
        xor eax, eax
        cmp ecx, 1
        sbb eax, eax
        or eax, 3
        jmp objtool_LBB14_12
symbol_value:
        mov r8b, byte[rdi]
        lea eax, [r8 - 43]
        and al, -3
        cmp al, 1
        adc rdi, 0
        mov al, byte[rdi]
        cmp al, 48
        jne objtool_LBB15_3
        movzx eax, byte[rdi + 1]
        or eax, 32
        cmp eax, 120
        jne objtool_LBB15_7
        mov al, byte[rdi + 2]
        add rdi, 2
        push 16
        jmp objtool_LBB15_4
objtool_LBB15_3:
        push 10
objtool_LBB15_4:
        pop rcx
        test al, al
        jne objtool_LBB15_8
        xor ecx, ecx
        jmp objtool_LBB15_24
objtool_LBB15_7:
        mov al, 48
        push 8
        pop rcx
objtool_LBB15_8:
        push rbp
        mov rbp, rsp
        mov r10d, ecx
        inc rdi
        xor r9d, r9d
objtool_LBB15_9:
        test al, al
        je objtool_LBB15_20
        lea ecx, [rax - 48]
        cmp cl, 9
        ja objtool_LBB15_12
        movzx ecx, cl
        jmp objtool_LBB15_16
objtool_LBB15_12:
        lea edx, [rax - 97]
        movzx ecx, al
        cmp dl, 5
        ja objtool_LBB15_14
        add ecx, -87
        jmp objtool_LBB15_16
objtool_LBB15_14:
        add al, -65
        cmp al, 5
        ja objtool_LBB15_19
        add ecx, -55
objtool_LBB15_16:
        cmp ecx, r10d
        jae objtool_LBB15_19
        mov r11d, ecx
        mov rax, r11
        not rax
        xor ecx, ecx
        xor edx, edx
        div r10
        cmp r9, rax
        ja objtool_LBB15_23
        imul r9, r10
        add r9, r11
        mov al, byte[rdi]
        inc rdi
        jmp objtool_LBB15_9
objtool_LBB15_19:
        xor ecx, ecx
        jmp objtool_LBB15_23
objtool_LBB15_20:
        cmp r8b, 45
        jne objtool_LBB15_22
        xor ecx, ecx
        mov rax, -9223372036854775808
        cmp r9, rax
        ja objtool_LBB15_23
objtool_LBB15_22:
        mov rax, r9
        neg rax
        cmp r8b, 45
        cmovne rax, r9
        mov qword[rsi], rax
        push 1
        pop rcx
objtool_LBB15_23:
        pop rbp
objtool_LBB15_24:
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
        jne objtool_LBB16_1
        mov eax, r14d
        and eax, -2
        cmp eax, 4
        sete al
        lea ecx, [r14 - 7]
        cmp ecx, 5
        setb r12b
        or r12b, al
        jmp objtool_LBB16_3
objtool_LBB16_1:
        xor r12d, r12d
objtool_LBB16_3:
        mov ebx, dword[rule_count]
        lea rcx, [rules]
        xor eax, eax
        mov qword[rbp - 48], rax
objtool_LBB16_4:
        mov r13, rbx
        dec rbx
        imul rax, r13, 48
        lea r15, [rax + rcx]
        add r15, -48
objtool_LBB16_5:
        test r13d, r13d
        jle objtool_LBB16_20
        dec r13
        cmp dword[r15], r14d
        jne objtool_LBB16_12
        mov rdi, qword[r15 + 8]
        test r12b, r12b
        je objtool_LBB16_14
        cmp byte[rdi], 33
        jne objtool_LBB16_11
        inc rdi
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        je objtool_LBB16_12
        jmp objtool_LBB16_10
objtool_LBB16_14:
        cmp r14d, 3
        ja objtool_LBB16_18
        cmp r14d, 2
        je objtool_LBB16_18
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        je objtool_LBB16_12
        jmp objtool_LBB16_17
objtool_LBB16_11:
        cmp qword[rbp - 48], 0
        jne objtool_LBB16_12
        jmp objtool_LBB16_13
objtool_LBB16_18:
        mov rsi, qword[rbp - 56]
        call same
        test eax, eax
        jne objtool_LBB16_19
objtool_LBB16_12:
        dec rbx
        add r15, -48
        jmp objtool_LBB16_5
objtool_LBB16_13:
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        mov eax, 0
        cmove r15, rax
        mov qword[rbp - 48], r15
        lea rcx, [rules]
        jmp objtool_LBB16_4
objtool_LBB16_17:
        mov qword[rbp - 48], r15
        jmp objtool_LBB16_20
objtool_LBB16_10:
        xor eax, eax
        mov qword[rbp - 48], rax
        jmp objtool_LBB16_20
objtool_LBB16_19:
        imul rax, r13, 48
        lea rcx, [rules]
        add rcx, rax
        mov qword[rbp - 48], rcx
objtool_LBB16_20:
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
        je objtool_LBB17_68
        mov r14, rsi
        cmp byte[rsi], 0
        je objtool_LBB17_68
        mov ebx, edi
        cmp edi, 1
        ja objtool_LBB17_9
        mov eax, dword[rule_count]
        xor r12d, r12d
        test eax, eax
        cmovle eax, r12d
        imul r13, rax, 48
        lea r15, [rules]
objtool_LBB17_4:
        cmp r13, r12
        je objtool_LBB17_9
        mov eax, dword[r12 + r15]
        xor eax, ebx
        cmp eax, 1
        jne objtool_LBB17_7
        mov rsi, qword[r12 + r15 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB17_8
objtool_LBB17_7:
        add r12, 48
        jmp objtool_LBB17_4
objtool_LBB17_9:
        cmp ebx, 11
        ja objtool_LBB17_17
        mov eax, 4016
        bt eax, ebx
        jae objtool_LBB17_17
        mov ecx, dword[rule_count]
        xor r13d, r13d
        test ecx, ecx
        mov eax, 0
        mov qword[rbp - 56], rcx
        cmovg eax, ecx
        imul r15, rax, 48
        lea r12, [rules]
objtool_LBB17_12:
        cmp r15, r13
        je objtool_LBB17_13
        cmp dword[r13 + r12], ebx
        jne objtool_LBB17_16
        mov rsi, qword[r13 + r12 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB17_67
objtool_LBB17_16:
        add r13, 48
        jmp objtool_LBB17_12
objtool_LBB17_13:
        mov rcx, qword[rbp - 56]
objtool_LBB17_18:
        cmp ecx, 128
        mov eax, 0
        je objtool_LBB17_68
        cmp ebx, 6
        jne objtool_LBB17_20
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
objtool_LBB17_8:
        lea rax, [objtool_L_str_163]
        mov qword[option_error], rax
objtool_LBB17_52:
        xor eax, eax
        jmp objtool_LBB17_68
objtool_LBB17_20:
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
        jg objtool_LBB17_22
        cmp r15d, 2
        je objtool_LBB17_22
objtool_LBB17_53:
        cmp r15d, 12
        jne objtool_LBB17_59
        mov eax, dword[rule_count]
        cmp eax, 2
        push 1
        pop rcx
        cmovge ecx, eax
        mov byte[editing], 1
        dec ecx
        imul r15, rcx, 48
        xor r12d, r12d
objtool_LBB17_55:
        cmp r15, r12
        je objtool_LBB17_59
        mov eax, dword[r12 + rdx]
        and eax, -2
        cmp eax, 12
        jne objtool_LBB17_58
        mov rsi, qword[r12 + rdx + 8]
        mov rdi, r14
        call same
        lea rdx, [rules]
        test eax, eax
        jne objtool_LBB17_52
objtool_LBB17_58:
        add r12, 48
        jmp objtool_LBB17_55
objtool_LBB17_17:
        mov ecx, dword[rule_count]
        jmp objtool_LBB17_18
objtool_LBB17_22:
        push 61
        pop rsi
        mov rdi, r14
        call split
        cmp byte[r14], 0
        je objtool_LBB17_52
        mov r12, rax
        test rax, rax
        je objtool_LBB17_52
        cmp byte[r12], 0
        je objtool_LBB17_52
        lea rdx, [rules]
        mov qword[rbp - 72], r13
        mov qword[r13 + rdx + 16], r12
        mov r13, r12
        cmp ebx, 3
        je objtool_LBB17_28
        cmp ebx, 2
        jne objtool_LBB17_70
        push 44
        pop rsi
        mov rdi, r12
        call split
        lea rdx, [rules]
        mov r13, rax
objtool_LBB17_28:
        cmp byte[r12], 0
        mov eax, 0
        je objtool_LBB17_68
        test r13, r13
        je objtool_LBB17_59
        mov dword[rbp - 60], r15d
        mov rax, qword[rbp - 72]
        add rax, rdx
        add rax, 24
        mov qword[rbp - 80], rax
        mov dword[rbp - 44], -1073741824
        xor r12d, r12d
        mov dword[rbp - 56], 0
objtool_LBB17_31:
        mov rdi, r13
        push 44
        pop rsi
        call split
        mov r15, rax
        mov rdi, r13
        lea rsi, [objtool_L_str_164]
        call same
        test eax, eax
        je objtool_LBB17_37
        or r12d, 2
        jmp objtool_LBB17_33
objtool_LBB17_37:
        mov rdi, r13
        lea rsi, [objtool_L_str_165]
        call same
        test eax, eax
        je objtool_LBB17_39
        push 1
        pop rax
        mov dword[rbp - 56], eax
        jmp objtool_LBB17_33
objtool_LBB17_39:
        mov rdi, r13
        lea rsi, [objtool_L_str_166]
        call same
        test eax, eax
        je objtool_LBB17_41
        or r12d, 4
        or dword[rbp - 44], 536870944
        jmp objtool_LBB17_33
objtool_LBB17_41:
        mov rdi, r13
        lea rsi, [objtool_L_str_167]
        call same
        test eax, eax
        je objtool_LBB17_43
        or r12d, 1
        or dword[rbp - 44], 64
        jmp objtool_LBB17_33
objtool_LBB17_43:
        mov rdi, r13
        lea rsi, [objtool_L_str_168]
        call same
        test eax, eax
        je objtool_LBB17_45
        and dword[rbp - 44], 2147483647
        jmp objtool_LBB17_33
objtool_LBB17_45:
        mov rdi, r13
        lea rsi, [objtool_L_str_169]
        call same
        test eax, eax
        je objtool_LBB17_47
        or dword[rbp - 44], 33554496
        jmp objtool_LBB17_33
objtool_LBB17_47:
        mov rdi, r13
        lea rsi, [objtool_L_str_170]
        call same
        test eax, eax
        je objtool_LBB17_49
        or dword[rbp - 44], 268435456
        jmp objtool_LBB17_33
objtool_LBB17_49:
        mov rdi, r13
        lea rsi, [objtool_L_str_171]
        call same
        test eax, eax
        je objtool_LBB17_51
        or dword[rbp - 44], 2048
        jmp objtool_LBB17_33
objtool_LBB17_51:
        mov rdi, r13
        lea rsi, [objtool_L_str_172]
        call same
        test eax, eax
        je objtool_LBB17_52
objtool_LBB17_33:
        mov r13, r15
        test r15, r15
        jne objtool_LBB17_31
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
        jmp objtool_LBB17_35
objtool_LBB17_59:
        cmp ebx, 9
        je objtool_LBB17_65
        cmp ebx, 5
        je objtool_LBB17_63
        test ebx, ebx
        jne objtool_LBB17_64
        mov byte[only], 1
        jmp objtool_LBB17_67
objtool_LBB17_63:
        mov byte[keep], 1
        jmp objtool_LBB17_67
objtool_LBB17_65:
        mov byte[keep_global], 1
        jmp objtool_LBB17_66
objtool_LBB17_64:
        add ebx, -12
        cmp ebx, -5
        jb objtool_LBB17_67
objtool_LBB17_66:
        mov byte[elf_rules], 1
objtool_LBB17_67:
        push 1
        pop rax
objtool_LBB17_68:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB17_70:
        cmp byte[r12], 0
        mov eax, 0
        je objtool_LBB17_68
objtool_LBB17_35:
        cmp ebx, 14
        jne objtool_LBB17_53
        inc dword[dumps]
        jmp objtool_LBB17_67
map_field:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
objtool_LBB18_1:
        mov dl, byte[rcx]
        lea eax, [rdx - 1]
        inc rcx
        cmp al, 32
        jb objtool_LBB18_1
        lea rax, [rcx - 1]
objtool_LBB18_3:
        cmp dl, 33
        jb objtool_LBB18_5
        mov dl, byte[rcx]
        inc rcx
        jmp objtool_LBB18_3
objtool_LBB18_5:
        lea rsi, [rcx - 1]
        test dl, dl
        je objtool_LBB18_6
        mov byte[rsi], 0
        jmp objtool_LBB18_8
objtool_LBB18_6:
        mov rcx, rsi
objtool_LBB18_8:
        mov qword[rdi], rcx
        pop rbp
        ret
rename_pair:
        xor eax, eax
        test rdi, rdi
        je objtool_LBB19_16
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
        je objtool_LBB19_15
        mov r14, rdi
        cmp byte[rdi], 0
        je objtool_LBB19_15
        cmp byte[rbx], 0
        je objtool_LBB19_15
        movsxd rcx, dword[rule_count]
        cmp rcx, 128
        jne objtool_LBB19_5
        lea rcx, [objtool_L_str_152]
        mov qword[option_error], rcx
        jmp objtool_LBB19_15
objtool_LBB19_5:
        xor r13d, r13d
        test ecx, ecx
        mov eax, 0
        mov qword[rbp - 48], rcx
        cmovg eax, ecx
        imul r15, rax, 48
        lea r12, [rules]
objtool_LBB19_6:
        cmp r15, r13
        je objtool_LBB19_13
        cmp dword[r13 + r12], 6
        jne objtool_LBB19_17
        mov rsi, qword[r13 + r12 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB19_9
        mov rsi, qword[r13 + r12 + 16]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB19_11
objtool_LBB19_17:
        add r13, 48
        jmp objtool_LBB19_6
objtool_LBB19_13:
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
        jmp objtool_LBB19_15
objtool_LBB19_9:
        lea rax, [objtool_L_str_153]
        jmp objtool_LBB19_12
objtool_LBB19_11:
        lea rax, [objtool_L_str_154]
objtool_LBB19_12:
        mov qword[option_error], rax
        xor eax, eax
objtool_LBB19_15:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
objtool_LBB19_16:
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
objtool_LBB20_1:
        mov r10b, byte[rsi]
objtool_LBB20_3:
        test r10b, r10b
        je objtool_LBB20_32
        movzx r11d, byte[rdi]
        cmp r11d, 42
        jne objtool_LBB20_5
objtool_LBB20_13:
        movzx r8d, byte[rdi + 1]
        inc rdi
        cmp r8d, 42
        je objtool_LBB20_13
        test r8d, r8d
        je objtool_LBB20_15
        mov r8, rdi
        mov r9, rsi
        jmp objtool_LBB20_3
objtool_LBB20_5:
        test r11d, r11d
        je objtool_LBB20_11
        cmp r11d, 63
        je objtool_LBB20_30
        cmp r11d, 91
        je objtool_LBB20_16
        cmp r11d, 92
        jne objtool_LBB20_10
        mov r11b, byte[rdi + 1]
        inc rdi
objtool_LBB20_10:
        cmp r11b, r10b
        jne objtool_LBB20_11
objtool_LBB20_30:
        inc rdi
        inc rsi
        jmp objtool_LBB20_1
objtool_LBB20_16:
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
objtool_LBB20_17:
        xor r12d, r12d
        cmp r15b, 92
        sete r12b
        mov r14b, byte[rdi + r12]
        test r14b, r14b
        je objtool_LBB20_11
        add rdi, r12
        lea r13, [rdi + 1]
        mov r15b, byte[rdi + 1]
        cmp r15b, 45
        jne objtool_LBB20_19
        movzx r12d, byte[rdi + 2]
        cmp r12d, 93
        je objtool_LBB20_21
        mov r15, rax
        cmp r12d, 92
        jne objtool_LBB20_24
        mov r12b, byte[rdi + 3]
        mov r15, rcx
objtool_LBB20_24:
        test r12b, r12b
        je objtool_LBB20_11
        add rdi, r15
        inc rdi
        mov r15b, byte[rdi]
        jmp objtool_LBB20_26
objtool_LBB20_21:
        mov r15b, 45
objtool_LBB20_19:
        mov rdi, r13
        mov r12d, r14d
objtool_LBB20_26:
        mov r13d, ebx
        cmp r12b, r10b
        jb objtool_LBB20_28
        mov r13d, edx
objtool_LBB20_28:
        cmp r14b, r10b
        cmovbe ebx, r13d
        cmp r15b, 93
        jne objtool_LBB20_17
        cmp ebx, r11d
        jne objtool_LBB20_30
objtool_LBB20_11:
        test r8, r8
        je objtool_LBB20_12
        inc r9
        mov rdi, r8
        mov rsi, r9
        jmp objtool_LBB20_1
objtool_LBB20_32:
        mov cl, byte[rdi]
        inc rdi
        cmp cl, 42
        je objtool_LBB20_32
        xor eax, eax
        test cl, cl
        sete al
        jmp objtool_LBB20_34
objtool_LBB20_15:
        push 1
        pop rax
objtool_LBB20_34:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB20_12:
        xor eax, eax
        jmp objtool_LBB20_34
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
        je objtool_LBB21_1
        call path_hash
        mov ebx, eax
        lea r15, [response_hash]
        lea r12, [response_files]
        xor r14d, r14d
        mov eax, dword[response_count]
objtool_LBB21_3:
        mov r13d, eax
        cmp r14, r13
        jae objtool_LBB21_8
        cmp dword[r15], ebx
        jne objtool_LBB21_7
        mov rdi, qword[r12]
        call distinct
        test eax, eax
        je objtool_LBB21_8
        mov eax, dword[response_count]
objtool_LBB21_7:
        inc r14
        add r15, 4
        add r12, 8
        jmp objtool_LBB21_3
objtool_LBB21_8:
        xor eax, eax
        cmp r14, r13
        setb al
        jmp objtool_LBB21_9
objtool_LBB21_1:
        push 1
        pop rax
objtool_LBB21_9:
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
        je objtool_LBB22_24
        cmp ecx, dword[rule_count]
        jne objtool_LBB22_24
        test byte[extract_symbol], 1
        jne objtool_LBB22_24
        test byte[elf_rules], 1
        jne objtool_LBB22_24
        cmp qword[symbol_prefix], 0
        jne objtool_LBB22_24
        cmp qword[section_prefix], 0
        jne objtool_LBB22_24
        cmp qword[alloc_prefix], 0
        jne objtool_LBB22_24
        test byte[all], 1
        jne objtool_LBB22_24
        test byte[debug], 1
        jne objtool_LBB22_24
        test byte[unused], 1
        jne objtool_LBB22_24
        test byte[locals], 1
        jne objtool_LBB22_24
        test byte[temporary], 1
        jne objtool_LBB22_24
        cmp dword[dwo], 0
        jne objtool_LBB22_24
        test byte[debug_only], 1
        jne objtool_LBB22_24
        cmp dword[debug_mode], 0
        jne objtool_LBB22_24
        cmp dword[reverse_group], 0
        jne objtool_LBB22_24
        cmp dword[stride], 0
        jne objtool_LBB22_24
        test byte[padding], 1
        jne objtool_LBB22_24
        cmp dword[address_count], 0
        jne objtool_LBB22_24
        cmp byte[section_adjust+8], 0
        jne objtool_LBB22_24
        cmp byte[start_set], 1
        je objtool_LBB22_24
        cmp byte[start_adjust+8], 0
        jne objtool_LBB22_24
        mov ecx, dword[output_format]
        cmp ecx, 1
        je objtool_LBB22_24
        xor eax, eax
        cmp ecx, 3
        setne al
objtool_LBB22_24:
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
        jne objtool_LBB23_4
        test byte[rbp - 80], 16
        jne objtool_LBB23_4
        mov r12, qword[rbp - 48]
        mov ecx, r15d
        cmp r12, rcx
        ja objtool_LBB23_4
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r12
        call load_bounded
        cmp rax, r12
        push -1
        pop rax
        cmove rax, r12
objtool_LBB23_4:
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
objtool_LBB24_1:
        cmp rcx, rax
        je objtool_LBB24_3
        and word[rax + rdx + 44], 0
        add rax, 48
        jmp objtool_LBB24_1
objtool_LBB24_3:
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        je objtool_LBB24_7
        lea rax, [objtool_L_str_212]
        mov qword[rbp - 80], rax
        cmp byte[debug_only], 0
        jne objtool_LBB24_13
        test byte[editing], 1
        jne objtool_LBB24_13
        cmp dword[dwo], 0
        jne objtool_LBB24_13
objtool_LBB24_7:
        and dword[sec_count], 0
        and dword[shstrings], 0
        and dword[shndx], 0
        and dword[strtab], 0
        and dword[symtab], 0
        and dword[symcount], 0
        and dword[used], 0
        mov edi, dword[hex_input]
        test edi, edi
        je objtool_LBB24_14
        mov rbx, qword[new_symbols]
        xor eax, eax
        mov qword[rbp - 80], rax
        cmp dword[hex_output], 0
        je objtool_LBB24_16
        mov edi, dword[input_size]
        shr edi, 1
        inc edi
        call workspace
        mov r8, rax
        cmp dword[hex_output], 0
        je objtool_LBB24_17
        test r8, r8
        jne objtool_LBB24_17
objtool_LBB24_11:
        lea rax, [objtool_L_str_213]
objtool_LBB24_12:
        mov qword[rbp - 80], rax
objtool_LBB24_13:
        mov rax, qword[rbp - 80]
        add rsp, 520
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB24_14:
        mov r13d, dword[input_size]
        cmp r13, 4
        jae objtool_LBB24_108
        xor eax, eax
        jmp objtool_LBB24_109
objtool_LBB24_16:
        xor r8d, r8d
        jmp objtool_LBB24_18
objtool_LBB24_17:
        mov edi, dword[hex_input]
objtool_LBB24_18:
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
        mov dword[rbp - 104], edx
        mov al, byte[section_adjust+8]
        mov byte[rbp - 232], al
        push 5
        pop r15
        xor edx, edx
        xor eax, eax
        mov qword[rbp - 200], rax
        xor eax, eax
        mov qword[rbp - 216], rax
        xor eax, eax
        mov qword[rbp - 224], rax
        mov qword[rbp - 168], rcx
        mov qword[rbp - 72], rbx
        mov dword[rbp - 112], edi
        mov qword[rbp - 248], r8
        mov dword[rbp - 128], r9d
objtool_LBB24_19:
        cmp edx, 2
        je objtool_LBB24_13
        mov dword[rbp - 136], edx
        xor eax, eax
        mov ecx, dword[input_size]
        mov dword[rbp - 64], ecx
        mov dword[rbp - 240], 0
        xor r11d, r11d
        mov dword[rbp - 160], 0
        mov dword[rbp - 144], 0
        mov dword[rbp - 96], 0
        xor ecx, ecx
        mov qword[rbp - 176], rcx
        xor ecx, ecx
        mov qword[rbp - 192], rcx
        xor ecx, ecx
        mov qword[rbp - 184], rcx
objtool_LBB24_21:
        cmp r11d, dword[rbp - 64]
        jae objtool_LBB24_96
        mov ecx, r11d
        mov rdx, qword[source_bytes]
        mov r11d, r11d
        mov qword[rbp - 88], rdx
        movzx edx, byte[rdx + r11]
        inc r11
        cmp edx, 10
        je objtool_LBB24_21
        cmp edx, 13
        je objtool_LBB24_21
        test eax, eax
        jne objtool_LBB24_11
        cmp r9d, edx
        jne objtool_LBB24_11
        xor r10d, r10d
        cmp edi, 5
        jne objtool_LBB24_31
        cmp r11d, dword[rbp - 64]
        jae objtool_LBB24_11
        mov rax, qword[rbp - 88]
        movzx eax, byte[rax + r11]
        add eax, -48
        cmp eax, 9
        ja objtool_LBB24_11
        cmp eax, 4
        je objtool_LBB24_11
        mov qword[rbp - 120], rax
        add ecx, 2
        push 1
        pop rdi
        mov r11d, ecx
        jmp objtool_LBB24_32
objtool_LBB24_31:
        mov edi, r15d
        xor eax, eax
        mov qword[rbp - 120], rax
objtool_LBB24_32:
        xor r12d, r12d
objtool_LBB24_33:
        mov edx, edi
        mov eax, r11d
        cmp r12, rdx
        jae objtool_LBB24_38
        lea r13d, [r11 + 2]
        cmp r13d, dword[rbp - 64]
        ja objtool_LBB24_11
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
        js objtool_LBB24_11
        test eax, eax
        js objtool_LBB24_11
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
        jmp objtool_LBB24_33
objtool_LBB24_38:
        movzx edx, r10b
        cmp edx, dword[rbp - 104]
        jne objtool_LBB24_11
        cmp r11d, dword[rbp - 64]
        jae objtool_LBB24_42
        mov rdx, qword[rbp - 88]
        movzx eax, byte[rdx + rax]
        cmp eax, 13
        je objtool_LBB24_42
        cmp eax, 10
        jne objtool_LBB24_11
objtool_LBB24_42:
        movzx r12d, cl
        cmp dword[rbp - 112], 5
        jne objtool_LBB24_47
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
        jae objtool_LBB24_11
        mov esi, ecx
        xor eax, eax
        xor r14d, r14d
objtool_LBB24_45:
        cmp rsi, rax
        je objtool_LBB24_52
        shl r14, 8
        movzx edx, byte[rbp + rax - 559]
        or r14, rdx
        inc rax
        jmp objtool_LBB24_45
objtool_LBB24_47:
        movzx eax, word[rbp - 559]
        rol ax, 8
        movzx edx, ax
        mov al, byte[rbp - 557]
        test al, al
        je objtool_LBB24_57
        test edx, edx
        jne objtool_LBB24_11
        cmp al, 1
        jne objtool_LBB24_63
        test cl, cl
        jne objtool_LBB24_63
        push 1
        pop rax
        jmp objtool_LBB24_95
objtool_LBB24_52:
        mov rdx, qword[rbp - 120]
        test edx, edx
        je objtool_LBB24_59
        mov eax, ecx
        not eax
        add r12d, eax
        lea eax, [rdx - 5]
        cmp eax, 1
        ja objtool_LBB24_66
        test r12d, r12d
        jne objtool_LBB24_11
        cmp dword[rbp - 96], 0
        jne objtool_LBB24_11
        xor eax, eax
        mov ecx, dword[rbp - 144]
        push 1
        pop rdx
        mov dword[rbp - 96], edx
        cmp r14, rcx
        je objtool_LBB24_95
        jmp objtool_LBB24_11
objtool_LBB24_57:
        lea eax, [rdx + r12]
        cmp eax, 65536
        ja objtool_LBB24_11
        mov rax, qword[rbp - 192]
        mov rcx, qword[rbp - 184]
        add rax, rcx
        mov r14d, edx
        add r14, rax
        lea rax, [r12 + r14]
        lea rsi, [rbp - 556]
        mov rcx, 4294967296
        cmp rax, rcx
        jbe objtool_LBB24_75
        jmp objtool_LBB24_11
objtool_LBB24_59:
        cmp dword[rbp - 160], 0
        jne objtool_LBB24_11
        cmp dword[rbp - 144], 0
        jne objtool_LBB24_11
        cmp dword[rbp - 96], 0
        jne objtool_LBB24_11
        xor eax, eax
        push 1
        pop rcx
        mov dword[rbp - 160], ecx
        mov dword[rbp - 144], 0
        mov dword[rbp - 96], 0
        test r14, r14
        je objtool_LBB24_95
        jmp objtool_LBB24_11
objtool_LBB24_63:
        lea edx, [rax - 2]
        test dl, -3
        jne objtool_LBB24_68
        cmp cl, 2
        jne objtool_LBB24_68
        movzx ecx, word[rbp - 556]
        rol cx, 8
        movzx ecx, cx
        mov edx, ecx
        shl edx, 4
        shl ecx, 16
        cmp al, 2
        mov rax, qword[rbp - 192]
        cmovne rax, rcx
        mov qword[rbp - 192], rax
        mov rax, qword[rbp - 184]
        cmove rax, rdx
        mov qword[rbp - 184], rax
        jmp objtool_LBB24_94
objtool_LBB24_66:
        cmp edx, 7
        jb objtool_LBB24_72
        push 1
        pop rax
        mov qword[rbp - 176], r14
        test r12d, r12d
        je objtool_LBB24_95
        jmp objtool_LBB24_11
objtool_LBB24_68:
        lea edx, [rax - 3]
        test dl, -3
        jne objtool_LBB24_11
        cmp cl, 4
        jne objtool_LBB24_11
        cmp dword[rbp - 240], 0
        jne objtool_LBB24_11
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
        mov qword[rbp - 176], rcx
        xor eax, eax
        push 1
        pop rcx
        mov dword[rbp - 240], ecx
        jmp objtool_LBB24_95
objtool_LBB24_72:
        cmp dword[rbp - 96], 0
        jne objtool_LBB24_11
        mov eax, r12d
        add rax, r14
        shl ecx, 3
        push 1
        pop rdx
        shl rdx, cl
        cmp rax, rdx
        ja objtool_LBB24_11
        lea rax, [rbp - 559]
        add rsi, rax
        inc dword[rbp - 144]
        mov dword[rbp - 96], 0
objtool_LBB24_75:
        test r12d, r12d
        je objtool_LBB24_11
        mov rax, qword[section_adjust]
        cmp byte[rbp - 232], 45
        jne objtool_LBB24_78
        sub r14, rax
        jae objtool_LBB24_79
        jmp objtool_LBB24_11
objtool_LBB24_78:
        add r14, rax
        jb objtool_LBB24_11
objtool_LBB24_79:
        mov edx, r12d
        mov rax, 4294967296
        sub rax, rdx
        cmp r14, rax
        ja objtool_LBB24_11
        cmp dword[hex_output], 0
        mov r15, r11
        je objtool_LBB24_85
        mov rax, qword[rbp - 200]
        lea ebx, [r12 + rax]
        mov eax, dword[rbp - 64]
        shr eax, 1
        cmp ebx, eax
        ja objtool_LBB24_11
        mov r13d, dword[rbp - 200]
        add r13, qword[rbp - 248]
        mov rdi, r13
        call memcpy
        mov r11, r15
        mov eax, dword[input_size]
        mov dword[rbp - 64], eax
        cmp dword[rbp - 216], 0
        je objtool_LBB24_91
        mov rdi, qword[rbp - 216]
        lea eax, [rdi - 1]
        shl rax, 4
        mov rsi, qword[rbp - 72]
        mov edx, dword[rsi + rax]
        mov ecx, dword[rsi + rax + 4]
        add rdx, rcx
        cmp rdx, r14
        jne objtool_LBB24_90
        add rax, rsi
        add rax, 4
        add ecx, r12d
        mov dword[rax], ecx
        jmp objtool_LBB24_92
objtool_LBB24_85:
        cmp dword[rbp - 136], 0
        je objtool_LBB24_93
        sub r14d, dword[rbp - 168]
        mov rax, qword[result_bytes]
        xor edi, edi
objtool_LBB24_87:
        cmp rdx, rdi
        je objtool_LBB24_94
        lea r8, [r14 + rdi]
        mov ecx, r8d
        and cl, 7
        push 1
        pop r9
        shl r9d, cl
        mov ecx, r8d
        shr ecx, 3
        mov r10, qword[rbp - 72]
        movzx r10d, byte[r10 + rcx]
        mov r11d, r8d
        and r11d, 7
        bt r10d, r11d
        jb objtool_LBB24_11
        mov r11, r15
        or r9b, r10b
        mov r10, qword[rbp - 72]
        mov byte[r10 + rcx], r9b
        mov cl, byte[rsi + rdi]
        mov r8d, r8d
        mov byte[rax + r8], cl
        inc rdi
        jmp objtool_LBB24_87
objtool_LBB24_90:
        cmp edi, 4194303
        ja objtool_LBB24_11
objtool_LBB24_91:
        mov rcx, qword[rbp - 216]
        mov eax, ecx
        inc ecx
        mov qword[rbp - 216], rcx
        shl rax, 4
        mov rcx, qword[rbp - 72]
        mov dword[rcx + rax], r14d
        mov dword[rcx + rax + 4], r12d
        mov qword[rcx + rax + 8], r13
objtool_LBB24_92:
        xor eax, eax
        mov ecx, ebx
        mov qword[rbp - 200], rcx
        jmp objtool_LBB24_95
objtool_LBB24_93:
        mov rax, qword[rbp - 168]
        cmp rax, r14
        cmovae rax, r14
        mov qword[rbp - 168], rax
        add rdx, r14
        mov rax, qword[rbp - 224]
        cmp rax, rdx
        cmovbe rax, rdx
        mov qword[rbp - 224], rax
objtool_LBB24_94:
        xor eax, eax
objtool_LBB24_95:
        mov rbx, qword[rbp - 72]
        mov edi, dword[rbp - 112]
        mov r9d, dword[rbp - 128]
        push 5
        pop r15
        jmp objtool_LBB24_21
objtool_LBB24_96:
        test eax, eax
        je objtool_LBB24_11
        cmp dword[hex_output], 0
        jne objtool_LBB24_177
        mov edx, dword[rbp - 136]
        test edx, edx
        je objtool_LBB24_100
objtool_LBB24_99:
        inc edx
        jmp objtool_LBB24_19
objtool_LBB24_100:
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
        ja objtool_LBB24_11
        mov rax, qword[rbp - 224]
        sub rax, qword[rbp - 168]
        cmp rax, 67108864
        ja objtool_LBB24_11
        mov dword[used], eax
        mov rcx, qword[result_bytes]
        mov dl, byte[gap_byte]
        xor esi, esi
objtool_LBB24_103:
        cmp rax, rsi
        je objtool_LBB24_105
        mov byte[rcx + rsi], dl
        inc rsi
        jmp objtool_LBB24_103
objtool_LBB24_105:
        add rax, 7
        shr rax, 3
        xor ecx, ecx
        mov edx, dword[rbp - 136]
objtool_LBB24_106:
        cmp rax, rcx
        je objtool_LBB24_99
        mov byte[rbx + rcx], 0
        inc rcx
        jmp objtool_LBB24_106
objtool_LBB24_108:
        mov rax, qword[source_bytes]
        cmp dword[rax], 1179403647
        sete al
objtool_LBB24_109:
        mov ecx, dword[input_format]
        mov r15, 8589934592
        mov r14, 12884901888
        push -1
        pop rbx
        cmp ecx, 2
        je objtool_LBB24_122
        cmp ecx, 1
        jne objtool_LBB24_121
        xor eax, eax
        lea rcx, [hdr]
objtool_LBB24_112:
        cmp rax, 64
        je objtool_LBB24_114
        mov byte[rax + rcx], 0
        inc rax
        jmp objtool_LBB24_112
objtool_LBB24_114:
        lea rdi, [hdr]
        lea rsi, [objtool_L_str_234]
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
        je objtool_LBB24_155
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
        mov qword[rbp - 64], rdx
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
        lea rcx, [objtool_L_str_235]
        mov qword[rax + 8], rcx
        lea rcx, [objtool_L_str_236]
        mov qword[rax + 16], rcx
        lea rcx, [objtool_L_str_237]
        mov qword[rax + 24], rcx
        lea rcx, [objtool_L_str_238]
        mov qword[rax + 32], rcx
        mov rax, qword[source_bytes]
        mov rcx, qword[payload]
        mov qword[rcx + 8], rax
        lea rax, [resource_sym]
        mov qword[rcx + 16], rax
        lea rax, [objtool_L_str_239]
        mov qword[resource_name], rax
        xor r12d, r12d
        push 95
        pop r13
objtool_LBB24_116:
        cmp r12, 3
        je objtool_LBB24_343
        imul rbx, r12, 4120
        lea r14, [resource_keys]
        lea rdi, [r14 + rbx]
        mov qword[rbp - 56], rdi
        lea rsi, [objtool_L_str_240]
        push 8
        pop rdx
        call memcpy
        add r14, rbx
        add r14, 8
        mov rax, qword[rbp - 48]
objtool_LBB24_118:
        mov cl, byte[rax]
        test cl, cl
        je objtool_LBB24_120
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
        jmp objtool_LBB24_118
objtool_LBB24_120:
        cmp r12, 1
        lea rbx, [objtool_L_str_243]
        lea rax, [objtool_L_str_242]
        cmove rbx, rax
        test r12, r12
        lea rax, [objtool_L_str_241]
        cmove rbx, rax
        mov r15, qword[rbp - 64]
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
        jmp objtool_LBB24_116
objtool_LBB24_121:
        test ecx, ecx
        sete cl
        and cl, al
        cmp cl, 1
        jne objtool_LBB24_144
objtool_LBB24_122:
        lea rax, [objtool_L_str_215]
        mov qword[rbp - 80], rax
        cmp r13d, 64
        jb objtool_LBB24_13
        mov qword[rbp - 88], rbx
        mov r12, qword[source_bytes]
        lea r14, [hdr]
        push 64
        pop rdx
        mov rdi, r14
        mov rsi, r12
        call memcpy
        lea rsi, [objtool_L_str_234]
        mov rdi, r14
        call starts
        test eax, eax
        je objtool_LBB24_13
        cmp word[hdr+18], 62
        jne objtool_LBB24_13
        cmp dword[hdr+20], 1
        jne objtool_LBB24_13
        cmp word[hdr+52], 64
        jne objtool_LBB24_13
        cmp word[hdr+58], 64
        jne objtool_LBB24_13
        movzx ebx, word[hdr+60]
        cmp bx, -257
        ja objtool_LBB24_13
        mov r14, qword[hdr+40]
        cmp r14, 64
        jb objtool_LBB24_13
        mov eax, r14d
        and eax, 7
        jne objtool_LBB24_13
        sub r13, r14
        jb objtool_LBB24_13
        cmp r13, 64
        jb objtool_LBB24_13
        movzx esi, word[hdr+16]
        mov r15b, byte[extract_symbol]
        cmp si, 1
        je objtool_LBB24_137
        test r15b, 1
        jne objtool_LBB24_137
        mov qword[rbp - 56], rsi
        call dump_only
        mov rsi, qword[rbp - 56]
        test eax, eax
        sete al
        cmp dword[output_format], 1
        setne cl
        lea edx, [rsi - 4]
        cmp dx, -2
        jb objtool_LBB24_13
        and al, cl
        jne objtool_LBB24_13
objtool_LBB24_137:
        cmp si, 1
        sete al
        not r15b
        or r15b, al
        test r15b, 1
        jne objtool_LBB24_141
        cmp si, 2
        jne objtool_LBB24_13
        cmp dword[address_count], 0
        jne objtool_LBB24_13
        cmp byte[section_adjust+8], 0
        jne objtool_LBB24_13
objtool_LBB24_141:
        add r12, r14
        lea r14, [rbp - 560]
        push 64
        pop rdx
        mov rdi, r14
        mov rsi, r12
        call memcpy
        cmp dword[r14 + 4], 0
        jne objtool_LBB24_13
        movzx eax, bx
        mov dword[sec_count], eax
        mov rcx, qword[rbp - 528]
        test eax, eax
        je objtool_LBB24_178
        test rcx, rcx
        jne objtool_LBB24_13
        jmp objtool_LBB24_180
objtool_LBB24_144:
        mov qword[rbp - 88], rbx
        xor r14d, r14d
        mov ebx, 0
        cmp r13d, 64
        jb objtool_LBB24_146
        mov rax, qword[source_bytes]
        cmp word[rax], 23117
        sete bl
objtool_LBB24_146:
        call big_object
        mov r12d, eax
        test bl, bl
        je objtool_LBB24_151
        mov rax, qword[source_bytes]
        mov r14d, dword[rax + 60]
        lea rcx, [objtool_L_str_216]
        mov qword[rbp - 80], rcx
        cmp r13d, r14d
        jb objtool_LBB24_13
        mov rcx, r13
        sub rcx, r14
        cmp rcx, 24
        jb objtool_LBB24_13
        cmp dword[rax + r14], 17744
        jne objtool_LBB24_13
        add r14d, 4
objtool_LBB24_151:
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
        lea rax, [objtool_L_str_216]
        mov qword[rbp - 80], rax
        cmp r13d, r14d
        jb objtool_LBB24_13
        mov r9d, r14d
        mov rax, r13
        sub rax, r9
        cmp rax, rcx
        jb objtool_LBB24_13
        mov rax, qword[source_bytes]
        lea r15, [rax + r9]
        add rax, r9
        add rax, 6
        test r12d, r12d
        cmove rax, r15
        movzx r14d, word[rax]
        je objtool_LBB24_156
        mov r10d, dword[r15 + 44]
        xor eax, eax
        jmp objtool_LBB24_157
objtool_LBB24_155:
        lea rax, [objtool_L_str_214]
        jmp objtool_LBB24_12
objtool_LBB24_156:
        movzx r10d, word[r15 + 2]
        movzx eax, word[r15 + 16]
objtool_LBB24_157:
        cmp r14w, -31132
        setne dl
        cmp r14w, 332
        setne sil
        test dl, sil
        jne objtool_LBB24_13
        test r10d, r10d
        je objtool_LBB24_13
        test r12d, r12d
        je objtool_LBB24_163
        xor edx, edx
        lea rsi, [coff_read.uuid]
objtool_LBB24_161:
        cmp rdx, 16
        je objtool_LBB24_173
        mov dil, byte[r15 + rdx + 12]
        lea r8, [rdx + 1]
        cmp dil, byte[rdx + rsi]
        mov rdx, r8
        je objtool_LBB24_161
        jmp objtool_LBB24_13
objtool_LBB24_163:
        cmp r10d, 65280
        setb dl
        or dl, bl
        cmp dl, 1
        jne objtool_LBB24_13
objtool_LBB24_164:
        add r9d, ecx
        add r9d, eax
        cmp r13d, r9d
        jb objtool_LBB24_13
        mov ecx, r10d
        imul rcx, rcx, 40
        sub r13, r9
        cmp r13, rcx
        jb objtool_LBB24_13
        test bl, bl
        mov qword[rbp - 64], r10
        je objtool_LBB24_200
        cmp eax, 2
        jb objtool_LBB24_13
        xor ecx, ecx
        cmp r14w, -31132
        sete cl
        movzx edx, word[r15 + 20]
        shl ecx, 8
        add ecx, 267
        cmp ecx, edx
        jne objtool_LBB24_13
        mov qword[rbp - 56], r9
        cmp byte[padding], 0
        je objtool_LBB24_333
objtool_LBB24_170:
        cmp eax, 32
        jb objtool_LBB24_13
        mov eax, dword[r15 + 48]
        mov qword[rbp - 72], rax
        cmp r14w, -31132
        jne objtool_LBB24_337
        mov rcx, qword[rbp - 72]
        shl rcx, 32
        mov eax, dword[r15 + 44]
        or rcx, rax
        mov qword[rbp - 72], rcx
        jmp objtool_LBB24_337
objtool_LBB24_173:
        cmp dword[r15 + 28], 0
        jne objtool_LBB24_13
        cmp dword[r15 + 32], 0
        jne objtool_LBB24_13
        cmp dword[r15 + 36], 0
        jne objtool_LBB24_13
        cmp dword[r15 + 40], 0
        jne objtool_LBB24_13
        jmp objtool_LBB24_164
objtool_LBB24_177:
        xor eax, eax
        mov qword[rbp - 80], rax
        mov rdi, qword[rbp - 216]
        mov rsi, qword[rbp - 176]
        xor edx, edx
        call firmware_write
        test eax, eax
        jne objtool_LBB24_13
        jmp objtool_LBB24_11
objtool_LBB24_178:
        lea rax, [rcx - 1048577]
        cmp rax, -983297
        jb objtool_LBB24_13
        mov dword[sec_count], ecx
        mov eax, ecx
objtool_LBB24_180:
        movzx ecx, word[hdr+62]
        mov dword[shstrings], ecx
        cmp ecx, 65535
        je objtool_LBB24_183
        cmp cx, -257
        ja objtool_LBB24_13
        cmp dword[rbp - 520], 0
        je objtool_LBB24_185
        jmp objtool_LBB24_13
objtool_LBB24_183:
        mov ecx, dword[rbp - 520]
        cmp ecx, 65280
        jb objtool_LBB24_13
        mov dword[shstrings], ecx
objtool_LBB24_185:
        cmp ecx, eax
        jae objtool_LBB24_13
        cmp eax, 2
        jb objtool_LBB24_13
        test ecx, ecx
        je objtool_LBB24_13
        mov eax, eax
        shl rax, 6
        cmp r13, rax
        jb objtool_LBB24_13
        call section_tables
        test eax, eax
        je objtool_LBB24_13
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
objtool_LBB24_191:
        cmp rcx, rbx
        jae objtool_LBB24_247
        cmp dword[r12 - 8], ebx
        jae objtool_LBB24_13
        mov rdx, qword[r12]
        lea rsi, [rdx - 1]
        test rdx, rsi
        jne objtool_LBB24_13
        cmp dword[r12 - 44], 8
        jne objtool_LBB24_196
        xor edx, edx
        jmp objtool_LBB24_199
objtool_LBB24_196:
        mov rdx, qword[r12 - 24]
        mov rsi, rax
        sub rsi, rdx
        jb objtool_LBB24_13
        cmp rsi, qword[r12 - 16]
        jb objtool_LBB24_13
        add rdx, r14
objtool_LBB24_199:
        mov rsi, qword[rbp - 56]
        mov qword[rsi + 8*rcx], rdx
        inc rcx
        add r12, 64
        jmp objtool_LBB24_191
objtool_LBB24_200:
        mov qword[rbp - 56], r9
        xor eax, eax
        mov qword[rbp - 72], rax
objtool_LBB24_201:
        lea r13d, [r10 + 1]
        mov dword[original_count], r13d
        imul edi, r13d, 101
        call section_workspace
        test eax, eax
        je objtool_LBB24_13
        mov rcx, qword[sections]
        mov eax, r13d
        mov rdx, rax
        shl rdx, 6
        mov qword[rbp - 184], rcx
        add rdx, rcx
        mov qword[names], rdx
        mov qword[rbp - 112], rdx
        lea rcx, [rdx + 8*rax]
        mov qword[payload], rcx
        mov qword[rbp - 168], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_original], rcx
        mov qword[rbp - 192], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_index], rcx
        lea rdx, [rcx + 4*rax]
        mov qword[rbp - 160], rdx
        mov qword[coff_names], rdx
        shl rax, 2
        xor edx, edx
        mov r8, qword[rbp - 56]
        mov r9, qword[rbp - 64]
objtool_LBB24_203:
        cmp rax, rdx
        je objtool_LBB24_205
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB24_203
objtool_LBB24_205:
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
        jne objtool_LBB24_208
        mov eax, dword[r15 + 36]
        test rax, rax
        je objtool_LBB24_208
        add rax, qword[rbp - 72]
        mov qword[hdr+24], rax
        jb objtool_LBB24_13
objtool_LBB24_208:
        lea rax, [r15 + 48]
        add r15, 8
        test r12d, r12d
        cmovne r15, rax
        mov eax, r8d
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
        mov qword[rbp - 280], rdi
        cmp rdi, 4
        setae dil
        and dil, al
        mov byte[rbp - 232], dil
        mov qword[rbp - 200], rcx
        add rsi, rcx
        mov qword[rbp - 176], rsi
        cmp qword[alloc_prefix], 0
        setne al
        cmp dword[output_format], 1
        setne cl
        and cl, al
        mov byte[rbp - 216], cl
        mov rcx, 4294967296
        dec rcx
        cmp r14w, -31132
        push -1
        pop rax
        cmove rcx, rax
        sub rcx, qword[rbp - 72]
        mov qword[rbp - 240], rcx
        push 1
        pop r10
        xor r15d, r15d
        mov qword[rbp - 56], r8
        mov qword[rbp - 224], rdx
objtool_LBB24_209:
        cmp r10d, r9d
        ja objtool_LBB24_338
        imul r12d, r10d, 40
        add r12d, -40
        mov r9d, dword[r8 + r12 + 16]
        mov ecx, dword[r8 + r12 + 20]
        mov edi, dword[r8 + r12 + 36]
        test rcx, rcx
        je objtool_LBB24_215
        cmp edx, ecx
        jb objtool_LBB24_13
        mov rax, rdx
        sub rax, rcx
        cmp rax, r9
        jb objtool_LBB24_13
        test r9d, r9d
        je objtool_LBB24_215
        cmp ecx, dword[rbp - 248]
        jb objtool_LBB24_13
objtool_LBB24_215:
        test r9d, r9d
        je objtool_LBB24_218
        test ecx, ecx
        jne objtool_LBB24_218
        mov eax, edi
        and eax, 128
        je objtool_LBB24_13
objtool_LBB24_218:
        add r12, r8
        test bl, bl
        mov qword[rbp - 120], r15
        mov qword[rbp - 136], rcx
        mov dword[rbp - 104], edi
        je objtool_LBB24_220
        mov eax, dword[r12 + 8]
        cmp eax, r9d
        mov ecx, r9d
        cmovb ecx, eax
        test eax, eax
        cmove ecx, r9d
        mov eax, ecx
        mov qword[rbp - 128], rax
        jmp objtool_LBB24_221
objtool_LBB24_220:
        mov qword[rbp - 128], r9
objtool_LBB24_221:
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
        mov rax, qword[rbp - 112]
        mov qword[rax + 8*r10], r14
        mov qword[rbp - 96], r12
        cmp byte[r12], 47
        mov r8, qword[rbp - 56]
        mov r15, qword[rbp - 120]
        mov r13d, dword[rbp - 104]
        jne objtool_LBB24_233
        mov ecx, r15d
        add rcx, r8
        xor eax, eax
        push 1
        pop rdx
        mov r9, qword[rbp - 176]
objtool_LBB24_223:
        cmp rdx, 8
        je objtool_LBB24_227
        movzx esi, byte[rcx + rdx]
        test esi, esi
        je objtool_LBB24_227
        lea edi, [rsi - 58]
        cmp dil, -10
        jb objtool_LBB24_13
        imul eax, eax, 10
        add eax, esi
        add eax, -48
        inc rdx
        jmp objtool_LBB24_223
objtool_LBB24_227:
        cmp byte[rbp - 232], 0
        je objtool_LBB24_13
        cmp eax, 4
        jb objtool_LBB24_13
        mov ecx, dword[r9]
        cmp eax, ecx
        jae objtool_LBB24_13
        cmp qword[rbp - 280], rcx
        jb objtool_LBB24_13
        cmp byte[r9 + rcx - 1], 0
        jne objtool_LBB24_13
        mov r14d, eax
        add r14, r9
        mov rax, qword[rbp - 112]
        mov qword[rax + 8*r10], r14
objtool_LBB24_233:
        mov rax, qword[rbp - 192]
        mov qword[rax + 8*r10], r14
        test r13b, 96
        setne r14b
        test r13w, 2560
        sete al
        cmp byte[rbp - 216], 0
        je objtool_LBB24_241
        mov rax, qword[rbp - 112]
        mov r12, qword[rax + 8*r10]
        mov rdi, r12
        lea rsi, [objtool_L_str_248]
        call starts
        mov r14b, 1
        mov cl, 1
        test eax, eax
        jne objtool_LBB24_239
        mov rdi, r12
        lea rsi, [objtool_L_str_247]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB24_239
        mov rdi, r12
        lea rsi, [objtool_L_str_249]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB24_239
        mov rdi, r12
        lea rsi, [objtool_L_str_250]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB24_239
        mov rdi, r12
        lea rsi, [objtool_L_str_251]
        call starts
        test eax, eax
        setne cl
objtool_LBB24_239:
        test r13b, -96
        mov r8, qword[rbp - 56]
        mov r10, qword[rbp - 48]
        jne objtool_LBB24_242
        mov eax, r13d
        shr al, 6
        xor cl, 1
        and cl, al
        mov r14d, ecx
        jmp objtool_LBB24_242
objtool_LBB24_241:
        and r14b, al
objtool_LBB24_242:
        mov rax, qword[rbp - 96]
        mov edx, dword[rax + 12]
        mov eax, dword[rbp - 128]
        cmp qword[rbp - 72], 0
        mov r9, qword[rbp - 64]
        je objtool_LBB24_246
        test edx, edx
        je objtool_LBB24_246
        mov rcx, qword[rbp - 240]
        sub rcx, rdx
        setae sil
        cmp rcx, rax
        setae dil
        and dil, sil
        mov ecx, 0
        cmovne rcx, qword[rbp - 72]
        cmp dil, 1
        jne objtool_LBB24_13
        add rdx, rcx
objtool_LBB24_246:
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
        mov r10, qword[rbp - 184]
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
        add r11, qword[rbp - 200]
        mov rax, qword[rbp - 168]
        mov qword[rax + 8*r12], r11
        mov r10d, dword[rbp - 144]
        inc r10d
        add r15d, 40
        mov rdx, qword[rbp - 224]
        jmp objtool_LBB24_209
objtool_LBB24_247:
        mov edi, dword[shstrings]
        call strings
        test eax, eax
        je objtool_LBB24_13
        and dword[debug_used], 0
        push 1
        pop rax
        xor ecx, ecx
        mov qword[rbp - 104], rcx
objtool_LBB24_249:
        cmp eax, ebx
        jae objtool_LBB24_341
        mov rdx, qword[sections]
        mov dword[rbp - 72], eax
        mov ebx, eax
        mov rax, rbx
        mov qword[rbp - 64], rbx
        shl rbx, 6
        mov r12d, dword[rdx + rbx]
        mov eax, dword[shstrings]
        mov rcx, rax
        shl rcx, 6
        mov qword[rbp - 48], rdx
        cmp qword[rdx + rcx + 32], r12
        jbe objtool_LBB24_13
        mov rcx, qword[rbp - 56]
        add r12, qword[rcx + 8*rax]
        mov rax, qword[names]
        mov rcx, qword[rbp - 64]
        mov qword[rax + 8*rcx], r12
        cmp word[hdr+16], 1
        je objtool_LBB24_253
        test byte[extract_symbol], 1
        je objtool_LBB24_332
objtool_LBB24_253:
        mov rax, qword[rbp - 48]
        add rax, rbx
        add rax, 32
        mov qword[rbp - 112], rax
        mov r14, qword[rax]
        test r14, r14
        je objtool_LBB24_255
        mov rdi, r12
        lea rsi, [objtool_L_str_247]
        call starts
        mov rcx, qword[prior_size]
        mov rdx, qword[rbp - 64]
        lea r13, [rcx + 8*rdx]
        mov qword[r13], r14
        mov cl, 1
        mov dword[rbp - 120], ecx
        test eax, eax
        jne objtool_LBB24_259
        jmp objtool_LBB24_256
objtool_LBB24_255:
        mov rax, qword[prior_size]
        mov rcx, qword[rbp - 64]
        lea r13, [rax + 8*rcx]
        and qword[r13], 0
objtool_LBB24_256:
        mov rax, qword[rbp - 48]
        test byte[rax + rbx + 9], 8
        je objtool_LBB24_290
        mov rdi, r12
        lea rsi, [objtool_L_str_248]
        call starts
        test eax, eax
        je objtool_LBB24_290
        mov dword[rbp - 120], 0
objtool_LBB24_259:
        mov rax, qword[rbp - 48]
        cmp dword[rax + rbx + 4], 1
        jne objtool_LBB24_339
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + rbx + 8]
        test al, 2
        jne objtool_LBB24_339
        cmp byte[rbp - 120], 0
        push 24
        pop rcx
        mov edx, ecx
        push 12
        pop rcx
        cmovne edx, ecx
        mov qword[rbp - 128], rdx
        lea ecx, [rdx + 6]
        mov rdx, qword[rbp - 112]
        cmp qword[rdx], rcx
        jb objtool_LBB24_339
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 64]
        mov r15, qword[rcx + 8*rdx]
        cmp byte[rbp - 120], 0
        je objtool_LBB24_268
        bt eax, 11
        jb objtool_LBB24_339
        cmp dword[r15], 1112099930
        jne objtool_LBB24_339
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + rbx + 48]
        mov qword[rbp - 96], rax
        xor eax, eax
        xor r14d, r14d
objtool_LBB24_266:
        cmp rax, 8
        je objtool_LBB24_273
        shl r14, 8
        movzx ecx, byte[r15 + rax + 4]
        or r14, rcx
        inc rax
        jmp objtool_LBB24_266
objtool_LBB24_268:
        cmp dword[r15 + 4], 0
        jne objtool_LBB24_339
        mov eax, dword[debug_mode]
        test eax, eax
        je objtool_LBB24_271
        cmp dword[r15], 1
        jne objtool_LBB24_339
objtool_LBB24_271:
        mov r14, qword[r15 + 8]
        mov rdx, qword[r15 + 16]
        mov rcx, rdx
        mov qword[rbp - 96], rdx
        test rdx, rdx
        je objtool_LBB24_274
        mov rdx, qword[rbp - 96]
        lea rcx, [rdx - 1]
        test rdx, rcx
        je objtool_LBB24_275
        jmp objtool_LBB24_339
objtool_LBB24_273:
        mov eax, dword[debug_mode]
        jmp objtool_LBB24_275
objtool_LBB24_274:
        xor ecx, ecx
        mov qword[rbp - 96], rcx
objtool_LBB24_275:
        mov qword[r13], r14
        test eax, eax
        je objtool_LBB24_290
        mov r13, qword[debug_space]
        test r13, r13
        jne objtool_LBB24_279
        mov edi, 67108864
        call workspace
        mov qword[debug_space], rax
        test rax, rax
        je objtool_LBB24_339
        mov r13, rax
        mov eax, dword[debug_used]
        mov qword[rbp - 104], rax
objtool_LBB24_279:
        mov eax, 67108864
        sub eax, dword[rbp - 104]
        cmp r14, rax
        ja objtool_LBB24_339
        mov eax, dword[rbp - 128]
        add rax, r15
        mov qword[zlib_pos], rax
        mov rax, qword[rbp - 112]
        add r15, qword[rax]
        mov qword[zlib_end], r15
        call inflate_start
        test eax, eax
        jne objtool_LBB24_339
        mov rax, qword[rbp - 48]
        add rax, rbx
        add rax, 8
        mov qword[rbp - 128], rax
        mov eax, dword[rbp - 104]
        add r13, rax
        xor r15d, r15d
objtool_LBB24_282:
        call inflate_next
        cmp r14, r15
        je objtool_LBB24_285
        test eax, eax
        js objtool_LBB24_339
        mov byte[r13 + r15], al
        inc r15
        jmp objtool_LBB24_282
objtool_LBB24_285:
        cmp eax, -2
        jne objtool_LBB24_339
        mov rax, qword[zlib_pos]
        cmp rax, qword[zlib_end]
        jne objtool_LBB24_339
        mov rax, qword[payload]
        mov qword[rbp - 56], rax
        mov rcx, qword[rbp - 64]
        mov qword[rax + 8*rcx], r13
        mov eax, dword[debug_used]
        add eax, r14d
        mov qword[rbp - 104], rax
        mov dword[debug_used], eax
        mov rax, qword[rbp - 112]
        mov qword[rax], r14
        mov rcx, qword[rbp - 128]
        and byte[rcx + 1], -9
        mov rax, qword[rbp - 96]
        mov qword[rcx + 40], rax
        cmp byte[rbp - 120], 0
        je objtool_LBB24_290
        mov rdi, r12
        call length
        mov r13d, eax
        mov eax, 67108864
        sub eax, dword[rbp - 104]
        cmp r13d, eax
        ja objtool_LBB24_339
        mov rax, qword[debug_space]
        mov r15, qword[rbp - 104]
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
        mov rcx, qword[rbp - 64]
        mov qword[rax + 8*rcx], r14
        add r13d, r15d
        mov dword[debug_used], r13d
        mov qword[rbp - 104], r13
objtool_LBB24_290:
        mov rax, qword[rbp - 48]
        mov ecx, dword[rax + rbx + 4]
        cmp ecx, 18
        jne objtool_LBB24_297
        cmp dword[shndx], 0
        jne objtool_LBB24_13
        mov rax, qword[rbp - 48]
        cmp qword[rax + rbx + 8], 0
        jne objtool_LBB24_13
        mov rax, qword[rbp - 48]
        cmp dword[rax + rbx + 44], 0
        jne objtool_LBB24_13
        mov rax, qword[rbp - 48]
        cmp qword[rax + rbx + 56], 4
        jne objtool_LBB24_13
        mov rax, qword[rbp - 48]
        test byte[rax + rbx + 24], 3
        jne objtool_LBB24_13
        mov eax, dword[rbp - 72]
        mov dword[shndx], eax
        jmp objtool_LBB24_332
objtool_LBB24_297:
        cmp ecx, 2
        je objtool_LBB24_299
        cmp dword[output_format], 1
        je objtool_LBB24_332
objtool_LBB24_299:
        mov rax, qword[rbp - 48]
        mov r14, qword[rax + rbx + 8]
        test r14b, 16
        je objtool_LBB24_302
        mov rax, qword[rbp - 48]
        mov rsi, qword[rax + rbx + 56]
        test rsi, rsi
        je objtool_LBB24_13
        mov rax, qword[prior_size]
        mov rdx, qword[rbp - 64]
        mov rax, qword[rax + 8*rdx]
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB24_13
objtool_LBB24_302:
        cmp ecx, 17
        ja objtool_LBB24_313
        mov eax, 131464
        bt eax, ecx
        jb objtool_LBB24_332
        mov eax, 114688
        bt eax, ecx
        jae objtool_LBB24_307
        mov rax, qword[rbp - 112]
        test byte[rax], 7
        jne objtool_LBB24_13
        mov rax, qword[rbp - 48]
        test qword[rax + rbx + 56], -9
        je objtool_LBB24_332
        jmp objtool_LBB24_13
objtool_LBB24_307:
        cmp ecx, 4
        jne objtool_LBB24_313
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + rbx + 44]
        test eax, eax
        je objtool_LBB24_13
        cmp eax, dword[sec_count]
        jae objtool_LBB24_13
        mov rax, qword[rbp - 48]
        cmp qword[rax + rbx + 56], 24
        jne objtool_LBB24_13
        mov rax, qword[rbp - 112]
        mov rax, qword[rax]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB24_13
        mov rax, qword[rbp - 48]
        test byte[rax + rbx + 24], 7
        je objtool_LBB24_332
        jmp objtool_LBB24_13
objtool_LBB24_313:
        cmp ecx, 1
        je objtool_LBB24_332
        cmp ecx, 1879048193
        je objtool_LBB24_325
        cmp ecx, 1879002115
        je objtool_LBB24_329
        cmp ecx, 2
        jne objtool_LBB24_13
        cmp dword[symtab], 0
        jne objtool_LBB24_13
        mov rax, qword[rbp - 48]
        mov r12d, dword[rax + rbx + 40]
        mov edi, r12d
        call strings
        test eax, eax
        je objtool_LBB24_13
        mov rax, qword[rbp - 112]
        mov rax, qword[rax]
        test rax, rax
        je objtool_LBB24_13
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB24_13
        mov rcx, qword[rbp - 48]
        cmp qword[rcx + rbx + 56], 24
        jne objtool_LBB24_13
        mov rcx, qword[rbp - 48]
        mov ecx, dword[rcx + rbx + 44]
        cmp rax, rcx
        jb objtool_LBB24_13
        mov rcx, qword[rbp - 48]
        test byte[rcx + rbx + 24], 7
        jne objtool_LBB24_13
        mov ecx, dword[rbp - 72]
        mov dword[symtab], ecx
        mov dword[symcount], eax
        mov dword[strtab], r12d
        jmp objtool_LBB24_332
objtool_LBB24_325:
        mov rax, qword[names]
        mov rcx, qword[rbp - 64]
        mov rdi, qword[rax + 8*rcx]
        lea rsi, [objtool_L_str_245]
        call ends
        test eax, eax
        je objtool_LBB24_13
        mov rax, qword[rbp - 48]
        cmp dword[rax + rbx + 40], 0
        jne objtool_LBB24_13
        test r14b, 5
        jne objtool_LBB24_13
        mov rax, qword[rbp - 48]
        cmp dword[rax + rbx + 44], 0
        je objtool_LBB24_332
        jmp objtool_LBB24_13
objtool_LBB24_329:
        mov rax, qword[names]
        mov rcx, qword[rbp - 64]
        mov rdi, qword[rax + 8*rcx]
        lea rsi, [objtool_L_str_246]
        call ends
        test eax, eax
        je objtool_LBB24_13
        mov rax, qword[rbp - 48]
        cmp dword[rax + rbx + 44], 0
        jne objtool_LBB24_13
        and r14d, 7
        mov rax, qword[rbp - 48]
        or r14, qword[rax + rbx + 56]
        jne objtool_LBB24_13
objtool_LBB24_332:
        mov eax, dword[rbp - 72]
        inc eax
        mov ebx, dword[sec_count]
        jmp objtool_LBB24_249
objtool_LBB24_333:
        cmp dword[address_count], 0
        jne objtool_LBB24_170
        cmp byte[section_adjust+8], 0
        jne objtool_LBB24_170
        cmp dword[hex_output], 0
        jne objtool_LBB24_170
        xor eax, eax
        mov qword[rbp - 72], rax
objtool_LBB24_337:
        mov r10, qword[rbp - 64]
        jmp objtool_LBB24_201
objtool_LBB24_338:
        mov cl, 1
        cmp byte[elf_rules], 0
        jne objtool_LBB24_345
        jmp objtool_LBB24_347
objtool_LBB24_339:
        lea rax, [objtool_L_str_244]
        jmp objtool_LBB24_340
objtool_LBB24_341:
        movzx edx, word[hdr+16]
        cmp dx, 1
        je objtool_LBB24_711
        test byte[extract_symbol], 1
        jne objtool_LBB24_711
objtool_LBB24_343:
        cmp byte[elf_rules], 0
        je objtool_LBB24_346
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        jne objtool_LBB24_346
objtool_LBB24_345:
        lea rax, [objtool_L_str_217]
        jmp objtool_LBB24_12
objtool_LBB24_346:
        xor ecx, ecx
objtool_LBB24_347:
        mov eax, dword[dwo]
        mov dword[rbp - 48], eax
        test eax, eax
        je objtool_LBB24_351
        cmp dword[input_format], 1
        sete al
        or al, cl
        lea rax, [objtool_L_str_218]
        mov qword[rbp - 80], rax
        jne objtool_LBB24_13
        mov eax, dword[output_format]
        cmp eax, 1
        je objtool_LBB24_13
        cmp eax, 3
        je objtool_LBB24_13
objtool_LBB24_351:
        cmp byte[debug_only], 1
        jne objtool_LBB24_354
        lea rax, [objtool_L_str_219]
        mov qword[rbp - 80], rax
        test cl, cl
        jne objtool_LBB24_13
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        je objtool_LBB24_13
        jmp objtool_LBB24_357
objtool_LBB24_354:
        cmp dword[debug_mode], 0
        setne al
        test cl, al
        je objtool_LBB24_356
        lea rax, [objtool_L_str_220]
        jmp objtool_LBB24_12
objtool_LBB24_356:
        test cl, cl
        jne objtool_LBB24_358
objtool_LBB24_357:
        mov eax, dword[sec_count]
        mov dword[original_count], eax
objtool_LBB24_358:
        mov dword[rbp - 112], ecx
        mov al, byte[only]
        mov byte[rbp - 120], al
        cmp al, 1
        jne objtool_LBB24_364
        mov ebx, dword[original_count]
        mov r13, qword[names]
        push 1
        pop r12
        push 1
        pop r14
        lea rax, [objtool_L_str_221]
        mov qword[rbp - 80], rax
objtool_LBB24_360:
        cmp r12, rbx
        jae objtool_LBB24_364
        mov r15, qword[r13 + 8*r12]
        xor edi, edi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB24_363
        mov edi, r14d
        mov rsi, r15
        call find_rule
        test rax, rax
        jne objtool_LBB24_13
objtool_LBB24_363:
        inc r12
        jmp objtool_LBB24_360
objtool_LBB24_364:
        mov al, byte[editing]
        test al, al
        jne objtool_LBB24_370
        cmp dword[dumps], 0
        jne objtool_LBB24_370
objtool_LBB24_366:
        call dump_only
        test eax, eax
        je objtool_LBB24_403
        cmp dword[input_format], 1
        je objtool_LBB24_403
        mov eax, dword[input_size]
        mov dword[used], eax
objtool_LBB24_369:
        xor eax, eax
        jmp objtool_LBB24_12
objtool_LBB24_370:
        mov ecx, dword[output_format]
        cmp ecx, 3
        sete dl
        or dl, byte[rbp - 112]
        cmp ecx, 1
        sete cl
        lea rsi, [objtool_L_str_222]
        mov qword[rbp - 80], rsi
        test dl, dl
        jne objtool_LBB24_13
        and al, cl
        lea rdx, [rules]
        jne objtool_LBB24_13
        mov r14d, dword[rule_count]
        mov r13d, dword[sec_count]
        mov eax, dword[original_count]
        mov qword[rbp - 56], rax
        mov rbx, qword[names]
        mov r12, qword[sections]
        mov r8, qword[updated]
        mov rax, qword[prior_size]
        mov qword[rbp - 136], rax
        mov rax, qword[source_bytes]
        mov qword[rbp - 184], rax
        mov r9, qword[payload]
        xor r15d, r15d
        test r14d, r14d
        cmovle r14d, r15d
        lea rax, [objtool_L_str_253]
        mov qword[rbp - 80], rax
        mov qword[rbp - 144], r14
        mov qword[rbp - 96], r12
        mov qword[rbp - 128], r8
        mov qword[rbp - 160], r9
objtool_LBB24_373:
        cmp r15, r14
        je objtool_LBB24_366
        mov qword[rbp - 72], r13
        imul rax, r15, 48
        mov qword[rbp - 64], rax
        mov r13d, dword[rax + rdx]
        cmp r13d, 12
        jge objtool_LBB24_376
        mov r13, qword[rbp - 72]
        jmp objtool_LBB24_400
objtool_LBB24_376:
        jne objtool_LBB24_379
        mov rax, qword[rbp - 72]
        cmp eax, 1048576
        je objtool_LBB24_500
        mov r11d, eax
        inc eax
        mov dword[sec_count], eax
        mov r10, qword[rbp - 64]
        mov rcx, qword[r10 + rdx + 8]
        mov qword[rbx + 8*r11], rcx
        mov rcx, r11
        shl rcx, 6
        xor edx, edx
        lea rsi, [rules]
        cmp byte[r10 + rsi + 46], 0
        setne dl
        lea rdx, [rdx + 2*rdx + 1]
        mov rsi, 4294967296
        mov qword[r12 + rcx], rsi
        xorps xmm0, xmm0
        movups dqword[r12 + rcx + 8], xmm0
        movups dqword[r12 + rcx + 24], xmm0
        and qword[r12 + rcx + 40], 0
        mov qword[r12 + rcx + 48], rdx
        lea rdx, [rules]
        and qword[r12 + rcx + 56], 0
        mov r13d, eax
        jmp objtool_LBB24_397
objtool_LBB24_379:
        mov qword[rbp - 104], r15
        mov rax, qword[rbp - 64]
        lea r15, [rax + rdx]
        add r15, 8
        xor r14d, r14d
        push 1
        pop r12
objtool_LBB24_380:
        cmp r12, qword[rbp - 56]
        jae objtool_LBB24_385
        mov rdi, qword[rbx + 8*r12]
        mov rsi, qword[r15]
        call same
        test eax, eax
        je objtool_LBB24_384
        test r14d, r14d
        jne objtool_LBB24_406
        mov r14d, r12d
objtool_LBB24_384:
        inc r12
        lea rdx, [rules]
        jmp objtool_LBB24_380
objtool_LBB24_385:
        test r14d, r14d
        je objtool_LBB24_13
        mov edi, r14d
        mov r14, rdi
        shl r14, 6
        mov r12, qword[rbp - 96]
        mov eax, dword[r12 + r14 + 4]
        cmp eax, 1
        je objtool_LBB24_389
        cmp eax, 1879048193
        je objtool_LBB24_389
        cmp eax, 7
        jne objtool_LBB24_665
objtool_LBB24_389:
        cmp r13d, 14
        mov rsi, qword[rbp - 64]
        jne objtool_LBB24_393
        mov r8, qword[rbp - 128]
        cmp byte[r8 + rdi], 0
        mov rax, qword[rbp - 136]
        lea rax, [rax + 8*rdi]
        lea rcx, [r12 + r14 + 32]
        cmovne rcx, rax
        mov eax, dword[rcx]
        mov dword[rsi + rdx + 40], eax
        test eax, eax
        mov r13, qword[rbp - 72]
        je objtool_LBB24_638
        mov r10, r14
        cmp byte[r8 + rdi], 0
        mov r14, qword[rbp - 144]
        mov r9, qword[rbp - 160]
        mov r15, qword[rbp - 104]
        je objtool_LBB24_401
        mov rax, qword[r12 + r10 + 24]
        add rax, qword[rbp - 184]
        jmp objtool_LBB24_402
objtool_LBB24_393:
        mov qword[rbp - 192], rdi
        mov rdi, qword[r15]
        call selected
        test eax, eax
        mov r13, qword[rbp - 72]
        je objtool_LBB24_637
        mov qword[rbp - 168], r14
        test byte[r12 + r14 + 9], 8
        mov r14, qword[rbp - 144]
        mov r15, qword[rbp - 104]
        mov rax, qword[rbp - 192]
        jne objtool_LBB24_534
        mov rdi, qword[rbx + 8*rax]
        lea rsi, [objtool_L_str_247]
        call starts
        test eax, eax
        mov r8, qword[rbp - 128]
        mov r9, qword[rbp - 160]
        jne objtool_LBB24_534
        mov r11, qword[rbp - 192]
        mov byte[r8 + r11], 1
        mov rax, qword[rbp - 168]
        mov rax, qword[r12 + rax + 32]
        mov rcx, qword[rbp - 136]
        mov qword[rcx + 8*r11], rax
        lea rdx, [rules]
        mov r10, qword[rbp - 64]
objtool_LBB24_397:
        mov rsi, r11
        shl rsi, 6
        mov rdi, qword[r12 + rsi + 56]
        mov ecx, dword[r10 + rdx + 40]
        test rdi, rdi
        je objtool_LBB24_399
        mov rax, rcx
        xor edx, edx
        div rdi
        test rdx, rdx
        lea rdx, [rules]
        jne objtool_LBB24_522
objtool_LBB24_399:
        mov qword[r12 + rsi + 32], rcx
        mov rax, qword[rbp - 64]
        mov rax, qword[rax + rdx + 32]
        mov qword[r9 + 8*r11], rax
objtool_LBB24_400:
        inc r15
        jmp objtool_LBB24_373
objtool_LBB24_401:
        mov rax, qword[r9 + 8*rdi]
objtool_LBB24_402:
        mov rcx, qword[rbp - 64]
        mov qword[rcx + rdx + 32], rax
        jmp objtool_LBB24_400
objtool_LBB24_403:
        mov eax, dword[output_format]
        cmp eax, 1
        jne objtool_LBB24_407
        cmp byte[padding], 0
        mov esi, dword[rbp - 112]
        je objtool_LBB24_414
        cmp word[hdr+16], 1
        sete al
        or sil, al
        je objtool_LBB24_416
        jmp objtool_LBB24_417
objtool_LBB24_406:
        lea rax, [objtool_L_str_252]
        jmp objtool_LBB24_12
objtool_LBB24_407:
        cmp byte[rbp - 112], 0
        je objtool_LBB24_431
        cmp dword[address_count], 0
        lea rcx, [objtool_L_str_226]
        mov qword[rbp - 80], rcx
        jne objtool_LBB24_13
        cmp byte[section_adjust+8], 0
        jne objtool_LBB24_13
        cmp byte[start_set], 0
        jne objtool_LBB24_13
        cmp byte[start_adjust+8], 0
        jne objtool_LBB24_13
        cmp eax, 2
        jne objtool_LBB24_523
        lea rax, [objtool_L_str_227]
        jmp objtool_LBB24_12
objtool_LBB24_414:
        cmp dword[address_count], 0
        sete al
        cmp byte[section_adjust+8], 0
        sete cl
        and cl, al
        mov eax, dword[hex_output]
        test eax, eax
        sete dl
        and dl, cl
        or sil, dl
        jne objtool_LBB24_418
        cmp word[hdr+16], 1
        je objtool_LBB24_417
objtool_LBB24_416:
        call load_addresses
        test eax, eax
        je objtool_LBB24_483
objtool_LBB24_417:
        mov eax, dword[hex_output]
objtool_LBB24_418:
        test eax, eax
        je objtool_LBB24_433
        push 64
        pop r15
        mov rax, qword[new_symbols]
        mov qword[rbp - 56], rax
        xor ebx, ebx
        push 1
        pop r14
        mov r13d, dword[original_count]
objtool_LBB24_420:
        mov eax, r13d
        cmp r14, rax
        jae objtool_LBB24_449
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB24_430
        mov r12, qword[sections]
        lea rsi, [r12 + r15]
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r14]
        call place_section
        test eax, eax
        je objtool_LBB24_499
        mov ecx, dword[stride]
        test rcx, rcx
        je objtool_LBB24_425
        mov rax, qword[r12 + r15 + 16]
        xor edx, edx
        div rcx
        mov qword[r12 + r15 + 16], rax
objtool_LBB24_425:
        mov edi, dword[r12 + r15 + 32]
        call byte_size
        mov rcx, qword[r12 + r15 + 16]
        mov rdx, rcx
        shr rdx, 32
        jne objtool_LBB24_499
        cmp eax, 33554432
        ja objtool_LBB24_499
        cmp ebx, 2097151
        ja objtool_LBB24_499
        mov r13d, dword[original_count]
        test eax, eax
        je objtool_LBB24_430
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
objtool_LBB24_430:
        inc r14
        add r15, 64
        jmp objtool_LBB24_420
objtool_LBB24_431:
        cmp eax, 3
        jne objtool_LBB24_447
        lea rax, [objtool_L_str_229]
        jmp objtool_LBB24_12
objtool_LBB24_433:
        mov eax, dword[stride]
        cmp eax, 1
        adc eax, 0
        xor r13d, r13d
        cmp word[hdr+16], 1
        setne cl
        mov byte[rbp - 56], 1
        cmp byte[padding], 0
        jne objtool_LBB24_435
        cmp dword[address_count], 0
        setne dl
        cmp byte[section_adjust+8], 0
        setne sil
        or sil, dl
        mov byte[rbp - 56], sil
objtool_LBB24_435:
        mov rdx, qword[new_symbols]
        mov qword[rbp - 64], rdx
        mov r13b, cl
        mov eax, eax
        mov qword[rbp - 48], rax
        xor r15d, r15d
        push 1
        pop r14
        push 64
        pop rbx
        mov r12d, dword[original_count]
        lea rax, [objtool_L_str_225]
        mov qword[rbp - 80], rax
objtool_LBB24_436:
        mov eax, r12d
        cmp r14, rax
        jae objtool_LBB24_452
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB24_446
        cmp dword[address_count], 0
        mov r15, qword[sections]
        jne objtool_LBB24_440
        cmp byte[section_adjust+8], 0
        je objtool_LBB24_441
objtool_LBB24_440:
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r14]
        lea rsi, [r15 + rbx]
        call place_section
        test eax, eax
        je objtool_LBB24_13
objtool_LBB24_441:
        cmp byte[rbp - 56], 0
        je objtool_LBB24_443
        mov rax, qword[r15 + rbx + 16]
        mov rdi, qword[r15 + rbx + 32]
        test rax, rax
        push 1
        pop rcx
        cmovne r13d, ecx
        add rax, rdi
        jae objtool_LBB24_444
        jmp objtool_LBB24_13
objtool_LBB24_443:
        mov rdi, qword[r15 + rbx + 32]
objtool_LBB24_444:
        call byte_size
        cmp eax, 67108864
        ja objtool_LBB24_13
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
objtool_LBB24_446:
        inc r14
        add rbx, 64
        jmp objtool_LBB24_436
objtool_LBB24_447:
        mov al, byte[extract_symbol]
        mov byte[rbp - 72], al
        cmp al, 1
        jne objtool_LBB24_484
        and qword[hdr+24], 0
        jmp objtool_LBB24_485
objtool_LBB24_449:
        test ebx, ebx
        je objtool_LBB24_494
        mov rsi, qword[hdr+24]
        mov edi, ebx
        xor edx, edx
objtool_LBB24_451:
        call firmware_write
        test eax, eax
        jne objtool_LBB24_369
        jmp objtool_LBB24_499
objtool_LBB24_452:
        mov ecx, dword[address_count]
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        imul rcx, rcx, 24
        lea rdx, [addresses]
        push 1
        pop rsi
objtool_LBB24_453:
        cmp rcx, rax
        je objtool_LBB24_455
        cmp byte[rax + rdx + 18], 0
        cmovne r13d, esi
        add rax, 24
        jmp objtool_LBB24_453
objtool_LBB24_455:
        test r15d, r15d
        je objtool_LBB24_528
objtool_LBB24_456:
        xor eax, eax
        test r13d, r13d
        mov rcx, qword[rbp - 88]
        cmove rcx, rax
        mov qword[rbp - 88], rcx
        push 1
        pop r14
objtool_LBB24_457:
        mov eax, r12d
        cmp r14, rax
        jae objtool_LBB24_659
        mov rbx, qword[sections]
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB24_482
        mov r15, r14
        shl r15, 6
        mov edi, dword[rbx + r15 + 32]
        call byte_size
        test eax, eax
        je objtool_LBB24_482
        mov ecx, eax
        mov rax, qword[rbx + r15 + 16]
        xor edx, edx
        div qword[rbp - 48]
        test r13d, r13d
        je objtool_LBB24_462
        mov r12, rax
        sub r12, qword[rbp - 88]
        jmp objtool_LBB24_464
objtool_LBB24_462:
        mov r12, qword[rbx + r15 + 48]
        cmp r12, 67108864
        ja objtool_LBB24_13
        cmp r12, 1
        adc r12, 0
        mov eax, dword[used]
        add rax, r12
        dec rax
        neg r12
        and r12, rax
objtool_LBB24_464:
        mov r10, qword[rbp - 64]
        push 1
        pop r11
        mov qword[rbp - 72], rbx
        cmp r12, 67108864
        ja objtool_LBB24_13
        mov ebx, ecx
        mov eax, 67108864
        sub rax, r12
        cmp rax, rbx
        jb objtool_LBB24_13
        cmp dword[stride], 0
        setne cl
        mov eax, dword[used]
        test r13d, r13d
        je objtool_LBB24_476
        or cl, byte[rbp - 56]
        je objtool_LBB24_476
        lea ecx, [rax + 7]
        shr ecx, 3
        lea rdx, [r12 + rbx]
        add rdx, 7
        shr rdx, 3
        sub edx, ecx
        jbe objtool_LBB24_472
        add rcx, r10
        xor esi, esi
objtool_LBB24_470:
        cmp rdx, rsi
        je objtool_LBB24_472
        mov byte[rcx + rsi], 0
        inc rsi
        jmp objtool_LBB24_470
objtool_LBB24_472:
        lea rdx, [r12 + rbx]
        mov esi, r12d
objtool_LBB24_473:
        mov ecx, esi
        cmp rdx, rcx
        jbe objtool_LBB24_476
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
        jb objtool_LBB24_527
        or dil, r8b
        mov byte[r10 + rcx], dil
        inc esi
        jmp objtool_LBB24_473
objtool_LBB24_476:
        mov rdi, qword[result_bytes]
        cmp r12, rax
        jbe objtool_LBB24_480
        mov cl, byte[gap_byte]
objtool_LBB24_478:
        cmp r12, rax
        je objtool_LBB24_480
        mov byte[rdi + rax], cl
        inc rax
        jmp objtool_LBB24_478
objtool_LBB24_480:
        mov rax, qword[rbp - 72]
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
        jbe objtool_LBB24_482
        mov dword[used], ebx
objtool_LBB24_482:
        inc r14
        mov r12d, dword[original_count]
        jmp objtool_LBB24_457
objtool_LBB24_483:
        lea rax, [objtool_L_str_223]
        jmp objtool_LBB24_12
objtool_LBB24_484:
        lea rdi, [hdr+24]
        call place_entry
        test eax, eax
        je objtool_LBB24_548
objtool_LBB24_485:
        mov ebx, dword[add_count]
        test ebx, ebx
        je objtool_LBB24_501
        lea rax, [objtool_L_str_231]
        mov qword[rbp - 80], rax
        cmp dword[rbp - 48], 2
        je objtool_LBB24_13
        mov ecx, dword[symtab]
        test ecx, ecx
        je objtool_LBB24_656
        mov edx, dword[sec_count]
objtool_LBB24_489:
        cmp dword[shndx], 0
        jne objtool_LBB24_493
        cmp edx, 65281
        jb objtool_LBB24_493
        cmp edx, 1048576
        je objtool_LBB24_13
        lea eax, [rdx + 1]
        mov dword[sec_count], eax
        mov dword[shndx], edx
        mov rax, qword[names]
        mov edx, edx
        lea rsi, [objtool_L_str_271]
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
objtool_LBB24_493:
        mov eax, dword[symcount]
        lea ecx, [rax + rbx]
        cmp ecx, 2796202
        ja objtool_LBB24_13
        jmp objtool_LBB24_502
objtool_LBB24_494:
        cmp dword[input_format], 1
        jne objtool_LBB24_499
        cmp dword[input_size], 0
        jne objtool_LBB24_499
        lea rdi, [objtool_L_str_235]
        call selected
        test eax, eax
        je objtool_LBB24_499
        mov rax, qword[names]
        mov rdi, qword[rax + 8]
        mov rbx, qword[sections]
        lea rsi, [rbx + 64]
        call place_section
        test eax, eax
        je objtool_LBB24_499
        mov rsi, qword[hdr+24]
        mov rdx, qword[rbx + 80]
        xor edi, edi
        jmp objtool_LBB24_451
objtool_LBB24_499:
        lea rax, [objtool_L_str_224]
        jmp objtool_LBB24_12
objtool_LBB24_500:
        lea rax, [objtool_L_str_258]
        jmp objtool_LBB24_12
objtool_LBB24_501:
        mov eax, dword[symcount]
objtool_LBB24_502:
        mov rdx, qword[required]
        mov eax, eax
        xor ecx, ecx
objtool_LBB24_503:
        cmp rax, rcx
        je objtool_LBB24_505
        mov byte[rdx + rcx], 0
        inc rcx
        jmp objtool_LBB24_503
objtool_LBB24_505:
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
        mov qword[rbp - 64], rax
        mov r12, qword[new_index]
        cmp dword[rbp - 48], 2
        setne al
        mov ecx, edi
        xor cl, 1
        or cl, byte[keep]
        test ebx, ebx
        setne dl
        or dl, cl
        and dl, al
        movzx eax, dl
        mov dword[rbp - 104], eax
        mov qword[rbp - 56], rsi
        lea rbx, [rsi + 68]
        mov dword[rbp - 112], 0
        push 1
        pop r14
        mov byte[rbp - 80], dil
        mov rax, r8
        mov qword[rbp - 96], r8
objtool_LBB24_506:
        cmp r14, r15
        jae objtool_LBB24_520
        cmp r13, r14
        je objtool_LBB24_519
        mov eax, dword[rbx]
        cmp eax, 4
        je objtool_LBB24_519
        cmp eax, 17
        je objtool_LBB24_519
        cmp eax, 1879002115
        sete al
        test al, dil
        jne objtool_LBB24_519
        cmp r9, r14
        jne objtool_LBB24_513
        mov dword[r12 + 4*r9], 1
        jmp objtool_LBB24_519
objtool_LBB24_513:
        cmp r8, r14
        je objtool_LBB24_518
        cmp r10, r14
        je objtool_LBB24_518
        cmp r14, qword[rbp - 88]
        jae objtool_LBB24_517
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax + 8*r14]
        mov qword[rbp - 144], r9
        mov qword[rbp - 136], r10
        call selected
        mov r10, qword[rbp - 136]
        mov r9, qword[rbp - 144]
        mov r8, qword[rbp - 96]
        mov dil, byte[rbp - 80]
        test eax, eax
        je objtool_LBB24_519
objtool_LBB24_517:
        mov dword[r12 + 4*r14], 1
        push 1
        pop rax
        mov dword[rbp - 112], eax
        jmp objtool_LBB24_519
objtool_LBB24_518:
        mov eax, dword[rbp - 104]
        mov dword[r12 + 4*r14], eax
objtool_LBB24_519:
        inc r14
        add rbx, 64
        jmp objtool_LBB24_506
objtool_LBB24_520:
        cmp dword[rbp - 112], 0
        sete al
        test byte[rbp - 120], al
        je objtool_LBB24_535
objtool_LBB24_521:
        mov rax, qword[add_error]
        test rax, rax
        lea rcx, [objtool_L_str_232]
        cmovne rcx, rax
        mov qword[rbp - 80], rcx
        jmp objtool_LBB24_13
objtool_LBB24_522:
        lea rax, [objtool_L_str_259]
        jmp objtool_LBB24_12
objtool_LBB24_523:
        cmp word[hdr+16], 1
        lea rax, [objtool_L_str_228]
        mov qword[rbp - 80], rax
        jne objtool_LBB24_13
        cmp word[hdr+18], -31132
        jne objtool_LBB24_13
        mov ecx, dword[coff_width]
        mov r8, qword[source_bytes]
        mov rax, rcx
        mov qword[rbp - 48], rcx
        cmp ecx, 20
        jne objtool_LBB24_666
        push 48
        jmp objtool_LBB24_668
objtool_LBB24_527:
        lea rax, [objtool_L_str_264]
objtool_LBB24_340:
        mov qword[transform_error], rax
        jmp objtool_LBB24_13
objtool_LBB24_528:
        cmp byte[padding], 1
        jne objtool_LBB24_13
        cmp dword[input_format], 1
        jne objtool_LBB24_13
        cmp dword[input_size], 0
        jne objtool_LBB24_13
        lea rdi, [objtool_L_str_235]
        call selected
        test eax, eax
        je objtool_LBB24_13
        mov rax, qword[names]
        mov rdi, qword[rax + 8]
        mov rbx, qword[sections]
        lea rsi, [rbx + 64]
        call place_section
        test eax, eax
        je objtool_LBB24_13
        mov rax, qword[rbx + 80]
        xor edx, edx
        div qword[rbp - 48]
        mov qword[rbp - 88], rax
        push 1
        pop r13
        jmp objtool_LBB24_456
objtool_LBB24_534:
        lea rax, [objtool_L_str_257]
        jmp objtool_LBB24_12
objtool_LBB24_535:
        mov rax, qword[rbp - 56]
        lea rbx, [rax + 68]
        push 1
        pop r14
        push 1
        pop r13
        mov edx, dword[rbp - 48]
        mov sil, byte[rbp - 72]
        mov dil, byte[rbp - 80]
objtool_LBB24_536:
        cmp r14, r15
        jae objtool_LBB24_542
        cmp edx, 2
        sete al
        cmp dword[rbx], 4
        setne cl
        or al, sil
        or al, dil
        or al, cl
        test al, 1
        jne objtool_LBB24_541
        mov eax, dword[rbx + 40]
        cmp dword[r12 + 4*rax], 0
        je objtool_LBB24_541
        mov rax, qword[rbp - 64]
        mov rsi, qword[rax + 8*r14]
        mov edi, r13d
        call find_rule
        mov dil, byte[rbp - 80]
        mov sil, byte[rbp - 72]
        mov edx, dword[rbp - 48]
        test rax, rax
        jne objtool_LBB24_541
        mov dword[r12 + 4*r14], 1
objtool_LBB24_541:
        inc r14
        add rbx, 64
        jmp objtool_LBB24_536
objtool_LBB24_542:
        cmp edx, 2
        jne objtool_LBB24_639
objtool_LBB24_543:
        push 1
        pop rax
        push 1
        pop rcx
objtool_LBB24_544:
        cmp rax, r15
        jae objtool_LBB24_549
        cmp dword[r12 + 4*rax], 0
        je objtool_LBB24_547
        mov dword[r12 + 4*rax], ecx
        inc ecx
objtool_LBB24_547:
        inc rax
        jmp objtool_LBB24_544
objtool_LBB24_548:
        lea rax, [objtool_L_str_230]
        jmp objtool_LBB24_12
objtool_LBB24_549:
        mov qword[rbp - 144], rcx
        push 1
        pop rdi
        lea rax, [objtool_L_str_267]
        mov qword[rbp - 136], rax
objtool_LBB24_550:
        mov eax, r15d
        cmp rdi, rax
        jae objtool_LBB24_682
        mov rax, qword[new_index]
        mov qword[rbp - 88], rax
        mov ecx, dword[rax + 4*rdi]
        test rcx, rcx
        je objtool_LBB24_626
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
        mov qword[rbp - 64], rsi
        mov ecx, dword[rsi + rcx + 40]
        test rcx, rcx
        je objtool_LBB24_554
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 64]
        add rsi, rdi
        add rsi, 40
        mov rdi, qword[rbp - 88]
        mov ecx, dword[rdi + 4*rcx]
        mov dword[rsi], ecx
        test ecx, ecx
        je objtool_LBB24_521
objtool_LBB24_554:
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rbp - 64]
        mov ecx, dword[rsi + rcx + 4]
        cmp ecx, 4
        je objtool_LBB24_561
        cmp ecx, 17
        mov r9, qword[rbp - 56]
        mov r10, qword[rbp - 88]
        jne objtool_LBB24_572
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rbp - 64]
        add rcx, rsi
        add rcx, 32
        mov qword[rcx], 4
        lea rax, [rax + rdx + 32]
        mov rdx, qword[payload]
        push 4
        pop rsi
        push 4
        pop rdi
objtool_LBB24_557:
        mov edi, edi
        cmp qword[rax], rdi
        jbe objtool_LBB24_572
        mov r8, qword[rdx + 8*r9]
        mov r8d, dword[r8 + rdi]
        cmp dword[r10 + 4*r8], 0
        je objtool_LBB24_560
        add rsi, 4
        mov qword[rcx], rsi
objtool_LBB24_560:
        add edi, 4
        jmp objtool_LBB24_557
objtool_LBB24_561:
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        je objtool_LBB24_563
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        cmp qword[rdx + rcx + 32], 0
        jne objtool_LBB24_723
objtool_LBB24_563:
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        add rdx, rcx
        add rdx, 32
        mov esi, dword[rdx + 12]
        mov rdi, qword[updated]
        mov rcx, rsi
        shl rcx, 6
        lea r8, [8*rsi]
        add r8, qword[prior_size]
        mov qword[rbp - 104], rdi
        cmp byte[rdi + rsi], 0
        lea rax, [rax + rcx + 32]
        mov qword[rbp - 128], r8
        cmove rax, r8
        mov rax, qword[rax]
        mov qword[rbp - 112], rax
        mov rax, qword[rbp - 88]
        mov qword[rbp - 120], rsi
        mov eax, dword[rax + 4*rsi]
        mov qword[rbp - 80], rdx
        mov dword[rdx + 12], eax
        mov rax, qword[payload]
        mov rcx, qword[rbp - 56]
        mov rbx, qword[rax + 8*rcx]
        mov eax, dword[symcount]
        mov qword[rbp - 72], rax
        xor r15d, r15d
        mov rax, qword[required]
        mov qword[rbp - 96], rax
objtool_LBB24_564:
        mov r15d, r15d
        mov rax, qword[rbp - 80]
        mov rax, qword[rax]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r15
        mov r9, qword[rbp - 56]
        jbe objtool_LBB24_572
        imul rax, r15, 24
        mov rdi, qword[rbx + rax + 8]
        mov r14, rdi
        shr r14, 32
        cmp r14, qword[rbp - 72]
        jae objtool_LBB24_521
        mov rax, qword[rbx + rax]
        mov r12, qword[rbp - 112]
        sub r12, rax
        jbe objtool_LBB24_521
        mov rcx, qword[rbp - 120]
        mov rdx, qword[rbp - 104]
        cmp byte[rdx + rcx], 0
        je objtool_LBB24_571
        mov rcx, qword[rbp - 128]
        mov r13, qword[rcx]
        sub r13, rax
        jbe objtool_LBB24_521
        call reloc_width
        mov eax, eax
        cmp r12, rax
        jb objtool_LBB24_521
        cmp r13, rax
        jb objtool_LBB24_521
objtool_LBB24_571:
        mov rax, qword[rbp - 96]
        mov byte[rax + r14], 1
        inc r15d
        jmp objtool_LBB24_564
objtool_LBB24_572:
        mov eax, dword[original_count]
        mov rbx, qword[names]
        mov r15, qword[rbx + 8*r9]
        mov qword[rbp - 80], rax
        cmp r9, rax
        jae objtool_LBB24_574
        push 2
        pop rdi
        mov rsi, r15
        call find_rule
        mov r14, rax
        jmp objtool_LBB24_575
objtool_LBB24_574:
        xor r14d, r14d
objtool_LBB24_575:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        lea r12, [rcx + rax]
        add r12, 4
        mov rax, qword[rbp - 56]
        lea rax, [rbx + 8*rax]
        mov qword[rbp - 72], rax
        push 3
        pop rdi
        mov rsi, r15
        call find_rule
        mov rbx, rax
        mov r13, qword[r12 + 4]
        bt r13d, 11
        jb objtool_LBB24_577
        mov rdi, r15
        lea rsi, [objtool_L_str_247]
        call starts
        test eax, eax
        je objtool_LBB24_583
objtool_LBB24_577:
        test rbx, rbx
        jne objtool_LBB24_521
        cmp dword[reverse_group], 0
        jne objtool_LBB24_521
        cmp dword[stride], 0
        jne objtool_LBB24_521
        test r14, r14
        je objtool_LBB24_583
        cmp dword[r14 + 24], 0
        jns objtool_LBB24_521
        mov al, 1
        xor ecx, ecx
        mov rdx, r14
        jmp objtool_LBB24_585
objtool_LBB24_583:
        mov rdx, r14
        test r14, r14
        setne al
        mov rsi, rbx
        test rbx, rbx
        setne cl
        or rdx, rbx
        je objtool_LBB24_596
        mov rsi, rbx
        test rbx, rbx
        mov rdx, r14
        cmovne rdx, rbx
objtool_LBB24_585:
        test dword[rdx + 28], 301991936
        jne objtool_LBB24_722
        mov edx, dword[r12]
        cmp edx, 1
        je objtool_LBB24_590
        cmp edx, 8
        je objtool_LBB24_590
        cmp edx, 17
        setne dl
        or dl, cl
        jne objtool_LBB24_521
        cmp dword[r14 + 24], 0
        jns objtool_LBB24_521
objtool_LBB24_590:
        test al, al
        je objtool_LBB24_593
        mov rsi, r14
        mov rdx, qword[r14 + 16]
        mov rdi, qword[rbp - 72]
        mov qword[rdi], rdx
        mov edx, dword[r14 + 24]
        test edx, edx
        js objtool_LBB24_593
        mov qword[r12 + 4], rdx
        mov r13, rdx
objtool_LBB24_593:
        test cl, cl
        je objtool_LBB24_595
        movsxd r13, dword[rbx + 24]
        mov qword[r12 + 4], r13
        mov cl, 1
        jmp objtool_LBB24_597
objtool_LBB24_595:
        xor ecx, ecx
        jmp objtool_LBB24_597
objtool_LBB24_596:
        xor ecx, ecx
        xor eax, eax
objtool_LBB24_597:
        mov rdx, qword[group_of]
        mov rsi, qword[rbp - 56]
        mov edx, dword[rdx + 4*rsi]
        test rdx, rdx
        je objtool_LBB24_599
        xor esi, esi
        mov rdi, qword[rbp - 88]
        cmp dword[rdi + 4*rdx], 0
        setne sil
        and r13, -513
        shl esi, 9
        or r13, rsi
        mov qword[r12 + 4], r13
objtool_LBB24_599:
        mov dl, byte[debug_only]
        not dl
        or cl, dl
        test cl, 1
        jne objtool_LBB24_605
        and r13d, 2
        je objtool_LBB24_605
        mov ecx, dword[r12]
        cmp ecx, 16
        ja objtool_LBB24_603
        mov edx, 114690
        bt edx, ecx
        jb objtool_LBB24_604
objtool_LBB24_603:
        cmp ecx, 1879048193
        jne objtool_LBB24_605
objtool_LBB24_604:
        mov dword[r12], 8
objtool_LBB24_605:
        cmp dword[address_count], 0
        setne dil
        cmp byte[section_adjust+8], 0
        setne r8b
        mov esi, dword[symtab]
        mov edx, dword[strtab]
        mov ecx, dword[shstrings]
        mov r9, qword[rbp - 80]
        cmp qword[rbp - 56], r9
        jae objtool_LBB24_615
        or dil, r8b
        je objtool_LBB24_615
        mov rdi, qword[rbp - 56]
        cmp rdi, rsi
        je objtool_LBB24_615
        cmp rdi, rdx
        je objtool_LBB24_615
        cmp rdi, rcx
        je objtool_LBB24_615
        mov edi, dword[r12]
        cmp edi, 4
        je objtool_LBB24_615
        cmp edi, 17
        je objtool_LBB24_615
        cmp edi, 1879002115
        je objtool_LBB24_615
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        lea rsi, [rdx + rcx]
        add r14, 8
        test al, al
        mov rax, qword[rbp - 72]
        cmovne rax, r14
        mov rdi, qword[rax]
        call place_section
        test eax, eax
        je objtool_LBB24_521
        mov eax, dword[original_count]
        mov qword[rbp - 80], rax
        mov esi, dword[symtab]
        mov edx, dword[strtab]
        mov ecx, dword[shstrings]
objtool_LBB24_615:
        cmp byte[extract_symbol], 1
        mov rdi, qword[rbp - 56]
        jne objtool_LBB24_623
        cmp rdi, qword[rbp - 80]
        jae objtool_LBB24_623
        cmp rdi, rsi
        je objtool_LBB24_623
        cmp rdi, rdx
        je objtool_LBB24_623
        cmp rdi, rcx
        je objtool_LBB24_623
        mov eax, dword[shndx]
        cmp rdi, rax
        je objtool_LBB24_623
        cmp dword[r12], 17
        je objtool_LBB24_623
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        and qword[rcx + rax + 32], 0
        and byte[r12 + 5], -9
objtool_LBB24_623:
        cmp dword[reverse_group], 0
        jne objtool_LBB24_627
        cmp dword[stride], 0
        jne objtool_LBB24_627
        test byte[padding], 1
        jne objtool_LBB24_627
objtool_LBB24_626:
        inc rdi
        mov r15d, dword[sec_count]
        jmp objtool_LBB24_550
objtool_LBB24_627:
        cmp dword[r12], 1
        jne objtool_LBB24_626
        cmp rdi, qword[rbp - 80]
        jae objtool_LBB24_626
        mov rbx, qword[rbp - 48]
        mov r14, qword[rbp - 64]
        mov edi, dword[r14 + rbx + 32]
        call byte_size
        mov ecx, eax
        mov qword[r14 + rbx + 32], rcx
        mov rax, qword[pad_to]
        sub rax, qword[r14 + rbx + 16]
        jbe objtool_LBB24_632
        cmp rax, rcx
        jbe objtool_LBB24_632
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        add rcx, rdx
        add rcx, 32
        mov qword[rcx], rax
        mov rcx, rax
objtool_LBB24_632:
        cmp rcx, 67108864
        ja objtool_LBB24_521
        mov rax, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        mov rsi, qword[rdx + rax + 56]
        test rsi, rsi
        je objtool_LBB24_635
        mov rax, rcx
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB24_521
objtool_LBB24_635:
        cmp dword[input_format], 1
        mov rdi, qword[rbp - 56]
        jne objtool_LBB24_626
        mov qword[resource_sym+80], rcx
        mov qword[resource_sym+56], rcx
        jmp objtool_LBB24_626
objtool_LBB24_637:
        lea rax, [objtool_L_str_256]
        jmp objtool_LBB24_12
objtool_LBB24_638:
        lea rax, [objtool_L_str_255]
        jmp objtool_LBB24_12
objtool_LBB24_639:
        mov rcx, qword[payload]
        mov rax, qword[rbp - 96]
        mov qword[rbp - 48], rcx
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 72], rax
        push 1
        pop rbx
objtool_LBB24_640:
        cmp rbx, qword[rbp - 88]
        jae objtool_LBB24_543
        mov r13, rbx
        shl r13, 6
        mov rax, qword[rbp - 56]
        cmp dword[rax + r13 + 4], 17
        jne objtool_LBB24_649
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax + 8*rbx]
        call selected
        test eax, eax
        je objtool_LBB24_649
        mov rax, qword[rbp - 56]
        mov r14d, dword[rax + r13 + 44]
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        call symbol_section
        mov ecx, eax
        cmp rbx, rcx
        je objtool_LBB24_647
        test eax, eax
        je objtool_LBB24_647
        cmp eax, r15d
        jae objtool_LBB24_647
        cmp dword[r12 + 4*rcx], 0
        je objtool_LBB24_649
objtool_LBB24_647:
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB24_521
        mov r14, rax
        push 4
        pop rdi
        mov rsi, rax
        call find_rule
        test rax, rax
        je objtool_LBB24_650
objtool_LBB24_649:
        inc rbx
        jmp objtool_LBB24_640
objtool_LBB24_650:
        test byte[rbp - 80], 1
        je objtool_LBB24_652
        push 5
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        je objtool_LBB24_649
objtool_LBB24_652:
        mov rax, qword[rbp - 56]
        add rax, r13
        add rax, 44
        mov rcx, qword[rax - 12]
        push 4
        pop rdx
objtool_LBB24_653:
        mov edx, edx
        cmp rcx, rdx
        jbe objtool_LBB24_649
        mov rsi, qword[rbp - 48]
        mov rsi, qword[rsi + 8*rbx]
        mov esi, dword[rsi + rdx]
        add edx, 4
        cmp dword[r12 + 4*rsi], 0
        je objtool_LBB24_653
        mov dword[r12 + 4*rbx], 1
        mov eax, dword[rax]
        mov rcx, qword[rbp - 128]
        mov byte[rcx + rax], 1
        jmp objtool_LBB24_649
objtool_LBB24_656:
        mov r15, qword[names]
        mov r14d, dword[shstrings]
        mov rdi, qword[r15 + 8*r14]
        lea r12, [objtool_L_str_237]
        mov rsi, r12
        call same
        mov ecx, dword[sec_count]
        cmp eax, 1
        mov edx, 1048575
        sbb edx, 0
        cmp ecx, edx
        ja objtool_LBB24_13
        lea esi, [rcx + 1]
        mov dword[sec_count], esi
        mov dword[symtab], ecx
        test eax, eax
        je objtool_LBB24_706
        mov edx, esi
        mov esi, r14d
        jmp objtool_LBB24_707
objtool_LBB24_659:
        mov rax, qword[pad_to]
        sub rax, qword[rbp - 88]
        jbe objtool_LBB24_369
        mov ecx, dword[used]
        cmp rax, rcx
        jbe objtool_LBB24_369
        cmp rax, 67108865
        jae objtool_LBB24_709
        mov rdx, qword[result_bytes]
        mov sil, byte[gap_byte]
objtool_LBB24_663:
        cmp rax, rcx
        je objtool_LBB24_710
        mov byte[rdx + rcx], sil
        inc rcx
        jmp objtool_LBB24_663
objtool_LBB24_665:
        lea rax, [objtool_L_str_254]
        jmp objtool_LBB24_12
objtool_LBB24_666:
        cmp word[r8 + 16], 0
        jne objtool_LBB24_13
        push 8
objtool_LBB24_668:
        pop rax
        mov qword[rbp - 64], rax
        mov rax, qword[rbp - 64]
        mov esi, dword[r8 + rax + 4]
        mov eax, 67108864
        xor edx, edx
        div dword[rbp - 48]
        mov rcx, rsi
        mov qword[rbp - 56], rsi
        cmp esi, eax
        ja objtool_LBB24_13
        mov eax, dword[coff_header]
        mov qword[rbp - 88], rax
        mov ebx, dword[original_count]
        mov rax, qword[rbp - 64]
        mov eax, dword[r8 + rax]
        test rax, rax
        jne objtool_LBB24_672
        cmp dword[rbp - 56], 0
        jne objtool_LBB24_13
objtool_LBB24_672:
        mov ecx, dword[input_size]
        cmp ecx, eax
        jb objtool_LBB24_13
        mov rdx, qword[rbp - 56]
        imul edx, dword[rbp - 48]
        mov rsi, rcx
        sub rsi, rax
        cmp rsi, rdx
        jb objtool_LBB24_13
        imul edi, ebx, 40
        mov r9, qword[rbp - 88]
        add edi, r9d
        add edi, -40
        mov dword[rbp - 72], edi
        add r8, rax
        mov qword[rbp - 120], r8
        lea rdi, [r8 + rdx]
        mov qword[rbp - 112], rdi
        test rax, rax
        je objtool_LBB24_724
        cmp eax, dword[rbp - 72]
        jb objtool_LBB24_13
        lea edi, [rdx + 4]
        cmp rsi, rdi
        jb objtool_LBB24_13
        mov rsi, qword[rbp - 112]
        mov esi, dword[rsi]
        mov qword[rbp - 104], rsi
        cmp rsi, 4
        jb objtool_LBB24_13
        add eax, edx
        cmp ecx, eax
        jb objtool_LBB24_13
        sub rcx, rax
        cmp rcx, qword[rbp - 104]
        jb objtool_LBB24_13
        cmp dword[rbp - 104], 4
        jne objtool_LBB24_910
        push 4
        pop rax
        jmp objtool_LBB24_725
objtool_LBB24_682:
        cmp dword[rbp - 144], 0
        je objtool_LBB24_521
        push 64
        pop rdi
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB24_521
        mov ecx, dword[symtab]
        mov rax, rcx
        mov qword[rbp - 112], rcx
        test rcx, rcx
        je objtool_LBB24_1038
        mov rcx, qword[new_index]
        mov rax, qword[rbp - 112]
        mov qword[rbp - 56], rcx
        mov eax, dword[rcx + 4*rax]
        mov qword[rbp - 128], rax
        test rax, rax
        je objtool_LBB24_1038
        mov ecx, dword[add_count]
        mov rax, qword[new_sections]
        mov qword[rbp - 64], rax
        mov qword[rbp - 120], rcx
        test rcx, rcx
        je objtool_LBB24_743
        mov eax, dword[symcount]
        mov dword[rbp - 104], eax
        mov ebx, dword[sec_count]
        mov rax, qword[names]
        mov qword[rbp - 80], rax
        xor eax, eax
        mov qword[rbp - 72], rax
        lea rax, [objtool_L_str_279]
        mov qword[rbp - 96], rax
objtool_LBB24_688:
        mov rax, qword[rbp - 72]
        cmp rax, qword[rbp - 120]
        je objtool_LBB24_743
        imul rax, qword[rbp - 72], 48
        lea rdx, [additions]
        cmp qword[rax + rdx + 16], 0
        mov ecx, 0
        cmove ecx, dword[rbp - 104]
        mov dword[rax + rdx + 40], ecx
        and dword[rax + rdx + 36], 0
        mov r12, qword[rax + rdx + 8]
        test r12, r12
        je objtool_LBB24_705
        lea rcx, [additions]
        add rax, rcx
        add rax, 36
        mov qword[rbp - 88], rax
        mov dword[rbp - 48], 0
        push 1
        pop r13
objtool_LBB24_691:
        cmp r13, rbx
        jae objtool_LBB24_704
        mov rax, qword[rbp - 56]
        mov r14d, dword[rax + 4*r13]
        test r14, r14
        je objtool_LBB24_702
        mov edi, r13d
        call prefix_for
        mov rsi, r12
        test rax, rax
        je objtool_LBB24_696
        mov r15, rax
        mov rdi, r12
        mov rsi, rax
        call starts
        test eax, eax
        je objtool_LBB24_702
        mov rdi, r15
        call length
        mov esi, eax
        add rsi, r12
objtool_LBB24_696:
        mov rax, qword[rbp - 80]
        mov rdi, qword[rax + 8*r13]
        call same
        test eax, eax
        je objtool_LBB24_702
        cmp dword[rbp - 48], 0
        jne objtool_LBB24_741
        mov rax, r14
        shl rax, 6
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 16
        ja objtool_LBB24_703
        mov edx, 115074
        bt edx, ecx
        jae objtool_LBB24_703
objtool_LBB24_700:
        mov rcx, qword[rbp - 88]
        mov rcx, qword[rcx - 12]
        mov rdx, qword[rbp - 64]
        cmp rcx, qword[rdx + rax + 32]
        ja objtool_LBB24_741
        mov rax, qword[rbp - 88]
        mov dword[rax], r14d
        mov eax, r14d
        mov dword[rbp - 48], r14d
objtool_LBB24_702:
        inc r13
        jmp objtool_LBB24_691
objtool_LBB24_703:
        cmp ecx, 1879048193
        je objtool_LBB24_700
        jmp objtool_LBB24_741
objtool_LBB24_704:
        cmp dword[rbp - 48], 0
        je objtool_LBB24_742
objtool_LBB24_705:
        inc qword[rbp - 72]
        jmp objtool_LBB24_688
objtool_LBB24_706:
        lea edx, [rcx + 2]
        mov dword[sec_count], edx
objtool_LBB24_707:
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
        lea r8, [objtool_L_str_236]
        mov qword[r15 + 8*rcx], r8
        mov r8, qword[payload]
        lea r9, [prepare_additions.zero]
        mov qword[r8 + 8*rcx], r9
        test eax, eax
        jne objtool_LBB24_489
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
        mov qword[r15 + 8*rax], r12
        lea rsi, [objtool_L_str_239]
        mov qword[r8 + 8*rax], rsi
        jmp objtool_LBB24_489
objtool_LBB24_709:
        lea rax, [objtool_L_str_265]
        jmp objtool_LBB24_340
objtool_LBB24_710:
        mov dword[used], eax
        jmp objtool_LBB24_369
objtool_LBB24_711:
        movzx ecx, word[hdr+56]
        mov rax, qword[hdr+32]
        cmp dx, 2
        jne objtool_LBB24_716
        test cx, cx
        jne objtool_LBB24_714
        test rax, rax
        jne objtool_LBB24_13
objtool_LBB24_714:
        call load_addresses
        test eax, eax
        je objtool_LBB24_13
        and qword[hdr+32], 0
        and dword[hdr+54], 0
        xor eax, eax
        xor ecx, ecx
objtool_LBB24_716:
        test cx, cx
        jne objtool_LBB24_13
        test rax, rax
        jne objtool_LBB24_13
        mov eax, dword[shndx]
        mov ecx, dword[symtab]
        mov qword[rbp - 56], rcx
        test rax, rax
        je objtool_LBB24_800
        cmp qword[rbp - 56], 0
        je objtool_LBB24_13
        mov r8, qword[sections]
        mov rsi, rax
        shl rsi, 6
        mov rcx, qword[rbp - 56]
        cmp dword[r8 + rsi + 40], ecx
        jne objtool_LBB24_13
        mov ecx, dword[symcount]
        mov rdi, rcx
        shl rdi, 2
        mov rdx, rax
        cmp qword[r8 + rsi + 32], rdi
        jne objtool_LBB24_13
        jmp objtool_LBB24_802
objtool_LBB24_722:
        lea rax, [objtool_L_str_273]
        mov qword[rbp - 136], rax
objtool_LBB24_723:
        mov rax, qword[rbp - 136]
objtool_LBB24_1110:
        mov qword[transform_error], rax
        jmp objtool_LBB24_521
objtool_LBB24_724:
        xor eax, eax
objtool_LBB24_725:
        mov qword[rbp - 104], rax
objtool_LBB24_726:
        mov rax, qword[required]
        xor ecx, ecx
objtool_LBB24_727:
        cmp qword[rbp - 56], rcx
        je objtool_LBB24_729
        mov byte[rax + rcx], 0
        inc rcx
        jmp objtool_LBB24_727
objtool_LBB24_729:
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 56]
        lea rcx, [4*rcx]
        xor edx, edx
objtool_LBB24_730:
        cmp rcx, rdx
        je objtool_LBB24_732
        mov byte[rax + rdx], -1
        inc rdx
        jmp objtool_LBB24_730
objtool_LBB24_732:
        mov r14, qword[names]
        xor r12d, r12d
        push 1
        pop r13
        mov r15, qword[coff_index]
objtool_LBB24_733:
        cmp r13, rbx
        jae objtool_LBB24_737
        mov rdi, qword[r14 + 8*r13]
        call selected
        test eax, eax
        je objtool_LBB24_736
        inc r12d
        mov dword[r15 + 4*r13], r12d
objtool_LBB24_736:
        inc r13
        jmp objtool_LBB24_733
objtool_LBB24_737:
        test r12d, r12d
        je objtool_LBB24_13
        imul eax, r12d, 40
        mov dword[rbp - 144], eax
        mov rdi, qword[rbp - 88]
        add edi, eax
        push 1
        pop rsi
        mov qword[rbp - 88], rsi
        call reserve
        test eax, eax
        js objtool_LBB24_13
        mov r14, qword[result_bytes]
        mov rsi, qword[source_bytes]
        mov edx, dword[coff_header]
        mov rdi, r14
        call memcpy
        mov eax, r12d
        shr eax, 8
        cmp dword[rbp - 48], 20
        jne objtool_LBB24_817
        mov byte[r14 + 44], r12b
        mov byte[r14 + 45], al
        mov eax, r12d
        shr eax, 16
        mov byte[r14 + 46], al
        shr r12d, 24
        push 47
        pop rcx
        mov eax, r12d
        jmp objtool_LBB24_818
objtool_LBB24_741:
        lea rax, [objtool_L_str_278]
        mov qword[rbp - 96], rax
objtool_LBB24_742:
        mov rax, qword[rbp - 96]
        jmp objtool_LBB24_873
objtool_LBB24_743:
        mov eax, dword[strtab]
        mov rcx, qword[rbp - 56]
        mov edx, dword[rcx + 4*rax]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 112]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 80], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 168], rax
        and dword[rax], 0
        xor eax, eax
        mov r15, qword[new_symbols]
objtool_LBB24_744:
        cmp rax, 24
        je objtool_LBB24_746
        mov byte[r15 + rax], 0
        inc rax
        jmp objtool_LBB24_744
objtool_LBB24_746:
        mov eax, dword[used]
        shl rdx, 6
        mov rcx, qword[rbp - 64]
        mov qword[rbp - 176], rdx
        mov qword[rcx + rdx + 24], rax
        lea rdi, [objtool_L_str_239]
        call add_string
        test eax, eax
        js objtool_LBB24_521
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 176]
        add rax, rcx
        add rax, 24
        mov qword[rbp - 232], rax
        mov eax, dword[symcount]
        mov dword[rbp - 96], eax
        mov al, byte[all]
        mov byte[rbp - 136], al
        mov al, byte[locals]
        mov byte[rbp - 160], al
        mov al, byte[unused]
        mov byte[rbp - 240], al
        mov al, byte[temporary]
        mov byte[rbp - 248], al
        mov al, byte[debug]
        mov byte[rbp - 280], al
        mov rax, qword[required]
        mov qword[rbp - 192], rax
        mov al, byte[keep_files]
        mov byte[rbp - 184], al
        mov al, byte[keep_global]
        mov byte[rbp - 288], al
        mov al, byte[localize_hidden]
        mov byte[rbp - 146], al
        mov al, byte[weaken_all]
        mov byte[rbp - 145], al
        imul rax, qword[rbp - 120], 48
        mov qword[rbp - 48], rax
        push 1
        pop rax
        mov dword[rbp - 88], eax
        mov dword[rbp - 200], eax
objtool_LBB24_748:
        mov eax, dword[rbp - 88]
        cmp eax, dword[rbp - 96]
        jae objtool_LBB24_935
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 88]
        call symbol_name
        mov r13, rax
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB24_521
        mov r12, rax
        mov ecx, dword[rbp - 88]
        mov rax, rcx
        mov qword[rbp - 72], rcx
        imul rcx, rcx, 24
        mov rax, qword[rbp - 80]
        mov qword[rbp - 120], rcx
        mov bl, byte[rax + rcx + 4]
        cmp bl, 16
        setb al
        mov ecx, ebx
        and cl, 15
        mov byte[rbp - 104], cl
        and al, byte[rbp - 160]
        or al, byte[rbp - 136]
        mov byte[rbp - 216], 1
        test al, 1
        jne objtool_LBB24_762
        test byte[rbp - 240], 1
        je objtool_LBB24_754
        cmp bl, 16
        jb objtool_LBB24_762
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 120]
        cmp word[rax + rcx + 6], 0
        jne objtool_LBB24_757
        jmp objtool_LBB24_762
objtool_LBB24_754:
        cmp bl, 16
        setb al
        and al, byte[rbp - 248]
        cmp al, 1
        jne objtool_LBB24_757
        mov rdi, r12
        lea rsi, [objtool_L_str_268]
        call starts
        test eax, eax
        jne objtool_LBB24_762
        mov rdi, r12
        lea rsi, [objtool_L_str_274]
        call starts
        test eax, eax
        jne objtool_LBB24_762
objtool_LBB24_757:
        test byte[rbp - 280], 1
        je objtool_LBB24_761
        cmp byte[rbp - 104], 4
        je objtool_LBB24_762
        cmp bl, 15
        ja objtool_LBB24_761
        mov rdi, r12
        lea rsi, [objtool_L_str_275]
        call starts
        test eax, eax
        jne objtool_LBB24_762
objtool_LBB24_761:
        push 11
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne byte[rbp - 216]
objtool_LBB24_762:
        mov rax, qword[rbp - 192]
        mov rcx, qword[rbp - 72]
        mov bl, byte[rax + rcx]
        test bl, bl
        sete byte[rbp - 224]
        push 4
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne r14b
        je objtool_LBB24_764
        test bl, bl
        jne objtool_LBB24_521
objtool_LBB24_764:
        cmp byte[rbp - 104], 4
        sete al
        test byte[rbp - 184], al
        jne objtool_LBB24_766
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB24_789
objtool_LBB24_766:
        xor r14d, r14d
objtool_LBB24_767:
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 88]
        call symbol_section
        test eax, eax
        je objtool_LBB24_769
        mov eax, eax
        mov rcx, qword[rbp - 56]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB24_771
objtool_LBB24_769:
        test r14d, r14d
        jne objtool_LBB24_771
        mov rdi, r13
        call reserve_name
        mov bl, 1
        test eax, eax
        jne objtool_LBB24_773
        jmp objtool_LBB24_521
objtool_LBB24_771:
        test bl, bl
        jne objtool_LBB24_521
        xor ebx, ebx
objtool_LBB24_773:
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 120]
        add rax, rcx
        add rax, 4
        mov qword[rbp - 104], rax
        xor r14d, r14d
objtool_LBB24_774:
        cmp qword[rbp - 48], r14
        je objtool_LBB24_781
        test bl, bl
        je objtool_LBB24_777
        lea rax, [additions]
        mov rsi, qword[r14 + rax]
        mov rdi, r12
        call same
        test eax, eax
        jne objtool_LBB24_872
objtool_LBB24_777:
        lea rax, [additions]
        cmp dword[r14 + rax + 40], 0
        jne objtool_LBB24_780
        lea rax, [additions]
        mov rsi, qword[r14 + rax + 16]
        mov rdi, r13
        call same
        test eax, eax
        je objtool_LBB24_780
        lea rax, [additions]
        mov ecx, dword[rbp - 88]
        mov dword[r14 + rax + 40], ecx
objtool_LBB24_780:
        add r14, 48
        jmp objtool_LBB24_774
objtool_LBB24_781:
        test bl, bl
        je objtool_LBB24_788
        mov rax, qword[rbp - 104]
        movzx eax, byte[rax]
        mov r14d, eax
        shr r14d, 4
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 120]
        movzx ecx, word[rcx + rdx + 6]
        test cx, cx
        je objtool_LBB24_797
        cmp cx, -14
        je objtool_LBB24_797
        mov ecx, eax
        and ecx, 15
        cmp ecx, 4
        je objtool_LBB24_797
        cmp ecx, 3
        je objtool_LBB24_797
        cmp al, 15
        ja objtool_LBB24_790
        push 8
        pop rdi
        mov rsi, r12
        call find_rule
        xor ebx, ebx
        test rax, rax
        setne bl
        jmp objtool_LBB24_798
objtool_LBB24_788:
        mov rax, qword[rbp - 168]
        mov rcx, qword[rbp - 72]
        and dword[rax + 4*rcx], 0
        jmp objtool_LBB24_799
objtool_LBB24_789:
        mov al, byte[rbp - 224]
        and al, byte[rbp - 216]
        or r14b, al
        movzx r14d, r14b
        jmp objtool_LBB24_767
objtool_LBB24_790:
        lea eax, [r14 - 1]
        cmp eax, 1
        ja objtool_LBB24_797
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 120]
        mov r13b, byte[rax + rcx + 5]
        push 7
        pop rdi
        mov rsi, r12
        call find_rule
        xor ebx, ebx
        test rax, rax
        jne objtool_LBB24_798
        test byte[rbp - 288], 1
        je objtool_LBB24_794
        push 9
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB24_798
objtool_LBB24_794:
        and r13b, 3
        dec r13b
        cmp r13b, 2
        setb al
        and al, byte[rbp - 146]
        mov ecx, eax
        or cl, byte[rbp - 145]
        test cl, 1
        je objtool_LBB24_796
        xor al, 1
        movzx ebx, al
        add ebx, ebx
        jmp objtool_LBB24_798
objtool_LBB24_796:
        push 10
        pop rdi
        mov rsi, r12
        call find_rule
        push 2
        pop rcx
        mov ebx, ecx
        test rax, rax
        jne objtool_LBB24_798
objtool_LBB24_797:
        mov ebx, r14d
objtool_LBB24_798:
        lea eax, [rbx + 1]
        mov rcx, qword[rbp - 168]
        mov rdx, qword[rbp - 72]
        mov dword[rcx + 4*rdx], eax
        cmp ebx, 1
        adc dword[rbp - 200], 0
objtool_LBB24_799:
        inc dword[rbp - 88]
        jmp objtool_LBB24_748
objtool_LBB24_800:
        cmp qword[rbp - 56], 0
        je objtool_LBB24_874
        mov ecx, dword[symcount]
        mov r8, qword[sections]
        xor edx, edx
objtool_LBB24_802:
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
objtool_LBB24_803:
        xor r15d, r15d
        cmp ecx, r11d
        je objtool_LBB24_875
        test rax, rax
        je objtool_LBB24_806
        mov rbx, qword[rsi + 8*rdx]
        mov r14d, r9d
        mov r15d, dword[rbx + r14]
objtool_LBB24_806:
        mov ebx, r11d
        imul rbx, rbx, 24
        lea r14, [rdi + rbx]
        mov r14d, dword[r14]
        cmp qword[r8], r14
        jbe objtool_LBB24_13
        movzx ebx, word[rdi + rbx + 6]
        test r11d, r11d
        jne objtool_LBB24_809
        test bx, bx
        jne objtool_LBB24_13
objtool_LBB24_809:
        cmp ebx, 65535
        je objtool_LBB24_814
        test r15d, r15d
        jne objtool_LBB24_13
        lea r14d, [rbx + 13]
        cmp r14w, -3
        ja objtool_LBB24_816
        cmp bx, -257
        ja objtool_LBB24_13
        cmp r10d, ebx
        ja objtool_LBB24_816
        jmp objtool_LBB24_13
objtool_LBB24_814:
        cmp r15d, 65280
        jb objtool_LBB24_13
        cmp r15d, r10d
        jae objtool_LBB24_13
objtool_LBB24_816:
        inc r11d
        add r9d, 4
        jmp objtool_LBB24_803
objtool_LBB24_817:
        mov byte[r14 + 2], r12b
        push 3
        pop rcx
objtool_LBB24_818:
        mov byte[r14 + rcx], al
        lea rax, [objtool_L_str_266]
        mov qword[rbp - 136], rax
objtool_LBB24_819:
        mov r12d, dword[original_count]
        cmp qword[rbp - 88], r12
        jae objtool_LBB24_911
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 88]
        mov r13d, dword[rax + 4*rcx]
        test r13d, r13d
        je objtool_LBB24_854
        mov rdi, qword[source_bytes]
        mov r15d, dword[coff_header]
        lea rax, [rdi + r15]
        imul ecx, dword[rbp - 88], 40
        mov rdx, 4294967296
        add ecx, edx
        add ecx, -40
        and ecx, -8
        cmp word[rcx + rax + 34], 0
        jne objtool_LBB24_13
        lea rdx, [rax + rcx]
        mov ebx, dword[rcx + rax + 36]
        mov esi, dword[input_size]
        mov qword[rbp - 96], rdx
        mov ecx, dword[rbp - 72]
        lea r8, [rbp - 272]
        lea r9, [rbp - 560]
        call relocation_table
        test eax, eax
        je objtool_LBB24_13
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
        jne objtool_LBB24_826
        test r14, r14
        je objtool_LBB24_826
        cmp dword[r14 + 24], 0
        mov r12, r14
        mov eax, 0
        cmovs r12, rax
        jmp objtool_LBB24_827
objtool_LBB24_826:
        test r14, r14
        je objtool_LBB24_828
objtool_LBB24_827:
        mov rax, qword[r14 + 16]
        mov rcx, qword[rbp - 88]
        mov rdx, qword[rbp - 128]
        mov qword[rdx + 8*rcx], rax
objtool_LBB24_828:
        add r15, qword[result_bytes]
        imul edi, r13d, 40
        add edi, -40
        add rdi, r15
        mov r15, rdi
        mov rsi, qword[rbp - 96]
        push 40
        pop rdx
        call memcpy
        xor eax, eax
objtool_LBB24_829:
        cmp rax, 16
        je objtool_LBB24_831
        mov rcx, r15
        mov byte[r15 + rax + 20], 0
        inc rax
        jmp objtool_LBB24_829
objtool_LBB24_831:
        test r12, r12
        je objtool_LBB24_837
        mov eax, dword[r12 + 28]
        test al, al
        jns objtool_LBB24_834
        mov ecx, eax
        and ecx, 96
        jne objtool_LBB24_940
objtool_LBB24_834:
        mov rcx, qword[sections]
        mov rdx, qword[rbp - 88]
        shl rdx, 6
        cmp qword[rcx + rdx + 32], 0
        je objtool_LBB24_836
        mov ecx, eax
        xor cl, bl
        js objtool_LBB24_940
objtool_LBB24_836:
        and ebx, 234878751
        or ebx, eax
        mov rax, r15
        mov dword[r15 + 36], ebx
objtool_LBB24_837:
        cmp byte[extract_symbol], 1
        jne objtool_LBB24_839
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
        jmp objtool_LBB24_847
objtool_LBB24_839:
        test bl, bl
        js objtool_LBB24_846
        mov rax, qword[sections]
        mov r12, qword[rbp - 88]
        shl r12, 6
        mov rdi, qword[rax + r12 + 32]
        test rdi, rdi
        je objtool_LBB24_846
        mov eax, dword[rbp - 72]
        mov rcx, qword[rbp - 96]
        cmp dword[rcx + 20], eax
        jb objtool_LBB24_13
        call byte_size
        mov r14d, eax
        mov edi, eax
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB24_13
        mov rcx, r15
        mov dword[r15 + 16], r14d
        test r14d, r14d
        je objtool_LBB24_845
        mov rcx, r15
        mov dword[r15 + 20], eax
objtool_LBB24_845:
        mov edi, eax
        add rdi, qword[result_bytes]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 88]
        mov rsi, qword[rax + 8*rcx]
        mov rax, qword[sections]
        mov edx, dword[rax + r12 + 32]
        call copy_bytes
        mov al, byte[extract_symbol]
        jmp objtool_LBB24_847
objtool_LBB24_846:
        xor eax, eax
objtool_LBB24_847:
        mov cl, byte[all]
        not cl
        or cl, al
        test cl, 1
        je objtool_LBB24_853
        mov ecx, dword[rbp - 560]
        mov qword[rbp - 128], rcx
        test ecx, ecx
        je objtool_LBB24_853
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        jne objtool_LBB24_939
        test bl, bl
        js objtool_LBB24_13
        test al, 1
        je objtool_LBB24_855
        mov r12d, dword[rbp - 272]
        add r12, qword[source_bytes]
        mov al, 2
        jmp objtool_LBB24_857
objtool_LBB24_853:
        mov rcx, r15
        mov byte[r15 + 36], bl
        mov byte[rcx + 37], bh
        mov eax, ebx
        shr eax, 16
        mov byte[r15 + 38], al
        shr ebx, 24
        and bl, -2
        mov byte[r15 + 39], bl
objtool_LBB24_854:
        inc qword[rbp - 88]
        jmp objtool_LBB24_819
objtool_LBB24_855:
        shr ebx, 24
        and ebx, 1
        mov rax, qword[rbp - 128]
        lea r13d, [rax + rbx]
        imul rdi, r13, 10
        push 2
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB24_13
        mov r14d, eax
        mov edi, eax
        add rdi, qword[result_bytes]
        mov r12d, dword[rbp - 272]
        add r12, qword[source_bytes]
        imul eax, ebx, 10
        mov rsi, r12
        sub rsi, rax
        imul edx, r13d, 10
        call memcpy
        mov dword[r15 + 24], r14d
        mov rax, qword[rbp - 96]
        movzx eax, word[rax + 32]
        mov word[r15 + 32], ax
        mov al, byte[extract_symbol]
        and al, 1
        inc al
objtool_LBB24_857:
        mov rcx, qword[sections]
        mov rdx, qword[rbp - 88]
        shl rdx, 6
        add rcx, rdx
        add rcx, 32
        mov rdx, qword[required]
        imul rsi, qword[rbp - 128], 10
        xor edi, edi
objtool_LBB24_858:
        cmp rsi, rdi
        je objtool_LBB24_854
        mov r8d, edi
        and r8d, -2
        movzx r10d, word[r12 + r8 + 8]
        test r10d, r10d
        je objtool_LBB24_871
        mov r9d, dword[r12 + r8 + 4]
        push 8
        pop r11
        cmp r10d, 1
        je objtool_LBB24_867
        cmp r10d, 10
        je objtool_LBB24_865
        cmp r10d, 15
        jne objtool_LBB24_866
        test rdi, rdi
        je objtool_LBB24_13
        cmp word[r12 + r8 - 2], 14
        je objtool_LBB24_871
        jmp objtool_LBB24_13
objtool_LBB24_865:
        push 2
        pop r11
        jmp objtool_LBB24_867
objtool_LBB24_866:
        xor r11d, r11d
        cmp r10w, 12
        setne r11b
        lea r11, [r11 + 2*r11]
        inc r11
objtool_LBB24_867:
        cmp r9d, dword[rbp - 56]
        jae objtool_LBB24_13
        cmp r10w, 16
        ja objtool_LBB24_13
        mov r8d, dword[r12 + r8]
        add r11, r8
        cmp r11, qword[rcx]
        ja objtool_LBB24_13
        mov byte[rdx + r9], al
objtool_LBB24_871:
        add rdi, 10
        jmp objtool_LBB24_858
objtool_LBB24_872:
        lea rax, [objtool_L_str_276]
objtool_LBB24_873:
        mov qword[add_error], rax
        jmp objtool_LBB24_521
objtool_LBB24_874:
        mov r15b, 1
objtool_LBB24_875:
        cmp dword[output_format], 1
        je objtool_LBB24_343
        mov eax, dword[sec_count]
        mov rcx, qword[sections]
        mov qword[rbp - 48], rcx
        mov ecx, dword[symcount]
        mov qword[rbp - 104], rcx
        mov qword[rbp - 64], rax
        lea eax, [4*rax]
        mov qword[rbp - 96], rax
        mov rax, qword[payload]
        mov qword[rbp - 120], rax
        mov eax, dword[strtab]
        mov qword[rbp - 128], rax
        mov rax, qword[names]
        mov qword[rbp - 144], rax
        mov rax, qword[group_of]
        mov qword[rbp - 72], rax
        push 1
        pop r12
objtool_LBB24_877:
        cmp r12, qword[rbp - 64]
        jae objtool_LBB24_961
        mov rax, r12
        shl rax, 6
        mov rcx, qword[rbp - 48]
        cmp dword[rcx + rax + 4], 17
        jne objtool_LBB24_909
        test r15b, r15b
        jne objtool_LBB24_13
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        cmp dword[rdx + rax + 40], ecx
        jne objtool_LBB24_13
        mov rcx, qword[rbp - 48]
        mov esi, dword[rcx + rax + 44]
        test rsi, rsi
        je objtool_LBB24_13
        cmp esi, dword[rbp - 104]
        jae objtool_LBB24_13
        mov rcx, qword[rbp - 48]
        mov r13, qword[rcx + rax + 32]
        cmp r13, 8
        jb objtool_LBB24_13
        cmp r13, qword[rbp - 96]
        ja objtool_LBB24_13
        mov ecx, r13d
        and ecx, 3
        jne objtool_LBB24_13
        mov rcx, qword[rbp - 48]
        cmp qword[rcx + rax + 56], 4
        jne objtool_LBB24_13
        mov rcx, qword[rbp - 48]
        cmp qword[rcx + rax + 48], 4
        jne objtool_LBB24_13
        mov rcx, qword[rbp - 48]
        test byte[rcx + rax + 24], 3
        jne objtool_LBB24_13
        mov rcx, qword[rbp - 48]
        cmp qword[rcx + rax + 8], 0
        jne objtool_LBB24_13
        mov rax, qword[rbp - 120]
        mov rax, qword[rax + 8*r12]
        mov qword[rbp - 112], rax
        cmp dword[rax], 1
        ja objtool_LBB24_13
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 120]
        mov r14, qword[rcx + 8*rax]
        imul rbx, rsi, 24
        mov rdi, r14
        call symbol_section
        mov dl, byte[r14 + rbx + 4]
        and dl, 15
        cmp dl, 4
        je objtool_LBB24_13
        mov ecx, eax
        cmp eax, dword[rbp - 64]
        jae objtool_LBB24_895
        cmp r12, rcx
        je objtool_LBB24_895
        mov rsi, rcx
        shl rsi, 6
        mov rdi, qword[rbp - 48]
        cmp dword[rdi + rsi + 4], 17
        je objtool_LBB24_13
objtool_LBB24_895:
        add r14, rbx
        mov rsi, qword[rbp - 120]
        mov rdi, qword[rbp - 128]
        mov rsi, qword[rsi + 8*rdi]
        mov edi, dword[r14]
        cmp byte[rsi + rdi], 0
        jne objtool_LBB24_900
        cmp dl, 3
        jne objtool_LBB24_13
        test eax, eax
        je objtool_LBB24_13
        cmp eax, dword[rbp - 64]
        jae objtool_LBB24_13
        mov rax, qword[rbp - 144]
        mov rax, qword[rax + 8*rcx]
        cmp byte[rax], 0
        je objtool_LBB24_13
objtool_LBB24_900:
        push 4
        pop rax
objtool_LBB24_901:
        mov eax, eax
        cmp r13, rax
        jbe objtool_LBB24_909
        mov rcx, qword[rbp - 112]
        mov ecx, dword[rcx + rax]
        cmp ecx, dword[rbp - 64]
        jae objtool_LBB24_13
        cmp r12, rcx
        jae objtool_LBB24_13
        mov rdx, qword[rbp - 72]
        cmp dword[rdx + 4*rcx], 0
        jne objtool_LBB24_13
        mov rdx, rcx
        shl rdx, 6
        mov rsi, qword[rbp - 48]
        mov edx, dword[rsi + rdx + 4]
        cmp edx, 18
        ja objtool_LBB24_907
        mov esi, 393228
        bt esi, edx
        jb objtool_LBB24_13
objtool_LBB24_907:
        cmp edx, 1879002115
        je objtool_LBB24_13
        mov rdx, qword[rbp - 72]
        mov dword[rdx + 4*rcx], r12d
        add eax, 4
        jmp objtool_LBB24_901
objtool_LBB24_909:
        inc r12
        jmp objtool_LBB24_877
objtool_LBB24_910:
        mov rax, qword[rbp - 104]
        dec eax
        mov rcx, qword[rbp - 112]
        cmp byte[rcx + rax], 0
        jne objtool_LBB24_13
        jmp objtool_LBB24_726
objtool_LBB24_911:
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
        mov qword[rbp - 96], rcx
        mov cl, byte[all]
        mov byte[rbp - 192], cl
        mov qword[rbp - 72], rdx
        lea rcx, [rdx + 1]
        xor edx, edx
objtool_LBB24_912:
        cmp dword[rbp - 56], edx
        jbe objtool_LBB24_967
        mov esi, edx
        mov rdi, qword[rbp - 48]
        imul esi, edi
        add rsi, qword[rbp - 120]
        cmp rdi, 20
        jne objtool_LBB24_915
        mov r8d, dword[rsi + 12]
        jmp objtool_LBB24_916
objtool_LBB24_915:
        movzx r8d, word[rsi + 12]
objtool_LBB24_916:
        mov rdi, qword[rbp - 88]
        movzx edi, byte[rsi + rdi]
        mov r9, qword[rbp - 56]
        sub r9d, edx
        cmp r9d, edi
        jbe objtool_LBB24_13
        cmp r8d, r12d
        jb objtool_LBB24_919
        cmp r8d, ebx
        jb objtool_LBB24_13
objtool_LBB24_919:
        test al, 1
        je objtool_LBB24_925
        mov r9d, edx
        mov r10, qword[rbp - 72]
        cmp byte[r10 + r9], 2
        jne objtool_LBB24_922
        mov r10, qword[rbp - 72]
        mov byte[r10 + r9], 0
objtool_LBB24_922:
        add r9, rcx
        mov r10d, edi
        xor r11d, r11d
objtool_LBB24_923:
        cmp r10, r11
        je objtool_LBB24_925
        cmp byte[r9 + r11], 0
        lea r11, [r11 + 1]
        je objtool_LBB24_923
        jmp objtool_LBB24_13
objtool_LBB24_925:
        mov r9, qword[rbp - 96]
        cmp byte[rsi + r9], 105
        jne objtool_LBB24_934
        test r8d, r8d
        jne objtool_LBB24_934
        cmp dword[rsi + 8], 0
        jne objtool_LBB24_934
        cmp edi, 1
        jne objtool_LBB24_13
        mov r8, qword[rbp - 48]
        mov r8d, dword[rsi + r8]
        cmp r8d, dword[rbp - 56]
        jae objtool_LBB24_13
        cmp r8d, edx
        je objtool_LBB24_13
        mov r9, qword[rbp - 48]
        mov esi, dword[rsi + r9 + 4]
        add esi, -5
        cmp esi, -4
        jb objtool_LBB24_13
        test byte[rbp - 192], 1
        jne objtool_LBB24_934
        mov rsi, qword[rbp - 72]
        mov byte[rsi + r8], 1
objtool_LBB24_934:
        add edx, edi
        inc edx
        jmp objtool_LBB24_912
objtool_LBB24_935:
        xor eax, eax
objtool_LBB24_936:
        cmp qword[rbp - 48], rax
        je objtool_LBB24_941
        lea rcx, [additions]
        cmp dword[rax + rcx + 40], 0
        je objtool_LBB24_960
        lea rcx, [additions]
        cmp dword[rax + rcx + 32], 16
        adc dword[rbp - 200], 0
        add rax, 48
        jmp objtool_LBB24_936
objtool_LBB24_939:
        lea rax, [objtool_L_str_267]
        mov qword[rbp - 136], rax
objtool_LBB24_940:
        mov rax, qword[rbp - 136]
        jmp objtool_LBB24_340
objtool_LBB24_941:
        xor eax, eax
        mov qword[rbp - 88], rax
        push 1
        pop rax
        mov r12d, eax
        mov r13d, dword[rbp - 200]
        mov ebx, eax
objtool_LBB24_942:
        cmp r12d, dword[rbp - 96]
        ja objtool_LBB24_1034
        xor r14d, r14d
objtool_LBB24_944:
        cmp qword[rbp - 48], r14
        je objtool_LBB24_949
        lea rax, [additions]
        cmp dword[r14 + rax + 40], r12d
        jne objtool_LBB24_948
        lea rax, [additions]
        mov rdi, qword[r14 + rax]
        call add_string
        test eax, eax
        js objtool_LBB24_521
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
objtool_LBB24_948:
        add r14, 48
        jmp objtool_LBB24_944
objtool_LBB24_949:
        cmp r12d, dword[rbp - 96]
        je objtool_LBB24_959
        mov ecx, r12d
        mov rax, qword[rbp - 168]
        mov qword[rbp - 72], rcx
        mov r14d, dword[rax + 4*rcx]
        test r14d, r14d
        je objtool_LBB24_959
        imul rax, qword[rbp - 72], 24
        mov rdi, qword[rbp - 80]
        mov cl, byte[rdi + rax + 4]
        mov byte[rbp - 136], cl
        mov cl, byte[rdi + rax + 5]
        mov byte[rbp - 104], cl
        movzx ecx, word[rdi + rax + 6]
        mov dword[rbp - 120], ecx
        movups xmm0, dqword[rdi + rax + 8]
        movaps dqword[rbp - 560], xmm0
        mov esi, r12d
        call symbol_section
        test eax, eax
        je objtool_LBB24_953
        mov eax, eax
        mov rcx, qword[rbp - 56]
        mov ecx, dword[rcx + 4*rax]
        cmp ecx, 65280
        mov eax, 65535
        cmovae ecx, eax
        mov dword[rbp - 120], ecx
        mov rax, qword[rbp - 88]
        push 1
        pop rcx
        cmovae eax, ecx
        mov qword[rbp - 88], rax
objtool_LBB24_953:
        mov rdi, qword[rbp - 80]
        mov esi, r12d
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB24_521
        cmp byte[rax], 0
        je objtool_LBB24_956
        mov rdi, rax
        call add_string
        jmp objtool_LBB24_957
objtool_LBB24_956:
        mov rax, qword[rbp - 232]
        mov eax, dword[rax]
objtool_LBB24_957:
        test eax, eax
        js objtool_LBB24_521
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
        mov al, byte[rbp - 104]
        mov byte[r15 + rsi + 5], al
        mov eax, dword[rbp - 120]
        mov word[r15 + rsi + 6], ax
        movaps xmm0, dqword[rbp - 560]
        movups dqword[r15 + rsi + 8], xmm0
        mov rax, qword[rbp - 168]
        mov rcx, qword[rbp - 72]
        mov dword[rax + 4*rcx], edi
        mov ebx, edx
objtool_LBB24_959:
        inc r12d
        jmp objtool_LBB24_942
objtool_LBB24_960:
        lea rax, [objtool_L_str_277]
        jmp objtool_LBB24_873
objtool_LBB24_961:
        mov rax, qword[rbp - 48]
        add rax, 68
        push 1
        pop rcx
objtool_LBB24_962:
        cmp rcx, qword[rbp - 64]
        jae objtool_LBB24_1009
        mov rdx, qword[rbp - 72]
        mov edx, dword[rdx + 4*rcx]
        test edx, edx
        setne sil
        test byte[rax + 5], 2
        sete dil
        cmp dil, sil
        je objtool_LBB24_13
        cmp dword[rax], 4
        jne objtool_LBB24_966
        mov esi, dword[rax + 40]
        mov rdi, qword[rbp - 72]
        cmp edx, dword[rdi + 4*rsi]
        jne objtool_LBB24_13
objtool_LBB24_966:
        inc rcx
        add rax, 64
        jmp objtool_LBB24_962
objtool_LBB24_967:
        mov al, byte[debug]
        mov byte[rbp - 248], al
        mov al, byte[unused]
        mov cl, byte[locals]
        mov byte[rbp - 146], al
        or cl, al
        mov byte[rbp - 145], cl
        mov al, byte[temporary]
        mov byte[rbp - 201], al
        mov al, byte[keep_files]
        mov byte[rbp - 232], al
        mov rax, qword[coff_index]
        mov qword[rbp - 280], rax
        xor eax, eax
        mov qword[rbp - 128], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 288], rax
        xor eax, eax
        mov qword[rbp - 176], rax
objtool_LBB24_968:
        mov rax, qword[rbp - 128]
        cmp eax, dword[rbp - 56]
        jae objtool_LBB24_1031
        mov r14, qword[rbp - 128]
        mov rax, qword[rbp - 48]
        imul r14d, eax
        add r14, qword[rbp - 120]
        cmp rax, 20
        jne objtool_LBB24_971
        mov eax, dword[r14 + 12]
        jmp objtool_LBB24_972
objtool_LBB24_971:
        movzx eax, word[r14 + 12]
objtool_LBB24_972:
        mov dword[rbp - 136], eax
        mov rax, qword[rbp - 96]
        movzx eax, byte[r14 + rax]
        mov dword[rbp - 160], eax
        mov rax, qword[rbp - 88]
        movzx eax, byte[r14 + rax]
        mov qword[rbp - 184], rax
        mov rdi, r14
        mov rsi, qword[rbp - 112]
        mov rdx, qword[rbp - 104]
        lea rcx, [rbp - 560]
        call coff_symbol
        mov qword[rbp - 168], rax
        test rax, rax
        je objtool_LBB24_13
        mov rdi, qword[rbp - 168]
        call output_name
        test rax, rax
        je objtool_LBB24_13
        mov r15, rax
        mov al, 1
        mov dword[rbp - 200], eax
        test byte[rbp - 192], 1
        jne objtool_LBB24_986
        test byte[rbp - 248], 1
        je objtool_LBB24_978
        cmp dword[rbp - 160], 103
        je objtool_LBB24_986
        cmp dword[rbp - 136], ebx
        je objtool_LBB24_986
objtool_LBB24_978:
        cmp dword[rbp - 160], 2
        je objtool_LBB24_983
        cmp dword[rbp - 160], 105
        je objtool_LBB24_983
        test byte[rbp - 145], 1
        jne objtool_LBB24_986
        test byte[rbp - 201], 1
        je objtool_LBB24_983
        mov rdi, r15
        lea rsi, [objtool_L_str_268]
        call starts
        test eax, eax
        jne objtool_LBB24_986
objtool_LBB24_983:
        cmp dword[rbp - 136], 0
        sete al
        and al, byte[rbp - 146]
        cmp al, 1
        jne objtool_LBB24_985
        cmp dword[r14 + 8], 0
        sete al
        mov dword[rbp - 200], eax
        jmp objtool_LBB24_986
objtool_LBB24_985:
        mov dword[rbp - 200], 0
objtool_LBB24_986:
        mov ecx, dword[rbp - 128]
        mov rax, qword[rbp - 72]
        mov qword[rbp - 224], rcx
        mov al, byte[rax + rcx]
        mov byte[rbp - 216], al
        test al, al
        sete byte[rbp - 240]
        push 4
        pop rdi
        mov rsi, r15
        call find_rule
        test rax, rax
        setne r13b
        je objtool_LBB24_988
        cmp byte[rbp - 216], 0
        jne objtool_LBB24_13
objtool_LBB24_988:
        cmp dword[rbp - 160], 103
        sete al
        test byte[rbp - 232], al
        jne objtool_LBB24_990
        push 5
        pop rdi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB24_1008
objtool_LBB24_990:
        xor eax, eax
objtool_LBB24_991:
        cmp dword[rbp - 136], 0
        je objtool_LBB24_994
        cmp dword[rbp - 136], r12d
        jae objtool_LBB24_994
        mov ecx, dword[rbp - 136]
        mov rdx, qword[rbp - 280]
        cmp dword[rdx + 4*rcx], 0
        je objtool_LBB24_995
objtool_LBB24_994:
        test eax, eax
        je objtool_LBB24_996
objtool_LBB24_995:
        cmp byte[rbp - 216], 0
        je objtool_LBB24_1007
        jmp objtool_LBB24_13
objtool_LBB24_996:
        mov rdi, qword[rbp - 168]
        call reserve_name
        test eax, eax
        je objtool_LBB24_13
        cmp dword[rbp - 184], 0
        je objtool_LBB24_1006
        cmp byte[rbp - 160], 103
        je objtool_LBB24_1006
        cmp dword[rbp - 136], r12d
        jae objtool_LBB24_1003
        cmp dword[rbp - 136], 0
        je objtool_LBB24_1003
        cmp byte[rbp - 160], 3
        jne objtool_LBB24_1003
        cmp byte[rbp - 184], 1
        je objtool_LBB24_1006
objtool_LBB24_1003:
        cmp dword[rbp - 136], 0
        jne objtool_LBB24_13
        cmp byte[rbp - 160], 105
        jne objtool_LBB24_13
        cmp dword[r14 + 8], 0
        jne objtool_LBB24_13
objtool_LBB24_1006:
        mov rax, qword[rbp - 176]
        mov rcx, qword[rbp - 288]
        mov rdx, qword[rbp - 224]
        mov dword[rcx + 4*rdx], eax
        mov rcx, qword[rbp - 184]
        add eax, ecx
        inc eax
        mov qword[rbp - 176], rax
objtool_LBB24_1007:
        mov rax, qword[rbp - 128]
        mov rcx, qword[rbp - 184]
        add eax, ecx
        inc eax
        mov qword[rbp - 128], rax
        jmp objtool_LBB24_968
objtool_LBB24_1008:
        mov al, byte[rbp - 240]
        and al, byte[rbp - 200]
        or r13b, al
        movzx eax, r13b
        jmp objtool_LBB24_991
objtool_LBB24_1009:
        push 1
        pop rax
        mov qword[rbp - 72], rax
        mov rax, qword[prior_size]
        mov qword[rbp - 128], rax
objtool_LBB24_1010:
        mov rax, qword[rbp - 72]
        cmp rax, qword[rbp - 64]
        jae objtool_LBB24_343
        mov rax, qword[rbp - 72]
        shl rax, 6
        mov rcx, qword[rbp - 48]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 4
        je objtool_LBB24_1019
        cmp ecx, 1879002115
        jne objtool_LBB24_1029
        test r15b, r15b
        jne objtool_LBB24_13
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        cmp dword[rdx + rax + 40], ecx
        jne objtool_LBB24_13
        mov rcx, qword[rbp - 120]
        mov rdx, qword[rbp - 72]
        mov r14, qword[rcx + 8*rdx]
        mov qword[rbp - 272], r14
        mov rcx, qword[rbp - 48]
        add r14, qword[rcx + rax + 32]
objtool_LBB24_1016:
        cmp qword[rbp - 272], r14
        jae objtool_LBB24_1029
        lea rdi, [rbp - 272]
        mov rsi, r14
        call addrsig_next
        test eax, eax
        je objtool_LBB24_13
        cmp eax, dword[rbp - 104]
        jb objtool_LBB24_1016
        jmp objtool_LBB24_13
objtool_LBB24_1019:
        test r15b, r15b
        jne objtool_LBB24_13
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        cmp dword[rdx + rax + 40], ecx
        jne objtool_LBB24_13
        mov rsi, qword[rbp - 48]
        mov ecx, dword[rsi + rax + 44]
        mov rdx, rcx
        shl rdx, 6
        mov edx, dword[rsi + rdx + 4]
        cmp edx, 16
        ja objtool_LBB24_1030
        mov esi, 114946
        bt esi, edx
        jae objtool_LBB24_1030
objtool_LBB24_1023:
        mov rdx, qword[rbp - 128]
        mov rcx, qword[rdx + 8*rcx]
        mov qword[rbp - 96], rcx
        mov rcx, qword[rbp - 120]
        mov rdx, qword[rbp - 72]
        mov r12, qword[rcx + 8*rdx]
        mov rcx, qword[rbp - 48]
        mov rax, qword[rcx + rax + 32]
        xor r13d, r13d
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov qword[rbp - 112], rax
objtool_LBB24_1024:
        mov r13d, r13d
        cmp qword[rbp - 112], r13
        jbe objtool_LBB24_1029
        imul rbx, r13, 24
        mov r14, qword[r12 + rbx + 8]
        mov edi, r14d
        call reloc_width
        shr r14, 32
        cmp r14, qword[rbp - 104]
        jae objtool_LBB24_13
        mov rcx, qword[rbp - 96]
        sub rcx, qword[r12 + rbx]
        jb objtool_LBB24_13
        inc r13d
        cmp eax, 67108864
        ja objtool_LBB24_1024
        mov eax, eax
        cmp rcx, rax
        jae objtool_LBB24_1024
        jmp objtool_LBB24_13
objtool_LBB24_1029:
        inc qword[rbp - 72]
        jmp objtool_LBB24_1010
objtool_LBB24_1030:
        cmp edx, 1879048193
        je objtool_LBB24_1023
        jmp objtool_LBB24_13
objtool_LBB24_1031:
        cmp dword[stride], 0
        je objtool_LBB24_1209
        cmp dword[rbp - 176], 0
        je objtool_LBB24_1209
        lea rax, [objtool_L_str_269]
        jmp objtool_LBB24_340
objtool_LBB24_1034:
        mov eax, dword[used]
        mov rcx, qword[rbp - 232]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 176]
        mov qword[rcx + rdx + 32], rax
        imul eax, r13d, 24
        mov rdx, qword[rbp - 128]
        shl rdx, 6
        mov qword[rcx + rdx + 32], rax
        mov eax, dword[rbp - 200]
        mov dword[rcx + rdx + 44], eax
        cmp dword[rbp - 88], 0
        je objtool_LBB24_1038
        mov eax, dword[shndx]
        test rax, rax
        je objtool_LBB24_521
        mov rcx, qword[rbp - 144]
        cmp ecx, dword[sec_count]
        jae objtool_LBB24_521
        mov rcx, qword[rbp - 144]
        mov rdi, qword[rbp - 56]
        mov dword[rdi + 4*rax], ecx
        mov eax, ecx
        inc ecx
        shl rax, 6
        mov edx, r13d
        shl rdx, 2
        mov rsi, qword[rbp - 112]
        mov esi, dword[rdi + 4*rsi]
        mov rdi, 77309411328
        mov r8, qword[rbp - 64]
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
objtool_LBB24_1038:
        mov eax, dword[debug_mode]
        mov dword[rbp - 112], eax
        cmp eax, 2
        jl objtool_LBB24_1105
        cmp dword[rbp - 112], 3
        push 24
        pop rax
        mov rcx, rax
        push 12
        pop rax
        cmove ecx, eax
        mov rax, rcx
        mov qword[rbp - 104], rcx
        lea eax, [rcx + 8]
        mov qword[rbp - 48], rax
        push 1
        pop r15
        mov dword[rbp - 64], 0
objtool_LBB24_1040:
        mov eax, dword[original_count]
        cmp r15, rax
        jae objtool_LBB24_1105
        mov rax, qword[new_index]
        mov ebx, dword[rax + 4*r15]
        test rbx, rbx
        je objtool_LBB24_1104
        mov r13, qword[new_sections]
        shl rbx, 6
        cmp dword[r13 + rbx + 4], 1
        jne objtool_LBB24_1104
        test byte[r13 + rbx + 8], 2
        jne objtool_LBB24_1104
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r15]
        lea rsi, [objtool_L_str_248]
        call starts
        test eax, eax
        je objtool_LBB24_1104
        mov rax, qword[rbp - 48]
        cmp qword[r13 + rbx + 32], rax
        jbe objtool_LBB24_1104
        mov rax, qword[pack_debug_sections.packed]
        mov qword[rbp - 120], rax
        test rax, rax
        jne objtool_LBB24_1048
        mov edi, 67108864
        call workspace
        mov qword[pack_debug_sections.packed], rax
        mov qword[rbp - 120], rax
        test rax, rax
        je objtool_LBB24_521
objtool_LBB24_1048:
        mov r12d, 67108864
        sub r12d, dword[rbp - 64]
        cmp r12d, dword[rbp - 48]
        jb objtool_LBB24_521
        lea rdx, [rbx + r13]
        add rdx, 32
        mov ecx, dword[rbp - 64]
        mov rax, qword[rbp - 120]
        mov qword[rbp - 192], rcx
        add rax, rcx
        mov qword[rbp - 96], rax
        mov qword[rbp - 128], rdx
        mov rax, qword[rdx]
        mov qword[rbp - 72], rax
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
        jne objtool_LBB24_1051
        mov rcx, qword[payload]
        mov eax, dword[shstrings]
        mov edi, dword[rbp - 560]
        mov qword[rbp - 56], rcx
        add rdi, qword[rcx + 8*rax]
        lea rsi, [objtool_L_str_247]
        call starts
        push 12
        pop rcx
        test eax, eax
        je objtool_LBB24_1063
objtool_LBB24_1051:
        mov rax, qword[rbp - 528]
        sub rax, rcx
        jb objtool_LBB24_521
        mov rdx, qword[payload]
        add r14, qword[rbp - 536]
        mov qword[rbp - 56], rdx
        cmp qword[rdx + 8*r15], r14
        je objtool_LBB24_521
        mov rdx, qword[rbp - 104]
        add edx, eax
        mov qword[rbp - 88], rdx
        cmp edx, dword[rbp - 72]
        ja objtool_LBB24_1104
        sub r12d, dword[rbp - 104]
        cmp r12d, eax
        jb objtool_LBB24_521
        mov rdx, qword[rbp - 104]
        mov rsi, qword[rbp - 96]
        lea rdi, [rsi + rdx]
        add r14, rcx
        mov edx, eax
        mov rsi, r14
        call memcpy
objtool_LBB24_1056:
        mov rax, qword[rbp - 88]
        add dword[rbp - 64], eax
        mov eax, eax
        mov rcx, qword[rbp - 128]
        mov qword[rcx], rax
        mov rax, qword[rbp - 96]
        mov rcx, qword[rbp - 56]
        mov qword[rcx + 8*r15], rax
        cmp dword[rbp - 112], 3
        jne objtool_LBB24_1060
        mov rdi, qword[rbp - 96]
        lea rsi, [objtool_L_str_280]
        push 4
        pop rdx
        call memcpy
        mov eax, dword[rbp - 72]
        mov rcx, qword[rbp - 120]
        mov rdx, qword[rbp - 192]
        add rdx, rcx
        add rdx, 11
        xor ecx, ecx
objtool_LBB24_1058:
        cmp rcx, 64
        je objtool_LBB24_1061
        mov rsi, rax
        shr rsi, cl
        mov byte[rdx], sil
        dec rdx
        add rcx, 8
        jmp objtool_LBB24_1058
objtool_LBB24_1060:
        mov rsi, qword[rbp - 96]
        mov qword[rsi], 1
        mov rcx, qword[rbp - 72]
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
        jmp objtool_LBB24_1104
objtool_LBB24_1061:
        mov rbx, qword[names]
        mov rdi, qword[rbx + 8*r15]
        call length
        lea r14d, [rax + 2]
        mov ecx, 67108864
        sub ecx, dword[rbp - 64]
        cmp r14d, ecx
        ja objtool_LBB24_521
        mov rcx, qword[pack_debug_sections.packed]
        mov r13d, dword[rbp - 64]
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
        mov dword[rbp - 64], r13d
        jmp objtool_LBB24_1104
objtool_LBB24_1063:
        mov rax, qword[rbp - 72]
        dec eax
        cmp eax, r12d
        cmovb r12d, eax
        sub r12d, dword[rbp - 104]
        cmp r12d, 8
        jb objtool_LBB24_1104
        mov rax, qword[rbp - 104]
        mov rcx, qword[rbp - 96]
        add rax, rcx
        mov qword[rbp - 184], rax
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + 8*r15]
        mov qword[rbp - 88], rax
        mov eax, 16384
        mov rcx, qword[rbp - 72]
        cmp ecx, eax
        cmovb eax, ecx
        mov ecx, 256
objtool_LBB24_1065:
        mov edx, ecx
        lea ecx, [rdx + rdx]
        mov qword[rbp - 80], rdx
        cmp edx, eax
        jb objtool_LBB24_1065
        mov eax, dword[rbp - 80]
        shl rax, 2
        xor ecx, ecx
objtool_LBB24_1067:
        cmp rax, rcx
        je objtool_LBB24_1069
        lea rdx, [encode_zlib.latest]
        mov byte[rcx + rdx], 0
        inc rcx
        jmp objtool_LBB24_1067
objtool_LBB24_1069:
        mov rcx, qword[rbp - 184]
        mov word[rcx], 376
        lea rax, [rcx + 2]
        mov qword[rbp - 272], rax
        mov eax, r12d
        add rax, rcx
        add rax, -4
        mov qword[rbp - 264], rax
        and qword[rbp - 256], 0
        lea rdi, [rbp - 272]
        push 3
        pop rdx
        mov esi, edx
        call send_bits
        test eax, eax
        je objtool_LBB24_1104
        mov rax, qword[rbp - 80]
        dec eax
        mov qword[rbp - 80], rax
        xor eax, eax
        mov qword[rbp - 56], rax
objtool_LBB24_1071:
        mov rcx, qword[rbp - 72]
        sub ecx, dword[rbp - 56]
        jbe objtool_LBB24_1097
        mov eax, dword[rbp - 56]
        cmp ecx, 2
        jbe objtool_LBB24_1078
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
        je objtool_LBB24_1079
        mov esi, r14d
        sub esi, edx
        mov dword[rbp - 136], esi
        cmp esi, 32768
        ja objtool_LBB24_1079
        mov esi, 258
        cmp ecx, esi
        cmovae ecx, esi
        mov rsi, rcx
        push -1
        pop rdi
        mov r12d, edi
objtool_LBB24_1076:
        sub rsi, 1
        jb objtool_LBB24_1081
        mov rdi, qword[rbp - 56]
        add edi, r12d
        inc edi
        mov r9, qword[rbp - 88]
        mov dil, byte[r9 + rdi]
        lea r8d, [rdx + r12]
        inc r12d
        cmp dil, byte[r9 + r8]
        je objtool_LBB24_1076
        jmp objtool_LBB24_1082
objtool_LBB24_1078:
        mov rcx, qword[rbp - 56]
        inc ecx
        mov r14d, ecx
objtool_LBB24_1079:
        mov rcx, qword[rbp - 88]
        movzx esi, byte[rcx + rax]
        lea rdi, [rbp - 272]
        call send_literal
        mov ecx, r14d
        mov qword[rbp - 56], rcx
objtool_LBB24_1080:
        test eax, eax
        jne objtool_LBB24_1071
        jmp objtool_LBB24_1104
objtool_LBB24_1081:
        mov r12d, ecx
objtool_LBB24_1082:
        cmp r12d, 3
        jb objtool_LBB24_1079
        xor eax, eax
objtool_LBB24_1084:
        cmp rax, 28
        je objtool_LBB24_1087
        lea rdx, [rax + 1]
        lea rcx, [send_match.lengths]
        cmp word[rcx + 2*rax + 2], r12w
        mov rax, rdx
        mov qword[rbp - 160], rdx
        jbe objtool_LBB24_1084
        mov rax, qword[rbp - 160]
        dec eax
        jmp objtool_LBB24_1088
objtool_LBB24_1087:
        push 28
        pop rax
objtool_LBB24_1088:
        mov qword[rbp - 160], rax
        xor r14d, r14d
objtool_LBB24_1089:
        cmp r14, 29
        je objtool_LBB24_1092
        lea rax, [send_match.distances]
        movzx eax, word[rax + 2*r14 + 2]
        inc r14
        cmp dword[rbp - 136], eax
        jae objtool_LBB24_1089
        dec r14d
        jmp objtool_LBB24_1093
objtool_LBB24_1092:
        push 29
        pop rax
        mov r14d, eax
objtool_LBB24_1093:
        mov rax, qword[rbp - 160]
        lea esi, [rax + 257]
        lea rdi, [rbp - 272]
        call send_literal
        test eax, eax
        je objtool_LBB24_1104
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
        lea rdi, [rbp - 272]
        call send_bits
        test eax, eax
        je objtool_LBB24_1104
        lea rdi, [rbp - 272]
        mov esi, r14d
        push 5
        pop rdx
        call send_code
        test eax, eax
        je objtool_LBB24_1104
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
        lea rdi, [rbp - 272]
        call send_bits
        test eax, eax
        cmove r12d, eax
        add r12d, dword[rbp - 56]
        mov qword[rbp - 56], r12
        jmp objtool_LBB24_1080
objtool_LBB24_1097:
        lea rdi, [rbp - 272]
        mov esi, 256
        call send_literal
        test eax, eax
        je objtool_LBB24_1104
        xor edx, edx
        sub edx, dword[rbp - 252]
        and edx, 7
        lea rdi, [rbp - 272]
        xor esi, esi
        call send_bits
        test eax, eax
        je objtool_LBB24_1104
        mov esi, dword[rbp - 72]
        xor ecx, ecx
        push 1
        pop rax
        xor edx, edx
objtool_LBB24_1100:
        cmp rsi, rcx
        je objtool_LBB24_1102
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
        jmp objtool_LBB24_1100
objtool_LBB24_1102:
        mov rcx, qword[rbp - 272]
        mov byte[rcx], dh
        mov byte[rcx + 1], dl
        mov byte[rcx + 2], ah
        mov byte[rcx + 3], al
        sub ecx, dword[rbp - 184]
        add ecx, 4
        je objtool_LBB24_1104
        mov rax, qword[payload]
        mov qword[rbp - 56], rax
        add ecx, dword[rbp - 104]
        mov qword[rbp - 88], rcx
        jmp objtool_LBB24_1056
objtool_LBB24_1104:
        inc r15
        jmp objtool_LBB24_1040
objtool_LBB24_1105:
        cmp dword[stride], 0
        je objtool_LBB24_1111
        cmp dword[input_format], 1
        je objtool_LBB24_1111
        mov rax, qword[new_index]
        mov ecx, dword[symtab]
        mov ecx, dword[rax + 4*rcx]
        mov rdx, qword[new_sections]
        mov qword[rbp - 72], rdx
        test rcx, rcx
        je objtool_LBB24_1112
        shl rcx, 6
        mov rdx, qword[rbp - 72]
        cmp qword[rdx + rcx + 32], 25
        jb objtool_LBB24_1112
        lea rax, [objtool_L_str_269]
        jmp objtool_LBB24_1110
objtool_LBB24_1111:
        mov rax, qword[new_sections]
        mov qword[rbp - 72], rax
        mov rax, qword[new_index]
objtool_LBB24_1112:
        mov ecx, dword[shstrings]
        mov ebx, dword[rax + 4*rcx]
        cmp ecx, dword[strtab]
        jne objtool_LBB24_1114
        mov ecx, dword[symtab]
        cmp dword[rax + 4*rcx], 0
        jne objtool_LBB24_1115
objtool_LBB24_1114:
        mov eax, dword[used]
        mov rcx, rbx
        shl rcx, 6
        mov rdx, qword[rbp - 72]
        mov qword[rdx + rcx + 24], rax
        lea rdi, [objtool_L_str_239]
        call add_string
        test eax, eax
        js objtool_LBB24_521
objtool_LBB24_1115:
        shl rbx, 6
        mov rax, qword[rbp - 72]
        mov qword[rbp - 112], rbx
        add rax, rbx
        add rax, 24
        mov qword[rbp - 48], rax
        push 1
        pop rbx
        mov eax, dword[sec_count]
        mov dword[rbp - 64], eax
objtool_LBB24_1116:
        mov eax, dword[rbp - 64]
        cmp rbx, rax
        jae objtool_LBB24_1142
        mov rax, qword[new_index]
        mov eax, dword[rax + 4*rbx]
        mov qword[rbp - 56], rax
        test rax, rax
        je objtool_LBB24_1135
        mov r13, qword[sections]
        mov rax, rbx
        shl rax, 6
        cmp dword[r13 + rax + 4], 4
        mov r15d, ebx
        jne objtool_LBB24_1120
        mov r15d, dword[r13 + rax + 44]
objtool_LBB24_1120:
        mov edi, r15d
        call prefix_for
        mov r12, rax
        mov eax, r15d
        cmp rbx, rax
        jne objtool_LBB24_1122
objtool_LBB24_1121:
        mov r15, qword[names]
        mov rsi, qword[r15 + 8*rbx]
        mov rdi, r12
        call add_prefixed
        mov dword[rbp - 88], eax
        jmp objtool_LBB24_1131
objtool_LBB24_1122:
        mov r14, rax
        test r12, r12
        je objtool_LBB24_1124
        cmp byte[r12], 0
        jne objtool_LBB24_1129
objtool_LBB24_1124:
        cmp dword[debug_mode], 0
        je objtool_LBB24_1127
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r14]
        lea rsi, [objtool_L_str_247]
        call starts
        test eax, eax
        jne objtool_LBB24_1129
        mov rax, qword[payload]
        mov ecx, dword[shstrings]
        mov r15, qword[rax + 8*rcx]
        mov rax, r14
        shl rax, 6
        mov r13d, dword[r13 + rax]
        lea rdi, [r15 + r13]
        lea rsi, [objtool_L_str_247]
        call starts
        test eax, eax
        jne objtool_LBB24_1129
        jmp objtool_LBB24_1128
objtool_LBB24_1127:
        mov rax, qword[payload]
        mov ecx, dword[shstrings]
        mov r15, qword[rax + 8*rcx]
        mov rax, r14
        shl rax, 6
        mov r13d, dword[r13 + rax]
objtool_LBB24_1128:
        add r13, r15
        push 2
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        je objtool_LBB24_1121
objtool_LBB24_1129:
        push 5
        pop rdi
        push 1
        pop rsi
        call reserve
        mov dword[rbp - 88], eax
        test eax, eax
        js objtool_LBB24_521
        mov eax, dword[sec_count]
        mov dword[rbp - 64], eax
        mov edi, dword[rbp - 88]
        add rdi, qword[result_bytes]
        lea rsi, [objtool_L_str_272]
        push 5
        pop rdx
        call memcpy
        mov r15, qword[names]
        mov rsi, qword[r15 + 8*r14]
        mov rdi, r12
        call add_prefixed
objtool_LBB24_1131:
        test eax, eax
        js objtool_LBB24_521
        mov eax, dword[original_count]
        cmp rbx, rax
        jae objtool_LBB24_1136
        mov rax, qword[new_sections]
        mov qword[rbp - 80], rax
objtool_LBB24_1134:
        mov rax, qword[rbp - 48]
        mov ecx, dword[rbp - 88]
        sub ecx, dword[rax]
        mov rax, qword[rbp - 56]
        shl rax, 6
        mov rdx, qword[rbp - 80]
        mov dword[rdx + rax], ecx
objtool_LBB24_1135:
        inc rbx
        jmp objtool_LBB24_1116
objtool_LBB24_1136:
        mov eax, dword[shndx]
        cmp rbx, rax
        je objtool_LBB24_1139
        mov rcx, qword[new_index]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB24_1139
        mov rdi, qword[r15 + 8*rbx]
        mov rsi, qword[r15 + 8*rax]
        call same
        test eax, eax
        jne objtool_LBB24_521
objtool_LBB24_1139:
        mov r12, qword[result_bytes]
        mov rax, qword[new_sections]
        mov qword[rbp - 80], rax
        lea r13, [rax + 64]
        xor r14d, r14d
objtool_LBB24_1140:
        inc r14
        cmp r14, qword[rbp - 56]
        jae objtool_LBB24_1134
        mov rdi, qword[r15 + 8*rbx]
        mov rax, qword[rbp - 48]
        mov rax, qword[rax]
        add rax, r12
        mov esi, dword[r13]
        add r13, 64
        add rsi, rax
        call same
        test eax, eax
        je objtool_LBB24_1140
        jmp objtool_LBB24_521
objtool_LBB24_1142:
        mov eax, dword[used]
        mov rcx, qword[rbp - 48]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 112]
        mov qword[rcx + rdx + 32], rax
        push 1
        pop rax
        mov qword[rbp - 48], rax
objtool_LBB24_1143:
        mov eax, dword[rbp - 64]
        cmp qword[rbp - 48], rax
        jae objtool_LBB24_1203
        mov rax, qword[new_index]
        mov rcx, qword[rbp - 48]
        mov ebx, dword[rax + 4*rcx]
        test rbx, rbx
        je objtool_LBB24_1155
        mov eax, dword[strtab]
        cmp qword[rbp - 48], rax
        je objtool_LBB24_1155
        mov eax, dword[shstrings]
        cmp qword[rbp - 48], rax
        je objtool_LBB24_1155
        mov r14, qword[new_sections]
        shl rbx, 6
        mov eax, dword[r14 + rbx + 4]
        cmp eax, 8
        je objtool_LBB24_1150
        mov edi, 0
        cmp eax, 1879002115
        je objtool_LBB24_1151
        mov rdi, qword[r14 + rbx + 32]
        jmp objtool_LBB24_1151
objtool_LBB24_1150:
        xor edi, edi
objtool_LBB24_1151:
        mov rsi, qword[r14 + rbx + 48]
        call reserve
        test eax, eax
        js objtool_LBB24_521
        mov r12d, eax
        mov eax, eax
        mov qword[r14 + rbx + 24], rax
        add rax, qword[result_bytes]
        mov qword[rbp - 56], rax
        mov eax, dword[symtab]
        cmp qword[rbp - 48], rax
        jne objtool_LBB24_1156
        mov rsi, qword[new_symbols]
objtool_LBB24_1154:
        mov rdx, qword[r14 + rbx + 32]
        mov rdi, qword[rbp - 56]
        call memcpy
objtool_LBB24_1155:
        inc qword[rbp - 48]
        mov eax, dword[sec_count]
        mov dword[rbp - 64], eax
        jmp objtool_LBB24_1143
objtool_LBB24_1156:
        mov ecx, dword[shndx]
        cmp qword[rbp - 48], rcx
        jne objtool_LBB24_1160
        mov rcx, qword[r14 + rbx + 32]
        xor edx, edx
objtool_LBB24_1158:
        cmp rcx, rdx
        je objtool_LBB24_1166
        mov rsi, qword[rbp - 56]
        mov byte[rsi + rdx], 0
        inc rdx
        jmp objtool_LBB24_1158
objtool_LBB24_1160:
        lea rax, [r14 + rbx]
        add rax, 4
        mov eax, dword[rax]
        cmp eax, 1879002115
        je objtool_LBB24_1177
        cmp eax, 17
        je objtool_LBB24_1184
        cmp eax, 4
        jne objtool_LBB24_1190
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov r12, qword[rax + 8*rcx]
        add rbx, r14
        add rbx, 32
        xor r14d, r14d
        mov r13, qword[sym_index]
        xor eax, eax
objtool_LBB24_1164:
        mov r15d, eax
        mov rax, qword[rbx]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r15
        jbe objtool_LBB24_1155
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
        jmp objtool_LBB24_1164
objtool_LBB24_1166:
        mov rcx, qword[payload]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 64], rax
        mov ebx, dword[symcount]
        mov r12, qword[sym_index]
        mov r15, qword[new_symbols]
        mov rax, qword[new_index]
        mov qword[rbp - 88], rax
        push 1
        pop r14
objtool_LBB24_1167:
        cmp r14, rbx
        jae objtool_LBB24_1172
        mov r13d, dword[r12 + 4*r14]
        test r13, r13
        je objtool_LBB24_1171
        imul rax, r13, 24
        cmp word[r15 + rax + 6], -1
        jne objtool_LBB24_1171
        shl r13d, 2
        mov rdi, qword[rbp - 64]
        mov esi, r14d
        call symbol_section
        mov eax, eax
        mov rcx, qword[rbp - 88]
        mov eax, dword[rcx + 4*rax]
        mov rcx, qword[rbp - 56]
        mov dword[rcx + r13], eax
objtool_LBB24_1171:
        inc r14
        jmp objtool_LBB24_1167
objtool_LBB24_1172:
        mov eax, dword[add_count]
        imul rax, rax, 48
        xor ecx, ecx
objtool_LBB24_1173:
        cmp rax, rcx
        je objtool_LBB24_1155
        lea rdx, [additions]
        mov edx, dword[rcx + rdx + 36]
        cmp edx, 65280
        jb objtool_LBB24_1176
        lea rsi, [additions]
        mov esi, dword[rcx + rsi + 44]
        shl esi, 2
        mov rdi, qword[rbp - 56]
        mov dword[rdi + rsi], edx
objtool_LBB24_1176:
        add rcx, 48
        jmp objtool_LBB24_1173
objtool_LBB24_1177:
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 560], rax
        add rbx, r14
        add rbx, 32
        mov r13, qword[rbx]
        add r13, rax
objtool_LBB24_1178:
        cmp rax, r13
        jae objtool_LBB24_1202
        mov r14, qword[sym_index]
        lea rdi, [rbp - 560]
        mov rsi, r13
        call addrsig_next
        mov eax, eax
        mov r14d, dword[r14 + 4*rax]
objtool_LBB24_1180:
        test r14d, r14d
        je objtool_LBB24_1183
        push 1
        pop rdi
        mov rsi, rdi
        call reserve
        test eax, eax
        js objtool_LBB24_521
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
        jmp objtool_LBB24_1180
objtool_LBB24_1183:
        mov rax, qword[rbp - 560]
        jmp objtool_LBB24_1178
objtool_LBB24_1184:
        mov rax, qword[sym_index]
        mov ecx, dword[r14 + rbx + 44]
        mov eax, dword[rax + 4*rcx]
        mov dword[r14 + rbx + 44], eax
        test eax, eax
        je objtool_LBB24_521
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
objtool_LBB24_1186:
        mov esi, esi
        mov edi, edx
        cmp qword[rax], rsi
        jbe objtool_LBB24_1199
        mov r8, qword[rbp - 48]
        mov r8, qword[r12 + 8*r8]
        mov r8d, dword[r8 + rsi]
        mov r8d, dword[rcx + 4*r8]
        test r8d, r8d
        je objtool_LBB24_1189
        mov r9, qword[rbp - 56]
        mov dword[r9 + rdi], r8d
        add edx, 4
objtool_LBB24_1189:
        add esi, 4
        jmp objtool_LBB24_1186
objtool_LBB24_1190:
        cmp dword[reverse_group], 0
        jne objtool_LBB24_1193
        cmp dword[stride], 0
        jne objtool_LBB24_1193
        test byte[padding], 1
        je objtool_LBB24_1200
objtool_LBB24_1193:
        cmp eax, 1
        jne objtool_LBB24_1200
        mov ecx, dword[original_count]
        cmp qword[rbp - 48], rcx
        jae objtool_LBB24_1200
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
        jbe objtool_LBB24_1155
        mov dl, byte[gap_byte]
objtool_LBB24_1197:
        cmp rcx, rax
        je objtool_LBB24_1155
        mov rsi, qword[rbp - 56]
        mov byte[rsi + rax], dl
        inc rax
        jmp objtool_LBB24_1197
objtool_LBB24_1199:
        cmp qword[r14 + rbx + 32], rdi
        je objtool_LBB24_1155
        jmp objtool_LBB24_521
objtool_LBB24_1200:
        cmp eax, 8
        je objtool_LBB24_1155
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rax + 8*rcx]
        jmp objtool_LBB24_1154
objtool_LBB24_1202:
        mov eax, dword[used]
        sub eax, r12d
        mov qword[rbx], rax
        jmp objtool_LBB24_1155
objtool_LBB24_1203:
        mov r14, qword[rbp - 144]
        shl r14d, 6
        push 8
        pop rsi
        mov rdi, r14
        call reserve
        test eax, eax
        js objtool_LBB24_521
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
        jne objtool_LBB24_1206
        mov dword[r12 + 40], eax
objtool_LBB24_1206:
        xor eax, eax
        mov rcx, qword[rbp - 144]
        cmp ecx, 65280
        cmovb eax, ecx
        mov word[hdr+60], ax
        test ax, ax
        jne objtool_LBB24_1208
        mov eax, dword[rbp - 144]
        mov qword[r12 + 32], rax
objtool_LBB24_1208:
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
        jmp objtool_LBB24_369
objtool_LBB24_1209:
        mov rax, qword[rbp - 176]
        imul eax, dword[rbp - 48]
        mov qword[rbp - 72], rax
        lea edi, [rax + 4]
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB24_13
        mov r12d, eax
        mov rsi, qword[result_bytes]
        mov rcx, qword[rbp - 64]
        mov ebx, eax
        mov byte[rsi + rcx], bl
        mov byte[rsi + rcx + 1], bh
        shr eax, 16
        mov byte[rsi + rcx + 2], al
        mov eax, r12d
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
        mov r13, rsi
        mov byte[rsi + rcx + 7], al
        mov rax, qword[rbp - 72]
        add eax, r12d
        mov qword[rbp - 72], rax
        push 1
        pop r15
        mov ebx, dword[original_count]
objtool_LBB24_1211:
        mov eax, ebx
        cmp r15, rax
        jae objtool_LBB24_1223
        mov rax, qword[coff_index]
        mov eax, dword[rax + 4*r15]
        test eax, eax
        je objtool_LBB24_1222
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
        mov rcx, qword[rbp - 72]
        push 1
        pop r8
        call coff_put_name
        test eax, eax
        je objtool_LBB24_13
        mov ebx, dword[original_count]
        mov rdi, qword[result_bytes]
        mov esi, dword[used]
        mov ecx, dword[coff_header]
        add ecx, dword[rbp - 144]
        mov r13, rdi
        mov rdx, r14
        lea r8, [rbp - 560]
        lea r9, [rbp - 272]
        call relocation_table
        test eax, eax
        je objtool_LBB24_13
        mov edx, dword[rbp - 272]
        mov eax, dword[rbp - 560]
        mov rcx, r13
        add rax, r13
        mov rcx, qword[sym_index]
        imul rdx, rdx, 10
        xor esi, esi
objtool_LBB24_1216:
        cmp rdx, rsi
        je objtool_LBB24_1222
        mov edi, esi
        and edi, -2
        movzx r8d, word[rax + rdi + 8]
        test r8d, r8d
        je objtool_LBB24_1221
        cmp r8d, 15
        je objtool_LBB24_1221
        mov r8d, dword[rax + rdi + 4]
        mov r8d, dword[rcx + 4*r8]
        cmp r8d, dword[rbp - 176]
        jae objtool_LBB24_13
        mov dword[rax + rdi + 4], r8d
objtool_LBB24_1221:
        add rsi, 10
        jmp objtool_LBB24_1216
objtool_LBB24_1222:
        inc r15
        jmp objtool_LBB24_1211
objtool_LBB24_1223:
        mov eax, r12d
        mov qword[rbp - 160], rax
        xor eax, eax
        mov qword[rbp - 64], rax
objtool_LBB24_1224:
        mov rax, qword[rbp - 64]
        cmp eax, dword[rbp - 56]
        jae objtool_LBB24_1264
        mov r14, qword[rbp - 64]
        mov rax, qword[rbp - 48]
        imul r14d, eax
        add r14, qword[rbp - 120]
        cmp rax, 20
        jne objtool_LBB24_1227
        mov eax, dword[r14 + 12]
        jmp objtool_LBB24_1228
objtool_LBB24_1227:
        movzx eax, word[r14 + 12]
objtool_LBB24_1228:
        mov dword[rbp - 144], eax
        mov rax, qword[rbp - 88]
        movzx eax, byte[r14 + rax]
        mov qword[rbp - 128], rax
        mov rax, qword[sym_index]
        mov ecx, dword[rbp - 64]
        mov r15d, dword[rax + 4*rcx]
        cmp r15d, dword[rbp - 176]
        jae objtool_LBB24_1262
        mov rax, qword[rbp - 96]
        mov bl, byte[r14 + rax]
        mov rcx, qword[result_bytes]
        mov rax, qword[rbp - 160]
        mov qword[rbp - 192], rcx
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
        mov rsi, qword[rbp - 112]
        mov rdx, qword[rbp - 104]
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
        jne objtool_LBB24_1232
        cmp qword[symbol_prefix], 0
        jne objtool_LBB24_1232
        push 6
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        je objtool_LBB24_1248
objtool_LBB24_1232:
        xor esi, esi
objtool_LBB24_1233:
        test r12, r12
        je objtool_LBB24_13
        mov rdi, r15
        mov rdx, r12
        mov rcx, qword[rbp - 72]
        xor r8d, r8d
        call coff_put_name
        test eax, eax
        je objtool_LBB24_13
        cmp byte[rbp - 128], 0
        je objtool_LBB24_1239
        cmp r13b, 105
        jne objtool_LBB24_1239
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 48]
        mov ecx, dword[r15 + rcx]
        mov eax, dword[rax + 4*rcx]
        cmp eax, dword[rbp - 176]
        jae objtool_LBB24_13
        mov rcx, qword[rbp - 48]
        mov dword[r15 + rcx], eax
objtool_LBB24_1239:
        cmp dword[rbp - 144], 0
        je objtool_LBB24_1262
        mov ecx, dword[original_count]
        cmp dword[rbp - 144], ecx
        jae objtool_LBB24_1262
        mov rax, qword[coff_index]
        mov edx, dword[rax + 4*rbx]
        cmp dword[rbp - 48], 20
        jne objtool_LBB24_1243
        mov esi, edx
        shr esi, 16
        mov byte[r15 + 14], sil
        mov esi, edx
        shr esi, 24
        mov byte[r15 + 15], sil
objtool_LBB24_1243:
        mov word[r15 + 12], dx
        cmp byte[rbp - 136], 0
        je objtool_LBB24_1262
        add r15, qword[rbp - 48]
        cmp byte[extract_symbol], 1
        jne objtool_LBB24_1251
        push -12
        pop rdx
objtool_LBB24_1246:
        test rdx, rdx
        je objtool_LBB24_1252
        mov byte[r15 + rdx + 12], 0
        inc rdx
        jmp objtool_LBB24_1246
objtool_LBB24_1248:
        mov rax, qword[coff_original]
        mov rsi, qword[rax + 8*rbx]
        mov rdi, r14
        call same
        test eax, eax
        je objtool_LBB24_1232
        mov rax, qword[names]
        mov r12, qword[rax + 8*rbx]
        mov edi, dword[rbp - 144]
        call prefix_for
        cmp byte[short_coff_sections], 1
        jne objtool_LBB24_1263
        mov eax, dword[coff_header]
        mov rcx, qword[rbp - 192]
        add rcx, rax
        mov rax, qword[coff_index]
        imul esi, dword[rax + 4*rbx], 40
        add esi, -40
        add rsi, rcx
        mov rdi, r15
        push 8
        pop rdx
        call memcpy
        jmp objtool_LBB24_1239
objtool_LBB24_1251:
        mov edx, dword[coff_header]
        add rdx, qword[result_bytes]
        imul esi, dword[rax + 4*rbx], 40
        add esi, -40
        movzx edx, word[rsi + rdx + 32]
        mov word[r15 + 4], dx
objtool_LBB24_1252:
        movzx edx, word[r15 + 12]
        cmp dword[rbp - 48], 20
        jne objtool_LBB24_1254
        movzx esi, word[r15 + 16]
        shl esi, 16
        or edx, esi
objtool_LBB24_1254:
        mov sil, byte[r15 + 14]
        cmp sil, 5
        je objtool_LBB24_1256
        cmp edx, dword[rbp - 144]
        jne objtool_LBB24_1262
objtool_LBB24_1256:
        test edx, edx
        je objtool_LBB24_13
        cmp edx, ecx
        jae objtool_LBB24_13
        cmp edx, dword[rbp - 144]
        sete dil
        cmp sil, 5
        sete sil
        mov ecx, edx
        mov edx, dword[rax + 4*rcx]
        test edx, edx
        je objtool_LBB24_13
        and sil, dil
        jne objtool_LBB24_13
        mov word[r15 + 12], dx
        cmp dword[rbp - 48], 20
        jne objtool_LBB24_1262
        movzx eax, word[rax + 4*rcx + 2]
        mov word[r15 + 16], ax
objtool_LBB24_1262:
        mov rax, qword[rbp - 128]
        mov rcx, qword[rbp - 64]
        add ecx, eax
        inc ecx
        mov qword[rbp - 64], rcx
        jmp objtool_LBB24_1224
objtool_LBB24_1263:
        mov rsi, rax
        jmp objtool_LBB24_1233
objtool_LBB24_1264:
        mov rax, qword[result_bytes]
        mov rsi, qword[rbp - 72]
        mov ecx, esi
        mov edx, dword[used]
        sub edx, esi
        mov dword[rax + rcx], edx
        jmp objtool_LBB24_369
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
        jne objtool_LBB25_7
        xor r12d, r12d
        mov r15d, 16384
objtool_LBB25_2:
        mov r13d, ebx
        sub r13d, r12d
        jbe objtool_LBB25_5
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
        je objtool_LBB25_2
        jmp objtool_LBB25_4
objtool_LBB25_5:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call object_call
        test rax, rax
        je objtool_LBB25_6
objtool_LBB25_4:
        xor r15d, r15d
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call object_call
objtool_LBB25_7:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB25_6:
        push 1
        pop r15
        jmp objtool_LBB25_7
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
        jne objtool_LBB26_2
        push 1
        pop rax
        jmp objtool_LBB26_3
objtool_LBB26_2:
        mov rcx, rax
        mov rdx, qword[rbp - 56]
        and edx, 17
        xor eax, eax
        or rcx, rdx
        sete al
objtool_LBB26_3:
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
        je objtool_LBB27_1
        cmp r14, r15
        je objtool_LBB27_7
        push 48
        pop rdx
        mov rdi, r14
        mov rsi, r15
        call memcpy
        jmp objtool_LBB27_7
objtool_LBB27_1:
        xor eax, eax
objtool_LBB27_2:
        cmp rax, 48
        je objtool_LBB27_4
        mov byte[r14 + rax], 32
        inc rax
        jmp objtool_LBB27_2
objtool_LBB27_4:
        mov byte[r14], 47
objtool_LBB27_7:
        test r15, r15
        je objtool_LBB27_9
        test byte[deterministic], 1
        je objtool_LBB27_13
objtool_LBB27_9:
        xor eax, eax
objtool_LBB27_10:
        cmp rax, 32
        je objtool_LBB27_12
        mov byte[r14 + rax + 16], 32
        inc rax
        jmp objtool_LBB27_10
objtool_LBB27_12:
        mov al, 48
        mov byte[r14 + 34], al
        mov byte[r14 + 28], al
        mov byte[r14 + 16], al
        lea rdi, [r14 + 40]
        lea rsi, [objtool_L_str_197]
        push 6
        pop rdx
        call memcpy
objtool_LBB27_13:
        lea rdi, [r14 + 48]
        xor eax, eax
objtool_LBB27_14:
        cmp rax, 10
        je objtool_LBB27_16
        mov byte[rdi + rax], 32
        inc rax
        jmp objtool_LBB27_14
objtool_LBB27_16:
        mov word[r14 + 58], 2656
        test bl, 1
        je objtool_LBB27_18
        lea eax, [rbx + 60]
        mov byte[r14 + rax], 10
objtool_LBB27_18:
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
        jb objtool_LBB28_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[source_bytes]
        cmp dword[rcx], -65536
        jne objtool_LBB28_3
        xor eax, eax
        cmp word[rcx + 4], 2
        setae al
objtool_LBB28_3:
        pop rbp
objtool_LBB28_4:
        ret
ar_decimal:
        push rbp
        mov rbp, rsp
        push 1
        pop r8
        push 10
        pop rcx
        mov eax, esi
objtool_LBB29_1:
        cmp eax, 9
        jbe objtool_LBB29_2
        inc r8d
        xor edx, edx
        div ecx
        jmp objtool_LBB29_1
objtool_LBB29_2:
        mov r8d, r8d
        mov r9, r8
objtool_LBB29_3:
        sub r9, 1
        jb objtool_LBB29_5
        mov eax, esi
        xor edx, edx
        div ecx
        or dl, 48
        mov byte[rdi + r8 - 1], dl
        mov r8, r9
        mov esi, eax
        jmp objtool_LBB29_3
objtool_LBB29_5:
        pop rbp
        ret
ar_number:
        push rbp
        mov rbp, rsp
        mov eax, edx
        mov esi, esi
        xor r8d, r8d
        xor r9d, r9d
objtool_LBB30_1:
        cmp rsi, r8
        je objtool_LBB30_4
        movzx r10d, byte[rdi + r8]
        lea r11d, [r10 - 48]
        cmp r11d, edx
        jae objtool_LBB30_5
        imul r9, rax
        inc r8
        add r9, r10
        add r9, -48
        jmp objtool_LBB30_1
objtool_LBB30_4:
        mov r8d, esi
objtool_LBB30_5:
        test rcx, rcx
        je objtool_LBB30_9
        xor eax, eax
        test r8d, r8d
        je objtool_LBB30_13
        cmp r9, 67108864
        ja objtool_LBB30_13
        mov dword[rcx], r9d
objtool_LBB30_9:
        mov ecx, r8d
        push 1
        pop rax
objtool_LBB30_10:
        cmp rcx, rsi
        jae objtool_LBB30_13
        cmp byte[rdi + rcx], 32
        lea rcx, [rcx + 1]
        je objtool_LBB30_10
        xor eax, eax
objtool_LBB30_13:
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
        jne objtool_LBB31_1
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp starts
objtool_LBB31_1:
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
        jb objtool_LBB32_11
        mov ecx, esi
        movzx edx, byte[rdi + rcx - 1]
        cmp edx, 32
        je objtool_LBB32_11
        cmp edx, 46
        je objtool_LBB32_11
        xor edx, edx
        mov rax, 35184372090881
objtool_LBB32_4:
        cmp rcx, rdx
        je objtool_LBB32_10
        mov sil, byte[rdi + rdx]
        cmp sil, 32
        jb objtool_LBB32_10
        movzx esi, sil
        lea r8d, [rsi - 47]
        cmp r8d, 45
        ja objtool_LBB32_7
        bt rax, r8
        jb objtool_LBB32_10
objtool_LBB32_7:
        cmp esi, 127
        je objtool_LBB32_10
        inc rdx
        jmp objtool_LBB32_4
objtool_LBB32_10:
        xor eax, eax
        cmp rdx, rcx
        setae al
objtool_LBB32_11:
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
        jb objtool_LBB33_18
        mov ebx, edi
        mov rdi, qword[archive]
        mov qword[rbp - 64], rdi
        mov esi, r14d
        mov edx, ebx
        call ar_read
        sub r12d, eax
        jb objtool_LBB33_18
        mov ecx, eax
        xor r13d, r13d
        xor edx, edx
        div r15d
        test edx, edx
        je objtool_LBB33_3
objtool_LBB33_18:
        mov eax, r13d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB33_3:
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
        jb objtool_LBB33_18
        cmp eax, 7
        ja objtool_LBB33_18
        mov eax, r15d
        mov rcx, qword[rbp - 64]
        add rcx, rax
        mov qword[rbp - 64], rcx
        mov rdx, qword[rbp - 56]
        add rdx, rcx
        test esi, esi
        je objtool_LBB33_7
        lea eax, [rsi - 1]
        cmp byte[rdx + rax], 0
        jne objtool_LBB33_18
objtool_LBB33_7:
        mov eax, esi
        mov ecx, r12d
objtool_LBB33_8:
        cmp rax, rcx
        jae objtool_LBB33_9
        cmp byte[rdx + rax], 0
        lea rax, [rax + 1]
        je objtool_LBB33_8
        jmp objtool_LBB33_18
objtool_LBB33_9:
        mov qword[rbp - 72], rsi
        mov qword[rbp - 56], rdx
        xor ecx, ecx
objtool_LBB33_10:
        mov r12d, ecx
        cmp ecx, dword[rbp - 44]
        jae objtool_LBB33_16
        mov r13d, r12d
        mov rax, qword[rbp - 80]
        lea rdi, [rax + r13]
        mov esi, r14d
        mov edx, ebx
        call ar_read
        cmp eax, dword[rbp - 72]
        jae objtool_LBB33_16
        mov ecx, eax
        mov rdx, qword[rbp - 56]
        cmp byte[rdx + rcx], 0
        je objtool_LBB33_16
        test eax, eax
        je objtool_LBB33_15
        dec eax
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + rax], 0
        jne objtool_LBB33_16
objtool_LBB33_15:
        add r13, qword[rbp - 64]
        mov rdi, r13
        mov esi, r14d
        mov edx, ebx
        call ar_read
        mov edi, eax
        call ar_target
        lea ecx, [r12 + r15]
        test eax, eax
        jne objtool_LBB33_10
objtool_LBB33_16:
        xor r13d, r13d
        cmp r12d, dword[rbp - 44]
        setae r13b
        jmp objtool_LBB33_18
ar_read:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        test edx, edx
        je objtool_LBB34_4
        cmp r14d, 8
        jne objtool_LBB34_7
        cmp dword[rbx + 4], 0
        jne objtool_LBB34_3
objtool_LBB34_7:
        mov eax, dword[rbx]
        jmp objtool_LBB34_8
objtool_LBB34_4:
        cmp r14d, 8
        jne objtool_LBB34_6
        mov rdi, rbx
        call ar_word
        test eax, eax
        je objtool_LBB34_6
objtool_LBB34_3:
        push -1
        pop rax
objtool_LBB34_8:
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB34_6:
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
objtool_LBB35_1:
        cmp edx, eax
        jae objtool_LBB35_5
        lea r8d, [rax + rdx]
        shr r8d, 1
        imul r9, r8, 36
        cmp dword[r9 + rcx + 76], edi
        jb objtool_LBB35_3
        mov eax, r8d
        jmp objtool_LBB35_1
objtool_LBB35_3:
        inc r8d
        mov edx, r8d
        jmp objtool_LBB35_1
objtool_LBB35_5:
        xor eax, eax
        cmp edx, esi
        je objtool_LBB35_8
        mov edx, edx
        imul rdx, rdx, 36
        cmp dword[rdx + rcx + 76], edi
        jne objtool_LBB35_8
        mov byte[rdx + rcx + 109], 1
        push 1
        pop rax
objtool_LBB35_8:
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
objtool_LBB37_1:
        dec r12d
        cmp r12d, -1
        je objtool_LBB37_2
        mov rdi, r14
        mov esi, r12d
        mov edx, r15d
        mov rcx, rbx
        call ar_sift
        jmp objtool_LBB37_1
objtool_LBB37_2:
        mov r15d, r15d
objtool_LBB37_3:
        cmp r15, 2
        jb objtool_LBB37_5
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
        jmp objtool_LBB37_3
objtool_LBB37_5:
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
objtool_LBB38_1:
        lea r12d, [2*r13 + 1]
        mov ebx, r13d
        cmp r12d, r15d
        jae objtool_LBB38_7
        add r13d, r13d
        add r13d, 2
        cmp r13d, r15d
        jae objtool_LBB38_5
        mov eax, r12d
        mov ecx, r13d
        mov rdi, qword[r14 + 8*rax]
        mov rsi, qword[r14 + 8*rcx]
        mov rdx, qword[rbp - 56]
        call ar_less
        test eax, eax
        je objtool_LBB38_5
        mov r12d, r13d
objtool_LBB38_5:
        mov r13d, r12d
        mov eax, r12d
        mov r12, qword[r14 + 8*rax]
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        mov rdx, qword[rbp - 56]
        call ar_less
        test eax, eax
        je objtool_LBB38_7
        mov qword[r14 + 8*rbx], r12
        jmp objtool_LBB38_1
objtool_LBB38_7:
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
objtool_LBB39_1:
        mov r8b, byte[rdx + rax]
        mov r9b, byte[rdx + rcx]
        test r8b, r8b
        je objtool_LBB39_4
        cmp r8b, r9b
        jne objtool_LBB39_4
        inc rdx
        jmp objtool_LBB39_1
objtool_LBB39_4:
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
        ja objtool_LBB40_5
        mov ecx, dword[r15]
        cmp rcx, 8388608
        je objtool_LBB40_5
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
        je objtool_LBB40_4
        mov edi, dword[rbx]
        add rdi, r15
        lea rsi, [objtool_L_str_208]
        push 6
        pop rdx
        call memcpy
objtool_LBB40_4:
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
objtool_LBB40_5:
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
        je objtool_LBB41_2
        mov rbx, rcx
        push 8
        pop rdx
        mov rdi, rcx
        mov rsi, rax
        call memcpy
        mov byte[rbx + 8], 0
        jmp objtool_LBB41_3
objtool_LBB41_2:
        mov eax, dword[rax + 4]
        add rsi, rax
        xor ecx, ecx
        cmp eax, edx
        cmovae rsi, rcx
        cmp eax, 4
        cmovb rsi, rcx
        mov rbx, rsi
objtool_LBB41_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ar_store:
        push rbp
        mov rbp, rsp
        test edx, edx
        je objtool_LBB42_3
        mov dword[rdi], ecx
        cmp esi, 8
        jne objtool_LBB42_6
        and dword[rdi + 4], 0
        jmp objtool_LBB42_6
objtool_LBB42_3:
        cmp esi, 8
        jne objtool_LBB42_5
        and dword[rdi], 0
objtool_LBB42_5:
        mov eax, esi
        bswap ecx
        mov dword[rdi + rax - 4], ecx
objtool_LBB42_6:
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
        je objtool_LBB43_1
        cmp eax, 65535
        jne objtool_LBB43_4
        mov rax, qword[sections]
        mov eax, dword[rax + 44]
objtool_LBB43_4:
        xor ebx, ebx
        test eax, eax
        je objtool_LBB43_42
        mov rcx, qword[hdr+32]
        cmp rcx, 64
        jb objtool_LBB43_42
        cmp word[hdr+54], 56
        jne objtool_LBB43_42
        mov edx, dword[input_size]
        mov qword[rbp - 64], rdx
        sub rdx, rcx
        jb objtool_LBB43_42
        mov r15d, eax
        imul rax, r15, 56
        cmp rdx, rax
        jb objtool_LBB43_42
        mov r12, qword[new_symbols]
        mov r14, qword[source_bytes]
        mov dword[rbp - 44], 0
        mov r13b, byte[extract_symbol]
        push 1
        pop rbx
        xor eax, eax
        mov qword[rbp - 56], rax
objtool_LBB43_10:
        sub r15, 1
        jb objtool_LBB43_23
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
        jne objtool_LBB43_43
        cmp eax, 1
        jne objtool_LBB43_22
        mov rdx, qword[rbp - 88]
        mov rax, qword[rbp - 80]
        cmp rdx, rax
        ja objtool_LBB43_43
        mov rcx, qword[rbp - 64]
        sub rcx, qword[rbp - 112]
        jb objtool_LBB43_43
        cmp rcx, rdx
        jb objtool_LBB43_43
        mov rcx, qword[rbp - 104]
        mov rsi, rcx
        add rsi, rax
        jb objtool_LBB43_43
        add rdx, qword[rbp - 96]
        jb objtool_LBB43_43
        test rax, rax
        je objtool_LBB43_22
        cmp dword[rbp - 56], 0
        je objtool_LBB43_21
        mov rax, qword[rbp - 56]
        dec eax
        imul rax, rax, 56
        mov rdx, qword[r12 + rax + 40]
        add rdx, qword[r12 + rax + 16]
        cmp rcx, rdx
        jb objtool_LBB43_43
objtool_LBB43_21:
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
objtool_LBB43_22:
        add r14, 56
        jmp objtool_LBB43_10
objtool_LBB43_1:
        push 1
        pop rbx
        jmp objtool_LBB43_42
objtool_LBB43_43:
        xor ebx, ebx
objtool_LBB43_42:
        mov eax, ebx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB43_23:
        mov rcx, qword[rbp - 56]
        test ecx, ecx
        sete al
        or al, r13b
        test al, 1
        jne objtool_LBB43_42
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
objtool_LBB43_25:
        cmp r13, r15
        jae objtool_LBB43_41
        mov r14, r13
        shl r14, 6
        test byte[rbx + r14 + 8], 2
        je objtool_LBB43_40
        mov edi, r13d
        call raw_part
        test eax, eax
        je objtool_LBB43_40
        lea rax, [rbx + r14]
        add rax, 16
        xor ecx, ecx
        mov rdx, qword[rbp - 56]
objtool_LBB43_29:
        cmp ecx, edx
        jae objtool_LBB43_33
        lea esi, [rdx + rcx]
        shr esi, 1
        imul rdi, rsi, 56
        mov rdi, qword[r12 + rdi + 16]
        cmp rdi, qword[rax]
        ja objtool_LBB43_31
        inc esi
        mov ecx, esi
        jmp objtool_LBB43_29
objtool_LBB43_31:
        mov edx, esi
        jmp objtool_LBB43_29
objtool_LBB43_33:
        test ecx, ecx
        je objtool_LBB43_41
        mov ecx, ecx
        imul rcx, rcx, 56
        mov rsi, qword[rbx + r14 + 24]
        mov rdi, qword[r12 + rcx - 48]
        mov rdx, rsi
        sub rdx, rdi
        jb objtool_LBB43_41
        add rcx, r12
        mov r8, qword[rbx + r14 + 32]
        add rsi, r8
        add rdi, qword[rcx - 24]
        cmp rsi, rdi
        ja objtool_LBB43_41
        mov rsi, qword[rcx - 16]
        sub rsi, r8
        jb objtool_LBB43_41
        mov rdi, qword[rax]
        sub rdi, qword[rcx - 40]
        cmp rdi, rsi
        ja objtool_LBB43_41
        cmp byte[rbp - 64], 0
        je objtool_LBB43_40
        add rdx, qword[rcx - 32]
        mov qword[rax], rdx
objtool_LBB43_40:
        inc r13
        jmp objtool_LBB43_25
objtool_LBB43_41:
        xor ebx, ebx
        cmp r13, r15
        setae bl
        jmp objtool_LBB43_42
place_entry:
        push rbp
        mov rbp, rsp
        cmp byte[start_set], 1
        jne objtool_LBB44_2
        mov rax, qword[start_address]
        mov qword[rdi], rax
objtool_LBB44_2:
        mov rsi, qword[start_adjust]
        mov edx, dword[start_adjust+8]
        pop rbp
        jmp adjust
ihex_digit:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 48]
        cmp eax, 10
        jb objtool_LBB45_2
        or edi, 32
        lea eax, [rdi - 97]
        add edi, -87
        cmp eax, 6
        push -1
        pop rax
        cmovb eax, edi
objtool_LBB45_2:
        pop rbp
        ret
adjust:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        xor eax, eax
        cmp dl, 45
        jne objtool_LBB46_2
        sub rcx, rsi
        jb objtool_LBB46_4
objtool_LBB46_3:
        mov qword[rdi], rcx
        push 1
        pop rax
objtool_LBB46_4:
        pop rbp
        ret
objtool_LBB46_2:
        add rcx, rsi
        jae objtool_LBB46_3
        jmp objtool_LBB46_4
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
        je objtool_LBB47_37
        mov rax, qword[rbp - 88]
        mov qword[rbp - 48], rax
        shr rax, 32
        jne objtool_LBB47_37
        mov r13, qword[pad_to]
        mov rax, 4294967296
        cmp r13, rax
        ja objtool_LBB47_37
        mov r15, qword[new_symbols]
        mov ebx, r12d
        shr ebx, 1
objtool_LBB47_4:
        dec ebx
        cmp ebx, -1
        je objtool_LBB47_6
        mov rdi, r15
        mov esi, ebx
        mov edx, r12d
        call firmware_sift
        jmp objtool_LBB47_4
objtool_LBB47_6:
        mov ebx, r12d
        mov qword[rbp - 64], rbx
objtool_LBB47_7:
        cmp rbx, 1
        jbe objtool_LBB47_9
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
        jmp objtool_LBB47_7
objtool_LBB47_9:
        and dword[hex_window], 0
        cmp dword[hex_output], 5
        jne objtool_LBB47_15
        push 1
        pop rbx
        mov rax, qword[rbp - 48]
        mov rcx, r13
        lea r13, [rax + 1]
        cmp rcx, r13
        cmova r13, rcx
        test r12d, r12d
        je objtool_LBB47_12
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
objtool_LBB47_12:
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
        jbe objtool_LBB47_14
        mov dword[srec_chunk], eax
objtool_LBB47_14:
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
        je objtool_LBB47_37
objtool_LBB47_15:
        mov rax, qword[rbp - 64]
        shl rax, 4
        mov qword[rbp - 64], rax
        add rax, r15
        mov qword[rbp - 56], rax
        xor ebx, ebx
objtool_LBB47_16:
        cmp qword[rbp - 64], rbx
        je objtool_LBB47_26
        mov r12d, dword[r15 + rbx]
        cmp r12, r14
        jb objtool_LBB47_37
        mov ecx, dword[r15 + rbx + 4]
        mov r13, qword[r15 + rbx + 8]
        test rbx, rbx
        je objtool_LBB47_22
        test byte[gap_set], 1
        je objtool_LBB47_22
        mov rdx, r12
        sub rdx, r14
        jbe objtool_LBB47_22
        mov rdi, r14
        mov r14d, ecx
        xor esi, esi
        call firmware_range
        mov ecx, r14d
        test eax, eax
        je objtool_LBB47_37
objtool_LBB47_22:
        mov r14d, ecx
        mov edi, ecx
        call byte_size
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        je objtool_LBB47_24
        mov rsi, r13
        mov r13, qword[rbp - 56]
        mov rdi, r13
        mov edx, r14d
        mov r14d, eax
        call copy_bytes
        mov eax, r14d
objtool_LBB47_24:
        mov r14d, eax
        mov rdi, r12
        mov rsi, r13
        mov rdx, r14
        call firmware_range
        test eax, eax
        je objtool_LBB47_37
        add r14, r12
        add rbx, 16
        jmp objtool_LBB47_16
objtool_LBB47_26:
        mov rdx, qword[pad_to]
        sub rdx, r14
        jbe objtool_LBB47_28
        mov rdi, r14
        xor esi, esi
        call firmware_range
        test eax, eax
        je objtool_LBB47_37
objtool_LBB47_28:
        cmp dword[hex_output], 5
        jne objtool_LBB47_30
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
objtool_LBB47_30:
        cmp qword[rbp - 48], 0
        je objtool_LBB47_36
        mov rcx, qword[rbp - 48]
        mov eax, ecx
        bswap eax
        mov dword[rbp - 80], eax
        cmp rcx, 1048575
        ja objtool_LBB47_33
        shr ecx, 12
        and cl, -16
        mov byte[rbp - 80], cl
        mov byte[rbp - 79], 0
        push 3
        jmp objtool_LBB47_34
objtool_LBB47_33:
        push 5
objtool_LBB47_34:
        pop rdi
        lea rdx, [rbp - 80]
        push 4
        pop rcx
        xor esi, esi
        call ihex_record
        test eax, eax
        je objtool_LBB47_37
objtool_LBB47_36:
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
objtool_LBB47_37:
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
objtool_LBB48_1:
        lea r8d, [2*rsi + 1]
        mov ecx, esi
        cmp r8d, edx
        jae objtool_LBB48_7
        add esi, esi
        add esi, 2
        cmp esi, edx
        jae objtool_LBB48_4
        mov r9d, r8d
        shl r9, 4
        mov r9d, dword[rdi + r9]
        mov r10d, esi
        shl r10, 4
        cmp r9d, dword[rdi + r10]
        jb objtool_LBB48_5
objtool_LBB48_4:
        mov esi, r8d
objtool_LBB48_5:
        mov r8d, esi
        shl r8, 4
        cmp eax, dword[rdi + r8]
        jae objtool_LBB48_7
        add r8, rdi
        shl rcx, 4
        movups xmm0, dqword[r8]
        movups dqword[rdi + rcx], xmm0
        jmp objtool_LBB48_1
objtool_LBB48_7:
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
        je objtool_LBB49_3
        mov eax, edi
        xor edx, edx
        div ecx
        test edx, edx
        je objtool_LBB49_3
        lea rax, [objtool_L_str_233]
        mov qword[transform_error], rax
        mov edi, 67108865
        jmp objtool_LBB49_5
objtool_LBB49_3:
        mov ecx, dword[stride]
        test ecx, ecx
        je objtool_LBB49_5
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
objtool_LBB49_5:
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
        ja objtool_LBB50_7
        mov rbx, rcx
        mov r12d, esi
        mov dword[rbp - 44], edi
        mov qword[rbp - 56], r8
        lea edi, [2*r13 + 6]
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB50_7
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
objtool_LBB50_3:
        sub r15d, 1
        jb objtool_LBB50_4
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
        jmp objtool_LBB50_3
objtool_LBB50_4:
        mov esi, r8d
        xor ecx, ecx
objtool_LBB50_5:
        cmp rsi, rcx
        je objtool_LBB50_6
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
        jmp objtool_LBB50_5
objtool_LBB50_6:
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
objtool_LBB50_7:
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
        jne objtool_LBB51_19
        xor r12d, r12d
        test al, al
        jne objtool_LBB51_28
        mov eax, 67108864
        sub eax, dword[used]
        shr eax, 1
        cmp rax, rbx
        jb objtool_LBB51_28
        test r14, r14
        je objtool_LBB51_4
objtool_LBB51_7:
        test rbx, rbx
        je objtool_LBB51_8
        mov r12, r15
        shr r12, 16
        mov eax, dword[hex_window]
        cmp eax, r12d
        je objtool_LBB51_17
        and word[rbp - 42], 0
        cmp r12d, 15
        ja objtool_LBB51_12
        mov eax, r12d
        shl al, 4
        mov byte[rbp - 42], al
        push 2
        pop rcx
        mov edi, ecx
        xor esi, esi
        lea rdx, [rbp - 42]
        jmp objtool_LBB51_15
objtool_LBB51_12:
        dec eax
        cmp eax, 14
        ja objtool_LBB51_14
        push 2
        pop rcx
        mov edi, ecx
        xor esi, esi
        lea rdx, [rbp - 42]
        call ihex_record
        test eax, eax
        je objtool_LBB51_27
objtool_LBB51_14:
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
objtool_LBB51_15:
        call ihex_record
        test eax, eax
        je objtool_LBB51_27
        mov dword[hex_window], r12d
objtool_LBB51_17:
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
        je objtool_LBB51_28
        mov eax, r13d
        add r15, rax
        sub rbx, rax
        add rax, r14
        test r14, r14
        cmovne r14, rax
        jmp objtool_LBB51_7
objtool_LBB51_19:
        xor r12d, r12d
        test al, al
        jne objtool_LBB51_28
        mov eax, 67108864
        sub eax, dword[used]
        shr eax, 1
        cmp rax, rbx
        jb objtool_LBB51_28
        test r14, r14
        je objtool_LBB51_22
objtool_LBB51_25:
        test rbx, rbx
        je objtool_LBB51_8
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
        jne objtool_LBB51_25
objtool_LBB51_27:
        xor r12d, r12d
        jmp objtool_LBB51_28
objtool_LBB51_8:
        push 1
        pop r12
objtool_LBB51_28:
        mov eax, r12d
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB51_4:
        mov al, byte[gap_byte]
        xor ecx, ecx
objtool_LBB51_5:
        cmp rcx, 16
        je objtool_LBB51_7
        mov byte[rbp + rcx - 304], al
        inc rcx
        jmp objtool_LBB51_5
objtool_LBB51_22:
        mov al, byte[gap_byte]
        xor ecx, ecx
objtool_LBB51_23:
        cmp rcx, 252
        je objtool_LBB51_25
        mov byte[rbp + rcx - 304], al
        inc rcx
        jmp objtool_LBB51_23
copy_bytes:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, edx
        mov r9d, dword[stride]
        test r9d, r9d
        je objtool_LBB52_1
        mov r10d, dword[lane]
        mov r11d, dword[lane_width]
        mov ebx, dword[reverse_group]
objtool_LBB52_9:
        mov r14d, ecx
        sub r14d, r10d
        jbe objtool_LBB52_16
        cmp r11d, r14d
        cmovb r14d, r11d
        add r14d, r10d
        mov r8d, r10d
objtool_LBB52_11:
        cmp r8d, r14d
        jae objtool_LBB52_12
        mov edx, r8d
        test ebx, ebx
        je objtool_LBB52_15
        mov eax, r8d
        xor edx, edx
        div ebx
        lea eax, [rbx + r8]
        sub eax, edx
        not edx
        add edx, eax
objtool_LBB52_15:
        mov eax, edx
        mov al, byte[rsi + rax]
        mov byte[rdi], al
        inc rdi
        inc r8d
        jmp objtool_LBB52_11
objtool_LBB52_12:
        add r10d, r9d
        jmp objtool_LBB52_9
objtool_LBB52_1:
        mov eax, dword[reverse_group]
        test rax, rax
        je objtool_LBB52_17
        xor edx, edx
        push -1
        pop r8
objtool_LBB52_3:
        cmp edx, ecx
        jae objtool_LBB52_16
        mov r10, rax
        mov r9, rax
objtool_LBB52_5:
        sub r9, 1
        jb objtool_LBB52_6
        add r10d, r8d
        mov r10b, byte[rsi + r10]
        mov byte[rdi], r10b
        inc rdi
        mov r10, r9
        jmp objtool_LBB52_5
objtool_LBB52_6:
        add edx, eax
        add r8, rax
        jmp objtool_LBB52_3
objtool_LBB52_16:
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB52_17:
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
        js objtool_LBB53_1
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
objtool_LBB53_3:
        cmp rdx, rsi
        je objtool_LBB53_4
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
        jmp objtool_LBB53_3
objtool_LBB53_4:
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
        jmp objtool_LBB53_5
objtool_LBB53_1:
        xor eax, eax
objtool_LBB53_5:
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
        ja objtool_LBB54_7
        cmp rsi, 1
        adc rsi, 0
        mov ecx, dword[used]
        mov edx, 4294967295
        add rdx, rsi
        add rdx, rcx
        neg rsi
        and rsi, rdx
        cmp esi, 67108864
        ja objtool_LBB54_7
        mov edx, 67108864
        sub edx, esi
        cmp rdx, rdi
        jb objtool_LBB54_7
        push rbp
        mov rbp, rsp
        mov edx, ecx
        add rcx, qword[result_bytes]
        mov eax, esi
        sub eax, edx
        xor edx, edx
objtool_LBB54_4:
        cmp rax, rdx
        je objtool_LBB54_6
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB54_4
objtool_LBB54_6:
        mov eax, esi
        add eax, edi
        mov dword[used], eax
        mov eax, esi
        pop rbp
objtool_LBB54_7:
        ret
section_tables:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[sec_count]
        mov eax, dword[add_count]
        cmp byte[editing], 0
        jne objtool_LBB55_2
        test eax, eax
        je objtool_LBB55_3
objtool_LBB55_2:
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
objtool_LBB55_3:
        imul edi, ebx, 161
        call section_workspace
        test eax, eax
        je objtool_LBB55_4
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
objtool_LBB55_6:
        cmp rdi, 64
        je objtool_LBB55_8
        mov byte[rsi + rdi], 0
        inc rdi
        jmp objtool_LBB55_6
objtool_LBB55_8:
        lea rcx, [rcx + 8*rcx]
        xor esi, esi
objtool_LBB55_9:
        cmp rcx, rsi
        je objtool_LBB55_11
        mov byte[rdx + rsi], 0
        inc rsi
        jmp objtool_LBB55_9
objtool_LBB55_11:
        and qword[rax], 0
        push 1
        pop rax
        jmp objtool_LBB55_12
objtool_LBB55_4:
        xor eax, eax
objtool_LBB55_12:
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
        jb objtool_LBB56_5
        xor ebx, ebx
        cmp edi, 169449922
        ja objtool_LBB56_6
        mov rax, qword[section_workspace.large]
        test rax, rax
        jne objtool_LBB56_4
        mov edi, 169449922
        call workspace
        mov qword[section_workspace.large], rax
        test rax, rax
        je objtool_LBB56_6
objtool_LBB56_4:
        mov qword[sections], rax
objtool_LBB56_5:
        mov ebx, r14d
objtool_LBB56_6:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
strings:
        xor eax, eax
        cmp dword[sec_count], edi
        jbe objtool_LBB57_6
        push rbp
        mov rbp, rsp
        mov rdx, qword[sections]
        mov ecx, edi
        mov rsi, rcx
        shl rsi, 6
        cmp dword[rdx + rsi + 4], 3
        jne objtool_LBB57_5
        mov rdx, qword[rdx + rsi + 32]
        test rdx, rdx
        je objtool_LBB57_5
        mov rsi, qword[payload]
        mov rcx, qword[rsi + 8*rcx]
        cmp byte[rcx], 0
        jne objtool_LBB57_5
        xor eax, eax
        cmp byte[rcx + rdx - 1], 0
        sete al
objtool_LBB57_5:
        pop rbp
objtool_LBB57_6:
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
        jae objtool_LBB58_2
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB58_2:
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
objtool_LBB59_1:
        cmp ecx, 21
        ja objtool_LBB59_2
        mov rdx, qword[rdi]
        cmp rdx, rsi
        jae objtool_LBB59_2
        lea r8, [rdx + 1]
        mov qword[rdi], r8
        movzx edx, byte[rdx]
        mov r8d, edx
        and r8d, 127
        shl r8d, cl
        or eax, r8d
        add ecx, 7
        test dl, dl
        js objtool_LBB59_1
        jmp objtool_LBB59_5
objtool_LBB59_2:
        xor eax, eax
objtool_LBB59_5:
        pop rbp
        ret
reloc_width:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 19]
        cmp eax, 5
        jb objtool_LBB60_21
        lea eax, [rdi - 27]
        cmp eax, 5
        jb objtool_LBB60_20
        lea eax, [rdi - 2]
        cmp eax, 3
        jb objtool_LBB60_21
        lea eax, [rdi - 6]
        cmp eax, 3
        jb objtool_LBB60_20
        lea eax, [rdi - 9]
        cmp eax, 3
        jb objtool_LBB60_21
        lea eax, [rdi - 16]
        cmp eax, 3
        jb objtool_LBB60_20
        lea eax, [rdi - 41]
        cmp eax, 3
        jb objtool_LBB60_21
        lea eax, [rdi - 12]
        cmp eax, 2
        jb objtool_LBB60_25
        lea eax, [rdi - 14]
        cmp eax, 2
        jb objtool_LBB60_24
        lea eax, [rdi - 24]
        cmp eax, 2
        jb objtool_LBB60_20
        lea eax, [rdi - 37]
        cmp eax, 2
        jb objtool_LBB60_20
        xor eax, eax
        test edi, edi
        je objtool_LBB60_23
        cmp edi, 1
        je objtool_LBB60_20
        cmp edi, 26
        je objtool_LBB60_21
        cmp edi, 32
        je objtool_LBB60_21
        cmp edi, 33
        je objtool_LBB60_20
        cmp edi, 34
        je objtool_LBB60_21
        cmp edi, 35
        je objtool_LBB60_23
        cmp edi, 36
        jne objtool_LBB60_26
        push 16
        jmp objtool_LBB60_22
objtool_LBB60_20:
        push 8
        jmp objtool_LBB60_22
objtool_LBB60_21:
        push 4
objtool_LBB60_22:
        pop rax
objtool_LBB60_23:
        pop rbp
        ret
objtool_LBB60_24:
        push 1
        jmp objtool_LBB60_22
objtool_LBB60_25:
        push 2
        jmp objtool_LBB60_22
objtool_LBB60_26:
        mov eax, 67108865
        jmp objtool_LBB60_23
symbol_section:
        mov eax, esi
        imul rax, rax, 24
        movzx eax, word[rdi + rax + 6]
        cmp ax, -1
        je objtool_LBB61_1
        xor ecx, ecx
        cmp ax, -256
        cmovae eax, ecx
        movzx eax, ax
        ret
objtool_LBB61_1:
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
        jne objtool_LBB62_11
        cmp byte[only], 1
        jne objtool_LBB62_3
        xor r14d, r14d
        xor edi, edi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB62_11
objtool_LBB62_3:
        lea rsi, [objtool_L_str_248]
        mov rdi, rbx
        call starts
        mov r14b, 1
        test eax, eax
        jne objtool_LBB62_8
        lea rsi, [objtool_L_str_247]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB62_8
        lea rsi, [objtool_L_str_249]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB62_8
        lea rsi, [objtool_L_str_260]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB62_8
        lea rsi, [objtool_L_str_261]
        mov rdi, rbx
        call same
        test eax, eax
        setne r14b
objtool_LBB62_8:
        mov r15d, dword[dwo]
        test r15d, r15d
        je objtool_LBB62_10
        lea rsi, [objtool_L_str_262]
        mov rdi, rbx
        call ends
        test eax, eax
        sete cl
        xor r14b, 1
        or r14b, cl
        cmp r15d, 2
        movzx r14d, r14b
        cmove r14d, eax
        jmp objtool_LBB62_11
objtool_LBB62_10:
        and r14b, byte[debug]
        xor r14b, 1
        movzx r14d, r14b
objtool_LBB62_11:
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
        je objtool_LBB63_8
        cmp qword[rcx + rdx + 32], 0
        je objtool_LBB63_8
        cmp byte[only], 0
        jne objtool_LBB63_4
        test byte[rcx + rdx + 8], 2
        je objtool_LBB63_8
objtool_LBB63_4:
        cmp dword[shstrings], edi
        je objtool_LBB63_8
        cmp dword[symtab], edi
        je objtool_LBB63_8
        cmp dword[strtab], edi
        je objtool_LBB63_8
        cmp dword[shndx], edi
        je objtool_LBB63_8
        mov rcx, qword[names]
        mov rdi, qword[rcx + 8*rax]
        pop rbp
        jmp selected
objtool_LBB63_8:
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
objtool_LBB64_1:
        dec ebx
        test ebx, ebx
        jle objtool_LBB64_2
        mov rdi, qword[r15 - 42]
        add r15, -24
        mov rsi, r12
        call pattern_match
        test eax, eax
        je objtool_LBB64_1
        mov byte[r15], 1
        mov r13b, byte[r15 - 2]
        mov rsi, qword[r15 - 10]
        cmp r13b, 61
        jne objtool_LBB64_3
        mov rbx, qword[rbp - 48]
        mov qword[rbx + 16], rsi
        jmp objtool_LBB64_9
objtool_LBB64_2:
        mov rsi, qword[rbp - 56]
objtool_LBB64_3:
        test r13b, r13b
        je objtool_LBB64_11
        movzx edx, r13b
        cmp edx, 61
        mov rbx, qword[rbp - 48]
        je objtool_LBB64_9
        lea rdi, [rbx + 16]
        call adjust
        test eax, eax
        je objtool_LBB64_10
objtool_LBB64_9:
        mov rax, qword[rbx + 16]
        add rax, qword[rbx + 32]
        jae objtool_LBB64_11
objtool_LBB64_10:
        lea rax, [objtool_L_str_263]
        mov qword[address_error], rax
        xor r14d, r14d
objtool_LBB64_11:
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
        jne objtool_LBB65_1
        test ebx, ebx
        je objtool_LBB65_13
objtool_LBB65_9:
        xor r10d, r10d
        cmp r11d, ecx
        jb objtool_LBB65_15
        sub esi, r11d
        jb objtool_LBB65_15
        xor r10d, r10d
        push 10
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp ebx, eax
        jbe objtool_LBB65_14
        jmp objtool_LBB65_15
objtool_LBB65_1:
        mov eax, esi
        sub eax, r11d
        setb dl
        xor r10d, r10d
        cmp ebx, 65535
        jne objtool_LBB65_15
        cmp r11d, ecx
        jb objtool_LBB65_15
        test dl, dl
        jne objtool_LBB65_15
        cmp eax, 10
        jb objtool_LBB65_15
        mov ebx, dword[rdi + r11]
        cmp ebx, 65536
        jb objtool_LBB65_15
        cmp dword[rdi + r11 + 4], 0
        jne objtool_LBB65_15
        cmp word[rdi + r11 + 8], 0
        jne objtool_LBB65_15
        dec ebx
        add r11d, 10
        jmp objtool_LBB65_9
objtool_LBB65_13:
        xor ebx, ebx
objtool_LBB65_14:
        mov dword[r8], r11d
        mov dword[r9], ebx
        push 1
        pop r10
objtool_LBB65_15:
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
        je objtool_LBB66_1
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB66_8
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB66_5
        mov rbx, qword[rax + 16]
objtool_LBB66_5:
        cmp qword[symbol_prefix], 0
        je objtool_LBB66_8
        mov rdi, rbx
        call length
        inc eax
        mov edi, dword[prefix_len]
        mov ecx, 67108864
        sub ecx, edi
        cmp eax, ecx
        jbe objtool_LBB66_7
objtool_LBB66_1:
        xor ebx, ebx
objtool_LBB66_8:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB66_7:
        mov r14, qword[name_buffer]
        add rdi, r14
        mov edx, eax
        mov rsi, rbx
        call memcpy
        mov rbx, r14
        jmp objtool_LBB66_8
reserve_name:
        push 1
        pop rax
        cmp byte[renaming], 1
        jne objtool_LBB67_14
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB67_13
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB67_4
        mov byte[rax + 44], 1
        movzx ecx, byte[rax + 45]
objtool_LBB67_11:
        mov dword[name_conflict], ecx
        jmp objtool_LBB67_12
objtool_LBB67_4:
        mov eax, dword[rule_count]
        xor r14d, r14d
        test eax, eax
        cmovle eax, r14d
        imul r12, rax, 48
        lea r15, [rules]
objtool_LBB67_5:
        cmp r12, r14
        je objtool_LBB67_9
        cmp dword[r14 + r15], 6
        jne objtool_LBB67_8
        mov rdi, qword[r14 + r15 + 16]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB67_10
objtool_LBB67_8:
        add r14, 48
        jmp objtool_LBB67_5
objtool_LBB67_9:
        mov ecx, dword[name_conflict]
objtool_LBB67_12:
        xor eax, eax
        test ecx, ecx
        sete al
objtool_LBB67_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
objtool_LBB67_14:
        ret
objtool_LBB67_10:
        mov byte[r14 + r15 + 45], 1
        movzx ecx, byte[r14 + r15 + 44]
        jmp objtool_LBB67_11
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
        je objtool_LBB68_1
        mov rdi, r15
        call length
        mov r14d, eax
        jmp objtool_LBB68_3
objtool_LBB68_1:
        xor r14d, r14d
objtool_LBB68_3:
        mov qword[rbp - 48], r12
        mov rdi, r12
        call length
        mov r12d, eax
        xor eax, eax
objtool_LBB68_4:
        cmp rax, 8
        je objtool_LBB68_6
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB68_4
objtool_LBB68_6:
        test r13d, r13d
        je objtool_LBB68_14
        test byte[short_coff_sections], 1
        je objtool_LBB68_14
        test r14d, r14d
        mov rax, r15
        cmove rax, qword[rbp - 48]
        cmp byte[rax], 47
        jne objtool_LBB68_10
        lea rax, [objtool_L_str_270]
        mov qword[transform_error], rax
        jmp objtool_LBB68_22
objtool_LBB68_14:
        lea eax, [r12 + r14]
        cmp eax, 8
        ja objtool_LBB68_21
        test r13d, r13d
        je objtool_LBB68_17
        test r14d, r14d
        mov rax, r15
        cmove rax, qword[rbp - 48]
        cmp byte[rax], 47
        jne objtool_LBB68_17
objtool_LBB68_21:
        mov rdi, r15
        mov rsi, qword[rbp - 48]
        call add_prefixed
        test eax, eax
        js objtool_LBB68_22
        mov ecx, eax
        sub ecx, dword[rbp - 52]
        test r13d, r13d
        je objtool_LBB68_30
        push 1
        pop rdi
        push 10
        pop rsi
        mov eax, ecx
objtool_LBB68_25:
        cmp eax, 9
        jbe objtool_LBB68_26
        inc edi
        xor edx, edx
        div esi
        jmp objtool_LBB68_25
objtool_LBB68_22:
        xor r14d, r14d
        jmp objtool_LBB68_32
objtool_LBB68_10:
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
        je objtool_LBB68_12
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r12
        call memcpy
objtool_LBB68_12:
        push 1
        pop r14
        test r13d, r13d
        je objtool_LBB68_32
        add rbx, r12
        mov edx, r13d
        mov rdi, rbx
        mov rsi, qword[rbp - 48]
        call memcpy
        jmp objtool_LBB68_32
objtool_LBB68_17:
        test r14d, r14d
        je objtool_LBB68_18
        mov r14d, r14d
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r14
        call memcpy
        jmp objtool_LBB68_20
objtool_LBB68_26:
        xor r14d, r14d
        cmp edi, 8
        jae objtool_LBB68_32
        mov byte[rbx], 47
        mov edi, edi
        push 1
        pop r14
        mov r8, rdi
objtool_LBB68_28:
        sub r8, 1
        jb objtool_LBB68_32
        mov eax, ecx
        xor edx, edx
        div esi
        or dl, 48
        mov byte[rbx + rdi], dl
        mov rdi, r8
        mov ecx, eax
        jmp objtool_LBB68_28
objtool_LBB68_30:
        mov dword[rbx + 4], ecx
        jmp objtool_LBB68_31
objtool_LBB68_18:
        xor r14d, r14d
objtool_LBB68_20:
        add rbx, r14
        mov edx, r12d
        mov rdi, rbx
        mov rsi, qword[rbp - 48]
        call memcpy
objtool_LBB68_31:
        push 1
        pop r14
objtool_LBB68_32:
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
        jbe objtool_LBB69_9
        cmp dword[shstrings], edi
        je objtool_LBB69_9
        cmp dword[symtab], edi
        je objtool_LBB69_9
        cmp dword[strtab], edi
        je objtool_LBB69_9
        cmp dword[shndx], edi
        je objtool_LBB69_9
        push rbp
        mov rbp, rsp
        mov rax, qword[alloc_prefix]
        test rax, rax
        je objtool_LBB69_7
        mov rcx, qword[sections]
        mov edx, edi
        shl rdx, 6
        test byte[rcx + rdx + 8], 2
        jne objtool_LBB69_8
objtool_LBB69_7:
        mov rax, qword[section_prefix]
objtool_LBB69_8:
        pop rbp
objtool_LBB69_9:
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
        je objtool_LBB70_6
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB70_6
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
        js objtool_LBB70_5
        mov r12d, eax
        mov rdi, r15
        call add_string
        test eax, eax
        js objtool_LBB70_5
        mov edi, r12d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov r13d, r12d
objtool_LBB70_5:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB70_6:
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
        js objtool_LBB71_2
        mov edi, r15d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
objtool_LBB71_2:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
symbol_name:
        cmp dword[input_format], 1
        jne objtool_LBB72_3
        mov eax, esi
        lea rcx, [resource_name]
        mov rax, qword[rcx + 8*rax]
        ret
objtool_LBB72_3:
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
objtool_LBB73_1:
        mov dword[rdi + 20], edx
        cmp edx, 8
        jb objtool_LBB73_4
        mov rcx, qword[rdi]
        cmp rcx, qword[rdi + 8]
        je objtool_LBB73_3
        lea rdx, [rcx + 1]
        mov qword[rdi], rdx
        mov byte[rcx], sil
        mov esi, dword[rdi + 16]
        mov edx, dword[rdi + 20]
        shr esi, 8
        mov dword[rdi + 16], esi
        add edx, -8
        jmp objtool_LBB73_1
objtool_LBB73_3:
        xor eax, eax
objtool_LBB73_4:
        pop rbp
        ret
send_literal:
        push rbp
        mov rbp, rsp
        cmp esi, 143
        ja objtool_LBB74_4
        add esi, 48
objtool_LBB74_2:
        push 8
        jmp objtool_LBB74_3
objtool_LBB74_4:
        cmp esi, 255
        ja objtool_LBB74_6
        or esi, 256
        push 9
        jmp objtool_LBB74_3
objtool_LBB74_6:
        cmp esi, 279
        ja objtool_LBB74_8
        add esi, -256
        push 7
objtool_LBB74_3:
        pop rdx
        pop rbp
        jmp send_code
objtool_LBB74_8:
        add esi, -88
        jmp objtool_LBB74_2
send_code:
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor esi, esi
        mov ecx, edx
objtool_LBB75_1:
        sub ecx, 1
        jb objtool_LBB75_3
        mov r8d, eax
        and r8d, 1
        lea esi, [r8 + 2*rsi]
        shr eax, 1
        jmp objtool_LBB75_1
objtool_LBB75_3:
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
        db 32,32,105,104,101,120,44,32,115,114,101,99,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,102,105,114,109,119,97,114,101,32,114,101,99,111,114,100,115,13,10,0
objtool_L_str_8:
        db 115,116,114,105,112,32,91,45,115,124,45,83,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,93,32,91,45,111,32,102,105,108,101,93,32,111,98,106,101,99,116,46,46,46,13,10,0
objtool_L_str_9:
        db 111,98,106,99,111,112,121,32,91,45,73,32,98,105,110,97,114,121,93,32,91,45,79,32,98,105,110,97,114,121,124,101,108,102,54,52,45,120,56,54,45,54,52,93,32,105,110,112,117,116,32,91,111,117,116,112,117,116,93,13,10,32,32,45,79,32,105,104,101,120,32,91,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,93,32,32,32,45,73,32,105,104,101,120,32,45,79,32,98,105,110,97,114,121,13,10,32,32,45,79,32,115,114,101,99,32,91,45,45,115,114,101,99,45,108,101,110,32,98,121,116,101,115,93,32,91,45,45,115,114,101,99,45,102,111,114,99,101,83,51,93,32,91,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,93,13,10,32,32,45,73,32,115,114,101,99,32,45,79,32,98,105,110,97,114,121,124,105,104,101,120,124,115,114,101,99,13,10,32,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,99,111,117,110,116,32,32,32,45,105,32,115,116,114,105,100,101,32,45,98,32,98,121,116,101,32,91,45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,32,119,105,100,116,104,93,13,10,32,32,45,45,103,97,112,45,102,105,108,108,32,98,121,116,101,32,32,32,45,45,112,97,100,45,116,111,32,101,110,100,45,97,100,100,114,101,115,115,13,10,32,32,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,32,32,32,45,45,99,104,97,110,103,101,45,115,116,97,114,116,32,100,101,108,116,97,32,32,32,45,45,99,104,97,110,103,101,45,97,100,100,114,101,115,115,101,115,32,100,101,108,116,97,13,10,32,32,45,45,97,100,106,117,115,116,45,115,116,97,114,116,32,100,101,108,116,97,32,32,32,45,45,97,100,106,117,115,116,45,118,109,97,32,100,101,108,116,97,13,10,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,97,100,100,114,101,115,115,32,110,97,109,101,123,61,124,43,124,45,125,118,97,108,117,101,32,32,32,45,45,110,111,45,99,104,97,110,103,101,45,119,97,114,110,105,110,103,115,13,10,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,32,40,69,76,70,54,52,41,32,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,32,40,98,105,110,97,114,121,41,13,10,32,32,45,106,32,115,101,99,116,105,111,110,32,32,32,45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,32,111,108,100,61,110,101,119,91,44,102,108,97,103,115,93,32,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,32,111,108,100,61,110,101,119,13,10,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,32,102,105,108,101,32,32,32,45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,32,112,114,101,102,105,120,13,10,32,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,108,111,99,97,108,124,103,108,111,98,97,108,124,119,101,97,107,93,91,44,102,117,110,99,116,105,111,110,124,111,98,106,101,99,116,93,91,44,98,101,102,111,114,101,61,110,97,109,101,93,13,10,32,32,45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,32,32,32,45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,13,10,32,32,45,45,108,111,110,103,45,115,101,99,116,105,111,110,45,110,97,109,101,115,32,101,110,97,98,108,101,124,100,105,115,97,98,108,101,124,107,101,101,112,32,32,40,67,79,70,70,41,13,10,32,32,45,76,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,13,10,32,32,45,71,32,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,87,32,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,119,101,97,107,101,110,13,10,32,32,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,32,110,97,109,101,13,10,32,32,45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,115,121,109,98,111,108,115,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,124,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,97,100,100,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,13,10,32,32,45,45,101,120,116,114,97,99,116,45,115,121,109,98,111,108,32,32,40,107,101,101,112,32,115,121,109,98,111,108,115,32,119,105,116,104,111,117,116,32,115,101,99,116,105,111,110,32,100,97,116,97,32,111,114,32,114,101,108,111,99,97,116,105,111,110,115,41,13,10,32,32,45,45,101,120,116,114,97,99,116,45,100,119,111,32,32,40,114,101,116,97,105,110,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,32,111,110,108,121,41,13,10,32,32,45,45,99,111,109,112,114,101,115,115,45,100,101,98,117,103,45,115,101,99,116,105,111,110,115,91,61,122,108,105,98,124,122,108,105,98,45,103,97,98,105,124,122,108,105,98,45,103,110,117,124,110,111,110,101,93,13,10,32,32,45,45,100,101,99,111,109,112,114,101,115,115,45,100,101,98,117,103,45,115,101,99,116,105,111,110,115,32,32,40,69,76,70,54,52,32,122,108,105,98,32,68,87,65,82,70,41,13,10,32,32,45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,32,102,105,108,101,13,10,32,32,45,45,100,117,109,112,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,32,110,97,109,101,61,102,108,97,103,115,13,10,0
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
        db 45,45,98,105,110,97,114,121,45,97,114,99,104,105,116,101,99,116,117,114,101,0
objtool_L_str_73:
        db 45,45,103,97,112,45,102,105,108,108,0
objtool_L_str_74:
        db 45,45,112,97,100,45,116,111,0
objtool_L_str_75:
        db 45,45,115,101,116,45,115,116,97,114,116,0
objtool_L_str_76:
        db 45,45,99,104,97,110,103,101,45,115,116,97,114,116,0
objtool_L_str_77:
        db 45,45,97,100,106,117,115,116,45,115,116,97,114,116,0
objtool_L_str_78:
        db 45,45,99,104,97,110,103,101,45,97,100,100,114,101,115,115,101,115,0
objtool_L_str_79:
        db 45,45,97,100,106,117,115,116,45,118,109,97,0
objtool_L_str_80:
        db 45,45,115,114,101,99,45,108,101,110,0
objtool_L_str_81:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,97,100,100,114,101,115,115,0
objtool_L_str_82:
        db 45,45,97,100,106,117,115,116,45,115,101,99,116,105,111,110,45,118,109,97,0
objtool_L_str_83:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,0
objtool_L_str_84:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,0
objtool_L_str_85:
        db 45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
objtool_L_str_86:
        db 45,45,98,121,116,101,0
objtool_L_str_87:
        db 45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,0
objtool_L_str_88:
        db 45,45,105,110,116,101,114,108,101,97,118,101,0
objtool_L_str_89:
        db 52,0
objtool_L_str_90:
        db 45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,0
objtool_L_str_91:
        db 45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,0
objtool_L_str_92:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,0
objtool_L_str_93:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,0
objtool_L_str_94:
        db 45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,0
objtool_L_str_95:
        db 45,45,107,101,101,112,45,115,121,109,98,111,108,115,0
objtool_L_str_96:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,0
objtool_L_str_97:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_98:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_99:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,0
objtool_L_str_100:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,0
objtool_L_str_101:
        db 45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,0
objtool_L_str_102:
        db 45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,0
objtool_L_str_103:
        db 45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,0
objtool_L_str_104:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_105:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_106:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,0
objtool_L_str_107:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,0
objtool_L_str_108:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,0
objtool_L_str_109:
        db 45,45,97,100,100,45,115,101,99,116,105,111,110,0
objtool_L_str_110:
        db 45,45,97,100,100,45,115,121,109,98,111,108,0
objtool_L_str_111:
        db 45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,0
objtool_L_str_112:
        db 45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,0
objtool_L_str_113:
        db 45,45,100,117,109,112,45,115,101,99,116,105,111,110,0
objtool_L_str_114:
        db 100,105,115,97,98,108,101,0
objtool_L_str_115:
        db 101,110,97,98,108,101,0
objtool_L_str_116:
        db 107,101,101,112,0
objtool_L_str_117:
        db 117,110,107,110,111,119,110,32,108,111,110,103,32,115,101,99,116,105,111,110,32,110,97,109,101,115,32,111,112,116,105,111,110,0
objtool_L_str_118:
        db 101,120,112,101,99,116,101,100,32,115,101,99,116,105,111,110,123,61,124,43,124,45,125,97,100,100,114,101,115,115,0
objtool_L_str_119:
        db 105,110,118,97,108,105,100,32,102,105,108,108,32,118,97,108,117,101,32,111,114,32,112,97,100,100,105,110,103,32,97,100,100,114,101,115,115,0
objtool_L_str_120:
        db 111,98,106,99,111,112,121,58,32,119,97,114,110,105,110,103,58,32,116,114,117,110,99,97,116,105,110,103,32,45,45,103,97,112,45,102,105,108,108,32,116,111,32,111,110,101,32,98,121,116,101,13,10,0
objtool_L_str_121:
        db 45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,114,101,113,117,105,114,101,115,32,97,32,112,111,115,105,116,105,118,101,32,101,118,101,110,32,110,117,109,98,101,114,0
objtool_L_str_122:
        db 105,110,118,97,108,105,100,32,105,110,116,101,114,108,101,97,118,101,32,112,97,114,97,109,101,116,101,114,0
objtool_L_str_123:
        db 98,97,100,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,102,108,97,103,115,93,0
objtool_L_str_124:
        db 46,103,110,117,95,100,101,98,117,103,108,105,110,107,0
objtool_L_str_125:
        db 105,51,56,54,58,120,56,54,45,54,52,0
objtool_L_str_126:
        db 120,56,54,45,54,52,0
objtool_L_str_127:
        db 45,45,115,114,101,99,45,108,101,110,32,97,110,100,32,45,45,115,114,101,99,45,102,111,114,99,101,83,51,32,114,101,113,117,105,114,101,32,83,45,114,101,99,111,114,100,32,111,117,116,112,117,116,0
objtool_L_str_128:
        db 101,110,116,114,121,32,97,100,100,114,101,115,115,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,44,32,73,110,116,101,108,32,72,69,88,32,111,114,32,83,45,114,101,99,111,114,100,32,111,117,116,112,117,116,0
objtool_L_str_129:
        db 102,105,114,109,119,97,114,101,32,105,110,112,117,116,32,114,101,113,117,105,114,101,115,32,98,105,110,97,114,121,44,32,105,104,101,120,32,111,114,32,115,114,101,99,32,111,117,116,112,117,116,32,119,105,116,104,111,117,116,32,115,101,99,116,105,111,110,32,101,100,105,116,115,0
objtool_L_str_130:
        db 45,45,101,120,116,114,97,99,116,45,115,121,109,98,111,108,32,114,101,113,117,105,114,101,115,32,111,98,106,101,99,116,32,111,117,116,112,117,116,32,119,105,116,104,111,117,116,32,99,111,110,116,101,110,116,32,116,114,97,110,115,102,111,114,109,115,32,111,114,32,100,101,98,117,103,32,115,112,108,105,116,116,105,110,103,0
objtool_L_str_131:
        db 99,97,110,110,111,116,32,117,112,100,97,116,101,32,97,32,115,101,99,116,105,111,110,32,99,108,101,97,114,101,100,32,98,121,32,45,45,101,120,116,114,97,99,116,45,115,121,109,98,111,108,0
objtool_L_str_132:
        db 99,111,109,112,114,101,115,115,32,100,101,98,117,103,32,115,101,99,116,105,111,110,115,32,98,101,102,111,114,101,32,97,100,100,105,110,103,32,97,32,115,101,99,116,105,111,110,32,112,114,101,102,105,120,0
objtool_L_str_133:
        db 100,101,98,117,103,32,99,111,109,112,114,101,115,115,105,111,110,32,111,112,116,105,111,110,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,111,98,106,101,99,116,115,32,119,105,116,104,111,117,116,32,98,121,116,101,32,111,114,32,115,101,99,116,105,111,110,32,102,105,108,101,32,101,100,105,116,115,0
objtool_L_str_134:
        db 117,115,101,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,32,102,111,114,32,98,105,110,97,114,121,32,111,114,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,32,102,111,114,32,69,76,70,54,52,0
objtool_L_str_135:
        db 112,97,100,100,105,110,103,32,114,101,113,117,105,114,101,115,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,111,114,32,97,32,98,105,110,97,114,121,32,114,101,115,111,117,114,99,101,0
objtool_L_str_136:
        db 45,45,105,110,116,101,114,108,101,97,118,101,32,114,101,113,117,105,114,101,115,32,45,45,98,121,116,101,32,97,110,100,32,97,32,114,97,110,103,101,32,119,105,116,104,105,110,32,116,104,101,32,115,116,114,105,100,101,0
objtool_L_str_137:
        db 98,105,110,97,114,121,0
objtool_L_str_138:
        db 105,104,101,120,0
objtool_L_str_139:
        db 115,114,101,99,0
objtool_L_str_140:
        db 101,108,102,54,52,45,120,56,54,45,54,52,0
objtool_L_str_141:
        db 112,101,45,120,56,54,45,54,52,0
objtool_L_str_142:
        db 112,101,105,45,120,56,54,45,54,52,0
objtool_L_str_143:
        db 99,97,110,110,111,116,32,98,111,116,104,32,115,101,116,32,97,110,100,32,97,100,106,117,115,116,32,97,32,115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,0
objtool_L_str_144:
        db 99,97,110,110,111,116,32,114,101,97,100,32,114,101,110,97,109,101,32,102,105,108,101,32,111,114,32,109,97,112,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_145:
        db 101,109,112,116,121,44,32,111,118,101,114,115,105,122,101,100,32,111,114,32,117,110,114,101,97,100,97,98,108,101,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_146:
        db 101,120,112,101,99,116,101,100,32,116,119,111,32,110,97,109,101,115,32,112,101,114,32,114,101,110,97,109,101,32,108,105,110,101,0
objtool_L_str_147:
        db 105,110,118,97,108,105,100,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_148:
        db 239,187,191,0
objtool_L_str_149:
        db 111,98,106,99,111,112,121,58,32,0
objtool_L_str_150:
        db 58,0
objtool_L_str_151:
        db 58,32,105,103,110,111,114,105,110,103,32,101,120,116,114,97,32,116,101,120,116,32,105,110,32,115,121,109,98,111,108,32,108,105,115,116,13,10,0
objtool_L_str_152:
        db 116,111,111,32,109,97,110,121,32,115,121,109,98,111,108,32,114,117,108,101,115,0
objtool_L_str_153:
        db 109,117,108,116,105,112,108,101,32,114,101,100,101,102,105,110,105,116,105,111,110,115,32,111,102,32,111,110,101,32,115,121,109,98,111,108,0
objtool_L_str_154:
        db 100,117,112,108,105,99,97,116,101,32,115,121,109,98,111,108,32,114,101,110,97,109,101,32,116,97,114,103,101,116,0
objtool_L_str_155:
        db 100,117,112,108,105,99,97,116,101,32,97,100,100,101,100,32,115,121,109,98,111,108,0
objtool_L_str_156:
        db 108,111,99,97,108,0
objtool_L_str_157:
        db 103,108,111,98,97,108,0
objtool_L_str_158:
        db 101,120,112,111,114,116,0
objtool_L_str_159:
        db 119,101,97,107,0
objtool_L_str_160:
        db 102,117,110,99,116,105,111,110,0
objtool_L_str_161:
        db 111,98,106,101,99,116,0
objtool_L_str_162:
        db 98,101,102,111,114,101,61,0
objtool_L_str_163:
        db 115,101,99,116,105,111,110,32,98,111,116,104,32,99,111,112,105,101,100,32,97,110,100,32,114,101,109,111,118,101,100,0
objtool_L_str_164:
        db 97,108,108,111,99,0
objtool_L_str_165:
        db 108,111,97,100,0
objtool_L_str_166:
        db 99,111,100,101,0
objtool_L_str_167:
        db 100,97,116,97,0
objtool_L_str_168:
        db 114,101,97,100,111,110,108,121,0
objtool_L_str_169:
        db 100,101,98,117,103,0
objtool_L_str_170:
        db 115,104,97,114,101,0
objtool_L_str_171:
        db 110,111,108,111,97,100,0
objtool_L_str_172:
        db 99,111,110,116,101,110,116,115,0
objtool_L_str_173:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,100,97,116,101,115,0
objtool_L_str_174:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,111,114,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_175:
        db 99,111,110,102,108,105,99,116,105,110,103,32,111,114,32,112,114,111,116,101,99,116,101,100,32,111,117,116,112,117,116,32,112,97,116,104,0
objtool_L_str_176:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,101,99,116,105,111,110,32,102,105,108,101,32,111,114,32,112,97,121,108,111,97,100,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_177:
        db 99,111,112,121,32,0
objtool_L_str_178:
        db 32,45,62,32,0
objtool_L_str_179:
        db 33,60,97,114,99,104,62,10,0
objtool_L_str_180:
        db 99,97,110,110,111,116,32,115,97,118,101,32,115,101,99,116,105,111,110,32,100,117,109,112,0
objtool_L_str_181:
        db 99,97,110,110,111,116,32,115,97,118,101,32,111,117,116,112,117,116,0
objtool_L_str_182:
        db 99,97,110,110,111,116,32,115,101,116,32,111,117,116,112,117,116,32,100,97,116,101,115,0
objtool_L_str_183:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,32,115,101,99,116,105,111,110,32,102,114,111,109,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_184:
        db 99,97,110,110,111,116,32,102,108,97,116,116,101,110,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_185:
        db 105,110,118,97,108,105,100,32,83,121,115,116,101,109,32,86,32,111,114,32,66,83,68,32,97,114,99,104,105,118,101,0
objtool_L_str_186:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,97,114,99,104,105,118,101,0
objtool_L_str_187:
        db 117,110,101,120,112,101,99,116,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,32,102,111,114,109,97,116,0
objtool_L_str_188:
        db 117,110,114,101,99,111,103,110,105,122,101,100,32,105,110,100,101,120,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,0
objtool_L_str_189:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_190:
        db 35,49,47,0
objtool_L_str_191:
        db 97,114,99,104,105,118,101,32,111,114,32,115,121,109,98,111,108,32,105,110,100,101,120,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_192:
        db 47,83,89,77,54,52,47,0
objtool_L_str_193:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
objtool_L_str_194:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
objtool_L_str_195:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
objtool_L_str_196:
        db 95,95,46,83,89,77,68,69,70,0
objtool_L_str_197:
        db 49,48,48,54,52,52,0
objtool_L_str_198:
        db 105,110,118,97,108,105,100,32,65,77,68,54,52,32,115,104,111,114,116,32,105,109,112,111,114,116,32,104,101,97,100,101,114,0
objtool_L_str_199:
        db 98,97,100,32,105,109,112,111,114,116,32,115,105,122,101,0
objtool_L_str_200:
        db 98,97,100,32,105,109,112,111,114,116,32,112,97,100,100,105,110,103,0
objtool_L_str_201:
        db 98,97,100,32,105,109,112,111,114,116,32,116,121,112,101,32,111,114,32,111,114,100,105,110,97,108,0
objtool_L_str_202:
        db 105,110,118,97,108,105,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_203:
        db 117,110,101,120,112,101,99,116,101,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,100,97,116,97,0
objtool_L_str_204:
        db 99,97,110,110,111,116,32,99,104,97,110,103,101,32,97,100,100,114,101,115,115,101,115,32,105,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_205:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,115,101,99,116,105,111,110,115,32,102,114,111,109,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_206:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,105,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_207:
        db 69,76,70,32,111,112,101,114,97,116,105,111,110,32,111,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_208:
        db 95,95,105,109,112,95,0
objtool_L_str_209:
        db 99,97,110,110,111,116,32,115,116,114,105,112,32,97,32,67,79,70,70,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_210:
        db 99,97,110,110,111,116,32,114,101,110,97,109,101,32,111,114,32,115,104,97,100,111,119,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_211:
        db 35,49,47,50,48,32,32,32,32,32,32,32,32,32,32,32,0
objtool_L_str_212:
        db 99,97,110,110,111,116,32,99,111,109,98,105,110,101,32,98,121,116,101,32,116,114,97,110,115,102,111,114,109,115,32,119,105,116,104,32,115,101,99,116,105,111,110,32,102,105,108,101,115,32,111,114,32,100,101,98,117,103,32,115,112,108,105,116,116,105,110,103,0
objtool_L_str_213:
        db 105,110,118,97,108,105,100,44,32,111,118,101,114,108,97,112,112,105,110,103,32,111,114,32,111,118,101,114,115,105,122,101,100,32,102,105,114,109,119,97,114,101,32,105,110,112,117,116,0
objtool_L_str_214:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
objtool_L_str_215:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,69,76,70,54,52,32,105,110,112,117,116,0
objtool_L_str_216:
        db 117,110,115,117,112,112,111,114,116,101,100,32,105,110,112,117,116,32,102,111,114,109,97,116,0
objtool_L_str_217:
        db 115,121,109,98,111,108,32,98,105,110,100,105,110,103,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_218:
        db 115,112,108,105,116,32,68,87,65,82,70,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,0
objtool_L_str_219:
        db 115,101,112,97,114,97,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_220:
        db 100,101,98,117,103,32,99,111,109,112,114,101,115,115,105,111,110,32,111,112,116,105,111,110,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,105,110,112,117,116,0
objtool_L_str_221:
        db 115,101,99,116,105,111,110,32,109,97,116,99,104,101,115,32,98,111,116,104,32,114,101,109,111,118,101,32,97,110,100,32,99,111,112,121,32,111,112,116,105,111,110,115,0
objtool_L_str_222:
        db 115,101,99,116,105,111,110,32,102,105,108,101,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,111,98,106,101,99,116,115,0
objtool_L_str_223:
        db 105,110,118,97,108,105,100,32,111,114,32,97,109,98,105,103,117,111,117,115,32,69,76,70,32,108,111,97,100,32,115,101,103,109,101,110,116,115,0
objtool_L_str_224:
        db 105,110,118,97,108,105,100,32,111,114,32,111,118,101,114,115,105,122,101,100,32,102,105,114,109,119,97,114,101,32,108,97,121,111,117,116,0
objtool_L_str_225:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,115,101,108,101,99,116,101,100,32,115,101,99,116,105,111,110,115,0
objtool_L_str_226:
        db 99,97,110,110,111,116,32,101,100,105,116,32,97,100,100,114,101,115,115,101,115,32,105,110,32,67,79,70,70,32,111,117,116,112,117,116,0
objtool_L_str_227:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,67,79,70,70,32,116,111,32,69,76,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_228:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,67,79,70,70,32,111,98,106,101,99,116,0
objtool_L_str_229:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,69,76,70,32,116,111,32,67,79,70,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_230:
        db 101,110,116,114,121,32,97,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_231:
        db 99,97,110,110,111,116,32,97,100,100,32,115,121,109,98,111,108,115,32,116,111,32,116,104,105,115,32,111,98,106,101,99,116,0
objtool_L_str_232:
        db 105,110,118,97,108,105,100,32,115,101,99,116,105,111,110,44,32,114,101,113,117,105,114,101,100,32,115,121,109,98,111,108,32,111,114,32,111,117,116,112,117,116,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_233:
        db 115,101,99,116,105,111,110,32,108,101,110,103,116,104,32,109,117,115,116,32,98,101,32,100,105,118,105,115,105,98,108,101,32,98,121,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
        align 16
ihex_byte.digits:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
objtool_L_str_234:
        db 127,69,76,70,2,1,1,0
objtool_L_str_235:
        db 46,100,97,116,97,0
objtool_L_str_236:
        db 46,115,121,109,116,97,98,0
objtool_L_str_237:
        db 46,115,116,114,116,97,98,0
objtool_L_str_238:
        db 46,115,104,115,116,114,116,97,98,0
objtool_L_str_239:
        db 1 dup 0
objtool_L_str_240:
        db 95,98,105,110,97,114,121,95,0
objtool_L_str_241:
        db 95,115,116,97,114,116,0
objtool_L_str_242:
        db 95,101,110,100,0
objtool_L_str_243:
        db 95,115,105,122,101,0
objtool_L_str_244:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,99,111,109,112,114,101,115,115,101,100,32,100,101,98,117,103,32,115,101,99,116,105,111,110,0
objtool_L_str_245:
        db 46,101,104,95,102,114,97,109,101,0
objtool_L_str_246:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
objtool_L_str_247:
        db 46,122,100,101,98,117,103,0
objtool_L_str_248:
        db 46,100,101,98,117,103,0
        align 16
coff_read.uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
objtool_L_str_249:
        db 46,115,116,97,98,0
objtool_L_str_250:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,105,46,0
objtool_L_str_251:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,116,46,0
objtool_L_str_252:
        db 97,109,98,105,103,117,111,117,115,32,115,101,99,116,105,111,110,32,110,97,109,101,0
objtool_L_str_253:
        db 115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_254:
        db 115,101,99,116,105,111,110,32,104,97,115,32,110,111,32,101,100,105,116,97,98,108,101,32,99,111,110,116,101,110,116,115,0
objtool_L_str_255:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,110,32,101,109,112,116,121,32,115,101,99,116,105,111,110,0
objtool_L_str_256:
        db 99,97,110,110,111,116,32,117,112,100,97,116,101,32,97,110,32,101,120,99,108,117,100,101,100,32,115,101,99,116,105,111,110,0
objtool_L_str_257:
        db 100,101,99,111,109,112,114,101,115,115,32,100,101,98,117,103,32,115,101,99,116,105,111,110,115,32,98,101,102,111,114,101,32,117,112,100,97,116,105,110,103,32,116,104,101,109,0
objtool_L_str_258:
        db 116,111,111,32,109,97,110,121,32,115,101,99,116,105,111,110,115,0
objtool_L_str_259:
        db 112,97,114,116,105,97,108,32,115,101,99,116,105,111,110,32,101,110,116,114,121,0
objtool_L_str_260:
        db 46,103,100,98,95,105,110,100,101,120,0
objtool_L_str_261:
        db 46,108,105,110,101,0
objtool_L_str_262:
        db 46,100,119,111,0
objtool_L_str_263:
        db 115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_264:
        db 111,118,101,114,108,97,112,112,105,110,103,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,115,101,99,116,105,111,110,115,0
objtool_L_str_265:
        db 112,97,100,100,101,100,32,98,105,110,97,114,121,32,101,120,99,101,101,100,115,32,102,105,108,101,32,108,105,109,105,116,0
objtool_L_str_266:
        db 105,110,99,111,109,112,97,116,105,98,108,101,32,67,79,70,70,32,115,101,99,116,105,111,110,32,115,116,111,114,97,103,101,32,102,108,97,103,115,0
objtool_L_str_267:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,114,101,108,111,99,97,116,105,111,110,115,0
objtool_L_str_268:
        db 46,76,0
objtool_L_str_269:
        db 99,97,110,110,111,116,32,105,110,116,101,114,108,101,97,118,101,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,115,121,109,98,111,108,115,0
objtool_L_str_270:
        db 99,97,110,110,111,116,32,101,110,99,111,100,101,32,97,32,108,101,97,100,105,110,103,32,115,108,97,115,104,32,105,110,32,97,32,115,104,111,114,116,32,67,79,70,70,32,115,101,99,116,105,111,110,32,110,97,109,101,0
        align 8
prepare_additions.zero:
        db 24 dup 0
objtool_L_str_271:
        db 46,115,121,109,116,97,98,95,115,104,110,100,120,0
objtool_L_str_272:
        db 46,114,101,108,97,0
objtool_L_str_273:
        db 100,101,98,117,103,44,32,115,104,97,114,101,32,97,110,100,32,110,111,108,111,97,100,32,102,108,97,103,115,32,114,101,113,117,105,114,101,32,67,79,70,70,32,111,117,116,112,117,116,0
objtool_L_str_274:
        db 76,36,0
objtool_L_str_275:
        db 46,107,54,52,46,108,105,110,101,46,0
objtool_L_str_276:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,0
objtool_L_str_277:
        db 98,101,102,111,114,101,32,115,121,109,98,111,108,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_278:
        db 97,109,98,105,103,117,111,117,115,32,111,114,32,105,110,118,97,108,105,100,32,97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,111,114,32,111,102,102,115,101,116,0
objtool_L_str_279:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_280:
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
