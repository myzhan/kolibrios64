; Generated native x86-64 assembly.
kmatrix_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 248
        mov rbx, rdi
        mov qword[colors], 32768
        mov dword[colors+8], 12632256
        mov dword[delay_ticks], 10
        call length
        cmp eax, 4095
        jbe kmatrix_LBB0_2
        push 1
        pop r13
        jmp kmatrix_LBB0_57
kmatrix_LBB0_2:
        inc eax
        xor edx, edx
        lea rcx, [argument]
kmatrix_LBB0_3:
        cmp rax, rdx
        je kmatrix_LBB0_5
        mov sil, byte[rbx + rdx]
        mov byte[rdx + rcx], sil
        inc rdx
        jmp kmatrix_LBB0_3
kmatrix_LBB0_5:
        lea r14, [rbp - 280]
        mov qword[r14], rcx
        mov al, 1
        mov dword[rbp - 56], eax
        lea r15, [kmatrix_L_str]
        lea r12, [kmatrix_L_str_1]
kmatrix_LBB0_6:
        mov rdi, r14
        call next_word
        test rax, rax
        je kmatrix_LBB0_50
        mov r13, rax
        mov rdi, rax
        mov rsi, r15
        call equal
        test eax, eax
        jne kmatrix_LBB0_49
        mov rdi, r13
        mov rsi, r12
        call equal
        test eax, eax
        jne kmatrix_LBB0_49
        mov rdi, r13
        lea rsi, [kmatrix_L_str_2]
        call equal
        test eax, eax
        jne kmatrix_LBB0_53
        mov rdi, r13
        lea rsi, [kmatrix_L_str_3]
        call equal
        test eax, eax
        je kmatrix_LBB0_12
        mov byte[shell], 1
        jmp kmatrix_LBB0_6
kmatrix_LBB0_12:
        mov rdi, r13
        lea rsi, [kmatrix_L_str_4]
        call equal
        test eax, eax
        je kmatrix_LBB0_14
        mov byte[saver], 1
        jmp kmatrix_LBB0_6
kmatrix_LBB0_14:
        mov rdi, r13
        lea rsi, [kmatrix_L_str_5]
        call equal
        test eax, eax
        je kmatrix_LBB0_16
        mov byte[color_optimization], 1
        jmp kmatrix_LBB0_6
kmatrix_LBB0_16:
        mov rdi, r13
        lea rsi, [kmatrix_L_str_6]
        call equal
        mov cl, 1
        mov dword[rbp - 44], ecx
        test eax, eax
        jne kmatrix_LBB0_18
        mov rdi, r13
        lea rsi, [kmatrix_L_str_7]
        call equal
        test eax, eax
        je kmatrix_LBB0_39
kmatrix_LBB0_18:
        mov qword[rbp - 64], 0
kmatrix_LBB0_19:
        mov rdi, r14
        call next_word
        mov qword[rbp - 80], rax
        mov qword[rbp - 72], rax
        test rax, rax
        je kmatrix_LBB0_151
        cmp byte[rbp - 44], 0
        je kmatrix_LBB0_27
        mov rax, qword[rbp - 72]
        mov qword[rbp - 272], rax
        xor r13d, r13d
kmatrix_LBB0_22:
        cmp r13, 32
        je kmatrix_LBB0_32
        lea rax, [names.rel]
        movsxd rsi, dword[r13 + rax]
        add rsi, rax
        mov rdi, qword[rbp - 72]
        call equal
        test eax, eax
        jne kmatrix_LBB0_31
        cmp r13, 24
        jne kmatrix_LBB0_26
        mov rdi, qword[rbp - 72]
        lea rsi, [kmatrix_L_str_20]
        call equal
        test eax, eax
        jne kmatrix_LBB0_31
kmatrix_LBB0_26:
        add r13, 4
        jmp kmatrix_LBB0_22
kmatrix_LBB0_27:
        lea rdi, [rbp - 80]
        mov esi, 2147483647
        lea rdx, [rbp - 272]
        call decimal
        test eax, eax
        je kmatrix_LBB0_152
        mov rax, qword[rbp - 80]
        cmp byte[rax], 0
        jne kmatrix_LBB0_152
        mov ecx, dword[rbp - 272]
        test ecx, ecx
        je kmatrix_LBB0_152
        push 100
        pop rax
        xor edx, edx
        div ecx
        mov dword[delay_ticks], eax
        jmp kmatrix_LBB0_6
kmatrix_LBB0_31:
        lea rax, [palette]
        mov eax, dword[r13 + rax]
        lea rcx, [colors]
        mov rdx, qword[rbp - 64]
        mov dword[rcx + 4*rdx], eax
        jmp kmatrix_LBB0_6
