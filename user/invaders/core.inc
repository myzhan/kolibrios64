; Generated native x86-64 assembly.
        align 16
invaders_LCPI0_0:
        db 4
        db 4
        db 4
        db 4
        db 4
        db 3
        db 3
        db 3
        db 3
        db 3
        db 2
        db 2
        db 2
        db 2
        db 2
        db 1
        align 16, 0x90
invaders_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        xor edx, edx
        mov eax, 8
        mov ecx, dword[generator]
        lea r8, [stars]
        align 16, 0x90
invaders_LBB0_1:
        xor edx, ecx
        imul ecx, edx, 214013
        xor ecx, -559038737
        rol ecx, 9
        mov edx, ecx
        shr edx, 16
        and edx, 3
        cmp edx, 1
        adc edx, 0
        mov dword[rax + r8], edx
        xor edx, ecx
        imul ecx, edx, 214013
        xor ecx, -559038737
        rol ecx, 9
        mov edx, ecx
        shr edx, 16
        and edx, 639
        inc edx
        mov dword[rax + r8 - 8], edx
        xor edx, ecx
        imul ecx, edx, 214013
        xor ecx, -559038737
        rol ecx, 9
        mov edx, ecx
        shr edx, 16
        and edx, 479
        inc edx
        mov dword[rax + r8 - 4], edx
        add rax, 12
        cmp rax, 2720
        jne invaders_LBB0_1
        mov dword[generator], ecx
        mov r13d, 16777215
        lea r14, [frame]
invaders_LBB0_3:
        xorps xmm1, xmm1
        align 16, 0x90
invaders_LBB0_4:
        mov r9d, dword[mode]
        cmp r9d, 3
        je invaders_LBB0_385
        mov eax, 5
        align 16, 0x90
invaders_LBB0_6:
        movups dqword[r14 + 4*rax - 20], xmm1
        mov qword[r14 + 4*rax - 4], 0
        add rax, 6
        cmp rax, 307205
        jne invaders_LBB0_6
        mov rax, -12
        mov ecx, dword[generator]
        jmp invaders_LBB0_8
        align 16, 0x90
invaders_LBB0_13:
        add rax, 12
        cmp rax, 2700
        jae invaders_LBB0_14
invaders_LBB0_8:
        mov esi, dword[rax + r8 + 20]
        mov edi, dword[rax + r8 + 12]
        add edi, esi
        mov dword[rax + r8 + 12], edi
        cmp edi, 639
        jle invaders_LBB0_9
        mov dword[rax + r8 + 12], 1
        xor esi, ecx
        imul edx, esi, 214013
        xor edx, -559038737
        rol edx, 9
        mov ecx, edx
        shr ecx, 16
        and ecx, 32767
        xor ecx, edx
        and edx, 479
        inc edx
        mov dword[rax + r8 + 16], edx
        imul ecx, ecx, 214013
        xor ecx, -559038737
        rol ecx, 9
        mov dword[generator], ecx
        mov esi, ecx
        shr esi, 16
        and esi, 3
        cmp esi, 1
        adc esi, 0
        mov dword[rax + r8 + 20], esi
        mov edi, 1
        cmp edx, 479
        jg invaders_LBB0_13
        jmp invaders_LBB0_12
        align 16, 0x90
invaders_LBB0_9:
        mov edx, dword[rax + r8 + 16]
        cmp edx, 479
        jg invaders_LBB0_13
invaders_LBB0_12:
        imul esi, esi, 4144959
        add esi, 4144959
        lea edx, [rdx + 4*rdx]
        shl edx, 7
        add edx, edi
        movsxd rdx, edx
        mov dword[r14 + 4*rdx], esi
        jmp invaders_LBB0_13
        align 16, 0x90
invaders_LBB0_14:
        cmp r9d, 3
        jle invaders_LBB0_15
        cmp r9d, 5
        jg invaders_LBB0_37
        cmp r9d, 4
        je invaders_LBB0_130
        cmp r9d, 5
        jne invaders_LBB0_323
        lea rax, [frame+102644]
        xor ecx, ecx
        lea rdx, [sprites+211500]
        jmp invaders_LBB0_30
        align 16, 0x90
invaders_LBB0_151:
        inc rcx
        add rax, 2560
        add rdx, rsi
        add rdx, 4
        cmp rcx, 34
        je invaders_LBB0_152
invaders_LBB0_30:
        xor esi, esi
        jmp invaders_LBB0_31
        align 16, 0x90
invaders_LBB0_36:
        add rsi, 8
invaders_LBB0_31:
        mov edi, dword[rdx + rsi]
        and edi, r13d
        cmp edi, 16777215
        je invaders_LBB0_33
        mov dword[rax + rsi - 4], edi
invaders_LBB0_33:
        cmp rsi, 2064
        je invaders_LBB0_151
        mov edi, dword[rdx + rsi + 4]
        and edi, r13d
        cmp edi, 16777215
        je invaders_LBB0_36
        mov dword[rax + rsi], edi
        jmp invaders_LBB0_36
        align 16, 0x90
invaders_LBB0_15:
        test r9d, r9d
        je invaders_LBB0_47
        cmp r9d, 1
        je invaders_LBB0_245
        cmp r9d, 2
        jne invaders_LBB0_323
        lea rax, [frame+461404]
        xor ecx, ecx
        lea rdx, [sprites+429012]
        jmp invaders_LBB0_19
        align 16, 0x90
invaders_LBB0_315:
        inc rcx
        add rax, 2560
        add rdx, rsi
        add rdx, 4
        cmp rcx, 40
        je invaders_LBB0_316
invaders_LBB0_19:
        xor esi, esi
        jmp invaders_LBB0_20
        align 16, 0x90
invaders_LBB0_25:
        add rsi, 8
invaders_LBB0_20:
        mov edi, dword[rdx + rsi]
        and edi, r13d
        cmp edi, 16777215
        je invaders_LBB0_22
        mov dword[rax + rsi - 4], edi
invaders_LBB0_22:
        cmp rsi, 1272
        je invaders_LBB0_315
        mov edi, dword[rdx + rsi + 4]
        and edi, r13d
        cmp edi, 16777215
        je invaders_LBB0_25
        mov dword[rax + rsi], edi
        jmp invaders_LBB0_25
invaders_LBB0_37:
        cmp r9d, 6
        je invaders_LBB0_307
        cmp r9d, 7
        jne invaders_LBB0_323
        mov dword[rbp - 48], r9d
        lea rax, [frame+102644]
        xor ecx, ecx
        lea rdx, [sprites+211500]
        lea r9, [invaders_L_str_1]
        jmp invaders_LBB0_40
        align 16, 0x90
invaders_LBB0_199:
        inc rcx
        add rax, 2560
        add rdx, rsi
        add rdx, 4
        cmp rcx, 34
        je invaders_LBB0_200
invaders_LBB0_40:
        xor esi, esi
        jmp invaders_LBB0_41
        align 16, 0x90
invaders_LBB0_46:
        add rsi, 8
invaders_LBB0_41:
        mov edi, dword[rdx + rsi]
        and edi, r13d
        cmp edi, 16777215
        je invaders_LBB0_43
        mov dword[rax + rsi - 4], edi
invaders_LBB0_43:
        cmp rsi, 2064
        je invaders_LBB0_199
        mov edi, dword[rdx + rsi + 4]
        and edi, r13d
        cmp edi, 16777215
        je invaders_LBB0_46
        mov dword[rax + rsi], edi
        jmp invaders_LBB0_46
invaders_LBB0_47:
        lea rax, [frame+205004]
        xor ecx, ecx
        lea rdx, [sprites+83392]
        jmp invaders_LBB0_48
        align 16, 0x90
invaders_LBB0_54:
        inc rcx
        add rax, 2560
        add rdx, rsi
        cmp rcx, 38
        je invaders_LBB0_55
invaders_LBB0_48:
        xor esi, esi
        jmp invaders_LBB0_49
        align 16, 0x90
invaders_LBB0_53:
        add rsi, 8
        cmp rsi, 2160
        je invaders_LBB0_54
invaders_LBB0_49:
        mov edi, dword[rdx + rsi]
        and edi, r13d
        cmp edi, 16777215
        je invaders_LBB0_51
        mov dword[rax + rsi - 4], edi
invaders_LBB0_51:
        mov edi, dword[rdx + rsi + 4]
        and edi, r13d
        cmp edi, 16777215
        je invaders_LBB0_53
        mov dword[rax + rsi], edi
        jmp invaders_LBB0_53
invaders_LBB0_55:
        mov eax, dword[menu]
        lea rcx, [frame+512120]
        xor edx, edx
        lea rsi, [sprites+32272]
        jmp invaders_LBB0_56
        align 16, 0x90
invaders_LBB0_61:
        inc rdx
        add rcx, 2560
        add rsi, rdi
        cmp rdx, 18
        je invaders_LBB0_62
invaders_LBB0_56:
        mov r8d, -610
        xor edi, edi
        jmp invaders_LBB0_57
        align 16, 0x90
invaders_LBB0_60:
        add rdi, 4
        inc r8d
        cmp rdi, 880
        je invaders_LBB0_61
invaders_LBB0_57:
        cmp r8d, -640
        jb invaders_LBB0_60
        mov r10d, dword[rsi + rdi]
        mov r9d, r10d
        and r9d, 16777215
        cmp r9d, 16777215
        je invaders_LBB0_60
        movzx r10d, r10b
        shl r10d, 16
        mov r11d, r9d
        shr r11d, 8
        or r11d, r10d
        test eax, eax
        cmovne r11d, r9d
        mov dword[rcx + rdi], r11d
        jmp invaders_LBB0_60
invaders_LBB0_62:
        lea rcx, [frame+640320]
        xor edx, edx
        lea rsi, [sprites+48112]
        jmp invaders_LBB0_63
        align 16, 0x90
invaders_LBB0_68:
        inc rdx
        add rcx, 2560
        add rsi, rdi
        cmp rdx, 18
        je invaders_LBB0_69
invaders_LBB0_63:
        mov r8d, -560
        xor edi, edi
        jmp invaders_LBB0_64
        align 16, 0x90
invaders_LBB0_67:
        add rdi, 4
        inc r8d
        cmp rdi, 540
        je invaders_LBB0_68
invaders_LBB0_64:
        cmp r8d, -640
        jb invaders_LBB0_67
        mov r10d, dword[rsi + rdi]
        mov r9d, r10d
        and r9d, 16777215
        cmp r9d, 16777215
        je invaders_LBB0_67
        movzx r10d, r10b
        shl r10d, 16
        mov r11d, r9d
        shr r11d, 8
        or r11d, r10d
        cmp eax, 1
        cmovne r11d, r9d
        mov dword[rcx + rdi], r11d
        jmp invaders_LBB0_67
invaders_LBB0_69:
        lea rcx, [frame+768480]
        xor edx, edx
        lea rsi, [sprites+57832]
        jmp invaders_LBB0_70
        align 16, 0x90
