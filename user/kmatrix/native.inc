; Generated native x86-64 assembly.
main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov dword[argc_saved], edi
        mov qword[argv_saved], rsi
        mov dword[rbp - 44], edi
        movsxd r12, edi
        push 1
        pop r13
        lea r15, [kmatrix_L_str]
        lea r14, [kmatrix_L_str_1]
kmatrix_LBB0_1:
        cmp r13, r12
        jge kmatrix_LBB0_5
        mov rdi, qword[rbx + 8*r13]
        mov rsi, r15
        call strcmp
        test eax, eax
        jne kmatrix_LBB0_4
        mov qword[rbx + 8*r13], r14
kmatrix_LBB0_4:
        inc r13
        jmp kmatrix_LBB0_1
kmatrix_LBB0_5:
        mov edi, dword[rbp - 44]
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp km_source_main
strcmp:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
kmatrix_LBB1_1:
        movzx eax, byte[rdi + rcx]
        mov dl, byte[rsi + rcx]
        test eax, eax
        je kmatrix_LBB1_4
        cmp al, dl
        jne kmatrix_LBB1_4
        inc rcx
        jmp kmatrix_LBB1_1
kmatrix_LBB1_4:
        movzx ecx, dl
        sub eax, ecx
        pop rbp
        ret
        align 4
kmatrix_LCPI2_0:
        dd 0x3f800000
km_source_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 488
        mov qword[rbp - 64], rsi
        mov dword[rbp - 72], edi
        lea rdi, [STR_PROGRAM_NAME]
        lea rsi, [kmatrix_L_str_41]
        call concat
        mov rbx, rax
        lea rsi, [STR_PROGRAM_MOTD]
        mov rdi, rax
        call concat
        mov qword[STR_PROGRAM_TITLENAME], rax
        mov rdi, rbx
        call free
        push 32
        pop rcx
        push 40
        pop rdx
        push 37
        pop rsi
        push 10
        pop r13
        xor eax, eax
        mov qword[rbp - 160], rax
        push 1
        pop r15
        xor eax, eax
        mov qword[rbp - 128], rax
        xor eax, eax
        mov qword[rbp - 120], rax
        mov dword[rbp - 108], 0
        mov dword[rbp - 96], 0
        mov dword[rbp - 104], 0
        mov dword[rbp - 88], esi
        mov dword[rbp - 52], edx
        mov eax, ecx
kmatrix_LBB2_1:
        cmp r15d, dword[rbp - 72]
        jge kmatrix_LBB2_98
        mov r12d, eax
        movsxd rbx, r15d
        mov rax, qword[rbp - 64]
        mov r14, qword[rax + 8*rbx]
        mov rdi, r14
        lea rsi, [kmatrix_L_str_42]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_95
        mov rdi, r14
        lea rsi, [kmatrix_L_str_43]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_95
        mov rdi, r14
        lea rsi, [kmatrix_L_str_44]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_104
        mov rdi, r14
        lea rsi, [kmatrix_L_str_45]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_16
        mov rdi, r14
        lea rsi, [kmatrix_L_str_46]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_16
        mov rdi, r14
        lea rsi, [kmatrix_L_str_55]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_30
        mov rdi, r14
        lea rsi, [kmatrix_L_str_56]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_30
        mov rdi, r14
        lea rsi, [kmatrix_L_str_57]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_47
        mov rdi, r14
        lea rsi, [kmatrix_L_str_58]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_47
        mov rdi, r14
        lea rsi, [kmatrix_L_str_59]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_65
        mov rdi, r14
        lea rsi, [kmatrix_L_str_60]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_65
        mov rdi, r14
        lea rsi, [kmatrix_L_str_62]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_78
        mov rdi, r14
        lea rsi, [kmatrix_L_str_63]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_82
        mov rdi, r14
        lea rsi, [kmatrix_L_str_64]
        call strcmp
        mov cl, 1
        mov qword[rbp - 160], rcx
        test eax, eax
        mov eax, r12d
        je kmatrix_LBB2_94
        jmp kmatrix_LBB2_292
kmatrix_LBB2_16:
        inc r15d
        cmp r15d, dword[rbp - 72]
        jge kmatrix_LBB2_108
        movsxd r14, r15d
        mov rax, qword[rbp - 64]
        mov rbx, qword[rax + 8*r14]
        mov rdi, rbx
        lea rsi, [kmatrix_L_str_47]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_44
        mov rdi, rbx
        lea rsi, [kmatrix_L_str_48]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_46
        mov rdi, rbx
        lea rsi, [kmatrix_L_str_49]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_61
        mov rdi, rbx
        lea rsi, [kmatrix_L_str_50]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_63
        mov rdi, rbx
        lea rsi, [kmatrix_L_str_51]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_69
        mov rdi, rbx
        lea rsi, [kmatrix_L_str_52]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_72
        mov rdi, rbx
        lea rsi, [kmatrix_L_str_1]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_75
        mov rdi, rbx
        lea rsi, [kmatrix_L_str_53]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_79
        or dword[rbp - 528], -1
        or dword[rbp - 48], -1
        or dword[rbp - 80], -1
        mov rdi, rbx
        lea rsi, [kmatrix_L_str_54]
        lea rdx, [rbp - 528]
        lea rcx, [rbp - 48]
        lea r8, [rbp - 80]
        call read_numbers
        cmp eax, 3
        jne kmatrix_LBB2_291
        mov eax, dword[rbp - 528]
        cmp eax, 255
        ja kmatrix_LBB2_291
        mov edx, eax
        mov eax, dword[rbp - 48]
        cmp eax, 255
        ja kmatrix_LBB2_291
        mov ecx, dword[rbp - 80]
        cmp ecx, 256
        jae kmatrix_LBB2_291
        shl eax, 8
        shl edx, 16
        or edx, eax
        or edx, ecx
        mov dword[rbp - 104], edx
        push -1
        jmp kmatrix_LBB2_45
kmatrix_LBB2_30:
        inc r15d
        cmp r15d, dword[rbp - 72]
        jge kmatrix_LBB2_108
        movsxd rbx, r15d
        mov rax, qword[rbp - 64]
        mov r14, qword[rax + 8*rbx]
        mov rdi, r14
        lea rsi, [kmatrix_L_str_47]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_62
        mov rdi, r14
        lea rsi, [kmatrix_L_str_48]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_64
        mov rdi, r14
        lea rsi, [kmatrix_L_str_49]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_70
        mov rdi, r14
        lea rsi, [kmatrix_L_str_50]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_73
        mov rdi, r14
        lea rsi, [kmatrix_L_str_51]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_76
        mov rdi, r14
        lea rsi, [kmatrix_L_str_52]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_80
        mov rdi, r14
        lea rsi, [kmatrix_L_str_1]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_83
        mov rdi, r14
        lea rsi, [kmatrix_L_str_53]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_85
        or dword[rbp - 528], -1
        or dword[rbp - 48], -1
        or dword[rbp - 80], -1
        mov rdi, r14
        lea rsi, [kmatrix_L_str_54]
        lea rdx, [rbp - 528]
        lea rcx, [rbp - 48]
        lea r8, [rbp - 80]
        call read_numbers
        cmp eax, 3
        jne kmatrix_LBB2_293
        mov eax, dword[rbp - 528]
        cmp eax, 255
        ja kmatrix_LBB2_293
        mov edx, eax
        mov eax, dword[rbp - 48]
        cmp eax, 255
        ja kmatrix_LBB2_293
        mov ecx, dword[rbp - 80]
        cmp ecx, 256
        jae kmatrix_LBB2_293
        shl eax, 8
        shl edx, 16
        or edx, eax
        or edx, ecx
        mov dword[rbp - 96], edx
        push -1
        jmp kmatrix_LBB2_86
kmatrix_LBB2_44:
        push 30
        jmp kmatrix_LBB2_45
kmatrix_LBB2_46:
        push 31
        jmp kmatrix_LBB2_45
kmatrix_LBB2_47:
        inc r15d
        cmp r15d, dword[rbp - 72]
        jge kmatrix_LBB2_108
        movsxd rbx, r15d
        mov rax, qword[rbp - 64]
        mov r14, qword[rax + 8*rbx]
        mov rdi, r14
        lea rsi, [kmatrix_L_str_47]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_71
        mov rdi, r14
        lea rsi, [kmatrix_L_str_48]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_74
        mov rdi, r14
        lea rsi, [kmatrix_L_str_49]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_77
        mov rdi, r14
        lea rsi, [kmatrix_L_str_50]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_81
        mov rdi, r14
        lea rsi, [kmatrix_L_str_51]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_84
        mov rdi, r14
        lea rsi, [kmatrix_L_str_52]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_88
        mov rdi, r14
        lea rsi, [kmatrix_L_str_1]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_89
        mov rdi, r14
        lea rsi, [kmatrix_L_str_53]
        call strcmp
        test eax, eax
        je kmatrix_LBB2_90
        or dword[rbp - 528], -1
        or dword[rbp - 48], -1
        or dword[rbp - 80], -1
        mov rdi, r14
        lea rsi, [kmatrix_L_str_54]
        lea rdx, [rbp - 528]
        lea rcx, [rbp - 48]
        lea r8, [rbp - 80]
        call read_numbers
        cmp eax, 3
        jne kmatrix_LBB2_293
        mov eax, dword[rbp - 528]
        cmp eax, 255
        ja kmatrix_LBB2_293
        mov edx, eax
        mov eax, dword[rbp - 48]
        cmp eax, 255
        ja kmatrix_LBB2_293
        mov ecx, dword[rbp - 80]
        cmp ecx, 256
        jae kmatrix_LBB2_293
        shl eax, 8
        shl edx, 16
        or edx, eax
        or edx, ecx
        mov dword[rbp - 108], edx
        push -1
        jmp kmatrix_LBB2_91
kmatrix_LBB2_61:
        push 32
        jmp kmatrix_LBB2_45
kmatrix_LBB2_62:
        push 40
        jmp kmatrix_LBB2_86
kmatrix_LBB2_63:
        push 33
        jmp kmatrix_LBB2_45
kmatrix_LBB2_64:
        push 41
        jmp kmatrix_LBB2_86
kmatrix_LBB2_65:
        inc r15d
        cmp r15d, dword[rbp - 72]
        jge kmatrix_LBB2_108
        and dword[rbp - 528], 0
        movsxd rbx, r15d
        mov rax, qword[rbp - 64]
        mov rdi, qword[rax + 8*rbx]
        lea rsi, [kmatrix_L_str_61]
        lea rdx, [rbp - 528]
        xor ecx, ecx
        xor r8d, r8d
        call read_numbers
        test eax, eax
        je kmatrix_LBB2_290
        mov ecx, dword[rbp - 528]
        test ecx, ecx
        jle kmatrix_LBB2_290
        push 100
        pop rax
        xor edx, edx
        div ecx
        mov r13d, eax
        jmp kmatrix_LBB2_93
kmatrix_LBB2_69:
        push 34
        jmp kmatrix_LBB2_45
kmatrix_LBB2_70:
        push 42
        jmp kmatrix_LBB2_86
kmatrix_LBB2_71:
        push 30
        jmp kmatrix_LBB2_91
kmatrix_LBB2_72:
        push 35
        jmp kmatrix_LBB2_45
kmatrix_LBB2_73:
        push 43
        jmp kmatrix_LBB2_86
kmatrix_LBB2_74:
        push 31
        jmp kmatrix_LBB2_91
kmatrix_LBB2_75:
        push 36
        jmp kmatrix_LBB2_45
kmatrix_LBB2_76:
        push 44
        jmp kmatrix_LBB2_86
kmatrix_LBB2_77:
        push 32
        jmp kmatrix_LBB2_91
kmatrix_LBB2_78:
        mov al, 1
        mov qword[rbp - 120], rax
        jmp kmatrix_LBB2_93
kmatrix_LBB2_79:
        push 37
kmatrix_LBB2_45:
        pop rax
        jmp kmatrix_LBB2_94
kmatrix_LBB2_80:
        push 45
        jmp kmatrix_LBB2_86
kmatrix_LBB2_81:
        push 33
        jmp kmatrix_LBB2_91
kmatrix_LBB2_82:
        mov al, 1
        mov qword[rbp - 128], rax
        jmp kmatrix_LBB2_93
kmatrix_LBB2_83:
        push 46
        jmp kmatrix_LBB2_86
kmatrix_LBB2_84:
        push 34
        jmp kmatrix_LBB2_91
kmatrix_LBB2_85:
        push 47
kmatrix_LBB2_86:
        pop rax
        mov dword[rbp - 52], eax
        jmp kmatrix_LBB2_93
kmatrix_LBB2_88:
        push 35
        jmp kmatrix_LBB2_91
kmatrix_LBB2_89:
        push 36
        jmp kmatrix_LBB2_91
kmatrix_LBB2_90:
        push 37
kmatrix_LBB2_91:
        pop rax
        mov dword[rbp - 88], eax
kmatrix_LBB2_93:
        mov eax, r12d
kmatrix_LBB2_94:
        inc r15d
        jmp kmatrix_LBB2_1
kmatrix_LBB2_95:
        call consoleInit
        mov rax, qword[rbp - 64]
        mov rsi, qword[rax]
        lea rdi, [STR_MSG_HELP_USAGE]
        xor ebx, ebx
        xor edx, edx
        call console_print
        lea r14, [STR_MSG_HELP]
