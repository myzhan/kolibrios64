; Generated native x86-64 assembly.
xm_prescan_module:
        cmp esi, 10
        jb ufmod_library_LBB0_9
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rdx
        mov r14d, esi
        mov r15, rdi
        lea rsi, [rdi + 2]
        lea rdi, [ufmod_library_L_str]
        push 8
        pop rdx
        call memcmp
        test eax, eax
        je ufmod_library_LBB0_11
        cmp r14d, 60
        jb ufmod_library_LBB0_101
        lea rdi, [ufmod_library_L_str_1]
        push 17
        pop rdx
        mov rsi, r15
        call memcmp
        test eax, eax
        jne ufmod_library_LBB0_15
        cmp byte[r15 + 37], 26
        jne ufmod_library_LBB0_15
        cmp byte[r15 + 59], 1
        jne ufmod_library_LBB0_15
        cmp byte[r15 + 58], 4
        jne ufmod_library_LBB0_15
        mov byte[rbx + 4], 1
        mov rdi, r15
        mov esi, r14d
        mov rdx, rbx
        xor ecx, ecx
        call xm_prescan_xm0104
        test al, al
        jne ufmod_library_LBB0_95
        mov byte[rbx + 4], 2
        push 1
        pop rcx
        mov rdi, r15
        mov esi, r14d
        mov rdx, rbx
        call xm_prescan_xm0104
        test al, al
        jne ufmod_library_LBB0_95
        jmp ufmod_library_LBB0_101
ufmod_library_LBB0_9:
        xor eax, eax
        ret
ufmod_library_LBB0_11:
        mov byte[rbx + 4], 0
        xor eax, eax
        cmp byte[r15 + 1], 0
        jne ufmod_library_LBB0_102
        mov ecx, 0
        mov edx, 0
        cmp r14d, 13
        jb ufmod_library_LBB0_61
        movzx edx, byte[r15 + 12]
        xor ecx, ecx
        cmp r14d, 13
        jne ufmod_library_LBB0_49
        mov eax, edx
        xor edx, edx
        jmp ufmod_library_LBB0_61
ufmod_library_LBB0_15:
        cmp r14d, 96
        jb ufmod_library_LBB0_101
        lea rsi, [r15 + 29]
        lea rdi, [ufmod_library_L_str_2]
        push 3
        pop rdx
        call memcmp
        test eax, eax
        jne ufmod_library_LBB0_18
        lea rsi, [r15 + 44]
        lea rdi, [ufmod_library_L_str_3]
        push 4
        pop rdx
        call memcmp
        test eax, eax
        je ufmod_library_LBB0_52
ufmod_library_LBB0_18:
        cmp r14d, 1084
        jb ufmod_library_LBB0_101
        mov byte[rbx + 19], 31
        mov byte[rbx + 4], 3
        lea r12, [r15 + 1080]
        mov r13b, byte[r15 + 1080]
        mov al, byte[r15 + 1081]
        mov qword[rbp - 48], rax
        mov al, byte[r15 + 1083]
        mov qword[rbp - 56], rax
        lea rdi, [ufmod_library_L_str_4]
        push 4
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        je ufmod_library_LBB0_34
        lea rdi, [ufmod_library_L_str_5]
        push 4
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        je ufmod_library_LBB0_34
        lea rdi, [ufmod_library_L_str_6]
        push 4
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        je ufmod_library_LBB0_34
        lea rdi, [ufmod_library_L_str_7]
        push 4
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        je ufmod_library_LBB0_73
        lea rdi, [ufmod_library_L_str_8]
        push 4
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        je ufmod_library_LBB0_73
        lea rdi, [ufmod_library_L_str_9]
        push 4
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        je ufmod_library_LBB0_73
        lea rdi, [ufmod_library_L_str_10]
        push 4
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        je ufmod_library_LBB0_141
        lea eax, [r13 - 49]
        cmp al, 8
        ja ufmod_library_LBB0_31
        lea rsi, [r15 + 1081]
        lea rdi, [ufmod_library_L_str_11]
        push 3
        pop rdx
        call memcmp
        test eax, eax
        je ufmod_library_LBB0_33
        mov rax, qword[rbp - 48]
        add eax, -48
        cmp al, 9
        ja ufmod_library_LBB0_31
        lea rsi, [r15 + 1082]
        lea rdi, [ufmod_library_L_str_12]
        push 2
        pop rdx
        mov qword[rbp - 64], rsi
        call memcmp
        test eax, eax
        je ufmod_library_LBB0_142
        lea rdi, [ufmod_library_L_str_13]
        push 2
        pop rdx
        mov rsi, qword[rbp - 64]
        call memcmp
        test eax, eax
        je ufmod_library_LBB0_142
ufmod_library_LBB0_31:
        mov r13, qword[rbp - 56]
        lea eax, [r13 - 49]
        cmp al, 8
        ja ufmod_library_LBB0_101
        lea rdi, [ufmod_library_L_str_14]
        push 3
        pop rdx
        mov rsi, r12
        call memcmp
        test eax, eax
        jne ufmod_library_LBB0_101
ufmod_library_LBB0_33:
        add r13b, -48
        mov byte[rbx + 18], r13b
        jmp ufmod_library_LBB0_35
ufmod_library_LBB0_34:
        mov byte[rbx + 18], 4
ufmod_library_LBB0_35:
        xor ecx, ecx
ufmod_library_LBB0_36:
        mov word[rbx + 14], 31
        xor edx, edx
        push 49
        pop rsi
        xor eax, eax
ufmod_library_LBB0_37:
        cmp rsi, 979
        je ufmod_library_LBB0_41
        movzx edi, byte[r15 + rsi - 7]
        movzx r8d, byte[r15 + rsi - 6]
        shl edi, 9
        lea edi, [rdi + 2*r8]
        movzx r8d, word[r15 + rsi - 1]
        rol r8w, 8
        cmp r8w, 2
        jb ufmod_library_LBB0_40
        movzx r8d, r8w
        movzx r9d, byte[r15 + rsi - 2]
        movzx r10d, byte[r15 + rsi - 3]
        shl r10d, 9
        lea r9d, [r10 + 2*r9]
        add r8d, r8d
        mov r10d, edi
        sub r10d, r9d
        cmp r8d, r10d
        cmova r8d, edx
        add r8d, r9d
        cmp edi, r9d
        cmovae edi, r8d
ufmod_library_LBB0_40:
        add eax, edi
        add rsi, 30
        jmp ufmod_library_LBB0_37
ufmod_library_LBB0_41:
        mov dword[rbx + 8], eax
        movzx edx, byte[r15 + 950]
        mov word[rbx + 16], dx
        and word[rbx + 12], 0
        xor esi, esi
        xor edx, edx
ufmod_library_LBB0_42:
        cmp rsi, 128
        je ufmod_library_LBB0_46
        movzx edi, byte[r15 + rsi + 952]
        cmp dx, di
        ja ufmod_library_LBB0_45
        movzx edx, di
        inc edx
        mov word[rbx + 12], dx
ufmod_library_LBB0_45:
        inc rsi
        jmp ufmod_library_LBB0_42
ufmod_library_LBB0_46:
        test cl, cl
        je ufmod_library_LBB0_48
        inc edx
        movzx edx, dx
        shr edx, 1
        mov word[rbx + 12], dx
ufmod_library_LBB0_48:
        movzx ecx, dx
        mov edx, ecx
        shl edx, 6
        shr ecx, 10
        mov byte[rbx + 7], cl
        mov word[rbx + 5], dx
        add eax, 1084
        cmp r14d, eax
        jae ufmod_library_LBB0_95
        jmp ufmod_library_LBB0_101
ufmod_library_LBB0_49:
        movzx eax, byte[r15 + 13]
        shl eax, 8
        or eax, edx
        xor edx, edx
        cmp r14d, 15
        jb ufmod_library_LBB0_60
        mov cl, byte[r15 + 14]
        je ufmod_library_LBB0_61
        movzx edx, byte[r15 + 15]
        shl edx, 8
        jmp ufmod_library_LBB0_61
ufmod_library_LBB0_52:
        mov byte[rbx + 4], 5
        and word[rbx + 16], 0
        movzx edx, word[r15 + 32]
        xor eax, eax
        xor ecx, ecx
ufmod_library_LBB0_53:
        movzx esi, cl
        cmp edx, esi
        jbe ufmod_library_LBB0_68
        mov esi, esi
        add rsi, 96
        cmp esi, r14d
        jae ufmod_library_LBB0_57
        movzx esi, byte[r15 + rsi]
        cmp esi, 254
        je ufmod_library_LBB0_59
        cmp esi, 255
        je ufmod_library_LBB0_68
ufmod_library_LBB0_57:
        cmp ax, 256
        je ufmod_library_LBB0_101
        inc eax
        mov word[rbx + 16], ax
ufmod_library_LBB0_59:
        inc cl
        jmp ufmod_library_LBB0_53
ufmod_library_LBB0_60:
        xor ecx, ecx
ufmod_library_LBB0_61:
        movzx ecx, cl
        or ecx, edx
        shl ecx, 16
        or ecx, eax
        xor eax, eax
        cmp ecx, 16777215
        ja ufmod_library_LBB0_102
        mov word[rbx + 5], cx
        shr ecx, 16
        mov byte[rbx + 7], cl
        mov ecx, 0
        mov edx, 0
        cmp r14d, 17
        jb ufmod_library_LBB0_75
        movzx edx, byte[r15 + 16]
        xor ecx, ecx
        cmp r14d, 17
        jne ufmod_library_LBB0_65
        mov eax, edx
        xor edx, edx
        jmp ufmod_library_LBB0_75
ufmod_library_LBB0_65:
        movzx eax, byte[r15 + 17]
        shl eax, 8
        or eax, edx
        xor edx, edx
        cmp r14d, 19
        jb ufmod_library_LBB0_74
        mov cl, byte[r15 + 18]
        je ufmod_library_LBB0_75
        movzx edx, byte[r15 + 19]
        shl edx, 8
        jmp ufmod_library_LBB0_75
ufmod_library_LBB0_68:
        movzx esi, byte[r15 + 34]
        movzx eax, byte[r15 + 35]
        mov ecx, eax
        shl ecx, 8
        or ecx, esi
        mov word[rbx + 14], cx
        test al, al
        jne ufmod_library_LBB0_101
        movzx ecx, word[r15 + 36]
        mov word[rbx + 12], cx
        xor eax, eax
        cmp cx, 256
        ja ufmod_library_LBB0_102
        mov byte[rbx + 19], sil
        shl ecx, 6
        mov word[rbx + 5], cx
        mov byte[rbx + 7], 0
        push 1
        pop r8
        xor r9d, r9d
        xor edi, edi
ufmod_library_LBB0_71:
        cmp r9, 32
        je ufmod_library_LBB0_103
        mov cl, byte[r15 + r9 + 64]
        mov r10d, r8d
        shl r10d, cl
        cmp cl, 16
        cmovae r10d, eax
        or edi, r10d
        inc r9
        jmp ufmod_library_LBB0_71
ufmod_library_LBB0_73:
        mov byte[rbx + 18], 8
        jmp ufmod_library_LBB0_35
ufmod_library_LBB0_74:
        xor ecx, ecx
ufmod_library_LBB0_75:
        movzx ecx, cl
        or ecx, edx
        shl ecx, 16
        or ecx, eax
        mov dword[rbx + 8], ecx
        cmp r14d, 21
        jb ufmod_library_LBB0_78
        movzx eax, byte[r15 + 20]
        jne ufmod_library_LBB0_80
        mov word[rbx + 12], ax
        jmp ufmod_library_LBB0_83
ufmod_library_LBB0_78:
        and dword[rbx + 12], 0
        cmp r14d, 10
        jne ufmod_library_LBB0_84
        xor eax, eax
        jmp ufmod_library_LBB0_85
ufmod_library_LBB0_80:
        movzx ecx, byte[r15 + 21]
        shl ecx, 8
        movzx eax, ax
        or eax, ecx
        mov word[rbx + 12], ax
        cmp r14d, 23
        jb ufmod_library_LBB0_83
        movzx eax, byte[r15 + 22]
        jne ufmod_library_LBB0_86
        xor ecx, ecx
        jmp ufmod_library_LBB0_87
ufmod_library_LBB0_83:
        xor eax, eax
        jmp ufmod_library_LBB0_88
ufmod_library_LBB0_84:
        movzx eax, byte[r15 + 10]
        cmp r14d, 11
        jne ufmod_library_LBB0_89
ufmod_library_LBB0_85:
        mov word[rbx + 16], ax
        mov byte[rbx + 18], 0
        jmp ufmod_library_LBB0_93
ufmod_library_LBB0_86:
        movzx ecx, byte[r15 + 23]
        shl ecx, 8
ufmod_library_LBB0_87:
        movzx eax, ax
        or eax, ecx
ufmod_library_LBB0_88:
        mov word[rbx + 14], ax
        movzx eax, byte[r15 + 10]
ufmod_library_LBB0_89:
        movzx ecx, byte[r15 + 11]
        shl ecx, 8
        movzx eax, ax
        or eax, ecx
        mov word[rbx + 16], ax
        cmp r14d, 26
        jb ufmod_library_LBB0_91
        mov al, byte[r15 + 25]
        mov byte[rbx + 18], al
        jmp ufmod_library_LBB0_92
ufmod_library_LBB0_91:
        mov byte[rbx + 18], 0
        cmp r14d, 25
        jne ufmod_library_LBB0_93
ufmod_library_LBB0_92:
        mov al, byte[r15 + 24]
        jmp ufmod_library_LBB0_94
ufmod_library_LBB0_93:
        xor eax, eax
ufmod_library_LBB0_94:
        mov byte[rbx + 19], al
ufmod_library_LBB0_95:
        movzx ecx, word[rbx + 12]
        movzx eax, word[rbx + 5]
        movzx edx, byte[rbx + 7]
        shl edx, 16
        or rdx, rax
        movzx eax, byte[rbx + 18]
        imul rdx, rax
        lea rdx, [rdx + 4*rdx]
        lea rdx, [rdx + 4*rcx]
        add rdx, 616
        mov rcx, rdx
        shr rcx, 32
        jne ufmod_library_LBB0_101
        movzx ecx, byte[rbx + 19]
        imul rcx, rcx, 304
        add rcx, rdx
        mov rdx, rcx
        shr rdx, 32
        jne ufmod_library_LBB0_101
        movzx edx, word[rbx + 14]
        shl edx, 4
        add rdx, rcx
        mov rcx, rdx
        shr rcx, 32
        jne ufmod_library_LBB0_101
        mov ecx, dword[rbx + 8]
        lea rcx, [rdx + 2*rcx]
        mov rdx, rcx
        shr rdx, 32
        jne ufmod_library_LBB0_101
        imul rax, rax, 1136
        add rcx, rax
        mov rax, rcx
        shr rax, 32
        jne ufmod_library_LBB0_101
        movzx eax, word[rbx + 16]
        shl eax, 8
        add rax, rcx
        mov rcx, rax
        shr rcx, 32
        setne cl
        cmp eax, 134217729
        setae dl
        or dl, cl
        je ufmod_library_LBB0_140
ufmod_library_LBB0_101:
        xor eax, eax
ufmod_library_LBB0_102:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ufmod_library_LBB0_103:
        mov eax, edi
        shr eax, 1
        and eax, 21845
        sub edi, eax
        mov eax, 13107
        mov ecx, edi
        and ecx, eax
        shr edi, 2
        and edi, eax
        add edi, ecx
        mov eax, edi
        shr eax, 4
        add eax, edi
        and eax, 3855
        mov ecx, eax
        shr ecx, 8
        add ecx, eax
        mov byte[rbx + 18], cl
        and dword[rbx + 8], 0
        add edx, 96
        mov r8d, r14d
        xor r9d, r9d
        mov qword[rbp - 88], r8
ufmod_library_LBB0_104:
        sub rsi, 1
        jb ufmod_library_LBB0_95
        xor eax, eax
        mov ecx, 0
        cmp rdx, r8
        jae ufmod_library_LBB0_107
        movzx ecx, byte[r15 + rdx]
ufmod_library_LBB0_107:
        lea rdi, [rdx + 1]
        cmp rdi, r8
        jae ufmod_library_LBB0_109
        movzx eax, byte[r15 + rdx + 1]
        shl eax, 8
ufmod_library_LBB0_109:
        or eax, ecx
        shl eax, 4
        cmp eax, r14d
        jae ufmod_library_LBB0_139
        cmp byte[r15 + rax], 1
        jne ufmod_library_LBB0_139
        mov dword[rbp - 68], r9d
        mov r9d, eax
        lea rax, [r9 + 16]
        xor ecx, ecx
        mov edi, 0
        cmp eax, r14d
        jae ufmod_library_LBB0_113
        movzx edi, byte[r15 + rax]
ufmod_library_LBB0_113:
        lea rax, [r9 + 17]
        cmp eax, r14d
        jae ufmod_library_LBB0_115
        movzx ecx, byte[r15 + rax]
        shl ecx, 8
ufmod_library_LBB0_115:
        lea rax, [r9 + 18]
        xor r8d, r8d
        mov r10d, 0
        cmp eax, r14d
        jae ufmod_library_LBB0_117
        movzx r10d, byte[r15 + rax]
ufmod_library_LBB0_117:
        lea rax, [r9 + 19]
        cmp eax, r14d
        jae ufmod_library_LBB0_119
        movzx r8d, byte[r15 + rax]
        shl r8d, 8
ufmod_library_LBB0_119:
        lea rax, [r9 + 20]
        xor r13d, r13d
        mov r11d, 0
        cmp eax, r14d
        jae ufmod_library_LBB0_121
        movzx r11d, byte[r15 + rax]
ufmod_library_LBB0_121:
        lea rax, [r9 + 21]
        cmp eax, r14d
        jae ufmod_library_LBB0_123
        movzx r13d, byte[r15 + rax]
        shl r13d, 8
ufmod_library_LBB0_123:
        lea rax, [r9 + 22]
        xor r12d, r12d
        mov dword[rbp - 56], 0
        cmp eax, r14d
        jae ufmod_library_LBB0_125
        movzx eax, byte[r15 + rax]
        mov dword[rbp - 56], eax
ufmod_library_LBB0_125:
        mov dword[rbp - 64], edi
        lea rax, [r9 + 23]
        cmp eax, r14d
        jae ufmod_library_LBB0_127
        movzx r12d, byte[r15 + rax]
        shl r12d, 8
ufmod_library_LBB0_127:
        lea rax, [r9 + 24]
        xor edi, edi
        mov dword[rbp - 48], 0
        cmp eax, r14d
        jae ufmod_library_LBB0_129
        movzx eax, byte[r15 + rax]
        mov dword[rbp - 48], eax
ufmod_library_LBB0_129:
        mov dword[rbp - 72], r11d
        mov dword[rbp - 76], r10d
        lea rax, [r9 + 25]
        cmp eax, r14d
        jae ufmod_library_LBB0_131
        movzx edi, byte[r15 + rax]
        shl edi, 8
ufmod_library_LBB0_131:
        lea r10, [r9 + 26]
        xor r11d, r11d
        mov eax, 0
        cmp r10d, r14d
        jae ufmod_library_LBB0_133
        movzx eax, byte[r15 + r10]
ufmod_library_LBB0_133:
        lea r10, [r9 + 27]
        cmp r10d, r14d
        jae ufmod_library_LBB0_135
        movzx r11d, byte[r15 + r10]
        shl r11d, 8
ufmod_library_LBB0_135:
        add r9, 31
        xor r10d, r10d
        cmp r9d, r14d
        jae ufmod_library_LBB0_137
        movzx r10d, byte[r15 + r9]
ufmod_library_LBB0_137:
        or ecx, dword[rbp - 64]
        or r8d, dword[rbp - 76]
        shl r8d, 16
        or r8d, ecx
        or r13d, dword[rbp - 72]
        or r12d, dword[rbp - 56]
        shl r12d, 16
        or r12d, r13d
        or edi, dword[rbp - 48]
        or r11d, eax
        shl r11d, 16
        or r11d, edi
        mov ecx, r10d
        shr cl, 2
        and cl, 1
        shr r8d, cl
        shr r12d, cl
        shr r11d, cl
        mov eax, r8d
        sub eax, r12d
        setb cl
        mov edi, r11d
        sub edi, r12d
        cmp edi, eax
        cmova r11d, r12d
        test cl, 1
        cmovne r11d, r8d
        test r10b, 1
        cmove r11d, r8d
        cmp r11d, 1048575
        ja ufmod_library_LBB0_101
        mov r9d, dword[rbp - 68]
        add r9d, r11d
        mov dword[rbx + 8], r9d
        mov r8, qword[rbp - 88]
ufmod_library_LBB0_139:
        add rdx, 2
        jmp ufmod_library_LBB0_104
ufmod_library_LBB0_140:
        mov dword[rbx], eax
        mov al, 1
        jmp ufmod_library_LBB0_102
ufmod_library_LBB0_141:
        mov byte[rbx + 18], 8
        mov byte[rbx + 4], 4
        mov cl, 1
        jmp ufmod_library_LBB0_36
ufmod_library_LBB0_142:
        movzx eax, r13b
        imul eax, eax, 10
        add al, byte[rbp - 48]
        add al, -16
        mov byte[rbx + 18], al
        jmp ufmod_library_LBB0_35
xm_prescan_xm0104:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 344
        mov r15d, esi
        lea eax, [r15 - 60]
        cmp eax, 20
        jb ufmod_library_LBB1_1
        mov r12, rdi
        mov r13d, dword[rdi + 60]
        cmp r13d, 20
        setb sil
        cmp r13d, eax
        seta al
        or al, sil
        jne ufmod_library_LBB1_1
        movzx ebx, word[r12 + 64]
        mov word[rdx + 16], bx
        test ebx, ebx
        je ufmod_library_LBB1_1
        lea esi, [r13 - 20]
        xor eax, eax
        cmp esi, ebx
        jb ufmod_library_LBB1_122
        movzx r8d, byte[r12 + 68]
        movzx esi, byte[r12 + 69]
        mov edi, esi
        shl edi, 8
        or edi, r8d
        test di, di
        je ufmod_library_LBB1_122
        test sil, sil
        jne ufmod_library_LBB1_1
        mov byte[rdx + 18], r8b
        movzx eax, word[r12 + 70]
        mov word[rdx + 12], ax
        mov dword[rbp - 56], eax
        cmp ax, 256
        jbe ufmod_library_LBB1_8
ufmod_library_LBB1_1:
        xor eax, eax
ufmod_library_LBB1_122:
        and al, 1
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ufmod_library_LBB1_8:
        cmp byte[r12 + 73], 0
        mov eax, 0
        jne ufmod_library_LBB1_122
        mov dword[rbp - 44], 0
        mov al, byte[r12 + 72]
        movzx eax, al
        mov dword[rbp - 96], eax
        mov byte[rdx + 19], al
        and word[rdx + 14], 0
        and word[rdx + 5], 0
        mov byte[rdx + 7], 0
        mov qword[rbp - 80], rdx
        and dword[rdx + 8], 0
        movzx eax, di
        mov dword[rbp - 60], eax
        lea rsi, [r12 + 80]
        mov edx, 336
        cmp r15d, edx
        cmovb edx, r15d
        add edx, -80
        lea rdi, [rbp - 384]
        mov dword[rbp - 52], ecx
        call memcpy
        mov esi, dword[rbp - 52]
        add r13d, 60
        mov eax, dword[rbp - 56]
        mov ecx, eax
        mov dword[rbp - 48], 0
ufmod_library_LBB1_10:
        sub cx, 1
        jb ufmod_library_LBB1_45
        mov edx, r15d
        sub edx, r13d
        xor eax, eax
        cmp edx, 9
        jb ufmod_library_LBB1_122
        mov word[rbp - 88], cx
        cmp r15d, r13d
        jbe ufmod_library_LBB1_14
        mov eax, r13d
        movzx eax, byte[r12 + rax]
ufmod_library_LBB1_14:
        lea ecx, [r13 + 1]
        xor edi, edi
        mov esi, 0
        cmp ecx, r15d
        jae ufmod_library_LBB1_16
        mov ecx, ecx
        movzx esi, byte[r12 + rcx]
        shl esi, 8
ufmod_library_LBB1_16:
        lea ecx, [r13 + 2]
        cmp ecx, r15d
        jae ufmod_library_LBB1_18
        mov ecx, ecx
        movzx edi, byte[r12 + rcx]
ufmod_library_LBB1_18:
        lea ecx, [r13 + 3]
        xor r14d, r14d
        cmp ecx, r15d
        jae ufmod_library_LBB1_20
        mov ecx, ecx
        movzx r14d, byte[r12 + rcx]
        shl r14d, 8
ufmod_library_LBB1_20:
        lea ecx, [r13 + 5]
        cmp ecx, r15d
        jae ufmod_library_LBB1_21
        mov ecx, ecx
        movzx r8d, byte[r12 + rcx]
        jmp ufmod_library_LBB1_23
ufmod_library_LBB1_21:
        xor r8d, r8d
ufmod_library_LBB1_23:
        lea ecx, [r13 + 6]
        xor r10d, r10d
        mov r9d, 0
        cmp ecx, r15d
        jae ufmod_library_LBB1_25
        mov ecx, ecx
        movzx r9d, byte[r12 + rcx]
        shl r9d, 8
ufmod_library_LBB1_25:
        lea ecx, [r13 + 7]
        cmp ecx, r15d
        jae ufmod_library_LBB1_27
        mov ecx, ecx
        movzx r10d, byte[r12 + rcx]
ufmod_library_LBB1_27:
        lea r11d, [r13 + 8]
        xor ecx, ecx
        cmp r11d, r15d
        jae ufmod_library_LBB1_29
        mov ecx, r11d
        movzx ecx, byte[r12 + rcx]
        shl ecx, 8
ufmod_library_LBB1_29:
        or esi, eax
        or r14d, edi
        shl r14d, 16
        or r14d, esi
        sub edx, r14d
        setb sil
        xor eax, eax
        cmp r14d, 9
        jb ufmod_library_LBB1_122
        test sil, sil
        jne ufmod_library_LBB1_122
        or ecx, r10d
        cmp ecx, edx
        ja ufmod_library_LBB1_122
        movzx edx, r8w
        or edx, r9d
        test ecx, ecx
        je ufmod_library_LBB1_34
        mov eax, edx
        add eax, -257
        cmp ax, -256
        jb ufmod_library_LBB1_1
ufmod_library_LBB1_34:
        mov esi, dword[rbp - 52]
        test sil, sil
        je ufmod_library_LBB1_36
        test ecx, ecx
        je ufmod_library_LBB1_36
        xor eax, eax
        cmp ecx, 1
        jne ufmod_library_LBB1_122
        cmp r14d, 9
        jne ufmod_library_LBB1_122
        lea eax, [r13 + 9]
        lea rdi, [r12 + rax]
        mov esi, r15d
        sub esi, eax
        movzx edx, dx
        mov dword[rbp - 64], edx
        imul edx, dword[rbp - 60]
        call xm_stripped_pattern_bytes
        mov ecx, eax
        cmp eax, 1
        setne al
        test ecx, ecx
        je ufmod_library_LBB1_1
        mov edx, dword[rbp - 48]
        or dl, al
        mov dword[rbp - 48], edx
        mov esi, dword[rbp - 52]
        mov edx, dword[rbp - 64]
        jmp ufmod_library_LBB1_41
ufmod_library_LBB1_36:
        movzx edx, dx
ufmod_library_LBB1_41:
        push 64
        pop rax
        test ecx, ecx
        je ufmod_library_LBB1_43
        mov eax, edx
ufmod_library_LBB1_43:
        cmp eax, 256
        ja ufmod_library_LBB1_1
        mov edi, dword[rbp - 44]
        and edi, 16777215
        add edi, eax
        mov rdx, qword[rbp - 80]
        mov word[rdx + 5], di
        mov dword[rbp - 44], edi
        mov eax, edi
        shr eax, 16
        mov byte[rdx + 7], al
        add r14d, r13d
        add r14d, ecx
        mov r13d, r14d
        movzx ecx, word[rbp - 88]
        jmp ufmod_library_LBB1_10
ufmod_library_LBB1_45:
        cmp bx, 257
        mov rdi, qword[rbp - 80]
        jb ufmod_library_LBB1_47
        mov word[rdi + 16], 256
        mov bx, 256
ufmod_library_LBB1_47:
        movzx eax, bx
        xor ecx, ecx
        mov r8d, dword[rbp - 56]
ufmod_library_LBB1_48:
        cmp rax, rcx
        je ufmod_library_LBB1_51
        movzx edx, byte[rbp + rcx - 384]
        inc rcx
        cmp r8w, dx
        ja ufmod_library_LBB1_48
        mov eax, dword[rbp - 44]
        add eax, 64
        mov word[rdi + 5], ax
        shr eax, 16
        mov byte[rdi + 7], al
        inc r8d
        mov word[rdi + 12], r8w
ufmod_library_LBB1_51:
        xor r9d, r9d
        mov dword[rbp - 68], 0
        xor eax, eax
ufmod_library_LBB1_52:
        mov dword[rbp - 92], eax
        cmp ax, word[rbp - 96]
        je ufmod_library_LBB1_121
        mov ecx, r15d
        sub ecx, r13d
        xor eax, eax
        cmp ecx, 29
        jb ufmod_library_LBB1_122
        cmp r15d, r13d
        jbe ufmod_library_LBB1_56
        mov eax, r13d
        movzx eax, byte[r12 + rax]
ufmod_library_LBB1_56:
        lea edi, [r13 + 1]
        xor esi, esi
        mov edx, 0
        cmp edi, r15d
        jae ufmod_library_LBB1_58
        mov edx, edi
        movzx edx, byte[r12 + rdx]
        shl edx, 8
ufmod_library_LBB1_58:
        lea edi, [r13 + 2]
        cmp edi, r15d
        jae ufmod_library_LBB1_60
        mov esi, edi
        movzx esi, byte[r12 + rsi]
ufmod_library_LBB1_60:
        lea r8d, [r13 + 3]
        xor edi, edi
        mov r10d, 0
        cmp r8d, r15d
        jae ufmod_library_LBB1_62
        mov r8d, r8d
        movzx r10d, byte[r12 + r8]
        shl r10d, 8
ufmod_library_LBB1_62:
        lea r8d, [r13 + 27]
        cmp r8d, r15d
        jae ufmod_library_LBB1_64
        mov edi, r8d
        movzx edi, byte[r12 + rdi]
ufmod_library_LBB1_64:
        lea r8d, [r13 + 28]
        xor r11d, r11d
        cmp r8d, r15d
        jae ufmod_library_LBB1_66
        mov r8d, r8d
        movzx r11d, byte[r12 + r8]
        shl r11d, 8
ufmod_library_LBB1_66:
        or edx, eax
        or r10d, esi
        shl r10d, 16
        or r10d, edx
        xor edx, edx
        or r11d, edi
        setne sil
        xor eax, eax
        cmp r10d, ecx
        ja ufmod_library_LBB1_122
        mov dl, sil
        lea ecx, [4*rdx + 29]
        cmp r10d, ecx
        jb ufmod_library_LBB1_122
        mov ecx, 65535
        mov edx, dword[rbp - 68]
        and edx, ecx
        add edx, r11d
        mov rax, qword[rbp - 80]
        mov word[rax + 14], dx
        mov dword[rbp - 68], edx
        cmp edx, ecx
        ja ufmod_library_LBB1_1
        cmp byte[rbp - 52], 0
        je ufmod_library_LBB1_70
        test r11d, r11d
        je ufmod_library_LBB1_70
        lea ecx, [r13 + 29]
        xor ebx, ebx
        mov eax, 0
        cmp ecx, r15d
        jae ufmod_library_LBB1_74
        mov eax, ecx
        movzx eax, byte[r12 + rax]
ufmod_library_LBB1_74:
        lea ecx, [r13 + 30]
        cmp ecx, r15d
        jae ufmod_library_LBB1_76
        mov ecx, ecx
        movzx ebx, byte[r12 + rcx]
        shl ebx, 8
ufmod_library_LBB1_76:
        lea esi, [r13 + 31]
        xor ecx, ecx
        mov edx, 0
        cmp esi, r15d
        jae ufmod_library_LBB1_78
        mov edx, esi
        movzx edx, byte[r12 + rdx]
ufmod_library_LBB1_78:
        lea esi, [r13 + 32]
        cmp esi, r15d
        jae ufmod_library_LBB1_80
        mov ecx, esi
        movzx ecx, byte[r12 + rcx]
        shl ecx, 8
ufmod_library_LBB1_80:
        or ecx, edx
        or ebx, eax
        shl ecx, 16
        lea eax, [rbx + rcx]
        add eax, -41
        cmp eax, -23
        jb ufmod_library_LBB1_1
        or ebx, ecx
        cmp ebx, 40
        setne al
        mov ecx, dword[rbp - 48]
        or cl, al
        mov dword[rbp - 48], ecx
        jmp ufmod_library_LBB1_82
ufmod_library_LBB1_70:
        push 40
        pop rax
        mov ebx, eax
ufmod_library_LBB1_82:
        add r10d, r13d
        mov ecx, ebx
        imul ecx, r11d
        mov edx, r15d
        sub edx, r10d
        xor eax, eax
        mov qword[rbp - 128], rcx
        mov dword[rbp - 104], edx
        cmp ecx, edx
        ja ufmod_library_LBB1_122
        xor ecx, ecx
        mov dword[rbp - 100], r11d
        mov qword[rbp - 120], rbx
ufmod_library_LBB1_84:
        cmp cx, r11w
        jae ufmod_library_LBB1_120
        mov dword[rbp - 108], ecx
        mov dword[rbp - 112], r9d
        xor r9d, r9d
        mov ecx, 0
        cmp r10d, r15d
        jae ufmod_library_LBB1_87
        mov ecx, r10d
        movzx ecx, byte[r12 + rcx]
ufmod_library_LBB1_87:
        mov qword[rbp - 88], rcx
        lea ecx, [r10 + 1]
        cmp ecx, r15d
        jae ufmod_library_LBB1_89
        mov ecx, ecx
        movzx r9d, byte[r12 + rcx]
        shl r9d, 8
ufmod_library_LBB1_89:
        lea ecx, [r10 + 2]
        xor r14d, r14d
        mov edx, 0
        cmp ecx, r15d
        jae ufmod_library_LBB1_91
        mov ecx, ecx
        movzx edx, byte[r12 + rcx]
ufmod_library_LBB1_91:
        lea ecx, [r10 + 3]
        cmp ecx, r15d
        jae ufmod_library_LBB1_93
        mov ecx, ecx
        movzx r14d, byte[r12 + rcx]
        shl r14d, 8
ufmod_library_LBB1_93:
        lea ecx, [r10 + 4]
        xor edi, edi
        mov esi, 0
        cmp ecx, r15d
        jae ufmod_library_LBB1_95
        mov ecx, ecx
        movzx esi, byte[r12 + rcx]
ufmod_library_LBB1_95:
        lea ecx, [r10 + 5]
        cmp ecx, r15d
        jae ufmod_library_LBB1_97
        mov ecx, ecx
        movzx edi, byte[r12 + rcx]
        shl edi, 8
ufmod_library_LBB1_97:
        lea ecx, [r10 + 6]
        xor ebx, ebx
        mov r8d, 0
        cmp ecx, r15d
        jae ufmod_library_LBB1_99
        mov ecx, ecx
        movzx r8d, byte[r12 + rcx]
ufmod_library_LBB1_99:
        mov dword[rbp - 56], esi
        lea ecx, [r10 + 7]
        cmp ecx, r15d
        jae ufmod_library_LBB1_101
        mov ecx, ecx
        movzx ebx, byte[r12 + rcx]
        shl ebx, 8
ufmod_library_LBB1_101:
        lea ecx, [r10 + 8]
        xor esi, esi
        mov r13d, 0
        cmp ecx, r15d
        jae ufmod_library_LBB1_103
        mov ecx, ecx
        movzx r13d, byte[r12 + rcx]
ufmod_library_LBB1_103:
        lea ecx, [r10 + 9]
        cmp ecx, r15d
        jae ufmod_library_LBB1_105
        mov ecx, ecx
        movzx esi, byte[r12 + rcx]
        shl esi, 8
ufmod_library_LBB1_105:
        lea ecx, [r10 + 10]
        xor r11d, r11d
        mov dword[rbp - 44], 0
        cmp ecx, r15d
        jae ufmod_library_LBB1_107
        mov ecx, ecx
        movzx ecx, byte[r12 + rcx]
        mov dword[rbp - 44], ecx
ufmod_library_LBB1_107:
        mov dword[rbp - 60], r13d
        lea ecx, [r10 + 11]
        cmp ecx, r15d
        jae ufmod_library_LBB1_109
        mov ecx, ecx
        movzx r11d, byte[r12 + rcx]
        shl r11d, 8