invaders_LBB0_75:
        inc rdx
        add rcx, 2560
        add rsi, rdi
        cmp rdx, 18
        je invaders_LBB0_76
invaders_LBB0_70:
        mov r8d, -520
        xor edi, edi
        jmp invaders_LBB0_71
        align 16, 0x90
invaders_LBB0_74:
        add rdi, 4
        inc r8d
        cmp rdi, 980
        je invaders_LBB0_75
invaders_LBB0_71:
        cmp r8d, -640
        jb invaders_LBB0_74
        mov r10d, dword[rsi + rdi]
        mov r9d, r10d
        and r9d, 16777215
        cmp r9d, 16777215
        je invaders_LBB0_74
        movzx r10d, r10b
        shl r10d, 16
        mov r11d, r9d
        shr r11d, 8
        or r11d, r10d
        cmp eax, 2
        cmovne r11d, r9d
        mov dword[rcx + rdi], r11d
        jmp invaders_LBB0_74
invaders_LBB0_76:
        lea rcx, [frame+896600]
        xor edx, edx
        lea rsi, [sprites+75472]
        jmp invaders_LBB0_77
        align 16, 0x90
invaders_LBB0_82:
        inc rdx
        add rcx, 2560
        add rsi, rdi
        cmp rdx, 18
        je invaders_LBB0_83
invaders_LBB0_77:
        mov r8d, -490
        xor edi, edi
        jmp invaders_LBB0_78
        align 16, 0x90
invaders_LBB0_81:
        add rdi, 4
        inc r8d
        cmp rdi, 440
        je invaders_LBB0_82
invaders_LBB0_78:
        cmp r8d, -640
        jb invaders_LBB0_81
        mov r10d, dword[rsi + rdi]
        mov r9d, r10d
        and r9d, 16777215
        cmp r9d, 16777215
        je invaders_LBB0_81
        movzx r10d, r10b
        shl r10d, 16
        mov r11d, r9d
        shr r11d, 8
        or r11d, r10d
        cmp eax, 3
        cmovne r11d, r9d
        mov dword[rcx + rdi], r11d
        jmp invaders_LBB0_81
invaders_LBB0_83:
        mov eax, dword[intro]
        cmp eax, 199
        jg invaders_LBB0_85
        cmp eax, -1
        lea eax, [rax + 1]
        mov dword[intro], eax
        jl invaders_LBB0_373
invaders_LBB0_85:
        mov ecx, eax
        add eax, -15
        mov qword[rbp - 72], rax
        mov eax, 2290649225
        imul rcx, rax
        shr rcx, 36
        cmp ecx, 5
        mov eax, 5
        cmovae ecx, eax
        inc ecx
        mov qword[rbp - 96], rcx
        xor ecx, ecx
        lea rdx, [frame+462324]
        lea rax, [frame+462360]
        mov qword[rbp - 80], rax
        xor r9d, r9d
        jmp invaders_LBB0_86
        align 16, 0x90
invaders_LBB0_129:
        mov rcx, qword[rbp - 64]
        inc rcx
        mov r9d, ecx
        shl r9d, 5
        sub r9d, ecx
        sub r9d, ecx
        add qword[rbp - 80], 102400
        mov rdx, qword[rbp - 88]
        add rdx, 102400
        cmp rcx, qword[rbp - 96]
        je invaders_LBB0_373
invaders_LBB0_86:
        lea rax, [rcx + 4*rcx]
        lea r8, [8*rax + 180]
        cmp rcx, 5
        mov qword[rbp - 64], rcx
        mov qword[rbp - 88], rdx
        jne invaders_LBB0_95
        mov rax, rdx
        xor ecx, ecx
        lea rdi, [sprites+24976]
        jmp invaders_LBB0_88
        align 16, 0x90
invaders_LBB0_94:
        inc rcx
        add rax, 2560
        add rdi, rsi
        cmp rcx, 38
        je invaders_LBB0_106
invaders_LBB0_88:
        xor esi, esi
        jmp invaders_LBB0_89
        align 16, 0x90
invaders_LBB0_93:
        add rsi, 8
        cmp rsi, 192
        je invaders_LBB0_94
invaders_LBB0_89:
        mov edx, dword[rdi + rsi]
        and edx, r13d
        cmp edx, 16777215
        je invaders_LBB0_91
        mov dword[rax + rsi - 4], edx
invaders_LBB0_91:
        mov edx, dword[rdi + rsi + 4]
        and edx, r13d
        cmp edx, 16777215
        je invaders_LBB0_93
        mov dword[rax + rsi], edx
        jmp invaders_LBB0_93
        align 16, 0x90
invaders_LBB0_95:
        lea rax, [enemy_images]
        mov rcx, qword[rax + 8*rcx]
        movsxd rax, dword[rcx + 8]
        test rax, rax
        jle invaders_LBB0_106
        mov r10, qword[rcx]
        movsxd rcx, r10d
        shr r10, 32
        lea rdx, [sprites]
        lea r11, [rdx + 4*rcx]
        mov rcx, qword[rbp - 80]
        xor ebx, ebx
        jmp invaders_LBB0_97
        align 16, 0x90
invaders_LBB0_104:
        sub r11, rdi
invaders_LBB0_105:
        inc rbx
        add rcx, 2560
        cmp rbx, rax
        je invaders_LBB0_106
invaders_LBB0_97:
        test r10d, r10d
        jle invaders_LBB0_105
        lea rsi, [rbx + r8]
        xor edi, edi
        xor r14d, r14d
        jmp invaders_LBB0_99
        align 16, 0x90
invaders_LBB0_103:
        inc r14
        add rdi, -4
        cmp r10, r14
        je invaders_LBB0_104
invaders_LBB0_99:
        lea edx, [r14 - 250]
        cmp edx, -640
        jb invaders_LBB0_103
        mov edx, dword[r11 + 4*r14]
        and edx, r13d
        cmp edx, 16777215
        je invaders_LBB0_103
        cmp rsi, 479
        ja invaders_LBB0_103
        mov dword[rcx + 4*r14], edx
        jmp invaders_LBB0_103
        align 16, 0x90
invaders_LBB0_106:
        cmp r9d, dword[rbp - 72]
        jg invaders_LBB0_129
        mov rcx, qword[rbp - 64]
        test rcx, rcx
        mov edx, 450
        mov eax, 470
        cmove edx, eax
        cmp rcx, 5
        mov eax, 430
        cmove edx, eax
        mov dword[rbp - 56], edx
        lea rax, [render_menu.points]
        mov r10, qword[rax + 8*rcx]
        movzx eax, byte[r10]
        test al, al
        je invaders_LBB0_129
        mov edx, dword[rbp - 56]
        jmp invaders_LBB0_109
        align 16, 0x90
invaders_LBB0_112:
        add edx, 20
invaders_LBB0_128:
        movzx eax, byte[r10 + 1]
        inc r10
        test al, al
        je invaders_LBB0_129
invaders_LBB0_109:
        cmp al, 32
        je invaders_LBB0_112
        movzx ecx, al
        cmp ecx, 13
        jne invaders_LBB0_113
        add r8d, 26
        mov edx, dword[rbp - 56]
        jmp invaders_LBB0_128
        align 16, 0x90
invaders_LBB0_113:
        lea ecx, [rax - 48]
        xor r12d, r12d
        cmp cl, 10
        jae invaders_LBB0_115
        mov ecx, 91253
        mov r14d, 16
        mov dword[rbp - 44], 20
        mov esi, -48
        mov edi, 20
        jmp invaders_LBB0_119
invaders_LBB0_115:
        lea ecx, [rax - 97]
        cmp cl, 26
        jae invaders_LBB0_117
        mov edi, 12
        mov ecx, 70453
        mov dword[rbp - 44], 20
        mov r12d, 4
        mov esi, -97
        mov r14d, 20
        jmp invaders_LBB0_119
invaders_LBB0_117:
        lea ecx, [rax - 65]
        cmp cl, 25
        ja invaders_LBB0_128
        mov edi, 20
        mov ecx, 76693
        mov dword[rbp - 44], 28
        mov esi, -65
        mov r14d, 28
        align 16, 0x90
invaders_LBB0_119:
        movsx eax, al
        add eax, esi
        mov esi, r14d
        imul esi, edi
        imul esi, eax
        add esi, ecx
        add r12d, r8d
        lea rax, [sprites]
        lea rax, [rax + 4*rsi]
        movsxd rsi, edx
        movsxd r12, r12d
        mov ecx, edi
        shl r14d, 2
        lea rdi, [r12 + 4*r12]
        shl rdi, 9
        lea r15, [rdi + 4*rsi]
        lea rsi, [frame]
        add r15, rsi
        xor edi, edi
        jmp invaders_LBB0_120
        align 16, 0x90
invaders_LBB0_126:
        inc rdi
        add r15, 2560
        add rax, rsi
        cmp rdi, rcx
        je invaders_LBB0_127
invaders_LBB0_120:
        lea r9, [rdi + r12]
        mov r11d, edx
        xor esi, esi
        jmp invaders_LBB0_121
        align 16, 0x90
invaders_LBB0_125:
        add rsi, 4
        inc r11d
        cmp r14, rsi
        je invaders_LBB0_126
invaders_LBB0_121:
        cmp r11d, 639
        ja invaders_LBB0_125
        mov ebx, dword[rax + rsi]
        and ebx, r13d
        cmp ebx, 16777215
        je invaders_LBB0_125
        cmp r9, 479
        ja invaders_LBB0_125
        mov dword[r15 + rsi], ebx
        jmp invaders_LBB0_125
        align 16, 0x90
invaders_LBB0_127:
        add edx, dword[rbp - 44]
        jmp invaders_LBB0_128
invaders_LBB0_130:
        mov eax, 100
        mov ecx, 50
        mov r8b, 72
        xor edx, edx
        jmp invaders_LBB0_131
        align 16, 0x90
invaders_LBB0_134:
        add ecx, 20
invaders_LBB0_150:
        lea rsi, [invaders_L_str]
        movzx r8d, byte[rdx + rsi + 1]
        inc rdx
        cmp rdx, 94
        je invaders_LBB0_373
invaders_LBB0_131:
        cmp r8b, 32
        je invaders_LBB0_134
        movzx esi, r8b
        cmp esi, 13
        jne invaders_LBB0_135
        add eax, 26
        mov ecx, 50
        jmp invaders_LBB0_150
        align 16, 0x90
invaders_LBB0_135:
        lea esi, [r8 - 48]
        xor r9d, r9d
        cmp sil, 10
        lea r14, [frame]
        jae invaders_LBB0_137
        mov r10d, 91253
        mov edi, 16
        mov dword[rbp - 44], 20
        mov ebx, -48
        mov r11d, 20
        jmp invaders_LBB0_141
invaders_LBB0_137:
        lea esi, [r8 - 97]
        cmp sil, 26
        jae invaders_LBB0_139
        mov r11d, 12
        mov r10d, 70453
        mov dword[rbp - 44], 20
        mov r9d, 4
        mov ebx, -97
        mov edi, 20
        jmp invaders_LBB0_141
