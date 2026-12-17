; Generated native x86-64 assembly.
dw_hid_step:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r10, rcx
        mov r9d, edx
        mov r12, rsi
        mov rbx, rdi
        rdtsc
        mov r11, rax
        mov r14, rdx
        cmp dword[rdi + 3652], 0
        push 4
        pop rsi
        push -1
        pop rcx
        mov qword[rbp - 56], r9
        mov qword[rbp - 64], r10
        je dw_i2c_LBB0_35
dw_i2c_LBB0_1:
        shl r14, 32
        or r11, r14
        lea r14d, [r9 + 5]
        push 3
        pop r13
        xor r15d, r15d
        mov qword[rbp - 120], rbx
dw_i2c_LBB0_2:
        cmp r15d, 65536
        je dw_i2c_LBB0_107
        test r15b, 15
        jne dw_i2c_LBB0_5
        rdtsc
        shl rdx, 32
        or rdx, rax
        sub rdx, r11
        cmp rdx, r10
        jae dw_i2c_LBB0_107
dw_i2c_LBB0_5:
        mov eax, dword[rbx + 3652]
        cmp eax, 3
        jne dw_i2c_LBB0_9
        test dword[r12 + 108], 2
        je dw_i2c_LBB0_8
        cmp r9d, dword[rbx + 3676]
        js dw_i2c_LBB0_107
dw_i2c_LBB0_8:
        mov dword[r12 + 108], 0
        mov dword[rbx + 3652], 1
        mov dword[rbx + 3676], r14d
        mov dword[rbx + 3612], 10
        jmp dw_i2c_LBB0_11
dw_i2c_LBB0_9:
        cmp r9d, dword[rbx + 3676]
        jns dw_i2c_LBB0_70
        cmp eax, 1
        jne dw_i2c_LBB0_16
dw_i2c_LBB0_11:
        mov eax, dword[r12 + 156]
        test al, 1
        jne dw_i2c_LBB0_34
        mov eax, dword[rbx + 3612]
        test eax, eax
        je dw_i2c_LBB0_14
        cmp eax, 10
        jne dw_i2c_LBB0_15
        jmp dw_i2c_LBB0_76
dw_i2c_LBB0_14:
        xor edx, edx
        mov dword[r12 + 48], edx
        mov dword[r12], 101
        cmp dword[rbx + 2056], edx
        mov eax, 145
        mov ecx, 130
        cmove eax, ecx
        mov ecx, 225
        mov esi, 200
        cmove ecx, esi
        mov dword[r12 + 28], eax
        mov dword[r12 + 32], ecx
        shl eax, 2
        mov dword[r12 + 20], eax
        shl ecx, 2
        mov dword[r12 + 24], ecx
        cmp dword[rbx + 2056], edx
        push 45
        pop rax
        push 28
        pop rcx
        cmove eax, ecx
        mov dword[r12 + 124], eax
        mov dword[r12 + 56], edx
        mov dword[r12 + 60], edx
        mov dword[rbx + 3612], 1
        mov dword[rbx + 3704], 100
        mov rdi, rbx
        mov esi, r9d
        mov ebx, r14d
        mov r14d, r13d
        mov r13, r11
        call begin
        mov r11, r13
        mov r13d, r14d
        mov r14d, ebx
        mov rbx, qword[rbp - 120]
        mov r10, qword[rbp - 64]
        mov r9, qword[rbp - 56]
dw_i2c_LBB0_15:
        mov eax, dword[rbx + 3616]
        xor edx, edx
        div r13d
        lea rcx, [addresses]
        movzx eax, byte[rax + rcx]
        mov dword[r12 + 4], eax
        mov eax, dword[r12 + 64]
        mov dword[r12 + 108], 1
        mov dword[rbx + 3652], 2
dw_i2c_LBB0_16:
        test dword[r12 + 52], 74
        jne dw_i2c_LBB0_54
        mov ecx, dword[r12 + 112]
        test cl, 8
        je dw_i2c_LBB0_20
        mov eax, dword[rbx + 3672]
        cmp eax, dword[rbx + 3668]
        jae dw_i2c_LBB0_20
        mov ecx, dword[r12 + 16]
        lea edx, [rax + 1]
        mov dword[rbx + 3672], edx
        mov byte[rbx + rax], cl
        mov dword[rbx + 3676], r14d
        jmp dw_i2c_LBB0_34
dw_i2c_LBB0_20:
        mov eax, dword[rbx + 3656]
        mov edx, dword[rbx + 3664]
        test cl, 2
        jne dw_i2c_LBB0_24
dw_i2c_LBB0_21:
        cmp edx, eax
        jne dw_i2c_LBB0_34
        and ecx, 36
        cmp ecx, 4
        jne dw_i2c_LBB0_34
        mov eax, dword[rbx + 3660]
        cmp dword[rbx + 3672], eax
        jne dw_i2c_LBB0_34
        jmp dw_i2c_LBB0_80
dw_i2c_LBB0_24:
        cmp edx, eax
        jae dw_i2c_LBB0_27
        cmp dword[rbx + 3612], 8
        jne dw_i2c_LBB0_30
        movzx ecx, byte[rbx + rdx + 3544]
        jmp dw_i2c_LBB0_31
dw_i2c_LBB0_27:
        mov esi, dword[rbx + 3660]
        mov edi, dword[rbx + 3668]
        cmp edi, esi
        jae dw_i2c_LBB0_21
        mov r8d, edi
        sub r8d, dword[rbx + 3672]
        cmp r8d, dword[rbx + 3608]
        jae dw_i2c_LBB0_21
        xor ecx, ecx
        test eax, eax
        setne cl
        shl ecx, 10
        mov eax, 256
        or ecx, eax
        test edi, edi
        cmovne ecx, eax
        inc edi
        mov dword[rbx + 3668], edi
        lea eax, [rcx + 512]
        cmp edi, esi
        cmovne eax, ecx
        mov dword[r12 + 16], eax
        jmp dw_i2c_LBB0_34
dw_i2c_LBB0_30:
        mov esi, dword[rbx + 3680]
        lea ecx, [8*rdx]
        shr esi, cl
        movzx ecx, sil
dw_i2c_LBB0_31:
        inc edx
        mov dword[rbx + 3664], edx
        cmp edx, eax
        jne dw_i2c_LBB0_33
        cmp dword[rbx + 3660], 0
        lea eax, [rcx + 512]
        cmovne eax, ecx
        mov ecx, eax
dw_i2c_LBB0_33:
        mov dword[r12 + 16], ecx
dw_i2c_LBB0_34:
        inc r15d
        jmp dw_i2c_LBB0_2
dw_i2c_LBB0_35:
        mov eax, dword[rbx + 3612]
        test eax, eax
        je dw_i2c_LBB0_51
dw_i2c_LBB0_36:
        cmp eax, 9
        jne dw_i2c_LBB0_42
        test byte[rbx + 2052], 2
        je dw_i2c_LBB0_42
        mov ecx, dword[rbx + 2464]
        test ecx, ecx
        je dw_i2c_LBB0_42
        mov edx, dword[rbx + 2072]
        test edx, edx
        je dw_i2c_LBB0_85
        cmp r9d, dword[rbx + 2468]
        js dw_i2c_LBB0_42
        and dword[rbx + 2464], 0
        mov ecx, dword[rbx + 2460]
        cmp ecx, edx
        jne dw_i2c_LBB0_85
dw_i2c_LBB0_42:
        cmp r9d, dword[rbx + 3620]
        js dw_i2c_LBB0_107
        cmp eax, 3
        jne dw_i2c_LBB0_50
        mov eax, dword[rbx + 2052]
        test eax, eax
        je dw_i2c_LBB0_91
        cmp dword[rbx + 3684], 0
        mov ecx, esi
        je dw_i2c_LBB0_49
        test al, 2
        je dw_i2c_LBB0_96
        cmp dword[rbx + 2232], 0
        je dw_i2c_LBB0_96
        push 8
        pop rcx
