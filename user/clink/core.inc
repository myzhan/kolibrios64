; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 312
        xor r12d, r12d
        mov ebx, 0
        test rdi, rdi
        je clink_LBB0_23
        push 1
        pop r15
        xor ebx, ebx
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
        jb clink_LBB0_300
        cmp r9, 4094
        jg clink_LBB0_300
        mov byte[r9 + rax], r8b
        inc r9
        jmp clink_LBB0_19
clink_LBB0_18:
        xor r10d, 1
clink_LBB0_19:
        mov r8b, byte[rdi + 1]
        inc rdi
        jmp clink_LBB0_9
clink_LBB0_20:
        test r10d, r10d
        jne clink_LBB0_300
        cmp r9, rdx
        je clink_LBB0_300
        mov byte[r9 + rax], 0
        inc r9
        mov qword[rcx + 8*rbx], rsi
        inc rbx
        mov rdx, r9
        jmp clink_LBB0_2
clink_LBB0_23:
        mov eax, dword[ndirs]
        mov qword[rbp - 112], rax
        lea rsi, [paths]
        push 1
        pop r15
        mov qword[rbp - 56], 0
        xor r14d, r14d
        xor edx, edx
clink_LBB0_24:
        mov edi, r12d
        cmp r14d, ebx
        jge clink_LBB0_56
        movsxd rcx, r14d
        mov r13, qword[rsi + 8*rcx]
        test edx, edx
        je clink_LBB0_27
        inc r12d
        mov qword[rsi + 8*rdi], r13
        mov edx, r15d
        jmp clink_LBB0_44
clink_LBB0_27:
        mov qword[rbp - 80], rdi
        mov rdi, r13
        lea rsi, [clink_L_str]
        call same
        test eax, eax
        je clink_LBB0_29
        mov edx, r15d
        jmp clink_LBB0_43
clink_LBB0_29:
        mov rdi, r13
        lea rsi, [clink_L_str_1]
        call same
        test eax, eax
        je clink_LBB0_31
        mov byte[strict], 1
        jmp clink_LBB0_42
clink_LBB0_31:
        mov rdi, r13
        lea rsi, [clink_L_str_2]
        call same
        test eax, eax
        jne clink_LBB0_59
        mov rdi, r13
        lea rsi, [clink_L_str_3]
        call same
        test eax, eax
        jne clink_LBB0_59
        mov rdi, r13
        lea rsi, [clink_L_str_4]
        call same
        test eax, eax
        jne clink_LBB0_59
        cmp byte[r13], 45
        jne clink_LBB0_38
        movzx edx, byte[r13 + 1]
        mov ecx, edx
        or ecx, 32
        cmp ecx, 108
        jne clink_LBB0_38
        cmp byte[r13 + 2], 0
        lea rsi, [paths]
        je clink_LBB0_45
        add r13, 2
        mov rdi, qword[rbp - 80]
        jmp clink_LBB0_47
clink_LBB0_38:
        mov rdi, r13
        lea rsi, [clink_L_str_5]
        call same
        test eax, eax
        jne clink_LBB0_41
        mov rdi, r13
        lea rsi, [clink_L_str_6]
        call same
        test eax, eax
        jne clink_LBB0_41
        mov rdi, r13
        lea rsi, [clink_L_str_7]
        call same
        test eax, eax
        je clink_LBB0_51
clink_LBB0_41:
        mov byte[verbose], 1
clink_LBB0_42:
        xor edx, edx
clink_LBB0_43:
        lea rsi, [paths]
clink_LBB0_44:
        inc r14d
        jmp clink_LBB0_24
clink_LBB0_45:
        inc r14d
        cmp r14d, ebx
        mov rdi, qword[rbp - 80]
        je clink_LBB0_300
        movsxd rcx, r14d
        mov r13, qword[rsi + 8*rcx]
clink_LBB0_47:
        cmp dl, 76
        jne clink_LBB0_49
        mov rcx, qword[rbp - 112]
        mov edx, ecx
        inc ecx
        mov dword[ndirs], ecx
        lea rdi, [dirs]
        mov qword[rdi + 8*rdx], r13
        xor edx, edx
        mov qword[rbp - 112], rcx
        jmp clink_LBB0_44
clink_LBB0_49:
        lea rcx, [tool_main.library_arg]
        mov byte[rdi + rcx], 1
        inc r12d
        mov qword[rsi + 8*rdi], r13
clink_LBB0_50:
        xor edx, edx
        jmp clink_LBB0_44
clink_LBB0_51:
        mov rdi, r13
        lea rsi, [clink_L_str_8]
        call same
        test eax, eax
        je clink_LBB0_55
        inc r14d
        cmp r14d, ebx
        lea rsi, [paths]
        je clink_LBB0_300
        cmp qword[rbp - 56], 0
        jne clink_LBB0_300
        movsxd rcx, r14d
        mov rcx, qword[rsi + 8*rcx]
        mov qword[rbp - 56], rcx
        jmp clink_LBB0_50
clink_LBB0_55:
        inc r12d
        lea rsi, [paths]
        mov rax, qword[rbp - 80]
        mov qword[rsi + 8*rax], r13
        jmp clink_LBB0_50
clink_LBB0_56:
        test r12d, r12d
        je clink_LBB0_59
        mov qword[rbp - 80], rdi
        mov rax, qword[rbp - 56]
        test rax, rax
        lea r13, [clink_L_str_9]
        cmovne r13, rax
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
        movq xmm0, qword[result]
        movq xmm1, qword[inputs]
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
        je clink_LBB0_61
        lea rdi, [clink_L_str_10]
        call print
        jmp clink_LBB0_300
clink_LBB0_59:
        call usage
clink_LBB0_60:
        xor r15d, r15d
        jmp clink_LBB0_300
clink_LBB0_61:
        xor edx, edx
        mov qword[rbp - 248], r13
clink_LBB0_62:
        cmp rdx, qword[rbp - 80]
        lea rax, [paths]
        je clink_LBB0_225
        lea rcx, [tool_main.library_arg]
        cmp byte[rdx + rcx], 0
        mov qword[rbp - 120], rdx
        mov r14, qword[rax + 8*rdx]
        je clink_LBB0_70
        mov al, byte[r14]
        xor edi, edi
        mov byte[rbp - 56], al
        cmp al, 58
        sete dil
        add rdi, r14
        mov r15, rdi
        call length
        mov qword[rbp - 48], rax
        test eax, eax
        je clink_LBB0_298
        mov eax, dword[rbp - 48]
        xor ecx, ecx
clink_LBB0_66:
        cmp rax, rcx
        je clink_LBB0_142
        movzx edx, byte[r15 + rcx]
        add edx, -47
        cmp edx, 45
        ja clink_LBB0_69
        mov rsi, 35184372090881
        bt rsi, rdx
        jb clink_LBB0_298
clink_LBB0_69:
        inc rcx
        jmp clink_LBB0_66
clink_LBB0_70:
        test r14, r14
        je clink_LBB0_298
clink_LBB0_71:
        mov rdi, qword[rbp - 248]
        lea rsi, [same_path.src]
        call normalize
        test eax, eax
        je clink_LBB0_298
        mov rdi, r14
        lea rsi, [same_path.dst]
        call normalize
        test eax, eax
        je clink_LBB0_298
        lea rdi, [same_path.src]
        lea rsi, [same_path.dst]
        call same
        test eax, eax
        jne clink_LBB0_298
        lea rax, [tool_main.library_arg]
        mov rcx, qword[rbp - 120]
        mov bl, byte[rcx + rax]
        push 34
        pop rdi
        mov qword[rbp - 112], r14
        mov rsi, r14
        lea rdx, [rbp - 304]
        push 40
        pop rcx
        call clink_mutate
        test rax, rax
        jne clink_LBB0_298
        test byte[rbp - 304], 16
        jne clink_LBB0_298
        mov r12, qword[rbp - 272]
        cmp r12, 8
        jb clink_LBB0_298
        mov ecx, dword[in_used]
        mov eax, 67108864
        sub eax, ecx
        cmp r12, rax
        ja clink_LBB0_298
        mov rsi, rcx
        add rsi, qword[inputs]
        mov rdi, qword[rbp - 112]
        mov qword[rbp - 56], rsi
        mov rdx, r12
        call load_bounded
        cmp rax, r12
        jne clink_LBB0_298
        add dword[in_used], r12d
        mov rdi, qword[rbp - 56]
        lea rsi, [clink_L_str_19]
        push 8
        pop rdx
        call equal_bytes
        test eax, eax
        je clink_LBB0_158
        mov rax, qword[members]
        mov qword[rbp - 72], rax
        test rax, rax
        jne clink_LBB0_84
        mov edi, 98304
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
        mov qword[library+8], rax
        mov rcx, qword[members]
        movq xmm0, qword[labels]
        mov qword[rbp - 72], rcx
        movq xmm1, rcx
        punpcklqdq xmm1, xmm0
        movdqa xmm0, dqword[symbols]
        pxor xmm2, xmm2
        pcmpeqd xmm0, xmm2
        pcmpeqd xmm1, xmm2
        movdqa xmm2, xmm1
        shufps xmm2, xmm0, 221
        shufps xmm1, xmm0, 136
        andps xmm1, xmm2
        movmskps ecx, xmm1
        test ecx, ecx
        jne clink_LBB0_298
        cmp qword[library], 0
        je clink_LBB0_298
        test rax, rax
        je clink_LBB0_298
clink_LBB0_84:
        call track_modules
        test eax, eax
        je clink_LBB0_298
        mov qword[rbp - 160], 0
        push 8
        pop rax
        mov edi, eax
        push 4
        pop rax
        mov dword[rbp - 136], eax
        mov dword[rbp - 144], 0
        mov dword[rbp - 88], 0
        xor r14d, r14d
        mov qword[rbp - 176], 0
        mov qword[rbp - 64], 0
        mov qword[rbp - 96], 0
        mov qword[rbp - 152], r12
clink_LBB0_86:
        mov ebx, r12d
        mov eax, r14d
        sub ebx, edi
        mov qword[rbp - 128], rax
        jbe clink_LBB0_165
        cmp ebx, 60
        jb clink_LBB0_298
        mov r13d, edi
        add r13, qword[rbp - 56]
        cmp byte[r13 + 58], 96
        jne clink_LBB0_298
        cmp byte[r13 + 59], 10
        jne clink_LBB0_298
        mov r15, rdi
        lea rdi, [r13 + 48]
        push 10
        pop rsi
        lea rdx, [rbp - 204]
        call decimal
        test eax, eax
        je clink_LBB0_298
        mov r9d, dword[rbp - 204]
        mov r8d, r9d
        and r8d, 1
        lea eax, [r8 + r9]
        add ebx, -60
        cmp eax, ebx
        ja clink_LBB0_298
        mov rdi, r15
        mov qword[rbp - 48], r14
        lea rdx, [r13 + 60]
        push 17
        pop rax
        mov r14d, eax
        push 16
        pop r12
clink_LBB0_93:
        test r12, r12
        je clink_LBB0_298
        dec r12
        mov eax, r12d
        mov bl, byte[r13 + rax]
        dec r14d
        cmp bl, 32
        je clink_LBB0_93
        cmp r14d, 7
        je clink_LBB0_103
        cmp r14d, 2
        je clink_LBB0_99
        cmp r14d, 1
        jne clink_LBB0_106
        cmp byte[r13], 47
        je clink_LBB0_104
        jmp clink_LBB0_106
clink_LBB0_99:
        cmp byte[r13], 47
        jne clink_LBB0_106
        cmp byte[r13 + 1], 47
        jne clink_LBB0_106
        cmp qword[rbp - 176], 0
        jne clink_LBB0_298
        mov eax, r9d
        mov qword[rbp - 160], rax
        mov qword[rbp - 176], rdx
        cmp dword[rbp - 48], 0
        mov eax, 0
        mov qword[rbp - 48], rax
        jne clink_LBB0_298
        jmp clink_LBB0_141
clink_LBB0_103:
        mov rdi, r13
        lea rsi, [clink_L_str_21]
        mov qword[rbp - 168], rdx
        push 7
        pop rdx
        mov qword[rbp - 104], r8
        mov qword[rbp - 224], r9
        call equal_bytes
        mov rdx, qword[rbp - 168]
        mov r9, qword[rbp - 224]
        mov r8, qword[rbp - 104]
        mov rdi, r15
        test eax, eax
        je clink_LBB0_106
clink_LBB0_104:
        cmp edi, 8
        jne clink_LBB0_120
        cmp r12, 6
        push 8
        pop rax
        mov ecx, dword[rbp - 136]
        cmove ecx, eax
        mov dword[rbp - 136], ecx
        mov dword[rbp - 88], r9d
        mov qword[rbp - 96], rdx
        jmp clink_LBB0_141
clink_LBB0_106:
        cmp dword[rbp - 48], 4096
        je clink_LBB0_298
        cmp byte[r13], 47
        jne clink_LBB0_119
        inc r13
        mov rdi, r13
        mov esi, r12d
        lea rdx, [rbp - 256]
        mov rbx, r8
        mov r14, r9
        call decimal
        test eax, eax
        mov rdx, qword[rbp - 160]
        je clink_LBB0_298
        mov r13d, dword[rbp - 256]
        cmp edx, r13d
        jbe clink_LBB0_298
        mov r9, r14
        mov r8, rbx
        mov rdi, r15
        test r13, r13
        je clink_LBB0_113
        lea eax, [r13 - 1]
        mov rcx, qword[rbp - 176]
        movzx eax, byte[rcx + rax]
        cmp eax, 10
        je clink_LBB0_113
        test eax, eax
        jne clink_LBB0_298
clink_LBB0_113:
        mov ecx, r13d
        add r13, qword[rbp - 176]
        mov eax, edx
        sub eax, ecx
        xor r14d, r14d
clink_LBB0_114:
        cmp rax, r14
        je clink_LBB0_298
        mov cl, byte[r13 + r14]
        test cl, cl
        je clink_LBB0_127
        cmp cl, 10
        je clink_LBB0_128
        cmp r14, 255
        ja clink_LBB0_128
        inc r14
        jmp clink_LBB0_114
clink_LBB0_119:
        cmp bl, 47
        cmove r14d, r12d
        jmp clink_LBB0_133
clink_LBB0_120:
        cmp qword[rbp - 96], 0
        je clink_LBB0_298
        cmp dword[rbp - 136], 4
        jne clink_LBB0_298
        cmp qword[rbp - 64], 0
        jne clink_LBB0_298
        cmp qword[rbp - 176], 0
        jne clink_LBB0_298
        cmp dword[rbp - 48], 0
        jne clink_LBB0_298
        test r12, r12
        jne clink_LBB0_298
        mov qword[rbp - 48], 0
        push 4
        pop rax
        mov dword[rbp - 136], eax
        mov dword[rbp - 144], r9d
        mov qword[rbp - 176], 0
        mov qword[rbp - 64], rdx
        jmp clink_LBB0_141
