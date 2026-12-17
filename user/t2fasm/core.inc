; Generated from programs/bcc32/t2fasm/t2fasm.cpp by generate.py.
; Generated native x86-64 assembly.
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
t2_LBB0_1:
        cmp rdx, rcx
        je t2_LBB0_3
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp t2_LBB0_1
t2_LBB0_3:
        pop rbp
        ret
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
t2_LBB1_1:
        cmp rdx, rcx
        je t2_LBB1_3
        mov byte[rax + rcx], sil
        inc rcx
        jmp t2_LBB1_1
t2_LBB1_3:
        pop rbp
        ret
run_t2fasm:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        xorps xmm0, xmm0
        movaps dqword[rbp - 96], xmm0
        test rdi, rdi
        je t2_LBB2_3
        mov r14, rdi
        call strlen
        cmp rax, 4096
        jb t2_LBB2_4
        lea rdi, [t2_L_str]
        call fail
t2_LBB2_3:
        lea r14, [t2_L_str_1]
t2_LBB2_4:
        lea rbx, [args]
        mov rdi, rbx
        mov rsi, r14
        call strcpy
        xor eax, eax
        mov rcx, 4294983168
t2_LBB2_5:
        mov sil, byte[rbx]
        movsx edx, sil
        cmp dl, 32
        setne dil
        add edx, -14
        cmp edx, -5
        setb dl
        and dl, dil
        inc rbx
        cmp dl, 1
        jne t2_LBB2_5
        test sil, sil
        je t2_LBB2_24
        cmp rax, 2
        je t2_LBB2_171
        lea rdx, [rbx - 1]
        cmp sil, 34
        cmove rdx, rbx
        mov qword[rbp + 8*rax - 96], rdx
        inc rax
        xor edi, edi
t2_LBB2_9:
        movzx r8d, byte[rdx]
        test r8d, r8d
        je t2_LBB2_15
        cmp sil, 34
        jne t2_LBB2_12
        cmp r8d, 34
        jne t2_LBB2_14
        jmp t2_LBB2_20
t2_LBB2_12:
        cmp r8d, 32
        ja t2_LBB2_14
        mov r9d, r8d
        bt rcx, r9
        jb t2_LBB2_15
t2_LBB2_14:
        inc rdx
        dec rdi
        jmp t2_LBB2_9
t2_LBB2_15:
        test rdi, rdi
        je t2_LBB2_23
        cmp sil, 34
        jne t2_LBB2_18
        test r8d, r8d
        jne t2_LBB2_21
        jmp t2_LBB2_23
t2_LBB2_18:
        mov rbx, rdx
        test r8d, r8d
        je t2_LBB2_5
        mov byte[rdx], 0
        inc rdx
        mov rbx, rdx
        jmp t2_LBB2_5
t2_LBB2_20:
        cmp rdx, rbx
        je t2_LBB2_23
t2_LBB2_21:
        lea rbx, [rdx + 1]
        mov byte[rdx], 0
        movsx edx, byte[rdx + 1]
        test edx, edx
        je t2_LBB2_5
        cmp dl, 32
        setne sil
        add edx, -14
        cmp edx, -5
        setb dl
        and dl, sil
        cmp dl, 1
        jne t2_LBB2_5
t2_LBB2_23:
        lea rdi, [t2_L_str_3]
        call fail
t2_LBB2_24:
        mov rbx, qword[rbp - 96]
        test rbx, rbx
        je t2_LBB2_29
        lea rsi, [t2_L_str_4]
        mov rdi, rbx
        call strcmp
        test eax, eax
        je t2_LBB2_37
        lea rsi, [t2_L_str_6]
        mov rdi, rbx
        call strcmp
        test eax, eax
        je t2_LBB2_29
        push 4
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov dword[input_file], eax
        test eax, eax
        js t2_LBB2_172
        mov qword[input_file+8], rbx
        jmp t2_LBB2_31
t2_LBB2_29:
        cmp qword[input_file+8], 0
        jne t2_LBB2_31
        lea rdi, [diagnostics]
        lea rsi, [t2_L_str_9]
        call write_string
t2_LBB2_31:
        mov r14, qword[rbp - 88]
        test r14, r14
        je t2_LBB2_40
        lea rsi, [t2_L_str_6]
        mov rdi, r14
        call strcmp
        test eax, eax
        je t2_LBB2_40
        cmp qword[input_file+8], 0
        je t2_LBB2_39
        xor eax, eax
t2_LBB2_35:
        movsx ecx, byte[rbx + rax]
        test ecx, ecx
        je t2_LBB2_38
        lea edx, [rcx - 65]
        lea esi, [rcx + 32]
        cmp edx, 26
        cmovae esi, ecx
        movsx ecx, byte[r14 + rax]
        lea edx, [rcx - 65]
        lea edi, [rcx + 32]
        cmp edx, 26
        cmovae edi, ecx
        inc rax
        cmp esi, edi
        je t2_LBB2_35
        jmp t2_LBB2_39
t2_LBB2_37:
        lea rdi, [diagnostics]
        lea rsi, [t2_L_str_5]
        call write_string
        jmp t2_LBB2_167
t2_LBB2_38:
        cmp byte[r14 + rax], 0
        je t2_LBB2_173
t2_LBB2_39:
        mov qword[output_file+8], r14
t2_LBB2_40:
        call newsegment
        push -1
        pop rbx
        lea r13, [buffer]
        push 5
        pop r14
        mov dword[rbp - 48], 0
        mov qword[rbp - 72], 0
t2_LBB2_41:
        xor eax, eax
t2_LBB2_42:
        mov r15d, eax
t2_LBB2_43:
        cmp byte[finished], 0
        mov r12d, ebx
        jne t2_LBB2_56
        mov eax, dword[pos]
        cmp eax, dword[input_end]
        jne t2_LBB2_51
        cmp qword[input_file+8], 0
        je t2_LBB2_47
        movsxd rsi, dword[input_file]
        mov ecx, 4096
        mov rdi, r14
        jmp t2_LBB2_48
t2_LBB2_47:
        mov ecx, 4096
        push 14
        pop rdi
        xor esi, esi
t2_LBB2_48:
        mov rdx, r13
        xor r8d, r8d
        call native_call
        test rax, rax
        js t2_LBB2_169
        je t2_LBB2_55
        mov dword[input_end], eax
        xor eax, eax
t2_LBB2_51:
        lea ecx, [rax + 1]
        mov dword[pos], ecx
        cdqe
        movzx r12d, byte[rax + r13]
        test r12d, r12d
        je t2_LBB2_168
        cmp qword[input_file+8], 0
        jne t2_LBB2_56
        cmp r12d, 26
        je t2_LBB2_55
        cmp r12d, 4
        jne t2_LBB2_56
t2_LBB2_55:
        mov byte[finished], 1
        mov r12d, ebx