dw_i2c_LBB0_49:
        mov dword[rbx + 3612], ecx
dw_i2c_LBB0_50:
        mov dword[r12 + 108], 0
        mov rdi, rbx
        mov esi, r9d
        mov r15, r11
        call begin
        mov r11, r15
        mov r10, qword[rbp - 64]
        mov r9, qword[rbp - 56]
        jmp dw_i2c_LBB0_1
dw_i2c_LBB0_51:
        mov eax, dword[r12 + 252]
        cmp eax, 1146552640
        jne dw_i2c_LBB0_53
        test dword[r12 + 112], 40
        je dw_i2c_LBB0_81
dw_i2c_LBB0_53:
        mov rsi, rcx
        jmp dw_i2c_LBB0_108
dw_i2c_LBB0_54:
        mov dword[r12 + 108], 0
        mov eax, dword[r12 + 64]
        mov cl, 1
dw_i2c_LBB0_55:
        mov dword[r12 + 108], 0
        and dword[rbx + 3652], 0
        mov dword[rbx + 3620], r9d
        mov eax, dword[rbx + 3612]
        test cl, cl
        je dw_i2c_LBB0_57
        lea ecx, [rax - 6]
        cmp ecx, 3
        jae dw_i2c_LBB0_72
dw_i2c_LBB0_57:
        and dword[rbx + 3624], 0
        cmp eax, 9
        je dw_i2c_LBB0_109
        cmp eax, 2
        je dw_i2c_LBB0_97
        cmp eax, 4
        je dw_i2c_LBB0_104
        cmp eax, 5
        je dw_i2c_LBB0_103
        cmp eax, 6
        je dw_i2c_LBB0_86
        cmp eax, 7
        je dw_i2c_LBB0_92
        cmp eax, 8
        je dw_i2c_LBB0_96
        cmp eax, 1
        jne dw_i2c_LBB0_107
        movzx ecx, word[rbx + 4]
        mov dword[rbx + 3636], ecx
        movzx eax, word[rbx + 10]
        mov dword[rbx + 2048], eax
        cmp word[rbx], 30
        jne dw_i2c_LBB0_91
        cmp word[rbx + 2], 256
        setne dl
        add ecx, -2049
        cmp cx, -2048
        setb cl
        add eax, -257
        cmp ax, -254
        setb al
        or al, cl
        or al, dl
        cmp al, 1
        je dw_i2c_LBB0_91
        movzx eax, word[rbx + 6]
        mov dword[rbx + 3640], eax
        movzx eax, word[rbx + 8]
        mov dword[rbx + 3644], eax
        movzx eax, word[rbx + 16]
        mov dword[rbx + 3648], eax
        movzx eax, word[rbx + 18]
        mov dword[rbx + 3536], eax
        cmp word[rbx + 20], 2362
        mov eax, 0
        jne dw_i2c_LBB0_69
        xor eax, eax
        cmp word[rbx + 22], 597
        sete al
dw_i2c_LBB0_69:
        mov dword[rbx + 3540], eax
        jmp dw_i2c_LBB0_114
dw_i2c_LBB0_70:
        cmp eax, 1
        push -1
        pop rsi
        je dw_i2c_LBB0_108
        mov dword[r12 + 108], r13d
        mov dword[rbx + 3652], r13d
        add r9d, 2
        mov dword[rbx + 3676], r9d
        jmp dw_i2c_LBB0_107
dw_i2c_LBB0_72:
        cmp eax, 2
        je dw_i2c_LBB0_87
        cmp eax, 9
        jne dw_i2c_LBB0_88
        mov eax, dword[rbx + 3624]
        inc eax
        mov dword[rbx + 3624], eax
        cmp eax, 3
        jne dw_i2c_LBB0_115
        xor byte[rbx + 3628], 1
        jmp dw_i2c_LBB0_105
dw_i2c_LBB0_76:
        xor eax, eax
        lea rcx, [settings]
dw_i2c_LBB0_77:
        cmp rax, 10
        je dw_i2c_LBB0_79
        movzx edx, byte[rax + rcx]
        mov esi, dword[rbx + 4*rax + 3564]
        and edx, -4
        mov dword[r12 + rdx], esi
        inc rax
        jmp dw_i2c_LBB0_77
dw_i2c_LBB0_79:
        mov eax, dword[rbx + 3604]
        mov dword[r12 + 108], eax
        push -1
        jmp dw_i2c_LBB0_250
dw_i2c_LBB0_80:
        mov ecx, dword[r12 + 52]
        and ecx, 64
        shr ecx, 6
        jmp dw_i2c_LBB0_55
dw_i2c_LBB0_81:
        mov eax, dword[r12 + 108]
        and eax, 1
        mov dword[rbx + 3604], eax
        xor eax, eax
        lea rcx, [settings]
dw_i2c_LBB0_82:
        cmp rax, 10
        je dw_i2c_LBB0_84
        movzx edx, byte[rax + rcx]
        and edx, -4
        mov edx, dword[r12 + rdx]
        mov dword[rbx + 4*rax + 3564], edx
        inc rax
        jmp dw_i2c_LBB0_82
dw_i2c_LBB0_84:
        mov eax, dword[r12 + 244]
        movzx ecx, ah
        inc ecx
        test al, al
        push 8
        pop rax
        cmovs eax, ecx
        mov dword[rbx + 3608], eax
        mov dword[rbx + 3620], r9d
        mov eax, dword[rbx + 3612]
        jmp dw_i2c_LBB0_36
dw_i2c_LBB0_85:
        and qword[rbx + 2060], 0
        and dword[rbx + 2068], 0
        mov dword[rbx + 2072], ecx
dw_i2c_LBB0_249:
        push -4
        jmp dw_i2c_LBB0_250
dw_i2c_LBB0_86:
        mov dword[rbx + 3612], 7
        jmp dw_i2c_LBB0_107
dw_i2c_LBB0_87:
        cmp dword[rbx + 3684], 0
        je dw_i2c_LBB0_117
dw_i2c_LBB0_88:
        cmp dword[rbx + 2052], 0
        je dw_i2c_LBB0_91
        cmp dword[rbx + 3684], 0
        je dw_i2c_LBB0_91
        mov dword[rbx + 3612], 10
        jmp dw_i2c_LBB0_107
dw_i2c_LBB0_91:
        mov rdi, rbx
        call advance
        jmp dw_i2c_LBB0_107
dw_i2c_LBB0_92:
        mov dword[rbx + 3684], 1
        inc r9d
        mov dword[rbx + 3620], r9d
        mov eax, dword[rbx + 2052]
        test eax, eax
        je dw_i2c_LBB0_114
        test al, 2
        je dw_i2c_LBB0_96
        lea rdi, [rbx + 2060]
        call pad_reset
        cmp dword[rbx + 2232], 0
        je dw_i2c_LBB0_96
        mov dword[rbx + 3612], 8
        jmp dw_i2c_LBB0_107
dw_i2c_LBB0_96:
        mov dword[rbx + 3612], 9
        push -2
dw_i2c_LBB0_250:
        pop rsi
        jmp dw_i2c_LBB0_108
dw_i2c_LBB0_97:
        lea r12, [rbx + 2060]
        mov r14d, dword[rbx + 3636]
        mov r15d, dword[rbx + 2048]
        add r15d, -2
        mov rdi, r12
        mov rsi, rbx
        mov edx, r14d
        mov ecx, r15d
        xor r8d, r8d
        call pad_scan
        test eax, eax
        je dw_i2c_LBB0_102
        mov rdi, r12
        mov rsi, rbx
        mov edx, r14d
        mov ecx, r15d
        mov r8d, eax
        call pad_scan
        test eax, eax
        je dw_i2c_LBB0_102
        mov dword[rbx + 2052], 2
        cmp dword[rbx + 3540], 0
        je dw_i2c_LBB0_102
        cmp dword[rbx + 2232], 0
        jne dw_i2c_LBB0_102
        mov rax, 4294967299
        mov qword[rbx + 2232], rax
