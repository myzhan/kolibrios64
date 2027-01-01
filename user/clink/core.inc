; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 296
        xor r12d, r12d
        mov r11d, 0
        test rdi, rdi
        je clink_LBB0_24
        push 1
        pop rbx
        xor r11d, r11d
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
        mov r14, r11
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
        jb clink_LBB0_106
        cmp r9, 4094
        jg clink_LBB0_106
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
        jne clink_LBB0_106
        cmp r9, rdx
        je clink_LBB0_106
        mov byte[r9 + rax], 0
        inc r9
        mov r11, r14
        mov qword[rcx + 8*r14], rsi
        inc r11
        mov rdx, r9
        jmp clink_LBB0_2
clink_LBB0_23:
        test r11d, r11d
        js clink_LBB0_106
clink_LBB0_24:
        mov eax, dword[ndirs]
        mov qword[rbp - 56], rax
        lea rdx, [paths]
        push 1
        pop rbx
        xor eax, eax
        mov qword[rbp - 48], rax
        xor r14d, r14d
        xor eax, eax
        mov qword[rbp - 96], r11
clink_LBB0_25:
        mov r15d, r12d
        cmp r14d, r11d
        jge clink_LBB0_58
        movsxd rcx, r14d
        mov r13, qword[rdx + 8*rcx]
        test eax, eax
        je clink_LBB0_28
        inc r12d
        mov qword[rdx + 8*r15], r13
        mov eax, ebx
        jmp clink_LBB0_46
clink_LBB0_28:
        mov rdi, r13
        lea rsi, [clink_L_str]
        call same
        test eax, eax
        je clink_LBB0_30
        mov eax, ebx
        jmp clink_LBB0_44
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
        mov r11, qword[rbp - 96]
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
clink_LBB0_44:
        lea rdx, [paths]
clink_LBB0_45:
        mov r11, qword[rbp - 96]
clink_LBB0_46:
        inc r14d
        jmp clink_LBB0_25
clink_LBB0_47:
        inc r14d
        mov r11, qword[rbp - 96]
        cmp r14d, r11d
        je clink_LBB0_106
        movsxd rcx, r14d
        mov r13, qword[rdx + 8*rcx]
clink_LBB0_49:
        cmp al, 76
        jne clink_LBB0_51
        mov rcx, qword[rbp - 56]
        mov eax, ecx
        inc ecx
        mov dword[ndirs], ecx
        lea rsi, [dirs]
        mov qword[rsi + 8*rax], r13
        xor eax, eax
        mov qword[rbp - 56], rcx
        jmp clink_LBB0_46
clink_LBB0_51:
        lea rax, [tool_main.library_arg]
        mov byte[r15 + rax], 1
        inc r12d
        mov qword[rdx + 8*r15], r13
clink_LBB0_56:
        xor eax, eax
        jmp clink_LBB0_46
clink_LBB0_52:
        mov rdi, r13
        lea rsi, [clink_L_str_8]
        call same
        test eax, eax
        je clink_LBB0_57
        inc r14d
        mov r11, qword[rbp - 96]
        cmp r14d, r11d
        lea rdx, [paths]
        je clink_LBB0_106
        cmp qword[rbp - 48], 0
        jne clink_LBB0_106
        movsxd rax, r14d
        mov rax, qword[rdx + 8*rax]
        mov qword[rbp - 48], rax
        jmp clink_LBB0_56
clink_LBB0_57:
        inc r12d
        lea rdx, [paths]
        mov qword[rdx + 8*r15], r13
        xor eax, eax
        jmp clink_LBB0_45
clink_LBB0_58:
        test r12d, r12d
        je clink_LBB0_61
        mov r14, rbx
        mov rax, qword[rbp - 48]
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
        mov edi, 27262976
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
        mov rbx, r14
        jmp clink_LBB0_106
clink_LBB0_61:
        call usage
clink_LBB0_62:
        xor ebx, ebx
        jmp clink_LBB0_106
clink_LBB0_63:
        xor edx, edx
        lea rax, [paths]
        mov qword[rbp - 248], rbx
clink_LBB0_64:
        cmp rdx, r15
        je clink_LBB0_107
        lea rcx, [tool_main.library_arg]
        cmp byte[rdx + rcx], 0
        mov qword[rbp - 112], rdx
        mov r13, qword[rax + 8*rdx]
        je clink_LBB0_72
        mov al, byte[r13]
        xor edi, edi
        mov byte[rbp - 48], al
        cmp al, 58
        sete dil
        add rdi, r13
        mov qword[rbp - 96], rdi
        call length
        mov qword[rbp - 64], rax
        test eax, eax
        je clink_LBB0_104
        mov eax, dword[rbp - 64]
        xor ecx, ecx
clink_LBB0_68:
        cmp rax, rcx
        je clink_LBB0_82
        mov rdx, qword[rbp - 96]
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
        test r13, r13
        je clink_LBB0_104
clink_LBB0_73:
        mov rdi, qword[rbp - 248]
        lea rsi, [same_path.src]
        call normalize
        test eax, eax
        je clink_LBB0_104
        mov rdi, r13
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
        mov rcx, qword[rbp - 112]
        mov bl, byte[rcx + rax]
        mov rdi, r13
        lea rsi, [rbp - 304]
        call snapshot
        test rax, rax
        je clink_LBB0_104
        mov r12d, dword[rbp - 304]
        cmp r12d, 8
        jb clink_LBB0_104
        mov r14, rax
        mov rdi, rax
        lea rsi, [clink_L_str_19]
        push 8
        pop rdx
        call equal_bytes
        xor ecx, ecx
        test eax, eax
        jne clink_LBB0_80
        mov rdi, r14
        lea rsi, [clink_L_str_20]
        push 8
        pop rdx
        call equal_bytes
        push 1
        pop rcx
        test eax, eax
        je clink_LBB0_98
clink_LBB0_80:
        mov rdi, r13
        mov rsi, r14
        mov edx, r12d
        mov r8, qword[rbp - 248]
        call read_archive
        test eax, eax
        je clink_LBB0_104
clink_LBB0_81:
        mov rdx, qword[rbp - 112]
        inc rdx
        lea rax, [paths]
        jmp clink_LBB0_64
clink_LBB0_82:
        xor eax, eax
        cmp byte[rbp - 48], 58
        setne al
        lea eax, [rax + 4*rax]
        mov rcx, qword[rbp - 64]
        add eax, ecx
        add eax, 2
        mov qword[rbp - 56], rax
        xor ebx, ebx
        mov r14d, dword[ndirs]
clink_LBB0_83:
        cmp ebx, r14d
        ja clink_LBB0_104
        lea r13, [clink_L_str_17]
        je clink_LBB0_86
        mov eax, ebx
        lea rcx, [dirs]
        mov r13, qword[rcx + 8*rax]
clink_LBB0_86:
        mov rdi, r13
        call length
        mov r12d, eax
        mov rax, qword[rbp - 56]
        add eax, r12d
        cmp eax, 4096
        ja clink_LBB0_97
        lea r14, [find_library.path]
        mov rdi, r14
        mov rsi, r13
        mov edx, r12d
        call copy_bytes
        test r12d, r12d
        je clink_LBB0_90
        lea eax, [r12 - 1]
        cmp byte[r13 + rax], 47
        je clink_LBB0_91
        mov eax, r12d
        inc r12d
        mov byte[rax + r14], 47
        jmp clink_LBB0_91
clink_LBB0_90:
        xor r12d, r12d
clink_LBB0_91:
        cmp byte[rbp - 48], 58
        je clink_LBB0_93
        mov edi, r12d
        add rdi, r14
        lea rsi, [clink_L_str_18]
        push 3
        pop rdx
        call copy_bytes
        add r12d, 3
clink_LBB0_93:
        mov edi, r12d
        add rdi, r14
        mov rsi, qword[rbp - 96]
        mov r13, qword[rbp - 64]
        mov edx, r13d
        call copy_bytes
        add r12d, r13d
        cmp byte[rbp - 48], 58
        je clink_LBB0_95
        lea eax, [r12 + 1]
        mov ecx, r12d
        mov byte[rcx + r14], 46
        add r12d, 2
        mov byte[rax + r14], 97
clink_LBB0_95:
        mov eax, r12d
        mov byte[rax + r14], 0
        push 34
        pop rdi
        mov rsi, r14
        lea rdx, [rbp - 304]
        push 40
        pop rcx
        call clink_mutate
        mov r14d, dword[ndirs]
        test rax, rax
        jne clink_LBB0_97
        test byte[rbp - 304], 16
        je clink_LBB0_103
clink_LBB0_97:
        inc ebx
        jmp clink_LBB0_83
clink_LBB0_98:
        test bl, bl
        jne clink_LBB0_104
        mov eax, dword[module_count]
        cmp eax, 256
        je clink_LBB0_104
        imul rdi, rax, 48
        lea rax, [mods]
        add rdi, rax
        mov rsi, r13
        mov rdx, r14
        mov ecx, r12d
        call read_module
        test eax, eax
        je clink_LBB0_104
        inc dword[module_count]
        cmp byte[verbose], 1
        jne clink_LBB0_81
        lea rdi, [clink_L_str_21]
        call print
        mov rdi, r13
        call print
        lea rdi, [clink_L_str_12]
        call print
        jmp clink_LBB0_81
clink_LBB0_103:
        lea r13, [find_library.path]
        jmp clink_LBB0_73
clink_LBB0_104:
        lea rdi, [clink_L_str_11]
        call print
        lea rax, [paths]
        mov rcx, qword[rbp - 112]
        mov rdi, qword[rax + 8*rcx]
        call print
        lea rdi, [clink_L_str_12]
clink_LBB0_105:
        call print
        push 1
        pop rbx
clink_LBB0_106:
        mov eax, ebx
        add rsp, 296
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB0_107:
        mov eax, dword[module_count]
        mov qword[rbp - 232], rax
        test rax, rax
        je clink_LBB0_250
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
        imul edi, dword[nparts], 48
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
        mov qword[rbp - 120], rax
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
        jne clink_LBB0_250
        mov rax, qword[comdats]
        mov qword[rbp - 64], rax
        test rax, rax
        je clink_LBB0_250
        cmp qword[rbp - 128], 0
        je clink_LBB0_250
        mov r11, qword[parts]
        xor ecx, ecx
        lea rdx, [nparts]
        mov rax, qword[rbp - 232]
        mov qword[rbp - 56], r11
clink_LBB0_112:
        cmp rcx, rax
        je clink_LBB0_138
        imul rsi, rcx, 48
        inc rcx
        mov qword[rbp - 80], rcx
        cmp rcx, rax
        lea rcx, [mods]
        lea rdi, [rsi + rcx + 76]
        mov rax, rdi
        cmove rax, rdx
        mov edx, dword[rax]
        add rsi, rcx
        mov qword[rbp - 96], rsi
        sub edx, dword[rdi - 48]
        xor r15d, r15d
        mov qword[rbp - 112], rdi
        mov dword[rbp - 72], edx
clink_LBB0_114:
        mov ecx, dword[rdi - 52]
        sub ecx, r15d
        jbe clink_LBB0_137
        mov r12d, dword[rdi - 36]
        mov r14d, r12d
        imul r14d, r15d
        mov rax, qword[rbp - 96]
        add r14, qword[rax]
        cmp r12, 20
        jne clink_LBB0_117
        mov ebx, dword[r14 + 12]
        jmp clink_LBB0_118
clink_LBB0_117:
        movzx eax, word[r14 + 12]
        lea ebx, [rax - 65536]
        cmp eax, 65534
        cmovb ebx, eax
