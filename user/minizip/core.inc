; Generated native x86-64 assembly.
minizip_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov r14, rdi
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne minizip_LBB0_33
        lea rax, [text]
        lea rbx, [rbp - 160]
        mov qword[rbx], r14
        lea r14, [rbp - 184]
        mov qword[r14], rax
        mov dword[level], 6
        lea r15, [rbp - 136]
        push 1
        pop r12
        lea rax, [members]
        mov qword[rbp - 168], rax
minizip_LBB0_2:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        call next_arg
        test rax, rax
        je minizip_LBB0_38
        mov r13, rax
        cmp dword[rbp - 136], 0
        je minizip_LBB0_16
        mov al, byte[r13 + 1]
        test al, al
        je minizip_LBB0_16
        add r13, 2
minizip_LBB0_6:
        cmp al, 65
        je minizip_LBB0_14
        movzx ecx, al
        cmp ecx, 79
        je minizip_LBB0_13
        cmp ecx, 97
        je minizip_LBB0_14
        cmp ecx, 111
        je minizip_LBB0_13
        test ecx, ecx
        je minizip_LBB0_2
        add al, -48
        cmp al, 9
        ja minizip_LBB0_30
        movzx eax, al
        mov dword[level], eax
        jmp minizip_LBB0_15
minizip_LBB0_13:
        mov dword[mode], 1
        jmp minizip_LBB0_15
minizip_LBB0_14:
        mov dword[mode], 2
minizip_LBB0_15:
        mov al, byte[r13]
        inc r13
        jmp minizip_LBB0_6
minizip_LBB0_16:
        cmp byte[archive], 0
        je minizip_LBB0_19
        movsxd rax, dword[count]
        cmp rax, 2048
        je minizip_LBB0_49
        lea ecx, [rax + 1]
        mov dword[count], ecx
        shl rax, 5
        lea rcx, [members]
        mov qword[rax + rcx], r13
        jmp minizip_LBB0_2
minizip_LBB0_19:
        lea rdi, [archive]
        mov rsi, r13
        call native_path
        test eax, eax
        je minizip_LBB0_49
        xor ecx, ecx
minizip_LBB0_21:
        movzx edx, byte[r13]
        cmp edx, 46
        je minizip_LBB0_25
        mov esi, 0
        cmp edx, 47
        je minizip_LBB0_26
        test edx, edx
        je minizip_LBB0_27
        mov esi, ecx
        jmp minizip_LBB0_26
minizip_LBB0_25:
        mov esi, r12d
minizip_LBB0_26:
        inc r13
        mov ecx, esi
        jmp minizip_LBB0_21
minizip_LBB0_27:
        test ecx, ecx
        jne minizip_LBB0_2
        cmp eax, 4091
        jg minizip_LBB0_49
        movsxd rdi, eax
        lea rax, [archive]
        add rdi, rax
        lea rsi, [minizip_L_str_11]
        call copy
        jmp minizip_LBB0_2
minizip_LBB0_30:
        or ecx, 32
        cmp ecx, 112
        jne minizip_LBB0_49
        cmp byte[r13], 0
        jne minizip_LBB0_49
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        call next_arg
        mov qword[password], rax
        test rax, rax
        jne minizip_LBB0_2
        jmp minizip_LBB0_49
minizip_LBB0_33:
        push 1
        pop rbx
        lea r15, [text]
        lea rsi, [minizip_L__const_launch_prefix]
        mov rdi, r15
        call copy
        lea rdx, [text+8]
        push 10
        pop rdi
        push 31
        pop rsi
        mov ecx, 4088
        xor r8d, r8d
        call native_call
        test rax, rax
        jle minizip_LBB0_52
        mov r12, rax
        mov rdi, r14
        call length
        cdqe
        add rax, r12
        add rax, 10
        cmp rax, 4095
        jg minizip_LBB0_52
        xor eax, eax
minizip_LBB0_36:
        cmp r12, rax
        je minizip_LBB0_53
        cmp byte[rax + r15 + 8], 34
        lea rax, [rax + 1]
        jne minizip_LBB0_36
        jmp minizip_LBB0_52
minizip_LBB0_38:
        mov rax, qword[rbp - 160]
        cmp byte[rax], 0
        jne minizip_LBB0_49
        cmp byte[archive], 0
        je minizip_LBB0_49
        lea rsi, [archive]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        mov eax, dword[mode]
        cmp eax, 1
        setne r13b
        test r12, r12
        sets bl
        setns cl
        test eax, eax
        sete dl
        and dl, cl
        cmp dl, 1
        jne minizip_LBB0_58
        mov byte[rbp - 68], bl
        lea rdi, [minizip_L_str_12]
        call console
        push 14
        pop rbx
        lea r14, [rbp - 160]
        push 1
        pop r15
minizip_LBB0_42:
        mov rdi, rbx
        xor esi, esi
        mov rdx, r14
        mov rcx, r15
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne minizip_LBB0_48
        movzx eax, byte[rbp - 160]
        mov ecx, eax
        and ecx, -33
        cmp ecx, 65
        je minizip_LBB0_54
        cmp ecx, 89
        je minizip_LBB0_55
        cmp eax, 27
        je minizip_LBB0_48
        cmp eax, 78
        je minizip_LBB0_48
        cmp eax, 110
        jne minizip_LBB0_42
minizip_LBB0_48:
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp minizip_LBB0_51
minizip_LBB0_49:
        lea rdi, [minizip_L_str]
minizip_LBB0_50:
        call console
minizip_LBB0_51:
        push 1
        pop rbx
minizip_LBB0_52:
        mov eax, ebx
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
minizip_LBB0_53:
        mov word[r12 + r15 + 8], 8226
        lea rdi, [r12 + r15]
        add rdi, 10
        mov rsi, r14
        call copy
        lea rdx, [minizip_L_str_10]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, r15
        xor r8d, r8d
        call native_call
        xor ebx, ebx
        test rax, rax
        setle bl
        jmp minizip_LBB0_52
minizip_LBB0_54:
        push 2
        jmp minizip_LBB0_56
minizip_LBB0_55:
        push 1
minizip_LBB0_56:
        pop rax
        mov dword[mode], eax
        lea rdi, [minizip_L_str_13]
        call console
        mov eax, dword[mode]
        mov bl, byte[rbp - 68]
minizip_LBB0_58:
        test r12, r12
        js minizip_LBB0_61
        cmp eax, 2
        je minizip_LBB0_61
        mov qword[rbp - 80], 0
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push -1
        pop r12
        jmp minizip_LBB0_71
