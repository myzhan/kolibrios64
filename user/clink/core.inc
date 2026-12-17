; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov qword[rbp - 184], 0
        mov r13d, 0
        test rdi, rdi
        je clink_LBB0_22
        push 1
        pop rax
        xor r13d, r13d
        lea rbx, [arguments]
        lea rcx, [paths]
        xor edx, edx
clink_LBB0_2:
        mov r8b, byte[rdi]
        test r8b, r8b
        je clink_LBB0_22
        lea rsi, [rbx + rdx]
        jmp clink_LBB0_4
clink_LBB0_370:
        mov r8b, byte[rdi + 1]
        inc rdi
clink_LBB0_4:
        cmp r8b, 9
        je clink_LBB0_370
        movzx r9d, r8b
        cmp r9d, 32
        je clink_LBB0_370
        test r9d, r9d
        je clink_LBB0_22
        xor r10d, r10d
        mov r9, rdx
clink_LBB0_8:
        test r8b, r8b
        je clink_LBB0_19
        test r10d, r10d
        je clink_LBB0_10
        cmp r8b, 34
        jne clink_LBB0_13
        jmp clink_LBB0_17
clink_LBB0_10:
        cmp r8b, 34
        je clink_LBB0_17
        movzx r11d, r8b
        cmp r11d, 9
        je clink_LBB0_19
        cmp r11d, 32
        je clink_LBB0_19
clink_LBB0_13:
        cmp r8b, 32
        jb clink_LBB0_369
        cmp r9, 4094
        jg clink_LBB0_369
        mov byte[r9 + rbx], r8b
        inc r9
        jmp clink_LBB0_18
clink_LBB0_17:
        xor r10d, 1
clink_LBB0_18:
        mov r8b, byte[rdi + 1]
        inc rdi
        jmp clink_LBB0_8
clink_LBB0_19:
        test r10d, r10d
        jne clink_LBB0_369
        cmp r9, rdx
        je clink_LBB0_369
        mov byte[r9 + rbx], 0
        inc r9
        mov qword[rcx + 8*r13], rsi
        inc r13
        mov rdx, r9
        jmp clink_LBB0_2
clink_LBB0_22:
        xor r12d, r12d
        mov qword[rbp - 48], 0
        xor r15d, r15d
clink_LBB0_23:
        mov r14d, r12d
        cmp r15d, r13d
        jge clink_LBB0_38
        movsxd rax, r15d
        lea rcx, [paths]
        mov rbx, qword[rcx + 8*rax]
        mov rdi, rbx
        lea rsi, [clink_L_str]
        call same
        test eax, eax
        jne clink_LBB0_27
        mov rdi, rbx
        lea rsi, [clink_L_str_1]
        call same
        test eax, eax
        jne clink_LBB0_27
        mov rdi, rbx
        lea rsi, [clink_L_str_2]
        call same
        test eax, eax
        jne clink_LBB0_27
        mov rdi, rbx
        lea rsi, [clink_L_str_3]
        call same
        test eax, eax
        jne clink_LBB0_29
        mov rdi, rbx
        lea rsi, [clink_L_str_4]
        call same
        test eax, eax
        jne clink_LBB0_29
        mov rdi, rbx
        lea rsi, [clink_L_str_5]
        call same
        test eax, eax
        je clink_LBB0_32
clink_LBB0_29:
        push 1
        pop rax
        mov qword[rbp - 184], rax
clink_LBB0_37:
        inc r15d
        jmp clink_LBB0_23
clink_LBB0_32:
        mov rdi, rbx
        lea rsi, [clink_L_str_6]
        call same
        test eax, eax
        je clink_LBB0_36
        inc r15d
        cmp r15d, r13d
        je clink_LBB0_40
        cmp qword[rbp - 48], 0
        jne clink_LBB0_40
        movsxd rax, r15d
        lea rcx, [paths]
        mov rax, qword[rcx + 8*rax]
        mov qword[rbp - 48], rax
        jmp clink_LBB0_37
clink_LBB0_36:
        inc r12d
        lea rax, [paths]
        mov qword[rax + 8*r14], rbx
        jmp clink_LBB0_37
clink_LBB0_38:
        test r12d, r12d
        je clink_LBB0_27
        mov rax, qword[rbp - 48]
        test rax, rax
        lea r13, [clink_L_str_7]
        cmovne r13, rax
        cmp r12d, 256
        ja clink_LBB0_40
        lea rcx, [r13 - 1]
        lea r8, [r13 + 1]
        lea rsi, [parts]
        xor ebx, ebx
        mov qword[rbp - 168], r14
        mov qword[rbp - 104], rcx
        mov qword[rbp - 96], r8
clink_LBB0_42:
        cmp rbx, r14
        je clink_LBB0_43
        lea rax, [paths]
        mov rdi, qword[rax + 8*rbx]
        mov rsi, r8
clink_LBB0_54:
        mov rax, rsi
        mov dl, byte[rcx + 1]
        inc rcx
        inc rsi
        cmp dl, 47
        je clink_LBB0_54
        mov qword[rbp - 48], rbx
        lea rcx, [rdi - 1]
clink_LBB0_56:
        cmp byte[rcx + 1], 47
        lea rcx, [rcx + 1]
        je clink_LBB0_56
        jmp clink_LBB0_57
clink_LBB0_59:
        inc rcx
        mov dl, byte[rax]
        inc rax
clink_LBB0_57:
        test dl, dl
        je clink_LBB0_60
        movzx esi, dl
        add dl, -65
        lea r8d, [rsi + 32]
        cmp dl, 26
        cmovae r8d, esi
        movzx edx, byte[rcx]
        lea esi, [rdx - 65]
        lea r9d, [rdx + 32]
        cmp sil, 26
        cmovae r9d, edx
        cmp r8d, r9d
        jne clink_LBB0_61
        jmp clink_LBB0_59
clink_LBB0_60:
        cmp byte[rcx], 0
        je clink_LBB0_71
clink_LBB0_61:
        mov ebx, dword[in_used]
        lea rax, [inputs]
        lea r12, [rax + rbx]
        mov edx, 786432
        sub edx, ebx
        mov rsi, r12
        call load_bounded
        cmp rax, 20
        jl clink_LBB0_71
        cmp word[r12], -31132
        jne clink_LBB0_71
        cmp word[r12 + 16], 0
        jne clink_LBB0_71
        mov r9, rax
        add dword[in_used], r9d
        movzx eax, word[r12 + 2]
        test eax, eax
        je clink_LBB0_71
        mov r15d, dword[nparts]
        mov ecx, 1024
        sub ecx, r15d
        cmp ecx, eax
        jb clink_LBB0_71
        imul r14d, eax, 40
        add r14d, 20
        cmp r14d, r9d
        ja clink_LBB0_71
        mov r10d, dword[r12 + 12]
        mov edx, dword[nmap]
        mov ecx, 16384
        mov qword[rbp - 56], rdx
        sub ecx, edx
        cmp r10d, ecx
        ja clink_LBB0_71
        mov ecx, dword[r12 + 8]
        test rcx, rcx
        je clink_LBB0_72
        cmp ecx, r14d
        jb clink_LBB0_71
        imul rdx, r10, 18
        lea rsi, [rcx + rdx]
        add rsi, 4
        mov edi, r9d
        mov rdx, rcx
        cmp rsi, rdi
        ja clink_LBB0_71
        jmp clink_LBB0_74
clink_LBB0_72:
        test r10d, r10d
        jne clink_LBB0_71
        xor edx, edx
