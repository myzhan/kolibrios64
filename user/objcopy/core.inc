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
        sub rsp, 360
        push 1
        pop rax
        mov qword[rbp - 216], rax
        mov ebx, 0
        test rdi, rdi
        je objtool_LBB2_24
        push -1
        pop rax
        xor ebx, ebx
        lea rcx, [arguments]
        lea rdx, [paths]
        xor r12d, r12d
objtool_LBB2_2:
        mov r10b, byte[rdi]
        test r10b, r10b
        je objtool_LBB2_23
        lea r8, [rcx + r12]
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
        mov r9, r12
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
        xor r13d, r13d
        mov r15b, 1
        cmp r10b, 32
        jb objtool_LBB2_356
        cmp r9, 4094
        jg objtool_LBB2_356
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
        mov r15b, 1
        test r11d, r11d
        jne objtool_LBB2_356
        cmp r9, r12
        je objtool_LBB2_356
        mov byte[r9 + rcx], 0
        inc r9
        mov qword[rdx + 8*rbx], r8
        inc rbx
        mov r12, r9
        jmp objtool_LBB2_2
objtool_LBB2_23:
        test ebx, ebx
        js objtool_LBB2_349
objtool_LBB2_24:
        mov dword[rbp - 72], esi
        mov dword[lane_width], 1
        lea rdx, [paths]
        lea rax, [objtool_L_str_81]
        mov qword[rbp - 248], rax
        lea rsi, [files]
        xor r14d, r14d
        mov dword[rbp - 192], 0
        mov dword[rbp - 156], 0
        xor r13d, r13d
objtool_LBB2_25:
        cmp r14d, ebx
        jge objtool_LBB2_344
        movsxd rax, r14d
        mov r12, qword[rdx + 8*rax]
        test r13d, r13d
        jne objtool_LBB2_30
        cmp byte[r12], 45
        jne objtool_LBB2_30
        mov rdi, r12
        lea rsi, [objtool_L_str_11]
        call same
        test eax, eax
        je objtool_LBB2_32
        push 1
        pop r13
        jmp objtool_LBB2_41
objtool_LBB2_30:
        movsxd rax, dword[file_count]
        lea ecx, [rax + 1]
        mov dword[file_count], ecx
        mov qword[rsi + 8*rax], r12
objtool_LBB2_31:
        inc r14d
        jmp objtool_LBB2_25
objtool_LBB2_32:
        mov rdi, r12
        lea rsi, [objtool_L_str_12]
        call same
        test eax, eax
        jne objtool_LBB2_357
        mov rdi, r12
        lea rsi, [objtool_L_str_13]
        call same
        test eax, eax
        jne objtool_LBB2_357
        mov rdi, r12
        lea rsi, [objtool_L_str_14]
        call same
        mov r15b, 1
        test eax, eax
        jne objtool_LBB2_358
        mov rdi, r12
        lea rsi, [objtool_L_str_15]
        call same
        test eax, eax
        jne objtool_LBB2_358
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
        xor r13d, r13d
objtool_LBB2_41:
        lea rdx, [paths]
        lea rsi, [files]
        jmp objtool_LBB2_31
objtool_LBB2_42:
        cmp dword[rbp - 72], 0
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
        xor r13d, r13d
        mov byte[unused], r13b
        mov byte[debug], r13b
        mov byte[all], r13b
        mov byte[debug_only], r13b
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
        cmp dword[rbp - 72], 0
        je objtool_LBB2_58
objtool_LBB2_56:
        mov rdi, r12
        lea rsi, [objtool_L_str_26]
        call same
        test eax, eax
        je objtool_LBB2_59
        and dword[dwo], 0
        mov byte[debug_only], 1
        xor r13d, r13d
        mov byte[unused], r13b
        mov byte[debug], r13b
        mov byte[all], r13b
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
        cmp dword[rbp - 72], 0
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
        movzx r13d, byte[r12 + 1]
        cmp r13d, 45
        je objtool_LBB2_105
        test r13d, r13d
        je objtool_LBB2_360
        add r12, 2
        mov qword[rbp - 64], r12
objtool_LBB2_80:
        cmp r13b, 68
        je objtool_LBB2_94
        movzx eax, r13b
        cmp eax, 83
        je objtool_LBB2_97
        cmp eax, 85
        je objtool_LBB2_95
        cmp eax, 88
        je objtool_LBB2_91
        mov qword[rbp - 48], rax
        cmp eax, 118
        je objtool_LBB2_92
        cmp dword[rbp - 48], 119
        je objtool_LBB2_93
        cmp dword[rbp - 48], 120
        je objtool_LBB2_96
        cmp dword[rbp - 48], 0
        je objtool_LBB2_40
        cmp dword[rbp - 72], 0
        je objtool_LBB2_99
        cmp r13b, 115
        jne objtool_LBB2_99
        mov byte[all], 1
        jmp objtool_LBB2_102
objtool_LBB2_91:
        mov byte[temporary], 1
        jmp objtool_LBB2_104
objtool_LBB2_92:
        mov byte[verbose], 1
        jmp objtool_LBB2_104
objtool_LBB2_93:
        mov byte[wildcard], 1
        jmp objtool_LBB2_104
objtool_LBB2_94:
        mov byte[deterministic], 1
        jmp objtool_LBB2_104
objtool_LBB2_95:
        mov byte[deterministic], 0
        jmp objtool_LBB2_104
objtool_LBB2_96:
        mov byte[locals], 1
        jmp objtool_LBB2_104
objtool_LBB2_97:
        and dword[dwo], 0
        mov byte[debug_only], 0
        cmp dword[rbp - 72], 0
        je objtool_LBB2_103
        mov byte[debug], 1
        jmp objtool_LBB2_104
objtool_LBB2_99:
        mov rax, qword[rbp - 48]
        add eax, -66
        cmp eax, 45
        ja objtool_LBB2_167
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
        mov rax, qword[rbp - 64]
        mov r13b, byte[rax]
        inc rax
        mov qword[rbp - 64], rax
        jmp objtool_LBB2_80
objtool_LBB2_105:
        mov rdi, r12
        push 61
        pop rsi
        call split
        mov qword[rbp - 64], rax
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
        je objtool_LBB2_245
objtool_LBB2_112:
        cmp qword[rbp - 64], 0
        jne objtool_LBB2_117
        jmp objtool_LBB2_115
objtool_LBB2_113:
        mov rcx, 36283883795073
        bt rcx, rax
        jae objtool_LBB2_167
objtool_LBB2_114:
        mov rax, qword[rbp - 64]
        mov al, byte[rax]
        test al, al
        jne objtool_LBB2_118
objtool_LBB2_115:
        inc r14d
        xor r13d, r13d
        cmp r14d, ebx
        jge objtool_LBB2_360
        movsxd rax, r14d
        lea rcx, [paths]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 64], rax
        test rax, rax
        je objtool_LBB2_360
objtool_LBB2_117:
        mov rax, qword[rbp - 64]
        mov al, byte[rax]
objtool_LBB2_118:
        xor r13d, r13d
        test al, al
        jne objtool_LBB2_120
        mov rcx, qword[rbp - 48]
        add ecx, -261
        cmp ecx, -2
        jb objtool_LBB2_360
objtool_LBB2_120:
        cmp dword[rbp - 48], 270
        je objtool_LBB2_124
        cmp dword[rbp - 48], 79
        je objtool_LBB2_127
        cmp dword[rbp - 48], 73
        jne objtool_LBB2_128
        mov rdi, qword[rbp - 64]
        call format_code
        mov dword[input_format], eax
        jmp objtool_LBB2_178
objtool_LBB2_124:
        cmp al, 45
        je objtool_LBB2_360
        mov rdi, qword[rbp - 64]
        lea rsi, [start_address]
        call symbol_value
        test eax, eax
        je objtool_LBB2_360
        mov byte[start_set], 1
        jmp objtool_LBB2_178
objtool_LBB2_127:
        mov rdi, qword[rbp - 64]
        call format_code
        mov dword[output_format], eax
        jmp objtool_LBB2_178
objtool_LBB2_128:
        mov rcx, qword[rbp - 48]
        add ecx, -267
        cmp ecx, 2
        ja objtool_LBB2_136
        xor edx, edx
        mov rcx, qword[rbp - 48]
        cmp ecx, 269
        sete dl
        xor edx, 3
        cmp ecx, 268
        push 1
        pop rcx
        cmove edx, ecx
        mov dword[rbp - 88], edx
        mov r13, qword[rbp - 64]
        xor ecx, ecx
objtool_LBB2_130:
        cmp al, 43
        je objtool_LBB2_134
        movzx eax, al
        cmp eax, 45
        je objtool_LBB2_134
        test eax, eax
        je objtool_LBB2_142
        cmp eax, 61
        jne objtool_LBB2_135
        jmp objtool_LBB2_143
objtool_LBB2_134:
        mov rcx, r13
objtool_LBB2_135:
        mov al, byte[r13 + 1]
        inc r13
        jmp objtool_LBB2_130
objtool_LBB2_136:
        mov rcx, qword[rbp - 48]
        add ecx, -265
        cmp ecx, 1
        ja objtool_LBB2_158
        cmp al, 45
        jne objtool_LBB2_139
        cmp dword[rbp - 48], 266
        je objtool_LBB2_852
objtool_LBB2_139:
        mov rdi, qword[rbp - 64]
        lea rsi, [rbp - 336]
        call symbol_value
        test eax, eax
        je objtool_LBB2_852
        mov byte[padding], 1
        mov r12, qword[rbp - 336]
        cmp dword[rbp - 48], 266
        jne objtool_LBB2_170
        mov qword[pad_to], r12
        jmp objtool_LBB2_178
objtool_LBB2_142:
        mov r13, rcx
objtool_LBB2_143:
        test r13, r13
        je objtool_LBB2_850
        cmp r13, qword[rbp - 64]
        je objtool_LBB2_850
        movzx eax, byte[r13 + 1]
        cmp eax, 43
        je objtool_LBB2_850
        cmp eax, 45
        je objtool_LBB2_850
        cmp byte[r13], 61
        je objtool_LBB2_150
        movzx eax, byte[r13 - 1]
        cmp eax, 43
        je objtool_LBB2_850
        cmp eax, 45
        je objtool_LBB2_850
objtool_LBB2_150:
        lea rdi, [r13 + 1]
        lea rsi, [rbp - 336]
        call symbol_value
        test eax, eax
        je objtool_LBB2_850
        mov al, byte[r13]
        mov byte[rbp - 104], al
        mov byte[r13], 0
        mov eax, dword[address_count]
        xor ecx, ecx
        mov qword[rbp - 56], rcx
        test eax, eax
        mov ecx, 0
        mov qword[rbp - 96], rax
        cmovg ecx, eax
        mov qword[rbp - 80], rcx
        lea r13, [addresses]
        lea r12, [addresses+17]
        xor eax, eax
        mov qword[rbp - 48], rax
objtool_LBB2_152:
        mov rax, qword[rbp - 80]
        cmp rax, qword[rbp - 48]
        je objtool_LBB2_176
        mov rsi, qword[r12 - 17]
        mov rdi, qword[rbp - 64]
        call same
        test eax, eax
        je objtool_LBB2_157
        movzx eax, byte[r12]
        test dword[rbp - 88], eax
        je objtool_LBB2_157
        cmp byte[rbp - 104], 61
        sete cl
        cmp byte[r12 - 1], 61
        setne dl
        cmp cl, dl
        je objtool_LBB2_847
        cmp dword[rbp - 88], eax
        je objtool_LBB2_173
objtool_LBB2_157:
        inc qword[rbp - 48]
        add r12, 24
        add r13, 24
        mov rax, qword[rbp - 56]
        inc eax
        mov qword[rbp - 56], rax
        jmp objtool_LBB2_152
objtool_LBB2_158:
        mov rcx, qword[rbp - 48]
        add ecx, -263
        cmp ecx, 2
        jb objtool_LBB2_161
        cmp dword[rbp - 48], 105
        je objtool_LBB2_161
        cmp dword[rbp - 48], 98
        jne objtool_LBB2_188
objtool_LBB2_161:
        xor ecx, ecx
        cmp al, 43
        sete cl
        mov rax, qword[rbp - 64]
        mov al, byte[rax + rcx]
        test al, al
        je objtool_LBB2_845
        mov rdx, qword[rbp - 64]
        lea rsi, [rdx + rcx]
        inc rsi
        xor ecx, ecx
objtool_LBB2_163:
        test al, al
        je objtool_LBB2_180
        movsx edx, al
        lea edi, [rdx - 48]
        cmp edi, 9
        ja objtool_LBB2_845
        mov eax, -2147483601
        sub eax, edx
        xor edx, edx
        push 10
        pop r8
        div r8d
        cmp ecx, eax
        ja objtool_LBB2_845
        imul ecx, ecx, 10
        add ecx, edi
        mov al, byte[rsi]
        inc rsi
        jmp objtool_LBB2_163
objtool_LBB2_167:
        cmp dword[rbp - 72], 0
        jne objtool_LBB2_853
        movzx eax, r13b
        add eax, -71
        cmp eax, 34
        ja objtool_LBB2_853
        mov rcx, 17314152481
        bt rcx, rax
        jb objtool_LBB2_114
        jmp objtool_LBB2_853
objtool_LBB2_170:
        cmp r12, 256
        jb objtool_LBB2_172
        lea rdi, [objtool_L_str_80]
        call print
objtool_LBB2_172:
        mov byte[gap_set], 1
        mov byte[gap_byte], r12b
        jmp objtool_LBB2_178
objtool_LBB2_173:
        mov rax, qword[rbp - 96]
        dec eax
        mov dword[address_count], eax
        mov rcx, qword[rbp - 56]
        cmp ecx, eax
        mov qword[rbp - 96], rax
        cmovle ecx, eax
objtool_LBB2_174:
        cmp qword[rbp - 48], rcx
        je objtool_LBB2_176
        mov rax, qword[r13 + 40]
        mov qword[r13 + 16], rax
        movups xmm0, dqword[r13 + 24]
        movups dqword[r13], xmm0
        add r13, 24
        dec rcx
        jmp objtool_LBB2_174
objtool_LBB2_176:
        cmp dword[rbp - 96], 128
        je objtool_LBB2_850
        mov rcx, qword[rbp - 96]
        lea eax, [rcx + 1]
        mov dword[address_count], eax
        movsxd rax, ecx
        imul rax, rax, 24
        mov rcx, qword[rbp - 336]
        lea rdx, [addresses]
        mov rsi, qword[rbp - 64]
        mov qword[rax + rdx], rsi
        mov qword[rax + rdx + 8], rcx
        mov cl, byte[rbp - 104]
        mov byte[rax + rdx + 16], cl
        mov ecx, dword[rbp - 88]
        mov byte[rax + rdx + 17], cl
        mov byte[rax + rdx + 18], 0
objtool_LBB2_178:
        xor r13d, r13d
        cmp dword[input_format], 0
        js objtool_LBB2_360
        cmp dword[output_format], 0
        lea rdx, [paths]
        lea rsi, [files]
        jns objtool_LBB2_31
        jmp objtool_LBB2_360
objtool_LBB2_180:
        cmp dword[rbp - 48], 98
        je objtool_LBB2_182
        test ecx, ecx
        je objtool_LBB2_845
objtool_LBB2_182:
        cmp dword[rbp - 48], 263
        jne objtool_LBB2_184
        mov eax, ecx
        and eax, 1
        jne objtool_LBB2_846
objtool_LBB2_184:
        cmp dword[rbp - 48], 263
        je objtool_LBB2_196
        cmp dword[rbp - 48], 98
        je objtool_LBB2_242
        cmp dword[rbp - 48], 105
        jne objtool_LBB2_243
        mov dword[stride], ecx
        jmp objtool_LBB2_178
objtool_LBB2_188:
        cmp dword[rbp - 48], 271
        jb objtool_LBB2_197
        mov eax, dword[map_count]
        cmp rax, 128
        je objtool_LBB2_360
        mov rcx, qword[rbp - 48]
        add ecx, -271
        mov qword[rbp - 48], rcx
        mov ecx, dword[map_size]
        mov edx, 65536
        sub edx, ecx
        mov rsi, rcx
        lea rcx, [map_text]
        add rsi, rcx
        add rsi, rax
        mov rdi, qword[rbp - 64]
        mov qword[rbp - 56], rsi
        call load_bounded
        test rax, rax
        js objtool_LBB2_854
        cmp dword[rbp - 48], 6
        je objtool_LBB2_193
        test rax, rax
        je objtool_LBB2_854
objtool_LBB2_193:
        mov ecx, dword[map_count]
        lea edx, [rcx + 1]
        mov dword[map_count], edx
        lea rdx, [map_files]
        mov rsi, qword[rbp - 64]
        mov qword[rdx + 8*rcx], rsi
        add dword[map_size], eax
        mov rsi, qword[rbp - 56]
        lea rcx, [rsi + rax]
        mov qword[rbp - 88], rcx
        mov byte[rsi + rax], 0
        cmp dword[rbp - 48], 6
        lea rcx, [objtool_L_str_101]
        lea rdx, [objtool_L_str_100]
        cmove rcx, rdx
        mov qword[option_error], rcx
        mov rcx, rsi
objtool_LBB2_194:
        cmp rcx, qword[rbp - 88]
        jae objtool_LBB2_220
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne objtool_LBB2_194
        jmp objtool_LBB2_360
objtool_LBB2_196:
        mov dword[reverse_group], ecx
        jmp objtool_LBB2_178
objtool_LBB2_197:
        cmp dword[rbp - 48], 66
        je objtool_LBB2_271
        cmp dword[rbp - 48], 71
        je objtool_LBB2_273
        cmp dword[rbp - 48], 75
        je objtool_LBB2_274
        cmp dword[rbp - 48], 76
        je objtool_LBB2_275
        cmp dword[rbp - 48], 78
        je objtool_LBB2_276
        push 1
        pop rdi
        cmp dword[rbp - 48], 82
        je objtool_LBB2_291
        cmp dword[rbp - 48], 87
        je objtool_LBB2_277
        cmp dword[rbp - 48], 97
        je objtool_LBB2_278
        cmp dword[rbp - 48], 102
        je objtool_LBB2_279
        cmp dword[rbp - 48], 106
        je objtool_LBB2_280
        cmp dword[rbp - 48], 110
        je objtool_LBB2_281
        cmp dword[rbp - 48], 111
        je objtool_LBB2_282
        cmp dword[rbp - 48], 112
        je objtool_LBB2_285
        cmp dword[rbp - 48], 114
        je objtool_LBB2_286
        cmp dword[rbp - 48], 117
        je objtool_LBB2_287
        cmp dword[rbp - 48], 256
        je objtool_LBB2_288
        cmp dword[rbp - 48], 257
        je objtool_LBB2_289
        cmp dword[rbp - 48], 262
        je objtool_LBB2_293
        cmp dword[rbp - 48], 259
        je objtool_LBB2_300
        cmp dword[rbp - 48], 260
        je objtool_LBB2_301
        cmp dword[rbp - 48], 261
        je objtool_LBB2_302
        cmp dword[rbp - 48], 258
        jne objtool_LBB2_360
        mov rdi, qword[rbp - 64]
        mov qword[symbol_prefix], rdi
        call length
        mov dword[prefix_len], eax
        jmp objtool_LBB2_178
objtool_LBB2_220:
        cmp rax, 3
        jl objtool_LBB2_222
        mov r12, qword[rbp - 56]
        mov rdi, r12
        lea rsi, [objtool_L_str_102]
        call starts
        xor ecx, ecx
        test eax, eax
        setne cl
        lea rax, [rcx + 2*rcx]
        add r12, rax
        mov qword[rbp - 56], r12
objtool_LBB2_222:
        push 1
        pop rax
        mov dword[rbp - 104], eax
objtool_LBB2_223:
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 56], rax
        jae objtool_LBB2_244
        mov rax, qword[rbp - 56]
        mov qword[rbp - 232], rax
objtool_LBB2_225:
        mov rax, qword[rbp - 88]
        cmp qword[rbp - 56], rax
        jae objtool_LBB2_232
        mov rax, qword[rbp - 56]
        movzx ecx, byte[rax]
        cmp ecx, 10
        je objtool_LBB2_229
        cmp ecx, 13
        je objtool_LBB2_229
        inc qword[rbp - 56]
        jmp objtool_LBB2_225
objtool_LBB2_229:
        mov rdx, qword[rbp - 56]
        lea rax, [rdx + 1]
        mov byte[rdx], 0
        cmp rax, qword[rbp - 88]
        jae objtool_LBB2_231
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
        jmp objtool_LBB2_232
objtool_LBB2_231:
        mov qword[rbp - 56], rax
objtool_LBB2_232:
        mov rdi, qword[rbp - 232]
        push 35
        pop rsi
        call split
        lea rdi, [rbp - 232]
        call map_field
        mov qword[rbp - 80], rax
        cmp byte[rax], 0
        je objtool_LBB2_241
        lea rdi, [rbp - 232]
        call map_field
        mov r12, rax
        cmp dword[rbp - 48], 6
        jne objtool_LBB2_236
        lea rdi, [rbp - 232]
        call map_field
        cmp byte[rax], 0
        jne objtool_LBB2_360
        mov rdi, qword[rbp - 80]
        mov rsi, r12
        call rename_pair
        test eax, eax
        jne objtool_LBB2_241
        jmp objtool_LBB2_360
objtool_LBB2_236:
        cmp byte[r12], 0
        je objtool_LBB2_240
        mov byte[rbp - 325], 0
        lea r12, [rbp - 325]
        mov ecx, dword[rbp - 104]
objtool_LBB2_238:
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
        ja objtool_LBB2_238
        lea rdi, [objtool_L_str_103]
        call print
        mov rdi, qword[rbp - 64]
        call print
        lea rdi, [objtool_L_str_104]
        call print
        mov rdi, r12
        call print
        lea rdi, [objtool_L_str_105]
        call print
objtool_LBB2_240:
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 80]
        call rule
        test eax, eax
        je objtool_LBB2_855
objtool_LBB2_241:
        inc dword[rbp - 104]
        jmp objtool_LBB2_223
objtool_LBB2_242:
        mov dword[lane], ecx
        push 1
        pop rax
        mov dword[rbp - 156], eax
        jmp objtool_LBB2_178
objtool_LBB2_243:
        mov dword[lane_width], ecx
        push 1
        pop rax
        mov dword[rbp - 192], eax
        jmp objtool_LBB2_178
objtool_LBB2_244:
        and qword[option_error], 0
        jmp objtool_LBB2_178
objtool_LBB2_245:
        cmp dword[rbp - 72], 0
        je objtool_LBB2_306
objtool_LBB2_246:
        mov rdi, r12
        lea rsi, [objtool_L_str_54]
        call same
        push 114
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_55]
        call same
        push 102
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_56]
        call same
        push 110
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        xor r13d, r13d
        cmp dword[rbp - 72], 0
        jne objtool_LBB2_360
        mov rdi, r12
        lea rsi, [objtool_L_str_57]
        call same
        mov ecx, 277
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
        mov ecx, 276
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_60]
        call same
        mov ecx, 282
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
        mov ecx, 281
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_65]
        call same
        mov ecx, 258
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_66]
        call same
        mov ecx, 259
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_67]
        call same
        mov ecx, 260
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_68]
        call same
        push 76
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_69]
        call same
        mov ecx, 256
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_70]
        call same
        push 71
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_71]
        call same
        push 87
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_72]
        call same
        mov ecx, 257
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_73]
        call same
        push 97
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_74]
        call same
        mov ecx, 262
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_75]
        call same
        mov ecx, 261
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_76]
        call same
        push 117
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_77]
        call same
        push 112
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        jmp objtool_LBB2_360
objtool_LBB2_271:
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_85]
        call same
        test eax, eax
        jne objtool_LBB2_178
        mov rdi, qword[rbp - 64]
        lea rsi, [objtool_L_str_86]
        call same
        jmp objtool_LBB2_292
objtool_LBB2_273:
        push 9
        jmp objtool_LBB2_290
objtool_LBB2_274:
        push 5
        jmp objtool_LBB2_290
objtool_LBB2_275:
        push 7
        jmp objtool_LBB2_290
objtool_LBB2_276:
        push 4
        jmp objtool_LBB2_290
objtool_LBB2_277:
        push 10
        jmp objtool_LBB2_290
objtool_LBB2_278:
        push 12
        jmp objtool_LBB2_290
objtool_LBB2_279:
        push 3
        jmp objtool_LBB2_290
objtool_LBB2_280:
        xor edi, edi
        jmp objtool_LBB2_291
objtool_LBB2_281:
        push 6
        jmp objtool_LBB2_290
objtool_LBB2_282:
        cmp dword[rbp - 72], 0
        je objtool_LBB2_360
        cmp qword[output_path], 0
        jne objtool_LBB2_360
        mov rax, qword[rbp - 64]
        mov qword[output_path], rax
        jmp objtool_LBB2_178
objtool_LBB2_285:
        push 14
        jmp objtool_LBB2_290
objtool_LBB2_286:
        push 2
        jmp objtool_LBB2_290
objtool_LBB2_287:
        push 13
        jmp objtool_LBB2_290
objtool_LBB2_288:
        push 8
        jmp objtool_LBB2_290
objtool_LBB2_289:
        push 11
objtool_LBB2_290:
        pop rdi
objtool_LBB2_291:
        mov rsi, qword[rbp - 64]
        call rule
objtool_LBB2_292:
        test eax, eax
        jne objtool_LBB2_178
        jmp objtool_LBB2_360
objtool_LBB2_293:
        mov rdi, qword[rbp - 64]
        push 61
        pop rsi
        call split
        mov qword[rbp - 56], rax
        test rax, rax
        je objtool_LBB2_857
        mov rax, qword[rbp - 64]
        cmp byte[rax], 0
        je objtool_LBB2_857
        mov rax, qword[rbp - 56]
        cmp byte[rax], 0
        je objtool_LBB2_857
        mov eax, dword[add_count]
        cmp eax, 128
        je objtool_LBB2_857
        imul r13, rax, 48
        add r13, 48
        xor ecx, ecx
objtool_LBB2_298:
        lea r12, [rcx + 48]
        cmp r13, r12
        je objtool_LBB2_318
        lea rax, [additions]
        mov rsi, qword[rcx + rax]
        mov rdi, qword[rbp - 64]
        call same
        mov rcx, r12
        test eax, eax
        je objtool_LBB2_298
        jmp objtool_LBB2_856
objtool_LBB2_300:
        mov rax, qword[rbp - 64]
        mov qword[section_prefix], rax
        jmp objtool_LBB2_178
objtool_LBB2_301:
        mov rax, qword[rbp - 64]
        mov qword[alloc_prefix], rax
        jmp objtool_LBB2_178
objtool_LBB2_302:
        movsxd r12, dword[rule_count]
        cmp r12, 128
        je objtool_LBB2_360
        push 12
        pop rdi
        lea rsi, [objtool_L_str_84]
        call find_rule
        test rax, rax
        jne objtool_LBB2_360
        push 13
        pop rdi
        lea rsi, [objtool_L_str_84]
        call find_rule
        test rax, rax
        jne objtool_LBB2_360
        imul rax, r12, 48
        lea rdx, [rules]
        mov dword[rax + rdx], 12
        lea rcx, [objtool_L_str_84]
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
        jmp objtool_LBB2_178
objtool_LBB2_306:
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
        mov ecx, 270
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_45]
        call same
        mov ecx, 267
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_46]
        call same
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_47]
        call same
        mov ecx, 268
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_48]
        call same
        mov ecx, 269
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_49]
        call same
        mov ecx, 263
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_50]
        call same
        push 98
        pop rcx
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_51]
        call same
        mov ecx, 264
        mov qword[rbp - 48], rcx
        test eax, eax
        jne objtool_LBB2_112
        mov rdi, r12
        lea rsi, [objtool_L_str_52]
        call same
        test eax, eax
        je objtool_LBB2_246
        mov rcx, qword[rbp - 64]
        test rcx, rcx
        lea rax, [objtool_L_str_53]
        cmove rcx, rax
        mov qword[rbp - 64], rcx
        push 105
        pop rax
        mov qword[rbp - 48], rax
        jmp objtool_LBB2_117
objtool_LBB2_318:
        mov r12, qword[rbp - 56]
        mov rdi, r12
        push 44
        pop rsi
        call split
        mov qword[rbp - 48], rax
        mov rdi, r12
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
        je objtool_LBB2_321
        mov rcx, qword[rbp - 56]
        cmp byte[rcx], 0
        je objtool_LBB2_857
        mov rcx, qword[rbp - 56]
        mov qword[rbp - 328], rcx
        mov qword[rbp - 56], rax
objtool_LBB2_321:
        mov rdi, qword[rbp - 56]
        lea rsi, [rbp - 312]
        call symbol_value
        test eax, eax
        je objtool_LBB2_857
        xor r13d, r13d
        mov rax, qword[rbp - 48]
        neg rax
        mov eax, 0
        sbb eax, eax
        or eax, 1
        mov dword[rbp - 64], eax
        mov rax, qword[rbp - 320]
        mov qword[rbp - 56], rax
objtool_LBB2_323:
        mov eax, dword[rbp - 64]
objtool_LBB2_324:
        mov dword[rbp - 64], eax
        mov r12, qword[rbp - 48]
        mov ecx, r13d
objtool_LBB2_325:
        mov r13d, ecx
        test r12, r12
        je objtool_LBB2_343
        mov rdi, r12
        push 44
        pop rsi
        call split
        mov qword[rbp - 48], rax
        mov rdi, r12
        lea rsi, [objtool_L_str_110]
        call same
        test eax, eax
        jne objtool_LBB2_335
        mov rdi, r12
        lea rsi, [objtool_L_str_111]
        call same
        test eax, eax
        jne objtool_LBB2_334
        mov rdi, r12
        lea rsi, [objtool_L_str_112]
        call same
        test eax, eax
        jne objtool_LBB2_334
        mov rdi, r12
        lea rsi, [objtool_L_str_113]
        call same
        test eax, eax
        jne objtool_LBB2_336
        mov rdi, r12
        lea rsi, [objtool_L_str_114]
        call same
        push 2
        pop rcx
        test eax, eax
        jne objtool_LBB2_332
        mov rdi, r12
        lea rsi, [objtool_L_str_115]
        call same
        push 1
        pop rcx
        test eax, eax
        je objtool_LBB2_340
objtool_LBB2_332:
        mov r12, qword[rbp - 48]
        test r13d, r13d
        je objtool_LBB2_325
        mov r12, qword[rbp - 48]
        cmp r13d, ecx
        je objtool_LBB2_325
        jmp objtool_LBB2_857
objtool_LBB2_334:
        push 1
        jmp objtool_LBB2_337
objtool_LBB2_335:
        xor eax, eax
        jmp objtool_LBB2_338
objtool_LBB2_336:
        push 2
objtool_LBB2_337:
        pop rax
objtool_LBB2_338:
        cmp dword[rbp - 64], 0
        js objtool_LBB2_324
        cmp dword[rbp - 64], eax
        je objtool_LBB2_324
        jmp objtool_LBB2_857
objtool_LBB2_340:
        mov rdi, r12
        lea rsi, [objtool_L_str_116]
        call starts
        test eax, eax
        je objtool_LBB2_857
        cmp byte[r12 + 7], 0
        je objtool_LBB2_857
        add r12, 7
        cmp qword[rbp - 56], 0
        mov qword[rbp - 56], r12
        je objtool_LBB2_323
        jmp objtool_LBB2_857
objtool_LBB2_343:
        mov rax, qword[rbp - 56]
        mov qword[rbp - 320], rax
        mov ecx, dword[rbp - 64]
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        shl ecx, 4
        or ecx, r13d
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
        jmp objtool_LBB2_178
objtool_LBB2_344:
        mov ecx, dword[output_format]
        xor edx, edx
        cmp ecx, 4
        sete dl
        mov eax, dword[input_format]
        xor edi, edi
        cmp eax, 4
        sete dil
        mov dword[hex_output], edx
        mov dword[hex_input], edi
        mov r15b, 1
        mov esi, dword[rbp - 72]
        test esi, esi
        je objtool_LBB2_346
        xor r13d, r13d
        or dl, dil
        jne objtool_LBB2_361
objtool_LBB2_346:
        mov dl, byte[start_set]
        cmp ecx, 4
        je objtool_LBB2_350
        test dl, 1
        je objtool_LBB2_350
        lea rax, [objtool_L_str_87]
        jmp objtool_LBB2_826
objtool_LBB2_349:
        xor r13d, r13d
        mov r15b, 1
        jmp objtool_LBB2_361
objtool_LBB2_350:
        cmp eax, 4
        jne objtool_LBB2_786
        cmp ecx, 1
        jne objtool_LBB2_355
        cmp dword[rule_count], 0
        jne objtool_LBB2_355
        cmp dword[address_count], 0
        jne objtool_LBB2_355
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        setne al
        or al, byte[elf_rules]
        or al, byte[debug_only]
        cmp dword[dwo], 0
        setne cl
        or dl, cl
        or dl, al
        test dl, 1
        je objtool_LBB2_797
objtool_LBB2_355:
        lea rax, [objtool_L_str_88]
        jmp objtool_LBB2_826
objtool_LBB2_356:
        mov ebx, eax
        jmp objtool_LBB2_361
objtool_LBB2_357:
        xor r15d, r15d
        push 2
        jmp objtool_LBB2_359
objtool_LBB2_358:
        push 3
objtool_LBB2_359:
        pop r13
objtool_LBB2_360:
        mov esi, dword[rbp - 72]
objtool_LBB2_361:
        test esi, esi
        lea rax, [objtool_L_str_1]
        lea rdi, [objtool_L_str]
        cmove rdi, rax
        cmp qword[option_error], 0
        jne objtool_LBB2_828
        cmp r13d, 1
        je objtool_LBB2_365
        cmp r13d, 3
        jne objtool_LBB2_784
        call print
        lea rdi, [objtool_L_str_4]
        call print
        xor eax, eax
        jmp objtool_LBB2_785
objtool_LBB2_365:
        mov qword[rbp - 248], rdi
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
        je objtool_LBB2_795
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
        je objtool_LBB2_368
        movzx ecx, byte[editing]
        shl ecx, 26
        add rax, rcx
        mov qword[name_buffer], rax
        mov edx, dword[prefix_len]
        mov rdi, rax
        call memcpy
objtool_LBB2_368:
        lea r13, [files]
        lea r15, [rules]
        xor r12d, r12d
        xor eax, eax
        mov qword[rbp - 216], rax
objtool_LBB2_369:
        movsxd rax, dword[file_count]
        cmp r12, rax
        jge objtool_LBB2_788
        mov qword[rbp - 72], r12
        mov r12, qword[r13 + 8*r12]
        mov r14, qword[output_path]
        test r14, r14
        cmove r14, r12
        and dword[name_conflict], 0
        and qword[transform_error], 0
        mov rsi, qword[source_bytes]
        mov rdi, r12
        mov edx, 67108864
        call snapshot
        lea rbx, [objtool_L_str_124]
        test rax, rax
        js objtool_LBB2_699
        mov dword[input_size], eax
        call dump_only
        test eax, eax
        setne al
        cmp qword[output_path], 0
        sete cl
        and cl, al
        mov byte[rbp - 156], cl
        cmp byte[editing], 0
        jne objtool_LBB2_474
        cmp dword[dumps], 0
        jne objtool_LBB2_474
        cmp dword[map_count], 0
        jne objtool_LBB2_474
objtool_LBB2_374:
        cmp byte[verbose], 1
        jne objtool_LBB2_376
        lea rdi, [objtool_L_str_127]
        call print
        mov rdi, r12
        call print
        lea rdi, [objtool_L_str_128]
        call print
        mov rdi, r14
        call print
        lea rdi, [objtool_L_str_3]
        call print
objtool_LBB2_376:
        cmp dword[input_format], 1
        je objtool_LBB2_496
        mov r13d, dword[input_size]
        cmp r13d, 8
        jb objtool_LBB2_496
        mov rbx, qword[source_bytes]
        mov rdi, rbx
        lea rsi, [objtool_L_str_129]
        call starts
        test eax, eax
        je objtool_LBB2_496
        mov qword[rbp - 64], rbx
        mov qword[rbp - 192], r14
        cmp dword[dumps], 0
        lea rax, [objtool_L_str_133]
        jne objtool_LBB2_685
        cmp dword[output_format], 1
        lea rax, [objtool_L_str_134]
        je objtool_LBB2_685
        and qword[archive+16], 0
        xorps xmm0, xmm0
        movups dqword[archive], xmm0
        movups dqword[archive+32], xmm0
        and dword[archive+72], 0
        and qword[archive+64], 0
        movaps xmm0, dqword[objtool_LCPI2_0]
        movups dqword[archive+48], xmm0
        xor eax, eax
        mov qword[rbp - 96], rax
        mov ecx, dword[archive+24]
        xor eax, eax
        mov qword[rbp - 112], rax
        mov dword[rbp - 176], 0
        mov dword[rbp - 120], 0
        mov dword[rbp - 80], 0
        xor eax, eax
        mov qword[rbp - 88], rax
        xor eax, eax
        mov qword[rbp - 152], rax
        push 4
        pop rax
        mov dword[rbp - 104], eax
        push 8
        pop rax
        mov r15d, eax
objtool_LBB2_382:
        mov ebx, r13d
        sub ebx, r15d
        mov qword[rbp - 56], rcx
        jbe objtool_LBB2_534
        mov qword[rbp - 48], r15
        cmp ebx, 60
        jb objtool_LBB2_684
        mov r12d, dword[rbp - 48]
        add r12, qword[rbp - 64]
        cmp byte[r12 + 58], 96
        jne objtool_LBB2_684
        cmp byte[r12 + 59], 10
        jne objtool_LBB2_684
        lea rdi, [r12 + 16]
        push 12
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_684
        lea rdi, [r12 + 28]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_684
        lea rdi, [r12 + 34]
        push 6
        pop rsi
        push 10
        pop rdx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_684
        lea rdi, [r12 + 40]
        push 8
        pop rdx
        mov esi, edx
        xor ecx, ecx
        call ar_number
        test eax, eax
        je objtool_LBB2_684
        lea rdi, [r12 + 48]
        push 10
        pop rdx
        mov esi, edx
        lea rcx, [rbp - 140]
        call ar_number
        test eax, eax
        je objtool_LBB2_684
        mov esi, dword[rbp - 140]
        mov eax, esi
        and eax, 1
        lea edx, [rax + rsi]
        add ebx, -60
        cmp edx, ebx
        ja objtool_LBB2_684
        lea rdi, [r12 + 60]
        test eax, eax
        je objtool_LBB2_394
        cmp byte[rdi + rsi], 10
        jne objtool_LBB2_684
objtool_LBB2_394:
        lea rcx, [r12 + 59]
        push 15
        pop rax
        xor r14d, r14d
objtool_LBB2_395:
        cmp r14, 16
        je objtool_LBB2_684
        mov r15d, eax
        inc r14
        dec rax
        cmp byte[r12 + r15], 32
        je objtool_LBB2_395
        cmp r14d, 16
        jne objtool_LBB2_400
        cmp byte[r12], 47
        jne objtool_LBB2_400
        mov r15, qword[rbp - 48]
        cmp r15d, 8
        je objtool_LBB2_404
        jmp objtool_LBB2_405
