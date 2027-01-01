; Generated native x86-64 assembly.
        align 16
weather_LCPI0_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
weather_LCPI0_1:
        dq 0x3ff0000000000000
weather_LCPI0_2:
        dq 0x4024000000000000
weather_LCPI0_3:
        dq 0xbff0000000000000
weather_LCPI0_4:
        dq 0x0000000000000000
json_parse_ex:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        and qword[rbp - 96], 0
        pxor xmm0, xmm0
        movdqa dqword[rbp - 128], xmm0
        movdqa dqword[rbp - 144], xmm0
        movdqa dqword[rbp - 160], xmm0
        movdqa dqword[rbp - 176], xmm0
        movdqa dqword[rbp - 192], xmm0
        movdqa dqword[rbp - 208], xmm0
        cmp rdx, 3
        jb weather_LBB0_5
        cmp byte[rsi], -17
        jne weather_LBB0_5
        cmp byte[rsi + 1], -69
        jne weather_LBB0_5
        cmp byte[rsi + 2], -65
        jne weather_LBB0_5
        add rsi, 3
        add rdx, -3
weather_LBB0_5:
        lea r10, [rsi + rdx]
        movups xmm1, dqword[rdi]
        movups xmm2, dqword[rdi + 16]
        movups xmm3, dqword[rdi + 32]
        lea rcx, [rbp - 208]
        movups dqword[rcx + 40], xmm2
        movups dqword[rcx + 56], xmm3
        movups dqword[rcx + 24], xmm1
        movdqu xmm1, dqword[rcx + 40]
        pcmpeqd xmm0, xmm1
        pshufd xmm2, xmm0, 177
        pand xmm2, xmm0
        lea rax, [default_free]
        movq xmm0, rax
        lea rax, [default_alloc]
        movq xmm3, rax
        punpcklqdq xmm3, xmm0
        pand xmm3, xmm2
        pandn xmm2, xmm1
        por xmm2, xmm3
        movdqu dqword[rcx + 40], xmm2
        mov dword[rcx + 8], -9
        mov qword[rcx + 16], -9
        lea rax, [rsi + rdx - 1]
        mov qword[rbp - 264], rax
        push 1
        pop rcx
        pxor xmm2, xmm2
        pxor xmm0, xmm0
        movdqa dqword[rbp - 256], xmm0
        movq qword[rbp - 112], xmm0
        mov r11d, 9217
        mov qword[rbp - 80], rsi
weather_LBB0_6:
        mov dword[rbp - 136], ecx
        test ecx, ecx
        js weather_LBB0_230
        and qword[rbp - 104], 0
        and qword[rbp - 64], 0
        mov dword[rbp - 120], 1
        xor edi, edi
        mov r13, rsi
        push 8
        pop rbx
        xor r8d, r8d
weather_LBB0_8:
        mov qword[rbp - 128], r13
        cmp r13, r10
        je weather_LBB0_16
        mov r14b, byte[r13]
        test bl, 32
        je weather_LBB0_17
        test r14b, r14b
        je weather_LBB0_229
        mov eax, 0
        cmp r8d, dword[rbp - 200]
        ja weather_LBB0_230
        movzx eax, r14b
        mov ecx, r8d
        test bl, 16
        jne weather_LBB0_35
        cmp eax, 34
        je weather_LBB0_69
        cmp eax, 92
        jne weather_LBB0_59
        or rbx, 16
        jmp weather_LBB0_136
weather_LBB0_16:
        xor r14d, r14d
        test bl, 32
        jne weather_LBB0_229
weather_LBB0_17:
        test byte[rbp - 176], 1
        movzx eax, r14b
        jne weather_LBB0_26
weather_LBB0_18:
        test bl, bl
        js weather_LBB0_31
        movsx ecx, r14b
        test bl, 8
        jne weather_LBB0_50
        mov r15, qword[rbp - 64]
        mov r12d, dword[r15 + 8]
        lea edx, [r12 - 3]
        cmp edx, 2
        jae weather_LBB0_61
        add ecx, -48
        cmp ecx, 9
        ja weather_LBB0_76
        addsd xmm2, qword[weather_LCPI0_1]
        cvtsi2sd xmm0, ecx
        cmp r12d, 3
        je weather_LBB0_121
        mov eax, ebx
        and eax, 1024
        jne weather_LBB0_121
        test bx, bx
        js weather_LBB0_141
        movsd xmm1, qword[r15 + 16]
        mulsd xmm1, qword[weather_LCPI0_2]
        addsd xmm1, xmm0
        movsd qword[r15 + 16], xmm1
        jmp weather_LBB0_136
weather_LBB0_26:
        test bx, 24576
        je weather_LBB0_43
        bt ebx, 13
        jb weather_LBB0_56
        bt ebx, 14
        jae weather_LBB0_18
        cmp r14b, 42
        je weather_LBB0_81
weather_LBB0_30:
        test eax, eax
        jne weather_LBB0_136
        jmp weather_LBB0_229
weather_LBB0_31:
        cmp r14b, 9
        je weather_LBB0_136
        cmp eax, 10
        je weather_LBB0_55
        cmp eax, 13
        je weather_LBB0_136
        cmp eax, 32
        je weather_LBB0_136
        jmp weather_LBB0_227
weather_LBB0_35:
        and rbx, -17
        cmp eax, 117
        je weather_LBB0_92
        cmp eax, 102
        je weather_LBB0_90
        cmp eax, 110
        je weather_LBB0_84
        cmp eax, 114
        je weather_LBB0_88
        cmp eax, 116
        je weather_LBB0_86
        cmp eax, 98
        jne weather_LBB0_59
        cmp dword[rbp - 136], 0
        jne weather_LBB0_135
        mov byte[rdi + rcx], 8
        jmp weather_LBB0_135
weather_LBB0_43:
        cmp r14b, 47
        jne weather_LBB0_18
        test bl, -120
        jne weather_LBB0_46
        mov rax, qword[rbp - 64]
        cmp dword[rax + 8], 1
        jne weather_LBB0_229
weather_LBB0_46:
        mov rax, qword[rbp - 128]
        inc rax
        mov qword[rbp - 128], rax
        cmp rax, r10
        je weather_LBB0_229
        movzx eax, byte[rax]
        cmp eax, 42
        je weather_LBB0_75
        cmp eax, 47
        jne weather_LBB0_229
        or rbx, 8192
        jmp weather_LBB0_136
weather_LBB0_50:
        cmp r14b, 9
        je weather_LBB0_136
        cmp eax, 93
        je weather_LBB0_107
        cmp eax, 13
        je weather_LBB0_136
        cmp eax, 32
        je weather_LBB0_136
        cmp eax, 10
        jne weather_LBB0_110
weather_LBB0_55:
        inc dword[rbp - 120]
        and dword[rbp - 116], 0
        jmp weather_LBB0_136
weather_LBB0_56:
        cmp r14b, 13
        ja weather_LBB0_136
        bt r11d, eax
        jae weather_LBB0_136
        and rbx, -8193
        dec qword[rbp - 128]
        jmp weather_LBB0_136
weather_LBB0_59:
        cmp dword[rbp - 136], 0
        jne weather_LBB0_135
        mov byte[rdi + rcx], r14b
        jmp weather_LBB0_135
weather_LBB0_61:
        cmp r12d, 1
        jne weather_LBB0_172
        cmp r14b, 9
        je weather_LBB0_136
        cmp eax, 125
        je weather_LBB0_109
        cmp eax, 13
        je weather_LBB0_136
        cmp eax, 32
        je weather_LBB0_136
        cmp eax, 34
        je weather_LBB0_149
        cmp eax, 44
        je weather_LBB0_151
        cmp eax, 10
        je weather_LBB0_55
        jmp weather_LBB0_229
weather_LBB0_69:
        cmp dword[rbp - 136], 0
        jne weather_LBB0_71
        mov byte[rdi + rcx], 0
weather_LBB0_71:
        and rbx, -49
        mov rax, qword[rbp - 64]
        mov ecx, dword[rax + 8]
        cmp ecx, 1
        je weather_LBB0_119
        mov r14b, 34
        cmp ecx, 5
        jne weather_LBB0_74
        mov dword[rax + 16], r8d
        or rbx, 1
weather_LBB0_74:
        xor edi, edi
        jmp weather_LBB0_17
weather_LBB0_75:
        or rbx, 16384
        jmp weather_LBB0_136
weather_LBB0_76:
        cmp r14b, 43
        je weather_LBB0_79
        cmp eax, 46
        je weather_LBB0_137
        cmp eax, 45
        jne weather_LBB0_125
weather_LBB0_79:
        mov eax, ebx
        and eax, 3072
        cmp eax, 1024
        jne weather_LBB0_125
        xor eax, eax
        cmp r14b, 45
        sete al
        shl eax, 12
        or rax, rbx
        or rax, 2048
        mov rbx, rax
        jmp weather_LBB0_136
weather_LBB0_81:
        mov rax, qword[rbp - 128]
        cmp rax, qword[rbp - 264]
        jae weather_LBB0_136
        cmp byte[rax + 1], 47
        jne weather_LBB0_136
        inc rax
        and rbx, -24577
        mov qword[rbp - 128], rax
        jmp weather_LBB0_136
weather_LBB0_84:
        cmp dword[rbp - 136], 0
        jne weather_LBB0_135
        mov byte[rdi + rcx], 10
        jmp weather_LBB0_135
weather_LBB0_86:
        cmp dword[rbp - 136], 0
        jne weather_LBB0_135
        mov byte[rdi + rcx], 9
        jmp weather_LBB0_135
weather_LBB0_88:
        cmp dword[rbp - 136], 0
        jne weather_LBB0_135
        mov byte[rdi + rcx], 13
        jmp weather_LBB0_135
weather_LBB0_90:
        cmp dword[rbp - 136], 0
        jne weather_LBB0_135
        mov byte[rdi + rcx], 12
        jmp weather_LBB0_135
weather_LBB0_92:
        mov rax, r10
        sub rax, r13
        cmp rax, 5
        jl weather_LBB0_229
        mov qword[rbp - 216], rcx
        mov qword[rbp - 88], rdi
        mov qword[rbp - 232], r8
        movq qword[rbp - 56], xmm2
        mov qword[rbp - 224], r10
        lea rax, [r13 + 1]
        mov qword[rbp - 128], rax
        movsx edi, byte[r13 + 1]
        call hex_value
        cmp al, -1
        je weather_LBB0_229
        mov r15d, eax
        lea rax, [r13 + 2]
        mov qword[rbp - 128], rax
        movsx edi, byte[r13 + 2]
        call hex_value
        mov byte[rbp - 41], al
        cmp al, -1
        je weather_LBB0_229
        lea rax, [r13 + 3]
        mov qword[rbp - 128], rax
        movsx edi, byte[r13 + 3]
        call hex_value
        cmp al, -1
        je weather_LBB0_229
        mov r14d, eax
        lea r12, [r13 + 4]
        mov qword[rbp - 128], r12
        movsx edi, byte[r13 + 4]
        call hex_value
        cmp al, -1
        je weather_LBB0_229
        mov edx, eax
        shl r15b, 4
        or r15b, byte[rbp - 41]
        shl r14b, 4
        or dl, r14b
        movzx eax, r15b
        mov ecx, eax
        shl ecx, 8
        movzx r14d, dl
        or r14d, ecx
        and eax, -8
        cmp eax, 216
        jne weather_LBB0_132
        mov rax, qword[rbp - 224]
        sub rax, r12
        cmp rax, 7
        jl weather_LBB0_229
        lea rax, [r13 + 5]
        mov qword[rbp - 128], rax
        cmp byte[r13 + 5], 92
        jne weather_LBB0_229
        lea rax, [r13 + 6]
        mov qword[rbp - 128], rax
        cmp byte[r13 + 6], 117
        jne weather_LBB0_229
        mov byte[rbp - 65], dl
        lea rax, [r13 + 7]
        mov qword[rbp - 128], rax
        movsx edi, byte[r13 + 7]
        call hex_value
        cmp al, -1
        je weather_LBB0_229
        lea rax, [r13 + 8]
        mov qword[rbp - 128], rax
        movsx edi, byte[r13 + 8]
        call hex_value
        cmp al, -1
        je weather_LBB0_229
        mov r15d, eax
        mov r12d, r14d
        lea rax, [r13 + 9]
        mov qword[rbp - 128], rax
        movsx edi, byte[r13 + 9]
        call hex_value
        cmp al, -1
        je weather_LBB0_229
        mov r14d, eax
        lea rax, [r13 + 10]
        mov qword[rbp - 128], rax
        movsx edi, byte[r13 + 10]
        call hex_value
        cmp al, -1
        je weather_LBB0_229
        cmp dword[rbp - 136], 0
        je weather_LBB0_167
        mov r8, qword[rbp - 232]
        add r8d, 4
        mov rsi, qword[rbp - 80]
        mov r10, qword[rbp - 224]
        mov r11d, 9217
        movq xmm2, qword[rbp - 56]
        mov rdi, qword[rbp - 88]
        jmp weather_LBB0_136