kmatrix_LBB0_32:
        lea rdi, [rbp - 272]
        mov esi, 255
        lea rdx, [rbp - 112]
        call decimal
        test eax, eax
        je kmatrix_LBB0_150
        mov rax, qword[rbp - 272]
        lea rcx, [rax + 1]
        mov qword[rbp - 272], rcx
        cmp byte[rax], 44
        jne kmatrix_LBB0_150
        lea rdi, [rbp - 272]
        mov esi, 255
        lea rdx, [rbp - 108]
        call decimal
        test eax, eax
        je kmatrix_LBB0_150
        mov rax, qword[rbp - 272]
        lea rcx, [rax + 1]
        mov qword[rbp - 272], rcx
        cmp byte[rax], 44
        jne kmatrix_LBB0_150
        lea rdi, [rbp - 272]
        mov esi, 255
        lea rdx, [rbp - 104]
        call decimal
        test eax, eax
        je kmatrix_LBB0_150
        mov rax, qword[rbp - 272]
        cmp byte[rax], 0
        jne kmatrix_LBB0_150
        mov eax, dword[rbp - 112]
        shl eax, 16
        mov ecx, dword[rbp - 108]
        shl ecx, 8
        or ecx, eax
        or ecx, dword[rbp - 104]
        lea rax, [colors]
        mov rdx, qword[rbp - 64]
        mov dword[rax + 4*rdx], ecx
        mov dword[rbp - 56], 0
        jmp kmatrix_LBB0_6
kmatrix_LBB0_39:
        mov rdi, r13
        lea rsi, [kmatrix_L_str_8]
        call equal
        test eax, eax
        jne kmatrix_LBB0_41
        mov rdi, r13
        lea rsi, [kmatrix_L_str_9]
        call equal
        test eax, eax
        je kmatrix_LBB0_43
kmatrix_LBB0_41:
        push 1
kmatrix_LBB0_42:
        pop rax
        mov qword[rbp - 64], rax
        jmp kmatrix_LBB0_19
kmatrix_LBB0_43:
        mov rdi, r13
        lea rsi, [kmatrix_L_str_10]
        call equal
        test eax, eax
        je kmatrix_LBB0_45
        push 2
        jmp kmatrix_LBB0_42
kmatrix_LBB0_45:
        mov rdi, r13
        lea rsi, [kmatrix_L_str_11]
        call equal
        push 2
        pop rcx
        mov qword[rbp - 64], rcx
        test eax, eax
        jne kmatrix_LBB0_19
        mov eax, 4294967295
        mov qword[rbp - 64], rax
        mov rdi, r13
        lea rsi, [kmatrix_L_str_12]
        call equal
        test eax, eax
        jne kmatrix_LBB0_48
        mov rdi, r13
        lea rsi, [kmatrix_L_str_13]
        call equal
        test eax, eax
        je kmatrix_LBB0_153
kmatrix_LBB0_48:
        mov dword[rbp - 44], 0
        jmp kmatrix_LBB0_19
kmatrix_LBB0_49:
        lea rdi, [help]
        jmp kmatrix_LBB0_54
kmatrix_LBB0_50:
        cmp byte[shell], 1
        jne kmatrix_LBB0_58
        mov al, byte[saver]
        not al
        and al, byte[rbp - 56]
        test al, 1
        je kmatrix_LBB0_63
        push 16
        pop rdi
        mov esi, 640
        mov ecx, 400
        jmp kmatrix_LBB0_59
kmatrix_LBB0_53:
        lea rdi, [version]
kmatrix_LBB0_54:
        mov rsi, rbx
        xor edx, edx
kmatrix_LBB0_55:
        call report
kmatrix_LBB0_56:
        mov r13d, eax
kmatrix_LBB0_57:
        mov eax, r13d
        add rsp, 248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kmatrix_LBB0_58:
        push 14
        pop rdi
        mov esi, 1024
        mov ecx, 768
kmatrix_LBB0_59:
        mov dword[glyph_height], edi
        mov dword[width], esi
        mov dword[height], ecx
        mov eax, esi
        shr eax, 4
        mov dword[columns], eax
        mov eax, ecx
        xor edx, edx
        div di
        movzx eax, ax
        mov dword[rows], eax
        imul ecx, esi
        shl ecx, 2
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, rcx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        push 1
        pop r13
        test rax, rax
        js kmatrix_LBB0_57
        mov qword[frame], rax
        cmp byte[shell], 1
        jne kmatrix_LBB0_65
        mov edx, dword[height]
        shl edx, 16
        or edx, dword[width]
        push 13
        pop rdi
        push 31
        pop rsi
        mov ecx, 11796672
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        test rax, rax
        jne kmatrix_LBB0_57
        lea rdx, [kmatrix_main.title]
        push 13
        pop rdi
        push 35
        pop rsi
        push 31
        pop rcx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        jmp kmatrix_LBB0_66
kmatrix_LBB0_63:
        lea rdi, [kmatrix_L_str_18]
kmatrix_LBB0_64:
        push 1
        pop rdx
        mov rsi, rbx
        jmp kmatrix_LBB0_55
kmatrix_LBB0_65:
        push 13
        pop rdi
        push 28
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        test rax, rax
        jne kmatrix_LBB0_57
kmatrix_LBB0_66:
        xor r12d, r12d
        push 13
        pop r14
        push 41
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov r15, rax
        push 3
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        xor eax, r15d
        mov dword[random_seed], eax
        cmp byte[saver], 1
        jne kmatrix_LBB0_68
        push 13
        pop rdi
        push 11
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov r12, rax
kmatrix_LBB0_68:
        call rebuild_levels
        call clear_frame
        call present
        test eax, eax
        jne kmatrix_LBB0_57
        lea rdx, [rbp - 80]
        and dword[rdx], 0
        xor edi, edi
        xor esi, esi
        call frame_event
        mov r15, rax
        mov rbx, rax
        mov dword[rbp - 84], 0
        mov qword[rbp - 128], r12