invaders_LBB0_139:
        lea esi, [r8 - 65]
        cmp sil, 25
        ja invaders_LBB0_150
        mov r11d, 20
        mov r10d, 76693
        mov dword[rbp - 44], 28
        mov ebx, -65
        mov edi, 28
        align 16, 0x90
invaders_LBB0_141:
        movsx esi, r8b
        add esi, ebx
        mov r8d, edi
        imul r8d, r11d
        imul r8d, esi
        add r8d, r10d
        add r9d, eax
        lea rsi, [sprites]
        lea r8, [rsi + 4*r8]
        movsxd rsi, ecx
        movsxd r9, r9d
        mov r10d, r11d
        shl edi, 2
        lea r11, [r9 + 4*r9]
        shl r11, 9
        lea r11, [r11 + 4*rsi]
        add r11, r14
        xor ebx, ebx
        jmp invaders_LBB0_142
        align 16, 0x90
invaders_LBB0_148:
        inc rbx
        add r11, 2560
        add r8, r14
        cmp rbx, r10
        je invaders_LBB0_149
invaders_LBB0_142:
        lea r15, [rbx + r9]
        mov r12d, ecx
        xor r14d, r14d
        jmp invaders_LBB0_143
        align 16, 0x90
invaders_LBB0_147:
        add r14, 4
        inc r12d
        cmp rdi, r14
        je invaders_LBB0_148
invaders_LBB0_143:
        cmp r12d, 639
        ja invaders_LBB0_147
        mov esi, dword[r8 + r14]
        and esi, r13d
        cmp esi, 16777215
        je invaders_LBB0_147
        cmp r15, 479
        ja invaders_LBB0_147
        mov dword[r11 + r14], esi
        jmp invaders_LBB0_147
        align 16, 0x90
invaders_LBB0_149:
        add ecx, dword[rbp - 44]
        jmp invaders_LBB0_150
invaders_LBB0_307:
        lea rax, [frame+461404]
        xor ecx, ecx
        lea rdx, [sprites+377812]
        jmp invaders_LBB0_308
        align 16, 0x90
invaders_LBB0_314:
        inc rcx
        add rax, 2560
        add rdx, rsi
        cmp rcx, 40
        je invaders_LBB0_316
invaders_LBB0_308:
        xor esi, esi
        jmp invaders_LBB0_309
        align 16, 0x90
invaders_LBB0_313:
        add rsi, 8
        cmp rsi, 1280
        je invaders_LBB0_314
invaders_LBB0_309:
        mov edi, dword[rdx + rsi]
        and edi, r13d
        cmp edi, 16777215
        je invaders_LBB0_311
        mov dword[rax + rsi - 4], edi
invaders_LBB0_311:
        mov edi, dword[rdx + rsi + 4]
        and edi, r13d
        cmp edi, 16777215
        je invaders_LBB0_313
        mov dword[rax + rsi], edi
        jmp invaders_LBB0_313
invaders_LBB0_152:
        xor r8d, r8d
        jmp invaders_LBB0_153
        align 16, 0x90
invaders_LBB0_178:
        lea rdi, [records]
        mov r8, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
invaders_LBB0_179:
        mov eax, dword[rdi + 4*r8 + 100]
        lea edx, [rax + 4*rax]
        mov edi, 420
        mov ecx, 6
        mov rbx, r8
        call digits
        mov r8, rbx
        inc r8
        cmp r8, 10
        je invaders_LBB0_373
invaders_LBB0_153:
        mov dword[rbp - 249], 0
        mov qword[rbp - 256], 0
        lea rax, [r8 + r8]
        lea rcx, [rax + 4*rax]
        lea rdi, [records]
        movzx eax, byte[rdi + rcx]
        lea edx, [rax - 58]
        cmp dl, -11
        ja invaders_LBB0_180
        mov edx, eax
        and dl, -33
        add dl, -91
        cmp dl, -27
        ja invaders_LBB0_180
        lea rax, [r8 + 4*r8]
        lea rax, [rax + 4*rax]
        lea rsi, [r8 + rax]
        add rsi, 120
        jmp invaders_LBB0_179
        align 16, 0x90
invaders_LBB0_180:
        movzx edx, byte[rcx + rdi + 1]
        lea esi, [rdx - 58]
        cmp sil, -11
        ja invaders_LBB0_182
        mov esi, edx
        and sil, -33
        add sil, -91
        cmp sil, -26
        jb invaders_LBB0_156
invaders_LBB0_182:
        mov byte[rbp - 255], dl
        movzx edx, byte[rcx + rdi + 2]
        lea esi, [rdx - 58]
        cmp sil, -11
        ja invaders_LBB0_184
        mov esi, edx
        and sil, -33
        add sil, -91
        cmp sil, -26
        jb invaders_LBB0_156
invaders_LBB0_184:
        mov byte[rbp - 254], dl
        movzx edx, byte[rcx + rdi + 3]
        lea esi, [rdx - 58]
        cmp sil, -11
        ja invaders_LBB0_186
        mov esi, edx
        and sil, -33
        add sil, -91
        cmp sil, -26
        jb invaders_LBB0_156
invaders_LBB0_186:
        mov byte[rbp - 253], dl
        movzx edx, byte[rcx + rdi + 4]
        lea esi, [rdx - 58]
        cmp sil, -11
        ja invaders_LBB0_188
        mov esi, edx
        and sil, -33
        add sil, -91
        cmp sil, -26
        jb invaders_LBB0_156
invaders_LBB0_188:
        mov byte[rbp - 252], dl
        movzx edx, byte[rcx + rdi + 5]
        lea esi, [rdx - 58]
        cmp sil, -11
        ja invaders_LBB0_190
        mov esi, edx
        and sil, -33
        add sil, -91
        cmp sil, -26
        jb invaders_LBB0_156
invaders_LBB0_190:
        mov byte[rbp - 251], dl
        movzx edx, byte[rcx + rdi + 6]
        lea esi, [rdx - 58]
        cmp sil, -11
        ja invaders_LBB0_192
        mov esi, edx
        and sil, -33
        add sil, -91
        cmp sil, -26
        jb invaders_LBB0_156
invaders_LBB0_192:
        mov byte[rbp - 250], dl
        movzx edx, byte[rcx + rdi + 7]
        lea esi, [rdx - 58]
        cmp sil, -11
        ja invaders_LBB0_194
        mov esi, edx
        and sil, -33
        add sil, -91
        cmp sil, -26
        jb invaders_LBB0_156
invaders_LBB0_194:
        mov byte[rbp - 249], dl
        movzx edx, byte[rcx + rdi + 8]
        lea esi, [rdx - 58]
        cmp sil, -11
        ja invaders_LBB0_196
        mov esi, edx
        and sil, -33
        add sil, -91
        cmp sil, -26
        jb invaders_LBB0_156
invaders_LBB0_196:
        mov byte[rbp - 248], dl
        movzx ecx, byte[rcx + rdi + 9]
        lea edx, [rcx - 58]
        cmp dl, -11
        ja invaders_LBB0_198
        mov edx, ecx
        and dl, -33
        add dl, -91
        cmp dl, -26
        jb invaders_LBB0_156
invaders_LBB0_198:
        mov byte[rbp - 247], cl
        align 16, 0x90
invaders_LBB0_156:
        lea rcx, [r8 + 4*r8]
        lea rcx, [rcx + 4*rcx]
        lea rsi, [r8 + rcx]
        add rsi, 120
        test al, al
        je invaders_LBB0_179
        mov qword[rbp - 56], r8
        mov r8d, 100
        mov qword[rbp - 64], rsi
        mov ecx, esi
        lea rdi, [rbp - 256]
        jmp invaders_LBB0_158
        align 16, 0x90
invaders_LBB0_161:
        add r8d, 20
invaders_LBB0_177:
        movzx eax, byte[rdi + 1]
        inc rdi
        test al, al
        je invaders_LBB0_178
invaders_LBB0_158:
        cmp al, 32
        je invaders_LBB0_161
        movzx edx, al
        cmp edx, 13
        jne invaders_LBB0_162
        add ecx, 26
        mov r8d, 100
        jmp invaders_LBB0_177
        align 16, 0x90
invaders_LBB0_162:
        lea edx, [rax - 48]
        xor r10d, r10d
        cmp dl, 10
        lea rbx, [frame]
        jae invaders_LBB0_164
        mov r11d, 91253
        mov r9d, 16
        mov dword[rbp - 44], 20
        mov edx, -48
        mov r14d, 20
        jmp invaders_LBB0_168
invaders_LBB0_164:
        lea edx, [rax - 97]
        cmp dl, 26
        jae invaders_LBB0_166
        mov r14d, 12
        mov r11d, 70453
        mov dword[rbp - 44], 20
        mov r10d, 4
        mov edx, -97
        mov r9d, 20
        jmp invaders_LBB0_168
invaders_LBB0_166:
        lea edx, [rax - 65]
        cmp dl, 25
        ja invaders_LBB0_177
        mov r14d, 20
        mov r11d, 76693
        mov dword[rbp - 44], 28
        mov edx, -65
        mov r9d, 28
        align 16, 0x90
invaders_LBB0_168:
        movsx eax, al
        add eax, edx
        mov edx, r9d
        imul edx, r14d
        imul edx, eax
        add edx, r11d
        add r10d, ecx
        lea rax, [sprites]
        lea rax, [rax + 4*rdx]
        movsxd rdx, r8d
        movsxd r10, r10d
        mov r11d, r14d
        shl r9d, 2
        lea rsi, [r10 + 4*r10]
        shl rsi, 9
        lea r14, [rsi + 4*rdx]
        add r14, rbx
        xor r15d, r15d
        jmp invaders_LBB0_169
        align 16, 0x90
invaders_LBB0_175:
        inc r15
        add r14, 2560
        add rax, r12
        cmp r15, r11
        je invaders_LBB0_176
invaders_LBB0_169:
        lea rbx, [r15 + r10]
        mov edx, r8d
        xor r12d, r12d
        jmp invaders_LBB0_170
        align 16, 0x90
invaders_LBB0_174:
        add r12, 4
        inc edx
        cmp r9, r12
        je invaders_LBB0_175
invaders_LBB0_170:
        cmp edx, 639
        ja invaders_LBB0_174
        mov esi, dword[rax + r12]
        and esi, r13d
        cmp esi, 16777215
        je invaders_LBB0_174
        cmp rbx, 479
        ja invaders_LBB0_174
        mov dword[r14 + r12], esi
        jmp invaders_LBB0_174
        align 16, 0x90
invaders_LBB0_176:
        add r8d, dword[rbp - 44]
        jmp invaders_LBB0_177
invaders_LBB0_200:
        mov eax, 200
        mov ecx, 60
        mov r8b, 69
        xor edx, edx
        jmp invaders_LBB0_201
        align 16, 0x90
invaders_LBB0_204:
        add ecx, 20
