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
        xor r15d, r15d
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
        jb clink_LBB0_335
        cmp r9, 4094
        jg clink_LBB0_335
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
        jne clink_LBB0_335
        cmp r9, rdx
        je clink_LBB0_335
        mov byte[r9 + rax], 0
        inc r9
        mov r11, r14
        mov qword[rcx + 8*r14], rsi
        inc r11
        mov rdx, r9
        jmp clink_LBB0_2
clink_LBB0_23:
        test r11d, r11d
        js clink_LBB0_335
clink_LBB0_24:
        mov eax, dword[ndirs]
        mov qword[rbp - 152], rax
        lea rdx, [paths]
        push 1
        pop rbx
        xor eax, eax
        mov qword[rbp - 64], rax
        xor r12d, r12d
        xor eax, eax
        mov qword[rbp - 48], r11
clink_LBB0_25:
        mov r14d, r15d
        cmp r12d, r11d
        jge clink_LBB0_58
        movsxd rcx, r12d
        mov r13, qword[rdx + 8*rcx]
        test eax, eax
        je clink_LBB0_28
        inc r15d
        mov qword[rdx + 8*r14], r13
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
        mov r11, qword[rbp - 48]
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
        mov r11, qword[rbp - 48]
clink_LBB0_46:
        inc r12d
        jmp clink_LBB0_25
clink_LBB0_47:
        inc r12d
        mov r11, qword[rbp - 48]
        cmp r12d, r11d
        je clink_LBB0_335
        movsxd rcx, r12d
        mov r13, qword[rdx + 8*rcx]
clink_LBB0_49:
        cmp al, 76
        jne clink_LBB0_51
        mov rcx, qword[rbp - 152]
        mov eax, ecx
        inc ecx
        mov dword[ndirs], ecx
        lea rsi, [dirs]
        mov qword[rsi + 8*rax], r13
        xor eax, eax
        mov qword[rbp - 152], rcx
        jmp clink_LBB0_46
clink_LBB0_51:
        lea rax, [tool_main.library_arg]
        mov byte[r14 + rax], 1
        inc r15d
        mov qword[rdx + 8*r14], r13
clink_LBB0_56:
        xor eax, eax
        jmp clink_LBB0_46
clink_LBB0_52:
        mov rdi, r13
        lea rsi, [clink_L_str_8]
        call same
        test eax, eax
        je clink_LBB0_57
        inc r12d
        mov r11, qword[rbp - 48]
        cmp r12d, r11d
        lea rdx, [paths]
        je clink_LBB0_335
        cmp qword[rbp - 64], 0
        jne clink_LBB0_335
        movsxd rax, r12d
        mov rax, qword[rdx + 8*rax]
        mov qword[rbp - 64], rax
        jmp clink_LBB0_56
clink_LBB0_57:
        inc r15d
        lea rdx, [paths]
        mov qword[rdx + 8*r14], r13
        xor eax, eax
        jmp clink_LBB0_45
clink_LBB0_58:
        test r15d, r15d
        je clink_LBB0_61
        mov r15, rbx
        mov qword[rbp - 152], r14
        mov rax, qword[rbp - 64]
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
        mov rbx, r15
        jmp clink_LBB0_335
clink_LBB0_61:
        call usage
clink_LBB0_62:
        xor ebx, ebx
        jmp clink_LBB0_335
clink_LBB0_63:
        xor esi, esi
        lea rcx, [paths]
        mov rdx, qword[rbp - 152]
        mov qword[rbp - 240], rbx
clink_LBB0_64:
        cmp rsi, rdx
        je clink_LBB0_295
        lea rax, [tool_main.library_arg]
        cmp byte[rsi + rax], 0
        mov qword[rbp - 96], rsi
        mov r13, qword[rcx + 8*rsi]
        je clink_LBB0_72
        mov al, byte[r13]
        xor ebx, ebx
        mov byte[rbp - 48], al
        cmp al, 58
        sete bl
        add rbx, r13
        mov rdi, rbx
        call length
        mov qword[rbp - 104], rax
        test eax, eax
        je clink_LBB0_333
        mov eax, dword[rbp - 104]
        xor ecx, ecx
clink_LBB0_68:
        cmp rax, rcx
        je clink_LBB0_191
        movzx edx, byte[rbx + rcx]
        add edx, -47
        cmp edx, 45
        ja clink_LBB0_71
        mov rsi, 35184372090881
        bt rsi, rdx
        jb clink_LBB0_333
clink_LBB0_71:
        inc rcx
        jmp clink_LBB0_68
clink_LBB0_72:
        test r13, r13
        je clink_LBB0_333
clink_LBB0_73:
        mov rdi, qword[rbp - 240]
        lea rsi, [same_path.src]
        call normalize
        test eax, eax
        je clink_LBB0_333
        mov rdi, r13
        lea rsi, [same_path.dst]
        call normalize
        test eax, eax
        je clink_LBB0_333
        lea rdi, [same_path.src]
        lea rsi, [same_path.dst]
        call same
        test eax, eax
        jne clink_LBB0_333
        lea rax, [tool_main.library_arg]
        mov rcx, qword[rbp - 96]
        mov bl, byte[rcx + rax]
        push 34
        pop rdi
        mov rsi, r13
        lea rdx, [rbp - 352]
        push 40
        pop rcx
        call clink_mutate
        test rax, rax
        jne clink_LBB0_333
        test byte[rbp - 352], 16
        jne clink_LBB0_333
        mov r15, qword[rbp - 320]
        cmp r15, 8
        jb clink_LBB0_333
        mov r12d, dword[in_used]
        mov eax, 67108864
        sub eax, r12d
        cmp r15, rax
        ja clink_LBB0_333
        add r12, qword[inputs]
        mov rdi, r13
        mov rsi, r12
        mov rdx, r15
        call load_bounded
        cmp rax, r15
        jne clink_LBB0_333
        add dword[in_used], r15d
        mov rdi, r12
        lea rsi, [clink_L_str_19]
        push 8
        pop rdx
        call equal_bytes
        test eax, eax
        je clink_LBB0_207
        mov rax, qword[members]
        mov qword[rbp - 72], rax
        test rax, rax
        jne clink_LBB0_86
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
        mov qword[rbp - 72], rcx
        movq xmm0, rcx
        movq xmm1, qword[labels]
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
        jne clink_LBB0_333
        cmp qword[library], 0
        je clink_LBB0_333
        test rax, rax
        je clink_LBB0_333
clink_LBB0_86:
        call track_modules
        test eax, eax
        je clink_LBB0_333
        xor r8d, r8d
        xor eax, eax
        mov qword[rbp - 224], rax
        push 8
        pop rax
        mov esi, eax
        xor eax, eax
        mov qword[rbp - 200], rax
        push 4
        pop rax
        mov dword[rbp - 88], eax
        mov dword[rbp - 140], 0
        mov dword[rbp - 176], 0
        xor ecx, ecx
        xor eax, eax
        mov qword[rbp - 168], rax
        xor eax, eax
        mov qword[rbp - 216], rax
        xor eax, eax
        mov qword[rbp - 56], rax
        mov qword[rbp - 136], r15
        mov qword[rbp - 120], r12
clink_LBB0_88:
        mov r14d, r15d
        mov eax, ecx
        mov qword[rbp - 80], rax
        sub r14d, esi
        mov rax, rcx
        mov qword[rbp - 104], rcx
        jbe clink_LBB0_215
        cmp r14d, 60
        jb clink_LBB0_333
        mov ebx, esi
        add rbx, r12
        cmp byte[rbx + 58], 96
        jne clink_LBB0_333
        cmp byte[rbx + 59], 10
        jne clink_LBB0_333
        mov qword[rbp - 48], rsi
        lea rdi, [rbx + 48]
        push 10
        pop rsi
        lea rdx, [rbp - 304]
        mov qword[rbp - 64], r8
        call decimal
        mov r8, qword[rbp - 64]
        mov rsi, qword[rbp - 48]
        test eax, eax
        je clink_LBB0_333
        mov r9d, dword[rbp - 304]
        mov ecx, r9d
        and ecx, 1
        lea eax, [rcx + r9]
        add r14d, -60
        cmp eax, r14d
        ja clink_LBB0_333
        lea rdx, [rbx + 60]
        test ecx, ecx
        je clink_LBB0_96
        cmp byte[rdx + r9], 10
        jne clink_LBB0_333
clink_LBB0_96:
        mov qword[rbp - 112], rcx
        lea rdi, [rbx + 59]
        push 15
        pop rax
        xor r12d, r12d
clink_LBB0_97:
        cmp r12, 16
        je clink_LBB0_333
        mov ecx, eax
        mov r14b, byte[rbx + rcx]
        inc r12
        dec rax
        cmp r14b, 32
        je clink_LBB0_97
        push 17
        pop r15
        sub r15, r12
        cmp r15d, 7
        mov qword[rbp - 160], r9
        mov qword[rbp - 184], rdx
        je clink_LBB0_115
        cmp r15d, 2
        je clink_LBB0_103
        cmp r15d, 1
        jne clink_LBB0_113
        cmp byte[rbx], 47
        je clink_LBB0_116
        jmp clink_LBB0_113
clink_LBB0_103:
        cmp byte[rbx], 47
        jne clink_LBB0_113
        cmp byte[rbx + 1], 47
        jne clink_LBB0_113
        cmp qword[rbp - 168], 0
        jne clink_LBB0_333
        cmp dword[rbp - 200], 0
        jne clink_LBB0_333
        cmp dword[rbp - 104], 0
        jne clink_LBB0_333
        xor eax, eax
clink_LBB0_109:
        xor ecx, ecx
        cmp r9, rax
        je clink_LBB0_169
        movzx ebx, byte[rdx + rax]
        test ebx, ebx
        je clink_LBB0_172
        cmp ebx, 10
        je clink_LBB0_170
        inc rax
        jmp clink_LBB0_109
clink_LBB0_113:
        cmp dword[rbp - 104], 4096
        je clink_LBB0_333
        mov qword[rbp - 232], rdi
        and dword[rbp - 188], 0
        cmp r15d, 3
        jae clink_LBB0_128
        jmp clink_LBB0_139
clink_LBB0_115:
        mov qword[rbp - 232], rdi
        mov rdi, rbx
        lea rsi, [clink_L_str_21]
        push 7
        pop rdx
        call equal_bytes
        mov rdx, qword[rbp - 184]
        mov r9, qword[rbp - 160]
        mov r8, qword[rbp - 64]
        mov rsi, qword[rbp - 48]
        test eax, eax
        je clink_LBB0_126
clink_LBB0_116:
        cmp esi, 8
        jne clink_LBB0_118
        cmp r12d, 10
        push 8
        pop rax
        mov ecx, dword[rbp - 88]
        cmove ecx, eax
        mov dword[rbp - 88], ecx
        mov eax, r9d
        mov dword[rbp - 176], r9d
        mov r15, qword[rbp - 136]
        mov r12, qword[rbp - 120]
        mov rcx, qword[rbp - 104]
        jmp clink_LBB0_168
clink_LBB0_118:
        cmp qword[rbp - 56], 0
        je clink_LBB0_333
        cmp dword[rbp - 200], 0
        jne clink_LBB0_333
        cmp dword[rbp - 88], 4
        jne clink_LBB0_333
        cmp qword[rbp - 216], 0
        jne clink_LBB0_333
        cmp qword[rbp - 168], 0
        jne clink_LBB0_333
        cmp dword[rbp - 104], 0
        jne clink_LBB0_333
        cmp r12d, 16
        jne clink_LBB0_333
        xor eax, eax
        mov qword[rbp - 200], rax
        push 4
        pop rax
        mov dword[rbp - 88], eax
        mov eax, r9d
        mov dword[rbp - 140], r9d
        xor ecx, ecx
        xor eax, eax
        mov qword[rbp - 168], rax
        mov rax, rdx
        mov qword[rbp - 216], rdx
        mov rdx, qword[rbp - 56]
        mov r15, qword[rbp - 136]
        mov r12, qword[rbp - 120]
        jmp clink_LBB0_168
clink_LBB0_126:
        cmp dword[rbp - 104], 4096
        je clink_LBB0_333
        and dword[rbp - 188], 0
clink_LBB0_128:
        mov rdi, rbx
        lea rsi, [clink_L_str_23]
        push 3
        pop rdx
        call equal_bytes
        test eax, eax
        je clink_LBB0_139
        cmp qword[rbp - 168], 0
        mov r15, qword[rbp - 136]
        jne clink_LBB0_333
        cmp qword[rbp - 56], 0
        je clink_LBB0_132
        cmp dword[rbp - 200], 0
        je clink_LBB0_333
clink_LBB0_132:
        lea rdi, [rbx + 3]
        push 14
        pop rsi
        sub esi, r12d
        lea rdx, [rbp - 188]
        call decimal
        mov rcx, qword[rbp - 160]
        test eax, eax
        je clink_LBB0_333
        mov esi, dword[rbp - 188]
        test esi, esi
        je clink_LBB0_333
        cmp esi, ecx
        ja clink_LBB0_333
        cmp esi, 272
        ja clink_LBB0_333
        mov qword[rbp - 128], r13
        mov rax, rsi
        mov rcx, qword[rbp - 184]
        mov rdx, qword[rbp - 232]
        mov qword[rbp - 208], rsi
clink_LBB0_137:
        mov r13, rax
        sub rax, 1
        jb clink_LBB0_151
        cmp byte[rdx + r13], 0
        je clink_LBB0_137
        jmp clink_LBB0_152
clink_LBB0_139:
        mov qword[rbp - 128], r13
        push 16
        pop r13
        sub r13, r12
        cmp byte[rbx], 47
        jne clink_LBB0_150
        lea rdi, [rbx + 1]
        mov esi, r13d
        lea rdx, [rbp - 244]
        call decimal
        test eax, eax
        mov rsi, qword[rbp - 128]
        mov r15, qword[rbp - 136]
        mov r12, qword[rbp - 120]
        mov r9, qword[rbp - 64]
        mov r10, qword[rbp - 168]
        je clink_LBB0_325
        mov ecx, dword[rbp - 244]
        mov eax, ecx
        sub eax, dword[rbp - 224]
        jae clink_LBB0_325
        test ecx, ecx
        je clink_LBB0_144
        lea edx, [rcx - 1]
        cmp byte[r10 + rdx], r9b
        jne clink_LBB0_325
clink_LBB0_144:
        lea rdi, [r10 + rcx]
        mov r8, qword[rbp - 224]
        sub r8d, ecx
        push 1
        pop rdx
clink_LBB0_145:
        sub r8, 1
        jb clink_LBB0_325
        mov r11d, ecx
        dec edx
        inc ecx
        cmp byte[r10 + r11], r9b
        jne clink_LBB0_145
        test edx, edx
        je clink_LBB0_325
        cmp eax, edx
        je clink_LBB0_325
        xor eax, eax
        mov qword[rbp - 208], rax
        mov eax, r9d
        neg al
        mov r13d, 0
        sbb r13d, r13d
        sub r13d, edx
        jmp clink_LBB0_154
clink_LBB0_150:
        cmp r14b, 47
        cmovne r13d, r15d
        xor eax, eax
        mov qword[rbp - 208], rax
        mov rdi, rbx
        mov r15, qword[rbp - 136]
        jmp clink_LBB0_153
clink_LBB0_151:
        xor r13d, r13d
clink_LBB0_152:
        mov rdi, rcx
clink_LBB0_153:
        mov r12, qword[rbp - 120]