objtool_LBB2_400:
        mov qword[rbp - 208], rcx
        mov qword[rbp - 136], rdi
        mov qword[rbp - 128], rsi
        mov qword[rbp - 184], rdx
        push 17
        pop rbx
        sub rbx, r14
        mov rdi, r12
        mov esi, ebx
        lea rdx, [objtool_L_str_142]
        call ar_label
        test eax, eax
        je objtool_LBB2_412
        mov r15, qword[rbp - 48]
        cmp r15d, 8
        mov rdx, qword[rbp - 184]
        mov rsi, qword[rbp - 128]
        mov rdi, qword[rbp - 136]
        jne objtool_LBB2_405
        cmp r14d, 16
        push 8
        pop rax
        je objtool_LBB2_404
        mov dword[archive+48], 8
        mov dword[rbp - 104], eax
objtool_LBB2_404:
        mov qword[archive], rdi
        mov dword[archive+24], esi
        mov rax, rdi
        mov qword[rbp - 88], rdi
        jmp objtool_LBB2_452
objtool_LBB2_405:
        cmp qword[rbp - 88], 0
        je objtool_LBB2_684
        cmp dword[rbp - 80], 0
        jne objtool_LBB2_684
        cmp dword[rbp - 104], 4
        jne objtool_LBB2_684
        cmp qword[rbp - 96], 0
        jne objtool_LBB2_684
        cmp r14d, 16
        jne objtool_LBB2_684
        mov rcx, qword[rbp - 56]
        mov eax, ecx
        and eax, 1
        add eax, ecx
        add eax, 68
        cmp dword[rbp - 48], eax
        jne objtool_LBB2_684
        mov qword[archive+8], rdi
        mov dword[archive+28], esi
        mov dword[rbp - 80], 0
        mov rax, rdi
        mov qword[rbp - 96], rdi
        mov rax, qword[rbp - 56]
        mov esi, eax
        push 4
        pop rax
        mov dword[rbp - 104], eax
objtool_LBB2_473:
        mov r15, qword[rbp - 48]
        jmp objtool_LBB2_452
objtool_LBB2_412:
        cmp r14d, 15
        mov rdx, qword[rbp - 184]
        mov rsi, qword[rbp - 128]
        mov r8, qword[rbp - 136]
        jne objtool_LBB2_423
        cmp byte[r12], 47
        jne objtool_LBB2_435
        cmp byte[r12 + 1], 47
        jne objtool_LBB2_435
        cmp qword[rbp - 152], 0
        jne objtool_LBB2_684
        cmp dword[rbp - 112], 0
        jne objtool_LBB2_684
        cmp dword[rbp - 80], 0
        jne objtool_LBB2_684
        mov qword[archive+16], r8
        mov dword[archive+32], esi
        xor eax, eax
objtool_LBB2_419:
        cmp rsi, rax
        je objtool_LBB2_457
        movzx ecx, byte[r8 + rax]
        cmp ecx, 10
        je objtool_LBB2_457
        test ecx, ecx
        je objtool_LBB2_456
        inc rax
        jmp objtool_LBB2_419
objtool_LBB2_423:
        and dword[rbp - 336], 0
        cmp ebx, 3
        jb objtool_LBB2_436
        mov rdi, r12
        lea rsi, [objtool_L_str_140]
        call starts
        test eax, eax
        je objtool_LBB2_436
        cmp qword[rbp - 152], 0
        mov r15, qword[rbp - 48]
        jne objtool_LBB2_684
        cmp qword[rbp - 88], 0
        je objtool_LBB2_428
        cmp dword[rbp - 80], 0
        je objtool_LBB2_684
objtool_LBB2_428:
        lea rdi, [r12 + 3]
        push 14
        pop rsi
        sub esi, r14d
        push 10
        pop rdx
        lea rcx, [rbp - 336]
        call ar_number
        test eax, eax
        je objtool_LBB2_684
        mov eax, dword[rbp - 336]
        mov qword[rbp - 168], rax
        test eax, eax
        je objtool_LBB2_684
        mov rax, qword[rbp - 168]
        cmp eax, dword[rbp - 128]
        ja objtool_LBB2_684
        cmp dword[rbp - 168], 272
        ja objtool_LBB2_684
        mov rax, qword[rbp - 168]
        mov rcx, qword[rbp - 128]
        mov rdx, qword[rbp - 208]
objtool_LBB2_433:
        mov r14, rax
        sub rax, 1
        jb objtool_LBB2_453
        cmp byte[rdx + r14], 0
        je objtool_LBB2_433
        jmp objtool_LBB2_454
objtool_LBB2_435:
        and dword[rbp - 336], 0
objtool_LBB2_436:
        and dword[archive+60], 0
        push 16
        pop rax
        sub rax, r14
        mov r14, rax
        cmp byte[r12 + r15], 47
        cmovne r14d, ebx
        xor eax, eax
        mov qword[rbp - 168], rax
        mov rbx, r12
        mov r15, qword[rbp - 48]
objtool_LBB2_437:
        cmp byte[r12], 47
        mov qword[rbp - 48], r14
        jne objtool_LBB2_445
        inc r12
        lea esi, [r14 - 1]
        mov rdi, r12
        push 10
        pop rdx
        lea rcx, [rbp - 232]
        call ar_number
        test eax, eax
        je objtool_LBB2_684
        mov eax, dword[rbp - 232]
        cmp eax, dword[rbp - 176]
        jae objtool_LBB2_684
        test rax, rax
        je objtool_LBB2_442
        lea ecx, [rax - 1]
        cmp dword[rbp - 120], 0
        mov rdx, qword[rbp - 152]
        movzx ecx, byte[rdx + rcx]
        mov edx, 0
        push 10
        pop rsi
        cmove edx, esi
        cmp edx, ecx
        jne objtool_LBB2_684
objtool_LBB2_442:
        mov rcx, qword[rbp - 152]
        cmp byte[rcx + rax], 32
        jb objtool_LBB2_684
objtool_LBB2_443:
        cmp dword[rbp - 112], 4096
        mov r8, qword[rbp - 48]
        je objtool_LBB2_684
        mov rcx, qword[rbp - 112]
        mov eax, ecx
        inc ecx
        mov dword[archive+36], ecx
        imul rax, rax, 36
        mov rsi, qword[rbp - 128]
        mov rdi, qword[rbp - 168]
        sub esi, edi
        lea rdx, [archive]
        mov dword[rax + rdx + 76], r15d
        mov dword[rax + rdx + 80], esi
        and dword[rax + rdx + 84], 0
        mov dword[rax + rdx + 88], edi
        mov dword[rax + rdx + 92], r8d
        and qword[rax + rdx + 96], 0
        and dword[rax + rdx + 104], 0
        and word[rax + rdx + 108], 0
        mov byte[rax + rdx + 110], 0
        mov eax, ecx
        mov qword[rbp - 112], rax
        mov rcx, qword[rbp - 56]
        jmp objtool_LBB2_451
objtool_LBB2_445:
        mov rdi, rbx
        mov esi, r14d
        call ar_name
        test eax, eax
        je objtool_LBB2_684
        mov rdi, rbx
        mov esi, r14d
        lea rdx, [objtool_L_str_143]
        call ar_label
        mov dword[rbp - 208], eax
        mov rdi, rbx
        mov esi, r14d
        lea rdx, [objtool_L_str_144]
        call ar_label
        mov r12d, eax
        mov r14b, 1
        test eax, eax
        jne objtool_LBB2_449
        mov rdi, rbx
        mov rsi, qword[rbp - 48]
        lea rdx, [objtool_L_str_145]
        call ar_label
        test eax, eax
        setne r14b
        or eax, dword[rbp - 208]
        jne objtool_LBB2_449
        mov rdi, rbx
        mov rsi, qword[rbp - 48]
        lea rdx, [objtool_L_str_146]
        call ar_label
        test eax, eax
        je objtool_LBB2_443
objtool_LBB2_449:
        cmp r15d, 8
        jne objtool_LBB2_684
        mov rsi, qword[rbp - 168]
        mov eax, esi
        mov rdx, qword[rbp - 136]
        add rdx, rax
        mov qword[archive], rdx
        mov rcx, qword[rbp - 128]
        sub ecx, esi
        mov dword[archive+24], ecx
        movzx eax, r14b
        lea eax, [4*rax + 4]
        mov dword[rbp - 80], eax
        mov dword[archive+40], eax
        mov dword[archive+56], 1
        mov dword[archive+44], esi
        or r12d, dword[rbp - 208]
        mov dword[archive+52], r12d
        mov rax, rdx
        mov qword[rbp - 88], rdx
objtool_LBB2_451:
        mov esi, ecx
        mov rdx, qword[rbp - 184]
objtool_LBB2_452:
        add r15d, edx
        add r15d, 60
        mov ecx, esi
        jmp objtool_LBB2_382
objtool_LBB2_453:
        xor r14d, r14d
objtool_LBB2_454:
        mov rbx, qword[rbp - 136]
        mov dword[archive+56], 1
        mov rax, qword[rbp - 168]
        add eax, r15d
        add eax, 60
        add ecx, r15d
        add ecx, 60
        or ecx, eax
        test cl, 7
        je objtool_LBB2_437
        and dword[archive+60], 0
        jmp objtool_LBB2_437
objtool_LBB2_456:
        mov dword[archive+68], 1
        push 1
        pop rax
        mov dword[rbp - 120], eax
objtool_LBB2_457:
        xor eax, eax
        mov qword[rbp - 112], rax
        xor ebx, ebx
        cmp dword[rbp - 120], 0
        sete bl
        mov r14d, 0
        push 10
        pop rax
        cmove r14d, eax
        neg ebx
        xor ecx, ecx
objtool_LBB2_458:
        cmp ecx, esi
        jae objtool_LBB2_472
        lea eax, [rcx + 1]
        mov edi, ecx
        cmp eax, esi
        jne objtool_LBB2_462
        mov al, byte[r8 + rdi]
        cmp al, r14b
        je objtool_LBB2_472
        cmp al, 10
        je objtool_LBB2_472
objtool_LBB2_462:
        cmp ecx, esi
        mov r15d, esi
        cmova r15d, ecx
        mov rax, rdi
objtool_LBB2_463:
        cmp rax, rsi
        jae objtool_LBB2_467
        cmp byte[r8 + rax], r14b
        je objtool_LBB2_466
        inc rax
        jmp objtool_LBB2_463
objtool_LBB2_466:
        mov r15d, eax
objtool_LBB2_467:
        cmp r15d, esi
        je objtool_LBB2_684
        cmp r15d, ecx
        je objtool_LBB2_684
        cmp dword[rbp - 120], 0
        jne objtool_LBB2_471
        lea eax, [r15 - 1]
        cmp byte[r8 + rax], 47
        jne objtool_LBB2_684
objtool_LBB2_471:
        add rdi, r8
        mov esi, ebx
        sub esi, ecx
        add esi, r15d
        call ar_name
        mov r8, qword[rbp - 136]
        mov rsi, qword[rbp - 128]
        mov rdx, qword[rbp - 184]
        add r15d, eax
        mov ecx, r15d
        test eax, eax
        jne objtool_LBB2_458
        jmp objtool_LBB2_684
objtool_LBB2_472:
        mov eax, esi
        mov dword[rbp - 176], esi
        mov rax, qword[rbp - 56]
        mov esi, eax
        mov dword[rbp - 80], 0
        mov rax, r8
        mov qword[rbp - 152], r8
        jmp objtool_LBB2_473
objtool_LBB2_474:
        mov qword[rbp - 192], r14
        cmp byte[rbp - 156], 0
        je objtool_LBB2_497
objtool_LBB2_475:
        xor ebx, ebx
objtool_LBB2_476:
        movsxd rax, dword[rule_count]
        cmp rbx, rax
        jge objtool_LBB2_505
        imul r14, rbx, 48
        cmp dword[r14 + r15], 12
        jl objtool_LBB2_495
        lea r15, [rules]
        mov rdi, qword[r14 + r15 + 16]
        lea rsi, [path_a]
        call normalize
        test eax, eax
        je objtool_LBB2_503
        cmp byte[rbp - 156], 0
        jne objtool_LBB2_481
        mov rdi, qword[rbp - 192]
        call distinct
        test eax, eax
        je objtool_LBB2_503
objtool_LBB2_481:
        lea rax, [r15 + r14]
        cmp dword[rax], 14
        jne objtool_LBB2_495
        mov rdi, r12
        call distinct
        test eax, eax
        je objtool_LBB2_504
        lea r15, [rules]
        lea rax, [r14 + r15]
        add rax, 16
        mov rdi, qword[rax]
        call writable
        test eax, eax
        je objtool_LBB2_503
        lea r14, [map_files]
        xor r15d, r15d
objtool_LBB2_485:
        mov eax, dword[map_count]
        cmp r15, rax
        jae objtool_LBB2_487
        mov rdi, qword[r14]
        call distinct
        inc r15
        add r14, 8
        test eax, eax
        jne objtool_LBB2_485
        jmp objtool_LBB2_504
objtool_LBB2_487:
        mov eax, dword[rule_count]
        lea r14, [rules+16]
        xor r15d, r15d
objtool_LBB2_488:
        movsxd rcx, eax
        cmp r15, rcx
        jge objtool_LBB2_495
        mov ecx, dword[r14 - 16]
        lea edx, [rcx - 12]
        cmp edx, 2
        jae objtool_LBB2_492
objtool_LBB2_490:
        mov rdi, qword[r14]
        call distinct
        test eax, eax
        je objtool_LBB2_504
        mov eax, dword[rule_count]
        jmp objtool_LBB2_494
objtool_LBB2_492:
        cmp ecx, 14
        jne objtool_LBB2_494
        cmp r15, rbx
        jb objtool_LBB2_490
objtool_LBB2_494:
        inc r15
        add r14, 48
        jmp objtool_LBB2_488
objtool_LBB2_495:
        inc rbx
        lea r15, [rules]
        jmp objtool_LBB2_476
objtool_LBB2_496:
        mov rdi, r12
        call rewrite_object
        jmp objtool_LBB2_686
objtool_LBB2_497:
        mov rdi, qword[rbp - 192]
        call writable
        lea rbx, [objtool_L_str_125]
        test eax, eax
        je objtool_LBB2_699
        cmp dword[map_count], 0
        je objtool_LBB2_475
        mov rdi, qword[rbp - 192]
        lea rsi, [path_a]
        call normalize
        lea rbx, [objtool_L_str_125]
        test eax, eax
        je objtool_LBB2_699
        lea rbx, [map_files]
        xor r14d, r14d
objtool_LBB2_501:
        mov eax, dword[map_count]
        cmp r14, rax
        jae objtool_LBB2_475
        mov rdi, qword[rbx]
        call distinct
        inc r14
        add rbx, 8
        test eax, eax
        jne objtool_LBB2_501
objtool_LBB2_503:
        lea rbx, [objtool_L_str_125]
        jmp objtool_LBB2_699
objtool_LBB2_504:
        lea rbx, [objtool_L_str_125]
objtool_LBB2_698:
        lea r15, [rules]
        jmp objtool_LBB2_699
objtool_LBB2_505:
        cmp byte[editing], 1
        mov r14, qword[rbp - 192]
        jne objtool_LBB2_374
        xor ebx, ebx
        xor esi, esi
        mov qword[rbp - 112], r12
objtool_LBB2_507:
        movsxd rcx, eax
        cmp rbx, rcx
        jge objtool_LBB2_374
        imul rdx, rbx, 48
        mov ecx, dword[rdx + r15]
        and ecx, -2
        cmp ecx, 12
        jne objtool_LBB2_531
        mov eax, esi
        mov r8, qword[section_bytes]
        add r8, rax
        cmp byte[rdx + r15 + 46], 0
        mov r14, qword[rdx + r15 + 16]
        mov dword[rbp - 64], esi
        mov qword[rbp - 48], rdx
        mov qword[rbp - 56], rax
        je objtool_LBB2_529
        lea rax, [r14 + 1]
        mov r13, r14
        mov rsi, 35184372090881
objtool_LBB2_511:
        movzx ecx, byte[rax - 1]
        lea edx, [rcx - 47]
        cmp edx, 45
        ja objtool_LBB2_514
        bt rsi, rdx
        jae objtool_LBB2_514
        mov r13, rax
        jmp objtool_LBB2_515
objtool_LBB2_514:
        test ecx, ecx
        je objtool_LBB2_516
objtool_LBB2_515:
        inc rax
        jmp objtool_LBB2_511
objtool_LBB2_516:
        mov qword[rbp - 88], r8
        mov rdi, r13
        call length
        test eax, eax
        je objtool_LBB2_532
        mov qword[rbp - 80], rbx
        mov ebx, eax
        and ebx, -4
        mov edx, 67108864
        sub edx, dword[rbp - 64]
        lea ecx, [rbx + 8]
        cmp ecx, edx
        ja objtool_LBB2_532
        mov r12d, eax
        mov dword[rbp - 104], ecx
        mov rsi, qword[result_bytes]
        mov rdi, r14
        mov edx, 67108864
        call snapshot
        test rax, rax
        js objtool_LBB2_532
        add ebx, 4
        mov rcx, qword[result_bytes]
        push -1
        pop r15
        xor edx, edx
        push 8
        pop r8
objtool_LBB2_520:
        cmp rdx, rax
        je objtool_LBB2_525
        movzx esi, byte[rcx + rdx]
        xor r15d, esi
        mov esi, r8d
objtool_LBB2_522:
        sub esi, 1
        jb objtool_LBB2_524
        mov edi, r15d
        shr edi, 1
        and r15d, 1
        neg r15d
        and r15d, -306674912
        xor r15d, edi
        jmp objtool_LBB2_522
objtool_LBB2_524:
        inc rdx
        jmp objtool_LBB2_520
objtool_LBB2_525:
        mov dword[rbp - 96], r12d
        mov r14d, r12d
        mov r12, qword[rbp - 88]
        mov rdi, r12
        mov rsi, r13
        mov rdx, r14
        call memcpy
        add r14, r12
        mov eax, ebx
        sub eax, dword[rbp - 96]
        xor ecx, ecx
        lea r13, [files]
        mov esi, dword[rbp - 64]
        mov rdx, qword[rbp - 48]
objtool_LBB2_526:
        cmp rax, rcx
        je objtool_LBB2_528
        mov byte[r14 + rcx], 0
        inc rcx
        jmp objtool_LBB2_526
objtool_LBB2_528:
        mov eax, ebx
        not r15d
        mov dword[r12 + rax], r15d
        mov eax, dword[rbp - 104]
        lea r15, [rules]
        mov rbx, qword[rbp - 80]
        mov r12, qword[rbp - 112]
        jmp objtool_LBB2_530
objtool_LBB2_529:
        mov edx, 67108864
        sub edx, esi
        mov rdi, r14
        mov rsi, r8
        call snapshot
        mov rdx, qword[rbp - 48]
        mov esi, dword[rbp - 64]
        test rax, rax
        js objtool_LBB2_533
objtool_LBB2_530:
        mov rcx, qword[rbp - 56]
        add rcx, qword[section_bytes]
        mov qword[rdx + r15 + 32], rcx
        mov dword[rdx + r15 + 40], eax
        add esi, eax
        mov eax, dword[rule_count]
        mov r14, qword[rbp - 192]
objtool_LBB2_531:
        inc rbx
        jmp objtool_LBB2_507
objtool_LBB2_532:
        lea rbx, [objtool_L_str_126]
        lea r13, [files]
        jmp objtool_LBB2_699
objtool_LBB2_533:
        lea rbx, [objtool_L_str_126]
        jmp objtool_LBB2_699
objtool_LBB2_534:
        cmp qword[rbp - 88], 0
        je objtool_LBB2_557
        cmp dword[rbp - 80], 0
        je objtool_LBB2_538
        push 1
        pop rdi
        call bsd_check_map
        test eax, eax
        je objtool_LBB2_552
        mov dword[archive+64], 1
        jmp objtool_LBB2_557
objtool_LBB2_538:
        mov ebx, ecx
        lea rax, [objtool_L_str_135]
        sub ebx, dword[rbp - 104]
        jb objtool_LBB2_685
        mov rdi, qword[rbp - 88]
        mov r14d, dword[rbp - 104]
        mov esi, r14d
        xor edx, edx
        call ar_read
        mov esi, eax
        mov eax, ebx
        xor edx, edx
        div r14d
        mov ecx, eax
        lea rax, [objtool_L_str_135]
        cmp esi, ecx
        mov rcx, qword[rbp - 56]
        ja objtool_LBB2_685
        mov r14d, ecx
        lea ebx, [rsi + 1]
        mov eax, dword[rbp - 104]
        imul ebx, eax
        mov r13d, eax
        mov rax, qword[rbp - 88]
        add r13, rax
        mov rdx, rsi
        mov qword[rbp - 80], rsi
        mov edx, esi
        mov qword[rbp - 48], rdx
        xor r12d, r12d
objtool_LBB2_541:
        mov r15d, ebx
        cmp r12, qword[rbp - 48]
        jae objtool_LBB2_673
        cmp ebx, ecx
        jae objtool_LBB2_673
        cmp byte[rax + r15], 0
        je objtool_LBB2_684
        mov esi, dword[rbp - 104]
        mov edi, esi
        imul edi, r12d
        add rdi, r13
        xor edx, edx
        call ar_read
        mov edi, eax
        call ar_target
        test eax, eax
        je objtool_LBB2_684
        mov rcx, qword[rbp - 56]
        cmp ebx, ecx
        cmovbe ebx, ecx
        mov rax, qword[rbp - 88]
objtool_LBB2_546:
        cmp r14, r15
        je objtool_LBB2_550
        cmp byte[rax + r15], 0
        je objtool_LBB2_549
        inc r15
        jmp objtool_LBB2_546
objtool_LBB2_549:
        mov ebx, r15d
objtool_LBB2_550:
        cmp ebx, r14d
        je objtool_LBB2_684
        inc ebx
        inc r12
        jmp objtool_LBB2_541
objtool_LBB2_552:
        mov eax, dword[archive+36]
        imul rax, rax, 36
        xor ecx, ecx
        lea rdx, [archive]
objtool_LBB2_553:
        cmp rax, rcx
        je objtool_LBB2_555
        mov byte[rcx + rdx + 109], 0
        add rcx, 36
        jmp objtool_LBB2_553
objtool_LBB2_555:
        xor edi, edi
        call bsd_check_map
        mov ecx, eax
objtool_LBB2_556:
        lea rax, [objtool_L_str_135]
        test ecx, ecx
        je objtool_LBB2_685
objtool_LBB2_557:
        mov r14, qword[ar_stage]
        test r14, r14
        jne objtool_LBB2_559
        mov edi, 67108864
        call workspace
        mov r14, rax
        mov qword[ar_stage], rax
        lea rax, [objtool_L_str_136]
        test r14, r14
        je objtool_LBB2_685
objtool_LBB2_559:
        mov rsi, qword[archive+16]
        test rsi, rsi
        mov qword[rbp - 152], r14
        je objtool_LBB2_561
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
        jmp objtool_LBB2_562
objtool_LBB2_561:
        xor ecx, ecx
objtool_LBB2_562:
        lea r13, [archive]
        xor edi, edi
objtool_LBB2_563:
        mov qword[rbp - 48], rcx
        mov eax, dword[archive+36]
        mov ecx, ecx
        mov qword[rbp - 104], rcx
        cmp rdi, rax
        jae objtool_LBB2_648
        imul rdx, rdi, 36
        mov qword[rbp - 88], rdx
        mov esi, dword[rdx + r13 + 76]
        mov eax, dword[rdx + r13 + 88]
        mov rcx, qword[rbp - 64]
        add rcx, rsi
        mov qword[rbp - 80], rcx
        lea r12, [rax + rcx + 60]
        mov qword[source_bytes], r12
        mov ecx, dword[rdx + r13 + 80]
        mov dword[input_size], ecx
        cmp rcx, 4
        mov qword[rbp - 96], rsi
        mov r15, rdi
        jb objtool_LBB2_566
        mov eax, dword[r12]
        cmp eax, 1179403647
        sete bl
        jmp objtool_LBB2_568
objtool_LBB2_566:
        cmp ecx, 2
        jb objtool_LBB2_569
        movzx eax, word[r12]
        xor ebx, ebx
objtool_LBB2_568:
        mov r14b, 1
        cmp ax, -31132
        jne objtool_LBB2_570
        jmp objtool_LBB2_591
objtool_LBB2_569:
        xor ebx, ebx
objtool_LBB2_570:
        mov dword[rbp - 152], ebx
        mov qword[rbp - 56], rcx
        call big_object
        mov r10, qword[rbp - 56]
        test eax, eax
        setne r14b
        cmp r10d, 4
        jb objtool_LBB2_590
        test eax, eax
        jne objtool_LBB2_590
        cmp dword[r12], -65536
        jne objtool_LBB2_590
        cmp r10d, 20
        jb objtool_LBB2_670
        cmp word[r12 + 4], 0
        jne objtool_LBB2_670
        cmp word[r12 + 6], -31132
        jne objtool_LBB2_670
        mov eax, dword[r12 + 12]
        lea ecx, [r10 - 20]
        cmp eax, ecx
        ja objtool_LBB2_670
        add rax, 20
        mov ecx, r10d
        sub ecx, eax
        jne objtool_LBB2_618
objtool_LBB2_578:
        movzx edx, word[r12 + 18]
        cmp edx, 19
        ja objtool_LBB2_702
        mov ebx, edx
        and ebx, 3
        cmp ebx, 3
        je objtool_LBB2_702
        cmp dx, 3
        ja objtool_LBB2_582
        cmp word[r12 + 16], 0
        je objtool_LBB2_702
objtool_LBB2_582:
        and edx, -4
        xor ecx, ecx
        cmp edx, 16
        sete cl
        or ecx, 2
        mov edx, eax
        xor esi, esi
        push 20
        pop rdi
objtool_LBB2_583:
        cmp esi, ecx
        je objtool_LBB2_624
        mov r9d, edi
        cmp edi, eax
        mov r8d, eax
        cmova r8d, edi
objtool_LBB2_585:
        cmp r9, rdx
        jae objtool_LBB2_589
        cmp byte[r12 + r9], 0
        je objtool_LBB2_588
        inc r9
        jmp objtool_LBB2_585
objtool_LBB2_588:
        mov r8d, r9d
objtool_LBB2_589:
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
        jne objtool_LBB2_583
        jmp objtool_LBB2_646
objtool_LBB2_590:
        test eax, eax
        sete al
        mov ebx, dword[rbp - 152]
        mov ecx, ebx
        not cl
        test cl, al
        mov r9, qword[rbp - 48]
        mov r11, qword[rbp - 88]
        mov rsi, qword[rbp - 80]
        jne objtool_LBB2_599
objtool_LBB2_591:
        mov eax, dword[input_format]
        cmp eax, 3
        sete cl
        cmp eax, 2
        sete al
        test bl, cl
        jne objtool_LBB2_669
        and al, r14b
        jne objtool_LBB2_669
        xor edi, edi
        call rewrite_object
        test rax, rax
        jne objtool_LBB2_685
        mov r12, qword[result_bytes]
        mov r10d, dword[used]
        test r14b, r14b
        mov r9, qword[rbp - 48]
        mov r11, qword[rbp - 88]
        mov rsi, qword[rbp - 80]
        mov edi, ebx
        mov qword[rbp - 120], r15
        je objtool_LBB2_596
        mov eax, dword[coff_width]
        mov byte[r11 + r13 + 108], al
        lea rcx, [r12 + 8]
        lea rdx, [r12 + 48]
        cmp eax, 20
        cmove rcx, rdx
        mov edx, dword[rcx]
        mov dword[r11 + r13 + 96], edx
        mov ecx, dword[rcx + 4]
        mov dword[r11 + r13 + 100], ecx
        imul ecx, eax
        add ecx, edx
        mov dword[r11 + r13 + 104], ecx
        mov cl, 1
        jmp objtool_LBB2_602
objtool_LBB2_596:
        mov eax, dword[symtab]
        test rax, rax
        je objtool_LBB2_601
        mov rcx, qword[new_index]
        mov r14d, dword[rcx + 4*rax]
        test r14, r14
        je objtool_LBB2_601
        mov rdi, qword[new_sections]
        shl r14, 6
        mov eax, dword[rdi + r14 + 24]
        mov dword[r11 + r13 + 96], eax
        mov rax, qword[rdi + r14 + 32]
        xor ecx, ecx
        xor edx, edx
        push 24
        pop r8
        div r8
        mov rsi, qword[rbp - 80]
        mov dword[r11 + r13 + 100], eax
        mov eax, dword[rdi + r14 + 40]
        shl rax, 6
        mov eax, dword[rdi + rax + 24]
        mov edi, ebx
        mov dword[r11 + r13 + 104], eax
        jmp objtool_LBB2_602
objtool_LBB2_599:
        cmp byte[r11 + r13 + 109], 0
        jne objtool_LBB2_672
        mov qword[rbp - 120], r15
        xor ecx, ecx
        xor edi, edi
        jmp objtool_LBB2_602
objtool_LBB2_601:
        xor ecx, ecx
objtool_LBB2_602:
        mov qword[rbp - 112], r12
        mov rax, qword[rbp - 64]
        mov rdx, qword[rbp - 96]
        lea r8, [rax + rdx]
        add r8, 60
        lea r12, [r11 + r13]
        add r12, 88
        mov eax, dword[archive+60]
        mov edx, r10d
        neg edx
        and edx, 7
        test dil, dil
        mov rdi, r13
        mov r13d, 0
        cmovne r13d, edx
        test cl, cl
        cmovne r13d, edx
        test eax, eax
        cmove r13d, eax
        mov edx, dword[r12]
        test edx, edx
        cmove r8, rsi
        mov qword[rbp - 96], r8
        cmp dword[archive+56], 0
        je objtool_LBB2_604
        mov eax, dword[r11 + rdi + 92]
        push 4
        pop rdx
        sub edx, r9d
        sub edx, eax
        and edx, 7
        add edx, eax
        mov dword[r12], edx
objtool_LBB2_604:
        mov qword[rbp - 56], r10
        add edx, r13d
        add edx, r10d
        mov eax, edx
        and eax, 1
        lea r15d, [rax + rdx]
        add r15d, 60
        mov eax, 67108864
        sub eax, r9d
        cmp r15d, eax
        ja objtool_LBB2_668
        lea rax, [archive]
        mov dword[r11 + rax + 84], r9d
        mov r14, qword[ar_stage]
        mov rbx, qword[rbp - 104]
        add rbx, r14
        mov rdi, rbx
        call ar_header
        cmp dword[r12], 0
        mov qword[rbp - 152], r14
        je objtool_LBB2_613
        mov rdi, rbx
        lea rsi, [objtool_L_str_140]
        push 3
        pop r14
        mov rdx, r14
        call memcpy
        lea rdi, [rbx + 3]
objtool_LBB2_607:
        cmp r14, 16
        je objtool_LBB2_609
        mov byte[rbx + r14], 32
        inc r14
        jmp objtool_LBB2_607
objtool_LBB2_609:
        mov esi, dword[r12]
        call ar_decimal
        lea rdi, [rbx + 60]
        lea rax, [archive]
        mov rcx, qword[rbp - 88]
        mov r14d, dword[rcx + rax + 92]
        mov rsi, qword[rbp - 96]
        mov rdx, r14
        call memcpy
        mov rsi, rbx
        lea rax, [rbx + r14]
        add rax, 60
        mov ecx, dword[r12]
        sub ecx, r14d
        xor edx, edx
        mov r8, qword[rbp - 56]
objtool_LBB2_610:
        cmp rcx, rdx
        je objtool_LBB2_612
        mov byte[rax + rdx], 0
        inc rdx
        jmp objtool_LBB2_610
objtool_LBB2_612:
        mov eax, dword[r12]
        jmp objtool_LBB2_614
objtool_LBB2_613:
        mov rsi, rbx
        xor eax, eax
        mov r8, qword[rbp - 56]
objtool_LBB2_614:
        mov eax, eax
        mov r14, rsi
        lea rdi, [rsi + rax]
        add rdi, 60
        mov ebx, r8d
        mov rsi, qword[rbp - 112]
        mov rdx, rbx
        call memcpy
        mov eax, dword[r12]
        add rax, r14
        add rax, 60
        add rax, rbx
        mov ecx, r13d
        xor edx, edx
        lea r13, [archive]
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 120]
objtool_LBB2_615:
        cmp rcx, rdx
        je objtool_LBB2_617
        mov byte[rax + rdx], 10
        inc rdx
        jmp objtool_LBB2_615
objtool_LBB2_617:
        add r15d, esi
        inc rdi
        mov ecx, r15d
        jmp objtool_LBB2_563
objtool_LBB2_618:
        test r10b, 7
        jne objtool_LBB2_732
        cmp ecx, 7
        ja objtool_LBB2_732
        cmp dword[archive+60], 0
        je objtool_LBB2_732
        mov rcx, rax
objtool_LBB2_622:
        cmp rcx, r10
        jae objtool_LBB2_578
        cmp byte[r12 + rcx], 10
        lea rcx, [rcx + 1]
        je objtool_LBB2_622
        jmp objtool_LBB2_647
objtool_LBB2_624:
        mov qword[rbp - 120], r15
        cmp edi, eax
        jne objtool_LBB2_735
        cmp dword[address_count], 0
        lea r15, [rules]
        jne objtool_LBB2_736
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB2_739
        cmp dword[input_format], 2
        je objtool_LBB2_740
        cmp dword[output_format], 2
        je objtool_LBB2_740
        test byte[elf_rules], 1
        jne objtool_LBB2_740
        test byte[debug_only], 1
        jne objtool_LBB2_740
        cmp dword[dwo], 0
        jne objtool_LBB2_740
        test byte[editing], 1
        jne objtool_LBB2_740
        lea r13, [r12 + 20]
        mov r14, qword[result_bytes]
        mov rdi, r14
        lea rsi, [objtool_L_str_157]
        push 6
        pop rdx
        call memcpy
        mov qword[rbp - 128], r14
        add r14, 6
        mov rdi, r13
        call length
        lea edx, [rax + 1]
        mov rdi, r14
        mov rsi, r13
        call memcpy
        cmp dword[prefix_len], 0
        jne objtool_LBB2_731
        push 4
        pop r14
        mov edi, r14d
        mov rsi, r13
        call find_rule
        test rax, rax
        jne objtool_LBB2_731
        mov qword[rbp - 176], r13
        mov qword[rbp - 112], r12
        mov edi, r14d
        mov rsi, qword[rbp - 128]
        call find_rule
        test rax, rax
        jne objtool_LBB2_731
        mov eax, dword[rule_count]
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        imul r12, rax, 48
        xor r13d, r13d
objtool_LBB2_637:
        cmp r12, r13
        je objtool_LBB2_645
        cmp dword[r13 + r15], 6
        jne objtool_LBB2_644
        lea rax, [rules]
        mov r15, qword[r13 + rax + 8]
        mov r14, qword[r13 + rax + 16]
        mov rdi, r15
        mov rsi, r14
        call same
        test eax, eax
        jne objtool_LBB2_644
        mov rdi, qword[rbp - 176]
        mov rsi, r15
        call same
        test eax, eax
        jne objtool_LBB2_671
        mov rdi, qword[rbp - 128]
        mov rsi, r15
        call same
        test eax, eax
        jne objtool_LBB2_671
        mov rdi, qword[rbp - 176]
        mov rsi, r14
        call same
        test eax, eax
        jne objtool_LBB2_671
        mov rdi, qword[rbp - 128]
        mov rsi, r14
        call same
        test eax, eax
        jne objtool_LBB2_671
objtool_LBB2_644:
        add r13, 48
        lea r15, [rules]
        jmp objtool_LBB2_637
objtool_LBB2_645:
        inc bl
        lea r13, [archive]
        mov r11, qword[rbp - 88]
        mov byte[r11 + r13 + 110], bl
        mov dword[archive+72], 1
        xor ecx, ecx
        mov r9, qword[rbp - 48]
        mov r12, qword[rbp - 112]
        mov r10, qword[rbp - 56]
        mov rsi, qword[rbp - 80]
        mov edi, dword[rbp - 152]
        jmp objtool_LBB2_602
objtool_LBB2_646:
        lea rax, [objtool_L_str_152]
        jmp objtool_LBB2_685
objtool_LBB2_647:
        lea rax, [objtool_L_str_150]
        jmp objtool_LBB2_685
objtool_LBB2_648:
        mov r14, qword[result_bytes]
        mov rdi, r14
        lea rsi, [objtool_L_str_129]
        push 8
        pop rdx
        call memcpy
        cmp qword[archive], 0
        push 8
        pop rax
        mov r15d, eax
        je objtool_LBB2_768
        cmp byte[all], 1
        jne objtool_LBB2_653
        cmp dword[add_count], 0
        jne objtool_LBB2_653
        cmp dword[archive+72], 0
        jne objtool_LBB2_653
        cmp qword[archive+8], 0
        mov r15d, eax
        je objtool_LBB2_768
objtool_LBB2_653:
        cmp dword[dwo], 2
        mov r15d, eax
        je objtool_LBB2_768
        mov ecx, dword[archive+40]
        mov qword[rbp - 208], r14
        lea rax, [r14 + 8]
        mov qword[rbp - 136], rax
        mov eax, dword[archive+48]
        mov qword[rbp - 128], rax
        mov rax, rcx
        mov qword[rbp - 80], rcx
        test rcx, rcx
        je objtool_LBB2_656
        mov rax, qword[rbp - 64]
        lea rsi, [rax + 8]
        mov edx, dword[archive+44]
        add edx, 60
        mov rdi, qword[rbp - 136]
        call memcpy
objtool_LBB2_656:
        cmp qword[archive+8], 0
        je objtool_LBB2_658
        mov rsi, qword[archive]
        add rsi, -60
        mov rdi, qword[rbp - 136]
        push 60
        pop rbx
        mov rdx, rbx
        call memcpy
        mov rsi, qword[archive+8]
        add rsi, -60
        lea rdi, [rbp - 336]
        mov rdx, rbx
        call memcpy
objtool_LBB2_658:
        mov eax, dword[archive+44]
        cmp qword[rbp - 80], 0
        je objtool_LBB2_704
        mov ecx, eax
        and ecx, 7
        cmp ecx, 4
        je objtool_LBB2_704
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
objtool_LBB2_661:
        mov rcx, rax
        sub rax, 1
        jb objtool_LBB2_665
        movzx edi, byte[rdx + rcx]
        cmp rdi, 47
        ja objtool_LBB2_664
        bt r8, rdi
        jb objtool_LBB2_661
objtool_LBB2_664:
        cmp ecx, 21
        jae objtool_LBB2_730
objtool_LBB2_665:
        mov dword[archive+44], 20
        mov rax, qword[rbp - 208]
        lea rdi, [rax + 68]
        xor eax, eax
objtool_LBB2_666:
        cmp rax, 20
        je objtool_LBB2_703
        mov byte[rdi + rax], 0
        inc rax
        jmp objtool_LBB2_666
objtool_LBB2_668:
        lea rax, [objtool_L_str_139]
        jmp objtool_LBB2_685
objtool_LBB2_669:
        lea rax, [objtool_L_str_137]
        jmp objtool_LBB2_685
objtool_LBB2_670:
        lea rax, [objtool_L_str_148]
        jmp objtool_LBB2_685
objtool_LBB2_671:
        lea rax, [objtool_L_str_159]
        jmp objtool_LBB2_685
objtool_LBB2_672:
        lea rax, [objtool_L_str_138]
        jmp objtool_LBB2_685