weather_LBB0_107:
        mov rax, qword[rbp - 64]
        test rax, rax
        je weather_LBB0_229
        cmp dword[rax + 8], 2
        jne weather_LBB0_229
weather_LBB0_109:
        and rbx, -142
        or rbx, 1
        jmp weather_LBB0_172
weather_LBB0_110:
        test bl, 4
        jne weather_LBB0_130
        test bl, 64
        jne weather_LBB0_144
        mov r15, rbx
        and r15, -205
        cmp r14b, 34
        movq qword[rbp - 56], xmm2
        je weather_LBB0_215
        cmp eax, 91
        je weather_LBB0_214
        cmp eax, 102
        je weather_LBB0_188
        cmp eax, 110
        je weather_LBB0_200
        cmp eax, 116
        je weather_LBB0_194
        cmp eax, 123
        jne weather_LBB0_208
        mov r12, rdi
        lea rdi, [rbp - 208]
        lea rsi, [rbp - 64]
        lea rdx, [rbp - 104]
        lea rcx, [rbp - 96]
        mov r14, r8
        push 1
        pop r8
        mov rbx, r10
        call new_value
        mov rdi, r12
        mov r8, r14
        movq xmm2, qword[rbp - 56]
        mov r11d, 9217
        mov r10, rbx
        mov rsi, qword[rbp - 80]
        mov rbx, r15
        jmp weather_LBB0_30
weather_LBB0_119:
        cmp dword[rbp - 136], 0
        je weather_LBB0_142
        add rax, 24
        jmp weather_LBB0_143
weather_LBB0_121:
        bt ebx, 10
        jb weather_LBB0_140
        bt ebx, 9
        jb weather_LBB0_229
        mov r12, rdi
        mov r9, r8
        mov rax, rbx
        or rax, 512
        cmp r14b, 48
        cmovne rax, rbx
        ucomisd xmm2, qword[weather_LCPI0_1]
        cmovne rax, rbx
        cmovnp rbx, rax
        mov rdi, qword[r15 + 16]
        movsx rdx, r14b
        mov rax, -9223372036854775761
        sub rax, rdx
        cqo
        push 10
        pop r8
        idiv r8
        cmp rax, rdi
        jge weather_LBB0_165
        addsd xmm2, qword[weather_LCPI0_3]
        dec qword[rbp - 128]
        mov dword[r15 + 8], 4
        cvtsi2sd xmm0, rdi
        movsd qword[r15 + 16], xmm0
        jmp weather_LBB0_166
weather_LBB0_125:
        bt ebx, 10
        jb weather_LBB0_158
        cmp r12d, 4
        je weather_LBB0_154
        and r14b, -33
        cmp r14b, 69
        jne weather_LBB0_162
        cmp r12d, 3
        jne weather_LBB0_156
        mov dword[r15 + 8], 4
        cvtsi2sd xmm0, qword[r15 + 16]
        movsd qword[r15 + 16], xmm0
        jmp weather_LBB0_156
weather_LBB0_130:
        cmp r14b, 44
        jne weather_LBB0_229
        and rbx, -133
        jmp weather_LBB0_136
weather_LBB0_132:
        cmp r14d, 127
        mov rsi, qword[rbp - 80]
        mov r10, qword[rbp - 224]
        mov r11d, 9217
        movq xmm2, qword[rbp - 56]
        mov r8, qword[rbp - 232]
        mov rdi, qword[rbp - 88]
        ja weather_LBB0_146
        cmp dword[rbp - 136], 0
        jne weather_LBB0_135
        mov rax, qword[rbp - 216]
        mov byte[rdi + rax], dl
weather_LBB0_135:
        inc r8d
weather_LBB0_136:
        mov r13, qword[rbp - 128]
        inc r13
        jmp weather_LBB0_8
weather_LBB0_137:
        cmp r12d, 3
        jne weather_LBB0_153
        ucomisd xmm2, qword[weather_LCPI0_4]
        jne weather_LBB0_139
        jnp weather_LBB0_229
weather_LBB0_139:
        mov dword[r15 + 8], 4
        cvtsi2sd xmm0, qword[r15 + 16]
        movsd qword[r15 + 16], xmm0
        or rbx, 32768
        jmp weather_LBB0_157
weather_LBB0_140:
        or rbx, 2048
        movapd xmm1, dqword[rbp - 256]
        mulsd xmm1, qword[weather_LCPI0_2]
        addsd xmm1, xmm0
        movapd dqword[rbp - 256], xmm1
        jmp weather_LBB0_136
weather_LBB0_141:
        movsd xmm1, qword[rbp - 112]
        mulsd xmm1, qword[weather_LCPI0_2]
        addsd xmm1, xmm0
        movsd qword[rbp - 112], xmm1
        jmp weather_LBB0_136
weather_LBB0_142:
        mov rcx, qword[rax + 32]
        mov rdx, qword[rax + 24]
        mov edi, dword[rax + 16]
        imul rdi, rdi, 24
        mov qword[rdx + rdi], rcx
        mov rcx, qword[rax + 24]
        mov edx, dword[rax + 16]
        add rax, 32
        imul rdx, rdx, 24
        mov dword[rcx + rdx + 8], r8d
weather_LBB0_143:
        lea ecx, [r8 + 1]
        add qword[rax], rcx
        or rbx, 72
        xor edi, edi
        jmp weather_LBB0_136
weather_LBB0_144:
        cmp r14b, 58
        jne weather_LBB0_229
        and rbx, -197
        jmp weather_LBB0_136
weather_LBB0_146:
        mov eax, dword[rbp - 136]
        cmp r14d, 2047
        ja weather_LBB0_184
        test eax, eax
        je weather_LBB0_186
        add r8d, 2
        jmp weather_LBB0_136
weather_LBB0_149:
        test bl, 4
        jne weather_LBB0_229
        or rbx, 32
        mov rdi, qword[r15 + 32]
        xor r8d, r8d
        jmp weather_LBB0_172
weather_LBB0_151:
        test bl, 4
        je weather_LBB0_229
        and rbx, -141
        jmp weather_LBB0_172
weather_LBB0_153:
        bt ebx, 10
        jb weather_LBB0_158
weather_LBB0_154:
        ucomisd xmm2, qword[weather_LCPI0_4]
        jne weather_LBB0_155
        jnp weather_LBB0_229
weather_LBB0_155:
        movsd qword[rbp - 56], xmm2
        movapd xmm0, xmm2
        mov r12, r10
        mov r13, r8
        mov qword[rbp - 88], rdi
        call decimal_power
        mov rdi, qword[rbp - 88]
        mov r8, r13
        mov r11d, 9217
        mov r10, r12
        mov rsi, qword[rbp - 80]
        movsd xmm1, qword[rbp - 112]
        divsd xmm1, xmm0
        addsd xmm1, qword[r15 + 16]
        movsd qword[r15 + 16], xmm1
        and r14b, -33
        cmp r14b, 69
        jne weather_LBB0_169
weather_LBB0_156:
        and rbx, -1673
        or rbx, 1024
weather_LBB0_157:
        pxor xmm2, xmm2
        jmp weather_LBB0_136
weather_LBB0_158:
        ucomisd xmm2, qword[weather_LCPI0_4]
        jne weather_LBB0_159
        jnp weather_LBB0_229
weather_LBB0_159:
        mov qword[rbp - 88], rdi
        mov r13, r8
        movsd qword[rbp - 56], xmm2
        mov r14, r10
        bt ebx, 12
        movapd xmm0, dqword[rbp - 256]
        jae weather_LBB0_161
        movapd xmm0, dqword[rbp - 256]
        xorpd xmm0, dqword[weather_LCPI0_0]
weather_LBB0_161:
        call decimal_power
        mulsd xmm0, qword[r15 + 16]
        movsd qword[r15 + 16], xmm0
        mov rsi, qword[rbp - 80]
        mov r10, r14
        mov r11d, 9217
        movsd xmm2, qword[rbp - 56]
        mov r8, r13
        mov rdi, qword[rbp - 88]
weather_LBB0_162:
        bt ebx, 8
        jae weather_LBB0_171
        cmp r12d, 3
        jne weather_LBB0_170
        neg qword[r15 + 16]
        jmp weather_LBB0_171
weather_LBB0_165:
        imul rax, rdi, 10
        mov ecx, ecx
        add rcx, rax
        mov qword[r15 + 16], rcx
weather_LBB0_166:
        mov r8, r9
        mov rdi, r12
        jmp weather_LBB0_136
weather_LBB0_167:
        shl r12d, 10
        movzx ecx, r15b
        and ecx, 3
        shl ecx, 8
        shl r14b, 4
        or al, r14b
        movzx eax, al
        or ecx, eax
        or ecx, r12d
        mov r9b, byte[rbp - 41]
        and r9b, 3
        or r9b, -16
        mov r8, qword[rbp - 232]
        lea edx, [r8 + 1]
        mov rdi, qword[rbp - 88]
        mov rsi, qword[rbp - 216]
        mov byte[rdi + rsi], r9b
        mov r12b, byte[rbp - 65]
        shr r12b, 2
        or r12b, -112
        lea esi, [r8 + 2]
        mov byte[rdi + rdx], r12b
        shr ecx, 6
        and cl, 63
        or cl, -128
        lea edx, [r8 + 3]
        mov byte[rdi + rsi], cl
        and al, 63
        or al, -128
        add r8d, 4
        mov byte[rdi + rdx], al
        mov rsi, qword[rbp - 80]
        mov r10, qword[rbp - 224]
weather_LBB0_168:
        mov r11d, 9217
        movq xmm2, qword[rbp - 56]
        jmp weather_LBB0_136
weather_LBB0_169:
        bt ebx, 8
        movsd xmm2, qword[rbp - 56]
        jae weather_LBB0_171
weather_LBB0_170:
        movq xmm0, qword[r15 + 16]
        pxor xmm0, dqword[weather_LCPI0_0]
        movq qword[r15 + 16], xmm0
weather_LBB0_171:
        or rbx, 3
weather_LBB0_172:
        test bl, 2
        je weather_LBB0_174
        and rbx, -3
        dec qword[rbp - 128]
weather_LBB0_174:
        test bl, 1
        je weather_LBB0_136
        and rbx, -6
        mov rax, qword[rbp - 64]
        mov r9, qword[rax]
        test r9, r9
        je weather_LBB0_179
        mov r15, rdi
        mov edi, dword[r9 + 8]
        xor ecx, ecx
        cmp edi, 2
        sete dl
        cmp dword[rbp - 136], 0
        je weather_LBB0_180
weather_LBB0_177:
        mov edi, dword[r9 + 16]
        inc edi
        mov dword[r9 + 16], edi
        cmp edi, dword[rbp - 200]
        ja weather_LBB0_229
        mov cl, dl
        shl ecx, 3
        or rcx, rbx
        or rcx, 4
        mov rax, qword[rax]
        mov qword[rbp - 64], rax
        mov rbx, rcx
        mov rdi, r15
        jmp weather_LBB0_136
weather_LBB0_179:
        or rbx, 132
        jmp weather_LBB0_136
weather_LBB0_180:
        cmp edi, 2
        je weather_LBB0_183
        cmp edi, 1
        jne weather_LBB0_177
        mov rdi, qword[r9 + 24]
        mov r14, r8
        mov r8d, dword[r9 + 16]
        imul r8, r8, 24
        mov qword[rdi + r8 + 16], rax
        mov r8, r14
        jmp weather_LBB0_177
weather_LBB0_183:
        mov rdi, qword[r9 + 24]
        mov r14, r8
        mov r8d, dword[r9 + 16]
        mov qword[rdi + 8*r8], rax
        mov r8, r14
        mov r9, qword[rax]
        jmp weather_LBB0_177
