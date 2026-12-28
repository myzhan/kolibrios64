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
        xor r15d, r15d
        mov r14b, 1
        cmp r10b, 32
        jb objtool_LBB2_362
        cmp r9, 4094
        jg objtool_LBB2_362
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
        mov r14b, 1
        test r11d, r11d
        jne objtool_LBB2_362
        cmp r9, rsi
        je objtool_LBB2_362
        mov byte[r9 + rcx], 0
        inc r9
        mov qword[rdx + 8*rbx], r8
        inc rbx
        mov rsi, r9
        jmp objtool_LBB2_2
objtool_LBB2_23:
        test ebx, ebx
        js objtool_LBB2_361
objtool_LBB2_24:
        mov dword[lane_width], 1
        lea rdx, [paths]
        lea rax, [objtool_L_str_80]
        mov qword[rbp - 216], rax
        lea rsi, [files]
        xor r13d, r13d
        mov dword[rbp - 172], 0
        mov dword[rbp - 224], 0
        xor r15d, r15d
objtool_LBB2_25:
        cmp r13d, ebx
        jge objtool_LBB2_339
        movsxd rax, r13d
        mov r12, qword[rdx + 8*rax]
        test r15d, r15d
        jne objtool_LBB2_30
        cmp byte[r12], 45
        jne objtool_LBB2_30
        mov rdi, r12
        lea rsi, [objtool_L_str_11]
        call same
        test eax, eax
        je objtool_LBB2_32
        push 1
        pop r15
        jmp objtool_LBB2_41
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
        lea rsi, [objtool_L_str_12]
        call same
        test eax, eax
        jne objtool_LBB2_368
        mov rdi, r12
        lea rsi, [objtool_L_str_13]
        call same
        test eax, eax
        jne objtool_LBB2_368
        mov rdi, r12
        lea rsi, [objtool_L_str_14]
        call same
        mov r14b, 1
        test eax, eax
        jne objtool_LBB2_373
        mov rdi, r12
        lea rsi, [objtool_L_str_15]
        call same
        test eax, eax
        jne objtool_LBB2_373
        mov rdi, r12
        lea rsi, [objtool_L_str_16]
        call same
        test eax, eax
        je objtool_LBB2_38
        mov byte[wildcard], 1
        jmp objtool_LBB2_40
objtool_LBB2_38:
        mov rdi, r12
        lea rsi, [objtool_L_str_17]
        call same
        test eax, eax
        je objtool_LBB2_42
        mov byte[verbose], 1
objtool_LBB2_40:
        xor r15d, r15d
objtool_LBB2_41:
        lea rdx, [paths]
        lea rsi, [files]
        jmp objtool_LBB2_31
objtool_LBB2_42:
        cmp dword[rbp - 64], 0
        je objtool_LBB2_45
objtool_LBB2_43:
        mov rdi, r12
        lea rsi, [objtool_L_str_22]
        call same
        test eax, eax
        je objtool_LBB2_48
        mov byte[deterministic], 1
        jmp objtool_LBB2_40
objtool_LBB2_45:
        mov rdi, r12
        lea rsi, [objtool_L_str_18]
        call same
        test eax, eax
        jne objtool_LBB2_47
        mov rdi, r12
        lea rsi, [objtool_L_str_19]
        call same
        test eax, eax
        je objtool_LBB2_52
objtool_LBB2_47:
        mov byte[quiet_address], 0
        jmp objtool_LBB2_40
objtool_LBB2_48:
        mov rdi, r12
        lea rsi, [objtool_L_str_23]
        call same
        test eax, eax
        je objtool_LBB2_50
        mov byte[deterministic], 0
        jmp objtool_LBB2_40
objtool_LBB2_50:
        mov rdi, r12
        lea rsi, [objtool_L_str_24]
        call same
        push 1
        pop rcx
        test eax, eax
        je objtool_LBB2_55
objtool_LBB2_51:
        mov dword[dwo], ecx
        xor r15d, r15d
        mov byte[unused], r15b
        mov byte[debug], r15b
        mov byte[all], r15b
        mov byte[debug_only], r15b
        jmp objtool_LBB2_41
objtool_LBB2_52:
        mov rdi, r12
        lea rsi, [objtool_L_str_20]
        call same
        test eax, eax
        jne objtool_LBB2_54
        mov rdi, r12
        lea rsi, [objtool_L_str_21]
        call same
        test eax, eax
        je objtool_LBB2_43
objtool_LBB2_54:
        mov byte[quiet_address], 1
        jmp objtool_LBB2_40
objtool_LBB2_55:
        cmp dword[rbp - 64], 0
        je objtool_LBB2_58
objtool_LBB2_56:
        mov rdi, r12
        lea rsi, [objtool_L_str_26]
        call same
        test eax, eax
        je objtool_LBB2_59
        and dword[dwo], 0
        mov byte[debug_only], 1
        xor r15d, r15d
        mov byte[unused], r15b
        mov byte[debug], r15b
        mov byte[all], r15b
        jmp objtool_LBB2_41
objtool_LBB2_58:
        mov rdi, r12
        lea rsi, [objtool_L_str_25]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB2_51
        jmp objtool_LBB2_56
objtool_LBB2_59:
        mov rdi, r12
        lea rsi, [objtool_L_str_27]
        call same
        test eax, eax
        je objtool_LBB2_61
        mov byte[all], 1
        jmp objtool_LBB2_65
objtool_LBB2_61:
        mov rdi, r12
        lea rsi, [objtool_L_str_28]
        call same
        test eax, eax
        je objtool_LBB2_63
        mov byte[debug], 1
        jmp objtool_LBB2_65
objtool_LBB2_63:
        mov rdi, r12
        lea rsi, [objtool_L_str_29]
        call same
        test eax, eax
        je objtool_LBB2_66
        mov byte[unused], 1
objtool_LBB2_65:
        mov byte[debug_only], 0
        and dword[dwo], 0
        jmp objtool_LBB2_40
objtool_LBB2_66:
        mov rdi, r12
        lea rsi, [objtool_L_str_30]
        call same
        test eax, eax
        je objtool_LBB2_68
        mov al, 1
        mov byte[keep], al
        mov byte[keep_files], al
        jmp objtool_LBB2_40
objtool_LBB2_68:
        cmp dword[rbp - 64], 0
        je objtool_LBB2_71
objtool_LBB2_69:
        mov rdi, r12
        lea rsi, [objtool_L_str_33]
        call same
        test eax, eax
        je objtool_LBB2_73
        mov byte[locals], 1
        jmp objtool_LBB2_40
objtool_LBB2_71:
        mov rdi, r12
        lea rsi, [objtool_L_str_31]
        call same
        test eax, eax
        je objtool_LBB2_75
        mov al, 1
        mov byte[elf_rules], al
        mov byte[weaken_all], al
        jmp objtool_LBB2_40
objtool_LBB2_73:
        mov rdi, r12
        lea rsi, [objtool_L_str_34]
        call same
        test eax, eax
        je objtool_LBB2_77
        mov byte[temporary], 1
        jmp objtool_LBB2_40
objtool_LBB2_75:
        mov rdi, r12
        lea rsi, [objtool_L_str_32]
        call same
        test eax, eax
        je objtool_LBB2_69
        mov al, 1
        mov byte[elf_rules], al
        mov byte[localize_hidden], al
        jmp objtool_LBB2_40
objtool_LBB2_77:
        movzx r15d, byte[r12 + 1]
        cmp r15d, 45
        je objtool_LBB2_105
        test r15d, r15d
        je objtool_LBB2_375
        add r12, 2
        mov qword[rbp - 72], r12
objtool_LBB2_80:
        cmp r15b, 68
        je objtool_LBB2_92
        movzx eax, r15b
        cmp eax, 83
        je objtool_LBB2_96
        cmp eax, 85
        je objtool_LBB2_98
        cmp eax, 88
        je objtool_LBB2_91
        mov qword[rbp - 48], rax
        cmp eax, 118
        je objtool_LBB2_93
        cmp dword[rbp - 48], 119
        je objtool_LBB2_94
        cmp dword[rbp - 48], 120
        je objtool_LBB2_95
        cmp dword[rbp - 48], 0
        je objtool_LBB2_40
        cmp dword[rbp - 64], 0
        je objtool_LBB2_99
        cmp r15b, 115
        jne objtool_LBB2_99
        mov byte[all], 1
        jmp objtool_LBB2_102
objtool_LBB2_91:
        mov byte[temporary], 1
        jmp objtool_LBB2_104
objtool_LBB2_92:
        mov byte[deterministic], 1
        jmp objtool_LBB2_104
objtool_LBB2_93:
        mov byte[verbose], 1
        jmp objtool_LBB2_104
objtool_LBB2_94:
        mov byte[wildcard], 1
        jmp objtool_LBB2_104
objtool_LBB2_95:
        mov byte[locals], 1
        jmp objtool_LBB2_104
objtool_LBB2_96:
        and dword[dwo], 0
        mov byte[debug_only], 0
        cmp dword[rbp - 64], 0
        je objtool_LBB2_103
        mov byte[debug], 1
        jmp objtool_LBB2_104
objtool_LBB2_98:
        mov byte[deterministic], 0
        jmp objtool_LBB2_104
objtool_LBB2_99:
        mov rax, qword[rbp - 48]
        add eax, -66
        cmp eax, 45
        ja objtool_LBB2_163
        mov rcx, 154618822656
        bt rcx, rax
        jae objtool_LBB2_113
        mov byte[debug], 1
objtool_LBB2_102:
        mov byte[debug_only], 0
        and dword[dwo], 0
        jmp objtool_LBB2_104
objtool_LBB2_103:
        mov byte[all], 1
objtool_LBB2_104:
        mov rax, qword[rbp - 72]
        mov r15b, byte[rax]
        inc rax
        mov qword[rbp - 72], rax
        jmp objtool_LBB2_80
objtool_LBB2_105:
        mov rdi, r12
        push 61
        pop rsi
        call split
        mov qword[rbp - 72], rax
        mov rdi, r12
        lea rsi, [objtool_L_str_35]
        call same
        push 82
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_36]
        call same
        push 78
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_37]
        call same
        push 75
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_38]
        call same
        push 106
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_39]
        call same
        push 73
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_40]
        call same
        push 79
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_41]
        call same
        push 66
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        je objtool_LBB2_241
objtool_LBB2_112:
        cmp qword[rbp - 72], 0
        jne objtool_LBB2_117
        jmp objtool_LBB2_115
objtool_LBB2_113:
        mov rcx, 36283883795073
        bt rcx, rax
        jae objtool_LBB2_163
objtool_LBB2_114:
        mov rax, qword[rbp - 72]
        mov al, byte[rax]
        test al, al
        jne objtool_LBB2_118
objtool_LBB2_115:
        inc r13d
        xor r15d, r15d
        cmp r13d, ebx
        jge objtool_LBB2_375
        movsxd rax, r13d
        lea rcx, [paths]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 72], rax
        test rax, rax
        je objtool_LBB2_375
objtool_LBB2_117:
        mov rax, qword[rbp - 72]
        mov al, byte[rax]
objtool_LBB2_118:
        xor r15d, r15d
        test al, al
        jne objtool_LBB2_120
        mov rcx, qword[rbp - 48]
        add ecx, -261
        cmp ecx, -2
        jb objtool_LBB2_375
objtool_LBB2_120:
        cmp dword[rbp - 48], 79
        je objtool_LBB2_123
        cmp dword[rbp - 48], 73
        jne objtool_LBB2_124
        mov rdi, qword[rbp - 72]
        call format_code
        mov dword[input_format], eax
        jmp objtool_LBB2_174
objtool_LBB2_123:
        mov rdi, qword[rbp - 72]
        call format_code
        mov dword[output_format], eax
        jmp objtool_LBB2_174
objtool_LBB2_124:
        mov rcx, qword[rbp - 48]
        add ecx, -267
        cmp ecx, 2
        ja objtool_LBB2_132
        xor edx, edx
        mov rcx, qword[rbp - 48]
        cmp ecx, 269
        sete dl
        xor edx, 3
        cmp ecx, 268
        push 1
        pop rcx
        cmove edx, ecx
        mov dword[rbp - 80], edx
        mov r12, qword[rbp - 72]
        xor ecx, ecx
objtool_LBB2_126:
        cmp al, 43
        je objtool_LBB2_130
        movzx eax, al
        cmp eax, 45
        je objtool_LBB2_130
        test eax, eax
        je objtool_LBB2_138
        cmp eax, 61
        jne objtool_LBB2_131
        jmp objtool_LBB2_139
objtool_LBB2_130:
        mov rcx, r12
objtool_LBB2_131:
        mov al, byte[r12 + 1]
        inc r12
        jmp objtool_LBB2_126
objtool_LBB2_132:
        mov rcx, qword[rbp - 48]
        add ecx, -265
        cmp ecx, 1
        ja objtool_LBB2_154
        cmp al, 45
        jne objtool_LBB2_135
        cmp dword[rbp - 48], 266
        je objtool_LBB2_838
objtool_LBB2_135:
        mov rdi, qword[rbp - 72]
        lea rsi, [rbp - 336]
        call symbol_value
        test eax, eax
        je objtool_LBB2_838
        mov byte[padding], 1
        mov r15, qword[rbp - 336]
        cmp dword[rbp - 48], 266
        jne objtool_LBB2_166
        mov qword[pad_to], r15
        jmp objtool_LBB2_174
objtool_LBB2_138:
        mov r12, rcx
objtool_LBB2_139:
        test r12, r12
        je objtool_LBB2_836
        cmp r12, qword[rbp - 72]
        je objtool_LBB2_836
        movzx eax, byte[r12 + 1]
        cmp eax, 43
        je objtool_LBB2_836
        cmp eax, 45
        je objtool_LBB2_836
        cmp byte[r12], 61
        je objtool_LBB2_146
        movzx eax, byte[r12 - 1]
        cmp eax, 43
        je objtool_LBB2_836
        cmp eax, 45
        je objtool_LBB2_836
objtool_LBB2_146:
        lea rdi, [r12 + 1]
        lea rsi, [rbp - 336]
        call symbol_value
        test eax, eax
        je objtool_LBB2_836
        mov al, byte[r12]
        mov byte[rbp - 104], al
        mov byte[r12], 0
        mov eax, dword[address_count]
        xor ecx, ecx
        mov qword[rbp - 56], rcx
        test eax, eax
        mov ecx, 0
        mov qword[rbp - 96], rax
        cmovg ecx, eax
        mov qword[rbp - 88], rcx
        lea r12, [addresses]
        lea r15, [addresses+17]
        xor eax, eax
        mov qword[rbp - 48], rax
objtool_LBB2_148:
        mov rax, qword[rbp - 88]
        cmp rax, qword[rbp - 48]
        je objtool_LBB2_172
        mov rsi, qword[r15 - 17]
        mov rdi, qword[rbp - 72]
        call same
        test eax, eax
        je objtool_LBB2_153
        movzx eax, byte[r15]
        test dword[rbp - 80], eax
        je objtool_LBB2_153
        cmp byte[rbp - 104], 61
        sete cl
        cmp byte[r15 - 1], 61
        setne dl
        cmp cl, dl
        je objtool_LBB2_833
        cmp dword[rbp - 80], eax
        je objtool_LBB2_169
objtool_LBB2_153:
        inc qword[rbp - 48]
        add r15, 24
        add r12, 24
        mov rax, qword[rbp - 56]
        inc eax
        mov qword[rbp - 56], rax
        jmp objtool_LBB2_148
objtool_LBB2_154:
        mov rcx, qword[rbp - 48]
        add ecx, -263
        cmp ecx, 2
        jb objtool_LBB2_157
        cmp dword[rbp - 48], 105
        je objtool_LBB2_157
        cmp dword[rbp - 48], 98
        jne objtool_LBB2_184
objtool_LBB2_157:
        xor ecx, ecx
        cmp al, 43
        sete cl
        mov rax, qword[rbp - 72]
        mov al, byte[rax + rcx]
        test al, al
        je objtool_LBB2_831
        mov rdx, qword[rbp - 72]
        lea rsi, [rdx + rcx]
        inc rsi
        xor ecx, ecx
objtool_LBB2_159:
        test al, al
        je objtool_LBB2_176
        movsx edx, al
        lea edi, [rdx - 48]
        cmp edi, 9
        ja objtool_LBB2_831
        mov eax, -2147483601
        sub eax, edx
        xor edx, edx
        push 10
        pop r8
        div r8d
        cmp ecx, eax
        ja objtool_LBB2_831
        imul ecx, ecx, 10
        add ecx, edi
        mov al, byte[rsi]
        inc rsi
        jmp objtool_LBB2_159
objtool_LBB2_163:
        cmp dword[rbp - 64], 0
        jne objtool_LBB2_839
        movzx eax, r15b
        add eax, -71
        cmp eax, 34
        ja objtool_LBB2_839
        mov rcx, 17314152481
        bt rcx, rax
        jb objtool_LBB2_114
        jmp objtool_LBB2_839
objtool_LBB2_166:
        cmp r15, 256
        jb objtool_LBB2_168
        lea rdi, [objtool_L_str_79]
        call print
objtool_LBB2_168:
        mov byte[gap_byte], r15b
        jmp objtool_LBB2_174
objtool_LBB2_169:
        mov rax, qword[rbp - 96]
        dec eax
        mov dword[address_count], eax
        mov rcx, qword[rbp - 56]
        cmp ecx, eax
        mov qword[rbp - 96], rax
        cmovle ecx, eax
objtool_LBB2_170:
        cmp qword[rbp - 48], rcx
        je objtool_LBB2_172
        mov rax, qword[r12 + 40]
        mov qword[r12 + 16], rax
        movups xmm0, dqword[r12 + 24]
        movups dqword[r12], xmm0
        add r12, 24
        dec rcx
        jmp objtool_LBB2_170
objtool_LBB2_172:
        cmp dword[rbp - 96], 128
        je objtool_LBB2_836
        mov rcx, qword[rbp - 96]
        lea eax, [rcx + 1]
        mov dword[address_count], eax
        movsxd rax, ecx
        imul rax, rax, 24
        mov rcx, qword[rbp - 336]
        lea rdx, [addresses]
        mov rsi, qword[rbp - 72]
        mov qword[rax + rdx], rsi
        mov qword[rax + rdx + 8], rcx
        mov cl, byte[rbp - 104]
        mov byte[rax + rdx + 16], cl
        mov ecx, dword[rbp - 80]
        mov byte[rax + rdx + 17], cl
        mov byte[rax + rdx + 18], 0
objtool_LBB2_174:
        xor r15d, r15d
        cmp dword[input_format], 0
        js objtool_LBB2_375
        cmp dword[output_format], 0
        lea rdx, [paths]
        lea rsi, [files]
        jns objtool_LBB2_31
        jmp objtool_LBB2_375
objtool_LBB2_176:
        cmp dword[rbp - 48], 98
        je objtool_LBB2_178
        test ecx, ecx
        je objtool_LBB2_831
objtool_LBB2_178:
        cmp dword[rbp - 48], 263
        jne objtool_LBB2_180
        mov eax, ecx
        and eax, 1
        jne objtool_LBB2_832
objtool_LBB2_180:
        cmp dword[rbp - 48], 263
        je objtool_LBB2_192
        cmp dword[rbp - 48], 98
        je objtool_LBB2_238
        cmp dword[rbp - 48], 105
        jne objtool_LBB2_239
        mov dword[stride], ecx
        jmp objtool_LBB2_174
objtool_LBB2_184:
        cmp dword[rbp - 48], 270
        jb objtool_LBB2_193
        mov eax, dword[map_count]
        cmp rax, 128
        je objtool_LBB2_375
        mov rcx, qword[rbp - 48]
        add ecx, -270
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
        js objtool_LBB2_840
        cmp dword[rbp - 48], 6
        je objtool_LBB2_189
        test rax, rax
        je objtool_LBB2_840
objtool_LBB2_189:
        mov ecx, dword[map_count]
        lea edx, [rcx + 1]
        mov dword[map_count], edx
        lea rdx, [map_files]
        mov rsi, qword[rbp - 72]
        mov qword[rdx + 8*rcx], rsi
        add dword[map_size], eax
        mov rsi, qword[rbp - 56]
        lea rcx, [rsi + rax]
        mov qword[rbp - 80], rcx
        mov byte[rsi + rax], 0
        cmp dword[rbp - 48], 6
        lea rcx, [objtool_L_str_97]
        lea rdx, [objtool_L_str_96]
        cmove rcx, rdx
        mov qword[option_error], rcx
        mov rcx, rsi
objtool_LBB2_190:
        cmp rcx, qword[rbp - 80]
        jae objtool_LBB2_216
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne objtool_LBB2_190
        jmp objtool_LBB2_375
objtool_LBB2_192:
        mov dword[reverse_group], ecx
        jmp objtool_LBB2_174
objtool_LBB2_193:
        cmp dword[rbp - 48], 66
        je objtool_LBB2_267
        cmp dword[rbp - 48], 71
        je objtool_LBB2_269
        cmp dword[rbp - 48], 75
        je objtool_LBB2_270
        cmp dword[rbp - 48], 76
        je objtool_LBB2_271
        cmp dword[rbp - 48], 78
        je objtool_LBB2_272
        push 1
        pop rdi
        cmp dword[rbp - 48], 82
        je objtool_LBB2_287
        cmp dword[rbp - 48], 87
        je objtool_LBB2_273
        cmp dword[rbp - 48], 97
        je objtool_LBB2_274
        cmp dword[rbp - 48], 102
        je objtool_LBB2_275
        cmp dword[rbp - 48], 106
        je objtool_LBB2_276
        cmp dword[rbp - 48], 110
        je objtool_LBB2_277
        cmp dword[rbp - 48], 111
        je objtool_LBB2_278
        cmp dword[rbp - 48], 112
        je objtool_LBB2_281
        cmp dword[rbp - 48], 114
        je objtool_LBB2_282
        cmp dword[rbp - 48], 117
        je objtool_LBB2_283
        cmp dword[rbp - 48], 256
        je objtool_LBB2_284
        cmp dword[rbp - 48], 257
        je objtool_LBB2_285
        cmp dword[rbp - 48], 262
        je objtool_LBB2_289
        cmp dword[rbp - 48], 259
        je objtool_LBB2_296
        cmp dword[rbp - 48], 260
        je objtool_LBB2_297
        cmp dword[rbp - 48], 261
        je objtool_LBB2_298
        cmp dword[rbp - 48], 258
        jne objtool_LBB2_375
        mov rdi, qword[rbp - 72]
        mov qword[symbol_prefix], rdi
        call length
        mov dword[prefix_len], eax
        jmp objtool_LBB2_174
objtool_LBB2_216:
        cmp rax, 3
        jl objtool_LBB2_218
        mov r12, qword[rbp - 56]
        mov rdi, r12
        lea rsi, [objtool_L_str_98]
        call starts
        xor ecx, ecx
        test eax, eax
        setne cl
        lea rax, [rcx + 2*rcx]
        add r12, rax
        mov qword[rbp - 56], r12
objtool_LBB2_218:
        push 1
        pop rax
        mov dword[rbp - 104], eax
objtool_LBB2_219:
        mov rax, qword[rbp - 80]
        cmp qword[rbp - 56], rax
        jae objtool_LBB2_240
        mov rax, qword[rbp - 56]
        mov qword[rbp - 240], rax
objtool_LBB2_221:
        mov rax, qword[rbp - 80]
        cmp qword[rbp - 56], rax
        jae objtool_LBB2_228
        mov rax, qword[rbp - 56]
        movzx ecx, byte[rax]
        cmp ecx, 10
        je objtool_LBB2_225
        cmp ecx, 13
        je objtool_LBB2_225
        inc qword[rbp - 56]
        jmp objtool_LBB2_221
objtool_LBB2_225:
        mov rdx, qword[rbp - 56]
        lea rax, [rdx + 1]
        mov byte[rdx], 0
        cmp rax, qword[rbp - 80]
        jae objtool_LBB2_227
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
        jmp objtool_LBB2_228
objtool_LBB2_227:
        mov qword[rbp - 56], rax
objtool_LBB2_228:
        mov rdi, qword[rbp - 240]
        push 35
        pop rsi
        call split
        lea rdi, [rbp - 240]
        call map_field
        mov qword[rbp - 88], rax
        cmp byte[rax], 0
        je objtool_LBB2_237
        lea rdi, [rbp - 240]
        call map_field
        mov r12, rax
        cmp dword[rbp - 48], 6
        jne objtool_LBB2_232
        lea rdi, [rbp - 240]
        call map_field
        cmp byte[rax], 0
        jne objtool_LBB2_375
        mov rdi, qword[rbp - 88]
        mov rsi, r12
        call rename_pair
        test eax, eax
        jne objtool_LBB2_237
        jmp objtool_LBB2_375
objtool_LBB2_232:
        cmp byte[r12], 0
        je objtool_LBB2_236
        mov byte[rbp - 325], 0
        lea r12, [rbp - 325]
        mov ecx, dword[rbp - 104]
objtool_LBB2_234:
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
        ja objtool_LBB2_234
        lea rdi, [objtool_L_str_99]
        call print
        mov rdi, qword[rbp - 72]
        call print
        lea rdi, [objtool_L_str_100]
        call print
        mov rdi, r12
        call print
        lea rdi, [objtool_L_str_101]
        call print
objtool_LBB2_236:
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 88]
        call rule
        test eax, eax
        je objtool_LBB2_841
objtool_LBB2_237:
        inc dword[rbp - 104]
        jmp objtool_LBB2_219
objtool_LBB2_238:
        mov dword[lane], ecx
        push 1
        pop rax
        mov dword[rbp - 224], eax
        jmp objtool_LBB2_174
objtool_LBB2_239:
        mov dword[lane_width], ecx
        push 1
        pop rax
        mov dword[rbp - 172], eax
        jmp objtool_LBB2_174
objtool_LBB2_240:
        and qword[option_error], 0
        jmp objtool_LBB2_174
objtool_LBB2_241:
        cmp dword[rbp - 64], 0
        je objtool_LBB2_302
objtool_LBB2_242:
        mov rdi, r12
        lea rsi, [objtool_L_str_53]
        call same
        push 114
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_54]
        call same
        push 102
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_55]
        call same
        push 110
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        xor r15d, r15d
        cmp dword[rbp - 64], 0
        jne objtool_LBB2_375
        mov rdi, r12
        lea rsi, [objtool_L_str_56]
        call same
        mov ecx, 276
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_57]
        call same
        mov ecx, 274
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_58]
        call same
        mov ecx, 275
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_59]
        call same
        mov ecx, 281
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_60]
        call same
        mov ecx, 277
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_61]
        call same
        mov ecx, 278
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_62]
        call same
        mov ecx, 279
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_63]
        call same
        mov ecx, 280
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_64]
        call same
        mov ecx, 258
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_65]
        call same
        mov ecx, 259
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_66]
        call same
        mov ecx, 260
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_67]
        call same
        push 76
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_68]
        call same
        mov ecx, 256
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_69]
        call same
        push 71
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_70]
        call same
        push 87
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_71]
        call same
        mov ecx, 257
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_72]
        call same
        push 97
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_73]
        call same
        mov ecx, 262
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_74]
        call same
        mov ecx, 261
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_75]
        call same
        push 117
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_76]
        call same
        push 112
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        jmp objtool_LBB2_375
objtool_LBB2_267:
        mov rdi, qword[rbp - 72]
        lea rsi, [objtool_L_str_84]
        call same
        test eax, eax
        jne objtool_LBB2_174
        mov rdi, qword[rbp - 72]
        lea rsi, [objtool_L_str_85]
        call same
        jmp objtool_LBB2_288
objtool_LBB2_269:
        push 9
        jmp objtool_LBB2_286
objtool_LBB2_270:
        push 5
        jmp objtool_LBB2_286
objtool_LBB2_271:
        push 7
        jmp objtool_LBB2_286
objtool_LBB2_272:
        push 4
        jmp objtool_LBB2_286
objtool_LBB2_273:
        push 10
        jmp objtool_LBB2_286
objtool_LBB2_274:
        push 12
        jmp objtool_LBB2_286
objtool_LBB2_275:
        push 3
        jmp objtool_LBB2_286
objtool_LBB2_276:
        xor edi, edi
        jmp objtool_LBB2_287
objtool_LBB2_277:
        push 6
        jmp objtool_LBB2_286
objtool_LBB2_278:
        cmp dword[rbp - 64], 0
        je objtool_LBB2_375
        cmp qword[output_path], 0
        jne objtool_LBB2_375
        mov rax, qword[rbp - 72]
        mov qword[output_path], rax
        jmp objtool_LBB2_174
objtool_LBB2_281:
        push 14
        jmp objtool_LBB2_286
objtool_LBB2_282:
        push 2
        jmp objtool_LBB2_286
objtool_LBB2_283:
        push 13
        jmp objtool_LBB2_286
objtool_LBB2_284:
        push 8
        jmp objtool_LBB2_286
objtool_LBB2_285:
        push 11
objtool_LBB2_286:
        pop rdi
objtool_LBB2_287:
        mov rsi, qword[rbp - 72]
        call rule
objtool_LBB2_288:
        test eax, eax
        jne objtool_LBB2_174
        jmp objtool_LBB2_375
objtool_LBB2_289:
        mov rdi, qword[rbp - 72]
        push 61
        pop rsi
        call split
        mov qword[rbp - 56], rax
        test rax, rax
        je objtool_LBB2_843
        mov rax, qword[rbp - 72]
        cmp byte[rax], 0
        je objtool_LBB2_843
        mov rax, qword[rbp - 56]
        cmp byte[rax], 0
        je objtool_LBB2_843
        mov eax, dword[add_count]
        cmp eax, 128
        je objtool_LBB2_843
        imul r15, rax, 48
        add r15, 48
        xor ecx, ecx
objtool_LBB2_294:
        lea r12, [rcx + 48]
        cmp r15, r12
        je objtool_LBB2_313
        lea rax, [additions]
        mov rsi, qword[rcx + rax]
        mov rdi, qword[rbp - 72]
        call same
        mov rcx, r12
        test eax, eax
        je objtool_LBB2_294
        jmp objtool_LBB2_842
objtool_LBB2_296:
        mov rax, qword[rbp - 72]
        mov qword[section_prefix], rax
        jmp objtool_LBB2_174
objtool_LBB2_297:
        mov rax, qword[rbp - 72]
        mov qword[alloc_prefix], rax
        jmp objtool_LBB2_174
objtool_LBB2_298:
        movsxd r12, dword[rule_count]
        cmp r12, 128
        je objtool_LBB2_375
        push 12
        pop rdi
        lea rsi, [objtool_L_str_83]
        call find_rule
        test rax, rax
        jne objtool_LBB2_375
        push 13
        pop rdi
        lea rsi, [objtool_L_str_83]
        call find_rule
        test rax, rax
        jne objtool_LBB2_375
        imul rax, r12, 48
        lea rdx, [rules]
        mov dword[rax + rdx], 12
        lea rcx, [objtool_L_str_83]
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
        jmp objtool_LBB2_174
objtool_LBB2_302:
        mov rdi, r12
        lea rsi, [objtool_L_str_42]
        call same
        mov ecx, 265
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_43]
        call same
        mov ecx, 266
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_44]
        call same
        mov ecx, 267
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_45]
        call same
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_46]
        call same
        mov ecx, 268
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_47]
        call same
        mov ecx, 269
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_48]
        call same
        mov ecx, 263
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_49]
        call same
        push 98
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_50]
        call same
        mov ecx, 264
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_51]
        call same
        test eax, eax
        je objtool_LBB2_242
        mov rcx, qword[rbp - 72]
        test rcx, rcx
        lea rax, [objtool_L_str_52]
        cmove rcx, rax
        mov qword[rbp - 72], rcx
        push 105
        pop rax
        mov qword[rbp - 48], rax
        jmp objtool_LBB2_117
objtool_LBB2_313:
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
        je objtool_LBB2_316
        mov rcx, qword[rbp - 56]
        cmp byte[rcx], 0
        je objtool_LBB2_843
        mov rcx, qword[rbp - 56]
        mov qword[rbp - 328], rcx
        mov qword[rbp - 56], rax
objtool_LBB2_316:
        mov rdi, qword[rbp - 56]
        lea rsi, [rbp - 312]
        call symbol_value
        test eax, eax
        je objtool_LBB2_843
        xor r15d, r15d
        mov rax, qword[rbp - 48]
        neg rax
        mov eax, 0
        sbb eax, eax
        or eax, 1
        mov dword[rbp - 72], eax
        mov rax, qword[rbp - 320]
        mov qword[rbp - 56], rax
objtool_LBB2_318:
        mov eax, dword[rbp - 72]
objtool_LBB2_319:
        mov dword[rbp - 72], eax
        mov r12, qword[rbp - 48]
        mov ecx, r15d
objtool_LBB2_320:
        mov r15d, ecx
        test r12, r12
        je objtool_LBB2_338
        mov rdi, r12
        push 44
        pop rsi
        call split
        mov qword[rbp - 48], rax
        mov rdi, r12
        lea rsi, [objtool_L_str_106]
        call same
        test eax, eax
        jne objtool_LBB2_330
        mov rdi, r12
        lea rsi, [objtool_L_str_107]
        call same
        test eax, eax
        jne objtool_LBB2_329
        mov rdi, r12
        lea rsi, [objtool_L_str_108]
        call same
        test eax, eax
        jne objtool_LBB2_329
        mov rdi, r12
        lea rsi, [objtool_L_str_109]
        call same
        test eax, eax
        jne objtool_LBB2_331
        mov rdi, r12
        lea rsi, [objtool_L_str_110]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB2_327
        mov rdi, r12
        lea rsi, [objtool_L_str_111]
        call same
        push 1
        pop rcx
        test eax, eax
        je objtool_LBB2_335
objtool_LBB2_327:
        mov r12, qword[rbp - 48]
        test r15d, r15d
        je objtool_LBB2_320
        mov r12, qword[rbp - 48]
        cmp r15d, ecx
        je objtool_LBB2_320
        jmp objtool_LBB2_843
objtool_LBB2_329:
        push 1
        jmp objtool_LBB2_332
objtool_LBB2_330:
        xor eax, eax
        jmp objtool_LBB2_333
objtool_LBB2_331:
        push 2
objtool_LBB2_332:
        pop rax
objtool_LBB2_333:
        cmp dword[rbp - 72], 0
        js objtool_LBB2_319
        cmp dword[rbp - 72], eax
        je objtool_LBB2_319
        jmp objtool_LBB2_843
objtool_LBB2_335:
        mov rdi, r12
        lea rsi, [objtool_L_str_112]
        call starts
        test eax, eax
        je objtool_LBB2_843
        cmp byte[r12 + 7], 0
        je objtool_LBB2_843
        add r12, 7
        cmp qword[rbp - 56], 0
        mov qword[rbp - 56], r12
        je objtool_LBB2_318
        jmp objtool_LBB2_843
objtool_LBB2_338:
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
        jmp objtool_LBB2_174
objtool_LBB2_339:
        mov esi, dword[address_count]
        mov eax, dword[output_format]
        xor ecx, ecx
        cmp eax, 1
        sete cl
        inc ecx
        xor edx, edx
        test esi, esi
        cmovle esi, edx
        imul rsi, rsi, 24
        add rsi, 24
        lea rdi, [addresses]
        push 1
        pop r13
objtool_LBB2_340:
        lea r8, [rdx + 24]
        cmp rsi, r8
        je objtool_LBB2_343
        movzx r9d, byte[rdx + rdi + 17]
        mov rdx, r8
        test ecx, r9d
        jne objtool_LBB2_340
        lea rax, [objtool_L_str_86]
        jmp objtool_LBB2_370
objtool_LBB2_343:
        cmp byte[padding], 1
        jne objtool_LBB2_350
        cmp eax, 1
        je objtool_LBB2_350
        cmp dword[input_format], 1
        jne objtool_LBB2_369
        cmp eax, 3
        je objtool_LBB2_369
        test byte[editing], 1
        jne objtool_LBB2_369
        cmp dword[dwo], 0
        jne objtool_LBB2_369
        test byte[debug_only], 1
        jne objtool_LBB2_369
objtool_LBB2_350:
        mov eax, dword[stride]
        test eax, eax
        mov r8d, dword[rbp - 64]
        mov ecx, dword[rbp - 224]
        jne objtool_LBB2_363
        test ecx, ecx
        jne objtool_LBB2_363
        cmp dword[rbp - 172], 0
        jne objtool_LBB2_363