kmatrix_LBB0_70:
        test r15, r15
        js kmatrix_LBB0_148
        cmp byte[saver], 1
        jne kmatrix_LBB0_73
        xor r13d, r13d
        push 13
        pop rdi
        push 11
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        cmp rax, r12
        jne kmatrix_LBB0_57
kmatrix_LBB0_73:
        mov eax, dword[rbp - 80]
        test eax, eax
        setle cl
        test al, al
        sets dl
        xor r14d, r14d
        or dl, cl
        jne kmatrix_LBB0_89
        xor r13d, r13d
        cmp eax, 1
        je kmatrix_LBB0_57
        test byte[saver], 1
        jne kmatrix_LBB0_57
        mov r13, r15
        mov r15b, byte[shell]
        cmp eax, 10
        setae cl
        or cl, r15b
        xor r14d, r14d
        test cl, 1
        jne kmatrix_LBB0_78
        add eax, -2
        lea rcx, [palette]
        mov eax, dword[rcx + 4*rax]
        mov ecx, dword[rbp - 84]
        lea rdx, [colors]
        mov dword[rdx + 4*rcx], eax
        call rebuild_levels
        push 1
        pop r14
kmatrix_LBB0_78:
        test r15b, 1
        je kmatrix_LBB0_80
        mov r15, r13
        jmp kmatrix_LBB0_89
kmatrix_LBB0_80:
        mov eax, dword[rbp - 80]
        mov ecx, eax
        and ecx, -2
        cmp ecx, 12
        lea rdi, [rates]
        mov r15, r13
        jne kmatrix_LBB0_87
        xor esi, esi
        mov edx, dword[delay_ticks]
        xor ecx, ecx
kmatrix_LBB0_82:
        cmp rsi, 16
        je kmatrix_LBB0_85
        dec ecx
        cmp edx, dword[rsi + rdi]
        lea rsi, [rsi + 4]
        jb kmatrix_LBB0_82
        mov edx, ecx
        not edx
        neg ecx
        jmp kmatrix_LBB0_86
kmatrix_LBB0_85:
        push 4
        pop rcx
        mov edx, ecx
kmatrix_LBB0_86:
        cmp eax, 13
        cmove edx, ecx
        setne cl
        test edx, edx
        setne sil
        and sil, cl
        movzx ecx, sil
        sub edx, ecx
        mov ecx, dword[rdi + 4*rdx]
        mov dword[delay_ticks], ecx
kmatrix_LBB0_87:
        cmp eax, 41
        jne kmatrix_LBB0_89
        mov eax, dword[rbp - 84]
        inc eax
        xor edx, edx
        push 3
        pop rcx
        div ecx
        mov dword[rbp - 84], edx
kmatrix_LBB0_89:
        test r14d, r14d
        jne kmatrix_LBB0_91
        cmp r15, rbx
        jl kmatrix_LBB0_143
kmatrix_LBB0_91:
        mov qword[rbp - 136], r15
        test r14d, r14d
        je kmatrix_LBB0_93
        call clear_frame
kmatrix_LBB0_93:
        test r14d, r14d
        sete al
        mov ecx, dword[columns]
        mov qword[rbp - 144], rcx
        mov cl, byte[shell]
        mov byte[rbp - 45], cl
        mov ecx, dword[rows]
        mov qword[rbp - 72], rcx
        and al, byte[color_optimization]
        mov byte[rbp - 46], al
        mov rax, qword[frame]
        mov qword[rbp - 120], rax
        mov ebx, dword[glyph_height]
        mov r15d, dword[width]
        mov eax, r15d
        imul eax, ebx
        mov dword[rbp - 100], eax
        mov r12d, dword[colors+4]
        shl r15, 2
        lea rax, [rain+3]
        mov qword[rbp - 96], rax
        xor esi, esi
kmatrix_LBB0_94:
        cmp rsi, qword[rbp - 144]
        je kmatrix_LBB0_141
        xor eax, eax
kmatrix_LBB0_96:
        cmp qword[rbp - 72], rax
        je kmatrix_LBB0_98
        and word[rbp + 2*rax - 272], 0
        inc rax
        jmp kmatrix_LBB0_96
kmatrix_LBB0_98:
        imul rax, rsi, 3196
        lea rdx, [rain]
        lea r10, [rdx + rax]
        mov ecx, dword[rax + rdx + 3188]
        mov r9d, dword[rax + rdx + 3192]
        test r9d, r9d
        mov qword[rbp - 152], rsi
        je kmatrix_LBB0_101
        imul rax, rcx, 57
        movsx eax, byte[r10 + rax]
        inc eax
        cmp eax, dword[rbp - 72]
        jne kmatrix_LBB0_102
        inc ecx
        mov eax, ecx
        xor edx, edx
        push 54
        pop rcx
        div ecx
        mov ecx, edx
        mov dword[r10 + 3188], edx
        dec r9d
        mov dword[r10 + 3192], r9d
        jmp kmatrix_LBB0_102
kmatrix_LBB0_101:
        xor r9d, r9d
