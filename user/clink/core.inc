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
        xor edx, edx
        mov r15d, 0
        test rdi, rdi
        je clink_LBB0_23
        push 1
        pop r12
        xor r15d, r15d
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
        jb clink_LBB0_133
        cmp r10, 4094
        jg clink_LBB0_133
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
        jne clink_LBB0_133
        cmp r10, rsi
        je clink_LBB0_133
        mov byte[r10 + rcx], 0
        inc r10
        mov qword[r14 + 8*r15], r8
        inc r15
        mov rsi, r10
        jmp clink_LBB0_2
clink_LBB0_23:
        lea rdi, [paths]
        push 1
        pop r12
        xor r14d, r14d
        mov qword[rbp - 184], 0
        xor ebx, ebx
clink_LBB0_24:
        mov esi, r14d
        cmp ebx, r15d
        jge clink_LBB0_47
        movsxd rcx, ebx
        mov r13, qword[rdi + 8*rcx]
        test edx, edx
        je clink_LBB0_27
        inc r14d
        mov qword[rdi + 8*rsi], r13
        mov edx, r12d
        jmp clink_LBB0_40
clink_LBB0_27:
        mov qword[rbp - 152], rsi
        mov rdi, r13
        lea rsi, [clink_L_str]
        call same
        test eax, eax
        je clink_LBB0_29
        mov edx, r12d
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
        inc ebx
        jmp clink_LBB0_24
clink_LBB0_41:
        mov rdi, r13
        lea rsi, [clink_L_str_8]
        call same
        test eax, eax
        je clink_LBB0_45
        inc ebx
        cmp ebx, r15d
        lea rdi, [paths]
        je clink_LBB0_133
        cmp qword[rbp - 184], 0
        jne clink_LBB0_133
        movsxd rcx, ebx
        mov rcx, qword[rdi + 8*rcx]
        mov qword[rbp - 184], rcx
        jmp clink_LBB0_46
clink_LBB0_45:
        inc r14d
        mov rax, qword[rbp - 152]
        lea rdi, [paths]
        mov qword[rdi + 8*rax], r13
clink_LBB0_46:
        xor edx, edx
        jmp clink_LBB0_40
clink_LBB0_47:
        test r14d, r14d
        je clink_LBB0_51
        mov rcx, qword[rbp - 184]
        test rcx, rcx
        lea rdx, [clink_L_str_9]
        cmovne rdx, rcx
        mov qword[rbp - 184], rdx
        cmp r14d, 256
        ja clink_LBB0_133
        mov qword[rbp - 152], rsi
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
        je clink_LBB0_53
        lea rdi, [clink_L_str_10]
        jmp clink_LBB0_132
clink_LBB0_51:
        call usage
clink_LBB0_52:
        xor r12d, r12d
        jmp clink_LBB0_133
clink_LBB0_53:
        lea rbx, [same_path.src]
        lea r15, [same_path.dst]
        push 34
        pop r13
        xor r14d, r14d
        lea rax, [paths]
clink_LBB0_54:
        cmp r14, qword[rbp - 152]
        je clink_LBB0_134
        mov qword[rbp - 80], r14
        mov r14, qword[rax + 8*r14]
        mov rdi, qword[rbp - 184]
        mov rsi, rbx
        call normalize
        test eax, eax
        je clink_LBB0_131
        mov rdi, r14
        mov rsi, r15
        call normalize
        test eax, eax
        je clink_LBB0_131
        mov rdi, rbx
        mov rsi, r15
        call same
        test eax, eax
        jne clink_LBB0_131
        lea rax, [paths]
        mov rcx, qword[rbp - 80]
        mov r14, qword[rax + 8*rcx]
        mov rdi, r13
        mov rsi, r14
        lea rdx, [rbp - 288]
        push 40
        pop rcx
        call clink_mutate
        test rax, rax
        jne clink_LBB0_131
        test byte[rbp - 288], 16
        jne clink_LBB0_131
        mov rdx, qword[rbp - 256]
        cmp rdx, 20
        jb clink_LBB0_131
        mov esi, dword[in_used]
        mov eax, 67108864
        sub eax, esi
        cmp rdx, rax
        ja clink_LBB0_131
        add rsi, qword[inputs]
        mov qword[rbp - 56], rsi
        mov rdi, r14
        mov qword[rbp - 64], rdx
        call load_bounded
        mov r8, qword[rbp - 56]
        mov rdi, qword[rbp - 64]
        cmp rax, rdi
        jne clink_LBB0_131
        add dword[in_used], edi
        movzx eax, word[r8]
        test ax, ax
        push 20
        pop r15
        push 56
        pop rcx
        cmove r15d, ecx
        je clink_LBB0_69
        cmp ax, -31132
        jne clink_LBB0_131
        cmp word[r8 + 16], 0
        jne clink_LBB0_131
        movzx eax, word[r8 + 18]
        test ax, 8194
        jne clink_LBB0_131
        movzx r12d, word[r8 + 2]
        cmp r12d, 65279
        ja clink_LBB0_131
        mov eax, dword[r8 + 4]
        mov dword[rbp - 104], eax
        mov r9d, dword[r8 + 8]
        mov eax, dword[r8 + 12]
        mov dword[rbp - 168], eax
        push 18
        jmp clink_LBB0_79
clink_LBB0_69:
        cmp rdi, 56
        jb clink_LBB0_131
        cmp word[r8 + 2], -1
        jne clink_LBB0_131
        cmp word[r8 + 4], 2
        jne clink_LBB0_131
        cmp word[r8 + 6], -31132
        jne clink_LBB0_131
        lea rdi, [r8 + 12]
        lea rsi, [big_uuid]
        push 16
        pop rdx
        call equal_bytes
        mov r8, qword[rbp - 56]
        mov rdi, qword[rbp - 64]
        test eax, eax
        je clink_LBB0_131
        cmp dword[r8 + 28], 0
        jne clink_LBB0_131
        cmp dword[r8 + 32], 0
        jne clink_LBB0_131
        cmp dword[r8 + 36], 0
        jne clink_LBB0_131
        cmp dword[r8 + 40], 0
        jne clink_LBB0_131
        mov eax, dword[r8 + 8]
        mov dword[rbp - 104], eax
        mov r12d, dword[r8 + 44]
        mov r9d, dword[r8 + 48]
        mov eax, dword[r8 + 52]
        mov dword[rbp - 168], eax
        mov byte[out_stride], 1
        push 20
clink_LBB0_79:
        pop rax
        mov ecx, eax
        imul rdx, qword[rbp - 80], 48
        lea rax, [mods]
        add rdx, rax
        mov qword[rdx + 16], r14
        mov qword[rbp - 88], rdx
        mov dword[rdx + 40], ecx
        test r12d, r12d
        mov r14d, dword[rbp - 168]
        je clink_LBB0_131
        mov eax, 262144
        sub eax, dword[nparts]
        cmp r12d, eax
        ja clink_LBB0_131
        mov eax, edi
        sub eax, r15d
        xor edx, edx
        push 40
        pop rsi
        div esi
        cmp r12d, eax
        ja clink_LBB0_131
        mov ebx, dword[nmap]
        mov eax, 1048576
        sub eax, ebx
        cmp r14d, eax
        ja clink_LBB0_131
        imul eax, r12d, 40
        add eax, r15d
        test r9d, r9d
        mov dword[rbp - 128], eax
        je clink_LBB0_88
        cmp r9d, eax
        jb clink_LBB0_131
        lea eax, [rdi - 4]
        sub eax, r9d
        jb clink_LBB0_131
        xor edx, edx
        div ecx
        cmp r14d, eax
        ja clink_LBB0_131
        jmp clink_LBB0_89
clink_LBB0_88:
        test r14d, r14d
        jne clink_LBB0_131
clink_LBB0_89:
        mov eax, r9d
        lea rsi, [r8 + rax]
        imul ecx, r14d
        lea rdx, [rsi + rcx]
        mov r8, qword[rbp - 88]
        mov qword[r8], rsi
        mov dword[r8 + 24], r14d
        mov qword[r8 + 8], rdx
        test r9d, r9d
        je clink_LBB0_92
        mov edx, dword[rdx]
        mov dword[r8 + 36], edx
        cmp rdx, 4
        jb clink_LBB0_131
        add rax, rcx
        mov rcx, rdi
        sub rcx, rax
        cmp rcx, rdx
        jge clink_LBB0_93
        jmp clink_LBB0_131
clink_LBB0_92:
        and dword[r8 + 36], 0
clink_LBB0_93:
        mov eax, edi
        add eax, 7
        shr eax, 3
        mov rcx, qword[regions]
        xor edx, edx
clink_LBB0_94:
        cmp rax, rdx
        je clink_LBB0_96
        mov byte[rcx + rdx], 0
        inc rdx
        jmp clink_LBB0_94