objtool_LBB2_353:
        mov eax, dword[file_count]
        xor r15d, r15d
        mov r14b, 1
        test eax, eax
        je objtool_LBB2_377
        cmp eax, 2
        jl objtool_LBB2_357
        test r8d, r8d
        je objtool_LBB2_357
        cmp qword[output_path], 0
        jne objtool_LBB2_377
objtool_LBB2_357:
        test r8d, r8d
        je objtool_LBB2_825
        mov eax, dword[rule_count]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        imul rdx, rax, 48
        push 1
        pop rsi
        xor eax, eax
        lea rdi, [rules]
objtool_LBB2_359:
        cmp rdx, rcx
        je objtool_LBB2_817
        cmp dword[rcx + rdi], 4
        cmove eax, esi
        add rcx, 48
        jmp objtool_LBB2_359
objtool_LBB2_361:
        xor r15d, r15d
        mov r14b, 1
        jmp objtool_LBB2_376
objtool_LBB2_362:
        mov ebx, eax
        jmp objtool_LBB2_376
objtool_LBB2_363:
        test ecx, ecx
        je objtool_LBB2_366
        sub eax, dword[lane]
        jbe objtool_LBB2_366
        cmp dword[lane_width], eax
        jbe objtool_LBB2_353
objtool_LBB2_366:
        lea rax, [objtool_L_str_88]
objtool_LBB2_367:
        mov qword[option_error], rax
        jmp objtool_LBB2_372
objtool_LBB2_368:
        xor r14d, r14d
        push 2
        jmp objtool_LBB2_374
objtool_LBB2_369:
        lea rax, [objtool_L_str_87]
objtool_LBB2_370:
        mov qword[option_error], rax
objtool_LBB2_371:
        mov r8d, dword[rbp - 64]
objtool_LBB2_372:
        test r8d, r8d
        lea rax, [objtool_L_str_1]
        lea rdi, [objtool_L_str]
        cmove rdi, rax
        jmp objtool_LBB2_378
objtool_LBB2_373:
        push 3
objtool_LBB2_374:
        pop r15
objtool_LBB2_375:
        push 1
        pop r13
objtool_LBB2_376:
        mov r8d, dword[rbp - 64]
objtool_LBB2_377:
        test r8d, r8d
        lea rax, [objtool_L_str_1]
        lea rdi, [objtool_L_str]
        cmove rdi, rax
        cmp qword[option_error], 0
        je objtool_LBB2_381
objtool_LBB2_378:
        call print
        lea rdi, [objtool_L_str_2]
        call print
        mov rdi, qword[option_error]
        call print
        lea rdi, [objtool_L_str_3]
objtool_LBB2_379:
        call print
objtool_LBB2_380:
        mov eax, r13d
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB2_381:
        cmp r15d, 1
        je objtool_LBB2_384
        cmp r15d, 3
        jne objtool_LBB2_808
        call print
        lea rdi, [objtool_L_str_4]
        call print
        xor r13d, r13d
        jmp objtool_LBB2_380
objtool_LBB2_384:
        mov qword[rbp - 72], rdi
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
        je objtool_LBB2_816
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
        je objtool_LBB2_387
        movzx ecx, byte[editing]
        shl ecx, 26
        add rax, rcx
        mov qword[name_buffer], rax
        mov edx, dword[prefix_len]
        mov rdi, rax
        call memcpy
objtool_LBB2_387:
        lea r14, [files]
        lea r15, [rules]
        xor r12d, r12d
        xor r13d, r13d
objtool_LBB2_388:
        movsxd rax, dword[file_count]
        cmp r12, rax
        jge objtool_LBB2_809
        mov qword[rbp - 64], r12
        mov r12, qword[r14 + 8*r12]
        mov rax, qword[output_path]
        test rax, rax
        cmove rax, r12
        mov qword[rbp - 224], rax
        and dword[name_conflict], 0
        and qword[transform_error], 0
        mov rsi, qword[source_bytes]
        mov rdi, r12
        mov edx, 67108864
        call snapshot
        lea rbx, [objtool_L_str_120]
        test rax, rax
        js objtool_LBB2_721
        mov dword[input_size], eax
        call dump_only
        test eax, eax
        setne al
        cmp qword[output_path], 0
        sete cl
        and cl, al
        mov byte[rbp - 172], cl
        cmp byte[editing], 0
        jne objtool_LBB2_494
        cmp dword[dumps], 0
        jne objtool_LBB2_494
        cmp dword[map_count], 0
        jne objtool_LBB2_494
objtool_LBB2_393:
        mov qword[rbp - 216], r13
        cmp byte[verbose], 1
        jne objtool_LBB2_395
        lea rdi, [objtool_L_str_123]
        call print
        mov rdi, r12
        call print
        lea rdi, [objtool_L_str_124]
        call print
        mov rdi, qword[rbp - 224]
        call print
        lea rdi, [objtool_L_str_3]
        call print
objtool_LBB2_395:
        cmp dword[input_format], 1
        je objtool_LBB2_516
        mov r13d, dword[input_size]
        cmp r13d, 8
        jb objtool_LBB2_516
        mov rbx, qword[source_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_125]
        call starts
        test eax, eax
        je objtool_LBB2_516
        mov qword[rbp - 48], rbx
        cmp dword[dumps], 0
        lea rax, [objtool_L_str_129]
        jne objtool_LBB2_709
        cmp dword[output_format], 1
        lea rax, [objtool_L_str_130]
        je objtool_LBB2_709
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
        mov qword[rbp - 152], rax
        mov dword[rbp - 168], 0
        mov dword[rbp - 128], 0
        mov dword[rbp - 104], 0
        xor eax, eax
        mov qword[rbp - 88], rax
        xor eax, eax
        mov qword[rbp - 136], rax
        push 4
        pop rax
        mov dword[rbp - 96], eax
        push 8
        pop rax
        mov esi, eax
objtool_LBB2_401:
        mov ebx, r13d
        sub ebx, esi
        mov qword[rbp - 80], rcx
        jbe objtool_LBB2_556
        mov qword[rbp - 56], rsi
        cmp ebx, 60
        jb objtool_LBB2_707
        mov r12d, dword[rbp - 56]
        add r12, qword[rbp - 48]
        cmp byte[r12 + 58], 96
        jne objtool_LBB2_707
        cmp byte[r12 + 59], 10
        jne objtool_LBB2_707
        lea rdi, [r12 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_707
        lea rdi, [r12 + 28]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_707
        lea rdi, [r12 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_707
        lea rdi, [r12 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_707
        lea rdi, [r12 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 140]
        call ar_number
        test eax, eax
        je objtool_LBB2_707
        mov edi, dword[rbp - 140]
        mov eax, edi
        and eax, 1
        lea edx, [rax + rdi]
        add ebx, -60
        cmp edx, ebx
        ja objtool_LBB2_707
        lea r8, [r12 + 60]
        test eax, eax
        je objtool_LBB2_413
        cmp byte[r8 + rdi], 10
        jne objtool_LBB2_707
objtool_LBB2_413:
        lea rcx, [r12 + 59]
        push 15
        pop rax
        xor r14d, r14d
objtool_LBB2_414:
        cmp r14, 16
        je objtool_LBB2_707
        mov r15d, eax
        inc r14
        dec rax
        cmp byte[r12 + r15], 32
        je objtool_LBB2_414
        cmp r14d, 16
        jne objtool_LBB2_419
        cmp byte[r12], 47
        jne objtool_LBB2_419
        mov rsi, qword[rbp - 56]
        cmp esi, 8
        je objtool_LBB2_423
        jmp objtool_LBB2_424
objtool_LBB2_419:
        mov qword[rbp - 160], rcx
        mov qword[rbp - 184], r8
        mov qword[rbp - 120], rdi
        mov qword[rbp - 200], rdx
        push 17
        pop rbx
        sub rbx, r14
        mov rdi, r12
        mov esi, ebx
        lea rdx, [objtool_L_str_138]
        call ar_label
        test eax, eax
        je objtool_LBB2_432
        mov rsi, qword[rbp - 56]
        cmp esi, 8
        mov rdx, qword[rbp - 200]
        mov rdi, qword[rbp - 120]
        mov r8, qword[rbp - 184]
        jne objtool_LBB2_424
        cmp r14d, 16
        push 8
        pop rax
        je objtool_LBB2_423
        mov dword[archive+48], 8
        mov dword[rbp - 96], eax
objtool_LBB2_423:
        mov qword[archive], r8
        mov dword[archive+24], edi
        mov rax, r8
        mov qword[rbp - 88], r8
        lea r15, [rules]
        jmp objtool_LBB2_473
objtool_LBB2_424:
        cmp qword[rbp - 88], 0
        je objtool_LBB2_707
        cmp dword[rbp - 104], 0
        jne objtool_LBB2_707
        cmp dword[rbp - 96], 4
        jne objtool_LBB2_707
        cmp qword[rbp - 112], 0
        jne objtool_LBB2_707
        cmp r14d, 16
        jne objtool_LBB2_707
        mov rcx, qword[rbp - 80]
        mov eax, ecx
        and eax, 1
        add eax, ecx
        add eax, 68
        cmp dword[rbp - 56], eax
        jne objtool_LBB2_707
        mov qword[archive+8], r8
        mov dword[archive+28], edi
        mov dword[rbp - 104], 0
        mov rax, r8
        mov qword[rbp - 112], r8
        mov rax, qword[rbp - 80]
        mov edi, eax
        push 4
        pop rax
        mov dword[rbp - 96], eax
objtool_LBB2_431:
        lea r15, [rules]
        mov rsi, qword[rbp - 56]
        jmp objtool_LBB2_473
objtool_LBB2_432:
        cmp r14d, 15
        mov rdx, qword[rbp - 200]
        mov rsi, qword[rbp - 120]
        mov r8, qword[rbp - 184]
        jne objtool_LBB2_443
        cmp byte[r12], 47
        jne objtool_LBB2_455
        cmp byte[r12 + 1], 47
        jne objtool_LBB2_455
        cmp qword[rbp - 136], 0
        jne objtool_LBB2_707
        cmp dword[rbp - 152], 0
        jne objtool_LBB2_707
        cmp dword[rbp - 104], 0
        jne objtool_LBB2_707
        mov qword[archive+16], r8
        mov dword[archive+32], esi
        xor eax, eax
objtool_LBB2_439:
        cmp rsi, rax
        je objtool_LBB2_478
        movzx ecx, byte[r8 + rax]
        cmp ecx, 10
        je objtool_LBB2_478
        test ecx, ecx
        je objtool_LBB2_477
        inc rax
        jmp objtool_LBB2_439
objtool_LBB2_443:
        and dword[rbp - 336], 0
        cmp ebx, 3
        jb objtool_LBB2_456
        mov rdi, r12
        lea rsi, [objtool_L_str_136]
        call starts
        test eax, eax
        je objtool_LBB2_456
        cmp qword[rbp - 136], 0
        jne objtool_LBB2_707
        cmp qword[rbp - 88], 0
        je objtool_LBB2_448
        cmp dword[rbp - 104], 0
        je objtool_LBB2_707
objtool_LBB2_448:
        lea rdi, [r12 + 3]
        push 14
        pop rsi
        sub esi, r14d
        push 10
        pop rdx
        lea rcx, [rbp - 336]
        call ar_number
        test eax, eax
        je objtool_LBB2_707
        mov eax, dword[rbp - 336]
        mov qword[rbp - 192], rax
        test eax, eax
        je objtool_LBB2_707
        mov rax, qword[rbp - 192]
        cmp eax, dword[rbp - 120]
        ja objtool_LBB2_707
        cmp dword[rbp - 192], 272
        ja objtool_LBB2_707
        mov rax, qword[rbp - 192]
        mov rdx, qword[rbp - 120]
        mov rcx, qword[rbp - 160]
objtool_LBB2_453:
        mov r14, rax
        sub rax, 1
        jb objtool_LBB2_474
        cmp byte[rcx + r14], 0
        je objtool_LBB2_453
        jmp objtool_LBB2_475
objtool_LBB2_455:
        and dword[rbp - 336], 0
objtool_LBB2_456:
        and dword[archive+60], 0
        push 16
        pop rax
        sub rax, r14
        mov r14, rax
        cmp byte[r12 + r15], 47
        cmovne r14d, ebx
        xor eax, eax
        mov qword[rbp - 192], rax
        mov rbx, r12
objtool_LBB2_457:
        cmp byte[r12], 47
        jne objtool_LBB2_466
        inc r12
        lea esi, [r14 - 1]
        mov rdi, r12
        push 10
        pop rdx
        lea rcx, [rbp - 240]
        call ar_number
        test eax, eax
        je objtool_LBB2_707
        mov eax, dword[rbp - 240]
        cmp eax, dword[rbp - 168]
        jae objtool_LBB2_707
        test rax, rax
        je objtool_LBB2_462
        lea ecx, [rax - 1]
        cmp dword[rbp - 128], 0
        mov rdx, qword[rbp - 136]
        movzx ecx, byte[rdx + rcx]
        mov edx, 0
        push 10
        pop rsi
        cmove edx, esi
        cmp edx, ecx
        jne objtool_LBB2_707
objtool_LBB2_462:
        mov rcx, qword[rbp - 136]
        cmp byte[rcx + rax], 32
        jb objtool_LBB2_707
        mov r15, r14
objtool_LBB2_464:
        cmp dword[rbp - 152], 4096
        je objtool_LBB2_707
        mov rcx, qword[rbp - 152]
        mov eax, ecx
        inc ecx
        mov dword[archive+36], ecx
        imul rax, rax, 36
        mov rdi, qword[rbp - 120]
        mov r8, qword[rbp - 192]
        sub edi, r8d
        lea rdx, [archive]
        mov rsi, qword[rbp - 56]
        mov dword[rax + rdx + 76], esi
        mov dword[rax + rdx + 80], edi
        and dword[rax + rdx + 84], 0
        mov dword[rax + rdx + 88], r8d
        mov dword[rax + rdx + 92], r15d
        and qword[rax + rdx + 96], 0
        and dword[rax + rdx + 104], 0
        and word[rax + rdx + 108], 0
        mov byte[rax + rdx + 110], 0
        mov eax, ecx
        mov qword[rbp - 152], rax
        mov rcx, qword[rbp - 80]
        jmp objtool_LBB2_472
objtool_LBB2_466:
        mov rdi, rbx
        mov esi, r14d
        call ar_name
        test eax, eax
        je objtool_LBB2_707
        mov rdi, rbx
        mov esi, r14d
        lea rdx, [objtool_L_str_139]
        call ar_label
        mov dword[rbp - 160], eax
        mov rdi, rbx
        mov r15, r14
        mov esi, r14d
        lea rdx, [objtool_L_str_140]
        call ar_label
        mov r12d, eax
        mov r14b, 1
        test eax, eax
        jne objtool_LBB2_470
        mov rdi, rbx
        mov rsi, r15
        mov qword[rbp - 264], r15
        lea rdx, [objtool_L_str_141]
        call ar_label
        test eax, eax
        setne r14b
        or eax, dword[rbp - 160]
        jne objtool_LBB2_470
        mov rdi, rbx
        mov rsi, qword[rbp - 264]
        lea rdx, [objtool_L_str_142]
        call ar_label
        test eax, eax
        je objtool_LBB2_464
objtool_LBB2_470:
        cmp dword[rbp - 56], 8
        jne objtool_LBB2_707
        mov rsi, qword[rbp - 192]
        mov eax, esi
        mov rdx, qword[rbp - 184]
        add rdx, rax
        mov qword[archive], rdx
        mov rcx, qword[rbp - 120]
        sub ecx, esi
        mov dword[archive+24], ecx
        movzx eax, r14b
        lea eax, [4*rax + 4]
        mov dword[rbp - 104], eax
        mov dword[archive+40], eax
        mov dword[archive+56], 1
        mov dword[archive+44], esi
        or r12d, dword[rbp - 160]
        mov dword[archive+52], r12d
        mov rax, rdx
        mov qword[rbp - 88], rdx
        mov rsi, qword[rbp - 56]
objtool_LBB2_472:
        mov edi, ecx
        lea r15, [rules]
        mov rdx, qword[rbp - 200]
objtool_LBB2_473:
        add esi, edx
        add esi, 60
        mov ecx, edi
        jmp objtool_LBB2_401
objtool_LBB2_474:
        xor r14d, r14d
objtool_LBB2_475:
        mov rbx, qword[rbp - 184]
        mov dword[archive+56], 1
        mov rcx, qword[rbp - 56]
        mov rax, qword[rbp - 192]
        add eax, ecx
        add eax, 60
        add ecx, edx
        add ecx, 60
        or ecx, eax
        test cl, 7
        je objtool_LBB2_457
        and dword[archive+60], 0
        jmp objtool_LBB2_457
objtool_LBB2_477:
        mov dword[archive+68], 1
        push 1
        pop rax
        mov dword[rbp - 128], eax
objtool_LBB2_478:
        xor eax, eax
        mov qword[rbp - 152], rax
        xor ebx, ebx
        cmp dword[rbp - 128], 0
        sete bl
        mov r14d, 0
        push 10
        pop rax
        cmove r14d, eax
        neg ebx
        xor ecx, ecx
objtool_LBB2_479:
        cmp ecx, esi
        jae objtool_LBB2_493
        lea eax, [rcx + 1]
        mov edi, ecx
        cmp eax, esi
        jne objtool_LBB2_483
        mov al, byte[r8 + rdi]
        cmp al, r14b
        je objtool_LBB2_493
        cmp al, 10
        je objtool_LBB2_493
objtool_LBB2_483:
        cmp ecx, esi
        mov r15d, esi
        cmova r15d, ecx
        mov rax, rdi
objtool_LBB2_484:
        cmp rax, rsi
        jae objtool_LBB2_488
        cmp byte[r8 + rax], r14b
        je objtool_LBB2_487
        inc rax
        jmp objtool_LBB2_484
objtool_LBB2_487:
        mov r15d, eax
objtool_LBB2_488:
        cmp r15d, esi
        je objtool_LBB2_707
        cmp r15d, ecx
        je objtool_LBB2_707
        cmp dword[rbp - 128], 0
        jne objtool_LBB2_492
        lea eax, [r15 - 1]
        cmp byte[r8 + rax], 47
        jne objtool_LBB2_707
objtool_LBB2_492:
        add rdi, r8
        mov esi, ebx
        sub esi, ecx
        add esi, r15d
        call ar_name
        mov r8, qword[rbp - 184]
        mov rsi, qword[rbp - 120]
        mov rdx, qword[rbp - 200]
        add r15d, eax
        mov ecx, r15d
        test eax, eax
        jne objtool_LBB2_479
        jmp objtool_LBB2_707
objtool_LBB2_493:
        mov eax, esi
        mov dword[rbp - 168], esi
        mov rax, qword[rbp - 80]
        mov edi, eax
        mov dword[rbp - 104], 0
        mov rax, r8
        mov qword[rbp - 136], r8
        jmp objtool_LBB2_431
objtool_LBB2_494:
        cmp byte[rbp - 172], 0
        je objtool_LBB2_517
objtool_LBB2_495:
        xor ebx, ebx
objtool_LBB2_496:
        movsxd rax, dword[rule_count]
        cmp rbx, rax
        jge objtool_LBB2_527
        imul r14, rbx, 48
        cmp dword[r14 + r15], 12
        jl objtool_LBB2_515
        lea r15, [rules]
        mov rdi, qword[r14 + r15 + 16]
        lea rsi, [path_a]
        call normalize
        test eax, eax
        je objtool_LBB2_523
        cmp byte[rbp - 172], 0
        jne objtool_LBB2_501
        mov rdi, qword[rbp - 224]
        call distinct
        test eax, eax
        je objtool_LBB2_523
objtool_LBB2_501:
        lea rax, [r15 + r14]
        cmp dword[rax], 14
        jne objtool_LBB2_515
        mov rdi, r12
        call distinct
        test eax, eax
        je objtool_LBB2_525
        lea r15, [rules]
        lea rax, [r14 + r15]
        add rax, 16
        mov rdi, qword[rax]
        call writable
        test eax, eax
        je objtool_LBB2_523
        lea r14, [map_files]
        xor r15d, r15d
objtool_LBB2_505:
        mov eax, dword[map_count]
        cmp r15, rax
        jae objtool_LBB2_507
        mov rdi, qword[r14]
        call distinct
        inc r15
        add r14, 8
        test eax, eax
        jne objtool_LBB2_505
        jmp objtool_LBB2_525
objtool_LBB2_507:
        mov eax, dword[rule_count]
        lea r14, [rules+16]
        xor r15d, r15d
objtool_LBB2_508:
        movsxd rcx, eax
        cmp r15, rcx
        jge objtool_LBB2_515
        mov ecx, dword[r14 - 16]
        lea edx, [rcx - 12]
        cmp edx, 2
        jae objtool_LBB2_512
objtool_LBB2_510:
        mov rdi, qword[r14]
        call distinct
        test eax, eax
        je objtool_LBB2_525
        mov eax, dword[rule_count]
        jmp objtool_LBB2_514
objtool_LBB2_512:
        cmp ecx, 14
        jne objtool_LBB2_514
        cmp r15, rbx
        jb objtool_LBB2_510
objtool_LBB2_514:
        inc r15
        add r14, 48
        jmp objtool_LBB2_508
objtool_LBB2_515:
        inc rbx
        lea r15, [rules]
        jmp objtool_LBB2_496
objtool_LBB2_516:
        mov rdi, r12
        call rewrite_object
        jmp objtool_LBB2_710
objtool_LBB2_517:
        mov rdi, qword[rbp - 224]
        call writable
        lea rbx, [objtool_L_str_121]
        test eax, eax
        lea r14, [files]
        je objtool_LBB2_721
        cmp dword[map_count], 0
        je objtool_LBB2_495
        mov rdi, qword[rbp - 224]
        lea rsi, [path_a]
        call normalize
        lea rbx, [objtool_L_str_121]
        test eax, eax
        lea r14, [files]
        je objtool_LBB2_721
        lea rbx, [map_files]
        xor r14d, r14d
objtool_LBB2_521:
        mov eax, dword[map_count]
        cmp r14, rax
        jae objtool_LBB2_495
        mov rdi, qword[rbx]
        call distinct
        inc r14
        add rbx, 8
        test eax, eax
        jne objtool_LBB2_521
objtool_LBB2_523:
        lea rbx, [objtool_L_str_121]
objtool_LBB2_524:
        lea r14, [files]
        jmp objtool_LBB2_721
objtool_LBB2_525:
        lea rbx, [objtool_L_str_121]
objtool_LBB2_526:
        lea r14, [files]
        lea r15, [rules]
        jmp objtool_LBB2_721
objtool_LBB2_527:
        cmp byte[editing], 1
        lea r14, [files]
        jne objtool_LBB2_393
        xor ebx, ebx
        xor esi, esi
        mov qword[rbp - 216], r13
        mov qword[rbp - 152], r12
objtool_LBB2_529:
        movsxd rcx, eax
        cmp rbx, rcx
        jge objtool_LBB2_393
        imul rdx, rbx, 48
        mov ecx, dword[rdx + r15]
        and ecx, -2
        cmp ecx, 12
        jne objtool_LBB2_553
        mov eax, esi
        mov r8, qword[section_bytes]
        add r8, rax
        cmp byte[rdx + r15 + 46], 0
        mov r14, qword[rdx + r15 + 16]
        mov dword[rbp - 48], esi
        mov qword[rbp - 56], rdx
        mov qword[rbp - 80], rax
        je objtool_LBB2_551
        mov qword[rbp - 88], rbx
        lea rax, [r14 + 1]
        mov rbx, r14
        mov rsi, 35184372090881
objtool_LBB2_533:
        movzx ecx, byte[rax - 1]
        lea edx, [rcx - 47]
        cmp edx, 45
        ja objtool_LBB2_536
        bt rsi, rdx
        jae objtool_LBB2_536
        mov rbx, rax
        jmp objtool_LBB2_537
objtool_LBB2_536:
        test ecx, ecx
        je objtool_LBB2_538
objtool_LBB2_537:
        inc rax
        jmp objtool_LBB2_533
objtool_LBB2_538:
        mov qword[rbp - 104], r8
        mov rdi, rbx
        call length
        test eax, eax
        je objtool_LBB2_555
        mov r13d, eax
        and r13d, -4
        mov edx, 67108864
        sub edx, dword[rbp - 48]
        lea ecx, [r13 + 8]
        cmp ecx, edx
        ja objtool_LBB2_554
        mov r12d, eax
        mov dword[rbp - 96], ecx
        mov rsi, qword[result_bytes]
        mov rdi, r14
        mov edx, 67108864
        call snapshot
        test rax, rax
        js objtool_LBB2_554
        add r13d, 4
        mov rcx, qword[result_bytes]
        push -1
        pop r15
        xor edx, edx
        push 8
        pop r8
objtool_LBB2_542:
        cmp rdx, rax
        je objtool_LBB2_547
        movzx esi, byte[rcx + rdx]
        xor r15d, esi
        mov esi, r8d
objtool_LBB2_544:
        sub esi, 1
        jb objtool_LBB2_546
        mov edi, r15d
        shr edi, 1
        and r15d, 1
        neg r15d
        and r15d, -306674912
        xor r15d, edi
        jmp objtool_LBB2_544
objtool_LBB2_546:
        inc rdx
        jmp objtool_LBB2_542
objtool_LBB2_547:
        mov dword[rbp - 112], r12d
        mov r14d, r12d
        mov r12, qword[rbp - 104]
        mov rdi, r12
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        add r14, r12
        mov eax, r13d
        sub eax, dword[rbp - 112]
        xor ecx, ecx
        mov rbx, qword[rbp - 88]
        mov esi, dword[rbp - 48]
        mov rdx, qword[rbp - 56]
objtool_LBB2_548:
        cmp rax, rcx
        je objtool_LBB2_550
        mov byte[r14 + rcx], 0
        inc rcx
        jmp objtool_LBB2_548
objtool_LBB2_550:
        mov eax, r13d
        not r15d
        mov dword[r12 + rax], r15d
        mov eax, dword[rbp - 96]
        mov r13, qword[rbp - 216]
        lea r15, [rules]
        mov r12, qword[rbp - 152]
        jmp objtool_LBB2_552
objtool_LBB2_551:
        mov edx, 67108864
        sub edx, esi
        mov rdi, r14
        mov rsi, r8
        call snapshot
        mov rdx, qword[rbp - 56]
        mov esi, dword[rbp - 48]
        test rax, rax
        js objtool_LBB2_555
objtool_LBB2_552:
        mov rcx, qword[rbp - 80]
        add rcx, qword[section_bytes]
        mov qword[rdx + r15 + 32], rcx
        mov dword[rdx + r15 + 40], eax
        add esi, eax
        mov eax, dword[rule_count]
        lea r14, [files]
objtool_LBB2_553:
        inc rbx
        jmp objtool_LBB2_529
objtool_LBB2_554:
        lea rbx, [objtool_L_str_122]
        mov r13, qword[rbp - 216]
        jmp objtool_LBB2_524
objtool_LBB2_555:
        lea rbx, [objtool_L_str_122]
        jmp objtool_LBB2_524
objtool_LBB2_556:
        cmp qword[rbp - 88], 0
        je objtool_LBB2_579
        cmp dword[rbp - 104], 0
        je objtool_LBB2_560
        push 1
        pop rdi
        call bsd_check_map
        test eax, eax
        je objtool_LBB2_574
        mov dword[archive+64], 1
        jmp objtool_LBB2_579
objtool_LBB2_560:
        mov ebx, ecx
        lea rax, [objtool_L_str_131]
        sub ebx, dword[rbp - 96]
        jb objtool_LBB2_709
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
        lea rax, [objtool_L_str_131]
        cmp esi, ecx
        mov rcx, qword[rbp - 80]
        ja objtool_LBB2_709
        mov r15d, ecx
        lea r14d, [rsi + 1]
        mov eax, dword[rbp - 96]
        imul r14d, eax
        mov r13d, eax
        mov rax, qword[rbp - 88]
        add r13, rax
        mov rdx, rsi
        mov qword[rbp - 104], rsi
        mov edx, esi
        mov qword[rbp - 56], rdx
        xor r12d, r12d
objtool_LBB2_563:
        mov ebx, r14d
        cmp r12, qword[rbp - 56]
        jae objtool_LBB2_696
        cmp r14d, ecx
        jae objtool_LBB2_696
        cmp byte[rax + rbx], 0
        je objtool_LBB2_707
        mov esi, dword[rbp - 96]
        mov edi, esi
        imul edi, r12d
        add rdi, r13
        xor edx, edx
        call ar_read
        mov edi, eax
        call ar_target
        test eax, eax
        je objtool_LBB2_707
        mov rcx, qword[rbp - 80]
        cmp r14d, ecx
        cmovbe r14d, ecx
        mov rax, qword[rbp - 88]
objtool_LBB2_568:
        cmp r15, rbx
        je objtool_LBB2_572
        cmp byte[rax + rbx], 0
        je objtool_LBB2_571
        inc rbx
        jmp objtool_LBB2_568
objtool_LBB2_571:
        mov r14d, ebx
objtool_LBB2_572:
        cmp r14d, r15d
        je objtool_LBB2_707
        inc r14d
        inc r12
        jmp objtool_LBB2_563
objtool_LBB2_574:
        mov eax, dword[archive+36]
        imul rax, rax, 36
        xor ecx, ecx
        lea rdx, [archive]
objtool_LBB2_575:
        cmp rax, rcx
        je objtool_LBB2_577
        mov byte[rcx + rdx + 109], 0
        add rcx, 36
        jmp objtool_LBB2_575
objtool_LBB2_577:
        xor edi, edi
        call bsd_check_map
        mov ecx, eax
objtool_LBB2_578:
        lea rax, [objtool_L_str_131]
        test ecx, ecx
        je objtool_LBB2_709
objtool_LBB2_579:
        mov r14, qword[ar_stage]
        test r14, r14
        jne objtool_LBB2_581
        mov edi, 67108864
        call workspace
        mov r14, rax
        mov qword[ar_stage], rax
        lea rax, [objtool_L_str_132]
        test r14, r14
        je objtool_LBB2_709
objtool_LBB2_581:
        mov rsi, qword[archive+16]
        test rsi, rsi
        mov qword[rbp - 128], r14
        je objtool_LBB2_583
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
        add eax, ebx
        add eax, 60
        jmp objtool_LBB2_584
objtool_LBB2_583:
        xor eax, eax
objtool_LBB2_584:
        lea r11, [archive]
        xor r14d, r14d
        mov rsi, qword[rbp - 48]
        mov r12, rax
objtool_LBB2_585:
        mov eax, dword[archive+36]
        mov ecx, r12d
        mov qword[rbp - 152], rcx
        cmp r14, rax
        mov qword[rbp - 104], r12
        jae objtool_LBB2_671
        imul rcx, r14, 36
        mov edx, dword[rcx + r11 + 76]
        mov eax, dword[rcx + r11 + 88]
        mov qword[rbp - 128], rdx
        add rdx, rsi
        mov qword[rbp - 112], rdx
        lea r13, [rax + rdx + 60]
        mov qword[source_bytes], r13
        mov qword[rbp - 96], rcx
        mov ecx, dword[rcx + r11 + 80]
        mov dword[input_size], ecx
        cmp rcx, 4
        jb objtool_LBB2_588
        mov eax, dword[r13]
        cmp eax, 1179403647
        sete dl
        jmp objtool_LBB2_590
objtool_LBB2_588:
        cmp ecx, 2
        jb objtool_LBB2_591
        movzx eax, word[r13]
        xor edx, edx
objtool_LBB2_590:
        mov bl, 1
        cmp ax, -31132
        jne objtool_LBB2_592
        jmp objtool_LBB2_613
objtool_LBB2_591:
        xor edx, edx
objtool_LBB2_592:
        mov dword[rbp - 88], edx
        mov qword[rbp - 80], r13
        mov qword[rbp - 56], rcx
        call big_object
        mov rdi, qword[rbp - 56]
        mov r10, qword[rbp - 80]
        test eax, eax
        setne bl
        cmp edi, 4
        jb objtool_LBB2_612
        test eax, eax
        jne objtool_LBB2_612
        cmp dword[r10], -65536
        jne objtool_LBB2_612
        cmp edi, 20
        jb objtool_LBB2_693
        cmp word[r10 + 4], 0
        jne objtool_LBB2_693
        cmp word[r10 + 6], -31132
        jne objtool_LBB2_693
        mov eax, dword[r10 + 12]
        lea ecx, [rdi - 20]
        cmp eax, ecx
        ja objtool_LBB2_693
        add rax, 20
        mov ecx, edi
        sub ecx, eax
        jne objtool_LBB2_641
objtool_LBB2_600:
        movzx edx, word[r10 + 18]
        cmp edx, 19
        ja objtool_LBB2_725
        mov r11d, edx
        and r11d, 3
        cmp r11d, 3
        je objtool_LBB2_725
        cmp dx, 3
        ja objtool_LBB2_604
        cmp word[r10 + 16], 0
        je objtool_LBB2_725
objtool_LBB2_604:
        and edx, -4
        xor ecx, ecx
        cmp edx, 16
        sete cl
        or ecx, 2
        mov edx, eax
        xor esi, esi
        push 20
        pop rdi
objtool_LBB2_605:
        cmp esi, ecx
        je objtool_LBB2_647
        mov r9d, edi
        cmp edi, eax
        mov r8d, eax
        cmova r8d, edi
objtool_LBB2_607:
        cmp r9, rdx
        jae objtool_LBB2_611
        cmp byte[r10 + r9], 0
        je objtool_LBB2_610
        inc r9
        jmp objtool_LBB2_607
objtool_LBB2_610:
        mov r8d, r9d
objtool_LBB2_611:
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
        jne objtool_LBB2_605
        jmp objtool_LBB2_669
objtool_LBB2_612:
        test eax, eax
        sete al
        mov edx, dword[rbp - 88]
        mov ecx, edx
        not cl
        test cl, al
        lea r11, [archive]
        mov rsi, qword[rbp - 112]
        jne objtool_LBB2_621
objtool_LBB2_613:
        mov eax, dword[input_format]
        cmp eax, 3
        sete cl
        cmp eax, 2
        sete al
        test dl, cl
        jne objtool_LBB2_692
        mov dword[rbp - 88], edx
        and al, bl
        jne objtool_LBB2_692
        mov r13, r11
        xor edi, edi
        call rewrite_object
        test rax, rax
        jne objtool_LBB2_708
        mov r10, qword[result_bytes]
        mov edi, dword[used]
        test bl, bl
        mov r11, r13
        mov rsi, qword[rbp - 112]
        mov qword[rbp - 136], r14
        je objtool_LBB2_618
        mov eax, dword[coff_width]
        mov r8, qword[rbp - 96]
        mov byte[r8 + r11 + 108], al
        lea rcx, [r10 + 8]
        lea rdx, [r10 + 48]
        cmp eax, 20
        cmove rcx, rdx
        mov edx, dword[rcx]
        mov dword[r8 + r11 + 96], edx
        mov ecx, dword[rcx + 4]
        mov dword[r8 + r11 + 100], ecx
        imul ecx, eax
        add ecx, edx
        mov dword[r8 + r11 + 104], ecx
        mov cl, 1
        mov r9, qword[rbp - 48]
        mov rbx, r12
        jmp objtool_LBB2_625
objtool_LBB2_618:
        mov eax, dword[symtab]
        test rax, rax
        mov r9, qword[rbp - 48]
        mov rbx, r12
        je objtool_LBB2_623
        mov rcx, qword[new_index]
        mov r12d, dword[rcx + 4*rax]
        test r12, r12
        je objtool_LBB2_623
        mov r14, rdi
        mov rdi, qword[new_sections]
        shl r12, 6
        mov eax, dword[rdi + r12 + 24]
        mov r15, qword[rbp - 96]
        mov dword[r15 + r11 + 96], eax
        mov rax, qword[rdi + r12 + 32]
        xor ecx, ecx
        xor edx, edx
        push 24
        pop r8
        div r8
        mov rsi, qword[rbp - 112]
        mov dword[r15 + r11 + 100], eax
        mov eax, dword[rdi + r12 + 40]
        shl rax, 6
        mov eax, dword[rdi + rax + 24]
        mov rdi, r14
        mov r8, r15
        mov dword[r15 + r11 + 104], eax
        jmp objtool_LBB2_625
objtool_LBB2_621:
        mov rax, qword[rbp - 96]
        cmp byte[rax + r11 + 109], 0
        mov r9, qword[rbp - 48]
        jne objtool_LBB2_695
        mov rbx, r12
        mov qword[rbp - 136], r14
        xor ecx, ecx
        mov dword[rbp - 88], 0
        jmp objtool_LBB2_624
objtool_LBB2_623:
        xor ecx, ecx
objtool_LBB2_624:
        mov r8, qword[rbp - 96]
objtool_LBB2_625:
        mov rax, qword[rbp - 128]
        add r9, rax
        add r9, 60
        lea r15, [r8 + r11]
        add r15, 88
        mov eax, dword[archive+60]
        mov edx, edi
        neg edx
        and edx, 7
        cmp byte[rbp - 88], 0
        mov r12d, 0
        cmovne r12d, edx
        test cl, cl
        cmovne r12d, edx
        test eax, eax
        cmove r12d, eax
        mov edx, dword[r15]
        test edx, edx
        cmove r9, rsi
        mov qword[rbp - 88], r9
        cmp dword[archive+56], 0
        je objtool_LBB2_627
        mov eax, dword[r8 + r11 + 92]
        push 4
        pop rdx
        sub edx, ebx
        sub edx, eax
        and edx, 7
        add edx, eax
        mov dword[r15], edx
objtool_LBB2_627:
        mov qword[rbp - 80], r10
        mov qword[rbp - 56], rdi
        add edx, r12d
        add edx, edi
        mov eax, edx
        and eax, 1
        lea r13d, [rax + rdx]
        add r13d, 60
        mov eax, 67108864
        sub eax, ebx
        cmp r13d, eax
        ja objtool_LBB2_691
        mov dword[r8 + r11 + 84], ebx
        mov rax, qword[ar_stage]
        mov rbx, qword[rbp - 152]
        mov qword[rbp - 128], rax
        add rbx, rax
        mov rdi, rbx
        call ar_header
        cmp dword[r15], 0
        je objtool_LBB2_636
        mov rdi, rbx
        lea rsi, [objtool_L_str_136]
        push 3
        pop r14
        mov rdx, r14
        call memcpy
        lea rdi, [rbx + 3]
        mov rax, r14
        mov r14, qword[rbp - 96]
objtool_LBB2_630:
        cmp rax, 16
        je objtool_LBB2_632
        mov byte[rbx + rax], 32
        inc rax
        jmp objtool_LBB2_630
objtool_LBB2_632:
        mov qword[rbp - 120], r15
        mov esi, dword[r15]
        call ar_decimal
        lea rdi, [rbx + 60]
        lea rax, [archive]
        mov r14d, dword[r14 + rax + 92]
        mov rsi, qword[rbp - 88]
        mov rdx, r14
        call memcpy
        mov rdi, rbx
        lea rax, [rbx + r14]
        add rax, 60
        mov rcx, qword[rbp - 120]
        mov ecx, dword[rcx]
        sub ecx, r14d
        xor edx, edx
        mov rsi, qword[rbp - 80]
objtool_LBB2_633:
        cmp rcx, rdx
        je objtool_LBB2_635
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB2_633
objtool_LBB2_635:
        mov eax, dword[r15]
        jmp objtool_LBB2_637
objtool_LBB2_636:
        mov rdi, rbx
        xor eax, eax
        mov rsi, qword[rbp - 80]
objtool_LBB2_637:
        mov eax, eax
        mov r14, rdi
        add rdi, rax
        add rdi, 60
        mov ebx, dword[rbp - 56]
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
        mov r14, qword[rbp - 136]
        mov rdi, qword[rbp - 104]
objtool_LBB2_638:
        cmp rcx, rdx
        je objtool_LBB2_640
        mov byte[rax + rdx], 10
        inc rdx
        jmp objtool_LBB2_638
objtool_LBB2_640:
        add r13d, edi
        inc r14
        mov r12d, r13d
        lea r11, [archive]
        jmp objtool_LBB2_585
objtool_LBB2_641:
        test dil, 7
        jne objtool_LBB2_755
        cmp ecx, 7
        ja objtool_LBB2_755
        cmp dword[archive+60], 0
        je objtool_LBB2_755
        mov rcx, rax
objtool_LBB2_645:
        cmp rcx, rdi
        jae objtool_LBB2_600
        cmp byte[r10 + rcx], 10
        lea rcx, [rcx + 1]
        je objtool_LBB2_645
        jmp objtool_LBB2_670
objtool_LBB2_647:
        cmp edi, eax
        jne objtool_LBB2_758
        cmp dword[address_count], 0
        jne objtool_LBB2_759
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB2_762
        cmp dword[input_format], 2
        je objtool_LBB2_763
        cmp dword[output_format], 2
        je objtool_LBB2_763
        test byte[elf_rules], 1
        jne objtool_LBB2_763
        test byte[debug_only], 1
        jne objtool_LBB2_763
        cmp dword[dwo], 0
        jne objtool_LBB2_763
        test byte[editing], 1
        jne objtool_LBB2_763
        mov dword[rbp - 200], r11d
        lea rbx, [r10 + 20]
        mov r13, qword[result_bytes]
        mov rdi, r13
        lea rsi, [objtool_L_str_153]
        push 6
        pop rdx
        call memcpy
        mov qword[rbp - 120], r13
        add r13, 6
        mov rdi, rbx
        call length
        lea edx, [rax + 1]
        mov rdi, r13
        mov rsi, rbx
        call memcpy
        cmp dword[prefix_len], 0
        jne objtool_LBB2_754
        push 4
        pop r13
        mov edi, r13d
        mov qword[rbp - 168], rbx
        mov rsi, rbx
        call find_rule
        test rax, rax
        jne objtool_LBB2_754
        mov rbx, r12
        mov qword[rbp - 136], r14
        mov edi, r13d
        mov rsi, qword[rbp - 120]
        call find_rule
        test rax, rax
        jne objtool_LBB2_764
        mov eax, dword[rule_count]
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        imul r15, rax, 48
        xor r12d, r12d
        lea r11, [archive]
        mov r13, qword[rbp - 168]
objtool_LBB2_660:
        cmp r15, r12
        je objtool_LBB2_668
        lea rax, [rules]
        cmp dword[r12 + rax], 6
        jne objtool_LBB2_667
        lea rax, [rules]
        mov r14, qword[r12 + rax + 8]
        mov rbx, qword[r12 + rax + 16]
        mov rdi, r14
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB2_667
        mov rdi, r13
        mov rsi, r14
        call same
        test eax, eax
        jne objtool_LBB2_694
        mov rdi, qword[rbp - 120]
        mov rsi, r14
        call same
        test eax, eax
        jne objtool_LBB2_694
        mov rdi, r13
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB2_694
        mov rdi, qword[rbp - 120]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB2_694
objtool_LBB2_667:
        add r12, 48
        lea r11, [archive]
        mov rbx, qword[rbp - 104]
        jmp objtool_LBB2_660
objtool_LBB2_668:
        mov eax, dword[rbp - 200]
        inc al
        mov r8, qword[rbp - 96]
        mov byte[r8 + r11 + 110], al
        mov dword[archive+72], 1
        xor ecx, ecx
        mov r9, qword[rbp - 48]
        mov r10, qword[rbp - 80]
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 112]
        jmp objtool_LBB2_625
objtool_LBB2_669:
        lea rax, [objtool_L_str_148]
        jmp objtool_LBB2_709
objtool_LBB2_670:
        lea rax, [objtool_L_str_146]
        jmp objtool_LBB2_709
objtool_LBB2_671:
        mov rdi, qword[result_bytes]
        mov qword[rbp - 96], rdi
        lea rsi, [objtool_L_str_125]
        push 8
        pop rdx
        call memcpy
        cmp qword[archive], 0
        push 8
        pop rax
        mov edx, eax
        je objtool_LBB2_792
        cmp byte[all], 1
        jne objtool_LBB2_676
        cmp dword[add_count], 0
        jne objtool_LBB2_676
        cmp dword[archive+72], 0
        jne objtool_LBB2_676
        cmp qword[archive+8], 0
        mov edx, eax
        je objtool_LBB2_792
objtool_LBB2_676:
        cmp dword[dwo], 2
        mov edx, eax
        je objtool_LBB2_792
        mov ecx, dword[archive+40]
        mov rax, qword[rbp - 96]
        add rax, 8
        mov qword[rbp - 160], rax
        mov eax, dword[archive+48]
        mov qword[rbp - 168], rax
        mov rax, rcx
        mov qword[rbp - 88], rcx
        test rcx, rcx
        je objtool_LBB2_679
        mov rax, qword[rbp - 48]
        lea rsi, [rax + 8]
        mov edx, dword[archive+44]
        add edx, 60
        mov rdi, qword[rbp - 160]
        call memcpy
objtool_LBB2_679:
        cmp qword[archive+8], 0
        je objtool_LBB2_681
        mov rsi, qword[archive]
        add rsi, -60
        mov rdi, qword[rbp - 160]
        push 60
        pop rbx
        mov rdx, rbx
        call memcpy
        mov rsi, qword[archive+8]
        add rsi, -60
        lea rdi, [rbp - 336]
        mov rdx, rbx
        call memcpy
objtool_LBB2_681:
        mov eax, dword[archive+44]
        cmp qword[rbp - 88], 0
        je objtool_LBB2_727
        mov ecx, eax
        and ecx, 7
        cmp ecx, 4
        je objtool_LBB2_727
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
objtool_LBB2_684:
        mov rcx, rax
        sub rax, 1
        jb objtool_LBB2_688
        movzx edi, byte[rdx + rcx]
        cmp rdi, 47
        ja objtool_LBB2_687
        bt r8, rdi
        jb objtool_LBB2_684
objtool_LBB2_687:
        cmp ecx, 21
        jae objtool_LBB2_753
objtool_LBB2_688:
        mov dword[archive+44], 20
        mov rax, qword[rbp - 96]
        lea rdi, [rax + 68]
        xor eax, eax
objtool_LBB2_689:
        cmp rax, 20
        je objtool_LBB2_726
        mov byte[rdi + rax], 0
        inc rax
        jmp objtool_LBB2_689
objtool_LBB2_691:
        lea rax, [objtool_L_str_135]
        jmp objtool_LBB2_708
objtool_LBB2_692:
        lea rax, [objtool_L_str_133]
        jmp objtool_LBB2_709
objtool_LBB2_693:
        lea rax, [objtool_L_str_144]
        jmp objtool_LBB2_709
objtool_LBB2_694:
        lea rax, [objtool_L_str_155]
        jmp objtool_LBB2_708
objtool_LBB2_695:
        lea rax, [objtool_L_str_134]
        jmp objtool_LBB2_708
objtool_LBB2_696:
        lea rax, [objtool_L_str_131]
        cmp r12, qword[rbp - 56]
        lea r15, [rules]
        mov rsi, qword[rbp - 104]
        jb objtool_LBB2_709
        cmp r14d, ecx
        jne objtool_LBB2_760
objtool_LBB2_698:
        mov r13, qword[archive+8]
        test r13, r13
        je objtool_LBB2_579
        mov ecx, dword[archive+28]
        mov eax, dword[archive+36]
        mov qword[rbp - 80], rax
        lea edx, [4*rax + 8]
        lea rax, [objtool_L_str_131]
        mov dword[rbp - 96], ecx
        mov qword[rbp - 112], rdx
        cmp ecx, edx
        jb objtool_LBB2_709
        lea rax, [objtool_L_str_131]
        mov rcx, qword[rbp - 80]
        cmp dword[r13], ecx
        jne objtool_LBB2_709
        mov rax, qword[rbp - 80]
        lea ecx, [4*rax]
        mov edx, ecx
        lea rax, [objtool_L_str_131]
        mov qword[rbp - 128], rdx
        cmp dword[r13 + rdx + 4], esi
        jne objtool_LBB2_709
        lea rax, [objtool_L_str_131]
        cmp esi, 8388608
        ja objtool_LBB2_709
        mov edx, dword[rbp - 96]
        sub edx, ecx
        add edx, -8
        shr edx, 1
        lea rax, [objtool_L_str_131]
        cmp edx, esi
        jb objtool_LBB2_709
        mov rax, qword[rbp - 80]
        lea rax, [4*rax + 4]
        xor ecx, ecx
        lea rdx, [archive+76]
objtool_LBB2_705:
        lea rsi, [rcx + 4]
        cmp rax, rsi
        je objtool_LBB2_794
        lea rdi, [rdx + 36]
        and ecx, -4
        mov r8d, dword[r13 + rcx + 4]
        mov rcx, rsi
        cmp r8d, dword[rdx]
        mov rdx, rdi
        je objtool_LBB2_705
objtool_LBB2_707:
        lea rax, [objtool_L_str_131]
objtool_LBB2_708:
        lea r15, [rules]
objtool_LBB2_709:
        mov rcx, qword[rbp - 48]
        mov qword[source_bytes], rcx
        lea r14, [files]
objtool_LBB2_710:
        mov rbx, qword[address_error]
        test rbx, rbx
        mov r13, qword[rbp - 216]
        jne objtool_LBB2_721
        mov rbx, qword[transform_error]
        test rbx, rbx
        jne objtool_LBB2_721
        mov rbx, rax
        test rax, rax
        jne objtool_LBB2_721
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
objtool_LBB2_714:
        movsxd rax, dword[rule_count]
        cmp r15, rax
        jge objtool_LBB2_718
        cmp dword[r14 - 40], 14
        jne objtool_LBB2_717
        mov rdi, qword[r14 - 24]
        mov rsi, qword[r14 - 8]
        mov edx, dword[r14]
        call publish
        test eax, eax
        je objtool_LBB2_724
objtool_LBB2_717:
        inc r15
        add r14, 48
        jmp objtool_LBB2_714
objtool_LBB2_718:
        cmp byte[rbp - 172], 0
        lea r14, [files]
        lea r15, [rules]
        jne objtool_LBB2_720
        mov edx, dword[used]
        mov rdi, qword[rbp - 224]
        mov rsi, rbx
        call publish
        lea rbx, [objtool_L_str_127]
        test eax, eax
        je objtool_LBB2_721
objtool_LBB2_720:
        xor ebx, ebx
objtool_LBB2_721:
        cmp dword[name_conflict], 0
        lea rax, [objtool_L_str_9]
        cmovne rbx, rax
        test rbx, rbx
        mov r12, qword[rbp - 64]
        je objtool_LBB2_723
        mov rdi, qword[rbp - 72]
        call print
        lea r15, [objtool_L_str_2]
        mov rdi, r15
        call print
        mov rdi, qword[r14 + 8*r12]
        call print
        mov rdi, r15
        lea r15, [rules]
        call print
        mov rdi, rbx
        call print
        lea rdi, [objtool_L_str_3]
        call print
        push 1
        pop rax
        mov r13d, eax
objtool_LBB2_723:
        inc r12
        jmp objtool_LBB2_388
objtool_LBB2_724:
        lea rbx, [objtool_L_str_126]
        jmp objtool_LBB2_526
objtool_LBB2_725:
        lea rax, [objtool_L_str_147]
        jmp objtool_LBB2_709
objtool_LBB2_726:
        mov edx, ecx
        call memcpy
        mov rdi, qword[rbp - 160]
        lea rsi, [objtool_L_str_156]
        push 16
        pop rdx
        call memcpy
        mov eax, dword[archive+44]
objtool_LBB2_727:
        mov rcx, qword[rbp - 96]
        lea rdx, [rcx + 68]
        mov qword[rbp - 368], rdx
        mov eax, eax
        and dword[rbp - 140], 0
        add rax, rcx
        add rax, 68
        mov qword[rbp - 248], rax
        and dword[rbp - 204], 0
        mov rax, qword[new_symbols]
        mov qword[rbp - 56], rax
        mov rax, qword[rbp - 128]
        add rax, 60
        mov qword[rbp - 136], rax
        mov eax, dword[archive+36]
        mov qword[rbp - 112], rax
        xor r8d, r8d
objtool_LBB2_728:
        cmp r8, qword[rbp - 112]
        jae objtool_LBB2_756
        imul r14, r8, 36
        lea rcx, [archive]
        mov eax, dword[r14 + rcx + 84]
        mov ebx, dword[r14 + rcx + 88]
        add rax, qword[rbp - 136]
        add rbx, rax
        cmp byte[r14 + rcx + 110], 0
        mov qword[rbp - 80], r8
        je objtool_LBB2_734
        add rbx, 20
        mov dword[rsp], 1
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 48]
        lea rdx, [rbp - 140]
        lea rcx, [rbp - 204]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB2_753
        lea rax, [archive]
        add rax, r14
        add rax, 110
        cmp byte[rax], 2
        je objtool_LBB2_733
        and dword[rsp], 0
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 48]
        lea rdx, [rbp - 140]
        lea rcx, [rbp - 204]
        mov r8, qword[rbp - 80]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB2_753