clink_LBB0_127:
        cmp r14, 255
        ja clink_LBB0_298
        jmp clink_LBB0_133
clink_LBB0_128:
        cmp r14, 255
        ja clink_LBB0_298
        cmp cl, 10
        jne clink_LBB0_133
        test r14, r14
        je clink_LBB0_298
        cmp byte[r13 + r14 - 1], 47
        jne clink_LBB0_298
        dec r14
clink_LBB0_133:
        test r14d, r14d
        je clink_LBB0_298
        mov eax, r14d
        xor ecx, ecx
clink_LBB0_135:
        cmp rax, rcx
        je clink_LBB0_140
        mov dl, byte[r13 + rcx]
        cmp dl, 32
        jb clink_LBB0_298
        movzx edx, dl
        add edx, -47
        cmp edx, 45
        ja clink_LBB0_139
        mov rsi, 35184372090881
        bt rsi, rdx
        jb clink_LBB0_298
clink_LBB0_139:
        inc rcx
        jmp clink_LBB0_135
clink_LBB0_140:
        mov rax, qword[rbp - 48]
        inc eax
        mov qword[rbp - 48], rax
        imul rax, qword[rbp - 128], 24
        mov rcx, qword[rbp - 72]
        mov qword[rcx + rax], r13
        mov dword[rcx + rax + 8], r14d
        mov dword[rcx + rax + 12], edi
        mov dword[rcx + rax + 16], r9d
        and dword[rcx + rax + 20], 0
clink_LBB0_141:
        add edi, r9d
        add edi, r8d
        add edi, 60
        mov r14, qword[rbp - 48]
        mov r12, qword[rbp - 152]
        jmp clink_LBB0_86
clink_LBB0_142:
        xor eax, eax
        cmp byte[rbp - 56], 58
        setne al
        lea eax, [rax + 4*rax]
        mov rcx, qword[rbp - 48]
        add eax, ecx
        add eax, 2
        mov qword[rbp - 112], rax
        xor ebx, ebx
        mov r14d, dword[ndirs]
clink_LBB0_143:
        cmp ebx, r14d
        ja clink_LBB0_298
        lea r13, [clink_L_str_17]
        je clink_LBB0_146
        mov eax, ebx
        lea rcx, [dirs]
        mov r13, qword[rcx + 8*rax]
clink_LBB0_146:
        mov rdi, r13
        call length
        mov r12d, eax
        mov rax, qword[rbp - 112]
        add eax, r12d
        cmp eax, 4096
        ja clink_LBB0_157
        lea r14, [find_library.path]
        mov rdi, r14
        mov rsi, r13
        mov edx, r12d
        call copy_bytes
        test r12d, r12d
        je clink_LBB0_150
        lea eax, [r12 - 1]
        cmp byte[r13 + rax], 47
        je clink_LBB0_151
        mov eax, r12d
        inc r12d
        mov byte[rax + r14], 47
        jmp clink_LBB0_151
clink_LBB0_150:
        xor r12d, r12d
clink_LBB0_151:
        cmp byte[rbp - 56], 58
        je clink_LBB0_153
        mov edi, r12d
        add rdi, r14
        lea rsi, [clink_L_str_18]
        push 3
        pop rdx
        call copy_bytes
        add r12d, 3
clink_LBB0_153:
        mov edi, r12d
        add rdi, r14
        mov rsi, r15
        mov r13, qword[rbp - 48]
        mov edx, r13d
        call copy_bytes
        add r12d, r13d
        cmp byte[rbp - 56], 58
        je clink_LBB0_155
        lea eax, [r12 + 1]
        mov ecx, r12d
        mov byte[rcx + r14], 46
        add r12d, 2
        mov byte[rax + r14], 97
clink_LBB0_155:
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
        jne clink_LBB0_157
        test byte[rbp - 304], 16
        je clink_LBB0_164
clink_LBB0_157:
        inc ebx
        jmp clink_LBB0_143
clink_LBB0_158:
        test bl, bl
        jne clink_LBB0_298
        mov ebx, dword[module_count]
        cmp ebx, 256
        je clink_LBB0_298
        imul rdi, rbx, 48
        lea rax, [mods]
        add rdi, rax
        mov rsi, qword[rbp - 112]
        mov rdx, qword[rbp - 56]
        mov ecx, r12d
        call read_module
        test eax, eax
        je clink_LBB0_298
        inc ebx
        mov dword[module_count], ebx
        cmp byte[verbose], 1
        jne clink_LBB0_163
        lea rdi, [clink_L_str_20]
        call print
        mov rdi, qword[rbp - 112]
        call print
        lea rdi, [clink_L_str_12]
        call print
clink_LBB0_163:
        mov rdx, qword[rbp - 120]
        inc rdx
        jmp clink_LBB0_62
clink_LBB0_164:
        lea r14, [find_library.path]
        jmp clink_LBB0_71
clink_LBB0_165:
        cmp qword[rbp - 96], 0
        je clink_LBB0_188
        mov qword[rbp - 48], r14
        mov r14d, dword[rbp - 88]
        sub r14d, dword[rbp - 136]
        jb clink_LBB0_298
        mov rdi, qword[rbp - 96]
        mov esi, dword[rbp - 136]
        call directory_word
        mov qword[rbp - 104], rax
        cmp eax, 1048576
        ja clink_LBB0_298
        mov eax, r14d
        xor edx, edx
        div dword[rbp - 136]
        cmp dword[rbp - 104], eax
        ja clink_LBB0_298
        mov rdi, qword[rbp - 104]
        call table_mask
        mov dword[library+16], eax
        and dword[library+20], 0
        xor ecx, ecx
        mov rdx, qword[library+8]
        mov r12, qword[rbp - 48]
clink_LBB0_170:
        cmp ecx, eax
        ja clink_LBB0_172
        mov eax, ecx
        and dword[rdx + 4*rax], 0
        inc ecx
        mov eax, dword[library+16]
        jmp clink_LBB0_170
clink_LBB0_172:
        mov rcx, qword[rbp - 104]
        lea r15d, [rcx + 1]
        mov eax, dword[rbp - 136]
        imul r15d, eax
        mov eax, eax
        mov qword[rbp - 160], rax
        mov eax, ecx
        mov qword[rbp - 152], rax
        xor edi, edi
clink_LBB0_173:
        mov r14d, r15d
        cmp rdi, qword[rbp - 152]
        je clink_LBB0_189
        inc rdi
        mov qword[rbp - 176], rdi
        imul rdi, qword[rbp - 160]
        add rdi, qword[rbp - 96]
        mov esi, dword[rbp - 136]
        call directory_word
        xor ecx, ecx
        mov edx, r12d
        mov r8, qword[rbp - 72]
clink_LBB0_175:
        cmp ecx, edx
        jae clink_LBB0_179
        lea esi, [rcx + rdx]
        shr esi, 1
        imul rdi, rsi, 24
        cmp dword[r8 + rdi + 12], eax
        jb clink_LBB0_178
        mov edx, esi
        jmp clink_LBB0_175
clink_LBB0_178:
        inc esi
        mov ecx, esi
        jmp clink_LBB0_175
clink_LBB0_179:
        xor ebx, ebx
        cmp ecx, r12d
        jae clink_LBB0_181
        mov edx, ecx
        imul rdx, rdx, 24
        inc ecx
        cmp dword[r8 + rdx + 12], eax
        mov eax, 0
        cmovne ecx, eax
        mov ebx, ecx
clink_LBB0_181:
        add r14, qword[rbp - 96]
        mov r13d, dword[rbp - 88]
        sub r13d, r15d
        mov rdi, r14
        mov esi, r13d
        call bounded
        test ebx, ebx
        je clink_LBB0_298
        mov r12d, eax
        cmp eax, r13d
        je clink_LBB0_298
        lea eax, [r12 - 4096]
        cmp eax, -4095
        jb clink_LBB0_298
        lea rdi, [library]
        mov rsi, r14
        mov edx, r12d
        push 1
        pop rcx
        call lookup
        test rax, rax
        je clink_LBB0_298
        cmp dword[rax + 12], 0
        jne clink_LBB0_187
        mov dword[rax + 12], ebx
clink_LBB0_187:
        add r15d, r12d
        inc r15d
        mov r12, qword[rbp - 48]
        mov rdi, qword[rbp - 176]
        jmp clink_LBB0_173
clink_LBB0_188:
        cmp r12, 8
        je clink_LBB0_163
        jmp clink_LBB0_297
clink_LBB0_189:
        cmp dword[rbp - 88], r15d
        je clink_LBB0_192
        inc r15d
        cmp r15d, dword[rbp - 88]
        jne clink_LBB0_298
        mov rax, qword[rbp - 96]
        cmp byte[rax + r14], 0
        jne clink_LBB0_298
clink_LBB0_192:
        cmp qword[rbp - 64], 0
        je clink_LBB0_212
        mov rax, qword[rbp - 104]
        add eax, eax
        mov rcx, qword[rbp - 48]
        lea eax, [rax + 4*rcx]
        add eax, 8
        cmp dword[rbp - 144], eax
        jb clink_LBB0_298
        mov r8, rax
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        cmp dword[rcx], eax
        jne clink_LBB0_298
        mov rax, qword[rbp - 48]
        lea eax, [4*rax]
        mov eax, eax
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 104]
        cmp dword[rcx + rax + 4], edx
        jne clink_LBB0_298
        add qword[rbp - 72], 12
        mov rcx, qword[rbp - 128]
        lea rcx, [4*rcx + 4]
        xor edx, edx
clink_LBB0_197:
        lea rsi, [rdx + 4]
        cmp rcx, rsi
        je clink_LBB0_199
        and edx, -4
        mov rdi, qword[rbp - 64]
        mov edi, dword[rdi + rdx + 4]
        mov rdx, rsi
        mov rsi, qword[rbp - 72]
        cmp edi, dword[rsi]
        lea rsi, [rsi + 24]
        mov qword[rbp - 72], rsi
        je clink_LBB0_197
        jmp clink_LBB0_298
clink_LBB0_199:
        mov rcx, qword[rbp - 64]
        add rax, rcx
        add rax, 8
        mov qword[rbp - 96], rax
        xor ecx, ecx
clink_LBB0_200:
        mov r14d, r8d
        cmp qword[rbp - 152], rcx
        je clink_LBB0_209
        mov rax, qword[rbp - 96]
        mov qword[rbp - 72], rcx
        movzx ebx, word[rax + 2*rcx]
        add r14, qword[rbp - 64]
        mov r13d, dword[rbp - 144]
        mov r15, r8
        sub r13d, r8d
        mov rdi, r14
        mov esi, r13d
        call bounded
        test ebx, ebx
        je clink_LBB0_298
        cmp dword[rbp - 48], ebx
        jb clink_LBB0_298
        mov r12d, eax
        cmp eax, r13d
        je clink_LBB0_298
        lea eax, [r12 - 4096]
        cmp eax, -4095
        jb clink_LBB0_298
        lea rdi, [library]
        mov rsi, r14
        mov edx, r12d
        xor ecx, ecx
        call lookup
        test rax, rax
        je clink_LBB0_298
        mov rcx, qword[rbp - 104]
        cmp dword[library+20], ecx
        jne clink_LBB0_208
        cmp dword[rax + 12], ebx
        jne clink_LBB0_298
clink_LBB0_208:
        lea r8d, [r15 + r12]
        inc r8d
        mov rcx, qword[rbp - 72]
        inc rcx
        jmp clink_LBB0_200
clink_LBB0_209:
        cmp dword[rbp - 144], r8d
        je clink_LBB0_212
        mov rax, r8
        inc eax
        cmp eax, dword[rbp - 144]
        jne clink_LBB0_298
        mov rax, qword[rbp - 64]
        cmp byte[rax + r14], 0
        jne clink_LBB0_298
clink_LBB0_212:
        add qword[rbp - 56], 60
        push 12
        pop rbx
        xor r15d, r15d
clink_LBB0_213:
        mov eax, dword[symbols+20]
        cmp r15, rax
        jae clink_LBB0_163
        mov r14, qword[symbols]
        cmp dword[r14 + rbx], 0
        je clink_LBB0_216
clink_LBB0_215:
        inc r15
        add rbx, 16
        jmp clink_LBB0_213
clink_LBB0_216:
        mov rsi, qword[r14 + rbx - 12]
        mov edx, dword[r14 + rbx - 4]
        lea rdi, [library]
        xor ecx, ecx
        call lookup
        test rax, rax
        je clink_LBB0_215
        mov qword[rbp - 48], r14
        mov qword[rbp - 96], r15
        mov r13, qword[members]
        mov eax, dword[rax + 12]
        imul r14, rax, 24
        mov rdi, qword[rbp - 112]
        call length
        cmp dword[r13 + r14 - 4], 0
        jne clink_LBB0_298
        mov r15d, dword[module_count]
        cmp r15d, 256
        je clink_LBB0_298
        mov r12d, eax
        add r13, r14
        mov eax, dword[r13 - 16]
        add eax, r12d
        add eax, -4094
        cmp eax, -4097
        jb clink_LBB0_298
        mov dword[r13 - 4], 1
        mov r14, r15
        shl r14, 12
        add r14, qword[labels]
        mov rdi, r14
        mov rsi, qword[rbp - 112]
        mov edx, r12d
        call copy_bytes
        mov qword[rbp - 72], r15
        mov r15, rbx
        lea ebx, [r12 + 1]
        mov eax, r12d
        mov byte[rax + r14], 40
        lea rdi, [rbx + r14]
        mov rsi, qword[r13 - 24]
        mov edx, dword[r13 - 16]
        call copy_bytes
        add ebx, dword[r13 - 16]
        mov byte[rbx + r14], 41
        mov rbx, r15
        mov r15, qword[rbp - 72]
        mov eax, dword[r13 - 16]
        add eax, r12d
        add eax, 2
        mov byte[rax + r14], 0
        imul rdi, r15, 48
        lea rax, [mods]
        add rdi, rax
        mov edx, dword[r13 - 12]
        mov ecx, dword[r13 - 8]
        add rdx, qword[rbp - 56]
        mov rsi, r14
        call read_module
        test eax, eax
        je clink_LBB0_298
        inc r15d
        mov dword[module_count], r15d
        call track_modules
        test eax, eax
        je clink_LBB0_298
        mov rax, qword[rbp - 48]
        cmp dword[rax + rbx], 0
        je clink_LBB0_298
        cmp byte[verbose], 1
        mov r15, qword[rbp - 96]
        jne clink_LBB0_215
        lea rdi, [clink_L_str_23]
        call print
        mov rdi, r14
        call print
        lea rdi, [clink_L_str_12]
        call print
        jmp clink_LBB0_215