clink_LBB0_118:
        lea eax, [r12 - 1]
        movzx eax, byte[rax + r14]
        cmp ecx, eax
        jbe clink_LBB0_250
        add r15d, eax
        inc r15d
        lea ecx, [rbx - 1]
        cmp ecx, edx
        jae clink_LBB0_114
        mov ecx, dword[rdi - 48]
        mov qword[rbp - 48], rcx
        imul r13, rcx, 104
        add r13, r11
        mov ecx, ebx
        imul rcx, rcx, 104
        test byte[rcx + r13 - 55], 16
        je clink_LBB0_114
        add r13, rcx
        lea ecx, [r12 - 2]
        mov cl, byte[r14 + rcx]
        cmp cl, 3
        jne clink_LBB0_133
        cmp al, 1
        jne clink_LBB0_133
        mov rdi, r14
        mov esi, r12d
        call function_symbol
        mov edx, dword[rbp - 72]
        mov rdi, qword[rbp - 112]
        mov r11, qword[rbp - 56]
        test eax, eax
        jne clink_LBB0_114
        movzx eax, byte[r14 + r12 + 14]
        test eax, eax
        je clink_LBB0_114
        cmp al, 7
        ja clink_LBB0_250
        cmp dword[r13 - 52], 0
        jne clink_LBB0_250
        mov dword[r13 - 52], eax
        cmp eax, 5
        jne clink_LBB0_114
        movzx eax, word[r14 + r12 + 12]
        cmp r12, 20
        jne clink_LBB0_130
        movzx ecx, word[r14 + r12 + 16]
        shl ecx, 16
        or ecx, eax
        mov eax, ecx
clink_LBB0_130:
        lea ecx, [rax - 1]
        cmp ecx, edx
        jae clink_LBB0_250
        cmp eax, ebx
        je clink_LBB0_250
        mov rcx, qword[rbp - 48]
        add eax, ecx
        dec eax
        mov dword[r13 - 48], eax
        jmp clink_LBB0_114
clink_LBB0_133:
        cmp cl, 2
        jne clink_LBB0_114
        cmp qword[r13 - 72], 0
        jne clink_LBB0_114
        lea r12, [r13 - 60]
        mov rbx, rdi
        mov rdi, qword[rbp - 96]
        mov rsi, r14
        mov r14d, edx
        mov rdx, r12
        call input_name
        mov r11, qword[rbp - 56]
        mov qword[r13 - 72], rax
        test rax, rax
        je clink_LBB0_250
        mov edx, r14d
        mov rdi, rbx
        cmp dword[r12], 0
        jne clink_LBB0_114
        jmp clink_LBB0_250
clink_LBB0_137:
        mov rax, qword[rbp - 232]
        lea rdx, [nparts]
        mov rcx, qword[rbp - 80]
        jmp clink_LBB0_112
clink_LBB0_138:
        mov eax, dword[part_mask]
        mov dword[rbp - 96], eax
        xor edx, edx
clink_LBB0_139:
        mov eax, dword[nparts]
        cmp rdx, rax
        jae clink_LBB0_172
        imul rax, rdx, 104
        test byte[r11 + rax + 49], 16
        je clink_LBB0_171
        mov ecx, dword[r11 + rax + 52]
        cmp ecx, 5
        je clink_LBB0_171
        mov qword[rbp - 112], rax
        mov qword[rbp - 80], rdx
        mov dword[rbp - 72], ecx
        test ecx, ecx
        je clink_LBB0_250
        mov rax, qword[rbp - 112]
        mov rax, qword[r11 + rax + 32]
        mov qword[rbp - 48], rax
        test rax, rax
        je clink_LBB0_250
        mov rax, qword[rbp - 112]
        lea rcx, [r11 + rax]
        mov qword[rbp - 88], rcx
        mov r14d, dword[r11 + rax + 44]
        mov rdi, qword[rbp - 48]
        mov esi, r14d
        call name_hash
        mov r11, qword[rbp - 56]
        mov r12d, eax
clink_LBB0_145:
        mov ebx, r12d
        and ebx, dword[rbp - 96]
        mov rax, qword[rbp - 64]
        mov r13d, dword[rax + 4*rbx]
        test r13d, r13d
        je clink_LBB0_149
        lea eax, [r13 - 1]
        imul r15, rax, 104
        cmp dword[r11 + r15 + 44], r14d
        jne clink_LBB0_148
        mov rsi, qword[r11 + r15 + 32]
        mov rdi, qword[rbp - 48]
        mov edx, r14d
        call equal_bytes
        mov r11, qword[rbp - 56]
        test eax, eax
        jne clink_LBB0_151
clink_LBB0_148:
        inc r12d
        jmp clink_LBB0_145
clink_LBB0_149:
        mov rdx, qword[rbp - 80]
        lea eax, [rdx + 1]
clink_LBB0_150:
        mov rcx, qword[rbp - 64]
        mov dword[rcx + 4*rbx], eax
        jmp clink_LBB0_171
clink_LBB0_151:
        cmp dword[rbp - 72], 1
        je clink_LBB0_250
        mov eax, dword[rbp - 72]
        cmp dword[r11 + r15 + 52], eax
        jne clink_LBB0_250
        mov eax, dword[rbp - 72]
        cmp eax, 7
        je clink_LBB0_169
        cmp eax, 4
        je clink_LBB0_158
        cmp eax, 6
        je clink_LBB0_167
        cmp eax, 3
        jne clink_LBB0_170
        mov rax, qword[rbp - 112]
        mov eax, dword[r11 + rax + 68]
        cmp eax, dword[r11 + r15 + 68]
        je clink_LBB0_170
        jmp clink_LBB0_250
clink_LBB0_158:
        mov rax, qword[rbp - 112]
        mov edx, dword[r11 + rax + 68]
        cmp edx, dword[r11 + r15 + 68]
        jne clink_LBB0_250
        mov rax, qword[rbp - 112]
        mov ebx, dword[r11 + rax + 80]
        cmp ebx, dword[r11 + r15 + 80]
        jne clink_LBB0_250
        lea rax, [r11 + r15]
        mov rcx, qword[rbp - 88]
        mov rdi, qword[rcx]
        test rdi, rdi
        setne cl
        mov rsi, qword[rax]
        test rsi, rsi
        sete al
        cmp cl, al
        je clink_LBB0_250
        test rdi, rdi
        je clink_LBB0_163
        call equal_bytes
        mov r11, qword[rbp - 56]
        test eax, eax
        je clink_LBB0_250
clink_LBB0_163:
        mov rax, qword[rbp - 112]
        add rax, r11
        add rax, 8
        lea rcx, [r11 + r15]
        add rcx, 8
        imul rdx, rbx, 10
        add rdx, 10
        xor esi, esi
clink_LBB0_164:
        lea rdi, [rsi + 10]
        cmp rdx, rdi
        je clink_LBB0_170
        mov r8, qword[rax]
        and esi, -2
        mov r9, qword[rcx]
        mov r10d, dword[r8 + rsi]
        cmp r10d, dword[r9 + rsi]
        jne clink_LBB0_250
        movzx r8d, word[r8 + rsi + 8]
        cmp r8w, word[r9 + rsi + 8]
        mov rsi, rdi
        je clink_LBB0_164
        jmp clink_LBB0_250
clink_LBB0_167:
        mov rax, qword[rbp - 112]
        mov eax, dword[r11 + rax + 68]
        cmp eax, dword[r11 + r15 + 68]
        jbe clink_LBB0_170
clink_LBB0_168:
        mov rdx, qword[rbp - 80]
        lea eax, [rdx + 1]
        mov dword[r11 + r15 + 60], eax
        jmp clink_LBB0_150
clink_LBB0_169:
        mov rax, qword[rbp - 112]
        mov eax, dword[r11 + rax + 64]
        cmp eax, dword[r11 + r15 + 64]
        ja clink_LBB0_168
clink_LBB0_170:
        mov rax, qword[rbp - 112]
        mov dword[r11 + rax + 60], r13d
        mov rdx, qword[rbp - 80]
clink_LBB0_171:
        inc rdx
        jmp clink_LBB0_139
clink_LBB0_172:
        xor ecx, ecx
        mov r8, qword[rbp - 56]
clink_LBB0_173:
        cmp rcx, rax
        je clink_LBB0_182
        imul rdx, rcx, 104
        add rdx, r8
        mov rsi, rdx
clink_LBB0_175:
        mov edi, dword[rsi + 100]
        cmp dword[rsi + 52], 5
        jne clink_LBB0_178
        test edi, edi
        jne clink_LBB0_178
        mov dword[rsi + 100], 1
        mov esi, dword[rsi + 56]
        imul rdi, rsi, 104
        lea rsi, [r8 + rdi]
        test byte[r8 + rdi + 49], 16
        jne clink_LBB0_175
        jmp clink_LBB0_250
clink_LBB0_178:
        cmp edi, 1
        je clink_LBB0_250
clink_LBB0_179:
        cmp dword[rdx + 100], 1
        jne clink_LBB0_181
        mov edi, dword[rsi + 60]
        mov dword[rdx + 60], edi
        mov dword[rdx + 100], 2
        mov edx, dword[rdx + 56]
        imul rdx, rdx, 104
        add rdx, r8
        jmp clink_LBB0_179
clink_LBB0_181:
        inc rcx
        jmp clink_LBB0_173
clink_LBB0_182:
        mov ecx, dword[nsecs]
        mov qword[rbp - 64], rcx
        xor ecx, ecx
        mov qword[rbp - 112], rcx
clink_LBB0_183:
        mov eax, eax
        cmp qword[rbp - 112], rax
        jae clink_LBB0_209
        imul rcx, qword[rbp - 112], 104
        mov rax, qword[rbp - 56]
        mov qword[rbp - 48], rcx
        cmp dword[rax + rcx + 60], 0
        je clink_LBB0_186
        mov rax, qword[rbp - 64]
        mov dword[rbp - 80], eax
        jmp clink_LBB0_206
clink_LBB0_186:
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        mov edx, dword[rax + rcx + 48]
        mov ecx, edx
        shr ecx, 20
        and ecx, 15
        push 5
        pop rax
        cmove ecx, eax
        mov qword[rbp - 160], rcx
        dec ecx
        push 1
        pop rax
        shl eax, cl
        mov qword[rbp - 136], rax
        mov dword[rbp - 88], edx
        bt edx, 12
        mov eax, dword[rbp - 64]
        mov qword[rbp - 80], rax
        jb clink_LBB0_192
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        mov rdi, qword[rax + rcx + 24]
        mov r12d, dword[rax + rcx + 40]
        mov qword[rbp - 72], rdi
        mov esi, r12d
        call name_hash
        mov r14d, eax
        mov rsi, qword[rbp - 120]
clink_LBB0_188:
        mov eax, r14d
        and eax, dword[rbp - 96]
        mov rcx, qword[rbp - 128]
        mov r13d, dword[rcx + 4*rax]
        test r13d, r13d
        je clink_LBB0_193
        dec r13d
        imul r15, r13, 48
        cmp dword[rsi + r15 + 40], r12d
        jne clink_LBB0_191
        mov rbx, qword[rsi + r15 + 32]
        mov rdi, rbx
        mov rsi, qword[rbp - 72]
        mov edx, r12d
        call equal_bytes
        mov rsi, qword[rbp - 120]
        test eax, eax
        jne clink_LBB0_207
clink_LBB0_191:
        inc r14d
        jmp clink_LBB0_188
clink_LBB0_192:
        mov r13, qword[rbp - 80]
        imul rax, r13, 48
        add rax, qword[rbp - 120]
        mov qword[rbp - 104], rax
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        mov rax, qword[rax + rcx + 24]
        mov qword[rbp - 72], rax
        jmp clink_LBB0_194
clink_LBB0_193:
        mov rcx, qword[rbp - 64]
        inc ecx
        mov rdx, qword[rbp - 128]
        mov dword[rdx + 4*rax], ecx
        mov r13, qword[rbp - 80]
        imul rax, r13, 48
        add rax, rsi
        mov qword[rbp - 104], rax
clink_LBB0_194:
        mov rax, qword[rbp - 64]
        inc eax
        mov dword[rbp - 80], eax
        mov dword[nsecs], eax
        imul rax, r13, 48
        mov rdx, qword[rbp - 120]
        mov rbx, qword[rbp - 72]
        mov qword[rdx + rax + 32], rbx
        mov rcx, qword[rbp - 56]
        mov rsi, qword[rbp - 48]
        mov r12d, dword[rcx + rsi + 40]
        mov dword[rdx + rax + 40], r12d
        mov ecx, dword[rbp - 88]
        mov dword[rdx + rax + 4], ecx
        mov eax, ecx