weather_LBB0_184:
        test eax, eax
        je weather_LBB0_187
        add r8d, 3
        jmp weather_LBB0_136
weather_LBB0_186:
        shr r14d, 6
        or r14b, -64
        lea eax, [r8 + 1]
        mov rcx, qword[rbp - 216]
        mov byte[rdi + rcx], r14b
        and dl, 63
        or dl, -128
        add r8d, 2
        mov byte[rdi + rax], dl
        jmp weather_LBB0_136
weather_LBB0_187:
        shr r15b, 4
        or r15b, -32
        lea eax, [r8 + 1]
        mov rcx, qword[rbp - 216]
        mov byte[rdi + rcx], r15b
        shr r14d, 6
        and r14b, 63
        or r14b, -128
        lea ecx, [r8 + 2]
        mov byte[rdi + rax], r14b
        and dl, 63
        or dl, -128
        add r8d, 3
        mov byte[rdi + rcx], dl
        jmp weather_LBB0_136
weather_LBB0_188:
        mov rax, qword[rbp - 128]
        mov rcx, r10
        sub rcx, rax
        cmp rcx, 4
        jl weather_LBB0_229
        cmp byte[rax + 1], 97
        jne weather_LBB0_229
        cmp byte[rax + 2], 108
        jne weather_LBB0_229
        cmp byte[rax + 3], 115
        jne weather_LBB0_229
        lea rcx, [rax + 4]
        mov qword[rbp - 128], rcx
        cmp byte[rax + 4], 101
        jne weather_LBB0_229
        mov r13, rdi
        mov r12, r8
        mov r14, r10
        lea rdi, [rbp - 208]
        lea rsi, [rbp - 64]
        lea rdx, [rbp - 104]
        lea rcx, [rbp - 96]
        push 6
        jmp weather_LBB0_205
weather_LBB0_194:
        mov rax, qword[rbp - 128]
        mov rcx, r10
        sub rcx, rax
        cmp rcx, 3
        jl weather_LBB0_229
        cmp byte[rax + 1], 114
        jne weather_LBB0_229
        cmp byte[rax + 2], 117
        jne weather_LBB0_229
        lea rcx, [rax + 3]
        mov qword[rbp - 128], rcx
        cmp byte[rax + 3], 101
        jne weather_LBB0_229
        mov r13, rdi
        mov r12, r8
        mov r14, r10
        lea rdi, [rbp - 208]
        lea rsi, [rbp - 64]
        lea rdx, [rbp - 104]
        lea rcx, [rbp - 96]
        push 6
        pop r8
        call new_value
        test eax, eax
        je weather_LBB0_229
        mov rax, qword[rbp - 64]
        mov dword[rax + 16], 1
        jmp weather_LBB0_207
weather_LBB0_200:
        mov rax, qword[rbp - 128]
        mov rcx, r10
        sub rcx, rax
        cmp rcx, 3
        jl weather_LBB0_229
        cmp byte[rax + 1], 117
        jne weather_LBB0_229
        cmp byte[rax + 2], 108
        jne weather_LBB0_229
        lea rcx, [rax + 3]
        mov qword[rbp - 128], rcx
        cmp byte[rax + 3], 108
        jne weather_LBB0_229
        mov r13, rdi
        mov r12, r8
        mov r14, r10
        lea rdi, [rbp - 208]
        lea rsi, [rbp - 64]
        lea rdx, [rbp - 104]
        lea rcx, [rbp - 96]
        push 7
weather_LBB0_205:
        pop r8
        call new_value
        test eax, eax
        je weather_LBB0_229
weather_LBB0_207:
        or r15, 1
        mov rbx, r15
        mov rsi, qword[rbp - 80]
        mov r10, r14
        mov r11d, 9217
        movsd xmm2, qword[rbp - 56]
        mov r8, r12
        mov rdi, r13
        jmp weather_LBB0_172
weather_LBB0_208:
        add ecx, -48
        cmp ecx, 10
        jb weather_LBB0_210
        cmp r14b, 45
        jne weather_LBB0_229
weather_LBB0_210:
        mov qword[rbp - 88], rdi
        mov r13, r8
        mov r12, r10
        lea rdi, [rbp - 208]
        lea rsi, [rbp - 64]
        lea rdx, [rbp - 104]
        lea rcx, [rbp - 96]
        push 3
        pop r8
        call new_value
        test eax, eax
        je weather_LBB0_229
        cmp dword[rbp - 136], 0
        mov r10, r12
        je weather_LBB0_217
        and rbx, -8141
        cmp r14b, 45
        mov rsi, qword[rbp - 80]
        mov r11d, 9217
        mov r8, r13
        mov rdi, qword[rbp - 88]
        jne weather_LBB0_225
        or rbx, 256
        pxor xmm2, xmm2
        pxor xmm0, xmm0
        movdqa dqword[rbp - 256], xmm0
        movq qword[rbp - 112], xmm0
        jmp weather_LBB0_136
weather_LBB0_214:
        mov r12, rdi
        lea rdi, [rbp - 208]
        lea rsi, [rbp - 64]
        lea rdx, [rbp - 104]
        lea rcx, [rbp - 96]
        mov r15, r8
        push 2
        pop r8
        mov r14, r10
        call new_value
        mov rdi, r12
        mov r8, r15
        movq xmm2, qword[rbp - 56]
        mov r11d, 9217
        mov r10, r14
        mov rsi, qword[rbp - 80]
        jmp weather_LBB0_30
weather_LBB0_215:
        mov r14, r10
        lea rdi, [rbp - 208]
        lea rsi, [rbp - 64]
        lea rdx, [rbp - 104]
        lea rcx, [rbp - 96]
        push 5
        pop r8
        call new_value
        test eax, eax
        je weather_LBB0_229
        or r15, 32
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax + 24]
        xor r8d, r8d
        mov rbx, r15
        mov rsi, qword[rbp - 80]
        mov r10, r14
        jmp weather_LBB0_168
weather_LBB0_217:
        mov rax, qword[rbp - 128]
        inc rax
        mov rsi, qword[rbp - 80]
        mov rdx, 288230376218820621
        mov r11d, 9217
        movsd xmm2, qword[rbp - 56]
        mov r8, r13
        mov rdi, qword[rbp - 88]
weather_LBB0_218:
        movsx ecx, r14b
        add ecx, -48
        cmp ecx, 10
        jb weather_LBB0_221
        movzx ecx, r14b
        add ecx, -43
        cmp ecx, 58
        ja weather_LBB0_226
        bt rdx, rcx
        jae weather_LBB0_226
weather_LBB0_221:
        cmp rax, r10
        je weather_LBB0_223
        mov r14b, byte[rax]
        inc rax
        jmp weather_LBB0_218
weather_LBB0_223:
        mov rax, r10
weather_LBB0_224:
        mov qword[rbp - 128], rax
        or r15, 3
        mov rbx, r15
        jmp weather_LBB0_172
weather_LBB0_225:
        or rbx, 2
        pxor xmm2, xmm2
        pxor xmm0, xmm0
        movdqa dqword[rbp - 256], xmm0
        movq qword[rbp - 112], xmm0
        jmp weather_LBB0_172
weather_LBB0_226:
        dec rax
        jmp weather_LBB0_224
weather_LBB0_227:
        test eax, eax
        jne weather_LBB0_229
        mov rax, qword[rbp - 104]
        mov qword[rbp - 96], rax
        mov ecx, dword[rbp - 136]
        dec ecx
        jmp weather_LBB0_6
weather_LBB0_229:
        xor eax, eax
weather_LBB0_230:
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
default_alloc:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test esi, esi
        setne al
        mov esi, eax
        pop rbp
        jmp allocate
default_free:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
hex_value:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 48]
        cmp eax, 9
        ja weather_LBB3_1
weather_LBB3_19:
        pop rbp
        ret
weather_LBB3_1:
        movsx ecx, dil
        mov al, 10
        cmp ecx, 65
        je weather_LBB3_19
        cmp ecx, 66
        je weather_LBB3_13
        cmp ecx, 67
        je weather_LBB3_14
        cmp ecx, 68
        je weather_LBB3_15
        cmp ecx, 69
        je weather_LBB3_16
        cmp ecx, 70
        je weather_LBB3_17
        cmp ecx, 97
        je weather_LBB3_19
        cmp ecx, 102
        je weather_LBB3_17
        cmp ecx, 99
        je weather_LBB3_14
        cmp ecx, 100
        je weather_LBB3_15
        cmp ecx, 101
        je weather_LBB3_16
        cmp ecx, 98
        jne weather_LBB3_18
weather_LBB3_13:
        mov al, 11
        jmp weather_LBB3_19
weather_LBB3_16:
        mov al, 14
        jmp weather_LBB3_19
weather_LBB3_15:
        mov al, 13
        jmp weather_LBB3_19
weather_LBB3_14:
        mov al, 12
        jmp weather_LBB3_19
weather_LBB3_17:
        mov al, 15
        jmp weather_LBB3_19
weather_LBB3_18:
        mov al, -1
        jmp weather_LBB3_19
new_value:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rcx
        mov r12, rdx
        mov r15, rsi
        cmp dword[rdi + 72], 0
        je weather_LBB4_1
        mov r13d, r8d
        mov rsi, qword[rdi + 64]
        add rsi, 40
        push 1
        pop rbx
        mov edx, ebx
        call json_alloc
        test rax, rax
        je weather_LBB4_16
        cmp qword[r12], 0
        jne weather_LBB4_19
        mov qword[r12], rax
weather_LBB4_19:
        mov dword[rax + 8], r13d
        mov rcx, qword[r15]
        mov qword[rax], rcx
        mov rcx, qword[r14]
        test rcx, rcx
        je weather_LBB4_21
        mov qword[rcx + 32], rax
weather_LBB4_21:
        mov qword[r15], rax
        mov qword[r14], rax
        jmp weather_LBB4_22
weather_LBB4_1:
        mov r13, qword[r14]
        mov qword[r15], r13
        mov rax, qword[r13 + 32]
        mov qword[r14], rax
        cmp qword[r12], 0
        jne weather_LBB4_3
        mov qword[r12], r13
weather_LBB4_3:
        mov eax, dword[r13 + 8]
        push 1
        pop r14
        cmp eax, 1
        je weather_LBB4_11
        cmp eax, 5
        je weather_LBB4_14
        cmp eax, 2
        jne weather_LBB4_6
        mov esi, dword[r13 + 16]
        test rsi, rsi
        je weather_LBB4_6
        shl rsi, 3
        jmp weather_LBB4_9
weather_LBB4_16:
        xor ebx, ebx
        jmp weather_LBB4_22
weather_LBB4_14:
        mov esi, dword[r13 + 16]
        inc esi
weather_LBB4_9:
        xor ebx, ebx
        xor edx, edx
        call json_alloc
        mov qword[r13 + 24], rax
        test rax, rax
        jne weather_LBB4_10
        jmp weather_LBB4_22
weather_LBB4_11:
        mov eax, dword[r13 + 16]
        test eax, eax
        je weather_LBB4_6
        imul eax, eax, 24
        movsxd r15, eax
        mov rsi, qword[r13 + 24]
        add rsi, r15
        xor ebx, ebx
        xor edx, edx
        call json_alloc
        mov qword[r13 + 24], rax
        test rax, rax
        je weather_LBB4_22
        add rax, r15
        mov qword[r13 + 32], rax
weather_LBB4_10:
        and dword[r13 + 16], 0
weather_LBB4_6:
        mov ebx, r14d
weather_LBB4_22:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
weather_LCPI5_0:
        dq 0x7ff0000000000000
weather_LCPI5_1:
        dq 0x4073400000000000
weather_LCPI5_2:
        dq 0xc073400000000000
weather_LCPI5_3:
        dq 0x3ff0000000000000
weather_LCPI5_4:
        dq 0x4024000000000000
decimal_power:
        ucomisd xmm0, qword[weather_LCPI5_1]
        jbe weather_LBB5_3
        movsd xmm0, qword[weather_LCPI5_0]
        ret
weather_LBB5_3:
        movapd xmm1, xmm0
        xorpd xmm0, xmm0
        movsd xmm2, qword[weather_LCPI5_2]
        ucomisd xmm2, xmm1
        ja weather_LBB5_2
        cvttsd2si eax, xmm1
        mov ecx, eax
        neg ecx
        cmovs ecx, eax
        movsd xmm1, qword[weather_LCPI5_3]
        movsd xmm2, qword[weather_LCPI5_4]
        movapd xmm0, xmm1
