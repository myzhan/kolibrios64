; Generated native x86-64 assembly.
quiz_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        lea rdi, [quiz_L_str]
        lea rbx, [_ZL8database]
        mov edx, 65536
        mov rsi, rbx
        call load_bounded
        push 8
        pop r13
        test rax, rax
        jle quiz_LBB0_32
        xor edx, edx
        lea rcx, [_ZL5count]
quiz_LBB0_2:
        cmp rdx, 12
        je quiz_LBB0_3
        and dword[rdx + rcx], 0
        add rdx, 4
        jmp quiz_LBB0_2
quiz_LBB0_3:
        movsxd rdx, eax
        xor edi, edi
        lea rsi, [_ZL9questions]
quiz_LBB0_4:
        cmp edi, eax
        jge quiz_LBB0_28
        movsxd r8, edi
        mov r9b, byte[r8 + rbx]
        cmp r9b, 20
        je quiz_LBB0_28
        add edi, 2
        cmp edi, eax
        jg quiz_LBB0_32
        cmp r9b, 16
        jne quiz_LBB0_32
        movsx r8d, byte[r8 + rbx + 1]
        add r8d, -5
        cmp r8d, 2
        ja quiz_LBB0_32
        mov r9d, r8d
        movsxd r8, dword[rcx + 4*r9]
        cmp r8, 511
        jg quiz_LBB0_32
        lea r10d, [r8 + 1]
        mov dword[rcx + 4*r9], r10d
        imul r9, r9, 24576
        add r9, rsi
        imul r8, r8, 48
        add r8, r9
        xor r9d, r9d
quiz_LBB0_11:
        cmp r9, 5
        je quiz_LBB0_18
        movsxd r11, edi
        cmp r11d, eax
        mov r10d, eax
        cmovg r10d, edi
        mov r14, r11
quiz_LBB0_13:
        cmp r14, rdx
        jge quiz_LBB0_16
        cmp byte[r14 + rbx], 32
        jb quiz_LBB0_15
        inc r14
        jmp quiz_LBB0_13
quiz_LBB0_15:
        mov r10d, r14d
quiz_LBB0_16:
        cmp r10d, edi
        je quiz_LBB0_17
        cmp r10d, eax
        je quiz_LBB0_17
        movsxd r14, r10d
        movsx r15d, byte[r14 + rbx]
        lea rdi, [r9 + 1]
        cmp r9, 4
        mov r12d, edi
        cmove r12d, r13d
        cmp r12d, r15d
        jne quiz_LBB0_17
        inc r10d
        mov byte[r14 + rbx], 0
        add r11, rbx
        test r9, r9
        je quiz_LBB0_27
        mov qword[r8 + 8*r9], r11
        jmp quiz_LBB0_26
quiz_LBB0_27:
        mov qword[r8], r11
quiz_LBB0_26:
        mov r9, rdi
        mov edi, r10d
        jmp quiz_LBB0_11
quiz_LBB0_17:
        mov edi, r10d
quiz_LBB0_18:
        cmp r9, 5
        jb quiz_LBB0_32
        cmp edi, eax
        je quiz_LBB0_32
        movsxd r9, edi
        mov r9b, byte[r9 + rbx]
        lea r10d, [r9 - 5]
        cmp r10b, -4
        jb quiz_LBB0_32
        inc edi
        dec r9b
        movzx r9d, r9b
        mov dword[r8 + 40], r9d
        jmp quiz_LBB0_4
quiz_LBB0_28:
        cmp edi, eax
        jge quiz_LBB0_32
        cmp dword[_ZL5count], 5
        jl quiz_LBB0_32
        cmp dword[_ZL5count+4], 5
        jl quiz_LBB0_32
        cmp dword[_ZL5count+8], 4
        jg quiz_LBB0_33
quiz_LBB0_32:
        mov dword[_ZL5state], 8
