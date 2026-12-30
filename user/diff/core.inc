; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[srcfile], 0
        push 1
        pop rax
        mov dword[dstfile], eax
        mov dword[shownums], eax
        mov dword[focus], eax
        mov r8b, byte[rdi]
        test r8b, r8b
        je cmm_LBB0_16
        mov esi, dword[typed]
        lea rcx, [files+8272]
        lea rdx, [files+12408]
cmm_LBB0_2:
        cmp eax, 3
        je cmm_LBB0_135
        dec rdi
cmm_LBB0_4:
        mov r9b, byte[rdi + 1]
        inc rdi
        cmp r9b, 32
        je cmm_LBB0_4
        cmp eax, 1
        mov r8, rdx
        cmove r8, rcx
        add r8, 8
        xor r10d, r10d
        cmp r9b, 34
        sete r10b
        lea r11, [rdi + r10]
        lea ebx, [2*r10 + 32]
        xor esi, esi
cmm_LBB0_6:
        movsx r14d, byte[r11 + rsi]
        test r14d, r14d
        je cmm_LBB0_10
        cmp ebx, r14d
        je cmm_LBB0_10
        cmp rsi, 4095
        je cmm_LBB0_14
        mov byte[r8 + rsi], r14b
        inc rsi
        jmp cmm_LBB0_6
cmm_LBB0_10:
        xor r9b, 34
        or r9b, r14b
        sete r9b
        test esi, esi
        je cmm_LBB0_140
        test r9b, r9b
        jne cmm_LBB0_140
        mov byte[r8 + rsi], 0
        lea rdi, [rdi + 2*r10]
        movzx r8d, byte[rsi + rdi]
        test r8b, -33
        jne cmm_LBB0_140
        add rdi, rsi
        inc eax
        jmp cmm_LBB0_2
cmm_LBB0_14:
        mov dword[typed], 4095
cmm_LBB0_15:
        mov dword[failed], 3
cmm_LBB0_16:
        xor ebx, ebx
        push 6
        pop r13
        lea r14, [input_text]
        mov r12d, 288
cmm_LBB0_17:
        call printpanel
cmm_LBB0_18:
        call wait_input
        mov rdx, rax
        shr rdx, 32
        test rax, rax
        js cmm_LBB0_38
        test dl, dl
        js cmm_LBB0_18
        mov edi, dword[prompt]
        test edi, edi
        je cmm_LBB0_47
        cmp dx, 338
        je cmm_LBB0_95
        movzx ecx, dx
        cmp ecx, 1
        je cmm_LBB0_103
        movzx r15d, dx
        cmp r15d, 15
        je cmm_LBB0_99
        mov ecx, dword[typed]
        cmp r15d, 28
        jne cmm_LBB0_26
        test ecx, ecx
        jne cmm_LBB0_100
cmm_LBB0_26:
        cmp dx, 335
        je cmm_LBB0_105
        movzx edx, dx
        cmp edx, 327
        je cmm_LBB0_104
        mov edx, dword[caret]
        cmp r15d, 331
        jne cmm_LBB0_30
        test edx, edx
        jne cmm_LBB0_106
cmm_LBB0_30:
        cmp r15d, 333
        jne cmm_LBB0_32
        cmp edx, ecx
        jl cmm_LBB0_108
cmm_LBB0_32:
        movsxd rsi, ecx
        cmp r15d, 14
        jne cmm_LBB0_34
        test edx, edx
        jne cmm_LBB0_109
cmm_LBB0_34:
        cmp r15d, 339
        jne cmm_LBB0_36
        cmp edx, ecx
        jl cmm_LBB0_110
cmm_LBB0_36:
        lea edi, [rax - 32]
        cmp dil, 94
        ja cmm_LBB0_18
        cmp ecx, 4094
        jg cmm_LBB0_18
        jmp cmm_LBB0_115
cmm_LBB0_38:
        bt edx, 8
        jae cmm_LBB0_18
        movzx ecx, ax
        lea edx, [rcx - 16]
        lea esi, [rax - 2228224]
        cmp esi, 2490367
        ja cmm_LBB0_41
        cmp edx, 607
        jbe cmm_LBB0_96
cmm_LBB0_41:
        mov esi, dword[prompt]
        lea edi, [rax - 4849664]
        cmp edi, 1179647
        ja cmm_LBB0_44
        cmp edx, 95
        ja cmm_LBB0_44
        test esi, esi
        je cmm_LBB0_94
cmm_LBB0_44:
        test esi, esi
        je cmm_LBB0_66
        add eax, -20316160
        cmp eax, -1572864
        jb cmm_LBB0_18
        lea eax, [rcx - 616]
        cmp eax, -592
        jb cmm_LBB0_18
        jmp cmm_LBB0_119
cmm_LBB0_47:
        cmp dx, 65
        je cmm_LBB0_77
        movzx eax, dx
        cmp eax, 66
        je cmm_LBB0_85
        cmp eax, 327
        je cmm_LBB0_92
        cmp eax, 328
        je cmm_LBB0_88
        cmp eax, 329
        je cmm_LBB0_82
        cmp eax, 331
        je cmm_LBB0_74
        cmp eax, 333
        je cmm_LBB0_80
        cmp eax, 335
        je cmm_LBB0_73
        cmp eax, 336
        je cmm_LBB0_81
        cmp eax, 337
        je cmm_LBB0_76
        cmp eax, 1
        je cmm_LBB0_134
        cmp eax, 15
        je cmm_LBB0_127
        cmp eax, 28
        je cmm_LBB0_94
        cmp eax, 61
        je cmm_LBB0_128
        cmp eax, 62
        je cmm_LBB0_130
        cmp eax, 63
        je cmm_LBB0_124
        cmp eax, 64
        je cmm_LBB0_125
        cmp eax, 284
        je cmm_LBB0_94
        cmp eax, 338
        jne cmm_LBB0_18
        jmp cmm_LBB0_129
cmm_LBB0_66:
        mov edi, eax
        shr edi, 16
        mov ecx, dword[verthoriz]
        test ecx, ecx
        je cmm_LBB0_69
        cmp eax, 12582912
        jae cmm_LBB0_70
        add edi, 3
cmm_LBB0_69:
        cmp edi, 96
        jb cmm_LBB0_18
        jmp cmm_LBB0_71
cmm_LBB0_70:
        add edi, -96
cmm_LBB0_71:
        test ecx, ecx
        mov eax, 192
        cmove eax, r12d
        cmp edi, eax
        jae cmm_LBB0_18
        add edi, -96
        shr edi, 4
        add edi, dword[page]
        cmp edi, dword[rows]
        jge cmm_LBB0_18
        jmp cmm_LBB0_90
cmm_LBB0_73:
        mov edi, dword[rows]
        jmp cmm_LBB0_89
cmm_LBB0_74:
        mov edi, dword[linex]
        dec edi
        jmp cmm_LBB0_75
cmm_LBB0_76:
        cmp dword[verthoriz], 0
        mov edi, r13d
        push 12
        jmp cmm_LBB0_83
cmm_LBB0_77:
        mov eax, dword[diffcount]
        mov rcx, qword[diffs]
        mov edx, dword[cursor]
        test eax, eax
        cmovle eax, ebx
        xor esi, esi
cmm_LBB0_78:
        cmp rax, rsi
        je cmm_LBB0_18
        mov edi, dword[rcx + 4*rsi]
        inc rsi
        cmp edi, edx
        jle cmm_LBB0_78
        jmp cmm_LBB0_90
cmm_LBB0_80:
        mov edi, dword[linex]
        inc edi
cmm_LBB0_75:
        call scroll_column
        jmp cmm_LBB0_91
cmm_LBB0_81:
        mov edi, dword[cursor]
        inc edi
        jmp cmm_LBB0_90
cmm_LBB0_82:
        cmp dword[verthoriz], 0
        push -6
        pop rdi
        push -12
cmm_LBB0_83:
        pop rax
        cmove edi, eax
        add edi, dword[cursor]
        jmp cmm_LBB0_90
cmm_LBB0_85:
        mov eax, dword[diffcount]
        mov rcx, qword[diffs]
        mov edx, dword[cursor]