dw_i2c_LBB0_102:
        mov dword[rbx + 3612], 3
        mov esi, dword[rbx + 3636]
        jmp dw_i2c_LBB0_108
dw_i2c_LBB0_103:
        mov dword[rbx + 3612], 6
        add r9d, 15
        jmp dw_i2c_LBB0_106
dw_i2c_LBB0_104:
        mov dword[rbx + 3612], 5
dw_i2c_LBB0_105:
        inc r9d
dw_i2c_LBB0_106:
        mov dword[rbx + 3620], r9d
dw_i2c_LBB0_107:
        xor esi, esi
dw_i2c_LBB0_108:
        mov eax, esi
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
dw_i2c_LBB0_109:
        lea eax, [r9 + 1]
        mov dword[rbx + 3620], eax
        movzx esi, word[rbx]
        cmp esi, 3
        jb dw_i2c_LBB0_111
        cmp dword[rbx + 2048], esi
        jae dw_i2c_LBB0_118
dw_i2c_LBB0_111:
        and qword[rbx + 3696], 0
        cmp dword[rbx + 3692], 0
        jne dw_i2c_LBB0_107
        mov eax, dword[rbx + 3688]
        inc eax
        mov dword[rbx + 3688], eax
        cmp eax, 150
        jne dw_i2c_LBB0_107
        xor byte[rbx + 3628], 1
        and dword[rbx + 3688], 0
        jmp dw_i2c_LBB0_107
dw_i2c_LBB0_114:
        mov dword[rbx + 3612], 2
        jmp dw_i2c_LBB0_107
dw_i2c_LBB0_115:
        cmp eax, 8
        jb dw_i2c_LBB0_105
        mov dword[rbx + 3612], 10
        jmp dw_i2c_LBB0_105
dw_i2c_LBB0_117:
        mov dword[rbx + 3612], 4
        jmp dw_i2c_LBB0_107
dw_i2c_LBB0_118:
        xor eax, eax
        cmp dword[rbx + 3696], esi
        jne dw_i2c_LBB0_123
        xor eax, eax
dw_i2c_LBB0_120:
        cmp rsi, rax
        je dw_i2c_LBB0_124
        mov cl, byte[rbx + rax]
        cmp cl, byte[rbx + rax + 3708]
        jne dw_i2c_LBB0_123
        inc rax
        jmp dw_i2c_LBB0_120
dw_i2c_LBB0_123:
        cmp eax, esi
        jne dw_i2c_LBB0_126
dw_i2c_LBB0_124:
        mov ecx, dword[rbx + 3700]
        mov eax, dword[rbx + 3704]
        inc ecx
        mov dword[rbx + 3700], ecx
        cmp ecx, eax
        jb dw_i2c_LBB0_107
        mov ecx, 1500
        cmp eax, ecx
        cmovb ecx, eax
        add ecx, ecx
        mov dword[rbx + 3704], ecx
        and dword[rbx + 3628], 0
        and qword[rbx + 3688], 0
        and qword[rbx + 3696], 0
        mov dword[rbx + 3612], 5
        push -3
        jmp dw_i2c_LBB0_250
dw_i2c_LBB0_126:
        mov eax, esi
        xor ecx, ecx
dw_i2c_LBB0_127:
        cmp rax, rcx
        je dw_i2c_LBB0_129
        mov dl, byte[rbx + rcx]
        mov byte[rbx + rcx + 3708], dl
        inc rcx
        jmp dw_i2c_LBB0_127
dw_i2c_LBB0_129:
        mov dword[rbx + 3696], esi
        mov dword[rbx + 3692], 1
        mov rax, 429496729600
        mov qword[rbx + 3700], rax
        mov eax, dword[rbx + 2052]
        test al, 2
        jne dw_i2c_LBB0_131
dw_i2c_LBB0_130:
        add esi, -2
        jmp dw_i2c_LBB0_108
dw_i2c_LBB0_131:
        mov ecx, dword[rbx + 2212]
        lea rdi, [rbx + 2]
        test ecx, ecx
        je dw_i2c_LBB0_135
        movzx edx, byte[rdi]
        cmp ecx, edx
        jne dw_i2c_LBB0_142
        add esi, -2
        cmp esi, dword[rbx + 2220]
        jb dw_i2c_LBB0_107
        lea rdi, [rbx + 3]
        jmp dw_i2c_LBB0_136
dw_i2c_LBB0_135:
        add esi, -2
        cmp esi, dword[rbx + 2220]
        jb dw_i2c_LBB0_107
dw_i2c_LBB0_136:
        lea r15, [rbx + 2240]
        lea rax, [rbx + 2116]
        mov qword[rbp - 112], rax
        mov esi, dword[rbx + 2196]
        mov qword[rbp - 64], rdi
        call pad_bits
        mov dword[rbp - 80], eax
        xor r12d, r12d
        push 1
        pop r13
        xor r14d, r14d
dw_i2c_LBB0_137:
        cmp r12, 3
        je dw_i2c_LBB0_139
        mov esi, dword[rbx + 4*r12 + 2200]
        mov rdi, qword[rbp - 64]
        call pad_bits
        mov edx, r13d
        mov ecx, r12d
        shl edx, cl
        test eax, eax
        cmove edx, eax
        or r14d, edx
        inc r12
        jmp dw_i2c_LBB0_137
dw_i2c_LBB0_139:
        push 100
        pop rcx
        mov eax, ecx
        sub eax, dword[rbx + 2108]
        imul eax, dword[rbx + 2228]
        xor esi, esi
        xor edx, edx
        div ecx
        mov dword[rbp - 68], eax
        mov eax, dword[rbx + 2112]
        imul eax, dword[rbx + 2224]
        xor edx, edx
        div ecx
        mov ecx, dword[rbp - 80]
        cmp ecx, 5
        mov rdx, qword[rbp - 56]
        ja dw_i2c_LBB0_108
        mov dword[rbp - 84], eax
        mov dword[rbp - 44], r14d
        test ecx, ecx
        je dw_i2c_LBB0_143
        inc dword[rbx + 2420]
        mov dword[rbx + 2428], ecx
        jmp dw_i2c_LBB0_146
dw_i2c_LBB0_142:
        test al, 1
        je dw_i2c_LBB0_107
        jmp dw_i2c_LBB0_130
dw_i2c_LBB0_143:
        mov ecx, dword[rbx + 2428]
        test ecx, ecx
        je dw_i2c_LBB0_145
        mov eax, edx
        sub eax, dword[rbx + 2472]
        cmp eax, 9
        jb dw_i2c_LBB0_147
dw_i2c_LBB0_145:
        inc dword[rbx + 2420]
        and dword[rbx + 2428], 0
        xor r13d, r13d
        cmp dword[rbx + 2216], 2
        setae r13b
        mov ecx, dword[rbp - 80]
dw_i2c_LBB0_146:
        mov dword[rbx + 2424], r13d
dw_i2c_LBB0_147:
        mov dword[rbp - 88], ecx
        mov dword[rbx + 2472], edx
        xor eax, eax
dw_i2c_LBB0_148:
        cmp rax, 180
        je dw_i2c_LBB0_152
        mov ecx, edx
        sub ecx, dword[rbx + rax + 2252]
        cmp ecx, 9
        jb dw_i2c_LBB0_151
        and dword[rbx + rax + 2244], 0
dw_i2c_LBB0_151:
        add rax, 36
        jmp dw_i2c_LBB0_148
dw_i2c_LBB0_152:
        mov r9d, dword[rbx + 2216]
        xor edx, edx
        mov qword[rbp - 104], r9