objtool_LBB2_673:
        lea rax, [objtool_L_str_135]
        cmp r12, qword[rbp - 48]
        mov rsi, qword[rbp - 80]
        jb objtool_LBB2_685
        cmp ebx, ecx
        jne objtool_LBB2_737
objtool_LBB2_675:
        mov rbx, qword[archive+8]
        test rbx, rbx
        je objtool_LBB2_557
        mov ecx, dword[archive+28]
        mov eax, dword[archive+36]
        mov qword[rbp - 56], rax
        lea edx, [4*rax + 8]
        lea rax, [objtool_L_str_135]
        mov dword[rbp - 104], ecx
        mov qword[rbp - 96], rdx
        cmp ecx, edx
        jb objtool_LBB2_685
        lea rax, [objtool_L_str_135]
        mov rcx, qword[rbp - 56]
        cmp dword[rbx], ecx
        jne objtool_LBB2_685
        mov rax, qword[rbp - 56]
        lea ecx, [4*rax]
        mov edx, ecx
        lea rax, [objtool_L_str_135]
        mov qword[rbp - 120], rdx
        cmp dword[rbx + rdx + 4], esi
        jne objtool_LBB2_685
        lea rax, [objtool_L_str_135]
        cmp esi, 8388608
        ja objtool_LBB2_685
        mov edx, dword[rbp - 104]
        sub edx, ecx
        add edx, -8
        shr edx, 1
        lea rax, [objtool_L_str_135]
        cmp edx, esi
        jb objtool_LBB2_685
        mov rax, qword[rbp - 56]
        lea rax, [4*rax + 4]
        xor ecx, ecx
        lea rdx, [archive+76]
objtool_LBB2_682:
        lea rsi, [rcx + 4]
        cmp rax, rsi
        je objtool_LBB2_770
        lea rdi, [rdx + 36]
        and ecx, -4
        mov r8d, dword[rbx + rcx + 4]
        mov rcx, rsi
        cmp r8d, dword[rdx]
        mov rdx, rdi
        je objtool_LBB2_682
objtool_LBB2_684:
        lea rax, [objtool_L_str_135]
objtool_LBB2_685:
        mov rcx, qword[rbp - 64]
        mov qword[source_bytes], rcx
        lea r15, [rules]
        mov r14, qword[rbp - 192]
objtool_LBB2_686:
        mov rbx, qword[address_error]
        test rbx, rbx
        lea r13, [files]
        jne objtool_LBB2_699
        mov rbx, qword[transform_error]
        test rbx, rbx
        jne objtool_LBB2_699
        mov rbx, rax
        test rax, rax
        jne objtool_LBB2_699
        mov r12, r14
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
objtool_LBB2_690:
        movsxd rax, dword[rule_count]
        cmp r15, rax
        jge objtool_LBB2_694
        cmp dword[r14 - 40], 14
        jne objtool_LBB2_693
        mov rdi, qword[r14 - 24]
        mov rsi, qword[r14 - 8]
        mov edx, dword[r14]
        call publish
        test eax, eax
        je objtool_LBB2_697
objtool_LBB2_693:
        inc r15
        add r14, 48
        jmp objtool_LBB2_690
objtool_LBB2_694:
        cmp byte[rbp - 156], 0
        lea r15, [rules]
        jne objtool_LBB2_696
        mov rdi, r12
        mov edx, dword[used]
        mov rsi, rbx
        call publish
        lea rbx, [objtool_L_str_131]
        test eax, eax
        je objtool_LBB2_699
objtool_LBB2_696:
        xor ebx, ebx
objtool_LBB2_699:
        cmp dword[name_conflict], 0
        lea rax, [objtool_L_str_9]
        cmovne rbx, rax
        test rbx, rbx
        mov r12, qword[rbp - 72]
        je objtool_LBB2_701
        mov rdi, qword[rbp - 248]
        call print
        lea r14, [objtool_L_str_2]
        mov rdi, r14
        call print
        mov rdi, qword[r13 + 8*r12]
        call print
        mov rdi, r14
        call print
        mov rdi, rbx
        call print
        lea rdi, [objtool_L_str_3]
        call print
        push 1
        pop rax
        mov qword[rbp - 216], rax
objtool_LBB2_701:
        inc r12
        jmp objtool_LBB2_369
objtool_LBB2_697:
        lea rbx, [objtool_L_str_130]
        jmp objtool_LBB2_698
objtool_LBB2_702:
        lea rax, [objtool_L_str_151]
        jmp objtool_LBB2_685
objtool_LBB2_703:
        mov edx, ecx
        call memcpy
        mov rdi, qword[rbp - 136]
        lea rsi, [objtool_L_str_160]
        push 16
        pop rdx
        call memcpy
        mov eax, dword[archive+44]
objtool_LBB2_704:
        mov rcx, qword[rbp - 208]
        lea rdx, [rcx + 68]
        mov qword[rbp - 368], rdx
        mov eax, eax
        and dword[rbp - 140], 0
        add rax, rcx
        add rax, 68
        mov qword[rbp - 240], rax
        and dword[rbp - 196], 0
        mov rax, qword[new_symbols]
        mov qword[rbp - 56], rax
        mov rax, qword[rbp - 152]
        add rax, 60
        mov qword[rbp - 112], rax
        mov eax, dword[archive+36]
        mov qword[rbp - 96], rax
        xor r8d, r8d
objtool_LBB2_705:
        cmp r8, qword[rbp - 96]
        lea rcx, [archive]
        jae objtool_LBB2_733
        imul r14, r8, 36
        mov eax, dword[r14 + rcx + 84]
        mov ebx, dword[r14 + rcx + 88]
        add rax, qword[rbp - 112]
        add rbx, rax
        cmp byte[r14 + rcx + 110], 0
        mov qword[rbp - 88], r8
        je objtool_LBB2_711
        add rbx, 20
        mov dword[rsp], 1
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 140]
        lea rcx, [rbp - 196]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB2_730
        lea rax, [archive]
        add rax, r14
        add rax, 110
        cmp byte[rax], 2
        je objtool_LBB2_710
        and dword[rsp], 0
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 140]
        lea rcx, [rbp - 196]
        mov r8, qword[rbp - 88]
        mov r9, rbx
        call ar_export
        test eax, eax
        je objtool_LBB2_730
objtool_LBB2_710:
        mov r8, qword[rbp - 88]
        inc r8
        jmp objtool_LBB2_705
objtool_LBB2_711:
        lea r13, [r14 + rcx]
        add r13, 108
        mov r14d, dword[r13 - 12]
        mov r15d, dword[r13 - 8]
        add r14, rbx
        mov r12d, dword[r13 - 4]
        add r12, rbx
        xor ebx, ebx
objtool_LBB2_712:
        cmp ebx, r15d
        jae objtool_LBB2_710
        movzx eax, byte[r13]
        test eax, eax
        je objtool_LBB2_716
        mov edi, ebx
        imul edi, eax
        add rdi, r14
        cmp eax, 20
        jne objtool_LBB2_722
        mov ecx, dword[rdi + 12]
        push -2
        pop rdx
        jmp objtool_LBB2_723
objtool_LBB2_716:
        mov eax, ebx
        inc ebx
        imul rax, rax, 24
        cmp word[r14 + rax + 6], 0
        je objtool_LBB2_712
        movzx ecx, byte[r14 + rax + 4]
        mov edx, ecx
        and edx, 15
        cmp edx, 3
        je objtool_LBB2_712
        cmp edx, 4
        je objtool_LBB2_712
        shr ecx, 4
        cmp ecx, 10
        ja objtool_LBB2_712
        mov edx, 1030
        bt edx, ecx
        jae objtool_LBB2_712
        add rax, r14
        mov eax, dword[rax]
        add rax, r12
        jmp objtool_LBB2_728
objtool_LBB2_722:
        movzx ecx, word[rdi + 12]
        mov edx, 65534
objtool_LBB2_723:
        movzx esi, byte[rax + rdi - 1]
        add ebx, esi
        inc ebx
        add eax, -2
        cmp byte[rdi + rax], 2
        jne objtool_LBB2_712
        cmp ecx, edx
        je objtool_LBB2_712
        test ecx, ecx
        jne objtool_LBB2_727
        cmp dword[rdi + 8], 0
        je objtool_LBB2_712
objtool_LBB2_727:
        mov edx, dword[r12]
        mov rsi, r12
        lea rcx, [rbp - 232]
        call coff_symbol
        test rax, rax
        je objtool_LBB2_730
objtool_LBB2_728:
        cmp byte[rax], 0
        je objtool_LBB2_712
        and dword[rsp], 0
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        lea rdx, [rbp - 140]
        lea rcx, [rbp - 196]
        mov r8, qword[rbp - 88]
        mov r9, rax
        call ar_export
        test eax, eax
        jne objtool_LBB2_712
objtool_LBB2_730:
        lea rax, [objtool_L_str_141]
        jmp objtool_LBB2_685
objtool_LBB2_731:
        lea rax, [objtool_L_str_158]
        jmp objtool_LBB2_685
objtool_LBB2_732:
        lea rax, [objtool_L_str_149]
        jmp objtool_LBB2_685
objtool_LBB2_733:
        cmp qword[rbp - 80], 0
        je objtool_LBB2_741
        mov rax, qword[rbp - 80]
        lea ecx, [rax + rax]
        mov eax, dword[rbp - 140]
        lea r14d, [rax + 1]
        jmp objtool_LBB2_742
objtool_LBB2_735:
        lea rax, [objtool_L_str_153]
        jmp objtool_LBB2_685
objtool_LBB2_736:
        lea rax, [objtool_L_str_154]
        jmp objtool_LBB2_685
objtool_LBB2_737:
        inc ebx
        lea rax, [objtool_L_str_135]
        cmp ebx, ecx
        jne objtool_LBB2_685
        mov rax, qword[rbp - 88]
        cmp byte[rax + r15], 0
        lea rax, [objtool_L_str_135]
        jne objtool_LBB2_685
        jmp objtool_LBB2_675
objtool_LBB2_739:
        lea rax, [objtool_L_str_155]
        jmp objtool_LBB2_685
objtool_LBB2_740:
        lea rax, [objtool_L_str_156]
        jmp objtool_LBB2_685
objtool_LBB2_741:
        mov eax, dword[rbp - 140]
        lea ecx, [rax + 1]
        mov rdx, qword[rbp - 128]
        mov r14d, edx
objtool_LBB2_742:
        imul r14d, ecx
        mov ecx, dword[archive+44]
        mov edi, dword[rbp - 196]
        mov qword[rbp - 352], rcx
        lea edx, [rcx + rdi]
        add edx, r14d
        push 4
        pop rcx
        mov esi, ecx
        sub esi, edx
        and esi, 7
        cmp qword[rbp - 80], 0
        mov ecx, 0
        cmove esi, ecx
        mov qword[rbp - 360], rsi
        add edx, esi
        mov r8d, edx
        and r8d, 1
        add r8d, edx
        lea ecx, [rax + rax]
        mov qword[rbp - 344], rcx
        mov rsi, qword[rbp - 96]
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
        mov dword[rbp - 264], r8d
        add edi, r8d
        mov ecx, 67108864
        mov dword[rbp - 176], edi
        sub ecx, edi
        jb objtool_LBB2_730
        cmp ecx, dword[rbp - 48]
        jb objtool_LBB2_730
        test rsi, rsi
        mov rdi, qword[rbp - 136]
        cmovne rsi, rdi
        mov eax, eax
        mov qword[rbp - 184], rax
        cmp qword[rbp - 80], 0
        cmovne rsi, rdi
        call ar_header
        cmp dword[archive+52], 0
        je objtool_LBB2_746
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 184]
        mov rdx, qword[rbp - 64]
        call ar_sort
objtool_LBB2_746:
        mov eax, r14d
        mov qword[rbp - 120], rax
        cmp qword[rbp - 80], 0
        je objtool_LBB2_748
        mov edx, dword[archive+64]
        mov r14, qword[rbp - 80]
        lea esi, [r14 + r14]
        mov rax, qword[rbp - 184]
        mov ecx, eax
        mov qword[rbp - 136], rsi
        imul ecx, esi
        mov r15, qword[rbp - 240]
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
        mov qword[rbp - 168], r14
        jmp objtool_LBB2_751
objtool_LBB2_748:
        cmp dword[rbp - 128], 8
        jne objtool_LBB2_750
        mov rdi, qword[rbp - 136]
        lea rsi, [objtool_L_str_142]
        push 7
        pop rdx
        call memcpy
objtool_LBB2_750:
        xor eax, eax
        mov qword[rbp - 136], rax
        mov rdi, qword[rbp - 240]
        mov rsi, qword[rbp - 128]
        xor edx, edx
        mov rcx, qword[rbp - 184]
        call ar_store
        xor eax, eax
        mov qword[rbp - 168], rax
objtool_LBB2_751:
        mov rax, qword[rbp - 256]
        add eax, ebx
        add eax, 8
        mov dword[rbp - 260], eax
        mov rcx, qword[rbp - 240]
        mov rax, qword[rbp - 168]
        add rax, rcx
        mov qword[rbp - 384], rax
        mov rax, qword[rbp - 128]
        add rax, rcx
        mov qword[rbp - 376], rax
        add qword[rbp - 120], rcx
        xor eax, eax
        mov qword[rbp - 88], rax
        mov eax, dword[archive+64]
        mov dword[rbp - 240], eax
        mov dword[rbp - 112], 0
        xor r13d, r13d
        xor eax, eax
        mov qword[rbp - 96], rax
objtool_LBB2_752:
        cmp qword[rbp - 184], r13
        je objtool_LBB2_757
        mov rax, qword[rbp - 56]
        mov eax, dword[rax + 8*r13 + 4]
        imul rax, rax, 36
        lea rcx, [archive]
        mov r14d, dword[rax + rcx + 84]
        add r14d, dword[rbp - 176]
        cmp qword[rbp - 80], 0
        je objtool_LBB2_755
        mov r15d, dword[rbp - 88]
        add r15, qword[rbp - 384]
        mov rdi, r15
        mov r12, qword[rbp - 80]
        mov esi, r12d
        mov ebx, dword[rbp - 240]
        mov edx, ebx
        mov rcx, qword[rbp - 96]
        call ar_store
        add r15, qword[rbp - 168]
        mov rdi, r15
        mov esi, r12d
        mov edx, ebx
        jmp objtool_LBB2_756
objtool_LBB2_755:
        mov edi, dword[rbp - 112]
        add rdi, qword[rbp - 376]
        mov rsi, qword[rbp - 128]
        xor edx, edx
objtool_LBB2_756:
        mov ecx, r14d
        call ar_store
        mov rax, qword[rbp - 56]
        mov r14d, dword[rax + 8*r13]
        add r14, qword[rbp - 64]
        mov rdi, r14
        call length
        mov r15d, eax
        lea edx, [r15 + 1]
        mov rbx, qword[rbp - 96]
        mov edi, ebx
        add rdi, qword[rbp - 120]
        mov rsi, r14
        call memcpy
        add ebx, r15d
        inc ebx
        mov qword[rbp - 96], rbx
        inc r13
        mov eax, dword[rbp - 112]
        add eax, dword[rbp - 128]
        mov dword[rbp - 112], eax
        mov rax, qword[rbp - 88]
        add eax, dword[rbp - 136]
        mov qword[rbp - 88], rax
        jmp objtool_LBB2_752
objtool_LBB2_757:
        mov rax, qword[rbp - 120]
        add rax, qword[rbp - 256]
        mov qword[rbp - 120], rax
        mov rcx, qword[rbp - 360]
        add ecx, dword[rbp - 352]
        sub ecx, dword[archive+44]
        xor eax, eax
objtool_LBB2_758:
        cmp rcx, rax
        je objtool_LBB2_760
        mov rdx, qword[rbp - 120]
        mov byte[rdx + rax], 0
        inc rax
        jmp objtool_LBB2_758
objtool_LBB2_760:
        cmp qword[archive+8], 0
        je objtool_LBB2_767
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
objtool_LBB2_762:
        cmp rdi, rcx
        jae objtool_LBB2_764
        mov r8d, edx
        and r8d, -4
        mov r9d, dword[rsi]
        add r9d, dword[rbp - 176]
        mov dword[rax + r8 + 4], r9d
        inc rdi
        add rsi, 36
        add rdx, 4
        jmp objtool_LBB2_762
objtool_LBB2_764:
        shl ecx, 2
        mov r12, qword[rbp - 184]
        mov dword[rax + rcx + 4], r12d
        mov ecx, dword[archive+36]
        lea r15d, [4*rcx + 8]
        add r15, rax
        mov rdi, qword[rbp - 56]
        mov esi, r12d
        mov rdx, qword[rbp - 64]
        call ar_sort
        mov ebx, dword[rbp - 344]
        mov qword[rbp - 88], r15
        add rbx, r15
        add r12, r12
        xor r13d, r13d
objtool_LBB2_765:
        cmp r12, r13
        je objtool_LBB2_767
        mov eax, r13d
        and eax, -2
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rdx + 4*r13 + 4]
        inc ecx
        mov rsi, qword[rbp - 88]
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
        jmp objtool_LBB2_765
objtool_LBB2_767:
        mov r14, qword[rbp - 208]
        mov r15d, dword[rbp - 176]
objtool_LBB2_768:
        mov ecx, 67108864
        sub ecx, r15d
        lea rax, [objtool_L_str_141]
        mov rbx, qword[rbp - 48]
        cmp ecx, ebx
        mov rsi, qword[rbp - 152]
        jb objtool_LBB2_685
        mov eax, r15d
        add r14, rax
        mov rdi, r14
        mov rdx, qword[rbp - 104]
        call memcpy
        add ebx, r15d
        mov dword[used], ebx
        xor eax, eax
        jmp objtool_LBB2_685
objtool_LBB2_770:
        mov rax, qword[new_symbols]
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 80]
        lea r15d, [4*rax + 4]
        mov r12, qword[archive]
        lea rax, [r12 + 4]
        mov qword[rbp - 112], rax
        mov rax, qword[rbp - 48]
        lea r14, [4*rax]
        xor r13d, r13d
objtool_LBB2_771:
        cmp r14, r13
        je objtool_LBB2_773
        mov rax, qword[rbp - 112]
        lea rdi, [rax + r13]
        call ar_word
        mov rcx, qword[rbp - 88]
        mov dword[rcx + 2*r13], r15d
        mov dword[rcx + 2*r13 + 4], eax
        mov edi, r15d
        add rdi, r12
        call length
        add r15d, eax
        inc r15d
        add r13, 4
        jmp objtool_LBB2_771
objtool_LBB2_773:
        mov rdx, qword[archive]
        mov rdi, qword[rbp - 88]
        mov r14, qword[rbp - 80]
        mov esi, r14d
        mov qword[rbp - 112], rdx
        call ar_sort
        mov rax, qword[rbp - 96]
        lea eax, [rax + 2*r14]
        mov dword[rbp - 96], eax
        mov rax, qword[rbp - 120]
        add rax, rbx
        add rax, 8
        mov qword[rbp - 120], rax
        xor eax, eax
        mov qword[rbp - 80], rax
objtool_LBB2_774:
        mov r14d, dword[rbp - 96]
        mov rax, qword[rbp - 80]
        cmp qword[rbp - 48], rax
        je objtool_LBB2_781
        mov rax, qword[rbp - 120]
        mov rcx, qword[rbp - 80]
        movzx r15d, word[rax + 2*rcx]
        mov rax, qword[rbp - 88]
        mov r13d, dword[rax + 8*rcx]
        add r13, qword[rbp - 112]
        mov rdi, r13
        call length
        test r15d, r15d
        je objtool_LBB2_684
        cmp dword[rbp - 56], r15d
        jb objtool_LBB2_684
        mov r12d, eax
        dec r15d
        imul rax, r15, 36
        lea rcx, [archive]
        mov eax, dword[rax + rcx + 76]
        mov rcx, qword[rbp - 88]
        mov rdx, qword[rbp - 80]
        cmp eax, dword[rcx + 8*rdx + 4]
        jne objtool_LBB2_684
        inc r12d
        mov eax, dword[rbp - 104]
        sub eax, dword[rbp - 96]
        cmp r12d, eax
        ja objtool_LBB2_684
        add r14, rbx
        mov rdi, r13
        mov rsi, r14
        call same
        test eax, eax
        je objtool_LBB2_684
        add dword[rbp - 96], r12d
        inc qword[rbp - 80]
        jmp objtool_LBB2_774
objtool_LBB2_781:
        mov eax, dword[rbp - 96]
        cmp dword[rbp - 104], eax
        je objtool_LBB2_557
        mov ecx, dword[rbp - 96]
        inc ecx
        lea rax, [objtool_L_str_135]
        cmp ecx, dword[rbp - 104]
        jne objtool_LBB2_685
        xor ecx, ecx
        cmp byte[rbx + r14], 0
        sete cl
        jmp objtool_LBB2_556
objtool_LBB2_784:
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
objtool_LBB2_785:
        mov qword[rbp - 216], rax
        jmp objtool_LBB2_830
objtool_LBB2_786:
        cmp ecx, 4
        jne objtool_LBB2_796
        lea rcx, [output_format]
        jmp objtool_LBB2_798
objtool_LBB2_788:
        cmp dword[rbp - 216], 0
        jne objtool_LBB2_830
        test byte[quiet_address], 1
        jne objtool_LBB2_830
        lea r15, [addresses]
        mov eax, dword[address_count]
        xor ecx, ecx
        mov qword[rbp - 216], rcx
        lea rbx, [objtool_L_str_10]
        lea r14, [objtool_L_str_3]
        xor r12d, r12d
objtool_LBB2_791:
        movsxd rcx, eax
        cmp r12, rcx
        jge objtool_LBB2_830
        cmp byte[r15 + 18], 0
        jne objtool_LBB2_794
        mov rdi, rbx
        call print
        mov rdi, qword[r15]
        call print
        mov rdi, r14
        call print
        mov eax, dword[address_count]
objtool_LBB2_794:
        inc r12
        add r15, 24
        jmp objtool_LBB2_791
objtool_LBB2_795:
        lea rdi, [objtool_L_str_8]
        jmp objtool_LBB2_829
objtool_LBB2_796:
        xor edx, edx
        cmp ecx, 1
        sete dl
        inc edx
        jmp objtool_LBB2_799
objtool_LBB2_797:
        push 1
        pop rax
        lea rcx, [input_format]
objtool_LBB2_798:
        mov dword[rcx], 1
        push 2
        pop rdx
        push 1
        pop rcx
objtool_LBB2_799:
        mov edi, dword[address_count]
        xor r11d, r11d
        test edi, edi
        cmovle edi, r11d
        imul rdi, rdi, 24
        add rdi, 24
        lea r8, [addresses]
objtool_LBB2_800:
        lea r9, [r11 + 24]
        cmp rdi, r9
        je objtool_LBB2_803
        movzx r10d, byte[r11 + r8 + 17]
        mov r11, r9
        test edx, r10d
        jne objtool_LBB2_800
        lea rax, [objtool_L_str_89]
        jmp objtool_LBB2_826
objtool_LBB2_803:
        cmp ecx, 1
        je objtool_LBB2_810
        test byte[padding], 1
        je objtool_LBB2_810
        cmp eax, 1
        jne objtool_LBB2_825
        cmp ecx, 3
        je objtool_LBB2_825
        test byte[editing], 1
        jne objtool_LBB2_825
        cmp dword[dwo], 0
        jne objtool_LBB2_825
        test byte[debug_only], 1
        jne objtool_LBB2_825
objtool_LBB2_810:
        mov eax, dword[stride]
        test eax, eax
        mov ecx, dword[rbp - 156]
        jne objtool_LBB2_821
        test ecx, ecx
        jne objtool_LBB2_821
        cmp dword[rbp - 192], 0
        jne objtool_LBB2_821
objtool_LBB2_813:
        mov eax, dword[file_count]
        xor r13d, r13d
        test eax, eax
        je objtool_LBB2_361
        cmp eax, 2
        jl objtool_LBB2_817
        test esi, esi
        je objtool_LBB2_817
        cmp qword[output_path], 0
        jne objtool_LBB2_361
objtool_LBB2_817:
        test esi, esi
        je objtool_LBB2_839
        mov eax, dword[rule_count]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        imul rdx, rax, 48
        push 1
        pop rdi
        xor eax, eax
        lea r8, [rules]
objtool_LBB2_819:
        cmp rdx, rcx
        je objtool_LBB2_831
        cmp dword[rcx + r8], 4
        cmove eax, edi
        add rcx, 48
        jmp objtool_LBB2_819
objtool_LBB2_821:
        test ecx, ecx
        je objtool_LBB2_824
        sub eax, dword[lane]
        jbe objtool_LBB2_824
        cmp dword[lane_width], eax
        jbe objtool_LBB2_813
objtool_LBB2_824:
        lea rax, [objtool_L_str_91]
        jmp objtool_LBB2_826
objtool_LBB2_825:
        lea rax, [objtool_L_str_90]
objtool_LBB2_826:
        mov qword[option_error], rax
objtool_LBB2_827:
        test esi, esi
        lea rax, [objtool_L_str_1]
        lea rdi, [objtool_L_str]
        cmove rdi, rax
objtool_LBB2_828:
        call print
        lea rdi, [objtool_L_str_2]
        call print
        mov rdi, qword[option_error]
        call print
        lea rdi, [objtool_L_str_3]
objtool_LBB2_829:
        call print
objtool_LBB2_830:
        mov rax, qword[rbp - 216]
        add rsp, 360
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB2_831:
        cmp dword[dwo], 0
        jne objtool_LBB2_842
        test byte[debug_only], 1
        jne objtool_LBB2_842
        test byte[debug], 1
        jne objtool_LBB2_842
        test byte[unused], 1
        jne objtool_LBB2_842
        test byte[locals], 1
        jne objtool_LBB2_842
        test byte[temporary], 1
        jne objtool_LBB2_842
        test eax, eax
        jne objtool_LBB2_842
        mov byte[all], 1
        jmp objtool_LBB2_842
objtool_LBB2_839:
        cmp eax, 2
        jne objtool_LBB2_841
        mov dword[file_count], 1
        mov rax, qword[files+8]
        mov qword[output_path], rax
        jmp objtool_LBB2_842
objtool_LBB2_841:
        jg objtool_LBB2_361
objtool_LBB2_842:
        push 1
        pop r13
        cmp byte[all], 0
        jne objtool_LBB2_844
        test byte[unused], 1
        je objtool_LBB2_361
objtool_LBB2_844:
        mov byte[debug], 1
        jmp objtool_LBB2_361
objtool_LBB2_845:
        cmp dword[rbp - 48], 263
        lea rax, [objtool_L_str_82]
        lea rcx, [objtool_L_str_81]
        cmovne rcx, rax
        mov qword[rbp - 248], rcx
objtool_LBB2_846:
        mov rax, qword[rbp - 248]
        jmp objtool_LBB2_848
objtool_LBB2_847:
        lea rax, [objtool_L_str_97]
objtool_LBB2_848:
        mov qword[option_error], rax
objtool_LBB2_849:
        mov esi, dword[rbp - 72]
        jmp objtool_LBB2_827
objtool_LBB2_850:
        cmp qword[option_error], 0
        mov esi, dword[rbp - 72]
        jne objtool_LBB2_827
        lea rax, [objtool_L_str_78]
        jmp objtool_LBB2_826
objtool_LBB2_852:
        lea rax, [objtool_L_str_79]
        jmp objtool_LBB2_848
objtool_LBB2_853:
        xor r13d, r13d
        jmp objtool_LBB2_360
objtool_LBB2_854:
        cmp dword[rbp - 48], 6
        lea rax, [objtool_L_str_98]
        lea rcx, [objtool_L_str_99]
        cmove rcx, rax
        mov qword[option_error], rcx
        jmp objtool_LBB2_849
objtool_LBB2_855:
        lea rax, [objtool_L_str_106]
        mov qword[option_error], rax
        jmp objtool_LBB2_360
objtool_LBB2_856:
        lea rax, [objtool_L_str_109]
        jmp objtool_LBB2_848
objtool_LBB2_857:
        cmp qword[option_error], 0
        mov esi, dword[rbp - 72]
        jne objtool_LBB2_827
        lea rax, [objtool_L_str_83]
        jmp objtool_LBB2_826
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
        lea rsi, [objtool_L_str_92]
        call same
        test eax, eax
        je objtool_LBB7_3
        push 1
        jmp objtool_LBB7_2
objtool_LBB7_3:
        lea rsi, [objtool_L_str_93]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB7_5
        push 4
        jmp objtool_LBB7_2
objtool_LBB7_5:
        lea rsi, [objtool_L_str_94]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB7_7
        push 2
        jmp objtool_LBB7_2
objtool_LBB7_7:
        lea rsi, [objtool_L_str_95]
        mov rdi, rbx
        call same
        test eax, eax
        je objtool_LBB7_9
        push 3
objtool_LBB7_2:
        pop rax
objtool_LBB7_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
objtool_LBB7_9:
        lea rsi, [objtool_L_str_96]
        mov rdi, rbx
        call same
        mov ecx, eax
        xor eax, eax
        cmp ecx, 1
        sbb eax, eax
        or eax, 3
        jmp objtool_LBB7_10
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
        lea rax, [objtool_L_str_117]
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
        lea rsi, [objtool_L_str_118]
        call same
        test eax, eax
        je objtool_LBB11_37
        or r12d, 2
        jmp objtool_LBB11_33
objtool_LBB11_37:
        mov rdi, r13
        lea rsi, [objtool_L_str_119]
        call same
        test eax, eax
        je objtool_LBB11_39
        or r12d, 4
        jmp objtool_LBB11_33
objtool_LBB11_39:
        mov rdi, r13
        lea rsi, [objtool_L_str_120]
        call same
        test eax, eax
        je objtool_LBB11_41
        or dword[rbp - 48], 1
        jmp objtool_LBB11_33
objtool_LBB11_41:
        mov rdi, r13
        lea rsi, [objtool_L_str_121]
        call same
        test eax, eax
        je objtool_LBB11_43
        or dword[rbp - 48], 2
        jmp objtool_LBB11_33
objtool_LBB11_43:
        mov rdi, r13
        lea rsi, [objtool_L_str_122]
        call same
        test eax, eax
        jne objtool_LBB11_33
        mov rdi, r13
        lea rsi, [objtool_L_str_123]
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
        lea rcx, [objtool_L_str_106]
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
        lea rax, [objtool_L_str_107]
        jmp objtool_LBB14_12
objtool_LBB14_11:
        lea rax, [objtool_L_str_108]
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
        sub rsp, 488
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
        lea r12, [objtool_L_str_161]
        cmp byte[debug_only], 0
        jne objtool_LBB18_61
        test byte[editing], 1
        jne objtool_LBB18_61
        cmp dword[dwo], 0
        jne objtool_LBB18_61
objtool_LBB18_7:
        and dword[sec_count], 0
        and dword[shstrings], 0
        and dword[shndx], 0
        and dword[strtab], 0
        and dword[symtab], 0
        and dword[symcount], 0
        and dword[used], 0
        xor eax, eax
        cmp dword[hex_input], eax
        je objtool_LBB18_62
        push 5
        pop r15
        mov r9, qword[new_symbols]
        mov eax, dword[input_size]
        mov dword[rbp - 72], eax
        mov rax, qword[source_bytes]
        mov qword[rbp - 64], rax
        mov rax, qword[result_bytes]
        mov qword[rbp - 112], rax
        mov rax, qword[pad_to]
        mov qword[rbp - 176], rax
        mov dil, byte[gap_byte]
        mov ecx, 4294967256
        add rcx, 40
        lea r12, [objtool_L_str_162]
        xor eax, eax
        xor esi, esi
        mov qword[rbp - 160], rsi
        mov qword[rbp - 80], r9
        mov byte[rbp - 136], dil
        mov rbx, qword[rbp - 64]
objtool_LBB18_9:
        cmp eax, 2
        je objtool_LBB18_303
        mov dword[rbp - 152], eax
        mov qword[rbp - 96], rcx
        xor r11d, r11d
        mov dword[rbp - 128], 0
        xor eax, eax
        xor ecx, ecx
        mov qword[rbp - 120], rcx
        xor ecx, ecx
        mov qword[rbp - 88], rcx
objtool_LBB18_11:
        cmp r11d, dword[rbp - 72]
        jae objtool_LBB18_48
        mov ecx, r11d
        inc r11d
        mov rsi, qword[rbp - 64]
        movzx ecx, byte[rsi + rcx]
        cmp ecx, 10
        je objtool_LBB18_11
        cmp ecx, 13
        je objtool_LBB18_11
        test eax, eax
        jne objtool_LBB18_61
        cmp cl, 58
        jne objtool_LBB18_61
        xor r8d, r8d
        xor edi, edi
objtool_LBB18_17:
        mov edx, r15d
        mov eax, r11d
        cmp r8, rdx
        jae objtool_LBB18_22
        lea r13d, [r11 + 2]
        cmp r13d, dword[rbp - 72]
        ja objtool_LBB18_60
        inc r11d
        mov dword[rbp - 56], edi
        movzx edi, byte[rbx + rax]
        mov r12, r11
        mov qword[rbp - 48], r8
        call ihex_digit
        mov r14d, eax
        movzx edi, byte[rbx + r12]
        call ihex_digit
        mov r8, qword[rbp - 48]
        mov edi, dword[rbp - 56]
        test r14d, r14d
        js objtool_LBB18_60
        test eax, eax
        js objtool_LBB18_60
        shl r14d, 4
        or eax, r14d
        mov byte[rbp + r8 - 528], al
        test r8, r8
        movzx ecx, byte[rbp - 528]
        mov edx, ecx
        mov esi, 0
        cmovne edx, esi
        add r15d, edx
        movzx eax, al
        add edi, eax
        inc r8
        mov r11d, r13d
        jmp objtool_LBB18_17
objtool_LBB18_22:
        test dil, dil
        jne objtool_LBB18_60
        cmp r11d, dword[rbp - 72]
        jae objtool_LBB18_26
        mov rdx, qword[rbp - 64]
        movzx eax, byte[rdx + rax]
        cmp eax, 13
        je objtool_LBB18_26
        cmp eax, 10
        jne objtool_LBB18_60
objtool_LBB18_26:
        movzx esi, byte[rbp - 527]
        shl esi, 8
        movzx edi, byte[rbp - 526]
        lea r8d, [rsi + rdi]
        mov al, byte[rbp - 525]
        test al, al
        je objtool_LBB18_31
        test r8d, r8d
        jne objtool_LBB18_60
        cmp al, 1
        mov dil, byte[rbp - 136]
        jne objtool_LBB18_39
        test cl, cl
        jne objtool_LBB18_39
        push 1
        pop rax
        jmp objtool_LBB18_42
objtool_LBB18_31:
        test cl, cl
        je objtool_LBB18_60
        movzx eax, cl
        lea ecx, [r8 + rax]
        cmp ecx, 65536
        ja objtool_LBB18_60
        mov rcx, qword[rbp - 120]
        mov rdx, qword[rbp - 88]
        add rdx, rcx
        mov ecx, r8d
        add rcx, rdx
        lea r8, [rcx + rax]
        mov r9, 4294967296
        cmp r8, r9
        ja objtool_LBB18_60
        cmp dword[rbp - 152], 0
        je objtool_LBB18_46
        add esi, edi
        add rdx, rsi
        sub rdx, qword[rbp - 96]
        xor esi, esi
        mov r9, qword[rbp - 80]
objtool_LBB18_36:
        cmp rax, rsi
        je objtool_LBB18_47
        lea rdi, [rdx + rsi]
        mov ecx, edi
        and cl, 7
        push 1
        pop r8
        shl r8d, cl
        mov ecx, edi
        shr ecx, 3
        movzx r9d, byte[r9 + rcx]
        mov r10d, edi
        and r10d, 7
        bt r9d, r10d
        jb objtool_LBB18_60
        or r8b, r9b
        mov r9, qword[rbp - 80]
        mov byte[r9 + rcx], r8b
        mov cl, byte[rbp + rsi - 524]
        mov edi, edi
        mov r8, qword[rbp - 112]
        mov byte[r8 + rdi], cl
        inc rsi
        jmp objtool_LBB18_36
objtool_LBB18_39:
        lea edx, [rax - 2]
        test dl, -3
        jne objtool_LBB18_43
        cmp cl, 2
        jne objtool_LBB18_43
        movzx ecx, word[rbp - 524]
        rol cx, 8
        movzx ecx, cx
        mov edx, ecx
        shl edx, 4
        shl ecx, 16
        cmp al, 2
        mov rax, qword[rbp - 120]
        cmovne rax, rcx
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 88]
        cmove rax, rdx
        mov qword[rbp - 88], rax
        xor eax, eax
objtool_LBB18_42:
        lea r12, [objtool_L_str_162]
        push 5
        pop r15
        mov r9, qword[rbp - 80]
        jmp objtool_LBB18_11
objtool_LBB18_43:
        add al, -3
        test al, -3
        lea r12, [objtool_L_str_162]
        jne objtool_LBB18_61
        cmp cl, 4
        jne objtool_LBB18_61
        xor eax, eax
        cmp dword[rbp - 128], 0
        push 1
        pop rcx
        mov dword[rbp - 128], ecx
        push 5
        pop r15
        mov r9, qword[rbp - 80]
        je objtool_LBB18_11
        jmp objtool_LBB18_61
objtool_LBB18_46:
        mov rax, qword[rbp - 96]
        cmp rax, rcx
        cmovae rax, rcx
        mov qword[rbp - 96], rax
        mov rax, qword[rbp - 160]
        cmp rax, r8
        cmovbe rax, r8
        mov qword[rbp - 160], rax
        xor eax, eax
        lea r12, [objtool_L_str_162]
        push 5
        pop r15
        mov r9, qword[rbp - 80]
        mov dil, byte[rbp - 136]
        jmp objtool_LBB18_11
objtool_LBB18_47:
        xor eax, eax
        lea r12, [objtool_L_str_162]
        push 5
        pop r15
        mov dil, byte[rbp - 136]
        jmp objtool_LBB18_11
objtool_LBB18_48:
        test eax, eax
        mov rcx, qword[rbp - 96]
        je objtool_LBB18_61
        mov eax, dword[rbp - 152]
        test eax, eax
        jne objtool_LBB18_59
        mov rsi, qword[rbp - 160]
        test rsi, rsi
        cmove rcx, rsi
        mov rax, qword[rbp - 176]
        cmp rax, rsi
        cmova rsi, rax
        mov rax, 4294967296
        cmp rsi, rax
        ja objtool_LBB18_61
        mov rax, rsi
        mov qword[rbp - 160], rax
        sub rax, rcx
        cmp rax, 67108864
        ja objtool_LBB18_61
        mov r8, rcx
        mov dword[used], eax
        xor ecx, ecx
objtool_LBB18_53:
        cmp rax, rcx
        je objtool_LBB18_55
        mov rsi, qword[rbp - 112]
        mov byte[rsi + rcx], dil
        inc rcx
        jmp objtool_LBB18_53
objtool_LBB18_55:
        add rax, 7
        shr rax, 3
        xor ecx, ecx
objtool_LBB18_56:
        cmp rax, rcx
        je objtool_LBB18_58
        mov byte[r9 + rcx], 0
        inc rcx
        jmp objtool_LBB18_56
objtool_LBB18_58:
        mov rcx, r8
        mov eax, dword[rbp - 152]
objtool_LBB18_59:
        inc eax
        jmp objtool_LBB18_9