objtool_LBB2_733:
        mov r8, qword[rbp - 80]
        inc r8
        jmp objtool_LBB2_728
objtool_LBB2_734:
        lea rax, [archive]
        lea r13, [r14 + rax]
        add r13, 108
        mov r14d, dword[r13 - 12]
        mov r15d, dword[r13 - 8]
        add r14, rbx
        mov r12d, dword[r13 - 4]
        add r12, rbx
        xor ebx, ebx
objtool_LBB2_735:
        cmp ebx, r15d
        jae objtool_LBB2_733
        movzx eax, byte[r13]
        test eax, eax
        je objtool_LBB2_739
        mov edi, ebx
        imul edi, eax
        add rdi, r14
        cmp eax, 20
        jne objtool_LBB2_745
        mov ecx, dword[rdi + 12]
        push -2
        pop rdx
        jmp objtool_LBB2_746
objtool_LBB2_739:
        mov eax, ebx
        inc ebx
        imul rax, rax, 24
        cmp word[r14 + rax + 6], 0
        je objtool_LBB2_735
        movzx ecx, byte[r14 + rax + 4]
        mov edx, ecx
        and edx, 15
        cmp edx, 3
        je objtool_LBB2_735
        cmp edx, 4
        je objtool_LBB2_735
        shr ecx, 4
        cmp ecx, 10
        ja objtool_LBB2_735
        mov edx, 1030
        bt edx, ecx
        jae objtool_LBB2_735
        add rax, r14
        mov eax, dword[rax]
        add rax, r12
        jmp objtool_LBB2_751
objtool_LBB2_745:
        movzx ecx, word[rdi + 12]
        mov edx, 65534
objtool_LBB2_746:
        movzx esi, byte[rax + rdi - 1]
        add ebx, esi
        inc ebx
        add eax, -2
        cmp byte[rdi + rax], 2
        jne objtool_LBB2_735
        cmp ecx, edx
        je objtool_LBB2_735
        test ecx, ecx
        jne objtool_LBB2_750
        cmp dword[rdi + 8], 0
        je objtool_LBB2_735
objtool_LBB2_750:
        mov edx, dword[r12]
        mov rsi, r12
        lea rcx, [rbp - 240]
        call coff_symbol
        test rax, rax
        je objtool_LBB2_753
objtool_LBB2_751:
        cmp byte[rax], 0
        je objtool_LBB2_735
        and dword[rsp], 0
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 48]
        lea rdx, [rbp - 140]
        lea rcx, [rbp - 204]
        mov r8, qword[rbp - 80]
        mov r9, rax
        call ar_export
        test eax, eax
        jne objtool_LBB2_735
objtool_LBB2_753:
        lea rax, [objtool_L_str_137]
        jmp objtool_LBB2_708
objtool_LBB2_754:
        lea rax, [objtool_L_str_154]
        jmp objtool_LBB2_709
objtool_LBB2_755:
        lea rax, [objtool_L_str_145]
        jmp objtool_LBB2_709
objtool_LBB2_756:
        cmp qword[rbp - 88], 0
        je objtool_LBB2_765
        mov rax, qword[rbp - 88]
        lea ecx, [rax + rax]
        mov eax, dword[rbp - 140]
        lea r14d, [rax + 1]
        jmp objtool_LBB2_766
objtool_LBB2_758:
        lea rax, [objtool_L_str_149]
        jmp objtool_LBB2_709
objtool_LBB2_759:
        lea rax, [objtool_L_str_150]
        jmp objtool_LBB2_709
objtool_LBB2_760:
        inc r14d
        lea rax, [objtool_L_str_131]
        cmp r14d, ecx
        jne objtool_LBB2_709
        mov rax, qword[rbp - 88]
        cmp byte[rax + rbx], 0
        lea rax, [objtool_L_str_131]
        jne objtool_LBB2_709
        jmp objtool_LBB2_698
objtool_LBB2_762:
        lea rax, [objtool_L_str_151]
        jmp objtool_LBB2_709
objtool_LBB2_763:
        lea rax, [objtool_L_str_152]
        jmp objtool_LBB2_709
objtool_LBB2_764:
        lea rax, [objtool_L_str_154]
        jmp objtool_LBB2_708
objtool_LBB2_765:
        mov eax, dword[rbp - 140]
        lea ecx, [rax + 1]
        mov rdx, qword[rbp - 168]
        mov r14d, edx
objtool_LBB2_766:
        imul r14d, ecx
        mov ecx, dword[archive+44]
        mov edi, dword[rbp - 204]
        mov qword[rbp - 352], rcx
        lea edx, [rcx + rdi]
        add edx, r14d
        push 4
        pop rcx
        mov esi, ecx
        sub esi, edx
        and esi, 7
        cmp qword[rbp - 88], 0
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
        mov qword[rbp - 256], rdi
        and edi, 1
        test rsi, rsi
        lea edi, [rdi + rcx + 136]
        push 68
        pop rcx
        cmove edi, ecx
        mov dword[rbp - 272], r8d
        add edi, r8d
        mov ecx, 67108864
        mov dword[rbp - 200], edi
        sub ecx, edi
        jb objtool_LBB2_753
        cmp ecx, dword[rbp - 104]
        jb objtool_LBB2_753
        test rsi, rsi
        mov rdi, qword[rbp - 160]
        cmovne rsi, rdi
        mov eax, eax
        mov qword[rbp - 184], rax
        cmp qword[rbp - 88], 0
        cmovne rsi, rdi
        call ar_header
        cmp dword[archive+52], 0
        je objtool_LBB2_770
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 184]
        mov rdx, qword[rbp - 48]
        call ar_sort
objtool_LBB2_770:
        mov eax, r14d
        mov qword[rbp - 120], rax
        cmp qword[rbp - 88], 0
        je objtool_LBB2_772
        mov edx, dword[archive+64]
        mov r14, qword[rbp - 88]
        lea esi, [r14 + r14]
        mov rax, qword[rbp - 184]
        mov ecx, eax
        mov qword[rbp - 160], rsi
        imul ecx, esi
        mov r15, qword[rbp - 248]
        mov rdi, r15
        mov esi, r14d
        call ar_store
        mov rax, qword[rbp - 120]
        lea rdi, [r15 + rax]
        sub rdi, r14
        mov edx, dword[archive+64]
        mov esi, r14d
        mov rcx, qword[rbp - 256]
        call ar_store
        mov qword[rbp - 192], r14
        jmp objtool_LBB2_775
objtool_LBB2_772:
        cmp dword[rbp - 168], 8
        jne objtool_LBB2_774
        mov rdi, qword[rbp - 160]
        lea rsi, [objtool_L_str_138]
        push 7
        pop rdx
        call memcpy
objtool_LBB2_774:
        xor eax, eax
        mov qword[rbp - 160], rax
        mov rdi, qword[rbp - 248]
        mov rsi, qword[rbp - 168]
        xor edx, edx
        mov rcx, qword[rbp - 184]
        call ar_store
        xor eax, eax
        mov qword[rbp - 192], rax
objtool_LBB2_775:
        mov rax, qword[rbp - 256]
        add eax, ebx
        add eax, 8
        mov dword[rbp - 268], eax
        mov rcx, qword[rbp - 248]
        mov rax, qword[rbp - 192]
        add rax, rcx
        mov qword[rbp - 264], rax
        mov rax, qword[rbp - 168]
        add rax, rcx
        mov qword[rbp - 376], rax
        add qword[rbp - 120], rcx
        xor eax, eax
        mov qword[rbp - 80], rax
        mov eax, dword[archive+64]
        mov dword[rbp - 248], eax
        mov dword[rbp - 136], 0
        xor r15d, r15d
        xor eax, eax
        mov qword[rbp - 112], rax
objtool_LBB2_776:
        cmp qword[rbp - 184], r15
        je objtool_LBB2_781
        mov rax, qword[rbp - 56]
        mov eax, dword[rax + 8*r15 + 4]
        imul rax, rax, 36
        lea rcx, [archive]
        mov r14d, dword[rax + rcx + 84]
        add r14d, dword[rbp - 200]
        cmp qword[rbp - 88], 0
        je objtool_LBB2_779
        mov r12d, dword[rbp - 80]
        add r12, qword[rbp - 264]
        mov rdi, r12
        mov rbx, qword[rbp - 88]
        mov esi, ebx
        mov r13d, dword[rbp - 248]
        mov edx, r13d
        mov rcx, qword[rbp - 112]
        call ar_store
        add r12, qword[rbp - 192]
        mov rdi, r12
        mov esi, ebx
        mov edx, r13d
        jmp objtool_LBB2_780
objtool_LBB2_779:
        mov edi, dword[rbp - 136]
        add rdi, qword[rbp - 376]
        mov rsi, qword[rbp - 168]
        xor edx, edx
objtool_LBB2_780:
        mov ecx, r14d
        call ar_store
        mov rax, qword[rbp - 56]
        mov r14d, dword[rax + 8*r15]
        add r14, qword[rbp - 48]
        mov rdi, r14
        call length
        mov r12d, eax
        lea edx, [r12 + 1]
        mov rbx, qword[rbp - 112]
        mov edi, ebx
        add rdi, qword[rbp - 120]
        mov rsi, r14
        call memcpy
        add ebx, r12d
        inc ebx
        mov qword[rbp - 112], rbx
        inc r15
        mov eax, dword[rbp - 136]
        add eax, dword[rbp - 168]
        mov dword[rbp - 136], eax
        mov rax, qword[rbp - 80]
        add eax, dword[rbp - 160]
        mov qword[rbp - 80], rax
        jmp objtool_LBB2_776
objtool_LBB2_781:
        mov rax, qword[rbp - 120]
        add rax, qword[rbp - 256]
        mov qword[rbp - 120], rax
        mov rcx, qword[rbp - 360]
        add ecx, dword[rbp - 352]
        sub ecx, dword[archive+44]
        xor eax, eax
objtool_LBB2_782:
        cmp rcx, rax
        je objtool_LBB2_784
        mov rdx, qword[rbp - 120]
        mov byte[rdx + rax], 0
        inc rax
        jmp objtool_LBB2_782
objtool_LBB2_784:
        cmp qword[archive+8], 0
        je objtool_LBB2_791
        mov ebx, dword[rbp - 272]
        mov r14, qword[rbp - 368]
        lea rdi, [r14 + rbx]
        lea rsi, [rbp - 336]
        mov edx, dword[rbp - 268]
        call ar_header
        lea rax, [r14 + rbx]
        add rax, 60
        mov ecx, dword[archive+36]
        mov dword[rax], ecx
        mov ecx, dword[archive+36]
        xor edx, edx
        lea rsi, [archive+84]
        xor edi, edi
objtool_LBB2_786:
        cmp rdi, rcx
        jae objtool_LBB2_788
        mov r8d, edx
        and r8d, -4
        mov r9d, dword[rsi]
        add r9d, dword[rbp - 200]
        mov dword[rax + r8 + 4], r9d
        inc rdi
        add rsi, 36
        add rdx, 4
        jmp objtool_LBB2_786
objtool_LBB2_788:
        shl ecx, 2
        mov r14, qword[rbp - 184]
        mov dword[rax + rcx + 4], r14d
        mov ecx, dword[archive+36]
        lea r15d, [4*rcx + 8]
        add r15, rax
        mov rdi, qword[rbp - 56]
        mov esi, r14d
        mov rdx, qword[rbp - 48]
        call ar_sort
        mov ebx, dword[rbp - 344]
        mov qword[rbp - 80], r15
        add rbx, r15
        add r14, r14
        mov r15, r14
        xor r13d, r13d
objtool_LBB2_789:
        cmp r15, r13
        je objtool_LBB2_791
        mov eax, r13d
        and eax, -2
        mov rdx, qword[rbp - 56]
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
        jmp objtool_LBB2_789
objtool_LBB2_791:
        lea r15, [rules]
        mov r12, qword[rbp - 104]
        mov edx, dword[rbp - 200]
objtool_LBB2_792:
        mov ecx, 67108864
        sub ecx, edx
        lea rax, [objtool_L_str_137]
        cmp ecx, r12d
        mov rsi, qword[rbp - 128]
        jb objtool_LBB2_709
        mov edi, edx
        mov ebx, edx
        mov eax, edi
        mov rdi, qword[rbp - 96]
        add rdi, rax
        mov rdx, qword[rbp - 152]
        call memcpy
        mov rax, qword[rbp - 104]
        add eax, ebx
        mov dword[used], eax
        xor eax, eax
        jmp objtool_LBB2_709
objtool_LBB2_794:
        mov rax, qword[new_symbols]
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 104]
        lea ebx, [4*rax + 4]
        mov r12, qword[archive]
        lea rax, [r12 + 4]
        mov qword[rbp - 152], rax
        mov rax, qword[rbp - 56]
        lea r14, [4*rax]
        xor r15d, r15d
objtool_LBB2_795:
        cmp r14, r15
        je objtool_LBB2_797
        mov rax, qword[rbp - 152]
        lea rdi, [rax + r15]
        call ar_word
        mov rcx, qword[rbp - 88]
        mov dword[rcx + 2*r15], ebx
        mov dword[rcx + 2*r15 + 4], eax
        mov edi, ebx
        add rdi, r12
        call length
        add ebx, eax
        inc ebx
        add r15, 4
        jmp objtool_LBB2_795
objtool_LBB2_797:
        mov rdx, qword[archive]
        mov rdi, qword[rbp - 88]
        mov rbx, qword[rbp - 104]
        mov esi, ebx
        mov qword[rbp - 152], rdx
        call ar_sort
        mov rax, qword[rbp - 112]
        lea eax, [rax + 2*rbx]
        mov dword[rbp - 112], eax
        mov rax, qword[rbp - 128]
        add rax, r13
        add rax, 8
        mov qword[rbp - 128], rax
        xor eax, eax
        mov qword[rbp - 104], rax
objtool_LBB2_798:
        mov r14d, dword[rbp - 112]
        mov rax, qword[rbp - 104]
        cmp qword[rbp - 56], rax
        je objtool_LBB2_805
        mov rax, qword[rbp - 128]
        mov rcx, qword[rbp - 104]
        movzx ebx, word[rax + 2*rcx]
        mov rax, qword[rbp - 88]
        mov r12d, dword[rax + 8*rcx]
        add r12, qword[rbp - 152]
        mov rdi, r12
        call length
        test ebx, ebx
        je objtool_LBB2_707
        cmp dword[rbp - 80], ebx
        jb objtool_LBB2_707
        mov r15d, eax
        dec ebx
        imul rax, rbx, 36
        lea rcx, [archive]
        mov eax, dword[rax + rcx + 76]
        mov rcx, qword[rbp - 88]
        mov rdx, qword[rbp - 104]
        cmp eax, dword[rcx + 8*rdx + 4]
        jne objtool_LBB2_707
        inc r15d
        mov eax, dword[rbp - 96]
        sub eax, dword[rbp - 112]
        cmp r15d, eax
        ja objtool_LBB2_707
        add r14, r13
        mov rdi, r12
        mov rsi, r14
        call same
        test eax, eax
        je objtool_LBB2_707
        add dword[rbp - 112], r15d
        inc qword[rbp - 104]
        jmp objtool_LBB2_798
objtool_LBB2_805:
        mov eax, dword[rbp - 112]
        cmp dword[rbp - 96], eax
        lea r15, [rules]
        je objtool_LBB2_579
        mov ecx, dword[rbp - 112]
        inc ecx
        lea rax, [objtool_L_str_131]
        cmp ecx, dword[rbp - 96]
        jne objtool_LBB2_709
        xor ecx, ecx
        cmp byte[r13 + r14], 0
        sete cl
        jmp objtool_LBB2_578
objtool_LBB2_808:
        test r8d, r8d
        lea rax, [objtool_L_str_6]
        lea rdi, [objtool_L_str_5]
        cmove rdi, rax
        call print
        lea rdi, [objtool_L_str_7]
        call print
        test ebx, ebx
        setne al
        and r14b, al
        movzx r13d, r14b
        jmp objtool_LBB2_380
objtool_LBB2_809:
        test r13d, r13d
        jne objtool_LBB2_380
        test byte[quiet_address], 1
        jne objtool_LBB2_380
        lea r15, [addresses]
        mov eax, dword[address_count]
        xor r13d, r13d
        lea rbx, [objtool_L_str_10]
        lea r14, [objtool_L_str_3]
        xor r12d, r12d
objtool_LBB2_812:
        movsxd rcx, eax
        cmp r12, rcx
        jge objtool_LBB2_380
        cmp byte[r15 + 18], 0
        jne objtool_LBB2_815
        mov rdi, rbx
        call print
        mov rdi, qword[r15]
        call print
        mov rdi, r14
        call print
        mov eax, dword[address_count]
objtool_LBB2_815:
        inc r12
        add r15, 24
        jmp objtool_LBB2_812
objtool_LBB2_816:
        lea rdi, [objtool_L_str_8]
        jmp objtool_LBB2_379
objtool_LBB2_817:
        cmp dword[dwo], 0
        jne objtool_LBB2_828
        test byte[debug_only], 1
        jne objtool_LBB2_828
        test byte[debug], 1
        jne objtool_LBB2_828
        test byte[unused], 1
        jne objtool_LBB2_828
        test byte[locals], 1
        jne objtool_LBB2_828
        test byte[temporary], 1
        jne objtool_LBB2_828
        test eax, eax
        jne objtool_LBB2_828
        mov byte[all], 1
        jmp objtool_LBB2_828
objtool_LBB2_825:
        cmp eax, 2
        jne objtool_LBB2_827
        mov dword[file_count], 1
        mov rax, qword[files+8]
        mov qword[output_path], rax
        jmp objtool_LBB2_828
objtool_LBB2_827:
        jg objtool_LBB2_377
objtool_LBB2_828:
        push 1
        pop r15
        cmp byte[all], 0
        jne objtool_LBB2_830
        test byte[unused], 1
        je objtool_LBB2_377
objtool_LBB2_830:
        mov byte[debug], 1
        jmp objtool_LBB2_377
objtool_LBB2_831:
        cmp dword[rbp - 48], 263
        lea rax, [objtool_L_str_81]
        lea rcx, [objtool_L_str_80]
        cmovne rcx, rax
        mov qword[rbp - 216], rcx
objtool_LBB2_832:
        mov rax, qword[rbp - 216]
        jmp objtool_LBB2_834
objtool_LBB2_833:
        lea rax, [objtool_L_str_93]
objtool_LBB2_834:
        mov qword[option_error], rax
objtool_LBB2_835:
        push 1
        pop r13
        jmp objtool_LBB2_371
objtool_LBB2_836:
        cmp qword[option_error], 0
        push 1
        pop r13
        mov r8d, dword[rbp - 64]
        jne objtool_LBB2_372
        lea rax, [objtool_L_str_77]
        jmp objtool_LBB2_367
objtool_LBB2_838:
        lea rax, [objtool_L_str_78]
        jmp objtool_LBB2_834
objtool_LBB2_839:
        xor r15d, r15d
        jmp objtool_LBB2_375
objtool_LBB2_840:
        cmp dword[rbp - 48], 6
        lea rax, [objtool_L_str_94]
        lea rcx, [objtool_L_str_95]
        cmove rcx, rax
        mov qword[option_error], rcx
        jmp objtool_LBB2_835
objtool_LBB2_841:
        lea rax, [objtool_L_str_102]
        mov qword[option_error], rax
        jmp objtool_LBB2_375
objtool_LBB2_842:
        lea rax, [objtool_L_str_105]
        jmp objtool_LBB2_834