weather_LBB5_5:
        test ecx, ecx
        je weather_LBB5_6
        movapd xmm3, xmm1
        test cl, 1
        je weather_LBB5_10
        movapd xmm3, xmm2
weather_LBB5_10:
        mulsd xmm0, xmm3
        shr ecx, 1
        mulsd xmm2, xmm2
        jmp weather_LBB5_5
weather_LBB5_6:
        test eax, eax
        js weather_LBB5_7
weather_LBB5_2:
        ret
weather_LBB5_7:
        push rbp
        mov rbp, rsp
        movsd xmm1, qword[weather_LCPI5_3]
        divsd xmm1, xmm0
        movapd xmm0, xmm1
        pop rbp
        ret
refresh_weather:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push -3
        pop rax
        lea r14, [reltable.refresh_weather]
        xor r15d, r15d
        lea rbx, [wire]
        mov r12, r14
weather_LBB6_1:
        cmp r15, 2
        ja weather_LBB6_4
        cmp rax, -3
        jne weather_LBB6_4
        movsxd rdi, dword[r12]
        add rdi, r14
        mov edx, 8192
        mov rsi, rbx
        call load_bounded
        inc r15
        add r12, 4
        jmp weather_LBB6_1
weather_LBB6_4:
        test rax, rax
        jle weather_LBB6_6
        mov edi, eax
        call document
        mov rbx, rax
        jmp weather_LBB6_7
weather_LBB6_6:
        xor ebx, ebx
weather_LBB6_7:
        and dword[interval_ticks], 0
        mov byte[token], 0
        lea rdi, [lang]
        lea rsi, [weather_L_str_3]
        call append
        lea rsi, [weather_L_str_4]
        mov rdi, rbx
        call field
        mov qword[rbp - 48], rax
        lea rsi, [weather_L_str_5]
        mov rdi, rbx
        call field
        mov r13, rax
        lea rsi, [weather_L_str_6]
        mov rdi, rbx
        call field
        mov r12, rax
        lea rsi, [weather_L_str_7]
        mov rdi, rbx
        call field
        mov r15, rax
        lea rsi, [weather_L_str_8]
        mov rdi, rbx
        call field
        lea rdi, [city]
        push 100
        pop rsi
        mov rdx, rax
        call read_string
        lea r14, [weather_L_str_9]
        test eax, eax
        je weather_LBB6_41
        cmp byte[city], 0
        je weather_LBB6_41
        mov rax, qword[rbp - 48]
        test rax, rax
        je weather_LBB6_11
        cmp dword[rax + 8], 6
        jne weather_LBB6_41
weather_LBB6_11:
        test r13, r13
        je weather_LBB6_13
        lea rdi, [token]
        mov esi, 128
        mov rdx, r13
        call read_string
        test eax, eax
        je weather_LBB6_41
weather_LBB6_13:
        test r12, r12
        je weather_LBB6_16
        lea rdi, [lang]
        push 3
        pop rsi
        mov rdx, r12
        call read_string
        test eax, eax
        je weather_LBB6_41
        cmp byte[lang+1], 0
        je weather_LBB6_41
weather_LBB6_16:
        test r15, r15
        je weather_LBB6_20
        cmp dword[r15 + 8], 3
        jne weather_LBB6_41
        mov rax, qword[r15 + 16]
        cmp rax, 715827
        ja weather_LBB6_41
        imul eax, eax, 6000
        mov dword[interval_ticks], eax
weather_LBB6_20:
        lea rdi, [lang]
        lea rsi, [weather_L_str_10]
        call equal
        test eax, eax
        je weather_LBB6_22
        push 1
        pop rcx
        jmp weather_LBB6_23
weather_LBB6_22:
        lea rdi, [lang]
        lea rsi, [weather_L_str_11]
        call equal
        xor ecx, ecx
        test eax, eax
        setne cl
        add ecx, ecx
weather_LBB6_23:
        mov dword[locale], ecx
        mov rcx, qword[rbp - 48]
        test rcx, rcx
        je weather_LBB6_27
        cmp dword[rcx + 8], 6
        jne weather_LBB6_26
        mov al, 67
        cmp dword[rcx + 16], 0
        jne weather_LBB6_28
weather_LBB6_26:
        mov al, 70
        jmp weather_LBB6_28
weather_LBB6_27:
        mov al, 75
weather_LBB6_28:
        mov byte[unit], al
        lea rsi, [weather_L_str_12]
        mov rdi, rbx
        call field
        mov rdi, rax
        call enabled
        mov dword[proxy], eax
        cmp byte[token], 0
        je weather_LBB6_33
        and dword[meteo], 0
weather_LBB6_30:
        test eax, eax
        jne weather_LBB6_32
        lea rsi, [weather_L_str_17]
        mov rdi, rbx
        call field
        mov rdi, rax
        call enabled
        test eax, eax
        je weather_LBB6_39
weather_LBB6_32:
        lea rdi, [weather_L_str_19]
        call endpoint
        lea rsi, [city]
        mov rdi, rax
        call encode
        lea rsi, [weather_L_str_20]
        mov rdi, rax
        call append
        lea rsi, [token]
        mov rdi, rax
        call encode
        lea rsi, [weather_L_str_21]
        mov rdi, rax
        call append
        mov cl, byte[unit]
        cmp cl, 70
        lea rdx, [weather_L_str_23]
        lea rdi, [weather_L_str_24]
        cmove rdi, rdx
        cmp cl, 67
        lea rsi, [weather_L_str_22]
        cmovne rsi, rdi
        mov rdi, rax
        call append
        lea rsi, [weather_L_str_25]
        mov rdi, rax
        call append
        push 2
        jmp weather_LBB6_35
weather_LBB6_33:
        lea rsi, [weather_L_str_13]
        mov rdi, rbx
        call field
        mov rdi, rax
        call enabled
        mov dword[meteo], eax
        test eax, eax
        je weather_LBB6_37
        lea rdi, [weather_L_str_14]
        call endpoint
        lea rsi, [city]
        mov rdi, rax
        call encode
        lea rsi, [weather_L_str_15]
        mov rdi, rax
        call append
        push 1
weather_LBB6_35:
        pop rbx
        lea rsi, [lang]
        mov rdi, rax
        call append
        push 1
        pop rax
        lea r14, [weather_L_str_26]
        jmp weather_LBB6_42
weather_LBB6_37:
        cmp byte[token], 0
        je weather_LBB6_40
        mov eax, dword[proxy]
        jmp weather_LBB6_30
weather_LBB6_39:
        lea r14, [weather_L_str_18]
        jmp weather_LBB6_41
weather_LBB6_40:
        lea r14, [weather_L_str_16]
weather_LBB6_41:
        xor eax, eax
        xor ebx, ebx
weather_LBB6_42:
        mov dword[stage], ebx
        mov qword[notice], r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
document:
        lea eax, [rdi - 65537]
        cmp eax, -65536
        jae weather_LBB7_2
        xor eax, eax
        ret
weather_LBB7_2:
        mov edx, edi
        xor eax, eax
        lea rsi, [wire]
        xor ecx, ecx
weather_LBB7_3:
        cmp rdx, rcx
        je weather_LBB7_5
        cmp byte[rcx + rsi], 0
        lea rcx, [rcx + 1]
        jne weather_LBB7_3
        ret
weather_LBB7_5:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        xorps xmm0, xmm0
        movups dqword[rdx + rsi], xmm0
        and qword[arena_used], 0
        lea rdi, [rbp - 48]
        movaps dqword[rdi + 16], xmm0
        movaps dqword[rdi + 32], xmm0
        movaps dqword[rdi], xmm0
        lea rax, [allocate]
        mov qword[rdi + 16], rax
        lea rax, [discard]
        mov qword[rdi + 24], rax
        call json_parse_ex
        test rax, rax
        je weather_LBB7_6
        mov rcx, rax
        xor eax, eax
        cmp dword[rcx + 8], 1
        cmove rax, rcx
        jmp weather_LBB7_8
weather_LBB7_6:
        xor eax, eax
weather_LBB7_8:
        add rsp, 48
        pop rbp
        ret
append:
        push rbp
        mov rbp, rsp
        mov rax, rdi
weather_LBB8_1:
        mov cl, byte[rsi]
        test cl, cl
        je weather_LBB8_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp weather_LBB8_1
weather_LBB8_3:
        mov byte[rax], 0
        pop rbp
        ret
field:
        test rdi, rdi
        je weather_LBB9_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, rdi
        cmp dword[rdi + 8], 1
        jne weather_LBB9_4
        mov r14, rsi
        push 16
        pop r12
        xor r13d, r13d
        mov qword[rbp - 48], r15
weather_LBB9_6:
        mov eax, dword[r15 + 16]
        cmp r13, rax
        jae weather_LBB9_4
        mov rbx, qword[r15 + 24]
        mov rdi, qword[rbx + r12 - 16]
        mov rsi, r14
        call equal
        test eax, eax
        je weather_LBB9_9
        mov r15d, dword[rbx + r12 - 8]
        mov rdi, r14
        call strlen
        cmp rax, r15
        mov r15, qword[rbp - 48]
        je weather_LBB9_10
weather_LBB9_9:
        inc r13
        add r12, 24
        jmp weather_LBB9_6
weather_LBB9_4:
        xor eax, eax
weather_LBB9_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
weather_LBB9_1:
        xor eax, eax
        ret
weather_LBB9_10:
        mov rax, qword[rbx + r12]
        jmp weather_LBB9_11
read_string:
        xor eax, eax
        test rdx, rdx
        je weather_LBB10_9
        cmp dword[rdx + 8], 5
        jne weather_LBB10_9
        mov ecx, dword[rdx + 16]
        cmp ecx, esi
        jae weather_LBB10_9
        push rbp
        mov rbp, rsp
        mov rsi, qword[rdx + 24]
        xor eax, eax
weather_LBB10_4:
        cmp rcx, rax
        je weather_LBB10_7
        cmp byte[rsi + rax], 32
        lea rax, [rax + 1]
        jae weather_LBB10_4
        xor eax, eax
        jmp weather_LBB10_8
weather_LBB10_7:
        call append
        push 1
        pop rax
weather_LBB10_8:
        pop rbp
weather_LBB10_9:
        ret
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
weather_LBB11_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je weather_LBB11_4
        cmp cl, dl
        jne weather_LBB11_4
        inc rax
        jmp weather_LBB11_1
weather_LBB11_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
enabled:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test rdi, rdi
        je weather_LBB12_3
        cmp dword[rdi + 8], 6
        jne weather_LBB12_3
        xor eax, eax
        cmp dword[rdi + 16], 0
        setne al
weather_LBB12_3:
        pop rbp
        ret
endpoint:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp dword[proxy], 0
        lea rax, [weather_L_str_53]
        lea rsi, [weather_L_str_52]
        cmove rsi, rax
        lea rdi, [weather_url]
        call append
        mov rdi, rax
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp append
encode:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        lea rcx, [encode.hex]
weather_LBB14_1:
        mov dl, byte[rsi]
        test dl, dl
        je weather_LBB14_10
        mov edi, edx
        and dil, -33
        add dil, -65
        cmp dil, 26
        jb weather_LBB14_7
        movzx edi, dl
        lea r8d, [rdi - 48]
        cmp r8d, 10
        jb weather_LBB14_7
        lea r8d, [rdi - 45]
        cmp r8d, 2
        jb weather_LBB14_7
        cmp edi, 126
        je weather_LBB14_7
        cmp edi, 95
        jne weather_LBB14_8
weather_LBB14_7:
        mov byte[rax], dl
        inc rax
weather_LBB14_9:
        inc rsi
        jmp weather_LBB14_1
weather_LBB14_8:
        mov byte[rax], 37
        mov edx, edi
        shr edx, 4
        mov dl, byte[rdx + rcx]
        mov byte[rax + 1], dl
        and edi, 15
        mov dl, byte[rdi + rcx]
        mov byte[rax + 2], dl
        add rax, 3
        jmp weather_LBB14_9
weather_LBB14_10:
        mov byte[rax], 0
        pop rbp
        ret
        align 8
weather_LCPI15_0:
        dq 0xc06f400000000000
