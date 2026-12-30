; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 360
        xor r15d, r15d
        mov ebx, 0
        test rdi, rdi
        je clink_LBB0_23
        push 1
        pop r14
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
        jb clink_LBB0_59
        cmp r9, 4094
        jg clink_LBB0_59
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
        jne clink_LBB0_59
        cmp r9, rdx
        je clink_LBB0_59
        mov byte[r9 + rax], 0
        inc r9
        mov qword[rcx + 8*rbx], rsi
        inc rbx
        mov rdx, r9
        jmp clink_LBB0_2
clink_LBB0_23:
        mov eax, dword[ndirs]
        mov qword[rbp - 120], rax
        lea rdx, [paths]
        push 1
        pop rdi
        mov qword[rbp - 48], 0
        xor r14d, r14d
        xor eax, eax
clink_LBB0_24:
        mov r12d, r15d
        cmp r14d, ebx
        jge clink_LBB0_56
        movsxd rcx, r14d
        mov r13, qword[rdx + 8*rcx]
        test eax, eax
        je clink_LBB0_27
        inc r15d
        mov qword[rdx + 8*r12], r13
        mov eax, edi
        jmp clink_LBB0_44
clink_LBB0_27:
        mov qword[rbp - 64], r12
        mov r12, rdi
        mov rdi, r13
        lea rsi, [clink_L_str]
        call same
        test eax, eax
        je clink_LBB0_29
        mov rdi, r12
        mov eax, edi
        lea rdx, [paths]
        jmp clink_LBB0_44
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
        jne clink_LBB0_60
        mov rdi, r13
        lea rsi, [clink_L_str_3]
        call same
        test eax, eax
        jne clink_LBB0_60
        mov rdi, r13
        lea rsi, [clink_L_str_4]
        call same
        test eax, eax
        jne clink_LBB0_60
        cmp byte[r13], 45
        jne clink_LBB0_38
        movzx eax, byte[r13 + 1]
        mov ecx, eax
        or ecx, 32
        cmp ecx, 108
        jne clink_LBB0_38
        cmp byte[r13 + 2], 0
        lea rdx, [paths]
        je clink_LBB0_45
        add r13, 2
        mov rdi, r12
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
        je clink_LBB0_50
clink_LBB0_41:
        mov byte[verbose], 1
clink_LBB0_42:
        xor eax, eax
        lea rdx, [paths]
clink_LBB0_43:
        mov rdi, r12
clink_LBB0_44:
        inc r14d
        jmp clink_LBB0_24
clink_LBB0_45:
        inc r14d
        cmp r14d, ebx
        mov rdi, r12
        je clink_LBB0_275
        movsxd rcx, r14d
        mov r13, qword[rdx + 8*rcx]
clink_LBB0_47:
        cmp al, 76
        mov rcx, qword[rbp - 64]
        jne clink_LBB0_49
        mov rcx, qword[rbp - 120]
        mov eax, ecx
        inc ecx
        mov dword[ndirs], ecx
        lea rsi, [dirs]
        mov qword[rsi + 8*rax], r13
        xor eax, eax
        mov qword[rbp - 120], rcx
        jmp clink_LBB0_44
clink_LBB0_49:
        lea rax, [tool_main.library_arg]
        mov byte[rcx + rax], 1
        inc r15d
        mov qword[rdx + 8*rcx], r13
clink_LBB0_54:
        xor eax, eax
        jmp clink_LBB0_44
clink_LBB0_50:
        mov rdi, r13
        lea rsi, [clink_L_str_8]
        call same
        test eax, eax
        je clink_LBB0_55
        inc r14d
        cmp r14d, ebx
        lea rdx, [paths]
        mov rdi, r12
        je clink_LBB0_275
        cmp qword[rbp - 48], 0
        jne clink_LBB0_275
        movsxd rax, r14d
        mov rax, qword[rdx + 8*rax]
        mov qword[rbp - 48], rax
        jmp clink_LBB0_54
clink_LBB0_55:
        inc r15d
        lea rdx, [paths]
        mov rax, qword[rbp - 64]
        mov qword[rdx + 8*rax], r13
        xor eax, eax
        jmp clink_LBB0_43
clink_LBB0_56:
        test r15d, r15d
        je clink_LBB0_60
        mov r14, rdi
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
        je clink_LBB0_62
        lea rdi, [clink_L_str_10]
        call print
clink_LBB0_59:
        mov rdi, r14
        jmp clink_LBB0_275
clink_LBB0_60:
        call usage
clink_LBB0_61:
        xor edi, edi
        jmp clink_LBB0_275
clink_LBB0_62:
        xor r14d, r14d
        lea rcx, [paths]
        mov qword[rbp - 256], rbx
clink_LBB0_63:
        cmp r14, r12
        je clink_LBB0_276
        lea rax, [tool_main.library_arg]
        cmp byte[r14 + rax], 0
        mov qword[rbp - 136], r14
        mov r14, qword[rcx + 8*r14]
        je clink_LBB0_71
        mov al, byte[r14]
        xor edi, edi
        mov byte[rbp - 48], al
        cmp al, 58
        sete dil
        add rdi, r14
        mov qword[rbp - 64], rdi
        call length
        mov qword[rbp - 56], rax
        test eax, eax
        je clink_LBB0_273
        mov eax, dword[rbp - 56]
        xor ecx, ecx
clink_LBB0_67:
        cmp rax, rcx
        je clink_LBB0_174
        mov rdx, qword[rbp - 64]
        movzx edx, byte[rdx + rcx]
        add edx, -47
        cmp edx, 45
        ja clink_LBB0_70
        mov rsi, 35184372090881
        bt rsi, rdx
        jb clink_LBB0_273
clink_LBB0_70:
        inc rcx
        jmp clink_LBB0_67
clink_LBB0_71:
        test r14, r14
        je clink_LBB0_273
clink_LBB0_72:
        mov rdi, qword[rbp - 256]
        lea rsi, [same_path.src]
        call normalize
        test eax, eax
        je clink_LBB0_273
        mov rdi, r14
        lea rsi, [same_path.dst]
        call normalize
        test eax, eax
        je clink_LBB0_273
        lea rdi, [same_path.src]
        lea rsi, [same_path.dst]
        call same
        test eax, eax
        jne clink_LBB0_273
        lea rax, [tool_main.library_arg]
        mov rcx, qword[rbp - 136]
        mov bl, byte[rcx + rax]
        push 34
        pop rdi
        mov qword[rbp - 64], r14
        mov rsi, r14
        lea rdx, [rbp - 400]
        push 40
        pop rcx
        call clink_mutate
        test rax, rax
        jne clink_LBB0_273
        test byte[rbp - 400], 16
        jne clink_LBB0_273
        mov r15, qword[rbp - 368]
        cmp r15, 8
        jb clink_LBB0_273
        mov r14d, dword[in_used]
        mov eax, 67108864
        sub eax, r14d
        cmp r15, rax
        ja clink_LBB0_273
        add r14, qword[inputs]
        mov rdi, qword[rbp - 64]
        mov rsi, r14
        mov rdx, r15
        call load_bounded
        cmp rax, r15
        jne clink_LBB0_273
        add dword[in_used], r15d
        mov rdi, r14
        lea rsi, [clink_L_str_19]
        push 8
        pop rdx
        call equal_bytes
        test eax, eax
        je clink_LBB0_190
        mov rax, qword[members]
        mov qword[rbp - 80], rax
        test rax, rax
        jne clink_LBB0_85
        mov edi, 131072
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
        mov qword[rbp - 80], rcx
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
        jne clink_LBB0_273
        cmp qword[library], 0
        je clink_LBB0_273
        test rax, rax
        je clink_LBB0_273
clink_LBB0_85:
        call track_modules
        test eax, eax
        je clink_LBB0_273
        mov qword[rbp - 120], r14
        mov qword[rbp - 96], 0
        push 8
        pop rax
        mov edx, eax
        push 4
        pop rax
        mov dword[rbp - 128], eax
        mov dword[rbp - 192], 0
        mov dword[rbp - 68], 0
        mov dword[rbp - 144], 0
        xor ecx, ecx
        mov qword[rbp - 160], 0
        mov qword[rbp - 152], 0
        mov qword[rbp - 112], 0
        mov qword[rbp - 88], r15
clink_LBB0_87:
        mov r14d, r15d
        mov eax, ecx
        mov qword[rbp - 104], rax
        sub r14d, edx
        mov qword[rbp - 56], rcx
        jbe clink_LBB0_197
        cmp r14d, 60
        jb clink_LBB0_273
        mov ebx, edx
        add rbx, qword[rbp - 120]
        cmp byte[rbx + 58], 96
        jne clink_LBB0_273
        cmp byte[rbx + 59], 10
        jne clink_LBB0_273
        lea rdi, [rbx + 48]
        push 10
        pop rsi
        mov qword[rbp - 48], rdx
        lea rdx, [rbp - 320]
        call decimal
        mov rdx, qword[rbp - 48]
        test eax, eax
        je clink_LBB0_273
        mov edi, dword[rbp - 320]
        mov ecx, edi
        and ecx, 1
        lea eax, [rcx + rdi]
        add r14d, -60
        cmp eax, r14d
        ja clink_LBB0_273
        lea r8, [rbx + 60]
        test ecx, ecx
        je clink_LBB0_95
        cmp byte[r8 + rdi], 10
        jne clink_LBB0_273
clink_LBB0_95:
        lea rsi, [rbx + 59]
        push 14
        pop r13
        push 17
        pop r14
clink_LBB0_96:
        cmp r14, 1
        je clink_LBB0_273
        lea eax, [r14 - 2]
        mov r15b, byte[rbx + rax]
        dec r14
        dec r13d
        cmp r15b, 32
        je clink_LBB0_96
        cmp r14d, 7
        je clink_LBB0_109
        cmp r14d, 2
        je clink_LBB0_102
        cmp r14d, 1
        jne clink_LBB0_107
        cmp byte[rbx], 47
        je clink_LBB0_110
        jmp clink_LBB0_107
clink_LBB0_102:
        cmp byte[rbx], 47
        jne clink_LBB0_107
        cmp byte[rbx + 1], 47
        jne clink_LBB0_107
        cmp qword[rbp - 160], 0
        jne clink_LBB0_273
        cmp dword[rbp - 96], 0
        jne clink_LBB0_273
        mov qword[rbp - 96], 0
        mov dword[rbp - 192], edi
        mov qword[rbp - 160], r8
        cmp dword[rbp - 56], 0
        mov eax, 0
        mov qword[rbp - 56], rax
        jne clink_LBB0_273
        jmp clink_LBB0_173
clink_LBB0_107:
        cmp dword[rbp - 56], 4096
        je clink_LBB0_273
        mov qword[rbp - 208], rcx
        and dword[rbp - 180], 0
        cmp r14, 3
        jae clink_LBB0_122
        jmp clink_LBB0_133
clink_LBB0_109:
        mov qword[rbp - 176], rdi
        mov rdi, rbx
        mov qword[rbp - 216], rsi
        lea rsi, [clink_L_str_21]
        push 7
        pop rdx
        mov qword[rbp - 208], rcx
        mov qword[rbp - 168], r8
        call equal_bytes
        mov rsi, qword[rbp - 216]
        mov r8, qword[rbp - 168]
        mov rdi, qword[rbp - 176]
        mov rcx, qword[rbp - 208]
        mov rdx, qword[rbp - 48]
        test eax, eax
        je clink_LBB0_120
clink_LBB0_110:
        cmp edx, 8
        jne clink_LBB0_112
        cmp r14, 7
        push 8
        pop rax
        mov rsi, rcx
        mov ecx, dword[rbp - 128]
        cmove ecx, eax
        mov dword[rbp - 128], ecx
        mov rcx, rsi
        mov dword[rbp - 144], edi
        mov qword[rbp - 112], r8
        jmp clink_LBB0_173
clink_LBB0_112:
        cmp qword[rbp - 112], 0
        je clink_LBB0_273
        cmp dword[rbp - 96], 0
        jne clink_LBB0_273
        cmp dword[rbp - 128], 4
        jne clink_LBB0_273
        cmp qword[rbp - 152], 0
        jne clink_LBB0_273
        cmp qword[rbp - 160], 0
        jne clink_LBB0_273
        cmp dword[rbp - 56], 0
        jne clink_LBB0_273
        cmp r14, 1
        jne clink_LBB0_273
        mov qword[rbp - 96], 0
        push 4
        pop rax
        mov dword[rbp - 128], eax
        mov dword[rbp - 68], edi
        mov qword[rbp - 56], 0
        mov qword[rbp - 160], 0
        mov qword[rbp - 152], r8
        jmp clink_LBB0_173
clink_LBB0_120:
        cmp dword[rbp - 56], 4096
        je clink_LBB0_273
        and dword[rbp - 180], 0
clink_LBB0_122:
        mov qword[rbp - 216], rsi
        mov qword[rbp - 168], r8
        mov qword[rbp - 176], rdi
        mov rdi, rbx
        lea rsi, [clink_L_str_22]
        push 3
        pop rdx
        call equal_bytes
        mov r8, qword[rbp - 168]
        mov rdi, qword[rbp - 176]
        test eax, eax
        je clink_LBB0_133
        cmp qword[rbp - 160], 0
        jne clink_LBB0_273
        cmp qword[rbp - 112], 0
        sete al
        cmp dword[rbp - 96], 0
        setne cl
        or cl, al
        cmp cl, 1
        jne clink_LBB0_273
        lea rdi, [rbx + 3]
        mov esi, r13d
        lea rdx, [rbp - 180]
        call decimal
        mov rcx, qword[rbp - 216]
        mov r8, qword[rbp - 168]
        mov rdi, qword[rbp - 176]
        test eax, eax
        je clink_LBB0_273
        mov r10d, dword[rbp - 180]
        test r10d, r10d
        je clink_LBB0_273
        cmp r10d, edi
        ja clink_LBB0_273
        cmp r10d, 272
        ja clink_LBB0_273
        mov rax, r10
clink_LBB0_130:
        mov r13, rax
        sub rax, 1
        jb clink_LBB0_273
        cmp byte[rcx + r13], 0
        je clink_LBB0_130
        mov r14, r8
        jmp clink_LBB0_153
clink_LBB0_133:
        lea r13, [r14 - 1]
        cmp byte[rbx], 47
        jne clink_LBB0_145
        mov r14, rdi
        lea rdi, [rbx + 1]
        mov esi, r13d
        lea rdx, [rbp - 264]
        mov r15, r8
        call decimal
        test eax, eax
        mov edx, dword[rbp - 192]
        je clink_LBB0_273
        mov rdi, r14
        mov r14d, dword[rbp - 264]
        cmp edx, r14d
        jbe clink_LBB0_273
        mov r8, r15
        test r14, r14
        je clink_LBB0_139
        lea eax, [r14 - 1]
        mov rcx, qword[rbp - 160]
        movzx eax, byte[rcx + rax]
        cmp eax, 10
        je clink_LBB0_139
        test eax, eax
        jne clink_LBB0_273