kmatrix_LBB0_102:
        mov edi, r9d
        xor esi, esi
        mov eax, ecx
kmatrix_LBB0_103:
        mov edx, eax
        sub edi, 1
        jb kmatrix_LBB0_105
        imul rdx, rdx, 57
        lea rsi, [r10 + rdx]
        inc byte[r10 + rdx]
        inc eax
        xor edx, edx
        push 54
        pop r8
        div r8d
        mov eax, edx
        jmp kmatrix_LBB0_103
kmatrix_LBB0_105:
        test rsi, rsi
        mov qword[rbp - 56], r10
        je kmatrix_LBB0_108
        cmp byte[rsi], 0
        jle kmatrix_LBB0_118
        cmp byte[rsi + 3], 0
        setne al
        mov dword[rbp - 44], eax
        jmp kmatrix_LBB0_109
kmatrix_LBB0_108:
        mov dword[rbp - 44], 0
kmatrix_LBB0_109:
        imul r13, rdx, 57
        lea r14, [r10 + r13]
        call random_word
        mov r10, qword[rbp - 56]
        xor ecx, ecx
        xor edx, edx
        div dword[rbp - 72]
        lea eax, [rdx + 1]
        mov byte[r10 + r13 + 1], al
        neg dl
        mov byte[r10 + r13], dl
        cmp al, 3
        setb al
        or al, byte[rbp - 45]
        test al, 1
        jne kmatrix_LBB0_111
        call random_word
        mov r10, qword[rbp - 56]
        movzx ecx, byte[r14 + 1]
        shr ecx, 1
        inc ecx
        xor edx, edx
        div ecx
        mov ecx, edx
kmatrix_LBB0_111:
        mov byte[r14 + 2], cl
        cmp byte[rbp - 44], 0
        jne kmatrix_LBB0_116
        call random_word
        mov r10, qword[rbp - 56]
        xor edx, edx
        push 3
        pop rcx
        div ecx
        cmp edx, 2
        jne kmatrix_LBB0_116
        add r13, qword[rbp - 96]
        xor r14d, r14d
kmatrix_LBB0_114:
        cmp qword[rbp - 72], r14
        je kmatrix_LBB0_117
        call random_word
        mov r10, qword[rbp - 56]
        xor edx, edx
        push 93
        pop rcx
        div ecx
        xor eax, eax
        cmp edx, 59
        setae al
        add eax, edx
        add al, 33
        mov byte[r13 + r14], al
        inc r14
        jmp kmatrix_LBB0_114
kmatrix_LBB0_116:
        mov byte[r14 + 3], 0
kmatrix_LBB0_117:
        mov ecx, dword[r10 + 3188]
        mov r9d, dword[r10 + 3192]
        inc r9d
        mov dword[r10 + 3192], r9d
kmatrix_LBB0_118:
        xor eax, eax
        mov dword[rbp - 64], r9d
kmatrix_LBB0_119:
        cmp eax, r9d
        je kmatrix_LBB0_128
        mov dword[rbp - 44], eax
        mov eax, ecx
        imul r9, rax, 57
        inc ecx
        mov eax, ecx
        xor edx, edx
        push 54
        pop rcx
        div ecx
        cmp byte[r10 + r9 + 3], 0
        mov ecx, edx
        je kmatrix_LBB0_127
        mov rax, qword[rbp - 56]
        lea r10, [rax + r9]
        movsx eax, byte[r10]
        cdqe
        movzx edx, byte[r10 + 1]
        mov esi, edx
        add esi, eax
        test eax, eax
        mov r11d, 0
        cmovg r11d, eax
        lea edi, [rdx + rax]
        dec edi
        mov rdx, qword[rbp - 72]
        cmp esi, edx
        cmovge esi, edx
        movsxd r14, esi
        add r9, qword[rbp - 96]
        mov edx, r11d
        sub edx, eax
        imul esi, edx, 254
        mov edx, 254
        add esi, edx
        push 1
        pop r13
        sub r13, rax
kmatrix_LBB0_122:
        cmp r11, r14
        jge kmatrix_LBB0_127
        mov al, -1
        cmp rdi, r11
        je kmatrix_LBB0_126
        movzx edx, byte[r10 + 2]
        lea r8d, [r11 + r13]
        mov al, -2
        cmp r8d, edx
        ja kmatrix_LBB0_126
        movzx r8d, dx
        inc r8d
        mov eax, esi
        xor edx, edx
        div r8w
kmatrix_LBB0_126:
        mov dl, byte[r9 + r11]
        mov byte[rbp + 2*r11 - 272], dl
        mov byte[rbp + 2*r11 - 271], al
        inc r11
        add esi, 254
        jmp kmatrix_LBB0_122
kmatrix_LBB0_127:
        mov eax, dword[rbp - 44]
        inc eax
        mov r10, qword[rbp - 56]
        mov r9d, dword[rbp - 64]
        jmp kmatrix_LBB0_119
kmatrix_LBB0_128:
        xor eax, eax
        xor ecx, ecx
