; Generated native x86-64 assembly.
minizip_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov r15, rdi
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r14, [text]
        push 1
        pop rbx
        cmp rax, 1
        jne minizip_LBB0_20
        xor r13d, r13d
        mov eax, 4294967294
        mov rcx, 4294967809
        xor edx, edx
        lea r11, [args]
minizip_LBB0_2:
        mov dil, byte[r15]
        test dil, dil
        je minizip_LBB0_22
        lea rsi, [r15 + 1]
minizip_LBB0_4:
        cmp dil, 9
        je minizip_LBB0_6
        movzx r8d, dil
        cmp r8d, 32
        jne minizip_LBB0_7
minizip_LBB0_6:
        mov dil, byte[r15 + 1]
        inc r15
        inc rsi
        jmp minizip_LBB0_4
minizip_LBB0_7:
        test r8d, r8d
        je minizip_LBB0_22
        cmp r13, 256
        je minizip_LBB0_69
        xor r9d, r9d
        cmp dil, 34
        sete r9b
        add r15, r9
        mov r8, rdx
        shl r8, 32
        movsxd rdx, edx
        lea r10, [r14 + rdx]
        mov qword[r11 + 8*r13], r10
        inc r13
        add rsi, r9
minizip_LBB0_10:
        movzx r9d, byte[r15]
        test r9d, r9d
        je minizip_LBB0_16
        cmp dil, 34
        jne minizip_LBB0_13
        cmp r9b, 34
        jne minizip_LBB0_15
        jmp minizip_LBB0_17
minizip_LBB0_13:
        cmp r9d, 9
        je minizip_LBB0_19
        cmp r9d, 32
        je minizip_LBB0_19
minizip_LBB0_15:
        inc r15
        mov byte[rdx + r14], r9b
        inc rdx
        add r8, rax
        add r8, 2
        inc rsi
        jmp minizip_LBB0_10
minizip_LBB0_16:
        cmp dil, 34
        jne minizip_LBB0_19
        jmp minizip_LBB0_69
minizip_LBB0_17:
        movzx edi, byte[r15 + 1]
        cmp rdi, 32
        ja minizip_LBB0_69
        bt rcx, rdi
        mov r15, rsi
        jae minizip_LBB0_69
minizip_LBB0_19:
        inc rdx
        sar r8, 32
        mov byte[r8 + r14], 0
        jmp minizip_LBB0_2
minizip_LBB0_20:
        lea rdi, [minizip_L_str_9]
        call length
        mov r12d, eax
        mov rdi, r15
        call length
        mov ecx, 4096
        sub ecx, r12d
        cmp eax, ecx
        jge minizip_LBB0_72
        lea rsi, [minizip_L_str_9]
        mov rdi, r14
        call copy
        movsxd rdi, r12d
        add rdi, r14
        mov rsi, r15
        call copy
        lea rdx, [minizip_L_str_10]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, r14
        xor r8d, r8d
        call native_call
        mov rbx, rax
        shr rbx, 63
        jmp minizip_LBB0_72
minizip_LBB0_22:
        mov dword[level], 6
        xor r15d, r15d
        mov ebx, dword[count]
        push 1
        pop r14
        lea rax, [members]
        mov qword[rbp - 144], rax
minizip_LBB0_23:
        cmp r15d, r13d
        jge minizip_LBB0_59
        movsxd rax, r15d
        lea rcx, [args]
        mov r12, qword[rcx + 8*rax]
        mov al, byte[r12]
        cmp al, 45
        jne minizip_LBB0_37
        mov al, byte[r12 + 1]
        test al, al
        je minizip_LBB0_39
        add r12, 2
minizip_LBB0_27:
        cmp al, 65
        je minizip_LBB0_35
        movzx ecx, al
        cmp ecx, 79
        je minizip_LBB0_34
        cmp ecx, 97
        je minizip_LBB0_35
        cmp ecx, 111
        je minizip_LBB0_34
        test ecx, ecx
        je minizip_LBB0_58
        add al, -48
        cmp al, 9
        ja minizip_LBB0_53
        movzx eax, al
        mov dword[level], eax
        jmp minizip_LBB0_36
minizip_LBB0_34:
        mov dword[mode], 1
        jmp minizip_LBB0_36
minizip_LBB0_35:
        mov dword[mode], 2
minizip_LBB0_36:
        mov al, byte[r12]
        inc r12
        jmp minizip_LBB0_27
minizip_LBB0_37:
        cmp byte[archive], 0
        je minizip_LBB0_42
        test al, al
        je minizip_LBB0_69
        jmp minizip_LBB0_40