dw_i2c_LBB0_153:
        cmp rdx, r9
        je dw_i2c_LBB0_179
        mov rax, rdx
        shl rax, 4
        mov rcx, qword[rbp - 112]
        lea r12, [rcx + rax]
        cmp word[rcx + rax + 6], 0
        mov qword[rbp - 80], rdx
        je dw_i2c_LBB0_156
        mov esi, dword[r12 + 4]
        mov r14, qword[rbp - 64]
        mov rdi, r14
        call pad_bits
        mov r13d, eax
        jmp dw_i2c_LBB0_157
dw_i2c_LBB0_156:
        mov r13d, edx
        mov r14, qword[rbp - 64]
dw_i2c_LBB0_157:
        mov esi, dword[r12]
        mov rdi, r14
        call pad_bits
        mov dword[rbp - 92], eax
        mov esi, dword[r12 + 8]
        mov rdi, r14
        call pad_bits
        mov dword[rbp - 72], eax
        mov esi, dword[r12 + 12]
        mov rdi, r14
        call pad_bits
        mov ecx, dword[rbx + 2420]
        xor r8d, r8d
        xor edx, edx
        xor edi, edi
        xor esi, esi
dw_i2c_LBB0_158:
        cmp r8, 180
        je dw_i2c_LBB0_166
        lea r9, [r15 + r8]
        mov r10d, dword[r15 + r8 + 4]
        test r10d, r10d
        je dw_i2c_LBB0_161
        cmp dword[r9], r13d
        cmove rdx, r9
dw_i2c_LBB0_161:
        test rdi, rdi
        mov r11, r9
        cmovne r11, rdi
        test r10d, r10d
        cmove rdi, r11
        cmp dword[r15 + r8 + 16], ecx
        je dw_i2c_LBB0_165
        test rsi, rsi
        je dw_i2c_LBB0_164
        mov r11, qword[rbp - 56]
        mov r10d, r11d
        sub r10d, dword[r15 + r8 + 12]
        sub r11d, dword[rsi + 12]
        cmp r10d, r11d
        jbe dw_i2c_LBB0_165
dw_i2c_LBB0_164:
        mov rsi, r9
dw_i2c_LBB0_165:
        add r8, 36
        jmp dw_i2c_LBB0_158
dw_i2c_LBB0_166:
        cmp dword[rbp - 92], 0
        je dw_i2c_LBB0_169
        test rdx, rdx
        mov r8, qword[rbp - 56]
        mov r9, qword[rbp - 104]
        je dw_i2c_LBB0_172
        mov edi, dword[rdx + 28]
        mov r10d, dword[rbp - 72]
        jmp dw_i2c_LBB0_174
dw_i2c_LBB0_169:
        mov r9, qword[rbp - 104]
        cmp r9d, 1
        jne dw_i2c_LBB0_178
        test rdx, rdx
        je dw_i2c_LBB0_178
        and dword[rdx + 4], 0
        jmp dw_i2c_LBB0_178
dw_i2c_LBB0_172:
        test rdi, rdi
        cmovne rsi, rdi
        test rsi, rsi
        je dw_i2c_LBB0_178
        mov dword[rsi], r13d
        mov dword[rsi + 4], 1
        mov r10d, dword[rbp - 72]
        mov dword[rsi + 28], r10d
        mov dword[rsi + 32], eax
        xor edx, edx
        cmp eax, dword[rbp - 68]
        setge dl
        mov dword[rsi + 8], edx
        mov edi, r10d
        mov rdx, rsi
dw_i2c_LBB0_174:
        mov esi, r10d
        sub esi, edi
        sub edi, r10d
        cmovl edi, esi
        cmp edi, 48
        ja dw_i2c_LBB0_176
        mov esi, dword[rdx + 32]
        mov edi, eax
        sub edi, esi
        sub esi, eax
        cmovl esi, edi
        cmp esi, 49
        jb dw_i2c_LBB0_177
dw_i2c_LBB0_176:
        and dword[rdx + 8], 0
dw_i2c_LBB0_177:
        mov dword[rdx + 12], r8d
        mov dword[rdx + 16], ecx
        mov dword[rdx + 20], r10d
        mov dword[rdx + 24], eax
dw_i2c_LBB0_178:
        mov rdx, qword[rbp - 80]
        inc rdx
        jmp dw_i2c_LBB0_153
dw_i2c_LBB0_179:
        mov eax, dword[rbp - 88]
        cmp eax, r9d
        jbe dw_i2c_LBB0_181
        sub eax, r9d
        mov dword[rbx + 2428], eax
        jmp dw_i2c_LBB0_107
dw_i2c_LBB0_181:
        and dword[rbx + 2428], 0
        mov esi, dword[rbx + 2424]
        xor edi, edi
        xor ecx, ecx
        xor eax, eax
        xor edx, edx
        xor r13d, r13d
dw_i2c_LBB0_182:
        cmp rdi, 180
        je dw_i2c_LBB0_192
        test esi, esi
        je dw_i2c_LBB0_186
        mov r8d, dword[rbx + rdi + 2256]
        cmp r8d, dword[rbx + 2420]
        je dw_i2c_LBB0_186
        and dword[r15 + rdi + 4], 0
dw_i2c_LBB0_186:
        cmp dword[r15 + rdi + 4], 0
        je dw_i2c_LBB0_191
        lea r8, [r15 + rdi]
        cmp dword[r15 + rdi + 8], 0
        je dw_i2c_LBB0_189
        mov rdx, r8
        jmp dw_i2c_LBB0_191
dw_i2c_LBB0_189:
        inc r13d
        test rax, rax
        cmove rax, r8
        cmp dword[rbx + 2432], 0
        je dw_i2c_LBB0_191
        mov r9d, dword[r8]
        cmp r9d, dword[rbx + 2436]
        cmove rcx, r8
dw_i2c_LBB0_191:
        add rdi, 36
        jmp dw_i2c_LBB0_182
dw_i2c_LBB0_192:
        test r13d, r13d
        sete sil
        test rdx, rdx
        setne dil
        test sil, dil
        cmovne rax, rdx
        push 1
        pop rsi
        cmovne r13d, esi
        test rcx, rcx
        cmovne rax, rcx
        cmp dword[rbp - 44], 0
        je dw_i2c_LBB0_198
        mov ecx, dword[rbx + 2460]
        test ecx, ecx
        jne dw_i2c_LBB0_200
        mov edi, dword[rbp - 44]
        mov dword[rbx + 2460], edi
        mov ecx, edi
        cmp edi, 1
        jne dw_i2c_LBB0_200
        mov ecx, dword[rbx + 2104]
        test cl, 2
        je dw_i2c_LBB0_237
        cmp r13d, 2
        jb dw_i2c_LBB0_237
        seta cl
        movzx ecx, cl
        lea ecx, [2*rcx + 2]
        jmp dw_i2c_LBB0_199
dw_i2c_LBB0_198:
        xor ecx, ecx
dw_i2c_LBB0_199:
        mov dword[rbx + 2460], ecx
dw_i2c_LBB0_200:
        test rax, rax
        je dw_i2c_LBB0_213
        mov edi, dword[rax + 20]
        mov r15d, dword[rax + 24]
        cmp dword[rbx + 2432], 0
        je dw_i2c_LBB0_220
        mov edx, dword[rax]
        cmp dword[rbx + 2436], edx
        jne dw_i2c_LBB0_223
        cmp r13d, dword[rbx + 2444]
        jbe dw_i2c_LBB0_205
        mov dword[rbx + 2444], r13d
dw_i2c_LBB0_205:
        cmp dword[rbp - 44], 0
        jne dw_i2c_LBB0_208
        mov eax, dword[rbx + 2480]
        mov edx, edi
        sub edx, eax
        sub eax, edi
        cmovl eax, edx
        cmp eax, 64
        ja dw_i2c_LBB0_208
        mov eax, dword[rbx + 2484]
        mov edx, r15d
        sub edx, eax
        sub eax, r15d
        cmovl eax, edx
        cmp eax, 65
        jb dw_i2c_LBB0_209
dw_i2c_LBB0_208:
        mov dword[rbx + 2448], 1
