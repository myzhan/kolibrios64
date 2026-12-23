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
        pop r14
        mov dword[dstfile], r14d
        mov dword[spare], 2
        mov dword[shownums], r14d
        mov dword[focus], r14d
        mov al, byte[rdi]
        test al, al
        je cmm_LBB0_15
        mov rbx, rdi
        lea r15, [input_text]
cmm_LBB0_2:
        cmp r14d, 3
        je cmm_LBB0_15
        cmp al, 34
        jne cmm_LBB0_14
        and dword[typed], 0
        xor r12d, r12d
cmm_LBB0_5:
        mov al, byte[rbx + r12 + 1]
        cmp al, 34
        je cmm_LBB0_9
        test al, al
        je cmm_LBB0_14
        cmp r12, 4095
        je cmm_LBB0_14
        mov byte[r12 + r15], al
        inc r12
        mov dword[typed], r12d
        jmp cmm_LBB0_5
cmm_LBB0_9:
        test r12, r12
        je cmm_LBB0_14
        mov byte[r12 + r15], 0
        mov edi, r14d
        call load_side
        cmp dword[failed], 0
        jne cmm_LBB0_15
        add rbx, r12
        inc rbx
cmm_LBB0_12:
        mov al, byte[rbx + 1]
        inc rbx
        cmp al, 32
        je cmm_LBB0_12
        inc r14d
        jmp cmm_LBB0_2
cmm_LBB0_14:
        mov dword[failed], 3
cmm_LBB0_15:
        push -1
        pop rbx
        lea r15, [diffs]
        lea r13, [input_text]
        mov r12d, 288
cmm_LBB0_16:
        call printpanel
cmm_LBB0_17:
        call wait_input
        mov rdx, rax
        shr rdx, 32
        test rax, rax
        js cmm_LBB0_31
        test dl, dl
        js cmm_LBB0_17
        movzx r14d, dx
        mov edi, dword[prompt]
        test edi, edi
        je cmm_LBB0_35
        cmp dx, 338
        je cmm_LBB0_77
        movzx ecx, dx
        cmp ecx, 1
        je cmm_LBB0_84
        cmp r14d, 15
        je cmm_LBB0_80
        cmp r14d, 28
        sete sil
        mov ecx, dword[typed]
        test ecx, ecx
        setne r8b
        test sil, r8b
        jne cmm_LBB0_81
        cmp dx, 335
        je cmm_LBB0_86
        movzx edx, dx
        cmp edx, 327
        je cmm_LBB0_85
        cmp r14d, 331
        sete sil
        mov edx, dword[caret]
        test edx, edx
        setne dil
        and dil, sil
        cmp dil, 1
        je cmm_LBB0_87
        cmp r14d, 333
        sete sil
        cmp edx, ecx
        setl dil
        and dil, sil
        cmp dil, 1
        je cmm_LBB0_89
        movsxd rsi, ecx
        test edx, edx
        setne dil
        cmp r14d, 14
        sete r8b
        test r8b, dil
        jne cmm_LBB0_90
        cmp edx, ecx
        setl dil
        cmp r14d, 339
        sete r8b
        test r8b, dil
        jne cmm_LBB0_91
        lea edi, [rax - 32]
        cmp dil, 95
        setb dil
        cmp ecx, 4095
        setl r8b
        and r8b, dil
        cmp r8b, 1
        jne cmm_LBB0_17
        jmp cmm_LBB0_96
cmm_LBB0_31:
        bt edx, 8
        jae cmm_LBB0_17
        movzx ecx, ax
        lea edx, [rcx - 16]
        cmp edx, 608
        setae dl
        lea esi, [rax - 2228224]
        cmp esi, 2490368
        setae sil
        or sil, dl
        je cmm_LBB0_78
        cmp dword[prompt], 0
        je cmm_LBB0_52
        lea edx, [rcx - 616]
        cmp edx, -592
        setb dl
        add eax, -20316160
        cmp eax, -1572864
        setb al
        or al, dl
        jne cmm_LBB0_17
        jmp cmm_LBB0_100
cmm_LBB0_35:
        cmp r14d, 1
        je cmm_LBB0_125
        cmp dx, 65
        je cmm_LBB0_67
        movzx eax, dx
        cmp eax, 66
        je cmm_LBB0_63
        cmp eax, 327
        je cmm_LBB0_74
        cmp eax, 328
        je cmm_LBB0_59
        cmp eax, 329
        je cmm_LBB0_60
        mov edi, ebx
        cmp eax, 331
        je cmm_LBB0_73
        cmp eax, 333
        je cmm_LBB0_72
        cmp eax, 335
        je cmm_LBB0_71
        cmp eax, 336
        je cmm_LBB0_61
        cmp eax, 337
        je cmm_LBB0_62
        cmp eax, 15
        je cmm_LBB0_110
        cmp eax, 61
        je cmm_LBB0_107
        cmp eax, 62
        je cmm_LBB0_109
        cmp eax, 63
        je cmm_LBB0_113
        cmp eax, 64
        je cmm_LBB0_106
        cmp eax, 338
        jne cmm_LBB0_17
        jmp cmm_LBB0_105
cmm_LBB0_52:
        mov ecx, eax
        shr ecx, 16
        mov edx, dword[verthoriz]
        test edx, edx
        je cmm_LBB0_55
        cmp eax, 12582912
        jae cmm_LBB0_56
        add ecx, 3
cmm_LBB0_55:
        cmp ecx, 96
        jb cmm_LBB0_17
        jmp cmm_LBB0_57
cmm_LBB0_56:
        add ecx, -96
cmm_LBB0_57:
        test edx, edx
        mov eax, 192
        cmove eax, r12d
        cmp ecx, eax
        jae cmm_LBB0_17
        add ecx, -96
        shr ecx, 4
        add ecx, dword[page]
        mov eax, dword[rows]
        cmp ecx, eax
        setge dl
        test eax, eax
        sete sil
        or sil, dl
        jne cmm_LBB0_17
        jmp cmm_LBB0_120
cmm_LBB0_59:
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_17
        jmp cmm_LBB0_116
cmm_LBB0_60:
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_17
        jmp cmm_LBB0_117
cmm_LBB0_61:
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_17
        jmp cmm_LBB0_122
cmm_LBB0_62:
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_17
        jmp cmm_LBB0_115
cmm_LBB0_63:
        mov ecx, dword[diffcount]
        mov edx, dword[cursor]