quiz_LBB0_33:
        call clock_ticks
        mov dword[_ZL4seed], eax
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 11469410
        mov ecx, 655370
        xor r8d, r8d
        call native_call
        test rax, rax
        js quiz_LBB0_34
        lea rdx, [_ZZ9quiz_mainE5title]
        push 13
        pop rbx
        push 35
        pop rsi
        push 49
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 25
        pop r14
        push 15
        pop r15
        lea r12, [_ZZL4drawvE6colors]
        lea r13, [frame]
quiz_LBB0_37:
        mov eax, dword[_ZL5state]
        xor ecx, ecx
quiz_LBB0_38:
        cmp rcx, 427000
        je quiz_LBB0_39
        lea rdx, [rcx + 2440]
        xor esi, esi
quiz_LBB0_54:
        cmp rsi, 2440
        je quiz_LBB0_55
        mov edi, dword[r12 + 4*rax]
        lea r8, [rcx + rsi]
        mov dword[r13 + r8], edi
        add rsi, 4
        jmp quiz_LBB0_54
quiz_LBB0_55:
        mov rcx, rdx
        jmp quiz_LBB0_38
quiz_LBB0_39:
        test eax, eax
        je quiz_LBB0_57
        cmp eax, 1
        je quiz_LBB0_58
        cmp eax, 2
        jne quiz_LBB0_43
        push 10
        pop rdi
        mov esi, edi
        lea rdx, [quiz_L_str_12]
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov eax, dword[_ZL5state]
quiz_LBB0_43:
        cmp eax, 3
        jne quiz_LBB0_45
        push 10
        pop rdi
        mov esi, edi
        lea rdx, [quiz_L_str_13]
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov eax, dword[_ZL5state]
quiz_LBB0_45:
        cmp eax, 4
        jne quiz_LBB0_47
        mov al, byte[_ZL6advice]
        add al, 65
        mov byte[rbp - 42], al
        mov byte[rbp - 41], 0
        push 10
        pop rbx
        mov edi, ebx
        mov esi, ebx
        lea rdx, [quiz_L_str_14]
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov edi, 165
        mov esi, ebx
        lea rdx, [rbp - 42]
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov eax, dword[_ZL5state]
quiz_LBB0_47:
        cmp eax, 5
        jne quiz_LBB0_73
        push 10
        pop rdi
        mov esi, edi
        lea rdx, [quiz_L_str_15]
        xor ecx, ecx
        call _ZL4textiiPKcj
        push 30
        pop rbx
        lea r15, [_ZL4vote]
        xor r14d, r14d
quiz_LBB0_49:
        cmp r14, 4
        je quiz_LBB0_72
        mov eax, dword[_ZL5shown]
        bt eax, r14d
        jae quiz_LBB0_52
        mov ecx, dword[r15]
        lea eax, [r14 + 65]
        mov byte[rbp - 49], al
        mov word[rbp - 48], 58
        mov eax, ecx
        cdq
        push 100
        pop rsi
        idiv esi
        add al, 48
        mov byte[rbp - 46], al
        mov eax, ecx
        cdq
        push 10
        pop rdi
        idiv edi
        mov ecx, edx
        cdq
        idiv edi
        add dl, 48
        mov byte[rbp - 45], dl
        add cl, 48
        mov byte[rbp - 44], cl
        mov byte[rbp - 43], 0
        mov esi, ebx
        lea rdx, [quiz_L_str_16]
        xor ecx, ecx
        call _ZL4textiiPKcj
        push 46
        pop rdi
        mov esi, ebx
        lea rdx, [rbp - 49]
        xor ecx, ecx
        call _ZL4textiiPKcj
        push 60
        pop rdi
        mov esi, ebx
        lea rdx, [rbp - 46]
        xor ecx, ecx
        call _ZL4textiiPKcj
        push 80
        pop rdi
        mov esi, ebx
        lea rdx, [quiz_L_str_17]
        xor ecx, ecx
        call _ZL4textiiPKcj