clink_LBB0_195:
        mov ecx, eax
        xor ecx, dword[rbp - 88]
        test cl, -32
        mov rsi, qword[rbp - 56]
        jne clink_LBB0_250
        imul r13, r13, 48
        mov rcx, qword[rbp - 48]
        mov edx, dword[rsi + rcx + 80]
        mov rcx, qword[rbp - 120]
        mov r14d, dword[rcx + r13 + 16]
        mov ecx, 6710886
        sub ecx, r14d
        cmp edx, ecx
        ja clink_LBB0_250
        mov r15d, edx
        mov ecx, eax
        shr ecx, 20
        and ecx, 15
        push 5
        pop rdx
        cmove ecx, edx
        mov rdx, qword[rbp - 120]
        add rdx, r13
        add rdx, 4
        or eax, dword[rbp - 88]
        and eax, -15728641
        mov rdi, qword[rbp - 160]
        cmp edi, ecx
        cmova ecx, edi
        shl ecx, 20
        or ecx, eax
        mov dword[rdx], ecx
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 48]
        mov dword[rsi + rcx + 72], eax
        cmp r12d, 13
        jne clink_LBB0_202
        mov rdi, rbx
        lea rsi, [clink_L_str_59]
        push 13
        pop rdx
        call equal_bytes
        test eax, eax
        je clink_LBB0_202
        test r15d, r15d
        mov rax, qword[rbp - 56]
        jne clink_LBB0_250
        mov edx, dword[rbp - 88]
        and edx, 4224
        mov rcx, qword[rbp - 48]
        or edx, dword[rax + rcx + 88]
        jne clink_LBB0_250
        mov rdx, qword[rbp - 104]
        mov qword[addrsig], rdx
        mov rcx, qword[rbp - 48]
        mov eax, dword[rax + rcx + 68]
        add dword[rdx], eax
        jmp clink_LBB0_206
clink_LBB0_202:
        mov rax, qword[rbp - 104]
        mov eax, dword[rax]
        mov rcx, qword[rbp - 136]
        add eax, ecx
        dec eax
        neg ecx
        and ecx, eax
        mov rdx, qword[rbp - 56]
        mov rax, qword[rbp - 48]
        mov dword[rdx + rax + 76], ecx
        js clink_LBB0_250
        mov rdi, rcx
        mov rax, qword[rbp - 48]
        mov eax, dword[rdx + rax + 68]
        xor ecx, 2147483647
        cmp eax, ecx
        ja clink_LBB0_250
        mov rsi, qword[rbp - 120]
        lea rcx, [rsi + r13]
        add rcx, 16
        add eax, edi
        mov rdi, qword[rbp - 104]
        mov dword[rdi], eax
        add r14d, r15d
        mov dword[rcx], r14d
        mov rax, qword[rbp - 48]
        mov eax, dword[rdx + rax + 88]
        mov ecx, dword[rsi + r13 + 24]
        mov edx, 65535
        sub edx, ecx
        cmp eax, edx
        ja clink_LBB0_250
        mov rdx, qword[rbp - 120]
        add rdx, r13
        add rdx, 24
        add ecx, eax
        mov dword[rdx], ecx
clink_LBB0_206:
        inc qword[rbp - 112]
        mov eax, dword[nparts]
        mov ecx, dword[rbp - 80]
        mov qword[rbp - 64], rcx
        jmp clink_LBB0_183
clink_LBB0_207:
        lea rax, [rsi + r15]
        mov qword[rbp - 104], rax
        cmp r13d, dword[rbp - 64]
        je clink_LBB0_194
        mov rax, qword[rbp - 120]
        mov eax, dword[rax + r15 + 4]
        mov rcx, qword[rbp - 64]
        mov dword[rbp - 80], ecx
        mov ecx, r13d
        mov qword[rbp - 64], rcx
        jmp clink_LBB0_195
clink_LBB0_209:
        cmp dword[rbp - 64], 65280
        jb clink_LBB0_211
        mov byte[out_stride], 1
        jmp clink_LBB0_212
clink_LBB0_211:
        cmp byte[out_stride], 1
        jne clink_LBB0_213
clink_LBB0_212:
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
        mov dword[rbp - 112], ecx
        push 56
        pop rcx
        mov qword[rbp - 96], rcx
        mov rcx, qword[parts]
        mov qword[rbp - 56], rcx
        jmp clink_LBB0_214
clink_LBB0_213:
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
        mov qword[rbp - 96], rcx
        mov dword[rbp - 112], 0
clink_LBB0_214:
        mov ecx, dword[nparts]
        add qword[rbp - 56], 64
        xor edx, edx
clink_LBB0_215:
        mov esi, ecx
        cmp rdx, rsi
        jae clink_LBB0_220
        mov rsi, qword[rbp - 56]
        cmp dword[rsi - 4], 0
        jne clink_LBB0_219
        mov rsi, qword[rbp - 56]
        mov esi, dword[rsi]
        cmp esi, dword[rax + rbx]
        jbe clink_LBB0_219
        mov dword[rax + rbx], esi
        mov ecx, dword[nparts]
clink_LBB0_219:
        inc rdx
        add qword[rbp - 56], 104
        jmp clink_LBB0_215
clink_LBB0_220:
        mov ecx, dword[out_used]
        mov r14, qword[groups]
        mov rdx, qword[rbp - 96]
        lea r15, [rax + rdx]
        mov r12, qword[addrsig]
        mov edx, dword[rbp - 64]
        mov qword[rbp - 48], rdx
        imul rdx, rdx, 40
        xor edi, edi
        mov r8d, 65535
        mov r9, r14
clink_LBB0_221:
        cmp rdx, rdi
        je clink_LBB0_236
        mov r10d, dword[r9]
        test r10d, r10d
        je clink_LBB0_226
        test byte[r9 + 4], -128
        jne clink_LBB0_226
        cmp r9, r12
        lea r11d, [r10 + 2*r10]
        cmovne r11d, r10d
        mov esi, 67108864
        sub esi, ecx
        cmp esi, r11d
        jb clink_LBB0_248
        add r11d, ecx
        mov dword[out_used], r11d
        mov dword[r9 + 8], ecx
        test ecx, ecx
        jne clink_LBB0_227
        jmp clink_LBB0_250
clink_LBB0_226:
        mov r11d, ecx
clink_LBB0_227:
        mov ebx, dword[r9 + 16]
        test ebx, ebx
        je clink_LBB0_232
        cmp ebx, 65536
        mov ecx, ebx
        sbb ecx, -1
        imul ecx, ecx, 10
        mov esi, 67108864
        sub esi, r11d
        cmp esi, ecx
        jb clink_LBB0_243
        add ecx, r11d
        mov dword[out_used], ecx
        mov dword[r9 + 12], r11d
        test r11d, r11d
        je clink_LBB0_250
        cmp ebx, 65536
        jb clink_LBB0_233
        or byte[r9 + 7], 1
        mov esi, r11d
        inc ebx
        mov byte[rax + rsi], bl
        mov byte[rax + rsi + 1], bh
        mov r10d, ebx
        shr r10d, 16
        mov byte[rax + rsi + 2], r10b
        shr ebx, 24
        mov byte[rax + rsi + 3], bl
        mov r10d, dword[r9]
        jmp clink_LBB0_233
clink_LBB0_232:
        mov ecx, r11d
clink_LBB0_233:
        mov r11d, edi
        and r11d, -8
        mov dword[r15 + r11 + 16], r10d
        mov esi, dword[r9 + 8]
        mov dword[r15 + r11 + 20], esi
        mov esi, dword[r9 + 12]
        mov dword[r15 + r11 + 24], esi
        mov esi, dword[r9 + 16]
        cmp esi, r8d
        cmovae esi, r8d
        mov word[r15 + r11 + 32], si
        mov esi, dword[r9 + 4]
        bt esi, 24
        jae clink_LBB0_235
        add dword[r9 + 12], 10
clink_LBB0_235:
        mov dword[r15 + r11 + 36], esi
        add r9, 48
        add rdi, 40
        jmp clink_LBB0_221
clink_LBB0_236:
        lea rsi, [r14 + 24]
        xor edi, edi
clink_LBB0_237:
        cmp rdx, rdi
        je clink_LBB0_244
        mov r8d, dword[rsi]
        test r8d, r8d
        je clink_LBB0_242
        imul r8d, r8d, 6
        mov r9d, 67108864
        sub r9d, ecx
        cmp r9d, r8d
        jb clink_LBB0_249
        add r8d, ecx
        mov dword[out_used], r8d
        mov dword[rsi - 4], ecx
        test ecx, ecx
        je clink_LBB0_250
        mov r9d, edi
        and r9d, -8
        mov dword[r15 + r9 + 28], ecx
        movzx ecx, word[rsi]
        mov word[r15 + r9 + 34], cx
        mov ecx, r8d
clink_LBB0_242:
        add rsi, 48
        add rdi, 40
        jmp clink_LBB0_237
clink_LBB0_243:
        and dword[r9 + 12], 0
        jmp clink_LBB0_250
clink_LBB0_244:
        lea rdx, [rax + 8]
        lea rsi, [rax + 48]
        cmp byte[rbp - 112], 0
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
        jb clink_LBB0_250
        add edx, ecx
        mov dword[out_used], edx
        test ecx, ecx
        je clink_LBB0_250
        lea ecx, [rdx - 67108861]
        cmp ecx, 3
        ja clink_LBB0_251
        and dword[str_start], 0
        jmp clink_LBB0_250
clink_LBB0_248:
        and dword[r9 + 8], 0
        jmp clink_LBB0_250
clink_LBB0_249:
        and dword[rsi - 4], 0
clink_LBB0_250:
        lea rdi, [clink_L_str_13]
        jmp clink_LBB0_105
clink_LBB0_251:
        lea ecx, [rdx + 4]
        mov dword[out_used], ecx
        mov dword[str_start], edx
        test edx, edx
        je clink_LBB0_250
        mov rcx, qword[rbp - 96]
        add rax, rcx
        inc rax
        mov qword[rbp - 64], rax
        xor eax, eax
        mov qword[rbp - 56], rax
        push 10
        pop r12
        xor r13d, r13d
clink_LBB0_253:
        cmp r13, qword[rbp - 48]
        je clink_LBB0_264
        imul ebx, r13d, 40
        add rbx, r15
        imul rax, r13, 48
        mov edx, dword[r14 + rax + 40]
        mov rsi, qword[r14 + rax + 32]
        cmp edx, 8
        ja clink_LBB0_257
        mov rdi, rbx
        call copy_bytes
clink_LBB0_256:
        inc r13
        mov rax, qword[rbp - 56]
        add eax, 5
        mov qword[rbp - 56], rax
        jmp clink_LBB0_253
clink_LBB0_257:
        mov rdi, rsi
        mov esi, edx
        call add_string
        lea ecx, [rax - 1]
        cmp ecx, 9999998
        ja clink_LBB0_250
        mov rcx, qword[rbp - 56]
        lea ecx, [8*rcx]
        add rcx, qword[rbp - 64]
        xor edi, edi
clink_LBB0_259:
        mov esi, edi
        test eax, eax
        je clink_LBB0_261
        xor edx, edx
        div r12d
        or dl, 48
        inc edi
        mov byte[rbp + rsi - 304], dl
        jmp clink_LBB0_259
clink_LBB0_261:
        mov byte[rbx], 47
        mov rax, rsi
clink_LBB0_262:
        sub rax, 1
        jb clink_LBB0_256
        mov dl, byte[rbp + rsi - 305]
        mov byte[rcx], dl
        inc rcx
        mov rsi, rax
        jmp clink_LBB0_262
clink_LBB0_264:
        mov dword[rbp - 172], 0
clink_LBB0_265:
        cmp dword[rbp - 172], 4
        je clink_LBB0_367
        xor eax, eax
        mov qword[rbp - 216], rax