clink_LBB0_96:
        xor esi, esi
        mov edx, dword[rbp - 128]
        mov r13d, r15d
        mov r15d, r9d
        call claim
        mov rdi, qword[rbp - 64]
        test eax, eax
        je clink_LBB0_131
        mov esi, r15d
        mov r15d, r13d
        mov rax, qword[rbp - 88]
        mov edx, dword[rax + 40]
        imul edx, r14d
        add edx, dword[rax + 36]
        call claim
        mov rcx, qword[rbp - 56]
        test eax, eax
        je clink_LBB0_131
        mov rdx, qword[rbp - 88]
        mov dword[rdx + 32], ebx
        mov eax, dword[nparts]
        mov dword[rdx + 28], eax
        add ebx, r14d
        mov dword[nmap], ebx
        mov eax, r15d
        add rax, rcx
        mov rcx, qword[parts]
        mov qword[rbp - 216], rcx
        mov ecx, r12d
        mov qword[rbp - 112], rax
        mov r8, rax
        xor eax, eax
        mov qword[rbp - 176], rcx
clink_LBB0_99:
        cmp rax, rcx
        je clink_LBB0_128
        mov qword[rbp - 48], rax
        imul r15, rax, 40
        add r15, qword[rbp - 112]
        mov rdi, r15
        push 8
        pop rsi
        mov qword[rbp - 72], r8
        call bounded
        mov r9, qword[rbp - 72]
        mov r8, qword[rbp - 64]
        mov dword[rbp - 156], eax
        test eax, eax
        je clink_LBB0_131
        mov ecx, eax
        cmp byte[r15], 47
        mov rax, r15
        jne clink_LBB0_107
        mov eax, ecx
        xor esi, esi
        push 1
        pop rcx
clink_LBB0_103:
        cmp rax, rcx
        je clink_LBB0_106
        movzx edx, byte[r9 + rcx]
        lea edi, [rdx - 58]
        cmp dil, -10
        jb clink_LBB0_131
        imul esi, esi, 10
        add esi, edx
        add esi, -48
        inc rcx
        jmp clink_LBB0_103
clink_LBB0_106:
        mov rdi, qword[rbp - 88]
        lea rdx, [rbp - 156]
        call long_name
        mov r8, qword[rbp - 64]
        test rax, rax
        je clink_LBB0_131
clink_LBB0_107:
        mov r9d, dword[r15 + 36]
        mov ecx, r9d
        not ecx
        test ecx, 15728640
        je clink_LBB0_131
        cmp word[r15 + 34], 0
        jne clink_LBB0_131
        mov ecx, dword[nparts]
        lea edx, [rcx + 1]
        mov dword[nparts], edx
        imul rbx, rcx, 88
        mov rcx, qword[rbp - 216]
        mov qword[rcx + rbx + 16], rax
        mov eax, dword[rbp - 156]
        mov dword[rcx + rbx + 32], eax
        mov eax, r9d
        and eax, -16777217
        mov dword[rcx + rbx + 40], eax
        mov eax, dword[rbp - 104]
        mov dword[rcx + rbx + 56], eax
        mov r12d, dword[r15 + 16]
        mov r14d, dword[r15 + 20]
        test r14, r14
        sete al
        test r9b, r9b
        sets cl
        test cl, al
        jne clink_LBB0_111
        mov edi, r8d
        mov esi, r14d
        mov edx, r12d
        mov r13d, r9d
        call claim
        mov r9d, r13d
        mov r8, qword[rbp - 64]
        test eax, eax
        je clink_LBB0_131
clink_LBB0_111:
        mov esi, dword[r15 + 24]
        movzx r11d, word[r15 + 32]
        test byte[r15 + 39], 1
        jne clink_LBB0_114
        mov r10d, esi
        test r11d, r11d
        jne clink_LBB0_122
        xor r11d, r11d
        mov byte[rbp - 120], 1
        mov r10d, esi
        jmp clink_LBB0_126
clink_LBB0_114:
        mov eax, r8d
        sub eax, esi
        setb cl
        cmp r11d, 65535
        jne clink_LBB0_131
        cmp esi, dword[rbp - 128]
        jb clink_LBB0_131
        test cl, cl
        jne clink_LBB0_131
        cmp eax, 10
        jb clink_LBB0_131
        mov rax, qword[rbp - 56]
        mov r11d, dword[rax + rsi]
        cmp r11d, 65536
        jb clink_LBB0_131
        mov rax, qword[rbp - 56]
        cmp dword[rax + rsi + 4], 0
        jne clink_LBB0_131
        mov rax, qword[rbp - 56]
        cmp word[rax + rsi + 8], 0
        jne clink_LBB0_131
        dec r11d
        lea r10d, [rsi + 10]
clink_LBB0_122:
        cmp r10d, dword[rbp - 128]
        jb clink_LBB0_131
        mov eax, r8d
        sub eax, r10d
        jb clink_LBB0_131
        test r9b, r9b
        sets cl
        xor edx, edx
        push 10
        pop rdi
        div edi
        test r11d, r11d
        sete byte[rbp - 120]
        setne dl
        test cl, dl
        jne clink_LBB0_131
        cmp r11d, eax
        ja clink_LBB0_131
clink_LBB0_126:
        bt r9d, 24
        mov eax, r11d
        adc eax, 0
        imul edx, eax, 10
        mov edi, r8d
        mov dword[rbp - 136], r12d
        mov r12d, r9d
        mov r13, r14
        mov r14d, r10d
        mov r15d, r11d
        call claim
        mov edi, dword[rbp - 136]
        mov r8, qword[rbp - 72]
        test eax, eax
        je clink_LBB0_131
        add rbx, qword[rbp - 216]
        mov rdx, qword[rbp - 56]
        add r13, rdx
        test edi, edi
        mov ecx, 0
        cmove r13, rcx
        test r12b, r12b
        mov dword[rbx + 60], edi
        cmovs r13, rcx
        mov eax, r14d
        add rax, rdx
        cmp byte[rbp - 120], 0
        cmovne rax, rcx
        mov qword[rbx], r13
        mov qword[rbx + 8], rax
        mov dword[rbx + 72], r15d
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 32]
        mov dword[rbx + 76], eax
        mov eax, dword[rbp - 168]
        mov dword[rbx + 80], eax
        mov rax, qword[rbp - 48]
        inc rax
        add r8, 40
        mov rcx, qword[rbp - 176]
        jmp clink_LBB0_99
clink_LBB0_128:
        cmp byte[verbose], 0
        lea rbx, [same_path.src]
        push 34
        pop r13
        mov r14, qword[rbp - 80]
        je clink_LBB0_130
        lea rdi, [clink_L_str_13]
        call print
        lea rax, [paths]
        mov rdi, qword[rax + 8*r14]
        call print
        lea rdi, [clink_L_str_12]
        call print
clink_LBB0_130:
        inc r14
        lea rax, [paths]
        lea r15, [same_path.dst]
        jmp clink_LBB0_54
clink_LBB0_131:
        lea rdi, [clink_L_str_11]
        call print
        lea rax, [paths]
        mov rcx, qword[rbp - 80]
        mov rdi, qword[rax + 8*rcx]
        call print
        lea rdi, [clink_L_str_12]
clink_LBB0_132:
        call print
        push 1
        pop r12
clink_LBB0_133:
        mov eax, r12d
        add rsp, 296
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB0_134:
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
        mov qword[rbp - 216], rcx
        movq xmm1, rcx
        punpcklqdq xmm1, xmm0
        mov qword[rbp - 168], rdx
        movq xmm0, rdx
        mov qword[rbp - 72], rsi
        movq xmm2, rsi
        punpcklqdq xmm2, xmm0
        mov rcx, qword[comdats]
        mov qword[rbp - 56], rcx
        test rcx, rcx
        setne sil
        mov qword[rbp - 128], rax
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
        jne clink_LBB0_259
        mov rax, qword[parts]
        mov qword[rbp - 64], rax
        xor ecx, ecx
        lea rsi, [nparts]
clink_LBB0_136:
        mov rax, qword[rbp - 152]
        cmp rcx, rax
        je clink_LBB0_161
        imul r14, rcx, 48
        inc rcx
        mov qword[rbp - 80], rcx
        cmp rcx, rax
        lea rdx, [mods]
        lea rax, [r14 + rdx + 76]
        mov rcx, rax
        cmove rcx, rsi
        mov ebx, dword[rcx]
        add r14, rdx
        sub ebx, dword[rax - 48]
        xor r13d, r13d
clink_LBB0_138:
        mov edx, dword[r14 + 24]
        sub edx, r13d
        jbe clink_LBB0_160
        mov ecx, dword[r14 + 40]
        mov esi, ecx
        imul esi, r13d
        add rsi, qword[r14]
        cmp rcx, 20
        jne clink_LBB0_141
        mov eax, dword[rsi + 12]
        jmp clink_LBB0_142