objtool_LBB2_843:
        cmp qword[option_error], 0
        push 1
        pop r13
        mov r8d, dword[rbp - 64]
        jne objtool_LBB2_372
        lea rax, [objtool_L_str_82]
        jmp objtool_LBB2_367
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
        lea rsi, [objtool_L_str_89]
        call same
        test eax, eax
        je objtool_LBB7_3
        push 1
        jmp objtool_LBB7_2
objtool_LBB7_3:
        lea rsi, [objtool_L_str_90]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB7_5
        push 2
        jmp objtool_LBB7_2
objtool_LBB7_5:
        lea rsi, [objtool_L_str_91]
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
        lea rsi, [objtool_L_str_92]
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
        lea rax, [objtool_L_str_113]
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
        lea rsi, [objtool_L_str_114]
        call same
        test eax, eax
        je objtool_LBB11_37
        or r12d, 2
        jmp objtool_LBB11_33
objtool_LBB11_37:
        mov rdi, r13
        lea rsi, [objtool_L_str_115]
        call same
        test eax, eax
        je objtool_LBB11_39
        or r12d, 4
        jmp objtool_LBB11_33
objtool_LBB11_39:
        mov rdi, r13
        lea rsi, [objtool_L_str_116]
        call same
        test eax, eax
        je objtool_LBB11_41
        or dword[rbp - 48], 1
        jmp objtool_LBB11_33
objtool_LBB11_41:
        mov rdi, r13
        lea rsi, [objtool_L_str_117]
        call same
        test eax, eax
        je objtool_LBB11_43
        or dword[rbp - 48], 2
        jmp objtool_LBB11_33
objtool_LBB11_43:
        mov rdi, r13
        lea rsi, [objtool_L_str_118]
        call same
        test eax, eax
        jne objtool_LBB11_33
        mov rdi, r13
        lea rsi, [objtool_L_str_119]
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
        lea rcx, [objtool_L_str_102]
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
        lea rax, [objtool_L_str_103]
        jmp objtool_LBB14_12
objtool_LBB14_11:
        lea rax, [objtool_L_str_104]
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
        je objtool_LBB17_19
        cmp ecx, dword[rule_count]
        jne objtool_LBB17_19
        test byte[elf_rules], 1
        jne objtool_LBB17_19
        cmp qword[symbol_prefix], 0
        jne objtool_LBB17_19
        cmp qword[section_prefix], 0
        jne objtool_LBB17_19
        cmp qword[alloc_prefix], 0
        jne objtool_LBB17_19
        test byte[all], 1
        jne objtool_LBB17_19
        test byte[debug], 1
        jne objtool_LBB17_19
        test byte[unused], 1
        jne objtool_LBB17_19
        test byte[locals], 1
        jne objtool_LBB17_19
        test byte[temporary], 1
        jne objtool_LBB17_19
        cmp dword[dwo], 0
        jne objtool_LBB17_19
        test byte[debug_only], 1
        jne objtool_LBB17_19
        cmp dword[reverse_group], 0
        jne objtool_LBB17_19
        cmp dword[stride], 0
        jne objtool_LBB17_19
        test byte[padding], 1
        jne objtool_LBB17_19
        cmp dword[address_count], 0
        jne objtool_LBB17_19
        mov ecx, dword[output_format]
        cmp ecx, 1
        je objtool_LBB17_19
        xor eax, eax
        cmp ecx, 3
        setne al
objtool_LBB17_19:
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
        mov qword[rbp - 56], rdi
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
        lea r14, [objtool_L_str_157]
        cmp byte[debug_only], 0
        jne objtool_LBB18_449
        test byte[editing], 1
        jne objtool_LBB18_449
        cmp dword[dwo], 0
        jne objtool_LBB18_449
objtool_LBB18_7:
        and dword[sec_count], 0
        and dword[shstrings], 0
        and dword[shndx], 0
        and dword[strtab], 0
        and dword[symtab], 0
        and dword[symcount], 0
        and dword[used], 0
        mov r12d, dword[input_size]
        cmp r12, 4
        jae objtool_LBB18_9
        xor eax, eax
        jmp objtool_LBB18_10
objtool_LBB18_9:
        mov rax, qword[source_bytes]
        cmp dword[rax], 1179403647
        sete al
objtool_LBB18_10:
        mov ecx, dword[input_format]
        mov r14, 12884901888
        push -1
        pop rbx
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
        lea rsi, [objtool_L_str_174]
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
        mov qword[rbp - 112], rbx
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
        mov qword[rbp - 64], rcx
        mov qword[rdx + 96], rcx
        and qword[rdx + 104], 0
        push 1
        pop rax
        mov qword[rdx + 112], rax
        and qword[rdx + 120], 0
        mov rcx, 8589934592
        mov qword[rdx + 128], rcx
        movups dqword[rdx + 136], xmm0
        and qword[rdx + 152], 0
        mov qword[rdx + 160], 96
        mov rcx, 4294967299
        mov qword[rdx + 168], rcx
        mov qword[rdx + 176], 8
        mov qword[rdx + 184], 24
        mov qword[rdx + 256], r14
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
        mov qword[rbp - 104], rdx
        mov qword[rdx + 248], rax
        mov rcx, qword[names]
        lea rax, [objtool_L_str_175]
        mov qword[rcx + 8], rax
        lea rax, [objtool_L_str_176]
        mov qword[rcx + 16], rax
        lea rax, [objtool_L_str_177]
        mov qword[rcx + 24], rax
        lea rax, [objtool_L_str_178]
        mov qword[rbp - 80], rcx
        mov qword[rcx + 32], rax
        mov rcx, qword[source_bytes]
        mov rax, qword[payload]
        mov qword[rbp - 152], rcx
        mov qword[rax + 8], rcx
        lea rcx, [resource_sym]
        mov qword[rbp - 72], rax
        mov qword[rax + 16], rcx
        lea rax, [objtool_L_str_179]
        mov qword[resource_name], rax
        xor ebx, ebx
        push 95
        pop r14
objtool_LBB18_17:
        cmp rbx, 3
        je objtool_LBB18_220
        imul r15, rbx, 4120
        lea r12, [resource_keys]
        lea rdi, [r12 + r15]
        mov qword[rbp - 48], rdi
        lea rsi, [objtool_L_str_180]
        push 8
        pop rdx
        call memcpy
        add r12, r15
        add r12, 8
        mov rax, qword[rbp - 56]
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
        mov byte[r12], cl
        inc r12
        inc rax
        jmp objtool_LBB18_19
objtool_LBB18_21:
        cmp rbx, 1
        lea r13, [objtool_L_str_183]
        lea rax, [objtool_L_str_182]
        cmove r13, rax
        test rbx, rbx
        lea rax, [objtool_L_str_181]
        cmove r13, rax
        mov r15, qword[rbp - 64]
        cmove r15, rbx
        mov rdi, r13
        call length
        lea edx, [rax + 1]
        mov rdi, r12
        mov rsi, r13
        call memcpy
        lea rax, [rbx + 1]
        lea rcx, [resource_name]
        mov rdx, qword[rbp - 48]
        mov qword[rcx + 8*rbx + 8], rdx
        imul rcx, rax, 24
        xor edx, edx
        cmp rbx, 2
        setne dl
        shl edx, 4
        lea rsi, [resource_sym]
        and dword[rcx + rsi], 0
        add edx, -15
        mov word[rcx + rsi + 4], 16
        mov word[rcx + rsi + 6], dx
        mov qword[rcx + rsi + 8], r15
        and qword[rcx + rsi + 16], 0
        mov rbx, rax
        jmp objtool_LBB18_17
objtool_LBB18_22:
        test ecx, ecx
        sete cl
        and cl, al
        cmp cl, 1
        jne objtool_LBB18_39
objtool_LBB18_23:
        lea r14, [objtool_L_str_159]
        cmp r12d, 64
        jb objtool_LBB18_449
        mov qword[rbp - 112], rbx
        mov rbx, qword[source_bytes]
        lea r15, [hdr]
        push 64
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call memcpy
        lea rsi, [objtool_L_str_174]
        mov rdi, r15
        call starts
        test eax, eax
        je objtool_LBB18_449
        cmp word[hdr+18], 62
        jne objtool_LBB18_449
        cmp dword[hdr+20], 1
        jne objtool_LBB18_449
        cmp word[hdr+52], 64
        jne objtool_LBB18_449
        cmp word[hdr+58], 64
        jne objtool_LBB18_449
        movzx r14d, word[hdr+60]
        cmp r14w, -257
        ja objtool_LBB18_38
        mov r15, qword[hdr+40]
        cmp r15, 64
        jb objtool_LBB18_38
        mov eax, r15d
        and eax, 7
        jne objtool_LBB18_38
        sub r12, r15
        jb objtool_LBB18_38
        cmp r12, 64
        jb objtool_LBB18_38
        movzx r13d, word[hdr+16]
        cmp r13w, 1
        je objtool_LBB18_37
        call dump_only
        test eax, eax
        sete al
        cmp dword[output_format], 1
        setne cl
        add r13d, -4
        cmp r13w, -2
        jb objtool_LBB18_38
        and al, cl
        jne objtool_LBB18_38
objtool_LBB18_37:
        add rbx, r15
        lea r15, [rbp - 320]
        push 64
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call memcpy
        cmp dword[r15 + 4], 0
        je objtool_LBB18_58
objtool_LBB18_38:
        lea r14, [objtool_L_str_159]
        jmp objtool_LBB18_449
objtool_LBB18_39:
        mov qword[rbp - 112], rbx
        xor ebx, ebx
        mov r15d, 0
        cmp r12d, 64
        jb objtool_LBB18_41
        mov rax, qword[source_bytes]
        cmp word[rax], 23117
        sete r15b
objtool_LBB18_41:
        call big_object
        mov r13d, eax
        test r15b, r15b
        je objtool_LBB18_46
        mov rax, qword[source_bytes]
        mov ebx, dword[rax + 60]
        lea r14, [objtool_L_str_160]
        cmp r12d, ebx
        jb objtool_LBB18_449
        mov rcx, r12
        sub rcx, rbx
        cmp rcx, 24
        jb objtool_LBB18_449
        cmp dword[rax + rbx], 17744
        jne objtool_LBB18_449
        add ebx, 4
objtool_LBB18_46:
        xor eax, eax
        test r13d, r13d
        setne al
        push 20
        pop rdx
        push 56
        pop rcx
        cmove ecx, edx
        mov dword[coff_header], ecx
        lea eax, [2*rax + 18]
        mov dword[coff_width], eax
        lea r14, [objtool_L_str_160]
        cmp r12d, ebx
        jb objtool_LBB18_449
        mov r9d, ebx
        mov rax, r12
        sub rax, r9
        cmp rax, rcx
        jb objtool_LBB18_449
        mov rax, qword[source_bytes]
        lea rbx, [rax + r9]
        add rax, r9
        add rax, 6
        test r13d, r13d
        cmove rax, rbx
        movzx r11d, word[rax]
        je objtool_LBB18_51
        mov r10d, dword[rbx + 44]
        xor eax, eax
        jmp objtool_LBB18_52
objtool_LBB18_50:
        lea r14, [objtool_L_str_158]
        jmp objtool_LBB18_449
objtool_LBB18_51:
        movzx r10d, word[rbx + 2]
        movzx eax, word[rbx + 16]
objtool_LBB18_52:
        cmp r11w, -31132
        setne dl
        cmp r11w, 332
        setne sil
        test dl, sil
        jne objtool_LBB18_449
        test r10d, r10d
        je objtool_LBB18_449
        test r13d, r13d
        je objtool_LBB18_60
        xor edx, edx
        lea rsi, [coff_read.uuid]
objtool_LBB18_56:
        cmp rdx, 16
        je objtool_LBB18_69
        mov dil, byte[rbx + rdx + 12]
        lea r8, [rdx + 1]
        cmp dil, byte[rdx + rsi]
        mov rdx, r8
        je objtool_LBB18_56
        jmp objtool_LBB18_449
objtool_LBB18_58:
        movzx eax, r14w
        mov dword[sec_count], eax
        mov rcx, qword[rbp - 288]
        test eax, eax
        je objtool_LBB18_73
        test rcx, rcx
        jne objtool_LBB18_38
        jmp objtool_LBB18_75
objtool_LBB18_60:
        cmp r10d, 65280
        setb dl
        or dl, r15b
        cmp dl, 1
        jne objtool_LBB18_449
objtool_LBB18_61:
        add r9d, ecx
        add r9d, eax
        cmp r12d, r9d
        jb objtool_LBB18_449
        mov ecx, r10d
        imul rcx, rcx, 40
        sub r12, r9
        cmp r12, rcx
        jb objtool_LBB18_449
        test r15b, r15b
        mov qword[rbp - 120], r10
        je objtool_LBB18_95
        cmp eax, 2
        jb objtool_LBB18_449
        xor ecx, ecx
        cmp r11w, -31132
        sete cl
        movzx edx, word[rbx + 20]
        shl ecx, 8
        add ecx, 267
        cmp ecx, edx
        jne objtool_LBB18_449
        mov qword[rbp - 48], r9
        cmp byte[padding], 0
        jne objtool_LBB18_189
        cmp dword[address_count], 0
        jne objtool_LBB18_189
        mov r12d, r11d
        jmp objtool_LBB18_96
objtool_LBB18_69:
        cmp dword[rbx + 28], 0
        jne objtool_LBB18_449
        cmp dword[rbx + 32], 0
        jne objtool_LBB18_449
        cmp dword[rbx + 36], 0
        jne objtool_LBB18_449
        cmp dword[rbx + 40], 0
        jne objtool_LBB18_449
        jmp objtool_LBB18_61
objtool_LBB18_73:
        lea rax, [rcx - 1048577]
        cmp rax, -983297
        jb objtool_LBB18_38
        mov dword[sec_count], ecx
        mov eax, ecx
objtool_LBB18_75:
        movzx ecx, word[hdr+62]
        mov dword[shstrings], ecx
        cmp ecx, 65535
        je objtool_LBB18_78
        cmp cx, -257
        ja objtool_LBB18_38
        cmp dword[rbp - 280], 0
        je objtool_LBB18_80
        jmp objtool_LBB18_38
objtool_LBB18_78:
        mov ecx, dword[rbp - 280]
        cmp ecx, 65280
        jb objtool_LBB18_38
        mov dword[shstrings], ecx
objtool_LBB18_80:
        cmp ecx, eax
        jae objtool_LBB18_38
        cmp eax, 2
        jb objtool_LBB18_38
        test ecx, ecx
        je objtool_LBB18_38
        mov eax, eax
        shl rax, 6
        cmp r12, rax
        jb objtool_LBB18_38
        call section_tables
        test eax, eax
        je objtool_LBB18_38
        mov rbx, qword[sections]
        mov rax, qword[source_bytes]
        mov rsi, qword[hdr+40]
        mov qword[rbp - 152], rax
        add rsi, rax
        mov r12d, dword[sec_count]
        mov edx, r12d
        shl edx, 6
        mov rdi, rbx
        call memcpy
        mov eax, dword[input_size]
        mov rcx, qword[payload]
        mov qword[rbp - 72], rcx
        lea rcx, [rbx + 112]
        push 1
        pop rdx
        mov qword[rbp - 104], rbx
objtool_LBB18_86:
        cmp rdx, r12
        jae objtool_LBB18_141
        cmp dword[rcx - 8], r12d
        jae objtool_LBB18_38
        mov rsi, qword[rcx]
        lea rdi, [rsi - 1]
        test rsi, rdi
        jne objtool_LBB18_38
        cmp dword[rcx - 44], 8
        jne objtool_LBB18_91
        xor esi, esi
        jmp objtool_LBB18_94
objtool_LBB18_91:
        mov rsi, qword[rcx - 24]
        mov rdi, rax
        sub rdi, rsi
        jb objtool_LBB18_38
        cmp rdi, qword[rcx - 16]
        jb objtool_LBB18_38
        add rsi, qword[rbp - 152]
objtool_LBB18_94:
        mov rdi, qword[rbp - 72]
        mov qword[rdi + 8*rdx], rsi
        inc rdx
        add rcx, 64
        jmp objtool_LBB18_86
objtool_LBB18_95:
        mov r12d, r11d
        mov qword[rbp - 48], r9
objtool_LBB18_96:
        xor eax, eax
        mov qword[rbp - 64], rax
objtool_LBB18_97:
        lea r14d, [r10 + 1]
        mov dword[original_count], r14d
        imul edi, r14d, 101
        call section_workspace
        test eax, eax
        je objtool_LBB18_140
        mov rsi, qword[sections]
        mov eax, r14d
        mov rcx, rax
        shl rcx, 6
        add rcx, rsi
        mov qword[names], rcx
        mov qword[rbp - 80], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[payload], rcx
        mov qword[rbp - 72], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_original], rcx
        mov qword[rbp - 192], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_index], rcx
        lea rdx, [rcx + 4*rax]
        mov qword[rbp - 224], rdx
        mov qword[coff_names], rdx
        shl rax, 2
        xor edx, edx
        mov r9, qword[rbp - 48]
        mov r10, qword[rbp - 120]
objtool_LBB18_99:
        cmp rax, rdx
        je objtool_LBB18_101
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB18_99
objtool_LBB18_101:
        mov qword[rbp - 104], rsi
        mov eax, r9d
        movzx ecx, r15b
        inc ecx
        lea rdx, [rbx + 48]
        add rbx, 8
        test r13d, r13d
        xorps xmm0, xmm0
        movups dqword[hdr], xmm0
        mov word[hdr+16], cx
        mov word[hdr+18], r12w
        movups dqword[hdr+20], xmm0
        movups dqword[hdr+36], xmm0
        cmovne rbx, rdx
        movups dqword[hdr+48], xmm0
        mov ecx, dword[rbx]
        mov esi, dword[rbx + 4]
        mov edx, dword[coff_width]
        imul rsi, rdx
        add rsi, rcx
        mov rcx, qword[source_bytes]
        add r9, rcx
        mov edx, dword[input_size]
        imul edi, r10d, 40
        add edi, eax
        mov dword[rbp - 208], edi
        mov rdi, rdx
        sub rdi, rsi
        setae al
        mov qword[rbp - 248], rdi
        cmp rdi, 4
        setae dil
        and dil, al
        mov byte[rbp - 81], dil
        mov qword[rbp - 152], rcx
        add rsi, rcx
        mov qword[rbp - 184], rsi
        cmp qword[alloc_prefix], 0
        setne al
        cmp dword[output_format], 1
        setne cl
        and cl, al
        mov byte[rbp - 164], cl
        mov ecx, 4294967256
        or rcx, 39
        cmp r12w, -31132
        push -1
        pop rax
        cmove rcx, rax
        sub rcx, qword[rbp - 64]
        mov qword[rbp - 232], rcx
        xor ebx, ebx
        push 1
        pop r8
        lea r14, [objtool_L_str_160]
        mov qword[rbp - 48], r9
        mov qword[rbp - 216], rdx
objtool_LBB18_102:
        cmp r8d, r10d
        ja objtool_LBB18_193
        imul r13d, r8d, 40
        add r13d, -40
        mov r10d, dword[r9 + r13 + 16]
        mov ecx, dword[r9 + r13 + 20]
        mov edi, dword[r9 + r13 + 36]
        test rcx, rcx
        je objtool_LBB18_108
        cmp edx, ecx
        jb objtool_LBB18_449
        mov rax, rdx
        sub rax, rcx
        cmp rax, r10
        jb objtool_LBB18_449
        test r10d, r10d
        je objtool_LBB18_108
        cmp ecx, dword[rbp - 208]
        jb objtool_LBB18_449
objtool_LBB18_108:
        test r10d, r10d
        je objtool_LBB18_111
        test ecx, ecx
        jne objtool_LBB18_111
        mov eax, edi
        and eax, 128
        je objtool_LBB18_449
objtool_LBB18_111:
        add r13, r9
        test r15b, r15b
        mov dword[rbp - 56], edi
        mov qword[rbp - 96], rbx
        mov qword[rbp - 176], rcx
        je objtool_LBB18_113
        mov eax, dword[r13 + 8]
        cmp eax, r10d
        mov ecx, r10d
        cmovb ecx, eax
        test eax, eax
        cmove ecx, r10d
        mov eax, ecx
        mov qword[rbp - 136], rax
        jmp objtool_LBB18_114
objtool_LBB18_113:
        mov qword[rbp - 136], r10
objtool_LBB18_114:
        mov dword[rbp - 160], r8d
        mov r14d, r8d
        lea rax, [r14 + 8*r14]
        mov qword[rbp - 128], rax
        mov rbx, qword[rbp - 224]
        lea r12, [rbx + rax]
        mov rdi, r12
        mov rsi, r13
        push 8
        pop rdx
        call memcpy
        mov r10, r14
        mov rax, qword[rbp - 128]
        mov byte[rbx + rax + 8], 0
        mov rax, qword[rbp - 80]
        mov qword[rax + 8*r14], r12
        mov qword[rbp - 128], r13
        cmp byte[r13], 47
        lea r14, [objtool_L_str_160]
        mov r9, qword[rbp - 48]
        mov rbx, qword[rbp - 96]
        jne objtool_LBB18_126
        mov ecx, ebx
        add rcx, r9
        xor eax, eax
        push 1
        pop rdx
        mov r8, qword[rbp - 184]
objtool_LBB18_116:
        cmp rdx, 8
        je objtool_LBB18_120
        movzx esi, byte[rcx + rdx]
        test esi, esi
        je objtool_LBB18_120
        lea edi, [rsi - 58]
        cmp dil, -10
        jb objtool_LBB18_449
        imul eax, eax, 10
        add eax, esi
        add eax, -48
        inc rdx
        jmp objtool_LBB18_116
objtool_LBB18_120:
        cmp byte[rbp - 81], 0
        je objtool_LBB18_449
        cmp eax, 4
        jb objtool_LBB18_449
        mov ecx, dword[r8]
        cmp eax, ecx
        jae objtool_LBB18_449
        cmp qword[rbp - 248], rcx
        jb objtool_LBB18_449
        cmp byte[r8 + rcx - 1], 0
        jne objtool_LBB18_449
        mov r12d, eax
        add r12, r8
        mov rax, qword[rbp - 80]
        mov qword[rax + 8*r10], r12
objtool_LBB18_126:
        mov rax, qword[rbp - 192]
        mov qword[rax + 8*r10], r12
        mov r8d, dword[rbp - 56]
        test r8b, 96
        setne r12b
        test r8w, 2560
        sete al
        cmp byte[rbp - 164], 0
        mov qword[rbp - 200], r10
        je objtool_LBB18_134
        mov rax, qword[rbp - 80]
        mov r13, qword[rax + 8*r10]
        mov rdi, r13
        lea rsi, [objtool_L_str_186]
        call starts
        mov r12b, 1
        mov cl, 1
        test eax, eax
        jne objtool_LBB18_132
        mov rdi, r13
        lea rsi, [objtool_L_str_187]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB18_132
        mov rdi, r13
        lea rsi, [objtool_L_str_188]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB18_132
        mov rdi, r13
        lea rsi, [objtool_L_str_189]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB18_132
        mov rdi, r13
        lea rsi, [objtool_L_str_190]
        call starts
        test eax, eax
        setne cl
objtool_LBB18_132:
        mov r8d, dword[rbp - 56]
        test r8b, -96
        mov r9, qword[rbp - 48]
        jne objtool_LBB18_135
        mov eax, r8d
        shr al, 6
        xor cl, 1
        and cl, al
        mov r12d, ecx
        jmp objtool_LBB18_135
objtool_LBB18_134:
        and r12b, al
objtool_LBB18_135:
        mov rax, qword[rbp - 128]
        mov edx, dword[rax + 12]
        mov eax, dword[rbp - 136]
        cmp qword[rbp - 64], 0
        mov r10, qword[rbp - 120]
        je objtool_LBB18_139
        test edx, edx
        je objtool_LBB18_139
        mov rcx, qword[rbp - 232]
        sub rcx, rdx
        setae sil
        cmp rcx, rax
        setae dil
        and dil, sil
        mov ecx, 0
        cmovne rcx, qword[rbp - 64]
        cmp dil, 1
        jne objtool_LBB18_449
        add rdx, rcx
objtool_LBB18_139:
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
        mov r13, qword[rbp - 200]
        mov rcx, r13
        shl rcx, 6
        mov r11, qword[rbp - 176]
        test r11, r11
        push 8
        pop r8
        cmove edi, r8d
        mov r8, qword[rbp - 104]
        and dword[r8 + rcx], 0
        mov dword[r8 + rcx + 4], edi
        movzx edi, r12b
        add edi, edi
        mov qword[r8 + rcx + 8], rdi
        mov qword[r8 + rcx + 16], rdx
        and qword[r8 + rcx + 24], 0
        mov qword[r8 + rcx + 32], rax
        and qword[r8 + rcx + 40], 0
        mov qword[r8 + rcx + 48], rsi
        and qword[r8 + rcx + 56], 0
        add r11, qword[rbp - 152]
        mov rax, qword[rbp - 72]
        mov qword[rax + 8*r13], r11
        mov r8d, dword[rbp - 160]
        inc r8d
        add ebx, 40
        mov rdx, qword[rbp - 216]
        jmp objtool_LBB18_102
objtool_LBB18_140:
        lea r14, [objtool_L_str_160]
        jmp objtool_LBB18_449
objtool_LBB18_141:
        mov r13d, dword[shstrings]
        mov edi, r13d
        call strings
        test eax, eax
        je objtool_LBB18_38
        mov edx, dword[symtab]
        mov esi, dword[shndx]
        mov rax, r13
        shl rax, 6
        mov rcx, qword[rbp - 104]
        add rax, rcx
        add rax, 32
        mov qword[rbp - 56], rax
        mov rax, qword[names]
        mov qword[rbp - 80], rax
        movzx eax, word[hdr+16]
        mov word[rbp - 48], ax
        mov eax, dword[output_format]
        mov dword[rbp - 120], eax
        lea r15, [rcx + 120]
        push 1
        pop rbx
        mov dword[rbp - 96], esi
        mov dword[rbp - 64], esi
        mov dword[rbp - 128], edx
        mov dword[rbp - 136], edx
objtool_LBB18_143:
        cmp rbx, r12
        jae objtool_LBB18_194
        mov edi, dword[r15 - 56]
        mov rax, qword[rbp - 56]
        cmp qword[rax], rdi
        jbe objtool_LBB18_38
        mov rax, qword[rbp - 72]
        add rdi, qword[rax + 8*r13]
        mov rax, qword[rbp - 80]
        mov qword[rax + 8*rbx], rdi
        cmp word[rbp - 48], 1
        jne objtool_LBB18_188
        mov ecx, dword[r15 - 52]
        cmp ecx, 18
        jne objtool_LBB18_153
        cmp dword[rbp - 64], 0
        jne objtool_LBB18_38
        cmp qword[r15 - 48], 0
        jne objtool_LBB18_38
        cmp dword[r15 - 12], 0
        jne objtool_LBB18_38
        cmp qword[r15], 4
        jne objtool_LBB18_38
        test byte[r15 - 32], 3
        jne objtool_LBB18_38
        mov dword[shndx], ebx
        mov eax, ebx
        mov dword[rbp - 96], ebx
        mov dword[rbp - 64], ebx
        jmp objtool_LBB18_188
objtool_LBB18_153:
        cmp dword[rbp - 120], 1
        jne objtool_LBB18_155
        cmp ecx, 2
        jne objtool_LBB18_188
objtool_LBB18_155:
        mov r14, qword[r15 - 48]
        test r14b, 16
        je objtool_LBB18_158
        mov rsi, qword[r15]
        test rsi, rsi
        je objtool_LBB18_38
        mov rax, qword[r15 - 24]
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB18_38
objtool_LBB18_158:
        cmp ecx, 17
        ja objtool_LBB18_169
        mov eax, 131464
        bt eax, ecx
        jb objtool_LBB18_188
        mov eax, 114688
        bt eax, ecx
        jae objtool_LBB18_163
        test byte[r15 - 24], 7
        jne objtool_LBB18_38
        test qword[r15], -9
        je objtool_LBB18_188
        jmp objtool_LBB18_38
objtool_LBB18_163:
        cmp ecx, 4
        jne objtool_LBB18_169
        mov eax, dword[r15 - 12]
        test eax, eax
        je objtool_LBB18_38
        cmp eax, r12d
        jae objtool_LBB18_38
        cmp qword[r15], 24
        jne objtool_LBB18_38
        mov rax, qword[r15 - 24]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB18_38
        test byte[r15 - 32], 7
        je objtool_LBB18_188
        jmp objtool_LBB18_38
objtool_LBB18_169:
        cmp ecx, 1
        je objtool_LBB18_188
        cmp ecx, 1879048193
        je objtool_LBB18_181
        cmp ecx, 1879002115
        je objtool_LBB18_185
        cmp ecx, 2
        jne objtool_LBB18_38
        cmp dword[rbp - 136], 0
        jne objtool_LBB18_38
        mov r14d, dword[r15 - 16]
        mov edi, r14d
        call strings
        test eax, eax
        je objtool_LBB18_38
        mov rax, qword[r15 - 24]
        test rax, rax
        je objtool_LBB18_38
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB18_38
        cmp qword[r15], 24
        jne objtool_LBB18_38
        mov ecx, dword[r15 - 12]
        cmp rax, rcx
        jb objtool_LBB18_38
        test byte[r15 - 32], 7
        jne objtool_LBB18_38
        mov dword[symtab], ebx
        mov dword[symcount], eax
        mov dword[strtab], r14d
        mov eax, ebx
        mov dword[rbp - 128], ebx
        mov dword[rbp - 136], ebx
        jmp objtool_LBB18_188
objtool_LBB18_181:
        lea rsi, [objtool_L_str_184]
        call ends
        test eax, eax
        je objtool_LBB18_38
        cmp dword[r15 - 16], 0
        jne objtool_LBB18_38
        test r14b, 5
        jne objtool_LBB18_38
        cmp dword[r15 - 12], 0
        je objtool_LBB18_188
        jmp objtool_LBB18_38
objtool_LBB18_185:
        lea rsi, [objtool_L_str_185]
        call ends
        test eax, eax
        je objtool_LBB18_38
        cmp dword[r15 - 12], 0
        jne objtool_LBB18_38
        and r14d, 7
        or r14, qword[r15]
        jne objtool_LBB18_38
objtool_LBB18_188:
        inc rbx
        add r15, 64
        jmp objtool_LBB18_143
objtool_LBB18_189:
        cmp eax, 32
        jb objtool_LBB18_449
        mov eax, dword[rbx + 48]
        mov qword[rbp - 64], rax
        mov r12d, r11d
        cmp r11w, -31132
        jne objtool_LBB18_192
        mov rcx, qword[rbp - 64]
        shl rcx, 32
        mov eax, dword[rbx + 44]
        or rcx, rax
        mov qword[rbp - 64], rcx
objtool_LBB18_192:
        mov r10, qword[rbp - 120]
        jmp objtool_LBB18_97
objtool_LBB18_193:
        mov dl, 1
        cmp byte[elf_rules], 0
        jne objtool_LBB18_222
        jmp objtool_LBB18_224
objtool_LBB18_194:
        cmp word[rbp - 48], 1
        jne objtool_LBB18_220
        cmp word[hdr+56], 0
        jne objtool_LBB18_38
        cmp qword[hdr+32], 0
        jne objtool_LBB18_38
        mov eax, dword[rbp - 128]
        mov qword[rbp - 48], rax
        cmp dword[rbp - 96], 0
        je objtool_LBB18_201
        cmp dword[rbp - 128], 0
        je objtool_LBB18_38
        mov eax, dword[rbp - 96]
        mov rdx, rax
        shl rdx, 6
        mov rcx, qword[rbp - 104]
        mov esi, dword[rbp - 128]
        cmp dword[rcx + rdx + 40], esi
        jne objtool_LBB18_38
        mov ecx, dword[symcount]
        mov rsi, rcx
        shl rsi, 2
        mov rdi, qword[rbp - 104]
        cmp qword[rdi + rdx + 32], rsi
        jne objtool_LBB18_38
        jmp objtool_LBB18_203
objtool_LBB18_201:
        cmp dword[rbp - 128], 0
        je objtool_LBB18_218
        mov ecx, dword[symcount]
        xor eax, eax
objtool_LBB18_203:
        mov rdx, qword[rbp - 72]
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rdx + 8*rsi]
        mov esi, dword[strtab]
        shl rsi, 6
        mov rdi, qword[rbp - 104]
        add rsi, rdi
        add rsi, 32
        xor edi, edi
        xor r8d, r8d
objtool_LBB18_204:
        xor r13d, r13d
        cmp ecx, r8d
        je objtool_LBB18_219
        cmp dword[rbp - 96], 0
        je objtool_LBB18_207
        mov r9, qword[rbp - 72]
        mov r9, qword[r9 + 8*rax]
        mov r10d, edi
        mov r13d, dword[r9 + r10]
objtool_LBB18_207:
        mov r9d, r8d
        imul r9, r9, 24
        lea r10, [rdx + r9]
        mov r10d, dword[r10]
        cmp qword[rsi], r10
        jbe objtool_LBB18_38
        movzx r9d, word[rdx + r9 + 6]
        test r8d, r8d
        jne objtool_LBB18_210
        test r9w, r9w
        jne objtool_LBB18_38
objtool_LBB18_210:
        cmp r9d, 65535
        je objtool_LBB18_215
        test r13d, r13d
        jne objtool_LBB18_38
        lea r10d, [r9 + 13]
        cmp r10w, -3
        ja objtool_LBB18_217
        cmp r9w, -257
        ja objtool_LBB18_38
        cmp r12d, r9d
        ja objtool_LBB18_217
        jmp objtool_LBB18_38
objtool_LBB18_215:
        cmp r13d, 65280
        jb objtool_LBB18_38
        cmp r13d, r12d
        jae objtool_LBB18_38
objtool_LBB18_217:
        inc r8d
        add edi, 4
        jmp objtool_LBB18_204
objtool_LBB18_218:
        mov r13b, 1
objtool_LBB18_219:
        cmp dword[rbp - 120], 1
        jne objtool_LBB18_656
objtool_LBB18_220:
        cmp byte[elf_rules], 0
        je objtool_LBB18_223
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        jne objtool_LBB18_223
objtool_LBB18_222:
        lea r14, [objtool_L_str_161]
        jmp objtool_LBB18_449
objtool_LBB18_223:
        xor edx, edx
objtool_LBB18_224:
        mov ecx, dword[dwo]
        test ecx, ecx
        je objtool_LBB18_228
        cmp dword[input_format], 1
        sete al
        or al, dl
        lea r14, [objtool_L_str_162]
        jne objtool_LBB18_449
        mov eax, dword[output_format]
        cmp eax, 1
        je objtool_LBB18_449
        cmp eax, 3
        je objtool_LBB18_449
objtool_LBB18_228:
        cmp byte[debug_only], 1
        jne objtool_LBB18_231
        lea r14, [objtool_L_str_163]
        test dl, dl
        jne objtool_LBB18_449
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        je objtool_LBB18_449
        jmp objtool_LBB18_232
objtool_LBB18_231:
        test dl, dl
        jne objtool_LBB18_233
objtool_LBB18_232:
        mov eax, dword[sec_count]
        mov dword[original_count], eax
objtool_LBB18_233:
        mov dword[rbp - 48], edx
        mov dword[rbp - 56], ecx
        mov al, byte[only]
        mov byte[rbp - 64], al
        cmp al, 1
        jne objtool_LBB18_239
        mov r14d, dword[original_count]
        push 1
        pop r12
        push 1
        pop rbx
        lea r13, [objtool_L_str_164]
objtool_LBB18_235:
        cmp r12, r14
        jae objtool_LBB18_239
        mov rax, qword[rbp - 80]
        mov r15, qword[rax + 8*r12]
        xor edi, edi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB18_238
        mov edi, ebx
        mov rsi, r15
        call find_rule
        test rax, rax
        jne objtool_LBB18_299
objtool_LBB18_238:
        inc r12
        jmp objtool_LBB18_235
objtool_LBB18_239:
        mov al, byte[editing]
        test al, al
        jne objtool_LBB18_245
        cmp dword[dumps], 0
        jne objtool_LBB18_245