kmatrix_LBB0_129:
        cmp rcx, qword[rbp - 72]
        je kmatrix_LBB0_140
        mov dl, byte[rbp + 2*rcx - 272]
        mov sil, byte[rbp + 2*rcx - 271]
        cmp byte[rbp - 46], 0
        je kmatrix_LBB0_134
        mov rdi, qword[rbp - 56]
        cmp dl, byte[rdi + 2*rcx + 3078]
        jne kmatrix_LBB0_134
        mov rdi, qword[rbp - 56]
        cmp sil, byte[rdi + 2*rcx + 3079]
        jne kmatrix_LBB0_134
kmatrix_LBB0_133:
        mov rdi, qword[rbp - 56]
        mov byte[rdi + 2*rcx + 3078], dl
        mov byte[rdi + 2*rcx + 3079], sil
        inc rcx
        add eax, dword[rbp - 100]
        jmp kmatrix_LBB0_129
kmatrix_LBB0_134:
        mov edi, eax
        mov r8, qword[rbp - 120]
        lea rdi, [r8 + 4*rdi]
        movzx r9d, dl
        movzx r8d, sil
        lea r10, [levels]
        mov r8d, dword[r10 + 4*r8]
        shl r9d, 4
        test dl, dl
        mov r10d, 512
        cmove r9, r10
        lea r10, [video_font]
        add r9, r10
        add r9, -512
        xor r10d, r10d
kmatrix_LBB0_135:
        cmp r10, rbx
        je kmatrix_LBB0_133
        movzx r11d, byte[r9 + r10]
        xor r14d, r14d
kmatrix_LBB0_137:
        cmp r14, 8
        je kmatrix_LBB0_139
        bt r11d, r14d
        mov r13d, r8d
        cmovae r13d, r12d
        mov dword[rdi + 4*r14], r13d
        inc r14
        jmp kmatrix_LBB0_137
kmatrix_LBB0_139:
        inc r10
        add rdi, r15
        jmp kmatrix_LBB0_135
kmatrix_LBB0_140:
        mov rsi, qword[rbp - 152]
        inc rsi
        add qword[rbp - 96], 3196
        add qword[rbp - 120], 64
        jmp kmatrix_LBB0_94
kmatrix_LBB0_141:
        call present
        test eax, eax
        jne kmatrix_LBB0_149
        mov ebx, dword[delay_ticks]
        mov r15, qword[rbp - 136]
        add rbx, r15
        mov r12, qword[rbp - 128]
kmatrix_LBB0_143:
        and dword[rbp - 80], 0
        xor r13d, r13d
        mov rsi, rbx
        sub rsi, r15
        cmovle rsi, r13
        movzx eax, byte[saver]
        lea rdi, [2*rax + 1]
        lea rdx, [rbp - 80]
        call frame_event
        test rax, rax
        js kmatrix_LBB0_57
        mov r15, rax
        mov eax, dword[rbp - 80]
        test eax, eax
        jns kmatrix_LBB0_146
        test byte[saver], 1
        jne kmatrix_LBB0_57
kmatrix_LBB0_146:
        test eax, eax
        je kmatrix_LBB0_70
        xor edi, edi
        xor esi, esi
        lea rdx, [rbp - 80]
        call frame_event
        mov r15, rax
        jmp kmatrix_LBB0_70
kmatrix_LBB0_148:
        xor r13d, r13d
        jmp kmatrix_LBB0_57
kmatrix_LBB0_149:
        push 1
        pop rax
        jmp kmatrix_LBB0_56
kmatrix_LBB0_150:
        lea rdi, [kmatrix_L_str_16]
        jmp kmatrix_LBB0_64
kmatrix_LBB0_151:
        lea rdi, [kmatrix_L_str_15]
        jmp kmatrix_LBB0_64
kmatrix_LBB0_152:
        lea rdi, [kmatrix_L_str_17]
        jmp kmatrix_LBB0_64
kmatrix_LBB0_153:
        lea rdi, [kmatrix_L_str_14]
        jmp kmatrix_LBB0_64
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
kmatrix_LBB1_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne kmatrix_LBB1_1
        pop rbp
        ret
next_word:
        push rbp
        mov rbp, rsp
        mov rdx, qword[rdi]
kmatrix_LBB2_1:
        movzx ecx, byte[rdx]
        cmp ecx, 9
        je kmatrix_LBB2_16
        cmp ecx, 32
        jne kmatrix_LBB2_3
kmatrix_LBB2_16:
        inc rdx
        jmp kmatrix_LBB2_1
kmatrix_LBB2_3:
        test ecx, ecx
        jne kmatrix_LBB2_4
        xor eax, eax
        jmp kmatrix_LBB2_15
kmatrix_LBB2_4:
        xor esi, esi
        cmp cl, 34
        sete sil
        lea rax, [rdx + rsi]
        add rdx, rsi
        inc rdx
        mov rsi, rax
kmatrix_LBB2_5:
        movzx r8d, byte[rsi]
        test r8d, r8d
        je kmatrix_LBB2_6
        cmp cl, 34
        jne kmatrix_LBB2_11
        cmp r8d, 34
        je kmatrix_LBB2_9
        jmp kmatrix_LBB2_13
kmatrix_LBB2_11:
        cmp r8d, 9
        je kmatrix_LBB2_9
        cmp r8d, 32
        je kmatrix_LBB2_9
kmatrix_LBB2_13:
        inc rsi
        inc rdx
        jmp kmatrix_LBB2_5