kmatrix_LBB2_96:
        cmp rbx, 288
        je kmatrix_LBB2_107
        mov rdi, qword[rbx + r14]
        call write_text
        add rbx, 8
        jmp kmatrix_LBB2_96
kmatrix_LBB2_98:
        mov r14, qword[rbp - 120]
        test r14b, r14b
        mov r15d, dword[rbp - 88]
        mov r12d, dword[rbp - 52]
        je kmatrix_LBB2_110
        cmp eax, -1
        je kmatrix_LBB2_120
        cmp r12d, -1
        je kmatrix_LBB2_120
        cmp r15d, -1
        je kmatrix_LBB2_120
        cmp byte[rbp - 128], 0
        je kmatrix_LBB2_110
        call consoleInit
        mov rbx, qword[rbp - 64]
        mov rsi, qword[rbx]
        lea rdi, [STR_MSG_CON_SS]
        jmp kmatrix_LBB2_121
kmatrix_LBB2_104:
        call consoleInit
        xor ebx, ebx
        lea r14, [STR_MSG_VERSION]
kmatrix_LBB2_105:
        cmp rbx, 56
        je kmatrix_LBB2_107
        mov rdi, qword[rbx + r14]
        call write_text
        add rbx, 8
        jmp kmatrix_LBB2_105
kmatrix_LBB2_107:
        call consoleExit
        xor eax, eax
        jmp kmatrix_LBB2_124
kmatrix_LBB2_108:
        call consoleInit
        mov r14, qword[rbp - 64]
        mov rsi, qword[r14]
        mov rdx, qword[r14 + 8*rbx]
        lea rdi, [STR_MSG_NOARG]
kmatrix_LBB2_109:
        call console_print
        mov rsi, qword[r14]
        jmp kmatrix_LBB2_122
kmatrix_LBB2_110:
        mov ebx, eax
        mov qword[rbp - 200], rsp
        mov rax, rsp
        add rax, -96
        mov qword[rbp - 152], rax
        mov rsp, rax
        xor eax, eax
        mov rdx, qword[rbp - 152]
kmatrix_LBB2_111:
        cmp rax, 59
        je kmatrix_LBB2_113
        lea ecx, [rax + 33]
        mov byte[rdx + rax], cl
        inc rax
        jmp kmatrix_LBB2_111
kmatrix_LBB2_113:
        xor eax, eax
        mov rdx, qword[rbp - 152]
kmatrix_LBB2_114:
        cmp rax, 34
        je kmatrix_LBB2_116
        lea ecx, [rax + 93]
        mov byte[rdx + rax + 59], cl
        inc rax
        jmp kmatrix_LBB2_114
kmatrix_LBB2_116:
        xor edi, edi
        call time
        mov dword[rand_r_seed], eax
        test r14b, r14b
        mov dword[rbp - 68], r13d
        je kmatrix_LBB2_174
        call consoleInit
        movsxd rsi, ebx
        movsxd rdx, r12d
        lea rdi, [kmatrix_L_str_65]
        mov qword[rbp - 104], rsi
        call console_print
        mov ebx, 2000
kmatrix_LBB2_118:
        sub ebx, 1
        jb kmatrix_LBB2_125
        push 32
        pop rdi
        call console_char
        jmp kmatrix_LBB2_118
kmatrix_LBB2_120:
        call consoleInit
        mov rbx, qword[rbp - 64]
        mov rsi, qword[rbx]
        lea rdi, [STR_MSG_CON_RGB]
kmatrix_LBB2_121:
        xor edx, edx
        call console_print
        mov rsi, qword[rbx]
kmatrix_LBB2_122:
        lea rdi, [STR_MSG_HELPADVICE]
        xor edx, edx
kmatrix_LBB2_123:
        call console_print
        call consoleExit
        push 1
        pop rax
kmatrix_LBB2_124:
        lea rsp, [rbp - 40]
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kmatrix_LBB2_125:
        xor r14d, r14d
        push 8
        pop rbx
kmatrix_LBB2_126:
        cmp r14, 40
        je kmatrix_LBB2_128
        mov edi, ebx
        xor esi, esi
        call Q_alloc
        mov qword[rbp + 8*r14 - 528], rax
        inc r14
        jmp kmatrix_LBB2_126
kmatrix_LBB2_128:
        movsxd rax, r15d
        mov qword[rbp - 96], rax
        xor r13d, r13d
        xor r15d, r15d
        mov ebx, dword[rbp - 68]
kmatrix_LBB2_129:
        cmp r15, 40
        jne kmatrix_LBB2_131
        mov edi, ebx
        call _ksys_delay
        xor r15d, r15d
        jmp kmatrix_LBB2_129
kmatrix_LBB2_131:
        mov r14, qword[rbp + 8*r15 - 528]
        cmp dword[r14 + 24], 0
        je kmatrix_LBB2_134
        mov rdi, r14
        xor esi, esi
        lea rdx, [rbp - 48]
        call Q_at
        mov rax, qword[rbp - 48]
        cmp dword[rax], 24
        jne kmatrix_LBB2_134
        mov rdi, r14
        xor esi, esi
        call Q_pop
        mov rax, qword[rbp - 48]
        mov rdi, qword[rax + 16]
        call free
        mov rdi, qword[rbp - 48]
        call free
kmatrix_LBB2_134:
        lea r12, [r15 + r15]
        xor ebx, ebx
kmatrix_LBB2_135:
        mov esi, dword[r14 + 24]
        cmp ebx, esi
        jae kmatrix_LBB2_153
        mov rdi, r14
        mov esi, ebx
        lea rdx, [rbp - 48]
        call Q_at
        mov rax, qword[rbp - 48]
        movsxd rcx, dword[rax]
        movsxd rdx, dword[rax + 4]
        lea rsi, [rdx + rcx]
        cmp esi, 25
        jg kmatrix_LBB2_144
        add rcx, rdx
        dec rcx
        mov dword[cursor_x], r12d
        mov dword[cursor_y], ecx
        mov rax, qword[rax + 16]
        cmp byte[rax], 0
        je kmatrix_LBB2_139
        mov al, byte[rax + rcx]
        jmp kmatrix_LBB2_140
kmatrix_LBB2_139:
        mov al, 32
kmatrix_LBB2_140:
        test r13b, r13b
        jne kmatrix_LBB2_142
        movsx edi, al
        call console_char
        jmp kmatrix_LBB2_143
kmatrix_LBB2_142:
        movsx rdx, al
        lea rdi, [kmatrix_L_str_66]
        mov rsi, qword[rbp - 104]
        call console_print
kmatrix_LBB2_143:
        xor r13d, r13d
kmatrix_LBB2_144:
        mov rax, qword[rbp - 48]
        inc dword[rax]
        mov rax, qword[rbp - 48]
        movsxd rcx, dword[rax]
        movsxd rdx, dword[rax + 4]
        lea rsi, [rdx + rcx]
        cmp esi, 25
        jg kmatrix_LBB2_152
        add rcx, rdx
        dec rcx
        mov dword[cursor_x], r12d
        mov dword[cursor_y], ecx
        mov rax, qword[rax + 16]
        cmp byte[rax], 0
        je kmatrix_LBB2_147
        mov al, byte[rax + rcx]
        jmp kmatrix_LBB2_148
kmatrix_LBB2_147:
        mov al, 32
kmatrix_LBB2_148:
        test r13b, r13b
        je kmatrix_LBB2_150
        movsx edi, al
        call console_char
        jmp kmatrix_LBB2_151
kmatrix_LBB2_150:
        movsx rdx, al
        lea rdi, [kmatrix_L_str_66]
        mov rsi, qword[rbp - 96]
        call console_print
kmatrix_LBB2_151:
        mov r13b, 1
kmatrix_LBB2_152:
        inc ebx
        jmp kmatrix_LBB2_135
kmatrix_LBB2_153:
        test esi, esi
        je kmatrix_LBB2_157
        dec esi
        mov rdi, r14
        lea rdx, [rbp - 48]
        call Q_at
        mov rax, qword[rbp - 48]
        cmp dword[rax], 0
        jle kmatrix_LBB2_173
        cmp dword[r14 + 24], 0
        je kmatrix_LBB2_157
        mov rax, qword[rax + 16]
        cmp byte[rax], 0
        setne bl
        jmp kmatrix_LBB2_158
kmatrix_LBB2_157:
        xor ebx, ebx
kmatrix_LBB2_158:
        push 24
        pop rdi
        call malloc
        mov qword[rbp - 48], rax
        test rax, rax
        je kmatrix_LBB2_169
        call rand_r
        xor edx, edx
        push 25
        pop rcx
        div ecx
        inc edx
        mov rax, qword[rbp - 48]
        mov dword[rax + 4], edx
        mov rax, qword[rbp - 48]
        push 1
        pop rcx
        sub ecx, dword[rax + 4]
        mov dword[rax], ecx
        test bl, bl
        jne kmatrix_LBB2_165
        call rand_r
        xor edx, edx
        push 3
        pop rcx
        div ecx
        cmp edx, 2
        jne kmatrix_LBB2_165
        push 25
        pop rdi
        call malloc
        mov rcx, qword[rbp - 48]
        mov qword[rcx + 16], rax
        test rax, rax
        je kmatrix_LBB2_170
        xor ebx, ebx
kmatrix_LBB2_163:
        cmp rbx, 25
        je kmatrix_LBB2_167
        call rand_r
        xor edx, edx
        push 93
        pop rcx
        div ecx
        mov rax, qword[rbp - 152]
        mov al, byte[rax + rdx]
        mov rcx, qword[rbp - 48]
        mov rcx, qword[rcx + 16]
        mov byte[rcx + rbx], al
        inc rbx
        jmp kmatrix_LBB2_163
kmatrix_LBB2_165:
        push 1
        pop rdi
        call malloc
        mov rcx, qword[rbp - 48]
        mov qword[rcx + 16], rax
        test rax, rax
        je kmatrix_LBB2_170
        mov byte[rax], 0
kmatrix_LBB2_167:
        mov rdi, r14
        lea rsi, [rbp - 48]
        call Q_push
        and dword[cursor_y], 0
        mov dword[cursor_x], r12d
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 16]
        movzx eax, byte[rax]
        test al, al
        push 32
        pop rcx
        cmove eax, ecx
        test r13b, r13b
        je kmatrix_LBB2_171
        movsx edi, al
        call console_char
        jmp kmatrix_LBB2_172
kmatrix_LBB2_169:
        lea rdi, [STR_ERR_INST_MAIN_MROWALLOC]
        call _ksys_debug_puts
        jmp kmatrix_LBB2_173
kmatrix_LBB2_170:
        lea rdi, [STR_ERR_INST_MAIN_MROWSECALLOC]
        call _ksys_debug_puts
        mov rdi, qword[rbp - 48]
        call free
        jmp kmatrix_LBB2_173
kmatrix_LBB2_171:
        movsx rdx, al
        lea rdi, [kmatrix_L_str_66]
        mov rsi, qword[rbp - 96]
        call console_print
kmatrix_LBB2_172:
        mov r13b, 1
kmatrix_LBB2_173:
        mov ebx, dword[rbp - 68]
        inc r15
        jmp kmatrix_LBB2_129
kmatrix_LBB2_174:
        cmp ebx, -1
        je kmatrix_LBB2_176
        push 10
        pop rcx
        mov eax, ebx
        cdq
        idiv ecx
        mov edi, edx
        call getColorByID
        mov dword[rbp - 104], eax
kmatrix_LBB2_176:
        cmp r12d, -1
        je kmatrix_LBB2_178
        push 10
        pop rcx
        mov eax, r12d
        cdq
        idiv ecx
        mov edi, edx
        call getColorByID
        mov dword[rbp - 96], eax
kmatrix_LBB2_178:
        cmp r15d, -1
        je kmatrix_LBB2_180
        push 10
        pop rcx
        mov eax, r15d
        cdq
        idiv ecx
        mov edi, edx
        call getColorByID
        mov dword[rbp - 108], eax
kmatrix_LBB2_180:
        push 13
        pop rdi
        push 28
        pop rsi
        push 6
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        cmp rax, -2
        jne kmatrix_LBB2_182
        push 13
        pop rdi
        push 28
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        mov edx, 50332672
kmatrix_LBB2_182:
        test rax, rax
        jne kmatrix_LBB2_295
        movzx edi, dx
        shr edx, 16
        mov esi, edx
        call allocate_frame
        mov byte[redraw], 1
        mov dword[mask], 17
        mov eax, dword[width]
        mov dword[rbp - 136], eax
        mov eax, dword[height]
        mov dword[rbp - 132], eax
        cmp byte[rbp - 128], 0
        je kmatrix_LBB2_185
        mov byte[saver], 1
        mov dword[mask], 67108895
        push 15
        pop rdi
        mov esi, 67108864
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        push 13
        pop rdi
        push 11
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        mov qword[pointer], rax
kmatrix_LBB2_185:
        mov edi, 1024
        call malloc
        test rax, rax
        je kmatrix_LBB2_187
        mov rdi, rax
        call free
        mov byte[cursor_hidden], 1
        jmp kmatrix_LBB2_188
kmatrix_LBB2_187:
        lea rdi, [STR_ERR_INST_MAIN_TCURALLOC]
        call _ksys_debug_puts
kmatrix_LBB2_188:
        mov qword[rbp - 192], rsp
        mov byte[rbp - 47], 0
        push 16
        pop rcx
        mov eax, dword[rbp - 136]
        cdq
        idiv ecx
        lea rcx, [8*rax + 15]
        and rcx, -16
        mov rdx, rsp
        sub rdx, rcx
        mov qword[rbp - 168], rdx
        mov rsp, rdx
        xor r14d, r14d
        test eax, eax
        cmovle eax, r14d
        mov qword[rbp - 176], rax
        push 8
        pop rbx
