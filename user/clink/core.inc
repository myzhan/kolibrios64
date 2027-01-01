; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 248
        xor ebx, ebx
        mov r15d, 0
        test rdi, rdi
        je clink_LBB0_24
        push 1
        pop r10
        xor r15d, r15d
        lea rax, [arguments]
        lea rcx, [paths]
        xor edx, edx
clink_LBB0_2:
        mov r8b, byte[rdi]
        test r8b, r8b
        je clink_LBB0_23
        lea rsi, [rax + rdx]
        jmp clink_LBB0_5
clink_LBB0_4:
        mov r8b, byte[rdi + 1]
        inc rdi
clink_LBB0_5:
        cmp r8b, 9
        je clink_LBB0_4
        movzx r9d, r8b
        cmp r9d, 32
        je clink_LBB0_4
        test r9d, r9d
        je clink_LBB0_23
        mov r14, r10
        xor r10d, r10d
        mov r9, rdx
clink_LBB0_9:
        test r8b, r8b
        je clink_LBB0_20
        test r10d, r10d
        je clink_LBB0_12
        cmp r8b, 34
        jne clink_LBB0_15
        jmp clink_LBB0_18
clink_LBB0_12:
        cmp r8b, 34
        je clink_LBB0_18
        movzx r11d, r8b
        cmp r11d, 9
        je clink_LBB0_20
        cmp r11d, 32
        je clink_LBB0_20
clink_LBB0_15:
        cmp r8b, 32
        jb clink_LBB0_60
        cmp r9, 4094
        jg clink_LBB0_60
        mov byte[r9 + rax], r8b
        inc r9
        jmp clink_LBB0_19
clink_LBB0_18:
        xor r8d, r8d
        test r10d, r10d
        sete r8b
        mov r10d, r8d
clink_LBB0_19:
        mov r8b, byte[rdi + 1]
        inc rdi
        jmp clink_LBB0_9
clink_LBB0_20:
        test r10d, r10d
        jne clink_LBB0_60
        cmp r9, rdx
        mov r10, r14
        je clink_LBB0_106
        mov byte[r9 + rax], 0
        inc r9
        mov qword[rcx + 8*r15], rsi
        inc r15
        mov rdx, r9
        jmp clink_LBB0_2
clink_LBB0_23:
        test r15d, r15d
        js clink_LBB0_106
clink_LBB0_24:
        mov eax, dword[ndirs]
        mov qword[rbp - 136], rax
        lea rdx, [paths]
        push 1
        pop r10
        xor eax, eax
        mov qword[rbp - 88], rax
        xor r14d, r14d
        xor eax, eax
        mov qword[rbp - 48], r15
clink_LBB0_25:
        mov r12d, ebx
        cmp r14d, r15d
        jge clink_LBB0_57
        movsxd rcx, r14d
        mov r13, qword[rdx + 8*rcx]
        test eax, eax
        je clink_LBB0_28
        inc ebx
        mov qword[rdx + 8*r12], r13
        mov eax, r10d
        jmp clink_LBB0_46
clink_LBB0_28:
        mov r15, r10
        mov rdi, r13
        lea rsi, [clink_L_str]
        call same
        test eax, eax
        je clink_LBB0_30
        mov r10, r15
        mov eax, r10d
        lea rdx, [paths]
        jmp clink_LBB0_45
clink_LBB0_30:
        mov rdi, r13
        lea rsi, [clink_L_str_1]
        call same
        test eax, eax
        je clink_LBB0_32
        mov byte[strict], 1
        jmp clink_LBB0_43
clink_LBB0_32:
        mov rdi, r13
        lea rsi, [clink_L_str_2]
        call same
        test eax, eax
        jne clink_LBB0_61
        mov rdi, r13
        lea rsi, [clink_L_str_3]
        call same
        test eax, eax
        jne clink_LBB0_61
        mov rdi, r13
        lea rsi, [clink_L_str_4]
        call same
        test eax, eax
        jne clink_LBB0_61
        cmp byte[r13], 45
        jne clink_LBB0_39
        movzx eax, byte[r13 + 1]
        mov ecx, eax
        or ecx, 32
        cmp ecx, 108
        jne clink_LBB0_39
        cmp byte[r13 + 2], 0
        lea rdx, [paths]
        je clink_LBB0_47
        add r13, 2
        mov r10, r15
        jmp clink_LBB0_49
clink_LBB0_39:
        mov rdi, r13
        lea rsi, [clink_L_str_5]
        call same
        test eax, eax
        jne clink_LBB0_42
        mov rdi, r13
        lea rsi, [clink_L_str_6]
        call same
        test eax, eax
        jne clink_LBB0_42
        mov rdi, r13
        lea rsi, [clink_L_str_7]
        call same
        test eax, eax
        je clink_LBB0_52
clink_LBB0_42:
        mov byte[verbose], 1
clink_LBB0_43:
        xor eax, eax
        lea rdx, [paths]
clink_LBB0_44:
        mov r10, r15
clink_LBB0_45:
        mov r15, qword[rbp - 48]
clink_LBB0_46:
        inc r14d
        jmp clink_LBB0_25
clink_LBB0_47:
        inc r14d
        cmp r14d, dword[rbp - 48]
        mov r10, r15
        je clink_LBB0_106
        movsxd rcx, r14d
        mov r13, qword[rdx + 8*rcx]
clink_LBB0_49:
        cmp al, 76
        mov r15, qword[rbp - 48]
        jne clink_LBB0_51
        mov rcx, qword[rbp - 136]
        mov eax, ecx
        inc ecx
        mov dword[ndirs], ecx
        lea rsi, [dirs]
        mov qword[rsi + 8*rax], r13
        xor eax, eax
        mov qword[rbp - 136], rcx
        jmp clink_LBB0_46
clink_LBB0_51:
        lea rax, [tool_main.library_arg]
        mov byte[r12 + rax], 1
        inc ebx
        mov qword[rdx + 8*r12], r13
        xor eax, eax
        jmp clink_LBB0_46
clink_LBB0_52:
        mov rdi, r13
        lea rsi, [clink_L_str_8]
        call same
        test eax, eax
        je clink_LBB0_56
        inc r14d
        cmp r14d, dword[rbp - 48]
        lea rdx, [paths]
        mov r10, r15
        je clink_LBB0_106
        cmp qword[rbp - 88], 0
        jne clink_LBB0_106
        movsxd rax, r14d
        mov rax, qword[rdx + 8*rax]
        mov qword[rbp - 88], rax
        xor eax, eax
        jmp clink_LBB0_45
clink_LBB0_56:
        inc ebx
        lea rdx, [paths]
        mov qword[rdx + 8*r12], r13
        xor eax, eax
        jmp clink_LBB0_44
clink_LBB0_57:
        test ebx, ebx
        je clink_LBB0_61
        mov r14, r10
        mov rax, qword[rbp - 88]
        test rax, rax
        lea rbx, [clink_L_str_9]
        cmovne rbx, rax
        mov edi, 67108864
        call workspace
        mov qword[inputs], rax
        mov edi, 67108864
        call workspace
        mov qword[result], rax
        mov edi, 8388608
        call workspace
        mov qword[regions], rax
        mov edi, 23068672
        call workspace
        mov qword[parts], rax
        movq xmm0, qword[inputs]
        movq xmm1, qword[result]
        punpcklqdq xmm1, xmm0
        movq xmm0, rax
        movq xmm2, qword[regions]
        punpcklqdq xmm2, xmm0
        pxor xmm0, xmm0
        pcmpeqd xmm2, xmm0
        pcmpeqd xmm1, xmm0
        movdqa xmm0, xmm1
        shufps xmm0, xmm2, 221
        shufps xmm1, xmm2, 136
        andps xmm1, xmm0
        movmskps eax, xmm1
        test eax, eax
        je clink_LBB0_63
        lea rdi, [clink_L_str_10]
        call print
clink_LBB0_60:
        mov r10, r14
        jmp clink_LBB0_106
clink_LBB0_61:
        call usage
clink_LBB0_62:
        xor r10d, r10d
        jmp clink_LBB0_106
clink_LBB0_63:
        xor edx, edx
        lea rax, [paths]
        mov qword[rbp - 192], rbx
clink_LBB0_64:
        cmp rdx, r12
        je clink_LBB0_107
        lea rcx, [tool_main.library_arg]
        cmp byte[rdx + rcx], 0
        mov qword[rbp - 128], rdx
        mov r14, qword[rax + 8*rdx]
        je clink_LBB0_72
        mov al, byte[r14]
        xor edi, edi
        mov byte[rbp - 88], al
        cmp al, 58
        sete dil
        add rdi, r14
        mov qword[rbp - 48], rdi
        call length
        mov qword[rbp - 80], rax
        test eax, eax
        je clink_LBB0_104
        mov eax, dword[rbp - 80]
        xor ecx, ecx
clink_LBB0_68:
        cmp rax, rcx
        je clink_LBB0_82
        mov rdx, qword[rbp - 48]
        movzx edx, byte[rdx + rcx]
        add edx, -47
        cmp edx, 45
        ja clink_LBB0_71
        mov rsi, 35184372090881
        bt rsi, rdx
        jb clink_LBB0_104
clink_LBB0_71:
        inc rcx
        jmp clink_LBB0_68
clink_LBB0_72:
        test r14, r14
        je clink_LBB0_104
clink_LBB0_73:
        mov rdi, qword[rbp - 192]
        lea rsi, [same_path.src]
        call normalize
        test eax, eax
        je clink_LBB0_104
        mov rdi, r14
        lea rsi, [same_path.dst]
        call normalize
        test eax, eax
        je clink_LBB0_104
        lea rdi, [same_path.src]
        lea rsi, [same_path.dst]
        call same
        test eax, eax
        jne clink_LBB0_104
        lea rax, [tool_main.library_arg]
        mov rcx, qword[rbp - 128]
        mov r15b, byte[rcx + rax]
        mov rdi, r14
        lea rsi, [rbp - 256]
        call snapshot
        test rax, rax
        je clink_LBB0_104
        mov r13d, dword[rbp - 256]
        cmp r13d, 8
        jb clink_LBB0_104
        mov rbx, rax
        mov rdi, rax
        lea rsi, [clink_L_str_19]
        push 8
        pop rdx
        call equal_bytes
        xor ecx, ecx
        test eax, eax
        jne clink_LBB0_80
        mov rdi, rbx
        lea rsi, [clink_L_str_20]
        push 8
        pop rdx
        call equal_bytes
        push 1
        pop rcx
        test eax, eax
        je clink_LBB0_98
clink_LBB0_80:
        mov rdi, r14
        mov rsi, rbx
        mov edx, r13d
        mov r8, qword[rbp - 192]
        call read_archive
        test eax, eax
        je clink_LBB0_104
clink_LBB0_81:
        mov rdx, qword[rbp - 128]
        inc rdx
        lea rax, [paths]
        jmp clink_LBB0_64
clink_LBB0_82:
        xor eax, eax
        cmp byte[rbp - 88], 58
        setne al
        lea eax, [rax + 4*rax]
        mov rcx, qword[rbp - 80]
        add eax, ecx
        add eax, 2
        mov qword[rbp - 136], rax
        xor r15d, r15d
        mov r13d, dword[ndirs]
clink_LBB0_83:
        cmp r15d, r13d
        ja clink_LBB0_104
        lea r14, [clink_L_str_17]
        je clink_LBB0_86
        mov eax, r15d
        lea rcx, [dirs]
        mov r14, qword[rcx + 8*rax]
clink_LBB0_86:
        mov rdi, r14
        call length
        mov ebx, eax
        mov rax, qword[rbp - 136]
        add eax, ebx
        cmp eax, 4096
        ja clink_LBB0_97
        lea r13, [find_library.path]
        mov rdi, r13
        mov rsi, r14
        mov edx, ebx
        call copy_bytes
        test ebx, ebx
        je clink_LBB0_90
        lea eax, [rbx - 1]
        cmp byte[r14 + rax], 47
        je clink_LBB0_91
        mov eax, ebx
        inc ebx
        mov byte[rax + r13], 47
        jmp clink_LBB0_91
clink_LBB0_90:
        xor ebx, ebx
clink_LBB0_91:
        cmp byte[rbp - 88], 58
        je clink_LBB0_93
        mov edi, ebx
        add rdi, r13
        lea rsi, [clink_L_str_18]
        push 3
        pop rdx
        call copy_bytes
        add ebx, 3
clink_LBB0_93:
        mov edi, ebx
        add rdi, r13
        mov rsi, qword[rbp - 48]
        mov r14, qword[rbp - 80]
        mov edx, r14d
        call copy_bytes
        add ebx, r14d
        cmp byte[rbp - 88], 58
        je clink_LBB0_95
        lea eax, [rbx + 1]
        mov ecx, ebx
        mov byte[rcx + r13], 46
        add ebx, 2
        mov byte[rax + r13], 97
clink_LBB0_95:
        mov eax, ebx
        mov byte[rax + r13], 0
        push 34
        pop rdi
        mov rsi, r13
        lea rdx, [rbp - 256]
        push 40
        pop rcx
        call clink_mutate
        mov r13d, dword[ndirs]
        test rax, rax
        jne clink_LBB0_97
        test byte[rbp - 256], 16
        je clink_LBB0_103
clink_LBB0_97:
        inc r15d
        jmp clink_LBB0_83
clink_LBB0_98:
        test r15b, r15b
        jne clink_LBB0_104
        mov eax, dword[module_count]
        cmp eax, 256
        je clink_LBB0_104
        imul rdi, rax, 48
        lea rax, [mods]
        add rdi, rax
        mov rsi, r14
        mov rdx, rbx
        mov ecx, r13d
        call read_module
        test eax, eax
        je clink_LBB0_104
        inc dword[module_count]
        cmp byte[verbose], 1
        jne clink_LBB0_81
        lea rdi, [clink_L_str_21]
        call print
        mov rdi, r14
        call print
        lea rdi, [clink_L_str_12]
        call print
        jmp clink_LBB0_81
clink_LBB0_103:
        lea r14, [find_library.path]
        jmp clink_LBB0_73
clink_LBB0_104:
        lea rdi, [clink_L_str_11]
        call print
        lea rax, [paths]
        mov rcx, qword[rbp - 128]
        mov rdi, qword[rax + 8*rcx]
        call print
        lea rdi, [clink_L_str_12]
clink_LBB0_105:
        call print
        push 1
        pop r10
clink_LBB0_106:
        mov eax, r10d
        add rsp, 248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB0_107:
        mov eax, dword[module_count]
        mov qword[rbp - 136], rax
        test rax, rax
        je clink_LBB0_239
        mov ebx, dword[nmap]
        mov edi, ebx
        call table_mask
        mov dword[symbol_mask], eax
        mov edi, dword[nparts]
        call table_mask
        mov dword[part_mask], eax
        shl ebx, 2
        mov edi, ebx
        call workspace
        mov qword[mapping], rax
        mov edi, dword[nmap]
        call workspace
        mov qword[weak_state], rax
        imul edi, dword[nparts], 40
        call workspace
        mov qword[groups], rax
        mov eax, dword[symbol_mask]
        lea edi, [4*rax + 4]
        call workspace
        mov qword[buckets], rax
        mov eax, dword[part_mask]
        lea edi, [4*rax + 4]
        call workspace
        mov qword[comdats], rax
        mov eax, dword[part_mask]
        lea edi, [4*rax + 4]
        call workspace
        mov qword[rbp - 128], rax
        mov qword[by_name], rax
        mov rax, qword[groups]
        movq xmm0, qword[mapping]
        movq xmm1, qword[weak_state]
        punpcklqdq xmm1, xmm0
        movq xmm0, qword[buckets]
        mov qword[rbp - 56], rax
        movq xmm2, rax
        punpcklqdq xmm2, xmm0
        pxor xmm0, xmm0
        pcmpeqd xmm2, xmm0
        pcmpeqd xmm1, xmm0
        movdqa xmm0, xmm1
        shufps xmm0, xmm2, 221
        shufps xmm1, xmm2, 136
        andps xmm1, xmm0
        movmskps eax, xmm1
        test eax, eax
        jne clink_LBB0_239
        mov rax, qword[comdats]
        mov qword[rbp - 88], rax
        test rax, rax
        je clink_LBB0_239
        cmp qword[rbp - 128], 0
        je clink_LBB0_239
        mov rax, qword[parts]
        mov qword[rbp - 48], rax
        xor ecx, ecx
        lea rdx, [nparts]
        mov rax, qword[rbp - 136]
clink_LBB0_112:
        cmp rcx, rax
        je clink_LBB0_137
        imul rbx, rcx, 48
        inc rcx
        mov qword[rbp - 80], rcx
        cmp rcx, rax
        lea rcx, [mods]
        lea r12, [rbx + rcx + 76]
        mov rax, r12
        cmove rax, rdx
        mov r13d, dword[rax]
        add rbx, rcx
        sub r13d, dword[r12 - 48]
        xor r15d, r15d
clink_LBB0_114:
        mov edx, dword[r12 - 52]
        sub edx, r15d
        jbe clink_LBB0_136
        mov ecx, dword[r12 - 36]
        mov esi, ecx
        imul esi, r15d
        add rsi, qword[rbx]
        cmp rcx, 20
        jne clink_LBB0_117
        mov eax, dword[rsi + 12]
        jmp clink_LBB0_118
clink_LBB0_117:
        movzx edi, word[rsi + 12]
        lea eax, [rdi - 65536]
        cmp edi, 65534
        cmovb eax, edi
clink_LBB0_118:
        lea edi, [rcx - 1]
        movzx edi, byte[rdi + rsi]
        cmp edx, edi
        jbe clink_LBB0_239
        add r15d, edi
        inc r15d
        lea edx, [rax - 1]
        cmp edx, r13d
        jae clink_LBB0_114
        mov edx, dword[r12 - 48]
        imul r14, rdx, 88
        add r14, qword[rbp - 48]
        mov r8d, eax
        imul r8, r8, 88
        test byte[r8 + r14 - 47], 16
        je clink_LBB0_114
        add r14, r8
        lea r8d, [rcx - 2]
        mov r8b, byte[rsi + r8]
        cmp r8b, 3
        jne clink_LBB0_132
        cmp dil, 1
        jne clink_LBB0_132
        movzx edi, byte[rsi + rcx + 14]
        test edi, edi
        je clink_LBB0_114
        cmp dil, 7
        ja clink_LBB0_239
        cmp dword[r14 - 44], 0
        jne clink_LBB0_239
        mov dword[r14 - 44], edi
        cmp edi, 5
        jne clink_LBB0_114
        movzx edi, word[rsi + rcx + 12]
        cmp rcx, 20
        jne clink_LBB0_129
        movzx ecx, word[rsi + rcx + 16]
        shl ecx, 16
        or ecx, edi
        mov edi, ecx
clink_LBB0_129:
        lea ecx, [rdi - 1]
        cmp ecx, r13d
        jae clink_LBB0_239
        cmp edi, eax
        je clink_LBB0_239
        lea eax, [rdx + rdi]
        dec eax
        mov dword[r14 - 40], eax
        jmp clink_LBB0_114
clink_LBB0_132:
        cmp r8b, 2
        jne clink_LBB0_114
        cmp qword[r14 - 64], 0
        jne clink_LBB0_114
        lea rdx, [r14 - 52]
        mov rdi, rbx
        mov qword[rbp - 64], rdx
        call input_name
        mov qword[r14 - 64], rax
        test rax, rax
        je clink_LBB0_239
        mov rax, qword[rbp - 64]
        cmp dword[rax], 0
        jne clink_LBB0_114
        jmp clink_LBB0_239
clink_LBB0_136:
        mov rax, qword[rbp - 136]
        lea rdx, [nparts]
        mov rcx, qword[rbp - 80]
        jmp clink_LBB0_112
clink_LBB0_137:
        mov eax, dword[part_mask]
        mov dword[rbp - 80], eax
        xor edx, edx
clink_LBB0_138:
        mov eax, dword[nparts]
        cmp rdx, rax
        jae clink_LBB0_171
        imul rcx, rdx, 88
        mov rax, qword[rbp - 48]
        test byte[rax + rcx + 41], 16
        je clink_LBB0_170
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + rcx + 44]
        cmp eax, 5
        je clink_LBB0_170
        mov qword[rbp - 72], rcx
        mov qword[rbp - 96], rdx
        mov dword[rbp - 112], eax
        test eax, eax
        je clink_LBB0_239
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        mov rax, qword[rax + rcx + 24]
        mov qword[rbp - 64], rax
        test rax, rax
        je clink_LBB0_239
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        lea rdx, [rax + rcx]
        mov qword[rbp - 104], rdx
        mov r14d, dword[rax + rcx + 36]
        mov rdi, qword[rbp - 64]
        mov esi, r14d
        call name_hash
        mov r15d, eax
clink_LBB0_144:
        mov ebx, r15d
        and ebx, dword[rbp - 80]
        mov rax, qword[rbp - 88]
        mov r12d, dword[rax + 4*rbx]
        test r12d, r12d
        je clink_LBB0_148
        lea eax, [r12 - 1]
        imul r13, rax, 88
        mov rax, qword[rbp - 48]
        cmp dword[rax + r13 + 36], r14d
        jne clink_LBB0_147
        mov rax, qword[rbp - 48]
        mov rsi, qword[rax + r13 + 24]
        mov rdi, qword[rbp - 64]
        mov edx, r14d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_150
clink_LBB0_147:
        inc r15d
        jmp clink_LBB0_144
clink_LBB0_148:
        mov rdx, qword[rbp - 96]
        lea eax, [rdx + 1]
clink_LBB0_149:
        mov rcx, qword[rbp - 88]
        mov dword[rcx + 4*rbx], eax
        jmp clink_LBB0_170
clink_LBB0_150:
        cmp dword[rbp - 112], 1
        je clink_LBB0_239
        mov rax, qword[rbp - 48]
        mov ecx, dword[rbp - 112]
        cmp dword[rax + r13 + 44], ecx
        jne clink_LBB0_239
        mov eax, dword[rbp - 112]
        cmp eax, 7
        je clink_LBB0_168
        cmp eax, 4
        je clink_LBB0_157
        cmp eax, 6
        je clink_LBB0_166
        cmp eax, 3
        jne clink_LBB0_169
        mov rcx, qword[rbp - 48]
        mov rax, qword[rbp - 72]
        mov eax, dword[rcx + rax + 60]
        cmp eax, dword[rcx + r13 + 60]
        je clink_LBB0_169
        jmp clink_LBB0_239
