; libudis86, Copyright (c) 2002-2007 Vivek Mohan. See udcli.c.
; Generated native x86-64 assembly.
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
udis_LBB0_1:
        cmp rdx, rcx
        je udis_LBB0_3
        mov byte[rax + rcx], sil
        inc rcx
        jmp udis_LBB0_1
udis_LBB0_3:
        pop rbp
        ret
ud_set_input_hook:
        push rbp
        mov rbp, rsp
        mov qword[rdi], rsi
        and word[rdi + 8], 0
        xor eax, eax
        mov byte[rdi + 24], al
        mov byte[rdi + 48], al
        pop rbp
        ret
ud_set_input_buffer:
        push rbp
        mov rbp, rsp
        lea rax, [inp_buff_hook]
        mov qword[rdi], rax
        mov qword[rdi + 32], rsi
        add rdx, rsi
        mov qword[rdi + 40], rdx
        and word[rdi + 8], 0
        xor eax, eax
        mov byte[rdi + 24], al
        mov byte[rdi + 48], al
        pop rbp
        ret
inp_buff_hook:
        mov rax, qword[rdi + 32]
        cmp rax, qword[rdi + 40]
        jae udis_LBB3_1
        push rbp
        mov rbp, rsp
        lea rcx, [rax + 1]
        mov qword[rdi + 32], rcx
        movzx eax, byte[rax]
        pop rbp
        ret
udis_LBB3_1:
        push -1
        pop rax
        ret
ud_input_skip:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
udis_LBB4_1:
        sub rbx, 1
        jb udis_LBB4_3
        mov rdi, r14
        call qword[r14]
        jmp udis_LBB4_1
udis_LBB4_3:
        pop rbx
        pop r14
        pop rbp
        ret
ud_input_end:
        push rbp
        mov rbp, rsp
        mov cl, byte[rdi + 8]
        xor eax, eax
        cmp cl, byte[rdi + 9]
        jne udis_LBB5_2
        xor eax, eax
        cmp byte[rdi + 48], 0
        setne al
udis_LBB5_2:
        pop rbp
        ret
inp_next:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov al, byte[rdi + 8]
        cmp al, byte[rdi + 9]
        jne udis_LBB6_1
        cmp byte[rbx + 48], 0
        jne udis_LBB6_4
        mov rdi, rbx
        call qword[rbx]
        cmp eax, -1
        je udis_LBB6_4
        mov cl, byte[rbx + 9]
        inc cl
        mov byte[rbx + 9], cl
        mov byte[rbx + 8], cl
        movzx ecx, cl
        mov byte[rbx + rcx + 555], al
        jmp udis_LBB6_6
udis_LBB6_1:
        inc al
        mov byte[rbx + 8], al
        movzx eax, al
        mov al, byte[rbx + rax + 555]
udis_LBB6_6:
        movzx ecx, byte[rbx + 24]
        lea edx, [rcx + 1]
        mov byte[rbx + 24], dl
        mov byte[rbx + rcx + 811], al
        jmp udis_LBB6_7
udis_LBB6_4:
        mov al, 1
        mov byte[rbx + 536], al
        mov byte[rbx + 48], al
        xor eax, eax
udis_LBB6_7:
        add rsp, 8
        pop rbx
        pop rbp
        ret
inp_back:
        push rbp
        mov rbp, rsp
        mov al, byte[rdi + 24]
        test al, al
        je udis_LBB7_2
        dec byte[rdi + 8]
        dec al
        mov byte[rdi + 24], al
udis_LBB7_2:
        pop rbp
        ret
inp_peek:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call inp_next
        mov r14d, eax
        cmp byte[rbx + 536], 0
        jne udis_LBB8_2
        mov rdi, rbx
        call inp_back
udis_LBB8_2:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
inp_move:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
udis_LBB9_1:
        sub rbx, 1
        jb udis_LBB9_3
        mov rdi, r14
        call inp_next
        jmp udis_LBB9_1
udis_LBB9_3:
        pop rbx
        pop r14
        pop rbp
        ret
inp_uint8:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp inp_next
inp_uint16:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call inp_next
        mov r14d, eax
        mov rdi, rbx
        call inp_next
        movzx ecx, r14b
        movzx eax, al
        shl eax, 8
        or eax, ecx
        pop rbx
        pop r14
        pop rbp
        ret
inp_uint32:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        call inp_next
        movzx r14d, al
        mov rdi, rbx
        call inp_next
        movzx r15d, al
        shl r15d, 8
        or r15d, r14d
        mov rdi, rbx
        call inp_next
        movzx r14d, al
        shl r14d, 16
        or r14d, r15d
        mov rdi, rbx
        call inp_next
        movzx eax, al
        shl eax, 24
        or eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
inp_uint64:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        call inp_next
        movzx r14d, al
        mov rdi, rbx
        call inp_next
        movzx r15d, al
        shl r15d, 8
        or r15, r14
        mov rdi, rbx
        call inp_next
        movzx r14d, al
        shl r14d, 16
        or r14, r15
        mov rdi, rbx
        call inp_next
        movzx r15d, al
        shl r15d, 24
        or r15, r14
        mov rdi, rbx
        call inp_next
        movzx r14d, al
        shl r14, 32
        or r14, r15
        mov rdi, rbx
        call inp_next
        movzx r15d, al
        shl r15, 40
        or r15, r14
        mov rdi, rbx
        call inp_next
        movzx r14d, al
        shl r14, 48
        or r14, r15
        mov rdi, rbx
        call inp_next
        movzx eax, al
        shl rax, 56
        or rax, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ud_lookup_mnemonic:
        push rbp
        mov rbp, rsp
        cmp edi, 548
        ja udis_LBB14_1
        mov eax, edi
        lea rcx, [ud_mnemonics_str]
        mov rax, qword[rcx + 8*rax]
        jmp udis_LBB14_3
udis_LBB14_1:
        xor eax, eax
udis_LBB14_3:
        pop rbp
        ret
ud_decode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov byte[rdi + 24], 0
        call clear_insn
        cmp byte[rbx + 536], 0
        je udis_LBB15_7
udis_LBB15_1:
        mov rdi, rbx
        call clear_insn
        lea rax, [ie_invalid]
        mov qword[rbx + 880], rax
        mov eax, dword[ie_invalid]
        mov dword[rbx + 432], eax
        cmp byte[rbx + 536], 0
        sete cl
udis_LBB15_2:
        mov rdx, qword[rbx + 408]
        mov qword[rbx + 64], rdx
        and dword[rbx + 396], 0
        movzx eax, byte[rbx + 24]
        add rdx, rax
        mov qword[rbx + 408], rdx
        test cl, cl
        je udis_LBB15_6
        xor ecx, ecx
        lea rdx, [digits]
udis_LBB15_4:
        movzx eax, al
        cmp ecx, eax
        jae udis_LBB15_6
        movzx eax, byte[rbx + rcx + 811]
        mov esi, eax
        shr esi, 4
        mov sil, byte[rsi + rdx]
        mov byte[rbx + 2*rcx + 72], sil
        and eax, 15
        mov al, byte[rax + rdx]
        mov byte[rbx + 2*rcx + 73], al
        mov byte[rbx + 2*rcx + 74], 0
        mov al, byte[rbx + 24]
        inc rcx
        jmp udis_LBB15_4
udis_LBB15_6:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
udis_LBB15_7:
        push 1
        pop r14
        push 15
        pop r15
        mov ecx, r14d
udis_LBB15_8:
        mov rdi, rbx
        test ecx, ecx
        je udis_LBB15_40
        call inp_next
        cmp byte[rbx + 536], 0
        jne udis_LBB15_1
        movzx eax, byte[rbx + 8]
        mov al, byte[rbx + rax + 555]
        cmp byte[rbx + 400], 64
        jne udis_LBB15_12
        mov ecx, eax
        and cl, -16
        cmp cl, 64
        je udis_LBB15_37
udis_LBB15_12:
        movzx eax, al
        cmp eax, 38
        je udis_LBB15_31
        cmp eax, 243
        je udis_LBB15_24
        cmp eax, 54
        je udis_LBB15_35
        cmp eax, 62
        je udis_LBB15_30
        cmp eax, 100
        je udis_LBB15_29
        cmp eax, 101
        je udis_LBB15_34
        cmp eax, 102
        je udis_LBB15_25
        cmp eax, 103
        je udis_LBB15_28
        cmp eax, 240
        je udis_LBB15_32
        cmp eax, 242
        je udis_LBB15_33
        xor ecx, ecx
        cmp eax, 46
        jne udis_LBB15_38
        mov byte[rbx + 538], 70
        jmp udis_LBB15_36
udis_LBB15_24:
        mov byte[rbx + 545], -13
        mov word[rbx + 542], -3085
        jmp udis_LBB15_36
udis_LBB15_25:
        cmp byte[rbx + 545], 0
        jne udis_LBB15_27
        mov byte[rbx + 545], 102
udis_LBB15_27:
        mov byte[rbx + 539], 102
        jmp udis_LBB15_36
udis_LBB15_28:
        mov byte[rbx + 540], 103
        jmp udis_LBB15_36
udis_LBB15_29:
        mov byte[rbx + 538], 73
        jmp udis_LBB15_36
udis_LBB15_30:
        mov byte[rbx + 538], 72
        jmp udis_LBB15_36
udis_LBB15_31:
        mov byte[rbx + 538], 69
        jmp udis_LBB15_36
udis_LBB15_32:
        mov byte[rbx + 541], -16
        jmp udis_LBB15_36
udis_LBB15_33:
        mov word[rbx + 544], -3342
        jmp udis_LBB15_36
udis_LBB15_34:
        mov byte[rbx + 538], 74
        jmp udis_LBB15_36
udis_LBB15_35:
        mov byte[rbx + 538], 71
udis_LBB15_36:
        xor eax, eax
udis_LBB15_37:
        mov byte[rbx + 537], al
        mov ecx, r14d
udis_LBB15_38:
        dec r15d
        jne udis_LBB15_8
udis_LBB15_39:
        mov byte[rbx + 536], 1
        jmp udis_LBB15_1
udis_LBB15_40:
        call inp_back
        movzx eax, byte[rbx + 400]
        cmp eax, 16
        je udis_LBB15_47
        cmp eax, 32
        je udis_LBB15_46
        cmp eax, 64
        jne udis_LBB15_50
        mov al, 64
        test byte[rbx + 537], 8
        jne udis_LBB15_45
        cmp byte[rbx + 539], 0
        sete al
        shl al, 4
        add al, 16
udis_LBB15_45:
        mov byte[rbx + 547], al
        cmp byte[rbx + 540], 0
        sete al
        shl al, 5
        add al, 32
        jmp udis_LBB15_49
udis_LBB15_46:
        cmp byte[rbx + 539], 0
        sete al
        shl al, 4
        add al, 16
        mov byte[rbx + 547], al
        cmp byte[rbx + 540], 0
        sete al
        jmp udis_LBB15_48
udis_LBB15_47:
        cmp byte[rbx + 539], 0
        setne al
        shl al, 4
        add al, 16
        mov byte[rbx + 547], al
        cmp byte[rbx + 540], 0
        setne al
udis_LBB15_48:
        shl al, 4
        add al, 16
udis_LBB15_49:
        mov byte[rbx + 548], al
udis_LBB15_50:
        cmp byte[rbx + 536], 0
        jne udis_LBB15_1
        mov rdi, rbx
        call inp_next
        cmp byte[rbx + 536], 0
        jne udis_LBB15_1
        movzx eax, byte[rbx + 8]
        movzx eax, byte[rbx + rax + 555]
        cmp eax, 15
        je udis_LBB15_58
        push 44
        pop r14
        cmp eax, 144
        jne udis_LBB15_70
        cmp byte[rbx + 400], 64
        jne udis_LBB15_56
        mov al, -112
        test byte[rbx + 537], 1
        jne udis_LBB15_70
udis_LBB15_56:
        cmp byte[rbx + 542], 0
        je udis_LBB15_64
        mov byte[rbx + 542], 0
        lea r12, [ie_pause]
        jmp udis_LBB15_96
udis_LBB15_58:
        mov rdi, rbx
        call inp_next
        cmp byte[rbx + 536], 0
        jne udis_LBB15_1
        movzx edx, byte[rbx + 545]
        xor r14d, r14d
        movzx ecx, al
        cmp edx, 243
        je udis_LBB15_67
        cmp edx, 242
        je udis_LBB15_65
        cmp edx, 102
        jne udis_LBB15_70
        mov rdx, qword[ud_itab_list+872]
        shl ecx, 5
        cmp dword[rdx + rcx], 548
        je udis_LBB15_70
        mov byte[rbx + 539], 0
        push 109
        jmp udis_LBB15_69
udis_LBB15_64:
        lea r12, [ie_nop]
        jmp udis_LBB15_96
udis_LBB15_65:
        mov rdx, qword[ud_itab_list+920]
        shl ecx, 5
        cmp dword[rdx + rcx], 548
        je udis_LBB15_70
        mov byte[rbx + 544], 0
        push 115
        jmp udis_LBB15_69
udis_LBB15_67:
        mov rdx, qword[ud_itab_list+928]
        shl ecx, 5
        cmp dword[rdx + rcx], 548
        je udis_LBB15_70
        and word[rbx + 542], 0
        push 116
udis_LBB15_69:
        pop r14
udis_LBB15_70:
        xor ecx, ecx
        lea r15, [ud_itab_list]
udis_LBB15_71:
        mov edx, r14d
        mov rdx, qword[r15 + 8*rdx]
        movzx esi, al
        mov edi, esi
        shl edi, 5
        lea r12, [rdx + rdi]
        mov edx, dword[rdx + rdi]
        cmp edx, 548
        jbe udis_LBB15_94
        mov r14d, dword[r12 + 28]
        cmp edx, 558
        je udis_LBB15_93
        cmp edx, 552
        je udis_LBB15_88
        cmp edx, 553
        je udis_LBB15_92
        cmp edx, 554
        je udis_LBB15_90
        cmp edx, 555
        je udis_LBB15_81
        cmp edx, 556
        je udis_LBB15_83
        cmp edx, 557
        je udis_LBB15_82
        cmp edx, 551
        jne udis_LBB15_71
        mov rdi, rbx
        call inp_peek
        shr al, 3
        and al, 7
        mov cl, 1
        jmp udis_LBB15_71
udis_LBB15_81:
        movzx edx, byte[rbx + 400]
        jmp udis_LBB15_84
udis_LBB15_82:
        movzx edx, byte[rbx + 548]
        jmp udis_LBB15_84
udis_LBB15_83:
        movzx edx, byte[rbx + 547]
udis_LBB15_84:
        mov al, 2
        cmp edx, 64
        je udis_LBB15_71
        cmp edx, 32
        jne udis_LBB15_87
        mov al, 1
        jmp udis_LBB15_71
udis_LBB15_87:
        xor eax, eax
        jmp udis_LBB15_71
udis_LBB15_88:
        mov rdi, rbx
        call inp_next
        cmp byte[rbx + 536], 0
        jne udis_LBB15_1
        and al, 7
        xor ecx, ecx
        jmp udis_LBB15_71
udis_LBB15_90:
        mov rdi, rbx
        call inp_next
        cmp byte[rbx + 536], 0
        jne udis_LBB15_1
        add al, 64
        xor ecx, ecx
        jmp udis_LBB15_71
udis_LBB15_92:
        mov eax, dword[rbx + 416]
        cmp al, 2
        cmovb esi, eax
        mov eax, esi
        jmp udis_LBB15_71
udis_LBB15_93:
        mov rdi, rbx
        call inp_peek
        cmp al, -64
        setae al
        mov cl, 1
        jmp udis_LBB15_71
udis_LBB15_94:
        setne al
        test cl, cl
        sete cl
        or cl, al
        jne udis_LBB15_97
        mov rdi, rbx
        call inp_next
        cmp byte[rbx + 536], 0
        jne udis_LBB15_1
udis_LBB15_96:
        mov qword[rbx + 880], r12
        mov eax, dword[r12]
        mov dword[rbx + 432], eax
        jmp udis_LBB15_98
udis_LBB15_97:
        cmp byte[rbx + 536], 0
        mov qword[rbx + 880], r12
        mov eax, dword[r12]
        mov dword[rbx + 432], eax
        jne udis_LBB15_215
udis_LBB15_98:
        movzx eax, byte[rbx + 400]
        cmp eax, 16
        je udis_LBB15_107
        cmp eax, 32
        je udis_LBB15_106
        cmp eax, 64
        jne udis_LBB15_110
        mov ecx, dword[r12 + 28]
        test cl, 16
        jne udis_LBB15_39
        mov edx, ecx
        shr edx, 2
        and edx, 8
        mov esi, ecx
        shr esi, 6
        and esi, 4
        or esi, edx
        mov edx, ecx
        shr edx, 10
        and edx, 2
        or edx, esi
        shr ecx, 1
        and ecx, 1
        or ecx, edx
        or cl, 64
        and cl, byte[rbx + 537]
        mov byte[rbx + 537], cl
        mov dl, byte[r12 + 28]
        mov esi, edx
        shr sil, 7
        mov byte[rbx + 546], sil
        mov sil, 64
        test cl, 8
        jne udis_LBB15_105
        mov sil, 16
        cmp byte[rbx + 539], 0
        jne udis_LBB15_105
        shr dl, 2
        and dl, 32
        add dl, 32
        mov esi, edx
udis_LBB15_105:
        mov byte[rbx + 547], sil
        cmp byte[rbx + 540], 0
        sete cl
        shl cl, 5
        add cl, 32
        jmp udis_LBB15_109
udis_LBB15_106:
        cmp byte[rbx + 539], 0
        sete cl
        shl cl, 4
        add cl, 16
        mov byte[rbx + 547], cl
        cmp byte[rbx + 540], 0
        sete cl
        jmp udis_LBB15_108
udis_LBB15_107:
        cmp byte[rbx + 539], 0
        setne cl
        shl cl, 4
        add cl, 16
        mov byte[rbx + 547], cl
        cmp byte[rbx + 540], 0
        setne cl
udis_LBB15_108:
        shl cl, 4
        add cl, 16
udis_LBB15_109:
        mov byte[rbx + 548], cl
udis_LBB15_110:
        mov cl, byte[r12 + 28]
        and cl, 1
        mov byte[rbx + 552], cl
        mov cl, byte[r12 + 28]
        shr cl, 6
        and cl, 1
        mov byte[rbx + 553], cl
        mov cl, byte[r12 + 28]
        shr cl, 3
        and cl, 1
        mov byte[rbx + 554], cl
        mov ecx, dword[r12 + 28]
        shr ecx, 12
        and cl, 1
        mov byte[rbx + 551], cl
        mov esi, dword[r12 + 4]
        mov r13d, dword[r12 + 12]
        mov r14d, dword[r12 + 16]
        lea ecx, [rsi - 30]
        cmp ecx, 16
        jb udis_LBB15_138
        lea ecx, [rsi - 6]
        cmp ecx, 8
        jb udis_LBB15_147
        lea ecx, [rsi - 14]
        cmp ecx, 8
        jb udis_LBB15_144
        lea ecx, [rsi - 46]
        cmp ecx, 8
        jb udis_LBB15_145
        lea ecx, [rsi - 60]
        cmp ecx, 8
        jb udis_LBB15_142
        lea ecx, [rsi - 54]
        cmp ecx, 6
        jb udis_LBB15_151
        mov edx, dword[r12 + 8]
        lea rax, [rbx + 440]
        cmp esi, 81
        je udis_LBB15_195
        mov edi, dword[r12 + 20]
        mov ecx, dword[r12 + 24]
        cmp esi, 2
        je udis_LBB15_228
        cmp esi, 3
        je udis_LBB15_226
        cmp esi, 4
        je udis_LBB15_187
        cmp esi, 5
        je udis_LBB15_157
        cmp esi, 22
        je udis_LBB15_181
        cmp esi, 24
        je udis_LBB15_160
        cmp esi, 68
        je udis_LBB15_220
        cmp esi, 69
        je udis_LBB15_168
        cmp esi, 70
        je udis_LBB15_163
        cmp esi, 72
        je udis_LBB15_235
        cmp esi, 73
        je udis_LBB15_169
        cmp esi, 74
        je udis_LBB15_236
        cmp esi, 75
        je udis_LBB15_185
        cmp esi, 76
        je udis_LBB15_221
        cmp esi, 77
        je udis_LBB15_217
        cmp esi, 78
        je udis_LBB15_167
        cmp esi, 79
        je udis_LBB15_183
        cmp esi, 80
        je udis_LBB15_178
        cmp esi, 1
        jne udis_LBB15_186
        cmp byte[rbx + 547], 16
        mov dword[rbx + 440], 142
        jne udis_LBB15_239
        mov byte[rbx + 444], 32
        mov rdi, rbx
        call inp_uint16
        movzx eax, ax
        jmp udis_LBB15_240
udis_LBB15_138:
        mov dword[rbx + 440], 140
        mov rdi, rbx
        call resolve_gpr64
        mov dword[rbx + 456], eax
        cmp r13d, 5
        je udis_LBB15_201
        lea eax, [r13 - 30]
        cmp eax, 7
        ja udis_LBB15_154
        mov dword[rbx + 472], 140
        mov rdi, rbx
        mov esi, r13d
udis_LBB15_141:
        call resolve_gpr64
udis_LBB15_238:
        mov dword[rbx + 488], eax
        jmp udis_LBB15_203
udis_LBB15_142:
        mov dword[rbx + 440], 140
        add esi, 55
        mov dword[rbx + 456], esi
        mov byte[rbx + 444], 0
        lea eax, [r13 - 60]
        cmp eax, 7
        ja udis_LBB15_203
        mov dword[rbx + 472], 140
        add r13d, 55
        mov dword[rbx + 488], r13d
        mov byte[rbx + 476], 0
        jmp udis_LBB15_203
udis_LBB15_144:
        movzx eax, byte[rbx + 537]
        mov ecx, eax
        and ecx, 1
        lea edx, [rsi + 8*rcx]
        add edx, -13
        cmp edx, 5
        lea ecx, [rsi + 8*rcx - 9]
        cmovb ecx, edx
        test al, al
        cmove ecx, edx
        mov dword[rbx + 440], 140
        mov dword[rbx + 456], ecx
        jmp udis_LBB15_200
udis_LBB15_145:
        mov dword[rbx + 440], 140
        xor eax, eax
        cmp byte[rbx + 547], 16
        setne al
        shl eax, 4
        or eax, -25
        add eax, esi
        mov dword[rbx + 456], eax
        cmp r13d, 5
        je udis_LBB15_201
        cmp r13d, 24
        je udis_LBB15_149
        jmp udis_LBB15_203
udis_LBB15_147:
        mov dword[rbx + 440], 140
        add esi, -5
        mov dword[rbx + 456], esi
        mov byte[rbx + 444], 8
        cmp r13d, 70
        je udis_LBB15_156
        cmp r13d, 24
        jne udis_LBB15_200
udis_LBB15_149:
        mov dword[rbx + 472], 140
        mov dword[rbx + 488], 23
udis_LBB15_150:
        mov byte[rbx + 476], 16
        jmp udis_LBB15_203
udis_LBB15_151:
        cmp al, 64
        setne al
        cmp esi, 58
        setae cl
        or cl, al
        jne udis_LBB15_153
        mov byte[rbx + 536], 1
udis_LBB15_153:
        mov dword[rbx + 440], 140
        add esi, 15
        mov dword[rbx + 456], esi
udis_LBB15_182:
        mov byte[rbx + 444], 16
        jmp udis_LBB15_203
udis_LBB15_154:
        cmp r13d, 70
        jne udis_LBB15_203
        lea rdx, [rbx + 472]
        mov rdi, rbx
        mov esi, r14d
        call decode_o
        mov rdi, rbx
        mov esi, r14d
        call resolve_operand_size
        mov byte[rbx + 444], al
        jmp udis_LBB15_203
udis_LBB15_156:
        lea rdx, [rbx + 472]
        mov rdi, rbx
        mov esi, r14d
        call decode_o
        jmp udis_LBB15_203
udis_LBB15_157:
        mov rdi, rbx
        mov esi, edx
        mov rdx, rax
        call decode_imm
        cmp r13d, 46
        je udis_LBB15_162
        cmp r13d, 6
        jne udis_LBB15_200
        mov dword[rbx + 472], 140
        mov dword[rbx + 488], 1
        jmp udis_LBB15_150
udis_LBB15_160:
        mov dword[rbx + 440], 140
        mov dword[rbx + 456], 23
        mov byte[rbx + 444], 16
        cmp r13d, 6
        je udis_LBB15_249
        cmp r13d, 46
        jne udis_LBB15_203
udis_LBB15_162:
        mov dword[rbx + 472], 140
        jmp udis_LBB15_237
udis_LBB15_163:
        mov rdi, rbx
        mov esi, edx
        mov r14d, edx
        mov rdx, rax
        call decode_o
        mov dword[rbx + 472], 140
        mov rdi, rbx
        mov esi, r14d
        call resolve_operand_size
        mov byte[rbx + 476], al
        cmp r13d, 46
        je udis_LBB15_237
        cmp r13d, 30
        je udis_LBB15_256
        cmp r13d, 6
        jne udis_LBB15_203
        mov dword[rbx + 488], 1
        jmp udis_LBB15_203
udis_LBB15_167:
        lea rsi, [rbx + 472]
        mov dword[rsp], 3
        jmp udis_LBB15_184
udis_LBB15_168:
        lea rsi, [rbx + 472]
        mov dword[rsp], 5
        jmp udis_LBB15_184
udis_LBB15_169:
        mov dword[rbp - 44], ecx
        mov r12d, edx
        mov qword[rbp - 56], rax
        cmp r13d, 2
        je udis_LBB15_263
        cmp r13d, 3
        je udis_LBB15_261
        cmp r13d, 81
        je udis_LBB15_250
        cmp r13d, 75
        je udis_LBB15_250
        cmp r13d, 74
        jne udis_LBB15_203
        mov r15d, edi
        mov rdi, rbx
        call inp_peek
        cmp al, -64
        jb udis_LBB15_279
        mov eax, dword[rbx + 432]
        cmp eax, 292
        je udis_LBB15_277
        cmp eax, 289
        jne udis_LBB15_279
        mov eax, 290
        jmp udis_LBB15_278
udis_LBB15_178:
        mov r12d, edx
        mov r15, rax
        mov rdi, rbx
        call inp_peek
        cmp al, -65
        ja udis_LBB15_180
        mov byte[rbx + 536], 1
udis_LBB15_180:
        and dword[rsp], 0
        push 6
        jmp udis_LBB15_198
udis_LBB15_181:
        mov dword[rbx + 440], 140
        mov dword[rbx + 456], 21
        jmp udis_LBB15_182
udis_LBB15_183:
        lea rsi, [rbx + 472]
        mov dword[rsp], 4
udis_LBB15_184:
        movzx r9d, dl
        push 1
        pop rcx
        mov rdi, rbx
        mov edx, r14d
        mov r8, rax
        jmp udis_LBB15_255
udis_LBB15_185:
        lea r8, [rbx + 472]
        mov dword[rsp], 2
        movzx r9d, r14b
        push 2
        jmp udis_LBB15_253
udis_LBB15_186:
        and dword[rbx + 504], 0
        and dword[rbx + 472], 0
        and dword[rbx + 440], 0
        jmp udis_LBB15_203