clink_LBB0_139:
        mov ecx, r14d
        add r14, qword[rbp - 160]
        mov eax, edx
        sub eax, ecx
        xor r13d, r13d
clink_LBB0_140:
        cmp rax, r13
        je clink_LBB0_273
        mov cl, byte[r14 + r13]
        test cl, cl
        je clink_LBB0_146
        cmp cl, 10
        je clink_LBB0_147
        cmp r13, 256
        ja clink_LBB0_147
        inc r13
        jmp clink_LBB0_140
clink_LBB0_145:
        cmp r15b, 47
        cmovne r13d, r14d
        xor r10d, r10d
        mov r14, rbx
        jmp clink_LBB0_153
clink_LBB0_146:
        cmp r13, 256
        ja clink_LBB0_273
        jmp clink_LBB0_152
clink_LBB0_147:
        cmp r13, 256
        ja clink_LBB0_273
        cmp cl, 10
        jne clink_LBB0_152
        test r13, r13
        je clink_LBB0_273
        cmp byte[r14 + r13 - 1], 47
        jne clink_LBB0_273
        dec r13
clink_LBB0_152:
        xor r10d, r10d
clink_LBB0_153:
        lea eax, [r13 - 256]
        cmp eax, -255
        jb clink_LBB0_273
        mov eax, r13d
        xor ecx, ecx
clink_LBB0_155:
        cmp rax, rcx
        je clink_LBB0_160
        mov dl, byte[r14 + rcx]
        cmp dl, 32
        jb clink_LBB0_273
        movzx edx, dl
        add edx, -47
        cmp edx, 45
        ja clink_LBB0_159
        mov rsi, 35184372090881
        bt rsi, rdx
        jb clink_LBB0_273
clink_LBB0_159:
        inc rcx
        jmp clink_LBB0_155
clink_LBB0_160:
        cmp byte[rbx], 47
        mov ebx, r10d
        je clink_LBB0_171
        mov ecx, r13d
        cmp r13d, 7
        mov qword[rbp - 176], rdi
        mov qword[rbp - 216], r10
        jb clink_LBB0_163
        lea rdi, [r14 + rax]
        add rdi, -7
        lea rsi, [clink_L_str_24]
        push 7
        pop rdx
        mov r15, r8
        call equal_bytes
        mov r10, qword[rbp - 216]
        mov r8, r15
        mov rdi, qword[rbp - 176]
        lea ecx, [r13 - 7]
        test eax, eax
        cmove ecx, r13d
clink_LBB0_163:
        cmp ecx, 12
        je clink_LBB0_166
        cmp ecx, 9
        jne clink_LBB0_171
        mov rdi, r14
        lea rsi, [clink_L_str_25]
        push 9
        pop rdx
        mov r15, r8
        call equal_bytes
        mov r10, qword[rbp - 216]
        mov r8, r15
        mov rdi, qword[rbp - 176]
        push 4
        jmp clink_LBB0_167
clink_LBB0_166:
        mov rdi, r14
        lea rsi, [clink_L_str_26]
        push 12
        pop rdx
        mov r15, r8
        call equal_bytes
        mov r10, qword[rbp - 216]
        mov r8, r15
        mov rdi, qword[rbp - 176]
        push 8
clink_LBB0_167:
        pop rcx
        test eax, eax
        je clink_LBB0_171
        cmp dword[rbp - 48], 8
        jne clink_LBB0_273
        add r8, rbx
        mov eax, edi
        sub eax, r10d
        mov dword[rbp - 144], eax
        push 1
        pop rax
        mov qword[rbp - 96], rax
        mov dword[rbp - 128], ecx
        mov qword[rbp - 112], r8
        jmp clink_LBB0_172
clink_LBB0_171:
        mov rax, qword[rbp - 56]
        inc eax
        mov qword[rbp - 56], rax
        mov rdx, qword[rbp - 104]
        shl rdx, 5
        add r8, rbx
        mov eax, edi
        sub eax, r10d
        mov rcx, qword[rbp - 80]
        mov qword[rcx + rdx], r14
        mov qword[rcx + rdx + 8], r8
        mov dword[rcx + rdx + 16], r13d
        mov rsi, qword[rbp - 48]
        mov dword[rcx + rdx + 20], esi
        mov dword[rcx + rdx + 24], eax
        and dword[rcx + rdx + 28], 0
clink_LBB0_172:
        mov rdx, qword[rbp - 48]
        mov rcx, qword[rbp - 208]
clink_LBB0_173:
        add edx, edi
        add edx, ecx
        add edx, 60
        mov rcx, qword[rbp - 56]
        mov r15, qword[rbp - 88]
        jmp clink_LBB0_87
clink_LBB0_174:
        xor eax, eax
        cmp byte[rbp - 48], 58
        setne al
        lea eax, [rax + 4*rax]
        mov rcx, qword[rbp - 56]
        add eax, ecx
        add eax, 2
        mov qword[rbp - 120], rax
        xor r14d, r14d
        mov ebx, dword[ndirs]
clink_LBB0_175:
        cmp r14d, ebx
        ja clink_LBB0_273
        lea r13, [clink_L_str_17]
        je clink_LBB0_178
        mov eax, r14d
        lea rcx, [dirs]
        mov r13, qword[rcx + 8*rax]
clink_LBB0_178:
        mov rdi, r13
        call length
        mov r15d, eax
        mov rax, qword[rbp - 120]
        add eax, r15d
        cmp eax, 4096
        ja clink_LBB0_189
        lea rbx, [find_library.path]
        mov rdi, rbx
        mov rsi, r13
        mov edx, r15d
        call copy_bytes
        test r15d, r15d
        je clink_LBB0_182
        lea eax, [r15 - 1]
        cmp byte[r13 + rax], 47
        je clink_LBB0_183
        mov eax, r15d
        inc r15d
        mov byte[rax + rbx], 47
        jmp clink_LBB0_183
clink_LBB0_182:
        xor r15d, r15d
clink_LBB0_183:
        cmp byte[rbp - 48], 58
        je clink_LBB0_185
        mov edi, r15d
        add rdi, rbx
        lea rsi, [clink_L_str_18]
        push 3
        pop rdx
        call copy_bytes
        add r15d, 3
clink_LBB0_185:
        mov edi, r15d
        add rdi, rbx
        mov rsi, qword[rbp - 64]
        mov r13, qword[rbp - 56]
        mov edx, r13d
        call copy_bytes
        add r15d, r13d
        cmp byte[rbp - 48], 58
        je clink_LBB0_187
        lea eax, [r15 + 1]
        mov ecx, r15d
        mov byte[rcx + rbx], 46
        add r15d, 2
        mov byte[rax + rbx], 97
clink_LBB0_187:
        mov eax, r15d
        mov byte[rax + rbx], 0
        push 34
        pop rdi
        mov rsi, rbx
        lea rdx, [rbp - 320]
        push 40
        pop rcx
        call clink_mutate
        mov ebx, dword[ndirs]
        test rax, rax
        jne clink_LBB0_189
        test byte[rbp - 320], 16
        je clink_LBB0_196
clink_LBB0_189:
        inc r14d
        jmp clink_LBB0_175
clink_LBB0_190:
        test bl, bl
        jne clink_LBB0_273
        mov ebx, dword[module_count]
        cmp ebx, 256
        je clink_LBB0_273
        imul rdi, rbx, 48
        lea rax, [mods]
        add rdi, rax
        mov rsi, qword[rbp - 64]
        mov rdx, r14
        mov ecx, r15d
        call read_module
        test eax, eax
        je clink_LBB0_273
        inc ebx
        mov dword[module_count], ebx
        cmp byte[verbose], 1
        lea rcx, [paths]
        mov r14, qword[rbp - 136]
        jne clink_LBB0_195
        lea rdi, [clink_L_str_20]
        call print
        mov rdi, qword[rbp - 64]
        call print
        lea rdi, [clink_L_str_12]
        call print
        lea rcx, [paths]
clink_LBB0_195:
        inc r14
        jmp clink_LBB0_63
clink_LBB0_196:
        lea r14, [find_library.path]
        jmp clink_LBB0_72
clink_LBB0_197:
        cmp qword[rbp - 112], 0
        je clink_LBB0_214
        cmp dword[rbp - 96], 0
        je clink_LBB0_242
        mov rdi, qword[rbp - 112]
        mov esi, dword[rbp - 144]
        mov edx, dword[rbp - 128]
        push 1
        pop r8
        call bsd_directory
        test eax, eax
        jne clink_LBB0_201
        mov rdi, qword[rbp - 112]
        mov esi, dword[rbp - 144]
        mov edx, dword[rbp - 128]
        mov rcx, qword[rbp - 56]
        xor r8d, r8d
        call bsd_directory
        test eax, eax
        je clink_LBB0_273
clink_LBB0_201:
        push 12
        pop r15
        xor r13d, r13d
        lea rcx, [paths]
        mov r14, qword[rbp - 136]
clink_LBB0_202:
        mov eax, dword[symbols+20]
        cmp r13, rax
        jae clink_LBB0_195
        mov rbx, qword[symbols]
        cmp dword[rbx + r15], 0
        je clink_LBB0_205
clink_LBB0_204:
        inc r13
        add r15, 16
        jmp clink_LBB0_202
clink_LBB0_205:
        mov rsi, qword[rbx + r15 - 12]
        mov edx, dword[rbx + r15 - 4]
        lea rdi, [library]
        xor ecx, ecx
        call lookup
        lea rcx, [paths]
        test rax, rax
        je clink_LBB0_204
        mov qword[rbp - 120], rbx
        mov qword[rbp - 80], r13
        mov r13, qword[members]
        mov ebx, dword[rax + 12]
        shl rbx, 5
        mov rdi, qword[rbp - 64]
        call length
        cmp dword[r13 + rbx - 4], 0
        jne clink_LBB0_273
        mov ecx, dword[module_count]
        cmp ecx, 256
        je clink_LBB0_273
        mov r14d, eax
        add r13, rbx
        mov eax, dword[r13 - 16]
        add eax, r14d
        add eax, -4094
        cmp eax, -4097
        jb clink_LBB0_273
        mov dword[r13 - 4], 1
        mov rbx, rcx
        shl rbx, 12
        add rbx, qword[labels]
        mov rdi, rbx
        mov rsi, qword[rbp - 64]
        mov edx, r14d
        mov qword[rbp - 48], rcx
        call copy_bytes
        mov qword[rbp - 56], r15
        lea r15d, [r14 + 1]
        mov eax, r14d
        mov byte[rax + rbx], 40
        lea rdi, [r15 + rbx]
        mov rsi, qword[r13 - 32]
        mov edx, dword[r13 - 16]
        call copy_bytes
        add r15d, dword[r13 - 16]
        mov byte[r15 + rbx], 41
        mov r15, qword[rbp - 56]
        mov eax, dword[r13 - 16]
        add eax, r14d
        add eax, 2
        mov byte[rax + rbx], 0
        imul rdi, qword[rbp - 48], 48
        lea rax, [mods]
        add rdi, rax
        mov rdx, qword[r13 - 24]
        mov ecx, dword[r13 - 8]
        mov rsi, rbx
        call read_module
        mov rcx, qword[rbp - 48]
        test eax, eax
        je clink_LBB0_273
        inc ecx
        mov dword[module_count], ecx
        call track_modules
        test eax, eax
        je clink_LBB0_273
        mov rax, qword[rbp - 120]
        cmp dword[rax + r15], 0
        je clink_LBB0_273
        cmp byte[verbose], 1
        lea rcx, [paths]
        mov r14, qword[rbp - 136]
        mov r13, qword[rbp - 80]
        jne clink_LBB0_204
        lea rdi, [clink_L_str_23]
        call print
        mov rdi, rbx
        call print
        lea rdi, [clink_L_str_12]
        call print
        lea rcx, [paths]
        jmp clink_LBB0_204
clink_LBB0_214:
        mov eax, r15d
        xor edx, edx
        push 18
        pop rcx
        div ecx
        cmp r15, 18874386
        mov ecx, 1048576
        cmovae eax, ecx
        mov edi, eax
        call start_directory
        mov edi, dword[machine]
        xor r8d, r8d
        mov dword[rbp - 96], edi
clink_LBB0_215:
        cmp r8, qword[rbp - 104]
        je clink_LBB0_201
        mov rax, r8
        shl rax, 5
        mov rcx, qword[rbp - 80]
        mov edx, dword[rcx + rax + 24]
        cmp edx, 2
        jae clink_LBB0_218
clink_LBB0_217:
        inc r8
        jmp clink_LBB0_215
clink_LBB0_218:
        mov rcx, qword[rbp - 80]
        mov rsi, qword[rcx + rax + 8]
        movzx eax, word[rsi]
        test ax, ax
        je clink_LBB0_237
clink_LBB0_219:
        movzx eax, ax
        cmp ax, -31132
        je clink_LBB0_221
        cmp eax, 332
        jne clink_LBB0_217
clink_LBB0_221:
        test edi, edi
        je clink_LBB0_223
        cmp edi, eax
        jne clink_LBB0_217
clink_LBB0_223:
        mov qword[rbp - 160], r8
        lea rdi, [rbp - 320]
        call module_header
        test eax, eax
        je clink_LBB0_273
        mov edi, eax
        mov r8d, dword[rbp - 296]
        mov r9, qword[rbp - 320]
        mov r10d, dword[rbp - 280]
        lea r13d, [r10 - 1]
        lea r14d, [r10 - 2]
        mov rax, qword[rbp - 160]
        inc eax
        mov dword[rbp - 128], eax
        xor r15d, r15d
        mov dword[rbp - 48], edi
        mov qword[rbp - 120], r9
        mov dword[rbp - 56], r8d
        mov qword[rbp - 112], r14
clink_LBB0_225:
        mov ecx, r8d
        sub ecx, r15d
        jbe clink_LBB0_241
        mov esi, r15d
        imul esi, r10d
        add rsi, r9
        cmp r10d, 20
        jne clink_LBB0_228
        mov eax, dword[rsi + 12]
        jmp clink_LBB0_229
clink_LBB0_228:
        movzx edx, word[rsi + 12]
        lea eax, [rdx - 65536]
        cmp edx, 65534
        cmovb eax, edx
clink_LBB0_229:
        movzx ebx, byte[r13 + rsi]
        cmp ecx, ebx
        jbe clink_LBB0_273
        cmp eax, edi
        seta cl
        cmp eax, -2
        setb dl
        test cl, dl
        jne clink_LBB0_273
        cmp byte[rsi + r14], 2
        jne clink_LBB0_236
        cmp eax, -2
        je clink_LBB0_236
        test eax, eax
        jne clink_LBB0_235
        cmp dword[rsi + 8], 0
        je clink_LBB0_236