kmatrix_LBB2_189:
        cmp qword[rbp - 176], r14
        je kmatrix_LBB2_191
        mov edi, ebx
        xor esi, esi
        call Q_alloc
        mov rcx, qword[rbp - 168]
        mov qword[rcx + 8*r14], rax
        inc r14
        jmp kmatrix_LBB2_189
kmatrix_LBB2_191:
        push 14
        pop rcx
        mov eax, dword[rbp - 132]
        cdq
        idiv ecx
        movsxd rbx, eax
        test ebx, ebx
        mov ecx, 0
        mov dword[rbp - 52], eax
        cmovg ecx, eax
        mov qword[rbp - 208], rcx
        push -1
        pop rax
        mov dword[rbp - 140], eax
        lea r13, [rbp - 48]
        mov dword[rbp - 76], 0
kmatrix_LBB2_192:
        xor r14d, r14d
kmatrix_LBB2_193:
        call _ksys_check_event
        movzx r15d, r14b
        test eax, eax
        je kmatrix_LBB2_223
        cmp eax, 1
        je kmatrix_LBB2_198
        cmp eax, 2
        je kmatrix_LBB2_200
        cmp eax, 6
        je kmatrix_LBB2_199
        cmp eax, 3
        jne kmatrix_LBB2_193
        jmp kmatrix_LBB2_289
kmatrix_LBB2_198:
        mov r14, qword[STR_PROGRAM_TITLENAME]
        mov rdi, r14
        call strlen
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, r14
        mov rcx, rax
        xor r8d, r8d
        call k64_call
        mov r14b, 1
        jmp kmatrix_LBB2_193
kmatrix_LBB2_199:
        cmp byte[rbp - 128], 0
        je kmatrix_LBB2_193
        jmp kmatrix_LBB2_288
kmatrix_LBB2_200:
        cmp byte[rbp - 128], 0
        jne kmatrix_LBB2_288
        mov edi, dword[scan]
        cmp edi, 1
        je kmatrix_LBB2_289
        lea eax, [rdi - 1]
        cmp eax, 8
        ja kmatrix_LBB2_209
        mov eax, dword[rbp - 76]
        cmp eax, 2
        je kmatrix_LBB2_218
        cmp eax, 1
        je kmatrix_LBB2_217
        test eax, eax
        jne kmatrix_LBB2_193
        add edi, -2
        call getColorByID
        mov dword[rbp - 76], 0
        cmp dword[rbp - 104], eax
        je kmatrix_LBB2_193
        mov r14b, 1
        mov dword[rbp - 76], 0
        mov dword[rbp - 104], eax
        cmp byte[rbp - 160], 0
        je kmatrix_LBB2_193
        test r15b, r15b
        push 2
        pop rcx
        cmove r15d, ecx
        mov dword[rbp - 76], 0
        mov dword[rbp - 104], eax
        mov r14d, r15d
        jmp kmatrix_LBB2_193
kmatrix_LBB2_209:
        mov eax, edi
        and eax, -2
        cmp eax, 12
        jne kmatrix_LBB2_215
        mov edx, dword[rbp - 140]
        cmp edx, -1
        jne kmatrix_LBB2_222
        lea rcx, [kmatrix_L__const_km_source_main_delayTypes]
        xor eax, eax
kmatrix_LBB2_212:
        cmp rax, 5
        je kmatrix_LBB2_219
        mov edx, dword[rbp - 68]
        cmp edx, dword[rcx]
        jge kmatrix_LBB2_220
        inc rax
        add rcx, 4
        jmp kmatrix_LBB2_212
kmatrix_LBB2_215:
        cmp edi, 41
        jne kmatrix_LBB2_193
        mov ecx, dword[rbp - 76]
        inc ecx
        cmp ecx, 3
        mov eax, 0
        cmove ecx, eax
        mov dword[rbp - 76], ecx
        jmp kmatrix_LBB2_193
kmatrix_LBB2_217:
        add edi, -2
        call getColorByID
        cmp dword[rbp - 96], eax
        push 1
        pop rcx
        cmovne r15d, ecx
        mov dword[rbp - 76], ecx
        mov dword[rbp - 96], eax
        mov r14d, r15d
        jmp kmatrix_LBB2_193
kmatrix_LBB2_218:
        add edi, -2
        call getColorByID
        mov dword[rbp - 108], eax
        push 2
        pop rax
        mov dword[rbp - 76], eax
        jmp kmatrix_LBB2_193
kmatrix_LBB2_219:
        push 4
        pop rdx
        jmp kmatrix_LBB2_222
kmatrix_LBB2_220:
        push 4
        pop rdx
        cmp eax, 5
        je kmatrix_LBB2_222
        mov edx, eax
kmatrix_LBB2_222:
        xor eax, eax
        test edx, edx
        setg al
        neg eax
        xor ecx, ecx
        cmp edx, 4
        setl cl
        cmp edi, 12
        cmove ecx, eax
        add edx, ecx
        mov dword[rbp - 140], edx
        movsxd rax, edx
        lea rcx, [kmatrix_L__const_km_source_main_delayTypes]
        mov eax, dword[rcx + 4*rax]
        mov dword[rbp - 68], eax
        jmp kmatrix_LBB2_193
kmatrix_LBB2_223:
        cmp r14b, 1
        je kmatrix_LBB2_270
        test r15d, r15d
        jne kmatrix_LBB2_271
        mov ecx, dword[rbp - 104]
        mov eax, -1879048192
        or ecx, eax
        mov dword[rbp - 64], ecx
        mov ecx, dword[rbp - 108]
        or ecx, eax
        mov dword[rbp - 120], ecx
kmatrix_LBB2_226:
        xor r14d, r14d
kmatrix_LBB2_227:
        cmp r14, qword[rbp - 176]
        je kmatrix_LBB2_269
        mov rax, qword[rbp - 168]
        mov r12, qword[rax + 8*r14]
        cmp dword[r12 + 24], 0
        je kmatrix_LBB2_231
        mov rdi, r12
        xor esi, esi
        lea rdx, [rbp - 528]
        call Q_at
        mov rax, qword[rbp - 528]
        mov eax, dword[rax]
        inc eax
        cmp eax, dword[rbp - 52]
        jne kmatrix_LBB2_231
        mov rdi, r12
        xor esi, esi
        call Q_pop
        mov rax, qword[rbp - 528]
        mov rdi, qword[rax + 16]
        call free
        mov rdi, qword[rbp - 528]
        call free
kmatrix_LBB2_231:
        mov qword[rbp - 184], r14
        shl r14, 4
        xor eax, eax
        mov qword[rbp - 88], r12
kmatrix_LBB2_232:
        mov esi, dword[r12 + 24]
        cmp eax, esi
        jae kmatrix_LBB2_248
        mov rdi, r12
        mov dword[rbp - 72], eax
        mov esi, eax
        lea rdx, [rbp - 528]
        call Q_at
        mov rax, qword[rbp - 528]
        inc dword[rax]
        mov rax, qword[rbp - 528]
        mov rcx, qword[rax + 16]
        cmp byte[rcx], 0
        je kmatrix_LBB2_244
        mov ecx, dword[rax]
        test ecx, ecx
        mov r12d, 0
        cmovg r12d, ecx
        imul r15d, r12d, 14
kmatrix_LBB2_235:
        mov edx, dword[rax + 8]
        lea esi, [rdx + rcx]
        movsxd rsi, esi
        cmp r12, rsi
        jge kmatrix_LBB2_240
        cmp r12, rbx
        jge kmatrix_LBB2_240
        cmp byte[rbp - 160], 0
        jne kmatrix_LBB2_239
        mov edi, r14d
        mov esi, r15d
        push 8
        pop rdx
        push 14
        pop rcx
        mov r8d, dword[rbp - 96]
        call _ksys_draw_bar
        mov rax, qword[rbp - 528]
        mov ecx, dword[rax]
        mov edx, dword[rax + 8]
kmatrix_LBB2_239:
        mov rax, qword[rax + 16]
        cvtsi2ss xmm0, r12d
        mov al, byte[rax + r12]
        cvtsi2ss xmm1, ecx
        mov byte[rbp - 48], al
        subss xmm0, xmm1
        addss xmm0, dword[kmatrix_LCPI2_0]
        inc edx
        cvtsi2ss xmm1, edx
        divss xmm0, xmm1
        mov edi, dword[rbp - 96]
        mov esi, dword[rbp - 104]
        call getColorBetween
        or eax, -1879048192
        mov rdi, r13
        mov esi, r14d
        mov edx, r15d
        mov ecx, eax
        call _ksys_draw_text
        inc r12
        mov rax, qword[rbp - 528]
        mov ecx, dword[rax]
        add r15d, 14
        jmp kmatrix_LBB2_235
kmatrix_LBB2_240:
        mov edx, dword[rax + 4]
        lea r12d, [rcx + rdx]
        add r12d, -2
        cmp r12d, dword[rbp - 52]
        jge kmatrix_LBB2_244
        imul r15d, r12d, 14
        cmp byte[rbp - 160], 0
        jne kmatrix_LBB2_243
        mov edi, r14d
        mov esi, r15d
        push 8
        pop rdx
        push 14
        pop rcx
        mov r8d, dword[rbp - 96]
        call _ksys_draw_bar
        mov rax, qword[rbp - 528]
kmatrix_LBB2_243:
        mov rax, qword[rax + 16]
        movsxd rcx, r12d
        mov al, byte[rax + rcx]
        mov byte[rbp - 48], al
        mov rdi, r13
        mov esi, r14d
        mov edx, r15d
        mov ecx, dword[rbp - 64]
        call _ksys_draw_text
        mov rax, qword[rbp - 528]
kmatrix_LBB2_244:
        movsxd rcx, dword[rax]
        movsxd rax, dword[rax + 4]
        lea rdx, [rax + rcx]
        cmp edx, dword[rbp - 52]
        jg kmatrix_LBB2_247
        lea r12, [rax + rcx]
        dec r12
        imul r15d, r12d, 14
        mov edi, r14d
        mov esi, r15d
        push 8
        pop rdx
        push 14
        pop rcx
        mov r8d, dword[rbp - 96]
        call _ksys_draw_bar
        mov rax, qword[rbp - 528]
        mov rax, qword[rax + 16]
        cmp byte[rax], 0
        je kmatrix_LBB2_247
        mov al, byte[rax + r12]
        mov byte[rbp - 48], al
        mov rdi, r13
        mov esi, r14d
        mov edx, r15d
        mov ecx, dword[rbp - 120]
        call _ksys_draw_text
kmatrix_LBB2_247:
        mov eax, dword[rbp - 72]
        inc eax
        mov r12, qword[rbp - 88]
        jmp kmatrix_LBB2_232
kmatrix_LBB2_248:
        test esi, esi
        je kmatrix_LBB2_252
        dec esi
        mov rdi, r12
        lea rdx, [rbp - 528]
        call Q_at
        mov rax, qword[rbp - 528]
        cmp dword[rax], 0
        jle kmatrix_LBB2_268
        cmp dword[r12 + 24], 0
        je kmatrix_LBB2_252
        mov rax, qword[rax + 16]
        cmp byte[rax], 0
        setne r15b
        jmp kmatrix_LBB2_253
kmatrix_LBB2_252:
        xor r15d, r15d
kmatrix_LBB2_253:
        push 24
        pop rdi
        call malloc
        mov qword[rbp - 528], rax
        test rax, rax
        je kmatrix_LBB2_266
        call rand_r
        cdq
        idiv dword[rbp - 52]
        inc edx
        mov rax, qword[rbp - 528]
        mov dword[rax + 4], edx
        mov r8, qword[rbp - 528]
        mov ecx, dword[r8 + 4]
        xor edx, edx
        cmp ecx, 3
        jl kmatrix_LBB2_256
        call rand_r
        mov esi, eax
        mov r8, qword[rbp - 528]
        mov ecx, dword[r8 + 4]
        mov eax, ecx
        cdq
        push 2
        pop rdi
        idiv edi
        mov edi, eax
        inc edi
        mov eax, esi
        cdq
        idiv edi
kmatrix_LBB2_256:
        mov dword[r8 + 8], edx
        push 1
        pop rax
        sub eax, ecx
        mov dword[r8], eax
        test r15b, r15b
        jne kmatrix_LBB2_262
        call rand_r
        xor edx, edx
        push 3
        pop rcx
        div ecx
        cmp edx, 2
        jne kmatrix_LBB2_262
        mov rdi, rbx
        call km_alloc
        mov rcx, qword[rbp - 528]
        mov qword[rcx + 16], rax
        test rax, rax
        je kmatrix_LBB2_267
        xor r15d, r15d
kmatrix_LBB2_260:
        cmp qword[rbp - 208], r15
        je kmatrix_LBB2_264
        call rand_r
        xor edx, edx
        push 93
        pop rcx
        div ecx
        mov rax, qword[rbp - 152]
        mov al, byte[rax + rdx]
        mov rcx, qword[rbp - 528]
        mov rcx, qword[rcx + 16]
        mov byte[rcx + r15], al
        inc r15
        jmp kmatrix_LBB2_260
kmatrix_LBB2_262:
        push 1
        pop rdi
        call malloc
        mov rcx, qword[rbp - 528]
        mov qword[rcx + 16], rax
        test rax, rax
        je kmatrix_LBB2_267
        mov byte[rax], 0