clink_LBB0_157:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        mov edx, dword[rax + rcx + 60]
        cmp edx, dword[rax + r13 + 60]
        jne clink_LBB0_239
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        mov ebx, dword[rax + rcx + 72]
        cmp ebx, dword[rax + r13 + 72]
        jne clink_LBB0_239
        mov rax, qword[rbp - 48]
        add rax, r13
        mov rcx, qword[rbp - 104]
        mov rdi, qword[rcx]
        test rdi, rdi
        setne cl
        mov rsi, qword[rax]
        test rsi, rsi
        sete al
        cmp cl, al
        je clink_LBB0_239
        test rdi, rdi
        je clink_LBB0_162
        call equal_bytes
        test eax, eax
        je clink_LBB0_239
clink_LBB0_162:
        mov rcx, qword[rbp - 48]
        mov rax, qword[rbp - 72]
        add rax, rcx
        add rax, 8
        add rcx, r13
        add rcx, 8
        imul rdx, rbx, 10
        add rdx, 10
        xor esi, esi
clink_LBB0_163:
        lea rdi, [rsi + 10]
        cmp rdx, rdi
        je clink_LBB0_169
        mov r8, qword[rax]
        and esi, -2
        mov r9, qword[rcx]
        mov r10d, dword[r8 + rsi]
        cmp r10d, dword[r9 + rsi]
        jne clink_LBB0_239
        movzx r8d, word[r8 + rsi + 8]
        cmp r8w, word[r9 + rsi + 8]
        mov rsi, rdi
        je clink_LBB0_163
        jmp clink_LBB0_239
clink_LBB0_166:
        mov rcx, qword[rbp - 48]
        mov rax, qword[rbp - 72]
        mov eax, dword[rcx + rax + 60]
        cmp eax, dword[rcx + r13 + 60]
        jbe clink_LBB0_169
clink_LBB0_167:
        mov rdx, qword[rbp - 96]
        lea eax, [rdx + 1]
        mov rcx, qword[rbp - 48]
        mov dword[rcx + r13 + 52], eax
        jmp clink_LBB0_149
clink_LBB0_168:
        mov rcx, qword[rbp - 48]
        mov rax, qword[rbp - 72]
        mov eax, dword[rcx + rax + 56]
        cmp eax, dword[rcx + r13 + 56]
        ja clink_LBB0_167
clink_LBB0_169:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        mov dword[rax + rcx + 52], r12d
        mov rdx, qword[rbp - 96]
clink_LBB0_170:
        inc rdx
        jmp clink_LBB0_138
clink_LBB0_171:
        xor ecx, ecx
        mov r8, qword[rbp - 48]
clink_LBB0_172:
        cmp rcx, rax
        je clink_LBB0_181
        imul rdx, rcx, 88
        add rdx, qword[rbp - 48]
        mov rsi, rdx
clink_LBB0_174:
        mov edi, dword[rsi + 84]
        cmp dword[rsi + 44], 5
        jne clink_LBB0_177
        test edi, edi
        jne clink_LBB0_177
        mov dword[rsi + 84], 1
        mov esi, dword[rsi + 48]
        imul rdi, rsi, 88
        lea rsi, [r8 + rdi]
        test byte[r8 + rdi + 41], 16
        jne clink_LBB0_174
        jmp clink_LBB0_239
clink_LBB0_177:
        cmp edi, 1
        je clink_LBB0_239
clink_LBB0_178:
        cmp dword[rdx + 84], 1
        jne clink_LBB0_180
        mov edi, dword[rsi + 52]
        mov dword[rdx + 52], edi
        mov dword[rdx + 84], 2
        mov edx, dword[rdx + 48]
        imul rdx, rdx, 88
        add rdx, qword[rbp - 48]
        jmp clink_LBB0_178
clink_LBB0_180:
        inc rcx
        jmp clink_LBB0_172
clink_LBB0_181:
        mov ecx, dword[nsecs]
        mov qword[rbp - 64], rcx
        xor ecx, ecx
        mov qword[rbp - 72], rcx
clink_LBB0_182:
        mov eax, eax
        cmp qword[rbp - 72], rax
        jae clink_LBB0_206
        imul rcx, qword[rbp - 72], 88
        mov rax, qword[rbp - 48]
        mov qword[rbp - 88], rcx
        cmp dword[rax + rcx + 52], 0
        je clink_LBB0_185
        mov rax, qword[rbp - 64]
        mov dword[rbp - 96], eax
        jmp clink_LBB0_203
clink_LBB0_185:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 88]
        mov edx, dword[rax + rcx + 40]
        mov ecx, edx
        shr ecx, 20
        and ecx, 15
        push 5
        pop rax
        cmove ecx, eax
        mov qword[rbp - 152], rcx
        dec ecx
        push 1
        pop rax
        shl eax, cl
        mov qword[rbp - 168], rax
        mov dword[rbp - 104], edx
        bt edx, 12
        mov eax, dword[rbp - 64]
        mov qword[rbp - 96], rax
        jb clink_LBB0_191
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 88]
        mov rdi, qword[rax + rcx + 16]
        mov r15d, dword[rax + rcx + 32]
        mov qword[rbp - 112], rdi
        mov esi, r15d
        call name_hash
        mov r14d, eax
        mov rsi, qword[rbp - 56]
clink_LBB0_187:
        mov eax, r14d
        and eax, dword[rbp - 80]
        mov rcx, qword[rbp - 128]
        mov r13d, dword[rcx + 4*rax]
        test r13d, r13d
        je clink_LBB0_192
        dec r13d
        imul r12, r13, 40
        cmp dword[rsi + r12 + 32], r15d
        jne clink_LBB0_190
        mov rbx, qword[rsi + r12 + 24]
        mov rdi, rbx
        mov rsi, qword[rbp - 112]
        mov edx, r15d
        call equal_bytes
        mov rsi, qword[rbp - 56]
        test eax, eax
        jne clink_LBB0_204
clink_LBB0_190:
        inc r14d
        jmp clink_LBB0_187
clink_LBB0_191:
        mov r13, qword[rbp - 96]
        imul rax, r13, 40
        add rax, qword[rbp - 56]
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 88]
        mov rax, qword[rax + rcx + 16]
        mov qword[rbp - 112], rax
        jmp clink_LBB0_193
clink_LBB0_192:
        mov rcx, qword[rbp - 64]
        inc ecx
        mov rdx, qword[rbp - 128]
        mov dword[rdx + 4*rax], ecx
        mov r13, qword[rbp - 96]
        imul rax, r13, 40
        add rax, rsi
        mov qword[rbp - 120], rax
clink_LBB0_193:
        mov rax, qword[rbp - 64]
        inc eax
        mov dword[rbp - 96], eax
        mov dword[nsecs], eax
        imul rax, r13, 40
        mov rdx, qword[rbp - 56]
        mov rbx, qword[rbp - 112]
        mov qword[rdx + rax + 24], rbx
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rbp - 88]
        mov r15d, dword[rcx + rsi + 32]
        mov dword[rdx + rax + 32], r15d
        mov ecx, dword[rbp - 104]
        mov dword[rdx + rax + 4], ecx
        mov eax, ecx
clink_LBB0_194:
        mov ecx, eax
        xor ecx, dword[rbp - 104]
        test cl, -32
        jne clink_LBB0_239
        imul r13, r13, 40
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 88]
        mov edx, dword[rcx + rdx + 72]
        mov rcx, qword[rbp - 56]
        mov r14d, dword[rcx + r13 + 16]
        mov ecx, 6710886
        sub ecx, r14d
        cmp edx, ecx
        ja clink_LBB0_239
        mov r12d, edx
        mov ecx, eax
        shr ecx, 20
        and ecx, 15
        push 5
        pop rdx
        cmove ecx, edx
        mov rdx, qword[rbp - 56]
        add rdx, r13
        add rdx, 4
        or eax, dword[rbp - 104]
        and eax, -15728641
        mov rsi, qword[rbp - 152]
        cmp esi, ecx
        cmova ecx, esi
        shl ecx, 20
        or ecx, eax
        mov dword[rdx], ecx
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 88]
        mov dword[rax + rdx + 64], ecx
        cmp r15d, 13
        jne clink_LBB0_200
        mov rdi, rbx
        lea rsi, [clink_L_str_59]
        push 13
        pop rdx
        call equal_bytes
        test eax, eax
        je clink_LBB0_200
        mov eax, dword[rbp - 104]
        and eax, 4224
        or r12d, eax
        jne clink_LBB0_239
        mov rdx, qword[rbp - 120]
        mov qword[addrsig], rdx
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 88]
        mov eax, dword[rax + rcx + 60]
        add dword[rdx], eax
        jmp clink_LBB0_203
clink_LBB0_200:
        mov rax, qword[rbp - 120]
        mov eax, dword[rax]
        mov rsi, qword[rbp - 168]
        add eax, esi
        dec eax
        neg esi
        and esi, eax
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 88]
        mov dword[rax + rcx + 68], esi
        js clink_LBB0_239
        mov rdx, rsi
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 88]
        mov eax, dword[rax + rcx + 60]
        mov ecx, edx
        xor ecx, 2147483647
        cmp eax, ecx
        ja clink_LBB0_239
        mov rcx, qword[rbp - 56]
        add rcx, r13
        add rcx, 16
        add eax, edx
        mov rdx, qword[rbp - 120]
        mov dword[rdx], eax
        add r14d, r12d
        mov dword[rcx], r14d
clink_LBB0_203:
        inc qword[rbp - 72]
        mov eax, dword[nparts]
        mov ecx, dword[rbp - 96]
        mov qword[rbp - 64], rcx
        jmp clink_LBB0_182
clink_LBB0_204:
        lea rax, [rsi + r12]
        mov qword[rbp - 120], rax
        cmp r13d, dword[rbp - 64]
        je clink_LBB0_193
        mov rax, qword[rbp - 56]
        mov eax, dword[rax + r12 + 4]
        mov rcx, qword[rbp - 64]
        mov dword[rbp - 96], ecx
        mov ecx, r13d
        mov qword[rbp - 64], rcx
        jmp clink_LBB0_194
clink_LBB0_206:
        cmp dword[rbp - 64], 65280
        jb clink_LBB0_208
        mov byte[out_stride], 1
        jmp clink_LBB0_209
clink_LBB0_208:
        cmp byte[out_stride], 1
        jne clink_LBB0_210
clink_LBB0_209:
        push 8
        pop rbx
        imul eax, dword[rbp - 64], 40
        add eax, 56
        mov dword[out_used], eax
        mov rdi, qword[result]
        mov dword[rdi + 2], 196607
        movzx eax, word[machine]
        mov word[rdi + 6], ax
        add rdi, 12
        lea rsi, [big_uuid]
        push 16
        pop rdx
        call copy_bytes
        mov rax, qword[result]
        mov ecx, dword[nsecs]
        mov qword[rbp - 64], rcx
        mov dword[rax + 44], ecx
        mov cl, 1
        mov dword[rbp - 128], ecx
        push 56
        pop rcx
        mov qword[rbp - 88], rcx
        mov rcx, qword[parts]
        mov qword[rbp - 48], rcx
        jmp clink_LBB0_211
clink_LBB0_210:
        mov rdx, qword[rbp - 64]
        imul eax, edx, 40
        add eax, 20
        mov dword[out_used], eax
        mov rax, qword[result]
        mov ecx, dword[machine]
        mov byte[rax], cl
        mov byte[rax + 1], ch
        mov byte[rax + 2], dl
        mov byte[rax + 3], dh
        push 4
        pop rbx
        push 20
        pop rcx
        mov qword[rbp - 88], rcx
        mov dword[rbp - 128], 0
clink_LBB0_211:
        mov ecx, dword[nparts]
        add qword[rbp - 48], 56
        xor edx, edx
clink_LBB0_212:
        mov esi, ecx
        cmp rdx, rsi
        jae clink_LBB0_217
        mov rsi, qword[rbp - 48]
        cmp dword[rsi - 4], 0
        jne clink_LBB0_216
        mov rsi, qword[rbp - 48]
        mov esi, dword[rsi]
        cmp esi, dword[rax + rbx]
        jbe clink_LBB0_216
        mov dword[rax + rbx], esi
        mov ecx, dword[nparts]
clink_LBB0_216:
        inc rdx
        add qword[rbp - 48], 88
        jmp clink_LBB0_212
clink_LBB0_217:
        mov ecx, dword[out_used]
        mov r14, qword[groups]
        mov rdx, qword[rbp - 88]
        lea r15, [rax + rdx]
        mov r11, qword[addrsig]
        mov edx, dword[rbp - 64]
        mov qword[rbp - 80], rdx
        imul rdi, rdx, 40
        xor esi, esi
        mov r8d, 65535
clink_LBB0_218:
        cmp rdi, rsi
        je clink_LBB0_233
        mov r9d, dword[r14 + rsi]
        test r9d, r9d
        je clink_LBB0_223
        test byte[r14 + rsi + 4], -128
        jne clink_LBB0_223
        lea rdx, [r14 + rsi]
        cmp rdx, r11
        lea r10d, [r9 + 2*r9]
        cmovne r10d, r9d
        mov edx, 67108864
        sub edx, ecx
        cmp edx, r10d
        jb clink_LBB0_238
        add r10d, ecx
        mov dword[out_used], r10d
        mov dword[r14 + rsi + 8], ecx
        test ecx, ecx
        jne clink_LBB0_224
        jmp clink_LBB0_239
clink_LBB0_223:
        mov r10d, ecx
clink_LBB0_224:
        mov ebx, dword[r14 + rsi + 16]
        test ebx, ebx
        je clink_LBB0_229
        cmp ebx, 65536
        mov ecx, ebx
        sbb ecx, -1
        imul ecx, ecx, 10
        mov edx, 67108864
        sub edx, r10d
        cmp edx, ecx
        jb clink_LBB0_237
        add ecx, r10d
        mov dword[out_used], ecx
        mov dword[r14 + rsi + 12], r10d
        test r10d, r10d
        je clink_LBB0_239
        cmp ebx, 65536
        jb clink_LBB0_230
        or byte[r14 + rsi + 7], 1
        mov edx, r10d
        inc ebx
        mov byte[rax + rdx], bl
        mov byte[rax + rdx + 1], bh
        mov r9d, ebx
        shr r9d, 16
        mov byte[rax + rdx + 2], r9b
        shr ebx, 24
        mov byte[rax + rdx + 3], bl
        mov r9d, dword[r14 + rsi]
        jmp clink_LBB0_230
clink_LBB0_229:
        mov ecx, r10d
clink_LBB0_230:
        mov r10d, esi
        and r10d, -8
        mov dword[r15 + r10 + 16], r9d
        mov edx, dword[r14 + rsi + 8]
        mov dword[r15 + r10 + 20], edx
        mov edx, dword[r14 + rsi + 12]
        mov dword[r15 + r10 + 24], edx
        mov edx, dword[r14 + rsi + 16]
        cmp edx, r8d
        cmovae edx, r8d
        mov word[r15 + r10 + 32], dx
        mov edx, dword[r14 + rsi + 4]
        bt edx, 24
        jae clink_LBB0_232
        add dword[r14 + rsi + 12], 10
clink_LBB0_232:
        mov dword[r15 + r10 + 36], edx
        add rsi, 40
        jmp clink_LBB0_218
clink_LBB0_233:
        lea rdx, [rax + 8]
        lea rsi, [rax + 48]
        cmp byte[rbp - 128], 0
        cmovne rdx, rsi
        mov dword[rdx], ecx
        mov esi, ecx
        add rsi, rax
        movzx edx, byte[out_stride]
        lea edx, [2*rdx + 18]
        imul edx, dword[nmap]
        mov qword[symtab], rsi
        mov esi, 67108864
        sub esi, ecx
        cmp esi, edx
        jb clink_LBB0_239
        add edx, ecx
        mov dword[out_used], edx
        test ecx, ecx
        je clink_LBB0_239
        lea ecx, [rdx - 67108861]
        cmp ecx, 3
        ja clink_LBB0_240
        and dword[str_start], 0
        jmp clink_LBB0_239
clink_LBB0_237:
        and dword[r14 + rsi + 12], 0
        jmp clink_LBB0_239
clink_LBB0_238:
        and dword[r14 + rsi + 8], 0
clink_LBB0_239:
        lea rdi, [clink_L_str_13]
        jmp clink_LBB0_105
clink_LBB0_240:
        lea ecx, [rdx + 4]
        mov dword[out_used], ecx
        mov dword[str_start], edx
        test edx, edx
        je clink_LBB0_239
        mov rcx, qword[rbp - 88]
        add rax, rcx
        inc rax
        mov qword[rbp - 64], rax
        xor eax, eax
        mov qword[rbp - 48], rax
        push 10
        pop r12
        xor r13d, r13d
clink_LBB0_242:
        cmp r13, qword[rbp - 80]
        je clink_LBB0_253
        imul rax, r13, 40
        mov ebx, eax
        add rbx, r15
        mov edx, dword[r14 + rax + 32]
        mov rsi, qword[r14 + rax + 24]
        cmp edx, 8
        ja clink_LBB0_246
        mov rdi, rbx
        call copy_bytes
clink_LBB0_245:
        inc r13
        mov rax, qword[rbp - 48]
        add eax, 5
        mov qword[rbp - 48], rax
        jmp clink_LBB0_242
clink_LBB0_246:
        mov rdi, rsi
        mov esi, edx
        call add_string
        lea ecx, [rax - 1]
        cmp ecx, 9999998
        ja clink_LBB0_239
        mov rcx, qword[rbp - 48]
        lea ecx, [8*rcx]
        add rcx, qword[rbp - 64]
        xor edi, edi
clink_LBB0_248:
        mov esi, edi
        test eax, eax
        je clink_LBB0_250
        xor edx, edx
        div r12d
        or dl, 48
        inc edi
        mov byte[rbp + rsi - 256], dl
        jmp clink_LBB0_248
clink_LBB0_250:
        mov byte[rbx], 47
        mov rax, rsi
clink_LBB0_251:
        sub rax, 1
        jb clink_LBB0_245
        mov dl, byte[rbp + rsi - 257]
        mov byte[rcx], dl
        inc rcx
        mov rsi, rax
        jmp clink_LBB0_251
clink_LBB0_253:
        mov dword[rbp - 156], 0
clink_LBB0_254:
        cmp dword[rbp - 156], 4
        je clink_LBB0_347
        xor eax, eax
        mov qword[rbp - 200], rax
clink_LBB0_256:
        mov rax, qword[rbp - 200]
        cmp rax, qword[rbp - 136]
        je clink_LBB0_346
        mov rcx, qword[rbp - 200]
        imul rdi, rcx, 48
        inc rcx
        mov rax, rcx
        mov qword[rbp - 200], rcx
        cmp rcx, qword[rbp - 136]
        lea rcx, [mods]
        lea rsi, [rdi + rcx + 76]
        mov rax, rsi
        lea rdx, [nparts]
        cmove rax, rdx
        mov eax, dword[rax]
        add rdi, rcx
        mov qword[rbp - 264], rdi
        sub eax, dword[rsi - 48]
        mov dword[rbp - 152], eax
        mov qword[rbp - 144], rsi
        mov ecx, dword[rsi - 36]
        lea eax, [rcx - 1]
        mov qword[rbp - 280], rax
        mov rax, rcx
        mov qword[rbp - 168], rcx
        lea eax, [rcx - 2]
        mov qword[rbp - 272], rax
        xor eax, eax
clink_LBB0_258:
        mov qword[rbp - 112], rax
        mov rax, qword[rbp - 144]
        mov eax, dword[rax - 52]
        mov ecx, eax
        sub ecx, dword[rbp - 112]
        jbe clink_LBB0_256
        mov rsi, qword[rbp - 112]
        mov rdi, qword[rbp - 168]
        imul esi, edi
        mov rdx, qword[rbp - 264]
        add rsi, qword[rdx]
        cmp rdi, 20
        jne clink_LBB0_261
        mov edx, dword[rsi + 12]
        mov qword[rbp - 56], rdx
        jmp clink_LBB0_262
clink_LBB0_261:
        movzx edx, word[rsi + 12]
        lea edi, [rdx - 65536]
        cmp edx, 65534
        cmovb edi, edx
        mov qword[rbp - 56], rdi
clink_LBB0_262:
        mov rdx, qword[rbp - 280]
        movzx edi, byte[rdx + rsi]
        mov rdx, rdi
        mov qword[rbp - 96], rdi
        cmp ecx, edi
        jbe clink_LBB0_239
        mov rcx, qword[rbp - 272]
        mov cl, byte[rcx + rsi]
        mov byte[rbp - 72], cl
        mov ecx, dword[rsi + 8]
        mov dword[rbp - 104], ecx
        mov rcx, qword[rbp - 56]
        cmp ecx, dword[rbp - 152]
        jbe clink_LBB0_265
        cmp dword[rbp - 56], -2
        jb clink_LBB0_239
clink_LBB0_265:
        mov rcx, qword[rbp - 168]
        add rcx, rsi
        mov qword[rbp - 120], rcx
        cmp byte[rbp - 72], 105
        jne clink_LBB0_271
        cmp dword[rbp - 96], 1
        jne clink_LBB0_239
        cmp dword[rbp - 56], 0
        jne clink_LBB0_239
        cmp dword[rbp - 104], 0
        jne clink_LBB0_239
        mov rcx, qword[rbp - 120]
        cmp dword[rcx], eax
        jae clink_LBB0_239
        mov rax, qword[rbp - 120]
        mov ecx, dword[rax + 4]
        add ecx, -5
        xor eax, eax
        mov qword[rbp - 56], rax
        mov dword[rbp - 160], 0
        mov dword[rbp - 104], 0
        push 2
        pop rax
        cmp ecx, -4
        jae clink_LBB0_289
        jmp clink_LBB0_239