clink_LBB0_235:
        and dword[rbp - 180], 0
        lea rdi, [rbp - 320]
        lea rdx, [rbp - 180]
        mov r14, r10
        call input_name
        mov esi, dword[rbp - 180]
        mov rdi, rax
        mov edx, dword[rbp - 128]
        call provide
        mov r10, r14
        mov r14, qword[rbp - 112]
        mov r9, qword[rbp - 120]
        mov r8d, dword[rbp - 56]
        mov edi, dword[rbp - 48]
        test eax, eax
        je clink_LBB0_273
clink_LBB0_236:
        add r15d, ebx
        inc r15d
        jmp clink_LBB0_225
clink_LBB0_237:
        cmp edx, 8
        jb clink_LBB0_217
        cmp word[rsi + 2], -1
        jne clink_LBB0_217
        cmp word[rsi + 4], 2
        jne clink_LBB0_217
        movzx eax, word[rsi + 6]
        jmp clink_LBB0_219
clink_LBB0_241:
        mov edi, dword[rbp - 96]
        mov r8, qword[rbp - 160]
        jmp clink_LBB0_217
clink_LBB0_242:
        mov r14d, dword[rbp - 144]
        sub r14d, dword[rbp - 128]
        jb clink_LBB0_273
        mov rdi, qword[rbp - 112]
        mov esi, dword[rbp - 128]
        xor edx, edx
        call directory_word
        mov qword[rbp - 96], rax
        cmp eax, 1048576
        ja clink_LBB0_273
        mov eax, r14d
        xor edx, edx
        div dword[rbp - 128]
        cmp dword[rbp - 96], eax
        ja clink_LBB0_273
        mov rbx, qword[rbp - 96]
        mov edi, ebx
        call start_directory
        lea edx, [rbx + 1]
        mov eax, dword[rbp - 128]
        imul edx, eax
        mov ecx, ebx
        mov qword[rbp - 88], rcx
clink_LBB0_246:
        mov r14d, edx
        sub rcx, 1
        mov qword[rbp - 48], rcx
        mov rbx, qword[rbp - 56]
        jb clink_LBB0_250
        mov dword[rbp - 160], eax
        mov edi, eax
        mov rax, qword[rbp - 112]
        add rdi, rax
        mov esi, dword[rbp - 128]
        mov r13, rdx
        xor edx, edx
        call directory_word
        mov edi, eax
        mov esi, ebx
        call member_number
        mov r15d, eax
        add r14, qword[rbp - 112]
        mov ebx, dword[rbp - 144]
        mov qword[rbp - 120], r13
        sub ebx, r13d
        mov rdi, r14
        mov esi, ebx
        call bounded
        cmp eax, ebx
        je clink_LBB0_273
        mov r13d, eax
        mov rdi, r14
        mov esi, eax
        mov edx, r15d
        call provide
        test eax, eax
        je clink_LBB0_273
        mov rdx, qword[rbp - 120]
        add edx, r13d
        inc edx
        mov eax, dword[rbp - 160]
        add eax, dword[rbp - 128]
        mov rcx, qword[rbp - 48]
        jmp clink_LBB0_246
clink_LBB0_250:
        cmp dword[rbp - 144], edx
        je clink_LBB0_253
        mov rax, rdx
        inc eax
        cmp eax, dword[rbp - 144]
        jne clink_LBB0_273
        mov rax, qword[rbp - 112]
        cmp byte[rax + r14], 0
        jne clink_LBB0_273
clink_LBB0_253:
        cmp qword[rbp - 152], 0
        je clink_LBB0_201
        mov rax, qword[rbp - 96]
        add eax, eax
        mov rcx, qword[rbp - 56]
        lea eax, [rax + 4*rcx]
        add eax, 8
        cmp dword[rbp - 68], eax
        jb clink_LBB0_273
        mov r9, rax
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 152]
        cmp dword[rcx], eax
        jne clink_LBB0_273
        mov rax, qword[rbp - 56]
        lea eax, [4*rax]
        mov eax, eax
        mov rcx, qword[rbp - 152]
        mov rdx, qword[rbp - 96]
        cmp dword[rcx + rax + 4], edx
        jne clink_LBB0_273
        mov rcx, qword[rbp - 104]
        lea rcx, [4*rcx + 4]
        xor edx, edx
clink_LBB0_258:
        lea rsi, [rdx + 4]
        cmp rcx, rsi
        je clink_LBB0_260
        mov edi, edx
        and edi, -4
        mov r8, qword[rbp - 152]
        mov edi, dword[r8 + rdi + 4]
        mov r8, qword[rbp - 80]
        cmp edi, dword[r8 + 8*rdx + 20]
        mov rdx, rsi
        je clink_LBB0_258
        jmp clink_LBB0_273
clink_LBB0_260:
        mov rcx, qword[rbp - 152]
        add rax, rcx
        add rax, 8
        mov qword[rbp - 80], rax
        xor ecx, ecx
clink_LBB0_261:
        mov r14d, r9d
        cmp qword[rbp - 88], rcx
        je clink_LBB0_270
        mov rax, qword[rbp - 80]
        mov qword[rbp - 120], rcx
        movzx ebx, word[rax + 2*rcx]
        add r14, qword[rbp - 152]
        mov r13d, dword[rbp - 68]
        mov qword[rbp - 48], r9
        sub r13d, r9d
        mov rdi, r14
        mov esi, r13d
        call bounded
        test ebx, ebx
        je clink_LBB0_273
        cmp dword[rbp - 56], ebx
        jb clink_LBB0_273
        mov r15d, eax
        cmp eax, r13d
        je clink_LBB0_273
        lea eax, [r15 - 4096]
        cmp eax, -4095
        jb clink_LBB0_273
        lea rdi, [library]
        mov rsi, r14
        mov edx, r15d
        xor ecx, ecx
        call lookup
        test rax, rax
        je clink_LBB0_273
        mov rcx, qword[rbp - 96]
        cmp dword[library+20], ecx
        jne clink_LBB0_269
        cmp dword[rax + 12], ebx
        jne clink_LBB0_273
clink_LBB0_269:
        mov r9, qword[rbp - 48]
        add r9d, r15d
        inc r9d
        mov rcx, qword[rbp - 120]
        inc rcx
        jmp clink_LBB0_261
clink_LBB0_270:
        cmp dword[rbp - 68], r9d
        je clink_LBB0_201
        mov rax, r9
        inc eax
        cmp eax, dword[rbp - 68]
        jne clink_LBB0_273
        mov rax, qword[rbp - 152]
        cmp byte[rax + r14], 0
        je clink_LBB0_201
clink_LBB0_273:
        lea rdi, [clink_L_str_11]
        call print
        lea rax, [paths]
        mov rcx, qword[rbp - 136]
        mov rdi, qword[rax + 8*rcx]
        call print
        lea rdi, [clink_L_str_12]
clink_LBB0_274:
        call print
        push 1
        pop rdi
clink_LBB0_275:
        mov eax, edi
        add rsp, 360
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB0_276:
        mov eax, dword[module_count]
        mov qword[rbp - 120], rax
        test rax, rax
        je clink_LBB0_406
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
        mov qword[by_name], rax
        mov rcx, qword[mapping]
        mov rsi, qword[groups]
        mov rdx, qword[buckets]
        movq xmm0, qword[weak_state]
        mov qword[rbp - 160], rcx
        movq xmm1, rcx
        punpcklqdq xmm1, xmm0
        mov qword[rbp - 128], rdx
        movq xmm0, rdx
        mov qword[rbp - 80], rsi
        movq xmm2, rsi
        punpcklqdq xmm2, xmm0
        mov rcx, qword[comdats]
        mov qword[rbp - 48], rcx
        test rcx, rcx
        setne sil
        mov qword[rbp - 112], rax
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
        jne clink_LBB0_406
        mov rax, qword[parts]
        mov qword[rbp - 64], rax
        xor ecx, ecx
        lea rsi, [nparts]
        mov rax, qword[rbp - 120]
clink_LBB0_279:
        cmp rcx, rax
        je clink_LBB0_304
        imul rbx, rcx, 48
        inc rcx
        mov qword[rbp - 56], rcx
        cmp rcx, rax
        lea rdx, [mods]
        lea rax, [rbx + rdx + 76]
        mov rcx, rax
        cmove rcx, rsi
        mov r13d, dword[rcx]
        add rbx, rdx
        sub r13d, dword[rax - 48]
        xor r14d, r14d
clink_LBB0_281:
        mov edx, dword[rbx + 24]
        sub edx, r14d
        jbe clink_LBB0_303
        mov ecx, dword[rbx + 40]
        mov esi, ecx
        imul esi, r14d
        add rsi, qword[rbx]
        cmp rcx, 20
        jne clink_LBB0_284
        mov eax, dword[rsi + 12]
        jmp clink_LBB0_285
clink_LBB0_284:
        movzx edi, word[rsi + 12]
        lea eax, [rdi - 65536]
        cmp edi, 65534
        cmovb eax, edi
clink_LBB0_285:
        lea edi, [rcx - 1]
        movzx edi, byte[rdi + rsi]
        cmp edx, edi
        jbe clink_LBB0_406
        add r14d, edi
        inc r14d
        lea edx, [rax - 1]
        cmp edx, r13d
        jae clink_LBB0_281
        mov edx, dword[rbx + 28]
        imul r8, rdx, 88
        add r8, qword[rbp - 64]
        mov r9d, eax
        imul r9, r9, 88
        lea r12, [r8 + r9]
        test byte[r9 + r8 - 47], 16
        je clink_LBB0_281
        lea r8d, [rcx - 2]
        mov r8b, byte[rsi + r8]
        cmp r8b, 3
        jne clink_LBB0_299
        cmp dil, 1
        jne clink_LBB0_299
        movzx edi, byte[rsi + rcx + 14]
        test edi, edi
        je clink_LBB0_281
        cmp dil, 7
        ja clink_LBB0_406
        cmp dword[r12 - 44], 0
        jne clink_LBB0_406
        mov dword[r12 - 44], edi
        cmp edi, 5
        jne clink_LBB0_281
        movzx edi, word[rsi + rcx + 12]
        cmp rcx, 20
        jne clink_LBB0_296
        movzx ecx, word[rsi + rcx + 16]
        shl ecx, 16
        or ecx, edi
        mov edi, ecx
clink_LBB0_296:
        lea ecx, [rdi - 1]
        cmp ecx, r13d
        jae clink_LBB0_406
        cmp edi, eax
        je clink_LBB0_406
        lea eax, [rdx + rdi]
        dec eax
        mov dword[r12 - 40], eax
        jmp clink_LBB0_281
clink_LBB0_299:
        cmp r8b, 2
        jne clink_LBB0_281
        cmp qword[r12 - 64], 0
        jne clink_LBB0_281
        lea r15, [r12 - 52]
        mov rdi, rbx
        mov rdx, r15
        call input_name
        mov qword[r12 - 64], rax
        test rax, rax
        je clink_LBB0_406
        cmp dword[r15], 0
        jne clink_LBB0_281
        jmp clink_LBB0_406
clink_LBB0_303:
        mov rax, qword[rbp - 120]
        lea rsi, [nparts]
        mov rcx, qword[rbp - 56]
        jmp clink_LBB0_279
clink_LBB0_304:
        mov eax, dword[part_mask]
        mov dword[rbp - 56], eax
        xor edx, edx
clink_LBB0_305:
        mov eax, dword[nparts]
        cmp rdx, rax
        jae clink_LBB0_338
        imul rcx, rdx, 88
        mov rax, qword[rbp - 64]
        test byte[rax + rcx + 41], 16
        je clink_LBB0_337
        add rcx, qword[rbp - 64]
        mov eax, dword[rcx + 44]
        cmp eax, 5
        je clink_LBB0_337
        mov qword[rbp - 104], rcx
        mov qword[rbp - 88], rdx
        mov dword[rbp - 96], eax
        test eax, eax
        je clink_LBB0_406
        mov rax, qword[rbp - 104]
        mov rax, qword[rax + 24]
        mov qword[rbp - 136], rax
        test rax, rax
        je clink_LBB0_406
        mov rax, qword[rbp - 104]
        mov r15d, dword[rax + 36]
        mov rdi, qword[rbp - 136]
        mov esi, r15d
        call name_hash
        mov r12d, eax
clink_LBB0_311:
        mov ebx, r12d
        and ebx, dword[rbp - 56]
        mov rax, qword[rbp - 48]
        mov r14d, dword[rax + 4*rbx]
        test r14d, r14d
        je clink_LBB0_315
        lea eax, [r14 - 1]
        imul r13, rax, 88
        mov rax, qword[rbp - 64]
        cmp dword[rax + r13 + 36], r15d
        jne clink_LBB0_314
        add r13, qword[rbp - 64]
        mov rsi, qword[r13 + 24]
        mov rdi, qword[rbp - 136]
        mov edx, r15d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_317
clink_LBB0_314:
        inc r12d
        jmp clink_LBB0_311
clink_LBB0_315:
        mov rdx, qword[rbp - 88]
        lea eax, [rdx + 1]
clink_LBB0_316:
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 4*rbx], eax
        jmp clink_LBB0_337
clink_LBB0_317:
        cmp dword[rbp - 96], 1
        je clink_LBB0_406
        mov eax, dword[rbp - 96]
        cmp dword[r13 + 44], eax
        jne clink_LBB0_406
        mov eax, dword[rbp - 96]
        cmp eax, 7
        je clink_LBB0_335
        cmp eax, 4
        je clink_LBB0_324
        cmp eax, 6
        je clink_LBB0_333
        cmp eax, 3
        jne clink_LBB0_336
        mov rax, qword[rbp - 104]
        mov eax, dword[rax + 60]
        cmp eax, dword[r13 + 60]
        jne clink_LBB0_406
        jmp clink_LBB0_336
clink_LBB0_324:
        mov rax, qword[rbp - 104]
        mov edx, dword[rax + 60]
        cmp edx, dword[r13 + 60]
        jne clink_LBB0_406
        mov rax, qword[rbp - 104]
        mov ebx, dword[rax + 72]
        cmp ebx, dword[r13 + 72]
        jne clink_LBB0_406
        mov rax, qword[rbp - 104]
        mov rdi, qword[rax]
        test rdi, rdi
        setne al
        mov rsi, qword[r13]
        test rsi, rsi
        sete cl
        cmp al, cl
        je clink_LBB0_406
        test rdi, rdi
        je clink_LBB0_329
        call equal_bytes
        test eax, eax
        je clink_LBB0_406
clink_LBB0_329:
        imul rax, rbx, 10
        add rax, 10
        xor ecx, ecx