clink_LBB0_141:
        movzx edi, word[rsi + 12]
        lea eax, [rdi - 65536]
        cmp edi, 65534
        cmovb eax, edi
clink_LBB0_142:
        lea edi, [rcx - 1]
        movzx edi, byte[rdi + rsi]
        cmp edx, edi
        jbe clink_LBB0_259
        add r13d, edi
        inc r13d
        lea edx, [rax - 1]
        cmp edx, ebx
        jae clink_LBB0_138
        mov edx, dword[r14 + 28]
        imul r8, rdx, 88
        add r8, qword[rbp - 64]
        mov r9d, eax
        imul r9, r9, 88
        lea r15, [r8 + r9]
        test byte[r9 + r8 - 47], 16
        je clink_LBB0_138
        lea r8d, [rcx - 2]
        mov r8b, byte[rsi + r8]
        cmp r8b, 3
        jne clink_LBB0_156
        cmp dil, 1
        jne clink_LBB0_156
        movzx edi, byte[rsi + rcx + 14]
        test edi, edi
        je clink_LBB0_138
        cmp dil, 7
        ja clink_LBB0_259
        cmp dword[r15 - 44], 0
        jne clink_LBB0_259
        mov dword[r15 - 44], edi
        cmp edi, 5
        jne clink_LBB0_138
        movzx edi, word[rsi + rcx + 12]
        cmp rcx, 20
        jne clink_LBB0_153
        movzx ecx, word[rsi + rcx + 16]
        shl ecx, 16
        or ecx, edi
        mov edi, ecx
clink_LBB0_153:
        lea ecx, [rdi - 1]
        cmp ecx, ebx
        jae clink_LBB0_259
        cmp edi, eax
        je clink_LBB0_259
        lea eax, [rdx + rdi]
        dec eax
        mov dword[r15 - 40], eax
        jmp clink_LBB0_138
clink_LBB0_156:
        cmp r8b, 2
        jne clink_LBB0_138
        cmp qword[r15 - 64], 0
        jne clink_LBB0_138
        lea rdx, [r15 - 52]
        mov rdi, r14
        mov r12, rdx
        call input_name
        mov qword[r15 - 64], rax
        test rax, rax
        je clink_LBB0_259
        cmp dword[r12], 0
        jne clink_LBB0_138
        jmp clink_LBB0_259
clink_LBB0_160:
        lea rsi, [nparts]
        mov rcx, qword[rbp - 80]
        jmp clink_LBB0_136
clink_LBB0_161:
        mov eax, dword[part_mask]
        mov dword[rbp - 136], eax
        xor edx, edx
        mov ebx, dword[rbp - 136]
clink_LBB0_162:
        mov eax, dword[nparts]
        cmp rdx, rax
        jae clink_LBB0_195
        imul rcx, rdx, 88
        mov rax, qword[rbp - 64]
        test byte[rax + rcx + 41], 16
        je clink_LBB0_192
        add rcx, qword[rbp - 64]
        mov eax, dword[rcx + 44]
        cmp eax, 5
        je clink_LBB0_192
        mov qword[rbp - 48], rcx
        mov qword[rbp - 104], rdx
        mov dword[rbp - 112], eax
        test eax, eax
        je clink_LBB0_259
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 24]
        mov qword[rbp - 88], rax
        test rax, rax
        je clink_LBB0_259
        mov rax, qword[rbp - 48]
        mov r14d, dword[rax + 36]
        mov rdi, qword[rbp - 88]
        mov esi, r14d
        call name_hash
        mov r13d, eax
clink_LBB0_168:
        mov r15d, r13d
        and r15d, ebx
        mov rax, qword[rbp - 56]
        mov eax, dword[rax + 4*r15]
        test eax, eax
        je clink_LBB0_172
        mov qword[rbp - 80], rax
        dec eax
        imul r12, rax, 88
        mov rax, qword[rbp - 64]
        cmp dword[rax + r12 + 36], r14d
        jne clink_LBB0_171
        add r12, qword[rbp - 64]
        mov rsi, qword[r12 + 24]
        mov rdi, qword[rbp - 88]
        mov edx, r14d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_174
clink_LBB0_171:
        inc r13d
        jmp clink_LBB0_168
clink_LBB0_172:
        mov rdx, qword[rbp - 104]
        lea eax, [rdx + 1]
clink_LBB0_173:
        mov rcx, qword[rbp - 56]
        mov dword[rcx + 4*r15], eax
        jmp clink_LBB0_192
clink_LBB0_174:
        cmp dword[rbp - 112], 1
        je clink_LBB0_259
        mov eax, dword[rbp - 112]
        cmp dword[r12 + 44], eax
        jne clink_LBB0_259
        mov eax, dword[rbp - 112]
        cmp eax, 7
        je clink_LBB0_193
        cmp eax, 4
        je clink_LBB0_181
        cmp eax, 6
        je clink_LBB0_190
        cmp dword[rbp - 112], 3
        jne clink_LBB0_191
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 60]
        cmp eax, dword[r12 + 60]
        jne clink_LBB0_259
        jmp clink_LBB0_191
clink_LBB0_181:
        mov rax, qword[rbp - 48]
        mov edx, dword[rax + 60]
        cmp edx, dword[r12 + 60]
        jne clink_LBB0_259
        mov rax, qword[rbp - 48]
        mov r15d, dword[rax + 72]
        cmp r15d, dword[r12 + 72]
        jne clink_LBB0_259
        mov rax, qword[rbp - 48]
        mov rdi, qword[rax]
        test rdi, rdi
        setne al
        mov rsi, qword[r12]
        test rsi, rsi
        sete cl
        cmp al, cl
        je clink_LBB0_259
        test rdi, rdi
        je clink_LBB0_186
        call equal_bytes
        test eax, eax
        je clink_LBB0_259
clink_LBB0_186:
        imul rax, r15, 10
        add rax, 10
        xor ecx, ecx
clink_LBB0_187:
        lea rdx, [rcx + 10]
        cmp rax, rdx
        je clink_LBB0_191
        mov rsi, qword[rbp - 48]
        mov rsi, qword[rsi + 8]
        and ecx, -2
        mov rdi, qword[r12 + 8]
        mov r8d, dword[rsi + rcx]
        cmp r8d, dword[rdi + rcx]
        jne clink_LBB0_259
        movzx esi, word[rsi + rcx + 8]
        cmp si, word[rdi + rcx + 8]
        mov rcx, rdx
        jne clink_LBB0_259
        jmp clink_LBB0_187
clink_LBB0_190:
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 60]
        cmp eax, dword[r12 + 60]
        ja clink_LBB0_194
clink_LBB0_191:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 80]
        mov dword[rax + 52], ecx
        mov rdx, qword[rbp - 104]
clink_LBB0_192:
        inc rdx
        jmp clink_LBB0_162
clink_LBB0_193:
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 56]
        cmp eax, dword[r12 + 56]
        jbe clink_LBB0_191
clink_LBB0_194:
        mov rdx, qword[rbp - 104]
        lea eax, [rdx + 1]
        mov dword[r12 + 52], eax
        jmp clink_LBB0_173
clink_LBB0_195:
        xor ecx, ecx
        mov r8, qword[rbp - 64]
clink_LBB0_196:
        cmp rcx, rax
        je clink_LBB0_205
        imul rdx, rcx, 88
        add rdx, qword[rbp - 64]
        mov rsi, rdx
clink_LBB0_198:
        mov edi, dword[rsi + 84]
        cmp dword[rsi + 44], 5
        jne clink_LBB0_201
        test edi, edi
        jne clink_LBB0_201
        mov dword[rsi + 84], 1
        mov esi, dword[rsi + 48]
        imul rdi, rsi, 88
        lea rsi, [r8 + rdi]
        test byte[r8 + rdi + 41], 16
        jne clink_LBB0_198
        jmp clink_LBB0_259
clink_LBB0_201:
        cmp edi, 1
        je clink_LBB0_259
        jmp clink_LBB0_203
clink_LBB0_202:
        mov edi, dword[rsi + 52]
        mov dword[rdx + 52], edi
        mov dword[rdx + 84], 2
        mov edx, dword[rdx + 48]
        imul rdx, rdx, 88
        add rdx, qword[rbp - 64]
clink_LBB0_203:
        cmp dword[rdx + 84], 1
        je clink_LBB0_202
        inc rcx
        jmp clink_LBB0_196
clink_LBB0_205:
        mov ecx, dword[nsecs]
        mov qword[rbp - 56], rcx
        mov qword[rbp - 80], 0
        mov r12, qword[rbp - 128]
