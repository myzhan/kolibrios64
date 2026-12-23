; Generated native x86-64 assembly.
kpm_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 904
        test rdi, rdi
        lea rbx, [kpm_L_str]
        cmovne rbx, rdi
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 1
        pop r14
        cmp rax, 1
        jne kpm_LBB0_3
        mov rdi, rbx
        call length
        cmp eax, 4096
        jl kpm_LBB0_5
kpm_LBB0_2:
        lea rdi, [kpm_L_str_11]
        call write
        jmp kpm_LBB0_36
kpm_LBB0_3:
        lea r12, [launch]
        lea rsi, [kpm_L_str_1]
        mov rdi, r12
        call text
        mov r15, rax
        mov rdi, rbx
        call length
        cdqe
        sub r12, r15
        add r12, 4096
        cmp r12, rax
        jle kpm_LBB0_36
        mov rdi, r15
        mov rsi, rbx
        call text
        lea rdx, [kpm_L_str_2]
        lea rcx, [launch]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        mov r14, rax
        shr r14, 63
        jmp kpm_LBB0_36
kpm_LBB0_5:
        lea r14, [args]
        mov rdi, r14
        mov rsi, rbx
        call text
        mov rdi, r14
        call skip
        mov r14, rax
        mov bl, 1
        mov qword[rbp - 88], 0
        xor ecx, ecx
        mov qword[rbp - 56], 0
        xor r13d, r13d
kpm_LBB0_6:
        mov r15, r13
        mov al, byte[r14]
        test al, al
        je kpm_LBB0_37
        xor ecx, ecx
        cmp al, 34
        sete cl
        mov r13, r14
        add r13, rcx
        xor ecx, ecx
        mov rdi, r13
        mov r8, 4294977024
kpm_LBB0_8:
        movzx edx, byte[rdi]
        test edx, edx
        je kpm_LBB0_14
        cmp al, 34
        jne kpm_LBB0_11
        cmp edx, 34
        jne kpm_LBB0_13
        jmp kpm_LBB0_18
kpm_LBB0_11:
        cmp edx, 32
        ja kpm_LBB0_13
        mov esi, edx
        bt r8, rsi
        jb kpm_LBB0_14
kpm_LBB0_13:
        inc rdi
        dec rcx
        jmp kpm_LBB0_8
kpm_LBB0_14:
        test rcx, rcx
        je kpm_LBB0_34
        cmp al, 34
        jne kpm_LBB0_17
        test edx, edx
        je kpm_LBB0_34
        jmp kpm_LBB0_19
kpm_LBB0_17:
        test edx, edx
        je kpm_LBB0_22
        jmp kpm_LBB0_21
kpm_LBB0_18:
        test rcx, rcx
        je kpm_LBB0_34
kpm_LBB0_19:
        movzx eax, byte[rdi + 1]
        cmp rax, 32
        ja kpm_LBB0_34
        mov rcx, 4294977025
        bt rcx, rax
        jae kpm_LBB0_34
kpm_LBB0_21:
        mov byte[rdi], 0
        inc rdi
kpm_LBB0_22:
        call skip
        mov r14, rax
        xor ecx, ecx
        test bl, 1
        mov bl, 1
        je kpm_LBB0_6
        cmp byte[r13], 45
        jne kpm_LBB0_33
        lea r12, [r13 + 1]
        lea rax, [r13 + 2]
        cmp byte[r13 + 1], 45
        cmove r12, rax
        mov rdi, r12
        lea rsi, [kpm_L_str_3]
        call equal
        test eax, eax
        jne kpm_LBB0_44
        mov rdi, r12
        lea rsi, [kpm_L_str_4]
        call equal
        test eax, eax
        je kpm_LBB0_27
        xor ebx, ebx
        mov cl, 1
        mov r13d, 0
        test r15, r15
        je kpm_LBB0_6
kpm_LBB0_27:
        cmp dword[rbp - 88], 0
        jne kpm_LBB0_34
        mov rdi, r12
        lea rsi, [kpm_L_str_5]
        call equal
        mov bl, 1
        xor ecx, ecx
        push 1
        pop rdx
        mov qword[rbp - 88], rdx
        mov r13, r15
        test eax, eax
        jne kpm_LBB0_6
        mov rdi, r12
        lea rsi, [kpm_L_str_6]
        call equal
        xor ecx, ecx
        push 2
        pop rdx
        mov qword[rbp - 88], rdx
        mov r13, r15
        test eax, eax
        jne kpm_LBB0_6
        mov rdi, r12
        lea rsi, [kpm_L_str_7]
        call equal
        xor ecx, ecx
        push 3
        pop rdx
        mov qword[rbp - 88], rdx
        mov r13, r15
        test eax, eax
        jne kpm_LBB0_6
        mov rdi, r12
        lea rsi, [kpm_L_str_8]
        call equal
        xor ecx, ecx
        push 4
        pop rdx
        mov qword[rbp - 88], rdx
        mov r13, r15
        test eax, eax
        jne kpm_LBB0_6
        mov rdi, r12
        lea rsi, [kpm_L_str_9]
        call equal
        xor ecx, ecx
        push 4
        pop rdx
        mov qword[rbp - 88], rdx
        mov r13, r15
        test eax, eax
        jne kpm_LBB0_6
        jmp kpm_LBB0_34
kpm_LBB0_33:
        xor ecx, ecx
        mov bl, 1
        cmp qword[rbp - 56], 0
        mov qword[rbp - 56], r13
        mov r13, r15
        je kpm_LBB0_6
kpm_LBB0_34:
        lea rdi, [kpm_L_str_11]
kpm_LBB0_35:
        call write
        push 1
        pop r14
kpm_LBB0_36:
        mov eax, r14d
        add rsp, 904
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kpm_LBB0_37:
        mov rdx, qword[rbp - 88]
        test edx, edx
        setne al
        test bl, al
        je kpm_LBB0_40
        cmp edx, 4
        jne kpm_LBB0_41
        lea rdi, [kpm_L_str_10]
        jmp kpm_LBB0_35
kpm_LBB0_40:
        cmp qword[rbp - 56], 0
        setne al
        or cl, al
        test r15, r15
        setne al
        or al, cl
        movzx r14d, al
        and r14d, 1
        jmp kpm_LBB0_2