clink_LBB0_330:
        lea rdx, [rcx + 10]
        cmp rax, rdx
        je clink_LBB0_336
        mov rsi, qword[rbp - 104]
        mov rsi, qword[rsi + 8]
        and ecx, -2
        mov rdi, qword[r13 + 8]
        mov r8d, dword[rsi + rcx]
        cmp r8d, dword[rdi + rcx]
        jne clink_LBB0_406
        movzx esi, word[rsi + rcx + 8]
        cmp si, word[rdi + rcx + 8]
        mov rcx, rdx
        jne clink_LBB0_406
        jmp clink_LBB0_330
clink_LBB0_333:
        mov rax, qword[rbp - 104]
        mov eax, dword[rax + 60]
        cmp eax, dword[r13 + 60]
        jbe clink_LBB0_336
clink_LBB0_334:
        mov rdx, qword[rbp - 88]
        lea eax, [rdx + 1]
        mov dword[r13 + 52], eax
        jmp clink_LBB0_316
clink_LBB0_335:
        mov rax, qword[rbp - 104]
        mov eax, dword[rax + 56]
        cmp eax, dword[r13 + 56]
        ja clink_LBB0_334
clink_LBB0_336:
        mov rax, qword[rbp - 104]
        mov dword[rax + 52], r14d
        mov rdx, qword[rbp - 88]
clink_LBB0_337:
        inc rdx
        jmp clink_LBB0_305
clink_LBB0_338:
        xor ecx, ecx
        mov r8, qword[rbp - 64]
clink_LBB0_339:
        cmp rcx, rax
        je clink_LBB0_348
        imul rdx, rcx, 88
        add rdx, qword[rbp - 64]
        mov rsi, rdx
clink_LBB0_341:
        mov edi, dword[rsi + 84]
        cmp dword[rsi + 44], 5
        jne clink_LBB0_344
        test edi, edi
        jne clink_LBB0_344
        mov dword[rsi + 84], 1
        mov esi, dword[rsi + 48]
        imul rdi, rsi, 88
        lea rsi, [r8 + rdi]
        test byte[r8 + rdi + 41], 16
        jne clink_LBB0_341
        jmp clink_LBB0_406
clink_LBB0_344:
        cmp edi, 1
        je clink_LBB0_406
        jmp clink_LBB0_346
clink_LBB0_345:
        mov edi, dword[rsi + 52]
        mov dword[rdx + 52], edi
        mov dword[rdx + 84], 2
        mov edx, dword[rdx + 48]
        imul rdx, rdx, 88
        add rdx, qword[rbp - 64]
clink_LBB0_346:
        cmp dword[rdx + 84], 1
        je clink_LBB0_345
        inc rcx
        jmp clink_LBB0_339
clink_LBB0_348:
        mov ecx, dword[nsecs]
        mov qword[rbp - 48], rcx
        mov qword[rbp - 136], 0
clink_LBB0_349:
        mov eax, eax
        mov ecx, dword[rbp - 48]
        mov qword[rbp - 88], rcx
        cmp qword[rbp - 136], rax
        jae clink_LBB0_373
        imul rdx, qword[rbp - 136], 88
        mov rax, qword[rbp - 64]
        cmp dword[rax + rdx + 52], 0
        je clink_LBB0_352
        mov rax, qword[rbp - 48]
        mov dword[rbp - 88], eax
        jmp clink_LBB0_370
clink_LBB0_352:
        mov rcx, rdx
        add rcx, qword[rbp - 64]
        mov qword[rbp - 96], rcx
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
        mov qword[rbp - 192], rax
        mov dword[rbp - 144], edx
        bt edx, 12
        jb clink_LBB0_358
        mov rax, qword[rbp - 96]
        mov rdi, qword[rax + 16]
        mov r12d, dword[rax + 32]
        mov qword[rbp - 104], rdi
        mov esi, r12d
        call name_hash
        mov r15d, eax
clink_LBB0_354:
        mov eax, r15d
        and eax, dword[rbp - 56]
        mov rcx, qword[rbp - 112]
        mov r14d, dword[rcx + 4*rax]
        test r14d, r14d
        je clink_LBB0_359
        dec r14d
        imul r13, r14, 40
        mov rax, qword[rbp - 80]
        cmp dword[rax + r13 + 32], r12d
        jne clink_LBB0_357
        add r13, qword[rbp - 80]
        mov rbx, qword[r13 + 24]
        mov rdi, rbx
        mov rsi, qword[rbp - 104]
        mov edx, r12d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_371
clink_LBB0_357:
        inc r15d
        jmp clink_LBB0_354
clink_LBB0_358:
        imul r13, qword[rbp - 88], 40
        add r13, qword[rbp - 80]
        mov rax, qword[rbp - 96]
        mov rax, qword[rax + 16]
        mov qword[rbp - 104], rax
        jmp clink_LBB0_360
clink_LBB0_359:
        mov rcx, qword[rbp - 48]
        inc ecx
        mov rdx, qword[rbp - 112]
        mov dword[rdx + 4*rax], ecx
        imul r13, qword[rbp - 88], 40
        add r13, qword[rbp - 80]
clink_LBB0_360:
        mov rax, qword[rbp - 48]
        inc eax
        mov dword[rbp - 88], eax
        mov dword[nsecs], eax
        mov rbx, qword[rbp - 104]
        mov qword[r13 + 24], rbx
        mov rax, qword[rbp - 96]
        mov r12d, dword[rax + 32]
        mov dword[r13 + 32], r12d
        mov eax, dword[rbp - 144]
        mov dword[r13 + 4], eax
clink_LBB0_361:
        mov ecx, eax
        xor ecx, dword[rbp - 144]
        test cl, -32
        jne clink_LBB0_406
        mov rcx, qword[rbp - 96]
        mov r14d, dword[rcx + 72]
        mov r15d, dword[r13 + 16]
        mov ecx, 6710886
        sub ecx, r15d
        cmp r14d, ecx
        ja clink_LBB0_406
        mov ecx, eax
        shr ecx, 20
        and ecx, 15
        push 5
        pop rdx
        cmove ecx, edx
        or eax, dword[rbp - 144]
        and eax, -15728641
        mov rdx, qword[rbp - 152]
        cmp edx, ecx
        cmova ecx, edx
        shl ecx, 20
        or ecx, eax
        mov dword[r13 + 4], ecx
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 96]
        mov dword[rcx + 64], eax
        cmp r12d, 13
        jne clink_LBB0_367
        mov rdi, rbx
        lea rsi, [clink_L_str_36]
        push 13
        pop rdx
        call equal_bytes
        test eax, eax
        je clink_LBB0_367
        mov eax, dword[rbp - 144]
        and eax, 4224
        or r14d, eax
        jne clink_LBB0_406
        mov qword[addrsig], r13
        mov rax, qword[rbp - 96]
        mov eax, dword[rax + 60]
        add dword[r13], eax
        jmp clink_LBB0_370
clink_LBB0_367:
        mov eax, dword[r13]
        mov rcx, qword[rbp - 192]
        add eax, ecx
        dec eax
        neg ecx
        and ecx, eax
        mov rax, qword[rbp - 96]
        mov dword[rax + 68], ecx
        js clink_LBB0_406
        mov rdx, rcx
        mov rax, qword[rbp - 96]
        mov eax, dword[rax + 60]
        xor ecx, 2147483647
        cmp eax, ecx
        ja clink_LBB0_406
        add eax, edx
        mov dword[r13], eax
        add r15d, r14d
        mov dword[r13 + 16], r15d
clink_LBB0_370:
        inc qword[rbp - 136]
        mov eax, dword[nparts]
        mov ecx, dword[rbp - 88]
        mov qword[rbp - 48], rcx
        jmp clink_LBB0_349
clink_LBB0_371:
        cmp r14d, dword[rbp - 48]
        je clink_LBB0_360
        mov eax, dword[r13 + 4]
        mov rcx, qword[rbp - 48]
        mov dword[rbp - 88], ecx
        mov qword[rbp - 48], r14
        jmp clink_LBB0_361
clink_LBB0_373:
        cmp dword[rbp - 48], 65280
        jb clink_LBB0_375
        mov byte[out_stride], 1
        jmp clink_LBB0_376
clink_LBB0_375:
        cmp byte[out_stride], 1
        jne clink_LBB0_377
clink_LBB0_376:
        push 8
        pop r14
        mov r12, qword[rbp - 48]
        imul ebx, r12d, 40
        add ebx, 56
        mov dword[out_used], ebx
        mov r15, qword[result]
        mov dword[r15 + 2], 196607
        movzx eax, word[machine]
        mov word[r15 + 6], ax
        lea rdi, [r15 + 12]
        lea rsi, [big_uuid]
        push 16
        pop rdx
        call copy_bytes
        mov qword[rbp - 56], r15
        mov dword[r15 + 44], r12d
        push 56
        pop r9
        mov al, 1
        mov dword[rbp - 136], eax
        jmp clink_LBB0_378
clink_LBB0_377:
        mov rdx, qword[rbp - 48]
        imul ebx, edx, 40
        add ebx, 20
        mov dword[out_used], ebx
        mov rcx, qword[result]
        mov eax, dword[machine]
        mov byte[rcx], al
        mov byte[rcx + 1], ah
        mov byte[rcx + 2], dl
        mov qword[rbp - 56], rcx
        mov byte[rcx + 3], dh
        push 4
        pop r14
        push 20
        pop r9
        mov dword[rbp - 136], 0
clink_LBB0_378:
        mov edx, dword[nparts]
        mov rax, qword[rbp - 64]
        add rax, 56
        xor ecx, ecx
        mov rdi, qword[rbp - 56]
clink_LBB0_379:
        mov esi, edx
        cmp rcx, rsi
        jae clink_LBB0_384
        cmp dword[rax - 4], 0
        jne clink_LBB0_383
        mov esi, dword[rax]
        cmp esi, dword[rdi + r14]
        jbe clink_LBB0_383
        mov rdx, qword[rbp - 56]
        mov dword[rdx + r14], esi
        mov edx, dword[nparts]
clink_LBB0_383:
        inc rcx
        add rax, 88
        jmp clink_LBB0_379
clink_LBB0_384:
        mov rax, qword[rbp - 56]
        lea r12, [rax + r9]
        mov rax, qword[addrsig]
        mov qword[rbp - 48], rax
        imul rdx, qword[rbp - 88], 40
        xor ecx, ecx
        mov r11d, 65535
        mov rsi, qword[rbp - 56]
clink_LBB0_385:
        cmp rdx, rcx
        je clink_LBB0_400
        mov rax, qword[rbp - 80]
        mov edi, dword[rax + rcx]
        test edi, edi
        je clink_LBB0_390
        mov rax, qword[rbp - 80]
        test byte[rax + rcx + 4], -128
        jne clink_LBB0_390
        mov rax, qword[rbp - 80]
        add rax, rcx
        cmp rax, qword[rbp - 48]
        lea r8d, [rdi + 2*rdi]
        cmovne r8d, edi
        mov eax, 67108864
        sub eax, ebx
        cmp r8d, eax
        ja clink_LBB0_405
        add r8d, ebx
        mov dword[out_used], r8d
        mov rax, qword[rbp - 80]
        mov dword[rax + rcx + 8], ebx
        test ebx, ebx
        je clink_LBB0_406
        jmp clink_LBB0_391
clink_LBB0_390:
        mov r8d, ebx
clink_LBB0_391:
        mov rax, qword[rbp - 80]
        mov eax, dword[rax + rcx + 16]
        test eax, eax
        je clink_LBB0_396
        cmp eax, 65536
        mov r10d, eax
        sbb r10d, -1
        imul ebx, r10d, 10
        mov r10d, 67108864
        sub r10d, r8d
        cmp ebx, r10d
        ja clink_LBB0_404
        add ebx, r8d
        mov dword[out_used], ebx
        mov r10, qword[rbp - 80]
        mov dword[r10 + rcx + 12], r8d
        test r8d, r8d
        je clink_LBB0_406
        cmp eax, 65536
        jb clink_LBB0_397
        mov r10, qword[rbp - 80]
        or byte[r10 + rcx + 7], 1
        mov edi, r8d
        inc eax
        mov byte[rsi + rdi], al
        mov byte[rsi + rdi + 1], ah
        mov r8d, eax
        shr r8d, 16
        mov byte[rsi + rdi + 2], r8b
        shr eax, 24
        mov byte[rsi + rdi + 3], al
        mov edi, dword[r10 + rcx]
        jmp clink_LBB0_397
clink_LBB0_396:
        mov ebx, r8d
clink_LBB0_397:
        mov eax, ecx
        and eax, -8
        mov dword[r12 + rax + 16], edi
        mov r8, qword[rbp - 80]
        mov edi, dword[r8 + rcx + 8]
        mov dword[r12 + rax + 20], edi
        mov edi, dword[r8 + rcx + 12]
        mov dword[r12 + rax + 24], edi
        mov edi, dword[r8 + rcx + 16]
        cmp edi, r11d
        cmovae edi, r11d
        mov word[r12 + rax + 32], di
        mov edi, dword[r8 + rcx + 4]
        bt edi, 24
        jae clink_LBB0_399
        mov r8, qword[rbp - 80]
        add dword[r8 + rcx + 12], 10
clink_LBB0_399:
        mov dword[r12 + rax + 36], edi
        add rcx, 40
        jmp clink_LBB0_385
clink_LBB0_400:
        mov rsi, qword[rbp - 56]
        lea rax, [rsi + 8]
        lea rcx, [rsi + 48]
        mov edx, dword[rbp - 136]
        test dl, dl
        cmovne rax, rcx
        mov dword[rax], ebx
        mov eax, ebx
        mov qword[rbp - 216], rax
        add rax, rsi
        mov qword[rbp - 104], rax
        mov qword[symtab], rax
        movzx eax, dl
        mov qword[rbp - 176], rax
        lea ecx, [2*rax + 18]
        mov eax, dword[nmap]
        mov dword[rbp - 112], ecx
        imul eax, ecx
        mov ecx, 67108864
        sub ecx, ebx
        cmp eax, ecx
        ja clink_LBB0_406
        add eax, ebx
        mov dword[out_used], eax
        test ebx, ebx
        je clink_LBB0_406
        lea ecx, [rax - 67108861]
        cmp ecx, 3
        ja clink_LBB0_407
        and dword[str_start], 0
        jmp clink_LBB0_406
clink_LBB0_404:
        mov rax, qword[rbp - 80]
        and dword[rax + rcx + 12], 0
        jmp clink_LBB0_406
clink_LBB0_405:
        mov rax, qword[rbp - 80]
        and dword[rax + rcx + 8], 0
clink_LBB0_406:
        lea rdi, [clink_L_str_13]
        jmp clink_LBB0_274
clink_LBB0_407:
        lea ecx, [rax + 4]
        mov dword[out_used], ecx
        mov dword[str_start], eax
        test eax, eax
        je clink_LBB0_406
        mov rax, qword[rbp - 56]
        lea r14, [r9 + rax]
        inc r14
        xor r15d, r15d
        xor r13d, r13d