minizip_LBB0_39:
        cmp byte[archive], 0
        je minizip_LBB0_43
minizip_LBB0_40:
        mov rdi, r12
        call length
        cmp eax, 4094
        jg minizip_LBB0_69
        movsxd rax, ebx
        lea ecx, [rbx + 1]
        mov dword[count], ecx
        shl rax, 5
        lea rdx, [members]
        mov qword[rax + rdx], r12
        mov ebx, ecx
        jmp minizip_LBB0_58
minizip_LBB0_42:
        test al, al
        je minizip_LBB0_69
minizip_LBB0_43:
        mov rdi, r12
        call length
        cmp eax, 4090
        jg minizip_LBB0_69
        lea rdi, [archive]
        mov rsi, r12
        call native_path
        xor eax, eax
minizip_LBB0_45:
        movzx ecx, byte[r12]
        cmp ecx, 46
        je minizip_LBB0_49
        mov edx, 0
        cmp ecx, 47
        je minizip_LBB0_50
        test ecx, ecx
        je minizip_LBB0_51
        mov edx, eax
        jmp minizip_LBB0_50
minizip_LBB0_49:
        mov edx, r14d
minizip_LBB0_50:
        inc r12
        mov eax, edx
        jmp minizip_LBB0_45
minizip_LBB0_51:
        test eax, eax
        jne minizip_LBB0_58
        lea r12, [archive]
        mov rdi, r12
        call length
        movsxd rdi, eax
        add rdi, r12
        lea rsi, [minizip_L_str_11]
        call copy
        jmp minizip_LBB0_58
minizip_LBB0_53:
        or ecx, 32
        cmp ecx, 112
        jne minizip_LBB0_69
        cmp byte[r12], 0
        jne minizip_LBB0_69
        inc r15d
        cmp r15d, r13d
        je minizip_LBB0_69
        movsxd rax, r15d
        lea rcx, [args]
        mov rax, qword[rcx + 8*rax]
        cmp byte[rax], 0
        je minizip_LBB0_69
        mov qword[password], rax
minizip_LBB0_58:
        inc r15d
        jmp minizip_LBB0_23
minizip_LBB0_59:
        cmp byte[archive], 0
        je minizip_LBB0_69
        lea rsi, [archive]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        mov eax, dword[mode]
        cmp eax, 1
        setne r13b
        test rbx, rbx
        sets r14b
        setns cl
        test eax, eax
        sete dl
        and dl, cl
        cmp dl, 1
        jne minizip_LBB0_77
        mov byte[rbp - 68], r14b
        mov r12, rbx
        lea rdi, [minizip_L_str_12]
        call console
        push 14
        pop rbx
        lea r14, [rbp - 160]
        push 1
        pop r15
minizip_LBB0_62:
        mov rdi, rbx
        xor esi, esi
        mov rdx, r14
        mov rcx, r15
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne minizip_LBB0_68
        movzx eax, byte[rbp - 160]
        mov ecx, eax
        and ecx, -33
        cmp ecx, 65
        je minizip_LBB0_73
        cmp ecx, 89
        je minizip_LBB0_74
        cmp eax, 27
        je minizip_LBB0_68
        cmp eax, 78
        je minizip_LBB0_68
        cmp eax, 110
        jne minizip_LBB0_62
minizip_LBB0_68:
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp minizip_LBB0_71
minizip_LBB0_69:
        lea rdi, [minizip_L_str]
minizip_LBB0_70:
        call console
minizip_LBB0_71:
        push 1
        pop rbx
minizip_LBB0_72:
        mov eax, ebx
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
minizip_LBB0_73:
        push 2
        jmp minizip_LBB0_75
minizip_LBB0_74:
        push 1
minizip_LBB0_75:
        pop rax
        mov dword[mode], eax
        lea rdi, [minizip_L_str_13]
        call console
        mov eax, dword[mode]
        mov rbx, r12
        mov r14b, byte[rbp - 68]
minizip_LBB0_77:
        test rbx, rbx
        js minizip_LBB0_80
        cmp eax, 2
        je minizip_LBB0_80
        mov qword[rbp - 80], 0
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push -1
        pop rbx
        jmp minizip_LBB0_90