clink_LBB0_271:
        cmp dword[rbp - 96], 0
        je clink_LBB0_279
        cmp byte[rbp - 72], 103
        je clink_LBB0_279
        cmp dword[rbp - 96], 1
        jne clink_LBB0_239
        mov rax, qword[rbp - 56]
        dec eax
        cmp eax, dword[rbp - 152]
        jae clink_LBB0_239
        cmp byte[rbp - 72], 3
        je clink_LBB0_280
        cmp byte[rbp - 72], 2
        jne clink_LBB0_239
        mov rcx, qword[rbp - 120]
        movzx ecx, word[rcx - 4]
        and ecx, 48
        cmp cx, 32
        jne clink_LBB0_239
        mov rcx, qword[rbp - 120]
        cmp dword[rcx + 8], 0
        je clink_LBB0_280
        jmp clink_LBB0_239
clink_LBB0_279:
        mov rax, qword[rbp - 56]
        dec eax
clink_LBB0_280:
        cmp eax, dword[rbp - 152]
        setb cl
        mov dword[rbp - 160], ecx
        jae clink_LBB0_285
        mov rcx, qword[rbp - 144]
        add eax, dword[rcx - 48]
        mov rcx, qword[parts]
        imul rax, rax, 88
        mov ecx, dword[rcx + rax + 52]
        test ecx, ecx
        je clink_LBB0_283
        cmp byte[rbp - 72], 2
        jne clink_LBB0_345
clink_LBB0_283:
        xor eax, eax
        test ecx, ecx
        je clink_LBB0_288
        xor eax, eax
        mov qword[rbp - 56], rax
        mov dword[rbp - 104], 0
clink_LBB0_285:
        xor eax, eax
        cmp byte[rbp - 72], 2
        jne clink_LBB0_289
        cmp dword[rbp - 56], 0
        jne clink_LBB0_289
        xor eax, eax
        cmp dword[rbp - 104], 0
        sete al
        lea eax, [2*rax + 1]
        xor ecx, ecx
        mov qword[rbp - 56], rcx
        jmp clink_LBB0_289
clink_LBB0_288:
        mov dword[rbp - 160], 0
clink_LBB0_289:
        cmp eax, dword[rbp - 156]
        jne clink_LBB0_345
        mov rdi, qword[rbp - 264]
        lea rdx, [rbp - 256]
        call input_name
        test rax, rax
        je clink_LBB0_239
        cmp dword[rbp - 256], 0
        je clink_LBB0_239
        mov rdi, rax
        lea rsi, [rbp - 256]
        call external_name
        mov qword[rbp - 48], rax
        mov cl, byte[rbp - 72]
        cmp cl, 3
        sete al
        cmp cl, 6
        sete cl
        or cl, al
        cmp cl, 1
        jne clink_LBB0_303
        cmp byte[rbp - 96], 0
        jne clink_LBB0_303
        cmp dword[rbp - 56], 0
        je clink_LBB0_303
        mov rax, qword[rbp - 56]
        cmp eax, dword[rbp - 152]
        ja clink_LBB0_303
        mov ebx, dword[rbp - 256]
        xor eax, eax
clink_LBB0_297:
        cmp rbx, rax
        je clink_LBB0_301
        mov rcx, qword[rbp - 48]
        cmp byte[rcx + rax], 64
        je clink_LBB0_300
        inc rax
        jmp clink_LBB0_297
clink_LBB0_300:
        cmp ebx, eax
        jne clink_LBB0_303
clink_LBB0_301:
        mov rax, qword[rbp - 144]
        mov rdi, qword[rax - 60]
        call length
        mov r15d, eax
        lea r14d, [r15 + rbx]
        inc r14d
        cmp r14d, 4095
        ja clink_LBB0_239
        lea r12d, [rbx + 1]
        lea r13, [add_symbols.local]
        mov rdi, r13
        mov rsi, qword[rbp - 48]
        mov edx, ebx
        call copy_bytes
        mov byte[rbx + r13], 64
        mov edi, r12d
        add rdi, r13
        mov rax, qword[rbp - 144]
        mov rsi, qword[rax - 60]
        mov edx, r15d
        call copy_bytes
        mov dword[rbp - 256], r14d
        mov qword[rbp - 48], r13
clink_LBB0_303:
        movzx eax, byte[rbp - 72]
        mov ecx, dword[nsym]
        mov qword[rbp - 184], rcx
        cmp eax, 2
        je clink_LBB0_305
        cmp eax, 105
        jne clink_LBB0_311
clink_LBB0_305:
        mov r15d, dword[rbp - 256]
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        call name_hash
        mov r12d, eax
        mov rbx, qword[buckets]
        mov r13d, dword[symbol_mask]
        mov rax, qword[symtab]
        mov qword[rbp - 64], rax
        movzx eax, byte[out_stride]
        mov qword[rbp - 176], rax
        lea eax, [2*rax + 18]
        mov qword[rbp - 80], rax
clink_LBB0_306:
        mov eax, r12d
        and eax, r13d
        mov r14d, dword[rbx + 4*rax]
        test r14d, r14d
        je clink_LBB0_310
        dec r14d
        mov edi, r14d
        imul edi, dword[rbp - 80]
        add rdi, qword[rbp - 64]
        lea rsi, [rbp - 204]
        call sym_name
        cmp dword[rbp - 204], r15d
        jne clink_LBB0_309
        mov rdi, qword[rbp - 48]
        mov rsi, rax
        mov edx, r15d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_313
clink_LBB0_309:
        inc r12d
        jmp clink_LBB0_306
clink_LBB0_310:
        mov r14, qword[rbp - 184]
        lea ecx, [r14 + 1]
        mov dword[rbx + 4*rax], ecx
        jmp clink_LBB0_312
clink_LBB0_311:
        mov rax, qword[symtab]
        mov qword[rbp - 64], rax
        movzx eax, byte[out_stride]
        mov qword[rbp - 176], rax
        lea eax, [2*rax + 18]
        mov qword[rbp - 80], rax
        mov r14, qword[rbp - 184]
clink_LBB0_312:
clink_LBB0_313:
        lea eax, [r14 + 1]
        mov rcx, qword[mapping]
        mov rdx, qword[rbp - 144]
        mov edx, dword[rdx - 44]
        add edx, dword[rbp - 112]
        mov dword[rcx + 4*rdx], eax
        mov r13, qword[rbp - 80]
        imul r13d, r14d
        add r13, qword[rbp - 64]
        cmp r14d, dword[rbp - 184]
        jne clink_LBB0_318
        cmp byte[rbp - 160], 0
        mov r15, qword[rbp - 96]
        mov eax, 0
        cmovne r15d, eax
        mov rax, qword[rbp - 184]
        add eax, r15d
        inc eax
        mov dword[nsym], eax
        mov esi, dword[rbp - 256]
        cmp rsi, 8
        ja clink_LBB0_322
        xor eax, eax
clink_LBB0_316:
        cmp rsi, rax
        je clink_LBB0_324
        mov rcx, qword[rbp - 48]
        mov cl, byte[rcx + rax]
        mov byte[r13 + rax], cl
        inc rax
        jmp clink_LBB0_316
clink_LBB0_318:
        cmp byte[rbp - 72], 105
        je clink_LBB0_345
        cmp dword[rbp - 56], 0
        jne clink_LBB0_378
        cmp byte[rbp - 176], 0
        je clink_LBB0_339
        mov eax, dword[r13 + 12]
        jmp clink_LBB0_340
clink_LBB0_322:
        mov rdi, qword[rbp - 48]
        call add_string
        test eax, eax
        je clink_LBB0_239
        mov dword[r13 + 4], eax
        mov al, byte[out_stride]
        mov qword[rbp - 176], rax
clink_LBB0_324:
        mov eax, dword[rbp - 104]
        mov rbx, r13
        mov dword[r13 + 8], eax
        mov rdi, r13
        mov rsi, qword[rbp - 56]
        call set_section
        movzx eax, byte[rbp - 176]
        and eax, 1
        lea rcx, [2*rax + 18]
        add rcx, r13
        mov qword[rbp - 48], rcx
        mov rcx, qword[rbp - 120]
        movzx ecx, word[rcx - 4]
        mov word[r13 + 2*rax + 14], cx
        mov cl, byte[rbp - 72]
        mov byte[r13 + 2*rax + 16], cl
        mov byte[r13 + 2*rax + 17], r15b
        test r15d, r15d
        je clink_LBB0_326
        mov edx, r15d
        imul edx, dword[rbp - 168]
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 120]
        call copy_bytes
clink_LBB0_326:
        mov rax, qword[rbp - 56]
        cmp eax, dword[rbp - 152]
        ja clink_LBB0_345
        cmp dword[rbp - 56], 0
        je clink_LBB0_345
        mov r12, qword[parts]
        mov rax, qword[rbp - 144]
        mov eax, dword[rax - 48]
        imul r14, rax, 88
        add r14, r12
        mov eax, dword[rbp - 56]
        imul rax, rax, 88
        mov ecx, dword[rbp - 104]
        cmp ecx, dword[rax + r14 - 28]
        ja clink_LBB0_239
        add r14, rax
        mov rbx, qword[groups]
        mov esi, dword[r14 - 24]
        imul rax, rsi, 40
        add rax, rbx
        cmp rax, qword[addrsig]
        jne clink_LBB0_333
        cmp byte[rbp - 72], 3
        jne clink_LBB0_239
        cmp dword[rbp - 104], 0
        jne clink_LBB0_239
        test r15d, r15d
        je clink_LBB0_239
clink_LBB0_333:
        inc esi
        mov rdi, r13
        call set_section
        mov eax, dword[rbp - 104]
        add eax, dword[r14 - 20]
        mov dword[r13 + 8], eax
        cmp byte[rbp - 72], 3
        jne clink_LBB0_345
        test r15d, r15d
        je clink_LBB0_345
        mov eax, dword[r14 - 24]
        imul rax, rax, 40
        mov ecx, dword[rbx + rax]
        mov rdx, qword[rbp - 48]
        mov dword[rdx], ecx
        mov eax, dword[rbx + rax + 16]
        mov ecx, 65535
        cmp eax, ecx
        cmovae eax, ecx
        mov word[rdx + 4], ax
        mov eax, dword[r14 - 44]
        test eax, eax
        jne clink_LBB0_337
        mov rax, qword[rbp - 48]
        and dword[rax + 8], 0
        mov eax, dword[r14 - 44]
clink_LBB0_337:
        cmp eax, 5
        jne clink_LBB0_343
        mov eax, dword[r14 - 40]
        imul rax, rax, 88
        lea r14, [r12 + rax]
        add r14, 64
        jmp clink_LBB0_344
clink_LBB0_339:
        movzx eax, word[r13 + 12]
        cmp eax, 65533
        ja clink_LBB0_345
clink_LBB0_340:
        test eax, eax
        jne clink_LBB0_345
        mov eax, dword[rbp - 104]
        cmp eax, dword[r13 + 8]
        jbe clink_LBB0_345
        mov eax, dword[rbp - 104]
        mov dword[r13 + 8], eax
        jmp clink_LBB0_345
clink_LBB0_343:
        add r14, -24
clink_LBB0_344:
        mov eax, dword[r14]
        inc eax
        mov rdx, qword[rbp - 48]
        mov byte[rdx + 12], al
        mov byte[rdx + 13], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rdx + 16], cl
        shr eax, 24
        mov byte[rdx + 17], al
clink_LBB0_345:
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 96]
        add eax, ecx
        inc eax
        jmp clink_LBB0_258
clink_LBB0_346:
        inc dword[rbp - 156]
        jmp clink_LBB0_254
clink_LBB0_347:
        mov r10, qword[mapping]
        mov rax, qword[symtab]
        movzx ecx, byte[out_stride]
        lea r9, [2*rcx + 18]
        lea rdx, [2*rcx + 16]
        mov qword[rbp - 64], rdx
        mov rdx, qword[weak_state]
        mov qword[rbp - 80], rdx
        mov rdx, qword[parts]
        mov qword[rbp - 72], rdx
        mov qword[rbp - 48], rax
        mov qword[rbp - 96], rcx
        lea rax, [rax + 2*rcx]
        add rax, 21
        mov qword[rbp - 112], rax
        xor eax, eax
        mov qword[rbp - 56], rax
clink_LBB0_348:
        mov rax, qword[rbp - 56]
        cmp rax, qword[rbp - 136]
        je clink_LBB0_379
        imul rax, qword[rbp - 56], 48
        lea rcx, [mods]
        lea rbx, [rcx + rax]
        lea r14, [rax + rcx]
        add r14, 24
        xor r15d, r15d
clink_LBB0_350:
        cmp r15d, dword[r14]
        jae clink_LBB0_377
        mov r11d, dword[r14 + 16]
        mov r12d, r11d
        mov r8d, r11d
        imul r8d, r15d
        add r8, qword[rbx]
        mov ecx, dword[r14 + 8]
        lea eax, [rcx + r15]
        mov edi, dword[r10 + 4*rax]
        lea eax, [r12 - 1]
        movzx eax, byte[rax + r8]
        add r15d, eax
        inc r15d
        test edi, edi
        je clink_LBB0_350
        test al, al
        je clink_LBB0_350
        lea eax, [r12 - 2]
        movzx eax, byte[rax + r8]
        cmp eax, 105
        je clink_LBB0_355
        cmp eax, 2
        jne clink_LBB0_350
clink_LBB0_355:
        add r11, r8
        lea esi, [rdi - 1]
        mov r13d, esi
        imul r13d, r9d
        mov rdx, qword[rbp - 48]
        add rdx, r13
        cmp eax, 2
        jne clink_LBB0_360
        cmp byte[rdx + r9 - 2], 2
        jne clink_LBB0_350
        cmp byte[rdx + r9 - 1], 0
        je clink_LBB0_350
        cmp r12d, 20
        jne clink_LBB0_368
        mov eax, dword[r8 + 12]
        jmp clink_LBB0_369
clink_LBB0_360:
        add ecx, dword[r11]
        mov ecx, dword[r10 + 4*rcx]
        test ecx, ecx
        je clink_LBB0_239
        cmp ecx, edi
        je clink_LBB0_239
        mov rax, qword[rbp - 64]
        cmp byte[rdx + rax], 105
        jne clink_LBB0_350
        mov esi, esi
        mov rax, qword[rbp - 80]
        cmp byte[rax + rsi], 0
        je clink_LBB0_366
        mov eax, dword[rdx + r9]
        dec ecx
        cmp eax, ecx
        jne clink_LBB0_239
        mov ecx, dword[rdx + r9 + 4]
        cmp ecx, dword[r11 + 4]
        je clink_LBB0_367
        jmp clink_LBB0_239
clink_LBB0_366:
        dec ecx
        mov eax, ecx
clink_LBB0_367:
        mov dword[rdx + r9], eax
        mov rax, qword[rbp - 80]
        mov byte[rax + rsi], 1
        jmp clink_LBB0_350
clink_LBB0_368:
        movzx ecx, word[r8 + 12]
        lea eax, [rcx - 65536]
        cmp ecx, 65534
        cmovb eax, ecx
clink_LBB0_369:
        mov ecx, dword[r14 + 4]
        add eax, ecx
        dec eax
        imul rax, rax, 88
        mov rcx, qword[rbp - 72]
        cmp dword[rcx + rax + 52], 0
        jne clink_LBB0_350
        add r13, qword[rbp - 112]
        xor ecx, ecx
clink_LBB0_371:
        cmp rcx, 12
        ja clink_LBB0_350
        mov eax, dword[r11 + rcx]
        test eax, eax
        je clink_LBB0_376
        cmp eax, dword[r14]
        jae clink_LBB0_239
        add eax, dword[r14 + 8]
        mov eax, dword[r10 + 4*rax]
        test eax, eax
        je clink_LBB0_239
        dec eax
        mov dword[r13 + rcx - 3], eax
clink_LBB0_376:
        add rcx, 12
        jmp clink_LBB0_371
clink_LBB0_377:
        inc qword[rbp - 56]
        jmp clink_LBB0_348
clink_LBB0_378:
        lea rdi, [clink_L_str_60]
        call print
        mov esi, dword[rbp - 256]
        mov rdi, qword[rbp - 48]
        call print_name
        lea rdi, [clink_L_str_61]
        call print
        mov rax, qword[rbp - 144]
        mov rdi, qword[rax - 60]
        call print
        lea rdi, [clink_L_str_12]
        call print
        jmp clink_LBB0_239
clink_LBB0_379:
        xor ecx, ecx
        mov ebx, dword[nsym]
clink_LBB0_380:
        cmp ecx, ebx
        jae clink_LBB0_397
        mov eax, ecx
clink_LBB0_382:
        mov edx, eax
        mov rax, qword[rbp - 80]
        movzx eax, byte[rax + rdx]
        cmp eax, 1
        jne clink_LBB0_384
        mov rax, qword[rbp - 80]
        mov byte[rax + rdx], 2
        lea eax, [rdx + 1]
        imul eax, r9d
        mov rdx, qword[rbp - 48]
        mov eax, dword[rdx + rax]
        jmp clink_LBB0_382
clink_LBB0_384:
        cmp eax, 2
        je clink_LBB0_239
        cmp al, 4
        jne clink_LBB0_387
clink_LBB0_386:
        mov sil, 4
        jmp clink_LBB0_393
clink_LBB0_387:
        mov edi, edx
        imul edi, r9d
        add rdi, qword[rbp - 48]
        mov sil, 3
        cmp byte[rdi + r9 - 2], 2
        jne clink_LBB0_393
        cmp byte[rbp - 96], 0
        je clink_LBB0_390
        mov eax, dword[rdi + 12]
        jmp clink_LBB0_391
clink_LBB0_390:
        movzx eax, word[rdi + 12]
        cmp eax, 65533
        ja clink_LBB0_393
clink_LBB0_391:
        test eax, eax
        jne clink_LBB0_393
        cmp dword[rdi + 8], 0
        je clink_LBB0_386
clink_LBB0_393:
        mov rax, qword[rbp - 80]
        mov byte[rax + rdx], sil
        mov eax, ecx
clink_LBB0_394:
        mov eax, eax
        mov rdx, qword[rbp - 80]
        cmp byte[rdx + rax], 2
        jne clink_LBB0_396
        mov rdx, qword[rbp - 80]
        mov byte[rdx + rax], sil
        inc eax
        imul eax, r9d
        mov rdx, qword[rbp - 48]
        mov eax, dword[rdx + rax]
        jmp clink_LBB0_394
clink_LBB0_396:
        lea eax, [rcx + 1]
        imul eax, r9d
        dec eax
        mov rdx, qword[rbp - 48]
        movzx eax, byte[rdx + rax]
        add ecx, eax
        inc ecx
        jmp clink_LBB0_380
clink_LBB0_397:
        mov rax, qword[addrsig]
        mov qword[rbp - 64], rax
        test rax, rax
        je clink_LBB0_421
        mov rsi, qword[rbp - 64]
        mov rax, rsi
        sub rax, qword[groups]
        mov rcx, rax
        mov qword[rbp - 112], rax
        cqo
        push 40
        pop rcx
        idiv rcx
        mov rcx, qword[result]
        mov r12d, dword[rsi + 8]
        mov qword[rbp - 56], rcx
        add r12, rcx
        xor r13d, r13d
        xor edx, edx
clink_LBB0_399:
        mov ecx, dword[nparts]
        cmp r13, rcx
        jae clink_LBB0_413
        imul rcx, r13, 88
        mov rsi, qword[rbp - 72]
        cmp dword[rsi + rcx + 52], 0
        jne clink_LBB0_412
        mov rsi, qword[rbp - 72]
        cmp dword[rsi + rcx + 64], eax
        jne clink_LBB0_412
        mov rsi, qword[rbp - 72]
        lea r14, [rsi + rcx]
        add rcx, rsi
        add rcx, 60
        mov qword[rbp - 80], rcx
        xor r15d, r15d
clink_LBB0_403:
        mov rcx, qword[rbp - 80]
        mov r8d, dword[rcx]
        cmp r15d, r8d
        jae clink_LBB0_412
        xor edi, edi
        xor ecx, ecx
clink_LBB0_405:
        cmp r8d, r15d
        je clink_LBB0_239
        cmp ecx, 21
        ja clink_LBB0_239
        mov r11, qword[r14]
        mov esi, r15d
        movzx esi, byte[r11 + rsi]
        mov r11d, esi
        and r11d, 127
        shl r11d, cl
        inc r15d
        or edi, r11d
        add ecx, 7
        test sil, sil
        js clink_LBB0_405
        mov rcx, qword[rbp - 80]
        cmp edi, dword[rcx + 20]
        jae clink_LBB0_239
        mov rcx, qword[rbp - 80]
        add edi, dword[rcx + 16]
        mov ecx, dword[r10 + 4*rdi]
        test ecx, ecx
        je clink_LBB0_239
        dec ecx
        mov edi, ecx
clink_LBB0_411:
        mov esi, ecx
        and esi, 127
        xor r8d, r8d
        cmp ecx, 127
        seta r8b
        shl r8d, 7
        or r8d, esi
        mov esi, edx
        inc edx
        shr edi, 7
        mov byte[r12 + rsi], r8b
        cmp ecx, 128
        mov ecx, edi
        jae clink_LBB0_411
        jmp clink_LBB0_403
clink_LBB0_412:
        inc r13
        jmp clink_LBB0_399
clink_LBB0_413:
        mov rcx, qword[rbp - 64]
        mov dword[rcx], edx
        mov r10, qword[rbp - 56]
        add r10, qword[rbp - 88]
        mov edi, dword[rbp - 112]
        mov byte[rdi + r10 + 16], dl
        mov ecx, edx
        shr ecx, 8
        mov byte[rdi + r10 + 17], cl
        mov esi, edx
        shr esi, 16
        mov byte[rdi + r10 + 18], sil
        mov r8d, edx
        shr r8d, 24
        mov byte[rdi + r10 + 19], r8b
        inc eax
        movzx r10d, byte[rbp - 96]
        lea rdi, [2*r10 + 18]
        lea r10, [2*r10 + 17]
        xor r11d, r11d
clink_LBB0_414:
        cmp r11d, ebx
        jae clink_LBB0_421
        mov r14d, r11d
        imul r14d, r9d
        add r14, qword[rbp - 48]
        cmp byte[rbp - 96], 0
        je clink_LBB0_417
        mov r15d, dword[r14 + 12]
        jmp clink_LBB0_418
