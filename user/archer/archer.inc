; Generated native x86-64 assembly.
archer_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        test rdi, rdi
        je archer_LBB0_23
        mov rax, 38654705673
        push 1
        pop rcx
        push 6
        pop rdx
        push 4
        pop rsi
archer_LBB0_2:
        movzx r8d, byte[rdi]
        lea r9d, [r8 - 78]
        cmp r9d, 37
        ja archer_LBB0_15
        bt rax, r9
        jae archer_LBB0_9
        cmp r8b, 97
        jae archer_LBB0_12
        xor r9d, r9d
        mov r10, rcx
archer_LBB0_6:
        cmp r10, 7
        je archer_LBB0_16
        movzx r11d, byte[rdi + r10]
        lea ebx, [r11 - 58]
        cmp bl, -10
        jb archer_LBB0_30
        imul r9d, r9d, 10
        add r9d, r11d
        add r9d, -48
        inc r10
        jmp archer_LBB0_6
archer_LBB0_9:
        cmp r9, 4
        je archer_LBB0_20
        cmp r9, 37
        jne archer_LBB0_15
        mov byte[stay], 1
        jmp archer_LBB0_22
archer_LBB0_12:
        mov r9, rcx
archer_LBB0_13:
        cmp r9, 5
        je archer_LBB0_17
        cmp byte[rdi + r9], 0
        lea r9, [r9 + 1]
        jne archer_LBB0_13
        jmp archer_LBB0_30
archer_LBB0_15:
        cmp r8d, 32
        je archer_LBB0_22
        jmp archer_LBB0_24
archer_LBB0_16:
        mov r10, rdx
        jmp archer_LBB0_18
archer_LBB0_17:
        mov r9d, dword[rdi + 1]
        mov r10, rsi
archer_LBB0_18:
        add rdi, r10
        or r8d, 32
        cmp r8d, 110
        jne archer_LBB0_21
        mov dword[member], r9d
        jmp archer_LBB0_22
archer_LBB0_20:
        mov byte[raw_mode], 1
        jmp archer_LBB0_22
archer_LBB0_21:
        mov dword[offset], r9d
archer_LBB0_22:
        inc rdi
        jmp archer_LBB0_2
archer_LBB0_23:
        lea rax, [archer_L_str]
        jmp archer_LBB0_31
archer_LBB0_24:
        cmp r8d, 34
        jne archer_LBB0_30
        xor ecx, ecx
        lea rax, [options.name]
archer_LBB0_26:
        mov dl, byte[rdi + rcx + 1]
        test dl, dl
        je archer_LBB0_188
        cmp dl, 34
        je archer_LBB0_188
        cmp rcx, 4094
        ja archer_LBB0_188
        mov byte[rcx + rax], dl
        inc rcx
        jmp archer_LBB0_26
archer_LBB0_30:
        mov rax, rdi
archer_LBB0_31:
        xor r13d, r13d
        push -1
        pop r15
        push 4
        pop rdi
        mov r12, r15
archer_LBB0_32:
        cmp byte[rax], 0
        je archer_LBB0_38
        and dword[picture], 0
        mov rsi, rax
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js archer_LBB0_114
        mov r13, rax
        mov qword[rbp - 48], 0
        push 7
        pop rbx
        mov rdi, rbx
        mov rsi, rax
        xor edx, edx
        push 2
        pop rcx
        xor r8d, r8d
        call native_call
        mov edx, dword[offset]
        sub rax, rdx
        mov qword[rbp - 80], rax
        dec rax
        cmp rax, 16777215
        ja archer_LBB0_39
        mov rdi, rbx
        mov rsi, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, dword[offset]
        xor r15d, r15d
        cmp rax, rcx
        jne archer_LBB0_40
        push 10
        pop rdi
        push 48
        pop rsi
        mov rbx, qword[rbp - 80]
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        mov qword[rbp - 112], rax
        jle archer_LBB0_41
        push 5
        pop rdi
        mov rsi, r13
        mov r14, rax
        mov rdx, rax
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        cmp rax, rbx
        sete bl
        mov r15b, 1
        jmp archer_LBB0_43