udis_LBB15_187:
        mov r15d, edi
        mov dword[rbp - 44], ecx
        mov r12d, edx
        mov qword[rbp - 56], rax
        cmp r13d, 2
        je udis_LBB15_273
        cmp r13d, 81
        je udis_LBB15_265
        cmp r13d, 74
        je udis_LBB15_269
        cmp r13d, 80
        je udis_LBB15_267
        cmp r13d, 3
        jne udis_LBB15_203
        mov rdi, rbx
        call inp_peek
        cmp al, -64
        jb udis_LBB15_194
        mov byte[rbx + 536], 1
udis_LBB15_194:
        lea rsi, [rbx + 472]
        mov dword[rsp], 1
        jmp udis_LBB15_264
udis_LBB15_195:
        mov r12d, edx
        mov r15, rax
        mov rdi, rbx
        call inp_peek
        cmp al, -65
        ja udis_LBB15_197
        mov byte[rbx + 536], 1
udis_LBB15_197:
        and dword[rsp], 0
        push 2
udis_LBB15_198:
        pop rcx
        mov rdi, rbx
        mov rsi, r15
        mov edx, r12d
        xor r8d, r8d
        xor r9d, r9d
        call decode_modrm
udis_LBB15_200:
        cmp r13d, 5
        jne udis_LBB15_203
udis_LBB15_201:
        lea rdx, [rbx + 472]
        mov rdi, rbx
        mov esi, r14d
udis_LBB15_202:
        call decode_imm
        jmp udis_LBB15_203
udis_LBB15_217:
        cmp r13d, 79
        je udis_LBB15_251
        cmp r13d, 78
        jne udis_LBB15_203
        lea r8, [rbx + 472]
        mov dword[rsp], 3
        jmp udis_LBB15_252
udis_LBB15_220:
        mov rdi, rbx
        mov esi, edx
        mov rdx, rax
        call decode_imm
        mov dword[rbx + 440], 144
        jmp udis_LBB15_203
udis_LBB15_221:
        mov r15d, edi
        mov dword[rbp - 44], ecx
        mov r12d, edx
        mov qword[rbp - 56], rax
        cmp r13d, 2
        je udis_LBB15_260
        cmp r13d, 74
        je udis_LBB15_259
        cmp r13d, 80
        je udis_LBB15_257
        cmp r13d, 75
        jne udis_LBB15_203
        lea rsi, [rbx + 472]
        mov dword[rsp], 2
        jmp udis_LBB15_266
udis_LBB15_226:
        mov dword[rbp - 44], edi
        mov rdi, rbx
        mov qword[rbp - 56], rax
        mov r12d, edx
        mov r15d, ecx
        call inp_peek
        mov edi, dword[rbp - 44]
        mov ecx, r15d
        mov edx, r12d
        cmp al, -64
        mov rax, qword[rbp - 56]
        jb udis_LBB15_228
        mov byte[rbx + 536], 1
udis_LBB15_228:
        cmp r13d, 76
        je udis_LBB15_243
        cmp r13d, 69
        je udis_LBB15_241
        cmp r13d, 73
        je udis_LBB15_242
        cmp r13d, 4
        jne udis_LBB15_244
        mov r15d, edi
        mov r12d, ecx
        lea r8, [rbx + 472]
        mov dword[rsp], 1
        movzx r9d, r14b
        push 1
        pop rcx
        mov rdi, rbx
        mov rsi, rax
        call decode_modrm
        cmp r15d, 7
        je udis_LBB15_275
        cmp r15d, 5
        jne udis_LBB15_203
        lea rdx, [rbx + 504]
        mov rdi, rbx
        mov esi, r12d
        jmp udis_LBB15_202
udis_LBB15_235:
        mov dword[rbx + 440], 145
        mov byte[rbx + 448], 3
        jmp udis_LBB15_203
udis_LBB15_236:
        lea r8, [rbx + 472]
        mov dword[rsp], 6
        movzx r9d, r14b
        push 6
        jmp udis_LBB15_253
udis_LBB15_237:
        xor eax, eax
        cmp byte[rbx + 547], 16
        setne al
        shl eax, 4
        add eax, 21
        jmp udis_LBB15_238
udis_LBB15_239:
        mov byte[rbx + 444], 48
        mov rdi, rbx
        call inp_uint32
udis_LBB15_240:
        mov dword[rbx + 452], eax
        mov rdi, rbx
        call inp_uint16
        mov word[rbx + 448], ax
        jmp udis_LBB15_203
udis_LBB15_241:
        lea r8, [rbx + 472]
        mov dword[rsp], 5
        jmp udis_LBB15_252
udis_LBB15_242:
        lea r8, [rbx + 472]
        mov dword[rsp], 6
        jmp udis_LBB15_252
udis_LBB15_243:
        lea r8, [rbx + 472]
        mov dword[rsp], 2
        jmp udis_LBB15_252
udis_LBB15_244:
        and dword[rsp], 0
        push 1
        pop rcx
        mov rdi, rbx
        mov rsi, rax
        xor r8d, r8d
        xor r9d, r9d
        call decode_modrm
        cmp r13d, 5
        je udis_LBB15_201
        cmp r13d, 71
        je udis_LBB15_276
        cmp r13d, 7
        jne udis_LBB15_203
        mov dword[rbx + 472], 140
        mov dword[rbx + 488], 2
        jmp udis_LBB15_248
udis_LBB15_249:
        mov dword[rbx + 472], 140
        mov dword[rbx + 488], 1
udis_LBB15_248:
        mov byte[rbx + 476], 8
        jmp udis_LBB15_203
udis_LBB15_250:
        lea rsi, [rbx + 472]
        mov dword[rsp], 6
        movzx r9d, r12b
        push 2
        jmp udis_LBB15_271
udis_LBB15_251:
        lea r8, [rbx + 472]
        mov dword[rsp], 4
udis_LBB15_252:
        movzx r9d, r14b
        push 1
udis_LBB15_253:
        pop rcx
        mov rdi, rbx
        mov rsi, rax
        jmp udis_LBB15_255
udis_LBB15_256:
        push 30
        pop rsi
        mov rdi, rbx
        jmp udis_LBB15_141
udis_LBB15_257:
        mov rdi, rbx
        call inp_peek
        cmp al, -65
        ja udis_LBB15_259
        mov byte[rbx + 536], 1
udis_LBB15_259:
        lea rsi, [rbx + 472]
        mov dword[rsp], 2
        jmp udis_LBB15_270
udis_LBB15_260:
        lea rsi, [rbx + 472]
        mov dword[rsp], 2
        jmp udis_LBB15_274
udis_LBB15_261:
        mov rdi, rbx
        call inp_peek
        cmp al, -64
        jb udis_LBB15_263
        mov byte[rbx + 536], 1
udis_LBB15_263:
        lea rsi, [rbx + 472]
        mov dword[rsp], 6
udis_LBB15_264:
        movzx r9d, r12b
        push 1
        jmp udis_LBB15_271
udis_LBB15_265:
        lea rsi, [rbx + 472]
        mov dword[rsp], 1
udis_LBB15_266:
        movzx r9d, r12b
        push 2
        jmp udis_LBB15_280
udis_LBB15_267:
        mov rdi, rbx
        call inp_peek
        cmp al, -65
        ja udis_LBB15_269
        mov byte[rbx + 536], 1
udis_LBB15_269:
        lea rsi, [rbx + 472]
        mov dword[rsp], 1
udis_LBB15_270:
        movzx r9d, r12b
        push 6
udis_LBB15_271:
        pop rcx
        mov rdi, rbx
        mov edx, r14d
        mov r8, qword[rbp - 56]
udis_LBB15_255:
        call decode_modrm
udis_LBB15_203:
        and word[rbx + 549], 0
        mov eax, dword[rbx + 432]
        test eax, eax
        je udis_LBB15_209
        cmp eax, 242
        je udis_LBB15_206
        cmp eax, 28
        jne udis_LBB15_210
udis_LBB15_206:
        movzx ecx, byte[rbx + 444]
        cmp ecx, 4
        je udis_LBB15_212
        mov al, 1
        cmp ecx, 5
        jne udis_LBB15_214
        mov al, 32
        jmp udis_LBB15_213
udis_LBB15_209:
        mov rax, qword[ud_itab_list+864]
        movzx ecx, byte[rbx + 8]
        movzx ecx, byte[rbx + rcx + 555]
        shl ecx, 5
        mov eax, dword[rax + rcx]
        mov dword[rbx + 432], eax
udis_LBB15_210:
        cmp eax, 512
        jne udis_LBB15_215
        cmp byte[rbx + 400], 64
        jne udis_LBB15_39
        jmp udis_LBB15_215
udis_LBB15_212:
        mov al, 16
udis_LBB15_213:
        mov byte[rbx + 444], al
        mov byte[rbx + 549], 1
        xor eax, eax
udis_LBB15_214:
        mov byte[rbx + 550], al
udis_LBB15_215:
        cmp byte[rbx + 536], 0
        jne udis_LBB15_1
        mov cl, 1
        jmp udis_LBB15_2
udis_LBB15_273:
        lea rsi, [rbx + 472]
        mov dword[rsp], 1
udis_LBB15_274:
        movzx r9d, r12b
        push 1
        jmp udis_LBB15_280
udis_LBB15_275:
        mov dword[rbx + 504], 140
        mov dword[rbx + 520], 2
        mov byte[rbx + 508], 8
        jmp udis_LBB15_203
udis_LBB15_276:
        mov dword[rbx + 472], 145
        mov dword[rbx + 480], 1
        jmp udis_LBB15_203
udis_LBB15_277:
        mov eax, 293
udis_LBB15_278:
        mov dword[rbx + 432], eax
udis_LBB15_279:
        lea rsi, [rbx + 472]
        mov dword[rsp], 6
        movzx r9d, r12b
        push 6
udis_LBB15_280:
        pop rcx
        mov rdi, rbx
        mov edx, r14d
        mov r8, qword[rbp - 56]
        call decode_modrm
        cmp r15d, 5
        jne udis_LBB15_203
        lea rdx, [rbx + 504]
        mov rdi, rbx
        mov esi, dword[rbp - 44]
        jmp udis_LBB15_202
clear_insn:
        push rbp
        mov rbp, rsp
        and word[rdi + 544], 0
        and qword[rdi + 536], 0
        mov dword[rdi + 432], 559
        and qword[rdi + 880], 0
        xor eax, eax
udis_LBB16_1:
        cmp rax, 32
        je udis_LBB16_3
        mov byte[rdi + rax + 440], 0
        inc rax
        jmp udis_LBB16_1
udis_LBB16_3:
        xor eax, eax
udis_LBB16_4:
        cmp rax, 32
        je udis_LBB16_6
        mov byte[rdi + rax + 472], 0
        inc rax
        jmp udis_LBB16_4
udis_LBB16_6:
        xor eax, eax
udis_LBB16_7:
        cmp rax, 32
        je udis_LBB16_9
        mov byte[rdi + rax + 504], 0
        inc rax
        jmp udis_LBB16_7
udis_LBB16_9:
        pop rbp
        ret
ud_init:
        push rbp
        mov rbp, rsp
        mov rax, -888
udis_LBB17_1:
        test rax, rax
        je udis_LBB17_3
        mov byte[rdi + rax + 888], 0
        inc rax
        jmp udis_LBB17_1
udis_LBB17_3:
        mov byte[rdi + 400], 16
        mov dword[rdi + 432], 548
        and qword[rdi + 408], 0
        pop rbp
        ret
ud_set_mode:
        push rbp
        mov rbp, rsp
        lea eax, [rsi - 16]
        cmp eax, 48
        ja udis_LBB18_2
        mov rcx, 281474976776193
        bt rcx, rax
        jb udis_LBB18_3
udis_LBB18_2:
        mov sil, 16
udis_LBB18_3:
        mov byte[rdi + 400], sil
        pop rbp
        ret
ud_set_pc:
        push rbp
        mov rbp, rsp
        mov qword[rdi + 408], rsi
        pop rbp
        ret
ud_disassemble:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov al, byte[rdi + 8]
        cmp al, byte[rdi + 9]
        jne udis_LBB20_2
        xor r14d, r14d
        cmp byte[rbx + 48], 0
        jne udis_LBB20_6
udis_LBB20_2:
        xor r14d, r14d
        mov byte[rbx + 72], r14b
        mov byte[rbx + 201], r14b
        mov rdi, rbx
        call ud_decode
        test eax, eax
        je udis_LBB20_6
        mov rax, qword[rbx + 56]
        test rax, rax
        je udis_LBB20_5
        mov rdi, rbx
        call rax
udis_LBB20_5:
        movzx r14d, byte[rbx + 24]
udis_LBB20_6:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
ud_insn_len:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi + 24]
        pop rbp
        ret
ud_set_vendor:
        push rbp
        mov rbp, rsp
        cmp esi, 1
        sete byte[rdi + 416]
        pop rbp
        ret
ud_set_syntax:
        push rbp
        mov rbp, rsp
        mov qword[rdi + 56], rsi
        pop rbp
        ret
ud_insn_asm:
        push rbp
        mov rbp, rsp
        lea rax, [rdi + 201]
        pop rbp
        ret
ud_insn_off:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 64]
        pop rbp
        ret
ud_insn_hex:
        push rbp
        mov rbp, rsp
        lea rax, [rdi + 72]
        pop rbp
        ret
ud_insn_ptr:
        push rbp
        mov rbp, rsp
        lea rax, [rdi + 811]
        pop rbp
        ret
ud_translate_intel:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov rax, qword[rdi + 880]
        test byte[rax + 29], 2
        jne udis_LBB28_8
        cmp byte[rbx + 539], 0
        je udis_LBB28_8
        movzx eax, byte[rbx + 400]
        cmp eax, 16
        je udis_LBB28_3
        cmp eax, 64
        je udis_LBB28_6
        cmp eax, 32
        jne udis_LBB28_8
udis_LBB28_6:
        lea rsi, [udis_L_str_689]
        jmp udis_LBB28_7
udis_LBB28_3:
        lea rsi, [udis_L_str_688]
udis_LBB28_7:
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB28_8:
        mov rax, qword[rbx + 880]
        test byte[rax + 29], 4
        jne udis_LBB28_15
        cmp byte[rbx + 540], 0
        je udis_LBB28_15
        movzx eax, byte[rbx + 400]
        lea rsi, [udis_L_str_690]
        cmp eax, 16
        je udis_LBB28_14
        cmp eax, 64
        je udis_LBB28_14
        cmp eax, 32
        jne udis_LBB28_15
        lea rsi, [udis_L_str_691]
udis_LBB28_14:
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB28_15:
        cmp byte[rbx + 541], 0
        je udis_LBB28_17
        lea rsi, [udis_L_str_692]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB28_17:
        cmp byte[rbx + 542], 0
        je udis_LBB28_19
        lea rsi, [udis_L_str_693]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB28_19:
        cmp byte[rbx + 544], 0
        je udis_LBB28_21
        lea rsi, [udis_L_str_694]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB28_21:
        cmp byte[rbx + 551], 0
        je udis_LBB28_24
        movzx eax, byte[rbx + 538]
        test rax, rax
        je udis_LBB28_24
        dec eax
        lea rcx, [ud_reg_tab]
        mov rdx, qword[rcx + 8*rax]
        lea rsi, [udis_L_str_695]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB28_24:
        mov eax, dword[rbx + 432]
        cmp rax, 548
        ja udis_LBB28_25
        lea rcx, [ud_mnemonics_str]
        mov rdx, qword[rcx + 8*rax]
        jmp udis_LBB28_27
udis_LBB28_25:
        xor edx, edx
udis_LBB28_27:
        lea rsi, [udis_L_str_695]
        mov rdi, rbx
        xor eax, eax
        call mkasm
        cmp dword[rbx + 440], 0
        je udis_LBB28_29
        lea rsi, [rbx + 440]
        movzx edx, byte[rbx + 552]
        mov rdi, rbx
        call gen_operand
udis_LBB28_29:
        cmp dword[rbx + 472], 0
        je udis_LBB28_31
        lea r14, [rbx + 472]
        lea rsi, [udis_L_str_696]
        mov rdi, rbx
        xor eax, eax
        call mkasm
        movzx edx, byte[rbx + 553]
        mov rdi, rbx
        mov rsi, r14
        call gen_operand
udis_LBB28_31:
        cmp dword[rbx + 504], 0
        je udis_LBB28_32
        lea r14, [rbx + 504]
        lea rsi, [udis_L_str_696]
        mov rdi, rbx
        xor eax, eax
        call mkasm
        movzx edx, byte[rbx + 554]
        mov rdi, rbx
        mov rsi, r14
        pop rbx
        pop r14
        pop rbp
        jmp gen_operand
udis_LBB28_32:
        pop rbx
        pop r14
        pop rbp
        ret
mkasm:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        lea r10, [rbp - 272]
        mov qword[r10 + 16], rdx
        mov qword[r10 + 24], rcx
        mov qword[r10 + 32], r8
        mov qword[r10 + 40], r9
        test al, al
        je udis_LBB29_36
        movaps dqword[rbp - 224], xmm0
        movaps dqword[rbp - 208], xmm1
        movaps dqword[rbp - 192], xmm2
        movaps dqword[rbp - 176], xmm3
        movaps dqword[rbp - 160], xmm4
        movaps dqword[rbp - 144], xmm5
        movaps dqword[rbp - 128], xmm6
        movaps dqword[rbp - 112], xmm7
udis_LBB29_36:
        mov qword[rbp - 48], r10
        lea r13, [rbp + 16]
        mov qword[rbp - 56], r13
        mov rax, 206158430224
        mov qword[rbp - 64], rax
        mov eax, dword[rdi + 396]
        mov r8d, 192
        sub r8, rax
        lea r9, [rdi + rax]
        add r9, 201
        push 16
        pop r11
        xor r12d, r12d
        lea r15, [digits]
udis_LBB29_1:
        mov al, byte[rsi]
        mov ecx, r12d
        test al, al
        je udis_LBB29_32
        lea edx, [r12 + 1]
        cmp r8, rdx
        jbe udis_LBB29_32
        inc rsi
        cmp al, 37
        jne udis_LBB29_33
        mov r14b, 1
udis_LBB29_5:
        mov ebx, r14d
        movzx eax, byte[rsi]
        inc rsi
        xor r14d, r14d
        cmp eax, 108
        je udis_LBB29_5
        cmp eax, 37
        jne udis_LBB29_7
        mov byte[r9 + rcx], 37
        mov r12d, edx
        jmp udis_LBB29_1
udis_LBB29_33:
        mov byte[r9 + rcx], al
        mov r12d, edx
        jmp udis_LBB29_1
udis_LBB29_7:
        mov ecx, r11d
        cmp eax, 115
        jne udis_LBB29_16
        cmp r11d, 40
        ja udis_LBB29_10
        add rcx, r10
        add r11d, 8
        mov dword[rbp - 64], r11d
        mov rax, r13
        mov r13, rcx
        jmp udis_LBB29_11
udis_LBB29_16:
        test bl, 1
        je udis_LBB29_17
        cmp r11d, 40
        ja udis_LBB29_23
        add rcx, r10
        add r11d, 8
        mov dword[rbp - 64], r11d
        mov rdx, r13
        mov r13, rcx
        jmp udis_LBB29_24
udis_LBB29_10:
        lea rax, [r13 + 8]
        mov qword[rbp - 56], rax
udis_LBB29_11:
        mov rcx, qword[r13]
udis_LBB29_12:
        mov dl, byte[rcx]
        lea ebx, [r12 + 1]
        test dl, dl
        je udis_LBB29_13
        cmp r8, rbx
        jbe udis_LBB29_13
        inc rcx
        mov r14d, r12d
        mov byte[r9 + r14], dl
        mov r12d, ebx
        jmp udis_LBB29_12
udis_LBB29_13:
        mov r13, rax
        jmp udis_LBB29_1
udis_LBB29_17:
        cmp r11d, 40
        ja udis_LBB29_19
        add rcx, r10
        add r11d, 8
        mov dword[rbp - 64], r11d
        mov rdx, r13
        mov r13, rcx
        jmp udis_LBB29_20
udis_LBB29_23:
        lea rdx, [r13 + 8]
        mov qword[rbp - 56], rdx
udis_LBB29_24:
        mov ecx, dword[r13]
        jmp udis_LBB29_25
udis_LBB29_19:
        lea rdx, [r13 + 8]
        mov qword[rbp - 56], rdx
udis_LBB29_20:
        mov rcx, qword[r13]
udis_LBB29_25:
        mov r13, rdx
        cmp eax, 120
        push 10
        pop r14
        push 16
        pop rax
        cmove r14, rax
        xor ebx, ebx
udis_LBB29_26:
        mov rax, rcx
        xor edx, edx
        div r14
        mov dl, byte[rdx + r15]
        mov r10d, ebx
        inc ebx
        mov byte[rbp + r10 - 96], dl
        cmp r14, rcx
        mov rcx, rax
        jbe udis_LBB29_26
        mov ecx, ebx
        mov rax, rcx
udis_LBB29_28:
        add rax, -1
        jae udis_LBB29_31
        lea edx, [r12 + 1]
        cmp r8, rdx
        jbe udis_LBB29_31
        mov cl, byte[rbp + rcx - 97]
        mov r10d, r12d
        mov byte[r9 + r10], cl
        mov rcx, rax
        mov r12d, edx
        jmp udis_LBB29_28
udis_LBB29_31:
        lea r10, [rbp - 272]
        jmp udis_LBB29_1
udis_LBB29_32:
        mov byte[r9 + rcx], 0
        add dword[rdi + 396], r12d
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gen_operand:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        mov eax, dword[rsi]
        cmp eax, 145
        je udis_LBB30_62
        cmp eax, 141
        je udis_LBB30_7
        cmp eax, 142
        je udis_LBB30_57
        cmp eax, 143
        je udis_LBB30_35
        cmp eax, 144
        je udis_LBB30_48
        cmp eax, 140
        jne udis_LBB30_65
        mov eax, dword[r14 + 16]
        dec eax
        lea rcx, [ud_reg_tab]
        mov rsi, qword[rcx + 8*rax]
        jmp udis_LBB30_34
udis_LBB30_57:
        movzx eax, byte[r14 + 4]
        cmp eax, 48
        je udis_LBB30_61
        cmp eax, 32
        jne udis_LBB30_65
        movzx edx, word[r14 + 8]
        movzx ecx, word[r14 + 12]
        lea rsi, [udis_L_str_742]
        jmp udis_LBB30_60
udis_LBB30_48:
        test edx, edx
        je udis_LBB30_50
        mov rdi, rbx
        mov rsi, r14
        call opr_cast
udis_LBB30_50:
        movzx eax, byte[r14 + 4]
        cmp eax, 32
        je udis_LBB30_56
        cmp eax, 16
        je udis_LBB30_55
        cmp eax, 8
        jne udis_LBB30_65
        movsx rdx, byte[r14 + 8]
        jmp udis_LBB30_54
udis_LBB30_35:
        test edx, edx
        je udis_LBB30_37
        mov rdi, rbx
        mov rsi, r14
        call opr_cast
udis_LBB30_37:
        movzx eax, byte[r14 + 4]
        add eax, -8
        rol eax, 29
        cmp eax, 7
        je udis_LBB30_46
        cmp eax, 1
        je udis_LBB30_44
        cmp eax, 3
        je udis_LBB30_45
        test eax, eax
        jne udis_LBB30_65
        movzx edx, byte[r14 + 8]
        jmp udis_LBB30_42
udis_LBB30_65:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
udis_LBB30_7:
        test edx, edx
        je udis_LBB30_9
        mov rdi, rbx
        mov rsi, r14
        call opr_cast
udis_LBB30_9:
        lea rsi, [udis_L_str_729]
        mov rdi, rbx
        xor eax, eax
        call mkasm
        movzx eax, byte[rbx + 538]
        test rax, rax
        je udis_LBB30_11
        dec eax
        lea rcx, [ud_reg_tab]
        mov rdx, qword[rcx + 8*rax]
        lea rsi, [udis_L_str_730]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB30_11:
        mov eax, dword[r14 + 16]
        test eax, eax
        je udis_LBB30_12
        dec eax
        lea rcx, [ud_reg_tab]
        mov rdx, qword[rcx + 8*rax]
        lea rsi, [udis_L_str_700]
        mov rdi, rbx
        xor eax, eax
        call mkasm
        cmp dword[r14 + 20], 0
        je udis_LBB30_17
        lea rsi, [udis_L_str_731]
        mov rdi, rbx
        xor eax, eax
        call mkasm
        mov eax, dword[r14 + 20]
        jmp udis_LBB30_16
udis_LBB30_62:
        test edx, edx
        je udis_LBB30_64
        mov rdi, rbx
        mov rsi, r14
        call opr_cast
udis_LBB30_64:
        mov edx, dword[r14 + 8]
        lea rsi, [udis_L_str_744]
        jmp udis_LBB30_43
udis_LBB30_12:
        mov eax, dword[r14 + 20]
        test eax, eax
        je udis_LBB30_13
udis_LBB30_16:
        dec eax
        lea rcx, [ud_reg_tab]
        mov rdx, qword[rcx + 8*rax]
        lea rsi, [udis_L_str_700]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB30_17:
        lea r15, [udis_L_str_731]
udis_LBB30_18:
        movzx edx, byte[r14 + 25]
        test edx, edx
        je udis_LBB30_20
        lea rsi, [udis_L_str_732]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB30_20:
        mov al, byte[r14 + 24]
        add al, -8
        rol al, 5
        cmp al, 7
        je udis_LBB30_32
        movzx eax, al
        cmp eax, 1
        je udis_LBB30_27
        cmp eax, 3
        je udis_LBB30_30
        test eax, eax
        jne udis_LBB30_33
        movsx ecx, byte[r14 + 8]
        jmp udis_LBB30_25
udis_LBB30_61:
        movzx edx, word[r14 + 8]
        mov ecx, dword[r14 + 12]
        lea rsi, [udis_L_str_743]
udis_LBB30_60:
        mov rdi, rbx
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp mkasm
udis_LBB30_55:
        movsx rdx, word[r14 + 8]
        jmp udis_LBB30_54
udis_LBB30_56:
        movsxd rdx, dword[r14 + 8]
udis_LBB30_54:
        add rdx, qword[rbx + 408]
        jmp udis_LBB30_47
udis_LBB30_44:
        movzx edx, word[r14 + 8]
udis_LBB30_42:
        lea rsi, [udis_L_str_739]
        jmp udis_LBB30_43
udis_LBB30_45:
        mov edx, dword[r14 + 8]
        lea rsi, [udis_L_str_740]
udis_LBB30_43:
        mov rdi, rbx
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp mkasm
udis_LBB30_46:
        mov rdx, qword[r14 + 8]
udis_LBB30_47:
        lea rsi, [udis_L_str_741]
        mov rdi, rbx
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp mkasm
udis_LBB30_27:
        movzx ecx, word[r14 + 8]
        jmp udis_LBB30_28
udis_LBB30_30:
        cmp byte[rbx + 548], 64
        mov ecx, dword[r14 + 8]
        jne udis_LBB30_31
udis_LBB30_25:
        test ecx, ecx
        js udis_LBB30_26
udis_LBB30_28:
        lea rsi, [udis_L_str_734]
        jmp udis_LBB30_29