kpm_LBB0_41:
        mov rbx, rdx
        mov rax, qword[rbp - 56]
        test rax, rax
        lea rsi, [default_path]
        cmovne rsi, rax
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kpm_LBB0_45
        mov r14, rax
        mov qword[rbp - 104], r15
        mov rdi, rax
        call file_length
        cmp rax, 2097152
        jle kpm_LBB0_46
        lea r13, [kpm_L_str_27]
        jmp kpm_LBB0_205
kpm_LBB0_44:
        lea rdi, [kpm_L_str_11]
        call write
        xor r14d, r14d
        jmp kpm_LBB0_36
kpm_LBB0_45:
        lea r13, [kpm_L_str_25]
        jmp kpm_LBB0_263
kpm_LBB0_46:
        mov r12, rax
        lea r13, [kpm_L_str_26]
        test rax, rax
        jle kpm_LBB0_205
        lea rdx, [r12 + 262145]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle kpm_LBB0_202
        mov r15, rax
        mov qword[items], r15
        add r15, 262144
        mov byte[rax + r12 + 262144], 0
        mov rdi, r14
        mov rsi, r15
        mov edx, r12d
        call read_bytes
        test eax, eax
        je kpm_LBB0_204
        mov rdi, r15
        call length
        cdqe
        mov qword[rbp - 144], 0
        cmp r12, rax
        jne kpm_LBB0_203
        and dword[count], 0
        lea rsi, [kpm_L_str_30]
        mov rdi, r15
        call prefix
        mov eax, eax
        lea r13, [rax + 2*rax]
        add r13, r15
        mov rax, qword[items]
        mov qword[rbp - 136], rax
        mov dword[rbp - 76], 0
        mov qword[rbp - 56], 0
kpm_LBB0_51:
        movsxd rax, dword[rbp - 144]
        mov qword[rbp - 64], rax
        shl rax, 6
        add rax, qword[rbp - 136]
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 56]
        cdqe
        mov qword[rbp - 56], rax
kpm_LBB0_52:
        mov rdi, r13
        call skip
        mov r13, rax
        mov qword[rbp - 72], rax
        movzx eax, byte[rax]
        cmp eax, 60
        je kpm_LBB0_58
        test eax, eax
        je kpm_LBB0_268
        cmp qword[rbp - 56], 0
        je kpm_LBB0_199
kpm_LBB0_55:
        test al, al
        je kpm_LBB0_65
        movzx eax, al
        cmp eax, 60
        je kpm_LBB0_65
        mov al, byte[r13 + 1]
        inc r13
        jmp kpm_LBB0_55
kpm_LBB0_58:
        lea r15, [r13 + 1]
        mov qword[rbp - 72], r15
        mov rdi, r15
        lea rsi, [kpm_L_str_31]
        call prefix
        movzx ebx, byte[r13 + 1]
        test eax, eax
        jne kpm_LBB0_60
        cmp ebx, 63
        jne kpm_LBB0_66
kpm_LBB0_60:
        xor eax, eax
        cmp ebx, 33
        sete al
        lea r15, [r15 + 2*rax + 1]
        lea r12, [kpm_L_str_33]
        lea rax, [kpm_L_str_32]
        cmove r12, rax
kpm_LBB0_61:
        mov qword[rbp - 72], r15
        cmp byte[r15], 0
        je kpm_LBB0_199
        mov rdi, r15
        mov rsi, r12
        call prefix
        test eax, eax
        jne kpm_LBB0_64
        inc r15
        jmp kpm_LBB0_61
kpm_LBB0_64:
        xor eax, eax
        cmp ebx, 33
        sete al
        lea r13, [r15 + rax]
        add r13, 2
kpm_LBB0_65:
        mov qword[rbp - 72], r13
        jmp kpm_LBB0_52
kpm_LBB0_66:
        cmp ebx, 47
        jne kpm_LBB0_111
        add r13, 2
        mov qword[rbp - 72], r13
        lea rdi, [rbp - 72]
        call xml_word
        cmp qword[rbp - 56], 0
        je kpm_LBB0_199
        mov r12, rax
        mov ebx, edx
        mov rcx, qword[rbp - 56]
        dec rcx
        mov rax, rcx
        mov qword[rbp - 56], rcx
        shl rax, 4
        mov rdi, qword[rbp + rax - 432]
        mov esi, dword[rbp + rax - 424]
        mov rdx, r12
        mov ecx, ebx
        call same
        test eax, eax
        je kpm_LBB0_199
        mov rdi, qword[rbp - 72]
        call skip
        lea r13, [rax + 1]
        mov qword[rbp - 72], r13
        cmp byte[rax], 62
        jne kpm_LBB0_199
        cmp qword[rbp - 56], 1
        jne kpm_LBB0_52
        mov rdi, r12
        mov esi, ebx
        lea rdx, [kpm_L_str_34]
        call is
        test eax, eax
        je kpm_LBB0_52
        mov rax, qword[rbp - 48]
        mov rax, qword[rax - 64]
        test rax, rax
        je kpm_LBB0_199
        mov r12, rax
        mov bl, byte[rax]
        test bl, bl
        je kpm_LBB0_199
        mov rax, qword[rbp - 48]
        mov r15, qword[rax - 56]
        test r15, r15
        je kpm_LBB0_199
        cmp byte[r15], 0
        je kpm_LBB0_199
        mov rax, qword[rbp - 48]
        mov rax, qword[rax - 48]
        mov qword[rbp - 128], rax
        test rax, rax
        je kpm_LBB0_199
        mov rax, qword[rbp - 128]
        cmp byte[rax], 0
        je kpm_LBB0_199
        mov rax, qword[rbp - 48]
        mov rax, qword[rax - 32]
        test rax, rax
        je kpm_LBB0_199
        cmp byte[rax], 0
        je kpm_LBB0_199
        mov rax, qword[rbp - 48]
        mov rax, qword[rax - 40]
        mov qword[rbp - 160], rax
        test rax, rax
        je kpm_LBB0_199
        mov rdi, r12
        call length
        cmp eax, 255
        jg kpm_LBB0_199
        mov rdi, r15
        call length
        cmp eax, 127
        jg kpm_LBB0_199
        mov rdi, qword[rbp - 128]
        call length
        cmp eax, 255
        jg kpm_LBB0_199
        mov rdi, qword[rbp - 160]
        call length
        cmp eax, 1024
        jg kpm_LBB0_199
kpm_LBB0_85:
        inc r12
        movzx eax, bl
        lea ecx, [rax - 47]
        cmp ecx, 45
        ja kpm_LBB0_87
        mov rdx, 35184372090881
        bt rdx, rcx
        jb kpm_LBB0_199