dw_i2c_LBB0_209:
        cmp r13d, 2
        jb dw_i2c_LBB0_211
        cmp dword[rbx + 2456], 0
        je dw_i2c_LBB0_241
dw_i2c_LBB0_211:
        cmp dword[rbx + 2476], 1
        ja dw_i2c_LBB0_236
        xor eax, eax
        cmp dword[rbx + 2452], 0
        setne al
        mov edx, dword[rbx + 4*rax + 2080]
        mov rax, qword[rbp - 56]
        sub eax, dword[rbx + 2440]
        cmp eax, 9
        setb cl
        shl edx, cl
        mov dword[rbp - 56], edx
        lea rsi, [rbx + 2492]
        lea rcx, [rbx + 2500]
        mov r8d, dword[rbx + 2076]
        call pad_axis
        mov r14d, eax
        lea rsi, [rbx + 2496]
        lea rcx, [rbx + 2504]
        mov r8d, dword[rbx + 2076]
        mov edi, r15d
        mov edx, dword[rbp - 56]
        call pad_axis
        mov ecx, dword[rbx + 2460]
        jmp dw_i2c_LBB0_234
dw_i2c_LBB0_213:
        cmp dword[rbx + 2432], 0
        je dw_i2c_LBB0_251
        cmp dword[rbx + 2096], 0
        je dw_i2c_LBB0_251
        cmp dword[rbx + 2448], 0
        jne dw_i2c_LBB0_251
        mov eax, dword[rbp - 44]
        or eax, dword[rbx + 2452]
        jne dw_i2c_LBB0_251
        mov rax, qword[rbp - 56]
        sub eax, dword[rbx + 2440]
        cmp eax, 30
        ja dw_i2c_LBB0_251
        mov eax, dword[rbx + 2444]
        xor edx, edx
        cmp eax, 2
        sete dl
        inc edx
        cmp eax, 3
        push 4
        pop rax
        cmovae edx, eax
        mov dword[rbx + 2464], edx
        cmp edx, 1
        jne dw_i2c_LBB0_245
        cmp dword[rbx + 2100], 0
        push 10
        pop rdx
        push 20
        pop rax
        cmove eax, edx
        jmp dw_i2c_LBB0_246
dw_i2c_LBB0_220:
        xor edx, edx
        cmp dword[rbx + 2464], 1
        jne dw_i2c_LBB0_222
        xor edx, edx
        cmp dword[rbx + 2100], 0
        setne dl
dw_i2c_LBB0_222:
        xor esi, esi
        cmp dword[rbp - 44], 0
        setne sil
        mov dword[rbx + 2456], edx
        and dword[rbx + 2464], 0
        mov dword[rbx + 2448], esi
        mov rdx, qword[rbp - 56]
        mov dword[rbx + 2440], edx
        mov dword[rbx + 2444], r13d
        xor edx, edx
        cmp r15d, dword[rbp - 68]
        setge dl
        mov dword[rbx + 2452], edx
        mov edx, dword[rax]
        jmp dw_i2c_LBB0_232
dw_i2c_LBB0_223:
        and dword[rbx + 2456], 0
        and dword[rbx + 2464], 0
        cmp dword[rbp - 44], 0
        jne dw_i2c_LBB0_229
        cmp dword[rbx + 2476], 2
        jb dw_i2c_LBB0_229
        cmp dword[rbx + 2452], 0
        jne dw_i2c_LBB0_229
        cmp dword[rax + 8], 0
        jne dw_i2c_LBB0_229
        mov esi, dword[rax + 28]
        mov r8d, edi
        sub r8d, esi
        sub esi, edi
        cmovl esi, r8d
        cmp esi, 64
        ja dw_i2c_LBB0_229
        mov eax, dword[rax + 32]
        mov esi, r15d
        sub esi, eax
        sub eax, r15d
        cmovl eax, esi
        cmp eax, 65
        jb dw_i2c_LBB0_230
dw_i2c_LBB0_229:
        mov dword[rbx + 2448], 1
dw_i2c_LBB0_230:
        cmp r13d, dword[rbx + 2444]
        jbe dw_i2c_LBB0_232
        mov dword[rbx + 2444], r13d
dw_i2c_LBB0_232:
        mov dword[rbx + 2436], edx
        mov dword[rbx + 2432], 1
        mov dword[rbx + 2492], edi
        mov dword[rbx + 2480], edi
        mov dword[rbx + 2496], r15d
        mov dword[rbx + 2484], r15d
        and qword[rbx + 2500], 0
        and dword[rbx + 2508], 0
dw_i2c_LBB0_233:
        xor r14d, r14d
        xor eax, eax
dw_i2c_LBB0_234:
        xor edx, edx
dw_i2c_LBB0_235:
        mov dword[rbx + 2488], r15d
        mov esi, dword[rbx + 2456]
        jmp dw_i2c_LBB0_252
dw_i2c_LBB0_236:
        mov dword[rbx + 2492], edi
        mov dword[rbx + 2496], r15d
        jmp dw_i2c_LBB0_233
dw_i2c_LBB0_237:
        test cl, 1
        je dw_i2c_LBB0_244
        test rdx, rdx
        je dw_i2c_LBB0_244
        mov ecx, esi
        mov esi, dword[rbp - 84]
        cmp dword[rdx + 20], esi
        jl dw_i2c_LBB0_200
        push 2
        pop rcx
        jmp dw_i2c_LBB0_199
dw_i2c_LBB0_241:
        mov edx, dword[rbx + 2488]
        sub edx, r15d
        mov eax, edx
        neg eax
        cmp dword[rbx + 2092], 0
        cmove eax, edx
        add eax, dword[rbx + 2508]
        cdq
        idiv dword[rbx + 2088]
        mov dword[rbx + 2508], edx
        cmp eax, -126
        push -127
        pop rsi
        cmovge esi, eax
        cmp esi, 127
        push 127
        pop rdx
        cmovl edx, esi
        test eax, eax
        je dw_i2c_LBB0_243
        mov dword[rbx + 2448], 1
dw_i2c_LBB0_243:
        mov dword[rbx + 2492], edi
        mov dword[rbx + 2496], r15d
        and qword[rbx + 2500], 0
        xor r14d, r14d
        xor eax, eax
        jmp dw_i2c_LBB0_235
dw_i2c_LBB0_244:
        mov ecx, esi
        jmp dw_i2c_LBB0_200
dw_i2c_LBB0_245:
        push 10
        pop rax
dw_i2c_LBB0_246:
        add eax, dword[rbp - 56]
        mov dword[rbx + 2468], eax
        cmp dword[rbx + 2456], 0
        je dw_i2c_LBB0_251
        and dword[rbx + 2456], 0
        and dword[rbx + 2432], 0
        xor esi, esi
        cmp dword[rbx + 2072], esi
        je dw_i2c_LBB0_108
        and qword[rbx + 2060], 0
        and qword[rbx + 2068], 0
        jmp dw_i2c_LBB0_249
dw_i2c_LBB0_251:
        and dword[rbx + 2456], 0
        and dword[rbx + 2432], 0
        xor esi, esi
        xor r14d, r14d
        xor eax, eax
        xor edx, edx
dw_i2c_LBB0_252:
        or esi, ecx
        mov dword[rbx + 2476], r13d
        or esi, dword[rbx + 2464]
        mov ecx, eax
        or ecx, r14d
        or ecx, edx
        jne dw_i2c_LBB0_254
        cmp esi, dword[rbx + 2072]
        je dw_i2c_LBB0_107
dw_i2c_LBB0_254:
        mov dword[rbx + 2060], r14d
        mov dword[rbx + 2064], eax
        mov dword[rbx + 2068], edx
        mov dword[rbx + 2072], esi
        jmp dw_i2c_LBB0_249