cmm_LBB0_64:
        test ecx, ecx
        jle cmm_LBB0_17
        mov eax, dword[r15 + 4*rcx - 4]
        dec rcx
        cmp eax, edx
        jge cmm_LBB0_64
        mov ecx, dword[rows]
        test ecx, ecx
        je cmm_LBB0_17
        jmp cmm_LBB0_123
cmm_LBB0_67:
        mov eax, dword[diffcount]
        mov ecx, dword[cursor]
        test eax, eax
        mov edx, 0
        cmovle eax, edx
        shl rax, 2
        xor esi, esi
cmm_LBB0_68:
        cmp rax, rsi
        je cmm_LBB0_17
        mov edx, dword[rsi + r15]
        add rsi, 4
        cmp edx, ecx
        jle cmm_LBB0_68
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_17
        jmp cmm_LBB0_124
cmm_LBB0_71:
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_17
        jmp cmm_LBB0_76
cmm_LBB0_72:
        push 1
        pop rdi
cmm_LBB0_73:
        add edi, dword[linex]
        call scroll_column
        test eax, eax
        jne cmm_LBB0_16
        jmp cmm_LBB0_17
cmm_LBB0_74:
        mov eax, dword[rows]
        test eax, eax
        je cmm_LBB0_17
        push 1
        pop rcx
        cmovg eax, ecx
cmm_LBB0_76:
        dec eax
        mov dword[cursor], eax
        jmp cmm_LBB0_16
cmm_LBB0_77:
        call EventInsert
        jmp cmm_LBB0_104
cmm_LBB0_78:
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
        setae dl
        add eax, 28
        cmp ecx, eax
        setb al
        and al, dl
        cmp al, 1
        jne cmm_LBB0_101
cmm_LBB0_79:
        call EventInsert
        jmp cmm_LBB0_16
cmm_LBB0_80:
        cmp dword[typed], 0
        je cmm_LBB0_103
cmm_LBB0_81:
        call load_side
        cmp r14d, 15
        jne cmm_LBB0_84
        cmp dword[typed], 0
        je cmm_LBB0_102
        cmp dword[failed], 0
        je cmm_LBB0_102
cmm_LBB0_84:
        and dword[prompt], 0
        jmp cmm_LBB0_104
cmm_LBB0_85:
        and dword[caret], 0
        jmp cmm_LBB0_104
cmm_LBB0_86:
        mov dword[caret], ecx
        jmp cmm_LBB0_104
cmm_LBB0_87:
        dec edx
        jmp cmm_LBB0_88
cmm_LBB0_89:
        inc edx
cmm_LBB0_88:
        mov dword[caret], edx
        jmp cmm_LBB0_104
cmm_LBB0_90:
        dec edx
        mov dword[caret], edx
cmm_LBB0_91:
        movsxd rax, edx
cmm_LBB0_92:
        cmp rax, rsi
        jge cmm_LBB0_94
        mov dl, byte[rax + r13 + 1]
        mov byte[rax + r13], dl
        inc rax
        jmp cmm_LBB0_92
cmm_LBB0_94:
        dec ecx
        jmp cmm_LBB0_95
cmm_LBB0_96:
        movsxd rdi, edx
cmm_LBB0_97:
        cmp rsi, rdi
        jle cmm_LBB0_99
        mov r8b, byte[rsi + r13 - 1]
        mov byte[rsi + r13], r8b
        dec rsi
        jmp cmm_LBB0_97
cmm_LBB0_99:
        inc edx
        mov dword[caret], edx
        mov byte[rdi + r13], al
        inc ecx
cmm_LBB0_95:
        mov dword[typed], ecx
        jmp cmm_LBB0_104
cmm_LBB0_100:
        mov eax, dword[caret]
        cmp eax, 73
        push 72
        pop rdx
        cmovl eax, edx
        add ecx, -20
        shr ecx, 3
        add eax, ecx
        add eax, -72
        mov ecx, dword[typed]
        cmp eax, ecx
        cmovl ecx, eax
        mov dword[caret], ecx
        jmp cmm_LBB0_16
cmm_LBB0_101:
        mov dword[focus], edi
        mov dword[prompt], edi
        jmp cmm_LBB0_112
cmm_LBB0_102:
        mov edi, dword[prompt]
cmm_LBB0_103:
        push 3
        pop rax
        sub eax, edi
        mov dword[focus], eax
        mov dword[prompt], eax
        and dword[caret], 0
        and dword[typed], 0
        mov byte[input_text], 0
cmm_LBB0_104:
        movsxd rax, dword[typed]
        mov byte[rax + r13], 0
        jmp cmm_LBB0_16
cmm_LBB0_105:
        mov edi, dword[focus]
        jmp cmm_LBB0_79
cmm_LBB0_106:
        xor eax, eax
        cmp dword[shownums], 0
        sete al
        mov dword[shownums], eax
        jmp cmm_LBB0_114
cmm_LBB0_107:
        push 1
        jmp cmm_LBB0_108
cmm_LBB0_109:
        push 2
cmm_LBB0_108:
        pop rax
        jmp cmm_LBB0_111
cmm_LBB0_110:
        push 3
        pop rax
        sub eax, dword[focus]
cmm_LBB0_111:
        mov dword[focus], eax
        mov dword[prompt], eax
cmm_LBB0_112:
        and dword[caret], 0
        and dword[typed], 0
        mov byte[input_text], 0
        jmp cmm_LBB0_16
cmm_LBB0_113:
        xor eax, eax
        cmp dword[verthoriz], 0
        sete al
        mov dword[verthoriz], eax
cmm_LBB0_114:
        mov edi, dword[linex]
        call scroll_column
        jmp cmm_LBB0_16
cmm_LBB0_115:
        cmp dword[verthoriz], 0
        push 6
        pop rcx
        push 12
        jmp cmm_LBB0_118
cmm_LBB0_116:
        mov ecx, dword[cursor]
        cmp ecx, 2
        push 1
        pop rdx
        cmovl ecx, edx
        cmp ecx, eax
        cmovge ecx, eax
        dec ecx
        mov dword[cursor], ecx
        jmp cmm_LBB0_16
cmm_LBB0_117:
        cmp dword[verthoriz], 0
        push -6
        pop rcx
        push -12
cmm_LBB0_118:
        pop rdx
        cmove ecx, edx
        add ecx, dword[cursor]
cmm_LBB0_120:
        test ecx, ecx
        mov edx, 0
        cmovle ecx, edx