minizip_LBB0_80:
        test rbx, rbx
        js minizip_LBB0_89
        mov byte[rbp - 68], r14b
        mov byte[rbp - 96], r13b
        push 7
        pop rdi
        push 2
        pop rcx
        mov qword[rbp - 56], rbx
        mov rsi, rbx
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov rdx, -4294967295
        mov qword[rbp - 104], rax
        lea rcx, [rax + rdx]
        or rdx, 22
        cmp rcx, rdx
        jb minizip_LBB0_234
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
        je minizip_LBB0_234
        lea r15, [tail]
        mov rdi, qword[rbp - 56]
        mov rsi, r15
        mov rdx, qword[rbp - 64]
        call read
        test eax, eax
        je minizip_LBB0_234
        xor ebx, ebx
        push -22
        pop r14
        push 4
        pop r12
minizip_LBB0_85:
        mov rax, qword[rbp - 64]
        add eax, r14d
        js minizip_LBB0_234
        mov r13d, eax
        add r13, r15
        mov rdi, r13
        mov esi, r12d
        call little
        cmp eax, 101010256
        jne minizip_LBB0_88
        lea rdi, [r13 + 20]
        push 2
        pop rsi
        call little
        cmp ebx, eax
        je minizip_LBB0_215
minizip_LBB0_88:
        inc ebx
        dec r14d
        jmp minizip_LBB0_85
minizip_LBB0_89:
        mov qword[rbp - 80], 0
minizip_LBB0_90:
        and r14b, r13b
        movzx ecx, r14b
        lea rdx, [archive]
        push 11
        pop rdi
        push 6
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        lea r12, [members]
        je minizip_LBB0_94
        cmp byte[rbp - 80], 0
        je minizip_LBB0_93
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
minizip_LBB0_93:
        lea rdi, [minizip_L_str_2]
        jmp minizip_LBB0_70
minizip_LBB0_94:
        push -1
        pop rax
        mov qword[rbp - 128], rax
        xor eax, eax
        push 8
        pop rcx
        lea r13, [crc_table]
minizip_LBB0_95:
        cmp rax, 256
        je minizip_LBB0_100
        mov esi, ecx
        mov edx, eax
minizip_LBB0_97:
        sub esi, 1
        jb minizip_LBB0_99
        mov edi, edx
        shr edi, 1
        and edx, 1
        neg edx
        and edx, -306674912
        xor edx, edi
        jmp minizip_LBB0_97
minizip_LBB0_99:
        mov dword[r13 + 4*rax], edx
        inc rax
        jmp minizip_LBB0_95
minizip_LBB0_100:
        call zip_seed
        mov dword[random_state], eax
        push 1
        pop rax
        test rbx, rbx
        js minizip_LBB0_102
        mov edx, dword[old_offset]
        mov rdi, rbx
        xor esi, esi
        call transfer
minizip_LBB0_102:
        mov qword[rbp - 56], rbx
        lea r15, [minizip_L_str_3]
        xor edx, edx
        lea rbx, [input]
minizip_LBB0_103:
        movsxd rcx, dword[count]
        cmp rdx, rcx
        jge minizip_LBB0_196
        test eax, eax
        je minizip_LBB0_196
        mov qword[rbp - 104], rdx
        shl rdx, 5
        mov r14, rdx
        mov rsi, qword[rdx + r12]
        lea r12, [input_path]
        mov rdi, r12
        call native_path
        push 4
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js minizip_LBB0_194
        mov r12, rax
        mov qword[rbp - 88], r15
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
        cmp rcx, rax
        ja minizip_LBB0_193
        mov rdi, r12
        xor esi, esi
        mov qword[rbp - 96], rcx
        call seek
        mov r8, qword[rbp - 96]
        test eax, eax
        je minizip_LBB0_193
        lea rax, [members]
        add r14, rax
        mov qword[rbp - 112], r14
        mov rsi, qword[r14]
        cmp byte[rsi], 0
        je minizip_LBB0_110
        xor eax, eax
        cmp byte[rsi + 1], 58
        sete al
        lea rsi, [rsi + 2*rax]
minizip_LBB0_110:
        lea r15, [rsi - 1]
        lea rdi, [rsi + 1]
minizip_LBB0_111:
        mov rax, rdi
        mov ecx, esi
        mov dl, byte[r15 + 1]
        inc r15
        inc rdi
        lea esi, [rcx + 1]
        cmp dl, 47
        je minizip_LBB0_111
        jmp minizip_LBB0_113
minizip_LBB0_112:
        mov dl, byte[r15 + 2]
        add r15, 2
        add rax, 2
        add ecx, 2
minizip_LBB0_113:
        cmp dl, 46
        jne minizip_LBB0_115
        cmp byte[r15 + 1], 47
        je minizip_LBB0_112