ufmod_library_LBB1_109:
        mov dword[rbp - 64], r8d
        lea ecx, [r10 + 14]
        xor r13d, r13d
        cmp ecx, r15d
        jae ufmod_library_LBB1_111
        mov ecx, ecx
        movzx r13d, byte[r12 + rcx]
ufmod_library_LBB1_111:
        mov r8d, edx
        lea ecx, [r10 + 17]
        cmp ecx, r15d
        jae ufmod_library_LBB1_112
        mov edx, ecx
        mov ecx, r13d
        and ecx, 16
        cmp byte[r12 + rdx], -83
        sete dl
        jne ufmod_library_LBB1_115
        test ecx, ecx
        jne ufmod_library_LBB1_1
        jmp ufmod_library_LBB1_115
ufmod_library_LBB1_112:
        mov ecx, r13d
        and ecx, 16
        xor edx, edx
ufmod_library_LBB1_115:
        or r14d, r8d
        shl r14d, 16
        or r9d, r14d
        mov r8, qword[rbp - 88]
        or r9d, r8d
        mov r14d, r9d
        shr r14d, 1
        and r8d, 1
        add r8d, r14d
        add r8d, 16
        test dl, 1
        cmove r8d, r9d
        mov rdx, qword[rbp - 128]
        add edx, eax
        mov r14d, dword[rbp - 104]
        sub r14d, edx
        cmp r8d, r14d
        ja ufmod_library_LBB1_1
        or edi, dword[rbp - 56]
        or ebx, dword[rbp - 64]
        shl ebx, 16
        or ebx, edi
        or esi, dword[rbp - 60]
        or r11d, dword[rbp - 44]
        shl r11d, 16
        or r11d, esi
        mov esi, r9d
        sub esi, ebx
        mov edx, 0
        cmp r11d, esi
        ja ufmod_library_LBB1_118
        mov edx, r11d
ufmod_library_LBB1_118:
        add edx, ebx
        cmp r9d, ebx
        cmovb edx, r9d
        test r13b, 3
        cmove edx, r9d
        shr ecx, 4
        shr edx, cl
        xor ecx, ecx
        test r13b, 2
        sete cl
        shl ecx, 19
        or ecx, 524287
        cmp edx, ecx
        mov rcx, qword[rbp - 80]
        ja ufmod_library_LBB1_1
        mov r9d, dword[rbp - 112]
        add r9d, edx
        mov dword[rcx + 8], r9d
        add r8d, eax
        mov rbx, qword[rbp - 120]
        add r10d, ebx
        mov ecx, dword[rbp - 108]
        inc ecx
        mov eax, r8d
        mov r11d, dword[rbp - 100]
        jmp ufmod_library_LBB1_84
ufmod_library_LBB1_120:
        add r10d, eax
        mov eax, dword[rbp - 92]
        inc eax
        mov r13d, r10d
        mov esi, dword[rbp - 52]
        jmp ufmod_library_LBB1_52
ufmod_library_LBB1_121:
        xor sil, 1
        or sil, byte[rbp - 48]
        mov eax, esi
        jmp ufmod_library_LBB1_122
        align 16
ufmod_library_LCPI2_0:
        db 16 dup 16
        align 4
ufmod_library_LCPI2_1:
        dd 0x4602ac00
ufmod_library_LCPI2_2:
        dd 0x43400000
ufmod_library_LCPI2_3:
        dd 0x47000000
xm_create_context:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2872
        mov qword[rbp - 48], rdx
        mov r12, rdi
        test r12b, 7
        jne ufmod_library_LBB2_898
        mov r15d, ecx
        mov r14, rsi
        mov r13d, dword[rsi]
        mov rdi, r12
        xor esi, esi
        mov rdx, r13
        call memset
        lea rax, [r12 + 616]
        mov qword[r12 + 40], rax
        movzx edx, byte[r14 + 18]
        imul r10, rdx, 1136
        lea rcx, [r12 + r10]
        add rcx, 616
        mov qword[r12 + 16], rcx
        movzx eax, byte[r14 + 19]
        mov qword[rbp - 216], rax
        imul rbx, rax, 304
        add rcx, rbx
        mov qword[r12 + 24], rcx
        movzx eax, word[r14 + 14]
        mov word[rbp - 84], ax
        movzx eax, ax
        mov dword[rbp - 104], eax
        mov r11d, eax
        shl r11d, 4
        mov qword[rbp - 280], rcx
        lea r8, [rcx + r11]
        test r8b, 1
        jne ufmod_library_LBB2_898
        mov qword[r12], r8
        movzx eax, word[r14 + 12]
        mov word[rbp - 82], ax
        movzx eax, ax
        mov qword[rbp - 96], rax
        lea eax, [4*rax]
        add r8, rax
        mov qword[r12 + 32], r8
        mov edi, dword[r14 + 8]
        lea r9, [r8 + 2*rdi]
        mov qword[r12 + 8], r9
        movzx ecx, word[r14 + 5]
        movzx esi, byte[r14 + 7]
        shl esi, 16
        or rsi, rcx
        mov qword[rbp - 232], rdx
        lea rcx, [rdx + 4*rdx]
        mov qword[rbp - 264], rcx
        mov qword[rbp - 224], rsi
        imul rcx, rsi
        lea rdx, [r9 + rcx]
        mov qword[rbp - 56], r12
        mov qword[r12 + 48], rdx
        movzx edx, word[r14 + 16]
        mov qword[rbp - 64], r10
        add rbx, r10
        mov qword[rbp - 80], r11
        add rax, r11
        add rax, rbx
        mov qword[rbp - 272], rdi
        lea rax, [rax + 2*rdi]
        add rax, rcx
        mov dword[rbp - 124], edx
        mov ecx, edx
        shl ecx, 8
        add rax, rcx
        add rax, 616
        cmp rax, r13
        jne ufmod_library_LBB2_898
        mov r12b, byte[r14 + 4]
        movzx eax, r12b
        lea ecx, [rax - 1]
        cmp ecx, 2
        mov qword[rbp - 256], r13
        jb ufmod_library_LBB2_225
        cmp eax, 5
        je ufmod_library_LBB2_557
        cmp eax, 3
        je ufmod_library_LBB2_850
        cmp eax, 4
        je ufmod_library_LBB2_549
        test eax, eax
        jne ufmod_library_LBB2_898
        mov dword[rbp - 68], 0
        test r15d, r15d
        je ufmod_library_LBB2_9
        mov rcx, qword[rbp - 48]
        movzx edi, byte[rcx]
        shl edi, 3
        cmp r15d, 33
        jb ufmod_library_LBB2_21
        movzx eax, byte[rcx + 32]
        mov dword[rbp - 120], 0
        cmp r15d, 33
        jne ufmod_library_LBB2_13
        xor r10d, r10d
        jmp ufmod_library_LBB2_14
ufmod_library_LBB2_225:
        cmp r15d, 61
        jb ufmod_library_LBB2_226
        mov rsi, qword[rbp - 48]
        mov al, byte[rsi + 60]
        mov r9, qword[rbp - 56]
        jne ufmod_library_LBB2_229
        xor edx, edx
        xor ecx, ecx
        xor r14d, r14d
        jmp ufmod_library_LBB2_233
ufmod_library_LBB2_549:
        mov r12, qword[rbp - 56]
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        mov edx, r15d
        mov rcx, r14
        call xm_load_mod
        cmp byte[r12 + 70], 8
        jne ufmod_library_LBB2_898
        xor edx, edx
        lea rax, [rbp - 2912]
ufmod_library_LBB2_551:
        movzx ecx, dl
        cmp word[r12 + 66], cx
        jbe ufmod_library_LBB2_851
        mov rsi, qword[r12]
        cmp word[rsi + 4*rcx + 2], 64
        jne ufmod_library_LBB2_898
        movzx ecx, word[rsi + 4*rcx]
        imul rdi, rcx, 40
        add rdi, qword[r12 + 8]
        xor ecx, ecx
ufmod_library_LBB2_554:
        cmp rcx, 1280
        je ufmod_library_LBB2_555
        mov esi, dword[rdi + rcx + 16]
        mov dword[rbp + 2*rcx - 2896], esi
        movups xmm0, dqword[rdi + rcx]
        movups dqword[rbp + 2*rcx - 2912], xmm0
        movups xmm0, dqword[rdi + rcx + 1280]
        movups dqword[rbp + 2*rcx - 2892], xmm0
        mov esi, dword[rdi + rcx + 1296]
        mov dword[rbp + 2*rcx - 2876], esi
        add rcx, 20
        jmp ufmod_library_LBB2_554
ufmod_library_LBB2_555:
        mov ecx, 2560
        mov rsi, rax
        rep movsb
        inc dl
        jmp ufmod_library_LBB2_551
ufmod_library_LBB2_226:
        xor edx, edx
        xor ecx, ecx
        xor eax, eax
        xor r14d, r14d
        xor ebx, ebx
        xor esi, esi
        mov r9, qword[rbp - 56]
        jmp ufmod_library_LBB2_239
ufmod_library_LBB2_557:
        xor eax, eax
        cmp r15d, 41
        jb ufmod_library_LBB2_558
        mov rdx, qword[rbp - 48]
        mov cl, byte[rdx + 40]
        mov r12, qword[rbp - 56]
        mov ebx, dword[rbp - 124]
        je ufmod_library_LBB2_561
        movzx eax, byte[rdx + 41]
        shl eax, 8
        jmp ufmod_library_LBB2_561
ufmod_library_LBB2_850:
        mov r12, qword[rbp - 56]
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        mov edx, r15d
        mov rcx, r14
        call xm_load_mod
ufmod_library_LBB2_851:
        mov rax, qword[rbp - 232]
        cmp byte[r12 + 70], al
        jne ufmod_library_LBB2_898
        mov ebx, dword[rbp - 124]
        cmp word[r12 + 64], bx
        mov r14, qword[rbp - 224]
        jne ufmod_library_LBB2_898
        movzx eax, word[rbp - 82]
        cmp word[r12 + 66], ax
        jne ufmod_library_LBB2_898
        cmp dword[r12 + 60], r14d
        jne ufmod_library_LBB2_898
        mov rax, qword[rbp - 216]
        cmp byte[r12 + 71], al
        jne ufmod_library_LBB2_898
        movzx eax, word[rbp - 84]
        cmp word[r12 + 68], ax
        jne ufmod_library_LBB2_898
        mov rax, qword[rbp - 272]
        cmp dword[r12 + 56], eax
        jne ufmod_library_LBB2_898
        mov rdi, r12
        call xm_dump_size
        cmp eax, dword[rbp - 256]
        jne ufmod_library_LBB2_898
        mov rax, qword[r12 + 8]
        mov ecx, r14d
        mov rdx, rax
        mov r10, qword[rbp - 264]
ufmod_library_LBB2_860:
        sub ecx, 1
        jb ufmod_library_LBB2_861
        xor esi, esi
        mov rdi, r10
        xor r8d, r8d
ufmod_library_LBB2_872:
        test rdi, rdi
        je ufmod_library_LBB2_873
        movzx r9d, byte[rdx + rdi - 2]
        cmp r9d, 15
        je ufmod_library_LBB2_878
        cmp r9d, 14
        jne ufmod_library_LBB2_881
        test sil, 1
        jne ufmod_library_LBB2_880
        mov sil, 1
        jmp ufmod_library_LBB2_881
ufmod_library_LBB2_878:
        test r8b, 1
        je ufmod_library_LBB2_879
ufmod_library_LBB2_880:
        and word[rdx + rdi - 2], 0
        jmp ufmod_library_LBB2_881
ufmod_library_LBB2_879:
        mov r8b, 1
ufmod_library_LBB2_881:
        add rdi, -5
        jmp ufmod_library_LBB2_872
ufmod_library_LBB2_873:
        add rdx, r10
        jmp ufmod_library_LBB2_860
ufmod_library_LBB2_861:
        mov rdx, qword[rbp - 232]
        imul edx, r14d
        add rax, 4
ufmod_library_LBB2_862:
        sub edx, 1
        jb ufmod_library_LBB2_897
        movzx ecx, byte[rax - 1]
        cmp ecx, 45
        je ufmod_library_LBB2_889
        cmp ecx, 12
        je ufmod_library_LBB2_882
        cmp ecx, 16
        je ufmod_library_LBB2_882
        cmp ecx, 41
        je ufmod_library_LBB2_894
        cmp ecx, 44
        je ufmod_library_LBB2_887
        cmp ecx, 11
        jne ufmod_library_LBB2_884
        movzx ecx, byte[rax]
        cmp bx, cx
        ja ufmod_library_LBB2_891
        mov byte[rax], 0
        jmp ufmod_library_LBB2_891
ufmod_library_LBB2_882:
        cmp byte[rax], 65
        jb ufmod_library_LBB2_884
        mov byte[rax], 64
ufmod_library_LBB2_884:
        and cl, -2
        cmp cl, 14
        jne ufmod_library_LBB2_891
        cmp byte[rax], 0
        jne ufmod_library_LBB2_891
        mov byte[rax - 1], 11
        mov cl, byte[r12 + 328]
        mov byte[rax], cl
        jmp ufmod_library_LBB2_891
ufmod_library_LBB2_887:
        cmp byte[rax], 0
        jne ufmod_library_LBB2_891
        mov byte[rax - 1], 12
        jmp ufmod_library_LBB2_891
ufmod_library_LBB2_894:
        cmp byte[rax], 0
        jne ufmod_library_LBB2_891
        cmp byte[rax - 4], 0
        jne ufmod_library_LBB2_890
        mov byte[rax - 4], 97
        jmp ufmod_library_LBB2_890
ufmod_library_LBB2_889:
        cmp byte[rax], 0
        jne ufmod_library_LBB2_891
ufmod_library_LBB2_890:
        mov byte[rax - 1], 0
ufmod_library_LBB2_891:
        cmp byte[rax - 2], -96
        jne ufmod_library_LBB2_893
        mov byte[rax - 2], 0
ufmod_library_LBB2_893:
        add rax, 5
        jmp ufmod_library_LBB2_862
ufmod_library_LBB2_897:
        mov rdi, r12
        call xm_reset_context
        mov rax, r12
        add rsp, 2872
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ufmod_library_LBB2_229:
        movzx r14d, byte[rsi + 61]
        shl r14d, 8
        cmp r15d, 63
        jb ufmod_library_LBB2_230
        mov cl, byte[rsi + 62]
        jne ufmod_library_LBB2_234
        xor edx, edx
        jmp ufmod_library_LBB2_233
ufmod_library_LBB2_558:
        xor ecx, ecx
        mov r12, qword[rbp - 56]
        mov ebx, dword[rbp - 124]
ufmod_library_LBB2_561:
        movzx ecx, cl
        mov rdx, qword[rbp - 216]
        mov byte[r12 + 71], dl
        movzx edx, word[rbp - 84]
        mov word[r12 + 68], dx
        movzx edx, word[rbp - 82]
        mov word[r12 + 66], dx
        mov rdx, qword[rbp - 224]
        mov dword[r12 + 60], edx
        cmp r15d, 39
        jb ufmod_library_LBB2_562
        mov rdx, qword[rbp - 48]
        mov dl, byte[rdx + 38]
        and dl, 64
        shr dl, 6
        jmp ufmod_library_LBB2_564
ufmod_library_LBB2_562:
        xor edx, edx
ufmod_library_LBB2_564:
        or eax, ecx
        cmp eax, 4864
        sete al
        or al, dl
        mov byte[r12 + 590], al
        mov byte[r12 + 589], 1
        cmp r15d, 48
        jbe ufmod_library_LBB2_565
        mov rax, qword[rbp - 48]
        mov al, byte[rax + 48]
        movzx eax, al
        cmp al, 64
        push 64
        pop rcx
        cmovae eax, ecx
        mov byte[r12 + 332], al
        cmp r15d, 49
        je ufmod_library_LBB2_567
        mov rax, qword[rbp - 48]
        movzx ecx, byte[rax + 49]
        lea rax, [r12 + 330]
        mov byte[r12 + 330], cl
        cmp ecx, 255
        je ufmod_library_LBB2_570
        test ecx, ecx
        je ufmod_library_LBB2_570
        jmp ufmod_library_LBB2_571
ufmod_library_LBB2_565:
        mov byte[r12 + 332], 0
ufmod_library_LBB2_567:
        lea rax, [r12 + 330]
ufmod_library_LBB2_570:
        mov byte[rax], 6
ufmod_library_LBB2_571:
        cmp r15d, 50
        jbe ufmod_library_LBB2_572
        mov rax, qword[rbp - 48]
        mov cl, byte[rax + 50]
        lea rax, [r12 + 331]
        cmp cl, 32
        jbe ufmod_library_LBB2_574
        jmp ufmod_library_LBB2_575
ufmod_library_LBB2_572:
        lea rax, [r12 + 331]
ufmod_library_LBB2_574:
        mov cl, 125
ufmod_library_LBB2_575:
        mov byte[rax], cl
        movaps xmm0, dqword[ufmod_library_LCPI2_0]
        movaps dqword[rbp - 208], xmm0
        mov rax, qword[rbp - 48]
        lea rsi, [rax + 64]
        cmp r15d, 95
        mov qword[rbp - 248], r8
        jbe ufmod_library_LBB2_577
        push 32
        pop rdx
        jmp ufmod_library_LBB2_578
ufmod_library_LBB2_577:
        xor eax, eax
        mov edx, r15d
        sub edx, 64
        cmovb edx, eax
ufmod_library_LBB2_578:
        lea rdi, [rbp - 320]
        call memcpy
        xor ecx, ecx
        xor eax, eax
        mov r11, qword[rbp - 48]
ufmod_library_LBB2_579:
        cmp rcx, 32
        je ufmod_library_LBB2_580
        movzx edx, byte[rbp + rcx - 320]
        cmp rdx, 15
        ja ufmod_library_LBB2_585
        cmp byte[rbp + rdx - 208], 16
        jb ufmod_library_LBB2_585
        mov byte[rbp + rdx - 208], al
        inc al
ufmod_library_LBB2_585:
        inc rcx
        jmp ufmod_library_LBB2_579
ufmod_library_LBB2_580:
        mov byte[r12 + 70], al
        mov word[r12 + 64], bx
        cmp r15d, 32
        jbe ufmod_library_LBB2_581
        movzx r14d, byte[r11 + 32]
        cmp r15d, 33
        je ufmod_library_LBB2_589
        movzx ecx, byte[r11 + 33]
        shl ecx, 8
        movzx r14d, r14w
        or r14d, ecx
        cmp r15d, 52
        jb ufmod_library_LBB2_589
        cmp byte[r11 + 51], 0
        jns ufmod_library_LBB2_589
        push 51
        pop r13
        cmp r15d, 54
        jb ufmod_library_LBB2_599
        cmp byte[r11 + 53], -4
        jne ufmod_library_LBB2_599
        mov rax, qword[rbp - 56]
        lea rbx, [rax + 333]
        mov rcx, qword[rbp - 96]
        add ecx, dword[rbp - 104]
        lea eax, [r14 + 2*rcx]
        lea rsi, [rax + r11]
        add rsi, 96
        lea eax, [r14 + 2*rcx]
        add eax, 128
        cmp eax, r15d
        jbe ufmod_library_LBB2_604
        lea eax, [r14 + 2*rcx]
        add eax, 96
        mov edx, r15d
        sub edx, eax
        ja ufmod_library_LBB2_607
        xor edx, edx
        jmp ufmod_library_LBB2_607
ufmod_library_LBB2_581:
        xor r14d, r14d
ufmod_library_LBB2_589:
        lea rdi, [r12 + 333]
        movzx edx, al
        mov esi, 128
        call memset
ufmod_library_LBB2_590:
        mov r11, qword[rbp - 48]
ufmod_library_LBB2_591:
        movzx r14d, r14w
        xor eax, eax
        xor ecx, ecx
ufmod_library_LBB2_592:
        movzx edx, al
        cmp edx, r14d
        jae ufmod_library_LBB2_617
        mov esi, edx
        add rsi, 96
        movzx edx, cl
        cmp esi, r15d
        jae ufmod_library_LBB2_594
        movzx esi, byte[r11 + rsi]
        cmp esi, 254
        je ufmod_library_LBB2_596
        cmp esi, 255
        je ufmod_library_LBB2_615
        jmp ufmod_library_LBB2_595
ufmod_library_LBB2_594:
        xor esi, esi
ufmod_library_LBB2_595:
        lea ecx, [rdx + 1]
        mov byte[r12 + rdx + 72], sil
ufmod_library_LBB2_596:
        inc al
        jmp ufmod_library_LBB2_592
ufmod_library_LBB2_617:
        add r14d, 96
        xor ecx, ecx
        cmp r15d, 43
        jb ufmod_library_LBB2_618
        movzx eax, byte[r11 + 42]
        mov rdx, qword[rbp - 64]
        jne ufmod_library_LBB2_620
        jmp ufmod_library_LBB2_621
ufmod_library_LBB2_618:
        xor eax, eax
        mov rdx, qword[rbp - 64]
        jmp ufmod_library_LBB2_621
ufmod_library_LBB2_9:
        xor eax, eax
        xor edi, edi
        jmp ufmod_library_LBB2_25
ufmod_library_LBB2_21:
        xor eax, eax
        cmp r15d, 10
        jbe ufmod_library_LBB2_25
        mov rcx, qword[rbp - 48]
        movzx ecx, byte[rcx + 10]
        cmp r15d, 11
        jne ufmod_library_LBB2_23
        mov eax, ecx
ufmod_library_LBB2_25:
        mov r8, qword[rbp - 56]
        mov dword[rbp - 136], eax
        mov word[r8 + 64], ax
        xor ecx, ecx
        xor eax, eax
        xor r10d, r10d
        mov dword[rbp - 120], 0
        xor edx, edx
        xor esi, esi
        jmp ufmod_library_LBB2_33
ufmod_library_LBB2_230:
        xor edx, edx
        xor ecx, ecx
ufmod_library_LBB2_233:
        xor ebx, ebx
ufmod_library_LBB2_237:
        xor esi, esi
ufmod_library_LBB2_239:
        movzx edx, dl
        or esi, edx
        cmp si, 256
        mov edx, 256
        cmovb edx, esi
        mov word[r9 + 64], dx
        xor esi, esi
        cmp r15d, 67
        jb ufmod_library_LBB2_240
        mov r8, qword[rbp - 48]
        mov dil, byte[r8 + 66]
        je ufmod_library_LBB2_242
        movzx r8d, byte[r8 + 67]
        shl r8d, 8
        jmp ufmod_library_LBB2_244
ufmod_library_LBB2_240:
        xor edi, edi
ufmod_library_LBB2_242:
        xor r8d, r8d
ufmod_library_LBB2_244:
        movzx edi, dil
        or r8d, edi
        cmp r8w, dx
        cmovb esi, edi
        mov byte[r9 + 328], sil
        cmp r15d, 68
        jbe ufmod_library_LBB2_245
        mov rsi, qword[rbp - 48]
        mov r13b, byte[rsi + 68]
        mov byte[r9 + 70], r13b
        cmp r15d, 71
        jb ufmod_library_LBB2_247
        mov dl, byte[rsi + 70]
        je ufmod_library_LBB2_249
        movzx r8d, byte[rsi + 71]
        shl r8d, 8
        jmp ufmod_library_LBB2_251
ufmod_library_LBB2_245:
        mov byte[r9 + 70], 0
        xor r13d, r13d
        xor edx, edx
        xor r8d, r8d
        jmp ufmod_library_LBB2_252
ufmod_library_LBB2_247:
        xor edx, edx
ufmod_library_LBB2_249:
        xor r8d, r8d
ufmod_library_LBB2_251:
        mov r9, qword[rbp - 56]
ufmod_library_LBB2_252:
        movzx edx, dl
        or r8d, edx
        mov word[r9 + 66], r8w
        cmp r8w, 257
        jae ufmod_library_LBB2_898
        cmp r15d, 72
        jbe ufmod_library_LBB2_254
        mov rsi, qword[rbp - 48]
        mov dl, byte[rsi + 72]
        mov rdi, qword[rbp - 56]
        mov byte[rdi + 71], dl
        cmp r15d, 74
        mov dword[rbp - 112], edx
        jbe ufmod_library_LBB2_256
        mov dl, byte[rsi + 74]
        not dl
        and dl, 1
        mov byte[rdi + 589], dl
        cmp r15d, 77
        jb ufmod_library_LBB2_258
        mov dl, byte[rsi + 76]
        je ufmod_library_LBB2_260
        movzx esi, byte[rsi + 77]
        shl esi, 8
        jmp ufmod_library_LBB2_262
ufmod_library_LBB2_254:
        mov rdi, qword[rbp - 56]
        mov byte[rdi + 71], 0
        mov dword[rbp - 112], 0
ufmod_library_LBB2_256:
        mov byte[rdi + 589], 1
        xor edx, edx
        xor esi, esi
        jmp ufmod_library_LBB2_263
ufmod_library_LBB2_258:
        xor edx, edx
ufmod_library_LBB2_260:
        xor esi, esi
ufmod_library_LBB2_262:
        mov rdi, qword[rbp - 56]
ufmod_library_LBB2_263:
        movzx edx, dl
        or esi, edx
        cmp si, 31
        push 31
        pop rdx
        cmovb edx, esi
        mov byte[rdi + 330], dl
        cmp r15d, 79
        mov byte[rbp - 68], r12b
        mov dword[rbp - 64], r8d
        jb ufmod_library_LBB2_264
        mov r9, r14
        mov rdi, qword[rbp - 48]
        mov dl, byte[rdi + 78]
        mov r12, rbx
        je ufmod_library_LBB2_266
        xor esi, esi
        cmp sil, byte[rdi + 79]
        sbb esi, esi
        or sil, dl
        mov rdx, qword[rbp - 56]
        mov byte[rdx + 331], sil
        mov byte[rdx + 332], 64
        mov edx, 256
        cmp r15d, 335
        jbe ufmod_library_LBB2_268
        jmp ufmod_library_LBB2_269
ufmod_library_LBB2_264:
        mov r12, rbx
        mov r9, r14
        xor edx, edx
ufmod_library_LBB2_266:
        mov rsi, qword[rbp - 56]
        mov byte[rsi + 331], dl
        mov byte[rsi + 332], 64
        mov rdi, qword[rbp - 48]
ufmod_library_LBB2_268:
        xor esi, esi
        mov edx, r15d
        sub edx, 80
        cmovb edx, esi
ufmod_library_LBB2_269:
        movzx eax, al
        mov rbx, r9
        or ebx, eax
        movzx eax, cl
        or r12d, eax
        lea rsi, [rdi + 80]
        mov r14, qword[rbp - 56]
        lea rdi, [r14 + 72]
        shl r12d, 16
        call memcpy
        add ebx, r12d
        add ebx, 60
        lea rdi, [r14 + 333]
        movzx edx, r13b
        mov esi, 128
        call memset
        mov r11, qword[rbp - 48]
        xor r13d, r13d
        mov r8d, dword[rbp - 64]
        mov dword[rbp - 180], r15d
ufmod_library_LBB2_270:
        movzx eax, r8w
        cmp r13, rax
        jae ufmod_library_LBB2_271
        lea ecx, [rbx + 7]
        xor r10d, r10d
        mov r9d, 0
        cmp ecx, r15d
        mov r11, qword[rbp - 56]
        jae ufmod_library_LBB2_296
        mov eax, ecx
        mov rcx, qword[rbp - 48]
        movzx r9d, byte[rcx + rax]
ufmod_library_LBB2_296:
        lea ecx, [rbx + 8]
        cmp ecx, r15d
        jae ufmod_library_LBB2_298
        mov ecx, ecx
        mov rdx, qword[rbp - 48]
        movzx r10d, byte[rdx + rcx]
        shl r10d, 8
ufmod_library_LBB2_298:
        lea ecx, [rbx + 5]
        cmp ecx, r15d
        jae ufmod_library_LBB2_299
        mov ecx, ecx
        mov rdx, qword[rbp - 48]
        movzx edx, byte[rdx + rcx]
        jmp ufmod_library_LBB2_301
ufmod_library_LBB2_299:
        xor edx, edx
ufmod_library_LBB2_301:
        lea ecx, [rbx + 6]
        cmp ecx, r15d
        jae ufmod_library_LBB2_302
        mov ecx, ecx
        mov rsi, qword[rbp - 48]
        movzx edi, byte[rsi + rcx]
        shl edi, 8
        jmp ufmod_library_LBB2_304
ufmod_library_LBB2_302:
        xor edi, edi
ufmod_library_LBB2_304:
        mov rcx, qword[r11]
        movzx esi, dx
        or esi, edi
        mov word[rcx + 4*r13 + 2], si
        cmp si, 257
        jae ufmod_library_LBB2_898
        mov edx, dword[r11 + 60]
        cmp edx, 65536
        jae ufmod_library_LBB2_898
        mov eax, r8d
        mov dword[rbp - 64], r9d
        mov word[rcx + 4*r13], dx
        movzx esi, si
        mov qword[rbp - 104], rsi
        lea edi, [rdx + rsi]
        mov dword[r11 + 60], edi
        xor edi, edi
        mov r8d, 0
        cmp ebx, r15d
        jae ufmod_library_LBB2_308
        mov r8d, ebx
        mov r9, qword[rbp - 48]
        movzx r8d, byte[r9 + r8]
ufmod_library_LBB2_308:
        mov rsi, r10
        movzx r10d, byte[r11 + 70]
        mov r9d, edx
        mov qword[rbp - 80], r10
        imul r9d, r10d
        lea r14, [r9 + 4*r9]
        add r14, qword[r11 + 8]
        lea r9d, [rbx + 1]
        cmp r9d, r15d
        jae ufmod_library_LBB2_310
        mov edi, r9d
        mov r9, qword[rbp - 48]
        movzx edi, byte[r9 + rdi]
        shl edi, 8
ufmod_library_LBB2_310:
        lea r10d, [rbx + 2]
        xor r12d, r12d
        mov r9d, 0
        cmp r10d, r15d
        jae ufmod_library_LBB2_312
        mov r9d, r10d
        mov r10, qword[rbp - 48]
        movzx r9d, byte[r10 + r9]
ufmod_library_LBB2_312:
        lea r10d, [rbx + 3]
        cmp r10d, r15d
        jae ufmod_library_LBB2_314
        mov r10d, r10d
        mov r12, qword[rbp - 48]
        movzx r12d, byte[r12 + r10]
        shl r12d, 8
ufmod_library_LBB2_314:
        or r12d, r9d
        mov r9, rsi
        or r9d, dword[rbp - 64]
        or edi, r8d
        shl r12d, 16
        or r12d, edi
        add r12d, ebx
        test r9d, r9d
        je ufmod_library_LBB2_315
        mov qword[rbp - 96], r13
        mov rbx, qword[rbp - 80]
        imul ebx, dword[rbp - 104]
        cmp byte[rbp - 68], 2
        jne ufmod_library_LBB2_318
        mov edi, r12d
        add rdi, qword[rbp - 48]
        mov esi, r15d
        sub esi, r12d
        mov edx, ebx
        call xm_stripped_pattern_bytes
        mov r9d, eax
ufmod_library_LBB2_318:
        lea rdx, [rbx + 4*rbx]
        add rdx, r14
        lea ebx, [r9 + r12]
        lea eax, [r12 + 1]
        mov qword[rbp - 80], rax
        xor esi, esi
        mov r11, qword[rbp - 48]
ufmod_library_LBB2_319:
        cmp esi, r9d
        jae ufmod_library_LBB2_394
        cmp r14, rdx
        jae ufmod_library_LBB2_394
        lea ecx, [rsi + r12]
        cmp ecx, ebx
        jae ufmod_library_LBB2_322
        mov eax, ecx
        mov al, byte[r11 + rax]
        test al, al
        jns ufmod_library_LBB2_323
        test al, 1
        jne ufmod_library_LBB2_328
        inc esi
        jmp ufmod_library_LBB2_332
ufmod_library_LBB2_322:
        xor eax, eax
ufmod_library_LBB2_323:
        mov byte[r14], al
        lea eax, [rcx + 1]
        cmp eax, ebx
        jae ufmod_library_LBB2_324
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ufmod_library_LBB2_353
ufmod_library_LBB2_324:
        xor eax, eax
ufmod_library_LBB2_353:
        mov byte[r14 + 1], al
        lea eax, [rcx + 2]
        cmp eax, ebx
        jae ufmod_library_LBB2_354
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ufmod_library_LBB2_356
ufmod_library_LBB2_354:
        xor eax, eax
ufmod_library_LBB2_356:
        mov byte[r14 + 2], al
        lea eax, [rcx + 3]
        cmp eax, ebx
        jae ufmod_library_LBB2_357
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ufmod_library_LBB2_359
ufmod_library_LBB2_357:
        xor eax, eax
ufmod_library_LBB2_359:
        mov byte[r14 + 3], al
        add ecx, 4
        cmp ecx, ebx
        jae ufmod_library_LBB2_360
        mov eax, ecx
        mov al, byte[r11 + rax]
        jmp ufmod_library_LBB2_362
ufmod_library_LBB2_360:
        xor eax, eax
ufmod_library_LBB2_362:
        mov byte[r14 + 4], al
        add esi, 5
ufmod_library_LBB2_363:
        cmp byte[r14], 97
        jne ufmod_library_LBB2_365
        mov byte[r14], -128
ufmod_library_LBB2_365:
        movzx eax, byte[r14 + 3]
        cmp eax, 16
        jb ufmod_library_LBB2_389
        je ufmod_library_LBB2_375
        cmp eax, 17
        je ufmod_library_LBB2_376
        cmp eax, 20
        je ufmod_library_LBB2_377
        cmp eax, 21
        je ufmod_library_LBB2_380
        cmp eax, 25
        je ufmod_library_LBB2_381
        cmp eax, 27
        je ufmod_library_LBB2_382
        cmp eax, 29
        je ufmod_library_LBB2_383
        cmp eax, 33
        jne ufmod_library_LBB2_374
        movzx eax, byte[r14 + 4]
        mov ecx, eax
        shr ecx, 4
        cmp ecx, 2
        je ufmod_library_LBB2_388
        cmp ecx, 1
        jne ufmod_library_LBB2_374
        mov byte[r14 + 3], 18
        jmp ufmod_library_LBB2_387
ufmod_library_LBB2_389:
        mov rdi, r14
        mov r13, r9
        mov qword[rbp - 64], r14
        mov r15, rdx
        mov r14, rsi
        call xm_load_mod_effect
        mov rsi, r14
        mov rdx, r15
        mov r15d, dword[rbp - 180]
        mov r14, qword[rbp - 64]
        mov r9, r13
        mov r11, qword[rbp - 48]
        movzx eax, byte[r14 + 3]
        cmp eax, 39
        je ufmod_library_LBB2_391
        cmp eax, 36
        jne ufmod_library_LBB2_393
ufmod_library_LBB2_391:
        mov al, byte[r14 + 4]
        mov ecx, eax
        and cl, 127
        cmp cl, 3
        jne ufmod_library_LBB2_393
        and al, -126
        mov byte[r14 + 4], al
        jmp ufmod_library_LBB2_393
ufmod_library_LBB2_328:
        mov rcx, qword[rbp - 80]
        add ecx, esi
        cmp ecx, ebx
        jae ufmod_library_LBB2_329
        mov ecx, ecx
        mov cl, byte[r11 + rcx]
        jmp ufmod_library_LBB2_331
ufmod_library_LBB2_374:
        and word[r14 + 3], 0
        jmp ufmod_library_LBB2_393
ufmod_library_LBB2_381:
        mov byte[r14 + 3], 25
        jmp ufmod_library_LBB2_393
ufmod_library_LBB2_383:
        mov byte[r14 + 3], 29
        jmp ufmod_library_LBB2_393
ufmod_library_LBB2_382:
        mov byte[r14 + 3], 27
        jmp ufmod_library_LBB2_393
ufmod_library_LBB2_376:
        mov byte[r14 + 3], 17
        jmp ufmod_library_LBB2_393
ufmod_library_LBB2_380:
        mov byte[r14 + 3], 21
        jmp ufmod_library_LBB2_393
ufmod_library_LBB2_377:
        cmp byte[r14 + 4], 0
        je ufmod_library_LBB2_378
        mov byte[r14 + 3], 20
        jmp ufmod_library_LBB2_393
ufmod_library_LBB2_375:
        mov byte[r14 + 3], 16
        jmp ufmod_library_LBB2_393
ufmod_library_LBB2_329:
        xor ecx, ecx
ufmod_library_LBB2_331:
        mov byte[r14], cl
        add esi, 2