cmm_LBB0_121:
        dec eax
        cmp ecx, eax
        cmovl eax, ecx
        mov dword[cursor], eax
        jmp cmm_LBB0_16
cmm_LBB0_122:
        mov ecx, dword[cursor]
        test ecx, ecx
        cmovs ecx, ebx
        inc ecx
        jmp cmm_LBB0_121
cmm_LBB0_123:
        test eax, eax
        mov edx, 0
        cmovle eax, edx
        dec ecx
        cmp eax, ecx
        cmovl ecx, eax
        mov dword[cursor], ecx
        jmp cmm_LBB0_16
cmm_LBB0_124:
        test edx, edx
        mov ecx, 0
        cmovle edx, ecx
        dec eax
        cmp edx, eax
        cmovl eax, edx
        mov dword[cursor], eax
        jmp cmm_LBB0_16
cmm_LBB0_125:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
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
load_side:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1080
        mov ebx, edi
        movsxd rax, dword[spare]
        imul r13, rax, 184328
        lea r12, [files]
        lea r14, [r12 + r13]
        lea r15, [input_text]
        mov edx, 131072
        mov rdi, r15
        mov rsi, r14
        call load_bounded
        test rax, rax
        js cmm_LBB2_26
        and qword[r14 + 135168], 0
        movsxd rcx, eax
        xor edx, edx
cmm_LBB2_2:
        cmp edx, eax
        jge cmm_LBB2_3
        movsxd rdi, dword[r14 + 135168]
        cmp rdi, 4096
        je cmm_LBB2_26
        lea esi, [rdi + 1]
        mov dword[r14 + 135168], esi
        mov dword[r14 + 4*rdi + 135176], edx
        movsxd rsi, edx
cmm_LBB2_8:
        cmp rcx, rsi
        je cmm_LBB2_9
        lea r8, [rsi + r13]
        movzx r8d, byte[r12 + r8]
        cmp r8d, 10
        je cmm_LBB2_13
        cmp r8d, 13
        je cmm_LBB2_13
        inc rsi
        jmp cmm_LBB2_8
cmm_LBB2_13:
        cmp rsi, rcx
        setl r8b
        jmp cmm_LBB2_14
cmm_LBB2_9:
        xor r8d, r8d
        mov esi, eax
cmm_LBB2_14:
        mov r9d, esi
        sub r9d, edx
        mov dword[r14 + 4*rdi + 151560], r9d
        cmp r9d, dword[r14 + 135172]
        jle cmm_LBB2_16
        mov dword[r14 + 135172], r9d
cmm_LBB2_16:
        mov edx, esi
        test r8b, r8b
        je cmm_LBB2_2
        movsxd rdi, esi
        lea rdx, [rdi + 1]
        cmp byte[r14 + rdi], 13
        jne cmm_LBB2_2
        cmp edx, eax
        jge cmm_LBB2_2
        add esi, 2
        cmp byte[r14 + rdx], 10
        cmovne esi, edx
        mov edx, esi
        jmp cmm_LBB2_2
cmm_LBB2_26:
        mov dword[failed], ebx
cmm_LBB2_53:
        add rsp, 1080
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB2_3:
        xor eax, eax
cmm_LBB2_4:
        cmp rax, 256
        je cmm_LBB2_20
        or dword[rbp + 4*rax - 1120], -1
        inc rax
        jmp cmm_LBB2_4
cmm_LBB2_20:
        movsxd rdx, dword[r14 + 135168]
        lea eax, [rdx - 1]
        lea rcx, [r12 + r13]
        add rcx, 167940
        mov rsi, rdx
cmm_LBB2_21:
        sub rsi, 1
        jb cmm_LBB2_27
        cmp dword[rcx + 4*rsi - 16380], 0
        je cmm_LBB2_23
        movsxd rdi, dword[rcx + 4*rsi - 32764]
        movzx edi, byte[r14 + rdi]
        jmp cmm_LBB2_25
cmm_LBB2_23:
        xor edi, edi
cmm_LBB2_25:
        mov r8d, dword[rbp + 4*rdi - 1120]
        mov dword[rcx + 4*rdx], r8d
        mov dword[rbp + 4*rdi - 1120], eax
        dec eax
        mov rdx, rsi
        jmp cmm_LBB2_21
cmm_LBB2_27:
        and dword[failed], 0
        movsxd rax, dword[typed]
        xor ecx, ecx
cmm_LBB2_28:
        cmp rcx, rax
        jg cmm_LBB2_29
        mov dl, byte[rcx + r15]
        mov byte[r14 + rcx + 131072], dl
        inc rcx
        jmp cmm_LBB2_28
cmm_LBB2_29:
        mov eax, dword[spare]
        cmp ebx, 1
        jne cmm_LBB2_31
        mov edx, dword[srcfile]
        mov dword[srcfile], eax
        mov ecx, dword[dstfile]
        jmp cmm_LBB2_32
cmm_LBB2_31:
        mov edx, dword[dstfile]
        mov dword[dstfile], eax
        mov ecx, eax
        mov eax, dword[srcfile]
cmm_LBB2_32:
        mov dword[spare], edx
        cdqe
        imul rax, rax, 184328
        lea rsi, [r12 + rax]
        and dword[linex], 0
        movsxd rcx, ecx
        and dword[page], 0
        imul rcx, rcx, 184328
        and dword[cursor], 0
        lea rdx, [r12 + rcx]
        and dword[diffcount], 0
        and dword[rows], 0
        mov r8d, dword[rax + r12 + 135168]
        mov r9d, dword[rcx + r12 + 135168]
        xor r12d, r12d
        xor r14d, r14d
        xor r11d, r11d
        xor r13d, r13d
        xor r15d, r15d
        mov qword[rbp - 80], rsi
        mov qword[rbp - 72], rdx
        mov dword[rbp - 64], r8d
        mov dword[rbp - 60], r9d
cmm_LBB2_33:
        mov qword[rbp - 88], r14
        movsxd r14, r14d
        movsxd rbx, r11d
        cmp r15d, r8d
        jge cmm_LBB2_34
        cmp r13d, r9d
        jge cmm_LBB2_35
        mov qword[rbp - 56], r12
        mov dword[rbp - 44], r11d
        mov rdi, rsi
        mov esi, r15d
        mov ecx, r13d
        call equal
        mov r12b, 1
        test eax, eax
        je cmm_LBB2_40
        mov rsi, qword[rbp - 80]
        mov rdx, qword[rbp - 72]
        mov r8d, dword[rbp - 64]
        mov r9d, dword[rbp - 60]
        mov r11d, dword[rbp - 44]
        mov r14, qword[rbp - 88]
        jmp cmm_LBB2_36