clink_LBB0_206:
        mov ecx, eax
        mov edx, dword[rbp - 56]
        mov qword[rbp - 104], rdx
        cmp qword[rbp - 80], rcx
        jae clink_LBB0_226
        imul rsi, qword[rbp - 80], 88
        mov rcx, qword[rbp - 64]
        cmp dword[rcx + rsi + 52], 0
        je clink_LBB0_209
        mov rcx, qword[rbp - 56]
        jmp clink_LBB0_223
clink_LBB0_209:
        mov rdx, rsi
        add rdx, qword[rbp - 64]
        mov qword[rbp - 48], rdx
        mov edx, dword[rdx + 40]
        mov ecx, edx
        shr ecx, 20
        and ecx, 15
        push 5
        pop rax
        cmove ecx, eax
        mov qword[rbp - 176], rcx
        dec ecx
        push 1
        pop rax
        shl eax, cl
        mov qword[rbp - 120], rax
        mov dword[rbp - 112], edx
        bt edx, 12
        jb clink_LBB0_215
        mov rax, qword[rbp - 48]
        mov rdi, qword[rax + 16]
        mov r15d, dword[rax + 32]
        mov qword[rbp - 88], rdi
        mov esi, r15d
        call name_hash
        mov r13d, eax
clink_LBB0_211:
        mov eax, r13d
        and eax, dword[rbp - 136]
        mov ebx, dword[r12 + 4*rax]
        test ebx, ebx
        je clink_LBB0_216
        dec ebx
        imul r14, rbx, 40
        mov rax, qword[rbp - 72]
        cmp dword[rax + r14 + 32], r15d
        jne clink_LBB0_214
        add r14, qword[rbp - 72]
        mov rdi, qword[r14 + 24]
        mov rsi, qword[rbp - 88]
        mov edx, r15d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_224
clink_LBB0_214:
        inc r13d
        jmp clink_LBB0_211
clink_LBB0_215:
        imul r14, qword[rbp - 104], 40
        add r14, qword[rbp - 72]
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 16]
        mov qword[rbp - 88], rax
        jmp clink_LBB0_217
clink_LBB0_216:
        mov rcx, qword[rbp - 56]
        inc ecx
        mov dword[r12 + 4*rax], ecx
        imul r14, qword[rbp - 104], 40
        add r14, qword[rbp - 72]
clink_LBB0_217:
        mov rax, qword[rbp - 56]
        lea ecx, [rax + 1]
        mov dword[nsecs], ecx
        mov rax, qword[rbp - 88]
        mov qword[r14 + 24], rax
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 32]
        mov dword[r14 + 32], eax
        mov esi, dword[rbp - 112]
        mov dword[r14 + 4], esi
clink_LBB0_218:
        mov eax, esi
        xor eax, dword[rbp - 112]
        test al, -32
        jne clink_LBB0_259
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 72]
        mov edx, dword[r14 + 16]
        mov edi, 6710886
        sub edi, edx
        cmp eax, edi
        ja clink_LBB0_259
        mov edi, esi
        shr edi, 20
        and edi, 15
        push 5
        pop r8
        cmove edi, r8d
        mov r8d, dword[rbp - 112]
        or r8d, esi
        and r8d, -15728641
        mov rsi, qword[rbp - 176]
        cmp esi, edi
        cmova edi, esi
        shl edi, 20
        or edi, r8d
        mov dword[r14 + 4], edi
        mov rsi, qword[rbp - 56]
        mov rdi, qword[rbp - 48]
        mov dword[rdi + 64], esi
        mov esi, dword[r14]
        mov r9, qword[rbp - 120]
        add esi, r9d
        dec esi
        neg r9d
        and r9d, esi
        mov dword[rdi + 68], r9d
        js clink_LBB0_259
        mov r8, r9
        mov rsi, qword[rbp - 48]
        mov esi, dword[rsi + 60]
        mov edi, r8d
        xor edi, 2147483647
        cmp esi, edi
        ja clink_LBB0_259
        add esi, r8d
        mov dword[r14], esi
        add edx, eax
        mov dword[r14 + 16], edx
        mov eax, dword[nparts]
clink_LBB0_223:
        inc qword[rbp - 80]
        mov qword[rbp - 56], rcx
        jmp clink_LBB0_206
clink_LBB0_224:
        cmp ebx, dword[rbp - 56]
        je clink_LBB0_217
        mov esi, dword[r14 + 4]
        mov rax, qword[rbp - 56]
        mov ecx, eax
        mov qword[rbp - 56], rbx
        jmp clink_LBB0_218
clink_LBB0_226:
        cmp dword[rbp - 56], 65280
        jb clink_LBB0_228
        mov byte[out_stride], 1
        jmp clink_LBB0_229
clink_LBB0_228:
        cmp byte[out_stride], 1
        jne clink_LBB0_230
clink_LBB0_229:
        push 8
        pop rbx
        mov r13, qword[rbp - 56]
        imul r14d, r13d, 40
        add r14d, 56
        mov dword[out_used], r14d
        mov r15, qword[result]
        mov dword[r15 + 2], 196607
        mov word[r15 + 6], -31132
        lea rdi, [r15 + 12]
        lea rsi, [big_uuid]
        push 16
        pop rdx
        call copy_bytes
        mov r12, r15
        mov dword[r15 + 44], r13d
        push 56
        pop r8
        mov al, 1
        mov dword[rbp - 56], eax
        jmp clink_LBB0_231
clink_LBB0_230:
        mov rcx, qword[rbp - 56]
        imul r14d, ecx, 40
        add r14d, 20
        mov dword[out_used], r14d
        mov rax, qword[result]
        mov word[rax], -31132
        mov byte[rax + 2], cl
        mov r12, rax
        mov byte[rax + 3], ch
        push 4
        pop rbx
        push 20
        pop r8
        mov dword[rbp - 56], 0
clink_LBB0_231:
        mov edx, dword[nparts]
        mov rax, qword[rbp - 64]
        add rax, 56
        xor ecx, ecx
clink_LBB0_232:
        mov esi, edx
        cmp rcx, rsi
        jae clink_LBB0_237
        cmp dword[rax - 4], 0
        jne clink_LBB0_236
        mov esi, dword[rax]
        cmp esi, dword[r12 + rbx]
        jbe clink_LBB0_236
        mov dword[r12 + rbx], esi
        mov edx, dword[nparts]
clink_LBB0_236:
        inc rcx
        add rax, 88
        jmp clink_LBB0_232
clink_LBB0_237:
        lea rbx, [r12 + r8]
        imul rdx, qword[rbp - 104], 40
        xor ecx, ecx
        mov r11d, 65535
clink_LBB0_238:
        cmp rdx, rcx
        je clink_LBB0_253
        mov rax, qword[rbp - 72]
        mov edi, dword[rax + rcx]
        test edi, edi
        je clink_LBB0_243
        mov rax, qword[rbp - 72]
        test byte[rax + rcx + 4], -128
        jne clink_LBB0_243
        mov eax, 67108864
        sub eax, r14d
        cmp edi, eax
        ja clink_LBB0_258
        lea r9d, [rdi + r14]
        mov dword[out_used], r9d
        mov rax, qword[rbp - 72]
        mov dword[rax + rcx + 8], r14d
        test r14d, r14d
        je clink_LBB0_259
        jmp clink_LBB0_244
clink_LBB0_243:
        mov r9d, r14d
clink_LBB0_244:
        mov rax, qword[rbp - 72]
        mov eax, dword[rax + rcx + 16]
        test eax, eax
        je clink_LBB0_249
        cmp eax, 65536
        mov r10d, eax
        sbb r10d, -1
        imul r14d, r10d, 10
        mov r10d, 67108864
        sub r10d, r9d
        cmp r14d, r10d
        ja clink_LBB0_257
        add r14d, r9d
        mov dword[out_used], r14d
        mov r10, qword[rbp - 72]
        mov dword[r10 + rcx + 12], r9d
        test r9d, r9d
        je clink_LBB0_259
        cmp eax, 65536
        jb clink_LBB0_250
        mov r10, qword[rbp - 72]
        or byte[r10 + rcx + 7], 1
        mov edi, r9d
        inc eax
        mov rsi, r12
        mov byte[r12 + rdi], al
        mov byte[rsi + rdi + 1], ah
        mov r9d, eax
        shr r9d, 16
        mov byte[r12 + rdi + 2], r9b
        shr eax, 24
        mov byte[r12 + rdi + 3], al
        mov edi, dword[r10 + rcx]
        jmp clink_LBB0_250
clink_LBB0_249:
        mov r14d, r9d
clink_LBB0_250:
        mov eax, ecx
        and eax, -8
        mov dword[rbx + rax + 16], edi
        mov r9, qword[rbp - 72]
        mov edi, dword[r9 + rcx + 8]
        mov dword[rbx + rax + 20], edi
        mov edi, dword[r9 + rcx + 12]
        mov dword[rbx + rax + 24], edi
        mov edi, dword[r9 + rcx + 16]
        cmp edi, r11d
        cmovae edi, r11d
        mov word[rbx + rax + 32], di
        mov edi, dword[r9 + rcx + 4]
        bt edi, 24
        jae clink_LBB0_252
        mov r9, qword[rbp - 72]
        add dword[r9 + rcx + 12], 10