minizip_LBB0_61:
        test r12, r12
        js minizip_LBB0_70
        mov byte[rbp - 68], bl
        mov byte[rbp - 96], r13b
        push 7
        pop rdi
        push 2
        pop rcx
        mov qword[rbp - 56], r12
        mov rsi, r12
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov rdx, -4294967295
        mov qword[rbp - 104], rax
        lea rcx, [rax + rdx]
        or rdx, 22
        cmp rcx, rdx
        jb minizip_LBB0_215
        mov ecx, 65557
        mov rax, qword[rbp - 104]
        cmp rax, rcx
        cmovb rcx, rax
        mov esi, eax
        mov qword[rbp - 64], rcx
        sub esi, ecx
        mov rdi, qword[rbp - 56]
        call seek
        test eax, eax
        je minizip_LBB0_215
        lea r15, [tail]
        mov rdi, qword[rbp - 56]
        mov rsi, r15
        mov rdx, qword[rbp - 64]
        call read
        test eax, eax
        je minizip_LBB0_215
        xor ebx, ebx
        push -22
        pop r14
        push 4
        pop r12
minizip_LBB0_66:
        mov rax, qword[rbp - 64]
        add eax, r14d
        js minizip_LBB0_215
        mov r13d, eax
        add r13, r15
        mov rdi, r13
        mov esi, r12d
        call little
        cmp eax, 101010256
        jne minizip_LBB0_69
        lea rdi, [r13 + 20]
        push 2
        pop rsi
        call little
        cmp ebx, eax
        je minizip_LBB0_197
minizip_LBB0_69:
        inc ebx
        dec r14d
        jmp minizip_LBB0_66
minizip_LBB0_70:
        mov qword[rbp - 80], 0
minizip_LBB0_71:
        and bl, r13b
        movzx ecx, bl
        lea rdx, [archive]
        push 11
        pop rdi
        push 6
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        je minizip_LBB0_75
        cmp byte[rbp - 80], 0
        je minizip_LBB0_74
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
minizip_LBB0_74:
        lea rdi, [minizip_L_str_2]
        jmp minizip_LBB0_50
minizip_LBB0_75:
        push -1
        pop rax
        mov qword[rbp - 128], rax
        xor eax, eax
        push 8
        pop rcx
        lea r13, [crc_table]
minizip_LBB0_76:
        cmp rax, 256
        je minizip_LBB0_81
        mov esi, ecx
        mov edx, eax
minizip_LBB0_78:
        sub esi, 1
        jb minizip_LBB0_80
        mov edi, edx
        shr edi, 1
        and edx, 1
        neg edx
        and edx, -306674912
        xor edx, edi
        jmp minizip_LBB0_78
minizip_LBB0_80:
        mov dword[r13 + 4*rax], edx
        inc rax
        jmp minizip_LBB0_76
minizip_LBB0_81:
        call zip_seed
        mov dword[random_state], eax
        push 1
        pop rax
        test r12, r12
        js minizip_LBB0_83
        mov edx, dword[old_offset]
        mov rdi, r12
        xor esi, esi
        call transfer
minizip_LBB0_83:
        mov qword[rbp - 56], r12
        lea rcx, [minizip_L_str_3]
        mov qword[rbp - 88], rcx
        xor r15d, r15d
        lea r12, [input_path]
        lea r14, [input]
minizip_LBB0_84:
        movsxd rcx, dword[count]
        cmp r15, rcx
        jge minizip_LBB0_178
        test eax, eax
        je minizip_LBB0_178
        mov rax, r15
        shl rax, 5
        mov rbx, rax
        lea rcx, [members]
        mov rsi, qword[rax + rcx]
        mov rdi, r12
        call native_path
        test eax, eax
        je minizip_LBB0_185
        push 4
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js minizip_LBB0_176
        mov r12, rax
        mov qword[rbp - 104], r15
        push 7
        pop rdi
        mov rsi, rax
        xor edx, edx
        push 2
        pop rcx
        xor r8d, r8d
        call native_call
        mov rcx, rax
        mov eax, 4294967294
        mov qword[rbp - 96], rcx
        cmp rcx, rax
        ja minizip_LBB0_175
        mov rdi, r12
        xor esi, esi
        call seek
        test eax, eax
        je minizip_LBB0_175
        lea rax, [members]
        add rbx, rax
        mov qword[rbp - 112], rbx
        mov rsi, qword[rbx]
        cmp byte[rsi], 0
        je minizip_LBB0_92
        xor eax, eax
        cmp byte[rsi + 1], 58
        sete al
        lea rsi, [rsi + 2*rax]
minizip_LBB0_92:
        lea r15, [rsi - 1]
        lea rdi, [rsi + 1]
minizip_LBB0_93:
        mov rax, rdi
        mov ecx, esi
        mov dl, byte[r15 + 1]
        inc r15
        inc rdi
        lea esi, [rcx + 1]
        cmp dl, 47
        je minizip_LBB0_93
        jmp minizip_LBB0_95
minizip_LBB0_94:
        mov dl, byte[r15 + 2]
        add r15, 2
        add rax, 2
        add ecx, 2
minizip_LBB0_95:
        cmp dl, 46
        jne minizip_LBB0_97
        cmp byte[r15 + 1], 47
        je minizip_LBB0_94
minizip_LBB0_97:
        mov rsi, r15
minizip_LBB0_98:
        test dl, dl
        je minizip_LBB0_102
        movzx edi, dl
        cmp edi, 47
        je minizip_LBB0_102
        cmp edi, 58
        je minizip_LBB0_175
        cmp edi, 92
        je minizip_LBB0_175
        jmp minizip_LBB0_109
minizip_LBB0_102:
        mov edi, ecx
        sub edi, esi
        cmp edi, 1
        je minizip_LBB0_107
        cmp edi, 2
        je minizip_LBB0_105
        test edi, edi
        je minizip_LBB0_175
        jmp minizip_LBB0_108
minizip_LBB0_105:
        cmp byte[rsi], 46
        jne minizip_LBB0_108
        cmp byte[rsi + 1], 46
        je minizip_LBB0_175
        jmp minizip_LBB0_108
minizip_LBB0_107:
        cmp byte[rsi], 46
        je minizip_LBB0_175
minizip_LBB0_108:
        mov rsi, rax
        test dl, dl
        je minizip_LBB0_110
minizip_LBB0_109:
        mov dl, byte[rax]
        inc rax
        inc ecx
        jmp minizip_LBB0_98