kpm_LBB0_87:
        test eax, eax
        je kpm_LBB0_89
        mov bl, byte[r12]
        jmp kpm_LBB0_85
kpm_LBB0_89:
        mov rax, qword[rbp - 48]
        mov rbx, qword[rax - 24]
        test rbx, rbx
        je kpm_LBB0_106
        cmp byte[rbx], 47
        jne kpm_LBB0_199
        mov rdi, rbx
        call length
        cmp eax, 4095
        jg kpm_LBB0_199
        mov al, 47
kpm_LBB0_93:
        test al, al
        je kpm_LBB0_106
        mov rcx, rbx
        push 1
        pop rdx
kpm_LBB0_95:
        movzx eax, byte[rcx + rdx]
        test eax, eax
        je kpm_LBB0_100
        cmp eax, 47
        je kpm_LBB0_100
        cmp eax, 58
        je kpm_LBB0_199
        cmp eax, 92
        je kpm_LBB0_199
        inc rdx
        jmp kpm_LBB0_95
kpm_LBB0_100:
        lea rbx, [rcx + rdx]
        cmp rdx, 2
        je kpm_LBB0_103
        cmp rdx, 3
        je kpm_LBB0_104
        cmp rdx, 1
        jne kpm_LBB0_93
        jmp kpm_LBB0_199
kpm_LBB0_103:
        cmp byte[rcx + 1], 46
        jne kpm_LBB0_93
        jmp kpm_LBB0_199
kpm_LBB0_104:
        cmp byte[rcx + 1], 46
        jne kpm_LBB0_93
        cmp byte[rcx + 2], 46
        jne kpm_LBB0_93
        jmp kpm_LBB0_199
kpm_LBB0_106:
        mov rax, qword[rbp - 48]
        mov rdi, qword[rax - 16]
        test rdi, rdi
        je kpm_LBB0_108
        push 10
        pop rsi
        lea rdx, [rbp - 148]
        call parse_number
        test eax, eax
        je kpm_LBB0_199
kpm_LBB0_108:
        mov rax, qword[rbp - 48]
        mov r15, qword[rax - 8]
        test r15, r15
        je kpm_LBB0_52
        mov rdi, r15
        call length
        cmp eax, 8
        jne kpm_LBB0_199
        mov rdi, r15
        push 16
        pop rsi
        lea rdx, [rbp - 148]
        call parse_number
        test eax, eax
        jne kpm_LBB0_52
        jmp kpm_LBB0_199
kpm_LBB0_111:
        lea rdi, [rbp - 72]
        call xml_word
        mov qword[rbp - 168], rax
        mov dword[rbp - 112], edx
        test edx, edx
        je kpm_LBB0_199
        cmp qword[rbp - 56], 16
        je kpm_LBB0_199
        cmp dword[rbp - 56], 1
        je kpm_LBB0_118
        cmp dword[rbp - 56], 0
        jne kpm_LBB0_121
        cmp dword[rbp - 76], 0
        jne kpm_LBB0_199
        mov rdi, qword[rbp - 168]
        mov esi, dword[rbp - 112]
        lea rdx, [kpm_L_str_35]
        call is
        test eax, eax
        je kpm_LBB0_199
        mov dword[rbp - 96], 0
        push 1
        pop rax
        mov dword[rbp - 76], eax
        jmp kpm_LBB0_122
kpm_LBB0_118:
        mov rdi, qword[rbp - 168]
        mov esi, dword[rbp - 112]
        lea rdx, [kpm_L_str_34]
        call is
        cmp dword[rbp - 144], 4096
        sete cl
        test al, cl
        jne kpm_LBB0_199
        test eax, eax
        je kpm_LBB0_121
        mov rax, qword[rbp - 144]
        inc eax
        mov dword[count], eax
        xorps xmm0, xmm0
        mov rcx, qword[rbp - 48]
        movups dqword[rcx + 48], xmm0
        movups dqword[rcx + 32], xmm0
        movups dqword[rcx + 16], xmm0
        movups dqword[rcx], xmm0
        mov qword[rbp - 144], rax
        cdqe
        mov qword[rbp - 64], rax
        mov al, 1
        mov dword[rbp - 96], eax
        jmp kpm_LBB0_122
kpm_LBB0_121:
        mov dword[rbp - 96], 0
kpm_LBB0_122:
        mov rax, qword[rbp - 64]
        shl rax, 6
        add rax, qword[rbp - 136]
        mov qword[rbp - 64], rax
        cmp qword[rbp - 56], 2
        jne kpm_LBB0_128
        mov rdi, qword[rbp - 416]
        mov esi, dword[rbp - 408]
        lea rdx, [kpm_L_str_34]
        call is
        test eax, eax
        je kpm_LBB0_128
        mov rbx, qword[rbp - 168]
        mov rdi, rbx
        mov r15d, dword[rbp - 112]
        mov esi, r15d
        lea rdx, [kpm_L_str_36]
        call is
        mov r12d, eax
        mov rdi, rbx
        mov esi, r15d
        lea rdx, [kpm_L_str_37]
        call is
        mov dword[rbp - 108], r12d
        test r12d, r12d
        je kpm_LBB0_126
        mov rcx, qword[rbp - 64]
        cmp qword[rcx - 40], 0
        jne kpm_LBB0_199
kpm_LBB0_126:
        test eax, eax
        je kpm_LBB0_129
        mov al, 1
        mov dword[rbp - 92], eax
        mov rax, qword[rbp - 64]
        cmp qword[rax - 32], 0
        jne kpm_LBB0_199
        jmp kpm_LBB0_130
kpm_LBB0_128:
        mov dword[rbp - 108], 0
kpm_LBB0_129:
        mov dword[rbp - 92], 0
kpm_LBB0_130:
        mov r13, qword[rbp - 72]
        push 16
        pop r15
        mov qword[rbp - 128], r15
        mov qword[rbp - 160], 0
kpm_LBB0_131:
        mov rdi, r13
        call skip
        mov qword[rbp - 72], rax
        movzx ecx, byte[rax]
        cmp ecx, 47
        je kpm_LBB0_190
        cmp ecx, 62
        je kpm_LBB0_190
        cmp r13, rax
        je kpm_LBB0_199
        cmp qword[rbp - 160], 32
        je kpm_LBB0_199
        lea rdi, [rbp - 72]
        call xml_word
        mov qword[rbp - 48], rax
        test edx, edx
        je kpm_LBB0_199
        mov r15d, edx
        xor ecx, ecx