objtool_LBB18_241:
        call dump_only
        test eax, eax
        je objtool_LBB18_275
        cmp dword[input_format], 1
        je objtool_LBB18_275
        mov eax, dword[input_size]
        mov dword[used], eax
objtool_LBB18_244:
        xor r14d, r14d
        jmp objtool_LBB18_449
objtool_LBB18_245:
        mov ecx, dword[output_format]
        cmp ecx, 3
        sete dl
        or dl, byte[rbp - 48]
        cmp ecx, 1
        sete cl
        lea r14, [objtool_L_str_165]
        test dl, dl
        jne objtool_LBB18_449
        and al, cl
        jne objtool_LBB18_449
        mov r9d, dword[rule_count]
        mov r14d, dword[sec_count]
        mov r15d, dword[original_count]
        mov r10, qword[updated]
        mov rax, qword[prior_size]
        mov qword[rbp - 200], rax
        xor r11d, r11d
        test r9d, r9d
        cmovle r9d, r11d
        lea rbx, [rules]
        mov r8, qword[rbp - 104]
        mov qword[rbp - 160], r9
        mov qword[rbp - 176], r10
objtool_LBB18_248:
        cmp r11, r9
        je objtool_LBB18_241
        imul r12, r11, 48
        mov r13d, dword[r12 + rbx]
        cmp r13d, 12
        jl objtool_LBB18_272
        jne objtool_LBB18_253
        cmp r14d, 1048576
        je objtool_LBB18_317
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
        mov qword[r8 + rcx], rsi
        xorps xmm0, xmm0
        movups dqword[r8 + rcx + 8], xmm0
        movups dqword[r8 + rcx + 24], xmm0
        and qword[r8 + rcx + 40], 0
        mov qword[r8 + rcx + 48], rdx
        and qword[r8 + rcx + 56], 0
        mov r14d, eax
        jmp objtool_LBB18_269
objtool_LBB18_253:
        mov qword[rbp - 128], r14
        mov qword[rbp - 96], r11
        mov qword[rbp - 120], r12
        lea r14, [r12 + rbx]
        add r14, 8
        xor r12d, r12d
        push 1
        pop rbx
objtool_LBB18_254:
        cmp rbx, r15
        jae objtool_LBB18_259
        mov rax, qword[rbp - 80]
        mov rdi, qword[rax + 8*rbx]
        mov rsi, qword[r14]
        call same
        test eax, eax
        je objtool_LBB18_258
        test r12d, r12d
        jne objtool_LBB18_300
        mov r12d, ebx
objtool_LBB18_258:
        inc rbx
        jmp objtool_LBB18_254
objtool_LBB18_259:
        test r12d, r12d
        je objtool_LBB18_319
        mov eax, r12d
        mov qword[rbp - 136], rax
        mov rsi, rax
        shl rsi, 6
        mov rax, qword[rbp - 104]
        mov eax, dword[rax + rsi + 4]
        cmp eax, 1
        je objtool_LBB18_263
        cmp eax, 1879048193
        je objtool_LBB18_263
        cmp eax, 7
        jne objtool_LBB18_413
objtool_LBB18_263:
        cmp r13d, 14
        lea rbx, [rules]
        mov r12, qword[rbp - 120]
        jne objtool_LBB18_267
        mov r10, qword[rbp - 176]
        mov rdx, qword[rbp - 136]
        cmp byte[r10 + rdx], 0
        mov rax, qword[rbp - 200]
        lea rax, [rax + 8*rdx]
        mov r8, qword[rbp - 104]
        lea rcx, [r8 + rsi + 32]
        cmovne rcx, rax
        mov eax, dword[rcx]
        mov dword[r12 + rbx + 40], eax
        test eax, eax
        mov r9, qword[rbp - 160]
        mov r11, qword[rbp - 96]
        je objtool_LBB18_323
        cmp byte[r10 + rdx], 0
        je objtool_LBB18_273
        mov rax, qword[r8 + rsi + 24]
        add rax, qword[rbp - 152]
        jmp objtool_LBB18_274
objtool_LBB18_267:
        mov qword[rbp - 224], rsi
        mov rdi, qword[r14]
        call selected
        test eax, eax
        mov r13, qword[rbp - 136]
        je objtool_LBB18_322
        mov r10, qword[rbp - 176]
        mov byte[r10 + r13], 1
        mov r8, qword[rbp - 104]
        mov rax, qword[rbp - 224]
        mov rax, qword[r8 + rax + 32]
        mov rcx, qword[rbp - 200]
        mov qword[rcx + 8*r13], rax
        mov r9, qword[rbp - 160]
        mov r11, qword[rbp - 96]
        mov r14, qword[rbp - 128]
objtool_LBB18_269:
        mov rsi, r13
        shl rsi, 6
        mov rdi, qword[r8 + rsi + 56]
        mov ecx, dword[r12 + rbx + 40]
        test rdi, rdi
        je objtool_LBB18_271
        mov rax, rcx
        xor edx, edx
        div rdi
        test rdx, rdx
        jne objtool_LBB18_318
objtool_LBB18_271:
        mov qword[r8 + rsi + 32], rcx
        mov rax, qword[r12 + rbx + 32]
        mov rcx, qword[rbp - 72]
        mov qword[rcx + 8*r13], rax
objtool_LBB18_272:
        inc r11
        jmp objtool_LBB18_248
objtool_LBB18_273:
        mov rax, qword[rbp - 72]
        mov rax, qword[rax + 8*rdx]
objtool_LBB18_274:
        mov r14, qword[rbp - 128]
        mov qword[r12 + rbx + 32], rax
        jmp objtool_LBB18_272
objtool_LBB18_275:
        mov eax, dword[output_format]
        cmp eax, 1
        jne objtool_LBB18_301
        mov cl, byte[padding]
        mov r12d, dword[address_count]
        test r12d, r12d
        sete al
        mov byte[rbp - 56], cl
        not cl
        and cl, al
        mov eax, dword[rbp - 48]
        or al, cl
        jne objtool_LBB18_342
        cmp word[hdr+16], 1
        je objtool_LBB18_342
        movzx eax, word[hdr+56]
        test eax, eax
        je objtool_LBB18_342
        cmp eax, 65535
        jne objtool_LBB18_281
        mov rax, qword[sections]
        mov eax, dword[rax + 44]
objtool_LBB18_281:
        lea r14, [objtool_L_str_166]
        test eax, eax
        je objtool_LBB18_449
        mov rcx, qword[hdr+32]
        cmp rcx, 64
        jb objtool_LBB18_449
        cmp word[hdr+54], 56
        jne objtool_LBB18_449
        mov edx, dword[input_size]
        mov qword[rbp - 64], rdx
        sub rdx, rcx
        jb objtool_LBB18_449
        mov ebx, eax
        imul rax, rbx, 56
        cmp rdx, rax
        jb objtool_LBB18_449
        mov r13, qword[new_symbols]
        mov dword[rbp - 80], 0
        mov r15, qword[source_bytes]
        xor eax, eax
        mov qword[rbp - 48], rax
objtool_LBB18_287:
        sub rbx, 1
        jb objtool_LBB18_324
        mov rsi, qword[hdr+32]
        add rsi, r15
        lea rdi, [rbp - 320]
        push 56
        pop rdx
        call memcpy
        cmp dword[rbp - 320], 1
        jne objtool_LBB18_298
        mov rsi, qword[rbp - 288]
        mov rcx, qword[rbp - 280]
        cmp rsi, rcx
        ja objtool_LBB18_449
        mov rax, qword[rbp - 64]
        sub rax, qword[rbp - 312]
        jb objtool_LBB18_449
        cmp rax, rsi
        jb objtool_LBB18_449
        mov rdx, qword[rbp - 304]
        mov rax, rdx
        add rax, rcx
        jb objtool_LBB18_449
        mov rax, qword[rbp - 296]
        add rsi, rax
        jb objtool_LBB18_449
        test rcx, rcx
        je objtool_LBB18_298
        cmp dword[rbp - 48], 0
        je objtool_LBB18_297
        mov rcx, qword[rbp - 48]
        dec ecx
        imul rcx, rcx, 56
        mov rsi, qword[r13 + rcx + 40]
        add rsi, qword[r13 + rcx + 16]
        cmp rdx, rsi
        jb objtool_LBB18_449
objtool_LBB18_297:
        mov rdx, qword[rbp - 48]
        mov ecx, edx
        inc edx
        mov qword[rbp - 48], rdx
        imul rcx, rcx, 56
        mov rdx, qword[rbp - 272]
        mov qword[r13 + rcx + 48], rdx
        movups xmm0, dqword[rbp - 320]
        movups xmm1, dqword[rbp - 304]
        movups xmm2, dqword[rbp - 288]
        movups dqword[r13 + rcx + 32], xmm2
        movups dqword[r13 + rcx + 16], xmm1
        movups dqword[r13 + rcx], xmm0
        test rax, rax
        mov eax, dword[rbp - 80]
        push 1
        pop rcx
        cmovne eax, ecx
        mov dword[rbp - 80], eax
objtool_LBB18_298:
        add r15, 56
        jmp objtool_LBB18_287
objtool_LBB18_299:
        mov r14, r13
        jmp objtool_LBB18_449
objtool_LBB18_300:
        lea r14, [objtool_L_str_191]
        jmp objtool_LBB18_449
objtool_LBB18_301:
        cmp byte[rbp - 48], 0
        je objtool_LBB18_304
        cmp dword[address_count], 0
        je objtool_LBB18_310
        lea r14, [objtool_L_str_168]
        jmp objtool_LBB18_449
objtool_LBB18_304:
        cmp eax, 3
        jne objtool_LBB18_306
        lea r14, [objtool_L_str_171]
        jmp objtool_LBB18_449
objtool_LBB18_306:
        mov r12d, dword[add_count]
        push 4
        pop rdi
        mov r13, 77309411328
        test r12d, r12d
        je objtool_LBB18_312
        lea r14, [objtool_L_str_172]
        mov r8d, dword[rbp - 56]
        cmp r8d, 2
        je objtool_LBB18_449
        mov ecx, dword[symtab]
        test ecx, ecx
        je objtool_LBB18_320
        mov edx, dword[sec_count]
        jmp objtool_LBB18_424
objtool_LBB18_310:
        cmp eax, 2
        jne objtool_LBB18_313
        lea r14, [objtool_L_str_169]
        jmp objtool_LBB18_449
objtool_LBB18_312:
        mov r9, r12
        mov eax, dword[symcount]
        mov r8d, dword[rbp - 56]
        jmp objtool_LBB18_429
objtool_LBB18_313:
        cmp word[hdr+16], 1
        lea r14, [objtool_L_str_170]
        jne objtool_LBB18_449
        cmp word[hdr+18], -31132
        jne objtool_LBB18_449
        mov ecx, dword[coff_width]
        mov rsi, qword[source_bytes]
        cmp ecx, 20
        jne objtool_LBB18_397
        push 48
        jmp objtool_LBB18_399
objtool_LBB18_317:
        lea r14, [objtool_L_str_196]
        jmp objtool_LBB18_449
objtool_LBB18_318:
        lea r14, [objtool_L_str_197]
        jmp objtool_LBB18_449
objtool_LBB18_319:
        lea r14, [objtool_L_str_192]
        jmp objtool_LBB18_449
objtool_LBB18_320:
        mov r14, qword[names]
        mov r15d, dword[shstrings]
        mov rdi, qword[r14 + 8*r15]
        lea rbx, [objtool_L_str_177]
        mov rsi, rbx
        call same
        mov ecx, dword[sec_count]
        cmp eax, 1
        mov edx, 1048575
        sbb edx, 0
        cmp ecx, edx
        jbe objtool_LBB18_414
        lea r14, [objtool_L_str_172]
        jmp objtool_LBB18_449
objtool_LBB18_322:
        lea r14, [objtool_L_str_195]
        jmp objtool_LBB18_449
objtool_LBB18_323:
        lea r14, [objtool_L_str_194]
        jmp objtool_LBB18_449
objtool_LBB18_324:
        cmp dword[rbp - 48], 0
        je objtool_LBB18_342
        mov r15d, dword[original_count]
        mov rbx, qword[sections]
        cmp dword[rbp - 80], 0
        setne al
        cmp dword[rbp - 48], 1
        sete cl
        or cl, al
        mov byte[rbp - 64], cl
        push 1
        pop rdi
        mov dword[rbp - 72], r12d
objtool_LBB18_326:
        cmp rdi, r15
        jae objtool_LBB18_342
        mov r14, rdi
        shl r14, 6
        test byte[rbx + r14 + 8], 2
        je objtool_LBB18_341
        mov r12, rdi
        call raw_part
        mov rdi, r12
        mov r12d, dword[rbp - 72]
        test eax, eax
        je objtool_LBB18_341
        lea rax, [rbx + r14]
        add rax, 16
        xor ecx, ecx
        mov rdx, qword[rbp - 48]
objtool_LBB18_330:
        cmp ecx, edx
        jae objtool_LBB18_334
        lea esi, [rdx + rcx]
        shr esi, 1
        imul r8, rsi, 56
        mov r8, qword[r13 + r8 + 16]
        cmp r8, qword[rax]
        ja objtool_LBB18_333
        inc esi
        mov ecx, esi
        jmp objtool_LBB18_330
objtool_LBB18_333:
        mov edx, esi
        jmp objtool_LBB18_330
objtool_LBB18_334:
        test ecx, ecx
        je objtool_LBB18_416
        mov ecx, ecx
        imul rcx, rcx, 56
        mov rsi, qword[rbx + r14 + 24]
        mov r11, qword[r13 + rcx - 48]
        mov rdx, rsi
        sub rdx, r11
        jb objtool_LBB18_416
        add rcx, r13
        mov r8, qword[rbx + r14 + 32]
        add rsi, r8
        add r11, qword[rcx - 24]
        cmp rsi, r11
        ja objtool_LBB18_416
        mov rsi, qword[rcx - 16]
        sub rsi, r8
        jb objtool_LBB18_416
        mov r8, qword[rax]
        sub r8, qword[rcx - 40]
        cmp r8, rsi
        ja objtool_LBB18_416
        cmp byte[rbp - 64], 0
        je objtool_LBB18_341
        add rdx, qword[rcx - 32]
        mov qword[rax], rdx
objtool_LBB18_341:
        inc rdi
        jmp objtool_LBB18_326
objtool_LBB18_342:
        push 64
        pop r15
        mov eax, dword[stride]
        cmp eax, 1
        adc eax, 0
        mov qword[rbp - 48], rax
        mov rax, qword[new_symbols]
        mov qword[rbp - 80], rax
        xor r13d, r13d
        cmp word[hdr+16], 1
        setne r13b
        test r12d, r12d
        setne al
        or byte[rbp - 56], al
        xor r14d, r14d
        push 1
        pop rbx
        mov r12d, dword[original_count]
objtool_LBB18_343:
        mov eax, r12d
        cmp rbx, rax
        jae objtool_LBB18_353
        mov edi, ebx
        call raw_part
        test eax, eax
        je objtool_LBB18_352
        cmp dword[address_count], 0
        mov r14, qword[sections]
        je objtool_LBB18_347
        mov rax, qword[names]
        mov rdi, qword[rax + 8*rbx]
        lea rsi, [r14 + r15]
        call place_section
        test eax, eax
        je objtool_LBB18_418
objtool_LBB18_347:
        test byte[rbp - 56], 1
        je objtool_LBB18_349
        mov rax, qword[r14 + r15 + 16]
        mov rdi, qword[r14 + r15 + 32]
        test rax, rax
        push 1
        pop rcx
        cmovne r13d, ecx
        add rax, rdi
        jae objtool_LBB18_350
        jmp objtool_LBB18_418
objtool_LBB18_349:
        mov rdi, qword[r14 + r15 + 32]
objtool_LBB18_350:
        call byte_size
        cmp eax, 67108864
        ja objtool_LBB18_418
        mov ecx, eax
        mov r12d, dword[original_count]
        mov rax, qword[sections]
        mov rax, qword[rax + r15 + 16]
        xor edx, edx
        div qword[rbp - 48]
        mov rdx, qword[rbp - 112]
        cmp rax, rdx
        cmovae rax, rdx
        test ecx, ecx
        cmovne rdx, rax
        mov qword[rbp - 112], rdx
        push 1
        pop rax
        mov r14d, eax
objtool_LBB18_352:
        inc rbx
        add r15, 64
        jmp objtool_LBB18_343
objtool_LBB18_353:
        mov ecx, dword[address_count]
        xor esi, esi
        test ecx, ecx
        cmovle ecx, esi
        imul rcx, rcx, 24
        lea rdx, [addresses]
        push 1
        pop rdi
        mov rax, qword[rbp - 112]
objtool_LBB18_354:
        cmp rcx, rsi
        je objtool_LBB18_356
        cmp byte[rsi + rdx + 18], 0
        cmovne r13d, edi
        add rsi, 24
        jmp objtool_LBB18_354
objtool_LBB18_356:
        test r14d, r14d
        je objtool_LBB18_385
objtool_LBB18_357:
        xor ecx, ecx
        test r13d, r13d
        cmove rax, rcx
        mov qword[rbp - 112], rax
        push 1
        pop rbx
        lea r14, [objtool_L_str_167]
objtool_LBB18_358:
        mov eax, r12d
        cmp rbx, rax
        jae objtool_LBB18_391
        mov r12, qword[sections]
        mov edi, ebx
        call raw_part
        test eax, eax
        je objtool_LBB18_383
        mov r15, rbx
        shl r15, 6
        mov edi, dword[r12 + r15 + 32]
        call byte_size
        test eax, eax
        je objtool_LBB18_383
        mov ecx, eax
        mov rax, qword[r12 + r15 + 16]
        xor edx, edx
        div qword[rbp - 48]
        mov rdx, r12
        test r13d, r13d
        mov qword[rbp - 72], r12
        je objtool_LBB18_363
        mov r12, rax
        sub r12, qword[rbp - 112]
        mov r10, qword[rbp - 80]
        jmp objtool_LBB18_365
objtool_LBB18_363:
        mov r12, qword[rdx + r15 + 48]
        cmp r12, 67108864
        mov r10, qword[rbp - 80]
        ja objtool_LBB18_449
        cmp r12, 1
        adc r12, 0
        mov eax, dword[used]
        add rax, r12
        dec rax
        neg r12
        and r12, rax
objtool_LBB18_365:
        push 1
        pop r11
        cmp r12, 67108864
        ja objtool_LBB18_449
        mov edx, ecx
        mov eax, 67108864
        sub rax, r12
        mov rcx, rdx
        mov qword[rbp - 64], rdx
        cmp rax, rdx
        jb objtool_LBB18_449
        cmp dword[stride], 0
        setne cl
        mov eax, dword[used]
        test r13d, r13d
        je objtool_LBB18_377
        or cl, byte[rbp - 56]
        test cl, 1
        je objtool_LBB18_377
        lea ecx, [rax + 7]
        shr ecx, 3
        mov rdx, qword[rbp - 64]
        add rdx, r12
        add rdx, 7
        shr rdx, 3
        sub edx, ecx
        jbe objtool_LBB18_373
        add rcx, r10
        xor esi, esi
objtool_LBB18_371:
        cmp rdx, rsi
        je objtool_LBB18_373
        mov byte[rcx + rsi], 0
        inc rsi
        jmp objtool_LBB18_371
objtool_LBB18_373:
        mov rcx, qword[rbp - 64]
        lea rdx, [r12 + rcx]
        mov esi, r12d
objtool_LBB18_374:
        mov ecx, esi
        cmp rdx, rcx
        jbe objtool_LBB18_377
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
        jb objtool_LBB18_384
        or dil, r8b
        mov byte[r10 + rcx], dil
        inc esi
        jmp objtool_LBB18_374
objtool_LBB18_377:
        mov rdi, qword[result_bytes]
        cmp r12, rax
        jbe objtool_LBB18_381
        mov cl, byte[gap_byte]
objtool_LBB18_379:
        cmp r12, rax
        je objtool_LBB18_381
        mov byte[rdi + rax], cl
        inc rax
        jmp objtool_LBB18_379
objtool_LBB18_381:
        mov rax, qword[rbp - 72]
        add rax, r15
        add rax, 32
        add rdi, r12
        mov rcx, qword[payload]
        mov rsi, qword[rcx + 8*rbx]
        mov edx, dword[rax]
        call copy_bytes
        mov rcx, qword[rbp - 64]
        add rcx, r12
        mov eax, dword[used]
        cmp rcx, rax
        jbe objtool_LBB18_383
        mov dword[used], ecx
objtool_LBB18_383:
        inc rbx
        mov r12d, dword[original_count]
        jmp objtool_LBB18_358
objtool_LBB18_384:
        lea rax, [objtool_L_str_201]
        mov qword[transform_error], rax
        jmp objtool_LBB18_449
objtool_LBB18_385:
        cmp byte[padding], 1
        jne objtool_LBB18_418
        cmp dword[input_format], 1
        lea r14, [objtool_L_str_167]
        jne objtool_LBB18_449
        cmp dword[input_size], 0
        jne objtool_LBB18_449
        lea rdi, [objtool_L_str_175]
        call selected
        test eax, eax
        je objtool_LBB18_449
        mov rax, qword[names]
        mov rdi, qword[rax + 8]
        mov rbx, qword[sections]
        lea rsi, [rbx + 64]
        call place_section
        test eax, eax
        je objtool_LBB18_449
        mov rax, qword[rbx + 80]
        xor edx, edx
        div qword[rbp - 48]
        push 1
        pop r13
        jmp objtool_LBB18_357
objtool_LBB18_391:
        mov rax, qword[pad_to]
        sub rax, qword[rbp - 112]
        jbe objtool_LBB18_244
        mov ecx, dword[used]
        cmp rax, rcx
        jbe objtool_LBB18_244
        cmp rax, 67108865
        jae objtool_LBB18_417
        mov rdx, qword[result_bytes]
        mov sil, byte[gap_byte]
objtool_LBB18_395:
        cmp rax, rcx
        je objtool_LBB18_419
        mov byte[rdx + rcx], sil
        inc rcx
        jmp objtool_LBB18_395
objtool_LBB18_397:
        cmp word[rsi + 16], 0
        jne objtool_LBB18_449
        push 8
objtool_LBB18_399:
        pop r9
        mov edi, dword[rsi + r9 + 4]
        mov eax, 67108864
        xor edx, edx
        div ecx
        cmp edi, eax
        ja objtool_LBB18_449
        mov qword[rbp - 48], rcx
        mov eax, dword[coff_header]
        mov qword[rbp - 56], rax
        mov r15d, dword[original_count]
        mov r8, rsi
        mov qword[rbp - 112], r9
        mov eax, dword[rsi + r9]
        test rax, rax
        jne objtool_LBB18_403
        test edi, edi
        jne objtool_LBB18_731
objtool_LBB18_403:
        mov qword[rbp - 64], rdi
        mov ecx, dword[input_size]
        cmp ecx, eax
        jb objtool_LBB18_731
        mov rdx, qword[rbp - 64]
        imul edx, dword[rbp - 48]
        mov rsi, rcx
        sub rsi, rax
        cmp rsi, rdx
        jb objtool_LBB18_731
        imul edi, r15d, 40
        mov r9, qword[rbp - 56]
        add edi, r9d
        add edi, -40
        mov dword[rbp - 72], edi
        add r8, rax
        mov qword[rbp - 152], r8
        lea rdi, [r8 + rdx]
        mov qword[rbp - 104], rdi
        test rax, rax
        je objtool_LBB18_574
        cmp eax, dword[rbp - 72]
        jb objtool_LBB18_731
        lea edi, [rdx + 4]
        cmp rsi, rdi
        jb objtool_LBB18_731
        mov rsi, qword[rbp - 104]
        mov esi, dword[rsi]
        mov qword[rbp - 120], rsi
        cmp rsi, 4
        jb objtool_LBB18_731
        add eax, edx
        cmp ecx, eax
        jb objtool_LBB18_731
        sub rcx, rax
        cmp rcx, qword[rbp - 120]
        jb objtool_LBB18_731
        cmp dword[rbp - 120], 4
        jne objtool_LBB18_730
        push 4
        pop rax
        jmp objtool_LBB18_575
objtool_LBB18_413:
        lea r14, [objtool_L_str_193]
        jmp objtool_LBB18_449
objtool_LBB18_414:
        lea esi, [rcx + 1]
        mov dword[sec_count], esi
        mov dword[symtab], ecx
        test eax, eax
        je objtool_LBB18_420
        mov edx, esi
        mov esi, r15d
        jmp objtool_LBB18_421
objtool_LBB18_416:
        lea r14, [objtool_L_str_166]
        jmp objtool_LBB18_449
objtool_LBB18_417:
        lea rax, [objtool_L_str_202]
        mov qword[transform_error], rax
objtool_LBB18_418:
        lea r14, [objtool_L_str_167]
        jmp objtool_LBB18_449
objtool_LBB18_419:
        mov dword[used], eax
        jmp objtool_LBB18_244
objtool_LBB18_420:
        lea edx, [rcx + 2]
        mov dword[sec_count], edx
objtool_LBB18_421:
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
        lea r8, [objtool_L_str_176]
        mov qword[r14 + 8*rcx], r8
        mov r8, qword[payload]
        lea r9, [prepare_additions.zero]
        mov qword[r8 + 8*rcx], r9
        test eax, eax
        jne objtool_LBB18_423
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
        mov qword[r14 + 8*rax], rbx
        lea rsi, [objtool_L_str_179]
        mov qword[r8 + 8*rax], rsi
objtool_LBB18_423:
        lea r14, [objtool_L_str_172]
        push 4
        pop rdi
        mov r8d, dword[rbp - 56]
objtool_LBB18_424:
        cmp dword[shndx], 0
        jne objtool_LBB18_428
        cmp edx, 65281
        jb objtool_LBB18_428
        cmp edx, 1048576
        je objtool_LBB18_449
        lea eax, [rdx + 1]
        mov dword[sec_count], eax
        mov dword[shndx], edx
        mov rax, qword[names]
        mov edx, edx
        lea rsi, [objtool_L_str_208]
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
objtool_LBB18_428:
        mov eax, dword[symcount]
        mov r9, r12
        lea ecx, [rax + r12]
        cmp ecx, 2796202
        ja objtool_LBB18_449
objtool_LBB18_429:
        mov rdx, qword[required]
        mov eax, eax
        xor ecx, ecx
objtool_LBB18_430:
        cmp rax, rcx
        je objtool_LBB18_432
        mov byte[rdx + rcx], 0
        inc rcx
        jmp objtool_LBB18_430
objtool_LBB18_432:
        mov qword[rbp - 152], rdx
        mov r14d, dword[sec_count]
        mov ebx, dword[shndx]
        mov rsi, qword[sections]
        mov dil, byte[all]
        mov r10d, dword[shstrings]
        mov eax, dword[symtab]
        mov qword[rbp - 104], rax
        mov r11d, dword[strtab]
        mov eax, dword[original_count]
        mov qword[rbp - 112], rax
        mov rax, qword[names]
        mov qword[rbp - 80], rax
        mov r15, qword[new_index]
        cmp r8d, 2
        setne al
        mov ecx, edi
        xor cl, 1
        or cl, byte[keep]
        test r9d, r9d
        setne dl
        or dl, cl
        and dl, al
        movzx ecx, dl
        mov qword[rbp - 48], rsi
        lea r12, [rsi + 68]
        xor edx, edx
        push 1
        pop r13
        push 1
        pop rsi
        mov byte[rbp - 72], dil
objtool_LBB18_433:
        cmp r13, r14
        jae objtool_LBB18_447
        cmp rbx, r13
        je objtool_LBB18_446
        mov eax, dword[r12]
        cmp eax, 4
        je objtool_LBB18_446
        cmp eax, 17
        je objtool_LBB18_446
        cmp eax, 1879002115
        sete al
        test al, dil
        jne objtool_LBB18_446
        cmp r10, r13
        jne objtool_LBB18_440
        mov dword[r15 + 4*r10], 1
        jmp objtool_LBB18_446
objtool_LBB18_440:
        cmp qword[rbp - 104], r13
        je objtool_LBB18_445
        cmp r11, r13
        je objtool_LBB18_445
        cmp r13, qword[rbp - 112]
        jae objtool_LBB18_444
        mov rax, qword[rbp - 80]
        mov rdi, qword[rax + 8*r13]
        mov qword[rbp - 120], r10
        mov qword[rbp - 96], r11
        mov dword[rbp - 128], ecx
        mov dword[rbp - 136], edx
        call selected
        push 1
        pop rsi
        mov edx, dword[rbp - 136]
        mov ecx, dword[rbp - 128]
        mov r11, qword[rbp - 96]
        mov r10, qword[rbp - 120]
        mov dil, byte[rbp - 72]
        test eax, eax
        je objtool_LBB18_446
objtool_LBB18_444:
        mov dword[r15 + 4*r13], 1
        mov edx, esi
        jmp objtool_LBB18_446
objtool_LBB18_445:
        mov dword[r15 + 4*r13], ecx
objtool_LBB18_446:
        inc r13
        add r12, 64
        jmp objtool_LBB18_433
objtool_LBB18_447:
        test edx, edx
        sete al
        test byte[rbp - 64], al
        je objtool_LBB18_450
objtool_LBB18_448:
        mov rax, qword[add_error]
        test rax, rax
        lea r14, [objtool_L_str_173]
        cmovne r14, rax
objtool_LBB18_449:
        mov rax, r14
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB18_450:
        mov rax, qword[rbp - 48]
        lea rbx, [rax + 68]
        push 1
        pop r12
        mov dl, byte[rbp - 72]
objtool_LBB18_451:
        cmp r12, r14
        jae objtool_LBB18_457
        cmp dword[rbp - 56], 2
        sete al
        cmp dword[rbx], 4
        setne cl
        or al, dl
        or al, cl
        test al, 1
        jne objtool_LBB18_456
        mov eax, dword[rbx + 40]
        cmp dword[r15 + 4*rax], 0
        je objtool_LBB18_456
        mov rax, qword[rbp - 80]
        mov rsi, qword[rax + 8*r12]
        push 1
        pop rdi
        call find_rule
        mov dl, byte[rbp - 72]
        test rax, rax
        jne objtool_LBB18_456
        mov dword[r15 + 4*r12], 1
objtool_LBB18_456:
        inc r12
        add rbx, 64
        jmp objtool_LBB18_451
objtool_LBB18_457:
        cmp dword[rbp - 56], 2
        jne objtool_LBB18_533
objtool_LBB18_458:
        push 1
        pop rax
        push 1
        pop rdx
objtool_LBB18_459:
        cmp rax, r14
        jae objtool_LBB18_463
        cmp dword[r15 + 4*rax], 0
        je objtool_LBB18_462
        mov dword[r15 + 4*rax], edx
        inc edx
objtool_LBB18_462:
        inc rax
        jmp objtool_LBB18_459
objtool_LBB18_463:
        push 1
        pop r9
        mov qword[rbp - 160], rdx
objtool_LBB18_464:
        mov eax, r14d
        cmp r9, rax
        jae objtool_LBB18_550
        mov r11, qword[new_index]
        mov r10d, dword[r11 + 4*r9]
        test r10, r10
        je objtool_LBB18_522
        mov rcx, qword[new_sections]
        shl r10, 6
        mov rax, qword[sections]
        mov rdx, r9
        shl rdx, 6
        movups xmm0, dqword[rax + rdx]
        movups xmm1, dqword[rax + rdx + 16]
        movups xmm2, dqword[rax + rdx + 32]
        movups xmm3, dqword[rax + rdx + 48]
        movups dqword[rcx + r10 + 32], xmm2
        movups dqword[rcx + r10 + 48], xmm3
        movups dqword[rcx + r10 + 16], xmm1
        movups dqword[rcx + r10], xmm0
        mov qword[rbp - 48], rcx
        mov ecx, dword[rcx + r10 + 40]
        test rcx, rcx
        je objtool_LBB18_468
        mov rsi, qword[rbp - 48]
        add rsi, r10
        add rsi, 40
        mov ecx, dword[r11 + 4*rcx]
        mov dword[rsi], ecx
        test ecx, ecx
        je objtool_LBB18_448
objtool_LBB18_468:
        mov rcx, qword[rbp - 48]
        mov ecx, dword[rcx + r10 + 4]
        cmp ecx, 4
        mov qword[rbp - 64], r9
        mov qword[rbp - 56], r10
        je objtool_LBB18_475
        cmp ecx, 17
        jne objtool_LBB18_486
        mov rcx, qword[rbp - 48]
        add rcx, r10
        add rcx, 32
        mov qword[rcx], 4
        lea rax, [rax + rdx + 32]
        mov rdx, qword[payload]
        push 4
        pop rsi
        push 4
        pop rdi
objtool_LBB18_471:
        mov edi, edi
        cmp qword[rax], rdi
        jbe objtool_LBB18_486
        mov r8, qword[rdx + 8*r9]
        mov r8d, dword[r8 + rdi]
        cmp dword[r11 + 4*r8], 0
        je objtool_LBB18_474
        add rsi, 4
        mov qword[rcx], rsi
objtool_LBB18_474:
        add edi, 4
        jmp objtool_LBB18_471
objtool_LBB18_475:
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        push 24
        pop r12
        je objtool_LBB18_477
        mov rcx, qword[rbp - 48]
        cmp qword[rcx + r10 + 32], 0
        jne objtool_LBB18_595
objtool_LBB18_477:
        mov rcx, qword[rbp - 48]
        lea rdx, [rcx + r10]
        add rdx, 32
        mov esi, dword[rdx + 12]
        mov rcx, rsi
        shl rcx, 6
        mov rax, qword[rax + rcx + 32]
        mov qword[rbp - 72], rax
        mov eax, dword[r11 + 4*rsi]
        mov qword[rbp - 80], rdx
        mov dword[rdx + 12], eax
        mov rax, qword[payload]
        mov rcx, qword[rax + 8*r9]
        mov eax, dword[symcount]
        mov qword[rbp - 112], rax
        mov rax, qword[updated]
        mov qword[rbp - 104], rax
        mov rax, qword[prior_size]
        mov qword[rbp - 120], rax
        xor ebx, ebx
        mov rax, qword[required]
        mov qword[rbp - 152], rax
        mov qword[rbp - 96], r11
        mov qword[rbp - 128], rsi
        mov qword[rbp - 136], rcx
objtool_LBB18_478:
        mov ebx, ebx
        mov rax, qword[rbp - 80]
        mov rax, qword[rax]
        xor edx, edx
        div r12
        cmp rax, rbx
        jbe objtool_LBB18_486
        imul rax, rbx, 24
        mov rdi, qword[rcx + rax + 8]
        mov r15, rdi
        shr r15, 32
        cmp r15, qword[rbp - 112]
        jae objtool_LBB18_448
        mov rax, qword[rcx + rax]
        mov r13, qword[rbp - 72]
        sub r13, rax
        jbe objtool_LBB18_448
        mov rdx, qword[rbp - 104]
        cmp byte[rdx + rsi], 0
        je objtool_LBB18_485
        mov rdx, qword[rbp - 120]
        mov r14, qword[rdx + 8*rsi]
        sub r14, rax
        jbe objtool_LBB18_448
        call reloc_width
        mov rcx, qword[rbp - 136]
        mov rsi, qword[rbp - 128]
        mov r11, qword[rbp - 96]
        mov r10, qword[rbp - 56]
        mov r9, qword[rbp - 64]
        mov eax, eax
        cmp r13, rax
        jb objtool_LBB18_448
        cmp r14, rax
        jb objtool_LBB18_448
objtool_LBB18_485:
        mov rax, qword[rbp - 152]
        mov byte[rax + r15], 1
        inc ebx
        jmp objtool_LBB18_478
objtool_LBB18_486:
        mov r15, r11
        mov eax, dword[original_count]
        mov r14, qword[names]
        mov rbx, qword[r14 + 8*r9]
        cmp r9, rax
        mov qword[rbp - 80], rax
        jb objtool_LBB18_488
        xor r13d, r13d
        jmp objtool_LBB18_489
objtool_LBB18_488:
        push 2
        pop rdi
        mov rsi, rbx
        call find_rule
        mov r10, qword[rbp - 56]
        mov r9, qword[rbp - 64]
        mov r13, rax