objtool_LBB18_60:
        lea r12, [objtool_L_str_162]
objtool_LBB18_61:
        mov rax, r12
        add rsp, 488
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB18_62:
        mov ebx, dword[input_size]
        cmp rbx, 4
        jae objtool_LBB18_64
        xor eax, eax
        jmp objtool_LBB18_65
objtool_LBB18_64:
        mov rax, qword[source_bytes]
        cmp dword[rax], 1179403647
        sete al
objtool_LBB18_65:
        mov ecx, dword[input_format]
        mov r14, 12884901888
        push -1
        pop r13
        cmp ecx, 2
        je objtool_LBB18_78
        cmp ecx, 1
        jne objtool_LBB18_77
        xor eax, eax
        lea rcx, [hdr]
objtool_LBB18_68:
        cmp rax, 64
        je objtool_LBB18_70
        mov byte[rax + rcx], 0
        inc rax
        jmp objtool_LBB18_68
objtool_LBB18_70:
        lea rdi, [hdr]
        lea rsi, [objtool_L_str_180]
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
        je objtool_LBB18_105
        mov qword[rbp - 112], r13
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
        mov qword[rbp - 72], rcx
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
        mov qword[rbp - 96], rdx
        mov qword[rdx + 248], rax
        mov rcx, qword[names]
        lea rax, [objtool_L_str_181]
        mov qword[rcx + 8], rax
        lea rax, [objtool_L_str_182]
        mov qword[rcx + 16], rax
        lea rax, [objtool_L_str_183]
        mov qword[rcx + 24], rax
        lea rax, [objtool_L_str_184]
        mov qword[rbp - 64], rcx
        mov qword[rcx + 32], rax
        mov rcx, qword[source_bytes]
        mov rax, qword[payload]
        mov qword[rbp - 152], rcx
        mov qword[rax + 8], rcx
        lea rcx, [resource_sym]
        mov qword[rbp - 80], rax
        mov qword[rax + 16], rcx
        lea rax, [objtool_L_str_185]
        mov qword[resource_name], rax
        xor r13d, r13d
        push 95
        pop r14
objtool_LBB18_72:
        cmp r13, 3
        je objtool_LBB18_279
        imul rbx, r13, 4120
        lea r15, [resource_keys]
        lea rdi, [r15 + rbx]
        mov qword[rbp - 56], rdi
        lea rsi, [objtool_L_str_186]
        push 8
        pop rdx
        call memcpy
        lea r12, [rbx + r15]
        add r12, 8
        mov rax, qword[rbp - 48]
objtool_LBB18_74:
        mov cl, byte[rax]
        test cl, cl
        je objtool_LBB18_76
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
        jmp objtool_LBB18_74
objtool_LBB18_76:
        cmp r13, 1
        lea rbx, [objtool_L_str_189]
        lea rax, [objtool_L_str_188]
        cmove rbx, rax
        test r13, r13
        lea rax, [objtool_L_str_187]
        cmove rbx, rax
        mov r15, qword[rbp - 72]
        cmove r15, r13
        mov rdi, rbx
        call length
        lea edx, [rax + 1]
        mov rdi, r12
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
        mov qword[rcx + rsi + 8], r15
        and qword[rcx + rsi + 16], 0
        mov r13, rax
        jmp objtool_LBB18_72
objtool_LBB18_77:
        test ecx, ecx
        sete cl
        and cl, al
        cmp cl, 1
        jne objtool_LBB18_94
objtool_LBB18_78:
        lea r12, [objtool_L_str_164]
        cmp ebx, 64
        jb objtool_LBB18_61
        mov r14, qword[source_bytes]
        lea r15, [hdr]
        push 64
        pop rdx
        mov rdi, r15
        mov rsi, r14
        call memcpy
        lea rsi, [objtool_L_str_180]
        mov rdi, r15
        call starts
        test eax, eax
        je objtool_LBB18_61
        cmp word[hdr+18], 62
        jne objtool_LBB18_61
        cmp dword[hdr+20], 1
        jne objtool_LBB18_61
        cmp word[hdr+52], 64
        jne objtool_LBB18_61
        cmp word[hdr+58], 64
        jne objtool_LBB18_61
        movzx r12d, word[hdr+60]
        cmp r12w, -257
        ja objtool_LBB18_93
        mov r15, qword[hdr+40]
        cmp r15, 64
        jb objtool_LBB18_93
        mov eax, r15d
        and eax, 7
        jne objtool_LBB18_93
        sub rbx, r15
        jb objtool_LBB18_93
        cmp rbx, 64
        jb objtool_LBB18_93
        mov qword[rbp - 112], r13
        movzx r13d, word[hdr+16]
        cmp r13w, 1
        je objtool_LBB18_92
        call dump_only
        test eax, eax
        sete al
        cmp dword[output_format], 1
        setne cl
        add r13d, -4
        cmp r13w, -2
        jb objtool_LBB18_93
        and al, cl
        jne objtool_LBB18_93
objtool_LBB18_92:
        add r14, r15
        lea r15, [rbp - 528]
        push 64
        pop rdx
        mov rdi, r15
        mov rsi, r14
        call memcpy
        cmp dword[r15 + 4], 0
        je objtool_LBB18_113
objtool_LBB18_93:
        lea r12, [objtool_L_str_164]
        jmp objtool_LBB18_61
objtool_LBB18_94:
        mov qword[rbp - 112], r13
        xor r14d, r14d
        mov r15d, 0
        cmp ebx, 64
        jb objtool_LBB18_96
        mov rax, qword[source_bytes]
        cmp word[rax], 23117
        sete r15b
objtool_LBB18_96:
        call big_object
        mov r13d, eax
        test r15b, r15b
        je objtool_LBB18_101
        mov rax, qword[source_bytes]
        mov r14d, dword[rax + 60]
        lea r12, [objtool_L_str_165]
        cmp ebx, r14d
        jb objtool_LBB18_61
        mov rcx, rbx
        sub rcx, r14
        cmp rcx, 24
        jb objtool_LBB18_61
        cmp dword[rax + r14], 17744
        jne objtool_LBB18_61
        add r14d, 4
objtool_LBB18_101:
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
        lea r12, [objtool_L_str_165]
        cmp ebx, r14d
        jb objtool_LBB18_61
        mov r9d, r14d
        mov rax, rbx
        sub rax, r9
        cmp rax, rcx
        jb objtool_LBB18_61
        mov rax, qword[source_bytes]
        lea r12, [rax + r9]
        add rax, r9
        add rax, 6
        test r13d, r13d
        cmove rax, r12
        movzx r14d, word[rax]
        je objtool_LBB18_106
        mov r10d, dword[r12 + 44]
        xor eax, eax
        jmp objtool_LBB18_107
objtool_LBB18_105:
        lea r12, [objtool_L_str_163]
        jmp objtool_LBB18_61
objtool_LBB18_106:
        movzx r10d, word[r12 + 2]
        movzx eax, word[r12 + 16]
objtool_LBB18_107:
        cmp r14w, -31132
        setne dl
        cmp r14w, 332
        setne sil
        test dl, sil
        jne objtool_LBB18_163
        test r10d, r10d
        je objtool_LBB18_163
        test r13d, r13d
        je objtool_LBB18_115
        xor edx, edx
        lea rsi, [coff_read.uuid]
objtool_LBB18_111:
        cmp rdx, 16
        je objtool_LBB18_128
        mov dil, byte[r12 + rdx + 12]
        lea r8, [rdx + 1]
        cmp dil, byte[rdx + rsi]
        mov rdx, r8
        je objtool_LBB18_111
        jmp objtool_LBB18_163
objtool_LBB18_113:
        movzx eax, r12w
        mov dword[sec_count], eax
        mov rcx, qword[rbp - 496]
        test eax, eax
        je objtool_LBB18_132
        test rcx, rcx
        jne objtool_LBB18_93
        jmp objtool_LBB18_134
objtool_LBB18_115:
        cmp r10d, 65280
        setb dl
        or dl, r15b
        cmp dl, 1
        jne objtool_LBB18_163
objtool_LBB18_116:
        add r9d, ecx
        add r9d, eax
        cmp ebx, r9d
        jb objtool_LBB18_163
        mov ecx, r10d
        imul rcx, rcx, 40
        sub rbx, r9
        cmp rbx, rcx
        jb objtool_LBB18_163
        test r15b, r15b
        mov qword[rbp - 120], r10
        je objtool_LBB18_154
        cmp eax, 2
        jb objtool_LBB18_163
        xor ecx, ecx
        cmp r14w, -31132
        sete cl
        movzx edx, word[r12 + 20]
        shl ecx, 8
        add ecx, 267
        cmp ecx, edx
        jne objtool_LBB18_163
        mov qword[rbp - 56], r9
        cmp byte[padding], 0
        jne objtool_LBB18_124
        cmp dword[address_count], 0
        jne objtool_LBB18_124
        cmp dword[hex_output], 0
        je objtool_LBB18_155
objtool_LBB18_124:
        cmp eax, 32
        jb objtool_LBB18_163
        mov eax, dword[r12 + 48]
        mov qword[rbp - 72], rax
        cmp r14w, -31132
        jne objtool_LBB18_127
        mov rcx, qword[rbp - 72]
        shl rcx, 32
        mov eax, dword[r12 + 44]
        or rcx, rax
        mov qword[rbp - 72], rcx
objtool_LBB18_127:
        mov r10, qword[rbp - 120]
        jmp objtool_LBB18_156
objtool_LBB18_128:
        cmp dword[r12 + 28], 0
        jne objtool_LBB18_163
        cmp dword[r12 + 32], 0
        jne objtool_LBB18_163
        cmp dword[r12 + 36], 0
        jne objtool_LBB18_163
        cmp dword[r12 + 40], 0
        jne objtool_LBB18_163
        jmp objtool_LBB18_116
objtool_LBB18_132:
        lea rax, [rcx - 1048577]
        cmp rax, -983297
        jb objtool_LBB18_93
        mov dword[sec_count], ecx
        mov eax, ecx
objtool_LBB18_134:
        movzx ecx, word[hdr+62]
        mov dword[shstrings], ecx
        cmp ecx, 65535
        je objtool_LBB18_137
        cmp cx, -257
        ja objtool_LBB18_93
        cmp dword[rbp - 488], 0
        je objtool_LBB18_139
        jmp objtool_LBB18_93
objtool_LBB18_137:
        mov ecx, dword[rbp - 488]
        cmp ecx, 65280
        jb objtool_LBB18_93
        mov dword[shstrings], ecx
objtool_LBB18_139:
        cmp ecx, eax
        jae objtool_LBB18_93
        cmp eax, 2
        jb objtool_LBB18_93
        test ecx, ecx
        je objtool_LBB18_93
        mov eax, eax
        shl rax, 6
        cmp rbx, rax
        jb objtool_LBB18_93
        call section_tables
        test eax, eax
        je objtool_LBB18_93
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
        mov qword[rbp - 80], rcx
        lea rcx, [rbx + 112]
        push 1
        pop rdx
        mov qword[rbp - 96], rbx
objtool_LBB18_145:
        cmp rdx, r12
        jae objtool_LBB18_204
        cmp dword[rcx - 8], r12d
        jae objtool_LBB18_93
        mov rsi, qword[rcx]
        lea rdi, [rsi - 1]
        test rsi, rdi
        jne objtool_LBB18_93
        cmp dword[rcx - 44], 8
        jne objtool_LBB18_150
        xor esi, esi
        jmp objtool_LBB18_153
objtool_LBB18_150:
        mov rsi, qword[rcx - 24]
        mov rdi, rax
        sub rdi, rsi
        jb objtool_LBB18_93
        cmp rdi, qword[rcx - 16]
        jb objtool_LBB18_93
        add rsi, qword[rbp - 152]
objtool_LBB18_153:
        mov rdi, qword[rbp - 80]
        mov qword[rdi + 8*rdx], rsi
        inc rdx
        add rcx, 64
        jmp objtool_LBB18_145
objtool_LBB18_154:
        mov qword[rbp - 56], r9
objtool_LBB18_155:
        xor eax, eax
        mov qword[rbp - 72], rax
objtool_LBB18_156:
        lea ebx, [r10 + 1]
        mov dword[original_count], ebx
        imul edi, ebx, 101
        call section_workspace
        test eax, eax
        je objtool_LBB18_163
        mov rcx, qword[sections]
        mov eax, ebx
        mov rdx, rax
        shl rdx, 6
        mov qword[rbp - 96], rcx
        add rdx, rcx
        mov qword[names], rdx
        mov qword[rbp - 64], rdx
        lea rcx, [rdx + 8*rax]
        mov qword[payload], rcx
        mov qword[rbp - 80], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_original], rcx
        mov qword[rbp - 184], rcx
        lea rcx, [rcx + 8*rax]
        mov qword[coff_index], rcx
        lea rdx, [rcx + 4*rax]
        mov qword[rbp - 216], rdx
        mov qword[coff_names], rdx
        shl rax, 2
        xor edx, edx
        mov r9, qword[rbp - 56]
        mov r10, qword[rbp - 120]
objtool_LBB18_158:
        cmp rax, rdx
        je objtool_LBB18_160
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB18_158
objtool_LBB18_160:
        movzx eax, r15b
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
        and al, r15b
        cmp al, 1
        jne objtool_LBB18_164
        mov eax, dword[r12 + 36]
        test rax, rax
        je objtool_LBB18_164
        add rax, qword[rbp - 72]
        mov qword[hdr+24], rax
        jae objtool_LBB18_164
objtool_LBB18_163:
        lea r12, [objtool_L_str_165]
        jmp objtool_LBB18_61
objtool_LBB18_164:
        lea rax, [r12 + 48]
        add r12, 8
        test r13d, r13d
        cmovne r12, rax
        mov eax, r9d
        mov ecx, dword[r12]
        mov esi, dword[r12 + 4]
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
        mov byte[rbp - 97], dil
        mov qword[rbp - 152], rcx
        add rsi, rcx
        mov qword[rbp - 256], rsi
        cmp qword[alloc_prefix], 0
        setne al
        cmp dword[output_format], 1
        setne cl
        and cl, al
        mov byte[rbp - 232], cl
        mov ecx, 4294967256
        or rcx, 39
        cmp r14w, -31132
        push -1
        pop rax
        cmove rcx, rax
        sub rcx, qword[rbp - 72]
        mov qword[rbp - 224], rcx
        push 1
        pop r8
        xor ebx, ebx
        mov qword[rbp - 56], r9
        mov qword[rbp - 168], rdx
objtool_LBB18_165:
        cmp r8d, r10d
        ja objtool_LBB18_252
        imul esi, r8d, 40
        add esi, -40
        mov r10d, dword[r9 + rsi + 16]
        mov ecx, dword[r9 + rsi + 20]
        mov edi, dword[r9 + rsi + 36]
        test rcx, rcx
        je objtool_LBB18_171
        cmp edx, ecx
        jb objtool_LBB18_163
        mov rax, rdx
        sub rax, rcx
        cmp rax, r10
        jb objtool_LBB18_163
        test r10d, r10d
        je objtool_LBB18_171
        cmp ecx, dword[rbp - 208]
        jb objtool_LBB18_163
objtool_LBB18_171:
        test r10d, r10d
        je objtool_LBB18_174
        test ecx, ecx
        jne objtool_LBB18_174
        mov eax, edi
        and eax, 128
        je objtool_LBB18_163
objtool_LBB18_174:
        add rsi, r9
        test r15b, r15b
        mov qword[rbp - 88], rbx
        mov qword[rbp - 176], rcx
        mov dword[rbp - 136], edi
        je objtool_LBB18_176
        mov eax, dword[rsi + 8]
        cmp eax, r10d
        mov ecx, r10d
        cmovb ecx, eax
        test eax, eax
        cmove ecx, r10d
        mov eax, ecx
        mov qword[rbp - 128], rax
        jmp objtool_LBB18_177
objtool_LBB18_176:
        mov qword[rbp - 128], r10
objtool_LBB18_177:
        mov dword[rbp - 160], r8d
        mov r13d, r8d
        lea r12, [8*r13]
        add r12, r13
        mov rbx, qword[rbp - 216]
        lea r14, [rbx + r12]
        mov rdi, r14
        push 8
        pop rdx
        mov qword[rbp - 48], rsi
        call memcpy
        mov r11, qword[rbp - 48]
        mov byte[rbx + r12 + 8], 0
        mov rax, qword[rbp - 64]
        mov qword[rax + 8*r13], r14
        cmp byte[r11], 47
        mov r9, qword[rbp - 56]
        mov rbx, qword[rbp - 88]
        mov r12d, dword[rbp - 136]
        jne objtool_LBB18_189
        mov ecx, ebx
        add rcx, r9
        xor eax, eax
        push 1
        pop rdx
        mov r8, qword[rbp - 256]
objtool_LBB18_179:
        cmp rdx, 8
        je objtool_LBB18_183
        movzx esi, byte[rcx + rdx]
        test esi, esi
        je objtool_LBB18_183
        lea edi, [rsi - 58]
        cmp dil, -10
        jb objtool_LBB18_163
        imul eax, eax, 10
        add eax, esi
        add eax, -48
        inc rdx
        jmp objtool_LBB18_179
objtool_LBB18_183:
        cmp byte[rbp - 97], 0
        je objtool_LBB18_163
        cmp eax, 4
        jb objtool_LBB18_163
        mov ecx, dword[r8]
        cmp eax, ecx
        jae objtool_LBB18_163
        cmp qword[rbp - 248], rcx
        jb objtool_LBB18_163
        cmp byte[r8 + rcx - 1], 0
        jne objtool_LBB18_163
        mov r14d, eax
        add r14, r8
        mov rax, qword[rbp - 64]
        mov qword[rax + 8*r13], r14
objtool_LBB18_189:
        mov rax, qword[rbp - 184]
        mov qword[rax + 8*r13], r14
        test r12b, 96
        setne r14b
        test r12w, 2560
        sete al
        cmp byte[rbp - 232], 0
        mov qword[rbp - 192], r13
        je objtool_LBB18_197
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax + 8*r13]
        mov qword[rbp - 200], rdi
        lea rsi, [objtool_L_str_192]
        call starts
        mov r14b, 1
        mov cl, 1
        test eax, eax
        mov r13, qword[rbp - 128]
        jne objtool_LBB18_195
        mov rdi, qword[rbp - 200]
        lea rsi, [objtool_L_str_193]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB18_195
        mov rdi, qword[rbp - 200]
        lea rsi, [objtool_L_str_194]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB18_195
        mov rdi, qword[rbp - 200]
        lea rsi, [objtool_L_str_195]
        call starts
        mov cl, 1
        test eax, eax
        jne objtool_LBB18_195
        mov rdi, qword[rbp - 200]
        lea rsi, [objtool_L_str_196]
        call starts
        test eax, eax
        setne cl
objtool_LBB18_195:
        test r12b, -96
        mov r9, qword[rbp - 56]
        mov r11, qword[rbp - 48]
        jne objtool_LBB18_198
        mov eax, r12d
        shr al, 6
        xor cl, 1
        and cl, al
        mov r14d, ecx
        jmp objtool_LBB18_198
objtool_LBB18_197:
        and r14b, al
        mov r13, qword[rbp - 128]
objtool_LBB18_198:
        mov edx, dword[r11 + 12]
        mov eax, r13d
        cmp qword[rbp - 72], 0
        mov r10, qword[rbp - 120]
        je objtool_LBB18_202
        test edx, edx
        je objtool_LBB18_202
        mov rcx, qword[rbp - 224]
        sub rcx, rdx
        setae sil
        cmp rcx, rax
        setae dil
        and dil, sil
        mov ecx, 0
        cmovne rcx, qword[rbp - 72]
        cmp dil, 1
        mov r8, qword[rbp - 96]
        jne objtool_LBB18_163
        add rdx, rcx
        jmp objtool_LBB18_203
objtool_LBB18_202:
        mov r8, qword[rbp - 96]
objtool_LBB18_203:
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
        mov r13, qword[rbp - 192]
        mov rcx, r13
        shl rcx, 6
        mov r12, qword[rbp - 176]
        test r12, r12
        push 8
        pop r11
        cmove edi, r11d
        and dword[r8 + rcx], 0
        mov dword[r8 + rcx + 4], edi
        movzx edi, r14b
        add edi, edi
        mov qword[r8 + rcx + 8], rdi
        mov qword[r8 + rcx + 16], rdx
        and qword[r8 + rcx + 24], 0
        mov qword[r8 + rcx + 32], rax
        and qword[r8 + rcx + 40], 0
        mov qword[r8 + rcx + 48], rsi
        and qword[r8 + rcx + 56], 0
        add r12, qword[rbp - 152]
        mov rax, qword[rbp - 80]
        mov qword[rax + 8*r13], r12
        mov r8d, dword[rbp - 160]
        inc r8d
        add ebx, 40
        mov rdx, qword[rbp - 168]
        jmp objtool_LBB18_165
objtool_LBB18_204:
        mov r13d, dword[shstrings]
        mov edi, r13d
        call strings
        test eax, eax
        je objtool_LBB18_93
        mov edx, dword[symtab]
        mov esi, dword[shndx]
        mov rax, r13
        shl rax, 6
        mov rcx, qword[rbp - 96]
        add rax, rcx
        add rax, 32
        mov qword[rbp - 56], rax
        mov rax, qword[names]
        mov qword[rbp - 64], rax
        movzx r15d, word[hdr+16]
        mov eax, dword[output_format]
        mov dword[rbp - 72], eax
        lea r14, [rcx + 120]
        push 1
        pop rbx
        mov dword[rbp - 120], esi
        mov dword[rbp - 48], esi
        mov dword[rbp - 136], edx
        mov dword[rbp - 128], edx
objtool_LBB18_206:
        cmp rbx, r12
        jae objtool_LBB18_253
        mov edi, dword[r14 - 56]
        mov rax, qword[rbp - 56]
        cmp qword[rax], rdi
        jbe objtool_LBB18_93
        mov rax, qword[rbp - 80]
        add rdi, qword[rax + 8*r13]
        mov rax, qword[rbp - 64]
        mov qword[rax + 8*rbx], rdi
        cmp r15w, 1
        jne objtool_LBB18_251
        mov ecx, dword[r14 - 52]
        cmp ecx, 18
        jne objtool_LBB18_216
        cmp dword[rbp - 48], 0
        jne objtool_LBB18_93
        cmp qword[r14 - 48], 0
        jne objtool_LBB18_93
        cmp dword[r14 - 12], 0
        jne objtool_LBB18_93
        cmp qword[r14], 4
        jne objtool_LBB18_93
        test byte[r14 - 32], 3
        jne objtool_LBB18_93
        mov dword[shndx], ebx
        mov eax, ebx
        mov dword[rbp - 120], ebx
        mov dword[rbp - 48], ebx
        jmp objtool_LBB18_251
objtool_LBB18_216:
        cmp dword[rbp - 72], 1
        jne objtool_LBB18_218
        cmp ecx, 2
        jne objtool_LBB18_251
objtool_LBB18_218:
        mov rax, qword[r14 - 48]
        mov qword[rbp - 88], rax
        test al, 16
        je objtool_LBB18_221
        mov rsi, qword[r14]
        test rsi, rsi
        je objtool_LBB18_93
        mov rax, qword[r14 - 24]
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB18_93
objtool_LBB18_221:
        cmp ecx, 17
        ja objtool_LBB18_232
        mov eax, 131464
        bt eax, ecx
        jb objtool_LBB18_251
        mov eax, 114688
        bt eax, ecx
        jae objtool_LBB18_226
        test byte[r14 - 24], 7
        jne objtool_LBB18_93
        test qword[r14], -9
        je objtool_LBB18_251
        jmp objtool_LBB18_93
objtool_LBB18_226:
        cmp ecx, 4
        jne objtool_LBB18_232
        mov eax, dword[r14 - 12]
        test eax, eax
        je objtool_LBB18_93
        cmp eax, r12d
        jae objtool_LBB18_93
        cmp qword[r14], 24
        jne objtool_LBB18_93
        mov rax, qword[r14 - 24]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB18_93
        test byte[r14 - 32], 7
        je objtool_LBB18_251
        jmp objtool_LBB18_93
objtool_LBB18_232:
        cmp ecx, 1
        je objtool_LBB18_251
        cmp ecx, 1879048193
        je objtool_LBB18_244
        cmp ecx, 1879002115
        je objtool_LBB18_248
        cmp ecx, 2
        jne objtool_LBB18_93
        cmp dword[rbp - 128], 0
        jne objtool_LBB18_93
        mov edi, dword[r14 - 16]
        mov dword[rbp - 88], edi
        call strings
        test eax, eax
        je objtool_LBB18_93
        mov rax, qword[r14 - 24]
        test rax, rax
        je objtool_LBB18_93
        xor edx, edx
        push 24
        pop rcx
        div rcx
        test rdx, rdx
        jne objtool_LBB18_93
        cmp qword[r14], 24
        jne objtool_LBB18_93
        mov ecx, dword[r14 - 12]
        cmp rax, rcx
        jb objtool_LBB18_93
        test byte[r14 - 32], 7
        jne objtool_LBB18_93
        mov dword[symtab], ebx
        mov dword[symcount], eax
        mov eax, dword[rbp - 88]
        mov dword[strtab], eax
        mov eax, ebx
        mov dword[rbp - 136], ebx
        mov dword[rbp - 128], ebx
        jmp objtool_LBB18_251
objtool_LBB18_244:
        lea rsi, [objtool_L_str_190]
        call ends
        test eax, eax
        je objtool_LBB18_93
        cmp dword[r14 - 16], 0
        jne objtool_LBB18_93
        test byte[rbp - 88], 5
        jne objtool_LBB18_93
        cmp dword[r14 - 12], 0
        je objtool_LBB18_251
        jmp objtool_LBB18_93
objtool_LBB18_248:
        lea rsi, [objtool_L_str_191]
        call ends
        test eax, eax
        je objtool_LBB18_93
        cmp dword[r14 - 12], 0
        jne objtool_LBB18_93
        mov rax, qword[rbp - 88]
        and eax, 7
        or rax, qword[r14]
        jne objtool_LBB18_93
objtool_LBB18_251:
        inc rbx
        add r14, 64
        jmp objtool_LBB18_206
objtool_LBB18_252:
        mov cl, 1
        cmp byte[elf_rules], 0
        lea r8, [rules]
        jne objtool_LBB18_281
        jmp objtool_LBB18_283
objtool_LBB18_253:
        cmp r15w, 1
        jne objtool_LBB18_279
        cmp word[hdr+56], 0
        jne objtool_LBB18_93
        cmp qword[hdr+32], 0
        jne objtool_LBB18_93
        mov eax, dword[rbp - 136]
        mov qword[rbp - 56], rax
        cmp dword[rbp - 120], 0
        je objtool_LBB18_260
        cmp dword[rbp - 136], 0
        je objtool_LBB18_93
        mov eax, dword[rbp - 120]
        mov rdx, rax
        shl rdx, 6
        mov rcx, qword[rbp - 96]
        mov esi, dword[rbp - 136]
        cmp dword[rcx + rdx + 40], esi
        jne objtool_LBB18_93
        mov ecx, dword[symcount]
        mov rsi, rcx
        shl rsi, 2
        mov rdi, qword[rbp - 96]
        cmp qword[rdi + rdx + 32], rsi
        jne objtool_LBB18_93
        jmp objtool_LBB18_262
objtool_LBB18_260:
        cmp dword[rbp - 136], 0
        je objtool_LBB18_277
        mov ecx, dword[symcount]
        xor eax, eax
objtool_LBB18_262:
        mov rdx, qword[rbp - 80]
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rdx + 8*rsi]
        mov esi, dword[strtab]
        shl rsi, 6
        mov rdi, qword[rbp - 96]
        add rsi, rdi
        add rsi, 32
        xor edi, edi
        xor r8d, r8d
objtool_LBB18_263:
        xor ebx, ebx
        cmp ecx, r8d
        je objtool_LBB18_278
        cmp dword[rbp - 120], 0
        je objtool_LBB18_266
        mov r9, qword[rbp - 80]
        mov r9, qword[r9 + 8*rax]
        mov r10d, edi
        mov ebx, dword[r9 + r10]
objtool_LBB18_266:
        mov r9d, r8d
        imul r9, r9, 24
        lea r10, [rdx + r9]
        mov r10d, dword[r10]
        cmp qword[rsi], r10
        jbe objtool_LBB18_93
        movzx r9d, word[rdx + r9 + 6]
        test r8d, r8d
        jne objtool_LBB18_269
        test r9w, r9w
        jne objtool_LBB18_93
objtool_LBB18_269:
        cmp r9d, 65535
        je objtool_LBB18_274
        test ebx, ebx
        jne objtool_LBB18_93
        lea r10d, [r9 + 13]
        cmp r10w, -3
        ja objtool_LBB18_276
        cmp r9w, -257
        ja objtool_LBB18_93
        cmp r12d, r9d
        ja objtool_LBB18_276
        jmp objtool_LBB18_93
objtool_LBB18_274:
        cmp ebx, 65280
        jb objtool_LBB18_93
        cmp ebx, r12d
        jae objtool_LBB18_93
objtool_LBB18_276:
        inc r8d
        add edi, 4
        jmp objtool_LBB18_263
objtool_LBB18_277:
        mov bl, 1
objtool_LBB18_278:
        cmp dword[rbp - 72], 1
        jne objtool_LBB18_761
objtool_LBB18_279:
        cmp byte[elf_rules], 0
        lea r8, [rules]
        je objtool_LBB18_282
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        jne objtool_LBB18_282
objtool_LBB18_281:
        lea r12, [objtool_L_str_166]
        jmp objtool_LBB18_61
objtool_LBB18_282:
        xor ecx, ecx
objtool_LBB18_283:
        mov eax, dword[dwo]
        mov dword[rbp - 56], eax
        test eax, eax
        je objtool_LBB18_287
        cmp dword[input_format], 1
        sete al
        or al, cl
        lea r12, [objtool_L_str_167]
        jne objtool_LBB18_61
        mov eax, dword[output_format]
        cmp eax, 1
        je objtool_LBB18_61
        cmp eax, 3
        je objtool_LBB18_61
objtool_LBB18_287:
        cmp byte[debug_only], 1
        jne objtool_LBB18_290
        lea r12, [objtool_L_str_168]
        test cl, cl
        jne objtool_LBB18_61
        mov eax, dword[output_format]
        or eax, 2
        cmp eax, 3
        je objtool_LBB18_61
        jmp objtool_LBB18_291
objtool_LBB18_290:
        test cl, cl
        jne objtool_LBB18_292
objtool_LBB18_291:
        mov eax, dword[sec_count]
        mov dword[original_count], eax
objtool_LBB18_292:
        mov dword[rbp - 48], ecx
        mov al, byte[only]
        mov byte[rbp - 72], al
        cmp al, 1
        jne objtool_LBB18_298
        mov ebx, dword[original_count]
        push 1
        pop r12
        push 1
        pop r14
        lea r13, [objtool_L_str_169]
objtool_LBB18_294:
        cmp r12, rbx
        jae objtool_LBB18_298
        mov rax, qword[rbp - 64]
        mov r15, qword[rax + 8*r12]
        xor edi, edi
        mov rsi, r15
        call find_rule
        test rax, rax
        je objtool_LBB18_297
        mov edi, r14d
        mov rsi, r15
        call find_rule
        test rax, rax
        jne objtool_LBB18_358
objtool_LBB18_297:
        inc r12
        lea r8, [rules]
        jmp objtool_LBB18_294
objtool_LBB18_298:
        mov al, byte[editing]
        test al, al
        jne objtool_LBB18_304
        cmp dword[dumps], 0
        jne objtool_LBB18_304
objtool_LBB18_300:
        call dump_only
        test eax, eax
        je objtool_LBB18_334
        cmp dword[input_format], 1
        je objtool_LBB18_334
        mov eax, dword[input_size]
        mov dword[used], eax
objtool_LBB18_303:
        xor r12d, r12d
        jmp objtool_LBB18_61
objtool_LBB18_304:
        mov ecx, dword[output_format]
        cmp ecx, 3
        sete dl
        or dl, byte[rbp - 48]
        cmp ecx, 1
        sete cl
        lea r12, [objtool_L_str_170]
        test dl, dl
        jne objtool_LBB18_61
        and al, cl
        jne objtool_LBB18_61
        mov r9d, dword[rule_count]
        mov r14d, dword[sec_count]
        mov r15d, dword[original_count]
        mov r10, qword[updated]
        mov rax, qword[prior_size]
        mov qword[rbp - 192], rax
        xor r11d, r11d
        test r9d, r9d
        cmovle r9d, r11d
        mov r12, qword[rbp - 96]
        mov qword[rbp - 160], r9
        mov qword[rbp - 176], r10
objtool_LBB18_307:
        cmp r11, r9
        je objtool_LBB18_300
        imul r13, r11, 48
        mov ebx, dword[r13 + r8]
        cmp ebx, 12
        jl objtool_LBB18_331
        jne objtool_LBB18_312
        cmp r14d, 1048576
        je objtool_LBB18_401
        mov ebx, r14d
        lea eax, [r14 + 1]
        mov dword[sec_count], eax
        mov rcx, qword[r13 + r8 + 8]
        mov rdx, qword[rbp - 64]
        mov qword[rdx + 8*rbx], rcx
        mov rcx, rbx
        shl rcx, 6
        xor edx, edx
        cmp byte[r13 + r8 + 46], 0
        setne dl
        lea rdx, [rdx + 2*rdx + 1]
        mov rsi, 4294967296
        mov qword[r12 + rcx], rsi
        xorps xmm0, xmm0
        movups dqword[r12 + rcx + 8], xmm0
        movups dqword[r12 + rcx + 24], xmm0
        and qword[r12 + rcx + 40], 0
        mov qword[r12 + rcx + 48], rdx
        and qword[r12 + rcx + 56], 0
        mov r14d, eax
        jmp objtool_LBB18_328
objtool_LBB18_312:
        mov qword[rbp - 136], r14
        mov qword[rbp - 88], r11
        mov qword[rbp - 120], r13
        lea r14, [r8 + r13]
        add r14, 8
        xor r13d, r13d
        push 1
        pop r12
objtool_LBB18_313:
        cmp r12, r15
        jae objtool_LBB18_318
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax + 8*r12]
        mov rsi, qword[r14]
        call same
        test eax, eax
        je objtool_LBB18_317
        test r13d, r13d
        jne objtool_LBB18_359
        mov r13d, r12d
objtool_LBB18_317:
        inc r12
        lea r8, [rules]
        jmp objtool_LBB18_313
objtool_LBB18_318:
        test r13d, r13d
        je objtool_LBB18_416
        mov eax, r13d
        mov qword[rbp - 128], rax
        mov rsi, rax
        shl rsi, 6
        mov r12, qword[rbp - 96]
        mov eax, dword[r12 + rsi + 4]
        cmp eax, 1
        je objtool_LBB18_322
        cmp eax, 1879048193
        je objtool_LBB18_322
        cmp eax, 7
        jne objtool_LBB18_621
objtool_LBB18_322:
        cmp ebx, 14
        mov r13, qword[rbp - 120]
        jne objtool_LBB18_326
        mov r10, qword[rbp - 176]
        mov rdx, qword[rbp - 128]
        cmp byte[r10 + rdx], 0
        mov rax, qword[rbp - 192]
        lea rax, [rax + 8*rdx]
        lea rcx, [r12 + rsi + 32]
        cmovne rcx, rax
        mov eax, dword[rcx]
        mov dword[r13 + r8 + 40], eax
        test eax, eax
        mov r9, qword[rbp - 160]
        mov r11, qword[rbp - 88]
        je objtool_LBB18_508
        cmp byte[r10 + rdx], 0
        mov r14, qword[rbp - 136]
        je objtool_LBB18_332
        mov rax, qword[r12 + rsi + 24]
        add rax, qword[rbp - 152]
        jmp objtool_LBB18_333
objtool_LBB18_326:
        mov qword[rbp - 216], rsi
        mov rdi, qword[r14]
        call selected
        test eax, eax
        mov rbx, qword[rbp - 128]
        je objtool_LBB18_507
        mov r10, qword[rbp - 176]
        mov byte[r10 + rbx], 1
        mov rax, qword[rbp - 216]
        mov rax, qword[r12 + rax + 32]
        mov rcx, qword[rbp - 192]
        mov qword[rcx + 8*rbx], rax
        lea r8, [rules]
        mov r9, qword[rbp - 160]
        mov r11, qword[rbp - 88]
        mov r14, qword[rbp - 136]
objtool_LBB18_328:
        mov rsi, rbx
        shl rsi, 6
        mov rdi, qword[r12 + rsi + 56]
        mov ecx, dword[r13 + r8 + 40]
        test rdi, rdi
        je objtool_LBB18_330
        mov rax, rcx
        xor edx, edx
        div rdi
        test rdx, rdx
        jne objtool_LBB18_402
objtool_LBB18_330:
        mov qword[r12 + rsi + 32], rcx
        mov rax, qword[r13 + r8 + 32]
        mov rcx, qword[rbp - 80]
        mov qword[rcx + 8*rbx], rax
objtool_LBB18_331:
        inc r11
        jmp objtool_LBB18_307
objtool_LBB18_332:
        mov rax, qword[rbp - 80]
        mov rax, qword[rax + 8*rdx]
objtool_LBB18_333:
        mov qword[r13 + r8 + 32], rax
        jmp objtool_LBB18_331
objtool_LBB18_334:
        mov eax, dword[output_format]
        cmp eax, 1
        jne objtool_LBB18_360
        mov cl, byte[padding]
        mov r12d, dword[address_count]
        test r12d, r12d
        sete al
        mov byte[rbp - 56], cl
        not cl
        and cl, al
        mov r15d, dword[hex_output]
        test r15d, r15d
        sete al
        and al, cl
        mov ecx, dword[rbp - 48]
        or cl, al
        jne objtool_LBB18_527
        cmp word[hdr+16], 1
        je objtool_LBB18_527
        movzx eax, word[hdr+56]
        test eax, eax
        je objtool_LBB18_527
        cmp eax, 65535
        jne objtool_LBB18_340
        mov rax, qword[sections]
        mov eax, dword[rax + 44]
objtool_LBB18_340:
        test eax, eax
        je objtool_LBB18_541
        mov rcx, qword[hdr+32]
        cmp rcx, 64
        jb objtool_LBB18_541
        cmp word[hdr+54], 56
        jne objtool_LBB18_541
        mov edx, dword[input_size]
        mov qword[rbp - 72], rdx
        sub rdx, rcx
        jb objtool_LBB18_541
        mov r14d, eax
        imul rax, r14, 56
        cmp rdx, rax
        jb objtool_LBB18_541
        mov r13, qword[new_symbols]
        mov dword[rbp - 64], 0
        mov rbx, qword[source_bytes]
        xor eax, eax
        mov qword[rbp - 48], rax