udis_LBB30_32:
        mov rcx, qword[r14 + 8]
        lea rsi, [udis_L_str_737]
        mov rdi, rbx
        mov rdx, r15
        xor eax, eax
        call mkasm
        jmp udis_LBB30_33
udis_LBB30_13:
        lea r15, [udis_L_str_735]
        jmp udis_LBB30_18
udis_LBB30_26:
        neg ecx
        lea rsi, [udis_L_str_733]
        mov rdi, rbx
        mov edx, ecx
        xor eax, eax
        call mkasm
        jmp udis_LBB30_33
udis_LBB30_31:
        lea rsi, [udis_L_str_736]
udis_LBB30_29:
        mov rdi, rbx
        mov rdx, r15
        xor eax, eax
        call mkasm
udis_LBB30_33:
        lea rsi, [udis_L_str_738]
udis_LBB30_34:
        mov rdi, rbx
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp mkasm
ud_translate_att:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov rax, qword[rdi + 880]
        test byte[rax + 29], 2
        jne udis_LBB31_8
        cmp byte[rbx + 539], 0
        je udis_LBB31_8
        movzx eax, byte[rbx + 400]
        cmp eax, 16
        je udis_LBB31_3
        cmp eax, 64
        je udis_LBB31_6
        cmp eax, 32
        jne udis_LBB31_8
udis_LBB31_6:
        lea rsi, [udis_L_str_689]
        jmp udis_LBB31_7
udis_LBB31_3:
        lea rsi, [udis_L_str_688]
udis_LBB31_7:
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB31_8:
        mov rax, qword[rbx + 880]
        test byte[rax + 29], 4
        jne udis_LBB31_15
        cmp byte[rbx + 540], 0
        je udis_LBB31_15
        movzx eax, byte[rbx + 400]
        lea rsi, [udis_L_str_690]
        cmp eax, 16
        je udis_LBB31_14
        cmp eax, 64
        je udis_LBB31_14
        cmp eax, 32
        jne udis_LBB31_15
        lea rsi, [udis_L_str_691]
udis_LBB31_14:
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB31_15:
        cmp byte[rbx + 541], 0
        je udis_LBB31_17
        lea rsi, [udis_L_str_692]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB31_17:
        cmp byte[rbx + 542], 0
        je udis_LBB31_19
        lea rsi, [udis_L_str_693]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB31_19:
        cmp byte[rbx + 544], 0
        je udis_LBB31_21
        lea rsi, [udis_L_str_694]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB31_21:
        mov eax, dword[rbx + 432]
        cmp rax, 20
        je udis_LBB31_33
        cmp eax, 28
        je udis_LBB31_29
        cmp eax, 102
        je udis_LBB31_33
        cmp eax, 242
        je udis_LBB31_29
        cmp eax, 547
        je udis_LBB31_28
        cmp eax, 452
        jne udis_LBB31_38
        lea rsi, [udis_L_str_697]
        mov rdi, rbx
        xor eax, eax
        call mkasm
        jmp udis_LBB31_43
udis_LBB31_33:
        cmp dword[rbx + 440], 0
        je udis_LBB31_35
        lea rsi, [rbx + 440]
        mov rdi, rbx
        call att_operand
udis_LBB31_35:
        cmp dword[rbx + 472], 0
        je udis_LBB31_58
        lea r14, [rbx + 472]
        lea rsi, [udis_L_str_701]
        mov rdi, rbx
        xor eax, eax
        call mkasm
        jmp udis_LBB31_37
udis_LBB31_29:
        cmp byte[rbx + 549], 0
        je udis_LBB31_31
        lea rsi, [udis_L_str_699]
        xor r14d, r14d
        mov rdi, rbx
        xor eax, eax
        call mkasm
        mov eax, dword[rbx + 432]
        cmp eax, 548
        ja udis_LBB31_32
udis_LBB31_31:
        mov eax, eax
        lea rcx, [ud_mnemonics_str]
        mov r14, qword[rcx + 8*rax]
udis_LBB31_32:
        lea rsi, [udis_L_str_700]
        mov rdi, rbx
        mov rdx, r14
        jmp udis_LBB31_42
udis_LBB31_28:
        movzx edx, byte[rbx + 448]
        lea rsi, [udis_L_str_698]
        mov rdi, rbx
        xor eax, eax
        pop rbx
        pop r14
        pop rbp
        jmp mkasm
udis_LBB31_38:
        cmp eax, 548
        ja udis_LBB31_39
        lea rcx, [ud_mnemonics_str]
        mov rdx, qword[rcx + 8*rax]
        jmp udis_LBB31_41
udis_LBB31_39:
        xor edx, edx
udis_LBB31_41:
        lea rsi, [udis_L_str_700]
        mov rdi, rbx
udis_LBB31_42:
        xor eax, eax
        call mkasm
udis_LBB31_43:
        mov eax, 444
        cmp byte[rbx + 552], 0
        jne udis_LBB31_46
        mov eax, 476
        cmp byte[rbx + 553], 0
        jne udis_LBB31_46
        mov eax, 508
        cmp byte[rbx + 554], 0
        je udis_LBB31_53
udis_LBB31_46:
        movzx eax, byte[rbx + rax]
        cmp eax, 8
        je udis_LBB31_47
        cmp eax, 64
        je udis_LBB31_51
        cmp eax, 16
        jne udis_LBB31_53
        lea rsi, [udis_L_str_703]
        jmp udis_LBB31_52
udis_LBB31_51:
        lea rsi, [udis_L_str_704]
        jmp udis_LBB31_52
udis_LBB31_47:
        lea rsi, [udis_L_str_702]
udis_LBB31_52:
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB31_53:
        lea rsi, [udis_L_str_705]
        mov rdi, rbx
        xor eax, eax
        call mkasm
        cmp dword[rbx + 504], 0
        je udis_LBB31_55
        lea rsi, [rbx + 504]
        mov rdi, rbx
        call att_operand
        lea rsi, [udis_L_str_696]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB31_55:
        lea r14, [rbx + 440]
        cmp dword[rbx + 472], 0
        je udis_LBB31_57
        lea rsi, [rbx + 472]
        mov rdi, rbx
        call att_operand
        lea rsi, [udis_L_str_696]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB31_57:
        cmp dword[r14], 0
        je udis_LBB31_58
udis_LBB31_37:
        mov rdi, rbx
        mov rsi, r14
        pop rbx
        pop r14
        pop rbp
        jmp att_operand
udis_LBB31_58:
        pop rbx
        pop r14
        pop rbp
        ret
att_operand:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        mov eax, dword[rsi]
        cmp eax, 144
        je udis_LBB32_43
        cmp eax, 141
        je udis_LBB32_6
        cmp eax, 142
        je udis_LBB32_50
        cmp eax, 143
        je udis_LBB32_32
        cmp eax, 140
        jne udis_LBB32_55
        mov eax, dword[r14 + 16]
        dec eax
        lea rcx, [ud_reg_tab]
        mov rdx, qword[rcx + 8*rax]
        lea rsi, [udis_L_str_752]
        jmp udis_LBB32_42
udis_LBB32_6:
        cmp byte[rbx + 549], 0
        je udis_LBB32_10
        movzx eax, byte[r14 + 4]
        cmp eax, 32
        je udis_LBB32_9
        cmp eax, 16
        jne udis_LBB32_10
udis_LBB32_9:
        lea rsi, [udis_L_str_763]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB32_10:
        movzx eax, byte[rbx + 538]
        test rax, rax
        je udis_LBB32_12
        dec eax
        lea rcx, [ud_reg_tab]
        mov rdx, qword[rcx + 8*rax]
        lea rsi, [udis_L_str_753]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB32_12:
        mov al, byte[r14 + 24]
        add al, -8
        rol al, 5
        cmp al, 7
        je udis_LBB32_22
        movzx eax, al
        cmp eax, 1
        je udis_LBB32_18
        cmp eax, 3
        je udis_LBB32_21
        test eax, eax
        jne udis_LBB32_23
        movsx edx, byte[r14 + 8]
        test edx, edx
        jns udis_LBB32_19
        neg edx
        lea rsi, [udis_L_str_733]
        jmp udis_LBB32_20
udis_LBB32_32:
        movzx eax, byte[r14 + 4]
        add eax, -8
        rol eax, 29
        cmp eax, 7
        je udis_LBB32_41
        cmp eax, 1
        je udis_LBB32_39
        cmp eax, 3
        je udis_LBB32_40
        test eax, eax
        jne udis_LBB32_55
        movzx edx, byte[r14 + 8]
        jmp udis_LBB32_37
udis_LBB32_50:
        movzx eax, byte[r14 + 4]
        cmp eax, 48
        je udis_LBB32_54
        cmp eax, 32
        jne udis_LBB32_55
        movzx edx, word[r14 + 8]
        movzx ecx, word[r14 + 12]
        lea rsi, [udis_L_str_761]
        jmp udis_LBB32_53
udis_LBB32_43:
        movzx eax, byte[r14 + 4]
        cmp eax, 32
        je udis_LBB32_49
        cmp eax, 16
        je udis_LBB32_48
        cmp eax, 8
        jne udis_LBB32_55
        movsx rdx, byte[r14 + 8]
        jmp udis_LBB32_47
udis_LBB32_54:
        movzx edx, word[r14 + 8]
        mov ecx, dword[r14 + 12]
        lea rsi, [udis_L_str_762]
udis_LBB32_53:
        mov rdi, rbx
        xor eax, eax
        pop rbx
        pop r14
        pop rbp
        jmp mkasm
udis_LBB32_48:
        movsx rdx, word[r14 + 8]
        jmp udis_LBB32_47
udis_LBB32_49:
        movsxd rdx, dword[r14 + 8]
udis_LBB32_47:
        add rdx, qword[rbx + 408]
        lea rsi, [udis_L_str_741]
        jmp udis_LBB32_42
udis_LBB32_18:
        movzx edx, word[r14 + 8]
udis_LBB32_19:
        lea rsi, [udis_L_str_739]
        jmp udis_LBB32_20
udis_LBB32_21:
        mov edx, dword[r14 + 8]
        lea rsi, [udis_L_str_740]
udis_LBB32_20:
        mov rdi, rbx
        xor eax, eax
        call mkasm
        jmp udis_LBB32_23
udis_LBB32_22:
        mov rdx, qword[r14 + 8]
        lea rsi, [udis_L_str_741]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB32_23:
        mov eax, dword[r14 + 16]
        test eax, eax
        je udis_LBB32_25
        dec eax
        lea rcx, [ud_reg_tab]
        mov rdx, qword[rcx + 8*rax]
        lea rsi, [udis_L_str_754]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB32_25:
        cmp dword[r14 + 20], 0
        je udis_LBB32_27
        cmp dword[r14 + 16], 0
        lea rax, [udis_L_str_755]
        lea rsi, [udis_L_str_701]
        cmove rsi, rax
        mov rdi, rbx
        xor eax, eax
        call mkasm
        mov eax, dword[r14 + 20]
        dec eax
        lea rcx, [ud_reg_tab]
        mov rdx, qword[rcx + 8*rax]
        lea rsi, [udis_L_str_752]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB32_27:
        movzx edx, byte[r14 + 25]
        test edx, edx
        je udis_LBB32_29
        lea rsi, [udis_L_str_756]
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB32_29:
        cmp dword[r14 + 16], 0
        jne udis_LBB32_31
        cmp dword[r14 + 20], 0
        je udis_LBB32_55
udis_LBB32_31:
        lea rsi, [udis_L_str_757]
        mov rdi, rbx
        xor eax, eax
        pop rbx
        pop r14
        pop rbp
        jmp mkasm
udis_LBB32_55:
        pop rbx
        pop r14
        pop rbp
        ret
udis_LBB32_39:
        movzx edx, word[r14 + 8]
udis_LBB32_37:
        lea rsi, [udis_L_str_758]
        jmp udis_LBB32_38
udis_LBB32_40:
        mov edx, dword[r14 + 8]
        lea rsi, [udis_L_str_759]
udis_LBB32_38:
        mov rdi, rbx
        xor eax, eax
        pop rbx
        pop r14
        pop rbp
        jmp mkasm
udis_LBB32_41:
        mov rdx, qword[r14 + 8]
        lea rsi, [udis_L_str_760]
udis_LBB32_42:
        mov rdi, rbx
        xor eax, eax
        pop rbx
        pop r14
        pop rbp
        jmp mkasm
udcli_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 952
        and qword[rbp - 96], 0
        and qword[rbp - 88], 0
        or qword[rbp - 80], -1
        lea rax, [args]
        mov qword[rbp - 56], rax
        test rdi, rdi
        je udis_LBB33_5
        xor ecx, ecx
udis_LBB33_2:
        mov dl, byte[rdi + rcx]
        test dl, dl
        je udis_LBB33_5
        cmp rcx, 4094
        ja udis_LBB33_5
        mov byte[rcx + rax], dl
        inc rcx
        jmp udis_LBB33_2
udis_LBB33_5:
        mov dil, 32
        push 1
        pop rsi
        mov qword[rbp - 72], 0
        xor ecx, ecx
        mov edx, esi
        xor r8d, r8d
        mov qword[rbp - 64], 0
udis_LBB33_6:
        mov byte[rbp - 41], dil
        mov ebx, r8d
        mov r12d, esi
        mov r15d, edx
        mov r14d, ecx
        lea rdi, [rbp - 56]
        call next_arg
        test rax, rax
        je udis_LBB33_31
        mov r13, rax
        mov rdi, rax
        lea rsi, [udis_L_str_706]
        call same
        mov dil, 16
        mov ecx, r14d
        mov edx, r15d
        mov esi, r12d
        mov r8d, ebx
        test eax, eax
        jne udis_LBB33_6
        mov rdi, r13
        lea rsi, [udis_L_str_707]
        call same
        mov ecx, r14d
        mov edx, r15d
        mov esi, r12d
        mov r8d, ebx
        mov dil, 32
        test eax, eax
        jne udis_LBB33_6
        mov rdi, r13
        lea rsi, [udis_L_str_708]
        call same
        mov dil, 64
        mov ecx, r14d
        mov edx, r15d
        mov esi, r12d
        mov r8d, ebx
        test eax, eax
        jne udis_LBB33_6
        mov rdi, r13
        lea rsi, [udis_L_str_709]
        call same
        push 1
        pop rcx
        mov edx, r15d
        mov esi, r12d
        mov r8d, ebx
        mov dil, byte[rbp - 41]
        test eax, eax
        jne udis_LBB33_6
        mov rdi, r13
        lea rsi, [udis_L_str_710]
        call same
        mov ecx, 0
        mov edx, r15d
        mov esi, r12d
        mov r8d, ebx
        mov dil, byte[rbp - 41]
        test eax, eax
        jne udis_LBB33_6
        mov rdi, r13
        lea rsi, [udis_L_str_711]
        call same
        xor edx, edx
        mov ecx, r14d
        mov esi, r12d
        mov r8d, ebx
        mov dil, byte[rbp - 41]
        test eax, eax
        jne udis_LBB33_6
        mov rdi, r13
        lea rsi, [udis_L_str_712]
        call same
        xor esi, esi
        mov ecx, r14d
        mov edx, r15d
        mov r8d, ebx
        mov dil, byte[rbp - 41]
        test eax, eax
        jne udis_LBB33_6
        mov rdi, r13
        lea rsi, [udis_L_str_713]
        call same
        mov ecx, r14d
        mov edx, r15d
        mov esi, r12d
        push 1
        pop r8
        mov dil, byte[rbp - 41]
        test eax, eax
        jne udis_LBB33_6
        mov rdi, r13
        lea rsi, [udis_L_str_714]
        call same
        test eax, eax
        je udis_LBB33_17
        lea rdi, [rbp - 56]
        call next_arg
        mov rdi, rax
        push 16
        pop rsi
        lea rdx, [rbp - 96]
        jmp udis_LBB33_21
udis_LBB33_17:
        mov rdi, r13
        lea rsi, [udis_L_str_715]
        call same
        test eax, eax
        je udis_LBB33_19
        lea rdi, [rbp - 56]
        call next_arg
        mov rdi, rax
        push 10
        pop rsi
        lea rdx, [rbp - 88]
        jmp udis_LBB33_21
udis_LBB33_19:
        mov rdi, r13
        lea rsi, [udis_L_str_716]
        call same
        test eax, eax
        je udis_LBB33_23
        lea rdi, [rbp - 56]
        call next_arg
        mov rdi, rax
        push 10
        pop rsi
        lea rdx, [rbp - 80]
udis_LBB33_21:
        call number
udis_LBB33_22:
        mov ecx, r14d
        mov edx, r15d
        mov esi, r12d
        mov r8d, ebx
        mov dil, byte[rbp - 41]
        test eax, eax
        jne udis_LBB33_6
        jmp udis_LBB33_51
udis_LBB33_23:
        mov rdi, r13
        lea rsi, [udis_L_str_717]
        call same
        test eax, eax
        je udis_LBB33_27
        lea rdi, [rbp - 56]
        call next_arg
        test rax, rax
        je udis_LBB33_51
        mov r13, rax
        mov rdi, rax
        lea rsi, [udis_L_str_718]
        call same
        push 1
        pop rcx
        mov qword[rbp - 72], rcx
        mov ecx, r14d
        mov edx, r15d
        mov esi, r12d
        mov r8d, ebx
        mov dil, byte[rbp - 41]
        test eax, eax
        jne udis_LBB33_6
        mov rdi, r13
        lea rsi, [udis_L_str_719]
        call same
        mov qword[rbp - 72], 0
        jmp udis_LBB33_22
udis_LBB33_27:
        mov rdi, r13
        lea rsi, [udis_L_str_720]
        call same
        test eax, eax
        jne udis_LBB33_81
        mov rdi, r13
        lea rsi, [udis_L_str_722]
        call same
        test eax, eax
        jne udis_LBB33_82
        cmp byte[r13], 45
        je udis_LBB33_51
        mov ecx, r14d
        mov edx, r15d
        mov esi, r12d
        mov r8d, ebx
        mov dil, byte[rbp - 41]
        cmp qword[rbp - 64], 0
        mov qword[rbp - 64], r13
        je udis_LBB33_6
        jmp udis_LBB33_51
udis_LBB33_31:
        cmp qword[rbp - 64], 0
        je udis_LBB33_51
        lea rsi, [input_bytes]
        mov edx, 786431
        mov rdi, qword[rbp - 64]
        call load_bounded
        test rax, rax
        js udis_LBB33_42
        mov r13, rax
        test ebx, ebx
        je udis_LBB33_50
        xor eax, eax
        lea rdx, [input_bytes]
udis_LBB33_35:
        cmp r13, rax
        je udis_LBB33_45
        movzx ecx, byte[rax + rdx]
        cmp ecx, 10
        je udis_LBB33_40
        cmp ecx, 13
        je udis_LBB33_40
        test ecx, ecx
        je udis_LBB33_51
        cmp ecx, 34
        je udis_LBB33_51
        jmp udis_LBB33_41
udis_LBB33_40:
        mov byte[rax + rdx], 32
udis_LBB33_41:
        inc rax
        jmp udis_LBB33_35
udis_LBB33_42:
        lea rdi, [udis_L_str_723]
        push 35
udis_LBB33_43:
        pop rsi
        call print_output
        push 2
        jmp udis_LBB33_52
udis_LBB33_45:
        lea rbx, [rbp - 56]
        mov qword[rbx], rdx
        xor r13d, r13d
udis_LBB33_46:
        mov rdi, rbx
        call next_arg
        test rax, rax
        je udis_LBB33_50
        mov rdi, rax
        push 16
        pop rsi
        lea rdx, [rbp - 104]
        call number
        test eax, eax
        je udis_LBB33_51
        mov rax, qword[rbp - 104]
        cmp rax, 256
        jae udis_LBB33_51
        lea rcx, [input_bytes]
        mov byte[r13 + rcx], al
        inc r13
        jmp udis_LBB33_46
udis_LBB33_50:
        mov rbx, qword[rbp - 88]
        sub r13, rbx
        jae udis_LBB33_54
udis_LBB33_51:
        lea rdi, [udis_L_str_727]
        push 28
        pop rsi
        call print_output
        push 1
udis_LBB33_52:
        pop rbx
udis_LBB33_53:
        mov eax, ebx
        add rsp, 952
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
udis_LBB33_54:
        mov rax, qword[rbp - 80]
        cmp rax, r13
        cmovb r13, rax
        lea rdi, [rbp - 992]
        call ud_init
        movzx eax, byte[rbp - 41]
        add eax, -16
        cmp eax, 48
        ja udis_LBB33_56
        mov rcx, 281474976776193
        bt rcx, rax
        jb udis_LBB33_57
udis_LBB33_56:
        mov byte[rbp - 41], 16
udis_LBB33_57:
        lea rdx, [rbp - 920]
        mov al, byte[rbp - 41]
        mov byte[rdx + 328], al
        mov rax, qword[rbp - 72]
        mov byte[rdx + 344], al
        mov rax, qword[rbp - 96]
        mov qword[rdx + 336], rax
        test r14d, r14d
        lea rax, [ud_translate_intel]
        lea rcx, [ud_translate_att]
        cmove rcx, rax
        mov qword[rdx - 16], rcx
        lea rcx, [input_bytes]
        add rcx, rbx
        lea rax, [inp_buff_hook]
        mov qword[rdx - 72], rax
        mov qword[rdx - 40], rcx
        add rcx, r13
        mov qword[rdx - 32], rcx
        and word[rdx - 64], 0
        xor r13d, r13d
        mov byte[rdx - 48], r13b
        mov byte[rdx - 24], r13b
        lea r14, [listing]
        lea rbx, [digits]
udis_LBB33_58:
        lea rdi, [rbp - 992]
        call ud_disassemble
        test eax, eax
        je udis_LBB33_76
        lea eax, [r13 - 1048193]
        cmp eax, 383
        jbe udis_LBB33_79
        test r15d, r15d
        je udis_LBB33_65
        mov rax, qword[rbp - 928]
        push 60
        pop rcx
udis_LBB33_62:
        mov edx, r13d
        test ecx, ecx
        js udis_LBB33_64
        mov rsi, rax
        shr rsi, cl
        and esi, 15
        mov sil, byte[rsi + rbx]
        inc r13d
        mov byte[rdx + r14], sil
        add ecx, -4
        jmp udis_LBB33_62
udis_LBB33_64:
        inc r13d
        mov byte[rdx + r14], 32
udis_LBB33_65:
        test r12d, r12d
        je udis_LBB33_71
        xor eax, eax
        lea rcx, [rbp - 920]
        mov edx, r13d
udis_LBB33_67:
        mov sil, byte[rcx]
        test sil, sil
        je udis_LBB33_70
        mov edi, edx
        inc edx
        mov byte[rdi + r14], sil
        inc rcx
        inc eax
        jmp udis_LBB33_67
udis_LBB33_69:
        mov ecx, ecx
        mov byte[rcx + r14], 32
        inc eax
udis_LBB33_70:
        lea ecx, [rax + r13]
        cmp eax, 15
        ja udis_LBB33_72
        jmp udis_LBB33_69
udis_LBB33_71:
        mov ecx, r13d
udis_LBB33_72:
        mov eax, ecx
        mov byte[rax + r14], 32
        add ecx, 2
        mov r13d, ecx
        lea rax, [rbp - 791]
udis_LBB33_73:
        lea ecx, [r13 - 1]
        mov dl, byte[rax]
        test dl, dl
        je udis_LBB33_75
        mov ecx, ecx
        mov byte[rcx + r14], dl
        inc rax
        inc r13d
        jmp udis_LBB33_73
udis_LBB33_75:
        mov byte[rcx + r14], 10
        jmp udis_LBB33_58
udis_LBB33_76:
        mov r14d, r13d
        lea rdi, [udis_L_str_725]
        lea rsi, [listing]
        mov rdx, r14
        call save_output
        test rax, rax
        js udis_LBB33_80
        xor ebx, ebx
        test r13d, r13d
        je udis_LBB33_53
        lea rdi, [listing]
        mov rsi, r14
        call print_output
        jmp udis_LBB33_53
udis_LBB33_79:
        lea rdi, [udis_L_str_724]
        push 31
        pop rsi
        call print_output
        push 3
        jmp udis_LBB33_52
udis_LBB33_80:
        lea rdi, [udis_L_str_726]
        push 23
        jmp udis_LBB33_43
udis_LBB33_81:
        lea rdi, [udis_L_str_721]
        push 11
        jmp udis_LBB33_83
udis_LBB33_82:
        lea rdi, [udis_L_str_728]
        push 114
udis_LBB33_83:
        pop rsi
        call print_output
        xor ebx, ebx
        jmp udis_LBB33_53
next_arg:
        push rbp
        mov rbp, rsp
        mov rdx, qword[rdi]
udis_LBB34_1:
        movzx ecx, byte[rdx]
        cmp ecx, 9
        je udis_LBB34_16
        cmp ecx, 32
        jne udis_LBB34_3
udis_LBB34_16:
        inc rdx
        jmp udis_LBB34_1
udis_LBB34_3:
        test ecx, ecx
        jne udis_LBB34_4
        xor eax, eax
        jmp udis_LBB34_15
udis_LBB34_4:
        xor esi, esi
        cmp cl, 34
        sete sil
        lea rax, [rdx + rsi]
        add rdx, rsi
        inc rdx
        mov rsi, rax
udis_LBB34_5:
        movzx r8d, byte[rsi]
        test r8d, r8d
        je udis_LBB34_6
        cmp cl, 34
        jne udis_LBB34_11
        cmp r8d, 34
        je udis_LBB34_9
        jmp udis_LBB34_13
udis_LBB34_11:
        cmp r8d, 9
        je udis_LBB34_9
        cmp r8d, 32
        je udis_LBB34_9
udis_LBB34_13:
        inc rsi
        inc rdx
        jmp udis_LBB34_5
udis_LBB34_9:
        mov byte[rsi], 0
        jmp udis_LBB34_10
udis_LBB34_6:
        mov rdx, rsi
udis_LBB34_10:
        mov qword[rdi], rdx
udis_LBB34_15:
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
udis_LBB35_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je udis_LBB35_4
        cmp cl, dl
        jne udis_LBB35_4
        inc rax
        jmp udis_LBB35_1
udis_LBB35_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
number:
        xor r8d, r8d
        test rdi, rdi
        je udis_LBB36_14
        mov rcx, rdx
        mov al, byte[rdi]
        push 16
        pop r9
        cmp al, 48
        jne udis_LBB36_4
        movzx eax, byte[rdi + 1]
        or eax, 32
        cmp eax, 120
        jne udis_LBB36_5
        mov al, byte[rdi + 2]
        add rdi, 2
        mov esi, r9d
udis_LBB36_4:
        test al, al
        je udis_LBB36_14
udis_LBB36_5:
        push rbp
        mov rbp, rsp
        push rbx
        mov esi, esi
        xor r10d, r10d
        push 1
        pop r11
udis_LBB36_6:
        mov qword[rcx], r10
        movsx eax, byte[rdi]
        test eax, eax
        je udis_LBB36_7
        lea edx, [rax - 48]
        cmp dl, 9
        ja udis_LBB36_10
        add eax, -48
        jmp udis_LBB36_11
udis_LBB36_10:
        or eax, 32
        lea edx, [rax - 97]
        add eax, -87
        cmp edx, 6
        cmovae eax, r9d