clink_LBB0_154:
        mov r14, rdi
        mov esi, r13d
        call member_name
        test eax, eax
        je clink_LBB0_328
        cmp byte[rbx], 47
        mov r8, qword[rbp - 208]
        mov ebx, r8d
        mov rsi, qword[rbp - 48]
        mov r9, qword[rbp - 160]
        je clink_LBB0_166
        mov ecx, r13d
        cmp r13d, 7
        jb clink_LBB0_158
        mov eax, r13d
        lea rdi, [r14 + rax]
        add rdi, -7
        lea rsi, [clink_L_str_35]
        push 7
        pop rdx
        call equal_bytes
        mov r8, qword[rbp - 208]
        mov r9, qword[rbp - 160]
        mov rsi, qword[rbp - 48]
        lea ecx, [r13 - 7]
        test eax, eax
        cmove ecx, r13d
clink_LBB0_158:
        cmp ecx, 12
        je clink_LBB0_161
        cmp ecx, 9
        jne clink_LBB0_166
        mov rdi, r14
        lea rsi, [clink_L_str_36]
        push 9
        pop rdx
        call equal_bytes
        mov r8, qword[rbp - 208]
        mov r9, qword[rbp - 160]
        mov rsi, qword[rbp - 48]
        push 4
        jmp clink_LBB0_162
clink_LBB0_161:
        mov rdi, r14
        lea rsi, [clink_L_str_37]
        push 12
        pop rdx
        call equal_bytes
        mov r8, qword[rbp - 208]
        mov r9, qword[rbp - 160]
        mov rsi, qword[rbp - 48]
        push 8
clink_LBB0_162:
        pop rcx
        test eax, eax
        je clink_LBB0_166
        cmp esi, 8
        mov r13, qword[rbp - 128]
        jne clink_LBB0_333
        mov rdx, qword[rbp - 184]
        add rdx, rbx
        mov eax, r9d
        sub eax, r8d
        mov dword[rbp - 176], eax
        push 1
        pop rax
        mov qword[rbp - 200], rax
        mov dword[rbp - 88], ecx
        mov r12, qword[rbp - 120]
        jmp clink_LBB0_167
clink_LBB0_166:
        mov rax, qword[rbp - 104]
        inc eax
        mov qword[rbp - 104], rax
        mov rdx, qword[rbp - 80]
        shl rdx, 5
        mov rdi, qword[rbp - 184]
        add rdi, rbx
        mov eax, r9d
        sub eax, r8d
        mov rcx, qword[rbp - 72]
        mov qword[rcx + rdx], r14
        mov qword[rcx + rdx + 8], rdi
        mov dword[rcx + rdx + 16], r13d
        mov dword[rcx + rdx + 20], esi
        mov dword[rcx + rdx + 24], eax
        and dword[rcx + rdx + 28], 0
        mov rdx, qword[rbp - 56]
        mov r13, qword[rbp - 128]
clink_LBB0_167:
        mov rcx, qword[rbp - 104]
        mov r8, qword[rbp - 64]
clink_LBB0_168:
        add esi, r9d
        mov rax, qword[rbp - 112]
        add esi, eax
        add esi, 60
        mov rax, rdx
        mov qword[rbp - 56], rdx
        jmp clink_LBB0_88
clink_LBB0_169:
        mov r8b, 10
        xor eax, eax
        mov qword[rbp - 64], rax
        jmp clink_LBB0_171
clink_LBB0_170:
        xor eax, eax
        mov qword[rbp - 64], rax
        mov r8d, ebx
clink_LBB0_171:
        push -1
        pop rbx
        jmp clink_LBB0_173
clink_LBB0_172:
        xor r8d, r8d
        mov al, 1
        mov qword[rbp - 64], rax
clink_LBB0_173:
        mov r15, qword[rbp - 136]
clink_LBB0_174:
        cmp ecx, r9d
        jae clink_LBB0_188
        lea eax, [rcx + 1]
        mov edi, ecx
        cmp eax, r9d
        jne clink_LBB0_178
        mov al, byte[rdx + rdi]
        cmp al, 10
        je clink_LBB0_189
        cmp al, r8b
        je clink_LBB0_189
clink_LBB0_178:
        cmp ecx, r9d
        mov r14d, r9d
        cmova r14d, ecx
        mov rax, rdi
clink_LBB0_179:
        cmp rax, r9
        jae clink_LBB0_183
        cmp byte[rdx + rax], r8b
        je clink_LBB0_182
        inc rax
        jmp clink_LBB0_179
clink_LBB0_182:
        mov r14d, eax
clink_LBB0_183:
        cmp r14d, r9d
        je clink_LBB0_326
        cmp r14d, ecx
        je clink_LBB0_326
        cmp byte[rbp - 64], 0
        jne clink_LBB0_187
        lea eax, [r14 - 1]
        cmp byte[rdx + rax], 47
        jne clink_LBB0_326
clink_LBB0_187:
        add rdi, rdx
        mov esi, ebx
        sub esi, ecx
        add esi, r14d
        mov r12, r8
        call member_name
        mov rdx, qword[rbp - 184]
        mov r9, qword[rbp - 160]
        mov r8, r12
        xor ecx, ecx
        test eax, eax
        setne cl
        add ecx, r14d
        test eax, eax
        jne clink_LBB0_174
        jmp clink_LBB0_326
clink_LBB0_188:
        xor eax, eax
        mov qword[rbp - 200], rax
        mov eax, r9d
        mov qword[rbp - 224], rax
        jmp clink_LBB0_190
clink_LBB0_189:
        xor eax, eax
        mov qword[rbp - 200], rax
        mov qword[rbp - 224], rcx
clink_LBB0_190:
        xor ecx, ecx
        mov qword[rbp - 168], rdx
        mov rdx, qword[rbp - 56]
        mov r12, qword[rbp - 120]
        mov rsi, qword[rbp - 48]
        jmp clink_LBB0_168
clink_LBB0_191:
        xor eax, eax
        cmp byte[rbp - 48], 58
        setne al
        lea eax, [rax + 4*rax]
        mov rcx, qword[rbp - 104]
        add eax, ecx
        add eax, 2
        mov qword[rbp - 64], rax
        xor r12d, r12d
        mov r14d, dword[ndirs]
clink_LBB0_192:
        cmp r12d, r14d
        ja clink_LBB0_333
        lea r13, [clink_L_str_17]
        je clink_LBB0_195
        mov eax, r12d
        lea rcx, [dirs]
        mov r13, qword[rcx + 8*rax]
clink_LBB0_195:
        mov rdi, r13
        call length
        mov r15d, eax
        mov rax, qword[rbp - 64]
        add eax, r15d
        cmp eax, 4096
        ja clink_LBB0_206
        lea r14, [find_library.path]
        mov rdi, r14
        mov rsi, r13
        mov edx, r15d
        call copy_bytes
        test r15d, r15d
        je clink_LBB0_199
        lea eax, [r15 - 1]
        cmp byte[r13 + rax], 47
        je clink_LBB0_200
        mov eax, r15d
        inc r15d
        mov byte[rax + r14], 47
        jmp clink_LBB0_200
clink_LBB0_199:
        xor r15d, r15d
clink_LBB0_200:
        cmp byte[rbp - 48], 58
        je clink_LBB0_202
        mov edi, r15d
        add rdi, r14
        lea rsi, [clink_L_str_18]
        push 3
        pop rdx
        call copy_bytes
        add r15d, 3
clink_LBB0_202:
        mov edi, r15d
        add rdi, r14
        mov rsi, rbx
        mov r13, qword[rbp - 104]
        mov edx, r13d
        call copy_bytes
        add r15d, r13d
        cmp byte[rbp - 48], 58
        je clink_LBB0_204
        lea eax, [r15 + 1]
        mov ecx, r15d
        mov byte[rcx + r14], 46
        add r15d, 2
        mov byte[rax + r14], 97
clink_LBB0_204:
        mov eax, r15d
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
        jne clink_LBB0_206
        test byte[rbp - 304], 16
        je clink_LBB0_214
clink_LBB0_206:
        inc r12d
        jmp clink_LBB0_192
clink_LBB0_207:
        test bl, bl
        jne clink_LBB0_333
        mov eax, dword[module_count]
        cmp eax, 256
        je clink_LBB0_333
        imul rdi, rax, 48
        lea rax, [mods]
        add rdi, rax
        mov rsi, r13
        mov rdx, r12
        mov ecx, r15d
        call read_module
        test eax, eax
        je clink_LBB0_333
        inc dword[module_count]
        cmp byte[verbose], 1
        jne clink_LBB0_212
        lea rdi, [clink_L_str_20]
        call print
        mov rdi, r13
        call print
        lea rdi, [clink_L_str_12]
        call print
clink_LBB0_212:
        lea rcx, [paths]
        mov rdx, qword[rbp - 152]
        mov rsi, qword[rbp - 96]
clink_LBB0_213:
        inc rsi
        jmp clink_LBB0_64
clink_LBB0_214:
        lea r13, [find_library.path]
        jmp clink_LBB0_73
clink_LBB0_215:
        mov qword[rbp - 128], r13
        cmp qword[rbp - 56], 0
        je clink_LBB0_232
        cmp dword[rbp - 200], 0
        je clink_LBB0_262
        mov rdi, qword[rbp - 56]
        mov esi, dword[rbp - 176]
        mov edx, dword[rbp - 88]
        push 1
        pop r8
        call bsd_directory
        test eax, eax
        jne clink_LBB0_219
        mov rdi, qword[rbp - 56]
        mov esi, dword[rbp - 176]
        mov edx, dword[rbp - 88]
        mov rcx, qword[rbp - 104]
        xor r8d, r8d
        call bsd_directory
        test eax, eax
        je clink_LBB0_294
clink_LBB0_219:
        xor r12d, r12d
        xor ebx, ebx
        lea rcx, [paths]
        mov rdx, qword[rbp - 152]
        mov rsi, qword[rbp - 96]
        mov r13, qword[rbp - 128]
clink_LBB0_220:
        mov eax, dword[symbols+20]
        cmp rbx, rax
        jae clink_LBB0_213
        mov r15, qword[symbols]
        cmp dword[r15 + r12 + 12], 0
        je clink_LBB0_223
clink_LBB0_222:
        inc rbx
        add r12, 16
        jmp clink_LBB0_220
clink_LBB0_223:
        mov rsi, qword[r15 + r12]
        mov edx, dword[r15 + r12 + 8]
        lea rdi, [library]
        xor ecx, ecx
        call lookup
        mov rsi, qword[rbp - 96]
        mov rdx, qword[rbp - 152]
        lea rcx, [paths]
        test rax, rax
        je clink_LBB0_222
        mov qword[rbp - 48], r15
        mov qword[rbp - 64], rbx
        mov rbx, qword[members]
        mov r15d, dword[rax + 12]
        shl r15, 5
        lea r14, [rbx + r15]
        add r14, -32
        mov rdi, r13
        call length
        mov qword[rbp - 56], r14
        cmp dword[r14 + 28], 0
        jne clink_LBB0_370
        mov r14d, dword[module_count]
        cmp r14, 256
        je clink_LBB0_333
        mov r13d, eax
        add rbx, r15
        mov eax, dword[rbx - 16]
        add eax, r13d
        add eax, -4094
        cmp eax, -4097
        jb clink_LBB0_333
        mov dword[rbx - 4], 1
        mov r15, r14
        shl r15, 12
        add r15, qword[labels]
        mov rdi, r15
        mov rsi, qword[rbp - 128]
        mov edx, r13d
        call copy_bytes
        mov qword[rbp - 104], r14
        lea r14d, [r13 + 1]
        mov eax, r13d
        mov byte[rax + r15], 40
        lea rdi, [r14 + r15]
        mov rsi, qword[rbx - 32]
        mov edx, dword[rbx - 16]
        call copy_bytes
        add r14d, dword[rbx - 16]
        mov byte[r14 + r15], 41
        mov r14, qword[rbp - 104]
        mov eax, dword[rbx - 16]
        add eax, r13d
        add eax, 2
        mov byte[rax + r15], 0
        imul rdi, r14, 48
        lea rax, [mods]
        add rdi, rax
        mov rdx, qword[rbx - 24]
        mov ecx, dword[rbx - 8]
        mov rsi, r15
        call read_module
        test eax, eax
        je clink_LBB0_371
        inc r14d
        mov dword[module_count], r14d
        call track_modules
        test eax, eax
        mov rbx, qword[rbp - 64]
        mov rax, qword[rbp - 48]
        je clink_LBB0_373
        cmp dword[rax + r12 + 12], 0
        lea rcx, [paths]
        mov rdx, qword[rbp - 152]
        mov rsi, qword[rbp - 96]
        mov r13, qword[rbp - 128]
        je clink_LBB0_374
        cmp byte[verbose], 1
        jne clink_LBB0_222
        lea rdi, [clink_L_str_29]
        call print
        mov rdi, r15
        call print
        lea rdi, [clink_L_str_12]
        call print
        mov rsi, qword[rbp - 96]
        mov rdx, qword[rbp - 152]
        lea rcx, [paths]
        jmp clink_LBB0_222
clink_LBB0_232:
        mov eax, r15d
        xor edx, edx
        push 18
        pop rcx
        div ecx
        cmp r15d, 18874386
        mov ecx, 1048576
        cmovae eax, ecx
        mov edi, eax
        call start_directory
        xor ebx, ebx
clink_LBB0_233:
        cmp rbx, qword[rbp - 80]
        je clink_LBB0_219
        mov rdi, qword[members]
        mov r8, rbx
        shl r8, 5
        mov edx, dword[rdi + r8 + 24]
        cmp edx, 2
        jae clink_LBB0_236
clink_LBB0_235:
        inc rbx
        jmp clink_LBB0_233
clink_LBB0_236:
        mov rsi, qword[rdi + r8 + 8]
        movzx eax, word[rsi]
        test ax, ax
        je clink_LBB0_257
clink_LBB0_237:
        movzx eax, ax
        cmp ax, -31132
        je clink_LBB0_239
        cmp eax, 332
        jne clink_LBB0_235
clink_LBB0_239:
        mov ecx, dword[machine]
        test ecx, ecx
        je clink_LBB0_241
        cmp ecx, eax
        jne clink_LBB0_235
clink_LBB0_241:
        mov qword[rbp - 88], r8
        mov qword[rbp - 72], rdi
        lea rdi, [rbp - 304]
        call module_header
        test eax, eax
        je clink_LBB0_327
        mov r12d, dword[rbp - 280]
        mov r13, qword[rbp - 304]
        mov r10d, dword[rbp - 264]
        lea r11d, [r10 - 1]
        lea r15d, [r10 - 2]
        mov qword[rbp - 112], rbx
        lea ecx, [rbx + 1]
        mov dword[rbp - 48], ecx
        xor r14d, r14d
        mov qword[rbp - 64], r10
        mov qword[rbp - 104], r11
        mov qword[rbp - 56], r15
clink_LBB0_243:
        mov ecx, r12d
        sub ecx, r14d
        jbe clink_LBB0_261
        mov esi, r14d
        imul esi, r10d
        add rsi, r13
        cmp r10d, 20
        jne clink_LBB0_246
        mov edi, dword[rsi + 12]
        jmp clink_LBB0_247
clink_LBB0_246:
        movzx edx, word[rsi + 12]
        lea edi, [rdx - 65536]
        cmp edx, 65534
        cmovb edi, edx
clink_LBB0_247:
        movzx ebx, byte[r11 + rsi]
        cmp ecx, ebx
        jbe clink_LBB0_327
        cmp edi, eax
        jbe clink_LBB0_250
        cmp edi, -3
        jbe clink_LBB0_327