clink_LBB0_417:
        movzx r12d, word[r14 + 12]
        lea r15d, [r12 - 65536]
        cmp r12d, 65534
        cmovb r15d, r12d
clink_LBB0_418:
        cmp r15d, eax
        jne clink_LBB0_420
        mov byte[r14 + rdi], dl
        mov byte[r14 + rdi + 1], cl
        mov byte[r14 + rdi + 2], sil
        mov byte[r14 + rdi + 3], r8b
clink_LBB0_420:
        movzx r14d, byte[r14 + r10]
        add r11d, r14d
        inc r11d
        jmp clink_LBB0_414
clink_LBB0_421:
        xor eax, eax
        mov qword[rbp - 48], rax
        xor r14d, r14d
        mov dword[rbp - 64], 0
clink_LBB0_422:
        mov eax, dword[nparts]
        cmp qword[rbp - 48], rax
        jae clink_LBB0_474
        mov rbx, qword[parts]
        imul r15, qword[rbp - 48], 88
        mov eax, dword[rbx + r15 + 52]
        test rax, rax
        je clink_LBB0_431
        cmp dword[rbx + r15 + 44], 4
        jne clink_LBB0_473
        imul rax, rax, 88
        add rax, rbx
        lea rcx, [rbx + r15]
        add rcx, 8
        mov esi, dword[rcx + 64]
        mov rdx, qword[mapping]
        imul rsi, rsi, 10
        add rsi, 10
        xor r8d, r8d
clink_LBB0_426:
        lea rdi, [r8 + 10]
        cmp rsi, rdi
        je clink_LBB0_473
        mov r9, qword[rcx]
        and r8d, -2
        mov r10d, dword[r9 + r8 + 4]
        cmp r10d, dword[rcx + 72]
        jae clink_LBB0_239
        mov r9, qword[rax - 80]
        mov r9d, dword[r9 + r8 + 4]
        cmp r9d, dword[rax - 8]
        jae clink_LBB0_239
        add r10d, dword[rcx + 68]
        mov r10d, dword[rdx + 4*r10]
        test r10d, r10d
        je clink_LBB0_239
        add r9d, dword[rax - 12]
        mov r8, rdi
        cmp r10d, dword[rdx + 4*r9]
        je clink_LBB0_426
        jmp clink_LBB0_239
clink_LBB0_431:
        mov rcx, qword[groups]
        mov eax, dword[rbx + r15 + 64]
        imul r13, rax, 40
        mov qword[rbp - 88], rcx
        lea rax, [rcx + r13]
        cmp rax, qword[addrsig]
        je clink_LBB0_473
        lea rax, [rbx + r15]
        mov rsi, qword[rax]
        test rsi, rsi
        je clink_LBB0_434
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + r13 + 8]
        add rax, qword[result]
        mov edx, dword[rbx + r15 + 60]
        mov edi, dword[rbx + r15 + 68]
        add rdi, rax
        call copy_bytes
clink_LBB0_434:
        lea r12, [rbx + r15]
        add r12, 72
        mov rax, qword[rbp - 88]
        add rax, r13
        add rax, 12
        mov qword[rbp - 88], rax
        xor r13d, r13d
clink_LBB0_435:
        mov eax, dword[r12]
        cmp r13, rax
        jae clink_LBB0_473
        mov rcx, qword[r12 - 64]
        imul edi, r13d, 10
        lea rsi, [rcx + rdi]
        mov edx, dword[rcx + rdi]
        mov eax, dword[rcx + rdi + 4]
        movzx ecx, word[rcx + rdi + 8]
        mov r8, qword[rbp - 88]
        mov ebx, dword[r8]
        lea edi, [rbx + 10]
        add rbx, qword[result]
        mov dword[r8], edi
        test ecx, ecx
        je clink_LBB0_441
        mov edi, dword[machine]
        cmp ecx, 15
        jne clink_LBB0_443
        cmp edi, 34404
        jne clink_LBB0_443
        test r13, r13
        je clink_LBB0_239
        cmp word[rsi - 2], 14
        jne clink_LBB0_239
clink_LBB0_441:
        mov rdi, rbx
        push 10
        pop rdx
        call copy_bytes
clink_LBB0_442:
        inc r13
        jmp clink_LBB0_435
clink_LBB0_443:
        cmp edi, 332
        jne clink_LBB0_449
        cmp ecx, 20
        ja clink_LBB0_239
        mov esi, 591366
        bt esi, ecx
        jb clink_LBB0_452
        mov esi, 1185984
        bt esi, ecx
        jae clink_LBB0_454
        push 4
        jmp clink_LBB0_448
clink_LBB0_449:
        cmp cx, 16
        ja clink_LBB0_239
        push 8
        pop rsi
        cmp ecx, 1
        je clink_LBB0_455
        cmp ecx, 10
        jne clink_LBB0_453
clink_LBB0_452:
        push 2
clink_LBB0_448:
        pop rsi
        jmp clink_LBB0_455
clink_LBB0_453:
        xor esi, esi
        cmp ecx, 12
        setne sil
        lea esi, [rsi + 2*rsi]
        inc esi
        jmp clink_LBB0_455
clink_LBB0_454:
        mov esi, 303104
        bt esi, ecx
        push 1
        pop rsi
        jae clink_LBB0_239
clink_LBB0_455:
        mov r8d, dword[r12 - 12]
        sub r8d, edx
        jb clink_LBB0_239
        cmp esi, r8d
        ja clink_LBB0_239
        add edx, dword[r12 - 4]
        mov byte[rbx], dl
        mov byte[rbx + 1], dh
        mov esi, edx
        shr esi, 16
        mov byte[rbx + 2], sil
        shr edx, 24
        mov byte[rbx + 3], dl
        mov byte[rbx + 8], cl
        mov byte[rbx + 9], ch
        cmp ecx, 20
        jne clink_LBB0_461
        cmp edi, 332
        jne clink_LBB0_461
        cmp eax, -1
        jne clink_LBB0_461
        or dword[rbx + 4], -1
        jmp clink_LBB0_442
clink_LBB0_461:
        cmp eax, dword[r12 + 8]
        jae clink_LBB0_239
        mov rcx, qword[mapping]
        add eax, dword[r12 + 4]
        mov eax, dword[rcx + 4*rax]
        mov dword[rbp - 80], eax
        test eax, eax
        je clink_LBB0_239
        dec dword[rbp - 80]
        cmp byte[strict], 1
        jne clink_LBB0_471
        mov rax, qword[weak_state]
        mov ecx, dword[rbp - 80]
        mov qword[rbp - 56], rcx
        cmp byte[rax + rcx], 4
        jne clink_LBB0_471
        cmp dword[rbp - 64], 0
        jne clink_LBB0_467
        lea rdi, [clink_L_str_50]
        call print
clink_LBB0_467:
        movzx eax, byte[out_stride]
        lea edi, [2*rax + 18]
        imul edi, dword[rbp - 80]
        add rdi, qword[symtab]
        lea rsi, [rbp - 256]
        call sym_name
clink_LBB0_468:
        mov r15d, r14d
        lea r14d, [r15 + 1]
        cmp r14d, dword[rbp - 136]
        jae clink_LBB0_470
        mov ecx, r14d
        imul rcx, rcx, 48
        lea rdx, [mods]
        mov rsi, qword[rbp - 48]
        cmp dword[rcx + rdx + 28], esi
        jbe clink_LBB0_468
clink_LBB0_470:
        mov esi, dword[rbp - 256]
        mov rdi, rax
        call print_name
        lea rdi, [clink_L_str_51]
        call print
        mov eax, r15d
        imul rax, rax, 48
        lea rcx, [mods]
        mov rdi, qword[rax + rcx + 16]
        call print
        lea rdi, [clink_L_str_12]
        call print
        mov rax, qword[weak_state]
        mov rcx, qword[rbp - 56]
        mov byte[rax + rcx], 5
        push 1
        pop rax
        mov dword[rbp - 64], eax
        jmp clink_LBB0_472
clink_LBB0_471:
        mov r15d, r14d
clink_LBB0_472:
        mov eax, dword[rbp - 80]
        mov dword[rbx + 4], eax
        mov r14d, r15d
        jmp clink_LBB0_442
clink_LBB0_473:
        inc qword[rbp - 48]
        jmp clink_LBB0_422
clink_LBB0_474:
        cmp dword[rbp - 64], 0
        jne clink_LBB0_239
        mov rsi, qword[result]
        lea rcx, [rsi + 12]
        lea rax, [rsi + 52]
        cmp byte[rbp - 128], 0
        cmovne rcx, rax
        mov eax, dword[nsym]
        mov dword[rcx], eax
        mov ecx, dword[str_start]
        mov edx, dword[out_used]
        sub edx, ecx
        mov dword[rsi + rcx], edx
        cmp eax, dword[nmap]
        jae clink_LBB0_477
        add rsi, rcx
        movzx ecx, byte[out_stride]
        lea edi, [2*rcx + 18]
        imul edi, eax
        add rdi, qword[symtab]
        call copy_bytes
        movzx eax, byte[out_stride]
        lea eax, [2*rax + 18]
        mov ecx, dword[nsym]
        sub ecx, dword[nmap]
        imul ecx, eax
        add dword[out_used], ecx
clink_LBB0_477:
        cmp byte[verbose], 1
        jne clink_LBB0_479
        cmp dword[machine], 332
        lea rax, [clink_L_str_52]
        lea rdi, [clink_L_str_53]
        cmove rdi, rax
        call print
        lea rax, [clink_L_str_54]
        lea rdi, [clink_L_str_55]
        cmp byte[rbp - 128], 0
        cmovne rdi, rax
        call print
        mov edi, dword[nsecs]
        call print_num
        lea rdi, [clink_L_str_56]
        call print
        mov edi, dword[nsym]
        call print_num
        lea rdi, [clink_L_str_57]
        call print
        mov edi, dword[out_used]
        call print_num
        lea rdi, [clink_L_str_58]
        call print
clink_LBB0_479:
        xor r15d, r15d
        push 6
        pop rdi
        mov rsi, qword[rbp - 192]
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
        test rax, rax
        jne clink_LBB0_485
        mov r12d, 16384
        push 7
        pop rbx
clink_LBB0_481:
        mov r14d, dword[out_used]
        sub r14d, r15d
        jbe clink_LBB0_483
        cmp r14d, r12d
        cmovae r14d, r12d
        mov esi, r15d
        add rsi, qword[result]
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        call clink_mutate
        add r14d, r15d
        mov r15d, r14d
        test rax, rax
        je clink_LBB0_481
        jmp clink_LBB0_484
clink_LBB0_483:
        push 8
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
        test rax, rax
        je clink_LBB0_486
clink_LBB0_484:
        push 9
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
clink_LBB0_485:
        lea rdi, [clink_L_str_14]
        jmp clink_LBB0_105
clink_LBB0_486:
        cmp byte[verbose], 1
        jne clink_LBB0_62
        lea rdi, [clink_L_str_15]
        call print
        mov rdi, qword[rbp - 192]
        call print
        lea rdi, [clink_L_str_12]
        call print
        jmp clink_LBB0_62
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
clink_LBB1_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je clink_LBB1_4
        cmp cl, dl
        jne clink_LBB1_4
        inc rax
        jmp clink_LBB1_1
clink_LBB1_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
usage:
        push rbp
        mov rbp, rsp
        lea rdi, [clink_L_str_16]
        pop rbp
        jmp print
workspace:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov esi, edi
        cmp edi, 1
        adc esi, 0
        xor ebx, ebx
        push 92
        pop rdi
        xor edx, edx
        xor ecx, ecx
        call process_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call length
        mov r14d, eax
clink_LBB4_1:
        test r14, r14
        je clink_LBB4_3
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jg clink_LBB4_1
clink_LBB4_3:
        pop rbx
        pop r14
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
clink_LBB5_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne clink_LBB5_1
        pop rbp
        ret
copy_bytes:
        push rbp
        mov rbp, rsp
        mov eax, edx
        xor ecx, ecx
clink_LBB6_1:
        cmp eax, ecx
        je clink_LBB6_3
        mov dl, byte[rsi + rcx]
        mov byte[rdi + rcx], dl
        inc rcx
        jmp clink_LBB6_1
clink_LBB6_3:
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
        cmp al, 48
        jne clink_LBB7_2
        xor eax, eax
        cmp byte[r14 + 1], 58
        sete al
        lea r14, [r14 + 2*rax]
        mov al, byte[r14]
clink_LBB7_2:
        xor r15d, r15d
        cmp al, 47
        je clink_LBB7_10
        cmp byte[normalize.cwd], 0
        jne clink_LBB7_6
        lea rdi, [normalize.cwd]
        mov esi, 4096
        call clink_cwd
        test rax, rax
        js clink_LBB7_5
clink_LBB7_6:
        lea r12, [normalize.cwd]
        mov rdi, r12
        call length
        test eax, eax
        je clink_LBB7_7
        mov r15d, eax
        lea eax, [r15 - 1]
        cmp byte[rax + r12], 47
        cmove r15d, eax
        jmp clink_LBB7_9
clink_LBB7_7:
        xor r15d, r15d
clink_LBB7_9:
        lea rsi, [normalize.cwd]
        mov rdi, rbx
        mov edx, r15d
        call copy_bytes
clink_LBB7_10:
        mov rdx, r14
clink_LBB7_11:
        mov r14, rdx
clink_LBB7_12:
        movzx ecx, byte[r14]
        cmp ecx, 47
        jne clink_LBB7_13
        inc r14
        jmp clink_LBB7_12
clink_LBB7_13:
        mov eax, r15d
        test ecx, ecx
        je clink_LBB7_30
        xor r12d, r12d
        mov edx, ecx
clink_LBB7_15:
        test dl, dl
        je clink_LBB7_18
        movzx edx, dl
        cmp edx, 47
        je clink_LBB7_18
        mov dl, byte[r14 + r12 + 1]
        inc r12
        jmp clink_LBB7_15
clink_LBB7_18:
        cmp r12d, 1
        jne clink_LBB7_19
        lea rdx, [r14 + r12]
        cmp cl, 46
        je clink_LBB7_11
        jmp clink_LBB7_27
clink_LBB7_19:
        cmp r12d, 2
        jne clink_LBB7_27
        cmp cl, 46
        jne clink_LBB7_27
        cmp byte[r14 + 1], 46
        jne clink_LBB7_27
        test r15d, r15d
        je clink_LBB7_5
        dec rax
clink_LBB7_24:
        mov rdx, rax
        add rax, -1
        setb cl
        dec r15d
        cmp byte[rbx + rdx], 47
        je clink_LBB7_29
        test cl, cl
        jne clink_LBB7_24
        jmp clink_LBB7_29
clink_LBB7_27:
        inc r15d
        lea r13, [r15 + r12]
        cmp r13d, 4095
        ja clink_LBB7_5
        mov byte[rbx + rax], 47
        mov edi, r15d
        add rdi, rbx
        mov rsi, r14
        mov edx, r12d
        call copy_bytes
        mov r15d, r13d
clink_LBB7_29:
        add r14, r12
        jmp clink_LBB7_10
clink_LBB7_30:
        xor ecx, ecx
clink_LBB7_31:
        cmp rax, rcx
        je clink_LBB7_32
        movzx edx, byte[rbx + rcx]
        lea esi, [rdx - 65]
        lea edi, [rdx + 32]
        cmp esi, 26
        movzx esi, dil
        cmovae esi, edx
        mov byte[rbx + rcx], sil
        inc rcx
        jmp clink_LBB7_31
clink_LBB7_32:
        mov byte[rbx + rax], 0
        xor eax, eax
        test r15d, r15d
        setne al
clink_LBB7_33:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB7_5:
        xor eax, eax
        jmp clink_LBB7_33
snapshot:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov r14, rsi
        mov r15, rdi
        push 34
        pop rdi
        lea rdx, [rbp - 64]
        push 40
        pop rcx
        mov rsi, r15
        call clink_mutate
        test rax, rax
        jne clink_LBB8_1
        test byte[rbp - 64], 16
        jne clink_LBB8_1
        mov rdx, qword[rbp - 32]
        mov ebx, dword[in_used]
        mov eax, 67108864
        sub eax, ebx
        cmp rdx, rax
        ja clink_LBB8_1
        mov dword[r14], edx
        add rbx, qword[inputs]
        mov rdi, r15
        mov rsi, rbx
        call load_bounded
        mov ecx, dword[r14]
        cmp rax, rcx
        jne clink_LBB8_1
        add dword[in_used], ecx
        jmp clink_LBB8_6
clink_LBB8_1:
        xor ebx, ebx
clink_LBB8_6:
        mov rax, rbx
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
equal_bytes:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor edx, edx
        push 1
        pop rax
clink_LBB9_1:
        cmp ecx, edx
        je clink_LBB9_4
        mov r8b, byte[rdi + rdx]
        lea r9, [rdx + 1]
        cmp r8b, byte[rsi + rdx]
        mov rdx, r9
        je clink_LBB9_1
        xor eax, eax
clink_LBB9_4:
        pop rbp
        ret
read_archive:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov r14, r8
        mov dword[rbp - 132], ecx
        mov r15d, edx
        mov r13, rsi
        mov qword[rbp - 48], rdi
        mov rbx, qword[members]
        test rbx, rbx
        jne clink_LBB10_4
        mov edi, 262144
        call workspace
        mov qword[members], rax
        mov edi, 1048576
        call workspace
        mov qword[labels], rax
        mov edi, 1048576
        call table_mask
        mov dword[symbols+16], eax
        mov edi, 16777216
        call workspace
        mov qword[symbols], rax
        mov eax, dword[symbols+16]
        lea edi, [4*rax + 4]
        call workspace
        mov qword[symbols+8], rax
        mov edi, 16777216
        call workspace
        mov qword[library], rax
        mov eax, dword[symbols+16]
        lea edi, [4*rax + 4]
        call workspace
        mov rbx, qword[members]
        movq xmm0, rbx
        movq xmm1, qword[labels]
        punpcklqdq xmm1, xmm0
        pxor xmm0, xmm0
        pcmpeqd xmm1, xmm0
        pcmpeqd xmm0, dqword[symbols]
        mov qword[library+8], rax
        movdqa xmm2, xmm1
        shufps xmm2, xmm0, 221
        shufps xmm1, xmm0, 136
        andps xmm1, xmm2
        movmskps ecx, xmm1
        xor r12d, r12d
        test ecx, ecx
        jne clink_LBB10_42
        cmp qword[library], 0
        je clink_LBB10_42
        test rax, rax
        je clink_LBB10_42
clink_LBB10_4:
        call track_modules
        xor r12d, r12d
        test eax, eax
        je clink_LBB10_42
        lea r9, [rbp - 176]
        mov rdi, qword[rbp - 48]
        mov rsi, r13
        mov edx, r15d
        mov r13d, dword[rbp - 132]
        mov ecx, r13d
        mov r8, rbx
        call parse_archive
        test eax, eax
        je clink_LBB10_42
        test r13d, r13d
        je clink_LBB10_37
        mov eax, dword[machine]
        cmp eax, 34404
        je clink_LBB10_9
        test eax, eax
        jne clink_LBB10_42
clink_LBB10_9:
        mov r15d, dword[rbp - 160]
        lea rbx, [bind_thin.base]
        mov rdi, qword[rbp - 48]
        mov rsi, rbx
        call normalize
        test eax, eax
        je clink_LBB10_42
        lea rsi, [bind_thin.dest]
        mov rdi, r14
        call normalize
        test eax, eax
        je clink_LBB10_42
        cmp qword[thin_files], 0
        jne clink_LBB10_13
        mov edi, 16875520
        call workspace
        mov qword[thin_files], rax
        test rax, rax
        je clink_LBB10_42
clink_LBB10_13:
        mov rdi, rbx
        call length
        mov r12d, eax
        mov eax, eax
        inc r12d
        mov rcx, rax
clink_LBB10_14:
        sub rcx, 1
        jb clink_LBB10_15
        dec r12d
        cmp byte[rax + rbx - 1], 47
        mov rax, rcx
        jne clink_LBB10_14
        jmp clink_LBB10_17
clink_LBB10_37:
        mov rdi, qword[rbp - 176]
        test rdi, rdi
        je clink_LBB10_38
clink_LBB10_86:
        cmp dword[rbp - 144], 0
        mov ecx, dword[rbp - 160]
        mov r15d, dword[rbp - 156]
        mov r13d, dword[rbp - 148]
        je clink_LBB10_92
        push 1
        pop r8
        mov r14, rdi
        mov esi, r15d
        mov edx, r13d
        mov rbx, rcx
        call bsd_directory
        test eax, eax
        jne clink_LBB10_79
        xor r12d, r12d
        mov rdi, r14
        mov esi, r15d
        mov edx, r13d
        mov ecx, ebx
        xor r8d, r8d
        call bsd_directory
        test eax, eax
        jne clink_LBB10_79
        lea rdi, [clink_L_str_22]
        jmp clink_LBB10_90
clink_LBB10_38:
        mov eax, dword[rbp - 160]
        mov qword[rbp - 112], rax
clink_LBB10_44:
        xor r12d, r12d
        push 18
        pop rcx
        mov eax, r15d
        xor edx, edx
        div ecx
        cmp r15d, 18874386
        mov edi, 1048576
        cmovb edi, eax
        call start_directory
        mov r15, qword[rbp - 112]
clink_LBB10_45:
        cmp r12, r15
        je clink_LBB10_79
        mov rdi, qword[members]
        mov r8, r12
        shl r8, 6
        mov edx, dword[rdi + r8 + 24]
        cmp edx, 2
        jb clink_LBB10_76
        mov rsi, qword[rdi + r8 + 8]
        movzx ecx, word[rsi]
        test cx, cx
        je clink_LBB10_48
clink_LBB10_52:
        mov eax, 34404
        cmp cx, -31132
        je clink_LBB10_56
        movzx eax, cx
        jmp clink_LBB10_54