clink_LBB0_409:
        cmp r13, qword[rbp - 88]
        je clink_LBB0_420
        imul rax, r13, 40
        mov ebx, eax
        add rbx, r12
        mov rcx, qword[rbp - 80]
        mov edx, dword[rcx + rax + 32]
        mov rsi, qword[rcx + rax + 24]
        cmp edx, 8
        ja clink_LBB0_413
        mov rdi, rbx
        call copy_bytes
clink_LBB0_412:
        inc r13
        add r15d, 5
        jmp clink_LBB0_409
clink_LBB0_413:
        mov rdi, rsi
        mov esi, edx
        call add_string
        lea ecx, [rax - 1]
        cmp ecx, 9999998
        ja clink_LBB0_406
        lea ecx, [8*r15]
        add rcx, r14
        xor edi, edi
clink_LBB0_415:
        mov esi, edi
        test eax, eax
        je clink_LBB0_417
        xor edx, edx
        push 10
        pop r8
        div r8d
        or dl, 48
        inc edi
        mov byte[rbp + rsi - 320], dl
        jmp clink_LBB0_415
clink_LBB0_417:
        mov byte[rbx], 47
        mov rax, rsi
clink_LBB0_418:
        sub rax, 1
        jb clink_LBB0_412
        mov dl, byte[rbp + rsi - 321]
        mov byte[rcx], dl
        inc rcx
        mov rsi, rax
        jmp clink_LBB0_418
clink_LBB0_420:
        mov eax, dword[symbol_mask]
        mov dword[rbp - 96], eax
        mov rax, qword[rbp - 176]
        add eax, eax
        lea rcx, [rax + 18]
        mov qword[rbp - 328], rcx
        lea rcx, [rax + 16]
        mov qword[rbp - 336], rcx
        or rax, 17
        mov qword[rbp - 176], rax
        mov eax, dword[nsym]
        mov qword[rbp - 224], rax
        mov dword[rbp - 228], 0
clink_LBB0_421:
        cmp dword[rbp - 228], 4
        je clink_LBB0_508
        mov qword[rbp - 240], 0
clink_LBB0_423:
        mov rax, qword[rbp - 240]
        cmp rax, qword[rbp - 120]
        je clink_LBB0_507
        mov rcx, qword[rbp - 240]
        imul rdi, rcx, 48
        inc rcx
        mov qword[rbp - 240], rcx
        cmp rcx, qword[rbp - 120]
        lea rdx, [mods]
        lea rax, [rdi + rdx + 76]
        mov rcx, rax
        lea rsi, [nparts]
        cmove rcx, rsi
        mov ecx, dword[rcx]
        add rdi, rdx
        mov qword[rbp - 192], rdi
        sub ecx, dword[rax - 48]
        mov dword[rbp - 196], ecx
        mov ecx, dword[rax - 36]
        lea eax, [rcx - 1]
        mov qword[rbp - 360], rax
        mov qword[rbp - 248], rcx
        lea eax, [rcx - 2]
        mov qword[rbp - 352], rax
        mov qword[rbp - 144], 0
clink_LBB0_425:
        mov rax, qword[rbp - 192]
        mov eax, dword[rax + 24]
        mov ecx, eax
        sub ecx, dword[rbp - 144]
        jbe clink_LBB0_423
        mov rsi, qword[rbp - 144]
        mov rdi, qword[rbp - 248]
        imul esi, edi
        mov rdx, qword[rbp - 192]
        add rsi, qword[rdx]
        cmp rdi, 20
        jne clink_LBB0_428
        mov edx, dword[rsi + 12]
        mov qword[rbp - 88], rdx
        jmp clink_LBB0_429
clink_LBB0_428:
        movzx edx, word[rsi + 12]
        lea edi, [rdx - 65536]
        cmp edx, 65534
        cmovb edi, edx
        mov qword[rbp - 88], rdi
clink_LBB0_429:
        mov rdx, qword[rbp - 360]
        movzx edi, byte[rdx + rsi]
        mov qword[rbp - 152], rdi
        cmp ecx, edi
        jbe clink_LBB0_406
        mov rdx, qword[rbp - 88]
        cmp edx, dword[rbp - 196]
        seta cl
        cmp edx, -2
        setb dl
        test cl, dl
        jne clink_LBB0_406
        mov rcx, qword[rbp - 248]
        add rcx, rsi
        mov qword[rbp - 208], rcx
        mov rcx, qword[rbp - 352]
        mov dl, byte[rcx + rsi]
        mov ecx, dword[rsi + 8]
        mov dword[rbp - 168], ecx
        mov byte[rbp - 68], dl
        cmp dl, 105
        jne clink_LBB0_437
        cmp dword[rbp - 152], 1
        jne clink_LBB0_406
        cmp dword[rbp - 88], 0
        jne clink_LBB0_406
        cmp dword[rbp - 168], 0
        jne clink_LBB0_406
        mov rcx, qword[rbp - 208]
        cmp dword[rcx], eax
        jae clink_LBB0_406
        mov rax, qword[rbp - 208]
        mov ecx, dword[rax + 4]
        add ecx, -5
        mov qword[rbp - 88], 0
        mov dword[rbp - 232], 0
        mov dword[rbp - 168], 0
        push 2
        pop rax
        cmp ecx, -4
        jb clink_LBB0_406
        jmp clink_LBB0_455
clink_LBB0_437:
        cmp dword[rbp - 152], 0
        je clink_LBB0_445
        cmp byte[rbp - 68], 103
        je clink_LBB0_445
        cmp dword[rbp - 152], 1
        jne clink_LBB0_406
        mov rax, qword[rbp - 88]
        dec eax
        cmp eax, dword[rbp - 196]
        jae clink_LBB0_406
        cmp byte[rbp - 68], 3
        je clink_LBB0_446
        cmp byte[rbp - 68], 2
        jne clink_LBB0_406
        mov rcx, qword[rbp - 208]
        movzx ecx, word[rcx - 4]
        and ecx, 48
        cmp cx, 32
        jne clink_LBB0_406
        mov rcx, qword[rbp - 208]
        cmp dword[rcx + 8], 0
        jne clink_LBB0_406
        jmp clink_LBB0_446
clink_LBB0_445:
        mov rax, qword[rbp - 88]
        dec eax
clink_LBB0_446:
        cmp eax, dword[rbp - 196]
        setb cl
        mov dword[rbp - 232], ecx
        jae clink_LBB0_451
        mov rcx, qword[rbp - 192]
        add eax, dword[rcx + 28]
        imul rax, rax, 88
        mov rcx, qword[rbp - 64]
        mov ecx, dword[rcx + rax + 52]
        test ecx, ecx
        je clink_LBB0_449
        cmp byte[rbp - 68], 2
        jne clink_LBB0_506
clink_LBB0_449:
        xor eax, eax
        test ecx, ecx
        je clink_LBB0_454
        mov qword[rbp - 88], 0
        mov dword[rbp - 168], 0
clink_LBB0_451:
        xor eax, eax
        cmp byte[rbp - 68], 2
        jne clink_LBB0_455
        cmp dword[rbp - 88], 0
        jne clink_LBB0_455
        xor eax, eax
        cmp dword[rbp - 168], 0
        sete al
        lea eax, [2*rax + 1]
        mov qword[rbp - 88], 0
        jmp clink_LBB0_455
clink_LBB0_454:
        mov dword[rbp - 232], 0
clink_LBB0_455:
        cmp dword[rbp - 228], eax
        jne clink_LBB0_506
        mov rdi, qword[rbp - 192]
        lea rdx, [rbp - 320]
        call input_name
        test rax, rax
        je clink_LBB0_406
        cmp dword[rbp - 320], 0
        je clink_LBB0_406
        mov rdi, rax
        lea rsi, [rbp - 320]
        call external_name
        mov rbx, rax
        mov cl, byte[rbp - 68]
        cmp cl, 3
        sete al
        cmp cl, 6
        sete cl
        or cl, al
        cmp cl, 1
        jne clink_LBB0_467
        cmp byte[rbp - 152], 0
        jne clink_LBB0_467
        cmp dword[rbp - 88], 0
        je clink_LBB0_467
        mov rax, qword[rbp - 88]
        cmp eax, dword[rbp - 196]
        ja clink_LBB0_467
        mov r14d, dword[rbp - 320]
        xor eax, eax
clink_LBB0_463:
        cmp r14, rax
        je clink_LBB0_465
        cmp byte[rbx + rax], 64
        lea rax, [rax + 1]
        jne clink_LBB0_463
        jmp clink_LBB0_467
clink_LBB0_465:
        mov rax, qword[rbp - 192]
        mov rdi, qword[rax + 16]
        mov qword[rbp - 344], rdi
        call length
        mov r15d, eax
        lea r13d, [r15 + r14]
        inc r13d
        cmp r13d, 4095
        ja clink_LBB0_406
        lea eax, [r14 + 1]
        mov dword[rbp - 260], eax
        lea rdi, [add_symbols.local]
        mov rsi, rbx
        mov edx, r14d
        call copy_bytes
        lea rbx, [add_symbols.local]
        mov byte[r14 + rbx], 64
        mov edi, dword[rbp - 260]
        add rdi, rbx
        mov rsi, qword[rbp - 344]
        mov edx, r15d
        call copy_bytes
        mov dword[rbp - 320], r13d
clink_LBB0_467:
        movzx eax, byte[rbp - 68]
        cmp eax, 105
        je clink_LBB0_469
        mov r13, qword[rbp - 224]
        cmp eax, 2
        jne clink_LBB0_475
clink_LBB0_469:
        mov r15d, dword[rbp - 320]
        mov rdi, rbx
        mov esi, r15d
        call name_hash
        mov r14d, eax
clink_LBB0_470:
        mov eax, r14d
        and eax, dword[rbp - 96]
        mov rcx, qword[rbp - 128]
        mov r13d, dword[rcx + 4*rax]
        test r13d, r13d
        je clink_LBB0_474
        dec r13d
        mov edi, r13d
        imul edi, dword[rbp - 112]
        add rdi, qword[rbp - 104]
        lea rsi, [rbp - 400]
        call sym_name
        cmp dword[rbp - 400], r15d
        jne clink_LBB0_473
        mov rdi, rbx
        mov rsi, rax
        mov edx, r15d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_475
clink_LBB0_473:
        inc r14d
        jmp clink_LBB0_470
clink_LBB0_474:
        mov r13, qword[rbp - 224]
        lea ecx, [r13 + 1]
        mov rdx, qword[rbp - 128]
        mov dword[rdx + 4*rax], ecx
clink_LBB0_475:
        lea eax, [r13 + 1]
        mov rcx, qword[rbp - 192]
        mov ecx, dword[rcx + 32]
        add ecx, dword[rbp - 144]
        mov rdx, qword[rbp - 160]
        mov dword[rdx + 4*rcx], eax
        mov r15d, r13d
        imul r15d, dword[rbp - 112]
        add r15, qword[rbp - 104]
        cmp r13d, dword[rbp - 224]
        jne clink_LBB0_480
        cmp byte[rbp - 232], 0
        mov r14, qword[rbp - 152]
        mov eax, 0
        cmovne r14d, eax
        mov rax, qword[rbp - 224]
        lea eax, [rax + r14 + 1]
        mov qword[rbp - 224], rax
        mov dword[nsym], eax
        mov esi, dword[rbp - 320]
        cmp rsi, 8
        ja clink_LBB0_484
        xor eax, eax
clink_LBB0_478:
        cmp rsi, rax
        je clink_LBB0_486
        mov cl, byte[rbx + rax]
        mov byte[r15 + rax], cl
        inc rax
        jmp clink_LBB0_478
clink_LBB0_480:
        cmp byte[rbp - 68], 105
        je clink_LBB0_506
        cmp dword[rbp - 88], 0
        jne clink_LBB0_539
        cmp byte[rbp - 136], 0
        je clink_LBB0_500
        mov eax, dword[r15 + 12]
        jmp clink_LBB0_501
clink_LBB0_484:
        mov rdi, rbx
        call add_string
        test eax, eax
        je clink_LBB0_406
        mov dword[r15 + 4], eax
clink_LBB0_486:
        mov eax, dword[rbp - 168]
        mov dword[r15 + 8], eax
        mov rdi, r15
        mov rsi, qword[rbp - 88]
        call set_section
        mov rcx, qword[rbp - 328]
        lea rbx, [r15 + rcx]
        mov rax, qword[rbp - 208]
        movzx eax, word[rax - 4]
        mov word[r15 + rcx - 4], ax
        mov rax, qword[rbp - 336]
        mov cl, byte[rbp - 68]
        mov byte[r15 + rax], cl
        mov rax, qword[rbp - 176]
        mov byte[r15 + rax], r14b
        test r14d, r14d
        je clink_LBB0_488
        mov edx, r14d
        imul edx, dword[rbp - 248]
        mov rdi, rbx
        mov rsi, qword[rbp - 208]
        call copy_bytes
clink_LBB0_488:
        mov rcx, qword[rbp - 88]
        cmp ecx, dword[rbp - 196]
        seta al
        test ecx, ecx
        sete cl
        or cl, al
        jne clink_LBB0_506
        mov rax, qword[rbp - 192]
        mov eax, dword[rax + 28]
        imul r13, rax, 88
        add r13, qword[rbp - 64]
        mov eax, dword[rbp - 88]
        imul rax, rax, 88
        mov ecx, dword[rbp - 168]
        cmp ecx, dword[rax + r13 - 28]
        ja clink_LBB0_406
        add r13, rax
        mov esi, dword[r13 - 24]
        imul rax, rsi, 40
        add rax, qword[rbp - 80]
        cmp rax, qword[rbp - 48]
        jne clink_LBB0_494
        cmp byte[rbp - 68], 3
        jne clink_LBB0_406
        cmp dword[rbp - 168], 0
        jne clink_LBB0_406
        test r14d, r14d
        je clink_LBB0_406
clink_LBB0_494:
        inc esi
        mov rdi, r15
        call set_section
        mov eax, dword[rbp - 168]
        add eax, dword[r13 - 20]
        mov dword[r15 + 8], eax
        cmp byte[rbp - 68], 3
        jne clink_LBB0_506
        test r14d, r14d
        je clink_LBB0_506
        mov eax, dword[r13 - 24]
        imul rax, rax, 40
        mov rdx, qword[rbp - 80]
        mov ecx, dword[rdx + rax]
        mov dword[rbx], ecx
        mov eax, dword[rdx + rax + 16]
        mov ecx, 65535
        cmp eax, ecx
        cmovae eax, ecx
        mov word[rbx + 4], ax
        mov eax, dword[r13 - 44]
        test eax, eax
        jne clink_LBB0_498
        and dword[rbx + 8], 0
        mov eax, dword[r13 - 44]