clink_LBB0_250:
        cmp byte[rsi + r15], 2
        jne clink_LBB0_256
        cmp edi, -2
        je clink_LBB0_256
        test edi, edi
        jne clink_LBB0_254
        cmp dword[rsi + 8], 0
        je clink_LBB0_256
clink_LBB0_254:
        mov r15d, eax
        and dword[rbp - 188], 0
        lea rdi, [rbp - 304]
        lea rdx, [rbp - 188]
        call input_name
        mov esi, dword[rbp - 188]
        mov rdi, rax
        mov edx, dword[rbp - 48]
        call provide
        test eax, eax
        je clink_LBB0_327
        mov eax, r15d
        mov r10, qword[rbp - 64]
        mov r11, qword[rbp - 104]
        mov r15, qword[rbp - 56]
clink_LBB0_256:
        add r14d, ebx
        inc r14d
        jmp clink_LBB0_243
clink_LBB0_257:
        cmp edx, 8
        jb clink_LBB0_235
        cmp word[rsi + 2], -1
        jne clink_LBB0_235
        cmp word[rsi + 4], 2
        jne clink_LBB0_235
        movzx eax, word[rsi + 6]
        jmp clink_LBB0_237
clink_LBB0_261:
        mov rbx, qword[rbp - 112]
        jmp clink_LBB0_235
clink_LBB0_262:
        mov r14d, dword[rbp - 176]
        sub r14d, dword[rbp - 88]
        jb clink_LBB0_294
        mov rdi, qword[rbp - 56]
        mov esi, dword[rbp - 88]
        xor edx, edx
        call directory_word
        mov rcx, rax
        mov qword[rbp - 112], rax
        cmp eax, 1048576
        ja clink_LBB0_294
        mov eax, r14d
        xor edx, edx
        div dword[rbp - 88]
        cmp dword[rbp - 112], eax
        ja clink_LBB0_294
        mov rbx, qword[rbp - 112]
        mov edi, ebx
        call start_directory
        lea ecx, [rbx + 1]
        mov eax, dword[rbp - 88]
        imul ecx, eax
        mov r12d, ebx
        mov qword[rbp - 120], r12
clink_LBB0_266:
        mov r14d, ecx
        sub r12, 1
        mov qword[rbp - 48], r12
        mov rbx, qword[rbp - 104]
        jb clink_LBB0_270
        mov dword[rbp - 72], eax
        mov edi, eax
        mov r13, qword[rbp - 56]
        add rdi, r13
        mov esi, dword[rbp - 88]
        xor edx, edx
        mov r12, rcx
        call directory_word
        mov edi, eax
        mov esi, ebx
        call member_number
        mov r15d, eax
        add r14, r13
        mov ebx, dword[rbp - 176]
        mov qword[rbp - 64], r12
        sub ebx, r12d
        mov rdi, r14
        mov esi, ebx
        call bounded
        cmp eax, ebx
        je clink_LBB0_294
        mov r13d, eax
        mov rdi, r14
        mov esi, eax
        mov edx, r15d
        call provide
        test eax, eax
        je clink_LBB0_294
        mov rcx, qword[rbp - 64]
        add ecx, r13d
        inc ecx
        mov eax, dword[rbp - 72]
        add eax, dword[rbp - 88]
        mov r12, qword[rbp - 48]
        jmp clink_LBB0_266
clink_LBB0_270:
        cmp dword[rbp - 176], ecx
        je clink_LBB0_273
        mov rax, rcx
        inc eax
        cmp eax, dword[rbp - 176]
        jne clink_LBB0_294
        mov rax, qword[rbp - 56]
        cmp byte[rax + r14], 0
        jne clink_LBB0_294
clink_LBB0_273:
        cmp qword[rbp - 216], 0
        je clink_LBB0_219
        mov rax, qword[rbp - 112]
        add eax, eax
        mov rcx, qword[rbp - 104]
        lea eax, [rax + 4*rcx]
        add eax, 8
        cmp eax, dword[rbp - 140]
        ja clink_LBB0_294
        mov r10, rax
        mov rax, qword[rbp - 216]
        mov rcx, qword[rbp - 104]
        cmp dword[rax], ecx
        jne clink_LBB0_294
        mov rax, qword[rbp - 104]
        lea eax, [4*rax]
        mov eax, eax
        mov rcx, qword[rbp - 216]
        mov rdx, qword[rbp - 112]
        cmp dword[rcx + rax + 4], edx
        jne clink_LBB0_294
        mov rcx, qword[members]
        mov rdx, qword[rbp - 80]
        lea rdx, [4*rdx + 4]
        xor esi, esi
clink_LBB0_278:
        lea rdi, [rsi + 4]
        cmp rdx, rdi
        je clink_LBB0_280
        mov r8d, esi
        and r8d, -4
        mov r9, qword[rbp - 216]
        mov r8d, dword[r9 + r8 + 4]
        cmp r8d, dword[rcx + 8*rsi + 20]
        mov rsi, rdi
        je clink_LBB0_278
        jmp clink_LBB0_294
clink_LBB0_280:
        mov rcx, qword[rbp - 216]
        add rax, rcx
        add rax, 8
        mov qword[rbp - 64], rax
        xor ecx, ecx
clink_LBB0_281:
        mov r14d, r10d
        cmp qword[rbp - 120], rcx
        je clink_LBB0_291
        mov rax, qword[rbp - 64]
        mov qword[rbp - 48], rcx
        movzx ebx, word[rax + 2*rcx]
        add r14, qword[rbp - 216]
        mov r13d, dword[rbp - 140]
        mov r12, r10
        sub r13d, r10d
        mov rdi, r14
        mov esi, r13d
        call bounded
        test ebx, ebx
        je clink_LBB0_294
        cmp dword[rbp - 104], ebx
        jb clink_LBB0_294
        mov r15d, eax
        test eax, eax
        je clink_LBB0_294
        cmp r15d, 4095
        ja clink_LBB0_294
        cmp r15d, r13d
        je clink_LBB0_294
        lea rdi, [library]
        mov rsi, r14
        mov edx, r15d
        xor ecx, ecx
        call lookup
        test rax, rax
        je clink_LBB0_294
        mov rcx, qword[rbp - 112]
        cmp dword[library+20], ecx
        jne clink_LBB0_290
        cmp dword[rax + 12], ebx
        jne clink_LBB0_294
clink_LBB0_290:
        mov r10, r12
        lea r10d, [r12 + r15]
        inc r10d
        mov rcx, qword[rbp - 48]
        inc rcx
        jmp clink_LBB0_281
clink_LBB0_291:
        cmp dword[rbp - 140], r10d
        je clink_LBB0_219
        mov rax, r10
        inc eax
        cmp eax, dword[rbp - 140]
        jne clink_LBB0_294
        mov rax, qword[rbp - 216]
        cmp byte[rax + r14], 0
        je clink_LBB0_219
clink_LBB0_294:
        lea rdi, [clink_L_str_26]
        jmp clink_LBB0_329
clink_LBB0_295:
        mov eax, dword[module_count]
        mov qword[rbp - 152], rax
        test rax, rax
        je clink_LBB0_444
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
        mov qword[rbp - 96], rax
        mov qword[by_name], rax
        mov rax, qword[groups]
        movq xmm0, qword[mapping]
        movq xmm1, qword[weak_state]
        punpcklqdq xmm1, xmm0
        movq xmm0, qword[buckets]
        mov qword[rbp - 80], rax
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
        jne clink_LBB0_444
        mov rax, qword[comdats]
        mov qword[rbp - 64], rax
        test rax, rax
        je clink_LBB0_444
        cmp qword[rbp - 96], 0
        je clink_LBB0_444
        mov rax, qword[parts]
        mov qword[rbp - 48], rax
        xor ecx, ecx
        lea rdx, [nparts]
        mov rax, qword[rbp - 152]
clink_LBB0_300:
        cmp rcx, rax
        je clink_LBB0_336
        imul rbx, rcx, 48
        inc rcx
        mov qword[rbp - 104], rcx
        cmp rcx, rax
        lea rcx, [mods]
        lea r14, [rbx + rcx + 76]
        mov rax, r14
        cmove rax, rdx
        mov r13d, dword[rax]
        add rbx, rcx
        sub r13d, dword[r14 - 48]
        xor r12d, r12d
clink_LBB0_302:
        mov edx, dword[r14 - 52]
        sub edx, r12d
        jbe clink_LBB0_324
        mov ecx, dword[r14 - 36]
        mov esi, ecx
        imul esi, r12d
        add rsi, qword[rbx]
        cmp rcx, 20
        jne clink_LBB0_305
        mov eax, dword[rsi + 12]
        jmp clink_LBB0_306
clink_LBB0_305:
        movzx edi, word[rsi + 12]
        lea eax, [rdi - 65536]
        cmp edi, 65534
        cmovb eax, edi
clink_LBB0_306:
        lea edi, [rcx - 1]
        movzx edi, byte[rdi + rsi]
        cmp edx, edi
        jbe clink_LBB0_444
        add r12d, edi
        inc r12d
        lea edx, [rax - 1]
        cmp edx, r13d
        jae clink_LBB0_302
        mov edx, dword[r14 - 48]
        imul r15, rdx, 88
        add r15, qword[rbp - 48]
        mov r8d, eax
        imul r8, r8, 88
        test byte[r8 + r15 - 47], 16
        je clink_LBB0_302
        add r15, r8
        lea r8d, [rcx - 2]
        mov r8b, byte[rsi + r8]
        cmp r8b, 3
        jne clink_LBB0_320
        cmp dil, 1
        jne clink_LBB0_320
        movzx edi, byte[rsi + rcx + 14]
        test edi, edi
        je clink_LBB0_302
        cmp dil, 7
        ja clink_LBB0_444
        cmp dword[r15 - 44], 0
        jne clink_LBB0_444
        mov dword[r15 - 44], edi
        cmp edi, 5
        jne clink_LBB0_302
        movzx edi, word[rsi + rcx + 12]
        cmp rcx, 20
        jne clink_LBB0_317
        movzx ecx, word[rsi + rcx + 16]
        shl ecx, 16
        or ecx, edi
        mov edi, ecx
clink_LBB0_317:
        lea ecx, [rdi - 1]
        cmp ecx, r13d
        jae clink_LBB0_444
        cmp edi, eax
        je clink_LBB0_444
        lea eax, [rdx + rdi]
        dec eax
        mov dword[r15 - 40], eax
        jmp clink_LBB0_302
clink_LBB0_320:
        cmp r8b, 2
        jne clink_LBB0_302
        cmp qword[r15 - 64], 0
        jne clink_LBB0_302
        lea rdx, [r15 - 52]
        mov rdi, rbx
        mov qword[rbp - 56], rdx
        call input_name
        mov qword[r15 - 64], rax
        test rax, rax
        je clink_LBB0_444
        mov rax, qword[rbp - 56]
        cmp dword[rax], 0
        jne clink_LBB0_302
        jmp clink_LBB0_444
clink_LBB0_324:
        mov rax, qword[rbp - 152]
        lea rdx, [nparts]
        mov rcx, qword[rbp - 104]
        jmp clink_LBB0_300
clink_LBB0_325:
        lea rdi, [clink_L_str_24]
        jmp clink_LBB0_330
clink_LBB0_326:
        lea rdi, [clink_L_str_22]
        mov rsi, r13
        jmp clink_LBB0_330
clink_LBB0_327:
        mov rdx, qword[rbp - 72]
        add rdx, qword[rbp - 88]
        lea rdi, [clink_L_str_28]
        mov rsi, qword[rbp - 128]
        jmp clink_LBB0_331
clink_LBB0_328:
        lea rdi, [clink_L_str_25]
clink_LBB0_329:
        mov rsi, qword[rbp - 128]
clink_LBB0_330:
        xor edx, edx
clink_LBB0_331:
        xor ecx, ecx
clink_LBB0_332:
        call archive_error
clink_LBB0_333:
        lea rdi, [clink_L_str_11]
        call print
        lea rax, [paths]
        mov rcx, qword[rbp - 96]
        mov rdi, qword[rax + 8*rcx]
        call print
        lea rdi, [clink_L_str_12]
clink_LBB0_334:
        call print
        push 1
        pop rbx
clink_LBB0_335:
        mov eax, ebx
        add rsp, 312
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB0_336:
        mov eax, dword[part_mask]
        mov dword[rbp - 104], eax
        xor edx, edx
clink_LBB0_337:
        mov eax, dword[nparts]
        cmp rdx, rax
        jae clink_LBB0_376
        imul rcx, rdx, 88
        mov rax, qword[rbp - 48]
        test byte[rax + rcx + 41], 16
        je clink_LBB0_369
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + rcx + 44]
        cmp eax, 5
        je clink_LBB0_369
        mov qword[rbp - 72], rcx
        mov qword[rbp - 112], rdx
        mov dword[rbp - 88], eax
        test eax, eax
        je clink_LBB0_444
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        mov rax, qword[rax + rcx + 24]
        mov qword[rbp - 56], rax
        test rax, rax
        je clink_LBB0_444
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        lea rdx, [rax + rcx]
        mov qword[rbp - 120], rdx
        mov r15d, dword[rax + rcx + 36]
        mov rdi, qword[rbp - 56]
        mov esi, r15d
        call name_hash
        mov r12d, eax
clink_LBB0_343:
        mov ebx, r12d
        and ebx, dword[rbp - 104]
        mov rax, qword[rbp - 64]
        mov r14d, dword[rax + 4*rbx]
        test r14d, r14d
        je clink_LBB0_347
        lea eax, [r14 - 1]
        imul r13, rax, 88
        mov rax, qword[rbp - 48]
        cmp dword[rax + r13 + 36], r15d
        jne clink_LBB0_346
        mov rax, qword[rbp - 48]
        mov rsi, qword[rax + r13 + 24]
        mov rdi, qword[rbp - 56]
        mov edx, r15d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_349
clink_LBB0_346:
        inc r12d
        jmp clink_LBB0_343
clink_LBB0_347:
        mov rdx, qword[rbp - 112]
        lea eax, [rdx + 1]
clink_LBB0_348:
        mov rcx, qword[rbp - 64]
        mov dword[rcx + 4*rbx], eax
        jmp clink_LBB0_369
clink_LBB0_349:
        cmp dword[rbp - 88], 1
        je clink_LBB0_444
        mov rax, qword[rbp - 48]
        mov ecx, dword[rbp - 88]
        cmp dword[rax + r13 + 44], ecx
        jne clink_LBB0_444
        mov eax, dword[rbp - 88]
        cmp eax, 7
        je clink_LBB0_367
        cmp eax, 4
        je clink_LBB0_356
        cmp eax, 6
        je clink_LBB0_365
        cmp dword[rbp - 88], 3
        jne clink_LBB0_368
        mov rcx, qword[rbp - 48]
        mov rax, qword[rbp - 72]
        mov eax, dword[rcx + rax + 60]
        cmp eax, dword[rcx + r13 + 60]
        je clink_LBB0_368
        jmp clink_LBB0_444
clink_LBB0_356:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        mov edx, dword[rax + rcx + 60]
        cmp edx, dword[rax + r13 + 60]
        jne clink_LBB0_444
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        mov ebx, dword[rax + rcx + 72]
        cmp ebx, dword[rax + r13 + 72]
        jne clink_LBB0_444
        mov rax, qword[rbp - 48]
        add rax, r13
        mov rcx, qword[rbp - 120]
        mov rdi, qword[rcx]
        test rdi, rdi
        setne cl
        mov rsi, qword[rax]
        test rsi, rsi
        sete al
        cmp cl, al
        je clink_LBB0_444
        test rdi, rdi
        je clink_LBB0_361
        call equal_bytes
        test eax, eax
        je clink_LBB0_444