advance:
        push rbp
        mov rbp, rsp
        mov dword[rdi + 3612], 1
        mov eax, dword[rdi + 3616]
        inc eax
        mov dword[rdi + 3616], eax
        cmp eax, 54
        jne dw_i2c_LBB1_4
        mov eax, dword[rdi + 3632]
        lea ecx, [rax + 1]
        mov dword[rdi + 3632], ecx
        test eax, eax
        je dw_i2c_LBB1_3
        mov dword[rdi + 3612], 10
        jmp dw_i2c_LBB1_4
dw_i2c_LBB1_3:
        and dword[rdi + 3616], 0
        add dword[rdi + 3620], 10
dw_i2c_LBB1_4:
        and qword[rdi + 3684], 0
        and qword[rdi + 3624], 0
        and dword[rdi + 2052], 0
        and qword[rdi + 3692], 0
        mov rax, 429496729600
        mov qword[rdi + 3700], rax
        pop rbp
        ret
begin:
        push rbp
        mov rbp, rsp
        mov qword[rdi + 3656], 2
        mov eax, dword[rdi + 3612]
        lea ecx, [rax - 4]
        cmp ecx, 2
        jb dw_i2c_LBB2_6
        cmp eax, 8
        je dw_i2c_LBB2_7
        cmp eax, 2
        je dw_i2c_LBB2_9
        cmp eax, 7
        je dw_i2c_LBB2_6
        cmp eax, 1
        jne dw_i2c_LBB2_10
        mov eax, dword[rdi + 3616]
        push 3
        pop rcx
        xor edx, edx
        div ecx
        lea rax, [registers]
        movzx eax, byte[rdx + rax]
        mov dword[rdi + 3680], eax
        mov dword[rdi + 3660], 30
        jmp dw_i2c_LBB2_18
dw_i2c_LBB2_6:
        cmp eax, 5
        mov eax, 16777216
        mov ecx, 134217728
        cmove ecx, eax
        mov dword[rdi + 3656], 4
        or ecx, dword[rdi + 3648]
        mov dword[rdi + 3680], ecx
        jmp dw_i2c_LBB2_18
dw_i2c_LBB2_7:
        movzx eax, word[rdi + 3648]
        mov word[rdi + 3544], ax
        mov eax, dword[rdi + 2232]
        mov ecx, eax
        or cl, 48
        cmp eax, 15
        movzx ecx, cl
        push 63
        pop rdx
        cmovb edx, ecx
        mov byte[rdi + 3546], dl
        mov byte[rdi + 3547], 3
        jb dw_i2c_LBB2_12
        mov byte[rdi + 3548], al
        push 5
        jmp dw_i2c_LBB2_13
dw_i2c_LBB2_9:
        mov eax, dword[rdi + 3636]
        mov ecx, dword[rdi + 3640]
        mov dword[rdi + 3680], ecx
        jmp dw_i2c_LBB2_11
dw_i2c_LBB2_10:
        xor eax, eax
        cmp dword[rdi + 3628], 0
        setne al
        add eax, eax
        mov dword[rdi + 3656], eax
        mov eax, dword[rdi + 3644]
        mov dword[rdi + 3680], eax
        mov eax, dword[rdi + 2048]
dw_i2c_LBB2_11:
        mov dword[rdi + 3660], eax
        jmp dw_i2c_LBB2_18
dw_i2c_LBB2_12:
        push 4
dw_i2c_LBB2_13:
        pop rdx
        movzx ecx, word[rdi + 3536]
        mov r8d, edx
        mov word[rdi + r8 + 3544], cx
        mov ecx, dword[rdi + 2236]
        lea r9d, [rcx + 3]
        mov byte[rdi + r8 + 3546], r9b
        mov byte[rdi + r8 + 3547], 0
        mov byte[rdi + r8 + 3548], al
        mov eax, edx
        add eax, 5
        add edx, ecx
        add edx, 5
dw_i2c_LBB2_15:
        sub ecx, 1
        jb dw_i2c_LBB2_17
        mov r8d, eax
        inc eax
        mov byte[rdi + r8 + 3544], 3
        jmp dw_i2c_LBB2_15
dw_i2c_LBB2_17:
        mov dword[rdi + 3656], edx
dw_i2c_LBB2_18:
        and dword[rdi + 3672], 0
        and qword[rdi + 3664], 0
        add esi, 5
        mov dword[rdi + 3676], esi
        mov dword[rdi + 3652], 1
        pop rbp
        ret
pad_reset:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        push 16
        pop rsi
        call pad_clear
        add rbx, 180
        mov rdi, rbx
        mov esi, 272
        add rsp, 8
        pop rbx
        pop rbp
        jmp pad_clear
pad_scan:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 344
        mov r13d, r8d
        mov dword[rbp - 124], ecx
        mov ebx, edx
        mov r12, rsi
        mov r14, rdi
        add rdi, 56
        push 124
        pop rsi
        mov qword[rbp - 136], rdi
        call pad_clear
        mov rdi, r14
        call pad_reset
        lea rdi, [r14 + 452]
        mov qword[rbp - 152], rdi
        mov esi, 512
        call pad_clear
        lea rdi, [r14 + 964]
        mov qword[rbp - 144], rdi
        mov esi, 512
        call pad_clear
        lea rdi, [rbp - 256]
        push 20
        pop rsi
        call pad_clear
        xor r11d, r11d
        mov dword[rbp - 44], 0
        xor r15d, r15d
        xor esi, esi
        mov dword[rbp - 68], 0
        xor ecx, ecx
        xor r9d, r9d
        mov dword[rbp - 128], r13d
dw_i2c_LBB4_1:
        test ebx, ebx
        je dw_i2c_LBB4_96
        movzx edx, byte[r12]
        inc r12
        lea r8d, [rbx - 1]
        cmp edx, 254
        jne dw_i2c_LBB4_7
        xor eax, eax
        cmp ebx, 3
        jb dw_i2c_LBB4_105
        movzx ebx, byte[r12]
        add rbx, 2
        cmp ebx, r8d
        ja dw_i2c_LBB4_105
        add r12, rbx
        jmp dw_i2c_LBB4_6
dw_i2c_LBB4_7:
        mov dword[rbp - 48], ecx
        mov eax, edx
        and eax, 3
        cmp eax, 3
        mov ebx, eax
        push 4
        pop rcx
        cmove ebx, ecx
        cmp ebx, r8d
        ja dw_i2c_LBB4_104
        mov dword[rbp - 52], edx
        mov qword[rbp - 104], r9
        lea rcx, [r9 + rbp]
        add rcx, -256
        mov qword[rbp - 80], rcx
        lea edi, [8*rbx]
        xor ecx, ecx
        xor edx, edx
        mov r9, r12
dw_i2c_LBB4_9:
        cmp edi, ecx
        je dw_i2c_LBB4_11
        movzx r10d, byte[r9]
        shl r10d, cl
        inc r9
        or edx, r10d
        add ecx, 8
        jmp dw_i2c_LBB4_9
dw_i2c_LBB4_11:
        mov ecx, ebx
        add r12, rcx
        mov edi, dword[rbp - 52]
        mov ecx, edi
        and ecx, -4
        cmp ecx, 4
        je dw_i2c_LBB4_74
        cmp ecx, 8
        mov r9, qword[rbp - 104]
        je dw_i2c_LBB4_27
        cmp ecx, 24
        je dw_i2c_LBB4_27
        cmp ecx, 36
        je dw_i2c_LBB4_87
        cmp ecx, 40
        je dw_i2c_LBB4_27
        cmp ecx, 116
        je dw_i2c_LBB4_69
        cmp ecx, 128
        je dw_i2c_LBB4_34
        cmp ecx, 132
        je dw_i2c_LBB4_67
        cmp ecx, 148
        je dw_i2c_LBB4_85
        cmp ecx, 160
        je dw_i2c_LBB4_76
        cmp ecx, 164
        je dw_i2c_LBB4_71
        cmp ecx, 176
        je dw_i2c_LBB4_34
        cmp ecx, 180
        je dw_i2c_LBB4_78
        cmp ecx, 192
        jne dw_i2c_LBB4_88
        mov ecx, dword[rbp - 48]
        test ecx, ecx
        je dw_i2c_LBB4_104
        mov edx, dword[rbp - 68]
        cmp ecx, edx
        mov eax, 0
        cmove edx, eax
        mov dword[rbp - 68], edx
        dec ecx
        jmp dw_i2c_LBB4_77