invaders_LBB0_221:
        movzx r8d, byte[rdx + r9 + 1]
        inc rdx
        cmp rdx, 27
        je invaders_LBB0_222
invaders_LBB0_201:
        cmp r8b, 32
        je invaders_LBB0_204
        movzx esi, r8b
        cmp esi, 13
        jne invaders_LBB0_205
        add eax, 26
        mov ecx, 60
        jmp invaders_LBB0_221
        align 16, 0x90
invaders_LBB0_205:
        lea esi, [r8 - 48]
        xor r9d, r9d
        cmp sil, 10
        lea r14, [frame]
        jae invaders_LBB0_207
        mov r10d, 91253
        mov edi, 16
        mov dword[rbp - 44], 20
        mov ebx, -48
        mov r11d, 20
        jmp invaders_LBB0_211
invaders_LBB0_207:
        lea esi, [r8 - 97]
        cmp sil, 26
        jae invaders_LBB0_209
        mov r11d, 12
        mov r10d, 70453
        mov dword[rbp - 44], 20
        mov r9d, 4
        mov ebx, -97
        mov edi, 20
        jmp invaders_LBB0_211
invaders_LBB0_209:
        lea esi, [r8 - 65]
        cmp sil, 25
        ja invaders_LBB0_220
        mov r11d, 20
        mov r10d, 76693
        mov dword[rbp - 44], 28
        mov ebx, -65
        mov edi, 28
        align 16, 0x90
invaders_LBB0_211:
        movsx esi, r8b
        add esi, ebx
        mov r8d, edi
        imul r8d, r11d
        imul r8d, esi
        add r8d, r10d
        add r9d, eax
        lea rsi, [sprites]
        lea r8, [rsi + 4*r8]
        movsxd rsi, ecx
        movsxd r9, r9d
        mov r10d, r11d
        shl edi, 2
        lea r11, [r9 + 4*r9]
        shl r11, 9
        lea r11, [r11 + 4*rsi]
        add r11, r14
        xor ebx, ebx
        jmp invaders_LBB0_212
        align 16, 0x90
invaders_LBB0_218:
        inc rbx
        add r11, 2560
        add r8, r14
        cmp rbx, r10
        je invaders_LBB0_219
invaders_LBB0_212:
        lea r15, [rbx + r9]
        mov r12d, ecx
        xor r14d, r14d
        jmp invaders_LBB0_213
        align 16, 0x90
invaders_LBB0_217:
        add r14, 4
        inc r12d
        cmp rdi, r14
        je invaders_LBB0_218
invaders_LBB0_213:
        cmp r12d, 639
        ja invaders_LBB0_217
        mov esi, dword[r8 + r14]
        and esi, r13d
        cmp esi, 16777215
        je invaders_LBB0_217
        cmp r15, 479
        ja invaders_LBB0_217
        mov dword[r11 + r14], esi
        jmp invaders_LBB0_217
        align 16, 0x90
invaders_LBB0_219:
        add ecx, dword[rbp - 44]
invaders_LBB0_220:
        lea r9, [invaders_L_str_1]
        jmp invaders_LBB0_221
invaders_LBB0_222:
        movzx r8d, byte[player]
        test r8b, r8b
        lea r14, [frame]
        mov r9d, dword[rbp - 48]
        je invaders_LBB0_316
        mov ecx, 250
        mov eax, 250
        lea rdx, [player]
        jmp invaders_LBB0_224
        align 16, 0x90
invaders_LBB0_227:
        add ecx, 20
invaders_LBB0_244:
        movzx r8d, byte[rdx + 1]
        inc rdx
        test r8b, r8b
        je invaders_LBB0_316
invaders_LBB0_224:
        cmp r8b, 32
        je invaders_LBB0_227
        movzx esi, r8b
        cmp esi, 13
        jne invaders_LBB0_228
        add eax, 26
        mov ecx, 250
        jmp invaders_LBB0_244
        align 16, 0x90
invaders_LBB0_228:
        lea esi, [r8 - 48]
        xor r9d, r9d
        cmp sil, 10
        jae invaders_LBB0_230
        mov r10d, 91253
        mov edi, 16
        mov dword[rbp - 44], 20
        mov ebx, -48
        mov r11d, 20
        jmp invaders_LBB0_234
invaders_LBB0_230:
        lea esi, [r8 - 97]
        cmp sil, 26
        jae invaders_LBB0_232
        mov r11d, 12
        mov r10d, 70453
        mov dword[rbp - 44], 20
        mov r9d, 4
        mov ebx, -97
        mov edi, 20
        jmp invaders_LBB0_234
invaders_LBB0_232:
        lea esi, [r8 - 65]
        cmp sil, 25
        ja invaders_LBB0_243
        mov r11d, 20
        mov r10d, 76693
        mov dword[rbp - 44], 28
        mov ebx, -65
        mov edi, 28
        align 16, 0x90
invaders_LBB0_234:
        movsx esi, r8b
        add esi, ebx
        mov r8d, edi
        imul r8d, r11d
        imul r8d, esi
        add r8d, r10d
        add r9d, eax
        lea rsi, [sprites]
        lea r8, [rsi + 4*r8]
        movsxd rsi, ecx
        movsxd r9, r9d
        mov r10d, r11d
        shl edi, 2
        lea r11, [r9 + 4*r9]
        shl r11, 9
        lea r11, [r11 + 4*rsi]
        add r11, r14
        xor ebx, ebx
        jmp invaders_LBB0_235
        align 16, 0x90
invaders_LBB0_241:
        inc rbx
        add r11, 2560
        add r8, r14
        cmp rbx, r10
        je invaders_LBB0_242
invaders_LBB0_235:
        lea r15, [rbx + r9]
        mov r12d, ecx
        xor r14d, r14d
        jmp invaders_LBB0_236
        align 16, 0x90
invaders_LBB0_240:
        add r14, 4
        inc r12d
        cmp rdi, r14
        je invaders_LBB0_241
invaders_LBB0_236:
        cmp r12d, 639
        ja invaders_LBB0_240
        mov esi, dword[r8 + r14]
        and esi, r13d
        cmp esi, 16777215
        je invaders_LBB0_240
        cmp r15, 479
        ja invaders_LBB0_240
        mov dword[r11 + r14], esi
        jmp invaders_LBB0_240
        align 16, 0x90
invaders_LBB0_242:
        add ecx, dword[rbp - 44]
        lea r14, [frame]
invaders_LBB0_243:
        mov r9d, dword[rbp - 48]
        jmp invaders_LBB0_244
invaders_LBB0_245:
        mov dword[rbp - 48], r9d
        mov edx, dword[bullet_y]
        cmp edx, 12
        jl invaders_LBB0_268
        add edx, -12
        mov dword[bullet_y], edx
        movsxd rsi, dword[bullet_x]
        lea eax, [rsi - 639]
        mov dword[rbp - 44], eax
        lea eax, [rsi - 638]
        mov dword[rbp - 56], eax
        lea eax, [rsi - 637]
        mov dword[rbp - 64], eax
        lea eax, [rsi - 636]
        mov dword[rbp - 88], eax
        lea eax, [rsi - 635]
        mov dword[rbp - 80], eax
        lea ebx, [rsi - 634]
        lea eax, [rsi - 633]
        lea r14d, [rsi - 632]
        lea edi, [rsi - 631]
        lea r8, [rdx + 4*rdx]
        shl r8, 9
        lea r8, [r8 + 4*rsi]
        lea r9, [frame]
        add r8, r9
        add r8, 36
        xor r9d, r9d
        jmp invaders_LBB0_247
        align 16, 0x90
invaders_LBB0_267:
        add r9, 40
        add r8, 2560
        inc rdx
        cmp r9, 400
        je invaders_LBB0_268
invaders_LBB0_247:
        cmp esi, 640
        setae r12b
        cmp rdx, 480
        setae r10b
        lea r11, [sprites]
        mov r15d, dword[r9 + r11]
        and r15d, r13d
        cmp r15d, 16777215
        sete r11b
        or r10b, r12b
        or r10b, r11b
        jne invaders_LBB0_249
        mov dword[r8 - 36], r15d
invaders_LBB0_249:
        cmp rdx, 480
        setae r10b
        cmp dword[rbp - 44], -640
        setb r11b
        lea r15, [sprites]
        mov r15d, dword[r9 + r15 + 4]
        and r15d, r13d
        cmp r15d, 16777215
        sete r12b
        or r11b, r10b
        or r11b, r12b
        jne invaders_LBB0_251
        mov dword[r8 - 32], r15d
invaders_LBB0_251:
        cmp rdx, 480
        setae r10b
        cmp dword[rbp - 56], -640
        setb r11b
        lea r15, [sprites]
        mov r15d, dword[r9 + r15 + 8]
        and r15d, r13d
        cmp r15d, 16777215
        sete r12b
        or r11b, r10b
        or r11b, r12b
        jne invaders_LBB0_253
        mov dword[r8 - 28], r15d
invaders_LBB0_253:
        cmp rdx, 480
        setae r10b
        cmp dword[rbp - 64], -640
        setb r11b
        lea r15, [sprites]
        mov r15d, dword[r9 + r15 + 12]
        and r15d, r13d
        cmp r15d, 16777215
        sete r12b
        or r11b, r10b
        or r11b, r12b
        jne invaders_LBB0_255
        mov dword[r8 - 24], r15d
invaders_LBB0_255:
        cmp rdx, 480
        setae r10b
        cmp dword[rbp - 88], -640
        setb r11b
        lea r15, [sprites]
        mov r15d, dword[r9 + r15 + 16]
        and r15d, r13d
        cmp r15d, 16777215
        sete r12b
        or r11b, r10b
        or r11b, r12b
        jne invaders_LBB0_257
        mov dword[r8 - 20], r15d
invaders_LBB0_257:
        cmp rdx, 480
        setae r10b
        cmp dword[rbp - 80], -640
        setb r11b
        lea r15, [sprites]
        mov r15d, dword[r9 + r15 + 20]
        and r15d, r13d
        cmp r15d, 16777215
        sete r12b
        or r11b, r10b
        or r11b, r12b
        jne invaders_LBB0_259
        mov dword[r8 - 16], r15d
invaders_LBB0_259:
        cmp rdx, 480
        setae r10b
        cmp ebx, -640
        setb r11b
        lea r15, [sprites]
        mov r15d, dword[r9 + r15 + 24]
        and r15d, r13d
        cmp r15d, 16777215
        sete r12b
        or r11b, r10b
        or r11b, r12b
        jne invaders_LBB0_261
        mov dword[r8 - 12], r15d
invaders_LBB0_261:
        cmp rdx, 480
        setae r10b
        cmp eax, -640
        setb r11b
        lea r15, [sprites]
        mov r15d, dword[r9 + r15 + 28]
        and r15d, r13d
        cmp r15d, 16777215
        sete r12b
        or r11b, r10b
        or r11b, r12b
        jne invaders_LBB0_263
        mov dword[r8 - 8], r15d