kpm_LBB0_137:
        lea rbx, [rcx + 16]
        cmp qword[rbp - 128], rbx
        je kpm_LBB0_139
        mov rdi, qword[rbp + rcx - 944]
        mov esi, dword[rbp + rcx - 936]
        mov rdx, qword[rbp - 48]
        mov ecx, r15d
        call same
        mov rcx, rbx
        test eax, eax
        je kpm_LBB0_137
        jmp kpm_LBB0_199
kpm_LBB0_139:
        mov rax, qword[rbp - 160]
        shl rax, 4
        mov rcx, qword[rbp - 48]
        mov qword[rbp + rax - 944], rcx
        mov dword[rbp + rax - 936], r15d
        mov rdi, qword[rbp - 72]
        call skip
        lea rdi, [rax + 1]
        mov qword[rbp - 72], rdi
        cmp byte[rax], 61
        jne kpm_LBB0_199
        call skip
        mov qword[rbp - 72], rax
        mov r13, rax
        movzx ebx, byte[rax]
        cmp ebx, 39
        je kpm_LBB0_142
        cmp ebx, 34
        jne kpm_LBB0_199
kpm_LBB0_142:
        inc qword[rbp - 160]
        inc r13
        mov r12, r13
        mov qword[rbp - 120], r13
kpm_LBB0_143:
        mov al, byte[r13]
        cmp al, bl
        je kpm_LBB0_170
        cmp al, 32
        jb kpm_LBB0_199
        cmp al, 38
        je kpm_LBB0_149
        movzx ecx, al
        cmp ecx, 60
        je kpm_LBB0_199
        cmp ecx, 127
        je kpm_LBB0_199
        inc r13
        mov byte[r12], al
        jmp kpm_LBB0_169
kpm_LBB0_149:
        mov rdi, r13
        lea rsi, [kpm_L_str_46]
        call prefix
        test eax, eax
        je kpm_LBB0_151
        mov byte[r12], 38
        add r13, 5
        jmp kpm_LBB0_169
kpm_LBB0_151:
        mov rdi, r13
        lea rsi, [kpm_L_str_47]
        call prefix
        test eax, eax
        je kpm_LBB0_154
        mov byte[r12], 60
        jmp kpm_LBB0_153
kpm_LBB0_154:
        mov rdi, r13
        lea rsi, [kpm_L_str_48]
        call prefix
        test eax, eax
        je kpm_LBB0_156
        mov byte[r12], 62
kpm_LBB0_153:
        add r13, 4
kpm_LBB0_169:
        inc r12
        jmp kpm_LBB0_143
kpm_LBB0_156:
        mov rdi, r13
        lea rsi, [kpm_L_str_49]
        call prefix
        test eax, eax
        je kpm_LBB0_159
        mov byte[r12], 39
        jmp kpm_LBB0_158
kpm_LBB0_159:
        mov rdi, r13
        lea rsi, [kpm_L_str_50]
        call prefix
        test eax, eax
        je kpm_LBB0_161
        mov byte[r12], 34
kpm_LBB0_158:
        add r13, 6
        jmp kpm_LBB0_169
kpm_LBB0_161:
        cmp byte[r13 + 1], 35
        jne kpm_LBB0_199
        mov al, byte[r13 + 2]
        xor ecx, ecx
        cmp al, 120
        sete cl
        lea rdi, [rcx + r13]
        add rdi, 2
        add r13, rcx
        add r13, 3
kpm_LBB0_163:
        movzx ecx, byte[r13 - 1]
        test ecx, ecx
        je kpm_LBB0_199
        cmp ecx, 59
        je kpm_LBB0_166
        inc r13
        jmp kpm_LBB0_163
kpm_LBB0_166:
        cmp al, 120
        mov byte[r13 - 1], 0
        push 10
        pop rsi
        push 16
        pop rax
        cmove esi, eax
        lea rdx, [rbp - 148]
        call parse_number
        test eax, eax
        je kpm_LBB0_199
        mov eax, dword[rbp - 148]
        lea ecx, [rax - 32]
        cmp ecx, 94
        ja kpm_LBB0_199
        mov byte[r12], al
        jmp kpm_LBB0_169
kpm_LBB0_170:
        mov byte[r12], 0
        inc r13
        mov qword[rbp - 72], r13
        cmp byte[rbp - 96], 0
        je kpm_LBB0_177
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        lea rdx, [kpm_L_str_38]
        call is
        test eax, eax
        je kpm_LBB0_173
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 120]
        mov qword[rax - 64], rcx
kpm_LBB0_173:
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        lea rdx, [kpm_L_str_39]
        call is
        test eax, eax
        je kpm_LBB0_175
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 120]
        mov qword[rax - 48], rcx
kpm_LBB0_175:
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        lea rdx, [kpm_L_str_40]
        call is
        test eax, eax
        je kpm_LBB0_189
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 120]
        mov qword[rax - 56], rcx
        jmp kpm_LBB0_189
kpm_LBB0_177:
        cmp byte[rbp - 108], 0
        je kpm_LBB0_180
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        lea rdx, [kpm_L_str_41]
        call is
        test eax, eax
        je kpm_LBB0_180
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 120]
        mov qword[rax - 40], rcx
        jmp kpm_LBB0_189
kpm_LBB0_180:
        cmp byte[rbp - 92], 0
        je kpm_LBB0_189
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        lea rdx, [kpm_L_str_42]
        call is
        test eax, eax
        je kpm_LBB0_183
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 120]
        mov qword[rax - 32], rcx
kpm_LBB0_183:
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        lea rdx, [kpm_L_str_43]
        call is
        test eax, eax
        je kpm_LBB0_185
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 120]
        mov qword[rax - 24], rcx
kpm_LBB0_185:
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        lea rdx, [kpm_L_str_44]
        call is
        test eax, eax
        je kpm_LBB0_187
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 120]
        mov qword[rax - 16], rcx
kpm_LBB0_187:
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        lea rdx, [kpm_L_str_45]
        call is
        test eax, eax
        je kpm_LBB0_189
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 120]
        mov qword[rax - 8], rcx
kpm_LBB0_189:
        add qword[rbp - 128], 16
        jmp kpm_LBB0_131