clink_LBB0_74:
        mov r11, qword[rbp - 48]
        shl r11, 5
        lea rsi, [mods]
        add r11, rsi
        lea r8, [r12 + rdx]
        imul esi, r10d, 18
        lea rdi, [r8 + rsi]
        mov qword[r11], r8
        mov dword[r11 + 16], r10d
        mov qword[r11 + 8], rdi
        test rcx, rcx
        je clink_LBB0_75
        mov ecx, dword[rdi]
        mov dword[r11 + 28], ecx
        cmp rcx, 4
        jb clink_LBB0_71
        mov edi, r9d
        add rdx, rsi
        mov qword[rbp - 136], rdi
        mov rsi, rdi
        sub rsi, rdx
        cmp rsi, rcx
        jl clink_LBB0_71
        jmp clink_LBB0_78
clink_LBB0_75:
        and dword[r11 + 28], 0
        mov ecx, r9d
        mov qword[rbp - 136], rcx
clink_LBB0_78:
        mov qword[rbp - 200], r13
        mov rcx, qword[rbp - 56]
        mov dword[r11 + 24], ecx
        mov dword[r11 + 20], r15d
        add ecx, r10d
        mov dword[nmap], ecx
        lea rcx, [r12 + 20]
        mov qword[rbp - 64], rcx
        mov edx, eax
        lea rax, [inputs]
        lea r13, [rbx + rax]
        add r13, 21
        xor edi, edi
        mov qword[rbp - 72], r9
        mov qword[rbp - 144], r10
        mov qword[rbp - 128], r11
        mov qword[rbp - 176], rdx
clink_LBB0_79:
        cmp rdi, rdx
        je clink_LBB0_112
        mov qword[rbp - 88], rdi
        imul rbx, rdi, 40
        add rbx, qword[rbp - 64]
        mov rdi, rbx
        push 8
        pop rsi
        call bounded
        mov dword[rbp - 152], eax
        test eax, eax
        je clink_LBB0_71
        mov ecx, eax
        cmp byte[rbx], 47
        mov rax, rbx
        jne clink_LBB0_87
        mov eax, ecx
        dec rax
        xor ecx, ecx
        xor esi, esi
clink_LBB0_83:
        cmp rax, rcx
        je clink_LBB0_86
        movzx edx, byte[r13 + rcx]
        lea edi, [rdx - 58]
        cmp dil, -10
        jb clink_LBB0_71
        imul esi, esi, 10
        add esi, edx
        add esi, -48
        inc rcx
        jmp clink_LBB0_83
clink_LBB0_86:
        mov rdi, qword[rbp - 128]
        lea rdx, [rbp - 152]
        call long_name
        test rax, rax
        je clink_LBB0_71
clink_LBB0_87:
        mov edi, dword[rbx + 36]
        mov ecx, edi
        not ecx
        test ecx, 15728640
        je clink_LBB0_71
        cmp word[rbx + 34], 0
        jne clink_LBB0_71
        lea ecx, [r15 + 1]
        mov dword[nparts], ecx
        mov edx, r15d
        imul rsi, rdx, 88
        lea rdx, [parts]
        mov qword[rsi + rdx + 16], rax
        mov eax, dword[rbp - 152]
        mov dword[rsi + rdx + 32], eax
        mov eax, edi
        and eax, -16777217
        mov dword[rsi + rdx + 40], eax
        mov eax, dword[r12 + 4]
        mov dword[rsi + rdx + 56], eax
        mov r9d, dword[rbx + 16]
        mov r8d, dword[rbx + 20]
        test r9, r9
        setne al
        test dil, dil
        setns r10b
        and r10b, al
        cmp r10b, 1
        jne clink_LBB0_92
        cmp r8d, r14d
        jb clink_LBB0_71
        lea rax, [r9 + r8]
        cmp rax, qword[rbp - 136]
        ja clink_LBB0_71
clink_LBB0_92:
        lea rax, [parts]
        add rsi, rax
        mov r11d, dword[rbx + 24]
        movzx ebx, word[rbx + 32]
        bt edi, 24
        jb clink_LBB0_93
        test ebx, ebx
        jne clink_LBB0_101
        mov dword[rsi + 60], r9d
        add r8, r12
        test r10b, r10b
        mov eax, 0
        cmove r8, rax
        mov qword[rsi], r8
        jmp clink_LBB0_110
clink_LBB0_93:
        mov rax, qword[rbp - 72]
        sub eax, r11d
        setb dl
        cmp ebx, 65535
        jne clink_LBB0_71
        cmp r11d, r14d
        jb clink_LBB0_71
        test dl, dl
        jne clink_LBB0_71
        cmp eax, 10
        jb clink_LBB0_71
        mov ebx, dword[r12 + r11]
        cmp ebx, 65536
        jb clink_LBB0_71
        cmp dword[r12 + r11 + 4], 0
        jne clink_LBB0_71
        cmp word[r12 + r11 + 8], 0
        jne clink_LBB0_71
        dec ebx
        add r11d, 10
clink_LBB0_101:
        cmp r11d, r14d
        jb clink_LBB0_71
        mov rax, qword[rbp - 72]
        sub eax, r11d
        jb clink_LBB0_71
        xor edx, edx
        push 10
        pop r15
        div r15d
        cmp ebx, eax
        ja clink_LBB0_71
        test dil, dil
        jns clink_LBB0_106
        test ebx, ebx
        jne clink_LBB0_71
clink_LBB0_106:
        add r8, r12
        test r10b, r10b
        mov eax, 0
        cmove r8, rax
        mov dword[rsi + 60], r9d
        mov qword[rsi], r8
        test ebx, ebx
        je clink_LBB0_110
        mov eax, r11d
        add rax, r12
        jmp clink_LBB0_111
clink_LBB0_110:
        xor ebx, ebx
        xor eax, eax
clink_LBB0_111:
        mov r10, qword[rbp - 144]
        mov rdx, qword[rbp - 176]
        mov rdi, qword[rbp - 88]
        mov qword[rsi + 8], rax
        mov dword[rsi + 72], ebx
        mov rax, qword[rbp - 56]
        mov dword[rsi + 76], eax
        mov dword[rsi + 80], r10d
        inc rdi
        add r13, 40
        mov r15d, ecx
        jmp clink_LBB0_79
clink_LBB0_112:
        cmp dword[rbp - 184], 0
        mov rbx, qword[rbp - 48]
        je clink_LBB0_114
        lea rdi, [clink_L_str_10]
        call print
        lea rax, [paths]
        mov rdi, qword[rax + 8*rbx]
        call print
        lea rdi, [clink_L_str_9]
        call print
clink_LBB0_114:
        inc rbx
        mov r13, qword[rbp - 200]
        lea rsi, [parts]
        mov r14, qword[rbp - 168]
        mov rcx, qword[rbp - 104]
        mov r8, qword[rbp - 96]
        jmp clink_LBB0_42
clink_LBB0_27:
        call usage
clink_LBB0_368:
        xor eax, eax
clink_LBB0_369:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB0_71:
        lea rdi, [clink_L_str_8]
        call print
        lea rax, [paths]
        mov rcx, qword[rbp - 48]
        mov rdi, qword[rax + 8*rcx]
        call print
        lea rdi, [clink_L_str_9]
clink_LBB0_136:
        call print
clink_LBB0_40:
        push 1
        pop rax
        jmp clink_LBB0_369
clink_LBB0_43:
        xor eax, eax
        lea rdi, [nparts]
        mov qword[rbp - 200], r13
clink_LBB0_44:
        cmp rax, r14
        je clink_LBB0_45
        lea r8, [rax + 1]
        mov rcx, r8
        shl rcx, 5
        cmp r8, r14
        lea rdx, [mods]
        lea rcx, [rcx + rdx + 20]
        cmove rcx, rdi
        mov r9d, dword[rcx]
        shl rax, 5
        lea rbx, [rdx + rax]
        mov r13d, dword[rax + rdx + 16]
        mov eax, dword[rax + rdx + 20]
        sub r9d, eax
        imul r14, rax, 88
        add r14, rsi
        lea r10d, [rax - 1]
        xor r15d, r15d