t2_LBB2_56:
        cmp byte[skip_lf], 1
        jne t2_LBB2_60
        mov byte[skip_lf], 0
        cmp r12d, 10
        je t2_LBB2_43
        cmp r12d, -1
        je t2_LBB2_62
        cmp r12d, 13
        jne t2_LBB2_64
        jmp t2_LBB2_63
t2_LBB2_60:
        cmp r12d, 13
        je t2_LBB2_63
        cmp r12d, -1
        jne t2_LBB2_64
t2_LBB2_62:
        push 10
        pop r12
        test r15d, r15d
        je t2_LBB2_152
        jmp t2_LBB2_64
t2_LBB2_63:
        mov byte[skip_lf], 1
        push 10
        pop r12
t2_LBB2_64:
        cmp qword[input_file+8], 0
        jne t2_LBB2_69
        cmp r12d, 8
        jne t2_LBB2_68
        mov eax, 0
        test r15d, r15d
        je t2_LBB2_42
        dec r15d
        lea rdi, [diagnostics]
        lea rsi, [t2_L_str_36]
        call write_string
        call flush_console
        mov eax, r15d
        jmp t2_LBB2_42
t2_LBB2_68:
        movsx esi, r12b
        lea rdi, [diagnostics]
        call write_char
        call flush_console
t2_LBB2_69:
        cmp r15d, 19799
        jge t2_LBB2_170
        movsxd rax, r15d
        lea rcx, [t2_str]
        mov byte[rax + rcx], r12b
        inc rax
        cmp r12d, 10
        jne t2_LBB2_42
        lea rcx, [t2_str]
        mov byte[rax + rcx], 0
        xor esi, esi
        mov rax, rcx
        xor r10d, r10d
        lea r15, [words_ignore+500]
t2_LBB2_72:
        movsx edx, byte[rcx]
        test edx, edx
        je t2_LBB2_92
        test esi, esi
        je t2_LBB2_77
        cmp esi, edx
        cmove esi, r10d
t2_LBB2_75:
        mov byte[rax], dl
        inc rax
t2_LBB2_76:
        inc rcx
        jmp t2_LBB2_72
t2_LBB2_77:
        movzx esi, dl
        cmp esi, 34
        je t2_LBB2_75
        cmp esi, 39
        je t2_LBB2_75
        cmp esi, 59
        je t2_LBB2_90
        lea rsi, [t2_str]
        cmp rcx, rsi
        je t2_LBB2_84
        mov sil, byte[rcx - 1]
        movsx edi, sil
        add edi, -9
        cmp edi, 5
        jb t2_LBB2_84
        cmp sil, 44
        je t2_LBB2_84
        movzx edi, sil
        xor esi, esi
        cmp edi, 32
        jne t2_LBB2_75
t2_LBB2_84:
        lea esi, [rdx - 65]
        lea edi, [rdx + 32]
        cmp esi, 26
        cmovae edi, edx
        xor esi, esi
        cmp edi, 115
        jne t2_LBB2_75
        movsx edi, byte[rcx + 1]
        lea r8d, [rdi - 65]
        lea r9d, [rdi + 32]
        cmp r8d, 26
        cmovae r9d, edi
        cmp r9d, 116
        jne t2_LBB2_75
        cmp byte[rcx + 2], 40
        jne t2_LBB2_75
        mov dil, byte[rcx + 3]
        and dil, -8
        cmp dil, 48
        jne t2_LBB2_75
        cmp byte[rcx + 4], 41
        jne t2_LBB2_75
        mov byte[rax], dl
        mov dl, byte[rcx + 1]
        mov byte[rax + 1], dl
        mov dl, byte[rcx + 3]
        add rcx, 4
        mov byte[rax + 2], dl
        add rax, 3
        xor esi, esi
        jmp t2_LBB2_76
t2_LBB2_90:
        lea rdx, [t2_str]
        mov rcx, rdx
        cmp rax, rdx
        je t2_LBB2_93
        mov byte[rax], 10
        inc rax
t2_LBB2_92:
        mov rcx, rax
t2_LBB2_93:
        mov byte[rcx], 0
        cmp byte[t2_str], 0
        je t2_LBB2_41
        lea rdi, [t2_str]
        call get_word
        cmp dword[rbp - 48], 0
        je t2_LBB2_99
        mov r15, qword[t2_word]
        mov r12d, dword[wordlen]
        mov rdi, r15
        mov esi, r12d
        lea rdx, [words_ignore+600]
        mov ecx, ebx
        call strcmp1
        test eax, eax
        je t2_LBB2_103
        mov rdi, r15
        mov esi, r12d
        lea r15, [words_ignore+500]
        mov rdx, r15
        mov ecx, ebx
        call strcmp1
        test eax, eax
        je t2_LBB2_98
        mov rdi, qword[t2_word+8]
        mov esi, dword[wordlen+4]
        mov rdx, r15
        mov ecx, ebx
        call strcmp1
        test eax, eax
        jne t2_LBB2_41
t2_LBB2_98:
        inc dword[rbp - 48]
        jmp t2_LBB2_41
t2_LBB2_99:
        mov rax, qword[t2_word+8]
        cmp byte[rax], 58
        jne t2_LBB2_104
        mov rdi, qword[rbp - 72]
        xor esi, esi
t2_LBB2_101:
        call transform_label
t2_LBB2_102:
        movsxd rax, dword[cursegment]
        imul rax, rax, 144
        lea rcx, [t2_segment]
        lea rdi, [rax + rcx]
        add rdi, 104
        lea rsi, [t2_str]
        call write_string
        mov dword[rbp - 48], 0
        jmp t2_LBB2_41
t2_LBB2_103:
        dec dword[rbp - 48]
        jmp t2_LBB2_41