objtool_LBB18_346:
        sub r14, 1
        jb objtool_LBB18_509
        mov rsi, qword[hdr+32]
        add rsi, rbx
        lea rdi, [rbp - 528]
        push 56
        pop rdx
        call memcpy
        cmp dword[rbp - 528], 1
        jne objtool_LBB18_357
        mov rsi, qword[rbp - 496]
        mov rcx, qword[rbp - 488]
        cmp rsi, rcx
        ja objtool_LBB18_541
        mov rax, qword[rbp - 72]
        sub rax, qword[rbp - 520]
        jb objtool_LBB18_541
        cmp rax, rsi
        jb objtool_LBB18_541
        mov rdx, qword[rbp - 512]
        mov rax, rdx
        add rax, rcx
        jb objtool_LBB18_541
        mov rax, qword[rbp - 504]
        add rsi, rax
        jb objtool_LBB18_541
        test rcx, rcx
        je objtool_LBB18_357
        cmp dword[rbp - 48], 0
        je objtool_LBB18_356
        mov rcx, qword[rbp - 48]
        dec ecx
        imul rcx, rcx, 56
        mov rsi, qword[r13 + rcx + 40]
        add rsi, qword[r13 + rcx + 16]
        cmp rdx, rsi
        jb objtool_LBB18_541
objtool_LBB18_356:
        mov rdx, qword[rbp - 48]
        mov ecx, edx
        inc edx
        mov qword[rbp - 48], rdx
        imul rcx, rcx, 56
        mov rdx, qword[rbp - 480]
        mov qword[r13 + rcx + 48], rdx
        movups xmm0, dqword[rbp - 528]
        movups xmm1, dqword[rbp - 512]
        movups xmm2, dqword[rbp - 496]
        movups dqword[r13 + rcx + 32], xmm2
        movups dqword[r13 + rcx + 16], xmm1
        movups dqword[r13 + rcx], xmm0
        test rax, rax
        mov eax, dword[rbp - 64]
        push 1
        pop rcx
        cmovne eax, ecx
        mov dword[rbp - 64], eax
objtool_LBB18_357:
        add rbx, 56
        jmp objtool_LBB18_346
objtool_LBB18_358:
        mov r12, r13
        jmp objtool_LBB18_61
objtool_LBB18_359:
        lea r12, [objtool_L_str_197]
        jmp objtool_LBB18_61
objtool_LBB18_360:
        cmp byte[rbp - 48], 0
        je objtool_LBB18_363
        cmp dword[address_count], 0
        je objtool_LBB18_374
        lea r12, [objtool_L_str_174]
        jmp objtool_LBB18_61
objtool_LBB18_363:
        cmp eax, 3
        jne objtool_LBB18_365
        lea r12, [objtool_L_str_177]
        jmp objtool_LBB18_61
objtool_LBB18_365:
        mov r13d, dword[add_count]
        test r13d, r13d
        je objtool_LBB18_376
        lea r12, [objtool_L_str_178]
        cmp dword[rbp - 56], 2
        je objtool_LBB18_61
        mov ecx, dword[symtab]
        test ecx, ecx
        je objtool_LBB18_504
        mov edx, dword[sec_count]
objtool_LBB18_369:
        cmp dword[shndx], 0
        jne objtool_LBB18_373
        cmp edx, 65281
        jb objtool_LBB18_373
        cmp edx, 1048576
        je objtool_LBB18_61
        lea eax, [rdx + 1]
        mov dword[sec_count], eax
        mov dword[shndx], edx
        mov rax, qword[names]
        mov edx, edx
        lea rsi, [objtool_L_str_214]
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
objtool_LBB18_373:
        mov eax, dword[symcount]
        lea ecx, [rax + r13]
        cmp ecx, 2796202
        ja objtool_LBB18_61
        jmp objtool_LBB18_377
objtool_LBB18_374:
        cmp eax, 2
        jne objtool_LBB18_397
        lea r12, [objtool_L_str_175]
        jmp objtool_LBB18_61
objtool_LBB18_376:
        mov eax, dword[symcount]
objtool_LBB18_377:
        mov rdx, qword[required]
        mov eax, eax
        xor ecx, ecx
        mov esi, dword[rbp - 56]
objtool_LBB18_378:
        cmp rax, rcx
        je objtool_LBB18_380
        mov byte[rdx + rcx], 0
        inc rcx
        jmp objtool_LBB18_378
objtool_LBB18_380:
        mov qword[rbp - 152], rdx
        mov ebx, dword[sec_count]
        mov r12d, dword[shndx]
        mov rdi, qword[sections]
        mov r8b, byte[all]
        mov r10d, dword[shstrings]
        mov r9d, dword[symtab]
        mov r11d, dword[strtab]
        mov eax, dword[original_count]
        mov qword[rbp - 112], rax
        mov rax, qword[names]
        mov qword[rbp - 64], rax
        mov r15, qword[new_index]
        cmp esi, 2
        setne al
        mov ecx, r8d
        xor cl, 1
        or cl, byte[keep]
        test r13d, r13d
        setne dl
        or dl, cl
        and dl, al
        movzx ecx, dl
        mov qword[rbp - 48], rdi
        lea r13, [rdi + 68]
        xor edx, edx
        push 1
        pop r14
        push 1
        pop rdi
        mov byte[rbp - 80], r8b
objtool_LBB18_381:
        cmp r14, rbx
        jae objtool_LBB18_395
        cmp r12, r14
        je objtool_LBB18_394
        mov eax, dword[r13]
        cmp eax, 4
        je objtool_LBB18_394
        cmp eax, 17
        je objtool_LBB18_394
        cmp eax, 1879002115
        sete al
        test al, r8b
        jne objtool_LBB18_394
        cmp r10, r14
        jne objtool_LBB18_388
        mov dword[r15 + 4*r10], 1
        jmp objtool_LBB18_394
objtool_LBB18_388:
        cmp r9, r14
        je objtool_LBB18_393
        cmp r11, r14
        je objtool_LBB18_393
        cmp r14, qword[rbp - 112]
        jae objtool_LBB18_392
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax + 8*r14]
        mov qword[rbp - 96], r9
        mov qword[rbp - 120], r10
        mov qword[rbp - 88], r11
        mov dword[rbp - 136], ecx
        mov dword[rbp - 128], edx
        call selected
        push 1
        pop rdi
        mov edx, dword[rbp - 128]
        mov ecx, dword[rbp - 136]
        mov r11, qword[rbp - 88]
        mov r10, qword[rbp - 120]
        mov r9, qword[rbp - 96]
        mov r8b, byte[rbp - 80]
        mov esi, dword[rbp - 56]
        test eax, eax
        je objtool_LBB18_394
objtool_LBB18_392:
        mov dword[r15 + 4*r14], 1
        mov edx, edi
        jmp objtool_LBB18_394
objtool_LBB18_393:
        mov dword[r15 + 4*r14], ecx
objtool_LBB18_394:
        inc r14
        add r13, 64
        jmp objtool_LBB18_381
objtool_LBB18_395:
        test edx, edx
        sete al
        test byte[rbp - 72], al
        je objtool_LBB18_403
objtool_LBB18_396:
        mov rax, qword[add_error]
        test rax, rax
        lea r12, [objtool_L_str_179]
        cmovne r12, rax
        jmp objtool_LBB18_61
objtool_LBB18_397:
        cmp word[hdr+16], 1
        lea r12, [objtool_L_str_176]
        jne objtool_LBB18_61
        cmp word[hdr+18], -31132
        jne objtool_LBB18_61
        mov ecx, dword[coff_width]
        mov r8, qword[source_bytes]
        mov rax, rcx
        mov qword[rbp - 48], rcx
        cmp ecx, 20
        jne objtool_LBB18_614
        push 48
        jmp objtool_LBB18_616
objtool_LBB18_401:
        lea r12, [objtool_L_str_202]
        jmp objtool_LBB18_61
objtool_LBB18_402:
        lea r12, [objtool_L_str_203]
        jmp objtool_LBB18_61
objtool_LBB18_403:
        mov qword[rbp - 96], r9
        mov rax, qword[rbp - 48]
        lea r14, [rax + 68]
        push 1
        pop r12
        push 1
        pop r13
        mov dl, byte[rbp - 80]
objtool_LBB18_404:
        cmp r12, rbx
        jae objtool_LBB18_410
        cmp esi, 2
        sete al
        cmp dword[r14], 4
        setne cl
        or al, dl
        or al, cl
        test al, 1
        jne objtool_LBB18_409
        mov eax, dword[r14 + 40]
        cmp dword[r15 + 4*rax], 0
        je objtool_LBB18_409
        mov rax, qword[rbp - 64]
        mov rsi, qword[rax + 8*r12]
        mov edi, r13d
        call find_rule
        mov dl, byte[rbp - 80]
        mov esi, dword[rbp - 56]
        test rax, rax
        jne objtool_LBB18_409
        mov dword[r15 + 4*r12], 1
objtool_LBB18_409:
        inc r12
        add r14, 64
        jmp objtool_LBB18_404
objtool_LBB18_410:
        cmp esi, 2
        jne objtool_LBB18_487
objtool_LBB18_411:
        push 1
        pop rax
        push 1
        pop rcx
objtool_LBB18_412:
        cmp rax, rbx
        jae objtool_LBB18_417
        cmp dword[r15 + 4*rax], 0
        je objtool_LBB18_415
        mov dword[r15 + 4*rax], ecx
        inc ecx
objtool_LBB18_415:
        inc rax
        jmp objtool_LBB18_412
objtool_LBB18_416:
        lea r12, [objtool_L_str_198]
        jmp objtool_LBB18_61
objtool_LBB18_417:
        mov qword[rbp - 128], rcx
        push 1
        pop r9
objtool_LBB18_418:
        mov eax, ebx
        cmp r9, rax
        jae objtool_LBB18_636
        mov r10, qword[new_index]
        mov edi, dword[r10 + 4*r9]
        test rdi, rdi
        je objtool_LBB18_476
        mov rcx, qword[new_sections]
        shl rdi, 6
        mov rax, qword[sections]
        mov rdx, r9
        shl rdx, 6
        movups xmm0, dqword[rax + rdx]
        movups xmm1, dqword[rax + rdx + 16]
        movups xmm2, dqword[rax + rdx + 32]
        movups xmm3, dqword[rax + rdx + 48]
        movups dqword[rcx + rdi + 32], xmm2
        movups dqword[rcx + rdi + 48], xmm3
        movups dqword[rcx + rdi + 16], xmm1
        movups dqword[rcx + rdi], xmm0
        mov qword[rbp - 56], rcx
        mov ecx, dword[rcx + rdi + 40]
        test rcx, rcx
        je objtool_LBB18_422
        mov rsi, qword[rbp - 56]
        add rsi, rdi
        add rsi, 40
        mov ecx, dword[r10 + 4*rcx]
        mov dword[rsi], ecx
        test ecx, ecx
        je objtool_LBB18_396
objtool_LBB18_422:
        mov rcx, qword[rbp - 56]
        mov ecx, dword[rcx + rdi + 4]
        cmp ecx, 4
        mov qword[rbp - 48], r9
        mov qword[rbp - 136], rdi
        je objtool_LBB18_429
        cmp ecx, 17
        jne objtool_LBB18_440
        mov rcx, qword[rbp - 56]
        add rcx, rdi
        add rcx, 32
        mov qword[rcx], 4
        lea rax, [rax + rdx + 32]
        mov rdx, qword[payload]
        push 4
        pop rsi
        push 4
        pop rdi
objtool_LBB18_425:
        mov edi, edi
        cmp qword[rax], rdi
        jbe objtool_LBB18_440
        mov r8, qword[rdx + 8*r9]
        mov r8d, dword[r8 + rdi]
        cmp dword[r10 + 4*r8], 0
        je objtool_LBB18_428
        add rsi, 4
        mov qword[rcx], rsi
objtool_LBB18_428:
        add edi, 4
        jmp objtool_LBB18_425
objtool_LBB18_429:
        mov ecx, dword[reverse_group]
        or ecx, dword[stride]
        je objtool_LBB18_431
        mov rcx, qword[rbp - 56]
        cmp qword[rcx + rdi + 32], 0
        jne objtool_LBB18_700
objtool_LBB18_431:
        mov rcx, qword[rbp - 56]
        lea rdx, [rcx + rdi]
        add rdx, 32
        mov r12d, dword[rdx + 12]
        mov rcx, r12
        shl rcx, 6
        mov rax, qword[rax + rcx + 32]
        mov qword[rbp - 112], rax
        mov eax, dword[r10 + 4*r12]
        mov qword[rbp - 72], rdx
        mov dword[rdx + 12], eax
        mov rax, qword[payload]
        mov r8, qword[rax + 8*r9]
        mov eax, dword[symcount]
        mov qword[rbp - 64], rax
        mov rax, qword[updated]
        mov qword[rbp - 80], rax
        mov rax, qword[prior_size]
        mov qword[rbp - 152], rax
        xor r14d, r14d
        mov rax, qword[required]
        mov qword[rbp - 96], rax
        mov qword[rbp - 120], r10
        mov qword[rbp - 88], r8
objtool_LBB18_432:
        mov r14d, r14d
        mov rax, qword[rbp - 72]
        mov rax, qword[rax]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r14
        jbe objtool_LBB18_440
        imul rax, r14, 24
        mov rdi, qword[r8 + rax + 8]
        mov r15, rdi
        shr r15, 32
        cmp r15, qword[rbp - 64]
        jae objtool_LBB18_396
        mov rax, qword[r8 + rax]
        mov r13, qword[rbp - 112]
        sub r13, rax
        jbe objtool_LBB18_396
        mov rcx, qword[rbp - 80]
        cmp byte[rcx + r12], 0
        je objtool_LBB18_439
        mov rcx, qword[rbp - 152]
        mov rbx, qword[rcx + 8*r12]
        sub rbx, rax
        jbe objtool_LBB18_396
        call reloc_width
        mov r8, qword[rbp - 88]
        mov r10, qword[rbp - 120]
        mov r9, qword[rbp - 48]
        mov eax, eax
        cmp r13, rax
        jb objtool_LBB18_396
        cmp rbx, rax
        jb objtool_LBB18_396
objtool_LBB18_439:
        mov rax, qword[rbp - 96]
        mov byte[rax + r15], 1
        inc r14d
        jmp objtool_LBB18_432
objtool_LBB18_440:
        mov r12, r10
        mov eax, dword[original_count]
        mov rbx, qword[names]
        mov r14, qword[rbx + 8*r9]
        mov qword[rbp - 72], rax
        cmp r9, rax
        jb objtool_LBB18_442
        xor r13d, r13d
        jmp objtool_LBB18_443
objtool_LBB18_442:
        push 2
        pop rdi
        mov rsi, r14
        call find_rule
        mov r9, qword[rbp - 48]
        mov r13, rax
objtool_LBB18_443:
        mov r15, qword[rbp - 136]
        mov rax, qword[rbp - 56]
        add rax, r15
        add rax, 4
        lea rcx, [rbx + 8*r9]
        mov qword[rbp - 64], rcx
        mov rbx, rax
        push 3
        pop rdi
        mov rsi, r14
        call find_rule
        mov r8, r15
        mov rcx, r13
        or rcx, rax
        mov rsi, r12
        je objtool_LBB18_455
        mov ecx, dword[rbx]
        cmp ecx, 1
        je objtool_LBB18_446
        cmp ecx, 8
        jne objtool_LBB18_451
objtool_LBB18_446:
        test r13, r13
        je objtool_LBB18_449
        mov ecx, dword[r13 + 24]
        mov rdx, qword[r13 + 16]
        mov rdi, qword[rbp - 64]
        mov qword[rdi], rdx
        test ecx, ecx
        js objtool_LBB18_449
        mov rdx, qword[rbp - 56]
        mov qword[rdx + r8 + 8], rcx
objtool_LBB18_449:
        test rax, rax
        je objtool_LBB18_455
        movsxd rcx, dword[rax + 24]
        mov rdx, qword[rbp - 56]
        mov qword[rdx + r8 + 8], rcx
        jmp objtool_LBB18_455
objtool_LBB18_451:
        cmp ecx, 17
        jne objtool_LBB18_396
        test rax, rax
        jne objtool_LBB18_396
        cmp dword[r13 + 24], 0
        jns objtool_LBB18_396
        mov rcx, qword[r13 + 16]
        mov rdx, qword[rbp - 64]
        mov qword[rdx], rcx
objtool_LBB18_455:
        mov rcx, qword[group_of]
        mov r9, qword[rbp - 48]
        mov ecx, dword[rcx + 4*r9]
        test rcx, rcx
        je objtool_LBB18_457
        xor edx, edx
        cmp dword[rsi + 4*rcx], 0
        setne dl
        mov rdi, qword[rbp - 56]
        mov rcx, qword[rdi + r8 + 8]
        mov rsi, -513
        and rcx, rsi
        shl edx, 9
        or rdx, rcx
        mov qword[rdi + r8 + 8], rdx
objtool_LBB18_457:
        cmp byte[debug_only], 1
        jne objtool_LBB18_464
        test rax, rax
        jne objtool_LBB18_464
        mov rax, qword[rbp - 56]
        test byte[rax + r8 + 8], 2
        je objtool_LBB18_464
        mov eax, dword[rbx]
        cmp eax, 16
        ja objtool_LBB18_462
        mov ecx, 114690
        bt ecx, eax
        jb objtool_LBB18_463
objtool_LBB18_462:
        cmp eax, 1879048193
        jne objtool_LBB18_464
objtool_LBB18_463:
        mov dword[rbx], 8
objtool_LBB18_464:
        cmp r9, qword[rbp - 72]
        jae objtool_LBB18_473
        cmp dword[address_count], 0
        je objtool_LBB18_473
        mov eax, dword[symtab]
        cmp r9, rax
        je objtool_LBB18_473
        mov eax, dword[strtab]
        cmp r9, rax
        je objtool_LBB18_473
        mov eax, dword[shstrings]
        cmp r9, rax
        je objtool_LBB18_473
        mov eax, dword[rbx]
        cmp eax, 4
        je objtool_LBB18_473
        cmp eax, 17
        je objtool_LBB18_473
        cmp eax, 1879002115
        je objtool_LBB18_473
        mov rax, qword[rbp - 56]
        lea rsi, [rax + r8]
        lea rax, [r13 + 8]
        test r13, r13
        mov rcx, qword[rbp - 64]
        cmovne rcx, rax
        mov rdi, qword[rcx]
        call place_section
        mov r8, qword[rbp - 136]
        mov r9, qword[rbp - 48]
        test eax, eax
        je objtool_LBB18_396
objtool_LBB18_473:
        cmp dword[reverse_group], 0
        jne objtool_LBB18_477
        cmp dword[stride], 0
        jne objtool_LBB18_477
        test byte[padding], 1
        jne objtool_LBB18_477
objtool_LBB18_476:
        inc r9
        mov ebx, dword[sec_count]
        jmp objtool_LBB18_418
objtool_LBB18_477:
        cmp dword[rbx], 1
        jne objtool_LBB18_476
        mov eax, dword[original_count]
        cmp r9, rax
        jae objtool_LBB18_476
        mov r14, qword[rbp - 56]
        mov edi, dword[r14 + r8 + 32]
        mov rbx, r8
        call byte_size
        mov ecx, eax
        mov qword[r14 + rbx + 32], rcx
        mov rax, qword[pad_to]
        sub rax, qword[r14 + rbx + 16]
        jbe objtool_LBB18_482
        cmp rax, rcx
        jbe objtool_LBB18_482
        mov rcx, qword[rbp - 136]
        mov rdx, qword[rbp - 56]
        add rcx, rdx
        add rcx, 32
        mov qword[rcx], rax
        mov rcx, rax
objtool_LBB18_482:
        cmp rcx, 67108864
        mov r9, qword[rbp - 48]
        mov rax, qword[rbp - 136]
        ja objtool_LBB18_396
        mov rdx, qword[rbp - 56]
        mov rsi, qword[rdx + rax + 56]
        test rsi, rsi
        je objtool_LBB18_485
        mov rax, rcx
        xor edx, edx
        div rsi
        test rdx, rdx
        jne objtool_LBB18_396
objtool_LBB18_485:
        cmp dword[input_format], 1
        jne objtool_LBB18_476
        mov qword[resource_sym+80], rcx
        mov qword[resource_sym+56], rcx
        jmp objtool_LBB18_476
objtool_LBB18_487:
        mov rcx, qword[payload]
        mov rax, qword[rbp - 96]
        mov qword[rbp - 56], rcx
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 72], rax
        push 1
        pop r12
objtool_LBB18_488:
        cmp r12, qword[rbp - 112]
        jae objtool_LBB18_411
        mov r13, r12
        shl r13, 6
        mov rax, qword[rbp - 48]
        cmp dword[rax + r13 + 4], 17
        jne objtool_LBB18_497
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax + 8*r12]
        call selected
        test eax, eax
        je objtool_LBB18_497
        mov rax, qword[rbp - 48]
        mov r14d, dword[rax + r13 + 44]
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        call symbol_section
        mov ecx, eax
        cmp r12, rcx
        je objtool_LBB18_495
        test eax, eax
        je objtool_LBB18_495
        cmp eax, ebx
        jae objtool_LBB18_495
        cmp dword[r15 + 4*rcx], 0
        je objtool_LBB18_497
objtool_LBB18_495:
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB18_396
        mov r14, rax
        push 4
        pop rdi
        mov rsi, rax
        call find_rule
        test rax, rax
        je objtool_LBB18_498
objtool_LBB18_497:
        inc r12
        jmp objtool_LBB18_488
objtool_LBB18_498:
        test byte[rbp - 80], 1
        je objtool_LBB18_500
        push 5
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        je objtool_LBB18_497
objtool_LBB18_500:
        mov rax, qword[rbp - 48]
        add rax, r13
        add rax, 44
        mov rcx, qword[rax - 12]
        push 4
        pop rdx
objtool_LBB18_501:
        mov edx, edx
        cmp rcx, rdx
        jbe objtool_LBB18_497
        mov rsi, qword[rbp - 56]
        mov rsi, qword[rsi + 8*r12]
        mov esi, dword[rsi + rdx]
        add edx, 4
        cmp dword[r15 + 4*rsi], 0
        je objtool_LBB18_501
        mov dword[r15 + 4*r12], 1
        mov eax, dword[rax]
        mov rcx, qword[rbp - 152]
        mov byte[rcx + rax], 1
        jmp objtool_LBB18_497
objtool_LBB18_504:
        mov rbx, qword[names]
        mov r15d, dword[shstrings]
        mov rdi, qword[rbx + 8*r15]
        lea r14, [objtool_L_str_183]
        mov rsi, r14
        call same
        mov ecx, dword[sec_count]
        cmp eax, 1
        mov edx, 1048575
        sbb edx, 0
        cmp ecx, edx
        ja objtool_LBB18_61
        lea esi, [rcx + 1]
        mov dword[sec_count], esi
        mov dword[symtab], ecx
        test eax, eax
        je objtool_LBB18_670
        mov edx, esi
        mov esi, r15d
        jmp objtool_LBB18_671
objtool_LBB18_507:
        lea r12, [objtool_L_str_201]
        jmp objtool_LBB18_61
objtool_LBB18_508:
        lea r12, [objtool_L_str_200]
        jmp objtool_LBB18_61
objtool_LBB18_509:
        cmp dword[rbp - 48], 0
        je objtool_LBB18_527
        mov eax, dword[original_count]
        mov qword[rbp - 80], rax
        mov rsi, qword[sections]
        cmp dword[rbp - 64], 0
        setne al
        cmp dword[rbp - 48], 1
        sete cl
        or cl, al
        mov byte[rbp - 64], cl
        push 1
        pop rbx
        mov qword[rbp - 72], rsi
objtool_LBB18_511:
        cmp rbx, qword[rbp - 80]
        jae objtool_LBB18_527
        mov r14, rbx
        shl r14, 6
        test byte[rsi + r14 + 8], 2
        je objtool_LBB18_526
        mov edi, ebx
        call raw_part
        mov rsi, qword[rbp - 72]
        test eax, eax
        je objtool_LBB18_526
        lea rax, [rsi + r14]
        add rax, 16
        xor ecx, ecx
        mov rdx, qword[rbp - 48]
objtool_LBB18_515:
        cmp ecx, edx
        jae objtool_LBB18_519
        lea esi, [rdx + rcx]
        shr esi, 1
        imul rdi, rsi, 56
        mov rdi, qword[r13 + rdi + 16]
        cmp rdi, qword[rax]
        ja objtool_LBB18_518
        inc esi
        mov ecx, esi
        jmp objtool_LBB18_515
objtool_LBB18_518:
        mov edx, esi
        jmp objtool_LBB18_515
objtool_LBB18_519:
        test ecx, ecx
        je objtool_LBB18_541
        mov ecx, ecx
        imul rcx, rcx, 56
        mov r8, qword[rbp - 72]
        mov rsi, qword[r8 + r14 + 24]
        mov rdi, qword[r13 + rcx - 48]
        mov rdx, rsi
        sub rdx, rdi
        jb objtool_LBB18_541
        add rcx, r13
        mov r8, qword[r8 + r14 + 32]
        add rsi, r8
        add rdi, qword[rcx - 24]
        cmp rsi, rdi
        ja objtool_LBB18_541
        mov rsi, qword[rcx - 16]
        sub rsi, r8
        jb objtool_LBB18_541
        mov rdi, qword[rax]
        sub rdi, qword[rcx - 40]
        cmp rdi, rsi
        ja objtool_LBB18_541
        cmp byte[rbp - 64], 0
        mov rsi, qword[rbp - 72]
        je objtool_LBB18_526
        add rdx, qword[rcx - 32]
        mov qword[rax], rdx
objtool_LBB18_526:
        inc rbx
        jmp objtool_LBB18_511
objtool_LBB18_527:
        test r15d, r15d
        je objtool_LBB18_542
        lea rax, [start_address]
        lea rcx, [hdr+24]
        cmp byte[start_set], 0
        cmovne rcx, rax
        mov rax, qword[rcx]
        mov qword[rbp - 72], rax
        shr rax, 32
        jne objtool_LBB18_676
        mov rax, 4294967296
        cmp qword[pad_to], rax
        ja objtool_LBB18_676
        push 64
        pop rbx
        push 3
        pop rax
        mov dword[rbp - 112], eax
        and dword[hex_window], 0
        mov r15, qword[new_symbols]
        xor eax, eax
        mov qword[rbp - 56], rax
        push 1
        pop r12
        mov r14d, dword[original_count]
objtool_LBB18_531:
        mov eax, r14d
        mov r13d, dword[rbp - 56]
        cmp r12, rax
        jae objtool_LBB18_584
        mov edi, r12d
        call raw_part
        test eax, eax
        je objtool_LBB18_540
        mov r14, qword[sections]
        lea rsi, [r14 + rbx]
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r12]
        call place_section
        test eax, eax
        je objtool_LBB18_676
        mov ecx, dword[stride]
        test rcx, rcx
        je objtool_LBB18_536
        mov rax, qword[r14 + rbx + 16]
        xor edx, edx
        div rcx
        mov qword[r14 + rbx + 16], rax
objtool_LBB18_536:
        mov edi, dword[r14 + rbx + 32]
        call byte_size
        cmp eax, 33554432
        ja objtool_LBB18_676
        mov rcx, qword[rbp - 56]
        lea ecx, [4*rcx + 4]
        cmp ecx, 33554432
        ja objtool_LBB18_676
        mov r14d, dword[original_count]
        test eax, eax
        je objtool_LBB18_540
        mov rax, qword[rbp - 56]
        inc eax
        mov qword[rbp - 56], rax
        mov dword[r15 + 4*r13], r12d
objtool_LBB18_540:
        inc r12
        add rbx, 64
        jmp objtool_LBB18_531
objtool_LBB18_541:
        lea r12, [objtool_L_str_171]
        jmp objtool_LBB18_61
objtool_LBB18_542:
        mov eax, dword[stride]
        cmp eax, 1
        adc eax, 0
        mov qword[rbp - 48], rax
        mov rax, qword[new_symbols]
        mov qword[rbp - 72], rax
        xor r15d, r15d
        cmp word[hdr+16], 1
        setne r15b
        test r12d, r12d
        setne al
        or byte[rbp - 56], al
        xor r13d, r13d
        push 1
        pop r14
        push 64
        pop rbx
        mov r12d, dword[original_count]
objtool_LBB18_543:
        mov eax, r12d
        cmp r14, rax
        jae objtool_LBB18_553
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB18_552
        cmp dword[address_count], 0
        mov r12, qword[sections]
        je objtool_LBB18_547
        mov rax, qword[names]
        mov rdi, qword[rax + 8*r14]
        lea rsi, [r12 + rbx]
        call place_section
        test eax, eax
        je objtool_LBB18_604
objtool_LBB18_547:
        test byte[rbp - 56], 1
        mov r13, qword[rbp - 112]
        je objtool_LBB18_549
        mov rax, qword[r12 + rbx + 16]
        mov rdi, qword[r12 + rbx + 32]
        test rax, rax
        push 1
        pop rcx
        cmovne r15d, ecx
        add rax, rdi
        jae objtool_LBB18_550
        jmp objtool_LBB18_604
objtool_LBB18_549:
        mov rdi, qword[r12 + rbx + 32]
objtool_LBB18_550:
        call byte_size
        cmp eax, 67108864
        ja objtool_LBB18_604
        mov ecx, eax
        mov r12d, dword[original_count]
        mov rax, qword[sections]
        mov rax, qword[rax + rbx + 16]
        xor edx, edx
        div qword[rbp - 48]
        cmp rax, r13
        cmovae rax, r13
        test ecx, ecx
        cmovne r13, rax
        mov qword[rbp - 112], r13
        push 1
        pop rax
        mov r13d, eax
objtool_LBB18_552:
        inc r14
        add rbx, 64
        jmp objtool_LBB18_543
objtool_LBB18_553:
        mov ecx, dword[address_count]
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        imul rcx, rcx, 24
        lea rdx, [addresses]
        push 1
        pop rsi
objtool_LBB18_554:
        cmp rcx, rax
        je objtool_LBB18_556
        cmp byte[rax + rdx + 18], 0
        cmovne r15d, esi
        add rax, 24
        jmp objtool_LBB18_554
objtool_LBB18_556:
        test r13d, r13d
        je objtool_LBB18_605
objtool_LBB18_557:
        xor eax, eax
        test r15d, r15d
        mov rcx, qword[rbp - 112]
        cmove rcx, rax
        mov qword[rbp - 112], rcx
        push 1
        pop r14
objtool_LBB18_558:
        mov eax, r12d
        cmp r14, rax
        jae objtool_LBB18_630
        mov r13, qword[sections]
        mov edi, r14d
        call raw_part
        test eax, eax
        je objtool_LBB18_583
        mov rbx, r14
        shl rbx, 6
        mov edi, dword[r13 + rbx + 32]
        call byte_size
        test eax, eax
        je objtool_LBB18_583
        mov ecx, eax
        mov rax, qword[r13 + rbx + 16]
        xor edx, edx
        div qword[rbp - 48]
        test r15d, r15d
        je objtool_LBB18_563
        mov r12, rax
        sub r12, qword[rbp - 112]
        mov r10, qword[rbp - 72]
        jmp objtool_LBB18_565
objtool_LBB18_563:
        mov r12, qword[r13 + rbx + 48]
        cmp r12, 67108864
        mov r10, qword[rbp - 72]
        ja objtool_LBB18_604
        cmp r12, 1
        adc r12, 0
        mov eax, dword[used]
        add rax, r12
        dec rax
        neg r12
        and r12, rax
objtool_LBB18_565:
        push 1
        pop r11
        mov qword[rbp - 64], r13
        cmp r12, 67108864
        ja objtool_LBB18_604
        mov r13d, ecx
        mov eax, 67108864
        sub rax, r12
        cmp rax, r13
        jb objtool_LBB18_604
        cmp dword[stride], 0
        setne cl
        mov eax, dword[used]
        test r15d, r15d
        je objtool_LBB18_577
        or cl, byte[rbp - 56]
        test cl, 1
        je objtool_LBB18_577
        lea ecx, [rax + 7]
        shr ecx, 3
        lea rdx, [r12 + r13]
        add rdx, 7
        shr rdx, 3
        sub edx, ecx
        jbe objtool_LBB18_573
        add rcx, r10
        xor esi, esi
objtool_LBB18_571:
        cmp rdx, rsi
        je objtool_LBB18_573
        mov byte[rcx + rsi], 0
        inc rsi
        jmp objtool_LBB18_571
objtool_LBB18_573:
        lea rdx, [r12 + r13]
        mov esi, r12d
objtool_LBB18_574:
        mov ecx, esi
        cmp rdx, rcx
        jbe objtool_LBB18_577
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
        jb objtool_LBB18_602
        or dil, r8b
        mov byte[r10 + rcx], dil
        inc esi
        jmp objtool_LBB18_574
objtool_LBB18_577:
        mov rdi, qword[result_bytes]
        cmp r12, rax
        jbe objtool_LBB18_581
        mov cl, byte[gap_byte]
objtool_LBB18_579:
        cmp r12, rax
        je objtool_LBB18_581
        mov byte[rdi + rax], cl
        inc rax
        jmp objtool_LBB18_579
objtool_LBB18_581:
        mov rax, qword[rbp - 64]
        add rax, rbx
        add rax, 32
        add rdi, r12
        mov rcx, qword[payload]
        mov rsi, qword[rcx + 8*r14]
        mov edx, dword[rax]
        call copy_bytes
        add r13, r12
        mov eax, dword[used]
        cmp r13, rax
        jbe objtool_LBB18_583
        mov dword[used], r13d
objtool_LBB18_583:
        inc r14
        mov r12d, dword[original_count]
        jmp objtool_LBB18_558
objtool_LBB18_584:
        cmp dword[rbp - 56], 0
        je objtool_LBB18_611
objtool_LBB18_585:
        mov rax, qword[rbp - 56]
        mov r12d, eax
        shr r12d, 1
objtool_LBB18_586:
        dec r12d
        cmp r12d, -1
        je objtool_LBB18_588
        mov rdi, r15
        mov esi, r12d
        mov rdx, qword[rbp - 56]
        call ihex_sift
        jmp objtool_LBB18_586
objtool_LBB18_588:
        mov r12, r13
objtool_LBB18_589:
        cmp r12, 1
        jbe objtool_LBB18_591
        mov eax, dword[r15]
        dec r12
        mov ecx, r12d
        mov edx, dword[r15 + 4*rcx]
        mov dword[r15], edx
        mov dword[r15 + 4*rcx], eax
        mov rdi, r15
        xor esi, esi
        mov edx, r12d
        call ihex_sift
        jmp objtool_LBB18_589
objtool_LBB18_591:
        lea rax, [r15 + 4*r13]
        mov qword[rbp - 64], rax
        xor r13d, r13d
        xor eax, eax
objtool_LBB18_592:
        cmp dword[rbp - 56], eax
        je objtool_LBB18_622
        mov dword[rbp - 48], eax
        mov eax, eax
        mov r14d, dword[r15 + 4*rax]
        mov r12, qword[sections]
        mov rbx, r14
        shl rbx, 6
        mov rdx, qword[r12 + rbx + 16]
        cmp rdx, r13
        jb objtool_LBB18_676
        cmp dword[rbp - 48], 0
        je objtool_LBB18_598
        test byte[gap_set], 1
        je objtool_LBB18_598
        sub rdx, r13
        jbe objtool_LBB18_598
        mov rdi, r13
        xor esi, esi
        call ihex_range
        test eax, eax
        je objtool_LBB18_676
objtool_LBB18_598:
        mov edi, dword[r12 + rbx + 32]
        call byte_size
        mov r13d, eax
        mov rax, qword[payload]
        mov rsi, qword[rax + 8*r14]
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        je objtool_LBB18_600
        lea rax, [r12 + rbx]
        add rax, 32
        mov edx, dword[rax]
        mov r14, qword[rbp - 64]
        mov rdi, r14
        call copy_bytes
        mov rsi, r14
objtool_LBB18_600:
        add rbx, r12
        add rbx, 16
        mov rdi, qword[rbx]
        mov r13d, r13d
        mov rdx, r13
        call ihex_range
        test eax, eax
        je objtool_LBB18_676
        add r13, qword[rbx]
        mov eax, dword[rbp - 48]
        inc eax
        jmp objtool_LBB18_592
objtool_LBB18_602:
        lea rax, [objtool_L_str_209]
objtool_LBB18_603:
        mov qword[transform_error], rax
objtool_LBB18_604:
        lea r12, [objtool_L_str_173]
        jmp objtool_LBB18_61
objtool_LBB18_605:
        cmp byte[padding], 1
        jne objtool_LBB18_604
        cmp dword[input_format], 1
        jne objtool_LBB18_604
        cmp dword[input_size], 0
        jne objtool_LBB18_604
        lea rdi, [objtool_L_str_181]
        call selected
        test eax, eax
        je objtool_LBB18_604
        mov rax, qword[names]
        mov rdi, qword[rax + 8]
        mov rbx, qword[sections]
        lea rsi, [rbx + 64]
        call place_section
        test eax, eax
        je objtool_LBB18_604
        mov rax, qword[rbx + 80]
        xor edx, edx
        div qword[rbp - 48]
        mov qword[rbp - 112], rax
        push 1
        pop r15
        jmp objtool_LBB18_557
objtool_LBB18_611:
        cmp dword[input_format], 1
        jne objtool_LBB18_676
        cmp dword[input_size], 0
        jne objtool_LBB18_676
        lea rdi, [objtool_L_str_181]
        call selected
        test eax, eax
        jne objtool_LBB18_585
        jmp objtool_LBB18_676
objtool_LBB18_614:
        cmp word[r8 + 16], 0
        jne objtool_LBB18_620
        push 8
objtool_LBB18_616:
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
        ja objtool_LBB18_620
        mov eax, dword[coff_header]
        mov qword[rbp - 64], rax
        mov ebx, dword[original_count]
        mov rax, qword[rbp - 72]
        mov eax, dword[r8 + rax]
        test rax, rax
        jne objtool_LBB18_660
        cmp dword[rbp - 56], 0
        je objtool_LBB18_660
objtool_LBB18_620:
        lea r12, [objtool_L_str_176]
        jmp objtool_LBB18_61
objtool_LBB18_621:
        lea r12, [objtool_L_str_199]
        jmp objtool_LBB18_61
objtool_LBB18_622:
        mov rax, qword[rbp - 56]
        or eax, dword[input_size]
        jne objtool_LBB18_625
        mov rax, qword[names]
        mov rdi, qword[rax + 8]
        mov rbx, qword[sections]
        lea rsi, [rbx + 64]
        call place_section
        test eax, eax
        je objtool_LBB18_676
        mov r13, qword[rbx + 80]
objtool_LBB18_625:
        mov rdx, qword[pad_to]
        sub rdx, r13
        jbe objtool_LBB18_627
        mov rdi, r13
        xor esi, esi
        call ihex_range
        test eax, eax
        je objtool_LBB18_676
objtool_LBB18_627:
        cmp qword[rbp - 72], 0
        je objtool_LBB18_675
        mov rcx, qword[rbp - 72]
        mov eax, ecx
        bswap eax
        mov dword[rbp - 528], eax
        cmp rcx, 1048575
        ja objtool_LBB18_673
        mov rax, qword[rbp - 72]
        shr eax, 12
        and al, -16
        mov byte[rbp - 528], al
        mov byte[rbp - 527], 0
        jmp objtool_LBB18_674
objtool_LBB18_630:
        mov rax, qword[pad_to]
        sub rax, qword[rbp - 112]
        jbe objtool_LBB18_303
        mov ecx, dword[used]
        cmp rax, rcx
        jbe objtool_LBB18_303
        cmp rax, 67108865
        jae objtool_LBB18_677
        mov rdx, qword[result_bytes]
        mov sil, byte[gap_byte]
objtool_LBB18_634:
        cmp rax, rcx
        je objtool_LBB18_678
        mov byte[rdx + rcx], sil
        inc rcx
        jmp objtool_LBB18_634