minizip_LBB0_115:
        mov rsi, r15
minizip_LBB0_116:
        test dl, dl
        je minizip_LBB0_120
        movzx edi, dl
        cmp edi, 47
        je minizip_LBB0_120
        cmp edi, 58
        je minizip_LBB0_193
        cmp edi, 92
        je minizip_LBB0_193
        jmp minizip_LBB0_127
minizip_LBB0_120:
        mov edi, ecx
        sub edi, esi
        cmp edi, 1
        je minizip_LBB0_125
        cmp edi, 2
        je minizip_LBB0_123
        test edi, edi
        je minizip_LBB0_193
        jmp minizip_LBB0_126
minizip_LBB0_123:
        cmp byte[rsi], 46
        jne minizip_LBB0_126
        cmp byte[rsi + 1], 46
        je minizip_LBB0_193
        jmp minizip_LBB0_126
minizip_LBB0_125:
        cmp byte[rsi], 46
        je minizip_LBB0_193
minizip_LBB0_126:
        mov rsi, rax
        test dl, dl
        je minizip_LBB0_128
minizip_LBB0_127:
        mov dl, byte[rax]
        inc rax
        inc ecx
        jmp minizip_LBB0_116
minizip_LBB0_128:
        mov r14, qword[rbp - 112]
        mov qword[r14], r15
        mov eax, dword[position]
        cmp qword[password], 1
        mov dword[r14 + 20], eax
        mov ax, 2056
        sbb ax, -1
        mov dword[r14 + 8], r8d
        xor ecx, ecx
        cmp dword[level], 0
        mov word[r14 + 28], ax
        setne cl
        shl ecx, 3
        mov word[r14 + 30], cx
        push 11
        pop rdi
        push 13
        pop rsi
        lea rdx, [input_path]
        lea rcx, [rbp - 160]
        xor r8d, r8d
        call native_call
        test rax, rax
        je minizip_LBB0_130
        mov eax, dword[r14 + 24]
        jmp minizip_LBB0_131
minizip_LBB0_130:
        mov eax, dword[rbp - 148]
        mov dword[r14 + 24], eax
minizip_LBB0_131:
        mov qword[rbp - 120], r12
        cmp eax, 65535
        ja minizip_LBB0_133
        mov dword[r14 + 24], 2162688
minizip_LBB0_133:
        mov rdi, r15
        call length
        mov dword[rbp - 64], eax
        call clean_header
        xor edi, edi
        mov esi, 67324752
        push 4
        pop r14
        mov edx, r14d
        call put
        mov edi, r14d
        push 20
        pop rsi
        push 2
        pop r12
        mov edx, r12d
        call put
        mov r14, qword[rbp - 112]
        movzx esi, word[r14 + 28]
        push 6
        pop rdi
        mov edx, r12d
        call put
        movzx esi, word[r14 + 30]
        push 8
        pop rdi
        mov edx, r12d
        call put
        mov esi, dword[r14 + 24]
        push 10
        pop rdi
        push 4
        pop rdx
        mov r14d, dword[rbp - 64]
        call put
        push 26
        pop rdi
        mov esi, r14d
        mov edx, r12d
        call put
        lea rdi, [header]
        push 30
        pop rsi
        call write
        test eax, eax
        je minizip_LBB0_192
        mov rdi, r15
        mov esi, r14d
        call write
        test eax, eax
        je minizip_LBB0_192
        mov eax, dword[position]
        mov dword[rbp - 132], eax
        mov r14, qword[password]
        test r14, r14
        je minizip_LBB0_143
        mov rax, qword[rbp - 112]
        mov r15d, dword[rax + 24]
        mov dword[keys.0], 305419896
        mov dword[keys.1], 591751049
        mov dword[keys.2], 878082192
minizip_LBB0_137:
        mov al, byte[r14]
        test al, al
        je minizip_LBB0_139
        movzx edi, al
        call key_step
        inc r14
        jmp minizip_LBB0_137
minizip_LBB0_139:
        mov ecx, dword[random_state]
        xor eax, eax
minizip_LBB0_140:
        cmp rax, 11
        je minizip_LBB0_142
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
        mov byte[rbp + rax - 172], dl
        inc rax
        jmp minizip_LBB0_140
minizip_LBB0_142:
        mov dword[random_state], ecx
        mov eax, r15d
        mov byte[rbp - 161], ah
        lea rdi, [rbp - 172]
        push 12
        pop rsi
        call payload
        test eax, eax
        je minizip_LBB0_192