ufmod_library_LBB2_332:
        test al, 2
        je ufmod_library_LBB2_337
        lea ecx, [rsi + r12]
        cmp ecx, ebx
        jae ufmod_library_LBB2_334
        mov ecx, ecx
        mov cl, byte[r11 + rcx]
        jmp ufmod_library_LBB2_336
ufmod_library_LBB2_334:
        xor ecx, ecx
ufmod_library_LBB2_336:
        mov byte[r14 + 1], cl
        inc esi
ufmod_library_LBB2_337:
        test al, 4
        je ufmod_library_LBB2_342
        lea ecx, [rsi + r12]
        cmp ecx, ebx
        jae ufmod_library_LBB2_339
        mov ecx, ecx
        mov cl, byte[r11 + rcx]
        jmp ufmod_library_LBB2_341
ufmod_library_LBB2_339:
        xor ecx, ecx
ufmod_library_LBB2_341:
        mov byte[r14 + 2], cl
        inc esi
ufmod_library_LBB2_342:
        test al, 8
        je ufmod_library_LBB2_347
        lea ecx, [rsi + r12]
        cmp ecx, ebx
        jae ufmod_library_LBB2_344
        mov ecx, ecx
        mov cl, byte[r11 + rcx]
        jmp ufmod_library_LBB2_346
ufmod_library_LBB2_344:
        xor ecx, ecx
ufmod_library_LBB2_346:
        mov byte[r14 + 3], cl
        inc esi
ufmod_library_LBB2_347:
        test al, 16
        je ufmod_library_LBB2_363
        lea eax, [rsi + r12]
        cmp eax, ebx
        jae ufmod_library_LBB2_349
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ufmod_library_LBB2_351
ufmod_library_LBB2_349:
        xor eax, eax
ufmod_library_LBB2_351:
        mov byte[r14 + 4], al
        inc esi
        jmp ufmod_library_LBB2_363
ufmod_library_LBB2_378:
        mov byte[r14], -128
        mov byte[r14 + 3], 0
        jmp ufmod_library_LBB2_393
ufmod_library_LBB2_388:
        mov byte[r14 + 3], 19
ufmod_library_LBB2_387:
        and al, 15
        mov byte[r14 + 4], al
ufmod_library_LBB2_393:
        add r14, 5
        jmp ufmod_library_LBB2_319
ufmod_library_LBB2_394:
        mov rax, qword[rbp - 56]
        movzx r8d, word[rax + 66]
        mov r13, qword[rbp - 96]
        jmp ufmod_library_LBB2_395
ufmod_library_LBB2_315:
        mov word[rcx + 4*r13 + 2], 64
        add edx, 64
        mov dword[r11 + 60], edx
        mov ebx, r12d
        mov r11, qword[rbp - 48]
        mov r8d, eax
ufmod_library_LBB2_395:
        inc r13
        jmp ufmod_library_LBB2_270
ufmod_library_LBB2_271:
        mov r12, qword[rbp - 56]
        movzx ecx, word[r12 + 64]
        xor edx, edx
ufmod_library_LBB2_272:
        cmp rcx, rdx
        je ufmod_library_LBB2_278
        movzx esi, byte[r12 + rdx + 72]
        inc rdx
        cmp r8w, si
        ja ufmod_library_LBB2_272
        xor edx, edx
ufmod_library_LBB2_275:
        cmp rcx, rdx
        je ufmod_library_LBB2_276
        movzx esi, byte[r12 + rdx + 72]
        cmp r8w, si
        ja ufmod_library_LBB2_398
        mov byte[r12 + rdx + 72], r8b
ufmod_library_LBB2_398:
        inc rdx
        jmp ufmod_library_LBB2_275
ufmod_library_LBB2_276:
        mov rdx, qword[r12]
        mov word[rdx + 4*rax + 2], 64
        mov ecx, dword[r12 + 60]
        cmp ecx, 65535
        jae ufmod_library_LBB2_898
        mov word[rdx + 4*rax], cx
        inc r8d
        mov word[r12 + 66], r8w
        add ecx, 64
        mov dword[r12 + 60], ecx
ufmod_library_LBB2_278:
        movzx eax, byte[rbp - 112]
        mov qword[rbp - 144], rax
        push 104
        pop r9
        xor r10d, r10d
ufmod_library_LBB2_279:
        cmp r10, qword[rbp - 144]
        je ufmod_library_LBB2_851
        xor eax, eax
        mov ecx, 0
        cmp ebx, r15d
        jae ufmod_library_LBB2_282
        mov ecx, ebx
        movzx ecx, byte[r11 + rcx]
ufmod_library_LBB2_282:
        lea edx, [rbx + 1]
        cmp edx, r15d
        mov r8b, byte[rbp - 68]
        jae ufmod_library_LBB2_284
        mov eax, edx
        movzx eax, byte[r11 + rax]
        shl eax, 8
ufmod_library_LBB2_284:
        lea esi, [rbx + 2]
        xor r13d, r13d
        mov edx, 0
        cmp esi, r15d
        jae ufmod_library_LBB2_286
        mov edx, esi
        movzx edx, byte[r11 + rdx]
ufmod_library_LBB2_286:
        lea esi, [rbx + 3]
        cmp esi, r15d
        jae ufmod_library_LBB2_288
        mov esi, esi
        movzx r13d, byte[r11 + rsi]
        shl r13d, 8
ufmod_library_LBB2_288:
        or r13d, edx
        or eax, ecx
        shl r13d, 16
        or r13d, eax
        add r13d, ebx
        lea eax, [rbx + 27]
        xor r14d, r14d
        mov ecx, 0
        cmp eax, r13d
        jae ufmod_library_LBB2_290
        mov eax, eax
        movzx ecx, byte[r11 + rax]
ufmod_library_LBB2_290:
        lea eax, [rbx + 28]
        cmp eax, r13d
        jae ufmod_library_LBB2_292
        mov eax, eax
        movzx r14d, byte[r11 + rax]
        shl r14d, 8
ufmod_library_LBB2_292:
        mov rax, qword[rbp - 56]
        mov rax, qword[rax + 16]
        imul rdi, r10, 304
        add rdi, rax
        or r14d, ecx
        je ufmod_library_LBB2_293
        mov qword[rbp - 64], rdi
        push 40
        pop rcx
        mov qword[rbp - 112], rcx
        cmp r8b, 2
        jne ufmod_library_LBB2_409
        lea esi, [rbx + 29]
        xor ecx, ecx
        mov edx, 0
        cmp esi, r13d
        jae ufmod_library_LBB2_402
        mov edx, esi
        movzx edx, byte[r11 + rdx]
ufmod_library_LBB2_402:
        lea esi, [rbx + 30]
        cmp esi, r13d
        jae ufmod_library_LBB2_404
        mov ecx, esi
        movzx ecx, byte[r11 + rcx]
        shl ecx, 8
ufmod_library_LBB2_404:
        lea edi, [rbx + 31]
        xor r8d, r8d
        mov esi, 0
        cmp edi, r13d
        jae ufmod_library_LBB2_406
        mov esi, edi
        movzx esi, byte[r11 + rsi]
ufmod_library_LBB2_406:
        lea edi, [rbx + 32]
        cmp edi, r13d
        jae ufmod_library_LBB2_408
        mov edi, edi
        movzx r8d, byte[r11 + rdi]
        shl r8d, 8
ufmod_library_LBB2_408:
        or r8d, esi
        or ecx, edx
        shl r8d, 16
        or r8d, ecx
        mov qword[rbp - 112], r8
ufmod_library_LBB2_409:
        lea ecx, [rbx + 33]
        add rax, r9
        xor edx, edx
ufmod_library_LBB2_410:
        cmp rdx, 96
        je ufmod_library_LBB2_411
        lea rsi, [rcx + rdx]
        cmp esi, r13d
        jae ufmod_library_LBB2_414
        mov esi, esi
        movzx esi, byte[r11 + rsi]
        jmp ufmod_library_LBB2_416
ufmod_library_LBB2_414:
        xor esi, esi
ufmod_library_LBB2_416:
        mov word[rax + 2*rdx], si
        movzx r8d, si
        mov di, -1
        cmp r14d, r8d
        jbe ufmod_library_LBB2_418
        mov rdi, qword[rbp - 56]
        add si, word[rdi + 68]
        mov edi, esi
ufmod_library_LBB2_418:
        mov word[rax + 2*rdx], di
        inc rdx
        jmp ufmod_library_LBB2_410
ufmod_library_LBB2_411:
        mov qword[rbp - 136], r10
        mov qword[rbp - 120], r9
        lea ecx, [rbx + 129]
        mov rdi, qword[rbp - 64]
        mov rsi, r11
        mov edx, r13d
        mov r12, r11
        call xm_load_xm0104_envelope_points
        lea eax, [rbx + 225]
        cmp eax, r13d
        jae ufmod_library_LBB2_412
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ufmod_library_LBB2_420
ufmod_library_LBB2_293:
        add rdi, 104
        mov ecx, 192
        mov al, -1
        rep stosb
        jmp ufmod_library_LBB2_548
ufmod_library_LBB2_412:
        xor eax, eax
ufmod_library_LBB2_420:
        mov rdi, qword[rbp - 64]
        mov byte[rdi + 48], al
        lea eax, [rbx + 227]
        cmp eax, r13d
        jae ufmod_library_LBB2_421
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ufmod_library_LBB2_423
ufmod_library_LBB2_421:
        xor eax, eax
ufmod_library_LBB2_423:
        mov byte[rdi + 49], al
        lea eax, [rbx + 228]
        cmp eax, r13d
        jae ufmod_library_LBB2_424
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ufmod_library_LBB2_426
ufmod_library_LBB2_424:
        xor eax, eax
ufmod_library_LBB2_426:
        mov byte[rdi + 50], al
        lea eax, [rbx + 229]
        cmp eax, r13d
        jae ufmod_library_LBB2_427
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ufmod_library_LBB2_429
ufmod_library_LBB2_427:
        xor eax, eax
ufmod_library_LBB2_429:
        mov byte[rdi + 51], al
        lea eax, [rbx + 233]
        cmp eax, r13d
        jae ufmod_library_LBB2_430
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ufmod_library_LBB2_432
ufmod_library_LBB2_430:
        xor eax, eax
ufmod_library_LBB2_432:
        movzx esi, al
        mov r12, rdi
        call xm_check_and_fix_envelope
        lea rdi, [r12 + 52]
        lea ecx, [rbx + 177]
        mov qword[rbp - 80], rdi
        mov r12, qword[rbp - 48]
        mov rsi, r12
        mov edx, r13d
        call xm_load_xm0104_envelope_points
        lea eax, [rbx + 226]
        cmp eax, r13d
        jae ufmod_library_LBB2_433
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ufmod_library_LBB2_435
ufmod_library_LBB2_433:
        xor eax, eax
ufmod_library_LBB2_435:
        mov rcx, qword[rbp - 64]
        mov byte[rcx + 100], al
        lea eax, [rbx + 230]
        cmp eax, r13d
        jae ufmod_library_LBB2_436
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ufmod_library_LBB2_438
ufmod_library_LBB2_436:
        xor eax, eax
ufmod_library_LBB2_438:
        mov byte[rcx + 101], al
        lea eax, [rbx + 231]
        cmp eax, r13d
        jae ufmod_library_LBB2_439
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ufmod_library_LBB2_441
ufmod_library_LBB2_439:
        xor eax, eax
ufmod_library_LBB2_441:
        mov byte[rcx + 102], al
        lea eax, [rbx + 232]
        cmp eax, r13d
        jae ufmod_library_LBB2_442
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ufmod_library_LBB2_444
ufmod_library_LBB2_442:
        xor eax, eax
ufmod_library_LBB2_444:
        mov byte[rcx + 103], al
        lea eax, [rbx + 234]
        cmp eax, r13d
        jae ufmod_library_LBB2_445
        mov eax, eax
        mov al, byte[r12 + rax]
        jmp ufmod_library_LBB2_447
ufmod_library_LBB2_445:
        xor eax, eax
ufmod_library_LBB2_447:
        movzx esi, al
        mov rdi, qword[rbp - 80]
        call xm_check_and_fix_envelope
        lea eax, [rbx + 235]
        cmp eax, r13d
        jae ufmod_library_LBB2_448
        mov eax, eax
        mov r11, qword[rbp - 48]
        movzx eax, byte[r11 + rax]
        test eax, eax
        mov rdx, qword[rbp - 64]
        je ufmod_library_LBB2_456
        cmp eax, 3
        je ufmod_library_LBB2_454
        cmp eax, 2
        je ufmod_library_LBB2_455
        cmp eax, 1
        jne ufmod_library_LBB2_898
        mov al, 2
        jmp ufmod_library_LBB2_456
ufmod_library_LBB2_448:
        xor eax, eax
        mov r11, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
ufmod_library_LBB2_456:
        mov byte[rdx + 298], al
        lea eax, [rbx + 236]
        cmp eax, r13d
        jae ufmod_library_LBB2_457
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ufmod_library_LBB2_459
ufmod_library_LBB2_457:
        xor eax, eax
ufmod_library_LBB2_459:
        mov byte[rdx + 299], al
        lea eax, [rbx + 237]
        cmp eax, r13d
        jae ufmod_library_LBB2_460
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ufmod_library_LBB2_462
ufmod_library_LBB2_460:
        xor eax, eax
ufmod_library_LBB2_462:
        mov byte[rdx + 300], al
        lea eax, [rbx + 238]
        cmp eax, r13d
        jae ufmod_library_LBB2_463
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ufmod_library_LBB2_465
ufmod_library_LBB2_463:
        xor eax, eax
ufmod_library_LBB2_465:
        mov byte[rdx + 301], al
        lea eax, [rbx + 239]
        cmp eax, r13d
        jae ufmod_library_LBB2_466
        mov eax, eax
        movzx eax, byte[r11 + rax]
        jmp ufmod_library_LBB2_468
ufmod_library_LBB2_466:
        xor eax, eax
ufmod_library_LBB2_468:
        add ebx, 240
        cmp ebx, r13d
        jae ufmod_library_LBB2_469
        mov ecx, ebx
        movzx ecx, byte[r11 + rcx]
        shl ecx, 8
        jmp ufmod_library_LBB2_471
ufmod_library_LBB2_469:
        xor ecx, ecx
ufmod_library_LBB2_471:
        movzx eax, ax
        or eax, ecx
        mov word[rdx + 296], ax
        mov rcx, qword[rbp - 56]
        movzx edx, word[rcx + 68]
        lea eax, [rdx + r14]
        mov word[rcx + 68], ax
        mov eax, r14d
        mov esi, edx
        shl esi, 4
        shl edx, 4
        mov qword[rbp - 152], rdx
        mov qword[rbp - 96], rax
        mov rcx, rax
ufmod_library_LBB2_472:
        mov rax, qword[rbp - 56]
        mov rdx, qword[rax + 24]
        sub rcx, 1
        jb ufmod_library_LBB2_473
        mov rax, qword[rbp - 112]
        lea r8d, [rax + r13]
        xor r9d, r9d
        mov ebx, 0
        cmp r13d, r8d
        jae ufmod_library_LBB2_484
        mov eax, r13d
        movzx ebx, byte[r11 + rax]
ufmod_library_LBB2_484:
        mov qword[rbp - 64], rcx
        lea eax, [r13 + 1]
        cmp eax, r8d
        jae ufmod_library_LBB2_486
        mov eax, eax
        movzx r9d, byte[r11 + rax]
        shl r9d, 8
ufmod_library_LBB2_486:
        lea edi, [r13 + 2]
        xor eax, eax
        mov ecx, 0
        cmp edi, r8d
        jae ufmod_library_LBB2_488
        mov ecx, edi
        movzx ecx, byte[r11 + rcx]
ufmod_library_LBB2_488:
        lea edi, [r13 + 3]
        cmp edi, r8d
        jae ufmod_library_LBB2_490
        mov eax, edi
        movzx eax, byte[r11 + rax]
        shl eax, 8
ufmod_library_LBB2_490:
        or eax, ecx
        shl eax, 16
        or r9d, eax
        or r9d, ebx
        mov dword[rdx + rsi], r9d
        lea ecx, [r13 + 4]
        xor r14d, r14d
        mov eax, 0
        cmp ecx, r8d
        jae ufmod_library_LBB2_492
        mov eax, ecx
        movzx eax, byte[r11 + rax]
ufmod_library_LBB2_492:
        mov dword[rbp - 80], eax
        lea eax, [r13 + 5]
        cmp eax, r8d
        jae ufmod_library_LBB2_494
        mov eax, eax
        movzx r14d, byte[r11 + rax]
        shl r14d, 8
ufmod_library_LBB2_494:
        lea edi, [r13 + 6]
        xor ecx, ecx
        mov r10d, 0
        cmp edi, r8d
        jae ufmod_library_LBB2_496
        mov eax, edi
        movzx r10d, byte[r11 + rax]
ufmod_library_LBB2_496:
        mov qword[rbp - 104], rbx
        lea eax, [r13 + 7]
        cmp eax, r8d
        jae ufmod_library_LBB2_498
        mov eax, eax
        movzx ecx, byte[r11 + rax]
        shl ecx, 8
ufmod_library_LBB2_498:
        lea edi, [r13 + 8]
        xor ebx, ebx
        mov r12d, 0
        cmp edi, r8d
        jae ufmod_library_LBB2_500
        mov eax, edi
        movzx r12d, byte[r11 + rax]
ufmod_library_LBB2_500:
        lea eax, [r13 + 9]
        cmp eax, r8d
        jae ufmod_library_LBB2_502
        mov eax, eax
        movzx ebx, byte[r11 + rax]
        shl ebx, 8
ufmod_library_LBB2_502:
        lea eax, [r13 + 10]
        xor r11d, r11d
        mov edi, 0
        cmp eax, r8d
        jae ufmod_library_LBB2_504
        mov eax, eax
        mov rdi, qword[rbp - 48]
        movzx edi, byte[rdi + rax]
ufmod_library_LBB2_504:
        lea eax, [r13 + 11]
        cmp eax, r8d
        jae ufmod_library_LBB2_506
        mov eax, eax
        mov r11, qword[rbp - 48]
        movzx r11d, byte[r11 + rax]
        shl r11d, 8
ufmod_library_LBB2_506:
        or r11d, edi
        or ebx, r12d
        shl r11d, 16
        or r11d, ebx
        mov dword[rdx + rsi + 8], r11d
        lea eax, [r13 + 14]
        xor ebx, ebx
        cmp eax, r8d
        jae ufmod_library_LBB2_508
        mov eax, eax
        mov rdi, qword[rbp - 48]
        movzx ebx, byte[rdi + rax]
ufmod_library_LBB2_508:
        or r14d, dword[rbp - 80]
        or ecx, r10d
        shl ecx, 16
        or ecx, r14d
        cmp ecx, r9d
        cmovae ecx, r9d
        mov edi, r9d
        sub edi, ecx
        cmp r11d, edi
        jbe ufmod_library_LBB2_510
        and dword[rdx + rsi + 8], 0
        xor r11d, r11d
ufmod_library_LBB2_510:
        xor eax, eax
        mov r14d, 0
        cmp r11d, edi
        ja ufmod_library_LBB2_512
        mov r14d, r11d
ufmod_library_LBB2_512:
        add r14d, ecx
        test bl, 3
        cmove r14d, r9d
        mov dword[rdx + rsi + 4], r14d
        lea ecx, [r13 + 12]
        cmp ecx, r8d
        jae ufmod_library_LBB2_514
        mov eax, ecx
        mov rcx, qword[rbp - 48]
        mov al, byte[rcx + rax]
ufmod_library_LBB2_514:
        movzx eax, al
        cmp al, 64
        push 64
        pop rcx
        cmovae eax, ecx
        lea ecx, [r13 + 13]
        cmp ecx, r8d
        jae ufmod_library_LBB2_515
        mov ecx, ecx
        mov rdi, qword[rbp - 48]
        movsx ecx, byte[rdi + rcx]
        sub ecx, -128
        shr ecx, 3
        add cl, -16
        jmp ufmod_library_LBB2_517
ufmod_library_LBB2_515:
        xor ecx, ecx
ufmod_library_LBB2_517:
        add al, al
        mov edi, ebx
        shr dil, 1
        and dil, 1
        or dil, al
        mov byte[rdx + rsi + 14], cl
        mov byte[rdx + rsi + 12], dil
        test bl, 3
        jne ufmod_library_LBB2_519
        and dword[rdx + rsi + 8], 0
        xor r11d, r11d
ufmod_library_LBB2_519:
        lea eax, [r13 + 15]
        cmp eax, r8d
        jae ufmod_library_LBB2_520
        mov eax, eax
        mov rcx, qword[rbp - 48]
        mov al, byte[rcx + rax]
        jmp ufmod_library_LBB2_522
ufmod_library_LBB2_520:
        xor eax, eax
ufmod_library_LBB2_522:
        mov byte[rdx + rsi + 13], al
        lea eax, [r13 + 16]
        cmp eax, r8d
        jae ufmod_library_LBB2_523
        mov eax, eax
        mov rcx, qword[rbp - 48]
        mov al, byte[rcx + rax]
        jmp ufmod_library_LBB2_525
ufmod_library_LBB2_523:
        xor eax, eax
ufmod_library_LBB2_525:
        mov rcx, qword[rbp - 64]
        mov byte[rdx + rsi + 15], al
        test bl, 16
        jne ufmod_library_LBB2_526
        add r13d, 17
        cmp r13d, r8d
        mov r11, qword[rbp - 48]
        jae ufmod_library_LBB2_530
        mov eax, r13d
        cmp byte[r11 + rax], -83
        jne ufmod_library_LBB2_530
        or r14d, 1073741824
        mov dword[rdx + rsi + 4], r14d
        shr r9d, 1
        mov rax, qword[rbp - 104]
        and eax, 1
        add eax, r9d
        add eax, 16
        mov dword[rdx + rsi], eax
        jmp ufmod_library_LBB2_530
ufmod_library_LBB2_526:
        shr r11d, 1
        mov dword[rdx + rsi + 8], r11d
        shr r14d, 1
        or r14d, -2147483648
        mov dword[rdx + rsi + 4], r14d
        mov r11, qword[rbp - 48]
ufmod_library_LBB2_530:
        add rsi, 16
        mov r13d, r8d
        jmp ufmod_library_LBB2_472
ufmod_library_LBB2_473:
        add rdx, qword[rbp - 152]
        mov rax, qword[rbp - 56]
        mov rcx, qword[rax + 32]
        mov qword[rbp - 64], rcx
        mov edi, dword[rax + 56]
        xor r8d, r8d
ufmod_library_LBB2_474:
        cmp r8, qword[rbp - 96]
        je ufmod_library_LBB2_547
        mov rax, r8
        shl rax, 4
        lea r10, [rdx + rax]
        mov ecx, edi
        mov rsi, qword[rbp - 64]
        lea r11, [rsi + 2*rcx]
        mov r9d, dword[rdx + rax + 4]
        bt r9d, 30
        jb ufmod_library_LBB2_476
        test r9d, r9d
        js ufmod_library_LBB2_534
        mov eax, r13d
        xor ecx, ecx
        xor esi, esi
ufmod_library_LBB2_542:
        cmp r9, rcx
        je ufmod_library_LBB2_546
        lea r14, [rax + rcx]
        xor ebx, ebx
        cmp r14d, r15d
        jae ufmod_library_LBB2_545
        mov ebx, r14d
        mov r14, qword[rbp - 48]
        movzx ebx, byte[r14 + rbx]
ufmod_library_LBB2_545:
        movsx esi, sil
        add esi, ebx
        mov ebx, esi
        shl ebx, 8
        mov word[r11 + 2*rcx], bx
        inc rcx
        jmp ufmod_library_LBB2_542
ufmod_library_LBB2_476:
        and r9d, -1073741825
        mov dword[r10 + 4], r9d
        lea eax, [r13 + 16]
        xor ebx, ebx
        xor r14d, r14d
        xor esi, esi
ufmod_library_LBB2_477:
        cmp r9, r14
        je ufmod_library_LBB2_546
        mov ecx, r14d
        shr ecx, 1
        add ecx, eax
        xor r12d, r12d
        cmp ecx, r15d
        jae ufmod_library_LBB2_480
        mov ecx, ecx
        mov r12, qword[rbp - 48]
        movzx r12d, byte[r12 + rcx]
ufmod_library_LBB2_480:
        mov ecx, ebx
        and cl, 4
        shr r12d, cl
        and r12d, 15
        add r12d, r13d
        cmp r12d, r15d
        jae ufmod_library_LBB2_481
        mov ecx, r12d
        mov r12, qword[rbp - 48]
        movzx ecx, byte[r12 + rcx]
        jmp ufmod_library_LBB2_532
ufmod_library_LBB2_481:
        xor ecx, ecx
ufmod_library_LBB2_532:
        movzx ecx, cx
        add ecx, esi
        mov esi, ecx
        shl ecx, 8
        mov word[r11 + 2*r14], cx
        inc r14
        add ebx, 4
        jmp ufmod_library_LBB2_477
ufmod_library_LBB2_534:
        and r9d, 1073741823
        mov dword[r10 + 4], r9d
        xor eax, eax
        mov ecx, r13d
        xor esi, esi
ufmod_library_LBB2_535:
        cmp r9, rax
        je ufmod_library_LBB2_546
        xor ebx, ebx
        mov r14d, 0
        cmp ecx, r15d
        jae ufmod_library_LBB2_538
        mov r14d, ecx
        mov r12, qword[rbp - 48]
        movzx r14d, byte[r12 + r14]
ufmod_library_LBB2_538:
        lea r12d, [rcx + 1]
        cmp r12d, r15d
        jae ufmod_library_LBB2_540
        mov ebx, r12d
        mov r12, qword[rbp - 48]
        movzx ebx, byte[r12 + rbx]
        shl ebx, 8
ufmod_library_LBB2_540:
        or ebx, r14d
        movsx esi, si
        add esi, ebx
        mov word[r11 + 2*rax], si
        inc rax
        add ecx, 2
        jmp ufmod_library_LBB2_535
ufmod_library_LBB2_546:
        add r13d, dword[r10]
        mov dword[r10], edi
        add r9d, edi
        inc r8
        mov edi, r9d
        mov r11, qword[rbp - 48]
        jmp ufmod_library_LBB2_474
ufmod_library_LBB2_547:
        mov rax, qword[rbp - 56]
        mov dword[rax + 56], r9d
        mov r9, qword[rbp - 120]
        mov r10, qword[rbp - 136]
ufmod_library_LBB2_548:
        inc r10
        add r9, 304
        mov ebx, r13d
        mov r12, qword[rbp - 56]
        jmp ufmod_library_LBB2_279
ufmod_library_LBB2_455:
        mov al, 1
        jmp ufmod_library_LBB2_456
ufmod_library_LBB2_454:
        mov al, 4
        jmp ufmod_library_LBB2_456
ufmod_library_LBB2_615:
        cmp bx, dx
        jne ufmod_library_LBB2_898
        add r14d, 96
        movzx eax, byte[r11 + 42]
        mov rdx, qword[rbp - 64]
ufmod_library_LBB2_620:
        movzx ecx, byte[r11 + 43]
        shl ecx, 8
ufmod_library_LBB2_621:
        or eax, ecx
        xor r13d, r13d
        cmp eax, 1
        setne r13b
        mov eax, r13d
        shl eax, 15
        mov dword[rbp - 64], eax
        shl r13b, 7
        lea rdi, [rdx + r12]
        add rdi, 720
        xor eax, eax
        mov dword[rbp - 156], r13d
        mov qword[rbp - 240], rdi
ufmod_library_LBB2_622:
        movzx ebx, al
        cmp word[rbp - 84], bx
        jbe ufmod_library_LBB2_623
        xor eax, eax
        mov ecx, 0
        cmp r14d, r15d
        jae ufmod_library_LBB2_640
        mov ecx, r14d
        movzx ecx, byte[r11 + rcx]
ufmod_library_LBB2_640:
        lea edx, [r14 + 1]
        cmp edx, r15d
        jae ufmod_library_LBB2_642
        mov eax, edx
        movzx eax, byte[r11 + rax]
        shl eax, 8
ufmod_library_LBB2_642:
        imul rdx, rbx, 304
        add rdx, rdi
        movzx r8d, bx
        xor esi, esi
ufmod_library_LBB2_643:
        cmp rsi, 96
        je ufmod_library_LBB2_644
        mov word[rdx + 2*rsi], bx
        inc rsi
        jmp ufmod_library_LBB2_643
ufmod_library_LBB2_644:
        or eax, ecx
        shl eax, 4
        cmp eax, r15d
        jae ufmod_library_LBB2_696
        cmp byte[r11 + rax], 1
        jne ufmod_library_LBB2_696
        mov r12d, eax
        lea rax, [r12 + 16]
        xor ecx, ecx
        mov edx, 0
        cmp eax, r15d
        jae ufmod_library_LBB2_648
        movzx edx, byte[r11 + rax]
ufmod_library_LBB2_648:
        lea rax, [r12 + 17]
        cmp eax, r15d
        jae ufmod_library_LBB2_650
        movzx ecx, byte[r11 + rax]
        shl ecx, 8
ufmod_library_LBB2_650:
        lea rax, [r12 + 18]
        xor r9d, r9d
        mov esi, 0
        cmp eax, r15d
        jae ufmod_library_LBB2_652
        movzx esi, byte[r11 + rax]
ufmod_library_LBB2_652:
        lea rax, [r12 + 19]
        cmp eax, r15d
        jae ufmod_library_LBB2_654
        movzx r9d, byte[r11 + rax]
        shl r9d, 8
ufmod_library_LBB2_654:
        lea rax, [r12 + 20]
        xor r10d, r10d
        mov dword[rbp - 80], 0
        cmp eax, r15d
        jae ufmod_library_LBB2_656
        movzx eax, byte[r11 + rax]
        mov dword[rbp - 80], eax
ufmod_library_LBB2_656:
        lea rax, [r12 + 21]
        cmp eax, r15d
        jae ufmod_library_LBB2_658
        movzx r10d, byte[r11 + rax]
        shl r10d, 8
ufmod_library_LBB2_658:
        lea rax, [r12 + 22]
        mov dword[rbp - 96], 0
        mov dword[rbp - 112], 0
        cmp eax, r15d
        jae ufmod_library_LBB2_660
        movzx eax, byte[r11 + rax]
        mov dword[rbp - 112], eax
ufmod_library_LBB2_660:
        lea rax, [r12 + 23]
        cmp eax, r15d
        jae ufmod_library_LBB2_662
        movzx eax, byte[r11 + rax]
        shl eax, 8
        mov dword[rbp - 96], eax
ufmod_library_LBB2_662:
        lea rax, [r12 + 24]
        mov dword[rbp - 68], 0
        mov dword[rbp - 120], 0
        cmp eax, r15d
        jae ufmod_library_LBB2_664
        movzx eax, byte[r11 + rax]
        mov dword[rbp - 120], eax
ufmod_library_LBB2_664:
        lea rax, [r12 + 25]
        cmp eax, r15d
        jae ufmod_library_LBB2_666
        movzx eax, byte[r11 + rax]
        shl eax, 8
        mov dword[rbp - 68], eax
ufmod_library_LBB2_666:
        lea rax, [r12 + 26]
        xor r13d, r13d
        mov dword[rbp - 152], 0
        cmp eax, r15d
        jae ufmod_library_LBB2_668
        movzx eax, byte[r11 + rax]
        mov dword[rbp - 152], eax
ufmod_library_LBB2_668:
        mov qword[rbp - 104], r14
        lea rax, [r12 + 27]
        cmp eax, r15d
        jae ufmod_library_LBB2_670
        movzx r13d, byte[r11 + rax]
        shl r13d, 8
ufmod_library_LBB2_670:
        lea rax, [r12 + 28]
        xor r14d, r14d
        mov dword[rbp - 136], 0
        cmp eax, r15d
        jae ufmod_library_LBB2_672
        mov al, byte[r11 + rax]
        mov dword[rbp - 136], eax
ufmod_library_LBB2_672:
        mov dword[rbp - 168], edx
        mov dword[rbp - 172], ecx
        lea rax, [r12 + 31]
        cmp eax, r15d
        jae ufmod_library_LBB2_674
        movzx r14d, byte[r11 + rax]
ufmod_library_LBB2_674:
        lea rdx, [r12 + 32]
        xor eax, eax
        mov ecx, 0
        cmp edx, r15d
        jae ufmod_library_LBB2_676
        movzx ecx, byte[r11 + rdx]
ufmod_library_LBB2_676:
        mov dword[rbp - 164], esi
        lea rdx, [r12 + 33]
        cmp edx, r15d
        jae ufmod_library_LBB2_678
        movzx eax, byte[r11 + rdx]
        shl eax, 8
ufmod_library_LBB2_678:
        lea rdi, [r12 + 34]
        xor edx, edx
        mov esi, 0
        cmp edi, r15d
        jae ufmod_library_LBB2_680
        movzx esi, byte[r11 + rdi]
ufmod_library_LBB2_680:
        mov dword[rbp - 160], r10d
        mov dword[rbp - 176], r9d
        mov qword[rbp - 144], r8
        lea rdi, [r12 + 35]
        cmp edi, r15d
        jae ufmod_library_LBB2_682
        movzx edx, byte[r11 + rdi]
        shl edx, 8
ufmod_library_LBB2_682:
        or edx, esi
        or eax, ecx
        shl edx, 16
        or edx, eax
        cvtsi2ss xmm0, rdx
        divss xmm0, dword[ufmod_library_LCPI2_1]
        call log2f
        mulss xmm0, dword[ufmod_library_LCPI2_2]
        cvttss2si eax, xmm0
        lea ecx, [rax + 2048]
        cmp cx, 4081
        jae ufmod_library_LBB2_898
        mov ecx, dword[rbp - 172]
        or ecx, dword[rbp - 168]
        mov r8d, dword[rbp - 176]
        or r8d, dword[rbp - 164]
        shl r8d, 16
        or r8d, ecx
        mov ecx, dword[rbp - 160]
        or ecx, dword[rbp - 80]
        mov esi, dword[rbp - 96]
        or esi, dword[rbp - 112]
        shl esi, 16
        or esi, ecx
        mov ecx, dword[rbp - 68]
        or ecx, dword[rbp - 120]
        or r13d, dword[rbp - 152]
        shl r13d, 16
        or r13d, ecx
        mov edx, r8d
        sub edx, esi
        mov ecx, r13d
        sub ecx, esi
        cmp ecx, edx
        cmova r13d, esi
        cmp r8d, esi
        cmovb r13d, r8d
        mov rdi, qword[rbp - 144]
        shl edi, 4
        mov edx, eax
        shr edx, 4
        mov rsi, qword[rbp - 280]
        mov byte[rsi + rdi + 15], dl
        and al, 15
        mov byte[rsi + rdi + 14], al
        lea rdx, [rsi + rdi]
        test r14b, 1
        cmove r13d, r8d
        mov dword[rsi + rdi + 4], r13d
        je ufmod_library_LBB2_685
        cmp ecx, r13d
        cmovae ecx, r13d
        mov dword[rdx + 8], ecx
ufmod_library_LBB2_685:
        movzx eax, byte[rbp - 136]
        cmp al, 64
        push 64
        pop rcx
        cmovae eax, ecx
        mov cl, byte[rdx + 12]
        add al, al
        and cl, 1
        or cl, al
        mov byte[rdx + 12], cl
        mov byte[rdx + 13], -128
        mov rax, qword[rbp - 56]
        mov eax, dword[rax + 56]
        mov dword[rdx], eax
        mov rsi, r12
        or rsi, 13
        xor ecx, ecx
        mov edi, 0
        cmp esi, r15d
        mov r11, qword[rbp - 48]
        jae ufmod_library_LBB2_687
        movzx edi, byte[r11 + rsi]
        shl edi, 16
ufmod_library_LBB2_687:
        mov rsi, r12
        or rsi, 14
        cmp esi, r15d
        jae ufmod_library_LBB2_689
        movzx ecx, byte[r11 + rsi]
ufmod_library_LBB2_689:
        or r12, 15
        xor r8d, r8d
        cmp r12d, r15d
        jae ufmod_library_LBB2_691
        movzx r8d, byte[r11 + r12]
        shl r8d, 8
ufmod_library_LBB2_691:
        test r14b, 4
        je ufmod_library_LBB2_693
        shr r13d, 1
        mov dword[rdx + 4], r13d
        shr dword[rdx + 8], 1
ufmod_library_LBB2_693:
        mov rdx, qword[rbp - 248]
        lea rsi, [rdx + 2*rax]
        mov edx, r13d
        add ecx, edi
        add ecx, r8d
        shl ecx, 4
        mov edi, ecx
        xor r8d, r8d
        mov r12, qword[rbp - 56]
        mov r13d, dword[rbp - 156]