objtool_LBB18_636:
        cmp dword[rbp - 128], 0
        je objtool_LBB18_396
        push 64
        pop rdi
        push 1
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB18_396
        mov ecx, dword[symtab]
        mov rax, rcx
        mov qword[rbp - 96], rcx
        test rcx, rcx
        je objtool_LBB18_957
        mov rcx, qword[new_index]
        mov rax, qword[rbp - 96]
        mov qword[rbp - 56], rcx
        mov eax, dword[rcx + 4*rax]
        mov qword[rbp - 136], rax
        test rax, rax
        je objtool_LBB18_957
        mov ecx, dword[add_count]
        mov rax, qword[new_sections]
        mov qword[rbp - 72], rax
        mov qword[rbp - 152], rcx
        test rcx, rcx
        je objtool_LBB18_704
        mov eax, dword[symcount]
        mov dword[rbp - 120], eax
        mov r15d, dword[sec_count]
        mov rax, qword[names]
        mov qword[rbp - 112], rax
        xor eax, eax
        mov qword[rbp - 80], rax
        lea rax, [objtool_L_str_221]
        mov qword[rbp - 88], rax
objtool_LBB18_642:
        mov rax, qword[rbp - 80]
        cmp rax, qword[rbp - 152]
        je objtool_LBB18_704
        imul rax, qword[rbp - 80], 48
        lea rdx, [additions]
        cmp qword[rax + rdx + 16], 0
        mov ecx, 0
        cmove ecx, dword[rbp - 120]
        mov dword[rax + rdx + 40], ecx
        and dword[rax + rdx + 36], 0
        mov r13, qword[rax + rdx + 8]
        test r13, r13
        je objtool_LBB18_659
        lea rcx, [additions]
        add rax, rcx
        add rax, 36
        mov qword[rbp - 64], rax
        mov dword[rbp - 48], 0
        push 1
        pop r14
objtool_LBB18_645:
        cmp r14, r15
        jae objtool_LBB18_658
        mov rax, qword[rbp - 56]
        mov ebx, dword[rax + 4*r14]
        test rbx, rbx
        je objtool_LBB18_656
        mov edi, r14d
        call prefix_for
        mov rsi, r13
        test rax, rax
        je objtool_LBB18_650
        mov r12, rax
        mov rdi, r13
        mov rsi, rax
        call starts
        test eax, eax
        je objtool_LBB18_656
        mov rdi, r12
        call length
        mov esi, eax
        add rsi, r13
objtool_LBB18_650:
        mov rax, qword[rbp - 112]
        mov rdi, qword[rax + 8*r14]
        call same
        test eax, eax
        je objtool_LBB18_656
        cmp dword[rbp - 48], 0
        jne objtool_LBB18_702
        mov rax, rbx
        shl rax, 6
        mov rcx, qword[rbp - 72]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 16
        ja objtool_LBB18_657
        mov edx, 115074
        bt edx, ecx
        jae objtool_LBB18_657
objtool_LBB18_654:
        mov rcx, qword[rbp - 64]
        mov rcx, qword[rcx - 12]
        mov rdx, qword[rbp - 72]
        cmp rcx, qword[rdx + rax + 32]
        ja objtool_LBB18_702
        mov rax, qword[rbp - 64]
        mov dword[rax], ebx
        mov eax, ebx
        mov dword[rbp - 48], ebx
objtool_LBB18_656:
        inc r14
        jmp objtool_LBB18_645
objtool_LBB18_657:
        cmp ecx, 1879048193
        je objtool_LBB18_654
        jmp objtool_LBB18_702
objtool_LBB18_658:
        cmp dword[rbp - 48], 0
        je objtool_LBB18_703
objtool_LBB18_659:
        inc qword[rbp - 80]
        jmp objtool_LBB18_642
objtool_LBB18_660:
        mov ecx, dword[input_size]
        cmp ecx, eax
        jb objtool_LBB18_620
        mov rdx, qword[rbp - 56]
        imul edx, dword[rbp - 48]
        mov rsi, rcx
        sub rsi, rax
        cmp rsi, rdx
        jb objtool_LBB18_620
        imul edi, ebx, 40
        mov r9, qword[rbp - 64]
        add edi, r9d
        add edi, -40
        mov dword[rbp - 80], edi
        add r8, rax
        mov qword[rbp - 152], r8
        lea rdi, [r8 + rdx]
        mov qword[rbp - 96], rdi
        test rax, rax
        je objtool_LBB18_679
        cmp eax, dword[rbp - 80]
        jb objtool_LBB18_620
        lea edi, [rdx + 4]
        cmp rsi, rdi
        jb objtool_LBB18_620
        mov rsi, qword[rbp - 96]
        mov esi, dword[rsi]
        mov qword[rbp - 120], rsi
        cmp rsi, 4
        jb objtool_LBB18_620
        add eax, edx
        cmp ecx, eax
        jb objtool_LBB18_620
        sub rcx, rax
        cmp rcx, qword[rbp - 120]
        jb objtool_LBB18_620
        cmp dword[rbp - 120], 4
        jne objtool_LBB18_835
        push 4
        pop rax
        jmp objtool_LBB18_680
objtool_LBB18_670:
        lea edx, [rcx + 2]
        mov dword[sec_count], edx
objtool_LBB18_671:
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
        lea r8, [objtool_L_str_182]
        mov qword[rbx + 8*rcx], r8
        mov r8, qword[payload]
        lea r9, [prepare_additions.zero]
        mov qword[r8 + 8*rcx], r9
        test eax, eax
        jne objtool_LBB18_369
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
        mov qword[rbx + 8*rax], r14
        lea rsi, [objtool_L_str_185]
        mov qword[r8 + 8*rax], rsi
        jmp objtool_LBB18_369
objtool_LBB18_673:
        push 5
        pop rax
        mov dword[rbp - 112], eax
objtool_LBB18_674:
        lea rdx, [rbp - 528]
        push 4
        pop rcx
        mov edi, dword[rbp - 112]
        xor esi, esi
        call ihex_record
        test eax, eax
        je objtool_LBB18_676
objtool_LBB18_675:
        xor r12d, r12d
        push 1
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call ihex_record
        test eax, eax
        jne objtool_LBB18_61
objtool_LBB18_676:
        lea r12, [objtool_L_str_172]
        jmp objtool_LBB18_61
objtool_LBB18_677:
        lea rax, [objtool_L_str_210]
        jmp objtool_LBB18_603
objtool_LBB18_678:
        mov dword[used], eax
        jmp objtool_LBB18_303
objtool_LBB18_679:
        xor eax, eax
objtool_LBB18_680:
        mov qword[rbp - 120], rax
objtool_LBB18_681:
        mov rax, qword[required]
        xor ecx, ecx
objtool_LBB18_682:
        cmp qword[rbp - 56], rcx
        je objtool_LBB18_684
        mov byte[rax + rcx], 0
        inc rcx
        jmp objtool_LBB18_682
objtool_LBB18_684:
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 56]
        lea rcx, [4*rcx]
        xor edx, edx
objtool_LBB18_685:
        cmp rcx, rdx
        je objtool_LBB18_687
        mov byte[rax + rdx], -1
        inc rdx
        jmp objtool_LBB18_685
objtool_LBB18_687:
        mov r14, qword[names]
        xor r15d, r15d
        push 1
        pop r13
        mov rax, qword[coff_index]
        mov qword[rbp - 112], rax
objtool_LBB18_688:
        cmp r13, rbx
        jae objtool_LBB18_696
        mov r12, qword[r14 + 8*r13]
        mov rdi, r12
        call selected
        test eax, eax
        je objtool_LBB18_695
        push 3
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        jne objtool_LBB18_620
        push 2
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB18_694
        cmp dword[rax + 24], 0
        jns objtool_LBB18_620
        mov rax, qword[rax + 16]
        mov qword[r14 + 8*r13], rax
objtool_LBB18_694:
        inc r15d
        mov rax, qword[rbp - 112]
        mov dword[rax + 4*r13], r15d
objtool_LBB18_695:
        inc r13
        jmp objtool_LBB18_688
objtool_LBB18_696:
        test r15d, r15d
        je objtool_LBB18_620
        imul eax, r15d, 40
        mov dword[rbp - 136], eax
        mov rdi, qword[rbp - 64]
        add edi, eax
        push 1
        pop rsi
        mov qword[rbp - 64], rsi
        call reserve
        test eax, eax
        js objtool_LBB18_620
        mov r14, qword[result_bytes]
        mov rsi, qword[source_bytes]
        mov edx, dword[coff_header]
        mov rdi, r14
        call memcpy
        mov eax, r15d
        shr eax, 8
        cmp dword[rbp - 48], 20
        jne objtool_LBB18_797
        mov byte[r14 + 44], r15b
        mov byte[r14 + 45], al
        mov eax, r15d
        shr eax, 16
        mov byte[r14 + 46], al
        shr r15d, 24
        push 47
        pop rcx
        mov eax, r15d
        jmp objtool_LBB18_798
objtool_LBB18_700:
        lea rax, [objtool_L_str_211]
        jmp objtool_LBB18_701
objtool_LBB18_702:
        lea rax, [objtool_L_str_220]
        mov qword[rbp - 88], rax
objtool_LBB18_703:
        mov rax, qword[rbp - 88]
        jmp objtool_LBB18_796
objtool_LBB18_704:
        mov eax, dword[strtab]
        mov rcx, qword[rbp - 56]
        mov edx, dword[rcx + 4*rax]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 96]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 112], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 184], rax
        and dword[rax], 0
        xor eax, eax
        mov r14, qword[new_symbols]
objtool_LBB18_705:
        cmp rax, 24
        je objtool_LBB18_707
        mov byte[r14 + rax], 0
        inc rax
        jmp objtool_LBB18_705
objtool_LBB18_707:
        mov eax, dword[used]
        shl rdx, 6
        mov rcx, qword[rbp - 72]
        mov qword[rbp - 224], rdx
        mov qword[rcx + rdx + 24], rax
        lea rdi, [objtool_L_str_185]
        call add_string
        test eax, eax
        js objtool_LBB18_396
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 224]
        add rax, rcx
        add rax, 24
        mov qword[rbp - 208], rax
        mov eax, dword[symcount]
        mov dword[rbp - 88], eax
        mov al, byte[all]
        mov byte[rbp - 160], al
        mov al, byte[locals]
        mov byte[rbp - 176], al
        mov al, byte[unused]
        mov byte[rbp - 97], al
        mov al, byte[temporary]
        mov byte[rbp - 248], al
        mov al, byte[debug]
        mov byte[rbp - 200], al
        mov rax, qword[required]
        mov qword[rbp - 192], rax
        mov al, byte[keep_files]
        mov byte[rbp - 216], al
        mov al, byte[keep_global]
        mov byte[rbp - 139], al
        mov al, byte[localize_hidden]
        mov byte[rbp - 138], al
        mov al, byte[weaken_all]
        mov byte[rbp - 137], al
        imul rax, qword[rbp - 152], 48
        mov qword[rbp - 48], rax
        push 1
        pop rax
        mov dword[rbp - 64], eax
        mov dword[rbp - 168], eax
objtool_LBB18_709:
        mov eax, dword[rbp - 64]
        cmp eax, dword[rbp - 88]
        jae objtool_LBB18_854
        mov rdi, qword[rbp - 112]
        mov esi, dword[rbp - 64]
        call symbol_name
        mov r13, rax
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB18_396
        mov r12, rax
        mov ecx, dword[rbp - 64]
        mov rax, rcx
        mov qword[rbp - 80], rcx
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
        or al, byte[rbp - 160]
        mov byte[rbp - 232], 1
        test al, 1
        jne objtool_LBB18_723
        test byte[rbp - 97], 1
        je objtool_LBB18_715
        cmp r15b, 16
        jb objtool_LBB18_723
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 152]
        cmp word[rax + rcx + 6], 0
        jne objtool_LBB18_718
        jmp objtool_LBB18_723
objtool_LBB18_715:
        cmp r15b, 16
        setb al
        and al, byte[rbp - 248]
        cmp al, 1
        jne objtool_LBB18_718
        mov rdi, r12
        lea rsi, [objtool_L_str_212]
        call starts
        test eax, eax
        jne objtool_LBB18_723
        mov rdi, r12
        lea rsi, [objtool_L_str_216]
        call starts
        test eax, eax
        jne objtool_LBB18_723
objtool_LBB18_718:
        test byte[rbp - 200], 1
        je objtool_LBB18_722
        cmp byte[rbp - 120], 4
        je objtool_LBB18_723
        cmp r15b, 15
        ja objtool_LBB18_722
        mov rdi, r12
        lea rsi, [objtool_L_str_217]
        call starts
        test eax, eax
        jne objtool_LBB18_723
objtool_LBB18_722:
        push 11
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne byte[rbp - 232]
objtool_LBB18_723:
        mov rax, qword[rbp - 192]
        mov rcx, qword[rbp - 80]
        mov r15b, byte[rax + rcx]
        test r15b, r15b
        sete byte[rbp - 256]
        push 4
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne bl
        je objtool_LBB18_725
        test r15b, r15b
        jne objtool_LBB18_396
objtool_LBB18_725:
        cmp byte[rbp - 120], 4
        sete al
        test byte[rbp - 216], al
        jne objtool_LBB18_727
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB18_750
objtool_LBB18_727:
        xor ebx, ebx
objtool_LBB18_728:
        mov rdi, qword[rbp - 112]
        mov esi, dword[rbp - 64]
        call symbol_section
        test eax, eax
        je objtool_LBB18_730
        mov eax, eax
        mov rcx, qword[rbp - 56]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB18_732
objtool_LBB18_730:
        test ebx, ebx
        jne objtool_LBB18_732
        mov rdi, r13
        call reserve_name
        mov bl, 1
        test eax, eax
        jne objtool_LBB18_734
        jmp objtool_LBB18_396
objtool_LBB18_732:
        test r15b, r15b
        jne objtool_LBB18_396
        xor ebx, ebx
objtool_LBB18_734:
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 152]
        add rax, rcx
        add rax, 4
        mov qword[rbp - 120], rax
        xor r15d, r15d
objtool_LBB18_735:
        cmp qword[rbp - 48], r15
        je objtool_LBB18_742
        test bl, bl
        je objtool_LBB18_738
        lea rax, [additions]
        mov rsi, qword[r15 + rax]
        mov rdi, r12
        call same
        test eax, eax
        jne objtool_LBB18_795
objtool_LBB18_738:
        lea rax, [additions]
        cmp dword[r15 + rax + 40], 0
        jne objtool_LBB18_741
        lea rax, [additions]
        mov rsi, qword[r15 + rax + 16]
        mov rdi, r13
        call same
        test eax, eax
        je objtool_LBB18_741
        lea rax, [additions]
        mov ecx, dword[rbp - 64]
        mov dword[r15 + rax + 40], ecx
objtool_LBB18_741:
        add r15, 48
        jmp objtool_LBB18_735
objtool_LBB18_742:
        test bl, bl
        je objtool_LBB18_749
        mov rax, qword[rbp - 120]
        movzx eax, byte[rax]
        mov ebx, eax
        shr ebx, 4
        mov rcx, qword[rbp - 112]
        mov rdx, qword[rbp - 152]
        movzx ecx, word[rcx + rdx + 6]
        test cx, cx
        je objtool_LBB18_758
        cmp cx, -14
        je objtool_LBB18_758
        mov ecx, eax
        and ecx, 15
        cmp ecx, 4
        je objtool_LBB18_758
        cmp ecx, 3
        je objtool_LBB18_758
        cmp al, 15
        ja objtool_LBB18_751
        push 8
        pop rdi
        mov rsi, r12
        call find_rule
        xor r15d, r15d
        test rax, rax
        setne r15b
        jmp objtool_LBB18_759
objtool_LBB18_749:
        mov rax, qword[rbp - 184]
        mov rcx, qword[rbp - 80]
        and dword[rax + 4*rcx], 0
        jmp objtool_LBB18_760
objtool_LBB18_750:
        mov al, byte[rbp - 256]
        and al, byte[rbp - 232]
        or bl, al
        movzx ebx, bl
        jmp objtool_LBB18_728
objtool_LBB18_751:
        lea eax, [rbx - 1]
        cmp eax, 1
        ja objtool_LBB18_758
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 152]
        mov r13b, byte[rax + rcx + 5]
        push 7
        pop rdi
        mov rsi, r12
        call find_rule
        xor r15d, r15d
        test rax, rax
        jne objtool_LBB18_759
        test byte[rbp - 139], 1
        je objtool_LBB18_755
        push 9
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB18_759
objtool_LBB18_755:
        and r13b, 3
        dec r13b
        cmp r13b, 2
        setb al
        and al, byte[rbp - 138]
        mov ecx, eax
        or cl, byte[rbp - 137]
        test cl, 1
        je objtool_LBB18_757
        xor al, 1
        movzx r15d, al
        add r15d, r15d
        jmp objtool_LBB18_759
objtool_LBB18_757:
        push 10
        pop rdi
        mov rsi, r12
        call find_rule
        push 2
        pop rcx
        mov r15d, ecx
        test rax, rax
        jne objtool_LBB18_759
objtool_LBB18_758:
        mov r15d, ebx
objtool_LBB18_759:
        lea eax, [r15 + 1]
        mov rcx, qword[rbp - 184]
        mov rdx, qword[rbp - 80]
        mov dword[rcx + 4*rdx], eax
        cmp r15d, 1
        adc dword[rbp - 168], 0
objtool_LBB18_760:
        inc dword[rbp - 64]
        jmp objtool_LBB18_709
objtool_LBB18_761:
        mov eax, dword[symcount]
        mov qword[rbp - 88], rax
        lea eax, [4*r12]
        mov qword[rbp - 128], rax
        mov eax, dword[strtab]
        mov qword[rbp - 160], rax
        push 1
        pop r14
        mov rax, qword[group_of]
        mov qword[rbp - 48], rax
objtool_LBB18_762:
        cmp r14, r12
        jae objtool_LBB18_858
        mov rax, r14
        shl rax, 6
        mov rcx, qword[rbp - 96]
        cmp dword[rcx + rax + 4], 17
        jne objtool_LBB18_794
        test bl, bl
        jne objtool_LBB18_93
        mov rcx, qword[rbp - 96]
        mov edx, dword[rbp - 136]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB18_93
        mov rcx, qword[rbp - 96]
        mov esi, dword[rcx + rax + 44]
        test rsi, rsi
        je objtool_LBB18_93
        cmp esi, dword[rbp - 88]
        jae objtool_LBB18_93
        mov rcx, qword[rbp - 96]
        mov rcx, qword[rcx + rax + 32]
        mov qword[rbp - 72], rcx
        cmp rcx, 8
        jb objtool_LBB18_93
        mov rcx, qword[rbp - 72]
        cmp rcx, qword[rbp - 128]
        ja objtool_LBB18_93
        mov rcx, qword[rbp - 72]
        and ecx, 3
        jne objtool_LBB18_93
        mov rcx, qword[rbp - 96]
        cmp qword[rcx + rax + 56], 4
        jne objtool_LBB18_93
        mov rcx, qword[rbp - 96]
        cmp qword[rcx + rax + 48], 4
        jne objtool_LBB18_93
        mov rcx, qword[rbp - 96]
        test byte[rcx + rax + 24], 3
        jne objtool_LBB18_93
        mov rcx, qword[rbp - 96]
        cmp qword[rcx + rax + 8], 0
        jne objtool_LBB18_93
        mov rax, qword[rbp - 80]
        mov rax, qword[rax + 8*r14]
        mov qword[rbp - 120], rax
        cmp dword[rax], 1
        ja objtool_LBB18_93
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 56]
        mov r15, qword[rax + 8*rcx]
        imul r13, rsi, 24
        mov rdi, r15
        call symbol_section
        mov dl, byte[r15 + r13 + 4]
        and dl, 15
        cmp dl, 4
        je objtool_LBB18_93
        mov ecx, eax
        cmp eax, r12d
        jae objtool_LBB18_780
        cmp r14, rcx
        je objtool_LBB18_780
        mov rsi, rcx
        shl rsi, 6
        mov rdi, qword[rbp - 96]
        cmp dword[rdi + rsi + 4], 17
        je objtool_LBB18_93
objtool_LBB18_780:
        add r15, r13
        mov rsi, qword[rbp - 80]
        mov rdi, qword[rbp - 160]
        mov rsi, qword[rsi + 8*rdi]
        mov edi, dword[r15]
        cmp byte[rsi + rdi], 0
        jne objtool_LBB18_785
        cmp dl, 3
        jne objtool_LBB18_93
        test eax, eax
        je objtool_LBB18_93
        cmp eax, r12d
        jae objtool_LBB18_93
        mov rax, qword[rbp - 64]
        mov rax, qword[rax + 8*rcx]
        cmp byte[rax], 0
        je objtool_LBB18_93
objtool_LBB18_785:
        push 4
        pop rax
objtool_LBB18_786:
        mov eax, eax
        cmp qword[rbp - 72], rax
        jbe objtool_LBB18_794
        mov rcx, qword[rbp - 120]
        mov ecx, dword[rcx + rax]
        cmp ecx, r12d
        jae objtool_LBB18_93
        cmp r14, rcx
        jae objtool_LBB18_93
        mov rdx, qword[rbp - 48]
        cmp dword[rdx + 4*rcx], 0
        jne objtool_LBB18_93
        mov rdx, rcx
        shl rdx, 6
        mov rsi, qword[rbp - 96]
        mov edx, dword[rsi + rdx + 4]
        cmp edx, 18
        ja objtool_LBB18_792
        mov esi, 393228
        bt esi, edx
        jb objtool_LBB18_93
objtool_LBB18_792:
        cmp edx, 1879002115
        je objtool_LBB18_93
        mov rdx, qword[rbp - 48]
        mov dword[rdx + 4*rcx], r14d
        add eax, 4
        jmp objtool_LBB18_786
objtool_LBB18_794:
        inc r14
        jmp objtool_LBB18_762
objtool_LBB18_795:
        lea rax, [objtool_L_str_218]
objtool_LBB18_796:
        mov qword[add_error], rax
        jmp objtool_LBB18_396
objtool_LBB18_797:
        mov byte[r14 + 2], r15b
        push 3
        pop rcx
objtool_LBB18_798:
        mov byte[r14 + rcx], al
objtool_LBB18_799:
        mov ebx, dword[original_count]
        cmp qword[rbp - 64], rbx
        jae objtool_LBB18_836
        mov rax, qword[coff_index]
        mov rcx, qword[rbp - 64]
        mov r14d, dword[rax + 4*rcx]
        test r14d, r14d
        je objtool_LBB18_834
        mov rdi, qword[source_bytes]
        mov r15d, dword[coff_header]
        lea rax, [rdi + r15]
        imul ecx, dword[rbp - 64], 40
        mov edx, 4294967256
        add ecx, edx
        and ecx, -8
        cmp word[rcx + rax + 34], 0
        jne objtool_LBB18_620
        lea rdx, [rax + rcx]
        mov ebx, dword[rcx + rax + 36]
        mov esi, dword[input_size]
        mov qword[rbp - 112], rdx
        mov ecx, dword[rbp - 80]
        lea r8, [rbp - 240]
        lea r9, [rbp - 528]
        call relocation_table
        test eax, eax
        je objtool_LBB18_620
        add r15, qword[result_bytes]
        imul edi, r14d, 40
        add edi, -40
        add rdi, r15
        mov r12, rdi
        mov rsi, qword[rbp - 112]
        push 40
        pop rdx
        call memcpy
        xor eax, eax
objtool_LBB18_804:
        cmp rax, 16
        je objtool_LBB18_806
        mov rcx, r12
        mov byte[r12 + rax + 20], 0
        inc rax
        jmp objtool_LBB18_804
objtool_LBB18_806:
        test bl, bl
        js objtool_LBB18_813
        mov rax, qword[sections]
        mov r15, qword[rbp - 64]
        shl r15, 6
        mov rdi, qword[rax + r15 + 32]
        test rdi, rdi
        je objtool_LBB18_813
        mov eax, dword[rbp - 80]
        mov rcx, qword[rbp - 112]
        cmp dword[rcx + 20], eax
        jb objtool_LBB18_620
        call byte_size
        mov r14d, eax
        mov edi, eax
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB18_620
        mov rcx, r12
        mov dword[r12 + 16], r14d
        test r14d, r14d
        je objtool_LBB18_812
        mov rcx, r12
        mov dword[r12 + 20], eax
objtool_LBB18_812:
        mov edi, eax
        add rdi, qword[result_bytes]
        mov rax, qword[payload]
        mov rcx, qword[rbp - 64]
        mov rsi, qword[rax + 8*rcx]
        mov rax, qword[sections]
        mov edx, dword[rax + r15 + 32]
        call copy_bytes
objtool_LBB18_813:
        cmp byte[all], 0
        jne objtool_LBB18_833
        mov eax, dword[rbp - 528]
        mov qword[rbp - 88], rax
        test eax, eax
        je objtool_LBB18_833
        mov eax, dword[reverse_group]
        or eax, dword[stride]
        jne objtool_LBB18_926
        test bl, bl
        js objtool_LBB18_620
        shr ebx, 24
        and ebx, 1
        mov rax, qword[rbp - 88]
        lea r13d, [rax + rbx]
        imul rdi, r13, 10
        push 2
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB18_620
        mov r14d, eax
        mov edi, eax
        add rdi, qword[result_bytes]
        mov r15d, dword[rbp - 240]
        add r15, qword[source_bytes]
        imul rax, rbx, 10
        mov rsi, r15
        sub rsi, rax
        imul edx, r13d, 10
        call memcpy
        mov dword[r12 + 24], r14d
        mov rax, qword[rbp - 112]
        movzx eax, word[rax + 32]
        mov word[r12 + 32], ax
        mov rax, qword[sections]
        mov rcx, qword[rbp - 64]
        shl rcx, 6
        add rax, rcx
        add rax, 32
        mov rcx, qword[required]
        imul rdx, qword[rbp - 88], 10
        xor esi, esi
objtool_LBB18_819:
        cmp rdx, rsi
        je objtool_LBB18_834
        mov edi, esi
        and edi, -2
        movzx r9d, word[r15 + rdi + 8]
        test r9d, r9d
        je objtool_LBB18_832
        mov r8d, dword[r15 + rdi + 4]
        push 8
        pop r10
        cmp r9d, 1
        je objtool_LBB18_828
        cmp r9d, 10
        je objtool_LBB18_826
        cmp r9d, 15
        jne objtool_LBB18_827
        test rsi, rsi
        je objtool_LBB18_620
        cmp word[r15 + rdi - 2], 14
        je objtool_LBB18_832
        jmp objtool_LBB18_620
objtool_LBB18_826:
        push 2
        pop r10
        jmp objtool_LBB18_828
objtool_LBB18_827:
        xor r10d, r10d
        cmp r9w, 12
        setne r10b
        lea r10, [r10 + 2*r10]
        inc r10
objtool_LBB18_828:
        cmp r8d, dword[rbp - 56]
        jae objtool_LBB18_620
        cmp r9w, 16
        ja objtool_LBB18_620
        mov edi, dword[r15 + rdi]
        add r10, rdi
        cmp r10, qword[rax]
        ja objtool_LBB18_620
        mov byte[rcx + r8], 1
objtool_LBB18_832:
        add rsi, 10
        jmp objtool_LBB18_819
objtool_LBB18_833:
        mov rcx, r12
        mov byte[r12 + 36], bl
        mov byte[rcx + 37], bh
        mov eax, ebx
        shr eax, 16
        mov byte[r12 + 38], al
        shr ebx, 24
        and bl, -2
        mov byte[r12 + 39], bl
objtool_LBB18_834:
        inc qword[rbp - 64]
        jmp objtool_LBB18_799
objtool_LBB18_835:
        mov rax, qword[rbp - 120]
        dec eax
        mov rcx, qword[rbp - 96]
        cmp byte[rcx + rax], 0
        jne objtool_LBB18_620
        jmp objtool_LBB18_681
objtool_LBB18_836:
        xor ecx, ecx
        mov rax, qword[rbp - 48]
        cmp rax, 20
        setne cl
        shl ecx, 16
        add ecx, -2
        mov dword[rbp - 160], ecx
        lea ecx, [rax - 1]
        mov qword[rbp - 64], rcx
        add eax, -2
        mov qword[rbp - 112], rax
        mov al, byte[all]
        mov byte[rbp - 192], al
        xor eax, eax
        mov rcx, qword[required]
        mov qword[rbp - 216], rcx
objtool_LBB18_837:
        cmp dword[rbp - 56], eax
        jbe objtool_LBB18_884
        mov ecx, eax
        mov rdx, qword[rbp - 48]
        imul ecx, edx
        add rcx, qword[rbp - 152]
        cmp rdx, 20
        jne objtool_LBB18_840
        mov esi, dword[rcx + 12]
        jmp objtool_LBB18_841
objtool_LBB18_840:
        movzx esi, word[rcx + 12]
objtool_LBB18_841:
        mov rdx, qword[rbp - 64]
        movzx edx, byte[rcx + rdx]
        mov rdi, qword[rbp - 56]
        sub edi, eax
        cmp edi, edx
        jbe objtool_LBB18_620
        cmp esi, ebx
        jb objtool_LBB18_844
        cmp esi, dword[rbp - 160]
        jb objtool_LBB18_620
objtool_LBB18_844:
        mov rdi, qword[rbp - 112]
        cmp byte[rcx + rdi], 105
        jne objtool_LBB18_853
        test esi, esi
        jne objtool_LBB18_853
        cmp dword[rcx + 8], 0
        jne objtool_LBB18_853
        cmp edx, 1
        jne objtool_LBB18_620
        mov rsi, qword[rbp - 48]
        mov esi, dword[rcx + rsi]
        cmp esi, dword[rbp - 56]
        jae objtool_LBB18_620
        cmp esi, eax
        je objtool_LBB18_620
        mov rdi, qword[rbp - 48]
        mov ecx, dword[rcx + rdi + 4]
        add ecx, -5
        cmp ecx, -4
        jb objtool_LBB18_620
        test byte[rbp - 192], 1
        jne objtool_LBB18_853
        mov rcx, qword[rbp - 216]
        mov byte[rcx + rsi], 1
objtool_LBB18_853:
        add eax, edx
        inc eax
        jmp objtool_LBB18_837
objtool_LBB18_854:
        xor eax, eax
objtool_LBB18_855:
        cmp qword[rbp - 48], rax
        je objtool_LBB18_864
        lea rcx, [additions]
        cmp dword[rax + rcx + 40], 0
        je objtool_LBB18_883
        lea rcx, [additions]
        cmp dword[rax + rcx + 32], 16
        adc dword[rbp - 168], 0
        add rax, 48
        jmp objtool_LBB18_855
objtool_LBB18_858:
        mov rax, qword[rbp - 96]
        add rax, 68
        push 1
        pop rcx
objtool_LBB18_859:
        cmp rcx, r12
        jae objtool_LBB18_928
        mov rdx, qword[rbp - 48]
        mov edx, dword[rdx + 4*rcx]
        test edx, edx
        setne sil
        test byte[rax + 5], 2
        sete dil
        cmp dil, sil
        je objtool_LBB18_93
        cmp dword[rax], 4
        jne objtool_LBB18_863
        mov esi, dword[rax + 40]
        mov rdi, qword[rbp - 48]
        cmp edx, dword[rdi + 4*rsi]
        jne objtool_LBB18_93
objtool_LBB18_863:
        inc rcx
        add rax, 64
        jmp objtool_LBB18_859
objtool_LBB18_864:
        xor eax, eax
        mov qword[rbp - 64], rax
        push 1
        pop rax
        mov r15d, eax
        mov r12d, dword[rbp - 168]
        mov r13d, eax
objtool_LBB18_865:
        cmp r15d, dword[rbp - 88]
        ja objtool_LBB18_953
        xor ebx, ebx
objtool_LBB18_867:
        cmp qword[rbp - 48], rbx
        je objtool_LBB18_872
        lea rax, [additions]
        cmp dword[rbx + rax + 40], r15d
        jne objtool_LBB18_871
        lea rax, [additions]
        mov rdi, qword[rbx + rax]
        call add_string
        test eax, eax
        js objtool_LBB18_396
        lea r10, [additions]
        mov esi, dword[rbx + r10 + 32]
        cmp esi, 16
        mov ecx, r12d
        sbb ecx, -1
        cmp esi, 16
        mov edx, r13d
        adc edx, 0
        cmp esi, 16
        mov edi, dword[rbx + r10 + 36]
        cmovae r13d, r12d
        cmp edi, 65280
        mov r8d, 65535
        cmovae edi, r8d
        mov r8, qword[rbp - 64]
        push 1
        pop r9
        cmovae r8d, r9d
        mov qword[rbp - 64], r8
        mov dword[rbx + r10 + 44], r13d
        imul r8, r13, 24
        mov r9, qword[rbp - 208]
        sub eax, dword[r9]
        mov r9, qword[rbx + r10 + 24]
        mov dword[r14 + r8], eax
        mov byte[r14 + r8 + 4], sil
        test edi, edi
        mov eax, 65521
        cmove edi, eax
        mov byte[r14 + r8 + 5], 0
        mov word[r14 + r8 + 6], di
        mov qword[r14 + r8 + 8], r9
        and qword[r14 + r8 + 16], 0
        mov r12d, ecx
        mov r13d, edx
objtool_LBB18_871:
        add rbx, 48
        jmp objtool_LBB18_867
objtool_LBB18_872:
        cmp r15d, dword[rbp - 88]
        je objtool_LBB18_882
        mov ecx, r15d
        mov rax, qword[rbp - 184]
        mov qword[rbp - 80], rcx
        mov eax, dword[rax + 4*rcx]
        mov dword[rbp - 120], eax
        test eax, eax
        je objtool_LBB18_882
        imul rax, qword[rbp - 80], 24
        mov rdi, qword[rbp - 112]
        mov bl, byte[rdi + rax + 4]
        mov cl, byte[rdi + rax + 5]
        mov byte[rbp - 160], cl
        movzx ecx, word[rdi + rax + 6]
        mov dword[rbp - 152], ecx
        movups xmm0, dqword[rdi + rax + 8]
        movaps dqword[rbp - 528], xmm0
        mov esi, r15d
        call symbol_section
        test eax, eax
        je objtool_LBB18_876
        mov eax, eax
        mov rcx, qword[rbp - 56]
        mov ecx, dword[rcx + 4*rax]
        cmp ecx, 65280
        mov eax, 65535
        cmovae ecx, eax
        mov dword[rbp - 152], ecx
        mov rax, qword[rbp - 64]
        push 1
        pop rcx
        cmovae eax, ecx
        mov qword[rbp - 64], rax
objtool_LBB18_876:
        mov rdi, qword[rbp - 112]
        mov esi, r15d
        call symbol_name
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB18_396
        cmp byte[rax], 0
        je objtool_LBB18_879
        mov rdi, rax
        call add_string
        jmp objtool_LBB18_880
objtool_LBB18_879:
        mov rax, qword[rbp - 208]
        mov eax, dword[rax]
objtool_LBB18_880:
        test eax, eax
        js objtool_LBB18_396
        mov edi, dword[rbp - 120]
        dec edi
        and bl, 15
        mov ecx, edi
        shl cl, 4
        mov rdx, qword[rbp - 208]
        sub eax, dword[rdx]
        or cl, bl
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
        mov dword[r14 + rsi], eax
        mov byte[r14 + rsi + 4], cl
        mov al, byte[rbp - 160]
        mov byte[r14 + rsi + 5], al
        mov eax, dword[rbp - 152]
        mov word[r14 + rsi + 6], ax
        movaps xmm0, dqword[rbp - 528]
        movups dqword[r14 + rsi + 8], xmm0
        mov rax, qword[rbp - 184]
        mov rcx, qword[rbp - 80]
        mov dword[rax + 4*rcx], edi
        mov r13d, edx
objtool_LBB18_882:
        inc r15d
        jmp objtool_LBB18_865
objtool_LBB18_883:
        lea rax, [objtool_L_str_219]
        jmp objtool_LBB18_796
objtool_LBB18_884:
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
        mov byte[rbp - 97], al
        mov rax, qword[coff_index]
        mov qword[rbp - 248], rax
        xor eax, eax
        mov qword[rbp - 80], rax
        mov rax, qword[sym_index]
        mov qword[rbp - 200], rax
        xor eax, eax
        mov qword[rbp - 168], rax
objtool_LBB18_885:
        mov rax, qword[rbp - 80]
        cmp eax, dword[rbp - 56]
        jae objtool_LBB18_950
        mov r13, qword[rbp - 80]
        mov rax, qword[rbp - 48]
        imul r13d, eax
        add r13, qword[rbp - 152]
        cmp rax, 20
        jne objtool_LBB18_888
        mov eax, dword[r13 + 12]
        jmp objtool_LBB18_889
objtool_LBB18_888:
        movzx eax, word[r13 + 12]
objtool_LBB18_889:
        mov dword[rbp - 88], eax
        mov rax, qword[rbp - 112]
        movzx eax, byte[r13 + rax]
        mov dword[rbp - 128], eax
        mov rax, qword[rbp - 64]
        movzx eax, byte[r13 + rax]
        mov qword[rbp - 176], rax
        mov rdi, r13
        mov rsi, qword[rbp - 96]
        mov rdx, qword[rbp - 120]
        lea rcx, [rbp - 528]
        call coff_symbol
        test rax, rax
        je objtool_LBB18_620
        mov r14, rax
        mov rdi, rax
        call output_name
        test rax, rax
        je objtool_LBB18_620
        mov r12, rax
        mov al, 1
        mov dword[rbp - 184], eax
        test byte[rbp - 192], 1
        jne objtool_LBB18_903
        test byte[rbp - 208], 1
        je objtool_LBB18_895
        cmp dword[rbp - 128], 103
        je objtool_LBB18_903
        mov eax, dword[rbp - 88]
        cmp eax, dword[rbp - 160]
        je objtool_LBB18_903
objtool_LBB18_895:
        cmp dword[rbp - 128], 2
        je objtool_LBB18_900
        cmp dword[rbp - 128], 105
        je objtool_LBB18_900
        test byte[rbp - 138], 1
        jne objtool_LBB18_903
        test byte[rbp - 137], 1
        je objtool_LBB18_900
        mov rdi, r12
        lea rsi, [objtool_L_str_212]
        call starts
        test eax, eax
        jne objtool_LBB18_903
objtool_LBB18_900:
        cmp dword[rbp - 88], 0
        sete al
        and al, byte[rbp - 139]
        cmp al, 1
        jne objtool_LBB18_902
        cmp dword[r13 + 8], 0
        sete al
        mov dword[rbp - 184], eax
        jmp objtool_LBB18_903
objtool_LBB18_902:
        mov dword[rbp - 184], 0
objtool_LBB18_903:
        mov ecx, dword[rbp - 80]
        mov rax, qword[rbp - 216]
        mov qword[rbp - 232], rcx
        mov r15b, byte[rax + rcx]
        test r15b, r15b
        sete byte[rbp - 256]
        push 4
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        setne byte[rbp - 224]
        je objtool_LBB18_905
        test r15b, r15b
        jne objtool_LBB18_620
objtool_LBB18_905:
        cmp dword[rbp - 128], 103
        sete al
        test byte[rbp - 97], al
        jne objtool_LBB18_907
        push 5
        pop rdi
        mov rsi, r12
        call find_rule
        test rax, rax
        je objtool_LBB18_925