udis_LBB36_11:
        cmp eax, esi
        jae udis_LBB36_12
        mov ebx, eax
        mov rax, rbx
        not rax
        xor r8d, r8d
        xor edx, edx
        div rsi
        cmp r10, rax
        ja udis_LBB36_13
        inc rdi
        imul r10, rsi
        add r10, rbx
        jmp udis_LBB36_6
udis_LBB36_7:
        mov r8d, r11d
        jmp udis_LBB36_13
udis_LBB36_12:
        xor r8d, r8d
udis_LBB36_13:
        pop rbx
        pop rbp
udis_LBB36_14:
        mov eax, r8d
        ret
decode_modrm:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 64], r9d
        mov qword[rbp - 56], r8
        mov dword[rbp - 60], ecx
        mov dword[rbp - 68], edx
        mov r14, rsi
        mov r13, rdi
        call inp_next
        movzx eax, byte[r13 + 8]
        movzx eax, byte[r13 + rax + 555]
        mov r15d, eax
        shr r15d, 6
        mov cl, byte[r13 + 537]
        mov qword[rbp - 80], rcx
        lea ebx, [8*rcx]
        and bl, 8
        mov dword[rbp - 44], eax
        mov r12d, eax
        and r12b, 7
        or bl, r12b
        mov rdi, r13
        mov esi, dword[rbp - 68]
        call resolve_operand_size
        mov byte[r14 + 4], al
        cmp r15d, 3
        jne udis_LBB37_5
        mov dword[r14], 140
        mov ecx, dword[rbp - 60]
        cmp cl, 1
        jne udis_LBB37_4
        movzx esi, al
        movzx edx, bl
        mov rdi, r13
        call decode_gpr
        jmp udis_LBB37_3
udis_LBB37_5:
        mov esi, r15d
        mov dword[r14], 141
        movzx eax, byte[r13 + 548]
        cmp eax, 32
        je udis_LBB37_20
        cmp eax, 64
        mov r15, qword[rbp - 56]
        jne udis_LBB37_30
        movzx eax, bl
        lea ecx, [rax + 53]
        mov dword[r14 + 16], ecx
        mov cl, 8
        cmp sil, 1
        mov r12d, dword[rbp - 44]
        je udis_LBB37_12
        mov cl, 32
        cmp sil, 2
        je udis_LBB37_12
        xor ecx, ecx
        cmp r12b, 63
        ja udis_LBB37_12
        mov edx, eax
        and edx, 7
        cmp edx, 5
        jne udis_LBB37_12
        mov dword[r14 + 16], 139
        mov cl, 32
udis_LBB37_12:
        mov byte[r14 + 24], cl
        and eax, 7
        cmp eax, 4
        jne udis_LBB37_51
        mov ebx, esi
        mov rdi, r13
        call inp_next
        movzx eax, byte[r13 + 8]
        mov cl, byte[r13 + rax + 555]
        shr cl, 6
        mov al, 1
        shl al, cl
        and al, 14
        mov byte[r14 + 25], al
        movzx eax, byte[r13 + 8]
        movzx eax, byte[r13 + rax + 555]
        shr eax, 3
        and eax, 7
        movzx ecx, byte[r13 + 537]
        and ecx, 2
        lea ecx, [rax + 4*rcx]
        add ecx, 53
        mov dword[r14 + 20], ecx
        movzx eax, byte[r13 + 8]
        movzx edx, byte[r13 + rax + 555]
        and edx, 7
        movzx esi, byte[r13 + 537]
        and esi, 1
        lea eax, [rdx + 8*rsi]
        lea edx, [rdx + 8*rsi]
        add edx, 53
        mov dword[r14 + 16], edx
        cmp ecx, 57
        jne udis_LBB37_15
        and dword[r14 + 20], 0
        mov byte[r14 + 25], 0
udis_LBB37_15:
        movzx eax, al
        or eax, 8
        cmp eax, 13
        jne udis_LBB37_51
        jmp udis_LBB37_16
udis_LBB37_4:
        movzx edi, cl
        mov al, byte[r13 + 537]
        shl al, 3
        and al, 8
        or al, r12b
        movzx esi, al
        call resolve_reg
udis_LBB37_3:
        mov dword[r14 + 16], eax
        mov r15, qword[rbp - 56]
        mov r12d, dword[rbp - 44]
udis_LBB37_51:
        movzx eax, byte[r14 + 24]
        add eax, -8
        rol eax, 29
        cmp eax, 7
        je udis_LBB37_58
        cmp eax, 1
        je udis_LBB37_56
        cmp eax, 3
        je udis_LBB37_57
        test eax, eax
        jne udis_LBB37_59
        mov rdi, r13
        call inp_next
        mov byte[r14 + 8], al
        jmp udis_LBB37_59
udis_LBB37_56:
        mov rdi, r13
        call inp_uint16
        mov word[r14 + 8], ax
        jmp udis_LBB37_59
udis_LBB37_57:
        mov rdi, r13
        call inp_uint32
        mov dword[r14 + 8], eax
        jmp udis_LBB37_59
udis_LBB37_58:
        mov rdi, r13
        call inp_uint64
        mov qword[r14 + 8], rax
udis_LBB37_59:
        test r15, r15
        je udis_LBB37_64
        mov rax, qword[rbp - 80]
        add al, al
        shr r12b, 3
        and al, 8
        and r12b, 7
        or r12b, al
        mov bl, byte[rbp + 16]
        mov dword[r15], 140
        movzx esi, byte[rbp - 64]
        mov rdi, r13
        call resolve_operand_size
        mov byte[r15 + 4], al
        cmp bl, 1
        jne udis_LBB37_62
        movzx esi, al
        movzx edx, r12b
        mov rdi, r13
        call decode_gpr
        jmp udis_LBB37_63
udis_LBB37_62:
        movzx edi, bl
        movzx esi, r12b
        call resolve_reg
udis_LBB37_63:
        mov dword[r15 + 16], eax
udis_LBB37_64:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
udis_LBB37_20:
        movzx eax, bl
        lea ecx, [rax + 37]
        mov dword[r14 + 16], ecx
        mov cl, 8
        cmp sil, 1
        mov r15, qword[rbp - 56]
        mov r12d, dword[rbp - 44]
        je udis_LBB37_26
        mov cl, 32
        cmp sil, 2
        jne udis_LBB37_22
udis_LBB37_26:
        mov byte[r14 + 24], cl
        and eax, 7
        cmp eax, 4
        jne udis_LBB37_51
        mov ebx, esi
        mov rdi, r13
        call inp_next
        movzx eax, byte[r13 + 8]
        mov cl, byte[r13 + rax + 555]
        shr cl, 6
        mov al, 1
        shl al, cl
        and al, 14
        mov byte[r14 + 25], al
        movzx eax, byte[r13 + 8]
        movzx eax, byte[r13 + rax + 555]
        shr eax, 3
        and eax, 7
        movzx ecx, byte[r13 + 537]
        and ecx, 2
        lea ecx, [rax + 4*rcx]
        add ecx, 37
        mov dword[r14 + 20], ecx
        movzx eax, byte[r13 + 8]
        movzx eax, byte[r13 + rax + 555]
        and eax, 7
        movzx edx, byte[r13 + 537]
        and edx, 1
        lea eax, [rax + 8*rdx]
        add eax, 37
        mov dword[r14 + 16], eax
        cmp ecx, 41
        jne udis_LBB37_29
        and dword[r14 + 20], 0
        mov byte[r14 + 25], 0
udis_LBB37_29:
        cmp al, 42
        jne udis_LBB37_51
udis_LBB37_16:
        cmp r12b, 63
        ja udis_LBB37_18
        and dword[r14 + 16], 0
udis_LBB37_18:
        cmp bl, 1
        jne udis_LBB37_25
        jmp udis_LBB37_19
udis_LBB37_30:
        cmp bl, 7
        mov r12d, dword[rbp - 44]
        je udis_LBB37_43
        movzx eax, bl
        cmp eax, 1
        je udis_LBB37_46
        cmp eax, 2
        je udis_LBB37_39
        cmp eax, 3
        je udis_LBB37_40
        cmp eax, 4
        je udis_LBB37_41
        cmp eax, 5
        je udis_LBB37_42
        cmp eax, 6
        je udis_LBB37_44
        test eax, eax
        jne udis_LBB37_48
        mov rax, 115964117016
        jmp udis_LBB37_47
udis_LBB37_22:
        xor ecx, ecx
        cmp r12b, 63
        ja udis_LBB37_26
        cmp bl, 5
        jne udis_LBB37_26
        and dword[r14 + 16], 0
udis_LBB37_25:
        mov byte[r14 + 24], 32
        jmp udis_LBB37_51
udis_LBB37_41:
        mov dword[r14 + 16], 27
        jmp udis_LBB37_48
udis_LBB37_44:
        mov dword[r14 + 16], 26
        cmp r12b, 63
        ja udis_LBB37_48
        mov byte[r14 + 24], 16
        and dword[r14 + 16], 0
        jmp udis_LBB37_51
udis_LBB37_42:
        mov dword[r14 + 16], 28
        jmp udis_LBB37_48
udis_LBB37_46:
        mov rax, 120259084312
        jmp udis_LBB37_47
udis_LBB37_40:
        mov rax, 120259084314
        jmp udis_LBB37_47
udis_LBB37_39:
        mov rax, 115964117018
udis_LBB37_47:
        mov qword[r14 + 16], rax
udis_LBB37_48:
        cmp esi, 2
        je udis_LBB37_50
        cmp esi, 1
        jne udis_LBB37_51
udis_LBB37_19:
        mov byte[r14 + 24], 8
        jmp udis_LBB37_51
udis_LBB37_50:
        mov byte[r14 + 24], 16
        jmp udis_LBB37_51
udis_LBB37_43:
        mov dword[r14 + 16], 24
        jmp udis_LBB37_48
decode_imm:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdx
        mov r14, rdi
        call resolve_operand_size
        mov byte[rbx + 4], al
        mov dword[rbx], 143
        movzx eax, al
        add eax, -8
        rol eax, 29
        cmp eax, 7
        je udis_LBB38_7
        cmp eax, 1
        je udis_LBB38_5
        cmp eax, 3
        je udis_LBB38_6
        test eax, eax
        jne udis_LBB38_8
        mov rdi, r14
        call inp_next
        mov byte[rbx + 8], al
        jmp udis_LBB38_8
udis_LBB38_5:
        mov rdi, r14
        call inp_uint16
        mov word[rbx + 8], ax
        jmp udis_LBB38_8
udis_LBB38_6:
        mov rdi, r14
        call inp_uint32
        mov dword[rbx + 8], eax
        jmp udis_LBB38_8
udis_LBB38_7:
        mov rdi, r14
        call inp_uint64
        mov qword[rbx + 8], rax
udis_LBB38_8:
        pop rbx
        pop r14
        pop rbp
        ret
decode_o:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14d, esi
        mov r15, rdi
        movzx eax, byte[rdi + 548]
        cmp eax, 16
        je udis_LBB39_5
        cmp eax, 32
        je udis_LBB39_4
        cmp eax, 64
        jne udis_LBB39_7
        mov byte[rbx + 24], 64
        mov rdi, r15
        call inp_uint64
        mov qword[rbx + 8], rax
        jmp udis_LBB39_6
udis_LBB39_4:
        mov byte[rbx + 24], 32
        mov rdi, r15
        call inp_uint32
        mov dword[rbx + 8], eax
        jmp udis_LBB39_6
udis_LBB39_5:
        mov byte[rbx + 24], 16
        mov rdi, r15
        call inp_uint16
        mov word[rbx + 8], ax
udis_LBB39_6:
        mov dword[rbx], 141
        mov rdi, r15
        mov esi, r14d
        call resolve_operand_size
        mov byte[rbx + 4], al
udis_LBB39_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
resolve_gpr64:
        push rbp
        mov rbp, rsp
        lea eax, [rsi - 38]
        cmp eax, 7
        ja udis_LBB40_2
        movzx ecx, byte[rdi + 537]
        shl ecx, 3
        and ecx, 8
        or eax, ecx
        jmp udis_LBB40_3
udis_LBB40_2:
        add esi, -30
        mov eax, esi
udis_LBB40_3:
        mov dl, byte[rdi + 547]
        cmp dl, 16
        jne udis_LBB40_5
        push 21
        jmp udis_LBB40_10
udis_LBB40_5:
        push 37
        pop rcx
        cmp byte[rdi + 400], 32
        je udis_LBB40_11
        cmp dl, 32
        jne udis_LBB40_9
        test byte[rdi + 537], 8
        jne udis_LBB40_9
        cmp byte[rdi + 546], 0
        je udis_LBB40_11
udis_LBB40_9:
        push 53
udis_LBB40_10:
        pop rcx
udis_LBB40_11:
        add eax, ecx
        pop rbp
        ret
resolve_operand_size:
        push rbp
        mov rbp, rsp
        cmp esi, 1
        je udis_LBB41_6
        mov eax, esi
        cmp esi, 7
        je udis_LBB41_9
        cmp eax, 3
        je udis_LBB41_7
        cmp eax, 6
        je udis_LBB41_8
        cmp eax, 2
        jne udis_LBB41_10
        movzx eax, byte[rdi + 547]
        jmp udis_LBB41_10
udis_LBB41_9:
        xor eax, eax
        cmp byte[rdi + 400], 64
        sete al
        shl eax, 5
        add eax, 32
        jmp udis_LBB41_10
udis_LBB41_8:
        movzx eax, byte[rdi + 547]
        cmp al, 16
        push 32
        pop rcx
        cmovne ecx, eax
        movzx eax, cl
        jmp udis_LBB41_10
udis_LBB41_7:
        xor eax, eax
        cmp byte[rdi + 547], 16
        sete al
        xor eax, 5
        jmp udis_LBB41_10
udis_LBB41_6:
        xor eax, eax
        cmp byte[rdi + 547], 16
        setne al
        shl eax, 4
        add eax, 16
udis_LBB41_10:
        pop rbp
        ret
decode_gpr:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edx
        mov r14, rdi
        call resolve_operand_size
        cmp eax, 4
        je udis_LBB42_8
        mov ecx, eax
        cmp eax, 5
        je udis_LBB42_7
        cmp ecx, 8
        je udis_LBB42_9
        cmp ecx, 16
        je udis_LBB42_8
        cmp ecx, 32
        je udis_LBB42_7
        xor eax, eax
        cmp ecx, 64
        jne udis_LBB42_16
        add bl, 53
        jmp udis_LBB42_15
udis_LBB42_7:
        add bl, 37
        jmp udis_LBB42_15
udis_LBB42_8:
        add bl, 21
        jmp udis_LBB42_15
udis_LBB42_9:
        cmp byte[r14 + 400], 64
        jne udis_LBB42_14
        cmp byte[r14 + 537], 0
        je udis_LBB42_14
        movzx eax, bl
        cmp al, 4
        jb udis_LBB42_13
        add eax, 5
        jmp udis_LBB42_16
udis_LBB42_14:
        inc bl
udis_LBB42_15:
        movzx eax, bl
udis_LBB42_16:
        pop rbx
        pop r14
        pop rbp
        ret
udis_LBB42_13:
        inc eax
        jmp udis_LBB42_16
resolve_reg:
        push rbp
        mov rbp, rsp
        cmp edi, 6
        je udis_LBB43_7
        cmp edi, 3
        je udis_LBB43_8
        cmp edi, 4
        je udis_LBB43_9
        cmp edi, 5
        je udis_LBB43_10
        cmp edi, 2
        jne udis_LBB43_5
        and sil, 7
        add sil, 107
        jmp udis_LBB43_11
udis_LBB43_8:
        add sil, 75
        jmp udis_LBB43_11
udis_LBB43_10:
        and sil, 7
        add sil, 69
        jmp udis_LBB43_11
udis_LBB43_9:
        add sil, 91
        jmp udis_LBB43_11
udis_LBB43_5:
        xor esi, esi
        jmp udis_LBB43_11
udis_LBB43_7:
        add sil, 123
udis_LBB43_11:
        movzx eax, sil
        pop rbp
        ret
opr_cast:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        movzx eax, byte[rsi + 4]
        add eax, -8
        je udis_LBB44_1
        rol eax, 29
        cmp eax, 9
        je udis_LBB44_9
        cmp eax, 3
        je udis_LBB44_7
        cmp eax, 7
        je udis_LBB44_8
        cmp eax, 1
        jne udis_LBB44_11
        lea rsi, [udis_L_str_746]
        jmp udis_LBB44_10
udis_LBB44_9:
        lea rsi, [udis_L_str_749]
        jmp udis_LBB44_10
udis_LBB44_8:
        lea rsi, [udis_L_str_748]
        jmp udis_LBB44_10
udis_LBB44_7:
        lea rsi, [udis_L_str_747]
        jmp udis_LBB44_10
udis_LBB44_1:
        lea rsi, [udis_L_str_745]
udis_LBB44_10:
        mov rdi, rbx
        xor eax, eax
        call mkasm
udis_LBB44_11:
        cmp byte[rbx + 549], 0
        je udis_LBB44_13
        lea rsi, [udis_L_str_750]
        jmp udis_LBB44_15
udis_LBB44_13:
        cmp byte[rbx + 550], 0
        je udis_LBB44_16
        lea rsi, [udis_L_str_751]
udis_LBB44_15:
        mov rdi, rbx
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp mkasm
udis_LBB44_16:
        add rsp, 8
        pop rbx
        pop rbp
        ret
udis_L_str:
        db 51,100,110,111,119,0
udis_L_str_1:
        db 97,97,97,0
udis_L_str_2:
        db 97,97,100,0
udis_L_str_3:
        db 97,97,109,0
udis_L_str_4:
        db 97,97,115,0
udis_L_str_5:
        db 97,100,99,0
udis_L_str_6:
        db 97,100,100,0
udis_L_str_7:
        db 97,100,100,112,100,0
udis_L_str_8:
        db 97,100,100,112,115,0
udis_L_str_9:
        db 97,100,100,115,100,0
udis_L_str_10:
        db 97,100,100,115,115,0
udis_L_str_11:
        db 97,100,100,115,117,98,112,100,0
udis_L_str_12:
        db 97,100,100,115,117,98,112,115,0
udis_L_str_13:
        db 97,110,100,0
udis_L_str_14:
        db 97,110,100,112,100,0
udis_L_str_15:
        db 97,110,100,112,115,0
udis_L_str_16:
        db 97,110,100,110,112,100,0
udis_L_str_17:
        db 97,110,100,110,112,115,0
udis_L_str_18:
        db 97,114,112,108,0
udis_L_str_19:
        db 109,111,118,115,120,100,0
udis_L_str_20:
        db 98,111,117,110,100,0
udis_L_str_21:
        db 98,115,102,0
udis_L_str_22:
        db 98,115,114,0
udis_L_str_23:
        db 98,115,119,97,112,0
udis_L_str_24:
        db 98,116,0
udis_L_str_25:
        db 98,116,99,0
udis_L_str_26:
        db 98,116,114,0
udis_L_str_27:
        db 98,116,115,0
udis_L_str_28:
        db 99,97,108,108,0
udis_L_str_29:
        db 99,98,119,0
udis_L_str_30:
        db 99,119,100,101,0
udis_L_str_31:
        db 99,100,113,101,0
udis_L_str_32:
        db 99,108,99,0
udis_L_str_33:
        db 99,108,100,0
udis_L_str_34:
        db 99,108,102,108,117,115,104,0
udis_L_str_35:
        db 99,108,103,105,0
udis_L_str_36:
        db 99,108,105,0
udis_L_str_37:
        db 99,108,116,115,0
udis_L_str_38:
        db 99,109,99,0
udis_L_str_39:
        db 99,109,111,118,111,0
udis_L_str_40:
        db 99,109,111,118,110,111,0
udis_L_str_41:
        db 99,109,111,118,98,0
udis_L_str_42:
        db 99,109,111,118,97,101,0
udis_L_str_43:
        db 99,109,111,118,122,0
udis_L_str_44:
        db 99,109,111,118,110,122,0
udis_L_str_45:
        db 99,109,111,118,98,101,0
udis_L_str_46:
        db 99,109,111,118,97,0
udis_L_str_47:
        db 99,109,111,118,115,0
udis_L_str_48:
        db 99,109,111,118,110,115,0
udis_L_str_49:
        db 99,109,111,118,112,0
udis_L_str_50:
        db 99,109,111,118,110,112,0
udis_L_str_51:
        db 99,109,111,118,108,0
udis_L_str_52:
        db 99,109,111,118,103,101,0
udis_L_str_53:
        db 99,109,111,118,108,101,0
udis_L_str_54:
        db 99,109,111,118,103,0
udis_L_str_55:
        db 99,109,112,0
udis_L_str_56:
        db 99,109,112,112,100,0
udis_L_str_57:
        db 99,109,112,112,115,0
udis_L_str_58:
        db 99,109,112,115,98,0
udis_L_str_59:
        db 99,109,112,115,119,0
udis_L_str_60:
        db 99,109,112,115,100,0
udis_L_str_61:
        db 99,109,112,115,113,0
udis_L_str_62:
        db 99,109,112,115,115,0
udis_L_str_63:
        db 99,109,112,120,99,104,103,0
udis_L_str_64:
        db 99,109,112,120,99,104,103,56,98,0
udis_L_str_65:
        db 99,111,109,105,115,100,0
udis_L_str_66:
        db 99,111,109,105,115,115,0
udis_L_str_67:
        db 99,112,117,105,100,0
udis_L_str_68:
        db 99,118,116,100,113,50,112,100,0
udis_L_str_69:
        db 99,118,116,100,113,50,112,115,0
udis_L_str_70:
        db 99,118,116,112,100,50,100,113,0
udis_L_str_71:
        db 99,118,116,112,100,50,112,105,0
udis_L_str_72:
        db 99,118,116,112,100,50,112,115,0
udis_L_str_73:
        db 99,118,116,112,105,50,112,115,0
udis_L_str_74:
        db 99,118,116,112,105,50,112,100,0
udis_L_str_75:
        db 99,118,116,112,115,50,100,113,0
udis_L_str_76:
        db 99,118,116,112,115,50,112,105,0
udis_L_str_77:
        db 99,118,116,112,115,50,112,100,0
udis_L_str_78:
        db 99,118,116,115,100,50,115,105,0
udis_L_str_79:
        db 99,118,116,115,100,50,115,115,0
udis_L_str_80:
        db 99,118,116,115,105,50,115,115,0
udis_L_str_81:
        db 99,118,116,115,115,50,115,105,0
udis_L_str_82:
        db 99,118,116,115,115,50,115,100,0
udis_L_str_83:
        db 99,118,116,116,112,100,50,112,105,0
udis_L_str_84:
        db 99,118,116,116,112,100,50,100,113,0
udis_L_str_85:
        db 99,118,116,116,112,115,50,100,113,0
udis_L_str_86:
        db 99,118,116,116,112,115,50,112,105,0
udis_L_str_87:
        db 99,118,116,116,115,100,50,115,105,0
udis_L_str_88:
        db 99,118,116,115,105,50,115,100,0
udis_L_str_89:
        db 99,118,116,116,115,115,50,115,105,0
udis_L_str_90:
        db 99,119,100,0
udis_L_str_91:
        db 99,100,113,0
udis_L_str_92:
        db 99,113,111,0
udis_L_str_93:
        db 100,97,97,0
udis_L_str_94:
        db 100,97,115,0
udis_L_str_95:
        db 100,101,99,0
udis_L_str_96:
        db 100,105,118,0
udis_L_str_97:
        db 100,105,118,112,100,0
udis_L_str_98:
        db 100,105,118,112,115,0
udis_L_str_99:
        db 100,105,118,115,100,0
udis_L_str_100:
        db 100,105,118,115,115,0
udis_L_str_101:
        db 101,109,109,115,0
udis_L_str_102:
        db 101,110,116,101,114,0
udis_L_str_103:
        db 102,50,120,109,49,0
udis_L_str_104:
        db 102,97,98,115,0
udis_L_str_105:
        db 102,97,100,100,0
udis_L_str_106:
        db 102,97,100,100,112,0
udis_L_str_107:
        db 102,98,108,100,0
udis_L_str_108:
        db 102,98,115,116,112,0
udis_L_str_109:
        db 102,99,104,115,0
udis_L_str_110:
        db 102,99,108,101,120,0
udis_L_str_111:
        db 102,99,109,111,118,98,0
udis_L_str_112:
        db 102,99,109,111,118,101,0
udis_L_str_113:
        db 102,99,109,111,118,98,101,0
udis_L_str_114:
        db 102,99,109,111,118,117,0
udis_L_str_115:
        db 102,99,109,111,118,110,98,0
udis_L_str_116:
        db 102,99,109,111,118,110,101,0
udis_L_str_117:
        db 102,99,109,111,118,110,98,101,0
udis_L_str_118:
        db 102,99,109,111,118,110,117,0
udis_L_str_119:
        db 102,117,99,111,109,105,0
udis_L_str_120:
        db 102,99,111,109,0
udis_L_str_121:
        db 102,99,111,109,50,0
udis_L_str_122:
        db 102,99,111,109,112,51,0
udis_L_str_123:
        db 102,99,111,109,105,0
udis_L_str_124:
        db 102,117,99,111,109,105,112,0
udis_L_str_125:
        db 102,99,111,109,105,112,0
udis_L_str_126:
        db 102,99,111,109,112,0
udis_L_str_127:
        db 102,99,111,109,112,53,0
udis_L_str_128:
        db 102,99,111,109,112,112,0
udis_L_str_129:
        db 102,99,111,115,0
udis_L_str_130:
        db 102,100,101,99,115,116,112,0
udis_L_str_131:
        db 102,100,105,118,0
udis_L_str_132:
        db 102,100,105,118,112,0
udis_L_str_133:
        db 102,100,105,118,114,0
udis_L_str_134:
        db 102,100,105,118,114,112,0
udis_L_str_135:
        db 102,101,109,109,115,0
udis_L_str_136:
        db 102,102,114,101,101,0
udis_L_str_137:
        db 102,102,114,101,101,112,0
udis_L_str_138:
        db 102,105,99,111,109,0
udis_L_str_139:
        db 102,105,99,111,109,112,0
udis_L_str_140:
        db 102,105,108,100,0
udis_L_str_141:
        db 102,110,99,115,116,112,0
udis_L_str_142:
        db 102,110,105,110,105,116,0
udis_L_str_143:
        db 102,105,97,100,100,0
udis_L_str_144:
        db 102,105,100,105,118,114,0
udis_L_str_145:
        db 102,105,100,105,118,0
udis_L_str_146:
        db 102,105,115,117,98,0
udis_L_str_147:
        db 102,105,115,117,98,114,0
udis_L_str_148:
        db 102,105,115,116,0
udis_L_str_149:
        db 102,105,115,116,112,0
udis_L_str_150:
        db 102,105,115,116,116,112,0
udis_L_str_151:
        db 102,108,100,0
udis_L_str_152:
        db 102,108,100,49,0
udis_L_str_153:
        db 102,108,100,108,50,116,0
udis_L_str_154:
        db 102,108,100,108,50,101,0
udis_L_str_155:
        db 102,108,100,108,112,105,0
udis_L_str_156:
        db 102,108,100,108,103,50,0
udis_L_str_157:
        db 102,108,100,108,110,50,0
udis_L_str_158:
        db 102,108,100,122,0