archer_LBB0_38:
        mov r14d, dword[picture]
        jmp archer_LBB0_116
archer_LBB0_39:
        xor r15d, r15d
        mov qword[rbp - 112], 0
        xor r14d, r14d
archer_LBB0_42:
        xor ebx, ebx
        jmp archer_LBB0_43
archer_LBB0_40:
        mov qword[rbp - 112], 0
        xor ebx, ebx
        xor r14d, r14d
archer_LBB0_43:
        push 6
        pop rdi
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 72], r14
        mov rsi, qword[rbp - 80]
        mov qword[rbp - 64], rsi
        test bl, bl
        je archer_LBB0_103
        cmp byte[raw_mode], 1
        mov qword[rbp - 128], r15
        jne archer_LBB0_48
        lea rdi, [rbp - 72]
        lea rsi, [rbp - 104]
        call expand
archer_LBB0_46:
archer_LBB0_47:
        mov qword[rbp - 48], rax
        jmp archer_LBB0_102
archer_LBB0_48:
        mov rdi, r14
        cmp rsi, 8
        jb archer_LBB0_53
        mov eax, dword[rdi]
        cmp eax, 1196314761
        jne archer_LBB0_55
        cmp dword[rdi + 4], 169478669
        jne archer_LBB0_71
        call show_png
        mov dword[picture], eax
        xor ecx, ecx
        test eax, eax
        setne cl
archer_LBB0_52:
        mov qword[rbp - 48], rcx
        jmp archer_LBB0_102
archer_LBB0_53:
        cmp rsi, 2
        jb archer_LBB0_72
        movzx eax, word[rdi]
archer_LBB0_55:
        cmp ax, -29921
        jne archer_LBB0_71
        cmp rsi, 18
        jb archer_LBB0_101
        mov qword[rbp - 48], 0
        cmp byte[rdi + 2], 8
        jne archer_LBB0_102
        movzx eax, byte[rdi + 3]
        cmp eax, 31
        ja archer_LBB0_102
        add rsi, -8
        push 10
        pop r13
        test al, 4
        jne archer_LBB0_177
archer_LBB0_60:
        mov r15, rsi
        push 8
        pop rcx
archer_LBB0_61:
        cmp ecx, 16
        ja archer_LBB0_179
        test ecx, eax
        je archer_LBB0_70
        mov rdx, r15
        cmp r13, r15
        cmova rdx, r13
archer_LBB0_64:
        cmp rdx, r13
        je archer_LBB0_68
        cmp byte[rdi + r13], 0
        je archer_LBB0_67
        inc r13
        jmp archer_LBB0_64
archer_LBB0_67:
        mov rdx, r13
archer_LBB0_68:
        cmp rdx, r15
        je archer_LBB0_102
        inc rdx
        mov r13, rdx
archer_LBB0_70:
        add ecx, ecx
        jmp archer_LBB0_61
archer_LBB0_41:
        mov r14, rax
        jmp archer_LBB0_42
archer_LBB0_71:
        cmp rsi, 22
        jae archer_LBB0_92
archer_LBB0_72:
        mov dword[rbp - 52], 0
archer_LBB0_73:
        mov qword[rbp - 120], 0
        mov eax, dword[member]
        mov dword[rbp - 92], eax
        xor r14d, r14d
        mov qword[rbp - 80], rdi
        mov qword[rbp - 88], rsi
archer_LBB0_74:
        lea rax, [r14 + 512]
        mov r15, rsi
        sub r15, rax
        jb archer_LBB0_90
        cmp byte[rdi + r14], 0
        je archer_LBB0_90
        mov qword[rbp - 48], rax
        lea r13, [rdi + r14]
        mov ebx, 256
        xor eax, eax
archer_LBB0_77:
        cmp rax, 512
        je archer_LBB0_81
        lea ecx, [rax - 156]
        cmp ecx, -9
        ja archer_LBB0_80
        movzx ecx, byte[r13 + rax]
        add rbx, rcx
archer_LBB0_80:
        inc rax
        jmp archer_LBB0_77