kmatrix_LBB2_9:
        mov byte[rsi], 0
        jmp kmatrix_LBB2_10
kmatrix_LBB2_6:
        mov rdx, rsi
kmatrix_LBB2_10:
        mov qword[rdi], rdx
kmatrix_LBB2_15:
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
kmatrix_LBB3_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je kmatrix_LBB3_4
        cmp cl, dl
        jne kmatrix_LBB3_4
        inc rax
        jmp kmatrix_LBB3_1
kmatrix_LBB3_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
report:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        cmp rax, 1
        jne kmatrix_LBB4_5
        mov r13d, 1024
        push 14
        pop r14
        push 1
        pop r12
kmatrix_LBB4_2:
        cmp byte[r15], 0
        je kmatrix_LBB4_12
        mov rdi, r15
        call length
        cmp eax, r13d
        cmovae eax, r13d
        mov rdi, r14
        mov rsi, r12
        mov rdx, r15
        mov rcx, rax
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        add r15, rax
        test rax, rax
        jg kmatrix_LBB4_2
        push 1
        pop rax
        mov ebx, eax
        jmp kmatrix_LBB4_12
kmatrix_LBB4_5:
        mov rdi, r14
        call length
        lea ecx, [rax - 4067]
        cmp ecx, -4096
        jae kmatrix_LBB4_7
        push 1
        pop rbx
        jmp kmatrix_LBB4_12
kmatrix_LBB4_7:
        xor edx, edx
        lea rsi, [kmatrix_L__const_report_prefix]
        lea rcx, [argument]
kmatrix_LBB4_8:
        cmp rdx, 29
        je kmatrix_LBB4_9
        mov dil, byte[rdx + rsi]
        mov byte[rdx + rcx], dil
        inc rdx
        jmp kmatrix_LBB4_8
kmatrix_LBB4_9:
        inc eax
        neg rax
        push 29
        pop rdx
kmatrix_LBB4_10:
        lea rsi, [rax + rdx]
        cmp rsi, 29
        je kmatrix_LBB4_11
        mov sil, byte[r14 + rdx - 29]
        mov edi, edx
        mov byte[rdi + rcx], sil
        inc rdx
        jmp kmatrix_LBB4_10
kmatrix_LBB4_11:
        lea rdx, [kmatrix_L_str_19]
        lea rcx, [argument]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        mov rbx, rax
        shr rbx, 63
kmatrix_LBB4_12:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
decimal:
        push rbp
        mov rbp, rsp
        push rbx
        mov rcx, rdx
        mov r9, qword[rdi]
        mov al, byte[r9]
        lea edx, [rax - 58]
        xor r8d, r8d
        cmp dl, -10
        jb kmatrix_LBB5_5
        xor r8d, r8d
        push 10
        pop r10
        xor ebx, ebx
kmatrix_LBB5_2:
        movzx r11d, al
        add r11d, -48
        mov eax, esi
        sub eax, r11d
        xor edx, edx
        div r10d
        cmp ebx, eax
        ja kmatrix_LBB5_5
        imul eax, ebx, 10
        add r11d, eax
        mov al, byte[r9 + 1]
        inc r9
        lea edx, [rax - 48]
        mov ebx, r11d
        cmp dl, 10
        jb kmatrix_LBB5_2
        mov qword[rdi], r9
        mov dword[rcx], r11d
        push 1
        pop r8
kmatrix_LBB5_5:
        mov eax, r8d
        pop rbx
        pop rbp
        ret
rebuild_levels:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov esi, dword[colors+4]
        mov edi, dword[colors]
        xor r8d, r8d
        mov r9d, 254
        mov r10d, 255
        lea r11, [levels]
kmatrix_LBB6_1:
        cmp r8, 255
        je kmatrix_LBB6_6
        mov ebx, 254
        sub ebx, r8d
        xor r14d, r14d
        xor ecx, ecx
kmatrix_LBB6_3:
        cmp ecx, 24
        jae kmatrix_LBB6_4
        mov edx, esi
        shr edx, cl
        and edx, r10d
        mov eax, edi
        shr eax, cl
        imul edx, ebx
        and eax, r10d
        imul eax, r8d
        add eax, edx
        xor edx, edx
        div r9d
        shl eax, cl
        or r14d, eax
        add ecx, 8
        jmp kmatrix_LBB6_3
kmatrix_LBB6_4:
        mov dword[r11 + 4*r8], r14d
        inc r8
        jmp kmatrix_LBB6_1
kmatrix_LBB6_6:
        mov eax, dword[colors+8]
        mov dword[levels+1020], eax
        pop rbx
        pop r14
        pop rbp
        ret
clear_frame:
        push rbp
        mov rbp, rsp
        mov eax, dword[height]
        imul eax, dword[width]
        mov rcx, qword[frame]
        mov edx, dword[colors+4]
        xor esi, esi
kmatrix_LBB7_1:
        cmp rsi, rax
        jae kmatrix_LBB7_2
        mov dword[rcx + 4*rsi], edx
        inc rsi
        jmp kmatrix_LBB7_1
kmatrix_LBB7_2:
        pop rbp
        ret
present:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp byte[shell], 0
        je kmatrix_LBB8_1
        mov rsi, qword[frame]
        mov r8d, dword[width]
        mov r9d, dword[height]
        push 1
        pop rdi
        mov edx, 192
        mov ecx, 224
        call native_call
        mov rcx, rax
        shr rcx, 63
        jmp kmatrix_LBB8_6
kmatrix_LBB8_1:
        xor r14d, r14d
        push 13
        pop r15
        push 28
        pop r12
        push 1
        pop r13
        push 64
        pop rbx
kmatrix_LBB8_2:
        mov eax, dword[height]
        cmp r14, rax
        jae kmatrix_LBB8_5
        mov ecx, dword[width]
        imul rcx, r14
        shl rcx, 2
        add rcx, qword[frame]
        mov rdi, r15
        mov rsi, r12
        mov rdx, r13
        mov r8, r14
        mov r9, rbx
        call native_call
        add r14, 64
        test rax, rax
        je kmatrix_LBB8_2
        push 1
        pop rcx
        jmp kmatrix_LBB8_6
kmatrix_LBB8_5:
        push 13
        pop rdi
        push 28
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call native_call
        xor ecx, ecx
        test rax, rax
        setne cl
kmatrix_LBB8_6:
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
random_word:
        push rbp
        mov rbp, rsp
        mov eax, dword[random_seed]
        imul ecx, eax, 1103515245
        add ecx, 12345
        imul edx, eax, -1029531031
        add edx, -740551042
        shr ecx, 6
        and ecx, 2096128
        shr edx, 16
        mov esi, 1023
        and edx, esi
        or edx, ecx
        imul eax, eax, -2139243339
        add eax, -1492899873
        mov dword[random_seed], eax
        shl edx, 10
        shr eax, 16
        and eax, esi
        or eax, edx
        pop rbp
        ret
        align 16
palette:
        dd 0
        dd 8388608
        dd 32768
        dd 8421376
        dd 128
        dd 8388736
        dd 32896
        dd 12632256
kmatrix_L_str:
        db 45,45,104,101,108,112,0
kmatrix_L_str_1:
        db 45,104,0
        align 16
help:
        db 75,77,97,116,114,105,120,32,49,46,50,10,85,115,97,103,101,58,32,107,109,97,116,114,105,120,32,91,79,80,84,73,79,78,93,46,46,46,10,32,32,45,70,44,32,45,45,102,111,114,101,103,114,111,117,110,100,32,67,79,76,79,82,32,32,32,32,108,101,116,116,101,114,115,32,40,100,101,102,97,117,108,116,32,103,114,101,101,110,41,10,32,32,45,66,44,32,45,45,98,97,99,107,103,114,111,117,110,100,32,67,79,76,79,82,32,32,32,32,98,97,99,107,103,114,111,117,110,100,32,40,100,101,102,97,117,108,116,32,98,108,97,99,107,41,10,32,32,45,72,44,32,45,45,104,105,103,104,108,105,103,104,116,32,67,79,76,79,82,32,32,32,32,32,108,101,97,100,32,115,121,109,98,111,108,115,32,40,100,101,102,97,117,108,116,32,119,104,105,116,101,41,10,32,32,45,83,44,32,45,45,115,112,101,101,100,32,86,65,76,85,69,32,32,32,32,32,32,32,32,32,102,97,108,108,115,32,112,101,114,32,115,101,99,111,110,100,32,40,100,101,102,97,117,108,116,32,49,48,41,10,32,32,64,115,115,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,100,105,115,109,105,115,115,32,111,110,32,107,101,121,98,111,97,114,100,32,111,114,32,109,111,117,115,101,32,97,99,116,105,118,105,116,121,10,32,32,45,45,115,104,101,108,108,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,56,48,32,98,121,32,50,53,32,99,111,110,115,111,108,101,32,108,97,121,111,117,116,10,32,32,45,45,99,99,111,112,116,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,117,112,100,97,116,101,32,99,104,97,110,103,101,100,32,103,108,121,112,104,32,99,101,108,108,115,32,111,110,108,121,10,32,32,45,104,44,32,45,45,104,101,108,112,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,100,105,115,112,108,97,121,32,116,104,105,115,32,104,101,108,112,10,32,32,45,45,118,101,114,115,105,111,110,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,100,105,115,112,108,97,121,32,118,101,114,115,105,111,110,32,97,110,100,32,108,105,99,101,110,115,101,10,10,67,111,108,111,114,115,58,32,98,108,97,99,107,44,32,114,101,100,44,32,103,114,101,101,110,44,32,98,114,111,119,110,44,32,98,108,117,101,44,32,112,117,114,112,108,101,44,32,116,117,114,113,111,105,115,101,44,32,119,104,105,116,101,46,10,71,114,97,112,104,105,99,97,108,32,109,111,100,101,32,97,108,115,111,32,97,99,99,101,112,116,115,32,82,44,71,44,66,32,40,101,97,99,104,32,48,226,128,147,50,53,53,41,46,10,75,101,121,115,32,49,226,128,147,56,32,115,101,108,101,99,116,32,97,32,99,111,108,111,114,44,32,98,97,99,107,116,105,99,107,32,99,104,97,110,103,101,115,32,70,71,47,66,71,47,72,76,44,32,43,47,45,32,99,104,97,110,103,101,115,32,115,112,101,101,100,46,10,69,115,99,32,99,108,111,115,101,115,32,75,77,97,116,114,105,120,46,10,0
