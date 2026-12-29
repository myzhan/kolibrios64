; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 328
        xor edx, edx
        mov r12d, 0
        test rdi, rdi
        je clink_LBB0_23
        push 1
        pop rax
        xor r12d, r12d
        lea rcx, [arguments]
        lea r14, [paths]
        xor esi, esi
clink_LBB0_2:
        mov r9b, byte[rdi]
        test r9b, r9b
        je clink_LBB0_23
        lea r8, [rcx + rsi]
        jmp clink_LBB0_5
clink_LBB0_4:
        mov r9b, byte[rdi + 1]
        inc rdi
clink_LBB0_5:
        cmp r9b, 9
        je clink_LBB0_4
        movzx r10d, r9b
        cmp r10d, 32
        je clink_LBB0_4
        test r10d, r10d
        je clink_LBB0_23
        xor r11d, r11d
        mov r10, rsi
clink_LBB0_9:
        test r9b, r9b
        je clink_LBB0_20
        test r11d, r11d
        je clink_LBB0_12
        cmp r9b, 34
        jne clink_LBB0_15
        jmp clink_LBB0_18
clink_LBB0_12:
        cmp r9b, 34
        je clink_LBB0_18
        movzx ebx, r9b
        cmp ebx, 9
        je clink_LBB0_20
        cmp ebx, 32
        je clink_LBB0_20
clink_LBB0_15:
        cmp r9b, 32
        jb clink_LBB0_53
        cmp r10, 4094
        jg clink_LBB0_53
        mov byte[r10 + rcx], r9b
        inc r10
        jmp clink_LBB0_19
clink_LBB0_18:
        xor r11d, 1
clink_LBB0_19:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp clink_LBB0_9
clink_LBB0_20:
        test r11d, r11d
        jne clink_LBB0_53
        cmp r10, rsi
        je clink_LBB0_53
        mov byte[r10 + rcx], 0
        inc r10
        mov qword[r14 + 8*r12], r8
        inc r12
        mov rsi, r10
        jmp clink_LBB0_2
clink_LBB0_23:
        lea rdi, [paths]
        push 1
        pop rbx
        xor r14d, r14d
        mov qword[rbp - 200], 0
        xor r15d, r15d
clink_LBB0_24:
        mov esi, r14d
        cmp r15d, r12d
        jge clink_LBB0_47
        movsxd rcx, r15d
        mov r13, qword[rdi + 8*rcx]
        test edx, edx
        je clink_LBB0_27
        inc r14d
        mov qword[rdi + 8*rsi], r13
        mov edx, ebx
        jmp clink_LBB0_40
clink_LBB0_27:
        mov qword[rbp - 144], rsi
        mov rdi, r13
        lea rsi, [clink_L_str]
        call same
        test eax, eax
        je clink_LBB0_29
        mov edx, ebx
        jmp clink_LBB0_39
clink_LBB0_29:
        mov rdi, r13
        lea rsi, [clink_L_str_1]
        call same
        test eax, eax
        je clink_LBB0_31
        mov byte[strict], 1
        jmp clink_LBB0_38
clink_LBB0_31:
        mov rdi, r13
        lea rsi, [clink_L_str_2]
        call same
        test eax, eax
        jne clink_LBB0_51
        mov rdi, r13
        lea rsi, [clink_L_str_3]
        call same
        test eax, eax
        jne clink_LBB0_51
        mov rdi, r13
        lea rsi, [clink_L_str_4]
        call same
        test eax, eax
        jne clink_LBB0_51
        mov rdi, r13
        lea rsi, [clink_L_str_5]
        call same
        test eax, eax
        jne clink_LBB0_37
        mov rdi, r13
        lea rsi, [clink_L_str_6]
        call same
        test eax, eax
        jne clink_LBB0_37
        mov rdi, r13
        lea rsi, [clink_L_str_7]
        call same
        test eax, eax
        je clink_LBB0_41
clink_LBB0_37:
        mov byte[verbose], 1
clink_LBB0_38:
        xor edx, edx
clink_LBB0_39:
        lea rdi, [paths]
clink_LBB0_40:
        inc r15d
        jmp clink_LBB0_24
clink_LBB0_41:
        mov rdi, r13
        lea rsi, [clink_L_str_8]
        call same
        test eax, eax
        je clink_LBB0_45
        inc r15d
        cmp r15d, r12d
        lea rdi, [paths]
        je clink_LBB0_136
        cmp qword[rbp - 200], 0
        jne clink_LBB0_136
        movsxd rcx, r15d
        mov rcx, qword[rdi + 8*rcx]
        mov qword[rbp - 200], rcx
        jmp clink_LBB0_46
clink_LBB0_45:
        inc r14d
        mov rax, qword[rbp - 144]
        lea rdi, [paths]
        mov qword[rdi + 8*rax], r13
clink_LBB0_46:
        xor edx, edx
        jmp clink_LBB0_40
clink_LBB0_47:
        test r14d, r14d
        je clink_LBB0_51
        mov rcx, qword[rbp - 200]
        test rcx, rcx
        lea rdx, [clink_L_str_9]
        cmovne rdx, rcx
        mov qword[rbp - 200], rdx
        cmp r14d, 256
        ja clink_LBB0_136
        mov qword[rbp - 144], rsi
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
        je clink_LBB0_54
        lea rdi, [clink_L_str_10]
        jmp clink_LBB0_135
clink_LBB0_51:
        call usage
clink_LBB0_52:
        xor ebx, ebx
        jmp clink_LBB0_136
clink_LBB0_53:
        mov rbx, rax
        jmp clink_LBB0_136
clink_LBB0_54:
        lea r12, [same_path.src]
        lea r13, [same_path.dst]
        push 40
        pop r15
        xor r14d, r14d
        lea rax, [paths]
clink_LBB0_55:
        cmp r14, qword[rbp - 144]
        je clink_LBB0_137
        mov qword[rbp - 48], r14
        mov r14, qword[rax + 8*r14]
        mov rdi, qword[rbp - 200]
        mov rsi, r12
        call normalize
        test eax, eax
        je clink_LBB0_134
        mov rdi, r14
        mov rsi, r13
        call normalize
        test eax, eax
        je clink_LBB0_134
        mov rdi, r12
        mov rsi, r13
        call same
        test eax, eax
        jne clink_LBB0_134
        lea rax, [paths]
        mov rcx, qword[rbp - 48]
        mov r14, qword[rax + 8*rcx]
        push 34
        pop rdi
        mov rsi, r14
        lea rdx, [rbp - 320]
        mov rcx, r15
        call clink_mutate
        test rax, rax
        jne clink_LBB0_134
        test byte[rbp - 320], 16
        jne clink_LBB0_134
        mov r15, qword[rbp - 288]
        cmp r15, 20
        jb clink_LBB0_134
        mov esi, dword[in_used]
        mov eax, 67108864
        sub eax, esi
        cmp r15, rax
        ja clink_LBB0_134
        add rsi, qword[inputs]
        mov qword[rbp - 64], rsi
        mov rdi, r14
        mov rdx, r15
        call load_bounded
        mov rdi, qword[rbp - 64]
        cmp rax, r15
        jne clink_LBB0_134
        add dword[in_used], r15d
        movzx eax, word[rdi]
        lea rcx, [rdi + 6]
        test ax, ax
        cmovne rcx, rdi
        movzx ecx, word[rcx]
        push 20
        pop r12
        push 56
        pop rdx
        cmove r12d, edx
        cmp ecx, 34404
        je clink_LBB0_66
        cmp ecx, 332
        jne clink_LBB0_134
clink_LBB0_66:
        mov edx, dword[machine]
        test edx, edx
        je clink_LBB0_68
        cmp edx, ecx
        jne clink_LBB0_134
clink_LBB0_68:
        mov dword[machine], ecx
        test ax, ax
        je clink_LBB0_73
        cmp word[rdi + 16], 0
        jne clink_LBB0_134
        movzx eax, word[rdi + 18]
        test ax, 8194
        jne clink_LBB0_134
        movzx ebx, word[rdi + 2]
        cmp ebx, 65279
        ja clink_LBB0_134
        mov eax, dword[rdi + 4]
        mov dword[rbp - 72], eax
        mov r9d, dword[rdi + 8]
        mov eax, dword[rdi + 12]
        mov dword[rbp - 56], eax
        push 18
        jmp clink_LBB0_82
clink_LBB0_73:
        cmp r15, 56
        jb clink_LBB0_134
        cmp word[rdi + 2], -1
        jne clink_LBB0_134
        cmp word[rdi + 4], 2
        jne clink_LBB0_134
        add rdi, 12
        lea rsi, [big_uuid]
        push 16
        pop rdx
        call equal_bytes
        mov rdi, qword[rbp - 64]
        test eax, eax
        je clink_LBB0_134
        cmp dword[rdi + 28], 0
        jne clink_LBB0_134
        cmp dword[rdi + 32], 0
        jne clink_LBB0_134
        cmp dword[rdi + 36], 0
        jne clink_LBB0_134
        cmp dword[rdi + 40], 0
        jne clink_LBB0_134
        mov eax, dword[rdi + 8]
        mov dword[rbp - 72], eax
        mov ebx, dword[rdi + 44]
        mov r9d, dword[rdi + 48]
        mov eax, dword[rdi + 52]
        mov dword[rbp - 56], eax
        mov byte[out_stride], 1
        push 20
clink_LBB0_82:
        pop rax
        mov ecx, eax
        imul rdx, qword[rbp - 48], 48
        lea rax, [mods]
        add rdx, rax
        mov qword[rdx + 16], r14
        mov qword[rbp - 104], rdx
        mov dword[rdx + 40], ecx
        test ebx, ebx
        je clink_LBB0_134
        mov eax, 262144
        sub eax, dword[nparts]
        cmp ebx, eax
        ja clink_LBB0_134
        mov eax, r15d
        sub eax, r12d
        xor edx, edx
        push 40
        pop rsi
        div esi
        cmp ebx, eax
        ja clink_LBB0_134
        mov r14d, dword[nmap]
        mov eax, 1048576
        sub eax, r14d
        cmp dword[rbp - 56], eax
        ja clink_LBB0_134
        imul eax, ebx, 40
        add eax, r12d
        test r9d, r9d
        mov dword[rbp - 176], eax
        je clink_LBB0_91
        cmp r9d, eax
        jb clink_LBB0_134
        lea eax, [r15 - 4]
        sub eax, r9d
        jb clink_LBB0_134
        xor edx, edx
        div ecx
        cmp dword[rbp - 56], eax
        ja clink_LBB0_134
        jmp clink_LBB0_92
clink_LBB0_91:
        cmp dword[rbp - 56], 0
        jne clink_LBB0_134