clink_LBB0_252:
        mov dword[rbx + rax + 36], edi
        add rcx, 40
        jmp clink_LBB0_238
clink_LBB0_253:
        lea rax, [r12 + 8]
        lea rcx, [r12 + 48]
        mov edx, dword[rbp - 56]
        test dl, dl
        cmovne rax, rcx
        mov dword[rax], r14d
        mov eax, r14d
        mov qword[rbp - 336], rax
        add rax, r12
        mov qword[rbp - 88], rax
        mov qword[symtab], rax
        movzx eax, dl
        mov qword[rbp - 176], rax
        lea ecx, [2*rax + 18]
        mov eax, dword[nmap]
        mov dword[rbp - 80], ecx
        imul eax, ecx
        mov ecx, 67108864
        sub ecx, r14d
        cmp eax, ecx
        ja clink_LBB0_259
        add eax, r14d
        mov dword[out_used], eax
        test r14d, r14d
        je clink_LBB0_259
        lea ecx, [rax - 67108861]
        cmp ecx, 3
        ja clink_LBB0_260
        and dword[str_start], 0
        jmp clink_LBB0_259
clink_LBB0_257:
        mov rax, qword[rbp - 72]
        and dword[rax + rcx + 12], 0
        jmp clink_LBB0_259
clink_LBB0_258:
        mov rax, qword[rbp - 72]
        and dword[rax + rcx + 8], 0
clink_LBB0_259:
        lea rdi, [clink_L_str_14]
        jmp clink_LBB0_132
clink_LBB0_260:
        lea ecx, [rax + 4]
        mov dword[out_used], ecx
        mov dword[str_start], eax
        test eax, eax
        je clink_LBB0_259
        lea rax, [r8 + r12]
        inc rax
        mov qword[rbp - 128], rax
        xor r13d, r13d
        xor r15d, r15d
clink_LBB0_262:
        cmp r15, qword[rbp - 104]
        je clink_LBB0_273
        imul rax, r15, 40
        mov r14d, eax
        add r14, rbx
        mov rcx, qword[rbp - 72]
        mov edx, dword[rcx + rax + 32]
        mov rsi, qword[rcx + rax + 24]
        cmp edx, 8
        ja clink_LBB0_266
        mov rdi, r14
        call copy_bytes
clink_LBB0_265:
        inc r15
        add r13d, 5
        jmp clink_LBB0_262
clink_LBB0_266:
        mov rdi, rsi
        mov esi, edx
        call add_string
        lea ecx, [rax - 1]
        cmp ecx, 9999998
        ja clink_LBB0_259
        lea ecx, [8*r13]
        add rcx, qword[rbp - 128]
        xor edi, edi
clink_LBB0_268:
        mov esi, edi
        test eax, eax
        je clink_LBB0_270
        xor edx, edx
        push 10
        pop r8
        div r8d
        or dl, 48
        inc edi
        mov byte[rbp + rsi - 288], dl
        jmp clink_LBB0_268
clink_LBB0_270:
        mov byte[r14], 47
        mov rax, rsi
clink_LBB0_271:
        sub rax, 1
        jb clink_LBB0_265
        mov dl, byte[rbp + rsi - 289]
        mov byte[rcx], dl
        inc rcx
        mov rsi, rax
        jmp clink_LBB0_271
clink_LBB0_273:
        mov eax, dword[symbol_mask]
        mov dword[rbp - 128], eax
        mov rcx, qword[rbp - 176]
        add ecx, ecx
        lea rax, [rcx + 18]
        mov qword[rbp - 312], rax
        lea rax, [rcx + 16]
        mov qword[rbp - 248], rax
        or rcx, 17
        mov qword[rbp - 176], rcx
        mov eax, dword[nsym]
        mov qword[rbp - 200], rax
        mov dword[rbp - 188], 0
clink_LBB0_274:
        cmp dword[rbp - 188], 4
        je clink_LBB0_361
        mov qword[rbp - 224], 0
clink_LBB0_276:
        mov rax, qword[rbp - 224]
        cmp rax, qword[rbp - 152]
        je clink_LBB0_360
        mov rcx, qword[rbp - 224]
        imul rdi, rcx, 48
        inc rcx
        mov qword[rbp - 224], rcx
        cmp rcx, qword[rbp - 152]
        lea rdx, [mods]
        lea rax, [rdi + rdx + 76]
        mov rcx, rax
        lea rsi, [nparts]
        cmove rcx, rsi
        mov ecx, dword[rcx]
        add rdi, rdx
        mov qword[rbp - 136], rdi
        sub ecx, dword[rax - 48]
        mov dword[rbp - 140], ecx
        mov ecx, dword[rax - 36]
        lea eax, [rcx - 1]
        mov qword[rbp - 328], rax
        mov qword[rbp - 232], rcx
        lea eax, [rcx - 2]
        mov qword[rbp - 320], rax
        mov qword[rbp - 112], 0
clink_LBB0_278:
        mov rax, qword[rbp - 136]
        mov eax, dword[rax + 24]
        mov ecx, eax
        sub ecx, dword[rbp - 112]
        jbe clink_LBB0_276
        mov rsi, qword[rbp - 112]
        mov rdi, qword[rbp - 232]
        imul esi, edi
        mov rdx, qword[rbp - 136]
        add rsi, qword[rdx]
        cmp rdi, 20
        jne clink_LBB0_281
        mov edx, dword[rsi + 12]
        mov qword[rbp - 48], rdx
        jmp clink_LBB0_282
clink_LBB0_281:
        movzx edx, word[rsi + 12]
        lea edi, [rdx - 65536]
        cmp edx, 65534
        cmovb edi, edx
        mov qword[rbp - 48], rdi
clink_LBB0_282:
        mov rdx, qword[rbp - 328]
        movzx edi, byte[rdx + rsi]
        mov qword[rbp - 104], rdi
        cmp ecx, edi
        jbe clink_LBB0_259
        mov rdx, qword[rbp - 48]
        cmp edx, dword[rbp - 140]
        seta cl
        cmp edx, -2
        setb dl
        test cl, dl
        jne clink_LBB0_259
        mov rcx, qword[rbp - 232]
        add rcx, rsi
        mov qword[rbp - 208], rcx
        mov rcx, qword[rbp - 320]
        mov dl, byte[rcx + rsi]
        mov ecx, dword[rsi + 8]
        mov dword[rbp - 92], ecx
        mov byte[rbp - 120], dl
        cmp dl, 105
        jne clink_LBB0_290
        cmp dword[rbp - 104], 1
        jne clink_LBB0_259
        cmp dword[rbp - 48], 0
        jne clink_LBB0_259
        cmp dword[rbp - 92], 0
        jne clink_LBB0_259
        mov rcx, qword[rbp - 208]
        cmp dword[rcx], eax
        jae clink_LBB0_259
        mov rax, qword[rbp - 208]
        mov ecx, dword[rax + 4]
        add ecx, -5
        mov qword[rbp - 48], 0
        mov dword[rbp - 192], 0
        mov dword[rbp - 92], 0
        push 2
        pop rax
        cmp ecx, -4
        jb clink_LBB0_259
        jmp clink_LBB0_308
clink_LBB0_290:
        cmp dword[rbp - 104], 0
        je clink_LBB0_298
        cmp byte[rbp - 120], 103
        je clink_LBB0_298
        cmp dword[rbp - 104], 1
        jne clink_LBB0_259
        mov rax, qword[rbp - 48]
        dec eax
        cmp eax, dword[rbp - 140]
        jae clink_LBB0_259
        cmp byte[rbp - 120], 3
        je clink_LBB0_299
        cmp byte[rbp - 120], 2
        jne clink_LBB0_259
        mov rcx, qword[rbp - 208]
        movzx ecx, word[rcx - 4]
        and ecx, 48
        cmp cx, 32
        jne clink_LBB0_259
        mov rcx, qword[rbp - 208]
        cmp dword[rcx + 8], 0
        jne clink_LBB0_259
        jmp clink_LBB0_299
clink_LBB0_298:
        mov rax, qword[rbp - 48]
        dec eax
clink_LBB0_299:
        cmp eax, dword[rbp - 140]
        setb cl
        mov dword[rbp - 192], ecx
        jae clink_LBB0_304
        mov rcx, qword[rbp - 136]
        add eax, dword[rcx + 28]
        imul rax, rax, 88
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx + rax + 52]
        test ecx, ecx
        je clink_LBB0_302
        cmp byte[rbp - 120], 2
        jne clink_LBB0_359
clink_LBB0_302:
        xor eax, eax
        test ecx, ecx
        je clink_LBB0_307
        mov qword[rbp - 48], 0
        mov dword[rbp - 92], 0