clink_LBB0_116:
        mov edx, r13d
        sub edx, r15d
        jbe clink_LBB0_117
        mov rax, qword[rbx]
        imul edi, r15d, 18
        movzx ecx, byte[rax + rdi + 17]
        cmp edx, ecx
        jbe clink_LBB0_135
        lea rsi, [rax + rdi]
        movzx eax, word[rax + rdi + 12]
        add r15d, ecx
        inc r15d
        test rax, rax
        je clink_LBB0_116
        cmp r9d, eax
        jb clink_LBB0_116
        imul rdx, rax, 88
        lea r12, [r14 + rdx]
        test byte[r14 + rdx - 47], 16
        je clink_LBB0_116
        mov dl, byte[rsi + 16]
        mov edi, edx
        xor dil, 3
        xor cl, 1
        or cl, dil
        jne clink_LBB0_131
        movzx ecx, byte[rsi + 32]
        test ecx, ecx
        je clink_LBB0_116
        cmp cl, 7
        ja clink_LBB0_135
        cmp dword[r12 - 44], 0
        jne clink_LBB0_135
        mov dword[r12 - 44], ecx
        cmp ecx, 5
        jne clink_LBB0_116
        movzx ecx, word[rsi + 30]
        test ecx, ecx
        je clink_LBB0_135
        cmp r9d, ecx
        jb clink_LBB0_135
        cmp cx, ax
        je clink_LBB0_135
        add ecx, r10d
        mov dword[r12 - 40], ecx
        jmp clink_LBB0_116
clink_LBB0_131:
        cmp dl, 2
        jne clink_LBB0_116
        cmp qword[r12 - 64], 0
        jne clink_LBB0_116
        lea rdx, [r12 - 52]
        mov rdi, rbx
        mov qword[rbp - 64], rdx
        mov qword[rbp - 48], r8
        mov dword[rbp - 88], r9d
        mov dword[rbp - 56], r10d
        call input_name
        mov r10d, dword[rbp - 56]
        mov r9d, dword[rbp - 88]
        mov r8, qword[rbp - 48]
        mov qword[r12 - 64], rax
        test rax, rax
        je clink_LBB0_135
        mov rax, qword[rbp - 64]
        cmp dword[rax], 0
        jne clink_LBB0_116
        jmp clink_LBB0_135
clink_LBB0_117:
        mov rax, r8
        lea rsi, [parts]
        mov r14, qword[rbp - 168]
        lea rdi, [nparts]
        jmp clink_LBB0_44
clink_LBB0_45:
        mov r9d, dword[nparts]
        xor r14d, r14d
        xor r10d, r10d
        mov qword[rbp - 64], r9
clink_LBB0_46:
        cmp r10, r9
        je clink_LBB0_47
        imul rcx, r10, 88
        test byte[rcx + rsi + 41], 16
        je clink_LBB0_168
        add rcx, rsi
        mov eax, dword[rcx + 44]
        mov dword[rbp - 56], eax
        cmp eax, 5
        je clink_LBB0_168
        cmp dword[rbp - 56], 0
        je clink_LBB0_135
        mov rax, qword[rcx + 24]
        mov qword[rbp - 88], rax
        test rax, rax
        je clink_LBB0_135
        xor r13d, r13d
        push 1
        pop r15
        lea rsi, [parts]
        mov qword[rbp - 48], r10
clink_LBB0_142:
        cmp r14, r13
        je clink_LBB0_168
        cmp dword[r13 + rsi + 52], 0
        jne clink_LBB0_371
        mov ebx, dword[r13 + rsi + 44]
        cmp ebx, 5
        je clink_LBB0_371
        mov edx, dword[r13 + rsi + 36]
        cmp edx, dword[rcx + 36]
        jne clink_LBB0_371
        lea rax, [parts]
        mov rsi, qword[r13 + rax + 24]
        mov rdi, qword[rbp - 88]
        mov r12, rcx
        call equal_bytes
        mov rcx, r12
        mov r10, qword[rbp - 48]
        mov r9, qword[rbp - 64]
        lea rsi, [parts]
        test eax, eax
        jne clink_LBB0_147
clink_LBB0_371:
        inc r15d
        add r13, 88
        jmp clink_LBB0_142
clink_LBB0_147:
        cmp dword[rbp - 56], 1
        je clink_LBB0_135
        cmp ebx, dword[rbp - 56]
        jne clink_LBB0_135
        cmp dword[rbp - 56], 7
        je clink_LBB0_165
        cmp dword[rbp - 56], 4
        je clink_LBB0_155
        cmp dword[rbp - 56], 6
        je clink_LBB0_164
        cmp dword[rbp - 56], 3
        mov r9, qword[rbp - 64]
        mov r10, qword[rbp - 48]
        mov r11, r12
        jne clink_LBB0_154
        mov eax, dword[r11 + 60]
        lea rcx, [parts]
        cmp eax, dword[r13 + rcx + 60]
        jne clink_LBB0_135
        jmp clink_LBB0_154
clink_LBB0_155:
        mov edx, dword[r12 + 60]
        lea rax, [parts]
        cmp edx, dword[r13 + rax + 60]
        mov r9, qword[rbp - 64]
        mov r10, qword[rbp - 48]
        jne clink_LBB0_135
        mov r11, r12
        mov ebx, dword[r12 + 72]
        lea rax, [parts]
        cmp ebx, dword[r13 + rax + 72]
        jne clink_LBB0_135
        mov rdi, qword[r11]
        test rdi, rdi
        setne al
        lea rcx, [parts]
        mov rsi, qword[r13 + rcx]
        test rsi, rsi
        sete cl
        cmp al, cl
        je clink_LBB0_135
        test rdi, rdi
        je clink_LBB0_160
        call equal_bytes
        mov r11, r12
        mov r10, qword[rbp - 48]
        mov r9, qword[rbp - 64]
        test eax, eax
        je clink_LBB0_135
clink_LBB0_160:
        imul rax, rbx, 10
        add rax, 10
        xor ecx, ecx
clink_LBB0_161:
        lea rdx, [rcx + 10]
        cmp rax, rdx
        je clink_LBB0_154
        mov rsi, qword[r11 + 8]
        and ecx, -2
        lea rdi, [parts]
        mov rdi, qword[r13 + rdi + 8]
        mov r8d, dword[rsi + rcx]
        cmp r8d, dword[rdi + rcx]
        jne clink_LBB0_135
        movzx esi, word[rsi + rcx + 8]
        cmp si, word[rdi + rcx + 8]
        mov rcx, rdx
        jne clink_LBB0_135
        jmp clink_LBB0_161
clink_LBB0_165:
        mov r11, r12
        mov eax, dword[r12 + 56]
        lea rcx, [parts]
        cmp eax, dword[r13 + rcx + 56]
        jmp clink_LBB0_166
clink_LBB0_164:
        mov r11, r12
        mov eax, dword[r12 + 60]
        lea rcx, [parts]
        cmp eax, dword[r13 + rcx + 60]
clink_LBB0_166:
        mov r9, qword[rbp - 64]
        mov r10, qword[rbp - 48]
        jbe clink_LBB0_154
        lea eax, [r10 + 1]
        lea rsi, [parts]
        mov dword[r13 + rsi + 52], eax
        jmp clink_LBB0_168
clink_LBB0_154:
        mov dword[r11 + 52], r15d
        lea rsi, [parts]