clink_LBB0_225:
        mov eax, dword[module_count]
        mov qword[rbp - 112], rax
        test rax, rax
        je clink_LBB0_359
        mov r14d, dword[nmap]
        mov edi, r14d
        call table_mask
        mov dword[symbol_mask], eax
        mov edi, dword[nparts]
        call table_mask
        mov dword[part_mask], eax
        shl r14d, 2
        mov edi, r14d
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
        mov qword[by_name], rax
        mov rcx, qword[mapping]
        mov rsi, qword[groups]
        mov rdx, qword[buckets]
        movq xmm0, qword[weak_state]
        mov qword[rbp - 176], rcx
        movq xmm1, rcx
        punpcklqdq xmm1, xmm0
        mov qword[rbp - 136], rdx
        movq xmm0, rdx
        mov qword[rbp - 72], rsi
        movq xmm2, rsi
        punpcklqdq xmm2, xmm0
        mov rcx, qword[comdats]
        mov qword[rbp - 56], rcx
        test rcx, rcx
        setne sil
        mov qword[rbp - 96], rax
        test rax, rax
        setne cl
        pxor xmm0, xmm0
        pcmpeqd xmm2, xmm0
        pcmpeqd xmm1, xmm0
        movdqa xmm0, xmm1
        shufps xmm0, xmm2, 221
        shufps xmm1, xmm2, 136
        andps xmm1, xmm0
        movmskps edx, xmm1
        test edx, edx
        sete dl
        and cl, sil
        and cl, dl
        cmp cl, 1
        jne clink_LBB0_359
        mov rax, qword[parts]
        mov qword[rbp - 80], rax
        xor ecx, ecx
        lea rsi, [nparts]
        mov rax, qword[rbp - 112]
clink_LBB0_228:
        cmp rcx, rax
        je clink_LBB0_253
        imul r14, rcx, 48
        inc rcx
        mov qword[rbp - 48], rcx
        cmp rcx, rax
        lea rdx, [mods]
        lea rax, [r14 + rdx + 76]
        mov rcx, rax
        cmove rcx, rsi
        mov r13d, dword[rcx]
        add r14, rdx
        sub r13d, dword[rax - 48]
        xor ebx, ebx
clink_LBB0_230:
        mov edx, dword[r14 + 24]
        sub edx, ebx
        jbe clink_LBB0_252
        mov ecx, dword[r14 + 40]
        mov esi, ecx
        imul esi, ebx
        add rsi, qword[r14]
        cmp rcx, 20
        jne clink_LBB0_233
        mov eax, dword[rsi + 12]
        jmp clink_LBB0_234
clink_LBB0_233:
        movzx edi, word[rsi + 12]
        lea eax, [rdi - 65536]
        cmp edi, 65534
        cmovb eax, edi
clink_LBB0_234:
        lea edi, [rcx - 1]
        movzx edi, byte[rdi + rsi]
        cmp edx, edi
        jbe clink_LBB0_359
        add ebx, edi
        inc ebx
        lea edx, [rax - 1]
        cmp edx, r13d
        jae clink_LBB0_230
        mov edx, dword[r14 + 28]
        imul r8, rdx, 88
        add r8, qword[rbp - 80]
        mov r9d, eax
        imul r9, r9, 88
        lea r15, [r8 + r9]
        test byte[r9 + r8 - 47], 16
        je clink_LBB0_230
        lea r8d, [rcx - 2]
        mov r8b, byte[rsi + r8]
        cmp r8b, 3
        jne clink_LBB0_248
        cmp dil, 1
        jne clink_LBB0_248
        movzx edi, byte[rsi + rcx + 14]
        test edi, edi
        je clink_LBB0_230
        cmp dil, 7
        ja clink_LBB0_359
        cmp dword[r15 - 44], 0
        jne clink_LBB0_359
        mov dword[r15 - 44], edi
        cmp edi, 5
        jne clink_LBB0_230
        movzx edi, word[rsi + rcx + 12]
        cmp rcx, 20
        jne clink_LBB0_245
        movzx ecx, word[rsi + rcx + 16]
        shl ecx, 16
        or ecx, edi
        mov edi, ecx
clink_LBB0_245:
        lea ecx, [rdi - 1]
        cmp ecx, r13d
        jae clink_LBB0_359
        cmp edi, eax
        je clink_LBB0_359
        lea eax, [rdx + rdi]
        dec eax
        mov dword[r15 - 40], eax
        jmp clink_LBB0_230
clink_LBB0_248:
        cmp r8b, 2
        jne clink_LBB0_230
        cmp qword[r15 - 64], 0
        jne clink_LBB0_230
        lea r12, [r15 - 52]
        mov rdi, r14
        mov rdx, r12
        call input_name
        mov qword[r15 - 64], rax
        test rax, rax
        je clink_LBB0_359
        cmp dword[r12], 0
        jne clink_LBB0_230
        jmp clink_LBB0_359
clink_LBB0_252:
        mov rax, qword[rbp - 112]
        lea rsi, [nparts]
        mov rcx, qword[rbp - 48]
        jmp clink_LBB0_228
clink_LBB0_253:
        mov eax, dword[part_mask]
        mov dword[rbp - 48], eax
        xor edx, edx
clink_LBB0_254:
        mov eax, dword[nparts]
        cmp rdx, rax
        jae clink_LBB0_287
        imul rcx, rdx, 88
        mov rax, qword[rbp - 80]
        test byte[rax + rcx + 41], 16
        je clink_LBB0_286
        add rcx, qword[rbp - 80]
        mov eax, dword[rcx + 44]
        cmp eax, 5
        je clink_LBB0_286
        mov qword[rbp - 88], rcx
        mov qword[rbp - 64], rdx
        mov dword[rbp - 128], eax
        test eax, eax
        je clink_LBB0_359
        mov rax, qword[rbp - 88]
        mov rax, qword[rax + 24]
        mov qword[rbp - 120], rax
        test rax, rax
        je clink_LBB0_359
        mov rax, qword[rbp - 88]
        mov r12d, dword[rax + 36]
        mov rdi, qword[rbp - 120]
        mov esi, r12d
        call name_hash
        mov r13d, eax
clink_LBB0_260:
        mov r14d, r13d
        and r14d, dword[rbp - 48]
        mov rax, qword[rbp - 56]
        mov ebx, dword[rax + 4*r14]
        test ebx, ebx
        je clink_LBB0_264
        lea eax, [rbx - 1]
        imul r15, rax, 88
        mov rax, qword[rbp - 80]
        cmp dword[rax + r15 + 36], r12d
        jne clink_LBB0_263
        add r15, qword[rbp - 80]
        mov rsi, qword[r15 + 24]
        mov rdi, qword[rbp - 120]
        mov edx, r12d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_266
clink_LBB0_263:
        inc r13d
        jmp clink_LBB0_260
clink_LBB0_264:
        mov rdx, qword[rbp - 64]
        lea eax, [rdx + 1]
clink_LBB0_265:
        mov rcx, qword[rbp - 56]
        mov dword[rcx + 4*r14], eax
        jmp clink_LBB0_286
clink_LBB0_266:
        cmp dword[rbp - 128], 1
        je clink_LBB0_359
        mov eax, dword[rbp - 128]
        cmp dword[r15 + 44], eax
        jne clink_LBB0_359
        mov eax, dword[rbp - 128]
        cmp eax, 7
        je clink_LBB0_284
        cmp eax, 4
        je clink_LBB0_273
        cmp eax, 6
        je clink_LBB0_282
        cmp eax, 3
        jne clink_LBB0_285
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 60]
        cmp eax, dword[r15 + 60]
        jne clink_LBB0_359
        jmp clink_LBB0_285
clink_LBB0_273:
        mov rax, qword[rbp - 88]
        mov edx, dword[rax + 60]
        cmp edx, dword[r15 + 60]
        jne clink_LBB0_359
        mov rax, qword[rbp - 88]
        mov r14d, dword[rax + 72]
        cmp r14d, dword[r15 + 72]
        jne clink_LBB0_359
        mov rax, qword[rbp - 88]
        mov rdi, qword[rax]
        test rdi, rdi
        setne al
        mov rsi, qword[r15]
        test rsi, rsi
        sete cl
        cmp al, cl
        je clink_LBB0_359
        test rdi, rdi
        je clink_LBB0_278
        call equal_bytes
        test eax, eax
        je clink_LBB0_359
clink_LBB0_278:
        imul rax, r14, 10
        add rax, 10
        xor ecx, ecx
clink_LBB0_279:
        lea rdx, [rcx + 10]
        cmp rax, rdx
        je clink_LBB0_285
        mov rsi, qword[rbp - 88]
        mov rsi, qword[rsi + 8]
        and ecx, -2
        mov rdi, qword[r15 + 8]
        mov r8d, dword[rsi + rcx]
        cmp r8d, dword[rdi + rcx]
        jne clink_LBB0_359
        movzx esi, word[rsi + rcx + 8]
        cmp si, word[rdi + rcx + 8]
        mov rcx, rdx
        jne clink_LBB0_359
        jmp clink_LBB0_279
clink_LBB0_282:
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 60]
        cmp eax, dword[r15 + 60]
        jbe clink_LBB0_285
clink_LBB0_283:
        mov rdx, qword[rbp - 64]
        lea eax, [rdx + 1]
        mov dword[r15 + 52], eax
        jmp clink_LBB0_265
clink_LBB0_284:
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 56]
        cmp eax, dword[r15 + 56]
        ja clink_LBB0_283
clink_LBB0_285:
        mov rax, qword[rbp - 88]
        mov dword[rax + 52], ebx
        mov rdx, qword[rbp - 64]
clink_LBB0_286:
        inc rdx
        jmp clink_LBB0_254
clink_LBB0_287:
        xor ecx, ecx
        mov r8, qword[rbp - 80]
clink_LBB0_288:
        cmp rcx, rax
        je clink_LBB0_301
        imul rdx, rcx, 88
        add rdx, qword[rbp - 80]
        mov rsi, rdx
clink_LBB0_290:
        mov edi, dword[rsi + 84]
        cmp dword[rsi + 44], 5
        jne clink_LBB0_293
        test edi, edi
        jne clink_LBB0_293
        mov dword[rsi + 84], 1
        mov esi, dword[rsi + 48]
        imul rdi, rsi, 88
        lea rsi, [r8 + rdi]
        test byte[r8 + rdi + 41], 16
        jne clink_LBB0_290
        jmp clink_LBB0_359
clink_LBB0_293:
        cmp edi, 1
        je clink_LBB0_359
        jmp clink_LBB0_295
clink_LBB0_294:
        mov edi, dword[rsi + 52]
        mov dword[rdx + 52], edi
        mov dword[rdx + 84], 2
        mov edx, dword[rdx + 48]
        imul rdx, rdx, 88
        add rdx, qword[rbp - 80]
clink_LBB0_295:
        cmp dword[rdx + 84], 1
        je clink_LBB0_294
        inc rcx
        jmp clink_LBB0_288
clink_LBB0_297:
        lea rdi, [clink_L_str_22]
        call print
clink_LBB0_298:
        lea rdi, [clink_L_str_11]
        call print
        lea rax, [paths]
        mov rcx, qword[rbp - 120]
        mov rdi, qword[rax + 8*rcx]
        call print
        lea rdi, [clink_L_str_12]
clink_LBB0_299:
        call print
        push 1
        pop r15
clink_LBB0_300:
        mov eax, r15d
        add rsp, 312
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB0_301:
        mov ecx, dword[nsecs]
        mov qword[rbp - 56], rcx
        mov qword[rbp - 120], 0
clink_LBB0_302:
        mov eax, eax
        mov ecx, dword[rbp - 56]
        mov qword[rbp - 64], rcx
        cmp qword[rbp - 120], rax
        jae clink_LBB0_326
        imul rdx, qword[rbp - 120], 88
        mov rax, qword[rbp - 80]
        cmp dword[rax + rdx + 52], 0
        je clink_LBB0_305
        mov rax, qword[rbp - 56]
        mov dword[rbp - 64], eax
        jmp clink_LBB0_323
clink_LBB0_305:
        mov rcx, rdx
        add rcx, qword[rbp - 80]
        mov qword[rbp - 128], rcx
        mov edx, dword[rcx + 40]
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
        mov qword[rbp - 144], rax
        mov dword[rbp - 152], edx
        bt edx, 12
        jb clink_LBB0_311
        mov rax, qword[rbp - 128]
        mov rdi, qword[rax + 16]
        mov r13d, dword[rax + 32]
        mov qword[rbp - 88], rdi
        mov esi, r13d
        call name_hash
        mov r12d, eax
clink_LBB0_307:
        mov eax, r12d
        and eax, dword[rbp - 48]
        mov rcx, qword[rbp - 96]
        mov ebx, dword[rcx + 4*rax]
        test ebx, ebx
        je clink_LBB0_312
        dec ebx
        imul r15, rbx, 40
        mov rax, qword[rbp - 72]
        cmp dword[rax + r15 + 32], r13d
        jne clink_LBB0_310
        add r15, qword[rbp - 72]
        mov r14, qword[r15 + 24]
        mov rdi, r14
        mov rsi, qword[rbp - 88]
        mov edx, r13d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_324
clink_LBB0_310:
        inc r12d
        jmp clink_LBB0_307
clink_LBB0_311:
        imul r15, qword[rbp - 64], 40
        add r15, qword[rbp - 72]
        mov rax, qword[rbp - 128]
        mov rax, qword[rax + 16]
        mov qword[rbp - 88], rax
        jmp clink_LBB0_313
clink_LBB0_312:
        mov rcx, qword[rbp - 56]
        inc ecx
        mov rdx, qword[rbp - 96]
        mov dword[rdx + 4*rax], ecx
        imul r15, qword[rbp - 64], 40
        add r15, qword[rbp - 72]
clink_LBB0_313:
        mov rax, qword[rbp - 56]
        inc eax
        mov dword[rbp - 64], eax
        mov dword[nsecs], eax
        mov r14, qword[rbp - 88]
        mov qword[r15 + 24], r14
        mov rax, qword[rbp - 128]
        mov r13d, dword[rax + 32]
        mov dword[r15 + 32], r13d
        mov eax, dword[rbp - 152]
        mov dword[r15 + 4], eax