quiz_LBB0_52:
        inc r14
        add r15, 4
        add ebx, 15
        jmp quiz_LBB0_49
quiz_LBB0_58:
        mov rax, qword[_ZL7current]
        mov rdx, qword[rax]
        xor ebx, ebx
        push 10
        pop rdi
        mov esi, edi
        xor ecx, ecx
        call _ZL4textiiPKcj
        push 40
        pop r15
quiz_LBB0_59:
        cmp ebx, 4
        je quiz_LBB0_60
        mov eax, dword[_ZL5shown]
        bt eax, ebx
        jae quiz_LBB0_71
        mov edi, ebx
        mov esi, r15d
        call _ZL6answerii
quiz_LBB0_71:
        inc ebx
        add r15d, 20
        jmp quiz_LBB0_59
quiz_LBB0_60:
        mov eax, dword[_ZL9available]
        test al, 1
        je quiz_LBB0_62
        push 30
        pop rdi
        mov esi, 150
        lea rdx, [quiz_L_str_6]
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov eax, dword[_ZL9available]
quiz_LBB0_62:
        test al, 2
        push 15
        pop r15
        je quiz_LBB0_64
        mov edi, 150
        mov esi, 150
        lea rdx, [quiz_L_str_7]
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov eax, dword[_ZL9available]
quiz_LBB0_64:
        test al, 4
        je quiz_LBB0_66
        mov edi, 280
        mov esi, 150
        lea rdx, [quiz_L_str_8]
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov eax, dword[_ZL9available]
quiz_LBB0_66:
        test eax, eax
        jne quiz_LBB0_68
        push 30
        pop rdi
        mov esi, 150
        lea rdx, [quiz_L_str_9]
        xor ecx, ecx
        call _ZL4textiiPKcj
quiz_LBB0_68:
        mov edi, 430
        mov esi, 130
        lea rdx, [quiz_L_str_10]
        xor ecx, ecx
        call _ZL4textiiPKcj
        movsxd rax, dword[_ZL5stage]
        lea rbx, [_ZZL4drawvE4sums]
        lea rdx, [rbx + 8*rax]
        mov edi, 500
        mov esi, 130
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov edi, 430
        mov esi, 150
        lea rdx, [quiz_L_str_11]
        xor ecx, ecx
        call _ZL4textiiPKcj
        movsxd rax, dword[_ZL5stage]
        lea rdx, [rbx + 8*rax]
        add rdx, -8
        mov edi, 500
        jmp quiz_LBB0_83
quiz_LBB0_57:
        push 10
        pop rbx
        mov edi, ebx
        mov esi, ebx
        lea rdx, [quiz_L_str_1]
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov edi, ebx
        mov esi, r14d
        lea rdx, [quiz_L_str_2]
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov edi, ebx
        push 70
        pop rsi
        lea rdx, [quiz_L_str_3]
        mov ecx, 7798784
        call _ZL4textiiPKcj
        mov edi, ebx
        push 85
        pop rsi
        lea rdx, [quiz_L_str_4]
        mov ecx, 7798784
        call _ZL4textiiPKcj
        mov edi, ebx
        mov esi, 150
        lea rdx, [quiz_L_str_5]
        jmp quiz_LBB0_84
quiz_LBB0_72:
        mov eax, dword[_ZL5state]
        push 25
        pop r14
        push 15
        pop r15