clink_LBB0_267:
        mov rax, qword[rbp - 216]
        cmp rax, qword[rbp - 232]
        je clink_LBB0_366
        mov rcx, qword[rbp - 216]
        imul rdi, rcx, 48
        inc rcx
        mov rax, rcx
        mov qword[rbp - 216], rcx
        cmp rcx, qword[rbp - 232]
        lea rcx, [mods]
        lea rsi, [rdi + rcx + 76]
        mov rax, rsi
        lea rdx, [nparts]
        cmove rax, rdx
        mov eax, dword[rax]
        add rdi, rcx
        mov qword[rbp - 208], rdi
        sub eax, dword[rsi - 48]
        mov dword[rbp - 136], eax
        mov qword[rbp - 152], rsi
        mov eax, dword[rsi - 36]
        lea ecx, [rax - 1]
        mov qword[rbp - 240], rcx
        mov qword[rbp - 160], rax
        add eax, -2
        mov qword[rbp - 184], rax
        xor eax, eax
clink_LBB0_269:
        mov qword[rbp - 128], rax
        mov rax, qword[rbp - 152]
        mov r14d, dword[rax - 52]
        mov eax, r14d
        sub eax, dword[rbp - 128]
        jbe clink_LBB0_267
        mov rbx, qword[rbp - 128]
        mov rdx, qword[rbp - 160]
        imul ebx, edx
        mov rcx, qword[rbp - 208]
        add rbx, qword[rcx]
        cmp rdx, 20
        jne clink_LBB0_272
        mov ecx, dword[rbx + 12]
        mov qword[rbp - 72], rcx
        jmp clink_LBB0_273
clink_LBB0_272:
        movzx ecx, word[rbx + 12]
        lea edx, [rcx - 65536]
        cmp ecx, 65534
        cmovb edx, ecx
        mov qword[rbp - 72], rdx
clink_LBB0_273:
        mov rcx, qword[rbp - 240]
        movzx edx, byte[rcx + rbx]
        mov rcx, rdx
        mov qword[rbp - 120], rdx
        cmp eax, edx
        jbe clink_LBB0_250
        mov rax, qword[rbp - 184]
        mov al, byte[rax + rbx]
        mov byte[rbp - 80], al
        mov eax, dword[rbx + 8]
        mov dword[rbp - 88], eax
        mov rax, qword[rbp - 72]
        cmp eax, dword[rbp - 136]
        jbe clink_LBB0_276
        cmp dword[rbp - 72], -2
        jb clink_LBB0_250
clink_LBB0_276:
        mov r15, qword[rbp - 160]
        lea rax, [rbx + r15]
        mov qword[rbp - 104], rax
        mov rdi, rbx
        mov esi, r15d
        call function_symbol
        mov dword[rbp - 200], eax
        mov rdi, rbx
        mov esi, r15d
        call function_mark
        mov dword[rbp - 192], eax
        cmp byte[rbp - 80], 105
        jne clink_LBB0_282
        cmp dword[rbp - 120], 1
        jne clink_LBB0_250
        cmp dword[rbp - 72], 0
        jne clink_LBB0_250
        cmp dword[rbp - 88], 0
        jne clink_LBB0_250
        mov rax, qword[rbp - 104]
        cmp dword[rax], r14d
        jae clink_LBB0_250
        mov rax, qword[rbp - 104]
        mov ecx, dword[rax + 4]
        add ecx, -5
        xor eax, eax
        mov qword[rbp - 72], rax
        mov eax, 0
        mov qword[rbp - 168], rax
        mov dword[rbp - 88], 0
        push 2
        pop rax
        cmp ecx, -4
        jae clink_LBB0_302
        jmp clink_LBB0_250
clink_LBB0_282:
        cmp dword[rbp - 120], 0
        je clink_LBB0_289
        cmp byte[rbp - 80], 103
        je clink_LBB0_289
        cmp dword[rbp - 120], 1
        jne clink_LBB0_250
        mov rax, qword[rbp - 72]
        dec eax
        cmp eax, dword[rbp - 136]
        jae clink_LBB0_250
        cmp dword[rbp - 200], 0
        je clink_LBB0_298
        mov rcx, qword[rbp - 104]
        cmp dword[rcx + 8], 0
        je clink_LBB0_290
        cmp dword[machine], 34404
        je clink_LBB0_290
        jmp clink_LBB0_250
clink_LBB0_289:
        mov rax, qword[rbp - 72]
        dec eax
clink_LBB0_290:
        cmp eax, dword[rbp - 136]
        setb cl
        mov qword[rbp - 168], rcx
        jae clink_LBB0_295
        mov rcx, qword[rbp - 152]
        add eax, dword[rcx - 48]
        mov rcx, qword[parts]
        imul rax, rax, 104
        mov ecx, dword[rcx + rax + 60]
        test ecx, ecx
        je clink_LBB0_293
        cmp byte[rbp - 80], 2
        jne clink_LBB0_365
clink_LBB0_293:
        xor eax, eax
        test ecx, ecx
        je clink_LBB0_301
        xor eax, eax
        mov qword[rbp - 72], rax
        mov dword[rbp - 88], 0
clink_LBB0_295:
        xor eax, eax
        cmp byte[rbp - 80], 2
        jne clink_LBB0_302
        cmp dword[rbp - 72], 0
        jne clink_LBB0_302
        xor eax, eax
        cmp dword[rbp - 88], 0
        sete al
        lea eax, [2*rax + 1]
        xor ecx, ecx
        mov qword[rbp - 72], rcx
        jmp clink_LBB0_302
clink_LBB0_298:
        cmp byte[rbp - 80], 3
        je clink_LBB0_290
        cmp dword[rbp - 192], 98
        je clink_LBB0_290
        cmp dword[rbp - 192], 101
        je clink_LBB0_290
        jmp clink_LBB0_250
clink_LBB0_301:
        xor ecx, ecx
        mov qword[rbp - 168], rcx
clink_LBB0_302:
        cmp eax, dword[rbp - 172]
        jne clink_LBB0_365
        mov rdi, qword[rbp - 208]
        mov rsi, rbx
        lea rdx, [rbp - 304]
        call input_name
        test rax, rax
        je clink_LBB0_250
        cmp dword[rbp - 304], 0
        je clink_LBB0_250
        movzx r12d, byte[rbp - 80]
        mov rdi, rax
        lea rsi, [rbp - 304]
        call external_name
        mov qword[rbp - 48], rax
        cmp r12d, 3
        je clink_LBB0_307
        cmp r12d, 6
        jne clink_LBB0_317
clink_LBB0_307:
        cmp dword[rbp - 120], 0
        setne al
        cmp dword[rbp - 200], 0
        sete cl
        test al, cl
        jne clink_LBB0_317
        cmp dword[rbp - 72], 0
        je clink_LBB0_317
        mov rax, qword[rbp - 72]
        cmp eax, dword[rbp - 136]
        ja clink_LBB0_317
        mov ebx, dword[rbp - 304]
        xor eax, eax
clink_LBB0_311:
        cmp rbx, rax
        je clink_LBB0_315
        mov rcx, qword[rbp - 48]
        cmp byte[rcx + rax], 64
        je clink_LBB0_314
        inc rax
        jmp clink_LBB0_311
clink_LBB0_314:
        cmp ebx, eax
        jne clink_LBB0_317
clink_LBB0_315:
        mov rax, qword[rbp - 152]
        mov rdi, qword[rax - 60]
        call length
        mov r15d, eax
        lea r14d, [r15 + rbx]
        inc r14d
        cmp r14d, 4095
        ja clink_LBB0_250
        lea r13d, [rbx + 1]
        lea rdi, [add_symbols.local]
        mov rsi, qword[rbp - 48]
        mov edx, ebx
        call copy_bytes
        lea rax, [add_symbols.local]
        mov byte[rbx + rax], 64
        mov edi, r13d
        add rdi, rax
        mov rbx, rax
        mov rax, qword[rbp - 152]
        mov rsi, qword[rax - 60]
        mov edx, r15d
        call copy_bytes
        mov dword[rbp - 304], r14d
        mov qword[rbp - 48], rbx
clink_LBB0_317:
        mov eax, dword[nsym]
        mov qword[rbp - 144], rax
        cmp r12d, 2
        je clink_LBB0_319
        cmp r12d, 105
        jne clink_LBB0_325
clink_LBB0_319:
        mov r12d, dword[rbp - 304]
        mov rdi, qword[rbp - 48]
        mov esi, r12d
        call name_hash
        mov r15d, eax
        mov rbx, qword[buckets]
        mov r13d, dword[symbol_mask]
        mov rax, qword[symtab]
        mov qword[rbp - 64], rax
        movzx eax, byte[out_stride]
        mov qword[rbp - 224], rax
        lea eax, [2*rax + 18]
        mov qword[rbp - 56], rax
clink_LBB0_320:
        mov eax, r15d
        and eax, r13d
        mov r14d, dword[rbx + 4*rax]
        test r14d, r14d
        je clink_LBB0_324
        dec r14d
        mov edi, r14d
        imul edi, dword[rbp - 56]
        add rdi, qword[rbp - 64]
        lea rsi, [rbp - 252]
        call sym_name
        cmp dword[rbp - 252], r12d
        jne clink_LBB0_323
        mov rdi, qword[rbp - 48]
        mov rsi, rax
        mov edx, r12d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_327
clink_LBB0_323:
        inc r15d
        jmp clink_LBB0_320
clink_LBB0_324:
        mov r14, qword[rbp - 144]
        lea ecx, [r14 + 1]
        mov dword[rbx + 4*rax], ecx
        jmp clink_LBB0_326
clink_LBB0_325:
        mov rax, qword[symtab]
        mov qword[rbp - 64], rax
        movzx eax, byte[out_stride]
        mov qword[rbp - 224], rax
        lea eax, [2*rax + 18]
        mov qword[rbp - 56], rax
        mov r14, qword[rbp - 144]
clink_LBB0_326:
clink_LBB0_327:
        lea eax, [r14 + 1]
        mov rcx, qword[mapping]
        mov rdx, qword[rbp - 152]
        mov edx, dword[rdx - 44]
        add edx, dword[rbp - 128]
        mov dword[rcx + 4*rdx], eax
        mov r13, qword[rbp - 56]
        imul r13d, r14d
        add r13, qword[rbp - 64]
        cmp r14d, dword[rbp - 144]
        jne clink_LBB0_332
        cmp byte[rbp - 168], 0
        mov r15, qword[rbp - 120]
        mov eax, 0
        cmovne r15d, eax
        mov rax, qword[rbp - 144]
        add eax, r15d
        inc eax
        mov dword[nsym], eax
        mov esi, dword[rbp - 304]
        cmp rsi, 8
        ja clink_LBB0_336
        xor eax, eax
clink_LBB0_330:
        cmp rsi, rax
        je clink_LBB0_338
        mov rcx, qword[rbp - 48]
        mov cl, byte[rcx + rax]
        mov byte[r13 + rax], cl
        inc rax
        jmp clink_LBB0_330
clink_LBB0_332:
        cmp byte[rbp - 80], 105
        je clink_LBB0_365
        cmp dword[rbp - 72], 0
        jne clink_LBB0_371
        cmp byte[rbp - 224], 0
        je clink_LBB0_361
        mov eax, dword[r13 + 12]
        jmp clink_LBB0_362
clink_LBB0_336:
        mov rdi, qword[rbp - 48]
        call add_string
        test eax, eax
        je clink_LBB0_250
        mov dword[r13 + 4], eax
        mov al, byte[out_stride]
        mov qword[rbp - 224], rax