kpm_LBB0_190:
        cmp byte[rbp - 108], 0
        je kpm_LBB0_192
        mov rdx, qword[rbp - 64]
        cmp qword[rdx - 40], 0
        je kpm_LBB0_199
kpm_LBB0_192:
        cmp byte[rbp - 92], 0
        je kpm_LBB0_194
        mov rdx, qword[rbp - 64]
        cmp qword[rdx - 32], 0
        je kpm_LBB0_199
kpm_LBB0_194:
        cmp cl, 47
        jne kpm_LBB0_197
        cmp byte[rbp - 96], 0
        jne kpm_LBB0_199
        inc rax
        jmp kpm_LBB0_198
kpm_LBB0_197:
        mov rdx, qword[rbp - 56]
        movsxd rcx, edx
        inc rdx
        shl rcx, 4
        mov rsi, qword[rbp - 168]
        mov qword[rbp + rcx - 432], rsi
        mov esi, dword[rbp - 112]
        mov dword[rbp + rcx - 424], esi
        mov qword[rbp - 56], rdx
kpm_LBB0_198:
        lea r13, [rax + 1]
        mov qword[rbp - 72], r13
        cmp byte[rax], 62
        je kpm_LBB0_51
kpm_LBB0_199:
        lea r13, [kpm_L_str_26]
kpm_LBB0_200:
        xor r15d, r15d
kpm_LBB0_201:
        mov r12, qword[rbp - 104]
        mov rbx, qword[rbp - 88]
        jmp kpm_LBB0_206
kpm_LBB0_202:
        lea r13, [kpm_L_str_28]
kpm_LBB0_203:
        mov r12, qword[rbp - 104]
        xor r15d, r15d
        jmp kpm_LBB0_206
kpm_LBB0_204:
        lea r13, [kpm_L_str_29]
kpm_LBB0_205:
        xor r15d, r15d
        mov r12, qword[rbp - 104]
kpm_LBB0_206:
        mov qword[rbp - 56], 0
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r15b, r15b
        je kpm_LBB0_263
        cmp ebx, 2
        lea rax, [kpm_L_str_14]
        lea rcx, [kpm_L_str_15]
        cmove rcx, rax
        cmp ebx, 1
        lea rdi, [kpm_L_str_13]
        cmovne rdi, rcx
        call write
        push 1
        pop r14
        xor r15d, r15d
        mov dword[rbp - 76], 0
kpm_LBB0_208:
        movsxd rax, dword[count]
        cmp r15, rax
        jge kpm_LBB0_264
        mov rax, qword[items]
        mov rcx, r15
        shl rcx, 6
        lea r13, [rax + rcx]
        mov rdi, qword[rax + rcx]
        mov rsi, r12
        call matches
        test eax, eax
        jne kpm_LBB0_212
        mov rdi, qword[r13 + 16]
        mov rsi, r12
        call matches
        test eax, eax
        jne kpm_LBB0_212
        mov rdi, qword[r13 + 24]
        mov rsi, r12
        call matches
        test eax, eax
        je kpm_LBB0_262
kpm_LBB0_212:
        cmp ebx, 1
        jne kpm_LBB0_214
        mov qword[rbp - 144], r15
        mov r15, rbx
        mov rbx, r12
        lea rdi, [launch]
        jmp kpm_LBB0_258
kpm_LBB0_214:
        mov rsi, qword[r13 + 40]
        test rsi, rsi
        jne kpm_LBB0_216
        lea rbx, [fallback]
        mov rdi, rbx
        lea rsi, [kpm_L_str_51]
        call text
        mov rsi, qword[r13]
        mov rdi, rax
        call text
        mov rdi, rax
        lea rsi, [kpm_L_str_52]
        call text
        mov rsi, rbx
kpm_LBB0_216:
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ebx, r14d
        test rax, rax
        js kpm_LBB0_244
        mov qword[rbp - 136], rax
        mov rdi, rax
        call file_length
        push 5
        pop rbx
        test rax, rax
        js kpm_LBB0_243
        push 2
        pop rbx
        cmp rax, 24
        jb kpm_LBB0_243
        mov rdi, qword[rbp - 136]
        lea rsi, [block]
        push 24
        pop rdx
        mov qword[rbp - 64], rax
        call read_bytes
        push 5
        pop rbx
        test eax, eax
        je kpm_LBB0_243
        push 8
        pop rdi
        call little32
        mov dword[rbp - 48], eax
        push 12
        pop rdi
        call little32
        mov dword[rbp - 128], eax
        lea rdi, [block]
        lea rsi, [kpm_L_str_53]
        call prefix
        push 2
        pop rbx
        test eax, eax
        je kpm_LBB0_243
        push 16
        pop rdi
        call little32
        cmp eax, 3
        ja kpm_LBB0_243
        and eax, 2
        lea eax, [8*rax + 24]
        cmp dword[rbp - 48], eax
        jne kpm_LBB0_243
        push 20
        pop rdi
        call little32
        mov rcx, qword[rbp - 64]
        test eax, eax
        jne kpm_LBB0_243
        mov eax, dword[rbp - 128]
        cmp eax, dword[rbp - 48]
        jb kpm_LBB0_243
        mov eax, dword[rbp - 128]
        cmp rcx, rax
        jbe kpm_LBB0_243
        and dword[rbp - 944], 0
        mov rdi, qword[r13 + 48]
        test rdi, rdi
        je kpm_LBB0_228
        push 10
        pop rsi
        lea rdx, [rbp - 944]
        call parse_number
        mov eax, dword[rbp - 944]
        push 3
        pop rbx
        cmp qword[rbp - 64], rax
        jne kpm_LBB0_243
kpm_LBB0_228:
        mov rdi, qword[r13 + 56]
        test rdi, rdi
        je kpm_LBB0_241
        push 16
        pop rsi
        lea rdx, [rbp - 944]
        call parse_number
        push 7
        pop rdi
        mov rsi, qword[rbp - 136]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, qword[rbp - 64]
        push 5
        pop rbx
        test rax, rax
        jne kpm_LBB0_243
        push -1
        pop r12
        lea rsi, [block]
kpm_LBB0_231:
        test rcx, rcx
        je kpm_LBB0_240
        mov eax, 16384
        cmp rcx, rax
        mov ebx, 16384
        mov qword[rbp - 64], rcx
        cmovl rbx, rcx
        mov rdi, qword[rbp - 136]
        mov edx, ebx
        call read_bytes
        test eax, eax
        je kpm_LBB0_242
        test rbx, rbx
        mov eax, 0
        cmovg rax, rbx
        xor ecx, ecx
        lea rsi, [block]