minizip_LBB0_110:
        mov rbx, qword[rbp - 112]
        mov qword[rbx], r15
        mov eax, dword[position]
        cmp qword[password], 1
        mov dword[rbx + 20], eax
        mov ax, 2056
        sbb ax, -1
        mov rcx, qword[rbp - 96]
        mov dword[rbx + 8], ecx
        xor ecx, ecx
        cmp dword[level], 0
        mov word[rbx + 28], ax
        setne cl
        shl ecx, 3
        mov word[rbx + 30], cx
        push 11
        pop rdi
        push 13
        pop rsi
        lea rdx, [input_path]
        lea rcx, [rbp - 160]
        xor r8d, r8d
        call native_call
        test rax, rax
        je minizip_LBB0_112
        mov eax, dword[rbx + 24]
        jmp minizip_LBB0_113
minizip_LBB0_112:
        mov eax, dword[rbp - 148]
        mov dword[rbx + 24], eax
minizip_LBB0_113:
        mov qword[rbp - 120], r12
        cmp eax, 65535
        ja minizip_LBB0_115
        mov dword[rbx + 24], 2162688
minizip_LBB0_115:
        mov rdi, r15
        call length
        mov dword[rbp - 64], eax
        call clean_header
        xor edi, edi
        mov esi, 67324752
        push 4
        pop rbx
        mov edx, ebx
        call put
        mov edi, ebx
        push 20
        pop rsi
        push 2
        pop r12
        mov edx, r12d
        call put
        mov rbx, qword[rbp - 112]
        movzx esi, word[rbx + 28]
        push 6
        pop rdi
        mov edx, r12d
        call put
        movzx esi, word[rbx + 30]
        push 8
        pop rdi
        mov edx, r12d
        call put
        mov esi, dword[rbx + 24]
        push 10
        pop rdi
        push 4
        pop rdx
        call put
        push 26
        pop rdi
        mov esi, dword[rbp - 64]
        mov edx, r12d
        call put
        lea rdi, [header]
        push 30
        pop rsi
        call write
        test eax, eax
        mov rbx, qword[rbp - 96]
        je minizip_LBB0_174
        mov rdi, r15
        mov esi, dword[rbp - 64]
        call write
        test eax, eax
        je minizip_LBB0_174
        mov eax, dword[position]
        mov dword[rbp - 132], eax
        mov r15, qword[password]
        test r15, r15
        je minizip_LBB0_125
        mov rax, qword[rbp - 112]
        mov ebx, dword[rax + 24]
        mov dword[keys.0], 305419896
        mov dword[keys.1], 591751049
        mov dword[keys.2], 878082192
minizip_LBB0_119:
        mov al, byte[r15]
        test al, al
        je minizip_LBB0_121
        movzx edi, al
        call key_step
        inc r15
        jmp minizip_LBB0_119
minizip_LBB0_121:
        mov ecx, dword[random_state]
        xor eax, eax
minizip_LBB0_122:
        cmp rax, 11
        je minizip_LBB0_124
        mov edx, ecx
        shl edx, 13
        xor edx, ecx
        mov esi, edx
        shr esi, 17
        xor esi, edx
        mov ecx, esi
        shl ecx, 5
        xor ecx, esi
        mov edx, ecx
        shr edx, 24
        mov byte[rbp + rax - 184], dl
        inc rax
        jmp minizip_LBB0_122
minizip_LBB0_124:
        mov dword[random_state], ecx
        mov byte[rbp - 173], bh
        lea rdi, [rbp - 184]
        push 12
        pop rsi
        call payload
        test eax, eax
        mov rbx, qword[rbp - 96]
        je minizip_LBB0_174
minizip_LBB0_125:
        and dword[bit_count], 0
        and dword[bits], 0
        push -1
        pop r15
minizip_LBB0_126:
        mov eax, 32768
        cmp ebx, eax
        mov r12d, 32768
        cmovb r12d, ebx
        mov rdi, qword[rbp - 120]
        mov rsi, r14
        mov edx, r12d
        call read
        test eax, eax
        je minizip_LBB0_174
        mov dword[rbp - 64], r12d
        mov eax, r12d
        xor ecx, ecx
minizip_LBB0_128:
        cmp rax, rcx
        je minizip_LBB0_130
        mov edx, r15d
        shr edx, 8
        xor r15b, byte[rcx + r14]
        movzx esi, r15b
        xor edx, dword[r13 + 4*rsi]
        inc rcx
        mov r15d, edx
        jmp minizip_LBB0_128
minizip_LBB0_130:
        mov dword[rbp - 44], r15d
        mov r12d, dword[rbp - 64]
        sub ebx, r12d
        mov r15d, dword[level]
        test r15d, r15d
        je minizip_LBB0_170
        and dword[coded], 0
        xor eax, eax
        lea rcx, [head]
minizip_LBB0_132:
        cmp rax, 32768
        je minizip_LBB0_134
        or dword[rax + rcx], -1
        add rax, 4
        jmp minizip_LBB0_132
minizip_LBB0_134:
        mov rax, rbx
        xor ebx, ebx
        mov qword[rbp - 96], rax
        cmp eax, 1
        mov edi, 0
        adc edi, 2
        push 3
        pop rsi
        call bits_put
        dec r15b
        push 1
        pop rax
        mov ecx, r15d
        shl eax, cl
        mov dword[rbp - 68], eax
minizip_LBB0_135:
        mov r15d, r12d
        sub r15d, ebx
        jle minizip_LBB0_167
        mov eax, 258
        cmp r15d, eax
        cmovge r15d, eax
        mov edi, ebx
        mov esi, r12d
        call insert
        movsxd rcx, ebx
        xor r12d, r12d
        test r15d, r15d
        mov edx, 0
        cmovg edx, r15d
        push 2
        pop r13
        mov esi, dword[rbp - 68]
        lea r11, [previous]
minizip_LBB0_137:
        test eax, eax
        js minizip_LBB0_148
        sub esi, 1
        jb minizip_LBB0_148
        mov edi, eax
        xor r8d, r8d
minizip_LBB0_140:
        cmp rdx, r8
        je minizip_LBB0_143
        lea r9, [rdi + r8]
        mov r9b, byte[r14 + r9]
        lea r10, [rcx + r8]
        cmp r9b, byte[r14 + r10]
        jne minizip_LBB0_144
        inc r8
        jmp minizip_LBB0_140
minizip_LBB0_143:
        mov r8d, edx