minizip_LBB0_143:
        and dword[bit_count], 0
        and dword[bits], 0
        push -1
        pop r15
        mov rcx, qword[rbp - 96]
minizip_LBB0_144:
        mov eax, 32768
        cmp ecx, eax
        mov r12d, 32768
        mov r14, rcx
        cmovb r12d, ecx
        mov rdi, qword[rbp - 120]
        mov rsi, rbx
        mov edx, r12d
        call read
        test eax, eax
        je minizip_LBB0_192
        mov dword[rbp - 64], r12d
        mov eax, r12d
        xor ecx, ecx
        mov rdi, r14
minizip_LBB0_146:
        cmp rax, rcx
        je minizip_LBB0_148
        mov edx, r15d
        shr edx, 8
        xor r15b, byte[rcx + rbx]
        movzx esi, r15b
        xor edx, dword[r13 + 4*rsi]
        inc rcx
        mov r15d, edx
        jmp minizip_LBB0_146
minizip_LBB0_148:
        mov dword[rbp - 44], r15d
        mov r12d, dword[rbp - 64]
        sub edi, r12d
        mov r15d, dword[level]
        test r15d, r15d
        mov qword[rbp - 96], rdi
        je minizip_LBB0_188
        and dword[coded], 0
        xor eax, eax
        lea rcx, [head]
minizip_LBB0_150:
        cmp rax, 32768
        je minizip_LBB0_152
        or dword[rax + rcx], -1
        add rax, 4
        jmp minizip_LBB0_150
minizip_LBB0_152:
        xor r14d, r14d
        cmp edi, 1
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
minizip_LBB0_153:
        mov r15d, r12d
        sub r15d, r14d
        jle minizip_LBB0_185
        mov eax, 258
        cmp r15d, eax
        cmovge r15d, eax
        mov edi, r14d
        mov esi, r12d
        call insert
        movsxd rcx, r14d
        xor r12d, r12d
        test r15d, r15d
        mov edx, 0
        cmovg edx, r15d
        push 2
        pop r13
        mov esi, dword[rbp - 68]
        lea r11, [previous]
minizip_LBB0_155:
        test eax, eax
        js minizip_LBB0_166
        sub esi, 1
        jb minizip_LBB0_166
        mov edi, eax
        xor r8d, r8d
minizip_LBB0_158:
        cmp rdx, r8
        je minizip_LBB0_161
        lea r9, [rdi + r8]
        mov r9b, byte[rbx + r9]
        lea r10, [rcx + r8]
        cmp r9b, byte[rbx + r10]
        jne minizip_LBB0_162
        inc r8
        jmp minizip_LBB0_158
minizip_LBB0_161:
        mov r8d, edx
minizip_LBB0_162:
        cmp r8d, r13d
        jbe minizip_LBB0_164
        mov r12d, r14d
        sub r12d, eax
        mov r13d, r8d
        cmp r8d, r15d
        je minizip_LBB0_165
minizip_LBB0_164:
        mov eax, dword[r11 + 4*rdi]
        jmp minizip_LBB0_155
minizip_LBB0_165:
        mov r13d, r15d
minizip_LBB0_166:
        test r12d, r12d
        je minizip_LBB0_171
        xor r15d, r15d
        lea rcx, [match.lengths]
minizip_LBB0_168:
        cmp r15, 28
        je minizip_LBB0_172
        movzx eax, word[rcx + 2*r15 + 2]
        inc r15
        cmp r13d, eax
        jae minizip_LBB0_168
        dec r15d
        jmp minizip_LBB0_173
minizip_LBB0_171:
        inc r14d
        movzx edi, byte[rcx + rbx]
        call literal
        mov r12d, dword[rbp - 64]
        jmp minizip_LBB0_153
minizip_LBB0_172:
        push 28
        pop rax
        mov r15d, eax
minizip_LBB0_173:
        lea edi, [r15 + 257]
        call literal
        lea eax, [r15 - 8]
        cmp eax, 19
        ja minizip_LBB0_175
        mov eax, r15d
        lea rcx, [match.lengths]
        movzx eax, word[rcx + 2*rax]
        mov edi, r13d
        sub edi, eax
        add r15d, -4
        shr r15d, 2
        mov esi, r15d
        call bits_put
minizip_LBB0_175:
        xor r15d, r15d
        lea rcx, [match.distances]
minizip_LBB0_176:
        cmp r15, 29
        je minizip_LBB0_179
        movzx eax, word[rcx + 2*r15 + 2]
        inc r15
        cmp r12d, eax
        jae minizip_LBB0_176
        dec r15d
        jmp minizip_LBB0_180