udis_L_str_159:
        db 102,108,100,99,119,0
udis_L_str_160:
        db 102,108,100,101,110,118,0
udis_L_str_161:
        db 102,109,117,108,0
udis_L_str_162:
        db 102,109,117,108,112,0
udis_L_str_163:
        db 102,105,109,117,108,0
udis_L_str_164:
        db 102,110,111,112,0
udis_L_str_165:
        db 102,112,97,116,97,110,0
udis_L_str_166:
        db 102,112,114,101,109,0
udis_L_str_167:
        db 102,112,114,101,109,49,0
udis_L_str_168:
        db 102,112,116,97,110,0
udis_L_str_169:
        db 102,114,110,100,105,110,116,0
udis_L_str_170:
        db 102,114,115,116,111,114,0
udis_L_str_171:
        db 102,110,115,97,118,101,0
udis_L_str_172:
        db 102,115,99,97,108,101,0
udis_L_str_173:
        db 102,115,105,110,0
udis_L_str_174:
        db 102,115,105,110,99,111,115,0
udis_L_str_175:
        db 102,115,113,114,116,0
udis_L_str_176:
        db 102,115,116,112,0
udis_L_str_177:
        db 102,115,116,112,49,0
udis_L_str_178:
        db 102,115,116,112,56,0
udis_L_str_179:
        db 102,115,116,112,57,0
udis_L_str_180:
        db 102,115,116,0
udis_L_str_181:
        db 102,110,115,116,99,119,0
udis_L_str_182:
        db 102,110,115,116,101,110,118,0
udis_L_str_183:
        db 102,110,115,116,115,119,0
udis_L_str_184:
        db 102,115,117,98,0
udis_L_str_185:
        db 102,115,117,98,112,0
udis_L_str_186:
        db 102,115,117,98,114,0
udis_L_str_187:
        db 102,115,117,98,114,112,0
udis_L_str_188:
        db 102,116,115,116,0
udis_L_str_189:
        db 102,117,99,111,109,0
udis_L_str_190:
        db 102,117,99,111,109,112,0
udis_L_str_191:
        db 102,117,99,111,109,112,112,0
udis_L_str_192:
        db 102,120,97,109,0
udis_L_str_193:
        db 102,120,99,104,0
udis_L_str_194:
        db 102,120,99,104,52,0
udis_L_str_195:
        db 102,120,99,104,55,0
udis_L_str_196:
        db 102,120,114,115,116,111,114,0
udis_L_str_197:
        db 102,120,115,97,118,101,0
udis_L_str_198:
        db 102,112,120,116,114,97,99,116,0
udis_L_str_199:
        db 102,121,108,50,120,0
udis_L_str_200:
        db 102,121,108,50,120,112,49,0
udis_L_str_201:
        db 104,97,100,100,112,100,0
udis_L_str_202:
        db 104,97,100,100,112,115,0
udis_L_str_203:
        db 104,108,116,0
udis_L_str_204:
        db 104,115,117,98,112,100,0
udis_L_str_205:
        db 104,115,117,98,112,115,0
udis_L_str_206:
        db 105,100,105,118,0
udis_L_str_207:
        db 105,110,0
udis_L_str_208:
        db 105,109,117,108,0
udis_L_str_209:
        db 105,110,99,0
udis_L_str_210:
        db 105,110,115,98,0
udis_L_str_211:
        db 105,110,115,119,0
udis_L_str_212:
        db 105,110,115,100,0
udis_L_str_213:
        db 105,110,116,49,0
udis_L_str_214:
        db 105,110,116,51,0
udis_L_str_215:
        db 105,110,116,0
udis_L_str_216:
        db 105,110,116,111,0
udis_L_str_217:
        db 105,110,118,100,0
udis_L_str_218:
        db 105,110,118,108,112,103,0
udis_L_str_219:
        db 105,110,118,108,112,103,97,0
udis_L_str_220:
        db 105,114,101,116,119,0
udis_L_str_221:
        db 105,114,101,116,100,0
udis_L_str_222:
        db 105,114,101,116,113,0
udis_L_str_223:
        db 106,111,0
udis_L_str_224:
        db 106,110,111,0
udis_L_str_225:
        db 106,98,0
udis_L_str_226:
        db 106,97,101,0
udis_L_str_227:
        db 106,122,0
udis_L_str_228:
        db 106,110,122,0
udis_L_str_229:
        db 106,98,101,0
udis_L_str_230:
        db 106,97,0
udis_L_str_231:
        db 106,115,0
udis_L_str_232:
        db 106,110,115,0
udis_L_str_233:
        db 106,112,0
udis_L_str_234:
        db 106,110,112,0
udis_L_str_235:
        db 106,108,0
udis_L_str_236:
        db 106,103,101,0
udis_L_str_237:
        db 106,108,101,0
udis_L_str_238:
        db 106,103,0
udis_L_str_239:
        db 106,99,120,122,0
udis_L_str_240:
        db 106,101,99,120,122,0
udis_L_str_241:
        db 106,114,99,120,122,0
udis_L_str_242:
        db 106,109,112,0
udis_L_str_243:
        db 108,97,104,102,0
udis_L_str_244:
        db 108,97,114,0
udis_L_str_245:
        db 108,100,100,113,117,0
udis_L_str_246:
        db 108,100,109,120,99,115,114,0
udis_L_str_247:
        db 108,100,115,0
udis_L_str_248:
        db 108,101,97,0
udis_L_str_249:
        db 108,101,115,0
udis_L_str_250:
        db 108,102,115,0
udis_L_str_251:
        db 108,103,115,0
udis_L_str_252:
        db 108,105,100,116,0
udis_L_str_253:
        db 108,115,115,0
udis_L_str_254:
        db 108,101,97,118,101,0
udis_L_str_255:
        db 108,102,101,110,99,101,0
udis_L_str_256:
        db 108,103,100,116,0
udis_L_str_257:
        db 108,108,100,116,0
udis_L_str_258:
        db 108,109,115,119,0
udis_L_str_259:
        db 108,111,99,107,0
udis_L_str_260:
        db 108,111,100,115,98,0
udis_L_str_261:
        db 108,111,100,115,119,0
udis_L_str_262:
        db 108,111,100,115,100,0
udis_L_str_263:
        db 108,111,100,115,113,0
udis_L_str_264:
        db 108,111,111,112,110,122,0
udis_L_str_265:
        db 108,111,111,112,101,0
udis_L_str_266:
        db 108,111,111,112,0
udis_L_str_267:
        db 108,115,108,0
udis_L_str_268:
        db 108,116,114,0
udis_L_str_269:
        db 109,97,115,107,109,111,118,113,0
udis_L_str_270:
        db 109,97,120,112,100,0
udis_L_str_271:
        db 109,97,120,112,115,0
udis_L_str_272:
        db 109,97,120,115,100,0
udis_L_str_273:
        db 109,97,120,115,115,0
udis_L_str_274:
        db 109,102,101,110,99,101,0
udis_L_str_275:
        db 109,105,110,112,100,0
udis_L_str_276:
        db 109,105,110,112,115,0
udis_L_str_277:
        db 109,105,110,115,100,0
udis_L_str_278:
        db 109,105,110,115,115,0
udis_L_str_279:
        db 109,111,110,105,116,111,114,0
udis_L_str_280:
        db 109,111,118,0
udis_L_str_281:
        db 109,111,118,97,112,100,0
udis_L_str_282:
        db 109,111,118,97,112,115,0
udis_L_str_283:
        db 109,111,118,100,0
udis_L_str_284:
        db 109,111,118,100,100,117,112,0
udis_L_str_285:
        db 109,111,118,100,113,97,0
udis_L_str_286:
        db 109,111,118,100,113,117,0
udis_L_str_287:
        db 109,111,118,100,113,50,113,0
udis_L_str_288:
        db 109,111,118,104,112,100,0
udis_L_str_289:
        db 109,111,118,104,112,115,0
udis_L_str_290:
        db 109,111,118,108,104,112,115,0
udis_L_str_291:
        db 109,111,118,108,112,100,0
udis_L_str_292:
        db 109,111,118,108,112,115,0
udis_L_str_293:
        db 109,111,118,104,108,112,115,0
udis_L_str_294:
        db 109,111,118,109,115,107,112,100,0
udis_L_str_295:
        db 109,111,118,109,115,107,112,115,0
udis_L_str_296:
        db 109,111,118,110,116,100,113,0
udis_L_str_297:
        db 109,111,118,110,116,105,0
udis_L_str_298:
        db 109,111,118,110,116,112,100,0
udis_L_str_299:
        db 109,111,118,110,116,112,115,0
udis_L_str_300:
        db 109,111,118,110,116,113,0
udis_L_str_301:
        db 109,111,118,113,0
udis_L_str_302:
        db 109,111,118,113,97,0
udis_L_str_303:
        db 109,111,118,113,50,100,113,0
udis_L_str_304:
        db 109,111,118,115,98,0
udis_L_str_305:
        db 109,111,118,115,119,0
udis_L_str_306:
        db 109,111,118,115,100,0
udis_L_str_307:
        db 109,111,118,115,113,0
udis_L_str_308:
        db 109,111,118,115,108,100,117,112,0
udis_L_str_309:
        db 109,111,118,115,104,100,117,112,0
udis_L_str_310:
        db 109,111,118,115,115,0
udis_L_str_311:
        db 109,111,118,115,120,0
udis_L_str_312:
        db 109,111,118,117,112,100,0
udis_L_str_313:
        db 109,111,118,117,112,115,0
udis_L_str_314:
        db 109,111,118,122,120,0
udis_L_str_315:
        db 109,117,108,0
udis_L_str_316:
        db 109,117,108,112,100,0
udis_L_str_317:
        db 109,117,108,112,115,0
udis_L_str_318:
        db 109,117,108,115,100,0
udis_L_str_319:
        db 109,117,108,115,115,0
udis_L_str_320:
        db 109,119,97,105,116,0
udis_L_str_321:
        db 110,101,103,0
udis_L_str_322:
        db 110,111,112,0
udis_L_str_323:
        db 110,111,116,0
udis_L_str_324:
        db 111,114,0
udis_L_str_325:
        db 111,114,112,100,0
udis_L_str_326:
        db 111,114,112,115,0
udis_L_str_327:
        db 111,117,116,0
udis_L_str_328:
        db 111,117,116,115,98,0
udis_L_str_329:
        db 111,117,116,115,119,0
udis_L_str_330:
        db 111,117,116,115,100,0
udis_L_str_331:
        db 111,117,116,115,113,0
udis_L_str_332:
        db 112,97,99,107,115,115,119,98,0
udis_L_str_333:
        db 112,97,99,107,115,115,100,119,0
udis_L_str_334:
        db 112,97,99,107,117,115,119,98,0
udis_L_str_335:
        db 112,97,100,100,98,0
udis_L_str_336:
        db 112,97,100,100,119,0
udis_L_str_337:
        db 112,97,100,100,113,0
udis_L_str_338:
        db 112,97,100,100,115,98,0
udis_L_str_339:
        db 112,97,100,100,115,119,0
udis_L_str_340:
        db 112,97,100,100,117,115,98,0
udis_L_str_341:
        db 112,97,100,100,117,115,119,0
udis_L_str_342:
        db 112,97,110,100,0
udis_L_str_343:
        db 112,97,110,100,110,0
udis_L_str_344:
        db 112,97,117,115,101,0
udis_L_str_345:
        db 112,97,118,103,98,0
udis_L_str_346:
        db 112,97,118,103,119,0
udis_L_str_347:
        db 112,99,109,112,101,113,98,0
udis_L_str_348:
        db 112,99,109,112,101,113,119,0
udis_L_str_349:
        db 112,99,109,112,101,113,100,0
udis_L_str_350:
        db 112,99,109,112,103,116,98,0
udis_L_str_351:
        db 112,99,109,112,103,116,119,0
udis_L_str_352:
        db 112,99,109,112,103,116,100,0
udis_L_str_353:
        db 112,101,120,116,114,119,0
udis_L_str_354:
        db 112,105,110,115,114,119,0
udis_L_str_355:
        db 112,109,97,100,100,119,100,0
udis_L_str_356:
        db 112,109,97,120,115,119,0
udis_L_str_357:
        db 112,109,97,120,117,98,0
udis_L_str_358:
        db 112,109,105,110,115,119,0
udis_L_str_359:
        db 112,109,105,110,117,98,0
udis_L_str_360:
        db 112,109,111,118,109,115,107,98,0
udis_L_str_361:
        db 112,109,117,108,104,117,119,0
udis_L_str_362:
        db 112,109,117,108,104,119,0
udis_L_str_363:
        db 112,109,117,108,108,119,0
udis_L_str_364:
        db 112,109,117,108,117,100,113,0
udis_L_str_365:
        db 112,111,112,0
udis_L_str_366:
        db 112,111,112,97,0
udis_L_str_367:
        db 112,111,112,97,100,0
udis_L_str_368:
        db 112,111,112,102,119,0
udis_L_str_369:
        db 112,111,112,102,100,0
udis_L_str_370:
        db 112,111,112,102,113,0
udis_L_str_371:
        db 112,111,114,0
udis_L_str_372:
        db 112,114,101,102,101,116,99,104,0
udis_L_str_373:
        db 112,114,101,102,101,116,99,104,110,116,97,0
udis_L_str_374:
        db 112,114,101,102,101,116,99,104,116,48,0
udis_L_str_375:
        db 112,114,101,102,101,116,99,104,116,49,0
udis_L_str_376:
        db 112,114,101,102,101,116,99,104,116,50,0
udis_L_str_377:
        db 112,115,97,100,98,119,0
udis_L_str_378:
        db 112,115,104,117,102,100,0
udis_L_str_379:
        db 112,115,104,117,102,104,119,0
udis_L_str_380:
        db 112,115,104,117,102,108,119,0
udis_L_str_381:
        db 112,115,104,117,102,119,0
udis_L_str_382:
        db 112,115,108,108,100,113,0
udis_L_str_383:
        db 112,115,108,108,119,0
udis_L_str_384:
        db 112,115,108,108,100,0
udis_L_str_385:
        db 112,115,108,108,113,0
udis_L_str_386:
        db 112,115,114,97,119,0
udis_L_str_387:
        db 112,115,114,97,100,0
udis_L_str_388:
        db 112,115,114,108,119,0
udis_L_str_389:
        db 112,115,114,108,100,0
udis_L_str_390:
        db 112,115,114,108,113,0
udis_L_str_391:
        db 112,115,114,108,100,113,0
udis_L_str_392:
        db 112,115,117,98,98,0
udis_L_str_393:
        db 112,115,117,98,119,0
udis_L_str_394:
        db 112,115,117,98,100,0
udis_L_str_395:
        db 112,115,117,98,113,0
udis_L_str_396:
        db 112,115,117,98,115,98,0
udis_L_str_397:
        db 112,115,117,98,115,119,0
udis_L_str_398:
        db 112,115,117,98,117,115,98,0
udis_L_str_399:
        db 112,115,117,98,117,115,119,0
udis_L_str_400:
        db 112,117,110,112,99,107,104,98,119,0
udis_L_str_401:
        db 112,117,110,112,99,107,104,119,100,0
udis_L_str_402:
        db 112,117,110,112,99,107,104,100,113,0
udis_L_str_403:
        db 112,117,110,112,99,107,104,113,100,113,0
udis_L_str_404:
        db 112,117,110,112,99,107,108,98,119,0
udis_L_str_405:
        db 112,117,110,112,99,107,108,119,100,0
udis_L_str_406:
        db 112,117,110,112,99,107,108,100,113,0
udis_L_str_407:
        db 112,117,110,112,99,107,108,113,100,113,0
udis_L_str_408:
        db 112,105,50,102,119,0
udis_L_str_409:
        db 112,105,50,102,100,0
udis_L_str_410:
        db 112,102,50,105,119,0
udis_L_str_411:
        db 112,102,50,105,100,0
udis_L_str_412:
        db 112,102,110,97,99,99,0
udis_L_str_413:
        db 112,102,112,110,97,99,99,0
udis_L_str_414:
        db 112,102,99,109,112,103,101,0
udis_L_str_415:
        db 112,102,109,105,110,0
udis_L_str_416:
        db 112,102,114,99,112,0
udis_L_str_417:
        db 112,102,114,115,113,114,116,0
udis_L_str_418:
        db 112,102,115,117,98,0
udis_L_str_419:
        db 112,102,97,100,100,0
udis_L_str_420:
        db 112,102,99,109,112,103,116,0
udis_L_str_421:
        db 112,102,109,97,120,0
udis_L_str_422:
        db 112,102,114,99,112,105,116,49,0
udis_L_str_423:
        db 112,102,114,115,112,105,116,49,0
udis_L_str_424:
        db 112,102,115,117,98,114,0
udis_L_str_425:
        db 112,102,97,99,99,0
udis_L_str_426:
        db 112,102,99,109,112,101,113,0
udis_L_str_427:
        db 112,102,109,117,108,0
udis_L_str_428:
        db 112,102,114,99,112,105,116,50,0
udis_L_str_429:
        db 112,109,117,108,104,114,119,0
udis_L_str_430:
        db 112,115,119,97,112,100,0
udis_L_str_431:
        db 112,97,118,103,117,115,98,0
udis_L_str_432:
        db 112,117,115,104,0
udis_L_str_433:
        db 112,117,115,104,97,0
udis_L_str_434:
        db 112,117,115,104,97,100,0
udis_L_str_435:
        db 112,117,115,104,102,119,0
udis_L_str_436:
        db 112,117,115,104,102,100,0
udis_L_str_437:
        db 112,117,115,104,102,113,0
udis_L_str_438:
        db 112,120,111,114,0
udis_L_str_439:
        db 114,99,108,0
udis_L_str_440:
        db 114,99,114,0
udis_L_str_441:
        db 114,111,108,0
udis_L_str_442:
        db 114,111,114,0
udis_L_str_443:
        db 114,99,112,112,115,0
udis_L_str_444:
        db 114,99,112,115,115,0
udis_L_str_445:
        db 114,100,109,115,114,0
udis_L_str_446:
        db 114,100,112,109,99,0
udis_L_str_447:
        db 114,100,116,115,99,0
udis_L_str_448:
        db 114,100,116,115,99,112,0
udis_L_str_449:
        db 114,101,112,110,101,0
udis_L_str_450:
        db 114,101,112,0
udis_L_str_451:
        db 114,101,116,0
udis_L_str_452:
        db 114,101,116,102,0
udis_L_str_453:
        db 114,115,109,0
udis_L_str_454:
        db 114,115,113,114,116,112,115,0
udis_L_str_455:
        db 114,115,113,114,116,115,115,0
udis_L_str_456:
        db 115,97,104,102,0
udis_L_str_457:
        db 115,97,108,0
udis_L_str_458:
        db 115,97,108,99,0
udis_L_str_459:
        db 115,97,114,0
udis_L_str_460:
        db 115,104,108,0
udis_L_str_461:
        db 115,104,114,0
udis_L_str_462:
        db 115,98,98,0
udis_L_str_463:
        db 115,99,97,115,98,0
udis_L_str_464:
        db 115,99,97,115,119,0
udis_L_str_465:
        db 115,99,97,115,100,0
udis_L_str_466:
        db 115,99,97,115,113,0
udis_L_str_467:
        db 115,101,116,111,0
udis_L_str_468:
        db 115,101,116,110,111,0
udis_L_str_469:
        db 115,101,116,98,0
udis_L_str_470:
        db 115,101,116,110,98,0
udis_L_str_471:
        db 115,101,116,122,0
udis_L_str_472:
        db 115,101,116,110,122,0
udis_L_str_473:
        db 115,101,116,98,101,0
udis_L_str_474:
        db 115,101,116,97,0
udis_L_str_475:
        db 115,101,116,115,0
udis_L_str_476:
        db 115,101,116,110,115,0
udis_L_str_477:
        db 115,101,116,112,0
udis_L_str_478:
        db 115,101,116,110,112,0
udis_L_str_479:
        db 115,101,116,108,0
udis_L_str_480:
        db 115,101,116,103,101,0
udis_L_str_481:
        db 115,101,116,108,101,0
udis_L_str_482:
        db 115,101,116,103,0
udis_L_str_483:
        db 115,102,101,110,99,101,0
udis_L_str_484:
        db 115,103,100,116,0
udis_L_str_485:
        db 115,104,108,100,0
udis_L_str_486:
        db 115,104,114,100,0
udis_L_str_487:
        db 115,104,117,102,112,100,0
udis_L_str_488:
        db 115,104,117,102,112,115,0
udis_L_str_489:
        db 115,105,100,116,0
udis_L_str_490:
        db 115,108,100,116,0
udis_L_str_491:
        db 115,109,115,119,0
udis_L_str_492:
        db 115,113,114,116,112,115,0
udis_L_str_493:
        db 115,113,114,116,112,100,0
udis_L_str_494:
        db 115,113,114,116,115,100,0
udis_L_str_495:
        db 115,113,114,116,115,115,0
udis_L_str_496:
        db 115,116,99,0
udis_L_str_497:
        db 115,116,100,0
udis_L_str_498:
        db 115,116,103,105,0
udis_L_str_499:
        db 115,116,105,0
udis_L_str_500:
        db 115,107,105,110,105,116,0
udis_L_str_501:
        db 115,116,109,120,99,115,114,0
udis_L_str_502:
        db 115,116,111,115,98,0
udis_L_str_503:
        db 115,116,111,115,119,0
udis_L_str_504:
        db 115,116,111,115,100,0
udis_L_str_505:
        db 115,116,111,115,113,0
udis_L_str_506:
        db 115,116,114,0
udis_L_str_507:
        db 115,117,98,0
udis_L_str_508:
        db 115,117,98,112,100,0
udis_L_str_509:
        db 115,117,98,112,115,0
udis_L_str_510:
        db 115,117,98,115,100,0
udis_L_str_511:
        db 115,117,98,115,115,0
udis_L_str_512:
        db 115,119,97,112,103,115,0
udis_L_str_513:
        db 115,121,115,99,97,108,108,0
udis_L_str_514:
        db 115,121,115,101,110,116,101,114,0
udis_L_str_515:
        db 115,121,115,101,120,105,116,0
udis_L_str_516:
        db 115,121,115,114,101,116,0
udis_L_str_517:
        db 116,101,115,116,0
udis_L_str_518:
        db 117,99,111,109,105,115,100,0
udis_L_str_519:
        db 117,99,111,109,105,115,115,0
udis_L_str_520:
        db 117,100,50,0
udis_L_str_521:
        db 117,110,112,99,107,104,112,100,0
udis_L_str_522:
        db 117,110,112,99,107,104,112,115,0
udis_L_str_523:
        db 117,110,112,99,107,108,112,115,0
udis_L_str_524:
        db 117,110,112,99,107,108,112,100,0
udis_L_str_525:
        db 118,101,114,114,0
udis_L_str_526:
        db 118,101,114,119,0
udis_L_str_527:
        db 118,109,99,97,108,108,0
udis_L_str_528:
        db 118,109,99,108,101,97,114,0
udis_L_str_529:
        db 118,109,120,111,110,0
udis_L_str_530:
        db 118,109,112,116,114,108,100,0
udis_L_str_531:
        db 118,109,112,116,114,115,116,0
udis_L_str_532:
        db 118,109,114,101,115,117,109,101,0
udis_L_str_533:
        db 118,109,120,111,102,102,0
udis_L_str_534:
        db 118,109,114,117,110,0
udis_L_str_535:
        db 118,109,109,99,97,108,108,0
udis_L_str_536:
        db 118,109,108,111,97,100,0
udis_L_str_537:
        db 118,109,115,97,118,101,0
udis_L_str_538:
        db 119,97,105,116,0
udis_L_str_539:
        db 119,98,105,110,118,100,0
udis_L_str_540:
        db 119,114,109,115,114,0
udis_L_str_541:
        db 120,97,100,100,0
udis_L_str_542:
        db 120,99,104,103,0
udis_L_str_543:
        db 120,108,97,116,98,0
udis_L_str_544:
        db 120,111,114,0
udis_L_str_545:
        db 120,111,114,112,100,0
udis_L_str_546:
        db 120,111,114,112,115,0
udis_L_str_547:
        db 100,98,0
udis_L_str_548:
        db 105,110,118,97,108,105,100,0
        align 16