clink_LBB0_92:
        mov eax, r9d
        lea rsi, [rdi + rax]
        mov edi, dword[rbp - 56]
        imul ecx, edi
        lea rdx, [rsi + rcx]
        mov r8, qword[rbp - 104]
        mov qword[r8], rsi
        mov dword[r8 + 24], edi
        mov rsi, r8
        mov qword[r8 + 8], rdx
        test r9d, r9d
        je clink_LBB0_95
        mov edx, dword[rdx]
        mov dword[rsi + 36], edx
        cmp rdx, 4
        jb clink_LBB0_134
        add rax, rcx
        mov rcx, r15
        sub rcx, rax
        cmp rcx, rdx
        jge clink_LBB0_96
        jmp clink_LBB0_134
clink_LBB0_95:
        and dword[rsi + 36], 0
clink_LBB0_96:
        mov eax, r15d
        add eax, 7
        shr eax, 3
        mov rcx, qword[regions]
        xor edx, edx
clink_LBB0_97:
        cmp rax, rdx
        je clink_LBB0_99
        mov byte[rcx + rdx], 0
        inc rdx
        jmp clink_LBB0_97
clink_LBB0_99:
        mov edi, r15d
        xor esi, esi
        mov edx, dword[rbp - 176]
        mov r13d, r12d
        mov r12d, r9d
        call claim
        test eax, eax
        je clink_LBB0_134
        mov esi, r12d
        mov r12d, r13d
        mov rax, qword[rbp - 104]
        mov edx, dword[rax + 40]
        imul edx, dword[rbp - 56]
        add edx, dword[rax + 36]
        mov edi, r15d
        call claim
        mov rcx, qword[rbp - 64]
        test eax, eax
        je clink_LBB0_134
        mov rdx, qword[rbp - 104]
        mov dword[rdx + 32], r14d
        mov eax, dword[nparts]
        mov dword[rdx + 28], eax
        add r14d, dword[rbp - 56]
        mov dword[nmap], r14d
        mov eax, r12d
        add rax, rcx
        mov rcx, qword[parts]
        mov qword[rbp - 224], rcx
        mov ecx, ebx
        mov qword[rbp - 112], rax
        mov r8, rax
        xor eax, eax
        mov qword[rbp - 120], r15
        mov qword[rbp - 152], rcx
clink_LBB0_102:
        cmp rax, rcx
        je clink_LBB0_131
        mov qword[rbp - 88], rax
        imul r12, rax, 40
        add r12, qword[rbp - 112]
        mov rdi, r12
        push 8
        pop rsi
        mov qword[rbp - 80], r8
        call bounded
        mov r8, qword[rbp - 80]
        mov rdi, qword[rbp - 64]
        mov dword[rbp - 180], eax
        test eax, eax
        je clink_LBB0_134
        mov ecx, eax
        cmp byte[r12], 47
        mov rax, r12
        jne clink_LBB0_110
        mov eax, ecx
        xor esi, esi
        push 1
        pop rcx
clink_LBB0_106:
        cmp rax, rcx
        je clink_LBB0_109
        movzx edx, byte[r8 + rcx]
        lea edi, [rdx - 58]
        cmp dil, -10
        jb clink_LBB0_134
        imul esi, esi, 10
        add esi, edx
        add esi, -48
        inc rcx
        jmp clink_LBB0_106
clink_LBB0_109:
        mov rdi, qword[rbp - 104]
        lea rdx, [rbp - 180]
        call long_name
        mov rdi, qword[rbp - 64]
        test rax, rax
        je clink_LBB0_134
clink_LBB0_110:
        mov r8d, dword[r12 + 36]
        mov ecx, r8d
        not ecx
        test ecx, 15728640
        je clink_LBB0_134
        cmp word[r12 + 34], 0
        jne clink_LBB0_134
        mov ecx, dword[nparts]
        lea edx, [rcx + 1]
        mov dword[nparts], edx
        imul r15, rcx, 88
        mov rcx, qword[rbp - 224]
        mov qword[rcx + r15 + 16], rax
        mov eax, dword[rbp - 180]
        mov dword[rcx + r15 + 32], eax
        mov eax, r8d
        and eax, -16777217
        mov dword[rcx + r15 + 40], eax
        mov eax, dword[rbp - 72]
        mov dword[rcx + r15 + 56], eax
        mov ebx, dword[r12 + 16]
        mov r14d, dword[r12 + 20]
        test r14, r14
        sete al
        test r8b, r8b
        sets cl
        test cl, al
        jne clink_LBB0_114
        mov rdi, qword[rbp - 120]
        mov esi, r14d
        mov edx, ebx
        mov r13d, r8d
        call claim
        mov r8d, r13d
        mov rdi, qword[rbp - 64]
        test eax, eax
        je clink_LBB0_134
clink_LBB0_114:
        mov esi, dword[r12 + 24]
        movzx r10d, word[r12 + 32]
        test byte[r12 + 39], 1
        jne clink_LBB0_117
        mov r9d, esi
        test r10d, r10d
        jne clink_LBB0_125
        xor r10d, r10d
        mov byte[rbp - 128], 1
        mov r9d, esi
        jmp clink_LBB0_129
clink_LBB0_117:
        mov rax, qword[rbp - 120]
        sub eax, esi
        setb cl
        cmp r10d, 65535
        jne clink_LBB0_134
        cmp esi, dword[rbp - 176]
        jb clink_LBB0_134
        test cl, cl
        jne clink_LBB0_134
        cmp eax, 10
        jb clink_LBB0_134
        mov r10d, dword[rdi + rsi]
        cmp r10d, 65536
        jb clink_LBB0_134
        cmp dword[rdi + rsi + 4], 0
        jne clink_LBB0_134
        cmp word[rdi + rsi + 8], 0
        jne clink_LBB0_134
        dec r10d
        lea r9d, [rsi + 10]
clink_LBB0_125:
        cmp r9d, dword[rbp - 176]
        jb clink_LBB0_134
        mov rax, qword[rbp - 120]
        sub eax, r9d
        jb clink_LBB0_134
        test r8b, r8b
        sets cl
        xor edx, edx
        push 10
        pop rdi
        div edi
        test r10d, r10d
        sete byte[rbp - 128]
        setne dl
        test cl, dl
        jne clink_LBB0_134
        cmp r10d, eax
        ja clink_LBB0_134
clink_LBB0_129:
        bt r8d, 24
        mov eax, r10d
        adc eax, 0
        imul edx, eax, 10
        mov rdi, qword[rbp - 120]
        mov dword[rbp - 168], ebx
        mov ebx, r8d
        mov r13, r14
        mov r14d, r9d
        mov r12, r15
        mov r15d, r10d
        call claim
        mov edi, dword[rbp - 168]
        mov r8, qword[rbp - 80]
        mov rdx, qword[rbp - 64]
        test eax, eax
        je clink_LBB0_134
        add r12, qword[rbp - 224]
        add r13, rdx
        test edi, edi
        mov ecx, 0
        cmove r13, rcx
        test bl, bl
        mov dword[r12 + 60], edi
        cmovs r13, rcx
        mov eax, r14d
        add rax, rdx
        cmp byte[rbp - 128], 0
        cmovne rax, rcx
        mov qword[r12], r13
        mov qword[r12 + 8], rax
        mov dword[r12 + 72], r15d
        mov rax, qword[rbp - 104]
        mov eax, dword[rax + 32]
        mov dword[r12 + 76], eax
        mov eax, dword[rbp - 56]
        mov dword[r12 + 80], eax
        mov rax, qword[rbp - 88]
        inc rax
        add r8, 40
        mov rcx, qword[rbp - 152]
        jmp clink_LBB0_102
clink_LBB0_131:
        cmp byte[verbose], 0
        lea r13, [same_path.dst]
        mov r14, qword[rbp - 48]
        je clink_LBB0_133
        lea rdi, [clink_L_str_13]
        call print
        lea rax, [paths]
        mov rdi, qword[rax + 8*r14]
        call print
        lea rdi, [clink_L_str_12]
        call print
clink_LBB0_133:
        inc r14
        push 40
        pop r15
        lea rax, [paths]
        lea r12, [same_path.src]
        jmp clink_LBB0_55
clink_LBB0_134:
        lea rdi, [clink_L_str_11]
        call print
        lea rax, [paths]
        mov rcx, qword[rbp - 48]
        mov rdi, qword[rax + 8*rcx]
        call print
        lea rdi, [clink_L_str_12]
clink_LBB0_135:
        call print
        push 1
        pop rbx
clink_LBB0_136:
        mov eax, ebx
        add rsp, 328
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB0_137:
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
        mov qword[rbp - 224], rcx
        movq xmm1, rcx
        punpcklqdq xmm1, xmm0
        mov qword[rbp - 176], rdx
        movq xmm0, rdx
        mov qword[rbp - 80], rsi
        movq xmm2, rsi
        punpcklqdq xmm2, xmm0
        mov rcx, qword[comdats]
        mov qword[rbp - 56], rcx
        test rcx, rcx
        setne sil
        mov qword[rbp - 120], rax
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
        jne clink_LBB0_266
        mov rax, qword[parts]
        mov qword[rbp - 64], rax
        xor ecx, ecx
        lea rsi, [nparts]
clink_LBB0_139:
        mov rax, qword[rbp - 144]
        cmp rcx, rax
        je clink_LBB0_164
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
        xor r12d, r12d
clink_LBB0_141:
        mov edx, dword[r14 + 24]
        sub edx, r12d
        jbe clink_LBB0_163
        mov ecx, dword[r14 + 40]
        mov esi, ecx
        imul esi, r12d
        add rsi, qword[r14]
        cmp rcx, 20
        jne clink_LBB0_144
        mov eax, dword[rsi + 12]
        jmp clink_LBB0_145
clink_LBB0_144:
        movzx edi, word[rsi + 12]
        lea eax, [rdi - 65536]
        cmp edi, 65534
        cmovb eax, edi
clink_LBB0_145:
        lea edi, [rcx - 1]
        movzx edi, byte[rdi + rsi]
        cmp edx, edi
        jbe clink_LBB0_266
        add r12d, edi
        inc r12d
        lea edx, [rax - 1]
        cmp edx, r13d
        jae clink_LBB0_141
        mov edx, dword[r14 + 28]
        imul r8, rdx, 88
        add r8, qword[rbp - 64]
        mov r9d, eax
        imul r9, r9, 88
        lea r15, [r8 + r9]
        test byte[r9 + r8 - 47], 16
        je clink_LBB0_141
        lea r8d, [rcx - 2]
        mov r8b, byte[rsi + r8]
        cmp r8b, 3
        jne clink_LBB0_159
        cmp dil, 1
        jne clink_LBB0_159
        movzx edi, byte[rsi + rcx + 14]
        test edi, edi
        je clink_LBB0_141
        cmp dil, 7
        ja clink_LBB0_266
        cmp dword[r15 - 44], 0
        jne clink_LBB0_266
        mov dword[r15 - 44], edi
        cmp edi, 5
        jne clink_LBB0_141
        movzx edi, word[rsi + rcx + 12]
        cmp rcx, 20
        jne clink_LBB0_156
        movzx ecx, word[rsi + rcx + 16]
        shl ecx, 16
        or ecx, edi
        mov edi, ecx