kpm_LBB0_234:
        cmp rcx, rax
        je kpm_LBB0_239
        movzx edx, byte[rcx + rsi]
        xor r12d, edx
        push 8
        pop rdx
kpm_LBB0_236:
        sub edx, 1
        jb kpm_LBB0_238
        mov edi, r12d
        shr edi, 1
        and r12d, 1
        neg r12d
        and r12d, -306674912
        xor r12d, edi
        jmp kpm_LBB0_236
kpm_LBB0_238:
        inc rcx
        jmp kpm_LBB0_234
kpm_LBB0_239:
        mov rcx, qword[rbp - 64]
        sub rcx, rbx
        jmp kpm_LBB0_231
kpm_LBB0_240:
        xor r12d, dword[rbp - 944]
        push 4
        pop rbx
        cmp r12d, -1
        mov r12, qword[rbp - 104]
        jne kpm_LBB0_243
kpm_LBB0_241:
        xor ebx, ebx
        jmp kpm_LBB0_243
kpm_LBB0_242:
        push 5
        pop rbx
        mov r12, qword[rbp - 104]
kpm_LBB0_243:
        push 6
        pop rdi
        mov rsi, qword[rbp - 136]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kpm_LBB0_244:
        mov rdx, qword[rbp - 88]
        cmp edx, 2
        sete al
        test ebx, ebx
        setne cl
        test al, cl
        je kpm_LBB0_246
        mov rbx, rdx
        jmp kpm_LBB0_262
kpm_LBB0_246:
        cmp ebx, 1
        sbb dword[rbp - 76], -1
        cmp edx, 3
        mov qword[rbp - 144], r15
        jne kpm_LBB0_252
        lea rsi, [kpm_L_str_16]
        test ebx, ebx
        je kpm_LBB0_256
        cmp ebx, 1
        je kpm_LBB0_253
        cmp ebx, 2
        je kpm_LBB0_254
        cmp ebx, 3
        jne kpm_LBB0_255
        lea rsi, [kpm_L_str_19]
        jmp kpm_LBB0_256
kpm_LBB0_252:
        mov rbx, r12
        lea rdi, [launch]
        jmp kpm_LBB0_257
kpm_LBB0_253:
        lea rsi, [kpm_L_str_17]
        jmp kpm_LBB0_256
kpm_LBB0_254:
        lea rsi, [kpm_L_str_18]
        jmp kpm_LBB0_256
kpm_LBB0_255:
        cmp ebx, 4
        lea rsi, [kpm_L_str_21]
        lea rax, [kpm_L_str_20]
        cmove rsi, rax
kpm_LBB0_256:
        mov rbx, r12
        lea rdi, [launch]
        call text
        mov rdi, rax
kpm_LBB0_257:
        mov r15, qword[rbp - 88]
kpm_LBB0_258:
        mov rsi, qword[r13]
        call text
        mov r12b, 45
        mov byte[rax], r12b
        lea rdi, [rax + 1]
        mov rsi, qword[r13 + 8]
        call text
        mov byte[rax], r12b
        lea rdi, [rax + 1]
        mov rsi, qword[r13 + 16]
        call text
        mov r12, rbx
        test rbx, rbx
        je kpm_LBB0_260
        mov rdi, rax
        lea rsi, [kpm_L_str_22]
        call text
        mov rsi, qword[r13 + 24]
        mov rdi, rax
        call text
kpm_LBB0_260:
        mov rbx, r15
        mov rdi, rax
        lea rsi, [kpm_L_str_12]
        call text
        lea rdi, [launch]
        call write
        test eax, eax
        mov r15, qword[rbp - 144]
        je kpm_LBB0_36
        mov rax, qword[rbp - 56]
        inc eax
        mov qword[rbp - 56], rax
kpm_LBB0_262:
        inc r15
        jmp kpm_LBB0_208
kpm_LBB0_263:
        mov rdi, r13
        call write
        lea rdi, [kpm_L_str_12]
        jmp kpm_LBB0_35
kpm_LBB0_264:
        lea rdi, [line]
        lea rsi, [kpm_L_str_23]
        call text
        mov esi, dword[rbp - 56]
        mov rdi, rax
        call number
        cmp ebx, 3
        jne kpm_LBB0_266
        lea rsi, [kpm_L_str_24]
        mov rdi, rax
        call text
        mov ebx, dword[rbp - 76]
        mov esi, ebx
        mov rdi, rax
        call number
        jmp kpm_LBB0_267
kpm_LBB0_266:
        mov ebx, dword[rbp - 76]
kpm_LBB0_267:
        lea rsi, [kpm_L_str_12]
        mov rdi, rax
        call text
        lea rdi, [line]
        call write
        xor r14d, r14d
        test ebx, ebx
        setne r14b
        jmp kpm_LBB0_36
kpm_LBB0_268:
        cmp qword[rbp - 56], 0
        setne al
        cmp dword[rbp - 76], 0
        sete cl
        or cl, al
        cmp cl, 1
        lea r13, [kpm_L_str_26]
        je kpm_LBB0_200
        mov r15b, 1
        xor r13d, r13d
        jmp kpm_LBB0_201
text:
        push rbp
        mov rbp, rsp
        mov rax, rdi
kpm_LBB1_1:
        mov cl, byte[rsi]
        test cl, cl
        je kpm_LBB1_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp kpm_LBB1_1
kpm_LBB1_3:
        mov byte[rax], 0
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
kpm_LBB2_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne kpm_LBB2_1
        pop rbp
        ret
skip:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov rcx, 4294977024
kpm_LBB3_1:
        movzx edx, byte[rax]
        cmp rdx, 32
        ja kpm_LBB3_4
        bt rcx, rdx
        jae kpm_LBB3_4
        inc rax
        jmp kpm_LBB3_1
kpm_LBB3_4:
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
kpm_LBB4_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je kpm_LBB4_4
        cmp cl, dl
        jne kpm_LBB4_4
        inc rax
        jmp kpm_LBB4_1
kpm_LBB4_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
write:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        call length
        mov r14d, eax
        push 14
        pop r15
        push 1
        pop r12
kpm_LBB5_1:
        test r14d, r14d
        je kpm_LBB5_2
        movsxd rcx, r14d
        xor r13d, r13d
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        sub r14d, eax
        add rbx, rax
        test rax, rax
        jg kpm_LBB5_1
        jmp kpm_LBB5_4