cmm_LBB0_86:
        test eax, eax
        jle cmm_LBB0_18
        mov edi, dword[rcx + 4*rax - 4]
        dec rax
        cmp edi, edx
        jge cmm_LBB0_86
        jmp cmm_LBB0_90
cmm_LBB0_88:
        mov edi, dword[cursor]
cmm_LBB0_89:
        dec edi
cmm_LBB0_90:
        call select_row
cmm_LBB0_91:
        test eax, eax
        je cmm_LBB0_18
        jmp cmm_LBB0_17
cmm_LBB0_92:
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_18
        lea ecx, [rax - 1]
        test eax, eax
        cmovg ecx, ebx
        mov dword[cursor], ecx
        jmp cmm_LBB0_17
cmm_LBB0_94:
        call EventGo
        jmp cmm_LBB0_17
cmm_LBB0_95:
        call EventInsert
        jmp cmm_LBB0_123
cmm_LBB0_96:
        cmp eax, 3538944
        push 2
        pop rdi
        sbb edi, 0
        cmp dword[shownums], 0
        mov eax, 594
        mov edx, 538
        cmove eax, edx
        lea edx, [rax - 4]
        cmp ecx, edx
        jb cmm_LBB0_120
        add eax, 28
        cmp ecx, eax
        jae cmm_LBB0_120
cmm_LBB0_98:
        call EventInsert
        jmp cmm_LBB0_17
cmm_LBB0_99:
        cmp dword[typed], 0
        je cmm_LBB0_122
cmm_LBB0_100:
        call load_side
        cmp r15d, 15
        jne cmm_LBB0_103
        cmp dword[typed], 0
        je cmm_LBB0_121
        cmp dword[failed], 0
        je cmm_LBB0_121
cmm_LBB0_103:
        and dword[prompt], 0
        jmp cmm_LBB0_123
cmm_LBB0_104:
        and dword[caret], 0
        jmp cmm_LBB0_123
cmm_LBB0_105:
        mov dword[caret], ecx
        jmp cmm_LBB0_123
cmm_LBB0_106:
        dec edx
        jmp cmm_LBB0_107
cmm_LBB0_108:
        inc edx
cmm_LBB0_107:
        mov dword[caret], edx
        jmp cmm_LBB0_123
cmm_LBB0_109:
        dec edx
        mov dword[caret], edx
cmm_LBB0_110:
        movsxd rax, edx
cmm_LBB0_111:
        cmp rax, rsi
        jge cmm_LBB0_113
        mov dl, byte[rax + r14 + 1]
        mov byte[rax + r14], dl
        inc rax
        jmp cmm_LBB0_111
cmm_LBB0_113:
        dec ecx
        jmp cmm_LBB0_114
cmm_LBB0_115:
        movsxd rdi, edx
cmm_LBB0_116:
        cmp rsi, rdi
        jle cmm_LBB0_118
        mov r8b, byte[rsi + r14 - 1]
        mov byte[rsi + r14], r8b
        dec rsi
        jmp cmm_LBB0_116
cmm_LBB0_118:
        inc edx
        mov dword[caret], edx
        mov byte[rdi + r14], al
        inc ecx
cmm_LBB0_114:
        mov dword[typed], ecx
        jmp cmm_LBB0_123
cmm_LBB0_119:
        mov eax, dword[caret]
        lea edx, [rax - 72]
        cmp eax, 73
        cmovl edx, ebx
        add ecx, -20
        shr ecx, 3
        add ecx, edx
        mov eax, dword[typed]
        cmp ecx, eax
        cmovge ecx, eax
        mov dword[caret], ecx
        jmp cmm_LBB0_17
cmm_LBB0_120:
        mov dword[focus], edi
        mov dword[prompt], edi
        jmp cmm_LBB0_133
cmm_LBB0_121:
        mov edi, dword[prompt]
cmm_LBB0_122:
        push 3
        pop rax
        sub eax, edi
        mov dword[focus], eax
        mov dword[prompt], eax
        and dword[caret], 0
        and dword[typed], 0
        mov byte[input_text], 0
cmm_LBB0_123:
        movsxd rax, dword[typed]
        mov byte[rax + r14], 0
        jmp cmm_LBB0_17
cmm_LBB0_124:
        xor eax, eax
        cmp dword[verthoriz], 0
        sete al
        mov dword[verthoriz], eax
        jmp cmm_LBB0_126
cmm_LBB0_125:
        xor eax, eax
        cmp dword[shownums], 0
        sete al
        mov dword[shownums], eax
cmm_LBB0_126:
        mov edi, dword[linex]
        call scroll_column
        jmp cmm_LBB0_17
cmm_LBB0_127:
        push 3
        pop rax
        sub eax, dword[focus]
        jmp cmm_LBB0_132
cmm_LBB0_128:
        push 1
        jmp cmm_LBB0_131
cmm_LBB0_129:
        mov edi, dword[focus]
        jmp cmm_LBB0_98
cmm_LBB0_130:
        push 2
cmm_LBB0_131:
        pop rax
cmm_LBB0_132:
        mov dword[focus], eax
        mov dword[prompt], eax
cmm_LBB0_133:
        and dword[caret], 0
        and dword[typed], 0
        mov byte[input_text], 0
        jmp cmm_LBB0_17
cmm_LBB0_134:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_135:
        mov dword[typed], esi
cmm_LBB0_136:
        inc rdi
        cmp r8b, 32
        jne cmm_LBB0_138
        mov r8b, byte[rdi]
        jmp cmm_LBB0_136
cmm_LBB0_138:
        movzx eax, r8b
        test eax, eax
        jne cmm_LBB0_15
        lea rdi, [files+8280]
        lea rsi, [files+12416]
        call load_pair
        jmp cmm_LBB0_16
cmm_LBB0_140:
        mov dword[typed], esi
        jmp cmm_LBB0_15
EventInsert:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call choose_file
        test rax, rax
        je cmm_LBB1_3
        js cmm_LBB1_2
        xor ecx, ecx
        lea rdx, [input_text]
cmm_LBB1_5:
        mov dword[typed], ecx
        cmp rcx, 4094
        ja cmm_LBB1_8
        mov sil, byte[rax + rcx]
        test sil, sil
        je cmm_LBB1_8
        mov byte[rcx + rdx], sil
        inc rcx
        jmp cmm_LBB1_5
cmm_LBB1_8:
        and dword[prompt], 0
        mov byte[rcx + rdx], 0
        mov dword[focus], ebx
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp load_side
cmm_LBB1_2:
        mov dword[failed], 4
        and dword[prompt], 0
cmm_LBB1_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
select_row:
        push rbp
        mov rbp, rsp
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB2_1
        xor ecx, ecx
        test edi, edi
        cmovg ecx, edi
        lea edx, [rax - 1]
        cmp ecx, eax
        cmovl edx, ecx
        mov dword[cursor], edx
        push 1
        pop rax
        jmp cmm_LBB2_3
cmm_LBB2_1:
        xor eax, eax
cmm_LBB2_3:
        pop rbp
        ret
load_pair:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r12, rsi
        mov r13d, dword[srcfile]
        mov rbx, r13
        xor rbx, 2
        mov eax, dword[dstfile]
        mov r14, rax
        xor r14, 2
        test rsi, rsi
        cmovne eax, r14d
        mov qword[rbp - 72], rax
        mov r15, rdi
        test rdi, rdi
        cmovne r13d, ebx
        je cmm_LBB3_6
        imul rax, rbx, 4136
        lea rdi, [files]
        add rdi, rax
        mov rsi, r15
        call stage
        test eax, eax
        je cmm_LBB3_2
cmm_LBB3_6:
        test r12, r12
        je cmm_LBB3_11
        imul rax, r14, 4136
        lea rdi, [files]
        add rdi, rax
        mov rsi, r12
        call stage
        test eax, eax
        je cmm_LBB3_8