minizip_LBB0_179:
        push 29
        pop rax
        mov r15d, eax
minizip_LBB0_180:
        mov edi, r15d
        push 5
        pop rsi
        call reverse
        mov edi, eax
        push 5
        pop rsi
        call bits_put
        cmp r15d, 4
        jb minizip_LBB0_182
        mov eax, r15d
        lea rcx, [match.distances]
        movzx eax, word[rcx + 2*rax]
        sub r12d, eax
        shr r15d, 1
        dec r15d
        mov edi, r12d
        mov esi, r15d
        call bits_put
minizip_LBB0_182:
        add r13d, r14d
        inc r14d
        mov r12d, dword[rbp - 64]
minizip_LBB0_183:
        cmp r14d, r13d
        jge minizip_LBB0_153
        mov edi, r14d
        mov esi, r12d
        call insert
        inc r14d
        jmp minizip_LBB0_183
minizip_LBB0_185:
        cmp dword[rbp - 96], 0
        sete r14b
        mov edi, 256
        call literal
        mov eax, dword[bit_count]
        test eax, eax
        setne cl
        test r14b, cl
        je minizip_LBB0_187
        push 8
        pop rsi
        sub esi, eax
        xor edi, edi
        call bits_put
minizip_LBB0_187:
        mov esi, dword[coded]
        lea rdi, [encoded]
        call payload
        test eax, eax
        lea r13, [crc_table]
        jmp minizip_LBB0_189
minizip_LBB0_188:
        mov rdi, rbx
        mov esi, r12d
        call payload
        test eax, eax
minizip_LBB0_189:
        mov r15d, dword[rbp - 44]
        je minizip_LBB0_192
        mov rcx, qword[rbp - 96]
        test ecx, ecx
        jne minizip_LBB0_144
        mov r14d, dword[position]
        sub r14d, dword[rbp - 132]
        mov r12, qword[rbp - 112]
        mov dword[r12 + 12], r14d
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
        mov esi, r14d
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
        mov r14d, eax
        push 6
        pop rdi
        mov rsi, qword[rbp - 120]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 1
        pop rax
        test r14d, r14d
        mov r15, qword[rbp - 88]
        je minizip_LBB0_194
        jmp minizip_LBB0_195
minizip_LBB0_192:
        mov r12, qword[rbp - 120]
minizip_LBB0_193:
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
minizip_LBB0_194:
        lea rdi, [minizip_L_str_4]
        call console
        lea rdi, [input_path]
        call console
        xor eax, eax
        lea r15, [minizip_L_str_5]
minizip_LBB0_195:
        mov rdx, qword[rbp - 104]
        inc rdx
        lea r12, [members]
        jmp minizip_LBB0_103
minizip_LBB0_196:
        mov r14b, 1
        test eax, eax
        je minizip_LBB0_206
        mov r14d, dword[position]
        cmp byte[rbp - 80], 0
        mov rbx, qword[rbp - 56]
        je minizip_LBB0_199
        mov esi, dword[old_offset]
        mov edx, dword[old_bytes]
        mov rdi, rbx
        call transfer
        test eax, eax
        je minizip_LBB0_208
minizip_LBB0_199:
        mov dword[rbp - 64], r14d
        push 4
        pop r14
        push 20
        pop r15
        push 2
        pop r12
minizip_LBB0_200:
        movsxd r13, dword[count]
        mov rax, qword[rbp - 128]
        inc rax
        cmp rax, r13
        jge minizip_LBB0_204
        mov qword[rbp - 128], rax
        mov rbx, qword[rbp - 144]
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
        je minizip_LBB0_203
        mov rdi, qword[rbx]
        add rbx, 32
        mov qword[rbp - 144], rbx
        mov esi, r13d
        call write
        test eax, eax
        jne minizip_LBB0_200
minizip_LBB0_203:
        mov rbx, qword[rbp - 56]
        lea r15, [minizip_L_str_6]
minizip_LBB0_231:
        mov r14b, 1
        jmp minizip_LBB0_207
minizip_LBB0_204:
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
        lea r15, [minizip_L_str_6]
        je minizip_LBB0_230
        mov eax, dword[comment_at]
        lea rdi, [tail]
        add rdi, rax
        mov esi, dword[comment_bytes]
        call write
        test eax, eax
        sete r14b
minizip_LBB0_206:
        mov rbx, qword[rbp - 56]
minizip_LBB0_207:
        cmp byte[rbp - 80], 0
        jne minizip_LBB0_209
        jmp minizip_LBB0_210