dw_i2c_LBB4_27:
        cmp eax, 3
        je dw_i2c_LBB4_29
        mov rax, qword[rbp - 80]
        mov eax, dword[rax + 4]
        shl eax, 16
        or eax, edx
        mov edx, eax
dw_i2c_LBB4_29:
        cmp cl, 24
        je dw_i2c_LBB4_73
        movzx eax, cl
        cmp eax, 40
        jne dw_i2c_LBB4_80
        xor eax, eax
        cmp dword[rbp - 44], 0
        je dw_i2c_LBB4_105
        cmp r15d, edx
        ja dw_i2c_LBB4_105
        mov ecx, edx
        xor ecx, r15d
        cmp ecx, 65535
        ja dw_i2c_LBB4_105
        jmp dw_i2c_LBB4_81
dw_i2c_LBB4_34:
        mov dword[rbp - 84], r11d
        mov qword[rbp - 64], r14
        cmp ecx, 128
        mov r9, qword[rbp - 144]
        cmove r9, qword[rbp - 152]
        mov rax, qword[rbp - 80]
        mov r13d, dword[rax]
        mov r11d, dword[rax + 8]
        movzx r14d, word[r9 + 2*r13]
        mov edi, dword[rax + 12]
        mov r10d, edi
        imul r10d, r11d
        add r10d, r14d
        xor eax, eax
        cmp r10d, 65535
        ja dw_i2c_LBB4_105
        mov word[r9 + 2*r13], r10w
        and edx, 7
        cmp edx, 2
        jne dw_i2c_LBB4_66
        test esi, esi
        mov r9, qword[rbp - 104]
        je dw_i2c_LBB4_89
        lea edx, [r11 - 17]
        cmp edx, -16
        jb dw_i2c_LBB4_89
        mov r10, r13
        cmp edi, esi
        cmovae edi, esi
        lea edx, [r13 + 1]
        mov dword[rbp - 108], edx
        xor edx, edx
dw_i2c_LBB4_39:
        cmp rdi, rdx
        je dw_i2c_LBB4_66
        mov r9d, dword[rbp + 4*rdx - 384]
        cmp ecx, 176
        jne dw_i2c_LBB4_45
        cmp r11d, 2
        jb dw_i2c_LBB4_65
        test r14w, r14w
        jne dw_i2c_LBB4_65
        cmp r9d, 852050
        jne dw_i2c_LBB4_65
        mov r9, qword[rbp - 64]
        mov dword[r9 + 172], r10d
        jmp dw_i2c_LBB4_65
dw_i2c_LBB4_45:
        cmp dword[rbp - 68], 0
        je dw_i2c_LBB4_65
        mov r13, r10
        mov r10d, dword[rbp - 128]
        test r10d, r10d
        je dw_i2c_LBB4_52
        cmp dword[rbp - 108], r10d
        mov r10, r13
        jne dw_i2c_LBB4_65
        mov r10, qword[rbp - 64]
        mov dword[r10 + 152], r13d
        cmp r9d, 852052
        je dw_i2c_LBB4_53
        cmp r9d, 852034
        jne dw_i2c_LBB4_54
        mov r10, qword[rbp - 64]
        mov r9d, dword[r10 + 156]
        cmp r9, 5
        je dw_i2c_LBB4_105
        lea r10d, [r9 + 1]
        mov qword[rbp - 96], rdi
        mov rdi, qword[rbp - 64]
        mov dword[rdi + 156], r10d
        mov rdi, qword[rbp - 96]
        shl r9, 4
        mov r10, qword[rbp - 136]
        mov word[r10 + r9], r14w
        mov word[r10 + r9 + 2], r11w
        jmp dw_i2c_LBB4_56
dw_i2c_LBB4_52:
        cmp r9d, 852034
        mov r10, r13
        jne dw_i2c_LBB4_65
        jmp dw_i2c_LBB4_106
dw_i2c_LBB4_53:
        mov r10, r13
        mov r9, qword[rbp - 64]
        mov word[r9 + 136], r14w
        mov word[r9 + 138], r11w
        jmp dw_i2c_LBB4_65
dw_i2c_LBB4_54:
        lea r10d, [r9 - 589825]
        cmp r10d, 2
        ja dw_i2c_LBB4_57
        mov r9d, r10d
        mov r10, qword[rbp - 64]
        mov word[r10 + 4*r9 + 140], r14w
        mov word[r10 + 4*r9 + 142], r11w
dw_i2c_LBB4_56:
        mov r10, r13
dw_i2c_LBB4_65:
        inc rdx
        add r14d, r11d
        jmp dw_i2c_LBB4_39
dw_i2c_LBB4_57:
        mov r10, qword[rbp - 64]
        mov r10d, dword[r10 + 156]
        mov qword[rbp - 96], r10
        test r10d, r10d
        mov r10, r13
        je dw_i2c_LBB4_65
        mov qword[rbp - 120], r15
        mov r15, qword[rbp - 96]
        dec r15d
        shl r15, 4
        add r15, qword[rbp - 136]
        mov qword[rbp - 96], r15
        cmp r9d, 65584
        je dw_i2c_LBB4_63
        cmp r9d, 65585
        je dw_i2c_LBB4_62
        cmp r9d, 852049
        mov r9, qword[rbp - 96]
        mov r15, qword[rbp - 120]
        jne dw_i2c_LBB4_65
        mov word[r9 + 4], r14w
        mov word[r9 + 6], r11w
        jmp dw_i2c_LBB4_65
dw_i2c_LBB4_62:
        mov r9, qword[rbp - 96]
        mov word[r9 + 12], r14w
        mov word[r9 + 14], r11w
        mov r9, qword[rbp - 80]
        mov r9d, dword[r9 + 16]
        mov r10, qword[rbp - 64]
        mov dword[r10 + 168], r9d
        jmp dw_i2c_LBB4_64
dw_i2c_LBB4_63:
        mov r9, qword[rbp - 96]
        mov word[r9 + 8], r14w
        mov word[r9 + 10], r11w
        mov r9, qword[rbp - 80]
        mov r9d, dword[r9 + 16]
        mov r10, qword[rbp - 64]
        mov dword[r10 + 164], r9d
dw_i2c_LBB4_64:
        mov r10, r13
        mov r15, qword[rbp - 120]
        jmp dw_i2c_LBB4_65
dw_i2c_LBB4_66:
        mov eax, dword[rbp - 44]
        mov r14, qword[rbp - 64]
        mov r11d, dword[rbp - 84]
        mov ecx, dword[rbp - 48]
        mov r9, qword[rbp - 104]
        jmp dw_i2c_LBB4_91
dw_i2c_LBB4_67:
        lea eax, [rdx - 256]
        cmp eax, -255
        jb dw_i2c_LBB4_104
        mov rax, qword[rbp - 80]
        mov dword[rax], edx
        push 1
        pop r11
        jmp dw_i2c_LBB4_88
dw_i2c_LBB4_69:
        cmp edx, 32
        ja dw_i2c_LBB4_104
        mov rax, qword[rbp - 80]
        mov dword[rax + 8], edx
        jmp dw_i2c_LBB4_88
dw_i2c_LBB4_71:
        cmp r9, 80
        je dw_i2c_LBB4_104
        mov rcx, qword[rbp - 80]
        mov eax, dword[rcx + 16]
        mov dword[rbp + r9 - 220], eax
        mov rax, qword[rcx]
        mov rcx, qword[rcx + 8]
        mov qword[rbp + r9 - 228], rcx
        mov qword[rbp + r9 - 236], rax
        add r9, 20
        jmp dw_i2c_LBB4_88