clink_LBB0_156:
        lea ecx, [rdi - 1]
        cmp ecx, r13d
        jae clink_LBB0_266
        cmp edi, eax
        je clink_LBB0_266
        lea eax, [rdx + rdi]
        dec eax
        mov dword[r15 - 40], eax
        jmp clink_LBB0_141
clink_LBB0_159:
        cmp r8b, 2
        jne clink_LBB0_141
        cmp qword[r15 - 64], 0
        jne clink_LBB0_141
        lea rdx, [r15 - 52]
        mov rdi, r14
        mov rbx, rdx
        call input_name
        mov qword[r15 - 64], rax
        test rax, rax
        je clink_LBB0_266
        cmp dword[rbx], 0
        jne clink_LBB0_141
        jmp clink_LBB0_266
clink_LBB0_163:
        lea rsi, [nparts]
        mov rcx, qword[rbp - 48]
        jmp clink_LBB0_139
clink_LBB0_164:
        mov eax, dword[part_mask]
        mov dword[rbp - 168], eax
        xor edx, edx
        mov r13d, dword[rbp - 168]
clink_LBB0_165:
        mov eax, dword[nparts]
        cmp rdx, rax
        jae clink_LBB0_198
        imul rcx, rdx, 88
        mov rax, qword[rbp - 64]
        test byte[rax + rcx + 41], 16
        je clink_LBB0_197
        add rcx, qword[rbp - 64]
        mov eax, dword[rcx + 44]
        cmp eax, 5
        je clink_LBB0_197
        mov qword[rbp - 88], rcx
        mov qword[rbp - 72], rdx
        mov dword[rbp - 112], eax
        test eax, eax
        je clink_LBB0_266
        mov rax, qword[rbp - 88]
        mov rax, qword[rax + 24]
        mov qword[rbp - 104], rax
        test rax, rax
        je clink_LBB0_266
        mov rax, qword[rbp - 88]
        mov r14d, dword[rax + 36]
        mov rdi, qword[rbp - 104]
        mov esi, r14d
        call name_hash
        mov r12d, eax
clink_LBB0_171:
        mov r15d, r12d
        and r15d, r13d
        mov rax, qword[rbp - 56]
        mov eax, dword[rax + 4*r15]
        test eax, eax
        je clink_LBB0_175
        mov qword[rbp - 48], rax
        dec eax
        imul rbx, rax, 88
        mov rax, qword[rbp - 64]
        cmp dword[rax + rbx + 36], r14d
        jne clink_LBB0_174
        add rbx, qword[rbp - 64]
        mov rsi, qword[rbx + 24]
        mov rdi, qword[rbp - 104]
        mov edx, r14d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_177
clink_LBB0_174:
        inc r12d
        jmp clink_LBB0_171
clink_LBB0_175:
        mov rdx, qword[rbp - 72]
        lea eax, [rdx + 1]
clink_LBB0_176:
        mov rcx, qword[rbp - 56]
        mov dword[rcx + 4*r15], eax
        jmp clink_LBB0_197
clink_LBB0_177:
        cmp dword[rbp - 112], 1
        je clink_LBB0_266
        mov eax, dword[rbp - 112]
        cmp dword[rbx + 44], eax
        jne clink_LBB0_266
        mov eax, dword[rbp - 112]
        cmp eax, 7
        je clink_LBB0_195
        cmp eax, 4
        je clink_LBB0_184
        cmp eax, 6
        je clink_LBB0_193
        cmp dword[rbp - 112], 3
        jne clink_LBB0_196
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 60]
        cmp eax, dword[rbx + 60]
        jne clink_LBB0_266
        jmp clink_LBB0_196
clink_LBB0_184:
        mov rax, qword[rbp - 88]
        mov edx, dword[rax + 60]
        cmp edx, dword[rbx + 60]
        jne clink_LBB0_266
        mov rax, qword[rbp - 88]
        mov r15d, dword[rax + 72]
        cmp r15d, dword[rbx + 72]
        jne clink_LBB0_266
        mov rax, qword[rbp - 88]
        mov rdi, qword[rax]
        test rdi, rdi
        setne al
        mov rsi, qword[rbx]
        test rsi, rsi
        sete cl
        cmp al, cl
        je clink_LBB0_266
        test rdi, rdi
        je clink_LBB0_189
        call equal_bytes
        test eax, eax
        je clink_LBB0_266
clink_LBB0_189:
        imul rax, r15, 10
        add rax, 10
        xor ecx, ecx
clink_LBB0_190:
        lea rdx, [rcx + 10]
        cmp rax, rdx
        je clink_LBB0_196
        mov rsi, qword[rbp - 88]
        mov rsi, qword[rsi + 8]
        and ecx, -2
        mov rdi, qword[rbx + 8]
        mov r8d, dword[rsi + rcx]
        cmp r8d, dword[rdi + rcx]
        jne clink_LBB0_266
        movzx esi, word[rsi + rcx + 8]
        cmp si, word[rdi + rcx + 8]
        mov rcx, rdx
        jne clink_LBB0_266
        jmp clink_LBB0_190
clink_LBB0_193:
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 60]
        cmp eax, dword[rbx + 60]
        jbe clink_LBB0_196
clink_LBB0_194:
        mov rdx, qword[rbp - 72]
        lea eax, [rdx + 1]
        mov dword[rbx + 52], eax
        jmp clink_LBB0_176
clink_LBB0_195:
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 56]
        cmp eax, dword[rbx + 56]
        ja clink_LBB0_194
clink_LBB0_196:
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 48]
        mov dword[rax + 52], ecx
        mov rdx, qword[rbp - 72]
clink_LBB0_197:
        inc rdx
        jmp clink_LBB0_165
clink_LBB0_198:
        xor ecx, ecx
        mov r8, qword[rbp - 64]
clink_LBB0_199:
        cmp rcx, rax
        je clink_LBB0_208
        imul rdx, rcx, 88
        add rdx, qword[rbp - 64]
        mov rsi, rdx
clink_LBB0_201:
        mov edi, dword[rsi + 84]
        cmp dword[rsi + 44], 5
        jne clink_LBB0_204
        test edi, edi
        jne clink_LBB0_204
        mov dword[rsi + 84], 1
        mov esi, dword[rsi + 48]
        imul rdi, rsi, 88
        lea rsi, [r8 + rdi]
        test byte[r8 + rdi + 41], 16
        jne clink_LBB0_201
        jmp clink_LBB0_266
clink_LBB0_204:
        cmp edi, 1
        je clink_LBB0_266
clink_LBB0_205:
        cmp dword[rdx + 84], 1
        jne clink_LBB0_207
        mov edi, dword[rsi + 52]
        mov dword[rdx + 52], edi
        mov dword[rdx + 84], 2
        mov edx, dword[rdx + 48]
        imul rdx, rdx, 88
        add rdx, qword[rbp - 64]
        jmp clink_LBB0_205
clink_LBB0_207:
        inc rcx
        jmp clink_LBB0_199
clink_LBB0_208:
        mov ecx, dword[nsecs]
        mov qword[rbp - 56], rcx
        mov qword[rbp - 48], 0
clink_LBB0_209:
        mov eax, eax
        mov ecx, dword[rbp - 56]
        mov qword[rbp - 72], rcx
        cmp qword[rbp - 48], rax
        jae clink_LBB0_233
        imul rdx, qword[rbp - 48], 88
        mov rax, qword[rbp - 64]
        cmp dword[rax + rdx + 52], 0
        je clink_LBB0_212
        mov rax, qword[rbp - 56]
        mov dword[rbp - 72], eax
        jmp clink_LBB0_230
clink_LBB0_212:
        mov rcx, rdx
        add rcx, qword[rbp - 64]
        mov qword[rbp - 112], rcx
        mov edx, dword[rcx + 40]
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
        mov qword[rbp - 136], rax
        mov dword[rbp - 128], edx
        bt edx, 12
        jb clink_LBB0_218
        mov rax, qword[rbp - 112]
        mov rdi, qword[rax + 16]
        mov ebx, dword[rax + 32]
        mov qword[rbp - 104], rdi
        mov esi, ebx
        call name_hash
        mov ecx, ebx
        mov r15d, eax
        mov r14, qword[rbp - 120]
clink_LBB0_214:
        mov eax, r15d
        and eax, dword[rbp - 168]
        mov r12d, dword[r14 + 4*rax]
        test r12d, r12d
        je clink_LBB0_219
        dec r12d
        imul r13, r12, 40
        mov rax, qword[rbp - 80]
        cmp dword[rax + r13 + 32], ecx
        jne clink_LBB0_217
        add r13, qword[rbp - 80]
        mov rdi, qword[r13 + 24]
        mov qword[rbp - 88], rdi
        mov rsi, qword[rbp - 104]
        mov ebx, ecx
        mov edx, ecx
        call equal_bytes
        mov ecx, ebx
        test eax, eax
        jne clink_LBB0_231
clink_LBB0_217:
        inc r15d
        jmp clink_LBB0_214
clink_LBB0_218:
        imul r13, qword[rbp - 72], 40
        add r13, qword[rbp - 80]
        mov rax, qword[rbp - 112]
        mov rax, qword[rax + 16]
        mov qword[rbp - 104], rax
        jmp clink_LBB0_220
clink_LBB0_219:
        mov rcx, qword[rbp - 56]
        inc ecx
        mov dword[r14 + 4*rax], ecx
        imul r13, qword[rbp - 72], 40
        add r13, qword[rbp - 80]
clink_LBB0_220:
        mov rax, qword[rbp - 56]
        inc eax
        mov dword[rbp - 72], eax
        mov dword[nsecs], eax
        mov r14, qword[rbp - 104]
        mov qword[r13 + 24], r14
        mov rax, qword[rbp - 112]
        mov eax, dword[rax + 32]
        mov ebx, eax
        mov dword[r13 + 32], eax
        mov eax, dword[rbp - 128]
        mov dword[r13 + 4], eax
        mov qword[rbp - 88], r14
clink_LBB0_221:
        mov ecx, eax
        xor ecx, dword[rbp - 128]
        test cl, -32
        jne clink_LBB0_266
        mov rcx, qword[rbp - 112]
        mov r12d, dword[rcx + 72]
        mov r15d, dword[r13 + 16]
        mov ecx, 6710886
        sub ecx, r15d
        cmp r12d, ecx
        ja clink_LBB0_266
        mov ecx, eax
        shr ecx, 20
        and ecx, 15
        push 5
        pop rdx
        cmove ecx, edx
        or eax, dword[rbp - 128]
        and eax, -15728641
        mov rdx, qword[rbp - 152]
        cmp edx, ecx
        cmova ecx, edx
        shl ecx, 20
        or ecx, eax
        mov dword[r13 + 4], ecx
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 112]
        mov dword[rcx + 64], eax
        cmp ebx, 13
        jne clink_LBB0_227
        mov rdi, qword[rbp - 88]
        lea rsi, [clink_L_str_26]
        push 13
        pop rdx
        call equal_bytes
        test eax, eax
        je clink_LBB0_227
        mov eax, dword[rbp - 128]
        and eax, 4224
        or r12d, eax
        jne clink_LBB0_266
        mov qword[addrsig], r13
        mov rax, qword[rbp - 112]
        mov eax, dword[rax + 60]
        add dword[r13], eax
        jmp clink_LBB0_230