kmatrix_LBB2_264:
        mov rdi, r12
        lea rsi, [rbp - 528]
        call Q_push
        mov edi, r14d
        xor esi, esi
        push 8
        pop rdx
        push 14
        pop rcx
        mov r8d, dword[rbp - 96]
        call _ksys_draw_bar
        mov rax, qword[rbp - 528]
        mov rax, qword[rax + 16]
        mov al, byte[rax]
        test al, al
        je kmatrix_LBB2_268
        mov byte[rbp - 48], al
        mov rdi, r13
        mov esi, r14d
        xor edx, edx
        mov ecx, dword[rbp - 120]
        call _ksys_draw_text
        jmp kmatrix_LBB2_268
kmatrix_LBB2_266:
        lea rdi, [STR_ERR_INST_MAIN_MROWALLOC]
        call _ksys_debug_puts
        jmp kmatrix_LBB2_268
kmatrix_LBB2_267:
        lea rdi, [STR_ERR_INST_MAIN_MROWSECALLOC]
        call _ksys_debug_puts
        mov rdi, qword[rbp - 528]
        call free
kmatrix_LBB2_268:
        mov r14, qword[rbp - 184]
        inc r14
        jmp kmatrix_LBB2_227
kmatrix_LBB2_269:
        mov edi, dword[rbp - 68]
        call _ksys_delay
        jmp kmatrix_LBB2_192
kmatrix_LBB2_270:
        xor edi, edi
        xor esi, esi
        mov edx, dword[rbp - 136]
        mov ecx, dword[rbp - 132]
        mov r8d, dword[rbp - 96]
        call _ksys_draw_bar
kmatrix_LBB2_271:
        mov ecx, dword[rbp - 104]
        mov eax, -1879048192
        or ecx, eax
        mov dword[rbp - 64], ecx
        mov ecx, dword[rbp - 108]
        or ecx, eax
        mov dword[rbp - 120], ecx
        xor ecx, ecx
kmatrix_LBB2_272:
        cmp rcx, qword[rbp - 176]
        je kmatrix_LBB2_226
        mov rax, qword[rbp - 168]
        mov r14, qword[rax + 8*rcx]
        mov qword[rbp - 184], rcx
        mov r15d, ecx
        shl r15d, 4
        xor esi, esi
        mov qword[rbp - 88], r14
kmatrix_LBB2_274:
        cmp esi, dword[r14 + 24]
        jae kmatrix_LBB2_287
        mov rdi, r14
        mov dword[rbp - 72], esi
        lea rdx, [rbp - 528]
        call Q_at
        mov rax, qword[rbp - 528]
        mov rcx, qword[rax + 16]
        cmp byte[rcx], 0
        je kmatrix_LBB2_286
        mov ecx, dword[rax]
        test ecx, ecx
        mov r12d, 0
        cmovg r12d, ecx
        imul r14d, r12d, 14
kmatrix_LBB2_277:
        mov edx, dword[rax + 8]
        lea esi, [rdx + rcx]
        movsxd rsi, esi
        cmp r12, rsi
        jge kmatrix_LBB2_281
        cmp r12, rbx
        jge kmatrix_LBB2_281
        mov rax, qword[rax + 16]
        cvtsi2ss xmm0, r12d
        mov al, byte[rax + r12]
        cvtsi2ss xmm1, ecx
        mov byte[rbp - 48], al
        subss xmm0, xmm1
        addss xmm0, dword[kmatrix_LCPI2_0]
        inc edx
        cvtsi2ss xmm1, edx
        divss xmm0, xmm1
        mov edi, dword[rbp - 96]
        mov esi, dword[rbp - 104]
        call getColorBetween
        or eax, -1879048192
        mov rdi, r13
        mov esi, r15d
        mov edx, r14d
        mov ecx, eax
        call _ksys_draw_text
        inc r12
        mov rax, qword[rbp - 528]
        mov ecx, dword[rax]
        add r14d, 14
        jmp kmatrix_LBB2_277
kmatrix_LBB2_280:
        mov rax, qword[rax + 16]
        mov al, byte[rax + r12]
        mov byte[rbp - 48], al
        mov rdi, r13
        mov esi, r15d
        mov edx, r14d
        mov ecx, dword[rbp - 64]
        call _ksys_draw_text
        inc r12
        mov rax, qword[rbp - 528]
        mov ecx, dword[rax]
        add r14d, 14
kmatrix_LBB2_281:
        mov edx, dword[rax + 4]
        add ecx, edx
        dec ecx
        movsxd rdx, ecx
        cmp r12, rdx
        jge kmatrix_LBB2_283
        cmp r12, rbx
        jl kmatrix_LBB2_280
kmatrix_LBB2_283:
        cmp r12d, ecx
        mov r14, qword[rbp - 88]
        jne kmatrix_LBB2_286
        cmp r12, rbx
        jge kmatrix_LBB2_286
        mov rax, qword[rax + 16]
        mov edx, ecx
        mov al, byte[rax + rdx]
        mov byte[rbp - 48], al
        imul edx, ecx, 14
        mov rdi, r13
        mov esi, r15d
        mov ecx, dword[rbp - 120]
        call _ksys_draw_text
kmatrix_LBB2_286:
        mov esi, dword[rbp - 72]
        inc esi
        jmp kmatrix_LBB2_274
kmatrix_LBB2_287:
        mov rcx, qword[rbp - 184]
        inc rcx
        jmp kmatrix_LBB2_272
kmatrix_LBB2_288:
        call _ksys_exec
kmatrix_LBB2_289:
        mov rsp, qword[rbp - 192]
        xor eax, eax
        mov rsp, qword[rbp - 200]
        jmp kmatrix_LBB2_124
kmatrix_LBB2_290:
        call consoleInit
        mov rax, qword[rbp - 64]
        mov rsi, qword[rax]
        mov rdx, qword[rax + 8*rbx]
        lea rdi, [STR_MSG_INVARG_SPEED]
        jmp kmatrix_LBB2_123
kmatrix_LBB2_291:
        call consoleInit
        mov rax, qword[rbp - 64]
        mov rsi, qword[rax]
        mov rdx, qword[rax + 8*r14]
        jmp kmatrix_LBB2_294
kmatrix_LBB2_292:
        call consoleInit
        mov r14, qword[rbp - 64]
        mov rsi, qword[r14]
        mov rdx, qword[r14 + 8*rbx]
        lea rdi, [STR_MSG_UNRARG]
        jmp kmatrix_LBB2_109
kmatrix_LBB2_293:
        call consoleInit
        mov rax, qword[rbp - 64]
        mov rsi, qword[rax]
        mov rdx, qword[rax + 8*rbx]
kmatrix_LBB2_294:
        lea rdi, [STR_MSG_INVARG_COLOR]
        jmp kmatrix_LBB2_123
kmatrix_LBB2_295:
        push 1
        pop rdi
        call exit
rand_r:
        push rbp
        mov rbp, rsp
        imul eax, dword[rand_r_seed], 1103515245
        mov edx, 12345
        add eax, edx
        imul ecx, eax, 1103515245
        add ecx, edx
        shr eax, 6
        and eax, 2096128
        imul esi, ecx, 1103515245
        shr ecx, 16
        mov edi, 1023
        and ecx, edi
        or ecx, eax
        add esi, edx
        shl ecx, 10
        mov dword[rand_r_seed], esi
        mov eax, esi
        shr eax, 16
        and eax, edi
        or eax, ecx
        pop rbp
        ret
writeError:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ksys_debug_puts
_ksys_debug_puts:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call strlen
        push 13
        pop rdi
        push 39
        pop rsi
        mov rdx, rbx
        mov rcx, rax
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp k64_call
writeErrorF:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        lea rdi, [STR_PROGRAM_NAME]
        call strlen
        mov r14, rax
        mov rdi, rbx
        call strlen
        lea r15, [r14 + rax]
        add r15, 5
        movsxd rdi, r15d
        call km_alloc
        test rax, rax
        je kmatrix_LBB6_1
        mov r14, rax
        shl r15, 32
        mov rax, -4294967296
        add rax, r15
        sar rax, 32
        mov byte[r14 + rax], 0
        lea rsi, [kmatrix_L_str_40]
        lea rdx, [STR_PROGRAM_NAME]
        mov rdi, r14
        mov rcx, rbx
        xor eax, eax
        call sprintf
        mov rdi, r14
        call _ksys_debug_puts
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp free
kmatrix_LBB6_1:
        lea rdi, [STR_ERR_INST_WRITEERRORF]
        call _ksys_debug_puts
        mov rdi, rbx
        call _ksys_debug_puts
        lea rdi, [kmatrix_L_str_39]
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ksys_debug_puts
strlen:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
kmatrix_LBB7_1:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne kmatrix_LBB7_1
        pop rbp
        ret
km_alloc:
        mov rdx, rdi
        cmp rdi, 32767
        ja kmatrix_LBB8_1
        mov rdi, rdx
        jmp malloc
kmatrix_LBB8_1:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor ebx, ebx
        push 10
        pop rdi
        push 92
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
sprintf:
        push rbp
        mov rbp, rsp
        sub rsp, 208
        lea r10, [rbp - 208]
        mov qword[r10 + 16], rdx
        mov qword[r10 + 24], rcx
        mov qword[r10 + 32], r8
        mov qword[r10 + 40], r9
        test al, al
        je kmatrix_LBB9_14
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
kmatrix_LBB9_14:
        mov qword[rbp - 16], r10
        lea rax, [rbp + 16]
        mov qword[rbp - 24], rax
        mov rax, 206158430224
        mov qword[rbp - 32], rax
        mov rax, rdi
kmatrix_LBB9_1:
        movzx ecx, byte[rsi]
        cmp ecx, 37
        je kmatrix_LBB9_4
        test ecx, ecx
        jne kmatrix_LBB9_3
        jmp kmatrix_LBB9_12
kmatrix_LBB9_4:
        cmp byte[rsi + 1], 115
        jne kmatrix_LBB9_3
        mov edx, dword[rbp - 32]
        cmp rdx, 40
        ja kmatrix_LBB9_7
        mov rcx, rdx
        add rcx, qword[rbp - 16]
        add edx, 8
        mov dword[rbp - 32], edx
        jmp kmatrix_LBB9_8
kmatrix_LBB9_3:
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp kmatrix_LBB9_1
kmatrix_LBB9_7:
        mov rcx, qword[rbp - 24]
        lea rdx, [rcx + 8]
        mov qword[rbp - 24], rdx
kmatrix_LBB9_8:
        mov rcx, qword[rcx]
kmatrix_LBB9_9:
        mov dl, byte[rcx]
        test dl, dl
        je kmatrix_LBB9_11
        inc rcx
        mov byte[rax], dl
        inc rax
        jmp kmatrix_LBB9_9
kmatrix_LBB9_11:
        add rsi, 2
        jmp kmatrix_LBB9_1
kmatrix_LBB9_12:
        mov byte[rax], 0
        sub eax, edi
        add rsp, 208
        pop rbp
        ret
free:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je kmatrix_LBB10_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp k64_call
kmatrix_LBB10_1:
        pop rbp
        ret
concat:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov r15, rdi
        call strlen
        mov r12, rax
        mov rdi, r14
        call strlen
        mov r13, rax
        lea rdi, [rax + r12]
        inc rdi
        call km_alloc
        test rax, rax
        je kmatrix_LBB11_1
        mov rbx, rax
        inc r13
        mov rdi, rax
        mov rsi, r15
        mov rdx, r12
        call memcpy
        mov rdi, rbx
        add rdi, r12
        mov rsi, r14
        mov rdx, r13
        call memcpy
        jmp kmatrix_LBB11_5
kmatrix_LBB11_1:
        lea rdi, [STR_ERR_INST_CONCAT]
        call _ksys_debug_puts
        push 1
        pop rdi
        call malloc
        test rax, rax
        je kmatrix_LBB11_2
        mov rbx, rax
        mov byte[rax], 0
        jmp kmatrix_LBB11_5
kmatrix_LBB11_2:
        xor ebx, ebx
kmatrix_LBB11_5:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
kmatrix_LBB12_1:
        cmp rdx, rcx
        je kmatrix_LBB12_2
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp kmatrix_LBB12_1
kmatrix_LBB12_2:
        pop rbp
        ret
Q_alloc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15d, esi
        mov r14d, edi
        push 32
        pop rdi
        call malloc
        test rax, rax
        je kmatrix_LBB13_1
        mov rbx, rax
        mov dword[rax + 4], r14d
        and qword[rax + 20], 0
        test r15d, r15d
        jne kmatrix_LBB13_4
        mov eax, 32768
        xor edx, edx
        div r14d
        mov r15d, eax
kmatrix_LBB13_4:
        mov dword[rbx], r15d
        mov dword[rbx + 16], r15d
        imul r14d, r15d
        mov rdi, r14
        call km_alloc
        mov qword[rbx + 8], rax
        test rax, rax
        jne kmatrix_LBB13_7
        lea rdi, [STR_ERR_INST_QUEUE_QALLOCDATA]
        call _ksys_debug_puts
        mov rdi, rbx
        call free
        jmp kmatrix_LBB13_6
kmatrix_LBB13_1:
        lea rdi, [STR_ERR_INST_QUEUE_QALLOCMAIN]
        call _ksys_debug_puts
kmatrix_LBB13_6:
        xor ebx, ebx