clink_LBB0_498:
        cmp eax, 5
        jne clink_LBB0_504
        mov eax, dword[r13 - 40]
        imul rax, rax, 88
        mov rcx, qword[rbp - 64]
        lea r13, [rcx + rax]
        add r13, 64
        jmp clink_LBB0_505
clink_LBB0_500:
        movzx eax, word[r15 + 12]
        cmp eax, 65533
        ja clink_LBB0_506
clink_LBB0_501:
        test eax, eax
        jne clink_LBB0_506
        mov eax, dword[rbp - 168]
        cmp eax, dword[r15 + 8]
        jbe clink_LBB0_506
        mov eax, dword[rbp - 168]
        mov dword[r15 + 8], eax
        jmp clink_LBB0_506
clink_LBB0_504:
        add r13, -24
clink_LBB0_505:
        mov eax, dword[r13]
        inc eax
        mov byte[rbx + 12], al
        mov byte[rbx + 13], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rbx + 16], cl
        shr eax, 24
        mov byte[rbx + 17], al
clink_LBB0_506:
        mov rax, qword[rbp - 144]
        mov rcx, qword[rbp - 152]
        add eax, ecx
        inc eax
        mov qword[rbp - 144], rax
        jmp clink_LBB0_425
clink_LBB0_507:
        inc dword[rbp - 228]
        jmp clink_LBB0_421
clink_LBB0_508:
        mov rdi, qword[mapping]
        mov eax, dword[rbp - 112]
        mov rcx, qword[weak_state]
        mov qword[rbp - 64], rcx
        mov rcx, qword[parts]
        mov qword[rbp - 128], rcx
        mov rcx, qword[rbp - 56]
        add rcx, rax
        mov rdx, qword[rbp - 216]
        add rcx, rdx
        add rcx, 3
        mov qword[rbp - 160], rcx
        mov qword[rbp - 80], 0
clink_LBB0_509:
        mov rcx, qword[rbp - 80]
        cmp rcx, qword[rbp - 120]
        je clink_LBB0_540
        imul rsi, qword[rbp - 80], 48
        lea rcx, [mods]
        add rsi, rcx
        xor r9d, r9d
clink_LBB0_511:
        cmp r9d, dword[rsi + 24]
        jae clink_LBB0_538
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
        je clink_LBB0_511
        test dl, dl
        je clink_LBB0_511
        lea edx, [r14 - 2]
        movzx edx, byte[rdx + rbx]
        cmp edx, 105
        je clink_LBB0_516
        cmp edx, 2
        jne clink_LBB0_511
clink_LBB0_516:
        add r10, rbx
        lea r15d, [rcx - 1]
        mov r11d, r15d
        imul r11d, dword[rbp - 112]
        mov r8, qword[rbp - 104]
        add r8, r11
        cmp edx, 2
        jne clink_LBB0_521
        cmp byte[r8 + rax - 2], 2
        jne clink_LBB0_511
        cmp byte[r8 + rax - 1], 0
        je clink_LBB0_511
        cmp r14d, 20
        jne clink_LBB0_529
        mov ecx, dword[rbx + 12]
        jmp clink_LBB0_530
clink_LBB0_521:
        add r13d, dword[r10]
        mov r11d, dword[rdi + 4*r13]
        test r11d, r11d
        je clink_LBB0_406
        cmp r11d, ecx
        je clink_LBB0_406
        mov rcx, qword[rbp - 336]
        cmp byte[r8 + rcx], 105
        jne clink_LBB0_511
        mov ecx, r15d
        mov rdx, qword[rbp - 64]
        cmp byte[rdx + rcx], 0
        je clink_LBB0_527
        mov edx, dword[r8 + rax]
        dec r11d
        cmp edx, r11d
        jne clink_LBB0_406
        mov r11d, dword[r8 + rax + 4]
        cmp r11d, dword[r10 + 4]
        jne clink_LBB0_406
        jmp clink_LBB0_528
clink_LBB0_527:
        dec r11d
        mov edx, r11d
clink_LBB0_528:
        mov dword[r8 + rax], edx
        mov rdx, qword[rbp - 64]
        mov byte[rdx + rcx], 1
        jmp clink_LBB0_511
clink_LBB0_529:
        movzx edx, word[rbx + 12]
        lea ecx, [rdx - 65536]
        cmp edx, 65534
        cmovb ecx, edx
clink_LBB0_530:
        mov edx, dword[rsi + 28]
        add ecx, edx
        dec ecx
        imul rcx, rcx, 88
        mov rdx, qword[rbp - 128]
        cmp dword[rdx + rcx + 52], 0
        jne clink_LBB0_511
        add r11, qword[rbp - 160]
        xor ecx, ecx
clink_LBB0_532:
        cmp rcx, 12
        ja clink_LBB0_511
        mov edx, dword[r10 + rcx]
        test edx, edx
        je clink_LBB0_537
        cmp edx, dword[rsi + 24]
        jae clink_LBB0_406
        add edx, dword[rsi + 32]
        mov edx, dword[rdi + 4*rdx]
        test edx, edx
        je clink_LBB0_406
        dec edx
        mov dword[r11 + rcx - 3], edx
clink_LBB0_537:
        add rcx, 12
        jmp clink_LBB0_532
clink_LBB0_538:
        inc qword[rbp - 80]
        jmp clink_LBB0_509
clink_LBB0_539:
        lea rdi, [clink_L_str_37]
        call print
        mov esi, dword[rbp - 320]
        mov rdi, rbx
        call print_name
        lea rdi, [clink_L_str_12]
        call print
        jmp clink_LBB0_406
clink_LBB0_540:
        xor ecx, ecx
clink_LBB0_541:
        cmp ecx, dword[rbp - 224]
        jae clink_LBB0_557
        mov edx, ecx
clink_LBB0_543:
        mov edx, edx
        mov rsi, qword[rbp - 64]
        movzx r8d, byte[rsi + rdx]
        cmp r8d, 1
        jne clink_LBB0_545
        mov rsi, qword[rbp - 64]
        mov byte[rsi + rdx], 2
        inc edx
        imul edx, dword[rbp - 112]
        mov rsi, qword[rbp - 104]
        mov edx, dword[rsi + rdx]
        jmp clink_LBB0_543
clink_LBB0_545:
        cmp r8d, 2
        je clink_LBB0_406
        mov sil, 4
        cmp r8b, 4
        je clink_LBB0_553
        mov r8d, edx
        imul r8d, dword[rbp - 112]
        add r8, qword[rbp - 104]
        mov sil, 3
        cmp byte[r8 + rax - 2], 2
        jne clink_LBB0_553
        cmp byte[rbp - 136], 0
        je clink_LBB0_550
        mov r9d, dword[r8 + 12]
        jmp clink_LBB0_551
clink_LBB0_550:
        movzx r9d, word[r8 + 12]
        cmp r9d, 65533
        ja clink_LBB0_553
clink_LBB0_551:
        test r9d, r9d
        jne clink_LBB0_553
        cmp dword[r8 + 8], 1
        mov esi, 0
        adc sil, 3
clink_LBB0_553:
        mov r8, qword[rbp - 64]
        mov byte[r8 + rdx], sil
        mov edx, ecx
clink_LBB0_554:
        mov edx, edx
        mov r8, qword[rbp - 64]
        cmp byte[r8 + rdx], 2
        jne clink_LBB0_556
        mov r8, qword[rbp - 64]
        mov byte[r8 + rdx], sil
        inc edx
        imul edx, dword[rbp - 112]
        mov r8, qword[rbp - 104]
        mov edx, dword[r8 + rdx]
        jmp clink_LBB0_554
clink_LBB0_556:
        lea edx, [rcx + 1]
        imul edx, dword[rbp - 112]
        dec edx
        mov rsi, qword[rbp - 104]
        movzx edx, byte[rsi + rdx]
        add ecx, edx
        inc ecx
        jmp clink_LBB0_541
clink_LBB0_557:
        cmp qword[rbp - 48], 0
        je clink_LBB0_581
        mov r8, qword[rbp - 48]
        mov rsi, r8
        sub rsi, qword[groups]
        mov rax, rsi
        cqo
        push 40
        pop rcx
        idiv rcx
        mov ecx, dword[r8 + 8]
        mov r13, qword[rbp - 56]
        add r13, rcx
        xor r9d, r9d
        xor edx, edx
clink_LBB0_559:
        mov ecx, dword[nparts]
        cmp r9, rcx
        jae clink_LBB0_573
        imul r10, r9, 88
        mov rcx, qword[rbp - 128]
        cmp dword[rcx + r10 + 52], 0
        jne clink_LBB0_572
        add r10, qword[rbp - 128]
        cmp dword[r10 + 64], eax
        jne clink_LBB0_572
        xor r11d, r11d
clink_LBB0_563:
        mov ebx, dword[r10 + 60]
        cmp r11d, ebx
        jae clink_LBB0_572
        xor r8d, r8d
        xor ecx, ecx
clink_LBB0_565:
        cmp ebx, r11d
        je clink_LBB0_406
        cmp ecx, 21
        ja clink_LBB0_406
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
        js clink_LBB0_565
        cmp r8d, dword[r10 + 80]
        jae clink_LBB0_406
        add r8d, dword[r10 + 76]
        mov ecx, dword[rdi + 4*r8]
        test ecx, ecx
        je clink_LBB0_406
        dec ecx
        mov r8d, ecx
clink_LBB0_571:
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
        jae clink_LBB0_571
        jmp clink_LBB0_563
clink_LBB0_572:
        inc r9
        jmp clink_LBB0_559
clink_LBB0_573:
        mov rcx, qword[rbp - 48]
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
clink_LBB0_574:
        cmp r8d, dword[rbp - 224]
        jae clink_LBB0_581
        mov r9d, r8d
        imul r9d, dword[rbp - 112]
        add r9, qword[rbp - 104]
        cmp byte[rbp - 136], 0
        je clink_LBB0_577
        mov r10d, dword[r9 + 12]
        jmp clink_LBB0_578
clink_LBB0_577:
        movzx r11d, word[r9 + 12]
        lea r10d, [r11 - 65536]
        cmp r11d, 65534
        cmovb r10d, r11d
clink_LBB0_578:
        cmp r10d, eax
        jne clink_LBB0_580
        mov r10, qword[rbp - 328]
        mov byte[r9 + r10], dl
        mov byte[r9 + r10 + 1], cl
        mov byte[r9 + r10 + 2], sil
        mov byte[r9 + r10 + 3], dil
clink_LBB0_580:
        mov r10, qword[rbp - 176]
        movzx r9d, byte[r9 + r10]
        add r8d, r9d
        inc r8d
        jmp clink_LBB0_574
clink_LBB0_581:
        mov qword[rbp - 120], 0
        mov dword[rbp - 56], 0
clink_LBB0_582:
        mov eax, dword[nparts]
        cmp qword[rbp - 120], rax
        jae clink_LBB0_629
        mov rax, qword[parts]
        imul rcx, qword[rbp - 120], 88
        lea r13, [rax + rcx]
        mov ecx, dword[rax + rcx + 52]
        test rcx, rcx
        je clink_LBB0_591
        cmp dword[r13 + 44], 4
        jne clink_LBB0_628
        imul rcx, rcx, 88
        add rax, rcx
        mov edx, dword[r13 + 72]
        mov rcx, qword[mapping]
        imul rdx, rdx, 10
        add rdx, 10
        xor edi, edi
clink_LBB0_586:
        lea rsi, [rdi + 10]
        cmp rdx, rsi
        je clink_LBB0_628
        mov r8, qword[r13 + 8]
        and edi, -2
        mov r9d, dword[r8 + rdi + 4]
        cmp r9d, dword[r13 + 80]
        jae clink_LBB0_406
        mov r8, qword[rax - 80]
        mov r8d, dword[r8 + rdi + 4]
        cmp r8d, dword[rax - 8]
        jae clink_LBB0_406
        add r9d, dword[r13 + 76]
        mov r9d, dword[rcx + 4*r9]
        test r9d, r9d
        je clink_LBB0_406
        add r8d, dword[rax - 12]
        mov rdi, rsi
        cmp r9d, dword[rcx + 4*r8]
        jne clink_LBB0_406
        jmp clink_LBB0_586
clink_LBB0_591:
        mov eax, dword[r13 + 64]
        imul rax, rax, 40
        add rax, qword[groups]
        cmp rax, qword[addrsig]
        je clink_LBB0_628
        mov r15, rax
        mov rsi, qword[r13]
        test rsi, rsi
        je clink_LBB0_594
        mov eax, dword[r15 + 8]
        add rax, qword[result]
        mov edx, dword[r13 + 60]
        mov edi, dword[r13 + 68]
        add rdi, rax
        call copy_bytes
clink_LBB0_594:
        mov qword[rbp - 48], 0
        xor r14d, r14d
clink_LBB0_595:
        mov eax, dword[r13 + 72]
        cmp r14, rax
        jae clink_LBB0_628
        mov rcx, qword[r13 + 8]
        mov rdi, qword[rbp - 48]
        and edi, -2
        lea rsi, [rcx + rdi]
        mov edx, dword[rcx + rdi]
        mov eax, dword[rcx + rdi + 4]
        movzx ecx, word[rcx + rdi + 8]
        mov ebx, dword[r15 + 12]
        lea edi, [rbx + 10]
        add rbx, qword[result]
        mov dword[r15 + 12], edi
        test ecx, ecx
        je clink_LBB0_600
        mov edi, dword[machine]
        mov r8d, edi
        xor r8d, 34404
        mov r9d, ecx
        xor r9d, 15
        or r9d, r8d
        jne clink_LBB0_602
        test r14, r14
        je clink_LBB0_406
        cmp word[rsi - 2], 14
        jne clink_LBB0_406
clink_LBB0_600:
        mov rdi, rbx
        push 10
        pop rdx
        call copy_bytes
clink_LBB0_601:
        inc r14
        add qword[rbp - 48], 10
        jmp clink_LBB0_595
clink_LBB0_602:
        cmp edi, 332
        jne clink_LBB0_608
        cmp ecx, 20
        ja clink_LBB0_406
        mov esi, 591366
        bt esi, ecx
        jb clink_LBB0_611
        mov esi, 1185984
        bt esi, ecx
        jae clink_LBB0_613
        push 4
        jmp clink_LBB0_607
clink_LBB0_608:
        cmp cx, 16
        ja clink_LBB0_406
        push 8
        pop rsi
        cmp ecx, 1
        je clink_LBB0_614
        cmp ecx, 10
        jne clink_LBB0_612
clink_LBB0_611:
        push 2
clink_LBB0_607:
        pop rsi
        jmp clink_LBB0_614
clink_LBB0_612:
        xor esi, esi
        cmp ecx, 12
        setne sil
        lea esi, [rsi + 2*rsi]
        inc esi
        jmp clink_LBB0_614
clink_LBB0_613:
        mov esi, 303104
        bt esi, ecx
        push 1
        pop rsi
        jae clink_LBB0_406