clink_LBB0_361:
        mov rcx, qword[rbp - 48]
        mov rax, qword[rbp - 72]
        add rax, rcx
        add rax, 8
        add rcx, r13
        add rcx, 8
        imul rdx, rbx, 10
        add rdx, 10
        xor esi, esi
clink_LBB0_362:
        lea rdi, [rsi + 10]
        cmp rdx, rdi
        je clink_LBB0_368
        mov r8, qword[rax]
        and esi, -2
        mov r9, qword[rcx]
        mov r10d, dword[r8 + rsi]
        cmp r10d, dword[r9 + rsi]
        jne clink_LBB0_444
        movzx r8d, word[r8 + rsi + 8]
        cmp r8w, word[r9 + rsi + 8]
        mov rsi, rdi
        je clink_LBB0_362
        jmp clink_LBB0_444
clink_LBB0_365:
        mov rcx, qword[rbp - 48]
        mov rax, qword[rbp - 72]
        mov eax, dword[rcx + rax + 60]
        cmp eax, dword[rcx + r13 + 60]
        jbe clink_LBB0_368
clink_LBB0_366:
        mov rdx, qword[rbp - 112]
        lea eax, [rdx + 1]
        mov rcx, qword[rbp - 48]
        mov dword[rcx + r13 + 52], eax
        jmp clink_LBB0_348
clink_LBB0_367:
        mov rcx, qword[rbp - 48]
        mov rax, qword[rbp - 72]
        mov eax, dword[rcx + rax + 56]
        cmp eax, dword[rcx + r13 + 56]
        ja clink_LBB0_366
clink_LBB0_368:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        mov dword[rax + rcx + 52], r14d
        mov rdx, qword[rbp - 112]
clink_LBB0_369:
        inc rdx
        jmp clink_LBB0_337
clink_LBB0_370:
        mov rcx, qword[rbp - 48]
        add rcx, r12
        lea rdi, [clink_L_str_27]
        jmp clink_LBB0_372
clink_LBB0_371:
        mov rcx, qword[rbp - 48]
        add rcx, r12
        lea rdi, [clink_L_str_28]
clink_LBB0_372:
        mov rsi, qword[rbp - 128]
        mov rdx, qword[rbp - 56]
        jmp clink_LBB0_332
clink_LBB0_373:
        add rax, r12
        lea rdi, [clink_L_str_28]
        mov rsi, qword[rbp - 128]
        jmp clink_LBB0_375
clink_LBB0_374:
        add rax, r12
        lea rdi, [clink_L_str_27]
        mov rsi, r13
clink_LBB0_375:
        mov rdx, qword[rbp - 56]
        mov rcx, rax
        jmp clink_LBB0_332
clink_LBB0_376:
        xor ecx, ecx
        mov r8, qword[rbp - 48]
clink_LBB0_377:
        cmp rcx, rax
        je clink_LBB0_386
        imul rdx, rcx, 88
        add rdx, qword[rbp - 48]
        mov rsi, rdx
clink_LBB0_379:
        mov edi, dword[rsi + 84]
        cmp dword[rsi + 44], 5
        jne clink_LBB0_382
        test edi, edi
        jne clink_LBB0_382
        mov dword[rsi + 84], 1
        mov esi, dword[rsi + 48]
        imul rdi, rsi, 88
        lea rsi, [r8 + rdi]
        test byte[r8 + rdi + 41], 16
        jne clink_LBB0_379
        jmp clink_LBB0_444
clink_LBB0_382:
        cmp edi, 1
        je clink_LBB0_444
clink_LBB0_383:
        cmp dword[rdx + 84], 1
        jne clink_LBB0_385
        mov edi, dword[rsi + 52]
        mov dword[rdx + 52], edi
        mov dword[rdx + 84], 2
        mov edx, dword[rdx + 48]
        imul rdx, rdx, 88
        add rdx, qword[rbp - 48]
        jmp clink_LBB0_383
clink_LBB0_385:
        inc rcx
        jmp clink_LBB0_377
clink_LBB0_386:
        mov ecx, dword[nsecs]
        mov qword[rbp - 56], rcx
        xor ecx, ecx
        mov qword[rbp - 72], rcx
clink_LBB0_387:
        mov eax, eax
        cmp qword[rbp - 72], rax
        jae clink_LBB0_411
        imul rcx, qword[rbp - 72], 88
        mov rax, qword[rbp - 48]
        mov qword[rbp - 64], rcx
        cmp dword[rax + rcx + 52], 0
        je clink_LBB0_390
        mov rax, qword[rbp - 56]
        mov dword[rbp - 112], eax
        jmp clink_LBB0_408
clink_LBB0_390:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        mov edx, dword[rax + rcx + 40]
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
        mov qword[rbp - 168], rax
        mov dword[rbp - 120], edx
        bt edx, 12
        mov eax, dword[rbp - 56]
        mov qword[rbp - 112], rax
        jb clink_LBB0_396
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        mov rdi, qword[rax + rcx + 16]
        mov r12d, dword[rax + rcx + 32]
        mov qword[rbp - 88], rdi
        mov esi, r12d
        call name_hash
        mov r15d, eax
        mov rsi, qword[rbp - 80]
clink_LBB0_392:
        mov eax, r15d
        and eax, dword[rbp - 104]
        mov rcx, qword[rbp - 96]
        mov r13d, dword[rcx + 4*rax]
        test r13d, r13d
        je clink_LBB0_397
        dec r13d
        imul r14, r13, 40
        cmp dword[rsi + r14 + 32], r12d
        jne clink_LBB0_395
        mov rbx, qword[rsi + r14 + 24]
        mov rdi, rbx
        mov rsi, qword[rbp - 88]
        mov edx, r12d
        call equal_bytes
        mov rsi, qword[rbp - 80]
        test eax, eax
        jne clink_LBB0_409
clink_LBB0_395:
        inc r15d
        jmp clink_LBB0_392
clink_LBB0_396:
        mov r13, qword[rbp - 112]
        imul rax, r13, 40
        add rax, qword[rbp - 80]
        mov qword[rbp - 136], rax
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        mov rax, qword[rax + rcx + 16]
        mov qword[rbp - 88], rax
        jmp clink_LBB0_398
clink_LBB0_397:
        mov rcx, qword[rbp - 56]
        inc ecx
        mov rdx, qword[rbp - 96]
        mov dword[rdx + 4*rax], ecx
        mov r13, qword[rbp - 112]
        imul rax, r13, 40
        add rax, rsi
        mov qword[rbp - 136], rax
clink_LBB0_398:
        mov rax, qword[rbp - 56]
        inc eax
        mov dword[rbp - 112], eax
        mov dword[nsecs], eax
        imul rax, r13, 40
        mov rdx, qword[rbp - 80]
        mov rbx, qword[rbp - 88]
        mov qword[rdx + rax + 24], rbx
        mov rcx, qword[rbp - 48]
        mov rsi, qword[rbp - 64]
        mov r12d, dword[rcx + rsi + 32]
        mov dword[rdx + rax + 32], r12d
        mov ecx, dword[rbp - 120]
        mov dword[rdx + rax + 4], ecx
        mov eax, ecx
clink_LBB0_399:
        mov ecx, eax
        xor ecx, dword[rbp - 120]
        test cl, -32
        jne clink_LBB0_444
        imul r13, r13, 40
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        mov edx, dword[rcx + rdx + 72]
        mov rcx, qword[rbp - 80]
        mov r15d, dword[rcx + r13 + 16]
        mov ecx, 6710886
        sub ecx, r15d
        cmp edx, ecx
        ja clink_LBB0_444
        mov r14d, edx
        mov ecx, eax
        shr ecx, 20
        and ecx, 15
        push 5
        pop rdx
        cmove ecx, edx
        mov rdx, qword[rbp - 80]
        add rdx, r13
        add rdx, 4
        or eax, dword[rbp - 120]
        and eax, -15728641
        mov rsi, qword[rbp - 160]
        cmp esi, ecx
        cmova ecx, esi
        shl ecx, 20
        or ecx, eax
        mov dword[rdx], ecx
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 64]
        mov dword[rax + rdx + 64], ecx
        cmp r12d, 13
        jne clink_LBB0_405
        mov rdi, rbx
        lea rsi, [clink_L_str_48]
        push 13
        pop rdx
        call equal_bytes
        test eax, eax
        je clink_LBB0_405
        mov eax, dword[rbp - 120]
        and eax, 4224
        or r14d, eax
        jne clink_LBB0_444
        mov rdx, qword[rbp - 136]
        mov qword[addrsig], rdx
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        mov eax, dword[rax + rcx + 60]
        add dword[rdx], eax
        jmp clink_LBB0_408
clink_LBB0_405:
        mov rax, qword[rbp - 136]
        mov eax, dword[rax]
        mov rsi, qword[rbp - 168]
        add eax, esi
        dec eax
        neg esi
        and esi, eax
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        mov dword[rax + rcx + 68], esi
        js clink_LBB0_444
        mov rdx, rsi
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 64]
        mov eax, dword[rax + rcx + 60]
        mov ecx, edx
        xor ecx, 2147483647
        cmp eax, ecx
        ja clink_LBB0_444
        mov rcx, qword[rbp - 80]
        add rcx, r13
        add rcx, 16
        add eax, edx
        mov rdx, qword[rbp - 136]
        mov dword[rdx], eax
        add r15d, r14d
        mov dword[rcx], r15d
clink_LBB0_408:
        inc qword[rbp - 72]
        mov eax, dword[nparts]
        mov ecx, dword[rbp - 112]
        mov qword[rbp - 56], rcx
        jmp clink_LBB0_387
clink_LBB0_409:
        lea rax, [rsi + r14]
        mov qword[rbp - 136], rax
        cmp r13d, dword[rbp - 56]
        je clink_LBB0_398
        mov rax, qword[rbp - 80]
        mov eax, dword[rax + r14 + 4]
        mov rcx, qword[rbp - 56]
        mov dword[rbp - 112], ecx
        mov ecx, r13d
        mov qword[rbp - 56], rcx
        jmp clink_LBB0_399
clink_LBB0_411:
        cmp dword[rbp - 56], 65280
        jb clink_LBB0_413
        mov byte[out_stride], 1
        jmp clink_LBB0_414
clink_LBB0_413:
        cmp byte[out_stride], 1
        jne clink_LBB0_415
clink_LBB0_414:
        push 8
        pop rbx
        imul eax, dword[rbp - 56], 40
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
        mov qword[rbp - 56], rcx
        mov dword[rax + 44], ecx
        mov cl, 1
        mov dword[rbp - 104], ecx
        push 56
        pop rcx
        mov qword[rbp - 64], rcx
        mov rcx, qword[parts]
        mov qword[rbp - 48], rcx
        jmp clink_LBB0_416
clink_LBB0_415:
        mov rdx, qword[rbp - 56]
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
        mov qword[rbp - 64], rcx
        mov dword[rbp - 104], 0
clink_LBB0_416:
        mov ecx, dword[nparts]
        add qword[rbp - 48], 56
        xor edx, edx
clink_LBB0_417:
        mov esi, ecx
        cmp rdx, rsi
        jae clink_LBB0_422
        mov rsi, qword[rbp - 48]
        cmp dword[rsi - 4], 0
        jne clink_LBB0_421
        mov rsi, qword[rbp - 48]
        mov esi, dword[rsi]
        cmp esi, dword[rax + rbx]
        jbe clink_LBB0_421
        mov dword[rax + rbx], esi
        mov ecx, dword[nparts]
clink_LBB0_421:
        inc rdx
        add qword[rbp - 48], 88
        jmp clink_LBB0_417
clink_LBB0_422:
        mov ecx, dword[out_used]
        mov r14, qword[groups]
        mov rdx, qword[rbp - 64]
        lea r15, [rax + rdx]
        mov r11, qword[addrsig]
        mov edx, dword[rbp - 56]
        mov qword[rbp - 48], rdx
        imul rdi, rdx, 40
        xor esi, esi
        mov r8d, 65535
clink_LBB0_423:
        cmp rdi, rsi
        je clink_LBB0_438
        mov r9d, dword[r14 + rsi]
        test r9d, r9d
        je clink_LBB0_428
        test byte[r14 + rsi + 4], -128
        jne clink_LBB0_428
        lea rdx, [r14 + rsi]
        cmp rdx, r11
        lea r10d, [r9 + 2*r9]
        cmovne r10d, r9d
        mov edx, 67108864
        sub edx, ecx
        cmp edx, r10d
        jb clink_LBB0_443
        add r10d, ecx
        mov dword[out_used], r10d
        mov dword[r14 + rsi + 8], ecx
        test ecx, ecx
        jne clink_LBB0_429
        jmp clink_LBB0_444
clink_LBB0_428:
        mov r10d, ecx
clink_LBB0_429:
        mov ebx, dword[r14 + rsi + 16]
        test ebx, ebx
        je clink_LBB0_434
        cmp ebx, 65536
        mov ecx, ebx
        sbb ecx, -1
        imul ecx, ecx, 10
        mov edx, 67108864
        sub edx, r10d
        cmp edx, ecx
        jb clink_LBB0_442
        add ecx, r10d
        mov dword[out_used], ecx
        mov dword[r14 + rsi + 12], r10d
        test r10d, r10d
        je clink_LBB0_444
        cmp ebx, 65536
        jb clink_LBB0_435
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
        jmp clink_LBB0_435
clink_LBB0_434:
        mov ecx, r10d
clink_LBB0_435:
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
        jae clink_LBB0_437
        add dword[r14 + rsi + 12], 10
clink_LBB0_437:
        mov dword[r15 + r10 + 36], edx
        add rsi, 40
        jmp clink_LBB0_423
clink_LBB0_438:
        lea rdx, [rax + 8]
        lea rsi, [rax + 48]
        cmp byte[rbp - 104], 0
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
        jb clink_LBB0_444
        add edx, ecx
        mov dword[out_used], edx
        test ecx, ecx
        je clink_LBB0_444
        lea ecx, [rdx - 67108861]
        cmp ecx, 3
        ja clink_LBB0_445
        and dword[str_start], 0
        jmp clink_LBB0_444
clink_LBB0_442:
        and dword[r14 + rsi + 12], 0
        jmp clink_LBB0_444
clink_LBB0_443:
        and dword[r14 + rsi + 8], 0
clink_LBB0_444:
        lea rdi, [clink_L_str_13]
        jmp clink_LBB0_334
clink_LBB0_445:
        lea ecx, [rdx + 4]
        mov dword[out_used], ecx
        mov dword[str_start], edx
        test edx, edx
        je clink_LBB0_444
        mov rcx, qword[rbp - 64]
        add rax, rcx
        inc rax
        mov qword[rbp - 96], rax
        xor r13d, r13d
        xor r12d, r12d
clink_LBB0_447:
        cmp r12, qword[rbp - 48]
        je clink_LBB0_458
        imul rax, r12, 40
        mov ebx, eax
        add rbx, r15
        mov edx, dword[r14 + rax + 32]
        mov rsi, qword[r14 + rax + 24]
        cmp edx, 8
        ja clink_LBB0_451
        mov rdi, rbx
        call copy_bytes
clink_LBB0_450:
        inc r12
        add r13d, 5
        jmp clink_LBB0_447
clink_LBB0_451:
        mov rdi, rsi
        mov esi, edx
        call add_string
        lea ecx, [rax - 1]
        cmp ecx, 9999998
        ja clink_LBB0_444
        lea ecx, [8*r13]
        add rcx, qword[rbp - 96]
        xor edi, edi