t2_LBB2_104:
        mov r12, qword[t2_word]
        mov dword[rbp - 48], 0
        cmp byte[r12], 46
        je t2_LBB2_41
        mov qword[rbp - 80], rax
        mov esi, dword[wordlen]
        mov rdi, r12
        mov dword[rbp - 56], esi
        mov rdx, r15
        mov ecx, ebx
        call strcmp1
        test eax, eax
        je t2_LBB2_122
        mov esi, dword[wordlen+4]
        mov rdi, qword[rbp - 80]
        mov dword[rbp - 64], esi
        mov rdx, r15
        mov ecx, ebx
        call strcmp1
        test eax, eax
        je t2_LBB2_122
        mov rdi, r12
        mov esi, dword[rbp - 56]
        lea rdx, [words_ignore+600]
        mov ecx, ebx
        call strcmp1
        test eax, eax
        mov r15, qword[rbp - 80]
        je t2_LBB2_41
        mov rdi, r15
        mov esi, dword[rbp - 64]
        lea rdx, [words_ignore+900]
        mov ecx, ebx
        call strcmp1
        test eax, eax
        je t2_LBB2_123
        mov rdi, r15
        mov esi, dword[rbp - 64]
        lea rdx, [words_ignore+1000]
        mov ecx, ebx
        call strcmp1
        test eax, eax
        je t2_LBB2_124
        mov rdi, r12
        mov esi, dword[rbp - 56]
        call find_word_ignore
        test rax, rax
        jne t2_LBB2_41
        movsxd r15, dword[wordlen]
        mov r12, qword[t2_word]
        test r15, r15
        je t2_LBB2_125
        mov rdi, r12
        mov esi, r15d
        lea rdx, [t2_L_str_26]
        mov ecx, ebx
        call strcmp1
        test eax, eax
        je t2_LBB2_125
        mov rdi, qword[t2_word+8]
        mov esi, dword[wordlen+4]
        mov qword[rbp - 48], rdi
        mov dword[rbp - 56], esi
        lea rdx, [words_ignore+1300]
        mov ecx, ebx
        call strcmp1
        test eax, eax
        je t2_LBB2_127
        mov rdi, qword[rbp - 48]
        mov esi, dword[rbp - 56]
        lea rdx, [words_ignore+1200]
        mov ecx, ebx
        call strcmp1
        test eax, eax
        je t2_LBB2_129
        mov rdi, qword[rbp - 48]
        mov esi, dword[rbp - 56]
        lea rdx, [words_ignore+1600]
        mov ecx, ebx
        call strcmp1
        test eax, eax
        je t2_LBB2_145
        xor r15d, r15d
        lea rcx, [t2_word]
        lea rax, [wordlen]
t2_LBB2_117:
        cmp r15, 2
        je t2_LBB2_130
        mov r12, qword[rcx + 8*r15]
        mov esi, dword[rax + 4*r15]
        mov rdi, r12
        lea rdx, [t2_L_str_31]
        mov ecx, ebx
        call strcmp1
        test eax, eax
        lea rax, [wordlen]
        jne t2_LBB2_121
        cmp dword[rax + 4*r15 + 8], 3
        jl t2_LBB2_121
        lea rax, [t2_word]
        mov rdi, qword[rax + 8*r15 + 16]
        push 3
        pop rcx
        mov esi, ecx
        lea rdx, [t2_L_str_32]
        call strcmp1
        test eax, eax
        lea rax, [wordlen]
        je t2_LBB2_146
t2_LBB2_121:
        inc r15
        lea rcx, [t2_word]
        jmp t2_LBB2_117
t2_LBB2_122:
        mov rdi, r12
        mov esi, dword[rbp - 56]
        call add_word_ignore
        push 1
        pop rax
        mov dword[rbp - 48], eax
        jmp t2_LBB2_41
t2_LBB2_123:
        call push_stack_segment
        mov rdi, qword[t2_word]
        mov esi, dword[wordlen]
        call add_word_ignore
        mov rdi, qword[t2_word]
        mov esi, dword[wordlen]
        call tosegment
        jmp t2_LBB2_41
t2_LBB2_124:
        call pop_stack_segment
        jmp t2_LBB2_41
t2_LBB2_125:
        cmp byte[r12], 0
        jne t2_LBB2_102
        mov word[t2_str], 10
        jmp t2_LBB2_102
t2_LBB2_127:
        mov rax, qword[rbp - 72]
        test eax, eax
        jle t2_LBB2_102
        dec eax
        mov qword[rbp - 72], rax
        lea rsi, [t2_L_str_27]
        lea rax, [t2_L_str_28]
        cmove rsi, rax
        lea rdi, [t2_str]
        call strcpy
        jmp t2_LBB2_102
t2_LBB2_129:
        lea rdi, [t2_str+8]
        mov rsi, r12
        mov rdx, r15
        call memmove
        mov rax, qword[rbp - 72]
        lea ecx, [rax + 1]
        mov dword[rbp - 48], ecx
        test eax, eax
        lea rsi, [t2_L_str_29]
        lea rax, [t2_L_str_30]
        cmove rsi, rax
        lea r12, [t2_str]
        mov rdi, r12
        push 8
        pop rdx
        call memcpy
        mov byte[r15 + r12 + 8], 10
        mov byte[r15 + r12 + 9], 0
        movsxd rax, dword[cursegment]
        imul rax, rax, 144
        lea rcx, [t2_segment]
        or dword[rax + rcx + 100], 4
        mov eax, dword[rbp - 48]
        mov qword[rbp - 72], rax
        jmp t2_LBB2_102
t2_LBB2_130:
        mov dword[rbp - 80], 0
        push 1
        pop r12
t2_LBB2_131:
        cmp r12, 100
        je t2_LBB2_144
        lea r8, [8*r12]
        movsxd r15, dword[rbp - 80]
        add r15, qword[rcx + 8*r12]
        mov qword[rcx + 8*r12], r15
        lea rdx, [4*r12]
        mov qword[rbp - 48], rdx
        movsxd rsi, dword[rax + 4*r12]
        cmp rsi, 4
        jl t2_LBB2_137
        cmp byte[r15], 91
        je t2_LBB2_138
        cmp byte[r15 + rsi - 1], 93
        jne t2_LBB2_138
        mov rdi, r15
        mov qword[rbp - 56], r8
        mov qword[rbp - 64], rsi
        push 91
        pop rdx
        call strchr1
        mov rsi, qword[rbp - 64]
        mov r8, qword[rbp - 56]
        lea rcx, [t2_word]
        test rax, rax
        je t2_LBB2_138
        mov byte[rax], 43
        mov r15, qword[r8 + rcx]
        lea rax, [r15 + 1]
        mov qword[rbp - 64], rax
        mov rdi, r15
        call strlen
        lea rdx, [rax + 1]
        mov rdi, qword[rbp - 64]
        mov rsi, r15
        call memmove
        lea rcx, [t2_word]
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + rcx]
        mov byte[rax], 91
        push 1
        pop rax
        lea r15, [wordlen]
        mov rdx, qword[rbp - 48]
        jmp t2_LBB2_142
t2_LBB2_137:
        test esi, esi
        jle t2_LBB2_143
t2_LBB2_138:
        mov qword[rbp - 64], rsi
        mov qword[rbp - 56], r8
        mov rdi, r15
        push 91
        pop rdx
        call strchr1
        test rax, rax
        jne t2_LBB2_140
        mov qword[rbp - 112], r15
        lea rax, [t2_word]
        mov rdi, qword[rax + 8*r12 - 8]
        lea r15, [wordlen]
        mov esi, dword[r15 + 4*r12 - 4]
        lea rdx, [t2_L_str_33]
        mov ecx, ebx
        call strcmp1
        test eax, eax
        je t2_LBB2_141
t2_LBB2_140:
        lea rcx, [t2_word]
        jmp t2_LBB2_143