clink_LBB0_614:
        mov r8d, dword[r13 + 60]
        sub r8d, edx
        jb clink_LBB0_406
        cmp esi, r8d
        ja clink_LBB0_406
        add edx, dword[r13 + 68]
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
        jne clink_LBB0_620
        cmp edi, 332
        jne clink_LBB0_620
        cmp eax, -1
        jne clink_LBB0_620
        or dword[rbx + 4], -1
        jmp clink_LBB0_601
clink_LBB0_620:
        cmp eax, dword[r13 + 80]
        jae clink_LBB0_406
        mov rcx, qword[mapping]
        add eax, dword[r13 + 76]
        mov r12d, dword[rcx + 4*rax]
        test r12d, r12d
        je clink_LBB0_406
        dec r12d
        cmp byte[strict], 1
        jne clink_LBB0_627
        mov ecx, r12d
        mov rax, qword[rbp - 64]
        mov qword[rbp - 80], rcx
        cmp byte[rax + rcx], 4
        jne clink_LBB0_627
        cmp dword[rbp - 56], 0
        jne clink_LBB0_626
        lea rdi, [clink_L_str_28]
        call print
clink_LBB0_626:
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
        mov qword[rbp - 64], rax
        mov rcx, qword[rbp - 80]
        mov byte[rax + rcx], 5
        push 1
        pop rax
        mov dword[rbp - 56], eax
clink_LBB0_627:
        mov dword[rbx + 4], r12d
        jmp clink_LBB0_601
clink_LBB0_628:
        inc qword[rbp - 120]
        jmp clink_LBB0_582
clink_LBB0_629:
        cmp dword[rbp - 56], 0
        jne clink_LBB0_406
        mov rsi, qword[result]
        lea rax, [rsi + 12]
        lea rcx, [rsi + 52]
        cmp byte[rbp - 136], 0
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
        jae clink_LBB0_632
        add rsi, rax
        movzx eax, byte[out_stride]
        lea r15d, [2*rax + 18]
        imul edi, r15d
        add rdi, qword[symtab]
        call copy_bytes
        imul r14d, r15d
        add r14d, ebx
        mov dword[out_used], r14d
clink_LBB0_632:
        cmp byte[verbose], 1
        jne clink_LBB0_634
        cmp dword[machine], 332
        lea rax, [clink_L_str_29]
        lea rdi, [clink_L_str_30]
        cmove rdi, rax
        call print
        lea rax, [clink_L_str_31]
        lea rdi, [clink_L_str_32]
        cmp byte[rbp - 136], 0
        cmovne rdi, rax
        call print
        mov edi, dword[nsecs]
        call print_num
        lea rdi, [clink_L_str_33]
        call print
        mov edi, dword[nsym]
        call print_num
        lea rdi, [clink_L_str_34]
        call print
        mov edi, dword[out_used]
        call print_num
        lea rdi, [clink_L_str_35]
        call print
clink_LBB0_634:
        xor r15d, r15d
        push 6
        pop rdi
        mov rsi, qword[rbp - 256]
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
        test rax, rax
        jne clink_LBB0_640
        mov r12d, 16384
        push 7
        pop rbx
clink_LBB0_636:
        mov r14d, dword[out_used]
        sub r14d, r15d
        jbe clink_LBB0_638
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
        je clink_LBB0_636
        jmp clink_LBB0_639
clink_LBB0_638:
        push 8
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
        test rax, rax
        je clink_LBB0_641
clink_LBB0_639:
        push 9
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
clink_LBB0_640:
        lea rdi, [clink_L_str_14]
        jmp clink_LBB0_274
clink_LBB0_641:
        cmp byte[verbose], 1
        jne clink_LBB0_61
        lea rdi, [clink_L_str_15]
        call print
        mov rdi, qword[rbp - 256]
        call print
        lea rdi, [clink_L_str_12]
        call print
        jmp clink_LBB0_61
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
        mov r13d, ecx
        mov r14, rdx
        mov rbx, rsi
        mov r15, rdi
        mov rsi, rdx
        mov edx, ecx
        call module_header
        mov r12d, eax
        xor eax, eax
        test r12d, r12d
        je clink_LBB9_38
        mov ecx, 262144
        sub ecx, dword[nparts]
        cmp r12d, ecx
        ja clink_LBB9_38
        mov qword[rbp - 56], r13
        mov ecx, dword[r15 + 24]
        mov r13d, dword[nmap]
        mov edx, 1048576
        sub edx, r13d
        cmp ecx, edx
        ja clink_LBB9_38
        mov dword[rbp - 76], ecx
        mov eax, dword[r15 + 40]
        cmp eax, 20
        push 56
        pop rcx
        push 20
        pop rdi
        cmove edi, ecx
        mov r8d, dword[r15]
        imul esi, r12d, 40
        lea rcx, [r14 + 6]
        xor edx, edx
        cmp eax, 20
        sete dl
        mov eax, dword[r14 + 4*rdx + 4]
        mov dword[rbp - 100], eax
        mov qword[r15 + 16], rbx
        cmovne rcx, r14
        movzx eax, word[rcx]
        mov dword[machine], eax
        jne clink_LBB9_5
        mov byte[out_stride], 1
clink_LBB9_5:
        add esi, edi
        sub r8d, r14d
        mov rax, qword[rbp - 56]
        add eax, 7
        shr eax, 3
        mov rcx, qword[regions]
        xor edx, edx
clink_LBB9_6:
        cmp rax, rdx
        je clink_LBB9_7
        mov byte[rcx + rdx], 0
        inc rdx
        jmp clink_LBB9_6
clink_LBB9_7:
        mov dword[rbp - 96], r8d
        mov dword[rbp - 88], edi
        mov rbx, qword[rbp - 56]
        mov edi, ebx
        mov edx, esi
        xor esi, esi
        mov dword[rbp - 72], edx
        call claim
        test eax, eax
        je clink_LBB9_8
        mov edx, dword[r15 + 40]
        mov qword[rbp - 64], r14
        mov r14d, dword[rbp - 76]
        imul edx, r14d
        add edx, dword[r15 + 36]
        mov edi, ebx
        mov esi, dword[rbp - 96]
        call claim
        mov ecx, r14d
        mov r14, qword[rbp - 64]
        test eax, eax
        mov eax, 0
        je clink_LBB9_38
        mov dword[r15 + 32], r13d
        mov eax, dword[nparts]
        mov dword[r15 + 28], eax
        add r13d, ecx
        mov dword[nmap], r13d
        mov eax, dword[rbp - 88]
        add rax, r14
        mov qword[rbp - 88], rax
        mov rax, qword[parts]
        mov qword[rbp - 136], rax
        mov ecx, r12d
        push 1
        pop rax
        mov qword[rbp - 120], 0
        xor edx, edx
        mov qword[rbp - 112], rcx
clink_LBB9_12:
        cmp rdx, rcx
        je clink_LBB9_38
        mov qword[rbp - 96], rdx
        imul r12d, edx, 40
        add r12, qword[rbp - 88]
        mov rdi, r12
        push 8
        pop rsi
        call bounded
        mov dword[rbp - 80], eax
        test eax, eax
        je clink_LBB9_37
        mov ecx, eax
        cmp byte[r12], 47
        mov rax, r12
        jne clink_LBB9_20
        mov rax, qword[rbp - 120]
        and eax, -8
        add rax, qword[rbp - 88]
        mov ecx, ecx
        xor esi, esi
        push 1
        pop rdx
clink_LBB9_16:
        cmp rcx, rdx
        je clink_LBB9_19
        movzx edi, byte[rax + rdx]
        lea r8d, [rdi - 58]
        cmp r8b, -10
        jb clink_LBB9_37
        imul esi, esi, 10
        add esi, edi
        add esi, -48
        inc rdx
        jmp clink_LBB9_16
clink_LBB9_19:
        mov rdi, r15
        lea rdx, [rbp - 80]
        call long_name
        test rax, rax
        je clink_LBB9_37
clink_LBB9_20:
        mov r8d, dword[r12 + 36]
        mov ecx, r8d
        not ecx
        test ecx, 15728640
        je clink_LBB9_37
        cmp word[r12 + 34], 0
        jne clink_LBB9_37
        mov ecx, dword[nparts]
        lea edx, [rcx + 1]
        mov dword[nparts], edx
        imul r14, rcx, 88
        mov rcx, qword[rbp - 136]
        mov qword[rcx + r14 + 16], rax
        mov eax, dword[rbp - 80]
        mov dword[rcx + r14 + 32], eax
        mov eax, r8d
        and eax, -16777217
        mov dword[rcx + r14 + 40], eax
        mov eax, dword[rbp - 100]
        mov dword[rcx + r14 + 56], eax
        mov eax, dword[r12 + 16]
        mov dword[rbp - 68], eax
        mov eax, dword[r12 + 20]
        mov qword[rbp - 128], rax
        test rax, rax
        sete al
        test r8b, r8b
        sets cl
        test cl, al
        jne clink_LBB9_24
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 128]
        mov edx, dword[rbp - 68]
        mov r13d, r8d
        call claim
        mov r8d, r13d
        test eax, eax
        je clink_LBB9_37
clink_LBB9_24:
        mov esi, dword[r12 + 24]
        movzx r13d, word[r12 + 32]
        test byte[r12 + 39], 1
        jne clink_LBB9_25
        mov r10d, esi
        test r13d, r13d
        jne clink_LBB9_33
        xor r13d, r13d
        mov byte[rbp - 41], 1
        mov r10d, esi
        jmp clink_LBB9_41
clink_LBB9_25:
        mov rax, qword[rbp - 56]
        sub eax, esi
        setb cl
        cmp r13d, 65535
        jne clink_LBB9_37
        cmp esi, dword[rbp - 72]
        jb clink_LBB9_37
        test cl, cl
        jne clink_LBB9_37
        cmp eax, 10
        jb clink_LBB9_37
        mov rax, qword[rbp - 64]
        mov r13d, dword[rax + rsi]
        cmp r13d, 65536
        jb clink_LBB9_37
        mov rax, qword[rbp - 64]
        cmp dword[rax + rsi + 4], 0
        jne clink_LBB9_37
        mov rax, qword[rbp - 64]
        cmp word[rax + rsi + 8], 0
        jne clink_LBB9_37
        dec r13d
        lea r10d, [rsi + 10]
clink_LBB9_33:
        cmp r10d, dword[rbp - 72]
        jb clink_LBB9_37
        mov rax, qword[rbp - 56]
        sub eax, r10d
        jb clink_LBB9_37
        test r8b, r8b
        sets cl
        xor edx, edx
        push 10
        pop rdi
        div edi
        test r13d, r13d
        sete byte[rbp - 41]
        setne dl
        test cl, dl
        jne clink_LBB9_37
        cmp r13d, eax
        ja clink_LBB9_37
clink_LBB9_41:
        bt r8d, 24
        mov eax, r13d
        adc eax, 0
        imul edx, eax, 10
        mov rdi, qword[rbp - 56]
        mov r12d, r8d
        mov ebx, r10d
        call claim
        test eax, eax
        je clink_LBB9_37
        mov r9, r14
        add r9, qword[rbp - 136]
        mov r14, qword[rbp - 64]
        mov rsi, qword[rbp - 128]
        add rsi, r14
        mov eax, dword[rbp - 68]
        test eax, eax
        mov ecx, 0
        cmove rsi, rcx
        test r12b, r12b
        mov dword[r9 + 60], eax
        cmovs rsi, rcx
        mov eax, ebx
        add rax, r14
        cmp byte[rbp - 41], 0
        cmovne rax, rcx
        mov qword[r9], rsi
        mov qword[r9 + 8], rax
        mov dword[r9 + 72], r13d
        mov eax, dword[r15 + 32]
        mov dword[r9 + 76], eax
        mov eax, dword[rbp - 76]
        mov dword[r9 + 80], eax
        mov rdx, qword[rbp - 96]
        inc rdx
        add qword[rbp - 120], 40
        push 1
        pop rax
        mov rcx, qword[rbp - 112]
        jmp clink_LBB9_12
clink_LBB9_8:
        xor eax, eax
        jmp clink_LBB9_38
clink_LBB9_37:
        xor eax, eax
        mov rcx, qword[rbp - 96]
        cmp rcx, qword[rbp - 112]
        setae al
clink_LBB9_38:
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
bsd_directory:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r15d, edx
        mov r13d, esi
        lea ebx, [r15 + r15]
        xor r14d, r14d
        sub r13d, ebx
        jb clink_LBB12_16
        mov r12d, r8d
        mov dword[rbp - 80], ecx
        mov qword[rbp - 64], rdi
        mov esi, r15d
        mov edx, r8d
        call directory_word
        sub r13d, eax
        jb clink_LBB12_16
        mov esi, eax
        xor edx, edx
        div ebx
        xor r14d, r14d
        test edx, edx
        setne dl
        cmp eax, 1048577
        setae cl
        or cl, dl
        jne clink_LBB12_16
        mov dword[rbp - 72], eax
        mov eax, r15d
        add rax, qword[rbp - 64]
        mov dword[rbp - 44], esi
        mov ecx, esi
        mov qword[rbp - 96], rax
        mov qword[rbp - 56], rcx
        lea rdi, [rax + rcx]
        mov esi, r15d
        mov edx, r12d
        call directory_word
        mov edi, eax
        mov eax, r13d
        sub eax, edi
        setb cl
        cmp eax, 8
        setae al
        or al, cl
        jne clink_LBB12_16
        mov eax, ebx
        mov rdx, qword[rbp - 64]
        add rdx, rax
        mov rsi, qword[rbp - 56]
        add rsi, rdx
        test edi, edi
        je clink_LBB12_6
        lea eax, [rdi - 1]
        cmp byte[rsi + rax], 0
        jne clink_LBB12_16
clink_LBB12_6:
        mov eax, edi
        mov ecx, r13d
clink_LBB12_7:
        cmp rax, rcx
        jae clink_LBB12_9
        cmp byte[rsi + rax], 0
        lea rax, [rax + 1]
        je clink_LBB12_7
        jmp clink_LBB12_16
clink_LBB12_9:
        mov qword[rbp - 88], rdi
        mov qword[rbp - 56], rsi
        mov qword[rbp - 64], rdx
        mov dword[rbp - 76], r12d
        mov edi, dword[rbp - 72]
        call start_directory
        xor ecx, ecx
clink_LBB12_10:
        mov r12d, ecx
        cmp ecx, dword[rbp - 44]
        jae clink_LBB12_15
        mov r14d, r12d
        mov rax, qword[rbp - 96]
        lea rdi, [rax + r14]
        mov esi, r15d
        mov qword[rbp - 72], r12
        mov r12d, dword[rbp - 76]
        mov edx, r12d
        call directory_word
        mov r13d, eax
        add r14, qword[rbp - 64]
        mov rdi, r14
        mov esi, r15d
        mov edx, r12d
        mov r12, qword[rbp - 72]
        call directory_word
        mov edi, eax
        mov esi, dword[rbp - 80]
        call member_number
        mov r14d, eax
        mov rax, qword[rbp - 88]
        mov esi, eax
        sub esi, r13d
        jbe clink_LBB12_15
        test r13d, r13d
        je clink_LBB12_14
        lea eax, [r13 - 1]
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + rax], 0
        jne clink_LBB12_15