clink_LBB0_453:
        mov esi, edi
        test eax, eax
        je clink_LBB0_455
        xor edx, edx
        push 10
        pop r8
        div r8d
        or dl, 48
        inc edi
        mov byte[rbp + rsi - 304], dl
        jmp clink_LBB0_453
clink_LBB0_455:
        mov byte[rbx], 47
        mov rax, rsi
clink_LBB0_456:
        sub rax, 1
        jb clink_LBB0_450
        mov dl, byte[rbp + rsi - 305]
        mov byte[rcx], dl
        inc rcx
        mov rsi, rax
        jmp clink_LBB0_456
clink_LBB0_458:
        mov dword[rbp - 128], 0
clink_LBB0_459:
        cmp dword[rbp - 128], 4
        je clink_LBB0_552
        xor eax, eax
        mov qword[rbp - 232], rax
clink_LBB0_461:
        mov rax, qword[rbp - 232]
        cmp rax, qword[rbp - 152]
        je clink_LBB0_551
        mov rcx, qword[rbp - 232]
        imul rdi, rcx, 48
        inc rcx
        mov rax, rcx
        mov qword[rbp - 232], rcx
        cmp rcx, qword[rbp - 152]
        lea rcx, [mods]
        lea rsi, [rdi + rcx + 76]
        mov rax, rsi
        lea rdx, [nparts]
        cmove rax, rdx
        mov eax, dword[rax]
        add rdi, rcx
        mov qword[rbp - 200], rdi
        sub eax, dword[rsi - 48]
        mov dword[rbp - 160], eax
        mov qword[rbp - 184], rsi
        mov ecx, dword[rsi - 36]
        lea eax, [rcx - 1]
        mov qword[rbp - 224], rax
        mov rax, rcx
        mov qword[rbp - 168], rcx
        lea eax, [rcx - 2]
        mov qword[rbp - 216], rax
        xor eax, eax
clink_LBB0_463:
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 184]
        mov eax, dword[rax - 52]
        mov ecx, eax
        sub ecx, dword[rbp - 88]
        jbe clink_LBB0_461
        mov rsi, qword[rbp - 88]
        mov rdi, qword[rbp - 168]
        imul esi, edi
        mov rdx, qword[rbp - 200]
        add rsi, qword[rdx]
        cmp rdi, 20
        jne clink_LBB0_466
        mov edx, dword[rsi + 12]
        mov qword[rbp - 80], rdx
        jmp clink_LBB0_467
clink_LBB0_466:
        movzx edx, word[rsi + 12]
        lea edi, [rdx - 65536]
        cmp edx, 65534
        cmovb edi, edx
        mov qword[rbp - 80], rdi
clink_LBB0_467:
        mov rdx, qword[rbp - 224]
        movzx edi, byte[rdx + rsi]
        mov rdx, rdi
        mov qword[rbp - 112], rdi
        cmp ecx, edi
        jbe clink_LBB0_444
        mov rcx, qword[rbp - 216]
        mov cl, byte[rcx + rsi]
        mov byte[rbp - 72], cl
        mov ecx, dword[rsi + 8]
        mov dword[rbp - 120], ecx
        mov rcx, qword[rbp - 80]
        cmp ecx, dword[rbp - 160]
        jbe clink_LBB0_470
        cmp dword[rbp - 80], -2
        jb clink_LBB0_444
clink_LBB0_470:
        mov rcx, qword[rbp - 168]
        add rcx, rsi
        mov qword[rbp - 136], rcx
        cmp byte[rbp - 72], 105
        jne clink_LBB0_476
        cmp dword[rbp - 112], 1
        jne clink_LBB0_444
        cmp dword[rbp - 80], 0
        jne clink_LBB0_444
        cmp dword[rbp - 120], 0
        jne clink_LBB0_444
        mov rcx, qword[rbp - 136]
        cmp dword[rcx], eax
        jae clink_LBB0_444
        mov rax, qword[rbp - 136]
        mov ecx, dword[rax + 4]
        add ecx, -5
        xor eax, eax
        mov qword[rbp - 80], rax
        mov dword[rbp - 140], 0
        mov dword[rbp - 120], 0
        push 2
        pop rax
        cmp ecx, -4
        jae clink_LBB0_494
        jmp clink_LBB0_444
clink_LBB0_476:
        cmp dword[rbp - 112], 0
        je clink_LBB0_484
        cmp byte[rbp - 72], 103
        je clink_LBB0_484
        cmp dword[rbp - 112], 1
        jne clink_LBB0_444
        mov rax, qword[rbp - 80]
        dec eax
        cmp eax, dword[rbp - 160]
        jae clink_LBB0_444
        cmp byte[rbp - 72], 3
        je clink_LBB0_485
        cmp byte[rbp - 72], 2
        jne clink_LBB0_444
        mov rcx, qword[rbp - 136]
        movzx ecx, word[rcx - 4]
        and ecx, 48
        cmp cx, 32
        jne clink_LBB0_444
        mov rcx, qword[rbp - 136]
        cmp dword[rcx + 8], 0
        je clink_LBB0_485
        jmp clink_LBB0_444
clink_LBB0_484:
        mov rax, qword[rbp - 80]
        dec eax
clink_LBB0_485:
        cmp eax, dword[rbp - 160]
        setb cl
        mov dword[rbp - 140], ecx
        jae clink_LBB0_490
        mov rcx, qword[rbp - 184]
        add eax, dword[rcx - 48]
        mov rcx, qword[parts]
        imul rax, rax, 88
        mov ecx, dword[rcx + rax + 52]
        test ecx, ecx
        je clink_LBB0_488
        cmp byte[rbp - 72], 2
        jne clink_LBB0_550
clink_LBB0_488:
        xor eax, eax
        test ecx, ecx
        je clink_LBB0_493
        xor eax, eax
        mov qword[rbp - 80], rax
        mov dword[rbp - 120], 0
clink_LBB0_490:
        xor eax, eax
        cmp byte[rbp - 72], 2
        jne clink_LBB0_494
        cmp dword[rbp - 80], 0
        jne clink_LBB0_494
        xor eax, eax
        cmp dword[rbp - 120], 0
        sete al
        lea eax, [2*rax + 1]
        xor ecx, ecx
        mov qword[rbp - 80], rcx
        jmp clink_LBB0_494
clink_LBB0_493:
        mov dword[rbp - 140], 0
clink_LBB0_494:
        cmp eax, dword[rbp - 128]
        jne clink_LBB0_550
        mov rdi, qword[rbp - 200]
        lea rdx, [rbp - 304]
        call input_name
        test rax, rax
        je clink_LBB0_444
        cmp dword[rbp - 304], 0
        je clink_LBB0_444
        mov rdi, rax
        lea rsi, [rbp - 304]
        call external_name
        mov qword[rbp - 48], rax
        mov cl, byte[rbp - 72]
        cmp cl, 3
        sete al
        cmp cl, 6
        sete cl
        or cl, al
        cmp cl, 1
        jne clink_LBB0_508
        cmp byte[rbp - 112], 0
        jne clink_LBB0_508
        cmp dword[rbp - 80], 0
        je clink_LBB0_508
        mov rax, qword[rbp - 80]
        cmp eax, dword[rbp - 160]
        ja clink_LBB0_508
        mov ebx, dword[rbp - 304]
        xor eax, eax
clink_LBB0_502:
        cmp rbx, rax
        je clink_LBB0_506
        mov rcx, qword[rbp - 48]
        cmp byte[rcx + rax], 64
        je clink_LBB0_505
        inc rax
        jmp clink_LBB0_502
clink_LBB0_505:
        cmp ebx, eax
        jne clink_LBB0_508
clink_LBB0_506:
        mov rax, qword[rbp - 184]
        mov rdi, qword[rax - 60]
        call length
        mov r14d, eax
        lea r15d, [r14 + rbx]
        inc r15d
        cmp r15d, 4095
        ja clink_LBB0_444
        lea r12d, [rbx + 1]
        lea r13, [add_symbols.local]
        mov rdi, r13
        mov rsi, qword[rbp - 48]
        mov edx, ebx
        call copy_bytes
        mov byte[rbx + r13], 64
        mov edi, r12d
        add rdi, r13
        mov rax, qword[rbp - 184]
        mov rsi, qword[rax - 60]
        mov edx, r14d
        call copy_bytes
        mov dword[rbp - 304], r15d
        mov qword[rbp - 48], r13
clink_LBB0_508:
        movzx eax, byte[rbp - 72]
        mov ecx, dword[nsym]
        mov qword[rbp - 176], rcx
        cmp eax, 2
        je clink_LBB0_510
        cmp eax, 105
        jne clink_LBB0_516
clink_LBB0_510:
        mov r15d, dword[rbp - 304]
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        call name_hash
        mov r14d, eax
        mov rbx, qword[buckets]
        mov r13d, dword[symbol_mask]
        mov rax, qword[symtab]
        mov qword[rbp - 56], rax
        movzx eax, byte[out_stride]
        mov qword[rbp - 208], rax
        lea eax, [2*rax + 18]
        mov qword[rbp - 96], rax
clink_LBB0_511:
        mov eax, r14d
        and eax, r13d
        mov r12d, dword[rbx + 4*rax]
        test r12d, r12d
        je clink_LBB0_515
        dec r12d
        mov edi, r12d
        imul edi, dword[rbp - 96]
        add rdi, qword[rbp - 56]
        lea rsi, [rbp - 352]
        call sym_name
        cmp dword[rbp - 352], r15d
        jne clink_LBB0_514
        mov rdi, qword[rbp - 48]
        mov rsi, rax
        mov edx, r15d
        call equal_bytes
        test eax, eax
        jne clink_LBB0_518
clink_LBB0_514:
        inc r14d
        jmp clink_LBB0_511
clink_LBB0_515:
        mov r12, qword[rbp - 176]
        lea ecx, [r12 + 1]
        mov dword[rbx + 4*rax], ecx
        jmp clink_LBB0_517
clink_LBB0_516:
        mov rax, qword[symtab]
        mov qword[rbp - 56], rax
        movzx eax, byte[out_stride]
        mov qword[rbp - 208], rax
        lea eax, [2*rax + 18]
        mov qword[rbp - 96], rax
        mov r12, qword[rbp - 176]
clink_LBB0_517:
clink_LBB0_518:
        lea eax, [r12 + 1]
        mov rcx, qword[mapping]
        mov rdx, qword[rbp - 184]
        mov edx, dword[rdx - 44]
        add edx, dword[rbp - 88]
        mov dword[rcx + 4*rdx], eax
        mov r13, qword[rbp - 96]
        imul r13d, r12d
        add r13, qword[rbp - 56]
        cmp r12d, dword[rbp - 176]
        jne clink_LBB0_523
        cmp byte[rbp - 140], 0
        mov r14, qword[rbp - 112]
        mov eax, 0
        cmovne r14d, eax
        mov rax, qword[rbp - 176]
        add eax, r14d
        inc eax
        mov dword[nsym], eax
        mov esi, dword[rbp - 304]
        cmp rsi, 8
        ja clink_LBB0_527
        xor eax, eax
clink_LBB0_521:
        cmp rsi, rax
        je clink_LBB0_529
        mov rcx, qword[rbp - 48]
        mov cl, byte[rcx + rax]
        mov byte[r13 + rax], cl
        inc rax
        jmp clink_LBB0_521
clink_LBB0_523:
        cmp byte[rbp - 72], 105
        je clink_LBB0_550
        cmp dword[rbp - 80], 0
        jne clink_LBB0_583
        cmp byte[rbp - 208], 0
        je clink_LBB0_544
        mov eax, dword[r13 + 12]
        jmp clink_LBB0_545
clink_LBB0_527:
        mov rdi, qword[rbp - 48]
        call add_string
        test eax, eax
        je clink_LBB0_444
        mov dword[r13 + 4], eax
        mov al, byte[out_stride]
        mov qword[rbp - 208], rax
clink_LBB0_529:
        mov eax, dword[rbp - 120]
        mov rbx, r13
        mov dword[r13 + 8], eax
        mov rdi, r13
        mov rsi, qword[rbp - 80]
        call set_section
        movzx eax, byte[rbp - 208]
        and eax, 1
        lea rcx, [2*rax + 18]
        add rcx, r13
        mov qword[rbp - 48], rcx
        mov rcx, qword[rbp - 136]
        movzx ecx, word[rcx - 4]
        mov word[r13 + 2*rax + 14], cx
        mov cl, byte[rbp - 72]
        mov byte[r13 + 2*rax + 16], cl
        mov byte[r13 + 2*rax + 17], r14b
        test r14d, r14d
        je clink_LBB0_531
        mov edx, r14d
        imul edx, dword[rbp - 168]
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 136]
        call copy_bytes
clink_LBB0_531:
        mov rax, qword[rbp - 80]
        cmp eax, dword[rbp - 160]
        ja clink_LBB0_550
        cmp dword[rbp - 80], 0
        je clink_LBB0_550
        mov r12, qword[parts]
        mov rax, qword[rbp - 184]
        mov eax, dword[rax - 48]
        imul r15, rax, 88
        add r15, r12
        mov eax, dword[rbp - 80]
        imul rax, rax, 88
        mov ecx, dword[rbp - 120]
        cmp ecx, dword[rax + r15 - 28]
        ja clink_LBB0_444
        add r15, rax
        mov rbx, qword[groups]
        mov esi, dword[r15 - 24]
        imul rax, rsi, 40
        add rax, rbx
        cmp rax, qword[addrsig]
        jne clink_LBB0_538
        cmp byte[rbp - 72], 3
        jne clink_LBB0_444
        cmp dword[rbp - 120], 0
        jne clink_LBB0_444
        test r14d, r14d
        je clink_LBB0_444
clink_LBB0_538:
        inc esi
        mov rdi, r13
        call set_section
        mov eax, dword[rbp - 120]
        add eax, dword[r15 - 20]
        mov dword[r13 + 8], eax
        cmp byte[rbp - 72], 3
        jne clink_LBB0_550
        test r14d, r14d
        je clink_LBB0_550
        mov eax, dword[r15 - 24]
        imul rax, rax, 40
        mov ecx, dword[rbx + rax]
        mov rdx, qword[rbp - 48]
        mov dword[rdx], ecx
        mov eax, dword[rbx + rax + 16]
        mov ecx, 65535
        cmp eax, ecx
        cmovae eax, ecx
        mov word[rdx + 4], ax
        mov eax, dword[r15 - 44]
        test eax, eax
        jne clink_LBB0_542
        mov rax, qword[rbp - 48]
        and dword[rax + 8], 0
        mov eax, dword[r15 - 44]
clink_LBB0_542:
        cmp eax, 5
        jne clink_LBB0_548
        mov eax, dword[r15 - 40]
        imul rax, rax, 88
        lea r15, [r12 + rax]
        add r15, 64
        jmp clink_LBB0_549
clink_LBB0_544:
        movzx eax, word[r13 + 12]
        cmp eax, 65533
        ja clink_LBB0_550
clink_LBB0_545:
        test eax, eax
        jne clink_LBB0_550
        mov eax, dword[rbp - 120]
        cmp eax, dword[r13 + 8]
        jbe clink_LBB0_550
        mov eax, dword[rbp - 120]
        mov dword[r13 + 8], eax
        jmp clink_LBB0_550
clink_LBB0_548:
        add r15, -24
clink_LBB0_549:
        mov eax, dword[r15]
        inc eax
        mov rdx, qword[rbp - 48]
        mov byte[rdx + 12], al
        mov byte[rdx + 13], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[rdx + 16], cl
        shr eax, 24
        mov byte[rdx + 17], al