clink_LBB0_314:
        mov ecx, eax
        xor ecx, dword[rbp - 152]
        test cl, -32
        jne clink_LBB0_359
        mov rcx, qword[rbp - 128]
        mov ebx, dword[rcx + 72]
        mov r12d, dword[r15 + 16]
        mov ecx, 6710886
        sub ecx, r12d
        cmp ebx, ecx
        ja clink_LBB0_359
        mov ecx, eax
        shr ecx, 20
        and ecx, 15
        push 5
        pop rdx
        cmove ecx, edx
        or eax, dword[rbp - 152]
        and eax, -15728641
        mov rdx, qword[rbp - 160]
        cmp edx, ecx
        cmova ecx, edx
        shl ecx, 20
        or ecx, eax
        mov dword[r15 + 4], ecx
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 128]
        mov dword[rcx + 64], eax
        cmp r13d, 13
        jne clink_LBB0_320
        mov rdi, r14
        lea rsi, [clink_L_str_33]
        push 13
        pop rdx
        call equal_bytes
        test eax, eax
        je clink_LBB0_320
        mov eax, dword[rbp - 152]
        and eax, 4224
        or ebx, eax
        jne clink_LBB0_359
        mov qword[addrsig], r15
        mov rax, qword[rbp - 128]
        mov eax, dword[rax + 60]
        add dword[r15], eax
        jmp clink_LBB0_323
clink_LBB0_320:
        mov eax, dword[r15]
        mov rcx, qword[rbp - 144]
        add eax, ecx
        dec eax
        neg ecx
        and ecx, eax
        mov rax, qword[rbp - 128]
        mov dword[rax + 68], ecx
        js clink_LBB0_359
        mov rdx, rcx
        mov rax, qword[rbp - 128]
        mov eax, dword[rax + 60]
        xor ecx, 2147483647
        cmp eax, ecx
        ja clink_LBB0_359
        add eax, edx
        mov dword[r15], eax
        add r12d, ebx
        mov dword[r15 + 16], r12d
clink_LBB0_323:
        inc qword[rbp - 120]
        mov eax, dword[nparts]
        mov ecx, dword[rbp - 64]
        mov qword[rbp - 56], rcx
        jmp clink_LBB0_302
clink_LBB0_324:
        cmp ebx, dword[rbp - 56]
        je clink_LBB0_313
        mov eax, dword[r15 + 4]
        mov rcx, qword[rbp - 56]
        mov dword[rbp - 64], ecx
        mov qword[rbp - 56], rbx
        jmp clink_LBB0_314
clink_LBB0_326:
        cmp dword[rbp - 56], 65280
        jb clink_LBB0_328
        mov byte[out_stride], 1
        jmp clink_LBB0_329
clink_LBB0_328:
        cmp byte[out_stride], 1
        jne clink_LBB0_330
clink_LBB0_329:
        push 8
        pop rbx
        mov r13, qword[rbp - 56]
        imul r14d, r13d, 40
        add r14d, 56
        mov dword[out_used], r14d
        mov r12, qword[result]
        mov dword[r12 + 2], 196607
        movzx eax, word[machine]
        mov word[r12 + 6], ax
        lea rdi, [r12 + 12]
        lea rsi, [big_uuid]
        push 16
        pop rdx
        call copy_bytes
        mov r15, r12
        mov dword[r12 + 44], r13d
        push 56
        pop r10
        mov cl, 1
        mov dword[rbp - 120], ecx
        jmp clink_LBB0_331
clink_LBB0_330:
        mov rdx, qword[rbp - 56]
        imul r14d, edx, 40
        add r14d, 20
        mov dword[out_used], r14d
        mov rcx, qword[result]
        mov eax, dword[machine]
        mov byte[rcx], al
        mov byte[rcx + 1], ah
        mov byte[rcx + 2], dl
        mov r15, rcx
        mov byte[rcx + 3], dh
        push 4
        pop rbx
        push 20
        pop r10
        mov dword[rbp - 120], 0
clink_LBB0_331:
        mov esi, dword[nparts]
        mov rcx, qword[rbp - 80]
        add rcx, 56
        xor edx, edx
clink_LBB0_332:
        mov edi, esi
        cmp rdx, rdi
        jae clink_LBB0_337
        cmp dword[rcx - 4], 0
        jne clink_LBB0_336
        mov edi, dword[rcx]
        cmp edi, dword[r15 + rbx]
        jbe clink_LBB0_336
        mov dword[r15 + rbx], edi
        mov esi, dword[nparts]
clink_LBB0_336:
        inc rdx
        add rcx, 88
        jmp clink_LBB0_332
clink_LBB0_337:
        lea r12, [r15 + r10]
        mov rax, qword[addrsig]
        mov qword[rbp - 56], rax
        imul rdx, qword[rbp - 64], 40
        xor ecx, ecx
        mov esi, 65535
clink_LBB0_338:
        cmp rdx, rcx
        je clink_LBB0_353
        mov rdi, qword[rbp - 72]
        mov edi, dword[rdi + rcx]
        test edi, edi
        je clink_LBB0_343
        mov r8, qword[rbp - 72]
        test byte[r8 + rcx + 4], -128
        jne clink_LBB0_343
        mov r8, qword[rbp - 72]
        add r8, rcx
        cmp r8, qword[rbp - 56]
        lea r8d, [rdi + 2*rdi]
        cmovne r8d, edi
        mov r9d, 67108864
        sub r9d, r14d
        cmp r8d, r9d
        ja clink_LBB0_358
        add r8d, r14d
        mov dword[out_used], r8d
        mov r9, qword[rbp - 72]
        mov dword[r9 + rcx + 8], r14d
        test r14d, r14d
        je clink_LBB0_359
        jmp clink_LBB0_344
clink_LBB0_343:
        mov r8d, r14d
clink_LBB0_344:
        mov r9, qword[rbp - 72]
        mov ebx, dword[r9 + rcx + 16]
        test ebx, ebx
        je clink_LBB0_349
        cmp ebx, 65536
        mov r9d, ebx
        sbb r9d, -1
        imul r14d, r9d, 10
        mov r9d, 67108864
        sub r9d, r8d
        cmp r14d, r9d
        ja clink_LBB0_357
        add r14d, r8d
        mov dword[out_used], r14d
        mov r9, qword[rbp - 72]
        mov dword[r9 + rcx + 12], r8d
        test r8d, r8d
        je clink_LBB0_359
        cmp ebx, 65536
        jb clink_LBB0_350
        mov r9, qword[rbp - 72]
        or byte[r9 + rcx + 7], 1
        mov edi, r8d
        inc ebx
        mov rax, r15
        mov byte[r15 + rdi], bl
        mov byte[rax + rdi + 1], bh
        mov r8d, ebx
        shr r8d, 16
        mov byte[r15 + rdi + 2], r8b
        shr ebx, 24
        mov byte[r15 + rdi + 3], bl
        mov edi, dword[r9 + rcx]
        jmp clink_LBB0_350
clink_LBB0_349:
        mov r14d, r8d
clink_LBB0_350:
        mov r8d, ecx
        and r8d, -8
        mov dword[r12 + r8 + 16], edi
        mov r9, qword[rbp - 72]
        mov edi, dword[r9 + rcx + 8]
        mov dword[r12 + r8 + 20], edi
        mov edi, dword[r9 + rcx + 12]
        mov dword[r12 + r8 + 24], edi
        mov edi, dword[r9 + rcx + 16]
        cmp edi, esi
        cmovae edi, esi
        mov word[r12 + r8 + 32], di
        mov edi, dword[r9 + rcx + 4]
        bt edi, 24
        jae clink_LBB0_352
        mov r9, qword[rbp - 72]
        add dword[r9 + rcx + 12], 10
clink_LBB0_352:
        mov dword[r12 + r8 + 36], edi
        add rcx, 40
        jmp clink_LBB0_338
clink_LBB0_353:
        lea rcx, [r15 + 8]
        lea rdx, [r15 + 48]
        mov esi, dword[rbp - 120]
        test sil, sil
        cmovne rcx, rdx
        mov dword[rcx], r14d
        mov ecx, r14d
        mov qword[rbp - 352], rcx
        lea rax, [r15 + rcx]
        mov qword[rbp - 88], rax
        mov qword[symtab], rax
        movzx eax, sil
        mov qword[rbp - 224], rax
        lea eax, [2*rax + 18]
        mov ecx, dword[nmap]
        mov dword[rbp - 96], eax
        imul ecx, eax
        mov edx, 67108864
        sub edx, r14d
        cmp ecx, edx
        ja clink_LBB0_359
        add ecx, r14d
        mov dword[out_used], ecx
        test r14d, r14d
        je clink_LBB0_359
        lea edx, [rcx - 67108861]
        cmp edx, 3
        ja clink_LBB0_360
        and dword[str_start], 0
        jmp clink_LBB0_359
clink_LBB0_357:
        mov rax, qword[rbp - 72]
        and dword[rax + rcx + 12], 0
        jmp clink_LBB0_359
clink_LBB0_358:
        mov rax, qword[rbp - 72]
        and dword[rax + rcx + 8], 0
clink_LBB0_359:
        lea rdi, [clink_L_str_13]
        jmp clink_LBB0_299
clink_LBB0_360:
        lea edx, [rcx + 4]
        mov dword[out_used], edx
        mov dword[str_start], ecx
        test ecx, ecx
        je clink_LBB0_359
        lea rax, [r10 + r15]
        inc rax
        mov qword[rbp - 48], rax
        xor ebx, ebx
        xor r13d, r13d
clink_LBB0_362:
        cmp r13, qword[rbp - 64]
        je clink_LBB0_373
        imul rax, r13, 40
        mov r14d, eax
        add r14, r12
        mov rcx, qword[rbp - 72]
        mov edx, dword[rcx + rax + 32]
        mov rsi, qword[rcx + rax + 24]
        cmp edx, 8
        ja clink_LBB0_366
        mov rdi, r14
        call copy_bytes
clink_LBB0_365:
        inc r13
        add ebx, 5
        jmp clink_LBB0_362
clink_LBB0_366:
        mov rdi, rsi
        mov esi, edx
        call add_string
        lea ecx, [rax - 1]
        cmp ecx, 9999998
        ja clink_LBB0_359
        lea ecx, [8*rbx]
        add rcx, qword[rbp - 48]
        xor edi, edi
clink_LBB0_368:
        mov esi, edi
        test eax, eax
        je clink_LBB0_370
        xor edx, edx
        push 10
        pop r8
        div r8d
        or dl, 48
        inc edi
        mov byte[rbp + rsi - 304], dl
        jmp clink_LBB0_368
clink_LBB0_370:
        mov byte[r14], 47
        mov rax, rsi
clink_LBB0_371:
        sub rax, 1
        jb clink_LBB0_365
        mov dl, byte[rbp + rsi - 305]
        mov byte[rcx], dl
        inc rcx
        mov rsi, rax
        jmp clink_LBB0_371
clink_LBB0_373:
        mov eax, dword[symbol_mask]
        mov dword[rbp - 128], eax
        mov rax, qword[rbp - 224]
        add eax, eax
        lea rcx, [rax + 18]
        mov qword[rbp - 312], rcx
        lea rcx, [rax + 16]
        mov qword[rbp - 320], rcx
        or rax, 17
        mov qword[rbp - 224], rax
        mov eax, dword[nsym]
        mov qword[rbp - 192], rax
        mov dword[rbp - 196], 0
clink_LBB0_374:
        cmp dword[rbp - 196], 4
        je clink_LBB0_461
        mov qword[rbp - 232], 0
clink_LBB0_376:
        mov rax, qword[rbp - 232]
        cmp rax, qword[rbp - 112]
        je clink_LBB0_460
        mov rcx, qword[rbp - 232]
        imul rdi, rcx, 48
        inc rcx
        mov qword[rbp - 232], rcx
        cmp rcx, qword[rbp - 112]
        lea rdx, [mods]
        lea rax, [rdi + rdx + 76]
        mov rcx, rax
        lea rsi, [nparts]
        cmove rcx, rsi
        mov ecx, dword[rcx]
        add rdi, rdx
        mov qword[rbp - 144], rdi
        sub ecx, dword[rax - 48]
        mov dword[rbp - 180], ecx
        mov ecx, dword[rax - 36]
        lea eax, [rcx - 1]
        mov qword[rbp - 344], rax
        mov qword[rbp - 240], rcx
        lea eax, [rcx - 2]
        mov qword[rbp - 336], rax
        mov qword[rbp - 152], 0
clink_LBB0_378:
        mov rax, qword[rbp - 144]
        mov eax, dword[rax + 24]
        mov ecx, eax
        sub ecx, dword[rbp - 152]
        jbe clink_LBB0_376
        mov rsi, qword[rbp - 152]
        mov rdi, qword[rbp - 240]
        imul esi, edi
        mov rdx, qword[rbp - 144]
        add rsi, qword[rdx]
        cmp rdi, 20
        jne clink_LBB0_381
        mov edx, dword[rsi + 12]
        mov qword[rbp - 64], rdx
        jmp clink_LBB0_382
clink_LBB0_381:
        movzx edx, word[rsi + 12]
        lea edi, [rdx - 65536]
        cmp edx, 65534
        cmovb edi, edx
        mov qword[rbp - 64], rdi
clink_LBB0_382:
        mov rdx, qword[rbp - 344]
        movzx edi, byte[rdx + rsi]
        mov qword[rbp - 160], rdi
        cmp ecx, edi
        jbe clink_LBB0_359
        mov rdx, qword[rbp - 64]
        cmp edx, dword[rbp - 180]
        seta cl
        cmp edx, -2
        setb dl
        test cl, dl
        jne clink_LBB0_359
        mov rcx, qword[rbp - 240]
        add rcx, rsi
        mov qword[rbp - 216], rcx
        mov rcx, qword[rbp - 336]
        mov dl, byte[rcx + rsi]
        mov ecx, dword[rsi + 8]
        mov dword[rbp - 168], ecx
        mov byte[rbp - 104], dl
        cmp dl, 105
        jne clink_LBB0_390
        cmp dword[rbp - 160], 1
        jne clink_LBB0_359
        cmp dword[rbp - 64], 0
        jne clink_LBB0_359
        cmp dword[rbp - 168], 0
        jne clink_LBB0_359
        mov rcx, qword[rbp - 216]
        cmp dword[rcx], eax
        jae clink_LBB0_359
        mov rax, qword[rbp - 216]
        mov ecx, dword[rax + 4]
        add ecx, -5
        mov qword[rbp - 64], 0
        mov dword[rbp - 200], 0
        mov dword[rbp - 168], 0
        push 2
        pop rax
        cmp ecx, -4
        jb clink_LBB0_359
        jmp clink_LBB0_408