kmatrix_LBB13_7:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
Q_free:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi + 8]
        call free
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp free
Q_push:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        mov eax, dword[rdi + 16]
        mov edi, dword[rdi + 24]
        cmp edi, eax
        jne kmatrix_LBB15_1
        mov r15, qword[rbx + 8]
        add edi, dword[rbx]
        imul edi, dword[rbx + 4]
        call km_alloc
        mov qword[rbx + 8], rax
        test rax, rax
        je kmatrix_LBB15_3
        mov r13d, dword[rbx + 20]
        xor r12d, r12d
kmatrix_LBB15_5:
        lea esi, [r12 + r13]
        cmp esi, dword[rbx + 16]
        jae kmatrix_LBB15_6
        mov edx, dword[rbx + 4]
        mov edi, edx
        imul edi, r12d
        inc r12d
        add rdi, qword[rbx + 8]
        imul esi, edx
        add rsi, r15
        call memcpy
        jmp kmatrix_LBB15_5
kmatrix_LBB15_1:
        mov ecx, dword[rbx + 20]
        jmp kmatrix_LBB15_10
kmatrix_LBB15_6:
        xor r13d, r13d
kmatrix_LBB15_7:
        cmp r13d, dword[rbx + 20]
        jae kmatrix_LBB15_9
        lea edi, [r12 + r13]
        mov edx, dword[rbx + 4]
        imul edi, edx
        add rdi, qword[rbx + 8]
        mov esi, edx
        imul esi, r13d
        add rsi, r15
        call memcpy
        inc r13d
        jmp kmatrix_LBB15_7
kmatrix_LBB15_9:
        mov rdi, r15
        call free
        mov eax, dword[rbx + 16]
        mov edi, dword[rbx + 24]
        add eax, dword[rbx]
        mov dword[rbx + 16], eax
        and dword[rbx + 20], 0
        xor ecx, ecx
kmatrix_LBB15_10:
        add edi, ecx
        xor ecx, ecx
        cmp edi, eax
        mov edx, dword[rbx + 4]
        cmovae ecx, eax
        sub edi, ecx
        imul edi, edx
        add rdi, qword[rbx + 8]
        mov rsi, r14
        call memcpy
        inc dword[rbx + 24]
kmatrix_LBB15_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kmatrix_LBB15_3:
        lea rdi, [STR_ERR_INST_QUEUE_QPUSH]
        call _ksys_debug_puts
        mov qword[rbx + 8], r15
        jmp kmatrix_LBB15_11
Q_pop:
        mov eax, dword[rdi + 24]
        test eax, eax
        je kmatrix_LBB16_4
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        test rsi, rsi
        je kmatrix_LBB16_3
        mov edx, dword[rbx + 4]
        mov eax, dword[rbx + 20]
        imul eax, edx
        add rax, qword[rbx + 8]
        mov rdi, rsi
        mov rsi, rax
        call memcpy
        mov eax, dword[rbx + 24]
kmatrix_LBB16_3:
        mov ecx, dword[rbx + 20]
        inc ecx
        xor edx, edx
        cmp ecx, dword[rbx + 16]
        cmovne edx, ecx
        mov dword[rbx + 20], edx
        dec eax
        mov dword[rbx + 24], eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
kmatrix_LBB16_4:
        lea rdi, [STR_ERR_QUEUE_QPOP]
        jmp writeErrorF
Q_front:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 24], 0
        je kmatrix_LBB17_2
        mov edx, dword[rdi + 4]
        mov eax, dword[rdi + 20]
        imul eax, edx
        add rax, qword[rdi + 8]
        mov rdi, rsi
        mov rsi, rax
        pop rbp
        jmp memcpy
kmatrix_LBB17_2:
        lea rdi, [STR_ERR_QUEUE_QFRONT]
        pop rbp
        jmp writeErrorF
Q_size:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 24]
        pop rbp
        ret
Q_clear:
        push rbp
        mov rbp, rsp
        and qword[rdi + 20], 0
        pop rbp
        ret
Q_at:
        push rbp
        mov rbp, rsp
        add esi, dword[rdi + 20]
        mov eax, dword[rdi + 4]
        mov ecx, dword[rdi + 16]
        xor r8d, r8d
        cmp esi, ecx
        cmovae r8d, ecx
        sub esi, r8d
        imul esi, eax
        add rsi, qword[rdi + 8]
        mov rdi, rdx
        mov rdx, rax
        pop rbp
        jmp memcpy
consoleInit:
        push rbp
        mov rbp, rsp
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        xor ecx, ecx
        cmp rax, 1
        sete cl
        mov dword[attached], ecx
        mov rax, qword[STR_PROGRAM_TITLENAME]
        mov qword[caption], rax
        pop rbp
        ret
exit:
        push rbp
        mov rbp, rsp
        movsxd rsi, edi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
kmatrix_LBB22_1:
        jmp kmatrix_LBB22_1
consoleExit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        cmp dword[attached], 0
        jne kmatrix_LBB23_5
        test byte[shell], 1
        jne kmatrix_LBB23_5
        lea rdi, [con_exit.command]
        lea rsi, [kmatrix_L_str_68]
        push 6
        pop rdx
        call memcpy
        mov eax, dword[argc_saved]
        mov rcx, qword[argv_saved]
        mov qword[rbp - 48], rcx
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        mov qword[rbp - 56], rax
        push 6
        pop r12
kmatrix_LBB23_3:
        mov ebx, r12d
        cmp qword[rbp - 56], rcx
        je kmatrix_LBB23_4
        mov rax, qword[rbp - 48]
        mov r13, rcx
        mov r15, qword[rax + 8*rcx]
        mov rdi, r15
        call strlen
        mov r14, rax
        add rax, rbx
        add rax, -4093
        cmp rax, -4097
        jbe kmatrix_LBB23_8
        lea eax, [r12 + 1]
        lea rcx, [con_exit.command]
        mov byte[rbx + rcx], 32
        lea edi, [r12 + 2]
        mov bl, 34
        mov byte[rax + rcx], bl
        add rdi, rcx
        mov rsi, r15
        mov rdx, r14
        call memcpy
        lea eax, [r12 + r14]
        add eax, 2
        lea r12d, [r12 + r14 + 3]
        lea rcx, [con_exit.command]
        mov byte[rax + rcx], bl
        mov rcx, r13
        inc rcx
        jmp kmatrix_LBB23_3
kmatrix_LBB23_4:
        lea rcx, [con_exit.command]
        mov byte[rbx + rcx], 0
        lea rdx, [kmatrix_L_str_69]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call k64_call
        test rax, rax
        js kmatrix_LBB23_8
kmatrix_LBB23_5:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kmatrix_LBB23_8:
        push 1
        pop rdi
        call exit
getColorByID:
        push rbp
        mov rbp, rsp
        cmp edi, 7
        je kmatrix_LBB24_13
        cmp edi, 2
        je kmatrix_LBB24_8
        cmp edi, 3
        je kmatrix_LBB24_9
        cmp edi, 4
        je kmatrix_LBB24_10
        cmp edi, 5
        je kmatrix_LBB24_11
        cmp edi, 6
        je kmatrix_LBB24_12
        xor eax, eax
        cmp edi, 1
        jne kmatrix_LBB24_14
        mov eax, 8388608
        jmp kmatrix_LBB24_14
kmatrix_LBB24_10:
        mov eax, 128
        jmp kmatrix_LBB24_14
kmatrix_LBB24_12:
        mov eax, 32896
        jmp kmatrix_LBB24_14
kmatrix_LBB24_11:
        mov eax, 8388736
        jmp kmatrix_LBB24_14
kmatrix_LBB24_13:
        mov eax, 12632256
        jmp kmatrix_LBB24_14
kmatrix_LBB24_9:
        mov eax, 8421376
        jmp kmatrix_LBB24_14
kmatrix_LBB24_8:
        mov eax, 32768
kmatrix_LBB24_14:
        pop rbp
        ret
getColorBetween:
        push rbp
        mov rbp, rsp
        sub rsp, 12
        mov dword[rbp - 12], edi
        mov dword[rbp - 8], esi
        mov dword[rbp - 4], edi
        xor eax, eax
kmatrix_LBB25_1:
        cmp rax, 4
        je kmatrix_LBB25_2
        movzx ecx, byte[rbp + rax - 8]
        movzx edx, byte[rbp + rax - 12]
        sub ecx, edx
        cvtsi2ss xmm1, ecx
        mulss xmm1, xmm0
        movzx ecx, byte[rbp + rax - 4]
        cvtsi2ss xmm2, ecx
        addss xmm2, xmm1
        cvttss2si ecx, xmm2
        mov byte[rbp + rax - 4], cl
        inc rax
        jmp kmatrix_LBB25_1
kmatrix_LBB25_2:
        mov eax, dword[rbp - 4]
        add rsp, 12
        pop rbp
        ret
console_print:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        mov al, byte[rdi]
        cmp al, 27
        jne kmatrix_LBB26_1
        lea rsi, [kmatrix_L_str_65]
        mov rdi, r15
        call strcmp
        test eax, eax
        je kmatrix_LBB26_6
        lea rsi, [kmatrix_L_str_66]
        mov rdi, r15
        call strcmp
        test eax, eax
        jne kmatrix_LBB26_8
        add r14d, -30
        mov edi, r14d
        call getColorByID
        mov dword[ink], eax
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp console_char
kmatrix_LBB26_1:
        mov rdi, r15
kmatrix_LBB26_2:
        cmp al, 37
        je kmatrix_LBB26_11
        movzx eax, al
        test eax, eax
        jne kmatrix_LBB26_4
        jmp kmatrix_LBB26_14
kmatrix_LBB26_11:
        cmp byte[r15 + 1], 115
        jne kmatrix_LBB26_4
        mov rsi, r15
        sub rsi, rdi
        call write_bytes
        mov rdi, r14
        call write_text
        add r15, 2
        mov r14, rbx
        mov rdi, r15
        jmp kmatrix_LBB26_13
kmatrix_LBB26_4:
        inc r15
kmatrix_LBB26_13:
        mov al, byte[r15]
        jmp kmatrix_LBB26_2
kmatrix_LBB26_14:
        sub r15, rdi
        mov rsi, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp write_bytes
kmatrix_LBB26_6:
        mov byte[shell], 1
        mov edi, 640
        mov esi, 400
        call allocate_frame
        mov edx, dword[height]
        shl edx, 16
        or edx, dword[width]
        push 13
        pop rdi
        push 31
        pop rsi
        mov ecx, 11796672
        xor r8d, r8d
        call k64_call
        test rax, rax
        jne kmatrix_LBB26_15
        mov r15, qword[caption]
        mov rdi, r15
        call strlen
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, r15
        mov rcx, rax
        xor r8d, r8d
        call k64_call
        add r14d, -30
        mov edi, r14d
        call getColorByID
        mov dword[ink], eax
        add ebx, -40
        mov edi, ebx
        call getColorByID
        mov dword[paper], eax
kmatrix_LBB26_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kmatrix_LBB26_15:
        push 1
        pop rdi
        call exit
write_text:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call strlen
        mov rdi, rbx
        mov rsi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp write_bytes
read_numbers:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 12
        mov r9, rdx
        mov r10b, byte[rsi + 2]
        xor eax, eax
        test r10b, r10b
        setne al
        lea r11, [2*rax + 1]
        xor ebx, ebx
        push 10
        pop r14
        xor esi, esi
kmatrix_LBB28_1:
        mov al, byte[rdi]
        cmp rbx, r11
        je kmatrix_LBB28_10
        lea edx, [rax - 58]
        cmp dl, -10
        jb kmatrix_LBB28_13
        inc rdi
        xor r15d, r15d
kmatrix_LBB28_4:
        movzx r12d, al
        mov eax, -2147483601
        sub eax, r12d
        xor edx, edx
        div r14d
        cmp r15d, eax
        ja kmatrix_LBB28_14
        imul eax, r15d, 10
        lea r15d, [rax + r12]
        add r15d, -48
        mov al, byte[rdi]
        lea edx, [rax - 48]
        inc rdi
        cmp dl, 10
        jb kmatrix_LBB28_4
        lea rdx, [rbx + 1]
        cmp rdx, r11
        jae kmatrix_LBB28_8
        cmp al, 44
        je kmatrix_LBB28_9
        jmp kmatrix_LBB28_14
kmatrix_LBB28_8:
        dec rdi
kmatrix_LBB28_9:
        mov dword[rbp + 4*rbx - 44], r15d
        mov rbx, rdx
        jmp kmatrix_LBB28_1
kmatrix_LBB28_10:
        xor esi, esi
        test al, al
        jne kmatrix_LBB28_14
        mov eax, dword[rbp - 44]
        mov dword[r9], eax
        test r10b, r10b
        je kmatrix_LBB28_15
        mov eax, dword[rbp - 40]
        mov dword[rcx], eax
        mov eax, dword[rbp - 36]
        mov dword[r8], eax
        push 3
        jmp kmatrix_LBB28_16
kmatrix_LBB28_13:
        xor esi, esi
        jmp kmatrix_LBB28_14
kmatrix_LBB28_15:
        push 1
kmatrix_LBB28_16:
        pop rsi
kmatrix_LBB28_14:
        mov eax, esi
        add rsp, 12
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
time:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        push 13
        pop rdi
        push 3
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        test rbx, rbx
        je kmatrix_LBB29_2
        mov qword[rbx], rax