ud_mnemonics_str:
        dq udis_L_str
        dq udis_L_str_1
        dq udis_L_str_2
        dq udis_L_str_3
        dq udis_L_str_4
        dq udis_L_str_5
        dq udis_L_str_6
        dq udis_L_str_7
        dq udis_L_str_8
        dq udis_L_str_9
        dq udis_L_str_10
        dq udis_L_str_11
        dq udis_L_str_12
        dq udis_L_str_13
        dq udis_L_str_14
        dq udis_L_str_15
        dq udis_L_str_16
        dq udis_L_str_17
        dq udis_L_str_18
        dq udis_L_str_19
        dq udis_L_str_20
        dq udis_L_str_21
        dq udis_L_str_22
        dq udis_L_str_23
        dq udis_L_str_24
        dq udis_L_str_25
        dq udis_L_str_26
        dq udis_L_str_27
        dq udis_L_str_28
        dq udis_L_str_29
        dq udis_L_str_30
        dq udis_L_str_31
        dq udis_L_str_32
        dq udis_L_str_33
        dq udis_L_str_34
        dq udis_L_str_35
        dq udis_L_str_36
        dq udis_L_str_37
        dq udis_L_str_38
        dq udis_L_str_39
        dq udis_L_str_40
        dq udis_L_str_41
        dq udis_L_str_42
        dq udis_L_str_43
        dq udis_L_str_44
        dq udis_L_str_45
        dq udis_L_str_46
        dq udis_L_str_47
        dq udis_L_str_48
        dq udis_L_str_49
        dq udis_L_str_50
        dq udis_L_str_51
        dq udis_L_str_52
        dq udis_L_str_53
        dq udis_L_str_54
        dq udis_L_str_55
        dq udis_L_str_56
        dq udis_L_str_57
        dq udis_L_str_58
        dq udis_L_str_59
        dq udis_L_str_60
        dq udis_L_str_61
        dq udis_L_str_62
        dq udis_L_str_63
        dq udis_L_str_64
        dq udis_L_str_65
        dq udis_L_str_66
        dq udis_L_str_67
        dq udis_L_str_68
        dq udis_L_str_69
        dq udis_L_str_70
        dq udis_L_str_71
        dq udis_L_str_72
        dq udis_L_str_73
        dq udis_L_str_74
        dq udis_L_str_75
        dq udis_L_str_76
        dq udis_L_str_77
        dq udis_L_str_78
        dq udis_L_str_79
        dq udis_L_str_80
        dq udis_L_str_81
        dq udis_L_str_82
        dq udis_L_str_83
        dq udis_L_str_84
        dq udis_L_str_85
        dq udis_L_str_86
        dq udis_L_str_87
        dq udis_L_str_88
        dq udis_L_str_89
        dq udis_L_str_90
        dq udis_L_str_91
        dq udis_L_str_92
        dq udis_L_str_93
        dq udis_L_str_94
        dq udis_L_str_95
        dq udis_L_str_96
        dq udis_L_str_97
        dq udis_L_str_98
        dq udis_L_str_99
        dq udis_L_str_100
        dq udis_L_str_101
        dq udis_L_str_102
        dq udis_L_str_103
        dq udis_L_str_104
        dq udis_L_str_105
        dq udis_L_str_106
        dq udis_L_str_107
        dq udis_L_str_108
        dq udis_L_str_109
        dq udis_L_str_110
        dq udis_L_str_111
        dq udis_L_str_112
        dq udis_L_str_113
        dq udis_L_str_114
        dq udis_L_str_115
        dq udis_L_str_116
        dq udis_L_str_117
        dq udis_L_str_118
        dq udis_L_str_119
        dq udis_L_str_120
        dq udis_L_str_121
        dq udis_L_str_122
        dq udis_L_str_123
        dq udis_L_str_124
        dq udis_L_str_125
        dq udis_L_str_126
        dq udis_L_str_127
        dq udis_L_str_128
        dq udis_L_str_129
        dq udis_L_str_130
        dq udis_L_str_131
        dq udis_L_str_132
        dq udis_L_str_133
        dq udis_L_str_134
        dq udis_L_str_135
        dq udis_L_str_136
        dq udis_L_str_137
        dq udis_L_str_138
        dq udis_L_str_139
        dq udis_L_str_140
        dq udis_L_str_141
        dq udis_L_str_142
        dq udis_L_str_143
        dq udis_L_str_144
        dq udis_L_str_145
        dq udis_L_str_146
        dq udis_L_str_147
        dq udis_L_str_148
        dq udis_L_str_149
        dq udis_L_str_150
        dq udis_L_str_151
        dq udis_L_str_152
        dq udis_L_str_153
        dq udis_L_str_154
        dq udis_L_str_155
        dq udis_L_str_156
        dq udis_L_str_157
        dq udis_L_str_158
        dq udis_L_str_159
        dq udis_L_str_160
        dq udis_L_str_161
        dq udis_L_str_162
        dq udis_L_str_163
        dq udis_L_str_164
        dq udis_L_str_165
        dq udis_L_str_166
        dq udis_L_str_167
        dq udis_L_str_168
        dq udis_L_str_169
        dq udis_L_str_170
        dq udis_L_str_171
        dq udis_L_str_172
        dq udis_L_str_173
        dq udis_L_str_174
        dq udis_L_str_175
        dq udis_L_str_176
        dq udis_L_str_177
        dq udis_L_str_178
        dq udis_L_str_179
        dq udis_L_str_180
        dq udis_L_str_181
        dq udis_L_str_182
        dq udis_L_str_183
        dq udis_L_str_184
        dq udis_L_str_185
        dq udis_L_str_186
        dq udis_L_str_187
        dq udis_L_str_188
        dq udis_L_str_189
        dq udis_L_str_190
        dq udis_L_str_191
        dq udis_L_str_192
        dq udis_L_str_193
        dq udis_L_str_194
        dq udis_L_str_195
        dq udis_L_str_196
        dq udis_L_str_197
        dq udis_L_str_198
        dq udis_L_str_199
        dq udis_L_str_200
        dq udis_L_str_201
        dq udis_L_str_202
        dq udis_L_str_203
        dq udis_L_str_204
        dq udis_L_str_205
        dq udis_L_str_206
        dq udis_L_str_207
        dq udis_L_str_208
        dq udis_L_str_209
        dq udis_L_str_210
        dq udis_L_str_211
        dq udis_L_str_212
        dq udis_L_str_213
        dq udis_L_str_214
        dq udis_L_str_215
        dq udis_L_str_216
        dq udis_L_str_217
        dq udis_L_str_218
        dq udis_L_str_219
        dq udis_L_str_220
        dq udis_L_str_221
        dq udis_L_str_222
        dq udis_L_str_223
        dq udis_L_str_224
        dq udis_L_str_225
        dq udis_L_str_226
        dq udis_L_str_227
        dq udis_L_str_228
        dq udis_L_str_229
        dq udis_L_str_230
        dq udis_L_str_231
        dq udis_L_str_232
        dq udis_L_str_233
        dq udis_L_str_234
        dq udis_L_str_235
        dq udis_L_str_236
        dq udis_L_str_237
        dq udis_L_str_238
        dq udis_L_str_239
        dq udis_L_str_240
        dq udis_L_str_241
        dq udis_L_str_242
        dq udis_L_str_243
        dq udis_L_str_244
        dq udis_L_str_245
        dq udis_L_str_246
        dq udis_L_str_247
        dq udis_L_str_248
        dq udis_L_str_249
        dq udis_L_str_250
        dq udis_L_str_251
        dq udis_L_str_252
        dq udis_L_str_253
        dq udis_L_str_254
        dq udis_L_str_255
        dq udis_L_str_256
        dq udis_L_str_257
        dq udis_L_str_258
        dq udis_L_str_259
        dq udis_L_str_260
        dq udis_L_str_261
        dq udis_L_str_262
        dq udis_L_str_263
        dq udis_L_str_264
        dq udis_L_str_265
        dq udis_L_str_266
        dq udis_L_str_267
        dq udis_L_str_268
        dq udis_L_str_269
        dq udis_L_str_270
        dq udis_L_str_271
        dq udis_L_str_272
        dq udis_L_str_273
        dq udis_L_str_274
        dq udis_L_str_275
        dq udis_L_str_276
        dq udis_L_str_277
        dq udis_L_str_278
        dq udis_L_str_279
        dq udis_L_str_280
        dq udis_L_str_281
        dq udis_L_str_282
        dq udis_L_str_283
        dq udis_L_str_284
        dq udis_L_str_285
        dq udis_L_str_286
        dq udis_L_str_287
        dq udis_L_str_288
        dq udis_L_str_289
        dq udis_L_str_290
        dq udis_L_str_291
        dq udis_L_str_292
        dq udis_L_str_293
        dq udis_L_str_294
        dq udis_L_str_295
        dq udis_L_str_296
        dq udis_L_str_297
        dq udis_L_str_298
        dq udis_L_str_299
        dq udis_L_str_300
        dq udis_L_str_301
        dq udis_L_str_302
        dq udis_L_str_303
        dq udis_L_str_304
        dq udis_L_str_305
        dq udis_L_str_306
        dq udis_L_str_307
        dq udis_L_str_308
        dq udis_L_str_309
        dq udis_L_str_310
        dq udis_L_str_311
        dq udis_L_str_312
        dq udis_L_str_313
        dq udis_L_str_314
        dq udis_L_str_315
        dq udis_L_str_316
        dq udis_L_str_317
        dq udis_L_str_318
        dq udis_L_str_319
        dq udis_L_str_320
        dq udis_L_str_321
        dq udis_L_str_322
        dq udis_L_str_323
        dq udis_L_str_324
        dq udis_L_str_325
        dq udis_L_str_326
        dq udis_L_str_327
        dq udis_L_str_328
        dq udis_L_str_329
        dq udis_L_str_330
        dq udis_L_str_331
        dq udis_L_str_332
        dq udis_L_str_333
        dq udis_L_str_334
        dq udis_L_str_335
        dq udis_L_str_336
        dq udis_L_str_337
        dq udis_L_str_338
        dq udis_L_str_339
        dq udis_L_str_340
        dq udis_L_str_341
        dq udis_L_str_342
        dq udis_L_str_343
        dq udis_L_str_344
        dq udis_L_str_345
        dq udis_L_str_346
        dq udis_L_str_347
        dq udis_L_str_348
        dq udis_L_str_349
        dq udis_L_str_350
        dq udis_L_str_351
        dq udis_L_str_352
        dq udis_L_str_353
        dq udis_L_str_354
        dq udis_L_str_355
        dq udis_L_str_356
        dq udis_L_str_357
        dq udis_L_str_358
        dq udis_L_str_359
        dq udis_L_str_360
        dq udis_L_str_361
        dq udis_L_str_362
        dq udis_L_str_363
        dq udis_L_str_364
        dq udis_L_str_365
        dq udis_L_str_366
        dq udis_L_str_367
        dq udis_L_str_368
        dq udis_L_str_369
        dq udis_L_str_370
        dq udis_L_str_371
        dq udis_L_str_372
        dq udis_L_str_373
        dq udis_L_str_374
        dq udis_L_str_375
        dq udis_L_str_376
        dq udis_L_str_377
        dq udis_L_str_378
        dq udis_L_str_379
        dq udis_L_str_380
        dq udis_L_str_381
        dq udis_L_str_382
        dq udis_L_str_383
        dq udis_L_str_384
        dq udis_L_str_385
        dq udis_L_str_386
        dq udis_L_str_387
        dq udis_L_str_388
        dq udis_L_str_389
        dq udis_L_str_390
        dq udis_L_str_391
        dq udis_L_str_392
        dq udis_L_str_393
        dq udis_L_str_394
        dq udis_L_str_395
        dq udis_L_str_396
        dq udis_L_str_397
        dq udis_L_str_398
        dq udis_L_str_399
        dq udis_L_str_400
        dq udis_L_str_401
        dq udis_L_str_402
        dq udis_L_str_403
        dq udis_L_str_404
        dq udis_L_str_405
        dq udis_L_str_406
        dq udis_L_str_407
        dq udis_L_str_408
        dq udis_L_str_409
        dq udis_L_str_410
        dq udis_L_str_411
        dq udis_L_str_412
        dq udis_L_str_413
        dq udis_L_str_414
        dq udis_L_str_415
        dq udis_L_str_416
        dq udis_L_str_417
        dq udis_L_str_418
        dq udis_L_str_419
        dq udis_L_str_420
        dq udis_L_str_421
        dq udis_L_str_422
        dq udis_L_str_423
        dq udis_L_str_424
        dq udis_L_str_425
        dq udis_L_str_426
        dq udis_L_str_427
        dq udis_L_str_428
        dq udis_L_str_429
        dq udis_L_str_430
        dq udis_L_str_431
        dq udis_L_str_432
        dq udis_L_str_433
        dq udis_L_str_434
        dq udis_L_str_435
        dq udis_L_str_436
        dq udis_L_str_437
        dq udis_L_str_438
        dq udis_L_str_439
        dq udis_L_str_440
        dq udis_L_str_441
        dq udis_L_str_442
        dq udis_L_str_443
        dq udis_L_str_444
        dq udis_L_str_445
        dq udis_L_str_446
        dq udis_L_str_447
        dq udis_L_str_448
        dq udis_L_str_449
        dq udis_L_str_450
        dq udis_L_str_451
        dq udis_L_str_452
        dq udis_L_str_453
        dq udis_L_str_454
        dq udis_L_str_455
        dq udis_L_str_456
        dq udis_L_str_457
        dq udis_L_str_458
        dq udis_L_str_459
        dq udis_L_str_460
        dq udis_L_str_461
        dq udis_L_str_462
        dq udis_L_str_463
        dq udis_L_str_464
        dq udis_L_str_465
        dq udis_L_str_466
        dq udis_L_str_467
        dq udis_L_str_468
        dq udis_L_str_469
        dq udis_L_str_470
        dq udis_L_str_471
        dq udis_L_str_472
        dq udis_L_str_473
        dq udis_L_str_474
        dq udis_L_str_475
        dq udis_L_str_476
        dq udis_L_str_477
        dq udis_L_str_478
        dq udis_L_str_479
        dq udis_L_str_480
        dq udis_L_str_481
        dq udis_L_str_482
        dq udis_L_str_483
        dq udis_L_str_484
        dq udis_L_str_485
        dq udis_L_str_486
        dq udis_L_str_487
        dq udis_L_str_488
        dq udis_L_str_489
        dq udis_L_str_490
        dq udis_L_str_491
        dq udis_L_str_492
        dq udis_L_str_493
        dq udis_L_str_494
        dq udis_L_str_495
        dq udis_L_str_496
        dq udis_L_str_497
        dq udis_L_str_498
        dq udis_L_str_499
        dq udis_L_str_500
        dq udis_L_str_501
        dq udis_L_str_502
        dq udis_L_str_503
        dq udis_L_str_504
        dq udis_L_str_505
        dq udis_L_str_506
        dq udis_L_str_507
        dq udis_L_str_508
        dq udis_L_str_509
        dq udis_L_str_510
        dq udis_L_str_511
        dq udis_L_str_512
        dq udis_L_str_513
        dq udis_L_str_514
        dq udis_L_str_515
        dq udis_L_str_516
        dq udis_L_str_517
        dq udis_L_str_518
        dq udis_L_str_519
        dq udis_L_str_520
        dq udis_L_str_521
        dq udis_L_str_522
        dq udis_L_str_523
        dq udis_L_str_524
        dq udis_L_str_525
        dq udis_L_str_526
        dq udis_L_str_527
        dq udis_L_str_528
        dq udis_L_str_529
        dq udis_L_str_530
        dq udis_L_str_531
        dq udis_L_str_532
        dq udis_L_str_533
        dq udis_L_str_534
        dq udis_L_str_535
        dq udis_L_str_536
        dq udis_L_str_537
        dq udis_L_str_538
        dq udis_L_str_539
        dq udis_L_str_540
        dq udis_L_str_541
        dq udis_L_str_542
        dq udis_L_str_543
        dq udis_L_str_544
        dq udis_L_str_545
        dq udis_L_str_546
        dq udis_L_str_547
        dq udis_L_str_548
        align 16
itab__0f:
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 1
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 2
        dd 244
        dd 4
        dd 2
        dd 2
        dd 16
        db 8 dup 0
        dd 3874
        dd 267
        dd 4
        dd 2
        dd 2
        dd 16
        db 8 dup 0
        dd 3874
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 513
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 37
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 516
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 217
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 539
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 520
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 26
        dd 135
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 313
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 313
        dd 74
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 292
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 292
        dd 3
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 523
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 522
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 289
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 289
        dd 3
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 27
        dd 322
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 322
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 322
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 322
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 322
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 322
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 322
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 280
        dd 77
        dd 7
        dd 78
        dd 0
        db 8 dup 0
        dd 256
        dd 280
        dd 77
        dd 7
        dd 79
        dd 0
        db 8 dup 0
        dd 256
        dd 280
        dd 78
        dd 0
        dd 77
        dd 7
        db 8 dup 0
        dd 256
        dd 280
        dd 79
        dd 0
        dd 77
        dd 7
        db 8 dup 0
        dd 256
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 282
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 282
        dd 74
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 73
        dd 73
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 299
        dd 3
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 86
        dd 76
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 76
        dd 76
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 519
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 66
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 540
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 447
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 445
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 446
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 514
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 515
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 39
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 40
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 41
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 42
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 43
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 44
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 45
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 46
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 47
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 48
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 49
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 50
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 51
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 52
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 53
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 54
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 295
        dd 4
        dd 32
        dd 80
        dd 0
        db 8 dup 0
        dd 770
        dd 492
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 454
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 443
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 15
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 17
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 326
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 546
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 8
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 317
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 77
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 69
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 509
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 276
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 98
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 271
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 404
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 405
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 406
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 332
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 350
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 351
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 352
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 334
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 400
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 401
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 402
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 333
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 283
        dd 76
        dd 0
        dd 2
        dd 6
        db 8 dup 0
        dd 3394
        dd 301
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 381
        dd 76
        dd 0
        dd 75
        dd 0
        dd 5
        dd 8
        dd 3330
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 28
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 29
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 30
        dd 347
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 348
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 349
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 101
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 283
        dd 2
        dd 6
        dd 76
        dd 0
        db 8 dup 0
        dd 3331
        dd 301
        dd 75
        dd 0
        dd 76
        dd 0
        db 8 dup 0
        dd 3330
        dd 223
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 224
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 225
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 226
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 227
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 228
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 229
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 230
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 231
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 232
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 233
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 234
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 235
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 236
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 237
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 238
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 645
        dd 467
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 468
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 469
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 470
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 471
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 472
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 473
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 474
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 475
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 476
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 477
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 478
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 479
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 480
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 481
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 482
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 432
        dd 58
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 365
        dd 58
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 67
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 24
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 485
        dd 2
        dd 2
        dd 4
        dd 2
        dd 5
        dd 8
        dd 3874
        dd 485
        dd 2
        dd 2
        dd 4
        dd 2
        dd 7
        dd 0
        dd 3874
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 432
        dd 59
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 365
        dd 59
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 453
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 27
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 486
        dd 2
        dd 2
        dd 4
        dd 2
        dd 5
        dd 8
        dd 3874
        dd 486
        dd 2
        dd 2
        dd 4
        dd 2
        dd 7
        dd 0
        dd 3874
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 31
        dd 208
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 63
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3330
        dd 63
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 253
        dd 4
        dd 1
        dd 3
        dd 0
        db 8 dup 0
        dd 3874
        dd 26
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 250
        dd 4
        dd 1
        dd 3
        dd 0
        db 8 dup 0
        dd 3874
        dd 251
        dd 4
        dd 1
        dd 3
        dd 0
        db 8 dup 0
        dd 3874
        dd 314
        dd 4
        dd 2
        dd 2
        dd 8
        db 8 dup 0
        dd 3938
        dd 314
        dd 4
        dd 2
        dd 2
        dd 16
        db 8 dup 0
        dd 3938
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 38
        dd 25
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 21
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 22
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 311
        dd 4
        dd 2
        dd 2
        dd 8
        db 8 dup 0
        dd 3938
        dd 311
        dd 4
        dd 2
        dd 2
        dd 16
        db 8 dup 0
        dd 3938
        dd 541
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3842
        dd 541
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 57
        dd 73
        dd 0
        dd 74
        dd 0
        dd 5
        dd 8
        dd 3330
        dd 297
        dd 3
        dd 0
        dd 4
        dd 6
        db 8 dup 0
        dd 3362
        dd 354
        dd 76
        dd 0
        dd 2
        dd 16
        dd 5
        dd 8
        dd 3874
        dd 353
        dd 4
        dd 32
        dd 81
        dd 0
        dd 5
        dd 8
        dd 3874
        dd 488
        dd 73
        dd 0
        dd 74
        dd 0
        dd 5
        dd 8
        dd 3330
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 39
        dd 23
        dd 38
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 546
        dd 23
        dd 39
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 546
        dd 23
        dd 40
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 546
        dd 23
        dd 41
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 546
        dd 23
        dd 42
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 546
        dd 23
        dd 43
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 546
        dd 23
        dd 44
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 546
        dd 23
        dd 45
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 546
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 388
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 389
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 390
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 337
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 363
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 360
        dd 4
        dd 32
        dd 81
        dd 0
        db 8 dup 0
        dd 770
        dd 398
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 399
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 359
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 342
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 340
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 341
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 357
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 343
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 345
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 386
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 387
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 346
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 361
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 362
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 300
        dd 3
        dd 0
        dd 76
        dd 0
        db 8 dup 0
        dd 0
        dd 396
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 397
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 358
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 371
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 338
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 339
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 356
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 438
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 383
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 384
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 385
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 364
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 355
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 377
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 269
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 392
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 393
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 394
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 395
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 335
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 336
        dd 76
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_00__reg:
        dd 490
        dd 2
        dd 2
        db 8 dup 0
        db 8 dup 0
        dd 3842
        dd 506
        dd 2
        dd 2
        db 8 dup 0
        db 8 dup 0
        dd 3842
        dd 257
        dd 2
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 268
        dd 2
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 525
        dd 2
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 526
        dd 2
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg:
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 3
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 8
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 10
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 11
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 21
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 22
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 23
        align 16
itab__0f__op_01__reg__op_00__mod:
        dd 484
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 552
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 4
        align 16
itab__0f__op_01__reg__op_00__mod__op_01__rm:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 5
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 6
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 7
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_00__mod__op_01__rm__op_01__vendor:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 527
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_00__mod__op_01__rm__op_03__vendor:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 532
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_00__mod__op_01__rm__op_04__vendor:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 533
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_01__mod:
        dd 489
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 552
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 9
        align 16
itab__0f__op_01__reg__op_01__mod__op_01__rm:
        dd 279
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 320
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_02__mod:
        dd 256
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_03__mod:
        dd 252
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 552
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 12
        align 16
itab__0f__op_01__reg__op_03__mod__op_01__rm:
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 13
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 14
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 15
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 17
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 18
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 19
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 20
        align 16
itab__0f__op_01__reg__op_03__mod__op_01__rm__op_00__vendor:
        dd 534
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_03__mod__op_01__rm__op_01__vendor:
        dd 535
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_03__mod__op_01__rm__op_02__vendor:
        dd 536
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_03__mod__op_01__rm__op_03__vendor:
        dd 537
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_03__mod__op_01__rm__op_04__vendor:
        dd 498
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_03__mod__op_01__rm__op_05__vendor:
        dd 35
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_03__mod__op_01__rm__op_06__vendor:
        dd 500
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_03__mod__op_01__rm__op_07__vendor:
        dd 219
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_04__mod:
        dd 491
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_06__mod:
        dd 258
        dd 2
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_07__mod:
        dd 218
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 552
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 24
        align 16
itab__0f__op_01__reg__op_07__mod__op_01__rm:
        dd 512
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 25
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_01__reg__op_07__mod__op_01__rm__op_01__vendor:
        dd 448
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_0d__reg:
        dd 372
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 372
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 372
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 372
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 372
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 372
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 372
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 372
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        align 16
itab__0f__op_18__reg:
        dd 373
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 374
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 375
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 376
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_71__reg:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 388
        dd 81
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 386
        dd 81
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 383
        dd 81
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_72__reg:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 389
        dd 81
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 387
        dd 81
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 384
        dd 81
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_73__reg:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 390
        dd 81
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 385
        dd 81
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_ae__reg:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 246
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 501
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 32
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 34
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 36
        align 16
itab__0f__op_ae__reg__op_05__mod:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 552
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 33
        align 16
itab__0f__op_ae__reg__op_05__mod__op_01__rm:
        dd 255
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 255
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 255
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 255
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 255
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 255
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 255
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 255
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_ae__reg__op_06__mod:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 552
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 35
        align 16
itab__0f__op_ae__reg__op_06__mod__op_01__rm:
        dd 274
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 274
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 274
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 274
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 274
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 274
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 274
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 274
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_ae__reg__op_07__mod:
        dd 34
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 552
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 37
        align 16
itab__0f__op_ae__reg__op_07__mod__op_01__rm:
        dd 483
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 483
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 483
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 483
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 483
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 483
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 483
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 483
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__0f__op_ba__reg:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 24
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 27
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 26
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 25
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        align 16
itab__0f__op_c7__reg:
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 40
        dd 64
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 41
        align 16
itab__0f__op_c7__reg__op_00__vendor:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 530
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3330
        align 16
itab__0f__op_c7__reg__op_07__vendor:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 531
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3330
        align 16
itab__0f__op_d9__mod:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 554
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 43
        align 16