clink_LBB0_168:
        inc r10
        add r14, 88
        jmp clink_LBB0_46
clink_LBB0_47:
        lea eax, [r9 + 1]
        xor ecx, ecx
clink_LBB0_48:
        cmp rcx, r9
        je clink_LBB0_172
        imul rdx, rcx, 88
        add rdx, rsi
        mov edi, eax
        mov rsi, rdx
clink_LBB0_50:
        cmp dword[rsi + 44], 5
        jne clink_LBB0_169
        dec edi
        je clink_LBB0_135
        mov esi, dword[rsi + 48]
        imul r8, rsi, 88
        lea r9, [parts]
        lea rsi, [r9 + r8]
        test byte[r8 + r9 + 41], 16
        jne clink_LBB0_50
        jmp clink_LBB0_135
clink_LBB0_169:
        cmp rsi, rdx
        je clink_LBB0_171
        mov esi, dword[rsi + 52]
        mov dword[rdx + 52], esi
clink_LBB0_171:
        inc rcx
        lea rsi, [parts]
        mov r9, qword[rbp - 64]
        jmp clink_LBB0_48
clink_LBB0_172:
        mov eax, dword[nsecs]
        mov dword[rbp - 56], eax
        mov qword[rbp - 88], 0
clink_LBB0_173:
        mov eax, dword[rbp - 56]
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 88]
        cmp rax, qword[rbp - 64]
        je clink_LBB0_193
        imul r12, qword[rbp - 88], 88
        lea rax, [parts]
        cmp dword[r12 + rax + 52], 0
        jne clink_LBB0_192
        lea rax, [parts]
        add r12, rax
        mov edx, dword[r12 + 40]
        mov r15d, edx
        shr r15d, 20
        and r15d, 15
        push 5
        pop rax
        cmove r15d, eax
        lea ecx, [r15 - 1]
        push 1
        pop rax
        mov r13d, eax
        shl r13d, cl
        mov dword[rbp - 72], edx
        bt edx, 12
        jb clink_LBB0_183
        lea rbx, [groups+32]
        xor r14d, r14d
        mov rcx, qword[rbp - 48]
clink_LBB0_177:
        cmp rcx, r14
        je clink_LBB0_183
        test byte[rbx - 27], 16
        jne clink_LBB0_181
        mov edx, dword[rbx]
        cmp edx, dword[r12 + 32]
        jne clink_LBB0_181
        mov rdi, qword[rbx - 8]
        mov rsi, qword[r12 + 16]
        call equal_bytes
        mov rcx, qword[rbp - 48]
        test eax, eax
        jne clink_LBB0_182
clink_LBB0_181:
        inc r14
        add rbx, 40
        jmp clink_LBB0_177
clink_LBB0_182:
        mov qword[rbp - 48], r14
clink_LBB0_183:
        cmp dword[rbp - 48], 256
        je clink_LBB0_135
        mov rdx, qword[rbp - 48]
        mov eax, edx
        imul rax, rax, 40
        lea rcx, [groups]
        add rax, rcx
        cmp edx, dword[rbp - 56]
        jne clink_LBB0_185
        mov ecx, dword[rbp - 56]
        inc ecx
        mov dword[rbp - 56], ecx
        mov dword[nsecs], ecx
        mov rcx, qword[r12 + 16]
        mov qword[rax + 24], rcx
        mov ecx, dword[r12 + 32]
        mov dword[rax + 32], ecx
        mov esi, dword[rbp - 72]
        mov dword[rax + 4], esi
        jmp clink_LBB0_187
clink_LBB0_185:
        mov esi, dword[rax + 4]
clink_LBB0_187:
        mov ecx, esi
        xor ecx, dword[rbp - 72]
        test cl, -32
        jne clink_LBB0_135
        mov ecx, dword[r12 + 72]
        mov edx, dword[rax + 16]
        mov edi, 78643
        sub edi, edx
        cmp ecx, edi
        ja clink_LBB0_135
        mov edi, esi
        shr edi, 20
        and edi, 15
        push 5
        pop r8
        cmove edi, r8d
        mov r8d, dword[rbp - 72]
        or r8d, esi
        and r8d, -15728641
        cmp r15d, edi
        cmova edi, r15d
        shl edi, 20
        or edi, r8d
        mov dword[rax + 4], edi
        mov rsi, qword[rbp - 48]
        mov dword[r12 + 64], esi
        mov esi, dword[rax]
        add esi, r13d
        dec esi
        neg r13d
        and r13d, esi
        mov dword[r12 + 68], r13d
        js clink_LBB0_135
        mov esi, dword[r12 + 60]
        mov edi, r13d
        xor edi, 2147483647
        cmp esi, edi
        ja clink_LBB0_135
        add esi, r13d
        mov dword[rax], esi
        add edx, ecx
        mov dword[rax + 16], edx
clink_LBB0_192:
        inc qword[rbp - 88]
        jmp clink_LBB0_173
clink_LBB0_193:
        mov eax, dword[rbp - 56]
        imul r10d, eax, 40
        add r10d, 20
        mov dword[out_used], r10d
        mov word[result], -31132
        mov byte[result+2], al
        mov byte[result+3], ah
        imul rcx, qword[rbp - 64], 88
        xor edx, edx
clink_LBB0_194:
        cmp rcx, rdx
        je clink_LBB0_195
        lea rax, [parts]
        cmp dword[rdx + rax + 52], 0
        jne clink_LBB0_204
        lea rax, [parts]
        mov eax, dword[rdx + rax + 56]
        cmp eax, dword[result+4]
        jbe clink_LBB0_204
        mov dword[result+4], eax
clink_LBB0_204:
        add rdx, 88
        jmp clink_LBB0_194
clink_LBB0_195:
        imul r8, qword[rbp - 48], 40
        xor r9d, r9d
        lea r14, [result]
        mov r15d, 65535
clink_LBB0_196:
        cmp r8, r9
        je clink_LBB0_217
        lea rax, [groups]
        mov edi, dword[r9 + rax]
        test edi, edi
        je clink_LBB0_206
        lea rax, [groups]
        test byte[r9 + rax + 4], -128
        jne clink_LBB0_206
        mov eax, 786432
        sub eax, r10d
        cmp edi, eax
        ja clink_LBB0_200
        lea rax, [groups]
        mov dword[r9 + rax + 8], r10d
        test r10d, r10d
        lea eax, [rdi + r10]
        mov dword[out_used], eax
        mov r10d, eax
        je clink_LBB0_135
clink_LBB0_206:
        lea rax, [groups]
        mov ebx, dword[r9 + rax + 16]
        test ebx, ebx
        je clink_LBB0_207
        cmp ebx, 65536
        mov eax, ebx
        sbb eax, -1
        imul ecx, eax, 10
        mov eax, 786432
        sub eax, r10d
        cmp ecx, eax
        ja clink_LBB0_209
        add ecx, r10d
        mov dword[out_used], ecx
        lea rax, [groups]
        mov dword[r9 + rax + 12], r10d
        test r10d, r10d
        je clink_LBB0_135
        cmp ebx, 65536
        jb clink_LBB0_213
        lea rax, [groups]
        or byte[r9 + rax + 7], 1
        mov edx, r10d
        lea eax, [rbx + 1]
        mov rsi, r14
        mov byte[rdx + r14], al
        mov byte[rdx + rsi + 1], ah
        mov r11d, eax
        shr r11d, 16
        mov byte[rdx + r14 + 2], r11b
        shr eax, 24
        mov byte[rdx + r14 + 3], al
clink_LBB0_213:
        mov edx, r10d
        mov r10d, ecx
        jmp clink_LBB0_214
clink_LBB0_207:
        lea rax, [groups]
        mov edx, dword[r9 + rax + 12]