ufmod_library_LBB2_694:
        cmp rdx, r8
        je ufmod_library_LBB2_695
        test r14b, 4
        jne ufmod_library_LBB2_698
        cmp edi, r15d
        jae ufmod_library_LBB2_706
        mov r9d, edi
        mov r9b, byte[r11 + r9]
        jmp ufmod_library_LBB2_708
ufmod_library_LBB2_698:
        cmp ecx, r15d
        jae ufmod_library_LBB2_699
        mov r9d, ecx
        movzx r9d, byte[r11 + r9]
        jmp ufmod_library_LBB2_701
ufmod_library_LBB2_706:
        xor r9d, r9d
ufmod_library_LBB2_708:
        add r9b, r13b
        movzx r10d, r9b
        shl r10d, 8
        jmp ufmod_library_LBB2_709
ufmod_library_LBB2_699:
        xor r9d, r9d
ufmod_library_LBB2_701:
        lea r10d, [rcx + 1]
        cmp r10d, r15d
        jae ufmod_library_LBB2_702
        mov r10d, r10d
        movzx r10d, byte[r11 + r10]
        shl r10d, 8
        jmp ufmod_library_LBB2_704
ufmod_library_LBB2_702:
        xor r10d, r10d
ufmod_library_LBB2_704:
        movzx r9d, r9w
        or r9d, dword[rbp - 64]
        add r10d, r9d
ufmod_library_LBB2_709:
        mov word[rsi + 2*r8], r10w
        inc r8
        inc edi
        add ecx, 2
        jmp ufmod_library_LBB2_694
ufmod_library_LBB2_695:
        add edx, eax
        mov dword[r12 + 56], edx
        mov r14, qword[rbp - 104]
        mov rdi, qword[rbp - 240]
ufmod_library_LBB2_696:
        add r14d, 2
        lea eax, [rbx + 1]
        jmp ufmod_library_LBB2_622
ufmod_library_LBB2_623:
        xorps xmm0, xmm0
        xor ebx, ebx
ufmod_library_LBB2_624:
        movzx ebx, bl
        cmp word[rbp - 82], bx
        jbe ufmod_library_LBB2_851
        xor r9d, r9d
        mov eax, 0
        cmp r14d, r15d
        jae ufmod_library_LBB2_627
        mov eax, r14d
        movzx eax, byte[r11 + rax]
ufmod_library_LBB2_627:
        lea ecx, [r14 + 1]
        cmp ecx, r15d
        jae ufmod_library_LBB2_629
        mov ecx, ecx
        movzx r9d, byte[r11 + rcx]
        shl r9d, 8
ufmod_library_LBB2_629:
        or r9d, eax
        movzx eax, bx
        shl r9d, 4
        mov rcx, qword[r12]
        mov word[rcx + 4*rax + 2], 64
        mov edx, eax
        shl edx, 6
        mov word[rcx + 4*rax], dx
        xor ecx, ecx
        mov eax, 0
        cmp r9d, r15d
        jae ufmod_library_LBB2_631
        movzx eax, byte[r11 + r9]
ufmod_library_LBB2_631:
        mov qword[rbp - 104], r14
        mov rdi, qword[r12 + 8]
        mov sil, byte[r12 + 70]
        mov byte[rbp - 64], sil
        mov esi, r9d
        or rsi, 1
        cmp esi, r15d
        jae ufmod_library_LBB2_633
        movzx ecx, byte[r11 + rsi]
        shl ecx, 8
ufmod_library_LBB2_633:
        mov qword[rbp - 96], rbx
        imul rsi, rbx, 320
        mov qword[rbp - 80], rsi
        movzx esi, byte[rbp - 64]
        imul rdx, rsi
        lea r11, [rdx + 4*rdx]
        mov qword[rbp - 112], rdi
        add r11, rdi
        add eax, r9d
        add eax, ecx
        or r9d, 2
        movaps dqword[rbp - 336], xmm0
        movaps dqword[rbp - 352], xmm0
        xor edi, edi
        mov r14, r11
ufmod_library_LBB2_634:
        cmp r9d, eax
        jae ufmod_library_LBB2_816
        cmp di, 63
        ja ufmod_library_LBB2_816
        cmp r9d, r15d
        jae ufmod_library_LBB2_637
        mov r12d, r9d
        mov rcx, qword[rbp - 48]
        movzx r10d, byte[rcx + r12]
        lea rcx, [r12 + 1]
        test r10d, r10d
        je ufmod_library_LBB2_711
        mov r13d, r10d
        and r13d, 31
        movzx edx, byte[rbp + r13 - 320]
        cmp rdx, 16
        jb ufmod_library_LBB2_714
        add r9d, 3
        test r10b, 32
        cmove r9d, ecx
        bt r10d, 6
        adc r9d, 0
        lea ecx, [r9 + 2]
        test r10b, r10b
        cmovns ecx, r9d
        mov r9d, ecx
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_637:
        inc r9d
        mov ecx, r9d
ufmod_library_LBB2_711:
        lea rdx, [rsi + 4*rsi]
        add r14, rdx
        inc edi
        mov r9d, ecx
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_714:
        movzx ebx, byte[rbp + rdx - 208]
        lea rbx, [rbx + 4*rbx]
        add rbx, r14
        test r10b, 32
        je ufmod_library_LBB2_727
        cmp ecx, r15d
        jae ufmod_library_LBB2_716
        mov r8, qword[rbp - 48]
        mov cl, byte[r8 + rcx]
        jmp ufmod_library_LBB2_718
ufmod_library_LBB2_716:
        xor ecx, ecx
ufmod_library_LBB2_718:
        add r12, 2
        cmp r12d, r15d
        jae ufmod_library_LBB2_719
        mov r8, qword[rbp - 48]
        mov r12b, byte[r8 + r12]
        jmp ufmod_library_LBB2_721
ufmod_library_LBB2_719:
        xor r12d, r12d
ufmod_library_LBB2_721:
        mov byte[rbx + 1], r12b
        cmp cl, -2
        je ufmod_library_LBB2_722
        movzx r8d, cl
        cmp r8d, 255
        jne ufmod_library_LBB2_725
        test r12b, r12b
        push 98
        pop rcx
        mov r8d, 0
        cmove ecx, r8d
        jmp ufmod_library_LBB2_726
ufmod_library_LBB2_722:
        mov cl, -128
        jmp ufmod_library_LBB2_726
ufmod_library_LBB2_725:
        mov r8d, ecx
        shr r8b, 4
        movzx r8d, r8b
        imul r8d, r8d, 12
        and cl, 15
        add cl, r8b
        inc cl
ufmod_library_LBB2_726:
        add r9d, 3
        mov byte[rbx], cl
        mov ecx, r9d
ufmod_library_LBB2_727:
        test r10b, 64
        je ufmod_library_LBB2_731
        mov r9b, 16
        cmp ecx, r15d
        jae ufmod_library_LBB2_730
        mov r8d, ecx
        mov r9, qword[rbp - 48]
        mov r9b, byte[r9 + r8]
        add r9b, 16
ufmod_library_LBB2_730:
        mov byte[rbx + 2], r9b
        inc ecx
ufmod_library_LBB2_731:
        mov r9d, ecx
        test r10b, r10b
        jns ufmod_library_LBB2_634
        mov r10d, r9d
        cmp r9d, r15d
        jae ufmod_library_LBB2_733
        mov rcx, qword[rbp - 48]
        mov cl, byte[rcx + r10]
        jmp ufmod_library_LBB2_735
ufmod_library_LBB2_733:
        xor ecx, ecx
ufmod_library_LBB2_735:
        mov byte[rbx + 3], cl
        inc r10
        cmp r10d, r15d
        jae ufmod_library_LBB2_736
        mov r8, qword[rbp - 48]
        mov r10b, byte[r8 + r10]
        lea r8, [rbx + 4]
        mov byte[rbx + 4], r10b
        test r10b, r10b
        je ufmod_library_LBB2_739
        mov byte[rbp + r13 - 352], r10b
        mov cl, byte[rbx + 3]
        jmp ufmod_library_LBB2_739
ufmod_library_LBB2_736:
        lea r8, [rbx + 4]
        mov byte[rbx + 4], 0
ufmod_library_LBB2_739:
        add r9d, 2
        cmp cl, 1
        je ufmod_library_LBB2_814
        movzx ecx, cl
        cmp ecx, 2
        je ufmod_library_LBB2_760
        cmp ecx, 3
        je ufmod_library_LBB2_761
        cmp ecx, 4
        je ufmod_library_LBB2_770
        cmp ecx, 5
        je ufmod_library_LBB2_773
        cmp ecx, 6
        je ufmod_library_LBB2_774
        cmp ecx, 7
        je ufmod_library_LBB2_766
        cmp ecx, 8
        je ufmod_library_LBB2_767
        cmp ecx, 9
        je ufmod_library_LBB2_775
        cmp ecx, 10
        je ufmod_library_LBB2_776
        cmp ecx, 11
        je ufmod_library_LBB2_771
        cmp ecx, 12
        je ufmod_library_LBB2_772
        cmp ecx, 15
        je ufmod_library_LBB2_768
        cmp ecx, 17
        je ufmod_library_LBB2_777
        cmp ecx, 18
        je ufmod_library_LBB2_779
        cmp ecx, 19
        je ufmod_library_LBB2_780
        cmp ecx, 20
        je ufmod_library_LBB2_811
        cmp ecx, 21
        je ufmod_library_LBB2_769
        cmp ecx, 22
        je ufmod_library_LBB2_762
        cmp ecx, 24
        jne ufmod_library_LBB2_759
        mov cl, byte[r8]
        cmp cl, -128
        ja ufmod_library_LBB2_813
        mov byte[rbx + 3], 40
        lea edx, [rcx + rcx]
        cmp cl, -128
        movzx ecx, dl
        mov edx, 255
        cmove ecx, edx
        mov byte[rbx + 4], cl
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_773:
        mov byte[rbx + 3], 24
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_766:
        mov byte[rbx + 3], 3
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_776:
        mov byte[rbx + 3], 48
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_811:
        mov byte[rbx + 3], 15
        mov cl, byte[rbx + 4]
        cmp cl, 33
        jae ufmod_library_LBB2_634
        jmp ufmod_library_LBB2_812
ufmod_library_LBB2_775:
        mov byte[rbx + 3], 49
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_772:
        mov byte[rbx + 3], 28
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_762:
        cmp byte[r8], 64
        ja ufmod_library_LBB2_813
        mov byte[rbx + 3], 16
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_774:
        mov byte[rbx + 3], 23
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_769:
        mov byte[rbx + 3], 22
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_777:
        mov byte[rbx + 3], 32
        mov cl, byte[rbx + 4]
        cmp cl, 15
        ja ufmod_library_LBB2_634
        or cl, -128
        mov byte[r8], cl
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_759:
        mov cl, byte[r8]
ufmod_library_LBB2_812:
        test cl, cl
        je ufmod_library_LBB2_815
ufmod_library_LBB2_813:
        mov byte[rbx + 3], -1
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_770:
        mov byte[rbx + 3], 31
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_814:
        mov byte[rbx + 3], 14
        cmp byte[rbx + 4], 0
        jne ufmod_library_LBB2_634
        jmp ufmod_library_LBB2_815
ufmod_library_LBB2_780:
        mov r10b, byte[r8]
        test r10b, r10b
        jne ufmod_library_LBB2_782
        mov r10b, byte[rbp + r13 - 352]
        mov byte[r8], r10b
        test r10b, r10b
        je ufmod_library_LBB2_815
ufmod_library_LBB2_782:
        mov r13, r8
        mov r12d, r10d
        shr r12b, 4
        movzx ecx, r12b
        lea r8d, [rcx - 12]
        cmp r8d, 3
        jb ufmod_library_LBB2_809
        cmp ecx, 11
        je ufmod_library_LBB2_808
        cmp ecx, 2
        je ufmod_library_LBB2_785
        cmp ecx, 3
        je ufmod_library_LBB2_787
        cmp ecx, 4
        mov r12, r13
        je ufmod_library_LBB2_793
        cmp ecx, 8
        je ufmod_library_LBB2_801
        cmp ecx, 10
        je ufmod_library_LBB2_802
        cmp ecx, 1
        jne ufmod_library_LBB2_813
        mov word[rbx + 3], 291
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_815:
        mov byte[rbx + 3], 0
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_767:
        mov byte[rbx + 3], 4
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_779:
        mov byte[rbx + 3], 47
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_761:
        mov byte[rbx + 3], 13
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_771:
        mov byte[rbx + 3], 26
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_768:
        mov byte[rbx + 3], 9
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_760:
        mov byte[rbx + 3], 11
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_809:
        or r12b, 32
        jmp ufmod_library_LBB2_810
ufmod_library_LBB2_793:
        mov cl, 39
        jmp ufmod_library_LBB2_794
ufmod_library_LBB2_802:
        mov byte[rbx + 3], 40
        and r10b, 15
        cmp r10b, 7
        ja ufmod_library_LBB2_813
        movzx ecx, r10b
        mov r8d, 240
        bt r8d, ecx
        jae ufmod_library_LBB2_804
        mov byte[r12], -128
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_801:
        mov byte[rbx + 3], 40
        and r10b, 15
        movzx ecx, r10b
        imul ecx, ecx, 17
        mov byte[rbx + 4], cl
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_808:
        mov r12b, 38
        jmp ufmod_library_LBB2_810
ufmod_library_LBB2_787:
        mov cl, 36
        mov r12, r13
ufmod_library_LBB2_794:
        mov byte[rbx + 3], cl
        and r10b, 3
        cmp r10b, 3
        je ufmod_library_LBB2_800
        movzx ecx, r10b
        cmp ecx, 1
        je ufmod_library_LBB2_798
        cmp ecx, 2
        jne ufmod_library_LBB2_797
        mov byte[r12], 2
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_785:
        mov r12b, 37
ufmod_library_LBB2_810:
        mov byte[rbx + 3], r12b
        and r10b, 15
        mov byte[rbx + 4], r10b
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_798:
        mov byte[r12], 1
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_800:
        mov byte[r12], 3
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_797:
        mov byte[r12], 0
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_804:
        push 5
        pop r8
        bt r8d, ecx
        jae ufmod_library_LBB2_806
        cmp dl, 8
        mov ecx, 0
        adc cl, -1
        mov byte[r12], cl
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_806:
        cmp dl, 8
        mov ecx, 0
        sbb ecx, ecx
        mov byte[r12], cl
        jmp ufmod_library_LBB2_634
ufmod_library_LBB2_816:
        xor edx, edx
        mov ecx, 195
        xor eax, eax
        lea rdi, [rbp - 2912]
        rep stosb
        xor eax, eax
        mov r14, qword[rbp - 104]
        mov rbx, qword[rbp - 96]
        mov r13, qword[rbp - 112]
ufmod_library_LBB2_817:
        cmp al, 64
        je ufmod_library_LBB2_829
        xor ecx, ecx
        mov dil, byte[rbp - 64]
ufmod_library_LBB2_819:
        sub dil, 1
        jb ufmod_library_LBB2_820
        cmp byte[r11 + 3], 38
        jne ufmod_library_LBB2_824
        mov cl, byte[r11 + 4]
        or cl, -128
        and word[r11 + 3], 0
ufmod_library_LBB2_824:
        add r11, 5
        jmp ufmod_library_LBB2_819
ufmod_library_LBB2_820:
        mov edi, ecx
        neg dil
        jno ufmod_library_LBB2_825
        mov ecx, eax
        jmp ufmod_library_LBB2_827
ufmod_library_LBB2_825:
        test cl, cl
        jns ufmod_library_LBB2_828
        movzx edx, dl
        lea rdi, [rdx + 2*rdx]
        mov byte[rbp + rdi - 2911], al
        and cl, 127
        mov byte[rbp + rdi - 2910], cl
        lea ecx, [rax + 1]
        inc dl
ufmod_library_LBB2_827:
        movzx edi, dl
        lea rdi, [rdi + 2*rdi]
        mov byte[rbp + rdi - 2912], cl
ufmod_library_LBB2_828:
        inc al
        jmp ufmod_library_LBB2_817
ufmod_library_LBB2_829:
        mov rax, rsi
        imul rax, rbx
        imul rax, rax, 320
        add rax, r13
        add rax, 4
        add r13, 4
        lea rcx, [rsi + 4*rsi]
        xor edx, edx
        mov r12, qword[rbp - 56]
ufmod_library_LBB2_830:
        cmp rdx, 64
        je ufmod_library_LBB2_849
        lea r9, [rdx + 2*rdx]
        mov dil, byte[rbp + r9 - 2910]
        test dil, dil
        je ufmod_library_LBB2_848
        lea r8, [r9 + rbp]
        add r8, -2912
        movzx r10d, byte[r8]
        movzx r9d, byte[r8 + 1]
        cmp r10b, r9b
        jne ufmod_library_LBB2_839
        lea r9, [r10 + 4*r10]
        add r9, qword[rbp - 80]
        imul r9, rsi
        add r9, r13
        mov r10b, byte[rbp - 64]
ufmod_library_LBB2_834:
        sub r10b, 1
        jb ufmod_library_LBB2_898
        cmp byte[r9 - 1], 0
        jne ufmod_library_LBB2_838
        cmp byte[r9], 0
        je ufmod_library_LBB2_837
ufmod_library_LBB2_838:
        add r9, 5
        jmp ufmod_library_LBB2_834
ufmod_library_LBB2_839:
        cmp r10b, r9b
        jae ufmod_library_LBB2_898
        cmp r9b, 63
        ja ufmod_library_LBB2_898
        imul r10d, esi
        imul r9d, esi
        lea r9, [r9 + 4*r9]
        add r9, rax
        lea r10, [r10 + 4*r10]
        add r10, rax
        xor r11d, r11d
ufmod_library_LBB2_842:
        cmp rcx, r11
        je ufmod_library_LBB2_848
        cmp byte[r10 + r11 - 1], 0
        jne ufmod_library_LBB2_900
        cmp byte[r10 + r11], 0
        jne ufmod_library_LBB2_900
        cmp byte[r9 + r11 - 1], 0
        jne ufmod_library_LBB2_900
        cmp byte[r9 + r11], 0
        je ufmod_library_LBB2_847
ufmod_library_LBB2_900:
        add r11, 5
        jmp ufmod_library_LBB2_842
ufmod_library_LBB2_837:
        mov byte[r9 - 1], 30
        mov byte[r9], dil
ufmod_library_LBB2_848:
        inc rdx
        jmp ufmod_library_LBB2_830
ufmod_library_LBB2_847:
        mov r8b, 38
        mov byte[r11 + r10 - 1], r8b
        mov byte[r11 + r9 - 1], r8b
        mov byte[r11 + r9], dil
        jmp ufmod_library_LBB2_848
ufmod_library_LBB2_849:
        add r14d, 2
        inc bl
        mov r11, qword[rbp - 48]
        jmp ufmod_library_LBB2_624
ufmod_library_LBB2_13:
        movzx r10d, byte[rcx + 33]
        shl r10d, 3
        cmp r15d, 35
        jb ufmod_library_LBB2_14
        movzx edx, byte[rcx + 34]
        shl edx, 3
        mov dword[rbp - 68], edx
        cmp r15d, 35
        je ufmod_library_LBB2_17
        movzx ecx, byte[rcx + 35]
        shl ecx, 3
        mov dword[rbp - 120], ecx
        jmp ufmod_library_LBB2_17
ufmod_library_LBB2_14:
        mov dword[rbp - 68], 0
ufmod_library_LBB2_17:
        shl eax, 3
        mov r8, qword[rbp - 48]
        movzx ecx, byte[r8 + 10]
ufmod_library_LBB2_18:
        movzx edx, byte[r8 + 11]
        shl edx, 8
        movzx esi, cx
        or esi, edx
        mov rcx, qword[rbp - 56]
        mov dword[rbp - 136], esi
        mov word[rcx + 64], si
        xor ecx, ecx
        cmp r15d, 13
        jb ufmod_library_LBB2_19
        movzx esi, byte[r8 + 12]
        xor ecx, ecx
        cmp r15d, 13
        jne ufmod_library_LBB2_28
        mov edx, esi
        jmp ufmod_library_LBB2_20
ufmod_library_LBB2_19:
        xor edx, edx
ufmod_library_LBB2_20:
        xor esi, esi
ufmod_library_LBB2_32:
        mov r8, qword[rbp - 56]
ufmod_library_LBB2_33:
        movzx ecx, cl
        or ecx, esi
        shl ecx, 16
        or ecx, edx
        mov dword[rbp - 104], ecx
        mov dword[r8 + 60], ecx
        xor edx, edx
        mov ecx, 0
        mov esi, 0
        cmp r15d, 17
        jb ufmod_library_LBB2_40
        mov r8, qword[rbp - 48]
        movzx esi, byte[r8 + 16]
        xor edx, edx
        cmp r15d, 17
        jne ufmod_library_LBB2_36
        mov ecx, esi
        xor esi, esi
        jmp ufmod_library_LBB2_40
ufmod_library_LBB2_36:
        movzx ecx, byte[r8 + 17]
        shl ecx, 8
        or ecx, esi
        xor esi, esi
        cmp r15d, 19
        jb ufmod_library_LBB2_37
        mov dl, byte[r8 + 18]
        je ufmod_library_LBB2_40
        movzx esi, byte[r8 + 19]
        shl esi, 8
        jmp ufmod_library_LBB2_40
ufmod_library_LBB2_234:
        movzx ebx, byte[rsi + 63]
        shl ebx, 8
        cmp r15d, 65
        jb ufmod_library_LBB2_235
        mov dl, byte[rsi + 64]
        je ufmod_library_LBB2_237
        movzx esi, byte[rsi + 65]
        shl esi, 8
        jmp ufmod_library_LBB2_239
ufmod_library_LBB2_37:
        xor edx, edx
ufmod_library_LBB2_40:
        movzx edx, dl
        or edx, esi
        shl edx, 16
        or edx, ecx
        mov rcx, qword[rbp - 56]
        mov dword[rbp - 152], edx
        mov dword[rcx + 56], edx
        cmp r15d, 21
        jb ufmod_library_LBB2_41
        mov rsi, qword[rbp - 48]
        movzx edx, byte[rsi + 20]
        je ufmod_library_LBB2_43
        movzx ecx, byte[rsi + 21]
        shl ecx, 8
        movzx edx, dx
        or edx, ecx
        mov rcx, qword[rbp - 56]
        mov word[rcx + 66], dx
        cmp r15d, 23
        jb ufmod_library_LBB2_45
        movzx r8d, byte[rsi + 22]
        jne ufmod_library_LBB2_50
        mov ecx, r8d
        jmp ufmod_library_LBB2_48
ufmod_library_LBB2_41:
        xor edx, edx
ufmod_library_LBB2_43:
        mov r11, qword[rbp - 56]
        mov word[r11 + 66], dx
        xor ecx, ecx
ufmod_library_LBB2_49:
        mov dword[rbp - 144], ecx
        mov word[r11 + 68], cx
ufmod_library_LBB2_51:
        mov byte[r11 + 70], 0
        xor r8d, r8d
ufmod_library_LBB2_53:
        mov byte[r11 + 328], 0
ufmod_library_LBB2_55:
        mov byte[r11 + 330], 0
ufmod_library_LBB2_57:
        mov byte[r11 + 331], 0
ufmod_library_LBB2_59:
        mov byte[r11 + 332], 0
ufmod_library_LBB2_60:
        mov byte[r11 + 589], 0
        xor ecx, ecx
ufmod_library_LBB2_63:
        push 104
        pop rsi
        mov qword[rbp - 64], rsi
        mov byte[r11 + 590], cl
        movzx ecx, r8b
        xor esi, esi
        mov r14, qword[rbp - 56]
ufmod_library_LBB2_64:
        cmp rcx, rsi
        je ufmod_library_LBB2_65
        lea r11d, [rsi + 64]
        cmp r11d, r15d
        jae ufmod_library_LBB2_73
        mov r11, qword[rbp - 48]
        mov r11b, byte[r11 + rsi + 64]
        jmp ufmod_library_LBB2_75
ufmod_library_LBB2_73:
        xor r11d, r11d
ufmod_library_LBB2_75:
        mov byte[r14 + rsi + 333], r11b
        inc rsi
        jmp ufmod_library_LBB2_64
ufmod_library_LBB2_65:
        mov edi, edi
        mov eax, eax
        mov ecx, r15d
        movzx edx, dx
        add rbx, qword[rbp - 80]
        mov rsi, qword[rbp - 56]
        add rbx, rsi
        add rbx, 618
        mov r11, qword[rbp - 48]
        lea r13, [r11 + 3]
        xor esi, esi
        xor r14d, r14d
ufmod_library_LBB2_66:
        cmp rdx, r14
        je ufmod_library_LBB2_67
        lea r11, [rdi + rsi]
        cmp r11, rcx
        jae ufmod_library_LBB2_77
        movzx r11d, byte[r13 + rdi - 3]
        jmp ufmod_library_LBB2_79
ufmod_library_LBB2_77:
        xor r11d, r11d
ufmod_library_LBB2_79:
        lea r12, [rdi + rsi]
        inc r12
        cmp r12, rcx
        jae ufmod_library_LBB2_80
        movzx r12d, byte[r13 + rdi - 2]
        shl r12d, 8
        jmp ufmod_library_LBB2_82
ufmod_library_LBB2_80:
        xor r12d, r12d
ufmod_library_LBB2_82:
        movzx r11d, r11w
        or r11d, r12d
        mov word[rbx + 4*r14 - 2], r11w
        lea r11, [rdi + rsi]
        add r11, 2
        cmp r11, rcx
        jae ufmod_library_LBB2_83
        movzx r11d, byte[r13 + rdi - 1]
        jmp ufmod_library_LBB2_85
ufmod_library_LBB2_83:
        xor r11d, r11d
ufmod_library_LBB2_85:
        lea r12, [rdi + rsi]
        add r12, 3
        cmp r12, rcx
        jae ufmod_library_LBB2_86
        movzx r12d, byte[r13 + rdi]
        shl r12d, 8
        jmp ufmod_library_LBB2_88
ufmod_library_LBB2_86:
        xor r12d, r12d
ufmod_library_LBB2_88:
        movzx r11d, r11w
        or r11d, r12d
        mov word[rbx + 4*r14], r11w
        inc r14
        add rsi, rax
        add r13, rax
        mov r11, qword[rbp - 48]
        jmp ufmod_library_LBB2_66
ufmod_library_LBB2_67:
        add edi, esi
        xor eax, eax
        mov r12, qword[rbp - 56]
        mov esi, dword[rbp - 104]
ufmod_library_LBB2_68:
        cmp eax, esi
        je ufmod_library_LBB2_105
        mov ecx, r8d
ufmod_library_LBB2_70:
        sub cl, 1
        jb ufmod_library_LBB2_71
        cmp edi, r15d
        jae ufmod_library_LBB2_90
        mov edx, edi
        mov dl, byte[r11 + rdx]
        jmp ufmod_library_LBB2_92
ufmod_library_LBB2_90:
        xor edx, edx
ufmod_library_LBB2_92:
        mov byte[r9], dl
        lea edx, [rdi + 1]
        cmp edx, r15d
        jae ufmod_library_LBB2_93
        mov edx, edx
        mov dl, byte[r11 + rdx]
        jmp ufmod_library_LBB2_95
ufmod_library_LBB2_93:
        xor edx, edx
ufmod_library_LBB2_95:
        mov byte[r9 + 1], dl
        lea edx, [rdi + 2]
        cmp edx, r15d
        jae ufmod_library_LBB2_96
        mov edx, edx
        mov dl, byte[r11 + rdx]
        jmp ufmod_library_LBB2_98
ufmod_library_LBB2_96:
        xor edx, edx
ufmod_library_LBB2_98:
        mov byte[r9 + 2], dl
        lea edx, [rdi + 3]
        cmp edx, r15d
        jae ufmod_library_LBB2_99
        mov edx, edx
        mov dl, byte[r11 + rdx]
        jmp ufmod_library_LBB2_101
ufmod_library_LBB2_99:
        xor edx, edx
ufmod_library_LBB2_101:
        mov byte[r9 + 3], dl
        lea edx, [rdi + 4]
        cmp edx, r15d
        jae ufmod_library_LBB2_102
        mov edx, edx
        mov dl, byte[r11 + rdx]
        jmp ufmod_library_LBB2_104
ufmod_library_LBB2_102:
        xor edx, edx
ufmod_library_LBB2_104:
        mov byte[r9 + 4], dl
        add r9, 5
        add edi, r10d
        jmp ufmod_library_LBB2_70
ufmod_library_LBB2_71:
        inc eax
        jmp ufmod_library_LBB2_68
ufmod_library_LBB2_105:
        xor r9d, r9d
        mov eax, 0
        cmp r15d, 24
        jbe ufmod_library_LBB2_107
        mov al, byte[r11 + 24]
ufmod_library_LBB2_107:
        mov byte[r12 + 71], al
        movzx eax, al
        mov qword[rbp - 112], rax
        lea eax, [rdi + 112]
        mov dword[rbp - 80], eax
        xor ecx, ecx
        mov ebx, edi
        mov r13, qword[rbp - 48]
ufmod_library_LBB2_108:
        cmp rcx, qword[rbp - 112]
        je ufmod_library_LBB2_109
        mov r14, qword[r12 + 16]
        mov qword[rbp - 104], rcx
        imul rcx, rcx, 304
        lea rax, [r14 + rcx]
        mov qword[rbp - 2912], rax
        mov qword[rbp - 96], rcx
        lea rax, [r14 + rcx]
        add rax, 52
        mov qword[rbp - 2904], rax
        mov edx, ebx
        xor ecx, ecx
ufmod_library_LBB2_118:
        cmp rcx, 2
        je ufmod_library_LBB2_119
        mov rax, qword[rbp + 8*rcx - 2912]
        test rax, rax
        je ufmod_library_LBB2_147
        imul esi, ecx, 52
        add esi, ebx
        mov r11d, edx
        xor r8d, r8d
ufmod_library_LBB2_123:
        cmp r8, 12
        je ufmod_library_LBB2_124
        cmp r11d, r15d
        jae ufmod_library_LBB2_127
        mov r10d, r11d
        mov r12, qword[rbp - 48]
        movzx r12d, byte[r12 + r10]
        jmp ufmod_library_LBB2_129
ufmod_library_LBB2_127:
        xor r12d, r12d
ufmod_library_LBB2_129:
        lea r10d, [r11 + 1]
        cmp r10d, r15d
        jae ufmod_library_LBB2_130
        mov r10d, r10d
        movzx r10d, byte[r13 + r10]
        shl r10d, 8
        jmp ufmod_library_LBB2_132
ufmod_library_LBB2_130:
        xor r10d, r10d
ufmod_library_LBB2_132:
        movzx r12d, r12w
        or r12d, r10d
        mov word[rax + 4*r8], r12w
        lea r10d, [r11 + 2]
        cmp r10d, r15d
        jae ufmod_library_LBB2_133
        mov r10d, r10d
        mov r12, qword[rbp - 48]
        mov r10b, byte[r12 + r10]
        jmp ufmod_library_LBB2_135
ufmod_library_LBB2_133:
        xor r10d, r10d
ufmod_library_LBB2_135:
        mov byte[rax + 4*r8 + 2], r10b
        inc r8
        add r11d, 4
        jmp ufmod_library_LBB2_123
ufmod_library_LBB2_124:
        lea r8d, [rsi + 48]
        cmp r8d, r15d
        jae ufmod_library_LBB2_125
        mov r8d, r8d
        mov r11, qword[rbp - 48]
        mov r8b, byte[r11 + r8]
        jmp ufmod_library_LBB2_137
ufmod_library_LBB2_125:
        xor r8d, r8d
        mov r11, qword[rbp - 48]
ufmod_library_LBB2_137:
        mov byte[rax + 48], r8b
        lea r8d, [rsi + 49]
        cmp r8d, r15d
        jae ufmod_library_LBB2_138
        mov r8d, r8d
        mov r8b, byte[r11 + r8]
        jmp ufmod_library_LBB2_140
ufmod_library_LBB2_138:
        xor r8d, r8d
ufmod_library_LBB2_140:
        mov byte[rax + 49], r8b
        lea r8d, [rsi + 50]
        cmp r8d, r15d
        jae ufmod_library_LBB2_141
        mov r8d, r8d
        mov r8b, byte[r11 + r8]
        jmp ufmod_library_LBB2_143
ufmod_library_LBB2_141:
        xor r8d, r8d
ufmod_library_LBB2_143:
        mov byte[rax + 50], r8b
        add esi, 51
        cmp esi, r15d
        jae ufmod_library_LBB2_144
        mov esi, esi
        mov sil, byte[r11 + rsi]
        jmp ufmod_library_LBB2_146
ufmod_library_LBB2_144:
        xor esi, esi
ufmod_library_LBB2_146:
        mov byte[rax + 51], sil
ufmod_library_LBB2_147:
        inc rcx
        add edx, 52
        jmp ufmod_library_LBB2_118
ufmod_library_LBB2_119:
        lea eax, [rbx + 104]
        cmp eax, r15d
        jae ufmod_library_LBB2_120
        mov eax, eax
        movzx eax, byte[r11 + rax]
        jmp ufmod_library_LBB2_149
ufmod_library_LBB2_120:
        xor eax, eax
ufmod_library_LBB2_149:
        mov rdx, qword[rbp - 96]
        lea ecx, [rbx + 105]
        cmp ecx, r15d
        jae ufmod_library_LBB2_150
        mov ecx, ecx
        movzx ecx, byte[r11 + rcx]
        shl ecx, 8
        jmp ufmod_library_LBB2_152
ufmod_library_LBB2_150:
        xor ecx, ecx
ufmod_library_LBB2_152:
        movzx eax, ax
        or eax, ecx
        mov word[r14 + rdx + 296], ax
        lea eax, [rbx + 106]
        cmp eax, r15d
        jae ufmod_library_LBB2_153
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ufmod_library_LBB2_155
ufmod_library_LBB2_153:
        xor eax, eax
ufmod_library_LBB2_155:
        mov byte[r14 + rdx + 298], al
        lea eax, [rbx + 107]
        cmp eax, r15d
        jae ufmod_library_LBB2_156
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ufmod_library_LBB2_158
ufmod_library_LBB2_156:
        xor eax, eax
ufmod_library_LBB2_158:
        mov byte[r14 + rdx + 299], al
        lea eax, [rbx + 108]
        cmp eax, r15d
        jae ufmod_library_LBB2_159
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ufmod_library_LBB2_161
ufmod_library_LBB2_159:
        xor eax, eax
ufmod_library_LBB2_161:
        mov byte[r14 + rdx + 300], al
        lea eax, [rbx + 109]
        cmp eax, r15d
        jae ufmod_library_LBB2_162
        mov eax, eax
        mov al, byte[r11 + rax]
        jmp ufmod_library_LBB2_164
ufmod_library_LBB2_162:
        xor eax, eax
ufmod_library_LBB2_164:
        mov byte[r14 + rdx + 301], al
        add r14, qword[rbp - 64]
        mov eax, dword[rbp - 80]
        xor ecx, ecx
        mov r12, qword[rbp - 56]
ufmod_library_LBB2_165:
        cmp rcx, 96
        je ufmod_library_LBB2_166
        cmp eax, r15d
        jae ufmod_library_LBB2_168
        mov edx, eax
        movzx edx, byte[r11 + rdx]
        jmp ufmod_library_LBB2_170
ufmod_library_LBB2_168:
        xor edx, edx
ufmod_library_LBB2_170:
        lea esi, [rax + 1]
        cmp esi, r15d
        jae ufmod_library_LBB2_171
        mov esi, esi
        movzx esi, byte[r11 + rsi]
        shl esi, 8
        jmp ufmod_library_LBB2_173
ufmod_library_LBB2_171:
        xor esi, esi
ufmod_library_LBB2_173:
        movzx edx, dx
        or edx, esi
        mov word[r14 + 2*rcx], dx
        inc rcx
        add eax, 2
        jmp ufmod_library_LBB2_165
ufmod_library_LBB2_166:
        mov eax, dword[rbp - 68]
        add ebx, eax
        mov rcx, qword[rbp - 104]
        inc rcx
        add r9d, eax
        add qword[rbp - 64], 304
        add dword[rbp - 80], eax
        jmp ufmod_library_LBB2_108
ufmod_library_LBB2_109:
        movzx eax, word[rbp - 144]
        shl eax, 4
        xor esi, esi
ufmod_library_LBB2_110:
        lea edx, [rdi + r9]
        cmp rax, rsi
        je ufmod_library_LBB2_111
        xor ecx, ecx
        mov r8d, 0
        cmp edx, r15d
        jae ufmod_library_LBB2_176
        mov edx, edx
        movzx r8d, byte[r11 + rdx]