minizip_LBB0_144:
        cmp r8d, r13d
        jbe minizip_LBB0_146
        mov r12d, ebx
        sub r12d, eax
        mov r13d, r8d
        cmp r8d, r15d
        je minizip_LBB0_147
minizip_LBB0_146:
        mov eax, dword[r11 + 4*rdi]
        jmp minizip_LBB0_137
minizip_LBB0_147:
        mov r13d, r15d
minizip_LBB0_148:
        test r12d, r12d
        je minizip_LBB0_153
        xor r15d, r15d
        lea rcx, [match.lengths]
minizip_LBB0_150:
        cmp r15, 28
        je minizip_LBB0_154
        movzx eax, word[rcx + 2*r15 + 2]
        inc r15
        cmp r13d, eax
        jae minizip_LBB0_150
        dec r15d
        jmp minizip_LBB0_155
minizip_LBB0_153:
        inc ebx
        movzx edi, byte[rcx + r14]
        call literal
        mov r12d, dword[rbp - 64]
        jmp minizip_LBB0_135
minizip_LBB0_154:
        push 28
        pop rax
        mov r15d, eax
minizip_LBB0_155:
        lea edi, [r15 + 257]
        call literal
        lea eax, [r15 - 8]
        cmp eax, 19
        ja minizip_LBB0_157
        mov eax, r15d
        lea rcx, [match.lengths]
        movzx eax, word[rcx + 2*rax]
        mov edi, r13d
        sub edi, eax
        add r15d, -4
        shr r15d, 2
        mov esi, r15d
        call bits_put
minizip_LBB0_157:
        xor r15d, r15d
        lea rcx, [match.distances]
minizip_LBB0_158:
        cmp r15, 29
        je minizip_LBB0_161
        movzx eax, word[rcx + 2*r15 + 2]
        inc r15
        cmp r12d, eax
        jae minizip_LBB0_158
        dec r15d
        jmp minizip_LBB0_162
minizip_LBB0_161:
        push 29
        pop rax
        mov r15d, eax
minizip_LBB0_162:
        mov edi, r15d
        push 5
        pop rsi
        call reverse
        mov edi, eax
        push 5
        pop rsi
        call bits_put
        cmp r15d, 4
        jb minizip_LBB0_164
        mov eax, r15d
        lea rcx, [match.distances]
        movzx eax, word[rcx + 2*rax]
        sub r12d, eax
        shr r15d, 1
        dec r15d
        mov edi, r12d
        mov esi, r15d
        call bits_put
minizip_LBB0_164:
        add r13d, ebx
        inc ebx
        mov r12d, dword[rbp - 64]
minizip_LBB0_165:
        cmp ebx, r13d
        jge minizip_LBB0_135
        mov edi, ebx
        mov esi, r12d
        call insert
        inc ebx
        jmp minizip_LBB0_165
minizip_LBB0_167:
        cmp dword[rbp - 96], 0
        sete bl
        mov edi, 256
        call literal
        mov eax, dword[bit_count]
        test eax, eax
        setne cl
        test bl, cl
        je minizip_LBB0_169
        push 8
        pop rsi
        sub esi, eax
        xor edi, edi
        call bits_put
minizip_LBB0_169:
        mov esi, dword[coded]
        lea rdi, [encoded]
        call payload
        test eax, eax
        lea r13, [crc_table]
        mov rbx, qword[rbp - 96]
        jmp minizip_LBB0_171
minizip_LBB0_170:
        mov rdi, r14
        mov esi, r12d
        call payload
        test eax, eax
minizip_LBB0_171:
        mov r15d, dword[rbp - 44]
        je minizip_LBB0_174
        test ebx, ebx
        jne minizip_LBB0_126
        mov ebx, dword[position]
        sub ebx, dword[rbp - 132]
        mov r12, qword[rbp - 112]
        mov dword[r12 + 12], ebx
        not r15d
        mov dword[rbp - 44], r15d
        mov dword[r12 + 16], r15d
        xor edi, edi
        mov esi, 134695760
        push 4
        pop r15
        mov edx, r15d
        call put
        mov edi, r15d
        mov esi, dword[rbp - 44]
        mov edx, r15d
        call put
        push 8
        pop rdi
        mov esi, ebx
        mov edx, r15d
        call put
        mov esi, dword[r12 + 8]
        push 12
        pop rdi
        mov edx, r15d
        call put
        lea rdi, [header]
        push 16
        pop rsi
        call write
        mov ebx, eax
        push 6
        pop rdi
        mov rsi, qword[rbp - 120]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 1
        pop rax
        test ebx, ebx
        mov r15, qword[rbp - 104]
        je minizip_LBB0_176
        jmp minizip_LBB0_177
minizip_LBB0_174:
        mov r12, qword[rbp - 120]
minizip_LBB0_175:
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, qword[rbp - 104]
minizip_LBB0_176:
        lea rdi, [minizip_L_str_5]
        call console
        lea rdi, [input_path]
        call console
        xor eax, eax
        lea rcx, [minizip_L_str_6]
        mov qword[rbp - 88], rcx
minizip_LBB0_177:
        inc r15
        lea r12, [input_path]
        jmp minizip_LBB0_84
minizip_LBB0_178:
        mov r15b, 1
        test eax, eax
        je minizip_LBB0_186
        mov r14d, dword[position]
        cmp byte[rbp - 80], 0
        mov rbx, qword[rbp - 56]
        je minizip_LBB0_181
        mov esi, dword[old_offset]
        mov edx, dword[old_bytes]
        mov rdi, rbx
        call transfer
        test eax, eax
        je minizip_LBB0_212
minizip_LBB0_181:
        mov dword[rbp - 64], r14d
        push 4
        pop r14
        push 20
        pop r15
        push 2
        pop r12