clink_LBB0_390:
        cmp dword[rbp - 160], 0
        je clink_LBB0_398
        cmp byte[rbp - 104], 103
        je clink_LBB0_398
        cmp dword[rbp - 160], 1
        jne clink_LBB0_359
        mov rax, qword[rbp - 64]
        dec eax
        cmp eax, dword[rbp - 180]
        jae clink_LBB0_359
        cmp byte[rbp - 104], 3
        je clink_LBB0_399
        cmp byte[rbp - 104], 2
        jne clink_LBB0_359
        mov rcx, qword[rbp - 216]
        movzx ecx, word[rcx - 4]
        and ecx, 48
        cmp cx, 32
        jne clink_LBB0_359
        mov rcx, qword[rbp - 216]
        cmp dword[rcx + 8], 0
        jne clink_LBB0_359
        jmp clink_LBB0_399
clink_LBB0_398:
        mov rax, qword[rbp - 64]
        dec eax
clink_LBB0_399:
        cmp eax, dword[rbp - 180]
        setb cl
        mov dword[rbp - 200], ecx
        jae clink_LBB0_404
        mov rcx, qword[rbp - 144]
        add eax, dword[rcx + 28]
        imul rax, rax, 88
        mov rcx, qword[rbp - 80]
        mov ecx, dword[rcx + rax + 52]
        test ecx, ecx
        je clink_LBB0_402
        cmp byte[rbp - 104], 2
        jne clink_LBB0_459
clink_LBB0_402:
        xor eax, eax
        test ecx, ecx
        je clink_LBB0_407
        mov qword[rbp - 64], 0
        mov dword[rbp - 168], 0
clink_LBB0_404:
        xor eax, eax
        cmp byte[rbp - 104], 2
        jne clink_LBB0_408
        cmp dword[rbp - 64], 0
        jne clink_LBB0_408
        xor eax, eax
        cmp dword[rbp - 168], 0
        sete al
        lea eax, [2*rax + 1]
        mov qword[rbp - 64], 0
        jmp clink_LBB0_408
clink_LBB0_407:
        mov dword[rbp - 200], 0
clink_LBB0_408:
        cmp dword[rbp - 196], eax
        jne clink_LBB0_459
        mov rdi, qword[rbp - 144]
        lea rdx, [rbp - 304]
        call input_name
        test rax, rax
        je clink_LBB0_359
        cmp dword[rbp - 304], 0
        je clink_LBB0_359
        mov rdi, rax
        lea rsi, [rbp - 304]
        call external_name
        mov qword[rbp - 48], rax
        mov cl, byte[rbp - 104]
        cmp cl, 3
        sete al
        cmp cl, 6
        sete cl
        or cl, al
        cmp cl, 1
        jne clink_LBB0_420
        cmp byte[rbp - 160], 0
        jne clink_LBB0_420
        cmp dword[rbp - 64], 0
        je clink_LBB0_420
        mov rax, qword[rbp - 64]
        cmp eax, dword[rbp - 180]
        ja clink_LBB0_420
        mov r14d, dword[rbp - 304]
        xor eax, eax
clink_LBB0_416:
        cmp r14, rax
        je clink_LBB0_418
        mov rcx, qword[rbp - 48]
        cmp byte[rcx + rax], 64
        lea rax, [rax + 1]
        jne clink_LBB0_416
        jmp clink_LBB0_420
clink_LBB0_418:
        mov rax, qword[rbp - 144]
        mov rdi, qword[rax + 16]
        mov qword[rbp - 328], rdi
        call length
        mov r13d, eax
        lea ebx, [r14 + r13]
        inc ebx
        cmp ebx, 4095
        ja clink_LBB0_359
        lea eax, [r14 + 1]
        mov dword[rbp - 252], eax
        lea rdi, [add_symbols.local]
        mov rsi, qword[rbp - 48]
        mov edx, r14d
        call copy_bytes
        lea rax, [add_symbols.local]
        mov byte[r14 + rax], 64
        mov edi, dword[rbp - 252]
        add rdi, rax
        mov r14, rax
        mov rsi, qword[rbp - 328]
        mov edx, r13d
        call copy_bytes
        mov dword[rbp - 304], ebx
        mov qword[rbp - 48], r14
clink_LBB0_420:
        movzx eax, byte[rbp - 104]
        cmp eax, 105
        je clink_LBB0_422
        mov rbx, qword[rbp - 192]
        cmp eax, 2
        jne clink_LBB0_428
clink_LBB0_422:
        mov r14d, dword[rbp - 304]
        mov rdi, qword[rbp - 48]
        mov esi, r14d
        call name_hash
        mov r13d, eax
clink_LBB0_423:
        mov eax, r13d
        and eax, dword[rbp - 128]
        mov rcx, qword[rbp - 136]
        mov ebx, dword[rcx + 4*rax]
        test ebx, ebx
        je clink_LBB0_427
        dec ebx
        mov edi, ebx
        imul edi, dword[rbp - 96]
        add rdi, qword[rbp - 88]
        lea rsi, [rbp - 204]
        call sym_name
        cmp dword[rbp - 204], r14d
        jne clink_LBB0_426
        mov rdi, qword[rbp - 48]
        mov rsi, rax
        mov edx, r14d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_428
clink_LBB0_426:
        inc r13d
        jmp clink_LBB0_423
clink_LBB0_427:
        mov rbx, qword[rbp - 192]
        lea ecx, [rbx + 1]
        mov rdx, qword[rbp - 136]
        mov dword[rdx + 4*rax], ecx
clink_LBB0_428:
        lea eax, [rbx + 1]
        mov rcx, qword[rbp - 144]
        mov ecx, dword[rcx + 32]
        add ecx, dword[rbp - 152]
        mov rdx, qword[rbp - 176]
        mov dword[rdx + 4*rcx], eax
        mov r13d, ebx
        imul r13d, dword[rbp - 96]
        add r13, qword[rbp - 88]
        cmp ebx, dword[rbp - 192]
        jne clink_LBB0_433
        cmp byte[rbp - 200], 0
        mov rbx, qword[rbp - 160]
        mov eax, 0
        cmovne ebx, eax
        mov rax, qword[rbp - 192]
        lea eax, [rax + rbx + 1]
        mov qword[rbp - 192], rax
        mov dword[nsym], eax
        mov esi, dword[rbp - 304]
        cmp rsi, 8
        ja clink_LBB0_437
        xor eax, eax
clink_LBB0_431:
        cmp rsi, rax
        je clink_LBB0_439
        mov rcx, qword[rbp - 48]
        mov cl, byte[rcx + rax]
        mov byte[r13 + rax], cl
        inc rax
        jmp clink_LBB0_431
clink_LBB0_433:
        cmp byte[rbp - 104], 105
        je clink_LBB0_459
        cmp dword[rbp - 64], 0
        jne clink_LBB0_492
        cmp byte[rbp - 120], 0
        je clink_LBB0_453
        mov eax, dword[r13 + 12]
        jmp clink_LBB0_454
clink_LBB0_437:
        mov rdi, qword[rbp - 48]
        call add_string
        test eax, eax
        je clink_LBB0_359
        mov dword[r13 + 4], eax
clink_LBB0_439:
        mov eax, dword[rbp - 168]
        mov dword[r13 + 8], eax
        mov rdi, r13
        mov rsi, qword[rbp - 64]
        call set_section
        mov rcx, qword[rbp - 312]
        lea rax, [rcx + r13]
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 216]
        movzx eax, word[rax - 4]
        mov word[r13 + rcx - 4], ax
        mov rax, qword[rbp - 320]
        mov cl, byte[rbp - 104]
        mov byte[r13 + rax], cl
        mov rax, qword[rbp - 224]
        mov byte[r13 + rax], bl
        test ebx, ebx
        je clink_LBB0_441
        mov edx, ebx
        imul edx, dword[rbp - 240]
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 216]
        call copy_bytes
clink_LBB0_441:
        mov rcx, qword[rbp - 64]
        cmp ecx, dword[rbp - 180]
        seta al
        test ecx, ecx
        sete cl
        or cl, al
        jne clink_LBB0_459
        mov rax, qword[rbp - 144]
        mov eax, dword[rax + 28]
        imul r14, rax, 88
        add r14, qword[rbp - 80]
        mov eax, dword[rbp - 64]
        imul rax, rax, 88
        mov ecx, dword[rbp - 168]
        cmp ecx, dword[rax + r14 - 28]
        ja clink_LBB0_359
        add r14, rax
        mov esi, dword[r14 - 24]
        imul rax, rsi, 40
        add rax, qword[rbp - 72]
        cmp rax, qword[rbp - 56]
        jne clink_LBB0_447
        cmp byte[rbp - 104], 3
        jne clink_LBB0_359
        cmp dword[rbp - 168], 0
        jne clink_LBB0_359
        test ebx, ebx
        je clink_LBB0_359
clink_LBB0_447:
        inc esi
        mov rdi, r13
        call set_section
        mov eax, dword[rbp - 168]
        add eax, dword[r14 - 20]
        mov dword[r13 + 8], eax
        cmp byte[rbp - 104], 3
        jne clink_LBB0_459
        test ebx, ebx
        je clink_LBB0_459
        mov eax, dword[r14 - 24]
        imul rax, rax, 40
        mov rdx, qword[rbp - 72]
        mov ecx, dword[rdx + rax]
        mov rsi, qword[rbp - 48]
        mov dword[rsi], ecx
        mov eax, dword[rdx + rax + 16]
        mov ecx, 65535
        cmp eax, ecx
        cmovae eax, ecx
        mov word[rsi + 4], ax
        mov eax, dword[r14 - 44]
        test eax, eax
        jne clink_LBB0_451
        mov rax, qword[rbp - 48]
        and dword[rax + 8], 0
        mov eax, dword[r14 - 44]
clink_LBB0_451:
        cmp eax, 5
        jne clink_LBB0_457
        mov eax, dword[r14 - 40]
        imul rax, rax, 88
        mov rcx, qword[rbp - 80]
        lea r14, [rcx + rax]
        add r14, 64
        jmp clink_LBB0_458
clink_LBB0_453:
        movzx eax, word[r13 + 12]
        cmp eax, 65533
        ja clink_LBB0_459
clink_LBB0_454:
        test eax, eax
        jne clink_LBB0_459
        mov eax, dword[rbp - 168]
        cmp eax, dword[r13 + 8]
        jbe clink_LBB0_459
        mov eax, dword[rbp - 168]
        mov dword[r13 + 8], eax
        jmp clink_LBB0_459
clink_LBB0_457:
        add r14, -24
clink_LBB0_458:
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
clink_LBB0_459:
        mov rax, qword[rbp - 152]
        mov rcx, qword[rbp - 160]
        add eax, ecx
        inc eax
        mov qword[rbp - 152], rax
        jmp clink_LBB0_378
clink_LBB0_460:
        inc dword[rbp - 196]
        jmp clink_LBB0_374
clink_LBB0_461:
        mov rdi, qword[mapping]
        mov edx, dword[rbp - 96]
        mov rax, qword[weak_state]
        mov qword[rbp - 48], rax
        mov rax, qword[parts]
        mov qword[rbp - 136], rax
        mov qword[rbp - 80], rdx
        lea rcx, [rdx + r15]
        mov rax, qword[rbp - 352]
        add rax, rcx
        add rax, 3
        mov qword[rbp - 176], rax
        mov qword[rbp - 72], 0
clink_LBB0_462:
        mov rax, qword[rbp - 72]
        cmp rax, qword[rbp - 112]
        je clink_LBB0_493
        imul rsi, qword[rbp - 72], 48
        lea rcx, [mods]
        add rsi, rcx
        xor r9d, r9d
clink_LBB0_464:
        cmp r9d, dword[rsi + 24]
        jae clink_LBB0_491
        mov r13d, dword[rsi + 32]
        mov r10d, dword[rsi + 40]
        mov r14d, r10d
        mov ebx, r10d
        imul ebx, r9d
        add rbx, qword[rsi]
        lea ecx, [r9 + r13]
        mov ecx, dword[rdi + 4*rcx]
        lea edx, [r14 - 1]
        movzx edx, byte[rdx + rbx]
        add r9d, edx
        inc r9d
        test ecx, ecx
        je clink_LBB0_464
        test dl, dl
        je clink_LBB0_464
        lea edx, [r14 - 2]
        movzx edx, byte[rdx + rbx]
        cmp edx, 105
        je clink_LBB0_469
        cmp edx, 2
        jne clink_LBB0_464
clink_LBB0_469:
        add r10, rbx
        lea eax, [rcx - 1]
        mov r11d, eax
        imul r11d, dword[rbp - 96]
        mov r8, qword[rbp - 88]
        add r8, r11
        cmp edx, 2
        jne clink_LBB0_474
        mov rax, qword[rbp - 80]
        cmp byte[r8 + rax - 2], 2
        jne clink_LBB0_464
        mov rax, qword[rbp - 80]
        cmp byte[r8 + rax - 1], 0
        je clink_LBB0_464
        cmp r14d, 20
        jne clink_LBB0_482
        mov ecx, dword[rbx + 12]
        jmp clink_LBB0_483
clink_LBB0_474:
        add r13d, dword[r10]
        mov r11d, dword[rdi + 4*r13]
        test r11d, r11d
        je clink_LBB0_359
        cmp r11d, ecx
        je clink_LBB0_359
        mov rcx, qword[rbp - 320]
        cmp byte[r8 + rcx], 105
        jne clink_LBB0_464
        mov ecx, eax
        mov rax, qword[rbp - 48]
        cmp byte[rax + rcx], 0
        je clink_LBB0_480
        mov rax, qword[rbp - 80]
        mov edx, dword[r8 + rax]
        dec r11d
        cmp edx, r11d
        jne clink_LBB0_359
        mov rax, qword[rbp - 80]
        mov r11d, dword[r8 + rax + 4]
        cmp r11d, dword[r10 + 4]
        jne clink_LBB0_359
        jmp clink_LBB0_481
clink_LBB0_480:
        dec r11d
        mov edx, r11d
clink_LBB0_481:
        mov rax, qword[rbp - 80]
        mov dword[r8 + rax], edx
        mov rax, qword[rbp - 48]
        mov byte[rax + rcx], 1
        jmp clink_LBB0_464
clink_LBB0_482:
        movzx edx, word[rbx + 12]
        lea ecx, [rdx - 65536]
        cmp edx, 65534
        cmovb ecx, edx