minizip_LBB0_208:
        lea r15, [minizip_L_str_6]
        mov r14b, 1
minizip_LBB0_209:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
minizip_LBB0_210:
        test r14b, r14b
        jne minizip_LBB0_213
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
        je minizip_LBB0_214
        lea r15, [minizip_L_str_8]
minizip_LBB0_213:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, r15
        jmp minizip_LBB0_70
minizip_LBB0_214:
        lea rdi, [minizip_L_str_7]
        call console
        jmp minizip_LBB0_72
minizip_LBB0_215:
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
        jne minizip_LBB0_234
        add r13, 8
        push 2
        pop rsi
        mov rdi, r13
        call little
        cmp eax, dword[rbp - 44]
        jne minizip_LBB0_234
        mov eax, dword[count]
        add eax, dword[rbp - 44]
        cmp eax, 65534
        ja minizip_LBB0_234
        mov rax, qword[rbp - 104]
        sub eax, ebx
        add eax, -22
        cmp dword[rbp - 88], eax
        ja minizip_LBB0_234
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 128]
        add eax, ecx
        mov rcx, qword[rbp - 104]
        sub ecx, eax
        add ecx, -22
        cmp ecx, ebx
        jne minizip_LBB0_234
        mov rax, qword[rbp - 104]
        sub eax, ebx
        add eax, -22
        mov dword[rbp - 80], eax
        lea r15, [header]
        mov r13d, dword[rbp - 44]
        mov rax, qword[rbp - 88]
        mov ecx, eax
minizip_LBB0_221:
        sub r13d, 1
        jb minizip_LBB0_232
        mov r12d, dword[rbp - 80]
        mov dword[rbp - 120], ecx
        sub r12d, ecx
        cmp r12d, 46
        jb minizip_LBB0_234
        mov rdi, qword[rbp - 56]
        mov esi, dword[rbp - 120]
        call seek
        test eax, eax
        je minizip_LBB0_234
        mov rdi, qword[rbp - 56]
        mov rsi, r15
        push 46
        pop rdx
        call read
        test eax, eax
        je minizip_LBB0_234
        mov rdi, r15
        push 4
        pop rsi
        call little
        cmp eax, 33639248
        jne minizip_LBB0_234
        lea rdi, [header+34]
        push 2
        pop rsi
        call little
        test eax, eax
        jne minizip_LBB0_234
        lea rdi, [header+42]
        push 4
        pop rsi
        call little
        cmp eax, dword[rbp - 88]
        jae minizip_LBB0_234
        lea rdi, [header+28]
        push 2
        pop r14
        mov esi, r14d
        call little
        mov dword[rbp - 112], eax
        lea rdi, [header+30]
        mov esi, r14d
        call little
        mov r14, r15
        mov r15d, eax
        add r15d, dword[rbp - 112]
        lea rdi, [header+32]
        push 2
        pop rsi
        call little
        add eax, r15d
        add eax, 46
        cmp eax, r12d
        ja minizip_LBB0_234
        mov r15, r14
        mov ecx, dword[rbp - 120]
        add ecx, eax
        jmp minizip_LBB0_221
minizip_LBB0_230:
        mov rbx, qword[rbp - 56]
        jmp minizip_LBB0_231
minizip_LBB0_232:
        mov rax, qword[rbp - 104]
        sub eax, ecx
        add eax, -22
        cmp eax, ebx
        jne minizip_LBB0_234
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
        mov rbx, qword[rbp - 56]
        mov r13b, byte[rbp - 96]
        mov r14b, byte[rbp - 68]
        jmp minizip_LBB0_90
minizip_LBB0_234:
        push 6
        pop rdi
        mov rsi, qword[rbp - 56]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [minizip_L_str_1]
        jmp minizip_LBB0_70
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
        movzx eax, byte[rsi]
        test eax, eax
        je minizip_LBB3_4
        cmp eax, 47
        je minizip_LBB3_5
        cmp byte[rsi + 1], 58
        jne minizip_LBB3_4
        cmp byte[rsi + 2], 47
        je minizip_LBB3_5
minizip_LBB3_4:
        mov byte[rdi], 47
        inc rdi
minizip_LBB3_5:
        pop rbp
        jmp copy
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
minizip_LBB4_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne minizip_LBB4_1
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        xor eax, eax
minizip_LBB5_1:
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        test cl, cl
        jne minizip_LBB5_1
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
minizip_LBB7_1:
        test ebx, ebx
        je minizip_LBB7_2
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
        jg minizip_LBB7_1
        jmp minizip_LBB7_4