kpm_LBB5_2:
        push 1
        pop rax
        mov r13d, eax
kpm_LBB5_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
matches:
        push 1
        pop rax
        test rsi, rsi
        je kpm_LBB6_5
        push rbp
        mov rbp, rsp
kpm_LBB6_2:
        cmp byte[rdi], 0
        je kpm_LBB6_3
        xor ecx, ecx
kpm_LBB6_7:
        movsx edx, byte[rsi + rcx]
        test edx, edx
        je kpm_LBB6_4
        movsx r8d, byte[rdi + rcx]
        lea r9d, [r8 - 65]
        lea r10d, [r8 + 32]
        cmp r9d, 26
        cmovae r10d, r8d
        lea r8d, [rdx - 65]
        lea r9d, [rdx + 32]
        cmp r8d, 26
        cmovae r9d, edx
        inc rcx
        cmp r10d, r9d
        je kpm_LBB6_7
        inc rdi
        jmp kpm_LBB6_2
kpm_LBB6_3:
        xor eax, eax
kpm_LBB6_4:
        pop rbp
kpm_LBB6_5:
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        xor ecx, ecx
        push 10
        pop r8
kpm_LBB7_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov byte[rbp + rcx - 32], dl
        inc rcx
        cmp rsi, 9
        mov rsi, rax
        ja kpm_LBB7_1
        movsxd rcx, ecx
        mov rax, rcx
kpm_LBB7_3:
        sub rax, 1
        jb kpm_LBB7_5
        mov cl, byte[rbp + rcx - 33]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp kpm_LBB7_3
kpm_LBB7_5:
        mov byte[rdi], 0
        mov rax, rdi
        add rsp, 32
        pop rbp
        ret
file_length:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        xor r14d, r14d
        push 7
        pop r15
        push 2
        pop rcx
        mov rdi, r15
        mov rsi, rbx
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov r12, rax
        mov rdi, r15
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        neg rax
        sbb r14, r14
        or r14, r12
        mov rax, r14
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
read_bytes:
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
kpm_LBB9_1:
        test ebx, ebx
        je kpm_LBB9_2
        mov eax, 16384
        cmp ebx, eax
        mov ecx, 16384
        cmovb ecx, ebx
        xor r13d, r13d
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        xor r8d, r8d
        call native_call
        sub ebx, eax
        add r14, rax
        test rax, rax
        jg kpm_LBB9_1
        jmp kpm_LBB9_4
kpm_LBB9_2:
        push 1
        pop rax
        mov r13d, eax
kpm_LBB9_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
prefix:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 1
        pop rax
kpm_LBB10_1:
        mov dl, byte[rsi + rcx]
        test dl, dl
        je kpm_LBB10_4
        cmp byte[rdi + rcx], dl
        lea rcx, [rcx + 1]
        je kpm_LBB10_1
        xor eax, eax
kpm_LBB10_4:
        pop rbp
        ret
xml_word:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        xor edx, edx
        mov rcx, rax
kpm_LBB11_1:
        movsx esi, byte[rcx]
        movzx r8d, sil
        lea r10d, [rsi - 65]
        lea r9d, [rsi + 32]
        cmp r10d, 26
        cmovae r9d, esi
        cmp r9d, 97
        jl kpm_LBB11_3
        cmp r9d, 123
        jb kpm_LBB11_7
kpm_LBB11_3:
        cmp r8d, 58
        je kpm_LBB11_7
        cmp r8d, 95
        je kpm_LBB11_7
        cmp rcx, rax
        jbe kpm_LBB11_8
        lea r8d, [rsi - 45]
        cmp r8b, 2
        setae r8b
        add esi, -48
        cmp sil, 10
        setae sil
        test r8b, sil
        jne kpm_LBB11_8
kpm_LBB11_7:
        inc rcx
        mov qword[rdi], rcx
        inc edx
        jmp kpm_LBB11_1
kpm_LBB11_8:
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp esi, ecx
        jne kpm_LBB12_5
        movsxd rcx, esi
        xor eax, eax
        test esi, esi
        cmovle esi, eax
kpm_LBB12_2:
        mov r8, rax
        cmp rsi, rax
        je kpm_LBB12_4
        mov r9b, byte[rdi + r8]
        lea rax, [r8 + 1]
        cmp r9b, byte[rdx + r8]
        je kpm_LBB12_2
kpm_LBB12_4:
        xor eax, eax
        cmp r8, rcx
        setge al
kpm_LBB12_5:
        pop rbp
        ret
is:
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
        jne kpm_LBB13_1
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp prefix
kpm_LBB13_1:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
parse_number:
        mov al, byte[rdi]
        test al, al
        je kpm_LBB14_1
        push rbp
        mov rbp, rsp
        mov rcx, rdx
        inc rdi
        xor r9d, r9d
        push 99
        pop r10
kpm_LBB14_5:
        test al, al
        je kpm_LBB14_11
        movsx r11d, al
        add al, -48
        cmp al, 9
        ja kpm_LBB14_8
        add r11d, -48
        jmp kpm_LBB14_9
kpm_LBB14_8:
        lea eax, [r11 - 65]
        lea edx, [r11 + 32]
        cmp eax, 26
        cmovae edx, r11d
        lea eax, [rdx - 97]
        add edx, -87
        cmp eax, 6
        cmovae edx, r10d
        mov r11d, edx
kpm_LBB14_9:
        cmp r11d, esi
        jae kpm_LBB14_10
        mov eax, r11d
        not eax
        xor r8d, r8d
        xor edx, edx
        div esi
        cmp r9d, eax
        ja kpm_LBB14_13
        imul r9d, esi
        add r9d, r11d
        mov al, byte[rdi]
        inc rdi
        jmp kpm_LBB14_5
kpm_LBB14_1:
        xor r8d, r8d
        jmp kpm_LBB14_2
kpm_LBB14_11:
        mov dword[rcx], r9d
        push 1
        pop r8
        jmp kpm_LBB14_13
kpm_LBB14_10:
        xor r8d, r8d
kpm_LBB14_13:
        pop rbp
kpm_LBB14_2:
        mov eax, r8d
        ret
little32:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea rcx, [block]
        mov eax, dword[rax + rcx]
        pop rbp
        ret
kpm_L_str:
        db 1 dup 0