minizip_LBB0_182:
        movsxd r13, dword[count]
        mov rax, qword[rbp - 128]
        inc rax
        cmp rax, r13
        jge minizip_LBB0_187
        mov qword[rbp - 128], rax
        mov rbx, qword[rbp - 168]
        mov rdi, qword[rbx]
        call length
        mov r13d, eax
        call clean_header
        xor edi, edi
        mov esi, 33639248
        mov edx, r14d
        call put
        mov edi, r14d
        mov esi, r15d
        mov edx, r12d
        call put
        push 6
        pop rdi
        mov esi, r15d
        mov edx, r12d
        call put
        movzx esi, word[rbx + 28]
        push 8
        pop rdi
        mov edx, r12d
        call put
        movzx esi, word[rbx + 30]
        push 10
        pop rdi
        mov edx, r12d
        call put
        mov esi, dword[rbx + 24]
        push 12
        pop rdi
        mov edx, r14d
        call put
        mov esi, dword[rbx + 16]
        push 16
        pop rdi
        mov edx, r14d
        call put
        mov esi, dword[rbx + 12]
        mov edi, r15d
        mov edx, r14d
        call put
        mov esi, dword[rbx + 8]
        push 24
        pop rdi
        mov edx, r14d
        call put
        push 28
        pop rdi
        mov esi, r13d
        mov edx, r12d
        call put
        mov esi, dword[rbx + 20]
        push 42
        pop rdi
        mov edx, r14d
        call put
        lea rdi, [header]
        push 46
        pop rsi
        call write
        test eax, eax
        je minizip_LBB0_189
        mov rdi, qword[rbx]
        add rbx, 32
        mov qword[rbp - 168], rbx
        mov esi, r13d
        call write
        test eax, eax
        jne minizip_LBB0_182
        jmp minizip_LBB0_189
minizip_LBB0_185:
        mov r15b, 1
        mov rbx, qword[rbp - 56]
        lea r14, [minizip_L_str_4]
        jmp minizip_LBB0_190
minizip_LBB0_186:
        mov r14, qword[rbp - 88]
        mov rbx, qword[rbp - 56]
        jmp minizip_LBB0_190
minizip_LBB0_187:
        call clean_header
        push 4
        pop rbx
        xor edi, edi
        mov esi, 101010256
        mov edx, ebx
        call put
        add r13d, dword[old_count]
        push 8
        pop rdi
        push 2
        pop r14
        mov esi, r13d
        mov edx, r14d
        call put
        push 10
        pop rdi
        mov esi, r13d
        mov edx, r14d
        call put
        mov esi, dword[position]
        mov r15d, dword[rbp - 64]
        sub esi, r15d
        push 12
        pop rdi
        mov edx, ebx
        call put
        push 16
        pop rdi
        mov esi, r15d
        mov edx, ebx
        call put
        mov esi, dword[comment_bytes]
        push 20
        pop rdi
        mov edx, r14d
        call put
        lea rdi, [header]
        push 22
        pop rsi
        call write
        test eax, eax
        je minizip_LBB0_189
        mov eax, dword[comment_at]
        lea rdi, [tail]
        add rdi, rax
        mov esi, dword[comment_bytes]
        call write
        test eax, eax
        sete r15b
        mov rbx, qword[rbp - 56]
        lea r14, [minizip_L_str_7]
        jmp minizip_LBB0_190
minizip_LBB0_189:
        mov rbx, qword[rbp - 56]
        lea r14, [minizip_L_str_7]
        mov r15b, 1
minizip_LBB0_190:
        cmp byte[rbp - 80], 0
        je minizip_LBB0_192
minizip_LBB0_191:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
minizip_LBB0_192:
        test r15b, r15b
        jne minizip_LBB0_195
        xor ebx, ebx
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je minizip_LBB0_196
        lea r14, [minizip_L_str_9]
minizip_LBB0_195:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, r14
        jmp minizip_LBB0_50
minizip_LBB0_196:
        lea rdi, [minizip_L_str_8]
        call console
        jmp minizip_LBB0_52
minizip_LBB0_197:
        lea rdi, [r13 + 10]
        push 2
        pop rsi
        call little
        mov dword[rbp - 44], eax
        lea rdi, [r13 + 16]
        push 4
        pop r15
        mov esi, r15d
        call little
        mov qword[rbp - 88], rax
        lea rdi, [r13 + 12]
        mov esi, r15d
        call little
        mov qword[rbp - 128], rax
        lea rdi, [r13 + 4]
        mov esi, r15d
        call little
        test eax, eax
        jne minizip_LBB0_215
        add r13, 8
        push 2
        pop rsi
        mov rdi, r13
        call little
        cmp eax, dword[rbp - 44]
        jne minizip_LBB0_215
        mov eax, dword[count]
        add eax, dword[rbp - 44]
        cmp eax, 65534
        ja minizip_LBB0_215
        mov rax, qword[rbp - 104]
        sub eax, ebx
        add eax, -22
        cmp dword[rbp - 88], eax
        ja minizip_LBB0_215
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 128]
        add eax, ecx
        mov rcx, qword[rbp - 104]
        sub ecx, eax
        add ecx, -22
        cmp ecx, ebx
        jne minizip_LBB0_215
        mov rax, qword[rbp - 104]
        sub eax, ebx
        add eax, -22
        mov dword[rbp - 112], eax
        lea r15, [header]
        mov r13d, dword[rbp - 44]
        mov rax, qword[rbp - 88]
        mov ecx, eax
minizip_LBB0_203:
        sub r13d, 1
        jb minizip_LBB0_213
        mov r12d, dword[rbp - 112]
        mov dword[rbp - 80], ecx
        sub r12d, ecx
        cmp r12d, 46
        jb minizip_LBB0_215
        mov rdi, qword[rbp - 56]
        mov esi, dword[rbp - 80]
        call seek
        test eax, eax
        je minizip_LBB0_215
        mov rdi, qword[rbp - 56]
        mov rsi, r15
        push 46
        pop rdx
        call read
        test eax, eax
        je minizip_LBB0_215
        mov rdi, r15
        push 4
        pop rsi
        call little
        cmp eax, 33639248
        jne minizip_LBB0_215
        lea rdi, [header+34]
        push 2
        pop rsi
        call little
        test eax, eax
        jne minizip_LBB0_215
        lea rdi, [header+42]
        push 4
        pop rsi
        call little
        cmp eax, dword[rbp - 88]
        jae minizip_LBB0_215
        lea rdi, [header+28]
        push 2
        pop r14
        mov esi, r14d
        call little
        mov dword[rbp - 120], eax
        lea rdi, [header+30]
        mov esi, r14d
        call little
        mov r14, r15
        mov r15d, eax
        add r15d, dword[rbp - 120]
        lea rdi, [header+32]
        push 2
        pop rsi
        call little
        add eax, r15d
        add eax, 46
        cmp eax, r12d
        ja minizip_LBB0_215
        mov r15, r14
        mov ecx, dword[rbp - 80]
        add ecx, eax
        jmp minizip_LBB0_203
minizip_LBB0_212:
        lea r14, [minizip_L_str_7]
        jmp minizip_LBB0_191