clink_LBB10_48:
        xor eax, eax
        cmp edx, 8
        jb clink_LBB10_54
        cmp word[rsi + 2], -1
        jne clink_LBB10_54
        cmp word[rsi + 4], 2
        jne clink_LBB10_54
        movzx ecx, word[rsi + 6]
        jmp clink_LBB10_52
clink_LBB10_54:
        cmp eax, 332
        jne clink_LBB10_76
        mov eax, 332
        cmp qword[rdi + r8 + 32], 0
        jne clink_LBB10_76
clink_LBB10_56:
        mov ecx, dword[machine]
        test ecx, ecx
        je clink_LBB10_58
        cmp eax, ecx
        jne clink_LBB10_76
clink_LBB10_58:
        mov qword[rbp - 88], r8
        mov qword[rbp - 80], rdi
        lea rdi, [rbp - 232]
        call module_header
        test eax, eax
        mov qword[rbp - 56], r12
        je clink_LBB10_77
        mov r14d, dword[rbp - 208]
        mov r15, qword[rbp - 232]
        mov r10d, dword[rbp - 192]
        lea r11d, [r10 - 1]
        lea ebx, [r10 - 2]
        lea ecx, [r12 + 1]
        mov dword[rbp - 64], ecx
        xor r12d, r12d
        mov qword[rbp - 72], r10
        mov qword[rbp - 96], r11
        mov qword[rbp - 128], rbx
clink_LBB10_60:
        mov ecx, r14d
        sub ecx, r12d
        jbe clink_LBB10_75
        mov esi, r12d
        imul esi, r10d
        add rsi, r15
        cmp r10d, 20
        jne clink_LBB10_63
        mov r8d, dword[rsi + 12]
        jmp clink_LBB10_64
clink_LBB10_63:
        movzx edx, word[rsi + 12]
        lea r8d, [rdx - 65536]
        cmp edx, 65534
        cmovb r8d, edx
clink_LBB10_64:
        movzx r13d, byte[r11 + rsi]
        cmp ecx, r13d
        jbe clink_LBB10_67
        cmp r8d, eax
        jbe clink_LBB10_68
        cmp r8d, -3
        jbe clink_LBB10_67
clink_LBB10_68:
        cmp byte[rsi + rbx], 2
        jne clink_LBB10_74
        cmp r8d, -2
        je clink_LBB10_74
        test r8d, r8d
        jne clink_LBB10_72
        cmp dword[rsi + 8], 0
        je clink_LBB10_74
clink_LBB10_72:
        mov ebx, eax
        and dword[rbp - 136], 0
        lea rdi, [rbp - 232]
        lea rdx, [rbp - 136]
        call input_name
        mov esi, dword[rbp - 136]
        mov rdi, rax
        mov edx, dword[rbp - 64]
        call provide
        test eax, eax
        je clink_LBB10_67
        mov eax, ebx
        mov r10, qword[rbp - 72]
        mov r11, qword[rbp - 96]
        mov rbx, qword[rbp - 128]
clink_LBB10_74:
        add r12d, r13d
        inc r12d
        jmp clink_LBB10_60
clink_LBB10_75:
        mov r15, qword[rbp - 112]
        mov r12, qword[rbp - 56]
clink_LBB10_76:
        inc r12
        jmp clink_LBB10_45
clink_LBB10_67:
        mov rdx, qword[rbp - 80]
        add rdx, qword[rbp - 88]
        lea rdi, [clink_L_str_24]
        mov rsi, qword[rbp - 48]
        xor ecx, ecx
        call archive_error
        mov r15, qword[rbp - 112]
clink_LBB10_78:
        xor r12d, r12d
        cmp qword[rbp - 56], r15
        jb clink_LBB10_42
clink_LBB10_79:
        xor ecx, ecx
        xor edx, edx
clink_LBB10_80:
        mov r15d, dword[symbols+20]
        cmp rdx, r15
        jae clink_LBB10_127
        mov rbx, qword[symbols]
        cmp dword[rbx + rcx + 12], 0
        je clink_LBB10_82
clink_LBB10_144:
        inc rdx
        add rcx, 16
        jmp clink_LBB10_80
clink_LBB10_82:
        mov rsi, qword[rbx + rcx]
        mov qword[rbp - 64], rcx
        mov rax, qword[rbp - 64]
        mov qword[rbp - 72], rdx
        mov edx, dword[rbx + rax + 8]
        lea rdi, [library]
        xor ecx, ecx
        call lookup
        mov rdx, qword[rbp - 72]
        mov rcx, qword[rbp - 64]
        test rax, rax
        je clink_LBB10_144
        add rbx, rcx
        mov qword[rbp - 96], rbx
        mov r13, qword[members]
        mov ebx, dword[rax + 12]
        shl rbx, 6
        lea r12, [rbx + r13]
        add r12, -64
        mov rdi, qword[rbp - 48]
        call length
        mov qword[rbp - 56], r12
        cmp dword[r12 + 28], 0
        jne clink_LBB10_84
        mov r14d, eax
        cmp dword[rbp - 132], 0
        je clink_LBB10_128
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 56]
        mov r12, qword[rbp - 96]
        mov rdx, r12
        call load_thin
        test eax, eax
        mov rdx, qword[rbp - 72]
        je clink_LBB10_127
        mov esi, dword[module_count]
        cmp esi, 256
        jne clink_LBB10_129
        jmp clink_LBB10_127
clink_LBB10_128:
        mov esi, dword[module_count]
        cmp esi, 256
        mov rdx, qword[rbp - 72]
        mov r12, qword[rbp - 96]
        je clink_LBB10_127
clink_LBB10_129:
        add r13, rbx
        cmp qword[r13 - 16], 0
        je clink_LBB10_130
        mov eax, dword[r13 - 8]
        add eax, 2
        jmp clink_LBB10_132
clink_LBB10_130:
        xor eax, eax
clink_LBB10_132:
        mov ecx, dword[r13 - 48]
        add ecx, r14d
        add eax, ecx
        add eax, 3
        cmp eax, 4096
        ja clink_LBB10_127
        mov dword[r13 - 36], 1
        mov dword[rbp - 128], esi
        mov r15d, esi
        mov rbx, r15
        shl r15, 12
        add r15, qword[labels]
        mov rdi, r15
        mov rsi, qword[rbp - 48]
        mov edx, r14d
        call copy_bytes
        mov eax, r14d
        inc r14d
        mov byte[rax + r15], 40
        lea rdi, [r14 + r15]
        mov rsi, qword[r13 - 64]
        mov edx, dword[r13 - 48]
        call copy_bytes
        add r14d, dword[r13 - 48]
        cmp qword[r13 - 16], 0
        je clink_LBB10_135
        lea edi, [r14 + 1]
        mov eax, r14d
        mov byte[r15 + rax], 40
        add rdi, r15
        mov rsi, qword[r13 - 16]
        mov edx, dword[r13 - 8]
        call copy_bytes
        mov eax, dword[r13 - 8]
        lea ecx, [rax + r14]
        inc ecx
        add r14d, eax
        add r14d, 2
        mov byte[r15 + rcx], 41
clink_LBB10_135:
        mov eax, r14d
        inc r14d
        mov byte[r15 + rax], 41
        mov byte[r15 + r14], 0
        imul rdi, rbx, 48
        lea rax, [mods]
        add rdi, rax
        mov rdx, qword[r13 - 56]
        mov ecx, dword[r13 - 40]
        mov rsi, r15
        call read_module
        test eax, eax
        je clink_LBB10_136
        mov ebx, dword[rbp - 128]
        inc ebx
        mov dword[module_count], ebx
        call track_modules
        test eax, eax
        je clink_LBB10_136
        cmp dword[r12 + 12], 0
        je clink_LBB10_141
        cmp byte[verbose], 1
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 72]
        jne clink_LBB10_144
        lea rdi, [clink_L_str_25]
        call print
        mov rdi, r15
        call print
        lea rdi, [clink_L_str_12]
        call print
        mov rdx, qword[rbp - 72]
        mov rcx, qword[rbp - 64]
        jmp clink_LBB10_144
clink_LBB10_127:
        xor r12d, r12d
        cmp rdx, r15
        setae r12b
        jmp clink_LBB10_42
clink_LBB10_92:
        mov qword[rbp - 64], rdi
        mov qword[rbp - 56], rcx
        mov ebx, r15d
        sub ebx, r13d
        jb clink_LBB10_123
        mov r12d, r13d
        mov rax, qword[rbp - 168]
        mov qword[rbp - 120], rax
        mov eax, dword[rbp - 152]
        mov dword[rbp - 100], eax
        mov rdi, qword[rbp - 64]
        mov esi, r13d
        xor edx, edx
        call directory_word
        mov rcx, rax
        mov qword[rbp - 88], rax
        cmp eax, 1048576
        ja clink_LBB10_123
        mov eax, ebx
        xor edx, edx
        div r12d
        cmp dword[rbp - 88], eax
        jbe clink_LBB10_95
clink_LBB10_123:
        lea rdi, [clink_L_str_22]
        xor r12d, r12d
clink_LBB10_90:
        mov rsi, qword[rbp - 48]
        xor edx, edx
        jmp clink_LBB10_91
clink_LBB10_15:
        xor r12d, r12d
clink_LBB10_17:
        xor eax, eax
        lea rcx, [thin_slots]
clink_LBB10_18:
        cmp rax, 32768
        je clink_LBB10_19
        and dword[rax + rcx], 0
        add rax, 4
        jmp clink_LBB10_18
clink_LBB10_19:
        lea rsi, [bind_thin.base]
        xor ecx, ecx
        mov dword[rbp - 64], 0
        mov qword[rbp - 112], r15
        mov dword[rbp - 88], r12d
clink_LBB10_20:
        cmp ecx, r15d
        je clink_LBB10_85
        mov r8, qword[members]
        mov edi, ecx
        shl rdi, 6
        mov rax, qword[r8 + rdi]
        cmp byte[rax], 47
        mov ebx, r12d
        mov eax, 0
        cmove ebx, eax
        lea r13, [r8 + rdi]
        mov eax, dword[r8 + rdi + 16]
        add eax, ebx
        cmp eax, 4096
        jae clink_LBB10_22
        mov dword[rbp - 96], ecx
        mov qword[rbp - 128], r8
        mov qword[rbp - 56], rdi
        lea r14, [r8 + rdi]
        add r14, 16
        lea rdi, [bind_thin.ref]
        mov edx, ebx
        mov r15, rsi
        call copy_bytes
        mov edi, ebx
        lea rax, [bind_thin.ref]
        add rdi, rax
        mov qword[rbp - 80], r13
        mov rsi, qword[r13]
        mov edx, dword[r14]
        call copy_bytes
        add ebx, dword[r14]
        lea rdi, [bind_thin.ref]
        mov byte[rbx + rdi], 0
        lea rbx, [bind_thin.key]
        mov rsi, rbx
        call normalize
        test eax, eax
        je clink_LBB10_25
        mov rdi, rbx
        mov rsi, r15
        call same
        test eax, eax
        jne clink_LBB10_25
        mov rdi, rbx
        lea rsi, [bind_thin.dest]
        call same
        test eax, eax
        jne clink_LBB10_28
        mov rdi, rbx
        call length
        mov r14d, eax
        mov rdi, rbx
        mov esi, eax
        call name_hash
        mov r12d, eax
        inc r14d
        mov dword[rbp - 72], r14d
        mov r15, qword[thin_files]
clink_LBB10_30:
        mov r14d, r12d
        and r14d, 8191
        lea r13, [thin_slots]
        mov eax, dword[r13 + 4*r14]
        test eax, eax
        je clink_LBB10_32
        lea r13, [bind_thin.key]
        jmp clink_LBB10_33
clink_LBB10_32:
        mov ecx, dword[rbp - 64]
        mov eax, ecx
        imul rbx, rax, 4120
        lea rdi, [r15 + rbx]
        inc ecx
        mov dword[rbp - 64], ecx
        mov dword[r13 + 4*r14], ecx
        lea r13, [bind_thin.key]
        mov rsi, r13
        mov edx, dword[rbp - 72]
        call copy_bytes
        and qword[r15 + rbx + 4096], 0
        and dword[r15 + rbx + 4108], 0
        and qword[r15 + rbx + 4112], 0
        mov r15, qword[thin_files]
        lea rax, [thin_slots]
        mov eax, dword[rax + 4*r14]
clink_LBB10_33:
        mov eax, eax
        imul rbx, rax, 4120
        lea r14, [r15 + rbx]
        add r14, -4120
        mov rdi, r13
        mov rsi, r14
        call same
        inc r12d
        test eax, eax
        je clink_LBB10_30
        mov rdx, qword[rbp - 128]
        mov rsi, qword[rbp - 56]
        mov qword[rdx + rsi + 32], r14
        cmp dword[rdx + rsi + 60], 0
        mov r12d, dword[rbp - 88]
        mov ecx, dword[rbp - 96]
        je clink_LBB10_36
        add r15, rbx
        mov rax, qword[r15 - 8]
        mov qword[rdx + rsi + 40], rax
        mov rax, qword[rbp - 80]
        mov qword[r15 - 8], rax
clink_LBB10_36:
        inc ecx
        mov r15, qword[rbp - 112]
        lea rsi, [bind_thin.base]
        jmp clink_LBB10_20
clink_LBB10_25:
        lea rdi, [clink_L_str_37]
        jmp clink_LBB10_26
clink_LBB10_136:
        lea rdi, [clink_L_str_24]
        jmp clink_LBB10_137
clink_LBB10_85:
        mov rdi, qword[rbp - 176]
        test rdi, rdi
        jne clink_LBB10_86
        mov ebx, dword[in_used]
        mov r14, r15
        shl r14, 6
        add r14, 64
        xor esi, esi
clink_LBB10_40:
        lea r15, [rsi + 64]
        cmp r14, r15
        je clink_LBB10_43
        add rsi, qword[members]
        xor r12d, r12d
        mov rdi, qword[rbp - 48]
        xor edx, edx
        call load_thin
        mov rsi, r15
        test eax, eax
        jne clink_LBB10_40
        jmp clink_LBB10_42
clink_LBB10_22:
        lea rdi, [clink_L_str_36]
        xor r12d, r12d
        mov rsi, qword[rbp - 48]
        mov rdx, r13
        jmp clink_LBB10_91
clink_LBB10_28:
        lea rdi, [clink_L_str_38]
clink_LBB10_26:
        xor r12d, r12d
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 80]
clink_LBB10_91:
        xor ecx, ecx
        call archive_error
        jmp clink_LBB10_42
clink_LBB10_84:
        lea rdi, [clink_L_str_23]
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rcx, qword[rbp - 96]
        jmp clink_LBB10_138
clink_LBB10_141:
        lea rdi, [clink_L_str_23]
clink_LBB10_137:
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        mov rcx, r12
clink_LBB10_138:
        call archive_error
        xor r12d, r12d
clink_LBB10_42:
        mov eax, r12d
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB10_95:
        mov rbx, qword[rbp - 88]
        mov edi, ebx
        call start_directory
        lea r13d, [rbx + 1]
        imul r13d, r12d
        mov rax, qword[members]
        mov qword[rbp - 80], rax
        mov r14d, ebx
        mov qword[rbp - 184], r14
        mov eax, r12d
        mov esi, r12d
        mov dword[rbp - 72], r15d
        mov dword[rbp - 112], r12d
clink_LBB10_96:
        mov ebx, r13d
        sub r14, 1
        jb clink_LBB10_100
        mov qword[rbp - 96], r14
        mov dword[rbp - 128], eax
        mov edi, eax
        mov r15, qword[rbp - 64]
        add rdi, r15
        xor edx, edx
        call directory_word
        mov rdi, qword[rbp - 80]
        mov esi, eax
        mov rdx, qword[rbp - 56]
        call member_number
        mov r12d, eax
        add rbx, r15
        mov r15d, dword[rbp - 72]
        mov r14, r13
        sub r15d, r13d
        mov rdi, rbx
        mov esi, r15d
        call bounded
        cmp eax, r15d
        mov r15d, dword[rbp - 72]
        je clink_LBB10_123
        mov r13d, eax
        mov rdi, rbx
        mov esi, eax
        mov edx, r12d
        call provide
        test eax, eax
        je clink_LBB10_123
        add r14d, r13d
        inc r14d
        mov r13, r14
        mov eax, dword[rbp - 128]
        mov esi, dword[rbp - 112]
        add eax, esi
        mov r14, qword[rbp - 96]
        jmp clink_LBB10_96
clink_LBB10_43:
        mov r15d, dword[in_used]
        sub r15d, ebx
        jmp clink_LBB10_44
clink_LBB10_77:
        mov rdx, qword[rbp - 80]
        add rdx, qword[rbp - 88]
        lea rdi, [clink_L_str_24]
        mov rsi, qword[rbp - 48]
        xor ecx, ecx
        call archive_error
        jmp clink_LBB10_78
clink_LBB10_100:
        cmp r15d, r13d
        jne clink_LBB10_101
clink_LBB10_103:
        cmp qword[rbp - 120], 0
        je clink_LBB10_79
        mov rax, qword[rbp - 88]
        add eax, eax
        mov rcx, qword[rbp - 56]
        lea r13d, [rax + 4*rcx]
        add r13d, 8
        cmp r13d, dword[rbp - 100]
        ja clink_LBB10_123
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 120]
        cmp dword[rcx], eax
        jne clink_LBB10_123
        mov rax, qword[rbp - 56]
        lea eax, [4*rax]
        mov eax, eax
        mov rcx, qword[rbp - 120]
        mov rdx, qword[rbp - 88]
        cmp dword[rcx + rax + 4], edx
        jne clink_LBB10_123
        add qword[rbp - 80], 20
        mov rcx, qword[rbp - 56]
        lea rcx, [4*rcx + 4]
        xor edx, edx
clink_LBB10_108:
        lea rsi, [rdx + 4]
        cmp rcx, rsi
        je clink_LBB10_109
        mov r9, qword[rbp - 80]
        lea rdi, [r9 + 64]
        and edx, -4
        mov r8, qword[rbp - 120]
        mov r8d, dword[r8 + rdx + 4]
        mov rdx, rsi
        cmp r8d, dword[r9]
        mov qword[rbp - 80], rdi
        je clink_LBB10_108
        jmp clink_LBB10_123
clink_LBB10_101:
        mov rax, r13
        inc eax
        cmp eax, r15d
        jne clink_LBB10_123
        mov rax, qword[rbp - 64]
        cmp byte[rax + rbx], 0
        jne clink_LBB10_123
        jmp clink_LBB10_103
clink_LBB10_109:
        mov rcx, qword[rbp - 120]
        add rax, rcx
        add rax, 8
        mov qword[rbp - 72], rax
        xor ecx, ecx
clink_LBB10_110:
        mov ebx, r13d
        cmp qword[rbp - 184], rcx
        je clink_LBB10_120
        mov rax, qword[rbp - 72]
        mov qword[rbp - 64], rcx
        movzx r14d, word[rax + 2*rcx]
        add rbx, qword[rbp - 120]
        mov r12d, dword[rbp - 100]
        sub r12d, r13d
        mov rdi, rbx
        mov esi, r12d
        call bounded
        test r14d, r14d
        je clink_LBB10_123
        cmp dword[rbp - 56], r14d
        jb clink_LBB10_123
        mov r15d, eax
        test eax, eax
        je clink_LBB10_123
        cmp r15d, 4095
        ja clink_LBB10_123
        cmp r15d, r12d
        je clink_LBB10_123
        lea rdi, [library]
        mov rsi, rbx
        mov edx, r15d
        xor ecx, ecx
        call lookup
        test rax, rax
        je clink_LBB10_123
        mov rcx, qword[rbp - 88]
        cmp dword[library+20], ecx
        jne clink_LBB10_119
        cmp dword[rax + 12], r14d
        jne clink_LBB10_123
clink_LBB10_119:
        add r13d, r15d
        inc r13d
        mov rcx, qword[rbp - 64]
        inc rcx
        jmp clink_LBB10_110
clink_LBB10_120:
        cmp dword[rbp - 100], r13d
        je clink_LBB10_79
        inc r13d
        cmp r13d, dword[rbp - 100]
        jne clink_LBB10_123
        mov rax, qword[rbp - 120]
        cmp byte[rax + rbx], 0
        jne clink_LBB10_123
        jmp clink_LBB10_79
read_module:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r14, rdx
        mov rbx, rsi
        mov r15, rdi
        mov rsi, rdx
        mov qword[rbp - 56], rcx
        mov edx, ecx
        call module_header
        mov r12d, eax
        xor eax, eax
        test r12d, r12d
        je clink_LBB11_43
        mov ecx, 262144
        sub ecx, dword[nparts]
        cmp r12d, ecx
        ja clink_LBB11_43
        mov ecx, dword[r15 + 24]
        mov edx, 1048576
        sub edx, dword[nmap]
        cmp ecx, edx
        ja clink_LBB11_43
        mov dword[rbp - 68], ecx
        mov eax, dword[r15 + 40]
        cmp eax, 20
        push 56
        pop rcx
        push 20
        pop rsi
        cmove esi, ecx
        mov edi, dword[r15]
        imul r13d, r12d, 40
        lea rcx, [r14 + 6]
        xor edx, edx
        cmp eax, 20
        sete dl
        mov eax, dword[r14 + 4*rdx + 4]
        mov dword[rbp - 96], eax
        mov qword[r15 + 16], rbx
        cmovne rcx, r14
        movzx eax, word[rcx]
        mov dword[machine], eax
        jne clink_LBB11_5
        mov byte[out_stride], 1
clink_LBB11_5:
        add r13d, esi
        sub edi, r14d
        mov rbx, qword[rbp - 56]
        lea eax, [rbx + 7]
        shr eax, 3
        mov rcx, qword[regions]
        xor edx, edx
clink_LBB11_6:
        cmp rax, rdx
        je clink_LBB11_7
        mov byte[rcx + rdx], 0
        inc rdx
        jmp clink_LBB11_6