clink_LBB0_304:
        xor eax, eax
        cmp byte[rbp - 120], 2
        jne clink_LBB0_308
        cmp dword[rbp - 48], 0
        jne clink_LBB0_308
        xor eax, eax
        cmp dword[rbp - 92], 0
        sete al
        lea eax, [2*rax + 1]
        mov qword[rbp - 48], 0
        jmp clink_LBB0_308
clink_LBB0_307:
        mov dword[rbp - 192], 0
clink_LBB0_308:
        cmp dword[rbp - 188], eax
        jne clink_LBB0_359
        mov rdi, qword[rbp - 136]
        lea rdx, [rbp - 288]
        call input_name
        test rax, rax
        je clink_LBB0_259
        mov r15d, dword[rbp - 288]
        test r15d, r15d
        je clink_LBB0_259
        mov r14, rax
        cmp r15d, 8
        jne clink_LBB0_314
        mov rdi, r14
        lea rsi, [clink_L_str_24]
        push 8
        pop rbx
        mov edx, ebx
        call equal_bytes
        mov r15d, ebx
        test eax, eax
        je clink_LBB0_314
        inc r14
        mov dword[rbp - 288], 7
        push 7
        pop rax
        mov r15d, eax
clink_LBB0_314:
        mov cl, byte[rbp - 120]
        cmp cl, 3
        sete al
        cmp cl, 6
        sete cl
        or cl, al
        cmp cl, 1
        jne clink_LBB0_321
        cmp byte[rbp - 104], 0
        jne clink_LBB0_321
        cmp dword[rbp - 48], 0
        je clink_LBB0_321
        mov rax, qword[rbp - 48]
        cmp eax, dword[rbp - 140]
        ja clink_LBB0_321
        mov ebx, r15d
        xor eax, eax
clink_LBB0_319:
        cmp rbx, rax
        je clink_LBB0_322
        cmp byte[r14 + rax], 64
        lea rax, [rax + 1]
        jne clink_LBB0_319
clink_LBB0_321:
        mov r13d, r15d
        jmp clink_LBB0_324
clink_LBB0_322:
        mov rax, qword[rbp - 136]
        mov rdi, qword[rax + 16]
        mov qword[rbp - 304], rdi
        call length
        mov qword[rbp - 296], rax
        lea r13d, [rax + r15]
        inc r13d
        cmp r13d, 4095
        ja clink_LBB0_259
        lea eax, [r15 + 1]
        mov dword[rbp - 236], eax
        lea rdi, [add_symbols.local]
        mov rsi, r14
        mov edx, r15d
        call copy_bytes
        lea r14, [add_symbols.local]
        mov byte[rbx + r14], 64
        mov edi, dword[rbp - 236]
        add rdi, r14
        mov rsi, qword[rbp - 304]
        mov rdx, qword[rbp - 296]
        call copy_bytes
        mov dword[rbp - 288], r13d
clink_LBB0_324:
        movzx eax, byte[rbp - 120]
        cmp eax, 105
        je clink_LBB0_326
        mov rbx, qword[rbp - 200]
        cmp eax, 2
        jne clink_LBB0_332
clink_LBB0_326:
        mov rdi, r14
        mov esi, r13d
        call name_hash
        mov r15d, eax
clink_LBB0_327:
        mov eax, r15d
        and eax, dword[rbp - 128]
        mov rcx, qword[rbp - 168]
        mov ebx, dword[rcx + 4*rax]
        test ebx, ebx
        je clink_LBB0_331
        dec ebx
        mov edi, ebx
        imul edi, dword[rbp - 80]
        add rdi, qword[rbp - 88]
        lea rsi, [rbp - 156]
        call sym_name
        cmp dword[rbp - 156], r13d
        jne clink_LBB0_330
        mov rdi, r14
        mov rsi, rax
        mov edx, r13d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_332
clink_LBB0_330:
        inc r15d
        jmp clink_LBB0_327
clink_LBB0_331:
        mov rbx, qword[rbp - 200]
        lea ecx, [rbx + 1]
        mov rdx, qword[rbp - 168]
        mov dword[rdx + 4*rax], ecx
clink_LBB0_332:
        lea eax, [rbx + 1]
        mov rcx, qword[rbp - 136]
        mov ecx, dword[rcx + 32]
        add ecx, dword[rbp - 112]
        mov rdx, qword[rbp - 216]
        mov dword[rdx + 4*rcx], eax
        mov r15d, ebx
        imul r15d, dword[rbp - 80]
        add r15, qword[rbp - 88]
        cmp ebx, dword[rbp - 200]
        jne clink_LBB0_337
        cmp byte[rbp - 192], 0
        mov rbx, qword[rbp - 104]
        mov eax, 0
        cmovne ebx, eax
        mov rax, qword[rbp - 200]
        add eax, ebx
        inc eax
        mov qword[rbp - 200], rax
        mov dword[nsym], eax
        cmp r13d, 8
        ja clink_LBB0_341
        mov eax, r13d
        xor ecx, ecx
clink_LBB0_335:
        cmp rax, rcx
        je clink_LBB0_343
        mov dl, byte[r14 + rcx]
        mov byte[r15 + rcx], dl
        inc rcx
        jmp clink_LBB0_335
clink_LBB0_337:
        cmp byte[rbp - 120], 105
        je clink_LBB0_359
        cmp dword[rbp - 48], 0
        jne clink_LBB0_392
        cmp byte[rbp - 56], 0
        je clink_LBB0_353
        mov eax, dword[r15 + 12]
        jmp clink_LBB0_354
clink_LBB0_341:
        mov rdi, r14
        mov esi, r13d
        call add_string
        test eax, eax
        je clink_LBB0_259
        mov dword[r15 + 4], eax
clink_LBB0_343:
        mov eax, dword[rbp - 92]
        mov dword[r15 + 8], eax
        mov rdi, r15
        mov rsi, qword[rbp - 48]
        call set_section
        mov rcx, qword[rbp - 312]
        lea r13, [r15 + rcx]
        mov rax, qword[rbp - 208]
        movzx eax, word[rax - 4]
        mov word[r15 + rcx - 4], ax
        mov rax, qword[rbp - 248]
        mov cl, byte[rbp - 120]
        mov byte[r15 + rax], cl
        mov rax, qword[rbp - 176]
        mov byte[r15 + rax], bl
        test ebx, ebx
        je clink_LBB0_345
        mov edx, ebx
        imul edx, dword[rbp - 232]
        mov rdi, r13
        mov rsi, qword[rbp - 208]
        call copy_bytes
clink_LBB0_345:
        mov rcx, qword[rbp - 48]
        cmp ecx, dword[rbp - 140]
        seta al
        test ecx, ecx
        sete cl
        or cl, al
        jne clink_LBB0_359
        mov rax, qword[rbp - 136]
        mov eax, dword[rax + 28]
        imul r14, rax, 88
        add r14, qword[rbp - 64]
        mov eax, dword[rbp - 48]
        imul rax, rax, 88
        mov ecx, dword[rbp - 92]
        cmp ecx, dword[rax + r14 - 28]
        ja clink_LBB0_259
        add r14, rax
        mov esi, dword[r14 - 24]
        inc esi
        mov rdi, r15
        call set_section
        mov eax, dword[rbp - 92]
        add eax, dword[r14 - 20]
        mov dword[r15 + 8], eax
        cmp byte[rbp - 120], 3
        jne clink_LBB0_359
        test ebx, ebx
        je clink_LBB0_359
        mov eax, dword[r14 - 24]
        imul rax, rax, 40
        mov rdx, qword[rbp - 72]
        mov ecx, dword[rdx + rax]
        mov dword[r13], ecx
        mov eax, dword[rdx + rax + 16]
        mov ecx, 65535
        cmp eax, ecx
        cmovae eax, ecx
        mov word[r13 + 4], ax
        mov eax, dword[r14 - 44]
        test eax, eax
        jne clink_LBB0_351
        and dword[r13 + 8], 0
        mov eax, dword[r14 - 44]
clink_LBB0_351:
        cmp eax, 5
        jne clink_LBB0_357
        mov eax, dword[r14 - 40]
        imul rax, rax, 88
        mov rcx, qword[rbp - 64]
        lea r14, [rcx + rax]
        add r14, 64
        jmp clink_LBB0_358
clink_LBB0_353:
        movzx eax, word[r15 + 12]
        cmp eax, 65533
        ja clink_LBB0_359
clink_LBB0_354:
        test eax, eax
        jne clink_LBB0_359
        mov eax, dword[rbp - 92]
        cmp eax, dword[r15 + 8]
        jbe clink_LBB0_359
        mov eax, dword[rbp - 92]
        mov dword[r15 + 8], eax
        jmp clink_LBB0_359