ufmod_library_LBB2_176:
        lea edx, [rdi + r9]
        inc edx
        cmp edx, r15d
        jae ufmod_library_LBB2_178
        mov ecx, edx
        movzx ecx, byte[r11 + rcx]
        shl ecx, 8
ufmod_library_LBB2_178:
        lea r11d, [rdi + r9]
        add r11d, 2
        xor edx, edx
        mov r10d, 0
        cmp r11d, r15d
        jae ufmod_library_LBB2_180
        mov r10d, r11d
        mov r11, qword[rbp - 48]
        movzx r10d, byte[r11 + r10]
ufmod_library_LBB2_180:
        lea r11d, [rdi + r9]
        add r11d, 3
        cmp r11d, r15d
        jae ufmod_library_LBB2_182
        mov edx, r11d
        mov r11, qword[rbp - 48]
        movzx edx, byte[r11 + rdx]
        shl edx, 8
ufmod_library_LBB2_182:
        or edx, r10d
        or ecx, r8d
        shl edx, 16
        or edx, ecx
        mov r8, qword[r12 + 24]
        mov dword[r8 + rsi], edx
        lea r10d, [rdi + r9]
        add r10d, 4
        xor ecx, ecx
        mov edx, 0
        cmp r10d, r15d
        mov r11, qword[rbp - 48]
        jae ufmod_library_LBB2_184
        mov edx, r10d
        movzx edx, byte[r11 + rdx]
ufmod_library_LBB2_184:
        lea r10d, [rdi + r9]
        add r10d, 5
        cmp r10d, r15d
        jae ufmod_library_LBB2_186
        mov ecx, r10d
        movzx ecx, byte[r11 + rcx]
        shl ecx, 8
ufmod_library_LBB2_186:
        lea ebx, [rdi + r9]
        add ebx, 6
        xor r10d, r10d
        mov r11d, 0
        cmp ebx, r15d
        jae ufmod_library_LBB2_188
        mov r11d, ebx
        mov rbx, qword[rbp - 48]
        movzx r11d, byte[rbx + r11]
ufmod_library_LBB2_188:
        lea ebx, [rdi + r9]
        add ebx, 7
        cmp ebx, r15d
        jae ufmod_library_LBB2_190
        mov r10d, ebx
        mov rbx, qword[rbp - 48]
        movzx r10d, byte[rbx + r10]
        shl r10d, 8
ufmod_library_LBB2_190:
        or r10d, r11d
        or ecx, edx
        shl r10d, 16
        or r10d, ecx
        mov dword[r8 + rsi + 4], r10d
        lea r10d, [rdi + r9]
        add r10d, 8
        xor ecx, ecx
        mov edx, 0
        cmp r10d, r15d
        mov r11, qword[rbp - 48]
        jae ufmod_library_LBB2_192
        mov edx, r10d
        movzx edx, byte[r11 + rdx]
ufmod_library_LBB2_192:
        lea r10d, [rdi + r9]
        add r10d, 9
        cmp r10d, r15d
        jae ufmod_library_LBB2_194
        mov ecx, r10d
        movzx ecx, byte[r11 + rcx]
        shl ecx, 8
ufmod_library_LBB2_194:
        lea ebx, [rdi + r9]
        add ebx, 10
        xor r10d, r10d
        mov r11d, 0
        cmp ebx, r15d
        jae ufmod_library_LBB2_196
        mov r11d, ebx
        mov rbx, qword[rbp - 48]
        movzx r11d, byte[rbx + r11]
ufmod_library_LBB2_196:
        lea ebx, [rdi + r9]
        add ebx, 11
        cmp ebx, r15d
        jae ufmod_library_LBB2_198
        mov r10d, ebx
        mov rbx, qword[rbp - 48]
        movzx r10d, byte[rbx + r10]
        shl r10d, 8
ufmod_library_LBB2_198:
        or r10d, r11d
        or ecx, edx
        shl r10d, 16
        or r10d, ecx
        mov dword[r8 + rsi + 8], r10d
        lea ecx, [rdi + r9]
        add ecx, 12
        cmp ecx, r15d
        jae ufmod_library_LBB2_199
        mov ecx, ecx
        mov r11, qword[rbp - 48]
        mov cl, byte[r11 + rcx]
        and cl, 1
        jmp ufmod_library_LBB2_201
ufmod_library_LBB2_199:
        xor ecx, ecx
        mov r11, qword[rbp - 48]
ufmod_library_LBB2_201:
        lea edx, [rdi + r9]
        add edx, 13
        cmp edx, r15d
        jae ufmod_library_LBB2_202
        mov edx, edx
        mov dl, byte[r11 + rdx]
        add dl, dl
        jmp ufmod_library_LBB2_204
ufmod_library_LBB2_202:
        xor edx, edx
ufmod_library_LBB2_204:
        or dl, cl
        mov byte[r8 + rsi + 12], dl
        lea ecx, [rdi + r9]
        add ecx, 14
        cmp ecx, r15d
        jae ufmod_library_LBB2_205
        mov ecx, ecx
        mov cl, byte[r11 + rcx]
        jmp ufmod_library_LBB2_207
ufmod_library_LBB2_205:
        xor ecx, ecx
ufmod_library_LBB2_207:
        mov byte[r8 + rsi + 13], cl
        lea ecx, [rdi + r9]
        add ecx, 15
        cmp ecx, r15d
        jae ufmod_library_LBB2_208
        mov ecx, ecx
        mov cl, byte[r11 + rcx]
        jmp ufmod_library_LBB2_210
ufmod_library_LBB2_208:
        xor ecx, ecx
ufmod_library_LBB2_210:
        mov byte[r8 + rsi + 14], cl
        lea ecx, [rdi + r9]
        add ecx, 16
        cmp ecx, r15d
        jae ufmod_library_LBB2_211
        mov ecx, ecx
        mov cl, byte[r11 + rcx]
        jmp ufmod_library_LBB2_213
ufmod_library_LBB2_211:
        xor ecx, ecx
ufmod_library_LBB2_213:
        mov byte[r8 + rsi + 15], cl
        add r9d, dword[rbp - 120]
        add rsi, 16
        jmp ufmod_library_LBB2_110
ufmod_library_LBB2_111:
        mov ecx, dword[rbp - 152]
        shl rcx, 2
        mov eax, edi
        mov esi, r9d
        add rsi, rax
        xor eax, eax
        movss xmm0, dword[ufmod_library_LCPI2_3]
        xor edi, edi
ufmod_library_LBB2_112:
        cmp rcx, rax
        je ufmod_library_LBB2_113
        lea r10, [rsi + rax]
        xor r8d, r8d
        mov r9d, 0
        cmp r10d, r15d
        jae ufmod_library_LBB2_216
        mov r9d, r10d
        movzx r9d, byte[r11 + r9]
ufmod_library_LBB2_216:
        lea r10, [rsi + rax]
        inc r10
        cmp r10d, r15d
        jae ufmod_library_LBB2_218
        mov r8d, r10d
        movzx r8d, byte[r11 + r8]
        shl r8d, 8
ufmod_library_LBB2_218:
        lea rbx, [rsi + rax]
        add rbx, 2
        xor r10d, r10d
        mov r11d, 0
        cmp ebx, r15d
        jae ufmod_library_LBB2_220
        mov r11d, ebx
        mov rbx, qword[rbp - 48]
        movzx r11d, byte[rbx + r11]
ufmod_library_LBB2_220:
        lea rbx, [rsi + rax]
        add rbx, 3
        cmp ebx, r15d
        jae ufmod_library_LBB2_222
        mov r10d, ebx
        mov rbx, qword[rbp - 48]
        movzx r10d, byte[rbx + r10]
        shl r10d, 8
ufmod_library_LBB2_222:
        or r10d, r11d
        or r8d, r9d
        shl r10d, 16
        or r10d, r8d
        movd xmm1, r10d
        mulss xmm1, xmm0
        cvttss2si r8d, xmm1
        mov r9, qword[r12 + 32]
        mov word[r9 + rdi], r8w
        add rdi, 2
        add rax, 4
        mov r11, qword[rbp - 48]
        jmp ufmod_library_LBB2_112
ufmod_library_LBB2_113:
        mov esi, dword[rbp - 136]
        cmp si, 256
        mov ecx, 256
        cmovb ecx, esi
        movzx ecx, cx
        add edx, eax
        xor eax, eax
ufmod_library_LBB2_114:
        cmp rcx, rax
        je ufmod_library_LBB2_851
        cmp edx, r15d
        jae ufmod_library_LBB2_116
        mov esi, edx
        mov sil, byte[r11 + rsi]
        jmp ufmod_library_LBB2_224
ufmod_library_LBB2_116:
        xor esi, esi
ufmod_library_LBB2_224:
        mov byte[r12 + rax + 72], sil
        add edx, 2
        inc rax
        jmp ufmod_library_LBB2_114
ufmod_library_LBB2_45:
        xor ecx, ecx
ufmod_library_LBB2_48:
        mov r11, qword[rbp - 56]
        jmp ufmod_library_LBB2_49
ufmod_library_LBB2_28:
        movzx edx, byte[r8 + 13]
        shl edx, 8
        or edx, esi
        xor esi, esi
        cmp r15d, 15
        jb ufmod_library_LBB2_29
        mov cl, byte[r8 + 14]
        je ufmod_library_LBB2_32
        movzx esi, byte[r8 + 15]
        shl esi, 8
        jmp ufmod_library_LBB2_32
ufmod_library_LBB2_23:
        mov dword[rbp - 68], 0
        xor r10d, r10d
        mov dword[rbp - 120], 0
        mov r8, qword[rbp - 48]
        jmp ufmod_library_LBB2_18
ufmod_library_LBB2_235:
        xor edx, edx
        jmp ufmod_library_LBB2_237
ufmod_library_LBB2_50:
        movzx ecx, byte[rsi + 23]
        shl ecx, 8
        movzx r8d, r8w
        or r8d, ecx
        mov r11, qword[rbp - 56]
        mov dword[rbp - 144], r8d
        mov word[r11 + 68], r8w
        cmp r15d, 25
        jbe ufmod_library_LBB2_51
        mov r8b, byte[rsi + 25]
        mov byte[r11 + 70], r8b
        cmp r15d, 26
        je ufmod_library_LBB2_53
        mov cl, byte[rsi + 26]
        mov byte[r11 + 328], cl
        cmp r15d, 27
        jbe ufmod_library_LBB2_55
        mov cl, byte[rsi + 27]
        mov byte[r11 + 330], cl
        cmp r15d, 28
        je ufmod_library_LBB2_57
        mov cl, byte[rsi + 28]
        mov byte[r11 + 331], cl
        cmp r15d, 29
        jbe ufmod_library_LBB2_59
        mov cl, byte[rsi + 29]
        mov byte[r11 + 332], cl
        cmp r15d, 30
        je ufmod_library_LBB2_60
        mov cl, byte[rsi + 30]
        mov esi, ecx
        and sil, 1
        mov byte[r11 + 589], sil
        shr cl, 1
        and cl, 1
        jmp ufmod_library_LBB2_63
ufmod_library_LBB2_29:
        xor ecx, ecx
        jmp ufmod_library_LBB2_32
ufmod_library_LBB2_599:
        xor eax, eax
        mov rsi, qword[rbp - 56]
ufmod_library_LBB2_600:
        cmp rax, 32
        je ufmod_library_LBB2_601
        movzx ecx, byte[rbp + rax - 320]
        cmp rcx, 8
        mov edx, 204
        cmovb edx, r13d
        movzx ecx, byte[rbp + rcx - 208]
        mov byte[rsi + rcx + 333], dl
        inc rax
        jmp ufmod_library_LBB2_600
ufmod_library_LBB2_601:
        mov r12, qword[rbp - 56]
        jmp ufmod_library_LBB2_591
ufmod_library_LBB2_898:
        ud2
ufmod_library_LBB2_604:
        push 32
        pop rdx
ufmod_library_LBB2_607:
        mov rdi, rbx
        call memcpy
        xor eax, eax
ufmod_library_LBB2_608:
        cmp rax, 32
        je ufmod_library_LBB2_609
        movzx edx, byte[rbp + rax - 320]
        mov ecx, r13d
        cmp rdx, 8
        jb ufmod_library_LBB2_612
        mov ecx, 204
ufmod_library_LBB2_612:
        movzx edx, byte[rbp + rdx - 208]
        mov sil, byte[rbx + rdx]
        mov edi, esi
        and dil, 15
        movzx edi, dil
        imul edi, edi, 17
        test sil, 32
        cmove edi, ecx
        mov byte[rbx + rdx], dil
        inc rax
        jmp ufmod_library_LBB2_608
ufmod_library_LBB2_609:
        mov r12, qword[rbp - 56]
        mov ebx, dword[rbp - 124]
        jmp ufmod_library_LBB2_590
xm_size_for_context:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        pop rbp
        ret
xm_load_mod:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r12d, edx
        mov byte[rdi + 589], 1
        mov word[rdi + 330], 32006
        mov byte[rdi + 332], 64
        movzx r9d, byte[rcx + 18]
        mov byte[rdi + 70], r9b
        movzx eax, word[rcx + 12]
        mov qword[rbp - 96], rax
        mov word[rdi + 66], ax
        movzx eax, word[rcx + 5]
        movzx edx, byte[rcx + 7]
        shl edx, 16
        or edx, eax
        mov dword[rdi + 60], edx
        movzx r8d, word[rcx + 14]
        mov word[rdi + 68], r8w
        movzx eax, byte[rcx + 19]
        cmp r8w, ax
        jne ufmod_library_LBB4_89
        mov rbx, rdi
        mov byte[rdi + 71], al
        mov eax, r12d
        push 20
        pop r15
        push 104
        pop rcx
        xor edx, edx
        push 64
        pop r13
        xor edi, edi
        mov dword[rbp - 52], r12d
        mov qword[rbp - 48], rsi
        mov qword[rbp - 64], rbx
        mov qword[rbp - 80], r8
        mov qword[rbp - 88], r9
ufmod_library_LBB4_2:
        cmp rdi, r8
        je ufmod_library_LBB4_3
        mov r8, qword[rbx + 16]
        add r8, rcx
        xor r9d, r9d
ufmod_library_LBB4_6:
        cmp r9, 96
        je ufmod_library_LBB4_7
        mov word[r8 + 2*r9], di
        inc r9
        jmp ufmod_library_LBB4_6
ufmod_library_LBB4_7:
        lea r8, [r15 + 24]
        cmp r8, rax
        jae ufmod_library_LBB4_8
        mov r8b, byte[rsi + r8]
        mov r9b, -16
        cmp r8b, 15
        ja ufmod_library_LBB4_13
        lea r9d, [r8 + r8]
        cmp r8b, 7
        jbe ufmod_library_LBB4_13
        or r9b, -32
        jmp ufmod_library_LBB4_13
ufmod_library_LBB4_8:
        xor r9d, r9d
ufmod_library_LBB4_13:
        mov r8, rdi
        shl r8, 4
        add r8, qword[rbx + 24]
        mov byte[r8 + 14], r9b
        lea r9, [r15 + 25]
        xor r11d, r11d
        mov r10d, 0
        cmp r9, rax
        jae ufmod_library_LBB4_15
        mov rsi, qword[rbp - 48]
        mov r10b, byte[rsi + r9]
ufmod_library_LBB4_15:
        movzx r9d, r10b
        cmp r9b, 64
        cmovae r9d, r13d
        mov r10b, byte[r8 + 12]
        add r9b, r9b
        and r10b, 1
        or r10b, r9b
        mov byte[r8 + 12], r10b
        mov byte[r8 + 13], -128
        lea r9, [r15 + 22]
        cmp r9, rax
        jae ufmod_library_LBB4_17
        mov rsi, qword[rbp - 48]
        movzx r11d, byte[rsi + r9]
        shl r11d, 8
ufmod_library_LBB4_17:
        lea rbx, [r15 + 23]
        xor r10d, r10d
        mov r9d, 0
        cmp rbx, rax
        jae ufmod_library_LBB4_19
        mov rsi, qword[rbp - 48]
        movzx r9d, byte[rsi + rbx]
ufmod_library_LBB4_19:
        or r9d, r11d
        add r9d, r9d
        mov dword[r8 + 4], r9d
        mov dword[r8], r9d
        lea r11, [r15 + 26]
        cmp r11, rax
        jae ufmod_library_LBB4_21
        mov rsi, qword[rbp - 48]
        movzx r10d, byte[rsi + r11]
        shl r10d, 8
ufmod_library_LBB4_21:
        lea r14, [r15 + 27]
        xor ebx, ebx
        mov r11d, 0
        cmp r14, rax
        jae ufmod_library_LBB4_23
        mov rsi, qword[rbp - 48]
        movzx r11d, byte[rsi + r14]
ufmod_library_LBB4_23:
        lea r14, [r15 + 28]
        cmp r14, rax
        jae ufmod_library_LBB4_25
        mov rsi, qword[rbp - 48]
        movzx ebx, byte[rsi + r14]
        shl ebx, 8
ufmod_library_LBB4_25:
        lea r12, [r15 + 29]
        xor r14d, r14d
        cmp r12, rax
        jae ufmod_library_LBB4_27
        mov rsi, qword[rbp - 48]
        movzx r14d, byte[rsi + r12]
ufmod_library_LBB4_27:
        or r14d, ebx
        cmp r14d, 2
        jb ufmod_library_LBB4_29
        or r11d, r10d
        add r11d, r11d
        add r14d, r14d
        mov r10d, r9d
        sub r10d, r11d
        cmp r14d, r10d
        mov r10d, r14d
        cmova r10d, edx
        add r10d, r11d
        cmp r9d, r11d
        cmovb r10d, r9d
        mov dword[r8 + 4], r10d
        cmp r14d, r10d
        cmovb r10d, r14d
        mov dword[r8 + 8], r10d
ufmod_library_LBB4_29:
        add r15, 30
        inc rdi
        add rcx, 304
        mov r12d, dword[rbp - 52]
        mov rsi, qword[rbp - 48]
        mov rbx, qword[rbp - 64]
        mov r8, qword[rbp - 80]
        jmp ufmod_library_LBB4_2
ufmod_library_LBB4_3:
        cmp r12d, r15d
        jbe ufmod_library_LBB4_4
        mov eax, r15d
        and eax, -2
        mov al, byte[rsi + rax]
        movzx eax, al
        cmp al, -128
        mov ecx, 128
        cmovb ecx, eax
        movzx eax, cl
        jmp ufmod_library_LBB4_31
ufmod_library_LBB4_4:
        xor eax, eax
ufmod_library_LBB4_31:
        mov word[rbx + 64], ax
        mov edx, r15d
        or rdx, 1
        xor ecx, ecx
        mov edi, 0
        cmp edx, r12d
        jae ufmod_library_LBB4_33
        mov dil, byte[rsi + rdx]
ufmod_library_LBB4_33:
        movzx edx, dil
        cmp ax, dx
        cmova ecx, edx
        mov byte[rbx + 328], cl
        lea rdi, [rbx + 72]
        lea eax, [r15 + 2]
        add rsi, rax
        lea ecx, [r15 + 130]
        mov edx, 128
        cmp ecx, r12d
        jbe ufmod_library_LBB4_35
        xor ecx, ecx
        mov edx, r12d
        sub edx, eax
        cmovb edx, ecx
ufmod_library_LBB4_35:
        call memcpy
        xor eax, eax
        mov r9, qword[rbp - 88]
ufmod_library_LBB4_36:
        cmp r9, rax
        je ufmod_library_LBB4_37
        mov ecx, eax
        shr ecx, 1
        xor ecx, eax
        and cl, 1
        neg cl
        or cl, 1
        mov byte[rbx + rax + 333], cl
        inc rax
        jmp ufmod_library_LBB4_36
ufmod_library_LBB4_37:
        add r15d, 134
        xor r10d, r10d
        lea r14, [xm_load_mod.x]
        mov r11, qword[rbp - 48]
ufmod_library_LBB4_38:
        cmp r10, qword[rbp - 96]
        je ufmod_library_LBB4_39
        mov r13, qword[rbx]
        mov word[r13 + 4*r10 + 2], 64
        mov eax, r10d
        shl eax, 6
        mov word[r13 + 4*r10], ax
        mov ax, 64
        xor esi, esi
ufmod_library_LBB4_43:
        movzx ecx, si
        movzx eax, ax
        imul eax, r9d
        cmp eax, ecx
        jbe ufmod_library_LBB4_44
        mov dword[rbp - 68], esi
        xor eax, eax
        mov edx, 0
        cmp r15d, r12d
        jae ufmod_library_LBB4_47
        mov edx, r15d
        movzx edx, byte[r11 + rdx]
        shl edx, 8
ufmod_library_LBB4_47:
        lea esi, [r15 + 1]
        cmp esi, r12d
        jae ufmod_library_LBB4_49
        mov eax, esi
        movzx eax, byte[r11 + rax]
ufmod_library_LBB4_49:
        lea r8d, [r15 + 2]
        xor esi, esi
        mov edi, 0
        cmp r8d, r12d
        jae ufmod_library_LBB4_51
        mov edi, r8d
        movzx edi, byte[r11 + rdi]
        shl edi, 8
ufmod_library_LBB4_51:
        lea r8d, [r15 + 3]
        cmp r8d, r12d
        jae ufmod_library_LBB4_53
        mov esi, r8d
        movzx esi, byte[r11 + rsi]
ufmod_library_LBB4_53:
        movzx r8d, word[r13 + 4*r10]
        imul r8d, r9d
        lea r8, [r8 + 4*r8]
        mov r9, qword[rbp - 64]
        add r8, qword[r9 + 8]
        lea r12, [rcx + 4*rcx]
        add r12, r8
        or eax, edx
        shl eax, 16
        mov ecx, esi
        or ecx, edi
        or ecx, eax
        shr eax, 24
        and eax, -16
        mov edx, edi
        shr edx, 12
        or edx, eax
        mov byte[r12 + 1], dl
        shr edi, 8
        and dil, 15
        mov byte[r12 + 3], dil
        mov byte[r12 + 4], sil
        test ecx, 268369920
        je ufmod_library_LBB4_61
        shr ecx, 16
        and ecx, 4095
        mov al, -76
ufmod_library_LBB4_55:
        cmp ecx, 111
        jbe ufmod_library_LBB4_56
        inc ecx
        shr ecx, 1
        add al, 12
        jmp ufmod_library_LBB4_55
ufmod_library_LBB4_56:
        xor edx, edx
ufmod_library_LBB4_57:
        cmp rdx, 11
        je ufmod_library_LBB4_60
        cmp byte[rdx + r14], cl
        jbe ufmod_library_LBB4_60
        inc rdx
        jmp ufmod_library_LBB4_57
ufmod_library_LBB4_60:
        movzx eax, al
        sub edx, eax
        add dl, -3
        mov byte[r12], dl
ufmod_library_LBB4_61:
        mov rbx, r10
        mov rdi, r12
        call xm_load_mod_effect
        mov dl, byte[r12 + 3]
        cmp dl, 9
        jne ufmod_library_LBB4_63
        mov byte[r12 + 3], 51
        mov dl, 51
ufmod_library_LBB4_63:
        cmp byte[r12 + 1], 0
        mov r9, qword[rbp - 88]
        mov esi, dword[rbp - 68]
        je ufmod_library_LBB4_66
        cmp byte[r12], 0
        jne ufmod_library_LBB4_66
        mov byte[r12], 98
ufmod_library_LBB4_66:
        mov cl, byte[r12 + 4]
        movzx eax, dl
        test cl, cl
        mov r11, qword[rbp - 48]
        mov r10, rbx
        je ufmod_library_LBB4_67
        cmp dl, 8
        je ufmod_library_LBB4_80
        cmp eax, 37
        jne ufmod_library_LBB4_81
ufmod_library_LBB4_79:
        xor cl, 8
        mov byte[r12 + 4], cl
        jmp ufmod_library_LBB4_81
ufmod_library_LBB4_67:
        cmp dl, 43
        ja ufmod_library_LBB4_68
        mov rdx, 13219909338112
        bt rdx, rax
        jb ufmod_library_LBB4_75
        cmp rax, 8
        je ufmod_library_LBB4_80
        cmp rax, 37
        je ufmod_library_LBB4_79
ufmod_library_LBB4_68:
        lea ecx, [rax - 1]
        cmp ecx, 2
        jb ufmod_library_LBB4_75
        cmp eax, 5
        je ufmod_library_LBB4_76
        cmp eax, 6
        jne ufmod_library_LBB4_81
        mov byte[r12 + 3], 4
        jmp ufmod_library_LBB4_81
ufmod_library_LBB4_80:
        mov byte[r12 + 3], 40
        jmp ufmod_library_LBB4_81
ufmod_library_LBB4_75:
        mov byte[r12 + 3], 0
ufmod_library_LBB4_81:
        add r15d, 4
        inc esi
        movzx eax, word[r13 + 4*r10 + 2]
        mov r12d, dword[rbp - 52]
        jmp ufmod_library_LBB4_43
ufmod_library_LBB4_76:
        mov byte[r12 + 3], 3
        jmp ufmod_library_LBB4_81
ufmod_library_LBB4_44:
        inc r10
        mov rbx, qword[rbp - 64]
        jmp ufmod_library_LBB4_38
ufmod_library_LBB4_39:
        xor eax, eax
        mov r14, qword[rbp - 80]
ufmod_library_LBB4_40:
        cmp rax, r14
        je ufmod_library_LBB4_41
        mov ecx, dword[rbx + 56]
        mov rdx, rcx
        add rdx, rcx
        add rdx, qword[rbx + 32]
        mov rsi, qword[rbx + 24]
        mov r8, rax
        shl r8, 4
        lea rdi, [rsi + r8]
        mov esi, dword[rsi + r8 + 4]
        mov r8d, r15d
        xor r9d, r9d
ufmod_library_LBB4_83:
        cmp rsi, r9
        je ufmod_library_LBB4_84
        lea r10, [r8 + r9]
        cmp r10d, r12d
        jae ufmod_library_LBB4_86
        mov r10d, r10d
        movzx r10d, byte[r11 + r10]
        shl r10d, 8
        jmp ufmod_library_LBB4_88
ufmod_library_LBB4_86:
        xor r10d, r10d
ufmod_library_LBB4_88:
        mov word[rdx + 2*r9], r10w
        inc r9
        jmp ufmod_library_LBB4_83
ufmod_library_LBB4_84:
        add r15d, dword[rdi]
        mov dword[rdi], ecx
        add esi, ecx
        mov dword[rbx + 56], esi
        inc rax
        jmp ufmod_library_LBB4_40
ufmod_library_LBB4_41:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ufmod_library_LBB4_89:
        ud2
xm_dump_size:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi + 70]
        movzx ecx, byte[rdi + 71]
        imul ecx, ecx, 304
        movzx edx, word[rdi + 68]
        shl edx, 4
        add edx, ecx
        movzx ecx, word[rdi + 66]
        mov esi, dword[rdi + 56]
        mov r8d, dword[rdi + 60]
        movzx edi, word[rdi + 64]
        shl edi, 8
        lea r8d, [r8 + 4*r8]
        add r8d, 1136
        imul r8d, eax
        lea eax, [rdx + 4*rcx]
        lea eax, [rax + 2*rsi]
        add eax, edi
        add eax, r8d
        add eax, 616
        pop rbp
        ret
xm_reset_context:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov rdi, qword[rdi + 40]
        movzx eax, byte[rbx + 70]
        imul rdx, rax, 1136
        xor r14d, r14d
        xor esi, esi
        call memset
        movzx eax, byte[rbx + 70]
        mov ecx, 1089
ufmod_library_LBB6_1:
        cmp r14, rax
        jae ufmod_library_LBB6_2
        mov dl, byte[rbx + r14 + 333]
        mov rsi, qword[rbx + 40]
        mov byte[rsi + rcx], dl
        inc r14
        add rcx, 1136
        jmp ufmod_library_LBB6_1
ufmod_library_LBB6_2:
        mov rdi, qword[rbx + 48]
        movzx edx, word[rbx + 64]
        shl edx, 8
        xor esi, esi
        call memset
        xorps xmm0, xmm0
        movups dqword[rbx + 592], xmm0
        and qword[rbx + 608], 0
        mov al, byte[rbx + 332]
        mov byte[rbx + 602], al
        movzx eax, word[rbx + 330]
        mov word[rbx + 603], ax
        pop rbx
        pop r14
        pop rbp
        ret
xm_dump_context:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        movzx eax, byte[rdi + 70]
        xor ecx, ecx
        xorps xmm0, xmm0
        xor edx, edx
ufmod_library_LBB7_1:
        cmp rdx, rax
        jae ufmod_library_LBB7_2
        mov rsi, qword[rbx + 40]
        movups dqword[rsi + rcx], xmm0
        mov byte[rsi + rcx + 1092], 0
        and qword[rsi + rcx + 16], 0
        inc rdx
        add rcx, 1136
        jmp ufmod_library_LBB7_1
ufmod_library_LBB7_2:
        mov byte[rbx + 598], 0
        and dword[rbx + 592], 0
        mov rdi, rbx
        call xm_dump_size
        mov ecx, dword[rbx + 56]
        lea edx, [rcx - 2]
        dec ecx
ufmod_library_LBB7_3:
        cmp edx, -1
        je ufmod_library_LBB7_5
        mov rsi, qword[rbx + 32]
        mov edi, edx
        movzx edi, word[rsi + 2*rdi]
        sub word[rsi + 2*rcx], di
        dec edx
        dec rcx
        jmp ufmod_library_LBB7_3
ufmod_library_LBB7_5:
        movq xmm0, rbx
        pshufd xmm0, xmm0, 68
        movdqu xmm1, dqword[rbx]
        movdqu xmm2, dqword[rbx + 16]
        movdqu xmm3, dqword[rbx + 32]
        psubq xmm1, xmm0
        movdqu dqword[rbx], xmm1
        psubq xmm2, xmm0
        movdqu dqword[rbx + 16], xmm2
        psubq xmm3, xmm0
        movdqu dqword[rbx + 32], xmm3
        sub qword[rbx + 48], rbx
        mov edx, eax
        mov rdi, r14
        mov rsi, rbx
        call memcpy
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp xm_restore_context
xm_restore_context:
        test dil, 7
        jne ufmod_library_LBB8_4
        push rbp
        mov rbp, rsp
        movq xmm0, rdi
        pshufd xmm0, xmm0, 68
        movdqu xmm1, dqword[rdi]
        movdqu xmm2, dqword[rdi + 16]
        movdqu xmm3, dqword[rdi + 40]
        paddq xmm1, xmm0
        movdqu dqword[rdi], xmm1
        paddq xmm2, xmm0
        movdqu dqword[rdi + 16], xmm2
        mov rax, qword[rdi + 32]
        add rax, rdi
        mov qword[rdi + 32], rax
        paddq xmm3, xmm0
        movdqu dqword[rdi + 40], xmm3
        mov ecx, dword[rdi + 56]
        push 1
        pop rdx
ufmod_library_LBB8_2:
        cmp rdx, rcx
        jae ufmod_library_LBB8_5
        movzx esi, word[rax + 2*rdx - 2]
        add word[rax + 2*rdx], si
        inc rdx
        jmp ufmod_library_LBB8_2
ufmod_library_LBB8_5:
        mov rax, rdi
        pop rbp
        ret
ufmod_library_LBB8_4:
        ud2
xm_save_size:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi + 70]
        shl eax, 3
        mul dword[rdi + 60]
        jo ufmod_library_LBB9_11
        movzx ecx, word[rdi + 66]
        lea ecx, [8*rcx + 320]
        add ecx, eax
        jb ufmod_library_LBB9_11
        movzx eax, byte[rdi + 71]
        imul edx, eax, 304
        mov eax, ecx
        add rdx, rax
        mov rax, rdx
        shl rax, 31
        sar rax, 31
        cmp rax, rdx
        jne ufmod_library_LBB9_11
        test rax, rax
        js ufmod_library_LBB9_11
        movzx ecx, word[rdi + 68]
        imul ecx, ecx, 24
        add rax, rcx
        mov rcx, rax
        shl rcx, 31
        sar rcx, 31
        cmp rcx, rax
        jne ufmod_library_LBB9_11
        test rcx, rcx
        js ufmod_library_LBB9_11
        mov ecx, dword[rdi + 56]
        cmp ecx, 1073741824
        jae ufmod_library_LBB9_11
        shl ecx, 2
        add ecx, eax
        jb ufmod_library_LBB9_11
        movzx eax, word[rdi + 64]
        mov ecx, ecx
        lea rcx, [rcx + 2*rax]
        mov rax, rcx
        shl rax, 31
        sar rax, 31
        cmp rax, rcx
        jne ufmod_library_LBB9_11
        test rax, rax
        js ufmod_library_LBB9_11
        pop rbp
        ret
ufmod_library_LBB9_11:
        ud2
        align 4
ufmod_library_LCPI10_0:
        dd 0x38000000
xm_save_context:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rsi
        mov r14, rdi
        call xm_save_size
        mov edx, eax
        xor r15d, r15d
        mov rdi, rbx
        xor esi, esi
        call memset
        mov word[rbx], 40
        mov rax, -52273749126133428
        mov qword[rbx + 2], rax
        movzx eax, word[r14 + 64]
        mov qword[rbp - 88], rax
        mov word[rbx + 10], ax
        mov edi, dword[r14 + 60]
        mov dword[rbx + 12], edi
        mov eax, dword[r14 + 56]
        mov qword[rbp - 80], rax
        mov dword[rbx + 16], eax
        movzx r9d, word[r14 + 66]
        mov word[rbx + 20], r9w
        movzx eax, word[r14 + 68]
        mov qword[rbp - 72], rax
        mov word[rbx + 22], ax
        movzx esi, byte[r14 + 71]
        mov byte[rbx + 24], sil
        mov r8b, byte[r14 + 70]
        mov byte[rbx + 25], r8b
        mov al, byte[r14 + 328]
        mov byte[rbx + 26], al
        mov al, byte[r14 + 330]
        mov byte[rbx + 27], al
        mov al, byte[r14 + 331]
        mov byte[rbx + 28], al
        mov al, byte[r14 + 332]
        mov byte[rbx + 29], al
        mov al, byte[r14 + 590]
        add al, al
        or al, byte[r14 + 589]
        mov byte[rbx + 30], al
        mov dword[rbx + 31], 637600000
        mov byte[rbx + 35], 3
        movzx eax, r8b
ufmod_library_LBB10_1:
        cmp rax, r15
        je ufmod_library_LBB10_2
        mov cl, byte[r14 + r15 + 333]
        mov byte[rbx + r15 + 64], cl
        inc r15
        jmp ufmod_library_LBB10_1
ufmod_library_LBB10_2:
        add rbx, 320
        xor eax, eax
ufmod_library_LBB10_3:
        cmp r9, rax
        je ufmod_library_LBB10_4
        mov rcx, qword[r14]
        mov dl, byte[rcx + 4*rax]
        mov byte[rbx], dl
        mov dl, byte[rcx + 4*rax + 1]
        mov byte[rbx + 1], dl
        mov dl, byte[rcx + 4*rax + 2]
        mov byte[rbx + 2], dl
        mov cl, byte[rcx + 4*rax + 3]
        mov byte[rbx + 3], cl
        add rbx, 8
        inc rax
        jmp ufmod_library_LBB10_3
ufmod_library_LBB10_4:
        mov rax, qword[r14 + 8]
        xor r9d, r9d
ufmod_library_LBB10_5:
        cmp r9d, edi
        je ufmod_library_LBB10_10
        mov ecx, r8d
ufmod_library_LBB10_7:
        sub cl, 1
        jb ufmod_library_LBB10_8
        mov dl, byte[rax]
        mov byte[rbx], dl
        mov dl, byte[rax + 1]
        mov byte[rbx + 1], dl
        mov dl, byte[rax + 2]
        mov byte[rbx + 2], dl
        mov dl, byte[rax + 3]
        mov byte[rbx + 3], dl
        mov dl, byte[rax + 4]
        mov byte[rbx + 4], dl
        add rax, 5
        add rbx, 8
        jmp ufmod_library_LBB10_7
ufmod_library_LBB10_8:
        inc r9d
        jmp ufmod_library_LBB10_5
ufmod_library_LBB10_10:
        lea rdi, [rbx + 3]
        xor r8d, r8d
        mov r10d, 304
        xor r11d, r11d
ufmod_library_LBB10_11:
        cmp r11, rsi
        je ufmod_library_LBB10_12
        mov r15, qword[r14 + 16]
        imul r12, r11, 304
        lea rax, [r15 + r12]
        mov qword[rbp - 64], rax
        lea rax, [r15 + r12]
        add rax, 52
        mov qword[rbp - 56], rax
        mov r13, rdi
        xor eax, eax