quiz_LBB0_73:
        cmp eax, 6
        jne quiz_LBB0_75
        push 10
        pop rbx
        mov edi, ebx
        mov esi, ebx
        lea rdx, [quiz_L_str_18]
        xor ecx, ecx
        call _ZL4textiiPKcj
        call _ZL5prizev
        cdqe
        lea rcx, [_ZZL4drawvE4sums]
        lea rdx, [rcx + 8*rax]
        mov edi, ebx
        push 20
        pop rsi
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov eax, dword[_ZL5state]
quiz_LBB0_75:
        cmp eax, 7
        jne quiz_LBB0_77
        push 10
        pop rbx
        mov edi, ebx
        mov esi, ebx
        lea rdx, [quiz_L_str_19]
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov edi, dword[_ZL5right]
        mov esi, r14d
        call _ZL6answerii
        mov edi, ebx
        push 50
        pop rbx
        mov esi, ebx
        lea rdx, [quiz_L_str_20]
        xor ecx, ecx
        call _ZL4textiiPKcj
        call _ZL5prizev
        cdqe
        lea rcx, [_ZZL4drawvE4sums]
        lea rdx, [rcx + 8*rax]
        mov edi, 220
        mov esi, ebx
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov eax, dword[_ZL5state]
quiz_LBB0_77:
        cmp eax, 8
        jne quiz_LBB0_79
        push 10
        pop rdi
        mov esi, edi
        lea rdx, [quiz_L_str_21]
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov eax, dword[_ZL5state]
quiz_LBB0_79:
        lea rcx, [quiz_L_str_22]
        mov rdx, rcx
        cmp eax, 2
        je quiz_LBB0_82
        mov rdx, rcx
        cmp eax, 4
        je quiz_LBB0_82
        cmp eax, 5
        lea rdx, [quiz_L_str_4]
        cmove rdx, rcx
quiz_LBB0_82:
        push 10
        pop rdi
quiz_LBB0_83:
        mov esi, 150
quiz_LBB0_84:
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov edi, 610
        mov esi, 175
        call present
        xor ebx, ebx
        mov esi, 2065
        mov rdi, r15
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, -9223372036854775792
        test rax, rcx
        jne quiz_LBB0_35
        test al, 1
        je quiz_LBB0_37
        call key_event
        test ax, ax
        js quiz_LBB0_37
        mov ecx, eax
        sar ecx, 8
        cmp ecx, 1
        je quiz_LBB0_35
        mov edx, eax
        and edx, -98560
        cmp edx, 7168
        setne dl
        cmp ecx, 14
        movzx eax, al
        push 8
        pop rcx
        cmove eax, ecx
        cmp eax, 13
        setne sil
        mov ecx, dword[_ZL5state]
        test dl, sil
        jne quiz_LBB0_97
        cmp ecx, 2
        je quiz_LBB0_93
        test ecx, ecx
        jne quiz_LBB0_95
        mov dword[_ZL9available], 7
        jmp quiz_LBB0_92
quiz_LBB0_97:
        cmp ecx, 1
        jne quiz_LBB0_37
        cmp eax, 8
        jne quiz_LBB0_100
        mov dword[_ZL5state], 6
        jmp quiz_LBB0_37
quiz_LBB0_93:
        cmp dword[_ZL5stage], 15
        jne quiz_LBB0_92
        mov dword[_ZL5state], 3
        jmp quiz_LBB0_37
quiz_LBB0_92:
        call _ZL13next_questionv
        jmp quiz_LBB0_37
quiz_LBB0_95:
        and ecx, -2
        cmp ecx, 4
        jne quiz_LBB0_37
        mov dword[_ZL5state], 1
        jmp quiz_LBB0_37
quiz_LBB0_100:
        lea ecx, [rax - 55]
        cmp ecx, 2
        ja quiz_LBB0_124
        push 1
        pop rdx
        shl edx, cl
        mov esi, dword[_ZL9available]
        bt esi, ecx
        jae quiz_LBB0_37
        xor esi, edx
        mov dword[_ZL9available], esi
        cmp eax, 55
        je quiz_LBB0_129
        cmp eax, 57
        jne quiz_LBB0_104
        push 16
        pop rcx
        sub ecx, dword[_ZL5stage]
        xor edx, edx
        mov esi, dword[_ZL4seed]
        push -2
        pop rdi
        push 101
        pop r8