objtool_LBB18_489:
        mov rax, qword[rbp - 48]
        lea r12, [rax + r10]
        add r12, 4
        lea r14, [r14 + 8*r9]
        push 3
        pop rdi
        mov rsi, rbx
        call find_rule
        mov rdi, qword[rbp - 56]
        mov rcx, r13
        or rcx, rax
        mov rsi, r15
        je objtool_LBB18_501
        mov ecx, dword[r12]
        cmp ecx, 1
        je objtool_LBB18_492
        cmp ecx, 8
        jne objtool_LBB18_497
objtool_LBB18_492:
        test r13, r13
        je objtool_LBB18_495
        mov ecx, dword[r13 + 24]
        mov rdx, qword[r13 + 16]
        mov qword[r14], rdx
        test ecx, ecx
        js objtool_LBB18_495
        mov rdx, qword[rbp - 48]
        mov qword[rdx + rdi + 8], rcx
objtool_LBB18_495:
        test rax, rax
        je objtool_LBB18_501
        movsxd rcx, dword[rax + 24]
        mov rdx, qword[rbp - 48]
        mov qword[rdx + rdi + 8], rcx
        jmp objtool_LBB18_501
objtool_LBB18_497:
        cmp ecx, 17
        jne objtool_LBB18_448
        test rax, rax
        jne objtool_LBB18_448
        cmp dword[r13 + 24], 0
        jns objtool_LBB18_448
        mov rcx, qword[r13 + 16]
        mov qword[r14], rcx
objtool_LBB18_501:
        mov rcx, qword[group_of]
        mov r9, qword[rbp - 64]
        mov ecx, dword[rcx + 4*r9]
        test rcx, rcx
        je objtool_LBB18_503
        xor edx, edx
        cmp dword[rsi + 4*rcx], 0
        setne dl
        mov r8, qword[rbp - 48]
        mov rcx, qword[r8 + rdi + 8]
        mov rsi, -513
        and rcx, rsi
        shl edx, 9
        or rdx, rcx
        mov qword[r8 + rdi + 8], rdx
objtool_LBB18_503:
        cmp byte[debug_only], 1
        jne objtool_LBB18_510
        test rax, rax
        jne objtool_LBB18_510
        mov rax, qword[rbp - 48]
        test byte[rax + rdi + 8], 2
        je objtool_LBB18_510
        mov eax, dword[r12]
        cmp eax, 16
        ja objtool_LBB18_508
        mov ecx, 114690
        bt ecx, eax
        jb objtool_LBB18_509
objtool_LBB18_508:
        cmp eax, 1879048193
        jne objtool_LBB18_510
objtool_LBB18_509:
        mov dword[r12], 8
objtool_LBB18_510:
        cmp r9, qword[rbp - 80]
        jae objtool_LBB18_519
        cmp dword[address_count], 0
        je objtool_LBB18_519
        mov eax, dword[symtab]
        cmp r9, rax
        je objtool_LBB18_519
        mov eax, dword[strtab]
        cmp r9, rax
        je objtool_LBB18_519
        mov eax, dword[shstrings]
        cmp r9, rax
        je objtool_LBB18_519
        mov eax, dword[r12]
        cmp eax, 4
        je objtool_LBB18_519
        cmp eax, 17
        je objtool_LBB18_519
        cmp eax, 1879002115
        je objtool_LBB18_519
        mov rax, qword[rbp - 48]
        lea rsi, [rax + rdi]
        lea rax, [r13 + 8]
        test r13, r13
        cmovne r14, rax
        mov rdi, qword[r14]
        call place_section
        mov rdi, qword[rbp - 56]
        mov r9, qword[rbp - 64]
        test eax, eax
        je objtool_LBB18_448
objtool_LBB18_519:
        cmp dword[reverse_group], 0
        mov rdx, qword[rbp - 160]
        jne objtool_LBB18_523
        cmp dword[stride], 0
        jne objtool_LBB18_523
        test byte[padding], 1
        jne objtool_LBB18_523
objtool_LBB18_522:
        inc r9
        mov r14d, dword[sec_count]
        jmp objtool_LBB18_464
objtool_LBB18_523:
        cmp dword[r12], 1
        jne objtool_LBB18_522
        mov eax, dword[original_count]
        cmp r9, rax
        jae objtool_LBB18_522
        mov rbx, qword[rbp - 48]
        mov edi, dword[rbx + rdi + 32]
        call byte_size
        mov rdx, qword[rbp - 56]
        mov ecx, eax
        mov qword[rbx + rdx + 32], rcx
        mov rax, qword[pad_to]
        sub rax, qword[rbx + rdx + 16]
        jbe objtool_LBB18_528
        cmp rax, rcx
        jbe objtool_LBB18_528
        mov rcx, qword[rbp - 48]
        add rcx, rdx
        add rcx, 32
        mov qword[rcx], rax
        mov rcx, rax
objtool_LBB18_528:
        cmp rcx, 67108864
        mov r9, qword[rbp - 64]
        ja objtool_LBB18_448
        mov rax, qword[rbp - 48]
        mov rsi, qword[rax + rdx + 56]
        test rsi, rsi
        je objtool_LBB18_531
        mov rax, rcx
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB18_448
objtool_LBB18_531:
        cmp dword[input_format], 1
        mov rdx, qword[rbp - 160]
        jne objtool_LBB18_522
        mov qword[resource_sym+80], rcx
        mov qword[resource_sym+56], rcx
        jmp objtool_LBB18_522
objtool_LBB18_533:
        mov rcx, qword[payload]
        mov rax, qword[rbp - 104]
        mov qword[rbp - 56], rcx
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 64], rax
        push 1
        pop r12
objtool_LBB18_534:
        cmp r12, qword[rbp - 112]
        jae objtool_LBB18_458
        mov r13, r12
        shl r13, 6
        mov rax, qword[rbp - 48]
        cmp dword[rax + r13 + 4], 17
        jne objtool_LBB18_543
        mov rax, qword[rbp - 80]
        mov rdi, qword[rax + 8*r12]
        call selected
        test eax, eax
        je objtool_LBB18_543
        mov rax, qword[rbp - 48]
        mov ebx, dword[rax + r13 + 44]
        mov rdi, qword[rbp - 64]
        mov esi, ebx
        call symbol_section
        mov ecx, eax
        cmp r12, rcx
        je objtool_LBB18_541
        test eax, eax
        je objtool_LBB18_541
        cmp eax, r14d
        jae objtool_LBB18_541
        cmp dword[r15 + 4*rcx], 0
        je objtool_LBB18_543
objtool_LBB18_541:
        mov rdi, qword[rbp - 64]
        mov esi, ebx
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB18_448
        mov rbx, rax
        push 4
        pop rdi
        mov rsi, rax
        call find_rule
        test rax, rax
        je objtool_LBB18_544
objtool_LBB18_543:
        inc r12
        jmp objtool_LBB18_534
objtool_LBB18_544:
        test byte[rbp - 72], 1
        je objtool_LBB18_546
        push 5
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB18_543
objtool_LBB18_546:
        mov rax, qword[rbp - 48]
        add rax, r13
        add rax, 44
        mov rcx, qword[rax - 12]
        push 4
        pop rdx
objtool_LBB18_547:
        mov edx, edx
        cmp rcx, rdx
        jbe objtool_LBB18_543
        mov rsi, qword[rbp - 56]
        mov rsi, qword[rsi + 8*r12]
        mov esi, dword[rsi + rdx]
        add edx, 4
        cmp dword[r15 + 4*rsi], 0
        je objtool_LBB18_547
        mov dword[r15 + 4*r12], 1
        mov eax, dword[rax]
        mov rcx, qword[rbp - 152]
        mov byte[rcx + rax], 1
        jmp objtool_LBB18_543
objtool_LBB18_550:
        test edx, edx
        je objtool_LBB18_448
        push 64
        pop rdi
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB18_448
        mov ecx, dword[symtab]
        mov rax, rcx
        mov qword[rbp - 104], rcx
        test rcx, rcx
        je objtool_LBB18_853
        mov rcx, qword[new_index]
        mov rax, qword[rbp - 104]
        mov qword[rbp - 48], rcx
        mov eax, dword[rcx + 4*rax]
        mov qword[rbp - 128], rax
        test rax, rax
        je objtool_LBB18_853
        mov ecx, dword[add_count]
        mov rax, qword[new_sections]
        mov qword[rbp - 64], rax
        mov qword[rbp - 152], rcx
        test rcx, rcx
        je objtool_LBB18_599
        mov eax, dword[symcount]
        mov dword[rbp - 120], eax
        mov r15d, dword[sec_count]
        mov rax, qword[names]
        mov qword[rbp - 112], rax
        xor eax, eax
        mov qword[rbp - 72], rax
        lea rax, [objtool_L_str_215]
        mov qword[rbp - 96], rax
objtool_LBB18_556:
        mov rax, qword[rbp - 72]
        cmp rax, qword[rbp - 152]
        je objtool_LBB18_599
        imul rax, qword[rbp - 72], 48
        lea rdx, [additions]
        cmp qword[rax + rdx + 16], 0
        mov ecx, 0
        cmove ecx, dword[rbp - 120]
        mov dword[rax + rdx + 40], ecx
        and dword[rax + rdx + 36], 0
        mov r13, qword[rax + rdx + 8]
        test r13, r13
        je objtool_LBB18_573
        lea rcx, [additions]
        add rax, rcx
        add rax, 36
        mov qword[rbp - 80], rax
        mov dword[rbp - 56], 0
        push 1
        pop rbx
objtool_LBB18_559:
        cmp rbx, r15
        jae objtool_LBB18_572
        mov rax, qword[rbp - 48]
        mov r14d, dword[rax + 4*rbx]
        test r14, r14
        je objtool_LBB18_570
        mov edi, ebx
        call prefix_for
        mov rsi, r13
        test rax, rax
        je objtool_LBB18_564
        mov r12, rax
        mov rdi, r13
        mov rsi, rax
        call starts
        test eax, eax
        je objtool_LBB18_570
        mov rdi, r12
        call length
        mov esi, eax
        add rsi, r13
objtool_LBB18_564:
        mov rax, qword[rbp - 112]
        mov rdi, qword[rax + 8*rbx]
        call same
        test eax, eax
        je objtool_LBB18_570
        cmp dword[rbp - 56], 0
        jne objtool_LBB18_597
        mov rax, r14
        shl rax, 6
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 16
        ja objtool_LBB18_571
        mov edx, 115074
        bt edx, ecx
        jae objtool_LBB18_571
objtool_LBB18_568:
        mov rcx, qword[rbp - 80]
        mov rcx, qword[rcx - 12]
        mov rdx, qword[rbp - 64]
        cmp rcx, qword[rdx + rax + 32]
        ja objtool_LBB18_597
        mov rax, qword[rbp - 80]
        mov dword[rax], r14d
        mov eax, r14d
        mov dword[rbp - 56], r14d
objtool_LBB18_570:
        inc rbx
        jmp objtool_LBB18_559
objtool_LBB18_571:
        cmp ecx, 1879048193
        je objtool_LBB18_568
        jmp objtool_LBB18_597
objtool_LBB18_572:
        cmp dword[rbp - 56], 0
        je objtool_LBB18_598
objtool_LBB18_573:
        inc qword[rbp - 72]
        jmp objtool_LBB18_556
objtool_LBB18_574:
        xor eax, eax
objtool_LBB18_575:
        mov qword[rbp - 120], rax
objtool_LBB18_576:
        mov rax, qword[required]
        xor ecx, ecx
        mov rdx, qword[rbp - 64]
objtool_LBB18_577:
        cmp rdx, rcx
        je objtool_LBB18_579
        mov byte[rax + rcx], 0
        inc rcx
        jmp objtool_LBB18_577
objtool_LBB18_579:
        mov rax, qword[sym_index]
        lea rcx, [4*rdx]
        xor edx, edx
objtool_LBB18_580:
        cmp rcx, rdx
        je objtool_LBB18_582
        mov byte[rax + rdx], -1
        inc rdx
        jmp objtool_LBB18_580
objtool_LBB18_582:
        mov r14, qword[names]
        xor r13d, r13d
        push 1
        pop rbx
        mov rax, qword[coff_index]
        mov qword[rbp - 80], rax
objtool_LBB18_583:
        cmp rbx, r15
        jae objtool_LBB18_591
        mov r12, qword[r14 + 8*rbx]
        mov rdi, r12
        call selected
        test eax, eax
        je objtool_LBB18_590
        push 3
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        jne objtool_LBB18_731
        push 2
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB18_589
        cmp dword[rax + 24], 0
        jns objtool_LBB18_731
        mov rax, qword[rax + 16]
        mov qword[r14 + 8*rbx], rax
objtool_LBB18_589:
        inc r13d
        mov rax, qword[rbp - 80]
        mov dword[rax + 4*rbx], r13d
objtool_LBB18_590:
        inc rbx
        jmp objtool_LBB18_583
objtool_LBB18_591:
        test r13d, r13d
        je objtool_LBB18_731
        imul eax, r13d, 40
        mov dword[rbp - 128], eax
        mov rdi, qword[rbp - 56]
        add edi, eax
        push 1
        pop rsi
        mov qword[rbp - 56], rsi
        call reserve
        test eax, eax
        js objtool_LBB18_731
        mov rbx, qword[result_bytes]
        mov rsi, qword[source_bytes]
        mov edx, dword[coff_header]
        mov rdi, rbx
        call memcpy
        mov eax, r13d
        shr eax, 8
        cmp dword[rbp - 48], 20
        jne objtool_LBB18_692
        mov byte[rbx + 44], r13b
        mov byte[rbx + 45], al
        mov eax, r13d
        shr eax, 16
        mov byte[rbx + 46], al
        shr r13d, 24
        push 47
        pop rcx
        mov eax, r13d
        jmp objtool_LBB18_693
objtool_LBB18_595:
        lea rax, [objtool_L_str_205]
        jmp objtool_LBB18_596
objtool_LBB18_597:
        lea rax, [objtool_L_str_214]
        mov qword[rbp - 96], rax
objtool_LBB18_598:
        mov rax, qword[rbp - 96]
        jmp objtool_LBB18_691
objtool_LBB18_599:
        mov eax, dword[strtab]
        mov rcx, qword[rbp - 48]
        mov edx, dword[rcx + 4*rax]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 104]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 112], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 192], rax
        and dword[rax], 0
        xor eax, eax
        mov rbx, qword[new_symbols]
objtool_LBB18_600:
        cmp rax, 24
        je objtool_LBB18_602
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB18_600
objtool_LBB18_602:
        mov eax, dword[used]
        shl rdx, 6
        mov rcx, qword[rbp - 64]
        mov qword[rbp - 232], rdx
        mov qword[rcx + rdx + 24], rax
        lea rdi, [objtool_L_str_179]
        call add_string
        test eax, eax
        js objtool_LBB18_448
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 232]
        add rax, rcx
        add rax, 24
        mov qword[rbp - 208], rax
        mov eax, dword[symcount]
        mov dword[rbp - 96], eax
        mov al, byte[all]
        mov byte[rbp - 136], al
        mov al, byte[locals]
        mov byte[rbp - 176], al
        mov al, byte[unused]
        mov byte[rbp - 81], al
        mov al, byte[temporary]
        mov byte[rbp - 248], al
        mov al, byte[debug]
        mov byte[rbp - 256], al
        mov rax, qword[required]
        mov qword[rbp - 200], rax
        mov al, byte[keep_files]
        mov byte[rbp - 224], al
        mov al, byte[keep_global]
        mov byte[rbp - 139], al
        mov al, byte[localize_hidden]
        mov byte[rbp - 138], al
        mov al, byte[weaken_all]
        mov byte[rbp - 137], al
        imul rax, qword[rbp - 152], 48
        mov qword[rbp - 56], rax
        push 1
        pop rax
        mov dword[rbp - 80], eax
        mov dword[rbp - 216], eax
objtool_LBB18_604:
        mov eax, dword[rbp - 80]
        cmp eax, dword[rbp - 96]
        jae objtool_LBB18_750
        mov rdi, qword[rbp - 112]
        mov esi, dword[rbp - 80]
        call symbol_name
        mov r13, rax
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB18_448
        mov r12, rax
        mov ecx, dword[rbp - 80]
        mov rax, rcx
        mov qword[rbp - 72], rcx
        imul rcx, rcx, 24
        mov rax, qword[rbp - 112]
        mov qword[rbp - 152], rcx
        mov r15b, byte[rax + rcx + 4]
        cmp r15b, 16
        setb al
        mov ecx, r15d
        and cl, 15
        mov byte[rbp - 120], cl
        and al, byte[rbp - 176]
        or al, byte[rbp - 136]
        mov byte[rbp - 164], 1
        test al, 1
        jne objtool_LBB18_618
        test byte[rbp - 81], 1
        je objtool_LBB18_610
        cmp r15b, 16
        jb objtool_LBB18_618
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 152]
        cmp word[rax + rcx + 6], 0
        jne objtool_LBB18_613
        jmp objtool_LBB18_618
objtool_LBB18_610:
        cmp r15b, 16
        setb al
        and al, byte[rbp - 248]
        cmp al, 1
        jne objtool_LBB18_613
        mov rdi, r12
        lea rsi, [objtool_L_str_206]
        call starts
        test eax, eax
        jne objtool_LBB18_618
        mov rdi, r12
        lea rsi, [objtool_L_str_210]
        call starts
        test eax, eax
        jne objtool_LBB18_618
objtool_LBB18_613:
        test byte[rbp - 256], 1
        je objtool_LBB18_617
        cmp byte[rbp - 120], 4
        je objtool_LBB18_618
        cmp r15b, 15
        ja objtool_LBB18_617
        mov rdi, r12
        lea rsi, [objtool_L_str_211]
        call starts
        test eax, eax
        jne objtool_LBB18_618
objtool_LBB18_617:
        push 11
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne byte[rbp - 164]
objtool_LBB18_618:
        mov rax, qword[rbp - 200]
        mov rcx, qword[rbp - 72]
        mov r15b, byte[rax + rcx]
        test r15b, r15b
        sete byte[rbp - 184]
        push 4
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne r14b
        je objtool_LBB18_620
        test r15b, r15b
        jne objtool_LBB18_448
objtool_LBB18_620:
        cmp byte[rbp - 120], 4
        sete al
        test byte[rbp - 224], al
        jne objtool_LBB18_622
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB18_645
objtool_LBB18_622:
        xor r14d, r14d
objtool_LBB18_623:
        mov rdi, qword[rbp - 112]
        mov esi, dword[rbp - 80]
        call symbol_section
        test eax, eax
        je objtool_LBB18_625
        mov eax, eax
        mov rcx, qword[rbp - 48]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB18_627
objtool_LBB18_625:
        test r14d, r14d
        jne objtool_LBB18_627
        mov rdi, r13
        call reserve_name
        mov r14b, 1
        test eax, eax
        jne objtool_LBB18_629
        jmp objtool_LBB18_448
objtool_LBB18_627:
        test r15b, r15b
        jne objtool_LBB18_448
        xor r14d, r14d
objtool_LBB18_629:
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 152]
        add rax, rcx
        add rax, 4
        mov qword[rbp - 120], rax
        xor r15d, r15d
objtool_LBB18_630:
        cmp qword[rbp - 56], r15
        je objtool_LBB18_637
        test r14b, r14b
        je objtool_LBB18_633
        lea rax, [additions]
        mov rsi, qword[r15 + rax]
        mov rdi, r12
        call same
        test eax, eax
        jne objtool_LBB18_690
objtool_LBB18_633:
        lea rax, [additions]
        cmp dword[r15 + rax + 40], 0
        jne objtool_LBB18_636
        lea rax, [additions]
        mov rsi, qword[r15 + rax + 16]
        mov rdi, r13
        call same
        test eax, eax
        je objtool_LBB18_636
        lea rax, [additions]
        mov ecx, dword[rbp - 80]
        mov dword[r15 + rax + 40], ecx
objtool_LBB18_636:
        add r15, 48
        jmp objtool_LBB18_630
objtool_LBB18_637:
        test r14b, r14b
        je objtool_LBB18_644
        mov rax, qword[rbp - 120]
        movzx eax, byte[rax]
        mov r14d, eax
        shr r14d, 4
        mov rcx, qword[rbp - 112]
        mov rdx, qword[rbp - 152]
        movzx ecx, word[rcx + rdx + 6]
        test cx, cx
        je objtool_LBB18_653
        cmp cx, -14
        je objtool_LBB18_653
        mov ecx, eax
        and ecx, 15
        cmp ecx, 4
        je objtool_LBB18_653
        cmp ecx, 3
        je objtool_LBB18_653
        cmp al, 15
        ja objtool_LBB18_646
        push 8
        pop rdi
        mov rsi, r12
        call find_rule
        xor r15d, r15d
        test rax, rax
        setne r15b
        jmp objtool_LBB18_654
objtool_LBB18_644:
        mov rax, qword[rbp - 192]
        mov rcx, qword[rbp - 72]
        and dword[rax + 4*rcx], 0
        jmp objtool_LBB18_655
objtool_LBB18_645:
        mov al, byte[rbp - 184]
        and al, byte[rbp - 164]
        or r14b, al
        movzx r14d, r14b
        jmp objtool_LBB18_623
objtool_LBB18_646:
        lea eax, [r14 - 1]
        cmp eax, 1
        ja objtool_LBB18_653
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 152]
        mov r13b, byte[rax + rcx + 5]
        push 7
        pop rdi
        mov rsi, r12
        call find_rule
        xor r15d, r15d
        test rax, rax
        jne objtool_LBB18_654
        test byte[rbp - 139], 1
        je objtool_LBB18_650
        push 9
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB18_654
objtool_LBB18_650:
        and r13b, 3
        dec r13b
        cmp r13b, 2
        setb al
        and al, byte[rbp - 138]
        mov ecx, eax
        or cl, byte[rbp - 137]
        test cl, 1
        je objtool_LBB18_652
        xor al, 1
        movzx r15d, al
        add r15d, r15d
        jmp objtool_LBB18_654
objtool_LBB18_652:
        push 10
        pop rdi
        mov rsi, r12
        call find_rule
        push 2
        pop rcx
        mov r15d, ecx
        test rax, rax
        jne objtool_LBB18_654
objtool_LBB18_653:
        mov r15d, r14d
objtool_LBB18_654:
        lea eax, [r15 + 1]
        mov rcx, qword[rbp - 192]
        mov rdx, qword[rbp - 72]
        mov dword[rcx + 4*rdx], eax
        cmp r15d, 1
        adc dword[rbp - 216], 0
objtool_LBB18_655:
        inc dword[rbp - 80]
        jmp objtool_LBB18_604
objtool_LBB18_656:
        mov eax, dword[symcount]
        mov qword[rbp - 96], rax
        lea eax, [4*r12]
        mov qword[rbp - 136], rax
        mov eax, dword[strtab]
        mov qword[rbp - 160], rax
        push 1
        pop rbx
        mov rax, qword[group_of]
        mov qword[rbp - 56], rax
objtool_LBB18_657:
        cmp rbx, r12
        jae objtool_LBB18_754
        mov rax, rbx
        shl rax, 6
        mov rcx, qword[rbp - 104]
        cmp dword[rcx + rax + 4], 17
        jne objtool_LBB18_689
        test r13b, r13b
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 104]
        mov edx, dword[rbp - 128]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 104]
        mov esi, dword[rcx + rax + 44]
        test rsi, rsi
        je objtool_LBB18_38
        cmp esi, dword[rbp - 96]
        jae objtool_LBB18_38
        mov rcx, qword[rbp - 104]
        mov rcx, qword[rcx + rax + 32]
        mov qword[rbp - 64], rcx
        cmp rcx, 8
        jb objtool_LBB18_38
        mov rcx, qword[rbp - 64]
        cmp rcx, qword[rbp - 136]
        ja objtool_LBB18_38
        mov rcx, qword[rbp - 64]
        and ecx, 3
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 104]
        cmp qword[rcx + rax + 56], 4
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 104]
        cmp qword[rcx + rax + 48], 4
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 104]
        test byte[rcx + rax + 24], 3
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 104]
        cmp qword[rcx + rax + 8], 0
        jne objtool_LBB18_38
        mov rax, qword[rbp - 72]
        mov rax, qword[rax + 8*rbx]
        mov qword[rbp - 120], rax
        cmp dword[rax], 1
        ja objtool_LBB18_38
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 48]
        mov r15, qword[rax + 8*rcx]
        imul r14, rsi, 24
        mov rdi, r15
        call symbol_section
        mov dl, byte[r15 + r14 + 4]
        and dl, 15
        cmp dl, 4
        je objtool_LBB18_38
        mov ecx, eax
        cmp eax, r12d
        jae objtool_LBB18_675
        cmp rbx, rcx
        je objtool_LBB18_675
        mov rsi, rcx
        shl rsi, 6
        mov rdi, qword[rbp - 104]
        cmp dword[rdi + rsi + 4], 17
        je objtool_LBB18_38
objtool_LBB18_675:
        add r15, r14
        mov rsi, qword[rbp - 72]
        mov rdi, qword[rbp - 160]
        mov rsi, qword[rsi + 8*rdi]
        mov edi, dword[r15]
        cmp byte[rsi + rdi], 0
        jne objtool_LBB18_680
        cmp dl, 3
        jne objtool_LBB18_38
        test eax, eax
        je objtool_LBB18_38
        cmp eax, r12d
        jae objtool_LBB18_38
        mov rax, qword[rbp - 80]
        mov rax, qword[rax + 8*rcx]
        cmp byte[rax], 0
        je objtool_LBB18_38
objtool_LBB18_680:
        push 4
        pop rax
objtool_LBB18_681:
        mov eax, eax
        cmp qword[rbp - 64], rax
        jbe objtool_LBB18_689
        mov rcx, qword[rbp - 120]
        mov ecx, dword[rcx + rax]
        cmp ecx, r12d
        jae objtool_LBB18_38
        cmp rbx, rcx
        jae objtool_LBB18_38
        mov rdx, qword[rbp - 56]
        cmp dword[rdx + 4*rcx], 0
        jne objtool_LBB18_38
        mov rdx, rcx
        shl rdx, 6
        mov rsi, qword[rbp - 104]
        mov edx, dword[rsi + rdx + 4]
        cmp edx, 18
        ja objtool_LBB18_687
        mov esi, 393228
        bt esi, edx
        jb objtool_LBB18_38
objtool_LBB18_687:
        cmp edx, 1879002115
        je objtool_LBB18_38
        mov rdx, qword[rbp - 56]
        mov dword[rdx + 4*rcx], ebx
        add eax, 4
        jmp objtool_LBB18_681
objtool_LBB18_689:
        inc rbx
        jmp objtool_LBB18_657
objtool_LBB18_690:
        lea rax, [objtool_L_str_212]
objtool_LBB18_691:
        mov qword[add_error], rax
        jmp objtool_LBB18_448
objtool_LBB18_692:
        mov byte[rbx + 2], r13b
        push 3
        pop rcx
objtool_LBB18_693:
        mov byte[rbx + rcx], al
objtool_LBB18_694:
        mov ebx, dword[original_count]
        cmp qword[rbp - 56], rbx
        jae objtool_LBB18_732
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 56]
        mov ebx, dword[rax + 4*rcx]
        test ebx, ebx
        je objtool_LBB18_729
        mov rdi, qword[source_bytes]
        mov r14d, dword[coff_header]
        lea rax, [rdi + r14]
        imul ecx, dword[rbp - 56], 40
        mov edx, 4294967256
        add ecx, edx
        and ecx, -8
        cmp word[rcx + rax + 34], 0
        jne objtool_LBB18_731
        lea rdx, [rax + rcx]
        mov r15d, dword[rcx + rax + 36]
        mov esi, dword[input_size]
        mov qword[rbp - 80], rdx
        mov ecx, dword[rbp - 72]
        lea r8, [rbp - 240]
        lea r9, [rbp - 320]
        call relocation_table
        test eax, eax
        je objtool_LBB18_731
        add r14, qword[result_bytes]
        imul ebx, ebx, 40
        add ebx, -40
        add rbx, r14
        mov rdi, rbx
        mov rsi, qword[rbp - 80]
        push 40
        pop rdx
        call memcpy
        xor eax, eax
objtool_LBB18_699:
        cmp rax, 16
        je objtool_LBB18_701
        mov byte[rbx + rax + 20], 0
        inc rax
        jmp objtool_LBB18_699
objtool_LBB18_701:
        mov rax, r15
        test al, al
        js objtool_LBB18_708
        mov rax, qword[sections]
        mov r14, qword[rbp - 56]
        shl r14, 6
        mov rdi, qword[rax + r14 + 32]
        test rdi, rdi
        je objtool_LBB18_708
        mov eax, dword[rbp - 72]
        mov rcx, qword[rbp - 80]
        cmp dword[rcx + 20], eax
        jb objtool_LBB18_731
        call byte_size
        mov r12d, eax
        mov edi, eax
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB18_731
        mov dword[rbx + 16], r12d
        test r12d, r12d
        je objtool_LBB18_707
        mov dword[rbx + 20], eax
objtool_LBB18_707:
        mov edi, eax
        add rdi, qword[result_bytes]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 56]
        mov rsi, qword[rax + 8*rcx]
        mov rax, qword[sections]
        mov edx, dword[rax + r14 + 32]
        call copy_bytes
objtool_LBB18_708:
        cmp byte[all], 0
        jne objtool_LBB18_728
        mov eax, dword[rbp - 320]
        mov qword[rbp - 96], rax
        test eax, eax
        je objtool_LBB18_728
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB18_822
        mov rax, r15
        test al, al
        js objtool_LBB18_731
        shr r15d, 24
        and r15d, 1
        mov r13, r15
        mov rax, qword[rbp - 96]
        lea r14d, [rax + r15]
        imul rdi, r14, 10
        push 2
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB18_731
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
        mov rax, qword[rbp - 80]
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
objtool_LBB18_714:
        cmp rdx, rsi
        je objtool_LBB18_729
        mov edi, esi
        and edi, -2
        movzx r9d, word[r15 + rdi + 8]
        test r9d, r9d
        je objtool_LBB18_727
        mov r8d, dword[r15 + rdi + 4]
        push 8
        pop r10
        cmp r9d, 1
        je objtool_LBB18_723
        cmp r9d, 10
        je objtool_LBB18_721
        cmp r9d, 15
        jne objtool_LBB18_722
        test rsi, rsi
        je objtool_LBB18_731
        cmp word[r15 + rdi - 2], 14
        je objtool_LBB18_727
        jmp objtool_LBB18_731
objtool_LBB18_721:
        push 2
        pop r10
        jmp objtool_LBB18_723
objtool_LBB18_722:
        xor r10d, r10d
        cmp r9w, 12
        setne r10b
        lea r10, [r10 + 2*r10]
        inc r10
objtool_LBB18_723:
        cmp r8d, dword[rbp - 64]
        jae objtool_LBB18_731
        cmp r9w, 16
        ja objtool_LBB18_731
        mov edi, dword[r15 + rdi]
        add r10, rdi
        cmp r10, qword[rax]
        ja objtool_LBB18_731
        mov byte[rcx + r8], 1
objtool_LBB18_727:
        add rsi, 10
        jmp objtool_LBB18_714
objtool_LBB18_728:
        mov rcx, r15
        mov byte[rbx + 36], cl
        mov byte[rbx + 37], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rbx + 38], al
        shr ecx, 24
        and cl, -2
        mov byte[rbx + 39], cl
objtool_LBB18_729:
        inc qword[rbp - 56]
        jmp objtool_LBB18_694
objtool_LBB18_730:
        mov rax, qword[rbp - 120]
        dec eax
        mov rcx, qword[rbp - 104]
        cmp byte[rcx + rax], 0
        je objtool_LBB18_576
objtool_LBB18_731:
        lea r14, [objtool_L_str_170]
        jmp objtool_LBB18_449
objtool_LBB18_732:
        xor ecx, ecx
        mov rax, qword[rbp - 48]
        cmp rax, 20
        setne cl
        shl ecx, 16
        add ecx, -2
        mov dword[rbp - 160], ecx
        lea ecx, [rax - 1]
        mov qword[rbp - 56], rcx
        add eax, -2
        mov qword[rbp - 80], rax
        mov al, byte[all]
        mov byte[rbp - 224], al
        xor eax, eax
        mov rcx, qword[required]
        mov qword[rbp - 192], rcx
objtool_LBB18_733:
        cmp dword[rbp - 64], eax
        jbe objtool_LBB18_780
        mov ecx, eax
        mov rdx, qword[rbp - 48]
        imul ecx, edx
        add rcx, qword[rbp - 152]
        cmp rdx, 20
        jne objtool_LBB18_736
        mov esi, dword[rcx + 12]
        jmp objtool_LBB18_737
objtool_LBB18_736:
        movzx esi, word[rcx + 12]
objtool_LBB18_737:
        mov rdx, qword[rbp - 56]
        movzx edx, byte[rcx + rdx]
        mov rdi, qword[rbp - 64]
        sub edi, eax
        cmp edi, edx
        jbe objtool_LBB18_731
        cmp esi, ebx
        jb objtool_LBB18_740
        cmp esi, dword[rbp - 160]
        jb objtool_LBB18_731
objtool_LBB18_740:
        mov rdi, qword[rbp - 80]
        cmp byte[rcx + rdi], 105
        jne objtool_LBB18_749
        test esi, esi
        jne objtool_LBB18_749
        cmp dword[rcx + 8], 0
        jne objtool_LBB18_749
        cmp edx, 1
        jne objtool_LBB18_731
        mov rsi, qword[rbp - 48]
        mov esi, dword[rcx + rsi]
        cmp esi, dword[rbp - 64]
        jae objtool_LBB18_731
        cmp esi, eax
        je objtool_LBB18_731
        mov rdi, qword[rbp - 48]
        mov ecx, dword[rcx + rdi + 4]
        add ecx, -5
        cmp ecx, -4
        jb objtool_LBB18_731
        test byte[rbp - 224], 1
        jne objtool_LBB18_749
        mov rcx, qword[rbp - 192]
        mov byte[rcx + rsi], 1
objtool_LBB18_749:
        add eax, edx
        inc eax
        jmp objtool_LBB18_733
objtool_LBB18_750:
        xor eax, eax
objtool_LBB18_751:
        cmp qword[rbp - 56], rax
        je objtool_LBB18_760
        lea rcx, [additions]
        cmp dword[rax + rcx + 40], 0
        je objtool_LBB18_779
        lea rcx, [additions]
        cmp dword[rax + rcx + 32], 16
        adc dword[rbp - 216], 0
        add rax, 48
        jmp objtool_LBB18_751
objtool_LBB18_754:
        mov rax, qword[rbp - 104]
        add rax, 68
        push 1
        pop rcx
objtool_LBB18_755:
        cmp rcx, r12
        jae objtool_LBB18_824
        mov rdx, qword[rbp - 56]
        mov edx, dword[rdx + 4*rcx]
        test edx, edx
        setne sil
        test byte[rax + 5], 2
        sete dil
        cmp dil, sil
        je objtool_LBB18_38
        cmp dword[rax], 4
        jne objtool_LBB18_759
        mov esi, dword[rax + 40]
        mov rdi, qword[rbp - 56]
        cmp edx, dword[rdi + 4*rsi]
        jne objtool_LBB18_38
objtool_LBB18_759:
        inc rcx
        add rax, 64
        jmp objtool_LBB18_755
objtool_LBB18_760:
        xor eax, eax
        mov qword[rbp - 80], rax
        push 1
        pop rax
        mov r15d, eax
        mov r12d, dword[rbp - 216]
        mov r13d, eax
objtool_LBB18_761:
        cmp r15d, dword[rbp - 96]
        ja objtool_LBB18_849
        xor r14d, r14d
objtool_LBB18_763:
        cmp qword[rbp - 56], r14
        je objtool_LBB18_768
        lea rax, [additions]
        cmp dword[r14 + rax + 40], r15d
        jne objtool_LBB18_767
        lea rax, [additions]
        mov rdi, qword[r14 + rax]
        call add_string
        test eax, eax
        js objtool_LBB18_448
        lea r10, [additions]
        mov esi, dword[r14 + r10 + 32]
        cmp esi, 16
        mov ecx, r12d
        sbb ecx, -1
        cmp esi, 16
        mov edx, r13d
        adc edx, 0
        cmp esi, 16
        mov edi, dword[r14 + r10 + 36]
        cmovae r13d, r12d
        cmp edi, 65280
        mov r8d, 65535
        cmovae edi, r8d
        mov r8, qword[rbp - 80]
        push 1
        pop r9
        cmovae r8d, r9d
        mov qword[rbp - 80], r8
        mov dword[r14 + r10 + 44], r13d
        imul r8, r13, 24
        mov r9, qword[rbp - 208]
        sub eax, dword[r9]
        mov r9, qword[r14 + r10 + 24]
        mov dword[rbx + r8], eax
        mov byte[rbx + r8 + 4], sil
        test edi, edi
        mov eax, 65521
        cmove edi, eax
        mov byte[rbx + r8 + 5], 0
        mov word[rbx + r8 + 6], di
        mov qword[rbx + r8 + 8], r9
        and qword[rbx + r8 + 16], 0
        mov r12d, ecx
        mov r13d, edx