clink_LBB0_338:
        mov eax, dword[rbp - 88]
        mov rbx, r13
        mov dword[r13 + 8], eax
        mov rdi, r13
        mov rsi, qword[rbp - 72]
        call set_section
        movzx eax, byte[rbp - 224]
        and eax, 1
        lea rcx, [2*rax + 18]
        add rcx, r13
        mov qword[rbp - 48], rcx
        mov rcx, qword[rbp - 104]
        movzx ecx, word[rcx - 4]
        mov word[r13 + 2*rax + 14], cx
        mov cl, byte[rbp - 80]
        mov byte[r13 + 2*rax + 16], cl
        mov byte[r13 + 2*rax + 17], r15b
        test r15d, r15d
        je clink_LBB0_340
        mov edx, r15d
        imul edx, dword[rbp - 160]
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 104]
        call copy_bytes
clink_LBB0_340:
        mov rax, qword[rbp - 72]
        dec eax
        cmp eax, dword[rbp - 136]
        jae clink_LBB0_365
        mov rdx, qword[parts]
        mov rax, qword[rbp - 152]
        mov eax, dword[rax - 48]
        imul rax, rax, 104
        mov ecx, dword[rbp - 72]
        imul r12, rcx, 104
        mov qword[rbp - 56], rdx
        add r12, rdx
        add r12, rax
        movzx ebx, byte[rbp - 192]
        cmp bl, 101
        je clink_LBB0_344
        cmp ebx, 108
        je clink_LBB0_344
        mov eax, dword[rbp - 88]
        cmp eax, dword[r12 - 36]
        ja clink_LBB0_250
clink_LBB0_344:
        mov r14, qword[groups]
        mov esi, dword[r12 - 32]
        imul rax, rsi, 48
        add rax, r14
        cmp rax, qword[addrsig]
        jne clink_LBB0_348
        cmp dword[rbp - 88], 0
        jne clink_LBB0_250
        test r15d, r15d
        je clink_LBB0_250
        cmp byte[rbp - 80], 3
        jne clink_LBB0_250
clink_LBB0_348:
        inc esi
        mov rdi, r13
        call set_section
        cmp byte[rbp - 192], 101
        je clink_LBB0_351
        cmp ebx, 108
        je clink_LBB0_351
        mov eax, dword[rbp - 88]
        add eax, dword[r12 - 28]
        mov dword[r13 + 8], eax
clink_LBB0_351:
        cmp byte[rbp - 80], 3
        jne clink_LBB0_365
        test r15d, r15d
        je clink_LBB0_365
        cmp dword[rbp - 200], 0
        jne clink_LBB0_365
        lea rax, [r12 - 32]
        mov ecx, dword[rax]
        imul rcx, rcx, 48
        mov edx, dword[r14 + rcx]
        mov rdi, qword[rbp - 48]
        mov dword[rdi], edx
        mov edx, dword[r14 + rcx + 16]
        mov esi, 65535
        cmp edx, esi
        cmovae edx, esi
        mov word[rdi + 4], dx
        cmp dword[machine], 34404
        jne clink_LBB0_356
        movzx ecx, word[r14 + rcx + 24]
        mov rdx, qword[rbp - 48]
        mov word[rdx + 6], cx
clink_LBB0_356:
        mov ecx, dword[r12 - 52]
        test ecx, ecx
        jne clink_LBB0_358
        mov rcx, qword[rbp - 48]
        and dword[rcx + 8], 0
        mov ecx, dword[r12 - 52]
clink_LBB0_358:
        cmp ecx, 5
        jne clink_LBB0_360
        mov eax, dword[r12 - 48]
        imul rax, rax, 104
        mov rcx, qword[rbp - 56]
        add rax, rcx
        add rax, 72
clink_LBB0_360:
        mov eax, dword[rax]
        inc eax
        mov rdx, qword[rbp - 48]
        mov byte[rdx + 12], al
        mov byte[rdx + 13], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rdx + 16], cl
        shr eax, 24
        mov byte[rdx + 17], al
        jmp clink_LBB0_365
clink_LBB0_361:
        movzx eax, word[r13 + 12]
        cmp eax, 65533
        ja clink_LBB0_365
clink_LBB0_362:
        test eax, eax
        jne clink_LBB0_365
        mov eax, dword[rbp - 88]
        cmp eax, dword[r13 + 8]
        jbe clink_LBB0_365
        mov eax, dword[rbp - 88]
        mov dword[r13 + 8], eax
clink_LBB0_365:
        mov rax, qword[rbp - 128]
        mov rcx, qword[rbp - 120]
        add eax, ecx
        inc eax
        jmp clink_LBB0_269
clink_LBB0_366:
        inc dword[rbp - 172]
        jmp clink_LBB0_265
clink_LBB0_367:
        mov eax, dword[machine]
        mov dword[rbp - 172], eax
        cmp eax, 34404
        jne clink_LBB0_372
        mov eax, dword[nmap]
        mov rcx, qword[regions]
        mov qword[rbp - 72], rcx
        xor ecx, ecx
        mov rdx, qword[rbp - 72]
clink_LBB0_369:
        cmp rax, rcx
        je clink_LBB0_424
        mov byte[rdx + rcx], 0
        inc rcx
        jmp clink_LBB0_369
clink_LBB0_371:
        lea rdi, [clink_L_str_60]
        call print
        mov esi, dword[rbp - 304]
        mov rdi, qword[rbp - 48]
        call print_name
        lea rdi, [clink_L_str_61]
        call print
        mov rax, qword[rbp - 152]
        mov rdi, qword[rax - 60]
        call print
        lea rdi, [clink_L_str_12]
        call print
        jmp clink_LBB0_250
clink_LBB0_372:
        mov rax, qword[mapping]
        mov qword[rbp - 64], rax
        mov rax, qword[symtab]
        mov qword[rbp - 136], rax
        movzx eax, byte[out_stride]
        mov rcx, qword[parts]
        mov qword[rbp - 184], rcx
        mov rcx, qword[regions]
        mov qword[rbp - 72], rcx
        mov qword[rbp - 216], rax
        lea eax, [2*rax + 18]
        mov dword[rbp - 208], eax
clink_LBB0_373:
        mov ecx, dword[rbp - 208]
        movzx eax, byte[rbp - 216]
        mov qword[rbp - 312], rax
        lea rax, [2*rax + 16]
        mov qword[rbp - 328], rax
        mov rax, qword[weak_state]
        mov qword[rbp - 168], rax
        mov rax, qword[rbp - 136]
        mov qword[rbp - 144], rcx
        add rax, rcx
        add rax, 3
        mov qword[rbp - 320], rax
        xor eax, eax
        mov qword[rbp - 224], rax
        xor eax, eax
        mov qword[rbp - 192], rax
clink_LBB0_374:
        mov rax, qword[rbp - 224]
        cmp rax, qword[rbp - 232]
        je clink_LBB0_452
        imul rax, qword[rbp - 224], 48
        lea rcx, [mods]
        lea rdx, [rcx + rax]
        mov qword[rbp - 120], rdx
        add rax, rcx
        add rax, 24
        mov qword[rbp - 48], rax
        mov dword[rbp - 56], 0
clink_LBB0_376:
        mov eax, dword[rbp - 56]
        mov r12d, eax
        mov rax, qword[rbp - 48]
        mov r15d, dword[rax]
        cmp r12d, r15d
        jae clink_LBB0_423
        mov rax, qword[rbp - 120]
        mov rcx, qword[rax]
        mov rax, qword[rbp - 48]
        mov r14d, dword[rax + 16]
        mov ebx, r14d
        imul ebx, r12d
        mov qword[rbp - 80], rcx
        add rbx, rcx
        mov eax, dword[rax + 8]
        mov qword[rbp - 128], rax
        lea ecx, [rax + r12]
        mov rax, qword[rbp - 64]
        mov qword[rbp - 160], rcx
        mov r13d, dword[rax + 4*rcx]
        lea eax, [r14 - 1]
        movzx eax, byte[rax + rbx]
        lea ecx, [r12 + rax]
        inc ecx
        mov dword[rbp - 56], ecx
        test r13d, r13d
        je clink_LBB0_376
        test al, al
        je clink_LBB0_376
        mov rax, r14
        add rax, rbx
        mov qword[rbp - 88], rax
        lea eax, [r14 - 2]
        mov al, byte[rax + rbx]
        mov byte[rbp - 152], al
        lea eax, [r13 - 1]
        mov dword[rbp - 208], eax
        mov edx, eax
        mov rcx, qword[rbp - 144]
        imul edx, ecx
        mov rax, qword[rbp - 136]
        mov qword[rbp - 200], rdx
        add rax, rdx
        mov qword[rbp - 240], rax
        add rax, rcx
        mov qword[rbp - 104], rax
        mov rdi, rbx
        mov esi, r14d
        call function_mark
        cmp eax, 98
        jne clink_LBB0_388
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 12]
        test eax, eax
        je clink_LBB0_385
        cmp eax, dword[rbp - 56]
        jb clink_LBB0_250
        cmp eax, r15d
        jae clink_LBB0_250
        mov rdx, qword[rbp - 128]
        add edx, eax
        mov rcx, qword[rbp - 64]
        cmp dword[rcx + 4*rdx], 0
        je clink_LBB0_250
        imul eax, r14d
        mov rdi, qword[rbp - 80]
        add rdi, rax
        mov esi, r14d
        call function_mark
        cmp eax, 98
        jne clink_LBB0_250
clink_LBB0_385:
        cmp qword[rbp - 192], 0
        je clink_LBB0_387
        mov rax, qword[rbp - 192]
        mov ecx, dword[rbp - 208]
        mov dword[rax + 12], ecx
clink_LBB0_387:
        mov rax, qword[rbp - 104]
        and dword[rax + 12], 0
        mov qword[rbp - 192], rax
        jmp clink_LBB0_376
clink_LBB0_388:
        mov rdi, rbx
        mov esi, r14d
        call function_symbol
        test eax, eax
        je clink_LBB0_393
        mov rax, qword[rbp - 104]
        mov cl, byte[rbp - 152]
        cmp byte[rax - 2], cl
        jne clink_LBB0_376
        mov rax, qword[rbp - 104]
        cmp byte[rax - 1], 0
        je clink_LBB0_376
        cmp r14d, 20
        jne clink_LBB0_400
        mov eax, dword[rbx + 12]
        jmp clink_LBB0_401
clink_LBB0_393:
        cmp byte[rbp - 152], 105
        jne clink_LBB0_376
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 128]
        add ecx, dword[rax]
        mov rax, qword[rbp - 64]
        mov eax, dword[rax + 4*rcx]
        test eax, eax
        je clink_LBB0_250
        cmp eax, r13d
        je clink_LBB0_250
        mov rcx, qword[rbp - 328]
        mov rdx, qword[rbp - 240]
        cmp byte[rdx + rcx], 105
        jne clink_LBB0_376
        mov ecx, dword[rbp - 208]
        mov rdx, qword[rbp - 168]
        cmp byte[rdx + rcx], 0
        je clink_LBB0_421
        mov rdx, qword[rbp - 104]
        mov edx, dword[rdx]
        dec eax
        cmp edx, eax
        jne clink_LBB0_250
        mov rax, qword[rbp - 104]
        mov eax, dword[rax + 4]
        mov rsi, qword[rbp - 88]
        cmp eax, dword[rsi + 4]
        je clink_LBB0_422
        jmp clink_LBB0_250
clink_LBB0_400:
        movzx ecx, word[rbx + 12]
        lea eax, [rcx - 65536]
        cmp ecx, 65534
        cmovb eax, ecx
clink_LBB0_401:
        mov rcx, qword[rbp - 48]
        mov ecx, dword[rcx + 4]
        add eax, ecx
        dec eax
        imul rax, rax, 104
        mov rcx, qword[rbp - 184]
        cmp dword[rcx + rax + 60], 0
        jne clink_LBB0_376
        mov rax, qword[rbp - 88]
        cmp dword[rax + 8], 0
        je clink_LBB0_404
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 160]
        cmp byte[rax + rcx], 0
        je clink_LBB0_250
clink_LBB0_404:
        mov rax, qword[rbp - 200]
        add rax, qword[rbp - 320]
        mov qword[rbp - 200], rax
        xor r15d, r15d