cmm_LBB3_11:
        mov qword[rbp - 112], r12
        mov qword[rbp - 64], r13
        mov eax, r13d
        imul rax, rax, 4136
        lea rdx, [files]
        mov qword[rbp - 120], rax
        mov eax, dword[rax + rdx + 4104]
        mov ecx, dword[rbp - 72]
        imul rcx, rcx, 4136
        mov qword[rbp - 88], rcx
        mov ecx, dword[rcx + rdx + 4104]
        lea edx, [rcx + rax]
        cmp edx, 1
        adc ecx, eax
        movsxd r12, ecx
        imul rdi, r12, 13
        call allocate
        test rax, rax
        je cmm_LBB3_12
        mov r13, rax
        mov rdi, qword[srcfilenums]
        call release
        mov qword[srcfilenums], r13
        lea rax, [4*r12]
        add rax, r13
        mov qword[dstfilenums], rax
        lea rax, [rax + 4*r12]
        mov qword[diffs], rax
        lea rax, [rax + 4*r12]
        mov qword[changed_rows], rax
        test r15, r15
        lea r12, [files]
        je cmm_LBB3_15
        mov eax, dword[srcfile]
        imul rdi, rax, 4136
        add rdi, r12
        call discard
cmm_LBB3_15:
        mov r8d, 4104
        add r8, r12
        cmp qword[rbp - 112], 0
        mov r14, qword[rbp - 120]
        mov r13, qword[rbp - 64]
        je cmm_LBB3_17
        mov eax, dword[dstfile]
        imul rdi, rax, 4136
        add rdi, r12
        mov rbx, r8
        call discard
        mov r8, rbx
cmm_LBB3_17:
        and dword[failed], 0
        lea r11, [r8 + r14]
        and dword[linex], 0
        mov rcx, qword[rbp - 88]
        add r8, rcx
        and dword[page], 0
        mov dword[srcfile], r13d
        and dword[cursor], 0
        mov rax, qword[rbp - 72]
        mov dword[dstfile], eax
        and dword[diffcount], 0
        add r14, r12
        and dword[rows], 0
        add r12, rcx
        mov rax, qword[changed_rows]
        mov qword[rbp - 80], rax
        mov rax, qword[diffs]
        mov qword[rbp - 104], rax
        mov rax, qword[srcfilenums]
        mov qword[rbp - 160], rax
        mov rax, qword[dstfilenums]
        mov qword[rbp - 152], rax
        mov eax, 4120
        lea rcx, [r14 + rax]
        mov qword[rbp - 168], rcx
        add rax, r12
        mov qword[rbp - 200], rax
        mov eax, 4112
        lea rcx, [r14 + rax]
        mov qword[rbp - 184], rcx
        add rax, r12
        mov qword[rbp - 192], rax
        mov dword[rbp - 64], 0
        xor ebx, ebx
        xor r10d, r10d
        xor r13d, r13d
        xor edx, edx
        mov qword[rbp - 120], r14
        mov qword[rbp - 176], r12
        mov qword[rbp - 144], r8
        mov qword[rbp - 128], r11
cmm_LBB3_18:
        mov r15d, edx
        mov edi, dword[r11]
        mov eax, dword[r8]
        mov qword[rbp - 88], rbx
        movsxd rbx, ebx
        cmp edx, edi
        jge cmm_LBB3_19
        cmp r13d, eax
        jge cmm_LBB3_20
        mov dword[rbp - 92], edi
        mov dword[rbp - 44], r10d
        mov rdi, r14
        mov esi, r15d
        mov rdx, r12
        mov ecx, r13d
        call equal
        test eax, eax
        je cmm_LBB3_23
        mov r10d, dword[rbp - 44]
        movsxd rax, r10d
        mov rcx, qword[rbp - 80]
        mov byte[rcx + rax], 0
        mov cl, 1
        mov edx, r15d
        mov r8, qword[rbp - 144]
        mov r11, qword[rbp - 128]
        mov edi, dword[rbp - 92]
        mov rbx, qword[rbp - 88]
        jmp cmm_LBB3_37
cmm_LBB3_19:
        cmp r13d, eax
        jge cmm_LBB3_38
cmm_LBB3_20:
        movsxd rax, r10d
        cmp r15d, edi
        setge cl
        mov rdx, qword[rbp - 80]
        mov byte[rdx + rax], 0
        lea esi, [rbx + 1]
        mov dword[diffcount], esi
        mov rdx, qword[rbp - 104]
        mov dword[rdx + 4*rbx], eax
        mov dword[rbp - 64], esi
        mov ebx, esi
        mov edx, r15d
cmm_LBB3_37:
        xor esi, esi
        cmp r15d, edi
        setl sil
        push -1
        pop r9
        mov edi, r9d
        cmovl edi, edx
        add esi, edx
        mov rdx, qword[rbp - 160]
        mov dword[rdx + 4*rax], edi
        movzx ecx, cl
        lea edx, [rcx + r13]
        test cl, cl
        cmove r13d, r9d
        mov rcx, qword[rbp - 152]
        mov dword[rcx + 4*rax], r13d
        inc r10d
        mov dword[rows], r10d
        mov r13d, edx
        mov edx, esi
        jmp cmm_LBB3_18
cmm_LBB3_23:
        mov rdi, r14
        mov esi, r15d
        mov rdx, r12
        mov ecx, r13d
        lea r8, [rbp - 136]
        call findline
        mov dword[rbp - 72], eax
        mov rdi, r12
        mov esi, r13d
        mov rdx, r14
        mov ecx, r15d
        lea r8, [rbp - 132]
        call findline
        mov ecx, dword[rbp - 136]
        mov edx, dword[rbp - 132]
        mov esi, ecx
        or esi, edx
        sete byte[rbp - 45]
        mov dword[rbp - 52], r15d
        jne cmm_LBB3_24
        mov rax, qword[rbp - 88]
        lea r9d, [rax + 1]
        mov dword[diffcount], r9d
        cdqe
        mov rcx, qword[rbp - 104]
        mov edx, dword[rbp - 44]
        mov dword[rcx + 4*rax], edx
        movsxd rax, edx
        mov rcx, qword[rbp - 80]
        mov byte[rcx + rax], 1
        mov rcx, qword[rbp - 168]
        mov rdx, qword[rcx]
        movsxd rcx, r15d
        mov edx, dword[rdx + 4*rcx]
        movsxd rsi, r13d
        test edx, edx
        mov edi, 0
        cmovle edx, edi
        xor edi, edi
        mov r11, qword[rbp - 128]
        mov dword[rbp - 64], r9d
cmm_LBB3_28:
        cmp edx, edi
        je cmm_LBB3_29
        mov r8, qword[rbp - 200]
        mov r8, qword[r8]
        cmp edi, dword[r8 + 4*rsi]
        jge cmm_LBB3_29
        mov r8, qword[rbp - 184]
        mov r8, qword[r8]
        movsxd r8, dword[r8 + 4*rcx]
        add r8, qword[r14]
        mov r8b, byte[rdi + r8]
        mov r9, qword[rbp - 192]
        mov r9, qword[r9]
        movsxd r9, dword[r9 + 4*rsi]
        add r9, qword[r12]
        lea r10, [rdi + 1]
        cmp r8b, byte[rdi + r9]
        mov rdi, r10
        mov r9d, dword[rbp - 64]
        jne cmm_LBB3_28
        mov rcx, qword[rbp - 80]
        mov byte[rcx + rax], 2
cmm_LBB3_29:
        mov ebx, r9d
        mov r15d, dword[rbp - 52]
        mov edx, r15d
        mov r10d, dword[rbp - 44]
        jmp cmm_LBB3_34
cmm_LBB3_24:
        mov edi, eax
        cmp ecx, edx
        setg cl
        sete dl
        mov eax, dword[rbp - 72]
        cmp eax, edi
        setle sil
        and sil, dl
        or sil, cl
        test sil, 1
        cmovne edi, eax
        movzx ecx, sil
        mov esi, ecx
        and esi, 1
        not cl
        movzx eax, cl
        and eax, 1
        mov qword[rbp - 72], rax
        mov eax, dword[rbp - 44]
        movsxd r8, eax
        mov r9d, eax
        mov rax, qword[rbp - 152]
        lea rax, [rax + 4*r8]
        mov qword[rbp - 112], rax
        mov rax, qword[rbp - 160]
        lea r11, [rax + 4*r8]
        add r8, qword[rbp - 80]
        mov rax, qword[rbp - 104]
        lea rcx, [rax + 4*rbx]
        mov r12d, ebx
        xor r14d, r14d
        mov edx, r15d
        mov r10d, dword[rbp - 64]