clink_LBB0_214:
        mov ecx, r9d
        and ecx, -8
        mov rsi, r14
        mov dword[rcx + r14 + 36], edi
        lea rax, [groups]
        mov edi, dword[r9 + rax + 4]
        mov eax, dword[r9 + rax + 8]
        mov byte[rcx + r14 + 40], al
        mov byte[rcx + rsi + 41], ah
        mov r11d, eax
        shr r11d, 16
        mov byte[rcx + r14 + 42], r11b
        shr eax, 24
        mov byte[rcx + r14 + 43], al
        mov byte[rcx + r14 + 44], dl
        mov byte[rcx + rsi + 45], dh
        mov eax, edx
        shr eax, 16
        mov byte[rcx + r14 + 46], al
        mov eax, edx
        shr eax, 24
        cmp ebx, r15d
        cmovae ebx, r15d
        mov byte[rcx + r14 + 47], al
        mov byte[rcx + r14 + 52], bl
        mov byte[rcx + rsi + 53], bh
        bt edi, 24
        jae clink_LBB0_216
        add edx, 10
        lea rax, [groups]
        mov dword[r9 + rax + 12], edx
clink_LBB0_216:
        mov dword[rcx + r14 + 56], edi
        add r9, 40
        jmp clink_LBB0_196
clink_LBB0_217:
        mov dword[result+8], r10d
        mov ecx, r10d
        add rcx, r14
        mov qword[rbp - 56], rcx
        mov qword[symtab], rcx
        mov eax, dword[nmap]
        mov dword[rbp - 176], eax
        imul edx, eax, 18
        mov eax, 786432
        sub eax, r10d
        cmp edx, eax
        ja clink_LBB0_135
        mov rcx, rdx
        add ecx, r10d
        mov qword[rbp - 144], rcx
        mov dword[out_used], ecx
        test r10d, r10d
        je clink_LBB0_135
        mov rax, qword[rbp - 144]
        add eax, -786429
        cmp eax, 3
        ja clink_LBB0_221
        and dword[str_start], 0
        jmp clink_LBB0_135
clink_LBB0_209:
        lea rax, [groups]
        and dword[r9 + rax + 12], 0
        jmp clink_LBB0_135
clink_LBB0_200:
        lea rax, [groups]
        and dword[r9 + rax + 8], 0
clink_LBB0_135:
        lea rdi, [clink_L_str_11]
        jmp clink_LBB0_136
clink_LBB0_221:
        mov rcx, qword[rbp - 144]
        lea eax, [rcx + 4]
        mov dword[out_used], eax
        mov dword[str_start], ecx
        test ecx, ecx
        je clink_LBB0_135
        xor r15d, r15d
        xor r12d, r12d
clink_LBB0_223:
        cmp r12, qword[rbp - 48]
        je clink_LBB0_224
        imul rax, r12, 40
        mov ecx, eax
        lea r13, [rcx + r14]
        add r13, 20
        lea rcx, [groups]
        mov edx, dword[rax + rcx + 32]
        mov rsi, qword[rax + rcx + 24]
        cmp edx, 8
        ja clink_LBB0_234
        mov rdi, r13
        call copy_bytes
clink_LBB0_233:
        inc r12
        add r15d, 5
        jmp clink_LBB0_223
clink_LBB0_234:
        mov rdi, rsi
        mov esi, edx
        call add_string
        test eax, eax
        je clink_LBB0_135
        lea ecx, [8*r15]
        add rcx, r14
        add rcx, 21
        xor edi, edi
clink_LBB0_236:
        mov esi, edi
        test eax, eax
        je clink_LBB0_238
        xor edx, edx
        push 10
        pop r8
        div r8d
        or dl, 48
        inc edi
        mov byte[rbp + rsi - 152], dl
        jmp clink_LBB0_236
clink_LBB0_238:
        mov byte[r13], 47
        mov rax, rsi
clink_LBB0_239:
        sub rax, 1
        jb clink_LBB0_233
        mov dl, byte[rbp + rsi - 153]
        mov byte[rcx], dl
        inc rcx
        mov rsi, rax
        jmp clink_LBB0_239
clink_LBB0_224:
        mov ecx, dword[rbp - 144]
        add rcx, r14
        mov qword[rbp - 208], rcx
        mov qword[rbp - 192], 0
        mov eax, dword[nsym]
        mov qword[rbp - 120], rax
clink_LBB0_225:
        cmp dword[rbp - 192], 3
        je clink_LBB0_314
        xor eax, eax
clink_LBB0_227:
        cmp rax, qword[rbp - 168]
        je clink_LBB0_313
        lea rdx, [rax + 1]
        mov rcx, rdx
        shl rcx, 5
        mov qword[rbp - 216], rdx
        cmp rdx, qword[rbp - 168]
        lea rdx, [mods]
        lea rcx, [rcx + rdx + 20]
        lea rsi, [nparts]
        cmove rcx, rsi
        mov ecx, dword[rcx]
        shl rax, 5
        lea rsi, [rdx + rax]
        mov qword[rbp - 128], rsi
        sub ecx, dword[rax + rdx + 20]
        mov dword[rbp - 112], ecx
        mov dword[rbp - 136], 0
clink_LBB0_229:
        mov rax, qword[rbp - 128]
        mov eax, dword[rax + 16]
        mov edx, eax
        sub edx, dword[rbp - 136]
        jbe clink_LBB0_230
        mov rcx, qword[rbp - 128]
        mov rsi, qword[rcx]
        imul ecx, dword[rbp - 136], 18
        mov rdi, rsi
        movzx esi, byte[rsi + rcx + 17]
        mov qword[rbp - 104], rsi
        cmp edx, esi
        jbe clink_LBB0_135
        movzx esi, word[rdi + rcx + 12]
        mov edx, dword[rdi + rcx + 8]
        mov dword[rbp - 76], edx
        mov qword[rbp - 72], rsi
        cmp si, -3
        ja clink_LBB0_244
        mov rdx, qword[rbp - 72]
        cmp dword[rbp - 112], edx
        jb clink_LBB0_135
clink_LBB0_244:
        add rdi, rcx
        mov qword[rbp - 160], rdi
        movzx ecx, byte[rdi + 16]
        mov dword[rbp - 96], ecx
        cmp ecx, 105
        jne clink_LBB0_250
        cmp dword[rbp - 104], 1
        jne clink_LBB0_135
        cmp word[rbp - 72], 0
        jne clink_LBB0_135
        cmp dword[rbp - 76], 0
        jne clink_LBB0_135
        mov rcx, qword[rbp - 160]
        cmp dword[rcx + 18], eax
        jae clink_LBB0_135
        mov rax, qword[rbp - 160]
        mov ecx, dword[rax + 22]
        add ecx, -4
        mov qword[rbp - 72], 0
        mov dword[rbp - 108], 0
        mov dword[rbp - 76], 0
        push 1
        pop rax
        cmp ecx, -3
        jb clink_LBB0_135
        jmp clink_LBB0_264
clink_LBB0_250:
        cmp dword[rbp - 104], 0
        sete al
        cmp dword[rbp - 96], 103
        sete cl
        or cl, al
        jne clink_LBB0_255
        mov rax, qword[rbp - 72]
        cmp dword[rbp - 112], eax
        jb clink_LBB0_135
        cmp byte[rbp - 104], 1
        jne clink_LBB0_135
        cmp byte[rbp - 96], 3
        jne clink_LBB0_135
        cmp word[rbp - 72], 0
        je clink_LBB0_135