clink_LBB0_550:
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 112]
        add eax, ecx
        inc eax
        jmp clink_LBB0_463
clink_LBB0_551:
        inc dword[rbp - 128]
        jmp clink_LBB0_459
clink_LBB0_552:
        mov r10, qword[mapping]
        mov rax, qword[symtab]
        movzx ecx, byte[out_stride]
        lea r9, [2*rcx + 18]
        lea rdx, [2*rcx + 16]
        mov qword[rbp - 56], rdx
        mov rdx, qword[weak_state]
        mov qword[rbp - 96], rdx
        mov rdx, qword[parts]
        mov qword[rbp - 72], rdx
        mov qword[rbp - 48], rax
        mov qword[rbp - 112], rcx
        lea rax, [rax + 2*rcx]
        add rax, 21
        mov qword[rbp - 88], rax
        xor eax, eax
        mov qword[rbp - 80], rax
clink_LBB0_553:
        mov rax, qword[rbp - 80]
        cmp rax, qword[rbp - 152]
        je clink_LBB0_584
        imul rax, qword[rbp - 80], 48
        lea rcx, [mods]
        lea rbx, [rcx + rax]
        lea r14, [rax + rcx]
        add r14, 24
        xor r15d, r15d
clink_LBB0_555:
        cmp r15d, dword[r14]
        jae clink_LBB0_582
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
        je clink_LBB0_555
        test al, al
        je clink_LBB0_555
        lea eax, [r12 - 2]
        movzx eax, byte[rax + r8]
        cmp eax, 105
        je clink_LBB0_560
        cmp eax, 2
        jne clink_LBB0_555
clink_LBB0_560:
        add r11, r8
        lea esi, [rdi - 1]
        mov r13d, esi
        imul r13d, r9d
        mov rdx, qword[rbp - 48]
        add rdx, r13
        cmp eax, 2
        jne clink_LBB0_565
        cmp byte[rdx + r9 - 2], 2
        jne clink_LBB0_555
        cmp byte[rdx + r9 - 1], 0
        je clink_LBB0_555
        cmp r12d, 20
        jne clink_LBB0_573
        mov eax, dword[r8 + 12]
        jmp clink_LBB0_574
clink_LBB0_565:
        add ecx, dword[r11]
        mov ecx, dword[r10 + 4*rcx]
        test ecx, ecx
        je clink_LBB0_444
        cmp ecx, edi
        je clink_LBB0_444
        mov rax, qword[rbp - 56]
        cmp byte[rdx + rax], 105
        jne clink_LBB0_555
        mov esi, esi
        mov rax, qword[rbp - 96]
        cmp byte[rax + rsi], 0
        je clink_LBB0_571
        mov eax, dword[rdx + r9]
        dec ecx
        cmp eax, ecx
        jne clink_LBB0_444
        mov ecx, dword[rdx + r9 + 4]
        cmp ecx, dword[r11 + 4]
        je clink_LBB0_572
        jmp clink_LBB0_444
clink_LBB0_571:
        dec ecx
        mov eax, ecx
clink_LBB0_572:
        mov dword[rdx + r9], eax
        mov rax, qword[rbp - 96]
        mov byte[rax + rsi], 1
        jmp clink_LBB0_555
clink_LBB0_573:
        movzx ecx, word[r8 + 12]
        lea eax, [rcx - 65536]
        cmp ecx, 65534
        cmovb eax, ecx
clink_LBB0_574:
        mov ecx, dword[r14 + 4]
        add eax, ecx
        dec eax
        imul rax, rax, 88
        mov rcx, qword[rbp - 72]
        cmp dword[rcx + rax + 52], 0
        jne clink_LBB0_555
        add r13, qword[rbp - 88]
        xor ecx, ecx
clink_LBB0_576:
        cmp rcx, 12
        ja clink_LBB0_555
        mov eax, dword[r11 + rcx]
        test eax, eax
        je clink_LBB0_581
        cmp eax, dword[r14]
        jae clink_LBB0_444
        add eax, dword[r14 + 8]
        mov eax, dword[r10 + 4*rax]
        test eax, eax
        je clink_LBB0_444
        dec eax
        mov dword[r13 + rcx - 3], eax
clink_LBB0_581:
        add rcx, 12
        jmp clink_LBB0_576
clink_LBB0_582:
        inc qword[rbp - 80]
        jmp clink_LBB0_553
clink_LBB0_583:
        lea rdi, [clink_L_str_49]
        call print
        mov esi, dword[rbp - 304]
        mov rdi, qword[rbp - 48]
        call print_name
        lea rdi, [clink_L_str_50]
        call print
        mov rax, qword[rbp - 184]
        mov rdi, qword[rax - 60]
        call print
        lea rdi, [clink_L_str_12]
        call print
        jmp clink_LBB0_444
clink_LBB0_584:
        xor ecx, ecx
        mov ebx, dword[nsym]
clink_LBB0_585:
        cmp ecx, ebx
        jae clink_LBB0_602
        mov eax, ecx
clink_LBB0_587:
        mov edx, eax
        mov rax, qword[rbp - 96]
        movzx eax, byte[rax + rdx]
        cmp eax, 1
        jne clink_LBB0_589
        mov rax, qword[rbp - 96]
        mov byte[rax + rdx], 2
        lea eax, [rdx + 1]
        imul eax, r9d
        mov rdx, qword[rbp - 48]
        mov eax, dword[rdx + rax]
        jmp clink_LBB0_587
clink_LBB0_589:
        cmp eax, 2
        je clink_LBB0_444
        cmp al, 4
        jne clink_LBB0_592
clink_LBB0_591:
        mov sil, 4
        jmp clink_LBB0_598
clink_LBB0_592:
        mov edi, edx
        imul edi, r9d
        add rdi, qword[rbp - 48]
        mov sil, 3
        cmp byte[rdi + r9 - 2], 2
        jne clink_LBB0_598
        cmp byte[rbp - 112], 0
        je clink_LBB0_595
        mov eax, dword[rdi + 12]
        jmp clink_LBB0_596
clink_LBB0_595:
        movzx eax, word[rdi + 12]
        cmp eax, 65533
        ja clink_LBB0_598
clink_LBB0_596:
        test eax, eax
        jne clink_LBB0_598
        cmp dword[rdi + 8], 0
        je clink_LBB0_591
clink_LBB0_598:
        mov rax, qword[rbp - 96]
        mov byte[rax + rdx], sil
        mov eax, ecx
clink_LBB0_599:
        mov eax, eax
        mov rdx, qword[rbp - 96]
        cmp byte[rdx + rax], 2
        jne clink_LBB0_601
        mov rdx, qword[rbp - 96]
        mov byte[rdx + rax], sil
        inc eax
        imul eax, r9d
        mov rdx, qword[rbp - 48]
        mov eax, dword[rdx + rax]
        jmp clink_LBB0_599
clink_LBB0_601:
        lea eax, [rcx + 1]
        imul eax, r9d
        dec eax
        mov rdx, qword[rbp - 48]
        movzx eax, byte[rdx + rax]
        add ecx, eax
        inc ecx
        jmp clink_LBB0_585
clink_LBB0_602:
        mov rax, qword[addrsig]
        mov qword[rbp - 56], rax
        test rax, rax
        je clink_LBB0_626
        mov rsi, qword[rbp - 56]
        mov rax, rsi
        sub rax, qword[groups]
        mov rcx, rax
        mov qword[rbp - 88], rax
        cqo
        push 40
        pop rcx
        idiv rcx
        mov rcx, qword[result]
        mov r12d, dword[rsi + 8]
        mov qword[rbp - 80], rcx
        add r12, rcx
        xor r13d, r13d
        xor edx, edx
clink_LBB0_604:
        mov ecx, dword[nparts]
        cmp r13, rcx
        jae clink_LBB0_618
        imul rcx, r13, 88
        mov rsi, qword[rbp - 72]
        cmp dword[rsi + rcx + 52], 0
        jne clink_LBB0_617
        mov rsi, qword[rbp - 72]
        cmp dword[rsi + rcx + 64], eax
        jne clink_LBB0_617
        mov rsi, qword[rbp - 72]
        lea r14, [rsi + rcx]
        add rcx, rsi
        add rcx, 60
        mov qword[rbp - 96], rcx
        xor r15d, r15d
clink_LBB0_608:
        mov rcx, qword[rbp - 96]
        mov r8d, dword[rcx]
        cmp r15d, r8d
        jae clink_LBB0_617
        xor edi, edi
        xor ecx, ecx
clink_LBB0_610:
        cmp r8d, r15d
        je clink_LBB0_444
        cmp ecx, 21
        ja clink_LBB0_444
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
        js clink_LBB0_610
        mov rcx, qword[rbp - 96]
        cmp edi, dword[rcx + 20]
        jae clink_LBB0_444
        mov rcx, qword[rbp - 96]
        add edi, dword[rcx + 16]
        mov ecx, dword[r10 + 4*rdi]
        test ecx, ecx
        je clink_LBB0_444
        dec ecx
        mov edi, ecx
clink_LBB0_616:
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
        jae clink_LBB0_616
        jmp clink_LBB0_608
clink_LBB0_617:
        inc r13
        jmp clink_LBB0_604
clink_LBB0_618:
        mov rcx, qword[rbp - 56]
        mov dword[rcx], edx
        mov r10, qword[rbp - 80]
        add r10, qword[rbp - 64]
        mov edi, dword[rbp - 88]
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
        movzx r10d, byte[rbp - 112]
        lea rdi, [2*r10 + 18]
        lea r10, [2*r10 + 17]
        xor r11d, r11d
clink_LBB0_619:
        cmp r11d, ebx
        jae clink_LBB0_626
        mov r14d, r11d
        imul r14d, r9d
        add r14, qword[rbp - 48]
        cmp byte[rbp - 112], 0
        je clink_LBB0_622
        mov r15d, dword[r14 + 12]
        jmp clink_LBB0_623
clink_LBB0_622:
        movzx r12d, word[r14 + 12]
        lea r15d, [r12 - 65536]
        cmp r12d, 65534
        cmovb r15d, r12d
clink_LBB0_623:
        cmp r15d, eax
        jne clink_LBB0_625
        mov byte[r14 + rdi], dl
        mov byte[r14 + rdi + 1], cl
        mov byte[r14 + rdi + 2], sil
        mov byte[r14 + rdi + 3], r8b
clink_LBB0_625:
        movzx r14d, byte[r14 + r10]
        add r11d, r14d
        inc r11d
        jmp clink_LBB0_619
clink_LBB0_626:
        xor eax, eax
        mov qword[rbp - 48], rax
        xor r12d, r12d
        mov dword[rbp - 56], 0
clink_LBB0_627:
        mov eax, dword[nparts]
        cmp qword[rbp - 48], rax
        jae clink_LBB0_679
        mov rbx, qword[parts]
        imul r14, qword[rbp - 48], 88
        mov eax, dword[rbx + r14 + 52]
        test rax, rax
        je clink_LBB0_636
        cmp dword[rbx + r14 + 44], 4
        jne clink_LBB0_678
        imul rax, rax, 88
        add rax, rbx
        lea rcx, [rbx + r14]
        add rcx, 8
        mov esi, dword[rcx + 64]
        mov rdx, qword[mapping]
        imul rsi, rsi, 10
        add rsi, 10
        xor r8d, r8d
clink_LBB0_631:
        lea rdi, [r8 + 10]
        cmp rsi, rdi
        je clink_LBB0_678
        mov r9, qword[rcx]
        and r8d, -2
        mov r10d, dword[r9 + r8 + 4]
        cmp r10d, dword[rcx + 72]
        jae clink_LBB0_444
        mov r9, qword[rax - 80]
        mov r9d, dword[r9 + r8 + 4]
        cmp r9d, dword[rax - 8]
        jae clink_LBB0_444
        add r10d, dword[rcx + 68]
        mov r10d, dword[rdx + 4*r10]
        test r10d, r10d
        je clink_LBB0_444
        add r9d, dword[rax - 12]
        mov r8, rdi
        cmp r10d, dword[rdx + 4*r9]
        je clink_LBB0_631
        jmp clink_LBB0_444
clink_LBB0_636:
        mov rcx, qword[groups]
        mov eax, dword[rbx + r14 + 64]
        imul r13, rax, 40
        mov qword[rbp - 64], rcx
        lea rax, [rcx + r13]
        cmp rax, qword[addrsig]
        je clink_LBB0_678
        lea rax, [rbx + r14]
        mov rsi, qword[rax]
        test rsi, rsi
        je clink_LBB0_639
        mov rax, qword[rbp - 64]
        mov eax, dword[rax + r13 + 8]
        add rax, qword[result]
        mov edx, dword[rbx + r14 + 60]
        mov edi, dword[rbx + r14 + 68]
        add rdi, rax
        call copy_bytes
clink_LBB0_639:
        lea r15, [rbx + r14]
        add r15, 72
        mov rax, qword[rbp - 64]
        add rax, r13
        add rax, 12
        mov qword[rbp - 64], rax
        xor r13d, r13d
clink_LBB0_640:
        mov eax, dword[r15]
        cmp r13, rax
        jae clink_LBB0_678
        mov rcx, qword[r15 - 64]
        imul edi, r13d, 10
        lea rsi, [rcx + rdi]
        mov edx, dword[rcx + rdi]
        mov eax, dword[rcx + rdi + 4]
        movzx ecx, word[rcx + rdi + 8]
        mov r8, qword[rbp - 64]
        mov ebx, dword[r8]
        lea edi, [rbx + 10]
        add rbx, qword[result]
        mov dword[r8], edi
        test ecx, ecx
        je clink_LBB0_646
        mov edi, dword[machine]
        cmp ecx, 15
        jne clink_LBB0_648
        cmp edi, 34404
        jne clink_LBB0_648
        test r13, r13
        je clink_LBB0_444
        cmp word[rsi - 2], 14
        jne clink_LBB0_444
clink_LBB0_646:
        mov rdi, rbx
        push 10
        pop rdx
        call copy_bytes
clink_LBB0_647:
        inc r13
        jmp clink_LBB0_640
clink_LBB0_648:
        cmp edi, 332
        jne clink_LBB0_654
        cmp ecx, 20
        ja clink_LBB0_444
        mov esi, 591366
        bt esi, ecx
        jb clink_LBB0_657
        mov esi, 1185984
        bt esi, ecx
        jae clink_LBB0_659
        push 4
        jmp clink_LBB0_653
clink_LBB0_654:
        cmp cx, 16
        ja clink_LBB0_444
        push 8
        pop rsi
        cmp ecx, 1
        je clink_LBB0_660
        cmp ecx, 10
        jne clink_LBB0_658
clink_LBB0_657:
        push 2
clink_LBB0_653:
        pop rsi
        jmp clink_LBB0_660
clink_LBB0_658:
        xor esi, esi
        cmp ecx, 12
        setne sil
        lea esi, [rsi + 2*rsi]
        inc esi
        jmp clink_LBB0_660
clink_LBB0_659:
        mov esi, 303104
        bt esi, ecx
        push 1
        pop rsi
        jae clink_LBB0_444
clink_LBB0_660:
        mov r8d, dword[r15 - 12]
        sub r8d, edx
        jb clink_LBB0_444
        cmp esi, r8d
        ja clink_LBB0_444
        add edx, dword[r15 - 4]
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
        jne clink_LBB0_666
        cmp edi, 332
        jne clink_LBB0_666
        cmp eax, -1
        jne clink_LBB0_666
        or dword[rbx + 4], -1
        jmp clink_LBB0_647