cmm_LBB3_25:
        cmp edi, r14d
        je cmm_LBB3_33
        inc rbx
        mov r15, rdi
        lea edi, [r12 + r14]
        inc edi
        mov dword[diffcount], edi
        lea edi, [r9 + r14]
        mov dword[rcx + 4*r14], edi
        mov byte[r8 + r14], 0
        lea edi, [rdx + rsi]
        mov rax, qword[rbp - 72]
        add eax, r13d
        test esi, esi
        push -1
        pop r10
        cmove edx, r10d
        cmovne r13d, r10d
        mov dword[r11 + 4*r14], edx
        mov rdx, qword[rbp - 112]
        mov dword[rdx + 4*r14], r13d
        lea edx, [r9 + r14]
        inc edx
        mov dword[rows], edx
        inc r14
        mov r10d, ebx
        mov r13d, eax
        mov edx, edi
        mov rdi, r15
        jmp cmm_LBB3_25
cmm_LBB3_33:
        mov dword[rbp - 64], r10d
        mov r10d, dword[rbp - 44]
        add r10d, r14d
        mov rbx, qword[rbp - 88]
        add ebx, r14d
        mov r14, qword[rbp - 120]
        mov r12, qword[rbp - 176]
        mov r11, qword[rbp - 128]
        mov r15d, dword[rbp - 52]
cmm_LBB3_34:
        cmp byte[rbp - 45], 0
        mov r8, qword[rbp - 144]
        mov edi, dword[rbp - 92]
        je cmm_LBB3_18
        movsxd rax, r10d
        mov cl, 1
        jmp cmm_LBB3_37
cmm_LBB3_38:
        cmp dword[rbp - 64], 0
        je cmm_LBB3_41
        mov rax, qword[rbp - 104]
        mov eax, dword[rax]
        cmp dword[verthoriz], 0
        push 12
        pop rcx
        push 6
        pop rdx
        cmove edx, ecx
        cmp eax, edx
        jl cmm_LBB3_41
        mov dword[cursor], eax
        mov dword[page], eax
        jmp cmm_LBB3_41
cmm_LBB3_2:
        mov dword[failed], 1
        jmp cmm_LBB3_3
cmm_LBB3_12:
        push 5
        pop rax
        mov r12, qword[rbp - 112]
        jmp cmm_LBB3_9
cmm_LBB3_8:
        push 2
        pop rax
cmm_LBB3_9:
        mov dword[failed], eax
        test r15, r15
        je cmm_LBB3_4
        mov ebx, ebx
cmm_LBB3_3:
        imul rax, rbx, 4136
        lea rdi, [files]
        add rdi, rax
        call discard
cmm_LBB3_4:
        test r12, r12
        je cmm_LBB3_41
        mov eax, r14d
        imul rax, rax, 4136
        lea rdi, [files]
        add rdi, rax
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp discard
cmm_LBB3_41:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
stage:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1096
        mov rbx, rsi
        mov r14, rdi
        xor r12d, r12d
        push 8
        pop rdi
        lea rdx, [rbp - 112]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB4_43
        mov rdi, qword[rbp - 112]
        cmp rdi, 67108864
        ja cmm_LBB4_43
        inc rdi
        call allocate
        mov qword[r14], rax
        test rax, rax
        je cmm_LBB4_43
        mov rdx, qword[rbp - 112]
        mov rdi, rbx
        mov rsi, rax
        call load_bounded
        cmp rax, qword[rbp - 112]
        jne cmm_LBB4_43
        mov r15, rax
        test r15d, r15d
        je cmm_LBB4_41
        movsxd r12, r15d
        xor r8d, r8d
        xor r13d, r13d
        xor eax, eax
cmm_LBB4_6:
        cmp eax, r15d
        jge cmm_LBB4_18
        cmp r13d, 1048576
        je cmm_LBB4_40
        inc r13d
        movsxd rdx, eax
        xor ecx, ecx
cmm_LBB4_9:
        cmp r12, rdx
        je cmm_LBB4_10
        mov rsi, qword[r14]
        movzx edi, byte[rsi + rdx]
        cmp edi, 10
        je cmm_LBB4_14
        cmp edi, 13
        je cmm_LBB4_14
        inc rdx
        dec ecx
        jmp cmm_LBB4_9
cmm_LBB4_14:
        sub eax, ecx
        lea ecx, [rax + 1]
        cmp dil, 13
        jne cmm_LBB4_17
        cmp ecx, r15d
        jge cmm_LBB4_17
        movsxd rdx, ecx
        add eax, 2
        cmp byte[rsi + rdx], 10
        cmovne eax, ecx
        mov ecx, eax
        jmp cmm_LBB4_17
cmm_LBB4_10:
        mov ecx, r15d
cmm_LBB4_17:
        add r8, 8
        mov eax, ecx
        jmp cmm_LBB4_6
cmm_LBB4_18:
        lea edi, [r13 + 2*r13]
        shl rdi, 2
        mov qword[rbp - 48], r8
        call allocate
        mov r9, qword[rbp - 48]
        mov qword[r14 + 4112], rax
        test rax, rax
        je cmm_LBB4_40
        mov ecx, r13d
        lea r10, [rax + 4*rcx]
        mov qword[r14 + 4120], r10
        lea rcx, [r10 + 4*rcx]
        mov qword[r14 + 4128], rcx
        xor ecx, ecx
        mov r13, rax
cmm_LBB4_20:
        cmp ecx, r15d
        jge cmm_LBB4_21
        movsxd rsi, dword[r14 + 4104]
        lea edx, [rsi + 1]
        mov dword[r14 + 4104], edx
        mov dword[r13 + 4*rsi], ecx
        movsxd rdx, ecx
cmm_LBB4_25:
        cmp r12, rdx
        je cmm_LBB4_26
        mov rdi, qword[r14]
        movzx edi, byte[rdi + rdx]
        cmp edi, 10
        je cmm_LBB4_30
        cmp edi, 13
        je cmm_LBB4_30
        inc rdx
        jmp cmm_LBB4_25
cmm_LBB4_30:
        cmp rdx, r12
        setl dil
        jmp cmm_LBB4_31
cmm_LBB4_26:
        xor edi, edi
        mov edx, r15d
cmm_LBB4_31:
        mov r8d, edx
        sub r8d, ecx
        mov dword[r10 + 4*rsi], r8d
        cmp r8d, dword[r14 + 4108]
        jle cmm_LBB4_33
        mov dword[r14 + 4108], r8d
cmm_LBB4_33:
        mov ecx, edx
        test dil, dil
        je cmm_LBB4_20
        mov rsi, qword[r14]
        movsxd rdi, edx
        lea rcx, [rdi + 1]
        cmp byte[rsi + rdi], 13
        jne cmm_LBB4_20
        cmp ecx, r15d
        jge cmm_LBB4_20
        add edx, 2
        cmp byte[rsi + rcx], 10
        cmovne edx, ecx
        mov ecx, edx
        jmp cmm_LBB4_20
cmm_LBB4_40:
        xor r12d, r12d
        jmp cmm_LBB4_43
cmm_LBB4_21:
        xor eax, eax
cmm_LBB4_22:
        cmp rax, 256
        je cmm_LBB4_37
        or dword[rbp + 4*rax - 1136], -1
        inc rax
        jmp cmm_LBB4_22
cmm_LBB4_37:
        movsxd r12, dword[r14 + 4104]
        add r13, r9
        lea r15d, [r12 - 1]
cmm_LBB4_38:
        sub r12, 1
        jb cmm_LBB4_41
        mov rdi, r14
        mov esi, r15d
        call first
        mov eax, eax
        mov ecx, dword[rbp + 4*rax - 1136]
        mov dword[r13 + 4*r12], ecx
        mov dword[rbp + 4*rax - 1136], r15d
        dec r15d
        jmp cmm_LBB4_38