clink_LBB11_7:
        mov dword[rbp - 88], edi
        mov dword[rbp - 80], esi
        mov edi, ebx
        xor esi, esi
        mov edx, r13d
        call claim
        test eax, eax
        je clink_LBB11_8
        mov dword[rbp - 60], r13d
        mov edx, dword[r15 + 40]
        mov r13d, dword[rbp - 68]
        imul edx, r13d
        add edx, dword[r15 + 36]
        mov edi, ebx
        mov esi, dword[rbp - 88]
        call claim
        test eax, eax
        mov eax, 0
        je clink_LBB11_43
        mov eax, dword[nmap]
        mov dword[r15 + 32], eax
        mov ecx, dword[nparts]
        mov dword[r15 + 28], ecx
        add eax, r13d
        mov dword[nmap], eax
        mov eax, dword[rbp - 80]
        add rax, r14
        mov qword[rbp - 80], rax
        mov r13d, r12d
        xor eax, eax
        mov qword[rbp - 112], rax
        xor eax, eax
        mov qword[rbp - 104], r13
clink_LBB11_12:
        cmp rax, r13
        je clink_LBB11_13
        mov qword[rbp - 88], rax
        imul r12d, eax, 40
        add r12, qword[rbp - 80]
        mov rdi, r12
        push 8
        pop rsi
        call bounded
        mov dword[rbp - 72], eax
        test eax, eax
        je clink_LBB11_42
        mov ecx, eax
        cmp byte[r12], 47
        mov rax, r12
        jne clink_LBB11_21
        mov rax, qword[rbp - 112]
        and eax, -8
        add rax, qword[rbp - 80]
        mov ecx, ecx
        xor esi, esi
        push 1
        pop rdx
clink_LBB11_17:
        cmp rcx, rdx
        je clink_LBB11_20
        movzx edi, byte[rax + rdx]
        lea r8d, [rdi - 58]
        cmp r8b, -10
        jb clink_LBB11_42
        imul esi, esi, 10
        add esi, edi
        add esi, -48
        inc rdx
        jmp clink_LBB11_17
clink_LBB11_20:
        mov rdi, r15
        lea rdx, [rbp - 72]
        call long_name
        test rax, rax
        je clink_LBB11_42
clink_LBB11_21:
        mov r13d, dword[r12 + 36]
        mov ecx, r13d
        not ecx
        test ecx, 15728640
        je clink_LBB11_42
        cmp word[r12 + 34], 0
        jne clink_LBB11_42
        mov rsi, qword[parts]
        mov ecx, dword[nparts]
        lea edx, [rcx + 1]
        mov dword[nparts], edx
        imul r10, rcx, 88
        mov qword[rsi + r10 + 16], rax
        mov eax, dword[rbp - 72]
        mov dword[rsi + r10 + 32], eax
        mov eax, r13d
        and eax, -16777217
        mov dword[rsi + r10 + 40], eax
        mov eax, dword[rbp - 96]
        mov qword[rbp - 120], rsi
        mov dword[rsi + r10 + 56], eax
        mov eax, dword[r12 + 16]
        mov dword[rbp - 64], eax
        mov r9d, dword[r12 + 20]
        test r13b, r13b
        mov qword[rbp - 128], r10
        jns clink_LBB11_25
        test r9d, r9d
        je clink_LBB11_26
clink_LBB11_25:
        mov rdi, qword[rbp - 56]
        mov esi, r9d
        mov edx, dword[rbp - 64]
        mov ebx, r13d
        mov r13, r9
        call claim
        mov r9, r13
        mov r13d, ebx
        test eax, eax
        je clink_LBB11_42
clink_LBB11_26:
        mov esi, dword[r12 + 24]
        movzx r11d, word[r12 + 32]
        test byte[r12 + 39], 1
        jne clink_LBB11_27
        mov ebx, esi
        test r11d, r11d
        jne clink_LBB11_35
        xor r11d, r11d
        mov byte[rbp - 41], 1
        mov ebx, esi
        jmp clink_LBB11_41
clink_LBB11_27:
        mov rax, qword[rbp - 56]
        sub eax, esi
        setb cl
        cmp r11d, 65535
        jne clink_LBB11_42
        cmp esi, dword[rbp - 60]
        jb clink_LBB11_42
        test cl, cl
        jne clink_LBB11_42
        cmp eax, 10
        jb clink_LBB11_42
        mov r11d, dword[r14 + rsi]
        cmp r11d, 65536
        jb clink_LBB11_42
        cmp dword[r14 + rsi + 4], 0
        jne clink_LBB11_42
        cmp word[r14 + rsi + 8], 0
        jne clink_LBB11_42
        dec r11d
        lea ebx, [rsi + 10]
clink_LBB11_35:
        cmp ebx, dword[rbp - 60]
        jb clink_LBB11_42
        mov rax, qword[rbp - 56]
        sub eax, ebx
        jb clink_LBB11_42
        test r13b, r13b
        sets cl
        xor edx, edx
        push 10
        pop rdi
        div edi
        test r11d, r11d
        sete byte[rbp - 41]
        setne dl
        test cl, dl
        jne clink_LBB11_42
        cmp r11d, eax
        ja clink_LBB11_42
clink_LBB11_41:
        mov dword[rbp - 92], ebx
        bt r13d, 24
        mov eax, r11d
        adc eax, 0
        imul edx, eax, 10
        mov rdi, qword[rbp - 56]
        mov rbx, r9
        mov r12d, r11d
        call claim
        mov r10d, dword[rbp - 92]
        mov r8, qword[rbp - 128]
        test eax, eax
        je clink_LBB11_42
        lea rax, [r14 + rbx]
        mov edx, dword[rbp - 64]
        test edx, edx
        mov esi, 0
        cmove rax, rsi
        test r13b, r13b
        mov rdi, qword[rbp - 120]
        mov dword[rdi + r8 + 60], edx
        cmovs rax, rsi
        mov ecx, r10d
        add rcx, r14
        cmp byte[rbp - 41], 0
        lea rdx, [rdi + r8]
        cmovne rcx, rsi
        mov qword[rdx], rax
        mov qword[rdi + r8 + 8], rcx
        mov dword[rdi + r8 + 72], r12d
        mov eax, dword[r15 + 32]
        mov dword[rdi + r8 + 76], eax
        mov eax, dword[rbp - 68]
        mov dword[rdi + r8 + 80], eax
        mov rax, qword[rbp - 88]
        inc rax
        add qword[rbp - 112], 40
        mov r13, qword[rbp - 104]
        jmp clink_LBB11_12
clink_LBB11_8:
        xor eax, eax
        jmp clink_LBB11_43
clink_LBB11_42:
        xor eax, eax
        mov rcx, qword[rbp - 88]
        cmp rcx, qword[rbp - 104]
        setae al
clink_LBB11_43:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB11_13:
        push 1
        pop rax
        jmp clink_LBB11_43
track_modules:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
clink_LBB12_1:
        mov ecx, dword[tracked]
        mov eax, dword[module_count]
        cmp ecx, eax
        jae clink_LBB12_2
        lea edx, [rcx + 1]
        mov dword[tracked], edx
        imul rsi, rdx, 48
        cmp edx, eax
        lea rdx, [mods]
        lea rax, [rsi + rdx + 28]
        lea rsi, [nparts]
        cmove rax, rsi
        mov eax, dword[rax]
        imul rdi, rcx, 48
        lea r14, [rdi + rdx]
        add r14, 24
        mov rdx, qword[regions]
        xor esi, esi
clink_LBB12_4:
        mov ecx, dword[r14]
        cmp rsi, rcx
        jae clink_LBB12_5
        mov byte[rdx + rsi], 0
        inc rsi
        jmp clink_LBB12_4
clink_LBB12_5:
        lea rcx, [mods]
        lea rsi, [rcx + rdi]
        mov qword[rbp - 56], rsi
        mov qword[rbp - 64], rdi
        mov esi, dword[rdi + rcx + 28]
        mov rdi, qword[parts]
        mov r8d, dword[machine]
clink_LBB12_6:
        cmp rsi, rax
        jae clink_LBB12_7
        imul rcx, rsi, 88
        lea r9, [rdi + rcx]
        add r9, 72
        xor r10d, r10d
        xor r11d, r11d
clink_LBB12_17:
        mov ecx, dword[r9]
        cmp r11, rcx
        jae clink_LBB12_28
        cmp r8d, 34404
        sete r12b
        mov rbx, qword[r9 - 64]
        mov r15d, r10d
        and r15d, -2
        movzx r13d, word[rbx + r15 + 8]
        cmp r13w, 15
        sete cl
        test r13w, r13w
        je clink_LBB12_27
        and cl, r12b
        jne clink_LBB12_27
        mov ebx, dword[rbx + r15 + 4]
        cmp r13w, 20
        jne clink_LBB12_23
        cmp r8d, 332
        jne clink_LBB12_23
        cmp ebx, -1
        je clink_LBB12_27
clink_LBB12_23:
        cmp ebx, dword[r14]
        jae clink_LBB12_24
        mov byte[rdx + rbx], 1
clink_LBB12_27:
        inc r11
        add r10, 10
        jmp clink_LBB12_17
clink_LBB12_28:
        inc rsi
        jmp clink_LBB12_6
clink_LBB12_7:
        lea rax, [mods]
        mov rcx, qword[rbp - 64]
        lea r12, [rcx + rax]
        add r12, 40
        xor r13d, r13d
clink_LBB12_8:
        mov ecx, dword[r14]
        sub ecx, r13d
        jbe clink_LBB12_1
        mov eax, dword[r12]
        mov esi, eax
        imul esi, r13d
        mov rdx, qword[rbp - 56]
        add rsi, qword[rdx]
        lea edx, [rax - 1]
        movzx r15d, byte[rdx + rsi]
        cmp ecx, r15d
        jbe clink_LBB12_24
        lea ecx, [rax - 2]
        cmp byte[rsi + rcx], 2
        jne clink_LBB12_36
        cmp eax, 20
        jne clink_LBB12_29
        mov eax, dword[rsi + 12]
        jmp clink_LBB12_13
clink_LBB12_29:
        movzx eax, word[rsi + 12]
        cmp eax, 65533
        ja clink_LBB12_30
clink_LBB12_13:
        test eax, eax
        jne clink_LBB12_30
        cmp dword[rsi + 8], 0
        je clink_LBB12_15
clink_LBB12_30:
        xor ebx, ebx
clink_LBB12_31:
        mov rdi, qword[rbp - 56]
        lea rdx, [rbp - 44]
        call input_name
        test rax, rax
        je clink_LBB12_24
        mov edx, dword[rbp - 44]
        test edx, edx
        je clink_LBB12_24
        lea rdi, [symbols]
        mov rsi, rax
        push 1
        pop rcx
        call lookup
        test rax, rax
        sete cl
        or bl, cl
        je clink_LBB12_34
        test rax, rax
        jne clink_LBB12_36
        jmp clink_LBB12_24
clink_LBB12_34:
        mov dword[rax + 12], 1
clink_LBB12_36:
        add r13d, r15d
        inc r13d
        jmp clink_LBB12_8
clink_LBB12_15:
        mov rax, qword[regions]
        mov ecx, r13d
        mov bl, 1
        cmp byte[rax + rcx], 0
        jne clink_LBB12_31
        jmp clink_LBB12_36
clink_LBB12_24:
        xor eax, eax
clink_LBB12_25:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB12_2:
        push 1
        pop rax
        jmp clink_LBB12_25
        align 16
clink_LCPI13_0:
        db 16 dup 0
parse_archive:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov qword[rbp - 216], r9
        mov qword[rbp - 232], r8
        mov dword[rbp - 60], ecx
        mov r15d, edx
        mov r12, rsi
        mov qword[rbp - 176], rdi
        lea rax, [rsi + 2]
        mov qword[rbp - 224], rax
        push 4
        pop rax
        push 8
        pop rcx
        xor r8d, r8d
        xor edx, edx
        mov qword[rbp - 184], rdx
        mov r13d, ecx
        xor ecx, ecx
        mov qword[rbp - 72], rcx
        mov dword[rbp - 52], eax
        mov dword[rbp - 156], 0
        mov dword[rbp - 124], 0
        mov dword[rbp - 44], 0
        xor eax, eax
        mov qword[rbp - 80], rax
        xor eax, eax
        mov qword[rbp - 200], rax
        xor ecx, ecx
        mov dword[rbp - 56], r15d
        mov qword[rbp - 136], rsi
clink_LBB13_1:
        mov ebx, r15d
        sub ebx, r13d
        jbe clink_LBB13_128
        mov qword[rbp - 120], rcx
        and dword[rbp - 168], 0
        cmp ebx, 60
        jb clink_LBB13_134
        mov eax, r13d
        mov qword[rbp - 152], rax
        lea r14, [r12 + rax]
        cmp byte[r14 + 58], 96
        jne clink_LBB13_134
        cmp byte[r14 + 59], 10
        jne clink_LBB13_134
        cmp dword[rbp - 60], 0
        mov qword[rbp - 96], r8
        mov qword[rbp - 88], r13
        je clink_LBB13_12
        cmp byte[r14], 47
        jne clink_LBB13_12
        mov al, byte[r14 + 1]
        add al, -48
        cmp al, 9
        ja clink_LBB13_12
        push 48
        pop rax
clink_LBB13_9:
        cmp rax, 58
        je clink_LBB13_58
        mov cl, byte[r14 + rax]
        add cl, -48
        cmp cl, 9
        ja clink_LBB13_59
        inc rax
        jmp clink_LBB13_9
clink_LBB13_12:
        lea rdi, [r14 + 48]
        push 10
        pop rsi
        lea rdx, [rbp - 168]
        call decimal
        mov r8, qword[rbp - 96]
        test eax, eax
        je clink_LBB13_134
        mov r9d, dword[rbp - 168]
        mov eax, r9d
        and eax, 1
        add eax, r9d
        add ebx, -60
        cmp eax, ebx
        ja clink_LBB13_134
        lea rdx, [r14 + 60]
        xor esi, esi
        test r9b, 1
        jne clink_LBB13_16
        xor r10d, r10d
        jmp clink_LBB13_18
clink_LBB13_16:
        cmp byte[rdx + r9], 10
        jne clink_LBB13_134
        xor r10d, r10d
        push 1
        pop rax
        mov esi, eax
clink_LBB13_18:
        lea rcx, [r14 + 59]
        push 14
        pop rax
        push 16
        pop r12
clink_LBB13_19:
        mov r13, r12
        sub r12, 1
        jb clink_LBB13_134
        mov ebx, eax
        mov eax, r12d
        mov r15b, byte[r14 + rax]
        lea eax, [rbx - 1]
        cmp r15b, 32
        je clink_LBB13_19
        cmp r13d, 7
        mov qword[rbp - 112], r9
        mov dword[rbp - 48], r10d
        mov qword[rbp - 144], rsi
        je clink_LBB13_35
        cmp r13d, 2
        je clink_LBB13_25
        cmp r13d, 1
        jne clink_LBB13_38
        cmp byte[r14], 47
        je clink_LBB13_36
        jmp clink_LBB13_38
clink_LBB13_25:
        cmp byte[r14], 47
        jne clink_LBB13_38
        cmp byte[r14 + 1], 47
        jne clink_LBB13_38
        cmp qword[rbp - 80], 0
        jne clink_LBB13_134
        cmp dword[rbp - 72], 0
        jne clink_LBB13_134
        cmp dword[rbp - 44], 0
        jne clink_LBB13_134
        mov qword[rbp - 104], rdx
        mov ebx, r9d
        lea r15, [r14 + 60]
        xor eax, eax
clink_LBB13_31:
        xor ecx, ecx
        cmp rbx, rax
        je clink_LBB13_106
        movzx r8d, byte[r15 + rax]
        xor edx, edx
        test r8d, r8d
        je clink_LBB13_108
        cmp r8d, 10
        je clink_LBB13_107
        inc rax
        jmp clink_LBB13_31
clink_LBB13_35:
        mov qword[rbp - 104], rdx
        mov rdi, r14
        lea rsi, [clink_L_str_26]
        push 7
        pop rdx
        mov qword[rbp - 192], rcx
        call equal_bytes
        mov rcx, qword[rbp - 192]
        mov r10d, dword[rbp - 48]
        mov rdx, qword[rbp - 104]
        mov rsi, qword[rbp - 144]
        mov r9, qword[rbp - 112]
        mov r8, qword[rbp - 96]
        test eax, eax
        je clink_LBB13_38
clink_LBB13_36:
        cmp dword[rbp - 88], 8
        jne clink_LBB13_64
        cmp r13d, 7
        push 8
        pop rax
        mov ecx, dword[rbp - 52]
        cmove ecx, eax
        mov dword[rbp - 52], ecx
        mov eax, r9d
        mov dword[rbp - 124], r9d
        jmp clink_LBB13_73
clink_LBB13_38:
        cmp dword[rbp - 44], 4096
        je clink_LBB13_134
        cmp dword[rbp - 60], 0
        sete al
        or al, r10b
        je clink_LBB13_130
        mov qword[rbp - 192], rcx
        and dword[rbp - 164], 0
        and dword[rbp - 160], 0
        cmp r13d, 3
        jb clink_LBB13_52
        mov qword[rbp - 104], rdx
        mov rdi, r14
        lea rsi, [clink_L_str_29]
        push 3
        pop rdx
        call equal_bytes
        mov r10d, dword[rbp - 48]
        test eax, eax
        je clink_LBB13_52
        cmp qword[rbp - 80], 0
        jne clink_LBB13_134
        cmp qword[rbp - 120], 0
        je clink_LBB13_45
        cmp dword[rbp - 72], 0
        je clink_LBB13_134
clink_LBB13_45:
        lea rdi, [r14 + 3]
        lea esi, [r13 - 3]
        lea rdx, [rbp - 164]
        call decimal
        mov rdi, qword[rbp - 104]
        mov rcx, qword[rbp - 112]
        test eax, eax
        je clink_LBB13_134
        mov r15d, dword[rbp - 164]
        test r15d, r15d
        je clink_LBB13_134
        cmp r15d, ecx
        ja clink_LBB13_134
        cmp r15d, 272
        ja clink_LBB13_134
        mov rax, r15
        mov rcx, qword[rbp - 192]
clink_LBB13_50:
        mov r12, rax
        xor ebx, ebx
        sub rax, 1
        jb clink_LBB13_89
        cmp byte[rcx + r12], 0
        je clink_LBB13_50
        jmp clink_LBB13_90
clink_LBB13_52:
        cmp byte[r14], 47
        jne clink_LBB13_57
        mov eax, r13d
        mov rdi, qword[rbp - 152]
        add rdi, qword[rbp - 224]
        push 1
        pop r12
        mov r15, qword[rbp - 80]
clink_LBB13_54:
        cmp r12, rax
        jae clink_LBB13_74
        mov cl, byte[rdi - 1]
        lea edx, [rcx - 48]
        cmp dl, 9
        ja clink_LBB13_75
        inc r12
        inc rdi
        dec ebx
        jmp clink_LBB13_54
clink_LBB13_57:
        cmp r15b, 47
        cmovne r12d, r13d
        xor ebx, ebx
        xor r15d, r15d
        mov rdi, r14
        jmp clink_LBB13_90
clink_LBB13_58:
        push 58
        pop rax
        jmp clink_LBB13_60
clink_LBB13_59:
        cmp rax, 48
        je clink_LBB13_134
clink_LBB13_60:
        mov eax, eax
clink_LBB13_61:
        cmp rax, 58
        je clink_LBB13_63
        cmp byte[r14 + rax], 32
        lea rax, [rax + 1]
        je clink_LBB13_61
        jmp clink_LBB13_134
clink_LBB13_63:
        lea rdx, [r14 + 60]
        mov r10b, 1
        xor esi, esi
        xor r9d, r9d
        jmp clink_LBB13_18
clink_LBB13_64:
        cmp dword[rbp - 60], 0
        jne clink_LBB13_134
        cmp qword[rbp - 120], 0
        je clink_LBB13_134
        cmp dword[rbp - 72], 0
        jne clink_LBB13_134
        cmp dword[rbp - 52], 4
        jne clink_LBB13_134
        cmp qword[rbp - 200], 0
        jne clink_LBB13_134
        cmp qword[rbp - 80], 0
        jne clink_LBB13_134
        cmp dword[rbp - 44], 0
        jne clink_LBB13_134
        cmp r13d, 1
        jne clink_LBB13_134
        xor eax, eax
        mov qword[rbp - 72], rax
        push 4
        pop rax
        mov dword[rbp - 52], eax
        mov eax, r9d
        mov dword[rbp - 156], r9d
        mov dword[rbp - 44], 0
        xor eax, eax
        mov qword[rbp - 80], rax
        mov rax, rdx
        mov qword[rbp - 200], rdx
        mov rdx, qword[rbp - 120]
clink_LBB13_73:
        mov r15d, dword[rbp - 56]
        mov r12, qword[rbp - 136]
        mov r13, qword[rbp - 88]
        jmp clink_LBB13_105
clink_LBB13_74:
        xor ebx, ebx
        jmp clink_LBB13_79
clink_LBB13_75:
        cmp cl, 58
        setne al
        mov ecx, r10d
        xor cl, 1
        or cl, al
        jne clink_LBB13_132
        mov esi, ebx
        lea rdx, [rbp - 160]
        call decimal
        test eax, eax
        je clink_LBB13_132
        mov ebx, dword[rbp - 160]
        cmp ebx, 8
        jb clink_LBB13_132
        mov eax, ebx
        and eax, 1
        jne clink_LBB13_132
clink_LBB13_79:
        lea rdi, [r14 + 1]
        dec r12d
        mov esi, r12d
        lea rdx, [rbp - 204]
        call decimal
        test eax, eax
        je clink_LBB13_127
        mov ecx, dword[rbp - 204]
        mov rax, qword[rbp - 184]
        sub eax, ecx
        jbe clink_LBB13_127
        test ecx, ecx
        mov rdi, qword[rbp - 96]
        je clink_LBB13_83
        lea edx, [rcx - 1]
        cmp byte[r15 + rdx], dil
        jne clink_LBB13_127
clink_LBB13_83:
        lea r8, [r15 + rcx]
        mov rdx, rax
        neg rdx
        push -1
        pop r12
clink_LBB13_84:
        lea rsi, [rdx + r12]
        cmp rsi, -1
        je clink_LBB13_127
        mov esi, ecx
        inc r12
        inc ecx
        cmp byte[r15 + rsi], dil
        jne clink_LBB13_84
        test r12d, r12d
        je clink_LBB13_127
        cmp eax, r12d
        je clink_LBB13_127
        cmp dil, 1
        adc r12d, -1
        xor r15d, r15d
        mov rdi, r8
        jmp clink_LBB13_90