kpm_L_str_1:
        db 45,45,101,120,101,99,32,47,80,82,79,71,82,65,77,83,47,75,80,77,46,66,73,78,32,0
kpm_L_str_2:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
kpm_L_str_3:
        db 104,101,108,112,0
kpm_L_str_4:
        db 102,105,108,116,101,114,0
kpm_L_str_5:
        db 108,105,115,116,45,112,97,99,107,97,103,101,115,0
kpm_L_str_6:
        db 108,105,115,116,45,105,110,115,116,97,108,108,101,100,0
kpm_L_str_7:
        db 118,101,114,105,102,121,0
kpm_L_str_8:
        db 105,110,115,116,97,108,108,45,97,108,108,0
kpm_L_str_9:
        db 105,110,115,116,97,108,108,0
kpm_L_str_10:
        db 82,101,97,100,45,111,110,108,121,32,109,111,100,101,46,32,78,111,32,112,97,99,107,97,103,101,115,32,105,110,115,116,97,108,108,101,100,46,10,0
        align 16
default_path:
        db 47,75,79,76,73,66,82,73,79,83,47,75,80,77,47,80,65,67,75,65,71,69,83,46,88,77,76,0
kpm_L_str_11:
        db 85,115,97,103,101,58,32,107,112,109,32,91,111,112,116,105,111,110,93,32,91,112,97,99,107,97,103,101,115,46,120,109,108,93,32,91,45,45,102,105,108,116,101,114,32,116,101,120,116,93,10,32,32,45,45,108,105,115,116,45,112,97,99,107,97,103,101,115,32,32,32,115,104,111,119,32,97,118,97,105,108,97,98,108,101,32,112,97,99,107,97,103,101,115,10,32,32,45,45,108,105,115,116,45,105,110,115,116,97,108,108,101,100,32,32,115,104,111,119,32,118,101,114,105,102,105,101,100,32,110,97,116,105,118,101,32,97,112,112,108,105,99,97,116,105,111,110,115,10,32,32,45,45,118,101,114,105,102,121,32,32,32,32,32,32,32,32,32,32,99,104,101,99,107,32,112,97,116,104,115,44,32,104,101,97,100,101,114,115,32,97,110,100,32,111,112,116,105,111,110,97,108,32,115,105,122,101,47,67,82,67,51,50,10,32,32,45,45,105,110,115,116,97,108,108,45,97,108,108,32,32,32,32,32,117,110,97,118,97,105,108,97,98,108,101,32,105,110,32,114,101,97,100,45,111,110,108,121,32,109,111,100,101,10,32,32,45,45,102,105,108,116,101,114,32,116,101,120,116,32,32,32,32,32,109,97,116,99,104,32,110,97,109,101,44,32,103,114,111,117,112,32,111,114,32,100,101,115,99,114,105,112,116,105,111,110,10,0
kpm_L_str_12:
        db 10,0
kpm_L_str_13:
        db 97,118,97,105,108,97,98,108,101,32,112,97,99,107,97,103,101,115,58,10,10,0
kpm_L_str_14:
        db 105,110,115,116,97,108,108,101,100,32,112,97,99,107,97,103,101,115,58,10,10,0
kpm_L_str_15:
        db 112,97,99,107,97,103,101,32,118,101,114,105,102,105,99,97,116,105,111,110,58,10,10,0
kpm_L_str_16:
        db 79,75,32,0
kpm_L_str_17:
        db 77,73,83,83,73,78,71,32,0
kpm_L_str_18:
        db 78,79,84,45,75,54,52,32,0
kpm_L_str_19:
        db 83,73,90,69,32,0
kpm_L_str_20:
        db 67,82,67,51,50,32,0
kpm_L_str_21:
        db 73,79,32,0
kpm_L_str_22:
        db 32,32,0
kpm_L_str_23:
        db 80,97,99,107,97,103,101,115,32,0
kpm_L_str_24:
        db 44,32,102,97,105,108,101,100,32,0
kpm_L_str_25:
        db 67,111,108,108,101,99,116,105,111,110,32,109,105,115,115,105,110,103,0
kpm_L_str_26:
        db 73,110,118,97,108,105,100,32,99,111,108,108,101,99,116,105,111,110,0
kpm_L_str_27:
        db 67,111,108,108,101,99,116,105,111,110,32,116,111,111,32,108,97,114,103,101,0
kpm_L_str_28:
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,0
kpm_L_str_29:
        db 82,101,97,100,32,102,97,105,108,101,100,0
kpm_L_str_30:
        db 239,187,191,0
kpm_L_str_31:
        db 33,45,45,0
kpm_L_str_32:
        db 45,45,62,0
kpm_L_str_33:
        db 63,62,0
kpm_L_str_34:
        db 112,97,99,107,97,103,101,0
kpm_L_str_35:
        db 99,111,108,108,101,99,116,105,111,110,0
kpm_L_str_36:
        db 100,101,115,99,114,105,112,116,105,111,110,0
kpm_L_str_37:
        db 114,101,108,101,97,115,101,0
kpm_L_str_38:
        db 110,97,109,101,0
kpm_L_str_39:
        db 103,114,111,117,112,0
kpm_L_str_40:
        db 118,101,114,115,105,111,110,0
kpm_L_str_41:
        db 116,105,116,108,101,0
kpm_L_str_42:
        db 102,105,108,101,0
kpm_L_str_43:
        db 112,97,116,104,0
kpm_L_str_44:
        db 115,105,122,101,0
kpm_L_str_45:
        db 99,114,99,51,50,0
kpm_L_str_46:
        db 38,97,109,112,59,0
kpm_L_str_47:
        db 38,108,116,59,0
kpm_L_str_48:
        db 38,103,116,59,0
kpm_L_str_49:
        db 38,97,112,111,115,59,0
kpm_L_str_50:
        db 38,113,117,111,116,59,0
kpm_L_str_51:
        db 47,80,82,79,71,82,65,77,83,47,0
kpm_L_str_52:
        db 46,66,73,78,0
kpm_L_str_53:
        db 75,54,52,65,80,80,48,49,0
virtual at kpm_bss
        align 16
launch:
        rb 4096
        align 16
args:
        rb 4096
        align 4
count:
        rb 4
        align 8
items:
        rb 8
        align 16
line:
        rb 80
        align 16
fallback:
        rb 4096
        align 16
block:
        rb 16384
assert $-kpm_bss <= 262144
end virtual