objtool_LBB18_907:
        xor eax, eax
objtool_LBB18_908:
        cmp dword[rbp - 88], 0
        je objtool_LBB18_911
        cmp dword[rbp - 88], ebx
        jae objtool_LBB18_911
        mov ecx, dword[rbp - 88]
        mov rdx, qword[rbp - 248]
        cmp dword[rdx + 4*rcx], 0
        je objtool_LBB18_923
objtool_LBB18_911:
        test eax, eax
        jne objtool_LBB18_923
        mov rdi, r14
        call reserve_name
        test eax, eax
        je objtool_LBB18_620
        cmp dword[rbp - 176], 0
        je objtool_LBB18_922
        cmp byte[rbp - 128], 103
        je objtool_LBB18_922
        cmp dword[rbp - 88], ebx
        jae objtool_LBB18_919
        cmp dword[rbp - 88], 0
        je objtool_LBB18_919
        cmp byte[rbp - 128], 3
        jne objtool_LBB18_919
        cmp byte[rbp - 176], 1
        je objtool_LBB18_922
objtool_LBB18_919:
        cmp dword[rbp - 88], 0
        jne objtool_LBB18_620
        cmp byte[rbp - 128], 105
        jne objtool_LBB18_620
        cmp dword[r13 + 8], 0
        jne objtool_LBB18_620
objtool_LBB18_922:
        mov rax, qword[rbp - 168]
        mov rcx, qword[rbp - 200]
        mov rdx, qword[rbp - 232]
        mov dword[rcx + 4*rdx], eax
        mov rcx, qword[rbp - 176]
        add eax, ecx
        inc eax
        mov qword[rbp - 168], rax
        jmp objtool_LBB18_924
objtool_LBB18_923:
        test r15b, r15b
        jne objtool_LBB18_620
objtool_LBB18_924:
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 176]
        add eax, ecx
        inc eax
        mov qword[rbp - 80], rax
        jmp objtool_LBB18_885
objtool_LBB18_925:
        mov al, byte[rbp - 256]
        and al, byte[rbp - 184]
        mov cl, byte[rbp - 224]
        or cl, al
        movzx eax, cl
        jmp objtool_LBB18_908
objtool_LBB18_926:
        lea rax, [objtool_L_str_211]
objtool_LBB18_927:
        mov qword[transform_error], rax
        jmp objtool_LBB18_620
objtool_LBB18_928:
        push 1
        pop rax
        mov qword[rbp - 48], rax
objtool_LBB18_929:
        cmp qword[rbp - 48], r12
        jae objtool_LBB18_279
        mov rax, qword[rbp - 48]
        shl rax, 6
        mov rcx, qword[rbp - 96]
        mov ecx, dword[rcx + rax + 4]
        cmp ecx, 4
        je objtool_LBB18_938
        cmp ecx, 1879002115
        jne objtool_LBB18_948
        test bl, bl
        jne objtool_LBB18_93
        mov rcx, qword[rbp - 96]
        mov edx, dword[rbp - 136]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB18_93
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 48]
        mov r15, qword[rcx + 8*rdx]
        mov qword[rbp - 240], r15
        mov rcx, qword[rbp - 96]
        add r15, qword[rcx + rax + 32]
objtool_LBB18_935:
        cmp qword[rbp - 240], r15
        jae objtool_LBB18_948
        lea rdi, [rbp - 240]
        mov rsi, r15
        call addrsig_next
        test eax, eax
        je objtool_LBB18_93
        cmp eax, dword[rbp - 88]
        jb objtool_LBB18_935
        jmp objtool_LBB18_93
objtool_LBB18_938:
        test bl, bl
        jne objtool_LBB18_93
        mov rcx, qword[rbp - 96]
        mov edx, dword[rbp - 136]
        cmp dword[rcx + rax + 40], edx
        jne objtool_LBB18_93
        mov rdx, qword[rbp - 96]
        mov ecx, dword[rdx + rax + 44]
        shl rcx, 6
        mov edx, dword[rdx + rcx + 4]
        cmp edx, 16
        ja objtool_LBB18_949
        mov esi, 114946
        bt esi, edx
        jae objtool_LBB18_949
objtool_LBB18_942:
        mov rdx, qword[rbp - 96]
        mov rcx, qword[rdx + rcx + 32]
        mov qword[rbp - 120], rcx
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
objtool_LBB18_943:
        mov r15d, r15d
        cmp qword[rbp - 72], r15
        jbe objtool_LBB18_948
        imul r14, r15, 24
        mov rax, qword[rbp - 56]
        mov r13, qword[rax + r14 + 8]
        mov edi, r13d
        call reloc_width
        shr r13, 32
        cmp r13, qword[rbp - 88]
        jae objtool_LBB18_93
        mov rcx, qword[rbp - 120]
        mov rdx, qword[rbp - 56]
        sub rcx, qword[rdx + r14]
        jb objtool_LBB18_93
        inc r15d
        cmp eax, 67108864
        ja objtool_LBB18_943
        mov eax, eax
        cmp rcx, rax
        jae objtool_LBB18_943
        jmp objtool_LBB18_93
objtool_LBB18_948:
        inc qword[rbp - 48]
        jmp objtool_LBB18_929
objtool_LBB18_949:
        cmp edx, 1879048193
        je objtool_LBB18_942
        jmp objtool_LBB18_93
objtool_LBB18_950:
        cmp dword[stride], 0
        je objtool_LBB18_1056
        cmp dword[rbp - 168], 0
        je objtool_LBB18_1056
        lea rax, [objtool_L_str_213]
        jmp objtool_LBB18_927
objtool_LBB18_953:
        mov eax, dword[used]
        mov rcx, qword[rbp - 208]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 72]
        mov rdx, qword[rbp - 224]
        mov qword[rcx + rdx + 32], rax
        imul eax, r12d, 24
        mov rdx, qword[rbp - 136]
        shl rdx, 6
        mov qword[rcx + rdx + 32], rax
        mov eax, dword[rbp - 168]
        mov dword[rcx + rdx + 44], eax
        cmp dword[rbp - 64], 0
        je objtool_LBB18_957
        mov eax, dword[shndx]
        test rax, rax
        je objtool_LBB18_396
        mov rcx, qword[rbp - 128]
        cmp ecx, dword[sec_count]
        jae objtool_LBB18_396
        mov rcx, qword[rbp - 128]
        mov rdi, qword[rbp - 56]
        mov dword[rdi + 4*rax], ecx
        mov eax, ecx
        inc ecx
        shl rax, 6
        mov edx, r12d
        shl rdx, 2
        mov rsi, qword[rbp - 96]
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
        mov qword[rbp - 128], rax
objtool_LBB18_957:
        cmp dword[stride], 0
        je objtool_LBB18_962
        cmp dword[input_format], 1
        je objtool_LBB18_962
        mov rax, qword[new_index]
        mov rcx, qword[rbp - 96]
        mov ecx, dword[rax + 4*rcx]
        mov rdx, qword[new_sections]
        mov qword[rbp - 80], rdx
        test rcx, rcx
        je objtool_LBB18_963
        shl rcx, 6
        mov rdx, qword[rbp - 80]
        cmp qword[rdx + rcx + 32], 25
        jb objtool_LBB18_963
        lea rax, [objtool_L_str_213]
objtool_LBB18_701:
        mov qword[transform_error], rax
        jmp objtool_LBB18_396
objtool_LBB18_962:
        mov rax, qword[new_sections]
        mov qword[rbp - 80], rax
        mov rax, qword[new_index]
objtool_LBB18_963:
        mov ecx, dword[shstrings]
        mov ebx, dword[rax + 4*rcx]
        cmp ecx, dword[strtab]
        jne objtool_LBB18_965
        mov rcx, qword[rbp - 96]
        cmp dword[rax + 4*rcx], 0
        jne objtool_LBB18_966
objtool_LBB18_965:
        mov eax, dword[used]
        mov rcx, rbx
        shl rcx, 6
        mov rdx, qword[rbp - 80]
        mov qword[rdx + rcx + 24], rax
        lea rdi, [objtool_L_str_185]
        call add_string
        test eax, eax
        js objtool_LBB18_396
objtool_LBB18_966:
        shl rbx, 6
        mov rax, qword[rbp - 80]
        mov qword[rbp - 96], rbx
        add rax, rbx
        add rax, 24
        mov qword[rbp - 48], rax
        push 1
        pop r15
        mov eax, dword[sec_count]
        mov dword[rbp - 72], eax
objtool_LBB18_967:
        mov eax, dword[rbp - 72]
        cmp r15, rax
        jae objtool_LBB18_989
        mov rax, qword[new_index]
        mov eax, dword[rax + 4*r15]
        mov qword[rbp - 56], rax
        test rax, rax
        je objtool_LBB18_982
        mov r14, qword[sections]
        mov rax, r15
        shl rax, 6
        cmp dword[r14 + rax + 4], 4
        mov r12d, r15d
        jne objtool_LBB18_971
        mov r12d, dword[r14 + rax + 44]
objtool_LBB18_971:
        mov edi, r12d
        call prefix_for
        mov rbx, rax
        mov r12d, r12d
        cmp r15, r12
        jne objtool_LBB18_973
objtool_LBB18_972:
        mov r14, qword[names]
        mov rsi, qword[r14 + 8*r15]
        mov rdi, rbx
        call add_prefixed
        mov dword[rbp - 64], eax
        jmp objtool_LBB18_978
objtool_LBB18_973:
        test rbx, rbx
        je objtool_LBB18_975
        cmp byte[rbx], 0
        jne objtool_LBB18_976
objtool_LBB18_975:
        mov rax, qword[payload]
        mov ecx, dword[shstrings]
        mov rdx, r12
        shl rdx, 6
        mov esi, dword[r14 + rdx]
        add rsi, qword[rax + 8*rcx]
        push 2
        pop rdi
        call find_rule
        test rax, rax
        je objtool_LBB18_972
objtool_LBB18_976:
        push 5
        pop rdi
        push 1
        pop rsi
        call reserve
        mov dword[rbp - 64], eax
        test eax, eax
        js objtool_LBB18_396
        mov eax, dword[sec_count]
        mov dword[rbp - 72], eax
        mov edi, dword[rbp - 64]
        add rdi, qword[result_bytes]
        lea rsi, [objtool_L_str_215]
        push 5
        pop rdx
        call memcpy
        mov r14, qword[names]
        mov rsi, qword[r14 + 8*r12]
        mov rdi, rbx
        call add_prefixed
objtool_LBB18_978:
        test eax, eax
        js objtool_LBB18_396
        mov eax, dword[original_count]
        cmp r15, rax
        jae objtool_LBB18_983
        mov rax, qword[new_sections]
        mov qword[rbp - 112], rax
objtool_LBB18_981:
        mov rax, qword[rbp - 48]
        mov ecx, dword[rbp - 64]
        sub ecx, dword[rax]
        mov rax, qword[rbp - 56]
        shl rax, 6
        mov rdx, qword[rbp - 112]
        mov dword[rdx + rax], ecx
objtool_LBB18_982:
        inc r15
        jmp objtool_LBB18_967
objtool_LBB18_983:
        mov eax, dword[shndx]
        cmp r15, rax
        je objtool_LBB18_986
        mov rcx, qword[new_index]
        cmp dword[rcx + 4*rax], 0
        je objtool_LBB18_986
        mov rdi, qword[r14 + 8*r15]
        mov rsi, qword[r14 + 8*rax]
        call same
        test eax, eax
        jne objtool_LBB18_396
objtool_LBB18_986:
        mov rbx, qword[result_bytes]
        mov rax, qword[new_sections]
        mov qword[rbp - 112], rax
        lea r12, [rax + 64]
        xor r13d, r13d
objtool_LBB18_987:
        inc r13
        cmp r13, qword[rbp - 56]
        jae objtool_LBB18_981
        mov rdi, qword[r14 + 8*r15]
        mov rax, qword[rbp - 48]
        mov rax, qword[rax]
        add rax, rbx
        mov esi, dword[r12]
        add r12, 64
        add rsi, rax
        call same
        test eax, eax
        je objtool_LBB18_987
        jmp objtool_LBB18_396
objtool_LBB18_989:
        mov eax, dword[used]
        mov rcx, qword[rbp - 48]
        sub rax, qword[rcx]
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 96]
        mov qword[rcx + rdx + 32], rax
        push 1
        pop rax
        mov qword[rbp - 48], rax
objtool_LBB18_990:
        mov eax, dword[rbp - 72]
        cmp qword[rbp - 48], rax
        jae objtool_LBB18_1050
        mov rax, qword[new_index]
        mov rcx, qword[rbp - 48]
        mov ebx, dword[rax + 4*rcx]
        test rbx, rbx
        je objtool_LBB18_1002
        mov eax, dword[strtab]
        cmp qword[rbp - 48], rax
        je objtool_LBB18_1002
        mov eax, dword[shstrings]
        cmp qword[rbp - 48], rax
        je objtool_LBB18_1002
        mov r15, qword[new_sections]
        shl rbx, 6
        mov eax, dword[r15 + rbx + 4]
        cmp eax, 8
        je objtool_LBB18_997
        mov edi, 0
        cmp eax, 1879002115
        je objtool_LBB18_998
        mov rdi, qword[r15 + rbx + 32]
        jmp objtool_LBB18_998
objtool_LBB18_997:
        xor edi, edi
objtool_LBB18_998:
        mov rsi, qword[r15 + rbx + 48]
        call reserve
        test eax, eax
        js objtool_LBB18_396
        mov r14d, eax
        mov eax, eax
        mov qword[r15 + rbx + 24], rax
        add rax, qword[result_bytes]
        mov qword[rbp - 56], rax
        mov eax, dword[symtab]
        cmp qword[rbp - 48], rax
        jne objtool_LBB18_1003
        mov rsi, qword[new_symbols]
objtool_LBB18_1001:
        mov rdx, qword[r15 + rbx + 32]
        mov rdi, qword[rbp - 56]
        call memcpy
objtool_LBB18_1002:
        inc qword[rbp - 48]
        mov eax, dword[sec_count]
        mov dword[rbp - 72], eax
        jmp objtool_LBB18_990
objtool_LBB18_1003:
        mov ecx, dword[shndx]
        cmp qword[rbp - 48], rcx
        jne objtool_LBB18_1007
        mov rcx, qword[r15 + rbx + 32]
        xor edx, edx
objtool_LBB18_1005:
        cmp rcx, rdx
        je objtool_LBB18_1013
        mov rsi, qword[rbp - 56]
        mov byte[rsi + rdx], 0
        inc rdx
        jmp objtool_LBB18_1005
objtool_LBB18_1007:
        lea rax, [r15 + rbx]
        add rax, 4
        mov eax, dword[rax]
        cmp eax, 1879002115
        je objtool_LBB18_1030
        cmp eax, 17
        je objtool_LBB18_1024
        cmp eax, 4
        jne objtool_LBB18_1037
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov r14, qword[rax + 8*rcx]
        add rbx, r15
        add rbx, 32
        xor r15d, r15d
        mov r13, qword[sym_index]
        xor eax, eax
objtool_LBB18_1011:
        mov r12d, eax
        mov rax, qword[rbx]
        xor edx, edx
        push 24
        pop rcx
        div rcx
        cmp rax, r12
        jbe objtool_LBB18_1002
        imul rax, r12, 24
        movups xmm0, dqword[r14 + rax]
        movaps dqword[rbp - 528], xmm0
        mov rax, qword[r14 + rax + 16]
        mov qword[rbp - 512], rax
        mov rax, qword[rbp - 520]
        shr rax, 32
        mov eax, dword[r13 + 4*rax]
        mov dword[rbp - 516], eax
        mov edi, r15d
        add rdi, qword[rbp - 56]
        lea rsi, [rbp - 528]
        push 24
        pop rdx
        call memcpy
        lea eax, [r12 + 1]
        add r15d, 24
        jmp objtool_LBB18_1011
objtool_LBB18_1013:
        mov rcx, qword[payload]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 72], rax
        mov ebx, dword[symcount]
        mov r14, qword[sym_index]
        mov r12, qword[new_symbols]
        mov rax, qword[new_index]
        mov qword[rbp - 64], rax
        push 1
        pop r15
objtool_LBB18_1014:
        cmp r15, rbx
        jae objtool_LBB18_1019
        mov r13d, dword[r14 + 4*r15]
        test r13, r13
        je objtool_LBB18_1018
        imul rax, r13, 24
        cmp word[r12 + rax + 6], -1
        jne objtool_LBB18_1018
        shl r13d, 2
        mov rdi, qword[rbp - 72]
        mov esi, r15d
        call symbol_section
        mov eax, eax
        mov rcx, qword[rbp - 64]
        mov eax, dword[rcx + 4*rax]
        mov rcx, qword[rbp - 56]
        mov dword[rcx + r13], eax
objtool_LBB18_1018:
        inc r15
        jmp objtool_LBB18_1014
objtool_LBB18_1019:
        mov eax, dword[add_count]
        imul rax, rax, 48
        xor ecx, ecx
objtool_LBB18_1020:
        cmp rax, rcx
        je objtool_LBB18_1002
        lea rdx, [additions]
        mov edx, dword[rcx + rdx + 36]
        cmp edx, 65280
        jb objtool_LBB18_1023
        lea rsi, [additions]
        mov esi, dword[rcx + rsi + 44]
        shl esi, 2
        mov rdi, qword[rbp - 56]
        mov dword[rdi + rsi], edx
objtool_LBB18_1023:
        add rcx, 48
        jmp objtool_LBB18_1020
objtool_LBB18_1024:
        mov rax, qword[sym_index]
        mov ecx, dword[r15 + rbx + 44]
        mov eax, dword[rax + 4*rcx]
        mov dword[r15 + rbx + 44], eax
        test eax, eax
        je objtool_LBB18_396
        mov r14, qword[payload]
        mov r12, qword[rbp - 48]
        mov rsi, qword[r14 + 8*r12]
        mov rdi, qword[rbp - 56]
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
objtool_LBB18_1026:
        mov esi, esi
        mov edi, edx
        cmp qword[rax], rsi
        jbe objtool_LBB18_1042
        mov r8, qword[rbp - 48]
        mov r8, qword[r14 + 8*r8]
        mov r8d, dword[r8 + rsi]
        mov r8d, dword[rcx + 4*r8]
        test r8d, r8d
        je objtool_LBB18_1029
        mov r9, qword[rbp - 56]
        mov dword[r9 + rdi], r8d
        add edx, 4
objtool_LBB18_1029:
        add esi, 4
        jmp objtool_LBB18_1026
objtool_LBB18_1030:
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 528], rax
        add rbx, r15
        add rbx, 32
        mov r13, qword[rbx]
        add r13, rax
objtool_LBB18_1031:
        cmp rax, r13
        jae objtool_LBB18_1049
        mov r15, qword[sym_index]
        lea rdi, [rbp - 528]
        mov rsi, r13
        call addrsig_next
        mov eax, eax
        mov r15d, dword[r15 + 4*rax]
objtool_LBB18_1033:
        test r15d, r15d
        je objtool_LBB18_1036
        push 1
        pop rdi
        mov rsi, rdi
        call reserve
        test eax, eax
        js objtool_LBB18_396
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
        jmp objtool_LBB18_1033
objtool_LBB18_1036:
        mov rax, qword[rbp - 528]
        jmp objtool_LBB18_1031
objtool_LBB18_1037:
        cmp dword[reverse_group], 0
        jne objtool_LBB18_1043
        cmp dword[stride], 0
        jne objtool_LBB18_1043
        test byte[padding], 1
        jne objtool_LBB18_1043
objtool_LBB18_1040:
        cmp eax, 8
        je objtool_LBB18_1002
        mov rax, qword[payload]
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rax + 8*rcx]
        jmp objtool_LBB18_1001
objtool_LBB18_1042:
        cmp qword[r15 + rbx + 32], rdi
        je objtool_LBB18_1002
        jmp objtool_LBB18_396
objtool_LBB18_1043:
        cmp eax, 1
        jne objtool_LBB18_1040
        mov ecx, dword[original_count]
        cmp qword[rbp - 48], rcx
        jae objtool_LBB18_1040
        mov rax, qword[payload]
        mov r14, qword[rbp - 48]
        mov rsi, qword[rax + 8*r14]
        mov rax, qword[sections]
        shl r14, 6
        mov edx, dword[rax + r14 + 32]
        mov rdi, qword[rbp - 56]
        call copy_bytes
        mov rax, qword[sections]
        mov edi, dword[rax + r14 + 32]
        call byte_size
        mov eax, eax
        mov rcx, qword[r15 + rbx + 32]
        cmp rcx, rax
        jbe objtool_LBB18_1002
        mov dl, byte[gap_byte]
objtool_LBB18_1047:
        cmp rcx, rax
        je objtool_LBB18_1002
        mov rsi, qword[rbp - 56]
        mov byte[rsi + rax], dl
        inc rax
        jmp objtool_LBB18_1047
objtool_LBB18_1049:
        mov eax, dword[used]
        sub eax, r14d
        mov qword[rbx], rax
        jmp objtool_LBB18_1002
objtool_LBB18_1050:
        mov r14, qword[rbp - 128]
        shl r14d, 6
        push 8
        pop rsi
        mov rdi, r14
        call reserve
        test eax, eax
        js objtool_LBB18_396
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
        jne objtool_LBB18_1053
        mov dword[r12 + 40], eax
objtool_LBB18_1053:
        xor eax, eax
        mov rcx, qword[rbp - 128]
        cmp ecx, 65280
        cmovb eax, ecx
        mov word[hdr+60], ax
        test ax, ax
        jne objtool_LBB18_1055
        mov eax, dword[rbp - 128]
        mov qword[r12 + 32], rax
objtool_LBB18_1055:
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
        jmp objtool_LBB18_303
objtool_LBB18_1056:
        mov rax, qword[rbp - 168]
        imul eax, dword[rbp - 48]
        mov qword[rbp - 80], rax
        lea edi, [rax + 4]
        push 4
        pop rsi
        call reserve
        test eax, eax
        js objtool_LBB18_620
        mov r15d, eax
        mov rsi, qword[result_bytes]
        mov rcx, qword[rbp - 72]
        mov ebx, eax
        mov byte[rsi + rcx], bl
        mov byte[rsi + rcx + 1], bh
        shr eax, 16
        mov byte[rsi + rcx + 2], al
        mov eax, r15d
        shr eax, 24
        mov byte[rsi + rcx + 3], al
        mov rdx, qword[rbp - 168]
        mov byte[rsi + rcx + 4], dl
        mov byte[rsi + rcx + 5], dh
        mov eax, edx
        shr eax, 16
        mov byte[rsi + rcx + 6], al
        mov eax, edx
        shr eax, 24
        mov r12, rsi
        mov byte[rsi + rcx + 7], al
        mov rax, qword[rbp - 80]
        add eax, r15d
        mov qword[rbp - 80], rax
        push 1
        pop r13
        mov ebx, dword[original_count]
objtool_LBB18_1058:
        mov eax, ebx
        cmp r13, rax
        jae objtool_LBB18_1070
        mov rax, qword[coff_index]
        mov eax, dword[rax + 4*r13]
        test eax, eax
        je objtool_LBB18_1069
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
        mov rcx, qword[rbp - 80]
        push 1
        pop r8
        call coff_put_name
        test eax, eax
        je objtool_LBB18_620
        mov ebx, dword[original_count]
        mov rdi, qword[result_bytes]
        mov esi, dword[used]
        mov ecx, dword[coff_header]
        add ecx, dword[rbp - 136]
        mov r12, rdi
        mov rdx, r14
        lea r8, [rbp - 528]
        lea r9, [rbp - 240]
        call relocation_table
        test eax, eax
        je objtool_LBB18_620
        mov edx, dword[rbp - 240]
        mov eax, dword[rbp - 528]
        mov rcx, r12
        add rax, r12
        mov rcx, qword[sym_index]
        imul rdx, rdx, 10
        xor esi, esi
objtool_LBB18_1063:
        cmp rdx, rsi
        je objtool_LBB18_1069
        mov edi, esi
        and edi, -2
        movzx r8d, word[rax + rdi + 8]
        test r8d, r8d
        je objtool_LBB18_1068
        cmp r8d, 15
        je objtool_LBB18_1068
        mov r8d, dword[rax + rdi + 4]
        mov r8d, dword[rcx + 4*r8]
        cmp r8d, dword[rbp - 168]
        jae objtool_LBB18_620
        mov dword[rax + rdi + 4], r8d
objtool_LBB18_1068:
        add rsi, 10
        jmp objtool_LBB18_1063
objtool_LBB18_1069:
        inc r13
        jmp objtool_LBB18_1058
objtool_LBB18_1070:
        mov eax, r15d
        mov qword[rbp - 160], rax
        xor ebx, ebx
objtool_LBB18_1071:
        cmp ebx, dword[rbp - 56]
        jae objtool_LBB18_1104
        mov r14d, ebx
        mov rax, qword[rbp - 48]
        imul r14d, eax
        add r14, qword[rbp - 152]
        cmp rax, 20
        jne objtool_LBB18_1074
        mov eax, dword[r14 + 12]
        jmp objtool_LBB18_1075
objtool_LBB18_1074:
        movzx eax, word[r14 + 12]
objtool_LBB18_1075:
        mov dword[rbp - 88], eax
        mov rax, qword[rbp - 64]
        movzx eax, byte[r14 + rax]
        mov qword[rbp - 72], rax
        mov rax, qword[sym_index]
        mov ecx, ebx
        mov r13d, dword[rax + 4*rcx]
        cmp r13d, dword[rbp - 168]
        jae objtool_LBB18_1101
        mov rax, qword[rbp - 112]
        mov r12b, byte[r14 + rax]
        mov rax, qword[result_bytes]
        add rax, qword[rbp - 160]
        mov rcx, qword[rbp - 48]
        imul r13d, ecx
        add r13, rax
        mov r15, qword[rbp - 72]
        lea edx, [r15 + 1]
        imul edx, ecx
        mov rdi, r13
        mov rsi, r14
        call memcpy
        mov rdi, r14
        mov rsi, qword[rbp - 96]
        mov rdx, qword[rbp - 120]
        lea rcx, [rbp - 528]
        call coff_symbol
        mov r14, rax
        mov rdi, rax
        call output_name
        mov qword[rbp - 136], rax
        test r15d, r15d
        setne al
        mov r15d, r12d
        cmp r12b, 3
        sete cl
        and cl, al
        mov r12d, dword[rbp - 88]
        mov byte[rbp - 128], cl
        cmp cl, 1
        jne objtool_LBB18_1079
        cmp qword[symbol_prefix], 0
        jne objtool_LBB18_1079
        push 6
        pop rdi
        mov rsi, r14
        call find_rule
        test rax, rax
        je objtool_LBB18_1102
objtool_LBB18_1079:
        xor esi, esi
objtool_LBB18_1080:
        cmp qword[rbp - 136], 0
        je objtool_LBB18_620
        mov rdi, r13
        mov rdx, qword[rbp - 136]
        mov rcx, qword[rbp - 80]
        xor r8d, r8d
        call coff_put_name
        test eax, eax
        je objtool_LBB18_620
        cmp byte[rbp - 72], 0
        je objtool_LBB18_1086
        cmp r15b, 105
        jne objtool_LBB18_1086
        mov rax, qword[sym_index]
        mov rcx, qword[rbp - 48]
        mov ecx, dword[r13 + rcx]
        mov eax, dword[rax + 4*rcx]
        cmp eax, dword[rbp - 168]
        jae objtool_LBB18_620
        mov rcx, qword[rbp - 48]
        mov dword[r13 + rcx], eax
objtool_LBB18_1086:
        cmp dword[rbp - 88], 0
        je objtool_LBB18_1101
        mov ecx, dword[original_count]
        cmp dword[rbp - 88], ecx
        jae objtool_LBB18_1101
        mov rax, qword[coff_index]
        mov edx, dword[rax + 4*r12]
        cmp dword[rbp - 48], 20
        jne objtool_LBB18_1090
        mov esi, edx
        shr esi, 16
        mov byte[r13 + 14], sil
        mov esi, edx
        shr esi, 24
        mov byte[r13 + 15], sil
objtool_LBB18_1090:
        mov word[r13 + 12], dx
        cmp byte[rbp - 128], 0
        je objtool_LBB18_1101
        mov edx, dword[coff_header]
        add rdx, qword[result_bytes]
        imul esi, dword[rax + 4*r12], 40
        add esi, -40
        movzx edx, word[rsi + rdx + 32]
        mov rsi, qword[rbp - 48]
        mov word[r13 + rsi + 4], dx
        movzx edx, word[r13 + rsi + 12]
        cmp rsi, 20
        jne objtool_LBB18_1093
        mov rsi, qword[rbp - 48]
        movzx esi, word[r13 + rsi + 16]
        shl esi, 16
        or edx, esi
objtool_LBB18_1093:
        mov rsi, qword[rbp - 48]
        mov sil, byte[r13 + rsi + 14]
        cmp sil, 5
        je objtool_LBB18_1095
        cmp edx, dword[rbp - 88]
        jne objtool_LBB18_1101
objtool_LBB18_1095:
        test edx, edx
        je objtool_LBB18_620
        cmp edx, ecx
        jae objtool_LBB18_620
        cmp edx, dword[rbp - 88]
        sete dil
        cmp sil, 5
        sete sil
        mov ecx, edx
        mov edx, dword[rax + 4*rcx]
        test edx, edx
        je objtool_LBB18_620
        and sil, dil
        jne objtool_LBB18_620
        mov rsi, qword[rbp - 48]
        mov word[r13 + rsi + 12], dx
        cmp rsi, 20
        jne objtool_LBB18_1101
        movzx eax, word[rax + 4*rcx + 2]
        mov rcx, qword[rbp - 48]
        mov word[r13 + rcx + 16], ax
objtool_LBB18_1101:
        mov rax, qword[rbp - 72]
        add ebx, eax
        inc ebx
        jmp objtool_LBB18_1071
objtool_LBB18_1102:
        mov rax, qword[coff_original]
        mov rsi, qword[rax + 8*r12]
        mov rdi, r14
        call same
        test eax, eax
        je objtool_LBB18_1079
        mov rax, qword[names]
        mov rax, qword[rax + 8*r12]
        mov qword[rbp - 136], rax
        mov edi, dword[rbp - 88]
        call prefix_for
        mov rsi, rax
        jmp objtool_LBB18_1080
objtool_LBB18_1104:
        mov rax, qword[result_bytes]
        mov rsi, qword[rbp - 80]
        mov ecx, esi
        mov edx, dword[used]
        sub edx, esi
        mov dword[rax + rcx], edx
        jmp objtool_LBB18_303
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
        lea rsi, [objtool_L_str_132]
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
        lea rsi, [objtool_L_str_147]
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
        lea rsi, [objtool_L_str_157]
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
ihex_digit:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 48]
        cmp eax, 10
        jb objtool_LBB39_2
        or edi, 32
        lea eax, [rdi - 97]
        add edi, -87
        cmp eax, 6
        push -1
        pop rax
        cmovb eax, edi
objtool_LBB39_2:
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
        jne objtool_LBB40_2
        test eax, eax
        je objtool_LBB40_3
objtool_LBB40_2:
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
objtool_LBB40_3:
        imul edi, ebx, 161
        call section_workspace
        test eax, eax
        je objtool_LBB40_4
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
objtool_LBB40_6:
        cmp rdi, 64
        je objtool_LBB40_8
        mov byte[rsi + rdi], 0
        inc rdi
        jmp objtool_LBB40_6
objtool_LBB40_8:
        lea rcx, [rcx + 8*rcx]
        xor esi, esi
objtool_LBB40_9:
        cmp rcx, rsi
        je objtool_LBB40_11
        mov byte[rdx + rsi], 0
        inc rsi
        jmp objtool_LBB40_9
objtool_LBB40_11:
        and qword[rax], 0
        push 1
        pop rax
        jmp objtool_LBB40_12
objtool_LBB40_4:
        xor eax, eax
objtool_LBB40_12:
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
        jb objtool_LBB41_5
        xor ebx, ebx
        cmp edi, 169449922
        ja objtool_LBB41_6
        mov rax, qword[section_workspace.large]
        test rax, rax
        jne objtool_LBB41_4
        mov edi, 169449922
        call workspace
        mov qword[section_workspace.large], rax
        test rax, rax
        je objtool_LBB41_6
objtool_LBB41_4:
        mov qword[sections], rax
objtool_LBB41_5:
        mov ebx, r14d
objtool_LBB41_6:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
strings:
        xor eax, eax
        cmp dword[sec_count], edi
        jbe objtool_LBB42_6
        push rbp
        mov rbp, rsp
        mov rdx, qword[sections]
        mov ecx, edi
        mov rsi, rcx
        shl rsi, 6
        cmp dword[rdx + rsi + 4], 3
        jne objtool_LBB42_5
        mov rdx, qword[rdx + rsi + 32]
        test rdx, rdx
        je objtool_LBB42_5
        mov rsi, qword[payload]
        mov rcx, qword[rsi + 8*rcx]
        cmp byte[rcx], 0
        jne objtool_LBB42_5
        xor eax, eax
        cmp byte[rcx + rdx - 1], 0
        sete al
objtool_LBB42_5:
        pop rbp
objtool_LBB42_6:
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
        jae objtool_LBB43_2
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB43_2:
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
objtool_LBB44_1:
        cmp ecx, 21
        ja objtool_LBB44_2
        mov rdx, qword[rdi]
        cmp rdx, rsi
        jae objtool_LBB44_2
        lea r8, [rdx + 1]
        mov qword[rdi], r8
        movzx edx, byte[rdx]
        mov r8d, edx
        and r8d, 127
        shl r8d, cl
        or eax, r8d
        add ecx, 7
        test dl, dl
        js objtool_LBB44_1
        jmp objtool_LBB44_5
objtool_LBB44_2:
        xor eax, eax
objtool_LBB44_5:
        pop rbp
        ret
reloc_width:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 19]
        cmp eax, 5
        jb objtool_LBB45_21
        lea eax, [rdi - 27]
        cmp eax, 5
        jb objtool_LBB45_20
        lea eax, [rdi - 2]
        cmp eax, 3
        jb objtool_LBB45_21
        lea eax, [rdi - 6]
        cmp eax, 3
        jb objtool_LBB45_20
        lea eax, [rdi - 9]
        cmp eax, 3
        jb objtool_LBB45_21
        lea eax, [rdi - 16]
        cmp eax, 3
        jb objtool_LBB45_20
        lea eax, [rdi - 41]
        cmp eax, 3
        jb objtool_LBB45_21
        lea eax, [rdi - 12]
        cmp eax, 2
        jb objtool_LBB45_25
        lea eax, [rdi - 14]
        cmp eax, 2
        jb objtool_LBB45_24
        lea eax, [rdi - 24]
        cmp eax, 2
        jb objtool_LBB45_20
        lea eax, [rdi - 37]
        cmp eax, 2
        jb objtool_LBB45_20
        xor eax, eax
        test edi, edi
        je objtool_LBB45_23
        cmp edi, 1
        je objtool_LBB45_20
        cmp edi, 26
        je objtool_LBB45_21
        cmp edi, 32
        je objtool_LBB45_21
        cmp edi, 33
        je objtool_LBB45_20
        cmp edi, 34
        je objtool_LBB45_21
        cmp edi, 35
        je objtool_LBB45_23
        cmp edi, 36
        jne objtool_LBB45_26
        push 16
        jmp objtool_LBB45_22
objtool_LBB45_20:
        push 8
        jmp objtool_LBB45_22
objtool_LBB45_21:
        push 4
objtool_LBB45_22:
        pop rax
objtool_LBB45_23:
        pop rbp
        ret
objtool_LBB45_24:
        push 1
        jmp objtool_LBB45_22
objtool_LBB45_25:
        push 2
        jmp objtool_LBB45_22
objtool_LBB45_26:
        mov eax, 67108865
        jmp objtool_LBB45_23
symbol_section:
        mov eax, esi
        imul rax, rax, 24
        movzx eax, word[rdi + rax + 6]
        cmp ax, -1
        je objtool_LBB46_1
        xor ecx, ecx
        cmp ax, -256
        cmovae eax, ecx
        movzx eax, ax
        ret
objtool_LBB46_1:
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
        jne objtool_LBB47_11
        cmp byte[only], 1
        jne objtool_LBB47_3
        xor r14d, r14d
        xor edi, edi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB47_11
objtool_LBB47_3:
        lea rsi, [objtool_L_str_192]
        mov rdi, rbx
        call starts
        mov r14b, 1
        test eax, eax
        jne objtool_LBB47_8
        lea rsi, [objtool_L_str_193]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB47_8
        lea rsi, [objtool_L_str_194]
        mov rdi, rbx
        call starts
        test eax, eax
        jne objtool_LBB47_8
        lea rsi, [objtool_L_str_204]
        mov rdi, rbx
        call same
        test eax, eax
        jne objtool_LBB47_8
        lea rsi, [objtool_L_str_205]
        mov rdi, rbx
        call same
        test eax, eax
        setne r14b
objtool_LBB47_8:
        mov r15d, dword[dwo]
        test r15d, r15d
        je objtool_LBB47_10
        lea rsi, [objtool_L_str_206]
        mov rdi, rbx
        call ends
        test eax, eax
        sete cl
        xor r14b, 1
        or r14b, cl
        cmp r15d, 2
        movzx r14d, r14b
        cmove r14d, eax
        jmp objtool_LBB47_11
objtool_LBB47_10:
        and r14b, byte[debug]
        xor r14b, 1
        movzx r14d, r14b
objtool_LBB47_11:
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
        je objtool_LBB48_8
        cmp qword[rcx + rdx + 32], 0
        je objtool_LBB48_8
        cmp byte[only], 0
        jne objtool_LBB48_4
        test byte[rcx + rdx + 8], 2
        je objtool_LBB48_8
objtool_LBB48_4:
        cmp dword[shstrings], edi
        je objtool_LBB48_8
        cmp dword[symtab], edi
        je objtool_LBB48_8
        cmp dword[strtab], edi
        je objtool_LBB48_8
        cmp dword[shndx], edi
        je objtool_LBB48_8
        mov rcx, qword[names]
        mov rdi, qword[rcx + 8*rax]
        pop rbp
        jmp selected
objtool_LBB48_8:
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
objtool_LBB49_1:
        dec r13d
        test r13d, r13d
        jle objtool_LBB49_10
        mov rdi, qword[r12 - 42]
        add r12, -24
        mov rsi, r15
        call pattern_match
        test eax, eax
        je objtool_LBB49_1
        mov byte[r12], 1
        mov rcx, qword[r12 - 10]
        movzx edx, byte[r12 - 2]
        cmp edx, 61
        je objtool_LBB49_4
        mov rax, qword[r14 + 16]
        cmp edx, 43
        jne objtool_LBB49_7
        add rax, rcx
        jae objtool_LBB49_8
        jmp objtool_LBB49_9
objtool_LBB49_4:
        mov rax, rcx
        jmp objtool_LBB49_8
objtool_LBB49_7:
        sub rax, rcx
        jb objtool_LBB49_9
objtool_LBB49_8:
        mov qword[r14 + 16], rax
        add rax, qword[r14 + 32]
        jae objtool_LBB49_10
objtool_LBB49_9:
        lea rax, [objtool_L_str_207]
        mov qword[address_error], rax
        xor ebx, ebx