clink_LBB0_483:
        mov edx, dword[rsi + 28]
        add ecx, edx
        dec ecx
        imul rcx, rcx, 88
        mov rax, qword[rbp - 136]
        cmp dword[rax + rcx + 52], 0
        jne clink_LBB0_464
        add r11, qword[rbp - 176]
        xor ecx, ecx
clink_LBB0_485:
        cmp rcx, 12
        ja clink_LBB0_464
        mov edx, dword[r10 + rcx]
        test edx, edx
        je clink_LBB0_490
        cmp edx, dword[rsi + 24]
        jae clink_LBB0_359
        add edx, dword[rsi + 32]
        mov edx, dword[rdi + 4*rdx]
        test edx, edx
        je clink_LBB0_359
        dec edx
        mov dword[r11 + rcx - 3], edx
clink_LBB0_490:
        add rcx, 12
        jmp clink_LBB0_485
clink_LBB0_491:
        inc qword[rbp - 72]
        jmp clink_LBB0_462
clink_LBB0_492:
        lea rdi, [clink_L_str_34]
        call print
        mov esi, dword[rbp - 304]
        mov rdi, qword[rbp - 48]
        call print_name
        lea rdi, [clink_L_str_12]
        call print
        jmp clink_LBB0_359
clink_LBB0_493:
        xor ecx, ecx
clink_LBB0_494:
        cmp ecx, dword[rbp - 192]
        jae clink_LBB0_510
        mov edx, ecx
clink_LBB0_496:
        mov edx, edx
        mov rax, qword[rbp - 48]
        movzx r8d, byte[rax + rdx]
        cmp r8d, 1
        jne clink_LBB0_498
        mov rax, qword[rbp - 48]
        mov byte[rax + rdx], 2
        inc edx
        imul edx, dword[rbp - 96]
        mov rax, qword[rbp - 88]
        mov edx, dword[rax + rdx]
        jmp clink_LBB0_496
clink_LBB0_498:
        cmp r8d, 2
        je clink_LBB0_359
        mov sil, 4
        cmp r8b, 4
        je clink_LBB0_506
        mov r8d, edx
        imul r8d, dword[rbp - 96]
        add r8, qword[rbp - 88]
        mov sil, 3
        mov rax, qword[rbp - 80]
        cmp byte[r8 + rax - 2], 2
        jne clink_LBB0_506
        cmp byte[rbp - 120], 0
        je clink_LBB0_503
        mov r9d, dword[r8 + 12]
        jmp clink_LBB0_504
clink_LBB0_503:
        movzx r9d, word[r8 + 12]
        cmp r9d, 65533
        ja clink_LBB0_506
clink_LBB0_504:
        test r9d, r9d
        jne clink_LBB0_506
        cmp dword[r8 + 8], 1
        mov esi, 0
        adc sil, 3
clink_LBB0_506:
        mov rax, qword[rbp - 48]
        mov byte[rax + rdx], sil
        mov edx, ecx
clink_LBB0_507:
        mov edx, edx
        mov rax, qword[rbp - 48]
        cmp byte[rax + rdx], 2
        jne clink_LBB0_509
        mov rax, qword[rbp - 48]
        mov byte[rax + rdx], sil
        inc edx
        imul edx, dword[rbp - 96]
        mov rax, qword[rbp - 88]
        mov edx, dword[rax + rdx]
        jmp clink_LBB0_507
clink_LBB0_509:
        lea edx, [rcx + 1]
        imul edx, dword[rbp - 96]
        dec edx
        mov rax, qword[rbp - 88]
        movzx edx, byte[rax + rdx]
        add ecx, edx
        inc ecx
        jmp clink_LBB0_494
clink_LBB0_510:
        cmp qword[rbp - 56], 0
        je clink_LBB0_534
        mov r8, qword[rbp - 56]
        mov rsi, r8
        sub rsi, qword[groups]
        mov rax, rsi
        cqo
        push 40
        pop rcx
        idiv rcx
        mov ecx, dword[r8 + 8]
        add r15, rcx
        mov r13, r15
        xor r9d, r9d
        xor edx, edx
clink_LBB0_512:
        mov ecx, dword[nparts]
        cmp r9, rcx
        jae clink_LBB0_526
        imul r10, r9, 88
        mov rcx, qword[rbp - 136]
        cmp dword[rcx + r10 + 52], 0
        jne clink_LBB0_525
        add r10, qword[rbp - 136]
        cmp dword[r10 + 64], eax
        jne clink_LBB0_525
        xor r11d, r11d
clink_LBB0_516:
        mov ebx, dword[r10 + 60]
        cmp r11d, ebx
        jae clink_LBB0_525
        xor r8d, r8d
        xor ecx, ecx
clink_LBB0_518:
        cmp ebx, r11d
        je clink_LBB0_359
        cmp ecx, 21
        ja clink_LBB0_359
        mov r14, qword[r10]
        mov r15d, r11d
        movzx r14d, byte[r14 + r15]
        mov r15d, r14d
        and r15d, 127
        shl r15d, cl
        inc r11d
        or r8d, r15d
        add ecx, 7
        test r14b, r14b
        js clink_LBB0_518
        cmp r8d, dword[r10 + 80]
        jae clink_LBB0_359
        add r8d, dword[r10 + 76]
        mov ecx, dword[rdi + 4*r8]
        test ecx, ecx
        je clink_LBB0_359
        dec ecx
        mov r8d, ecx
clink_LBB0_524:
        mov ebx, ecx
        and ebx, 127
        xor r14d, r14d
        cmp ecx, 127
        seta r14b
        shl r14d, 7
        or r14d, ebx
        mov ebx, edx
        inc edx
        shr r8d, 7
        mov byte[r13 + rbx], r14b
        cmp ecx, 128
        mov ecx, r8d
        jae clink_LBB0_524
        jmp clink_LBB0_516
clink_LBB0_525:
        inc r9
        jmp clink_LBB0_512
clink_LBB0_526:
        mov rcx, qword[rbp - 56]
        mov dword[rcx], edx
        mov r8d, esi
        mov byte[r12 + r8 + 16], dl
        mov ecx, edx
        shr ecx, 8
        mov byte[r12 + r8 + 17], cl
        mov esi, edx
        shr esi, 16
        mov byte[r12 + r8 + 18], sil
        mov edi, edx
        shr edi, 24
        mov byte[r12 + r8 + 19], dil
        inc eax
        xor r8d, r8d
clink_LBB0_527:
        cmp r8d, dword[rbp - 192]
        jae clink_LBB0_534
        mov r9d, r8d
        imul r9d, dword[rbp - 96]
        add r9, qword[rbp - 88]
        cmp byte[rbp - 120], 0
        je clink_LBB0_530
        mov r10d, dword[r9 + 12]
        jmp clink_LBB0_531
clink_LBB0_530:
        movzx r11d, word[r9 + 12]
        lea r10d, [r11 - 65536]
        cmp r11d, 65534
        cmovb r10d, r11d
clink_LBB0_531:
        cmp r10d, eax
        jne clink_LBB0_533
        mov r10, qword[rbp - 312]
        mov byte[r9 + r10], dl
        mov byte[r9 + r10 + 1], cl
        mov byte[r9 + r10 + 2], sil
        mov byte[r9 + r10 + 3], dil
clink_LBB0_533:
        mov r10, qword[rbp - 224]
        movzx r9d, byte[r9 + r10]
        add r8d, r9d
        inc r8d
        jmp clink_LBB0_527
clink_LBB0_534:
        mov qword[rbp - 56], 0
        mov dword[rbp - 112], 0
clink_LBB0_535:
        mov eax, dword[nparts]
        cmp qword[rbp - 56], rax
        jae clink_LBB0_582
        mov rax, qword[parts]
        imul rcx, qword[rbp - 56], 88
        lea r13, [rax + rcx]
        mov ecx, dword[rax + rcx + 52]
        test rcx, rcx
        je clink_LBB0_544
        cmp dword[r13 + 44], 4
        jne clink_LBB0_581
        imul rcx, rcx, 88
        add rax, rcx
        mov edx, dword[r13 + 72]
        mov rcx, qword[mapping]
        imul rdx, rdx, 10
        add rdx, 10
        xor edi, edi
clink_LBB0_539:
        lea rsi, [rdi + 10]
        cmp rdx, rsi
        je clink_LBB0_581
        mov r8, qword[r13 + 8]
        and edi, -2
        mov r9d, dword[r8 + rdi + 4]
        cmp r9d, dword[r13 + 80]
        jae clink_LBB0_359
        mov r8, qword[rax - 80]
        mov r8d, dword[r8 + rdi + 4]
        cmp r8d, dword[rax - 8]
        jae clink_LBB0_359
        add r9d, dword[r13 + 76]
        mov r9d, dword[rcx + 4*r9]
        test r9d, r9d
        je clink_LBB0_359
        add r8d, dword[rax - 12]
        mov rdi, rsi
        cmp r9d, dword[rcx + 4*r8]
        jne clink_LBB0_359
        jmp clink_LBB0_539
clink_LBB0_544:
        mov eax, dword[r13 + 64]
        imul rax, rax, 40
        add rax, qword[groups]
        mov qword[rbp - 80], rax
        cmp rax, qword[addrsig]
        je clink_LBB0_581
        mov rsi, qword[r13]
        test rsi, rsi
        je clink_LBB0_547
        mov rax, qword[rbp - 80]
        mov eax, dword[rax + 8]
        add rax, qword[result]
        mov edx, dword[r13 + 60]
        mov edi, dword[r13 + 68]
        add rdi, rax
        call copy_bytes
clink_LBB0_547:
        xor r14d, r14d
        xor ebx, ebx
clink_LBB0_548:
        mov eax, dword[r13 + 72]
        cmp rbx, rax
        jae clink_LBB0_581
        mov rcx, qword[r13 + 8]
        mov edi, r14d
        and edi, -2
        lea rsi, [rcx + rdi]
        mov edx, dword[rcx + rdi]
        mov r10d, dword[rcx + rdi + 4]
        movzx ecx, word[rcx + rdi + 8]
        mov r9, qword[rbp - 80]
        mov r15d, dword[r9 + 12]
        lea r8d, [r15 + 10]
        add r15, qword[result]
        mov dword[r9 + 12], r8d
        test ecx, ecx
        je clink_LBB0_553
        mov edi, dword[machine]
        mov r8d, edi
        xor r8d, 34404
        mov r9d, ecx
        xor r9d, 15
        or r9d, r8d
        jne clink_LBB0_555
        test rbx, rbx
        je clink_LBB0_359
        cmp word[rsi - 2], 14
        jne clink_LBB0_359
clink_LBB0_553:
        mov rdi, r15
        push 10
        pop rdx
        call copy_bytes
clink_LBB0_554:
        inc rbx
        add r14, 10
        jmp clink_LBB0_548
clink_LBB0_555:
        cmp edi, 332
        jne clink_LBB0_561
        cmp ecx, 20
        ja clink_LBB0_359
        mov esi, 591366
        bt esi, ecx
        jb clink_LBB0_564
        mov esi, 1185984
        bt esi, ecx
        jae clink_LBB0_566
        push 4
        jmp clink_LBB0_560
clink_LBB0_561:
        cmp cx, 16
        ja clink_LBB0_359
        push 8
        pop rsi
        cmp ecx, 1
        je clink_LBB0_567
        cmp ecx, 10
        jne clink_LBB0_565
clink_LBB0_564:
        push 2
clink_LBB0_560:
        pop rsi
        jmp clink_LBB0_567
clink_LBB0_565:
        xor esi, esi
        cmp ecx, 12
        setne sil
        lea esi, [rsi + 2*rsi]
        inc esi
        jmp clink_LBB0_567
clink_LBB0_566:
        mov esi, 303104
        bt esi, ecx
        push 1
        pop rsi
        jae clink_LBB0_359
clink_LBB0_567:
        mov r8d, dword[r13 + 60]
        sub r8d, edx
        jb clink_LBB0_359
        cmp esi, r8d
        ja clink_LBB0_359
        add edx, dword[r13 + 68]
        mov rax, r15
        mov byte[r15], dl
        mov byte[rax + 1], dh
        mov esi, edx
        shr esi, 16
        mov byte[r15 + 2], sil
        shr edx, 24
        mov byte[r15 + 3], dl
        mov byte[r15 + 8], cl
        mov byte[rax + 9], ch
        cmp ecx, 20
        jne clink_LBB0_573
        cmp edi, 332
        jne clink_LBB0_573
        cmp r10d, -1
        jne clink_LBB0_573
        or dword[r15 + 4], -1
        jmp clink_LBB0_554
clink_LBB0_573:
        cmp r10d, dword[r13 + 80]
        jae clink_LBB0_359
        mov rcx, qword[mapping]
        add r10d, dword[r13 + 76]
        mov r12d, dword[rcx + 4*r10]
        test r12d, r12d
        je clink_LBB0_359
        dec r12d
        cmp byte[strict], 1
        jne clink_LBB0_580
        mov ecx, r12d
        mov rax, qword[rbp - 48]
        mov qword[rbp - 72], rcx
        cmp byte[rax + rcx], 4
        jne clink_LBB0_580
        cmp dword[rbp - 112], 0
        jne clink_LBB0_579
        lea rdi, [clink_L_str_25]
        call print
clink_LBB0_579:
        movzx eax, byte[out_stride]
        lea edi, [2*rax + 18]
        imul edi, r12d
        add rdi, qword[symtab]
        lea rsi, [rbp - 304]
        call sym_name
        mov esi, dword[rbp - 304]
        mov rdi, rax
        call print_name
        lea rdi, [clink_L_str_12]
        call print
        mov rax, qword[weak_state]
        mov qword[rbp - 48], rax
        mov rcx, qword[rbp - 72]
        mov byte[rax + rcx], 5
        push 1
        pop rax
        mov dword[rbp - 112], eax
clink_LBB0_580:
        mov dword[r15 + 4], r12d
        jmp clink_LBB0_554
clink_LBB0_581:
        inc qword[rbp - 56]
        jmp clink_LBB0_535
clink_LBB0_582:
        cmp dword[rbp - 112], 0
        jne clink_LBB0_359
        mov rsi, qword[result]
        lea rax, [rsi + 12]
        lea rcx, [rsi + 52]
        cmp byte[rbp - 120], 0
        cmovne rax, rcx
        mov edi, dword[nsym]
        mov dword[rax], edi
        mov eax, dword[str_start]
        mov ebx, dword[out_used]
        mov edx, ebx
        sub edx, eax
        mov dword[rsi + rax], edx
        mov r14d, edi
        sub r14d, dword[nmap]
        jae clink_LBB0_585
        add rsi, rax
        movzx eax, byte[out_stride]
        lea r15d, [2*rax + 18]
        imul edi, r15d
        add rdi, qword[symtab]
        call copy_bytes
        imul r14d, r15d
        add r14d, ebx
        mov dword[out_used], r14d