archer_LBB0_81:
        lea rdi, [r13 + 148]
        push 8
        pop rsi
        call octal
        cmp rax, rbx
        jne archer_LBB0_98
        lea rdi, [r13 + 124]
        push 12
        pop rsi
        call octal
        test rax, rax
        js archer_LBB0_101
        mov r14, rax
        cmp rax, r15
        ja archer_LBB0_101
        movzx eax, byte[r13 + 156]
        lea ecx, [rax - 75]
        cmp ecx, 45
        ja archer_LBB0_88
        mov rdx, 35184640524291
        bt rdx, rcx
        jae archer_LBB0_88
        mov rdi, qword[rbp - 80]
archer_LBB0_87:
        add r14, 511
        mov rax, 9223372036854775296
        and r14, rax
        add r14, qword[rbp - 48]
        mov rsi, qword[rbp - 88]
        jmp archer_LBB0_74
archer_LBB0_88:
        mov rcx, qword[rbp - 120]
        cmp ecx, dword[rbp - 92]
        mov rdi, qword[rbp - 80]
        je archer_LBB0_149
        inc ecx
        mov qword[rbp - 120], rcx
        jmp archer_LBB0_87
archer_LBB0_90:
        mov qword[rbp - 48], 0
        test r14, r14
        jne archer_LBB0_102
archer_LBB0_91:
        cmp dword[rbp - 92], 0
        sete al
        mov ecx, dword[rbp - 52]
        and cl, al
        movzx eax, cl
        jmp archer_LBB0_47
archer_LBB0_92:
        lea rax, [rdi + rsi]
        push 22
        pop rdx
        xor ecx, ecx
archer_LBB0_93:
        lea r8, [rsi + rcx]
        add r8, -22
        cmp dword[rax + rcx - 22], 101010256
        jne archer_LBB0_95
        movzx r9d, word[rax + rcx - 2]
        add r9, rcx
        je archer_LBB0_100
archer_LBB0_95:
        test r8, r8
        je archer_LBB0_72
        cmp rdx, 65556
        ja archer_LBB0_72
        dec rcx
        inc rdx
        jmp archer_LBB0_93
archer_LBB0_98:
        mov qword[rbp - 48], 0
        test r14, r14
        jne archer_LBB0_102
        cmp dword[r13 + 257], 1635021685
        jne archer_LBB0_91
        jmp archer_LBB0_102
archer_LBB0_100:
        lea r9, [rsi + rcx]
        cmp dword[rdi + r9 - 18], 0
        je archer_LBB0_152
archer_LBB0_101:
        mov qword[rbp - 48], 0
archer_LBB0_102:
        mov r15, qword[rbp - 128]
archer_LBB0_103:
        mov rbx, qword[rbp - 48]
        test ebx, ebx
        je archer_LBB0_106
        cmp dword[picture], 0
        jne archer_LBB0_106
        mov rcx, qword[rbp - 72]
        mov r8, qword[rbp - 64]
        push 11
        pop rdi
        xor esi, esi
        lea rdx, [archer_L_str_2]
        call native_call
        xor ebx, ebx
        test rax, rax
        sete bl
archer_LBB0_106:
        mov rdx, qword[scratch]
        test rdx, rdx
        je archer_LBB0_108
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
archer_LBB0_108:
        and qword[scratch], 0
        test r15b, r15b
        je archer_LBB0_110
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, qword[rbp - 112]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
archer_LBB0_110:
        test ebx, ebx
        push -1
        pop r15
        je archer_LBB0_113
        cmp dword[picture], 0
        jne archer_LBB0_113
        lea rdi, [archer_L_str_3]
        call log_line
        xor r13d, r13d
        push 10
        pop rdi
        push 26
        pop rsi
        lea rdx, [archer_L_str_4]
        lea rcx, [archer_L_str_2]
        xor r8d, r8d
        call native_call
        jmp archer_LBB0_115
archer_LBB0_113:
        xor r13d, r13d
        test ebx, ebx
        jne archer_LBB0_115
archer_LBB0_114:
        lea rdi, [archer_L_str_1]
        call log_line
        push 1
        pop rax
        mov r13d, eax
archer_LBB0_115:
        mov r14d, dword[picture]
        test r14d, r14d
        setne al
        or al, byte[stay]
        mov ebx, r13d
        test al, 1
        je archer_LBB0_187