kmatrix_LBB29_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
console_char:
        mov edx, edi
        mov esi, dword[cursor_y]
        mov edi, dword[cursor_x]
        cmp esi, 24
        ja kmatrix_LBB30_3
        cmp edi, 79
        ja kmatrix_LBB30_3
        push rbp
        mov rbp, rsp
        shl edi, 3
        shl esi, 4
        mov ecx, dword[ink]
        push 16
        pop r8
        call glyph
        mov edi, dword[cursor_x]
        pop rbp
kmatrix_LBB30_3:
        inc edi
        mov dword[cursor_x], edi
        cmp edi, 80
        jne kmatrix_LBB30_5
        and dword[cursor_x], 0
        inc dword[cursor_y]
kmatrix_LBB30_5:
        ret
_ksys_delay:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, edi
        cmp byte[shell], 0
        je kmatrix_LBB31_1
        mov rsi, qword[frame]
        mov r8d, dword[width]
        mov r9d, dword[height]
        and qword[rsp], 0
        push 1
        pop rdi
        mov edx, 192
        mov ecx, 224
        call k64_call6
        test rax, rax
        js kmatrix_LBB31_14
        mov dword[mask], 17
        push 17
        pop rsi
        jmp kmatrix_LBB31_5
kmatrix_LBB31_1:
        mov dword[rbp - 44], ebx
        xor ebx, ebx
        push 13
        pop r14
        push 28
        pop r15
        push 1
        pop r12
        xor r13d, r13d
kmatrix_LBB31_2:
        mov r9d, dword[height]
        cmp r13, r9
        jae kmatrix_LBB31_3
        add r9d, ebx
        cmp r9d, 64
        push 64
        pop rax
        cmovae r9d, eax
        mov ecx, dword[width]
        imul rcx, r13
        shl rcx, 2
        add rcx, qword[frame]
        and qword[rsp], 0
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        mov r8, r13
        call k64_call6
        add r13, 64
        add ebx, -64
        test rax, rax
        je kmatrix_LBB31_2
kmatrix_LBB31_14:
        push 1
        pop rdi
        call exit
kmatrix_LBB31_3:
        movzx ecx, byte[cursor_hidden]
        xor rcx, 1
        push 13
        pop rdi
        push 28
        pop rsi
        push 2
        pop rdx
        xor r8d, r8d
        call k64_call
        test rax, rax
        jne kmatrix_LBB31_14
        mov esi, dword[mask]
        mov ebx, dword[rbp - 44]
kmatrix_LBB31_5:
        mov edx, ebx
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        test rax, rax
        js kmatrix_LBB31_14
        mov dword[pending], eax
        cmp byte[shell], 1
        jne kmatrix_LBB31_15
        call _ksys_check_event
        cmp eax, 3
        je kmatrix_LBB31_10
        cmp eax, 2
        jne kmatrix_LBB31_15
        cmp dword[scan], 1
        je kmatrix_LBB31_10
kmatrix_LBB31_15:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kmatrix_LBB31_10:
        xor edi, edi
        call exit
calloc:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je kmatrix_LBB32_3
        mov rax, rsi
        mul rdi
        jno kmatrix_LBB32_3
        xor eax, eax
        pop rbp
        ret
kmatrix_LBB32_3:
        imul rsi, rdi
        mov rdi, rsi
        pop rbp
        jmp malloc
_ksys_check_event:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp byte[redraw], 0
        je kmatrix_LBB33_2
        mov byte[redraw], 0
        push 1
        jmp kmatrix_LBB33_14
kmatrix_LBB33_2:
        push 3
        pop rbx
        mov r15, -9223372036854775792
        push 11
        pop r12
        push 2
        pop r13
kmatrix_LBB33_3:
        mov r14d, dword[pending]
        and dword[pending], 0
        test r14, r14
        jne kmatrix_LBB33_5
        mov esi, dword[mask]
        push 15
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        mov r14, rax
kmatrix_LBB33_5:
        test r14, r15
        jne kmatrix_LBB33_16
        cmp byte[saver], 1
        jne kmatrix_LBB33_9
        test r14d, 67108878
        jne kmatrix_LBB33_13
        push 13
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        cmp rax, qword[pointer]
        jne kmatrix_LBB33_13
kmatrix_LBB33_9:
        test r14b, 1
        je kmatrix_LBB33_15
        mov rdi, r13
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call k64_call
        mov dword[scan], edx
        test edx, edx
        je kmatrix_LBB33_3
        and edx, 128
        jne kmatrix_LBB33_3
        push 2
        jmp kmatrix_LBB33_14
kmatrix_LBB33_13:
        push 6
kmatrix_LBB33_14:
        pop rbx
kmatrix_LBB33_16:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kmatrix_LBB33_15:
        xor ebx, ebx
        jmp kmatrix_LBB33_16
_ksys_exec:
        push rbp
        mov rbp, rsp
        lea rdi, [ss_path]
        mov rsi, rdi
        call strcmp
        test eax, eax
        je kmatrix_LBB34_2
        pop rbp
        ret
kmatrix_LBB34_2:
        push 13
        pop rdi
        push 125
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp k64_call
_ksys_draw_bar:
        mov eax, dword[width]
        cmp eax, edi
        jbe kmatrix_LBB35_11
        mov r9d, dword[height]
        sub r9d, esi
        jbe kmatrix_LBB35_11
        mov r10d, eax
        sub r10d, edi
        cmp r10d, edx
        jb kmatrix_LBB35_11
        cmp r9d, ecx
        jb kmatrix_LBB35_11
        push rbp
        mov rbp, rsp
        mov esi, esi
        imul rsi, rax
        shl rsi, 2
        add rsi, qword[frame]
        mov edi, edi
        lea rsi, [rsi + 4*rdi]
        mov edx, edx
        shl rax, 2
        xor edi, edi
kmatrix_LBB35_5:
        cmp edi, ecx
        je kmatrix_LBB35_10
        xor r9d, r9d
kmatrix_LBB35_7:
        cmp rdx, r9
        je kmatrix_LBB35_8
        mov dword[rsi + 4*r9], r8d
        inc r9
        jmp kmatrix_LBB35_7
kmatrix_LBB35_8:
        inc edi
        add rsi, rax
        jmp kmatrix_LBB35_5
kmatrix_LBB35_10:
        pop rbp
kmatrix_LBB35_11:
        ret
_ksys_draw_text:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi]
        and ecx, 16777215
        push 14
        pop r8
        mov edi, esi
        mov esi, edx
        mov edx, eax
        pop rbp
        jmp glyph
malloc:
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
        call k64_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
strcpy:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call strlen
        lea rdx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp memcpy
__k64_start:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 1040
        mov rbx, rdi
        lea r14, [__path]
        push 10
        pop rdi
        push 31
        pop rsi
        mov ecx, 4096
        mov rdx, r14
        xor r8d, r8d
        call km_scalar_call
        test rax, rax
        jns kmatrix_LBB39_2
        mov byte[__path], 0
kmatrix_LBB39_2:
        mov qword[rbp - 1056], r14
        test rbx, rbx
        je kmatrix_LBB39_4
        lea rdi, [__argv]
        mov rsi, rbx
        call strcpy
kmatrix_LBB39_4:
        lea rax, [__argv]
        push 1
        pop rdi
kmatrix_LBB39_5:
        mov cl, byte[rax]
        test cl, cl
        je kmatrix_LBB39_21
        cmp rdi, 128
        jbe kmatrix_LBB39_7
        jmp kmatrix_LBB39_21
kmatrix_LBB39_22:
        mov cl, byte[rax + 1]
        inc rax
kmatrix_LBB39_7:
        cmp cl, 9
        je kmatrix_LBB39_22
        movzx ecx, cl
        cmp ecx, 32
        je kmatrix_LBB39_22
        test ecx, ecx
        je kmatrix_LBB39_21
        mov qword[rbp + 8*rdi - 1056], rax
        inc rdi
        xor edx, edx
        mov rcx, rax
kmatrix_LBB39_11:
        movzx esi, byte[rcx]
        test esi, esi
        je kmatrix_LBB39_20
        test edx, edx
        je kmatrix_LBB39_13
        cmp sil, 34
        jne kmatrix_LBB39_16
        jmp kmatrix_LBB39_18
kmatrix_LBB39_13:
        cmp esi, 34
        je kmatrix_LBB39_18
        cmp esi, 9
        je kmatrix_LBB39_20
        cmp esi, 32
        je kmatrix_LBB39_20
kmatrix_LBB39_16:
        mov byte[rax], sil
        inc rax
        jmp kmatrix_LBB39_19
kmatrix_LBB39_18:
        xor esi, esi
        test edx, edx
        sete sil
        mov edx, esi
kmatrix_LBB39_19:
        inc rcx
        jmp kmatrix_LBB39_11
kmatrix_LBB39_20:
        cmp sil, 1
        sbb rcx, -1
        mov byte[rax], 0
        mov rax, rcx
        jmp kmatrix_LBB39_5
kmatrix_LBB39_21:
        mov eax, edi
        and qword[rbp + 8*rax - 1056], 0
        mov dword[__argc], edi
        lea rsi, [rbp - 1056]
        call main
        add rsp, 1040
        pop rbx
        pop r14
        pop rbp
        ret
allocate_frame:
        push rbp
        mov rbp, rsp
        cmp edi, 16
        jb kmatrix_LBB40_4
        cmp esi, 13
        jbe kmatrix_LBB40_4
        mov dword[width], edi
        mov dword[height], esi
        mov eax, edi
        mov edi, esi
        imul rdi, rax
        shl rdi, 2
        call malloc
        mov qword[frame], rax
        test rax, rax
        je kmatrix_LBB40_4
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp k64_call
kmatrix_LBB40_4:
        push 1
        pop rdi
        call exit
write_bytes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rsi, rsi
        je kmatrix_LBB41_5
        cmp dword[attached], 0
        je kmatrix_LBB41_5
        mov rbx, rsi
        mov r14, rdi
        mov r13d, 512
        push 14
        pop r15
        push 1
        pop r12
kmatrix_LBB41_3:
        cmp rbx, r13
        mov ecx, 512
        cmovb rcx, rbx
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        xor r8d, r8d
        call k64_call
        test rax, rax
        jle kmatrix_LBB41_6
        add r14, rax
        sub rbx, rax
        jne kmatrix_LBB41_3
kmatrix_LBB41_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kmatrix_LBB41_6:
        push 1
        pop rdi
        call exit
glyph:
        mov eax, ecx
        mov r9d, dword[width]
        lea ecx, [r9 - 8]
        cmp ecx, edi
        jb kmatrix_LBB42_12
        lea ecx, [rdx - 127]
        cmp ecx, -95
        jb kmatrix_LBB42_12
        mov ecx, dword[height]
        sub ecx, r8d
        cmp ecx, esi
        jb kmatrix_LBB42_12
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ecx, esi
        imul rcx, r9
        shl rcx, 2
        add rcx, qword[frame]
        mov esi, edi
        lea rsi, [rcx + 4*rsi]
        add edx, -32
        shl rdx, 4
        lea rdi, [video_font]
        add rdi, rdx
        mov dl, byte[shell]
        mov r10d, dword[paper]
        mov r8d, r8d
        shl r9, 2
        xor r11d, r11d
        push 1
        pop rbx
kmatrix_LBB42_4:
        cmp r11, r8
        je kmatrix_LBB42_11
        movzx r14d, byte[rdi + r11]
        xor ecx, ecx
kmatrix_LBB42_6:
        cmp rcx, 8
        je kmatrix_LBB42_7
        mov r15d, ebx
        shl r15d, cl
        and r15d, r14d
        setne r12b
        or r12b, dl
        test r12b, 1
        je kmatrix_LBB42_10
        test r15d, r15d
        mov r15d, r10d
        cmovne r15d, eax
        mov dword[rsi + 4*rcx], r15d
kmatrix_LBB42_10:
        inc rcx
        jmp kmatrix_LBB42_6
kmatrix_LBB42_7:
        inc r11
        add rsi, r9
        jmp kmatrix_LBB42_4
kmatrix_LBB42_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
kmatrix_LBB42_12:
        ret
kmatrix_L_str:
        db 116,117,114,113,117,111,105,115,101,0
kmatrix_L_str_1:
        db 116,117,114,113,111,105,115,101,0
STR_PROGRAM_NAME:
        db 75,77,97,116,114,105,120,0
        align 16
STR_PROGRAM_MOTD:
        db 77,97,116,114,105,120,32,102,111,114,32,75,111,108,105,98,114,105,79,83,0
        align 16
STR_ERR_INST_CONCAT:
        db 91,75,77,97,116,114,105,120,93,32,99,111,110,99,97,116,40,41,58,32,78,111,32,102,114,101,101,32,82,65,77,32,108,101,102,116,44,32,115,116,114,105,110,103,32,99,111,114,114,117,112,116,101,100,46,10,0
        align 16
STR_ERR_INST_WRITEERRORF:
        db 91,75,77,97,116,114,105,120,93,32,119,114,105,116,101,69,114,114,111,114,70,40,41,58,32,65,108,108,111,99,97,116,105,111,110,32,101,114,114,111,114,46,46,46,32,124,32,0
        align 16
STR_ERR_INST_QUEUE_QALLOCMAIN:
        db 91,75,77,97,116,114,105,120,93,32,81,95,97,108,108,111,99,40,41,58,32,81,117,101,117,101,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,46,10,0
        align 16
STR_ERR_INST_QUEUE_QALLOCDATA:
        db 91,75,77,97,116,114,105,120,93,32,81,95,97,108,108,111,99,40,41,58,32,81,117,101,117,101,46,100,97,116,97,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,46,10,0
        align 16