t2_LBB2_141:
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 64]
        lea rdi, [rax + rcx]
        mov qword[rbp - 104], rdi
        add rax, rcx
        add rax, 2
        mov qword[rbp - 64], rax
        call strlen
        lea rdx, [rax + 1]
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 104]
        call memmove
        lea rax, [t2_word]
        mov rcx, qword[rbp - 56]
        mov rsi, qword[rcx + rax]
        lea rdi, [rsi + 1]
        mov rax, qword[rbp - 48]
        movsxd rdx, dword[rax + r15]
        call memmove
        mov rdx, qword[rbp - 48]
        lea rsi, [t2_word]
        mov rcx, qword[rbp - 56]
        mov rax, qword[rcx + rsi]
        mov byte[rax], 91
        mov rax, qword[rcx + rsi]
        movsxd rcx, dword[rdx + r15]
        mov byte[rax + rcx + 1], 93
        push 2
        pop rax
        mov rcx, rsi
t2_LBB2_142:
        add dword[rdx + r15], eax
        add dword[rbp - 80], eax
t2_LBB2_143:
        inc r12
        lea rax, [wordlen]
        jmp t2_LBB2_131
t2_LBB2_144:
        movsxd rax, dword[cursegment]
        imul rax, rax, 144
        lea rcx, [t2_segment]
        or dword[rax + rcx + 100], 1
        jmp t2_LBB2_102
t2_LBB2_145:
        mov rdi, qword[rbp - 72]
        push 1
        pop rsi
        jmp t2_LBB2_101
t2_LBB2_146:
        movzx eax, byte[r12]
        cmp eax, 100
        je t2_LBB2_149
        cmp eax, 68
        jne t2_LBB2_151
        mov al, 82
        jmp t2_LBB2_150
t2_LBB2_149:
        mov al, 114
t2_LBB2_150:
        mov byte[r12], al
t2_LBB2_151:
        lea rdx, [t2_word]
        mov rax, qword[rdx + 8*r15 + 8]
        lea rsi, [wordlen]
        movsxd rcx, dword[rsi + 4*r15 + 4]
        mov byte[rax + rcx], 10
        mov rax, qword[rdx + 8*r15 + 8]
        movsxd rcx, dword[rsi + 4*r15 + 4]
        mov byte[rax + rcx + 1], 0
        movsxd rax, dword[cursegment]
        imul rax, rax, 144
        lea rcx, [t2_segment]
        or dword[rax + rcx + 100], 2
        jmp t2_LBB2_102
t2_LBB2_152:
        xor eax, eax
        mov ecx, dword[nsegment]
        lea rbx, [t2_segment]
t2_LBB2_153:
        mov dword[cursegment], eax
        cmp eax, ecx
        jge t2_LBB2_157
        movsxd rdx, eax
        imul rdx, rdx, 144
        mov edx, dword[rdx + rbx + 100]
        and edx, 3
        cmp edx, 2
        je t2_LBB2_156
        call outsegment
        mov ecx, dword[nsegment]
        mov eax, dword[cursegment]
t2_LBB2_156:
        inc eax
        jmp t2_LBB2_153
t2_LBB2_157:
        lea rdi, [output_file]
        lea rsi, [t2_L_str_34]
        call write_string
        xor eax, eax
        mov ecx, dword[nsegment]
t2_LBB2_158:
        mov dword[cursegment], eax
        cmp eax, ecx
        jge t2_LBB2_162
        movsxd rdx, eax
        imul rdx, rdx, 144
        mov edx, dword[rdx + rbx + 100]
        and edx, 3
        cmp edx, 2
        jne t2_LBB2_161
        call outsegment
        mov ecx, dword[nsegment]
        mov eax, dword[cursegment]
t2_LBB2_161:
        inc eax
        jmp t2_LBB2_158
t2_LBB2_162:
        lea rdi, [output_file]
        lea rsi, [t2_L_str_35]
        call write_string
        cmp qword[input_file+8], 0
        je t2_LBB2_164
        lea rdi, [input_file]
        call fclose
t2_LBB2_164:
        cmp qword[output_file+8], 0
        je t2_LBB2_166
        lea rdi, [output_file]
        call fclose
        lea rbx, [diagnostics]
        lea rsi, [t2_L_str_11]
        mov rdi, rbx
        call write_string
        mov rsi, qword[output_file+8]
        mov rdi, rbx
        call write_string
        push 10
        pop rsi
        mov rdi, rbx
        call write_char
t2_LBB2_166:
        call flush_console
t2_LBB2_167:
        xor eax, eax
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
t2_LBB2_168:
        lea rdi, [t2_L_str_39]
        call fail
t2_LBB2_169:
        lea rdi, [t2_L_str_38]
        call fail
t2_LBB2_170:
        lea rdi, [t2_L_str_37]
        call fail
t2_LBB2_171:
        lea rdi, [t2_L_str_2]
        call fail
t2_LBB2_172:
        lea rdi, [t2_L_str_8]
        call fail
t2_LBB2_173:
        lea rdi, [t2_L_str_10]
        call fail
strlen:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
t2_LBB3_1:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne t2_LBB3_1
        pop rbp
        ret
fail:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        lea rdi, [diagnostics]
        call write_string
        call flush_console
        push 1
        pop rdi
        call quit
strcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
t2_LBB5_1:
        mov dl, byte[rsi + rcx]
        mov byte[rax + rcx], dl
        inc rcx
        test dl, dl
        jne t2_LBB5_1
        pop rbp
        ret
strcmp:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor r8d, r8d
        xor ecx, ecx
t2_LBB6_1:
        inc rcx
        je t2_LBB6_5
        movsx edx, byte[rdi + r8]
        mov r9b, byte[rsi + r8]
        test edx, edx
        je t2_LBB6_4
        mov r8, rcx
        cmp dl, r9b
        je t2_LBB6_1
t2_LBB6_4:
        movsx eax, r9b
        sub edx, eax
        mov eax, edx
t2_LBB6_5:
        pop rbp
        ret
write_string:
        test rsi, rsi
        je t2_LBB7_5
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
t2_LBB7_2:
        mov al, byte[rbx]
        test al, al
        je t2_LBB7_4
        inc rbx
        movsx esi, al
        mov rdi, r14
        call write_char
        jmp t2_LBB7_2
t2_LBB7_4:
        pop rbx
        pop r14
        pop rbp
t2_LBB7_5:
        ret
fclose:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rax, [input_file]
        cmp rdi, rax
        je t2_LBB8_13
        mov rbx, rdi
        mov rdx, qword[rdi + 8]
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js t2_LBB8_14
        mov rax, qword[rbx + 16]
        push 11
        pop r14
        push 7
        pop r15
        lea r12, [pool]
t2_LBB8_3:
        test rax, rax
        je t2_LBB8_4
        mov r13, rax
        lea rdx, [rax + 12]
        movsxd rcx, dword[rax + 8]
        mov rdi, r14
        mov rsi, r15
        xor r8d, r8d
        call native_call
        test rax, rax
        js t2_LBB8_15
        mov rcx, qword[r13 - 8]
        mov rax, qword[r13]
        cmp rcx, 9
        ja t2_LBB8_3
        mov rdx, qword[r12 + 8*rcx]
        mov qword[r13 - 16], rdx
        add r13, -16
        mov qword[r12 + 8*rcx], r13
        jmp t2_LBB8_3