clink_LBB0_255:
        mov dword[rbp - 108], 0
        cmp dword[rbp - 72], 0
        je clink_LBB0_263
        mov rax, qword[rbp - 72]
        cmp dword[rbp - 112], eax
        jb clink_LBB0_263
        mov rax, qword[rbp - 128]
        mov eax, dword[rax + 20]
        mov rcx, qword[rbp - 72]
        add eax, ecx
        dec eax
        imul rax, rax, 88
        lea rcx, [parts]
        mov eax, dword[rax + rcx + 52]
        cmp dword[rbp - 96], 2
        je clink_LBB0_261
        test eax, eax
        jne clink_LBB0_259
clink_LBB0_261:
        mov dword[rbp - 108], 0
        test eax, eax
        je clink_LBB0_263
        mov al, 1
        mov dword[rbp - 108], eax
        mov qword[rbp - 72], 0
        mov dword[rbp - 76], 0
clink_LBB0_263:
        mov ecx, dword[rbp - 96]
        xor ecx, 2
        or ecx, dword[rbp - 72]
        xor eax, eax
        or ecx, dword[rbp - 76]
        sete al
        add eax, eax
clink_LBB0_264:
        cmp dword[rbp - 192], eax
        jne clink_LBB0_259
        mov rdi, qword[rbp - 128]
        mov rsi, qword[rbp - 160]
        lea rdx, [rbp - 152]
        call input_name
        mov qword[rbp - 48], rax
        test rax, rax
        je clink_LBB0_135
        mov eax, dword[rbp - 152]
        mov dword[rbp - 64], eax
        test eax, eax
        je clink_LBB0_135
        cmp dword[rbp - 64], 8
        jne clink_LBB0_270
        mov rdi, qword[rbp - 48]
        lea rsi, [clink_L_str_15]
        push 8
        pop rbx
        mov edx, ebx
        call equal_bytes
        mov dword[rbp - 64], ebx
        test eax, eax
        je clink_LBB0_270
        inc qword[rbp - 48]
        mov dword[rbp - 152], 7
        push 7
        pop rax
        mov dword[rbp - 64], eax
clink_LBB0_270:
        mov eax, dword[rbp - 64]
        mov qword[rbp - 88], rax
        cmp dword[rbp - 96], 105
        je clink_LBB0_272
        mov r15, qword[rbp - 120]
        cmp dword[rbp - 96], 2
        jne clink_LBB0_283
clink_LBB0_272:
        xor eax, eax
        xor ebx, ebx
clink_LBB0_273:
        cmp qword[rbp - 88], rax
        je clink_LBB0_274
        imul ecx, ebx, 31
        mov rdx, qword[rbp - 48]
        movzx ebx, byte[rdx + rax]
        add ebx, ecx
        inc rax
        jmp clink_LBB0_273
clink_LBB0_259:
        mov rax, qword[rbp - 104]
        inc eax
        mov r13d, eax
clink_LBB0_260:
        add dword[rbp - 136], r13d
        jmp clink_LBB0_229
clink_LBB0_274:
        xor r12d, r12d
clink_LBB0_275:
        lea eax, [rbx + r12]
        and eax, 8191
        lea rcx, [buckets]
        mov r15d, dword[rcx + 4*rax]
        test r15d, r15d
        je clink_LBB0_276
        imul eax, r15d, 18
        add eax, -18
        mov rcx, qword[rbp - 56]
        lea r13, [rcx + rax]
        cmp dword[rcx + rax], 0
        je clink_LBB0_279
        mov rdi, r13
        push 8
        pop rsi
        call bounded
        jmp clink_LBB0_280
clink_LBB0_279:
        mov r13d, dword[r13 + 4]
        add r13, qword[rbp - 208]
        mov rdi, r13
        call length
clink_LBB0_280:
        cmp eax, dword[rbp - 64]
        jne clink_LBB0_312
        mov rdi, qword[rbp - 48]
        mov rsi, r13
        mov edx, dword[rbp - 64]
        call equal_bytes
        test eax, eax
        jne clink_LBB0_282
clink_LBB0_312:
        inc r12d
        cmp r12d, 8192
        je clink_LBB0_135
        jmp clink_LBB0_275
clink_LBB0_276:
        mov r15, qword[rbp - 120]
        lea ecx, [r15 + 1]
        lea rdx, [buckets]
        mov dword[rdx + 4*rax], ecx
        jmp clink_LBB0_283
clink_LBB0_282:
        dec r15d
clink_LBB0_283:
        lea eax, [r15 + 1]
        mov rcx, qword[rbp - 128]
        mov ecx, dword[rcx + 24]
        add ecx, dword[rbp - 136]
        lea rdx, [mapping]
        mov dword[rdx + 4*rcx], eax
        mov rax, qword[rbp - 104]
        lea r13d, [rax + 1]
        imul ebx, r15d, 18
        add rbx, qword[rbp - 56]
        cmp r15d, dword[rbp - 120]
        jne clink_LBB0_284
        mov rax, qword[rbp - 120]
        add eax, r13d
        mov qword[rbp - 120], rax
        mov dword[nsym], eax
        jmp clink_LBB0_292
clink_LBB0_284:
        cmp dword[rbp - 96], 105
        je clink_LBB0_260
        movzx eax, word[rbx + 12]
        cmp dword[rbp - 72], 0
        je clink_LBB0_286
        test ax, ax
        jne clink_LBB0_290
clink_LBB0_292:
        imul edx, r13d, 18
        mov rdi, rbx
        mov rsi, qword[rbp - 160]
        call copy_bytes
        cmp byte[rbp - 108], 0
        je clink_LBB0_294
        and word[rbx + 12], 0
        and dword[rbx + 8], 0
clink_LBB0_294:
        cmp dword[rbp - 64], 8
        ja clink_LBB0_301
        xor eax, eax
clink_LBB0_296:
        cmp rax, 8
        je clink_LBB0_303
        cmp rax, qword[rbp - 88]
        jae clink_LBB0_298
        mov rcx, qword[rbp - 48]
        mov cl, byte[rcx + rax]
        jmp clink_LBB0_300
clink_LBB0_298:
        xor ecx, ecx
clink_LBB0_300:
        mov byte[rbx + rax], cl
        inc rax
        jmp clink_LBB0_296
clink_LBB0_301:
        mov rdi, qword[rbp - 48]
        mov esi, dword[rbp - 64]
        call add_string
        test eax, eax
        je clink_LBB0_135
        mov dword[rbx + 4], eax
clink_LBB0_303:
        mov rax, qword[rbp - 72]
        dec eax
        cmp eax, dword[rbp - 112]
        jae clink_LBB0_260
        mov rax, qword[rbp - 128]
        mov eax, dword[rax + 20]
        imul rcx, rax, 88
        lea rax, [parts]
        add rcx, rax
        mov eax, dword[rbp - 72]
        imul rax, rax, 88
        mov edx, dword[rbp - 76]
        cmp edx, dword[rax + rcx - 28]
        ja clink_LBB0_135
        add rcx, rax
        mov edx, dword[rcx - 24]
        lea eax, [rdx + 1]
        mov word[rbx + 12], ax
        mov esi, dword[rbp - 76]
        add esi, dword[rcx - 20]
        mov dword[rbx + 8], esi
        cmp dword[rbp - 104], 0
        je clink_LBB0_260
        mov rsi, qword[rbp - 160]
        cmp byte[rsi + 16], 3
        jne clink_LBB0_260
        imul rdx, rdx, 40
        lea rdi, [groups]
        mov esi, dword[rdx + rdi]
        mov edx, dword[rdx + rdi + 16]
        mov edi, 65535
        cmp edx, edi
        cmovae edx, edi
        mov dword[rbx + 18], esi
        mov word[rbx + 22], dx
        mov edx, dword[rcx - 44]
        cmp edx, 5
        je clink_LBB0_310
        mov ecx, eax
        shr ecx, 8
        test edx, edx
        jne clink_LBB0_311
        and dword[rbx + 26], 0
        jmp clink_LBB0_311