objtool_LBB18_767:
        add r14, 48
        jmp objtool_LBB18_763
objtool_LBB18_768:
        cmp r15d, dword[rbp - 96]
        je objtool_LBB18_778
        mov ecx, r15d
        mov rax, qword[rbp - 192]
        mov qword[rbp - 72], rcx
        mov eax, dword[rax + 4*rcx]
        mov dword[rbp - 120], eax
        test eax, eax
        je objtool_LBB18_778
        imul rax, qword[rbp - 72], 24
        mov rdi, qword[rbp - 112]
        mov r14b, byte[rdi + rax + 4]
        mov cl, byte[rdi + rax + 5]
        mov byte[rbp - 136], cl
        movzx ecx, word[rdi + rax + 6]
        mov dword[rbp - 152], ecx
        movups xmm0, dqword[rdi + rax + 8]
        movaps dqword[rbp - 320], xmm0
        mov esi, r15d
        call symbol_section
        test eax, eax
        je objtool_LBB18_772
        mov eax, eax
        mov rcx, qword[rbp - 48]
        mov ecx, dword[rcx + 4*rax]
        cmp ecx, 65280
        mov eax, 65535
        cmovae ecx, eax
        mov dword[rbp - 152], ecx
        mov rax, qword[rbp - 80]
        push 1
        pop rcx
        cmovae eax, ecx
        mov qword[rbp - 80], rax
objtool_LBB18_772:
        mov rdi, qword[rbp - 112]
        mov esi, r15d
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB18_448
        cmp byte[rax], 0
        je objtool_LBB18_775
        mov rdi, rax
        call add_string
        jmp objtool_LBB18_776
objtool_LBB18_775:
        mov rax, qword[rbp - 208]
        mov eax, dword[rax]
objtool_LBB18_776:
        test eax, eax
        js objtool_LBB18_448
        mov edi, dword[rbp - 120]
        dec edi
        and r14b, 15
        mov ecx, edi
        shl cl, 4
        mov rdx, qword[rbp - 208]
        sub eax, dword[rdx]
        or cl, r14b
        xor edx, edx
        xor esi, esi
        test edi, edi
        sete dl
        mov edi, r13d
        cmovne edi, r12d
        setne sil
        add r12d, esi
        add edx, r13d
        imul rsi, rdi, 24
        mov dword[rbx + rsi], eax
        mov byte[rbx + rsi + 4], cl
        mov al, byte[rbp - 136]
        mov byte[rbx + rsi + 5], al
        mov eax, dword[rbp - 152]
        mov word[rbx + rsi + 6], ax
        movaps xmm0, dqword[rbp - 320]
        movups dqword[rbx + rsi + 8], xmm0
        mov rax, qword[rbp - 192]
        mov rcx, qword[rbp - 72]
        mov dword[rax + 4*rcx], edi
        mov r13d, edx
objtool_LBB18_778:
        inc r15d
        jmp objtool_LBB18_761
objtool_LBB18_779:
        lea rax, [objtool_L_str_213]
        jmp objtool_LBB18_691
objtool_LBB18_780:
        mov al, byte[debug]
        mov byte[rbp - 208], al
        mov al, byte[unused]
        mov cl, byte[locals]
        mov byte[rbp - 139], al
        or cl, al
        mov byte[rbp - 138], cl
        mov al, byte[temporary]
        mov byte[rbp - 137], al
        mov al, byte[keep_files]
        mov byte[rbp - 81], al
        mov rax, qword[coff_index]
        mov qword[rbp - 248], rax
        xor eax, eax
        mov qword[rbp - 72], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 256], rax
        xor eax, eax
        mov qword[rbp - 184], rax
objtool_LBB18_781:
        mov rax, qword[rbp - 72]
        cmp eax, dword[rbp - 64]
        jae objtool_LBB18_846
        mov r13, qword[rbp - 72]
        mov rax, qword[rbp - 48]
        imul r13d, eax
        add r13, qword[rbp - 152]
        cmp rax, 20
        jne objtool_LBB18_784
        mov eax, dword[r13 + 12]
        jmp objtool_LBB18_785
objtool_LBB18_784:
        movzx eax, word[r13 + 12]
objtool_LBB18_785:
        mov dword[rbp - 96], eax
        mov rax, qword[rbp - 80]
        movzx eax, byte[r13 + rax]
        mov dword[rbp - 136], eax
        mov rax, qword[rbp - 56]
        movzx eax, byte[r13 + rax]
        mov qword[rbp - 176], rax
        mov rdi, r13
        mov rsi, qword[rbp - 104]
        mov rdx, qword[rbp - 120]
        lea rcx, [rbp - 320]
        call coff_symbol
        mov qword[rbp - 200], rax
        test rax, rax
        je objtool_LBB18_731
        mov rdi, qword[rbp - 200]
        call output_name
        test rax, rax
        je objtool_LBB18_731
        mov r12, rax
        mov al, 1
        mov dword[rbp - 164], eax
        test byte[rbp - 224], 1
        jne objtool_LBB18_799
        test byte[rbp - 208], 1
        je objtool_LBB18_791
        cmp dword[rbp - 136], 103
        je objtool_LBB18_799
        mov eax, dword[rbp - 96]
        cmp eax, dword[rbp - 160]
        je objtool_LBB18_799
objtool_LBB18_791:
        cmp dword[rbp - 136], 2
        je objtool_LBB18_796
        cmp dword[rbp - 136], 105
        je objtool_LBB18_796
        test byte[rbp - 138], 1
        jne objtool_LBB18_799
        test byte[rbp - 137], 1
        je objtool_LBB18_796
        mov rdi, r12
        lea rsi, [objtool_L_str_206]
        call starts
        test eax, eax
        jne objtool_LBB18_799
objtool_LBB18_796:
        cmp dword[rbp - 96], 0
        sete al
        and al, byte[rbp - 139]
        cmp al, 1
        jne objtool_LBB18_798
        cmp dword[r13 + 8], 0
        sete al
        mov dword[rbp - 164], eax
        jmp objtool_LBB18_799
objtool_LBB18_798:
        mov dword[rbp - 164], 0
objtool_LBB18_799:
        mov ecx, dword[rbp - 72]
        mov rax, qword[rbp - 192]
        mov qword[rbp - 216], rcx
        mov r14b, byte[rax + rcx]
        test r14b, r14b
        sete byte[rbp - 232]
        push 4
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne r15b
        je objtool_LBB18_801
        test r14b, r14b
        jne objtool_LBB18_731
objtool_LBB18_801:
        cmp dword[rbp - 136], 103
        sete al
        test byte[rbp - 81], al
        jne objtool_LBB18_803
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB18_821
objtool_LBB18_803:
        xor eax, eax
objtool_LBB18_804:
        cmp dword[rbp - 96], 0
        je objtool_LBB18_807
        cmp dword[rbp - 96], ebx
        jae objtool_LBB18_807
        mov ecx, dword[rbp - 96]
        mov rdx, qword[rbp - 248]
        cmp dword[rdx + 4*rcx], 0
        je objtool_LBB18_819
objtool_LBB18_807:
        test eax, eax
        jne objtool_LBB18_819
        mov rdi, qword[rbp - 200]
        call reserve_name
        test eax, eax
        je objtool_LBB18_731
        cmp dword[rbp - 176], 0
        je objtool_LBB18_818
        cmp byte[rbp - 136], 103
        je objtool_LBB18_818
        cmp dword[rbp - 96], ebx
        jae objtool_LBB18_815
        cmp dword[rbp - 96], 0
        je objtool_LBB18_815
        cmp byte[rbp - 136], 3
        jne objtool_LBB18_815
        cmp byte[rbp - 176], 1
        je objtool_LBB18_818
objtool_LBB18_815:
        cmp dword[rbp - 96], 0
        jne objtool_LBB18_731
        cmp byte[rbp - 136], 105
        jne objtool_LBB18_731
        cmp dword[r13 + 8], 0
        jne objtool_LBB18_731
objtool_LBB18_818:
        mov rax, qword[rbp - 184]
        mov rcx, qword[rbp - 256]
        mov rdx, qword[rbp - 216]
        mov dword[rcx + 4*rdx], eax
        mov rcx, qword[rbp - 176]
        add eax, ecx
        inc eax
        mov qword[rbp - 184], rax
        jmp objtool_LBB18_820
objtool_LBB18_819:
        test r14b, r14b
        jne objtool_LBB18_731
objtool_LBB18_820:
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 176]
        add eax, ecx
        inc eax
        mov qword[rbp - 72], rax
        jmp objtool_LBB18_781
objtool_LBB18_821:
        mov al, byte[rbp - 232]
        and al, byte[rbp - 164]
        or r15b, al
        movzx eax, r15b
        jmp objtool_LBB18_804
objtool_LBB18_822:
        lea rax, [objtool_L_str_205]
objtool_LBB18_823:
        mov qword[transform_error], rax
        jmp objtool_LBB18_731
objtool_LBB18_824:
        push 1
        pop rax
        mov qword[rbp - 56], rax
objtool_LBB18_825:
        cmp qword[rbp - 56], r12
        jae objtool_LBB18_220
        mov rax, qword[rbp - 56]
        shl rax, 6
        mov rcx, qword[rbp - 104]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 4
        je objtool_LBB18_834
        cmp ecx, 1879002115
        jne objtool_LBB18_844
        test r13b, r13b
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 104]
        mov edx, dword[rbp - 128]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 56]
        mov r15, qword[rcx + 8*rdx]
        mov qword[rbp - 240], r15
        mov rcx, qword[rbp - 104]
        add r15, qword[rcx + rax + 32]
objtool_LBB18_831:
        cmp qword[rbp - 240], r15
        jae objtool_LBB18_844
        lea rdi, [rbp - 240]
        mov rsi, r15
        call addrsig_next
        test eax, eax
        je objtool_LBB18_38
        cmp eax, dword[rbp - 96]
        jb objtool_LBB18_831
        jmp objtool_LBB18_38
objtool_LBB18_834:
        test r13b, r13b
        jne objtool_LBB18_38
        mov rcx, qword[rbp - 104]
        mov edx, dword[rbp - 128]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB18_38
        mov rdx, qword[rbp - 104]
        mov ecx, dword[rdx + rax + 44]
        shl rcx, 6
        mov edx, dword[rdx + rcx + 4]
        cmp edx, 16
        ja objtool_LBB18_845
        mov esi, 114946
        bt esi, edx
        jae objtool_LBB18_845
objtool_LBB18_838:
        mov rdx, qword[rbp - 104]
        mov rcx, qword[rdx + rcx + 32]
        mov qword[rbp - 120], rcx
        mov rcx, qword[rbp - 72]
        mov rsi, qword[rbp - 56]
        mov rcx, qword[rcx + 8*rsi]
        mov qword[rbp - 48], rcx
        mov rax, qword[rdx + rax + 32]
        xor r15d, r15d
        xor edx, edx
        push 24
        pop rcx
        div rcx
        mov qword[rbp - 64], rax
objtool_LBB18_839:
        mov r15d, r15d
        cmp qword[rbp - 64], r15
        jbe objtool_LBB18_844
        imul r14, r15, 24
        mov rax, qword[rbp - 48]
        mov rbx, qword[rax + r14 + 8]
        mov edi, ebx
        call reloc_width
        shr rbx, 32
        cmp rbx, qword[rbp - 96]
        jae objtool_LBB18_38
        mov rcx, qword[rbp - 120]
        mov rdx, qword[rbp - 48]
        sub rcx, qword[rdx + r14]
        jb objtool_LBB18_38
        inc r15d
        cmp eax, 67108864
        ja objtool_LBB18_839
        mov eax, eax
        cmp rcx, rax
        jae objtool_LBB18_839
        jmp objtool_LBB18_38
objtool_LBB18_844:
        inc qword[rbp - 56]
        jmp objtool_LBB18_825
objtool_LBB18_845:
        cmp edx, 1879048193
        je objtool_LBB18_838
        jmp objtool_LBB18_38
objtool_LBB18_846:
        cmp dword[stride], 0
        je objtool_LBB18_952
        cmp dword[rbp - 184], 0
        je objtool_LBB18_952
        lea rax, [objtool_L_str_207]
        jmp objtool_LBB18_823
objtool_LBB18_849:
        mov eax, dword[used]
        mov rcx, qword[rbp - 208]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 232]
        mov qword[rcx + rdx + 32], rax
        imul eax, r12d, 24
        mov rdx, qword[rbp - 128]
        shl rdx, 6
        mov qword[rcx + rdx + 32], rax
        mov eax, dword[rbp - 216]
        mov dword[rcx + rdx + 44], eax
        cmp dword[rbp - 80], 0
        je objtool_LBB18_853
        mov eax, dword[shndx]
        test rax, rax
        je objtool_LBB18_448
        mov rcx, qword[rbp - 160]
        cmp ecx, dword[sec_count]
        jae objtool_LBB18_448
        mov rcx, qword[rbp - 160]
        mov rdi, qword[rbp - 48]
        mov dword[rdi + 4*rax], ecx
        mov eax, ecx
        inc ecx
        shl rax, 6
        mov edx, r12d
        shl rdx, 2
        mov rsi, qword[rbp - 104]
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
        mov qword[rbp - 160], rax
objtool_LBB18_853:
        cmp dword[stride], 0
        je objtool_LBB18_858
        cmp dword[input_format], 1
        je objtool_LBB18_858
        mov rax, qword[new_index]
        mov rcx, qword[rbp - 104]
        mov ecx, dword[rax + 4*rcx]
        mov rdx, qword[new_sections]
        mov qword[rbp - 72], rdx
        test rcx, rcx
        je objtool_LBB18_859
        shl rcx, 6
        mov rdx, qword[rbp - 72]
        cmp qword[rdx + rcx + 32], 25
        jb objtool_LBB18_859
        lea rax, [objtool_L_str_207]
objtool_LBB18_596:
        mov qword[transform_error], rax
        jmp objtool_LBB18_448
objtool_LBB18_858:
        mov rax, qword[new_sections]
        mov qword[rbp - 72], rax
        mov rax, qword[new_index]
objtool_LBB18_859:
        mov ecx, dword[shstrings]
        mov ebx, dword[rax + 4*rcx]
        cmp ecx, dword[strtab]
        jne objtool_LBB18_861
        mov rcx, qword[rbp - 104]
        cmp dword[rax + 4*rcx], 0
        jne objtool_LBB18_862
objtool_LBB18_861:
        mov eax, dword[used]
        mov rcx, rbx
        shl rcx, 6
        mov rdx, qword[rbp - 72]
        mov qword[rdx + rcx + 24], rax
        lea rdi, [objtool_L_str_179]
        call add_string
        test eax, eax
        js objtool_LBB18_448
objtool_LBB18_862:
        shl rbx, 6
        mov rax, qword[rbp - 72]
        mov qword[rbp - 104], rbx
        add rax, rbx
        add rax, 24
        mov qword[rbp - 56], rax
        push 1
        pop r15
        mov eax, dword[sec_count]
        mov dword[rbp - 64], eax
objtool_LBB18_863:
        mov eax, dword[rbp - 64]
        cmp r15, rax
        jae objtool_LBB18_885
        mov rax, qword[new_index]
        mov eax, dword[rax + 4*r15]
        mov qword[rbp - 48], rax
        test rax, rax
        je objtool_LBB18_878
        mov rbx, qword[sections]
        mov rax, r15
        shl rax, 6
        cmp dword[rbx + rax + 4], 4
        mov r12d, r15d
        jne objtool_LBB18_867
        mov r12d, dword[rbx + rax + 44]
objtool_LBB18_867:
        mov edi, r12d
        call prefix_for
        mov r14, rax
        mov r12d, r12d
        cmp r15, r12
        jne objtool_LBB18_869
objtool_LBB18_868:
        mov rbx, qword[names]
        mov rsi, qword[rbx + 8*r15]
        mov rdi, r14
        call add_prefixed
        mov dword[rbp - 80], eax
        jmp objtool_LBB18_874
objtool_LBB18_869:
        test r14, r14
        je objtool_LBB18_871
        cmp byte[r14], 0
        jne objtool_LBB18_872
objtool_LBB18_871:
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
        je objtool_LBB18_868
objtool_LBB18_872:
        push 5
        pop rdi
        push 1
        pop rsi
        call reserve
        mov dword[rbp - 80], eax
        test eax, eax
        js objtool_LBB18_448
        mov eax, dword[sec_count]
        mov dword[rbp - 64], eax
        mov edi, dword[rbp - 80]
        add rdi, qword[result_bytes]
        lea rsi, [objtool_L_str_209]
        push 5
        pop rdx
        call memcpy
        mov rbx, qword[names]
        mov rsi, qword[rbx + 8*r12]
        mov rdi, r14
        call add_prefixed
objtool_LBB18_874:
        test eax, eax
        js objtool_LBB18_448
        mov eax, dword[original_count]
        cmp r15, rax
        jae objtool_LBB18_879
        mov rax, qword[new_sections]
        mov qword[rbp - 112], rax
objtool_LBB18_877:
        mov rax, qword[rbp - 56]
        mov ecx, dword[rbp - 80]
        sub ecx, dword[rax]
        mov rax, qword[rbp - 48]
        shl rax, 6
        mov rdx, qword[rbp - 112]
        mov dword[rdx + rax], ecx
objtool_LBB18_878:
        inc r15
        jmp objtool_LBB18_863
objtool_LBB18_879:
        mov eax, dword[shndx]
        cmp r15, rax
        je objtool_LBB18_882
        mov rcx, qword[new_index]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB18_882
        mov rdi, qword[rbx + 8*r15]
        mov rsi, qword[rbx + 8*rax]
        call same
        test eax, eax
        jne objtool_LBB18_448
objtool_LBB18_882:
        mov r14, qword[result_bytes]
        mov rax, qword[new_sections]
        mov qword[rbp - 112], rax
        lea r12, [rax + 64]
        xor r13d, r13d
objtool_LBB18_883:
        inc r13
        cmp r13, qword[rbp - 48]
        jae objtool_LBB18_877
        mov rdi, qword[rbx + 8*r15]
        mov rax, qword[rbp - 56]
        mov rax, qword[rax]
        add rax, r14
        mov esi, dword[r12]
        add r12, 64
        add rsi, rax
        call same
        test eax, eax
        je objtool_LBB18_883
        jmp objtool_LBB18_448
objtool_LBB18_885:
        mov eax, dword[used]
        mov rcx, qword[rbp - 56]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 104]
        mov qword[rcx + rdx + 32], rax
        push 1
        pop rax
        mov qword[rbp - 56], rax
objtool_LBB18_886:
        mov eax, dword[rbp - 64]
        cmp qword[rbp - 56], rax
        jae objtool_LBB18_946
        mov rax, qword[new_index]
        mov rcx, qword[rbp - 56]
        mov r14d, dword[rax + 4*rcx]
        test r14, r14
        je objtool_LBB18_898
        mov eax, dword[strtab]
        cmp qword[rbp - 56], rax
        je objtool_LBB18_898
        mov eax, dword[shstrings]
        cmp qword[rbp - 56], rax
        je objtool_LBB18_898
        mov r15, qword[new_sections]
        shl r14, 6
        mov eax, dword[r15 + r14 + 4]
        cmp eax, 8
        je objtool_LBB18_893
        mov edi, 0
        cmp eax, 1879002115
        je objtool_LBB18_894
        mov rdi, qword[r15 + r14 + 32]
        jmp objtool_LBB18_894
objtool_LBB18_893:
        xor edi, edi
objtool_LBB18_894:
        mov rsi, qword[r15 + r14 + 48]
        call reserve
        test eax, eax
        js objtool_LBB18_448
        mov ebx, eax
        mov eax, eax
        mov qword[r15 + r14 + 24], rax
        add rax, qword[result_bytes]
        mov qword[rbp - 48], rax
        mov eax, dword[symtab]
        cmp qword[rbp - 56], rax
        jne objtool_LBB18_899
        mov rsi, qword[new_symbols]
objtool_LBB18_897:
        mov rdx, qword[r15 + r14 + 32]
        mov rdi, qword[rbp - 48]
        call memcpy
objtool_LBB18_898:
        inc qword[rbp - 56]
        mov eax, dword[sec_count]
        mov dword[rbp - 64], eax
        jmp objtool_LBB18_886
objtool_LBB18_899:
        mov ecx, dword[shndx]
        cmp qword[rbp - 56], rcx
        jne objtool_LBB18_903
        mov rcx, qword[r15 + r14 + 32]
        xor edx, edx
objtool_LBB18_901:
        cmp rcx, rdx
        je objtool_LBB18_909
        mov rsi, qword[rbp - 48]
        mov byte[rsi + rdx], 0
        inc rdx
        jmp objtool_LBB18_901
objtool_LBB18_903:
        lea rax, [r15 + r14]
        add rax, 4
        mov eax, dword[rax]
        cmp eax, 1879002115
        je objtool_LBB18_920
        cmp eax, 17
        je objtool_LBB18_927
        cmp eax, 4
        jne objtool_LBB18_933
        mov rax, qword[payload]
        mov rcx, qword[rbp - 56]
        mov rbx, qword[rax + 8*rcx]
        add r14, r15
        add r14, 32
        xor r15d, r15d
        mov r13, qword[sym_index]
        xor eax, eax
objtool_LBB18_907:
        mov r12d, eax
        mov rax, qword[r14]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r12
        jbe objtool_LBB18_898
        imul rax, r12, 24
        movups xmm0, dqword[rbx + rax]
        movaps dqword[rbp - 320], xmm0
        mov rax, qword[rbx + rax + 16]
        mov qword[rbp - 304], rax
        mov rax, qword[rbp - 312]
        shr rax, 32
        mov eax, dword[r13 + 4*rax]
        mov dword[rbp - 308], eax
        mov edi, r15d
        add rdi, qword[rbp - 48]
        lea rsi, [rbp - 320]
        push 24
        pop rdx
        call memcpy
        lea eax, [r12 + 1]
        add r15d, 24
        jmp objtool_LBB18_907
objtool_LBB18_909:
        mov rcx, qword[payload]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 64], rax
        mov r14d, dword[symcount]
        mov rbx, qword[sym_index]
        mov r12, qword[new_symbols]
        mov rax, qword[new_index]
        mov qword[rbp - 80], rax
        push 1
        pop r15
objtool_LBB18_910:
        cmp r15, r14
        jae objtool_LBB18_915
        mov r13d, dword[rbx + 4*r15]
        test r13, r13
        je objtool_LBB18_914
        imul rax, r13, 24
        cmp word[r12 + rax + 6], -1
        jne objtool_LBB18_914
        shl r13d, 2
        mov rdi, qword[rbp - 64]
        mov esi, r15d
        call symbol_section
        mov eax, eax
        mov rcx, qword[rbp - 80]
        mov eax, dword[rcx + 4*rax]
        mov rcx, qword[rbp - 48]
        mov dword[rcx + r13], eax
objtool_LBB18_914:
        inc r15
        jmp objtool_LBB18_910
objtool_LBB18_915:
        mov eax, dword[add_count]
        imul rax, rax, 48
        xor ecx, ecx
objtool_LBB18_916:
        cmp rax, rcx
        je objtool_LBB18_898
        lea rdx, [additions]
        mov edx, dword[rcx + rdx + 36]
        cmp edx, 65280
        jb objtool_LBB18_919
        lea rsi, [additions]
        mov esi, dword[rcx + rsi + 44]
        shl esi, 2
        mov rdi, qword[rbp - 48]
        mov dword[rdi + rsi], edx
objtool_LBB18_919:
        add rcx, 48
        jmp objtool_LBB18_916
objtool_LBB18_920:
        mov rax, qword[payload]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 320], rax
        add r14, r15
        add r14, 32
        mov r13, qword[r14]
        add r13, rax
objtool_LBB18_921:
        cmp rax, r13
        jae objtool_LBB18_945
        mov r15, qword[sym_index]
        lea rdi, [rbp - 320]
        mov rsi, r13
        call addrsig_next
        mov eax, eax
        mov r15d, dword[r15 + 4*rax]
objtool_LBB18_923:
        test r15d, r15d
        je objtool_LBB18_926
        push 1
        pop rdi
        mov rsi, rdi
        call reserve
        test eax, eax
        js objtool_LBB18_448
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
        jmp objtool_LBB18_923
objtool_LBB18_926:
        mov rax, qword[rbp - 320]
        jmp objtool_LBB18_921
objtool_LBB18_927:
        mov rax, qword[sym_index]
        mov ecx, dword[r15 + r14 + 44]
        mov eax, dword[rax + 4*rcx]
        mov dword[r15 + r14 + 44], eax
        test eax, eax
        je objtool_LBB18_448
        mov rbx, qword[payload]
        mov r12, qword[rbp - 56]
        mov rsi, qword[rbx + 8*r12]
        mov rdi, qword[rbp - 48]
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
objtool_LBB18_929:
        mov esi, esi
        mov edi, edx
        cmp qword[rax], rsi
        jbe objtool_LBB18_938
        mov r8, qword[rbp - 56]
        mov r8, qword[rbx + 8*r8]
        mov r8d, dword[r8 + rsi]
        mov r8d, dword[rcx + 4*r8]
        test r8d, r8d
        je objtool_LBB18_932
        mov r9, qword[rbp - 48]
        mov dword[r9 + rdi], r8d
        add edx, 4
objtool_LBB18_932:
        add esi, 4
        jmp objtool_LBB18_929
objtool_LBB18_933:
        cmp dword[reverse_group], 0
        jne objtool_LBB18_939
        cmp dword[stride], 0
        jne objtool_LBB18_939
        test byte[padding], 1
        jne objtool_LBB18_939
objtool_LBB18_936:
        cmp eax, 8
        je objtool_LBB18_898
        mov rax, qword[payload]
        mov rcx, qword[rbp - 56]
        mov rsi, qword[rax + 8*rcx]
        jmp objtool_LBB18_897
objtool_LBB18_938:
        cmp qword[r15 + r14 + 32], rdi
        je objtool_LBB18_898
        jmp objtool_LBB18_448
objtool_LBB18_939:
        cmp eax, 1
        jne objtool_LBB18_936
        mov ecx, dword[original_count]
        cmp qword[rbp - 56], rcx
        jae objtool_LBB18_936
        mov rax, qword[payload]
        mov rbx, qword[rbp - 56]
        mov rsi, qword[rax + 8*rbx]
        mov rax, qword[sections]
        shl rbx, 6
        mov edx, dword[rax + rbx + 32]
        mov rdi, qword[rbp - 48]
        call copy_bytes
        mov rax, qword[sections]
        mov edi, dword[rax + rbx + 32]
        call byte_size
        mov eax, eax
        mov rcx, qword[r15 + r14 + 32]
        cmp rcx, rax
        jbe objtool_LBB18_898
        mov dl, byte[gap_byte]
objtool_LBB18_943:
        cmp rcx, rax
        je objtool_LBB18_898
        mov rsi, qword[rbp - 48]
        mov byte[rsi + rax], dl
        inc rax
        jmp objtool_LBB18_943
objtool_LBB18_945:
        mov eax, dword[used]
        sub eax, ebx
        mov qword[r14], rax
        jmp objtool_LBB18_898
objtool_LBB18_946:
        mov rbx, qword[rbp - 160]
        shl ebx, 6
        push 8
        pop rsi
        mov rdi, rbx
        call reserve
        test eax, eax
        js objtool_LBB18_448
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
        jne objtool_LBB18_949
        mov dword[r12 + 40], eax
objtool_LBB18_949:
        xor eax, eax
        mov rcx, qword[rbp - 160]
        cmp ecx, 65280
        cmovb eax, ecx
        mov word[hdr+60], ax
        test ax, ax
        jne objtool_LBB18_951
        mov eax, dword[rbp - 160]
        mov qword[r12 + 32], rax
objtool_LBB18_951:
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
        jmp objtool_LBB18_244
objtool_LBB18_952:
        mov rax, qword[rbp - 184]
        imul eax, dword[rbp - 48]
        mov qword[rbp - 72], rax
        lea edi, [rax + 4]
        push 4
        pop rsi
        call reserve
        mov dword[rbp - 96], eax
        test eax, eax
        js objtool_LBB18_731
        mov rbx, qword[result_bytes]
        mov rcx, qword[rbp - 112]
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
        mov rdx, qword[rbp - 184]
        mov byte[rbx + rcx + 4], dl
        mov byte[rbx + rcx + 5], dh
        mov eax, edx
        shr eax, 16
        mov byte[rbx + rcx + 6], al
        mov eax, edx
        shr eax, 24
        mov byte[rbx + rcx + 7], al
        mov rax, qword[rbp - 72]
        add eax, esi
        mov qword[rbp - 72], rax
        push 1
        pop r12
        mov r15d, dword[original_count]
objtool_LBB18_954:
        mov eax, r15d
        cmp r12, rax
        jae objtool_LBB18_966
        mov rax, qword[coff_index]
        mov eax, dword[rax + 4*r12]
        test eax, eax
        je objtool_LBB18_965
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
        mov rcx, qword[rbp - 72]
        push 1
        pop r8
        call coff_put_name
        test eax, eax
        je objtool_LBB18_731
        mov r15d, dword[original_count]
        mov rbx, qword[result_bytes]
        mov esi, dword[used]
        mov ecx, dword[coff_header]
        add ecx, dword[rbp - 128]
        mov rdi, rbx
        mov rdx, r13
        lea r8, [rbp - 320]
        lea r9, [rbp - 240]
        call relocation_table
        test eax, eax
        je objtool_LBB18_731
        mov edx, dword[rbp - 240]
        mov eax, dword[rbp - 320]
        add rax, rbx
        mov rcx, qword[sym_index]
        imul rdx, rdx, 10
        xor esi, esi
objtool_LBB18_959:
        cmp rdx, rsi
        je objtool_LBB18_965
        mov edi, esi
        and edi, -2
        movzx r8d, word[rax + rdi + 8]
        test r8d, r8d
        je objtool_LBB18_964
        cmp r8d, 15
        je objtool_LBB18_964
        mov r8d, dword[rax + rdi + 4]
        mov r8d, dword[rcx + 4*r8]
        cmp r8d, dword[rbp - 184]
        jae objtool_LBB18_731
        mov dword[rax + rdi + 4], r8d
objtool_LBB18_964:
        add rsi, 10
        jmp objtool_LBB18_959
objtool_LBB18_965:
        inc r12
        jmp objtool_LBB18_954
objtool_LBB18_966:
        mov eax, dword[rbp - 96]
        mov qword[rbp - 176], rax
        xor eax, eax
objtool_LBB18_967:
        mov qword[rbp - 112], rax
        mov rax, qword[rbp - 112]
        cmp eax, dword[rbp - 64]
        jae objtool_LBB18_1000
        mov rbx, qword[rbp - 112]
        mov rax, qword[rbp - 48]
        imul ebx, eax
        add rbx, qword[rbp - 152]
        cmp rax, 20
        jne objtool_LBB18_970
        mov eax, dword[rbx + 12]
        jmp objtool_LBB18_971
objtool_LBB18_970:
        movzx eax, word[rbx + 12]
objtool_LBB18_971:
        mov dword[rbp - 128], eax
        mov rax, qword[rbp - 56]
        movzx eax, byte[rbx + rax]
        mov qword[rbp - 96], rax
        mov rax, qword[sym_index]
        mov ecx, dword[rbp - 112]
        mov r13d, dword[rax + 4*rcx]
        cmp r13d, dword[rbp - 184]
        jae objtool_LBB18_997
        mov rax, qword[rbp - 80]
        mov r14b, byte[rbx + rax]
        mov rax, qword[result_bytes]
        add rax, qword[rbp - 176]
        mov rcx, qword[rbp - 48]
        imul r13d, ecx
        add r13, rax
        mov r15, qword[rbp - 96]
        lea edx, [r15 + 1]
        imul edx, ecx
        mov rdi, r13
        mov rsi, rbx
        call memcpy
        mov rdi, rbx
        mov rsi, qword[rbp - 104]
        mov rdx, qword[rbp - 120]
        lea rcx, [rbp - 320]
        call coff_symbol
        mov r12, rax
        mov rdi, rax
        call output_name
        mov rbx, rax
        test r15d, r15d
        setne al
        mov byte[rbp - 160], r14b
        cmp r14b, 3
        sete r15b
        and r15b, al
        mov eax, dword[rbp - 128]
        mov qword[rbp - 136], rax
        cmp r15b, 1
        jne objtool_LBB18_975
        cmp qword[symbol_prefix], 0
        jne objtool_LBB18_975
        push 6
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB18_998
objtool_LBB18_975:
        xor esi, esi
objtool_LBB18_976:
        test rbx, rbx
        je objtool_LBB18_731
        mov rdi, r13
        mov rdx, rbx
        mov rcx, qword[rbp - 72]
        xor r8d, r8d
        call coff_put_name
        test eax, eax
        je objtool_LBB18_731
        cmp byte[rbp - 96], 0
        je objtool_LBB18_982
        cmp byte[rbp - 160], 105
        jne objtool_LBB18_982
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 48]
        mov ecx, dword[r13 + rcx]
        mov eax, dword[rax + 4*rcx]
        cmp eax, dword[rbp - 184]
        jae objtool_LBB18_731
        mov rcx, qword[rbp - 48]
        mov dword[r13 + rcx], eax
objtool_LBB18_982:
        cmp dword[rbp - 128], 0
        je objtool_LBB18_997
        mov ecx, dword[original_count]
        cmp dword[rbp - 128], ecx
        jae objtool_LBB18_997
        mov rax, qword[coff_index]
        mov rdx, qword[rbp - 136]
        mov edx, dword[rax + 4*rdx]
        cmp dword[rbp - 48], 20
        jne objtool_LBB18_986
        mov esi, edx
        shr esi, 16
        mov byte[r13 + 14], sil
        mov esi, edx
        shr esi, 24
        mov byte[r13 + 15], sil
objtool_LBB18_986:
        mov word[r13 + 12], dx
        test r15b, r15b
        je objtool_LBB18_997
        mov edx, dword[coff_header]
        add rdx, qword[result_bytes]
        mov rsi, qword[rbp - 136]
        imul esi, dword[rax + 4*rsi], 40
        add esi, -40
        movzx edx, word[rsi + rdx + 32]
        mov rsi, qword[rbp - 48]
        mov word[r13 + rsi + 4], dx
        movzx edx, word[r13 + rsi + 12]
        cmp rsi, 20
        jne objtool_LBB18_989
        mov rsi, qword[rbp - 48]
        movzx esi, word[r13 + rsi + 16]
        shl esi, 16
        or edx, esi
objtool_LBB18_989:
        mov rsi, qword[rbp - 48]
        mov sil, byte[r13 + rsi + 14]
        cmp sil, 5
        je objtool_LBB18_991
        cmp edx, dword[rbp - 128]
        jne objtool_LBB18_997
objtool_LBB18_991:
        test edx, edx
        je objtool_LBB18_731
        cmp edx, ecx
        jae objtool_LBB18_731
        cmp edx, dword[rbp - 128]
        sete dil
        cmp sil, 5
        sete sil
        mov ecx, edx
        mov edx, dword[rax + 4*rcx]
        test edx, edx
        je objtool_LBB18_731
        and sil, dil
        jne objtool_LBB18_731
        mov rsi, qword[rbp - 48]
        mov word[r13 + rsi + 12], dx
        cmp rsi, 20
        jne objtool_LBB18_997
        movzx eax, word[rax + 4*rcx + 2]
        mov rcx, qword[rbp - 48]
        mov word[r13 + rcx + 16], ax
objtool_LBB18_997:
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 96]
        add eax, ecx
        inc eax
        jmp objtool_LBB18_967