clink_LBB0_666:
        cmp eax, dword[r15 + 8]
        jae clink_LBB0_444
        mov rcx, qword[mapping]
        add eax, dword[r15 + 4]
        mov eax, dword[rcx + 4*rax]
        mov dword[rbp - 96], eax
        test eax, eax
        je clink_LBB0_444
        dec dword[rbp - 96]
        cmp byte[strict], 1
        jne clink_LBB0_676
        mov rax, qword[weak_state]
        mov ecx, dword[rbp - 96]
        mov qword[rbp - 80], rcx
        cmp byte[rax + rcx], 4
        jne clink_LBB0_676
        cmp dword[rbp - 56], 0
        jne clink_LBB0_672
        lea rdi, [clink_L_str_39]
        call print
clink_LBB0_672:
        movzx eax, byte[out_stride]
        lea edi, [2*rax + 18]
        imul edi, dword[rbp - 96]
        add rdi, qword[symtab]
        lea rsi, [rbp - 304]
        call sym_name
clink_LBB0_673:
        mov r14d, r12d
        lea r12d, [r14 + 1]
        cmp r12d, dword[rbp - 152]
        jae clink_LBB0_675
        mov ecx, r12d
        imul rcx, rcx, 48
        lea rdx, [mods]
        mov rsi, qword[rbp - 48]
        cmp dword[rcx + rdx + 28], esi
        jbe clink_LBB0_673
clink_LBB0_675:
        mov esi, dword[rbp - 304]
        mov rdi, rax
        call print_name
        lea rdi, [clink_L_str_40]
        call print
        mov eax, r14d
        imul rax, rax, 48
        lea rcx, [mods]
        mov rdi, qword[rax + rcx + 16]
        call print
        lea rdi, [clink_L_str_12]
        call print
        mov rax, qword[weak_state]
        mov rcx, qword[rbp - 80]
        mov byte[rax + rcx], 5
        push 1
        pop rax
        mov dword[rbp - 56], eax
        jmp clink_LBB0_677
clink_LBB0_676:
        mov r14d, r12d
clink_LBB0_677:
        mov eax, dword[rbp - 96]
        mov dword[rbx + 4], eax
        mov r12d, r14d
        jmp clink_LBB0_647
clink_LBB0_678:
        inc qword[rbp - 48]
        jmp clink_LBB0_627
clink_LBB0_679:
        cmp dword[rbp - 56], 0
        jne clink_LBB0_444
        mov rsi, qword[result]
        lea rcx, [rsi + 12]
        lea rax, [rsi + 52]
        cmp byte[rbp - 104], 0
        cmovne rcx, rax
        mov eax, dword[nsym]
        mov dword[rcx], eax
        mov ecx, dword[str_start]
        mov edx, dword[out_used]
        sub edx, ecx
        mov dword[rsi + rcx], edx
        cmp eax, dword[nmap]
        jae clink_LBB0_682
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
clink_LBB0_682:
        cmp byte[verbose], 1
        jne clink_LBB0_684
        cmp dword[machine], 332
        lea rax, [clink_L_str_41]
        lea rdi, [clink_L_str_42]
        cmove rdi, rax
        call print
        lea rax, [clink_L_str_43]
        lea rdi, [clink_L_str_44]
        cmp byte[rbp - 104], 0
        cmovne rdi, rax
        call print
        mov edi, dword[nsecs]
        call print_num
        lea rdi, [clink_L_str_45]
        call print
        mov edi, dword[nsym]
        call print_num
        lea rdi, [clink_L_str_46]
        call print
        mov edi, dword[out_used]
        call print_num
        lea rdi, [clink_L_str_47]
        call print
clink_LBB0_684:
        xor r15d, r15d
        push 6
        pop rdi
        mov rsi, qword[rbp - 240]
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
        test rax, rax
        jne clink_LBB0_690
        mov r12d, 16384
        push 7
        pop rbx
clink_LBB0_686:
        mov r14d, dword[out_used]
        sub r14d, r15d
        jbe clink_LBB0_688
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
        je clink_LBB0_686
        jmp clink_LBB0_689
clink_LBB0_688:
        push 8
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
        test rax, rax
        je clink_LBB0_691
clink_LBB0_689:
        push 9
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call clink_mutate
clink_LBB0_690:
        lea rdi, [clink_L_str_14]
        jmp clink_LBB0_334
clink_LBB0_691:
        cmp byte[verbose], 1
        jne clink_LBB0_62
        lea rdi, [clink_L_str_15]
        call print
        mov rdi, qword[rbp - 240]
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
        lea r9, [rdx + 1]
        cmp r8b, byte[rsi + rdx]
        mov rdx, r9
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
        je clink_LBB9_43
        mov ecx, 262144
        sub ecx, dword[nparts]
        cmp r12d, ecx
        ja clink_LBB9_43
        mov ecx, dword[r15 + 24]
        mov edx, 1048576
        sub edx, dword[nmap]
        cmp ecx, edx
        ja clink_LBB9_43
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
        jne clink_LBB9_5
        mov byte[out_stride], 1
clink_LBB9_5:
        add r13d, esi
        sub edi, r14d
        mov rbx, qword[rbp - 56]
        lea eax, [rbx + 7]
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
        mov dword[rbp - 88], edi
        mov dword[rbp - 80], esi
        mov edi, ebx
        xor esi, esi
        mov edx, r13d
        call claim
        test eax, eax
        je clink_LBB9_8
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
        je clink_LBB9_43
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
clink_LBB9_12:
        cmp rax, r13
        je clink_LBB9_13
        mov qword[rbp - 88], rax
        imul r12d, eax, 40
        add r12, qword[rbp - 80]
        mov rdi, r12
        push 8
        pop rsi
        call bounded
        mov dword[rbp - 72], eax
        test eax, eax
        je clink_LBB9_42
        mov ecx, eax
        cmp byte[r12], 47
        mov rax, r12
        jne clink_LBB9_21
        mov rax, qword[rbp - 112]
        and eax, -8
        add rax, qword[rbp - 80]
        mov ecx, ecx
        xor esi, esi
        push 1
        pop rdx
clink_LBB9_17:
        cmp rcx, rdx
        je clink_LBB9_20
        movzx edi, byte[rax + rdx]
        lea r8d, [rdi - 58]
        cmp r8b, -10
        jb clink_LBB9_42
        imul esi, esi, 10
        add esi, edi
        add esi, -48
        inc rdx
        jmp clink_LBB9_17
clink_LBB9_20:
        mov rdi, r15
        lea rdx, [rbp - 72]
        call long_name
        test rax, rax
        je clink_LBB9_42
clink_LBB9_21:
        mov r13d, dword[r12 + 36]
        mov ecx, r13d
        not ecx
        test ecx, 15728640
        je clink_LBB9_42
        cmp word[r12 + 34], 0
        jne clink_LBB9_42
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
        jns clink_LBB9_25
        test r9d, r9d
        je clink_LBB9_26
clink_LBB9_25:
        mov rdi, qword[rbp - 56]
        mov esi, r9d
        mov edx, dword[rbp - 64]
        mov ebx, r13d
        mov r13, r9
        call claim
        mov r9, r13
        mov r13d, ebx
        test eax, eax
        je clink_LBB9_42
clink_LBB9_26:
        mov esi, dword[r12 + 24]
        movzx r11d, word[r12 + 32]
        test byte[r12 + 39], 1
        jne clink_LBB9_27
        mov ebx, esi
        test r11d, r11d
        jne clink_LBB9_35
        xor r11d, r11d
        mov byte[rbp - 41], 1
        mov ebx, esi
        jmp clink_LBB9_41
clink_LBB9_27:
        mov rax, qword[rbp - 56]
        sub eax, esi
        setb cl
        cmp r11d, 65535
        jne clink_LBB9_42
        cmp esi, dword[rbp - 60]
        jb clink_LBB9_42
        test cl, cl
        jne clink_LBB9_42
        cmp eax, 10
        jb clink_LBB9_42
        mov r11d, dword[r14 + rsi]
        cmp r11d, 65536
        jb clink_LBB9_42
        cmp dword[r14 + rsi + 4], 0
        jne clink_LBB9_42
        cmp word[r14 + rsi + 8], 0
        jne clink_LBB9_42
        dec r11d
        lea ebx, [rsi + 10]
clink_LBB9_35:
        cmp ebx, dword[rbp - 60]
        jb clink_LBB9_42
        mov rax, qword[rbp - 56]
        sub eax, ebx
        jb clink_LBB9_42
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
        jne clink_LBB9_42
        cmp r11d, eax
        ja clink_LBB9_42
clink_LBB9_41:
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
        je clink_LBB9_42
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
        jmp clink_LBB9_12
clink_LBB9_8:
        xor eax, eax
        jmp clink_LBB9_43
clink_LBB9_42:
        xor eax, eax
        mov rcx, qword[rbp - 88]
        cmp rcx, qword[rbp - 104]
        setae al
clink_LBB9_43:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB9_13:
        push 1
        pop rax
        jmp clink_LBB9_43
track_modules:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
clink_LBB10_1:
        mov ecx, dword[tracked]
        mov eax, dword[module_count]
        cmp ecx, eax
        jae clink_LBB10_2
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
clink_LBB10_4:
        mov ecx, dword[r14]
        cmp rsi, rcx
        jae clink_LBB10_5
        mov byte[rdx + rsi], 0
        inc rsi
        jmp clink_LBB10_4
clink_LBB10_5:
        lea rcx, [mods]
        lea rsi, [rcx + rdi]
        mov qword[rbp - 56], rsi
        mov qword[rbp - 64], rdi
        mov esi, dword[rdi + rcx + 28]
        mov rdi, qword[parts]
        mov r8d, dword[machine]
clink_LBB10_6:
        cmp rsi, rax
        jae clink_LBB10_7
        imul rcx, rsi, 88
        lea r9, [rdi + rcx]
        add r9, 72
        xor r10d, r10d
        xor r11d, r11d
clink_LBB10_17:
        mov ecx, dword[r9]
        cmp r11, rcx
        jae clink_LBB10_28
        cmp r8d, 34404
        sete r12b
        mov rbx, qword[r9 - 64]
        mov r15d, r10d
        and r15d, -2
        movzx r13d, word[rbx + r15 + 8]
        cmp r13w, 15
        sete cl
        test r13w, r13w
        je clink_LBB10_27
        and cl, r12b
        jne clink_LBB10_27
        mov ebx, dword[rbx + r15 + 4]
        cmp r13w, 20
        jne clink_LBB10_23
        cmp r8d, 332
        jne clink_LBB10_23
        cmp ebx, -1
        je clink_LBB10_27
clink_LBB10_23:
        cmp ebx, dword[r14]
        jae clink_LBB10_24
        mov byte[rdx + rbx], 1
clink_LBB10_27:
        inc r11
        add r10, 10
        jmp clink_LBB10_17
clink_LBB10_28:
        inc rsi
        jmp clink_LBB10_6
clink_LBB10_7:
        lea rax, [mods]
        mov rcx, qword[rbp - 64]
        lea r12, [rcx + rax]
        add r12, 40
        xor r13d, r13d
clink_LBB10_8:
        mov ecx, dword[r14]
        sub ecx, r13d
        jbe clink_LBB10_1
        mov eax, dword[r12]
        mov esi, eax
        imul esi, r13d
        mov rdx, qword[rbp - 56]
        add rsi, qword[rdx]
        lea edx, [rax - 1]
        movzx r15d, byte[rdx + rsi]
        cmp ecx, r15d
        jbe clink_LBB10_24
        lea ecx, [rax - 2]
        cmp byte[rsi + rcx], 2
        jne clink_LBB10_36
        cmp eax, 20
        jne clink_LBB10_29
        mov eax, dword[rsi + 12]
        jmp clink_LBB10_13
clink_LBB10_29:
        movzx eax, word[rsi + 12]
        cmp eax, 65533
        ja clink_LBB10_30
clink_LBB10_13:
        test eax, eax
        jne clink_LBB10_30
        cmp dword[rsi + 8], 0
        je clink_LBB10_15
clink_LBB10_30:
        xor ebx, ebx
clink_LBB10_31:
        mov rdi, qword[rbp - 56]
        lea rdx, [rbp - 44]
        call input_name
        test rax, rax
        je clink_LBB10_24
        mov edx, dword[rbp - 44]
        test edx, edx
        je clink_LBB10_24
        lea rdi, [symbols]
        mov rsi, rax
        push 1
        pop rcx
        call lookup
        test rax, rax
        sete cl
        or bl, cl
        je clink_LBB10_34
        test rax, rax
        jne clink_LBB10_36
        jmp clink_LBB10_24
clink_LBB10_34:
        mov dword[rax + 12], 1
clink_LBB10_36:
        add r13d, r15d
        inc r13d
        jmp clink_LBB10_8
clink_LBB10_15:
        mov rax, qword[regions]
        mov ecx, r13d
        mov bl, 1
        cmp byte[rax + rcx], 0
        jne clink_LBB10_31
        jmp clink_LBB10_36
clink_LBB10_24:
        xor eax, eax
clink_LBB10_25:
        add rsp, 24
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
        jmp clink_LBB10_25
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
        lea rdi, [clink_L_str_30]
        call print
        mov rdi, r12
        call print
        lea rdi, [clink_L_str_31]
        call print
        mov rdi, r15
        call print
        test r14, r14
        je clink_LBB12_2
        lea rdi, [clink_L_str_32]
        call print
        mov rdi, qword[r14]
        mov esi, dword[r14 + 16]
        call print_name
        lea rdi, [clink_L_str_33]
        call print
clink_LBB12_2:
        test rbx, rbx
        je clink_LBB12_4
        lea rdi, [clink_L_str_34]
        call print
        mov rdi, qword[rbx]
        mov esi, dword[rbx + 8]
        call print_name
clink_LBB12_4:
        lea rdi, [clink_L_str_12]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp print
member_name:
        push rbp
        mov rbp, rsp
        lea ecx, [rsi - 256]
        xor eax, eax
        cmp ecx, -255
        jb clink_LBB13_18
        mov ecx, esi
        cmp byte[rdi + rcx - 1], 47
        jne clink_LBB13_2
clink_LBB13_18:
        pop rbp
        ret
clink_LBB13_2:
        xor edx, edx
clink_LBB13_3:
        cmp edx, esi
        jae clink_LBB13_17
        mov r8d, edx
clink_LBB13_5:
        cmp rcx, r8
        je clink_LBB13_13
        mov r9b, byte[rdi + r8]
        cmp r9b, 47
        je clink_LBB13_12
        xor eax, eax
        cmp r9b, 32
        jb clink_LBB13_18
        cmp r9b, 58
        je clink_LBB13_18
        movzx r9d, r9b
        cmp r9d, 92
        je clink_LBB13_18
        cmp r9d, 127
        je clink_LBB13_18
        inc r8
        jmp clink_LBB13_5
clink_LBB13_13:
        xor eax, eax
        mov r8d, ecx
        jmp clink_LBB13_14
clink_LBB13_12:
        cmp r8, rcx
        setb al
clink_LBB13_14:
        cmp r8d, edx
        je clink_LBB13_17
        lea r9d, [r8 - 1]
        movzx r9d, byte[rdi + r9]
        cmp r9d, 46
        je clink_LBB13_19
        cmp r9d, 32
        jne clink_LBB13_20
        jmp clink_LBB13_17
clink_LBB13_19:
        lea r9d, [rdx + 1]
        cmp r8d, r9d
        sete r9b
        and al, r9b
        cmp al, 1
        jne clink_LBB13_17
clink_LBB13_20:
        inc r8d
        mov edx, r8d
        jmp clink_LBB13_3