clink_LBB0_286:
        test ax, ax
        jne clink_LBB0_260
        mov eax, dword[rbp - 76]
        cmp eax, dword[rbx + 8]
        jbe clink_LBB0_260
        mov eax, dword[rbp - 76]
        mov dword[rbx + 8], eax
        jmp clink_LBB0_260
clink_LBB0_310:
        mov eax, dword[rcx - 40]
        imul rax, rax, 88
        lea rcx, [parts]
        mov eax, dword[rax + rcx + 64]
        inc eax
        mov ecx, eax
        shr ecx, 8
clink_LBB0_311:
        mov byte[rbx + 30], al
        mov byte[rbx + 31], cl
        jmp clink_LBB0_260
clink_LBB0_230:
        mov rax, qword[rbp - 216]
        jmp clink_LBB0_227
clink_LBB0_313:
        mov rax, qword[rbp - 192]
        inc eax
        mov qword[rbp - 192], rax
        jmp clink_LBB0_225
clink_LBB0_314:
        xor ecx, ecx
        lea rax, [weak_state]
clink_LBB0_315:
        cmp rcx, qword[rbp - 168]
        je clink_LBB0_316
        mov rsi, rcx
        shl rsi, 5
        lea rdi, [mods]
        lea rdx, [rdi + rsi]
        mov esi, dword[rsi + rdi + 16]
        xor edi, edi
clink_LBB0_329:
        cmp edi, esi
        jae clink_LBB0_340
        mov r8, qword[rdx]
        imul r9d, edi, 18
        cmp byte[r8 + r9 + 16], 105
        jne clink_LBB0_339
        mov r11d, dword[rdx + 24]
        mov r10d, dword[r8 + r9 + 18]
        add r10d, r11d
        lea rbx, [mapping]
        mov r10d, dword[rbx + 4*r10]
        test r10d, r10d
        je clink_LBB0_135
        add r11d, edi
        lea rbx, [mapping]
        mov ebx, dword[rbx + 4*r11]
        cmp r10d, ebx
        je clink_LBB0_135
        dec ebx
        imul r11d, ebx, 18
        mov r15, qword[rbp - 56]
        cmp byte[r15 + r11 + 16], 105
        jne clink_LBB0_339
        mov ebx, ebx
        cmp byte[rbx + rax], 0
        je clink_LBB0_335
        mov r15, qword[rbp - 56]
        mov r15d, dword[r15 + r11 + 18]
        dec r10d
        cmp r15d, r10d
        jne clink_LBB0_135
        mov r10, qword[rbp - 56]
        mov r10d, dword[r10 + r11 + 22]
        cmp r10d, dword[r8 + r9 + 22]
        jne clink_LBB0_135
        jmp clink_LBB0_338
clink_LBB0_335:
        dec r10d
        mov r15d, r10d
clink_LBB0_338:
        mov r10, qword[rbp - 56]
        mov dword[r10 + r11 + 18], r15d
        mov byte[rbx + rax], 1
clink_LBB0_339:
        movzx r8d, byte[r8 + r9 + 17]
        add edi, r8d
        inc edi
        jmp clink_LBB0_329
clink_LBB0_340:
        inc rcx
        jmp clink_LBB0_315
clink_LBB0_290:
        lea rdi, [clink_L_str_16]
        call print
        jmp clink_LBB0_135
clink_LBB0_316:
        mov rcx, qword[rbp - 56]
        add rcx, 18
        xor edx, edx
clink_LBB0_317:
        mov esi, edx
        cmp edx, dword[rbp - 120]
        je clink_LBB0_318
clink_LBB0_342:
        mov esi, esi
        movzx edi, byte[rsi + rax]
        cmp edi, 1
        jne clink_LBB0_343
        mov byte[rsi + rax], 2
        imul esi, esi, 18
        mov esi, dword[rcx + rsi]
        jmp clink_LBB0_342
clink_LBB0_343:
        mov esi, edx
        cmp edi, 2
        je clink_LBB0_135
clink_LBB0_344:
        mov esi, esi
        cmp byte[rsi + rax], 2
        jne clink_LBB0_346
        mov byte[rsi + rax], 3
        imul esi, esi, 18
        mov esi, dword[rcx + rsi]
        jmp clink_LBB0_344
clink_LBB0_346:
        inc edx
        jmp clink_LBB0_317
clink_LBB0_318:
        mov eax, dword[nparts]
        mov qword[rbp - 48], rax
        xor r12d, r12d
clink_LBB0_319:
        cmp r12, qword[rbp - 48]
        je clink_LBB0_362
        imul rax, r12, 88
        lea rcx, [parts]
        lea r13, [rcx + rax]
        mov eax, dword[rax + rcx + 52]
        test rax, rax
        je clink_LBB0_347
        cmp dword[r13 + 44], 4
        jne clink_LBB0_361
        imul rax, rax, 88
        lea rcx, [parts]
        add rax, rcx
        mov ecx, dword[r13 + 72]
        imul rcx, rcx, 10
        add rcx, 10
        xor esi, esi
clink_LBB0_323:
        lea rdx, [rsi + 10]
        cmp rcx, rdx
        je clink_LBB0_361
        mov rdi, qword[r13 + 8]
        and esi, -2
        mov r8d, dword[rdi + rsi + 4]
        cmp r8d, dword[r13 + 80]
        jae clink_LBB0_135
        mov rdi, qword[rax - 80]
        mov edi, dword[rdi + rsi + 4]
        cmp edi, dword[rax - 8]
        jae clink_LBB0_135
        add r8d, dword[r13 + 76]
        lea rsi, [mapping]
        mov r8d, dword[rsi + 4*r8]
        test r8d, r8d
        je clink_LBB0_135
        add edi, dword[rax - 12]
        mov rsi, rdx
        lea rdx, [mapping]
        cmp r8d, dword[rdx + 4*rdi]
        jne clink_LBB0_135
        jmp clink_LBB0_323
clink_LBB0_347:
        mov eax, dword[r13 + 64]
        imul r15, rax, 40
        lea rax, [groups]
        add r15, rax
        mov rsi, qword[r13]
        test rsi, rsi
        je clink_LBB0_349
        mov eax, dword[r15 + 8]
        mov edx, dword[r13 + 60]
        mov edi, dword[r13 + 68]
        add rdi, r14
        add rdi, rax
        call copy_bytes
clink_LBB0_349:
        mov eax, dword[r13 + 72]
        imul r10, rax, 10
        xor ecx, ecx
clink_LBB0_350:
        cmp r10, rcx
        je clink_LBB0_361
        mov rax, qword[r13 + 8]
        mov edx, ecx
        and edx, -2
        mov ebx, dword[rax + rdx]
        mov esi, dword[rax + rdx + 4]
        movzx edx, word[rax + rdx + 8]
        push 8
        pop rax
        cmp edx, 1
        je clink_LBB0_356
        cmp edx, 10
        jne clink_LBB0_354
        push 2
        pop rax
        jmp clink_LBB0_356
clink_LBB0_354:
        xor eax, eax
        cmp edx, 12
        setne r8b
        lea r9d, [rdx - 13]
        cmp r9d, -12
        jb clink_LBB0_135
        mov al, r8b
        lea eax, [rax + 2*rax]
        inc eax