invaders_LBB0_263:
        cmp rdx, 480
        setae r10b
        cmp r14d, -640
        setb r11b
        lea r15, [sprites]
        mov r15d, dword[r9 + r15 + 32]
        and r15d, r13d
        cmp r15d, 16777215
        sete r12b
        or r11b, r10b
        or r11b, r12b
        jne invaders_LBB0_265
        mov dword[r8 - 4], r15d
invaders_LBB0_265:
        cmp rdx, 480
        setae r10b
        cmp edi, -640
        setb r11b
        lea r15, [sprites]
        mov r15d, dword[r9 + r15 + 36]
        and r15d, r13d
        cmp r15d, 16777215
        sete r12b
        or r11b, r10b
        or r11b, r12b
        jne invaders_LBB0_267
        mov dword[r8], r15d
        jmp invaders_LBB0_267
invaders_LBB0_268:
        mov esi, dword[enemy_d]
        test sil, 2
        jne invaders_LBB0_270
        mov edx, dword[enemy_speed]
        mov eax, dword[enemy_y]
        mov dword[rbp - 72], eax
        jmp invaders_LBB0_271
invaders_LBB0_270:
        mov edx, dword[enemy_y]
        lea eax, [rdx + 5]
        add edx, 36
        test eax, eax
        cmovns edx, eax
        sar edx, 5
        add edx, dword[level]
        mov dword[rbp - 72], eax
        mov dword[enemy_y], eax
        mov dword[enemy_speed], edx
        and esi, 1
        mov dword[enemy_d], esi
invaders_LBB0_271:
        lea r14, [frame]
        mov eax, edx
        neg eax
        test esi, esi
        cmove eax, edx
        add eax, dword[enemy_x]
        mov dword[enemy_x], eax
        mov edi, 608
        mov qword[rbp - 112], rdx
        sub edi, edx
        mov dword[rbp - 100], edi
        xor r9d, r9d
        mov dword[rbp - 96], eax
        mov edi, eax
        xor r8d, r8d
        jmp invaders_LBB0_272
        align 16, 0x90
invaders_LBB0_291:
        inc r9
        add edi, 42
        cmp r9, 20
        je invaders_LBB0_292
invaders_LBB0_272:
        lea rax, [enemies]
        movzx eax, byte[r9 + rax]
        test rax, rax
        je invaders_LBB0_291
        mov dword[rbp - 88], r8d
        mov dword[rbp - 44], edi
        mov dword[rbp - 64], esi
        movzx edx, r9b
        imul esi, edx, 205
        shr esi, 10
        mov qword[rbp - 80], rsi
        imul edx, esi, 42
        add edx, dword[rbp - 72]
        mov dword[rbp - 56], edx
        lea rdx, [enemy_images]
        mov rax, qword[rdx + 8*rax - 8]
        movsxd r8, dword[rax + 8]
        test r8, r8
        jle invaders_LBB0_284
        mov edx, r9d
        mov esi, 3435973837
        imul rdx, rsi
        shr rdx, 34
        imul esi, edx, 42
        add esi, dword[rbp - 72]
        movsxd rsi, esi
        lea rsi, [rsi + 4*rsi]
        shl rsi, 9
        imul edx, edx, 210
        mov edi, dword[rbp - 44]
        sub edi, edx
        movsxd rdx, edi
        lea rdx, [rsi + 4*rdx]
        lea rsi, [frame]
        add rdx, rsi
        mov rax, qword[rax]
        movsxd rsi, eax
        shr rax, 32
        lea r10, [sprites]
        lea r12, [r10 + 4*rsi]
        movsxd r11, dword[rbp - 56]
        xor esi, esi
        jmp invaders_LBB0_275
        align 16, 0x90
invaders_LBB0_282:
        sub r12, r15
invaders_LBB0_283:
        inc rsi
        add rdx, 2560
        cmp rsi, r8
        je invaders_LBB0_284
invaders_LBB0_275:
        test eax, eax
        jle invaders_LBB0_283
        lea rbx, [rsi + r11]
        xor r15d, r15d
        xor r14d, r14d
        jmp invaders_LBB0_277
        align 16, 0x90
invaders_LBB0_281:
        inc r14
        add r15, -4
        cmp rax, r14
        je invaders_LBB0_282
invaders_LBB0_277:
        lea r10d, [rdi + r14]
        cmp r10d, 639
        ja invaders_LBB0_281
        mov r10d, dword[r12 + 4*r14]
        and r10d, r13d
        cmp r10d, 16777215
        je invaders_LBB0_281
        cmp rbx, 479
        ja invaders_LBB0_281
        mov dword[rdx + 4*r14], r10d
        jmp invaders_LBB0_281
        align 16, 0x90
invaders_LBB0_284:
        mov rax, qword[rbp - 80]
        lea eax, [rax + 4*rax]
        mov edx, r9d
        sub dl, al
        movzx eax, dl
        imul edx, eax, 42
        add edx, dword[rbp - 96]
        mov esi, dword[rbp - 64]
        test esi, esi
        je invaders_LBB0_285
        cmp esi, 1
        lea r14, [frame]
        mov edi, dword[rbp - 44]
        mov r8d, dword[rbp - 88]
        jne invaders_LBB0_289
        mov eax, 2
        cmp edx, dword[rbp - 112]
        jg invaders_LBB0_289
invaders_LBB0_288:
        mov dword[enemy_d], eax
        mov esi, eax
invaders_LBB0_289:
        cmp dword[rbp - 56], 379
        jg invaders_LBB0_321
        inc r8d
        jmp invaders_LBB0_291
        align 16, 0x90
invaders_LBB0_285:
        mov eax, 3
        xor esi, esi
        cmp edx, dword[rbp - 100]
        lea r14, [frame]
        mov edi, dword[rbp - 44]
        mov r8d, dword[rbp - 88]
        jge invaders_LBB0_288
        jmp invaders_LBB0_289
invaders_LBB0_292:
        test r8d, r8d
        je invaders_LBB0_293
        mov eax, dword[alien_x]
        cmp eax, 4
        mov r9d, dword[rbp - 48]
        jg invaders_LBB0_296
        mov eax, dword[rbp - 72]
        xor eax, ecx
        imul ecx, eax, 214013
        xor ecx, -559038737
        rol ecx, 9
        mov dword[generator], ecx
        and ecx, 2147418112
        mov eax, 592
        cmp ecx, 42926079
        ja invaders_LBB0_316
invaders_LBB0_296:
        mov eax, eax
        lea rcx, [r14 + 4*rax]
        add rcx, 2564
        xor edx, edx
        lea rsi, [sprites+24976]
        jmp invaders_LBB0_297
        align 16, 0x90
invaders_LBB0_305:
        add rdi, 8
        add rcx, 2560
        mov rsi, rdi
        cmp rdx, 38
        je invaders_LBB0_306
invaders_LBB0_297:
        inc rdx
        xor r8d, r8d
        mov r9, rsi
        jmp invaders_LBB0_298
        align 16, 0x90
invaders_LBB0_304:
        add r8, 2
        add r9, 8
        cmp r8, 48
        je invaders_LBB0_305
invaders_LBB0_298:
        mov rdi, r9
        lea r9d, [rax + r8]
        cmp r9d, 639
        ja invaders_LBB0_301
        mov r9d, dword[rsi + 4*r8]
        and r9d, r13d
        cmp r9d, 16777215
        je invaders_LBB0_301
        mov dword[rcx + 4*r8 - 4], r9d
invaders_LBB0_301:
        lea r9, [rsi + 4*r8]
        lea r10d, [rax + r8]
        inc r10d
        cmp r10d, 639
        ja invaders_LBB0_304
        mov r10d, dword[r9 + 4]
        and r10d, r13d
        cmp r10d, 16777215
        je invaders_LBB0_304
        mov dword[rcx + 4*r8], r10d
        jmp invaders_LBB0_304
invaders_LBB0_321:
        mov eax, 2
        jmp invaders_LBB0_322
invaders_LBB0_306:
        add eax, -5
        mov dword[alien_x], eax
        mov r9d, dword[rbp - 48]
        align 16, 0x90
invaders_LBB0_316:
        cmp r9d, 7
        jne invaders_LBB0_323
invaders_LBB0_317:
        mov eax, 456
        xor ecx, ecx
        mov r8b, 115
        xor edx, edx
        jmp invaders_LBB0_318
        align 16, 0x90
invaders_LBB0_333:
        add ecx, 20
invaders_LBB0_349:
        lea rsi, [invaders_L_str_2]
        movzx r8d, byte[rdx + rsi + 1]
        inc rdx
        cmp rdx, 6
        je invaders_LBB0_350
invaders_LBB0_318:
        cmp r8b, 32
        je invaders_LBB0_333
        movzx esi, r8b
        cmp esi, 13
        jne invaders_LBB0_334
        add eax, 26
        xor ecx, ecx
        jmp invaders_LBB0_349
        align 16, 0x90
invaders_LBB0_334:
        lea esi, [r8 - 48]
        xor r9d, r9d
        cmp sil, 10
        lea r14, [frame]
        jae invaders_LBB0_336
        mov r10d, 91253
        mov edi, 16
        mov dword[rbp - 44], 20
        mov ebx, -48
        mov r11d, 20
        jmp invaders_LBB0_340
invaders_LBB0_336:
        lea esi, [r8 - 97]
        cmp sil, 26
        jae invaders_LBB0_338
        mov r11d, 12
        mov r10d, 70453
        mov dword[rbp - 44], 20
        mov r9d, 4
        mov ebx, -97
        mov edi, 20
        jmp invaders_LBB0_340
invaders_LBB0_338:
        lea esi, [r8 - 65]
        cmp sil, 25
        ja invaders_LBB0_349
        mov r11d, 20
        mov r10d, 76693
        mov dword[rbp - 44], 28
        mov ebx, -65
        mov edi, 28
        align 16, 0x90
invaders_LBB0_340:
        movsx esi, r8b
        add esi, ebx
        mov r8d, edi
        imul r8d, r11d
        imul r8d, esi
        add r8d, r10d
        add r9d, eax
        lea rsi, [sprites]
        lea r8, [rsi + 4*r8]
        movsxd rsi, ecx
        movsxd r9, r9d
        mov r10d, r11d
        shl edi, 2
        lea r11, [r9 + 4*r9]
        shl r11, 9
        lea r11, [r11 + 4*rsi]
        add r11, r14
        xor ebx, ebx
        jmp invaders_LBB0_341
        align 16, 0x90
invaders_LBB0_347:
        inc rbx
        add r11, 2560
        add r8, r14
        cmp rbx, r10
        je invaders_LBB0_348
invaders_LBB0_341:
        lea r15, [rbx + r9]
        mov r12d, ecx
        xor r14d, r14d
        jmp invaders_LBB0_342
        align 16, 0x90
invaders_LBB0_346:
        add r14, 4
        inc r12d
        cmp rdi, r14
        je invaders_LBB0_347