weather_LCPI15_1:
        dq 0x407f400000000000
weather_LCPI15_2:
        dq 0x4071126666666666
weather_LCPI15_3:
        dq 0xc056800000000000
weather_LCPI15_4:
        dq 0x4056800000000000
weather_LCPI15_5:
        dq 0xc066800000000000
weather_LCPI15_6:
        dq 0x4066800000000000
received:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        cmp dword[stage], 3
        jne weather_LBB15_5
        xor ebx, ebx
        mov eax, 0
        test edi, edi
        je weather_LBB15_3
        call decode_icon
weather_LBB15_3:
        movzx ecx, ax
        mov dword[icon_width], ecx
        sar eax, 16
        and dword[stage], 0
        mov dword[icon_height], eax
weather_LBB15_4:
        and qword[notice], 0
        jmp weather_LBB15_56
weather_LBB15_5:
        test edi, edi
        je weather_LBB15_15
        mov edi, dword[wire_size]
        call document
        test rax, rax
        je weather_LBB15_18
        mov rbx, rax
        cmp dword[stage], 1
        jne weather_LBB15_19
        lea rsi, [weather_L_str_54]
        mov rdi, rbx
        call field
        mov rdi, rax
        call first
        mov rbx, rax
        lea rsi, [weather_L_str_55]
        mov rdi, rax
        call field
        mov rdi, rax
        call numeric
        movsd qword[rbp - 48], xmm0
        lea rsi, [weather_L_str_56]
        mov rdi, rbx
        call field
        mov rdi, rax
        call numeric
        movsd xmm1, qword[rbp - 48]
        ucomisd xmm1, qword[weather_LCPI15_3]
        jb weather_LBB15_21
        movsd xmm1, qword[weather_LCPI15_4]
        ucomisd xmm1, qword[rbp - 48]
        jb weather_LBB15_21
        ucomisd xmm0, qword[weather_LCPI15_5]
        jb weather_LBB15_21
        movsd xmm1, qword[weather_LCPI15_6]
        ucomisd xmm1, xmm0
        jb weather_LBB15_21
        lea rsi, [weather_L_str_57]
        mov rdi, rbx
        movsd qword[rbp - 64], xmm0
        call field
        lea rdi, [selected]
        push 100
        pop rsi
        mov rdx, rax
        call read_string
        test eax, eax
        je weather_LBB15_21
        cmp byte[selected], 0
        je weather_LBB15_21
        lea rdi, [weather_L_str_58]
        call endpoint
        mov rdi, rax
        movsd xmm0, qword[rbp - 48]
        call coord
        lea rsi, [weather_L_str_59]
        mov rdi, rax
        call append
        mov rdi, rax
        movsd xmm0, qword[rbp - 64]
        call coord
        lea rsi, [weather_L_str_60]
        mov rdi, rax
        call append
        cmp byte[unit], 70
        lea rcx, [weather_L_str_61]
        lea rsi, [weather_L_str_62]
        cmove rsi, rcx
        mov rdi, rax
        call append
        mov dword[stage], 2
        push 1
        pop rbx
        jmp weather_LBB15_56
weather_LBB15_15:
        cmp esi, 401
        je weather_LBB15_22
        cmp esi, 404
        jne weather_LBB15_23
        lea rax, [weather_L_str_28]
        jmp weather_LBB15_24
weather_LBB15_18:
        and dword[stage], 0
        lea rax, [weather_L_str_31]
        jmp weather_LBB15_54
weather_LBB15_19:
        lea r14, [rbp - 304]
        mov edx, 236
        mov rdi, r14
        xor esi, esi
        call memset
        mov eax, dword[meteo]
        mov dword[r14 + 236], eax
        mov cl, byte[unit]
        mov byte[r14 + 232], cl
        test eax, eax
        lea rax, [weather_L_str_64]
        lea rsi, [weather_L_str_63]
        cmove rsi, rax
        mov rdi, rbx
        call field
        mov r14, rax
        cmp dword[meteo], 0
        je weather_LBB15_25
        lea rsi, [weather_L_str_66]
        mov r15, r14
        jmp weather_LBB15_26
weather_LBB15_21:
        and dword[stage], 0
        lea rax, [weather_L_str_28]
        jmp weather_LBB15_54
weather_LBB15_22:
        lea rax, [weather_L_str_27]
        jmp weather_LBB15_24
weather_LBB15_23:
        cmp esi, 429
        lea rcx, [weather_L_str_29]
        lea rax, [weather_L_str_30]
        cmove rax, rcx
weather_LBB15_24:
        and dword[stage], 0
        jmp weather_LBB15_54
weather_LBB15_25:
        lea rsi, [weather_L_str_65]
        mov rdi, rbx
        call field
        mov r15, rax
        cmp dword[meteo], 0
        lea rax, [weather_L_str_67]
        lea rsi, [weather_L_str_66]
        cmove rsi, rax
weather_LBB15_26:
        mov rdi, r14
        call field
        mov rdi, rax
        call numeric
        movsd qword[rbp - 48], xmm0
        ucomisd xmm0, qword[weather_LCPI15_0]
        jb weather_LBB15_53
        movsd xmm0, qword[weather_LCPI15_1]
        ucomisd xmm0, qword[rbp - 48]
        jb weather_LBB15_53
        cmp dword[meteo], 0
        lea rax, [weather_L_str_69]
        lea rsi, [weather_L_str_68]
        cmove rsi, rax
        mov rdi, r14
        call field
        lea rcx, [rbp - 196]
        mov rdi, rax
        xor esi, esi
        mov edx, 2000
        call measure
        test eax, eax
        je weather_LBB15_53
        cmp dword[meteo], 0
        lea rax, [weather_L_str_71]
        lea rsi, [weather_L_str_70]
        cmove rsi, rax
        mov rdi, r14
        call field
        lea rcx, [rbp - 192]
        push 100
        pop rdx
        mov rdi, rax
        xor esi, esi
        call measure
        test eax, eax
        je weather_LBB15_53
        cmp dword[meteo], 0
        lea rax, [weather_L_str_73]
        lea rsi, [weather_L_str_72]
        cmove rsi, rax
        mov rdi, rbx
        call field
        lea rcx, [rbp - 84]
        mov rdi, rax
        mov esi, -86400
        mov edx, 86400
        call measure
        test eax, eax
        je weather_LBB15_53
        cmp byte[unit], 75
        je weather_LBB15_33
        movsd xmm0, qword[rbp - 48]
        jmp weather_LBB15_34
weather_LBB15_33:
        movsd xmm0, qword[rbp - 48]
        addsd xmm0, qword[weather_LCPI15_2]
weather_LBB15_34:
        or qword[rbp - 204], -1
        or dword[rbp - 88], -1
        cmp dword[meteo], 0
        jne weather_LBB15_36
        movsd xmm0, qword[rbp - 48]
weather_LBB15_36:
        cvttsd2si eax, xmm0
        lea r12, [rbp - 200]
        mov dword[r12 + 124], eax
        lea r13, [rbp - 88]
        mov rdi, r14
        cmove rdi, rbx
        lea rsi, [weather_L_str_74]
        call field
        mov rdi, rax
        xor esi, esi
        mov edx, 1000000
        mov rcx, r13
        call measure
        cmp dword[meteo], 0
        lea rax, [weather_L_str_76]
        lea rsi, [weather_L_str_75]
        cmove rsi, rax
        mov rdi, r15
        call field
        mov rdi, rax
        xor esi, esi
        mov edx, 1000
        lea rcx, [rbp - 204]
        call measure
        cmp dword[meteo], 0
        lea rax, [weather_L_str_78]
        lea rsi, [weather_L_str_77]
        cmove rsi, rax
        mov rdi, r15
        call field
        mov rdi, rax
        xor esi, esi
        mov edx, 360
        mov rcx, r12
        call measure
        cmp dword[meteo], 0
        je weather_LBB15_44
        lea rsi, [weather_L_str_79]
        mov rdi, r14
        call field
        push 99
        pop rdx
        lea rcx, [rbp - 56]
        mov rdi, rax
        xor esi, esi
        call measure
        test eax, eax
        je weather_LBB15_53
        lea rsi, [weather_L_str_80]
        mov rdi, r14
        call field
        push 1
        pop rdx
        lea rcx, [rbp - 52]
        mov rdi, rax
        xor esi, esi
        call measure
        test eax, eax
        je weather_LBB15_53
        mov eax, dword[rbp - 56]
        mov ebx, dword[rbp - 52]
        xor r14d, r14d
        lea r15, [condition.map]
weather_LBB15_40:
        cmp r14, 440
        je weather_LBB15_53
        cmp dword[r14 + r15], eax
        jg weather_LBB15_43
        cmp dword[r14 + r15 + 4], eax
        jge weather_LBB15_57
weather_LBB15_43:
        add r14, 40
        jmp weather_LBB15_40
weather_LBB15_44:
        lea rsi, [weather_L_str_81]
        mov rdi, rbx
        call field
        mov rdi, rax
        call first
        mov r14, rax
        lea rsi, [weather_L_str_57]
        mov rdi, rbx
        call field
        lea rdi, [rbp - 304]
        push 100
        pop rsi
        mov rdx, rax
        call read_string
        test eax, eax
        je weather_LBB15_53
        cmp byte[rbp - 304], 0
        je weather_LBB15_53
        lea rbx, [rbp - 188]
        lea rsi, [weather_L_str_82]
        mov rdi, r14
        call field
        push 100
        pop rsi
        mov rdi, rbx
        mov rdx, rax
        call read_string
        test eax, eax
        je weather_LBB15_53
        lea rbx, [rbp - 80]
        lea rsi, [weather_L_str_83]
        mov rdi, r14
        call field
        push 4
        pop rsi
        mov rdi, rbx
        mov rdx, rax
        call read_string
        test eax, eax
        je weather_LBB15_52
        movsx eax, byte[rbp - 80]
        add eax, -48
        cmp eax, 9
        ja weather_LBB15_52
        movsx eax, byte[rbp - 79]
        add eax, -48
        cmp eax, 9
        ja weather_LBB15_52
        movzx eax, byte[rbp - 78]
        cmp eax, 100
        je weather_LBB15_58
        cmp eax, 110
        je weather_LBB15_58
weather_LBB15_52:
        mov byte[rbp - 80], 0
        jmp weather_LBB15_58
weather_LBB15_53:
        and dword[stage], 0
        lea rax, [weather_L_str_32]
weather_LBB15_54:
        mov qword[notice], rax
weather_LBB15_55:
        xor ebx, ebx
weather_LBB15_56:
        mov eax, ebx
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
weather_LBB15_57:
        lea rdi, [rbp - 188]
        mov eax, dword[locale]
        lea rcx, [r15 + r14]
        mov rsi, qword[rcx + 8*rax + 16]
        call append
        lea rdi, [rbp - 80]
        mov rsi, qword[r14 + r15 + 8]
        call append
        test ebx, ebx
        lea rcx, [weather_L_str_127]
        lea rsi, [weather_L_str_126]
        cmove rsi, rcx
        mov rdi, rax
        call append
        lea rsi, [selected]
        lea rdi, [rbp - 304]
        call append
weather_LBB15_58:
        lea rdi, [myw]
        lea rsi, [rbp - 304]
        mov edx, 240
        call memcpy
        and dword[icon_width], 0
        cmp byte[myw+224], 0
        je weather_LBB15_60
        push 1
        pop rbx
        lea rdi, [weather_L_str_33]
        call endpoint
        lea rsi, [myw+224]
        mov rdi, rax
        call append
        lea rsi, [weather_L_str_34]
        mov rdi, rax
        call append
        mov dword[stage], 3
        jmp weather_LBB15_4
weather_LBB15_60:
        and dword[stage], 0
        and qword[notice], 0
        jmp weather_LBB15_55
paint_weather:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 296
        lea rdi, [city]
        call text_width
        cmp byte[myw], 0
        je weather_LBB16_1
        lea rsi, [myw]
        mov ebx, dword[myw+220]
        push 60
        pop r12
        mov eax, ebx
        cdq
        idiv r12d
        mov r14d, eax
        lea rdi, [rbp - 336]
        call append
        mov r15d, r14d
        neg r15d
        cmp ebx, -59
        lea rcx, [weather_L_str_35]
        lea rsi, [weather_L_str_36]
        cmovl rsi, rcx
        cmovge r15d, r14d
        mov rdi, rax
        call append
        mov rdi, rax
        mov eax, r15d
        xor edx, edx
        div r12d
        mov ebx, edx
        mov esi, eax
        call number
        test ebx, ebx
        je weather_LBB16_4
        cmp ebx, 10
        lea rcx, [weather_L_str_37]
        lea rsi, [weather_L_str_38]
        cmovb rsi, rcx
        mov rdi, rax
        call append
        mov rdi, rax
        mov esi, ebx
        call number