objtool_LBB49_10:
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
        je objtool_LBB50_3
        mov eax, edi
        xor edx, edx
        div ecx
        test edx, edx
        je objtool_LBB50_3
        lea rax, [objtool_L_str_208]
        mov qword[transform_error], rax
        mov edi, 67108865
        jmp objtool_LBB50_5
objtool_LBB50_3:
        mov ecx, dword[stride]
        test ecx, ecx
        je objtool_LBB50_5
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
objtool_LBB50_5:
        mov eax, edi
        pop rbp
        ret
ihex_sift:
        push rbp
        mov rbp, rsp
        push rbx
        mov eax, esi
        mov eax, dword[rdi + 4*rax]
        mov rcx, qword[sections]
        mov r8, rax
        shl r8, 6
        add r8, rcx
        add r8, 16
objtool_LBB51_1:
        lea r10d, [2*rsi + 1]
        mov r9d, esi
        cmp r10d, edx
        jae objtool_LBB51_7
        add esi, esi
        add esi, 2
        cmp esi, edx
        jae objtool_LBB51_4
        mov r11d, r10d
        mov r11d, dword[rdi + 4*r11]
        shl r11, 6
        mov r11, qword[rcx + r11 + 16]
        mov ebx, esi
        mov ebx, dword[rdi + 4*rbx]
        shl rbx, 6
        cmp r11, qword[rcx + rbx + 16]
        jb objtool_LBB51_5
objtool_LBB51_4:
        mov esi, r10d
objtool_LBB51_5:
        mov r11, qword[r8]
        mov r10d, esi
        mov r10d, dword[rdi + 4*r10]
        mov rbx, r10
        shl rbx, 6
        cmp r11, qword[rcx + rbx + 16]
        jae objtool_LBB51_7
        mov dword[rdi + 4*r9], r10d
        jmp objtool_LBB51_1
objtool_LBB51_7:
        mov dword[rdi + 4*r9], eax
        pop rbx
        pop rbp
        ret
ihex_range:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor r12d, r12d
        mov rax, rdi
        shr rax, 32
        jne objtool_LBB52_20
        mov rbx, rdx
        mov r15, rdi
        mov rax, 4294967296
        sub rax, rdi
        cmp rax, rdx
        jb objtool_LBB52_20
        mov eax, 67108864
        sub eax, dword[used]
        shr eax, 1
        cmp rax, rbx
        jb objtool_LBB52_20
        mov r14, rsi
        test rsi, rsi
        je objtool_LBB52_4
objtool_LBB52_7:
        test rbx, rbx
        je objtool_LBB52_8
        mov r12, r15
        shr r12, 16
        mov eax, dword[hex_window]
        cmp eax, r12d
        je objtool_LBB52_17
        and word[rbp - 42], 0
        cmp r12d, 15
        ja objtool_LBB52_12
        mov eax, r12d
        shl al, 4
        mov byte[rbp - 42], al
        push 2
        pop rcx
        mov edi, ecx
        xor esi, esi
        lea rdx, [rbp - 42]
        jmp objtool_LBB52_15
objtool_LBB52_12:
        dec eax
        cmp eax, 14
        ja objtool_LBB52_14
        push 2
        pop rcx
        mov edi, ecx
        xor esi, esi
        lea rdx, [rbp - 42]
        call ihex_record
        test eax, eax
        je objtool_LBB52_19
objtool_LBB52_14:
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
objtool_LBB52_15:
        call ihex_record
        test eax, eax
        je objtool_LBB52_19
        mov dword[hex_window], r12d
objtool_LBB52_17:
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
        lea rax, [rbp - 64]
        cmove rdx, rax
        xor r12d, r12d
        xor edi, edi
        mov ecx, r13d
        call ihex_record
        test eax, eax
        je objtool_LBB52_20
        mov eax, r13d
        add r15, rax
        sub rbx, rax
        add rax, r14
        test r14, r14
        cmovne r14, rax
        jmp objtool_LBB52_7
objtool_LBB52_8:
        push 1
        pop r12
        jmp objtool_LBB52_20
objtool_LBB52_4:
        mov al, byte[gap_byte]
        xor ecx, ecx
objtool_LBB52_5:
        cmp rcx, 16
        je objtool_LBB52_7
        mov byte[rbp + rcx - 64], al
        inc rcx
        jmp objtool_LBB52_5
objtool_LBB52_19:
        xor r12d, r12d
objtool_LBB52_20:
        mov eax, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        je objtool_LBB53_1
        mov r10d, dword[lane]
        mov r11d, dword[lane_width]
        mov ebx, dword[reverse_group]
objtool_LBB53_9:
        mov r14d, ecx
        sub r14d, r10d
        jbe objtool_LBB53_16
        cmp r11d, r14d
        cmovb r14d, r11d
        add r14d, r10d
        mov r8d, r10d
objtool_LBB53_11:
        cmp r8d, r14d
        jae objtool_LBB53_12
        mov edx, r8d
        test ebx, ebx
        je objtool_LBB53_15
        mov eax, r8d
        xor edx, edx
        div ebx
        lea eax, [rbx + r8]
        sub eax, edx
        not edx
        add edx, eax
objtool_LBB53_15:
        mov eax, edx
        mov al, byte[rsi + rax]
        mov byte[rdi], al
        inc rdi
        inc r8d
        jmp objtool_LBB53_11
objtool_LBB53_12:
        add r10d, r9d
        jmp objtool_LBB53_9
objtool_LBB53_1:
        mov eax, dword[reverse_group]
        test rax, rax
        je objtool_LBB53_17
        xor edx, edx
        push -1
        pop r8
objtool_LBB53_3:
        cmp edx, ecx
        jae objtool_LBB53_16
        mov r10, rax
        mov r9, rax
objtool_LBB53_5:
        sub r9, 1
        jb objtool_LBB53_6
        add r10d, r8d
        mov r10b, byte[rsi + r10]
        mov byte[rdi], r10b
        inc rdi
        mov r10, r9
        jmp objtool_LBB53_5
objtool_LBB53_6:
        add edx, eax
        add r8, rax
        jmp objtool_LBB53_3
objtool_LBB53_16:
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB53_17:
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
        js objtool_LBB54_1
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
objtool_LBB54_3:
        cmp rdx, rsi
        je objtool_LBB54_4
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
        jmp objtool_LBB54_3
objtool_LBB54_4:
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
        jmp objtool_LBB54_5
objtool_LBB54_1:
        xor eax, eax
objtool_LBB54_5:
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
        ja objtool_LBB55_7
        cmp rsi, 1
        adc rsi, 0
        mov ecx, dword[used]
        mov edx, 4294967295
        add rdx, rsi
        add rdx, rcx
        neg rsi
        and rsi, rdx
        cmp esi, 67108864
        ja objtool_LBB55_7
        mov edx, 67108864
        sub edx, esi
        cmp rdx, rdi
        jb objtool_LBB55_7
        push rbp
        mov rbp, rsp
        mov edx, ecx
        add rcx, qword[result_bytes]
        mov eax, esi
        sub eax, edx
        xor edx, edx
objtool_LBB55_4:
        cmp rax, rdx
        je objtool_LBB55_6
        mov byte[rcx + rdx], 0
        inc rdx
        jmp objtool_LBB55_4
objtool_LBB55_6:
        mov eax, esi
        add eax, edi
        mov dword[used], eax
        mov eax, esi
        pop rbp
objtool_LBB55_7:
        ret
relocation_table:
        push rbp
        mov rbp, rsp
        push rbx
        mov r11d, dword[rdx + 24]
        movzx ebx, word[rdx + 32]
        test byte[rdx + 39], 1
        jne objtool_LBB56_1
        test ebx, ebx
        je objtool_LBB56_13
objtool_LBB56_9:
        xor r10d, r10d
        cmp r11d, ecx
        jb objtool_LBB56_15
        sub esi, r11d
        jb objtool_LBB56_15
        xor r10d, r10d
        push 10
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp ebx, eax
        jbe objtool_LBB56_14
        jmp objtool_LBB56_15
objtool_LBB56_1:
        mov eax, esi
        sub eax, r11d
        setb dl
        xor r10d, r10d
        cmp ebx, 65535
        jne objtool_LBB56_15
        cmp r11d, ecx
        jb objtool_LBB56_15
        test dl, dl
        jne objtool_LBB56_15
        cmp eax, 10
        jb objtool_LBB56_15
        mov ebx, dword[rdi + r11]
        cmp ebx, 65536
        jb objtool_LBB56_15
        cmp dword[rdi + r11 + 4], 0
        jne objtool_LBB56_15
        cmp word[rdi + r11 + 8], 0
        jne objtool_LBB56_15
        dec ebx
        add r11d, 10
        jmp objtool_LBB56_9
objtool_LBB56_13:
        xor ebx, ebx
objtool_LBB56_14:
        mov dword[r8], r11d
        mov dword[r9], ebx
        push 1
        pop r10
objtool_LBB56_15:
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
        je objtool_LBB57_1
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB57_8
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB57_5
        mov rbx, qword[rax + 16]
objtool_LBB57_5:
        cmp qword[symbol_prefix], 0
        je objtool_LBB57_8
        mov rdi, rbx
        call length
        inc eax
        mov edi, dword[prefix_len]
        mov ecx, 67108864
        sub ecx, edi
        cmp eax, ecx
        jbe objtool_LBB57_7
objtool_LBB57_1:
        xor ebx, ebx
objtool_LBB57_8:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
objtool_LBB57_7:
        mov r14, qword[name_buffer]
        add rdi, r14
        mov edx, eax
        mov rsi, rbx
        call memcpy
        mov rbx, r14
        jmp objtool_LBB57_8
reserve_name:
        push 1
        pop rax
        cmp byte[renaming], 1
        jne objtool_LBB58_14
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB58_13
        push 6
        pop rdi
        mov rsi, rbx
        call find_rule
        test rax, rax
        je objtool_LBB58_4
        mov byte[rax + 44], 1
        movzx ecx, byte[rax + 45]
objtool_LBB58_11:
        mov dword[name_conflict], ecx
        jmp objtool_LBB58_12
objtool_LBB58_4:
        mov eax, dword[rule_count]
        xor r14d, r14d
        test eax, eax
        cmovle eax, r14d
        imul r12, rax, 48
        lea r15, [rules]
objtool_LBB58_5:
        cmp r12, r14
        je objtool_LBB58_9
        cmp dword[r14 + r15], 6
        jne objtool_LBB58_8
        mov rdi, qword[r14 + r15 + 16]
        mov rsi, rbx
        call same
        test eax, eax
        jne objtool_LBB58_10
objtool_LBB58_8:
        add r14, 48
        jmp objtool_LBB58_5
objtool_LBB58_9:
        mov ecx, dword[name_conflict]
objtool_LBB58_12:
        xor eax, eax
        test ecx, ecx
        sete al
objtool_LBB58_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
objtool_LBB58_14:
        ret
objtool_LBB58_10:
        mov byte[r14 + r15 + 45], 1
        movzx ecx, byte[r14 + r15 + 44]
        jmp objtool_LBB58_11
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
        je objtool_LBB59_1
        mov rdi, r13
        call length
        mov r15d, eax
        jmp objtool_LBB59_3
objtool_LBB59_1:
        xor r15d, r15d
objtool_LBB59_3:
        mov rdi, r14
        call length
        mov r12d, eax
        xor eax, eax
objtool_LBB59_4:
        cmp rax, 8
        je objtool_LBB59_6
        mov byte[rbx + rax], 0
        inc rax
        jmp objtool_LBB59_4
objtool_LBB59_6:
        lea eax, [r12 + r15]
        cmp eax, 8
        ja objtool_LBB59_13
        cmp dword[rbp - 44], 0
        je objtool_LBB59_9
        test r15d, r15d
        mov rax, r13
        cmove rax, r14
        cmp byte[rax], 47
        jne objtool_LBB59_9
objtool_LBB59_13:
        mov rdi, r13
        mov rsi, r14
        call add_prefixed
        test eax, eax
        js objtool_LBB59_14
        mov ecx, eax
        sub ecx, dword[rbp - 48]
        cmp dword[rbp - 44], 0
        je objtool_LBB59_22
        push 1
        pop r8
        push 10
        pop rdi
        mov eax, ecx
objtool_LBB59_17:
        cmp eax, 9
        jbe objtool_LBB59_18
        inc r8d
        xor edx, edx
        div edi
        jmp objtool_LBB59_17
objtool_LBB59_9:
        test r15d, r15d
        je objtool_LBB59_10
        mov r15d, r15d
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r15
        call memcpy
        jmp objtool_LBB59_12
objtool_LBB59_18:
        xor esi, esi
        cmp r8d, 8
        jae objtool_LBB59_24
        mov byte[rbx], 47
        mov r8d, r8d
        push 1
        pop rsi
        mov r9, r8
objtool_LBB59_20:
        sub r9, 1
        jb objtool_LBB59_24
        mov eax, ecx
        xor edx, edx
        div edi
        or dl, 48
        mov byte[rbx + r8], dl
        mov r8, r9
        mov ecx, eax
        jmp objtool_LBB59_20
objtool_LBB59_14:
        xor esi, esi
        jmp objtool_LBB59_24
objtool_LBB59_22:
        mov dword[rbx + 4], ecx
        jmp objtool_LBB59_23
objtool_LBB59_10:
        xor r15d, r15d
objtool_LBB59_12:
        add rbx, r15
        mov edx, r12d
        mov rdi, rbx
        mov rsi, r14
        call memcpy
objtool_LBB59_23:
        push 1
        pop rsi
objtool_LBB59_24:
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
        jbe objtool_LBB60_9
        cmp dword[shstrings], edi
        je objtool_LBB60_9
        cmp dword[symtab], edi
        je objtool_LBB60_9
        cmp dword[strtab], edi
        je objtool_LBB60_9
        cmp dword[shndx], edi
        je objtool_LBB60_9
        push rbp
        mov rbp, rsp
        mov rax, qword[alloc_prefix]
        test rax, rax
        je objtool_LBB60_7
        mov rcx, qword[sections]
        mov edx, edi
        shl rdx, 6
        test byte[rcx + rdx + 8], 2
        jne objtool_LBB60_8
objtool_LBB60_7:
        mov rax, qword[section_prefix]
objtool_LBB60_8:
        pop rbp
objtool_LBB60_9:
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
        je objtool_LBB61_6
        mov rbx, rdi
        cmp byte[rdi], 0
        je objtool_LBB61_6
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
        js objtool_LBB61_5
        mov r12d, eax
        mov rdi, r15
        call add_string
        test eax, eax
        js objtool_LBB61_5
        mov edi, r12d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov r13d, r12d
objtool_LBB61_5:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
objtool_LBB61_6:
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
        js objtool_LBB62_2
        mov edi, r15d
        add rdi, qword[result_bytes]
        mov rsi, rbx
        mov rdx, r14
        call memcpy
objtool_LBB62_2:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
symbol_name:
        cmp dword[input_format], 1
        jne objtool_LBB63_3
        mov eax, esi
        lea rcx, [resource_name]
        mov rax, qword[rcx + 8*rax]
        ret
objtool_LBB63_3:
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
        db 111,98,106,99,111,112,121,32,91,45,73,32,98,105,110,97,114,121,93,32,91,45,79,32,98,105,110,97,114,121,124,101,108,102,54,52,45,120,56,54,45,54,52,93,32,105,110,112,117,116,32,91,111,117,116,112,117,116,93,13,10,32,32,45,79,32,105,104,101,120,32,91,45,45,115,101,116,45,115,116,97,114,116,32,97,100,100,114,101,115,115,93,32,32,32,45,73,32,105,104,101,120,32,45,79,32,98,105,110,97,114,121,13,10,32,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,99,111,117,110,116,32,32,32,45,105,32,115,116,114,105,100,101,32,45,98,32,98,121,116,101,32,91,45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,32,119,105,100,116,104,93,13,10,32,32,45,45,103,97,112,45,102,105,108,108,32,98,121,116,101,32,32,32,45,45,112,97,100,45,116,111,32,101,110,100,45,97,100,100,114,101,115,115,13,10,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,97,100,100,114,101,115,115,32,110,97,109,101,123,61,124,43,124,45,125,118,97,108,117,101,32,32,32,45,45,110,111,45,99,104,97,110,103,101,45,119,97,114,110,105,110,103,115,13,10,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,32,40,69,76,70,54,52,41,32,32,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,32,40,98,105,110,97,114,121,41,13,10,32,32,45,106,32,115,101,99,116,105,111,110,32,32,32,45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,32,111,108,100,61,110,101,119,91,44,102,108,97,103,115,93,32,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,32,111,108,100,61,110,101,119,13,10,32,32,45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,32,102,105,108,101,32,32,32,45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,32,112,114,101,102,105,120,13,10,32,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,108,111,99,97,108,124,103,108,111,98,97,108,124,119,101,97,107,93,91,44,102,117,110,99,116,105,111,110,124,111,98,106,101,99,116,93,91,44,98,101,102,111,114,101,61,110,97,109,101,93,13,10,32,32,45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,32,32,32,45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,32,112,114,101,102,105,120,13,10,32,32,45,76,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,108,111,99,97,108,105,122,101,45,104,105,100,100,101,110,13,10,32,32,45,71,32,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,87,32,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,32,110,97,109,101,32,32,32,45,45,119,101,97,107,101,110,13,10,32,32,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,32,110,97,109,101,13,10,32,32,45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,115,121,109,98,111,108,115,124,45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,124,45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,124,45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,32,102,105,108,101,13,10,32,32,45,45,97,100,100,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,13,10,32,32,45,45,101,120,116,114,97,99,116,45,100,119,111,32,32,40,114,101,116,97,105,110,32,115,112,108,105,116,32,68,87,65,82,70,32,115,101,99,116,105,111,110,115,32,111,110,108,121,41,13,10,32,32,45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,32,102,105,108,101,13,10,32,32,45,45,100,117,109,112,45,115,101,99,116,105,111,110,32,110,97,109,101,61,102,105,108,101,32,32,32,45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,32,110,97,109,101,61,102,108,97,103,115,13,10,0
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
        db 45,45,115,101,116,45,115,116,97,114,116,0
objtool_L_str_45:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,97,100,100,114,101,115,115,0
objtool_L_str_46:
        db 45,45,97,100,106,117,115,116,45,115,101,99,116,105,111,110,45,118,109,97,0
objtool_L_str_47:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,0
objtool_L_str_48:
        db 45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,0
objtool_L_str_49:
        db 45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
objtool_L_str_50:
        db 45,45,98,121,116,101,0
objtool_L_str_51:
        db 45,45,105,110,116,101,114,108,101,97,118,101,45,119,105,100,116,104,0
objtool_L_str_52:
        db 45,45,105,110,116,101,114,108,101,97,118,101,0
objtool_L_str_53:
        db 52,0
objtool_L_str_54:
        db 45,45,114,101,110,97,109,101,45,115,101,99,116,105,111,110,0
objtool_L_str_55:
        db 45,45,115,101,116,45,115,101,99,116,105,111,110,45,102,108,97,103,115,0
objtool_L_str_56:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,0
objtool_L_str_57:
        db 45,45,114,101,100,101,102,105,110,101,45,115,121,109,115,0
objtool_L_str_58:
        db 45,45,115,116,114,105,112,45,115,121,109,98,111,108,115,0
objtool_L_str_59:
        db 45,45,107,101,101,112,45,115,121,109,98,111,108,115,0
objtool_L_str_60:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,115,0
objtool_L_str_61:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_62:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,115,0
objtool_L_str_63:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,115,0
objtool_L_str_64:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,115,0
objtool_L_str_65:
        db 45,45,112,114,101,102,105,120,45,115,121,109,98,111,108,115,0
objtool_L_str_66:
        db 45,45,112,114,101,102,105,120,45,115,101,99,116,105,111,110,115,0
objtool_L_str_67:
        db 45,45,112,114,101,102,105,120,45,97,108,108,111,99,45,115,101,99,116,105,111,110,115,0
objtool_L_str_68:
        db 45,45,108,111,99,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_69:
        db 45,45,103,108,111,98,97,108,105,122,101,45,115,121,109,98,111,108,0
objtool_L_str_70:
        db 45,45,107,101,101,112,45,103,108,111,98,97,108,45,115,121,109,98,111,108,0
objtool_L_str_71:
        db 45,45,119,101,97,107,101,110,45,115,121,109,98,111,108,0
objtool_L_str_72:
        db 45,45,115,116,114,105,112,45,117,110,110,101,101,100,101,100,45,115,121,109,98,111,108,0
objtool_L_str_73:
        db 45,45,97,100,100,45,115,101,99,116,105,111,110,0
objtool_L_str_74:
        db 45,45,97,100,100,45,115,121,109,98,111,108,0
objtool_L_str_75:
        db 45,45,97,100,100,45,103,110,117,45,100,101,98,117,103,108,105,110,107,0
objtool_L_str_76:
        db 45,45,117,112,100,97,116,101,45,115,101,99,116,105,111,110,0
objtool_L_str_77:
        db 45,45,100,117,109,112,45,115,101,99,116,105,111,110,0
objtool_L_str_78:
        db 101,120,112,101,99,116,101,100,32,115,101,99,116,105,111,110,123,61,124,43,124,45,125,97,100,100,114,101,115,115,0
objtool_L_str_79:
        db 105,110,118,97,108,105,100,32,102,105,108,108,32,118,97,108,117,101,32,111,114,32,112,97,100,100,105,110,103,32,97,100,100,114,101,115,115,0
objtool_L_str_80:
        db 111,98,106,99,111,112,121,58,32,119,97,114,110,105,110,103,58,32,116,114,117,110,99,97,116,105,110,103,32,45,45,103,97,112,45,102,105,108,108,32,116,111,32,111,110,101,32,98,121,116,101,13,10,0
objtool_L_str_81:
        db 45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,32,114,101,113,117,105,114,101,115,32,97,32,112,111,115,105,116,105,118,101,32,101,118,101,110,32,110,117,109,98,101,114,0
objtool_L_str_82:
        db 105,110,118,97,108,105,100,32,105,110,116,101,114,108,101,97,118,101,32,112,97,114,97,109,101,116,101,114,0
objtool_L_str_83:
        db 98,97,100,32,45,45,97,100,100,45,115,121,109,98,111,108,32,110,97,109,101,61,91,115,101,99,116,105,111,110,58,93,118,97,108,117,101,91,44,102,108,97,103,115,93,0
objtool_L_str_84:
        db 46,103,110,117,95,100,101,98,117,103,108,105,110,107,0
objtool_L_str_85:
        db 105,51,56,54,58,120,56,54,45,54,52,0
objtool_L_str_86:
        db 120,56,54,45,54,52,0
objtool_L_str_87:
        db 45,45,115,101,116,45,115,116,97,114,116,32,114,101,113,117,105,114,101,115,32,73,110,116,101,108,32,72,69,88,32,111,117,116,112,117,116,0
objtool_L_str_88:
        db 73,110,116,101,108,32,72,69,88,32,105,110,112,117,116,32,114,101,113,117,105,114,101,115,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,119,105,116,104,111,117,116,32,115,101,99,116,105,111,110,32,101,100,105,116,115,0
objtool_L_str_89:
        db 117,115,101,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,108,109,97,32,102,111,114,32,98,105,110,97,114,121,32,111,114,32,45,45,99,104,97,110,103,101,45,115,101,99,116,105,111,110,45,118,109,97,32,102,111,114,32,69,76,70,54,52,0
objtool_L_str_90:
        db 112,97,100,100,105,110,103,32,114,101,113,117,105,114,101,115,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,111,114,32,97,32,98,105,110,97,114,121,32,114,101,115,111,117,114,99,101,0
objtool_L_str_91:
        db 45,45,105,110,116,101,114,108,101,97,118,101,32,114,101,113,117,105,114,101,115,32,45,45,98,121,116,101,32,97,110,100,32,97,32,114,97,110,103,101,32,119,105,116,104,105,110,32,116,104,101,32,115,116,114,105,100,101,0
objtool_L_str_92:
        db 98,105,110,97,114,121,0
objtool_L_str_93:
        db 105,104,101,120,0
objtool_L_str_94:
        db 101,108,102,54,52,45,120,56,54,45,54,52,0
objtool_L_str_95:
        db 112,101,45,120,56,54,45,54,52,0
objtool_L_str_96:
        db 112,101,105,45,120,56,54,45,54,52,0
objtool_L_str_97:
        db 99,97,110,110,111,116,32,98,111,116,104,32,115,101,116,32,97,110,100,32,97,100,106,117,115,116,32,97,32,115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,0
objtool_L_str_98:
        db 99,97,110,110,111,116,32,114,101,97,100,32,114,101,110,97,109,101,32,102,105,108,101,32,111,114,32,109,97,112,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_99:
        db 101,109,112,116,121,44,32,111,118,101,114,115,105,122,101,100,32,111,114,32,117,110,114,101,97,100,97,98,108,101,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_100:
        db 101,120,112,101,99,116,101,100,32,116,119,111,32,110,97,109,101,115,32,112,101,114,32,114,101,110,97,109,101,32,108,105,110,101,0
objtool_L_str_101:
        db 105,110,118,97,108,105,100,32,115,121,109,98,111,108,32,108,105,115,116,0
objtool_L_str_102:
        db 239,187,191,0
objtool_L_str_103:
        db 111,98,106,99,111,112,121,58,32,0
objtool_L_str_104:
        db 58,0
objtool_L_str_105:
        db 58,32,105,103,110,111,114,105,110,103,32,101,120,116,114,97,32,116,101,120,116,32,105,110,32,115,121,109,98,111,108,32,108,105,115,116,13,10,0
objtool_L_str_106:
        db 116,111,111,32,109,97,110,121,32,115,121,109,98,111,108,32,114,117,108,101,115,0
objtool_L_str_107:
        db 109,117,108,116,105,112,108,101,32,114,101,100,101,102,105,110,105,116,105,111,110,115,32,111,102,32,111,110,101,32,115,121,109,98,111,108,0
objtool_L_str_108:
        db 100,117,112,108,105,99,97,116,101,32,115,121,109,98,111,108,32,114,101,110,97,109,101,32,116,97,114,103,101,116,0
objtool_L_str_109:
        db 100,117,112,108,105,99,97,116,101,32,97,100,100,101,100,32,115,121,109,98,111,108,0
objtool_L_str_110:
        db 108,111,99,97,108,0
objtool_L_str_111:
        db 103,108,111,98,97,108,0
objtool_L_str_112:
        db 101,120,112,111,114,116,0
objtool_L_str_113:
        db 119,101,97,107,0
objtool_L_str_114:
        db 102,117,110,99,116,105,111,110,0
objtool_L_str_115:
        db 111,98,106,101,99,116,0
objtool_L_str_116:
        db 98,101,102,111,114,101,61,0
objtool_L_str_117:
        db 115,101,99,116,105,111,110,32,98,111,116,104,32,99,111,112,105,101,100,32,97,110,100,32,114,101,109,111,118,101,100,0
objtool_L_str_118:
        db 97,108,108,111,99,0
objtool_L_str_119:
        db 99,111,100,101,0
objtool_L_str_120:
        db 100,97,116,97,0
objtool_L_str_121:
        db 114,101,97,100,111,110,108,121,0
objtool_L_str_122:
        db 99,111,110,116,101,110,116,115,0
objtool_L_str_123:
        db 108,111,97,100,0
objtool_L_str_124:
        db 99,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,111,114,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_125:
        db 99,111,110,102,108,105,99,116,105,110,103,32,111,114,32,112,114,111,116,101,99,116,101,100,32,111,117,116,112,117,116,32,112,97,116,104,0
objtool_L_str_126:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,101,99,116,105,111,110,32,102,105,108,101,32,111,114,32,112,97,121,108,111,97,100,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_127:
        db 99,111,112,121,32,0
objtool_L_str_128:
        db 32,45,62,32,0
objtool_L_str_129:
        db 33,60,97,114,99,104,62,10,0
objtool_L_str_130:
        db 99,97,110,110,111,116,32,115,97,118,101,32,115,101,99,116,105,111,110,32,100,117,109,112,0
objtool_L_str_131:
        db 99,97,110,110,111,116,32,115,97,118,101,32,111,117,116,112,117,116,0
objtool_L_str_132:
        db 48,58,0
objtool_L_str_133:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,32,115,101,99,116,105,111,110,32,102,114,111,109,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_134:
        db 99,97,110,110,111,116,32,102,108,97,116,116,101,110,32,97,110,32,97,114,99,104,105,118,101,0
objtool_L_str_135:
        db 105,110,118,97,108,105,100,32,83,121,115,116,101,109,32,86,32,111,114,32,66,83,68,32,97,114,99,104,105,118,101,0
objtool_L_str_136:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,97,114,99,104,105,118,101,0
objtool_L_str_137:
        db 117,110,101,120,112,101,99,116,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,32,102,111,114,109,97,116,0
objtool_L_str_138:
        db 117,110,114,101,99,111,103,110,105,122,101,100,32,105,110,100,101,120,101,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,0
objtool_L_str_139:
        db 97,114,99,104,105,118,101,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_140:
        db 35,49,47,0
objtool_L_str_141:
        db 97,114,99,104,105,118,101,32,111,114,32,115,121,109,98,111,108,32,105,110,100,101,120,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_142:
        db 47,83,89,77,54,52,47,0
objtool_L_str_143:
        db 95,95,46,83,89,77,68,69,70,32,83,79,82,84,69,68,0
objtool_L_str_144:
        db 95,95,46,83,89,77,68,69,70,95,54,52,32,83,79,82,84,69,68,0
objtool_L_str_145:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
objtool_L_str_146:
        db 95,95,46,83,89,77,68,69,70,0
objtool_L_str_147:
        db 49,48,48,54,52,52,0
objtool_L_str_148:
        db 105,110,118,97,108,105,100,32,65,77,68,54,52,32,115,104,111,114,116,32,105,109,112,111,114,116,32,104,101,97,100,101,114,0
objtool_L_str_149:
        db 98,97,100,32,105,109,112,111,114,116,32,115,105,122,101,0
objtool_L_str_150:
        db 98,97,100,32,105,109,112,111,114,116,32,112,97,100,100,105,110,103,0
objtool_L_str_151:
        db 98,97,100,32,105,109,112,111,114,116,32,116,121,112,101,32,111,114,32,111,114,100,105,110,97,108,0
objtool_L_str_152:
        db 105,110,118,97,108,105,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_153:
        db 117,110,101,120,112,101,99,116,101,100,32,115,104,111,114,116,32,105,109,112,111,114,116,32,100,97,116,97,0
objtool_L_str_154:
        db 99,97,110,110,111,116,32,99,104,97,110,103,101,32,97,100,100,114,101,115,115,101,115,32,105,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_155:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,105,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_156:
        db 69,76,70,32,111,112,101,114,97,116,105,111,110,32,111,110,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_157:
        db 95,95,105,109,112,95,0
objtool_L_str_158:
        db 99,97,110,110,111,116,32,115,116,114,105,112,32,97,32,67,79,70,70,32,105,109,112,111,114,116,32,110,97,109,101,0
objtool_L_str_159:
        db 99,97,110,110,111,116,32,114,101,110,97,109,101,32,111,114,32,115,104,97,100,111,119,32,97,32,67,79,70,70,32,105,109,112,111,114,116,0
objtool_L_str_160:
        db 35,49,47,50,48,32,32,32,32,32,32,32,32,32,32,32,0
objtool_L_str_161:
        db 99,97,110,110,111,116,32,99,111,109,98,105,110,101,32,98,121,116,101,32,116,114,97,110,115,102,111,114,109,115,32,119,105,116,104,32,115,101,99,116,105,111,110,32,102,105,108,101,115,32,111,114,32,100,101,98,117,103,32,115,112,108,105,116,116,105,110,103,0
objtool_L_str_162:
        db 105,110,118,97,108,105,100,44,32,111,118,101,114,108,97,112,112,105,110,103,32,111,114,32,111,118,101,114,115,105,122,101,100,32,73,110,116,101,108,32,72,69,88,32,105,110,112,117,116,0
objtool_L_str_163:
        db 110,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
objtool_L_str_164:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,69,76,70,54,52,32,105,110,112,117,116,0
objtool_L_str_165:
        db 117,110,115,117,112,112,111,114,116,101,100,32,105,110,112,117,116,32,102,111,114,109,97,116,0
objtool_L_str_166:
        db 115,121,109,98,111,108,32,98,105,110,100,105,110,103,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_167:
        db 115,112,108,105,116,32,68,87,65,82,70,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,0
objtool_L_str_168:
        db 115,101,112,97,114,97,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,32,114,101,113,117,105,114,101,115,32,69,76,70,54,52,32,111,117,116,112,117,116,0
objtool_L_str_169:
        db 115,101,99,116,105,111,110,32,109,97,116,99,104,101,115,32,98,111,116,104,32,114,101,109,111,118,101,32,97,110,100,32,99,111,112,121,32,111,112,116,105,111,110,115,0
objtool_L_str_170:
        db 115,101,99,116,105,111,110,32,102,105,108,101,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,111,98,106,101,99,116,115,0
objtool_L_str_171:
        db 105,110,118,97,108,105,100,32,111,114,32,97,109,98,105,103,117,111,117,115,32,69,76,70,32,108,111,97,100,32,115,101,103,109,101,110,116,115,0
objtool_L_str_172:
        db 105,110,118,97,108,105,100,32,111,114,32,111,118,101,114,115,105,122,101,100,32,73,110,116,101,108,32,72,69,88,32,108,97,121,111,117,116,0
objtool_L_str_173:
        db 99,97,110,110,111,116,32,101,120,116,114,97,99,116,32,115,101,108,101,99,116,101,100,32,115,101,99,116,105,111,110,115,0
objtool_L_str_174:
        db 115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,32,101,100,105,116,115,32,114,101,113,117,105,114,101,32,69,76,70,54,52,32,111,114,32,98,105,110,97,114,121,32,111,117,116,112,117,116,0
objtool_L_str_175:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,67,79,70,70,32,116,111,32,69,76,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_176:
        db 105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,67,79,70,70,32,111,98,106,101,99,116,0
objtool_L_str_177:
        db 117,115,101,32,111,98,106,99,111,110,118,32,102,111,114,32,69,76,70,32,116,111,32,67,79,70,70,32,99,111,110,118,101,114,115,105,111,110,0
objtool_L_str_178:
        db 99,97,110,110,111,116,32,97,100,100,32,115,121,109,98,111,108,115,32,116,111,32,116,104,105,115,32,111,98,106,101,99,116,0
objtool_L_str_179:
        db 105,110,118,97,108,105,100,32,115,101,99,116,105,111,110,44,32,114,101,113,117,105,114,101,100,32,115,121,109,98,111,108,32,111,114,32,111,117,116,112,117,116,32,116,111,111,32,108,97,114,103,101,0
objtool_L_str_180:
        db 127,69,76,70,2,1,1,0
objtool_L_str_181:
        db 46,100,97,116,97,0
objtool_L_str_182:
        db 46,115,121,109,116,97,98,0
objtool_L_str_183:
        db 46,115,116,114,116,97,98,0
objtool_L_str_184:
        db 46,115,104,115,116,114,116,97,98,0
objtool_L_str_185:
        db 1 dup 0
objtool_L_str_186:
        db 95,98,105,110,97,114,121,95,0
objtool_L_str_187:
        db 95,115,116,97,114,116,0
objtool_L_str_188:
        db 95,101,110,100,0
objtool_L_str_189:
        db 95,115,105,122,101,0
objtool_L_str_190:
        db 46,101,104,95,102,114,97,109,101,0
objtool_L_str_191:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
        align 16
coff_read.uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
objtool_L_str_192:
        db 46,100,101,98,117,103,0
objtool_L_str_193:
        db 46,122,100,101,98,117,103,0
objtool_L_str_194:
        db 46,115,116,97,98,0
objtool_L_str_195:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,105,46,0
objtool_L_str_196:
        db 46,103,110,117,46,108,105,110,107,111,110,99,101,46,119,116,46,0
objtool_L_str_197:
        db 97,109,98,105,103,117,111,117,115,32,115,101,99,116,105,111,110,32,110,97,109,101,0
objtool_L_str_198:
        db 115,101,99,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_199:
        db 115,101,99,116,105,111,110,32,104,97,115,32,110,111,32,101,100,105,116,97,98,108,101,32,99,111,110,116,101,110,116,115,0
objtool_L_str_200:
        db 99,97,110,110,111,116,32,100,117,109,112,32,97,110,32,101,109,112,116,121,32,115,101,99,116,105,111,110,0
objtool_L_str_201:
        db 99,97,110,110,111,116,32,117,112,100,97,116,101,32,97,110,32,101,120,99,108,117,100,101,100,32,115,101,99,116,105,111,110,0
objtool_L_str_202:
        db 116,111,111,32,109,97,110,121,32,115,101,99,116,105,111,110,115,0
objtool_L_str_203:
        db 112,97,114,116,105,97,108,32,115,101,99,116,105,111,110,32,101,110,116,114,121,0
objtool_L_str_204:
        db 46,103,100,98,95,105,110,100,101,120,0
objtool_L_str_205:
        db 46,108,105,110,101,0
objtool_L_str_206:
        db 46,100,119,111,0
objtool_L_str_207:
        db 115,101,99,116,105,111,110,32,97,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,0
objtool_L_str_208:
        db 115,101,99,116,105,111,110,32,108,101,110,103,116,104,32,109,117,115,116,32,98,101,32,100,105,118,105,115,105,98,108,101,32,98,121,32,45,45,114,101,118,101,114,115,101,45,98,121,116,101,115,0
        align 16
ihex_byte.digits:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
objtool_L_str_209:
        db 111,118,101,114,108,97,112,112,105,110,103,32,98,105,110,97,114,121,32,111,117,116,112,117,116,32,115,101,99,116,105,111,110,115,0
objtool_L_str_210:
        db 112,97,100,100,101,100,32,98,105,110,97,114,121,32,101,120,99,101,101,100,115,32,102,105,108,101,32,108,105,109,105,116,0
objtool_L_str_211:
        db 99,97,110,110,111,116,32,116,114,97,110,115,102,111,114,109,32,98,121,116,101,115,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,114,101,108,111,99,97,116,105,111,110,115,0
objtool_L_str_212:
        db 46,76,0
objtool_L_str_213:
        db 99,97,110,110,111,116,32,105,110,116,101,114,108,101,97,118,101,32,119,105,116,104,32,114,101,116,97,105,110,101,100,32,115,121,109,98,111,108,115,0
        align 8
prepare_additions.zero:
        db 24 dup 0
objtool_L_str_214:
        db 46,115,121,109,116,97,98,95,115,104,110,100,120,0
objtool_L_str_215:
        db 46,114,101,108,97,0
objtool_L_str_216:
        db 76,36,0
objtool_L_str_217:
        db 46,107,54,52,46,108,105,110,101,46,0
objtool_L_str_218:
        db 97,100,100,101,100,32,115,121,109,98,111,108,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,0
objtool_L_str_219:
        db 98,101,102,111,114,101,32,115,121,109,98,111,108,32,110,111,116,32,102,111,117,110,100,0
objtool_L_str_220:
        db 97,109,98,105,103,117,111,117,115,32,111,114,32,105,110,118,97,108,105,100,32,97,100,100,101,100,32,115,121,109,98,111,108,32,115,101,99,116,105,111,110,32,111,114,32,111,102,102,115,101,116,0
objtool_L_str_221:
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
        align 8
start_address:
        rb 8
        align 4
start_set:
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
        align 4
hex_window:
        rb 4
end virtual