clink_LBB0_405:
        cmp r15, 12
        ja clink_LBB0_376
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + r15]
        test eax, eax
        je clink_LBB0_420
        mov rcx, qword[rbp - 48]
        cmp eax, dword[rcx]
        jae clink_LBB0_250
        mov rcx, qword[rbp - 48]
        mov ecx, dword[rcx + 8]
        lea edx, [rcx + rax]
        mov rsi, qword[rbp - 64]
        mov r13d, dword[rsi + 4*rdx]
        test r13d, r13d
        je clink_LBB0_250
        cmp dword[rbp - 172], 34404
        jne clink_LBB0_419
        add ecx, r12d
        mov rdx, qword[rbp - 72]
        cmp byte[rdx + rcx], 0
        je clink_LBB0_419
        mov rcx, qword[rbp - 48]
        mov ecx, dword[rcx + 16]
        mov dword[rbp - 128], ecx
        mov r14d, ecx
        imul r14d, eax
        mov rcx, qword[rbp - 120]
        add r14, qword[rcx]
        test r15, r15
        je clink_LBB0_414
        cmp eax, dword[rbp - 56]
        jb clink_LBB0_250
        mov rdi, r14
        mov esi, dword[rbp - 128]
        call function_symbol
        test eax, eax
        jne clink_LBB0_419
        jmp clink_LBB0_250
clink_LBB0_414:
        mov rdi, r14
        mov esi, dword[rbp - 128]
        call function_mark
        cmp eax, 98
        jne clink_LBB0_250
        cmp dword[rbp - 128], 20
        jne clink_LBB0_417
        mov eax, dword[r14 + 12]
        mov ecx, dword[rbx + 12]
        jmp clink_LBB0_418
clink_LBB0_417:
        movzx ecx, word[r14 + 12]
        mov eax, ecx
        mov esi, -65536
        or eax, esi
        mov edi, 65534
        cmp ecx, edi
        cmovb eax, ecx
        movzx edx, word[rbx + 12]
        mov ecx, edx
        or ecx, esi
        cmp edx, edi
        cmovb ecx, edx
clink_LBB0_418:
        cmp eax, ecx
        jne clink_LBB0_250
clink_LBB0_419:
        dec r13d
        mov rax, qword[rbp - 200]
        mov dword[rax + r15 - 3], r13d
clink_LBB0_420:
        add r15, 12
        jmp clink_LBB0_405
clink_LBB0_421:
        dec eax
        mov edx, eax
clink_LBB0_422:
        mov rax, qword[rbp - 104]
        mov dword[rax], edx
        mov rax, qword[rbp - 168]
        mov byte[rax + rcx], 1
        jmp clink_LBB0_376
clink_LBB0_423:
        inc qword[rbp - 224]
        jmp clink_LBB0_374
clink_LBB0_424:
        mov rax, qword[parts]
        mov qword[rbp - 184], rax
        mov rax, qword[groups]
        mov qword[rbp - 240], rax
        mov rax, qword[result]
        mov qword[rbp - 88], rax
        mov rax, qword[mapping]
        mov qword[rbp - 64], rax
        mov rax, qword[symtab]
        mov qword[rbp - 136], rax
        movzx eax, byte[out_stride]
        mov qword[rbp - 216], rax
        lea eax, [2*rax + 18]
        mov dword[rbp - 208], eax
        xor eax, eax
        mov qword[rbp - 144], rax
clink_LBB0_425:
        mov rax, qword[rbp - 144]
        cmp rax, qword[rbp - 232]
        je clink_LBB0_373
        mov rsi, qword[rbp - 144]
        imul rax, rsi, 48
        lea rcx, [mods]
        lea rdx, [rcx + rax]
        mov qword[rbp - 192], rdx
        inc rsi
        mov rdx, rsi
        mov qword[rbp - 144], rsi
        cmp rsi, qword[rbp - 232]
        lea rdx, [rax + rcx + 76]
        mov rax, rdx
        lea rcx, [nparts]
        cmove rax, rcx
        mov eax, dword[rax]
        mov qword[rbp - 152], rax
        mov qword[rbp - 104], rdx
        mov eax, dword[rdx - 48]
        mov qword[rbp - 160], rax
clink_LBB0_427:
        mov rax, qword[rbp - 160]
        cmp rax, qword[rbp - 152]
        jae clink_LBB0_425
        imul rax, qword[rbp - 160], 104
        mov rcx, qword[rbp - 184]
        cmp dword[rcx + rax + 60], 0
        je clink_LBB0_430
clink_LBB0_429:
        inc qword[rbp - 160]
        jmp clink_LBB0_427
clink_LBB0_430:
        mov rcx, qword[rbp - 184]
        mov edx, dword[rcx + rax + 88]
        test edx, edx
        je clink_LBB0_429
        mov rcx, qword[rbp - 184]
        add rax, rcx
        add rax, 88
        mov qword[rbp - 48], rax
        mov eax, dword[rax - 16]
        imul rax, rax, 48
        mov rcx, qword[rbp - 240]
        add rax, rcx
        add rax, 20
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 160]
        inc eax
        mov dword[rbp - 200], eax
        xor eax, eax
        mov qword[rbp - 56], rax
        xor eax, eax
        mov qword[rbp - 120], rax
        xor eax, eax
        xor ecx, ecx
clink_LBB0_432:
        mov edx, edx
        cmp qword[rbp - 120], rdx
        jae clink_LBB0_429
        mov rdx, qword[rbp - 48]
        mov rdx, qword[rdx - 72]
        mov esi, dword[rbp - 56]
        mov ebx, dword[rdx + rsi]
        movzx r15d, word[rdx + rsi + 4]
        mov rdx, qword[rbp - 80]
        mov edx, dword[rdx]
        mov qword[rbp - 128], rdx
        test r15w, r15w
        je clink_LBB0_437
        cmp ebx, ecx
        jb clink_LBB0_250
        cmp ebx, eax
        jae clink_LBB0_250
        mov rdx, qword[rbp - 48]
        add ebx, dword[rdx - 12]
        mov rdx, qword[rbp - 88]
        mov rsi, qword[rbp - 128]
        mov dword[rdx + rsi], ebx
        jmp clink_LBB0_451
clink_LBB0_437:
        mov rax, qword[rbp - 104]
        cmp ebx, dword[rax - 52]
        jae clink_LBB0_250
        mov rax, qword[rbp - 104]
        mov r13d, dword[rax - 44]
        add r13d, ebx
        mov rax, qword[rbp - 64]
        mov r12d, dword[rax + 4*r13]
        test r12d, r12d
        je clink_LBB0_250
        mov rax, qword[rbp - 72]
        cmp byte[rax + r13], 0
        jne clink_LBB0_250
        mov rax, qword[rbp - 104]
        mov r14d, dword[rax - 36]
        imul ebx, r14d
        mov rax, qword[rbp - 192]
        add rbx, qword[rax]
        mov rdi, rbx
        mov esi, r14d
        call function_symbol
        test eax, eax
        je clink_LBB0_250
        cmp r14d, 20
        jne clink_LBB0_443
        mov eax, dword[rbx + 12]
        jmp clink_LBB0_444
clink_LBB0_443:
        movzx ecx, word[rbx + 12]
        lea eax, [rcx - 65536]
        cmp ecx, 65534
        cmovb eax, ecx
clink_LBB0_444:
        mov ecx, dword[rbp - 200]
        mov rdx, qword[rbp - 104]
        sub ecx, dword[rdx - 48]
        cmp eax, ecx
        jne clink_LBB0_250
        mov rax, qword[rbp - 72]
        mov byte[rax + r13], 1
        lea eax, [r12 - 1]
        mov rdx, qword[rbp - 88]
        mov rsi, qword[rbp - 128]
        mov byte[rdx + rsi], al
        mov byte[rdx + rsi + 1], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rdx + rsi + 2], cl
        shr eax, 24
        mov byte[rdx + rsi + 3], al
        mov ecx, dword[rbx + 8]
        mov rax, qword[rbp - 48]
        mov eax, dword[rax - 20]
        mov edx, eax
        sub edx, ecx
        jbe clink_LBB0_250
        mov rsi, qword[rbp - 104]
        mov edi, dword[rsi - 36]
        lea esi, [rdi - 1]
        cmp byte[rbx + rsi], 0
        je clink_LBB0_451
        mov esi, dword[rbx + rdi + 4]
        mov edi, dword[rbx + rdi + 8]
        test edi, edi
        je clink_LBB0_449
        mov r8, qword[rbp - 48]
        mov r8d, dword[r8 - 4]
        mov r9, qword[rbp - 56]
        add r8d, r9d
        cmp r8d, edi
        setne r8b
        cmp r9d, edi
        setne dil
        test dil, r8b
        jne clink_LBB0_250
clink_LBB0_449:
        cmp esi, edx
        ja clink_LBB0_250
        lea edx, [rsi + rcx]
        test esi, esi
        cmovne eax, edx
        imul r12d, dword[rbp - 208]
        mov rdx, qword[rbp - 80]
        mov edx, dword[rdx]
        mov rsi, qword[rbp - 136]
        mov dword[rsi + r12 + 8], edx
clink_LBB0_451:
        mov rdx, qword[rbp - 88]
        mov rsi, qword[rbp - 128]
        mov word[rdx + rsi + 4], r15w
        mov rdx, qword[rbp - 80]
        add dword[rdx], 6
        inc qword[rbp - 120]
        mov rdx, qword[rbp - 48]
        mov edx, dword[rdx]
        mov rsi, qword[rbp - 56]
        add esi, 6
        mov qword[rbp - 56], rsi
        jmp clink_LBB0_432
clink_LBB0_452:
        xor eax, eax
        mov esi, dword[nsym]
clink_LBB0_453:
        cmp eax, esi
        jae clink_LBB0_470
        mov ecx, eax
clink_LBB0_455:
        mov ecx, ecx
        mov rdx, qword[rbp - 168]
        movzx edx, byte[rdx + rcx]
        cmp edx, 1
        jne clink_LBB0_457
        mov rdx, qword[rbp - 168]
        mov byte[rdx + rcx], 2
        inc ecx
        imul ecx, dword[rbp - 144]
        mov rdx, qword[rbp - 136]
        mov ecx, dword[rdx + rcx]
        jmp clink_LBB0_455
clink_LBB0_457:
        cmp edx, 2
        je clink_LBB0_250
        cmp dl, 4
        jne clink_LBB0_460
clink_LBB0_459:
        mov dl, 4
        jmp clink_LBB0_466
clink_LBB0_460:
        mov edi, ecx
        mov r8, qword[rbp - 144]
        imul edi, r8d
        add rdi, qword[rbp - 136]
        mov dl, 3
        cmp byte[rdi + r8 - 2], 2
        jne clink_LBB0_466
        cmp byte[rbp - 216], 0
        je clink_LBB0_463
        mov r8d, dword[rdi + 12]
        jmp clink_LBB0_464
clink_LBB0_463:
        movzx r8d, word[rdi + 12]
        cmp r8d, 65533
        ja clink_LBB0_466
clink_LBB0_464:
        test r8d, r8d
        jne clink_LBB0_466
        cmp dword[rdi + 8], 0
        je clink_LBB0_459
clink_LBB0_466:
        mov rdi, qword[rbp - 168]
        mov byte[rdi + rcx], dl
        mov ecx, eax
clink_LBB0_467:
        mov ecx, ecx
        mov rdi, qword[rbp - 168]
        cmp byte[rdi + rcx], 2
        jne clink_LBB0_469
        mov rdi, qword[rbp - 168]
        mov byte[rdi + rcx], dl
        inc ecx
        imul ecx, dword[rbp - 144]
        mov rdi, qword[rbp - 136]
        mov ecx, dword[rdi + rcx]
        jmp clink_LBB0_467
clink_LBB0_469:
        lea ecx, [rax + 1]
        imul ecx, dword[rbp - 144]
        dec ecx
        mov rdx, qword[rbp - 136]
        movzx ecx, byte[rdx + rcx]
        add eax, ecx
        inc eax
        jmp clink_LBB0_453