cmm_LBB4_41:
        xor eax, eax
        push 1
        pop r12
cmm_LBB4_42:
        mov cl, byte[rbx + rax]
        mov byte[r14 + rax + 8], cl
        inc rax
        test cl, cl
        jne cmm_LBB4_42
cmm_LBB4_43:
        mov eax, r12d
        add rsp, 1096
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
allocate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, rdi
        xor ebx, ebx
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
release:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB6_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp cmm_call
cmm_LBB6_1:
        pop rbp
        ret
discard:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi]
        call release
        mov rdi, qword[rbx + 4112]
        call release
        and qword[rbx], 0
        and qword[rbx + 4112], 0
        and qword[rbx + 4120], 0
        and qword[rbx + 4128], 0
        and qword[rbx + 4104], 0
        mov byte[rbx + 8], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
first:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi + 4120]
        movsxd rax, esi
        cmp dword[rcx + 4*rax], 0
        je cmm_LBB8_1
        mov rcx, qword[rdi]
        mov rdx, qword[rdi + 4112]
        movsxd rax, dword[rdx + 4*rax]
        movzx eax, byte[rcx + rax]
        jmp cmm_LBB8_3
cmm_LBB8_1:
        xor eax, eax
cmm_LBB8_3:
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rax, qword[rdi + 4120]
        movsxd r8, esi
        mov esi, dword[rax + 4*r8]
        mov r9, qword[rdx + 4120]
        movsxd rcx, ecx
        xor eax, eax
        cmp esi, dword[r9 + 4*rcx]
        jne cmm_LBB9_5
        xor r10d, r10d
        test esi, esi
        mov eax, 0
        cmovg eax, esi
cmm_LBB9_2:
        mov r9d, r10d
        cmp eax, r10d
        je cmm_LBB9_4
        mov r10, qword[rdi]
        mov r11, qword[rdi + 4112]
        mov r11d, dword[r11 + 4*r8]
        add r11d, r9d
        movsxd r11, r11d
        mov r11b, byte[r10 + r11]
        mov rbx, qword[rdx]
        mov r10, qword[rdx + 4112]
        mov r10d, dword[r10 + 4*rcx]
        add r10d, r9d
        movsxd r14, r10d
        lea r10d, [r9 + 1]
        cmp r11b, byte[rbx + r14]
        je cmm_LBB9_2
cmm_LBB9_4:
        xor eax, eax
        cmp r9d, esi
        setge al
cmm_LBB9_5:
        pop rbx
        pop r14
        pop rbp
        ret
findline:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, r8
        mov r14d, esi
        mov r13, rdi
        mov qword[rbp - 56], rdx
        mov rdi, rdx
        mov qword[rbp - 80], rcx
        mov esi, ecx
        call first
        mov dword[rbp - 64], eax
        lea r15d, [r14 + 1]
        mov qword[rbp - 72], rbx
        and dword[rbx], 0
        mov rax, r14
        mov qword[rbp - 96], r14
        neg r14d
        mov qword[rbp - 88], r14
        push 101
        pop rax
        mov dword[rbp - 44], eax
        mov dword[rbp - 48], 0
cmm_LBB10_1:
        movsxd r14, r15d
cmm_LBB10_2:
        cmp r14d, -1
        je cmm_LBB10_3
        mov rax, qword[rbp - 88]
        lea ebx, [rax + r14]
        cmp ebx, 100
        jg cmm_LBB10_3
        mov r12d, dword[r13 + 4104]
        cmp r14d, r12d
        jge cmm_LBB10_3
        mov rdi, r13
        mov esi, r14d
        call first
        cmp eax, dword[rbp - 64]
        je cmm_LBB10_7
        inc r14
        inc r15d
        jmp cmm_LBB10_2
cmm_LBB10_7:
        mov rax, qword[rbp - 88]
        add eax, r14d
        dec eax
        mov dword[rbp - 60], eax
        xor edx, edx
        mov qword[rbp - 104], r13
cmm_LBB10_8:
        cmp edx, 10
        je cmm_LBB10_13
        mov rax, qword[rbp - 80]
        lea ecx, [rax + rdx]
        mov rax, qword[rbp - 56]
        cmp ecx, dword[rax + 4104]
        jge cmm_LBB10_13
        cmp r15d, r12d
        jge cmm_LBB10_13
        mov rdi, r13
        mov esi, r15d
        mov r13, rdx
        mov rdx, qword[rbp - 56]
        call equal
        mov rdx, r13
        mov r13, qword[rbp - 104]
        test eax, eax
        je cmm_LBB10_13
        inc edx
        inc r15d
        jmp cmm_LBB10_8
cmm_LBB10_13:
        cmp edx, dword[rbp - 48]
        jle cmm_LBB10_20
        cmp edx, 1
        ja cmm_LBB10_19
        cmp dword[rbp - 60], 0
        je cmm_LBB10_19
        cmp r12d, r15d
        je cmm_LBB10_18
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 56]
        sub eax, dword[rcx + 4104]
        add eax, edx
        jne cmm_LBB10_20
cmm_LBB10_18:
        mov rax, qword[rbp - 72]
        mov dword[rax], edx
        mov eax, edx
        mov dword[rbp - 48], edx
        mov dword[rbp - 44], ebx
        jmp cmm_LBB10_20
cmm_LBB10_19:
        mov rax, qword[rbp - 72]
        mov dword[rax], edx
        mov eax, edx
        mov dword[rbp - 48], edx
        mov dword[rbp - 44], ebx
        cmp edx, 10
        je cmm_LBB10_21
cmm_LBB10_20:
        mov rax, qword[r13 + 4128]
        mov r15d, dword[rax + 4*r14]
        jmp cmm_LBB10_1
cmm_LBB10_3:
        mov eax, dword[rbp - 44]
cmm_LBB10_22:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB10_21:
        sub r14d, dword[rbp - 96]
        mov eax, r14d
        jmp cmm_LBB10_22
printpanel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov ecx, dword[cursor]
        mov esi, dword[page]
        cmp ecx, esi
        mov edi, esi
        cmovl edi, ecx
        lea edx, [rcx - 6]
        lea eax, [rcx - 12]
        cmp dword[verthoriz], 0
        push 12
        pop r8
        push 6
        pop r9
        cmove r9d, r8d
        cmovne eax, edx
        mov qword[rbp - 48], r9
        lea edx, [rdi + r9]
        inc eax
        cmp ecx, edx
        cmovl eax, edi
        cmp ecx, esi
        jl cmm_LBB11_2
        cmp ecx, edx
        jl cmm_LBB11_3
cmm_LBB11_2:
        mov dword[page], eax
cmm_LBB11_3:
        mov edx, dword[rows]
        mov ecx, edx
        sub ecx, dword[rbp - 48]
        cmp eax, ecx
        jle cmm_LBB11_5
        xor eax, eax
        cmp edx, dword[rbp - 48]
        cmovg eax, ecx
        mov dword[page], eax
cmm_LBB11_5:
        call clear_canvas
        lea rcx, [cmm_L_str]
        push 20
        pop rdi
        push 14
        pop rsi
        mov r12d, 11397364
        mov edx, 11397364
        call draw_text
        push 16
        pop rdi
        push 74
        pop rsi
        push 96
        pop rdx
        push 18
        pop r8
        mov ecx, 2505548
        call fill_box
        lea rcx, [cmm_L_str_1]
        push 24
        pop rdi
        push 75
        pop rsi
        mov edx, 11397364
        call draw_text
        mov eax, dword[srcfile]
        imul rax, rax, 4136
        lea rcx, [files]
        cmp byte[rax + rcx + 8], 0
        je cmm_LBB11_8
        mov eax, dword[dstfile]
        imul rax, rax, 4136
        cmp byte[rax + rcx + 8], 0
        je cmm_LBB11_8
        mov esi, dword[diffcount]
        lea rbx, [rbp - 176]
        mov rdi, rbx
        call decimal_text
        lea rcx, [cmm_L_str_2]
        push 75
        pop r14
        mov edi, 136
        mov esi, r14d
        mov edx, 11320525
        call draw_text
        mov edi, 238
        mov esi, r14d
        mov edx, 11397364
        mov rcx, rbx
        call draw_text