quiz_LBB0_111:
        add edi, 2
        cmp edi, ecx
        jge quiz_LBB0_113
        imul esi, esi, 1664525
        add esi, 1013904223
        mov dword[_ZL4seed], esi
        mov eax, esi
        shr eax, 8
        xor edx, edx
        div r8d
        cmp edx, 51
        jb quiz_LBB0_111
quiz_LBB0_113:
        mov edi, dword[_ZL5shown]
        movsxd rax, dword[_ZL5right]
        xor ecx, ecx
        push 1
        pop r11
quiz_LBB0_114:
        cmp rcx, 16
        je quiz_LBB0_115
        lea r8, [_ZL4vote]
        and dword[rcx + r8], 0
        add rcx, 4
        jmp quiz_LBB0_114
quiz_LBB0_124:
        lea ecx, [rax - 97]
        lea edx, [rax - 32]
        cmp ecx, 4
        cmovae edx, eax
        lea ecx, [rdx - 65]
        lea eax, [rdx - 16]
        cmp ecx, 4
        cmovae eax, edx
        add eax, -49
        cmp eax, 3
        ja quiz_LBB0_37
        mov ecx, dword[_ZL5shown]
        bt ecx, eax
        jae quiz_LBB0_37
        xor ecx, ecx
        cmp eax, dword[_ZL5right]
        setne cl
        lea eax, [rcx + 4*rcx]
        add eax, 2
        mov dword[_ZL5state], eax
        jmp quiz_LBB0_37
quiz_LBB0_115:
        push 100
        pop rcx
        mov r8d, ecx
        sub r8d, edx
        btr edi, eax
        lea r9, [_ZL4vote]
        mov dword[r9 + 4*rax], edx
        xor ecx, ecx
quiz_LBB0_116:
        cmp rcx, 4
        je quiz_LBB0_123
        mov eax, r11d
        shl eax, cl
        bt edi, ecx
        jae quiz_LBB0_122
        xor edi, eax
        jne quiz_LBB0_120
        mov edx, r8d
        jmp quiz_LBB0_121
quiz_LBB0_120:
        lea r10d, [r8 + 1]
        imul esi, esi, 1664525
        add esi, 1013904223
        mov dword[_ZL4seed], esi
        mov eax, esi
        shr eax, 8
        xor edx, edx
        div r10d
quiz_LBB0_121:
        mov dword[r9], edx
        sub r8d, edx
quiz_LBB0_122:
        inc rcx
        add r9, 4
        jmp quiz_LBB0_116
quiz_LBB0_123:
        mov dword[_ZL5state], 5
        jmp quiz_LBB0_37
quiz_LBB0_129:
        imul esi, dword[_ZL4seed], 1664525
        mov edi, dword[_ZL5right]
        add esi, 1013904223
        mov eax, esi
        shr eax, 8
        xor edx, edx
        push 3
        pop rcx
        div ecx
        lea ecx, [rdx + rdi]
        inc cl
        and cl, 3
        push 1
        pop rax
        shl eax, cl
        mov dword[_ZL4seed], esi
        bts eax, edi
        mov dword[_ZL5shown], eax
        jmp quiz_LBB0_37
quiz_LBB0_104:
        mov eax, dword[_ZL5stage]
        dec eax
        cdq
        push 5
        pop rcx
        idiv ecx
        lea ecx, [2*rax + 3]
        mov esi, dword[_ZL5shown]
        mov edi, dword[_ZL4seed]
        mov r8d, dword[_ZL5right]
quiz_LBB0_105:
        imul r9d, edi, 1664525
        add r9d, 1013904223
        mov eax, r9d
        shr eax, 8
        xor edx, edx
        push 10
        pop r10
        div r10d
        cmp edx, ecx
        jl quiz_LBB0_106
        mov edi, r9d
        mov eax, r8d
        jmp quiz_LBB0_108
quiz_LBB0_106:
        imul edi, edi, 389569705
        add edi, 1196435762
        mov eax, edi
        shr eax, 8
        and eax, 3