minizip_LBB0_213:
        mov rax, qword[rbp - 104]
        sub eax, ecx
        add eax, -22
        cmp eax, ebx
        jne minizip_LBB0_215
        mov rax, qword[rbp - 128]
        mov dword[old_bytes], eax
        mov rax, qword[rbp - 88]
        mov dword[old_offset], eax
        mov eax, dword[rbp - 44]
        mov dword[old_count], eax
        mov rax, qword[rbp - 64]
        sub eax, ebx
        mov dword[comment_at], eax
        mov dword[comment_bytes], ebx
        mov al, 1
        mov qword[rbp - 80], rax
        mov r12, qword[rbp - 56]
        mov r13b, byte[rbp - 96]
        mov bl, byte[rbp - 68]
        jmp minizip_LBB0_71
minizip_LBB0_215:
        push 6
        pop rdi
        mov rsi, qword[rbp - 56]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [minizip_L_str_1]
        jmp minizip_LBB0_50
console:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        call length
        mov r14d, eax
        push 14
        pop r15
        push 1
        pop r12
minizip_LBB1_1:
        test r14d, r14d
        je minizip_LBB1_3
        movsxd rcx, r14d
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        add rbx, rax
        sub r14d, eax
        test rax, rax
        jg minizip_LBB1_1
minizip_LBB1_3:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
transfer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, edx
        mov r15, rdi
        call seek
        xor ecx, ecx
        test eax, eax
        je minizip_LBB2_7
        mov ebx, 32768
        lea r12, [input]
minizip_LBB2_2:
        test r14d, r14d
        je minizip_LBB2_3
        cmp r14d, ebx
        mov r13d, 32768
        cmovb r13d, r14d
        mov rdi, r15
        mov rsi, r12
        mov edx, r13d
        call read
        test eax, eax
        je minizip_LBB2_6
        mov rdi, r12
        mov esi, r13d
        call write
        sub r14d, r13d
        test eax, eax
        jne minizip_LBB2_2
minizip_LBB2_6:
        xor ecx, ecx
        jmp minizip_LBB2_7
minizip_LBB2_3:
        push 1
        pop rcx
minizip_LBB2_7:
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
native_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        movzx r14d, byte[rsi]
        test r14d, r14d
        je minizip_LBB3_44
        mov r15, rsi
        mov rbx, rdi
        xor eax, eax
        cmp r14d, 47
        jne minizip_LBB3_2
minizip_LBB3_6:
        mov ecx, eax
        or eax, 1
        mov byte[rbx + rcx], 47
minizip_LBB3_9:
        cmp eax, 3
        jl minizip_LBB3_10
        xor ecx, ecx
        cmp byte[rbx + 1], 58
        sete cl
        lea r14d, [2*rcx + 1]
        jmp minizip_LBB3_12
minizip_LBB3_2:
        cmp byte[r15 + 1], 58
        jne minizip_LBB3_7
        cmp byte[r15 + 2], 47
        jne minizip_LBB3_4
        mov byte[rbx], r14b
        mov al, byte[r15 + 1]
        add r15, 2
        mov byte[rbx + 1], al
        push 2
        pop rax
        jmp minizip_LBB3_6
minizip_LBB3_10:
        push 1
        pop r14
minizip_LBB3_12:
        movsxd rdx, eax
        mov ecx, r14d
        cmp eax, r14d
        cmovl r14d, eax
minizip_LBB3_13:
        cmp rdx, rcx
        jle minizip_LBB3_16
        cmp byte[rbx + rdx - 1], 47
        jne minizip_LBB3_15
        dec rdx
        jmp minizip_LBB3_13
minizip_LBB3_15:
        mov r14d, edx
minizip_LBB3_16:
        mov esi, r14d
minizip_LBB3_17:
        mov rax, r15
minizip_LBB3_18:
        movzx r8d, byte[rax]
        cmp r8d, 47
        jne minizip_LBB3_19
        inc rax
        jmp minizip_LBB3_18
minizip_LBB3_19:
        test r8d, r8d
        je minizip_LBB3_43
        movsxd rdi, r14d
        xor edx, edx
        mov r9d, r8d
minizip_LBB3_21:
        test r9b, r9b
        je minizip_LBB3_24
        movzx r9d, r9b
        cmp r9d, 47
        je minizip_LBB3_24
        mov r9b, byte[rax + rdx + 1]
        inc rdx
        jmp minizip_LBB3_21
minizip_LBB3_24:
        cmp edx, 1
        jne minizip_LBB3_25
        lea r15, [rax + rdx]
        cmp r8b, 46
        je minizip_LBB3_17
        jmp minizip_LBB3_36
minizip_LBB3_25:
        cmp edx, 2
        jne minizip_LBB3_36
        cmp r8b, 46
        jne minizip_LBB3_36
        cmp byte[rax + 1], 46
        jne minizip_LBB3_36
        cmp r14d, ecx
        je minizip_LBB3_4
        cmp r14d, ecx
        cmovge r14d, ecx
minizip_LBB3_30:
        cmp rdi, rcx
        jle minizip_LBB3_33
        cmp byte[rbx + rdi - 1], 47
        je minizip_LBB3_32
        dec rdi
        jmp minizip_LBB3_30
minizip_LBB3_36:
        xor edi, edi
        cmp r14d, ecx
        setg dil
        lea r8d, [rdx + r14]
        add r8d, edi
        cmp r8d, 4095
        jg minizip_LBB3_4
        test rdi, rdi
        je minizip_LBB3_39
        inc r14d
        mov byte[rbx + rsi], 47
        mov esi, r14d
minizip_LBB3_39:
        movsxd rdi, esi
        add rdi, rbx
        xor r8d, r8d
minizip_LBB3_40:
        cmp edx, r8d
        je minizip_LBB3_42
        mov r9b, byte[rax + r8]
        mov byte[rdi + r8], r9b
        inc r8
        jmp minizip_LBB3_40
minizip_LBB3_42:
        add esi, r8d
        mov r14d, esi
minizip_LBB3_34:
        add rax, rdx
        mov r15, rax
        jmp minizip_LBB3_16
minizip_LBB3_32:
        mov r14d, edi
minizip_LBB3_33:
        xor esi, esi
        cmp rdi, rcx
        setg sil
        sub r14d, esi
        jmp minizip_LBB3_34
minizip_LBB3_43:
        movsxd rax, r14d
        mov byte[rbx + rax], 0
minizip_LBB3_44:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
minizip_LBB3_7:
        xor r14d, r14d
        push 10
        pop rdi
        push 75
        pop rsi
        mov ecx, 4096
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        lea rcx, [rax - 2]
        cmp rcx, 4094
        ja minizip_LBB3_44
        dec eax
        jmp minizip_LBB3_9