minizip_LBB7_2:
        push 1
        pop rax
        mov r13d, eax
minizip_LBB7_4:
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
minizip_LBB8_1:
        cmp rdx, rcx
        je minizip_LBB8_2
        movzx esi, byte[rdi]
        shl esi, cl
        or eax, esi
        add rcx, 8
        inc rdi
        jmp minizip_LBB8_1
minizip_LBB8_2:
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
        je minizip_LBB9_4
        mov ebx, esi
        mov eax, dword[position]
        not eax
        xor r14d, r14d
        cmp esi, eax
        jae minizip_LBB9_5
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
        jne minizip_LBB9_5
        add dword[position], ebx
minizip_LBB9_4:
        mov r14d, r15d
minizip_LBB9_5:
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
minizip_LBB10_1:
        cmp rax, 46
        je minizip_LBB10_2
        mov byte[rax + rcx], 0
        inc rax
        jmp minizip_LBB10_1
minizip_LBB10_2:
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
minizip_LBB11_1:
        cmp rax, rcx
        je minizip_LBB11_2
        mov edi, esi
        shr edi, cl
        mov byte[rdx], dil
        add rcx, 8
        inc rdx
        jmp minizip_LBB11_1
minizip_LBB11_2:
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
        je minizip_LBB12_4
        mov r15d, ebx
        xor r12d, r12d
minizip_LBB12_2:
        cmp r15, r12
        je minizip_LBB12_4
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
        jmp minizip_LBB12_2
minizip_LBB12_4:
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
minizip_LBB14_1:
        cmp esi, 8
        jb minizip_LBB14_3
        mov edx, ecx
        inc ecx
        mov dword[coded], ecx
        mov byte[rdx + rax], dil
        shr edi, 8
        mov dword[bits], edi
        add esi, -8
        jmp minizip_LBB14_1
minizip_LBB14_3:
        mov dword[bit_count], esi
        pop rbp
        ret
insert:
        push rbp
        mov rbp, rsp
        sub esi, edi
        cmp esi, 3
        jge minizip_LBB15_2
        push -1
        pop rax
        jmp minizip_LBB15_3
minizip_LBB15_2:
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
minizip_LBB15_3:
        pop rbp
        ret
literal:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp edi, 143
        ja minizip_LBB16_3
        add edi, 48
minizip_LBB16_2:
        push 8
        jmp minizip_LBB16_7
minizip_LBB16_3:
        cmp edi, 255
        ja minizip_LBB16_5
        or edi, 256
        push 9
        jmp minizip_LBB16_7
minizip_LBB16_5:
        cmp edi, 279
        ja minizip_LBB16_9
        add edi, -256
        push 7
minizip_LBB16_7:
        pop rbx
        mov esi, ebx
        call reverse
        mov edi, eax
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp bits_put
minizip_LBB16_9:
        add edi, -88
        jmp minizip_LBB16_2
reverse:
        push rbp
        mov rbp, rsp
        xor eax, eax
minizip_LBB17_1:
        sub esi, 1
        jb minizip_LBB17_3
        mov ecx, edi
        and ecx, 1
        lea eax, [rcx + 2*rax]
        shr edi, 1
        jmp minizip_LBB17_1
minizip_LBB17_3:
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
        db 77,105,110,105,90,105,112,58,32,99,111,117,108,100,32,110,111,116,32,97,114,99,104,105,118,101,32,0
minizip_L_str_5:
        db 46,10,0
minizip_L_str_6:
        db 77,105,110,105,90,105,112,58,32,99,111,117,108,100,32,110,111,116,32,119,114,105,116,101,32,116,104,101,32,99,101,110,116,114,97,108,32,100,105,114,101,99,116,111,114,121,46,10,0
minizip_L_str_7:
        db 77,105,110,105,90,105,112,58,32,97,114,99,104,105,118,101,32,119,114,105,116,116,101,110,46,10,0
minizip_L_str_8:
        db 77,105,110,105,90,105,112,58,32,99,111,117,108,100,32,110,111,116,32,112,117,98,108,105,115,104,32,116,104,101,32,97,114,99,104,105,118,101,46,10,0
minizip_L_str_9:
        db 45,45,101,120,101,99,32,47,80,82,79,71,82,65,77,83,47,77,73,78,73,90,73,80,46,66,73,78,32,0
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
        rb 8192
        align 16
text:
        rb 4096
        align 16
args:
        rb 2048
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
end virtual