clink_LBB0_357:
        add r14, -24
clink_LBB0_358:
        mov eax, dword[r14]
        inc eax
        mov rdx, r13
        mov byte[r13 + 12], al
        mov byte[rdx + 13], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[r13 + 16], cl
        shr eax, 24
        mov byte[r13 + 17], al
clink_LBB0_359:
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 104]
        add eax, ecx
        inc eax
        mov qword[rbp - 112], rax
        jmp clink_LBB0_278
clink_LBB0_360:
        inc dword[rbp - 188]
        jmp clink_LBB0_274
clink_LBB0_361:
        mov rcx, qword[mapping]
        mov eax, dword[rbp - 80]
        mov rdx, qword[weak_state]
        mov qword[rbp - 64], rdx
        mov rdx, qword[parts]
        mov qword[rbp - 128], rdx
        add r12, rax
        mov rdx, qword[rbp - 336]
        add r12, rdx
        add r12, 3
        mov qword[rbp - 72], 0
clink_LBB0_362:
        mov rdx, qword[rbp - 72]
        cmp rdx, qword[rbp - 152]
        je clink_LBB0_393
        imul r8, qword[rbp - 72], 48
        lea rdx, [mods]
        add r8, rdx
        xor r9d, r9d
clink_LBB0_364:
        cmp r9d, dword[r8 + 24]
        jae clink_LBB0_391
        mov r13d, dword[r8 + 32]
        mov r10d, dword[r8 + 40]
        mov r15d, r10d
        mov r14d, r10d
        imul r14d, r9d
        add r14, qword[r8]
        lea edx, [r9 + r13]
        mov edx, dword[rcx + 4*rdx]
        lea esi, [r15 - 1]
        movzx esi, byte[rsi + r14]
        add r9d, esi
        inc r9d
        test edx, edx
        je clink_LBB0_364
        test sil, sil
        je clink_LBB0_364
        lea esi, [r15 - 2]
        movzx edi, byte[rsi + r14]
        cmp edi, 105
        je clink_LBB0_369
        cmp edi, 2
        jne clink_LBB0_364
clink_LBB0_369:
        add r10, r14
        lea ebx, [rdx - 1]
        mov r11d, ebx
        imul r11d, dword[rbp - 80]
        mov rsi, qword[rbp - 88]
        add rsi, r11
        cmp edi, 2
        jne clink_LBB0_374
        cmp byte[rsi + rax - 2], 2
        jne clink_LBB0_364
        cmp byte[rsi + rax - 1], 0
        je clink_LBB0_364
        cmp r15d, 20
        jne clink_LBB0_382
        mov edx, dword[r14 + 12]
        jmp clink_LBB0_383
clink_LBB0_374:
        add r13d, dword[r10]
        mov r11d, dword[rcx + 4*r13]
        test r11d, r11d
        je clink_LBB0_259
        cmp r11d, edx
        je clink_LBB0_259
        mov rdx, qword[rbp - 248]
        cmp byte[rsi + rdx], 105
        jne clink_LBB0_364
        mov edx, ebx
        mov rdi, qword[rbp - 64]
        cmp byte[rdi + rdx], 0
        je clink_LBB0_380
        mov edi, dword[rsi + rax]
        dec r11d
        cmp edi, r11d
        jne clink_LBB0_259
        mov r11d, dword[rsi + rax + 4]
        cmp r11d, dword[r10 + 4]
        jne clink_LBB0_259
        jmp clink_LBB0_381
clink_LBB0_380:
        dec r11d
        mov edi, r11d
clink_LBB0_381:
        mov dword[rsi + rax], edi
        mov rsi, qword[rbp - 64]
        mov byte[rsi + rdx], 1
        jmp clink_LBB0_364
clink_LBB0_382:
        movzx esi, word[r14 + 12]
        lea edx, [rsi - 65536]
        cmp esi, 65534
        cmovb edx, esi
clink_LBB0_383:
        mov esi, dword[r8 + 28]
        add edx, esi
        dec edx
        imul rdx, rdx, 88
        mov rsi, qword[rbp - 128]
        cmp dword[rsi + rdx + 52], 0
        jne clink_LBB0_364
        add r11, r12
        xor edx, edx
clink_LBB0_385:
        cmp rdx, 12
        ja clink_LBB0_364
        mov esi, dword[r10 + rdx]
        test esi, esi
        je clink_LBB0_390
        cmp esi, dword[r8 + 24]
        jae clink_LBB0_259
        add esi, dword[r8 + 32]
        mov esi, dword[rcx + 4*rsi]
        test esi, esi
        je clink_LBB0_259
        dec esi
        mov dword[r11 + rdx - 3], esi
clink_LBB0_390:
        add rdx, 12
        jmp clink_LBB0_385
clink_LBB0_391:
        inc qword[rbp - 72]
        jmp clink_LBB0_362
clink_LBB0_392:
        lea rdi, [clink_L_str_25]
        call print
        mov rdi, r14
        mov esi, r13d
        call print_name
        lea rdi, [clink_L_str_12]
        call print
        jmp clink_LBB0_259
clink_LBB0_393:
        xor ecx, ecx
clink_LBB0_394:
        mov edx, ecx
        cmp ecx, dword[rbp - 200]
        jae clink_LBB0_409
clink_LBB0_395:
        mov edx, edx
        mov rsi, qword[rbp - 64]
        movzx edi, byte[rsi + rdx]
        cmp edi, 1
        jne clink_LBB0_397
        mov rsi, qword[rbp - 64]
        mov byte[rsi + rdx], 2
        inc edx
        imul edx, dword[rbp - 80]
        mov rsi, qword[rbp - 88]
        mov edx, dword[rsi + rdx]
        jmp clink_LBB0_395
clink_LBB0_397:
        cmp edi, 2
        je clink_LBB0_259
        mov sil, 4
        cmp dil, 4
        je clink_LBB0_405
        mov edi, edx
        imul edi, dword[rbp - 80]
        add rdi, qword[rbp - 88]
        mov sil, 3
        cmp byte[rdi + rax - 2], 2
        jne clink_LBB0_405
        cmp byte[rbp - 56], 0
        je clink_LBB0_402
        mov r8d, dword[rdi + 12]
        jmp clink_LBB0_403
clink_LBB0_402:
        movzx r8d, word[rdi + 12]
        cmp r8d, 65533
        ja clink_LBB0_405
clink_LBB0_403:
        test r8d, r8d
        jne clink_LBB0_405
        cmp dword[rdi + 8], 1
        mov esi, 0
        adc sil, 3
clink_LBB0_405:
        mov rdi, qword[rbp - 64]
        mov byte[rdi + rdx], sil
        mov edx, ecx
clink_LBB0_406:
        mov edx, edx
        mov rdi, qword[rbp - 64]
        cmp byte[rdi + rdx], 2
        jne clink_LBB0_408
        mov rdi, qword[rbp - 64]
        mov byte[rdi + rdx], sil
        inc edx
        imul edx, dword[rbp - 80]
        mov rdi, qword[rbp - 88]
        mov edx, dword[rdi + rdx]
        jmp clink_LBB0_406
clink_LBB0_408:
        lea edx, [rcx + 1]
        imul edx, dword[rbp - 80]
        dec edx
        mov rsi, qword[rbp - 88]
        movzx edx, byte[rsi + rdx]
        add ecx, edx
        inc ecx
        jmp clink_LBB0_394
clink_LBB0_409:
        mov qword[rbp - 72], 0
        mov dword[rbp - 128], 0
clink_LBB0_410:
        mov eax, dword[nparts]
        cmp qword[rbp - 72], rax
        jae clink_LBB0_445
        mov rax, qword[parts]
        imul rcx, qword[rbp - 72], 88
        lea r14, [rax + rcx]
        mov ecx, dword[rax + rcx + 52]
        test rcx, rcx
        je clink_LBB0_419
        cmp dword[r14 + 44], 4
        jne clink_LBB0_444
        imul rcx, rcx, 88
        add rax, rcx
        mov edx, dword[r14 + 72]
        mov rcx, qword[mapping]
        imul rdx, rdx, 10
        add rdx, 10
        xor edi, edi
clink_LBB0_414:
        lea rsi, [rdi + 10]
        cmp rdx, rsi
        je clink_LBB0_444
        mov r8, qword[r14 + 8]
        and edi, -2
        mov r9d, dword[r8 + rdi + 4]
        cmp r9d, dword[r14 + 80]
        jae clink_LBB0_259
        mov r8, qword[rax - 80]
        mov r8d, dword[r8 + rdi + 4]
        cmp r8d, dword[rax - 8]
        jae clink_LBB0_259
        add r9d, dword[r14 + 76]
        mov r9d, dword[rcx + 4*r9]
        test r9d, r9d
        je clink_LBB0_259
        add r8d, dword[rax - 12]
        mov rdi, rsi
        cmp r9d, dword[rcx + 4*r8]
        jne clink_LBB0_259
        jmp clink_LBB0_414