clink_LBB0_356:
        mov r8d, dword[r13 + 60]
        sub r8d, ebx
        jb clink_LBB0_135
        cmp eax, r8d
        ja clink_LBB0_135
        cmp esi, dword[r13 + 80]
        jae clink_LBB0_135
        add esi, dword[r13 + 76]
        lea rax, [mapping]
        mov eax, dword[rax + 4*rsi]
        test eax, eax
        je clink_LBB0_135
        mov esi, dword[r15 + 12]
        add ebx, dword[r13 + 68]
        mov rdi, r14
        mov byte[rsi + r14], bl
        mov byte[rsi + rdi + 1], bh
        mov r8d, ebx
        shr r8d, 16
        mov byte[rsi + r14 + 2], r8b
        shr ebx, 24
        mov byte[rsi + r14 + 3], bl
        dec eax
        mov byte[rsi + r14 + 4], al
        mov byte[rsi + rdi + 5], ah
        mov r8d, eax
        shr r8d, 16
        mov byte[rsi + r14 + 6], r8b
        shr eax, 24
        mov byte[rsi + r14 + 7], al
        mov byte[rsi + r14 + 8], dl
        mov byte[rsi + rdi + 9], dh
        lea eax, [rsi + 10]
        mov dword[r15 + 12], eax
        add rcx, 10
        jmp clink_LBB0_350
clink_LBB0_361:
        inc r12
        jmp clink_LBB0_319
clink_LBB0_362:
        mov rcx, qword[rbp - 120]
        mov dword[result+12], ecx
        mov ebx, dword[out_used]
        mov edx, ebx
        sub edx, dword[rbp - 144]
        mov rax, qword[rbp - 208]
        mov dword[rax], edx
        sub dword[rbp - 176], ecx
        jbe clink_LBB0_364
        imul eax, dword[rbp - 120], 18
        mov rdi, qword[rbp - 56]
        add rdi, rax
        mov rsi, qword[rbp - 208]
        call copy_bytes
        imul eax, dword[rbp - 176], -18
        add ebx, eax
        mov dword[out_used], ebx
clink_LBB0_364:
        mov edx, ebx
        lea rsi, [result]
        mov rdi, qword[rbp - 200]
        call save_output
        test rax, rax
        js clink_LBB0_365
        cmp dword[rbp - 184], 0
        je clink_LBB0_368
        lea rdi, [clink_L_str_13]
        call print
        mov rdi, qword[rbp - 200]
        call print
        lea rdi, [clink_L_str_9]
        call print
        jmp clink_LBB0_368
clink_LBB0_365:
        lea rdi, [clink_L_str_12]
        jmp clink_LBB0_136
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
        lea rdi, [clink_L_str_14]
        pop rbp
        jmp print
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call length
        mov r14d, eax
clink_LBB3_1:
        test r14, r14
        je clink_LBB3_3
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jg clink_LBB3_1
clink_LBB3_3:
        pop rbx
        pop r14
        pop rbp
        ret
bounded:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
clink_LBB4_1:
        cmp rcx, rax
        je clink_LBB4_4
        cmp byte[rdi + rax], 0
        je clink_LBB4_5
        inc rax
        jmp clink_LBB4_1
clink_LBB4_4:
        mov eax, ecx
clink_LBB4_5:
        pop rbp
        ret
long_name:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp esi, 4
        jb clink_LBB5_1
        mov eax, dword[rdi + 28]
        sub eax, esi
        jbe clink_LBB5_1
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
        jmp clink_LBB5_4
clink_LBB5_1:
        xor ebx, ebx
clink_LBB5_4:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
clink_LBB6_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne clink_LBB6_1
        pop rbp
        ret
copy_bytes:
        push rbp
        mov rbp, rsp
        mov eax, edx
        xor ecx, ecx
clink_LBB7_1:
        cmp eax, ecx
        je clink_LBB7_3
        mov dl, byte[rsi + rcx]
        mov byte[rdi + rcx], dl
        inc rcx
        jmp clink_LBB7_1
clink_LBB7_3:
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
        mov edx, 786432
        sub edx, r14d
        xor eax, eax
        cmp ecx, edx
        ja clink_LBB8_3
        add ecx, r14d
        mov dword[out_used], ecx
        test r14, r14
        je clink_LBB8_3
        mov rsi, rdi
        lea r15, [result]
        mov rdi, r14
        add rdi, r15
        mov edx, ebx
        call copy_bytes
        add ebx, r14d
        mov byte[rbx + r15], 0
        mov eax, dword[str_start]
        sub r14d, eax
        mov eax, r14d
clink_LBB8_3:
        add rsp, 8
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
        cmp r8b, byte[rsi + rdx]
        lea rdx, [rdx + 1]
        je clink_LBB9_1
        xor eax, eax
clink_LBB9_4:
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
        je clink_LBB10_2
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
clink_LBB10_2:
        mov esi, dword[r14 + 4]
        mov rdx, rbx
        pop rbx
        pop r14
        pop rbp
        jmp long_name
clink_L_str:
        db 45,104,0
clink_L_str_1:
        db 45,104,101,108,112,0
clink_L_str_2:
        db 45,45,104,101,108,112,0
clink_L_str_3:
        db 45,118,0
clink_L_str_4:
        db 45,118,101,114,98,111,115,101,0
clink_L_str_5:
        db 45,45,118,101,114,98,111,115,101,0
clink_L_str_6:
        db 45,111,0
clink_L_str_7:
        db 97,46,111,117,116,46,111,98,106,0
clink_L_str_8:
        db 99,108,105,110,107,58,32,105,110,118,97,108,105,100,32,105,110,112,117,116,32,111,114,32,111,117,116,112,117,116,32,99,111,110,102,108,105,99,116,58,32,0
clink_L_str_9:
        db 10,0
clink_L_str_10:
        db 82,101,97,100,32,0
clink_L_str_11:
        db 99,108,105,110,107,58,32,99,97,110,110,111,116,32,109,101,114,103,101,32,111,98,106,101,99,116,115,10,0
clink_L_str_12:
        db 99,108,105,110,107,58,32,119,114,105,116,101,32,102,97,105,108,101,100,10,0
clink_L_str_13:
        db 87,114,111,116,101,32,0
clink_L_str_14:
        db 85,115,97,103,101,58,32,99,108,105,110,107,32,91,45,111,32,111,117,116,112,117,116,46,111,98,106,93,32,91,45,118,124,45,45,118,101,114,98,111,115,101,93,32,102,105,108,101,46,111,98,106,32,46,46,46,10,76,105,110,107,32,65,77,68,54,52,32,67,79,70,70,32,111,98,106,101,99,116,115,32,105,110,116,111,32,111,110,101,32,114,101,108,111,99,97,116,97,98,108,101,32,111,98,106,101,99,116,46,10,68,101,102,97,117,108,116,32,111,117,116,112,117,116,58,32,97,46,111,117,116,46,111,98,106,10,0
clink_L_str_15:
        db 95,69,88,80,79,82,84,83,0
clink_L_str_16:
        db 99,108,105,110,107,58,32,100,117,112,108,105,99,97,116,101,32,101,120,116,101,114,110,97,108,32,100,101,102,105,110,105,116,105,111,110,10,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 16
mods:
        rb 8192
        align 16
result:
        rb 786432
        align 4
out_used:
        rb 4
        align 16
arguments:
        rb 4096
        align 16
inputs:
        rb 786432
        align 4
in_used:
        rb 4
        align 4
nparts:
        rb 4
        align 4
nmap:
        rb 4
        align 16
parts:
        rb 90112
        align 4
nsecs:
        rb 4
        align 16
groups:
        rb 10240
        align 8
symtab:
        rb 8
        align 4
str_start:
        rb 4
        align 16
mapping:
        rb 65536
        align 4
nsym:
        rb 4
        align 16
buckets:
        rb 32768
        align 16
weak_state:
        rb 16384
end virtual