cmm_LBB11_8:
        cmp dword[verthoriz], 0
        lea rax, [cmm_L_str_4]
        lea rcx, [cmm_L_str_3]
        cmove rcx, rax
        push 125
        pop rdi
        push 14
        pop r15
        mov ebx, 11320525
        mov esi, r15d
        mov edx, 11320525
        call draw_text
        cmp dword[shownums], 0
        lea rax, [cmm_L_str_6]
        lea rcx, [cmm_L_str_5]
        cmove rcx, rax
        mov edi, 282
        mov esi, r15d
        mov edx, 11320525
        call draw_text
        mov esi, dword[linex]
        inc esi
        lea r14, [rbp - 92]
        mov rdi, r14
        call decimal_text
        lea rcx, [cmm_L_str_7]
        mov edi, 478
        mov esi, r15d
        mov edx, 11320525
        call draw_text
        mov edi, 542
        mov esi, r15d
        mov edx, 11397364
        mov rcx, r14
        call draw_text
        push 16
        pop r14
        push 34
        pop rsi
        push 18
        pop r15
        mov edi, r14d
        mov edx, 608
        mov ecx, 2505548
        mov r8d, r15d
        call fill_box
        push 54
        pop rsi
        mov edi, r14d
        mov edx, 608
        mov ecx, 2505548
        mov r8d, r15d
        call fill_box
        cmp dword[focus], 1
        mov edx, 11320525
        cmove edx, r12d
        cmp dword[verthoriz], 0
        lea rax, [cmm_L_str_9]
        lea rcx, [cmm_L_str_8]
        cmove rcx, rax
        push 24
        pop r14
        push 35
        pop r15
        mov edi, r14d
        mov esi, r15d
        call draw_text
        cmp dword[focus], 2
        cmove ebx, r12d
        cmp dword[verthoriz], 0
        lea rax, [cmm_L_str_11]
        lea rcx, [cmm_L_str_10]
        cmove rcx, rax
        push 55
        pop r12
        mov edi, r14d
        mov esi, r12d
        mov edx, ebx
        call draw_text
        mov esi, dword[srcfile]
        mov rdx, qword[srcfilenums]
        mov edi, r15d
        call drawpath
        mov esi, dword[dstfile]
        mov rdx, qword[dstfilenums]
        mov edi, r12d
        call drawpath
        cmp dword[verthoriz], 0
        je cmm_LBB11_9
        mov rax, qword[rbp - 48]
        shl eax, 4
        mov qword[rbp - 72], rax
        lea esi, [rax + 93]
        push 14
        pop rdi
        push 3
        pop r8
        mov edx, 611
        mov ecx, 2505548
        call fill_box
        jmp cmm_LBB11_11
cmm_LBB11_9:
        push 91
        pop rsi
        push 3
        pop rdx
        mov edi, 318
        mov ecx, 2505548
        mov r8d, 197
        call fill_box
        mov rax, qword[rbp - 48]
        shl eax, 4
        mov qword[rbp - 72], rax
cmm_LBB11_11:
        movsxd r13, dword[page]
        mov edx, r13d
        shl edx, 4
        add edx, 96
cmm_LBB11_12:
        movsxd rax, dword[rows]
        cmp r13, rax
        jge cmm_LBB11_14
        mov eax, dword[page]
        mov rcx, qword[rbp - 48]
        add ecx, eax
        movsxd rcx, ecx
        cmp r13, rcx
        jge cmm_LBB11_14
        shl eax, 4
        mov ecx, edx
        sub ecx, eax
        mov r12d, dword[verthoriz]
        lea r14d, [rcx - 3]
        test r12d, r12d
        cmove r14d, ecx
        cmovne r12d, dword[rbp - 72]
        push 14
        pop rbx
        mov eax, 323
        cmove ebx, eax
        mov r15d, 611
        mov eax, 302
        cmove r15d, eax
        add r12d, ecx
        mov rax, qword[srcfilenums]
        mov ecx, dword[rax + 4*r13]
        mov rax, qword[dstfilenums]
        mov esi, dword[rax + 4*r13]
        mov rax, qword[changed_rows]
        movzx eax, byte[rax + r13]
        mov dword[rbp - 60], ecx
        cmp ecx, -1
        mov dword[rbp - 64], edx
        mov dword[rbp - 56], esi
        mov dword[rbp - 52], eax
        je cmm_LBB11_20
        cmp esi, -1
        je cmm_LBB11_22
        test eax, eax
        je cmm_LBB11_26
        push 14
        pop rdi
        mov esi, r14d
        mov edx, r15d
        mov ecx, 3028042
        push 16
        pop r8
        call fill_box
        mov edi, ebx
        mov esi, r12d
        mov edx, r15d
        mov ecx, 3028042
        jmp cmm_LBB11_25
cmm_LBB11_20:
        mov edi, ebx
        mov esi, r12d
        mov edx, r15d
        mov ecx, 2116670
        jmp cmm_LBB11_25
cmm_LBB11_22:
        push 14
        pop rdi
        mov esi, r14d
        mov edx, r15d
        mov ecx, 4862007
cmm_LBB11_25:
        push 16
        pop r8
        call fill_box
cmm_LBB11_26:
        mov qword[rbp - 80], r13
        cmp r13d, dword[cursor]
        jne cmm_LBB11_29
        push 6
        pop rdi
        mov esi, r14d
        push 4
        pop rdx
        mov ecx, 11397364
        push 16
        pop r8
        call fill_box
        cmp dword[verthoriz], 0
        je cmm_LBB11_29
        push 6
        pop rdi
        mov esi, r12d
        push 4
        pop rdx
        mov ecx, 11397364
        push 16
        pop r8
        call fill_box
cmm_LBB11_29:
        mov edx, dword[srcfile]
        mov r8d, dword[dstfile]
        mov r13d, dword[rbp - 52]
        mov dword[rsp], r13d
        push 20
        pop rbx
        mov edi, ebx
        mov esi, r14d
        mov r14d, dword[rbp - 60]
        mov ecx, r14d
        mov r15d, dword[rbp - 56]
        mov r9d, r15d
        call drawline
        cmp dword[verthoriz], 0
        mov eax, 328
        cmove ebx, eax
        mov edx, dword[dstfile]
        mov r8d, dword[srcfile]
        mov dword[rsp], r13d
        mov edi, ebx
        mov esi, r12d
        mov ecx, r15d
        mov r9d, r14d
        call drawline
        mov r13, qword[rbp - 80]
        inc r13
        mov edx, dword[rbp - 64]
        add edx, 16
        jmp cmm_LBB11_12
cmm_LBB11_14:
        cmp dword[prompt], 0
        je cmm_LBB11_31
        push 16
        pop rdi
        push 53
        pop r8
        mov esi, 261
        mov edx, 608
        mov ecx, 2505548
        call fill_box
        cmp dword[prompt], 1
        lea rax, [cmm_L_str_12]
        lea rcx, [cmm_L_str_13]
        cmove rcx, rax
        push 24
        pop rdi
        mov esi, 267
        mov edx, 11397364
        call draw_text
        lea rcx, [cmm_L_str_14]
        mov edi, 128
        mov esi, 267
        mov edx, 11320525
        call draw_text
        mov ecx, dword[caret]
        lea ebx, [rcx - 72]
        xor eax, eax
        cmp ecx, 73
        cmovl ebx, eax
        movsxd rcx, dword[typed]
        movsxd rdx, ebx
        lea rsi, [input_text]
cmm_LBB11_16:
        cmp rax, 73
        je cmm_LBB11_30
        lea rdi, [rdx + rax]
        cmp rdi, rcx
        jge cmm_LBB11_30
        mov dil, byte[rsi + rdi]
        mov byte[rbp + rax - 176], dil
        inc rax
        jmp cmm_LBB11_16
cmm_LBB11_30:
        mov byte[rbp + rax - 176], 0
        push 24
        pop rdi
        lea rcx, [rbp - 176]
        mov esi, 289
        mov edx, 15330802
        call draw_text
        mov eax, dword[caret]
        sub eax, ebx
        lea edi, [8*rax + 24]
        push 8
        pop rdx
        push 2
        pop r8
        mov esi, 306
        mov ecx, 11397364
        call fill_box
        jmp cmm_LBB11_45