STR_ERR_INST_QUEUE_QPUSH:
        db 91,75,77,97,116,114,105,120,93,32,81,95,112,117,115,104,40,41,58,32,68,97,116,97,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,46,10,0
        align 16
STR_ERR_QUEUE_QPOP:
        db 81,95,112,111,112,40,41,58,32,87,114,111,110,103,32,117,115,101,46,0
        align 16
STR_ERR_QUEUE_QFRONT:
        db 81,95,102,114,111,110,116,40,41,58,32,87,114,111,110,103,32,117,115,101,46,0
        align 16
STR_ERR_CONSOLEINIT:
        db 85,110,97,98,108,101,32,116,111,32,105,110,105,116,105,97,108,105,122,101,32,99,111,110,115,111,108,101,46,0
        align 16
STR_ERR_INST_MAIN_MROWALLOC:
        db 91,75,77,97,116,114,105,120,93,32,77,97,116,114,105,120,82,111,119,32,97,108,108,111,99,97,116,105,111,110,32,101,114,114,111,114,46,10,0
        align 16
STR_ERR_INST_MAIN_MROWSECALLOC:
        db 91,75,77,97,116,114,105,120,93,32,77,97,116,114,105,120,82,111,119,45,62,115,101,113,117,101,110,99,101,32,97,108,108,111,99,97,116,105,111,110,32,101,114,114,111,114,46,10,0
        align 16
STR_ERR_INST_MAIN_TCURALLOC:
        db 91,75,77,97,116,114,105,120,93,32,70,97,105,108,101,100,32,116,111,32,99,114,101,97,116,101,32,116,114,97,110,115,112,97,114,101,110,116,32,99,117,114,115,111,114,46,10,0
        align 16
STR_ERR_MAIN_TCURLOAD:
        db 70,97,105,108,101,100,32,116,111,32,108,111,97,100,32,116,114,97,110,115,112,97,114,101,110,116,32,99,117,114,115,111,114,46,0
        align 16
STR_MSG_HELP_USAGE:
        db 85,115,97,103,101,58,32,37,115,32,91,79,80,84,73,79,78,93,46,46,46,10,0
kmatrix_L_str_2:
        db 83,105,109,117,108,97,116,101,115,32,109,111,118,105,110,103,32,109,97,116,114,105,120,32,108,105,107,101,32,105,110,32,102,97,109,111,117,115,32,102,105,108,109,46,10,10,0
kmatrix_L_str_3:
        db 9,45,70,44,32,45,45,102,111,114,101,103,114,111,117,110,100,9,60,67,79,76,79,82,62,9,115,101,116,32,99,111,108,111,114,32,111,102,32,108,101,116,116,101,114,115,59,10,0
kmatrix_L_str_4:
        db 9,9,9,97,118,97,105,108,97,98,108,101,32,99,111,108,111,114,115,58,32,98,108,97,99,107,44,32,114,101,100,44,32,103,114,101,101,110,44,32,98,114,111,119,110,44,10,0
kmatrix_L_str_5:
        db 9,9,9,98,108,117,101,44,32,112,117,114,112,108,101,44,32,116,117,114,113,111,105,115,101,44,32,119,104,105,116,101,10,0
kmatrix_L_str_6:
        db 9,9,9,111,114,32,40,97,118,97,105,108,97,98,108,101,32,111,110,108,121,32,105,110,32,103,114,97,112,104,105,99,32,109,111,100,101,41,58,10,0
kmatrix_L_str_7:
        db 9,9,9,60,82,44,71,44,66,62,32,32,32,70,111,114,32,101,120,97,109,112,108,101,58,32,39,45,70,32,50,53,53,44,48,44,50,53,53,39,10,0
kmatrix_L_str_8:
        db 9,45,66,44,32,45,45,98,97,99,107,103,114,111,117,110,100,9,60,67,79,76,79,82,62,9,115,101,116,32,99,111,108,111,114,32,111,102,32,98,97,99,107,103,114,111,117,110,100,59,10,0
kmatrix_L_str_9:
        db 9,9,9,60,82,44,71,44,66,62,32,32,32,70,111,114,32,101,120,97,109,112,108,101,58,32,39,45,66,32,50,53,53,44,48,44,50,53,53,39,10,0
kmatrix_L_str_10:
        db 9,45,72,44,32,45,45,104,105,103,104,108,105,103,104,116,9,60,67,79,76,79,82,62,9,115,101,116,32,99,111,108,111,114,32,111,102,32,108,101,97,100,32,115,121,109,98,111,108,115,59,10,0
kmatrix_L_str_11:
        db 9,9,9,60,82,44,71,44,66,62,32,32,32,70,111,114,32,101,120,97,109,112,108,101,58,32,39,45,72,32,50,53,53,44,48,44,50,53,53,39,10,0
kmatrix_L_str_12:
        db 9,45,83,44,32,45,45,115,112,101,101,100,9,60,86,65,76,85,69,62,9,115,101,116,32,115,112,101,101,100,32,111,102,32,102,97,108,108,105,110,103,32,108,101,116,116,101,114,115,59,10,0
kmatrix_L_str_13:
        db 9,9,9,105,116,32,109,117,115,116,32,98,101,32,97,110,32,105,110,116,101,103,101,114,32,97,110,100,32,98,101,32,109,111,114,101,32,116,104,97,110,32,48,59,10,0
kmatrix_L_str_14:
        db 9,9,9,100,101,116,101,114,109,105,110,101,115,32,104,111,119,32,109,97,110,121,32,102,97,108,108,115,32,119,105,108,108,32,98,101,32,112,101,114,32,115,101,99,111,110,100,59,10,0
kmatrix_L_str_15:
        db 9,9,9,110,111,116,105,99,101,58,32,102,111,114,109,117,108,97,32,111,102,32,119,97,105,116,105,110,103,32,105,115,32,102,108,111,111,114,40,49,48,48,32,47,32,115,112,101,101,100,41,44,10,0
kmatrix_L_str_16:
        db 9,9,9,105,116,32,109,101,97,110,115,32,116,104,97,116,32,115,111,109,101,32,115,112,101,101,100,32,118,97,108,117,101,115,32,119,105,108,108,32,103,105,118,101,32,115,97,109,101,32,108,111,111,107,105,110,103,10,0
kmatrix_L_str_17:
        db 9,64,115,115,9,9,114,117,110,32,116,104,105,115,32,112,114,111,103,114,97,109,32,97,115,32,115,99,114,101,101,110,115,97,118,101,114,32,40,110,111,114,109,97,108,108,121,32,121,111,117,32,119,105,108,108,110,39,116,32,110,101,101,100,32,105,116,41,10,0
kmatrix_L_str_18:
        db 9,45,45,99,99,111,112,116,9,9,111,112,116,105,109,105,122,101,32,102,103,46,32,99,111,108,111,114,32,99,104,97,110,103,105,110,103,32,40,119,105,108,108,32,98,101,32,102,97,115,116,101,114,32,98,117,116,32,99,111,117,108,100,32,98,101,32,99,104,97,110,103,101,100,32,110,111,116,32,102,117,108,108,121,41,10,0
kmatrix_L_str_19:
        db 9,45,45,115,104,101,108,108,9,9,114,117,110,32,116,104,105,115,32,112,114,111,103,114,97,109,32,105,110,32,115,104,101,108,108,10,0
kmatrix_L_str_20:
        db 9,45,45,104,101,108,112,9,9,100,105,115,112,108,97,121,32,116,104,105,115,32,104,101,108,112,32,97,110,100,32,101,120,105,116,10,0
kmatrix_L_str_21:
        db 9,45,45,118,101,114,115,105,111,110,9,9,111,117,116,112,117,116,32,118,101,114,115,105,111,110,32,105,110,102,111,114,109,97,116,105,111,110,32,97,110,100,32,101,120,105,116,10,10,0
kmatrix_L_str_22:
        db 73,102,32,112,114,111,103,114,97,109,32,108,97,117,110,99,104,101,100,32,105,110,32,103,114,97,112,104,105,99,97,108,32,109,111,100,101,44,32,121,111,117,32,99,97,110,32,100,111,32,116,104,105,115,58,10,0
kmatrix_L_str_23:
        db 9,91,49,93,45,91,56,93,32,102,111,114,32,99,111,108,111,114,32,99,104,97,110,103,105,110,103,10,0
kmatrix_L_str_24:
        db 9,91,126,93,32,45,45,32,115,119,105,116,99,104,32,119,104,97,116,32,116,111,32,99,104,97,110,103,101,32,40,70,71,47,66,71,47,72,76,41,10,0
kmatrix_L_str_25:
        db 9,91,43,93,47,91,45,93,32,102,111,114,32,115,112,101,101,100,32,99,104,97,110,103,105,110,103,32,40,116,104,101,114,101,32,105,115,32,53,32,109,111,100,101,115,41,10,0
kmatrix_L_str_26:
        db 9,91,69,83,67,93,32,45,45,32,99,108,111,115,101,32,116,104,105,115,32,112,114,111,103,114,97,109,10,10,0
kmatrix_L_str_27:
        db 68,101,102,97,117,108,116,115,32,119,104,101,110,32,110,111,116,104,105,110,103,32,104,97,115,32,111,118,101,114,114,105,100,101,110,58,10,0
kmatrix_L_str_28:
        db 9,45,45,102,111,114,101,103,114,111,117,110,100,32,103,114,101,101,110,10,0
kmatrix_L_str_29:
        db 9,45,45,98,97,99,107,103,114,111,117,110,100,32,98,108,97,99,107,10,0
kmatrix_L_str_30:
        db 9,45,45,104,105,103,104,108,105,103,104,116,32,119,104,105,116,101,10,0
kmatrix_L_str_31:
        db 9,45,45,115,112,101,101,100,32,49,48,10,0
        align 16
STR_MSG_HELP:
        dq kmatrix_L_str_2
        dq kmatrix_L_str_3
        dq kmatrix_L_str_4
        dq kmatrix_L_str_5
        dq kmatrix_L_str_6
        dq kmatrix_L_str_7
        dq kmatrix_L_str_8
        dq kmatrix_L_str_4
        dq kmatrix_L_str_5
        dq kmatrix_L_str_6
        dq kmatrix_L_str_9
        dq kmatrix_L_str_10
        dq kmatrix_L_str_4
        dq kmatrix_L_str_5
        dq kmatrix_L_str_6
        dq kmatrix_L_str_11
        dq kmatrix_L_str_12
        dq kmatrix_L_str_13
        dq kmatrix_L_str_14
        dq kmatrix_L_str_15
        dq kmatrix_L_str_16
        dq kmatrix_L_str_17
        dq kmatrix_L_str_18
        dq kmatrix_L_str_19
        dq kmatrix_L_str_20
        dq kmatrix_L_str_21
        dq kmatrix_L_str_22
        dq kmatrix_L_str_23
        dq kmatrix_L_str_24
        dq kmatrix_L_str_25
        dq kmatrix_L_str_26
        dq kmatrix_L_str_27
        dq kmatrix_L_str_28
        dq kmatrix_L_str_29
        dq kmatrix_L_str_30
        dq kmatrix_L_str_31
kmatrix_L_str_32:
        db 75,77,97,116,114,105,120,32,49,46,50,10,0
kmatrix_L_str_33:
        db 67,111,112,121,114,105,103,104,116,32,40,67,41,32,50,48,50,49,45,50,48,50,50,32,86,105,116,97,108,105,121,32,75,114,121,108,111,118,10,0
kmatrix_L_str_34:
        db 76,105,99,101,110,115,101,32,71,80,76,118,51,43,58,32,71,78,85,32,71,80,76,32,118,101,114,115,105,111,110,32,51,32,111,114,32,108,97,116,101,114,32,60,104,116,116,112,115,58,47,47,103,110,117,46,111,114,103,47,108,105,99,101,110,115,101,115,47,103,112,108,46,104,116,109,108,62,46,10,0
kmatrix_L_str_35:
        db 84,104,105,115,32,105,115,32,102,114,101,101,32,115,111,102,116,119,97,114,101,58,32,121,111,117,32,97,114,101,32,102,114,101,101,32,116,111,32,99,104,97,110,103,101,32,97,110,100,32,114,101,100,105,115,116,114,105,98,117,116,101,32,105,116,46,10,0
kmatrix_L_str_36:
        db 84,104,105,115,32,112,114,111,103,114,97,109,32,99,111,109,101,115,32,119,105,116,104,32,65,66,83,79,76,85,84,69,76,89,32,78,79,32,87,65,82,82,65,78,84,89,46,10,10,0
kmatrix_L_str_37:
        db 73,116,32,105,115,32,105,110,32,110,111,32,119,97,121,32,97,102,102,105,108,105,97,116,101,100,32,105,110,32,97,110,121,32,119,97,121,32,119,105,116,104,32,116,104,101,32,109,111,118,105,101,32,34,84,104,101,32,77,97,116,114,105,120,34,44,32,34,87,97,114,110,101,114,32,66,114,111,115,34,32,110,111,114,32,97,110,121,32,111,102,32,105,116,115,32,97,102,102,105,108,105,97,116,101,115,32,105,110,32,97,110,121,32,119,97,121,46,10,10,0
kmatrix_L_str_38:
        db 87,114,105,116,116,101,110,32,98,121,32,86,105,116,97,108,105,121,32,75,114,121,108,111,118,46,10,0
        align 16