quiz_LBB0_108:
        bt esi, eax
        jae quiz_LBB0_105
        mov dword[_ZL4seed], edi
        mov dword[_ZL6advice], eax
        mov dword[_ZL5state], 4
        jmp quiz_LBB0_37
quiz_LBB0_34:
        push 1
        pop rbx
quiz_LBB0_35:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL4textiiPKcj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdx
        movsxd rax, esi
        mov r15d, edi
        imul rax, rax, 2440
        lea rax, [rax + 4*r15]
        lea r12, [frame]
        add r12, rax
quiz_LBB1_1:
        cmp byte[r14], 0
        je quiz_LBB1_11
        cmp r15, 604
        ja quiz_LBB1_11
        call glyphs
        movzx ecx, byte[r14]
        lea rcx, [rcx + 8*rcx]
        add rcx, rax
        mov rax, r12
        xor edx, edx
quiz_LBB1_4:
        cmp rdx, 9
        je quiz_LBB1_12
        xor esi, esi
quiz_LBB1_6:
        cmp rsi, 6
        je quiz_LBB1_7
        movzx edi, byte[rcx + rdx]
        bt edi, esi
        jae quiz_LBB1_10
        mov dword[rax + 4*rsi], ebx
quiz_LBB1_10:
        inc rsi
        jmp quiz_LBB1_6
quiz_LBB1_7:
        inc rdx
        add rax, 2440
        jmp quiz_LBB1_4
quiz_LBB1_12:
        add r15, 6
        inc r14
        add r12, 24
        jmp quiz_LBB1_1
quiz_LBB1_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL6answerii:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov ebx, esi
        mov r14d, edi
        lea eax, [r14 + 65]
        lea rdx, [rbp - 19]
        mov byte[rdx], al
        mov word[rdx + 1], 46
        push 10
        pop rdi
        xor ecx, ecx
        call _ZL4textiiPKcj
        mov rax, qword[_ZL7current]
        movsxd rcx, r14d
        lea rdx, [_ZL5order]
        movsxd rcx, dword[rdx + 4*rcx]
        mov rdx, qword[rax + 8*rcx + 8]
        push 30
        pop rdi
        mov esi, ebx
        xor ecx, ecx
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp _ZL4textiiPKcj
_ZL5prizev:
        push rbp
        mov rbp, rsp
        mov eax, dword[_ZL5state]
        cmp eax, 7
        jne quiz_LBB3_2
        mov eax, dword[_ZL5stage]
        xor ecx, ecx
        cmp eax, 6
        setge cl
        cmp eax, 11
        lea ecx, [rcx + 4*rcx]
        push 10
        pop rax
        cmovl eax, ecx
        jmp quiz_LBB3_3
quiz_LBB3_2:
        mov ecx, dword[_ZL5stage]
        dec ecx
        cmp eax, 3
        push 15
        pop rax
        cmovne eax, ecx
quiz_LBB3_3:
        pop rbp
        ret