clink_LBB12_14:
        mov r13d, r13d
        add r13, qword[rbp - 56]
        mov eax, 4096
        cmp esi, eax
        cmovae esi, eax
        mov rdi, r13
        call bounded
        mov rdi, r13
        mov esi, eax
        mov edx, r14d
        call provide
        lea ecx, [r12 + rbx]
        test eax, eax
        jne clink_LBB12_10
clink_LBB12_15:
        xor r14d, r14d
        cmp r12d, dword[rbp - 44]
        setae r14b
clink_LBB12_16:
        mov eax, r14d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
clink_LBB13_1:
        mov eax, dword[r14 + 16]
        and eax, r12d
        mov ecx, dword[rbx + 4*rax]
        test ecx, ecx
        je clink_LBB13_3
        mov r15, qword[r14]
        jmp clink_LBB13_7
clink_LBB13_3:
        cmp dword[rbp - 44], 0
        je clink_LBB13_4
        mov ecx, dword[r14 + 20]
        cmp rcx, 1048576
        je clink_LBB13_4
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
clink_LBB13_7:
        mov eax, ecx
        shl rax, 4
        cmp dword[r15 + rax - 8], r13d
        jne clink_LBB13_9
        add r15, rax
        mov rdi, qword[r15 - 16]
        mov rsi, qword[rbp - 56]
        mov edx, r13d
        call equal_bytes
        test eax, eax
        jne clink_LBB13_10
clink_LBB13_9:
        inc r12d
        jmp clink_LBB13_1
clink_LBB13_4:
        xor eax, eax
        jmp clink_LBB13_11
clink_LBB13_10:
        add r15, -16
        mov rax, r15
clink_LBB13_11:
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
clink_LBB14_1:
        mov eax, ecx
        lea ecx, [rax + rax]
        cmp eax, edi
        jb clink_LBB14_1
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
        je clink_LBB15_2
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
clink_LBB15_2:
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
        jb clink_LBB16_1
        mov eax, dword[rdi + 36]
        sub eax, esi
        jbe clink_LBB16_1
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
        jmp clink_LBB16_4
clink_LBB16_1:
        xor ebx, ebx
clink_LBB16_4:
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
clink_LBB17_1:
        cmp rcx, rax
        je clink_LBB17_4
        cmp byte[rdi + rax], 0
        je clink_LBB17_5
        inc rax
        jmp clink_LBB17_1
clink_LBB17_4:
        mov eax, ecx
clink_LBB17_5:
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
clink_LBB18_1:
        cmp ecx, eax
        ja clink_LBB18_2
        mov eax, ecx
        and dword[rdx + 4*rax], 0
        inc ecx
        mov eax, dword[library+16]
        jmp clink_LBB18_1
clink_LBB18_2:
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
        jb clink_LBB19_31
        mov ebx, edx
        mov r12, rsi
        movzx eax, word[rsi]
        lea rcx, [rsi + 6]
        test ax, ax
        cmovne rcx, rsi
        movzx ecx, word[rcx]
        push 56
        pop r14
        push 20
        pop r13
        cmovne r14d, r13d
        cmp ecx, 34404
        je clink_LBB19_3
        cmp ecx, 332
        jne clink_LBB19_31
clink_LBB19_3:
        mov edx, dword[machine]
        test edx, edx
        je clink_LBB19_5
        cmp edx, ecx
        jne clink_LBB19_31
clink_LBB19_5:
        test ax, ax
        je clink_LBB19_6
        cmp word[r12 + 16], 0
        jne clink_LBB19_31
        movzx eax, word[r12 + 18]
        test ax, 8194
        jne clink_LBB19_31
        movzx ecx, word[r12 + 2]
        cmp ecx, 65279
        ja clink_LBB19_31
        push 18
        pop r13
        push 12
        pop rax
        push 8
        pop rdx
clink_LBB19_19:
        mov r9d, dword[r12 + rax]
        mov esi, dword[r12 + rdx]
        mov dword[rdi + 40], r13d
        test ecx, ecx
        je clink_LBB19_31
        mov eax, ebx
        sub eax, r14d
        push 40
        pop r8
        xor edx, edx
        div r8d
        cmp ecx, eax
        ja clink_LBB19_21
        test rsi, rsi
        je clink_LBB19_25
        imul eax, ecx, 40
        add eax, r14d
        cmp esi, eax
        setb dl
        lea eax, [rbx - 4]
        cmp eax, esi
        setb r8b
        or r8b, dl
        jne clink_LBB19_21
        sub eax, esi
        xor r15d, r15d
        xor edx, edx
        div r13d
        cmp r9d, eax
        jbe clink_LBB19_26
        jmp clink_LBB19_31
clink_LBB19_6:
        cmp ebx, 56
        jb clink_LBB19_31
        cmp word[r12 + 2], -1
        jne clink_LBB19_31
        cmp word[r12 + 4], 2
        jne clink_LBB19_31
        mov qword[rbp - 48], rdi
        lea rdi, [r12 + 12]
        lea rsi, [big_uuid]
        push 16
        pop rdx
        call equal_bytes
        test eax, eax
        je clink_LBB19_31
        cmp dword[r12 + 28], 0
        jne clink_LBB19_31
        cmp dword[r12 + 32], 0
        jne clink_LBB19_31
        cmp dword[r12 + 36], 0
        jne clink_LBB19_31
        cmp dword[r12 + 40], 0
        jne clink_LBB19_31
        mov ecx, dword[r12 + 44]
        push 52
        pop rax
        push 48
        pop rdx
        mov rdi, qword[rbp - 48]
        jmp clink_LBB19_19
clink_LBB19_25:
        test r9d, r9d
        jne clink_LBB19_21
clink_LBB19_26:
        add r12, rsi
        imul r13d, r9d
        lea rax, [r12 + r13]
        mov qword[rdi], r12
        mov dword[rdi + 24], r9d
        mov qword[rdi + 8], rax
        test rsi, rsi
        je clink_LBB19_27
        mov eax, dword[rax]
        mov dword[rdi + 36], eax
        cmp rax, 4
        jae clink_LBB19_29
clink_LBB19_21:
        xor r15d, r15d
clink_LBB19_31:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB19_27:
        and dword[rdi + 36], 0
        jmp clink_LBB19_30
clink_LBB19_29:
        mov edx, ebx
        add r13, rsi
        sub rdx, r13
        mov r15d, 0
        cmp rdx, rax
        jl clink_LBB19_31
clink_LBB19_30:
        mov r15d, ecx
        jmp clink_LBB19_31
provide:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, edx
        mov edx, esi
        lea eax, [rdx - 4096]
        xor ebx, ebx
        cmp eax, -4095
        jb clink_LBB20_7
        mov rsi, rdi
        test rdi, rdi
        je clink_LBB20_7
        test r14d, r14d
        je clink_LBB20_7
        lea rdi, [library]
        push 1
        pop r15
        mov ecx, r15d
        call lookup
        test rax, rax
        je clink_LBB20_7
        cmp dword[rax + 12], 0
        jne clink_LBB20_6
        mov dword[rax + 12], r14d
clink_LBB20_6:
        mov ebx, r15d
clink_LBB20_7:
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
        je clink_LBB21_4
        cmp r14d, 8
        jne clink_LBB21_7
        cmp dword[rbx + 4], 0
        jne clink_LBB21_3
clink_LBB21_7:
        mov eax, dword[rbx]
        jmp clink_LBB21_8
clink_LBB21_4:
        cmp r14d, 8
        jne clink_LBB21_6
        mov rdi, rbx
        call be32
        test eax, eax
        je clink_LBB21_6
clink_LBB21_3:
        push -1
        pop rax
clink_LBB21_8:
        pop rbx
        pop r14
        pop rbp
        ret
clink_LBB21_6:
        mov eax, r14d
        lea rdi, [rbx + rax]
        add rdi, -4
        pop rbx
        pop r14
        pop rbp
        jmp be32
member_number:
        push rbp
        mov rbp, rsp
        xor edx, edx
        mov rcx, qword[members]
        mov eax, esi
clink_LBB22_1:
        cmp edx, eax
        jae clink_LBB22_5
        lea r8d, [rdx + rax]
        shr r8d, 1
        mov r9, r8
        shl r9, 5
        cmp dword[rcx + r9 + 20], edi
        jb clink_LBB22_3
        mov eax, r8d
        jmp clink_LBB22_1
clink_LBB22_3:
        inc r8d
        mov edx, r8d
        jmp clink_LBB22_1
clink_LBB22_5:
        xor eax, eax
        cmp edx, esi
        jae clink_LBB22_7
        mov esi, edx
        shl rsi, 5
        inc edx
        xor eax, eax
        cmp dword[rcx + rsi + 20], edi
        cmove eax, edx
clink_LBB22_7:
        pop rbp
        ret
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
        jne clink_LBB24_3
        mov r14, rsi
        lea rsi, [clink_L_str_27]
        push 8
        pop rdx
        mov rdi, rbx
        call equal_bytes
        test eax, eax
        je clink_LBB24_3
        mov dword[r14], 7
        inc rbx
clink_LBB24_3:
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
clink_LBB25_1:
        cmp eax, edx
        je clink_LBB25_3
        movzx esi, byte[rdi + rdx]
        xor ecx, esi
        imul ecx, ecx, 16777619
        inc rdx
        jmp clink_LBB25_1
clink_LBB25_3:
        mov eax, ecx
        shr eax, 16
        xor eax, ecx
        pop rbp
        ret
claim:
        push 1
        pop rax
        test edx, edx
        je clink_LBB26_3
        sub edi, esi
        setb cl
        cmp edx, edi
        seta dil
        or dil, cl
        je clink_LBB26_4
        xor eax, eax
clink_LBB26_3:
        ret
clink_LBB26_4:
        push rbp
        mov rbp, rsp
        push rbx
        mov r9, qword[regions]
        push 8
        pop r10
        push -1
        pop r11
clink_LBB26_5:
        test edx, edx
        je clink_LBB26_8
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
        jne clink_LBB26_7
        or bl, r8b
        mov byte[r9 + rcx], bl
        add esi, edi
        sub edx, edi
        jmp clink_LBB26_5
clink_LBB26_7:
        xor eax, eax
clink_LBB26_8:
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
        ja clink_LBB27_3
        add ecx, r14d
        mov dword[out_used], ecx
        test r14, r14
        je clink_LBB27_3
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
clink_LBB27_3:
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
        je clink_LBB28_2
        push 8
        pop rsi
        mov rdi, r14
        call bounded
        jmp clink_LBB28_3
clink_LBB28_2:
        mov eax, dword[str_start]
        add rax, qword[result]
        mov r14d, dword[r14 + 4]
        add r14, rax
        mov rdi, r14
        call length
clink_LBB28_3:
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
clink_LBB29_1:
        test ebx, ebx
        je clink_LBB29_4
        mov r15d, ebx
        mov rdi, r14
        mov rsi, r15
        call console_out
        test rax, rax
        jle clink_LBB29_4
        add r14, rax
        sub ebx, eax
        cmp rax, r15
        jle clink_LBB29_1
clink_LBB29_4:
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
clink_LBB30_1:
        mov eax, ecx
        xor edx, edx
        div esi
        or dl, 48
        mov byte[rbp + r8 - 1], dl
        dec r8
        cmp ecx, 9
        mov ecx, eax
        ja clink_LBB30_1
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
        jne clink_LBB31_2
        mov eax, esi
        shr eax, 16
        mov byte[rdi + 14], al
        mov eax, esi
        shr eax, 24
        mov byte[rdi + 15], al
clink_LBB31_2:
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
        db 85,115,97,103,101,58,32,99,108,105,110,107,32,91,45,111,32,111,117,116,112,117,116,46,111,98,106,93,32,91,45,118,124,45,45,118,101,114,98,111,115,101,93,32,91,45,45,110,111,45,117,110,100,101,102,105,110,101,100,93,32,102,105,108,101,46,111,98,106,32,46,46,46,10,76,105,110,107,32,105,51,56,54,32,111,114,32,65,77,68,54,52,32,67,79,70,70,32,97,110,100,32,66,105,103,79,98,106,32,105,110,112,117,116,115,32,102,111,114,32,111,110,101,32,109,97,99,104,105,110,101,46,10,83,101,97,114,99,104,32,71,78,85,44,32,66,83,68,32,97,110,100,32,87,105,110,100,111,119,115,32,97,114,99,104,105,118,101,115,32,105,110,32,99,111,109,109,97,110,100,32,111,114,100,101,114,46,10,45,76,32,100,105,114,32,32,45,108,110,97,109,101,32,40,108,105,98,110,97,109,101,46,97,41,32,32,45,108,58,102,105,108,101,110,97,109,101,32,40,101,120,97,99,116,32,108,105,98,114,97,114,121,32,110,97,109,101,41,10,45,45,110,111,45,117,110,100,101,102,105,110,101,100,32,100,105,97,103,110,111,115,101,115,32,117,110,114,101,115,111,108,118,101,100,32,114,101,108,111,99,97,116,105,111,110,115,32,98,101,102,111,114,101,32,119,114,105,116,105,110,103,46,10,68,101,102,97,117,108,116,32,111,117,116,112,117,116,58,32,97,46,111,117,116,46,111,98,106,10,0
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
        db 35,49,47,0
clink_L_str_23:
        db 69,120,116,114,97,99,116,32,0
clink_L_str_24:
        db 32,83,79,82,84,69,68,0
clink_L_str_25:
        db 95,95,46,83,89,77,68,69,70,0
clink_L_str_26:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
        align 16
big_uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
clink_L_str_27:
        db 95,69,88,80,79,82,84,83,0
clink_L_str_28:
        db 85,110,100,101,102,105,110,101,100,32,115,121,109,98,111,108,115,32,102,111,117,110,100,44,32,97,98,111,114,116,105,110,103,10,85,110,100,101,102,105,110,101,100,58,10,0
clink_L_str_29:
        db 105,51,56,54,32,0
clink_L_str_30:
        db 65,77,68,54,52,32,0
clink_L_str_31:
        db 66,105,103,79,98,106,58,32,0
clink_L_str_32:
        db 67,79,70,70,58,32,0
clink_L_str_33:
        db 32,115,101,99,116,105,111,110,115,44,32,0
clink_L_str_34:
        db 32,115,121,109,98,111,108,32,114,101,99,111,114,100,115,44,32,0
clink_L_str_35:
        db 32,98,121,116,101,115,10,0
clink_L_str_36:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
clink_L_str_37:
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