ufmod_library_LBB10_20:
        cmp rax, 2
        je ufmod_library_LBB10_21
        cmp qword[rbp + 8*rax - 64], 0
        je ufmod_library_LBB10_28
        imul ecx, eax, 52
        xor edx, edx
ufmod_library_LBB10_26:
        mov r9, qword[rbp + 8*rax - 64]
        cmp rdx, 12
        je ufmod_library_LBB10_27
        mov r9b, byte[r9 + 4*rdx]
        mov byte[r13 + 4*rdx - 3], r9b
        mov r9, qword[rbp + 8*rax - 64]
        mov r9b, byte[r9 + 4*rdx + 1]
        mov byte[r13 + 4*rdx - 2], r9b
        mov r9, qword[rbp + 8*rax - 64]
        mov r9b, byte[r9 + 4*rdx + 2]
        mov byte[r13 + 4*rdx - 1], r9b
        mov byte[r13 + 4*rdx], 0
        inc rdx
        jmp ufmod_library_LBB10_26
ufmod_library_LBB10_27:
        mov dl, byte[r9 + 48]
        mov byte[rbx + rcx + 48], dl
        mov rdx, qword[rbp + 8*rax - 64]
        mov dl, byte[rdx + 49]
        mov byte[rbx + rcx + 49], dl
        mov rdx, qword[rbp + 8*rax - 64]
        mov dl, byte[rdx + 50]
        mov byte[rbx + rcx + 50], dl
        mov rdx, qword[rbp + 8*rax - 64]
        mov dl, byte[rdx + 51]
        mov byte[rbx + rcx + 51], dl
ufmod_library_LBB10_28:
        inc rax
        add r13, 52
        jmp ufmod_library_LBB10_20
ufmod_library_LBB10_21:
        mov al, byte[r15 + r12 + 296]
        mov byte[rbx + 104], al
        mov al, byte[r15 + r12 + 297]
        mov byte[rbx + 105], al
        mov al, byte[r15 + r12 + 298]
        mov byte[rbx + 106], al
        mov al, byte[r15 + r12 + 299]
        mov byte[rbx + 107], al
        mov al, byte[r15 + r12 + 300]
        mov byte[rbx + 108], al
        mov al, byte[r15 + r12 + 301]
        mov byte[rbx + 109], al
        add r15, r8
        push 56
        pop rax
ufmod_library_LBB10_22:
        cmp rax, 152
        je ufmod_library_LBB10_23
        movzx ecx, word[r15 + 2*rax - 8]
        mov word[rbx + 2*rax], cx
        inc rax
        jmp ufmod_library_LBB10_22
ufmod_library_LBB10_23:
        add rbx, r10
        inc r11
        add rdi, r10
        add r8, r10
        jmp ufmod_library_LBB10_11
ufmod_library_LBB10_12:
        mov rdx, qword[rbp - 72]
        shl edx, 4
        xor eax, eax
        mov rdi, qword[rbp - 80]
ufmod_library_LBB10_13:
        cmp rdx, rax
        je ufmod_library_LBB10_14
        mov rsi, qword[r14 + 24]
        mov cl, byte[rsi + rax]
        mov byte[rbx], cl
        mov cl, byte[rsi + rax + 1]
        mov byte[rbx + 1], cl
        mov cl, byte[rsi + rax + 2]
        mov byte[rbx + 2], cl
        mov cl, byte[rsi + rax + 3]
        mov byte[rbx + 3], cl
        mov cl, byte[rsi + rax + 4]
        mov byte[rbx + 4], cl
        mov cl, byte[rsi + rax + 5]
        mov byte[rbx + 5], cl
        mov cl, byte[rsi + rax + 6]
        mov byte[rbx + 6], cl
        mov cl, byte[rsi + rax + 7]
        mov byte[rbx + 7], cl
        mov cl, byte[rsi + rax + 8]
        mov byte[rbx + 8], cl
        mov cl, byte[rsi + rax + 9]
        mov byte[rbx + 9], cl
        mov cl, byte[rsi + rax + 10]
        mov byte[rbx + 10], cl
        mov cl, byte[rsi + rax + 11]
        mov byte[rbx + 11], cl
        mov cl, byte[rsi + rax + 12]
        and cl, 1
        mov byte[rbx + 12], cl
        mov cl, byte[rsi + rax + 12]
        shr cl, 1
        mov byte[rbx + 13], cl
        mov cl, byte[rsi + rax + 13]
        mov byte[rbx + 14], cl
        mov cl, byte[rsi + rax + 14]
        mov byte[rbx + 15], cl
        mov cl, byte[rsi + rax + 15]
        mov byte[rbx + 16], cl
        add rbx, 24
        add rax, 16
        jmp ufmod_library_LBB10_13
ufmod_library_LBB10_14:
        xor eax, eax
        movss xmm0, dword[ufmod_library_LCPI10_0]
        mov rsi, qword[rbp - 88]
ufmod_library_LBB10_15:
        cmp rdi, rax
        je ufmod_library_LBB10_16
        mov rcx, qword[r14 + 32]
        movsx edx, word[rcx + 2*rax]
        cvtsi2ss xmm1, edx
        mulss xmm1, xmm0
        movd edx, xmm1
        mov byte[rbx], dl
        movsx edx, word[rcx + 2*rax]
        cvtsi2ss xmm1, edx
        mulss xmm1, xmm0
        movd edx, xmm1
        mov byte[rbx + 1], dh
        movsx edx, word[rcx + 2*rax]
        cvtsi2ss xmm1, edx
        mulss xmm1, xmm0
        movd edx, xmm1
        shr edx, 16
        mov byte[rbx + 2], dl
        movsx ecx, word[rcx + 2*rax]
        cvtsi2ss xmm1, ecx
        mulss xmm1, xmm0
        movd ecx, xmm1
        shr ecx, 24
        mov byte[rbx + 3], cl
        add rbx, 4
        inc rax
        jmp ufmod_library_LBB10_15
ufmod_library_LBB10_16:
        xor eax, eax
ufmod_library_LBB10_17:
        cmp rsi, rax
        je ufmod_library_LBB10_18
        mov cl, byte[r14 + rax + 72]
        mov byte[rbx + 2*rax], cl
        mov byte[rbx + 2*rax + 1], 0
        inc rax
        jmp ufmod_library_LBB10_17
ufmod_library_LBB10_18:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
ufmod_library_LCPI11_0:
        dd 0x45900000
ufmod_library_LCPI11_1:
        dd 0x44400000
ufmod_library_LCPI11_2:
        dd 0x4602ac00
ufmod_library_LCPI11_3:
        dd 0xc1400000
ufmod_library_LCPI11_4:
        dd 0x42d60000
ufmod_library_LCPI11_5:
        dd 0x4bd87c3a
ufmod_library_LCPI11_6:
        dd 0x30000000
ufmod_library_LCPI11_7:
        dd 0x3f800000
        align 16
ufmod_library_LCPI11_8:
        dd 0x3b800000
        dd 0x3b800000
        db 4 dup 0
        db 4 dup 0
xm_tick:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov al, byte[rdi + 598]
        cmp al, byte[rdi + 603]
        jae ufmod_library_LBB11_2
        test al, al
        je ufmod_library_LBB11_3
        jmp ufmod_library_LBB11_31
ufmod_library_LBB11_2:
        mov byte[rbx + 598], 0
        inc byte[rbx + 600]
ufmod_library_LBB11_3:
        mov al, byte[rbx + 601]
        test al, al
        je ufmod_library_LBB11_5
        cmp byte[rbx + 600], al
        jbe ufmod_library_LBB11_31
ufmod_library_LBB11_5:
        and word[rbx + 600], 0
        mov ecx, 607
        cmp byte[rbx + 606], 0
        je ufmod_library_LBB11_8
ufmod_library_LBB11_6:
        movzx eax, byte[rbx + rcx]
        mov word[rbx + 596], ax
ufmod_library_LBB11_7:
        and word[rbx + 605], 0
        mov cl, byte[rbx + 608]
        mov byte[rbx + 599], cl
        mov byte[rbx + 608], 0
        jmp ufmod_library_LBB11_11
ufmod_library_LBB11_8:
        movzx eax, word[rbx + 596]
        cmp byte[rbx + 605], 0
        je ufmod_library_LBB11_10
        inc eax
        mov word[rbx + 596], ax
        mov ecx, 328
        cmp ax, word[rbx + 64]
        jae ufmod_library_LBB11_6
        jmp ufmod_library_LBB11_7
ufmod_library_LBB11_10:
        mov cl, byte[rbx + 599]
ufmod_library_LBB11_11:
        mov rdx, qword[rbx]
        mov r14, qword[rbx + 40]
        movzx eax, ax
        movzx esi, byte[rbx + rax + 72]
        movzx eax, byte[rbx + 70]
        mov qword[rbp - 56], rdx
        mov qword[rbp - 48], rsi
        movzx edx, word[rdx + 4*rsi]
        movzx ecx, cl
        add rcx, rdx
        imul rcx, rax
        lea r13, [rcx + 4*rcx]
        add r13, qword[rbx + 8]
        xor r12d, r12d
        xor r15d, r15d
ufmod_library_LBB11_12:
        cmp r15b, al
        jae ufmod_library_LBB11_23
        mov qword[r14 + 16], r13
        cmp byte[r13 + 3], 45
        je ufmod_library_LBB11_15
        mov rdi, rbx
        mov rsi, r14
        call xm_handle_pattern_slot
ufmod_library_LBB11_15:
        cmp byte[r14 + 1110], 0
        setne al
        cmp byte[r14 + 1122], 1
        jne ufmod_library_LBB11_17
        movsx ecx, byte[r14 + 1105]
        xor edx, edx
        mov byte[r14 + 1105], dl
        mov byte[r14 + 1118], dl
        add word[r14 + 1072], cx
        and word[r14 + 1122], 0
ufmod_library_LBB11_17:
        cmp byte[r14 + 1119], 1
        jne ufmod_library_LBB11_20
        mov rcx, qword[r14 + 16]
        movzx edx, byte[rcx + 3]
        cmp edx, 26
        ja ufmod_library_LBB11_21
        mov esi, 71303248
        bt esi, edx
        jae ufmod_library_LBB11_21
ufmod_library_LBB11_20:
        or r12b, al
        inc r15b
        add r14, 1136
        add r13, 5
        mov al, byte[rbx + 70]
        jmp ufmod_library_LBB11_12
ufmod_library_LBB11_21:
        mov cl, byte[rcx + 2]
        and cl, -16
        cmp cl, -80
        je ufmod_library_LBB11_20
        mov byte[r14 + 1118], 0
        jmp ufmod_library_LBB11_20
ufmod_library_LBB11_23:
        mov al, byte[rbx + 599]
        test r12b, 1
        jne ufmod_library_LBB11_25
        movzx eax, al
        movzx ecx, word[rbx + 596]
        shl ecx, 8
        add rcx, qword[rbx + 48]
        mov dl, byte[rax + rcx]
        lea esi, [rdx + 1]
        mov byte[rax + rcx], sil
        mov byte[rbx + 609], dl
        mov al, byte[rbx + 599]
ufmod_library_LBB11_25:
        inc al
        mov byte[rbx + 599], al
        cmp byte[rbx + 606], 0
        jne ufmod_library_LBB11_31
        cmp byte[rbx + 605], 0
        jne ufmod_library_LBB11_31
        test al, al
        je ufmod_library_LBB11_29
        movzx eax, al
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        cmp word[rcx + 4*rdx + 2], ax
        ja ufmod_library_LBB11_31
ufmod_library_LBB11_29:
        mov al, byte[rbx + 608]
        mov byte[rbx + 599], al
        mov byte[rbx + 608], 0
        mov eax, dword[rbx + 596]
        inc eax
        mov word[rbx + 596], ax
        cmp ax, word[rbx + 64]
        jb ufmod_library_LBB11_31
        movzx eax, byte[rbx + 328]
        mov word[rbx + 596], ax
ufmod_library_LBB11_31:
        lea rax, [rbx + 602]
        mov qword[rbp - 48], rax
        mov r15d, 1086
        xor r13d, r13d
        xor ecx, ecx
ufmod_library_LBB11_32:
        movzx eax, byte[rbx + 70]
        cmp rcx, rax
        jae ufmod_library_LBB11_155
        mov qword[rbp - 56], rcx
        mov r14, qword[rbx + 40]
        lea r12, [r14 + r15]
        add r12, -1086
        mov rdi, r12
        call xm_tick_envelopes
        cmp byte[rbx + 598], 0
        jne ufmod_library_LBB11_35
        cmp byte[rbx + 600], 0
        je ufmod_library_LBB11_142
ufmod_library_LBB11_35:
        mov rax, qword[r14 + r15 - 1070]
        movzx eax, byte[rax + 2]
        mov ecx, eax
        shr ecx, 4
        cmp ecx, 15
        je ufmod_library_LBB11_49
        cmp ecx, 7
        je ufmod_library_LBB11_47
        cmp ecx, 11
        je ufmod_library_LBB11_42
        lea rdi, [r14 + r15]
        add rdi, 2
        cmp ecx, 13
        je ufmod_library_LBB11_44
        cmp ecx, 14
        je ufmod_library_LBB11_43
        cmp ecx, 6
        jne ufmod_library_LBB11_50
        lea rdi, [r14 + r15]
        mov byte[r14 + r15 + 1], 0
        and al, 15
        jmp ufmod_library_LBB11_48
ufmod_library_LBB11_42:
        lea r13, [r14 + r15]
        add r13, 30
        and al, 15
        movzx esi, al
        mov rdi, r13
        call UPDATE_EFFECT_MEMORY_XY
        mov byte[r13 + 3], 0
        xor r13d, r13d
        mov rdi, r12
        call xm_vibrato
        jmp ufmod_library_LBB11_50
ufmod_library_LBB11_43:
        shl al, 4
        jmp ufmod_library_LBB11_45
ufmod_library_LBB11_44:
        and al, 15
ufmod_library_LBB11_45:
        movzx esi, al
        mov edx, 255
        jmp ufmod_library_LBB11_46
ufmod_library_LBB11_47:
        lea rdi, [r14 + r15]
        mov byte[r14 + r15 + 1], 0
        shl al, 4
ufmod_library_LBB11_48:
        movzx esi, al
        push 64
        pop rdx
ufmod_library_LBB11_46:
        call xm_param_slide
ufmod_library_LBB11_50:
        mov rax, qword[r14 + r15 - 1070]
        movzx ecx, byte[rax + 3]
        cmp ecx, 49
        je ufmod_library_LBB11_114
        cmp ecx, 1
        je ufmod_library_LBB11_94
        cmp ecx, 2
        je ufmod_library_LBB11_127
        cmp ecx, 3
        je ufmod_library_LBB11_89
        cmp ecx, 4
        je ufmod_library_LBB11_87
        cmp ecx, 5
        je ufmod_library_LBB11_89
        cmp ecx, 6
        je ufmod_library_LBB11_88
        cmp ecx, 7
        je ufmod_library_LBB11_98
        cmp ecx, 10
        je ufmod_library_LBB11_90
        cmp ecx, 17
        je ufmod_library_LBB11_117
        cmp ecx, 20
        je ufmod_library_LBB11_121
        cmp ecx, 22
        je ufmod_library_LBB11_87
        cmp ecx, 23
        je ufmod_library_LBB11_123
        cmp ecx, 24
        je ufmod_library_LBB11_107
        cmp ecx, 25
        je ufmod_library_LBB11_99
        cmp ecx, 26
        je ufmod_library_LBB11_79
        cmp ecx, 27
        je ufmod_library_LBB11_106
        cmp ecx, 28
        je ufmod_library_LBB11_79
        cmp ecx, 29
        je ufmod_library_LBB11_119
        cmp ecx, 31
        je ufmod_library_LBB11_79
        cmp ecx, 32
        je ufmod_library_LBB11_115
        cmp ecx, 41
        je ufmod_library_LBB11_109
        cmp ecx, 44
        je ufmod_library_LBB11_96
        cmp ecx, 45
        je ufmod_library_LBB11_104
        cmp ecx, 47
        je ufmod_library_LBB11_101
        cmp ecx, 48
        je ufmod_library_LBB11_102
        test ecx, ecx
        jne ufmod_library_LBB11_142
        mov al, byte[rax + 4]
        test al, al
        je ufmod_library_LBB11_142
        movzx edx, al
        jmp ufmod_library_LBB11_103
ufmod_library_LBB11_49:
        mov rdi, rbx
        mov rsi, r12
        call xm_tone_portamento
        jmp ufmod_library_LBB11_50
ufmod_library_LBB11_79:
        movzx eax, byte[r14 + r15 + 41]
        cmp eax, 16
        jb ufmod_library_LBB11_82
        mov edx, eax
        and edx, 15
        je ufmod_library_LBB11_82
        not eax
        test al, -16
        sete al
        cmp edx, 15
        sete dl
        or dl, al
        jne ufmod_library_LBB11_142
ufmod_library_LBB11_82:
        cmp cl, 26
        jne ufmod_library_LBB11_84
        mov byte[r14 + r15 + 33], 1
        mov rdi, r12
        call xm_vibrato
        mov rax, qword[r14 + r15 - 1070]
        mov cl, byte[rax + 3]
ufmod_library_LBB11_84:
        cmp cl, 28
        jne ufmod_library_LBB11_86
        mov rdi, rbx
        mov rsi, r12
        call xm_tone_portamento
ufmod_library_LBB11_86:
        mov rdi, r12
        call xm_volume_slide_s3m
        jmp ufmod_library_LBB11_142
ufmod_library_LBB11_87:
        lea rdi, [r14 + r15]
        add rdi, 30
        movzx esi, byte[rax + 4]
        call UPDATE_EFFECT_MEMORY_XY
ufmod_library_LBB11_88:
        mov byte[r14 + r15 + 33], 1
        mov rdi, r12
        call xm_vibrato
        mov rax, qword[r14 + r15 - 1070]
        cmp byte[rax + 3], 6
        je ufmod_library_LBB11_90
        jmp ufmod_library_LBB11_142
ufmod_library_LBB11_89:
        mov rdi, rbx
        mov rsi, r12
        call xm_tone_portamento
        mov rax, qword[r14 + r15 - 1070]
        cmp byte[rax + 3], 5
        jne ufmod_library_LBB11_142
ufmod_library_LBB11_90:
        mov al, byte[rax + 4]
        test al, al
        je ufmod_library_LBB11_92
        mov byte[r14 + r15 + 7], al
        jmp ufmod_library_LBB11_93
ufmod_library_LBB11_92:
        mov al, byte[r14 + r15 + 7]
ufmod_library_LBB11_93:
        lea rdi, [r14 + r15]
        mov byte[r14 + r15 + 1], 0
        movzx esi, al
        jmp ufmod_library_LBB11_136
ufmod_library_LBB11_94:
        mov al, byte[rax + 4]
        test al, al
        je ufmod_library_LBB11_129
        mov byte[r14 + r15 + 12], al
        jmp ufmod_library_LBB11_130
ufmod_library_LBB11_96:
        mov cl, byte[rbx + 598]
        cmp cl, byte[rax + 4]
        jne ufmod_library_LBB11_142
        mov byte[r14 + r15], 0
        jmp ufmod_library_LBB11_142
ufmod_library_LBB11_98:
        lea r13, [r14 + r15]
        add r13, 27
        movzx esi, byte[rax + 4]
        mov rdi, r13
        call UPDATE_EFFECT_MEMORY_XY
        movzx esi, byte[r13]
        xor r13d, r13d
        mov rdi, r12
        call xm_tremolo
        jmp ufmod_library_LBB11_142
ufmod_library_LBB11_99:
        mov al, byte[rax + 4]
        test al, al
        je ufmod_library_LBB11_131
        mov byte[r14 + r15 + 11], al
        jmp ufmod_library_LBB11_132
ufmod_library_LBB11_101:
        movzx esi, byte[r14 + r15 + 41]
        mov rdi, r12
        call xm_tremolo
        sar byte[r14 + r15 + 1], 1
        jmp ufmod_library_LBB11_142
ufmod_library_LBB11_102:
        movzx edx, byte[r14 + r15 + 41]
ufmod_library_LBB11_103:
        mov rdi, rbx
        mov rsi, r12
        call xm_arpeggio
        jmp ufmod_library_LBB11_142
ufmod_library_LBB11_104:
        mov cl, byte[rbx + 598]
        cmp cl, byte[rax + 4]
        jne ufmod_library_LBB11_142
        mov rdi, rbx
        mov rsi, r12
        call xm_handle_pattern_slot
        mov rdi, r12
        call xm_trigger_instrument
        mov rax, qword[r14 + r15 - 1070]
        cmp byte[rax], 0
        jns ufmod_library_LBB11_112
        jmp ufmod_library_LBB11_113
ufmod_library_LBB11_106:
        movzx edx, byte[r14 + r15 + 21]
        jmp ufmod_library_LBB11_116
ufmod_library_LBB11_107:
        movzx eax, byte[r14 + r15 + 41]
        cmp ax, 223
        ja ufmod_library_LBB11_142
        movzx esi, ax
        shl esi, 2
        jmp ufmod_library_LBB11_125
ufmod_library_LBB11_109:
        mov cl, byte[rax + 4]
        test cl, cl
        je ufmod_library_LBB11_156
        movzx eax, byte[rbx + 598]
        div cl
        movzx eax, ah
        test al, al
        jne ufmod_library_LBB11_142
        mov rdi, r12
        call xm_trigger_instrument
ufmod_library_LBB11_112:
        mov rdi, rbx
        mov rsi, r12
        call xm_trigger_note
ufmod_library_LBB11_113:
        mov rdi, r12
        call xm_tick_envelopes
        jmp ufmod_library_LBB11_142
ufmod_library_LBB11_114:
        movzx esi, byte[r14 + r15 + 41]
        jmp ufmod_library_LBB11_139
ufmod_library_LBB11_115:
        movzx edx, byte[r14 + r15 + 41]
ufmod_library_LBB11_116:
        mov rdi, rbx
        mov rsi, r12
        call xm_multi_retrig_note
        jmp ufmod_library_LBB11_142
ufmod_library_LBB11_117:
        mov al, byte[rax + 4]
        test al, al
        je ufmod_library_LBB11_134
        mov byte[r14 + r15 + 10], al
        jmp ufmod_library_LBB11_135
ufmod_library_LBB11_119:
        mov al, byte[rax + 4]
        test al, al
        je ufmod_library_LBB11_137
        mov byte[r14 + r15 + 38], al
        jmp ufmod_library_LBB11_138
ufmod_library_LBB11_121:
        mov cl, byte[rbx + 598]
        cmp cl, byte[rax + 4]
        jne ufmod_library_LBB11_142
        mov rdi, r12
        call xm_key_off
        jmp ufmod_library_LBB11_142
ufmod_library_LBB11_123:
        movzx eax, byte[r14 + r15 + 41]
        cmp ax, 223
        ja ufmod_library_LBB11_142
        movzx eax, ax
        shl eax, 2
        neg eax
        movsx esi, ax
ufmod_library_LBB11_125:
        mov rdi, r12
        push 2
        jmp ufmod_library_LBB11_126
ufmod_library_LBB11_127:
        mov al, byte[rax + 4]
        test al, al
        je ufmod_library_LBB11_140
        mov byte[r14 + r15 + 13], al
        jmp ufmod_library_LBB11_141
ufmod_library_LBB11_129:
        mov al, byte[r14 + r15 + 12]
ufmod_library_LBB11_130:
        movzx eax, al
        shl eax, 2
        neg eax
        movsx esi, ax
        mov rdi, r12
        push 1
ufmod_library_LBB11_126:
        pop rdx
        call xm_pitch_slide
        jmp ufmod_library_LBB11_142
ufmod_library_LBB11_131:
        mov al, byte[r14 + r15 + 11]
ufmod_library_LBB11_132:
        lea rdi, [r14 + r15]
        add rdi, 2
        movzx esi, al
        mov edx, 255
        jmp ufmod_library_LBB11_133
ufmod_library_LBB11_134:
        mov al, byte[r14 + r15 + 10]
ufmod_library_LBB11_135:
        movzx esi, al
        mov rdi, qword[rbp - 48]
ufmod_library_LBB11_136:
        push 64
        pop rdx
ufmod_library_LBB11_133:
        call xm_param_slide
        jmp ufmod_library_LBB11_142
ufmod_library_LBB11_137:
        mov al, byte[r14 + r15 + 38]
ufmod_library_LBB11_138:
        movzx esi, al
ufmod_library_LBB11_139:
        mov rdi, r12
        call xm_tremor
        jmp ufmod_library_LBB11_142
ufmod_library_LBB11_140:
        mov al, byte[r14 + r15 + 13]
ufmod_library_LBB11_141:
        movzx eax, al
        shl eax, 2
        movsx ecx, byte[r14 + r15 + 19]
        mov byte[r14 + r15 + 19], r13b
        mov byte[r14 + r15 + 32], r13b
        add ax, word[r14 + r15 - 14]
        add eax, ecx
        mov word[r14 + r15 - 14], ax
ufmod_library_LBB11_142:
        movzx eax, word[r14 + r15 - 14]
        test ax, ax
        je ufmod_library_LBB11_154
        movsx ecx, byte[r14 + r15 + 32]
        movsx edx, byte[r14 + r15 + 35]
        add edx, ecx
        sub eax, edx
        movzx edx, byte[r14 + r15 + 37]
        cmp byte[rbx + 589], 1
        movzx ecx, dx
        jne ufmod_library_LBB11_147
        movzx eax, ax
        cvtsi2ss xmm1, eax
        test dl, dl
        je ufmod_library_LBB11_146
        cvtsi2ss xmm0, ecx
        divss xmm0, dword[ufmod_library_LCPI11_3]
        movss dword[rbp - 60], xmm1
        call exp2f
        mulss xmm0, dword[rbp - 60]
        movss xmm1, dword[ufmod_library_LCPI11_4]
        maxss xmm1, xmm0
ufmod_library_LBB11_146:
        addss xmm1, xmm1
        movss xmm0, dword[ufmod_library_LCPI11_5]
        divss xmm0, xmm1
        jmp ufmod_library_LBB11_150
ufmod_library_LBB11_147:
        test dl, dl
        je ufmod_library_LBB11_149
        shl ecx, 6
        sub eax, ecx
        cmp ax, 1541
        mov ecx, 1540
        cmovb eax, ecx
ufmod_library_LBB11_149:
        movzx eax, ax
        cvtsi2ss xmm1, eax
        movss xmm0, dword[ufmod_library_LCPI11_0]
        subss xmm0, xmm1
        divss xmm0, dword[ufmod_library_LCPI11_1]
        call exp2f
        mulss xmm0, dword[ufmod_library_LCPI11_2]
ufmod_library_LBB11_150:
        cvttss2si rax, xmm0
        mov eax, eax
        shl rax, 12
        add rax, 24000
        xor edx, edx
        mov ecx, 48000
        div rcx
        mov dword[r14 + r15 - 1058], eax
        movzx eax, byte[r14 + r15]
        cmp eax, 65
        jae ufmod_library_LBB11_156
        movsx ecx, byte[r14 + r15 + 1]
        lea edx, [rcx + 64]
        cmp dl, -127
        jae ufmod_library_LBB11_156
        sub eax, ecx
        test eax, eax
        cmovle eax, r13d
        cmp eax, 64
        push 64
        pop rcx
        cmovge eax, ecx
        movzx ecx, byte[r14 + r15 - 2]
        movzx edx, word[r14 + r15 - 10]
        imul edx, ecx
        imul edx, eax
        shr edx, 2
        mov rax, qword[rbp - 48]
        movzx eax, byte[rax]
        imul eax, edx
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[ufmod_library_LCPI11_6]
        movss xmm1, dword[ufmod_library_LCPI11_7]
        ucomiss xmm1, xmm0
        jb ufmod_library_LBB11_156
        movzx ecx, byte[r14 + r15 + 2]
        mov rax, qword[rbx + 40]
        movzx edx, byte[rax + r15 + 3]
        add edx, 65408
        mov esi, ecx
        add esi, -128
        mov eax, esi
        neg eax
        cmovns eax, esi
        mov edi, 128
        add eax, edi
        imul eax, edx
        cwd
        mov si, 128
        idiv si
        add al, cl
        movzx ecx, byte[r14 + r15 - 1]
        add ecx, 65504
        movzx esi, al
        lea edx, [rsi - 128]
        mov eax, edx
        neg eax
        cmovns eax, edx
        add eax, edi
        imul eax, ecx
        cwd
        mov cx, 32
        idiv cx
        add sil, al
        movzx eax, sil
        mov ecx, 256
        sub ecx, eax
        cvtsi2ss xmm1, ecx
        cvtsi2ss xmm2, eax
        unpcklps xmm1, xmm2
        mulps xmm1, dqword[ufmod_library_LCPI11_8]
        sqrtps xmm1, xmm1
        unpcklps xmm0, xmm0
        mulps xmm0, xmm1
        movlps qword[r14 + r15 - 1046], xmm0
ufmod_library_LBB11_154:
        mov rcx, qword[rbp - 56]
        inc rcx
        add r15, 1136
        jmp ufmod_library_LBB11_32
ufmod_library_LBB11_155:
        inc byte[rbx + 598]
        movzx ecx, byte[rbx + 604]
        mov eax, 983040000
        xor edx, edx
        div ecx
        add dword[rbx + 592], eax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ufmod_library_LBB11_156:
        ud2
xm_tick_envelopes:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, qword[rdi]
        test r14, r14
        je ufmod_library_LBB12_12
        mov rbx, rdi
        movzx edi, byte[r14 + 298]
        mov al, byte[r14 + 301]
        mul byte[rbx + 1078]
        movzx esi, al
        call xm_waveform
        movsx ecx, al
        movzx eax, byte[r14 + 300]
        imul eax, ecx
        mov cx, -128
        cwd
        idiv cx
        mov byte[rbx + 1121], al
        movzx ecx, word[rbx + 1078]
        movzx esi, byte[r14 + 299]
        cmp cx, si
        jae ufmod_library_LBB12_3
        movsx eax, al
        imul eax, ecx
        cwd
        idiv si
        mov byte[rbx + 1121], al
ufmod_library_LBB12_3:
        inc ecx
        mov word[rbx + 1078], cx
        mov ax, 32767
        cmp byte[rbx + 1128], 0
        jne ufmod_library_LBB12_5
        movzx eax, word[rbx + 1076]
        xor ecx, ecx
        sub ax, word[r14 + 296]
        cmovb eax, ecx
ufmod_library_LBB12_5:
        mov word[rbx + 1076], ax
        cmp byte[r14 + 48], 0
        je ufmod_library_LBB12_6
        lea rdx, [rbx + 1080]
        mov rdi, rbx
        mov rsi, r14
        call xm_tick_envelope
        jmp ufmod_library_LBB12_8
ufmod_library_LBB12_6:
        mov al, 64
ufmod_library_LBB12_8:
        mov byte[rbx + 1084], al
        cmp byte[r14 + 100], 0
        je ufmod_library_LBB12_9
        add r14, 52
        lea rdx, [rbx + 1082]
        mov rdi, rbx
        mov rsi, r14
        call xm_tick_envelope
        jmp ufmod_library_LBB12_11
ufmod_library_LBB12_9:
        mov al, 32
ufmod_library_LBB12_11:
        mov byte[rbx + 1085], al
ufmod_library_LBB12_12:
        pop rbx
        pop r14
        pop rbp
        ret
xm_generate_samples:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov r15d, edx
        xor r12d, r12d
ufmod_library_LBB13_1:
        cmp r15w, r12w
        je ufmod_library_LBB13_2
        lea rsi, [rbx + 8*r12]
        and qword[rsi], 0
        lea rdx, [rsi + 4]
        mov rdi, r14
        call xm_sample
        inc r12
        jmp ufmod_library_LBB13_1
ufmod_library_LBB13_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
xm_sample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        sub dword[rdi + 592], 8192
        jae ufmod_library_LBB14_2
        mov rdi, r15
        call xm_tick
ufmod_library_LBB14_2:
        xor r12d, r12d
        xor r13d, r13d
ufmod_library_LBB14_3:
        movzx eax, byte[r15 + 70]
        cmp r13, rax
        jae ufmod_library_LBB14_4
        mov rsi, qword[r15 + 40]
        add rsi, r12
        mov rdi, r15
        mov rdx, r14
        mov rcx, rbx
        call xm_next_of_channel
        inc r13
        add r12, 1136
        jmp ufmod_library_LBB14_3
ufmod_library_LBB14_4:
        cvtsi2ss xmm0, eax
        movss xmm2, dword[r14]
        ucomiss xmm0, xmm2
        jb ufmod_library_LBB14_10
        neg eax
        cvtsi2ss xmm1, eax
        ucomiss xmm2, xmm1
        jb ufmod_library_LBB14_10
        movss xmm2, dword[rbx]
        ucomiss xmm0, xmm2
        jb ufmod_library_LBB14_10
        ucomiss xmm2, xmm1
        jb ufmod_library_LBB14_10
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ufmod_library_LBB14_10:
        ud2
xm_generate_samples_noninterleaved:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdi
ufmod_library_LBB15_1:
        sub bx, 1
        jb ufmod_library_LBB15_2
        and dword[rsi], 0
        and dword[rdx], 0
        lea r15, [rsi + 4]
        lea r12, [rdx + 4]
        mov rdi, r14
        call xm_sample
        mov rdx, r12
        mov rsi, r15
        jmp ufmod_library_LBB15_1
ufmod_library_LBB15_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 4
ufmod_library_LCPI16_0:
        dd 0x3f800000
ufmod_library_LCPI16_1:
        dd 0xbf800000
xm_generate_samples_unmixed:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 52], edx
        mov qword[rbp - 48], rsi
        mov r15, rdi
        xor edx, edx
ufmod_library_LBB16_1:
        cmp dx, word[rbp - 52]
        je ufmod_library_LBB16_12
        mov qword[rbp - 64], rdx
        sub dword[r15 + 592], 8192
        jae ufmod_library_LBB16_4
        mov rdi, r15
        call xm_tick
ufmod_library_LBB16_4:
        xor ebx, ebx
        xor r14d, r14d
ufmod_library_LBB16_5:
        movzx eax, byte[r15 + 70]
        cmp r14, rax
        jae ufmod_library_LBB16_11
        mov rax, qword[rbp - 48]
        lea r13, [rax + 8*r14]
        and qword[r13], 0
        mov rsi, qword[r15 + 40]
        add rsi, rbx
        lea r12, [r13 + 4]
        mov rdi, r15
        mov rdx, r13
        mov rcx, r12
        call xm_next_of_channel
        movss xmm0, dword[r13]
        movss xmm1, dword[ufmod_library_LCPI16_0]
        ucomiss xmm1, xmm0
        jb ufmod_library_LBB16_13
        ucomiss xmm0, dword[ufmod_library_LCPI16_1]
        jb ufmod_library_LBB16_13
        movss xmm0, dword[r12]
        movss xmm1, dword[ufmod_library_LCPI16_0]
        ucomiss xmm1, xmm0
        jb ufmod_library_LBB16_13
        ucomiss xmm0, dword[ufmod_library_LCPI16_1]
        jb ufmod_library_LBB16_13
        inc r14
        add rbx, 1136
        jmp ufmod_library_LBB16_5
ufmod_library_LBB16_11:
        mov rdx, qword[rbp - 64]
        inc edx
        mov rcx, qword[rbp - 48]
        lea rcx, [rcx + 8*rax]
        mov qword[rbp - 48], rcx
        jmp ufmod_library_LBB16_1
ufmod_library_LBB16_12:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ufmod_library_LBB16_13:
        ud2
xm_rand16:
        push rbp
        mov rbp, rsp
        imul eax, dword[rdi], 55797
        inc eax
        mov dword[rdi], eax
        pop rbp
        ret
xm_set_max_loop_count:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 329], sil
        pop rbp
        ret
xm_get_loop_count:
        push rbp
        mov rbp, rsp
        mov al, byte[rdi + 609]
        pop rbp
        ret
xm_seek:
        push rbp
        mov rbp, rsp
        mov word[rdi + 596], si
        mov byte[rdi + 599], dl
        mov byte[rdi + 598], cl
        and dword[rdi + 592], 0
        pop rbp
        ret
xm_mute_channel:
        push rbp
        mov rbp, rsp
        cmp sil, byte[rdi + 70]
        ja ufmod_library_LBB21_1
        xor eax, eax
        pop rbp
        ret
ufmod_library_LBB21_1:
        ud2
xm_mute_instrument:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ufmod_library_LBB22_2
        cmp sil, byte[rdi + 71]
        ja ufmod_library_LBB22_2
        xor eax, eax
        pop rbp
        ret
ufmod_library_LBB22_2:
        ud2