t2_LBB8_4:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js t2_LBB8_5
        lea rax, [output_file]
        cmp rbx, rax
        sete al
        test rbx, rbx
        sete cl
        or cl, al
        jne t2_LBB8_12
        mov rax, qword[rbx - 8]
        cmp rax, 9
        ja t2_LBB8_12
        mov rcx, qword[r12 + 8*rax]
        mov qword[rbx - 16], rcx
        add rbx, -16
        mov qword[r12 + 8*rax], rbx
t2_LBB8_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
t2_LBB8_13:
        movsxd rsi, dword[input_file]
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
t2_LBB8_15:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [t2_L_str_24]
        call fail
t2_LBB8_14:
        lea rdi, [t2_L_str_23]
        call fail
t2_LBB8_5:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [t2_L_str_25]
        call fail
write_char:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14, rdi
        mov rax, qword[rdi + 32]
        test rax, rax
        je t2_LBB9_2
        lea rcx, [rax + 1]
        mov qword[r14 + 32], rcx
        mov byte[rax], bl
        jmp t2_LBB9_20
t2_LBB9_2:
        cmp qword[r14 + 8], 0
        je t2_LBB9_3
        mov rcx, qword[r14 + 24]
        test rcx, rcx
        je t2_LBB9_8
        mov edx, dword[rcx + 8]
        cmp edx, 8176
        jne t2_LBB9_7
t2_LBB9_8:
        mov rdx, qword[pool+72]
        test rdx, rdx
        je t2_LBB9_10
        mov rax, qword[rdx]
        mov qword[pool+72], rax
        jmp t2_LBB9_15
t2_LBB9_3:
        movsxd rax, dword[pending]
        lea ecx, [rax + 1]
        mov dword[pending], ecx
        lea rdx, [console]
        mov byte[rax + rdx], bl
        cmp ecx, 512
        setne al
        cmp bl, 10
        setne cl
        test cl, al
        jne t2_LBB9_20
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp flush_console
t2_LBB9_7:
        mov rax, rcx
        jmp t2_LBB9_19
t2_LBB9_10:
        mov r15, qword[used]
        lea r12, [r15 + 8208]
        cmp r12, qword[capacity]
        jbe t2_LBB9_11
        add r15, 73743
        and r15, -65536
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js t2_LBB9_21
        mov qword[heap_base], rax
        mov qword[capacity], r15
        mov r15, qword[used]
        mov rcx, qword[r14 + 24]
        jmp t2_LBB9_14
t2_LBB9_11:
        mov rax, qword[heap_base]
t2_LBB9_14:
        lea rdx, [rax + r15]
        mov qword[used], r12
        mov qword[rax + r15 + 8], 9
t2_LBB9_15:
        lea rax, [rdx + 16]
        and qword[rdx + 16], 0
        and dword[rdx + 24], 0
        test rcx, rcx
        je t2_LBB9_17
        mov qword[rcx], rax
        jmp t2_LBB9_18
t2_LBB9_17:
        mov qword[r14 + 16], rax
t2_LBB9_18:
        mov qword[r14 + 24], rax
        xor edx, edx
t2_LBB9_19:
        lea ecx, [rdx + 1]
        mov dword[rax + 8], ecx
        movsxd rcx, edx
        mov byte[rax + rcx + 12], bl
t2_LBB9_20:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
t2_LBB9_21:
        push 1
        pop rdi
        call quit
flush_console:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        xor r15d, r15d
        lea r12, [console]
        push 14
        pop rbx
        push 1
        pop r14
t2_LBB10_1:
        mov ecx, dword[pending]
        sub ecx, r15d
        jle t2_LBB10_4
        movsxd rdx, r15d
        add rdx, r12
        mov rdi, rbx
        mov rsi, r14
        xor r8d, r8d
        call native_call
        add r15d, eax
        test rax, rax
        jg t2_LBB10_1
        push 1
        pop rdi
        call quit
t2_LBB10_4:
        and dword[pending], 0
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
strcmp1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        cmp ecx, esi
        mov r10d, esi
        cmovb esi, ecx
        mov r8d, ecx
        xor r9d, r9d
        push -1
        pop rcx
        push 1
        pop r11
t2_LBB11_1:
        cmp r10d, r9d
        je t2_LBB11_9
        cmp r8d, r9d
        je t2_LBB11_9
        movsx ebx, byte[rdi + r9]
        lea eax, [rbx - 65]
        lea r15d, [rbx + 32]
        cmp eax, 26
        cmovae r15d, ebx
        movsx r14d, byte[rdx + r9]
        lea eax, [r14 - 65]
        lea r12d, [r14 + 32]
        cmp eax, 26
        cmovae r12d, r14d
        cmp r15d, r12d
        jl t2_LBB11_4
        jne t2_LBB11_6
        xor eax, eax
        test bl, bl
        je t2_LBB11_14
        inc r9
        test r14b, r14b
        jne t2_LBB11_1
        jmp t2_LBB11_14
t2_LBB11_9:
        cmp r10d, r9d
        je t2_LBB11_11
        cmp byte[rdi + rsi], 0
        mov eax, r11d
        jne t2_LBB11_14
t2_LBB11_11:
        cmp r8d, r9d
        je t2_LBB11_13
        cmp byte[rdx + rsi], 0
        mov eax, ecx
        jne t2_LBB11_14
t2_LBB11_13:
        xor eax, eax
        jmp t2_LBB11_14
t2_LBB11_4:
        mov eax, ecx
        jmp t2_LBB11_14
t2_LBB11_6:
        mov eax, r11d
t2_LBB11_14:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
strlen1:
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor ecx, ecx
        test esi, esi
        cmovle eax, ecx
t2_LBB12_1:
        cmp rax, rcx
        je t2_LBB12_5
        cmp byte[rdi + rcx], 0
        je t2_LBB12_4
        inc rcx
        jmp t2_LBB12_1
t2_LBB12_4:
        mov eax, ecx
t2_LBB12_5:
        pop rbp
        ret
strcpy1:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, edx
        xor edx, edx
t2_LBB13_1:
        cmp ecx, edx
        je t2_LBB13_4
        mov dil, byte[rsi + rdx]
        test dil, dil
        je t2_LBB13_4
        mov byte[rax + rdx], dil
        inc rdx
        jmp t2_LBB13_1
t2_LBB13_4:
        mov byte[rax + rdx], 0
        pop rbp
        ret
strchr1:
        push rbp
        mov rbp, rsp
        mov rax, rdi
t2_LBB14_1:
        sub esi, 1
        jb t2_LBB14_2
        mov cl, byte[rax]
        test cl, cl
        je t2_LBB14_2
        cmp cl, dl
        je t2_LBB14_3
        inc rax
        jmp t2_LBB14_1
t2_LBB14_2:
        xor eax, eax
t2_LBB14_3:
        pop rbp
        ret