clink_LBB0_227:
        mov eax, dword[r13]
        mov rcx, qword[rbp - 136]
        add eax, ecx
        dec eax
        neg ecx
        and ecx, eax
        mov rax, qword[rbp - 112]
        mov dword[rax + 68], ecx
        js clink_LBB0_266
        mov rdx, rcx
        mov rax, qword[rbp - 112]
        mov eax, dword[rax + 60]
        xor ecx, 2147483647
        cmp eax, ecx
        ja clink_LBB0_266
        add eax, edx
        mov dword[r13], eax
        add r15d, r12d
        mov dword[r13 + 16], r15d
clink_LBB0_230:
        inc qword[rbp - 48]
        mov eax, dword[nparts]
        mov ecx, dword[rbp - 72]
        mov qword[rbp - 56], rcx
        jmp clink_LBB0_209
clink_LBB0_231:
        cmp r12d, dword[rbp - 56]
        je clink_LBB0_220
        mov eax, dword[r13 + 4]
        mov rcx, qword[rbp - 56]
        mov dword[rbp - 72], ecx
        mov qword[rbp - 56], r12
        jmp clink_LBB0_221
clink_LBB0_233:
        cmp dword[rbp - 56], 65280
        jb clink_LBB0_235
        mov byte[out_stride], 1
        jmp clink_LBB0_236
clink_LBB0_235:
        cmp byte[out_stride], 1
        jne clink_LBB0_237
clink_LBB0_236:
        push 8
        pop r15
        mov r12, qword[rbp - 56]
        imul r14d, r12d, 40
        add r14d, 56
        mov dword[out_used], r14d
        mov rbx, qword[result]
        mov dword[rbx + 2], 196607
        movzx eax, word[machine]
        mov word[rbx + 6], ax
        lea rdi, [rbx + 12]
        lea rsi, [big_uuid]
        push 16
        pop rdx
        call copy_bytes
        mov dword[rbx + 44], r12d
        push 56
        pop r9
        mov al, 1
        mov dword[rbp - 104], eax
        jmp clink_LBB0_238
clink_LBB0_237:
        mov rcx, qword[rbp - 56]
        imul r14d, ecx, 40
        add r14d, 20
        mov dword[out_used], r14d
        mov rbx, qword[result]
        mov eax, dword[machine]
        mov byte[rbx], al
        mov byte[rbx + 1], ah
        mov byte[rbx + 2], cl
        mov byte[rbx + 3], ch
        push 4
        pop r15
        push 20
        pop r9
        mov dword[rbp - 104], 0
clink_LBB0_238:
        mov edx, dword[nparts]
        mov rax, qword[rbp - 64]
        add rax, 56
        xor ecx, ecx
clink_LBB0_239:
        mov esi, edx
        cmp rcx, rsi
        jae clink_LBB0_244
        cmp dword[rax - 4], 0
        jne clink_LBB0_243
        mov esi, dword[rax]
        cmp esi, dword[rbx + r15]
        jbe clink_LBB0_243
        mov dword[rbx + r15], esi
        mov edx, dword[nparts]
clink_LBB0_243:
        inc rcx
        add rax, 88
        jmp clink_LBB0_239
clink_LBB0_244:
        lea r12, [rbx + r9]
        mov rax, qword[addrsig]
        mov qword[rbp - 56], rax
        imul rdx, qword[rbp - 72], 40
        xor ecx, ecx
        mov esi, 65535
clink_LBB0_245:
        cmp rdx, rcx
        je clink_LBB0_260
        mov rax, qword[rbp - 80]
        mov edi, dword[rax + rcx]
        test edi, edi
        je clink_LBB0_250
        mov rax, qword[rbp - 80]
        test byte[rax + rcx + 4], -128
        jne clink_LBB0_250
        mov rax, qword[rbp - 80]
        add rax, rcx
        cmp rax, qword[rbp - 56]
        lea r8d, [rdi + 2*rdi]
        cmovne r8d, edi
        mov eax, 67108864
        sub eax, r14d
        cmp r8d, eax
        ja clink_LBB0_265
        add r8d, r14d
        mov dword[out_used], r8d
        mov rax, qword[rbp - 80]
        mov dword[rax + rcx + 8], r14d
        test r14d, r14d
        je clink_LBB0_266
        jmp clink_LBB0_251
clink_LBB0_250:
        mov r8d, r14d
clink_LBB0_251:
        mov rax, qword[rbp - 80]
        mov eax, dword[rax + rcx + 16]
        test eax, eax
        je clink_LBB0_256
        cmp eax, 65536
        mov r10d, eax
        sbb r10d, -1
        imul r14d, r10d, 10
        mov r10d, 67108864
        sub r10d, r8d
        cmp r14d, r10d
        ja clink_LBB0_264
        add r14d, r8d
        mov dword[out_used], r14d
        mov r10, qword[rbp - 80]
        mov dword[r10 + rcx + 12], r8d
        test r8d, r8d
        je clink_LBB0_266
        cmp eax, 65536
        jb clink_LBB0_257
        mov r10, qword[rbp - 80]
        or byte[r10 + rcx + 7], 1
        mov edi, r8d
        inc eax
        mov byte[rbx + rdi], al
        mov byte[rbx + rdi + 1], ah
        mov r8d, eax
        shr r8d, 16
        mov byte[rbx + rdi + 2], r8b
        shr eax, 24
        mov byte[rbx + rdi + 3], al
        mov edi, dword[r10 + rcx]
        jmp clink_LBB0_257
clink_LBB0_256:
        mov r14d, r8d
clink_LBB0_257:
        mov eax, ecx
        and eax, -8
        mov dword[r12 + rax + 16], edi
        mov r8, qword[rbp - 80]
        mov edi, dword[r8 + rcx + 8]
        mov dword[r12 + rax + 20], edi
        mov edi, dword[r8 + rcx + 12]
        mov dword[r12 + rax + 24], edi
        mov edi, dword[r8 + rcx + 16]
        cmp edi, esi
        cmovae edi, esi
        mov word[r12 + rax + 32], di
        mov edi, dword[r8 + rcx + 4]
        bt edi, 24
        jae clink_LBB0_259
        mov r8, qword[rbp - 80]
        add dword[r8 + rcx + 12], 10
clink_LBB0_259:
        mov dword[r12 + rax + 36], edi
        add rcx, 40
        jmp clink_LBB0_245
clink_LBB0_260:
        lea rax, [rbx + 8]
        lea rcx, [rbx + 48]
        mov edx, dword[rbp - 104]
        test dl, dl
        cmovne rax, rcx
        mov dword[rax], r14d
        mov eax, r14d
        mov qword[rbp - 360], rax
        add rax, rbx
        mov qword[rbp - 88], rax
        mov qword[symtab], rax
        movzx eax, dl
        mov qword[rbp - 232], rax
        lea ecx, [2*rax + 18]
        mov eax, dword[nmap]
        mov dword[rbp - 120], ecx
        imul eax, ecx
        mov ecx, 67108864
        sub ecx, r14d
        cmp eax, ecx
        ja clink_LBB0_266
        add eax, r14d
        mov dword[out_used], eax
        test r14d, r14d
        je clink_LBB0_266
        lea ecx, [rax - 67108861]
        cmp ecx, 3
        ja clink_LBB0_267
        and dword[str_start], 0
        jmp clink_LBB0_266
clink_LBB0_264:
        mov rax, qword[rbp - 80]
        and dword[rax + rcx + 12], 0
        jmp clink_LBB0_266
clink_LBB0_265:
        mov rax, qword[rbp - 80]
        and dword[rax + rcx + 8], 0
clink_LBB0_266:
        lea rdi, [clink_L_str_14]
        jmp clink_LBB0_135
clink_LBB0_267:
        lea ecx, [rax + 4]
        mov dword[out_used], ecx
        mov dword[str_start], eax
        test eax, eax
        je clink_LBB0_266
        lea rax, [r9 + rbx]
        inc rax
        mov qword[rbp - 48], rax
        xor r13d, r13d
        xor r15d, r15d
clink_LBB0_269:
        cmp r15, qword[rbp - 72]
        je clink_LBB0_280
        imul rax, r15, 40
        mov r14d, eax
        add r14, r12
        mov rcx, qword[rbp - 80]
        mov edx, dword[rcx + rax + 32]
        mov rsi, qword[rcx + rax + 24]
        cmp edx, 8
        ja clink_LBB0_273
        mov rdi, r14
        call copy_bytes
clink_LBB0_272:
        inc r15
        add r13d, 5
        jmp clink_LBB0_269
clink_LBB0_273:
        mov rdi, rsi
        mov esi, edx
        call add_string
        lea ecx, [rax - 1]
        cmp ecx, 9999998
        ja clink_LBB0_266
        lea ecx, [8*r13]
        add rcx, qword[rbp - 48]
        xor edi, edi
clink_LBB0_275:
        mov esi, edi
        test eax, eax
        je clink_LBB0_277
        xor edx, edx
        push 10
        pop r8
        div r8d
        or dl, 48
        inc edi
        mov byte[rbp + rsi - 320], dl
        jmp clink_LBB0_275
clink_LBB0_277:
        mov byte[r14], 47
        mov rax, rsi
clink_LBB0_278:
        sub rax, 1
        jb clink_LBB0_272
        mov dl, byte[rbp + rsi - 321]
        mov byte[rcx], dl
        inc rcx
        mov rsi, rax
        jmp clink_LBB0_278
clink_LBB0_280:
        mov eax, dword[symbol_mask]
        mov dword[rbp - 112], eax
        mov rax, qword[rbp - 232]
        add eax, eax
        lea rcx, [rax + 18]
        mov qword[rbp - 264], rcx
        lea rcx, [rax + 16]
        mov qword[rbp - 272], rcx
        or rax, 17
        mov qword[rbp - 232], rax
        mov eax, dword[nsym]
        mov qword[rbp - 192], rax
        mov dword[rbp - 204], 0
clink_LBB0_281:
        cmp dword[rbp - 204], 4
        je clink_LBB0_372
        mov qword[rbp - 240], 0