cmm_LBB11_31:
        mov eax, dword[failed]
        cmp eax, 1
        je cmm_LBB11_42
        cmp eax, 2
        je cmm_LBB11_43
        cmp eax, 3
        je cmm_LBB11_40
        cmp eax, 4
        je cmm_LBB11_35
        cmp eax, 5
        jne cmm_LBB11_37
        lea rcx, [cmm_L_str_17]
        jmp cmm_LBB11_44
cmm_LBB11_43:
        lea rcx, [cmm_L_str_19]
        jmp cmm_LBB11_44
cmm_LBB11_35:
        lea rcx, [cmm_L_str_15]
        jmp cmm_LBB11_44
cmm_LBB11_40:
        lea rcx, [cmm_L_str_16]
        jmp cmm_LBB11_44
cmm_LBB11_37:
        lea rcx, [cmm_L_str_21]
        cmp dword[diffcount], 0
        jne cmm_LBB11_44
        mov eax, dword[srcfile]
        imul rax, rax, 4136
        lea rdx, [files]
        cmp byte[rax + rdx + 8], 0
        je cmm_LBB11_44
        mov eax, dword[dstfile]
        imul rax, rax, 4136
        cmp byte[rax + rdx + 8], 0
        lea rax, [cmm_L_str_21]
        lea rcx, [cmm_L_str_20]
        cmove rcx, rax
        jmp cmm_LBB11_44
cmm_LBB11_42:
        lea rcx, [cmm_L_str_18]
cmm_LBB11_44:
        push 20
        pop rdi
        mov esi, 299
        mov edx, 11320525
        call draw_text
cmm_LBB11_45:
        call present_canvas
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drawpath:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rdx
        mov ebx, edi
        mov eax, esi
        imul r13, rax, 4136
        lea r12, [files]
        lea rax, [r12 + r13]
        add rax, 8
        mov qword[rbp - 48], rax
        mov r15d, dword[shownums]
        test r15d, r15d
        mov eax, 538
        mov edi, 594
        cmove edi, eax
        lea rcx, [cmm_L_str_22]
        mov esi, ebx
        mov edx, 11397364
        call draw_text
        add r12, r13
        add r12, 10
        push -1
        pop rax
cmm_LBB12_1:
        inc eax
        cmp byte[r12 - 2], 0
        lea r12, [r12 + 1]
        jne cmm_LBB12_1
        test r15d, r15d
        push 52
        pop rcx
        push 59
        pop r15
        cmove r15d, ecx
        cmp r15d, eax
        jae cmm_LBB12_4
        lea rcx, [cmm_L_str_22]
        push 112
        pop rdi
        mov esi, ebx
        mov edx, 15330802
        call draw_text
        mov eax, r15d
        sub r12, rax
        mov edi, 136
        mov esi, ebx
        mov edx, 15330802
        mov rcx, r12
        jmp cmm_LBB12_5
cmm_LBB12_4:
        push 112
        pop rdi
        mov esi, ebx
        mov edx, 15330802
        mov rcx, qword[rbp - 48]
cmm_LBB12_5:
        call draw_text
        cmp dword[shownums], 0
        jne cmm_LBB12_13
        movsxd rcx, dword[page]
        movsxd rdx, dword[rows]
        mov rax, rcx
        shl rax, 32
        mov rsi, 4294967296
cmm_LBB12_7:
        cmp rcx, rdx
        jge cmm_LBB12_11
        cmp dword[r14 + 4*rcx], 0
        jns cmm_LBB12_10
        inc rcx
        add rax, rsi
        jmp cmm_LBB12_7
cmm_LBB12_11:
        lea rax, [files]
        mov esi, dword[r13 + rax + 4104]
        jmp cmm_LBB12_12
cmm_LBB12_10:
        sar rax, 30
        mov esi, dword[r14 + rax]
        inc esi
cmm_LBB12_12:
        lea r14, [rbp - 60]
        mov rdi, r14
        call decimal_text
        mov edi, 574
        mov esi, ebx
        mov edx, 11320525
        mov rcx, r14
        call draw_text
cmm_LBB12_13:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
drawline:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov dword[rbp - 44], esi
        mov qword[rbp - 64], rdi
        cmp ecx, -1
        je cmm_LBB13_10
        mov r13d, ecx
        mov r15d, r9d
        mov eax, edx
        imul r12, rax, 4136
        mov ebx, r8d
        cmp dword[shownums], 0
        je cmm_LBB13_3
        lea esi, [r13 + 1]
        lea rdi, [rbp - 124]
        call decimal_text
        mov r14, qword[rbp - 64]
        mov edi, r14d
        mov esi, dword[rbp - 44]
        mov edx, 11320525
        lea rcx, [rbp - 124]
        call draw_text
        call number_columns
        lea r14d, [r14 + 8*rax]
        add r14d, -2
        mov qword[rbp - 64], r14
cmm_LBB13_3:
        imul rbx, rbx, 4136
        call visible_cols
        mov dword[rbp - 48], eax
        mov r9, r12
        lea rdi, [files]
        mov rcx, qword[r12 + rdi + 4120]
        movsxd rdx, r13d
        mov qword[rbp - 80], rdx
        xor r10d, r10d
        mov dword[rbp - 52], 0
        mov r8d, r15d
        test r15d, r15d
        js cmm_LBB13_5
        mov rdx, qword[rbx + rdi + 4120]
        mov esi, r8d
        mov edx, dword[rdx + 4*rsi]
        mov dword[rbp - 52], edx
cmm_LBB13_5:
        mov eax, dword[rbp + 16]
        lea r15, [rdi + r9]
        lea rdx, [rdi + rbx]
        mov qword[rbp - 96], rdx
        mov rdx, qword[rbp - 80]
        mov r12d, dword[rcx + 4*rdx]
        add rdi, 4112
        add r9, rdi
        add rdi, rbx
        mov qword[rbp - 104], rdi
        movsxd rcx, r8d
        mov qword[rbp - 88], rcx
        mov edx, 15330802
        lea rsi, [rbp - 208]
        push 46
        pop r11
        xor r13d, r13d
        mov qword[rbp - 112], r15
        mov dword[rbp - 68], r12d
cmm_LBB13_6:
        cmp dword[rbp - 48], r13d
        je cmm_LBB13_9
        mov rbx, rsi
        mov ecx, dword[linex]
        lea esi, [rcx + r13]
        cmp esi, r12d
        jge cmm_LBB13_8
        mov rdi, qword[r9]
        mov r8, qword[rbp - 80]
        mov edi, dword[rdi + 4*r8]
        add edi, ecx
        add edi, r13d
        mov r8, qword[r15]
        movsxd rdi, edi
        mov r8b, byte[r8 + rdi]
        mov edi, 15330802
        cmp eax, 2
        jne cmm_LBB13_15
        cmp esi, dword[rbp - 52]
        jge cmm_LBB13_14
        mov rsi, qword[rbp - 96]
        mov rsi, qword[rsi]
        mov rdi, qword[rbp - 104]
        mov rdi, qword[rdi]
        mov r14, r8
        mov r8, qword[rbp - 88]
        add ecx, dword[rdi + 4*r8]
        mov r8, r14
        mov edi, 15330802
        add ecx, r13d
        movsxd rcx, ecx
        cmp r8b, byte[rsi + rcx]
        je cmm_LBB13_15
cmm_LBB13_14:
        mov edi, 16767592
cmm_LBB13_15:
        cmp r13d, r10d
        mov rsi, rbx
        jle cmm_LBB13_18
        cmp edx, edi
        je cmm_LBB13_18
        movsxd rcx, r10d
        mov rsi, rbx
        sub rsi, rcx
        mov byte[rsi], 0
        mov rcx, qword[rbp - 64]
        mov r14d, edi
        lea edi, [rcx + 8*r10]
        mov esi, dword[rbp - 44]
        lea rcx, [rbp - 208]
        mov r15, r9
        mov r12, r8
        call draw_text
        mov r8, r12
        mov edi, r14d
        mov rsi, rbx
        mov eax, dword[rbp + 16]
        push 46
        pop r11
        mov r12d, dword[rbp - 68]
        mov r9, r15
        mov r15, qword[rbp - 112]
        mov r10d, r13d