archer_LBB0_116:
        test r14d, r14d
        je archer_LBB0_118
        movzx ebx, r14w
        shr r14d, 16
        jmp archer_LBB0_130
archer_LBB0_118:
        test r13d, r13d
        mov eax, 10040115
        mov ecx, 3362424
        cmove eax, ecx
        xor ecx, ecx
        lea rdx, [frame]
archer_LBB0_119:
        cmp rcx, 4608
        je archer_LBB0_121
        mov dword[rcx + rdx], eax
        add rcx, 4
        jmp archer_LBB0_119
archer_LBB0_121:
        call glyphs
        lea rcx, [frame+1428]
        xor edx, edx
archer_LBB0_122:
        cmp rdx, 9
        je archer_LBB0_129
        xor esi, esi
archer_LBB0_124:
        cmp rsi, 6
        je archer_LBB0_128
        movzx edi, byte[rax + rdx + 576]
        bt edi, esi
        jae archer_LBB0_127
        mov dword[rcx + 4*rsi], 16777215
archer_LBB0_127:
        inc rsi
        jmp archer_LBB0_124
archer_LBB0_128:
        inc rdx
        add rcx, 192
        jmp archer_LBB0_122
archer_LBB0_129:
        push 24
        pop r14
        push 48
        pop rbx
archer_LBB0_130:
        mov edx, r14d
        shl edx, 16
        or edx, ebx
        push 13
        pop rdi
        push 31
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov edi, ebx
        mov esi, r14d
        call present
archer_LBB0_131:
        cmp qword[dialog_pid], 0
        je archer_LBB0_134
        call picked_file
        test rax, rax
        jne archer_LBB0_148
        mov r8, qword[dialog_pid]
        mov esi, 259
        test r8, r8
        jne archer_LBB0_135
archer_LBB0_134:
        xor r8d, r8d
        push 3
        pop rsi
archer_LBB0_135:
        mov rdx, r12
        sar rdx, 63
        or rdx, 1
        xor ebx, ebx
        push 15
        pop rdi
        xor ecx, ecx
        call native_call
        test rax, rax
        js archer_LBB0_187
        mov r14, rax
        test r14b, 1
        je archer_LBB0_141
        call key_event
        cmp al, 13
        je archer_LBB0_140
        movzx eax, al
        cmp eax, 32
        je archer_LBB0_140
        cmp eax, 27
        jne archer_LBB0_141
        jmp archer_LBB0_187
archer_LBB0_140:
        call open_file_dialog
archer_LBB0_141:
        test r14b, 2
        je archer_LBB0_145
        call click_event
        cmp eax, -1
        je archer_LBB0_145
        test r12, r12
        jns archer_LBB0_187
        call clock_ticks
        mov r12, rax
archer_LBB0_145:
        test r12, r12
        js archer_LBB0_131
        call clock_ticks
        sub rax, r12
        cmp rax, 30
        jl archer_LBB0_131
        call open_file_dialog
        mov r12, r15
        jmp archer_LBB0_131
archer_LBB0_148:
        push 4
        pop rdi
        jmp archer_LBB0_32
archer_LBB0_149:
        mov qword[rbp - 48], 0
        cmp eax, 48
        je archer_LBB0_151
        test eax, eax
        jne archer_LBB0_102
archer_LBB0_151:
        add r13, 512
        mov qword[rbp - 72], r13
        mov qword[rbp - 64], r14
        push 1
        pop rax
        jmp archer_LBB0_46
archer_LBB0_152:
        mov qword[rbp - 48], 0
        movzx edx, word[rcx + rax - 14]
        cmp dx, word[rcx + rax - 12]
        jne archer_LBB0_102
        mov r10d, dword[member]
        cmp r10d, edx
        jae archer_LBB0_102
        mov esi, dword[rdi + r9 - 10]
        mov r11d, dword[rdi + r9 - 6]
        lea rdx, [r11 + rsi]
        cmp rdx, r8
        ja archer_LBB0_102
        mov qword[rbp - 88], r11
        mov r14, rdi
        mov rdi, r9
        sub rdi, rsi
        add rdi, -22
        inc r10d
        mov r11, rdi