dw_i2c_LBB4_73:
        push 1
        pop rax
        mov dword[rbp - 44], eax
        test dil, 12
        mov ecx, dword[rbp - 48]
        jne dw_i2c_LBB4_95
        jmp dw_i2c_LBB4_104
dw_i2c_LBB4_74:
        cmp edx, 65535
        mov r9, qword[rbp - 104]
        ja dw_i2c_LBB4_104
        mov rax, qword[rbp - 80]
        mov dword[rax + 4], edx
        jmp dw_i2c_LBB4_88
dw_i2c_LBB4_76:
        mov ecx, dword[rbp - 48]
        inc ecx
        xor edx, 1
        cmp dword[rbp - 384], 851973
        mov edi, dword[rbp - 68]
        mov eax, edi
        cmove eax, ecx
        test esi, esi
        cmove eax, edi
        or edx, edi
        cmove edi, eax
        mov dword[rbp - 68], edi
        mov edi, dword[rbp - 52]
dw_i2c_LBB4_77:
        mov eax, dword[rbp - 44]
        jmp dw_i2c_LBB4_92
dw_i2c_LBB4_78:
        test r9, r9
        je dw_i2c_LBB4_104
        add r9, -20
        jmp dw_i2c_LBB4_88
dw_i2c_LBB4_80:
        mov eax, dword[rbp - 44]
        mov r15d, edx
dw_i2c_LBB4_81:
        sub edx, r15d
        mov esi, esi
        xor ecx, ecx
dw_i2c_LBB4_82:
        cmp ecx, edx
        ja dw_i2c_LBB4_90
        cmp rsi, 31
        ja dw_i2c_LBB4_90
        lea edi, [r15 + rcx]
        mov dword[rbp + 4*rsi - 384], edi
        inc rsi
        inc ecx
        jmp dw_i2c_LBB4_82
dw_i2c_LBB4_85:
        cmp edx, 2048
        ja dw_i2c_LBB4_104
        mov rax, qword[rbp - 80]
        mov dword[rax + 12], edx
        jmp dw_i2c_LBB4_88
dw_i2c_LBB4_87:
        mov rax, qword[rbp - 80]
        mov dword[rax + 16], edx
dw_i2c_LBB4_88:
        mov eax, dword[rbp - 44]
        mov ecx, dword[rbp - 48]
        jmp dw_i2c_LBB4_92
dw_i2c_LBB4_89:
        mov eax, dword[rbp - 44]
        mov r14, qword[rbp - 64]
        mov r11d, dword[rbp - 84]
dw_i2c_LBB4_90:
        mov ecx, dword[rbp - 48]
dw_i2c_LBB4_91:
        mov edi, dword[rbp - 52]
dw_i2c_LBB4_92:
        test dil, 12
        je dw_i2c_LBB4_94
        mov dword[rbp - 44], eax
dw_i2c_LBB4_6:
        mov edx, r15d
dw_i2c_LBB4_95:
        sub r8d, ebx
        mov r15d, edx
        mov ebx, r8d
        jmp dw_i2c_LBB4_1
dw_i2c_LBB4_94:
        mov dword[rbp - 44], 0
        mov edx, r15d
        mov esi, 0
        test eax, eax
        mov eax, 0
        jne dw_i2c_LBB4_105
        jmp dw_i2c_LBB4_95
dw_i2c_LBB4_96:
        or ecx, dword[rbp - 44]
        setne cl
        test r9, r9
        setne dl
        xor eax, eax
        or dl, cl
        jne dw_i2c_LBB4_105
        mov ecx, dword[r14 + 156]
        test rcx, rcx
        je dw_i2c_LBB4_105
        test r11d, r11d
        je dw_i2c_LBB4_100
        cmp dword[r14 + 152], 0
        je dw_i2c_LBB4_105
dw_i2c_LBB4_100:
        shl rcx, 4
        add rcx, 16
        xor edx, edx
dw_i2c_LBB4_101:
        lea rsi, [rdx + 16]
        cmp rcx, rsi
        je dw_i2c_LBB4_107
        xor eax, eax
        cmp word[r14 + rdx + 66], 0
        je dw_i2c_LBB4_105
        cmp word[r14 + rdx + 70], 0
        mov rdx, rsi
        jne dw_i2c_LBB4_101
        jmp dw_i2c_LBB4_105
dw_i2c_LBB4_104:
        xor eax, eax
dw_i2c_LBB4_105:
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
dw_i2c_LBB4_106:
        mov eax, dword[rbp - 108]
        jmp dw_i2c_LBB4_105
dw_i2c_LBB4_107:
        mov eax, -65536
        mov ecx, dword[r14 + 164]
        add ecx, eax
        cmp ecx, eax
        ja dw_i2c_LBB4_109
        mov dword[r14 + 164], 1707
dw_i2c_LBB4_109:
        mov ecx, dword[r14 + 168]
        add ecx, eax
        cmp ecx, eax
        ja dw_i2c_LBB4_111
        mov dword[r14 + 168], 1060
dw_i2c_LBB4_111:
        mov edx, dword[r14 + 152]
        mov eax, dword[r14 + 172]
        movzx ecx, word[r14 + 2*rdx + 452]
        add ecx, 7
        shr ecx, 3
        cmp rdx, 1
        sbb ecx, -1
        mov dword[r14 + 160], ecx
        test rax, rax
        je dw_i2c_LBB4_114
        movzx eax, word[r14 + 2*rax + 964]
        lea edx, [rax + 7]
        shr edx, 3
        mov dword[r14 + 176], edx
        add eax, -65
        cmp ax, -65
        ja dw_i2c_LBB4_114
        and dword[r14 + 172], 0
dw_i2c_LBB4_114:
        xor eax, eax
        cmp ecx, dword[rbp - 124]
        setbe al
        jmp dw_i2c_LBB4_105
pad_clear:
        push rbp
        mov rbp, rsp
        mov eax, esi
        xor ecx, ecx
dw_i2c_LBB5_1:
        cmp eax, ecx
        je dw_i2c_LBB5_3
        mov byte[rdi + rcx], 0
        inc rcx
        jmp dw_i2c_LBB5_1
dw_i2c_LBB5_3:
        pop rbp
        ret
pad_bits:
        push rbp
        mov rbp, rsp
        movzx edx, si
        shr esi, 16
        xor ecx, ecx
        xor eax, eax
dw_i2c_LBB6_1:
        cmp esi, ecx
        je dw_i2c_LBB6_2
        lea r8d, [rdx + rcx]
        mov r9d, r8d
        shr r9d, 3
        movzx r9d, byte[rdi + r9]
        and r8d, 7
        xor r10d, r10d
        bt r9d, r8d
        setb r10b
        shl r10d, cl
        or eax, r10d
        inc ecx
        jmp dw_i2c_LBB6_1
dw_i2c_LBB6_2:
        pop rbp
        ret
pad_axis:
        push rbp
        mov rbp, rsp
        mov r10d, dword[rsi]
        mov eax, edi
        sub eax, r10d
        sub r10d, edi
        cmovl r10d, eax
        xor r9d, r9d
        cmp r10d, edx
        jle dw_i2c_LBB7_2
        mov r9d, edx
        neg r9d
        test eax, eax
        cmovs r9d, edx
        add eax, r9d
        add r9d, edi
        mov dword[rsi], r9d
        imul eax, r8d
        add eax, dword[rcx]
        mov esi, 200
        cdq
        idiv esi
        mov r9d, eax
        mov dword[rcx], edx
dw_i2c_LBB7_2:
        mov eax, r9d
        pop rbp
        ret
settings:
        db 0,4,28,32,20,24,124,56,60,48
        align 16
addresses:
        db 44,21,42,31,16,32,43,10,5,6,7,20,45,60,73,74,75,93
registers:
        db 1,32,2