cmm_LBB2_34:
        cmp r13d, r9d
        jge cmm_LBB2_50
cmm_LBB2_35:
        cmp r15d, r8d
        setge r12b
        lea ecx, [r14 + 1]
        mov dword[diffcount], ecx
        lea rax, [diffs]
        mov dword[rax + 4*r14], r11d
        mov qword[rbp - 56], rcx
        mov r14d, ecx
cmm_LBB2_36:
        xor eax, eax
        cmp r15d, r8d
        setl al
        push -1
        pop r10
        mov ecx, r10d
        cmovl ecx, r15d
        add eax, r15d
        lea rdi, [srcfilenums]
        mov dword[rdi + 4*rbx], ecx
        movzx ecx, r12b
        lea edi, [rcx + r13]
        test cl, cl
        cmove r13d, r10d
        lea rcx, [dstfilenums]
        mov dword[rcx + 4*rbx], r13d
        inc r11d
        mov dword[rows], r11d
        mov r13d, edi
        mov r15d, eax
        mov r12, qword[rbp - 56]
        jmp cmm_LBB2_33
cmm_LBB2_40:
        mov rdi, qword[rbp - 80]
        mov esi, r15d
        mov rdx, qword[rbp - 72]
        mov ecx, r13d
        lea r8, [rbp - 1120]
        call findline
        mov dword[rbp - 92], eax
        mov rdi, qword[rbp - 72]
        mov esi, r13d
        mov rdx, qword[rbp - 80]
        mov ecx, r15d
        lea r8, [rbp - 96]
        call findline
        mov ecx, dword[rbp - 1120]
        mov edx, dword[rbp - 96]
        mov esi, ecx
        or esi, edx
        jne cmm_LBB2_41
        mov rax, qword[rbp - 88]
        lea r14d, [rax + 1]
        mov dword[diffcount], r14d
        cdqe
        lea rcx, [diffs]
        mov r11d, dword[rbp - 44]
        mov dword[rcx + 4*rax], r11d
        mov qword[rbp - 56], r14
        mov rsi, qword[rbp - 80]
        mov rdx, qword[rbp - 72]
        mov r8d, dword[rbp - 64]
        mov r9d, dword[rbp - 60]
        jmp cmm_LBB2_36
cmm_LBB2_41:
        cmp ecx, edx
        mov r11d, dword[rbp - 44]
        mov r8d, dword[rbp - 92]
        jg cmm_LBB2_44
        sete cl
        cmp r8d, eax
        setle dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB2_43
cmm_LBB2_44:
        mov cl, 1
        jmp cmm_LBB2_45
cmm_LBB2_43:
        xor ecx, ecx
        mov r8d, eax
cmm_LBB2_45:
        mov r12, qword[rbp - 56]
        movzx eax, cl
        mov ecx, eax
        xor cl, 1
        movzx ecx, cl
        mov qword[rbp - 56], rcx
        mov edx, r11d
        shl rbx, 2
        lea rsi, [4*r14]
        mov edi, r14d
        mov r8d, r8d
        xor r9d, r9d
cmm_LBB2_46:
        cmp r8d, r9d
        je cmm_LBB2_49
        inc r14
        lea r10d, [rdx + r9]
        lea r11, [rsi + 4*r9]
        lea r12, [diffs]
        mov dword[r12 + r11], r10d
        lea r10d, [r15 + rax]
        test eax, eax
        push -1
        pop r12
        cmove r15d, r12d
        lea r11, [rbx + 4*r9]
        lea rcx, [srcfilenums]
        mov dword[rcx + r11], r15d
        mov rcx, qword[rbp - 56]
        lea r15d, [r13 + rcx]
        cmovne r13d, r12d
        lea rcx, [dstfilenums]
        mov dword[rcx + r11], r13d
        lea r11d, [rdi + r9 + 1]
        mov dword[diffcount], r11d
        lea r11d, [rdx + r9]
        inc r11d
        mov dword[rows], r11d
        mov r11d, dword[rbp - 44]
        inc r9
        mov r12d, r14d
        mov r13d, r15d
        mov r15d, r10d
        jmp cmm_LBB2_46
cmm_LBB2_49:
        add r11d, r9d
        mov r14, qword[rbp - 88]
        add r14d, r9d
        mov rsi, qword[rbp - 80]
        mov rdx, qword[rbp - 72]
        mov r8d, dword[rbp - 64]
        mov r9d, dword[rbp - 60]
        jmp cmm_LBB2_33
cmm_LBB2_50:
        test r12d, r12d
        je cmm_LBB2_53
        mov eax, dword[diffs]
        cmp dword[verthoriz], 0
        push 12
        pop rcx
        push 6
        pop rdx
        cmove edx, ecx
        cmp eax, edx
        jl cmm_LBB2_53
        mov dword[cursor], eax
        mov dword[page], eax
        jmp cmm_LBB2_53
equal:
        movsxd r8, esi
        mov esi, dword[rdi + 4*r8 + 151560]
        movsxd rcx, ecx
        xor eax, eax
        cmp esi, dword[rdx + 4*rcx + 151560]
        jne cmm_LBB3_5
        push rbp
        mov rbp, rsp
        push rbx
        xor r10d, r10d
        test esi, esi
        mov eax, 0
        cmovg eax, esi
cmm_LBB3_2:
        mov r9d, r10d
        cmp eax, r10d
        je cmm_LBB3_4
        mov r10d, dword[rdi + 4*r8 + 135176]
        add r10d, r9d
        movsxd r10, r10d
        mov r11b, byte[rdi + r10]
        mov r10d, dword[rdx + 4*rcx + 135176]
        add r10d, r9d
        movsxd rbx, r10d
        lea r10d, [r9 + 1]
        cmp r11b, byte[rdx + rbx]
        je cmm_LBB3_2
cmm_LBB3_4:
        xor eax, eax
        cmp r9d, esi
        setge al
        pop rbx
        pop rbp
cmm_LBB3_5:
        ret
findline:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov qword[rbp - 104], rcx
        movsxd rax, ecx
        mov qword[rbp - 64], 0
        cmp dword[rdx + 4*rax + 151560], 0
        mov r11d, 0
        je cmm_LBB4_2
        movsxd rax, dword[rdx + 4*rax + 135176]
        movzx r11d, byte[rdx + rax]