itab__0f__op_d9__mod__op_01__x87:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 104
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 103
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte:
        dd 6
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3330
        dd 6
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 6
        dd 4
        dd 8
        dd 2
        dd 8
        db 8 dup 0
        dd 3330
        dd 6
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 6
        dd 6
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 6
        dd 30
        dd 0
        dd 5
        dd 1
        db 8 dup 0
        dd 544
        dd 432
        dd 54
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 365
        dd 54
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 324
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3330
        dd 324
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 324
        dd 4
        dd 8
        dd 2
        dd 8
        db 8 dup 0
        dd 3330
        dd 324
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 324
        dd 6
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 324
        dd 30
        dd 0
        dd 5
        dd 1
        db 8 dup 0
        dd 544
        dd 432
        dd 55
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 5
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3330
        dd 5
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 5
        dd 4
        dd 8
        dd 2
        dd 8
        db 8 dup 0
        dd 3330
        dd 5
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 5
        dd 6
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 5
        dd 30
        dd 0
        dd 5
        dd 1
        db 8 dup 0
        dd 544
        dd 432
        dd 56
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 365
        dd 56
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 462
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3330
        dd 462
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 462
        dd 4
        dd 8
        dd 2
        dd 8
        db 8 dup 0
        dd 3330
        dd 462
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 462
        dd 6
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 462
        dd 30
        dd 0
        dd 5
        dd 1
        db 8 dup 0
        dd 544
        dd 432
        dd 57
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 365
        dd 57
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 13
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3330
        dd 13
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 13
        dd 4
        dd 8
        dd 2
        dd 8
        db 8 dup 0
        dd 3330
        dd 13
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 13
        dd 6
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 13
        dd 30
        dd 0
        dd 5
        dd 1
        db 8 dup 0
        dd 544
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 93
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 507
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3330
        dd 507
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 507
        dd 4
        dd 8
        dd 2
        dd 8
        db 8 dup 0
        dd 3330
        dd 507
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 507
        dd 6
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 507
        dd 30
        dd 0
        dd 5
        dd 1
        db 8 dup 0
        dd 544
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 94
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 544
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3330
        dd 544
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 544
        dd 4
        dd 8
        dd 2
        dd 8
        db 8 dup 0
        dd 3330
        dd 544
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 544
        dd 6
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 544
        dd 30
        dd 0
        dd 5
        dd 1
        db 8 dup 0
        dd 544
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 1
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 55
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3330
        dd 55
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 55
        dd 4
        dd 8
        dd 2
        dd 8
        db 8 dup 0
        dd 3330
        dd 55
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 55
        dd 6
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 55
        dd 30
        dd 0
        dd 5
        dd 1
        db 8 dup 0
        dd 544
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 4
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 209
        dd 46
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 209
        dd 47
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 209
        dd 48
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 209
        dd 49
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 209
        dd 50
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 209
        dd 51
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 209
        dd 52
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 209
        dd 53
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 95
        dd 46
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 95
        dd 47
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 95
        dd 48
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 95
        dd 49
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 95
        dd 50
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 95
        dd 51
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 95
        dd 52
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 95
        dd 53
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 432
        dd 38
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 432
        dd 39
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 432
        dd 40
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 432
        dd 41
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 432
        dd 42
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 432
        dd 43
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 432
        dd 44
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 432
        dd 45
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 365
        dd 38
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 365
        dd 39
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 365
        dd 40
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 365
        dd 41
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 365
        dd 42
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 365
        dd 43
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 365
        dd 44
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 365
        dd 45
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 646
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 45
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 46
        dd 20
        dd 4
        dd 2
        dd 3
        dd 0
        db 8 dup 0
        dd 1552
        dd 555
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 47
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 432
        dd 5
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 513
        dd 208
        dd 4
        dd 2
        dd 2
        dd 2
        dd 5
        dd 1
        dd 3874
        dd 432
        dd 5
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 208
        dd 4
        dd 2
        dd 2
        dd 2
        dd 5
        dd 8
        dd 3874
        dd 210
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 48
        dd 328
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 49
        dd 223
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 224
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 225
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 226
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 227
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 228
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 229
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 230
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 231
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 232
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 233
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 234
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 235
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 236
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 237
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 238
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 50
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 51
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 52
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 53
        dd 517
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3330
        dd 517
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 542
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3330
        dd 542
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 280
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3330
        dd 280
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 280
        dd 4
        dd 8
        dd 2
        dd 8
        db 8 dup 0
        dd 3330
        dd 280
        dd 4
        dd 2
        dd 2
        dd 2
        db 8 dup 0
        dd 3874
        dd 280
        dd 2
        dd 2
        dd 69
        dd 0
        db 8 dup 0
        dd 3842
        dd 248
        dd 4
        dd 2
        dd 3
        dd 0
        db 8 dup 0
        dd 3874
        dd 280
        dd 69
        dd 0
        dd 2
        dd 2
        db 8 dup 0
        dd 3842
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 54
        dd 542
        dd 38
        dd 0
        dd 30
        dd 0
        db 8 dup 0
        dd 546
        dd 542
        dd 39
        dd 0
        dd 30
        dd 0
        db 8 dup 0
        dd 546
        dd 542
        dd 40
        dd 0
        dd 30
        dd 0
        db 8 dup 0
        dd 546
        dd 542
        dd 41
        dd 0
        dd 30
        dd 0
        db 8 dup 0
        dd 546
        dd 542
        dd 42
        dd 0
        dd 30
        dd 0
        db 8 dup 0
        dd 546
        dd 542
        dd 43
        dd 0
        dd 30
        dd 0
        db 8 dup 0
        dd 546
        dd 542
        dd 44
        dd 0
        dd 30
        dd 0
        db 8 dup 0
        dd 546
        dd 542
        dd 45
        dd 0
        dd 30
        dd 0
        db 8 dup 0
        dd 546
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 55
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 56
        dd 28
        dd 1
        dd 3
        db 8 dup 0
        db 8 dup 0
        dd 528
        dd 538
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 555
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 57
        dd 555
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 60
        dd 456
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 243
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 280
        dd 6
        dd 0
        dd 70
        dd 8
        db 8 dup 0
        dd 0
        dd 280
        dd 30
        dd 0
        dd 70
        dd 2
        db 8 dup 0
        dd 1568
        dd 280
        dd 70
        dd 8
        dd 6
        dd 0
        db 8 dup 0
        dd 0
        dd 280
        dd 70
        dd 2
        dd 30
        dd 0
        db 8 dup 0
        dd 1568
        dd 304
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 4096
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 63
        dd 58
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 64
        dd 517
        dd 6
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 517
        dd 30
        dd 0
        dd 5
        dd 1
        db 8 dup 0
        dd 544
        dd 502
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 4096
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 65
        dd 260
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 4096
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 66
        dd 463
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 69
        dd 280
        dd 14
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 280
        dd 15
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 280
        dd 16
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 280
        dd 17
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 280
        dd 18
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 280
        dd 19
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 280
        dd 20
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 280
        dd 21
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 280
        dd 38
        dd 0
        dd 5
        dd 2
        db 8 dup 0
        dd 546
        dd 280
        dd 39
        dd 0
        dd 5
        dd 2
        db 8 dup 0
        dd 546
        dd 280
        dd 40
        dd 0
        dd 5
        dd 2
        db 8 dup 0
        dd 546
        dd 280
        dd 41
        dd 0
        dd 5
        dd 2
        db 8 dup 0
        dd 546
        dd 280
        dd 42
        dd 0
        dd 5
        dd 2
        db 8 dup 0
        dd 546
        dd 280
        dd 43
        dd 0
        dd 5
        dd 2
        db 8 dup 0
        dd 546
        dd 280
        dd 44
        dd 0
        dd 5
        dd 2
        db 8 dup 0
        dd 546
        dd 280
        dd 45
        dd 0
        dd 5
        dd 2
        db 8 dup 0
        dd 546
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 70
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 71
        dd 451
        dd 5
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 451
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 249
        dd 4
        dd 2
        dd 3
        dd 0
        db 8 dup 0
        dd 1552
        dd 247
        dd 4
        dd 2
        dd 3
        dd 0
        db 8 dup 0
        dd 1552
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 72
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 73
        dd 102
        dd 5
        dd 16
        dd 5
        dd 8
        db 8 dup 0
        dd 132
        dd 254
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 452
        dd 5
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 452
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 214
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 215
        dd 5
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 216
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 74
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 75
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 76
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 77
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 78
        dd 3
        dd 5
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 458
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 543
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 32
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 79
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 82
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 85
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 88
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 91
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 94
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 97
        dd 558
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 100
        dd 264
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 265
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 266
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 557
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 103
        dd 207
        dd 6
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 0
        dd 207
        dd 46
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 512
        dd 327
        dd 5
        dd 8
        dd 6
        dd 0
        db 8 dup 0
        dd 0
        dd 327
        dd 5
        dd 8
        dd 46
        dd 0
        db 8 dup 0
        dd 512
        dd 28
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 640
        dd 242
        dd 68
        dd 1
        db 8 dup 0
        db 8 dup 0
        dd 644
        dd 242
        dd 1
        dd 3
        db 8 dup 0
        db 8 dup 0
        dd 16
        dd 242
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 207
        dd 6
        dd 0
        dd 24
        dd 0
        db 8 dup 0
        dd 0
        dd 207
        dd 46
        dd 0
        dd 24
        dd 0
        db 8 dup 0
        dd 512
        dd 327
        dd 24
        dd 0
        dd 6
        dd 0
        db 8 dup 0
        dd 0
        dd 327
        dd 24
        dd 0
        dd 46
        dd 0
        db 8 dup 0
        dd 512
        dd 259
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 213
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 449
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 450
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 203
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 38
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 104
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 105
        dd 32
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 496
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 36
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 499
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 33
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 497
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 106
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 107
        align 16
itab__1byte__op_60__osize:
        dd 433
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 528
        dd 434
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 528
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_61__osize:
        dd 366
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 528
        dd 367
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 528
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_63__mode:
        dd 18
        dd 2
        dd 16
        dd 4
        dd 16
        db 8 dup 0
        dd 1040
        dd 18
        dd 2
        dd 16
        dd 4
        dd 16
        db 8 dup 0
        dd 1040
        dd 19
        dd 4
        dd 2
        dd 2
        dd 32
        db 8 dup 0
        dd 3938
        align 16
itab__1byte__op_6d__osize:
        dd 211
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 212
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_6f__osize:
        dd 329
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 330
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        dd 331
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 512
        align 16
itab__1byte__op_80__reg:
        dd 6
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3331
        dd 324
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3331
        dd 5
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3331
        dd 462
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3331
        dd 13
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3363
        dd 507
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3331
        dd 544
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3331
        dd 55
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3331
        align 16
itab__1byte__op_81__reg:
        dd 6
        dd 2
        dd 2
        dd 5
        dd 1
        db 8 dup 0
        dd 3875
        dd 324
        dd 2
        dd 2
        dd 5
        dd 1
        db 8 dup 0
        dd 3875
        dd 5
        dd 2
        dd 2
        dd 5
        dd 1
        db 8 dup 0
        dd 3875
        dd 462
        dd 2
        dd 2
        dd 5
        dd 1
        db 8 dup 0
        dd 3875
        dd 13
        dd 2
        dd 2
        dd 5
        dd 1
        db 8 dup 0
        dd 3875
        dd 507
        dd 2
        dd 2
        dd 5
        dd 1
        db 8 dup 0
        dd 3875
        dd 544
        dd 2
        dd 2
        dd 5
        dd 1
        db 8 dup 0
        dd 3875
        dd 55
        dd 2
        dd 2
        dd 5
        dd 1
        db 8 dup 0
        dd 3875
        align 16
itab__1byte__op_82__reg:
        dd 6
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3347
        dd 324
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3347
        dd 5
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3347
        dd 462
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3347
        dd 13
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3347
        dd 507
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3347
        dd 544
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3347
        dd 55
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3347
        align 16
itab__1byte__op_83__reg:
        dd 6
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 324
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 5
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 462
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 13
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 507
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 544
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 55
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        align 16
itab__1byte__op_8f__reg:
        dd 365
        dd 2
        dd 2
        db 8 dup 0
        db 8 dup 0
        dd 4007
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_98__osize:
        dd 29
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        dd 30
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        dd 31
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        align 16
itab__1byte__op_99__osize:
        dd 90
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        dd 91
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        dd 92
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        align 16
itab__1byte__op_9c__mode:
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 58
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 59
        dd 437
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 672
        align 16
itab__1byte__op_9c__mode__op_00__osize:
        dd 435
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 640
        dd 436
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 640
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_9c__mode__op_01__osize:
        dd 435
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 640
        dd 436
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 640
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_9d__mode:
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 61
        dd 556
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 62
        dd 370
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 644
        align 16
itab__1byte__op_9d__mode__op_00__osize:
        dd 368
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 644
        dd 369
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 644
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_9d__mode__op_01__osize:
        dd 368
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 644
        dd 369
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 644
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_a5__osize:
        dd 305
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 4640
        dd 306
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 4640
        dd 307
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 4640
        align 16
itab__1byte__op_a7__osize:
        dd 59
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        dd 60
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        dd 61
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        align 16
itab__1byte__op_ab__osize:
        dd 503
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 4640
        dd 504
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 4640
        dd 505
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 4640
        align 16
itab__1byte__op_ad__osize:
        dd 261
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 4640
        dd 262
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 4640
        dd 263
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 4640
        align 16
itab__1byte__op_ae__mod:
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 68
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_ae__mod__op_00__reg:
        dd 197
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 196
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3362
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_af__osize:
        dd 464
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        dd 465
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        dd 466
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        align 16
itab__1byte__op_c0__reg:
        dd 441
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3363
        dd 442
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3363
        dd 439
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3363
        dd 440
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3363
        dd 460
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3363
        dd 461
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3363
        dd 460
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3363
        dd 459
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3363
        align 16
itab__1byte__op_c1__reg:
        dd 441
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 442
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 439
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 440
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 460
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 461
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 460
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        dd 459
        dd 2
        dd 2
        dd 5
        dd 8
        db 8 dup 0
        dd 3875
        align 16
itab__1byte__op_c6__reg:
        dd 280
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3363
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_c7__reg:
        dd 280
        dd 2
        dd 2
        dd 5
        dd 1
        db 8 dup 0
        dd 3875
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_cf__osize:
        dd 220
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        dd 221
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        dd 222
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 544
        align 16
itab__1byte__op_d0__reg:
        dd 441
        dd 2
        dd 8
        dd 71
        dd 0
        db 8 dup 0
        dd 3363
        dd 442
        dd 2
        dd 8
        dd 71
        dd 0
        db 8 dup 0
        dd 3363
        dd 439
        dd 2
        dd 8
        dd 71
        dd 0
        db 8 dup 0
        dd 3363
        dd 440
        dd 2
        dd 8
        dd 71
        dd 0
        db 8 dup 0
        dd 3363
        dd 460
        dd 2
        dd 8
        dd 71
        dd 0
        db 8 dup 0
        dd 3363
        dd 461
        dd 2
        dd 8
        dd 71
        dd 0
        db 8 dup 0
        dd 3363
        dd 460
        dd 2
        dd 8
        dd 71
        dd 0
        db 8 dup 0
        dd 3363
        dd 459
        dd 2
        dd 8
        dd 71
        dd 0
        db 8 dup 0
        dd 3363
        align 16
itab__1byte__op_d1__reg:
        dd 441
        dd 2
        dd 2
        dd 71
        dd 0
        db 8 dup 0
        dd 3875
        dd 442
        dd 2
        dd 2
        dd 71
        dd 0
        db 8 dup 0
        dd 3875
        dd 439
        dd 2
        dd 2
        dd 71
        dd 0
        db 8 dup 0
        dd 3875
        dd 440
        dd 2
        dd 2
        dd 71
        dd 0
        db 8 dup 0
        dd 3875
        dd 460
        dd 2
        dd 2
        dd 71
        dd 0
        db 8 dup 0
        dd 3875
        dd 461
        dd 2
        dd 2
        dd 71
        dd 0
        db 8 dup 0
        dd 3875
        dd 460
        dd 2
        dd 2
        dd 71
        dd 0
        db 8 dup 0
        dd 3875
        dd 459
        dd 2
        dd 2
        dd 71
        dd 0
        db 8 dup 0
        dd 3875
        align 16
itab__1byte__op_d2__reg:
        dd 441
        dd 2
        dd 8
        dd 7
        dd 0
        db 8 dup 0
        dd 3363
        dd 442
        dd 2
        dd 8
        dd 7
        dd 0
        db 8 dup 0
        dd 3363
        dd 439
        dd 2
        dd 8
        dd 7
        dd 0
        db 8 dup 0
        dd 3363
        dd 440
        dd 2
        dd 8
        dd 7
        dd 0
        db 8 dup 0
        dd 3363
        dd 460
        dd 2
        dd 8
        dd 7
        dd 0
        db 8 dup 0
        dd 3330
        dd 461
        dd 2
        dd 8
        dd 7
        dd 0
        db 8 dup 0
        dd 3362
        dd 460
        dd 2
        dd 8
        dd 7
        dd 0
        db 8 dup 0
        dd 3362
        dd 459
        dd 2
        dd 8
        dd 7
        dd 0
        db 8 dup 0
        dd 3362
        align 16
itab__1byte__op_d3__reg:
        dd 441
        dd 2
        dd 2
        dd 7
        dd 0
        db 8 dup 0
        dd 3875
        dd 442
        dd 2
        dd 2
        dd 7
        dd 0
        db 8 dup 0
        dd 3875
        dd 439
        dd 2
        dd 2
        dd 7
        dd 0
        db 8 dup 0
        dd 3875
        dd 440
        dd 2
        dd 2
        dd 7
        dd 0
        db 8 dup 0
        dd 3875
        dd 460
        dd 2
        dd 2
        dd 7
        dd 0
        db 8 dup 0
        dd 3875
        dd 461
        dd 2
        dd 2
        dd 7
        dd 0
        db 8 dup 0
        dd 3875
        dd 460
        dd 2
        dd 2
        dd 7
        dd 0
        db 8 dup 0
        dd 3875
        dd 459
        dd 2
        dd 2
        dd 7
        dd 0
        db 8 dup 0
        dd 3875
        align 16
itab__1byte__op_d8__mod:
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 80
        dd 554
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 81
        align 16
itab__1byte__op_d8__mod__op_00__reg:
        dd 105
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 161
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 120
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 126
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 184
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 186
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 131
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 133
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        align 16
itab__1byte__op_d8__mod__op_01__x87:
        dd 105
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 105
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 105
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 105
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 105
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 105
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 105
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 105
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 120
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 120
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 120
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 120
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 120
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 120
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 120
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 120
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 126
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 126
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 126
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 126
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 126
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 126
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 126
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 126
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_d9__mod:
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 83
        dd 554
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 84
        align 16
itab__1byte__op_d9__mod__op_00__reg:
        dd 151
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 180
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 176
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 160
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 159
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 182
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 181
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        align 16
itab__1byte__op_d9__mod__op_01__x87:
        dd 151
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 151
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 151
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 151
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 151
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 151
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 151
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 151
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 193
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 193
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 193
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 193
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 193
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 193
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 193
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 193
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 164
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 177
        dd 60
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 177
        dd 61
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 177
        dd 62
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 177
        dd 63
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 177
        dd 64
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 177
        dd 65
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 177
        dd 66
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 177
        dd 67
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 109
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 188
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 192
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 152
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 153
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 154
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 155
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 156
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 157
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 158
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 199
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 168
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 165
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 198
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 167
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 130
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 141
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 166
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 200
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 175
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 174
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 169
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 172
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 173
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 129
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_da__mod:
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 86
        dd 554
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 87
        align 16
itab__1byte__op_da__mod__op_00__reg:
        dd 143
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 163
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 138
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 139
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 146
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 147
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 145
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 144
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        align 16
itab__1byte__op_da__mod__op_01__x87:
        dd 111
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 111
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 111
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 111
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 111
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 111
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 111
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 111
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 112
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 112
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 112
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 112
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 112
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 112
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 112
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 112
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 113
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 113
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 113
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 113
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 113
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 113
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 113
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 113
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 114
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 114
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 114
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 114
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 114
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 114
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 114
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 114
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 191
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_db__mod:
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 89
        dd 554
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 90
        align 16
itab__1byte__op_db__mod__op_00__reg:
        dd 140
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 150
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 148
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 149
        dd 3
        dd 32
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 151
        dd 3
        dd 80
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 176
        dd 3
        dd 80
        db 8 dup 0
        db 8 dup 0
        dd 3331
        align 16
itab__1byte__op_db__mod__op_01__x87:
        dd 115
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 115
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 115
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 115
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 115
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 115
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 115
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 115
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 116
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 116
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 116
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 116
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 116
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 116
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 116
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 116
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 117
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 117
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 117
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 117
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 117
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 117
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 117
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 117
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 118
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 118
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 118
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 118
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 118
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 118
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 118
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 118
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 110
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 142
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 119
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 119
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 119
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 119
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 119
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 119
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 119
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 119
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 123
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 123
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 123
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 123
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 123
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 123
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 123
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 123
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_dc__mod:
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 92
        dd 554
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 93
        align 16
itab__1byte__op_dc__mod__op_00__reg:
        dd 105
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 161
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 120
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 126
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 184
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 186
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 131
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 133
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3331
        align 16
itab__1byte__op_dc__mod__op_01__x87:
        dd 105
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 105
        dd 61
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 105
        dd 62
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 105
        dd 63
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 105
        dd 64
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 105
        dd 65
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 105
        dd 66
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 105
        dd 67
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 61
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 62
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 63
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 64
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 65
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 66
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 161
        dd 67
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 121
        dd 60
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 121
        dd 61
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 121
        dd 62
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 121
        dd 63
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 121
        dd 64
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 121
        dd 65
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 121
        dd 66
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 121
        dd 67
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 122
        dd 60
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 122
        dd 61
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 122
        dd 62
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 122
        dd 63
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 122
        dd 64
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 122
        dd 65
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 122
        dd 66
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 122
        dd 67
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 186
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 61
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 62
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 63
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 64
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 65
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 66
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 186
        dd 67
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 61
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 62
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 63
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 64
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 65
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 66
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 184
        dd 67
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 61
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 62
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 63
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 64
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 65
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 66
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 133
        dd 67
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 61
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 62
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 63
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 64
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 65
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 66
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 131
        dd 67
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_dd__mod:
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 95
        dd 554
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 96
        align 16
itab__1byte__op_dd__mod__op_00__reg:
        dd 151
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 150
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 180
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 176
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 170
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 171
        dd 3
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 183
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        align 16
itab__1byte__op_dd__mod__op_01__x87:
        dd 136
        dd 60
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 136
        dd 61
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 136
        dd 62
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 136
        dd 63
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 136
        dd 64
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 136
        dd 65
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 136
        dd 66
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 136
        dd 67
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 194
        dd 60
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 194
        dd 61
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 194
        dd 62
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 194
        dd 63
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 194
        dd 64
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 194
        dd 65
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 194
        dd 66
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 194
        dd 67
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 180
        dd 60
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 180
        dd 61
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 180
        dd 62
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 180
        dd 63
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 180
        dd 64
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 180
        dd 65
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 180
        dd 66
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 180
        dd 67
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 176
        dd 60
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 176
        dd 61
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 176
        dd 62
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 176
        dd 63
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 176
        dd 64
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 176
        dd 65
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 176
        dd 66
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 176
        dd 67
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 189
        dd 60
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 189
        dd 61
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 189
        dd 62
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 189
        dd 63
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 189
        dd 64
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 189
        dd 65
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 189
        dd 66
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 189
        dd 67
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 190
        dd 60
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 190
        dd 61
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 190
        dd 62
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 190
        dd 63
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 190
        dd 64
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 190
        dd 65
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 190
        dd 66
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 190
        dd 67
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_de__mod:
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 98
        dd 554
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 99
        align 16
itab__1byte__op_de__mod__op_00__reg:
        dd 143
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 163
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 138
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 139
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 146
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 147
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 145
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 144
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        align 16
itab__1byte__op_de__mod__op_01__x87:
        dd 106
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 106
        dd 61
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 106
        dd 62
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 106
        dd 63
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 106
        dd 64
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 106
        dd 65
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 106
        dd 66
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 106
        dd 67
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 162
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 162
        dd 61
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 162
        dd 62
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 162
        dd 63
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 162
        dd 64
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 162
        dd 65
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 162
        dd 66
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 162
        dd 67
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 127
        dd 60
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 127
        dd 61
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 127
        dd 62
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 127
        dd 63
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 127
        dd 64
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 127
        dd 65
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 127
        dd 66
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 127
        dd 67
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 128
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 187
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 187
        dd 61
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 187
        dd 62
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 187
        dd 63
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 187
        dd 64
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 187
        dd 65
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 187
        dd 66
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 187
        dd 67
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 185
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 185
        dd 61
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 185
        dd 62
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 185
        dd 63
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 185
        dd 64
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 185
        dd 65
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 185
        dd 66
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 185
        dd 67
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 134
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 134
        dd 61
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 134
        dd 62
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 134
        dd 63
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 134
        dd 64
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 134
        dd 65
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 134
        dd 66
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 134
        dd 67
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 132
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 132
        dd 61
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 132
        dd 62
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 132
        dd 63
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 132
        dd 64
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 132
        dd 65
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 132
        dd 66
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 132
        dd 67
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_df__mod:
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 101
        dd 554
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 102
        align 16
itab__1byte__op_df__mod__op_00__reg:
        dd 140
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 150
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 148
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 149
        dd 3
        dd 16
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 107
        dd 3
        dd 80
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 140
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3331
        dd 108
        dd 3
        dd 80
        db 8 dup 0
        db 8 dup 0
        dd 3330
        dd 149
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3331
        align 16
itab__1byte__op_df__mod__op_01__x87:
        dd 137
        dd 60
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 137
        dd 61
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 137
        dd 62
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 137
        dd 63
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 137
        dd 64
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 137
        dd 65
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 137
        dd 66
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 137
        dd 67
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 195
        dd 60
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 195
        dd 61
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 195
        dd 62
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 195
        dd 63
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 195
        dd 64
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 195
        dd 65
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 195
        dd 66
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 195
        dd 67
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 178
        dd 60
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 178
        dd 61
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 178
        dd 62
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 178
        dd 63
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 178
        dd 64
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 178
        dd 65
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 178
        dd 66
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 178
        dd 67
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 179
        dd 60
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 179
        dd 61
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 179
        dd 62
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 179
        dd 63
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 179
        dd 64
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 179
        dd 65
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 179
        dd 66
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 179
        dd 67
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 183
        dd 22
        dd 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 124
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 124
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 124
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 124
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 124
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 124
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 124
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 124
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 125
        dd 60
        dd 0
        dd 60
        dd 0
        db 8 dup 0
        dd 0
        dd 125
        dd 60
        dd 0
        dd 61
        dd 0
        db 8 dup 0
        dd 0
        dd 125
        dd 60
        dd 0
        dd 62
        dd 0
        db 8 dup 0
        dd 0
        dd 125
        dd 60
        dd 0
        dd 63
        dd 0
        db 8 dup 0
        dd 0
        dd 125
        dd 60
        dd 0
        dd 64
        dd 0
        db 8 dup 0
        dd 0
        dd 125
        dd 60
        dd 0
        dd 65
        dd 0
        db 8 dup 0
        dd 0
        dd 125
        dd 60
        dd 0
        dd 66
        dd 0
        db 8 dup 0
        dd 0
        dd 125
        dd 60
        dd 0
        dd 67
        dd 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_e3__asize:
        dd 239
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 1024
        dd 240
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 1024
        dd 241
        dd 68
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 1024
        align 16
itab__1byte__op_f6__reg:
        dd 517
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3363
        dd 517
        dd 2
        dd 8
        dd 5
        dd 8
        db 8 dup 0
        dd 3363
        dd 323
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3363
        dd 321
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3363
        dd 315
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3363
        dd 208
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3363
        dd 96
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3363
        dd 206
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3363
        align 16
itab__1byte__op_f7__reg:
        dd 517
        dd 2
        dd 2
        dd 5
        dd 1
        db 8 dup 0
        dd 3875
        dd 517
        dd 2
        dd 2
        dd 5
        dd 1
        db 8 dup 0
        dd 3875
        dd 323
        dd 2
        dd 2
        db 8 dup 0
        db 8 dup 0
        dd 3875
        dd 321
        dd 2
        dd 2
        db 8 dup 0
        db 8 dup 0
        dd 3875
        dd 315
        dd 2
        dd 2
        db 8 dup 0
        db 8 dup 0
        dd 3875
        dd 208
        dd 2
        dd 2
        db 8 dup 0
        db 8 dup 0
        dd 3875
        dd 96
        dd 2
        dd 2
        db 8 dup 0
        db 8 dup 0
        dd 3875
        dd 206
        dd 2
        dd 2
        db 8 dup 0
        db 8 dup 0
        dd 3875
        align 16
itab__1byte__op_fe__reg:
        dd 209
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3363
        dd 95
        dd 2
        dd 8
        db 8 dup 0
        db 8 dup 0
        dd 3363
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__1byte__op_ff__reg:
        dd 209
        dd 2
        dd 2
        db 8 dup 0
        db 8 dup 0
        dd 3875
        dd 95
        dd 2
        dd 2
        db 8 dup 0
        db 8 dup 0
        dd 3875
        dd 28
        dd 2
        dd 2
        db 8 dup 0
        db 8 dup 0
        dd 4003
        dd 28
        dd 2
        dd 3
        db 8 dup 0
        db 8 dup 0
        dd 3875
        dd 242
        dd 2
        dd 2
        db 8 dup 0
        db 8 dup 0
        dd 4007
        dd 242
        dd 2
        dd 3
        db 8 dup 0
        db 8 dup 0
        dd 3875
        dd 432
        dd 2
        dd 2
        db 8 dup 0
        db 8 dup 0
        dd 4003
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__3dnow:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__pfx_sse66__0f:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 312
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 312
        dd 74
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 291
        dd 73
        dd 0
        dd 3
        dd 0
        db 8 dup 0
        dd 3330
        dd 291
        dd 3
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 524
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 521
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 288
        dd 73
        dd 0
        dd 3
        dd 0
        db 8 dup 0
        dd 3330
        dd 288
        dd 3
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 281
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 281
        dd 74
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 74
        dd 73
        dd 0
        dd 75
        dd 0
        db 8 dup 0
        dd 3330
        dd 298
        dd 3
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 83
        dd 76
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 71
        dd 76
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 518
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 65
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 294
        dd 4
        dd 32
        dd 80
        dd 0
        db 8 dup 0
        dd 770
        dd 493
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 14
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 16
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 325
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 545
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 7
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 316
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 72
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 75
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 508
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 275
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 97
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 270
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 404
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 405
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 406
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 332
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 350
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 351
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 352
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 334
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 400
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 401
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 402
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 333
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 407
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 403
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 283
        dd 73
        dd 0
        dd 2
        dd 6
        db 8 dup 0
        dd 3426
        dd 302
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 378
        dd 73
        dd 0
        dd 74
        dd 0
        dd 5
        dd 8
        dd 3330
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 110
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 111
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 112
        dd 347
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 348
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 349
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 201
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 204
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 283
        dd 2
        dd 6
        dd 73
        dd 0
        db 8 dup 0
        dd 3363
        dd 285
        dd 74
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 541
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3362
        dd 541
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3874
        dd 56
        dd 73
        dd 0
        dd 74
        dd 0
        dd 5
        dd 8
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 354
        dd 73
        dd 0
        dd 2
        dd 16
        dd 5
        dd 8
        dd 3362
        dd 353
        dd 4
        dd 32
        dd 80
        dd 0
        dd 5
        dd 8
        dd 1282
        dd 487
        dd 73
        dd 0
        dd 74
        dd 0
        dd 5
        dd 8
        dd 3330
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 113
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 11
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 388
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 389
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 390
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 337
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 363
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 301
        dd 74
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 360
        dd 4
        dd 32
        dd 80
        dd 0
        db 8 dup 0
        dd 258
        dd 398
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 399
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 359
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 342
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 398
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 400
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 357
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 343
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 345
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 386
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 387
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 346
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 361
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 362
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 84
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 0
        dd 296
        dd 3
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 396
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 397
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 358
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 371
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 338
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 339
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 356
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 438
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 383
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 384
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 385
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 364
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 355
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 377
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 269
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 392
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 393
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 394
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 395
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 335
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 336
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__pfx_sse66__0f__op_71__reg:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 388
        dd 80
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 386
        dd 80
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 383
        dd 80
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__pfx_sse66__0f__op_72__reg:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 389
        dd 80
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 387
        dd 80
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 384
        dd 80
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__pfx_sse66__0f__op_73__reg:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 390
        dd 80
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 391
        dd 80
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 385
        dd 80
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        dd 382
        dd 80
        dd 0
        dd 5
        dd 8
        db 8 dup 0
        dd 2
        align 16