clink_LBB13_89:
        xor r12d, r12d
clink_LBB13_90:
        mov r13, rdi
        mov esi, r12d
        mov edx, dword[rbp - 60]
        call member_name
        test eax, eax
        je clink_LBB13_131
        cmp byte[r14], 47
        mov esi, r15d
        mov r9, qword[rbp - 112]
        mov edx, dword[rbp - 48]
        je clink_LBB13_102
        mov ecx, r12d
        cmp r12d, 7
        mov qword[rbp - 152], rsi
        jb clink_LBB13_94
        mov eax, r12d
        lea rdi, [rax + r13]
        add rdi, -7
        lea rsi, [clink_L_str_33]
        push 7
        pop rdx
        call equal_bytes
        mov rsi, qword[rbp - 152]
        mov edx, dword[rbp - 48]
        mov r9, qword[rbp - 112]
        lea ecx, [r12 - 7]
        test eax, eax
        cmove ecx, r12d
clink_LBB13_94:
        cmp ecx, 12
        je clink_LBB13_97
        cmp ecx, 9
        jne clink_LBB13_102
        mov rdi, r13
        lea rsi, [clink_L_str_34]
        push 9
        pop rdx
        call equal_bytes
        mov rsi, qword[rbp - 152]
        mov edx, dword[rbp - 48]
        mov r9, qword[rbp - 112]
        push 4
        jmp clink_LBB13_98
clink_LBB13_97:
        mov rdi, r13
        lea rsi, [clink_L_str_35]
        push 12
        pop rdx
        call equal_bytes
        mov rsi, qword[rbp - 152]
        mov edx, dword[rbp - 48]
        mov r9, qword[rbp - 112]
        push 8
clink_LBB13_98:
        pop rcx
        test eax, eax
        je clink_LBB13_102
        cmp dword[rbp - 88], 8
        jne clink_LBB13_134
        lea rdx, [r14 + rsi]
        add rdx, 60
        mov eax, r9d
        sub eax, r15d
        mov dword[rbp - 124], eax
        push 1
        pop rax
        mov qword[rbp - 72], rax
        mov dword[rbp - 52], ecx
        mov r13, qword[rbp - 88]
        jmp clink_LBB13_103
clink_LBB13_102:
        mov ecx, dword[rbp - 44]
        mov eax, ecx
        inc ecx
        mov dword[rbp - 44], ecx
        shl rax, 6
        lea rcx, [r14 + rsi]
        add rcx, 60
        test dl, dl
        mov edx, 0
        cmove rdx, rcx
        mov ecx, r9d
        sub ecx, r15d
        mov rsi, qword[rbp - 232]
        mov qword[rsi + rax], r13
        mov qword[rsi + rax + 8], rdx
        mov dword[rsi + rax + 16], r12d
        mov r13, qword[rbp - 88]
        mov dword[rsi + rax + 20], r13d
        mov dword[rsi + rax + 24], ecx
        and dword[rsi + rax + 28], 0
        xorps xmm0, xmm0
        movups dqword[rsi + rax + 32], xmm0
        and qword[rsi + rax + 48], 0
        and dword[rsi + rax + 56], 0
        mov dword[rsi + rax + 60], ebx
        mov rdx, qword[rbp - 120]
clink_LBB13_103:
        mov r15d, dword[rbp - 56]
        mov r12, qword[rbp - 136]
        mov r8, qword[rbp - 96]
clink_LBB13_104:
        mov rsi, qword[rbp - 144]
clink_LBB13_105:
        add r13d, r9d
        add r13d, esi
        add r13d, 60
        mov rcx, rdx
        jmp clink_LBB13_1
clink_LBB13_106:
        mov r8b, 10
        push -1
        pop rdx
        xor eax, eax
        mov qword[rbp - 96], rax
        jmp clink_LBB13_110
clink_LBB13_107:
        xor eax, eax
        mov qword[rbp - 96], rax
        push -1
        pop rdx
        jmp clink_LBB13_110
clink_LBB13_108:
        cmp dword[rbp - 60], 0
        jne clink_LBB13_129
        mov al, 1
        mov qword[rbp - 96], rax
        xor r8d, r8d
clink_LBB13_110:
        mov dword[rbp - 44], edx
clink_LBB13_111:
        cmp ecx, r9d
        jae clink_LBB13_125
        lea eax, [rcx + 1]
        mov edi, ecx
        cmp eax, r9d
        mov r13, qword[rbp - 88]
        jne clink_LBB13_115
        mov al, byte[r14 + rdi + 60]
        cmp al, 10
        je clink_LBB13_126
        cmp al, r8b
        je clink_LBB13_126
clink_LBB13_115:
        cmp ecx, r9d
        mov r13d, r9d
        cmova r13d, ecx
        mov rax, rdi
clink_LBB13_116:
        cmp rax, rbx
        jae clink_LBB13_120
        cmp byte[r15 + rax], r8b
        je clink_LBB13_119
        inc rax
        jmp clink_LBB13_116
clink_LBB13_119:
        mov r13d, eax
clink_LBB13_120:
        cmp r13d, r9d
        je clink_LBB13_129
        cmp r13d, ecx
        je clink_LBB13_129
        cmp byte[rbp - 96], 0
        jne clink_LBB13_124
        lea eax, [r13 - 1]
        cmp byte[r14 + rax + 60], 47
        jne clink_LBB13_129
clink_LBB13_124:
        add rdi, r15
        mov esi, edx
        sub esi, ecx
        add esi, r13d
        mov edx, dword[rbp - 60]
        mov r12, r8
        call member_name
        mov edx, dword[rbp - 44]
        mov r9, qword[rbp - 112]
        mov r8, r12
        xor ecx, ecx
        test eax, eax
        setne cl
        add ecx, r13d
        test eax, eax
        jne clink_LBB13_111
        jmp clink_LBB13_129
clink_LBB13_125:
        xor eax, eax
        mov qword[rbp - 72], rax
        mov eax, r9d
        mov qword[rbp - 184], rax
        mov dword[rbp - 44], 0
        mov rax, qword[rbp - 104]
        mov qword[rbp - 80], rax
        mov rdx, qword[rbp - 120]
        mov r15d, dword[rbp - 56]
        mov r12, qword[rbp - 136]
        mov r13, qword[rbp - 88]
        jmp clink_LBB13_104
clink_LBB13_126:
        xor eax, eax
        mov qword[rbp - 72], rax
        mov qword[rbp - 184], rcx
        mov dword[rbp - 44], 0
        mov rax, qword[rbp - 104]
        mov qword[rbp - 80], rax
        mov rdx, qword[rbp - 120]
        mov r15d, dword[rbp - 56]
        mov r12, qword[rbp - 136]
        jmp clink_LBB13_104
clink_LBB13_127:
        lea rdi, [clink_L_str_31]
        jmp clink_LBB13_133
clink_LBB13_128:
        mov rax, qword[rbp - 216]
        mov qword[rax], rcx
        mov rcx, qword[rbp - 200]
        mov qword[rax + 8], rcx
        mov ecx, dword[rbp - 44]
        mov dword[rax + 16], ecx
        mov ecx, dword[rbp - 124]
        mov dword[rax + 20], ecx
        mov ecx, dword[rbp - 156]
        mov dword[rax + 24], ecx
        mov ecx, dword[rbp - 52]
        mov dword[rax + 28], ecx
        mov rcx, qword[rbp - 72]
        mov dword[rax + 32], ecx
        push 1
        pop rax
        jmp clink_LBB13_135
clink_LBB13_129:
        lea rdi, [clink_L_str_27]
        jmp clink_LBB13_133
clink_LBB13_130:
        lea rdi, [clink_L_str_28]
        jmp clink_LBB13_133
clink_LBB13_131:
        lea rdi, [clink_L_str_32]
        jmp clink_LBB13_133
clink_LBB13_132:
        lea rdi, [clink_L_str_30]
clink_LBB13_133:
        mov rsi, qword[rbp - 176]
        xor edx, edx
        xor ecx, ecx
        call archive_error
clink_LBB13_134:
        xor eax, eax
clink_LBB13_135:
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
load_thin:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r15, rdx
        mov r14, rsi
        mov rbx, rdi
        mov r12, qword[rsi + 32]
        mov r13, qword[r12 + 4096]
        test r13, r13
        jne clink_LBB14_3
        lea rsi, [r12 + 4104]
        mov rdi, r12
        call snapshot
        mov r13, rax
        mov qword[r12 + 4096], rax
        test rax, rax
        je clink_LBB14_2
clink_LBB14_3:
        cmp dword[r14 + 60], 0
        je clink_LBB14_4
        cmp dword[r12 + 4108], 0
        je clink_LBB14_9
clink_LBB14_18:
        cmp qword[r14 + 8], 0
        je clink_LBB14_23
        push 1
        pop r12
        jmp clink_LBB14_26
clink_LBB14_4:
        mov qword[r14 + 8], r13
        mov eax, dword[r12 + 4104]
        mov dword[r14 + 24], eax
        push 1
        pop r12
        cmp eax, 8
        jb clink_LBB14_26
        lea rsi, [clink_L_str_19]
        push 8
        pop rdx
        mov rdi, r13
        call equal_bytes
        test eax, eax
        jne clink_LBB14_7
        lea rsi, [clink_L_str_20]
        push 8
        pop rdx
        mov rdi, r13
        call equal_bytes
        test eax, eax
        je clink_LBB14_26
clink_LBB14_7:
        lea rdi, [clink_L_str_40]
        jmp clink_LBB14_24
clink_LBB14_9:
        mov qword[rbp - 56], rbx
        mov r13, qword[load_thin.inner]
        test r13, r13
        jne clink_LBB14_11
        mov edi, 262144
        call workspace
        mov r13, rax
        mov qword[load_thin.inner], rax
        test rax, rax
        je clink_LBB14_14
clink_LBB14_11:
        mov ebx, dword[r12 + 4104]
        cmp ebx, 8
        jb clink_LBB14_14
        mov rdi, qword[r12 + 4096]
        lea rsi, [clink_L_str_19]
        push 8
        pop rdx
        mov qword[rbp - 48], rdi
        call equal_bytes
        test eax, eax
        je clink_LBB14_14
        lea r9, [rbp - 96]
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        mov edx, ebx
        xor ecx, ecx
        mov r8, r13
        call parse_archive
        test eax, eax
        je clink_LBB14_14
        mov qword[rbp - 48], r15
        lea r15, [r12 + 4112]
        mov r13, qword[load_thin.inner]
        mov ebx, dword[rbp - 80]
clink_LBB14_16:
        mov r15, qword[r15]
        test r15, r15
        je clink_LBB14_17
        mov esi, dword[r15 + 60]
        mov rdi, r13
        mov edx, ebx
        call member_number
        test eax, eax
        je clink_LBB14_22
        mov eax, eax
        shl rax, 6
        mov rcx, qword[r13 + rax - 56]
        mov qword[r15 + 8], rcx
        mov ecx, dword[r13 + rax - 40]
        mov dword[r15 + 24], ecx
        mov rcx, qword[r13 + rax - 64]
        mov qword[r15 + 48], rcx
        mov eax, dword[r13 + rax - 48]
        mov dword[r15 + 56], eax
clink_LBB14_22:
        add r15, 40
        jmp clink_LBB14_16
clink_LBB14_14:
        lea rdi, [clink_L_str_41]
        mov rsi, qword[rbp - 56]
        jmp clink_LBB14_25
clink_LBB14_2:
        lea rdi, [clink_L_str_39]
        jmp clink_LBB14_24
clink_LBB14_23:
        lea rdi, [clink_L_str_42]
clink_LBB14_24:
        mov rsi, rbx
clink_LBB14_25:
        mov rdx, r14
        mov rcx, r15
        call archive_error
        xor r12d, r12d
clink_LBB14_26:
        mov eax, r12d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB14_17:
        mov dword[r12 + 4108], 1
        mov r15, qword[rbp - 48]
        mov rbx, qword[rbp - 56]
        jmp clink_LBB14_18
bsd_directory:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r15d, edx
        mov r13d, esi
        lea ebx, [r15 + r15]
        xor r14d, r14d
        sub r13d, ebx
        jb clink_LBB15_18
        mov r12d, r8d
        mov dword[rbp - 80], ecx
        mov qword[rbp - 64], rdi
        mov esi, r15d
        mov edx, r8d
        call directory_word
        sub r13d, eax
        jae clink_LBB15_2
clink_LBB15_18:
        mov eax, r14d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB15_2:
        mov ecx, eax
        xor r14d, r14d
        xor edx, edx
        div ebx
        test edx, edx
        jne clink_LBB15_18
        cmp eax, 1048576
        ja clink_LBB15_18
        mov dword[rbp - 72], eax
        mov eax, r15d
        add rax, qword[rbp - 64]
        mov dword[rbp - 44], ecx
        mov ecx, ecx
        mov qword[rbp - 104], rax
        mov qword[rbp - 56], rcx
        lea rdi, [rax + rcx]
        mov esi, r15d
        mov edx, r12d
        call directory_word
        mov edi, eax
        mov eax, r13d
        sub eax, edi
        jb clink_LBB15_18
        cmp eax, 7
        ja clink_LBB15_18
        mov eax, ebx
        mov rdx, qword[rbp - 64]
        add rdx, rax
        mov rsi, qword[rbp - 56]
        add rsi, rdx
        test edi, edi
        je clink_LBB15_8
        lea eax, [rdi - 1]
        cmp byte[rsi + rax], 0
        jne clink_LBB15_18
clink_LBB15_8:
        mov eax, edi
        mov ecx, r13d
clink_LBB15_9:
        cmp rax, rcx
        jae clink_LBB15_11
        cmp byte[rsi + rax], 0
        lea rax, [rax + 1]
        je clink_LBB15_9
        jmp clink_LBB15_18
clink_LBB15_11:
        mov qword[rbp - 96], rdi
        mov qword[rbp - 56], rsi
        mov qword[rbp - 64], rdx
        mov dword[rbp - 76], r12d
        mov edi, dword[rbp - 72]
        call start_directory
        xor ecx, ecx
        mov rax, qword[members]
        mov qword[rbp - 88], rax
clink_LBB15_12:
        mov r12d, ecx
        cmp ecx, dword[rbp - 44]
        jae clink_LBB15_17
        mov r13d, r12d
        mov rax, qword[rbp - 104]
        lea rdi, [rax + r13]
        mov esi, r15d
        mov qword[rbp - 72], r12
        mov r12d, dword[rbp - 76]
        mov edx, r12d
        call directory_word
        mov r14d, eax
        add r13, qword[rbp - 64]
        mov rdi, r13
        mov esi, r15d
        mov edx, r12d
        mov r12, qword[rbp - 72]
        call directory_word
        mov rdi, qword[rbp - 88]
        mov esi, eax
        mov edx, dword[rbp - 80]
        call member_number
        mov r13d, eax
        mov rax, qword[rbp - 96]
        mov esi, eax
        sub esi, r14d
        jbe clink_LBB15_17
        test r14d, r14d
        je clink_LBB15_16
        lea eax, [r14 - 1]
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + rax], 0
        jne clink_LBB15_17
clink_LBB15_16:
        mov r14d, r14d
        add r14, qword[rbp - 56]
        mov eax, 4096
        cmp esi, eax
        cmovae esi, eax
        mov rdi, r14
        call bounded
        mov rdi, r14
        mov esi, eax
        mov edx, r13d
        call provide
        lea ecx, [r12 + rbx]
        test eax, eax
        jne clink_LBB15_12
clink_LBB15_17:
        xor r14d, r14d
        cmp r12d, dword[rbp - 44]
        setae r14b
        jmp clink_LBB15_18
archive_error:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rcx
        mov r14, rdx
        mov r15, rsi
        mov r12, rdi
        lea rdi, [clink_L_str_43]
        call print
        mov rdi, r12
        call print
        lea rdi, [clink_L_str_44]
        call print
        mov rdi, r15
        call print
        test r14, r14
        je clink_LBB16_6
        lea rdi, [clink_L_str_45]
        call print
        mov rdi, qword[r14]
        mov esi, dword[r14 + 16]
        call print_name
        cmp qword[r14 + 48], 0
        je clink_LBB16_3
        lea rdi, [clink_L_str_45]
        call print
        mov rdi, qword[r14 + 48]
        mov esi, dword[r14 + 56]
        call print_name
        lea rdi, [clink_L_str_46]
        call print
        jmp clink_LBB16_5
clink_LBB16_3:
        cmp dword[r14 + 60], 0
        je clink_LBB16_5
        lea rdi, [clink_L_str_47]
        call print
        mov edi, dword[r14 + 60]
        call print_num
clink_LBB16_5:
        lea rdi, [clink_L_str_46]
        call print
clink_LBB16_6:
        test rbx, rbx
        je clink_LBB16_8
        lea rdi, [clink_L_str_48]
        call print
        mov rdi, qword[rbx]
        mov esi, dword[rbx + 8]
        call print_name
clink_LBB16_8:
        lea rdi, [clink_L_str_12]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp print
lookup:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], ecx
        mov r14, rdi
        lea r15, [rbp - 48]
        mov dword[r15], edx
        mov rdi, rsi
        mov rsi, r15
        call external_name
        mov r12, rax
        mov r13d, dword[r15]
        mov rdi, rax
        mov esi, r13d
        call name_hash
        mov r15d, eax
clink_LBB17_1:
        mov rax, qword[r14 + 8]
        mov ecx, dword[r14 + 16]
        and ecx, r15d
        mov edx, dword[rax + 4*rcx]
        test edx, edx
        jne clink_LBB17_6
        cmp dword[rbp - 44], 0
        je clink_LBB17_3
        mov edx, dword[r14 + 20]
        cmp rdx, 1048576
        je clink_LBB17_3
        lea esi, [rdx + 1]
        mov dword[r14 + 20], esi
        mov dword[rax + 4*rcx], esi
        mov rsi, qword[r14]
        shl rdx, 4
        mov qword[rsi + rdx], r12
        mov dword[rsi + rdx + 8], r13d
        and dword[rsi + rdx + 12], 0
        mov edx, dword[rax + 4*rcx]
clink_LBB17_6:
        mov rbx, qword[r14]
        mov eax, edx
        shl rax, 4
        cmp dword[rbx + rax - 8], r13d
        jne clink_LBB17_8
        add rbx, rax
        mov rdi, qword[rbx - 16]
        mov rsi, r12
        mov edx, r13d
        call equal_bytes
        test eax, eax
        jne clink_LBB17_9
clink_LBB17_8:
        inc r15d
        jmp clink_LBB17_1
clink_LBB17_3:
        xor eax, eax
        jmp clink_LBB17_10
clink_LBB17_9:
        add rbx, -16
        mov rax, rbx
clink_LBB17_10:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
table_mask:
        push rbp
        mov rbp, rsp
        add edi, edi
        push 4
        pop rcx
clink_LBB18_1:
        mov eax, ecx
        lea ecx, [rax + rax]
        cmp eax, edi
        jb clink_LBB18_1
        dec eax
        pop rbp
        ret
input_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdx
        mov r14, rsi
        cmp dword[rsi], 0
        je clink_LBB19_2
        push 8
        pop rsi
        mov rdi, r14
        call bounded
        mov dword[rbx], eax
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
clink_LBB19_2:
        mov esi, dword[r14 + 4]
        mov rdx, rbx
        pop rbx
        pop r14
        pop rbp
        jmp long_name
long_name:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp esi, 4
        jb clink_LBB20_1
        mov eax, dword[rdi + 36]
        sub eax, esi
        jbe clink_LBB20_1
        mov r14, rdx
        mov ebx, esi
        add rbx, qword[rdi + 8]
        mov r15d, 4096
        cmp eax, r15d
        cmovb r15d, eax
        mov rdi, rbx
        mov esi, r15d
        call bounded
        xor ecx, ecx
        cmp eax, r15d
        cmovae rbx, rcx
        mov dword[r14], eax
        test eax, eax
        cmove rbx, rcx
        jmp clink_LBB20_4
clink_LBB20_1:
        xor ebx, ebx
clink_LBB20_4:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
bounded:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
clink_LBB21_1:
        cmp rcx, rax
        je clink_LBB21_4
        cmp byte[rdi + rax], 0
        je clink_LBB21_5
        inc rax
        jmp clink_LBB21_1
clink_LBB21_4:
        mov eax, ecx
clink_LBB21_5:
        pop rbp
        ret
decimal:
        push rbp
        mov rbp, rsp
        xor r8d, r8d
        xor ecx, ecx
clink_LBB22_1:
        cmp esi, r8d
        je clink_LBB22_2
        mov eax, r8d
        movzx eax, byte[rdi + rax]
        lea r9d, [rax - 48]
        cmp r9b, 9
        ja clink_LBB22_3
        cmp ecx, 6710886
        ja clink_LBB22_10
        imul ecx, ecx, 10
        inc r8d
        add ecx, eax
        add ecx, -48
        jmp clink_LBB22_1
clink_LBB22_2:
        mov r8d, esi
clink_LBB22_3:
        xor eax, eax
        test r8d, r8d
        je clink_LBB22_13
        cmp ecx, 67108864
        ja clink_LBB22_13
        mov r8d, r8d
        mov esi, esi
clink_LBB22_6:
        cmp r8, rsi
        jae clink_LBB22_12
        cmp byte[rdi + r8], 32
        lea r8, [r8 + 1]
        je clink_LBB22_6
        jmp clink_LBB22_13
clink_LBB22_10:
        xor eax, eax
        jmp clink_LBB22_13
clink_LBB22_12:
        mov dword[rdx], ecx
        push 1
        pop rax
clink_LBB22_13:
        pop rbp
        ret
member_name:
        push rbp
        mov rbp, rsp
        lea ecx, [rsi - 256]
        xor eax, eax
        cmp ecx, -255
        jb clink_LBB23_19
        mov ecx, esi
        cmp byte[rdi + rcx - 1], 47
        jne clink_LBB23_2
clink_LBB23_19:
        pop rbp
        ret