cmm_LBB4_2:
        and dword[r8], 0
        lea r10d, [rsi + 1]
        movsxd r9, esi
        lea rcx, [rdi + 167944]
        mov eax, r9d
        neg eax
        mov qword[rbp - 136], rax
        neg r9
        push 101
        pop r12
        mov qword[rbp - 128], r9
        mov qword[rbp - 120], rcx
cmm_LBB4_3:
        movsxd rax, r10d
        lea r13, [rcx + 4*rax]
        mov rcx, rax
        not rcx
        add r9, rax
        mov rbx, r10
        mov qword[rbp - 96], r10
        xor r15d, r15d
cmm_LBB4_4:
        cmp rcx, r15
        je cmm_LBB4_28
        lea r10, [r9 + r15]
        cmp r10, 100
        jg cmm_LBB4_28
        lea r10, [rax + r15]
        movsxd r14, dword[rdi + 135168]
        cmp r10, r14
        jge cmm_LBB4_28
        cmp dword[r13 + 4*r15 - 16384], 0
        je cmm_LBB4_8
        movsxd r10, dword[r13 + 4*r15 - 32768]
        movzx r10d, byte[rdi + r10]
        jmp cmm_LBB4_10
cmm_LBB4_8:
        xor r10d, r10d
cmm_LBB4_10:
        cmp r10d, r11d
        je cmm_LBB4_11
        inc r15
        inc ebx
        jmp cmm_LBB4_4
cmm_LBB4_11:
        mov dword[rbp - 44], r12d
        mov qword[rbp - 88], rsi
        mov qword[rbp - 56], r8
        mov rax, qword[rbp - 136]
        mov rcx, qword[rbp - 96]
        add eax, ecx
        lea rcx, [rax + r15]
        dec rcx
        mov qword[rbp - 112], rcx
        add rax, r15
        mov qword[rbp - 80], rax
        xor esi, esi
        mov dword[rbp - 68], r11d
        mov qword[rbp - 144], r13
cmm_LBB4_12:
        cmp esi, 10
        je cmm_LBB4_17
        mov rax, qword[rbp - 104]
        lea ecx, [rax + rsi]
        cmp ecx, dword[rdx + 135168]
        jge cmm_LBB4_17
        cmp ebx, r14d
        jge cmm_LBB4_17
        mov qword[rbp - 152], rsi
        mov esi, ebx
        mov r12, rdx
        mov r13, rdi
        call equal
        mov rsi, qword[rbp - 152]
        mov r11d, dword[rbp - 68]
        mov rdi, r13
        mov r13, qword[rbp - 144]
        mov rdx, r12
        test eax, eax
        je cmm_LBB4_17
        inc esi
        inc ebx
        jmp cmm_LBB4_12
cmm_LBB4_17:
        cmp esi, dword[rbp - 64]
        jle cmm_LBB4_18
        cmp esi, 1
        mov r12d, dword[rbp - 44]
        ja cmm_LBB4_24
        cmp dword[rbp - 112], 0
        je cmm_LBB4_24
        cmp r14d, ebx
        je cmm_LBB4_23
        mov rax, qword[rbp - 104]
        sub eax, dword[rdx + 135168]
        add eax, esi
        jne cmm_LBB4_26
cmm_LBB4_23:
        mov rax, qword[rbp - 56]
        mov dword[rax], esi
        jmp cmm_LBB4_25
cmm_LBB4_18:
        mov r12d, dword[rbp - 44]
        jmp cmm_LBB4_26
cmm_LBB4_24:
        mov rax, qword[rbp - 56]
        mov dword[rax], esi
        cmp esi, 10
        je cmm_LBB4_27
cmm_LBB4_25:
        mov eax, esi
        mov qword[rbp - 64], rax
        mov rax, qword[rbp - 80]
        mov r12d, eax
cmm_LBB4_26:
        mov r10d, dword[r13 + 4*r15]
        mov r8, qword[rbp - 56]
        mov rsi, qword[rbp - 88]
        mov r9, qword[rbp - 128]
        mov rcx, qword[rbp - 120]
        jmp cmm_LBB4_3
cmm_LBB4_27:
        mov rax, qword[rbp - 96]
        sub eax, dword[rbp - 88]
        add r15d, eax
        mov r12d, r15d
cmm_LBB4_28:
        mov eax, r12d
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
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
        mov edx, dword[page]
        cmp ecx, edx
        setge sil
        cmovl edx, ecx
        lea edi, [rcx - 6]
        lea eax, [rcx - 12]
        cmp dword[verthoriz], 0
        push 12
        pop r8
        push 6
        pop r9
        cmove r9d, r8d
        cmovne eax, edi
        mov qword[rbp - 48], r9
        lea edi, [rdx + r9]
        inc eax
        cmp ecx, edi
        setl cl
        cmovl eax, edx
        test sil, cl
        jne cmm_LBB5_2
        mov dword[page], eax
cmm_LBB5_2:
        mov edx, dword[rows]
        mov ecx, edx
        sub ecx, dword[rbp - 48]
        cmp eax, ecx
        jle cmm_LBB5_4
        xor eax, eax
        cmp edx, dword[rbp - 48]
        cmovg eax, ecx
        mov dword[page], eax
cmm_LBB5_4:
        call clear_canvas
        lea rcx, [cmm_L_str]
        push 20
        pop rdi
        push 14
        pop r15
        mov r12d, 11397364
        mov esi, r15d
        mov edx, 11397364
        call draw_text
        cmp dword[verthoriz], 0
        lea rax, [cmm_L_str_2]
        lea rcx, [cmm_L_str_1]
        cmove rcx, rax
        push 125
        pop rdi
        mov ebx, 11320525
        mov esi, r15d
        mov edx, 11320525
        call draw_text
        cmp dword[shownums], 0
        lea rax, [cmm_L_str_4]
        lea rcx, [cmm_L_str_3]
        cmove rcx, rax
        mov edi, 282
        mov esi, r15d
        mov edx, 11320525
        call draw_text
        mov esi, dword[linex]
        inc esi
        lea r14, [rbp - 100]
        mov rdi, r14
        call decimal_text
        lea rcx, [cmm_L_str_5]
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
        lea rax, [cmm_L_str_7]
        lea rcx, [cmm_L_str_6]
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
        lea rax, [cmm_L_str_9]
        lea rcx, [cmm_L_str_8]
        cmove rcx, rax
        push 55
        pop r12
        mov edi, r14d
        mov esi, r12d
        mov edx, ebx
        call draw_text
        mov esi, dword[srcfile]
        lea rdx, [srcfilenums]
        mov edi, r15d
        call drawpath
        mov esi, dword[dstfile]
        lea rdx, [dstfilenums]
        mov edi, r12d
        call drawpath
        cmp dword[verthoriz], 0
        je cmm_LBB5_5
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
        jmp cmm_LBB5_7