clink_LBB0_419:
        mov eax, dword[r14 + 64]
        imul rax, rax, 40
        add rax, qword[groups]
        mov qword[rbp - 88], rax
        mov rsi, qword[r14]
        test rsi, rsi
        je clink_LBB0_421
        mov rax, qword[rbp - 88]
        mov eax, dword[rax + 8]
        add rax, qword[result]
        mov edx, dword[r14 + 60]
        mov edi, dword[r14 + 68]
        add rdi, rax
        call copy_bytes
clink_LBB0_421:
        mov qword[rbp - 152], 0
        xor r15d, r15d
clink_LBB0_422:
        mov eax, dword[r14 + 72]
        cmp r15, rax
        jae clink_LBB0_444
        mov rcx, qword[r14 + 8]
        mov rdx, qword[rbp - 152]
        and edx, -2
        lea rsi, [rcx + rdx]
        mov r12d, dword[rcx + rdx]
        mov eax, dword[rcx + rdx + 4]
        movzx r8d, word[rcx + rdx + 8]
        mov rdi, qword[rbp - 88]
        mov ecx, dword[rdi + 12]
        lea edx, [rcx + 10]
        add rcx, qword[result]
        mov qword[rbp - 80], rcx
        mov dword[rdi + 12], edx
        test r8d, r8d
        je clink_LBB0_429
        mov ebx, r8d
        push 8
        pop rcx
        cmp ebx, 1
        je clink_LBB0_433
        cmp ebx, 10
        je clink_LBB0_430
        cmp ebx, 15
        jne clink_LBB0_431
        test r15, r15
        je clink_LBB0_259
        cmp word[rsi - 2], 14
        jne clink_LBB0_259
clink_LBB0_429:
        mov rdi, qword[rbp - 80]
        push 10
        pop rdx
        call copy_bytes
        jmp clink_LBB0_443
clink_LBB0_430:
        push 2
        pop rcx
        jmp clink_LBB0_433
clink_LBB0_431:
        xor ecx, ecx
        mov esi, ebx
        cmp si, 12
        setne dl
        cmp si, 16
        ja clink_LBB0_259
        mov cl, dl
        lea ecx, [rcx + 2*rcx]
        inc ecx
clink_LBB0_433:
        mov edx, dword[r14 + 60]
        sub edx, r12d
        jb clink_LBB0_259
        cmp ecx, edx
        ja clink_LBB0_259
        cmp eax, dword[r14 + 80]
        jae clink_LBB0_259
        mov rcx, qword[mapping]
        add eax, dword[r14 + 76]
        mov ecx, dword[rcx + 4*rax]
        test ecx, ecx
        je clink_LBB0_259
        mov r13d, ecx
        dec r13d
        cmp byte[strict], 1
        jne clink_LBB0_442
        mov ecx, r13d
        mov rax, qword[rbp - 64]
        mov qword[rbp - 168], rcx
        cmp byte[rax + rcx], 4
        jne clink_LBB0_442
        cmp dword[rbp - 128], 0
        jne clink_LBB0_441
        lea rdi, [clink_L_str_18]
        call print
clink_LBB0_441:
        movzx eax, byte[out_stride]
        lea edi, [2*rax + 18]
        imul edi, r13d
        add rdi, qword[symtab]
        lea rsi, [rbp - 288]
        call sym_name
        mov esi, dword[rbp - 288]
        mov rdi, rax
        call print_name
        lea rdi, [clink_L_str_12]
        call print
        mov rax, qword[weak_state]
        mov qword[rbp - 64], rax
        mov rcx, qword[rbp - 168]
        mov byte[rax + rcx], 5
        push 1
        pop rax
        mov dword[rbp - 128], eax
clink_LBB0_442:
        mov edx, r12d
        add edx, dword[r14 + 68]
        mov rcx, qword[rbp - 80]
        mov byte[rcx], dl
        mov byte[rcx + 1], dh
        mov eax, edx
        shr eax, 16
        mov byte[rcx + 2], al
        shr edx, 24
        mov byte[rcx + 3], dl
        mov edx, r13d
        mov byte[rcx + 4], dl
        mov byte[rcx + 5], dh
        mov eax, r13d
        shr eax, 16
        mov byte[rcx + 6], al
        shr edx, 24
        mov byte[rcx + 7], dl
        mov byte[rcx + 8], bl
        mov byte[rcx + 9], bh
clink_LBB0_443:
        inc r15
        add qword[rbp - 152], 10
        jmp clink_LBB0_422
clink_LBB0_444:
        inc qword[rbp - 72]
        jmp clink_LBB0_410
clink_LBB0_445:
        cmp dword[rbp - 128], 0
        jne clink_LBB0_259
        mov rsi, qword[result]
        lea rax, [rsi + 12]
        lea rcx, [rsi + 52]
        cmp byte[rbp - 56], 0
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
        jae clink_LBB0_448
        add rsi, rax
        movzx eax, byte[out_stride]
        lea r15d, [2*rax + 18]
        imul edi, r15d
        add rdi, qword[symtab]
        call copy_bytes
        imul r14d, r15d
        add r14d, ebx
        mov dword[out_used], r14d
clink_LBB0_448:
        cmp byte[verbose], 1
        jne clink_LBB0_450
        lea rax, [clink_L_str_19]
        lea rdi, [clink_L_str_20]
        cmp byte[rbp - 56], 0
        cmovne rdi, rax
        call print
        mov edi, dword[nsecs]
        call print_num
        lea rdi, [clink_L_str_21]
        call print
        mov edi, dword[nsym]
        call print_num
        lea rdi, [clink_L_str_22]
        call print
        mov edi, dword[out_used]
        call print_num
        lea rdi, [clink_L_str_23]
        call print
clink_LBB0_450:
        xor r15d, r15d
        push 6
        pop rdi
        mov rsi, qword[rbp - 184]
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
        test rax, rax
        jne clink_LBB0_456
        mov r13d, 16384
        push 7
        pop rbx
clink_LBB0_452:
        mov r14d, dword[out_used]
        sub r14d, r15d
        jbe clink_LBB0_454
        cmp r14d, r13d
        cmovae r14d, r13d
        mov esi, r15d
        add rsi, qword[result]
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        call clink_mutate
        add r14d, r15d
        mov r15d, r14d
        test rax, rax
        je clink_LBB0_452
        jmp clink_LBB0_455
clink_LBB0_454:
        push 8
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
        test rax, rax
        je clink_LBB0_457
clink_LBB0_455:
        push 9
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
clink_LBB0_456:
        lea rdi, [clink_L_str_15]
        jmp clink_LBB0_132
clink_LBB0_457:
        cmp byte[verbose], 1
        jne clink_LBB0_52
        lea rdi, [clink_L_str_16]
        call print
        mov rdi, qword[rbp - 184]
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
        db 85,115,97,103,101,58,32,99,108,105,110,107,32,91,45,111,32,111,117,116,112,117,116,46,111,98,106,93,32,91,45,118,124,45,45,118,101,114,98,111,115,101,93,32,91,45,45,110,111,45,117,110,100,101,102,105,110,101,100,93,32,102,105,108,101,46,111,98,106,32,46,46,46,10,76,105,110,107,32,65,77,68,54,52,32,67,79,70,70,32,111,114,32,66,105,103,79,98,106,32,105,110,112,117,116,115,32,105,110,116,111,32,111,110,101,32,114,101,108,111,99,97,116,97,98,108,101,32,111,98,106,101,99,116,46,10,45,45,110,111,45,117,110,100,101,102,105,110,101,100,32,100,105,97,103,110,111,115,101,115,32,117,110,114,101,115,111,108,118,101,100,32,114,101,108,111,99,97,116,105,111,110,115,32,98,101,102,111,114,101,32,119,114,105,116,105,110,103,46,10,68,101,102,97,117,108,116,32,111,117,116,112,117,116,58,32,97,46,111,117,116,46,111,98,106,10,0
        align 16
big_uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
clink_L_str_18:
        db 85,110,100,101,102,105,110,101,100,32,115,121,109,98,111,108,115,32,102,111,117,110,100,44,32,97,98,111,114,116,105,110,103,10,85,110,100,101,102,105,110,101,100,58,10,0
clink_L_str_19:
        db 66,105,103,79,98,106,58,32,0
clink_L_str_20:
        db 67,79,70,70,58,32,0
clink_L_str_21:
        db 32,115,101,99,116,105,111,110,115,44,32,0
clink_L_str_22:
        db 32,115,121,109,98,111,108,32,114,101,99,111,114,100,115,44,32,0
clink_L_str_23:
        db 32,98,121,116,101,115,10,0
clink_L_str_24:
        db 95,69,88,80,79,82,84,83,0
clink_L_str_25:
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