STR_MSG_VERSION:
        dq kmatrix_L_str_32
        dq kmatrix_L_str_33
        dq kmatrix_L_str_34
        dq kmatrix_L_str_35
        dq kmatrix_L_str_36
        dq kmatrix_L_str_37
        dq kmatrix_L_str_38
        align 16
STR_MSG_NOARG:
        db 37,115,58,32,111,112,116,105,111,110,32,39,37,115,39,32,114,101,113,117,105,114,101,115,32,97,110,32,97,114,103,117,109,101,110,116,10,0
        align 16
STR_MSG_HELPADVICE:
        db 84,114,121,32,39,37,115,32,45,45,104,101,108,112,39,32,102,111,114,32,109,111,114,101,32,105,110,102,111,114,109,97,116,105,111,110,46,10,0
        align 16
STR_MSG_INVARG_COLOR:
        db 37,115,58,32,105,110,118,97,108,105,100,32,99,111,108,111,114,58,32,39,37,115,39,10,0
        align 16
STR_MSG_INVARG_SPEED:
        db 37,115,58,32,105,110,118,97,108,105,100,32,115,112,101,101,100,58,32,39,37,115,39,10,0
        align 16
STR_MSG_UNRARG:
        db 37,115,58,32,117,110,114,101,99,111,103,110,105,122,101,100,32,111,112,116,105,111,110,32,39,37,115,39,10,0
        align 16
STR_MSG_CON_RGB:
        db 37,115,58,32,105,116,39,115,32,110,111,116,32,97,108,108,111,119,101,100,32,116,111,32,115,101,116,32,82,71,66,45,99,111,108,111,114,32,105,110,32,99,111,110,115,111,108,101,32,109,111,100,101,10,0
        align 16
STR_MSG_CON_SS:
        db 37,115,58,32,105,116,39,115,32,110,111,116,32,97,108,108,111,119,101,100,32,116,111,32,114,117,110,32,105,110,32,64,115,115,32,109,111,100,101,32,105,110,32,99,111,110,115,111,108,101,32,109,111,100,101,10,0
ss_path:
        db 47,115,121,115,47,64,115,115,0
kmatrix_L_str_39:
        db 10,0
kmatrix_L_str_40:
        db 91,37,115,93,32,37,115,10,0
kmatrix_L_str_41:
        db 32,45,45,32,0
kmatrix_L_str_42:
        db 45,45,104,101,108,112,0
kmatrix_L_str_43:
        db 45,104,0
kmatrix_L_str_44:
        db 45,45,118,101,114,115,105,111,110,0
kmatrix_L_str_45:
        db 45,45,102,111,114,101,103,114,111,117,110,100,0
kmatrix_L_str_46:
        db 45,70,0
kmatrix_L_str_47:
        db 98,108,97,99,107,0
kmatrix_L_str_48:
        db 114,101,100,0
kmatrix_L_str_49:
        db 103,114,101,101,110,0
kmatrix_L_str_50:
        db 98,114,111,119,110,0
kmatrix_L_str_51:
        db 98,108,117,101,0
kmatrix_L_str_52:
        db 112,117,114,112,108,101,0
kmatrix_L_str_53:
        db 119,104,105,116,101,0
kmatrix_L_str_54:
        db 37,100,44,37,100,44,37,100,0
kmatrix_L_str_55:
        db 45,45,98,97,99,107,103,114,111,117,110,100,0
kmatrix_L_str_56:
        db 45,66,0
kmatrix_L_str_57:
        db 45,45,104,105,103,104,108,105,103,104,116,0
kmatrix_L_str_58:
        db 45,72,0
kmatrix_L_str_59:
        db 45,45,115,112,101,101,100,0
kmatrix_L_str_60:
        db 45,83,0
kmatrix_L_str_61:
        db 37,100,0
kmatrix_L_str_62:
        db 45,45,115,104,101,108,108,0
kmatrix_L_str_63:
        db 64,115,115,0
kmatrix_L_str_64:
        db 45,45,99,99,111,112,116,0
        align 16
kmatrix_L__const_km_source_main_delayTypes:
        dd 33
        dd 22
        dd 10
        dd 4
        dd 1
kmatrix_L_str_65:
        db 27,91,37,100,59,37,100,109,0
kmatrix_L_str_66:
        db 27,91,37,100,109,37,99,0
kmatrix_L_str_68:
        db 45,45,101,120,101,99,0
kmatrix_L_str_69:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
        align 16
video_font:
        db 16 dup 0
        db 0,0,16,16,16,16,16,16,16,0,16,16,0,0,0,0
        db 0
        db 0
        db 36
        db 36
        db 36
        db 11 dup 0
        db 0,0,0,36,36,126,36,36,126,36,36,0,0,0,0,0
        db 0,16,124,146,18,18,124,144,144,144,146,124,16,0,0,0
        db 0,0,6,137,73,38,16,8,100,146,144,96,0,0,0,0
        db 0,0,24,36,36,20,8,148,82,34,34,220,0,0,0,0
        db 0
        db 48
        db 48
        db 16
        db 8
        db 11 dup 0
        db 0,32,16,16,8,8,8,8,8,8,16,16,32,0,0,0
        db 0,4,8,8,16,16,16,16,16,16,8,8,4,0,0,0
        db 0,0,0,0,0,36,24,126,24,36,0,0,0,0,0,0
        db 0,0,0,0,16,16,16,254,16,16,16,0,0,0,0,0
        db 0,0,0,0,0,0,0,0,0,0,24,24,8,4,0,0
        db 0,0,0,0,0,0,0,126
        db 8 dup 0
        db 0,0,0,0,0,0,0,0,0,0,24,24,0,0,0,0
        db 0,64,64,32,32,16,16,8,8,4,4,2,2,0,0,0
        db 0,0,24,36,66,66,66,66,66,66,36,24,0,0,0,0
        db 0,0,16,24,20,16,16,16,16,16,16,16,0,0,0,0
        db 0,0,60,66,66,64,32,16,8,4,2,126,0,0,0,0
        db 0,0,60,66,64,64,56,64,64,64,66,60,0,0,0,0
        db 0,0,32,48,40,36,34,126,32,32,32,32,0,0,0,0
        db 0,0,62,2,2,26,38,66,64,64,34,28,0,0,0,0
        db 0,0,56,4,2,2,58,70,66,66,66,60,0,0,0,0
        db 0,0,126,64,64,32,32,16,16,8,8,8,0,0,0,0
        db 0,0,60,66,66,66,60,66,66,66,66,60,0,0,0,0
        db 0,0,60,66,66,66,98,92,64,64,32,28,0,0,0,0
        db 0,0,0,0,0,0,24,24,0,0,24,24,0,0,0,0
        db 0,0,0,0,0,0,24,24,0,0,24,24,8,4,0,0
        db 0,0,64,32,16,8,4,4,8,16,32,64,0,0,0,0
        db 0,0,0,0,0,0,126,0,0,126,0,0,0,0,0,0
        db 0,0,4,8,16,32,64,64,32,16,8,4,0,0,0,0
        db 0,0,60,66,66,64,32,16,8,0,8,8,0,0,0,0
        db 0,0,0,0,60,66,185,165,165,89,2,60,0,0,0,0
        db 0,0,24,24,36,36,66,66,126,66,66,66,0,0,0,0
        db 0,0,62,66,66,66,62,66,66,66,66,62,0,0,0,0
        db 0,0,56,68,2,2,2,2,2,2,68,56,0,0,0,0
        db 0,0,30,34,66,66,66,66,66,66,34,30,0,0,0,0
        db 0,0,126,2,2,2,30,2,2,2,2,126,0,0,0,0
        db 0,0,252,4,4,4,60,4,4,4,4,4,0,0,0,0
        db 0,0,56,68,2,2,2,98,66,66,100,88,0,0,0,0
        db 0,0,66,66,66,66,126,66,66,66,66,66,0,0,0,0
        db 0,0,124,16,16,16,16,16,16,16,16,124,0,0,0,0
        db 0,0,112,32,32,32,32,32,32,34,34,28,0,0,0,0
        db 0,0,66,34,18,10,6,6,10,18,34,66,0,0,0,0
        db 0,0,2,2,2,2,2,2,2,2,2,126,0,0,0,0
        db 0,0,130,198,170,170,146,146,130,130,130,130,0,0,0,0
        db 0,0,130,134,138,138,146,146,162,162,194,130,0,0,0,0
        db 0,0,60,66,66,66,66,66,66,66,66,60,0,0,0,0
        db 0,0,62,66,66,66,66,62,2,2,2,2,0,0,0,0
        db 0,0,60,66,66,66,66,66,66,82,98,60,192,0,0,0
        db 0,0,62,66,66,66,62,18,34,34,66,66,0,0,0,0
        db 0,0,60,66,2,2,60,64,64,64,66,60,0,0,0,0
        db 0,0,254,16,16,16,16,16,16,16,16,16,0,0,0,0
        db 0,0,66,66,66,66,66,66,66,66,66,60,0,0,0,0
        db 0,0,130,130,130,130,68,68,40,40,16,16,0,0,0,0
        db 0,0,130,130,130,130,146,146,170,170,68,68,0,0,0,0
        db 0,0,66,66,36,36,24,24,36,36,66,66,0,0,0,0
        db 0,0,130,130,68,68,40,40,16,16,16,16,0,0,0,0
        db 0,0,254,64,32,32,16,16,8,8,4,254,0,0,0,0
        db 0,60,4,4,4,4,4,4,4,4,4,4,60,0,0,0
        db 0,2,2,4,4,8,8,16,16,32,32,64,64,0,0,0
        db 0,60,32,32,32,32,32,32,32,32,32,32,60,0,0,0
        db 0
        db 0
        db 16
        db 40
        db 68
        db 130
        db 10 dup 0
        db 0,0,0,0,0,0,0,0,0,0,0,126,0,0,0,0
        db 0
        db 24
        db 24
        db 16
        db 32
        db 11 dup 0
        db 0,0,0,0,0,60,64,64,124,66,98,92,0,0,0,0
        db 0,0,2,2,2,58,70,66,66,66,70,58,0,0,0,0
        db 0,0,0,0,0,60,66,2,2,2,66,60,0,0,0,0
        db 0,0,64,64,64,92,98,66,66,66,98,92,0,0,0,0
        db 0,0,0,0,0,60,66,66,126,2,2,60,0,0,0,0
        db 0,0,112,72,8,8,62,8,8,8,8,8,0,0,0,0
        db 0,0,0,0,0,92,34,34,34,28,2,60,66,66,60,0
        db 0,0,2,2,2,58,70,66,66,66,66,66,0,0,0,0
        db 0,0,16,16,0,24,16,16,16,16,16,124,0,0,0,0
        db 0,0,32,32,0,56,32,32,32,32,32,32,34,34,28,0
        db 0,0,2,2,2,66,34,18,14,18,34,66,0,0,0,0
        db 0,0,24,16,16,16,16,16,16,16,16,124,0,0,0,0
        db 0,0,0,0,0,110,146,146,146,146,146,146,0,0,0,0
        db 0,0,0,0,0,58,70,66,66,66,66,66,0,0,0,0
        db 0,0,0,0,0,60,66,66,66,66,66,60,0,0,0,0
        db 0,0,0,0,0,58,70,66,66,66,70,58,2,2,2,0
        db 0,0,0,0,0,92,98,66,66,66,98,92,64,64,64,0
        db 0,0,0,0,0,118,76,4,4,4,4,4,0,0,0,0
        db 0,0,0,0,0,60,66,2,60,64,66,60,0,0,0,0
        db 0,0,0,8,8,62,8,8,8,8,72,48,0,0,0,0
        db 0,0,0,0,0,66,66,66,66,66,98,92,0,0,0,0
        db 0,0,0,0,0,130,130,68,68,40,40,16,0,0,0,0
        db 0,0,0,0,0,130,146,146,170,170,68,68,0,0,0,0
        db 0,0,0,0,0,66,66,36,24,36,66,66,0,0,0,0
        db 0,0,0,0,0,130,130,68,68,40,40,16,16,10,4,0
        db 0,0,0,0,0,126,32,16,8,4,2,126,0,0,0,0
        db 0,96,16,16,16,16,12,12,16,16,16,16,96,0,0,0
        db 0,16,16,16,16,16,16,16,16,16,16,16,16,0,0,0
        db 0,6,8,8,8,8,48,48,8,8,8,8,6,0,0,0
        db 0
        db 0
        db 76
        db 90
        db 50
        db 11 dup 0
virtual at 0x100600000
        align 4
argc_saved:
        rb 4
        align 8
argv_saved:
        rb 8
        align 4
rand_r_seed:
        dd 0
        align 8
STR_PROGRAM_TITLENAME:
        dq 0
        align 16
__path:
        rb 4096
        align 16
__argv:
        rb 4096
        align 4
__argc:
        dd 0
        align 4
attached:
        rb 4
        align 8
caption:
        rb 8
        align 4
shell:
        rb 1
        align 16
con_exit.command:
        rb 4096
        align 4
width:
        rb 4
        align 4
height:
        rb 4
        align 4
ink:
        rb 4
        align 4
paper:
        rb 4
        align 8
frame:
        rb 8
        align 4
cursor_y:
        rb 4
        align 4
cursor_x:
        rb 4
        align 4
mask:
        rb 4
        align 4
cursor_hidden:
        rb 1
        align 4
pending:
        rb 4
        align 4
scan:
        rb 4
        align 4
redraw:
        rb 1
        align 4
saver:
        rb 1
        align 8
pointer:
        rb 8
end virtual