minizip_LBB3_4:
        xor r14d, r14d
        jmp minizip_LBB3_44
copy:
        push rbp
        mov rbp, rsp
        xor eax, eax
minizip_LBB4_1:
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        test cl, cl
        jne minizip_LBB4_1
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
minizip_LBB5_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne minizip_LBB5_1
        pop rbp
        ret
next_arg:
        push rbp
        mov rbp, rsp
        mov r8, qword[rdi]
minizip_LBB6_1:
        movzx eax, byte[r8]
        cmp eax, 32
        je minizip_LBB6_3
        cmp eax, 9
        jne minizip_LBB6_4
minizip_LBB6_3:
        inc r8
        jmp minizip_LBB6_1
minizip_LBB6_4:
        mov qword[rdi], r8
        mov al, byte[r8]
        test al, al
        je minizip_LBB6_5
        mov rcx, qword[rsi]
        xor r9d, r9d
        cmp al, 34
        sete r9b
        xor r10d, r10d
        cmp al, 45
        sete r10b
        mov dword[rdx], r10d
        lea rdx, [r8 + r9]
        add r9, r8
        inc r9
minizip_LBB6_7:
        movzx r8d, byte[rdx]
        test r8d, r8d
        je minizip_LBB6_13
        cmp r8d, 34
        je minizip_LBB6_13
        cmp al, 34
        je minizip_LBB6_12
        cmp r8d, 9
        je minizip_LBB6_17
        cmp r8d, 32
        je minizip_LBB6_17
minizip_LBB6_12:
        inc rdx
        mov r10, qword[rsi]
        lea r11, [r10 + 1]
        mov qword[rsi], r11
        mov byte[r10], r8b
        inc r9
        jmp minizip_LBB6_7
minizip_LBB6_13:
        mov r10, qword[rsi]
        cmp rcx, r10
        je minizip_LBB6_5
        cmp al, 34
        jne minizip_LBB6_18
        cmp r8b, 34
        jne minizip_LBB6_5
        mov r8b, byte[rdx + 1]
        mov rdx, r9
        jmp minizip_LBB6_18
minizip_LBB6_17:
        mov r10, qword[rsi]
        cmp rcx, r10
        je minizip_LBB6_5
minizip_LBB6_18:
        xor eax, eax
        cmp r8b, 32
        ja minizip_LBB6_21
        movzx r8d, r8b
        mov r9, 4294967809
        bt r9, r8
        jae minizip_LBB6_21
        lea rax, [r10 + 1]
        mov qword[rsi], rax
        mov byte[r10], 0
        mov qword[rdi], rdx
        mov rax, rcx
        jmp minizip_LBB6_21
minizip_LBB6_5:
        xor eax, eax
minizip_LBB6_21:
        pop rbp
        ret
seek:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rax, rdi
        mov ebx, esi
        push 7
        pop rdi
        mov rsi, rax
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor ecx, ecx
        cmp rax, rbx
        sete cl
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop rbp
        ret
read:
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
        mov r15, rdi
        push 5
        pop r12
minizip_LBB8_1:
        test ebx, ebx
        je minizip_LBB8_2
        mov ecx, ebx
        xor r13d, r13d
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        xor r8d, r8d
        call native_call
        add r14, rax
        sub ebx, eax
        test rax, rax
        jg minizip_LBB8_1
        jmp minizip_LBB8_4
minizip_LBB8_2:
        push 1
        pop rax
        mov r13d, eax
minizip_LBB8_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
little:
        push rbp
        mov rbp, rsp
        mov edx, esi
        shl rdx, 3
        xor ecx, ecx
        xor eax, eax
minizip_LBB9_1:
        cmp rdx, rcx
        je minizip_LBB9_2
        movzx esi, byte[rdi]
        shl esi, cl
        or eax, esi
        add rcx, 8
        inc rdi
        jmp minizip_LBB9_1
minizip_LBB9_2:
        pop rbp
        ret
write:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        push 1
        pop r15
        test esi, esi
        je minizip_LBB10_4
        mov ebx, esi
        mov eax, dword[position]
        not eax
        xor r14d, r14d
        cmp esi, eax
        jae minizip_LBB10_5
        mov rdx, rdi
        mov ecx, ebx
        xor r14d, r14d
        push 11
        pop rdi
        push 7
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jne minizip_LBB10_5
        add dword[position], ebx
minizip_LBB10_4:
        mov r14d, r15d
minizip_LBB10_5:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
clean_header:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [header]
minizip_LBB11_1:
        cmp rax, 46
        je minizip_LBB11_2
        mov byte[rax + rcx], 0
        inc rax
        jmp minizip_LBB11_1
minizip_LBB11_2:
        pop rbp
        ret
put:
        push rbp
        mov rbp, rsp
        mov ecx, edi
        mov eax, edx
        shl rax, 3
        lea rdx, [header]
        add rdx, rcx
        xor ecx, ecx
minizip_LBB12_1:
        cmp rax, rcx
        je minizip_LBB12_2
        mov edi, esi
        shr edi, cl
        mov byte[rdx], dil
        add rcx, 8
        inc rdx
        jmp minizip_LBB12_1
minizip_LBB12_2:
        pop rbp
        ret
payload:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14, rdi
        cmp qword[password], 0
        je minizip_LBB13_4
        mov r15d, ebx
        xor r12d, r12d
minizip_LBB13_2:
        cmp r15, r12
        je minizip_LBB13_4
        mov eax, dword[keys.2]
        mov ecx, eax
        and ecx, 65533
        or eax, 2
        movzx edi, byte[r14 + r12]
        xor ecx, 3
        imul ecx, eax
        shr ecx, 8
        xor ecx, edi
        mov byte[r14 + r12], cl
        call key_step
        inc r12
        jmp minizip_LBB13_2
minizip_LBB13_4:
        mov rdi, r14
        mov esi, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp write
key_step:
        push rbp
        mov rbp, rsp
        mov eax, dword[keys.0]
        xor edi, eax
        shr eax, 8
        mov ecx, 255
        and edi, ecx
        lea rdx, [crc_table]
        xor eax, dword[rdx + 4*rdi]
        mov dword[keys.0], eax
        and eax, ecx
        add eax, dword[keys.1]
        imul eax, eax, 134775813
        inc eax
        mov dword[keys.1], eax
        mov esi, dword[keys.2]
        shr eax, 24
        mov edi, esi
        shr edi, 8
        and esi, ecx
        xor esi, eax
        xor edi, dword[rdx + 4*rsi]
        mov dword[keys.2], edi
        pop rbp
        ret