clink_LBB0_585:
        cmp byte[verbose], 1
        jne clink_LBB0_587
        cmp dword[machine], 332
        lea rax, [clink_L_str_26]
        lea rdi, [clink_L_str_27]
        cmove rdi, rax
        call print
        lea rax, [clink_L_str_28]
        lea rdi, [clink_L_str_29]
        cmp byte[rbp - 120], 0
        cmovne rdi, rax
        call print
        mov edi, dword[nsecs]
        call print_num
        lea rdi, [clink_L_str_30]
        call print
        mov edi, dword[nsym]
        call print_num
        lea rdi, [clink_L_str_31]
        call print
        mov edi, dword[out_used]
        call print_num
        lea rdi, [clink_L_str_32]
        call print
clink_LBB0_587:
        xor r15d, r15d
        push 6
        pop rdi
        mov rsi, qword[rbp - 248]
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
        test rax, rax
        jne clink_LBB0_593
        mov r12d, 16384
        push 7
        pop rbx
clink_LBB0_589:
        mov r14d, dword[out_used]
        sub r14d, r15d
        jbe clink_LBB0_591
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
        je clink_LBB0_589
        jmp clink_LBB0_592
clink_LBB0_591:
        push 8
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
        test rax, rax
        je clink_LBB0_594
clink_LBB0_592:
        push 9
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
clink_LBB0_593:
        lea rdi, [clink_L_str_14]
        jmp clink_LBB0_299
clink_LBB0_594:
        cmp byte[verbose], 1
        jne clink_LBB0_60
        lea rdi, [clink_L_str_15]
        call print
        mov rdi, qword[rbp - 248]
        call print
        lea rdi, [clink_L_str_12]
        call print
        jmp clink_LBB0_60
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
        cmp sil, 26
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
equal_bytes:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor edx, edx
        push 1
        pop rax
clink_LBB8_1:
        cmp ecx, edx
        je clink_LBB8_4
        mov r8b, byte[rdi + rdx]
        cmp r8b, byte[rsi + rdx]
        lea rdx, [rdx + 1]
        je clink_LBB8_1
        xor eax, eax
clink_LBB8_4:
        pop rbp
        ret
read_module:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        xor r12d, r12d
        cmp ecx, 20
        jb clink_LBB9_28
        mov r14, rdx
        mov r13, rsi
        movzx eax, word[rdx]
        add rdx, 6
        test ax, ax
        cmovne rdx, r14
        movzx esi, word[rdx]
        push 56
        pop r15
        push 20
        pop rbx
        cmovne r15d, ebx
        cmp esi, 34404
        je clink_LBB9_3
        cmp esi, 332
        jne clink_LBB9_28
clink_LBB9_3:
        mov edx, dword[machine]
        test edx, edx
        je clink_LBB9_5
        cmp edx, esi
        jne clink_LBB9_28
clink_LBB9_5:
        mov dword[machine], esi
        test ax, ax
        je clink_LBB9_6
        cmp word[r14 + 16], 0
        jne clink_LBB9_28
        movzx eax, word[r14 + 18]
        test ax, 8194
        jne clink_LBB9_28
        movzx r11d, word[r14 + 2]
        cmp r11d, 65279
        ja clink_LBB9_28
        mov r8d, dword[r14 + 4]
        mov edx, dword[r14 + 8]
        mov r9d, dword[r14 + 12]
        push 18
        pop rbx
clink_LBB9_19:
        mov qword[rdi + 16], r13
        mov dword[rdi + 40], ebx
        test r11d, r11d
        je clink_LBB9_28
        mov eax, 262144
        sub eax, dword[nparts]
        cmp r11d, eax
        ja clink_LBB9_28
        mov r13d, edx
        mov eax, ecx
        sub eax, r15d
        push 40
        pop rsi
        xor edx, edx
        div esi
        cmp r11d, eax
        ja clink_LBB9_22
        mov edx, dword[nmap]
        mov eax, 1048576
        sub eax, edx
        cmp r9d, eax
        jbe clink_LBB9_24
clink_LBB9_22:
        xor r12d, r12d
        jmp clink_LBB9_28
clink_LBB9_6:
        cmp ecx, 56
        jb clink_LBB9_28
        cmp word[r14 + 2], -1
        jne clink_LBB9_28
        cmp word[r14 + 4], 2
        jne clink_LBB9_28
        mov qword[rbp - 80], rdi
        mov qword[rbp - 56], rcx
        lea rdi, [r14 + 12]
        lea rsi, [big_uuid]
        push 16
        pop rdx
        call equal_bytes
        test eax, eax
        je clink_LBB9_28
        cmp dword[r14 + 28], 0
        jne clink_LBB9_28
        cmp dword[r14 + 32], 0
        jne clink_LBB9_28
        cmp dword[r14 + 36], 0
        jne clink_LBB9_28
        cmp dword[r14 + 40], 0
        jne clink_LBB9_28
        mov r8d, dword[r14 + 8]
        mov r11d, dword[r14 + 44]
        mov edx, dword[r14 + 48]
        mov r9d, dword[r14 + 52]
        mov byte[out_stride], 1
        mov rcx, qword[rbp - 56]
        mov rdi, qword[rbp - 80]
        jmp clink_LBB9_19
clink_LBB9_24:
        imul r10d, r11d, 40
        add r10d, r15d
        mov esi, r13d
        test r13d, r13d
        je clink_LBB9_29
        lea eax, [rcx - 4]
        sub eax, esi
        jb clink_LBB9_22
        mov dword[rbp - 44], edx
        cmp esi, r10d
        jb clink_LBB9_22
        xor r12d, r12d
        xor edx, edx
        div ebx
        cmp r9d, eax
        jbe clink_LBB9_30
        jmp clink_LBB9_28
clink_LBB9_29:
        mov dword[rbp - 44], edx
        test r9d, r9d
        jne clink_LBB9_22
clink_LBB9_30:
        mov eax, esi
        lea rdx, [r14 + rax]
        imul ebx, r9d
        mov r12d, esi
        lea rsi, [rdx + rbx]
        mov qword[rdi], rdx
        mov dword[rdi + 24], r9d
        mov qword[rdi + 8], rsi
        test r12d, r12d
        je clink_LBB9_31
        mov esi, dword[rsi]
        mov dword[rdi + 36], esi
        cmp rsi, 4
        jb clink_LBB9_22
        mov edx, ecx
        add rbx, rax
        sub rdx, rbx
        mov r12d, 0
        cmp rdx, rsi
        jge clink_LBB9_34
        jmp clink_LBB9_28
clink_LBB9_31:
        and dword[rdi + 36], 0
clink_LBB9_34:
        mov dword[rbp - 72], r11d
        mov dword[rbp - 60], r10d
        mov dword[rbp - 64], r9d
        mov dword[rbp - 92], r8d
        mov qword[rbp - 80], rdi
        mov qword[rbp - 56], rcx
        lea eax, [rcx + 7]
        shr eax, 3
        mov rcx, qword[regions]
        xor edx, edx
clink_LBB9_35:
        cmp rax, rdx
        je clink_LBB9_36
        mov byte[rcx + rdx], 0
        inc rdx
        jmp clink_LBB9_35
clink_LBB9_36:
        xor r12d, r12d
        mov rdi, qword[rbp - 56]
        xor esi, esi
        mov edx, dword[rbp - 60]
        call claim
        test eax, eax
        je clink_LBB9_28
        mov rbx, qword[rbp - 80]
        mov edx, dword[rbx + 40]
        imul edx, dword[rbp - 64]
        add edx, dword[rbx + 36]
        mov rdi, qword[rbp - 56]
        mov esi, r13d
        call claim
        mov edx, dword[rbp - 64]
        test eax, eax
        mov esi, dword[rbp - 72]
        je clink_LBB9_28
        mov edi, dword[rbp - 44]
        mov dword[rbx + 32], edi
        mov eax, dword[nparts]
        mov dword[rbx + 28], eax
        add edi, edx
        mov dword[nmap], edi
        mov eax, r15d
        add rax, r14
        mov rcx, qword[parts]
        mov qword[rbp - 112], rcx
        mov ecx, esi
        mov qword[rbp - 120], rcx
        push 1
        pop r12
        mov qword[rbp - 136], rax
        mov qword[rbp - 72], rax
        xor eax, eax
clink_LBB9_39:
        cmp rax, qword[rbp - 120]
        je clink_LBB9_28
        mov qword[rbp - 128], rax
        imul r13, rax, 40
        add r13, qword[rbp - 136]
        mov rdi, r13
        push 8
        pop rsi
        call bounded
        mov dword[rbp - 88], eax
        test eax, eax
        mov r8, qword[rbp - 72]
        je clink_LBB9_64
        mov ecx, eax
        cmp byte[r13], 47
        mov rax, r13
        jne clink_LBB9_47
        mov eax, ecx
        xor esi, esi
        push 1
        pop rcx
clink_LBB9_43:
        cmp rax, rcx
        je clink_LBB9_46
        movzx edx, byte[r8 + rcx]
        lea edi, [rdx - 58]
        cmp dil, -10
        jb clink_LBB9_64
        imul esi, esi, 10
        add esi, edx
        add esi, -48
        inc rcx
        jmp clink_LBB9_43
clink_LBB9_46:
        mov rdi, qword[rbp - 80]
        lea rdx, [rbp - 88]
        call long_name
        test rax, rax
        je clink_LBB9_64
clink_LBB9_47:
        mov ecx, dword[r13 + 36]
        mov dword[rbp - 44], ecx
        not ecx
        test ecx, 15728640
        je clink_LBB9_64
        cmp word[r13 + 34], 0
        jne clink_LBB9_64
        mov ecx, dword[nparts]
        lea edx, [rcx + 1]
        mov dword[nparts], edx
        imul r15, rcx, 88
        mov rcx, qword[rbp - 112]
        mov qword[rcx + r15 + 16], rax
        mov eax, dword[rbp - 88]
        mov dword[rcx + r15 + 32], eax
        mov edx, dword[rbp - 44]
        mov eax, edx
        and eax, -16777217
        mov dword[rcx + r15 + 40], eax
        mov eax, dword[rbp - 92]
        mov dword[rcx + r15 + 56], eax
        mov eax, dword[r13 + 16]
        mov dword[rbp - 84], eax
        mov eax, dword[r13 + 20]
        mov qword[rbp - 104], rax
        test rax, rax
        sete al
        test dl, dl
        sets cl
        test cl, al
        jne clink_LBB9_51
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 104]
        mov edx, dword[rbp - 84]
        call claim
        test eax, eax
        je clink_LBB9_64
clink_LBB9_51:
        mov esi, dword[r13 + 24]
        movzx ebx, word[r13 + 32]
        test byte[r13 + 39], 1
        jne clink_LBB9_52
        mov dword[rbp - 48], esi
        test ebx, ebx
        jne clink_LBB9_60
        xor ebx, ebx
        mov r13b, 1
        mov dword[rbp - 48], esi
        jmp clink_LBB9_67
clink_LBB9_52:
        mov rax, qword[rbp - 56]
        sub eax, esi
        setb cl
        cmp ebx, 65535
        jne clink_LBB9_64
        cmp esi, dword[rbp - 60]
        jb clink_LBB9_64
        test cl, cl
        jne clink_LBB9_64
        cmp eax, 10
        jb clink_LBB9_64
        mov ebx, dword[r14 + rsi]
        cmp ebx, 65536
        jb clink_LBB9_64
        cmp dword[r14 + rsi + 4], 0
        jne clink_LBB9_64
        cmp word[r14 + rsi + 8], 0
        jne clink_LBB9_64
        dec ebx
        lea eax, [rsi + 10]
        mov dword[rbp - 48], eax
clink_LBB9_60:
        mov eax, dword[rbp - 48]
        cmp eax, dword[rbp - 60]
        jb clink_LBB9_64
        mov rax, qword[rbp - 56]
        sub eax, dword[rbp - 48]
        jb clink_LBB9_64
        cmp byte[rbp - 44], 0
        sets cl
        xor edx, edx
        push 10
        pop rdi
        div edi
        test ebx, ebx
        sete r13b
        setne dl
        test cl, dl
        jne clink_LBB9_64
        cmp ebx, eax
        ja clink_LBB9_64
clink_LBB9_67:
        bt dword[rbp - 44], 24
        mov eax, ebx
        adc eax, 0
        imul edx, eax, 10
        mov rdi, qword[rbp - 56]
        call claim
        mov rdx, qword[rbp - 72]
        test eax, eax
        je clink_LBB9_64
        add r15, qword[rbp - 112]
        mov rsi, qword[rbp - 104]
        add rsi, r14
        mov eax, dword[rbp - 84]
        test eax, eax
        mov ecx, 0
        cmove rsi, rcx
        cmp byte[rbp - 44], 0
        mov dword[r15 + 60], eax
        cmovs rsi, rcx
        mov eax, dword[rbp - 48]
        add rax, r14
        test r13b, r13b
        cmovne rax, rcx
        mov qword[r15], rsi
        mov qword[r15 + 8], rax
        mov dword[r15 + 72], ebx
        mov rax, qword[rbp - 80]
        mov eax, dword[rax + 32]
        mov dword[r15 + 76], eax
        mov eax, dword[rbp - 64]
        mov dword[r15 + 80], eax
        mov rax, qword[rbp - 128]
        inc rax
        add rdx, 40
        mov qword[rbp - 72], rdx
        jmp clink_LBB9_39
clink_LBB9_64:
        xor r12d, r12d
        mov rax, qword[rbp - 128]
        cmp rax, qword[rbp - 120]
        setae r12b
clink_LBB9_28:
        mov eax, r12d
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
        sub rsp, 40
        mov ecx, dword[module_count]
        mov eax, dword[tracked]
        mov r15, qword[regions]
        mov r14, qword[parts]
        mov r13d, dword[machine]
        mov qword[rbp - 56], rcx
clink_LBB10_1:
        cmp rax, rcx
        jae clink_LBB10_2
        lea rsi, [rax + 1]
        mov dword[tracked], esi
        imul rax, rax, 48
        lea rdx, [mods]
        lea r12, [rdx + rax]
        mov qword[rbp - 64], rsi
        cmp rsi, rcx
        lea rax, [rax + rdx + 76]
        lea rcx, [nparts]
        cmove rax, rcx
        mov eax, dword[rax]
        xor ecx, ecx