objtool_LBB18_998:
        mov rax, qword[coff_original]
        mov rcx, qword[rbp - 136]
        mov rsi, qword[rax + 8*rcx]
        mov rdi, r12
        call same
        test eax, eax
        je objtool_LBB18_975
        mov rax, qword[names]
        mov rcx, qword[rbp - 136]
        mov rbx, qword[rax + 8*rcx]
        mov edi, dword[rbp - 128]
        call prefix_for
        mov rsi, rax
        jmp objtool_LBB18_976
objtool_LBB18_1000:
        mov rax, qword[result_bytes]
        mov rsi, qword[rbp - 72]
        mov ecx, esi
        mov edx, dword[used]
        sub edx, esi
        mov dword[rax + rcx], edx
        jmp objtool_LBB18_244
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
        lea rsi, [objtool_L_str_128]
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
        lea rsi, [objtool_L_str_143]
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
        lea rsi, [objtool_L_str_153]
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
        lea rsi, [objtool_L_str_186]
        mov rdi, rbx
        call starts
        mov r14b, 1
        test eax, eax
        jne objtool_LBB46_8
        lea rsi, [objtool_L_str_187]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB46_8
        lea rsi, [objtool_L_str_188]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB46_8
        lea rsi, [objtool_L_str_198]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB46_8
        lea rsi, [objtool_L_str_199]
        mov rdi, rbx
        call same
        test eax, eax
        setne r14b
objtool_LBB46_8:
        mov r15d, dword[dwo]
        test r15d, r15d
        je objtool_LBB46_10
        lea rsi, [objtool_L_str_200]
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
place_section:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov r15, rdi
        mov eax, dword[address_count]
        lea r13d, [rax + 1]
        imul rax, rax, 24
        lea rcx, [addresses]
        lea r12, [rax + rcx]
        add r12, 18
        push 1
        pop rbx
objtool_LBB48_1:
        dec r13d
        test r13d, r13d
        jle objtool_LBB48_10
        mov rdi, qword[r12 - 42]
        add r12, -24
        mov rsi, r15
        call pattern_match
        test eax, eax
        je objtool_LBB48_1
        mov byte[r12], 1
        mov rcx, qword[r12 - 10]
        movzx edx, byte[r12 - 2]
        cmp edx, 61
        je objtool_LBB48_4
        mov rax, qword[r14 + 16]
        cmp edx, 43
        jne objtool_LBB48_7
        add rax, rcx
        jae objtool_LBB48_8
        jmp objtool_LBB48_9
objtool_LBB48_4:
        mov rax, rcx
        jmp objtool_LBB48_8
objtool_LBB48_7:
        sub rax, rcx
        jb objtool_LBB48_9
objtool_LBB48_8:
        mov qword[r14 + 16], rax
        add rax, qword[r14 + 32]
        jae objtool_LBB48_10
objtool_LBB48_9:
        lea rax, [objtool_L_str_203]
        mov qword[address_error], rax
        xor ebx, ebx
objtool_LBB48_10:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        lea rax, [objtool_L_str_204]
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
copy_bytes:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, edx
        mov r9d, dword[stride]
        test r9d, r9d
        je objtool_LBB50_1
        mov r10d, dword[lane]
        mov r11d, dword[lane_width]
        mov ebx, dword[reverse_group]
objtool_LBB50_9:
        mov r14d, ecx
        sub r14d, r10d
        jbe objtool_LBB50_16
        cmp r11d, r14d
        cmovb r14d, r11d
        add r14d, r10d
        mov r8d, r10d
objtool_LBB50_11:
        cmp r8d, r14d
        jae objtool_LBB50_12
        mov edx, r8d
        test ebx, ebx
        je objtool_LBB50_15
        mov eax, r8d
        xor edx, edx
        div ebx
        lea eax, [rbx + r8]
        sub eax, edx
        not edx
        add edx, eax
objtool_LBB50_15:
        mov eax, edx
        mov al, byte[rsi + rax]
        mov byte[rdi], al
        inc rdi
        inc r8d
        jmp objtool_LBB50_11
objtool_LBB50_12:
        add r10d, r9d
        jmp objtool_LBB50_9
objtool_LBB50_1:
        mov eax, dword[reverse_group]
        test rax, rax
        je objtool_LBB50_17
        xor edx, edx
        push -1
        pop r8
objtool_LBB50_3:
        cmp edx, ecx
        jae objtool_LBB50_16
        mov r10, rax
        mov r9, rax
objtool_LBB50_5:
        sub r9, 1
        jb objtool_LBB50_6
        add r10d, r8d
        mov r10b, byte[rsi + r10]
        mov byte[rdi], r10b
        inc rdi
        mov r10, r9
        jmp objtool_LBB50_5
objtool_LBB50_6:
        add edx, eax
        add r8, rax
        jmp objtool_LBB50_3
objtool_LBB50_16:
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB50_17:
        mov edx, ecx
        pop rbx
        pop r14
        pop rbp
        jmp memcpy
reserve:
        push -1
        pop rax
        cmp rsi, 67108864
        ja objtool_LBB51_7
        cmp rsi, 1
        adc rsi, 0
        mov ecx, dword[used]
        mov edx, 4294967295
        add rdx, rsi
        add rdx, rcx
        neg rsi
        and rsi, rdx
        cmp esi, 67108864
        ja objtool_LBB51_7
        mov edx, 67108864
        sub edx, esi
        cmp rdx, rdi
        jb objtool_LBB51_7
        push rbp
        mov rbp, rsp
        mov edx, ecx
        add rcx, qword[result_bytes]
        mov eax, esi
        sub eax, edx
        xor edx, edx
objtool_LBB51_4:
        cmp rax, rdx
        je objtool_LBB51_6
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB51_4
objtool_LBB51_6:
        mov eax, esi
        add eax, edi
        mov dword[used], eax
        mov eax, esi
        pop rbp
objtool_LBB51_7:
        ret
relocation_table:
        push rbp
        mov rbp, rsp
        push rbx
        mov r11d, dword[rdx + 24]
        movzx ebx, word[rdx + 32]
        test byte[rdx + 39], 1
        jne objtool_LBB52_1
        test ebx, ebx
        je objtool_LBB52_13
objtool_LBB52_9:
        xor r10d, r10d
        cmp r11d, ecx
        jb objtool_LBB52_15
        sub esi, r11d
        jb objtool_LBB52_15
        xor r10d, r10d
        push 10
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp ebx, eax
        jbe objtool_LBB52_14
        jmp objtool_LBB52_15
objtool_LBB52_1:
        mov eax, esi
        sub eax, r11d
        setb dl
        xor r10d, r10d
        cmp ebx, 65535
        jne objtool_LBB52_15
        cmp r11d, ecx
        jb objtool_LBB52_15
        test dl, dl
        jne objtool_LBB52_15
        cmp eax, 10
        jb objtool_LBB52_15
        mov ebx, dword[rdi + r11]
        cmp ebx, 65536
        jb objtool_LBB52_15
        cmp dword[rdi + r11 + 4], 0
        jne objtool_LBB52_15
        cmp word[rdi + r11 + 8], 0
        jne objtool_LBB52_15
        dec ebx
        add r11d, 10
        jmp objtool_LBB52_9
objtool_LBB52_13:
        xor ebx, ebx
objtool_LBB52_14:
        mov dword[r8], r11d
        mov dword[r9], ebx
        push 1
        pop r10
objtool_LBB52_15:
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
        je objtool_LBB53_1
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB53_8
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB53_5
        mov rbx, qword[rax + 16]
objtool_LBB53_5:
        cmp qword[symbol_prefix], 0
        je objtool_LBB53_8
        mov rdi, rbx
        call length
        inc eax
        mov edi, dword[prefix_len]
        mov ecx, 67108864
        sub ecx, edi
        cmp eax, ecx
        jbe objtool_LBB53_7
objtool_LBB53_1:
        xor ebx, ebx
objtool_LBB53_8:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB53_7:
        mov r14, qword[name_buffer]
        add rdi, r14
        mov edx, eax
        mov rsi, rbx
        call memcpy
        mov rbx, r14
        jmp objtool_LBB53_8
reserve_name:
        push 1
        pop rax
        cmp byte[renaming], 1
        jne objtool_LBB54_14
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB54_13
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB54_4
        mov byte[rax + 44], 1
        movzx ecx, byte[rax + 45]
objtool_LBB54_11:
        mov dword[name_conflict], ecx
        jmp objtool_LBB54_12
objtool_LBB54_4:
        mov eax, dword[rule_count]
        xor r14d, r14d
        test eax, eax
        cmovle eax, r14d
        imul r12, rax, 48
        lea r15, [rules]
objtool_LBB54_5:
        cmp r12, r14
        je objtool_LBB54_9
        cmp dword[r14 + r15], 6
        jne objtool_LBB54_8
        mov rdi, qword[r14 + r15 + 16]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB54_10
objtool_LBB54_8:
        add r14, 48
        jmp objtool_LBB54_5
objtool_LBB54_9:
        mov ecx, dword[name_conflict]
objtool_LBB54_12:
        xor eax, eax
        test ecx, ecx
        sete al
objtool_LBB54_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
objtool_LBB54_14:
        ret
objtool_LBB54_10:
        mov byte[r14 + r15 + 45], 1
        movzx ecx, byte[r14 + r15 + 44]
        jmp objtool_LBB54_11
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
        je objtool_LBB55_1
        mov rdi, r13
        call length
        mov r15d, eax
        jmp objtool_LBB55_3
objtool_LBB55_1:
        xor r15d, r15d
objtool_LBB55_3:
        mov rdi, r14
        call length
        mov r12d, eax
        xor eax, eax
objtool_LBB55_4:
        cmp rax, 8
        je objtool_LBB55_6
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB55_4
objtool_LBB55_6:
        lea eax, [r12 + r15]
        cmp eax, 8
        ja objtool_LBB55_13
        cmp dword[rbp - 44], 0
        je objtool_LBB55_9
        test r15d, r15d
        mov rax, r13
        cmove rax, r14
        cmp byte[rax], 47
        jne objtool_LBB55_9
objtool_LBB55_13:
        mov rdi, r13
        mov rsi, r14
        call add_prefixed
        test eax, eax
        js objtool_LBB55_14
        mov ecx, eax
        sub ecx, dword[rbp - 48]
        cmp dword[rbp - 44], 0
        je objtool_LBB55_22
        push 1
        pop r8
        push 10
        pop rdi
        mov eax, ecx
objtool_LBB55_17:
        cmp eax, 9
        jbe objtool_LBB55_18
        inc r8d
        xor edx, edx
        div edi
        jmp objtool_LBB55_17
objtool_LBB55_9:
        test r15d, r15d
        je objtool_LBB55_10
        mov r15d, r15d
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r15
        call memcpy
        jmp objtool_LBB55_12
objtool_LBB55_18:
        xor esi, esi
        cmp r8d, 8
        jae objtool_LBB55_24
        mov byte[rbx], 47
        mov r8d, r8d
        push 1
        pop rsi
        mov r9, r8
objtool_LBB55_20:
        sub r9, 1
        jb objtool_LBB55_24
        mov eax, ecx
        xor edx, edx
        div edi
        or dl, 48
        mov byte[rbx + r8], dl
        mov r8, r9
        mov ecx, eax
        jmp objtool_LBB55_20
objtool_LBB55_14:
        xor esi, esi
        jmp objtool_LBB55_24
objtool_LBB55_22:
        mov dword[rbx + 4], ecx
        jmp objtool_LBB55_23
objtool_LBB55_10:
        xor r15d, r15d
objtool_LBB55_12:
        add rbx, r15
        mov edx, r12d
        mov rdi, rbx
        mov rsi, r14
        call memcpy
objtool_LBB55_23:
        push 1
        pop rsi
objtool_LBB55_24:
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
        jbe objtool_LBB56_9
        cmp dword[shstrings], edi
        je objtool_LBB56_9
        cmp dword[symtab], edi
        je objtool_LBB56_9
        cmp dword[strtab], edi
        je objtool_LBB56_9
        cmp dword[shndx], edi
        je objtool_LBB56_9
        push rbp
        mov rbp, rsp
        mov rax, qword[alloc_prefix]
        test rax, rax
        je objtool_LBB56_7
        mov rcx, qword[sections]
        mov edx, edi
        shl rdx, 6
        test byte[rcx + rdx + 8], 2
        jne objtool_LBB56_8
objtool_LBB56_7:
        mov rax, qword[section_prefix]
objtool_LBB56_8:
        pop rbp
objtool_LBB56_9:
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
        je objtool_LBB57_6
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB57_6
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
        js objtool_LBB57_5
        mov r12d, eax
        mov rdi, r15
        call add_string
        test eax, eax
        js objtool_LBB57_5
        mov edi, r12d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov r13d, r12d
objtool_LBB57_5:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB57_6:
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
        js objtool_LBB58_2
        mov edi, r15d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
objtool_LBB58_2:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
symbol_name:
        cmp dword[input_format], 1
        jne objtool_LBB59_3
        mov eax, esi
        lea rcx, [resource_name]
        mov rax, qword[rcx + 8*rax]
        ret
objtool_LBB59_3:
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
        db 111,98,106,99,111,112,121,32,91,45,73,32,98,105,110,97,114,121,93,32,91,45,79,32,98,105,110,97,114,121,124,101,108,102,54,52,45,120,56,54,45,54,52,93,32,105,110,112,117,116,32,91,111,117,116,112,117,116,93,13,10,32,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,99,111,117,110,116,32,32,32,45,105,32,115,116,114,105,100,101,32,45,98,32,98,121,116,101,32,91,45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,32,119,105,100,116,104,93,13,10,32,32,45,45,103,97,112,45,102,105,108,108,32,98,121,116,101,32,32,32,45,45,112,97,100,45,116,111,32,101,110,100,45,97,100,100,114,101,115,115,13,10,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,97,100,100,114,101,115,115,32,110,97,109,101,123,61,124,43,124,45,125,118,97,108,117,101,32,32,32,45,45,110,111,45,99,104,97,110,103,101,45,119,97,114,110,105,110,103,115,13,10,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,32,40,69,76,70,54,52,41,32,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,32,40,98,105,110,97,114,121,41,13,10,32,32,45,106,32,115,101,99,116,105,111,110,32,32,32,45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,32,111,108,100,61,110,101,119,91,44,102,108,97,103,115,93,32,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,32,111,108,100,61,110,101,119,13,10,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,32,102,105,108,101,32,32,32,45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,32,112,114,101,102,105,120,13,10,32,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,108,111,99,97,108,124,103,108,111,98,97,108,124,119,101,97,107,93,91,44,102,117,110,99,116,105,111,110,124,111,98,106,101,99,116,93,91,44,98,101,102,111,114,101,61,110,97,109,101,93,13,10,32,32,45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,32,32,32,45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,13,10,32,32,45,76,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,13,10,32,32,45,71,32,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,87,32,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,119,101,97,107,101,110,13,10,32,32,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,32,110,97,109,101,13,10,32,32,45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,115,121,109,98,111,108,115,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,124,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,97,100,100,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,13,10,32,32,45,45,101,120,116,114,97,99,116,45,100,119,111,32,32,40,114,101,116,97,105,110,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,32,111,110,108,121,41,13,10,32,32,45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,32,102,105,108,101,13,10,32,32,45,45,100,117,109,112,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,32,110,97,109,101,61,102,108,97,103,115,13,10,0
objtool_L_str_7:
        db 32,32,45,103,32,32,45,120,32,32,45,88,32,32,45,82,32,115,101,99,116,105,111,110,32,32,45,78,32,115,121,109,98,111,108,32,32,45,75,32,115,121,109,98,111,108,32,32,45,45,107,101,101,112,45,102,105,108,101,45,115,121,109,98,111,108,115,32,32,45,118,13,10,32,32,45,119,32,32,45,45,119,105,108,100,99,97,114,100,32,32,40,101,110,97,98,108,101,32,115,121,109,98,111,108,32,112,97,116,116,101,114,110,115,44,32,33,32,101,120,99,108,117,100,101,115,32,109,97,116,99,104,101,115,41,13,10,32,32,45,45,115,116,114,105,112,45,100,119,111,32,32,40,114,101,109,111,118,101,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,41,13,10,32,32,45,45,111,110,108,121,45,107,101,101,112,45,100,101,98,117,103,32,32,40,119,114,105,116,101,32,97,32,115,101,112,97,114,97,116,101,32,69,76,70,54,52,32,100,101,98,117,103,32,111,98,106,101,99,116,41,13,10,32,32,45,68,32,32,45,85,32,32,40,101,110,97,98,108,101,32,111,114,32,100,105,115,97,98,108,101,32,100,101,116,101,114,109,105,110,105,115,116,105,99,32,97,114,99,104,105,118,101,32,104,101,97,100,101,114,115,41,13,10,0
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
        db 45,45,99,104,97,110,103,101,45,119,97,114,110,105,110,103,115,0
objtool_L_str_19:
        db 45,45,97,100,106,117,115,116,45,119,97,114,110,105,110,103,115,0
objtool_L_str_20:
        db 45,45,110,111,45,99,104,97,110,103,101,45,119,97,114,110,105,110,103,115,0
objtool_L_str_21:
        db 45,45,110,111,45,97,100,106,117,115,116,45,119,97,114,110,105,110,103,115,0
objtool_L_str_22:
        db 45,45,101,110,97,98,108,101,45,100,101,116,101,114,109,105,110,105,115,116,105,99,45,97,114,99,104,105,118,101,115,0
objtool_L_str_23:
        db 45,45,100,105,115,97,98,108,101,45,100,101,116,101,114,109,105,110,105,115,116,105,99,45,97,114,99,104,105,118,101,115,0
objtool_L_str_24:
        db 45,45,115,116,114,105,112,45,100,119,111,0
objtool_L_str_25:
        db 45,45,101,120,116,114,97,99,116,45,100,119,111,0
objtool_L_str_26:
        db 45,45,111,110,108,121,45,107,101,101,112,45,100,101,98,117,103,0
objtool_L_str_27:
        db 45,45,115,116,114,105,112,45,97,108,108,0
objtool_L_str_28:
        db 45,45,115,116,114,105,112,45,100,101,98,117,103,0
objtool_L_str_29:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,0
objtool_L_str_30:
        db 45,45,107,101,101,112,45,102,105,108,101,45,115,121,109,98,111,108,115,0
objtool_L_str_31:
        db 45,45,119,101,97,107,101,110,0
objtool_L_str_32:
        db 45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,0
objtool_L_str_33:
        db 45,45,100,105,115,99,97,114,100,45,97,108,108,0
objtool_L_str_34:
        db 45,45,100,105,115,99,97,114,100,45,108,111,99,97,108,115,0
objtool_L_str_35:
        db 45,45,114,101,109,111,118,101,45,115,101,99,116,105,111,110,0
objtool_L_str_36:
        db 45,45,115,116,114,105,112,45,115,121,109,98,111,108,0
objtool_L_str_37:
        db 45,45,107,101,101,112,45,115,121,109,98,111,108,0
objtool_L_str_38:
        db 45,45,111,110,108,121,45,115,101,99,116,105,111,110,0
objtool_L_str_39:
        db 45,45,105,110,112,117,116,45,116,97,114,103,101,116,0
objtool_L_str_40:
        db 45,45,111,117,116,112,117,116,45,116,97,114,103,101,116,0
objtool_L_str_41:
        db 45,45,98,105,110,97,114,121,45,97,114,99,104,105,116,101,99,116,117,114,101,0
objtool_L_str_42:
        db 45,45,103,97,112,45,102,105,108,108,0
objtool_L_str_43:
        db 45,45,112,97,100,45,116,111,0
objtool_L_str_44:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,97,100,100,114,101,115,115,0
objtool_L_str_45:
        db 45,45,97,100,106,117,115,116,45,115,101,99,116,105,111,110,45,118,109,97,0
objtool_L_str_46:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,0
objtool_L_str_47:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,0
objtool_L_str_48:
        db 45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
objtool_L_str_49:
        db 45,45,98,121,116,101,0
objtool_L_str_50:
        db 45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,0
objtool_L_str_51:
        db 45,45,105,110,116,101,114,108,101,97,118,101,0
objtool_L_str_52:
        db 52,0
objtool_L_str_53:
        db 45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,0
objtool_L_str_54:
        db 45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,0
objtool_L_str_55:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,0
objtool_L_str_56:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,0
objtool_L_str_57:
        db 45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,0
objtool_L_str_58:
        db 45,45,107,101,101,112,45,115,121,109,98,111,108,115,0
objtool_L_str_59:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,0
objtool_L_str_60:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_61:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_62:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,0
objtool_L_str_63:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,0
objtool_L_str_64:
        db 45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,0
objtool_L_str_65:
        db 45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,0
objtool_L_str_66:
        db 45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,0
objtool_L_str_67:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_68:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_69:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,0
objtool_L_str_70:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,0
objtool_L_str_71:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,0
objtool_L_str_72:
        db 45,45,97,100,100,45,115,101,99,116,105,111,110,0
objtool_L_str_73:
        db 45,45,97,100,100,45,115,121,109,98,111,108,0
objtool_L_str_74:
        db 45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,0
objtool_L_str_75:
        db 45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,0
objtool_L_str_76:
        db 45,45,100,117,109,112,45,115,101,99,116,105,111,110,0
objtool_L_str_77:
        db 101,120,112,101,99,116,101,100,32,115,101,99,116,105,111,110,123,61,124,43,124,45,125,97,100,100,114,101,115,115,0
objtool_L_str_78:
        db 105,110,118,97,108,105,100,32,102,105,108,108,32,118,97,108,117,101,32,111,114,32,112,97,100,100,105,110,103,32,97,100,100,114,101,115,115,0
objtool_L_str_79:
        db 111,98,106,99,111,112,121,58,32,119,97,114,110,105,110,103,58,32,116,114,117,110,99,97,116,105,110,103,32,45,45,103,97,112,45,102,105,108,108,32,116,111,32,111,110,101,32,98,121,116,101,13,10,0
objtool_L_str_80:
        db 45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,114,101,113,117,105,114,101,115,32,97,32,112,111,115,105,116,105,118,101,32,101,118,101,110,32,110,117,109,98,101,114,0
objtool_L_str_81:
        db 105,110,118,97,108,105,100,32,105,110,116,101,114,108,101,97,118,101,32,112,97,114,97,109,101,116,101,114,0
objtool_L_str_82:
        db 98,97,100,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,102,108,97,103,115,93,0
objtool_L_str_83:
        db 46,103,110,117,95,100,101,98,117,103,108,105,110,107,0
objtool_L_str_84:
        db 105,51,56,54,58,120,56,54,45,54,52,0
objtool_L_str_85:
        db 120,56,54,45,54,52,0
objtool_L_str_86:
        db 117,115,101,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,32,102,111,114,32,98,105,110,97,114,121,32,111,114,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,32,102,111,114,32,69,76,70,54,52,0
objtool_L_str_87:
        db 112,97,100,100,105,110,103,32,114,101,113,117,105,114,101,115,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,111,114,32,97,32,98,105,110,97,114,121,32,114,101,115,111,117,114,99,101,0
objtool_L_str_88:
        db 45,45,105,110,116,101,114,108,101,97,118,101,32,114,101,113,117,105,114,101,115,32,45,45,98,121,116,101,32,97,110,100,32,97,32,114,97,110,103,101,32,119,105,116,104,105,110,32,116,104,101,32,115,116,114,105,100,101,0
objtool_L_str_89:
        db 98,105,110,97,114,121,0
objtool_L_str_90:
        db 101,108,102,54,52,45,120,56,54,45,54,52,0
objtool_L_str_91:
        db 112,101,45,120,56,54,45,54,52,0
objtool_L_str_92:
        db 112,101,105,45,120,56,54,45,54,52,0
objtool_L_str_93:
        db 99,97,110,110,111,116,32,98,111,116,104,32,115,101,116,32,97,110,100,32,97,100,106,117,115,116,32,97,32,115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,0
objtool_L_str_94:
        db 99,97,110,110,111,116,32,114,101,97,100,32,114,101,110,97,109,101,32,102,105,108,101,32,111,114,32,109,97,112,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_95:
        db 101,109,112,116,121,44,32,111,118,101,114,115,105,122,101,100,32,111,114,32,117,110,114,101,97,100,97,98,108,101,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_96:
        db 101,120,112,101,99,116,101,100,32,116,119,111,32,110,97,109,101,115,32,112,101,114,32,114,101,110,97,109,101,32,108,105,110,101,0
objtool_L_str_97:
        db 105,110,118,97,108,105,100,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_98:
        db 239,187,191,0
objtool_L_str_99:
        db 111,98,106,99,111,112,121,58,32,0
objtool_L_str_100:
        db 58,0
objtool_L_str_101:
        db 58,32,105,103,110,111,114,105,110,103,32,101,120,116,114,97,32,116,101,120,116,32,105,110,32,115,121,109,98,111,108,32,108,105,115,116,13,10,0
objtool_L_str_102:
        db 116,111,111,32,109,97,110,121,32,115,121,109,98,111,108,32,114,117,108,101,115,0
objtool_L_str_103:
        db 109,117,108,116,105,112,108,101,32,114,101,100,101,102,105,110,105,116,105,111,110,115,32,111,102,32,111,110,101,32,115,121,109,98,111,108,0
objtool_L_str_104:
        db 100,117,112,108,105,99,97,116,101,32,115,121,109,98,111,108,32,114,101,110,97,109,101,32,116,97,114,103,101,116,0
objtool_L_str_105:
        db 100,117,112,108,105,99,97,116,101,32,97,100,100,101,100,32,115,121,109,98,111,108,0
objtool_L_str_106:
        db 108,111,99,97,108,0
objtool_L_str_107:
        db 103,108,111,98,97,108,0
objtool_L_str_108:
        db 101,120,112,111,114,116,0
objtool_L_str_109:
        db 119,101,97,107,0
objtool_L_str_110:
        db 102,117,110,99,116,105,111,110,0
objtool_L_str_111:
        db 111,98,106,101,99,116,0
objtool_L_str_112:
        db 98,101,102,111,114,101,61,0
objtool_L_str_113:
        db 115,101,99,116,105,111,110,32,98,111,116,104,32,99,111,112,105,101,100,32,97,110,100,32,114,101,109,111,118,101,100,0
objtool_L_str_114:
        db 97,108,108,111,99,0
objtool_L_str_115:
        db 99,111,100,101,0
objtool_L_str_116:
        db 100,97,116,97,0
objtool_L_str_117:
        db 114,101,97,100,111,110,108,121,0
objtool_L_str_118:
        db 99,111,110,116,101,110,116,115,0
objtool_L_str_119:
        db 108,111,97,100,0
objtool_L_str_120:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,111,114,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_121:
        db 99,111,110,102,108,105,99,116,105,110,103,32,111,114,32,112,114,111,116,101,99,116,101,100,32,111,117,116,112,117,116,32,112,97,116,104,0
objtool_L_str_122:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,101,99,116,105,111,110,32,102,105,108,101,32,111,114,32,112,97,121,108,111,97,100,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_123:
        db 99,111,112,121,32,0
objtool_L_str_124:
        db 32,45,62,32,0
objtool_L_str_125:
        db 33,60,97,114,99,104,62,10,0
objtool_L_str_126:
        db 99,97,110,110,111,116,32,115,97,118,101,32,115,101,99,116,105,111,110,32,100,117,109,112,0
objtool_L_str_127:
        db 99,97,110,110,111,116,32,115,97,118,101,32,111,117,116,112,117,116,0
objtool_L_str_128:
        db 48,58,0
objtool_L_str_129:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,32,115,101,99,116,105,111,110,32,102,114,111,109,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_130:
        db 99,97,110,110,111,116,32,102,108,97,116,116,101,110,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_131:
        db 105,110,118,97,108,105,100,32,83,121,115,116,101,109,32,86,32,111,114,32,66,83,68,32,97,114,99,104,105,118,101,0
objtool_L_str_132:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,97,114,99,104,105,118,101,0
objtool_L_str_133:
        db 117,110,101,120,112,101,99,116,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,32,102,111,114,109,97,116,0
objtool_L_str_134:
        db 117,110,114,101,99,111,103,110,105,122,101,100,32,105,110,100,101,120,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,0
objtool_L_str_135:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_136:
        db 35,49,47,0
objtool_L_str_137:
        db 97,114,99,104,105,118,101,32,111,114,32,115,121,109,98,111,108,32,105,110,100,101,120,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_138:
        db 47,83,89,77,54,52,47,0
objtool_L_str_139:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
objtool_L_str_140:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
objtool_L_str_141:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
objtool_L_str_142:
        db 95,95,46,83,89,77,68,69,70,0
objtool_L_str_143:
        db 49,48,48,54,52,52,0
objtool_L_str_144:
        db 105,110,118,97,108,105,100,32,65,77,68,54,52,32,115,104,111,114,116,32,105,109,112,111,114,116,32,104,101,97,100,101,114,0
objtool_L_str_145:
        db 98,97,100,32,105,109,112,111,114,116,32,115,105,122,101,0
objtool_L_str_146:
        db 98,97,100,32,105,109,112,111,114,116,32,112,97,100,100,105,110,103,0
objtool_L_str_147:
        db 98,97,100,32,105,109,112,111,114,116,32,116,121,112,101,32,111,114,32,111,114,100,105,110,97,108,0
objtool_L_str_148:
        db 105,110,118,97,108,105,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_149:
        db 117,110,101,120,112,101,99,116,101,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,100,97,116,97,0
objtool_L_str_150:
        db 99,97,110,110,111,116,32,99,104,97,110,103,101,32,97,100,100,114,101,115,115,101,115,32,105,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_151:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,105,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_152:
        db 69,76,70,32,111,112,101,114,97,116,105,111,110,32,111,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_153:
        db 95,95,105,109,112,95,0
objtool_L_str_154:
        db 99,97,110,110,111,116,32,115,116,114,105,112,32,97,32,67,79,70,70,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_155:
        db 99,97,110,110,111,116,32,114,101,110,97,109,101,32,111,114,32,115,104,97,100,111,119,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_156:
        db 35,49,47,50,48,32,32,32,32,32,32,32,32,32,32,32,0
objtool_L_str_157:
        db 99,97,110,110,111,116,32,99,111,109,98,105,110,101,32,98,121,116,101,32,116,114,97,110,115,102,111,114,109,115,32,119,105,116,104,32,115,101,99,116,105,111,110,32,102,105,108,101,115,32,111,114,32,100,101,98,117,103,32,115,112,108,105,116,116,105,110,103,0
objtool_L_str_158:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
objtool_L_str_159:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,69,76,70,54,52,32,105,110,112,117,116,0
objtool_L_str_160:
        db 117,110,115,117,112,112,111,114,116,101,100,32,105,110,112,117,116,32,102,111,114,109,97,116,0
objtool_L_str_161:
        db 115,121,109,98,111,108,32,98,105,110,100,105,110,103,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_162:
        db 115,112,108,105,116,32,68,87,65,82,70,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,0
objtool_L_str_163:
        db 115,101,112,97,114,97,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_164:
        db 115,101,99,116,105,111,110,32,109,97,116,99,104,101,115,32,98,111,116,104,32,114,101,109,111,118,101,32,97,110,100,32,99,111,112,121,32,111,112,116,105,111,110,115,0
objtool_L_str_165:
        db 115,101,99,116,105,111,110,32,102,105,108,101,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,111,98,106,101,99,116,115,0
objtool_L_str_166:
        db 105,110,118,97,108,105,100,32,111,114,32,97,109,98,105,103,117,111,117,115,32,69,76,70,32,108,111,97,100,32,115,101,103,109,101,110,116,115,0
objtool_L_str_167:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,115,101,108,101,99,116,101,100,32,115,101,99,116,105,111,110,115,0
objtool_L_str_168:
        db 115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,32,101,100,105,116,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,111,114,32,98,105,110,97,114,121,32,111,117,116,112,117,116,0
objtool_L_str_169:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,67,79,70,70,32,116,111,32,69,76,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_170:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,67,79,70,70,32,111,98,106,101,99,116,0
objtool_L_str_171:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,69,76,70,32,116,111,32,67,79,70,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_172:
        db 99,97,110,110,111,116,32,97,100,100,32,115,121,109,98,111,108,115,32,116,111,32,116,104,105,115,32,111,98,106,101,99,116,0
objtool_L_str_173:
        db 105,110,118,97,108,105,100,32,115,101,99,116,105,111,110,44,32,114,101,113,117,105,114,101,100,32,115,121,109,98,111,108,32,111,114,32,111,117,116,112,117,116,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_174:
        db 127,69,76,70,2,1,1,0
objtool_L_str_175:
        db 46,100,97,116,97,0
objtool_L_str_176:
        db 46,115,121,109,116,97,98,0
objtool_L_str_177:
        db 46,115,116,114,116,97,98,0
objtool_L_str_178:
        db 46,115,104,115,116,114,116,97,98,0
objtool_L_str_179:
        db 1 dup 0
objtool_L_str_180:
        db 95,98,105,110,97,114,121,95,0
objtool_L_str_181:
        db 95,115,116,97,114,116,0
objtool_L_str_182:
        db 95,101,110,100,0
objtool_L_str_183:
        db 95,115,105,122,101,0
objtool_L_str_184:
        db 46,101,104,95,102,114,97,109,101,0
objtool_L_str_185:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
        align 16
coff_read.uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
objtool_L_str_186:
        db 46,100,101,98,117,103,0
objtool_L_str_187:
        db 46,122,100,101,98,117,103,0
objtool_L_str_188:
        db 46,115,116,97,98,0
objtool_L_str_189:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,105,46,0
objtool_L_str_190:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,116,46,0
objtool_L_str_191:
        db 97,109,98,105,103,117,111,117,115,32,115,101,99,116,105,111,110,32,110,97,109,101,0
objtool_L_str_192:
        db 115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_193:
        db 115,101,99,116,105,111,110,32,104,97,115,32,110,111,32,101,100,105,116,97,98,108,101,32,99,111,110,116,101,110,116,115,0
objtool_L_str_194:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,110,32,101,109,112,116,121,32,115,101,99,116,105,111,110,0
objtool_L_str_195:
        db 99,97,110,110,111,116,32,117,112,100,97,116,101,32,97,110,32,101,120,99,108,117,100,101,100,32,115,101,99,116,105,111,110,0
objtool_L_str_196:
        db 116,111,111,32,109,97,110,121,32,115,101,99,116,105,111,110,115,0
objtool_L_str_197:
        db 112,97,114,116,105,97,108,32,115,101,99,116,105,111,110,32,101,110,116,114,121,0
objtool_L_str_198:
        db 46,103,100,98,95,105,110,100,101,120,0
objtool_L_str_199:
        db 46,108,105,110,101,0
objtool_L_str_200:
        db 46,100,119,111,0
objtool_L_str_201:
        db 111,118,101,114,108,97,112,112,105,110,103,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,115,101,99,116,105,111,110,115,0
objtool_L_str_202:
        db 112,97,100,100,101,100,32,98,105,110,97,114,121,32,101,120,99,101,101,100,115,32,102,105,108,101,32,108,105,109,105,116,0
objtool_L_str_203:
        db 115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_204:
        db 115,101,99,116,105,111,110,32,108,101,110,103,116,104,32,109,117,115,116,32,98,101,32,100,105,118,105,115,105,98,108,101,32,98,121,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
objtool_L_str_205:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,114,101,108,111,99,97,116,105,111,110,115,0
objtool_L_str_206:
        db 46,76,0
objtool_L_str_207:
        db 99,97,110,110,111,116,32,105,110,116,101,114,108,101,97,118,101,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,115,121,109,98,111,108,115,0
        align 8
prepare_additions.zero:
        db 24 dup 0
objtool_L_str_208:
        db 46,115,121,109,116,97,98,95,115,104,110,100,120,0
objtool_L_str_209:
        db 46,114,101,108,97,0
objtool_L_str_210:
        db 76,36,0
objtool_L_str_211:
        db 46,107,54,52,46,108,105,110,101,46,0
objtool_L_str_212:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,0
objtool_L_str_213:
        db 98,101,102,111,114,101,32,115,121,109,98,111,108,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_214:
        db 97,109,98,105,103,117,111,117,115,32,111,114,32,105,110,118,97,108,105,100,32,97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,111,114,32,111,102,102,115,101,116,0
objtool_L_str_215:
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