clink_LBB23_2:
        xor r8d, r8d
        test edx, edx
        je clink_LBB23_4
        cmp byte[rdi], 47
        sete r8b
clink_LBB23_4:
        cmp r8d, esi
        jae clink_LBB23_18
        mov r10d, r8d
        mov r9, r10
clink_LBB23_6:
        cmp rcx, r9
        je clink_LBB23_14
        mov r11b, byte[rdi + r9]
        cmp r11b, 47
        je clink_LBB23_13
        xor eax, eax
        cmp r11b, 32
        jb clink_LBB23_19
        cmp r11b, 58
        je clink_LBB23_19
        movzx r11d, r11b
        cmp r11d, 92
        je clink_LBB23_19
        cmp r11d, 127
        je clink_LBB23_19
        inc r9
        jmp clink_LBB23_6
clink_LBB23_14:
        xor eax, eax
        mov r9d, ecx
        jmp clink_LBB23_15
clink_LBB23_13:
        cmp r9, rcx
        setb al
clink_LBB23_15:
        cmp r9d, r8d
        je clink_LBB23_18
        lea r11d, [r9 - 1]
        movzx r11d, byte[rdi + r11]
        cmp r11d, 46
        je clink_LBB23_20
        cmp r11d, 32
        jne clink_LBB23_25
        jmp clink_LBB23_18
clink_LBB23_20:
        test al, al
        je clink_LBB23_18
        lea eax, [r8 + 1]
        cmp r9d, eax
        je clink_LBB23_25
        test edx, edx
        je clink_LBB23_18
        lea eax, [r8 + 2]
        cmp r9d, eax
        jne clink_LBB23_18
        cmp byte[rdi + r10], 46
        jne clink_LBB23_18
clink_LBB23_25:
        inc r9d
        mov r8d, r9d
        jmp clink_LBB23_4
clink_LBB23_18:
        xor eax, eax
        cmp r8d, esi
        setae al
        jmp clink_LBB23_19
name_hash:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov ecx, -2128831035
        xor edx, edx
clink_LBB24_1:
        cmp eax, edx
        je clink_LBB24_3
        movzx esi, byte[rdi + rdx]
        xor ecx, esi
        imul ecx, ecx, 16777619
        inc rdx
        jmp clink_LBB24_1
clink_LBB24_3:
        mov eax, ecx
        shr eax, 16
        xor eax, ecx
        pop rbp
        ret
member_number:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        mov eax, edx
clink_LBB25_1:
        cmp ecx, eax
        jae clink_LBB25_5
        lea r8d, [rcx + rax]
        shr r8d, 1
        mov r9, r8
        shl r9, 6
        cmp dword[rdi + r9 + 20], esi
        jb clink_LBB25_3
        mov eax, r8d
        jmp clink_LBB25_1
clink_LBB25_3:
        inc r8d
        mov ecx, r8d
        jmp clink_LBB25_1
clink_LBB25_5:
        xor eax, eax
        cmp ecx, edx
        jae clink_LBB25_7
        mov edx, ecx
        shl rdx, 6
        inc ecx
        xor eax, eax
        cmp dword[rdi + rdx + 20], esi
        cmove eax, ecx
clink_LBB25_7:
        pop rbp
        ret
start_directory:
        push rbp
        mov rbp, rsp
        call table_mask
        mov dword[library+16], eax
        and dword[library+20], 0
        xor ecx, ecx
        mov rdx, qword[library+8]
clink_LBB26_1:
        cmp ecx, eax
        ja clink_LBB26_2
        mov eax, ecx
        and dword[rdx + 4*rax], 0
        inc ecx
        mov eax, dword[library+16]
        jmp clink_LBB26_1
clink_LBB26_2:
        pop rbp
        ret
module_header:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r15d, r15d
        cmp edx, 20
        jb clink_LBB27_32
        mov r14d, edx
        mov rbx, rsi
        movzx eax, word[rsi]
        lea rcx, [rsi + 6]
        test ax, ax
        cmovne rcx, rsi
        movzx ecx, word[rcx]
        push 56
        pop r12
        push 20
        pop r13
        cmovne r12d, r13d
        cmp ecx, 34404
        je clink_LBB27_3
        cmp ecx, 332
        jne clink_LBB27_32
clink_LBB27_3:
        mov edx, dword[machine]
        test edx, edx
        je clink_LBB27_5
        cmp edx, ecx
        jne clink_LBB27_32
clink_LBB27_5:
        test ax, ax
        je clink_LBB27_6
        cmp word[rbx + 16], 0
        jne clink_LBB27_32
        movzx eax, word[rbx + 18]
        test ax, 8194
        jne clink_LBB27_32
        movzx ecx, word[rbx + 2]
        cmp ecx, 65279
        ja clink_LBB27_32
        push 18
        pop r13
        push 12
        pop rax
        push 8
        pop rdx
clink_LBB27_19:
        mov r9d, dword[rbx + rax]
        mov esi, dword[rbx + rdx]
        mov dword[rdi + 40], r13d
        test ecx, ecx
        je clink_LBB27_32
        mov eax, r14d
        sub eax, r12d
        push 40
        pop r8
        xor edx, edx
        div r8d
        cmp ecx, eax
        jbe clink_LBB27_22
clink_LBB27_21:
        xor r15d, r15d
        jmp clink_LBB27_32
clink_LBB27_6:
        cmp r14d, 56
        jb clink_LBB27_32
        cmp word[rbx + 2], -1
        jne clink_LBB27_32
        cmp word[rbx + 4], 2
        jne clink_LBB27_32
        mov qword[rbp - 48], rdi
        lea rdi, [rbx + 12]
        lea rsi, [big_uuid]
        push 16
        pop rdx
        call equal_bytes
        test eax, eax
        je clink_LBB27_32
        cmp dword[rbx + 28], 0
        jne clink_LBB27_32
        cmp dword[rbx + 32], 0
        jne clink_LBB27_32
        cmp dword[rbx + 36], 0
        jne clink_LBB27_32
        cmp dword[rbx + 40], 0
        jne clink_LBB27_32
        mov ecx, dword[rbx + 44]
        push 52
        pop rax
        push 48
        pop rdx
        mov rdi, qword[rbp - 48]
        jmp clink_LBB27_19
clink_LBB27_22:
        test rsi, rsi
        je clink_LBB27_26
        imul eax, ecx, 40
        add eax, r12d
        cmp esi, eax
        jb clink_LBB27_21
        lea eax, [r14 - 4]
        cmp eax, esi
        jb clink_LBB27_21
        sub eax, esi
        xor r15d, r15d
        xor edx, edx
        div r13d
        cmp r9d, eax
        jbe clink_LBB27_27
        jmp clink_LBB27_32
clink_LBB27_26:
        test r9d, r9d
        jne clink_LBB27_21
clink_LBB27_27:
        lea rax, [rbx + rsi]
        imul r13d, r9d
        add r13, rax
        mov qword[rdi], rax
        mov dword[rdi + 24], r9d
        mov qword[rdi + 8], r13
        test rsi, rsi
        je clink_LBB27_28
        mov eax, dword[r13]
        mov dword[rdi + 36], eax
        cmp rax, 4
        jb clink_LBB27_21
        mov edx, r14d
        add rdx, rbx
        sub rdx, r13
        mov r15d, 0
        cmp rdx, rax
        jge clink_LBB27_31
        jmp clink_LBB27_32
clink_LBB27_28:
        and dword[rdi + 36], 0
clink_LBB27_31:
        mov r15d, ecx
clink_LBB27_32:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
provide:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, edx
        mov edx, esi
        lea eax, [rdx - 1]
        xor ebx, ebx
        cmp eax, 4094
        ja clink_LBB28_7
        mov rsi, rdi
        test rdi, rdi
        je clink_LBB28_7
        test r14d, r14d
        je clink_LBB28_7
        lea rdi, [library]
        push 1
        pop r15
        mov ecx, r15d
        call lookup
        test rax, rax
        je clink_LBB28_7
        cmp dword[rax + 12], 0
        jne clink_LBB28_6
        mov dword[rax + 12], r14d
clink_LBB28_6:
        mov ebx, r15d
clink_LBB28_7:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
directory_word:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        test edx, edx
        je clink_LBB29_4
        cmp r14d, 8
        jne clink_LBB29_7
        cmp dword[rbx + 4], 0
        jne clink_LBB29_3
clink_LBB29_7:
        mov eax, dword[rbx]
        jmp clink_LBB29_8
clink_LBB29_4:
        cmp r14d, 8
        jne clink_LBB29_6
        mov rdi, rbx
        call be32
        test eax, eax
        je clink_LBB29_6
clink_LBB29_3:
        push -1
        pop rax
clink_LBB29_8:
        pop rbx
        pop r14
        pop rbp
        ret
clink_LBB29_6:
        mov eax, r14d
        lea rdi, [rbx + rax]
        add rdi, -4
        pop rbx
        pop r14
        pop rbp
        jmp be32
be32:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
print_name:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
clink_LBB31_1:
        test ebx, ebx
        je clink_LBB31_4
        mov r15d, ebx
        mov rdi, r14
        mov rsi, r15
        call console_out
        test rax, rax
        jle clink_LBB31_4
        add r14, rax
        sub ebx, eax
        cmp rax, r15
        jle clink_LBB31_1
clink_LBB31_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
print_num:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov ecx, edi
        lea rdi, [rbp]
        xor r8d, r8d
        push 10
        pop rsi
clink_LBB32_1:
        mov eax, ecx
        xor edx, edx
        div esi
        or dl, 48
        mov byte[rbp + r8 - 1], dl
        dec r8
        cmp ecx, 9
        mov ecx, eax
        ja clink_LBB32_1
        mov esi, r8d
        neg esi
        add rdi, r8
        call print_name
        add rsp, 16
        pop rbp
        ret
external_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        cmp dword[rsi], 8
        jne clink_LBB33_3
        mov r14, rsi
        lea rsi, [clink_L_str_49]
        push 8
        pop rdx
        mov rdi, rbx
        call equal_bytes
        test eax, eax
        je clink_LBB33_3
        mov dword[r14], 7
        inc rbx
clink_LBB33_3:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
claim:
        push 1
        pop rax
        test edx, edx
        je clink_LBB34_3
        sub edi, esi
        jb clink_LBB34_2
        cmp edi, edx
        jb clink_LBB34_2
        push rbp
        mov rbp, rsp
        push rbx
        mov r9, qword[regions]
        push 8
        pop r10
        push -1
        pop r11
clink_LBB34_6:
        test edx, edx
        je clink_LBB34_9
        mov r8d, esi
        and r8d, 7
        mov edi, r10d
        sub edi, r8d
        cmp edi, edx
        cmovae edi, edx
        mov ebx, r11d
        mov ecx, edi
        shl ebx, cl
        not ebx
        mov ecx, r8d
        shl ebx, cl
        mov ecx, esi
        shr ecx, 3
        movzx r8d, byte[r9 + rcx]
        test ebx, r8d
        jne clink_LBB34_8
        or bl, r8b
        mov byte[r9 + rcx], bl
        add esi, edi
        sub edx, edi
        jmp clink_LBB34_6
clink_LBB34_2:
        xor eax, eax
clink_LBB34_3:
        ret
clink_LBB34_8:
        xor eax, eax
clink_LBB34_9:
        pop rbx
        pop rbp
        ret
add_string:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        lea ecx, [rbx + 1]
        mov r14d, dword[out_used]
        mov edx, 67108864
        sub edx, r14d
        xor eax, eax
        cmp edx, ecx
        jb clink_LBB35_3
        add ecx, r14d
        mov dword[out_used], ecx
        test r14, r14
        je clink_LBB35_3
        mov rsi, rdi
        mov r15, qword[result]
        mov rdi, r14
        add rdi, r15
        mov edx, ebx
        call copy_bytes
        add ebx, r14d
        mov byte[r15 + rbx], 0
        mov eax, dword[str_start]
        sub r14d, eax
        mov eax, r14d
clink_LBB35_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sym_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        cmp dword[rdi], 0
        je clink_LBB36_2
        push 8
        pop rsi
        mov rdi, r14
        call bounded
        jmp clink_LBB36_3
clink_LBB36_2:
        mov eax, dword[str_start]
        add rax, qword[result]
        mov r14d, dword[r14 + 4]
        add r14, rax
        mov rdi, r14
        call length
clink_LBB36_3:
        mov dword[rbx], eax
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
set_section:
        push rbp
        mov rbp, rsp
        cmp byte[out_stride], 1
        jne clink_LBB37_2
        mov eax, esi
        shr eax, 16
        mov byte[rdi + 14], al
        mov eax, esi
        shr eax, 24
        mov byte[rdi + 15], al
clink_LBB37_2:
        mov word[rdi + 12], si
        pop rbp
        ret
clink_L_str:
        db 45,45,0
clink_L_str_1:
        db 45,45,110,111,45,117,110,100,101,102,105,110,101,100,0
clink_L_str_2:
        db 45,104,0
clink_L_str_3:
        db 45,104,101,108,112,0
clink_L_str_4:
        db 45,45,104,101,108,112,0
clink_L_str_5:
        db 45,118,0
clink_L_str_6:
        db 45,118,101,114,98,111,115,101,0
clink_L_str_7:
        db 45,45,118,101,114,98,111,115,101,0
clink_L_str_8:
        db 45,111,0
clink_L_str_9:
        db 97,46,111,117,116,46,111,98,106,0
clink_L_str_10:
        db 99,108,105,110,107,58,32,111,117,116,32,111,102,32,109,101,109,111,114,121,10,0
clink_L_str_11:
        db 99,108,105,110,107,58,32,105,110,118,97,108,105,100,32,105,110,112,117,116,32,111,114,32,111,117,116,112,117,116,32,99,111,110,102,108,105,99,116,58,32,0
clink_L_str_12:
        db 10,0
clink_L_str_13:
        db 99,108,105,110,107,58,32,99,97,110,110,111,116,32,109,101,114,103,101,32,111,98,106,101,99,116,115,10,0
clink_L_str_14:
        db 99,108,105,110,107,58,32,119,114,105,116,101,32,102,97,105,108,101,100,10,0
clink_L_str_15:
        db 87,114,111,116,101,32,0
clink_L_str_16:
        db 85,115,97,103,101,58,32,99,108,105,110,107,32,91,45,111,32,111,117,116,112,117,116,46,111,98,106,93,32,91,45,118,124,45,45,118,101,114,98,111,115,101,93,32,91,45,45,110,111,45,117,110,100,101,102,105,110,101,100,93,32,102,105,108,101,46,111,98,106,32,46,46,46,10,76,105,110,107,32,105,51,56,54,32,111,114,32,65,77,68,54,52,32,67,79,70,70,32,97,110,100,32,66,105,103,79,98,106,32,105,110,112,117,116,115,32,102,111,114,32,111,110,101,32,109,97,99,104,105,110,101,46,10,83,101,97,114,99,104,32,71,78,85,44,32,66,83,68,32,97,110,100,32,87,105,110,100,111,119,115,32,97,114,99,104,105,118,101,115,32,105,110,32,99,111,109,109,97,110,100,32,111,114,100,101,114,46,10,71,78,85,32,116,104,105,110,32,97,114,99,104,105,118,101,115,32,99,97,110,32,114,101,102,101,114,32,116,111,32,101,120,116,101,114,110,97,108,32,65,77,68,54,52,32,111,98,106,101,99,116,115,46,10,45,76,32,100,105,114,32,32,45,108,110,97,109,101,32,40,108,105,98,110,97,109,101,46,97,41,32,32,45,108,58,102,105,108,101,110,97,109,101,32,40,101,120,97,99,116,32,108,105,98,114,97,114,121,32,110,97,109,101,41,10,45,45,110,111,45,117,110,100,101,102,105,110,101,100,32,100,105,97,103,110,111,115,101,115,32,117,110,114,101,115,111,108,118,101,100,32,114,101,108,111,99,97,116,105,111,110,115,32,98,101,102,111,114,101,32,119,114,105,116,105,110,103,46,10,68,101,102,97,117,108,116,32,111,117,116,112,117,116,58,32,97,46,111,117,116,46,111,98,106,10,0
clink_L_str_17:
        db 1 dup 0
clink_L_str_18:
        db 108,105,98,0
clink_L_str_19:
        db 33,60,97,114,99,104,62,10,0
clink_L_str_20:
        db 33,60,116,104,105,110,62,10,0
clink_L_str_21:
        db 82,101,97,100,32,0
clink_L_str_22:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,105,110,100,101,120,0
clink_L_str_23:
        db 115,116,97,108,101,32,97,114,99,104,105,118,101,32,105,110,100,101,120,0
clink_L_str_24:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,0
clink_L_str_25:
        db 69,120,116,114,97,99,116,32,0
clink_L_str_26:
        db 47,83,89,77,54,52,47,0
clink_L_str_27:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,110,97,109,101,32,116,97,98,108,101,0
clink_L_str_28:
        db 105,110,118,97,108,105,100,32,116,104,105,110,32,104,101,97,100,101,114,0
clink_L_str_29:
        db 35,49,47,0
clink_L_str_30:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,32,111,102,102,115,101,116,0
clink_L_str_31:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,110,97,109,101,32,111,102,102,115,101,116,0
clink_L_str_32:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,32,110,97,109,101,0
clink_L_str_33:
        db 32,83,79,82,84,69,68,0
clink_L_str_34:
        db 95,95,46,83,89,77,68,69,70,0
clink_L_str_35:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
clink_L_str_36:
        db 116,104,105,110,32,109,101,109,98,101,114,32,112,97,116,104,32,116,111,111,32,108,111,110,103,0
clink_L_str_37:
        db 105,110,118,97,108,105,100,32,116,104,105,110,32,114,101,102,101,114,101,110,99,101,0
clink_L_str_38:
        db 119,111,117,108,100,32,111,118,101,114,119,114,105,116,101,32,116,104,105,110,32,109,101,109,98,101,114,0
clink_L_str_39:
        db 99,97,110,110,111,116,32,114,101,97,100,32,116,104,105,110,32,109,101,109,98,101,114,0
clink_L_str_40:
        db 101,120,112,101,99,116,101,100,32,116,104,105,110,32,111,98,106,101,99,116,0
clink_L_str_41:
        db 105,110,118,97,108,105,100,32,116,104,105,110,32,99,111,110,116,97,105,110,101,114,0
clink_L_str_42:
        db 105,110,118,97,108,105,100,32,116,104,105,110,32,109,101,109,98,101,114,32,111,102,102,115,101,116,0
        align 16
big_uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
clink_L_str_43:
        db 99,108,105,110,107,58,32,0
clink_L_str_44:
        db 58,32,0
clink_L_str_45:
        db 40,0
clink_L_str_46:
        db 41,0
clink_L_str_47:
        db 58,0
clink_L_str_48:
        db 32,102,111,114,32,0
clink_L_str_49:
        db 95,69,88,80,79,82,84,83,0
clink_L_str_50:
        db 85,110,100,101,102,105,110,101,100,32,115,121,109,98,111,108,115,32,102,111,117,110,100,44,32,97,98,111,114,116,105,110,103,10,85,110,100,101,102,105,110,101,100,58,10,0
clink_L_str_51:
        db 32,114,101,102,101,114,101,110,99,101,100,32,98,121,32,0
clink_L_str_52:
        db 105,51,56,54,32,0
clink_L_str_53:
        db 65,77,68,54,52,32,0
clink_L_str_54:
        db 66,105,103,79,98,106,58,32,0
clink_L_str_55:
        db 67,79,70,70,58,32,0
clink_L_str_56:
        db 32,115,101,99,116,105,111,110,115,44,32,0
clink_L_str_57:
        db 32,115,121,109,98,111,108,32,114,101,99,111,114,100,115,44,32,0
clink_L_str_58:
        db 32,98,121,116,101,115,10,0
clink_L_str_59:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
clink_L_str_60:
        db 99,108,105,110,107,58,32,100,117,112,108,105,99,97,116,101,32,101,120,116,101,114,110,97,108,32,100,101,102,105,110,105,116,105,111,110,58,32,0
clink_L_str_61:
        db 32,105,110,32,0
virtual at tool_bss
        align 16
tool_main.library_arg:
        rb 2048
        align 16
paths:
        rb 16384
        align 4
strict:
        rb 1
        align 16
dirs:
        rb 16384
        align 4
ndirs:
        rb 4
        align 4
verbose:
        rb 1
        align 8
inputs:
        rb 8
        align 8
result:
        rb 8
        align 8
regions:
        rb 8
        align 8
parts:
        rb 8
        align 4
module_count:
        rb 4
        align 16
arguments:
        rb 4096
        align 16
find_library.path:
        rb 4096
        align 16
same_path.src:
        rb 4096
        align 16
same_path.dst:
        rb 4096
        align 16
normalize.cwd:
        rb 4096
        align 16
mods:
        rb 12288
        align 4
in_used:
        rb 4
        align 8
members:
        rb 8
        align 4
machine:
        rb 4
        align 16
symbols:
        rb 24
        align 8
library:
        rb 24
        align 8
labels:
        rb 8
        align 4
tracked:
        rb 4
        align 4
nparts:
        rb 4
        align 16
bind_thin.base:
        rb 4096
        align 16
bind_thin.dest:
        rb 4096
        align 16
bind_thin.ref:
        rb 4096
        align 16
bind_thin.key:
        rb 4096
        align 8
thin_files:
        rb 8
        align 16
thin_slots:
        rb 32768
        align 8
load_thin.inner:
        rb 8
        align 4
nmap:
        rb 4
        align 4
out_stride:
        rb 1
        align 4
symbol_mask:
        rb 4
        align 4
part_mask:
        rb 4
        align 8
mapping:
        rb 8
        align 8
weak_state:
        rb 8
        align 8
groups:
        rb 8
        align 8
buckets:
        rb 8
        align 8
comdats:
        rb 8
        align 8
by_name:
        rb 8
        align 4
nsecs:
        rb 4
        align 4
out_used:
        rb 4
        align 8
addrsig:
        rb 8
        align 8
symtab:
        rb 8
        align 4
str_start:
        rb 4
        align 4
nsym:
        rb 4
        align 16
add_symbols.local:
        rb 4096
end virtual