cmm_LBB5_5:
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
cmm_LBB5_7:
        movsxd r13, dword[page]
        mov edx, r13d
        shl edx, 4
        add edx, 96
        lea rdi, [4*r13]
cmm_LBB5_8:
        movsxd rax, dword[rows]
        cmp r13, rax
        jge cmm_LBB5_10
        mov eax, dword[page]
        mov rcx, qword[rbp - 48]
        add ecx, eax
        movsxd rcx, ecx
        cmp r13, rcx
        jge cmm_LBB5_10
        mov qword[rbp - 88], r13
        shl eax, 4
        mov ecx, edx
        sub ecx, eax
        mov r15d, dword[verthoriz]
        lea ebx, [rcx - 3]
        test r15d, r15d
        cmove ebx, ecx
        cmovne r15d, dword[rbp - 72]
        push 14
        pop r14
        mov eax, 323
        cmove r14d, eax
        mov r13d, 611
        mov eax, 302
        cmove r13d, eax
        add r15d, ecx
        lea rax, [srcfilenums]
        mov esi, dword[rdi + rax]
        lea rax, [dstfilenums]
        mov ecx, dword[rdi + rax]
        mov eax, esi
        or eax, ecx
        mov dword[rbp - 60], edx
        mov qword[rbp - 80], rdi
        mov dword[rbp - 56], esi
        mov dword[rbp - 52], ecx
        js cmm_LBB5_16
        movsxd rax, dword[srcfile]
        imul rdi, rax, 184328
        lea r8, [files]
        add rdi, r8
        movsxd rax, dword[dstfile]
        imul rdx, rax, 184328
        add rdx, r8
        call equal
        xor r12d, r12d
        test eax, eax
        jne cmm_LBB5_22
        push 14
        pop rdi
        mov esi, ebx
        mov edx, r13d
        mov ecx, 3028042
        push 16
        pop r12
        mov r8d, r12d
        call fill_box
        mov edi, r14d
        mov esi, r15d
        mov edx, r13d
        mov ecx, 3028042
        mov r8d, r12d
        call fill_box
        push 1
        pop r12
        jmp cmm_LBB5_22
cmm_LBB5_16:
        cmp esi, -1
        je cmm_LBB5_17
        xor r12d, r12d
        cmp ecx, -1
        jne cmm_LBB5_22
        push 14
        pop rdi
        mov esi, ebx
        mov edx, r13d
        mov ecx, 4862007
        push 16
        pop r8
        call fill_box
        jmp cmm_LBB5_22
cmm_LBB5_17:
        mov edi, r14d
        mov esi, r15d
        mov edx, r13d
        mov ecx, 2116670
        push 16
        pop r8
        call fill_box
        xor r12d, r12d
cmm_LBB5_22:
        mov r13, qword[rbp - 88]
        cmp r13d, dword[cursor]
        jne cmm_LBB5_25
        push 6
        pop rdi
        mov esi, ebx
        push 4
        pop rdx
        mov ecx, 11397364
        push 16
        pop r8
        call fill_box
        cmp dword[verthoriz], 0
        je cmm_LBB5_25
        push 6
        pop rdi
        mov esi, r15d
        push 4
        pop rdx
        mov ecx, 11397364
        push 16
        pop r8
        call fill_box
cmm_LBB5_25:
        mov edx, dword[srcfile]
        mov r8d, dword[dstfile]
        mov dword[rsp], r12d
        push 20
        pop rdi
        mov esi, ebx
        mov ebx, dword[rbp - 56]
        mov ecx, ebx
        mov r14d, r12d
        mov r12d, dword[rbp - 52]
        mov r9d, r12d
        call drawline
        cmp dword[verthoriz], 0
        push 20
        pop rdi
        mov eax, 328
        cmove edi, eax
        mov edx, dword[dstfile]
        mov r8d, dword[srcfile]
        mov dword[rsp], r14d
        mov esi, r15d
        mov ecx, r12d
        mov r9d, ebx
        call drawline
        inc r13
        mov edx, dword[rbp - 60]
        add edx, 16
        mov rdi, qword[rbp - 80]
        add rdi, 4
        jmp cmm_LBB5_8
cmm_LBB5_10:
        cmp dword[prompt], 0
        je cmm_LBB5_27
        push 16
        pop rdi
        push 53
        pop r8
        mov esi, 261
        mov edx, 608
        mov ecx, 2505548
        call fill_box
        cmp dword[prompt], 1
        lea rax, [cmm_L_str_10]
        lea rcx, [cmm_L_str_11]
        cmove rcx, rax
        push 24
        pop rdi
        mov esi, 267
        mov edx, 11397364
        call draw_text
        lea rcx, [cmm_L_str_12]
        mov edi, 128
        mov esi, 267
        mov edx, 11320525
        call draw_text
        mov eax, dword[caret]
        cmp eax, 73
        push 72
        pop rbx
        cmovge ebx, eax
        add ebx, -72
        movsxd rcx, dword[typed]
        xor eax, eax
        lea rdx, [input_text]
cmm_LBB5_12:
        cmp rax, 73
        je cmm_LBB5_26
        lea rsi, [rbx + rax]
        cmp rsi, rcx
        jge cmm_LBB5_26
        mov sil, byte[rdx + rsi]
        mov byte[rbp + rax - 176], sil
        inc rax
        jmp cmm_LBB5_12
cmm_LBB5_26:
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
        jmp cmm_LBB5_39
cmm_LBB5_27:
        mov eax, dword[failed]
        cmp eax, 1
        je cmm_LBB5_36
        cmp eax, 2
        je cmm_LBB5_37
        cmp eax, 3
        je cmm_LBB5_35
        cmp eax, 4
        jne cmm_LBB5_32
        lea rcx, [cmm_L_str_13]
        jmp cmm_LBB5_38
cmm_LBB5_37:
        lea rcx, [cmm_L_str_16]
        jmp cmm_LBB5_38