xm_get_module_name:
        push rbp
        mov rbp, rsp
        lea rax, [ufmod_library_L_str_15]
        pop rbp
        ret
xm_get_tracker_name:
        push rbp
        mov rbp, rsp
        lea rax, [ufmod_library_L_str_15]
        pop rbp
        ret
xm_get_instrument_name:
        push rbp
        mov rbp, rsp
        lea rax, [ufmod_library_L_str_15]
        pop rbp
        ret
xm_get_sample_name:
        push rbp
        mov rbp, rsp
        lea rax, [ufmod_library_L_str_15]
        pop rbp
        ret
xm_get_number_of_channels:
        push rbp
        mov rbp, rsp
        mov al, byte[rdi + 70]
        pop rbp
        ret
xm_get_module_length:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi + 64]
        pop rbp
        ret
xm_get_number_of_patterns:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi + 66]
        pop rbp
        ret
xm_get_number_of_rows:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov ecx, esi
        movzx eax, word[rax + 4*rcx + 2]
        pop rbp
        ret
xm_get_number_of_instruments:
        push rbp
        mov rbp, rsp
        mov al, byte[rdi + 71]
        pop rbp
        ret
xm_get_number_of_samples:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi + 68]
        pop rbp
        ret
xm_get_sample_waveform:
        push rbp
        mov rbp, rsp
        cmp si, word[rdi + 68]
        ja ufmod_library_LBB33_1
        mov rax, qword[rdi + 24]
        movzx ecx, si
        shl ecx, 4
        mov esi, dword[rax + rcx + 4]
        mov dword[rdx], esi
        mov eax, dword[rax + rcx]
        add rax, rax
        add rax, qword[rdi + 32]
        pop rbp
        ret
ufmod_library_LBB33_1:
        ud2
xm_get_playing_speed:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je ufmod_library_LBB34_2
        mov al, byte[rdi + 604]
        mov byte[rsi], al
ufmod_library_LBB34_2:
        test rdx, rdx
        je ufmod_library_LBB34_4
        mov al, byte[rdi + 603]
        mov byte[rdx], al
ufmod_library_LBB34_4:
        pop rbp
        ret
xm_get_position:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je ufmod_library_LBB35_2
        mov al, byte[rdi + 596]
        mov byte[rsi], al
ufmod_library_LBB35_2:
        test rdx, rdx
        je ufmod_library_LBB35_4
        movzx eax, word[rdi + 596]
        mov al, byte[rdi + rax + 72]
        mov byte[rdx], al
ufmod_library_LBB35_4:
        test rcx, rcx
        je ufmod_library_LBB35_6
        mov al, byte[rdi + 599]
        dec al
        mov byte[rcx], al
ufmod_library_LBB35_6:
        test r8, r8
        je ufmod_library_LBB35_8
        and dword[r8], 0
ufmod_library_LBB35_8:
        pop rbp
        ret
xm_get_latest_trigger_of_instrument:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ufmod_library_LBB36_2
        cmp sil, byte[rdi + 71]
        ja ufmod_library_LBB36_2
        xor eax, eax
        pop rbp
        ret
ufmod_library_LBB36_2:
        ud2
xm_get_latest_trigger_of_sample:
        push rbp
        mov rbp, rsp
        cmp si, word[rdi + 68]
        ja ufmod_library_LBB37_1
        xor eax, eax
        pop rbp
        ret
ufmod_library_LBB37_1:
        ud2
xm_get_latest_trigger_of_channel:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ufmod_library_LBB38_2
        cmp sil, byte[rdi + 70]
        ja ufmod_library_LBB38_2
        xor eax, eax
        pop rbp
        ret
ufmod_library_LBB38_2:
        ud2
        align 4
ufmod_library_LCPI39_0:
        dd 0x3a83126f
xm_is_channel_active:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ufmod_library_LBB39_6
        cmp sil, byte[rdi + 70]
        ja ufmod_library_LBB39_6
        mov ecx, esi
        mov rax, qword[rdi + 40]
        dec ecx
        imul rcx, rcx, 1136
        cmp qword[rax + rcx + 8], 0
        je ufmod_library_LBB39_3
        add rax, rcx
        movss xmm0, dword[rax + 32]
        addss xmm0, dword[rax + 36]
        ucomiss xmm0, dword[ufmod_library_LCPI39_0]
        seta al
        jmp ufmod_library_LBB39_5
ufmod_library_LBB39_3:
        xor eax, eax
ufmod_library_LBB39_5:
        pop rbp
        ret
ufmod_library_LBB39_6:
        ud2
        align 4
ufmod_library_LCPI40_0:
        dd 0x473b8000
ufmod_library_LCPI40_1:
        dd 0x39800000
xm_get_frequency_of_channel:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ufmod_library_LBB40_2
        cmp sil, byte[rdi + 70]
        ja ufmod_library_LBB40_2
        mov rax, qword[rdi + 40]
        movzx ecx, sil
        dec ecx
        imul rcx, rcx, 1136
        mov eax, dword[rax + rcx + 28]
        cvtsi2ss xmm0, rax
        mulss xmm0, dword[ufmod_library_LCPI40_0]
        mulss xmm0, dword[ufmod_library_LCPI40_1]
        pop rbp
        ret
ufmod_library_LBB40_2:
        ud2
xm_get_volume_of_channel:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ufmod_library_LBB41_2
        cmp sil, byte[rdi + 70]
        ja ufmod_library_LBB41_2
        mov rax, qword[rdi + 40]
        movzx ecx, sil
        dec ecx
        imul rcx, rcx, 1136
        movsd xmm0, qword[rax + rcx + 32]
        mulps xmm0, xmm0
        movaps xmm1, xmm0
        shufps xmm1, xmm0, 85
        addss xmm1, xmm0
        sqrtss xmm0, xmm1
        pop rbp
        ret
ufmod_library_LBB41_2:
        ud2
xm_get_panning_of_channel:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ufmod_library_LBB42_2
        cmp sil, byte[rdi + 70]
        ja ufmod_library_LBB42_2
        mov rax, qword[rdi + 40]
        movzx ecx, sil
        dec ecx
        imul rcx, rcx, 1136
        movsd xmm1, qword[rax + rcx + 32]
        mulps xmm1, xmm1
        movaps xmm0, xmm1
        shufps xmm0, xmm1, 85
        addss xmm1, xmm0
        divss xmm0, xmm1
        pop rbp
        ret
ufmod_library_LBB42_2:
        ud2
xm_get_instrument_of_channel:
        push rbp
        mov rbp, rsp
        test esi, esi
        je ufmod_library_LBB43_7
        cmp sil, byte[rdi + 70]
        ja ufmod_library_LBB43_7
        mov eax, esi
        mov rcx, qword[rdi + 40]
        dec eax
        imul rax, rax, 1136
        mov rax, qword[rcx + rax]
        test rax, rax
        je ufmod_library_LBB43_3
        sub rax, qword[rdi + 16]
        cmp rax, 77520
        jge ufmod_library_LBB43_7
        mov ecx, 304
        cqo
        idiv rcx
        inc al
        jmp ufmod_library_LBB43_6
ufmod_library_LBB43_3:
        xor eax, eax
ufmod_library_LBB43_6:
        pop rbp
        ret
ufmod_library_LBB43_7:
        ud2
xm_set_sample_rate:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
xm_get_sample_rate:
        push rbp
        mov rbp, rsp
        mov ax, -17536
        pop rbp
        ret
xm_print_pattern:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
uFMOD_StopSong:
        cmp qword[song], 0
        je ufmod_library_LBB47_2
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, qword[song]
        call release
        and qword[song], 0
        pop rbp
ufmod_library_LBB47_2:
        and dword[paused], 0
        and dword[flags], 0
        xor eax, eax
        and dword[stats], 0
        mov byte[title], al
        and dword[position], 0
        mov byte[draining], al
        and qword[frames], 0
        ret
release:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je ufmod_library_LBB48_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
ufmod_library_LBB48_1:
        pop rbp
        ret
uFMOD_LoadSong:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14d, edx
        mov r15d, esi
        mov r12, rdi
        call uFMOD_StopSong
        test r12, r12
        sete al
        test r14d, -28
        setne cl
        xor r13d, r13d
        or cl, al
        jne ufmod_library_LBB49_41
        mov eax, r14d
        and eax, 3
        xor r13d, r13d
        cmp eax, 1
        je ufmod_library_LBB49_2
        cmp eax, 2
        jne ufmod_library_LBB49_41
        mov rdi, r12
        call read_song
        test rax, rax
        jle ufmod_library_LBB49_41
        mov rbx, rax
        mov r15, rdx
        cmp rdx, 67108864
        ja ufmod_library_LBB49_40
        mov r12, rbx
        jmp ufmod_library_LBB49_7
ufmod_library_LBB49_2:
        xor ebx, ebx
ufmod_library_LBB49_7:
        lea eax, [r15 - 67108865]
        cmp eax, -67108785
        jb ufmod_library_LBB49_40
        lea rsi, [ufmod_library_L_str_1]
        push 17
        pop rdx
        mov rdi, r12
        call memcmp
        test eax, eax
        je ufmod_library_LBB49_32
        test rbx, rbx
        jne ufmod_library_LBB49_13
        mov edi, r15d
        call allocate
        test rax, rax
        je ufmod_library_LBB49_11
        mov rbx, rax
        mov edx, r15d
        mov rdi, rax
        mov rsi, r12
        call memcpy
        mov r12, rbx
ufmod_library_LBB49_13:
        xor eax, eax
ufmod_library_LBB49_14:
        cmp rax, 17
        je ufmod_library_LBB49_16
        cmp byte[rbx + rax], 0
        lea rax, [rax + 1]
        je ufmod_library_LBB49_14
        jmp ufmod_library_LBB49_40
ufmod_library_LBB49_16:
        cmp byte[rbx + 37], 0
        jne ufmod_library_LBB49_40
        cmp byte[rbx + 58], 0
        jne ufmod_library_LBB49_40
        cmp byte[rbx + 59], 0
        jne ufmod_library_LBB49_40
        mov esi, dword[rbx + 60]
        cmp esi, 20
        jb ufmod_library_LBB49_40
        movzx ecx, word[rbx + 68]
        lea eax, [r15 - 60]
        cmp esi, eax
        seta al
        movzx r8d, word[rbx + 70]
        mov qword[rbp - 56], rcx
        add ecx, -256
        cmp ecx, -255
        setb cl
        cmp r8w, 257
        setae dl
        or dl, al
        or dl, cl
        jne ufmod_library_LBB49_40
        mov r13, rsi
        lea rsi, [ufmod_library_L_str_1]
        push 17
        pop rdx
        mov rdi, rbx
        mov dword[rbp - 44], r8d
        call memcpy
        mov esi, dword[rbp - 44]
        mov rcx, r13
        mov byte[rbx + 37], 26
        mov word[rbx + 58], 260
        add ecx, 60
        xor r8d, r8d
ufmod_library_LBB49_22:
        cmp esi, r8d
        je ufmod_library_LBB49_32
        mov eax, r15d
        sub eax, ecx
        cmp eax, 9
        jb ufmod_library_LBB49_31
        mov edi, ecx
        cmp dword[rbx + rdi], 9
        jne ufmod_library_LBB49_31
        add rdi, rbx
        movzx edx, word[rdi + 5]
        cmp edx, 256
        ja ufmod_library_LBB49_31
        add eax, -9
        movzx r13d, word[rdi + 7]
        cmp eax, r13d
        jb ufmod_library_LBB49_31
        test r13d, r13d
        je ufmod_library_LBB49_30
        add rdi, 9
        imul edx, dword[rbp - 56]
        mov qword[rbp - 64], rcx
        mov esi, r13d
        mov dword[rbp - 48], r8d
        call xm_stripped_pattern_bytes
        mov r8d, dword[rbp - 48]
        mov esi, dword[rbp - 44]
        mov rcx, qword[rbp - 64]
        cmp eax, r13d
        jne ufmod_library_LBB49_31
        lea eax, [rcx + 7]
        mov byte[rbx + rax], 1
        lea eax, [rcx + 8]
        mov byte[rbx + rax], 0
ufmod_library_LBB49_30:
        add ecx, r13d
        add ecx, 9
        inc r8d
        jmp ufmod_library_LBB49_22
ufmod_library_LBB49_11:
        xor ebx, ebx
        jmp ufmod_library_LBB49_40
ufmod_library_LBB49_31:
        cmp r8d, esi
        jb ufmod_library_LBB49_40
ufmod_library_LBB49_32:
        lea rdx, [rbp - 84]
        mov rdi, r12
        mov esi, r15d
        call xm_prescan_module
        test al, al
        je ufmod_library_LBB49_40
        mov al, byte[rbp - 80]
        add al, -3
        cmp al, -2
        jb ufmod_library_LBB49_40
        mov edi, dword[rbp - 84]
        lea eax, [rdi - 67108865]
        cmp eax, -67108864
        jb ufmod_library_LBB49_40
        call allocate
        test rax, rax
        je ufmod_library_LBB49_40
        mov r13, rax
        lea rsi, [rbp - 84]
        mov rdi, rax
        mov rdx, r12
        mov ecx, r15d
        call xm_create_context
        mov qword[song], r13
        add r12, 17
        lea r15, [title]
        push 20
        pop rdx
        mov rdi, r15
        mov rsi, r12
        call memcpy
        mov byte[title+20], 0
        push 19
        pop rax
ufmod_library_LBB49_37:
        test eax, eax
        js ufmod_library_LBB49_39
        mov ecx, eax
        cmp byte[rcx + r15], 32
        jne ufmod_library_LBB49_39
        mov byte[rcx + r15], 0
        dec eax
        jmp ufmod_library_LBB49_37
ufmod_library_LBB49_39:
        mov dword[flags], r14d
        mov eax, r14d
        and eax, 16
        mov dword[paused], eax
        mov dword[gain], 32768
        mov rax, qword[song]
        shr r14b, 3
        and r14b, 1
        mov byte[rax + 329], r14b
ufmod_library_LBB49_40:
        mov rdi, rbx
        call release
        xor r13d, r13d
        cmp qword[song], 0
        setne r13b
ufmod_library_LBB49_41:
        mov eax, r13d
        add rsp, 56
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
        mov edx, edi
        xor ebx, ebx
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
uFMOD_SetVolume:
        push rbp
        mov rbp, rsp
        cmp edi, 25
        push 25
        pop rax
        cmovb eax, edi
        lea rcx, [uFMOD_SetVolume.scale]
        movzx eax, word[rcx + 2*rax]
        mov dword[gain], eax
        pop rbp
        ret
uFMOD_Pause:
        push rbp
        mov rbp, rsp
        cmp qword[song], 0
        je ufmod_library_LBB52_1
        and dword[stats], 0
        mov dword[paused], 1
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
ufmod_library_LBB52_1:
        pop rbp
        ret
uFMOD_Resume:
        push rbp
        mov rbp, rsp
        and dword[paused], 0
        pop rbp
        ret
uFMOD_Jump2Pattern:
        mov rax, qword[song]
        test rax, rax
        je ufmod_library_LBB54_2
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        movzx eax, word[rax + 64]
        xor ecx, ecx
        cmp edi, eax
        cmovae ebx, ecx
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rax, qword[song]
        and word[rax + 605], 0
        and word[rax + 608], 0
        mov rdi, qword[rax + 48]
        movzx edx, word[rax + 64]
        shl edx, 8
        xor esi, esi
        call memset
        mov rax, qword[song]
        movzx ecx, bl
        mov word[rax + 596], cx
        and word[rax + 598], 0
        and dword[rax + 592], 0
        shl ebx, 16
        mov dword[position], ebx
        and dword[stats], 0
        mov byte[draining], 0
        add rsp, 8
        pop rbx
        pop rbp
ufmod_library_LBB54_2:
        ret
uFMOD_GetStats:
        push rbp
        mov rbp, rsp
        mov eax, dword[stats]
        pop rbp
        ret
uFMOD_GetRowOrder:
        push rbp
        mov rbp, rsp
        mov eax, dword[position]
        pop rbp
        ret
uFMOD_GetTime:
        push rbp
        mov rbp, rsp
        mov rax, qword[frames]
        push 48
        pop rcx
        xor edx, edx
        div rcx
        pop rbp
        ret
uFMOD_GetTitle:
        push rbp
        mov rbp, rsp
        lea rax, [title]
        pop rbp
        ret
        align 4
ufmod_library_LCPI59_0:
        dd 0x46fffe00
ufmod_library_LCPI59_1:
        dd 0xc7000000
ufmod_library_LCPI59_2:
        dd 0x3a800000
uFMOD_WaveOut:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        push 1
        pop rbx
        cmp qword[song], 0
        je ufmod_library_LBB59_24
        cmp dword[paused], 0
        je ufmod_library_LBB59_3
ufmod_library_LBB59_2:
        xor ebx, ebx
ufmod_library_LBB59_24:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop rbp
        ret
ufmod_library_LBB59_3:
        push 13
        pop rdi
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js ufmod_library_LBB59_24
        cmp byte[draining], 1
        jne ufmod_library_LBB59_7
        xor ebx, ebx
        test rax, rax
        jne ufmod_library_LBB59_24
        and dword[stats], 0
        jmp ufmod_library_LBB59_24
ufmod_library_LBB59_7:
        cmp rax, 1
        ja ufmod_library_LBB59_2
        mov rdi, qword[song]
        lea rbx, [mix]
        mov rsi, rbx
        mov edx, 1024
        call xm_generate_samples
        xorps xmm0, xmm0
        movaps dqword[rbp - 32], xmm0
        cvtsi2ss xmm0, dword[gain]
        lea rax, [pcm]
        xor ecx, ecx
        movss xmm1, dword[ufmod_library_LCPI59_0]
        movss xmm2, dword[ufmod_library_LCPI59_1]
ufmod_library_LBB59_9:
        cmp rcx, 2048
        je ufmod_library_LBB59_10
        movss xmm3, dword[rbx]
        mulss xmm3, xmm0
        mov edx, 32767
        ucomiss xmm3, xmm1
        ja ufmod_library_LBB59_14
        movaps xmm4, xmm2
        maxss xmm4, xmm3
        cvttss2si edx, xmm4
ufmod_library_LBB59_14:
        mov word[rax], dx
        imul edx, edx
        mov esi, ecx
        and esi, 1
        add qword[rbp + 8*rsi - 32], rdx
        inc rcx
        add rbx, 4
        add rax, 2
        jmp ufmod_library_LBB59_9
ufmod_library_LBB59_10:
        lea rdx, [pcm]
        push 13
        pop rdi
        push 61
        pop rsi
        push 2
        pop r8
        mov ecx, 4096
        call native_call
        cmp rax, 4096
        jne ufmod_library_LBB59_11
        mov rcx, qword[rbp - 32]
        mov rax, qword[rbp - 24]
        test rcx, rcx
        js ufmod_library_LBB59_16
        cvtsi2ss xmm1, rcx
        jmp ufmod_library_LBB59_18
ufmod_library_LBB59_11:
        push 1
        pop rbx
        jmp ufmod_library_LBB59_24
ufmod_library_LBB59_16:
        mov rdx, rcx
        shr rdx, 1
        and ecx, 1
        or rcx, rdx
        cvtsi2ss xmm1, rcx
        addss xmm1, xmm1
ufmod_library_LBB59_18:
        movss xmm0, dword[ufmod_library_LCPI59_2]
        mulss xmm1, xmm0
        sqrtss xmm1, xmm1
        cvttss2si rcx, xmm1
        mov edx, 32767
        cmp ecx, edx
        cmovae ecx, edx
        shl ecx, 16
        test rax, rax
        js ufmod_library_LBB59_19
        cvtsi2ss xmm1, rax
        jmp ufmod_library_LBB59_21
ufmod_library_LBB59_19:
        mov rsi, rax
        shr rsi, 1
        and eax, 1
        or rax, rsi
        cvtsi2ss xmm1, rax
        addss xmm1, xmm1
ufmod_library_LBB59_21:
        mulss xmm1, xmm0
        sqrtss xmm0, xmm1
        cvttss2si rax, xmm0
        cmp eax, edx
        cmovb edx, eax
        add qword[frames], 1024
        or ecx, edx
        mov dword[stats], ecx
        mov rax, qword[song]
        movzx ecx, byte[rax + 596]
        mov dl, byte[rax + 599]
        shl ecx, 16
        xor ebx, ebx
        sub dl, 1
        movzx edx, dl
        cmovb edx, ebx
        movzx edx, dl
        or edx, ecx
        mov dword[position], edx
        test byte[flags], 8
        je ufmod_library_LBB59_24
        cmp byte[rax + 609], 0
        je ufmod_library_LBB59_24
        mov byte[draining], 1
        jmp ufmod_library_LBB59_24
xm_stripped_pattern_bytes:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 4
        pop rax
        xor r8d, r8d
ufmod_library_LBB60_1:
        cmp ecx, edx
        jae ufmod_library_LBB60_8
        cmp r8d, esi
        je ufmod_library_LBB60_8
        mov r9d, r8d
        mov r10b, byte[rdi + r9]
        mov r9d, eax
        test r10b, r10b
        jns ufmod_library_LBB60_5
        and r10b, 31
        movzx r9d, r10b
        imul r9d, r9d, 134480385
        shr r9d, 3
        and r9d, 286331153
        imul r9d, r9d, 286331153
        shr r9d, 28
ufmod_library_LBB60_5:
        inc r8d
        mov r10d, esi
        sub r10d, r8d
        cmp r9d, r10d
        ja ufmod_library_LBB60_6
        add r8d, r9d
        inc ecx
        jmp ufmod_library_LBB60_1
ufmod_library_LBB60_8:
        xor eax, eax
        cmp ecx, edx
        cmovae eax, r8d
        jmp ufmod_library_LBB60_9
ufmod_library_LBB60_6:
        xor eax, eax
ufmod_library_LBB60_9:
        pop rbp
        ret
xm_load_mod_effect:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi + 3]
        test eax, eax
        je ufmod_library_LBB61_41
        cmp eax, 1
        je ufmod_library_LBB61_47
        cmp eax, 2
        je ufmod_library_LBB61_32
        cmp eax, 3
        je ufmod_library_LBB61_33
        cmp eax, 4
        je ufmod_library_LBB61_46
        cmp eax, 5
        je ufmod_library_LBB61_43
        cmp eax, 6
        je ufmod_library_LBB61_45
        cmp eax, 7
        je ufmod_library_LBB61_38
        cmp eax, 8
        je ufmod_library_LBB61_40
        cmp eax, 9
        je ufmod_library_LBB61_44
        cmp eax, 10
        je ufmod_library_LBB61_42
        cmp eax, 11
        je ufmod_library_LBB61_34
        cmp eax, 12
        je ufmod_library_LBB61_37
        cmp eax, 13
        je ufmod_library_LBB61_39
        cmp eax, 15
        je ufmod_library_LBB61_35
        cmp eax, 14
        jne ufmod_library_LBB61_67
        movzx eax, byte[rdi + 4]
        mov ecx, eax
        shr ecx, 4
        cmp ecx, 15
        je ufmod_library_LBB61_49
        cmp ecx, 1
        je ufmod_library_LBB61_50
        cmp ecx, 2
        je ufmod_library_LBB61_59
        cmp ecx, 3
        je ufmod_library_LBB61_53
        cmp ecx, 4
        je ufmod_library_LBB61_51
        cmp ecx, 5
        je ufmod_library_LBB61_61
        cmp ecx, 6
        je ufmod_library_LBB61_54
        cmp ecx, 7
        je ufmod_library_LBB61_65
        cmp ecx, 8
        je ufmod_library_LBB61_57
        cmp ecx, 9
        je ufmod_library_LBB61_60
        cmp ecx, 10
        je ufmod_library_LBB61_58
        cmp ecx, 11
        je ufmod_library_LBB61_52
        cmp ecx, 12
        je ufmod_library_LBB61_56
        cmp ecx, 13
        je ufmod_library_LBB61_55
        cmp ecx, 14
        jne ufmod_library_LBB61_49
        mov cl, 46
        jmp ufmod_library_LBB61_62
ufmod_library_LBB61_32:
        mov byte[rdi + 3], 2
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_33:
        mov byte[rdi + 3], 3
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_34:
        mov byte[rdi + 3], 11
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_35:
        cmp byte[rdi + 4], 31
        ja ufmod_library_LBB61_48
        mov byte[rdi + 3], 14
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_37:
        mov byte[rdi + 3], 12
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_38:
        mov byte[rdi + 3], 7
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_39:
        mov byte[rdi + 3], 13
        mov al, byte[rdi + 4]
        mov ecx, eax
        shr cl, 4
        movzx ecx, cl
        imul ecx, ecx, -6
        add cl, al
        mov byte[rdi + 4], cl
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_40:
        mov byte[rdi + 3], 8
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_41:
        mov byte[rdi + 3], 0
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_42:
        mov byte[rdi + 3], 10
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_43:
        mov byte[rdi + 3], 5
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_44:
        mov byte[rdi + 3], 9
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_45:
        mov byte[rdi + 3], 6
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_46:
        mov byte[rdi + 3], 4
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_47:
        mov byte[rdi + 3], 1
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_48:
        mov byte[rdi + 3], 15
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_49:
        and word[rdi + 3], 0
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_50:
        mov cl, 33
        jmp ufmod_library_LBB61_62
ufmod_library_LBB61_51:
        mov cl, 36
        jmp ufmod_library_LBB61_66
ufmod_library_LBB61_52:
        mov cl, 43
        jmp ufmod_library_LBB61_62
ufmod_library_LBB61_53:
        mov byte[rdi + 3], 35
        test al, al
        setne byte[rdi + 4]
        jmp ufmod_library_LBB61_64
ufmod_library_LBB61_54:
        mov cl, 38
        jmp ufmod_library_LBB61_62
ufmod_library_LBB61_55:
        mov cl, 45
        jmp ufmod_library_LBB61_62
ufmod_library_LBB61_56:
        mov cl, 44
        jmp ufmod_library_LBB61_62
ufmod_library_LBB61_57:
        mov byte[rdi + 3], 40
        and al, 15
        movzx eax, al
        imul eax, eax, 17
        jmp ufmod_library_LBB61_63
ufmod_library_LBB61_58:
        mov cl, 42
        jmp ufmod_library_LBB61_62
ufmod_library_LBB61_59:
        mov cl, 34
        jmp ufmod_library_LBB61_62
ufmod_library_LBB61_60:
        mov cl, 41
        jmp ufmod_library_LBB61_62
ufmod_library_LBB61_61:
        mov cl, 37
ufmod_library_LBB61_62:
        mov byte[rdi + 3], cl
        and al, 15
ufmod_library_LBB61_63:
        mov byte[rdi + 4], al
ufmod_library_LBB61_64:
        pop rbp
        ret
ufmod_library_LBB61_65:
        mov cl, 39
ufmod_library_LBB61_66:
        mov byte[rdi + 3], cl
        mov ecx, eax
        and cl, 3
        shl al, 5
        and al, -128
        or al, cl
        jmp ufmod_library_LBB61_63
ufmod_library_LBB61_67:
        ud2
xm_load_xm0104_envelope_points:
        push rbp
        mov rbp, rsp
        mov eax, ecx
        xor ecx, ecx
        push 64
        pop r8
ufmod_library_LBB62_1:
        cmp rcx, 48
        je ufmod_library_LBB62_17
        lea r9, [rax + rcx]
        cmp r9d, edx
        jae ufmod_library_LBB62_3
        mov r9d, r9d
        movzx r9d, byte[rsi + r9]
        jmp ufmod_library_LBB62_5
ufmod_library_LBB62_3:
        xor r9d, r9d
ufmod_library_LBB62_5:
        lea r10, [rax + rcx]
        inc r10
        cmp r10d, edx
        jae ufmod_library_LBB62_6
        mov r10d, r10d
        movzx r10d, byte[rsi + r10]
        shl r10d, 8
        jmp ufmod_library_LBB62_8
ufmod_library_LBB62_6:
        xor r10d, r10d
ufmod_library_LBB62_8:
        movzx r9d, r9w
        or r9d, r10d
        mov word[rdi + rcx], r9w
        lea r9, [rax + rcx]
        add r9, 2
        cmp r9d, edx
        jae ufmod_library_LBB62_9
        mov r9d, r9d
        movzx r9d, byte[rsi + r9]
        jmp ufmod_library_LBB62_11
ufmod_library_LBB62_9:
        xor r9d, r9d
ufmod_library_LBB62_11:
        lea r10, [rax + rcx]
        add r10, 3
        cmp r10d, edx
        jae ufmod_library_LBB62_12
        mov r10d, r10d
        movzx r10d, byte[rsi + r10]
        shl r10d, 8
        jmp ufmod_library_LBB62_14
ufmod_library_LBB62_12:
        xor r10d, r10d
ufmod_library_LBB62_14:
        movzx r9d, r9w
        or r9d, r10d
        cmp r9w, 64
        jb ufmod_library_LBB62_16
        mov r9d, r8d
ufmod_library_LBB62_16:
        mov byte[rdi + rcx + 2], r9b
        add rcx, 4
        jmp ufmod_library_LBB62_1
ufmod_library_LBB62_17:
        pop rbp
        ret
xm_check_and_fix_envelope:
        push rbp
        mov rbp, rsp
        mov al, byte[rdi + 48]
        cmp al, 13
        jb ufmod_library_LBB63_2
        mov byte[rdi + 48], 12
        mov al, 12
ufmod_library_LBB63_2:
        test sil, 1
        sete cl
        cmp al, 2
        setb dl
        or dl, cl
        jne ufmod_library_LBB63_6
        movzx ecx, al
        push 1
        pop rdx
ufmod_library_LBB63_4:
        cmp rcx, rdx
        je ufmod_library_LBB63_7
        movzx r8d, word[rdi + 4*rdx - 4]
        cmp r8w, word[rdi + 4*rdx]
        lea rdx, [rdx + 1]
        jb ufmod_library_LBB63_4
ufmod_library_LBB63_6:
        xorps xmm0, xmm0
        movups dqword[rdi + 32], xmm0
        movups dqword[rdi + 16], xmm0
        movups dqword[rdi], xmm0
        and dword[rdi + 48], 0
ufmod_library_LBB63_17:
        pop rbp
        ret
ufmod_library_LBB63_7:
        mov dl, byte[rdi + 50]
        cmp dl, al
        jae ufmod_library_LBB63_9
        mov cl, byte[rdi + 51]
        cmp cl, al
        setae r8b
        cmp cl, dl
        setb r9b
        or r9b, r8b
        jne ufmod_library_LBB63_10
        jmp ufmod_library_LBB63_12
ufmod_library_LBB63_9:
        and word[rdi + 50], 0
        test al, al
        jne ufmod_library_LBB63_11
ufmod_library_LBB63_10:
        and word[rdi + 50], 0
ufmod_library_LBB63_11:
        xor ecx, ecx
        xor edx, edx
ufmod_library_LBB63_12:
        cmp dl, cl
        setne cl
        mov edx, esi
        shr dl, 2
        test dl, cl
        jne ufmod_library_LBB63_14
        and word[rdi + 50], 0
ufmod_library_LBB63_14:
        test sil, 2
        je ufmod_library_LBB63_16
        cmp byte[rdi + 49], al
        jb ufmod_library_LBB63_17
ufmod_library_LBB63_16:
        mov byte[rdi + 49], -128
        jmp ufmod_library_LBB63_17
xm_handle_pattern_slot:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov r15, qword[rsi + 16]
        mov al, byte[r15 + 1]
        test al, al
        je ufmod_library_LBB64_2
        mov byte[rbx + 1092], al
ufmod_library_LBB64_2:
        movsx eax, byte[r15]
        test eax, eax
        js ufmod_library_LBB64_11
        test al, al
        je ufmod_library_LBB64_14
        cmp al, 96
        ja ufmod_library_LBB64_13
        movzx ecx, byte[r15 + 3]
        cmp ecx, 28
        ja ufmod_library_LBB64_7
        mov edx, 268435496
        bt edx, ecx
        jb ufmod_library_LBB64_8
ufmod_library_LBB64_7:
        cmp byte[r15 + 2], -16
        jb ufmod_library_LBB64_12
ufmod_library_LBB64_8:
        mov rcx, qword[rbx + 8]
        test rcx, rcx
        je ufmod_library_LBB64_14
        movsx ecx, byte[rcx + 15]
        lea edx, [rcx + rax]
        add edx, -120
        cmp edx, -119
        jb ufmod_library_LBB64_14
        add ecx, eax
        shl ecx, 4
        movsx eax, byte[rbx + 1091]
        add eax, ecx
        add eax, 65520
        movsx esi, ax
        mov rdi, r14
        call xm_period
        mov word[rbx + 1074], ax
        jmp ufmod_library_LBB64_14
ufmod_library_LBB64_11:
        mov rdi, rbx
        call xm_key_off
        jmp ufmod_library_LBB64_14
ufmod_library_LBB64_12:
        mov byte[rbx + 1090], al
ufmod_library_LBB64_13:
        mov rdi, r14
        mov rsi, rbx
        call xm_trigger_note
ufmod_library_LBB64_14:
        cmp byte[r15 + 1], 0
        je ufmod_library_LBB64_19
        mov rax, qword[rbx + 8]
        test rax, rax
        je ufmod_library_LBB64_17
        mov cl, byte[rax + 12]
        shr cl, 1
        mov byte[rbx + 1086], cl
        mov al, byte[rax + 13]
        mov byte[rbx + 1088], al
ufmod_library_LBB64_17:
        cmp byte[r15], 0
        js ufmod_library_LBB64_19
        mov rdi, rbx
        call xm_trigger_instrument
ufmod_library_LBB64_19:
        movzx esi, byte[r15 + 2]
        lea eax, [rsi - 16]
        cmp al, 64
        ja ufmod_library_LBB64_21
        mov byte[rbx + 1087], 0
        mov byte[rbx + 1086], al
ufmod_library_LBB64_21:
        mov eax, esi
        and al, -16
        cmp al, -64
        jne ufmod_library_LBB64_23
        mov eax, esi
        shl al, 4
        mov byte[rbx + 1088], al
ufmod_library_LBB64_23:
        mov eax, esi
        not eax
        test al, -16
        jne ufmod_library_LBB64_26
        test sil, 15
        je ufmod_library_LBB64_29
        mov eax, esi
        shl al, 4
        jmp ufmod_library_LBB64_28
ufmod_library_LBB64_26:
        cmp byte[r15 + 3], 3
        jne ufmod_library_LBB64_29
        mov al, byte[r15 + 4]
        test al, al
        je ufmod_library_LBB64_29
ufmod_library_LBB64_28:
        mov byte[rbx + 1106], al
ufmod_library_LBB64_29:
        mov al, byte[r15 + 4]
        test al, al
        je ufmod_library_LBB64_31
        mov byte[rbx + 1127], al
ufmod_library_LBB64_31:
        cmp byte[r14 + 598], 0
        jne ufmod_library_LBB64_32
        mov eax, esi
        shr eax, 4
        cmp eax, 10
        je ufmod_library_LBB64_66
        cmp eax, 9
        je ufmod_library_LBB64_65
        cmp eax, 8
        jne ufmod_library_LBB64_32
        mov byte[rbx + 1087], 0
        lea rdi, [rbx + 1086]
        and esi, 15
        push 64
        pop rdx
        jmp ufmod_library_LBB64_64
ufmod_library_LBB64_65:
        mov byte[rbx + 1087], 0
        lea rdi, [rbx + 1086]
        shl sil, 4
        movzx esi, sil
        push 64
        pop rdx
ufmod_library_LBB64_64:
        call xm_param_slide
        jmp ufmod_library_LBB64_32
ufmod_library_LBB64_66:
        lea rdi, [rbx + 1116]
        shl sil, 4
        movzx esi, sil
        call UPDATE_EFFECT_MEMORY_XY