cmm_LBB13_18:
        lea ecx, [r8 - 32]
        cmp cl, 95
        movzx ecx, r8b
        cmovae ecx, r11d
        movsxd rdx, r10d
        neg rdx
        mov byte[rsi + rdx], cl
        inc r13d
        inc rsi
        mov edx, edi
        jmp cmm_LBB13_6
cmm_LBB13_8:
        mov eax, r13d
        mov dword[rbp - 48], r13d
cmm_LBB13_9:
        mov eax, dword[rbp - 48]
        sub eax, r10d
        movsxd rcx, eax
        mov byte[rbp + rcx - 208], 0
        mov rcx, qword[rbp - 64]
        lea edi, [rcx + 8*r10]
        lea rcx, [rbp - 208]
        mov esi, dword[rbp - 44]
        call draw_text
cmm_LBB13_10:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
number_columns:
        push rbp
        mov rbp, rsp
        cmp dword[shownums], 0
        je cmm_LBB14_4
        mov eax, dword[srcfile]
        imul rax, rax, 4136
        lea rcx, [files]
        mov eax, dword[rax + rcx + 4104]
        mov edx, dword[dstfile]
        imul rdx, rdx, 4136
        mov ecx, dword[rdx + rcx + 4104]
        cmp eax, ecx
        cmovg ecx, eax
        cmp ecx, 999999
        jle cmm_LBB14_5
        push 8
        jmp cmm_LBB14_3
cmm_LBB14_4:
        xor eax, eax
        jmp cmm_LBB14_8
cmm_LBB14_5:
        cmp ecx, 99999
        jle cmm_LBB14_7
        push 7
cmm_LBB14_3:
        pop rax
        jmp cmm_LBB14_8
cmm_LBB14_7:
        xor eax, eax
        cmp ecx, 10000
        setge al
        add eax, 5
cmm_LBB14_8:
        pop rbp
        ret
visible_cols:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp dword[verthoriz], 0
        push 37
        pop rax
        push 75
        pop rbx
        cmove ebx, eax
        call number_columns
        sub ebx, eax
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
load_side:
        push rbp
        mov rbp, rsp
        cmp edi, 1
        jne cmm_LBB16_2
        lea rdi, [input_text]
        xor esi, esi
        pop rbp
        jmp load_pair
cmm_LBB16_2:
        lea rsi, [input_text]
        xor edi, edi
        pop rbp
        jmp load_pair
EventGo:
        push rbp
        mov rbp, rsp
        mov eax, dword[srcfile]
        imul rax, rax, 4136
        lea rcx, [files]
        cmp byte[rax + rcx + 8], 0
        je cmm_LBB17_2
        mov edx, dword[dstfile]
        imul rdx, rdx, 4136
        cmp byte[rdx + rcx + 8], 0
        je cmm_LBB17_2
        lea rdi, [rax + rcx]
        add rdi, 8
        lea rsi, [rdx + rcx]
        add rsi, 8
        pop rbp
        jmp load_pair
cmm_LBB17_2:
        mov dword[failed], 3
        pop rbp
        ret
scroll_column:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        mov eax, dword[srcfile]
        imul rax, rax, 4136
        lea rcx, [files]
        mov eax, dword[rax + rcx + 4108]
        mov edx, dword[dstfile]
        imul rdx, rdx, 4136
        mov r14d, dword[rdx + rcx + 4108]
        cmp eax, r14d
        cmovg r14d, eax
        call visible_cols
        sub r14d, eax
        cmp r14d, ebx
        cmovge r14d, ebx
        xor eax, eax
        test r14d, r14d
        cmovle r14d, eax
        cmp r14d, dword[linex]
        je cmm_LBB18_2
        mov dword[linex], r14d
        push 1
        pop rax
cmm_LBB18_2:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_L_str:
        db 68,105,102,102,32,84,111,111,108,0
cmm_L_str_1:
        db 69,110,116,101,114,32,71,111,0
cmm_L_str_2:
        db 68,105,102,102,101,114,101,110,99,101,115,0
cmm_L_str_3:
        db 70,53,32,83,105,100,101,32,98,121,32,115,105,100,101,0
cmm_L_str_4:
        db 70,53,32,83,116,97,99,107,32,112,97,110,101,115,0
cmm_L_str_5:
        db 70,54,32,72,105,100,101,32,110,117,109,98,101,114,115,0
cmm_L_str_6:
        db 70,54,32,83,104,111,119,32,110,117,109,98,101,114,115,0
cmm_L_str_7:
        db 67,111,108,117,109,110,0
cmm_L_str_8:
        db 84,111,112,32,70,51,0
cmm_L_str_9:
        db 76,101,102,116,32,70,51,0
cmm_L_str_10:
        db 66,111,116,116,111,109,32,70,52,0
cmm_L_str_11:
        db 82,105,103,104,116,32,70,52,0
cmm_L_str_12:
        db 70,105,114,115,116,32,102,105,108,101,0
cmm_L_str_13:
        db 83,101,99,111,110,100,32,102,105,108,101,0
cmm_L_str_14:
        db 73,110,115,32,66,114,111,119,115,101,32,32,32,84,97,98,32,83,119,105,116,99,104,32,32,32,69,110,116,101,114,32,79,112,101,110,32,32,32,69,115,99,32,67,97,110,99,101,108,0
cmm_L_str_15:
        db 67,97,110,110,111,116,32,115,116,97,114,116,32,116,104,101,32,102,105,108,101,32,112,105,99,107,101,114,46,0
cmm_L_str_16:
        db 83,101,108,101,99,116,32,116,119,111,32,102,105,108,101,115,46,32,81,117,111,116,101,32,112,97,116,104,115,32,99,111,110,116,97,105,110,105,110,103,32,115,112,97,99,101,115,46,0
cmm_L_str_17:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,116,104,101,32,99,111,109,112,97,114,105,115,111,110,46,0
cmm_L_str_18:
        db 67,97,110,110,111,116,32,114,101,97,100,32,102,105,114,115,116,32,102,105,108,101,46,32,76,105,109,105,116,58,32,54,52,32,77,105,66,32,97,110,100,32,49,48,52,56,53,55,54,32,108,105,110,101,115,46,0
cmm_L_str_19:
        db 67,97,110,110,111,116,32,114,101,97,100,32,115,101,99,111,110,100,32,102,105,108,101,46,32,76,105,109,105,116,58,32,54,52,32,77,105,66,32,97,110,100,32,49,48,52,56,53,55,54,32,108,105,110,101,115,46,0
cmm_L_str_20:
        db 70,105,108,101,115,32,97,114,101,32,105,100,101,110,116,105,99,97,108,46,0
cmm_L_str_21:
        db 73,110,115,101,114,116,32,66,114,111,119,115,101,32,32,32,84,97,98,32,83,119,105,116,99,104,32,32,32,65,114,114,111,119,115,32,83,99,114,111,108,108,32,32,32,70,55,32,78,101,120,116,32,32,32,70,56,32,80,114,101,118,105,111,117,115,0
cmm_L_str_22:
        db 46,46,46,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
srcfile:
        rb 4
        align 4
dstfile:
        rb 4
        align 4
shownums:
        rb 4
        align 4
focus:
        rb 4
        align 4
prompt:
        rb 4
        align 4
caret:
        rb 4
        align 4
typed:
        rb 4
        align 4
verthoriz:
        rb 4
        align 4
page:
        rb 4
        align 4
rows:
        rb 4
        align 16
files:
        rb 16544
        align 4
failed:
        rb 4
        align 8
srcfilenums:
        rb 8
        align 8
dstfilenums:
        rb 8
        align 8
diffs:
        rb 8
        align 8
changed_rows:
        rb 8
        align 4
linex:
        rb 4
        align 4
cursor:
        rb 4
        align 4
diffcount:
        rb 4
        align 16
input_text:
        rb 4096
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