cmm_LBB5_35:
        lea rcx, [cmm_L_str_14]
        jmp cmm_LBB5_38
cmm_LBB5_36:
        lea rcx, [cmm_L_str_15]
        jmp cmm_LBB5_38
cmm_LBB5_32:
        lea rcx, [cmm_L_str_18]
        cmp dword[diffcount], 0
        jne cmm_LBB5_38
        movsxd rax, dword[srcfile]
        imul rax, rax, 184328
        lea rdx, [files]
        cmp byte[rax + rdx + 131072], 0
        je cmm_LBB5_38
        movsxd rax, dword[dstfile]
        imul rax, rax, 184328
        cmp byte[rax + rdx + 131072], 0
        lea rax, [cmm_L_str_18]
        lea rcx, [cmm_L_str_17]
        cmove rcx, rax
cmm_LBB5_38:
        push 20
        pop rdi
        mov esi, 299
        mov edx, 11320525
        call draw_text
cmm_LBB5_39:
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
        sub rsp, 40
        mov r14, rdx
        mov ebx, edi
        movsxd rax, esi
        imul r12, rax, 184328
        lea r15, [files]
        lea rax, [r15 + r12]
        mov qword[rbp - 48], rax
        lea rax, [r12 + r15]
        add rax, 131072
        mov qword[rbp - 56], rax
        mov r13d, dword[shownums]
        test r13d, r13d
        mov eax, 538
        mov edi, 594
        cmove edi, eax
        lea rcx, [cmm_L_str_19]
        mov esi, ebx
        mov edx, 11397364
        call draw_text
        add r12, r15
        add r12, 131074
        push -1
        pop rax
cmm_LBB6_1:
        inc eax
        cmp byte[r12 - 2], 0
        lea r12, [r12 + 1]
        jne cmm_LBB6_1
        test r13d, r13d
        push 52
        pop rcx
        push 59
        pop r13
        cmove r13d, ecx
        cmp r13d, eax
        jae cmm_LBB6_4
        lea rcx, [cmm_L_str_19]
        push 112
        pop rdi
        mov esi, ebx
        mov edx, 15330802
        call draw_text
        mov eax, r13d
        sub r12, rax
        mov edi, 136
        mov esi, ebx
        mov edx, 15330802
        mov rcx, r12
        jmp cmm_LBB6_5
cmm_LBB6_4:
        push 112
        pop rdi
        mov esi, ebx
        mov edx, 15330802
        mov rcx, qword[rbp - 56]
cmm_LBB6_5:
        call draw_text
        cmp dword[shownums], 0
        jne cmm_LBB6_13
        movsxd rcx, dword[page]
        movsxd rdx, dword[rows]
        mov rax, rcx
        shl rax, 32
        mov rsi, 4294967296
cmm_LBB6_7:
        cmp rcx, rdx
        jge cmm_LBB6_11
        cmp dword[r14 + 4*rcx], 0
        jns cmm_LBB6_10
        inc rcx
        add rax, rsi
        jmp cmm_LBB6_7
cmm_LBB6_11:
        mov rax, qword[rbp - 48]
        mov esi, dword[rax + 135168]
        jmp cmm_LBB6_12
cmm_LBB6_10:
        sar rax, 30
        mov esi, dword[r14 + rax]
        inc esi
cmm_LBB6_12:
        lea r14, [rbp - 68]
        mov rdi, r14
        call decimal_text
        mov edi, 574
        mov esi, ebx
        mov edx, 11320525
        mov rcx, r14
        call draw_text
cmm_LBB6_13:
        add rsp, 40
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
        sub rsp, 152
        mov dword[rbp - 52], r9d
        mov dword[rbp - 48], esi
        mov qword[rbp - 64], rdi
        cmp ecx, -1
        je cmm_LBB7_26
        mov r12d, ecx
        movsxd rax, edx
        imul r13, rax, 184328
        lea r14, [files]
        add r13, r14
        movsxd rax, r8d
        imul rbx, rax, 184328
        cmp dword[shownums], 0
        je cmm_LBB7_3
        lea esi, [r12 + 1]
        lea r15, [rbp - 108]
        mov rdi, r15
        call decimal_text
        mov r14, qword[rbp - 64]
        mov edi, r14d
        mov esi, dword[rbp - 48]
        mov edx, 11320525
        mov rcx, r15
        call draw_text
        add r14d, 38
        mov qword[rbp - 64], r14
        lea r14, [files]
cmm_LBB7_3:
        add r14, rbx
        call visible_cols
        mov r9d, eax
        movsxd r10, r12d
        mov r11d, dword[r13 + 4*r10 + 151560]
        mov r15b, 1
        xor eax, eax
        mov r12d, dword[rbp - 52]
        test r12d, r12d
        mov qword[rbp - 88], r14
        js cmm_LBB7_4
        mov ecx, r12d
        mov ebx, dword[r14 + 4*rcx + 151560]
        cmp dword[rbp + 16], 0
        je cmm_LBB7_10
        test ebx, ebx
        je cmm_LBB7_10
        cmp r11d, ebx
        mov edx, ebx
        cmovl edx, r11d
        xor esi, esi
        test edx, edx
        cmovle edx, esi
cmm_LBB7_8:
        cmp edx, esi
        sete r15b
        je cmm_LBB7_10
        mov edi, dword[r13 + 4*r10 + 135176]
        add edi, esi
        movsxd rdi, edi
        mov dil, byte[r13 + rdi]
        mov r8d, dword[r14 + 4*rcx + 135176]
        add r8d, esi
        movsxd r8, r8d
        inc esi
        cmp dil, byte[r14 + r8]
        jne cmm_LBB7_8
        jmp cmm_LBB7_10
cmm_LBB7_4:
        xor ebx, ebx
cmm_LBB7_10:
        movsxd rcx, r12d
        mov qword[rbp - 80], rcx
        mov edx, 15330802
        xor r14d, r14d
        mov dword[rbp - 68], ebx
        mov byte[rbp - 41], r15b
        mov qword[rbp - 96], r13