itab__pfx_sse66__0f__op_c7__reg:
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 114
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__pfx_sse66__0f__op_c7__reg__op_00__vendor:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 528
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3330
        align 16
itab__pfx_ssef2__0f:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 306
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 306
        dd 74
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 284
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 88
        dd 73
        dd 0
        dd 2
        dd 6
        db 8 dup 0
        dd 3426
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 87
        dd 4
        dd 6
        dd 74
        dd 0
        db 8 dup 0
        dd 3331
        dd 78
        dd 4
        dd 6
        dd 74
        dd 0
        db 8 dup 0
        dd 3331
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 494
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 9
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 318
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 79
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 510
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 277
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 99
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 272
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 380
        dd 73
        dd 0
        dd 74
        dd 0
        dd 5
        dd 8
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 202
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 205
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 541
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3362
        dd 541
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3842
        dd 60
        dd 73
        dd 0
        dd 74
        dd 0
        dd 5
        dd 8
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 12
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 287
        dd 76
        dd 0
        dd 80
        dd 0
        db 8 dup 0
        dd 1026
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 70
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 245
        dd 73
        dd 0
        dd 3
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__pfx_ssef3__0f:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 310
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 310
        dd 74
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 308
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 309
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 80
        dd 73
        dd 0
        dd 2
        dd 6
        db 8 dup 0
        dd 3394
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 89
        dd 4
        dd 6
        dd 74
        dd 0
        db 8 dup 0
        dd 3331
        dd 81
        dd 4
        dd 6
        dd 74
        dd 0
        db 8 dup 0
        dd 3331
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 495
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 455
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 444
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 10
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 319
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 82
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 85
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 511
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 278
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 100
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 273
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 286
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 379
        dd 73
        dd 0
        dd 74
        dd 0
        dd 5
        dd 8
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 301
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 286
        dd 74
        dd 0
        dd 73
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 541
        dd 2
        dd 8
        dd 4
        dd 8
        db 8 dup 0
        dd 3362
        dd 541
        dd 2
        dd 2
        dd 4
        dd 2
        db 8 dup 0
        dd 3362
        dd 62
        dd 73
        dd 0
        dd 74
        dd 0
        dd 5
        dd 8
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 551
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 117
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 303
        dd 73
        dd 0
        dd 81
        dd 0
        db 8 dup 0
        dd 1024
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 68
        dd 73
        dd 0
        dd 74
        dd 0
        db 8 dup 0
        dd 3330
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 16
itab__pfx_ssef3__0f__op_c7__reg:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 553
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 118
        align 16
itab__pfx_ssef3__0f__op_c7__reg__op_07__vendor:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        dd 529
        dd 3
        dd 64
        db 8 dup 0
        db 8 dup 0
        dd 3330
        align 16
ud_itab_list:
        dq itab__0f
        dq itab__0f__op_00__reg
        dq itab__0f__op_01__reg
        dq itab__0f__op_01__reg__op_00__mod
        dq itab__0f__op_01__reg__op_00__mod__op_01__rm
        dq itab__0f__op_01__reg__op_00__mod__op_01__rm__op_01__vendor
        dq itab__0f__op_01__reg__op_00__mod__op_01__rm__op_03__vendor
        dq itab__0f__op_01__reg__op_00__mod__op_01__rm__op_04__vendor
        dq itab__0f__op_01__reg__op_01__mod
        dq itab__0f__op_01__reg__op_01__mod__op_01__rm
        dq itab__0f__op_01__reg__op_02__mod
        dq itab__0f__op_01__reg__op_03__mod
        dq itab__0f__op_01__reg__op_03__mod__op_01__rm
        dq itab__0f__op_01__reg__op_03__mod__op_01__rm__op_00__vendor
        dq itab__0f__op_01__reg__op_03__mod__op_01__rm__op_01__vendor
        dq itab__0f__op_01__reg__op_03__mod__op_01__rm__op_02__vendor
        dq itab__0f__op_01__reg__op_03__mod__op_01__rm__op_03__vendor
        dq itab__0f__op_01__reg__op_03__mod__op_01__rm__op_04__vendor
        dq itab__0f__op_01__reg__op_03__mod__op_01__rm__op_05__vendor
        dq itab__0f__op_01__reg__op_03__mod__op_01__rm__op_06__vendor
        dq itab__0f__op_01__reg__op_03__mod__op_01__rm__op_07__vendor
        dq itab__0f__op_01__reg__op_04__mod
        dq itab__0f__op_01__reg__op_06__mod
        dq itab__0f__op_01__reg__op_07__mod
        dq itab__0f__op_01__reg__op_07__mod__op_01__rm
        dq itab__0f__op_01__reg__op_07__mod__op_01__rm__op_01__vendor
        dq itab__0f__op_0d__reg
        dq itab__0f__op_18__reg
        dq itab__0f__op_71__reg
        dq itab__0f__op_72__reg
        dq itab__0f__op_73__reg
        dq itab__0f__op_ae__reg
        dq itab__0f__op_ae__reg__op_05__mod
        dq itab__0f__op_ae__reg__op_05__mod__op_01__rm
        dq itab__0f__op_ae__reg__op_06__mod
        dq itab__0f__op_ae__reg__op_06__mod__op_01__rm
        dq itab__0f__op_ae__reg__op_07__mod
        dq itab__0f__op_ae__reg__op_07__mod__op_01__rm
        dq itab__0f__op_ba__reg
        dq itab__0f__op_c7__reg
        dq itab__0f__op_c7__reg__op_00__vendor
        dq itab__0f__op_c7__reg__op_07__vendor
        dq itab__0f__op_d9__mod
        dq itab__0f__op_d9__mod__op_01__x87
        dq itab__1byte
        dq itab__1byte__op_60__osize
        dq itab__1byte__op_61__osize
        dq itab__1byte__op_63__mode
        dq itab__1byte__op_6d__osize
        dq itab__1byte__op_6f__osize
        dq itab__1byte__op_80__reg
        dq itab__1byte__op_81__reg
        dq itab__1byte__op_82__reg
        dq itab__1byte__op_83__reg
        dq itab__1byte__op_8f__reg
        dq itab__1byte__op_98__osize
        dq itab__1byte__op_99__osize
        dq itab__1byte__op_9c__mode
        dq itab__1byte__op_9c__mode__op_00__osize
        dq itab__1byte__op_9c__mode__op_01__osize
        dq itab__1byte__op_9d__mode
        dq itab__1byte__op_9d__mode__op_00__osize
        dq itab__1byte__op_9d__mode__op_01__osize
        dq itab__1byte__op_a5__osize
        dq itab__1byte__op_a7__osize
        dq itab__1byte__op_ab__osize
        dq itab__1byte__op_ad__osize
        dq itab__1byte__op_ae__mod
        dq itab__1byte__op_ae__mod__op_00__reg
        dq itab__1byte__op_af__osize
        dq itab__1byte__op_c0__reg
        dq itab__1byte__op_c1__reg
        dq itab__1byte__op_c6__reg
        dq itab__1byte__op_c7__reg
        dq itab__1byte__op_cf__osize
        dq itab__1byte__op_d0__reg
        dq itab__1byte__op_d1__reg
        dq itab__1byte__op_d2__reg
        dq itab__1byte__op_d3__reg
        dq itab__1byte__op_d8__mod
        dq itab__1byte__op_d8__mod__op_00__reg
        dq itab__1byte__op_d8__mod__op_01__x87
        dq itab__1byte__op_d9__mod
        dq itab__1byte__op_d9__mod__op_00__reg
        dq itab__1byte__op_d9__mod__op_01__x87
        dq itab__1byte__op_da__mod
        dq itab__1byte__op_da__mod__op_00__reg
        dq itab__1byte__op_da__mod__op_01__x87
        dq itab__1byte__op_db__mod
        dq itab__1byte__op_db__mod__op_00__reg
        dq itab__1byte__op_db__mod__op_01__x87
        dq itab__1byte__op_dc__mod
        dq itab__1byte__op_dc__mod__op_00__reg
        dq itab__1byte__op_dc__mod__op_01__x87
        dq itab__1byte__op_dd__mod
        dq itab__1byte__op_dd__mod__op_00__reg
        dq itab__1byte__op_dd__mod__op_01__x87
        dq itab__1byte__op_de__mod
        dq itab__1byte__op_de__mod__op_00__reg
        dq itab__1byte__op_de__mod__op_01__x87
        dq itab__1byte__op_df__mod
        dq itab__1byte__op_df__mod__op_00__reg
        dq itab__1byte__op_df__mod__op_01__x87
        dq itab__1byte__op_e3__asize
        dq itab__1byte__op_f6__reg
        dq itab__1byte__op_f7__reg
        dq itab__1byte__op_fe__reg
        dq itab__1byte__op_ff__reg
        dq itab__3dnow
        dq itab__pfx_sse66__0f
        dq itab__pfx_sse66__0f__op_71__reg
        dq itab__pfx_sse66__0f__op_72__reg
        dq itab__pfx_sse66__0f__op_73__reg
        dq itab__pfx_sse66__0f__op_c7__reg
        dq itab__pfx_sse66__0f__op_c7__reg__op_00__vendor
        dq itab__pfx_ssef2__0f
        dq itab__pfx_ssef3__0f
        dq itab__pfx_ssef3__0f__op_c7__reg
        dq itab__pfx_ssef3__0f__op_c7__reg__op_07__vendor
        align 4
ie_invalid:
        dd 548
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
udis_L_str_549:
        db 97,108,0
udis_L_str_550:
        db 99,108,0
udis_L_str_551:
        db 100,108,0
udis_L_str_552:
        db 98,108,0
udis_L_str_553:
        db 97,104,0
udis_L_str_554:
        db 99,104,0
udis_L_str_555:
        db 100,104,0
udis_L_str_556:
        db 98,104,0
udis_L_str_557:
        db 115,112,108,0
udis_L_str_558:
        db 98,112,108,0
udis_L_str_559:
        db 115,105,108,0
udis_L_str_560:
        db 100,105,108,0
udis_L_str_561:
        db 114,56,98,0
udis_L_str_562:
        db 114,57,98,0
udis_L_str_563:
        db 114,49,48,98,0
udis_L_str_564:
        db 114,49,49,98,0
udis_L_str_565:
        db 114,49,50,98,0
udis_L_str_566:
        db 114,49,51,98,0
udis_L_str_567:
        db 114,49,52,98,0
udis_L_str_568:
        db 114,49,53,98,0
udis_L_str_569:
        db 97,120,0
udis_L_str_570:
        db 99,120,0
udis_L_str_571:
        db 100,120,0
udis_L_str_572:
        db 98,120,0
udis_L_str_573:
        db 115,112,0
udis_L_str_574:
        db 98,112,0
udis_L_str_575:
        db 115,105,0
udis_L_str_576:
        db 100,105,0
udis_L_str_577:
        db 114,56,119,0
udis_L_str_578:
        db 114,57,119,0
udis_L_str_579:
        db 114,49,48,119,0
udis_L_str_580:
        db 114,49,49,119,0
udis_L_str_581:
        db 114,49,50,119,0
udis_L_str_582:
        db 114,49,51,87,0
udis_L_str_583:
        db 114,49,52,119,0
udis_L_str_584:
        db 114,49,53,119,0
udis_L_str_585:
        db 101,97,120,0
udis_L_str_586:
        db 101,99,120,0
udis_L_str_587:
        db 101,100,120,0
udis_L_str_588:
        db 101,98,120,0
udis_L_str_589:
        db 101,115,112,0
udis_L_str_590:
        db 101,98,112,0
udis_L_str_591:
        db 101,115,105,0
udis_L_str_592:
        db 101,100,105,0
udis_L_str_593:
        db 114,56,100,0
udis_L_str_594:
        db 114,57,100,0
udis_L_str_595:
        db 114,49,48,100,0
udis_L_str_596:
        db 114,49,49,100,0
udis_L_str_597:
        db 114,49,50,100,0
udis_L_str_598:
        db 114,49,51,100,0
udis_L_str_599:
        db 114,49,52,100,0
udis_L_str_600:
        db 114,49,53,100,0
udis_L_str_601:
        db 114,97,120,0
udis_L_str_602:
        db 114,99,120,0
udis_L_str_603:
        db 114,100,120,0
udis_L_str_604:
        db 114,98,120,0
udis_L_str_605:
        db 114,115,112,0
udis_L_str_606:
        db 114,98,112,0
udis_L_str_607:
        db 114,115,105,0
udis_L_str_608:
        db 114,100,105,0
udis_L_str_609:
        db 114,56,0
udis_L_str_610:
        db 114,57,0
udis_L_str_611:
        db 114,49,48,0
udis_L_str_612:
        db 114,49,49,0
udis_L_str_613:
        db 114,49,50,0
udis_L_str_614:
        db 114,49,51,0
udis_L_str_615:
        db 114,49,52,0
udis_L_str_616:
        db 114,49,53,0
udis_L_str_617:
        db 101,115,0
udis_L_str_618:
        db 99,115,0
udis_L_str_619:
        db 115,115,0
udis_L_str_620:
        db 100,115,0
udis_L_str_621:
        db 102,115,0
udis_L_str_622:
        db 103,115,0
udis_L_str_623:
        db 99,114,48,0
udis_L_str_624:
        db 99,114,49,0
udis_L_str_625:
        db 99,114,50,0
udis_L_str_626:
        db 99,114,51,0
udis_L_str_627:
        db 99,114,52,0
udis_L_str_628:
        db 99,114,53,0
udis_L_str_629:
        db 99,114,54,0
udis_L_str_630:
        db 99,114,55,0
udis_L_str_631:
        db 99,114,56,0
udis_L_str_632:
        db 99,114,57,0
udis_L_str_633:
        db 99,114,49,48,0
udis_L_str_634:
        db 99,114,49,49,0
udis_L_str_635:
        db 99,114,49,50,0
udis_L_str_636:
        db 99,114,49,51,0
udis_L_str_637:
        db 99,114,49,52,0
udis_L_str_638:
        db 99,114,49,53,0
udis_L_str_639:
        db 100,114,48,0
udis_L_str_640:
        db 100,114,49,0
udis_L_str_641:
        db 100,114,50,0
udis_L_str_642:
        db 100,114,51,0
udis_L_str_643:
        db 100,114,52,0
udis_L_str_644:
        db 100,114,53,0
udis_L_str_645:
        db 100,114,54,0
udis_L_str_646:
        db 100,114,55,0
udis_L_str_647:
        db 100,114,56,0
udis_L_str_648:
        db 100,114,57,0
udis_L_str_649:
        db 100,114,49,48,0
udis_L_str_650:
        db 100,114,49,49,0
udis_L_str_651:
        db 100,114,49,50,0
udis_L_str_652:
        db 100,114,49,51,0
udis_L_str_653:
        db 100,114,49,52,0
udis_L_str_654:
        db 100,114,49,53,0
udis_L_str_655:
        db 109,109,48,0
udis_L_str_656:
        db 109,109,49,0
udis_L_str_657:
        db 109,109,50,0
udis_L_str_658:
        db 109,109,51,0
udis_L_str_659:
        db 109,109,52,0
udis_L_str_660:
        db 109,109,53,0
udis_L_str_661:
        db 109,109,54,0
udis_L_str_662:
        db 109,109,55,0
udis_L_str_663:
        db 115,116,48,0
udis_L_str_664:
        db 115,116,49,0
udis_L_str_665:
        db 115,116,50,0
udis_L_str_666:
        db 115,116,51,0
udis_L_str_667:
        db 115,116,52,0
udis_L_str_668:
        db 115,116,53,0
udis_L_str_669:
        db 115,116,54,0
udis_L_str_670:
        db 115,116,55,0
udis_L_str_671:
        db 120,109,109,48,0
udis_L_str_672:
        db 120,109,109,49,0
udis_L_str_673:
        db 120,109,109,50,0
udis_L_str_674:
        db 120,109,109,51,0
udis_L_str_675:
        db 120,109,109,52,0
udis_L_str_676:
        db 120,109,109,53,0
udis_L_str_677:
        db 120,109,109,54,0
udis_L_str_678:
        db 120,109,109,55,0
udis_L_str_679:
        db 120,109,109,56,0
udis_L_str_680:
        db 120,109,109,57,0
udis_L_str_681:
        db 120,109,109,49,48,0
udis_L_str_682:
        db 120,109,109,49,49,0
udis_L_str_683:
        db 120,109,109,49,50,0
udis_L_str_684:
        db 120,109,109,49,51,0
udis_L_str_685:
        db 120,109,109,49,52,0
udis_L_str_686:
        db 120,109,109,49,53,0
udis_L_str_687:
        db 114,105,112,0
        align 16
ud_reg_tab:
        dq udis_L_str_549
        dq udis_L_str_550
        dq udis_L_str_551
        dq udis_L_str_552
        dq udis_L_str_553
        dq udis_L_str_554
        dq udis_L_str_555
        dq udis_L_str_556
        dq udis_L_str_557
        dq udis_L_str_558
        dq udis_L_str_559
        dq udis_L_str_560
        dq udis_L_str_561
        dq udis_L_str_562
        dq udis_L_str_563
        dq udis_L_str_564
        dq udis_L_str_565
        dq udis_L_str_566
        dq udis_L_str_567
        dq udis_L_str_568
        dq udis_L_str_569
        dq udis_L_str_570
        dq udis_L_str_571
        dq udis_L_str_572
        dq udis_L_str_573
        dq udis_L_str_574
        dq udis_L_str_575
        dq udis_L_str_576
        dq udis_L_str_577
        dq udis_L_str_578
        dq udis_L_str_579
        dq udis_L_str_580
        dq udis_L_str_581
        dq udis_L_str_582
        dq udis_L_str_583
        dq udis_L_str_584
        dq udis_L_str_585
        dq udis_L_str_586
        dq udis_L_str_587
        dq udis_L_str_588
        dq udis_L_str_589
        dq udis_L_str_590
        dq udis_L_str_591
        dq udis_L_str_592
        dq udis_L_str_593
        dq udis_L_str_594
        dq udis_L_str_595
        dq udis_L_str_596
        dq udis_L_str_597
        dq udis_L_str_598
        dq udis_L_str_599
        dq udis_L_str_600
        dq udis_L_str_601
        dq udis_L_str_602
        dq udis_L_str_603
        dq udis_L_str_604
        dq udis_L_str_605
        dq udis_L_str_606
        dq udis_L_str_607
        dq udis_L_str_608
        dq udis_L_str_609
        dq udis_L_str_610
        dq udis_L_str_611
        dq udis_L_str_612
        dq udis_L_str_613
        dq udis_L_str_614
        dq udis_L_str_615
        dq udis_L_str_616
        dq udis_L_str_617
        dq udis_L_str_618
        dq udis_L_str_619
        dq udis_L_str_620
        dq udis_L_str_621
        dq udis_L_str_622
        dq udis_L_str_623
        dq udis_L_str_624
        dq udis_L_str_625
        dq udis_L_str_626
        dq udis_L_str_627
        dq udis_L_str_628
        dq udis_L_str_629
        dq udis_L_str_630
        dq udis_L_str_631
        dq udis_L_str_632
        dq udis_L_str_633
        dq udis_L_str_634
        dq udis_L_str_635
        dq udis_L_str_636
        dq udis_L_str_637
        dq udis_L_str_638
        dq udis_L_str_639
        dq udis_L_str_640
        dq udis_L_str_641
        dq udis_L_str_642
        dq udis_L_str_643
        dq udis_L_str_644
        dq udis_L_str_645
        dq udis_L_str_646
        dq udis_L_str_647
        dq udis_L_str_648
        dq udis_L_str_649
        dq udis_L_str_650
        dq udis_L_str_651
        dq udis_L_str_652
        dq udis_L_str_653
        dq udis_L_str_654
        dq udis_L_str_655
        dq udis_L_str_656
        dq udis_L_str_657
        dq udis_L_str_658
        dq udis_L_str_659
        dq udis_L_str_660
        dq udis_L_str_661
        dq udis_L_str_662
        dq udis_L_str_663
        dq udis_L_str_664
        dq udis_L_str_665
        dq udis_L_str_666
        dq udis_L_str_667
        dq udis_L_str_668
        dq udis_L_str_669
        dq udis_L_str_670
        dq udis_L_str_671
        dq udis_L_str_672
        dq udis_L_str_673
        dq udis_L_str_674
        dq udis_L_str_675
        dq udis_L_str_676
        dq udis_L_str_677
        dq udis_L_str_678
        dq udis_L_str_679
        dq udis_L_str_680
        dq udis_L_str_681
        dq udis_L_str_682
        dq udis_L_str_683
        dq udis_L_str_684
        dq udis_L_str_685
        dq udis_L_str_686
        dq udis_L_str_687
udis_L_str_688:
        db 111,51,50,32,0
udis_L_str_689:
        db 111,49,54,32,0
udis_L_str_690:
        db 97,51,50,32,0
udis_L_str_691:
        db 97,49,54,32,0
udis_L_str_692:
        db 108,111,99,107,32,0
udis_L_str_693:
        db 114,101,112,32,0
udis_L_str_694:
        db 114,101,112,110,101,32,0
udis_L_str_695:
        db 37,115,32,0
udis_L_str_696:
        db 44,32,0
udis_L_str_697:
        db 108,114,101,116,32,0
udis_L_str_698:
        db 46,98,121,116,101,32,48,120,37,120,0
udis_L_str_699:
        db 108,0
udis_L_str_700:
        db 37,115,0
udis_L_str_701:
        db 44,0
udis_L_str_702:
        db 98,0
udis_L_str_703:
        db 119,0
udis_L_str_704:
        db 113,0
udis_L_str_705:
        db 32,0
udis_L_str_706:
        db 45,49,54,0
udis_L_str_707:
        db 45,51,50,0
udis_L_str_708:
        db 45,54,52,0
udis_L_str_709:
        db 45,97,116,116,0
udis_L_str_710:
        db 45,105,110,116,101,108,0
udis_L_str_711:
        db 45,110,111,102,102,0
udis_L_str_712:
        db 45,110,111,104,101,120,0
udis_L_str_713:
        db 45,120,0
udis_L_str_714:
        db 45,111,0
udis_L_str_715:
        db 45,115,0
udis_L_str_716:
        db 45,99,0
udis_L_str_717:
        db 45,118,0
udis_L_str_718:
        db 105,110,116,101,108,0
udis_L_str_719:
        db 97,109,100,0
udis_L_str_720:
        db 45,45,118,101,114,115,105,111,110,0
udis_L_str_721:
        db 117,100,105,115,56,54,32,49,46,55,10,0
udis_L_str_722:
        db 45,104,0
udis_L_str_723:
        db 67,97,110,110,111,116,32,114,101,97,100,32,105,110,112,117,116,32,40,108,105,109,105,116,32,55,54,56,32,75,105,66,41,46,10,0
udis_L_str_724:
        db 76,105,115,116,105,110,103,32,101,120,99,101,101,100,115,32,49,32,77,105,66,46,32,85,115,101,32,45,99,46,10,0
        align 16
digits:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
udis_L_str_725:
        db 100,105,115,97,115,109,46,111,117,116,0
udis_L_str_726:
        db 67,97,110,110,111,116,32,115,97,118,101,32,100,105,115,97,115,109,46,111,117,116,10,0
udis_L_str_727:
        db 73,110,118,97,108,105,100,32,97,114,103,117,109,101,110,116,115,32,111,114,32,105,110,112,117,116,46,10,0
udis_L_str_728:
        db 117,100,99,108,105,32,91,45,49,54,124,45,51,50,124,45,54,52,93,32,91,45,105,110,116,101,108,124,45,97,116,116,93,32,91,45,118,32,105,110,116,101,108,124,97,109,100,93,32,91,45,120,93,10,32,32,32,32,32,32,91,45,111,32,104,101,120,112,99,93,32,91,45,115,32,115,107,105,112,93,32,91,45,99,32,99,111,117,110,116,93,32,91,45,110,111,102,102,93,32,91,45,110,111,104,101,120,93,32,70,73,76,69,10,0
        align 4
ie_pause:
        dd 344
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
        align 4
ie_nop:
        dd 322
        db 8 dup 0
        db 8 dup 0
        db 8 dup 0
        dd 0
udis_L_str_729:
        db 91,0
udis_L_str_730:
        db 37,115,58,0
udis_L_str_731:
        db 43,0
udis_L_str_732:
        db 42,37,100,0
udis_L_str_733:
        db 45,48,120,37,120,0
udis_L_str_734:
        db 37,115,48,120,37,120,0
udis_L_str_735:
        db 1 dup 0
udis_L_str_736:
        db 37,115,48,120,37,108,120,0
udis_L_str_737:
        db 37,115,48,120,37,108,108,120,0
udis_L_str_738:
        db 93,0
udis_L_str_739:
        db 48,120,37,120,0
udis_L_str_740:
        db 48,120,37,108,120,0
udis_L_str_741:
        db 48,120,37,108,108,120,0
udis_L_str_742:
        db 119,111,114,100,32,48,120,37,120,58,48,120,37,120,0
udis_L_str_743:
        db 100,119,111,114,100,32,48,120,37,120,58,48,120,37,108,120,0
udis_L_str_744:
        db 37,100,0
udis_L_str_745:
        db 98,121,116,101,32,0
udis_L_str_746:
        db 119,111,114,100,32,0
udis_L_str_747:
        db 100,119,111,114,100,32,0
udis_L_str_748:
        db 113,119,111,114,100,32,0
udis_L_str_749:
        db 116,119,111,114,100,32,0
udis_L_str_750:
        db 102,97,114,32,0
udis_L_str_751:
        db 110,101,97,114,32,0
udis_L_str_752:
        db 37,37,37,115,0
udis_L_str_753:
        db 37,37,37,115,58,0
udis_L_str_754:
        db 40,37,37,37,115,0
udis_L_str_755:
        db 40,0
udis_L_str_756:
        db 44,37,100,0
udis_L_str_757:
        db 41,0
udis_L_str_758:
        db 36,48,120,37,120,0
udis_L_str_759:
        db 36,48,120,37,108,120,0
udis_L_str_760:
        db 36,48,120,37,108,108,120,0
udis_L_str_761:
        db 36,48,120,37,120,44,32,36,48,120,37,120,0
udis_L_str_762:
        db 36,48,120,37,120,44,32,36,48,120,37,108,120,0
udis_L_str_763:
        db 42,0
virtual at 0x100600000
        align 16
args:
        rb 4096
        align 16
input_bytes:
        rb 786432
        align 16
listing:
        rb 1048576
end virtual