ufmod_library_LBB64_32:
        movzx eax, byte[r15 + 3]
        cmp eax, 8
        je ufmod_library_LBB64_92
        cmp eax, 11
        je ufmod_library_LBB64_71
        cmp eax, 49
        je ufmod_library_LBB64_106
        cmp eax, 13
        je ufmod_library_LBB64_107
        cmp eax, 14
        je ufmod_library_LBB64_76
        cmp eax, 15
        je ufmod_library_LBB64_75
        cmp eax, 16
        je ufmod_library_LBB64_70
        cmp eax, 18
        je ufmod_library_LBB64_73
        cmp eax, 19
        je ufmod_library_LBB64_102
        cmp eax, 21
        je ufmod_library_LBB64_96
        cmp eax, 23
        je ufmod_library_LBB64_98
        cmp eax, 24
        je ufmod_library_LBB64_67
        cmp eax, 27
        je ufmod_library_LBB64_104
        cmp eax, 30
        je ufmod_library_LBB64_90
        cmp eax, 31
        je ufmod_library_LBB64_77
        cmp eax, 32
        je ufmod_library_LBB64_80
        cmp eax, 33
        je ufmod_library_LBB64_88
        cmp eax, 34
        je ufmod_library_LBB64_84
        cmp eax, 35
        je ufmod_library_LBB64_97
        cmp eax, 36
        je ufmod_library_LBB64_101
        cmp eax, 38
        je ufmod_library_LBB64_93
        cmp eax, 39
        je ufmod_library_LBB64_91
        cmp eax, 40
        je ufmod_library_LBB64_72
        cmp eax, 42
        je ufmod_library_LBB64_86
        cmp eax, 43
        je ufmod_library_LBB64_81
        cmp eax, 46
        je ufmod_library_LBB64_83
        cmp eax, 12
        jne ufmod_library_LBB64_121
        mov byte[rbx + 1087], 0
        mov al, byte[r15 + 4]
        mov byte[rbx + 1086], al
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_67:
        movzx eax, byte[rbx + 1127]
        movzx esi, ax
        mov eax, esi
        shr eax, 4
        cmp eax, 15
        je ufmod_library_LBB64_122
        cmp eax, 14
        jne ufmod_library_LBB64_121
        and esi, 15
        jmp ufmod_library_LBB64_125
ufmod_library_LBB64_70:
        mov al, byte[r15 + 4]
        mov byte[r14 + 602], al
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_71:
        mov byte[r14 + 606], 1
        mov al, byte[r15 + 4]
        mov byte[r14 + 607], al
        mov byte[r14 + 608], 0
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_72:
        mov al, byte[r15 + 4]
        mov byte[rbx + 1089], al
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_73:
        mov al, byte[r15 + 4]
        test al, 15
        je ufmod_library_LBB64_111
        mov byte[rbx + 1102], al
        jmp ufmod_library_LBB64_117
ufmod_library_LBB64_75:
        mov al, byte[r15 + 4]
        mov byte[r14 + 604], al
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_76:
        mov al, byte[r15 + 4]
        mov byte[r14 + 603], al
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_77:
        movzx eax, byte[rbx + 1127]
        not eax
        test al, -16
        sete cl
        test al, 15
        sete al
        or al, cl
        jne ufmod_library_LBB64_79
        cmp byte[r14 + 590], 1
        jne ufmod_library_LBB64_121
ufmod_library_LBB64_79:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp xm_volume_slide_s3m
ufmod_library_LBB64_80:
        movzx edx, byte[rbx + 1127]
        jmp ufmod_library_LBB64_105
ufmod_library_LBB64_81:
        mov al, byte[r15 + 4]
        test al, al
        je ufmod_library_LBB64_112
        mov byte[rbx + 1095], al
        jmp ufmod_library_LBB64_115
ufmod_library_LBB64_83:
        mov rax, qword[rbx + 16]
        mov al, byte[rax + 4]
        mov byte[r14 + 601], al
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_84:
        mov al, byte[r15 + 4]
        test al, al
        je ufmod_library_LBB64_113
        shl al, 2
        mov byte[rbx + 1101], al
        jmp ufmod_library_LBB64_120
ufmod_library_LBB64_86:
        mov al, byte[r15 + 4]
        test al, al
        je ufmod_library_LBB64_114
        shl al, 4
        mov byte[rbx + 1094], al
        jmp ufmod_library_LBB64_115
ufmod_library_LBB64_88:
        mov al, byte[r15 + 4]
        test al, al
        je ufmod_library_LBB64_116
        shl al, 2
        mov byte[rbx + 1100], al
        jmp ufmod_library_LBB64_117
ufmod_library_LBB64_90:
        mov al, byte[r14 + 599]
        mov byte[rbx + 1109], al
        mov al, byte[r15 + 4]
        jmp ufmod_library_LBB64_94
ufmod_library_LBB64_91:
        mov al, byte[r15 + 4]
        mov byte[rbx + 1115], al
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_92:
        mov al, byte[r15 + 4]
        mov byte[rbx + 1088], al
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_93:
        mov al, byte[r15 + 4]
        test al, al
        je ufmod_library_LBB64_118
ufmod_library_LBB64_94:
        mov cl, byte[rbx + 1110]
        cmp al, cl
        jne ufmod_library_LBB64_109
        mov byte[rbx + 1110], 0
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_96:
        movzx eax, byte[r15 + 4]
        mov word[rbx + 1080], ax
        mov word[rbx + 1082], ax
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_97:
        mov al, byte[r15 + 4]
        mov byte[rbx + 1104], al
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_98:
        movzx eax, byte[rbx + 1127]
        movzx eax, ax
        mov ecx, eax
        shr ecx, 4
        cmp ecx, 15
        je ufmod_library_LBB64_123
        cmp ecx, 14
        jne ufmod_library_LBB64_121
        and eax, 15
        jmp ufmod_library_LBB64_124
ufmod_library_LBB64_101:
        mov al, byte[r15 + 4]
        mov byte[rbx + 1120], al
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_102:
        mov al, byte[r15 + 4]
        test al, al
        je ufmod_library_LBB64_119
        mov byte[rbx + 1103], al
        jmp ufmod_library_LBB64_120
ufmod_library_LBB64_104:
        lea rdi, [rbx + 1107]
        mov rax, qword[rbx + 16]
        movzx esi, byte[rax + 4]
        call UPDATE_EFFECT_MEMORY_XY
        movzx edx, byte[rbx + 1107]
ufmod_library_LBB64_105:
        mov rdi, r14
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp xm_multi_retrig_note
ufmod_library_LBB64_106:
        movzx esi, byte[rbx + 1127]
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp xm_tremor
ufmod_library_LBB64_107:
        mov byte[r14 + 605], 1
        mov al, byte[r15 + 4]
        jmp ufmod_library_LBB64_108
ufmod_library_LBB64_109:
        inc cl
        mov byte[rbx + 1110], cl
        mov byte[r14 + 606], 1
        mov al, byte[rbx + 1109]
        mov byte[r14 + 608], al
        movzx eax, word[r14 + 596]
        cmp ax, 256
        jae ufmod_library_LBB64_128
        mov byte[r14 + 607], al
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_111:
        mov al, byte[rbx + 1102]
        jmp ufmod_library_LBB64_117
ufmod_library_LBB64_112:
        mov al, byte[rbx + 1095]
        jmp ufmod_library_LBB64_115
ufmod_library_LBB64_113:
        mov al, byte[rbx + 1101]
        jmp ufmod_library_LBB64_120
ufmod_library_LBB64_114:
        mov al, byte[rbx + 1094]
ufmod_library_LBB64_115:
        mov byte[rbx + 1087], 0
        add rbx, 1086
        movzx esi, al
        push 64
        pop rdx
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp xm_param_slide
ufmod_library_LBB64_116:
        mov al, byte[rbx + 1100]
ufmod_library_LBB64_117:
        movzx esi, al
        neg esi
        push 1
        jmp ufmod_library_LBB64_126
ufmod_library_LBB64_118:
        mov al, byte[r14 + 599]
        mov byte[rbx + 1109], al
ufmod_library_LBB64_108:
        mov byte[r14 + 608], al
        jmp ufmod_library_LBB64_121
ufmod_library_LBB64_119:
        mov al, byte[rbx + 1103]
ufmod_library_LBB64_120:
        movzx eax, al
        movsx ecx, byte[rbx + 1105]
        xor edx, edx
        mov byte[rbx + 1105], dl
        mov byte[rbx + 1118], dl
        add ax, word[rbx + 1072]
        add eax, ecx
        mov word[rbx + 1072], ax
ufmod_library_LBB64_121:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ufmod_library_LBB64_122:
        shl esi, 2
        and esi, 60
        jmp ufmod_library_LBB64_125
ufmod_library_LBB64_123:
        shl eax, 2
        and eax, 60
ufmod_library_LBB64_124:
        neg eax
        movsx esi, ax
ufmod_library_LBB64_125:
        push 2
ufmod_library_LBB64_126:
        pop rdx
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp xm_pitch_slide
ufmod_library_LBB64_128:
        ud2
xm_pitch_slide:
        push rbp
        mov rbp, rsp
        movsx eax, byte[rdi + 1105]
        add ax, word[rdi + 1072]
        xor ecx, ecx
        mov byte[rdi + 1105], cl
        mov byte[rdi + 1118], cl
        cmp edx, 1
        je ufmod_library_LBB65_3
        cmp edx, 2
        jne ufmod_library_LBB65_2
        movzx eax, ax
        movsx ecx, si
        add ecx, eax
        mov eax, ecx
        shl eax, 15
        sar eax, 15
        cmp eax, ecx
        setne dl
        not dl
        test eax, eax
        setns al
        mov word[rdi + 1072], cx
        test dl, al
        jne ufmod_library_LBB65_7
        and qword[rdi + 8], 0
        jmp ufmod_library_LBB65_7
ufmod_library_LBB65_3:
        movzx eax, ax
        movsx ecx, si
        add ecx, eax
        mov eax, ecx
        shl eax, 15
        sar eax, 15
        cmp eax, ecx
        setne dl
        not dl
        test eax, eax
        setns al
        mov word[rdi + 1072], cx
        test dl, al
        jne ufmod_library_LBB65_7
        test si, si
        push 1
        pop rax
        mov ecx, 32767
        cmovle ecx, eax
        mov word[rdi + 1072], cx
        jmp ufmod_library_LBB65_7
ufmod_library_LBB65_2:
        add eax, esi
        mov word[rdi + 1072], ax
ufmod_library_LBB65_7:
        pop rbp
        ret
xm_trigger_note:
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
        cmp qword[rsi + 8], 0
        je ufmod_library_LBB66_5
        cmp word[rbx + 1072], 0
        je ufmod_library_LBB66_5
        push 13
        pop r15
ufmod_library_LBB66_3:
        cmp r15, 268
        je ufmod_library_LBB66_6
        mov rdi, r14
        mov rsi, rbx
        call xm_next_of_sample
        movss dword[rbx + 4*r15], xmm0
        inc r15
        jmp ufmod_library_LBB66_3
ufmod_library_LBB66_5:
        lea rdi, [rbx + 52]
        mov ecx, 1020
        xor eax, eax
        rep stosb
ufmod_library_LBB66_6:
        and dword[rbx + 48], 0
        movzx eax, byte[rbx + 1092]
        test rax, rax
        je ufmod_library_LBB66_8
        cmp al, byte[r14 + 71]
        ja ufmod_library_LBB66_8
        mov rcx, qword[r14 + 16]
        imul rax, rax, 304
        lea rdx, [rcx + rax]
        add rax, rcx
        add rax, -304
        mov qword[rbx], rax
        movzx ecx, byte[rbx + 1090]
        movzx r15d, word[rdx + 2*rcx - 202]
        cmp r15w, word[r14 + 68]
        jae ufmod_library_LBB66_8
        shl r15d, 4
        add r15, qword[r14 + 24]
        movsx eax, byte[r15 + 15]
        lea edx, [rax + rcx]
        add edx, -120
        cmp edx, -119
        jb ufmod_library_LBB66_25
        mov qword[rbx + 8], r15
        mov r13, qword[rbx + 16]
        cmp byte[r13], 98
        je ufmod_library_LBB66_25
        add eax, ecx
        movzx r12d, byte[r13 + 3]
        cmp r12d, 37
        jne ufmod_library_LBB66_16
        mov cl, byte[r13 + 4]
        add cl, cl
        add cl, -16
        mov byte[rbx + 1091], cl
        shl eax, 4
        movsx ecx, cl
        add eax, ecx
        add eax, 65520
        movsx esi, ax
        mov rdi, r14
        call xm_period
        mov word[rbx + 1072], ax
        jmp ufmod_library_LBB66_14
ufmod_library_LBB66_8:
        xorps xmm0, xmm0
        movups dqword[rbx], xmm0
        mov eax, 1086
ufmod_library_LBB66_24:
        mov byte[rbx + rax], 0
ufmod_library_LBB66_25:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ufmod_library_LBB66_16:
        movsx ecx, byte[r15 + 14]
        mov byte[rbx + 1091], cl
        shl eax, 4
        add eax, ecx
        add eax, 65520
        movsx esi, ax
        mov rdi, r14
        call xm_period
        mov word[rbx + 1072], ax
        cmp r12d, 51
        je ufmod_library_LBB66_18
        cmp r12d, 9
        jne ufmod_library_LBB66_14
ufmod_library_LBB66_18:
        mov al, byte[r13 + 4]
        test al, al
        je ufmod_library_LBB66_19
        mov byte[rbx + 1111], al
        jmp ufmod_library_LBB66_21
ufmod_library_LBB66_14:
        and dword[rbx + 24], 0
ufmod_library_LBB66_15:
        mov byte[rbx + 1112], 0
ufmod_library_LBB66_23:
        mov byte[rbx + 1105], 0
        mov eax, 1118
        jmp ufmod_library_LBB66_24
ufmod_library_LBB66_19:
        mov al, byte[rbx + 1111]
ufmod_library_LBB66_21:
        movzx eax, al
        shl eax, 20
        mov dword[rbx + 24], eax
        cmp r12d, 51
        je ufmod_library_LBB66_15
        mov ecx, dword[r15 + 4]
        shl ecx, 12
        cmp eax, ecx
        setae byte[rbx + 1112]
        jmp ufmod_library_LBB66_23
xm_key_off:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 1128], 0
        mov rax, qword[rdi]
        test rax, rax
        je ufmod_library_LBB67_2
        cmp byte[rax + 48], 0
        jne ufmod_library_LBB67_3
ufmod_library_LBB67_2:
        mov byte[rdi + 1086], 0
ufmod_library_LBB67_3:
        pop rbp
        ret
xm_trigger_instrument:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 1128], 1
        and word[rdi + 1082], 0
        xor eax, eax
        mov byte[rdi + 1108], al
        mov byte[rdi + 1125], al
        and dword[rdi + 1078], 0
        mov byte[rdi + 1087], al
        cmp byte[rdi + 1120], al
        js ufmod_library_LBB68_2
        mov byte[rdi + 1117], 0
ufmod_library_LBB68_2:
        cmp byte[rdi + 1115], 0
        js ufmod_library_LBB68_4
        mov byte[rdi + 1114], 0
ufmod_library_LBB68_4:
        pop rbp
        ret
xm_param_slide:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi]
        cmp sil, 16
        jae ufmod_library_LBB69_1
        xor edx, edx
        sub al, sil
        movzx ecx, al
        cmovb ecx, edx
        jmp ufmod_library_LBB69_3
ufmod_library_LBB69_1:
        shr sil, 4
        movzx ecx, sil
        add eax, ecx
        movzx edx, dl
        cmp eax, edx
        mov ecx, eax
        cmova ecx, edx
        cmp eax, 256
        cmovae ecx, edx
ufmod_library_LBB69_3:
        mov byte[rdi], cl
        pop rbp
        ret
UPDATE_EFFECT_MEMORY_XY:
        push rbp
        mov rbp, rsp
        mov eax, esi
        and eax, 15
        je ufmod_library_LBB70_2
        mov cl, byte[rdi]
        and cl, -16
        or al, cl
        mov byte[rdi], al
ufmod_library_LBB70_2:
        and esi, 240
        je ufmod_library_LBB70_4
        mov al, byte[rdi]
        and al, 15
        or sil, al
        mov byte[rdi], sil
ufmod_library_LBB70_4:
        pop rbp
        ret
xm_volume_slide_s3m:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi + 1127]
        mov ecx, eax
        and cl, 15
        mov edx, eax
        and dl, -16
        cmp cl, 15
        movzx edx, dl
        movzx ecx, cl
        cmovne edx, ecx
        test cl, cl
        cmove edx, eax
        cmp al, 16
        cmovb edx, eax
        mov byte[rdi + 1087], 0
        add rdi, 1086
        movzx esi, dl
        push 64
        pop rdx
        pop rbp
        jmp xm_param_slide
xm_multi_retrig_note:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, edx
        mov rbx, rsi
        mov rax, qword[rsi + 16]
        cmp byte[rax + 2], 0
        je ufmod_library_LBB72_2
        cmp byte[rdi + 598], 0
        je ufmod_library_LBB72_8
ufmod_library_LBB72_2:
        mov al, byte[rbx + 1108]
        inc al
        mov byte[rbx + 1108], al
        mov ecx, r14d
        and cl, 15
        cmp cl, al
        ja ufmod_library_LBB72_8
        mov byte[rbx + 1108], 0
        mov rsi, rbx
        call xm_trigger_note
        mov rax, qword[rbx + 16]
        mov al, byte[rax + 2]
        add al, -16
        cmp al, 65
        jb ufmod_library_LBB72_8
        movzx eax, r14b
        shr eax, 4
        lea rcx, [xm_multi_retrig_note.add]
        mov dl, byte[rbx + 1086]
        add dl, byte[rax + rcx]
        mov rsi, rax
        xor rsi, 8
        sub dl, byte[rsi + rcx]
        lea rcx, [xm_multi_retrig_note.mul]
        mov al, byte[rax + rcx]
        mul dl
        movzx eax, al
        div byte[rsi + rcx]
        mov byte[rbx + 1086], al
        cmp al, -17
        jbe ufmod_library_LBB72_6
        xor ecx, ecx
        jmp ufmod_library_LBB72_7
ufmod_library_LBB72_6:
        mov cl, 64
        cmp al, 65
        jb ufmod_library_LBB72_8
ufmod_library_LBB72_7:
        mov byte[rbx + 1086], cl
ufmod_library_LBB72_8:
        pop rbx
        pop r14
        pop rbp
        ret
xm_tremor:
        push rbp
        mov rbp, rsp
        sub byte[rdi + 1125], 1
        mov al, byte[rdi + 1126]
        jae ufmod_library_LBB73_2
        mov ecx, eax
        xor cl, 1
        mov byte[rdi + 1126], cl
        mov edx, esi
        shr dl, 4
        and sil, 15
        movzx esi, sil
        movzx edx, dl
        test al, al
        cmovne edx, esi
        mov byte[rdi + 1125], dl
        mov eax, ecx
ufmod_library_LBB73_2:
        shl al, 6
        xor al, 64
        mov byte[rdi + 1087], al
        pop rbp
        ret
        align 4
ufmod_library_LCPI74_0:
        dd 0xc3400000
ufmod_library_LCPI74_1:
        dd 0x46d60000
xm_period:
        cmp byte[rdi + 589], 1
        jne ufmod_library_LBB74_2
        push rbp
        mov rbp, rsp
        movsx eax, si
        cvtsi2ss xmm0, eax
        divss xmm0, dword[ufmod_library_LCPI74_0]
        call exp2f
        mulss xmm0, dword[ufmod_library_LCPI74_1]
        cvttss2si eax, xmm0
        pop rbp
        ret
ufmod_library_LBB74_2:
        cmp si, 1920
        jge ufmod_library_LBB74_5
        shl esi, 2
        mov eax, 7680
        sub eax, esi
        ret
ufmod_library_LBB74_5:
        ud2
        align 4
ufmod_library_LCPI75_0:
        dd 0x39800000
ufmod_library_LCPI75_1:
        dd 0x437f0000
xm_next_of_sample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r14, qword[rsi + 8]
        test r14, r14
        je ufmod_library_LBB75_5
        mov r15, rdi
        mov esi, dword[r14 + 4]
        mov r8d, dword[r14 + 8]
        mov edi, esi
        sub edi, r8d
        jb ufmod_library_LBB75_24
        cmp byte[rbx + 1112], 0
        je ufmod_library_LBB75_3
ufmod_library_LBB75_5:
        mov eax, dword[rbx + 48]
        xorps xmm0, xmm0
        cmp rax, 254
        ja ufmod_library_LBB75_23
        cvtsi2ss xmm1, eax
        movss xmm2, dword[rbx + 4*rax + 52]
        divss xmm1, dword[ufmod_library_LCPI75_1]
        jmp ufmod_library_LBB75_7
ufmod_library_LBB75_3:
        mov eax, esi
        shl eax, 12
        mov r12d, dword[rbx + 24]
        test r8d, r8d
        je ufmod_library_LBB75_4
        cmp r12d, eax
        jb ufmod_library_LBB75_10
        mov r9d, edi
        shl r9d, 12
        sub r12d, r9d
        mov dword[rbx + 24], r12d
        mov cl, byte[r14 + 12]
        and cl, 1
        or cl, 12
        mov r10d, r8d
        shl r10d, cl
        mov eax, r12d
        xor edx, edx
        div r10d
        mov r12d, edx
        add r12d, r9d
        mov dword[rbx + 24], r12d
        jmp ufmod_library_LBB75_10
ufmod_library_LBB75_4:
        cmp r12d, eax
        jae ufmod_library_LBB75_5
ufmod_library_LBB75_10:
        mov edx, r12d
        shr edx, 12
        test r8d, r8d
        je ufmod_library_LBB75_11
        test byte[r14 + 12], 1
        je ufmod_library_LBB75_13
        cmp edx, esi
        jae ufmod_library_LBB75_16
        lea r13d, [rdx + 1]
        cmp r13d, esi
        cmove r13d, edx
        jmp ufmod_library_LBB75_18
ufmod_library_LBB75_11:
        lea r13d, [rdx + 1]
        cmp r13d, esi
        cmovae r13d, edx
        jmp ufmod_library_LBB75_18
ufmod_library_LBB75_13:
        lea eax, [rdx + 1]
        cmp eax, esi
        cmovne edi, eax
        mov r13d, edi
        jmp ufmod_library_LBB75_18
ufmod_library_LBB75_16:
        not edx
        lea edx, [rdx + 2*rsi]
        cmp edx, edi
        jb ufmod_library_LBB75_24
        setne al
        movzx eax, al
        mov r13d, edx
        sub r13d, eax
        cmp r13d, edi
        jb ufmod_library_LBB75_24
ufmod_library_LBB75_18:
        cmp edx, esi
        jae ufmod_library_LBB75_24
        cmp r13d, esi
        jae ufmod_library_LBB75_24
        mov eax, r12d
        and eax, 4095
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[ufmod_library_LCPI75_0]
        movss dword[rbp - 48], xmm0
        mov rdi, r15
        mov rsi, r14
        call xm_sample_at
        movss dword[rbp - 44], xmm0
        mov rdi, r15
        mov rsi, r14
        mov edx, r13d
        call xm_sample_at
        movss xmm1, dword[rbp - 44]
        subss xmm0, xmm1
        mulss xmm0, dword[rbp - 48]
        addss xmm0, xmm1
        mov eax, dword[rbx + 48]
        cmp rax, 254
        ja ufmod_library_LBB75_22
        cvtsi2ss xmm1, eax
        divss xmm1, dword[ufmod_library_LCPI75_1]
        movss xmm2, dword[rbx + 4*rax + 52]
ufmod_library_LBB75_7:
        subss xmm0, xmm2
        mulss xmm0, xmm1
        addss xmm0, xmm2
        jmp ufmod_library_LBB75_23
ufmod_library_LBB75_22:
        add r12d, dword[rbx + 28]
        mov dword[rbx + 24], r12d
ufmod_library_LBB75_23:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ufmod_library_LBB75_24:
        ud2
        align 4
ufmod_library_LCPI76_0:
        dd 0x38000000
xm_sample_at:
        push rbp
        mov rbp, rsp
        cmp edx, dword[rsi + 4]
        jae ufmod_library_LBB76_3
        add edx, dword[rsi]
        cmp edx, dword[rdi + 56]
        jae ufmod_library_LBB76_3
        mov rax, qword[rdi + 32]
        mov ecx, edx
        movsx eax, word[rax + 2*rcx]
        cvtsi2ss xmm0, eax
        mulss xmm0, dword[ufmod_library_LCPI76_0]
        pop rbp
        ret
ufmod_library_LBB76_3:
        ud2
xm_tick_envelope:
        push rbp
        mov rbp, rsp
        mov al, byte[rsi + 48]
        cmp al, 1
        jbe ufmod_library_LBB77_19
        movzx r8d, byte[rsi + 50]
        cmp r8b, al
        jae ufmod_library_LBB77_19
        movzx r9d, byte[rsi + 51]
        cmp r9b, al
        jae ufmod_library_LBB77_19
        movzx ecx, word[rdx]
        mov dil, byte[rdi + 1128]
        cmp cx, word[rsi + 4*r9]
        jne ufmod_library_LBB77_8
        test dil, dil
        jne ufmod_library_LBB77_7
        cmp byte[rsi + 49], r9b
        jne ufmod_library_LBB77_7
        xor edi, edi
        jmp ufmod_library_LBB77_8
ufmod_library_LBB77_7:
        movzx ecx, word[rsi + 4*r8]
        mov word[rdx], cx
ufmod_library_LBB77_8:
        movsx r8, byte[rsi + 49]
        test r8, r8
        setns r9b
        test dil, r9b
        je ufmod_library_LBB77_9
        cmp cx, word[rsi + 4*r8]
        jne ufmod_library_LBB77_9
        mov al, byte[rsi + 4*r8 + 2]
        jmp ufmod_library_LBB77_18
ufmod_library_LBB77_9:
        dec al
        mov r8d, eax
ufmod_library_LBB77_10:
        sub r8b, 1
        jb ufmod_library_LBB77_19
        movzx edi, al
        lea r9d, [rdi - 1]
        mov eax, r8d
        cmp cx, word[rsi + 4*r9]
        jb ufmod_library_LBB77_10
        lea eax, [rcx + 1]
        mov word[rdx], ax
        movzx edx, word[rsi + 4*rdi - 4]
        cmp cx, dx
        jb ufmod_library_LBB77_19
        movzx r8d, word[rsi + 4*rdi]
        cmp r8w, dx
        jbe ufmod_library_LBB77_19
        mov al, byte[rsi + 4*rdi + 2]
        cmp r8w, cx
        jbe ufmod_library_LBB77_18
        movzx eax, al
        mov r9d, ecx
        sub r9d, edx
        mov r10d, 65535
        and r9d, r10d
        imul r9d, eax
        movzx esi, byte[rsi + 4*rdi - 2]
        mov eax, r8d
        sub eax, ecx
        and eax, r10d
        imul eax, esi
        add eax, r9d
        sub r8d, edx
        and r8d, r10d
        xor edx, edx
        div r8d
ufmod_library_LBB77_18:
        pop rbp
        ret
ufmod_library_LBB77_19:
        ud2
xm_waveform:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov ecx, edi
        and cl, 127
        cmp cl, 1
        je ufmod_library_LBB78_6
        and edi, 127
        cmp edi, 2
        je ufmod_library_LBB78_5
        cmp edi, 3
        je ufmod_library_LBB78_7
        cmp edi, 4
        je ufmod_library_LBB78_8
        mov ecx, eax
        shr cl, 2
        and cl, 15
        movzx edx, cl
        xor cl, 15
        test al, 64
        movzx ecx, cl
        cmove ecx, edx
        movzx ecx, cl
        lea rdx, [xm_waveform.sin_lut]
        movzx ecx, byte[rcx + rdx]
        mov edx, ecx
        neg dl
        test al, al
        movzx eax, dl
        cmovs eax, ecx
        jmp ufmod_library_LBB78_8
ufmod_library_LBB78_5:
        sar al, 7
        add al, -128
        jmp ufmod_library_LBB78_8
ufmod_library_LBB78_7:
        imul eax, dword[xm_waveform.state], 55797
        inc eax
        mov dword[xm_waveform.state], eax
        jmp ufmod_library_LBB78_8
ufmod_library_LBB78_6:
        not al
ufmod_library_LBB78_8:
        pop rbp
        ret
xm_vibrato:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        movsx eax, byte[rdi + 1105]
        xor ecx, ecx
        mov byte[rdi + 1105], cl
        mov byte[rdi + 1118], cl
        add word[rdi + 1072], ax
        mov rax, qword[rdi + 16]
        mov r14b, byte[rax + 3]
        movzx edi, byte[rdi + 1120]
        movzx esi, byte[rbx + 1117]
        call xm_waveform
        movsx ecx, al
        movzx esi, byte[rbx + 1116]
        mov eax, esi
        and eax, 15
        imul eax, ecx
        cmp r14b, 22
        push 64
        pop rcx
        push 16
        pop rdi
        cmove edi, ecx
        cwd
        idiv di
        mov byte[rbx + 1118], al
        shr sil, 2
        and sil, 60
        add byte[rbx + 1117], sil
        pop rbx
        pop r14
        pop rbp
        ret
xm_tone_portamento:
        push rbp
        mov rbp, rsp
        movzx eax, word[rsi + 1074]
        test eax, eax
        je ufmod_library_LBB80_3
        movzx ecx, word[rsi + 1072]
        test ecx, ecx
        je ufmod_library_LBB80_3
        movzx edx, byte[rsi + 1106]
        shl edx, 2
        sub eax, ecx
        cmp eax, edx
        cmovge eax, edx
        neg edx
        cmp eax, edx
        cmovg edx, eax
        movsx eax, byte[rsi + 1105]
        add eax, ecx
        add eax, edx
        xor ecx, ecx
        mov byte[rsi + 1105], cl
        mov byte[rsi + 1118], cl
        mov word[rsi + 1072], ax
        cmp byte[rsi + 1104], cl
        je ufmod_library_LBB80_3
        pop rbp
        jmp xm_round_period_to_semitone
ufmod_library_LBB80_3:
        pop rbp
        ret
xm_arpeggio:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        mov al, byte[rdi + 598]
        mov r15b, byte[rdi + 603]
        sub r15b, al
        test al, al
        sete al
        cmp r15b, 16
        sete cl
        or cl, al
        jne ufmod_library_LBB81_2
        mov r14d, edx
        cmp r15b, 16
        setae cl
        movzx eax, r15b
        mov dl, 3
        div dl
        movzx edx, ah
        test dl, dl
        setne al
        or al, cl
        jne ufmod_library_LBB81_3
ufmod_library_LBB81_2:
        mov byte[rbx + 1123], 0
        jmp ufmod_library_LBB81_7
ufmod_library_LBB81_3:
        mov byte[rbx + 1122], 1
        mov rsi, rbx
        mov r12d, edx
        call xm_round_period_to_semitone
        cmp r15b, 17
        setb al
        cmp r12b, 2
        setne cl
        test al, cl
        jne ufmod_library_LBB81_5
        and r14b, 15
        jmp ufmod_library_LBB81_6
ufmod_library_LBB81_5:
        shr r14b, 4
ufmod_library_LBB81_6:
        mov byte[rbx + 1123], r14b
ufmod_library_LBB81_7:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
xm_tremolo:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        mov cl, byte[rdi + 1114]
        mov al, byte[rdi + 1115]
        mov edx, eax
        and dl, 127
        cmp dl, 1
        jne ufmod_library_LBB82_2
        mov dl, -128
        sub dl, cl
        test cl, cl
        movzx edx, dl
        movzx esi, cl
        cmovs esi, edx
        mov cl, -128
        sub cl, sil
        cmp byte[r14 + 1117], 0
        movzx ecx, cl
        cmovns ecx, esi
ufmod_library_LBB82_2:
        movzx edi, al
        movzx esi, cl
        call xm_waveform
        movsx ecx, al
        mov eax, ebx
        and al, 15
        movzx eax, al
        imul eax, ecx
        mov cx, 32
        cwd
        idiv cx
        mov byte[r14 + 1087], al
        shr bl, 2
        and bl, 60
        add byte[r14 + 1114], bl
        pop rbx
        pop r14
        pop rbp
        ret
xm_round_period_to_semitone:
        push rbp
        mov rbp, rsp
        movsx eax, byte[rsi + 1105]
        add ax, word[rsi + 1072]
        xor ecx, ecx
        mov byte[rsi + 1105], cl
        mov byte[rsi + 1118], cl
        mov word[rsi + 1072], ax
        cmp byte[rdi + 589], cl
        jne ufmod_library_LBB83_2
        movzx eax, ax
        movsx ecx, byte[rsi + 1091]
        lea edx, [rax + 4*rcx]
        add edx, 32
        shl ecx, 2
        and edx, 65472
        sub edx, ecx
        sub eax, edx
        mov byte[rsi + 1105], al
        mov word[rsi + 1072], dx
ufmod_library_LBB83_2:
        pop rbp
        ret
        align 4
ufmod_library_LCPI84_0:
        dd 0x3e800000
xm_next_of_channel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rcx
        mov r15, rdx
        mov rbx, rsi
        mov r12, rdi
        call xm_next_of_sample
        mov al, byte[r12 + 329]
        test al, al
        je ufmod_library_LBB84_3
        cmp byte[r12 + 609], al
        jae ufmod_library_LBB84_2
ufmod_library_LBB84_3:
        mulss xmm0, dword[ufmod_library_LCPI84_0]
        movss xmm1, dword[rbx + 32]
        mulss xmm1, xmm0
        addss xmm1, dword[r15]
        lea rdi, [rbx + 32]
        movss dword[r15], xmm1
        mulss xmm0, dword[rbx + 36]
        lea r15, [rbx + 36]
        addss xmm0, dword[r14]
        movss dword[r14], xmm0
        inc dword[rbx + 48]
        movss xmm0, dword[rbx + 40]
        call XM_SLIDE_TOWARDS
        movss xmm0, dword[rbx + 44]
        mov rdi, r15
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp XM_SLIDE_TOWARDS
ufmod_library_LBB84_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 4
ufmod_library_LCPI85_0:
        dd 0x3b800000
ufmod_library_LCPI85_1:
        dd 0xbb800000
XM_SLIDE_TOWARDS:
        push rbp
        mov rbp, rsp
        movss xmm1, dword[rdi]
        ucomiss xmm1, xmm0
        jbe ufmod_library_LBB85_2
        addss xmm1, dword[ufmod_library_LCPI85_1]
        movss dword[rdi], xmm1
        ucomiss xmm0, xmm1
        ja ufmod_library_LBB85_3
        jmp ufmod_library_LBB85_4
ufmod_library_LBB85_2:
        addss xmm1, dword[ufmod_library_LCPI85_0]
        movss dword[rdi], xmm1
        ucomiss xmm1, xmm0
        jbe ufmod_library_LBB85_4
ufmod_library_LBB85_3:
        movss dword[rdi], xmm0
ufmod_library_LBB85_4:
        pop rbp
        ret
XM_PRESCAN_DATA_SIZE:
        db 20
ufmod_library_L_str:
        db 76,73,66,88,77,73,70,255,0
ufmod_library_L_str_1:
        db 69,120,116,101,110,100,101,100,32,77,111,100,117,108,101,58,32,0
ufmod_library_L_str_2:
        db 16,0,0,0
ufmod_library_L_str_3:
        db 83,67,82,77,0
ufmod_library_L_str_4:
        db 77,46,75,46,0
ufmod_library_L_str_5:
        db 77,33,75,33,0
ufmod_library_L_str_6:
        db 70,76,84,52,0
ufmod_library_L_str_7:
        db 67,68,56,49,0
ufmod_library_L_str_8:
        db 79,67,84,65,0
ufmod_library_L_str_9:
        db 79,75,84,65,0
ufmod_library_L_str_10:
        db 70,76,84,56,0
ufmod_library_L_str_11:
        db 67,72,78,0
ufmod_library_L_str_12:
        db 67,72,0
ufmod_library_L_str_13:
        db 67,78,0
ufmod_library_L_str_14:
        db 84,68,90,0
ufmod_library_L_str_15:
        db 1 dup 0
        align 16
uFMOD_SetVolume.scale:
        dw 0
        dw 130
        dw 164
        dw 207
        dw 260
        dw 328
        dw 413
        dw 519
        dw 654
        dw 823
        dw 1036
        dw 1305
        dw 1642
        dw 2068
        dw 2603
        dw 3277
        dw 4125
        dw 5193
        dw 6538
        dw 8231
        dw 10362
        dw 13045
        dw 16423
        dw 20675
        dw 26029
        dw 32768
xm_load_mod.x:
        db 106,100,94,89,84,79,75,70,66,63,59
        align 16
xm_multi_retrig_note.add:
        db 0,0,0,0,0,0,0,0,0,1,2,4,8,16,0,0
        align 16
xm_multi_retrig_note.mul:
        db 1,1,1,1,1,1,2,1,1,1,1,1,1,1,3,2
        align 16
xm_waveform.sin_lut:
        db 0,12,24,37,48,60,71,81,90,98,106,112,118,122,125,127
virtual at image_end
        align 8
song:
        rb 8
        align 16
title:
        rb 21
        align 4
draining:
        rb 1
        align 4
paused:
        rb 4
        align 4
flags:
        rb 4
        align 4
stats:
        rb 4
        align 4
position:
        rb 4
        align 8
frames:
        rb 8
        align 4
gain:
        rb 4
        align 16
mix:
        rb 8192
        align 16
pcm:
        rb 4096
        align 4
xm_waveform.state:
        rb 4
assert $-image_end<=16384
end virtual