invaders_LBB0_342:
        cmp r12d, 639
        ja invaders_LBB0_346
        mov esi, dword[r8 + r14]
        and esi, r13d
        cmp esi, 16777215
        je invaders_LBB0_346
        cmp r15, 479
        ja invaders_LBB0_346
        mov dword[r11 + r14], esi
        jmp invaders_LBB0_346
        align 16, 0x90
invaders_LBB0_348:
        add ecx, dword[rbp - 44]
        jmp invaders_LBB0_349
        align 16, 0x90
invaders_LBB0_350:
        mov eax, dword[score]
        lea edx, [rax + 4*rax]
        mov ebx, 456
        mov edi, 120
        mov esi, 456
        mov ecx, 6
        call digits
        mov eax, 300
        mov dil, 108
        xor ecx, ecx
        lea rsi, [invaders_L_str_3]
        jmp invaders_LBB0_351
        align 16, 0x90
invaders_LBB0_354:
        add eax, 20
invaders_LBB0_371:
        movzx edi, byte[rcx + rsi + 1]
        inc rcx
        cmp rcx, 6
        je invaders_LBB0_372
invaders_LBB0_351:
        cmp dil, 32
        je invaders_LBB0_354
        movzx edx, dil
        cmp edx, 13
        jne invaders_LBB0_355
        add ebx, 26
        mov eax, 300
        jmp invaders_LBB0_371
        align 16, 0x90
invaders_LBB0_355:
        lea edx, [rdi - 48]
        xor r8d, r8d
        cmp dl, 10
        lea r14, [frame]
        jae invaders_LBB0_357
        mov r9d, 91253
        mov esi, 16
        mov dword[rbp - 44], 20
        mov r11d, -48
        mov r10d, 20
        jmp invaders_LBB0_361
invaders_LBB0_357:
        lea edx, [rdi - 97]
        cmp dl, 26
        jae invaders_LBB0_359
        mov r10d, 12
        mov r9d, 70453
        mov dword[rbp - 44], 20
        mov r8d, 4
        mov r11d, -97
        mov esi, 20
        jmp invaders_LBB0_361
invaders_LBB0_359:
        lea edx, [rdi - 65]
        cmp dl, 25
        ja invaders_LBB0_370
        mov r10d, 20
        mov r9d, 76693
        mov dword[rbp - 44], 28
        mov r11d, -65
        mov esi, 28
        align 16, 0x90
invaders_LBB0_361:
        movsx edx, dil
        add edx, r11d
        mov edi, esi
        imul edi, r10d
        imul edi, edx
        add edi, r9d
        add r8d, ebx
        lea rdx, [sprites]
        lea rdi, [rdx + 4*rdi]
        movsxd rdx, eax
        movsxd r8, r8d
        mov r9d, r10d
        shl esi, 2
        lea r10, [r8 + 4*r8]
        shl r10, 9
        lea r10, [r10 + 4*rdx]
        add r10, r14
        xor r11d, r11d
        jmp invaders_LBB0_362
        align 16, 0x90
invaders_LBB0_368:
        inc r11
        add r10, 2560
        add rdi, r14
        cmp r11, r9
        je invaders_LBB0_369
invaders_LBB0_362:
        lea r15, [r11 + r8]
        mov r12d, eax
        xor r14d, r14d
        jmp invaders_LBB0_363
        align 16, 0x90
invaders_LBB0_367:
        add r14, 4
        inc r12d
        cmp rsi, r14
        je invaders_LBB0_368
invaders_LBB0_363:
        cmp r12d, 639
        ja invaders_LBB0_367
        mov edx, dword[rdi + r14]
        and edx, r13d
        cmp edx, 16777215
        je invaders_LBB0_367
        cmp r15, 479
        ja invaders_LBB0_367
        mov dword[r10 + r14], edx
        jmp invaders_LBB0_367
        align 16, 0x90
invaders_LBB0_369:
        add eax, dword[rbp - 44]
invaders_LBB0_370:
        lea rsi, [invaders_L_str_3]
        jmp invaders_LBB0_371
        align 16, 0x90
invaders_LBB0_372:
        mov edx, dword[level]
        mov edi, 420
        mov esi, 456
        mov ecx, 2
        call digits
invaders_LBB0_373:
        mov edi, 640
        mov esi, 480
        call present
        mov eax, dword[mode]
        cmp eax, 3
        lea r14, [frame]
        je invaders_LBB0_385
        mov edx, 1
        cmp eax, 1
        jne invaders_LBB0_386
        mov eax, dword[bullet_y]
        lea rcx, [bullet_y]
        cmp eax, 13
        jge invaders_LBB0_376
invaders_LBB0_384:
        mov dword[rcx], 0
        jmp invaders_LBB0_386
        align 16, 0x90
invaders_LBB0_385:
        mov rdx, -1
invaders_LBB0_386:
        mov edi, 15
        mov esi, 1
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        lea r8, [stars]
        xorps xmm1, xmm1
        js invaders_LBB0_483
        test al, 1
        je invaders_LBB0_4
        call key_event
        xorps xmm1, xmm1
        lea r8, [stars]
        test ax, ax
        js invaders_LBB0_4
        movzx ecx, ah
        mov edx, dword[mode]
        cmp ecx, 1
        jne invaders_LBB0_392
        test edx, edx
        je invaders_LBB0_483
        mov dword[mode], 0
        mov dword[intro], 0
        jmp invaders_LBB0_4
invaders_LBB0_392:
        cmp edx, 2
        jg invaders_LBB0_398
        test edx, edx
        je invaders_LBB0_414
        cmp edx, 1
        je invaders_LBB0_429
        cmp edx, 2
        jne invaders_LBB0_4
        cmp ecx, 28
        jne invaders_LBB0_4
        mov dword[name_pos], 0
        mov byte[player], 0
        mov dword[mode], 7
        jmp invaders_LBB0_4
invaders_LBB0_376:
        mov ecx, dword[bullet_x]
        mov esi, ecx
        sub esi, dword[enemy_x]
        mov edi, eax
        sub edi, dword[enemy_y]
        xor r8d, r8d
        jmp invaders_LBB0_377
        align 16, 0x90
invaders_LBB0_380:
        inc r8
        add esi, -42
        cmp r8, 20
        je invaders_LBB0_381
invaders_LBB0_377:
        lea r9, [enemies]
        movzx r9d, byte[r8 + r9]
        test r9d, r9d
        je invaders_LBB0_380
        mov r10d, r8d
        mov r11d, 3435973837
        imul r10, r11
        shr r10, 34
        imul r10d, r10d, 210
        add r10d, esi
        cmp r10d, 32
        ja invaders_LBB0_380
        movzx r10d, r8b
        imul r10d, r10d, 205
        shr r10d, 10
        movzx r10d, r10b
        imul r10d, r10d, -42
        add r10d, edi
        cmp r10d, 33
        jae invaders_LBB0_380
        add dword[score], r9d
        lea rax, [enemies]
        mov byte[r8 + rax], 0
        lea rcx, [bullet_y]
        mov dword[rcx], 0
        jmp invaders_LBB0_386
invaders_LBB0_381:
        mov esi, dword[alien_x]
        cmp esi, 5
        jl invaders_LBB0_386
        sub ecx, esi
        cmp ecx, 39
        setae cl
        cmp eax, 40
        setge al
        or al, cl
        jne invaders_LBB0_386
        add dword[score], 20
        mov dword[bullet_y], 0
        lea rcx, [alien_x]
        jmp invaders_LBB0_384
invaders_LBB0_398:
        cmp edx, 3
        je invaders_LBB0_447
        cmp edx, 6
        je invaders_LBB0_449
        cmp edx, 7
        jne invaders_LBB0_4
        cmp ecx, 28
        jne invaders_LBB0_478
        mov edx, 140
        lea rdi, [path]
        lea rbx, [rbp - 256]
        mov rsi, rbx
        call load_bounded
        lea rdi, [records]
        cmp rax, 140
        lea rax, [defaults]
        cmove rax, rbx
        mov ecx, 4
        align 16, 0x90
invaders_LBB0_403:
        movzx edx, byte[rax + rcx - 4]
        ror dl, 1
        movzx esi, byte[rax + rcx - 3]
        ror sil, 1
        mov byte[rcx + rdi - 4], dl
        movzx edx, byte[rax + rcx - 2]
        ror dl, 1
        mov byte[rcx + rdi - 3], sil
        movzx esi, byte[rax + rcx - 1]
        ror sil, 1
        mov byte[rcx + rdi - 2], dl
        movzx edx, byte[rax + rcx]
        ror dl, 1
        mov byte[rcx + rdi - 1], sil
        mov byte[rcx + rdi], dl
        add rcx, 5
        cmp rcx, 144
        jne invaders_LBB0_403
        mov eax, dword[score]
        xor ecx, ecx
        cmp dword[records+100], eax
        xorps xmm1, xmm1
        jb invaders_LBB0_451
        mov ecx, 1
        cmp dword[records+104], eax
        jb invaders_LBB0_451
        mov ecx, 2
        cmp dword[records+108], eax
        jb invaders_LBB0_451
        mov ecx, 3
        cmp dword[records+112], eax
        jb invaders_LBB0_451
        mov ecx, 4
        cmp dword[records+116], eax
        jb invaders_LBB0_451
        mov ecx, 5
        cmp dword[records+120], eax
        jb invaders_LBB0_451
        mov ecx, 6
        cmp dword[records+124], eax
        jb invaders_LBB0_451
        mov ecx, 7
        cmp dword[records+128], eax
        jb invaders_LBB0_451
        mov ecx, 8
        cmp dword[records+132], eax
        jae invaders_LBB0_413
invaders_LBB0_451:
        mov edx, ecx
        lea rdi, [records+99]
        xor esi, esi
        lea r9, [records]
        align 16, 0x90
invaders_LBB0_452:
        movzx r8d, byte[rdi - 19]
        mov byte[rdi - 9], r8b
        mov r8, qword[rdi - 18]
        mov qword[rdi - 8], r8
        movzx r8d, byte[rdi - 10]
        mov byte[rdi], r8b
        add rdi, -10
        mov r8d, dword[r9 + 4*rsi + 132]
        mov dword[r9 + 4*rsi + 136], r8d
        lea r8, [rsi - 1]
        add rsi, 8
        cmp rsi, rdx
        mov rsi, r8
        ja invaders_LBB0_452