cmm_LBB7_11:
        cmp r9d, r14d
        je cmm_LBB7_25
        mov ecx, dword[linex]
        lea rsi, [r14 + rcx]
        cmp esi, r11d
        jge cmm_LBB7_24
        mov edi, dword[r13 + 4*r10 + 135176]
        add edi, ecx
        add edi, r14d
        movsxd rdi, edi
        mov r12b, byte[r13 + rdi]
        mov edi, 15330802
        test r15b, r15b
        jne cmm_LBB7_17
        mov edi, 16767592
        cmp esi, ebx
        jge cmm_LBB7_17
        mov rsi, qword[rbp - 88]
        mov rdi, qword[rbp - 80]
        add ecx, dword[rsi + 4*rdi + 135176]
        add ecx, r14d
        movsxd rcx, ecx
        mov edi, 15330802
        cmp r12b, byte[rsi + rcx]
        je cmm_LBB7_17
        mov edi, 16767592
cmm_LBB7_17:
        cmp r14d, eax
        jbe cmm_LBB7_20
        cmp edx, edi
        je cmm_LBB7_20
        mov ecx, r14d
        sub ecx, eax
        mov byte[rbp + rcx - 192], 0
        mov rcx, qword[rbp - 64]
        mov dword[rbp - 52], edi
        lea edi, [rcx + 8*rax]
        mov esi, dword[rbp - 48]
        lea rcx, [rbp - 192]
        mov r15, r9
        mov r13, r10
        mov ebx, r11d
        call draw_text
        mov edi, dword[rbp - 52]
        mov r11d, ebx
        mov ebx, dword[rbp - 68]
        mov r10, r13
        mov r13, qword[rbp - 96]
        mov r9, r15
        mov r15b, byte[rbp - 41]
        mov eax, r14d
cmm_LBB7_20:
        lea ecx, [r12 - 32]
        cmp cl, 95
        jb cmm_LBB7_21
        push 46
        pop rcx
        jmp cmm_LBB7_23
cmm_LBB7_21:
        movzx ecx, r12b
cmm_LBB7_23:
        mov edx, eax
        lea rsi, [rbp - 192]
        sub rsi, rdx
        mov byte[rsi + r14], cl
        inc r14
        mov edx, edi
        jmp cmm_LBB7_11
cmm_LBB7_24:
        mov r9d, r14d
cmm_LBB7_25:
        sub r9d, eax
        movsxd rcx, r9d
        mov byte[rbp + rcx - 192], 0
        mov rcx, qword[rbp - 64]
        lea edi, [rcx + 8*rax]
        lea rcx, [rbp - 192]
        mov esi, dword[rbp - 48]
        call draw_text
cmm_LBB7_26:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
visible_cols:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp dword[shownums], 0
        sete al
        cmp dword[verthoriz], 0
        lea ecx, [rax + 4*rax + 37]
        lea eax, [rax + 4*rax + 75]
        cmove eax, ecx
        add eax, -5
        pop rbp
        ret
scroll_column:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        movsxd rax, dword[srcfile]
        imul rax, rax, 184328
        lea rcx, [files]
        mov eax, dword[rax + rcx + 135172]
        movsxd rdx, dword[dstfile]
        imul rdx, rdx, 184328
        mov r14d, dword[rdx + rcx + 135172]
        cmp eax, r14d
        cmovg r14d, eax
        call visible_cols
        sub r14d, eax
        cmp ebx, r14d
        cmovl r14d, ebx
        xor eax, eax
        test r14d, r14d
        cmovle r14d, eax
        cmp r14d, dword[linex]
        je cmm_LBB9_2
        mov dword[linex], r14d
        push 1
        pop rax
cmm_LBB9_2:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_L_str:
        db 68,105,102,102,32,84,111,111,108,0
cmm_L_str_1:
        db 70,53,32,83,105,100,101,32,98,121,32,115,105,100,101,0
cmm_L_str_2:
        db 70,53,32,83,116,97,99,107,32,112,97,110,101,115,0
cmm_L_str_3:
        db 70,54,32,72,105,100,101,32,110,117,109,98,101,114,115,0
cmm_L_str_4:
        db 70,54,32,83,104,111,119,32,110,117,109,98,101,114,115,0
cmm_L_str_5:
        db 67,111,108,117,109,110,0
cmm_L_str_6:
        db 84,111,112,32,70,51,0
cmm_L_str_7:
        db 76,101,102,116,32,70,51,0
cmm_L_str_8:
        db 66,111,116,116,111,109,32,70,52,0
cmm_L_str_9:
        db 82,105,103,104,116,32,70,52,0
cmm_L_str_10:
        db 70,105,114,115,116,32,102,105,108,101,0
cmm_L_str_11:
        db 83,101,99,111,110,100,32,102,105,108,101,0
cmm_L_str_12:
        db 73,110,115,32,66,114,111,119,115,101,32,32,32,84,97,98,32,83,119,105,116,99,104,32,32,32,69,110,116,101,114,32,79,112,101,110,32,32,32,69,115,99,32,67,97,110,99,101,108,0
cmm_L_str_13:
        db 67,97,110,110,111,116,32,115,116,97,114,116,32,116,104,101,32,102,105,108,101,32,112,105,99,107,101,114,46,0
cmm_L_str_14:
        db 69,120,112,101,99,116,101,100,32,116,119,111,32,113,117,111,116,101,100,32,112,97,116,104,115,46,0
cmm_L_str_15:
        db 70,105,114,115,116,32,102,105,108,101,32,117,110,97,118,97,105,108,97,98,108,101,32,111,114,32,111,118,101,114,32,49,50,56,32,75,105,66,32,47,32,52,48,57,54,32,108,105,110,101,115,46,0
cmm_L_str_16:
        db 83,101,99,111,110,100,32,102,105,108,101,32,117,110,97,118,97,105,108,97,98,108,101,32,111,114,32,111,118,101,114,32,49,50,56,32,75,105,66,32,47,32,52,48,57,54,32,108,105,110,101,115,46,0
cmm_L_str_17:
        db 70,105,108,101,115,32,97,114,101,32,105,100,101,110,116,105,99,97,108,46,0
cmm_L_str_18:
        db 73,110,115,101,114,116,32,66,114,111,119,115,101,32,32,32,84,97,98,32,83,119,105,116,99,104,32,32,32,65,114,114,111,119,115,32,83,99,114,111,108,108,32,32,32,70,55,32,78,101,120,116,32,32,32,70,56,32,80,114,101,118,105,111,117,115,0
cmm_L_str_19:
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
spare:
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
        align 4
failed:
        rb 4
        align 16
input_text:
        rb 4096
        align 16
files:
        rb 552984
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
diffs:
        rb 32768
        align 16
srcfilenums:
        rb 32768
        align 16
dstfilenums:
        rb 32768
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