first_not_space:
        push rbp
        mov rbp, rsp
        mov rax, rdi
t2_LBB15_1:
        movsx ecx, byte[rax]
        test ecx, ecx
        je t2_LBB15_4
        cmp cl, 32
        setne dl
        add ecx, -14
        cmp ecx, -5
        setb cl
        test dl, cl
        jne t2_LBB15_4
        inc rax
        jmp t2_LBB15_1
t2_LBB15_4:
        pop rbp
        ret
get_word:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor ebx, ebx
        lea r12, [t2_word]
        mov r13, 864708720641179648
        mov r15, r12
        xor r14d, r14d
        xor eax, eax
t2_LBB16_1:
        cmp r14, 100
        je t2_LBB16_23
        cdqe
        add rdi, rax
        call first_not_space
        mov rdi, rax
        mov qword[r12 + 8*r14], rax
        movzx ecx, byte[rax]
        cmp ecx, 34
        je t2_LBB16_11
        cmp ecx, 39
        jne t2_LBB16_4
t2_LBB16_11:
        push 2
        pop rax
        push 1
        pop rdx
t2_LBB16_12:
        mov sil, byte[rdi + rdx]
        test sil, sil
        je t2_LBB16_21
        cmp sil, cl
        je t2_LBB16_22
        inc rdx
        inc eax
        jmp t2_LBB16_12
t2_LBB16_21:
        mov eax, edx
        jmp t2_LBB16_22
t2_LBB16_4:
        mov edx, ecx
        xor eax, eax
t2_LBB16_5:
        test dl, dl
        je t2_LBB16_15
        cmp dl, 32
        je t2_LBB16_15
        movsx esi, dl
        add esi, -14
        cmp esi, -6
        ja t2_LBB16_15
        cmp dl, 59
        ja t2_LBB16_10
        movzx edx, dl
        bt r13, rdx
        jb t2_LBB16_15
t2_LBB16_10:
        mov dl, byte[rdi + rax + 1]
        inc rax
        jmp t2_LBB16_5
t2_LBB16_15:
        test rax, rax
        jne t2_LBB16_22
        push 1
        pop rax
        cmp ecx, 44
        je t2_LBB16_22
        push 1
        pop rax
        cmp ecx, 58
        jne t2_LBB16_18
t2_LBB16_22:
        lea rcx, [wordlen]
        mov dword[rcx + 4*r14], eax
        inc r14
        add rbx, 4
        add r15, 8
        jmp t2_LBB16_1
t2_LBB16_18:
        lea rax, [wordlen]
t2_LBB16_19:
        cmp rbx, 400
        je t2_LBB16_24
        and dword[rbx + rax], 0
        mov qword[r15], rdi
        add rbx, 4
        add r15, 8
        jmp t2_LBB16_19
t2_LBB16_24:
        mov al, byte[rdi]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
t2_LBB16_23:
        lea rdi, [t2_L_str_13]
        call fail
build_words_ignore:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea rax, [words_ign_sort]
        lea rcx, [words_ignore]
        xor edx, edx
t2_LBB17_1:
        cmp byte[rcx], 0
        je t2_LBB17_2
        mov qword[rax], rcx
        inc rdx
        add rax, 8
        add rcx, 100
        jmp t2_LBB17_1
t2_LBB17_2:
        mov qword[rbp - 48], rcx
        mov qword[rbp - 56], rax
        mov dword[nwords_ignore], edx
        xor r13d, r13d
        lea rbx, [words_ign_sort]
        mov qword[rbp - 64], rdx
t2_LBB17_3:
        cmp rdx, r13
        je t2_LBB17_10
        mov r14, rbx
        mov r12, r13
t2_LBB17_5:
        sub r12, 1
        jb t2_LBB17_9
        mov rdi, qword[r14]
        mov r15, qword[rbx + 8*r13]
        mov qword[rbp - 72], rdi
        push -1
        pop rsi
        mov rdx, r15
        mov ecx, esi
        call strcmp1
        test eax, eax
        jle t2_LBB17_8
        mov qword[r14], r15
        mov rsi, qword[rbp - 72]
        mov qword[rbx + 8*r13], rsi
t2_LBB17_8:
        add r14, 8
        jmp t2_LBB17_5
t2_LBB17_9:
        inc r13
        mov rdx, qword[rbp - 64]
        jmp t2_LBB17_3
t2_LBB17_10:
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        mov qword[rax], rcx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
find_word_ign_sort:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        mov r12d, dword[nwords_ignore]
        test r12d, r12d
        jns t2_LBB18_2
        call build_words_ignore
        mov r12d, dword[nwords_ignore]
t2_LBB18_2:
        push -1
        pop rax
        mov r13d, eax
t2_LBB18_3:
        lea eax, [r13 + 1]
        cmp r12d, eax
        jle t2_LBB18_7
        lea r15d, [r12 + r13]
        shr r15d, 1
        lea rax, [words_ign_sort]
        mov rdx, qword[rax + 8*r15]
        mov rdi, r14
        mov esi, ebx
        push -1
        pop rcx
        call strcmp1
        test eax, eax
        jg t2_LBB18_5
        mov r12d, r15d
        jmp t2_LBB18_3
t2_LBB18_5:
        mov r13d, r15d
        jmp t2_LBB18_3
t2_LBB18_7:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
find_word_ignore:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        call find_word_ign_sort
        cdqe
        lea rcx, [words_ign_sort]
        mov r15, qword[rcx + 8*rax]
        push -1
        pop rcx
        mov rdi, r14
        mov esi, ebx
        mov rdx, r15
        call strcmp1
        xor ecx, ecx
        test eax, eax
        cmove rcx, r15
        mov rax, rcx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
add_word_ignore:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        call find_word_ign_sort
        movsxd r12, eax
        lea r13, [words_ign_sort]
        mov r15, qword[r13 + 8*r12]
        push -1
        pop rcx
        mov rdi, r14
        mov dword[rbp - 44], ebx
        mov esi, ebx
        mov rdx, r15
        call strcmp1
        test eax, eax
        je t2_LBB20_9
        cmp byte[r14], 0
        je t2_LBB20_7
        mov rdi, r14
        mov esi, dword[rbp - 44]
        call strlen1
        cmp eax, 99
        ja t2_LBB20_7
        movsxd rbx, dword[nwords_ignore]
        lea eax, [rbx + 1]
        mov dword[rbp - 48], eax
        cmp eax, 99
        ja t2_LBB20_7
        imul r15, rbx, 100
        lea rax, [words_ignore]
        add r15, rax
        mov rdi, r15
        mov rsi, r14
        mov edx, dword[rbp - 44]
        call strcpy1
        mov esi, dword[rbp - 48]
        mov eax, esi
        imul rdx, rax, 100
        lea rdi, [words_ignore]
        lea rcx, [rdi + rdx]
        mov byte[rdx + rdi], 0