clink_LBB0_283:
        mov rax, qword[rbp - 240]
        cmp rax, qword[rbp - 144]
        je clink_LBB0_371
        mov rcx, qword[rbp - 240]
        imul rdi, rcx, 48
        inc rcx
        mov qword[rbp - 240], rcx
        cmp rcx, qword[rbp - 144]
        lea rdx, [mods]
        lea rax, [rdi + rdx + 76]
        mov rcx, rax
        lea rsi, [nparts]
        cmove rcx, rsi
        mov ecx, dword[rcx]
        add rdi, rdx
        mov qword[rbp - 152], rdi
        sub ecx, dword[rax - 48]
        mov dword[rbp - 156], ecx
        mov ecx, dword[rax - 36]
        lea eax, [rcx - 1]
        mov qword[rbp - 352], rax
        mov qword[rbp - 248], rcx
        lea eax, [rcx - 2]
        mov qword[rbp - 344], rax
        mov qword[rbp - 168], 0
clink_LBB0_285:
        mov rax, qword[rbp - 152]
        mov eax, dword[rax + 24]
        mov ecx, eax
        sub ecx, dword[rbp - 168]
        jbe clink_LBB0_283
        mov rsi, qword[rbp - 168]
        mov rdi, qword[rbp - 248]
        imul esi, edi
        mov rdx, qword[rbp - 152]
        add rsi, qword[rdx]
        cmp rdi, 20
        jne clink_LBB0_288
        mov edx, dword[rsi + 12]
        mov qword[rbp - 72], rdx
        jmp clink_LBB0_289
clink_LBB0_288:
        movzx edx, word[rsi + 12]
        lea edi, [rdx - 65536]
        cmp edx, 65534
        cmovb edi, edx
        mov qword[rbp - 72], rdi
clink_LBB0_289:
        mov rdx, qword[rbp - 352]
        movzx edi, byte[rdx + rsi]
        mov qword[rbp - 128], rdi
        cmp ecx, edi
        jbe clink_LBB0_266
        mov rdx, qword[rbp - 72]
        cmp edx, dword[rbp - 156]
        seta cl
        cmp edx, -2
        setb dl
        test cl, dl
        jne clink_LBB0_266
        mov rcx, qword[rbp - 248]
        add rcx, rsi
        mov qword[rbp - 216], rcx
        mov rcx, qword[rbp - 344]
        mov dl, byte[rcx + rsi]
        mov ecx, dword[rsi + 8]
        mov dword[rbp - 92], ecx
        mov byte[rbp - 136], dl
        cmp dl, 105
        jne clink_LBB0_297
        cmp dword[rbp - 128], 1
        jne clink_LBB0_266
        cmp dword[rbp - 72], 0
        jne clink_LBB0_266
        cmp dword[rbp - 92], 0
        jne clink_LBB0_266
        mov rcx, qword[rbp - 216]
        cmp dword[rcx], eax
        jae clink_LBB0_266
        mov rax, qword[rbp - 216]
        mov ecx, dword[rax + 4]
        add ecx, -5
        mov qword[rbp - 72], 0
        mov dword[rbp - 208], 0
        mov dword[rbp - 92], 0
        push 2
        pop rax
        cmp ecx, -4
        jb clink_LBB0_266
        jmp clink_LBB0_315
clink_LBB0_297:
        cmp dword[rbp - 128], 0
        je clink_LBB0_305
        cmp byte[rbp - 136], 103
        je clink_LBB0_305
        cmp dword[rbp - 128], 1
        jne clink_LBB0_266
        mov rax, qword[rbp - 72]
        dec eax
        cmp eax, dword[rbp - 156]
        jae clink_LBB0_266
        cmp byte[rbp - 136], 3
        je clink_LBB0_306
        cmp byte[rbp - 136], 2
        jne clink_LBB0_266
        mov rcx, qword[rbp - 216]
        movzx ecx, word[rcx - 4]
        and ecx, 48
        cmp cx, 32
        jne clink_LBB0_266
        mov rcx, qword[rbp - 216]
        cmp dword[rcx + 8], 0
        jne clink_LBB0_266
        jmp clink_LBB0_306
clink_LBB0_305:
        mov rax, qword[rbp - 72]
        dec eax
clink_LBB0_306:
        cmp eax, dword[rbp - 156]
        setb cl
        mov dword[rbp - 208], ecx
        jae clink_LBB0_311
        mov rcx, qword[rbp - 152]
        add eax, dword[rcx + 28]
        imul rax, rax, 88
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx + rax + 52]
        test ecx, ecx
        je clink_LBB0_309
        cmp byte[rbp - 136], 2
        jne clink_LBB0_370
clink_LBB0_309:
        xor eax, eax
        test ecx, ecx
        je clink_LBB0_314
        mov qword[rbp - 72], 0
        mov dword[rbp - 92], 0
clink_LBB0_311:
        xor eax, eax
        cmp byte[rbp - 136], 2
        jne clink_LBB0_315
        cmp dword[rbp - 72], 0
        jne clink_LBB0_315
        xor eax, eax
        cmp dword[rbp - 92], 0
        sete al
        lea eax, [2*rax + 1]
        mov qword[rbp - 72], 0
        jmp clink_LBB0_315
clink_LBB0_314:
        mov dword[rbp - 208], 0
clink_LBB0_315:
        cmp dword[rbp - 204], eax
        jne clink_LBB0_370
        mov rdi, qword[rbp - 152]
        lea rdx, [rbp - 320]
        call input_name
        mov qword[rbp - 48], rax
        test rax, rax
        je clink_LBB0_266
        mov r15d, dword[rbp - 320]
        test r15d, r15d
        je clink_LBB0_266
        cmp r15d, 8
        jne clink_LBB0_321
        mov rdi, qword[rbp - 48]
        lea rsi, [clink_L_str_27]
        push 8
        pop r14
        mov edx, r14d
        call equal_bytes
        mov r15d, r14d
        test eax, eax
        je clink_LBB0_321
        inc qword[rbp - 48]
        mov dword[rbp - 320], 7
        push 7
        pop rax
        mov r15d, eax
clink_LBB0_321:
        mov cl, byte[rbp - 136]
        cmp cl, 3
        sete al
        cmp cl, 6
        sete cl
        or cl, al
        cmp cl, 1
        jne clink_LBB0_328
        cmp byte[rbp - 128], 0
        jne clink_LBB0_328
        cmp dword[rbp - 72], 0
        je clink_LBB0_328
        mov rax, qword[rbp - 72]
        cmp eax, dword[rbp - 156]
        ja clink_LBB0_328
        mov r13d, r15d
        xor eax, eax
clink_LBB0_326:
        cmp r13, rax
        je clink_LBB0_329
        mov rcx, qword[rbp - 48]
        cmp byte[rcx + rax], 64
        lea rax, [rax + 1]
        jne clink_LBB0_326
clink_LBB0_328:
        mov r14d, r15d
        jmp clink_LBB0_331
clink_LBB0_329:
        mov rax, qword[rbp - 152]
        mov rdi, qword[rax + 16]
        mov qword[rbp - 336], rdi
        call length
        mov qword[rbp - 328], rax
        lea r14d, [rax + r15]
        inc r14d
        cmp r14d, 4095
        ja clink_LBB0_266
        lea eax, [r15 + 1]
        mov dword[rbp - 252], eax
        lea rdi, [add_symbols.local]
        mov rsi, qword[rbp - 48]
        mov edx, r15d
        call copy_bytes
        lea r15, [add_symbols.local]
        mov byte[r13 + r15], 64
        mov edi, dword[rbp - 252]
        add rdi, r15
        mov rsi, qword[rbp - 336]
        mov rdx, qword[rbp - 328]
        call copy_bytes
        mov dword[rbp - 320], r14d
        mov qword[rbp - 48], r15
clink_LBB0_331:
        movzx eax, byte[rbp - 136]
        cmp eax, 105
        je clink_LBB0_333
        mov r15, qword[rbp - 192]
        cmp eax, 2
        jne clink_LBB0_339
clink_LBB0_333:
        mov rdi, qword[rbp - 48]
        mov esi, r14d
        call name_hash
        mov r13d, eax
clink_LBB0_334:
        mov eax, r13d
        and eax, dword[rbp - 112]
        mov rcx, qword[rbp - 176]
        mov r15d, dword[rcx + 4*rax]
        test r15d, r15d
        je clink_LBB0_338
        dec r15d
        mov edi, r15d
        imul edi, dword[rbp - 120]
        add rdi, qword[rbp - 88]
        lea rsi, [rbp - 180]
        call sym_name
        cmp dword[rbp - 180], r14d
        jne clink_LBB0_337
        mov rdi, qword[rbp - 48]
        mov rsi, rax
        mov edx, r14d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_339
clink_LBB0_337:
        inc r13d
        jmp clink_LBB0_334
clink_LBB0_338:
        mov r15, qword[rbp - 192]
        lea ecx, [r15 + 1]
        mov rdx, qword[rbp - 176]
        mov dword[rdx + 4*rax], ecx
clink_LBB0_339:
        lea eax, [r15 + 1]
        mov rcx, qword[rbp - 152]
        mov ecx, dword[rcx + 32]
        add ecx, dword[rbp - 168]
        mov rdx, qword[rbp - 224]
        mov dword[rdx + 4*rcx], eax
        mov r13d, r15d
        imul r13d, dword[rbp - 120]
        add r13, qword[rbp - 88]
        cmp r15d, dword[rbp - 192]
        jne clink_LBB0_344
        cmp byte[rbp - 208], 0
        mov r15, qword[rbp - 128]
        mov eax, 0
        cmovne r15d, eax
        mov rax, qword[rbp - 192]
        add eax, r15d
        inc eax
        mov qword[rbp - 192], rax
        mov dword[nsym], eax
        cmp r14d, 8
        ja clink_LBB0_348
        mov eax, r14d
        xor ecx, ecx
clink_LBB0_342:
        cmp rax, rcx
        je clink_LBB0_350
        mov rdx, qword[rbp - 48]
        mov dl, byte[rdx + rcx]
        mov byte[r13 + rcx], dl
        inc rcx
        jmp clink_LBB0_342
clink_LBB0_344:
        cmp byte[rbp - 136], 105
        je clink_LBB0_370
        cmp dword[rbp - 72], 0
        jne clink_LBB0_403
        cmp byte[rbp - 104], 0
        je clink_LBB0_364
        mov eax, dword[r13 + 12]
        jmp clink_LBB0_365
clink_LBB0_348:
        mov rdi, qword[rbp - 48]
        mov esi, r14d
        call add_string
        test eax, eax
        je clink_LBB0_266
        mov dword[r13 + 4], eax
clink_LBB0_350:
        mov eax, dword[rbp - 92]
        mov dword[r13 + 8], eax
        mov rdi, r13
        mov rsi, qword[rbp - 72]
        call set_section
        mov rcx, qword[rbp - 264]
        lea rax, [rcx + r13]
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 216]
        movzx eax, word[rax - 4]
        mov word[r13 + rcx - 4], ax
        mov rax, qword[rbp - 272]
        mov cl, byte[rbp - 136]
        mov byte[r13 + rax], cl
        mov rax, qword[rbp - 232]
        mov byte[r13 + rax], r15b
        test r15d, r15d
        je clink_LBB0_352
        mov edx, r15d
        imul edx, dword[rbp - 248]
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 216]
        call copy_bytes