_ZL13next_questionv:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        mov ecx, dword[_ZL5stage]
        push 5
        pop rsi
        mov eax, ecx
        cdq
        idiv esi
        inc ecx
        mov dword[_ZL5stage], ecx
        movsxd rdi, eax
        lea r8, [_ZL5count]
        movsxd r9, dword[r8 + 4*rdi]
        imul ecx, dword[_ZL4seed], 1664525
        add ecx, 1013904223
        mov eax, ecx
        shr eax, 8
        xor esi, esi
        xor edx, edx
        div r9d
        dec r9
        mov dword[r8 + 4*rdi], r9d
        imul rax, rdi, 24576
        lea r8, [_ZL9questions]
        add r8, rax
        imul rax, r9, 48
        lea rdi, [r8 + rax]
        mov qword[_ZL7current], rdi
        imul rdx, rdx, 48
        movups xmm0, dqword[rdx + r8]
        movups xmm1, dqword[rdx + r8 + 16]
        movups xmm2, dqword[rdx + r8 + 32]
        movaps dqword[rbp - 16], xmm2
        movaps dqword[rbp - 32], xmm1
        movaps dqword[rbp - 48], xmm0
        movaps xmm0, dqword[rax + r8]
        movaps xmm1, dqword[rax + r8 + 16]
        movaps xmm2, dqword[rax + r8 + 32]
        movaps dqword[rdx + r8 + 32], xmm2
        movaps dqword[rdx + r8 + 16], xmm1
        movaps dqword[rdx + r8], xmm0
        movaps xmm0, dqword[rbp - 48]
        movaps xmm1, dqword[rbp - 32]
        movaps xmm2, dqword[rbp - 16]
        movups dqword[rax + r8 + 32], xmm2
        movups dqword[rax + r8 + 16], xmm1
        movups dqword[rax + r8], xmm0
        lea r8, [_ZL5order]
        mov r9, r8
quiz_LBB4_1:
        cmp rsi, 4
        je quiz_LBB4_2
        lea r10, [rsi + 1]
        imul ecx, ecx, 1664525
        add ecx, 1013904223
        mov eax, ecx
        shr eax, 8
        xor edx, edx
        div r10d
        mov eax, dword[r8 + 4*rdx]
        mov dword[r9], eax
        mov dword[r8 + 4*rdx], esi
        add r9, 4
        mov rsi, r10
        jmp quiz_LBB4_1
quiz_LBB4_2:
        mov dword[_ZL4seed], ecx
        mov eax, dword[rdi + 40]
        lea rcx, [_ZL5order]
        xor edx, edx
quiz_LBB4_3:
        cmp rdx, 4
        je quiz_LBB4_8
        cmp dword[rcx], eax
        jne quiz_LBB4_6
        mov dword[_ZL5right], edx
quiz_LBB4_6:
        inc rdx
        add rcx, 4
        jmp quiz_LBB4_3
quiz_LBB4_8:
        mov dword[_ZL5shown], 15
        mov dword[_ZL5state], 1
        add rsp, 48
        pop rbp
        ret
quiz_L_str:
        db 47,75,79,76,73,66,82,73,79,83,47,71,65,77,69,83,47,87,72,79,87,84,66,65,77,47,65,80,80,68,65,84,65,46,68,65,84,0
        align 16
_ZZ9quiz_mainE5title:
        db 208,154,209,130,208,190,32,209,133,208,190,209,135,208,181,209,130,32,208,177,209,139,209,130,209,140,32,208,188,208,184,208,187,208,187,208,184,208,190,208,189,208,181,209,128,208,190,208,188,0
        align 16
_ZZL4drawvE6colors:
        dd 16777147
        dd 15658751
        dd 14548957
        dd 65280
        dd 11206655
        dd 11206655
        dd 12320699
        dd 16746632
        dd 16746632
        align 16
_ZZL4drawvE4sums:
        db 48,0,0,0,0,0,0,0
        db 49,48,48,0,0,0,0,0
        db 50,48,48,0,0,0,0,0
        db 51,48,48,0,0,0,0,0
        db 53,48,48,0,0,0,0,0
        db 49,48,48,48,0,0,0,0
        db 50,48,48,48,0,0,0,0
        db 52,48,48,48,0,0,0,0
        db 56,48,48,48,0,0,0,0
        db 49,54,48,48,48,0,0,0
        db 51,50,48,48,48,0,0,0
        db 54,52,48,48,48,0,0,0
        db 49,50,53,48,48,48,0,0
        db 50,53,48,48,48,48,0,0
        db 53,48,48,48,48,48,0,0
        db 49,48,48,48,48,48,48,0
quiz_L_str_1:
        db 138,226,174,32,229,174,231,165,226,32,161,235,226,236,32,172,168,171,171,168,174,173,165,224,174,172,63,0