t2_LBB20_5:
        cmp rbx, r12
        jl t2_LBB20_8
        mov rdx, qword[r13 + 8*rbx]
        mov qword[r13 + 8*rbx + 8], rdx
        dec rbx
        jmp t2_LBB20_5
t2_LBB20_8:
        mov qword[r13 + 8*r12], r15
        mov dword[nwords_ignore], esi
        mov qword[r13 + 8*rax], rcx
        mov r15, qword[r13 + 8*r12]
t2_LBB20_9:
        mov rax, r15
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
t2_LBB20_7:
        lea rdi, [t2_L_str_14]
        call fail
push_stack_segment:
        mov eax, dword[nstack_segment]
        cmp rax, 49
        ja t2_LBB21_2
        mov ecx, dword[cursegment]
        lea rdx, [stack_segment]
        mov dword[rdx + 4*rax], ecx
        inc eax
        mov dword[nstack_segment], eax
        ret
t2_LBB21_2:
        push rbp
        mov rbp, rsp
        lea rdi, [t2_L_str_15]
        call fail
pop_stack_segment:
        push rbp
        mov rbp, rsp
        mov eax, dword[nstack_segment]
        test eax, eax
        jle t2_LBB22_2
        dec eax
        mov dword[nstack_segment], eax
t2_LBB22_2:
        cmp eax, 49
        ja t2_LBB22_4
        mov eax, eax
        lea rcx, [stack_segment]
        mov eax, dword[rcx + 4*rax]
        mov dword[cursegment], eax
t2_LBB22_4:
        pop rbp
        ret
newsegment:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[nsegment]
        imul rcx, rax, 144
        lea rdx, [t2_segment]
        mov byte[rcx + rdx], 0
        and dword[rcx + rdx + 100], 0
        lea rsi, [t2_L_str_16]
        mov qword[rcx + rdx + 112], rsi
        lea ecx, [rax + 1]
        mov dword[nsegment], ecx
        mov dword[cursegment], eax
        pop rbp
        ret
tosegment:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        and dword[cursegment], 0
        call strlen1
        cmp eax, 99
        ja t2_LBB24_5
        mov eax, dword[nsegment]
        xor r13d, r13d
        test eax, eax
        mov r12d, 0
        mov dword[rbp - 44], eax
        cmovg r12d, eax
        lea r15, [t2_segment]
t2_LBB24_2:
        cmp r12, r13
        je t2_LBB24_7
        mov rdi, r14
        mov esi, ebx
        mov rdx, r15
        push -1
        pop rcx
        call strcmp1
        test eax, eax
        je t2_LBB24_4
        inc r13
        add r15, 144
        jmp t2_LBB24_2
t2_LBB24_7:
        cmp dword[rbp - 44], 100
        jae t2_LBB24_9
        call newsegment
        movsxd rax, dword[cursegment]
        imul rax, rax, 144
        lea rdi, [t2_segment]
        add rdi, rax
        mov rsi, r14
        mov edx, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp strcpy1
t2_LBB24_4:
        mov dword[cursegment], r13d
t2_LBB24_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
t2_LBB24_9:
        lea rdi, [t2_L_str_17]
        call fail
outsegment:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        movsxd rax, dword[cursegment]
        imul rax, rax, 144
        lea rbx, [t2_segment]
        cmp dword[rax + rbx + 100], 0
        je t2_LBB25_13
        lea rdi, [output_file]
        lea rsi, [t2_L_str_18]
        call write_string
        movsxd rax, dword[cursegment]
        imul rax, rax, 144
        cmp byte[rax + rbx], 0
        je t2_LBB25_3
        lea r14, [output_file]
        push 32
        pop rsi
        mov rdi, r14
        call write_char
        movsxd rax, dword[cursegment]
        imul rsi, rax, 144
        add rsi, rbx
        mov rdi, r14
        call write_string
t2_LBB25_3:
        lea r14, [output_file]
        push 10
        pop rsi
        mov rdi, r14
        call write_char
        movsxd rax, dword[cursegment]
        imul rax, rax, 144
        mov rax, qword[rax + rbx + 120]
        lea r15, [pool]
t2_LBB25_4:
        test rax, rax
        je t2_LBB25_10
        mov r12, rax
        xor r13d, r13d
t2_LBB25_6:
        movsxd rax, dword[r12 + 8]
        cmp r13, rax
        jge t2_LBB25_7
        movsx esi, byte[r12 + r13 + 12]
        mov rdi, r14
        call write_char
        inc r13
        jmp t2_LBB25_6
t2_LBB25_7:
        mov rcx, qword[r12 - 8]
        mov rax, qword[r12]
        cmp rcx, 9
        ja t2_LBB25_4
        mov rdx, qword[r15 + 8*rcx]
        mov qword[r12 - 16], rdx
        add r12, -16
        mov qword[r15 + 8*rcx], r12
        jmp t2_LBB25_4
t2_LBB25_10:
        lea rdi, [output_file]
        lea rsi, [t2_L_str_19]
        call write_string
        movsxd rax, dword[cursegment]
        imul rax, rax, 144
        cmp byte[rax + rbx], 0
        je t2_LBB25_12
        lea r14, [output_file]
        lea rsi, [t2_L_str_20]
        mov rdi, r14
        call write_string
        movsxd rax, dword[cursegment]
        imul rax, rax, 144
        add rbx, rax
        mov rdi, r14
        mov rsi, rbx
        call write_string
t2_LBB25_12:
        lea rdi, [output_file]
        push 10
        pop rsi
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp write_char
t2_LBB25_13:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
transform_label:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test edi, edi
        je t2_LBB26_2
        mov rsi, qword[t2_word]
        movsxd rbx, dword[wordlen]
        lea rdi, [t2_str+8]
        mov rdx, rbx
        call memmove
        lea r14, [t2_str]
        lea rsi, [t2_L_str_21]
        push 8
        pop rdx
        mov rdi, r14
        call memcpy
        mov byte[rbx + r14 + 8], 10
        lea eax, [rbx + 9]
        jmp t2_LBB26_4
t2_LBB26_2:
        test esi, esi
        je t2_LBB26_5
        mov rsi, qword[t2_word]
        movsxd rbx, dword[wordlen]
        lea r14, [t2_str]
        mov rdi, r14
        mov rdx, rbx
        call memmove
        mov word[rbx + r14], 2618
        lea eax, [rbx + 2]
t2_LBB26_4:
        cdqe
        lea rcx, [t2_str]
        mov byte[rax + rcx], 0
t2_LBB26_5:
        movsxd rax, dword[cursegment]
        imul rax, rax, 144
        lea rcx, [t2_segment]
        or dword[rax + rcx + 100], 4
        pop rbx
        pop r14
        pop rbp
        ret
memmove:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp rdi, rsi
        jae t2_LBB27_1
        mov rdi, rbx
        call memcpy
t2_LBB27_5:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
t2_LBB27_1:
        mov rax, rdx