clink_LBB0_352:
        mov rcx, qword[rbp - 72]
        cmp ecx, dword[rbp - 156]
        seta al
        test ecx, ecx
        sete cl
        or cl, al
        jne clink_LBB0_370
        mov rax, qword[rbp - 152]
        mov eax, dword[rax + 28]
        imul r14, rax, 88
        add r14, qword[rbp - 64]
        mov eax, dword[rbp - 72]
        imul rax, rax, 88
        mov ecx, dword[rbp - 92]
        cmp ecx, dword[rax + r14 - 28]
        ja clink_LBB0_266
        add r14, rax
        mov esi, dword[r14 - 24]
        imul rax, rsi, 40
        add rax, qword[rbp - 80]
        cmp rax, qword[rbp - 56]
        jne clink_LBB0_358
        cmp byte[rbp - 136], 3
        jne clink_LBB0_266
        cmp dword[rbp - 92], 0
        jne clink_LBB0_266
        test r15d, r15d
        je clink_LBB0_266
clink_LBB0_358:
        inc esi
        mov rdi, r13
        call set_section
        mov eax, dword[rbp - 92]
        add eax, dword[r14 - 20]
        mov dword[r13 + 8], eax
        cmp byte[rbp - 136], 3
        jne clink_LBB0_370
        test r15d, r15d
        je clink_LBB0_370
        mov eax, dword[r14 - 24]
        imul rax, rax, 40
        mov rdx, qword[rbp - 80]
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
        jne clink_LBB0_362
        mov rax, qword[rbp - 48]
        and dword[rax + 8], 0
        mov eax, dword[r14 - 44]
clink_LBB0_362:
        cmp eax, 5
        jne clink_LBB0_368
        mov eax, dword[r14 - 40]
        imul rax, rax, 88
        mov rcx, qword[rbp - 64]
        lea r14, [rcx + rax]
        add r14, 64
        jmp clink_LBB0_369
clink_LBB0_364:
        movzx eax, word[r13 + 12]
        cmp eax, 65533
        ja clink_LBB0_370
clink_LBB0_365:
        test eax, eax
        jne clink_LBB0_370
        mov eax, dword[rbp - 92]
        cmp eax, dword[r13 + 8]
        jbe clink_LBB0_370
        mov eax, dword[rbp - 92]
        mov dword[r13 + 8], eax
        jmp clink_LBB0_370
clink_LBB0_368:
        add r14, -24
clink_LBB0_369:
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
clink_LBB0_370:
        mov rax, qword[rbp - 168]
        mov rcx, qword[rbp - 128]
        add eax, ecx
        inc eax
        mov qword[rbp - 168], rax
        jmp clink_LBB0_285
clink_LBB0_371:
        inc dword[rbp - 204]
        jmp clink_LBB0_281
clink_LBB0_372:
        mov rdi, qword[mapping]
        mov ecx, dword[rbp - 120]
        mov rax, qword[weak_state]
        mov qword[rbp - 48], rax
        mov rax, qword[parts]
        mov qword[rbp - 176], rax
        mov qword[rbp - 64], rcx
        lea rax, [rcx + rbx]
        mov rcx, qword[rbp - 360]
        add rax, rcx
        add rax, 3
        mov qword[rbp - 224], rax
        mov qword[rbp - 80], 0
clink_LBB0_373:
        mov rax, qword[rbp - 80]
        cmp rax, qword[rbp - 144]
        je clink_LBB0_404
        imul rsi, qword[rbp - 80], 48
        lea rax, [mods]
        add rsi, rax
        xor r9d, r9d
clink_LBB0_375:
        cmp r9d, dword[rsi + 24]
        jae clink_LBB0_402
        mov r8d, dword[rsi + 32]
        mov r10d, dword[rsi + 40]
        mov r13d, r10d
        mov r14d, r10d
        imul r14d, r9d
        add r14, qword[rsi]
        lea eax, [r8 + r9]
        mov r15d, dword[rdi + 4*rax]
        lea eax, [r13 - 1]
        movzx eax, byte[rax + r14]
        add r9d, eax
        inc r9d
        test r15d, r15d
        je clink_LBB0_375
        test al, al
        je clink_LBB0_375
        lea eax, [r13 - 2]
        movzx eax, byte[rax + r14]
        cmp eax, 105
        je clink_LBB0_380
        cmp eax, 2
        jne clink_LBB0_375
clink_LBB0_380:
        add r10, r14
        lea edx, [r15 - 1]
        mov r11d, edx
        imul r11d, dword[rbp - 120]
        mov rcx, qword[rbp - 88]
        add rcx, r11
        cmp eax, 2
        jne clink_LBB0_385
        mov rax, qword[rbp - 64]
        cmp byte[rcx + rax - 2], 2
        jne clink_LBB0_375
        mov rax, qword[rbp - 64]
        cmp byte[rcx + rax - 1], 0
        je clink_LBB0_375
        cmp r13d, 20
        jne clink_LBB0_393
        mov eax, dword[r14 + 12]
        jmp clink_LBB0_394
clink_LBB0_385:
        add r8d, dword[r10]
        mov r8d, dword[rdi + 4*r8]
        test r8d, r8d
        je clink_LBB0_266
        cmp r8d, r15d
        je clink_LBB0_266
        mov rax, qword[rbp - 272]
        cmp byte[rcx + rax], 105
        jne clink_LBB0_375
        mov edx, edx
        mov rax, qword[rbp - 48]
        cmp byte[rax + rdx], 0
        je clink_LBB0_391
        mov rax, qword[rbp - 64]
        mov eax, dword[rcx + rax]
        dec r8d
        cmp eax, r8d
        jne clink_LBB0_266
        mov r8, qword[rbp - 64]
        mov r8d, dword[rcx + r8 + 4]
        cmp r8d, dword[r10 + 4]
        jne clink_LBB0_266
        jmp clink_LBB0_392
clink_LBB0_391:
        dec r8d
        mov eax, r8d
clink_LBB0_392:
        mov r8, qword[rbp - 64]
        mov dword[rcx + r8], eax
        mov rax, qword[rbp - 48]
        mov byte[rax + rdx], 1
        jmp clink_LBB0_375
clink_LBB0_393:
        movzx ecx, word[r14 + 12]
        lea eax, [rcx - 65536]
        cmp ecx, 65534
        cmovb eax, ecx
clink_LBB0_394:
        mov ecx, dword[rsi + 28]
        add eax, ecx
        dec eax
        imul rax, rax, 88
        mov rcx, qword[rbp - 176]
        cmp dword[rcx + rax + 52], 0
        jne clink_LBB0_375
        add r11, qword[rbp - 224]
        xor ecx, ecx
clink_LBB0_396:
        cmp rcx, 12
        ja clink_LBB0_375
        mov eax, dword[r10 + rcx]
        test eax, eax
        je clink_LBB0_401
        cmp eax, dword[rsi + 24]
        jae clink_LBB0_266
        add eax, dword[rsi + 32]
        mov eax, dword[rdi + 4*rax]
        test eax, eax
        je clink_LBB0_266
        dec eax
        mov dword[r11 + rcx - 3], eax
clink_LBB0_401:
        add rcx, 12
        jmp clink_LBB0_396
clink_LBB0_402:
        inc qword[rbp - 80]
        jmp clink_LBB0_373
clink_LBB0_403:
        lea rdi, [clink_L_str_28]
        call print
        mov rdi, qword[rbp - 48]
        mov esi, r14d
        call print_name
        lea rdi, [clink_L_str_12]
        call print
        jmp clink_LBB0_266
clink_LBB0_404:
        xor ecx, ecx
clink_LBB0_405:
        cmp ecx, dword[rbp - 192]
        jae clink_LBB0_421
        mov eax, ecx
clink_LBB0_407:
        mov edx, eax
        mov rax, qword[rbp - 48]
        movzx eax, byte[rax + rdx]
        cmp eax, 1
        jne clink_LBB0_409
        mov rax, qword[rbp - 48]
        mov byte[rax + rdx], 2
        lea eax, [rdx + 1]
        imul eax, dword[rbp - 120]
        mov rdx, qword[rbp - 88]
        mov eax, dword[rdx + rax]
        jmp clink_LBB0_407
clink_LBB0_409:
        cmp eax, 2
        je clink_LBB0_266
        mov sil, 4
        cmp al, 4
        je clink_LBB0_417
        mov r8d, edx
        imul r8d, dword[rbp - 120]
        add r8, qword[rbp - 88]
        mov sil, 3
        mov rax, qword[rbp - 64]
        cmp byte[r8 + rax - 2], 2
        jne clink_LBB0_417
        cmp byte[rbp - 104], 0
        je clink_LBB0_414
        mov eax, dword[r8 + 12]
        jmp clink_LBB0_415
clink_LBB0_414:
        movzx eax, word[r8 + 12]
        cmp eax, 65533
        ja clink_LBB0_417
clink_LBB0_415:
        test eax, eax
        jne clink_LBB0_417
        cmp dword[r8 + 8], 1
        mov esi, 0
        adc sil, 3
clink_LBB0_417:
        mov rax, qword[rbp - 48]
        mov byte[rax + rdx], sil
        mov eax, ecx
clink_LBB0_418:
        mov eax, eax
        mov rdx, qword[rbp - 48]
        cmp byte[rdx + rax], 2
        jne clink_LBB0_420
        mov rdx, qword[rbp - 48]
        mov byte[rdx + rax], sil
        inc eax
        imul eax, dword[rbp - 120]
        mov rdx, qword[rbp - 88]
        mov eax, dword[rdx + rax]
        jmp clink_LBB0_418
clink_LBB0_420:
        lea eax, [rcx + 1]
        imul eax, dword[rbp - 120]
        dec eax
        mov rdx, qword[rbp - 88]
        movzx eax, byte[rdx + rax]
        add ecx, eax
        inc ecx
        jmp clink_LBB0_405
clink_LBB0_421:
        cmp qword[rbp - 56], 0
        je clink_LBB0_445
        mov r8, qword[rbp - 56]
        mov rsi, r8
        sub rsi, qword[groups]
        mov rax, rsi
        cqo
        push 40
        pop rcx
        idiv rcx
        mov ecx, dword[r8 + 8]
        add rbx, rcx
        xor r9d, r9d
        xor edx, edx
clink_LBB0_423:
        mov ecx, dword[nparts]
        cmp r9, rcx
        jae clink_LBB0_437
        imul r10, r9, 88
        mov rcx, qword[rbp - 176]
        cmp dword[rcx + r10 + 52], 0
        jne clink_LBB0_436
        add r10, qword[rbp - 176]
        cmp dword[r10 + 64], eax
        jne clink_LBB0_436
        xor r11d, r11d