archer_LBB0_156:
        mov rbx, r9
        sub rbx, r11
        add rbx, -22
        cmp rbx, 46
        jb archer_LBB0_102
        cmp dword[r14 + r11], 33639248
        jne archer_LBB0_102
        lea r13, [r14 + r11]
        movzx ebx, word[r13 + 28]
        movzx r15d, word[r13 + 30]
        movzx edx, word[r13 + 32]
        add r11, rbx
        add r11, r15
        add r11, rdx
        add r11, 46
        cmp r11, r8
        ja archer_LBB0_102
        dec r10d
        jne archer_LBB0_156
        test rbx, rbx
        je archer_LBB0_102
        cmp byte[r13 + rbx + 45], 47
        je archer_LBB0_102
        cmp word[r13 + 34], 0
        jne archer_LBB0_102
        test byte[r13 + 8], 1
        jne archer_LBB0_102
        mov r8d, dword[r13 + 42]
        mov r10, r8
        sub r10, rsi
        sub r10, qword[rbp - 88]
        mov rdx, qword[rbp - 80]
        add rdx, r10
        add rdx, rcx
        add rdx, 8
        cmp rdx, rdi
        ja archer_LBB0_102
        add r10, rax
        cmp dword[rcx + r10 - 22], 67324752
        jne archer_LBB0_102
        movzx r9d, word[r13 + 10]
        cmp word[rcx + r10 - 14], r9w
        jne archer_LBB0_102
        test byte[rcx + r10 - 16], 1
        jne archer_LBB0_102
        mov r14d, dword[r13 + 24]
        cmp r14d, 16777216
        ja archer_LBB0_102
        mov ebx, dword[r13 + 20]
        movzx edx, word[rcx + r10 + 4]
        movzx r10d, word[rcx + r10 + 6]
        add r8, rdx
        lea rdx, [r10 + rbx]
        add rdx, r8
        sub rdx, rsi
        sub rdx, qword[rbp - 88]
        mov r11, qword[rbp - 80]
        add r11, rdx
        lea rdx, [rcx + r11]
        add rdx, 8
        cmp rdx, rdi
        ja archer_LBB0_102
        add r8, r10
        sub r8, rsi
        sub r8, qword[rbp - 88]
        add rax, r8
        add rax, rcx
        add rax, 8
        mov qword[rbp - 72], rax
        mov qword[rbp - 64], rbx
        mov qword[rbp - 48], 0
        test r9d, r9d
        je archer_LBB0_175
        cmp r9d, 8
        jne archer_LBB0_102
        lea rdi, [rbp - 72]
        lea rsi, [rbp - 104]
        call expand
        test eax, eax
        je archer_LBB0_102
        cmp qword[rbp - 104], rbx
        jne archer_LBB0_102
        mov rbx, qword[rbp - 64]
archer_LBB0_175:
        cmp rbx, r14
        jne archer_LBB0_102
        mov rdi, qword[rbp - 72]
        mov rsi, r14
        call crc
        xor ecx, ecx
        cmp eax, dword[r13 + 16]
        sete cl
        jmp archer_LBB0_52
archer_LBB0_177:
        cmp rsi, 12
        jb archer_LBB0_102
        movzx r13d, word[rdi + 10]
        add r13, 12
        cmp rsi, r13
        jae archer_LBB0_60
        jmp archer_LBB0_102
archer_LBB0_179:
        test al, 2
        jne archer_LBB0_185
        mov rbx, r13
archer_LBB0_181:
        mov r14, rdi
        lea rax, [rdi + rbx]
        mov qword[rbp - 72], rax
        mov r13, r15
        sub r15, rbx
        mov qword[rbp - 64], r15
        lea rdi, [rbp - 72]
        lea rsi, [rbp - 104]
        call expand
        test eax, eax
        je archer_LBB0_102
        cmp qword[rbp - 104], r15
        jne archer_LBB0_102
        mov rsi, qword[rbp - 64]
        mov eax, dword[r14 + r13 + 4]
        cmp rsi, rax
        jne archer_LBB0_102
        mov r15, qword[rbp - 72]
        mov rdi, r15
        mov rbx, rsi
        call crc
        mov rsi, rbx
        mov cl, 1
        mov dword[rbp - 52], ecx
        cmp eax, dword[r14 + r13]
        mov rdi, r15
        je archer_LBB0_73
        jmp archer_LBB0_102