weather_LBB16_4:
        lea rsi, [weather_L_str_39]
        mov rdi, rax
        call append
        lea rdi, [rbp - 336]
        call text_width
        mov r14d, eax
        lea rdi, [myw+116]
        call text_width
        cmp eax, r14d
        cmovg r14d, eax
        jmp weather_LBB16_5
weather_LBB16_1:
        mov r14d, eax
weather_LBB16_5:
        cmp r14d, 273
        mov ebx, 272
        cmovge ebx, r14d
        mov eax, 888
        cmp ebx, eax
        cmovae ebx, eax
        add ebx, 32
        mov eax, dword[frame_w]
        test eax, eax
        jne weather_LBB16_7
        mov dword[frame_w], 304
        mov eax, 304
weather_LBB16_7:
        cmp ebx, eax
        je weather_LBB16_11
        mov edi, ebx
        call resize_weather
        test eax, eax
        je weather_LBB16_9
        mov dword[frame_w], ebx
        jmp weather_LBB16_11
weather_LBB16_9:
        mov ebx, dword[frame_w]
weather_LBB16_11:
        imul eax, ebx, 248
        mov ecx, dword[colors+20]
        xor edx, edx
        test eax, eax
        cmovle eax, edx
        shl rax, 2
        lea r14, [frame]
weather_LBB16_12:
        cmp rax, rdx
        je weather_LBB16_13
        mov dword[rdx + r14], ecx
        add rdx, 4
        jmp weather_LBB16_12
weather_LBB16_13:
        cmp byte[myw], 0
        je weather_LBB16_28
        push 16
        pop rbx
        push 4
        pop rsi
        lea rdx, [rbp - 336]
        mov edi, ebx
        call bold
        lea rdx, [myw+116]
        push 22
        pop rsi
        mov edi, ebx
        call bold
        mov eax, dword[icon_width]
        mov dword[rbp - 44], eax
        test eax, eax
        je weather_LBB16_21
        mov ecx, dword[icon_height]
        mov edx, dword[rbp - 44]
        shl edx, 8
        mov eax, -256
        add edx, eax
        mov dword[rbp - 72], edx
        mov edx, dword[frame_w]
        mov dword[rbp - 64], ecx
        shl ecx, 8
        add ecx, eax
        mov dword[rbp - 60], ecx
        mov qword[rbp - 88], rdx
        imul eax, edx, 37
        add eax, 10
        mov qword[rbp - 56], rax
        xor ecx, ecx
weather_LBB16_16:
        cmp ecx, 64
        je weather_LBB16_21
        mov eax, dword[rbp - 60]
        mov dword[rbp - 68], ecx
        imul eax, ecx
        cdq
        push 63
        pop rcx
        idiv ecx
        movzx ecx, al
        mov dword[rbp - 76], ecx
        sar eax, 8
        mov ecx, eax
        mov edx, dword[rbp - 44]
        imul ecx, edx
        movsxd rcx, ecx
        lea rsi, [pixels]
        lea rcx, [rsi + 4*rcx]
        inc eax
        xor r13d, r13d
        cmp eax, dword[rbp - 64]
        mov eax, 0
        cmovl eax, edx
        mov qword[rbp - 104], rcx
        lea rax, [rcx + 4*rax]
        mov qword[rbp - 96], rax
        xor edi, edi
weather_LBB16_18:
        cmp rdi, 64
        je weather_LBB16_19
        mov eax, r13d
        cdq
        push 63
        pop rcx
        idiv ecx
        movzx r15d, al
        sar eax, 8
        lea ecx, [rax + 1]
        cmp ecx, dword[rbp - 44]
        cmovge ecx, eax
        movsxd rbx, eax
        mov rax, qword[rbp - 104]
        mov qword[rbp - 112], rdi
        mov edi, dword[rax + 4*rbx]
        movsxd r14, ecx
        mov esi, dword[rax + 4*r14]
        mov edx, r15d
        call blend
        mov r12d, eax
        mov rax, qword[rbp - 96]
        mov edi, dword[rax + 4*rbx]
        mov esi, dword[rax + 4*r14]
        mov edx, r15d
        call blend
        mov edi, r12d
        mov esi, eax
        mov edx, dword[rbp - 76]
        call blend
        mov rdi, qword[rbp - 112]
        mov rcx, qword[rbp - 56]
        add ecx, edi
        movsxd rcx, ecx
        lea rdx, [frame]
        mov dword[rdx + 4*rcx], eax
        inc rdi
        add r13d, dword[rbp - 72]
        jmp weather_LBB16_18
weather_LBB16_19:
        mov ecx, dword[rbp - 68]
        inc ecx
        mov rax, qword[rbp - 56]
        add rax, qword[rbp - 88]
        mov qword[rbp - 56], rax
        jmp weather_LBB16_16
weather_LBB16_21:
        mov esi, dword[myw+228]
        lea rbx, [rbp - 336]
        mov rdi, rbx
        call number
        lea r14, [weather_L_str_40]
        mov rdi, rax
        mov rsi, r14
        call append
        mov cl, byte[myw+232]
        mov byte[rax], cl
        mov byte[rax + 1], 0
        push 102
        pop rdi
        push 58
        pop rsi
        mov rdx, rbx
        call bold
        movdqu xmm0, dqword[myw+100]
        pshufd xmm0, xmm0, 78
        lea r12, [rbp - 192]
        movdqa dqword[r12], xmm0
        mov eax, dword[myw+216]
        mov dword[r12 + 16], eax
        cmp dword[locale], 1
        lea rax, [weather_L_str_41]
        lea rcx, [weather_L_str_42]
        cmove rcx, rax
        mov qword[rbp - 160], rcx
        lea rax, [weather_L_str_43]
        lea rcx, [weather_L_str_45]
        lea rdx, [weather_L_str_46]
        cmove rdx, rcx
        lea rcx, [weather_L_str_47]
        lea rsi, [weather_L_str_48]
        cmove rsi, rcx
        cmp byte[myw+232], 70
        mov qword[rbp - 152], rax
        lea rax, [weather_L_str_44]
        cmovne rax, rdx
        mov qword[rbp - 144], rax
        mov qword[rbp - 136], r14
        mov qword[rbp - 128], rsi
        push 100
        pop r14
        xor r13d, r13d
        push 16
        pop r15
weather_LBB16_22:
        cmp r13, 40
        je weather_LBB16_23
        mov edx, dword[colors+32]
        mov eax, dword[locale]
        imul rax, rax, 48
        add rax, r13
        lea rcx, [labels]
        mov rcx, qword[rcx + rax]
        mov edi, r15d
        mov esi, r14d
        call draw_text
        mov esi, dword[r12]
        mov rdi, rbx
        test esi, esi
        js weather_LBB16_25
        call number
        mov rsi, qword[rbp + r13 - 160]
        mov rdi, rax
        jmp weather_LBB16_27
weather_LBB16_25:
        lea rsi, [weather_L_str_49]
weather_LBB16_27:
        call append
        mov edx, dword[colors+32]
        mov edi, 190
        mov esi, r14d
        mov rcx, rbx
        call draw_text
        add r14d, 18
        add r13, 8
        add r12, 4
        jmp weather_LBB16_22
weather_LBB16_23:
        lea r14, [frame]
        jmp weather_LBB16_30
weather_LBB16_28:
        cmp byte[city], 0
        je weather_LBB16_30
        lea rdx, [city]
        push 16
        pop rdi
        push 8
        pop rsi
        call bold
weather_LBB16_30:
        movsxd rbx, dword[frame_w]
        lea eax, [rbx - 120]
        push 2
        pop r15
        cdq
        idiv r15d
        mov dword[refresh_left], eax
        mov ecx, dword[colors+24]
        cdqe
        imul rdx, rbx, 768
        lea rax, [rdx + 4*rax]
        add r14, rax
        mov rax, rbx
        shl rax, 2
        mov edx, 192
weather_LBB16_31:
        cmp rdx, 222
        je weather_LBB16_37
        xor esi, esi
weather_LBB16_33:
        cmp rsi, 120
        je weather_LBB16_34
        mov dword[r14 + 4*rsi], ecx
        inc rsi
        jmp weather_LBB16_33
weather_LBB16_34:
        inc rdx
        add r14, rax
        jmp weather_LBB16_31
weather_LBB16_37:
        mov eax, dword[locale]
        imul rax, rax, 48
        lea rcx, [labels]
        mov r14, qword[rax + rcx + 40]
        mov rdi, r14
        call text_width
        sub ebx, eax
        mov eax, ebx
        cdq
        idiv r15d
        mov edx, dword[colors+28]
        mov edi, eax
        mov esi, 199
        mov rcx, r14
        call draw_text
        mov edx, dword[colors+32]
        cmp dword[myw+236], 0
        lea rax, [weather_L_str_51]
        lea rcx, [weather_L_str_50]
        cmove rcx, rax
        mov rax, qword[notice]
        test rax, rax
        cmovne rcx, rax
        push 12
        pop rdi
        mov esi, 227
        call draw_text
        add rsp, 296
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
text_width:
        push rbp
        mov rbp, rsp
        xor eax, eax
weather_LBB17_1:
        mov cl, byte[rdi]
        test cl, cl
        je weather_LBB17_3
        and cl, -64
        lea edx, [rax + 8]
        cmp cl, -128
        cmove edx, eax
        inc rdi
        mov eax, edx
        jmp weather_LBB17_1
weather_LBB17_3:
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        test esi, esi
        jns weather_LBB18_2
        mov byte[rdi], 45
        inc rdi
        neg ebx
weather_LBB18_2:
        push 10
        pop r14
        cmp ebx, 10
        jb weather_LBB18_4
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call number
        mov rdi, rax
weather_LBB18_4:
        mov eax, ebx
        xor edx, edx
        div r14d
        or dl, 48
        lea rax, [rdi + 1]
        mov byte[rdi], dl
        mov byte[rdi + 1], 0
        pop rbx
        pop r14
        pop rbp
        ret
bold:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14d, esi
        mov r15d, edi
        mov edx, dword[colors+32]
        mov rcx, rbx
        call draw_text
        inc r15d
        mov edx, dword[colors+32]
        mov edi, r15d
        mov esi, r14d
        mov rcx, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_text
weather_write:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, dword[wire_size]
        mov ecx, 65536
        push -10
        pop rax
        sub ecx, r14d
        jb weather_LBB20_3
        mov rbx, rsi
        cmp rcx, rsi
        jb weather_LBB20_3
        mov rsi, rdi
        lea rdi, [wire]
        add rdi, r14
        mov rdx, rbx
        call memcpy
        add ebx, r14d
        mov dword[wire_size], ebx
        xor eax, eax
weather_LBB20_3:
        pop rbx
        pop r14
        pop rbp
        ret
weather_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call update
        lea r14, [phase]
        mov r15, -9223372036854775792
        lea r12, [status_code]
weather_LBB21_1:
        mov r13d, dword[interval_ticks]
weather_LBB21_2:
        cmp byte[dirty], 0
        jne weather_LBB21_20
        mov eax, dword[r14]
        cmp eax, 1
        mov edi, 0
        sbb rdi, rdi
        or rdi, 1
        test r13d, r13d
        je weather_LBB21_6
        test eax, eax
        jne weather_LBB21_6
        call clock_ticks
        mov rdi, qword[wake_at]
        sub rdi, rax
        jbe weather_LBB21_18
weather_LBB21_6:
        call weather_wait
        test rax, r15
        jne weather_LBB21_21
        mov rbx, rax
        test bl, 1
        jne weather_LBB21_8
        test bl, 2
        je weather_LBB21_15
        call click_event
        movzx ecx, ax
        sub ecx, dword[refresh_left]
        cmp ecx, 119
        ja weather_LBB21_15
        shr eax, 16
        add eax, -192
        cmp eax, 30
        jae weather_LBB21_15
        jmp weather_LBB21_11