t2_LBB27_2:
        sub rax, 1
        jb t2_LBB27_5
        mov cl, byte[rsi + rdx - 1]
        mov byte[rbx + rdx - 1], cl
        mov rdx, rax
        jmp t2_LBB27_2
t2_L_str:
        db 84,50,70,65,83,77,58,32,112,97,116,104,32,116,111,111,32,108,111,110,103,10,0
t2_L_str_1:
        db 1 dup 0
t2_L_str_2:
        db 85,115,97,103,101,58,32,116,50,102,97,115,109,32,91,105,110,112,117,116,46,97,115,109,124,45,93,32,91,111,117,116,112,117,116,46,97,115,109,124,45,93,10,0
t2_L_str_3:
        db 84,50,70,65,83,77,58,32,105,110,118,97,108,105,100,32,112,97,116,104,10,0
t2_L_str_4:
        db 45,45,104,101,108,112,0
t2_L_str_5:
        db 85,115,97,103,101,58,32,116,50,102,97,115,109,32,91,105,110,112,117,116,46,97,115,109,124,45,93,32,91,111,117,116,112,117,116,46,97,115,109,124,45,93,10,67,111,110,115,111,108,101,32,105,110,112,117,116,32,101,110,100,115,32,119,105,116,104,32,67,116,114,108,43,68,46,32,79,117,116,112,117,116,32,117,115,101,115,32,115,101,103,109,101,110,116,32,97,110,100,32,100,101,102,105,110,101,32,109,97,99,114,111,115,46,10,0
t2_L_str_6:
        db 45,0
t2_L_str_8:
        db 84,50,70,65,83,77,58,32,99,97,110,110,111,116,32,111,112,101,110,32,105,110,112,117,116,10,0
t2_L_str_9:
        db 84,50,70,65,83,77,58,32,101,110,116,101,114,32,115,111,117,114,99,101,44,32,67,116,114,108,43,68,32,116,111,32,102,105,110,105,115,104,10,0
t2_L_str_10:
        db 84,50,70,65,83,77,58,32,99,104,111,111,115,101,32,97,110,111,116,104,101,114,32,111,117,116,112,117,116,32,112,97,116,104,10,0
t2_L_str_11:
        db 83,97,118,101,100,32,0
t2_L_str_12:
        db 69,78,68,0
t2_L_str_13:
        db 84,50,70,65,83,77,58,32,116,111,111,32,109,97,110,121,32,119,111,114,100,115,32,111,110,32,97,32,108,105,110,101,10,0
t2_L_str_14:
        db 84,50,70,65,83,77,58,32,109,97,99,114,111,32,111,114,32,115,101,103,109,101,110,116,32,108,105,109,105,116,32,101,120,99,101,101,100,101,100,10,0
t2_L_str_15:
        db 84,50,70,65,83,77,58,32,115,101,103,109,101,110,116,32,110,101,115,116,105,110,103,32,116,111,111,32,100,101,101,112,10,0
t2_L_str_16:
        db 115,101,103,109,101,110,116,0
t2_L_str_17:
        db 84,50,70,65,83,77,58,32,116,111,111,32,109,97,110,121,32,115,101,103,109,101,110,116,115,10,0
t2_L_str_18:
        db 10,115,101,103,109,101,110,116,0
t2_L_str_19:
        db 101,110,100,115,101,103,0
t2_L_str_20:
        db 32,32,0
t2_L_str_21:
        db 110,101,120,116,100,101,102,32,0
t2_L_str_23:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,111,117,116,112,117,116,10,0
t2_L_str_24:
        db 87,114,105,116,101,32,102,97,105,108,101,100,10,0
t2_L_str_25:
        db 67,97,110,110,111,116,32,99,111,109,109,105,116,32,111,117,116,112,117,116,10,0
t2_L_str_26:
        db 97,108,105,103,110,0
t2_L_str_27:
        db 110,101,119,100,101,102,10,0
t2_L_str_28:
        db 101,110,100,100,101,102,10,0
t2_L_str_29:
        db 110,101,119,100,101,102,32,32,0
t2_L_str_30:
        db 100,101,102,105,110,101,32,32,0
t2_L_str_31:
        db 100,98,0
t2_L_str_32:
        db 100,117,112,0
t2_L_str_33:
        db 112,116,114,0
t2_L_str_34:
        db 10,73,95,69,78,68,58,10,0
t2_L_str_35:
        db 10,97,108,105,103,110,32,48,120,49,48,10,85,95,69,78,68,58,10,0
t2_L_str_36:
        db 8,32,8,0
t2_L_str_37:
        db 84,50,70,65,83,77,58,32,108,105,110,101,32,116,111,111,32,108,111,110,103,10,0
t2_L_str_38:
        db 84,50,70,65,83,77,58,32,114,101,97,100,32,102,97,105,108,101,100,10,0
t2_L_str_39:
        db 84,50,70,65,83,77,58,32,78,85,76,32,105,110,32,105,110,112,117,116,10,0
align 16
t2_initial:
        align 16
        words_ignore = t2_rw + ($ - t2_initial)
        db 63,100,101,98,117,103,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 105,102,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 105,102,100,101,102,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 105,102,110,100,101,102,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 101,110,100,105,102,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 109,97,99,114,111,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 101,110,100,109,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 100,103,114,111,117,112,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 97,115,115,117,109,101,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 115,101,103,109,101,110,116,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 101,110,100,115,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 112,117,98,108,105,99,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 112,114,111,99,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 101,110,100,112,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 101,120,116,114,110,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 109,111,100,101,108,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 108,97,98,101,108,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 101,110,100,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 8200 dup 0
        align 8
        WI_END = t2_rw + ($ - t2_initial)
        dq t2_L_str_12
        align 4
        nwords_ignore = t2_rw + ($ - t2_initial)
        dd 4294967295
t2_initial_end:
align 8
t2_constructors:
t2_constructors_end:
virtual at tool_bss
        align 16
args:
        rb 4096
        align 8
diagnostics:
        rb 40
        align 8
input_file:
        rb 40
        align 8
output_file:
        rb 40
        align 16
t2_word:
        rb 800
        align 16
wordlen:
        rb 400
        align 16
words_ign_sort:
        rb 800
        align 4
nsegment:
        dd 0
        align 4
cursegment:
        dd 0
        align 4
nstack_segment:
        dd 0
        align 16
stack_segment:
        rb 200
        align 16
t2_segment:
        rb 14400
        align 16
t2_str:
        rb 20000
        align 16
pool:
        rb 80
        align 8
used:
        rb 8
        align 8
capacity:
        rb 8
        align 8
heap_base:
        rb 8
        align 16
console:
        rb 512
        align 4
pending:
        rb 4
        align 4
skip_lf:
        rb 1
        align 4
finished:
        rb 1
        align 4
pos:
        rb 4
        align 4
input_end:
        rb 4
        align 16
buffer:
        rb 4096
align 16
t2_rw:
        rb t2_initial_end - t2_initial
assert $ <= 0x1007ef000
end virtual