invaders_LBB0_453:
        mov esi, dword[name_pos]
        lea edx, [rcx + rcx]
        lea rdx, [rdx + 4*rdx]
        test esi, esi
        jle invaders_LBB0_454
        movzx edi, byte[player]
        lea r8, [records]
        mov byte[rdx + r8], dil
        cmp esi, 1
        je invaders_LBB0_456
        movzx edi, byte[player+1]
        mov byte[rdx + r8 + 1], dil
        cmp esi, 2
        jbe invaders_LBB0_458
        movzx edi, byte[player+2]
        mov byte[rdx + r8 + 2], dil
        cmp esi, 3
        je invaders_LBB0_460
        movzx edi, byte[player+3]
        mov byte[rdx + r8 + 3], dil
        cmp esi, 4
        jbe invaders_LBB0_462
        movzx edi, byte[player+4]
        mov byte[rdx + r8 + 4], dil
        cmp esi, 5
        je invaders_LBB0_464
        movzx edi, byte[player+5]
        mov byte[rdx + r8 + 5], dil
        cmp esi, 6
        jbe invaders_LBB0_466
        movzx edi, byte[player+6]
        mov byte[rdx + r8 + 6], dil
        cmp esi, 7
        je invaders_LBB0_468
        movzx edi, byte[player+7]
        mov byte[rdx + r8 + 7], dil
        cmp esi, 8
        jbe invaders_LBB0_470
        movzx edi, byte[player+8]
        mov byte[rdx + r8 + 8], dil
        cmp esi, 9
        mov rdi, r8
        je invaders_LBB0_472
        movzx esi, byte[player+9]
        jmp invaders_LBB0_474
invaders_LBB0_414:
        cmp ecx, 28
        je invaders_LBB0_420
        cmp ecx, 80
        je invaders_LBB0_419
        cmp ecx, 72
        jne invaders_LBB0_4
        mov eax, dword[menu]
        dec eax
        jmp invaders_LBB0_418
invaders_LBB0_447:
        cmp ecx, 25
        jne invaders_LBB0_4
        mov dword[mode], 1
        jmp invaders_LBB0_4
invaders_LBB0_429:
        cmp ecx, 75
        sete dl
        mov eax, dword[ship_x]
        cmp eax, 11
        setge sil
        and sil, dl
        cmp sil, 1
        jne invaders_LBB0_431
        add eax, -7
        mov dword[ship_x], eax
        jmp invaders_LBB0_4
invaders_LBB0_449:
        cmp ecx, 28
        jne invaders_LBB0_4
        mov eax, dword[level]
        lea ecx, [rax + 1]
        mov dword[level], ecx
        and eax, 7
        lea rax, [rax + 4*rax]
        lea rdx, [levels]
        mov ecx, dword[rdx + 4*rax]
        mov dword[enemies], ecx
        movups xmm0, dqword[rdx + 4*rax + 4]
        movups dqword[enemies+4], xmm0
invaders_LBB0_423:
        mov dword[enemy_x], 25
        mov dword[enemy_y], 50
        mov dword[enemy_d], 0
        mov dword[enemy_speed], 1
        mov dword[bullet_y], 0
        mov dword[alien_x], 0
        mov dword[mode], 1
        jmp invaders_LBB0_4
invaders_LBB0_293:
        mov eax, 6
invaders_LBB0_322:
        mov dword[mode], eax
        align 16, 0x90
invaders_LBB0_323:
        mov eax, dword[ship_x]
        movsxd rcx, eax
        lea rcx, [r14 + 4*rcx]
        add rcx, 1077764
        xor edx, edx
        lea rsi, [sprites+400]
        jmp invaders_LBB0_324
        align 16, 0x90
invaders_LBB0_332:
        add rdi, 8
        inc rdx
        add rcx, 2560
        mov rsi, rdi
        cmp rdx, 32
        je invaders_LBB0_317
invaders_LBB0_324:
        xor r8d, r8d
        mov r9, rsi
        jmp invaders_LBB0_325
        align 16, 0x90
invaders_LBB0_331:
        add r8, 2
        add r9, 8
        cmp r8, 32
        je invaders_LBB0_332
invaders_LBB0_325:
        mov rdi, r9
        lea r9d, [rax + r8]
        cmp r9d, 639
        ja invaders_LBB0_328
        mov r9d, dword[rsi + 4*r8]
        and r9d, r13d
        cmp r9d, 16777215
        je invaders_LBB0_328
        mov dword[rcx + 4*r8 - 4], r9d
invaders_LBB0_328:
        lea r9, [rsi + 4*r8]
        lea r10d, [rax + r8]
        inc r10d
        cmp r10d, 639
        ja invaders_LBB0_331
        mov r10d, dword[r9 + 4]
        and r10d, r13d
        cmp r10d, 16777215
        je invaders_LBB0_331
        mov dword[rcx + 4*r8], r10d
        jmp invaders_LBB0_331
invaders_LBB0_478:
        cmp ecx, 14
        sete dl
        mov esi, dword[name_pos]
        mov ecx, esi
        test esi, esi
        setne sil
        and sil, dl
        cmp sil, 1
        jne invaders_LBB0_480
        dec ecx
        mov dword[name_pos], ecx
        lea rax, [player]
        mov byte[rcx + rax], 0
        jmp invaders_LBB0_4
invaders_LBB0_431:
        cmp ecx, 77
        sete dl
        cmp eax, 598
        setl sil
        and sil, dl
        cmp sil, 1
        jne invaders_LBB0_433
        add eax, 7
        mov dword[ship_x], eax
        jmp invaders_LBB0_4
invaders_LBB0_419:
        mov eax, dword[menu]
        inc eax
invaders_LBB0_418:
        and eax, 3
        mov dword[menu], eax
        jmp invaders_LBB0_4
invaders_LBB0_420:
        mov eax, dword[menu]
        cmp eax, 1
        jg invaders_LBB0_482
        test eax, eax
        jne invaders_LBB0_424
        mov dword[level], 1
        mov dword[score], 0
        mov dword[ship_x], 304
        movaps xmm0, dqword[invaders_LCPI0_0]
        movaps dqword[enemies], xmm0
        mov dword[enemies+16], 16843009
        jmp invaders_LBB0_423
invaders_LBB0_480:
        mov edx, eax
        and edx, 254
        mov esi, eax
        and esi, 223
        add esi, -65
        cmp esi, 26
        setb sil
        add edx, -48
        cmp edx, 10
        setb dl
        or dl, sil
        cmp ecx, 10
        setl sil
        and sil, dl
        cmp sil, 1
        jne invaders_LBB0_4
        lea rdx, [rcx + 1]
        mov dword[name_pos], edx
        lea rdx, [player]
        mov byte[rcx + rdx], al
        mov byte[rcx + rdx + 1], 0
        jmp invaders_LBB0_4
invaders_LBB0_433:
        cmp ecx, 72
        jne invaders_LBB0_436
        cmp dword[bullet_y], 0
        jne invaders_LBB0_436
        add eax, 11
        mov dword[bullet_x], eax
        mov dword[bullet_y], 421
        jmp invaders_LBB0_4
invaders_LBB0_454:
        setne dil
        shl dil, 2
        add dil, 13
        lea r8, [records]
        mov byte[rdx + r8], dil
invaders_LBB0_456:
        cmp esi, 1
        setne dil
        shl dil, 2
        add dil, 13
        mov byte[rdx + r8 + 1], dil
invaders_LBB0_458:
        cmp esi, 2
        setne dil
        shl dil, 2
        add dil, 13
        mov byte[rdx + r8 + 2], dil
invaders_LBB0_460:
        cmp esi, 3
        setne dil
        shl dil, 2
        add dil, 13
        mov byte[rdx + r8 + 3], dil
invaders_LBB0_462:
        cmp esi, 4
        setne dil
        shl dil, 2
        add dil, 13
        mov byte[rdx + r8 + 4], dil
invaders_LBB0_464:
        cmp esi, 5
        setne dil
        shl dil, 2
        add dil, 13
        mov byte[rdx + r8 + 5], dil
invaders_LBB0_466:
        cmp esi, 6
        setne dil
        shl dil, 2
        add dil, 13
        mov byte[rdx + r8 + 6], dil
invaders_LBB0_468:
        cmp esi, 7
        setne dil
        shl dil, 2
        add dil, 13
        mov byte[rdx + r8 + 7], dil
invaders_LBB0_470:
        cmp esi, 8
        setne dil
        shl dil, 2
        add dil, 13
        mov byte[rdx + r8 + 8], dil
        mov rdi, r8
invaders_LBB0_472:
        cmp esi, 9
        setne sil
        shl sil, 2
        add sil, 13
invaders_LBB0_474:
        mov byte[rdx + rdi + 9], sil
        mov ecx, ecx
        mov byte[rdi + 4*rcx + 100], al
        mov byte[rdi + 4*rcx + 101], ah
        mov edx, eax
        shr edx, 16
        mov byte[rdi + 4*rcx + 102], dl
        shr eax, 24
        mov byte[rdi + 4*rcx + 103], al
        mov eax, 4
        align 16, 0x90
invaders_LBB0_475:
        movzx ecx, byte[rax + rdi - 4]
        movzx edx, byte[rax + rdi - 3]
        rol cl, 1
        rol dl, 1
        mov byte[rbp + rax - 260], cl
        movzx ecx, byte[rax + rdi - 2]
        rol cl, 1
        mov byte[rbp + rax - 259], dl
        movzx edx, byte[rax + rdi - 1]
        rol dl, 1
        mov byte[rbp + rax - 258], cl
        movzx ecx, byte[rax + rdi]
        rol cl, 1
        mov byte[rbp + rax - 257], dl
        mov byte[rbp + rax - 256], cl
        add rax, 5
        cmp rax, 144
        jne invaders_LBB0_475
        mov edi, 11
        mov r8d, 140
        xor esi, esi
        lea rdx, [path]
        lea rcx, [rbp - 256]
        call native_call
        xorps xmm1, xmm1
invaders_LBB0_477:
        mov dword[mode], 5
        lea r8, [stars]
        jmp invaders_LBB0_4
invaders_LBB0_436:
        cmp ecx, 25
        jne invaders_LBB0_4
        jmp invaders_LBB0_437
invaders_LBB0_424:
        mov dword[mode], 4
        jmp invaders_LBB0_4
invaders_LBB0_413:
        mov ecx, 9
        cmp dword[records+136], eax
        jb invaders_LBB0_453
        jmp invaders_LBB0_477
invaders_LBB0_482:
        cmp eax, 2
        jne invaders_LBB0_483
        mov edx, 140
        lea rdi, [path]
        lea rbx, [rbp - 256]
        mov rsi, rbx
        call load_bounded
        lea rdi, [records]
        cmp rax, 140
        lea rax, [defaults]
        cmove rax, rbx
        mov ecx, 4
        align 16, 0x90
invaders_LBB0_426:
        movzx edx, byte[rax + rcx - 4]
        ror dl, 1
        movzx esi, byte[rax + rcx - 3]
        ror sil, 1
        mov byte[rcx + rdi - 4], dl
        movzx edx, byte[rax + rcx - 2]
        ror dl, 1
        mov byte[rcx + rdi - 3], sil
        movzx esi, byte[rax + rcx - 1]
        ror sil, 1
        mov byte[rcx + rdi - 2], dl
        movzx edx, byte[rax + rcx]
        ror dl, 1
        mov byte[rcx + rdi - 1], sil
        mov byte[rcx + rdi], dl
        add rcx, 5
        cmp rcx, 144
        jne invaders_LBB0_426
        mov dword[mode], 5
        lea r8, [stars]
        jmp invaders_LBB0_3