clink_LBB13_17:
        xor eax, eax
        cmp edx, esi
        setae al
        jmp clink_LBB13_18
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
        jb clink_LBB14_18
        mov r12d, r8d
        mov dword[rbp - 80], ecx
        mov qword[rbp - 64], rdi
        mov esi, r15d
        mov edx, r8d
        call directory_word
        sub r13d, eax
        jae clink_LBB14_2
clink_LBB14_18:
        mov eax, r14d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clink_LBB14_2:
        mov ecx, eax
        xor r14d, r14d
        xor edx, edx
        div ebx
        test edx, edx
        jne clink_LBB14_18
        cmp eax, 1048576
        ja clink_LBB14_18
        mov dword[rbp - 72], eax
        mov eax, r15d
        add rax, qword[rbp - 64]
        mov dword[rbp - 44], ecx
        mov ecx, ecx
        mov qword[rbp - 96], rax
        mov qword[rbp - 56], rcx
        lea rdi, [rax + rcx]
        mov esi, r15d
        mov edx, r12d
        call directory_word
        mov edi, eax
        mov eax, r13d
        sub eax, edi
        jb clink_LBB14_18
        cmp eax, 7
        ja clink_LBB14_18
        mov eax, ebx
        mov rdx, qword[rbp - 64]
        add rdx, rax
        mov rsi, qword[rbp - 56]
        add rsi, rdx
        test edi, edi
        je clink_LBB14_8
        lea eax, [rdi - 1]
        cmp byte[rsi + rax], 0
        jne clink_LBB14_18
clink_LBB14_8:
        mov eax, edi
        mov ecx, r13d
clink_LBB14_9:
        cmp rax, rcx
        jae clink_LBB14_11
        cmp byte[rsi + rax], 0
        lea rax, [rax + 1]
        je clink_LBB14_9
        jmp clink_LBB14_18
clink_LBB14_11:
        mov qword[rbp - 88], rdi
        mov qword[rbp - 56], rsi
        mov qword[rbp - 64], rdx
        mov dword[rbp - 76], r12d
        mov edi, dword[rbp - 72]
        call start_directory
        xor ecx, ecx
clink_LBB14_12:
        mov r12d, ecx
        cmp ecx, dword[rbp - 44]
        jae clink_LBB14_17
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
        jbe clink_LBB14_17
        test r13d, r13d
        je clink_LBB14_16
        lea eax, [r13 - 1]
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + rax], 0
        jne clink_LBB14_17
clink_LBB14_16:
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
        jne clink_LBB14_12
clink_LBB14_17:
        xor r14d, r14d
        cmp r12d, dword[rbp - 44]
        setae r14b
        jmp clink_LBB14_18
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
clink_LBB15_1:
        mov rax, qword[r14 + 8]
        mov ecx, dword[r14 + 16]
        and ecx, r15d
        mov edx, dword[rax + 4*rcx]
        test edx, edx
        jne clink_LBB15_6
        cmp dword[rbp - 44], 0
        je clink_LBB15_3
        mov edx, dword[r14 + 20]
        cmp rdx, 1048576
        je clink_LBB15_3
        lea esi, [rdx + 1]
        mov dword[r14 + 20], esi
        mov dword[rax + 4*rcx], esi
        mov rsi, qword[r14]
        shl rdx, 4
        mov qword[rsi + rdx], r12
        mov dword[rsi + rdx + 8], r13d
        and dword[rsi + rdx + 12], 0
        mov edx, dword[rax + 4*rcx]
clink_LBB15_6:
        mov rbx, qword[r14]
        mov eax, edx
        shl rax, 4
        cmp dword[rbx + rax - 8], r13d
        jne clink_LBB15_8
        add rbx, rax
        mov rdi, qword[rbx - 16]
        mov rsi, r12
        mov edx, r13d
        call equal_bytes
        test eax, eax
        jne clink_LBB15_9
clink_LBB15_8:
        inc r15d
        jmp clink_LBB15_1
clink_LBB15_3:
        xor eax, eax
        jmp clink_LBB15_10
clink_LBB15_9:
        add rbx, -16
        mov rax, rbx
clink_LBB15_10:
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
clink_LBB16_1:
        mov eax, ecx
        lea ecx, [rax + rax]
        cmp eax, edi
        jb clink_LBB16_1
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
        je clink_LBB17_2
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
clink_LBB17_2:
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
        jb clink_LBB18_1
        mov eax, dword[rdi + 36]
        sub eax, esi
        jbe clink_LBB18_1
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
        jmp clink_LBB18_4
clink_LBB18_1:
        xor ebx, ebx
clink_LBB18_4:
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
clink_LBB19_1:
        cmp rcx, rax
        je clink_LBB19_4
        cmp byte[rdi + rax], 0
        je clink_LBB19_5
        inc rax
        jmp clink_LBB19_1
clink_LBB19_4:
        mov eax, ecx
clink_LBB19_5:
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
clink_LBB20_1:
        test ebx, ebx
        je clink_LBB20_4
        mov r15d, ebx
        mov rdi, r14
        mov rsi, r15
        call console_out
        test rax, rax
        jle clink_LBB20_4
        add r14, rax
        sub ebx, eax
        cmp rax, r15
        jle clink_LBB20_1
clink_LBB20_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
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
clink_LBB21_1:
        cmp ecx, eax
        ja clink_LBB21_2
        mov eax, ecx
        and dword[rdx + 4*rax], 0
        inc ecx
        mov eax, dword[library+16]
        jmp clink_LBB21_1
clink_LBB21_2:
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
        jb clink_LBB22_32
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
        je clink_LBB22_3
        cmp ecx, 332
        jne clink_LBB22_32
clink_LBB22_3:
        mov edx, dword[machine]
        test edx, edx
        je clink_LBB22_5
        cmp edx, ecx
        jne clink_LBB22_32
clink_LBB22_5:
        test ax, ax
        je clink_LBB22_6
        cmp word[rbx + 16], 0
        jne clink_LBB22_32
        movzx eax, word[rbx + 18]
        test ax, 8194
        jne clink_LBB22_32
        movzx ecx, word[rbx + 2]
        cmp ecx, 65279
        ja clink_LBB22_32
        push 18
        pop r13
        push 12
        pop rax
        push 8
        pop rdx
clink_LBB22_19:
        mov r9d, dword[rbx + rax]
        mov esi, dword[rbx + rdx]
        mov dword[rdi + 40], r13d
        test ecx, ecx
        je clink_LBB22_32
        mov eax, r14d
        sub eax, r12d
        push 40
        pop r8
        xor edx, edx
        div r8d
        cmp ecx, eax
        jbe clink_LBB22_22
clink_LBB22_21:
        xor r15d, r15d
        jmp clink_LBB22_32
clink_LBB22_6:
        cmp r14d, 56
        jb clink_LBB22_32
        cmp word[rbx + 2], -1
        jne clink_LBB22_32
        cmp word[rbx + 4], 2
        jne clink_LBB22_32
        mov qword[rbp - 48], rdi
        lea rdi, [rbx + 12]
        lea rsi, [big_uuid]
        push 16
        pop rdx
        call equal_bytes
        test eax, eax
        je clink_LBB22_32
        cmp dword[rbx + 28], 0
        jne clink_LBB22_32
        cmp dword[rbx + 32], 0
        jne clink_LBB22_32
        cmp dword[rbx + 36], 0
        jne clink_LBB22_32
        cmp dword[rbx + 40], 0
        jne clink_LBB22_32
        mov ecx, dword[rbx + 44]
        push 52
        pop rax
        push 48
        pop rdx
        mov rdi, qword[rbp - 48]
        jmp clink_LBB22_19
clink_LBB22_22:
        test rsi, rsi
        je clink_LBB22_26
        imul eax, ecx, 40
        add eax, r12d
        cmp esi, eax
        jb clink_LBB22_21
        lea eax, [r14 - 4]
        cmp eax, esi
        jb clink_LBB22_21
        sub eax, esi
        xor r15d, r15d
        xor edx, edx
        div r13d
        cmp r9d, eax
        jbe clink_LBB22_27
        jmp clink_LBB22_32
clink_LBB22_26:
        test r9d, r9d
        jne clink_LBB22_21
clink_LBB22_27:
        lea rax, [rbx + rsi]
        imul r13d, r9d
        add r13, rax
        mov qword[rdi], rax
        mov dword[rdi + 24], r9d
        mov qword[rdi + 8], r13
        test rsi, rsi
        je clink_LBB22_28
        mov eax, dword[r13]
        mov dword[rdi + 36], eax
        cmp rax, 4
        jb clink_LBB22_21
        mov edx, r14d
        add rdx, rbx
        sub rdx, r13
        mov r15d, 0
        cmp rdx, rax
        jge clink_LBB22_31
        jmp clink_LBB22_32
clink_LBB22_28:
        and dword[rdi + 36], 0
clink_LBB22_31:
        mov r15d, ecx
clink_LBB22_32:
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
        ja clink_LBB23_7
        mov rsi, rdi
        test rdi, rdi
        je clink_LBB23_7
        test r14d, r14d
        je clink_LBB23_7
        lea rdi, [library]
        push 1
        pop r15
        mov ecx, r15d
        call lookup
        test rax, rax
        je clink_LBB23_7
        cmp dword[rax + 12], 0
        jne clink_LBB23_6
        mov dword[rax + 12], r14d
clink_LBB23_6:
        mov ebx, r15d
clink_LBB23_7:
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
        je clink_LBB24_4
        cmp r14d, 8
        jne clink_LBB24_7
        cmp dword[rbx + 4], 0
        jne clink_LBB24_3
clink_LBB24_7:
        mov eax, dword[rbx]
        jmp clink_LBB24_8
clink_LBB24_4:
        cmp r14d, 8
        jne clink_LBB24_6
        mov rdi, rbx
        call be32
        test eax, eax
        je clink_LBB24_6
clink_LBB24_3:
        push -1
        pop rax
clink_LBB24_8:
        pop rbx
        pop r14
        pop rbp
        ret
clink_LBB24_6:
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
clink_LBB25_1:
        cmp edx, eax
        jae clink_LBB25_5
        lea r8d, [rdx + rax]
        shr r8d, 1
        mov r9, r8
        shl r9, 5
        cmp dword[rcx + r9 + 20], edi
        jb clink_LBB25_3
        mov eax, r8d
        jmp clink_LBB25_1
clink_LBB25_3:
        inc r8d
        mov edx, r8d
        jmp clink_LBB25_1
clink_LBB25_5:
        xor eax, eax
        cmp edx, esi
        jae clink_LBB25_7
        mov esi, edx
        shl rsi, 5
        inc edx
        xor eax, eax
        cmp dword[rcx + rsi + 20], edi
        cmove eax, edx
clink_LBB25_7:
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
        jne clink_LBB27_3
        mov r14, rsi
        lea rsi, [clink_L_str_38]
        push 8
        pop rdx
        mov rdi, rbx
        call equal_bytes
        test eax, eax
        je clink_LBB27_3
        mov dword[r14], 7
        inc rbx
clink_LBB27_3:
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
clink_LBB28_1:
        cmp eax, edx
        je clink_LBB28_3
        movzx esi, byte[rdi + rdx]
        xor ecx, esi
        imul ecx, ecx, 16777619
        inc rdx
        jmp clink_LBB28_1
clink_LBB28_3:
        mov eax, ecx
        shr eax, 16
        xor eax, ecx
        pop rbp
        ret
claim:
        push 1
        pop rax
        test edx, edx
        je clink_LBB29_3
        sub edi, esi
        jb clink_LBB29_2
        cmp edi, edx
        jb clink_LBB29_2
        push rbp
        mov rbp, rsp
        push rbx
        mov r9, qword[regions]
        push 8
        pop r10
        push -1
        pop r11
clink_LBB29_6:
        test edx, edx
        je clink_LBB29_9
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
        jne clink_LBB29_8
        or bl, r8b
        mov byte[r9 + rcx], bl
        add esi, edi
        sub edx, edi
        jmp clink_LBB29_6
clink_LBB29_2:
        xor eax, eax
clink_LBB29_3:
        ret
clink_LBB29_8:
        xor eax, eax
clink_LBB29_9:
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
        jb clink_LBB30_3
        add ecx, r14d
        mov dword[out_used], ecx
        test r14, r14
        je clink_LBB30_3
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
clink_LBB30_3:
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
        je clink_LBB31_2
        push 8
        pop rsi
        mov rdi, r14
        call bounded
        jmp clink_LBB31_3
clink_LBB31_2:
        mov eax, dword[str_start]
        add rax, qword[result]
        mov r14d, dword[r14 + 4]
        add r14, rax
        mov rdi, r14
        call length
clink_LBB31_3:
        mov dword[rbx], eax
        mov rax, r14
        pop rbx
        pop r14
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
set_section:
        push rbp
        mov rbp, rsp
        cmp byte[out_stride], 1
        jne clink_LBB33_2
        mov eax, esi
        shr eax, 16
        mov byte[rdi + 14], al
        mov eax, esi
        shr eax, 24
        mov byte[rdi + 15], al
clink_LBB33_2:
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
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,110,97,109,101,32,116,97,98,108,101,0
clink_L_str_23:
        db 35,49,47,0
clink_L_str_24:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,110,97,109,101,32,111,102,102,115,101,116,0
clink_L_str_25:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,32,110,97,109,101,0
clink_L_str_26:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,105,110,100,101,120,0
clink_L_str_27:
        db 115,116,97,108,101,32,97,114,99,104,105,118,101,32,105,110,100,101,120,0
clink_L_str_28:
        db 105,110,118,97,108,105,100,32,97,114,99,104,105,118,101,32,109,101,109,98,101,114,0
clink_L_str_29:
        db 69,120,116,114,97,99,116,32,0
clink_L_str_30:
        db 99,108,105,110,107,58,32,0
clink_L_str_31:
        db 58,32,0
clink_L_str_32:
        db 40,0
clink_L_str_33:
        db 41,0
clink_L_str_34:
        db 32,102,111,114,32,0
clink_L_str_35:
        db 32,83,79,82,84,69,68,0
clink_L_str_36:
        db 95,95,46,83,89,77,68,69,70,0
clink_L_str_37:
        db 95,95,46,83,89,77,68,69,70,95,54,52,0
        align 16
big_uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
clink_L_str_38:
        db 95,69,88,80,79,82,84,83,0
clink_L_str_39:
        db 85,110,100,101,102,105,110,101,100,32,115,121,109,98,111,108,115,32,102,111,117,110,100,44,32,97,98,111,114,116,105,110,103,10,85,110,100,101,102,105,110,101,100,58,10,0
clink_L_str_40:
        db 32,114,101,102,101,114,101,110,99,101,100,32,98,121,32,0
clink_L_str_41:
        db 105,51,56,54,32,0
clink_L_str_42:
        db 65,77,68,54,52,32,0
clink_L_str_43:
        db 66,105,103,79,98,106,58,32,0
clink_L_str_44:
        db 67,79,70,70,58,32,0
clink_L_str_45:
        db 32,115,101,99,116,105,111,110,115,44,32,0
clink_L_str_46:
        db 32,115,121,109,98,111,108,32,114,101,99,111,114,100,115,44,32,0
clink_L_str_47:
        db 32,98,121,116,101,115,10,0
clink_L_str_48:
        db 46,108,108,118,109,95,97,100,100,114,115,105,103,0
clink_L_str_49:
        db 99,108,105,110,107,58,32,100,117,112,108,105,99,97,116,101,32,101,120,116,101,114,110,97,108,32,100,101,102,105,110,105,116,105,111,110,58,32,0
clink_L_str_50:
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