weather_LBB21_8:
        call key_event
        cmp al, 13
        je weather_LBB21_11
        movzx ecx, al
        cmp ecx, 27
        je weather_LBB21_21
        and eax, 65280
        cmp eax, 16128
        je weather_LBB21_11
weather_LBB21_15:
        cmp dword[r14], 0
        je weather_LBB21_19
        call weather_advance
        cmp dword[r14], 5
        jae weather_LBB21_17
weather_LBB21_19:
        bt ebx, 11
        jae weather_LBB21_2
        jmp weather_LBB21_20
weather_LBB21_11:
        call update
        jmp weather_LBB21_20
weather_LBB21_17:
        sete al
        movzx edi, al
        mov esi, dword[r12]
        call received
        mov edi, eax
        call request_next
weather_LBB21_20:
        call redraw_gui
        jmp weather_LBB21_1
weather_LBB21_18:
        call update
        jmp weather_LBB21_1
weather_LBB21_21:
        call weather_release
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
update:
        push rbp
        mov rbp, rsp
        call weather_release
        call weather_proxy
        call weather_colors
        call refresh_weather
        mov edi, eax
        call request_next
        mov byte[dirty], 1
        pop rbp
        ret
redraw_gui:
        push rbp
        mov rbp, rsp
        call paint_weather
        mov edi, dword[frame_w]
        mov esi, 248
        call present
        mov byte[dirty], 0
        pop rbp
        ret
allocate:
        push rbp
        mov rbp, rsp
        mov rcx, qword[arena_used]
        mov eax, 163840
        sub rax, rcx
        cmp rax, rdi
        jae weather_LBB24_3
        xor eax, eax
        jmp weather_LBB24_2
weather_LBB24_3:
        lea rax, [arena]
        add rax, rcx
        lea rdx, [rdi + 15]
        and rdx, -16
        add rdx, rcx
        mov qword[arena_used], rdx
        test esi, esi
        je weather_LBB24_2
        xor ecx, ecx
weather_LBB24_5:
        cmp rdi, rcx
        je weather_LBB24_2
        mov byte[rax + rcx], 0
        inc rcx
        jmp weather_LBB24_5
weather_LBB24_2:
        pop rbp
        ret
discard:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
json_alloc:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov rcx, qword[rdi + 16]
        sub rcx, rax
        cmp rcx, rsi
        jb weather_LBB26_3
        mov rcx, qword[rdi + 24]
        test rcx, rcx
        je weather_LBB26_4
        add rax, rsi
        mov qword[rdi], rax
        cmp rax, rcx
        jbe weather_LBB26_4
weather_LBB26_3:
        xor eax, eax
        pop rbp
        ret
weather_LBB26_4:
        mov rcx, qword[rdi + 40]
        mov rax, qword[rdi + 56]
        mov rdi, rsi
        mov esi, edx
        mov rdx, rax
        pop rbp
        jmp rcx
first:
        test rdi, rdi
        je weather_LBB27_1
        cmp dword[rdi + 8], 2
        jne weather_LBB27_1
        cmp dword[rdi + 16], 0
        je weather_LBB27_1
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 24]
        mov rax, qword[rax]
        pop rbp
        ret
weather_LBB27_1:
        xor eax, eax
        ret
        align 8
weather_LCPI28_0:
        dq 0x4415af1d78b58c40
numeric:
        push rbp
        mov rbp, rsp
        movsd xmm0, qword[weather_LCPI28_0]
        test rdi, rdi
        je weather_LBB28_5
        mov eax, dword[rdi + 8]
        cmp eax, 4
        je weather_LBB28_4
        cmp eax, 3
        jne weather_LBB28_5
        cvtsi2sd xmm0, qword[rdi + 16]
        jmp weather_LBB28_5
weather_LBB28_4:
        movsd xmm0, qword[rdi + 16]
weather_LBB28_5:
        pop rbp
        ret
        align 16
weather_LCPI29_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
weather_LCPI29_1:
        dq 0x40f86a0000000000
weather_LCPI29_2:
        dq 0x3fe0000000000000
coord:
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe weather_LBB29_2
        mov byte[rdi], 45
        inc rdi
        xorpd xmm0, dqword[weather_LCPI29_0]
weather_LBB29_2:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mulsd xmm0, qword[weather_LCPI29_1]
        addsd xmm0, qword[weather_LCPI29_2]
        cvttsd2si ebx, xmm0
        mov ecx, 100000
        mov eax, ebx
        cdq
        idiv ecx
        mov esi, eax
        call number
        mov rcx, rax
        mov byte[rax], 46
        inc rcx
        mov esi, 10000
        push 10
        pop rdi
weather_LBB29_3:
        test esi, esi
        je weather_LBB29_4
        mov eax, ebx
        cdq
        idiv esi
        cdq
        idiv edi
        add dl, 48
        mov byte[rcx], dl
        mov eax, esi
        cdq
        idiv edi
        inc rcx
        mov esi, eax
        jmp weather_LBB29_3
weather_LBB29_4:
        mov byte[rcx], 0
        mov rax, rcx
        add rsp, 8
        pop rbx
        pop rbp
        ret
measure:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rcx
        mov r14d, edx
        mov r15d, esi
        call numeric
        cvtsi2sd xmm1, r15d
        xor eax, eax
        ucomisd xmm0, xmm1
        jb weather_LBB30_3
        cvtsi2sd xmm1, r14d
        ucomisd xmm1, xmm0
        jb weather_LBB30_3
        cvttsd2si eax, xmm0
        mov dword[rbx], eax
        push 1
        pop rax
weather_LBB30_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
blend:
        push rbp
        mov rbp, rsp
        mov ecx, 16711935
        mov r8d, edi
        and r8d, ecx
        mov eax, 256
        sub eax, edx
        imul r8d, eax
        mov r9d, esi
        and r9d, ecx
        imul r9d, edx
        add r9d, r8d
        shr r9d, 8
        mov r8d, 65280
        and edi, r8d
        imul eax, edi
        and esi, r8d
        imul esi, edx
        add eax, esi
        shr eax, 8
        and r9d, ecx
        and eax, r8d
        or eax, r9d
        pop rbp
        ret
request_next:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov eax, edi
        lea rbx, [url]
        lea r14, [weather_url]
        lea r12, [status_code]
        lea r15, [phase]
weather_LBB32_1:
        test eax, eax
        je weather_LBB32_6
        mov rdi, rbx
        mov rsi, r14
        call append
        and dword[r12], 0
        mov dword[r15], 6
        call weather_parse_url
        test eax, eax
        je weather_LBB32_4
        call weather_begin
weather_LBB32_4:
        cmp dword[r15], 5
        jb weather_LBB32_8
        sete al
        movzx edi, al
        mov esi, dword[r12]
        call received
        jmp weather_LBB32_1
weather_LBB32_6:
        and dword[r15], 0
        cmp dword[interval_ticks], 0
        je weather_LBB32_8
        call clock_ticks
        mov ecx, dword[interval_ticks]
        add rcx, rax
        mov qword[wake_at], rcx
weather_LBB32_8:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 4
reltable.refresh_weather:
        dd weather_L_str-reltable.refresh_weather
        dd weather_L_str_1-reltable.refresh_weather
        dd weather_L_str_2-reltable.refresh_weather
weather_L_str:
        db 47,83,69,84,84,73,78,71,83,47,87,69,65,84,72,69,82,46,74,83,79,78,0
weather_L_str_1:
        db 47,75,79,76,73,66,82,73,79,83,47,83,69,84,84,73,78,71,83,47,87,69,65,84,72,69,82,46,74,83,79,78,0
weather_L_str_2:
        db 47,83,89,83,47,83,69,84,84,73,78,71,83,47,87,69,65,84,72,69,82,46,74,83,79,78,0
weather_L_str_3:
        db 101,110,0
weather_L_str_4:
        db 67,101,108,115,105,117,115,0
weather_L_str_5:
        db 84,111,107,101,110,0
weather_L_str_6:
        db 76,97,110,103,0
weather_L_str_7:
        db 65,117,116,111,85,112,100,97,116,101,0
weather_L_str_8:
        db 76,111,99,97,116,105,111,110,0
weather_L_str_9:
        db 67,104,101,99,107,32,87,69,65,84,72,69,82,46,74,83,79,78,0
weather_L_str_10:
        db 114,117,0
weather_L_str_11:
        db 100,101,0
weather_L_str_12:
        db 85,115,101,80,114,111,120,121,0
weather_L_str_13:
        db 79,112,101,110,77,101,116,101,111,0
weather_L_str_14:
        db 103,101,111,99,111,100,105,110,103,45,97,112,105,46,111,112,101,110,45,109,101,116,101,111,46,99,111,109,47,118,49,47,115,101,97,114,99,104,63,110,97,109,101,61,0
weather_L_str_15:
        db 38,99,111,117,110,116,61,49,38,108,97,110,103,117,97,103,101,61,0
weather_L_str_16:
        db 79,112,101,110,87,101,97,116,104,101,114,32,116,111,107,101,110,32,109,105,115,115,105,110,103,0
weather_L_str_17:
        db 65,108,108,111,119,73,110,115,101,99,117,114,101,72,84,84,80,0
weather_L_str_18:
        db 83,101,116,32,85,115,101,80,114,111,120,121,32,111,114,32,65,108,108,111,119,73,110,115,101,99,117,114,101,72,84,84,80,0
weather_L_str_19:
        db 97,112,105,46,111,112,101,110,119,101,97,116,104,101,114,109,97,112,46,111,114,103,47,100,97,116,97,47,50,46,53,47,119,101,97,116,104,101,114,63,113,61,0
weather_L_str_20:
        db 38,97,112,112,105,100,61,0
weather_L_str_21:
        db 38,117,110,105,116,115,61,0
weather_L_str_22:
        db 109,101,116,114,105,99,0
weather_L_str_23:
        db 105,109,112,101,114,105,97,108,0
weather_L_str_24:
        db 115,116,97,110,100,97,114,100,0
weather_L_str_25:
        db 38,108,97,110,103,61,0
weather_L_str_26:
        db 85,112,100,97,116,105,110,103,46,46,46,0
weather_L_str_27:
        db 73,110,118,97,108,105,100,32,79,112,101,110,87,101,97,116,104,101,114,32,116,111,107,101,110,0
weather_L_str_28:
        db 76,111,99,97,116,105,111,110,32,110,111,116,32,102,111,117,110,100,0
weather_L_str_29:
        db 82,101,113,117,101,115,116,32,108,105,109,105,116,32,114,101,97,99,104,101,100,0
weather_L_str_30:
        db 67,111,110,110,101,99,116,105,111,110,32,101,114,114,111,114,0
weather_L_str_31:
        db 73,110,118,97,108,105,100,32,119,101,97,116,104,101,114,32,114,101,115,112,111,110,115,101,0
weather_L_str_32:
        db 73,110,99,111,109,112,108,101,116,101,32,119,101,97,116,104,101,114,32,114,101,115,112,111,110,115,101,0
weather_L_str_33:
        db 111,112,101,110,119,101,97,116,104,101,114,109,97,112,46,111,114,103,47,105,109,103,47,119,47,0
weather_L_str_34:
        db 46,112,110,103,0
weather_L_str_35:
        db 32,40,85,84,67,45,0
weather_L_str_36:
        db 32,40,85,84,67,43,0
weather_L_str_37:
        db 58,48,0
weather_L_str_38:
        db 58,0
weather_L_str_39:
        db 41,0
weather_L_str_40:
        db 194,176,0
weather_L_str_41:
        db 32,208,179,208,159,208,176,0
weather_L_str_42:
        db 32,104,80,97,0
weather_L_str_43:
        db 32,37,0
weather_L_str_44:
        db 32,109,112,104,0
weather_L_str_45:
        db 32,208,188,47,209,129,0
weather_L_str_46:
        db 32,109,47,115,0
weather_L_str_47:
        db 32,208,188,0
weather_L_str_48:
        db 32,109,0
        align 16
labels:
        dq weather_L_str_128
        dq weather_L_str_129
        dq weather_L_str_130
        dq weather_L_str_131
        dq weather_L_str_132
        dq weather_L_str_133
        dq weather_L_str_134
        dq weather_L_str_135
        dq weather_L_str_136
        dq weather_L_str_137
        dq weather_L_str_138
        dq weather_L_str_139
        dq weather_L_str_140
        dq weather_L_str_141
        dq weather_L_str_142
        dq weather_L_str_143
        dq weather_L_str_144
        dq weather_L_str_145