clink_LBB0_427:
        mov r13d, dword[r10 + 60]
        cmp r11d, r13d
        jae clink_LBB0_436
        xor r8d, r8d
        xor ecx, ecx
clink_LBB0_429:
        cmp r13d, r11d
        je clink_LBB0_266
        cmp ecx, 21
        ja clink_LBB0_266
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
        js clink_LBB0_429
        cmp r8d, dword[r10 + 80]
        jae clink_LBB0_266
        add r8d, dword[r10 + 76]
        mov ecx, dword[rdi + 4*r8]
        test ecx, ecx
        je clink_LBB0_266
        dec ecx
        mov r8d, ecx
clink_LBB0_435:
        mov r15d, ecx
        and r15d, 127
        xor r14d, r14d
        cmp ecx, 127
        seta r14b
        shl r14d, 7
        or r14d, r15d
        mov r15d, edx
        inc edx
        shr r8d, 7
        mov byte[rbx + r15], r14b
        cmp ecx, 128
        mov ecx, r8d
        jae clink_LBB0_435
        jmp clink_LBB0_427
clink_LBB0_436:
        inc r9
        jmp clink_LBB0_423
clink_LBB0_437:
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
clink_LBB0_438:
        cmp r8d, dword[rbp - 192]
        jae clink_LBB0_445
        mov r9d, r8d
        imul r9d, dword[rbp - 120]
        add r9, qword[rbp - 88]
        cmp byte[rbp - 104], 0
        je clink_LBB0_441
        mov r10d, dword[r9 + 12]
        jmp clink_LBB0_442
clink_LBB0_441:
        movzx r11d, word[r9 + 12]
        lea r10d, [r11 - 65536]
        cmp r11d, 65534
        cmovb r10d, r11d
clink_LBB0_442:
        cmp r10d, eax
        jne clink_LBB0_444
        mov r10, qword[rbp - 264]
        mov byte[r9 + r10], dl
        mov byte[r9 + r10 + 1], cl
        mov byte[r9 + r10 + 2], sil
        mov byte[r9 + r10 + 3], dil
clink_LBB0_444:
        mov r10, qword[rbp - 232]
        movzx r9d, byte[r9 + r10]
        add r8d, r9d
        inc r8d
        jmp clink_LBB0_438
clink_LBB0_445:
        mov qword[rbp - 56], 0
        mov dword[rbp - 80], 0
clink_LBB0_446:
        mov eax, dword[nparts]
        cmp qword[rbp - 56], rax
        jae clink_LBB0_493
        mov rax, qword[parts]
        imul rcx, qword[rbp - 56], 88
        lea r13, [rax + rcx]
        mov ecx, dword[rax + rcx + 52]
        test rcx, rcx
        je clink_LBB0_455
        cmp dword[r13 + 44], 4
        jne clink_LBB0_492
        imul rcx, rcx, 88
        add rax, rcx
        mov edx, dword[r13 + 72]
        mov rcx, qword[mapping]
        imul rdx, rdx, 10
        add rdx, 10
        xor edi, edi
clink_LBB0_450:
        lea rsi, [rdi + 10]
        cmp rdx, rsi
        je clink_LBB0_492
        mov r8, qword[r13 + 8]
        and edi, -2
        mov r9d, dword[r8 + rdi + 4]
        cmp r9d, dword[r13 + 80]
        jae clink_LBB0_266
        mov r8, qword[rax - 80]
        mov r8d, dword[r8 + rdi + 4]
        cmp r8d, dword[rax - 8]
        jae clink_LBB0_266
        add r9d, dword[r13 + 76]
        mov r9d, dword[rcx + 4*r9]
        test r9d, r9d
        je clink_LBB0_266
        add r8d, dword[rax - 12]
        mov rdi, rsi
        cmp r9d, dword[rcx + 4*r8]
        jne clink_LBB0_266
        jmp clink_LBB0_450
clink_LBB0_455:
        mov eax, dword[r13 + 64]
        imul rax, rax, 40
        add rax, qword[groups]
        mov qword[rbp - 64], rax
        cmp rax, qword[addrsig]
        je clink_LBB0_492
        mov rsi, qword[r13]
        test rsi, rsi
        je clink_LBB0_458
        mov rax, qword[rbp - 64]
        mov eax, dword[rax + 8]
        add rax, qword[result]
        mov edx, dword[r13 + 60]
        mov edi, dword[r13 + 68]
        add rdi, rax
        call copy_bytes
clink_LBB0_458:
        xor r14d, r14d
        xor r15d, r15d
clink_LBB0_459:
        mov eax, dword[r13 + 72]
        cmp r15, rax
        jae clink_LBB0_492
        mov rcx, qword[r13 + 8]
        mov edi, r14d
        and edi, -2
        lea rsi, [rcx + rdi]
        mov edx, dword[rcx + rdi]
        mov eax, dword[rcx + rdi + 4]
        movzx ecx, word[rcx + rdi + 8]
        mov r9, qword[rbp - 64]
        mov edi, dword[r9 + 12]
        lea r8d, [rdi + 10]
        add rdi, qword[result]
        mov qword[rbp - 144], rdi
        mov dword[r9 + 12], r8d
        test ecx, ecx
        je clink_LBB0_464
        mov edi, dword[machine]
        mov r8d, edi
        xor r8d, 34404
        mov r9d, ecx
        xor r9d, 15
        or r9d, r8d
        jne clink_LBB0_466
        test r15, r15
        je clink_LBB0_266
        cmp word[rsi - 2], 14
        jne clink_LBB0_266
clink_LBB0_464:
        mov rdi, qword[rbp - 144]
        push 10
        pop rdx
        call copy_bytes
clink_LBB0_465:
        inc r15
        add r14, 10
        jmp clink_LBB0_459
clink_LBB0_466:
        cmp edi, 332
        jne clink_LBB0_472
        cmp ecx, 20
        ja clink_LBB0_266
        mov esi, 591366
        bt esi, ecx
        jb clink_LBB0_475
        mov esi, 1185984
        bt esi, ecx
        jae clink_LBB0_477
        push 4
        jmp clink_LBB0_471
clink_LBB0_472:
        cmp cx, 16
        ja clink_LBB0_266
        push 8
        pop rsi
        cmp ecx, 1
        je clink_LBB0_478
        cmp ecx, 10
        jne clink_LBB0_476
clink_LBB0_475:
        push 2
clink_LBB0_471:
        pop rsi
        jmp clink_LBB0_478
clink_LBB0_476:
        xor esi, esi
        cmp ecx, 12
        setne sil
        lea esi, [rsi + 2*rsi]
        inc esi
        jmp clink_LBB0_478
clink_LBB0_477:
        mov esi, 303104
        bt esi, ecx
        push 1
        pop rsi
        jae clink_LBB0_266
clink_LBB0_478:
        mov r8d, dword[r13 + 60]
        sub r8d, edx
        jb clink_LBB0_266
        cmp esi, r8d
        ja clink_LBB0_266
        add edx, dword[r13 + 68]
        mov rbx, qword[rbp - 144]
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
        jne clink_LBB0_484
        cmp edi, 332
        jne clink_LBB0_484
        cmp eax, -1
        jne clink_LBB0_484
        mov rax, qword[rbp - 144]
        or dword[rax + 4], -1
        jmp clink_LBB0_465
clink_LBB0_484:
        cmp eax, dword[r13 + 80]
        jae clink_LBB0_266
        mov rcx, qword[mapping]
        add eax, dword[r13 + 76]
        mov r12d, dword[rcx + 4*rax]
        test r12d, r12d
        je clink_LBB0_266
        dec r12d
        cmp byte[strict], 1
        jne clink_LBB0_491
        mov ebx, r12d
        mov rax, qword[rbp - 48]
        cmp byte[rax + rbx], 4
        jne clink_LBB0_491
        cmp dword[rbp - 80], 0
        jne clink_LBB0_490
        lea rdi, [clink_L_str_18]
        call print
clink_LBB0_490:
        movzx eax, byte[out_stride]
        lea edi, [2*rax + 18]
        imul edi, r12d
        add rdi, qword[symtab]
        lea rsi, [rbp - 320]
        call sym_name
        mov esi, dword[rbp - 320]
        mov rdi, rax
        call print_name
        lea rdi, [clink_L_str_12]
        call print
        mov rax, qword[weak_state]
        mov qword[rbp - 48], rax
        mov byte[rax + rbx], 5
        push 1
        pop rax
        mov dword[rbp - 80], eax
clink_LBB0_491:
        mov rax, qword[rbp - 144]
        mov dword[rax + 4], r12d
        jmp clink_LBB0_465
clink_LBB0_492:
        inc qword[rbp - 56]
        jmp clink_LBB0_446
clink_LBB0_493:
        cmp dword[rbp - 80], 0
        jne clink_LBB0_266
        mov rsi, qword[result]
        lea rax, [rsi + 12]
        lea rcx, [rsi + 52]
        cmp byte[rbp - 104], 0
        cmovne rax, rcx
        mov edi, dword[nsym]
        mov dword[rax], edi
        mov eax, dword[str_start]
        mov r12d, dword[out_used]
        mov edx, r12d
        sub edx, eax
        mov dword[rsi + rax], edx
        mov r14d, edi
        sub r14d, dword[nmap]
        jae clink_LBB0_496
        add rsi, rax
        movzx eax, byte[out_stride]
        lea r15d, [2*rax + 18]
        imul edi, r15d
        add rdi, qword[symtab]
        call copy_bytes
        imul r14d, r15d
        add r14d, r12d
        mov dword[out_used], r14d
clink_LBB0_496:
        cmp byte[verbose], 1
        jne clink_LBB0_498
        cmp dword[machine], 332
        lea rax, [clink_L_str_19]
        lea rdi, [clink_L_str_20]
        cmove rdi, rax
        call print
        lea rax, [clink_L_str_21]
        lea rdi, [clink_L_str_22]
        cmp byte[rbp - 104], 0
        cmovne rdi, rax
        call print
        mov edi, dword[nsecs]
        call print_num
        lea rdi, [clink_L_str_23]
        call print
        mov edi, dword[nsym]
        call print_num
        lea rdi, [clink_L_str_24]
        call print
        mov edi, dword[out_used]
        call print_num
        lea rdi, [clink_L_str_25]
        call print
clink_LBB0_498:
        xor r15d, r15d
        push 6
        pop rdi
        mov rsi, qword[rbp - 200]
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
        test rax, rax
        jne clink_LBB0_504
        mov r12d, 16384
        push 7
        pop r13
clink_LBB0_500:
        mov r14d, dword[out_used]
        sub r14d, r15d
        jbe clink_LBB0_502
        cmp r14d, r12d
        cmovae r14d, r12d
        mov esi, r15d
        add rsi, qword[result]
        mov rdi, r13
        mov rdx, r14
        xor ecx, ecx
        call clink_mutate
        add r14d, r15d
        mov r15d, r14d
        test rax, rax
        je clink_LBB0_500
        jmp clink_LBB0_503