invaders_LBB0_437:
        lea rax, [frame+461404]
        xor ecx, ecx
        lea rdx, [sprites+165472]
        jmp invaders_LBB0_438
        align 16, 0x90
invaders_LBB0_445:
        inc rcx
        add rax, 2560
        add rdx, rsi
        add rdx, 4
        cmp rcx, 37
        je invaders_LBB0_446
invaders_LBB0_438:
        xor esi, esi
        jmp invaders_LBB0_439
        align 16, 0x90
invaders_LBB0_444:
        add rsi, 8
invaders_LBB0_439:
        mov edi, dword[rdx + rsi]
        and edi, r13d
        cmp edi, 16777215
        je invaders_LBB0_441
        mov dword[rax + rsi - 4], edi
invaders_LBB0_441:
        cmp rsi, 1240
        je invaders_LBB0_445
        mov edi, dword[rdx + rsi + 4]
        and edi, r13d
        cmp edi, 16777215
        je invaders_LBB0_444
        mov dword[rax + rsi], edi
        jmp invaders_LBB0_444
invaders_LBB0_446:
        mov edi, 640
        mov esi, 480
        call present
        mov dword[mode], 3
        lea r8, [stars]
        jmp invaders_LBB0_3
invaders_LBB0_483:
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
digits:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        mov r9d, esi
        mov dword[rbp - 56], edi
        mov eax, ecx
        mov byte[rbp + rax - 47], 0
        mov ecx, edx
        mov r8d, 3435973837
        imul r8, rcx
        shr r8, 35
        lea esi, [r8 + r8]
        lea esi, [rsi + 4*rsi]
        mov edi, edx
        sub edi, esi
        or dil, 48
        mov rsi, rax
        mov byte[rbp + rax - 48], dil
        dec rsi
        je invaders_LBB1_6
        mov esi, r8d
        imul rsi, rsi, 429496730
        shr rsi, 32
        add esi, esi
        lea esi, [rsi + 4*rsi]
        sub r8d, esi
        or r8b, 48
        mov rsi, rax
        mov byte[rbp + rax - 49], r8b
        add rsi, -2
        je invaders_LBB1_6
        imul rsi, rcx, 1374389535
        shr rsi, 37
        imul rdi, rsi, 429496730
        shr rdi, 32
        add edi, edi
        lea edi, [rdi + 4*rdi]
        sub esi, edi
        or sil, 48
        mov rdi, rax
        mov byte[rbp + rax - 50], sil
        add rdi, -3
        je invaders_LBB1_6
        imul rsi, rcx, 274877907
        shr rsi, 38
        imul rdi, rsi, 429496730
        shr rdi, 32
        add edi, edi
        lea edi, [rdi + 4*rdi]
        sub esi, edi
        or sil, 48
        mov rdi, rax
        mov byte[rbp + rax - 51], sil
        add rdi, -4
        je invaders_LBB1_6
        mov esi, 3518437209
        imul rsi, rcx
        shr rsi, 45
        imul rcx, rsi, 429496730
        shr rcx, 32
        add ecx, ecx
        lea ecx, [rcx + 4*rcx]
        sub esi, ecx
        or sil, 48
        mov rcx, rax
        mov byte[rbp + rax - 52], sil
        add rcx, -5
        je invaders_LBB1_6
        shr edx, 5
        imul rcx, rdx, 175921861
        shr rcx, 39
        imul rdx, rcx, 429496730
        shr rdx, 32
        add edx, edx
        lea edx, [rdx + 4*rdx]
        sub ecx, edx
        or cl, 48
        lea rdx, [rbp - 47]
        mov byte[rax + rdx - 6], cl
invaders_LBB1_6:
        movzx ebx, byte[rbp - 47]
        test bl, bl
        je invaders_LBB1_28
        lea rax, [rbp - 47]
        mov r8d, 16777215
        mov edi, dword[rbp - 56]
        jmp invaders_LBB1_8
        align 16, 0x90
invaders_LBB1_11:
        add edi, 20
invaders_LBB1_27:
        movzx ebx, byte[rax + 1]
        inc rax
        test bl, bl
        je invaders_LBB1_28
invaders_LBB1_8:
        cmp bl, 32
        je invaders_LBB1_11
        movzx ecx, bl
        cmp ecx, 13
        jne invaders_LBB1_12
        add r9d, 26
        mov edi, dword[rbp - 56]
        jmp invaders_LBB1_27
        align 16, 0x90
invaders_LBB1_12:
        lea ecx, [rbx - 48]
        xor r14d, r14d
        cmp cl, 10
        jae invaders_LBB1_14
        mov r15d, 91253
        mov r11d, 16
        mov dword[rbp - 52], 20
        mov ecx, -48
        mov r12d, 20
        jmp invaders_LBB1_18
invaders_LBB1_14:
        lea ecx, [rbx - 97]
        cmp cl, 26
        jae invaders_LBB1_16
        mov r12d, 12
        mov r15d, 70453
        mov dword[rbp - 52], 20
        mov r14d, 4
        mov ecx, -97
        mov r11d, 20
        jmp invaders_LBB1_18
invaders_LBB1_16:
        lea ecx, [rbx - 65]
        cmp cl, 25
        ja invaders_LBB1_27
        mov r12d, 20
        mov r15d, 76693
        mov dword[rbp - 52], 28
        mov ecx, -65
        mov r11d, 28
        align 16, 0x90
invaders_LBB1_18:
        movsx edx, bl
        add edx, ecx
        mov ecx, r11d
        imul ecx, r12d
        imul ecx, edx
        add ecx, r15d
        mov esi, r9d
        add r14d, r9d
        lea rdx, [sprites]
        lea rbx, [rdx + 4*rcx]
        movsxd rcx, edi
        movsxd r14, r14d
        mov r15d, r12d
        shl r11d, 2
        lea rdx, [r14 + 4*r14]
        shl rdx, 9
        lea r12, [rdx + 4*rcx]
        lea rcx, [frame]
        add r12, rcx
        xor r13d, r13d
        jmp invaders_LBB1_19
        align 16, 0x90
invaders_LBB1_25:
        inc r13
        add r12, 2560
        add rbx, rcx
        cmp r13, r15
        je invaders_LBB1_26
invaders_LBB1_19:
        lea rdx, [r14 + r13]
        mov r9d, edi
        xor ecx, ecx
        jmp invaders_LBB1_20
        align 16, 0x90
invaders_LBB1_24:
        add rcx, 4
        inc r9d
        cmp r11, rcx
        je invaders_LBB1_25
invaders_LBB1_20:
        cmp r9d, 639
        ja invaders_LBB1_24
        mov r10d, dword[rbx + rcx]
        and r10d, r8d
        cmp r10d, 16777215
        je invaders_LBB1_24
        cmp rdx, 479
        ja invaders_LBB1_24
        mov dword[r12 + rcx], r10d
        jmp invaders_LBB1_24
        align 16, 0x90
invaders_LBB1_26:
        add edi, dword[rbp - 52]
        mov r9d, esi
        jmp invaders_LBB1_27
invaders_LBB1_28:
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
invaders_L_str:
        db 72,105,100,110,112,108,97,121,114,115,32,105,110,118,97,100,101,114,115,13,75,111,108,105,98,114,105,79,83,32,118,101,114,115,105,111,110,13,13,114,101,108,101,97,115,101,100,32,117,110,100,101,114,32,71,80,76,13,109,97,107,101,32,116,104,105,115,32,103,97,109,101,32,98,101,116,116,101,114,13,105,102,32,121,111,117,32,119,97,110,116,32,116,111,0
invaders_L_str_1:
        db 69,110,116,101,114,32,121,111,117,114,32,110,97,109,101,32,104,105,103,104,115,99,111,114,101,114,33,0
invaders_L_str_2:
        db 115,99,111,114,101,32,0
invaders_L_str_3:
        db 108,101,118,101,108,32,0
        align 16
render_menu.points:
        dq invaders_L_str_4
        dq invaders_L_str_5
        dq invaders_L_str_6
        dq invaders_L_str_7
        dq invaders_L_str_8
        dq invaders_L_str_9
invaders_L_str_4:
        db 53,32,112,116,0
invaders_L_str_5:
        db 49,48,32,112,116,0
invaders_L_str_6:
        db 49,53,32,112,116,0
invaders_L_str_7:
        db 50,48,32,112,116,0
invaders_L_str_8:
        db 50,53,32,112,116,0
invaders_L_str_9:
        db 49,48,48,32,112,116,0
        align 16
enemy_images:
        dq img_enemy1
        dq img_enemy2
        dq img_enemy3
        dq img_enemy4
        dq img_enemy5
        align 4
img_enemy1:
        dd 1124
        dd 32
        dd 32
        align 4
img_enemy2:
        dd 2148
        dd 32
        dd 32
        align 4
img_enemy3:
        dd 3172
        dd 32
        dd 32
        align 4
img_enemy4:
        dd 4196
        dd 32
        dd 32
        align 4
img_enemy5:
        dd 5220
        dd 32
        dd 32
        align 16
levels:
        db 4,4,4,4,4,3,3,3,3,3,2,2,2,2,2,1,1,1,1,1,4,1,3,1,4,4,3,2,3,4,0,4,1,4,0,0,0,2,0,0,1,5,5,5,1,1,2,2,2,1,3,1,2,1,3,4,3,1,3,4,4,5,2,5,4,5,3,3,3,5,4,5,4,5,4,1,5,5,5,1,5,4,3,4,5,5,4,4,4,5,4,5,4,5,4,3,5,1,5,3,1,2,5,4,5,5,4,5,2,1,1,2,5,4,5,1,1,5,1,1,1,2,3,2,1,1,3,3,3,1,3,4,3,4,3,5,5,5,5,5,1,2,3,4,5,3,5,3,5,4,4,2,3,2,3,5,4,3,2,1
path:
        db 47,73,78,86,65,68,69,82,83,46,68,65,84,0
align 16
invaders_initial:
        align 4
        generator = invaders_rw + ($ - invaders_initial)
        dd 1172131093
invaders_initial_end:
align 8
invaders_constructors:
invaders_constructors_end:
virtual at 0x100600000
        align 4
mode:
        rb 4
        align 16
frame:
        rb 1228800
        align 16
stars:
        rb 2712
        align 1
player:
        rb 11
        align 4
bullet_y:
        rb 4
        align 4
bullet_x:
        rb 4
        align 4
ship_x:
        rb 4
        align 4
score:
        rb 4
        align 4
level:
        rb 4
        align 4
menu:
        rb 4
        align 4
intro:
        rb 4
        align 16
records:
        rb 140
        align 4
enemy_d:
        rb 4
        align 4
enemy_y:
        rb 4
        align 4
enemy_speed:
        rb 4
        align 4
enemy_x:
        rb 4
        align 16
enemies:
        rb 20
        align 4
alien_x:
        rb 4
        align 4
name_pos:
        rb 4
align 16
invaders_rw:
        rb invaders_initial_end - invaders_initial
end virtual