weather_L_str_49:
        db 45,0
weather_L_str_50:
        db 79,112,101,110,45,77,101,116,101,111,32,47,32,79,112,101,110,87,101,97,116,104,101,114,32,105,99,111,110,115,0
weather_L_str_51:
        db 79,112,101,110,87,101,97,116,104,101,114,0
        align 8
json_value_none:
        db 40 dup 0
weather_L_str_52:
        db 104,116,116,112,115,58,47,47,0
weather_L_str_53:
        db 104,116,116,112,58,47,47,0
        align 16
encode.hex:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
weather_L_str_54:
        db 114,101,115,117,108,116,115,0
weather_L_str_55:
        db 108,97,116,105,116,117,100,101,0
weather_L_str_56:
        db 108,111,110,103,105,116,117,100,101,0
weather_L_str_57:
        db 110,97,109,101,0
weather_L_str_58:
        db 97,112,105,46,111,112,101,110,45,109,101,116,101,111,46,99,111,109,47,118,49,47,102,111,114,101,99,97,115,116,63,108,97,116,105,116,117,100,101,61,0
weather_L_str_59:
        db 38,108,111,110,103,105,116,117,100,101,61,0
weather_L_str_60:
        db 38,116,105,109,101,122,111,110,101,61,97,117,116,111,38,99,117,114,114,101,110,116,61,116,101,109,112,101,114,97,116,117,114,101,95,50,109,44,114,101,108,97,116,105,118,101,95,104,117,109,105,100,105,116,121,95,50,109,44,119,101,97,116,104,101,114,95,99,111,100,101,44,112,114,101,115,115,117,114,101,95,109,115,108,44,119,105,110,100,95,115,112,101,101,100,95,49,48,109,44,119,105,110,100,95,100,105,114,101,99,116,105,111,110,95,49,48,109,44,118,105,115,105,98,105,108,105,116,121,44,105,115,95,100,97,121,38,119,105,110,100,95,115,112,101,101,100,95,117,110,105,116,61,0
weather_L_str_61:
        db 109,112,104,38,116,101,109,112,101,114,97,116,117,114,101,95,117,110,105,116,61,102,97,104,114,101,110,104,101,105,116,0
weather_L_str_62:
        db 109,115,0
weather_L_str_63:
        db 99,117,114,114,101,110,116,0
weather_L_str_64:
        db 109,97,105,110,0
weather_L_str_65:
        db 119,105,110,100,0
weather_L_str_66:
        db 116,101,109,112,101,114,97,116,117,114,101,95,50,109,0
weather_L_str_67:
        db 116,101,109,112,0
weather_L_str_68:
        db 112,114,101,115,115,117,114,101,95,109,115,108,0
weather_L_str_69:
        db 112,114,101,115,115,117,114,101,0
weather_L_str_70:
        db 114,101,108,97,116,105,118,101,95,104,117,109,105,100,105,116,121,95,50,109,0
weather_L_str_71:
        db 104,117,109,105,100,105,116,121,0
weather_L_str_72:
        db 117,116,99,95,111,102,102,115,101,116,95,115,101,99,111,110,100,115,0
weather_L_str_73:
        db 116,105,109,101,122,111,110,101,0
weather_L_str_74:
        db 118,105,115,105,98,105,108,105,116,121,0
weather_L_str_75:
        db 119,105,110,100,95,115,112,101,101,100,95,49,48,109,0
weather_L_str_76:
        db 115,112,101,101,100,0
weather_L_str_77:
        db 119,105,110,100,95,100,105,114,101,99,116,105,111,110,95,49,48,109,0
weather_L_str_78:
        db 100,101,103,0
weather_L_str_79:
        db 119,101,97,116,104,101,114,95,99,111,100,101,0
weather_L_str_80:
        db 105,115,95,100,97,121,0
weather_L_str_81:
        db 119,101,97,116,104,101,114,0
weather_L_str_82:
        db 100,101,115,99,114,105,112,116,105,111,110,0
weather_L_str_83:
        db 105,99,111,110,0
        align 16
condition.map:
        dd 0
        dd 0
        dq weather_L_str_84
        dq weather_L_str_85
        dq weather_L_str_86
        dq weather_L_str_87
        dd 1
        dd 1
        dq weather_L_str_88
        dq weather_L_str_89
        dq weather_L_str_90
        dq weather_L_str_91
        dd 2
        dd 2
        dq weather_L_str_92
        dq weather_L_str_93
        dq weather_L_str_94
        dq weather_L_str_95
        dd 3
        dd 3
        dq weather_L_str_96
        dq weather_L_str_97
        dq weather_L_str_98
        dq weather_L_str_99
        dd 45
        dd 48
        dq weather_L_str_100
        dq weather_L_str_101
        dq weather_L_str_102
        dq weather_L_str_103
        dd 51
        dd 57
        dq weather_L_str_104
        dq weather_L_str_105
        dq weather_L_str_106
        dq weather_L_str_107
        dd 61
        dd 67
        dq weather_L_str_108
        dq weather_L_str_109
        dq weather_L_str_110
        dq weather_L_str_111
        dd 71
        dd 77
        dq weather_L_str_112
        dq weather_L_str_113
        dq weather_L_str_114
        dq weather_L_str_115
        dd 80
        dd 82
        dq weather_L_str_104
        dq weather_L_str_116
        dq weather_L_str_117
        dq weather_L_str_118
        dd 85
        dd 86
        dq weather_L_str_112
        dq weather_L_str_119
        dq weather_L_str_120
        dq weather_L_str_121
        dd 95
        dd 99
        dq weather_L_str_122
        dq weather_L_str_123
        dq weather_L_str_124
        dq weather_L_str_125
weather_L_str_84:
        db 48,49,0
weather_L_str_85:
        db 67,108,101,97,114,32,115,107,121,0
weather_L_str_86:
        db 208,175,209,129,208,189,208,190,0
weather_L_str_87:
        db 75,108,97,114,0
weather_L_str_88:
        db 48,50,0
weather_L_str_89:
        db 77,97,105,110,108,121,32,99,108,101,97,114,0
weather_L_str_90:
        db 208,156,208,176,208,187,208,190,208,190,208,177,208,187,208,176,209,135,208,189,208,190,0
weather_L_str_91:
        db 77,101,105,115,116,32,107,108,97,114,0
weather_L_str_92:
        db 48,51,0
weather_L_str_93:
        db 80,97,114,116,108,121,32,99,108,111,117,100,121,0
weather_L_str_94:
        db 208,159,208,181,209,128,208,181,208,188,208,181,208,189,208,189,208,176,209,143,32,208,190,208,177,208,187,208,176,209,135,208,189,208,190,209,129,209,130,209,140,0
weather_L_str_95:
        db 84,101,105,108,119,101,105,115,101,32,98,101,119,195,182,108,107,116,0
weather_L_str_96:
        db 48,52,0
weather_L_str_97:
        db 79,118,101,114,99,97,115,116,0
weather_L_str_98:
        db 208,159,208,176,209,129,208,188,209,131,209,128,208,189,208,190,0
weather_L_str_99:
        db 66,101,100,101,99,107,116,0
weather_L_str_100:
        db 53,48,0
weather_L_str_101:
        db 70,111,103,0
weather_L_str_102:
        db 208,162,209,131,208,188,208,176,208,189,0
weather_L_str_103:
        db 78,101,98,101,108,0
weather_L_str_104:
        db 48,57,0
weather_L_str_105:
        db 68,114,105,122,122,108,101,0
weather_L_str_106:
        db 208,156,208,190,209,128,208,190,209,129,209,140,0
weather_L_str_107:
        db 78,105,101,115,101,108,114,101,103,101,110,0
weather_L_str_108:
        db 49,48,0
weather_L_str_109:
        db 82,97,105,110,0
weather_L_str_110:
        db 208,148,208,190,208,182,208,180,209,140,0
weather_L_str_111:
        db 82,101,103,101,110,0
weather_L_str_112:
        db 49,51,0
weather_L_str_113:
        db 83,110,111,119,0
weather_L_str_114:
        db 208,161,208,189,208,181,208,179,0
weather_L_str_115:
        db 83,99,104,110,101,101,0
weather_L_str_116:
        db 82,97,105,110,32,115,104,111,119,101,114,115,0
weather_L_str_117:
        db 208,155,208,184,208,178,208,181,208,189,209,140,0
weather_L_str_118:
        db 82,101,103,101,110,115,99,104,97,117,101,114,0
weather_L_str_119:
        db 83,110,111,119,32,115,104,111,119,101,114,115,0
weather_L_str_120:
        db 208,161,208,189,208,181,208,179,208,190,208,191,208,176,208,180,0
weather_L_str_121:
        db 83,99,104,110,101,101,115,99,104,97,117,101,114,0
weather_L_str_122:
        db 49,49,0
weather_L_str_123:
        db 84,104,117,110,100,101,114,115,116,111,114,109,0
weather_L_str_124:
        db 208,147,209,128,208,190,208,183,208,176,0
weather_L_str_125:
        db 71,101,119,105,116,116,101,114,0
weather_L_str_126:
        db 100,0
weather_L_str_127:
        db 110,0
weather_L_str_128:
        db 80,114,101,115,115,117,114,101,58,0
weather_L_str_129:
        db 72,117,109,105,100,105,116,121,58,0
weather_L_str_130:
        db 87,105,110,100,32,115,112,101,101,100,58,0
weather_L_str_131:
        db 87,105,110,100,32,100,105,114,101,99,116,105,111,110,58,0
weather_L_str_132:
        db 86,105,115,105,98,105,108,105,116,121,58,0
weather_L_str_133:
        db 82,101,102,114,101,115,104,0
weather_L_str_134:
        db 208,148,208,176,208,178,208,187,208,181,208,189,208,184,208,181,58,0
weather_L_str_135:
        db 208,146,208,187,208,176,208,182,208,189,208,190,209,129,209,130,209,140,58,0
weather_L_str_136:
        db 208,161,208,186,208,190,209,128,208,190,209,129,209,130,209,140,32,208,178,208,181,209,130,209,128,208,176,58,0
weather_L_str_137:
        db 208,157,208,176,208,191,209,128,208,176,208,178,208,187,208,181,208,189,208,184,208,181,32,208,178,208,181,209,130,209,128,208,176,58,0
weather_L_str_138:
        db 208,146,208,184,208,180,208,184,208,188,208,190,209,129,209,130,209,140,58,0
weather_L_str_139:
        db 208,158,208,177,208,189,208,190,208,178,208,184,209,130,209,140,0
weather_L_str_140:
        db 68,114,117,99,107,58,0
weather_L_str_141:
        db 76,117,102,116,102,101,117,99,104,116,105,103,107,101,105,116,58,0
weather_L_str_142:
        db 87,105,110,100,103,101,115,99,104,119,105,110,100,105,103,107,101,105,116,58,0
weather_L_str_143:
        db 87,105,110,100,114,105,99,104,116,117,110,103,58,0
weather_L_str_144:
        db 83,105,99,104,116,98,97,114,107,101,105,116,58,0
weather_L_str_145:
        db 65,107,116,117,97,108,105,115,105,101,114,101,110,0
virtual at weather_bss
        align 16
wire:
        rb 65552
        align 4
interval_ticks:
        dd 0
        align 16
token:
        rb 128
        align 1
lang:
        rb 3
        align 16
city:
        rb 100
        align 4
locale:
        rb 4
        align 1
unit:
        rb 1
        align 4
proxy:
        rb 4
        align 4
meteo:
        rb 4
        align 4
stage:
        rb 4
        align 8
notice:
        rb 8
        align 4
icon_width:
        rb 4
        align 4
icon_height:
        rb 4
        align 4
wire_size:
        dd 0
        align 4
myw:
        rb 240
        align 4
frame_w:
        dd 0
        align 16
colors:
        rb 40
        align 16
frame:
        rb 912640
        align 4
refresh_left:
        dd 0
        align 16
pixels:
        rb 65536
        align 16
weather_url:
        rb 4096
        align 8
arena_used:
        rb 8
        align 16
arena:
        rb 163840
        align 16
selected:
        rb 100
        align 4
dirty:
        rb 1
        align 8
wake_at:
        rb 8
assert $ <= 0x1007ef000
end virtual