clink_LBB0_470:
        mov r8, qword[addrsig]
        test r8, r8
        je clink_LBB0_494
        mov rax, r8
        sub rax, qword[groups]
        push 48
        pop rcx
        cqo
        idiv rcx
        mov rcx, qword[result]
        mov r9d, dword[r8 + 8]
        mov qword[rbp - 48], rcx
        add r9, rcx
        xor r10d, r10d
        xor edx, edx
clink_LBB0_472:
        mov ecx, dword[nparts]
        cmp r10, rcx
        jae clink_LBB0_486
        imul rcx, r10, 104
        mov rdi, qword[rbp - 184]
        cmp dword[rdi + rcx + 60], 0
        jne clink_LBB0_485
        mov rdi, qword[rbp - 184]
        cmp dword[rdi + rcx + 72], eax
        jne clink_LBB0_485
        mov rdi, qword[rbp - 184]
        lea r11, [rdi + rcx]
        lea rbx, [rdi + rcx]
        add rbx, 68
        xor r14d, r14d
clink_LBB0_476:
        mov r12d, dword[rbx]
        cmp r14d, r12d
        jae clink_LBB0_485
        xor r15d, r15d
        xor ecx, ecx
clink_LBB0_478:
        cmp r12d, r14d
        je clink_LBB0_250
        cmp ecx, 21
        ja clink_LBB0_250
        mov r13, qword[r11]
        mov edi, r14d
        movzx edi, byte[r13 + rdi]
        mov r13d, edi
        and r13d, 127
        shl r13d, cl
        inc r14d
        or r15d, r13d
        add ecx, 7
        test dil, dil
        js clink_LBB0_478
        cmp r15d, dword[rbx + 28]
        jae clink_LBB0_250
        add r15d, dword[rbx + 24]
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx + 4*r15]
        test ecx, ecx
        je clink_LBB0_250
        dec ecx
        mov r15d, ecx
clink_LBB0_484:
        mov edi, ecx
        and edi, 127
        xor r12d, r12d
        cmp ecx, 127
        seta r12b
        shl r12d, 7
        or r12d, edi
        mov edi, edx
        inc edx
        shr r15d, 7
        mov byte[r9 + rdi], r12b
        cmp ecx, 128
        mov ecx, r15d
        jae clink_LBB0_484
        jmp clink_LBB0_476
clink_LBB0_485:
        inc r10
        jmp clink_LBB0_472
clink_LBB0_486:
        mov dword[r8], edx
        mov r10, qword[rbp - 48]
        add r10, qword[rbp - 96]
        imul edi, eax, 40
        mov byte[rdi + r10 + 16], dl
        mov ecx, edx
        shr ecx, 8
        mov byte[rdi + r10 + 17], cl
        mov r8d, edx
        shr r8d, 16
        mov byte[rdi + r10 + 18], r8b
        mov r9d, edx
        shr r9d, 24
        mov byte[rdi + r10 + 19], r9b
        inc eax
        mov r10, qword[rbp - 312]
        lea rdi, [2*r10 + 18]
        lea r10, [2*r10 + 17]
        xor r11d, r11d
clink_LBB0_487:
        cmp r11d, esi
        jae clink_LBB0_494
        mov ebx, r11d
        imul ebx, dword[rbp - 144]
        add rbx, qword[rbp - 136]
        cmp byte[rbp - 216], 0
        je clink_LBB0_490
        mov r14d, dword[rbx + 12]
        jmp clink_LBB0_491
clink_LBB0_490:
        movzx r15d, word[rbx + 12]
        lea r14d, [r15 - 65536]
        cmp r15d, 65534
        cmovb r14d, r15d
clink_LBB0_491:
        cmp r14d, eax
        jne clink_LBB0_493
        mov byte[rbx + rdi], dl
        mov byte[rbx + rdi + 1], cl
        mov byte[rbx + rdi + 2], r8b
        mov byte[rbx + rdi + 3], r9b
clink_LBB0_493:
        movzx ebx, byte[rbx + r10]
        add r11d, ebx
        inc r11d
        jmp clink_LBB0_487
clink_LBB0_494:
        xor eax, eax
        mov qword[rbp - 96], rax
        xor r14d, r14d
        mov dword[rbp - 64], 0
clink_LBB0_495:
        mov eax, dword[nparts]
        cmp qword[rbp - 96], rax
        jae clink_LBB0_547
        mov rbx, qword[parts]
        imul r15, qword[rbp - 96], 104
        mov eax, dword[rbx + r15 + 60]
        test rax, rax
        je clink_LBB0_504
        cmp dword[rbx + r15 + 52], 4
        jne clink_LBB0_546
        imul rax, rax, 104
        add rax, rbx
        lea rcx, [rbx + r15]
        add rcx, 8
        mov esi, dword[rcx + 72]
        mov rdx, qword[mapping]
        imul rsi, rsi, 10
        add rsi, 10
        xor r8d, r8d
clink_LBB0_499:
        lea rdi, [r8 + 10]
        cmp rsi, rdi
        je clink_LBB0_546
        mov r9, qword[rcx]
        and r8d, -2
        mov r10d, dword[r9 + r8 + 4]
        cmp r10d, dword[rcx + 88]
        jae clink_LBB0_250
        mov r9, qword[rax - 96]
        mov r9d, dword[r9 + r8 + 4]
        cmp r9d, dword[rax - 8]
        jae clink_LBB0_250
        add r10d, dword[rcx + 84]
        mov r10d, dword[rdx + 4*r10]
        test r10d, r10d
        je clink_LBB0_250
        add r9d, dword[rax - 12]
        mov r8, rdi
        cmp r10d, dword[rdx + 4*r9]
        je clink_LBB0_499
        jmp clink_LBB0_250
clink_LBB0_504:
        mov rcx, qword[groups]
        mov eax, dword[rbx + r15 + 72]
        imul r13, rax, 48
        mov qword[rbp - 48], rcx
        lea rax, [rcx + r13]
        cmp rax, qword[addrsig]
        je clink_LBB0_546
        lea rax, [rbx + r15]
        mov rsi, qword[rax]
        test rsi, rsi
        je clink_LBB0_507
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + r13 + 8]
        add rax, qword[result]
        mov edx, dword[rbx + r15 + 68]
        mov edi, dword[rbx + r15 + 76]
        add rdi, rax
        call copy_bytes
clink_LBB0_507:
        lea r12, [rbx + r15]
        add r12, 80
        mov rax, qword[rbp - 48]
        add rax, r13
        add rax, 12
        mov qword[rbp - 48], rax
        xor r13d, r13d
clink_LBB0_508:
        mov eax, dword[r12]
        cmp r13, rax
        jae clink_LBB0_546
        mov rcx, qword[r12 - 72]
        imul edi, r13d, 10
        lea rsi, [rcx + rdi]
        mov edx, dword[rcx + rdi]
        mov eax, dword[rcx + rdi + 4]
        movzx ecx, word[rcx + rdi + 8]
        mov r8, qword[rbp - 48]
        mov ebx, dword[r8]
        lea edi, [rbx + 10]
        add rbx, qword[result]
        mov dword[r8], edi
        test ecx, ecx
        je clink_LBB0_514
        mov edi, dword[machine]
        cmp ecx, 15
        jne clink_LBB0_516
        cmp edi, 34404
        jne clink_LBB0_516
        test r13, r13
        je clink_LBB0_250
        cmp word[rsi - 2], 14
        jne clink_LBB0_250
clink_LBB0_514:
        mov rdi, rbx
        push 10
        pop rdx
        call copy_bytes
clink_LBB0_515:
        inc r13
        jmp clink_LBB0_508
clink_LBB0_516:
        cmp edi, 332
        jne clink_LBB0_522
        cmp ecx, 20
        ja clink_LBB0_250
        mov esi, 591366
        bt esi, ecx
        jb clink_LBB0_525
        mov esi, 1185984
        bt esi, ecx
        jae clink_LBB0_527
        push 4
        jmp clink_LBB0_521
clink_LBB0_522:
        cmp cx, 16
        ja clink_LBB0_250
        push 8
        pop rsi
        cmp ecx, 1
        je clink_LBB0_528
        cmp ecx, 10
        jne clink_LBB0_526
clink_LBB0_525:
        push 2
clink_LBB0_521:
        pop rsi
        jmp clink_LBB0_528
clink_LBB0_526:
        xor esi, esi
        cmp ecx, 12
        setne sil
        lea esi, [rsi + 2*rsi]
        inc esi
        jmp clink_LBB0_528
clink_LBB0_527:
        mov esi, 303104
        bt esi, ecx
        push 1
        pop rsi
        jae clink_LBB0_250
clink_LBB0_528:
        mov r8d, dword[r12 - 12]
        sub r8d, edx
        jb clink_LBB0_250
        cmp esi, r8d
        ja clink_LBB0_250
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
        jne clink_LBB0_534
        cmp edi, 332
        jne clink_LBB0_534
        cmp eax, -1
        jne clink_LBB0_534
        or dword[rbx + 4], -1
        jmp clink_LBB0_515
clink_LBB0_534:
        cmp eax, dword[r12 + 16]
        jae clink_LBB0_250
        mov rcx, qword[mapping]
        add eax, dword[r12 + 12]
        mov eax, dword[rcx + 4*rax]
        mov dword[rbp - 56], eax
        test eax, eax
        je clink_LBB0_250
        dec dword[rbp - 56]
        cmp byte[strict], 1
        jne clink_LBB0_544
        mov rax, qword[weak_state]
        mov ecx, dword[rbp - 56]
        mov qword[rbp - 72], rcx
        cmp byte[rax + rcx], 4
        jne clink_LBB0_544
        cmp dword[rbp - 64], 0
        jne clink_LBB0_540
        lea rdi, [clink_L_str_50]
        call print
clink_LBB0_540:
        movzx eax, byte[out_stride]
        lea edi, [2*rax + 18]
        imul edi, dword[rbp - 56]
        add rdi, qword[symtab]
        lea rsi, [rbp - 304]
        call sym_name
clink_LBB0_541:
        mov r15d, r14d
        lea r14d, [r15 + 1]
        cmp r14d, dword[rbp - 232]
        jae clink_LBB0_543
        mov ecx, r14d
        imul rcx, rcx, 48
        lea rdx, [mods]
        mov rsi, qword[rbp - 96]
        cmp dword[rcx + rdx + 28], esi
        jbe clink_LBB0_541
clink_LBB0_543:
        mov esi, dword[rbp - 304]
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
        mov rcx, qword[rbp - 72]
        mov byte[rax + rcx], 5
        push 1
        pop rax
        mov dword[rbp - 64], eax
        jmp clink_LBB0_545
clink_LBB0_544:
        mov r15d, r14d
clink_LBB0_545:
        mov eax, dword[rbp - 56]
        mov dword[rbx + 4], eax
        mov r14d, r15d
        jmp clink_LBB0_515
clink_LBB0_546:
        inc qword[rbp - 96]
        jmp clink_LBB0_495
clink_LBB0_547:
        cmp dword[rbp - 64], 0
        jne clink_LBB0_250
        mov rsi, qword[result]
        lea rcx, [rsi + 12]
        lea rax, [rsi + 52]
        cmp byte[rbp - 112], 0
        cmovne rcx, rax
        mov eax, dword[nsym]
        mov dword[rcx], eax
        mov ecx, dword[str_start]
        mov edx, dword[out_used]
        sub edx, ecx
        mov dword[rsi + rcx], edx
        cmp eax, dword[nmap]
        jae clink_LBB0_550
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
clink_LBB0_550:
        cmp byte[verbose], 1
        jne clink_LBB0_552
        cmp dword[machine], 332
        lea rax, [clink_L_str_52]
        lea rdi, [clink_L_str_53]
        cmove rdi, rax
        call print
        lea rax, [clink_L_str_54]
        lea rdi, [clink_L_str_55]
        cmp byte[rbp - 112], 0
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
clink_LBB0_552:
        xor r15d, r15d
        push 6
        pop rdi
        mov rsi, qword[rbp - 248]
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
        test rax, rax
        jne clink_LBB0_558
        mov r12d, 16384
        push 7
        pop rbx