quiz_L_str_2:
        db 130,165,224,225,168,239,32,48,46,50,0
quiz_L_str_3:
        db 60,69,78,84,69,82,62,32,45,32,173,160,231,160,226,236,32,168,163,224,227,0
quiz_L_str_4:
        db 60,69,83,67,62,32,45,32,162,235,229,174,164,0
quiz_L_str_5:
        db 40,67,41,32,50,48,48,56,32,128,173,164,224,165,169,32,140,168,229,160,169,171,174,162,168,231,32,97,107,97,32,68,114,111,110,50,48,48,52,0
quiz_L_str_6:
        db 60,55,62,32,53,48,32,173,160,32,53,48,0
quiz_L_str_7:
        db 60,56,62,32,135,162,174,173,174,170,32,164,224,227,163,227,0
quiz_L_str_8:
        db 60,57,62,32,143,174,164,225,170,160,167,170,160,32,167,160,171,160,0
quiz_L_str_9:
        db 60,66,65,67,75,83,80,65,67,69,62,32,45,32,167,160,161,224,160,226,236,32,164,165,173,236,163,168,32,168,32,227,169,226,168,0
quiz_L_str_10:
        db 130,174,175,224,174,225,32,173,160,0
quiz_L_str_11:
        db 147,32,162,160,225,0
quiz_L_str_12:
        db 132,160,44,32,237,226,174,32,175,224,160,162,168,171,236,173,235,169,32,174,226,162,165,226,33,0
quiz_L_str_13:
        db 130,235,32,162,235,168,163,224,160,171,168,32,172,168,171,171,168,174,173,33,33,33,0
quiz_L_str_14:
        db 132,224,227,163,32,225,174,162,165,226,227,165,226,32,162,160,172,32,174,226,162,165,226,0
quiz_L_str_15:
        db 140,173,165,173,168,165,32,160,227,164,168,226,174,224,168,168,32,224,160,225,175,224,165,164,165,171,168,171,174,225,236,32,226,160,170,58,0
quiz_L_str_16:
        db 142,226,162,165,226,0
quiz_L_str_17:
        db 37,0
quiz_L_str_18:
        db 130,235,32,167,160,161,224,160,171,168,32,164,165,173,236,163,168,32,168,32,227,232,171,168,46,32,130,160,232,32,162,235,168,163,224,235,232,32,225,174,225,226,160,162,168,171,58,0
quiz_L_str_19:
        db 138,32,225,174,166,160,171,165,173,168,238,44,32,162,235,32,174,232,168,161,171,168,225,236,46,46,46,32,143,224,160,162,168,171,236,173,235,169,32,174,226,162,165,226,32,45,0
quiz_L_str_20:
        db 130,32,224,165,167,227,171,236,226,160,226,165,32,162,235,32,162,235,168,163,224,160,171,168,58,0
quiz_L_str_21:
        db 77,105,115,115,105,110,103,32,111,114,32,105,110,118,97,108,105,100,32,65,80,80,68,65,84,65,46,68,65,84,0
quiz_L_str_22:
        db 60,69,78,84,69,82,62,32,45,32,175,224,174,164,174,171,166,168,226,236,0
virtual at app_data
        align 16
frame:
        rb 427000
        align 16
_ZL8database:
        rb 65536
        align 4
_ZL5state:
        rb 4
        align 4
_ZL4seed:
        rb 4
        align 4
_ZL5count:
        rb 12
        align 16
_ZL9questions:
        rb 73728
        align 8
_ZL7current:
        rb 8
        align 4
_ZL5shown:
        rb 4
        align 4
_ZL9available:
        rb 4
        align 4
_ZL5stage:
        rb 4
        align 4
_ZL6advice:
        rb 4
        align 16
_ZL4vote:
        rb 16
        align 4
_ZL5right:
        rb 4
        align 16
_ZL5order:
        rb 16
assert $ <= 0x1007ef000
end virtual