bits_put:
        push rbp
        mov rbp, rsp
        mov ecx, dword[bit_count]
        shl edi, cl
        or edi, dword[bits]
        mov dword[bits], edi
        add esi, ecx
        mov ecx, dword[coded]
        lea rax, [encoded]
minizip_LBB15_1:
        cmp esi, 8
        jb minizip_LBB15_3
        mov edx, ecx
        inc ecx
        mov dword[coded], ecx
        mov byte[rdx + rax], dil
        shr edi, 8
        mov dword[bits], edi
        add esi, -8
        jmp minizip_LBB15_1
minizip_LBB15_3:
        mov dword[bit_count], esi
        pop rbp
        ret
insert:
        push rbp
        mov rbp, rsp
        sub esi, edi
        cmp esi, 3
        jge minizip_LBB16_2
        push -1
        pop rax
        jmp minizip_LBB16_3
minizip_LBB16_2:
        movsxd rcx, edi
        lea rax, [input]
        movzx edx, byte[rcx + rax]
        imul edx, edx, 251
        movzx esi, byte[rcx + rax + 1]
        add esi, edx
        imul edx, esi, 251
        movzx esi, byte[rcx + rax + 2]
        add esi, edx
        and esi, 8191
        lea rdx, [head]
        mov eax, dword[rdx + 4*rsi]
        lea r8, [previous]
        mov dword[r8 + 4*rcx], eax
        mov dword[rdx + 4*rsi], edi
minizip_LBB16_3:
        pop rbp
        ret
literal:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp edi, 143
        ja minizip_LBB17_3
        add edi, 48
minizip_LBB17_2:
        push 8
        jmp minizip_LBB17_7
minizip_LBB17_3:
        cmp edi, 255
        ja minizip_LBB17_5
        or edi, 256
        push 9
        jmp minizip_LBB17_7
minizip_LBB17_5:
        cmp edi, 279
        ja minizip_LBB17_9
        add edi, -256
        push 7
minizip_LBB17_7:
        pop rbx
        mov esi, ebx
        call reverse
        mov edi, eax
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp bits_put
minizip_LBB17_9:
        add edi, -88
        jmp minizip_LBB17_2
reverse:
        push rbp
        mov rbp, rsp
        xor eax, eax
minizip_LBB18_1:
        sub esi, 1
        jb minizip_LBB18_3
        mov ecx, edi
        and ecx, 1
        lea eax, [rcx + 2*rax]
        shr edi, 1
        jmp minizip_LBB18_1
minizip_LBB18_3:
        pop rbp
        ret
minizip_L_str:
        db 85,115,97,103,101,58,32,109,105,110,105,122,105,112,32,91,45,111,124,45,97,93,32,91,45,48,32,116,111,32,45,57,93,32,91,45,112,32,112,97,115,115,119,111,114,100,93,32,102,105,108,101,46,122,105,112,32,91,102,105,108,101,115,46,46,46,93,10,0
minizip_L_str_1:
        db 77,105,110,105,90,105,112,58,32,105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,97,114,99,104,105,118,101,46,10,0
minizip_L_str_2:
        db 77,105,110,105,90,105,112,58,32,99,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,97,114,99,104,105,118,101,46,10,0
minizip_L_str_3:
        db 77,105,110,105,90,105,112,58,32,99,111,117,108,100,32,110,111,116,32,99,111,112,121,32,116,104,101,32,111,108,100,32,97,114,99,104,105,118,101,32,100,97,116,97,46,10,0
minizip_L_str_4:
        db 77,105,110,105,90,105,112,58,32,105,110,118,97,108,105,100,32,105,110,112,117,116,32,112,97,116,104,46,10,0
minizip_L_str_5:
        db 77,105,110,105,90,105,112,58,32,99,111,117,108,100,32,110,111,116,32,97,114,99,104,105,118,101,32,0
minizip_L_str_6:
        db 46,10,0
minizip_L_str_7:
        db 77,105,110,105,90,105,112,58,32,99,111,117,108,100,32,110,111,116,32,119,114,105,116,101,32,116,104,101,32,99,101,110,116,114,97,108,32,100,105,114,101,99,116,111,114,121,46,10,0
minizip_L_str_8:
        db 77,105,110,105,90,105,112,58,32,97,114,99,104,105,118,101,32,119,114,105,116,116,101,110,46,10,0
minizip_L_str_9:
        db 77,105,110,105,90,105,112,58,32,99,111,117,108,100,32,110,111,116,32,112,117,98,108,105,115,104,32,116,104,101,32,97,114,99,104,105,118,101,46,10,0
minizip_L__const_launch_prefix:
        db 45,45,101,120,101,99,32,34,0
minizip_L_str_10:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
minizip_L_str_11:
        db 46,122,105,112,0
minizip_L_str_12:
        db 65,114,99,104,105,118,101,32,101,120,105,115,116,115,46,32,79,118,101,114,119,114,105,116,101,32,91,121,93,44,32,99,97,110,99,101,108,32,91,110,93,44,32,97,112,112,101,110,100,32,91,97,93,63,32,0
minizip_L_str_13:
        db 10,0
        align 16
match.lengths:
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
match.distances:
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
virtual at ZIP_BSS
        align 16
text:
        rb 4096
        align 16
archive:
        rb 4096
        align 4
mode:
        rb 4
        align 4
random_state:
        rb 4
        align 4
old_offset:
        rb 4
        align 4
count:
        rb 4
        align 16
input_path:
        rb 4096
        align 16
members:
        rb 65536
        align 4
level:
        rb 4
        align 8
password:
        rb 8
        align 16
tail:
        rb 65557
        align 16
header:
        rb 46
        align 4
old_bytes:
        rb 4
        align 4
old_count:
        rb 4
        align 4
comment_at:
        rb 4
        align 4
comment_bytes:
        rb 4
        align 16
crc_table:
        rb 1024
        align 16
input:
        rb 32768
        align 4
position:
        rb 4
        align 4
bit_count:
        rb 4
        align 4
bits:
        rb 4
        align 16
encoded:
        rb 65536
        align 4
keys.0:
        rb 4
        align 4
keys.1:
        rb 4
        align 4
keys.2:
        rb 4
        align 4
coded:
        rb 4
        align 16
head:
        rb 32768
        align 16
previous:
        rb 131072
assert $ <= 0x1007ef000
end virtual