kmatrix_L_str_2:
        db 45,45,118,101,114,115,105,111,110,0
        align 16
version:
        db 75,77,97,116,114,105,120,32,49,46,50,10,67,111,112,121,114,105,103,104,116,32,40,67,41,32,50,48,50,49,226,128,147,50,48,50,50,32,86,105,116,97,108,105,121,32,75,114,121,108,111,118,10,71,78,85,32,71,80,76,32,118,101,114,115,105,111,110,32,51,32,111,114,32,108,97,116,101,114,46,32,84,104,105,115,32,112,114,111,103,114,97,109,32,104,97,115,32,110,111,32,119,97,114,114,97,110,116,121,46,10,0
kmatrix_L_str_3:
        db 45,45,115,104,101,108,108,0
kmatrix_L_str_4:
        db 64,115,115,0
kmatrix_L_str_5:
        db 45,45,99,99,111,112,116,0
kmatrix_L_str_6:
        db 45,45,102,111,114,101,103,114,111,117,110,100,0
kmatrix_L_str_7:
        db 45,70,0
kmatrix_L_str_8:
        db 45,45,98,97,99,107,103,114,111,117,110,100,0
kmatrix_L_str_9:
        db 45,66,0
kmatrix_L_str_10:
        db 45,45,104,105,103,104,108,105,103,104,116,0
kmatrix_L_str_11:
        db 45,72,0
kmatrix_L_str_12:
        db 45,45,115,112,101,101,100,0
kmatrix_L_str_13:
        db 45,83,0
kmatrix_L_str_14:
        db 75,77,97,116,114,105,120,58,32,85,110,107,110,111,119,110,32,111,112,116,105,111,110,46,32,85,115,101,32,45,45,104,101,108,112,46,10,0
kmatrix_L_str_15:
        db 75,77,97,116,114,105,120,58,32,79,112,116,105,111,110,32,114,101,113,117,105,114,101,115,32,97,32,118,97,108,117,101,46,32,85,115,101,32,45,45,104,101,108,112,46,10,0
kmatrix_L_str_16:
        db 75,77,97,116,114,105,120,58,32,73,110,118,97,108,105,100,32,99,111,108,111,114,46,32,85,115,101,32,45,45,104,101,108,112,46,10,0
kmatrix_L_str_17:
        db 75,77,97,116,114,105,120,58,32,83,112,101,101,100,32,109,117,115,116,32,98,101,32,97,32,112,111,115,105,116,105,118,101,32,105,110,116,101,103,101,114,46,10,0
kmatrix_L_str_18:
        db 75,77,97,116,114,105,120,58,32,83,104,101,108,108,32,109,111,100,101,32,114,101,113,117,105,114,101,115,32,110,97,109,101,100,32,99,111,108,111,114,115,32,97,110,100,32,101,120,99,108,117,100,101,115,32,64,115,115,46,10,0
        align 16
kmatrix_main.title:
        db 75,77,97,116,114,105,120,32,45,45,32,77,97,116,114,105,120,32,102,111,114,32,75,111,108,105,98,114,105,79,83,0
        align 16
kmatrix_L__const_report_prefix:
        db 45,45,101,120,101,99,32,47,80,82,79,71,82,65,77,83,47,75,77,65,84,82,73,88,46,66,73,78,32,0
kmatrix_L_str_19:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
        align 4
names.rel:
        dd kmatrix_L_str_21-names.rel
        dd kmatrix_L_str_22-names.rel
        dd kmatrix_L_str_23-names.rel
        dd kmatrix_L_str_24-names.rel
        dd kmatrix_L_str_25-names.rel
        dd kmatrix_L_str_26-names.rel
        dd kmatrix_L_str_27-names.rel
        dd kmatrix_L_str_28-names.rel
kmatrix_L_str_20:
        db 116,117,114,113,117,111,105,115,101,0
kmatrix_L_str_21:
        db 98,108,97,99,107,0
kmatrix_L_str_22:
        db 114,101,100,0
kmatrix_L_str_23:
        db 103,114,101,101,110,0
kmatrix_L_str_24:
        db 98,114,111,119,110,0
kmatrix_L_str_25:
        db 98,108,117,101,0
kmatrix_L_str_26:
        db 112,117,114,112,108,101,0
kmatrix_L_str_27:
        db 116,117,114,113,111,105,115,101,0
kmatrix_L_str_28:
        db 119,104,105,116,101,0
        align 16
rates:
        dd 33
        dd 22
        dd 10
        dd 4
        dd 1
virtual at 0x100600000
        align 4
colors:
        rb 12
        align 4
delay_ticks:
        rb 4
        align 16
argument:
        rb 4096
        align 4
shell:
        rb 1
        align 4
saver:
        rb 1
        align 4
color_optimization:
        rb 1
        align 4
glyph_height:
        rb 4
        align 4
width:
        rb 4
        align 4
height:
        rb 4
        align 4
columns:
        rb 4
        align 4
rows:
        rb 4
        align 8
frame:
        rb 8
        align 4
random_seed:
        rb 4
        align 16
levels:
        rb 1024
        align 16
rain:
        rb 204544
end virtual