clink_LBB0_502:
        push 8
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
        test rax, rax
        je clink_LBB0_505
clink_LBB0_503:
        push 9
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
clink_LBB0_504:
        lea rdi, [clink_L_str_15]
        jmp clink_LBB0_135
clink_LBB0_505:
        cmp byte[verbose], 1
        jne clink_LBB0_52
        lea rdi, [clink_L_str_16]
        call print
        mov rdi, qword[rbp - 200]
        call print
        lea rdi, [clink_L_str_12]
        call print
        jmp clink_LBB0_52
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
        lea rdi, [clink_L_str_17]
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
        jne clink_LBB6_2
        xor eax, eax
        cmp byte[r14 + 1], 58
        sete al
        lea r14, [r14 + 2*rax]
        mov al, byte[r14]
clink_LBB6_2:
        xor r15d, r15d
        cmp al, 47
        je clink_LBB6_10
        cmp byte[normalize.cwd], 0
        jne clink_LBB6_6
        lea rdi, [normalize.cwd]
        mov esi, 4096
        call clink_cwd
        test rax, rax
        js clink_LBB6_5
clink_LBB6_6:
        lea r12, [normalize.cwd]
        mov rdi, r12
        call length
        test eax, eax
        je clink_LBB6_7
        mov r15d, eax
        lea eax, [r15 - 1]
        cmp byte[rax + r12], 47
        cmove r15d, eax
        jmp clink_LBB6_9
clink_LBB6_7:
        xor r15d, r15d
clink_LBB6_9:
        lea rsi, [normalize.cwd]
        mov rdi, rbx
        mov edx, r15d
        call copy_bytes
clink_LBB6_10:
        mov rdx, r14
clink_LBB6_11:
        mov r14, rdx
clink_LBB6_12:
        movzx ecx, byte[r14]
        cmp ecx, 47
        jne clink_LBB6_13
        inc r14
        jmp clink_LBB6_12
clink_LBB6_13:
        mov eax, r15d
        test ecx, ecx
        je clink_LBB6_30
        xor r12d, r12d
        mov edx, ecx
clink_LBB6_15:
        test dl, dl
        je clink_LBB6_18
        movzx edx, dl
        cmp edx, 47
        je clink_LBB6_18
        mov dl, byte[r14 + r12 + 1]
        inc r12
        jmp clink_LBB6_15
clink_LBB6_18:
        cmp r12d, 1
        jne clink_LBB6_19
        lea rdx, [r14 + r12]
        cmp cl, 46
        je clink_LBB6_11
        jmp clink_LBB6_27
clink_LBB6_19:
        cmp r12d, 2
        jne clink_LBB6_27
        cmp cl, 46
        jne clink_LBB6_27
        cmp byte[r14 + 1], 46
        jne clink_LBB6_27
        test r15d, r15d
        je clink_LBB6_5
        dec rax
clink_LBB6_24:
        mov rdx, rax
        add rax, -1
        setb cl
        dec r15d
        cmp byte[rbx + rdx], 47
        je clink_LBB6_29
        test cl, cl
        jne clink_LBB6_24
        jmp clink_LBB6_29
clink_LBB6_27:
        inc r15d
        lea r13, [r15 + r12]
        cmp r13d, 4095
        ja clink_LBB6_5
        mov byte[rbx + rax], 47
        mov edi, r15d
        add rdi, rbx
        mov rsi, r14
        mov edx, r12d
        call copy_bytes
        mov r15d, r13d
clink_LBB6_29:
        add r14, r12
        jmp clink_LBB6_10
clink_LBB6_30:
        xor ecx, ecx
clink_LBB6_31:
        cmp rax, rcx
        je clink_LBB6_32
        movzx edx, byte[rbx + rcx]
        lea esi, [rdx - 65]
        lea edi, [rdx + 32]
        cmp sil, 26
        movzx esi, dil
        cmovae esi, edx
        mov byte[rbx + rcx], sil
        inc rcx
        jmp clink_LBB6_31
clink_LBB6_32:
        mov byte[rbx + rax], 0
        xor eax, eax
        test r15d, r15d
        setne al
clink_LBB6_33:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB6_5:
        xor eax, eax
        jmp clink_LBB6_33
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
claim:
        push 1
        pop rax
        test edx, edx
        je clink_LBB9_3
        sub edi, esi
        setb cl
        cmp edx, edi
        seta dil
        or dil, cl
        je clink_LBB9_4
        xor eax, eax
clink_LBB9_3:
        ret
clink_LBB9_4:
        push rbp
        mov rbp, rsp
        push rbx
        mov r9, qword[regions]
        push 8
        pop r10
        push -1
        pop r11
clink_LBB9_5:
        test edx, edx
        je clink_LBB9_8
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
        jne clink_LBB9_7
        or bl, r8b
        mov byte[r9 + rcx], bl
        add esi, edi
        sub edx, edi
        jmp clink_LBB9_5
clink_LBB9_7:
        xor eax, eax
clink_LBB9_8:
        pop rbx
        pop rbp
        ret
bounded:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
clink_LBB10_1:
        cmp rcx, rax
        je clink_LBB10_4
        cmp byte[rdi + rax], 0
        je clink_LBB10_5
        inc rax
        jmp clink_LBB10_1
clink_LBB10_4:
        mov eax, ecx
clink_LBB10_5:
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
        jb clink_LBB11_1
        mov eax, dword[rdi + 36]
        sub eax, esi
        jbe clink_LBB11_1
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
        jmp clink_LBB11_4
clink_LBB11_1:
        xor ebx, ebx
clink_LBB11_4:
        mov rax, rbx
        add rsp, 8
        pop rbx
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
clink_LBB12_1:
        mov eax, ecx
        lea ecx, [rax + rax]
        cmp eax, edi
        jb clink_LBB12_1
        dec eax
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
        ja clink_LBB13_3
        add ecx, r14d
        mov dword[out_used], ecx
        test r14, r14
        je clink_LBB13_3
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
clink_LBB13_3:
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
        je clink_LBB14_2
        push 8
        pop rsi
        mov rdi, r14
        call bounded
        jmp clink_LBB14_3
clink_LBB14_2:
        mov eax, dword[str_start]
        add rax, qword[result]
        mov r14d, dword[r14 + 4]
        add r14, rax
        mov rdi, r14
        call length
clink_LBB14_3:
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
clink_LBB15_1:
        test ebx, ebx
        je clink_LBB15_4
        mov r15d, ebx
        mov rdi, r14
        mov rsi, r15
        call console_out
        test rax, rax
        jle clink_LBB15_4
        add r14, rax
        sub ebx, eax
        cmp rax, r15
        jle clink_LBB15_1
clink_LBB15_4:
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
clink_LBB16_1:
        mov eax, ecx
        xor edx, edx
        div esi
        or dl, 48
        mov byte[rbp + r8 - 1], dl
        dec r8
        cmp ecx, 9
        mov ecx, eax
        ja clink_LBB16_1
        mov esi, r8d
        neg esi
        add rdi, r8
        call print_name
        add rsp, 16
        pop rbp
        ret
name_hash:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov ecx, -2128831035
        xor edx, edx
clink_LBB17_1:
        cmp eax, edx
        je clink_LBB17_3
        movzx esi, byte[rdi + rdx]
        xor ecx, esi
        imul ecx, ecx, 16777619
        inc rdx
        jmp clink_LBB17_1
clink_LBB17_3:
        mov eax, ecx
        shr eax, 16
        xor eax, ecx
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
        je clink_LBB18_2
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
clink_LBB18_2:
        mov esi, dword[r14 + 4]
        mov rdx, rbx
        pop rbx
        pop r14
        pop rbp
        jmp long_name
set_section:
        push rbp
        mov rbp, rsp
        cmp byte[out_stride], 1
        jne clink_LBB19_2
        mov eax, esi
        shr eax, 16
        mov byte[rdi + 14], al
        mov eax, esi
        shr eax, 24
        mov byte[rdi + 15], al
clink_LBB19_2:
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
        db 82,101,97,100,32,0
clink_L_str_14:
        db 99,108,105,110,107,58,32,99,97,110,110,111,116,32,109,101,114,103,101,32,111,98,106,101,99,116,115,10,0
clink_L_str_15:
        db 99,108,105,110,107,58,32,119,114,105,116,101,32,102,97,105,108,101,100,10,0
clink_L_str_16:
        db 87,114,111,116,101,32,0
clink_L_str_17:
        db 85,115,97,103,101,58,32,99,108,105,110,107,32,91,45,111,32,111,117,116,112,117,116,46,111,98,106,93,32,91,45,118,124,45,45,118,101,114,98,111,115,101,93,32,91,45,45,110,111,45,117,110,100,101,102,105,110,101,100,93,32,102,105,108,101,46,111,98,106,32,46,46,46,10,76,105,110,107,32,105,51,56,54,32,111,114,32,65,77,68,54,52,32,67,79,70,70,32,97,110,100,32,66,105,103,79,98,106,32,105,110,112,117,116,115,32,102,111,114,32,111,110,101,32,109,97,99,104,105,110,101,46,10,45,45,110,111,45,117,110,100,101,102,105,110,101,100,32,100,105,97,103,110,111,115,101,115,32,117,110,114,101,115,111,108,118,101,100,32,114,101,108,111,99,97,116,105,111,110,115,32,98,101,102,111,114,101,32,119,114,105,116,105,110,103,46,10,68,101,102,97,117,108,116,32,111,117,116,112,117,116,58,32,97,46,111,117,116,46,111,98,106,10,0
        align 16
big_uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
clink_L_str_18:
        db 85,110,100,101,102,105,110,101,100,32,115,121,109,98,111,108,115,32,102,111,117,110,100,44,32,97,98,111,114,116,105,110,103,10,85,110,100,101,102,105,110,101,100,58,10,0
clink_L_str_19:
        db 105,51,56,54,32,0
clink_L_str_20:
        db 65,77,68,54,52,32,0
clink_L_str_21:
        db 66,105,103,79,98,106,58,32,0
clink_L_str_22:
        db 67,79,70,70,58,32,0
clink_L_str_23:
        db 32,115,101,99,116,105,111,110,115,44,32,0
clink_L_str_24:
        db 32,115,121,109,98,111,108,32,114,101,99,111,114,100,115,44,32,0
clink_L_str_25:
        db 32,98,121,116,101,115,10,0
clink_L_str_26:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
clink_L_str_27:
        db 95,69,88,80,79,82,84,83,0
clink_L_str_28:
        db 99,108,105,110,107,58,32,100,117,112,108,105,99,97,116,101,32,101,120,116,101,114,110,97,108,32,100,101,102,105,110,105,116,105,111,110,58,32,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 4
strict:
        rb 1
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
        align 16
mods:
        rb 12288
        align 16
arguments:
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
        align 4
machine:
        rb 4
        align 4
out_stride:
        rb 1
        align 4
nparts:
        rb 4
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