archer_LBB0_185:
        lea rbx, [r13 + 2]
        cmp rbx, r15
        ja archer_LBB0_102
        mov rsi, r13
        mov r14, rdi
        call crc
        mov rdi, r14
        cmp word[r14 + r13], ax
        jne archer_LBB0_102
        jmp archer_LBB0_181
archer_LBB0_187:
        mov eax, ebx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
archer_LBB0_188:
        mov byte[rcx + rax], 0
        jmp archer_LBB0_31
log_line:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        push -1
        pop rcx
archer_LBB1_1:
        cmp byte[rdx + rcx + 1], 0
        lea rcx, [rcx + 1]
        jne archer_LBB1_1
        push 13
        pop rdi
        push 39
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
expand:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, rsi
        mov r14, rdi
        xor ebx, ebx
        push 10
        pop rdi
        push 48
        pop rsi
        mov edx, 16777216
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[scratch], rax
        test rax, rax
        jle archer_LBB2_1
        mov rdi, qword[r14]
        mov rsi, qword[r14 + 8]
        add rsi, rdi
        mov ecx, 16777216
        mov rdx, rax
        mov r8, r15
        call unpack
        test rax, rax
        js archer_LBB2_4
        mov rcx, qword[scratch]
        mov qword[r14], rcx
        mov qword[r14 + 8], rax
        push 1
        pop rbx
        jmp archer_LBB2_4
archer_LBB2_1:
        and qword[scratch], 0
archer_LBB2_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
crc:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
        push 8
        pop rcx
archer_LBB3_2:
        sub rsi, 1
        jb archer_LBB3_6
        movzx edx, byte[rdi]
        xor eax, edx
        mov edx, ecx
archer_LBB3_4:
        sub edx, 1
        jb archer_LBB3_1
        mov r8d, eax
        shr r8d, 1
        and eax, 1
        neg eax
        and eax, -306674912
        xor eax, r8d
        jmp archer_LBB3_4
archer_LBB3_1:
        inc rdi
        jmp archer_LBB3_2
archer_LBB3_6:
        not eax
        pop rbp
        ret
octal:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor edx, edx
        push -1
        pop rax
archer_LBB4_1:
        cmp rcx, rdx
        je archer_LBB4_9
        cmp byte[rdi + rdx], 32
        jne archer_LBB4_4
        inc rdx
        jmp archer_LBB4_1
archer_LBB4_4:
        cmp ecx, edx
        je archer_LBB4_9
        cmp byte[rdi + rdx], 0
        je archer_LBB4_9
        xor esi, esi
archer_LBB4_7:
        cmp rdx, rcx
        jae archer_LBB4_8
        movzx r8d, byte[rdi + rdx]
        test r8b, -33
        je archer_LBB4_8
        lea r9d, [r8 - 56]
        cmp r9b, -8
        jb archer_LBB4_9
        lea rsi, [r8 + 8*rsi]
        add rsi, -48
        inc rdx
        jmp archer_LBB4_7
archer_LBB4_8:
        mov rax, rsi
archer_LBB4_9:
        pop rbp
        ret
archer_L_str:
        db 1 dup 0
archer_L_str_1:
        db 64,82,67,72,69,82,32,99,97,110,110,111,116,32,117,110,112,97,99,107,32,102,105,108,101,32,111,114,32,109,101,109,98,101,114,10,0
archer_L_str_2:
        db 47,79,85,84,46,84,88,84,0
archer_L_str_3:
        db 64,82,67,72,69,82,32,115,97,118,101,100,32,47,79,85,84,46,84,88,84,10,0
archer_L_str_4:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
virtual at archer_bss
        align 4
picture:
        rb 4
        align 4
stay:
        rb 1
        align 16
options.name:
        rb 4096
        align 4
raw_mode:
        rb 1
        align 4
member:
        rb 4
        align 4
offset:
        rb 4
        align 8
scratch:
        rb 8
end virtual