clink_LBB0_554:
        mov r14d, dword[out_used]
        sub r14d, r15d
        jbe clink_LBB0_556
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
        je clink_LBB0_554
        jmp clink_LBB0_557
clink_LBB0_556:
        push 8
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
        test rax, rax
        je clink_LBB0_559
clink_LBB0_557:
        push 9
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
clink_LBB0_558:
        lea rdi, [clink_L_str_14]
        jmp clink_LBB0_105
clink_LBB0_559:
        cmp byte[verbose], 1
        jne clink_LBB0_62
        lea rdi, [clink_L_str_15]
        call print
        mov rdi, qword[rbp - 248]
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
        sub rsp, 104
        mov r14, rdx
        mov r13, rsi
        mov r15, rdi
        mov rsi, rdx
        mov qword[rbp - 56], rcx
        mov edx, ecx
        call module_header
        mov r12d, eax
        xor eax, eax
        test r12d, r12d
        je clink_LBB11_47
        mov ecx, 262144
        sub ecx, dword[nparts]
        cmp r12d, ecx
        ja clink_LBB11_47
        mov ecx, dword[r15 + 24]
        mov edx, 1048576
        sub edx, dword[nmap]
        cmp ecx, edx
        ja clink_LBB11_47
        mov dword[rbp - 80], ecx
        mov eax, dword[r15 + 40]
        cmp eax, 20
        push 56
        pop rcx
        push 20
        pop rdi
        cmove edi, ecx
        mov ebx, dword[r15]
        imul esi, r12d, 40
        lea rcx, [r14 + 6]
        xor edx, edx
        cmp eax, 20
        sete dl
        mov eax, dword[r14 + 4*rdx + 4]
        mov dword[rbp - 100], eax
        mov qword[r15 + 16], r13
        cmovne rcx, r14
        movzx eax, word[rcx]
        mov dword[machine], eax
        jne clink_LBB11_5
        mov byte[out_stride], 1
clink_LBB11_5:
        add esi, edi
        sub ebx, r14d
        mov r13, qword[rbp - 56]
        lea eax, [r13 + 7]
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
        mov dword[rbp - 48], edi
        mov edi, r13d
        mov edx, esi
        xor esi, esi
        mov dword[rbp - 76], edx
        call claim
        test eax, eax
        je clink_LBB11_8
        mov edx, dword[r15 + 40]
        mov qword[rbp - 64], r14
        mov r14d, dword[rbp - 80]
        imul edx, r14d
        add edx, dword[r15 + 36]
        mov edi, r13d
        mov esi, ebx
        call claim
        mov edx, r14d
        mov r14, qword[rbp - 64]
        test eax, eax
        mov eax, 0
        je clink_LBB11_47
        mov eax, dword[nmap]
        mov dword[r15 + 32], eax
        mov ecx, dword[nparts]
        mov dword[r15 + 28], ecx
        add eax, edx
        mov dword[nmap], eax
        mov eax, dword[rbp - 48]
        add rax, r14
        mov qword[rbp - 136], rax
        mov ecx, r12d
        push 1
        pop rax
        xor edx, edx
        mov qword[rbp - 120], rdx
        xor edx, edx
        mov qword[rbp - 112], rcx
clink_LBB11_12:
        cmp rdx, rcx
        je clink_LBB11_47
        mov qword[rbp - 144], rdx
        imul r12d, edx, 40
        add r12, qword[rbp - 136]
        mov rdi, r12
        push 8
        pop rsi
        call bounded
        mov dword[rbp - 84], eax
        test eax, eax
        je clink_LBB11_46
        cmp byte[r12], 47
        mov r14, r12
        jne clink_LBB11_20
        mov rcx, qword[rbp - 120]
        and ecx, -8
        add rcx, qword[rbp - 136]
        mov eax, eax
        xor esi, esi
        push 1
        pop rdx
clink_LBB11_16:
        cmp rax, rdx
        je clink_LBB11_19
        movzx edi, byte[rcx + rdx]
        lea r8d, [rdi - 58]
        cmp r8b, -10
        jb clink_LBB11_46
        imul esi, esi, 10
        add esi, edi
        add esi, -48
        inc rdx
        jmp clink_LBB11_16
clink_LBB11_19:
        mov rdi, r15
        lea rdx, [rbp - 84]
        call long_name
        mov r14, rax
        test rax, rax
        je clink_LBB11_46
clink_LBB11_20:
        mov r8d, dword[r12 + 36]
        mov eax, r8d
        not eax
        test eax, 15728640
        je clink_LBB11_46
        mov eax, dword[r12 + 28]
        mov qword[rbp - 128], rax
        movzx eax, word[r12 + 34]
        mov dword[rbp - 72], eax
        test eax, eax
        je clink_LBB11_22
        cmp dword[machine], 34404
        jne clink_LBB11_46
        test r8b, r8b
        js clink_LBB11_46
        cmp dword[r12 + 16], 0
        je clink_LBB11_46
        imul edx, dword[rbp - 72], 6
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 128]
        mov ebx, r8d
        call claim
        mov r8d, ebx
        mov dword[rbp - 48], 0
        test eax, eax
        jne clink_LBB11_27
        jmp clink_LBB11_46
clink_LBB11_22:
        mov eax, r8d
        and eax, 128
        mov dword[rbp - 48], eax
clink_LBB11_27:
        mov r13, qword[parts]
        mov eax, dword[nparts]
        lea ecx, [rax + 1]
        mov dword[nparts], ecx
        imul rbx, rax, 104
        mov qword[r13 + rbx + 24], r14
        mov eax, dword[rbp - 84]
        mov dword[r13 + rbx + 40], eax
        mov eax, r8d
        and eax, -16777217
        mov dword[r13 + rbx + 48], eax
        mov eax, dword[rbp - 100]
        mov dword[r13 + rbx + 64], eax
        mov eax, dword[r12 + 16]
        mov dword[rbp - 68], eax
        mov r14d, dword[r12 + 20]
        cmp dword[rbp - 48], 0
        je clink_LBB11_29
        test r14d, r14d
        je clink_LBB11_30
clink_LBB11_29:
        mov rdi, qword[rbp - 56]
        mov esi, r14d
        mov edx, dword[rbp - 68]
        mov dword[rbp - 96], r8d
        call claim
        mov r8d, dword[rbp - 96]
        test eax, eax
        je clink_LBB11_46
clink_LBB11_30:
        mov esi, dword[r12 + 24]
        movzx r10d, word[r12 + 32]
        test byte[r12 + 39], 1
        jne clink_LBB11_31
        mov r11d, esi
        test r10d, r10d
        jne clink_LBB11_39
        xor r10d, r10d
        mov byte[rbp - 41], 1
        mov r11d, esi
        jmp clink_LBB11_45
clink_LBB11_31:
        mov rax, qword[rbp - 56]
        sub eax, esi
        setb cl
        cmp r10d, 65535
        jne clink_LBB11_46
        cmp esi, dword[rbp - 76]
        jb clink_LBB11_46
        test cl, cl
        jne clink_LBB11_46
        cmp eax, 10
        jb clink_LBB11_46
        mov rax, qword[rbp - 64]
        mov r10d, dword[rax + rsi]
        cmp r10d, 65536
        jb clink_LBB11_46
        mov rax, qword[rbp - 64]
        cmp dword[rax + rsi + 4], 0
        jne clink_LBB11_46
        mov rax, qword[rbp - 64]
        cmp word[rax + rsi + 8], 0
        jne clink_LBB11_46
        dec r10d
        lea r11d, [rsi + 10]
clink_LBB11_39:
        cmp r11d, dword[rbp - 76]
        jb clink_LBB11_46
        mov rax, qword[rbp - 56]
        sub eax, r11d
        jb clink_LBB11_46
        cmp dword[rbp - 48], 0
        setne cl
        xor edx, edx
        push 10
        pop rdi
        div edi
        test r10d, r10d
        sete byte[rbp - 41]
        setne dl
        test cl, dl
        jne clink_LBB11_46
        cmp r10d, eax
        ja clink_LBB11_46
clink_LBB11_45:
        bt r8d, 24
        mov eax, r10d
        adc eax, 0
        imul edx, eax, 10
        mov rdi, qword[rbp - 56]
        mov r12, r14
        mov r14d, r10d
        mov qword[rbp - 96], rbx
        mov rbx, r13
        mov r13d, r11d
        call claim
        mov r10, qword[rbp - 96]
        test eax, eax
        je clink_LBB11_46
        mov edi, r14d
        mov r14, qword[rbp - 64]
        lea rax, [r14 + r12]
        mov esi, dword[rbp - 68]
        test esi, esi
        mov edx, 0
        cmove rax, rdx
        cmp dword[rbp - 48], 0
        mov dword[rbx + r10 + 68], esi
        lea rcx, [rbx + r10]
        cmovne rax, rdx
        mov qword[rcx], rax
        mov eax, r13d
        add rax, r14
        cmp byte[rbp - 41], 0
        cmovne rax, rdx
        mov qword[rbx + r10 + 8], rax
        mov dword[rbx + r10 + 80], edi
        mov rcx, qword[rbp - 128]
        lea rax, [rcx + r14]
        mov esi, dword[rbp - 72]
        test si, si
        cmove rax, rdx
        mov qword[rbx + r10 + 16], rax
        mov dword[rbx + r10 + 84], ecx
        mov dword[rbx + r10 + 88], esi
        mov eax, dword[r15 + 32]
        mov dword[rbx + r10 + 92], eax
        mov eax, dword[rbp - 80]
        mov dword[rbx + r10 + 96], eax
        mov rdx, qword[rbp - 144]
        inc rdx
        add qword[rbp - 120], 40
        push 1
        pop rax
        mov rcx, qword[rbp - 112]
        jmp clink_LBB11_12
clink_LBB11_8:
        xor eax, eax
        jmp clink_LBB11_47
clink_LBB11_46:
        xor eax, eax
        mov rcx, qword[rbp - 144]
        cmp rcx, qword[rbp - 112]
        setae al
clink_LBB11_47:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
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
        imul rcx, rsi, 104
        lea r9, [rdi + rcx]
        add r9, 80
        xor r10d, r10d
        xor r11d, r11d
clink_LBB12_17:
        mov ecx, dword[r9]
        cmp r11, rcx
        jae clink_LBB12_28
        cmp r8d, 34404
        sete r12b
        mov rbx, qword[r9 - 72]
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
function_symbol:
        push rbp
        mov rbp, rsp
        lea eax, [rsi - 2]
        mov cl, byte[rdi + rax]
        cmp cl, 2
        je clink_LBB37_3
        xor eax, eax
        cmp cl, 3
        jne clink_LBB37_4
        cmp dword[machine], 34404
        jne clink_LBB37_4
clink_LBB37_3:
        mov eax, esi
        movzx ecx, word[rdi + rax - 4]
        and ecx, 48
        xor eax, eax
        cmp cx, 32
        sete al
clink_LBB37_4:
        pop rbp
        ret
function_mark:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp dword[machine], 34404
        jne clink_LBB38_8
        add esi, -2
        cmp byte[rdi + rsi], 101
        jne clink_LBB38_8
        cmp byte[rdi], 46
        jne clink_LBB38_8
        cmp byte[rdi + 2], 102
        jne clink_LBB38_8
        cmp byte[rdi + 3], 0
        jne clink_LBB38_8
        movzx ecx, byte[rdi + 1]
        lea edx, [rcx - 98]
        cmp edx, 10
        ja clink_LBB38_8
        mov esi, 1033
        bt esi, edx
        jae clink_LBB38_8
        mov eax, ecx
clink_LBB38_8:
        pop rbp
        ret
set_section:
        push rbp
        mov rbp, rsp
        cmp byte[out_stride], 1
        jne clink_LBB39_2
        mov eax, esi
        shr eax, 16
        mov byte[rdi + 14], al
        mov eax, esi
        shr eax, 24
        mov byte[rdi + 15], al
clink_LBB39_2:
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
