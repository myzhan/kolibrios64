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
        push 1
        pop rax
        mov qword[rbp - 224], rax
        mov ebx, 0
        test rdi, rdi
        je objtool_LBB3_24
        push -1
        pop rax
        xor ebx, ebx
        lea rcx, [arguments]
        lea rdx, [paths]
        xor r12d, r12d
objtool_LBB3_2:
        mov r10b, byte[rdi]
        test r10b, r10b
        je objtool_LBB3_23
        lea r8, [rcx + r12]
objtool_LBB3_4:
        cmp r10b, 9
        je objtool_LBB3_6
        movzx r9d, r10b
        cmp r9d, 32
        jne objtool_LBB3_7
objtool_LBB3_6:
        mov r10b, byte[rdi + 1]
        inc rdi
        jmp objtool_LBB3_4
objtool_LBB3_7:
        test r9d, r9d
        je objtool_LBB3_23
        xor r11d, r11d
        mov r9, r12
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
        movzx r14d, r10b
        cmp r14d, 9
        je objtool_LBB3_20
        cmp r14d, 32
        je objtool_LBB3_20
objtool_LBB3_15:
        xor r13d, r13d
        mov r15b, 1
        cmp r10b, 32
        jb objtool_LBB3_413
        cmp r9, 4094
        jg objtool_LBB3_413
        mov byte[r9 + rcx], r10b
        inc r9
        jmp objtool_LBB3_19
objtool_LBB3_18:
        xor r10d, r10d
        test r11d, r11d
        sete r10b
        mov r11d, r10d
objtool_LBB3_19:
        mov r10b, byte[rdi + 1]
        inc rdi
        jmp objtool_LBB3_9
objtool_LBB3_20:
        xor r13d, r13d
        mov r15b, 1
        test r11d, r11d
        jne objtool_LBB3_413
        cmp r9, r12
        je objtool_LBB3_413
        mov byte[r9 + rcx], 0
        inc r9
        mov qword[rdx + 8*rbx], r8
        inc rbx
        mov r12, r9
        jmp objtool_LBB3_2
objtool_LBB3_23:
        test ebx, ebx
        js objtool_LBB3_404
objtool_LBB3_24:
        mov dword[rbp - 52], esi
        mov dword[lane_width], 1
        mov dword[srec_chunk], 16
        lea rdx, [paths]
        lea rax, [objtool_L_str_90]
        mov qword[rbp - 240], rax
        lea rsi, [files]
        xor r14d, r14d
        mov dword[rbp - 144], 0
        mov dword[rbp - 200], 0
        xor r13d, r13d
objtool_LBB3_25:
        cmp r14d, ebx
        jge objtool_LBB3_372
        movsxd rax, r14d
        mov r12, qword[rdx + 8*rax]
        test r13d, r13d
        jne objtool_LBB3_30
        cmp byte[r12], 45
        jne objtool_LBB3_30
        mov rdi, r12
        lea rsi, [objtool_L_str_11]
        call same
        test eax, eax
        je objtool_LBB3_32
        push 1
        pop r13
        jmp objtool_LBB3_43
objtool_LBB3_30:
        movsxd rax, dword[file_count]
        lea ecx, [rax + 1]
        mov dword[file_count], ecx
        mov qword[rsi + 8*rax], r12
objtool_LBB3_31:
        inc r14d
        jmp objtool_LBB3_25
objtool_LBB3_32:
        mov rdi, r12
        lea rsi, [objtool_L_str_12]
        call same
        test eax, eax
        jne objtool_LBB3_415
        mov rdi, r12
        lea rsi, [objtool_L_str_13]
        call same
        test eax, eax
        jne objtool_LBB3_415
        mov rdi, r12
        lea rsi, [objtool_L_str_14]
        call same
        mov r15b, 1
        test eax, eax
        jne objtool_LBB3_416
        mov rdi, r12
        lea rsi, [objtool_L_str_15]
        call same
        test eax, eax
        jne objtool_LBB3_416
        mov rdi, r12
        lea rsi, [objtool_L_str_16]
        call same
        test eax, eax
        je objtool_LBB3_38
        mov byte[wildcard], 1
        jmp objtool_LBB3_42
objtool_LBB3_38:
        mov rdi, r12
        lea rsi, [objtool_L_str_17]
        call same
        test eax, eax
        je objtool_LBB3_40
        mov byte[verbose], 1
        jmp objtool_LBB3_42
objtool_LBB3_40:
        mov rdi, r12
        lea rsi, [objtool_L_str_18]
        call same
        test eax, eax
        je objtool_LBB3_44
        mov byte[preserve_dates], 1
objtool_LBB3_42:
        xor r13d, r13d
objtool_LBB3_43:
        lea rdx, [paths]
        lea rsi, [files]
        jmp objtool_LBB3_31
objtool_LBB3_44:
        cmp dword[rbp - 52], 0
        je objtool_LBB3_47
objtool_LBB3_45:
        mov rdi, r12
        lea rsi, [objtool_L_str_26]
        call same
        test eax, eax
        je objtool_LBB3_50
        mov byte[deterministic], 1
        jmp objtool_LBB3_42
objtool_LBB3_47:
        mov rdi, r12
        lea rsi, [objtool_L_str_19]
        call same
        test eax, eax
        jne objtool_LBB3_49
        mov rdi, r12
        lea rsi, [objtool_L_str_20]
        call same
        test eax, eax
        je objtool_LBB3_54
objtool_LBB3_49:
        mov byte[decompress], 1
        jmp objtool_LBB3_42
objtool_LBB3_50:
        mov rdi, r12
        lea rsi, [objtool_L_str_27]
        call same
        test eax, eax
        je objtool_LBB3_52
        mov byte[deterministic], 0
        jmp objtool_LBB3_42
objtool_LBB3_52:
        mov rdi, r12
        lea rsi, [objtool_L_str_28]
        call same
        push 1
        pop rcx
        test eax, eax
        je objtool_LBB3_56
objtool_LBB3_53:
        mov dword[dwo], ecx
        xor r13d, r13d
        mov byte[unused], r13b
        mov byte[debug], r13b
        mov byte[all], r13b
        mov byte[debug_only], r13b
        jmp objtool_LBB3_43
objtool_LBB3_54:
        mov rdi, r12
        lea rsi, [objtool_L_str_21]
        call same
        test eax, eax
        je objtool_LBB3_59
        mov byte[srec_force], 1
        jmp objtool_LBB3_42
objtool_LBB3_56:
        cmp dword[rbp - 52], 0
        je objtool_LBB3_62
objtool_LBB3_57:
        mov rdi, r12
        lea rsi, [objtool_L_str_30]
        call same
        test eax, eax
        je objtool_LBB3_63
        and dword[dwo], 0
        mov byte[debug_only], 1
        xor r13d, r13d
        mov byte[unused], r13b
        mov byte[debug], r13b
        mov byte[all], r13b
        jmp objtool_LBB3_43
objtool_LBB3_59:
        mov rdi, r12
        lea rsi, [objtool_L_str_22]
        call same
        test eax, eax
        jne objtool_LBB3_61
        mov rdi, r12
        lea rsi, [objtool_L_str_23]
        call same
        test eax, eax
        je objtool_LBB3_67
objtool_LBB3_61:
        mov byte[quiet_address], 0
        jmp objtool_LBB3_42
objtool_LBB3_62:
        mov rdi, r12
        lea rsi, [objtool_L_str_29]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB3_53
        jmp objtool_LBB3_57
objtool_LBB3_63:
        mov rdi, r12
        lea rsi, [objtool_L_str_31]
        call same
        test eax, eax
        je objtool_LBB3_65
        mov byte[all], 1
        jmp objtool_LBB3_72
objtool_LBB3_65:
        mov rdi, r12
        lea rsi, [objtool_L_str_32]
        call same
        test eax, eax
        je objtool_LBB3_70
        mov byte[debug], 1
        jmp objtool_LBB3_72
objtool_LBB3_67:
        mov rdi, r12
        lea rsi, [objtool_L_str_24]
        call same
        test eax, eax
        jne objtool_LBB3_69
        mov rdi, r12
        lea rsi, [objtool_L_str_25]
        call same
        test eax, eax
        je objtool_LBB3_45
objtool_LBB3_69:
        mov byte[quiet_address], 1
        jmp objtool_LBB3_42
objtool_LBB3_70:
        mov rdi, r12
        lea rsi, [objtool_L_str_33]
        call same
        test eax, eax
        je objtool_LBB3_73
        mov byte[unused], 1
objtool_LBB3_72:
        mov byte[debug_only], 0
        and dword[dwo], 0
        jmp objtool_LBB3_42
objtool_LBB3_73:
        mov rdi, r12
        lea rsi, [objtool_L_str_34]
        call same
        test eax, eax
        je objtool_LBB3_75
        mov al, 1
        mov byte[keep], al
        mov byte[keep_files], al
        jmp objtool_LBB3_42
objtool_LBB3_75:
        cmp dword[rbp - 52], 0
        je objtool_LBB3_78
objtool_LBB3_76:
        mov rdi, r12
        lea rsi, [objtool_L_str_37]
        call same
        test eax, eax
        je objtool_LBB3_80
        mov byte[locals], 1
        jmp objtool_LBB3_42
objtool_LBB3_78:
        mov rdi, r12
        lea rsi, [objtool_L_str_35]
        call same
        test eax, eax
        je objtool_LBB3_82
        mov al, 1
        mov byte[elf_rules], al
        mov byte[weaken_all], al
        jmp objtool_LBB3_42
objtool_LBB3_80:
        mov rdi, r12
        lea rsi, [objtool_L_str_38]
        call same
        test eax, eax
        je objtool_LBB3_84
        mov byte[temporary], 1
        jmp objtool_LBB3_42
objtool_LBB3_82:
        mov rdi, r12
        lea rsi, [objtool_L_str_36]
        call same
        test eax, eax
        je objtool_LBB3_76
        mov al, 1
        mov byte[elf_rules], al
        mov byte[localize_hidden], al
        jmp objtool_LBB3_42
objtool_LBB3_84:
        movzx r13d, byte[r12 + 1]
        cmp r13d, 45
        je objtool_LBB3_114
        test r13d, r13d
        je objtool_LBB3_418
        add r12, 2
        mov qword[rbp - 64], r12
objtool_LBB3_87:
        cmp r13b, 68
        je objtool_LBB3_107
        movzx eax, r13b
        mov qword[rbp - 48], rax
        cmp eax, 83
        je objtool_LBB3_100
        cmp dword[rbp - 48], 85
        je objtool_LBB3_104
        cmp dword[rbp - 48], 88
        je objtool_LBB3_105
        cmp dword[rbp - 48], 112
        je objtool_LBB3_99
        cmp dword[rbp - 48], 118
        je objtool_LBB3_102
        cmp dword[rbp - 48], 119
        je objtool_LBB3_103
        cmp dword[rbp - 48], 120
        je objtool_LBB3_106
        cmp dword[rbp - 48], 0
        je objtool_LBB3_42
        cmp dword[rbp - 52], 0
        je objtool_LBB3_108
        cmp r13b, 115
        jne objtool_LBB3_108
        mov byte[all], 1
        jmp objtool_LBB3_111
objtool_LBB3_99:
        mov byte[preserve_dates], 1
        jmp objtool_LBB3_113
objtool_LBB3_100:
        and dword[dwo], 0
        mov byte[debug_only], 0
        cmp dword[rbp - 52], 0
        je objtool_LBB3_112
        mov byte[debug], 1
        jmp objtool_LBB3_113
objtool_LBB3_102:
        mov byte[verbose], 1
        jmp objtool_LBB3_113
objtool_LBB3_103:
        mov byte[wildcard], 1
        jmp objtool_LBB3_113
objtool_LBB3_104:
        mov byte[deterministic], 0
        jmp objtool_LBB3_113
objtool_LBB3_105:
        mov byte[temporary], 1
        jmp objtool_LBB3_113
objtool_LBB3_106:
        mov byte[locals], 1
        jmp objtool_LBB3_113
objtool_LBB3_107:
        mov byte[deterministic], 1
        jmp objtool_LBB3_113
objtool_LBB3_108:
        mov rax, qword[rbp - 48]
        add eax, -66
        cmp eax, 45
        ja objtool_LBB3_161
        mov rcx, 154618822656
        bt rcx, rax
        jae objtool_LBB3_122
        mov byte[debug], 1
objtool_LBB3_111:
        mov byte[debug_only], 0
        and dword[dwo], 0
        jmp objtool_LBB3_113
objtool_LBB3_112:
        mov byte[all], 1
objtool_LBB3_113:
        mov rax, qword[rbp - 64]
        mov r13b, byte[rax]
        inc rax
        mov qword[rbp - 64], rax
        jmp objtool_LBB3_87
objtool_LBB3_114:
        mov rdi, r12
        push 61
        pop rsi
        call split
        mov qword[rbp - 64], rax
        mov rdi, r12
        lea rsi, [objtool_L_str_39]
        call same
        push 82
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_40]
        call same
        push 78
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_41]
        call same
        push 75
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_42]
        call same
        push 106
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_43]
        call same
        push 73
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_44]
        call same
        push 79
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_45]
        call same
        push 66
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        je objtool_LBB3_265
objtool_LBB3_121:
        cmp qword[rbp - 64], 0
        jne objtool_LBB3_126
        jmp objtool_LBB3_124
objtool_LBB3_122:
        mov rcx, 36283883795073
        bt rcx, rax
        jae objtool_LBB3_161
objtool_LBB3_123:
        mov rax, qword[rbp - 64]
        mov al, byte[rax]
        test al, al
        jne objtool_LBB3_127
objtool_LBB3_124:
        inc r14d
        xor r13d, r13d
        cmp r14d, ebx
        jge objtool_LBB3_418
        movsxd rax, r14d
        lea rcx, [paths]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 64], rax
        test rax, rax
        je objtool_LBB3_418
objtool_LBB3_126:
        mov rax, qword[rbp - 64]
        mov al, byte[rax]
objtool_LBB3_127:
        xor r13d, r13d
        test al, al
        jne objtool_LBB3_129
        mov rcx, qword[rbp - 48]
        add ecx, -261
        cmp ecx, -2
        jb objtool_LBB3_418
objtool_LBB3_129:
        cmp dword[rbp - 48], 270
        je objtool_LBB3_133
        cmp dword[rbp - 48], 79
        je objtool_LBB3_136
        cmp dword[rbp - 48], 73
        jne objtool_LBB3_139
        mov rdi, qword[rbp - 64]
        call format_code
        mov dword[input_format], eax
        jmp objtool_LBB3_137
objtool_LBB3_133:
        cmp al, 45
        je objtool_LBB3_418
        mov rdi, qword[rbp - 64]
        lea rsi, [start_address]
        call symbol_value
        test eax, eax
        je objtool_LBB3_418
        mov byte[start_set], 1
        jmp objtool_LBB3_137
objtool_LBB3_136:
        mov rdi, qword[rbp - 64]
        call format_code
        mov dword[output_format], eax
objtool_LBB3_137:
        xor r13d, r13d
        cmp dword[input_format], 0
        js objtool_LBB3_418
        cmp dword[output_format], 0
        lea rdx, [paths]
        lea rsi, [files]
        jns objtool_LBB3_31
        jmp objtool_LBB3_418
objtool_LBB3_139:
        mov rcx, qword[rbp - 48]
        add ecx, -273
        cmp ecx, 1
        ja objtool_LBB3_148
        cmp al, 45
        sete al
        add al, al
        add al, 43
        mov byte[start_adjust+8], al
        mov rax, qword[rbp - 64]
        movzx eax, byte[rax]
        cmp eax, 45
        je objtool_LBB3_142
        cmp eax, 43
        jne objtool_LBB3_143
objtool_LBB3_142:
        mov rcx, qword[rbp - 64]
        mov al, byte[rcx + 1]
        inc rcx
        mov qword[rbp - 64], rcx
objtool_LBB3_143:
        cmp al, 43
        je objtool_LBB3_418
        movzx eax, al
        cmp eax, 45
        je objtool_LBB3_418
        mov rdi, qword[rbp - 64]
        lea rsi, [start_adjust]
        call symbol_value
        test eax, eax
        je objtool_LBB3_418
        cmp dword[rbp - 48], 274
        jne objtool_LBB3_137
        movups xmm0, dqword[start_adjust]
        movups dqword[section_adjust], xmm0
        jmp objtool_LBB3_137
objtool_LBB3_148:
        cmp dword[rbp - 48], 271
        jne objtool_LBB3_153
        cmp al, 45
        je objtool_LBB3_418
        mov rdi, qword[rbp - 64]
        lea rsi, [rbp - 352]
        call symbol_value
        test eax, eax
        je objtool_LBB3_418
        mov rax, qword[rbp - 352]
        mov rcx, rax
        shr rcx, 32
        jne objtool_LBB3_418
        cmp rax, 1
        adc rax, 0
        mov dword[srec_chunk], eax
        mov byte[srec_length_set], 1
        jmp objtool_LBB3_137
objtool_LBB3_153:
        mov rcx, qword[rbp - 48]
        add ecx, -267
        cmp ecx, 2
        ja objtool_LBB3_164
        xor edx, edx
        mov rcx, qword[rbp - 48]
        cmp ecx, 269
        sete dl
        xor edx, 3
        cmp ecx, 268
        push 1
        pop rcx
        cmove edx, ecx
        mov dword[rbp - 104], edx
        mov r13, qword[rbp - 64]
        xor ecx, ecx
objtool_LBB3_155:
        cmp al, 43
        je objtool_LBB3_159
        movzx eax, al
        cmp eax, 45
        je objtool_LBB3_159
        test eax, eax
        je objtool_LBB3_170
        cmp eax, 61
        jne objtool_LBB3_160
        jmp objtool_LBB3_171
objtool_LBB3_159:
        mov rcx, r13
objtool_LBB3_160:
        mov al, byte[r13 + 1]
        inc r13
        jmp objtool_LBB3_155
objtool_LBB3_161:
        cmp dword[rbp - 52], 0
        jne objtool_LBB3_917
        movzx eax, r13b
        add eax, -71
        cmp eax, 34
        ja objtool_LBB3_917
        mov rcx, 17314152481
        bt rcx, rax
        jb objtool_LBB3_123
        jmp objtool_LBB3_917
objtool_LBB3_164:
        mov rcx, qword[rbp - 48]
        add ecx, -265
        cmp ecx, 1
        ja objtool_LBB3_186
        cmp al, 45
        jne objtool_LBB3_167
        cmp dword[rbp - 48], 266
        je objtool_LBB3_918
objtool_LBB3_167:
        mov rdi, qword[rbp - 64]
        lea rsi, [rbp - 352]
        call symbol_value
        test eax, eax
        je objtool_LBB3_918
        mov byte[padding], 1
        mov r12, qword[rbp - 352]
        cmp dword[rbp - 48], 266
        jne objtool_LBB3_195
        mov qword[pad_to], r12
        jmp objtool_LBB3_137
objtool_LBB3_170:
        mov r13, rcx
objtool_LBB3_171:
        test r13, r13
        je objtool_LBB3_915
        cmp r13, qword[rbp - 64]
        je objtool_LBB3_915
        movzx eax, byte[r13 + 1]
        cmp eax, 43
        je objtool_LBB3_915
        cmp eax, 45
        je objtool_LBB3_915
        cmp byte[r13], 61
        je objtool_LBB3_178
        movzx eax, byte[r13 - 1]
        cmp eax, 43
        je objtool_LBB3_915
        cmp eax, 45
        je objtool_LBB3_915
objtool_LBB3_178:
        lea rdi, [r13 + 1]
        lea rsi, [rbp - 352]
        call symbol_value
        test eax, eax
        je objtool_LBB3_915
        mov al, byte[r13]
        mov byte[rbp - 80], al
        mov byte[r13], 0
        mov eax, dword[address_count]
        xor ecx, ecx
        mov qword[rbp - 72], rcx
        test eax, eax
        mov ecx, 0
        mov qword[rbp - 96], rax
        cmovg ecx, eax
        mov qword[rbp - 88], rcx
        lea r13, [addresses]
        lea r12, [addresses+17]
        xor eax, eax
        mov qword[rbp - 48], rax
objtool_LBB3_180:
        mov rax, qword[rbp - 88]
        cmp rax, qword[rbp - 48]
        je objtool_LBB3_201
        mov rsi, qword[r12 - 17]
        mov rdi, qword[rbp - 64]
        call same
        test eax, eax
        je objtool_LBB3_185
        movzx eax, byte[r12]
        test dword[rbp - 104], eax
        je objtool_LBB3_185
        cmp byte[rbp - 80], 61
        sete cl
        cmp byte[r12 - 1], 61
        setne dl
        cmp cl, dl
        je objtool_LBB3_912
        cmp dword[rbp - 104], eax
        je objtool_LBB3_198
objtool_LBB3_185:
        inc qword[rbp - 48]
        add r12, 24
        add r13, 24
        mov rax, qword[rbp - 72]
        inc eax
        mov qword[rbp - 72], rax
        jmp objtool_LBB3_180
objtool_LBB3_186:
        mov rcx, qword[rbp - 48]
        add ecx, -263
        cmp ecx, 2
        jb objtool_LBB3_189
        cmp dword[rbp - 48], 105
        je objtool_LBB3_189
        cmp dword[rbp - 48], 98
        jne objtool_LBB3_211
objtool_LBB3_189:
        xor ecx, ecx
        cmp al, 43
        sete cl
        mov rax, qword[rbp - 64]
        mov al, byte[rax + rcx]
        test al, al
        je objtool_LBB3_910
        mov rdx, qword[rbp - 64]
        lea rsi, [rdx + rcx]
        inc rsi
        xor ecx, ecx
objtool_LBB3_191:
        test al, al
        je objtool_LBB3_203
        movsx edx, al
        lea edi, [rdx - 48]
        cmp edi, 9
        ja objtool_LBB3_910
        mov eax, -2147483601
        sub eax, edx
        xor edx, edx
        push 10
        pop r8
        div r8d
        cmp ecx, eax
        ja objtool_LBB3_910
        imul ecx, ecx, 10
        add ecx, edi
        mov al, byte[rsi]
        inc rsi
        jmp objtool_LBB3_191
objtool_LBB3_195:
        cmp r12, 256
        jb objtool_LBB3_197
        lea rdi, [objtool_L_str_89]
        call print
objtool_LBB3_197:
        mov byte[gap_set], 1
        mov byte[gap_byte], r12b
        jmp objtool_LBB3_137
objtool_LBB3_198:
        mov rax, qword[rbp - 96]
        dec eax
        mov dword[address_count], eax
        mov rcx, qword[rbp - 72]
        cmp ecx, eax
        mov qword[rbp - 96], rax
        cmovle ecx, eax
objtool_LBB3_199:
        cmp qword[rbp - 48], rcx
        je objtool_LBB3_201
        mov rax, qword[r13 + 40]
        mov qword[r13 + 16], rax
        movups xmm0, dqword[r13 + 24]
        movups dqword[r13], xmm0
        add r13, 24
        dec rcx
        jmp objtool_LBB3_199
objtool_LBB3_201:
        cmp dword[rbp - 96], 128
        je objtool_LBB3_915
        mov rcx, qword[rbp - 96]
        lea eax, [rcx + 1]
        mov dword[address_count], eax
        movsxd rax, ecx
        imul rax, rax, 24
        mov rcx, qword[rbp - 352]
        lea rdx, [addresses]
        mov rsi, qword[rbp - 64]
        mov qword[rax + rdx], rsi
        mov qword[rax + rdx + 8], rcx
        mov cl, byte[rbp - 80]
        mov byte[rax + rdx + 16], cl
        mov ecx, dword[rbp - 104]
        mov byte[rax + rdx + 17], cl
        mov byte[rax + rdx + 18], 0
        jmp objtool_LBB3_137
objtool_LBB3_203:
        cmp dword[rbp - 48], 98
        je objtool_LBB3_205
        test ecx, ecx
        je objtool_LBB3_910
objtool_LBB3_205:
        cmp dword[rbp - 48], 263
        jne objtool_LBB3_207
        mov eax, ecx
        and eax, 1
        jne objtool_LBB3_911
objtool_LBB3_207:
        cmp dword[rbp - 48], 263
        je objtool_LBB3_219
        cmp dword[rbp - 48], 98
        je objtool_LBB3_291
        cmp dword[rbp - 48], 105
        jne objtool_LBB3_292
        mov dword[stride], ecx
        jmp objtool_LBB3_137
objtool_LBB3_211:
        cmp dword[rbp - 48], 275
        jb objtool_LBB3_220
        mov eax, dword[map_count]
        cmp rax, 128
        je objtool_LBB3_418
        mov rcx, qword[rbp - 48]
        add ecx, -275
        mov qword[rbp - 48], rcx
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
        js objtool_LBB3_919
        cmp dword[rbp - 48], 6
        je objtool_LBB3_216
        test rax, rax
        je objtool_LBB3_919
objtool_LBB3_216:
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
        cmp dword[rbp - 48], 6
        lea rcx, [objtool_L_str_113]
        lea rdx, [objtool_L_str_112]
        cmove rcx, rdx
        mov qword[option_error], rcx
        mov rcx, rsi
objtool_LBB3_217:
        cmp rcx, qword[rbp - 104]
        jae objtool_LBB3_243
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne objtool_LBB3_217
        jmp objtool_LBB3_418
objtool_LBB3_219:
        mov dword[reverse_group], ecx
        jmp objtool_LBB3_137
objtool_LBB3_220:
        cmp dword[rbp - 48], 66
        je objtool_LBB3_311
        cmp dword[rbp - 48], 71
        je objtool_LBB3_313
        cmp dword[rbp - 48], 75
        je objtool_LBB3_314
        cmp dword[rbp - 48], 76
        je objtool_LBB3_315
        cmp dword[rbp - 48], 78
        je objtool_LBB3_316
        push 1
        pop rdi
        cmp dword[rbp - 48], 82
        je objtool_LBB3_331
        cmp dword[rbp - 48], 87
        je objtool_LBB3_317
        cmp dword[rbp - 48], 97
        je objtool_LBB3_318
        cmp dword[rbp - 48], 102
        je objtool_LBB3_319
        cmp dword[rbp - 48], 106
        je objtool_LBB3_320
        cmp dword[rbp - 48], 110
        je objtool_LBB3_321
        cmp dword[rbp - 48], 111
        je objtool_LBB3_322
        cmp dword[rbp - 48], 114
        je objtool_LBB3_325
        cmp dword[rbp - 48], 117
        je objtool_LBB3_326
        cmp dword[rbp - 48], 256
        je objtool_LBB3_327
        cmp dword[rbp - 48], 257
        je objtool_LBB3_328
        cmp dword[rbp - 48], 272
        je objtool_LBB3_329
        cmp dword[rbp - 48], 259
        je objtool_LBB3_333
        cmp dword[rbp - 48], 260
        je objtool_LBB3_334
        cmp dword[rbp - 48], 261
        je objtool_LBB3_335
        cmp dword[rbp - 48], 262
        je objtool_LBB3_339
        cmp dword[rbp - 48], 258
        jne objtool_LBB3_418
        mov rdi, qword[rbp - 64]
        mov qword[symbol_prefix], rdi
        call length
        mov dword[prefix_len], eax
        jmp objtool_LBB3_137
objtool_LBB3_243:
        cmp rax, 3
        jl objtool_LBB3_245
        mov r12, qword[rbp - 72]
        mov rdi, r12
        lea rsi, [objtool_L_str_114]
        call starts
        xor ecx, ecx
        test eax, eax
        setne cl
        lea rax, [rcx + 2*rcx]
        add r12, rax
        mov qword[rbp - 72], r12
objtool_LBB3_245:
        push 1
        pop rax
        mov dword[rbp - 80], eax
objtool_LBB3_246:
        mov rax, qword[rbp - 104]
        cmp qword[rbp - 72], rax
        jae objtool_LBB3_293
        mov rax, qword[rbp - 72]
        mov qword[rbp - 288], rax
objtool_LBB3_248:
        mov rax, qword[rbp - 104]
        cmp qword[rbp - 72], rax
        jae objtool_LBB3_255
        mov rax, qword[rbp - 72]
        movzx ecx, byte[rax]
        cmp ecx, 10
        je objtool_LBB3_252
        cmp ecx, 13
        je objtool_LBB3_252
        inc qword[rbp - 72]
        jmp objtool_LBB3_248
objtool_LBB3_252:
        mov rdx, qword[rbp - 72]
        lea rax, [rdx + 1]
        mov byte[rdx], 0
        cmp rax, qword[rbp - 104]
        jae objtool_LBB3_254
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
        jmp objtool_LBB3_255
objtool_LBB3_254:
        mov qword[rbp - 72], rax
objtool_LBB3_255:
        mov rdi, qword[rbp - 288]
        push 35
        pop rsi
        call split
        lea rdi, [rbp - 288]
        call map_field
        mov qword[rbp - 88], rax
        cmp byte[rax], 0
        je objtool_LBB3_264
        lea rdi, [rbp - 288]
        call map_field
        mov r12, rax
        cmp dword[rbp - 48], 6
        jne objtool_LBB3_259
        lea rdi, [rbp - 288]
        call map_field
        cmp byte[rax], 0
        jne objtool_LBB3_418
        mov rdi, qword[rbp - 88]
        mov rsi, r12
        call rename_pair
        test eax, eax
        jne objtool_LBB3_264
        jmp objtool_LBB3_418
objtool_LBB3_259:
        cmp byte[r12], 0
        je objtool_LBB3_263
        mov byte[rbp - 341], 0
        lea r12, [rbp - 341]
        mov ecx, dword[rbp - 80]
objtool_LBB3_261:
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
        ja objtool_LBB3_261
        lea rdi, [objtool_L_str_115]
        call print
        mov rdi, qword[rbp - 64]
        call print
        lea rdi, [objtool_L_str_116]
        call print
        mov rdi, r12
        call print
        lea rdi, [objtool_L_str_117]
        call print
objtool_LBB3_263:
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 88]
        call rule
        test eax, eax
        je objtool_LBB3_920
objtool_LBB3_264:
        inc dword[rbp - 80]
        jmp objtool_LBB3_246
objtool_LBB3_265:
        cmp dword[rbp - 52], 0
        je objtool_LBB3_294
objtool_LBB3_266:
        mov rdi, r12
        lea rsi, [objtool_L_str_63]
        call same
        push 114
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_64]
        call same
        push 102
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_65]
        call same
        push 110
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        xor r13d, r13d
        cmp dword[rbp - 52], 0
        jne objtool_LBB3_418
        mov rdi, r12
        lea rsi, [objtool_L_str_66]
        call same
        mov ecx, 281
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_67]
        call same
        mov ecx, 279
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_68]
        call same
        mov ecx, 280
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_69]
        call same
        mov ecx, 286
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_70]
        call same
        mov ecx, 282
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_71]
        call same
        mov ecx, 283
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_72]
        call same
        mov ecx, 284
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_73]
        call same
        mov ecx, 285
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_74]
        call same
        mov ecx, 258
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_75]
        call same
        mov ecx, 259
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_76]
        call same
        mov ecx, 260
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_77]
        call same
        push 76
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_78]
        call same
        mov ecx, 256
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_79]
        call same
        push 71
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_80]
        call same
        push 87
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_81]
        call same
        mov ecx, 257
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_82]
        call same
        push 97
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_83]
        call same
        mov ecx, 262
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_84]
        call same
        mov ecx, 261
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_85]
        call same
        push 117
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_86]
        call same
        mov ecx, 272
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        jmp objtool_LBB3_418
objtool_LBB3_291:
        mov dword[lane], ecx
        push 1
        pop rax
        mov dword[rbp - 200], eax
        jmp objtool_LBB3_137
objtool_LBB3_292:
        mov dword[lane_width], ecx
        push 1
        pop rax
        mov dword[rbp - 144], eax
        jmp objtool_LBB3_137
objtool_LBB3_293:
        and qword[option_error], 0
        jmp objtool_LBB3_137
objtool_LBB3_294:
        mov rdi, r12
        lea rsi, [objtool_L_str_46]
        call same
        mov ecx, 265
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_47]
        call same
        mov ecx, 266
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_48]
        call same
        mov ecx, 270
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_49]
        call same
        mov ecx, 273
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_50]
        call same
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_51]
        call same
        mov ecx, 274
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_52]
        call same
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_53]
        call same
        mov ecx, 271
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_54]
        call same
        mov ecx, 267
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_55]
        call same
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_56]
        call same
        mov ecx, 268
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_57]
        call same
        mov ecx, 269
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_58]
        call same
        mov ecx, 263
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_59]
        call same
        push 98
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_60]
        call same
        mov ecx, 264
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB3_121
        mov rdi, r12
        lea rsi, [objtool_L_str_61]
        call same
        test eax, eax
        je objtool_LBB3_266
        mov rcx, qword[rbp - 64]
        test rcx, rcx
        lea rax, [objtool_L_str_62]
        cmove rcx, rax
        mov qword[rbp - 64], rcx
        push 105
        pop rax
        mov qword[rbp - 48], rax
        jmp objtool_LBB3_126
objtool_LBB3_311:
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_94]
        call same
        test eax, eax
        jne objtool_LBB3_137
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_95]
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
        cmp dword[rbp - 52], 0
        je objtool_LBB3_418
        cmp qword[output_path], 0
        jne objtool_LBB3_418
        mov rax, qword[rbp - 64]
        mov qword[output_path], rax
        jmp objtool_LBB3_137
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
        mov rsi, qword[rbp - 64]
        call rule
objtool_LBB3_332:
        test eax, eax
        jne objtool_LBB3_137
        jmp objtool_LBB3_418
objtool_LBB3_333:
        mov rax, qword[rbp - 64]
        mov qword[section_prefix], rax
        jmp objtool_LBB3_137
objtool_LBB3_334:
        mov rax, qword[rbp - 64]
        mov qword[alloc_prefix], rax
        jmp objtool_LBB3_137
objtool_LBB3_335:
        movsxd r12, dword[rule_count]
        cmp r12, 128
        je objtool_LBB3_418
        push 12
        pop rdi
        lea rsi, [objtool_L_str_93]
        call find_rule
        test rax, rax
        jne objtool_LBB3_418
        push 13
        pop rdi
        lea rsi, [objtool_L_str_93]
        call find_rule
        test rax, rax
        jne objtool_LBB3_418
        imul rax, r12, 48
        lea rdx, [rules]
        mov dword[rax + rdx], 12
        lea rcx, [objtool_L_str_93]
        mov qword[rax + rdx + 8], rcx
        mov rcx, qword[rbp - 64]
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
        jmp objtool_LBB3_137
objtool_LBB3_339:
        mov rdi, qword[rbp - 64]
        push 61
        pop rsi
        call split
        mov qword[rbp - 72], rax
        test rax, rax
        je objtool_LBB3_922
        mov rax, qword[rbp - 64]
        cmp byte[rax], 0
        je objtool_LBB3_922
        mov rax, qword[rbp - 72]
        cmp byte[rax], 0
        je objtool_LBB3_922
        mov eax, dword[add_count]
        cmp eax, 128
        je objtool_LBB3_922
        imul r13, rax, 48
        add r13, 48
        xor ecx, ecx
objtool_LBB3_344:
        lea r12, [rcx + 48]
        cmp r13, r12
        je objtool_LBB3_346
        lea rax, [additions]
        mov rsi, qword[rcx + rax]
        mov rdi, qword[rbp - 64]
        call same
        mov rcx, r12
        test eax, eax
        je objtool_LBB3_344
        jmp objtool_LBB3_921
objtool_LBB3_346:
        mov r12, qword[rbp - 72]
        mov rdi, r12
        push 44
        pop rsi
        call split
        mov qword[rbp - 48], rax
        mov rdi, r12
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
        je objtool_LBB3_349
        mov rcx, qword[rbp - 72]
        cmp byte[rcx], 0
        je objtool_LBB3_922
        mov rcx, qword[rbp - 72]
        mov qword[rbp - 344], rcx
        mov qword[rbp - 72], rax
objtool_LBB3_349:
        mov rdi, qword[rbp - 72]
        lea rsi, [rbp - 328]
        call symbol_value
        test eax, eax
        je objtool_LBB3_922
        xor r13d, r13d
        mov rax, qword[rbp - 48]
        neg rax
        mov eax, 0
        sbb eax, eax
        or eax, 1
        mov dword[rbp - 64], eax
        mov rax, qword[rbp - 336]
        mov qword[rbp - 72], rax
objtool_LBB3_351:
        mov eax, dword[rbp - 64]
objtool_LBB3_352:
        mov dword[rbp - 64], eax
        mov r12, qword[rbp - 48]
        mov ecx, r13d
objtool_LBB3_353:
        mov r13d, ecx
        test r12, r12
        je objtool_LBB3_371
        mov rdi, r12
        push 44
        pop rsi
        call split
        mov qword[rbp - 48], rax
        mov rdi, r12
        lea rsi, [objtool_L_str_122]
        call same
        test eax, eax
        jne objtool_LBB3_363
        mov rdi, r12
        lea rsi, [objtool_L_str_123]
        call same
        test eax, eax
        jne objtool_LBB3_362
        mov rdi, r12
        lea rsi, [objtool_L_str_124]
        call same
        test eax, eax
        jne objtool_LBB3_362
        mov rdi, r12
        lea rsi, [objtool_L_str_125]
        call same
        test eax, eax
        jne objtool_LBB3_364
        mov rdi, r12
        lea rsi, [objtool_L_str_126]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB3_360
        mov rdi, r12
        lea rsi, [objtool_L_str_127]
        call same
        push 1
        pop rcx
        test eax, eax
        je objtool_LBB3_368
objtool_LBB3_360:
        mov r12, qword[rbp - 48]
        test r13d, r13d
        je objtool_LBB3_353
        mov r12, qword[rbp - 48]
        cmp r13d, ecx
        je objtool_LBB3_353
        jmp objtool_LBB3_922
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
        cmp dword[rbp - 64], 0
        js objtool_LBB3_352
        cmp dword[rbp - 64], eax
        je objtool_LBB3_352
        jmp objtool_LBB3_922
objtool_LBB3_368:
        mov rdi, r12
        lea rsi, [objtool_L_str_128]
        call starts
        test eax, eax
        je objtool_LBB3_922
        cmp byte[r12 + 7], 0
        je objtool_LBB3_922
        add r12, 7
        cmp qword[rbp - 72], 0
        mov qword[rbp - 72], r12
        je objtool_LBB3_351
        jmp objtool_LBB3_922
objtool_LBB3_371:
        mov rax, qword[rbp - 72]
        mov qword[rbp - 336], rax
        mov ecx, dword[rbp - 64]
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        shl ecx, 4
        or ecx, r13d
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
        jmp objtool_LBB3_137
objtool_LBB3_372:
        mov eax, dword[output_format]
        mov ecx, eax
        and ecx, -2
        cmp ecx, 4
        jne objtool_LBB3_374
        mov dword[hex_output], eax
objtool_LBB3_374:
        mov ecx, dword[input_format]
        mov edx, ecx
        and edx, -2
        cmp edx, 4
        mov esi, dword[rbp - 52]
        jne objtool_LBB3_376
        mov dword[hex_input], ecx
        mov edx, ecx
        jmp objtool_LBB3_377
objtool_LBB3_376:
        mov edx, dword[hex_input]
objtool_LBB3_377:
        mov edi, dword[hex_output]
        mov r8d, edx
        or r8d, edi
        setne r8b
        mov r15b, 1
        test esi, esi
        je objtool_LBB3_379
        xor r13d, r13d
        test r8b, r8b
        jne objtool_LBB3_419
objtool_LBB3_379:
        cmp edi, 5
        jne objtool_LBB3_405
        xor r8d, r8d
objtool_LBB3_381:
        test edx, edx
        je objtool_LBB3_390
        cmp eax, 1
        setne dil
        test dil, r8b
        jne objtool_LBB3_414
        cmp dword[rule_count], 0
        jne objtool_LBB3_414
        cmp dword[address_count], 0
        jne objtool_LBB3_414
        cmp dword[reverse_group], 0
        jne objtool_LBB3_414
        cmp dword[stride], 0
        jne objtool_LBB3_414
        test byte[elf_rules], 1
        jne objtool_LBB3_414
        test byte[debug_only], 1
        jne objtool_LBB3_414
        cmp dword[dwo], 0
        jne objtool_LBB3_414
objtool_LBB3_390:
        test r8b, r8b
        jne objtool_LBB3_392
        mov dword[output_format], 1
        push 1
        pop rax
objtool_LBB3_392:
        test edx, edx
        je objtool_LBB3_394
        mov dword[input_format], 1
        push 1
        pop rcx
objtool_LBB3_394:
        cmp byte[decompress], 1
        jne objtool_LBB3_400
        mov edx, eax
        and edx, -3
        cmp edx, 1
        je objtool_LBB3_866
        cmp ecx, 1
        je objtool_LBB3_866
        cmp dword[reverse_group], 0
        jne objtool_LBB3_866
        cmp dword[stride], 0
        jne objtool_LBB3_866
        test byte[editing], 1
        jne objtool_LBB3_866
objtool_LBB3_400:
        mov edi, dword[address_count]
        xor edx, edx
        cmp eax, 1
        sete dl
        inc edx
        xor r11d, r11d
        test edi, edi
        cmovle edi, r11d
        imul rdi, rdi, 24
        add rdi, 24
        lea r8, [addresses]
objtool_LBB3_401:
        lea r9, [r11 + 24]
        cmp rdi, r9
        je objtool_LBB3_868
        movzx r10d, byte[r11 + r8 + 17]
        mov r11, r9
        test edx, r10d
        jne objtool_LBB3_401
        lea rax, [objtool_L_str_100]
        jmp objtool_LBB3_891
objtool_LBB3_404:
        xor r13d, r13d
        mov r15b, 1
        jmp objtool_LBB3_419
objtool_LBB3_405:
        cmp byte[srec_force], 0
        jne objtool_LBB3_858
        test byte[srec_length_set], 1
        jne objtool_LBB3_858
        test edi, edi
        sete r8b
        cmp eax, 1
        jne objtool_LBB3_381
        test edi, edi
        jne objtool_LBB3_381
        cmp byte[start_set], 0
        jne objtool_LBB3_412
        cmp byte[start_adjust+8], 0
        mov r8b, 1
        je objtool_LBB3_381
        cmp byte[section_adjust+8], 0
        jne objtool_LBB3_381
objtool_LBB3_412:
        lea rax, [objtool_L_str_97]
        jmp objtool_LBB3_891
objtool_LBB3_413:
        mov ebx, eax
        jmp objtool_LBB3_419
objtool_LBB3_414:
        lea rax, [objtool_L_str_98]
        jmp objtool_LBB3_891
objtool_LBB3_415:
        xor r15d, r15d
        push 2
        jmp objtool_LBB3_417
objtool_LBB3_416:
        push 3
objtool_LBB3_417:
        pop r13
objtool_LBB3_418:
        mov esi, dword[rbp - 52]
objtool_LBB3_419:
        test esi, esi
        lea rax, [objtool_L_str_1]
        lea rdi, [objtool_L_str]
        cmove rdi, rax
        cmp qword[option_error], 0
        jne objtool_LBB3_893
        cmp r13d, 1
        je objtool_LBB3_423
        cmp r13d, 3
        jne objtool_LBB3_856
        call print
        lea rdi, [objtool_L_str_4]
        call print
        xor eax, eax
        jmp objtool_LBB3_857
objtool_LBB3_423:
        mov qword[rbp - 48], rdi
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
        je objtool_LBB3_867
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
        je objtool_LBB3_426
        movzx ecx, byte[editing]
        shl ecx, 26
        add rax, rcx
        mov qword[name_buffer], rax
        mov edx, dword[prefix_len]
        mov rdi, rax
        call memcpy
objtool_LBB3_426:
        lea r13, [files]
        lea r12, [rules]
        xor r15d, r15d
        xor eax, eax
        mov qword[rbp - 224], rax
objtool_LBB3_427:
        movsxd rax, dword[file_count]
        cmp r15, rax
        jge objtool_LBB3_859
        mov r14, qword[r13 + 8*r15]
        mov rbx, qword[output_path]
        call dump_only
        test eax, eax
        sete al
        test rbx, rbx
        cmove rbx, r14
        setne cl
        or cl, al
        mov al, byte[preserve_dates]
        mov byte[rbp - 52], cl
        and al, cl
        and dword[name_conflict], 0
        mov qword[rbp - 200], rbx
        mov qword[hex_filename], rbx
        and qword[transform_error], 0
        mov byte[rbp - 240], al
        cmp al, 1
        jne objtool_LBB3_430
        push 11
        pop rdi
        push 13
        pop rsi
        mov rdx, r14
        lea rcx, [rbp - 288]
        xor r8d, r8d
        call object_call
        lea rbx, [objtool_L_str_136]
        test rax, rax
        jne objtool_LBB3_761
objtool_LBB3_430:
        mov rsi, qword[source_bytes]
        mov rdi, r14
        mov edx, 67108864
        call snapshot
        lea rbx, [objtool_L_str_137]
        test rax, rax
        js objtool_LBB3_761
        mov qword[rbp - 144], r15
        mov dword[input_size], eax
        cmp byte[editing], 0
        jne objtool_LBB3_535
        cmp dword[dumps], 0
        jne objtool_LBB3_535
        cmp dword[map_count], 0
        jne objtool_LBB3_535
objtool_LBB3_434:
        cmp byte[verbose], 1
        jne objtool_LBB3_436
        lea rdi, [objtool_L_str_140]
        call print
        mov rdi, r14
        call print
        lea rdi, [objtool_L_str_141]
        call print
        mov rdi, qword[rbp - 200]
        call print
        lea rdi, [objtool_L_str_3]
        call print
objtool_LBB3_436:
        cmp dword[input_format], 1
        je objtool_LBB3_544
        mov r13d, dword[input_size]
        cmp r13d, 8
        jb objtool_LBB3_544
        mov rbx, qword[source_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_142]
        call starts
        test eax, eax
        je objtool_LBB3_544
        mov qword[rbp - 64], rbx
        cmp dword[dumps], 0
        lea rax, [objtool_L_str_147]
        jne objtool_LBB3_757
        cmp dword[output_format], 1
        lea rax, [objtool_L_str_148]
        je objtool_LBB3_757
        and qword[archive+16], 0
        xorps xmm0, xmm0
        movups dqword[archive], xmm0
        movups dqword[archive+32], xmm0
        and dword[archive+72], 0
        and qword[archive+64], 0
        movaps xmm0, dqword[objtool_LCPI3_0]
        movups dqword[archive+48], xmm0
        xor eax, eax
        mov qword[rbp - 120], rax
        mov ecx, dword[archive+24]
        xor eax, eax
        mov qword[rbp - 112], rax
        mov dword[rbp - 160], 0
        mov dword[rbp - 136], 0
        mov dword[rbp - 80], 0
        xor eax, eax
        mov qword[rbp - 88], rax
        xor eax, eax
        mov qword[rbp - 168], rax
        push 4
        pop rax
        mov dword[rbp - 96], eax
        push 8
        pop rax
        mov esi, eax
objtool_LBB3_442:
        mov ebx, r13d
        sub ebx, esi
        mov qword[rbp - 104], rcx
        jbe objtool_LBB3_597
        mov qword[rbp - 72], rsi
        cmp ebx, 60
        jb objtool_LBB3_755
        mov r14d, dword[rbp - 72]
        add r14, qword[rbp - 64]
        cmp byte[r14 + 58], 96
        jne objtool_LBB3_755
        cmp byte[r14 + 59], 10
        jne objtool_LBB3_755
        lea rdi, [r14 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_755
        lea rdi, [r14 + 28]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_755
        lea rdi, [r14 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_755
        lea rdi, [r14 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB3_755
        lea rdi, [r14 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 148]
        call ar_number
        test eax, eax
        je objtool_LBB3_755
        mov edi, dword[rbp - 148]
        mov eax, edi
        and eax, 1
        lea edx, [rax + rdi]
        add ebx, -60
        cmp edx, ebx
        ja objtool_LBB3_755
        lea r8, [r14 + 60]
        test eax, eax
        je objtool_LBB3_454
        cmp byte[r8 + rdi], 10
        jne objtool_LBB3_755
objtool_LBB3_454:
        lea rcx, [r14 + 59]
        push 15
        pop rax
        xor r15d, r15d
objtool_LBB3_455:
        cmp r15, 16
        je objtool_LBB3_755
        mov r12d, eax
        inc r15
        dec rax
        cmp byte[r14 + r12], 32
        je objtool_LBB3_455
        cmp r15d, 16
        jne objtool_LBB3_460
        cmp byte[r14], 47
        jne objtool_LBB3_460
        mov rsi, qword[rbp - 72]
        cmp esi, 8
        je objtool_LBB3_464
        jmp objtool_LBB3_465
objtool_LBB3_460:
        mov qword[rbp - 176], rcx
        mov qword[rbp - 184], r8
        mov qword[rbp - 128], rdi
        mov qword[rbp - 216], rdx
        push 17
        pop rbx
        sub rbx, r15
        mov rdi, r14
        mov esi, ebx
        lea rdx, [objtool_L_str_156]
        call ar_label
        test eax, eax
        je objtool_LBB3_473
        mov rsi, qword[rbp - 72]
        cmp esi, 8
        mov rdx, qword[rbp - 216]
        mov rdi, qword[rbp - 128]
        mov r8, qword[rbp - 184]
        jne objtool_LBB3_465
        cmp r15d, 16
        je objtool_LBB3_464
        mov dword[archive+48], 8
        push 8
        pop rax
        mov dword[rbp - 96], eax
objtool_LBB3_464:
        mov qword[archive], r8
        mov dword[archive+24], edi
        mov rax, r8
        mov qword[rbp - 88], r8
        lea r12, [rules]
        jmp objtool_LBB3_514
objtool_LBB3_465:
        cmp qword[rbp - 88], 0
        je objtool_LBB3_755
        cmp dword[rbp - 80], 0
        jne objtool_LBB3_755
        cmp dword[rbp - 96], 4
        jne objtool_LBB3_755
        cmp qword[rbp - 120], 0
        jne objtool_LBB3_755
        cmp r15d, 16
        jne objtool_LBB3_755
        mov rcx, qword[rbp - 104]
        mov eax, ecx
        and eax, 1
        add eax, ecx
        add eax, 68
        cmp dword[rbp - 72], eax
        jne objtool_LBB3_755
        mov qword[archive+8], r8
        mov dword[archive+28], edi
        mov dword[rbp - 80], 0
        mov rax, r8
        mov qword[rbp - 120], r8
        mov rax, qword[rbp - 104]
        mov edi, eax
        push 4
        pop rax
        mov dword[rbp - 96], eax
objtool_LBB3_472:
        lea r12, [rules]
        mov rsi, qword[rbp - 72]
        jmp objtool_LBB3_514
objtool_LBB3_473:
        cmp r15d, 15
        mov rdx, qword[rbp - 216]
        mov rsi, qword[rbp - 128]
        mov r8, qword[rbp - 184]
        jne objtool_LBB3_484
        cmp byte[r14], 47
        jne objtool_LBB3_496
        cmp byte[r14 + 1], 47
        jne objtool_LBB3_496
        cmp qword[rbp - 168], 0
        jne objtool_LBB3_755
        cmp dword[rbp - 112], 0
        jne objtool_LBB3_755
        cmp dword[rbp - 80], 0
        jne objtool_LBB3_755
        mov qword[archive+16], r8
        mov dword[archive+32], esi
        xor eax, eax
objtool_LBB3_480:
        cmp rsi, rax
        je objtool_LBB3_519
        movzx ecx, byte[r8 + rax]
        cmp ecx, 10
        je objtool_LBB3_519
        test ecx, ecx
        je objtool_LBB3_518
        inc rax
        jmp objtool_LBB3_480
objtool_LBB3_484:
        and dword[rbp - 352], 0
        cmp ebx, 3
        jb objtool_LBB3_497
        mov rdi, r14
        lea rsi, [objtool_L_str_154]
        call starts
        test eax, eax
        je objtool_LBB3_497
        cmp qword[rbp - 168], 0
        jne objtool_LBB3_755
        cmp qword[rbp - 88], 0
        je objtool_LBB3_489
        cmp dword[rbp - 80], 0
        je objtool_LBB3_755
objtool_LBB3_489:
        lea rdi, [r14 + 3]
        push 14
        pop rsi
        sub esi, r15d
        push 10
        pop rdx
        lea rcx, [rbp - 352]
        call ar_number
        test eax, eax
        je objtool_LBB3_755
        mov eax, dword[rbp - 352]
        mov qword[rbp - 192], rax
        test eax, eax
        je objtool_LBB3_755
        mov rax, qword[rbp - 192]
        cmp eax, dword[rbp - 128]
        ja objtool_LBB3_755
        cmp dword[rbp - 192], 272
        ja objtool_LBB3_755
        mov rax, qword[rbp - 192]
        mov rdx, qword[rbp - 128]
        mov rcx, qword[rbp - 176]
objtool_LBB3_494:
        mov r15, rax
        sub rax, 1
        jb objtool_LBB3_515
        cmp byte[rcx + r15], 0
        je objtool_LBB3_494
        jmp objtool_LBB3_516
objtool_LBB3_496:
        and dword[rbp - 352], 0
objtool_LBB3_497:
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
objtool_LBB3_498:
        cmp byte[r14], 47
        jne objtool_LBB3_507
        inc r14
        lea esi, [r15 - 1]
        mov rdi, r14
        push 10
        pop rdx
        lea rcx, [rbp - 364]
        call ar_number
        test eax, eax
        je objtool_LBB3_755
        mov eax, dword[rbp - 364]
        cmp eax, dword[rbp - 160]
        jae objtool_LBB3_755
        test rax, rax
        je objtool_LBB3_503
        lea ecx, [rax - 1]
        cmp dword[rbp - 136], 0
        mov rdx, qword[rbp - 168]
        movzx ecx, byte[rdx + rcx]
        mov edx, 0
        push 10
        pop rsi
        cmove edx, esi
        cmp edx, ecx
        jne objtool_LBB3_755
objtool_LBB3_503:
        mov rcx, qword[rbp - 168]
        cmp byte[rcx + rax], 32
        jb objtool_LBB3_755
        mov r12, r15
objtool_LBB3_505:
        cmp dword[rbp - 112], 4096
        je objtool_LBB3_755
        mov rcx, qword[rbp - 112]
        mov eax, ecx
        inc ecx
        mov dword[archive+36], ecx
        imul rax, rax, 36
        mov rdi, qword[rbp - 128]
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
        mov qword[rbp - 112], rax
        mov rcx, qword[rbp - 104]
        jmp objtool_LBB3_513
objtool_LBB3_507:
        mov rdi, rbx
        mov esi, r15d
        call ar_name
        test eax, eax
        je objtool_LBB3_755
        mov rdi, rbx
        mov esi, r15d
        lea rdx, [objtool_L_str_157]
        call ar_label
        mov dword[rbp - 176], eax
        mov rdi, rbx
        mov r12, r15
        mov esi, r15d
        lea rdx, [objtool_L_str_158]
        call ar_label
        mov r14d, eax
        mov r15b, 1
        test eax, eax
        jne objtool_LBB3_511
        mov rdi, rbx
        mov rsi, r12
        mov qword[rbp - 256], r12
        lea rdx, [objtool_L_str_159]
        call ar_label
        test eax, eax
        setne r15b
        or eax, dword[rbp - 176]
        jne objtool_LBB3_511
        mov rdi, rbx
        mov rsi, qword[rbp - 256]
        lea rdx, [objtool_L_str_160]
        call ar_label
        test eax, eax
        je objtool_LBB3_505
objtool_LBB3_511:
        cmp dword[rbp - 72], 8
        jne objtool_LBB3_755
        mov rsi, qword[rbp - 192]
        mov eax, esi
        mov rdx, qword[rbp - 184]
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
        or r14d, dword[rbp - 176]
        mov dword[archive+52], r14d
        mov rax, rdx
        mov qword[rbp - 88], rdx
        mov rsi, qword[rbp - 72]
objtool_LBB3_513:
        mov edi, ecx
        lea r12, [rules]
        mov rdx, qword[rbp - 216]
objtool_LBB3_514:
        add esi, edx
        add esi, 60
        mov ecx, edi
        jmp objtool_LBB3_442
objtool_LBB3_515:
        xor r15d, r15d
objtool_LBB3_516:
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
        je objtool_LBB3_498
        and dword[archive+60], 0
        jmp objtool_LBB3_498
objtool_LBB3_518:
        mov dword[archive+68], 1
        push 1
        pop rax
        mov dword[rbp - 136], eax
objtool_LBB3_519:
        xor eax, eax
        mov qword[rbp - 112], rax
        xor ebx, ebx
        cmp dword[rbp - 136], 0
        sete bl
        mov r14d, 0
        push 10
        pop rax
        cmove r14d, eax
        neg ebx
        xor ecx, ecx
objtool_LBB3_520:
        cmp ecx, esi
        jae objtool_LBB3_534
        lea eax, [rcx + 1]
        mov edi, ecx
        cmp eax, esi
        jne objtool_LBB3_524
        mov al, byte[r8 + rdi]
        cmp al, r14b
        je objtool_LBB3_534
        cmp al, 10
        je objtool_LBB3_534
objtool_LBB3_524:
        cmp ecx, esi
        mov r15d, esi
        cmova r15d, ecx
        mov rax, rdi
objtool_LBB3_525:
        cmp rax, rsi
        jae objtool_LBB3_529
        cmp byte[r8 + rax], r14b
        je objtool_LBB3_528
        inc rax
        jmp objtool_LBB3_525
objtool_LBB3_528:
        mov r15d, eax
objtool_LBB3_529:
        cmp r15d, esi
        je objtool_LBB3_755
        cmp r15d, ecx
        je objtool_LBB3_755
        cmp dword[rbp - 136], 0
        jne objtool_LBB3_533
        lea eax, [r15 - 1]
        cmp byte[r8 + rax], 47
        jne objtool_LBB3_755
objtool_LBB3_533:
        add rdi, r8
        mov esi, ebx
        sub esi, ecx
        add esi, r15d
        call ar_name
        mov r8, qword[rbp - 184]
        mov rsi, qword[rbp - 128]
        mov rdx, qword[rbp - 216]
        add r15d, eax
        mov ecx, r15d
        test eax, eax
        jne objtool_LBB3_520
        jmp objtool_LBB3_755
objtool_LBB3_534:
        mov eax, esi
        mov dword[rbp - 160], esi
        mov rax, qword[rbp - 104]
        mov edi, eax
        mov dword[rbp - 80], 0
        mov rax, r8
        mov qword[rbp - 168], r8
        jmp objtool_LBB3_472
objtool_LBB3_535:
        cmp byte[rbp - 52], 0
        je objtool_LBB3_545
        mov rdi, qword[rbp - 200]
        call writable
        lea rbx, [objtool_L_str_138]
        test eax, eax
        mov r15, qword[rbp - 144]
        je objtool_LBB3_761
        cmp dword[map_count], 0
        je objtool_LBB3_545
        mov rdi, qword[rbp - 200]
        lea rsi, [path_a]
        call normalize
        lea rbx, [objtool_L_str_138]
        test eax, eax
        mov r15, qword[rbp - 144]
        je objtool_LBB3_761
        lea rbx, [map_files]
        xor r15d, r15d
objtool_LBB3_540:
        mov eax, dword[map_count]
        cmp r15, rax
        jae objtool_LBB3_545
        mov rdi, qword[rbx]
        call distinct
        inc r15
        add rbx, 8
        test eax, eax
        jne objtool_LBB3_540
objtool_LBB3_542:
        lea rbx, [objtool_L_str_138]
        jmp objtool_LBB3_543
objtool_LBB3_544:
        mov rdi, r14
        call rewrite_object
        jmp objtool_LBB3_758
objtool_LBB3_545:
        xor ebx, ebx
objtool_LBB3_546:
        movsxd rax, dword[rule_count]
        cmp rbx, rax
        jge objtool_LBB3_568
        imul r15, rbx, 48
        cmp dword[r15 + r12], 12
        jl objtool_LBB3_565
        lea r12, [rules]
        mov rdi, qword[r15 + r12 + 16]
        lea rsi, [path_a]
        call normalize
        test eax, eax
        je objtool_LBB3_542
        cmp byte[rbp - 52], 0
        je objtool_LBB3_551
        mov rdi, qword[rbp - 200]
        call distinct
        test eax, eax
        je objtool_LBB3_542
objtool_LBB3_551:
        lea rax, [r12 + r15]
        cmp dword[rax], 14
        jne objtool_LBB3_565
        mov rdi, r14
        call distinct
        test eax, eax
        je objtool_LBB3_566
        lea r12, [rules]
        lea rax, [r15 + r12]
        add rax, 16
        mov rdi, qword[rax]
        call writable
        test eax, eax
        je objtool_LBB3_542
        lea r15, [map_files]
        xor r12d, r12d
objtool_LBB3_555:
        mov eax, dword[map_count]
        cmp r12, rax
        jae objtool_LBB3_557
        mov rdi, qword[r15]
        call distinct
        inc r12
        add r15, 8
        test eax, eax
        jne objtool_LBB3_555
        jmp objtool_LBB3_566
objtool_LBB3_557:
        mov eax, dword[rule_count]
        lea r15, [rules+16]
        xor r12d, r12d
objtool_LBB3_558:
        movsxd rcx, eax
        cmp r12, rcx
        jge objtool_LBB3_565
        mov ecx, dword[r15 - 16]
        lea edx, [rcx - 12]
        cmp edx, 2
        jae objtool_LBB3_562
objtool_LBB3_560:
        mov rdi, qword[r15]
        call distinct
        test eax, eax
        je objtool_LBB3_566
        mov eax, dword[rule_count]
        jmp objtool_LBB3_564
objtool_LBB3_562:
        cmp ecx, 14
        jne objtool_LBB3_564
        cmp r12, rbx
        jb objtool_LBB3_560
objtool_LBB3_564:
        inc r12
        add r15, 48
        jmp objtool_LBB3_558
objtool_LBB3_565:
        inc rbx
        lea r12, [rules]
        jmp objtool_LBB3_546
objtool_LBB3_566:
        lea rbx, [objtool_L_str_138]
objtool_LBB3_567:
        lea r12, [rules]
objtool_LBB3_543:
        mov r15, qword[rbp - 144]
        jmp objtool_LBB3_761
objtool_LBB3_568:
        cmp byte[editing], 1
        mov r15, 35184372090881
        jne objtool_LBB3_434
        xor ebx, ebx
        xor edi, edi
objtool_LBB3_570:
        movsxd rcx, eax
        cmp rbx, rcx
        jge objtool_LBB3_434
        imul rdx, rbx, 48
        mov ecx, dword[rdx + r12]
        and ecx, -2
        cmp ecx, 12
        jne objtool_LBB3_594
        mov eax, edi
        mov rsi, qword[section_bytes]
        add rsi, rax
        cmp byte[rdx + r12 + 46], 0
        mov r12, qword[rdx + r12 + 16]
        mov dword[rbp - 64], edi
        mov qword[rbp - 72], rdx
        mov qword[rbp - 104], rax
        je objtool_LBB3_592
        mov qword[rbp - 96], rbx
        lea rax, [r12 + 1]
        mov rbx, r12
objtool_LBB3_574:
        movzx ecx, byte[rax - 1]
        lea edx, [rcx - 47]
        cmp edx, 45
        ja objtool_LBB3_577
        bt r15, rdx
        jae objtool_LBB3_577
        mov rbx, rax
        jmp objtool_LBB3_578
objtool_LBB3_577:
        test ecx, ecx
        je objtool_LBB3_579
objtool_LBB3_578:
        inc rax
        jmp objtool_LBB3_574
objtool_LBB3_579:
        mov qword[rbp - 88], rsi
        mov rdi, rbx
        call length
        test eax, eax
        je objtool_LBB3_596
        mov r13d, eax
        and r13d, -4
        mov edx, 67108864
        sub edx, dword[rbp - 64]
        lea ecx, [r13 + 8]
        cmp ecx, edx
        mov r15, qword[rbp - 144]
        ja objtool_LBB3_595
        mov dword[rbp - 80], eax
        mov dword[rbp - 120], ecx
        mov rsi, qword[result_bytes]
        mov rdi, r12
        mov edx, 67108864
        call snapshot
        test rax, rax
        js objtool_LBB3_595
        add r13d, 4
        mov rcx, qword[result_bytes]
        push -1
        pop r15
        xor edx, edx
        mov rdi, qword[rbp - 88]
objtool_LBB3_583:
        cmp rdx, rax
        je objtool_LBB3_588
        movzx esi, byte[rcx + rdx]
        xor r15d, esi
        push 8
        pop rsi
objtool_LBB3_585:
        sub esi, 1
        jb objtool_LBB3_587
        mov r8d, r15d
        shr r8d, 1
        and r15d, 1
        neg r15d
        and r15d, -306674912
        xor r15d, r8d
        jmp objtool_LBB3_585
objtool_LBB3_587:
        inc rdx
        jmp objtool_LBB3_583
objtool_LBB3_588:
        mov r12d, dword[rbp - 80]
        mov rsi, rbx
        mov rdx, r12
        call memcpy
        mov rsi, qword[rbp - 88]
        add r12, rsi
        mov eax, r13d
        sub eax, dword[rbp - 80]
        xor ecx, ecx
        mov rbx, qword[rbp - 96]
        mov edi, dword[rbp - 64]
        mov rdx, qword[rbp - 72]
objtool_LBB3_589:
        cmp rax, rcx
        je objtool_LBB3_591
        mov byte[r12 + rcx], 0
        inc rcx
        jmp objtool_LBB3_589
objtool_LBB3_591:
        mov eax, r13d
        not r15d
        mov dword[rsi + rax], r15d
        mov eax, dword[rbp - 120]
        lea r13, [files]
        mov r15, 35184372090881
        jmp objtool_LBB3_593
objtool_LBB3_592:
        mov edx, 67108864
        sub edx, edi
        mov rdi, r12
        call snapshot
        mov rdx, qword[rbp - 72]
        mov edi, dword[rbp - 64]
        test rax, rax
        js objtool_LBB3_596
objtool_LBB3_593:
        mov rcx, qword[rbp - 104]
        add rcx, qword[section_bytes]
        lea r12, [rules]
        mov qword[rdx + r12 + 32], rcx
        mov dword[rdx + r12 + 40], eax
        add edi, eax
        mov eax, dword[rule_count]
objtool_LBB3_594:
        inc rbx
        jmp objtool_LBB3_570
objtool_LBB3_595:
        lea rbx, [objtool_L_str_139]
        lea r13, [files]
        lea r12, [rules]
        jmp objtool_LBB3_761
objtool_LBB3_596:
        lea rbx, [objtool_L_str_139]
        jmp objtool_LBB3_567
objtool_LBB3_597:
        cmp qword[rbp - 88], 0
        je objtool_LBB3_620
        cmp dword[rbp - 80], 0
        je objtool_LBB3_601
        push 1
        pop rdi
        call bsd_check_map
        test eax, eax
        je objtool_LBB3_615
        mov dword[archive+64], 1
        jmp objtool_LBB3_620
objtool_LBB3_601:
        mov ebx, ecx
        lea rax, [objtool_L_str_149]
        sub ebx, dword[rbp - 96]
        jb objtool_LBB3_757
        mov rdi, qword[rbp - 88]
        mov r14d, dword[rbp - 96]
        mov esi, r14d
        xor edx, edx
        call ar_read
        mov esi, eax
        mov eax, ebx
        xor edx, edx
        div r14d
        mov ecx, eax
        lea rax, [objtool_L_str_149]
        cmp esi, ecx
        mov rcx, qword[rbp - 104]
        ja objtool_LBB3_757
        mov r12d, ecx
        lea r15d, [rsi + 1]
        mov eax, dword[rbp - 96]
        imul r15d, eax
        mov r13d, eax
        mov rax, qword[rbp - 88]
        add r13, rax
        mov rdx, rsi
        mov qword[rbp - 80], rsi
        mov edx, esi
        mov qword[rbp - 72], rdx
        xor r14d, r14d
objtool_LBB3_604:
        mov ebx, r15d
        cmp r14, qword[rbp - 72]
        jae objtool_LBB3_744
        cmp r15d, ecx
        jae objtool_LBB3_744
        cmp byte[rax + rbx], 0
        je objtool_LBB3_755
        mov esi, dword[rbp - 96]
        mov edi, esi
        imul edi, r14d
        add rdi, r13
        xor edx, edx
        call ar_read
        mov edi, eax
        call ar_target
        test eax, eax
        je objtool_LBB3_755
        mov rcx, qword[rbp - 104]
        cmp r15d, ecx
        cmovbe r15d, ecx
        mov rax, qword[rbp - 88]
objtool_LBB3_609:
        cmp r12, rbx
        je objtool_LBB3_613
        cmp byte[rax + rbx], 0
        je objtool_LBB3_612
        inc rbx
        jmp objtool_LBB3_609
objtool_LBB3_612:
        mov r15d, ebx
objtool_LBB3_613:
        cmp r15d, r12d
        je objtool_LBB3_755
        inc r15d
        inc r14
        jmp objtool_LBB3_604
objtool_LBB3_615:
        mov eax, dword[archive+36]
        imul rax, rax, 36
        xor ecx, ecx
        lea rdx, [archive]
objtool_LBB3_616:
        cmp rax, rcx
        je objtool_LBB3_618
        mov byte[rcx + rdx + 109], 0
        add rcx, 36
        jmp objtool_LBB3_616
objtool_LBB3_618:
        xor edi, edi
        call bsd_check_map
        mov ecx, eax
objtool_LBB3_619:
        lea rax, [objtool_L_str_149]
        test ecx, ecx
        je objtool_LBB3_757
objtool_LBB3_620:
        mov r14, qword[ar_stage]
        test r14, r14
        jne objtool_LBB3_622
        mov edi, 67108864
        call workspace
        mov r14, rax
        mov qword[ar_stage], rax
        lea rax, [objtool_L_str_150]
        test r14, r14
        je objtool_LBB3_757
objtool_LBB3_622:
        mov rsi, qword[archive+16]
        test rsi, rsi
        mov qword[rbp - 168], r14
        je objtool_LBB3_624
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
        jmp objtool_LBB3_625
objtool_LBB3_624:
        xor ecx, ecx
objtool_LBB3_625:
        lea r13, [archive]
        xor r8d, r8d
        mov rdi, qword[rbp - 64]
objtool_LBB3_626:
        mov qword[rbp - 104], rcx
        mov eax, dword[archive+36]
        mov ecx, ecx
        mov qword[rbp - 72], rcx
        cmp r8, rax
        jae objtool_LBB3_716
        imul rdx, r8, 36
        mov qword[rbp - 96], rdx
        mov ecx, dword[rdx + r13 + 76]
        mov eax, dword[rdx + r13 + 88]
        mov qword[rbp - 112], rcx
        add rcx, rdi
        mov qword[rbp - 120], rcx
        lea rcx, [rax + rcx + 60]
        mov qword[source_bytes], rcx
        mov edx, dword[rdx + r13 + 80]
        mov dword[input_size], edx
        mov r15, r8
        cmp rdx, 4
        jb objtool_LBB3_629
        mov eax, dword[rcx]
        cmp eax, 1179403647
        sete r14b
        jmp objtool_LBB3_631
objtool_LBB3_629:
        cmp edx, 2
        jb objtool_LBB3_632
        movzx eax, word[rcx]
        xor r14d, r14d
objtool_LBB3_631:
        mov bl, 1
        cmp ax, -31132
        jne objtool_LBB3_633
        jmp objtool_LBB3_654
objtool_LBB3_632:
        xor r14d, r14d
objtool_LBB3_633:
        mov dword[rbp - 168], r14d
        mov qword[rbp - 88], rcx
        mov qword[rbp - 80], rdx
        call big_object
        mov r11, qword[rbp - 80]
        mov r10, qword[rbp - 88]
        test eax, eax
        setne bl
        cmp r11d, 4
        jb objtool_LBB3_653
        test eax, eax
        jne objtool_LBB3_653
        cmp dword[r10], -65536
        jne objtool_LBB3_653
        cmp r11d, 20
        jb objtool_LBB3_724
        cmp word[r10 + 4], 0
        jne objtool_LBB3_724
        cmp word[r10 + 6], -31132
        jne objtool_LBB3_724
        mov eax, dword[r10 + 12]
        lea ecx, [r11 - 20]
        cmp eax, ecx
        ja objtool_LBB3_724
        add rax, 20
        mov ecx, r11d
        sub ecx, eax
        jne objtool_LBB3_682
objtool_LBB3_641:
        movzx edx, word[r10 + 18]
        cmp edx, 19
        ja objtool_LBB3_775
        mov r14d, edx
        and r14d, 3
        cmp r14d, 3
        je objtool_LBB3_775
        cmp dx, 3
        ja objtool_LBB3_645
        cmp word[r10 + 16], 0
        je objtool_LBB3_775
objtool_LBB3_645:
        and edx, -4
        xor ecx, ecx
        cmp edx, 16
        sete cl
        or ecx, 2
        mov edx, eax
        xor esi, esi
        push 20
        pop rdi
objtool_LBB3_646:
        cmp esi, ecx
        je objtool_LBB3_688
        mov r9d, edi
        cmp edi, eax
        mov r8d, eax
        cmova r8d, edi
objtool_LBB3_648:
        cmp r9, rdx
        jae objtool_LBB3_652
        cmp byte[r10 + r9], 0
        je objtool_LBB3_651
        inc r9
        jmp objtool_LBB3_648
objtool_LBB3_651:
        mov r8d, r9d
objtool_LBB3_652:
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
        jne objtool_LBB3_646
        jmp objtool_LBB3_714
objtool_LBB3_653:
        test eax, eax
        sete al
        mov r14d, dword[rbp - 168]
        mov ecx, r14d
        not cl
        test cl, al
        mov r9, qword[rbp - 104]
        mov r8, qword[rbp - 96]
        jne objtool_LBB3_662
objtool_LBB3_654:
        mov eax, dword[input_format]
        cmp eax, 3
        sete cl
        cmp eax, 2
        sete al
        test r14b, cl
        jne objtool_LBB3_723
        and al, bl
        jne objtool_LBB3_723
        xor edi, edi
        call rewrite_object
        test rax, rax
        jne objtool_LBB3_756
        mov r10, qword[result_bytes]
        mov r11d, dword[used]
        test bl, bl
        mov r9, qword[rbp - 104]
        mov r8, qword[rbp - 96]
        mov edi, r14d
        mov qword[rbp - 136], r15
        je objtool_LBB3_659
        mov eax, dword[coff_width]
        mov byte[r8 + r13 + 108], al
        lea rcx, [r10 + 8]
        lea rdx, [r10 + 48]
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
        mov rax, qword[rbp - 112]
        mov rbx, qword[rbp - 64]
        jmp objtool_LBB3_666
objtool_LBB3_659:
        mov eax, dword[symtab]
        test rax, rax
        mov rbx, qword[rbp - 64]
        je objtool_LBB3_664
        mov rcx, qword[new_index]
        mov esi, dword[rcx + 4*rax]
        test rsi, rsi
        je objtool_LBB3_664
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
        mov r8, qword[rbp - 96]
        mov dword[r8 + r13 + 100], eax
        mov eax, dword[rdi + rsi + 40]
        shl rax, 6
        mov eax, dword[rdi + rax + 24]
        mov edi, r14d
        mov dword[r8 + r13 + 104], eax
        jmp objtool_LBB3_665
objtool_LBB3_662:
        cmp byte[r8 + r13 + 109], 0
        mov rbx, qword[rbp - 64]
        jne objtool_LBB3_743
        mov qword[rbp - 136], r15
        xor ecx, ecx
        xor edi, edi
        jmp objtool_LBB3_665
objtool_LBB3_664:
        xor ecx, ecx
objtool_LBB3_665:
        mov rax, qword[rbp - 112]
objtool_LBB3_666:
        lea rsi, [rbx + rax]
        add rsi, 60
        lea rbx, [r8 + r13]
        add rbx, 88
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
        mov edx, dword[rbx]
        test edx, edx
        cmove rsi, qword[rbp - 120]
        mov qword[rbp - 112], rsi
        cmp dword[archive+56], 0
        je objtool_LBB3_668
        mov eax, dword[r8 + r13 + 92]
        push 4
        pop rdx
        sub edx, r9d
        sub edx, eax
        and edx, 7
        add edx, eax
        mov dword[rbx], edx
objtool_LBB3_668:
        mov qword[rbp - 88], r10
        mov qword[rbp - 80], r11
        add edx, r12d
        add edx, r11d
        mov eax, edx
        and eax, 1
        lea r15d, [rax + rdx]
        add r15d, 60
        mov eax, 67108864
        sub eax, r9d
        cmp r15d, eax
        mov r14, qword[rbp - 72]
        ja objtool_LBB3_722
        lea rax, [archive]
        mov dword[r8 + rax + 84], r9d
        mov rax, qword[ar_stage]
        mov qword[rbp - 168], rax
        add r14, rax
        mov rdi, r14
        mov rsi, qword[rbp - 120]
        call ar_header
        cmp dword[rbx], 0
        je objtool_LBB3_677
        mov rdi, r14
        lea rsi, [objtool_L_str_154]
        mov qword[rbp - 72], r14
        push 3
        pop r14
        mov rdx, r14
        call memcpy
        mov rax, qword[rbp - 72]
        lea rdi, [rax + 3]
        mov rax, r14
        mov r14, qword[rbp - 72]
objtool_LBB3_671:
        cmp rax, 16
        je objtool_LBB3_673
        mov byte[r14 + rax], 32
        inc rax
        jmp objtool_LBB3_671
objtool_LBB3_673:
        mov r13, rbx
        mov esi, dword[rbx]
        call ar_decimal
        lea rdi, [r14 + 60]
        lea rax, [archive]
        mov rcx, qword[rbp - 96]
        mov r14d, dword[rcx + rax + 92]
        mov rsi, qword[rbp - 112]
        mov rdx, r14
        call memcpy
        mov rax, qword[rbp - 72]
        add rax, r14
        add rax, 60
        mov ecx, dword[rbx]
        sub ecx, r14d
        xor edx, edx
        mov rsi, qword[rbp - 88]
        mov r8, qword[rbp - 80]
objtool_LBB3_674:
        cmp rcx, rdx
        je objtool_LBB3_676
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB3_674
objtool_LBB3_676:
        mov r13, rbx
        mov eax, dword[rbx]
        mov r14, qword[rbp - 72]
        jmp objtool_LBB3_678
objtool_LBB3_677:
        xor eax, eax
        mov rsi, qword[rbp - 88]
        mov r8, qword[rbp - 80]
        mov r13, rbx
objtool_LBB3_678:
        mov eax, eax
        lea rdi, [r14 + rax]
        add rdi, 60
        mov ebx, r8d
        mov rdx, rbx
        call memcpy
        mov eax, dword[r13]
        add rax, r14
        add rax, 60
        add rax, rbx
        mov ecx, r12d
        xor edx, edx
        lea r12, [rules]
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 104]
        mov r8, qword[rbp - 136]
objtool_LBB3_679:
        cmp rcx, rdx
        je objtool_LBB3_681
        mov byte[rax + rdx], 10
        inc rdx
        jmp objtool_LBB3_679
objtool_LBB3_681:
        add r15d, esi
        inc r8
        mov ecx, r15d
        lea r13, [archive]
        jmp objtool_LBB3_626
objtool_LBB3_682:
        test r11b, 7
        jne objtool_LBB3_806
        cmp ecx, 7
        ja objtool_LBB3_806
        cmp dword[archive+60], 0
        je objtool_LBB3_806
        mov rcx, rax
objtool_LBB3_686:
        cmp rcx, r11
        jae objtool_LBB3_641
        cmp byte[r10 + rcx], 10
        lea rcx, [rcx + 1]
        je objtool_LBB3_686
        jmp objtool_LBB3_715
objtool_LBB3_688:
        cmp edi, eax
        jne objtool_LBB3_809
        cmp dword[address_count], 0
        jne objtool_LBB3_804
        cmp byte[section_adjust+8], 0
        jne objtool_LBB3_804
        cmp byte[start_set], 0
        jne objtool_LBB3_804
        cmp byte[start_adjust+8], 0
        jne objtool_LBB3_804
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB3_812
        cmp dword[input_format], 2
        je objtool_LBB3_813
        cmp dword[output_format], 2
        je objtool_LBB3_813
        test byte[elf_rules], 1
        jne objtool_LBB3_813
        test byte[debug_only], 1
        jne objtool_LBB3_813
        cmp dword[dwo], 0
        jne objtool_LBB3_813
        test byte[editing], 1
        jne objtool_LBB3_813
        test byte[decompress], 1
        jne objtool_LBB3_813
        lea r13, [r10 + 20]
        mov rbx, qword[result_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_171]
        push 6
        pop rdx
        call memcpy
        mov qword[rbp - 128], rbx
        add rbx, 6
        mov rdi, r13
        call length
        lea edx, [rax + 1]
        mov rdi, rbx
        mov rsi, r13
        call memcpy
        cmp dword[prefix_len], 0
        jne objtool_LBB3_805
        mov qword[rbp - 136], r15
        push 4
        pop rbx
        mov edi, ebx
        mov qword[rbp - 160], r13
        mov rsi, r13
        call find_rule
        test rax, rax
        jne objtool_LBB3_805
        mov edi, ebx
        mov rsi, qword[rbp - 128]
        call find_rule
        test rax, rax
        jne objtool_LBB3_814
        mov eax, dword[rule_count]
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        imul r13, rax, 48
        xor r12d, r12d
objtool_LBB3_705:
        cmp r13, r12
        je objtool_LBB3_713
        lea rax, [rules]
        cmp dword[r12 + rax], 6
        jne objtool_LBB3_712
        lea rax, [rules]
        mov r15, qword[r12 + rax + 8]
        mov rbx, qword[r12 + rax + 16]
        mov rdi, r15
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_712
        mov rdi, qword[rbp - 160]
        mov rsi, r15
        call same
        test eax, eax
        jne objtool_LBB3_725
        mov rdi, qword[rbp - 128]
        mov rsi, r15
        call same
        test eax, eax
        jne objtool_LBB3_725
        mov rdi, qword[rbp - 160]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_725
        mov rdi, qword[rbp - 128]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB3_725
objtool_LBB3_712:
        add r12, 48
        jmp objtool_LBB3_705
objtool_LBB3_713:
        inc r14b
        lea r13, [archive]
        mov r8, qword[rbp - 96]
        mov byte[r8 + r13 + 110], r14b
        mov dword[archive+72], 1
        xor ecx, ecx
        mov rbx, qword[rbp - 64]
        mov r9, qword[rbp - 104]
        mov r10, qword[rbp - 88]
        mov r11, qword[rbp - 80]
        mov rax, qword[rbp - 112]
        mov edi, dword[rbp - 168]
        jmp objtool_LBB3_666
objtool_LBB3_714:
        lea rax, [objtool_L_str_166]
        jmp objtool_LBB3_757
objtool_LBB3_715:
        lea rax, [objtool_L_str_164]
        jmp objtool_LBB3_757
objtool_LBB3_716:
        mov rdi, qword[result_bytes]
        mov qword[rbp - 120], rdi
        lea rsi, [objtool_L_str_142]
        push 8
        pop rdx
        call memcpy
        cmp qword[archive], 0
        push 8
        pop rax
        je objtool_LBB3_727
        cmp byte[all], 1
        jne objtool_LBB3_726
        cmp dword[add_count], 0
        jne objtool_LBB3_726
        cmp dword[archive+72], 0
        jne objtool_LBB3_726
        cmp qword[archive+8], 0
        lea r12, [rules]
        je objtool_LBB3_727
        cmp dword[dwo], 2
        jne objtool_LBB3_729
        jmp objtool_LBB3_727
objtool_LBB3_722:
        lea rax, [objtool_L_str_153]
        jmp objtool_LBB3_756
objtool_LBB3_723:
        lea rax, [objtool_L_str_151]
        jmp objtool_LBB3_757
objtool_LBB3_724:
        lea rax, [objtool_L_str_162]
        jmp objtool_LBB3_757
objtool_LBB3_725:
        lea rax, [objtool_L_str_173]
        jmp objtool_LBB3_756
objtool_LBB3_726:
        cmp dword[dwo], 2
        lea r12, [rules]
        jne objtool_LBB3_729
objtool_LBB3_727:
        mov ecx, 67108864
        mov edx, eax
        sub ecx, eax
        lea rax, [objtool_L_str_155]
        cmp ecx, dword[rbp - 104]
        mov rsi, qword[rbp - 168]
        jb objtool_LBB3_757
        mov ebx, edx
        mov eax, edx
        mov rdi, qword[rbp - 120]
        add rdi, rax
        mov rdx, qword[rbp - 72]
        call memcpy
        mov rax, qword[rbp - 104]
        add eax, ebx
        mov dword[used], eax
        xor eax, eax
        jmp objtool_LBB3_757
objtool_LBB3_729:
        mov ecx, dword[archive+40]
        mov rax, qword[rbp - 120]
        add rax, 8
        mov qword[rbp - 176], rax
        mov eax, dword[archive+48]
        mov qword[rbp - 160], rax
        mov rax, rcx
        mov qword[rbp - 96], rcx
        test rcx, rcx
        je objtool_LBB3_731
        mov rax, qword[rbp - 64]
        lea rsi, [rax + 8]
        mov edx, dword[archive+44]
        add edx, 60
        mov rdi, qword[rbp - 176]
        call memcpy
objtool_LBB3_731:
        cmp qword[archive+8], 0
        je objtool_LBB3_733
        mov rsi, qword[archive]
        add rsi, -60
        mov rdi, qword[rbp - 176]
        push 60
        pop rbx
        mov rdx, rbx
        call memcpy
        mov rsi, qword[archive+8]
        add rsi, -60
        lea rdi, [rbp - 352]
        mov rdx, rbx
        call memcpy
objtool_LBB3_733:
        mov eax, dword[archive+44]
        cmp qword[rbp - 96], 0
        je objtool_LBB3_777
        mov ecx, eax
        and ecx, 7
        cmp ecx, 4
        je objtool_LBB3_777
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
objtool_LBB3_736:
        mov rcx, rax
        sub rax, 1
        jb objtool_LBB3_740
        movzx edi, byte[rdx + rcx]
        cmp rdi, 47
        ja objtool_LBB3_739
        bt r8, rdi
        jb objtool_LBB3_736
objtool_LBB3_739:
        cmp ecx, 21
        jae objtool_LBB3_803
objtool_LBB3_740:
        mov dword[archive+44], 20
        mov rax, qword[rbp - 120]
        lea rdi, [rax + 68]
        xor eax, eax
objtool_LBB3_741:
        cmp rax, 20
        je objtool_LBB3_776
        mov byte[rdi + rax], 0
        inc rax
        jmp objtool_LBB3_741
objtool_LBB3_743:
        lea rax, [objtool_L_str_152]
        jmp objtool_LBB3_756
objtool_LBB3_744:
        lea rax, [objtool_L_str_149]
        cmp r14, qword[rbp - 72]
        lea r12, [rules]
        mov rsi, qword[rbp - 80]
        jb objtool_LBB3_757
        cmp r15d, ecx
        jne objtool_LBB3_810
objtool_LBB3_746:
        mov r13, qword[archive+8]
        test r13, r13
        je objtool_LBB3_620
        mov ecx, dword[archive+28]
        mov eax, dword[archive+36]
        mov qword[rbp - 104], rax
        lea edx, [4*rax + 8]
        lea rax, [objtool_L_str_149]
        mov dword[rbp - 96], ecx
        mov qword[rbp - 120], rdx
        cmp ecx, edx
        jb objtool_LBB3_757
        lea rax, [objtool_L_str_149]
        mov rcx, qword[rbp - 104]
        cmp dword[r13], ecx
        jne objtool_LBB3_757
        mov rax, qword[rbp - 104]
        lea ecx, [4*rax]
        mov edx, ecx
        lea rax, [objtool_L_str_149]
        mov qword[rbp - 136], rdx
        cmp dword[r13 + rdx + 4], esi
        jne objtool_LBB3_757
        lea rax, [objtool_L_str_149]
        cmp esi, 8388608
        ja objtool_LBB3_757
        mov edx, dword[rbp - 96]
        sub edx, ecx
        add edx, -8
        shr edx, 1
        lea rax, [objtool_L_str_149]
        cmp edx, esi
        jb objtool_LBB3_757
        mov rax, qword[rbp - 104]
        lea rax, [4*rax + 4]
        xor ecx, ecx
        lea rdx, [archive+76]
objtool_LBB3_753:
        lea rsi, [rcx + 4]
        cmp rax, rsi
        je objtool_LBB3_842
        lea rdi, [rdx + 36]
        and ecx, -4
        mov r8d, dword[r13 + rcx + 4]
        mov rcx, rsi
        cmp r8d, dword[rdx]
        mov rdx, rdi
        je objtool_LBB3_753
objtool_LBB3_755:
        lea rax, [objtool_L_str_149]
objtool_LBB3_756:
        lea r12, [rules]
objtool_LBB3_757:
        mov rcx, qword[rbp - 64]
        mov qword[source_bytes], rcx
objtool_LBB3_758:
        mov rbx, qword[address_error]
        test rbx, rbx
        lea r13, [files]
        mov r15, qword[rbp - 144]
        jne objtool_LBB3_761
        mov rbx, qword[transform_error]
        test rbx, rbx
        jne objtool_LBB3_761
        mov rbx, rax
        test rax, rax
        je objtool_LBB3_764
objtool_LBB3_761:
        cmp dword[name_conflict], 0
        lea rax, [objtool_L_str_9]
        cmovne rbx, rax
        test rbx, rbx
        je objtool_LBB3_763
        mov rdi, qword[rbp - 48]
        call print
        lea r14, [objtool_L_str_2]
        mov rdi, r14
        call print
        mov rdi, qword[r13 + 8*r15]
        call print
        mov rdi, r14
        call print
        mov rdi, rbx
        call print
        lea rdi, [objtool_L_str_3]
        call print
        push 1
        pop rax
        mov qword[rbp - 224], rax
objtool_LBB3_763:
        inc r15
        jmp objtool_LBB3_427
objtool_LBB3_764:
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
objtool_LBB3_765:
        movsxd rax, dword[rule_count]
        cmp r15, rax
        jge objtool_LBB3_769
        cmp dword[r14 - 40], 14
        jne objtool_LBB3_768
        mov rdi, qword[r14 - 24]
        mov rsi, qword[r14 - 8]
        mov edx, dword[r14]
        call publish
        test eax, eax
        je objtool_LBB3_774
objtool_LBB3_768:
        inc r15
        add r14, 48
        jmp objtool_LBB3_765
objtool_LBB3_769:
        cmp byte[rbp - 52], 0
        mov r15, qword[rbp - 144]
        je objtool_LBB3_771
        mov edx, dword[used]
        mov rdi, qword[rbp - 200]
        mov rsi, rbx
        call publish
        lea rbx, [objtool_L_str_144]
        test eax, eax
        je objtool_LBB3_761
objtool_LBB3_771:
        cmp byte[rbp - 240], 0
        je objtool_LBB3_773
        push 11
        pop rdi
        push 12
        pop rsi
        mov rdx, qword[rbp - 200]
        lea rcx, [rbp - 288]
        mov r8, rsi
        call object_call
        lea rbx, [objtool_L_str_145]
        test rax, rax
        jne objtool_LBB3_761
objtool_LBB3_773:
        xor ebx, ebx
        jmp objtool_LBB3_761
objtool_LBB3_774:
        lea rbx, [objtool_L_str_143]
        jmp objtool_LBB3_543
objtool_LBB3_775:
        lea rax, [objtool_L_str_165]
        jmp objtool_LBB3_757
objtool_LBB3_776:
        mov edx, ecx
        call memcpy
        mov rdi, qword[rbp - 176]
        lea rsi, [objtool_L_str_174]
        push 16
        pop rdx
        call memcpy
        mov eax, dword[archive+44]
objtool_LBB3_777:
        mov rcx, qword[rbp - 120]
        lea rdx, [rcx + 68]
        mov qword[rbp - 400], rdx
        mov eax, eax
        and dword[rbp - 148], 0
        add rax, rcx
        add rax, 68
        mov qword[rbp - 232], rax
        and dword[rbp - 204], 0
        mov rax, qword[new_symbols]
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 168]
        add rax, 60
        mov qword[rbp - 136], rax
        mov eax, dword[archive+36]
        mov qword[rbp - 112], rax
        xor r8d, r8d
objtool_LBB3_778:
        cmp r8, qword[rbp - 112]
        lea rcx, [archive]
        jae objtool_LBB3_807
        imul r14, r8, 36
        mov eax, dword[r14 + rcx + 84]
        mov ebx, dword[r14 + rcx + 88]
        add rax, qword[rbp - 136]
        add rbx, rax
        cmp byte[r14 + rcx + 110], 0
        mov qword[rbp - 80], r8
        je objtool_LBB3_784
        add rbx, 20
        mov dword[rsp], 1
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 148]
        lea rcx, [rbp - 204]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB3_803
        lea rax, [archive]
        add rax, r14
        add rax, 110
        cmp byte[rax], 2
        je objtool_LBB3_783
        and dword[rsp], 0
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 148]
        lea rcx, [rbp - 204]
        mov r8, qword[rbp - 80]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB3_803
objtool_LBB3_783:
        mov r8, qword[rbp - 80]
        inc r8
        jmp objtool_LBB3_778
objtool_LBB3_784:
        lea rax, [archive]
        lea r13, [r14 + rax]
        add r13, 108
        mov r15d, dword[r13 - 12]
        mov r12d, dword[r13 - 8]
        add r15, rbx
        mov r14d, dword[r13 - 4]
        add r14, rbx
        xor ebx, ebx
objtool_LBB3_785:
        cmp ebx, r12d
        jae objtool_LBB3_783
        movzx eax, byte[r13]
        test eax, eax
        je objtool_LBB3_789
        mov edi, ebx
        imul edi, eax
        add rdi, r15
        cmp eax, 20
        jne objtool_LBB3_795
        mov ecx, dword[rdi + 12]
        push -2
        pop rdx
        jmp objtool_LBB3_796
objtool_LBB3_789:
        mov eax, ebx
        inc ebx
        imul rax, rax, 24
        cmp word[r15 + rax + 6], 0
        je objtool_LBB3_785
        movzx ecx, byte[r15 + rax + 4]
        mov edx, ecx
        and edx, 15
        cmp edx, 3
        je objtool_LBB3_785
        cmp edx, 4
        je objtool_LBB3_785
        shr ecx, 4
        cmp ecx, 10
        ja objtool_LBB3_785
        mov edx, 1030
        bt edx, ecx
        jae objtool_LBB3_785
        add rax, r15
        mov eax, dword[rax]
        add rax, r14
        jmp objtool_LBB3_801
objtool_LBB3_795:
        movzx ecx, word[rdi + 12]
        mov edx, 65534
objtool_LBB3_796:
        movzx esi, byte[rax + rdi - 1]
        add ebx, esi
        inc ebx
        add eax, -2
        cmp byte[rdi + rax], 2
        jne objtool_LBB3_785
        cmp ecx, edx
        je objtool_LBB3_785
        test ecx, ecx
        jne objtool_LBB3_800
        cmp dword[rdi + 8], 0
        je objtool_LBB3_785
objtool_LBB3_800:
        mov edx, dword[r14]
        mov rsi, r14
        lea rcx, [rbp - 364]
        call coff_symbol
        test rax, rax
        je objtool_LBB3_803
objtool_LBB3_801:
        cmp byte[rax], 0
        je objtool_LBB3_785
        and dword[rsp], 0
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 148]
        lea rcx, [rbp - 204]
        mov r8, qword[rbp - 80]
        mov r9, rax
        call ar_export
        test eax, eax
        jne objtool_LBB3_785
objtool_LBB3_803:
        lea rax, [objtool_L_str_155]
        jmp objtool_LBB3_756
objtool_LBB3_804:
        lea rax, [objtool_L_str_168]
        jmp objtool_LBB3_757
objtool_LBB3_805:
        lea rax, [objtool_L_str_172]
        jmp objtool_LBB3_757
objtool_LBB3_806:
        lea rax, [objtool_L_str_163]
        jmp objtool_LBB3_757
objtool_LBB3_807:
        cmp qword[rbp - 96], 0
        je objtool_LBB3_815
        mov rax, qword[rbp - 96]
        lea ecx, [rax + rax]
        mov eax, dword[rbp - 148]
        lea r14d, [rax + 1]
        jmp objtool_LBB3_816
objtool_LBB3_809:
        lea rax, [objtool_L_str_167]
        jmp objtool_LBB3_757
objtool_LBB3_810:
        inc r15d
        lea rax, [objtool_L_str_149]
        cmp r15d, ecx
        jne objtool_LBB3_757
        mov rax, qword[rbp - 88]
        cmp byte[rax + rbx], 0
        lea rax, [objtool_L_str_149]
        jne objtool_LBB3_757
        jmp objtool_LBB3_746
objtool_LBB3_812:
        lea rax, [objtool_L_str_169]
        jmp objtool_LBB3_757
objtool_LBB3_813:
        lea rax, [objtool_L_str_170]
        jmp objtool_LBB3_757
objtool_LBB3_814:
        lea rax, [objtool_L_str_172]
        jmp objtool_LBB3_756
objtool_LBB3_815:
        mov eax, dword[rbp - 148]
        lea ecx, [rax + 1]
        mov rdx, qword[rbp - 160]
        mov r14d, edx
objtool_LBB3_816:
        imul r14d, ecx
        mov ecx, dword[archive+44]
        mov edi, dword[rbp - 204]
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
        mov dword[rbp - 216], edi
        sub ecx, edi
        jb objtool_LBB3_803
        cmp ecx, dword[rbp - 104]
        jb objtool_LBB3_803
        test rsi, rsi
        mov rdi, qword[rbp - 176]
        cmovne rsi, rdi
        mov eax, eax
        mov qword[rbp - 184], rax
        cmp qword[rbp - 96], 0
        cmovne rsi, rdi
        call ar_header
        cmp dword[archive+52], 0
        je objtool_LBB3_820
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 184]
        mov rdx, qword[rbp - 64]
        call ar_sort
objtool_LBB3_820:
        mov eax, r14d
        mov qword[rbp - 128], rax
        cmp qword[rbp - 96], 0
        je objtool_LBB3_822
        mov edx, dword[archive+64]
        mov r14, qword[rbp - 96]
        lea esi, [r14 + r14]
        mov rax, qword[rbp - 184]
        mov ecx, eax
        mov qword[rbp - 176], rsi
        imul ecx, esi
        mov r15, qword[rbp - 232]
        mov rdi, r15
        mov esi, r14d
        call ar_store
        mov rax, qword[rbp - 128]
        lea rdi, [r15 + rax]
        sub rdi, r14
        mov edx, dword[archive+64]
        mov esi, r14d
        mov rcx, qword[rbp - 248]
        call ar_store
        mov qword[rbp - 192], r14
        jmp objtool_LBB3_825
objtool_LBB3_822:
        cmp dword[rbp - 160], 8
        jne objtool_LBB3_824
        mov rdi, qword[rbp - 176]
        lea rsi, [objtool_L_str_156]
        push 7
        pop rdx
        call memcpy
objtool_LBB3_824:
        xor eax, eax
        mov qword[rbp - 176], rax
        mov rdi, qword[rbp - 232]
        mov rsi, qword[rbp - 160]
        xor edx, edx
        mov rcx, qword[rbp - 184]
        call ar_store
        xor eax, eax
        mov qword[rbp - 192], rax
objtool_LBB3_825:
        mov rax, qword[rbp - 248]
        add eax, ebx
        add eax, 8
        mov dword[rbp - 260], eax
        mov rcx, qword[rbp - 232]
        mov rax, qword[rbp - 192]
        add rax, rcx
        mov qword[rbp - 256], rax
        mov rax, qword[rbp - 160]
        add rax, rcx
        mov qword[rbp - 408], rax
        add qword[rbp - 128], rcx
        xor eax, eax
        mov qword[rbp - 80], rax
        mov eax, dword[archive+64]
        mov dword[rbp - 232], eax
        mov dword[rbp - 136], 0
        xor r12d, r12d
        xor eax, eax
        mov qword[rbp - 112], rax
objtool_LBB3_826:
        cmp qword[rbp - 184], r12
        je objtool_LBB3_831
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 8*r12 + 4]
        imul rax, rax, 36
        lea rcx, [archive]
        mov r15d, dword[rax + rcx + 84]
        add r15d, dword[rbp - 216]
        cmp qword[rbp - 96], 0
        je objtool_LBB3_829
        mov r14d, dword[rbp - 80]
        add r14, qword[rbp - 256]
        mov rdi, r14
        mov rbx, qword[rbp - 96]
        mov esi, ebx
        mov r13d, dword[rbp - 232]
        mov edx, r13d
        mov rcx, qword[rbp - 112]
        call ar_store
        add r14, qword[rbp - 192]
        mov rdi, r14
        mov esi, ebx
        mov edx, r13d
        jmp objtool_LBB3_830
objtool_LBB3_829:
        mov edi, dword[rbp - 136]
        add rdi, qword[rbp - 408]
        mov rsi, qword[rbp - 160]
        xor edx, edx
objtool_LBB3_830:
        mov ecx, r15d
        call ar_store
        mov rax, qword[rbp - 88]
        mov r15d, dword[rax + 8*r12]
        add r15, qword[rbp - 64]
        mov rdi, r15
        call length
        mov r14d, eax
        lea edx, [r14 + 1]
        mov rbx, qword[rbp - 112]
        mov edi, ebx
        add rdi, qword[rbp - 128]
        mov rsi, r15
        call memcpy
        add ebx, r14d
        inc ebx
        mov qword[rbp - 112], rbx
        inc r12
        mov eax, dword[rbp - 136]
        add eax, dword[rbp - 160]
        mov dword[rbp - 136], eax
        mov rax, qword[rbp - 80]
        add eax, dword[rbp - 176]
        mov qword[rbp - 80], rax
        jmp objtool_LBB3_826
objtool_LBB3_831:
        mov rax, qword[rbp - 128]
        add rax, qword[rbp - 248]
        mov qword[rbp - 128], rax
        mov rcx, qword[rbp - 392]
        add ecx, dword[rbp - 384]
        sub ecx, dword[archive+44]
        xor eax, eax
objtool_LBB3_832:
        cmp rcx, rax
        je objtool_LBB3_834
        mov rdx, qword[rbp - 128]
        mov byte[rdx + rax], 0
        inc rax
        jmp objtool_LBB3_832
objtool_LBB3_834:
        cmp qword[archive+8], 0
        je objtool_LBB3_841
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
objtool_LBB3_836:
        cmp rdi, rcx
        jae objtool_LBB3_838
        mov r8d, edx
        and r8d, -4
        mov r9d, dword[rsi]
        add r9d, dword[rbp - 216]
        mov dword[rax + r8 + 4], r9d
        inc rdi
        add rsi, 36
        add rdx, 4
        jmp objtool_LBB3_836
objtool_LBB3_838:
        shl ecx, 2
        mov r12, qword[rbp - 184]
        mov dword[rax + rcx + 4], r12d
        mov ecx, dword[archive+36]
        lea r15d, [4*rcx + 8]
        add r15, rax
        mov rdi, qword[rbp - 88]
        mov esi, r12d
        mov rdx, qword[rbp - 64]
        call ar_sort
        mov ebx, dword[rbp - 376]
        mov qword[rbp - 80], r15
        add rbx, r15
        add r12, r12
        xor r13d, r13d
objtool_LBB3_839:
        cmp r12, r13
        je objtool_LBB3_841
        mov eax, r13d
        and eax, -2
        mov rdx, qword[rbp - 88]
        mov ecx, dword[rdx + 4*r13 + 4]
        inc ecx
        mov rsi, qword[rbp - 80]
        mov word[rsi + rax], cx
        mov r15d, dword[rdx + 4*r13]
        add r15, qword[rbp - 64]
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
        jmp objtool_LBB3_839
objtool_LBB3_841:
        lea r12, [rules]
        mov eax, dword[rbp - 216]
        jmp objtool_LBB3_727
objtool_LBB3_842:
        mov rax, qword[new_symbols]
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 80]
        lea ebx, [4*rax + 4]
        mov r14, qword[archive]
        lea rax, [r14 + 4]
        mov qword[rbp - 112], rax
        mov rax, qword[rbp - 72]
        lea r15, [4*rax]
        xor r12d, r12d
objtool_LBB3_843:
        cmp r15, r12
        je objtool_LBB3_845
        mov rax, qword[rbp - 112]
        lea rdi, [rax + r12]
        call ar_word
        mov rcx, qword[rbp - 88]
        mov dword[rcx + 2*r12], ebx
        mov dword[rcx + 2*r12 + 4], eax
        mov edi, ebx
        add rdi, r14
        call length
        add ebx, eax
        inc ebx
        add r12, 4
        jmp objtool_LBB3_843
objtool_LBB3_845:
        mov rdx, qword[archive]
        mov rdi, qword[rbp - 88]
        mov rbx, qword[rbp - 80]
        mov esi, ebx
        mov qword[rbp - 112], rdx
        call ar_sort
        mov rax, qword[rbp - 120]
        lea eax, [rax + 2*rbx]
        mov dword[rbp - 120], eax
        mov rax, qword[rbp - 136]
        add rax, r13
        add rax, 8
        mov qword[rbp - 136], rax
        xor eax, eax
        mov qword[rbp - 80], rax
objtool_LBB3_846:
        mov r14d, dword[rbp - 120]
        mov rax, qword[rbp - 80]
        cmp qword[rbp - 72], rax
        je objtool_LBB3_853
        mov rax, qword[rbp - 136]
        mov rcx, qword[rbp - 80]
        movzx ebx, word[rax + 2*rcx]
        mov rax, qword[rbp - 88]
        mov r12d, dword[rax + 8*rcx]
        add r12, qword[rbp - 112]
        mov rdi, r12
        call length
        test ebx, ebx
        je objtool_LBB3_755
        cmp dword[rbp - 104], ebx
        jb objtool_LBB3_755
        mov r15d, eax
        dec ebx
        imul rax, rbx, 36
        lea rcx, [archive]
        mov eax, dword[rax + rcx + 76]
        mov rcx, qword[rbp - 88]
        mov rdx, qword[rbp - 80]
        cmp eax, dword[rcx + 8*rdx + 4]
        jne objtool_LBB3_755
        inc r15d
        mov eax, dword[rbp - 96]
        sub eax, dword[rbp - 120]
        cmp r15d, eax
        ja objtool_LBB3_755
        add r14, r13
        mov rdi, r12
        mov rsi, r14
        call same
        test eax, eax
        je objtool_LBB3_755
        add dword[rbp - 120], r15d
        inc qword[rbp - 80]
        jmp objtool_LBB3_846
objtool_LBB3_853:
        mov eax, dword[rbp - 120]
        cmp dword[rbp - 96], eax
        lea r12, [rules]
        je objtool_LBB3_620
        mov ecx, dword[rbp - 120]
        inc ecx
        lea rax, [objtool_L_str_149]
        cmp ecx, dword[rbp - 96]
        jne objtool_LBB3_757
        xor ecx, ecx
        cmp byte[r13 + r14], 0
        sete cl
        jmp objtool_LBB3_619
objtool_LBB3_856:
        test esi, esi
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
objtool_LBB3_857:
        mov qword[rbp - 224], rax
        jmp objtool_LBB3_895
objtool_LBB3_858:
        lea rax, [objtool_L_str_96]
        jmp objtool_LBB3_891
objtool_LBB3_859:
        cmp dword[rbp - 224], 0
        jne objtool_LBB3_895
        test byte[quiet_address], 1
        jne objtool_LBB3_895
        lea r15, [addresses]
        mov eax, dword[address_count]
        xor ecx, ecx
        mov qword[rbp - 224], rcx
        lea rbx, [objtool_L_str_10]
        lea r14, [objtool_L_str_3]
        xor r12d, r12d
objtool_LBB3_862:
        movsxd rcx, eax
        cmp r12, rcx
        jge objtool_LBB3_895
        cmp byte[r15 + 18], 0
        jne objtool_LBB3_865
        mov rdi, rbx
        call print
        mov rdi, qword[r15]
        call print
        mov rdi, r14
        call print
        mov eax, dword[address_count]
objtool_LBB3_865:
        inc r12
        add r15, 24
        jmp objtool_LBB3_862
objtool_LBB3_866:
        lea rax, [objtool_L_str_99]
        jmp objtool_LBB3_891
objtool_LBB3_867:
        lea rdi, [objtool_L_str_8]
        jmp objtool_LBB3_894
objtool_LBB3_868:
        cmp eax, 1
        je objtool_LBB3_875
        test byte[padding], 1
        je objtool_LBB3_875
        cmp eax, 3
        je objtool_LBB3_890
        cmp ecx, 1
        jne objtool_LBB3_890
        test byte[editing], 1
        jne objtool_LBB3_890
        cmp dword[dwo], 0
        jne objtool_LBB3_890
        test byte[debug_only], 1
        jne objtool_LBB3_890
objtool_LBB3_875:
        mov eax, dword[stride]
        test eax, eax
        mov ecx, dword[rbp - 200]
        jne objtool_LBB3_886
        test ecx, ecx
        jne objtool_LBB3_886
        cmp dword[rbp - 144], 0
        jne objtool_LBB3_886
objtool_LBB3_878:
        mov eax, dword[file_count]
        xor r13d, r13d
        test eax, eax
        je objtool_LBB3_419
        cmp eax, 2
        jl objtool_LBB3_882
        test esi, esi
        je objtool_LBB3_882
        cmp qword[output_path], 0
        jne objtool_LBB3_419
objtool_LBB3_882:
        test esi, esi
        je objtool_LBB3_904
        mov eax, dword[rule_count]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        imul rdx, rax, 48
        push 1
        pop rdi
        xor eax, eax
        lea r8, [rules]
objtool_LBB3_884:
        cmp rdx, rcx
        je objtool_LBB3_896
        cmp dword[rcx + r8], 4
        cmove eax, edi
        add rcx, 48
        jmp objtool_LBB3_884
objtool_LBB3_886:
        test ecx, ecx
        je objtool_LBB3_889
        sub eax, dword[lane]
        jbe objtool_LBB3_889
        cmp dword[lane_width], eax
        jbe objtool_LBB3_878
objtool_LBB3_889:
        lea rax, [objtool_L_str_102]
        jmp objtool_LBB3_891
objtool_LBB3_890:
        lea rax, [objtool_L_str_101]
objtool_LBB3_891:
        mov qword[option_error], rax
objtool_LBB3_892:
        test esi, esi
        lea rax, [objtool_L_str_1]
        lea rdi, [objtool_L_str]
        cmove rdi, rax
objtool_LBB3_893:
        call print
        lea rdi, [objtool_L_str_2]
        call print
        mov rdi, qword[option_error]
        call print
        lea rdi, [objtool_L_str_3]
objtool_LBB3_894:
        call print
objtool_LBB3_895:
        mov rax, qword[rbp - 224]
        add rsp, 376
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB3_896:
        cmp dword[dwo], 0
        jne objtool_LBB3_907
        test byte[debug_only], 1
        jne objtool_LBB3_907
        test byte[debug], 1
        jne objtool_LBB3_907
        test byte[unused], 1
        jne objtool_LBB3_907
        test byte[locals], 1
        jne objtool_LBB3_907
        test byte[temporary], 1
        jne objtool_LBB3_907
        test eax, eax
        jne objtool_LBB3_907
        mov byte[all], 1
        jmp objtool_LBB3_907
objtool_LBB3_904:
        cmp eax, 2
        jne objtool_LBB3_906
        mov dword[file_count], 1
        mov rax, qword[files+8]
        mov qword[output_path], rax
        jmp objtool_LBB3_907
objtool_LBB3_906:
        jg objtool_LBB3_419
objtool_LBB3_907:
        push 1
        pop r13
        cmp byte[all], 0
        jne objtool_LBB3_909
        test byte[unused], 1
        je objtool_LBB3_419
objtool_LBB3_909:
        mov byte[debug], 1
        jmp objtool_LBB3_419
objtool_LBB3_910:
        cmp dword[rbp - 48], 263
        lea rax, [objtool_L_str_91]
        lea rcx, [objtool_L_str_90]
        cmovne rcx, rax
        mov qword[rbp - 240], rcx
objtool_LBB3_911:
        mov rax, qword[rbp - 240]
        jmp objtool_LBB3_913
objtool_LBB3_912:
        lea rax, [objtool_L_str_109]
objtool_LBB3_913:
        mov qword[option_error], rax
objtool_LBB3_914:
        mov esi, dword[rbp - 52]
        jmp objtool_LBB3_892
objtool_LBB3_915:
        cmp qword[option_error], 0
        mov esi, dword[rbp - 52]
        jne objtool_LBB3_892
        lea rax, [objtool_L_str_87]
        jmp objtool_LBB3_891
objtool_LBB3_917:
        xor r13d, r13d
        jmp objtool_LBB3_418
objtool_LBB3_918:
        lea rax, [objtool_L_str_88]
        jmp objtool_LBB3_913
objtool_LBB3_919:
        cmp dword[rbp - 48], 6
        lea rax, [objtool_L_str_110]
        lea rcx, [objtool_L_str_111]
        cmove rcx, rax
        mov qword[option_error], rcx
        jmp objtool_LBB3_914
objtool_LBB3_920:
        lea rax, [objtool_L_str_118]
        mov qword[option_error], rax
        jmp objtool_LBB3_418
objtool_LBB3_921:
        lea rax, [objtool_L_str_121]
        jmp objtool_LBB3_913
objtool_LBB3_922:
        cmp qword[option_error], 0
        mov esi, dword[rbp - 52]
        jne objtool_LBB3_892
        lea rax, [objtool_L_str_92]
        jmp objtool_LBB3_891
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
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
objtool_LBB6_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je objtool_LBB6_4
        cmp cl, dl
        jne objtool_LBB6_4
        inc rax
        jmp objtool_LBB6_1
objtool_LBB6_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
split:
        push rbp
        mov rbp, rsp
        mov rax, rdi
objtool_LBB7_1:
        mov cl, byte[rax]
        inc rax
        test cl, cl
        je objtool_LBB7_3
        cmp cl, sil
        jne objtool_LBB7_1
objtool_LBB7_3:
        test cl, cl
        je objtool_LBB7_4
        mov byte[rax - 1], 0
        jmp objtool_LBB7_6
objtool_LBB7_4:
        xor eax, eax
objtool_LBB7_6:
        pop rbp
        ret
format_code:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rsi, [objtool_L_str_103]
        call same
        test eax, eax
        je objtool_LBB8_3
        push 1
        jmp objtool_LBB8_2
objtool_LBB8_3:
        lea rsi, [objtool_L_str_104]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB8_5
        push 4
        jmp objtool_LBB8_2
objtool_LBB8_5:
        lea rsi, [objtool_L_str_105]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB8_7
        push 5
        jmp objtool_LBB8_2
objtool_LBB8_7:
        lea rsi, [objtool_L_str_106]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB8_9
        push 2
        jmp objtool_LBB8_2
objtool_LBB8_9:
        lea rsi, [objtool_L_str_107]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB8_11
        push 3
objtool_LBB8_2:
        pop rax
objtool_LBB8_12:
        add rsp, 8
        pop rbx
        pop rbp
        ret
objtool_LBB8_11:
        lea rsi, [objtool_L_str_108]
        mov rdi, rbx
        call same
        mov ecx, eax
        xor eax, eax
        cmp ecx, 1
        sbb eax, eax
        or eax, 3
        jmp objtool_LBB8_12
symbol_value:
        mov r8b, byte[rdi]
        lea eax, [r8 - 43]
        and al, -3
        cmp al, 1
        adc rdi, 0
        mov al, byte[rdi]
        cmp al, 48
        jne objtool_LBB9_3
        movzx eax, byte[rdi + 1]
        or eax, 32
        cmp eax, 120
        jne objtool_LBB9_7
        mov al, byte[rdi + 2]
        add rdi, 2
        push 16
        jmp objtool_LBB9_4
objtool_LBB9_3:
        push 10
objtool_LBB9_4:
        pop rcx
        test al, al
        jne objtool_LBB9_8
        xor ecx, ecx
        jmp objtool_LBB9_24
objtool_LBB9_7:
        mov al, 48
        push 8
        pop rcx
objtool_LBB9_8:
        push rbp
        mov rbp, rsp
        mov r10d, ecx
        inc rdi
        xor r9d, r9d
objtool_LBB9_9:
        test al, al
        je objtool_LBB9_20
        lea ecx, [rax - 48]
        cmp cl, 9
        ja objtool_LBB9_12
        movzx ecx, cl
        jmp objtool_LBB9_16
objtool_LBB9_12:
        lea edx, [rax - 97]
        movzx ecx, al
        cmp dl, 5
        ja objtool_LBB9_14
        add ecx, -87
        jmp objtool_LBB9_16
objtool_LBB9_14:
        add al, -65
        cmp al, 5
        ja objtool_LBB9_19
        add ecx, -55
objtool_LBB9_16:
        cmp ecx, r10d
        jae objtool_LBB9_19
        mov r11d, ecx
        mov rax, r11
        not rax
        xor ecx, ecx
        xor edx, edx
        div r10
        cmp r9, rax
        ja objtool_LBB9_23
        imul r9, r10
        add r9, r11
        mov al, byte[rdi]
        inc rdi
        jmp objtool_LBB9_9
objtool_LBB9_19:
        xor ecx, ecx
        jmp objtool_LBB9_23
objtool_LBB9_20:
        cmp r8b, 45
        jne objtool_LBB9_22
        xor ecx, ecx
        mov rax, -9223372036854775808
        cmp r9, rax
        ja objtool_LBB9_23
objtool_LBB9_22:
        mov rax, r9
        neg rax
        cmp r8b, 45
        cmovne rax, r9
        mov qword[rsi], rax
        push 1
        pop rcx
objtool_LBB9_23:
        pop rbp
objtool_LBB9_24:
        mov eax, ecx
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
objtool_LBB10_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne objtool_LBB10_1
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
        jne objtool_LBB11_1
        mov eax, r14d
        and eax, -2
        cmp eax, 4
        sete al
        lea ecx, [r14 - 7]
        cmp ecx, 5
        setb r12b
        or r12b, al
        jmp objtool_LBB11_3
objtool_LBB11_1:
        xor r12d, r12d
objtool_LBB11_3:
        mov ebx, dword[rule_count]
        lea rcx, [rules]
        xor eax, eax
        mov qword[rbp - 48], rax
objtool_LBB11_4:
        mov r13, rbx
        dec rbx
        imul rax, r13, 48
        lea r15, [rax + rcx]
        add r15, -48
objtool_LBB11_5:
        test r13d, r13d
        jle objtool_LBB11_20
        dec r13
        cmp dword[r15], r14d
        jne objtool_LBB11_12
        mov rdi, qword[r15 + 8]
        test r12b, r12b
        je objtool_LBB11_14
        cmp byte[rdi], 33
        jne objtool_LBB11_11
        inc rdi
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        je objtool_LBB11_12
        jmp objtool_LBB11_10
objtool_LBB11_14:
        cmp r14d, 3
        ja objtool_LBB11_18
        cmp r14d, 2
        je objtool_LBB11_18
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        je objtool_LBB11_12
        jmp objtool_LBB11_17
objtool_LBB11_11:
        cmp qword[rbp - 48], 0
        jne objtool_LBB11_12
        jmp objtool_LBB11_13
objtool_LBB11_18:
        mov rsi, qword[rbp - 56]
        call same
        test eax, eax
        jne objtool_LBB11_19
objtool_LBB11_12:
        dec rbx
        add r15, -48
        jmp objtool_LBB11_5
objtool_LBB11_13:
        mov rsi, qword[rbp - 56]
        call pattern_match
        test eax, eax
        mov eax, 0
        cmove r15, rax
        mov qword[rbp - 48], r15
        lea rcx, [rules]
        jmp objtool_LBB11_4
objtool_LBB11_17:
        mov qword[rbp - 48], r15
        jmp objtool_LBB11_20
objtool_LBB11_10:
        xor eax, eax
        mov qword[rbp - 48], rax
        jmp objtool_LBB11_20
objtool_LBB11_19:
        imul rax, r13, 48
        lea rcx, [rules]
        add rcx, rax
        mov qword[rbp - 48], rcx
objtool_LBB11_20:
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
        je objtool_LBB12_62
        mov r14, rsi
        cmp byte[rsi], 0
        je objtool_LBB12_62
        mov ebx, edi
        cmp edi, 1
        ja objtool_LBB12_9
        mov eax, dword[rule_count]
        xor r12d, r12d
        test eax, eax
        cmovle eax, r12d
        imul r13, rax, 48
        lea r15, [rules]
objtool_LBB12_4:
        cmp r13, r12
        je objtool_LBB12_9
        mov eax, dword[r12 + r15]
        xor eax, ebx
        cmp eax, 1
        jne objtool_LBB12_7
        mov rsi, qword[r12 + r15 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB12_8
objtool_LBB12_7:
        add r12, 48
        jmp objtool_LBB12_4
objtool_LBB12_9:
        cmp ebx, 11
        ja objtool_LBB12_17
        mov eax, 4016
        bt eax, ebx
        jae objtool_LBB12_17
        mov ecx, dword[rule_count]
        xor r13d, r13d
        test ecx, ecx
        mov eax, 0
        mov qword[rbp - 48], rcx
        cmovg eax, ecx
        imul r15, rax, 48
        lea r12, [rules]
objtool_LBB12_12:
        cmp r15, r13
        je objtool_LBB12_13
        cmp dword[r13 + r12], ebx
        jne objtool_LBB12_16
        mov rsi, qword[r13 + r12 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB12_61
objtool_LBB12_16:
        add r13, 48
        jmp objtool_LBB12_12
objtool_LBB12_13:
        mov rcx, qword[rbp - 48]
objtool_LBB12_18:
        cmp ecx, 128
        mov r15d, 0
        je objtool_LBB12_62
        cmp ebx, 6
        jne objtool_LBB12_20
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
objtool_LBB12_8:
        lea rax, [objtool_L_str_129]
        mov qword[option_error], rax
objtool_LBB12_51:
        xor r15d, r15d
        jmp objtool_LBB12_62
objtool_LBB12_20:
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
        jg objtool_LBB12_22
        cmp r13d, 2
        je objtool_LBB12_22
objtool_LBB12_46:
        cmp r13d, 12
        jne objtool_LBB12_53
        mov eax, dword[rule_count]
        cmp eax, 2
        push 1
        pop rcx
        cmovge ecx, eax
        mov byte[editing], 1
        dec ecx
        imul r15, rcx, 48
        xor r12d, r12d
objtool_LBB12_48:
        cmp r15, r12
        je objtool_LBB12_53
        mov eax, dword[r12 + rdx]
        and eax, -2
        cmp eax, 12
        jne objtool_LBB12_52
        mov rsi, qword[r12 + rdx + 8]
        mov rdi, r14
        call same
        lea rdx, [rules]
        test eax, eax
        jne objtool_LBB12_51
objtool_LBB12_52:
        add r12, 48
        jmp objtool_LBB12_48
objtool_LBB12_17:
        mov ecx, dword[rule_count]
        jmp objtool_LBB12_18
objtool_LBB12_22:
        push 61
        pop rsi
        mov rdi, r14
        call split
        cmp byte[r14], 0
        je objtool_LBB12_62
        test rax, rax
        je objtool_LBB12_62
        cmp byte[rax], 0
        je objtool_LBB12_62
        mov dword[rbp - 52], r13d
        lea rdx, [rules]
        mov qword[r12 + rdx + 16], rax
        mov r13, rax
        cmp ebx, 3
        je objtool_LBB12_28
        cmp ebx, 2
        jne objtool_LBB12_64
        push 44
        pop rsi
        mov rdi, rax
        mov qword[rbp - 48], rax
        call split
        lea rdx, [rules]
        mov r13, rax
        mov rax, qword[rbp - 48]
objtool_LBB12_28:
        cmp byte[rax], 0
        je objtool_LBB12_62
        test r13, r13
        je objtool_LBB12_53
        lea rax, [r12 + rdx]
        add rax, 24
        mov qword[rbp - 64], rax
        xor r12d, r12d
        mov dword[rbp - 48], 0
objtool_LBB12_31:
        mov rdi, r13
        push 44
        pop rsi
        call split
        mov r15, rax
        mov rdi, r13
        lea rsi, [objtool_L_str_130]
        call same
        test eax, eax
        je objtool_LBB12_37
        or r12d, 2
        jmp objtool_LBB12_33
objtool_LBB12_37:
        mov rdi, r13
        lea rsi, [objtool_L_str_131]
        call same
        test eax, eax
        je objtool_LBB12_39
        or r12d, 4
        jmp objtool_LBB12_33
objtool_LBB12_39:
        mov rdi, r13
        lea rsi, [objtool_L_str_132]
        call same
        test eax, eax
        je objtool_LBB12_41
        or dword[rbp - 48], 1
        jmp objtool_LBB12_33
objtool_LBB12_41:
        mov rdi, r13
        lea rsi, [objtool_L_str_133]
        call same
        test eax, eax
        je objtool_LBB12_43
        or dword[rbp - 48], 2
        jmp objtool_LBB12_33
objtool_LBB12_43:
        mov rdi, r13
        lea rsi, [objtool_L_str_134]
        call same
        test eax, eax
        jne objtool_LBB12_33
        mov rdi, r13
        lea rsi, [objtool_L_str_135]
        call same
        test eax, eax
        je objtool_LBB12_45
objtool_LBB12_33:
        mov r13, r15
        test r15, r15
        jne objtool_LBB12_31
        xor eax, eax
        cmp dword[rbp - 48], 1
        sete al
        or r12d, eax
        mov rax, qword[rbp - 64]
        mov dword[rax], r12d
        lea rdx, [rules]
        jmp objtool_LBB12_35
objtool_LBB12_53:
        cmp ebx, 9
        je objtool_LBB12_59
        cmp ebx, 5
        je objtool_LBB12_57
        test ebx, ebx
        jne objtool_LBB12_58
        mov byte[only], 1
        jmp objtool_LBB12_61
objtool_LBB12_57:
        mov byte[keep], 1
        jmp objtool_LBB12_61
objtool_LBB12_59:
        mov byte[keep_global], 1
        jmp objtool_LBB12_60
objtool_LBB12_58:
        add ebx, -12
        cmp ebx, -5
        jb objtool_LBB12_61
objtool_LBB12_60:
        mov byte[elf_rules], 1
objtool_LBB12_61:
        push 1
        pop r15
objtool_LBB12_62:
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB12_64:
        cmp byte[rax], 0
        je objtool_LBB12_62
objtool_LBB12_35:
        cmp ebx, 14
        mov r13d, dword[rbp - 52]
        jne objtool_LBB12_46
        inc dword[dumps]
        jmp objtool_LBB12_61
objtool_LBB12_45:
        mov rax, qword[rbp - 64]
        or dword[rax], -1
        jmp objtool_LBB12_51
starts:
        push rbp
        mov rbp, rsp
        xor eax, eax
objtool_LBB13_1:
        mov cl, byte[rsi + rax]
        test cl, cl
        je objtool_LBB13_4
        cmp byte[rdi + rax], cl
        jne objtool_LBB13_4
        inc rax
        jmp objtool_LBB13_1
objtool_LBB13_4:
        xor eax, eax
        test cl, cl
        sete al
        pop rbp
        ret
map_field:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
objtool_LBB14_1:
        mov dl, byte[rcx]
        lea eax, [rdx - 1]
        inc rcx
        cmp al, 32
        jb objtool_LBB14_1
        lea rax, [rcx - 1]
objtool_LBB14_3:
        cmp dl, 33
        jb objtool_LBB14_5
        mov dl, byte[rcx]
        inc rcx
        jmp objtool_LBB14_3
objtool_LBB14_5:
        lea rsi, [rcx - 1]
        test dl, dl
        je objtool_LBB14_6
        mov byte[rsi], 0
        jmp objtool_LBB14_8
objtool_LBB14_6:
        mov rcx, rsi
objtool_LBB14_8:
        mov qword[rdi], rcx
        pop rbp
        ret
rename_pair:
        xor eax, eax
        test rdi, rdi
        je objtool_LBB15_16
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
        je objtool_LBB15_15
        mov r14, rdi
        cmp byte[rdi], 0
        je objtool_LBB15_15
        cmp byte[rbx], 0
        je objtool_LBB15_15
        movsxd rcx, dword[rule_count]
        cmp rcx, 128
        jne objtool_LBB15_5
        lea rcx, [objtool_L_str_118]
        mov qword[option_error], rcx
        jmp objtool_LBB15_15
objtool_LBB15_5:
        xor r13d, r13d
        test ecx, ecx
        mov eax, 0
        mov qword[rbp - 48], rcx
        cmovg eax, ecx
        imul r15, rax, 48
        lea r12, [rules]
objtool_LBB15_6:
        cmp r15, r13
        je objtool_LBB15_13
        cmp dword[r13 + r12], 6
        jne objtool_LBB15_17
        mov rsi, qword[r13 + r12 + 8]
        mov rdi, r14
        call same
        test eax, eax
        jne objtool_LBB15_9
        mov rsi, qword[r13 + r12 + 16]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB15_11
objtool_LBB15_17:
        add r13, 48
        jmp objtool_LBB15_6
objtool_LBB15_13:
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
        jmp objtool_LBB15_15
objtool_LBB15_9:
        lea rax, [objtool_L_str_119]
        jmp objtool_LBB15_12
objtool_LBB15_11:
        lea rax, [objtool_L_str_120]
objtool_LBB15_12:
        mov qword[option_error], rax
        xor eax, eax
objtool_LBB15_15:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
objtool_LBB15_16:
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
objtool_LBB16_1:
        mov r10b, byte[rsi]
objtool_LBB16_3:
        test r10b, r10b
        je objtool_LBB16_32
        movzx r11d, byte[rdi]
        cmp r11d, 42
        jne objtool_LBB16_5
objtool_LBB16_13:
        movzx r8d, byte[rdi + 1]
        inc rdi
        cmp r8d, 42
        je objtool_LBB16_13
        test r8d, r8d
        je objtool_LBB16_15
        mov r8, rdi
        mov r9, rsi
        jmp objtool_LBB16_3
objtool_LBB16_5:
        test r11d, r11d
        je objtool_LBB16_11
        cmp r11d, 63
        je objtool_LBB16_30
        cmp r11d, 91
        je objtool_LBB16_16
        cmp r11d, 92
        jne objtool_LBB16_10
        mov r11b, byte[rdi + 1]
        inc rdi
objtool_LBB16_10:
        cmp r11b, r10b
        jne objtool_LBB16_11
objtool_LBB16_30:
        inc rdi
        inc rsi
        jmp objtool_LBB16_1
objtool_LBB16_16:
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
objtool_LBB16_17:
        xor r12d, r12d
        cmp r15b, 92
        sete r12b
        mov r14b, byte[rdi + r12]
        test r14b, r14b
        je objtool_LBB16_11
        add rdi, r12
        lea r13, [rdi + 1]
        mov r15b, byte[rdi + 1]
        cmp r15b, 45
        jne objtool_LBB16_19
        movzx r12d, byte[rdi + 2]
        cmp r12d, 93
        je objtool_LBB16_21
        mov r15, rax
        cmp r12d, 92
        jne objtool_LBB16_24
        mov r12b, byte[rdi + 3]
        mov r15, rcx
objtool_LBB16_24:
        test r12b, r12b
        je objtool_LBB16_11
        add rdi, r15
        inc rdi
        mov r15b, byte[rdi]
        jmp objtool_LBB16_26
objtool_LBB16_21:
        mov r15b, 45
objtool_LBB16_19:
        mov rdi, r13
        mov r12d, r14d
objtool_LBB16_26:
        mov r13d, ebx
        cmp r12b, r10b
        jb objtool_LBB16_28
        mov r13d, edx
objtool_LBB16_28:
        cmp r14b, r10b
        cmovbe ebx, r13d
        cmp r15b, 93
        jne objtool_LBB16_17
        cmp ebx, r11d
        jne objtool_LBB16_30
objtool_LBB16_11:
        test r8, r8
        je objtool_LBB16_12
        inc r9
        mov rdi, r8
        mov rsi, r9
        jmp objtool_LBB16_1
objtool_LBB16_32:
        mov cl, byte[rdi]
        inc rdi
        cmp cl, 42
        je objtool_LBB16_32
        xor eax, eax
        test cl, cl
        sete al
        jmp objtool_LBB16_34
objtool_LBB16_15:
        push 1
        pop rax
objtool_LBB16_34:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB16_12:
        xor eax, eax
        jmp objtool_LBB16_34
dump_only:
        push rbp
        mov rbp, rsp
        mov ecx, dword[dumps]
        xor eax, eax
        test ecx, ecx
        je objtool_LBB17_23
        cmp ecx, dword[rule_count]
        jne objtool_LBB17_23
        test byte[elf_rules], 1
        jne objtool_LBB17_23
        cmp qword[symbol_prefix], 0
        jne objtool_LBB17_23
        cmp qword[section_prefix], 0
        jne objtool_LBB17_23
        cmp qword[alloc_prefix], 0
        jne objtool_LBB17_23
        test byte[all], 1
        jne objtool_LBB17_23
        test byte[debug], 1
        jne objtool_LBB17_23
        test byte[unused], 1
        jne objtool_LBB17_23
        test byte[locals], 1
        jne objtool_LBB17_23
        test byte[temporary], 1
        jne objtool_LBB17_23
        cmp dword[dwo], 0
        jne objtool_LBB17_23
        test byte[debug_only], 1
        jne objtool_LBB17_23
        test byte[decompress], 1
        jne objtool_LBB17_23
        cmp dword[reverse_group], 0
        jne objtool_LBB17_23
        cmp dword[stride], 0
        jne objtool_LBB17_23
        test byte[padding], 1
        jne objtool_LBB17_23
        cmp dword[address_count], 0
        jne objtool_LBB17_23
        cmp byte[section_adjust+8], 0
        jne objtool_LBB17_23
        cmp byte[start_set], 1
        je objtool_LBB17_23
        cmp byte[start_adjust+8], 0
        jne objtool_LBB17_23
        mov ecx, dword[output_format]
        cmp ecx, 1
        je objtool_LBB17_23
        xor eax, eax
        cmp ecx, 3
        setne al
objtool_LBB17_23:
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
        jne objtool_LBB18_4
        test byte[rbp - 80], 16
        jne objtool_LBB18_4
        mov r12, qword[rbp - 48]
        mov ecx, r15d
        cmp r12, rcx
        ja objtool_LBB18_4
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r12
        call load_bounded
        cmp rax, r12
        push -1
        pop rax
        cmove rax, r12
objtool_LBB18_4:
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
        sub rsp, 504
        mov qword[rbp - 48], rdi
        mov ecx, dword[rule_count]
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        imul rcx, rcx, 48
        lea rdx, [rules]
objtool_LBB19_1:
        cmp rcx, rax
        je objtool_LBB19_3
        and word[rax + rdx + 44], 0
        add rax, 48
        jmp objtool_LBB19_1
objtool_LBB19_3:
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        je objtool_LBB19_7
        lea rax, [objtool_L_str_175]
        mov qword[rbp - 80], rax
        cmp byte[debug_only], 0
        jne objtool_LBB19_13
        test byte[editing], 1
        jne objtool_LBB19_13
        cmp dword[dwo], 0
        jne objtool_LBB19_13
objtool_LBB19_7:
        and dword[sec_count], 0
        and dword[shstrings], 0
        and dword[shndx], 0
        and dword[strtab], 0
        and dword[symtab], 0
        and dword[symcount], 0
        and dword[used], 0
        mov edi, dword[hex_input]
        test edi, edi
        je objtool_LBB19_14
        mov rbx, qword[new_symbols]
        xor eax, eax
        mov qword[rbp - 80], rax
        cmp dword[hex_output], 0
        je objtool_LBB19_16
        mov edi, dword[input_size]
        shr edi, 1
        inc edi
        call workspace
        mov r8, rax
        cmp dword[hex_output], 0
        je objtool_LBB19_17
        test r8, r8
        jne objtool_LBB19_17
objtool_LBB19_11:
        lea rax, [objtool_L_str_176]
objtool_LBB19_12:
        mov qword[rbp - 80], rax
objtool_LBB19_13:
        mov rax, qword[rbp - 80]
        add rsp, 504
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB19_14:
        mov r12d, dword[input_size]
        cmp r12, 4
        jae objtool_LBB19_108
        xor eax, eax
        jmp objtool_LBB19_109
objtool_LBB19_16:
        xor r8d, r8d
        jmp objtool_LBB19_18
objtool_LBB19_17:
        mov edi, dword[hex_input]
objtool_LBB19_18:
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
        mov byte[rbp - 224], al
        push 5
        pop r13
        xor edx, edx
        xor eax, eax
        mov qword[rbp - 208], rax
        xor eax, eax
        mov qword[rbp - 192], rax
        xor eax, eax
        mov qword[rbp - 160], rax
        mov qword[rbp - 168], rcx
        mov qword[rbp - 72], rbx
        mov dword[rbp - 96], edi
        mov qword[rbp - 248], r8
        mov dword[rbp - 112], r9d
objtool_LBB19_19:
        cmp edx, 2
        je objtool_LBB19_13
        mov dword[rbp - 152], edx
        xor eax, eax
        mov ecx, dword[input_size]
        mov dword[rbp - 56], ecx
        mov dword[rbp - 240], 0
        xor r11d, r11d
        mov dword[rbp - 200], 0
        mov dword[rbp - 144], 0
        mov dword[rbp - 104], 0
        xor ecx, ecx
        mov qword[rbp - 232], rcx
        xor ecx, ecx
        mov qword[rbp - 176], rcx
        xor ecx, ecx
        mov qword[rbp - 216], rcx
objtool_LBB19_21:
        cmp r11d, dword[rbp - 56]
        jae objtool_LBB19_96
        mov ecx, r11d
        mov rdx, qword[source_bytes]
        mov r11d, r11d
        mov qword[rbp - 88], rdx
        movzx edx, byte[rdx + r11]
        inc r11
        cmp edx, 10
        je objtool_LBB19_21
        cmp edx, 13
        je objtool_LBB19_21
        test eax, eax
        jne objtool_LBB19_11
        cmp r9d, edx
        jne objtool_LBB19_11
        xor r10d, r10d
        cmp edi, 5
        jne objtool_LBB19_31
        cmp r11d, dword[rbp - 56]
        jae objtool_LBB19_11
        mov rax, qword[rbp - 88]
        movzx eax, byte[rax + r11]
        add eax, -48
        cmp eax, 9
        ja objtool_LBB19_11
        cmp eax, 4
        je objtool_LBB19_11
        mov qword[rbp - 128], rax
        add ecx, 2
        push 1
        pop rdi
        mov r11d, ecx
        jmp objtool_LBB19_32
objtool_LBB19_31:
        mov edi, r13d
        xor eax, eax
        mov qword[rbp - 128], rax
objtool_LBB19_32:
        xor r12d, r12d
objtool_LBB19_33:
        mov edx, edi
        mov eax, r11d
        cmp r12, rdx
        jae objtool_LBB19_38
        lea r14d, [r11 + 2]
        cmp r14d, dword[rbp - 56]
        ja objtool_LBB19_11
        inc r11d
        mov r13, qword[rbp - 88]
        mov dword[rbp - 64], edi
        movzx edi, byte[r13 + rax]
        mov rbx, r11
        mov qword[rbp - 48], r10
        call ihex_digit
        mov r15d, eax
        movzx edi, byte[r13 + rbx]
        call ihex_digit
        mov edi, dword[rbp - 64]
        mov r10, qword[rbp - 48]
        test r15d, r15d
        js objtool_LBB19_11
        test eax, eax
        js objtool_LBB19_11
        shl r15d, 4
        or eax, r15d
        mov byte[rbp + r12 - 544], al
        test r12, r12
        movzx ecx, byte[rbp - 544]
        mov edx, ecx
        mov esi, 0
        cmovne edx, esi
        add edi, edx
        movzx eax, al
        add r10d, eax
        inc r12
        mov r11d, r14d
        jmp objtool_LBB19_33
objtool_LBB19_38:
        movzx edx, r10b
        cmp edx, dword[rbp - 120]
        jne objtool_LBB19_11
        cmp r11d, dword[rbp - 56]
        jae objtool_LBB19_42
        mov rdx, qword[rbp - 88]
        movzx eax, byte[rdx + rax]
        cmp eax, 13
        je objtool_LBB19_42
        cmp eax, 10
        jne objtool_LBB19_11
objtool_LBB19_42:
        movzx r12d, cl
        cmp dword[rbp - 96], 5
        jne objtool_LBB19_47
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
        cmp ecx, r12d
        jae objtool_LBB19_11
        mov esi, ecx
        xor eax, eax
        xor r15d, r15d
objtool_LBB19_45:
        cmp rsi, rax
        je objtool_LBB19_52
        shl r15, 8
        movzx edx, byte[rbp + rax - 543]
        or r15, rdx
        inc rax
        jmp objtool_LBB19_45
objtool_LBB19_47:
        movzx eax, word[rbp - 543]
        rol ax, 8
        movzx edx, ax
        mov al, byte[rbp - 541]
        test al, al
        je objtool_LBB19_57
        test edx, edx
        jne objtool_LBB19_11
        cmp al, 1
        jne objtool_LBB19_63
        test cl, cl
        jne objtool_LBB19_63
        push 1
        pop rax
        jmp objtool_LBB19_95
objtool_LBB19_52:
        mov rdx, qword[rbp - 128]
        test edx, edx
        je objtool_LBB19_59
        mov eax, ecx
        not eax
        add r12d, eax
        lea eax, [rdx - 5]
        cmp eax, 1
        ja objtool_LBB19_66
        test r12d, r12d
        jne objtool_LBB19_11
        cmp dword[rbp - 104], 0
        jne objtool_LBB19_11
        xor eax, eax
        mov ecx, dword[rbp - 144]
        push 1
        pop rdx
        mov dword[rbp - 104], edx
        cmp r15, rcx
        je objtool_LBB19_95
        jmp objtool_LBB19_11
objtool_LBB19_57:
        lea eax, [rdx + r12]
        cmp eax, 65536
        ja objtool_LBB19_11
        mov rax, qword[rbp - 176]
        mov rcx, qword[rbp - 216]
        add rax, rcx
        mov r15d, edx
        add r15, rax
        lea rax, [r12 + r15]
        lea rsi, [rbp - 540]
        mov rcx, 4294967296
        cmp rax, rcx
        jbe objtool_LBB19_75
        jmp objtool_LBB19_11
objtool_LBB19_59:
        cmp dword[rbp - 200], 0
        jne objtool_LBB19_11
        cmp dword[rbp - 144], 0
        jne objtool_LBB19_11
        cmp dword[rbp - 104], 0
        jne objtool_LBB19_11
        xor eax, eax
        push 1
        pop rcx
        mov dword[rbp - 200], ecx
        mov dword[rbp - 144], 0
        mov dword[rbp - 104], 0
        test r15, r15
        je objtool_LBB19_95
        jmp objtool_LBB19_11
objtool_LBB19_63:
        lea edx, [rax - 2]
        test dl, -3
        jne objtool_LBB19_68
        cmp cl, 2
        jne objtool_LBB19_68
        movzx ecx, word[rbp - 540]
        rol cx, 8
        movzx ecx, cx
        mov edx, ecx
        shl edx, 4
        shl ecx, 16
        cmp al, 2
        mov rax, qword[rbp - 176]
        cmovne rax, rcx
        mov qword[rbp - 176], rax
        mov rax, qword[rbp - 216]
        cmove rax, rdx
        mov qword[rbp - 216], rax
        jmp objtool_LBB19_94
objtool_LBB19_66:
        cmp edx, 7
        jb objtool_LBB19_72
        push 1
        pop rax
        mov qword[rbp - 232], r15
        test r12d, r12d
        je objtool_LBB19_95
        jmp objtool_LBB19_11
objtool_LBB19_68:
        lea edx, [rax - 3]
        test dl, -3
        jne objtool_LBB19_11
        cmp cl, 4
        jne objtool_LBB19_11
        cmp dword[rbp - 240], 0
        jne objtool_LBB19_11
        movzx ecx, word[rbp - 540]
        rol cx, 8
        cmp al, 3
        movzx eax, cx
        push 4
        pop rcx
        push 16
        pop rdx
        cmovne ecx, edx
        shl rax, cl
        movzx ecx, word[rbp - 538]
        rol cx, 8
        movzx ecx, cx
        add rcx, rax
        mov qword[rbp - 232], rcx
        xor eax, eax
        push 1
        pop rcx
        mov dword[rbp - 240], ecx
        jmp objtool_LBB19_95
objtool_LBB19_72:
        cmp dword[rbp - 104], 0
        jne objtool_LBB19_11
        mov eax, r12d
        add rax, r15
        shl ecx, 3
        push 1
        pop rdx
        shl rdx, cl
        cmp rax, rdx
        ja objtool_LBB19_11
        lea rax, [rbp - 543]
        add rsi, rax
        inc dword[rbp - 144]
        mov dword[rbp - 104], 0
objtool_LBB19_75:
        test r12d, r12d
        je objtool_LBB19_11
        mov rax, qword[section_adjust]
        cmp byte[rbp - 224], 45
        jne objtool_LBB19_78
        sub r15, rax
        jae objtool_LBB19_79
        jmp objtool_LBB19_11
objtool_LBB19_78:
        add r15, rax
        jb objtool_LBB19_11
objtool_LBB19_79:
        mov edx, r12d
        mov rax, 4294967296
        sub rax, rdx
        cmp r15, rax
        ja objtool_LBB19_11
        cmp dword[hex_output], 0
        mov r14, r11
        je objtool_LBB19_85
        mov rax, qword[rbp - 208]
        lea ebx, [r12 + rax]
        mov eax, dword[rbp - 56]
        shr eax, 1
        cmp ebx, eax
        ja objtool_LBB19_11
        mov r13d, dword[rbp - 208]
        add r13, qword[rbp - 248]
        mov rdi, r13
        call memcpy
        mov r11, r14
        mov eax, dword[input_size]
        mov dword[rbp - 56], eax
        cmp dword[rbp - 192], 0
        je objtool_LBB19_91
        mov rdi, qword[rbp - 192]
        lea eax, [rdi - 1]
        shl rax, 4
        mov rsi, qword[rbp - 72]
        mov edx, dword[rsi + rax]
        mov ecx, dword[rsi + rax + 4]
        add rdx, rcx
        cmp rdx, r15
        jne objtool_LBB19_90
        add rax, rsi
        add rax, 4
        add ecx, r12d
        mov dword[rax], ecx
        jmp objtool_LBB19_92
objtool_LBB19_85:
        cmp dword[rbp - 152], 0
        je objtool_LBB19_93
        sub r15d, dword[rbp - 168]
        mov rax, qword[result_bytes]
        xor edi, edi
objtool_LBB19_87:
        cmp rdx, rdi
        je objtool_LBB19_94
        lea r8, [r15 + rdi]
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
        jb objtool_LBB19_11
        mov r11, r14
        or r9b, r10b
        mov r10, qword[rbp - 72]
        mov byte[r10 + rcx], r9b
        mov cl, byte[rsi + rdi]
        mov r8d, r8d
        mov byte[rax + r8], cl
        inc rdi
        jmp objtool_LBB19_87
objtool_LBB19_90:
        cmp edi, 4194303
        ja objtool_LBB19_11
objtool_LBB19_91:
        mov rcx, qword[rbp - 192]
        mov eax, ecx
        inc ecx
        mov qword[rbp - 192], rcx
        shl rax, 4
        mov rcx, qword[rbp - 72]
        mov dword[rcx + rax], r15d
        mov dword[rcx + rax + 4], r12d
        mov qword[rcx + rax + 8], r13
objtool_LBB19_92:
        xor eax, eax
        mov ecx, ebx
        mov qword[rbp - 208], rcx
        jmp objtool_LBB19_95
objtool_LBB19_93:
        mov rax, qword[rbp - 168]
        cmp rax, r15
        cmovae rax, r15
        mov qword[rbp - 168], rax
        add rdx, r15
        mov rax, qword[rbp - 160]
        cmp rax, rdx
        cmovbe rax, rdx
        mov qword[rbp - 160], rax
objtool_LBB19_94:
        xor eax, eax
objtool_LBB19_95:
        mov rbx, qword[rbp - 72]
        mov edi, dword[rbp - 96]
        mov r9d, dword[rbp - 112]
        push 5
        pop r13
        jmp objtool_LBB19_21
objtool_LBB19_96:
        test eax, eax
        je objtool_LBB19_11
        cmp dword[hex_output], 0
        jne objtool_LBB19_177
        mov edx, dword[rbp - 152]
        test edx, edx
        je objtool_LBB19_100
objtool_LBB19_99:
        inc edx
        jmp objtool_LBB19_19
objtool_LBB19_100:
        mov rdx, qword[rbp - 160]
        test rdx, rdx
        mov rax, qword[rbp - 168]
        cmove rax, rdx
        mov qword[rbp - 168], rax
        mov rax, qword[pad_to]
        cmp rax, rdx
        cmova rdx, rax
        mov rax, 4294967296
        mov rcx, rdx
        mov qword[rbp - 160], rdx
        cmp rdx, rax
        ja objtool_LBB19_11
        mov rax, qword[rbp - 160]
        sub rax, qword[rbp - 168]
        cmp rax, 67108864
        ja objtool_LBB19_11
        mov dword[used], eax
        mov rcx, qword[result_bytes]
        mov dl, byte[gap_byte]
        xor esi, esi
objtool_LBB19_103:
        cmp rax, rsi
        je objtool_LBB19_105
        mov byte[rcx + rsi], dl
        inc rsi
        jmp objtool_LBB19_103
objtool_LBB19_105:
        add rax, 7
        shr rax, 3
        xor ecx, ecx
        mov edx, dword[rbp - 152]
objtool_LBB19_106:
        cmp rax, rcx
        je objtool_LBB19_99
        mov byte[rbx + rcx], 0
        inc rcx
        jmp objtool_LBB19_106
objtool_LBB19_108:
        mov rax, qword[source_bytes]
        cmp dword[rax], 1179403647
        sete al
objtool_LBB19_109:
        mov ecx, dword[input_format]
        mov r14, 8589934592
        mov rbx, 12884901888
        push -1
        pop r13
        cmp ecx, 2
        je objtool_LBB19_122
        cmp ecx, 1
        jne objtool_LBB19_121
        xor eax, eax
        lea rcx, [hdr]
objtool_LBB19_112:
        cmp rax, 64
        je objtool_LBB19_114
        mov byte[rax + rcx], 0
        inc rax
        jmp objtool_LBB19_112
objtool_LBB19_114:
        lea rdi, [hdr]
        lea rsi, [objtool_L_str_197]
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
        je objtool_LBB19_150
        mov qword[rbp - 88], r13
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
        mov qword[rbp - 56], rdx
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
        lea rcx, [objtool_L_str_198]
        mov qword[rax + 8], rcx
        lea rcx, [objtool_L_str_199]
        mov qword[rax + 16], rcx
        lea rcx, [objtool_L_str_200]
        mov qword[rax + 24], rcx
        lea rcx, [objtool_L_str_201]
        mov qword[rax + 32], rcx
        mov rax, qword[source_bytes]
        mov rcx, qword[payload]
        mov qword[rcx + 8], rax
        lea rax, [resource_sym]
        mov qword[rcx + 16], rax
        lea rax, [objtool_L_str_202]
        mov qword[resource_name], rax
        xor r13d, r13d
        push 95
        pop r14
objtool_LBB19_116:
        cmp r13, 3
        je objtool_LBB19_356
        imul rbx, r13, 4120
        lea r15, [resource_keys]
        lea rdi, [r15 + rbx]
        mov qword[rbp - 64], rdi
        lea rsi, [objtool_L_str_203]
        push 8
        pop rdx
        call memcpy
        add r15, rbx
        add r15, 8
        mov rax, qword[rbp - 48]
objtool_LBB19_118:
        mov cl, byte[rax]
        test cl, cl
        je objtool_LBB19_120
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
        jmp objtool_LBB19_118
objtool_LBB19_120:
        cmp r13, 1
        lea rbx, [objtool_L_str_206]
        lea rax, [objtool_L_str_205]
        cmove rbx, rax
        test r13, r13
        lea rax, [objtool_L_str_204]
        cmove rbx, rax
        mov r12, qword[rbp - 56]
        cmove r12, r13
        mov rdi, rbx
        call length
        lea edx, [rax + 1]
        mov rdi, r15
        mov rsi, rbx
        call memcpy
        lea rax, [r13 + 1]
        lea rcx, [resource_name]
        mov rdx, qword[rbp - 64]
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
        jmp objtool_LBB19_116
objtool_LBB19_121:
        test ecx, ecx
        sete cl
        and cl, al
        cmp cl, 1
        jne objtool_LBB19_139
objtool_LBB19_122:
        lea rax, [objtool_L_str_178]
        mov qword[rbp - 80], rax
        cmp r12d, 64
        jb objtool_LBB19_13
        mov r14, qword[source_bytes]
        lea r15, [hdr]
        push 64
        pop rdx
        mov rdi, r15
        mov rsi, r14
        call memcpy
        lea rsi, [objtool_L_str_197]
        mov rdi, r15
        call starts
        test eax, eax
        je objtool_LBB19_13
        cmp word[hdr+18], 62
        jne objtool_LBB19_13
        cmp dword[hdr+20], 1
        jne objtool_LBB19_13
        cmp word[hdr+52], 64
        jne objtool_LBB19_13
        cmp word[hdr+58], 64
        jne objtool_LBB19_13
        movzx ebx, word[hdr+60]
        cmp bx, -257
        ja objtool_LBB19_13
        mov r15, qword[hdr+40]
        cmp r15, 64
        jb objtool_LBB19_13
        mov eax, r15d
        and eax, 7
        jne objtool_LBB19_13
        sub r12, r15
        jb objtool_LBB19_13
        cmp r12, 64
        jb objtool_LBB19_13
        mov qword[rbp - 88], r13
        movzx r13d, word[hdr+16]
        cmp r13w, 1
        je objtool_LBB19_136
        call dump_only
        test eax, eax
        sete al
        cmp dword[output_format], 1
        setne cl
        add r13d, -4
        cmp r13w, -2
        jb objtool_LBB19_13
        and al, cl
        jne objtool_LBB19_13
objtool_LBB19_136:
        add r14, r15
        lea r15, [rbp - 544]
        push 64
        pop rdx
        mov rdi, r15
        mov rsi, r14
        call memcpy
        cmp dword[r15 + 4], 0
        jne objtool_LBB19_13
        movzx eax, bx
        mov dword[sec_count], eax
        mov rcx, qword[rbp - 512]
        test eax, eax
        je objtool_LBB19_172
        test rcx, rcx
        jne objtool_LBB19_13
        jmp objtool_LBB19_174
objtool_LBB19_139:
        mov qword[rbp - 88], r13
        xor r14d, r14d
        mov ebx, 0
        cmp r12d, 64
        jb objtool_LBB19_141
        mov rax, qword[source_bytes]
        cmp word[rax], 23117
        sete bl
objtool_LBB19_141:
        call big_object
        mov r13d, eax
        test bl, bl
        je objtool_LBB19_146
        mov rax, qword[source_bytes]
        mov r14d, dword[rax + 60]
        lea rcx, [objtool_L_str_179]
        mov qword[rbp - 80], rcx
        cmp r12d, r14d
        jb objtool_LBB19_13
        mov rcx, r12
        sub rcx, r14
        cmp rcx, 24
        jb objtool_LBB19_13
        cmp dword[rax + r14], 17744
        jne objtool_LBB19_13
        add r14d, 4
objtool_LBB19_146:
        xor eax, eax
        test r13d, r13d
        setne al
        push 20
        pop rdx
        push 56
        pop rcx
        cmove ecx, edx
        mov dword[coff_header], ecx
        lea eax, [rax + rax + 18]
        mov dword[coff_width], eax
        lea rax, [objtool_L_str_179]
        mov qword[rbp - 80], rax
        cmp r12d, r14d
        jb objtool_LBB19_13
        mov r9d, r14d
        mov rax, r12
        sub rax, r9
        cmp rax, rcx
        jb objtool_LBB19_13
        mov rax, qword[source_bytes]
        lea r15, [rax + r9]
        add rax, r9
        add rax, 6
        test r13d, r13d
        cmove rax, r15
        movzx r14d, word[rax]
        je objtool_LBB19_151
        mov r10d, dword[r15 + 44]
        xor eax, eax
        jmp objtool_LBB19_152
objtool_LBB19_150:
        lea rax, [objtool_L_str_177]
        jmp objtool_LBB19_12
objtool_LBB19_151:
        movzx r10d, word[r15 + 2]
        movzx eax, word[r15 + 16]
objtool_LBB19_152:
        cmp r14w, -31132
        setne dl
        cmp r14w, 332
        setne sil
        test dl, sil
        jne objtool_LBB19_13
        test r10d, r10d
        je objtool_LBB19_13
        test r13d, r13d
        je objtool_LBB19_158
        xor edx, edx
        lea rsi, [coff_read.uuid]
objtool_LBB19_156:
        cmp rdx, 16
        je objtool_LBB19_168
        mov dil, byte[r15 + rdx + 12]
        lea r8, [rdx + 1]
        cmp dil, byte[rdx + rsi]
        mov rdx, r8
        je objtool_LBB19_156
        jmp objtool_LBB19_13
objtool_LBB19_158:
        cmp r10d, 65280
        setb dl
        or dl, bl
        cmp dl, 1
        jne objtool_LBB19_13
objtool_LBB19_159:
        add r9d, ecx
        add r9d, eax
        cmp r12d, r9d
        jb objtool_LBB19_13
        mov ecx, r10d
        imul rcx, rcx, 40
        sub r12, r9
        cmp r12, rcx
        jb objtool_LBB19_13
        test bl, bl
        mov qword[rbp - 48], r10
        je objtool_LBB19_195
        cmp eax, 2
        jb objtool_LBB19_13
        xor ecx, ecx
        cmp r14w, -31132
        sete cl
        movzx edx, word[r15 + 20]
        shl ecx, 8
        add ecx, 267
        cmp ecx, edx
        jne objtool_LBB19_13
        mov qword[rbp - 64], r9
        cmp byte[padding], 0
        je objtool_LBB19_322
objtool_LBB19_165:
        cmp eax, 32
        jb objtool_LBB19_13
        mov eax, dword[r15 + 48]
        mov qword[rbp - 56], rax
        cmp r14w, -31132
        jne objtool_LBB19_326
        mov rcx, qword[rbp - 56]
        shl rcx, 32
        mov eax, dword[r15 + 44]
        or rcx, rax
        mov qword[rbp - 56], rcx
        jmp objtool_LBB19_326
objtool_LBB19_168:
        cmp dword[r15 + 28], 0
        jne objtool_LBB19_13
        cmp dword[r15 + 32], 0
        jne objtool_LBB19_13
        cmp dword[r15 + 36], 0
        jne objtool_LBB19_13
        cmp dword[r15 + 40], 0
        jne objtool_LBB19_13
        jmp objtool_LBB19_159
objtool_LBB19_172:
        lea rax, [rcx - 1048577]
        cmp rax, -983297
        jb objtool_LBB19_13
        mov dword[sec_count], ecx
        mov eax, ecx
objtool_LBB19_174:
        movzx ecx, word[hdr+62]
        mov dword[shstrings], ecx
        cmp ecx, 65535
        je objtool_LBB19_178
        cmp cx, -257
        ja objtool_LBB19_13
        cmp dword[rbp - 504], 0
        je objtool_LBB19_180
        jmp objtool_LBB19_13
objtool_LBB19_177:
        xor eax, eax
        mov qword[rbp - 80], rax
        mov rdi, qword[rbp - 192]
        mov rsi, qword[rbp - 232]
        xor edx, edx
        call firmware_write
        test eax, eax
        jne objtool_LBB19_13
        jmp objtool_LBB19_11
objtool_LBB19_178:
        mov ecx, dword[rbp - 504]
        cmp ecx, 65280
        jb objtool_LBB19_13
        mov dword[shstrings], ecx
objtool_LBB19_180:
        cmp ecx, eax
        jae objtool_LBB19_13
        cmp eax, 2
        jb objtool_LBB19_13
        test ecx, ecx
        je objtool_LBB19_13
        mov eax, eax
        shl rax, 6
        cmp r12, rax
        jb objtool_LBB19_13
        call section_tables
        test eax, eax
        je objtool_LBB19_13
        mov r14, qword[sections]
        mov rbx, qword[source_bytes]
        mov rsi, qword[hdr+40]
        add rsi, rbx
        mov r15d, dword[sec_count]
        mov edx, r15d
        shl edx, 6
        mov rdi, r14
        call memcpy
        mov eax, dword[input_size]
        mov rcx, qword[payload]
        mov qword[rbp - 64], rcx
        add r14, 112
        push 1
        pop rcx
objtool_LBB19_186:
        cmp rcx, r15
        jae objtool_LBB19_242
        cmp dword[r14 - 8], r15d
        jae objtool_LBB19_13
        mov rdx, qword[r14]
        lea rsi, [rdx - 1]
        test rdx, rsi
        jne objtool_LBB19_13
        cmp dword[r14 - 44], 8
        jne objtool_LBB19_191
        xor edx, edx
        jmp objtool_LBB19_194
objtool_LBB19_191:
        mov rdx, qword[r14 - 24]
        mov rsi, rax
        sub rsi, rdx
        jb objtool_LBB19_13
        cmp rsi, qword[r14 - 16]
        jb objtool_LBB19_13
        add rdx, rbx
objtool_LBB19_194:
        mov rsi, qword[rbp - 64]
        mov qword[rsi + 8*rcx], rdx
        inc rcx
        add r14, 64
        jmp objtool_LBB19_186
objtool_LBB19_195:
        mov qword[rbp - 64], r9
        xor eax, eax
        mov qword[rbp - 56], rax
objtool_LBB19_196:
        lea r12d, [r10 + 1]
        mov dword[original_count], r12d
        imul edi, r12d, 101
        call section_workspace
        test eax, eax
        je objtool_LBB19_13
        mov rcx, qword[sections]
        mov eax, r12d
        mov rdx, rax
        shl rdx, 6
        mov qword[rbp - 176], rcx
        add rdx, rcx
        mov qword[names], rdx
        mov qword[rbp - 72], rdx
        lea rcx, [rdx + 8*rax]
        mov qword[payload], rcx
        mov qword[rbp - 216], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_original], rcx
        mov qword[rbp - 200], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_index], rcx
        lea rdx, [rcx + 4*rax]
        mov qword[rbp - 152], rdx
        mov qword[coff_names], rdx
        shl rax, 2
        xor edx, edx
        mov r8, qword[rbp - 64]
        mov r9, qword[rbp - 48]
objtool_LBB19_198:
        cmp rax, rdx
        je objtool_LBB19_200
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB19_198
objtool_LBB19_200:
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
        jne objtool_LBB19_203
        mov eax, dword[r15 + 36]
        test rax, rax
        je objtool_LBB19_203
        add rax, qword[rbp - 56]
        mov qword[hdr+24], rax
        jb objtool_LBB19_13
objtool_LBB19_203:
        lea rax, [r15 + 48]
        add r15, 8
        test r13d, r13d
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
        mov qword[rbp - 264], rdi
        cmp rdi, 4
        setae dil
        and dil, al
        mov byte[rbp - 224], dil
        mov qword[rbp - 192], rcx
        add rsi, rcx
        mov qword[rbp - 160], rsi
        cmp qword[alloc_prefix], 0
        setne al
        cmp dword[output_format], 1
        setne cl
        and cl, al
        mov byte[rbp - 168], cl
        mov rcx, 4294967296
        dec rcx
        cmp r14w, -31132
        push -1
        pop rax
        cmove rcx, rax
        sub rcx, qword[rbp - 56]
        mov qword[rbp - 240], rcx
        push 1
        pop r10
        xor r15d, r15d
        mov qword[rbp - 64], r8
        mov qword[rbp - 208], rdx
objtool_LBB19_204:
        cmp r10d, r9d
        ja objtool_LBB19_329
        imul r13d, r10d, 40
        add r13d, -40
        mov r9d, dword[r8 + r13 + 16]
        mov ecx, dword[r8 + r13 + 20]
        mov edi, dword[r8 + r13 + 36]
        test rcx, rcx
        je objtool_LBB19_210
        cmp edx, ecx
        jb objtool_LBB19_13
        mov rax, rdx
        sub rax, rcx
        cmp rax, r9
        jb objtool_LBB19_13
        test r9d, r9d
        je objtool_LBB19_210
        cmp ecx, dword[rbp - 248]
        jb objtool_LBB19_13
objtool_LBB19_210:
        test r9d, r9d
        je objtool_LBB19_213
        test ecx, ecx
        jne objtool_LBB19_213
        mov eax, edi
        and eax, 128
        je objtool_LBB19_13
objtool_LBB19_213:
        add r13, r8
        test bl, bl
        mov qword[rbp - 96], r15
        mov qword[rbp - 144], rcx
        mov dword[rbp - 128], edi
        je objtool_LBB19_215
        mov eax, dword[r13 + 8]
        cmp eax, r9d
        mov ecx, r9d
        cmovb ecx, eax
        test eax, eax
        cmove ecx, r9d
        mov eax, ecx
        mov qword[rbp - 104], rax
        jmp objtool_LBB19_216
objtool_LBB19_215:
        mov qword[rbp - 104], r9
objtool_LBB19_216:
        mov dword[rbp - 112], r10d
        mov r15d, r10d
        lea rax, [r15 + 8*r15]
        mov qword[rbp - 120], rax
        mov r12, qword[rbp - 152]
        lea r14, [r12 + rax]
        mov rdi, r14
        mov rsi, r13
        push 8
        pop rdx
        call memcpy
        mov r10, r15
        mov rax, qword[rbp - 120]
        mov byte[r12 + rax + 8], 0
        mov rax, qword[rbp - 72]
        mov qword[rax + 8*r15], r14
        mov qword[rbp - 120], r13
        cmp byte[r13], 47
        push 1
        pop rdx
        mov r8, qword[rbp - 64]
        mov r15, qword[rbp - 96]
        mov r12d, dword[rbp - 128]
        jne objtool_LBB19_228
        mov ecx, r15d
        add rcx, r8
        xor eax, eax
        mov r9, qword[rbp - 160]
objtool_LBB19_218:
        cmp rdx, 8
        je objtool_LBB19_222
        movzx esi, byte[rcx + rdx]
        test esi, esi
        je objtool_LBB19_222
        lea edi, [rsi - 58]
        cmp dil, -10
        jb objtool_LBB19_13
        imul eax, eax, 10
        add eax, esi
        add eax, -48
        inc rdx
        jmp objtool_LBB19_218
objtool_LBB19_222:
        cmp byte[rbp - 224], 0
        je objtool_LBB19_13
        cmp eax, 4
        jb objtool_LBB19_13
        mov ecx, dword[r9]
        cmp eax, ecx
        jae objtool_LBB19_13
        cmp qword[rbp - 264], rcx
        jb objtool_LBB19_13
        cmp byte[r9 + rcx - 1], 0
        jne objtool_LBB19_13
        mov r14d, eax
        add r14, r9
        mov rax, qword[rbp - 72]
        mov qword[rax + 8*r10], r14
objtool_LBB19_228:
        mov rax, qword[rbp - 200]
        mov qword[rax + 8*r10], r14
        test r12b, 96
        setne r14b
        test r12w, 2560
        sete al
        cmp byte[rbp - 168], 0
        je objtool_LBB19_236
        mov rax, qword[rbp - 72]
        mov qword[rbp - 232], r10
        mov r13, qword[rax + 8*r10]
        mov rdi, r13
        lea rsi, [objtool_L_str_211]
        call starts
        mov r14b, 1
        mov cl, 1
        test eax, eax
        jne objtool_LBB19_234
        mov rdi, r13
        lea rsi, [objtool_L_str_210]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB19_234
        mov rdi, r13
        lea rsi, [objtool_L_str_212]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB19_234
        mov rdi, r13
        lea rsi, [objtool_L_str_213]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB19_234
        mov rdi, r13
        lea rsi, [objtool_L_str_214]
        call starts
        test eax, eax
        setne cl
objtool_LBB19_234:
        test r12b, -96
        mov r8, qword[rbp - 64]
        mov r10, qword[rbp - 232]
        jne objtool_LBB19_237
        mov eax, r12d
        shr al, 6
        xor cl, 1
        and cl, al
        mov r14d, ecx
        jmp objtool_LBB19_237
objtool_LBB19_236:
        and r14b, al
objtool_LBB19_237:
        mov rax, qword[rbp - 120]
        mov edx, dword[rax + 12]
        mov eax, dword[rbp - 104]
        cmp qword[rbp - 56], 0
        mov r9, qword[rbp - 48]
        je objtool_LBB19_241
        test edx, edx
        je objtool_LBB19_241
        mov rcx, qword[rbp - 240]
        sub rcx, rdx
        setae sil
        cmp rcx, rax
        setae dil
        and dil, sil
        mov ecx, 0
        cmovne rcx, qword[rbp - 56]
        cmp dil, 1
        jne objtool_LBB19_13
        add rdx, rcx
objtool_LBB19_241:
        shr r12d, 20
        and r12d, 15
        mov ecx, r12d
        push 1
        pop rdi
        sub ecx, edi
        mov esi, edi
        shl esi, cl
        cmp r12d, edi
        cmovb esi, edi
        mov rcx, r10
        shl rcx, 6
        mov r11, qword[rbp - 144]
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
        mov rax, qword[rbp - 216]
        mov qword[rax + 8*r12], r11
        mov r10d, dword[rbp - 112]
        inc r10d
        add r15d, 40
        mov rdx, qword[rbp - 208]
        jmp objtool_LBB19_204
objtool_LBB19_242:
        mov edi, dword[shstrings]
        call strings
        test eax, eax
        je objtool_LBB19_13
        and dword[debug_used], 0
        push 1
        pop rax
        xor ecx, ecx
        mov qword[rbp - 120], rcx
objtool_LBB19_244:
        cmp eax, r15d
        jae objtool_LBB19_330
        mov rdx, qword[sections]
        mov dword[rbp - 96], eax
        mov eax, eax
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
        jbe objtool_LBB19_13
        mov rcx, qword[rbp - 64]
        add r13, qword[rcx + 8*rax]
        mov rax, qword[names]
        mov r15, qword[rbp - 72]
        mov qword[rax + 8*r15], r13
        cmp word[hdr+16], 1
        jne objtool_LBB19_321
        mov rdi, r13
        lea rsi, [objtool_L_str_210]
        call starts
        mov rsi, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        lea rdx, [rsi + rcx]
        add rdx, 32
        mov qword[rbp - 104], rdx
        mov rbx, qword[rdx]
        mov r14, qword[prior_size]
        mov qword[r14 + 8*r15], rbx
        mov dword[rbp - 128], eax
        test eax, eax
        je objtool_LBB19_258
objtool_LBB19_248:
        cmp dword[rsi + rcx + 4], 1
        jne objtool_LBB19_327
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 8]
        test al, 2
        jne objtool_LBB19_327
        cmp dword[rbp - 128], 0
        push 12
        pop rcx
        mov r12d, ecx
        push 24
        pop rcx
        cmove r12d, ecx
        lea ecx, [r12 + 6]
        cmp rbx, rcx
        jb objtool_LBB19_327
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 72]
        mov rbx, qword[rcx + 8*rdx]
        cmp dword[rbp - 128], 0
        je objtool_LBB19_260
        bt eax, 11
        jb objtool_LBB19_327
        cmp dword[rbx], 1112099930
        jne objtool_LBB19_327
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + rcx + 48]
        mov qword[rbp - 112], rax
        xor eax, eax
        xor r15d, r15d
objtool_LBB19_255:
        cmp rax, 8
        je objtool_LBB19_257
        shl r15, 8
        movzx ecx, byte[rbx + rax + 4]
        or r15, rcx
        inc rax
        jmp objtool_LBB19_255
objtool_LBB19_257:
        cmp byte[decompress], 0
        mov rax, qword[rbp - 72]
        mov qword[r14 + 8*rax], r15
        jne objtool_LBB19_265
        jmp objtool_LBB19_279
objtool_LBB19_258:
        test byte[rsi + rcx + 9], 8
        je objtool_LBB19_279
        mov rdi, r13
        lea rsi, [objtool_L_str_211]
        call starts
        test eax, eax
        mov rsi, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        jne objtool_LBB19_248
        jmp objtool_LBB19_279
objtool_LBB19_260:
        cmp dword[rbx + 4], 0
        jne objtool_LBB19_327
        mov al, byte[decompress]
        cmp al, 1
        jne objtool_LBB19_263
        cmp dword[rbx], 1
        jne objtool_LBB19_327
objtool_LBB19_263:
        mov rdx, qword[rbx + 16]
        lea rcx, [rdx - 1]
        mov qword[rbp - 112], rdx
        test rdx, rcx
        jne objtool_LBB19_327
        mov r15, qword[rbx + 8]
        mov rcx, qword[rbp - 72]
        mov qword[r14 + 8*rcx], r15
        test al, al
        je objtool_LBB19_279
objtool_LBB19_265:
        mov r14, qword[debug_space]
        test r14, r14
        jne objtool_LBB19_268
        mov edi, 67108864
        call workspace
        mov qword[debug_space], rax
        test rax, rax
        je objtool_LBB19_327
        mov r14, rax
        mov eax, dword[debug_used]
        mov qword[rbp - 120], rax
objtool_LBB19_268:
        mov eax, 67108864
        sub eax, dword[rbp - 120]
        cmp r15, rax
        ja objtool_LBB19_327
        mov eax, r12d
        add rax, rbx
        mov qword[zlib_pos], rax
        mov rax, qword[rbp - 104]
        add rbx, qword[rax]
        mov qword[zlib_end], rbx
        call inflate_start
        test eax, eax
        jne objtool_LBB19_327
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        lea rbx, [rax + rcx]
        add rbx, 8
        mov eax, dword[rbp - 120]
        add r14, rax
        xor r12d, r12d
objtool_LBB19_271:
        call inflate_next
        cmp r15, r12
        je objtool_LBB19_274
        test eax, eax
        js objtool_LBB19_327
        mov byte[r14 + r12], al
        inc r12
        jmp objtool_LBB19_271
objtool_LBB19_274:
        cmp eax, -2
        jne objtool_LBB19_327
        mov rax, qword[zlib_pos]
        cmp rax, qword[zlib_end]
        jne objtool_LBB19_327
        mov rax, qword[payload]
        mov qword[rbp - 64], rax
        mov rcx, qword[rbp - 72]
        mov qword[rax + 8*rcx], r14
        mov eax, dword[debug_used]
        add eax, r15d
        mov qword[rbp - 120], rax
        mov dword[debug_used], eax
        mov rax, qword[rbp - 104]
        mov qword[rax], r15
        and byte[rbx + 1], -9
        mov rax, qword[rbp - 112]
        mov qword[rbx + 40], rax
        cmp dword[rbp - 128], 0
        je objtool_LBB19_279
        mov rdi, r13
        call length
        mov r14d, eax
        mov eax, 67108864
        sub eax, dword[rbp - 120]
        cmp r14d, eax
        ja objtool_LBB19_327
        mov rax, qword[debug_space]
        mov r15, qword[rbp - 120]
        mov ecx, r15d
        lea rbx, [rax + rcx]
        lea rdi, [rax + rcx]
        inc rdi
        mov byte[rdi - 1], 46
        add r13, 2
        lea edx, [r14 - 1]
        mov rsi, r13
        call memcpy
        mov rax, qword[names]
        mov rcx, qword[rbp - 72]
        mov qword[rax + 8*rcx], rbx
        add r14d, r15d
        mov dword[debug_used], r14d
        mov qword[rbp - 120], r14
objtool_LBB19_279:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov ecx, dword[rax + rcx + 4]
        cmp ecx, 18
        jne objtool_LBB19_286
        cmp dword[shndx], 0
        jne objtool_LBB19_13
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp qword[rax + rcx + 8], 0
        jne objtool_LBB19_13
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 44], 0
        jne objtool_LBB19_13
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp qword[rax + rcx + 56], 4
        jne objtool_LBB19_13
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        test byte[rax + rcx + 24], 3
        jne objtool_LBB19_13
        mov eax, dword[rbp - 96]
        mov dword[shndx], eax
        jmp objtool_LBB19_321
objtool_LBB19_286:
        cmp ecx, 2
        je objtool_LBB19_288
        cmp dword[output_format], 1
        je objtool_LBB19_321
objtool_LBB19_288:
        mov rax, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rbx, qword[rax + rdx + 8]
        test bl, 16
        je objtool_LBB19_291
        mov rax, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rsi, qword[rax + rdx + 56]
        test rsi, rsi
        je objtool_LBB19_13
        mov rax, qword[prior_size]
        mov rdx, qword[rbp - 72]
        mov rax, qword[rax + 8*rdx]
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB19_13
objtool_LBB19_291:
        cmp ecx, 17
        ja objtool_LBB19_302
        mov eax, 131464
        bt eax, ecx
        jb objtool_LBB19_321
        mov eax, 114688
        bt eax, ecx
        jae objtool_LBB19_296
        mov rax, qword[rbp - 104]
        test byte[rax], 7
        jne objtool_LBB19_13
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        test qword[rax + rcx + 56], -9
        je objtool_LBB19_321
        jmp objtool_LBB19_13
objtool_LBB19_296:
        cmp ecx, 4
        jne objtool_LBB19_302
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov eax, dword[rax + rcx + 44]
        test eax, eax
        je objtool_LBB19_13
        cmp eax, dword[sec_count]
        jae objtool_LBB19_13
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp qword[rax + rcx + 56], 24
        jne objtool_LBB19_13
        mov rax, qword[rbp - 104]
        mov rax, qword[rax]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB19_13
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        test byte[rax + rcx + 24], 7
        je objtool_LBB19_321
        jmp objtool_LBB19_13
objtool_LBB19_302:
        cmp ecx, 1
        je objtool_LBB19_321
        cmp ecx, 1879048193
        je objtool_LBB19_314
        cmp ecx, 1879002115
        je objtool_LBB19_318
        cmp ecx, 2
        jne objtool_LBB19_13
        cmp dword[symtab], 0
        jne objtool_LBB19_13
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov r14d, dword[rax + rcx + 40]
        mov edi, r14d
        call strings
        test eax, eax
        je objtool_LBB19_13
        mov rax, qword[rbp - 104]
        mov rax, qword[rax]
        test rax, rax
        je objtool_LBB19_13
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB19_13
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        cmp qword[rcx + rdx + 56], 24
        jne objtool_LBB19_13
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rcx + rdx + 44]
        cmp rax, rcx
        jb objtool_LBB19_13
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        test byte[rcx + rdx + 24], 7
        jne objtool_LBB19_13
        mov ecx, dword[rbp - 96]
        mov dword[symtab], ecx
        mov dword[symcount], eax
        mov dword[strtab], r14d
        jmp objtool_LBB19_321
objtool_LBB19_314:
        mov rax, qword[names]
        mov rcx, qword[rbp - 72]
        mov rdi, qword[rax + 8*rcx]
        lea rsi, [objtool_L_str_208]
        call ends
        test eax, eax
        je objtool_LBB19_13
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 40], 0
        jne objtool_LBB19_13
        test bl, 5
        jne objtool_LBB19_13
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 44], 0
        je objtool_LBB19_321
        jmp objtool_LBB19_13
objtool_LBB19_318:
        mov rax, qword[names]
        mov rcx, qword[rbp - 72]
        mov rdi, qword[rax + 8*rcx]
        lea rsi, [objtool_L_str_209]
        call ends
        test eax, eax
        je objtool_LBB19_13
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp dword[rax + rcx + 44], 0
        jne objtool_LBB19_13
        and ebx, 7
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        or rbx, qword[rax + rcx + 56]
        jne objtool_LBB19_13
objtool_LBB19_321:
        mov eax, dword[rbp - 96]
        inc eax
        mov r15d, dword[sec_count]
        jmp objtool_LBB19_244
objtool_LBB19_322:
        cmp dword[address_count], 0
        jne objtool_LBB19_165
        cmp byte[section_adjust+8], 0
        jne objtool_LBB19_165
        cmp dword[hex_output], 0
        jne objtool_LBB19_165
        xor eax, eax
        mov qword[rbp - 56], rax
objtool_LBB19_326:
        mov r10, qword[rbp - 48]
        jmp objtool_LBB19_196
objtool_LBB19_327:
        lea rax, [objtool_L_str_207]
        jmp objtool_LBB19_328
objtool_LBB19_329:
        mov cl, 1
        cmp byte[elf_rules], 0
        jne objtool_LBB19_358
        jmp objtool_LBB19_360
objtool_LBB19_330:
        cmp word[hdr+16], 1
        jne objtool_LBB19_356
        cmp word[hdr+56], 0
        jne objtool_LBB19_13
        cmp qword[hdr+32], 0
        jne objtool_LBB19_13
        mov eax, dword[shndx]
        mov ecx, dword[symtab]
        mov qword[rbp - 48], rcx
        test rax, rax
        je objtool_LBB19_337
        cmp qword[rbp - 48], 0
        je objtool_LBB19_13
        mov rdi, qword[sections]
        mov rsi, rax
        shl rsi, 6
        mov rcx, qword[rbp - 48]
        cmp dword[rdi + rsi + 40], ecx
        jne objtool_LBB19_13
        mov ecx, dword[symcount]
        mov r8, rcx
        shl r8, 2
        mov rdx, rax
        cmp qword[rdi + rsi + 32], r8
        jne objtool_LBB19_13
        jmp objtool_LBB19_339
objtool_LBB19_337:
        cmp qword[rbp - 48], 0
        je objtool_LBB19_354
        mov ecx, dword[symcount]
        mov rdi, qword[sections]
        xor edx, edx
objtool_LBB19_339:
        mov rsi, qword[rbp - 64]
        mov r8, qword[rbp - 48]
        mov rsi, qword[rsi + 8*r8]
        mov r8d, dword[strtab]
        shl r8, 6
        add rdi, r8
        add rdi, 32
        xor r8d, r8d
        xor r9d, r9d
objtool_LBB19_340:
        xor r13d, r13d
        cmp ecx, r9d
        je objtool_LBB19_355
        test rax, rax
        je objtool_LBB19_343
        mov r10, qword[rbp - 64]
        mov r10, qword[r10 + 8*rdx]
        mov r11d, r8d
        mov r13d, dword[r10 + r11]
objtool_LBB19_343:
        mov r10d, r9d
        imul r10, r10, 24
        lea r11, [rsi + r10]
        mov r11d, dword[r11]
        cmp qword[rdi], r11
        jbe objtool_LBB19_13
        movzx r10d, word[rsi + r10 + 6]
        test r9d, r9d
        jne objtool_LBB19_346
        test r10w, r10w
        jne objtool_LBB19_13
objtool_LBB19_346:
        cmp r10d, 65535
        je objtool_LBB19_351
        test r13d, r13d
        jne objtool_LBB19_13
        lea r11d, [r10 + 13]
        cmp r11w, -3
        ja objtool_LBB19_353
        cmp r10w, -257
        ja objtool_LBB19_13
        cmp r15d, r10d
        ja objtool_LBB19_353
        jmp objtool_LBB19_13
objtool_LBB19_351:
        cmp r13d, 65280
        jb objtool_LBB19_13
        cmp r13d, r15d
        jae objtool_LBB19_13
objtool_LBB19_353:
        inc r9d
        add r8d, 4
        jmp objtool_LBB19_340
objtool_LBB19_354:
        mov r13b, 1
objtool_LBB19_355:
        cmp dword[output_format], 1
        jne objtool_LBB19_830
objtool_LBB19_356:
        cmp byte[elf_rules], 0
        je objtool_LBB19_359
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        jne objtool_LBB19_359
objtool_LBB19_358:
        lea rax, [objtool_L_str_180]
        jmp objtool_LBB19_12
objtool_LBB19_359:
        xor ecx, ecx
objtool_LBB19_360:
        mov eax, dword[dwo]
        mov dword[rbp - 48], eax
        test eax, eax
        je objtool_LBB19_364
        cmp dword[input_format], 1
        sete al
        or al, cl
        lea rax, [objtool_L_str_181]
        mov qword[rbp - 80], rax
        jne objtool_LBB19_13
        mov eax, dword[output_format]
        cmp eax, 1
        je objtool_LBB19_13
        cmp eax, 3
        je objtool_LBB19_13
objtool_LBB19_364:
        cmp byte[debug_only], 1
        jne objtool_LBB19_367
        lea rax, [objtool_L_str_182]
        mov qword[rbp - 80], rax
        test cl, cl
        jne objtool_LBB19_13
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        je objtool_LBB19_13
        jmp objtool_LBB19_370
objtool_LBB19_367:
        test byte[decompress], cl
        je objtool_LBB19_369
        lea rax, [objtool_L_str_183]
        jmp objtool_LBB19_12
objtool_LBB19_369:
        test cl, cl
        jne objtool_LBB19_371
objtool_LBB19_370:
        mov eax, dword[sec_count]
        mov dword[original_count], eax
objtool_LBB19_371:
        mov dword[rbp - 96], ecx
        mov al, byte[only]
        mov byte[rbp - 128], al
        cmp al, 1
        jne objtool_LBB19_377
        mov ebx, dword[original_count]
        mov r12, qword[names]
        push 1
        pop r13
        push 1
        pop r14
        lea rax, [objtool_L_str_184]
        mov qword[rbp - 80], rax
objtool_LBB19_373:
        cmp r13, rbx
        jae objtool_LBB19_377
        mov r15, qword[r12 + 8*r13]
        xor edi, edi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB19_376
        mov edi, r14d
        mov rsi, r15
        call find_rule
        test rax, rax
        jne objtool_LBB19_13
objtool_LBB19_376:
        inc r13
        jmp objtool_LBB19_373
objtool_LBB19_377:
        mov al, byte[editing]
        test al, al
        jne objtool_LBB19_383
        cmp dword[dumps], 0
        jne objtool_LBB19_383
objtool_LBB19_379:
        call dump_only
        test eax, eax
        je objtool_LBB19_416
        cmp dword[input_format], 1
        je objtool_LBB19_416
        mov eax, dword[input_size]
        mov dword[used], eax
objtool_LBB19_382:
        xor eax, eax
        jmp objtool_LBB19_12
objtool_LBB19_383:
        mov ecx, dword[output_format]
        cmp ecx, 3
        sete dl
        or dl, byte[rbp - 96]
        cmp ecx, 1
        sete cl
        lea rsi, [objtool_L_str_185]
        mov qword[rbp - 80], rsi
        test dl, dl
        jne objtool_LBB19_13
        and al, cl
        lea rdx, [rules]
        jne objtool_LBB19_13
        mov r14d, dword[rule_count]
        mov r12d, dword[sec_count]
        mov eax, dword[original_count]
        mov qword[rbp - 64], rax
        mov rbx, qword[names]
        mov r13, qword[sections]
        mov r8, qword[updated]
        mov rax, qword[prior_size]
        mov qword[rbp - 152], rax
        mov rax, qword[source_bytes]
        mov qword[rbp - 216], rax
        mov r9, qword[payload]
        xor r15d, r15d
        test r14d, r14d
        cmovle r14d, r15d
        lea rax, [objtool_L_str_216]
        mov qword[rbp - 80], rax
        mov qword[rbp - 144], r14
        mov qword[rbp - 104], r13
        mov qword[rbp - 112], r8
        mov qword[rbp - 200], r9
objtool_LBB19_386:
        cmp r15, r14
        je objtool_LBB19_379
        mov qword[rbp - 72], r12
        imul rax, r15, 48
        mov qword[rbp - 56], rax
        mov r12d, dword[rax + rdx]
        cmp r12d, 12
        jge objtool_LBB19_389
        mov r12, qword[rbp - 72]
        jmp objtool_LBB19_413
objtool_LBB19_389:
        jne objtool_LBB19_392
        mov rax, qword[rbp - 72]
        cmp eax, 1048576
        je objtool_LBB19_463
        mov r11d, eax
        inc eax
        mov dword[sec_count], eax
        mov r10, qword[rbp - 56]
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
        mov qword[r13 + rcx], rsi
        xorps xmm0, xmm0
        movups dqword[r13 + rcx + 8], xmm0
        movups dqword[r13 + rcx + 24], xmm0
        and qword[r13 + rcx + 40], 0
        mov qword[r13 + rcx + 48], rdx
        lea rdx, [rules]
        and qword[r13 + rcx + 56], 0
        mov r12d, eax
        jmp objtool_LBB19_410
objtool_LBB19_392:
        mov qword[rbp - 120], r15
        mov rax, qword[rbp - 56]
        lea r15, [rax + rdx]
        add r15, 8
        xor r14d, r14d
        push 1
        pop r13
objtool_LBB19_393:
        cmp r13, qword[rbp - 64]
        jae objtool_LBB19_398
        mov rdi, qword[rbx + 8*r13]
        mov rsi, qword[r15]
        call same
        test eax, eax
        je objtool_LBB19_397
        test r14d, r14d
        jne objtool_LBB19_419
        mov r14d, r13d
objtool_LBB19_397:
        inc r13
        lea rdx, [rules]
        jmp objtool_LBB19_393
objtool_LBB19_398:
        test r14d, r14d
        je objtool_LBB19_13
        mov edi, r14d
        mov r14, rdi
        shl r14, 6
        mov r13, qword[rbp - 104]
        mov eax, dword[r13 + r14 + 4]
        cmp eax, 1
        je objtool_LBB19_402
        cmp eax, 1879048193
        je objtool_LBB19_402
        cmp eax, 7
        jne objtool_LBB19_682
objtool_LBB19_402:
        cmp r12d, 14
        mov rsi, qword[rbp - 56]
        jne objtool_LBB19_406
        mov r8, qword[rbp - 112]
        cmp byte[r8 + rdi], 0
        mov rax, qword[rbp - 152]
        lea rax, [rax + 8*rdi]
        lea rcx, [r13 + r14 + 32]
        cmovne rcx, rax
        mov eax, dword[rcx]
        mov dword[rsi + rdx + 40], eax
        test eax, eax
        mov r12, qword[rbp - 72]
        je objtool_LBB19_582
        mov r10, r14
        cmp byte[r8 + rdi], 0
        mov r14, qword[rbp - 144]
        mov r9, qword[rbp - 200]
        mov r15, qword[rbp - 120]
        je objtool_LBB19_414
        mov rax, qword[r13 + r10 + 24]
        add rax, qword[rbp - 216]
        jmp objtool_LBB19_415
objtool_LBB19_406:
        mov qword[rbp - 176], rdi
        mov rdi, qword[r15]
        call selected
        test eax, eax
        mov r12, qword[rbp - 72]
        je objtool_LBB19_581
        mov qword[rbp - 168], r14
        test byte[r13 + r14 + 9], 8
        mov r14, qword[rbp - 144]
        mov r15, qword[rbp - 120]
        mov rax, qword[rbp - 176]
        jne objtool_LBB19_490
        mov rdi, qword[rbx + 8*rax]
        lea rsi, [objtool_L_str_210]
        call starts
        test eax, eax
        mov r8, qword[rbp - 112]
        mov r9, qword[rbp - 200]
        jne objtool_LBB19_490
        mov r11, qword[rbp - 176]
        mov byte[r8 + r11], 1
        mov rax, qword[rbp - 168]
        mov rax, qword[r13 + rax + 32]
        mov rcx, qword[rbp - 152]
        mov qword[rcx + 8*r11], rax
        lea rdx, [rules]
        mov r10, qword[rbp - 56]
objtool_LBB19_410:
        mov rsi, r11
        shl rsi, 6
        mov rdi, qword[r13 + rsi + 56]
        mov ecx, dword[r10 + rdx + 40]
        test rdi, rdi
        je objtool_LBB19_412
        mov rax, rcx
        xor edx, edx
        div rdi
        test rdx, rdx
        lea rdx, [rules]
        jne objtool_LBB19_464
objtool_LBB19_412:
        mov qword[r13 + rsi + 32], rcx
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + rdx + 32]
        mov qword[r9 + 8*r11], rax
objtool_LBB19_413:
        inc r15
        jmp objtool_LBB19_386
objtool_LBB19_414:
        mov rax, qword[r9 + 8*rdi]
objtool_LBB19_415:
        mov rcx, qword[rbp - 56]
        mov qword[rcx + rdx + 32], rax
        jmp objtool_LBB19_413
objtool_LBB19_416:
        mov eax, dword[output_format]
        cmp eax, 1
        jne objtool_LBB19_420
        mov r12b, byte[padding]
        test r12b, r12b
        mov esi, dword[rbp - 96]
        je objtool_LBB19_427
        cmp word[hdr+16], 1
        sete al
        or sil, al
        je objtool_LBB19_429
        jmp objtool_LBB19_601
objtool_LBB19_419:
        lea rax, [objtool_L_str_215]
        jmp objtool_LBB19_12
objtool_LBB19_420:
        cmp byte[rbp - 96], 0
        je objtool_LBB19_450
        cmp dword[address_count], 0
        lea rcx, [objtool_L_str_189]
        mov qword[rbp - 80], rcx
        jne objtool_LBB19_13
        cmp byte[section_adjust+8], 0
        jne objtool_LBB19_13
        cmp byte[start_set], 0
        jne objtool_LBB19_13
        cmp byte[start_adjust+8], 0
        jne objtool_LBB19_13
        cmp eax, 2
        jne objtool_LBB19_465
        lea rax, [objtool_L_str_190]
        jmp objtool_LBB19_12
objtool_LBB19_427:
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
        jne objtool_LBB19_602
        cmp word[hdr+16], 1
        je objtool_LBB19_601
objtool_LBB19_429:
        movzx eax, word[hdr+56]
        test eax, eax
        je objtool_LBB19_601
        cmp eax, 65535
        jne objtool_LBB19_432
        mov rax, qword[sections]
        mov eax, dword[rax + 44]
objtool_LBB19_432:
        lea rcx, [objtool_L_str_186]
        mov qword[rbp - 80], rcx
        test eax, eax
        je objtool_LBB19_13
        mov rcx, qword[hdr+32]
        cmp rcx, 64
        jb objtool_LBB19_13
        cmp word[hdr+54], 56
        jne objtool_LBB19_13
        mov edx, dword[input_size]
        mov qword[rbp - 64], rdx
        sub rdx, rcx
        jb objtool_LBB19_13
        mov r15d, eax
        imul rax, r15, 56
        cmp rdx, rax
        jb objtool_LBB19_13
        mov rbx, qword[new_symbols]
        mov dword[rbp - 48], 0
        mov r14, qword[source_bytes]
        xor r13d, r13d
objtool_LBB19_438:
        sub r15, 1
        jb objtool_LBB19_583
        mov rsi, qword[hdr+32]
        add rsi, r14
        lea rdi, [rbp - 544]
        push 56
        pop rdx
        call memcpy
        cmp dword[rbp - 544], 1
        jne objtool_LBB19_449
        mov rsi, qword[rbp - 512]
        mov rcx, qword[rbp - 504]
        cmp rsi, rcx
        ja objtool_LBB19_13
        mov rax, qword[rbp - 64]
        sub rax, qword[rbp - 536]
        jb objtool_LBB19_13
        cmp rax, rsi
        jb objtool_LBB19_13
        mov rdx, qword[rbp - 528]
        mov rax, rdx
        add rax, rcx
        jb objtool_LBB19_13
        mov rax, qword[rbp - 520]
        add rsi, rax
        jb objtool_LBB19_13
        test rcx, rcx
        je objtool_LBB19_449
        test r13d, r13d
        je objtool_LBB19_448
        lea ecx, [r13 - 1]
        imul rcx, rcx, 56
        mov rsi, qword[rbx + rcx + 40]
        add rsi, qword[rbx + rcx + 16]
        cmp rdx, rsi
        jb objtool_LBB19_13
objtool_LBB19_448:
        mov ecx, r13d
        inc r13d
        imul rcx, rcx, 56
        mov rdx, qword[rbp - 496]
        mov qword[rbx + rcx + 48], rdx
        movups xmm0, dqword[rbp - 544]
        movups xmm1, dqword[rbp - 528]
        movups xmm2, dqword[rbp - 512]
        movups dqword[rbx + rcx + 32], xmm2
        movups dqword[rbx + rcx + 16], xmm1
        movups dqword[rbx + rcx], xmm0
        test rax, rax
        mov eax, dword[rbp - 48]
        push 1
        pop rcx
        cmovne eax, ecx
        mov dword[rbp - 48], eax
objtool_LBB19_449:
        add r14, 56
        jmp objtool_LBB19_438
objtool_LBB19_450:
        cmp eax, 3
        jne objtool_LBB19_452
        lea rax, [objtool_L_str_192]
        jmp objtool_LBB19_12
objtool_LBB19_452:
        lea rdi, [hdr+24]
        call place_entry
        test eax, eax
        je objtool_LBB19_462
        mov ebx, dword[add_count]
        test ebx, ebx
        je objtool_LBB19_469
        lea rax, [objtool_L_str_194]
        mov qword[rbp - 80], rax
        cmp dword[rbp - 48], 2
        je objtool_LBB19_13
        mov ecx, dword[symtab]
        test ecx, ecx
        je objtool_LBB19_700
        mov edx, dword[sec_count]
objtool_LBB19_457:
        cmp dword[shndx], 0
        jne objtool_LBB19_461
        cmp edx, 65281
        jb objtool_LBB19_461
        cmp edx, 1048576
        je objtool_LBB19_13
        lea eax, [rdx + 1]
        mov dword[sec_count], eax
        mov dword[shndx], edx
        mov rax, qword[names]
        mov edx, edx
        lea rsi, [objtool_L_str_232]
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
objtool_LBB19_461:
        mov eax, dword[symcount]
        lea ecx, [rax + rbx]
        cmp ecx, 2796202
        ja objtool_LBB19_13
        jmp objtool_LBB19_470
objtool_LBB19_462:
        lea rax, [objtool_L_str_193]
        jmp objtool_LBB19_12
objtool_LBB19_463:
        lea rax, [objtool_L_str_221]
        jmp objtool_LBB19_12
objtool_LBB19_464:
        lea rax, [objtool_L_str_222]
        jmp objtool_LBB19_12
objtool_LBB19_465:
        cmp word[hdr+16], 1
        lea rax, [objtool_L_str_191]
        mov qword[rbp - 80], rax
        jne objtool_LBB19_13
        cmp word[hdr+18], -31132
        jne objtool_LBB19_13
        mov ecx, dword[coff_width]
        mov r8, qword[source_bytes]
        mov rax, rcx
        mov qword[rbp - 48], rcx
        cmp ecx, 20
        jne objtool_LBB19_703
        push 48
        jmp objtool_LBB19_705
objtool_LBB19_469:
        mov eax, dword[symcount]
objtool_LBB19_470:
        mov rdx, qword[required]
        mov eax, eax
        xor ecx, ecx
objtool_LBB19_471:
        cmp rax, rcx
        je objtool_LBB19_473
        mov byte[rdx + rcx], 0
        inc rcx
        jmp objtool_LBB19_471
objtool_LBB19_473:
        mov qword[rbp - 112], rdx
        mov r15d, dword[sec_count]
        mov r12d, dword[shndx]
        mov rsi, qword[sections]
        mov dil, byte[all]
        mov r8d, dword[shstrings]
        mov eax, dword[symtab]
        mov qword[rbp - 72], rax
        mov eax, dword[strtab]
        mov qword[rbp - 120], rax
        mov eax, dword[original_count]
        mov qword[rbp - 88], rax
        mov rax, qword[names]
        mov qword[rbp - 56], rax
        mov r13, qword[new_index]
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
        mov qword[rbp - 64], rsi
        lea rbx, [rsi + 68]
        mov dword[rbp - 96], 0
        push 1
        pop r14
        mov byte[rbp - 80], dil
objtool_LBB19_474:
        cmp r14, r15
        jae objtool_LBB19_488
        cmp r12, r14
        je objtool_LBB19_487
        mov eax, dword[rbx]
        cmp eax, 4
        je objtool_LBB19_487
        cmp eax, 17
        je objtool_LBB19_487
        cmp eax, 1879002115
        sete al
        test al, dil
        jne objtool_LBB19_487
        cmp r8, r14
        jne objtool_LBB19_481
        mov dword[r13 + 4*r8], 1
        jmp objtool_LBB19_487
objtool_LBB19_481:
        cmp qword[rbp - 72], r14
        je objtool_LBB19_486
        cmp qword[rbp - 120], r14
        je objtool_LBB19_486
        cmp r14, qword[rbp - 88]
        jae objtool_LBB19_485
        mov rax, qword[rbp - 56]
        mov rdi, qword[rax + 8*r14]
        mov qword[rbp - 144], r8
        call selected
        mov r8, qword[rbp - 144]
        mov dil, byte[rbp - 80]
        test eax, eax
        je objtool_LBB19_487
objtool_LBB19_485:
        mov dword[r13 + 4*r14], 1
        push 1
        pop rax
        mov dword[rbp - 96], eax
        jmp objtool_LBB19_487
objtool_LBB19_486:
        mov eax, dword[rbp - 104]
        mov dword[r13 + 4*r14], eax
objtool_LBB19_487:
        inc r14
        add rbx, 64
        jmp objtool_LBB19_474
objtool_LBB19_488:
        cmp dword[rbp - 96], 0
        sete al
        test byte[rbp - 128], al
        je objtool_LBB19_491
objtool_LBB19_489:
        mov rax, qword[add_error]
        test rax, rax
        lea rcx, [objtool_L_str_195]
        cmovne rcx, rax
        mov qword[rbp - 80], rcx
        jmp objtool_LBB19_13
objtool_LBB19_490:
        lea rax, [objtool_L_str_220]
        jmp objtool_LBB19_12
objtool_LBB19_491:
        mov rax, qword[rbp - 64]
        lea rbx, [rax + 68]
        push 1
        pop r14
        push 1
        pop r12
        mov edx, dword[rbp - 48]
        mov sil, byte[rbp - 80]
objtool_LBB19_492:
        cmp r14, r15
        jae objtool_LBB19_498
        cmp edx, 2
        sete al
        cmp dword[rbx], 4
        setne cl
        or al, sil
        or al, cl
        test al, 1
        jne objtool_LBB19_497
        mov eax, dword[rbx + 40]
        cmp dword[r13 + 4*rax], 0
        je objtool_LBB19_497
        mov rax, qword[rbp - 56]
        mov rsi, qword[rax + 8*r14]
        mov edi, r12d
        call find_rule
        mov sil, byte[rbp - 80]
        mov edx, dword[rbp - 48]
        test rax, rax
        jne objtool_LBB19_497
        mov dword[r13 + 4*r14], 1
objtool_LBB19_497:
        inc r14
        add rbx, 64
        jmp objtool_LBB19_492
objtool_LBB19_498:
        cmp edx, 2
        jne objtool_LBB19_683
objtool_LBB19_499:
        push 1
        pop rax
        push 1
        pop rcx
objtool_LBB19_500:
        cmp rax, r15
        jae objtool_LBB19_504
        cmp dword[r13 + 4*rax], 0
        je objtool_LBB19_503
        mov dword[r13 + 4*rax], ecx
        inc ecx
objtool_LBB19_503:
        inc rax
        jmp objtool_LBB19_500
objtool_LBB19_504:
        mov qword[rbp - 144], rcx
        push 1
        pop rdx
objtool_LBB19_505:
        mov eax, r15d
        cmp rdx, rax
        jae objtool_LBB19_719
        mov rax, qword[new_index]
        mov qword[rbp - 88], rax
        mov ecx, dword[rax + 4*rdx]
        test rcx, rcx
        je objtool_LBB19_570
        mov rax, rcx
        mov rsi, qword[new_sections]
        shl rcx, 6
        mov rax, qword[sections]
        mov qword[rbp - 64], rdx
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
        je objtool_LBB19_509
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 56]
        add rsi, rdi
        add rsi, 40
        mov rdi, qword[rbp - 88]
        mov ecx, dword[rdi + 4*rcx]
        mov dword[rsi], ecx
        test ecx, ecx
        je objtool_LBB19_489
objtool_LBB19_509:
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rbp - 56]
        mov ecx, dword[rsi + rcx + 4]
        cmp ecx, 4
        je objtool_LBB19_516
        cmp ecx, 17
        mov r9, qword[rbp - 64]
        mov r10, qword[rbp - 88]
        jne objtool_LBB19_527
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
objtool_LBB19_512:
        mov edi, edi
        cmp qword[rax], rdi
        jbe objtool_LBB19_527
        mov r8, qword[rdx + 8*r9]
        mov r8d, dword[r8 + rdi]
        cmp dword[r10 + 4*r8], 0
        je objtool_LBB19_515
        add rsi, 4
        mov qword[rcx], rsi
objtool_LBB19_515:
        add edi, 4
        jmp objtool_LBB19_512
objtool_LBB19_516:
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        je objtool_LBB19_518
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        cmp qword[rdx + rcx + 32], 0
        jne objtool_LBB19_769
objtool_LBB19_518:
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        add rdx, rcx
        add rdx, 32
        mov esi, dword[rdx + 12]
        mov rdi, qword[updated]
        mov rcx, rsi
        shl rcx, 6
        lea r8, [8*rsi]
        add r8, qword[prior_size]
        mov qword[rbp - 120], rdi
        cmp byte[rdi + rsi], 0
        lea rax, [rax + rcx + 32]
        mov qword[rbp - 112], r8
        cmove rax, r8
        mov rax, qword[rax]
        mov qword[rbp - 96], rax
        mov rax, qword[rbp - 88]
        mov qword[rbp - 128], rsi
        mov eax, dword[rax + 4*rsi]
        mov qword[rbp - 80], rdx
        mov dword[rdx + 12], eax
        mov rax, qword[payload]
        mov rcx, qword[rbp - 64]
        mov rbx, qword[rax + 8*rcx]
        mov eax, dword[symcount]
        mov qword[rbp - 72], rax
        xor r15d, r15d
        mov rax, qword[required]
        mov qword[rbp - 104], rax
objtool_LBB19_519:
        mov r15d, r15d
        mov rax, qword[rbp - 80]
        mov rax, qword[rax]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r15
        mov r9, qword[rbp - 64]
        jbe objtool_LBB19_527
        imul rax, r15, 24
        mov rdi, qword[rbx + rax + 8]
        mov r14, rdi
        shr r14, 32
        cmp r14, qword[rbp - 72]
        jae objtool_LBB19_489
        mov rax, qword[rbx + rax]
        mov r12, qword[rbp - 96]
        sub r12, rax
        jbe objtool_LBB19_489
        mov rcx, qword[rbp - 128]
        mov rdx, qword[rbp - 120]
        cmp byte[rdx + rcx], 0
        je objtool_LBB19_526
        mov rcx, qword[rbp - 112]
        mov r13, qword[rcx]
        sub r13, rax
        jbe objtool_LBB19_489
        call reloc_width
        mov eax, eax
        cmp r12, rax
        jb objtool_LBB19_489
        cmp r13, rax
        jb objtool_LBB19_489
objtool_LBB19_526:
        mov rax, qword[rbp - 104]
        mov byte[rax + r14], 1
        inc r15d
        jmp objtool_LBB19_519
objtool_LBB19_527:
        mov eax, dword[original_count]
        mov rbx, qword[names]
        mov r13, qword[rbx + 8*r9]
        mov qword[rbp - 80], rax
        cmp r9, rax
        jae objtool_LBB19_529
        push 2
        pop rdi
        mov rsi, r13
        call find_rule
        mov r12, rax
        jmp objtool_LBB19_530
objtool_LBB19_529:
        xor r12d, r12d
objtool_LBB19_530:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        lea r14, [rcx + rax]
        add r14, 4
        mov rax, qword[rbp - 64]
        lea rax, [rbx + 8*rax]
        mov qword[rbp - 72], rax
        push 3
        pop rdi
        mov rsi, r13
        call find_rule
        mov rbx, rax
        mov r15, qword[r14 + 4]
        bt r15d, 11
        jb objtool_LBB19_532
        mov rdi, r13
        lea rsi, [objtool_L_str_210]
        call starts
        test eax, eax
        je objtool_LBB19_538
objtool_LBB19_532:
        cmp dword[reverse_group], 0
        jne objtool_LBB19_489
        cmp dword[stride], 0
        jne objtool_LBB19_489
        test rbx, rbx
        jne objtool_LBB19_489
        test r12, r12
        je objtool_LBB19_538
        cmp dword[r12 + 24], 0
        jns objtool_LBB19_489
        mov al, 1
        xor ecx, ecx
        jmp objtool_LBB19_539
objtool_LBB19_538:
        test r12, r12
        setne al
        mov rsi, rbx
        test rbx, rbx
        setne cl
        mov rdx, r12
        or rdx, rbx
        je objtool_LBB19_549
objtool_LBB19_539:
        mov edx, dword[r14]
        cmp edx, 1
        je objtool_LBB19_543
        cmp edx, 8
        je objtool_LBB19_543
        cmp edx, 17
        setne dl
        or dl, cl
        jne objtool_LBB19_489
        cmp dword[r12 + 24], 0
        jns objtool_LBB19_489
objtool_LBB19_543:
        test al, al
        je objtool_LBB19_546
        mov rdx, qword[r12 + 16]
        mov rsi, qword[rbp - 72]
        mov qword[rsi], rdx
        mov edx, dword[r12 + 24]
        test edx, edx
        js objtool_LBB19_546
        mov qword[r14 + 4], rdx
        mov r15, rdx
objtool_LBB19_546:
        test cl, cl
        je objtool_LBB19_548
        movsxd r15, dword[rbx + 24]
        mov qword[r14 + 4], r15
        mov cl, 1
        jmp objtool_LBB19_550
objtool_LBB19_548:
        xor ecx, ecx
        jmp objtool_LBB19_550
objtool_LBB19_549:
        xor ecx, ecx
        xor eax, eax
objtool_LBB19_550:
        mov rdx, qword[group_of]
        mov rsi, qword[rbp - 64]
        mov edx, dword[rdx + 4*rsi]
        test rdx, rdx
        je objtool_LBB19_552
        xor esi, esi
        mov rdi, qword[rbp - 88]
        cmp dword[rdi + 4*rdx], 0
        setne sil
        and r15, -513
        shl esi, 9
        or r15, rsi
        mov qword[r14 + 4], r15
objtool_LBB19_552:
        mov dl, byte[debug_only]
        not dl
        or cl, dl
        test cl, 1
        jne objtool_LBB19_558
        and r15d, 2
        je objtool_LBB19_558
        mov ecx, dword[r14]
        cmp ecx, 16
        ja objtool_LBB19_556
        mov edx, 114690
        bt edx, ecx
        jb objtool_LBB19_557
objtool_LBB19_556:
        cmp ecx, 1879048193
        jne objtool_LBB19_558
objtool_LBB19_557:
        mov dword[r14], 8
objtool_LBB19_558:
        cmp dword[address_count], 0
        setne cl
        cmp byte[section_adjust+8], 0
        setne dl
        mov rsi, qword[rbp - 80]
        cmp qword[rbp - 64], rsi
        jae objtool_LBB19_567
        or cl, dl
        je objtool_LBB19_567
        mov ecx, dword[symtab]
        cmp qword[rbp - 64], rcx
        je objtool_LBB19_567
        mov ecx, dword[strtab]
        cmp qword[rbp - 64], rcx
        je objtool_LBB19_567
        mov ecx, dword[shstrings]
        cmp qword[rbp - 64], rcx
        je objtool_LBB19_567
        mov ecx, dword[r14]
        cmp ecx, 4
        je objtool_LBB19_567
        cmp ecx, 17
        je objtool_LBB19_567
        cmp ecx, 1879002115
        je objtool_LBB19_567
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        lea rsi, [rdx + rcx]
        add r12, 8
        test al, al
        mov rax, qword[rbp - 72]
        cmovne rax, r12
        mov rdi, qword[rax]
        call place_section
        test eax, eax
        je objtool_LBB19_489
objtool_LBB19_567:
        cmp dword[reverse_group], 0
        mov rdx, qword[rbp - 64]
        jne objtool_LBB19_571
        cmp dword[stride], 0
        jne objtool_LBB19_571
        test byte[padding], 1
        jne objtool_LBB19_571
objtool_LBB19_570:
        inc rdx
        mov r15d, dword[sec_count]
        jmp objtool_LBB19_505
objtool_LBB19_571:
        cmp dword[r14], 1
        jne objtool_LBB19_570
        mov eax, dword[original_count]
        cmp rdx, rax
        jae objtool_LBB19_570
        mov rbx, qword[rbp - 48]
        mov r14, qword[rbp - 56]
        mov edi, dword[r14 + rbx + 32]
        call byte_size
        mov ecx, eax
        mov qword[r14 + rbx + 32], rcx
        mov rax, qword[pad_to]
        sub rax, qword[r14 + rbx + 16]
        jbe objtool_LBB19_576
        cmp rax, rcx
        jbe objtool_LBB19_576
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        add rcx, rdx
        add rcx, 32
        mov qword[rcx], rax
        mov rcx, rax
objtool_LBB19_576:
        cmp rcx, 67108864
        ja objtool_LBB19_489
        mov rax, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rsi, qword[rdx + rax + 56]
        test rsi, rsi
        je objtool_LBB19_579
        mov rax, rcx
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB19_489
objtool_LBB19_579:
        cmp dword[input_format], 1
        mov rdx, qword[rbp - 64]
        jne objtool_LBB19_570
        mov qword[resource_sym+80], rcx
        mov qword[resource_sym+56], rcx
        jmp objtool_LBB19_570
objtool_LBB19_581:
        lea rax, [objtool_L_str_219]
        jmp objtool_LBB19_12
objtool_LBB19_582:
        lea rax, [objtool_L_str_218]
        jmp objtool_LBB19_12
objtool_LBB19_583:
        test r13d, r13d
        je objtool_LBB19_601
        mov eax, dword[original_count]
        mov qword[rbp - 56], rax
        mov rax, qword[sections]
        mov qword[rbp - 64], rax
        cmp dword[rbp - 48], 0
        setne al
        cmp r13d, 1
        sete cl
        or cl, al
        mov byte[rbp - 48], cl
        push 1
        pop r15
objtool_LBB19_585:
        cmp r15, qword[rbp - 56]
        jae objtool_LBB19_601
        mov r14, r15
        shl r14, 6
        mov rax, qword[rbp - 64]
        test byte[rax + r14 + 8], 2
        je objtool_LBB19_600
        mov edi, r15d
        call raw_part
        test eax, eax
        je objtool_LBB19_600
        mov rax, qword[rbp - 64]
        add rax, r14
        add rax, 16
        xor ecx, ecx
        mov edx, r13d
objtool_LBB19_589:
        cmp ecx, edx
        jae objtool_LBB19_593
        lea esi, [rdx + rcx]
        shr esi, 1
        imul rdi, rsi, 56
        mov rdi, qword[rbx + rdi + 16]
        cmp rdi, qword[rax]
        ja objtool_LBB19_592
        inc esi
        mov ecx, esi
        jmp objtool_LBB19_589
objtool_LBB19_592:
        mov edx, esi
        jmp objtool_LBB19_589
objtool_LBB19_593:
        test ecx, ecx
        je objtool_LBB19_13
        mov ecx, ecx
        imul rcx, rcx, 56
        mov rdx, qword[rbp - 64]
        mov rsi, qword[rdx + r14 + 24]
        mov rdi, qword[rbx + rcx - 48]
        mov rdx, rsi
        sub rdx, rdi
        jb objtool_LBB19_13
        add rcx, rbx
        mov r8, qword[rbp - 64]
        mov r8, qword[r8 + r14 + 32]
        add rsi, r8
        add rdi, qword[rcx - 24]
        cmp rsi, rdi
        ja objtool_LBB19_13
        mov rsi, qword[rcx - 16]
        sub rsi, r8
        jb objtool_LBB19_13
        mov rdi, qword[rax]
        sub rdi, qword[rcx - 40]
        cmp rdi, rsi
        ja objtool_LBB19_13
        cmp byte[rbp - 48], 0
        je objtool_LBB19_600
        add rdx, qword[rcx - 32]
        mov qword[rax], rdx
objtool_LBB19_600:
        inc r15
        jmp objtool_LBB19_585
objtool_LBB19_601:
        mov eax, dword[hex_output]
objtool_LBB19_602:
        test eax, eax
        je objtool_LBB19_615
        push 64
        pop r15
        mov rax, qword[new_symbols]
        mov qword[rbp - 64], rax
        xor ebx, ebx
        push 1
        pop r14
        mov r13d, dword[original_count]
objtool_LBB19_604:
        mov eax, r13d
        cmp r14, rax
        jae objtool_LBB19_629
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB19_614
        mov r12, qword[sections]
        lea rsi, [r12 + r15]
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r14]
        call place_section
        test eax, eax
        je objtool_LBB19_668
        mov ecx, dword[stride]
        test rcx, rcx
        je objtool_LBB19_609
        mov rax, qword[r12 + r15 + 16]
        xor edx, edx
        div rcx
        mov qword[r12 + r15 + 16], rax
objtool_LBB19_609:
        mov edi, dword[r12 + r15 + 32]
        call byte_size
        mov rcx, qword[r12 + r15 + 16]
        mov rdx, rcx
        shr rdx, 32
        jne objtool_LBB19_668
        cmp eax, 33554432
        ja objtool_LBB19_668
        cmp ebx, 2097151
        ja objtool_LBB19_668
        mov r13d, dword[original_count]
        test eax, eax
        je objtool_LBB19_614
        mov eax, ebx
        inc ebx
        shl rax, 4
        mov edx, dword[r12 + r15 + 32]
        mov rsi, qword[payload]
        mov rsi, qword[rsi + 8*r14]
        mov rdi, qword[rbp - 64]
        mov dword[rdi + rax], ecx
        mov dword[rdi + rax + 4], edx
        mov qword[rdi + rax + 8], rsi
objtool_LBB19_614:
        inc r14
        add r15, 64
        jmp objtool_LBB19_604
objtool_LBB19_615:
        mov eax, dword[stride]
        cmp eax, 1
        adc eax, 0
        xor r13d, r13d
        cmp word[hdr+16], 1
        setne cl
        mov byte[rbp - 64], 1
        test r12b, r12b
        jne objtool_LBB19_617
        cmp dword[address_count], 0
        setne dl
        cmp byte[section_adjust+8], 0
        setne sil
        or sil, dl
        mov byte[rbp - 64], sil
objtool_LBB19_617:
        mov rdx, qword[new_symbols]
        mov qword[rbp - 56], rdx
        mov r13b, cl
        mov eax, eax
        mov qword[rbp - 48], rax
        xor r12d, r12d
        push 1
        pop r14
        push 64
        pop rbx
        mov r15d, dword[original_count]
        lea rax, [objtool_L_str_188]
        mov qword[rbp - 80], rax
objtool_LBB19_618:
        mov eax, r15d
        cmp r14, rax
        jae objtool_LBB19_632
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB19_628
        cmp dword[address_count], 0
        mov r15, qword[sections]
        jne objtool_LBB19_622
        cmp byte[section_adjust+8], 0
        je objtool_LBB19_623
objtool_LBB19_622:
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r14]
        lea rsi, [r15 + rbx]
        call place_section
        test eax, eax
        je objtool_LBB19_13
objtool_LBB19_623:
        cmp byte[rbp - 64], 0
        je objtool_LBB19_625
        mov rax, qword[r15 + rbx + 16]
        mov rdi, qword[r15 + rbx + 32]
        test rax, rax
        push 1
        pop rcx
        cmovne r13d, ecx
        add rax, rdi
        jae objtool_LBB19_626
        jmp objtool_LBB19_13
objtool_LBB19_625:
        mov rdi, qword[r15 + rbx + 32]
objtool_LBB19_626:
        call byte_size
        cmp eax, 67108864
        ja objtool_LBB19_13
        mov ecx, eax
        mov r15d, dword[original_count]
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
        mov r12d, eax
objtool_LBB19_628:
        inc r14
        add rbx, 64
        jmp objtool_LBB19_618
objtool_LBB19_629:
        test ebx, ebx
        je objtool_LBB19_663
        mov rsi, qword[hdr+24]
        mov edi, ebx
        xor edx, edx
objtool_LBB19_631:
        call firmware_write
        test eax, eax
        jne objtool_LBB19_382
        jmp objtool_LBB19_668
objtool_LBB19_632:
        mov ecx, dword[address_count]
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        imul rcx, rcx, 24
        lea rdx, [addresses]
        push 1
        pop rsi
objtool_LBB19_633:
        cmp rcx, rax
        je objtool_LBB19_635
        cmp byte[rax + rdx + 18], 0
        cmovne r13d, esi
        add rax, 24
        jmp objtool_LBB19_633
objtool_LBB19_635:
        test r12d, r12d
        je objtool_LBB19_670
objtool_LBB19_636:
        xor eax, eax
        test r13d, r13d
        mov rcx, qword[rbp - 88]
        cmove rcx, rax
        mov qword[rbp - 88], rcx
        push 1
        pop r14
objtool_LBB19_637:
        mov eax, r15d
        cmp r14, rax
        jae objtool_LBB19_676
        mov rbx, qword[sections]
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB19_662
        mov r12, r14
        shl r12, 6
        mov edi, dword[rbx + r12 + 32]
        call byte_size
        test eax, eax
        je objtool_LBB19_662
        mov ecx, eax
        mov rax, qword[rbx + r12 + 16]
        xor edx, edx
        div qword[rbp - 48]
        test r13d, r13d
        je objtool_LBB19_642
        mov r15, rax
        sub r15, qword[rbp - 88]
        jmp objtool_LBB19_644
objtool_LBB19_642:
        mov r15, qword[rbx + r12 + 48]
        cmp r15, 67108864
        ja objtool_LBB19_13
        cmp r15, 1
        adc r15, 0
        mov eax, dword[used]
        add rax, r15
        dec rax
        neg r15
        and r15, rax
objtool_LBB19_644:
        mov r10, qword[rbp - 56]
        push 1
        pop r11
        mov qword[rbp - 72], rbx
        cmp r15, 67108864
        ja objtool_LBB19_13
        mov ebx, ecx
        mov eax, 67108864
        sub rax, r15
        cmp rax, rbx
        jb objtool_LBB19_13
        cmp dword[stride], 0
        setne cl
        mov eax, dword[used]
        test r13d, r13d
        je objtool_LBB19_656
        or cl, byte[rbp - 64]
        je objtool_LBB19_656
        lea ecx, [rax + 7]
        shr ecx, 3
        lea rdx, [r15 + rbx]
        add rdx, 7
        shr rdx, 3
        sub edx, ecx
        jbe objtool_LBB19_652
        add rcx, r10
        xor esi, esi
objtool_LBB19_650:
        cmp rdx, rsi
        je objtool_LBB19_652
        mov byte[rcx + rsi], 0
        inc rsi
        jmp objtool_LBB19_650
objtool_LBB19_652:
        lea rdx, [r15 + rbx]
        mov esi, r15d
objtool_LBB19_653:
        mov ecx, esi
        cmp rdx, rcx
        jbe objtool_LBB19_656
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
        jb objtool_LBB19_669
        or dil, r8b
        mov byte[r10 + rcx], dil
        inc esi
        jmp objtool_LBB19_653
objtool_LBB19_656:
        mov rdi, qword[result_bytes]
        cmp r15, rax
        jbe objtool_LBB19_660
        mov cl, byte[gap_byte]
objtool_LBB19_658:
        cmp r15, rax
        je objtool_LBB19_660
        mov byte[rdi + rax], cl
        inc rax
        jmp objtool_LBB19_658
objtool_LBB19_660:
        mov rax, qword[rbp - 72]
        add rax, r12
        add rax, 32
        add rdi, r15
        mov rcx, qword[payload]
        mov rsi, qword[rcx + 8*r14]
        mov edx, dword[rax]
        call copy_bytes
        add rbx, r15
        mov eax, dword[used]
        cmp rbx, rax
        jbe objtool_LBB19_662
        mov dword[used], ebx
objtool_LBB19_662:
        inc r14
        mov r15d, dword[original_count]
        jmp objtool_LBB19_637
objtool_LBB19_663:
        cmp dword[input_format], 1
        jne objtool_LBB19_668
        cmp dword[input_size], 0
        jne objtool_LBB19_668
        lea rdi, [objtool_L_str_198]
        call selected
        test eax, eax
        je objtool_LBB19_668
        mov rax, qword[names]
        mov rdi, qword[rax + 8]
        mov rbx, qword[sections]
        lea rsi, [rbx + 64]
        call place_section
        test eax, eax
        je objtool_LBB19_668
        mov rsi, qword[hdr+24]
        mov rdx, qword[rbx + 80]
        xor edi, edi
        jmp objtool_LBB19_631
objtool_LBB19_668:
        lea rax, [objtool_L_str_187]
        jmp objtool_LBB19_12
objtool_LBB19_669:
        lea rax, [objtool_L_str_227]
objtool_LBB19_328:
        mov qword[transform_error], rax
        jmp objtool_LBB19_13
objtool_LBB19_670:
        cmp byte[padding], 1
        jne objtool_LBB19_13
        cmp dword[input_format], 1
        jne objtool_LBB19_13
        cmp dword[input_size], 0
        jne objtool_LBB19_13
        lea rdi, [objtool_L_str_198]
        call selected
        test eax, eax
        je objtool_LBB19_13
        mov rax, qword[names]
        mov rdi, qword[rax + 8]
        mov rbx, qword[sections]
        lea rsi, [rbx + 64]
        call place_section
        test eax, eax
        je objtool_LBB19_13
        mov rax, qword[rbx + 80]
        xor edx, edx
        div qword[rbp - 48]
        mov qword[rbp - 88], rax
        push 1
        pop r13
        jmp objtool_LBB19_636
objtool_LBB19_676:
        mov rax, qword[pad_to]
        sub rax, qword[rbp - 88]
        jbe objtool_LBB19_382
        mov ecx, dword[used]
        cmp rax, rcx
        jbe objtool_LBB19_382
        cmp rax, 67108865
        jae objtool_LBB19_746
        mov rdx, qword[result_bytes]
        mov sil, byte[gap_byte]
objtool_LBB19_680:
        cmp rax, rcx
        je objtool_LBB19_747
        mov byte[rdx + rcx], sil
        inc rcx
        jmp objtool_LBB19_680
objtool_LBB19_682:
        lea rax, [objtool_L_str_217]
        jmp objtool_LBB19_12
objtool_LBB19_683:
        mov rcx, qword[payload]
        mov rax, qword[rbp - 72]
        mov qword[rbp - 48], rcx
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 72], rax
        push 1
        pop r12
objtool_LBB19_684:
        cmp r12, qword[rbp - 88]
        jae objtool_LBB19_499
        mov rbx, r12
        shl rbx, 6
        mov rax, qword[rbp - 64]
        cmp dword[rax + rbx + 4], 17
        jne objtool_LBB19_693
        mov rax, qword[rbp - 56]
        mov rdi, qword[rax + 8*r12]
        call selected
        test eax, eax
        je objtool_LBB19_693
        mov rax, qword[rbp - 64]
        mov r14d, dword[rax + rbx + 44]
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        call symbol_section
        mov ecx, eax
        cmp r12, rcx
        je objtool_LBB19_691
        test eax, eax
        je objtool_LBB19_691
        cmp eax, r15d
        jae objtool_LBB19_691
        cmp dword[r13 + 4*rcx], 0
        je objtool_LBB19_693
objtool_LBB19_691:
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB19_489
        mov r14, rax
        push 4
        pop rdi
        mov rsi, rax
        call find_rule
        test rax, rax
        je objtool_LBB19_694
objtool_LBB19_693:
        inc r12
        jmp objtool_LBB19_684
objtool_LBB19_694:
        test byte[rbp - 80], 1
        je objtool_LBB19_696
        push 5
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        je objtool_LBB19_693
objtool_LBB19_696:
        mov rax, qword[rbp - 64]
        add rax, rbx
        add rax, 44
        mov rcx, qword[rax - 12]
        push 4
        pop rdx
objtool_LBB19_697:
        mov edx, edx
        cmp rcx, rdx
        jbe objtool_LBB19_693
        mov rsi, qword[rbp - 48]
        mov rsi, qword[rsi + 8*r12]
        mov esi, dword[rsi + rdx]
        add edx, 4
        cmp dword[r13 + 4*rsi], 0
        je objtool_LBB19_697
        mov dword[r13 + 4*r12], 1
        mov eax, dword[rax]
        mov rcx, qword[rbp - 112]
        mov byte[rcx + rax], 1
        jmp objtool_LBB19_693
objtool_LBB19_700:
        mov r15, qword[names]
        mov r12d, dword[shstrings]
        mov rdi, qword[r15 + 8*r12]
        lea r14, [objtool_L_str_200]
        mov rsi, r14
        call same
        mov ecx, dword[sec_count]
        cmp eax, 1
        mov edx, 1048575
        sbb edx, 0
        cmp ecx, edx
        ja objtool_LBB19_13
        lea esi, [rcx + 1]
        mov dword[sec_count], esi
        mov dword[symtab], ecx
        test eax, eax
        je objtool_LBB19_743
        mov edx, esi
        mov esi, r12d
        jmp objtool_LBB19_744
objtool_LBB19_703:
        cmp word[r8 + 16], 0
        jne objtool_LBB19_13
        push 8
objtool_LBB19_705:
        pop rax
        mov qword[rbp - 56], rax
        mov rax, qword[rbp - 56]
        mov esi, dword[r8 + rax + 4]
        mov eax, 67108864
        xor edx, edx
        div dword[rbp - 48]
        mov rcx, rsi
        mov qword[rbp - 64], rsi
        cmp esi, eax
        ja objtool_LBB19_13
        mov eax, dword[coff_header]
        mov qword[rbp - 88], rax
        mov ebx, dword[original_count]
        mov rax, qword[rbp - 56]
        mov eax, dword[r8 + rax]
        test rax, rax
        jne objtool_LBB19_709
        cmp dword[rbp - 64], 0
        jne objtool_LBB19_13
objtool_LBB19_709:
        mov ecx, dword[input_size]
        cmp ecx, eax
        jb objtool_LBB19_13
        mov rdx, qword[rbp - 64]
        imul edx, dword[rbp - 48]
        mov rsi, rcx
        sub rsi, rax
        cmp rsi, rdx
        jb objtool_LBB19_13
        imul edi, ebx, 40
        mov r9, qword[rbp - 88]
        add edi, r9d
        add edi, -40
        mov dword[rbp - 96], edi
        add r8, rax
        mov qword[rbp - 120], r8
        lea rdi, [r8 + rdx]
        mov qword[rbp - 128], rdi
        test rax, rax
        je objtool_LBB19_748
        cmp eax, dword[rbp - 96]
        jb objtool_LBB19_13
        lea edi, [rdx + 4]
        cmp rsi, rdi
        jb objtool_LBB19_13
        mov rsi, qword[rbp - 128]
        mov esi, dword[rsi]
        mov qword[rbp - 104], rsi
        cmp rsi, 4
        jb objtool_LBB19_13
        add eax, edx
        cmp ecx, eax
        jb objtool_LBB19_13
        sub rcx, rax
        cmp rcx, qword[rbp - 104]
        jb objtool_LBB19_13
        cmp dword[rbp - 104], 4
        jne objtool_LBB19_904
        push 4
        pop rax
        jmp objtool_LBB19_749
objtool_LBB19_719:
        cmp dword[rbp - 144], 0
        je objtool_LBB19_489
        push 64
        pop rdi
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB19_489
        mov ecx, dword[symtab]
        mov rax, rcx
        mov qword[rbp - 96], rcx
        test rcx, rcx
        je objtool_LBB19_1039
        mov rcx, qword[new_index]
        mov rax, qword[rbp - 96]
        mov qword[rbp - 64], rcx
        mov eax, dword[rcx + 4*rax]
        mov qword[rbp - 112], rax
        test rax, rax
        je objtool_LBB19_1039
        mov ecx, dword[add_count]
        mov rax, qword[new_sections]
        mov qword[rbp - 56], rax
        mov qword[rbp - 128], rcx
        test rcx, rcx
        je objtool_LBB19_773
        mov eax, dword[symcount]
        mov dword[rbp - 120], eax
        mov ebx, dword[sec_count]
        mov rax, qword[names]
        mov qword[rbp - 80], rax
        xor eax, eax
        mov qword[rbp - 72], rax
        lea rax, [objtool_L_str_239]
        mov qword[rbp - 104], rax
objtool_LBB19_725:
        mov rax, qword[rbp - 72]
        cmp rax, qword[rbp - 128]
        je objtool_LBB19_773
        imul rax, qword[rbp - 72], 48
        lea rdx, [additions]
        cmp qword[rax + rdx + 16], 0
        mov ecx, 0
        cmove ecx, dword[rbp - 120]
        mov dword[rax + rdx + 40], ecx
        and dword[rax + rdx + 36], 0
        mov r12, qword[rax + rdx + 8]
        test r12, r12
        je objtool_LBB19_742
        lea rcx, [additions]
        add rax, rcx
        add rax, 36
        mov qword[rbp - 88], rax
        mov dword[rbp - 48], 0
        push 1
        pop r14
objtool_LBB19_728:
        cmp r14, rbx
        jae objtool_LBB19_741
        mov rax, qword[rbp - 64]
        mov r15d, dword[rax + 4*r14]
        test r15, r15
        je objtool_LBB19_739
        mov edi, r14d
        call prefix_for
        mov rsi, r12
        test rax, rax
        je objtool_LBB19_733
        mov r13, rax
        mov rdi, r12
        mov rsi, rax
        call starts
        test eax, eax
        je objtool_LBB19_739
        mov rdi, r13
        call length
        mov esi, eax
        add rsi, r12
objtool_LBB19_733:
        mov rax, qword[rbp - 80]
        mov rdi, qword[rax + 8*r14]
        call same
        test eax, eax
        je objtool_LBB19_739
        cmp dword[rbp - 48], 0
        jne objtool_LBB19_771
        mov rax, r15
        shl rax, 6
        mov rcx, qword[rbp - 56]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 16
        ja objtool_LBB19_740
        mov edx, 115074
        bt edx, ecx
        jae objtool_LBB19_740
objtool_LBB19_737:
        mov rcx, qword[rbp - 88]
        mov rcx, qword[rcx - 12]
        mov rdx, qword[rbp - 56]
        cmp rcx, qword[rdx + rax + 32]
        ja objtool_LBB19_771
        mov rax, qword[rbp - 88]
        mov dword[rax], r15d
        mov eax, r15d
        mov dword[rbp - 48], r15d
objtool_LBB19_739:
        inc r14
        jmp objtool_LBB19_728
objtool_LBB19_740:
        cmp ecx, 1879048193
        je objtool_LBB19_737
        jmp objtool_LBB19_771
objtool_LBB19_741:
        cmp dword[rbp - 48], 0
        je objtool_LBB19_772
objtool_LBB19_742:
        inc qword[rbp - 72]
        jmp objtool_LBB19_725
objtool_LBB19_743:
        lea edx, [rcx + 2]
        mov dword[sec_count], edx
objtool_LBB19_744:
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
        lea r8, [objtool_L_str_199]
        mov qword[r15 + 8*rcx], r8
        mov r8, qword[payload]
        lea r9, [prepare_additions.zero]
        mov qword[r8 + 8*rcx], r9
        test eax, eax
        jne objtool_LBB19_457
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
        mov qword[r15 + 8*rax], r14
        lea rsi, [objtool_L_str_202]
        mov qword[r8 + 8*rax], rsi
        jmp objtool_LBB19_457
objtool_LBB19_746:
        lea rax, [objtool_L_str_228]
        jmp objtool_LBB19_328
objtool_LBB19_747:
        mov dword[used], eax
        jmp objtool_LBB19_382
objtool_LBB19_748:
        xor eax, eax
objtool_LBB19_749:
        mov qword[rbp - 104], rax
objtool_LBB19_750:
        mov rax, qword[required]
        xor ecx, ecx
objtool_LBB19_751:
        cmp qword[rbp - 64], rcx
        je objtool_LBB19_753
        mov byte[rax + rcx], 0
        inc rcx
        jmp objtool_LBB19_751
objtool_LBB19_753:
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 64]
        lea rcx, [4*rcx]
        xor edx, edx
objtool_LBB19_754:
        cmp rcx, rdx
        je objtool_LBB19_756
        mov byte[rax + rdx], -1
        inc rdx
        jmp objtool_LBB19_754
objtool_LBB19_756:
        mov r14, qword[names]
        xor r15d, r15d
        push 1
        pop r13
        mov rax, qword[coff_index]
        mov qword[rbp - 72], rax
objtool_LBB19_757:
        cmp r13, rbx
        jae objtool_LBB19_765
        mov r12, qword[r14 + 8*r13]
        mov rdi, r12
        call selected
        test eax, eax
        je objtool_LBB19_764
        push 3
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        jne objtool_LBB19_13
        push 2
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB19_763
        cmp dword[rax + 24], 0
        jns objtool_LBB19_13
        mov rax, qword[rax + 16]
        mov qword[r14 + 8*r13], rax
objtool_LBB19_763:
        inc r15d
        mov rax, qword[rbp - 72]
        mov dword[rax + 4*r13], r15d
objtool_LBB19_764:
        inc r13
        jmp objtool_LBB19_757
objtool_LBB19_765:
        test r15d, r15d
        je objtool_LBB19_13
        imul eax, r15d, 40
        mov dword[rbp - 144], eax
        mov rdi, qword[rbp - 88]
        add edi, eax
        push 1
        pop rsi
        mov qword[rbp - 88], rsi
        call reserve
        test eax, eax
        js objtool_LBB19_13
        mov r14, qword[result_bytes]
        mov rsi, qword[source_bytes]
        mov edx, dword[coff_header]
        mov rdi, r14
        call memcpy
        mov eax, r15d
        shr eax, 8
        cmp dword[rbp - 48], 20
        jne objtool_LBB19_866
        mov byte[r14 + 44], r15b
        mov byte[r14 + 45], al
        mov eax, r15d
        shr eax, 16
        mov byte[r14 + 46], al
        shr r15d, 24
        push 47
        pop rcx
        mov eax, r15d
        jmp objtool_LBB19_867
objtool_LBB19_769:
        lea rax, [objtool_L_str_229]
        jmp objtool_LBB19_770
objtool_LBB19_771:
        lea rax, [objtool_L_str_238]
        mov qword[rbp - 104], rax
objtool_LBB19_772:
        mov rax, qword[rbp - 104]
        jmp objtool_LBB19_865
objtool_LBB19_773:
        mov eax, dword[strtab]
        mov rcx, qword[rbp - 64]
        mov edx, dword[rcx + 4*rax]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 96]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 80], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 168], rax
        and dword[rax], 0
        xor eax, eax
        mov r14, qword[new_symbols]
objtool_LBB19_774:
        cmp rax, 24
        je objtool_LBB19_776
        mov byte[r14 + rax], 0
        inc rax
        jmp objtool_LBB19_774
objtool_LBB19_776:
        mov eax, dword[used]
        shl rdx, 6
        mov rcx, qword[rbp - 56]
        mov qword[rbp - 232], rdx
        mov qword[rcx + rdx + 24], rax
        lea rdi, [objtool_L_str_202]
        call add_string
        test eax, eax
        js objtool_LBB19_489
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 232]
        add rax, rcx
        add rax, 24
        mov qword[rbp - 224], rax
        mov eax, dword[symcount]
        mov dword[rbp - 104], eax
        mov al, byte[all]
        mov byte[rbp - 152], al
        mov al, byte[locals]
        mov byte[rbp - 200], al
        mov al, byte[unused]
        mov byte[rbp - 240], al
        mov al, byte[temporary]
        mov byte[rbp - 248], al
        mov al, byte[debug]
        mov byte[rbp - 264], al
        mov rax, qword[required]
        mov qword[rbp - 176], rax
        mov al, byte[keep_files]
        mov byte[rbp - 216], al
        mov al, byte[keep_global]
        mov byte[rbp - 272], al
        mov al, byte[localize_hidden]
        mov byte[rbp - 130], al
        mov al, byte[weaken_all]
        mov byte[rbp - 129], al
        imul rax, qword[rbp - 128], 48
        mov qword[rbp - 48], rax
        push 1
        pop rax
        mov dword[rbp - 88], eax
        mov dword[rbp - 208], eax
objtool_LBB19_778:
        mov eax, dword[rbp - 88]
        cmp eax, dword[rbp - 104]
        jae objtool_LBB19_923
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 88]
        call symbol_name
        mov r13, rax
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB19_489
        mov r12, rax
        mov ecx, dword[rbp - 88]
        mov rax, rcx
        mov qword[rbp - 72], rcx
        imul rcx, rcx, 24
        mov rax, qword[rbp - 80]
        mov qword[rbp - 128], rcx
        mov bl, byte[rax + rcx + 4]
        cmp bl, 16
        setb al
        mov ecx, ebx
        and cl, 15
        mov byte[rbp - 120], cl
        and al, byte[rbp - 200]
        or al, byte[rbp - 152]
        mov byte[rbp - 192], 1
        test al, 1
        jne objtool_LBB19_792
        test byte[rbp - 240], 1
        je objtool_LBB19_784
        cmp bl, 16
        jb objtool_LBB19_792
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 128]
        cmp word[rax + rcx + 6], 0
        jne objtool_LBB19_787
        jmp objtool_LBB19_792
objtool_LBB19_784:
        cmp bl, 16
        setb al
        and al, byte[rbp - 248]
        cmp al, 1
        jne objtool_LBB19_787
        mov rdi, r12
        lea rsi, [objtool_L_str_230]
        call starts
        test eax, eax
        jne objtool_LBB19_792
        mov rdi, r12
        lea rsi, [objtool_L_str_234]
        call starts
        test eax, eax
        jne objtool_LBB19_792
objtool_LBB19_787:
        test byte[rbp - 264], 1
        je objtool_LBB19_791
        cmp byte[rbp - 120], 4
        je objtool_LBB19_792
        cmp bl, 15
        ja objtool_LBB19_791
        mov rdi, r12
        lea rsi, [objtool_L_str_235]
        call starts
        test eax, eax
        jne objtool_LBB19_792
objtool_LBB19_791:
        push 11
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne byte[rbp - 192]
objtool_LBB19_792:
        mov rax, qword[rbp - 176]
        mov rcx, qword[rbp - 72]
        mov bl, byte[rax + rcx]
        test bl, bl
        sete byte[rbp - 160]
        push 4
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne r15b
        je objtool_LBB19_794
        test bl, bl
        jne objtool_LBB19_489
objtool_LBB19_794:
        cmp byte[rbp - 120], 4
        sete al
        test byte[rbp - 216], al
        jne objtool_LBB19_796
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB19_819
objtool_LBB19_796:
        xor r15d, r15d
objtool_LBB19_797:
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 88]
        call symbol_section
        test eax, eax
        je objtool_LBB19_799
        mov eax, eax
        mov rcx, qword[rbp - 64]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB19_801
objtool_LBB19_799:
        test r15d, r15d
        jne objtool_LBB19_801
        mov rdi, r13
        call reserve_name
        mov bl, 1
        test eax, eax
        jne objtool_LBB19_803
        jmp objtool_LBB19_489
objtool_LBB19_801:
        test bl, bl
        jne objtool_LBB19_489
        xor ebx, ebx
objtool_LBB19_803:
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 128]
        add rax, rcx
        add rax, 4
        mov qword[rbp - 120], rax
        xor r15d, r15d
objtool_LBB19_804:
        cmp qword[rbp - 48], r15
        je objtool_LBB19_811
        test bl, bl
        je objtool_LBB19_807
        lea rax, [additions]
        mov rsi, qword[r15 + rax]
        mov rdi, r12
        call same
        test eax, eax
        jne objtool_LBB19_864
objtool_LBB19_807:
        lea rax, [additions]
        cmp dword[r15 + rax + 40], 0
        jne objtool_LBB19_810
        lea rax, [additions]
        mov rsi, qword[r15 + rax + 16]
        mov rdi, r13
        call same
        test eax, eax
        je objtool_LBB19_810
        lea rax, [additions]
        mov ecx, dword[rbp - 88]
        mov dword[r15 + rax + 40], ecx
objtool_LBB19_810:
        add r15, 48
        jmp objtool_LBB19_804
objtool_LBB19_811:
        test bl, bl
        je objtool_LBB19_818
        mov rax, qword[rbp - 120]
        movzx eax, byte[rax]
        mov r15d, eax
        shr r15d, 4
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 128]
        movzx ecx, word[rcx + rdx + 6]
        test cx, cx
        je objtool_LBB19_827
        cmp cx, -14
        je objtool_LBB19_827
        mov ecx, eax
        and ecx, 15
        cmp ecx, 4
        je objtool_LBB19_827
        cmp ecx, 3
        je objtool_LBB19_827
        cmp al, 15
        ja objtool_LBB19_820
        push 8
        pop rdi
        mov rsi, r12
        call find_rule
        xor ebx, ebx
        test rax, rax
        setne bl
        jmp objtool_LBB19_828
objtool_LBB19_818:
        mov rax, qword[rbp - 168]
        mov rcx, qword[rbp - 72]
        and dword[rax + 4*rcx], 0
        jmp objtool_LBB19_829
objtool_LBB19_819:
        mov al, byte[rbp - 160]
        and al, byte[rbp - 192]
        or r15b, al
        movzx r15d, r15b
        jmp objtool_LBB19_797
objtool_LBB19_820:
        lea eax, [r15 - 1]
        cmp eax, 1
        ja objtool_LBB19_827
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 128]
        mov r13b, byte[rax + rcx + 5]
        push 7
        pop rdi
        mov rsi, r12
        call find_rule
        xor ebx, ebx
        test rax, rax
        jne objtool_LBB19_828
        test byte[rbp - 272], 1
        je objtool_LBB19_824
        push 9
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB19_828
objtool_LBB19_824:
        and r13b, 3
        dec r13b
        cmp r13b, 2
        setb al
        and al, byte[rbp - 130]
        mov ecx, eax
        or cl, byte[rbp - 129]
        test cl, 1
        je objtool_LBB19_826
        xor al, 1
        movzx ebx, al
        add ebx, ebx
        jmp objtool_LBB19_828
objtool_LBB19_826:
        push 10
        pop rdi
        mov rsi, r12
        call find_rule
        push 2
        pop rcx
        mov ebx, ecx
        test rax, rax
        jne objtool_LBB19_828
objtool_LBB19_827:
        mov ebx, r15d
objtool_LBB19_828:
        lea eax, [rbx + 1]
        mov rcx, qword[rbp - 168]
        mov rdx, qword[rbp - 72]
        mov dword[rcx + 4*rdx], eax
        cmp ebx, 1
        adc dword[rbp - 208], 0
objtool_LBB19_829:
        inc dword[rbp - 88]
        jmp objtool_LBB19_778
objtool_LBB19_830:
        mov rax, qword[sections]
        mov qword[rbp - 56], rax
        mov eax, dword[symcount]
        mov qword[rbp - 104], rax
        lea eax, [4*r15]
        mov qword[rbp - 112], rax
        mov eax, dword[strtab]
        mov qword[rbp - 144], rax
        mov rax, qword[names]
        mov qword[rbp - 152], rax
        mov rax, qword[group_of]
        mov qword[rbp - 72], rax
        mov eax, r15d
        mov qword[rbp - 128], rax
        push 1
        pop r12
objtool_LBB19_831:
        cmp r12, qword[rbp - 128]
        jae objtool_LBB19_927
        mov rax, r12
        shl rax, 6
        mov rcx, qword[rbp - 56]
        cmp dword[rcx + rax + 4], 17
        jne objtool_LBB19_863
        test r13b, r13b
        jne objtool_LBB19_13
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        cmp dword[rdx + rax + 40], ecx
        jne objtool_LBB19_13
        mov rcx, qword[rbp - 56]
        mov esi, dword[rcx + rax + 44]
        test rsi, rsi
        je objtool_LBB19_13
        cmp esi, dword[rbp - 104]
        jae objtool_LBB19_13
        mov rcx, qword[rbp - 56]
        mov rcx, qword[rcx + rax + 32]
        mov qword[rbp - 96], rcx
        cmp rcx, 8
        jb objtool_LBB19_13
        mov rcx, qword[rbp - 96]
        cmp rcx, qword[rbp - 112]
        ja objtool_LBB19_13
        mov rcx, qword[rbp - 96]
        and ecx, 3
        jne objtool_LBB19_13
        mov rcx, qword[rbp - 56]
        cmp qword[rcx + rax + 56], 4
        jne objtool_LBB19_13
        mov rcx, qword[rbp - 56]
        cmp qword[rcx + rax + 48], 4
        jne objtool_LBB19_13
        mov rcx, qword[rbp - 56]
        test byte[rcx + rax + 24], 3
        jne objtool_LBB19_13
        mov rcx, qword[rbp - 56]
        cmp qword[rcx + rax + 8], 0
        jne objtool_LBB19_13
        mov rax, qword[rbp - 64]
        mov rax, qword[rax + 8*r12]
        mov qword[rbp - 120], rax
        cmp dword[rax], 1
        ja objtool_LBB19_13
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 48]
        mov r14, qword[rax + 8*rcx]
        imul rbx, rsi, 24
        mov rdi, r14
        call symbol_section
        mov dl, byte[r14 + rbx + 4]
        and dl, 15
        cmp dl, 4
        je objtool_LBB19_13
        mov ecx, eax
        cmp eax, r15d
        jae objtool_LBB19_849
        cmp r12, rcx
        je objtool_LBB19_849
        mov rsi, rcx
        shl rsi, 6
        mov rdi, qword[rbp - 56]
        cmp dword[rdi + rsi + 4], 17
        je objtool_LBB19_13
objtool_LBB19_849:
        add r14, rbx
        mov rsi, qword[rbp - 64]
        mov rdi, qword[rbp - 144]
        mov rsi, qword[rsi + 8*rdi]
        mov edi, dword[r14]
        cmp byte[rsi + rdi], 0
        jne objtool_LBB19_854
        cmp dl, 3
        jne objtool_LBB19_13
        test eax, eax
        je objtool_LBB19_13
        cmp eax, r15d
        jae objtool_LBB19_13
        mov rax, qword[rbp - 152]
        mov rax, qword[rax + 8*rcx]
        cmp byte[rax], 0
        je objtool_LBB19_13
objtool_LBB19_854:
        push 4
        pop rax
objtool_LBB19_855:
        mov eax, eax
        cmp qword[rbp - 96], rax
        jbe objtool_LBB19_863
        mov rcx, qword[rbp - 120]
        mov ecx, dword[rcx + rax]
        cmp ecx, r15d
        jae objtool_LBB19_13
        cmp r12, rcx
        jae objtool_LBB19_13
        mov rdx, qword[rbp - 72]
        cmp dword[rdx + 4*rcx], 0
        jne objtool_LBB19_13
        mov rdx, rcx
        shl rdx, 6
        mov rsi, qword[rbp - 56]
        mov edx, dword[rsi + rdx + 4]
        cmp edx, 18
        ja objtool_LBB19_861
        mov esi, 393228
        bt esi, edx
        jb objtool_LBB19_13
objtool_LBB19_861:
        cmp edx, 1879002115
        je objtool_LBB19_13
        mov rdx, qword[rbp - 72]
        mov dword[rdx + 4*rcx], r12d
        add eax, 4
        jmp objtool_LBB19_855
objtool_LBB19_863:
        inc r12
        jmp objtool_LBB19_831
objtool_LBB19_864:
        lea rax, [objtool_L_str_236]
objtool_LBB19_865:
        mov qword[add_error], rax
        jmp objtool_LBB19_489
objtool_LBB19_866:
        mov byte[r14 + 2], r15b
        push 3
        pop rcx
objtool_LBB19_867:
        mov byte[r14 + rcx], al
objtool_LBB19_868:
        mov ebx, dword[original_count]
        cmp qword[rbp - 88], rbx
        jae objtool_LBB19_905
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 88]
        mov r14d, dword[rax + 4*rcx]
        test r14d, r14d
        je objtool_LBB19_903
        mov rdi, qword[source_bytes]
        mov r15d, dword[coff_header]
        lea rax, [rdi + r15]
        imul ecx, dword[rbp - 88], 40
        mov rdx, 4294967296
        add ecx, edx
        add ecx, -40
        and ecx, -8
        cmp word[rcx + rax + 34], 0
        jne objtool_LBB19_13
        lea rdx, [rax + rcx]
        mov ebx, dword[rcx + rax + 36]
        mov esi, dword[input_size]
        mov qword[rbp - 72], rdx
        mov ecx, dword[rbp - 96]
        lea r8, [rbp - 256]
        lea r9, [rbp - 544]
        call relocation_table
        test eax, eax
        je objtool_LBB19_13
        add r15, qword[result_bytes]
        imul edi, r14d, 40
        add edi, -40
        add rdi, r15
        mov r12, rdi
        mov rsi, qword[rbp - 72]
        push 40
        pop rdx
        call memcpy
        xor eax, eax
objtool_LBB19_873:
        cmp rax, 16
        je objtool_LBB19_875
        mov rcx, r12
        mov byte[r12 + rax + 20], 0
        inc rax
        jmp objtool_LBB19_873
objtool_LBB19_875:
        test bl, bl
        js objtool_LBB19_882
        mov rax, qword[sections]
        mov r15, qword[rbp - 88]
        shl r15, 6
        mov rdi, qword[rax + r15 + 32]
        test rdi, rdi
        je objtool_LBB19_882
        mov eax, dword[rbp - 96]
        mov rcx, qword[rbp - 72]
        cmp dword[rcx + 20], eax
        jb objtool_LBB19_13
        call byte_size
        mov r14d, eax
        mov edi, eax
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB19_13
        mov rcx, r12
        mov dword[r12 + 16], r14d
        test r14d, r14d
        je objtool_LBB19_881
        mov rcx, r12
        mov dword[r12 + 20], eax
objtool_LBB19_881:
        mov edi, eax
        add rdi, qword[result_bytes]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 88]
        mov rsi, qword[rax + 8*rcx]
        mov rax, qword[sections]
        mov edx, dword[rax + r15 + 32]
        call copy_bytes
objtool_LBB19_882:
        cmp byte[all], 0
        jne objtool_LBB19_902
        mov eax, dword[rbp - 544]
        mov qword[rbp - 112], rax
        test eax, eax
        je objtool_LBB19_902
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB19_995
        test bl, bl
        js objtool_LBB19_13
        shr ebx, 24
        and ebx, 1
        mov rax, qword[rbp - 112]
        lea r13d, [rax + rbx]
        imul rdi, r13, 10
        push 2
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB19_13
        mov r14d, eax
        mov edi, eax
        add rdi, qword[result_bytes]
        mov r15d, dword[rbp - 256]
        add r15, qword[source_bytes]
        imul rax, rbx, 10
        mov rsi, r15
        sub rsi, rax
        imul edx, r13d, 10
        call memcpy
        mov dword[r12 + 24], r14d
        mov rax, qword[rbp - 72]
        movzx eax, word[rax + 32]
        mov word[r12 + 32], ax
        mov rax, qword[sections]
        mov rcx, qword[rbp - 88]
        shl rcx, 6
        add rax, rcx
        add rax, 32
        mov rcx, qword[required]
        imul rdx, qword[rbp - 112], 10
        xor esi, esi
objtool_LBB19_888:
        cmp rdx, rsi
        je objtool_LBB19_903
        mov edi, esi
        and edi, -2
        movzx r9d, word[r15 + rdi + 8]
        test r9d, r9d
        je objtool_LBB19_901
        mov r8d, dword[r15 + rdi + 4]
        push 8
        pop r10
        cmp r9d, 1
        je objtool_LBB19_897
        cmp r9d, 10
        je objtool_LBB19_895
        cmp r9d, 15
        jne objtool_LBB19_896
        test rsi, rsi
        je objtool_LBB19_13
        cmp word[r15 + rdi - 2], 14
        je objtool_LBB19_901
        jmp objtool_LBB19_13
objtool_LBB19_895:
        push 2
        pop r10
        jmp objtool_LBB19_897
objtool_LBB19_896:
        xor r10d, r10d
        cmp r9w, 12
        setne r10b
        lea r10, [r10 + 2*r10]
        inc r10
objtool_LBB19_897:
        cmp r8d, dword[rbp - 64]
        jae objtool_LBB19_13
        cmp r9w, 16
        ja objtool_LBB19_13
        mov edi, dword[r15 + rdi]
        add r10, rdi
        cmp r10, qword[rax]
        ja objtool_LBB19_13
        mov byte[rcx + r8], 1
objtool_LBB19_901:
        add rsi, 10
        jmp objtool_LBB19_888
objtool_LBB19_902:
        mov rcx, r12
        mov byte[r12 + 36], bl
        mov byte[rcx + 37], bh
        mov eax, ebx
        shr eax, 16
        mov byte[r12 + 38], al
        shr ebx, 24
        and bl, -2
        mov byte[r12 + 39], bl
objtool_LBB19_903:
        inc qword[rbp - 88]
        jmp objtool_LBB19_868
objtool_LBB19_904:
        mov rax, qword[rbp - 104]
        dec eax
        mov rcx, qword[rbp - 128]
        cmp byte[rcx + rax], 0
        jne objtool_LBB19_13
        jmp objtool_LBB19_750
objtool_LBB19_905:
        xor ecx, ecx
        mov rax, qword[rbp - 48]
        cmp rax, 20
        setne cl
        shl ecx, 16
        add ecx, -2
        mov dword[rbp - 200], ecx
        lea ecx, [rax - 1]
        mov qword[rbp - 88], rcx
        add eax, -2
        mov qword[rbp - 72], rax
        mov al, byte[all]
        mov byte[rbp - 216], al
        xor eax, eax
        mov rcx, qword[required]
        mov qword[rbp - 168], rcx
objtool_LBB19_906:
        cmp dword[rbp - 64], eax
        jbe objtool_LBB19_952
        mov ecx, eax
        mov rdx, qword[rbp - 48]
        imul ecx, edx
        add rcx, qword[rbp - 120]
        cmp rdx, 20
        jne objtool_LBB19_909
        mov esi, dword[rcx + 12]
        jmp objtool_LBB19_910
objtool_LBB19_909:
        movzx esi, word[rcx + 12]
objtool_LBB19_910:
        mov rdx, qword[rbp - 88]
        movzx edx, byte[rcx + rdx]
        mov rdi, qword[rbp - 64]
        sub edi, eax
        cmp edi, edx
        jbe objtool_LBB19_13
        cmp esi, ebx
        jb objtool_LBB19_913
        cmp esi, dword[rbp - 200]
        jb objtool_LBB19_13
objtool_LBB19_913:
        mov rdi, qword[rbp - 72]
        cmp byte[rcx + rdi], 105
        jne objtool_LBB19_922
        test esi, esi
        jne objtool_LBB19_922
        cmp dword[rcx + 8], 0
        jne objtool_LBB19_922
        cmp edx, 1
        jne objtool_LBB19_13
        mov rsi, qword[rbp - 48]
        mov esi, dword[rcx + rsi]
        cmp esi, dword[rbp - 64]
        jae objtool_LBB19_13
        cmp esi, eax
        je objtool_LBB19_13
        mov rdi, qword[rbp - 48]
        mov ecx, dword[rcx + rdi + 4]
        add ecx, -5
        cmp ecx, -4
        jb objtool_LBB19_13
        test byte[rbp - 216], 1
        jne objtool_LBB19_922
        mov rcx, qword[rbp - 168]
        mov byte[rcx + rsi], 1
objtool_LBB19_922:
        add eax, edx
        inc eax
        jmp objtool_LBB19_906
objtool_LBB19_923:
        xor eax, eax
objtool_LBB19_924:
        cmp qword[rbp - 48], rax
        je objtool_LBB19_933
        lea rcx, [additions]
        cmp dword[rax + rcx + 40], 0
        je objtool_LBB19_994
        lea rcx, [additions]
        cmp dword[rax + rcx + 32], 16
        adc dword[rbp - 208], 0
        add rax, 48
        jmp objtool_LBB19_924
objtool_LBB19_927:
        mov rax, qword[rbp - 56]
        add rax, 68
        push 1
        pop rcx
objtool_LBB19_928:
        cmp rcx, qword[rbp - 128]
        jae objtool_LBB19_996
        mov rdx, qword[rbp - 72]
        mov edx, dword[rdx + 4*rcx]
        test edx, edx
        setne sil
        test byte[rax + 5], 2
        sete dil
        cmp dil, sil
        je objtool_LBB19_13
        cmp dword[rax], 4
        jne objtool_LBB19_932
        mov esi, dword[rax + 40]
        mov rdi, qword[rbp - 72]
        cmp edx, dword[rdi + 4*rsi]
        jne objtool_LBB19_13
objtool_LBB19_932:
        inc rcx
        add rax, 64
        jmp objtool_LBB19_928
objtool_LBB19_933:
        xor eax, eax
        mov qword[rbp - 88], rax
        push 1
        pop rax
        mov r12d, eax
        mov r13d, dword[rbp - 208]
        mov ebx, eax
objtool_LBB19_934:
        cmp r12d, dword[rbp - 104]
        ja objtool_LBB19_1035
        xor r15d, r15d
objtool_LBB19_936:
        cmp qword[rbp - 48], r15
        je objtool_LBB19_941
        lea rax, [additions]
        cmp dword[r15 + rax + 40], r12d
        jne objtool_LBB19_940
        lea rax, [additions]
        mov rdi, qword[r15 + rax]
        call add_string
        test eax, eax
        js objtool_LBB19_489
        lea r10, [additions]
        mov esi, dword[r15 + r10 + 32]
        cmp esi, 16
        mov ecx, r13d
        sbb ecx, -1
        cmp esi, 16
        mov edx, ebx
        adc edx, 0
        cmp esi, 16
        mov edi, dword[r15 + r10 + 36]
        cmovae ebx, r13d
        cmp edi, 65280
        mov r8d, 65535
        cmovae edi, r8d
        mov r8, qword[rbp - 88]
        push 1
        pop r9
        cmovae r8d, r9d
        mov qword[rbp - 88], r8
        mov dword[r15 + r10 + 44], ebx
        imul r8, rbx, 24
        mov r9, qword[rbp - 224]
        sub eax, dword[r9]
        mov r9, qword[r15 + r10 + 24]
        mov dword[r14 + r8], eax
        mov byte[r14 + r8 + 4], sil
        test edi, edi
        mov eax, 65521
        cmove edi, eax
        mov byte[r14 + r8 + 5], 0
        mov word[r14 + r8 + 6], di
        mov qword[r14 + r8 + 8], r9
        and qword[r14 + r8 + 16], 0
        mov r13d, ecx
        mov ebx, edx
objtool_LBB19_940:
        add r15, 48
        jmp objtool_LBB19_936
objtool_LBB19_941:
        cmp r12d, dword[rbp - 104]
        je objtool_LBB19_951
        mov ecx, r12d
        mov rax, qword[rbp - 168]
        mov qword[rbp - 72], rcx
        mov r15d, dword[rax + 4*rcx]
        test r15d, r15d
        je objtool_LBB19_951
        imul rax, qword[rbp - 72], 24
        mov rdi, qword[rbp - 80]
        mov cl, byte[rdi + rax + 4]
        mov byte[rbp - 152], cl
        mov cl, byte[rdi + rax + 5]
        mov byte[rbp - 120], cl
        movzx ecx, word[rdi + rax + 6]
        mov dword[rbp - 128], ecx
        movups xmm0, dqword[rdi + rax + 8]
        movaps dqword[rbp - 544], xmm0
        mov esi, r12d
        call symbol_section
        test eax, eax
        je objtool_LBB19_945
        mov eax, eax
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx + 4*rax]
        cmp ecx, 65280
        mov eax, 65535
        cmovae ecx, eax
        mov dword[rbp - 128], ecx
        mov rax, qword[rbp - 88]
        push 1
        pop rcx
        cmovae eax, ecx
        mov qword[rbp - 88], rax
objtool_LBB19_945:
        mov rdi, qword[rbp - 80]
        mov esi, r12d
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB19_489
        cmp byte[rax], 0
        je objtool_LBB19_948
        mov rdi, rax
        call add_string
        jmp objtool_LBB19_949
objtool_LBB19_948:
        mov rax, qword[rbp - 224]
        mov eax, dword[rax]
objtool_LBB19_949:
        test eax, eax
        js objtool_LBB19_489
        dec r15d
        mov sil, byte[rbp - 152]
        and sil, 15
        mov ecx, r15d
        shl cl, 4
        mov rdx, qword[rbp - 224]
        sub eax, dword[rdx]
        or cl, sil
        xor edx, edx
        xor esi, esi
        test r15d, r15d
        sete dl
        mov edi, ebx
        cmovne edi, r13d
        setne sil
        add r13d, esi
        add edx, ebx
        imul rsi, rdi, 24
        mov dword[r14 + rsi], eax
        mov byte[r14 + rsi + 4], cl
        mov al, byte[rbp - 120]
        mov byte[r14 + rsi + 5], al
        mov eax, dword[rbp - 128]
        mov word[r14 + rsi + 6], ax
        movaps xmm0, dqword[rbp - 544]
        movups dqword[r14 + rsi + 8], xmm0
        mov rax, qword[rbp - 168]
        mov rcx, qword[rbp - 72]
        mov dword[rax + 4*rcx], edi
        mov ebx, edx
objtool_LBB19_951:
        inc r12d
        jmp objtool_LBB19_934
objtool_LBB19_952:
        mov al, byte[debug]
        mov byte[rbp - 248], al
        mov al, byte[unused]
        mov cl, byte[locals]
        mov byte[rbp - 130], al
        or cl, al
        mov byte[rbp - 129], cl
        mov al, byte[temporary]
        mov byte[rbp - 177], al
        mov al, byte[keep_files]
        mov byte[rbp - 224], al
        mov rax, qword[coff_index]
        mov qword[rbp - 264], rax
        xor eax, eax
        mov qword[rbp - 96], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 272], rax
        xor eax, eax
        mov qword[rbp - 160], rax
objtool_LBB19_953:
        mov rax, qword[rbp - 96]
        cmp eax, dword[rbp - 64]
        jae objtool_LBB19_1018
        mov r13, qword[rbp - 96]
        mov rax, qword[rbp - 48]
        imul r13d, eax
        add r13, qword[rbp - 120]
        cmp rax, 20
        jne objtool_LBB19_956
        mov eax, dword[r13 + 12]
        jmp objtool_LBB19_957
objtool_LBB19_956:
        movzx eax, word[r13 + 12]
objtool_LBB19_957:
        mov dword[rbp - 112], eax
        mov rax, qword[rbp - 72]
        movzx eax, byte[r13 + rax]
        mov dword[rbp - 152], eax
        mov rax, qword[rbp - 88]
        movzx eax, byte[r13 + rax]
        mov qword[rbp - 176], rax
        mov rdi, r13
        mov rsi, qword[rbp - 128]
        mov rdx, qword[rbp - 104]
        lea rcx, [rbp - 544]
        call coff_symbol
        test rax, rax
        je objtool_LBB19_13
        mov r14, rax
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB19_13
        mov r12, rax
        mov al, 1
        mov dword[rbp - 192], eax
        test byte[rbp - 216], 1
        jne objtool_LBB19_971
        test byte[rbp - 248], 1
        je objtool_LBB19_963
        cmp dword[rbp - 152], 103
        je objtool_LBB19_971
        mov eax, dword[rbp - 112]
        cmp eax, dword[rbp - 200]
        je objtool_LBB19_971
objtool_LBB19_963:
        cmp dword[rbp - 152], 2
        je objtool_LBB19_968
        cmp dword[rbp - 152], 105
        je objtool_LBB19_968
        test byte[rbp - 129], 1
        jne objtool_LBB19_971
        test byte[rbp - 177], 1
        je objtool_LBB19_968
        mov rdi, r12
        lea rsi, [objtool_L_str_230]
        call starts
        test eax, eax
        jne objtool_LBB19_971
objtool_LBB19_968:
        cmp dword[rbp - 112], 0
        sete al
        and al, byte[rbp - 130]
        cmp al, 1
        jne objtool_LBB19_970
        cmp dword[r13 + 8], 0
        sete al
        mov dword[rbp - 192], eax
        jmp objtool_LBB19_971
objtool_LBB19_970:
        mov dword[rbp - 192], 0
objtool_LBB19_971:
        mov ecx, dword[rbp - 96]
        mov rax, qword[rbp - 168]
        mov qword[rbp - 208], rcx
        mov r15b, byte[rax + rcx]
        test r15b, r15b
        sete byte[rbp - 232]
        push 4
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne byte[rbp - 240]
        je objtool_LBB19_973
        test r15b, r15b
        jne objtool_LBB19_13
objtool_LBB19_973:
        cmp dword[rbp - 152], 103
        sete al
        test byte[rbp - 224], al
        jne objtool_LBB19_975
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB19_993
objtool_LBB19_975:
        xor eax, eax
objtool_LBB19_976:
        cmp dword[rbp - 112], 0
        je objtool_LBB19_979
        cmp dword[rbp - 112], ebx
        jae objtool_LBB19_979
        mov ecx, dword[rbp - 112]
        mov rdx, qword[rbp - 264]
        cmp dword[rdx + 4*rcx], 0
        je objtool_LBB19_980
objtool_LBB19_979:
        test eax, eax
        je objtool_LBB19_981
objtool_LBB19_980:
        test r15b, r15b
        je objtool_LBB19_992
        jmp objtool_LBB19_13
objtool_LBB19_981:
        mov rdi, r14
        call reserve_name
        test eax, eax
        je objtool_LBB19_13
        cmp dword[rbp - 176], 0
        je objtool_LBB19_991
        cmp byte[rbp - 152], 103
        je objtool_LBB19_991
        cmp dword[rbp - 112], ebx
        jae objtool_LBB19_988
        cmp dword[rbp - 112], 0
        je objtool_LBB19_988
        cmp byte[rbp - 152], 3
        jne objtool_LBB19_988
        cmp byte[rbp - 176], 1
        je objtool_LBB19_991
objtool_LBB19_988:
        cmp dword[rbp - 112], 0
        jne objtool_LBB19_13
        cmp byte[rbp - 152], 105
        jne objtool_LBB19_13
        cmp dword[r13 + 8], 0
        jne objtool_LBB19_13
objtool_LBB19_991:
        mov rax, qword[rbp - 160]
        mov rcx, qword[rbp - 272]
        mov rdx, qword[rbp - 208]
        mov dword[rcx + 4*rdx], eax
        mov rcx, qword[rbp - 176]
        add eax, ecx
        inc eax
        mov qword[rbp - 160], rax
objtool_LBB19_992:
        mov rax, qword[rbp - 96]
        mov rcx, qword[rbp - 176]
        add eax, ecx
        inc eax
        mov qword[rbp - 96], rax
        jmp objtool_LBB19_953
objtool_LBB19_993:
        mov al, byte[rbp - 232]
        and al, byte[rbp - 192]
        mov cl, byte[rbp - 240]
        or cl, al
        movzx eax, cl
        jmp objtool_LBB19_976
objtool_LBB19_994:
        lea rax, [objtool_L_str_237]
        jmp objtool_LBB19_865
objtool_LBB19_995:
        lea rax, [objtool_L_str_229]
        jmp objtool_LBB19_328
objtool_LBB19_996:
        push 1
        pop rax
        mov qword[rbp - 72], rax
        mov rax, qword[prior_size]
        mov qword[rbp - 112], rax
objtool_LBB19_997:
        mov rax, qword[rbp - 72]
        cmp rax, qword[rbp - 128]
        jae objtool_LBB19_356
        mov rax, qword[rbp - 72]
        shl rax, 6
        mov rcx, qword[rbp - 56]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 4
        je objtool_LBB19_1006
        cmp ecx, 1879002115
        jne objtool_LBB19_1016
        test r13b, r13b
        jne objtool_LBB19_13
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        cmp dword[rdx + rax + 40], ecx
        jne objtool_LBB19_13
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 72]
        mov r14, qword[rcx + 8*rdx]
        mov qword[rbp - 256], r14
        mov rcx, qword[rbp - 56]
        add r14, qword[rcx + rax + 32]
objtool_LBB19_1003:
        cmp qword[rbp - 256], r14
        jae objtool_LBB19_1016
        lea rdi, [rbp - 256]
        mov rsi, r14
        call addrsig_next
        test eax, eax
        je objtool_LBB19_13
        cmp eax, dword[rbp - 104]
        jb objtool_LBB19_1003
        jmp objtool_LBB19_13
objtool_LBB19_1006:
        test r13b, r13b
        jne objtool_LBB19_13
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        cmp dword[rdx + rax + 40], ecx
        jne objtool_LBB19_13
        mov rsi, qword[rbp - 56]
        mov ecx, dword[rsi + rax + 44]
        mov rdx, rcx
        shl rdx, 6
        mov edx, dword[rsi + rdx + 4]
        cmp edx, 16
        ja objtool_LBB19_1017
        mov esi, 114946
        bt esi, edx
        jae objtool_LBB19_1017
objtool_LBB19_1010:
        mov rdx, qword[rbp - 112]
        mov rcx, qword[rdx + 8*rcx]
        mov qword[rbp - 120], rcx
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 72]
        mov rbx, qword[rcx + 8*rdx]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rcx + rax + 32]
        xor r12d, r12d
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov qword[rbp - 96], rax
objtool_LBB19_1011:
        mov r12d, r12d
        cmp qword[rbp - 96], r12
        jbe objtool_LBB19_1016
        imul r14, r12, 24
        mov r15, qword[rbx + r14 + 8]
        mov edi, r15d
        call reloc_width
        shr r15, 32
        cmp r15, qword[rbp - 104]
        jae objtool_LBB19_13
        mov rcx, qword[rbp - 120]
        sub rcx, qword[rbx + r14]
        jb objtool_LBB19_13
        inc r12d
        cmp eax, 67108864
        ja objtool_LBB19_1011
        mov eax, eax
        cmp rcx, rax
        jae objtool_LBB19_1011
        jmp objtool_LBB19_13
objtool_LBB19_1016:
        inc qword[rbp - 72]
        jmp objtool_LBB19_997
objtool_LBB19_1017:
        cmp edx, 1879048193
        je objtool_LBB19_1010
        jmp objtool_LBB19_13
objtool_LBB19_1018:
        cmp dword[stride], 0
        je objtool_LBB19_1021
        cmp dword[rbp - 160], 0
        je objtool_LBB19_1021
        lea rax, [objtool_L_str_231]
        jmp objtool_LBB19_328
objtool_LBB19_1021:
        mov rax, qword[rbp - 160]
        imul eax, dword[rbp - 48]
        mov qword[rbp - 96], rax
        lea edi, [rax + 4]
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB19_13
        mov r15d, eax
        mov rsi, qword[result_bytes]
        mov rcx, qword[rbp - 56]
        mov ebx, eax
        mov byte[rsi + rcx], bl
        mov byte[rsi + rcx + 1], bh
        shr eax, 16
        mov byte[rsi + rcx + 2], al
        mov eax, r15d
        shr eax, 24
        mov byte[rsi + rcx + 3], al
        mov rdx, qword[rbp - 160]
        mov byte[rsi + rcx + 4], dl
        mov byte[rsi + rcx + 5], dh
        mov eax, edx
        shr eax, 16
        mov byte[rsi + rcx + 6], al
        mov eax, edx
        shr eax, 24
        mov r12, rsi
        mov byte[rsi + rcx + 7], al
        mov rax, qword[rbp - 96]
        add eax, r15d
        mov qword[rbp - 96], rax
        push 1
        pop r13
        mov ebx, dword[original_count]
objtool_LBB19_1023:
        mov eax, ebx
        cmp r13, rax
        jae objtool_LBB19_1140
        mov rax, qword[coff_index]
        mov eax, dword[rax + 4*r13]
        test eax, eax
        je objtool_LBB19_1034
        mov ecx, dword[coff_header]
        add r12, rcx
        imul r14d, eax, 40
        add r14d, -40
        add r14, r12
        mov edi, r13d
        call prefix_for
        mov rcx, qword[names]
        mov rdx, qword[rcx + 8*r13]
        mov rdi, r14
        mov rsi, rax
        mov rcx, qword[rbp - 96]
        push 1
        pop r8
        call coff_put_name
        test eax, eax
        je objtool_LBB19_13
        mov ebx, dword[original_count]
        mov rdi, qword[result_bytes]
        mov esi, dword[used]
        mov ecx, dword[coff_header]
        add ecx, dword[rbp - 144]
        mov r12, rdi
        mov rdx, r14
        lea r8, [rbp - 544]
        lea r9, [rbp - 256]
        call relocation_table
        test eax, eax
        je objtool_LBB19_13
        mov edx, dword[rbp - 256]
        mov eax, dword[rbp - 544]
        mov rcx, r12
        add rax, r12
        mov rcx, qword[sym_index]
        imul rdx, rdx, 10
        xor esi, esi
objtool_LBB19_1028:
        cmp rdx, rsi
        je objtool_LBB19_1034
        mov edi, esi
        and edi, -2
        movzx r8d, word[rax + rdi + 8]
        test r8d, r8d
        je objtool_LBB19_1033
        cmp r8d, 15
        je objtool_LBB19_1033
        mov r8d, dword[rax + rdi + 4]
        mov r8d, dword[rcx + 4*r8]
        cmp r8d, dword[rbp - 160]
        jae objtool_LBB19_13
        mov dword[rax + rdi + 4], r8d
objtool_LBB19_1033:
        add rsi, 10
        jmp objtool_LBB19_1028
objtool_LBB19_1034:
        inc r13
        jmp objtool_LBB19_1023
objtool_LBB19_1035:
        mov eax, dword[used]
        mov rcx, qword[rbp - 224]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 232]
        mov qword[rcx + rdx + 32], rax
        imul eax, r13d, 24
        mov rdx, qword[rbp - 112]
        shl rdx, 6
        mov qword[rcx + rdx + 32], rax
        mov eax, dword[rbp - 208]
        mov dword[rcx + rdx + 44], eax
        cmp dword[rbp - 88], 0
        je objtool_LBB19_1039
        mov eax, dword[shndx]
        test rax, rax
        je objtool_LBB19_489
        mov rcx, qword[rbp - 144]
        cmp ecx, dword[sec_count]
        jae objtool_LBB19_489
        mov rcx, qword[rbp - 144]
        mov rdi, qword[rbp - 64]
        mov dword[rdi + 4*rax], ecx
        mov eax, ecx
        inc ecx
        shl rax, 6
        mov edx, r13d
        shl rdx, 2
        mov rsi, qword[rbp - 96]
        mov esi, dword[rdi + 4*rsi]
        mov rdi, 77309411328
        mov r8, qword[rbp - 56]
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
objtool_LBB19_1039:
        cmp dword[stride], 0
        je objtool_LBB19_1044
        cmp dword[input_format], 1
        je objtool_LBB19_1044
        mov rax, qword[new_index]
        mov rcx, qword[rbp - 96]
        mov ecx, dword[rax + 4*rcx]
        mov rdx, qword[new_sections]
        mov qword[rbp - 72], rdx
        test rcx, rcx
        je objtool_LBB19_1045
        shl rcx, 6
        mov rdx, qword[rbp - 72]
        cmp qword[rdx + rcx + 32], 25
        jb objtool_LBB19_1045
        lea rax, [objtool_L_str_231]
objtool_LBB19_770:
        mov qword[transform_error], rax
        jmp objtool_LBB19_489
objtool_LBB19_1044:
        mov rax, qword[new_sections]
        mov qword[rbp - 72], rax
        mov rax, qword[new_index]
objtool_LBB19_1045:
        mov ecx, dword[shstrings]
        mov ebx, dword[rax + 4*rcx]
        cmp ecx, dword[strtab]
        jne objtool_LBB19_1047
        mov rcx, qword[rbp - 96]
        cmp dword[rax + 4*rcx], 0
        jne objtool_LBB19_1048
objtool_LBB19_1047:
        mov eax, dword[used]
        mov rcx, rbx
        shl rcx, 6
        mov rdx, qword[rbp - 72]
        mov qword[rdx + rcx + 24], rax
        lea rdi, [objtool_L_str_202]
        call add_string
        test eax, eax
        js objtool_LBB19_489
objtool_LBB19_1048:
        shl rbx, 6
        mov rax, qword[rbp - 72]
        mov qword[rbp - 96], rbx
        add rax, rbx
        add rax, 24
        mov qword[rbp - 48], rax
        push 1
        pop r15
        mov eax, dword[sec_count]
        mov dword[rbp - 56], eax
objtool_LBB19_1049:
        mov eax, dword[rbp - 56]
        cmp r15, rax
        jae objtool_LBB19_1073
        mov rax, qword[new_index]
        mov eax, dword[rax + 4*r15]
        mov qword[rbp - 64], rax
        test rax, rax
        je objtool_LBB19_1066
        mov r14, qword[sections]
        mov rax, r15
        shl rax, 6
        cmp dword[r14 + rax + 4], 4
        mov r13d, r15d
        jne objtool_LBB19_1053
        mov r13d, dword[r14 + rax + 44]
objtool_LBB19_1053:
        mov edi, r13d
        call prefix_for
        mov r12, rax
        mov eax, r13d
        cmp r15, rax
        jne objtool_LBB19_1055
objtool_LBB19_1054:
        mov r14, qword[names]
        mov rsi, qword[r14 + 8*r15]
        mov rdi, r12
        call add_prefixed
        mov dword[rbp - 88], eax
        jmp objtool_LBB19_1062
objtool_LBB19_1055:
        mov rbx, rax
        test r12, r12
        je objtool_LBB19_1057
        cmp byte[r12], 0
        jne objtool_LBB19_1060
objtool_LBB19_1057:
        mov rax, qword[payload]
        mov ecx, dword[shstrings]
        mov r13, qword[rax + 8*rcx]
        mov rax, rbx
        shl rax, 6
        mov r14d, dword[r14 + rax]
        cmp byte[decompress], 1
        jne objtool_LBB19_1059
        lea rdi, [r14 + r13]
        lea rsi, [objtool_L_str_210]
        call starts
        test eax, eax
        jne objtool_LBB19_1060
objtool_LBB19_1059:
        add r13, r14
        push 2
        pop rdi
        mov rsi, r13
        call find_rule
        test rax, rax
        je objtool_LBB19_1054
objtool_LBB19_1060:
        push 5
        pop rdi
        push 1
        pop rsi
        call reserve
        mov dword[rbp - 88], eax
        test eax, eax
        js objtool_LBB19_489
        mov eax, dword[sec_count]
        mov dword[rbp - 56], eax
        mov edi, dword[rbp - 88]
        add rdi, qword[result_bytes]
        lea rsi, [objtool_L_str_233]
        push 5
        pop rdx
        call memcpy
        mov r14, qword[names]
        mov rsi, qword[r14 + 8*rbx]
        mov rdi, r12
        call add_prefixed
objtool_LBB19_1062:
        test eax, eax
        js objtool_LBB19_489
        mov eax, dword[original_count]
        cmp r15, rax
        jae objtool_LBB19_1067
        mov rax, qword[new_sections]
        mov qword[rbp - 80], rax
objtool_LBB19_1065:
        mov rax, qword[rbp - 48]
        mov ecx, dword[rbp - 88]
        sub ecx, dword[rax]
        mov rax, qword[rbp - 64]
        shl rax, 6
        mov rdx, qword[rbp - 80]
        mov dword[rdx + rax], ecx
objtool_LBB19_1066:
        inc r15
        jmp objtool_LBB19_1049
objtool_LBB19_1067:
        mov eax, dword[shndx]
        cmp r15, rax
        je objtool_LBB19_1070
        mov rcx, qword[new_index]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB19_1070
        mov rdi, qword[r14 + 8*r15]
        mov rsi, qword[r14 + 8*rax]
        call same
        test eax, eax
        jne objtool_LBB19_489
objtool_LBB19_1070:
        mov r12, qword[result_bytes]
        mov rax, qword[new_sections]
        mov qword[rbp - 80], rax
        lea r13, [rax + 64]
        xor ebx, ebx
objtool_LBB19_1071:
        inc rbx
        cmp rbx, qword[rbp - 64]
        jae objtool_LBB19_1065
        mov rdi, qword[r14 + 8*r15]
        mov rax, qword[rbp - 48]
        mov rax, qword[rax]
        add rax, r12
        mov esi, dword[r13]
        add r13, 64
        add rsi, rax
        call same
        test eax, eax
        je objtool_LBB19_1071
        jmp objtool_LBB19_489
objtool_LBB19_1073:
        mov eax, dword[used]
        mov rcx, qword[rbp - 48]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 96]
        mov qword[rcx + rdx + 32], rax
        push 1
        pop rax
        mov qword[rbp - 48], rax
objtool_LBB19_1074:
        mov eax, dword[rbp - 56]
        cmp qword[rbp - 48], rax
        jae objtool_LBB19_1134
        mov rax, qword[new_index]
        mov rcx, qword[rbp - 48]
        mov ebx, dword[rax + 4*rcx]
        test rbx, rbx
        je objtool_LBB19_1086
        mov eax, dword[strtab]
        cmp qword[rbp - 48], rax
        je objtool_LBB19_1086
        mov eax, dword[shstrings]
        cmp qword[rbp - 48], rax
        je objtool_LBB19_1086
        mov r15, qword[new_sections]
        shl rbx, 6
        mov eax, dword[r15 + rbx + 4]
        cmp eax, 8
        je objtool_LBB19_1081
        mov edi, 0
        cmp eax, 1879002115
        je objtool_LBB19_1082
        mov rdi, qword[r15 + rbx + 32]
        jmp objtool_LBB19_1082
objtool_LBB19_1081:
        xor edi, edi
objtool_LBB19_1082:
        mov rsi, qword[r15 + rbx + 48]
        call reserve
        test eax, eax
        js objtool_LBB19_489
        mov r14d, eax
        mov eax, eax
        mov qword[r15 + rbx + 24], rax
        add rax, qword[result_bytes]
        mov qword[rbp - 64], rax
        mov eax, dword[symtab]
        cmp qword[rbp - 48], rax
        jne objtool_LBB19_1087
        mov rsi, qword[new_symbols]
objtool_LBB19_1085:
        mov rdx, qword[r15 + rbx + 32]
        mov rdi, qword[rbp - 64]
        call memcpy
objtool_LBB19_1086:
        inc qword[rbp - 48]
        mov eax, dword[sec_count]
        mov dword[rbp - 56], eax
        jmp objtool_LBB19_1074
objtool_LBB19_1087:
        mov ecx, dword[shndx]
        cmp qword[rbp - 48], rcx
        jne objtool_LBB19_1091
        mov rcx, qword[r15 + rbx + 32]
        xor edx, edx
objtool_LBB19_1089:
        cmp rcx, rdx
        je objtool_LBB19_1097
        mov rsi, qword[rbp - 64]
        mov byte[rsi + rdx], 0
        inc rdx
        jmp objtool_LBB19_1089
objtool_LBB19_1091:
        lea rax, [r15 + rbx]
        add rax, 4
        mov eax, dword[rax]
        cmp eax, 1879002115
        je objtool_LBB19_1108
        cmp eax, 17
        je objtool_LBB19_1115
        cmp eax, 4
        jne objtool_LBB19_1121
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov r14, qword[rax + 8*rcx]
        add rbx, r15
        add rbx, 32
        xor r15d, r15d
        mov r13, qword[sym_index]
        xor eax, eax
objtool_LBB19_1095:
        mov r12d, eax
        mov rax, qword[rbx]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r12
        jbe objtool_LBB19_1086
        imul rax, r12, 24
        movups xmm0, dqword[r14 + rax]
        movaps dqword[rbp - 544], xmm0
        mov rax, qword[r14 + rax + 16]
        mov qword[rbp - 528], rax
        mov rax, qword[rbp - 536]
        shr rax, 32
        mov eax, dword[r13 + 4*rax]
        mov dword[rbp - 532], eax
        mov edi, r15d
        add rdi, qword[rbp - 64]
        lea rsi, [rbp - 544]
        push 24
        pop rdx
        call memcpy
        lea eax, [r12 + 1]
        add r15d, 24
        jmp objtool_LBB19_1095
objtool_LBB19_1097:
        mov rcx, qword[payload]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 56], rax
        mov ebx, dword[symcount]
        mov r14, qword[sym_index]
        mov r12, qword[new_symbols]
        mov rax, qword[new_index]
        mov qword[rbp - 88], rax
        push 1
        pop r15
objtool_LBB19_1098:
        cmp r15, rbx
        jae objtool_LBB19_1103
        mov r13d, dword[r14 + 4*r15]
        test r13, r13
        je objtool_LBB19_1102
        imul rax, r13, 24
        cmp word[r12 + rax + 6], -1
        jne objtool_LBB19_1102
        shl r13d, 2
        mov rdi, qword[rbp - 56]
        mov esi, r15d
        call symbol_section
        mov eax, eax
        mov rcx, qword[rbp - 88]
        mov eax, dword[rcx + 4*rax]
        mov rcx, qword[rbp - 64]
        mov dword[rcx + r13], eax
objtool_LBB19_1102:
        inc r15
        jmp objtool_LBB19_1098
objtool_LBB19_1103:
        mov eax, dword[add_count]
        imul rax, rax, 48
        xor ecx, ecx
objtool_LBB19_1104:
        cmp rax, rcx
        je objtool_LBB19_1086
        lea rdx, [additions]
        mov edx, dword[rcx + rdx + 36]
        cmp edx, 65280
        jb objtool_LBB19_1107
        lea rsi, [additions]
        mov esi, dword[rcx + rsi + 44]
        shl esi, 2
        mov rdi, qword[rbp - 64]
        mov dword[rdi + rsi], edx
objtool_LBB19_1107:
        add rcx, 48
        jmp objtool_LBB19_1104
objtool_LBB19_1108:
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 544], rax
        add rbx, r15
        add rbx, 32
        mov r13, qword[rbx]
        add r13, rax
objtool_LBB19_1109:
        cmp rax, r13
        jae objtool_LBB19_1133
        mov r15, qword[sym_index]
        lea rdi, [rbp - 544]
        mov rsi, r13
        call addrsig_next
        mov eax, eax
        mov r15d, dword[r15 + 4*rax]
objtool_LBB19_1111:
        test r15d, r15d
        je objtool_LBB19_1114
        push 1
        pop rdi
        mov rsi, rdi
        call reserve
        test eax, eax
        js objtool_LBB19_489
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
        jmp objtool_LBB19_1111
objtool_LBB19_1114:
        mov rax, qword[rbp - 544]
        jmp objtool_LBB19_1109
objtool_LBB19_1115:
        mov rax, qword[sym_index]
        mov ecx, dword[r15 + rbx + 44]
        mov eax, dword[rax + 4*rcx]
        mov dword[r15 + rbx + 44], eax
        test eax, eax
        je objtool_LBB19_489
        mov r14, qword[payload]
        mov r12, qword[rbp - 48]
        mov rsi, qword[r14 + 8*r12]
        mov rdi, qword[rbp - 64]
        push 4
        pop rdx
        call memcpy
        mov rax, qword[sections]
        mov rcx, r12
        shl rcx, 6
        add rax, rcx
        add rax, 32
        mov rcx, qword[new_index]
        push 4
        pop rsi
        mov edx, esi
objtool_LBB19_1117:
        mov esi, esi
        mov edi, edx
        cmp qword[rax], rsi
        jbe objtool_LBB19_1130
        mov r8, qword[rbp - 48]
        mov r8, qword[r14 + 8*r8]
        mov r8d, dword[r8 + rsi]
        mov r8d, dword[rcx + 4*r8]
        test r8d, r8d
        je objtool_LBB19_1120
        mov r9, qword[rbp - 64]
        mov dword[r9 + rdi], r8d
        add edx, 4
objtool_LBB19_1120:
        add esi, 4
        jmp objtool_LBB19_1117
objtool_LBB19_1121:
        cmp dword[reverse_group], 0
        jne objtool_LBB19_1124
        cmp dword[stride], 0
        jne objtool_LBB19_1124
        test byte[padding], 1
        je objtool_LBB19_1131
objtool_LBB19_1124:
        cmp eax, 1
        jne objtool_LBB19_1131
        mov ecx, dword[original_count]
        cmp qword[rbp - 48], rcx
        jae objtool_LBB19_1131
        mov rax, qword[payload]
        mov r14, qword[rbp - 48]
        mov rsi, qword[rax + 8*r14]
        mov rax, qword[sections]
        shl r14, 6
        mov edx, dword[rax + r14 + 32]
        mov rdi, qword[rbp - 64]
        call copy_bytes
        mov rax, qword[sections]
        mov edi, dword[rax + r14 + 32]
        call byte_size
        mov eax, eax
        mov rcx, qword[r15 + rbx + 32]
        cmp rcx, rax
        jbe objtool_LBB19_1086
        mov dl, byte[gap_byte]
objtool_LBB19_1128:
        cmp rcx, rax
        je objtool_LBB19_1086
        mov rsi, qword[rbp - 64]
        mov byte[rsi + rax], dl
        inc rax
        jmp objtool_LBB19_1128
objtool_LBB19_1130:
        cmp qword[r15 + rbx + 32], rdi
        je objtool_LBB19_1086
        jmp objtool_LBB19_489
objtool_LBB19_1131:
        cmp eax, 8
        je objtool_LBB19_1086
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rax + 8*rcx]
        jmp objtool_LBB19_1085
objtool_LBB19_1133:
        mov eax, dword[used]
        sub eax, r14d
        mov qword[rbx], rax
        jmp objtool_LBB19_1086
objtool_LBB19_1134:
        mov r14, qword[rbp - 144]
        shl r14d, 6
        push 8
        pop rsi
        mov rdi, r14
        call reserve
        test eax, eax
        js objtool_LBB19_489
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
        jne objtool_LBB19_1137
        mov dword[r12 + 40], eax
objtool_LBB19_1137:
        xor eax, eax
        mov rcx, qword[rbp - 144]
        cmp ecx, 65280
        cmovb eax, ecx
        mov word[hdr+60], ax
        test ax, ax
        jne objtool_LBB19_1139
        mov eax, dword[rbp - 144]
        mov qword[r12 + 32], rax
objtool_LBB19_1139:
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
        jmp objtool_LBB19_382
objtool_LBB19_1140:
        mov eax, r15d
        mov qword[rbp - 200], rax
        xor ebx, ebx
objtool_LBB19_1141:
        cmp ebx, dword[rbp - 64]
        jae objtool_LBB19_1174
        mov r14d, ebx
        mov rax, qword[rbp - 48]
        imul r14d, eax
        add r14, qword[rbp - 120]
        cmp rax, 20
        jne objtool_LBB19_1144
        mov eax, dword[r14 + 12]
        jmp objtool_LBB19_1145
objtool_LBB19_1144:
        movzx eax, word[r14 + 12]
objtool_LBB19_1145:
        mov dword[rbp - 112], eax
        mov rax, qword[rbp - 88]
        movzx eax, byte[r14 + rax]
        mov qword[rbp - 56], rax
        mov rax, qword[sym_index]
        mov ecx, ebx
        mov r13d, dword[rax + 4*rcx]
        cmp r13d, dword[rbp - 160]
        jae objtool_LBB19_1171
        mov rax, qword[rbp - 72]
        mov r12b, byte[r14 + rax]
        mov rax, qword[result_bytes]
        add rax, qword[rbp - 200]
        mov rcx, qword[rbp - 48]
        imul r13d, ecx
        add r13, rax
        mov r15, qword[rbp - 56]
        lea edx, [r15 + 1]
        imul edx, ecx
        mov rdi, r13
        mov rsi, r14
        call memcpy
        mov rdi, r14
        mov rsi, qword[rbp - 128]
        mov rdx, qword[rbp - 104]
        lea rcx, [rbp - 544]
        call coff_symbol
        mov r14, rax
        mov rdi, rax
        call output_name
        mov qword[rbp - 144], rax
        test r15d, r15d
        setne al
        mov r15d, r12d
        cmp r12b, 3
        sete cl
        and cl, al
        mov r12d, dword[rbp - 112]
        mov byte[rbp - 152], cl
        cmp cl, 1
        jne objtool_LBB19_1149
        cmp qword[symbol_prefix], 0
        jne objtool_LBB19_1149
        push 6
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        je objtool_LBB19_1172
objtool_LBB19_1149:
        xor esi, esi
objtool_LBB19_1150:
        cmp qword[rbp - 144], 0
        je objtool_LBB19_13
        mov rdi, r13
        mov rdx, qword[rbp - 144]
        mov rcx, qword[rbp - 96]
        xor r8d, r8d
        call coff_put_name
        test eax, eax
        je objtool_LBB19_13
        cmp byte[rbp - 56], 0
        je objtool_LBB19_1156
        cmp r15b, 105
        jne objtool_LBB19_1156
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 48]
        mov ecx, dword[r13 + rcx]
        mov eax, dword[rax + 4*rcx]
        cmp eax, dword[rbp - 160]
        jae objtool_LBB19_13
        mov rcx, qword[rbp - 48]
        mov dword[r13 + rcx], eax
objtool_LBB19_1156:
        cmp dword[rbp - 112], 0
        je objtool_LBB19_1171
        mov ecx, dword[original_count]
        cmp dword[rbp - 112], ecx
        jae objtool_LBB19_1171
        mov rax, qword[coff_index]
        mov edx, dword[rax + 4*r12]
        cmp dword[rbp - 48], 20
        jne objtool_LBB19_1160
        mov esi, edx
        shr esi, 16
        mov byte[r13 + 14], sil
        mov esi, edx
        shr esi, 24
        mov byte[r13 + 15], sil
objtool_LBB19_1160:
        mov word[r13 + 12], dx
        cmp byte[rbp - 152], 0
        je objtool_LBB19_1171
        mov edx, dword[coff_header]
        add rdx, qword[result_bytes]
        imul esi, dword[rax + 4*r12], 40
        add esi, -40
        movzx edx, word[rsi + rdx + 32]
        mov rsi, qword[rbp - 48]
        mov word[r13 + rsi + 4], dx
        movzx edx, word[r13 + rsi + 12]
        cmp rsi, 20
        jne objtool_LBB19_1163
        mov rsi, qword[rbp - 48]
        movzx esi, word[r13 + rsi + 16]
        shl esi, 16
        or edx, esi
objtool_LBB19_1163:
        mov rsi, qword[rbp - 48]
        mov sil, byte[r13 + rsi + 14]
        cmp sil, 5
        je objtool_LBB19_1165
        cmp edx, dword[rbp - 112]
        jne objtool_LBB19_1171
objtool_LBB19_1165:
        test edx, edx
        je objtool_LBB19_13
        cmp edx, ecx
        jae objtool_LBB19_13
        cmp edx, dword[rbp - 112]
        sete dil
        cmp sil, 5
        sete sil
        mov ecx, edx
        mov edx, dword[rax + 4*rcx]
        test edx, edx
        je objtool_LBB19_13
        and sil, dil
        jne objtool_LBB19_13
        mov rsi, qword[rbp - 48]
        mov word[r13 + rsi + 12], dx
        cmp rsi, 20
        jne objtool_LBB19_1171
        movzx eax, word[rax + 4*rcx + 2]
        mov rcx, qword[rbp - 48]
        mov word[r13 + rcx + 16], ax
objtool_LBB19_1171:
        mov rax, qword[rbp - 56]
        add ebx, eax
        inc ebx
        jmp objtool_LBB19_1141
objtool_LBB19_1172:
        mov rax, qword[coff_original]
        mov rsi, qword[rax + 8*r12]
        mov rdi, r14
        call same
        test eax, eax
        je objtool_LBB19_1149
        mov rax, qword[names]
        mov rax, qword[rax + 8*r12]
        mov qword[rbp - 144], rax
        mov edi, dword[rbp - 112]
        call prefix_for
        mov rsi, rax
        jmp objtool_LBB19_1150
objtool_LBB19_1174:
        mov rax, qword[result_bytes]
        mov rsi, qword[rbp - 96]
        mov ecx, esi
        mov edx, dword[used]
        sub edx, esi
        mov dword[rax + rcx], edx
        jmp objtool_LBB19_382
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
        jne objtool_LBB20_7
        xor r12d, r12d
        mov r15d, 16384
objtool_LBB20_2:
        mov r13d, ebx
        sub r13d, r12d
        jbe objtool_LBB20_5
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
        je objtool_LBB20_2
        jmp objtool_LBB20_4
objtool_LBB20_5:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call object_call
        test rax, rax
        je objtool_LBB20_6
objtool_LBB20_4:
        xor r15d, r15d
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call object_call
objtool_LBB20_7:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB20_6:
        push 1
        pop r15
        jmp objtool_LBB20_7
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
        jne objtool_LBB21_2
        push 1
        pop rax
        jmp objtool_LBB21_3
objtool_LBB21_2:
        mov rcx, rax
        mov rdx, qword[rbp - 56]
        and edx, 17
        xor eax, eax
        or rcx, rdx
        sete al
objtool_LBB21_3:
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
        je objtool_LBB22_6
        cmp byte[r14 + 1], 58
        jne objtool_LBB22_5
        xor r15d, r15d
        cmp al, 48
        je objtool_LBB22_4
        mov byte[rbx], al
        mov byte[rbx + 1], 58
        push 2
        pop r15
objtool_LBB22_4:
        add r14, 2
        jmp objtool_LBB22_12
objtool_LBB22_5:
        xor r15d, r15d
        cmp al, 47
        je objtool_LBB22_12
objtool_LBB22_6:
        cmp byte[obj_cwd], 0
        jne objtool_LBB22_8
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
        jle objtool_LBB22_37
objtool_LBB22_8:
        lea r15, [obj_cwd]
        lea rsi, [objtool_L_str_146]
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
objtool_LBB22_9:
        sub rax, 1
        jb objtool_LBB22_10
        dec r15d
        cmp byte[rbx + r12 - 1], 47
        mov r12, rax
        je objtool_LBB22_9
        jmp objtool_LBB22_12
objtool_LBB22_10:
        xor r15d, r15d
objtool_LBB22_12:
        mov rdx, r14
objtool_LBB22_13:
        mov r14, rdx
objtool_LBB22_14:
        movzx ecx, byte[r14]
        cmp ecx, 47
        jne objtool_LBB22_15
        inc r14
        jmp objtool_LBB22_14
objtool_LBB22_15:
        mov eax, r15d
        test ecx, ecx
        je objtool_LBB22_34
        xor r12d, r12d
        mov edx, ecx
objtool_LBB22_17:
        test dl, dl
        je objtool_LBB22_20
        movzx edx, dl
        cmp edx, 47
        je objtool_LBB22_20
        mov dl, byte[r14 + r12 + 1]
        inc r12
        jmp objtool_LBB22_17
objtool_LBB22_20:
        cmp r12d, 1
        jne objtool_LBB22_21
        lea rdx, [r14 + r12]
        cmp cl, 46
        je objtool_LBB22_13
        jmp objtool_LBB22_30
objtool_LBB22_21:
        cmp r12d, 2
        jne objtool_LBB22_30
        cmp cl, 46
        jne objtool_LBB22_30
        cmp byte[r14 + 1], 46
        jne objtool_LBB22_30
objtool_LBB22_24:
        test rax, rax
        je objtool_LBB22_25
        dec rax
        mov ecx, eax
        movzx ecx, byte[rbx + rcx]
        cmp ecx, 58
        je objtool_LBB22_28
        cmp ecx, 47
        jne objtool_LBB22_24
objtool_LBB22_28:
        lea r15d, [rax + 1]
        cmp cl, 47
        cmove r15d, eax
        jmp objtool_LBB22_33
objtool_LBB22_30:
        lea ecx, [r15 + r12]
        add ecx, -4095
        cmp ecx, -4096
        jb objtool_LBB22_31
        lea edi, [r15 + 1]
        mov byte[rbx + rax], 47
        add rdi, rbx
        mov edx, r12d
        mov rsi, r14
        call memcpy
        add r15d, r12d
        inc r15d
objtool_LBB22_33:
        add r14, r12
        jmp objtool_LBB22_12
objtool_LBB22_25:
        xor r15d, r15d
        jmp objtool_LBB22_33
objtool_LBB22_34:
        xor ecx, ecx
objtool_LBB22_35:
        cmp rax, rcx
        je objtool_LBB22_36
        mov dl, byte[rbx + rcx]
        lea esi, [rdx - 97]
        cmp sil, 25
        ja objtool_LBB22_40
        add dl, -32
        mov byte[rbx + rcx], dl
objtool_LBB22_40:
        inc rcx
        jmp objtool_LBB22_35
objtool_LBB22_36:
        mov byte[rbx + rax], 0
        xor r12d, r12d
        test r15d, r15d
        setne r12b
objtool_LBB22_37:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB22_31:
        xor r12d, r12d
        jmp objtool_LBB22_37
distinct:
        push rbp
        mov rbp, rsp
        lea rsi, [path_b]
        call normalize
        test eax, eax
        je objtool_LBB23_1
        lea rdi, [path_a]
        lea rsi, [path_b]
        call same
        xor eax, 1
        jmp objtool_LBB23_3
objtool_LBB23_1:
        xor eax, eax
objtool_LBB23_3:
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
        je objtool_LBB24_1
        cmp r14, r15
        je objtool_LBB24_7
        push 48
        pop rdx
        mov rdi, r14
        mov rsi, r15
        call memcpy
        jmp objtool_LBB24_7
objtool_LBB24_1:
        xor eax, eax
objtool_LBB24_2:
        cmp rax, 48
        je objtool_LBB24_4
        mov byte[r14 + rax], 32
        inc rax
        jmp objtool_LBB24_2
objtool_LBB24_4:
        mov byte[r14], 47
objtool_LBB24_7:
        test r15, r15
        je objtool_LBB24_9
        test byte[deterministic], 1
        je objtool_LBB24_13
objtool_LBB24_9:
        xor eax, eax
objtool_LBB24_10:
        cmp rax, 32
        je objtool_LBB24_12
        mov byte[r14 + rax + 16], 32
        inc rax
        jmp objtool_LBB24_10
objtool_LBB24_12:
        mov al, 48
        mov byte[r14 + 34], al
        mov byte[r14 + 28], al
        mov byte[r14 + 16], al
        lea rdi, [r14 + 40]
        lea rsi, [objtool_L_str_161]
        push 6
        pop rdx
        call memcpy
objtool_LBB24_13:
        lea rdi, [r14 + 48]
        xor eax, eax
objtool_LBB24_14:
        cmp rax, 10
        je objtool_LBB24_16
        mov byte[rdi + rax], 32
        inc rax
        jmp objtool_LBB24_14
objtool_LBB24_16:
        mov word[r14 + 58], 2656
        test bl, 1
        je objtool_LBB24_18
        lea eax, [rbx + 60]
        mov byte[r14 + rax], 10
objtool_LBB24_18:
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
        jb objtool_LBB25_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[source_bytes]
        cmp dword[rcx], -65536
        jne objtool_LBB25_3
        xor eax, eax
        cmp word[rcx + 4], 2
        setae al
objtool_LBB25_3:
        pop rbp
objtool_LBB25_4:
        ret
ar_decimal:
        push rbp
        mov rbp, rsp
        push 1
        pop r8
        push 10
        pop rcx
        mov eax, esi
objtool_LBB26_1:
        cmp eax, 9
        jbe objtool_LBB26_2
        inc r8d
        xor edx, edx
        div ecx
        jmp objtool_LBB26_1
objtool_LBB26_2:
        mov r8d, r8d
        mov r9, r8
objtool_LBB26_3:
        sub r9, 1
        jb objtool_LBB26_5
        mov eax, esi
        xor edx, edx
        div ecx
        or dl, 48
        mov byte[rdi + r8 - 1], dl
        mov r8, r9
        mov esi, eax
        jmp objtool_LBB26_3
objtool_LBB26_5:
        pop rbp
        ret
ar_number:
        push rbp
        mov rbp, rsp
        mov eax, edx
        mov esi, esi
        xor r8d, r8d
        xor r9d, r9d
objtool_LBB27_1:
        cmp rsi, r8
        je objtool_LBB27_4
        movzx r10d, byte[rdi + r8]
        lea r11d, [r10 - 48]
        cmp r11d, edx
        jae objtool_LBB27_5
        imul r9, rax
        inc r8
        add r9, r10
        add r9, -48
        jmp objtool_LBB27_1
objtool_LBB27_4:
        mov r8d, esi
objtool_LBB27_5:
        test rcx, rcx
        je objtool_LBB27_9
        xor eax, eax
        test r8d, r8d
        je objtool_LBB27_13
        cmp r9, 67108864
        ja objtool_LBB27_13
        mov dword[rcx], r9d
objtool_LBB27_9:
        mov ecx, r8d
        push 1
        pop rax
objtool_LBB27_10:
        cmp rcx, rsi
        jae objtool_LBB27_13
        cmp byte[rdi + rcx], 32
        lea rcx, [rcx + 1]
        je objtool_LBB27_10
        xor eax, eax
objtool_LBB27_13:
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
        jne objtool_LBB28_1
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp starts
objtool_LBB28_1:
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
        jb objtool_LBB29_11
        mov ecx, esi
        movzx edx, byte[rdi + rcx - 1]
        cmp edx, 32
        je objtool_LBB29_11
        cmp edx, 46
        je objtool_LBB29_11
        xor edx, edx
        mov rax, 35184372090881
objtool_LBB29_4:
        cmp rcx, rdx
        je objtool_LBB29_10
        mov sil, byte[rdi + rdx]
        cmp sil, 32
        jb objtool_LBB29_10
        movzx esi, sil
        lea r8d, [rsi - 47]
        cmp r8d, 45
        ja objtool_LBB29_7
        bt rax, r8
        jb objtool_LBB29_10
objtool_LBB29_7:
        cmp esi, 127
        je objtool_LBB29_10
        inc rdx
        jmp objtool_LBB29_4
objtool_LBB29_10:
        xor eax, eax
        cmp rdx, rcx
        setae al
objtool_LBB29_11:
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
        jb objtool_LBB30_18
        mov ebx, edi
        mov rdi, qword[archive]
        mov qword[rbp - 64], rdi
        mov esi, r14d
        mov edx, ebx
        call ar_read
        sub r12d, eax
        jb objtool_LBB30_18
        mov ecx, eax
        xor r13d, r13d
        xor edx, edx
        div r15d
        test edx, edx
        je objtool_LBB30_3
objtool_LBB30_18:
        mov eax, r13d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB30_3:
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
        jb objtool_LBB30_18
        cmp eax, 7
        ja objtool_LBB30_18
        mov eax, r15d
        mov rcx, qword[rbp - 64]
        add rcx, rax
        mov qword[rbp - 64], rcx
        mov rdx, qword[rbp - 56]
        add rdx, rcx
        test esi, esi
        je objtool_LBB30_7
        lea eax, [rsi - 1]
        cmp byte[rdx + rax], 0
        jne objtool_LBB30_18
objtool_LBB30_7:
        mov eax, esi
        mov ecx, r12d
objtool_LBB30_8:
        cmp rax, rcx
        jae objtool_LBB30_9
        cmp byte[rdx + rax], 0
        lea rax, [rax + 1]
        je objtool_LBB30_8
        jmp objtool_LBB30_18
objtool_LBB30_9:
        mov qword[rbp - 72], rsi
        mov qword[rbp - 56], rdx
        xor ecx, ecx
objtool_LBB30_10:
        mov r12d, ecx
        cmp ecx, dword[rbp - 44]
        jae objtool_LBB30_16
        mov r13d, r12d
        mov rax, qword[rbp - 80]
        lea rdi, [rax + r13]
        mov esi, r14d
        mov edx, ebx
        call ar_read
        cmp eax, dword[rbp - 72]
        jae objtool_LBB30_16
        mov ecx, eax
        mov rdx, qword[rbp - 56]
        cmp byte[rdx + rcx], 0
        je objtool_LBB30_16
        test eax, eax
        je objtool_LBB30_15
        dec eax
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + rax], 0
        jne objtool_LBB30_16
objtool_LBB30_15:
        add r13, qword[rbp - 64]
        mov rdi, r13
        mov esi, r14d
        mov edx, ebx
        call ar_read
        mov edi, eax
        call ar_target
        lea ecx, [r12 + r15]
        test eax, eax
        jne objtool_LBB30_10
objtool_LBB30_16:
        xor r13d, r13d
        cmp r12d, dword[rbp - 44]
        setae r13b
        jmp objtool_LBB30_18
ar_read:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        test edx, edx
        je objtool_LBB31_4
        cmp r14d, 8
        jne objtool_LBB31_7
        cmp dword[rbx + 4], 0
        jne objtool_LBB31_3
objtool_LBB31_7:
        mov eax, dword[rbx]
        jmp objtool_LBB31_8
objtool_LBB31_4:
        cmp r14d, 8
        jne objtool_LBB31_6
        mov rdi, rbx
        call ar_word
        test eax, eax
        je objtool_LBB31_6
objtool_LBB31_3:
        push -1
        pop rax
objtool_LBB31_8:
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB31_6:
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
objtool_LBB32_1:
        cmp edx, eax
        jae objtool_LBB32_5
        lea r8d, [rax + rdx]
        shr r8d, 1
        imul r9, r8, 36
        cmp dword[r9 + rcx + 76], edi
        jb objtool_LBB32_3
        mov eax, r8d
        jmp objtool_LBB32_1
objtool_LBB32_3:
        inc r8d
        mov edx, r8d
        jmp objtool_LBB32_1
objtool_LBB32_5:
        xor eax, eax
        cmp edx, esi
        je objtool_LBB32_8
        mov edx, edx
        imul rdx, rdx, 36
        cmp dword[rdx + rcx + 76], edi
        jne objtool_LBB32_8
        mov byte[rdx + rcx + 109], 1
        push 1
        pop rax
objtool_LBB32_8:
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
objtool_LBB34_1:
        dec r12d
        cmp r12d, -1
        je objtool_LBB34_2
        mov rdi, r14
        mov esi, r12d
        mov edx, r15d
        mov rcx, rbx
        call ar_sift
        jmp objtool_LBB34_1
objtool_LBB34_2:
        mov r15d, r15d
objtool_LBB34_3:
        cmp r15, 2
        jb objtool_LBB34_5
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
        jmp objtool_LBB34_3
objtool_LBB34_5:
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
objtool_LBB35_1:
        lea r12d, [2*r13 + 1]
        mov ebx, r13d
        cmp r12d, r15d
        jae objtool_LBB35_7
        add r13d, r13d
        add r13d, 2
        cmp r13d, r15d
        jae objtool_LBB35_5
        mov eax, r12d
        mov ecx, r13d
        mov rdi, qword[r14 + 8*rax]
        mov rsi, qword[r14 + 8*rcx]
        mov rdx, qword[rbp - 56]
        call ar_less
        test eax, eax
        je objtool_LBB35_5
        mov r12d, r13d
objtool_LBB35_5:
        mov r13d, r12d
        mov eax, r12d
        mov r12, qword[r14 + 8*rax]
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        mov rdx, qword[rbp - 56]
        call ar_less
        test eax, eax
        je objtool_LBB35_7
        mov qword[r14 + 8*rbx], r12
        jmp objtool_LBB35_1
objtool_LBB35_7:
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
objtool_LBB36_1:
        mov r8b, byte[rdx + rax]
        mov r9b, byte[rdx + rcx]
        test r8b, r8b
        je objtool_LBB36_4
        cmp r8b, r9b
        jne objtool_LBB36_4
        inc rdx
        jmp objtool_LBB36_1
objtool_LBB36_4:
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
        ja objtool_LBB37_5
        mov ecx, dword[r15]
        cmp rcx, 8388608
        je objtool_LBB37_5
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
        je objtool_LBB37_4
        mov edi, dword[rbx]
        add rdi, r15
        lea rsi, [objtool_L_str_171]
        push 6
        pop rdx
        call memcpy
objtool_LBB37_4:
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
objtool_LBB37_5:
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
        je objtool_LBB38_2
        mov rbx, rcx
        push 8
        pop rdx
        mov rdi, rcx
        mov rsi, rax
        call memcpy
        mov byte[rbx + 8], 0
        jmp objtool_LBB38_3
objtool_LBB38_2:
        mov eax, dword[rax + 4]
        add rsi, rax
        xor ecx, ecx
        cmp eax, edx
        cmovae rsi, rcx
        cmp eax, 4
        cmovb rsi, rcx
        mov rbx, rsi
objtool_LBB38_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ar_store:
        push rbp
        mov rbp, rsp
        test edx, edx
        je objtool_LBB39_3
        mov dword[rdi], ecx
        cmp esi, 8
        jne objtool_LBB39_6
        and dword[rdi + 4], 0
        jmp objtool_LBB39_6
objtool_LBB39_3:
        cmp esi, 8
        jne objtool_LBB39_5
        and dword[rdi], 0
objtool_LBB39_5:
        mov eax, esi
        bswap ecx
        mov dword[rdi + rax - 4], ecx
objtool_LBB39_6:
        pop rbp
        ret
place_entry:
        push rbp
        mov rbp, rsp
        cmp byte[start_set], 1
        jne objtool_LBB40_2
        mov rax, qword[start_address]
        mov qword[rdi], rax
objtool_LBB40_2:
        mov rsi, qword[start_adjust]
        mov edx, dword[start_adjust+8]
        pop rbp
        jmp adjust
ihex_digit:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 48]
        cmp eax, 10
        jb objtool_LBB41_2
        or edi, 32
        lea eax, [rdi - 97]
        add edi, -87
        cmp eax, 6
        push -1
        pop rax
        cmovb eax, edi
objtool_LBB41_2:
        pop rbp
        ret
adjust:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        xor eax, eax
        cmp dl, 45
        jne objtool_LBB42_2
        sub rcx, rsi
        jb objtool_LBB42_4
objtool_LBB42_3:
        mov qword[rdi], rcx
        push 1
        pop rax
objtool_LBB42_4:
        pop rbp
        ret
objtool_LBB42_2:
        add rcx, rsi
        jae objtool_LBB42_3
        jmp objtool_LBB42_4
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
        je objtool_LBB43_37
        mov rax, qword[rbp - 88]
        mov qword[rbp - 48], rax
        shr rax, 32
        jne objtool_LBB43_37
        mov r13, qword[pad_to]
        mov rax, 4294967296
        cmp r13, rax
        ja objtool_LBB43_37
        mov r15, qword[new_symbols]
        mov ebx, r12d
        shr ebx, 1
objtool_LBB43_4:
        dec ebx
        cmp ebx, -1
        je objtool_LBB43_6
        mov rdi, r15
        mov esi, ebx
        mov edx, r12d
        call firmware_sift
        jmp objtool_LBB43_4
objtool_LBB43_6:
        mov ebx, r12d
        mov qword[rbp - 64], rbx
objtool_LBB43_7:
        cmp rbx, 1
        jbe objtool_LBB43_9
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
        jmp objtool_LBB43_7
objtool_LBB43_9:
        and dword[hex_window], 0
        cmp dword[hex_output], 5
        jne objtool_LBB43_15
        push 1
        pop rbx
        mov rax, qword[rbp - 48]
        mov rcx, r13
        lea r13, [rax + 1]
        cmp rcx, r13
        cmova r13, rcx
        test r12d, r12d
        je objtool_LBB43_12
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
objtool_LBB43_12:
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
        jbe objtool_LBB43_14
        mov dword[srec_chunk], eax
objtool_LBB43_14:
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
        je objtool_LBB43_37
objtool_LBB43_15:
        mov rax, qword[rbp - 64]
        shl rax, 4
        mov qword[rbp - 64], rax
        add rax, r15
        mov qword[rbp - 56], rax
        xor ebx, ebx
objtool_LBB43_16:
        cmp qword[rbp - 64], rbx
        je objtool_LBB43_26
        mov r12d, dword[r15 + rbx]
        cmp r12, r14
        jb objtool_LBB43_37
        mov ecx, dword[r15 + rbx + 4]
        mov r13, qword[r15 + rbx + 8]
        test rbx, rbx
        je objtool_LBB43_22
        test byte[gap_set], 1
        je objtool_LBB43_22
        mov rdx, r12
        sub rdx, r14
        jbe objtool_LBB43_22
        mov rdi, r14
        mov r14d, ecx
        xor esi, esi
        call firmware_range
        mov ecx, r14d
        test eax, eax
        je objtool_LBB43_37
objtool_LBB43_22:
        mov r14d, ecx
        mov edi, ecx
        call byte_size
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        je objtool_LBB43_24
        mov rsi, r13
        mov r13, qword[rbp - 56]
        mov rdi, r13
        mov edx, r14d
        mov r14d, eax
        call copy_bytes
        mov eax, r14d
objtool_LBB43_24:
        mov r14d, eax
        mov rdi, r12
        mov rsi, r13
        mov rdx, r14
        call firmware_range
        test eax, eax
        je objtool_LBB43_37
        add r14, r12
        add rbx, 16
        jmp objtool_LBB43_16
objtool_LBB43_26:
        mov rdx, qword[pad_to]
        sub rdx, r14
        jbe objtool_LBB43_28
        mov rdi, r14
        xor esi, esi
        call firmware_range
        test eax, eax
        je objtool_LBB43_37
objtool_LBB43_28:
        cmp dword[hex_output], 5
        jne objtool_LBB43_30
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
objtool_LBB43_30:
        cmp qword[rbp - 48], 0
        je objtool_LBB43_36
        mov rcx, qword[rbp - 48]
        mov eax, ecx
        bswap eax
        mov dword[rbp - 80], eax
        cmp rcx, 1048575
        ja objtool_LBB43_33
        shr ecx, 12
        and cl, -16
        mov byte[rbp - 80], cl
        mov byte[rbp - 79], 0
        push 3
        jmp objtool_LBB43_34
objtool_LBB43_33:
        push 5
objtool_LBB43_34:
        pop rdi
        lea rdx, [rbp - 80]
        push 4
        pop rcx
        xor esi, esi
        call ihex_record
        test eax, eax
        je objtool_LBB43_37
objtool_LBB43_36:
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
objtool_LBB43_37:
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
objtool_LBB44_1:
        lea r8d, [2*rsi + 1]
        mov ecx, esi
        cmp r8d, edx
        jae objtool_LBB44_7
        add esi, esi
        add esi, 2
        cmp esi, edx
        jae objtool_LBB44_4
        mov r9d, r8d
        shl r9, 4
        mov r9d, dword[rdi + r9]
        mov r10d, esi
        shl r10, 4
        cmp r9d, dword[rdi + r10]
        jb objtool_LBB44_5
objtool_LBB44_4:
        mov esi, r8d
objtool_LBB44_5:
        mov r8d, esi
        shl r8, 4
        cmp eax, dword[rdi + r8]
        jae objtool_LBB44_7
        add r8, rdi
        shl rcx, 4
        movups xmm0, dqword[r8]
        movups dqword[rdi + rcx], xmm0
        jmp objtool_LBB44_1
objtool_LBB44_7:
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
        je objtool_LBB45_3
        mov eax, edi
        xor edx, edx
        div ecx
        test edx, edx
        je objtool_LBB45_3
        lea rax, [objtool_L_str_196]
        mov qword[transform_error], rax
        mov edi, 67108865
        jmp objtool_LBB45_5
objtool_LBB45_3:
        mov ecx, dword[stride]
        test ecx, ecx
        je objtool_LBB45_5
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
objtool_LBB45_5:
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
        ja objtool_LBB46_7
        mov rbx, rcx
        mov r12d, esi
        mov dword[rbp - 44], edi
        mov qword[rbp - 56], r8
        lea edi, [2*r13 + 6]
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB46_7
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
objtool_LBB46_3:
        sub r15d, 1
        jb objtool_LBB46_4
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
        jmp objtool_LBB46_3
objtool_LBB46_4:
        mov esi, r8d
        xor ecx, ecx
objtool_LBB46_5:
        cmp rsi, rcx
        je objtool_LBB46_6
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
        jmp objtool_LBB46_5
objtool_LBB46_6:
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
objtool_LBB46_7:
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
        jne objtool_LBB47_19
        xor r12d, r12d
        test al, al
        jne objtool_LBB47_28
        mov eax, 67108864
        sub eax, dword[used]
        shr eax, 1
        cmp rax, rbx
        jb objtool_LBB47_28
        test r14, r14
        je objtool_LBB47_4
objtool_LBB47_7:
        test rbx, rbx
        je objtool_LBB47_8
        mov r12, r15
        shr r12, 16
        mov eax, dword[hex_window]
        cmp eax, r12d
        je objtool_LBB47_17
        and word[rbp - 42], 0
        cmp r12d, 15
        ja objtool_LBB47_12
        mov eax, r12d
        shl al, 4
        mov byte[rbp - 42], al
        push 2
        pop rcx
        mov edi, ecx
        xor esi, esi
        lea rdx, [rbp - 42]
        jmp objtool_LBB47_15
objtool_LBB47_12:
        dec eax
        cmp eax, 14
        ja objtool_LBB47_14
        push 2
        pop rcx
        mov edi, ecx
        xor esi, esi
        lea rdx, [rbp - 42]
        call ihex_record
        test eax, eax
        je objtool_LBB47_27
objtool_LBB47_14:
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
objtool_LBB47_15:
        call ihex_record
        test eax, eax
        je objtool_LBB47_27
        mov dword[hex_window], r12d
objtool_LBB47_17:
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
        je objtool_LBB47_28
        mov eax, r13d
        add r15, rax
        sub rbx, rax
        add rax, r14
        test r14, r14
        cmovne r14, rax
        jmp objtool_LBB47_7
objtool_LBB47_19:
        xor r12d, r12d
        test al, al
        jne objtool_LBB47_28
        mov eax, 67108864
        sub eax, dword[used]
        shr eax, 1
        cmp rax, rbx
        jb objtool_LBB47_28
        test r14, r14
        je objtool_LBB47_22
objtool_LBB47_25:
        test rbx, rbx
        je objtool_LBB47_8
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
        jne objtool_LBB47_25
objtool_LBB47_27:
        xor r12d, r12d
        jmp objtool_LBB47_28
objtool_LBB47_8:
        push 1
        pop r12
objtool_LBB47_28:
        mov eax, r12d
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB47_4:
        mov al, byte[gap_byte]
        xor ecx, ecx
objtool_LBB47_5:
        cmp rcx, 16
        je objtool_LBB47_7
        mov byte[rbp + rcx - 304], al
        inc rcx
        jmp objtool_LBB47_5
objtool_LBB47_22:
        mov al, byte[gap_byte]
        xor ecx, ecx
objtool_LBB47_23:
        cmp rcx, 252
        je objtool_LBB47_25
        mov byte[rbp + rcx - 304], al
        inc rcx
        jmp objtool_LBB47_23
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
        js objtool_LBB49_1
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
objtool_LBB49_3:
        cmp rdx, rsi
        je objtool_LBB49_4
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
        jmp objtool_LBB49_3
objtool_LBB49_4:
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
        jmp objtool_LBB49_5
objtool_LBB49_1:
        xor eax, eax
objtool_LBB49_5:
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
section_tables:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[sec_count]
        mov eax, dword[add_count]
        cmp byte[editing], 0
        jne objtool_LBB51_2
        test eax, eax
        je objtool_LBB51_3
objtool_LBB51_2:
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
objtool_LBB51_3:
        imul edi, ebx, 161
        call section_workspace
        test eax, eax
        je objtool_LBB51_4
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
objtool_LBB51_6:
        cmp rdi, 64
        je objtool_LBB51_8
        mov byte[rsi + rdi], 0
        inc rdi
        jmp objtool_LBB51_6
objtool_LBB51_8:
        lea rcx, [rcx + 8*rcx]
        xor esi, esi
objtool_LBB51_9:
        cmp rcx, rsi
        je objtool_LBB51_11
        mov byte[rdx + rsi], 0
        inc rsi
        jmp objtool_LBB51_9
objtool_LBB51_11:
        and qword[rax], 0
        push 1
        pop rax
        jmp objtool_LBB51_12
objtool_LBB51_4:
        xor eax, eax
objtool_LBB51_12:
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
        jb objtool_LBB52_5
        xor ebx, ebx
        cmp edi, 169449922
        ja objtool_LBB52_6
        mov rax, qword[section_workspace.large]
        test rax, rax
        jne objtool_LBB52_4
        mov edi, 169449922
        call workspace
        mov qword[section_workspace.large], rax
        test rax, rax
        je objtool_LBB52_6
objtool_LBB52_4:
        mov qword[sections], rax
objtool_LBB52_5:
        mov ebx, r14d
objtool_LBB52_6:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
strings:
        xor eax, eax
        cmp dword[sec_count], edi
        jbe objtool_LBB53_6
        push rbp
        mov rbp, rsp
        mov rdx, qword[sections]
        mov ecx, edi
        mov rsi, rcx
        shl rsi, 6
        cmp dword[rdx + rsi + 4], 3
        jne objtool_LBB53_5
        mov rdx, qword[rdx + rsi + 32]
        test rdx, rdx
        je objtool_LBB53_5
        mov rsi, qword[payload]
        mov rcx, qword[rsi + 8*rcx]
        cmp byte[rcx], 0
        jne objtool_LBB53_5
        xor eax, eax
        cmp byte[rcx + rdx - 1], 0
        sete al
objtool_LBB53_5:
        pop rbp
objtool_LBB53_6:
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
        jae objtool_LBB54_2
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB54_2:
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
objtool_LBB55_1:
        cmp ecx, 21
        ja objtool_LBB55_2
        mov rdx, qword[rdi]
        cmp rdx, rsi
        jae objtool_LBB55_2
        lea r8, [rdx + 1]
        mov qword[rdi], r8
        movzx edx, byte[rdx]
        mov r8d, edx
        and r8d, 127
        shl r8d, cl
        or eax, r8d
        add ecx, 7
        test dl, dl
        js objtool_LBB55_1
        jmp objtool_LBB55_5
objtool_LBB55_2:
        xor eax, eax
objtool_LBB55_5:
        pop rbp
        ret
reloc_width:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 19]
        cmp eax, 5
        jb objtool_LBB56_21
        lea eax, [rdi - 27]
        cmp eax, 5
        jb objtool_LBB56_20
        lea eax, [rdi - 2]
        cmp eax, 3
        jb objtool_LBB56_21
        lea eax, [rdi - 6]
        cmp eax, 3
        jb objtool_LBB56_20
        lea eax, [rdi - 9]
        cmp eax, 3
        jb objtool_LBB56_21
        lea eax, [rdi - 16]
        cmp eax, 3
        jb objtool_LBB56_20
        lea eax, [rdi - 41]
        cmp eax, 3
        jb objtool_LBB56_21
        lea eax, [rdi - 12]
        cmp eax, 2
        jb objtool_LBB56_25
        lea eax, [rdi - 14]
        cmp eax, 2
        jb objtool_LBB56_24
        lea eax, [rdi - 24]
        cmp eax, 2
        jb objtool_LBB56_20
        lea eax, [rdi - 37]
        cmp eax, 2
        jb objtool_LBB56_20
        xor eax, eax
        test edi, edi
        je objtool_LBB56_23
        cmp edi, 1
        je objtool_LBB56_20
        cmp edi, 26
        je objtool_LBB56_21
        cmp edi, 32
        je objtool_LBB56_21
        cmp edi, 33
        je objtool_LBB56_20
        cmp edi, 34
        je objtool_LBB56_21
        cmp edi, 35
        je objtool_LBB56_23
        cmp edi, 36
        jne objtool_LBB56_26
        push 16
        jmp objtool_LBB56_22
objtool_LBB56_20:
        push 8
        jmp objtool_LBB56_22
objtool_LBB56_21:
        push 4
objtool_LBB56_22:
        pop rax
objtool_LBB56_23:
        pop rbp
        ret
objtool_LBB56_24:
        push 1
        jmp objtool_LBB56_22
objtool_LBB56_25:
        push 2
        jmp objtool_LBB56_22
objtool_LBB56_26:
        mov eax, 67108865
        jmp objtool_LBB56_23
symbol_section:
        mov eax, esi
        imul rax, rax, 24
        movzx eax, word[rdi + rax + 6]
        cmp ax, -1
        je objtool_LBB57_1
        xor ecx, ecx
        cmp ax, -256
        cmovae eax, ecx
        movzx eax, ax
        ret
objtool_LBB57_1:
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
        jne objtool_LBB58_11
        cmp byte[only], 1
        jne objtool_LBB58_3
        xor r14d, r14d
        xor edi, edi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB58_11
objtool_LBB58_3:
        lea rsi, [objtool_L_str_211]
        mov rdi, rbx
        call starts
        mov r14b, 1
        test eax, eax
        jne objtool_LBB58_8
        lea rsi, [objtool_L_str_210]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB58_8
        lea rsi, [objtool_L_str_212]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB58_8
        lea rsi, [objtool_L_str_223]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB58_8
        lea rsi, [objtool_L_str_224]
        mov rdi, rbx
        call same
        test eax, eax
        setne r14b
objtool_LBB58_8:
        mov r15d, dword[dwo]
        test r15d, r15d
        je objtool_LBB58_10
        lea rsi, [objtool_L_str_225]
        mov rdi, rbx
        call ends
        test eax, eax
        sete cl
        xor r14b, 1
        or r14b, cl
        cmp r15d, 2
        movzx r14d, r14b
        cmove r14d, eax
        jmp objtool_LBB58_11
objtool_LBB58_10:
        and r14b, byte[debug]
        xor r14b, 1
        movzx r14d, r14b
objtool_LBB58_11:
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
        je objtool_LBB59_8
        cmp qword[rcx + rdx + 32], 0
        je objtool_LBB59_8
        cmp byte[only], 0
        jne objtool_LBB59_4
        test byte[rcx + rdx + 8], 2
        je objtool_LBB59_8
objtool_LBB59_4:
        cmp dword[shstrings], edi
        je objtool_LBB59_8
        cmp dword[symtab], edi
        je objtool_LBB59_8
        cmp dword[strtab], edi
        je objtool_LBB59_8
        cmp dword[shndx], edi
        je objtool_LBB59_8
        mov rcx, qword[names]
        mov rdi, qword[rcx + 8*rax]
        pop rbp
        jmp selected
objtool_LBB59_8:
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
objtool_LBB60_1:
        dec ebx
        test ebx, ebx
        jle objtool_LBB60_2
        mov rdi, qword[r15 - 42]
        add r15, -24
        mov rsi, r12
        call pattern_match
        test eax, eax
        je objtool_LBB60_1
        mov byte[r15], 1
        mov r13b, byte[r15 - 2]
        mov rsi, qword[r15 - 10]
        cmp r13b, 61
        jne objtool_LBB60_3
        mov rbx, qword[rbp - 48]
        mov qword[rbx + 16], rsi
        jmp objtool_LBB60_9
objtool_LBB60_2:
        mov rsi, qword[rbp - 56]
objtool_LBB60_3:
        test r13b, r13b
        je objtool_LBB60_11
        movzx edx, r13b
        cmp edx, 61
        mov rbx, qword[rbp - 48]
        je objtool_LBB60_9
        lea rdi, [rbx + 16]
        call adjust
        test eax, eax
        je objtool_LBB60_10
objtool_LBB60_9:
        mov rax, qword[rbx + 16]
        add rax, qword[rbx + 32]
        jae objtool_LBB60_11
objtool_LBB60_10:
        lea rax, [objtool_L_str_226]
        mov qword[address_error], rax
        xor r14d, r14d
objtool_LBB60_11:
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
        jne objtool_LBB61_1
        test ebx, ebx
        je objtool_LBB61_13
objtool_LBB61_9:
        xor r10d, r10d
        cmp r11d, ecx
        jb objtool_LBB61_15
        sub esi, r11d
        jb objtool_LBB61_15
        xor r10d, r10d
        push 10
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp ebx, eax
        jbe objtool_LBB61_14
        jmp objtool_LBB61_15
objtool_LBB61_1:
        mov eax, esi
        sub eax, r11d
        setb dl
        xor r10d, r10d
        cmp ebx, 65535
        jne objtool_LBB61_15
        cmp r11d, ecx
        jb objtool_LBB61_15
        test dl, dl
        jne objtool_LBB61_15
        cmp eax, 10
        jb objtool_LBB61_15
        mov ebx, dword[rdi + r11]
        cmp ebx, 65536
        jb objtool_LBB61_15
        cmp dword[rdi + r11 + 4], 0
        jne objtool_LBB61_15
        cmp word[rdi + r11 + 8], 0
        jne objtool_LBB61_15
        dec ebx
        add r11d, 10
        jmp objtool_LBB61_9
objtool_LBB61_13:
        xor ebx, ebx
objtool_LBB61_14:
        mov dword[r8], r11d
        mov dword[r9], ebx
        push 1
        pop r10
objtool_LBB61_15:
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
        je objtool_LBB62_1
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB62_8
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB62_5
        mov rbx, qword[rax + 16]
objtool_LBB62_5:
        cmp qword[symbol_prefix], 0
        je objtool_LBB62_8
        mov rdi, rbx
        call length
        inc eax
        mov edi, dword[prefix_len]
        mov ecx, 67108864
        sub ecx, edi
        cmp eax, ecx
        jbe objtool_LBB62_7
objtool_LBB62_1:
        xor ebx, ebx
objtool_LBB62_8:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB62_7:
        mov r14, qword[name_buffer]
        add rdi, r14
        mov edx, eax
        mov rsi, rbx
        call memcpy
        mov rbx, r14
        jmp objtool_LBB62_8
reserve_name:
        push 1
        pop rax
        cmp byte[renaming], 1
        jne objtool_LBB63_14
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB63_13
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB63_4
        mov byte[rax + 44], 1
        movzx ecx, byte[rax + 45]
objtool_LBB63_11:
        mov dword[name_conflict], ecx
        jmp objtool_LBB63_12
objtool_LBB63_4:
        mov eax, dword[rule_count]
        xor r14d, r14d
        test eax, eax
        cmovle eax, r14d
        imul r12, rax, 48
        lea r15, [rules]
objtool_LBB63_5:
        cmp r12, r14
        je objtool_LBB63_9
        cmp dword[r14 + r15], 6
        jne objtool_LBB63_8
        mov rdi, qword[r14 + r15 + 16]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB63_10
objtool_LBB63_8:
        add r14, 48
        jmp objtool_LBB63_5
objtool_LBB63_9:
        mov ecx, dword[name_conflict]
objtool_LBB63_12:
        xor eax, eax
        test ecx, ecx
        sete al
objtool_LBB63_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
objtool_LBB63_14:
        ret
objtool_LBB63_10:
        mov byte[r14 + r15 + 45], 1
        movzx ecx, byte[r14 + r15 + 44]
        jmp objtool_LBB63_11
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
        je objtool_LBB64_1
        mov rdi, r13
        call length
        mov r15d, eax
        jmp objtool_LBB64_3
objtool_LBB64_1:
        xor r15d, r15d
objtool_LBB64_3:
        mov rdi, r14
        call length
        mov r12d, eax
        xor eax, eax
objtool_LBB64_4:
        cmp rax, 8
        je objtool_LBB64_6
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB64_4
objtool_LBB64_6:
        lea eax, [r12 + r15]
        cmp eax, 8
        ja objtool_LBB64_13
        cmp dword[rbp - 44], 0
        je objtool_LBB64_9
        test r15d, r15d
        mov rax, r13
        cmove rax, r14
        cmp byte[rax], 47
        jne objtool_LBB64_9
objtool_LBB64_13:
        mov rdi, r13
        mov rsi, r14
        call add_prefixed
        test eax, eax
        js objtool_LBB64_14
        mov ecx, eax
        sub ecx, dword[rbp - 48]
        cmp dword[rbp - 44], 0
        je objtool_LBB64_22
        push 1
        pop r8
        push 10
        pop rdi
        mov eax, ecx
objtool_LBB64_17:
        cmp eax, 9
        jbe objtool_LBB64_18
        inc r8d
        xor edx, edx
        div edi
        jmp objtool_LBB64_17
objtool_LBB64_9:
        test r15d, r15d
        je objtool_LBB64_10
        mov r15d, r15d
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r15
        call memcpy
        jmp objtool_LBB64_12
objtool_LBB64_18:
        xor esi, esi
        cmp r8d, 8
        jae objtool_LBB64_24
        mov byte[rbx], 47
        mov r8d, r8d
        push 1
        pop rsi
        mov r9, r8
objtool_LBB64_20:
        sub r9, 1
        jb objtool_LBB64_24
        mov eax, ecx
        xor edx, edx
        div edi
        or dl, 48
        mov byte[rbx + r8], dl
        mov r8, r9
        mov ecx, eax
        jmp objtool_LBB64_20
objtool_LBB64_14:
        xor esi, esi
        jmp objtool_LBB64_24
objtool_LBB64_22:
        mov dword[rbx + 4], ecx
        jmp objtool_LBB64_23
objtool_LBB64_10:
        xor r15d, r15d
objtool_LBB64_12:
        add rbx, r15
        mov edx, r12d
        mov rdi, rbx
        mov rsi, r14
        call memcpy
objtool_LBB64_23:
        push 1
        pop rsi
objtool_LBB64_24:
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
        jbe objtool_LBB65_9
        cmp dword[shstrings], edi
        je objtool_LBB65_9
        cmp dword[symtab], edi
        je objtool_LBB65_9
        cmp dword[strtab], edi
        je objtool_LBB65_9
        cmp dword[shndx], edi
        je objtool_LBB65_9
        push rbp
        mov rbp, rsp
        mov rax, qword[alloc_prefix]
        test rax, rax
        je objtool_LBB65_7
        mov rcx, qword[sections]
        mov edx, edi
        shl rdx, 6
        test byte[rcx + rdx + 8], 2
        jne objtool_LBB65_8
objtool_LBB65_7:
        mov rax, qword[section_prefix]
objtool_LBB65_8:
        pop rbp
objtool_LBB65_9:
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
        je objtool_LBB66_6
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB66_6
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
        js objtool_LBB66_5
        mov r12d, eax
        mov rdi, r15
        call add_string
        test eax, eax
        js objtool_LBB66_5
        mov edi, r12d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov r13d, r12d
objtool_LBB66_5:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB66_6:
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
        js objtool_LBB67_2
        mov edi, r15d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
objtool_LBB67_2:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
symbol_name:
        cmp dword[input_format], 1
        jne objtool_LBB68_3
        mov eax, esi
        lea rcx, [resource_name]
        mov rax, qword[rcx + 8*rax]
        ret
objtool_LBB68_3:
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
        db 111,98,106,99,111,112,121,32,91,45,73,32,98,105,110,97,114,121,93,32,91,45,79,32,98,105,110,97,114,121,124,101,108,102,54,52,45,120,56,54,45,54,52,93,32,105,110,112,117,116,32,91,111,117,116,112,117,116,93,13,10,32,32,45,79,32,105,104,101,120,32,91,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,93,32,32,32,45,73,32,105,104,101,120,32,45,79,32,98,105,110,97,114,121,13,10,32,32,45,79,32,115,114,101,99,32,91,45,45,115,114,101,99,45,108,101,110,32,98,121,116,101,115,93,32,91,45,45,115,114,101,99,45,102,111,114,99,101,83,51,93,32,91,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,93,13,10,32,32,45,73,32,115,114,101,99,32,45,79,32,98,105,110,97,114,121,124,105,104,101,120,124,115,114,101,99,13,10,32,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,99,111,117,110,116,32,32,32,45,105,32,115,116,114,105,100,101,32,45,98,32,98,121,116,101,32,91,45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,32,119,105,100,116,104,93,13,10,32,32,45,45,103,97,112,45,102,105,108,108,32,98,121,116,101,32,32,32,45,45,112,97,100,45,116,111,32,101,110,100,45,97,100,100,114,101,115,115,13,10,32,32,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,32,32,32,45,45,99,104,97,110,103,101,45,115,116,97,114,116,32,100,101,108,116,97,32,32,32,45,45,99,104,97,110,103,101,45,97,100,100,114,101,115,115,101,115,32,100,101,108,116,97,13,10,32,32,45,45,97,100,106,117,115,116,45,115,116,97,114,116,32,100,101,108,116,97,32,32,32,45,45,97,100,106,117,115,116,45,118,109,97,32,100,101,108,116,97,13,10,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,97,100,100,114,101,115,115,32,110,97,109,101,123,61,124,43,124,45,125,118,97,108,117,101,32,32,32,45,45,110,111,45,99,104,97,110,103,101,45,119,97,114,110,105,110,103,115,13,10,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,32,40,69,76,70,54,52,41,32,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,32,40,98,105,110,97,114,121,41,13,10,32,32,45,106,32,115,101,99,116,105,111,110,32,32,32,45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,32,111,108,100,61,110,101,119,91,44,102,108,97,103,115,93,32,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,32,111,108,100,61,110,101,119,13,10,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,32,102,105,108,101,32,32,32,45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,32,112,114,101,102,105,120,13,10,32,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,108,111,99,97,108,124,103,108,111,98,97,108,124,119,101,97,107,93,91,44,102,117,110,99,116,105,111,110,124,111,98,106,101,99,116,93,91,44,98,101,102,111,114,101,61,110,97,109,101,93,13,10,32,32,45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,32,32,32,45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,13,10,32,32,45,76,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,13,10,32,32,45,71,32,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,87,32,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,119,101,97,107,101,110,13,10,32,32,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,32,110,97,109,101,13,10,32,32,45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,115,121,109,98,111,108,115,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,124,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,97,100,100,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,13,10,32,32,45,45,101,120,116,114,97,99,116,45,100,119,111,32,32,40,114,101,116,97,105,110,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,32,111,110,108,121,41,13,10,32,32,45,45,100,101,99,111,109,112,114,101,115,115,45,100,101,98,117,103,45,115,101,99,116,105,111,110,115,32,32,40,69,76,70,54,52,32,122,108,105,98,32,68,87,65,82,70,41,13,10,32,32,45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,32,102,105,108,101,13,10,32,32,45,45,100,117,109,112,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,32,110,97,109,101,61,102,108,97,103,115,13,10,0
objtool_L_str_7:
        db 32,32,45,103,32,32,45,120,32,32,45,88,32,32,45,82,32,115,101,99,116,105,111,110,32,32,45,78,32,115,121,109,98,111,108,32,32,45,75,32,115,121,109,98,111,108,32,32,45,45,107,101,101,112,45,102,105,108,101,45,115,121,109,98,111,108,115,32,32,45,118,13,10,32,32,45,112,32,32,45,45,112,114,101,115,101,114,118,101,45,100,97,116,101,115,32,32,40,99,111,112,121,32,97,99,99,101,115,115,32,100,97,116,101,32,97,110,100,32,109,111,100,105,102,105,99,97,116,105,111,110,32,116,105,109,101,41,13,10,32,32,45,119,32,32,45,45,119,105,108,100,99,97,114,100,32,32,40,101,110,97,98,108,101,32,115,121,109,98,111,108,32,112,97,116,116,101,114,110,115,44,32,33,32,101,120,99,108,117,100,101,115,32,109,97,116,99,104,101,115,41,13,10,32,32,45,45,115,116,114,105,112,45,100,119,111,32,32,40,114,101,109,111,118,101,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,41,13,10,32,32,45,45,111,110,108,121,45,107,101,101,112,45,100,101,98,117,103,32,32,40,119,114,105,116,101,32,97,32,115,101,112,97,114,97,116,101,32,69,76,70,54,52,32,100,101,98,117,103,32,111,98,106,101,99,116,41,13,10,32,32,45,68,32,32,45,85,32,32,40,101,110,97,98,108,101,32,111,114,32,100,105,115,97,98,108,101,32,100,101,116,101,114,109,105,110,105,115,116,105,99,32,97,114,99,104,105,118,101,32,104,101,97,100,101,114,115,41,13,10,0
objtool_L_str_8:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,13,10,0
objtool_L_str_9:
        db 114,101,110,97,109,101,32,116,97,114,103,101,116,32,97,108,114,101,97,100,121,32,105,110,32,117,115,101,0
objtool_L_str_10:
        db 111,98,106,99,111,112,121,58,32,115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,32,110,111,116,32,97,112,112,108,105,101,100,58,32,0
objtool_L_str_11:
        db 45,45,0
objtool_L_str_12:
        db 45,45,104,101,108,112,0
objtool_L_str_13:
        db 45,104,0
objtool_L_str_14:
        db 45,45,118,101,114,115,105,111,110,0
objtool_L_str_15:
        db 45,86,0
objtool_L_str_16:
        db 45,45,119,105,108,100,99,97,114,100,0
objtool_L_str_17:
        db 45,45,118,101,114,98,111,115,101,0
objtool_L_str_18:
        db 45,45,112,114,101,115,101,114,118,101,45,100,97,116,101,115,0
objtool_L_str_19:
        db 45,45,100,101,99,111,109,112,114,101,115,115,45,100,101,98,117,103,45,115,101,99,116,105,111,110,115,0
objtool_L_str_20:
        db 45,45,99,111,109,112,114,101,115,115,45,100,101,98,117,103,45,115,101,99,116,105,111,110,115,61,110,111,110,101,0
objtool_L_str_21:
        db 45,45,115,114,101,99,45,102,111,114,99,101,83,51,0
objtool_L_str_22:
        db 45,45,99,104,97,110,103,101,45,119,97,114,110,105,110,103,115,0
objtool_L_str_23:
        db 45,45,97,100,106,117,115,116,45,119,97,114,110,105,110,103,115,0
objtool_L_str_24:
        db 45,45,110,111,45,99,104,97,110,103,101,45,119,97,114,110,105,110,103,115,0
objtool_L_str_25:
        db 45,45,110,111,45,97,100,106,117,115,116,45,119,97,114,110,105,110,103,115,0
objtool_L_str_26:
        db 45,45,101,110,97,98,108,101,45,100,101,116,101,114,109,105,110,105,115,116,105,99,45,97,114,99,104,105,118,101,115,0
objtool_L_str_27:
        db 45,45,100,105,115,97,98,108,101,45,100,101,116,101,114,109,105,110,105,115,116,105,99,45,97,114,99,104,105,118,101,115,0
objtool_L_str_28:
        db 45,45,115,116,114,105,112,45,100,119,111,0
objtool_L_str_29:
        db 45,45,101,120,116,114,97,99,116,45,100,119,111,0
objtool_L_str_30:
        db 45,45,111,110,108,121,45,107,101,101,112,45,100,101,98,117,103,0
objtool_L_str_31:
        db 45,45,115,116,114,105,112,45,97,108,108,0
objtool_L_str_32:
        db 45,45,115,116,114,105,112,45,100,101,98,117,103,0
objtool_L_str_33:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,0
objtool_L_str_34:
        db 45,45,107,101,101,112,45,102,105,108,101,45,115,121,109,98,111,108,115,0
objtool_L_str_35:
        db 45,45,119,101,97,107,101,110,0
objtool_L_str_36:
        db 45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,0
objtool_L_str_37:
        db 45,45,100,105,115,99,97,114,100,45,97,108,108,0
objtool_L_str_38:
        db 45,45,100,105,115,99,97,114,100,45,108,111,99,97,108,115,0
objtool_L_str_39:
        db 45,45,114,101,109,111,118,101,45,115,101,99,116,105,111,110,0
objtool_L_str_40:
        db 45,45,115,116,114,105,112,45,115,121,109,98,111,108,0
objtool_L_str_41:
        db 45,45,107,101,101,112,45,115,121,109,98,111,108,0
objtool_L_str_42:
        db 45,45,111,110,108,121,45,115,101,99,116,105,111,110,0
objtool_L_str_43:
        db 45,45,105,110,112,117,116,45,116,97,114,103,101,116,0
objtool_L_str_44:
        db 45,45,111,117,116,112,117,116,45,116,97,114,103,101,116,0
objtool_L_str_45:
        db 45,45,98,105,110,97,114,121,45,97,114,99,104,105,116,101,99,116,117,114,101,0
objtool_L_str_46:
        db 45,45,103,97,112,45,102,105,108,108,0
objtool_L_str_47:
        db 45,45,112,97,100,45,116,111,0
objtool_L_str_48:
        db 45,45,115,101,116,45,115,116,97,114,116,0
objtool_L_str_49:
        db 45,45,99,104,97,110,103,101,45,115,116,97,114,116,0
objtool_L_str_50:
        db 45,45,97,100,106,117,115,116,45,115,116,97,114,116,0
objtool_L_str_51:
        db 45,45,99,104,97,110,103,101,45,97,100,100,114,101,115,115,101,115,0
objtool_L_str_52:
        db 45,45,97,100,106,117,115,116,45,118,109,97,0
objtool_L_str_53:
        db 45,45,115,114,101,99,45,108,101,110,0
objtool_L_str_54:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,97,100,100,114,101,115,115,0
objtool_L_str_55:
        db 45,45,97,100,106,117,115,116,45,115,101,99,116,105,111,110,45,118,109,97,0
objtool_L_str_56:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,0
objtool_L_str_57:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,0
objtool_L_str_58:
        db 45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
objtool_L_str_59:
        db 45,45,98,121,116,101,0
objtool_L_str_60:
        db 45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,0
objtool_L_str_61:
        db 45,45,105,110,116,101,114,108,101,97,118,101,0
objtool_L_str_62:
        db 52,0
objtool_L_str_63:
        db 45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,0
objtool_L_str_64:
        db 45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,0
objtool_L_str_65:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,0
objtool_L_str_66:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,0
objtool_L_str_67:
        db 45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,0
objtool_L_str_68:
        db 45,45,107,101,101,112,45,115,121,109,98,111,108,115,0
objtool_L_str_69:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,0
objtool_L_str_70:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_71:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_72:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,0
objtool_L_str_73:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,0
objtool_L_str_74:
        db 45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,0
objtool_L_str_75:
        db 45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,0
objtool_L_str_76:
        db 45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,0
objtool_L_str_77:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_78:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_79:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,0
objtool_L_str_80:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,0
objtool_L_str_81:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,0
objtool_L_str_82:
        db 45,45,97,100,100,45,115,101,99,116,105,111,110,0
objtool_L_str_83:
        db 45,45,97,100,100,45,115,121,109,98,111,108,0
objtool_L_str_84:
        db 45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,0
objtool_L_str_85:
        db 45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,0
objtool_L_str_86:
        db 45,45,100,117,109,112,45,115,101,99,116,105,111,110,0
objtool_L_str_87:
        db 101,120,112,101,99,116,101,100,32,115,101,99,116,105,111,110,123,61,124,43,124,45,125,97,100,100,114,101,115,115,0
objtool_L_str_88:
        db 105,110,118,97,108,105,100,32,102,105,108,108,32,118,97,108,117,101,32,111,114,32,112,97,100,100,105,110,103,32,97,100,100,114,101,115,115,0
objtool_L_str_89:
        db 111,98,106,99,111,112,121,58,32,119,97,114,110,105,110,103,58,32,116,114,117,110,99,97,116,105,110,103,32,45,45,103,97,112,45,102,105,108,108,32,116,111,32,111,110,101,32,98,121,116,101,13,10,0
objtool_L_str_90:
        db 45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,114,101,113,117,105,114,101,115,32,97,32,112,111,115,105,116,105,118,101,32,101,118,101,110,32,110,117,109,98,101,114,0
objtool_L_str_91:
        db 105,110,118,97,108,105,100,32,105,110,116,101,114,108,101,97,118,101,32,112,97,114,97,109,101,116,101,114,0
objtool_L_str_92:
        db 98,97,100,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,102,108,97,103,115,93,0
objtool_L_str_93:
        db 46,103,110,117,95,100,101,98,117,103,108,105,110,107,0
objtool_L_str_94:
        db 105,51,56,54,58,120,56,54,45,54,52,0
objtool_L_str_95:
        db 120,56,54,45,54,52,0
objtool_L_str_96:
        db 45,45,115,114,101,99,45,108,101,110,32,97,110,100,32,45,45,115,114,101,99,45,102,111,114,99,101,83,51,32,114,101,113,117,105,114,101,32,83,45,114,101,99,111,114,100,32,111,117,116,112,117,116,0
objtool_L_str_97:
        db 101,110,116,114,121,32,97,100,100,114,101,115,115,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,44,32,73,110,116,101,108,32,72,69,88,32,111,114,32,83,45,114,101,99,111,114,100,32,111,117,116,112,117,116,0
objtool_L_str_98:
        db 102,105,114,109,119,97,114,101,32,105,110,112,117,116,32,114,101,113,117,105,114,101,115,32,98,105,110,97,114,121,44,32,105,104,101,120,32,111,114,32,115,114,101,99,32,111,117,116,112,117,116,32,119,105,116,104,111,117,116,32,115,101,99,116,105,111,110,32,101,100,105,116,115,0
objtool_L_str_99:
        db 100,101,98,117,103,32,100,101,99,111,109,112,114,101,115,115,105,111,110,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,98,106,101,99,116,115,32,119,105,116,104,111,117,116,32,98,121,116,101,32,111,114,32,115,101,99,116,105,111,110,32,102,105,108,101,32,101,100,105,116,115,0
objtool_L_str_100:
        db 117,115,101,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,32,102,111,114,32,98,105,110,97,114,121,32,111,114,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,32,102,111,114,32,69,76,70,54,52,0
objtool_L_str_101:
        db 112,97,100,100,105,110,103,32,114,101,113,117,105,114,101,115,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,111,114,32,97,32,98,105,110,97,114,121,32,114,101,115,111,117,114,99,101,0
objtool_L_str_102:
        db 45,45,105,110,116,101,114,108,101,97,118,101,32,114,101,113,117,105,114,101,115,32,45,45,98,121,116,101,32,97,110,100,32,97,32,114,97,110,103,101,32,119,105,116,104,105,110,32,116,104,101,32,115,116,114,105,100,101,0
objtool_L_str_103:
        db 98,105,110,97,114,121,0
objtool_L_str_104:
        db 105,104,101,120,0
objtool_L_str_105:
        db 115,114,101,99,0
objtool_L_str_106:
        db 101,108,102,54,52,45,120,56,54,45,54,52,0
objtool_L_str_107:
        db 112,101,45,120,56,54,45,54,52,0
objtool_L_str_108:
        db 112,101,105,45,120,56,54,45,54,52,0
objtool_L_str_109:
        db 99,97,110,110,111,116,32,98,111,116,104,32,115,101,116,32,97,110,100,32,97,100,106,117,115,116,32,97,32,115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,0
objtool_L_str_110:
        db 99,97,110,110,111,116,32,114,101,97,100,32,114,101,110,97,109,101,32,102,105,108,101,32,111,114,32,109,97,112,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_111:
        db 101,109,112,116,121,44,32,111,118,101,114,115,105,122,101,100,32,111,114,32,117,110,114,101,97,100,97,98,108,101,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_112:
        db 101,120,112,101,99,116,101,100,32,116,119,111,32,110,97,109,101,115,32,112,101,114,32,114,101,110,97,109,101,32,108,105,110,101,0
objtool_L_str_113:
        db 105,110,118,97,108,105,100,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_114:
        db 239,187,191,0
objtool_L_str_115:
        db 111,98,106,99,111,112,121,58,32,0
objtool_L_str_116:
        db 58,0
objtool_L_str_117:
        db 58,32,105,103,110,111,114,105,110,103,32,101,120,116,114,97,32,116,101,120,116,32,105,110,32,115,121,109,98,111,108,32,108,105,115,116,13,10,0
objtool_L_str_118:
        db 116,111,111,32,109,97,110,121,32,115,121,109,98,111,108,32,114,117,108,101,115,0
objtool_L_str_119:
        db 109,117,108,116,105,112,108,101,32,114,101,100,101,102,105,110,105,116,105,111,110,115,32,111,102,32,111,110,101,32,115,121,109,98,111,108,0
objtool_L_str_120:
        db 100,117,112,108,105,99,97,116,101,32,115,121,109,98,111,108,32,114,101,110,97,109,101,32,116,97,114,103,101,116,0
objtool_L_str_121:
        db 100,117,112,108,105,99,97,116,101,32,97,100,100,101,100,32,115,121,109,98,111,108,0
objtool_L_str_122:
        db 108,111,99,97,108,0
objtool_L_str_123:
        db 103,108,111,98,97,108,0
objtool_L_str_124:
        db 101,120,112,111,114,116,0
objtool_L_str_125:
        db 119,101,97,107,0
objtool_L_str_126:
        db 102,117,110,99,116,105,111,110,0
objtool_L_str_127:
        db 111,98,106,101,99,116,0
objtool_L_str_128:
        db 98,101,102,111,114,101,61,0
objtool_L_str_129:
        db 115,101,99,116,105,111,110,32,98,111,116,104,32,99,111,112,105,101,100,32,97,110,100,32,114,101,109,111,118,101,100,0
objtool_L_str_130:
        db 97,108,108,111,99,0
objtool_L_str_131:
        db 99,111,100,101,0
objtool_L_str_132:
        db 100,97,116,97,0
objtool_L_str_133:
        db 114,101,97,100,111,110,108,121,0
objtool_L_str_134:
        db 99,111,110,116,101,110,116,115,0
objtool_L_str_135:
        db 108,111,97,100,0
objtool_L_str_136:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,100,97,116,101,115,0
objtool_L_str_137:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,111,114,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_138:
        db 99,111,110,102,108,105,99,116,105,110,103,32,111,114,32,112,114,111,116,101,99,116,101,100,32,111,117,116,112,117,116,32,112,97,116,104,0
objtool_L_str_139:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,101,99,116,105,111,110,32,102,105,108,101,32,111,114,32,112,97,121,108,111,97,100,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_140:
        db 99,111,112,121,32,0
objtool_L_str_141:
        db 32,45,62,32,0
objtool_L_str_142:
        db 33,60,97,114,99,104,62,10,0
objtool_L_str_143:
        db 99,97,110,110,111,116,32,115,97,118,101,32,115,101,99,116,105,111,110,32,100,117,109,112,0
objtool_L_str_144:
        db 99,97,110,110,111,116,32,115,97,118,101,32,111,117,116,112,117,116,0
objtool_L_str_145:
        db 99,97,110,110,111,116,32,115,101,116,32,111,117,116,112,117,116,32,100,97,116,101,115,0
objtool_L_str_146:
        db 48,58,0
objtool_L_str_147:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,32,115,101,99,116,105,111,110,32,102,114,111,109,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_148:
        db 99,97,110,110,111,116,32,102,108,97,116,116,101,110,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_149:
        db 105,110,118,97,108,105,100,32,83,121,115,116,101,109,32,86,32,111,114,32,66,83,68,32,97,114,99,104,105,118,101,0
objtool_L_str_150:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,97,114,99,104,105,118,101,0
objtool_L_str_151:
        db 117,110,101,120,112,101,99,116,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,32,102,111,114,109,97,116,0
objtool_L_str_152:
        db 117,110,114,101,99,111,103,110,105,122,101,100,32,105,110,100,101,120,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,0
objtool_L_str_153:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_154:
        db 35,49,47,0
objtool_L_str_155:
        db 97,114,99,104,105,118,101,32,111,114,32,115,121,109,98,111,108,32,105,110,100,101,120,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_156:
        db 47,83,89,77,54,52,47,0
objtool_L_str_157:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
objtool_L_str_158:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
objtool_L_str_159:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
objtool_L_str_160:
        db 95,95,46,83,89,77,68,69,70,0
objtool_L_str_161:
        db 49,48,48,54,52,52,0
objtool_L_str_162:
        db 105,110,118,97,108,105,100,32,65,77,68,54,52,32,115,104,111,114,116,32,105,109,112,111,114,116,32,104,101,97,100,101,114,0
objtool_L_str_163:
        db 98,97,100,32,105,109,112,111,114,116,32,115,105,122,101,0
objtool_L_str_164:
        db 98,97,100,32,105,109,112,111,114,116,32,112,97,100,100,105,110,103,0
objtool_L_str_165:
        db 98,97,100,32,105,109,112,111,114,116,32,116,121,112,101,32,111,114,32,111,114,100,105,110,97,108,0
objtool_L_str_166:
        db 105,110,118,97,108,105,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_167:
        db 117,110,101,120,112,101,99,116,101,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,100,97,116,97,0
objtool_L_str_168:
        db 99,97,110,110,111,116,32,99,104,97,110,103,101,32,97,100,100,114,101,115,115,101,115,32,105,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_169:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,105,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_170:
        db 69,76,70,32,111,112,101,114,97,116,105,111,110,32,111,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_171:
        db 95,95,105,109,112,95,0
objtool_L_str_172:
        db 99,97,110,110,111,116,32,115,116,114,105,112,32,97,32,67,79,70,70,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_173:
        db 99,97,110,110,111,116,32,114,101,110,97,109,101,32,111,114,32,115,104,97,100,111,119,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_174:
        db 35,49,47,50,48,32,32,32,32,32,32,32,32,32,32,32,0
objtool_L_str_175:
        db 99,97,110,110,111,116,32,99,111,109,98,105,110,101,32,98,121,116,101,32,116,114,97,110,115,102,111,114,109,115,32,119,105,116,104,32,115,101,99,116,105,111,110,32,102,105,108,101,115,32,111,114,32,100,101,98,117,103,32,115,112,108,105,116,116,105,110,103,0
objtool_L_str_176:
        db 105,110,118,97,108,105,100,44,32,111,118,101,114,108,97,112,112,105,110,103,32,111,114,32,111,118,101,114,115,105,122,101,100,32,102,105,114,109,119,97,114,101,32,105,110,112,117,116,0
objtool_L_str_177:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
objtool_L_str_178:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,69,76,70,54,52,32,105,110,112,117,116,0
objtool_L_str_179:
        db 117,110,115,117,112,112,111,114,116,101,100,32,105,110,112,117,116,32,102,111,114,109,97,116,0
objtool_L_str_180:
        db 115,121,109,98,111,108,32,98,105,110,100,105,110,103,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_181:
        db 115,112,108,105,116,32,68,87,65,82,70,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,0
objtool_L_str_182:
        db 115,101,112,97,114,97,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_183:
        db 100,101,98,117,103,32,100,101,99,111,109,112,114,101,115,115,105,111,110,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,105,110,112,117,116,0
objtool_L_str_184:
        db 115,101,99,116,105,111,110,32,109,97,116,99,104,101,115,32,98,111,116,104,32,114,101,109,111,118,101,32,97,110,100,32,99,111,112,121,32,111,112,116,105,111,110,115,0
objtool_L_str_185:
        db 115,101,99,116,105,111,110,32,102,105,108,101,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,111,98,106,101,99,116,115,0
objtool_L_str_186:
        db 105,110,118,97,108,105,100,32,111,114,32,97,109,98,105,103,117,111,117,115,32,69,76,70,32,108,111,97,100,32,115,101,103,109,101,110,116,115,0
objtool_L_str_187:
        db 105,110,118,97,108,105,100,32,111,114,32,111,118,101,114,115,105,122,101,100,32,102,105,114,109,119,97,114,101,32,108,97,121,111,117,116,0
objtool_L_str_188:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,115,101,108,101,99,116,101,100,32,115,101,99,116,105,111,110,115,0
objtool_L_str_189:
        db 99,97,110,110,111,116,32,101,100,105,116,32,97,100,100,114,101,115,115,101,115,32,105,110,32,67,79,70,70,32,111,117,116,112,117,116,0
objtool_L_str_190:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,67,79,70,70,32,116,111,32,69,76,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_191:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,67,79,70,70,32,111,98,106,101,99,116,0
objtool_L_str_192:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,69,76,70,32,116,111,32,67,79,70,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_193:
        db 101,110,116,114,121,32,97,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_194:
        db 99,97,110,110,111,116,32,97,100,100,32,115,121,109,98,111,108,115,32,116,111,32,116,104,105,115,32,111,98,106,101,99,116,0
objtool_L_str_195:
        db 105,110,118,97,108,105,100,32,115,101,99,116,105,111,110,44,32,114,101,113,117,105,114,101,100,32,115,121,109,98,111,108,32,111,114,32,111,117,116,112,117,116,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_196:
        db 115,101,99,116,105,111,110,32,108,101,110,103,116,104,32,109,117,115,116,32,98,101,32,100,105,118,105,115,105,98,108,101,32,98,121,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
        align 16
ihex_byte.digits:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
objtool_L_str_197:
        db 127,69,76,70,2,1,1,0
objtool_L_str_198:
        db 46,100,97,116,97,0
objtool_L_str_199:
        db 46,115,121,109,116,97,98,0
objtool_L_str_200:
        db 46,115,116,114,116,97,98,0
objtool_L_str_201:
        db 46,115,104,115,116,114,116,97,98,0
objtool_L_str_202:
        db 1 dup 0
objtool_L_str_203:
        db 95,98,105,110,97,114,121,95,0
objtool_L_str_204:
        db 95,115,116,97,114,116,0
objtool_L_str_205:
        db 95,101,110,100,0
objtool_L_str_206:
        db 95,115,105,122,101,0
objtool_L_str_207:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,99,111,109,112,114,101,115,115,101,100,32,100,101,98,117,103,32,115,101,99,116,105,111,110,0
objtool_L_str_208:
        db 46,101,104,95,102,114,97,109,101,0
objtool_L_str_209:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
objtool_L_str_210:
        db 46,122,100,101,98,117,103,0
objtool_L_str_211:
        db 46,100,101,98,117,103,0
        align 16
coff_read.uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
objtool_L_str_212:
        db 46,115,116,97,98,0
objtool_L_str_213:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,105,46,0
objtool_L_str_214:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,116,46,0
objtool_L_str_215:
        db 97,109,98,105,103,117,111,117,115,32,115,101,99,116,105,111,110,32,110,97,109,101,0
objtool_L_str_216:
        db 115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_217:
        db 115,101,99,116,105,111,110,32,104,97,115,32,110,111,32,101,100,105,116,97,98,108,101,32,99,111,110,116,101,110,116,115,0
objtool_L_str_218:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,110,32,101,109,112,116,121,32,115,101,99,116,105,111,110,0
objtool_L_str_219:
        db 99,97,110,110,111,116,32,117,112,100,97,116,101,32,97,110,32,101,120,99,108,117,100,101,100,32,115,101,99,116,105,111,110,0
objtool_L_str_220:
        db 100,101,99,111,109,112,114,101,115,115,32,100,101,98,117,103,32,115,101,99,116,105,111,110,115,32,98,101,102,111,114,101,32,117,112,100,97,116,105,110,103,32,116,104,101,109,0
objtool_L_str_221:
        db 116,111,111,32,109,97,110,121,32,115,101,99,116,105,111,110,115,0
objtool_L_str_222:
        db 112,97,114,116,105,97,108,32,115,101,99,116,105,111,110,32,101,110,116,114,121,0
objtool_L_str_223:
        db 46,103,100,98,95,105,110,100,101,120,0
objtool_L_str_224:
        db 46,108,105,110,101,0
objtool_L_str_225:
        db 46,100,119,111,0
objtool_L_str_226:
        db 115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_227:
        db 111,118,101,114,108,97,112,112,105,110,103,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,115,101,99,116,105,111,110,115,0
objtool_L_str_228:
        db 112,97,100,100,101,100,32,98,105,110,97,114,121,32,101,120,99,101,101,100,115,32,102,105,108,101,32,108,105,109,105,116,0
objtool_L_str_229:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,114,101,108,111,99,97,116,105,111,110,115,0
objtool_L_str_230:
        db 46,76,0
objtool_L_str_231:
        db 99,97,110,110,111,116,32,105,110,116,101,114,108,101,97,118,101,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,115,121,109,98,111,108,115,0
        align 8
prepare_additions.zero:
        db 24 dup 0
objtool_L_str_232:
        db 46,115,121,109,116,97,98,95,115,104,110,100,120,0
objtool_L_str_233:
        db 46,114,101,108,97,0
objtool_L_str_234:
        db 76,36,0
objtool_L_str_235:
        db 46,107,54,52,46,108,105,110,101,46,0
objtool_L_str_236:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,0
objtool_L_str_237:
        db 98,101,102,111,114,101,32,115,121,109,98,111,108,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_238:
        db 97,109,98,105,103,117,111,117,115,32,111,114,32,105,110,118,97,108,105,100,32,97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,111,114,32,111,102,102,115,101,116,0
objtool_L_str_239:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
virtual at object_bss
        align 8
zlib_pos:
        rb 8
        align 8
zlib_end:
        rb 8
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
decompress:
        rb 1
        align 4
srec_force:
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
end virtual