clink_LBB10_4:
        mov edx, dword[r12 + 24]
        cmp rcx, rdx
        jae clink_LBB10_5
        mov byte[r15 + rcx], 0
        inc rcx
        jmp clink_LBB10_4
clink_LBB10_5:
        mov ecx, dword[r12 + 28]
clink_LBB10_6:
        cmp rcx, rax
        jae clink_LBB10_7
        imul rdx, rcx, 88
        add rdx, r14
        xor esi, esi
        xor edi, edi
clink_LBB10_11:
        mov r8d, dword[rdx + 72]
        cmp rdi, r8
        jae clink_LBB10_20
        cmp r13d, 34404
        sete r11b
        mov r8, qword[rdx + 8]
        mov r10d, esi
        and r10d, -2
        movzx r9d, word[r8 + r10 + 8]
        cmp r9w, 15
        sete bl
        test r9w, r9w
        je clink_LBB10_19
        and bl, r11b
        jne clink_LBB10_19
        mov r8d, dword[r8 + r10 + 4]
        cmp r13d, 332
        sete r10b
        cmp r9w, 20
        sete r9b
        and r9b, r10b
        cmp r8d, -1
        sete r10b
        test r9b, r10b
        jne clink_LBB10_19
        cmp r8d, dword[r12 + 24]
        jae clink_LBB10_16
        mov byte[r15 + r8], 1
clink_LBB10_19:
        inc rdi
        add rsi, 10
        jmp clink_LBB10_11
clink_LBB10_20:
        inc rcx
        jmp clink_LBB10_6
clink_LBB10_7:
        xor ebx, ebx
        mov qword[rbp - 72], r14
clink_LBB10_8:
        mov ecx, dword[r12 + 24]
        sub ecx, ebx
        jbe clink_LBB10_9
        mov eax, dword[r12 + 40]
        mov esi, eax
        imul esi, ebx
        add rsi, qword[r12]
        lea edx, [rax - 1]
        movzx r14d, byte[rdx + rsi]
        cmp ecx, r14d
        jbe clink_LBB10_16
        lea ecx, [rax - 2]
        cmp byte[rsi + rcx], 2
        jne clink_LBB10_35
        cmp eax, 20
        jne clink_LBB10_25
        mov eax, dword[rsi + 12]
        jmp clink_LBB10_26
clink_LBB10_25:
        movzx eax, word[rsi + 12]
        mov cl, 1
        cmp eax, 65533
        ja clink_LBB10_30
clink_LBB10_26:
        mov cl, 1
        test eax, eax
        jne clink_LBB10_30
        cmp dword[rsi + 8], 0
        jne clink_LBB10_30
        mov eax, ebx
        cmp byte[r15 + rax], 0
        je clink_LBB10_35
        xor ecx, ecx
clink_LBB10_30:
        mov dword[rbp - 44], ecx
        mov rdi, r12
        lea rdx, [rbp - 48]
        call input_name
        test rax, rax
        je clink_LBB10_16
        mov edx, dword[rbp - 48]
        test edx, edx
        je clink_LBB10_16
        lea rdi, [symbols]
        mov rsi, rax
        push 1
        pop rcx
        call lookup
        test rax, rax
        je clink_LBB10_16
        cmp byte[rbp - 44], 0
        je clink_LBB10_35
        mov dword[rax + 12], 1
clink_LBB10_35:
        add ebx, r14d
        inc ebx
        mov r14, qword[rbp - 72]
        jmp clink_LBB10_8
clink_LBB10_9:
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        jmp clink_LBB10_1
clink_LBB10_16:
        xor eax, eax
clink_LBB10_17:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB10_2:
        push 1
        pop rax
        jmp clink_LBB10_17
decimal:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor r8d, r8d
        xor esi, esi
clink_LBB11_1:
        cmp rcx, r8
        je clink_LBB11_6
        movzx eax, byte[rdi + r8]
        lea r9d, [rax - 48]
        cmp r9b, 9
        ja clink_LBB11_7
        cmp esi, 6710886
        ja clink_LBB11_4
        imul esi, esi, 10
        inc r8
        add esi, eax
        add esi, -48
        jmp clink_LBB11_1
clink_LBB11_6:
        mov r8d, ecx
clink_LBB11_7:
        xor eax, eax
        test r8d, r8d
        je clink_LBB11_13
        cmp esi, 67108864
        ja clink_LBB11_13
        mov r8d, r8d
clink_LBB11_10:
        cmp r8, rcx
        jae clink_LBB11_12
        cmp byte[rdi + r8], 32
        lea r8, [r8 + 1]
        je clink_LBB11_10
        jmp clink_LBB11_13
clink_LBB11_4:
        xor eax, eax
        jmp clink_LBB11_13
clink_LBB11_12:
        mov dword[rdx], esi
        push 1
        pop rax
clink_LBB11_13:
        pop rbp
        ret
lookup:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 44], ecx
        mov r14, rdi
        lea r12, [rbp - 60]
        mov dword[r12], edx
        mov rdi, rsi
        mov rsi, r12
        call external_name
        mov r13d, dword[r12]
        mov qword[rbp - 56], rax
        mov rdi, rax
        mov esi, r13d
        call name_hash
        mov r12d, eax
        mov rbx, qword[r14 + 8]
clink_LBB12_1:
        mov eax, dword[r14 + 16]
        and eax, r12d
        mov ecx, dword[rbx + 4*rax]
        test ecx, ecx
        je clink_LBB12_3
        mov r15, qword[r14]
        jmp clink_LBB12_7
clink_LBB12_3:
        cmp dword[rbp - 44], 0
        je clink_LBB12_4
        mov ecx, dword[r14 + 20]
        cmp rcx, 1048576
        je clink_LBB12_4
        lea edx, [rcx + 1]
        mov dword[r14 + 20], edx
        mov dword[rbx + 4*rax], edx
        mov r15, qword[r14]
        shl rcx, 4
        mov rdx, qword[rbp - 56]
        mov qword[r15 + rcx], rdx
        mov dword[r15 + rcx + 8], r13d
        and dword[r15 + rcx + 12], 0
        mov ecx, dword[rbx + 4*rax]
clink_LBB12_7:
        mov eax, ecx
        shl rax, 4
        cmp dword[r15 + rax - 8], r13d
        jne clink_LBB12_9
        add r15, rax
        mov rdi, qword[r15 - 16]
        mov rsi, qword[rbp - 56]
        mov edx, r13d
        call equal_bytes
        test eax, eax
        jne clink_LBB12_10
clink_LBB12_9:
        inc r12d
        jmp clink_LBB12_1
clink_LBB12_4:
        xor eax, eax
        jmp clink_LBB12_11
clink_LBB12_10:
        add r15, -16
        mov rax, r15
clink_LBB12_11:
        add rsp, 24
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
clink_LBB13_1:
        mov eax, ecx
        lea ecx, [rax + rax]
        cmp eax, edi
        jb clink_LBB13_1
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
        je clink_LBB14_2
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
clink_LBB14_2:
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
        jb clink_LBB15_1
        mov eax, dword[rdi + 36]
        sub eax, esi
        jbe clink_LBB15_1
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
        jmp clink_LBB15_4
clink_LBB15_1:
        xor ebx, ebx
clink_LBB15_4:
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
clink_LBB16_1:
        cmp rcx, rax
        je clink_LBB16_4
        cmp byte[rdi + rax], 0
        je clink_LBB16_5
        inc rax
        jmp clink_LBB16_1
clink_LBB16_4:
        mov eax, ecx
clink_LBB16_5:
        pop rbp
        ret
directory_word:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        cmp esi, 8
        jne clink_LBB17_3
        mov rdi, rbx
        call be32
        test eax, eax
        je clink_LBB17_3
        push -1
        pop rax
        pop rbx
        pop r14
        pop rbp
        ret
clink_LBB17_3:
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
external_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        cmp dword[rsi], 8
        jne clink_LBB19_3
        mov r14, rsi
        lea rsi, [clink_L_str_24]
        push 8
        pop rdx
        mov rdi, rbx
        call equal_bytes
        test eax, eax
        je clink_LBB19_3
        mov dword[r14], 7
        inc rbx
clink_LBB19_3:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
name_hash:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov ecx, -2128831035
        xor edx, edx
clink_LBB20_1:
        cmp eax, edx
        je clink_LBB20_3
        movzx esi, byte[rdi + rdx]
        xor ecx, esi
        imul ecx, ecx, 16777619
        inc rdx
        jmp clink_LBB20_1
clink_LBB20_3:
        mov eax, ecx
        shr eax, 16
        xor eax, ecx
        pop rbp
        ret
claim:
        push 1
        pop rax
        test edx, edx
        je clink_LBB21_3
        sub edi, esi
        setb cl
        cmp edx, edi
        seta dil
        or dil, cl
        je clink_LBB21_4
        xor eax, eax
clink_LBB21_3:
        ret
clink_LBB21_4:
        push rbp
        mov rbp, rsp
        push rbx
        mov r9, qword[regions]
        push 8
        pop r10
        push -1
        pop r11
clink_LBB21_5:
        test edx, edx
        je clink_LBB21_8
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
        jne clink_LBB21_7
        or bl, r8b
        mov byte[r9 + rcx], bl
        add esi, edi
        sub edx, edi
        jmp clink_LBB21_5
clink_LBB21_7:
        xor eax, eax
clink_LBB21_8:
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
        cmp ecx, edx
        ja clink_LBB22_3
        add ecx, r14d
        mov dword[out_used], ecx
        test r14, r14
        je clink_LBB22_3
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
clink_LBB22_3:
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
        je clink_LBB23_2
        push 8
        pop rsi
        mov rdi, r14
        call bounded
        jmp clink_LBB23_3
clink_LBB23_2:
        mov eax, dword[str_start]
        add rax, qword[result]
        mov r14d, dword[r14 + 4]
        add r14, rax
        mov rdi, r14
        call length
clink_LBB23_3:
        mov dword[rbx], eax
        mov rax, r14
        pop rbx
        pop r14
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
clink_LBB24_1:
        test ebx, ebx
        je clink_LBB24_4
        mov r15d, ebx
        mov rdi, r14
        mov rsi, r15
        call console_out
        test rax, rax
        jle clink_LBB24_4
        add r14, rax
        sub ebx, eax
        cmp rax, r15
        jle clink_LBB24_1
clink_LBB24_4:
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
clink_LBB25_1:
        mov eax, ecx
        xor edx, edx
        div esi
        or dl, 48
        mov byte[rbp + r8 - 1], dl
        dec r8
        cmp ecx, 9
        mov ecx, eax
        ja clink_LBB25_1
        mov esi, r8d
        neg esi
        add rdi, r8
        call print_name
        add rsp, 16
        pop rbp
        ret
set_section:
        push rbp
        mov rbp, rsp
        cmp byte[out_stride], 1
        jne clink_LBB26_2
        mov eax, esi
        shr eax, 16
        mov byte[rdi + 14], al
        mov eax, esi
        shr eax, 24
        mov byte[rdi + 15], al
clink_LBB26_2:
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
        db 85,115,97,103,101,58,32,99,108,105,110,107,32,91,45,111,32,111,117,116,112,117,116,46,111,98,106,93,32,91,45,118,124,45,45,118,101,114,98,111,115,101,93,32,91,45,45,110,111,45,117,110,100,101,102,105,110,101,100,93,32,102,105,108,101,46,111,98,106,32,46,46,46,10,76,105,110,107,32,105,51,56,54,32,111,114,32,65,77,68,54,52,32,67,79,70,70,32,97,110,100,32,66,105,103,79,98,106,32,105,110,112,117,116,115,32,102,111,114,32,111,110,101,32,109,97,99,104,105,110,101,46,10,83,101,97,114,99,104,32,105,110,100,101,120,101,100,32,46,97,32,97,110,100,32,46,108,105,98,32,97,114,99,104,105,118,101,115,32,105,110,32,99,111,109,109,97,110,100,32,111,114,100,101,114,46,10,45,76,32,100,105,114,32,32,45,108,110,97,109,101,32,40,108,105,98,110,97,109,101,46,97,41,32,32,45,108,58,102,105,108,101,110,97,109,101,32,40,101,120,97,99,116,32,108,105,98,114,97,114,121,32,110,97,109,101,41,10,45,45,110,111,45,117,110,100,101,102,105,110,101,100,32,100,105,97,103,110,111,115,101,115,32,117,110,114,101,115,111,108,118,101,100,32,114,101,108,111,99,97,116,105,111,110,115,32,98,101,102,111,114,101,32,119,114,105,116,105,110,103,46,10,68,101,102,97,117,108,116,32,111,117,116,112,117,116,58,32,97,46,111,117,116,46,111,98,106,10,0
clink_L_str_17:
        db 1 dup 0
clink_L_str_18:
        db 108,105,98,0
clink_L_str_19:
        db 33,60,97,114,99,104,62,10,0
clink_L_str_20:
        db 82,101,97,100,32,0
clink_L_str_21:
        db 47,83,89,77,54,52,47,0
clink_L_str_22:
        db 99,108,105,110,107,58,32,97,114,99,104,105,118,101,32,105,110,100,101,120,32,109,105,115,115,105,110,103,44,32,114,117,110,32,114,97,110,108,105,98,10,0
clink_L_str_23:
        db 69,120,116,114,97,99,116,32,0
clink_L_str_24:
        db 95,69,88,80,79,82,84,83,0
        align 16
big_uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
clink_L_str_25:
        db 85,110,100,101,102,105,110,101,100,32,115,121,109,98,111,108,115,32,102,111,117,110,100,44,32,97,98,111,114,116,105,110,103,10,85,110,100,101,102,105,110,101,100,58,10,0
clink_L_str_26:
        db 105,51,56,54,32,0
clink_L_str_27:
        db 65,77,68,54,52,32,0
clink_L_str_28:
        db 66,105,103,79,98,106,58,32,0
clink_L_str_29:
        db 67,79,70,70,58,32,0
clink_L_str_30:
        db 32,115,101,99,116,105,111,110,115,44,32,0
clink_L_str_31:
        db 32,115,121,109,98,111,108,32,114,101,99,111,114,100,115,44,32,0
clink_L_str_32:
        db 32,98,121,116,101,115,10,0
clink_L_str_33:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
clink_L_str_34:
        db 99,108,105,110,107,58,32,100,117,112,108,105,99,97,116,101,32,101,120,116,101,114,110,97,108,32,100,101,102,105,110,105,116,105,111,110,58,32,0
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
        align 4
in_used:
        rb 4
        align 16
mods:
        rb 12288
        align 8
members:
        rb 8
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
        align 4
machine:
        rb 4
        align 4
out_stride:
        rb 1
        align 4
nmap:
        rb 4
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
