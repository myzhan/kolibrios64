; Generated native x86-64 assembly.
game_min:
        push rbp
        mov rbp, rsp
        mov eax, esi
        cmp edi, esi
        cmovl eax, edi
        pop rbp
        ret
game_max:
        push rbp
        mov rbp, rsp
        mov eax, esi
        cmp edi, esi
        cmovg eax, edi
        pop rbp
        ret
game_randomize:
        push rbp
        mov rbp, rsp
        call system_seed
        mov dword[game_seed], eax
        pop rbp
        ret
        align 8
sst_LCPI3_0:
        dq 0x40a20e0000000000
game_game_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov rbx, rsi
        mov r14d, edi
        call game_prelim
        cmp r14d, 2
        jl sst_LBB3_7
        mov rdi, qword[rbx + 8]
        lea rsi, [sst_L_str_17]
        call game_strcmp
        test eax, eax
        jne sst_LBB3_4
        mov dword[game_coordfixed], 1
        dec r14d
        cmp r14d, 2
        jb sst_LBB3_7
        add rbx, 8
sst_LBB3_4:
        mov dword[game_fromcommandline], 1
        mov byte[game_line], 0
        add rbx, 8
        lea r15, [game_line]
        lea r12, [sst_L_str_18]
sst_LBB3_5:
        cmp r14d, 2
        jl sst_LBB3_8
        dec r14d
        mov rsi, qword[rbx]
        mov rdi, r15
        call game_strcat
        mov rdi, r15
        mov rsi, r12
        call game_strcat
        add rbx, 8
        jmp sst_LBB3_5
sst_LBB3_7:
        and dword[game_fromcommandline], 0
sst_LBB3_8:
        lea r12, [game_line]
        push 1
        pop r15
        lea rbx, [game_d]
        push 2
        pop r13
sst_LBB3_9:
        call game_setup
        cmp dword[game_a+100], 0
        je sst_LBB3_17
        xor edi, edi
        call game_score
        and dword[game_a+100], 0
sst_LBB3_11:
        mov edi, r13d
        call game_skip
        call game_stars
        mov edi, r15d
        call game_skip
        cmp dword[game_a+208], 0
        je sst_LBB3_15
        cmp dword[game_a+100], 0
        je sst_LBB3_15
        xor edi, edi
        lea rsi, [sst_L_str_19]
        xor eax, eax
        call game_fprintf
        call game_ja
        test eax, eax
        je sst_LBB3_15
        and dword[game_linecount], 0
        lea rax, [game_line+1]
        mov qword[game_linep], rax
        mov byte[game_line+1], 0
        xor edi, edi
        call game_freeze
sst_LBB3_15:
        xor edi, edi
        lea rsi, [sst_L_str_20]
        xor eax, eax
        call game_fprintf
        call game_ja
        test eax, eax
        jne sst_LBB3_9
        jmp sst_LBB3_16
sst_LBB3_17:
        and dword[game_a+96], 0
        and qword[game_a+376], 0
sst_LBB3_18:
        and dword[game_linecount], 0
        mov qword[game_linep], r12
        mov byte[game_line], 0
        mov edi, r15d
        call game_skip
        lea rdi, [sst_L_str_834]
        call game_proutn
        call game_scan
        test eax, eax
        je sst_LBB3_18
        mov r13d, r15d
        lea r15, [game_commands]
        xor r14d, r14d
sst_LBB3_20:
        cmp r14, 29
        je sst_LBB3_21
        mov rdi, qword[r15]
        call game_isit
        test eax, eax
        jne sst_LBB3_26
        inc r14
        add r15, 8
        jmp sst_LBB3_20
sst_LBB3_21:
        push 29
        pop r14
        mov r15d, r13d
sst_LBB3_22:
        cmp r14, 37
        je sst_LBB3_66
        lea rax, [game_commands]
        mov rdi, qword[rax + 8*r14]
        lea rsi, [game_citem]
        call game_strcmp
        test eax, eax
        je sst_LBB3_65
        inc r14
        jmp sst_LBB3_22
sst_LBB3_65:
        cmp r14, 33
        jne sst_LBB3_27
sst_LBB3_66:
        cmp dword[game_a+52], 2
        jg sst_LBB3_68
        lea rdi, [sst_L_str_835]
        call game_prout
        mov edi, r15d
        call game_listCommands
        jmp sst_LBB3_18
sst_LBB3_68:
        lea rdi, [sst_L_str_836]
        call game_prout
        jmp sst_LBB3_18
sst_LBB3_26:
        mov r15d, r13d
sst_LBB3_27:
        test r14d, r14d
        je sst_LBB3_69
        cmp r14d, 1
        je sst_LBB3_71
        cmp r14d, 2
        je sst_LBB3_72
        cmp r14d, 3
        je sst_LBB3_79
        cmp r14d, 4
        je sst_LBB3_80
        cmp r14d, 5
        je sst_LBB3_81
        cmp r14d, 6
        je sst_LBB3_83
        cmp r14d, 7
        je sst_LBB3_84
        cmp r14d, 8
        je sst_LBB3_85
        cmp r14d, 9
        je sst_LBB3_86
        cmp r14d, 10
        je sst_LBB3_87
        cmp r14d, 11
        je sst_LBB3_89
        cmp r14d, 12
        je sst_LBB3_90
        cmp r14d, 13
        je sst_LBB3_91
        cmp r14d, 14
        je sst_LBB3_92
        cmp r14d, 15
        je sst_LBB3_93
        cmp r14d, 16
        je sst_LBB3_94
        cmp r14d, 17
        je sst_LBB3_95
        cmp r14d, 18
        je sst_LBB3_96
        cmp r14d, 19
        je sst_LBB3_97
        cmp r14d, 20
        je sst_LBB3_98
        cmp r14d, 21
        je sst_LBB3_99
        cmp r14d, 22
        je sst_LBB3_100
        cmp r14d, 23
        je sst_LBB3_101
        cmp r14d, 25
        je sst_LBB3_103
        cmp r14d, 26
        je sst_LBB3_104
        cmp r14d, 27
        je sst_LBB3_106
        cmp r14d, 28
        je sst_LBB3_107
        cmp r14d, 29
        je sst_LBB3_108
        cmp r14d, 30
        je sst_LBB3_109
        cmp r14d, 31
        je sst_LBB3_110
        cmp r14d, 32
        je sst_LBB3_112
        cmp r14d, 34
        je sst_LBB3_113
        cmp r14d, 35
        je sst_LBB3_114
        cmp r14d, 36
        je sst_LBB3_115
        cmp r14d, 24
        push 2
        pop r13
        je sst_LBB3_102
        jmp sst_LBB3_63
sst_LBB3_86:
        call game_impuls
        jmp sst_LBB3_141
sst_LBB3_93:
        call game_beam
        jmp sst_LBB3_141
sst_LBB3_95:
        call game_usecrystals
        jmp sst_LBB3_141
sst_LBB3_89:
        call game_setwrp
        jmp sst_LBB3_141
sst_LBB3_97:
        call game_preport
        jmp sst_LBB3_141
sst_LBB3_99:
        xor r14d, r14d
        xor edi, edi
        call game_report
        jmp sst_LBB3_142
sst_LBB3_84:
        call game_dreprt
        jmp sst_LBB3_141
sst_LBB3_90:
        push 3
        pop rdi
        jmp sst_LBB3_70
sst_LBB3_104:
        call game_cloak
        cmp dword[game_a+184], 0
        je sst_LBB3_141
        push 2
        pop r13
        mov edi, r13d
        call game_attack
        mov qword[game_a+180], 1
        jmp sst_LBB3_63
sst_LBB3_103:
        call game_probe
        jmp sst_LBB3_141
sst_LBB3_92:
        call game_orbit
        jmp sst_LBB3_88
sst_LBB3_87:
        call game_waiting
        jmp sst_LBB3_88
sst_LBB3_81:
        mov edi, r15d
        call game_sheild
        cmp dword[game_a+84], 0
        je sst_LBB3_141
        push 2
        pop r13
        mov edi, r13d
        call game_attack
        and dword[game_a+104], 0
        jmp sst_LBB3_63
sst_LBB3_96:
        call game_shuttle
        jmp sst_LBB3_88
sst_LBB3_108:
        call game_abandn
        jmp sst_LBB3_141
sst_LBB3_106:
        call game_capture
        jmp sst_LBB3_88
sst_LBB3_85:
        xor r14d, r14d
        xor edi, edi
        call game_chart
        jmp sst_LBB3_142
sst_LBB3_100:
        call game_eta
        jmp sst_LBB3_141
sst_LBB3_69:
        mov edi, r15d
sst_LBB3_70:
        call game_srscan
        jmp sst_LBB3_141
sst_LBB3_71:
        call game_lrscan
        jmp sst_LBB3_141
sst_LBB3_83:
        call game_dock
        jmp sst_LBB3_141
sst_LBB3_72:
        call game_phasers
        jmp sst_LBB3_73
sst_LBB3_80:
        mov edi, r15d
        call game_warp
        jmp sst_LBB3_141
sst_LBB3_101:
        mov edi, r15d
        call game_listCommands
        jmp sst_LBB3_141
sst_LBB3_114:
        mov dword[game_a+100], 1
        jmp sst_LBB3_141
sst_LBB3_112:
        call game_deathray
        jmp sst_LBB3_88
sst_LBB3_113:
        call game_help
        jmp sst_LBB3_141
sst_LBB3_98:
        push 2
        pop r13
        mov edi, r13d
        call game_srscan
        jmp sst_LBB3_63
sst_LBB3_115:
        call game_scan
        test eax, eax
        je sst_LBB3_116
        jmp sst_LBB3_117
sst_LBB3_109:
        call game_dstrct
        jmp sst_LBB3_141
sst_LBB3_110:
        xor r14d, r14d
        xor edi, edi
        call game_freeze
        cmp dword[game_a+52], 4
        push 2
        pop r13
        jl sst_LBB3_143
        lea rdi, [sst_L_str_837]
        call game_prout
sst_LBB3_63:
        xor r14d, r14d
        jmp sst_LBB3_143
sst_LBB3_107:
        mov edi, r15d
        call game_score
        jmp sst_LBB3_141
sst_LBB3_79:
        call game_photon
sst_LBB3_73:
        cmp dword[game_a+84], 0
        je sst_LBB3_141
        cmp dword[game_a+156], 0
        mov r14b, 1
        push 2
        pop r13
        je sst_LBB3_143
        movsd xmm0, qword[game_d+1072]
        ucomisd xmm0, qword[sst_LCPI3_0]
        jb sst_LBB3_143
        cmp dword[game_a+192], 0
        jne sst_LBB3_143
        cmp dword[game_a+180], 0
        je sst_LBB3_143
        lea rdi, [sst_L_str_235]
        call game_prout
        inc dword[game_a+188]
        mov dword[game_a+192], 1
        jmp sst_LBB3_143
sst_LBB3_94:
        call game_mine
sst_LBB3_88:
        cmp dword[game_a+84], 0
        setne r14b
        jmp sst_LBB3_142
sst_LBB3_91:
        call game_sensor
        jmp sst_LBB3_141
sst_LBB3_116:
        lea rdi, [sst_L_str_879]
        call game_proutn
        call game_scan
        test eax, eax
        je sst_LBB3_141
sst_LBB3_117:
        lea r15, [game_commands]
        xor r14d, r14d
sst_LBB3_118:
        cmp r14, 37
        je sst_LBB3_123
        mov r12, qword[r15]
        mov rdi, r12
        lea rsi, [game_citem]
        call game_strcmp
        test eax, eax
        je sst_LBB3_121
        inc r14
        add r15, 8
        jmp sst_LBB3_118
sst_LBB3_121:
        cmp r14d, 23
        je sst_LBB3_124
        cmp r14d, 37
        jne sst_LBB3_125
sst_LBB3_123:
        mov r15d, r13d
        mov edi, r13d
        call game_skip
        lea rdi, [sst_L_str_880]
        call game_prout
        xor edi, edi
        call game_listCommands
        and dword[game_linecount], 0
        lea r12, [game_line]
        mov qword[game_linep], r12
        mov byte[game_line], 0
        mov edi, r13d
        call game_skip
        jmp sst_LBB3_116
sst_LBB3_124:
        lea r14, [rbp - 80]
        mov rdi, r14
        lea rsi, [sst_L_str_881]
        call game_strcpy
        jmp sst_LBB3_127
sst_LBB3_125:
        lea r14, [rbp - 80]
        mov rdi, r14
        lea rsi, [sst_L_str_882]
        call game_strcpy
        push 13
        pop rax
sst_LBB3_126:
        lea ecx, [rax - 13]
        movsxd rcx, ecx
        movsx ecx, byte[r12 + rcx]
        lea edx, [rcx - 97]
        lea esi, [rcx - 32]
        cmp edx, 26
        movzx edx, sil
        cmovae edx, ecx
        cdqe
        mov byte[rbp + rax - 80], dl
        inc eax
        test dl, dl
        jne sst_LBB3_126
sst_LBB3_127:
        lea rdi, [sst_L_str_883]
        lea rsi, [sst_L_str_884]
        call game_fopen
        mov qword[rbp - 48], rax
        test rax, rax
        je sst_LBB3_128
        mov rdi, r14
        call game_strlen
        mov r12d, eax
        mov r15d, r13d
        lea r13, [rbp - 224]
sst_LBB3_130:
        mov rdi, r13
        mov esi, 132
        mov rdx, qword[rbp - 48]
        call game_fgets
        test rax, rax
        je sst_LBB3_131
        mov rdi, r13
        mov rsi, r14
        mov edx, r12d
        call game_strncmp
        test eax, eax
        jne sst_LBB3_130
        mov edi, r15d
        call game_skip
        lea rdi, [sst_L_str_889]
        call game_prout
        mov edi, r15d
        call game_skip
sst_LBB3_134:
        cmp byte[rbp - 224], 12
        je sst_LBB3_136
        mov rdi, r13
        call game_strlen
        dec eax
        cdqe
        mov byte[rbp + rax - 224], 0
        mov rdi, r13
        call game_prout
sst_LBB3_136:
        mov rdi, r13
        mov esi, 132
        mov rdx, qword[rbp - 48]
        call game_fgets
        test rax, rax
        je sst_LBB3_140
        lea rdi, [sst_L_str_890]
        call game_strlen
        mov r12d, eax
        mov r14, r13
sst_LBB3_138:
        cmp byte[r14], 0
        je sst_LBB3_134
        mov rdi, r14
        lea rsi, [sst_L_str_890]
        mov edx, r12d
        call game_strncmp
        inc r14
        test eax, eax
        jne sst_LBB3_138
        jmp sst_LBB3_140
sst_LBB3_128:
        lea rdi, [sst_L_str_885]
        call game_prout
        lea rdi, [sst_L_str_886]
        call game_prout
        lea rdi, [sst_L_str_887]
        call game_prout
        lea r12, [game_line]
        mov r15d, r13d
        jmp sst_LBB3_141
sst_LBB3_131:
        lea rdi, [sst_L_str_888]
        call game_prout
sst_LBB3_140:
        mov rdi, qword[rbp - 48]
        call game_fclose
        lea r12, [game_line]
sst_LBB3_141:
        xor r14d, r14d
sst_LBB3_142:
        push 2
        pop r13
sst_LBB3_143:
        cmp dword[game_a+100], 0
        jne sst_LBB3_11
        movsd xmm0, qword[game_a+376]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB3_145
        jnp sst_LBB3_146
sst_LBB3_145:
        call game_events
        cmp dword[game_a+100], 0
        jne sst_LBB3_11
sst_LBB3_146:
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rax, rax, 36
        add rax, rbx
        cmp dword[rax + 4*rcx + 32], 1000
        jne sst_LBB3_148
        xor edi, edi
        call game_atover
        jmp sst_LBB3_143
sst_LBB3_148:
        cmp dword[game_a+144], 0
        jne sst_LBB3_150
        call game_movetho
sst_LBB3_150:
        cmp dword[game_a+96], 0
        sete al
        test r14b, al
        je sst_LBB3_151
        mov edi, r13d
        call game_attack
        cmp dword[game_a+100], 0
        jne sst_LBB3_11
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rax, rax, 36
        add rax, rbx
        cmp dword[rax + 4*rcx + 32], 1000
        jne sst_LBB3_17
        xor edi, edi
        call game_atover
        mov r14b, 1
        jmp sst_LBB3_143
sst_LBB3_151:
        cmp dword[game_a+100], 0
        jne sst_LBB3_11
        jmp sst_LBB3_17
sst_LBB3_16:
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_21]
        call game_prout
        xor eax, eax
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB3_102:
        call game_clearscreen
        push 1
        pop rbx
        mov edi, ebx
        call game_freeze
        mov edi, ebx
        call game_exit
game_prelim:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 2
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_51]
        call game_prout
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_52]
        call game_prout
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_skip
game_strcmp:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call game_strlen
        lea edx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp game_strncmp
game_strcat:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call game_strlen
        movsxd rdi, eax
        add rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp game_strcpy
        align 16
sst_LCPI7_0:
        dq 0x40b3880000000000
        dq 0x40a3880000000000
sst_LCPI7_3:
        dq 0x4014000000000000
        dq 0x4039000000000000
sst_LCPI7_14:
        dq 0x46293e5939a08cea
        dq 0x46293e5939a08cea
        align 8
sst_LCPI7_1:
        dq 0x4008000000000000
sst_LCPI7_2:
        dq 0x4000000000000000
sst_LCPI7_4:
        dq 0x403f000000000000
sst_LCPI7_5:
        dq 0x4034000000000000
sst_LCPI7_6:
        dq 0x4059000000000000
sst_LCPI7_7:
        dq 0x3fd0000000000000
sst_LCPI7_8:
        dq 0x3fe0000000000000
sst_LCPI7_9:
        dq 0x3ff8000000000000
sst_LCPI7_10:
        dq 0x3ff0000000000000
sst_LCPI7_11:
        dq 0x3fd3333333333333
sst_LCPI7_12:
        dq 0x3fd1c5d63886594b
sst_LCPI7_13:
        dq 0x46293e5939a08cea
sst_LCPI7_15:
        dq 0x4022000000000000
sst_LCPI7_16:
        dq 0x4018000000000000
sst_LCPI7_17:
        dq 0x3fe8000000000000
sst_LCPI7_18:
        dq 0x3fb999999999999a
game_setup:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        and dword[game_a+88], 0
        and dword[game_a+100], 0
        call game_choose
        test eax, eax
        je sst_LBB7_1
sst_LBB7_75:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB7_1:
        mov dword[game_a+28], 69
        movapd xmm0, dqword[sst_LCPI7_0]
        movupd dqword[game_a+280], xmm0
        movupd dqword[game_a+312], xmm0
        and qword[game_a+328], 0
        and dword[game_a+104], 0
        mov rax, 4616189618054758400
        mov qword[game_a+296], rax
        mov qword[game_a+352], rax
        lea rdi, [game_a+32]
        lea rsi, [game_a+36]
        call game_iran8
        lea rdi, [game_a+40]
        lea rsi, [game_a+44]
        call game_iran10
        push 10
        pop rax
        mov dword[game_a+16], eax
        mov dword[game_a+24], eax
        call game_Rand
        mulsd xmm0, qword[sst_LCPI7_1]
        addsd xmm0, qword[sst_LCPI7_2]
        cvttsd2si eax, xmm0
        mov dword[game_a+256], eax
        movapd xmm0, dqword[sst_LCPI7_3]
        movupd dqword[game_a+336], xmm0
        xor eax, eax
        lea rcx, [game_damage]
sst_LBB7_2:
        cmp rax, 136
        je sst_LBB7_4
        and qword[rax + rcx], 0
        add rax, 8
        jmp sst_LBB7_2
sst_LBB7_4:
        and qword[game_a+216], 0
        call game_Rand
        mulsd xmm0, qword[sst_LCPI7_4]
        addsd xmm0, qword[sst_LCPI7_5]
        cvttpd2dq xmm0, xmm0
        cvtdq2pd xmm0, xmm0
        mulsd xmm0, qword[sst_LCPI7_6]
        movsd qword[game_d+1072], xmm0
        and dword[game_d+828], 0
        movapd dqword[rbp - 64], xmm0
        movsd qword[game_a+304], xmm0
        and qword[game_a+72], 0
        and dword[game_a+80], 0
        and qword[game_d+24], 0
        and dword[game_d+16], 0
        and qword[game_d+836], 0
        and dword[game_a+160], 0
        and dword[game_a+204], 0
        and dword[game_a+136], 0
        and dword[game_a+176], 0
        mov qword[game_a+168], 1
        or dword[game_a+128], -1
        mov dword[game_a+92], 1
        movsd xmm0, qword[sst_LCPI7_7]
        movups dqword[game_a+384], xmm0
        push 1
        pop rax
        lea rcx, [game_starch+40]
        lea rdx, [game_d+532]
sst_LBB7_5:
        cmp rax, 9
        je sst_LBB7_10
        xor esi, esi
sst_LBB7_7:
        cmp rsi, 8
        je sst_LBB7_9
        and dword[rcx + 4*rsi], 0
        and dword[rdx + 4*rsi], 0
        inc rsi
        jmp sst_LBB7_7
sst_LBB7_9:
        inc rax
        add rcx, 36
        add rdx, 36
        jmp sst_LBB7_5
sst_LBB7_10:
        movsd xmm0, qword[game_a+272]
        mulsd xmm0, qword[sst_LCPI7_8]
        call game_expran
        movapd xmm1, dqword[rbp - 64]
        addsd xmm1, xmm0
        movsd qword[game_future+8], xmm1
        movsd xmm0, qword[game_d+1072]
        movsd qword[rbp - 64], xmm0
        cvtsi2sd xmm1, dword[game_d+8]
        movsd xmm0, qword[game_a+272]
        divsd xmm0, xmm1
        mulsd xmm0, qword[sst_LCPI7_9]
        call game_expran
        addsd xmm0, qword[rbp - 64]
        movsd qword[game_future+16], xmm0
        movsd xmm0, qword[game_d+1072]
        addsd xmm0, qword[sst_LCPI7_10]
        movsd qword[rbp - 64], xmm0
        call game_Rand
        addsd xmm0, qword[rbp - 64]
        movsd qword[game_future+24], xmm0
        movsd xmm0, qword[game_d+1072]
        movsd qword[rbp - 64], xmm0
        movsd xmm0, qword[game_a+272]
        mulsd xmm0, qword[sst_LCPI7_11]
        call game_expran
        addsd xmm0, qword[rbp - 64]
        movsd qword[game_future+32], xmm0
        mov rax, 5055640609639927018
        mov qword[game_future+40], rax
        cmp dword[game_d+824], 0
        je sst_LBB7_11
        movsd xmm0, qword[game_d+1072]
        addsd xmm0, qword[sst_LCPI7_12]
        jmp sst_LBB7_13
sst_LBB7_11:
        movsd xmm0, qword[sst_LCPI7_13]
sst_LBB7_13:
        movsd qword[game_future+48], xmm0
        movapd xmm0, dqword[sst_LCPI7_14]
        movupd dqword[game_future+56], xmm0
        mov qword[game_a+408], rax
        and dword[game_a+12], 0
        push 1
        pop rbx
        lea r14, [game_d+72]
sst_LBB7_14:
        cmp rbx, 9
        je sst_LBB7_19
        xor r15d, r15d
sst_LBB7_16:
        cmp r15, 8
        je sst_LBB7_18
        call game_Rand
        mulsd xmm0, qword[sst_LCPI7_15]
        addsd xmm0, qword[sst_LCPI7_10]
        cvttsd2si eax, xmm0
        add dword[game_a+12], eax
        mov dword[r14 + 4*r15], eax
        inc r15
        jmp sst_LBB7_16
sst_LBB7_18:
        inc rbx
        add r14, 36
        jmp sst_LBB7_14
sst_LBB7_19:
        push 1
        pop rcx
        lea r15, [game_d]
        push 6
        pop r13
sst_LBB7_20:
        cmp ecx, dword[game_a+4]
        jg sst_LBB7_29
        mov dword[rbp - 76], ecx
        mov eax, ecx
        dec rax
        mov qword[rbp - 88], rax
sst_LBB7_22:
        lea rdi, [rbp - 48]
        lea rsi, [rbp - 44]
        call game_iran8
        mov ebx, dword[rbp - 48]
        movsxd rax, ebx
        mov r14d, dword[rbp - 44]
        movsxd rcx, r14d
        imul rax, rax, 36
        mov qword[rbp - 72], rax
        add rax, r15
        mov qword[rbp - 64], rcx
        lea rax, [rax + 4*rcx]
        add rax, 32
        mov qword[rbp - 96], rax
        cmp dword[rax], 9
        jg sst_LBB7_22
        mov r12, qword[rbp - 88]
sst_LBB7_24:
        test r12d, r12d
        jle sst_LBB7_28
        mov eax, r12d
        and eax, 2147483647
        mov ecx, ebx
        sub ecx, dword[r15 + 4*rax + 444]
        cvtsi2sd xmm0, ecx
        mulsd xmm0, xmm0
        mov ecx, r14d
        sub ecx, dword[r15 + 4*rax + 468]
        cvtsi2sd xmm1, ecx
        mulsd xmm1, xmm1
        mov eax, r13d
        sub eax, dword[game_a+4]
        cvtsi2sd xmm2, eax
        addsd xmm1, xmm0
        mulsd xmm2, qword[sst_LCPI7_16]
        ucomisd xmm2, xmm1
        jbe sst_LBB7_27
        call game_Rand
        movsd xmm1, qword[sst_LCPI7_17]
        ucomisd xmm1, xmm0
        ja sst_LBB7_22
sst_LBB7_27:
        dec r12
        jmp sst_LBB7_24
sst_LBB7_28:
        mov ecx, dword[rbp - 76]
        movsxd rax, ecx
        mov dword[r15 + 4*rax + 444], ebx
        mov rdx, qword[rbp - 64]
        mov dword[r15 + 4*rax + 468], edx
        lea rax, [game_starch]
        mov rsi, qword[rbp - 72]
        add rsi, rax
        or dword[rsi + 4*rdx], -1
        mov rax, qword[rbp - 96]
        add dword[rax], 10
        inc ecx
        jmp sst_LBB7_20
sst_LBB7_29:
        mov r12d, dword[game_a]
        mov eax, dword[game_a+8]
        add eax, dword[game_d+824]
        sub r12d, eax
        cvtsi2sd xmm0, dword[game_a+52]
        mulsd xmm0, qword[sst_LCPI7_7]
        cvtsi2sd xmm1, dword[game_a+48]
        movsd xmm2, qword[sst_LCPI7_15]
        subsd xmm2, xmm1
        mulsd xmm2, xmm0
        addsd xmm2, qword[sst_LCPI7_10]
        cvttsd2si eax, xmm2
        cmp eax, 9
        push 9
        pop rcx
        cmovl ecx, eax
        cvtsi2sd xmm0, ecx
        movsd qword[rbp - 72], xmm0
        lea rbx, [rbp - 48]
        lea r14, [rbp - 44]
sst_LBB7_30:
        call game_Rand
        mulsd xmm0, xmm0
        movsd xmm1, qword[sst_LCPI7_10]
        subsd xmm1, xmm0
        mulsd xmm1, qword[rbp - 72]
        cvttsd2si r13d, xmm1
        cmp r12d, r13d
        mov dword[rbp - 64], r12d
        cmovl r13d, r12d
        imul r12d, r13d, 100
sst_LBB7_31:
        mov rdi, rbx
        mov rsi, r14
        call game_iran8
        movsxd rcx, dword[rbp - 48]
        movsxd rax, dword[rbp - 44]
        imul rdx, rcx, 36
        add rdx, r15
        mov ecx, dword[rdx + 4*rax + 32]
        add ecx, r12d
        cmp ecx, 999
        jg sst_LBB7_31
        lea rax, [rdx + 4*rax]
        add rax, 32
        mov r12d, dword[rbp - 64]
        sub r12d, r13d
        mov dword[rax], ecx
        test r12d, r12d
        jg sst_LBB7_30
        push 1
        pop rax
sst_LBB7_34:
        cmp eax, dword[game_a+8]
        jg sst_LBB7_35
        mov dword[rbp - 64], eax
        movsxd r13, eax
sst_LBB7_41:
        lea rdi, [rbp - 48]
        lea rsi, [rbp - 44]
        call game_iran8
        movsxd rbx, dword[rbp - 48]
        movsxd r14, dword[rbp - 44]
        imul rax, rbx, 36
        add rax, r15
        lea r12, [rax + 4*r14]
        add r12, 32
        mov eax, dword[r12]
        cmp eax, 98
        jg sst_LBB7_44
        call game_Rand
        movsd xmm1, qword[sst_LCPI7_17]
        ucomisd xmm1, xmm0
        ja sst_LBB7_41
        mov eax, dword[r12]
sst_LBB7_44:
        cmp eax, 899
        jg sst_LBB7_41
        push 90
        pop rcx
sst_LBB7_46:
        lea rdx, [rcx - 89]
        cmp rdx, r13
        jge sst_LBB7_50
        cmp dword[r15 + 4*rcx], ebx
        jne sst_LBB7_49
        cmp dword[r15 + 4*rcx + 44], r14d
        je sst_LBB7_41
sst_LBB7_49:
        inc rcx
        jmp sst_LBB7_46
sst_LBB7_50:
        add eax, 100
        mov dword[r12], eax
        mov dword[r15 + 4*r13 + 356], ebx
        mov dword[r15 + 4*r13 + 400], r14d
        mov eax, dword[rbp - 64]
        inc eax
        jmp sst_LBB7_34
sst_LBB7_35:
        push 1
        pop r12
        lea rbx, [rbp - 48]
        lea r14, [rbp - 44]
sst_LBB7_36:
        cmp r12d, dword[game_a+140]
        jg sst_LBB7_37
sst_LBB7_51:
        mov rdi, rbx
        mov rsi, r14
        call game_iran8
        movsxd rax, dword[rbp - 48]
        movsxd rcx, dword[rbp - 44]
        imul rdx, rax, 36
        add rdx, r15
        cmp dword[rdx + 4*rcx + 492], 0
        jg sst_LBB7_51
        lea rdx, [rdx + 4*rcx]
        add rdx, 492
        mov dword[rdx], 1
        movsxd rdx, r12d
        imul r13, rdx, 20
        mov dword[r13 + r15 + 844], eax
        mov dword[r13 + r15 + 848], ecx
        call game_Rand
        mulsd xmm0, qword[sst_LCPI7_1]
        addsd xmm0, qword[sst_LCPI7_10]
        cvttsd2si eax, xmm0
        mov dword[r13 + r15 + 852], eax
        call game_Rand
        mulsd xmm0, qword[sst_LCPI7_9]
        cvttsd2si eax, xmm0
        mov dword[r13 + r15 + 856], eax
        and dword[r13 + r15 + 860], 0
        inc r12d
        jmp sst_LBB7_36
sst_LBB7_37:
        push 1
        pop r12
        lea rbx, [rbp - 48]
        lea r14, [rbp - 44]
sst_LBB7_38:
        cmp r12d, dword[game_d+832]
        jg sst_LBB7_53
        mov rdi, rbx
        mov rsi, r14
        call game_iran8
        movsxd rax, dword[rbp - 48]
        movsxd rcx, dword[rbp - 44]
        imul rax, rax, 36
        add rax, r15
        add dword[rax + 4*rcx + 492], 10
        inc r12d
        jmp sst_LBB7_38
sst_LBB7_53:
        cmp dword[game_d+824], 0
        jle sst_LBB7_57
        lea rbx, [rbp - 48]
        lea r14, [rbp - 44]
sst_LBB7_55:
        mov rdi, rbx
        mov rsi, r14
        call game_iran8
        movsxd rax, dword[rbp - 48]
        movsxd rcx, dword[rbp - 44]
        imul rdx, rax, 36
        add rdx, r15
        cmp dword[rdx + 4*rcx + 32], 899
        jg sst_LBB7_55
        lea rdx, [rdx + 4*rcx]
        add rdx, 32
        mov dword[game_d+816], eax
        mov dword[game_d+820], ecx
        add dword[rdx], 100
sst_LBB7_57:
        call game_Rand
        movsd xmm1, qword[sst_LCPI7_18]
        ucomisd xmm1, xmm0
        jbe sst_LBB7_60
        cmp dword[game_a+108], -1
        je sst_LBB7_60
        lea rdi, [game_a+108]
        lea rsi, [game_a+112]
        call game_iran8
        jmp sst_LBB7_61
sst_LBB7_60:
        and qword[game_a+108], 0
sst_LBB7_61:
        push 3
        pop rdi
        call game_skip
        and dword[game_d], 0
        cmp dword[game_a+52], 1
        cvttsd2si edx, qword[game_d+1072]
        jne sst_LBB7_63
        lea rsi, [sst_L_str_79]
        xor edi, edi
        xor eax, eax
        call game_fprintf
        mov edx, dword[game_a]
        lea rsi, [sst_L_str_80]
        xor edi, edi
        xor eax, eax
        call game_fprintf
        lea rbx, [sst_L_str_81]
        jmp sst_LBB7_65
sst_LBB7_63:
        mov ecx, dword[game_a]
        lea rsi, [sst_L_str_82]
        xor edi, edi
        xor eax, eax
        call game_fprintf
        lea rbx, [sst_L_str_84]
        cmp dword[game_d+824], 0
        je sst_LBB7_65
        lea rsi, [sst_L_str_83]
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB7_65:
        cvttsd2si edx, qword[game_a+272]
        mov ecx, dword[game_a+4]
        xor edi, edi
        mov rsi, rbx
        xor eax, eax
        call game_fprintf
        push 1
        pop r14
        mov eax, dword[game_a+4]
        lea rbx, [sst_L_str_85]
sst_LBB7_66:
        cmp r14d, eax
        jg sst_LBB7_70
        movsxd rax, r14d
        mov esi, dword[r15 + 4*rax + 444]
        mov edx, dword[r15 + 4*rax + 468]
        xor edi, edi
        call game_cramlc
        mov eax, dword[game_a+4]
        cmp r14d, eax
        jge sst_LBB7_69
        mov rdi, rbx
        call game_proutn
        mov eax, dword[game_a+4]
sst_LBB7_69:
        inc r14d
        jmp sst_LBB7_66
sst_LBB7_70:
        push 2
        pop rbx
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_86]
        call game_proutn
        mov esi, dword[game_a+32]
        mov edx, dword[game_a+36]
        push 1
        pop rdi
        call game_cramlc
        lea rdi, [sst_L_str_18]
        call game_proutn
        mov esi, dword[game_a+40]
        mov edx, dword[game_a+44]
        mov edi, ebx
        call game_cramlc
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_87]
        call game_prout
        cmp dword[game_d+824], 0
        je sst_LBB7_72
        lea rdi, [sst_L_str_88]
        call game_proutn
sst_LBB7_72:
        push 1
        pop rdi
        call game_skip
        xor edi, edi
        call game_newqad
        cmp dword[game_a+144], 0
        je sst_LBB7_74
        mov rax, 4607182418800017408
        mov qword[game_a+328], rax
sst_LBB7_74:
        cmp dword[game_a+152], 0
        je sst_LBB7_75
        xor edi, edi
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_attack
        align 8
sst_LCPI8_0:
        dq 0x4014000000000000
sst_LCPI8_1:
        dq 0x407f400000000000
sst_LCPI8_2:
        dq 0x3fe0000000000000
game_score:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15d, edi
        movsd xmm4, qword[game_d+1072]
        subsd xmm4, qword[game_a+304]
        mov r12d, dword[game_d+832]
        test edi, edi
        jne sst_LBB8_2
        xor edi, edi
        movapd dqword[rbp - 64], xmm4
        call game_pause
        movapd xmm4, dqword[rbp - 64]
sst_LBB8_2:
        mov edx, dword[game_a+52]
        cmp dword[game_d+4], 0
        movsd xmm0, qword[sst_LCPI8_0]
        movapd xmm1, xmm0
        jne sst_LBB8_4
        movapd xmm1, xmm4
sst_LBB8_4:
        mov r8d, dword[game_d+28]
        mov eax, dword[game_d+24]
        lea r14d, [rax + r8]
        mov esi, dword[game_d+836]
        add r14d, esi
        mov edi, dword[game_a+88]
        imul r10d, edx, 100
        mov ebx, dword[game_a+28]
        cmp ebx, 70
        lea r9, [sst_L_str_783]
        lea r11, [sst_L_str_784]
        cmovne r11, r9
        mov qword[rbp - 72], r11
        setne cl
        test edi, edi
        cmove r10d, edi
        cmove r12d, edi
        xor edi, edi
        test r15d, r15d
        xorpd xmm2, xmm2
        cmpeqsd xmm2, xmm4
        movapd xmm3, xmm2
        andnpd xmm3, xmm1
        andpd xmm2, xmm0
        orpd xmm2, xmm3
        movapd xmm1, xmm4
        cmpltsd xmm1, xmm0
        andpd xmm2, xmm1
        andnpd xmm1, xmm4
        orpd xmm1, xmm2
        cvtsi2sd xmm0, r14d
        divsd xmm0, xmm1
        movsd qword[game_perdate], xmm0
        mulsd xmm0, qword[sst_LCPI8_1]
        addsd xmm0, qword[sst_LCPI8_2]
        mov r14d, r15d
        cvttsd2si r15d, xmm0
        cmovne r12d, edi
        imul r9d, dword[game_d+20], -100
        push -100
        pop r13
        mov byte[rbp - 41], cl
        shl r13d, cl
        imul r8d, r8d, 50
        mov dword[rbp - 64], ebx
        cmp ebx, 69
        cmovne edi, r13d
        mov dword[game_iskill], edx
        imul edx, dword[game_a+76], -45
        imul ecx, esi, 200
        add ecx, r8d
        add ecx, r9d
        imul esi, dword[game_d+828], 20
        sub eax, dword[game_d+840]
        imul eax, eax, 10
        add eax, esi
        imul esi, dword[game_d+16], -5
        mov dword[rbp - 48], r10d
        add ecx, r10d
        add ecx, r12d
        add ecx, edx
        add ecx, edi
        imul edx, dword[game_a+188], -100
        add ecx, esi
        add edx, eax
        imul eax, dword[game_d+1064], 3
        add eax, edx
        add ecx, r15d
        sub ecx, dword[game_a+72]
        add eax, ecx
        mov dword[game_iscore], eax
        cmp dword[game_a+92], 0
        jne sst_LBB8_6
        add eax, -200
        mov dword[game_iscore], eax
sst_LBB8_6:
        push 2
        pop rdi
        call game_skip
        mov ebx, r14d
        test r14d, r14d
        lea rax, [sst_L_str_759]
        lea rdi, [sst_L_str_760]
        cmovne rdi, rax
        call game_prout
        mov edx, dword[game_d+828]
        test edx, edx
        je sst_LBB8_8
        cmp edx, 2
        lea rax, [sst_L_str_761]
        lea rsi, [sst_L_str_762]
        cmovge rsi, rax
        imul ecx, edx, 20
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB8_8:
        test r12d, r12d
        je sst_LBB8_10
        cmp r12d, 2
        lea rax, [sst_L_str_763]
        lea rsi, [sst_L_str_764]
        cmovge rsi, rax
        xor edi, edi
        mov edx, r12d
        mov ecx, r12d
        xor eax, eax
        call game_fprintf
sst_LBB8_10:
        mov edx, dword[game_d+24]
        test edx, edx
        je sst_LBB8_12
        cmp edx, 2
        lea rax, [sst_L_str_765]
        lea rsi, [sst_L_str_766]
        cmovge rsi, rax
        imul ecx, edx, 10
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB8_12:
        mov edx, dword[game_d+28]
        test edx, edx
        je sst_LBB8_14
        cmp edx, 2
        lea rax, [sst_L_str_767]
        lea rsi, [sst_L_str_768]
        cmovge rsi, rax
        imul ecx, edx, 50
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB8_14:
        mov edx, dword[game_d+836]
        test edx, edx
        je sst_LBB8_16
        imul ecx, edx, 200
        lea rsi, [sst_L_str_769]
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB8_16:
        test r15d, r15d
        je sst_LBB8_18
        movsd xmm0, qword[game_perdate]
        lea rsi, [sst_L_str_770]
        xor edi, edi
        mov edx, r15d
        mov al, 1
        call game_fprintf
sst_LBB8_18:
        mov edx, dword[game_d+1064]
        test edx, edx
        je sst_LBB8_20
        cmp edx, 2
        lea rax, [sst_L_str_771]
        lea rsi, [sst_L_str_772]
        cmovge rsi, rax
        lea ecx, [rdx + 2*rdx]
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB8_20:
        mov edx, dword[game_d+16]
        test edx, edx
        je sst_LBB8_22
        cmp edx, 2
        lea rax, [sst_L_str_773]
        lea rsi, [sst_L_str_774]
        cmovge rsi, rax
        imul ecx, edx, -5
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB8_22:
        mov edx, dword[game_d+840]
        test edx, edx
        je sst_LBB8_24
        cmp edx, 2
        lea rax, [sst_L_str_775]
        lea rsi, [sst_L_str_776]
        cmovge rsi, rax
        imul ecx, edx, -10
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB8_24:
        mov edx, dword[game_d+20]
        test edx, edx
        je sst_LBB8_26
        cmp edx, 2
        lea rax, [sst_L_str_777]
        lea rsi, [sst_L_str_778]
        cmovge rsi, rax
        imul ecx, edx, -100
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB8_26:
        mov edx, dword[game_a+76]
        test edx, edx
        je sst_LBB8_28
        cmp edx, 2
        lea rax, [sst_L_str_779]
        lea rsi, [sst_L_str_780]
        cmovge rsi, rax
        imul ecx, edx, -45
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB8_28:
        mov edx, dword[game_a+72]
        test edx, edx
        je sst_LBB8_30
        cmp edx, 2
        lea rax, [sst_L_str_781]
        lea rsi, [sst_L_str_782]
        cmovge rsi, rax
        mov ecx, edx
        neg ecx
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB8_30:
        cmp dword[rbp - 64], 69
        je sst_LBB8_32
        xor edx, edx
        mov al, byte[rbp - 41]
        mov dl, al
        inc edx
        xor edi, edi
        mov rsi, qword[rbp - 72]
        mov ecx, r13d
        xor eax, eax
        call game_fprintf
sst_LBB8_32:
        mov edx, dword[game_a+188]
        test edx, edx
        jle sst_LBB8_34
        cmp edx, 1
        lea rax, [sst_L_str_786]
        lea rsi, [sst_L_str_785]
        cmove rsi, rax
        imul ecx, edx, -100
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB8_34:
        cmp dword[game_a+92], 0
        jne sst_LBB8_36
        lea rdi, [sst_L_str_787]
        call game_prout
sst_LBB8_36:
        cmp dword[game_a+88], 0
        je sst_LBB8_49
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_788]
        call game_proutn
        mov eax, dword[game_a+52]
        cmp eax, 1
        je sst_LBB8_38
        cmp eax, 5
        je sst_LBB8_46
        cmp eax, 3
        je sst_LBB8_44
        cmp eax, 4
        je sst_LBB8_45
        cmp eax, 2
        jne sst_LBB8_48
        lea rdi, [sst_L_str_790]
        jmp sst_LBB8_47
sst_LBB8_46:
        lea rdi, [sst_L_str_793]
        jmp sst_LBB8_47
sst_LBB8_45:
        lea rdi, [sst_L_str_792]
        jmp sst_LBB8_47
sst_LBB8_44:
        lea rdi, [sst_L_str_791]
        jmp sst_LBB8_47
sst_LBB8_38:
        lea rdi, [sst_L_str_789]
sst_LBB8_47:
        call game_proutn
sst_LBB8_48:
        lea rsi, [sst_L_str_794]
        xor edi, edi
        mov edx, dword[rbp - 48]
        xor eax, eax
        call game_fprintf
sst_LBB8_49:
        push 2
        pop rdi
        call game_skip
        mov edx, dword[game_iscore]
        lea rsi, [sst_L_str_795]
        xor edi, edi
        xor eax, eax
        call game_fprintf
        test ebx, ebx
        je sst_LBB8_51
        cmp dword[game_a+52], 2
        jg sst_LBB8_51
        lea rsi, [sst_L_str_796]
        xor edi, edi
        xor eax, eax
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_fprintf
sst_LBB8_51:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
game_skip:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        push 10
        pop r14
sst_LBB9_1:
        test ebx, ebx
        jle sst_LBB9_6
        mov eax, dword[game_linecount]
        inc eax
        mov dword[game_linecount], eax
        cmp eax, 23
        jl sst_LBB9_4
        xor edi, edi
        call game_pause
        jmp sst_LBB9_5
sst_LBB9_4:
        mov edi, r14d
        call game_putchar
sst_LBB9_5:
        dec ebx
        jmp sst_LBB9_1
sst_LBB9_6:
        pop rbx
        pop r14
        pop rbp
        ret
game_stars:
        push rbp
        mov rbp, rsp
        lea rdi, [sst_L_str_41]
        call game_proutn
        push 1
        pop rdi
        pop rbp
        jmp game_skip
game_fprintf:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 712
        mov r10, rsi
        mov rbx, rdi
        lea rsi, [rbp - 208]
        mov qword[rsi + 16], rdx
        mov qword[rsi + 24], rcx
        mov qword[rsi + 32], r8
        mov qword[rsi + 40], r9
        test al, al
        je sst_LBB11_4
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
sst_LBB11_4:
        mov rax, 206158430224
        lea r8, [rbp - 32]
        mov qword[r8], rax
        lea rax, [rbp + 16]
        mov qword[r8 + 8], rax
        mov qword[r8 + 16], rsi
        lea rsi, [rbp - 720]
        mov edx, 512
        mov rcx, r10
        call game_format
        test rbx, rbx
        jne sst_LBB11_2
        lea rdi, [rbp - 720]
        xor esi, esi
        call game_fputs
sst_LBB11_2:
        add rsp, 712
        pop rbx
        pop rbp
        ret
game_ja:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        and dword[game_linecount], 0
        lea r14, [game_line]
        mov qword[game_linep], r14
        mov byte[game_line], 0
        lea rbx, [sst_L_str_42]
sst_LBB12_1:
        call game_scan
        and dword[game_linecount], 0
        mov qword[game_linep], r14
        mov byte[game_line], 0
        movzx eax, byte[game_citem]
        cmp eax, 110
        je sst_LBB12_5
        cmp eax, 121
        je sst_LBB12_4
        mov rdi, rbx
        call game_proutn
        jmp sst_LBB12_1
sst_LBB12_4:
        push 1
        pop rax
        jmp sst_LBB12_6
sst_LBB12_5:
        xor eax, eax
sst_LBB12_6:
        pop rbx
        pop r14
        pop rbp
        ret
game_chew2:
        push rbp
        mov rbp, rsp
        and dword[game_linecount], 0
        lea rax, [game_line+1]
        mov qword[game_linep], rax
        mov byte[game_line+1], 0
        pop rbp
        ret
game_freeze:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        test edi, edi
        je sst_LBB14_2
        lea rdi, [game_citem]
        lea rsi, [sst_L_str_53]
        call game_strcpy
sst_LBB14_7:
        lea rdi, [game_citem]
        lea rsi, [sst_L_str_56]
        call game_fopen
        test rax, rax
        je sst_LBB14_10
        mov rbx, rax
        lea rdi, [game_d]
        mov esi, 1096
        mov rdx, rax
        call game_fwrite
        lea rdi, [game_snapsht]
        mov esi, 1096
        mov rdx, rbx
        call game_fwrite
        lea rdi, [game_quad]
        push 121
        pop rsi
        mov rdx, rbx
        call game_fwrite
        lea rdi, [game_kx]
        push 84
        pop r14
        mov rsi, r14
        mov rdx, rbx
        call game_fwrite
        lea rdi, [game_ky]
        mov rsi, r14
        mov rdx, rbx
        call game_fwrite
        lea rdi, [game_starch]
        mov esi, 324
        mov rdx, rbx
        call game_fwrite
        lea rdi, [game_kpower]
        mov esi, 168
        mov rdx, rbx
        call game_fwrite
        lea rdi, [game_kdist]
        mov esi, 168
        mov rdx, rbx
        call game_fwrite
        lea rdi, [game_kavgd]
        mov esi, 168
        mov rdx, rbx
        call game_fwrite
        lea rdi, [game_damage]
        mov esi, 136
        mov rdx, rbx
        call game_fwrite
        lea rdi, [game_future]
        push 72
        pop rsi
        mov rdx, rbx
        call game_fwrite
        lea rdi, [game_a]
        mov esi, 456
        mov rdx, rbx
        call game_fwrite
        lea rdi, [game_passwd]
        push 10
        pop rsi
        mov rdx, rbx
        call game_fwrite
        mov rdi, rbx
        add rdi, 144
        call game_snapshot_checksum
        lea rdi, [rbp - 20]
        mov dword[rdi], eax
        push 4
        pop rsi
        mov rdx, rbx
        call game_fwrite
        mov rdi, rbx
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp game_fclose
sst_LBB14_2:
        call game_scan
        test eax, eax
        jne sst_LBB14_4
        lea rdi, [sst_L_str_54]
        call game_proutn
        call game_scan
sst_LBB14_4:
        cmp eax, 1
        jne sst_LBB14_9
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        lea rdi, [game_citem]
        push 46
        pop rsi
        call game_strchr
        test rax, rax
        jne sst_LBB14_7
        lea rdi, [game_citem]
        lea rsi, [sst_L_str_55]
        call game_strcat
        jmp sst_LBB14_7
sst_LBB14_10:
        lea rdi, [sst_L_str_57]
        call game_proutn
        lea rdi, [game_citem]
        call game_proutn
        push 1
        pop rdi
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp game_skip
sst_LBB14_9:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp game_huh
game_prout:
        push rbp
        mov rbp, rsp
        call game_proutn
        push 1
        pop rdi
        pop rbp
        jmp game_skip
game_cramen:
        push rbp
        mov rbp, rsp
        cmp edi, 32
        je sst_LBB16_17
        cmp edi, 35
        je sst_LBB16_19
        cmp edi, 42
        je sst_LBB16_14
        cmp edi, 66
        je sst_LBB16_16
        cmp edi, 67
        je sst_LBB16_12
        cmp edi, 84
        je sst_LBB16_18
        cmp edi, 80
        je sst_LBB16_15
        cmp edi, 82
        je sst_LBB16_8
        cmp edi, 83
        je sst_LBB16_13
        cmp edi, 75
        jne sst_LBB16_20
        lea rdi, [sst_L_str_23]
        jmp sst_LBB16_21
sst_LBB16_15:
        lea rdi, [sst_L_str_27]
        jmp sst_LBB16_21
sst_LBB16_19:
        lea rdi, [sst_L_str_31]
        jmp sst_LBB16_21
sst_LBB16_13:
        lea rdi, [sst_L_str_25]
        jmp sst_LBB16_21
sst_LBB16_8:
        lea rdi, [sst_L_str_22]
        jmp sst_LBB16_21
sst_LBB16_16:
        lea rdi, [sst_L_str_28]
        jmp sst_LBB16_21
sst_LBB16_20:
        lea rdi, [sst_L_str_32]
        jmp sst_LBB16_21
sst_LBB16_18:
        lea rdi, [sst_L_str_30]
        jmp sst_LBB16_21
sst_LBB16_12:
        lea rdi, [sst_L_str_24]
        jmp sst_LBB16_21
sst_LBB16_17:
        lea rdi, [sst_L_str_29]
        jmp sst_LBB16_21
sst_LBB16_14:
        lea rdi, [sst_L_str_26]
sst_LBB16_21:
        pop rbp
        jmp game_proutn
game_proutn:
        push rbp
        mov rbp, rsp
        xor esi, esi
        pop rbp
        jmp game_fputs
game_cramlc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        cmp edi, 1
        je sst_LBB18_1
        cmp edi, 2
        jne sst_LBB18_5
        lea rdi, [sst_L_str_34]
        jmp sst_LBB18_4
sst_LBB18_1:
        lea rdi, [sst_L_str_33]
sst_LBB18_4:
        call game_proutn
sst_LBB18_5:
        lea rdi, [sst_L_str_18]
        call game_proutn
        push 1
        pop r15
        mov edi, r14d
        mov esi, r15d
        call game_crami
        lea rdi, [sst_L_str_35]
        call game_proutn
        mov edi, ebx
        mov esi, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp game_crami
game_crami:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov ecx, esi
        mov r8d, edi
        lea rdx, [sst_L_str_44]
        lea rbx, [rbp - 32]
        push 16
        pop rsi
        mov rdi, rbx
        xor eax, eax
        call game_bufprint
        mov rdi, rbx
        call game_proutn
        add rsp, 24
        pop rbx
        pop rbp
        ret
game_crmena:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, r8d
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        cmp edi, 1
        jne sst_LBB20_2
        lea rdi, [sst_L_str_36]
        call game_proutn
sst_LBB20_2:
        mov edi, r12d
        call game_cramen
        lea rdi, [sst_L_str_37]
        call game_proutn
        mov edi, r15d
        mov esi, r14d
        mov edx, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp game_cramlc
game_crmshp:
        push rbp
        mov rbp, rsp
        mov eax, dword[game_a+28]
        cmp eax, 70
        lea rcx, [sst_L_str_39]
        lea rdx, [sst_L_str_40]
        cmove rdx, rcx
        cmp eax, 69
        lea rdi, [sst_L_str_38]
        cmovne rdi, rdx
        pop rbp
        jmp game_proutn
game_prouts:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp game_proutn
        align 16
sst_LCPI23_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
sst_LCPI23_1:
        dq 0x3e7ad7f29abcaf48
game_expran:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        xorpd xmm0, dqword[sst_LCPI23_0]
        movapd dqword[rbp - 16], xmm0
        call game_Rand
        addsd xmm0, qword[sst_LCPI23_1]
        call log
        mulsd xmm0, qword[rbp - 16]
        add rsp, 16
        pop rbp
        ret
        align 8
sst_LCPI24_0:
        dq 0x3f00000000000000
game_Rand:
        push rbp
        mov rbp, rsp
        imul eax, dword[game_seed], 1103515245
        add eax, 12345
        mov dword[game_seed], eax
        shr eax, 16
        and eax, 32767
        cvtsi2sd xmm0, eax
        mulsd xmm0, qword[sst_LCPI24_0]
        pop rbp
        ret
        align 8
sst_LCPI25_0:
        dq 0x4020000000000000
sst_LCPI25_1:
        dq 0x3ff0000000000000
game_iran8:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call game_Rand
        mulsd xmm0, qword[sst_LCPI25_0]
        addsd xmm0, qword[sst_LCPI25_1]
        cvttsd2si eax, xmm0
        mov dword[r14], eax
        call game_Rand
        mulsd xmm0, qword[sst_LCPI25_0]
        addsd xmm0, qword[sst_LCPI25_1]
        cvttsd2si eax, xmm0
        mov dword[rbx], eax
        pop rbx
        pop r14
        pop rbp
        ret
        align 8
sst_LCPI26_0:
        dq 0x4024000000000000
sst_LCPI26_1:
        dq 0x3ff0000000000000
game_iran10:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call game_Rand
        mulsd xmm0, qword[sst_LCPI26_0]
        addsd xmm0, qword[sst_LCPI26_1]
        cvttsd2si eax, xmm0
        mov dword[r14], eax
        call game_Rand
        mulsd xmm0, qword[sst_LCPI26_0]
        addsd xmm0, qword[sst_LCPI26_1]
        cvttsd2si eax, xmm0
        mov dword[rbx], eax
        pop rbx
        pop r14
        pop rbp
        ret
game_chew:
        push rbp
        mov rbp, rsp
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        pop rbp
        ret
        align 8
sst_LCPI28_0:
        dq 0x4024000000000000
sst_LCPI28_1:
        dq 0x412e848000000000
sst_LCPI28_2:
        dq 0x3fb999999999999a
        align 16
sst_LCPI28_3:
        dq 0x8000000000000000
        dq 0x8000000000000000
game_scan:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        and dword[game_linecount], 0
        and qword[game_aaitem], 0
        mov byte[game_citem], 0
        mov r15, qword[game_linep]
        cmp byte[r15], 0
        lea rbx, [game_line]
        jne sst_LBB28_9
        cmp r15, rbx
        jne sst_LBB28_6
        mov rdi, rbx
        mov esi, 128
        xor edx, edx
        call game_fgets
        cmp byte[game_line], 0
        je sst_LBB28_5
        lea r14, [game_line]
        mov rdi, r14
        call game_strlen
        dec eax
        cdqe
        cmp byte[rax + r14], 10
        jne sst_LBB28_8
        lea r14, [game_line]
        mov byte[rax + r14], 0
        jmp sst_LBB28_8
sst_LBB28_5:
        mov r14, rbx
        jmp sst_LBB28_8
sst_LBB28_6:
        mov qword[game_linep], rbx
        mov byte[game_line], 0
        xor eax, eax
sst_LBB28_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB28_8:
        mov qword[game_linep], r14
sst_LBB28_9:
        movsx eax, byte[r15]
        cmp eax, 32
        jne sst_LBB28_11
        inc r15
        mov r14, r15
        jmp sst_LBB28_8
sst_LBB28_11:
        movzx ecx, al
        test ecx, ecx
        jne sst_LBB28_13
        and dword[game_linecount], 0
        jmp sst_LBB28_6
sst_LBB28_13:
        mov edx, eax
        add edx, -58
        cmp edx, -11
        ja sst_LBB28_16
        cmp ecx, 46
        ja sst_LBB28_29
        mov ecx, ecx
        mov rdx, 114349209288704
        bt rdx, rcx
        jae sst_LBB28_29
sst_LBB28_16:
        lea ecx, [rax - 43]
        xor edx, edx
        test cl, -3
        sete dl
        xorpd xmm0, xmm0
        xor esi, esi
        movsd xmm1, qword[sst_LCPI28_0]
        movsd xmm2, qword[sst_LCPI28_1]
        mov ecx, edx
sst_LBB28_17:
        movsxd rdi, ecx
        movsx r9d, byte[r15 + rdi]
        lea r8d, [r9 - 48]
        cmp r8d, 9
        ja sst_LBB28_19
        mulsd xmm0, xmm1
        inc ecx
        cvtsi2sd xmm3, r8d
        addsd xmm0, xmm3
        dec esi
        ucomisd xmm0, xmm2
        ja sst_LBB28_6
        jmp sst_LBB28_17
sst_LBB28_19:
        cmp r9b, 46
        jne sst_LBB28_25
        test esi, esi
        jne sst_LBB28_22
        movsx esi, byte[r15 + rdi + 1]
        add esi, -58
        cmp esi, -10
        jb sst_LBB28_6
sst_LBB28_22:
        inc ecx
        movsd xmm1, qword[sst_LCPI28_2]
        movapd xmm2, xmm1
sst_LBB28_23:
        movsxd rsi, ecx
        movsx esi, byte[r15 + rsi]
        add esi, -48
        cmp esi, 9
        ja sst_LBB28_25
        cvtsi2sd xmm3, esi
        mulsd xmm3, xmm2
        addsd xmm0, xmm3
        mulsd xmm2, xmm1
        inc ecx
        jmp sst_LBB28_23
sst_LBB28_25:
        cmp ecx, edx
        je sst_LBB28_6
        cmp al, 45
        jne sst_LBB28_28
        xorpd xmm0, dqword[sst_LCPI28_3]
sst_LBB28_28:
        movsd qword[game_aaitem], xmm0
        movsxd rax, ecx
        add r15, rax
        mov qword[game_linep], r15
        push 2
        jmp sst_LBB28_35
sst_LBB28_29:
        inc r15
        lea rcx, [game_citem]
        mov rdx, rcx
sst_LBB28_30:
        test al, -33
        je sst_LBB28_34
        mov rsi, rdx
        sub rsi, rcx
        cmp rsi, 8
        jg sst_LBB28_33
        movsx esi, al
        lea edi, [rsi - 65]
        add al, 32
        cmp edi, 26
        movzx eax, al
        cmovae eax, esi
        mov byte[rdx], al
        inc rdx
sst_LBB28_33:
        mov qword[game_linep], r15
        mov al, byte[r15]
        inc r15
        jmp sst_LBB28_30
sst_LBB28_34:
        mov byte[rdx], 0
        push 1
sst_LBB28_35:
        pop rax
        jmp sst_LBB28_7
game_fgets:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, esi
        mov rbx, rdi
        test rdx, rdx
        je sst_LBB29_7
        dec r14d
        xor eax, eax
sst_LBB29_2:
        cmp r14, rax
        je sst_LBB29_6
        mov ecx, dword[rdx + 8]
        cmp ecx, dword[rdx + 12]
        jae sst_LBB29_5
        mov rsi, qword[rdx]
        lea edi, [rcx + 1]
        mov dword[rdx + 8], edi
        mov cl, byte[rsi + rcx]
        mov byte[rbx + rax], cl
        inc rax
        cmp cl, 10
        jne sst_LBB29_2
sst_LBB29_5:
        mov r14d, eax
        jmp sst_LBB29_6
sst_LBB29_7:
        add r14d, -2
        xor r15d, r15d
        push 3
        pop r12
sst_LBB29_8:
        call game_getchar
        cmp eax, 10
        je sst_LBB29_9
        mov r13d, eax
        cmp eax, 8
        sete al
        cmp r13d, 127
        sete cl
        or cl, al
        test r15d, r15d
        setne al
        and al, cl
        cmp al, 1
        jne sst_LBB29_12
        dec r15d
        lea rdi, [sst_L_str_891]
        mov rsi, r12
        call game_output
sst_LBB29_12:
        lea eax, [r13 - 32]
        cmp eax, 95
        setb al
        cmp r15d, r14d
        setl cl
        and cl, al
        cmp cl, 1
        jne sst_LBB29_8
        movsxd rax, r15d
        inc r15d
        mov byte[rbx + rax], r13b
        mov edi, r13d
        call game_putchar
        jmp sst_LBB29_8
sst_LBB29_9:
        movsxd rax, r15d
        inc r15d
        mov byte[rbx + rax], 10
        push 10
        pop rdi
        call game_putchar
        mov r14d, r15d
sst_LBB29_6:
        movsxd rcx, r14d
        mov byte[rbx + rcx], 0
        xor eax, eax
        test ecx, ecx
        cmovne rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
game_strlen:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
sst_LBB30_1:
        inc eax
        movsxd rcx, eax
        cmp byte[rdi + rcx], 0
        jne sst_LBB30_1
        pop rbp
        ret
game_cramf:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 72
        mov r8d, esi
        mov ecx, edi
        lea rdx, [sst_L_str_43]
        lea rbx, [rbp - 80]
        push 64
        pop rsi
        mov rdi, rbx
        mov al, 1
        call game_bufprint
        mov rdi, rbx
        call game_proutn
        add rsp, 72
        pop rbx
        pop rbp
        ret
game_bufprint:
        push rbp
        mov rbp, rsp
        sub rsp, 208
        mov r10, rdx
        mov rdx, rsi
        mov rsi, rdi
        lea rdi, [rbp - 208]
        mov qword[rdi + 24], rcx
        mov qword[rdi + 32], r8
        mov qword[rdi + 40], r9
        test al, al
        je sst_LBB32_2
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
sst_LBB32_2:
        lea r8, [rbp - 32]
        mov qword[r8 + 16], rdi
        lea rax, [rbp + 16]
        mov qword[r8 + 8], rax
        mov rax, 206158430232
        mov qword[r8], rax
        xor edi, edi
        mov rcx, r10
        call game_format
        add rsp, 208
        pop rbp
        ret
game_square:
        push rbp
        mov rbp, rsp
        mulsd xmm0, xmm0
        pop rbp
        ret
game_pause:
        cmp dword[game_a+180], 0
        je sst_LBB34_1
        ret
sst_LBB34_1:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        push 10
        pop rdi
        call game_putchar
        mov eax, dword[game_a+52]
        cmp ebx, 1
        jne sst_LBB34_3
        cmp eax, 3
        lea rax, [sst_L_str_45]
        lea rdi, [sst_L_str_46]
        cmovge rdi, rax
        call game_prout
        call game_getchar
        jmp sst_LBB34_4
sst_LBB34_3:
        cmp eax, 3
        lea rax, [sst_L_str_47]
        lea rdi, [sst_L_str_48]
        cmovge rdi, rax
        call game_proutn
        call game_getchar
        lea rdi, [sst_L_str_49]
        call game_proutn
        test ebx, ebx
        je sst_LBB34_5
sst_LBB34_4:
        call game_clearscreen
sst_LBB34_5:
        and dword[game_linecount], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
game_putchar:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rax, [rbp - 1]
        mov byte[rax], dil
        push 1
        pop rsi
        mov rdi, rax
        call game_output
        add rsp, 16
        pop rbp
        ret
game_getchar:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rdi, [rbp - 1]
        call read_key
        cmp rax, 1
        jne sst_LBB36_3
        mov al, byte[rbp - 1]
        cmp al, 27
        je sst_LBB36_3
        cmp al, 13
        movzx eax, al
        push 10
        pop rcx
        cmovne ecx, eax
        movzx eax, cl
        add rsp, 16
        pop rbp
        ret
sst_LBB36_3:
        xor edi, edi
        call game_exit
game_clearscreen:
        push rbp
        mov rbp, rsp
        lea rdi, [sst_L_str_892]
        pop rbp
        jmp game_proutn
game_fputs:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call game_strlen
        movsxd rsi, eax
        mov rdi, r14
        test rbx, rbx
        je sst_LBB38_2
        mov rdx, rbx
        pop rbx
        pop r14
        pop rbp
        jmp game_fwrite
sst_LBB38_2:
        pop rbx
        pop r14
        pop rbp
        jmp game_output
game_huh:
        push rbp
        mov rbp, rsp
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_50]
        pop rbp
        jmp game_prout
game_isit:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        lea r14, [game_citem]
        mov rdi, r14
        call game_strlen
        cmp eax, 2
        push 1
        pop rdx
        cmovge edx, eax
        mov rdi, rbx
        mov rsi, r14
        call game_strncmp
        xor ecx, ecx
        test eax, eax
        sete cl
        mov eax, ecx
        pop rbx
        pop r14
        pop rbp
        ret
game_strncmp:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor eax, eax
        xor edx, edx
sst_LBB41_1:
        cmp ecx, edx
        je sst_LBB41_6
        movsx r8d, byte[rdi + rdx]
        mov r9b, byte[rsi + rdx]
        test r8d, r8d
        je sst_LBB41_5
        cmp r8b, r9b
        jne sst_LBB41_5
        inc rdx
        jmp sst_LBB41_1
sst_LBB41_5:
        movsx eax, r9b
        sub r8d, eax
        mov eax, r8d
sst_LBB41_6:
        pop rbp
        ret
game_strcpy:
        push rbp
        mov rbp, rsp
        xor eax, eax
sst_LBB42_1:
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        test cl, cl
        jne sst_LBB42_1
        pop rbp
        ret
game_strchr:
        push rbp
        mov rbp, rsp
        dec rdi
sst_LBB43_1:
        movsx ecx, byte[rdi + 1]
        inc rdi
        test ecx, ecx
        je sst_LBB43_3
        cmp esi, ecx
        jne sst_LBB43_1
sst_LBB43_3:
        xor eax, eax
        cmp esi, ecx
        cmove rax, rdi
        pop rbp
        ret
game_fopen:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        xorps xmm0, xmm0
        movups dqword[game_stream], xmm0
        cmp byte[rsi], 114
        jne sst_LBB44_3
        cmp byte[r14 + 1], 0
        je sst_LBB44_2
sst_LBB44_3:
        cmp byte[rbx], 0
        je sst_LBB44_4
        mov rdi, rbx
        call game_strlen
        cmp eax, 127
        ja sst_LBB44_4
        push 47
        pop rsi
        mov rdi, rbx
        call game_strchr
        test rax, rax
        jne sst_LBB44_4
        push 92
        pop rsi
        mov rdi, rbx
        call game_strchr
        test rax, rax
        je sst_LBB44_8
sst_LBB44_4:
        xor eax, eax
        jmp sst_LBB44_13
sst_LBB44_2:
        lea rcx, [game_doc]
        mov qword[game_stream], rcx
        lea rax, [game_doc_end]
        sub eax, ecx
sst_LBB44_11:
        mov dword[game_stream+12], eax
sst_LBB44_12:
        lea rax, [game_stream]
sst_LBB44_13:
        pop rbx
        pop r14
        pop rbp
        ret
sst_LBB44_8:
        lea rdi, [game_stream+16]
        mov rsi, rbx
        call game_strcpy
        cmp byte[r14], 114
        jne sst_LBB44_12
        lea r14, [game_stream+144]
        mov edx, 8192
        mov rdi, rbx
        mov rsi, r14
        call load_bounded
        test rax, rax
        js sst_LBB44_4
        mov qword[game_stream], r14
        jmp sst_LBB44_11
game_fwrite:
        mov eax, dword[rdx + 12]
        mov ecx, 8192
        sub rcx, rax
        cmp rsi, rcx
        ja sst_LBB45_5
        xor ecx, ecx
sst_LBB45_2:
        cmp rsi, rcx
        je sst_LBB45_4
        mov r8b, byte[rdi + rcx]
        mov r9d, eax
        inc eax
        mov dword[rdx + 12], eax
        mov byte[rdx + r9 + 144], r8b
        inc rcx
        jmp sst_LBB45_2
sst_LBB45_4:
        ret
sst_LBB45_5:
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        call game_exit
game_snapshot_checksum:
        push rbp
        mov rbp, rsp
        mov eax, -2128831035
        xor ecx, ecx
sst_LBB46_1:
        cmp rcx, 3983
        je sst_LBB46_2
        movzx edx, byte[rdi + rcx]
        xor eax, edx
        imul eax, eax, 16777619
        inc rcx
        jmp sst_LBB46_1
sst_LBB46_2:
        pop rbp
        ret
game_fclose:
        cmp qword[rdi], 0
        jne sst_LBB47_2
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        add rdi, 16
        mov edx, dword[rsi + 12]
        add rsi, 144
        call save_output
        test rax, rax
        pop rbp
        js sst_LBB47_3
sst_LBB47_2:
        ret
sst_LBB47_3:
        lea rdi, [sst_L_str_893]
        xor esi, esi
        jmp game_fputs
game_thaw:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov byte[game_passwd], 0
        call game_scan
        test eax, eax
        jne sst_LBB48_2
        lea rdi, [sst_L_str_58]
        call game_proutn
        call game_scan
sst_LBB48_2:
        cmp eax, 1
        jne sst_LBB48_12
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        lea rdi, [game_citem]
        push 46
        pop rsi
        call game_strchr
        test rax, rax
        jne sst_LBB48_5
        lea rdi, [game_citem]
        lea rsi, [sst_L_str_55]
        call game_strcat
sst_LBB48_5:
        lea rdi, [game_citem]
        lea rsi, [sst_L_str_59]
        call game_fopen
        test rax, rax
        je sst_LBB48_13
        mov rbx, rax
        cmp dword[rax + 12], 3987
        jne sst_LBB48_9
        mov dword[rbx + 8], 3983
        lea rdi, [rbp - 20]
        push 4
        pop rsi
        mov rdx, rbx
        call game_fread
        and dword[rbx + 8], 0
        cmp dword[rbx + 12], 3987
        jne sst_LBB48_9
        mov r14d, dword[rbp - 20]
        mov rdi, qword[rbx]
        call game_snapshot_checksum
        cmp r14d, eax
        jne sst_LBB48_9
        lea rdi, [game_d]
        mov esi, 1096
        mov rdx, rbx
        call game_fread
        lea rdi, [game_snapsht]
        mov esi, 1096
        mov rdx, rbx
        call game_fread
        lea rdi, [game_quad]
        push 121
        pop rsi
        mov rdx, rbx
        call game_fread
        lea rdi, [game_kx]
        push 84
        pop r14
        mov rsi, r14
        mov rdx, rbx
        call game_fread
        lea rdi, [game_ky]
        mov rsi, r14
        mov rdx, rbx
        call game_fread
        lea rdi, [game_starch]
        mov esi, 324
        mov rdx, rbx
        call game_fread
        lea rdi, [game_kpower]
        mov esi, 168
        mov rdx, rbx
        call game_fread
        lea rdi, [game_kdist]
        mov esi, 168
        mov rdx, rbx
        call game_fread
        lea rdi, [game_kavgd]
        mov esi, 168
        mov rdx, rbx
        call game_fread
        lea rdi, [game_damage]
        mov esi, 136
        mov rdx, rbx
        call game_fread
        lea rdi, [game_future]
        push 72
        pop rsi
        mov rdx, rbx
        call game_fread
        lea rdi, [game_a]
        mov esi, 456
        mov rdx, rbx
        call game_fread
        lea rdi, [game_passwd]
        push 10
        pop rsi
        mov rdx, rbx
        call game_fread
        jmp sst_LBB48_11
sst_LBB48_12:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp game_huh
sst_LBB48_9:
        lea rdi, [sst_L_str_61]
        call game_prout
sst_LBB48_11:
        mov rdi, rbx
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp game_fclose
sst_LBB48_13:
        lea rdi, [sst_L_str_60]
        call game_proutn
        lea rdi, [game_citem]
        call game_proutn
        push 1
        pop rdi
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp game_skip
game_fread:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdx + 12]
        sub eax, dword[rdx + 8]
        cmp rsi, rax
        ja sst_LBB49_5
        xor eax, eax
sst_LBB49_2:
        cmp rsi, rax
        je sst_LBB49_4
        mov rcx, qword[rdx]
        mov r8d, dword[rdx + 8]
        lea r9d, [r8 + 1]
        mov dword[rdx + 8], r9d
        mov cl, byte[rcx + r8]
        mov byte[rdi + rax], cl
        inc rax
        jmp sst_LBB49_2
sst_LBB49_4:
        pop rbp
        ret
sst_LBB49_5:
        push 1
        pop rdi
        call game_exit
        align 8
sst_LCPI50_0:
        dq 0xbff0000000000000
sst_LCPI50_1:
        dq 0x3ff0000000000000
sst_LCPI50_2:
        dq 0x4008000000000000
sst_LCPI50_4:
        dq 0x4014000000000000
        align 16
sst_LCPI50_3:
        dq 0x40a7700000000000
        dq 0x4093880000000000
sst_LCPI50_5:
        dq 0x4039000000000000
        dq 0x4008000000000000
game_abandn:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        cmp dword[game_a+20], 68
        jne sst_LBB50_5
        cmp dword[game_a+28], 69
        jne sst_LBB50_3
        mov ecx, dword[game_a+40]
        mov eax, dword[game_a+44]
sst_LBB50_26:
        mov dword[game_a+28], 70
        movsxd rcx, ecx
        cdqe
        imul rcx, rcx, 11
        lea rdx, [game_quad]
        add rdx, rcx
        mov byte[rax + rdx], 70
        lea rdi, [sst_L_str_75]
        call game_prout
        lea rdi, [sst_L_str_76]
        call game_prout
        lea rdi, [sst_L_str_77]
        call game_prout
        cmp dword[game_a+204], 0
        je sst_LBB50_28
        lea rdi, [sst_L_str_78]
        call game_prout
sst_LBB50_28:
        and dword[game_a+136], 0
        and dword[game_a+168], 0
        mov eax, 300
        mov dword[game_a+196], eax
        and qword[game_a+180], 0
        mov dword[game_d+1068], eax
        mov dword[game_a+20], 68
        xor eax, eax
        lea rcx, [game_damage]
sst_LBB50_29:
        cmp rax, 16
        je sst_LBB50_31
        and qword[rcx + 8*rax + 8], 0
        inc rax
        jmp sst_LBB50_29
sst_LBB50_5:
        movsd xmm0, qword[game_damage+80]
        ucomisd xmm0, qword[sst_LCPI50_0]
        jne sst_LBB50_7
        jp sst_LBB50_7
        lea rdi, [sst_L_str_63]
        jmp sst_LBB50_4
sst_LBB50_31:
        mov rax, -4616189618054758400
        mov qword[game_damage+80], rax
        movaps xmm0, dqword[sst_LCPI50_3]
        movups dqword[game_a+280], xmm0
        movups dqword[game_a+312], xmm0
        push 6
        pop rax
        mov dword[game_a+16], eax
        mov dword[game_a+24], eax
        mov rax, 4613937818241073152
        xorps xmm0, xmm0
        movhps xmm0, qword[sst_LCPI50_4]
        mov qword[game_a+296], rax
        movups dqword[game_a+328], xmm0
        movaps xmm0, dqword[sst_LCPI50_5]
        movups dqword[game_a+344], xmm0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB50_3:
        lea rdi, [sst_L_str_62]
        jmp sst_LBB50_4
sst_LBB50_7:
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe sst_LBB50_9
        lea rdi, [sst_L_str_64]
        jmp sst_LBB50_4
sst_LBB50_9:
        ucomisd xmm0, xmm1
        jbe sst_LBB50_11
        lea rdi, [sst_L_str_65]
        jmp sst_LBB50_4
sst_LBB50_11:
        cmp dword[game_a+128], 1
        jne sst_LBB50_13
        lea rdi, [sst_L_str_66]
        jmp sst_LBB50_4
sst_LBB50_13:
        cmp dword[game_a+168], 1
        jne sst_LBB50_14
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_68]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_69]
        call game_proutn
        push 2
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_70]
        call game_prout
        lea rdi, [sst_L_str_71]
        call game_prout
        lea rdi, [sst_L_str_72]
        call game_prout
        cmp dword[game_d+12], 0
        je sst_LBB50_32
        push 1
        pop rdi
        call game_skip
        and dword[game_a+204], 0
        and dword[game_a+256], 0
        lea rdi, [sst_L_str_73]
        call game_prout
        lea rdi, [sst_L_str_74]
        call game_prout
        call game_Rand
        cvtsi2sd xmm1, dword[game_d+12]
        mulsd xmm1, xmm0
        addsd xmm1, qword[sst_LCPI50_1]
        lea rcx, [game_d]
        cvttsd2si eax, xmm1
        movsxd rdx, eax
        mov eax, dword[rcx + 4*rdx + 444]
        mov rbx, 21474836485
        cmp dword[game_a+32], eax
        jne sst_LBB50_17
        mov ecx, dword[rcx + 4*rdx + 468]
        cmp dword[game_a+36], ecx
        jne sst_LBB50_19
        jmp sst_LBB50_21
sst_LBB50_14:
        lea rdi, [sst_L_str_67]
sst_LBB50_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp game_prout
sst_LBB50_32:
        push 8
        pop rdi
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp game_finish
sst_LBB50_17:
        mov ecx, dword[rcx + 4*rdx + 468]
sst_LBB50_19:
        mov dword[game_a+32], eax
        mov dword[game_a+36], ecx
sst_LBB50_20:
        mov qword[game_a+40], rbx
        push 1
        pop rdi
        call game_newqad
sst_LBB50_21:
        movsxd rax, dword[game_a+40]
        movsxd rcx, dword[game_a+44]
        imul rax, rax, 11
        lea r14, [game_quad]
        add rax, r14
        mov byte[rcx + rax], 46
        push 10
        pop r15
sst_LBB50_22:
        sub r15d, 1
        jb sst_LBB50_20
        call game_Rand
        movsd xmm1, qword[sst_LCPI50_2]
        mulsd xmm0, xmm1
        movsd xmm1, qword[sst_LCPI50_0]
        addsd xmm0, xmm1
        cvtsi2sd xmm1, dword[game_a+56]
        addsd xmm1, xmm0
        cvttsd2si eax, xmm1
        mov dword[game_a+40], eax
        call game_Rand
        mulsd xmm0, qword[sst_LCPI50_2]
        cvtsi2sd xmm1, dword[game_a+60]
        addsd xmm0, qword[sst_LCPI50_0]
        addsd xmm1, xmm0
        cvttsd2si eax, xmm1
        mov dword[game_a+44], eax
        mov ecx, dword[game_a+40]
        lea edx, [rcx - 1]
        cmp edx, 9
        ja sst_LBB50_22
        lea edx, [rax - 1]
        cmp edx, 9
        ja sst_LBB50_22
        mov edx, eax
        imul rsi, rcx, 11
        add rsi, r14
        cmp byte[rdx + rsi], 46
        jne sst_LBB50_22
        jmp sst_LBB50_26
        align 8
sst_LCPI51_0:
        dq 0x4014000000000000
sst_LCPI51_1:
        dq 0x4024000000000000
sst_LCPI51_2:
        dq 0x4046800000000000
sst_LCPI51_3:
        dq 0x4059000000000000
sst_LCPI51_4:
        dq 0x4069000000000000
sst_LCPI51_5:
        dq 0x3fb999999999999a
sst_LCPI51_6:
        dq 0x3ff0000000000000
sst_LCPI51_7:
        dq 0x3f80624dd2f1a9fc
sst_LCPI51_8:
        dq 0x3fe0000000000000
sst_LCPI51_9:
        dq 0x4008000000000000
game_finish:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov ebx, edi
        mov dword[game_a+100], 1
        push 3
        pop rdi
        call game_skip
        movsd xmm0, qword[game_d+1072]
        lea rsi, [sst_L_str_672]
        xor edi, edi
        mov al, 1
        call game_fprintf
        cmp ebx, 21
        je sst_LBB51_51
        cmp ebx, 1
        je sst_LBB51_42
        cmp ebx, 2
        je sst_LBB51_38
        cmp ebx, 3
        je sst_LBB51_52
        cmp ebx, 4
        je sst_LBB51_48
        cmp ebx, 5
        je sst_LBB51_37
        cmp ebx, 6
        je sst_LBB51_27
        cmp ebx, 7
        je sst_LBB51_35
        cmp ebx, 8
        je sst_LBB51_29
        cmp ebx, 9
        je sst_LBB51_45
        cmp ebx, 10
        je sst_LBB51_32
        cmp ebx, 11
        je sst_LBB51_30
        cmp ebx, 12
        je sst_LBB51_49
        cmp ebx, 13
        je sst_LBB51_33
        cmp ebx, 14
        je sst_LBB51_50
        cmp ebx, 15
        je sst_LBB51_47
        cmp ebx, 16
        je sst_LBB51_46
        cmp ebx, 17
        je sst_LBB51_40
        cmp ebx, 18
        je sst_LBB51_31
        cmp ebx, 19
        je sst_LBB51_36
        cmp ebx, 20
        je sst_LBB51_34
        test ebx, ebx
        jne sst_LBB51_55
        mov edx, dword[game_d+832]
        test edx, edx
        je sst_LBB51_24
        lea rsi, [sst_L_str_673]
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB51_24:
        lea rdi, [sst_L_str_674]
        call game_prout
        lea rdi, [sst_L_str_675]
        call game_prout
        cmp dword[game_a+92], 0
        je sst_LBB51_67
        mov edx, dword[game_a+196]
        sub edx, dword[game_d+1068]
        test edx, edx
        jle sst_LBB51_72
        add dword[game_d+1064], edx
        lea rsi, [sst_L_str_676]
        xor edi, edi
        xor eax, eax
        call game_fprintf
        cmp dword[game_a+92], 0
        mov dword[game_a+88], 1
        jne sst_LBB51_73
        jmp sst_LBB51_96
sst_LBB51_27:
        lea rdi, [sst_L_str_709]
        call game_prout
        lea rdi, [sst_L_str_710]
        call game_prout
        push 1
        pop rdi
        jmp sst_LBB51_28
sst_LBB51_29:
        lea rdi, [sst_L_str_713]
        call game_prout
        lea rdi, [sst_L_str_714]
        call game_prout
        lea rdi, [sst_L_str_715]
        call game_prout
        lea rdi, [sst_L_str_716]
        jmp sst_LBB51_54
sst_LBB51_30:
        lea rdi, [sst_L_str_428]
        call game_proutn
        call game_crmshp
        lea rdi, [sst_L_str_720]
        jmp sst_LBB51_54
sst_LBB51_31:
        lea rdi, [sst_L_str_737]
        call game_prout
        lea rdi, [sst_L_str_738]
        call game_prout
        lea rdi, [sst_L_str_739]
        jmp sst_LBB51_54
sst_LBB51_32:
        lea rdi, [sst_L_str_718]
        call game_prout
        lea rdi, [sst_L_str_719]
        jmp sst_LBB51_54
sst_LBB51_33:
        lea rdi, [sst_L_str_723]
        call game_prout
        lea rdi, [sst_L_str_724]
        call game_prout
        push 1
        pop r14
        mov edi, r14d
        call game_skip
        lea rdi, [sst_L_str_725]
        call game_prout
        mov edi, r14d
        call game_skip
        jmp sst_LBB51_41
sst_LBB51_34:
        lea rdi, [sst_L_str_743]
        call game_prout
        lea rdi, [sst_L_str_744]
        jmp sst_LBB51_54
sst_LBB51_35:
        lea rdi, [sst_L_str_428]
        call game_proutn
        call game_crmshp
        lea rdi, [sst_L_str_711]
        call game_prout
        lea rdi, [sst_L_str_712]
        jmp sst_LBB51_54
sst_LBB51_36:
        lea rdi, [sst_L_str_740]
        call game_prout
        lea rdi, [sst_L_str_741]
        call game_prout
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_742]
        jmp sst_LBB51_39
sst_LBB51_37:
        lea rdi, [sst_L_str_706]
        call game_prout
        lea rdi, [sst_L_str_707]
        call game_prout
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_708]
        jmp sst_LBB51_95
sst_LBB51_38:
        lea rdi, [sst_L_str_700]
        call game_prout
        lea rdi, [sst_L_str_701]
sst_LBB51_39:
        call game_prout
        jmp sst_LBB51_53
sst_LBB51_40:
        lea rdi, [sst_L_str_734]
        call game_prout
        lea rdi, [sst_L_str_735]
        call game_prout
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_736]
        call game_prout
sst_LBB51_41:
        lea rdi, [sst_L_str_726]
        call game_proutn
        call game_crmshp
        lea rdi, [sst_L_str_727]
        jmp sst_LBB51_54
sst_LBB51_42:
        lea rdi, [sst_L_str_693]
        call game_prout
        lea rdi, [sst_L_str_694]
        call game_prout
        lea rdi, [sst_L_str_695]
        call game_prout
        lea rdi, [sst_L_str_696]
        call game_proutn
        movsxd rax, dword[game_d+4]
        lea rax, [rax + 2*rax]
        movsxd rcx, dword[game_a]
        cmp rax, rcx
        jle sst_LBB51_71
        lea rdi, [sst_L_str_697]
sst_LBB51_44:
        call game_prout
        jmp sst_LBB51_94
sst_LBB51_45:
        lea rdi, [sst_L_str_717]
        jmp sst_LBB51_54
sst_LBB51_46:
        lea rdi, [sst_L_str_729]
        call game_prout
sst_LBB51_47:
        lea rdi, [sst_L_str_730]
        call game_prout
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_731]
        call game_proutn
        call game_crmshp
        lea rdi, [sst_L_str_732]
        call game_prout
        lea rdi, [sst_L_str_733]
        jmp sst_LBB51_54
sst_LBB51_48:
        lea rdi, [sst_L_str_428]
        call game_proutn
        call game_crmshp
        lea rdi, [sst_L_str_704]
        call game_prout
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_705]
        jmp sst_LBB51_54
sst_LBB51_49:
        lea rdi, [sst_L_str_721]
        call game_prout
        lea rdi, [sst_L_str_722]
        jmp sst_LBB51_54
sst_LBB51_50:
        lea rdi, [sst_L_str_728]
        call game_prout
        push 1
        pop r14
        mov edi, r14d
        call game_skip
        lea rdi, [sst_L_str_710]
        call game_prout
        mov edi, r14d
sst_LBB51_28:
        call game_skip
        jmp sst_LBB51_55
sst_LBB51_51:
        inc dword[game_a+188]
        lea rdi, [sst_L_str_745]
        call game_prout
        lea rdi, [sst_L_str_746]
        jmp sst_LBB51_54
sst_LBB51_52:
        lea rdi, [sst_L_str_703]
        call game_prout
        push 1
        pop rdi
        call game_skip
sst_LBB51_53:
        lea rdi, [sst_L_str_702]
sst_LBB51_54:
        call game_prout
sst_LBB51_55:
        cmp ebx, 21
        je sst_LBB51_58
        cmp dword[game_a+180], 0
        je sst_LBB51_58
        lea rdi, [sst_L_str_747]
        call game_prout
        lea rdi, [sst_L_str_748]
        call game_prout
        push 1
        pop rdi
        call game_skip
sst_LBB51_58:
        mov eax, dword[game_a+28]
        cmp eax, 70
        je sst_LBB51_61
        cmp eax, 69
        jne sst_LBB51_63
        push 70
        pop rax
        jmp sst_LBB51_62
sst_LBB51_61:
        xor eax, eax
sst_LBB51_62:
        mov dword[game_a+28], eax
sst_LBB51_63:
        and dword[game_a+92], 0
        mov eax, dword[game_d+4]
        test eax, eax
        je sst_LBB51_66
        cvtsi2sd xmm0, eax
        cvtsi2sd xmm1, dword[game_d+8]
        movupd xmm3, dqword[game_d+1080]
        addsd xmm1, xmm1
        addsd xmm1, xmm0
        unpcklpd xmm3, xmm1
        cvtsi2sd xmm0, dword[game_a]
        cvtsi2sd xmm1, dword[game_a+8]
        movupd xmm2, dqword[game_a+264]
        addsd xmm1, xmm1
        addsd xmm1, xmm0
        unpcklpd xmm2, xmm1
        divpd xmm3, xmm2
        movapd xmm0, xmm3
        unpckhpd xmm0, xmm3
        divsd xmm3, xmm0
        movapd dqword[rbp - 32], xmm3
        call game_Rand
        mulsd xmm0, qword[sst_LCPI51_8]
        addsd xmm0, qword[sst_LCPI51_6]
        movapd xmm1, dqword[rbp - 32]
        ucomisd xmm1, xmm0
        jae sst_LBB51_68
        lea rdi, [sst_L_str_754]
        jmp sst_LBB51_95
sst_LBB51_66:
        lea rdi, [sst_L_str_755]
        call game_prout
        lea rdi, [sst_L_str_756]
        call game_prout
        lea rdi, [sst_L_str_757]
        call game_prout
        lea rdi, [sst_L_str_758]
        call game_prout
sst_LBB51_67:
        mov dword[game_a+88], 1
        jmp sst_LBB51_96
sst_LBB51_68:
        lea rdi, [sst_L_str_749]
        call game_prout
        lea rdi, [sst_L_str_750]
        call game_prout
        call game_Rand
        addsd xmm0, qword[sst_LCPI51_9]
        movapd xmm1, dqword[rbp - 32]
        ucomisd xmm1, xmm0
        jae sst_LBB51_70
        lea rdi, [sst_L_str_753]
        jmp sst_LBB51_95
sst_LBB51_70:
        lea rdi, [sst_L_str_751]
        call game_prout
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_752]
        jmp sst_LBB51_95
sst_LBB51_71:
        lea rdi, [sst_L_str_698]
        call game_prout
        lea rdi, [sst_L_str_699]
        call game_prout
        and dword[game_a+92], 0
        jmp sst_LBB51_96
sst_LBB51_72:
        mov dword[game_a+88], 1
sst_LBB51_73:
        cvtsi2sd xmm0, dword[game_d+16]
        mulsd xmm0, qword[sst_LCPI51_0]
        cvtsi2sd xmm1, dword[game_a+72]
        cvtsi2sd xmm2, dword[game_d+840]
        addsd xmm1, xmm0
        mulsd xmm2, qword[sst_LCPI51_1]
        addsd xmm2, xmm1
        cvtsi2sd xmm1, dword[game_a+76]
        mulsd xmm1, qword[sst_LCPI51_2]
        cvtsi2sd xmm0, dword[game_d+20]
        mulsd xmm0, qword[sst_LCPI51_3]
        addsd xmm1, xmm2
        addsd xmm0, xmm1
        mov eax, dword[game_a+28]
        test eax, eax
        je sst_LBB51_76
        cmp eax, 70
        jne sst_LBB51_77
        addsd xmm0, qword[sst_LCPI51_3]
        jmp sst_LBB51_77
sst_LBB51_76:
        addsd xmm0, qword[sst_LCPI51_4]
sst_LBB51_77:
        movsd xmm1, qword[game_d+1072]
        subsd xmm1, qword[game_a+304]
        movsd xmm2, qword[sst_LCPI51_0]
        ucomisd xmm2, xmm1
        ja sst_LBB51_79
        mov eax, dword[game_d+28]
        add eax, dword[game_d+24]
        add eax, dword[game_d+836]
        cvtsi2sd xmm2, eax
        cvtsi2sd xmm3, dword[game_a+52]
        divsd xmm2, xmm1
        movsd xmm1, qword[sst_LCPI51_5]
        movapd xmm4, xmm3
        mulsd xmm4, xmm1
        addsd xmm3, qword[sst_LCPI51_6]
        mulsd xmm3, xmm4
        addsd xmm3, xmm1
        movsd xmm1, qword[sst_LCPI51_7]
        mulsd xmm1, xmm0
        cmpltsd xmm0, qword[sst_LCPI51_3]
        andnpd xmm0, xmm1
        addsd xmm0, xmm3
        ucomisd xmm2, xmm0
        jb sst_LBB51_94
sst_LBB51_79:
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_677]
        call game_prout
        mov eax, dword[game_a+52]
        cmp eax, 5
        je sst_LBB51_89
        cmp eax, 2
        je sst_LBB51_86
        cmp eax, 3
        je sst_LBB51_88
        cmp eax, 4
        je sst_LBB51_87
        cmp eax, 1
        jne sst_LBB51_91
        lea rdi, [sst_L_str_678]
        jmp sst_LBB51_85
sst_LBB51_86:
        lea rdi, [sst_L_str_679]
        jmp sst_LBB51_85
sst_LBB51_87:
        lea rdi, [sst_L_str_681]
        call game_prout
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_682]
        call game_prout
        lea rdi, [sst_L_str_683]
        jmp sst_LBB51_85
sst_LBB51_88:
        lea rdi, [sst_L_str_680]
sst_LBB51_85:
        call game_prout
sst_LBB51_90:
        mov eax, dword[game_a+52]
sst_LBB51_91:
        cmp eax, 4
        jl sst_LBB51_94
        cmp dword[game_a+212], 0
        je sst_LBB51_97
        lea rdi, [sst_L_str_689]
        jmp sst_LBB51_44
sst_LBB51_94:
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_692]
sst_LBB51_95:
        call game_prout
sst_LBB51_96:
        xor edi, edi
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp game_score
sst_LBB51_97:
        lea rdi, [sst_L_str_690]
        call game_prout
        lea rdi, [sst_L_str_691]
        call game_proutn
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        call game_ja
        mov ebx, eax
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_692]
        call game_prout
        xor edi, edi
        call game_score
        add rsp, 16
        test ebx, ebx
        je sst_LBB51_99
        pop rbx
        pop r14
        pop rbp
        jmp game_plaque
sst_LBB51_89:
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_684]
        call game_prout
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_685]
        call game_prout
        lea r14, [sst_L_str_686]
        mov rdi, r14
        call game_prout
        mov rdi, r14
        call game_prout
        mov rdi, r14
        call game_prout
        lea rdi, [sst_L_str_687]
        call game_prout
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_688]
        call game_prout
        mov edi, ebx
        call game_skip
        jmp sst_LBB51_90
sst_LBB51_99:
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
sst_LCPI52_0:
        dd 0
        dd 0
        dd 0
        dd 4294967295
        align 8
sst_LCPI52_1:
        dq 0x3f947ae147ae147b
sst_LCPI52_2:
        dq 0x3fa999999999999a
sst_LCPI52_3:
        dq 0x3fb47ae147ae147b
sst_LCPI52_4:
        dq 0x3fe0000000000000
sst_LCPI52_5:
        dq 0x4062c00000000000
sst_LCPI52_6:
        dq 0x4072c00000000000
sst_LCPI52_7:
        dq 0x4039000000000000
sst_LCPI52_8:
        dq 0x4079000000000000
sst_LCPI52_9:
        dq 0x408db00000000000
sst_LCPI52_10:
        dq 0x4049000000000000
sst_LCPI52_11:
        dq 0x40925c0000000000
sst_LCPI52_12:
        dq 0x405f400000000000
sst_LCPI52_13:
        dq 0x407c200000000000
game_newqad:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        push 1
        pop rdx
        mov dword[game_a+200], edx
        mov dword[game_a+96], edx
        xorps xmm0, xmm0
        movups dqword[game_a+56], xmm0
        and dword[game_a+132], 0
        movups dqword[game_a+144], xmm0
        movapd xmm0, dqword[sst_LCPI52_0]
        movupd dqword[game_a+116], xmm0
        and dword[game_a+164], 0
        imul rax, rax, 36
        and dword[game_a+224], 0
        lea rdx, [game_d]
        and dword[game_a+236], 0
        add rax, rdx
        and dword[game_a+192], 0
        mov ebx, dword[rax + 4*rcx + 32]
        mov ecx, dword[rax + 4*rcx + 492]
        cmp dword[game_a+176], 0
        je sst_LBB52_2
        and dword[game_a+176], 0
        mov dword[game_a+164], 1
sst_LBB52_2:
        push 1
        pop rax
        lea rdx, [game_quad+12]
        push -10
        pop rsi
sst_LBB52_3:
        cmp rax, 11
        je sst_LBB52_8
        mov r8, rsi
sst_LBB52_5:
        test r8, r8
        je sst_LBB52_7
        mov byte[rdx + r8 + 10], 46
        inc r8
        jmp sst_LBB52_5
sst_LBB52_7:
        inc rax
        add rdx, 11
        jmp sst_LBB52_3
sst_LBB52_8:
        cmp ebx, 999
        jg sst_LBB52_79
        mov dword[rbp - 60], edi
        push 100
        pop rsi
        mov eax, ebx
        cdq
        idiv esi
        mov esi, eax
        mov dword[game_a+64], eax
        push 10
        pop rdi
        mov eax, ecx
        cdq
        idiv edi
        mov dword[rbp - 56], edx
        mov dword[game_a+156], eax
        add eax, esi
        mov dword[game_a+144], eax
        mov al, byte[game_a+28]
        movsxd rcx, dword[game_a+40]
        movsxd rdx, dword[game_a+44]
        imul rcx, rcx, 11
        lea r14, [game_quad]
        add rcx, r14
        mov byte[rdx + rcx], al
        mov eax, dword[game_a+52]
        cmp eax, 2
        jg sst_LBB52_12
        call game_Rand
        movsd xmm1, qword[sst_LCPI52_1]
        ucomisd xmm1, xmm0
        jae sst_LBB52_17
        mov eax, dword[game_a+52]
sst_LBB52_12:
        cmp eax, 3
        jne sst_LBB52_15
        call game_Rand
        movsd xmm1, qword[sst_LCPI52_2]
        ucomisd xmm1, xmm0
        jae sst_LBB52_17
        mov eax, dword[game_a+52]
sst_LBB52_15:
        cmp eax, 4
        jl sst_LBB52_26
        call game_Rand
        movsd xmm1, qword[sst_LCPI52_3]
        ucomisd xmm1, xmm0
        jb sst_LBB52_26
sst_LBB52_17:
        call game_Rand
        xor eax, eax
        movsd xmm1, qword[sst_LCPI52_4]
        ucomisd xmm0, xmm1
        seta al
        lea eax, [rax + 8*rax]
        inc eax
        mov dword[game_a+228], eax
        call game_Rand
        xor ecx, ecx
        ucomisd xmm0, qword[sst_LCPI52_4]
        seta cl
        lea eax, [rcx + 8*rcx]
        lea ecx, [rcx + 8*rcx]
        inc ecx
        mov dword[game_a+232], ecx
        movsxd rcx, dword[game_a+228]
        imul rcx, rcx, 11
        add rcx, r14
        cmp byte[rax + rcx + 1], 46
        jne sst_LBB52_17
        add rax, rcx
        inc rax
        mov byte[rax], 84
        mov dword[game_a+224], 1
        cmp byte[game_quad+12], 46
        jne sst_LBB52_20
        mov byte[game_quad+12], 88
sst_LBB52_20:
        cmp byte[game_quad+21], 46
        jne sst_LBB52_22
        mov byte[game_quad+21], 88
sst_LBB52_22:
        cmp byte[game_quad+111], 46
        jne sst_LBB52_24
        mov byte[game_quad+111], 88
sst_LBB52_24:
        cmp byte[game_quad+120], 46
        jne sst_LBB52_26
        mov byte[game_quad+120], 88
sst_LBB52_26:
        mov r13d, dword[game_a+64]
        cmp ebx, 100
        jl sst_LBB52_27
        mov dword[rbp - 52], ebx
        push 1
        pop r14
        mov eax, r13d
sst_LBB52_29:
        cmp r14d, eax
        jg sst_LBB52_30
        push 75
        pop rdi
        lea rsi, [rbp - 48]
        lea rdx, [rbp - 44]
        call game_dropin
        mov r12d, dword[rbp - 48]
        movsxd rbx, r14d
        lea rax, [game_kx]
        mov dword[rax + 4*rbx], r12d
        mov r15d, dword[rbp - 44]
        mov eax, dword[game_a+40]
        sub eax, r12d
        cvtsi2sd xmm1, eax
        lea rax, [game_ky]
        mov dword[rax + 4*rbx], r15d
        mulsd xmm1, xmm1
        mov eax, dword[game_a+44]
        sub eax, r15d
        cvtsi2sd xmm0, eax
        mulsd xmm0, xmm0
        addsd xmm0, xmm1
        call sqrt
        lea rax, [game_kavgd]
        movsd qword[rax + 8*rbx], xmm0
        lea rax, [game_kdist]
        movsd qword[rax + 8*rbx], xmm0
        call game_Rand
        mulsd xmm0, qword[sst_LCPI52_5]
        addsd xmm0, qword[sst_LCPI52_6]
        cvtsi2sd xmm1, dword[game_a+52]
        mulsd xmm1, qword[sst_LCPI52_7]
        addsd xmm1, xmm0
        lea rax, [game_kpower]
        movsd qword[rax + 8*rbx], xmm1
        inc r14d
        mov eax, dword[game_a+64]
        jmp sst_LBB52_29
sst_LBB52_27:
        mov dword[rbp - 52], ebx
        jmp sst_LBB52_40
sst_LBB52_30:
        imul ecx, r13d, -100
        add ecx, dword[rbp - 52]
        mov dword[rbp - 52], ecx
        mov edx, dword[game_d+8]
        mov ecx, dword[game_a+32]
        push 1
        pop rsi
        mov edi, dword[game_a+36]
        lea r9, [game_d]
        lea rbx, [game_quad]
sst_LBB52_31:
        cmp esi, edx
        jg sst_LBB52_36
        movsxd r8, esi
        cmp dword[r9 + 4*r8 + 356], ecx
        jne sst_LBB52_34
        cmp dword[r9 + 4*r8 + 400], edi
        je sst_LBB52_35
sst_LBB52_34:
        inc esi
        jmp sst_LBB52_31
sst_LBB52_35:
        movsxd rax, r12d
        movsxd rcx, r15d
        imul rax, rax, 11
        add rax, rbx
        mov byte[rcx + rax], 67
        call game_Rand
        mulsd xmm0, qword[sst_LCPI52_8]
        addsd xmm0, qword[sst_LCPI52_9]
        cvtsi2sd xmm1, dword[game_a+52]
        mulsd xmm1, qword[sst_LCPI52_10]
        addsd xmm1, xmm0
        movsxd rax, dword[game_a+64]
        lea rcx, [game_kpower]
        movsd qword[rcx + 8*rax], xmm1
        mov dword[game_a+68], 1
        mov ecx, dword[game_a+32]
sst_LBB52_36:
        cmp ecx, dword[game_d+816]
        jne sst_LBB52_37
        mov ecx, dword[game_a+36]
        cmp ecx, dword[game_d+820]
        jne sst_LBB52_37
        movsxd rax, dword[game_kx+4]
        movsxd rcx, dword[game_ky+4]
        imul rax, rax, 11
        add rbx, rax
        mov byte[rcx + rbx], 83
        call game_Rand
        mulsd xmm0, qword[sst_LCPI52_8]
        addsd xmm0, qword[sst_LCPI52_11]
        cvtsi2sd xmm1, dword[game_a+52]
        mulsd xmm1, qword[sst_LCPI52_12]
        addsd xmm1, xmm0
        movsd qword[game_kpower+8], xmm1
        push 1
        pop rax
        mov dword[game_a+176], eax
        mov dword[game_a+148], eax
        mov r13d, dword[game_a+64]
        jmp sst_LBB52_40
sst_LBB52_37:
        mov r13d, eax
sst_LBB52_40:
        inc r13d
        lea r15, [game_kavgd]
        lea r12, [game_kdist]
        lea rbx, [game_kpower]
sst_LBB52_41:
        cmp r13d, dword[game_a+144]
        jg sst_LBB52_43
        push 82
        pop rdi
        lea rsi, [rbp - 48]
        lea rdx, [rbp - 44]
        call game_dropin
        mov eax, dword[rbp - 48]
        movsxd r14, r13d
        lea rcx, [game_kx]
        mov dword[rcx + 4*r14], eax
        mov ecx, dword[rbp - 44]
        mov edx, dword[game_a+40]
        sub edx, eax
        cvtsi2sd xmm1, edx
        lea rax, [game_ky]
        mov dword[rax + 4*r14], ecx
        mulsd xmm1, xmm1
        mov eax, dword[game_a+44]
        sub eax, ecx
        cvtsi2sd xmm0, eax
        mulsd xmm0, xmm0
        addsd xmm0, xmm1
        call sqrt
        movsd qword[r15 + 8*r14], xmm0
        movsd qword[r12 + 8*r14], xmm0
        call game_Rand
        mulsd xmm0, qword[sst_LCPI52_8]
        addsd xmm0, qword[sst_LCPI52_13]
        cvtsi2sd xmm1, dword[game_a+52]
        mulsd xmm1, qword[sst_LCPI52_10]
        addsd xmm1, xmm0
        movsd qword[rbx + 8*r14], xmm1
        inc r13d
        jmp sst_LBB52_41
sst_LBB52_43:
        call game_sortkl
        mov r14d, dword[rbp - 52]
        cmp r14d, 10
        jl sst_LBB52_45
        add r14d, -10
        lea rsi, [game_a+56]
        lea rdx, [game_a+60]
        push 66
        pop rdi
        call game_dropin
sst_LBB52_45:
        push 1
        pop rdi
        lea r8, [game_d]
        cmp dword[rbp - 56], 0
        je sst_LBB52_52
        mov eax, dword[game_a+140]
        mov ecx, dword[game_a+32]
        mov edx, dword[game_a+36]
sst_LBB52_47:
        cmp edi, eax
        jg sst_LBB52_52
        movsxd rsi, edi
        imul rsi, rsi, 20
        cmp dword[rsi + r8 + 844], ecx
        jne sst_LBB52_50
        add rsi, r8
        add rsi, 844
        cmp dword[rsi + 4], edx
        je sst_LBB52_51
sst_LBB52_50:
        inc edi
        jmp sst_LBB52_47
sst_LBB52_51:
        mov dword[game_a+132], edi
        lea rsi, [game_a+116]
        lea rdx, [game_a+120]
        push 80
        pop rdi
        call game_dropin
sst_LBB52_52:
        call game_newcnd
        xor ebx, ebx
        test r14d, r14d
        cmovg ebx, r14d
        push 42
        pop r14
        lea r15, [rbp - 48]
        lea r12, [rbp - 44]
sst_LBB52_53:
        sub ebx, 1
        jb sst_LBB52_55
        mov edi, r14d
        mov rsi, r15
        mov rdx, r12
        call game_dropin
        jmp sst_LBB52_53
sst_LBB52_55:
        cmp dword[game_a+156], 0
        jle sst_LBB52_61
        cmp dword[game_a+64], 0
        jne sst_LBB52_61
        cmp dword[game_a+56], 0
        jne sst_LBB52_61
        mov dword[game_a+152], 1
        cmp dword[game_a+20], 68
        setne al
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_damage+72]
        setb cl
        test al, cl
        jne sst_LBB52_61
        cmp dword[game_a+180], 0
        jne sst_LBB52_61
        push 1
        pop r14
        mov edi, r14d
        call game_skip
        lea rdi, [sst_L_str_107]
        call game_prout
        lea rdi, [sst_L_str_108]
        call game_prout
        mov edi, r14d
        call game_skip
        lea rdi, [sst_L_str_109]
        call game_prout
        lea rdi, [sst_L_str_110]
        call game_prout
sst_LBB52_61:
        cmp dword[rbp - 60], 0
        jne sst_LBB52_66
        mov eax, dword[game_a+108]
        cmp eax, dword[game_a+32]
        jne sst_LBB52_66
        mov eax, dword[game_a+112]
        cmp eax, dword[game_a+36]
        jne sst_LBB52_66
        push 63
        pop rdi
        lea rsi, [rbp - 48]
        lea rdx, [rbp - 44]
        call game_dropin
        and qword[game_a+108], 0
        movsd xmm0, qword[game_damage+8]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB52_66
        jp sst_LBB52_66
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_111]
        call game_prout
        lea rdi, [sst_L_str_112]
        call game_prout
sst_LBB52_66:
        push 3
        pop r12
        push 32
        pop rbx
        lea r14, [rbp - 48]
        lea r15, [rbp - 44]
sst_LBB52_67:
        sub r12d, 1
        jb sst_LBB52_70
        call game_Rand
        ucomisd xmm0, qword[sst_LCPI52_4]
        jbe sst_LBB52_67
        mov edi, ebx
        mov rsi, r14
        mov rdx, r15
        call game_dropin
        jmp sst_LBB52_67
sst_LBB52_70:
        cmp dword[game_a+224], 0
        je sst_LBB52_79
        cmp byte[game_quad+12], 88
        jne sst_LBB52_73
        mov byte[game_quad+12], 46
sst_LBB52_73:
        cmp byte[game_quad+21], 88
        jne sst_LBB52_75
        mov byte[game_quad+21], 46
sst_LBB52_75:
        cmp byte[game_quad+111], 88
        jne sst_LBB52_77
        mov byte[game_quad+111], 46
sst_LBB52_77:
        cmp byte[game_quad+120], 88
        jne sst_LBB52_79
        mov byte[game_quad+120], 46
sst_LBB52_79:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
sst_LCPI53_0:
        dq 0x3fe0000000000000
sst_LCPI53_1:
        dq 0x4008000000000000
sst_LCPI53_2:
        dq 0x4000000000000000
sst_LCPI53_3:
        dq 0x4018000000000000
sst_LCPI53_4:
        dq 0x4014000000000000
sst_LCPI53_5:
        dq 0x401c000000000000
sst_LCPI53_6:
        dq 0x3fb999999999999a
sst_LCPI53_7:
        dq 0x3fc3333333333333
sst_LCPI53_8:
        dq 0x3fb0000000000000
game_choose:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        and qword[game_a+208], 0
        and qword[game_a+48], 0
        lea rbx, [sst_L_str_89]
        lea r14, [game_citem]
        lea r15, [sst_L_str_90]
        lea r12, [game_line]
        lea r13, [sst_L_str_91]
sst_LBB53_1:
        cmp dword[game_fromcommandline], 0
        je sst_LBB53_3
        and dword[game_fromcommandline], 0
        jmp sst_LBB53_4
sst_LBB53_3:
        mov rdi, rbx
        call game_proutn
sst_LBB53_4:
        call game_scan
        mov rdi, r14
        call game_strlen
        test eax, eax
        je sst_LBB53_1
        mov rdi, r15
        call game_isit
        test eax, eax
        jne sst_LBB53_6
        lea rdi, [sst_L_str_92]
        call game_isit
        test eax, eax
        je sst_LBB53_20
        call game_thaw
        and dword[game_linecount], 0
        mov qword[game_linep], r12
        mov byte[game_line], 0
        cmp byte[game_passwd], 0
        je sst_LBB53_1
        jmp sst_LBB53_17
sst_LBB53_7:
        mov rdi, r13
        call game_proutn
sst_LBB53_6:
        call game_scan
        test eax, eax
        je sst_LBB53_7
        movsd xmm0, qword[game_aaitem]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB53_9
        jp sst_LBB53_9
sst_LBB53_23:
        and dword[game_linecount], 0
        mov qword[game_linep], r12
        mov byte[game_line], 0
        jmp sst_LBB53_1
sst_LBB53_20:
        lea rdi, [sst_L_str_93]
        call game_isit
        test eax, eax
        jne sst_LBB53_21
        lea rdi, [sst_L_str_94]
        call game_proutn
        mov rdi, r14
        call game_proutn
        lea rdi, [sst_L_str_95]
        call game_prout
        jmp sst_LBB53_23
sst_LBB53_9:
        cvttsd2si eax, xmm0
        mov dword[game_a+208], eax
        or dword[game_a+108], -1
        mov dword[game_seed], eax
        jmp sst_LBB53_10
sst_LBB53_17:
        call game_randomize
        call game_Rand
        call game_Rand
        call game_Rand
        call game_Rand
        cmp dword[game_a+100], 0
        jne sst_LBB53_19
        mov dword[game_a+212], 1
sst_LBB53_19:
        push 1
        pop rbx
        mov edi, ebx
        call game_report
        jmp sst_LBB53_49
sst_LBB53_21:
        push 2
        pop rdi
        call game_skip
        call game_randomize
        call game_Rand
        call game_Rand
        call game_Rand
        call game_Rand
        jmp sst_LBB53_10
sst_LBB53_24:
        call game_scan
        cmp eax, 1
        jne sst_LBB53_42
        lea rdi, [sst_L_str_96]
        call game_isit
        test eax, eax
        je sst_LBB53_27
        mov dword[game_a+48], 1
        jmp sst_LBB53_10
sst_LBB53_42:
        and dword[game_linecount], 0
        mov qword[game_linep], r12
        mov byte[game_line], 0
        cmp dword[game_a+48], 0
        je sst_LBB53_43
        cmp dword[game_a+52], 0
        jne sst_LBB53_10
        lea rdi, [sst_L_str_105]
        call game_proutn
        jmp sst_LBB53_10
sst_LBB53_27:
        lea rdi, [sst_L_str_97]
        call game_isit
        test eax, eax
        je sst_LBB53_29
        mov dword[game_a+48], 2
        jmp sst_LBB53_10
sst_LBB53_43:
        lea rdi, [sst_L_str_104]
        call game_proutn
        jmp sst_LBB53_10
sst_LBB53_29:
        lea rdi, [sst_L_str_98]
        call game_isit
        test eax, eax
        je sst_LBB53_31
        mov dword[game_a+48], 4
        jmp sst_LBB53_10
sst_LBB53_31:
        lea rdi, [sst_L_str_99]
        call game_isit
        test eax, eax
        je sst_LBB53_33
        mov dword[game_a+52], 1
        jmp sst_LBB53_10
sst_LBB53_33:
        lea rdi, [sst_L_str_100]
        call game_isit
        test eax, eax
        je sst_LBB53_35
        mov dword[game_a+52], 2
        jmp sst_LBB53_10
sst_LBB53_35:
        lea rdi, [sst_L_str_101]
        call game_isit
        test eax, eax
        je sst_LBB53_37
        mov dword[game_a+52], 3
        jmp sst_LBB53_10
sst_LBB53_37:
        lea rdi, [sst_L_str_102]
        call game_isit
        test eax, eax
        je sst_LBB53_39
        mov dword[game_a+52], 4
        jmp sst_LBB53_10
sst_LBB53_39:
        lea rdi, [sst_L_str_103]
        call game_isit
        test eax, eax
        je sst_LBB53_41
        mov dword[game_a+52], 5
        jmp sst_LBB53_10
sst_LBB53_41:
        lea rdi, [sst_L_str_94]
        call game_proutn
        lea rdi, [game_citem]
        call game_proutn
        lea rdi, [sst_L_str_95]
        call game_prout
sst_LBB53_10:
        cmp dword[game_a+48], 0
        je sst_LBB53_24
        cmp dword[game_a+52], 0
        je sst_LBB53_24
        lea rbx, [game_passwd]
        lea r14, [game_citem]
        lea r15, [sst_L_str_106]
sst_LBB53_13:
        call game_scan
        mov rdi, rbx
        mov rsi, r14
        call game_strcpy
        and dword[game_linecount], 0
        mov qword[game_linep], r12
        mov byte[game_line], 0
        cmp byte[game_passwd], 0
        jne sst_LBB53_46
        mov rdi, r15
        call game_proutn
        jmp sst_LBB53_13
sst_LBB53_46:
        cvtsi2sd xmm0, dword[game_a+52]
        mulsd xmm0, qword[sst_LCPI53_0]
        movsd qword[game_a+400], xmm0
        call game_Rand
        mulsd xmm0, qword[sst_LCPI53_1]
        addsd xmm0, qword[sst_LCPI53_2]
        cvttsd2si eax, xmm0
        mov dword[game_d+12], eax
        mov dword[game_a+4], eax
        call game_Rand
        mulsd xmm0, qword[sst_LCPI53_3]
        addsd xmm0, qword[sst_LCPI53_4]
        cvttsd2si eax, xmm0
        mov dword[game_a+140], eax
        call game_Rand
        mov eax, dword[game_a+52]
        cvtsi2sd xmm1, eax
        addsd xmm0, qword[sst_LCPI53_2]
        mulsd xmm1, xmm0
        cvttsd2si ecx, xmm1
        mov dword[game_d+832], ecx
        xor ecx, ecx
        cmp eax, 3
        setge cl
        mov dword[game_d+824], ecx
        cvtsi2sd xmm0, dword[game_a+48]
        mulsd xmm0, qword[sst_LCPI53_5]
        movsd qword[game_d+1088], xmm0
        movsd qword[game_a+272], xmm0
        addsd xmm0, xmm0
        movsd qword[rbp - 64], xmm0
        inc eax
        cvtsi2sd xmm0, eax
        movapd dqword[rbp - 80], xmm0
        call game_Rand
        addsd xmm0, xmm0
        movapd xmm1, dqword[rbp - 80]
        subsd xmm1, xmm0
        cvtsi2sd xmm0, dword[game_a+52]
        movsd qword[rbp - 80], xmm0
        mulsd xmm1, xmm0
        mulsd xmm1, qword[sst_LCPI53_6]
        addsd xmm1, qword[sst_LCPI53_7]
        mulsd xmm1, qword[rbp - 64]
        cvttsd2si eax, xmm1
        mov dword[game_d+4], eax
        mov dword[game_a], eax
        cvttpd2dq xmm0, xmm1
        cvtdq2pd xmm0, xmm0
        mulsd xmm0, qword[sst_LCPI53_8]
        movapd dqword[rbp - 64], xmm0
        call game_Rand
        mulsd xmm0, qword[rbp - 64]
        addsd xmm0, qword[rbp - 80]
        cvttsd2si eax, xmm0
        cmp eax, 10
        push 10
        pop rcx
        cmovl ecx, eax
        mov dword[game_a+8], ecx
        mov eax, dword[game_a]
        lea edx, [rax + 4*rcx]
        cvtsi2sd xmm0, edx
        mulsd xmm0, qword[game_a+272]
        mov dword[game_d+8], ecx
        movsd qword[game_d+1080], xmm0
        movsd qword[game_a+264], xmm0
        cmp eax, 51
        jl sst_LBB53_48
        mov eax, dword[game_d+12]
        inc eax
        mov dword[game_d+12], eax
        mov dword[game_a+4], eax
sst_LBB53_48:
        mov dword[game_a+196], 400
        mov rax, 1717986918400
        mov qword[game_d+1064], rax
        and dword[game_a+188], 0
        and qword[game_a+180], 0
        xor ebx, ebx
sst_LBB53_49:
        mov eax, ebx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
sst_LCPI54_0:
        dq 0x3ff0000000000000
sst_LCPI54_1:
        dq 0x3fe0000000000000
sst_LCPI54_2:
        dq 0x3fd0000000000000
sst_LCPI54_3:
        dq 0x407f400000000000
sst_LCPI54_4:
        dq 0x3f40624dd2f1a9fc
sst_LCPI54_5:
        dq 0x3f8eb851eb851eb8
sst_LCPI54_6:
        dq 0x3fd3333333333333
sst_LCPI54_7:
        dq 0x3fb1eb851eb851ec
sst_LCPI54_8:
        dq 0x3ffe8ebedfa43fe6
sst_LCPI54_9:
        dq 0xbfe0000000000000
sst_LCPI54_10:
        dq 0x3f60624dd2f1a9fc
sst_LCPI54_11:
        dq 0x3fa999999999999a
sst_LCPI54_12:
        dq 0x3fe999999999999a
sst_LCPI54_13:
        dq 0x3fe8000000000000
sst_LCPI54_14:
        dq 0x3fb999999999999a
sst_LCPI54_15:
        dq 0x3f747ae147ae147b
sst_LCPI54_16:
        dq 0x4059000000000000
sst_LCPI54_17:
        dq 0x4069000000000000
game_attack:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov dword[rbp - 108], edi
        cmp dword[game_a+180], 0
        je sst_LBB54_2
        cmp dword[game_a+184], 0
        je sst_LBB54_7
sst_LBB54_2:
        mov dword[game_a+200], 1
        cmp dword[game_a+100], 0
        jne sst_LBB54_7
        cmp dword[game_a+224], 0
        je sst_LBB54_5
        call game_movetho
sst_LBB54_5:
        cmp dword[game_a+152], 0
        je sst_LBB54_8
        and dword[game_a+152], 0
sst_LBB54_7:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB54_8:
        mov eax, dword[game_a+148]
        or eax, dword[game_a+68]
        setne al
        cmp dword[game_a+96], 0
        sete cl
        test al, cl
        jne sst_LBB54_10
        cmp dword[game_a+52], 5
        jne sst_LBB54_11
sst_LBB54_10:
        call game_movcom
sst_LBB54_11:
        cmp dword[game_a+144], 0
        je sst_LBB54_7
        movsd xmm1, qword[sst_LCPI54_0]
        movapd xmm0, xmm1
        divsd xmm0, qword[game_a+288]
        movsd qword[rbp - 120], xmm0
        cmp dword[game_a+104], 1
        movsd qword[rbp - 128], xmm1
        jne sst_LBB54_14
        call game_Rand
        mulsd xmm0, qword[sst_LCPI54_1]
        addsd xmm0, qword[sst_LCPI54_2]
        movsd qword[rbp - 128], xmm0
sst_LBB54_14:
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        xor eax, eax
        cmp dword[game_a+52], 3
        setl al
        add eax, eax
        mov dword[rbp - 56], eax
        mov qword[rbp - 48], 0
        lea r15, [game_kpower]
        lea r12, [game_kx]
        lea r13, [game_ky]
        mov dword[rbp - 52], 0
        mov dword[rbp - 60], 0
        xorpd xmm0, xmm0
        movsd qword[rbp - 104], xmm0
        movsd qword[rbp - 88], xmm0
sst_LBB54_15:
        cmp ebx, dword[game_a+144]
        jg sst_LBB54_52
        movsxd r14, ebx
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[r15 + 8*r14]
        ja sst_LBB54_51
        call game_Rand
        mov eax, dword[game_a+20]
        movsd xmm3, qword[sst_LCPI54_2]
        cmp eax, 68
        jne sst_LBB54_19
        mulsd xmm0, xmm3
sst_LBB54_19:
        movsd xmm1, qword[r15 + 8*r14]
        cmpltsd xmm1, qword[sst_LCPI54_3]
        movapd xmm2, xmm1
        andnpd xmm2, xmm0
        mulsd xmm0, xmm3
        andpd xmm0, xmm1
        orpd xmm0, xmm2
        movsxd rdi, dword[r12 + 4*r14]
        movsxd rsi, dword[r13 + 4*r14]
        imul rcx, rdi, 11
        lea rdx, [game_quad]
        add rcx, rdx
        movsx r15d, byte[rsi + rcx]
        cmp r15d, 75
        sete cl
        ucomisd xmm0, qword[sst_LCPI54_4]
        seta dl
        cmp dword[rbp - 108], 0
        je sst_LBB54_27
        and cl, dl
        jne sst_LBB54_27
        cmp r15b, 67
        jne sst_LBB54_23
        ucomisd xmm0, qword[sst_LCPI54_5]
        ja sst_LBB54_27
sst_LBB54_23:
        cmp r15b, 82
        jne sst_LBB54_25
        ucomisd xmm0, qword[sst_LCPI54_6]
        ja sst_LBB54_27
sst_LBB54_25:
        cmp r15b, 83
        jne sst_LBB54_29
        ucomisd xmm0, qword[sst_LCPI54_7]
        jbe sst_LBB54_29
sst_LBB54_27:
        cmp eax, 68
        je sst_LBB54_50
        mov qword[rbp - 72], rdi
        mov qword[rbp - 80], rsi
        mov r13, r12
        call game_Rand
        mulsd xmm0, qword[sst_LCPI54_11]
        addsd xmm0, qword[sst_LCPI54_12]
        lea r12, [game_kpower]
        movsd xmm1, qword[r12 + 8*r14]
        movsd qword[rbp - 48], xmm1
        lea rax, [game_kavgd]
        movsd xmm1, qword[rax + 8*r14]
        call pow
        mulsd xmm0, qword[rbp - 48]
        movsd qword[rbp - 96], xmm0
        movsd xmm1, qword[r12 + 8*r14]
        mulsd xmm1, qword[sst_LCPI54_13]
        movsd qword[r12 + 8*r14], xmm1
        mov r14b, 1
sst_LBB54_37:
        movsd xmm2, qword[game_a+328]
        xorpd xmm1, xmm1
        ucomisd xmm2, xmm1
        jne sst_LBB54_40
        jp sst_LBB54_40
        cmp dword[game_a+104], 0
        jne sst_LBB54_40
        mov r12, r13
        jmp sst_LBB54_41
sst_LBB54_40:
        movsd xmm5, qword[game_a+320]
        movsd xmm1, qword[rbp - 120]
        mulsd xmm1, xmm5
        movsd xmm4, qword[sst_LCPI54_14]
        movapd xmm2, xmm4
        maxsd xmm2, xmm1
        movsd xmm1, qword[rbp - 128]
        mulsd xmm1, xmm2
        mulsd xmm1, xmm0
        addsd xmm1, qword[sst_LCPI54_0]
        subsd xmm0, xmm1
        mulsd xmm1, qword[sst_LCPI54_12]
        movapd xmm3, xmm5
        minsd xmm3, xmm1
        subsd xmm5, xmm3
        movsd qword[game_a+320], xmm5
        movsd qword[rbp - 96], xmm0
        ucomisd xmm2, xmm4
        mov r12, r13
        jbe sst_LBB54_41
        movsd xmm1, qword[game_a+312]
        mulsd xmm1, qword[sst_LCPI54_15]
        ucomisd xmm1, xmm0
        lea r13, [game_ky]
        jbe sst_LBB54_42
        push 1
        pop rax
        mov ecx, eax
        mov qword[rbp - 48], rcx
        mov dword[rbp - 52], eax
        jmp sst_LBB54_50
sst_LBB54_41:
        lea r13, [game_ky]
sst_LBB54_42:
        movsd qword[rbp - 48], xmm0
        xor edi, edi
        push 2
        pop rsi
        call game_cramf
        lea rdi, [sst_L_str_297]
        call game_proutn
        movsd xmm0, qword[game_damage+8]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        seta al
        test r14b, al
        jne sst_LBB54_44
        cmp dword[game_a+52], 2
        jg sst_LBB54_45
sst_LBB54_44:
        lea rdi, [sst_L_str_298]
        call game_proutn
        call game_crmshp
        movsd xmm0, qword[game_damage+8]
sst_LBB54_45:
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        setb al
        xor r14b, 1
        or r14b, al
        jne sst_LBB54_47
        lea rdi, [sst_L_str_299]
        call game_proutn
        xor edi, edi
        mov esi, r15d
        mov edx, dword[rbp - 56]
        mov rcx, qword[rbp - 72]
        mov r8, qword[rbp - 80]
        call game_crmena
sst_LBB54_47:
        push 1
        pop r14
        mov edi, r14d
        call game_skip
        movsd xmm1, qword[rbp - 48]
        movapd xmm0, xmm1
        maxsd xmm0, qword[rbp - 104]
        movsd qword[rbp - 104], xmm0
        movsd xmm0, qword[rbp - 88]
        addsd xmm0, xmm1
        movsd qword[rbp - 88], xmm0
        movapd xmm0, xmm1
        call game_fry
        movsd xmm1, qword[game_a+312]
        xor edi, edi
        lea rsi, [sst_L_str_300]
        movsd xmm0, qword[rbp - 48]
        mov al, 2
        call game_fprintf
        movsd xmm0, qword[game_a+312]
        subsd xmm0, qword[rbp - 48]
        movsd qword[game_a+312], xmm0
        mov eax, r14d
        mov qword[rbp - 48], rax
        mov dword[rbp - 52], r14d
        mov dword[rbp - 60], r14d
sst_LBB54_50:
        lea r15, [game_kpower]
sst_LBB54_51:
        inc ebx
        jmp sst_LBB54_15
sst_LBB54_29:
        cvtsi2sd xmm0, dword[game_a+44]
        cvtsi2sd xmm2, esi
        cvtsi2sd xmm1, edi
        subsd xmm0, xmm2
        cvtsi2sd xmm2, dword[game_a+40]
        subsd xmm1, xmm2
        mov qword[rbp - 80], rsi
        mov qword[rbp - 72], rdi
        call atan2
        mulsd xmm0, qword[sst_LCPI54_8]
        movsd qword[rbp - 48], xmm0
        and qword[rbp - 96], 0
        lea rdi, [sst_L_str_294]
        call game_proutn
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_damage+8]
        jb sst_LBB54_31
        lea rdi, [sst_L_str_295]
        call game_proutn
        xor edi, edi
        mov esi, r15d
        mov edx, dword[rbp - 56]
        mov rcx, qword[rbp - 72]
        mov r8, qword[rbp - 80]
        call game_crmena
sst_LBB54_31:
        lea rdi, [sst_L_str_296]
        call game_prout
        call game_Rand
        movsd qword[rbp - 136], xmm0
        call game_Rand
        movsd xmm2, qword[rbp - 136]
        addsd xmm2, xmm0
        mulsd xmm2, qword[sst_LCPI54_1]
        addsd xmm2, qword[sst_LCPI54_9]
        lea rax, [game_kpower]
        movsd xmm1, qword[rax + 8*r14]
        mulsd xmm1, qword[sst_LCPI54_10]
        mulsd xmm1, xmm2
        addsd xmm1, xmm2
        movsd xmm0, qword[rbp - 48]
        mov rdi, qword[rbp - 72]
        mov rsi, qword[rbp - 80]
        lea rdx, [rbp - 96]
        call game_torpedo
        cmp dword[game_d+4], 0
        jne sst_LBB54_33
        xor edi, edi
        call game_finish
sst_LBB54_33:
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rdx, rax, 36
        lea rax, [game_d]
        add rdx, rax
        movsd xmm0, qword[rbp - 96]
        xorpd xmm1, xmm1
        cmpeqsd xmm1, xmm0
        movq rax, xmm1
        push 1
        pop rsi
        and eax, esi
        shl eax, 2
        cmp dword[game_a+100], 0
        cmovne eax, esi
        cmp dword[rdx + 4*rcx + 32], 1000
        cmove eax, esi
        cmp eax, 4
        je sst_LBB54_34
        test eax, eax
        jne sst_LBB54_7
        mov r13, r12
        xor r14d, r14d
        jmp sst_LBB54_37
sst_LBB54_34:
        mov eax, esi
        mov qword[rbp - 48], rax
        jmp sst_LBB54_50
sst_LBB54_52:
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_a+312]
        jae sst_LBB54_70
        cmp dword[rbp - 48], 0
        jne sst_LBB54_56
        cmp dword[game_a+20], 68
        jne sst_LBB54_56
        lea rdi, [sst_L_str_301]
        call game_prout
sst_LBB54_56:
        cmp dword[rbp - 52], 0
        je sst_LBB54_7
        movsd xmm0, qword[rbp - 120]
        mulsd xmm0, qword[sst_LCPI54_16]
        mulsd xmm0, qword[game_a+320]
        addsd xmm0, qword[sst_LCPI54_1]
        cvttsd2si ebx, xmm0
        cmp dword[rbp - 60], 0
        je sst_LBB54_58
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_303]
        call game_proutn
        movsd xmm0, qword[game_a+312]
        push 2
        pop rsi
        xor edi, edi
        call game_cramf
        lea rdi, [sst_L_str_304]
        call game_proutn
        movsd xmm1, qword[game_a+328]
        xorpd xmm0, xmm0
        ucomisd xmm1, xmm0
        jne sst_LBB54_60
        jnp sst_LBB54_61
sst_LBB54_60:
        lea rdi, [sst_L_str_305]
        jmp sst_LBB54_62
sst_LBB54_70:
        push 4
        pop rdi
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_finish
sst_LBB54_58:
        lea rdi, [sst_L_str_302]
        jmp sst_LBB54_62
sst_LBB54_61:
        ucomisd xmm0, qword[game_damage+64]
        lea rax, [sst_L_str_307]
        lea rdi, [sst_L_str_306]
        cmovne rdi, rax
        cmovp rdi, rax
sst_LBB54_62:
        call game_proutn
        push 1
        pop r14
        mov edi, ebx
        mov esi, r14d
        call game_crami
        lea rdi, [sst_L_str_308]
        call game_proutn
        mov edi, dword[game_a+24]
        mov esi, r14d
        call game_crami
        mov edi, r14d
        call game_skip
        movsd xmm0, qword[rbp - 104]
        ucomisd xmm0, qword[sst_LCPI54_17]
        jae sst_LBB54_64
        movsd xmm0, qword[rbp - 88]
        ucomisd xmm0, qword[sst_LCPI54_3]
        jb sst_LBB54_66
sst_LBB54_64:
        call game_Rand
        movsd xmm1, qword[rbp - 88]
        mulsd xmm1, xmm0
        mulsd xmm1, qword[sst_LCPI54_5]
        cvttsd2si ebx, xmm1
        cmp ebx, 2
        jl sst_LBB54_66
        mov edi, r14d
        call game_skip
        lea rdi, [sst_L_str_309]
        call game_proutn
        mov edi, ebx
        mov esi, r14d
        call game_crami
        lea rdi, [sst_L_str_310]
        call game_prout
        lea rdi, [sst_L_str_311]
        call game_prout
        add dword[game_a+72], ebx
sst_LBB54_66:
        movsxd rax, dword[game_a+144]
        push 1
        pop rcx
        lea rdx, [game_kdist]
        lea rsi, [game_kavgd]
sst_LBB54_67:
        cmp rcx, rax
        jg sst_LBB54_69
        movsd xmm0, qword[rdx + 8*rcx]
        movsd qword[rsi + 8*rcx], xmm0
        inc rcx
        jmp sst_LBB54_67
sst_LBB54_69:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_sortkl
        align 8
sst_LCPI55_0:
        dq 0x46293e5939a08cea
sst_LCPI55_1:
        dq 0x3fa999999999999a
game_report:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        and dword[game_linecount], 0
        mov ebx, edi
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        cmp dword[game_a+212], 0
        lea r14, [sst_L_str]
        lea rcx, [sst_L_str_118]
        cmove rcx, r14
        mov eax, dword[game_a+48]
        cmp eax, 1
        je sst_LBB55_1
        cmp eax, 4
        je sst_LBB55_5
        cmp eax, 2
        jne sst_LBB55_6
        lea r8, [sst_L_str_97]
        jmp sst_LBB55_7
sst_LBB55_5:
        lea r8, [sst_L_str_98]
        jmp sst_LBB55_7
sst_LBB55_1:
        lea r8, [sst_L_str_96]
        jmp sst_LBB55_7
sst_LBB55_6:
        lea r8, [sst_L_str_119]
sst_LBB55_7:
        mov eax, dword[game_a+52]
        cmp eax, 1
        je sst_LBB55_8
        cmp eax, 5
        je sst_LBB55_16
        cmp eax, 3
        je sst_LBB55_14
        cmp eax, 4
        je sst_LBB55_15
        cmp eax, 2
        jne sst_LBB55_17
        lea r9, [sst_L_str_100]
        jmp sst_LBB55_18
sst_LBB55_16:
        lea r9, [sst_L_str_103]
        jmp sst_LBB55_18
sst_LBB55_15:
        lea r9, [sst_L_str_102]
        jmp sst_LBB55_18
sst_LBB55_14:
        lea r9, [sst_L_str_101]
        jmp sst_LBB55_18
sst_LBB55_17:
        lea r9, [sst_L_str_120]
        jmp sst_LBB55_18
sst_LBB55_8:
        lea r9, [sst_L_str_99]
sst_LBB55_18:
        cmp dword[game_a+100], 0
        lea rax, [sst_L_str_123]
        lea rdx, [sst_L_str_122]
        cmove rdx, rax
        lea rsi, [sst_L_str_121]
        xor edi, edi
        xor eax, eax
        call game_fprintf
        cmp dword[game_a+52], 4
        jl sst_LBB55_22
        cmp dword[game_a+212], 0
        je sst_LBB55_22
        cmp dword[game_a+100], 0
        jne sst_LBB55_22
        lea rdi, [sst_L_str_124]
        call game_prout
sst_LBB55_22:
        mov edx, dword[game_a+208]
        test edx, edx
        je sst_LBB55_24
        lea rsi, [sst_L_str_125]
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB55_24:
        test ebx, ebx
        je sst_LBB55_26
        lea rsi, [sst_L_str_126]
        lea rdx, [game_passwd]
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB55_26:
        mov edx, dword[game_d+28]
        add edx, dword[game_d+24]
        add edx, dword[game_d+836]
        mov ecx, dword[game_a]
        lea rsi, [sst_L_str_127]
        xor edi, edi
        xor eax, eax
        call game_fprintf
        mov edx, dword[game_d+28]
        test edx, edx
        je sst_LBB55_28
        cmp edx, 1
        lea rcx, [sst_L_str_129]
        cmove rcx, r14
        lea rsi, [sst_L_str_128]
        xor edi, edi
        xor eax, eax
        call game_fprintf
        jmp sst_LBB55_32
sst_LBB55_28:
        mov eax, dword[game_d+836]
        add eax, dword[game_d+24]
        test eax, eax
        jle sst_LBB55_30
        lea rdi, [sst_L_str_130]
        jmp sst_LBB55_31
sst_LBB55_30:
        lea rdi, [sst_L_str_116]
sst_LBB55_31:
        call game_prout
sst_LBB55_32:
        cmp dword[game_a+52], 3
        jl sst_LBB55_34
        cmp dword[game_d+824], 0
        lea rdx, [sst_L_str_132]
        cmove rdx, r14
        lea rsi, [sst_L_str_131]
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB55_34:
        mov edx, dword[game_d+12]
        cmp edx, dword[game_a+4]
        jne sst_LBB55_35
        lea rsi, [sst_L_str_139]
        xor edi, edi
        xor eax, eax
        call game_fprintf
        jmp sst_LBB55_40
sst_LBB55_35:
        lea rdi, [sst_L_str_133]
        call game_proutn
        mov eax, dword[game_a+4]
        sub eax, dword[game_d+12]
        cmp eax, 1
        jne sst_LBB55_37
        lea rdi, [sst_L_str_134]
        jmp sst_LBB55_38
sst_LBB55_37:
        lea rdi, [sst_L_str_135]
        call game_proutn
        mov edi, dword[game_a+4]
        sub edi, dword[game_d+12]
        push 1
        pop rsi
        call game_crami
        lea rdi, [sst_L_str_136]
sst_LBB55_38:
        call game_proutn
        lea rdi, [sst_L_str_137]
        call game_proutn
        mov edi, dword[game_d+12]
        push 1
        pop rsi
        call game_crami
        lea rdi, [sst_L_str_138]
        call game_prout
sst_LBB55_40:
        cmp dword[game_a+20], 68
        sete al
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_damage+72]
        setae cl
        or cl, al
        cmp dword[game_a+180], 0
        sete al
        test cl, al
        jne sst_LBB55_42
        cmp dword[game_a+236], 0
        je sst_LBB55_43
sst_LBB55_42:
        call game_attakreport
        mov dword[game_a+236], 1
sst_LBB55_43:
        mov edx, dword[game_a+72]
        test edx, edx
        je sst_LBB55_45
        cmp edx, 1
        lea rax, [sst_L_str_141]
        lea rcx, [sst_L_str_142]
        cmove rcx, rax
        lea rsi, [sst_L_str_140]
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB55_45:
        mov edx, dword[game_a+196]
        sub edx, dword[game_d+1068]
        je sst_LBB55_47
        cmp edx, 2
        lea rcx, [sst_L_str_129]
        cmovl rcx, r14
        lea rsi, [sst_L_str_143]
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB55_47:
        mov edx, dword[game_d+1064]
        test edx, edx
        jle sst_LBB55_49
        cmp edx, 1
        lea rcx, [sst_L_str_129]
        cmove rcx, r14
        lea rsi, [sst_L_str_144]
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB55_49:
        mov edx, dword[game_a+76]
        test edx, edx
        je sst_LBB55_51
        cmp edx, 1
        lea rcx, [sst_L_str_129]
        cmove rcx, r14
        lea rsi, [sst_L_str_145]
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB55_51:
        cmp dword[game_a+28], 69
        jne sst_LBB55_58
        lea rdi, [sst_L_str_146]
        call game_proutn
        mov edi, dword[game_a+256]
        test edi, edi
        je sst_LBB55_54
        push 1
        pop rsi
        call game_crami
        jmp sst_LBB55_55
sst_LBB55_54:
        lea rdi, [sst_L_str_147]
        call game_proutn
sst_LBB55_55:
        lea rdi, [sst_L_str_148]
        call game_proutn
        cmp dword[game_a+256], 1
        je sst_LBB55_57
        lea rdi, [sst_L_str_129]
        call game_proutn
sst_LBB55_57:
        lea rdi, [sst_L_str_116]
        call game_prout
sst_LBB55_58:
        cmp dword[game_a+20], 68
        sete al
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_damage+72]
        setae cl
        or cl, al
        cmp cl, 1
        jne sst_LBB55_62
        cmp dword[game_a+180], 0
        jne sst_LBB55_62
        movsd xmm0, qword[game_future+64]
        ucomisd xmm0, qword[sst_LCPI55_0]
        jne sst_LBB55_61
        jnp sst_LBB55_62
sst_LBB55_61:
        cmp dword[game_a+252], 0
        lea rax, [sst_L_str_150]
        lea rdi, [sst_L_str_149]
        cmove rdi, rax
        call game_proutn
        mov esi, dword[game_a+240]
        mov edx, dword[game_a+244]
        push 1
        pop rdi
        call game_cramlc
        lea rdi, [sst_L_str_116]
        call game_prout
sst_LBB55_62:
        cmp dword[game_a+204], 0
        je sst_LBB55_68
        movsd xmm0, qword[game_a+416]
        movsd xmm1, qword[sst_LCPI55_1]
        ucomisd xmm1, xmm0
        jae sst_LBB55_69
        xor edx, edx
sst_LBB55_65:
        ucomisd xmm0, xmm1
        jbe sst_LBB55_67
        addsd xmm1, xmm1
        inc edx
        jmp sst_LBB55_65
sst_LBB55_67:
        cmp edx, 1
        lea rcx, [sst_L_str_129]
        cmove rcx, r14
        lea rsi, [sst_L_str_152]
        xor edi, edi
        xor eax, eax
        call game_fprintf
        jmp sst_LBB55_68
sst_LBB55_69:
        lea rdi, [sst_L_str_151]
        call game_prout
sst_LBB55_68:
        push 1
        pop rdi
        pop rbx
        pop r14
        pop rbp
        jmp game_skip
game_dropin:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rdx
        mov r15, rsi
        mov ebx, edi
        lea r12, [game_quad]
sst_LBB56_1:
        mov rdi, r15
        mov rsi, r14
        call game_iran10
        movsxd rax, dword[r15]
        movsxd rcx, dword[r14]
        imul rax, rax, 11
        add rax, r12
        cmp byte[rcx + rax], 46
        jne sst_LBB56_1
        add rax, rcx
        mov byte[rax], bl
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 8
sst_LCPI57_0:
        dq 0x408f400000000000
game_newcnd:
        push rbp
        mov rbp, rsp
        mov dword[game_a+20], 71
        movsd xmm0, qword[sst_LCPI57_0]
        ucomisd xmm0, qword[game_a+312]
        jbe sst_LBB57_2
        mov dword[game_a+20], 89
sst_LBB57_2:
        movsxd rcx, dword[game_a+32]
        movsxd rax, dword[game_a+36]
        imul rdx, rcx, 36
        lea rcx, [game_d]
        add rcx, rdx
        cmp dword[rcx + 4*rax + 32], 99
        jg sst_LBB57_4
        cmp dword[rcx + 4*rax + 492], 10
        jl sst_LBB57_5
sst_LBB57_4:
        mov dword[game_a+20], 82
sst_LBB57_5:
        pop rbp
        ret
game_sortkl:
        movsxd rax, dword[game_a+144]
        cmp rax, 2
        jl sst_LBB58_7
        push rbp
        mov rbp, rsp
        push rbx
        xor ebx, ebx
        push 1
        pop rcx
        lea rdx, [game_kdist]
        lea rsi, [game_kavgd]
        lea rdi, [game_kx]
        lea r8, [game_ky]
        lea r9, [game_kpower]
        push 1
        pop r10
        mov r11, rcx
sst_LBB58_2:
        cmp rax, r11
        je sst_LBB58_5
        movsd xmm0, qword[rdx + 8*r11]
        movsd xmm1, qword[rdx + 8*r11 + 8]
        inc r11
        ucomisd xmm0, xmm1
        jbe sst_LBB58_2
        movsd qword[rdx + 8*r11 - 8], xmm1
        movsd qword[rdx + 8*r11], xmm0
        movups xmm0, dqword[rsi + 8*r11 - 8]
        shufps xmm0, xmm0, 78
        movups dqword[rsi + 8*r11 - 8], xmm0
        movq xmm0, qword[rdi + 4*r11 - 4]
        pshufd xmm0, xmm0, 225
        movq qword[rdi + 4*r11 - 4], xmm0
        movq xmm0, qword[r8 + 4*r11 - 4]
        pshufd xmm0, xmm0, 225
        movq qword[r8 + 4*r11 - 4], xmm0
        movupd xmm0, dqword[r9 + 8*r11 - 8]
        shufpd xmm0, xmm0, 1
        movupd dqword[r9 + 8*r11 - 8], xmm0
        mov ebx, r10d
        jmp sst_LBB58_2
sst_LBB58_5:
        mov r11, rcx
        test ebx, ebx
        mov ebx, 0
        jne sst_LBB58_2
        pop rbx
        pop rbp
sst_LBB58_7:
        ret
        align 8
sst_LCPI59_0:
        dq 0x46293e5939a08cea
game_attakreport:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        movsd xmm0, qword[sst_LCPI59_0]
        ucomisd xmm0, qword[game_future+40]
        jbe sst_LBB59_2
        lea rdi, [sst_L_str_113]
        call game_proutn
        mov esi, dword[game_a+216]
        mov edx, dword[game_a+220]
        push 1
        pop rbx
        mov edi, ebx
        call game_cramlc
        lea rdi, [sst_L_str_114]
        call game_prout
        lea rdi, [sst_L_str_115]
        call game_proutn
        movsd xmm0, qword[game_future+40]
        xor edi, edi
        mov esi, ebx
        call game_cramf
        lea rdi, [sst_L_str_116]
        call game_prout
sst_LBB59_2:
        cmp dword[game_a+172], 1
        jne sst_LBB59_3
        lea rdi, [sst_L_str_113]
        call game_proutn
        mov esi, dword[game_d+816]
        mov edx, dword[game_d+820]
        push 1
        pop rbx
        mov edi, ebx
        call game_cramlc
        lea rdi, [sst_L_str_117]
        call game_prout
        lea rdi, [sst_L_str_115]
        call game_proutn
        movsd xmm0, qword[game_future+56]
        xor edi, edi
        mov esi, ebx
        call game_cramf
        lea rdi, [sst_L_str_116]
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_prout
sst_LBB59_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
game_lrscan:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        movsd xmm0, qword[game_damage+16]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB60_2
        jnp sst_LBB60_1
sst_LBB60_2:
        cmp dword[game_a+20], 68
        jne sst_LBB60_29
        lea r14, [sst_L_str_154]
        jmp sst_LBB60_4
sst_LBB60_1:
        lea r14, [sst_L_str_155]
sst_LBB60_4:
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        mov rdi, r14
        call game_proutn
        mov esi, dword[game_a+32]
        mov edx, dword[game_a+36]
        mov edi, ebx
        call game_cramlc
        mov edi, ebx
        call game_skip
        cmp dword[game_coordfixed], 0
        je sst_LBB60_16
        mov ecx, dword[game_a+36]
        lea eax, [rcx + 1]
sst_LBB60_6:
        dec ecx
        cmp eax, ecx
        jl sst_LBB60_28
        mov ecx, dword[game_a+32]
        lea ebx, [rcx - 1]
        mov edx, eax
        sub edx, 1
        mov dword[rbp - 44], edx
        setb dl
        cmp eax, 9
        setge r15b
        or r15b, dl
        movsxd r13, eax
sst_LBB60_8:
        inc ecx
        cmp ebx, ecx
        jg sst_LBB60_15
        test ebx, ebx
        sete al
        cmp ebx, 9
        setge cl
        or cl, al
        or cl, r15b
        cmp cl, 1
        jne sst_LBB60_11
        xor edi, edi
        lea rsi, [sst_L_str_156]
        xor eax, eax
        call game_fprintf
        jmp sst_LBB60_14
sst_LBB60_11:
        movsxd rax, ebx
        imul r12, rax, 36
        lea rax, [game_d]
        lea r14, [rax + r12]
        mov edx, dword[r14 + 4*r13 + 32]
        xor edi, edi
        lea rsi, [sst_L_str_157]
        xor eax, eax
        call game_fprintf
        movsd xmm0, qword[game_damage+72]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        push 1
        pop rax
        jbe sst_LBB60_13
        lea rax, [r14 + 4*r13]
        add rax, 32
        mov eax, dword[rax]
        mov ecx, 1000
        add eax, ecx
sst_LBB60_13:
        lea rcx, [game_starch]
        add r12, rcx
        mov dword[r12 + 4*r13], eax
sst_LBB60_14:
        inc ebx
        mov ecx, dword[game_a+32]
        jmp sst_LBB60_8
sst_LBB60_15:
        push 10
        pop rdi
        call game_putchar
        mov ecx, dword[game_a+36]
        mov eax, dword[rbp - 44]
        jmp sst_LBB60_6
sst_LBB60_29:
        lea rdi, [sst_L_str_153]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_prout
sst_LBB60_16:
        mov eax, dword[game_a+32]
        lea edx, [rax - 1]
sst_LBB60_17:
        inc eax
        cmp edx, eax
        jg sst_LBB60_28
        mov eax, dword[game_a+36]
        lea r13d, [rax - 1]
        test edx, edx
        sete cl
        cmp edx, 9
        setge r12b
        or r12b, cl
        mov dword[rbp - 44], edx
        movsxd rcx, edx
        imul r14, rcx, 36
        lea rcx, [game_d]
        lea r15, [rcx + r14]
        lea rcx, [game_starch]
        add r14, rcx
sst_LBB60_19:
        inc eax
        cmp r13d, eax
        jg sst_LBB60_27
        test r13d, r13d
        sete al
        cmp r13d, 8
        jg sst_LBB60_22
        or al, r12b
        jne sst_LBB60_22
        movsxd rbx, r13d
        mov edx, dword[r15 + 4*rbx + 32]
        xor edi, edi
        lea rsi, [sst_L_str_157]
        xor eax, eax
        call game_fprintf
        movsd xmm0, qword[game_damage+72]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        push 1
        pop rax
        jbe sst_LBB60_25
        lea rax, [r15 + 4*rbx]
        add rax, 32
        mov eax, dword[rax]
        mov ecx, 1000
        add eax, ecx
sst_LBB60_25:
        mov dword[r14 + 4*rbx], eax
        jmp sst_LBB60_26
sst_LBB60_22:
        xor edi, edi
        lea rsi, [sst_L_str_156]
        xor eax, eax
        call game_fprintf
sst_LBB60_26:
        inc r13d
        mov eax, dword[game_a+36]
        jmp sst_LBB60_19
sst_LBB60_27:
        push 10
        pop rdi
        call game_putchar
        mov edx, dword[rbp - 44]
        inc edx
        mov eax, dword[game_a+32]
        jmp sst_LBB60_17
sst_LBB60_28:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
sst_LCPI61_0:
        dq 0x3fa999999999999a
sst_LCPI61_1:
        dq 0x3f747ae147ae147b
game_dreprt:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        lea r12, [game_damage]
        xorpd xmm1, xmm1
        push 1
        pop rbx
        push 8
        pop r13
        push 2
        pop r14
        xor r15d, r15d
        xor eax, eax
sst_LBB61_1:
        cmp r15, 16
        je sst_LBB61_7
        movsd xmm0, qword[r12 + 8*r15 + 8]
        ucomisd xmm0, xmm1
        jbe sst_LBB61_6
        test eax, eax
        jne sst_LBB61_5
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_158]
        call game_prout
        lea rdi, [sst_L_str_159]
        call game_prout
sst_LBB61_5:
        lea rax, [game_device]
        mov rdx, qword[rax + 8*r15 + 8]
        xor edi, edi
        lea rsi, [sst_L_str_160]
        xor eax, eax
        call game_fprintf
        movsd xmm0, qword[r12 + 8*r15 + 8]
        addsd xmm0, qword[sst_LCPI61_0]
        mov edi, r13d
        mov esi, r14d
        call game_cramf
        lea rdi, [sst_L_str_85]
        call game_proutn
        movsd xmm0, qword[game_a+384]
        mulsd xmm0, qword[r12 + 8*r15 + 8]
        addsd xmm0, qword[sst_LCPI61_1]
        mov edi, r13d
        mov esi, r14d
        call game_cramf
        mov edi, ebx
        call game_skip
        mov eax, ebx
        xorpd xmm1, xmm1
sst_LBB61_6:
        inc r15
        jmp sst_LBB61_1
sst_LBB61_7:
        test eax, eax
        je sst_LBB61_9
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB61_9:
        lea rdi, [sst_L_str_161]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_prout
        align 8
sst_LCPI62_0:
        dq 0x46293e5939a08cea
game_chart:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        and dword[game_linecount], 0
        mov ebx, edi
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        push 1
        pop rdi
        call game_skip
        movsd xmm0, qword[game_a+408]
        ucomisd xmm0, qword[sst_LCPI62_0]
        jne sst_LBB62_1
        jnp sst_LBB62_4
sst_LBB62_1:
        ucomisd xmm0, qword[game_d+1072]
        jne sst_LBB62_2
        jnp sst_LBB62_4
sst_LBB62_2:
        cmp dword[game_a+20], 68
        jne sst_LBB62_4
        lea rdi, [sst_L_str_162]
        call game_prout
        lea rdi, [sst_L_str_163]
        call game_prout
        push 1
        pop rdi
        call game_skip
sst_LBB62_4:
        test ebx, ebx
        jne sst_LBB62_6
        lea rdi, [sst_L_str_164]
        call game_prout
sst_LBB62_6:
        movsd xmm0, qword[game_a+408]
        ucomisd xmm0, qword[sst_LCPI62_0]
        jne sst_LBB62_7
        jnp sst_LBB62_17
sst_LBB62_7:
        cmp dword[game_a+20], 68
        jne sst_LBB62_16
        movsd xmm0, qword[game_d+1072]
        movsd qword[game_a+408], xmm0
        push 1
        pop rax
        lea rcx, [game_starch+40]
        lea rdx, [game_d+72]
        mov esi, 1000
sst_LBB62_9:
        cmp rax, 9
        je sst_LBB62_17
        xor edi, edi
sst_LBB62_11:
        cmp rdi, 8
        je sst_LBB62_15
        cmp dword[rcx + 4*rdi], 1
        jne sst_LBB62_14
        mov r8d, dword[rdx + 4*rdi]
        add r8d, esi
        mov dword[rcx + 4*rdi], r8d
sst_LBB62_14:
        inc rdi
        jmp sst_LBB62_11
sst_LBB62_15:
        inc rax
        add rcx, 36
        add rdx, 36
        jmp sst_LBB62_9
sst_LBB62_16:
        lea rdi, [sst_L_str_165]
        call game_proutn
        movsd xmm0, qword[game_d+1072]
        subsd xmm0, qword[game_a+408]
        push 1
        pop rsi
        xor edi, edi
        call game_cramf
        lea rdi, [sst_L_str_166]
        call game_prout
sst_LBB62_17:
        mov dword[rbp - 44], ebx
        test ebx, ebx
        je sst_LBB62_19
        lea rbx, [sst_L_str_168]
        lea rdi, [sst_L_str_167]
        jmp sst_LBB62_20
sst_LBB62_19:
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_167]
        call game_prout
        lea rbx, [sst_L_str_169]
        lea rdi, [sst_L_str_168]
sst_LBB62_20:
        call game_prout
        mov rdi, rbx
        call game_prout
        cmp dword[game_coordfixed], 0
        je sst_LBB62_36
        push 8
        pop rdx
        lea r14, [game_starch+68]
        lea r15, [game_d+100]
        lea rbx, [sst_L_str_157]
        mov r13, rdx
sst_LBB62_22:
        sub r13, 1
        jb sst_LBB62_51
        xor edi, edi
        lea rsi, [sst_L_str_170]
        xor eax, eax
        call game_fprintf
        xor r12d, r12d
sst_LBB62_24:
        cmp r12, 288
        je sst_LBB62_35
        mov edx, dword[r14 + r12]
        test edx, edx
        js sst_LBB62_26
        je sst_LBB62_29
        cmp edx, 1000
        jb sst_LBB62_32
        add edx, -1000
        jmp sst_LBB62_33
sst_LBB62_26:
        xor edi, edi
        lea rsi, [sst_L_str_171]
        jmp sst_LBB62_27
sst_LBB62_29:
        xor edi, edi
        lea rsi, [sst_L_str_172]
sst_LBB62_27:
        xor eax, eax
        call game_fprintf
        jmp sst_LBB62_34
sst_LBB62_32:
        mov edx, dword[r15 + r12]
sst_LBB62_33:
        xor edi, edi
        mov rsi, rbx
        xor eax, eax
        call game_fprintf
sst_LBB62_34:
        add r12, 36
        jmp sst_LBB62_24
sst_LBB62_35:
        lea rdi, [sst_L_str_169]
        call game_prout
        add r14, -4
        add r15, -4
        mov rdx, r13
        jmp sst_LBB62_22
sst_LBB62_36:
        push 1
        pop rdx
        lea r12, [game_starch+40]
        lea rbx, [game_d+72]
        lea r13, [sst_L_str_171]
        lea r15, [sst_L_str_157]
sst_LBB62_37:
        cmp rdx, 9
        je sst_LBB62_51
        xor edi, edi
        lea rsi, [sst_L_str_170]
        mov qword[rbp - 56], rdx
        xor eax, eax
        call game_fprintf
        xor r14d, r14d
sst_LBB62_39:
        cmp r14, 8
        je sst_LBB62_50
        mov edx, dword[r12 + 4*r14]
        test edx, edx
        js sst_LBB62_41
        je sst_LBB62_44
        cmp edx, 1000
        jb sst_LBB62_47
        add edx, -1000
        jmp sst_LBB62_48
sst_LBB62_41:
        xor edi, edi
        mov rsi, r13
        jmp sst_LBB62_42
sst_LBB62_44:
        xor edi, edi
        lea rsi, [sst_L_str_172]
sst_LBB62_42:
        xor eax, eax
        call game_fprintf
        jmp sst_LBB62_49
sst_LBB62_47:
        mov edx, dword[rbx + 4*r14]
sst_LBB62_48:
        xor edi, edi
        mov rsi, r15
        xor eax, eax
        call game_fprintf
sst_LBB62_49:
        inc r14
        jmp sst_LBB62_39
sst_LBB62_50:
        lea rdi, [sst_L_str_169]
        call game_prout
        mov rdx, qword[rbp - 56]
        inc rdx
        add r12, 36
        add rbx, 36
        jmp sst_LBB62_37
sst_LBB62_51:
        cmp dword[rbp - 44], 0
        je sst_LBB62_53
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB62_53:
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        call game_crmshp
        lea rdi, [sst_L_str_173]
        call game_proutn
        mov esi, dword[game_a+32]
        mov edx, dword[game_a+36]
        mov edi, ebx
        call game_cramlc
        mov edi, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_skip
        align 8
sst_LCPI63_0:
        dq 0x4059000000000000
sst_LCPI63_1:
        dq 0x3fe0000000000000
game_srscan:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        cmp edi, 1
        je sst_LBB63_4
        xor r12d, r12d
        cmp edi, 3
        je sst_LBB63_21
        cmp edi, 2
        jne sst_LBB63_3
        push -10
        pop r12
        lea rbx, [sst_L_str_178]
sst_LBB63_13:
        call game_scan
        test eax, eax
        jne sst_LBB63_15
        xor edi, edi
        mov rsi, rbx
        xor eax, eax
        call game_fprintf
        jmp sst_LBB63_13
sst_LBB63_4:
        movsd xmm0, qword[game_damage+8]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB63_5
        jnp sst_LBB63_7
sst_LBB63_5:
        cmp dword[game_a+20], 68
        jne sst_LBB63_86
        lea rdi, [sst_L_str_175]
        call game_prout
        xorpd xmm1, xmm1
sst_LBB63_7:
        movsd xmm0, qword[game_damage+72]
        ucomisd xmm0, xmm1
        movsxd rcx, dword[game_a+32]
        movsxd rax, dword[game_a+36]
        jbe sst_LBB63_8
        imul rdx, rcx, 36
        lea rsi, [game_d]
        add rsi, rdx
        mov edx, 1000
        add edx, dword[rsi + 4*rax + 32]
        jmp sst_LBB63_10
sst_LBB63_3:
        mov byte[rbp - 41], 1
        mov dword[rbp - 64], 0
        mov dword[rbp - 68], 0
        jmp sst_LBB63_22
sst_LBB63_15:
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        lea rbx, [game_citem]
        mov rdi, rbx
        call game_strlen
        cmp eax, 2
        push 2
        pop r14
        cmovl r14d, eax
        lea r15, [game_srscan.requests+3]
sst_LBB63_16:
        test r12, r12
        je sst_LBB63_19
        mov rdi, rbx
        mov rsi, r15
        mov edx, r14d
        call game_strncmp
        test eax, eax
        je sst_LBB63_20
        inc r12
        add r15, 3
        jmp sst_LBB63_16
sst_LBB63_19:
        lea rdi, [sst_L_str_179]
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_prout
sst_LBB63_20:
        add r12d, 11
sst_LBB63_21:
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        push 1
        pop rdi
        call game_skip
        mov al, 1
        mov dword[rbp - 64], eax
        mov dword[rbp - 68], 0
        mov byte[rbp - 41], 1
sst_LBB63_22:
        mov dword[rbp - 60], 0
        jmp sst_LBB63_23
sst_LBB63_8:
        push 1
        pop rdx
sst_LBB63_10:
        imul rcx, rcx, 36
        lea rsi, [game_starch]
        add rsi, rcx
        mov dword[rsi + 4*rax], edx
        mov dword[rbp - 60], 0
        jmp sst_LBB63_11
sst_LBB63_86:
        lea rdi, [sst_L_str_174]
        call game_prout
        mov al, 1
        mov dword[rbp - 60], eax
sst_LBB63_11:
        call game_scan
        lea rdi, [sst_L_str_176]
        call game_isit
        test eax, eax
        sete byte[rbp - 41]
        lea rdi, [sst_L_str_147]
        call game_isit
        and dword[game_linecount], 0
        mov dword[rbp - 68], eax
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        lea rdi, [sst_L_str_177]
        call game_prout
        mov dword[rbp - 64], 0
        xor r12d, r12d
sst_LBB63_23:
        push 1
        pop r14
        lea rax, [game_quad+21]
        mov qword[rbp - 88], rax
        lea rax, [game_quad+12]
        mov qword[rbp - 80], rax
        mov qword[rbp - 56], r12
sst_LBB63_24:
        cmp r14, 11
        je sst_LBB63_84
        test r12d, r12d
        mov rbx, r14
        cmove r12d, r14d
        cmp byte[rbp - 64], 0
        je sst_LBB63_26
sst_LBB63_43:
        cmp byte[rbp - 68], 0
        je sst_LBB63_44
sst_LBB63_82:
        mov r12, qword[rbp - 56]
        mov r14, rbx
        jmp sst_LBB63_83
sst_LBB63_26:
        cmp dword[game_coordfixed], 0
        je sst_LBB63_35
        push 11
        pop r14
        sub r14d, ebx
        xor edi, edi
        lea rsi, [sst_L_str_180]
        mov edx, r14d
        xor eax, eax
        call game_fprintf
        push 1
        pop r15
        push -110
        pop r13
sst_LBB63_28:
        test r13, r13
        je sst_LBB63_43
        cmp byte[rbp - 60], 0
        je sst_LBB63_32
        mov eax, r14d
        sub eax, dword[game_a+44]
        mov ecx, eax
        neg ecx
        cmovs ecx, eax
        cmp ecx, 1
        jg sst_LBB63_33
        mov eax, r15d
        sub eax, dword[game_a+40]
        mov ecx, eax
        neg ecx
        cmovs ecx, eax
        cmp ecx, 1
        jg sst_LBB63_33
sst_LBB63_32:
        mov rax, qword[rbp - 88]
        movsx edx, byte[rax + r13 + 110]
        xor edi, edi
        lea rsi, [sst_L_str_181]
        xor eax, eax
        call game_fprintf
        jmp sst_LBB63_34
sst_LBB63_33:
        xor edi, edi
        lea rsi, [sst_L_str_182]
        xor eax, eax
        call game_fprintf
sst_LBB63_34:
        add r13, 11
        inc r15d
        jmp sst_LBB63_28
sst_LBB63_44:
        cmp r12d, 10
        je sst_LBB63_81
        cmp r12d, 2
        mov r14, rbx
        je sst_LBB63_57
        cmp r12d, 3
        je sst_LBB63_69
        cmp r12d, 4
        je sst_LBB63_70
        cmp r12d, 5
        je sst_LBB63_75
        cmp r12d, 6
        je sst_LBB63_76
        cmp r12d, 7
        je sst_LBB63_77
        cmp r12d, 8
        je sst_LBB63_79
        cmp r12d, 9
        je sst_LBB63_80
        cmp r12d, 1
        jne sst_LBB63_54
        movsd xmm0, qword[game_d+1072]
        xor edi, edi
        lea rsi, [sst_L_str_183]
        jmp sst_LBB63_56
sst_LBB63_35:
        xor edi, edi
        lea rsi, [sst_L_str_180]
        mov edx, ebx
        xor eax, eax
        call game_fprintf
        push -10
        pop r14
sst_LBB63_36:
        test r14, r14
        je sst_LBB63_43
        cmp byte[rbp - 60], 0
        je sst_LBB63_40
        mov eax, ebx
        sub eax, dword[game_a+40]
        mov ecx, eax
        neg ecx
        cmovs ecx, eax
        cmp ecx, 1
        jg sst_LBB63_41
        mov eax, dword[game_a+44]
        mov ecx, r14d
        sub ecx, eax
        add ecx, 11
        mov eax, ecx
        neg eax
        cmovs eax, ecx
        cmp eax, 1
        jg sst_LBB63_41
sst_LBB63_40:
        mov rax, qword[rbp - 80]
        movsx edx, byte[rax + r14 + 10]
        xor edi, edi
        lea rsi, [sst_L_str_181]
        xor eax, eax
        call game_fprintf
        jmp sst_LBB63_42
sst_LBB63_41:
        xor edi, edi
        lea rsi, [sst_L_str_182]
        xor eax, eax
        call game_fprintf
sst_LBB63_42:
        inc r14
        jmp sst_LBB63_36
sst_LBB63_77:
        mov edx, dword[game_a+24]
        xor edi, edi
        lea rsi, [sst_L_str_197]
        jmp sst_LBB63_78
sst_LBB63_57:
        cmp dword[game_a+20], 68
        je sst_LBB63_65
        call game_newcnd
        mov eax, dword[game_a+20]
        cmp eax, 68
        je sst_LBB63_65
        cmp eax, 71
        mov r12, qword[rbp - 56]
        je sst_LBB63_63
        cmp eax, 89
        je sst_LBB63_64
        cmp eax, 82
        mov rdx, qword[rbp - 96]
        jne sst_LBB63_66
        lea rdx, [sst_L_str_184]
        jmp sst_LBB63_66
sst_LBB63_80:
        mov edx, dword[game_d+4]
        xor edi, edi
        lea rsi, [sst_L_str_203]
sst_LBB63_78:
        xor eax, eax
        call game_fprintf
        jmp sst_LBB63_54
sst_LBB63_79:
        xor edi, edi
        lea rsi, [sst_L_str_198]
        xor eax, eax
        call game_fprintf
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_a+328]
        lea rsi, [sst_L_str_201]
        lea rax, [sst_L_str_200]
        cmovne rsi, rax
        cmovp rsi, rax
        ucomisd xmm0, qword[game_damage+64]
        lea rax, [sst_L_str_199]
        cmovne rsi, rax
        cmovp rsi, rax
        xor edi, edi
        xor eax, eax
        call game_fprintf
        movsd xmm0, qword[game_a+320]
        movapd xmm1, xmm0
        mulsd xmm1, qword[sst_LCPI63_0]
        divsd xmm1, qword[game_a+288]
        addsd xmm1, qword[sst_LCPI63_1]
        cvttsd2si edx, xmm1
        xor edi, edi
        lea rsi, [sst_L_str_202]
        mov al, 1
        call game_fprintf
        jmp sst_LBB63_54
sst_LBB63_70:
        xor edi, edi
        lea rsi, [sst_L_str_191]
        xor eax, eax
        call game_fprintf
        movsd xmm0, qword[game_damage+40]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        mov r12, qword[rbp - 56]
        jne sst_LBB63_71
        jnp sst_LBB63_74
sst_LBB63_71:
        cmp dword[game_a+20], 68
        jne sst_LBB63_73
        xor edi, edi
        lea rsi, [sst_L_str_192]
        jmp sst_LBB63_68
sst_LBB63_76:
        movsd xmm0, qword[game_a+312]
        xor edi, edi
        lea rsi, [sst_L_str_196]
        jmp sst_LBB63_56
sst_LBB63_75:
        movsd xmm0, qword[game_a+336]
        xor edi, edi
        lea rsi, [sst_L_str_195]
sst_LBB63_56:
        mov al, 1
        call game_fprintf
        jmp sst_LBB63_54
sst_LBB63_81:
        movsd xmm0, qword[game_d+1088]
        xor edi, edi
        lea rsi, [sst_L_str_204]
        mov al, 1
        call game_fprintf
        jmp sst_LBB63_82
sst_LBB63_69:
        xor edi, edi
        lea rsi, [sst_L_str_190]
        xor eax, eax
        call game_fprintf
        mov esi, dword[game_a+32]
        mov edx, dword[game_a+36]
        xor edi, edi
        call game_cramlc
        push 44
        pop rdi
        call game_putchar
        mov esi, dword[game_a+40]
        mov edx, dword[game_a+44]
        xor edi, edi
        call game_cramlc
sst_LBB63_54:
        mov r12, qword[rbp - 56]
sst_LBB63_83:
        push 1
        pop rdi
        call game_skip
        inc r14
        dec qword[rbp - 88]
        add qword[rbp - 80], 11
        test r12d, r12d
        je sst_LBB63_24
        jmp sst_LBB63_85
sst_LBB63_65:
        lea rdx, [sst_L_str_187]
        mov r12, qword[rbp - 56]
sst_LBB63_66:
        xor edi, edi
        lea rsi, [sst_L_str_188]
        mov qword[rbp - 96], rdx
        xor eax, eax
        call game_fprintf
        cmp dword[game_a+180], 0
        je sst_LBB63_83
        xor edi, edi
        lea rsi, [sst_L_str_189]
        jmp sst_LBB63_68
sst_LBB63_74:
        xor edi, edi
        lea rsi, [sst_L_str_194]
sst_LBB63_68:
        xor eax, eax
        call game_fprintf
        jmp sst_LBB63_83
sst_LBB63_73:
        movsd xmm0, qword[game_a+352]
        xor edi, edi
        lea rsi, [sst_L_str_193]
        mov al, 1
        call game_fprintf
        jmp sst_LBB63_83
sst_LBB63_63:
        lea rdx, [sst_L_str_185]
        jmp sst_LBB63_66
sst_LBB63_64:
        lea rdx, [sst_L_str_186]
        jmp sst_LBB63_66
sst_LBB63_84:
        cmp byte[rbp - 41], 0
        je sst_LBB63_87
sst_LBB63_85:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB63_87:
        push 1
        pop rdi
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_chart
        align 8
sst_LCPI64_0:
        dq 0x3fe0000000000000
sst_LCPI64_6:
        dq 0x3ff0000000000000
sst_LCPI64_7:
        dq 0x4024000000000000
sst_LCPI64_8:
        dq 0x3ddb7cdfd9d7bdbb
sst_LCPI64_9:
        dq 0x4018000000000000
        align 16
sst_LCPI64_1:
        dq 0x3fe0000000000000
        dq 0x3fe0000000000000
sst_LCPI64_2:
        dd 4294967287
        dd 4294967287
        dd 4294967285
        dd 4294967285
sst_LCPI64_3:
        dd 2147483648
        dd 2147483648
        dd 2147483648
        dd 2147483648
sst_LCPI64_4:
        dd 2147483639
        dd 2147483639
        dd 2147483637
        dd 2147483637
sst_LCPI64_5:
        dq 0x3fb999999999999a
        dq 0x3fb999999999999a
game_eta:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        movsd xmm0, qword[game_damage+88]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB64_1
        jnp sst_LBB64_2
sst_LBB64_1:
        lea rdi, [sst_L_str_205]
        call game_prout
sst_LBB64_33:
        push 1
        pop rdi
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_skip
sst_LBB64_2:
        call game_scan
        mov ebx, eax
        cmp eax, 2
        je sst_LBB64_4
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        lea rdi, [sst_L_str_206]
        call game_proutn
        call game_scan
        cmp eax, 2
        jne sst_LBB64_31
sst_LBB64_4:
        movsd xmm0, qword[game_aaitem]
        movsd qword[rbp - 64], xmm0
        call game_scan
        cmp eax, 2
        jne sst_LBB64_31
        movsd xmm0, qword[rbp - 64]
        addsd xmm0, qword[sst_LCPI64_0]
        cvttsd2si r14d, xmm0
        movsd xmm0, qword[game_aaitem]
        addsd xmm0, qword[sst_LCPI64_0]
        cvttsd2si r15d, xmm0
        call game_scan
        movd xmm2, r15d
        movd xmm0, r14d
        cmp eax, 2
        jne sst_LBB64_8
        movdqa dqword[rbp - 112], xmm2
        movdqa dqword[rbp - 64], xmm0
        movsd xmm0, qword[game_aaitem]
        movapd dqword[rbp - 96], xmm0
        call game_scan
        cmp eax, 2
        jne sst_LBB64_31
        movapd xmm0, dqword[rbp - 96]
        movhpd xmm0, qword[game_aaitem]
        addpd xmm0, dqword[sst_LCPI64_1]
        cvttpd2dq xmm0, xmm0
        movapd xmm2, dqword[rbp - 64]
        unpcklps xmm2, dqword[rbp - 112]
        jmp sst_LBB64_9
sst_LBB64_8:
        movsd xmm1, qword[game_a+32]
        punpckldq xmm0, xmm2
        movapd xmm2, xmm1
sst_LBB64_9:
        movapd xmm1, xmm2
        shufps xmm1, xmm0, 17
        paddd xmm1, dqword[sst_LCPI64_2]
        pxor xmm1, dqword[sst_LCPI64_3]
        pcmpgtd xmm1, dqword[sst_LCPI64_4]
        movmskps eax, xmm1
        cmp eax, 15
        je sst_LBB64_10
sst_LBB64_31:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_huh
sst_LBB64_10:
        movq xmm1, qword[game_a+32]
        movapd dqword[rbp - 64], xmm2
        psubd xmm2, xmm1
        cvtdq2pd xmm1, xmm2
        movq xmm2, qword[game_a+40]
        psubd xmm0, xmm2
        cvtdq2pd xmm2, xmm0
        mulpd xmm2, dqword[sst_LCPI64_5]
        addpd xmm2, xmm1
        mulpd xmm2, xmm2
        movapd xmm0, xmm2
        unpckhpd xmm0, xmm2
        addsd xmm0, xmm2
        call sqrt
        movsd qword[game_a+360], xmm0
        cmp ebx, 2
        je sst_LBB64_13
        lea rdi, [sst_L_str_207]
sst_LBB64_12:
        call game_prout
sst_LBB64_13:
        and dword[game_linecount], 0
        lea r14, [game_line]
        mov qword[game_linep], r14
        mov byte[game_line], 0
        lea rdi, [sst_L_str_208]
        call game_proutn
        call game_scan
        cmp eax, 2
        sete r13b
        je sst_LBB64_14
        and dword[game_linecount], 0
        mov qword[game_linep], r14
        mov byte[game_line], 0
        lea rdi, [sst_L_str_210]
        call game_proutn
        call game_scan
        lea rdi, [sst_L_str_211]
        cmp eax, 2
        jne sst_LBB64_12
        movsd xmm2, qword[game_aaitem]
        movsd xmm0, qword[sst_LCPI64_6]
        ucomisd xmm0, xmm2
        ja sst_LBB64_31
        ucomisd xmm2, qword[sst_LCPI64_7]
        ja sst_LBB64_31
        jmp sst_LBB64_20
sst_LBB64_14:
        movsd xmm0, qword[game_aaitem]
        movsd xmm1, qword[game_d+1072]
        movapd xmm2, xmm0
        subsd xmm2, xmm1
        cmpltsd xmm1, xmm0
        andpd xmm2, xmm1
        andnpd xmm1, xmm0
        orpd xmm1, xmm2
        movsd xmm0, qword[sst_LCPI64_8]
        ucomisd xmm0, xmm1
        jae sst_LBB64_16
        movsd xmm0, qword[game_a+360]
        mulsd xmm0, qword[sst_LCPI64_7]
        divsd xmm0, xmm1
        call sqrt
        mulsd xmm0, qword[sst_LCPI64_7]
        call floor
        movapd xmm2, xmm0
        addsd xmm2, qword[sst_LCPI64_6]
        movsd xmm0, qword[sst_LCPI64_7]
        divsd xmm2, xmm0
        ucomisd xmm2, xmm0
        jbe sst_LBB64_18
sst_LBB64_16:
        lea rdi, [sst_L_str_209]
        call game_prout
        and dword[game_linecount], 0
        mov qword[game_linep], r14
        mov byte[game_line], 0
sst_LBB64_17:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB64_18:
        movsd xmm0, qword[sst_LCPI64_6]
        ucomisd xmm0, xmm2
        jbe sst_LBB64_20
        movapd xmm2, xmm0
sst_LBB64_20:
        movdqa xmm1, dqword[rbp - 64]
        pshufd xmm0, xmm1, 85
        movd dword[rbp - 72], xmm0
        movd dword[rbp - 68], xmm1
        movsd xmm1, qword[sst_LCPI64_7]
        push 1
        pop r12
        lea r15, [sst_L_str_116]
sst_LBB64_21:
        and dword[game_linecount], 0
        mov qword[game_linep], r14
        mov byte[game_line], 0
        movsd xmm0, qword[game_a+360]
        movapd xmm3, xmm0
        mulsd xmm3, xmm1
        movsd qword[rbp - 64], xmm3
        mulsd xmm0, xmm2
        mulsd xmm0, xmm2
        movsd qword[rbp - 112], xmm2
        mulsd xmm0, xmm2
        movsd xmm1, qword[game_a+328]
        addsd xmm1, qword[sst_LCPI64_6]
        mulsd xmm1, xmm0
        ucomisd xmm1, qword[game_a+312]
        movsd qword[rbp - 96], xmm1
        jae sst_LBB64_22
        lea rdi, [sst_L_str_217]
        call game_proutn
sst_LBB64_36:
        movsd xmm0, qword[rbp - 112]
        mulsd xmm0, xmm0
        movsd xmm1, qword[rbp - 64]
        divsd xmm1, xmm0
        movsd qword[rbp - 64], xmm1
        lea rdi, [sst_L_str_218]
        call game_proutn
        movsd xmm0, qword[game_a+312]
        subsd xmm0, qword[rbp - 96]
        mov edi, r12d
        mov esi, r12d
        call game_cramf
        mov rdi, r15
        call game_prout
        lea rdi, [sst_L_str_219]
        mov ebx, r12d
        test r13b, 1
        je sst_LBB64_39
        movsd xmm0, qword[rbp - 112]
        ucomisd xmm0, qword[sst_LCPI64_6]
        lea rdi, [sst_L_str_220]
        jne sst_LBB64_38
        jnp sst_LBB64_40
sst_LBB64_38:
        lea rdi, [sst_L_str_221]
        call game_proutn
        movsd xmm0, qword[rbp - 112]
        mov edi, r12d
        push 2
        pop rbx
        mov esi, ebx
        call game_cramf
        mov edi, r12d
        call game_skip
        lea rdi, [sst_L_str_222]
sst_LBB64_39:
        call game_proutn
        movsd xmm0, qword[game_d+1072]
        addsd xmm0, qword[rbp - 64]
        mov edi, r12d
        mov esi, ebx
        call game_cramf
        mov rdi, r15
sst_LBB64_40:
        call game_prout
        movsd xmm1, qword[rbp - 64]
        ucomisd xmm1, qword[game_d+1088]
        jbe sst_LBB64_42
        lea rdi, [sst_L_str_223]
        call game_prout
        movsd xmm1, qword[rbp - 64]
sst_LBB64_42:
        movsd xmm0, qword[rbp - 112]
        ucomisd xmm0, qword[sst_LCPI64_9]
        jbe sst_LBB64_44
        lea rdi, [sst_L_str_224]
        call game_prout
        movsd xmm1, qword[rbp - 64]
sst_LBB64_44:
        cmp dword[game_a+172], 1
        movsd xmm0, qword[game_d+1072]
        jne sst_LBB64_47
        mov eax, dword[rbp - 72]
        cmp dword[game_d+820], eax
        jne sst_LBB64_47
        mov eax, dword[rbp - 68]
        cmp dword[game_d+816], eax
        jne sst_LBB64_47
        addsd xmm1, xmm0
        ucomisd xmm1, qword[game_future+56]
        jbe sst_LBB64_49
        jmp sst_LBB64_52
sst_LBB64_22:
        lea rdi, [sst_L_str_212]
        call game_prout
        movsd xmm0, qword[rbp - 96]
        mov edi, r12d
        mov esi, r12d
        call game_cramf
        lea rdi, [sst_L_str_213]
        call game_proutn
        movsd xmm0, qword[game_a+328]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB64_23
        jnp sst_LBB64_24
sst_LBB64_23:
        movsd xmm0, qword[game_a+312]
        addsd xmm0, xmm0
        movsd xmm1, qword[rbp - 96]
        ucomisd xmm1, xmm0
        jbe sst_LBB64_34
sst_LBB64_24:
        test r13b, 1
        jne sst_LBB64_17
        jmp sst_LBB64_25
sst_LBB64_47:
        addsd xmm1, xmm0
sst_LBB64_49:
        ucomisd xmm1, qword[game_future+40]
        jbe sst_LBB64_25
        mov eax, dword[rbp - 72]
        cmp dword[game_a+220], eax
        jne sst_LBB64_25
        mov eax, dword[rbp - 68]
        cmp dword[game_a+216], eax
        jne sst_LBB64_25
sst_LBB64_52:
        lea rdi, [sst_L_str_225]
        call game_prout
sst_LBB64_25:
        lea rdi, [sst_L_str_214]
        call game_proutn
        call game_scan
        cmp eax, 2
        jne sst_LBB64_32
        movsd xmm2, qword[game_aaitem]
        movsd xmm0, qword[sst_LCPI64_6]
        ucomisd xmm0, xmm2
        movsd xmm1, qword[sst_LCPI64_7]
        ja sst_LBB64_31
        xor r13d, r13d
        ucomisd xmm2, xmm1
        jbe sst_LBB64_21
        jmp sst_LBB64_31
sst_LBB64_34:
        lea rdi, [sst_L_str_215]
        call game_prout
        lea rdi, [sst_L_str_216]
        call game_proutn
        movsd xmm0, qword[rbp - 96]
        mulsd xmm0, qword[sst_LCPI64_0]
        movsd qword[rbp - 96], xmm0
        jmp sst_LBB64_36
sst_LBB64_32:
        and dword[game_linecount], 0
        mov qword[game_linep], r14
        mov byte[game_line], 0
        jmp sst_LBB64_33
        align 8
sst_LCPI65_0:
        dq 0x40a20e0000000000
game_cloak:
        push rbp
        mov rbp, rsp
        cmp dword[game_a+28], 70
        jne sst_LBB65_2
        lea rdi, [sst_L_str_226]
sst_LBB65_7:
        pop rbp
        jmp game_prout
sst_LBB65_2:
        call game_scan
        cmp eax, 2
        je sst_LBB65_33
        cmp eax, 1
        jne sst_LBB65_8
        lea rdi, [sst_L_str_227]
        call game_isit
        test eax, eax
        je sst_LBB65_10
        cmp dword[game_a+180], 0
        je sst_LBB65_23
        lea rdi, [sst_L_str_228]
        jmp sst_LBB65_7
sst_LBB65_8:
        cmp dword[game_a+180], 0
        je sst_LBB65_21
sst_LBB65_9:
        lea rdi, [sst_L_str_232]
        call game_proutn
        call game_ja
        test eax, eax
        jne sst_LBB65_12
        jmp sst_LBB65_33
sst_LBB65_10:
        lea rdi, [sst_L_str_229]
        call game_isit
        test eax, eax
        je sst_LBB65_25
        cmp dword[game_a+180], 0
        je sst_LBB65_28
sst_LBB65_12:
        cmp dword[game_a+156], 0
        je sst_LBB65_16
        movsd xmm0, qword[game_d+1072]
        ucomisd xmm0, qword[sst_LCPI65_0]
        jb sst_LBB65_16
        cmp dword[game_a+192], 0
        jne sst_LBB65_16
        lea rdi, [sst_L_str_233]
        call game_prout
        call game_ja
        test eax, eax
        je sst_LBB65_33
sst_LBB65_16:
        lea rdi, [sst_L_str_234]
        call game_prout
        and dword[game_a+180], 0
sst_LBB65_17:
        cmp dword[game_a+156], 0
        je sst_LBB65_33
        movsd xmm0, qword[game_d+1072]
        ucomisd xmm0, qword[sst_LCPI65_0]
        jb sst_LBB65_33
        cmp dword[game_a+192], 0
        jne sst_LBB65_33
        lea rdi, [sst_L_str_235]
        call game_prout
        inc dword[game_a+188]
        mov dword[game_a+192], 1
        jmp sst_LBB65_33
sst_LBB65_21:
        lea rdi, [sst_L_str_231]
        call game_proutn
        call game_ja
        test eax, eax
        je sst_LBB65_33
        cmp dword[game_a+180], 0
        jne sst_LBB65_9
sst_LBB65_23:
        movsd xmm0, qword[game_damage+128]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB65_24
        jnp sst_LBB65_26
sst_LBB65_24:
        lea rdi, [sst_L_str_236]
        jmp sst_LBB65_7
sst_LBB65_25:
        pop rbp
        jmp game_huh
sst_LBB65_26:
        cmp dword[game_a+20], 68
        jne sst_LBB65_29
        lea rdi, [sst_L_str_237]
        jmp sst_LBB65_7
sst_LBB65_28:
        lea rdi, [sst_L_str_230]
        jmp sst_LBB65_7
sst_LBB65_29:
        movsd xmm0, qword[game_d+1072]
        ucomisd xmm0, qword[sst_LCPI65_0]
        jb sst_LBB65_32
        cmp dword[game_a+192], 0
        jne sst_LBB65_32
        lea rdi, [sst_L_str_238]
        call game_prout
        lea rdi, [sst_L_str_239]
        call game_prout
        lea rdi, [sst_L_str_240]
        call game_proutn
        call game_ja
        test eax, eax
        je sst_LBB65_33
sst_LBB65_32:
        lea rdi, [sst_L_str_241]
        call game_prout
        mov dword[game_a+184], 1
        jmp sst_LBB65_17
sst_LBB65_33:
        pop rbp
        ret
        align 8
sst_LCPI66_0:
        dq 0xc049000000000000
game_sheild:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        and dword[game_a+84], 0
        cmp edi, 2
        jne sst_LBB66_1
sst_LBB66_14:
        movsd xmm0, qword[game_a+328]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB66_15
        jnp sst_LBB66_16
sst_LBB66_15:
        lea rdi, [sst_L_str_250]
        jmp sst_LBB66_5
sst_LBB66_1:
        call game_scan
        cmp eax, 1
        jne sst_LBB66_8
        lea rdi, [sst_L_str_242]
        call game_isit
        test eax, eax
        jne sst_LBB66_24
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        movsd xmm0, qword[game_damage+64]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB66_4
        jp sst_LBB66_4
        lea rdi, [sst_L_str_244]
        call game_isit
        test eax, eax
        jne sst_LBB66_14
        lea rdi, [sst_L_str_245]
        call game_isit
        test eax, eax
        jne sst_LBB66_20
sst_LBB66_8:
        lea rdi, [sst_L_str_246]
        call game_proutn
        call game_ja
        test eax, eax
        jne sst_LBB66_23
        movsd xmm1, qword[game_damage+64]
        xorpd xmm0, xmm0
        ucomisd xmm1, xmm0
        jne sst_LBB66_4
        jnp sst_LBB66_10
sst_LBB66_4:
        lea rdi, [sst_L_str_243]
        jmp sst_LBB66_5
sst_LBB66_16:
        mov rax, 4607182418800017408
        mov qword[game_a+328], rax
        mov dword[game_a+104], 1
        cmp dword[game_a+20], 68
        je sst_LBB66_18
        movsd xmm0, qword[game_a+312]
        addsd xmm0, qword[sst_LCPI66_0]
        movsd qword[game_a+312], xmm0
sst_LBB66_18:
        lea rdi, [sst_L_str_251]
        call game_prout
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_a+312]
        jae sst_LBB66_39
        mov dword[game_a+84], 1
        jmp sst_LBB66_38
sst_LBB66_39:
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_252]
        call game_prout
        push 3
        pop rdi
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_finish
sst_LBB66_10:
        movsd xmm1, qword[game_a+328]
        ucomisd xmm1, xmm0
        jne sst_LBB66_11
        jnp sst_LBB66_13
sst_LBB66_11:
        lea rdi, [sst_L_str_248]
        call game_proutn
        call game_ja
        test eax, eax
        je sst_LBB66_12
sst_LBB66_20:
        movsd xmm0, qword[game_a+328]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB66_22
        jp sst_LBB66_22
        lea rdi, [sst_L_str_253]
        jmp sst_LBB66_5
sst_LBB66_13:
        lea rdi, [sst_L_str_249]
        call game_proutn
        call game_ja
        test eax, eax
        jne sst_LBB66_14
sst_LBB66_12:
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        jmp sst_LBB66_38
sst_LBB66_22:
        and qword[game_a+328], 0
        push 1
        pop rbx
        mov dword[game_a+104], ebx
        lea rdi, [sst_L_str_254]
        call game_prout
        mov dword[game_a+84], ebx
        jmp sst_LBB66_38
sst_LBB66_5:
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_prout
sst_LBB66_23:
        lea rdi, [sst_L_str_247]
        call game_proutn
sst_LBB66_24:
        call game_scan
        and dword[game_linecount], 0
        lea rcx, [game_line]
        mov qword[game_linep], rcx
        mov byte[game_line], 0
        cmp eax, 2
        jne sst_LBB66_23
        movsd xmm0, qword[game_aaitem]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB66_26
        jp sst_LBB66_26
sst_LBB66_38:
        add rsp, 8
        pop rbx
        pop rbp
        ret
sst_LBB66_26:
        movsd xmm1, qword[game_a+312]
        ucomisd xmm0, xmm1
        jbe sst_LBB66_28
        lea rdi, [sst_L_str_255]
        jmp sst_LBB66_5
sst_LBB66_28:
        mov dword[game_a+84], 1
        movsd xmm2, qword[game_a+320]
        addsd xmm2, xmm0
        ucomisd xmm2, qword[game_a+288]
        jae sst_LBB66_29
        xorpd xmm3, xmm3
        ucomisd xmm3, xmm0
        jbe sst_LBB66_35
        subsd xmm1, xmm0
        ucomisd xmm1, qword[game_a+280]
        jbe sst_LBB66_35
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_258]
        call game_prout
        lea rdi, [sst_L_str_259]
        call game_prout
        lea rdi, [sst_L_str_260]
        call game_prout
        and dword[game_a+84], 0
        jmp sst_LBB66_38
sst_LBB66_29:
        lea rdi, [sst_L_str_256]
        call game_prout
        movsd xmm1, qword[game_a+320]
        movsd xmm2, qword[game_aaitem]
        addsd xmm2, xmm1
        movsd xmm0, qword[game_a+288]
        ucomisd xmm2, xmm0
        jbe sst_LBB66_31
        lea rdi, [sst_L_str_257]
        call game_prout
        movsd xmm0, qword[game_a+288]
        movsd xmm1, qword[game_a+320]
sst_LBB66_31:
        movapd xmm2, xmm0
        subsd xmm2, xmm1
        movsd xmm1, qword[game_a+312]
        subsd xmm1, xmm2
        movsd qword[game_a+312], xmm1
        movsd qword[game_a+320], xmm0
        jmp sst_LBB66_38
sst_LBB66_35:
        ucomisd xmm3, xmm2
        jbe sst_LBB66_37
        lea rdi, [sst_L_str_261]
        call game_prout
        movsd xmm0, qword[game_a+320]
        addsd xmm0, qword[game_a+312]
        movsd qword[game_a+312], xmm0
        and qword[game_a+320], 0
        jmp sst_LBB66_38
sst_LBB66_37:
        lea rdi, [sst_L_str_262]
        call game_proutn
        movsd xmm0, qword[game_aaitem]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        lea rax, [sst_L_str_263]
        lea rdi, [sst_L_str_264]
        cmova rdi, rax
        call game_prout
        movsd xmm0, qword[game_aaitem]
        movsd xmm1, qword[game_a+320]
        addsd xmm1, xmm0
        movsd qword[game_a+320], xmm1
        movsd xmm1, qword[game_a+312]
        subsd xmm1, xmm0
        movsd qword[game_a+312], xmm1
        jmp sst_LBB66_38
        align 8
sst_LCPI67_0:
        dq 0x4024000000000000
sst_LCPI67_1:
        dq 0x4014000000000000
sst_LCPI67_2:
        dq 0x4039000000000000
sst_LCPI67_3:
        dq 0x4034000000000000
sst_LCPI67_4:
        dq 0x402e000000000000
sst_LCPI67_5:
        dq 0x3ff0000000000000
game_ram:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov ebx, ecx
        mov r15d, edx
        mov r14d, esi
        mov r12d, edi
        lea rdi, [sst_L_str_265]
        call game_proutn
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_266]
        call game_prout
        push 2
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_36]
        call game_proutn
        call game_crmshp
        cmp r14d, 67
        je sst_LBB67_6
        cmp r14d, 84
        je sst_LBB67_8
        cmp r14d, 83
        je sst_LBB67_7
        cmp r14d, 82
        jne sst_LBB67_4
        movsd xmm0, qword[sst_LCPI67_4]
        jmp sst_LBB67_9
sst_LBB67_8:
        movsd xmm0, qword[sst_LCPI67_1]
        jmp sst_LBB67_9
sst_LBB67_7:
        movsd xmm0, qword[sst_LCPI67_2]
        jmp sst_LBB67_9
sst_LBB67_6:
        movsd xmm0, qword[sst_LCPI67_3]
        jmp sst_LBB67_9
sst_LBB67_4:
        movsd xmm0, qword[sst_LCPI67_0]
sst_LBB67_9:
        movsd qword[rbp - 40], xmm0
        test r12d, r12d
        lea rax, [sst_L_str_268]
        lea rdi, [sst_L_str_267]
        cmove rdi, rax
        call game_proutn
        push 2
        pop rdx
        xor edi, edi
        mov esi, r14d
        mov ecx, r15d
        mov r8d, ebx
        call game_crmena
        test r12d, r12d
        je sst_LBB67_11
        lea rdi, [sst_L_str_269]
        call game_proutn
sst_LBB67_11:
        push 1
        pop r12
        mov edi, r12d
        call game_skip
        mov ecx, dword[game_a+40]
        mov r8d, dword[game_a+44]
        mov edi, r15d
        mov esi, ebx
        mov edx, r14d
        call game_deadkl
        lea rdi, [sst_L_str_36]
        call game_proutn
        call game_crmshp
        lea rdi, [sst_L_str_270]
        call game_prout
        call game_Rand
        mulsd xmm0, qword[sst_LCPI67_3]
        addsd xmm0, qword[sst_LCPI67_0]
        cvttsd2si ebx, xmm0
        lea rdi, [sst_L_str_271]
        call game_proutn
        mov edi, ebx
        mov esi, r12d
        call game_crami
        lea rdi, [sst_L_str_272]
        call game_prout
        add dword[game_a+72], ebx
        push 1
        pop rbx
        lea r14, [game_damage]
        xorpd xmm0, xmm0
sst_LBB67_12:
        cmp rbx, 14
        je sst_LBB67_16
        cmp rbx, 17
        je sst_LBB67_17
        ucomisd xmm0, qword[r14 + 8*rbx]
        ja sst_LBB67_16
        lea r15, [8*rbx]
        call game_Rand
        mulsd xmm0, qword[rbp - 40]
        addsd xmm0, qword[sst_LCPI67_5]
        mulsd xmm0, qword[game_a+400]
        addsd xmm0, qword[game_a+376]
        addsd xmm0, qword[r15 + r14]
        movsd qword[r15 + r14], xmm0
        xorpd xmm0, xmm0
sst_LBB67_16:
        inc rbx
        jmp sst_LBB67_12
sst_LBB67_17:
        and qword[game_a+328], 0
        cmp dword[game_d+4], 0
        je sst_LBB67_19
        push 2
        pop rdi
        call game_pause
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp game_dreprt
sst_LBB67_19:
        xor edi, edi
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp game_finish
        align 16
sst_LCPI68_0:
        dd 1
        dd 4294967295
        db 4 dup 0
        db 4 dup 0
sst_LCPI68_1:
        dq 0x46293e5939a08cea
        dq 0x46293e5939a08cea
game_deadkl:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, edx
        mov r14d, esi
        mov r15d, edi
        push 1
        pop r13
        push 2
        pop rbx
        mov edi, r13d
        mov esi, edx
        mov edx, ebx
        call game_crmena
        cmp r12d, 84
        je sst_LBB68_3
        cmp r12d, 82
        jne sst_LBB68_4
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rax, rax, 36
        lea rdx, [game_d]
        add rdx, rax
        add dword[rdx + 4*rcx + 492], -10
        dec dword[game_a+156]
        movq xmm0, qword[game_d+828]
        paddd xmm0, dqword[sst_LCPI68_0]
        movq qword[game_d+828], xmm0
        jmp sst_LBB68_17
sst_LBB68_3:
        and dword[game_a+224], 0
sst_LBB68_17:
        lea rdi, [sst_L_str_281]
        call game_prout
        movsxd rax, r15d
        movsxd rcx, r14d
        imul rax, rax, 11
        lea rdx, [game_quad]
        add rdx, rax
        mov byte[rcx + rdx], 46
        mov eax, dword[game_d+4]
        test eax, eax
        je sst_LBB68_29
        mov ecx, dword[game_d+8]
        lea eax, [rax + 4*rcx]
        cvtsi2sd xmm0, eax
        movsd xmm1, qword[game_d+1080]
        divsd xmm1, xmm0
        movsd qword[game_d+1088], xmm1
        cmp r12d, 84
        je sst_LBB68_29
        movsxd rax, dword[game_a+144]
        lea rcx, [game_kx]
        lea rdx, [game_ky]
sst_LBB68_20:
        lea edi, [rbx - 1]
        cmp edi, eax
        jg sst_LBB68_24
        movsxd rsi, edi
        cmp dword[rcx + 4*rsi], r15d
        jne sst_LBB68_23
        cmp dword[rdx + 4*rsi], r14d
        je sst_LBB68_24
sst_LBB68_23:
        inc ebx
        jmp sst_LBB68_20
sst_LBB68_4:
        movsxd rcx, dword[game_a+32]
        movsxd rdx, dword[game_a+36]
        imul rsi, rcx, 36
        lea rax, [game_d]
        add rsi, rax
        add dword[rsi + 4*rdx + 32], -100
        dec dword[game_a+64]
        dec dword[game_d+4]
        cmp r12d, 83
        je sst_LBB68_16
        cmp r12d, 75
        je sst_LBB68_15
        cmp r12d, 67
        jne sst_LBB68_17
        and dword[game_a+68], 0
        movsxd rsi, dword[game_d+8]
sst_LBB68_8:
        movsxd rdi, r13d
        cmp r13d, esi
        jg sst_LBB68_12
        cmp dword[rax + 4*rdi + 356], ecx
        jne sst_LBB68_11
        cmp dword[rax + 4*rdi + 400], edx
        je sst_LBB68_12
sst_LBB68_11:
        inc r13d
        jmp sst_LBB68_8
sst_LBB68_24:
        lea esi, [rax - 1]
        mov dword[game_a+144], esi
        cmp edi, esi
        jle sst_LBB68_25
sst_LBB68_28:
        and dword[rcx + 4*rax], 0
        and dword[rdx + 4*rax], 0
        lea rcx, [game_kdist]
        and qword[rcx + 8*rax], 0
        lea rcx, [game_kavgd]
        and qword[rcx + 8*rax], 0
        lea rcx, [game_kpower]
        and qword[rcx + 8*rax], 0
sst_LBB68_29:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB68_25:
        lea rdi, [game_kpower]
        lea r8, [game_kdist]
        lea r9, [game_kavgd]
sst_LBB68_26:
        lea r10d, [rbx - 1]
        cmp r10d, esi
        jg sst_LBB68_28
        movsxd r11, ebx
        mov r14d, dword[rcx + 4*r11]
        movsxd r10, r10d
        mov dword[rcx + 4*r10], r14d
        mov r14d, dword[rdx + 4*r11]
        mov dword[rdx + 4*r10], r14d
        movsd xmm0, qword[rdi + 8*r11]
        movsd qword[rdi + 8*r10], xmm0
        movsd xmm0, qword[r8 + 8*r11]
        movsd qword[r8 + 8*r10], xmm0
        movsd qword[r9 + 8*r10], xmm0
        inc ebx
        jmp sst_LBB68_26
sst_LBB68_15:
        inc dword[game_d+24]
        jmp sst_LBB68_17
sst_LBB68_16:
        and qword[game_a+172], 0
        and qword[game_d+816], 0
        and dword[game_a+148], 0
        and dword[game_d+824], 0
        mov dword[game_d+836], 1
        movdqa xmm0, dqword[sst_LCPI68_1]
        movdqa dqword[game_future+48], xmm0
        jmp sst_LBB68_17
sst_LBB68_12:
        mov ecx, dword[rax + 4*rsi + 356]
        mov dword[rax + 4*rdi + 356], ecx
        movsxd rcx, dword[game_d+8]
        mov ecx, dword[rax + 4*rcx + 400]
        mov dword[rax + 4*rdi + 400], ecx
        movsxd rcx, dword[game_d+8]
        and dword[rax + 4*rcx + 356], 0
        movsxd rcx, dword[game_d+8]
        and dword[rax + 4*rcx + 400], 0
        mov eax, dword[game_d+8]
        mov rcx, 5055640609639927018
        mov qword[game_future+16], rcx
        dec eax
        mov dword[game_d+8], eax
        je sst_LBB68_14
        cvtsi2sd xmm0, dword[game_a+8]
        movsd xmm1, qword[game_d+1072]
        movsd qword[rbp - 48], xmm1
        cvtsi2sd xmm1, eax
        divsd xmm0, xmm1
        call game_expran
        addsd xmm0, qword[rbp - 48]
        movsd qword[game_future+16], xmm0
sst_LBB68_14:
        inc dword[game_d+28]
        jmp sst_LBB68_17
        align 8
sst_LCPI69_0:
        dq 0x3fd0000000000000
sst_LCPI69_1:
        dq 0x402e000000000000
sst_LCPI69_2:
        dq 0x3fe0c152454731ee
sst_LCPI69_4:
        dq 0x3fe0000000000000
sst_LCPI69_5:
        dq 0x4059000000000000
sst_LCPI69_6:
        dq 0x4085e00000000000
sst_LCPI69_7:
        dq 0xc08f400000000000
sst_LCPI69_8:
        dq 0x4082c00000000000
sst_LCPI69_9:
        dq 0x3fa999999999999a
sst_LCPI69_10:
        dq 0x3fb999999999999a
sst_LCPI69_12:
        dq 0xbfe0000000000000
sst_LCPI69_13:
        dq 0x4004000000000000
        align 16
sst_LCPI69_3:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
sst_LCPI69_11:
        dq 0x8000000000000000
        dq 0x8000000000000000
sst_LCPI69_14:
        dq 0x4330000000000000
        dq 0x4330000000000000
sst_LCPI69_15:
        dq 0x3fe0000000000000
        dq 0x3fe0000000000000
sst_LCPI69_16:
        dd 4294967285
        dd 4294967285
        dd 4294967285
        dd 4294967285
sst_LCPI69_17:
        dd 2147483648
        dd 2147483648
        dd 2147483648
        dd 2147483648
sst_LCPI69_18:
        dd 2147483637
        dd 2147483637
        dd 2147483637
        dd 2147483637
game_torpedo:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov qword[rbp - 152], rdx
        mov ebx, esi
        mov r14d, edi
        mulsd xmm1, qword[sst_LCPI69_0]
        addsd xmm1, xmm0
        movsd xmm2, qword[sst_LCPI69_1]
        movapd xmm3, xmm2
        subsd xmm3, xmm1
        movsd xmm1, qword[sst_LCPI69_2]
        mulsd xmm3, xmm1
        movsd qword[rbp - 48], xmm3
        subsd xmm2, xmm0
        mulsd xmm2, xmm1
        movsd qword[rbp - 128], xmm2
        movapd xmm0, xmm3
        call sin
        movapd dqword[rbp - 80], xmm0
        movsd xmm0, qword[rbp - 48]
        call cos
        mov dword[rbp - 84], r14d
        cvtsi2sd xmm1, r14d
        movsd qword[rbp - 56], xmm1
        mov dword[rbp - 120], ebx
        cvtsi2sd xmm1, ebx
        movsd qword[rbp - 112], xmm1
        movapd xmm2, dqword[sst_LCPI69_3]
        movapd xmm4, dqword[rbp - 80]
        movapd xmm3, xmm4
        andpd xmm3, xmm2
        movapd xmm1, xmm0
        andpd xmm1, xmm2
        maxsd xmm1, xmm3
        divsd xmm0, xmm1
        movapd dqword[rbp - 144], xmm0
        divsd xmm4, xmm1
        movapd dqword[rbp - 80], xmm4
        push 1
        pop r15
        movsd xmm1, qword[sst_LCPI69_4]
        mov r12d, r15d
sst_LBB69_1:
        cmp r12d, 16
        je sst_LBB69_23
        movsd xmm0, qword[rbp - 56]
        subsd xmm0, qword[rbp - 80]
        movsd qword[rbp - 56], xmm0
        addsd xmm0, xmm1
        cvttsd2si r14d, xmm0
        lea eax, [r14 - 11]
        cmp eax, -10
        jb sst_LBB69_23
        movsd xmm0, qword[rbp - 112]
        addsd xmm0, qword[rbp - 144]
        movsd qword[rbp - 112], xmm0
        addsd xmm0, xmm1
        cvttsd2si ebx, xmm0
        lea eax, [rbx - 11]
        cmp eax, -10
        jb sst_LBB69_23
        cmp r12d, 9
        je sst_LBB69_6
        cmp r12d, 4
        jne sst_LBB69_7
sst_LBB69_6:
        mov edi, r15d
        call game_skip
sst_LBB69_7:
        movsd xmm0, qword[rbp - 56]
        xor edi, edi
        mov esi, r15d
        call game_cramf
        lea rdi, [sst_L_str_35]
        call game_proutn
        movsd xmm0, qword[rbp - 112]
        xor edi, edi
        mov esi, r15d
        call game_cramf
        lea rdi, [sst_L_str_273]
        call game_proutn
        mov ecx, r14d
        mov eax, ebx
        imul r13, rcx, 11
        lea rcx, [game_quad]
        add r13, rcx
        movsx ecx, byte[rax + r13]
        inc r12d
        cmp ecx, 46
        movsd xmm1, qword[sst_LCPI69_4]
        je sst_LBB69_1
        add r13, rax
        mov dword[rbp - 56], ecx
        movzx r15d, cl
        push 1
        pop r12
        mov edi, r12d
        call game_skip
        lea eax, [r15 - 69]
        cmp eax, 2
        jb sst_LBB69_34
        cmp r15d, 32
        je sst_LBB69_47
        cmp r15d, 35
        je sst_LBB69_63
        cmp r15d, 42
        je sst_LBB69_52
        cmp r15d, 63
        je sst_LBB69_64
        cmp r15d, 66
        je sst_LBB69_54
        cmp r15d, 67
        movapd xmm0, dqword[sst_LCPI69_3]
        je sst_LBB69_25
        cmp r15d, 75
        je sst_LBB69_26
        cmp r15d, 80
        je sst_LBB69_48
        cmp r15d, 82
        je sst_LBB69_26
        cmp r15d, 83
        je sst_LBB69_25
        cmp r15d, 84
        jne sst_LBB69_61
        push 1
        pop r15
        mov edi, r15d
        call game_skip
        push 84
        pop rsi
        push 2
        pop rdx
        mov edi, r15d
        mov ecx, r14d
        mov r8d, ebx
        call game_crmena
        call game_Rand
        mulsd xmm0, qword[sst_LCPI69_5]
        addsd xmm0, qword[sst_LCPI69_6]
        movsd qword[rbp - 56], xmm0
        sub r14d, dword[rbp - 84]
        cvtsi2sd xmm1, r14d
        mulsd xmm1, xmm1
        sub ebx, dword[rbp - 120]
        cvtsi2sd xmm0, ebx
        mulsd xmm0, xmm0
        addsd xmm0, xmm1
        call sqrt
        mulsd xmm0, qword[sst_LCPI69_7]
        movsd qword[rbp - 112], xmm0
        movsd xmm0, qword[rbp - 128]
        subsd xmm0, qword[rbp - 48]
        call sin
        movapd xmm1, dqword[sst_LCPI69_3]
        andpd xmm0, xmm1
        mulsd xmm0, qword[rbp - 112]
        addsd xmm0, qword[rbp - 56]
        andpd xmm0, xmm1
        ucomisd xmm0, qword[sst_LCPI69_8]
        jae sst_LBB69_67
        call game_Rand
        ucomisd xmm0, qword[sst_LCPI69_9]
        jbe sst_LBB69_70
        lea rdi, [sst_L_str_289]
        jmp sst_LBB69_24
sst_LBB69_23:
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_293]
sst_LBB69_24:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_prout
sst_LBB69_25:
        call game_Rand
        movsd xmm1, qword[sst_LCPI69_9]
        ucomisd xmm1, xmm0
        movapd xmm0, dqword[sst_LCPI69_3]
        jae sst_LBB69_62
sst_LBB69_26:
        mov eax, dword[game_a+144]
        lea rcx, [game_kx]
        lea rdx, [game_ky]
sst_LBB69_27:
        movsxd rsi, r12d
        cmp r12d, eax
        jg sst_LBB69_31
        cmp dword[rcx + 4*rsi], r14d
        jne sst_LBB69_30
        cmp dword[rdx + 4*rsi], ebx
        je sst_LBB69_31
sst_LBB69_30:
        inc r12d
        jmp sst_LBB69_27
sst_LBB69_31:
        lea r15, [game_kpower]
        movsd xmm1, qword[r15 + 8*rsi]
        andpd xmm1, xmm0
        movapd dqword[rbp - 80], xmm1
        mov qword[rbp - 112], rsi
        call game_Rand
        mulsd xmm0, qword[sst_LCPI69_5]
        addsd xmm0, qword[sst_LCPI69_6]
        movsd qword[rbp - 144], xmm0
        mov eax, r14d
        sub eax, dword[rbp - 84]
        cvtsi2sd xmm1, eax
        mulsd xmm1, xmm1
        mov eax, ebx
        sub eax, dword[rbp - 120]
        cvtsi2sd xmm0, eax
        mulsd xmm0, xmm0
        addsd xmm0, xmm1
        call sqrt
        mulsd xmm0, qword[sst_LCPI69_7]
        movsd qword[rbp - 120], xmm0
        movsd xmm0, qword[rbp - 128]
        subsd xmm0, qword[rbp - 48]
        call sin
        mov rax, qword[rbp - 112]
        movapd xmm1, dqword[sst_LCPI69_3]
        andpd xmm0, xmm1
        mulsd xmm0, qword[rbp - 120]
        addsd xmm0, qword[rbp - 144]
        andpd xmm0, xmm1
        movapd xmm2, dqword[rbp - 80]
        minsd xmm2, xmm0
        movsd xmm0, qword[r15 + 8*rax]
        movapd xmm1, dqword[sst_LCPI69_11]
        xorpd xmm1, xmm2
        movapd xmm5, xmm2
        xorpd xmm2, xmm2
        movapd xmm3, xmm0
        cmpltsd xmm3, xmm2
        movapd xmm4, xmm3
        andnpd xmm4, xmm5
        andpd xmm3, xmm1
        orpd xmm3, xmm4
        subsd xmm0, xmm3
        movsd qword[r15 + 8*rax], xmm0
        ucomisd xmm0, xmm2
        jne sst_LBB69_41
        jp sst_LBB69_41
        mov edi, r14d
        mov esi, ebx
        mov edx, dword[rbp - 56]
        mov ecx, r14d
        mov r8d, ebx
sst_LBB69_33:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_deadkl
sst_LBB69_34:
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_274]
        call game_proutn
        call game_crmshp
        lea rdi, [sst_L_str_116]
        call game_prout
        call game_Rand
        mulsd xmm0, qword[sst_LCPI69_5]
        addsd xmm0, qword[sst_LCPI69_6]
        movsd qword[rbp - 112], xmm0
        mov eax, r14d
        sub eax, dword[rbp - 84]
        cvtsi2sd xmm1, eax
        mulsd xmm1, xmm1
        mov eax, ebx
        sub eax, dword[rbp - 120]
        cvtsi2sd xmm0, eax
        mulsd xmm0, xmm0
        addsd xmm0, xmm1
        call sqrt
        mulsd xmm0, qword[sst_LCPI69_7]
        movsd qword[rbp - 80], xmm0
        movsd xmm0, qword[rbp - 128]
        subsd xmm0, qword[rbp - 48]
        call sin
        movapd xmm1, dqword[sst_LCPI69_3]
        andpd xmm0, xmm1
        mulsd xmm0, qword[rbp - 80]
        addsd xmm0, qword[rbp - 112]
        andpd xmm0, xmm1
        mov rax, qword[rbp - 152]
        movlpd qword[rax], xmm0
        call game_newcnd
        cmp dword[game_a+128], 1
        je sst_LBB69_71
        call game_Rand
        addsd xmm0, qword[sst_LCPI69_12]
        mulsd xmm0, qword[sst_LCPI69_13]
        movsd xmm1, qword[rbp - 48]
        addsd xmm1, xmm0
        movsd qword[rbp - 48], xmm1
        movapd xmm0, xmm1
        call sin
        movapd xmm1, xmm0
        movapd xmm0, dqword[sst_LCPI69_3]
        andpd xmm1, xmm0
        movapd dqword[rbp - 112], xmm1
        movsd xmm0, qword[rbp - 48]
        call cos
        andpd xmm0, dqword[sst_LCPI69_3]
        movapd xmm1, dqword[rbp - 112]
        ucomisd xmm0, xmm1
        jbe sst_LBB69_37
        movsd xmm0, qword[rbp - 48]
        call cos
        andpd xmm0, dqword[sst_LCPI69_3]
        movapd dqword[rbp - 112], xmm0
sst_LBB69_37:
        movsd xmm0, qword[rbp - 48]
        call sin
        movaps dqword[rbp - 80], xmm0
        movsd xmm0, qword[rbp - 48]
        call cos
        movd xmm1, ebx
        movd xmm2, r14d
        punpcklqdq xmm2, xmm1
        movdqa xmm1, dqword[sst_LCPI69_14]
        por xmm2, xmm1
        subpd xmm2, xmm1
        movapd xmm1, dqword[rbp - 80]
        unpcklpd xmm1, xmm0
        movapd xmm0, dqword[rbp - 112]
        unpcklpd xmm0, xmm0
        divpd xmm1, xmm0
        movapd xmm0, xmm2
        subpd xmm0, xmm1
        addpd xmm1, xmm2
        movsd xmm1, xmm0
        addpd xmm1, dqword[sst_LCPI69_15]
        cvttpd2dq xmm1, xmm1
        pshufd xmm0, xmm1, 80
        paddd xmm0, dqword[sst_LCPI69_16]
        pxor xmm0, dqword[sst_LCPI69_17]
        pcmpgtd xmm0, dqword[sst_LCPI69_18]
        movmskpd eax, xmm0
        xor eax, 3
        jne sst_LBB69_71
        movd r15d, xmm1
        pshufd xmm0, xmm1, 85
        movd r12d, xmm0
        imul rax, r15, 11
        lea rcx, [game_quad]
        add rax, rcx
        movzx eax, byte[r12 + rax]
        cmp eax, 46
        je sst_LBB69_73
        cmp eax, 32
        jne sst_LBB69_71
        push 20
        jmp sst_LBB69_50
sst_LBB69_41:
        push 1
        pop rdi
        push 2
        pop rdx
        mov esi, dword[rbp - 56]
        mov ecx, r14d
        mov r8d, ebx
        call game_crmena
        call game_Rand
        addsd xmm0, qword[sst_LCPI69_12]
        mulsd xmm0, qword[sst_LCPI69_13]
        movsd xmm1, qword[rbp - 48]
        addsd xmm1, xmm0
        movsd qword[rbp - 48], xmm1
        movapd xmm0, xmm1
        call sin
        movapd xmm1, xmm0
        movapd xmm0, dqword[sst_LCPI69_3]
        andpd xmm1, xmm0
        movapd dqword[rbp - 80], xmm1
        movsd xmm0, qword[rbp - 48]
        call cos
        andpd xmm0, dqword[sst_LCPI69_3]
        movapd xmm1, dqword[rbp - 80]
        ucomisd xmm0, xmm1
        jbe sst_LBB69_43
        movsd xmm0, qword[rbp - 48]
        call cos
        andpd xmm0, dqword[sst_LCPI69_3]
        movapd dqword[rbp - 80], xmm0
sst_LBB69_43:
        movsd xmm0, qword[rbp - 48]
        call sin
        movaps dqword[rbp - 144], xmm0
        movsd xmm0, qword[rbp - 48]
        call cos
        movd xmm1, ebx
        movd xmm2, r14d
        punpcklqdq xmm2, xmm1
        movdqa xmm1, dqword[sst_LCPI69_14]
        por xmm2, xmm1
        subpd xmm2, xmm1
        movapd xmm1, dqword[rbp - 144]
        unpcklpd xmm1, xmm0
        movapd xmm0, dqword[rbp - 80]
        unpcklpd xmm0, xmm0
        divpd xmm1, xmm0
        movapd xmm0, xmm2
        subpd xmm0, xmm1
        addpd xmm1, xmm2
        movsd xmm1, xmm0
        addpd xmm1, dqword[sst_LCPI69_15]
        cvttpd2dq xmm1, xmm1
        pshufd xmm0, xmm1, 80
        paddd xmm0, dqword[sst_LCPI69_16]
        pxor xmm0, dqword[sst_LCPI69_17]
        pcmpgtd xmm0, dqword[sst_LCPI69_18]
        movmskpd eax, xmm0
        xor eax, 3
        jne sst_LBB69_65
        movd r15d, xmm1
        pshufd xmm0, xmm1, 85
        movd r12d, xmm0
        imul rax, r15, 11
        lea rcx, [game_quad]
        add rax, rcx
        movzx eax, byte[r12 + rax]
        cmp eax, 46
        je sst_LBB69_72
        cmp eax, 32
        jne sst_LBB69_65
        lea rdi, [sst_L_str_278]
        call game_prout
        mov edi, r14d
        mov esi, ebx
        mov edx, dword[rbp - 56]
        mov ecx, r15d
        mov r8d, r12d
        jmp sst_LBB69_33
sst_LBB69_47:
        push 1
        pop r15
        mov edi, r15d
        call game_skip
        push 32
        pop rsi
        push 2
        pop rdx
        mov edi, r15d
        mov ecx, r14d
        mov r8d, ebx
        call game_crmena
        lea rdi, [sst_L_str_287]
        jmp sst_LBB69_24
sst_LBB69_48:
        push 1
        pop rdi
        push 2
        pop rdx
        mov esi, dword[rbp - 56]
        mov ecx, r14d
        mov r8d, ebx
        call game_crmena
        lea rdi, [sst_L_str_281]
        call game_prout
        inc dword[game_d+840]
        lea rax, [game_d]
        movsxd rcx, dword[game_a+32]
        movsxd rdx, dword[game_a+36]
        imul rcx, rcx, 36
        add rcx, rax
        dec dword[rcx + 4*rdx + 492]
        movsxd rcx, dword[game_a+132]
        imul rcx, rcx, 20
        mov edx, dword[game_nulplanet+16]
        mov dword[rcx + rax + 860], edx
        and dword[game_a+132], 0
        movdqu xmm0, dqword[game_nulplanet]
        and qword[game_a+116], 0
        movdqu dqword[rcx + rax + 844], xmm0
        mov byte[r13], 46
        cmp dword[game_a+128], 1
        jne sst_LBB69_71
        push 14
sst_LBB69_50:
        pop rdi
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_finish
sst_LBB69_52:
        call game_Rand
        ucomisd xmm0, qword[sst_LCPI69_10]
        jbe sst_LBB69_66
        mov edi, r14d
        mov esi, ebx
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_nova
sst_LBB69_54:
        lea rdi, [sst_L_str_280]
        call game_prout
        movsxd rsi, dword[game_a+32]
        movsxd rax, dword[game_a+36]
        imul rcx, rsi, 36
        lea rdx, [game_starch]
        add rdx, rcx
        cmp dword[rdx + 4*rax], 0
        jns sst_LBB69_56
        lea rdx, [rdx + 4*rax]
        and dword[rdx], 0
sst_LBB69_56:
        mov edi, dword[game_d+12]
        movsxd r8, edi
        push 1
        pop r9
        lea rdx, [game_d]
sst_LBB69_57:
        cmp r9d, edi
        jg sst_LBB69_69
        movsxd r10, r9d
        cmp dword[rdx + 4*r10 + 444], esi
        jne sst_LBB69_60
        cmp dword[rdx + 4*r10 + 468], eax
        je sst_LBB69_68
sst_LBB69_60:
        inc r9d
        jmp sst_LBB69_57
sst_LBB69_61:
        mov edi, r12d
        call game_skip
        lea rdi, [sst_L_str_291]
        call game_proutn
        push 2
        pop rdx
        mov edi, r12d
        mov esi, dword[rbp - 56]
        mov ecx, r14d
        mov r8d, ebx
        call game_crmena
        mov edi, r12d
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_skip
sst_LBB69_62:
        push 1
        pop rdi
        push 2
        pop rdx
        mov esi, dword[rbp - 56]
        mov ecx, r14d
        mov r8d, ebx
        call game_crmena
        lea rdi, [sst_L_str_275]
        call game_prout
        lea rdi, [sst_L_str_276]
        jmp sst_LBB69_24
sst_LBB69_63:
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_288]
        jmp sst_LBB69_24
sst_LBB69_64:
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_283]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_284]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_285]
        call game_proutn
        lea rdi, [sst_L_str_286]
        call game_proutn
        mov edi, ebx
        call game_skip
        mov byte[r13], 46
        jmp sst_LBB69_71
sst_LBB69_65:
        lea rdi, [sst_L_str_277]
        jmp sst_LBB69_24
sst_LBB69_66:
        push 1
        pop rdi
        push 42
        pop rsi
        push 2
        pop rdx
        mov ecx, r14d
        mov r8d, ebx
        call game_crmena
        lea rdi, [sst_L_str_282]
        jmp sst_LBB69_24
sst_LBB69_67:
        lea rdi, [sst_L_str_281]
        call game_prout
        and qword[game_a+224], 0
        mov byte[r13], 46
        and dword[game_a+232], 0
        jmp sst_LBB69_71
sst_LBB69_68:
        mov esi, dword[rdx + 4*r8 + 444]
        mov dword[rdx + 4*r10 + 444], esi
        movsxd rsi, dword[game_d+12]
        mov esi, dword[rdx + 4*rsi + 468]
        mov dword[rdx + 4*r10 + 468], esi
        mov edi, dword[game_d+12]
sst_LBB69_69:
        dec edi
        mov dword[game_d+12], edi
        and qword[game_a+56], 0
        add rdx, rcx
        add dword[rdx + 4*rax + 32], -10
        mov byte[r13], 46
        inc dword[game_d+20]
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_newcnd
sst_LBB69_70:
        lea rdi, [sst_L_str_290]
        call game_prout
        and dword[game_a+232], 0
        mov byte[r13], 35
        and qword[game_a+224], 0
        push 32
        pop rdi
        lea rsi, [rbp - 160]
        lea rdx, [rbp - 156]
        call game_dropin
sst_LBB69_71:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB69_72:
        lea rdi, [sst_L_str_279]
        movaps dqword[rbp - 80], xmm1
        call game_prout
        lea rax, [game_kx]
        mov rcx, qword[rbp - 112]
        mov dword[rax + 4*rcx], r15d
        lea rax, [game_ky]
        mov dword[rax + 4*rcx], r12d
        jmp sst_LBB69_74
sst_LBB69_73:
        movq qword[game_a+40], xmm1
        movaps dqword[rbp - 80], xmm1
        call game_crmshp
sst_LBB69_74:
        imul rax, r15, 11
        lea rcx, [game_quad]
        add rcx, rax
        mov eax, dword[rbp - 56]
        mov byte[r12 + rcx], al
        mov byte[r13], 46
        lea rdi, [sst_L_str_292]
        call game_proutn
        movdqa xmm0, dqword[rbp - 80]
        movd esi, xmm0
        pshufd xmm0, xmm0, 85
        movd edx, xmm0
        push 2
        pop rdi
        call game_cramlc
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        lea r15, [game_ky]
        lea r12, [game_kavgd]
        lea r13, [game_kdist]
sst_LBB69_75:
        cmp ebx, dword[game_a+144]
        jg sst_LBB69_77
        mov eax, dword[game_a+40]
        movsxd r14, ebx
        lea rcx, [game_kx]
        sub eax, dword[rcx + 4*r14]
        cvtsi2sd xmm1, eax
        mulsd xmm1, xmm1
        mov eax, dword[game_a+44]
        sub eax, dword[r15 + 4*r14]
        cvtsi2sd xmm0, eax
        mulsd xmm0, xmm0
        addsd xmm0, xmm1
        call sqrt
        movsd qword[r12 + 8*r14], xmm0
        movsd qword[r13 + 8*r14], xmm0
        inc ebx
        jmp sst_LBB69_75
sst_LBB69_77:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_sortkl
        align 8
sst_LCPI70_0:
        dq 0x3fa999999999999a
sst_LCPI70_1:
        dq 0xc089000000000000
sst_LCPI70_2:
        dq 0xc09f400000000000
sst_LCPI70_3:
        dq 0x409f400000000000
sst_LCPI70_4:
        dq 0x3f747ae147ae147b
sst_LCPI70_5:
        dq 0x3fb999999999999a
sst_LCPI70_6:
        dq 0x4024000000000000
sst_LCPI70_7:
        dq 0x3fb0000000000000
game_nova:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        mov r14d, esi
        mov ebx, edi
        call game_Rand
        movsd xmm1, qword[sst_LCPI70_0]
        ucomisd xmm1, xmm0
        jbe sst_LBB70_3
        mov edi, ebx
        mov esi, r14d
sst_LBB70_2:
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_snova
sst_LBB70_3:
        movsxd rbx, ebx
        movsxd r14, r14d
        imul rax, rbx, 11
        lea r15, [game_quad]
        add rax, r15
        mov byte[r14 + rax], 46
        push 1
        pop r12
        push 42
        pop rsi
        push 2
        pop rdx
        mov edi, r12d
        mov ecx, ebx
        mov r8d, r14d
        call game_crmena
        lea rdi, [sst_L_str_498]
        call game_prout
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rax, rax, 36
        lea r11, [game_d]
        add rax, r11
        dec dword[rax + 4*rcx + 32]
        inc dword[game_d+16]
        mov dword[rbp - 256], ebx
        mov dword[rbp - 252], r14d
        mov r14, r15
        mov dword[rbp - 76], 0
        mov dword[rbp - 72], 0
        mov dword[rbp - 80], 0
        mov ecx, r12d
        mov rax, rcx
        mov qword[rbp - 96], rcx
        mov dword[rbp - 68], eax
sst_LBB70_4:
        cmp r12d, dword[rbp - 96]
        jg sst_LBB70_57
        mov dword[rbp - 108], r12d
        movsxd rax, r12d
        imul rax, rax, 12
        lea rsi, [rax + rbp]
        add rsi, -272
        push 1
        pop rax
        mov edi, eax
        mov qword[rbp - 48], rsi
sst_LBB70_6:
        cmp edi, 4
        je sst_LBB70_56
        lea eax, [rdi - 2]
        mov qword[rbp - 128], rax
        lea r9d, [rdi - 13]
        push 1
        pop rax
        mov ebx, eax
        mov qword[rbp - 64], rdi
        mov qword[rbp - 56], r9
sst_LBB70_8:
        cmp ebx, 4
        je sst_LBB70_55
        mov eax, edi
        xor eax, 2
        mov ecx, ebx
        xor ecx, 2
        or ecx, eax
        je sst_LBB70_54
        mov r15d, dword[rsi + 4]
        mov r12d, dword[rsi + 8]
        lea eax, [r15 + r9]
        cmp eax, -10
        setb al
        lea ecx, [r12 + rbx]
        add ecx, -13
        cmp ecx, -10
        setb cl
        or cl, al
        jne sst_LBB70_54
        mov rax, qword[rbp - 128]
        lea r13d, [r15 + rax]
        lea r8d, [r12 + rbx]
        add r8d, -2
        mov eax, r13d
        mov ecx, r8d
        imul r10, rax, 11
        add r10, r14
        mov al, byte[rcx + r10]
        mov byte[rbp - 88], al
        movzx eax, al
        lea edx, [rax - 69]
        cmp edx, 2
        jb sst_LBB70_31
        add r10, rcx
        lea ecx, [rax - 82]
        cmp ecx, 2
        jb sst_LBB70_20
        cmp eax, 80
        je sst_LBB70_37
        cmp eax, 66
        je sst_LBB70_39
        cmp eax, 67
        je sst_LBB70_20
        cmp eax, 75
        je sst_LBB70_36
        cmp eax, 42
        jne sst_LBB70_54
        mov r15, r8
        mov r12, r10
        call game_Rand
        movsd xmm1, qword[sst_LCPI70_0]
        ucomisd xmm1, xmm0
        ja sst_LBB70_63
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rax, rax, 36
        lea rdx, [game_d]
        add rax, rdx
        dec dword[rax + 4*rcx + 32]
        mov eax, dword[rbp - 68]
        inc eax
        mov dword[rbp - 68], eax
        cdqe
        imul rax, rax, 12
        mov dword[rbp + rax - 268], r13d
        mov dword[rbp + rax - 264], r15d
        inc dword[game_d+16]
        push 1
        pop rdi
        push 42
        pop rsi
        push 2
        pop rdx
        mov ecx, r13d
        mov r8d, r15d
        call game_crmena
        lea rdi, [sst_L_str_498]
        call game_prout
        lea r11, [game_d]
        mov byte[r12], 46
        jmp sst_LBB70_53
sst_LBB70_20:
        movsx r9d, byte[rbp - 88]
        mov eax, dword[game_a+144]
        push 1
        pop rcx
        lea rdx, [game_kx]
        lea rsi, [game_ky]
sst_LBB70_21:
        movsxd r14, ecx
        cmp ecx, eax
        jg sst_LBB70_25
        cmp dword[rdx + 4*r14], r13d
        jne sst_LBB70_24
        cmp dword[rsi + 4*r14], r8d
        je sst_LBB70_25
sst_LBB70_24:
        inc ecx
        jmp sst_LBB70_21
sst_LBB70_25:
        lea rax, [game_kpower]
        movsd xmm0, qword[rax + 8*r14]
        addsd xmm0, qword[sst_LCPI70_1]
        movsd qword[rax + 8*r14], xmm0
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jae sst_LBB70_34
        mov qword[rbp - 120], r10
        lea eax, [2*r13]
        sub eax, r15d
        mov qword[rbp - 104], rax
        push 1
        pop rdi
        mov dword[rbp - 112], r9d
        mov esi, r9d
        push 2
        pop rdx
        mov ecx, r13d
        mov r15, r8
        call game_crmena
        lea rdi, [sst_L_str_501]
        call game_proutn
        mov rax, qword[rbp - 104]
        mov rcx, rax
        add eax, -11
        cmp eax, -10
        jb sst_LBB70_51
        mov rdx, r15
        lea esi, [r15 + r15]
        sub esi, r12d
        lea eax, [rsi - 11]
        cmp eax, -11
        jbe sst_LBB70_51
        mov r12, rcx
        mov ecx, r12d
        mov eax, esi
        imul r15, rcx, 11
        lea rcx, [game_quad]
        add r15, rcx
        movzx ecx, byte[rax + r15]
        cmp ecx, 46
        je sst_LBB70_50
        cmp ecx, 32
        jne sst_LBB70_51
        lea rdi, [sst_L_str_502]
        mov r14, rdx
        mov r15, rsi
        call game_proutn
        xor edi, edi
        push 32
        pop rsi
        push 2
        pop rdx
        mov ecx, r12d
        mov r8d, r15d
        call game_crmena
        push 1
        pop rdi
        call game_skip
        mov edi, r13d
        mov esi, r14d
        mov edx, dword[rbp - 112]
        mov ecx, r12d
        mov r8d, r15d
        jmp sst_LBB70_35
sst_LBB70_31:
        lea rdi, [sst_L_str_499]
        call game_prout
        movsd xmm0, qword[game_a+328]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB70_32
        jnp sst_LBB70_45
sst_LBB70_32:
        movsd xmm0, qword[game_a+320]
        movsd xmm1, qword[sst_LCPI70_3]
        ucomisd xmm0, xmm1
        jae sst_LBB70_46
        subsd xmm1, xmm0
        movsd qword[rbp - 88], xmm1
        movsd xmm0, qword[game_a+312]
        subsd xmm0, xmm1
        movsd qword[game_a+312], xmm0
        xorpd xmm0, xmm0
        movupd dqword[game_a+320], xmm0
        lea rdi, [sst_L_str_500]
        call game_prout
        movsd xmm0, qword[game_a+400]
        mulsd xmm0, qword[sst_LCPI70_4]
        movsd qword[rbp - 104], xmm0
        call game_Rand
        mulsd xmm0, qword[rbp - 104]
        mulsd xmm0, qword[rbp - 88]
        addsd xmm0, qword[game_damage+64]
        movsd qword[game_damage+64], xmm0
        jmp sst_LBB70_47
sst_LBB70_34:
        mov edi, r13d
        mov esi, r8d
        mov edx, r9d
        mov ecx, r13d
sst_LBB70_35:
        call game_deadkl
        jmp sst_LBB70_52
sst_LBB70_36:
        mov edi, r13d
        mov esi, r8d
        push 75
        pop rdx
        mov ecx, r13d
        call game_deadkl
        mov r9, qword[rbp - 56]
        mov rdi, qword[rbp - 64]
        mov rsi, qword[rbp - 48]
        lea r11, [game_d]
        jmp sst_LBB70_54
sst_LBB70_37:
        mov r15, r10
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rax, rax, 36
        add rax, r11
        dec dword[rax + 4*rcx + 492]
        inc dword[game_d+840]
        push 1
        pop rdi
        push 80
        pop rsi
        push 2
        pop rdx
        mov ecx, r13d
        call game_crmena
        lea rdi, [sst_L_str_281]
        call game_prout
        lea r11, [game_d]
        movsxd rax, dword[game_a+132]
        imul rax, rax, 20
        mov ecx, dword[game_nulplanet+16]
        and qword[game_a+116], 0
        mov dword[rax + r11 + 860], ecx
        and dword[game_a+132], 0
        movupd xmm0, dqword[game_nulplanet]
        movupd dqword[rax + r11 + 844], xmm0
        cmp dword[game_a+128], 1
        je sst_LBB70_64
        mov byte[r15], 46
        jmp sst_LBB70_53
sst_LBB70_39:
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rdx, rax, 36
        add rdx, r11
        add dword[rdx + 4*rcx + 32], -10
        movsxd rdx, dword[game_d+12]
        push 1
        pop rsi
sst_LBB70_40:
        movsxd rdi, esi
        cmp esi, edx
        jg sst_LBB70_44
        cmp dword[r11 + 4*rdi + 444], eax
        jne sst_LBB70_43
        cmp dword[r11 + 4*rdi + 468], ecx
        je sst_LBB70_44
sst_LBB70_43:
        inc esi
        jmp sst_LBB70_40
sst_LBB70_44:
        mov eax, dword[r11 + 4*rdx + 444]
        mov dword[r11 + 4*rdi + 444], eax
        movsxd rax, dword[game_d+12]
        mov eax, dword[r11 + 4*rax + 468]
        mov dword[r11 + 4*rdi + 468], eax
        dec dword[game_d+12]
        and qword[game_a+56], 0
        inc dword[game_d+20]
        mov r15, r10
        mov r12, r8
        call game_newcnd
        push 1
        pop rdi
        push 66
        pop rsi
        push 2
        pop rdx
        mov ecx, r13d
        mov r8d, r12d
        call game_crmena
        lea rdi, [sst_L_str_281]
        call game_prout
        mov r9, qword[rbp - 56]
        lea r11, [game_d]
        mov byte[r15], 46
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 64]
        jmp sst_LBB70_54
sst_LBB70_45:
        movsd xmm0, qword[game_a+312]
        addsd xmm0, qword[sst_LCPI70_2]
        movsd qword[game_a+312], xmm0
        lea r11, [game_d]
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 64]
        mov r9, qword[rbp - 56]
        jmp sst_LBB70_48
sst_LBB70_46:
        addsd xmm0, qword[sst_LCPI70_2]
        movsd qword[game_a+320], xmm0
sst_LBB70_47:
        lea r11, [game_d]
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 64]
        mov r9, qword[rbp - 56]
        movsd xmm0, qword[game_a+312]
sst_LBB70_48:
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jae sst_LBB70_62
        mov eax, dword[rbp - 72]
        sub eax, r15d
        add eax, dword[game_a+40]
        mov dword[rbp - 72], eax
        mov eax, dword[rbp - 76]
        sub eax, r12d
        add eax, dword[game_a+44]
        mov dword[rbp - 76], eax
        inc dword[rbp - 80]
        jmp sst_LBB70_54
sst_LBB70_50:
        add r15, rax
        lea rdi, [sst_L_str_503]
        mov r13, rsi
        call game_proutn
        push 2
        pop rdi
        mov esi, r12d
        mov edx, r13d
        call game_cramlc
        mov rax, qword[rbp - 120]
        mov byte[rax], 46
        mov al, byte[rbp - 88]
        mov byte[r15], al
        lea rax, [game_kx]
        mov dword[rax + 4*r14], r12d
        mov eax, dword[game_a+40]
        sub eax, r12d
        cvtsi2sd xmm1, eax
        lea rax, [game_ky]
        mov dword[rax + 4*r14], r13d
        mulsd xmm1, xmm1
        mov eax, dword[game_a+44]
        sub eax, r13d
        cvtsi2sd xmm0, eax
        mulsd xmm0, xmm0
        addsd xmm0, xmm1
        call sqrt
        lea rax, [game_kavgd]
        movsd qword[rax + 8*r14], xmm0
        lea rax, [game_kdist]
        movsd qword[rax + 8*r14], xmm0
sst_LBB70_51:
        push 1
        pop rdi
        call game_skip
sst_LBB70_52:
        lea r14, [game_quad]
        lea r11, [game_d]
sst_LBB70_53:
        mov rsi, qword[rbp - 48]
        mov rdi, qword[rbp - 64]
        mov r9, qword[rbp - 56]
sst_LBB70_54:
        inc ebx
        jmp sst_LBB70_8
sst_LBB70_55:
        inc edi
        jmp sst_LBB70_6
sst_LBB70_56:
        mov r12d, dword[rbp - 108]
        inc r12d
        jmp sst_LBB70_4
sst_LBB70_57:
        mov rcx, qword[rbp - 96]
        lea r12d, [rcx + 1]
        mov eax, dword[rbp - 68]
        cmp ecx, eax
        mov qword[rbp - 96], rax
        jne sst_LBB70_4
        mov eax, dword[rbp - 80]
        test eax, eax
        je sst_LBB70_69
        cvtsi2sd xmm0, eax
        mulsd xmm0, qword[sst_LCPI70_5]
        movsd qword[game_a+360], xmm0
        mov eax, dword[rbp - 76]
        mov ecx, eax
        sar ecx, 31
        or ecx, 1
        test eax, eax
        cmove ecx, eax
        xor eax, eax
        cmp dword[rbp - 72], 0
        push 6
        pop rdx
        cmovs edx, eax
        push 3
        pop rsi
        cmovne esi, edx
        lea eax, [rsi + rcx]
        lea ecx, [rsi + rcx + 2]
        lea rdx, [game_nova.course]
        movsd xmm1, qword[rdx + 8*rcx]
        movsd qword[game_a+368], xmm1
        cmp eax, 3
        je sst_LBB70_61
        cmp eax, -2
        jne sst_LBB70_67
sst_LBB70_61:
        and qword[game_a+360], 0
        jmp sst_LBB70_69
sst_LBB70_62:
        push 6
        jmp sst_LBB70_65
sst_LBB70_63:
        mov edi, r13d
        mov esi, r15d
        jmp sst_LBB70_2
sst_LBB70_64:
        push 15
sst_LBB70_65:
        pop rdi
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_finish
sst_LBB70_67:
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB70_68
        jnp sst_LBB70_69
sst_LBB70_68:
        mulsd xmm0, qword[sst_LCPI70_6]
        mulsd xmm0, qword[sst_LCPI70_7]
        movsd qword[game_a+376], xmm0
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_504]
        call game_prout
        mov dword[game_a+200], 2
        call game_lmove
        movsd xmm0, qword[sst_LCPI70_6]
        mulsd xmm0, qword[game_a+360]
        mulsd xmm0, qword[sst_LCPI70_7]
        movsd qword[game_a+376], xmm0
sst_LBB70_69:
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
sst_LCPI71_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
game_movetho:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        cmp dword[game_a+224], 0
        je sst_LBB71_37
        cmp dword[game_a+96], 1
        je sst_LBB71_37
        mov edx, dword[game_a+228]
        mov edi, edx
        xor edi, 1
        mov ecx, dword[game_a+232]
        mov eax, ecx
        xor eax, 1
        mov esi, edi
        or esi, eax
        jne sst_LBB71_4
        push 10
        pop rdi
        push 1
        pop rsi
        jmp sst_LBB71_10
sst_LBB71_4:
        mov r8d, ecx
        xor r8d, 10
        push 10
        pop rsi
        or edi, r8d
        jne sst_LBB71_5
sst_LBB71_9:
        mov edi, esi
        jmp sst_LBB71_10
sst_LBB71_5:
        mov edi, edx
        xor edi, 10
        or r8d, edi
        jne sst_LBB71_7
        push 1
        pop rdi
sst_LBB71_10:
        mov eax, esi
        mov r8d, edi
        imul r9, rax, 11
        lea rax, [game_quad]
        add r9, rax
        movzx r8d, byte[r8 + r9]
        cmp r8d, 46
        je sst_LBB71_12
        cmp r8d, 35
        jne sst_LBB71_37
sst_LBB71_12:
        mov r8d, ecx
        imul r9, rdx, 11
        add r9, rax
        mov byte[r8 + r9], 35
        cmp edx, esi
        jne sst_LBB71_13
        cmp ecx, edi
        je sst_LBB71_18
        cvtsi2sd xmm0, edi
        cvtsi2sd xmm1, ecx
        subsd xmm0, xmm1
        movapd xmm1, dqword[sst_LCPI71_0]
        andpd xmm1, xmm0
        divsd xmm1, xmm0
        cvttsd2si esi, xmm1
sst_LBB71_31:
        cmp edi, ecx
        je sst_LBB71_32
        add ecx, esi
        mov dword[game_a+232], ecx
        movsxd r8, ecx
        cmp byte[r8 + r9], 46
        jne sst_LBB71_31
        add r8, r9
        mov byte[r8], 35
        jmp sst_LBB71_31
sst_LBB71_13:
        cvtsi2sd xmm0, esi
        cvtsi2sd xmm1, edx
        subsd xmm0, xmm1
        movapd xmm1, dqword[sst_LCPI71_0]
        andpd xmm1, xmm0
        divsd xmm1, xmm0
        cvttsd2si edi, xmm1
sst_LBB71_14:
        cmp esi, edx
        je sst_LBB71_19
        add edx, edi
        mov dword[game_a+228], edx
        movsxd r9, edx
        imul r9, r9, 11
        add r9, rax
        cmp byte[r8 + r9], 46
        jne sst_LBB71_14
        add r9, r8
        mov byte[r9], 35
        jmp sst_LBB71_14
sst_LBB71_32:
        mov ecx, edi
sst_LBB71_18:
        mov esi, edx
sst_LBB71_19:
        movsxd rdx, esi
        movsxd rsi, ecx
        imul rdx, rdx, 11
        add rdx, rax
        lea rcx, [rdx + rsi]
        mov byte[rsi + rdx], 84
        push -10
        pop rdx
        lea rsi, [game_quad+12]
sst_LBB71_20:
        test rdx, rdx
        je sst_LBB71_35
        movzx edi, byte[rdx + rax + 22]
        cmp edi, 84
        je sst_LBB71_23
        cmp edi, 35
        jne sst_LBB71_37
sst_LBB71_23:
        movzx edi, byte[rdx + rax + 121]
        cmp edi, 84
        je sst_LBB71_25
        cmp edi, 35
        jne sst_LBB71_37
sst_LBB71_25:
        movzx edi, byte[rsi]
        cmp edi, 84
        je sst_LBB71_27
        cmp edi, 35
        jne sst_LBB71_37
sst_LBB71_27:
        movzx edi, byte[rsi + 9]
        cmp edi, 84
        je sst_LBB71_29
        cmp edi, 35
        jne sst_LBB71_37
sst_LBB71_29:
        inc rdx
        add rsi, 11
        jmp sst_LBB71_20
sst_LBB71_35:
        mov byte[rcx], 35
        push 32
        pop rdi
        lea rsi, [rbp - 8]
        lea rdx, [rbp - 4]
        call game_dropin
        mov ecx, dword[game_a+228]
        mov r8d, dword[game_a+232]
        push 1
        pop rdi
        push 84
        pop rsi
        push 2
        pop rdx
        call game_crmena
        lea rdi, [sst_L_str_519]
        call game_prout
        and qword[game_a+228], 0
        jmp sst_LBB71_36
sst_LBB71_7:
        or edi, eax
        jne sst_LBB71_36
        push 1
        pop rsi
        jmp sst_LBB71_9
sst_LBB71_36:
        and dword[game_a+224], 0
sst_LBB71_37:
        add rsp, 16
        pop rbp
        ret
game_movcom:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        cmp dword[game_a+68], 0
        je sst_LBB72_5
        push 1
        pop rdx
        mov eax, dword[game_a+144]
        lea rcx, [game_kx]
        lea r8, [game_ky]
        lea r9, [game_quad]
sst_LBB72_2:
        cmp edx, eax
        jg sst_LBB72_5
        movsxd rsi, edx
        movsxd rdi, dword[rcx + 4*rsi]
        movsxd rsi, dword[r8 + 4*rsi]
        imul r10, rdi, 11
        add r10, r9
        cmp byte[rsi + r10], 67
        je sst_LBB72_4
        inc edx
        jmp sst_LBB72_2
sst_LBB72_4:
        push 67
        pop rcx
        call game_movebaddy
sst_LBB72_5:
        cmp dword[game_a+148], 0
        je sst_LBB72_10
        push 1
        pop rdx
        mov eax, dword[game_a+144]
        lea rcx, [game_kx]
        lea r8, [game_ky]
        lea r9, [game_quad]
sst_LBB72_7:
        cmp edx, eax
        jg sst_LBB72_10
        movsxd rsi, edx
        movsxd rdi, dword[rcx + 4*rsi]
        movsxd rsi, dword[r8 + 4*rsi]
        imul r10, rdi, 11
        add r10, r9
        cmp byte[rsi + r10], 83
        je sst_LBB72_9
        inc edx
        jmp sst_LBB72_7
sst_LBB72_9:
        push 83
        pop rcx
        call game_movebaddy
sst_LBB72_10:
        cmp dword[game_a+52], 4
        jl sst_LBB72_17
        push 1
        pop rbx
        mov eax, dword[game_a+144]
        lea r14, [game_kx]
        lea r15, [game_ky]
        lea r12, [game_quad]
sst_LBB72_12:
        cmp ebx, eax
        jg sst_LBB72_17
        movsxd rcx, ebx
        movsxd rdi, dword[r14 + 4*rcx]
        movsxd rsi, dword[r15 + 4*rcx]
        imul rcx, rdi, 11
        add rcx, r12
        movzx ecx, byte[rsi + rcx]
        cmp ecx, 82
        je sst_LBB72_15
        cmp ecx, 75
        jne sst_LBB72_16
sst_LBB72_15:
        mov edx, ebx
        call game_movebaddy
        mov eax, dword[game_a+144]
sst_LBB72_16:
        inc ebx
        jmp sst_LBB72_12
sst_LBB72_17:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp game_sortkl
        align 8
sst_LCPI73_0:
        dq 0xc039000000000000
sst_LCPI73_1:
        dq 0x4071300000000000
sst_LCPI73_2:
        dq 0x3fe0000000000000
sst_LCPI73_3:
        dq 0x3ff0000000000000
sst_LCPI73_4:
        dq 0x4059000000000000
sst_LCPI73_5:
        dq 0x407f400000000000
sst_LCPI73_6:
        dq 0x4030000000000000
sst_LCPI73_7:
        dq 0x4039000000000000
sst_LCPI73_8:
        dq 0x4052c00000000000
game_fry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        movsd qword[rbp - 56], xmm0
        cvtsi2sd xmm0, dword[game_a+52]
        mulsd xmm0, qword[sst_LCPI73_0]
        addsd xmm0, qword[sst_LCPI73_1]
        movsd qword[rbp - 48], xmm0
        call game_Rand
        mulsd xmm0, qword[sst_LCPI73_2]
        addsd xmm0, qword[sst_LCPI73_3]
        mulsd xmm0, qword[rbp - 48]
        movsd xmm1, qword[rbp - 56]
        ucomisd xmm0, xmm1
        ja sst_LBB73_22
        call game_Rand
        mulsd xmm0, qword[sst_LCPI73_4]
        addsd xmm0, qword[sst_LCPI73_5]
        movsd xmm1, qword[rbp - 56]
        divsd xmm1, xmm0
        addsd xmm1, qword[sst_LCPI73_3]
        movsd qword[rbp - 48], xmm1
        lea rdi, [sst_L_str_894]
        call game_proutn
        push 1
        pop rbx
        lea r15, [game_damage]
        mov r13d, ebx
sst_LBB73_2:
        cvtsi2sd xmm0, r13d
        movsd xmm1, qword[rbp - 48]
        ucomisd xmm1, xmm0
        jb sst_LBB73_16
sst_LBB73_3:
        call game_Rand
        mulsd xmm0, qword[sst_LCPI73_6]
        addsd xmm0, qword[sst_LCPI73_3]
        cvttsd2si r12d, xmm0
        movsxd r14, r12d
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[r15 + 8*r14]
        ja sst_LBB73_3
        cmp r12d, 10
        jne sst_LBB73_6
        cmp dword[game_a+168], 1
        jne sst_LBB73_3
sst_LBB73_6:
        cmp r12d, 16
        sete al
        cmp dword[game_a+28], 69
        setne cl
        and cl, al
        cmp r12d, 14
        sete al
        or al, cl
        jne sst_LBB73_3
        movsxd rax, r13d
        mov dword[rbp + 4*rax - 96], r12d
        movsd xmm0, qword[game_a+400]
        mulsd xmm0, qword[rbp - 56]
        movsd qword[rbp - 64], xmm0
        call game_Rand
        mulsd xmm0, qword[sst_LCPI73_7]
        addsd xmm0, qword[sst_LCPI73_8]
        mulsd xmm0, qword[rbp - 48]
        movsd xmm1, qword[rbp - 64]
        divsd xmm1, xmm0
        addsd xmm1, qword[r15 + 8*r14]
        movsd qword[r15 + 8*r14], xmm1
        cmp r13d, 2
        jl sst_LBB73_14
        push 1
        pop rax
sst_LBB73_9:
        lea ecx, [rax + 1]
        cmp ecx, r13d
        jg sst_LBB73_11
        movsxd rdx, eax
        mov eax, ecx
        cmp dword[rbp + 4*rdx - 96], r12d
        jne sst_LBB73_9
        jmp sst_LBB73_15
sst_LBB73_11:
        inc ebx
        cmp ebx, 3
        jne sst_LBB73_13
        push 1
        pop rdi
        call game_skip
sst_LBB73_13:
        lea rdi, [sst_L_str_895]
        call game_proutn
sst_LBB73_14:
        lea rax, [game_device]
        mov rdi, qword[rax + 8*r14]
        call game_proutn
sst_LBB73_15:
        inc r13d
        jmp sst_LBB73_2
sst_LBB73_16:
        lea rdi, [sst_L_str_896]
        call game_prout
        movsd xmm0, qword[game_damage+64]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB73_17
        jnp sst_LBB73_19
sst_LBB73_17:
        movsd xmm0, qword[game_a+328]
        ucomisd xmm0, xmm1
        jne sst_LBB73_18
        jnp sst_LBB73_19
sst_LBB73_18:
        lea rdi, [sst_L_str_897]
        call game_prout
        xorpd xmm1, xmm1
        and qword[game_a+328], 0
sst_LBB73_19:
        movsd xmm0, qword[game_damage+128]
        ucomisd xmm0, xmm1
        jne sst_LBB73_20
        jnp sst_LBB73_22
sst_LBB73_20:
        cmp dword[game_a+180], 0
        je sst_LBB73_22
        lea rdi, [sst_L_str_898]
        call game_prout
        and dword[game_a+180], 0
sst_LBB73_22:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
sst_LCPI74_0:
        dq 0x3fe0000000000000
sst_LCPI74_1:
        dq 0xbfe0000000000000
sst_LCPI74_3:
        dq 0x3fde147ae147ae14
sst_LCPI74_4:
        dq 0x3ff3333333333333
sst_LCPI74_5:
        dq 0x3fc999999999999a
sst_LCPI74_6:
        dq 0x3ff0000000000000
sst_LCPI74_7:
        dq 0x3f1a36e2eb1c432d
        align 16
sst_LCPI74_2:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
game_photon:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        and dword[game_a+84], 0
        movsd xmm0, qword[game_damage+32]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB74_1
        jnp sst_LBB74_5
sst_LBB74_1:
        lea rdi, [sst_L_str_312]
sst_LBB74_2:
        call game_prout
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
sst_LBB74_3:
        mov byte[game_line], 0
sst_LBB74_4:
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB74_5:
        cmp dword[game_a+24], 0
        je sst_LBB74_15
        call game_scan
        lea r14, [sst_L_str_314]
        lea r15, [sst_L_str_315]
        lea r12, [sst_L_str_316]
        lea rbx, [game_line]
sst_LBB74_7:
        test eax, eax
        je sst_LBB74_12
        cmp eax, 1
        je sst_LBB74_29
        movsd xmm0, qword[game_aaitem]
        addsd xmm0, qword[sst_LCPI74_0]
        cvttsd2si r13d, xmm0
        test r13d, r13d
        jle sst_LBB74_16
        cmp r13d, 4
        jb sst_LBB74_13
        mov rdi, r12
        call game_prout
        jmp sst_LBB74_14
sst_LBB74_12:
        mov edi, dword[game_a+24]
        push 1
        pop rsi
        call game_crami
        mov rdi, r14
        call game_prout
        mov rdi, r15
        call game_proutn
        call game_scan
        jmp sst_LBB74_7
sst_LBB74_13:
        cmp dword[game_a+24], r13d
        jge sst_LBB74_17
sst_LBB74_14:
        and dword[game_linecount], 0
        mov qword[game_linep], rbx
        mov byte[game_line], 0
        xor eax, eax
        jmp sst_LBB74_7
sst_LBB74_15:
        lea rdi, [sst_L_str_313]
        jmp sst_LBB74_2
sst_LBB74_16:
        and dword[game_linecount], 0
        mov qword[game_linep], rbx
        jmp sst_LBB74_3
sst_LBB74_17:
        mov eax, r13d
        lea r15, [8*rax + 8]
        mov qword[rbp - 88], rax
        inc rax
        mov qword[rbp - 72], rax
        add r15, -8
        lea rax, [rbp - 120]
        mov qword[rbp - 80], rax
        lea r12, [rbp - 200]
        xor r14d, r14d
sst_LBB74_18:
        cmp r15, r14
        je sst_LBB74_33
        call game_scan
        test r14, r14
        sete cl
        test eax, eax
        sete dl
        test cl, dl
        jne sst_LBB74_24
        test eax, eax
        sete cl
        cmp r14, 8
        sete dl
        and dl, cl
        cmp dl, 1
        je sst_LBB74_30
        cmp eax, 2
        jne sst_LBB74_29
        movsd xmm0, qword[game_aaitem]
        movsd qword[rbp - 64], xmm0
        movsd qword[r12 - 8], xmm0
        call game_scan
        cmp eax, 2
        jne sst_LBB74_29
        movsd xmm1, qword[game_aaitem]
        movsd qword[r12], xmm1
        lea rax, [rbp - 120]
        lea rdi, [rax + r14]
        movsd xmm0, qword[rbp - 64]
        call game_targetcheck
        add r14, 8
        add r12, 24
        test eax, eax
        je sst_LBB74_18
        jmp sst_LBB74_4
sst_LBB74_24:
        and dword[game_linecount], 0
        push 1
        pop r15
        mov qword[game_linep], rbx
        mov byte[game_line], 0
        lea r12, [rbp - 200]
sst_LBB74_25:
        cmp qword[rbp - 72], r15
        je sst_LBB74_34
        lea rdi, [sst_L_str_317]
        call game_proutn
        mov edi, r15d
        push 2
        pop rsi
        call game_crami
        lea rdi, [sst_L_str_182]
        call game_proutn
        call game_scan
        cmp eax, 2
        jne sst_LBB74_29
        movsd xmm0, qword[game_aaitem]
        movsd qword[rbp - 64], xmm0
        movsd qword[r12 - 8], xmm0
        call game_scan
        cmp eax, 2
        jne sst_LBB74_29
        and dword[game_linecount], 0
        movsd xmm1, qword[game_aaitem]
        movsd qword[r12], xmm1
        mov qword[game_linep], rbx
        mov byte[game_line], 0
        movsd xmm0, qword[rbp - 64]
        mov r14, qword[rbp - 80]
        mov rdi, r14
        call game_targetcheck
        inc r15
        add r14, 8
        mov qword[rbp - 80], r14
        add r12, 24
        test eax, eax
        je sst_LBB74_25
        jmp sst_LBB74_4
sst_LBB74_29:
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_huh
sst_LBB74_30:
        push 2
        pop rax
        lea rcx, [rbp - 184]
sst_LBB74_31:
        cmp qword[rbp - 72], rax
        je sst_LBB74_33
        movaps xmm0, dqword[rbp - 208]
        movups dqword[rcx], xmm0
        movsd xmm0, qword[rbp - 120]
        movsd qword[rbp + 8*rax - 128], xmm0
        inc rax
        add rcx, 24
        jmp sst_LBB74_31
sst_LBB74_33:
        and dword[game_linecount], 0
        mov qword[game_linep], rbx
        mov byte[game_line], 0
sst_LBB74_34:
        mov dword[game_a+84], 1
        xor r12d, r12d
        push 1
        pop r14
        lea rbx, [sst_L_str_325]
        lea r15, [rbp - 136]
sst_LBB74_35:
        cmp r14, qword[rbp - 88]
        ja sst_LBB74_56
        test r12d, r12d
        jne sst_LBB74_56
        cmp dword[game_a+20], 68
        je sst_LBB74_39
        dec dword[game_a+24]
sst_LBB74_39:
        call game_Rand
        movsd qword[rbp - 64], xmm0
        call game_Rand
        addsd xmm0, qword[rbp - 64]
        mulsd xmm0, qword[sst_LCPI74_0]
        addsd xmm0, qword[sst_LCPI74_1]
        movapd xmm1, xmm0
        andpd xmm1, dqword[sst_LCPI74_2]
        xor r12d, r12d
        ucomisd xmm1, qword[sst_LCPI74_3]
        jb sst_LBB74_46
        movapd dqword[rbp - 64], xmm0
        call game_Rand
        addsd xmm0, qword[sst_LCPI74_4]
        movsd qword[rbp - 72], xmm0
        lea rdi, [sst_L_str_320]
        cmp r13d, 1
        je sst_LBB74_42
        lea rdi, [sst_L_str_318]
        call game_proutn
        mov edi, r14d
        push 2
        pop rsi
        call game_crami
        lea rdi, [sst_L_str_319]
sst_LBB74_42:
        call game_proutn
        push 1
        pop rdi
        call game_skip
        cmp r14, qword[rbp - 88]
        jae sst_LBB74_44
        lea rdi, [sst_L_str_321]
        call game_prout
sst_LBB74_44:
        call game_Rand
        movsd xmm1, qword[sst_LCPI74_5]
        ucomisd xmm1, xmm0
        jae sst_LBB74_55
        movapd xmm0, dqword[rbp - 64]
        mulsd xmm0, qword[rbp - 72]
        push 1
        pop r12
sst_LBB74_46:
        cmp dword[game_a+180], 0
        je sst_LBB74_48
        mulsd xmm0, qword[sst_LCPI74_4]
        jmp sst_LBB74_51
sst_LBB74_48:
        movsd xmm2, qword[game_a+328]
        xorpd xmm1, xmm1
        ucomisd xmm2, xmm1
        jne sst_LBB74_50
        jp sst_LBB74_50
        cmp dword[game_a+20], 68
        jne sst_LBB74_51
sst_LBB74_50:
        movsd xmm1, qword[game_a+320]
        mulsd xmm1, qword[sst_LCPI74_7]
        addsd xmm1, qword[sst_LCPI74_6]
        mulsd xmm0, xmm1
sst_LBB74_51:
        movapd dqword[rbp - 64], xmm0
        push 1
        pop rdi
        call game_skip
        mov rdi, rbx
        cmp r13d, 1
        je sst_LBB74_53
        lea rdi, [sst_L_str_323]
        call game_proutn
        mov edi, r14d
        push 2
        pop rsi
        call game_crami
        lea rdi, [sst_L_str_324]
sst_LBB74_53:
        call game_proutn
        movsd xmm0, qword[rbp + 8*r14 - 128]
        mov edi, dword[game_a+40]
        mov esi, dword[game_a+44]
        movapd xmm1, dqword[rbp - 64]
        mov rdx, r15
        call game_torpedo
        cmp dword[game_a+100], 0
        jne sst_LBB74_4
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rax, rax, 36
        lea rdx, [game_d]
        add rax, rdx
        inc r14
        cmp dword[rax + 4*rcx + 32], 1000
        jne sst_LBB74_35
        jmp sst_LBB74_4
sst_LBB74_55:
        lea rdi, [sst_L_str_322]
        call game_prout
        movsd xmm0, qword[game_a+400]
        movsd qword[rbp - 64], xmm0
        call game_Rand
        addsd xmm0, xmm0
        addsd xmm0, qword[sst_LCPI74_6]
        mulsd xmm0, qword[rbp - 64]
        movsd qword[game_damage+32], xmm0
sst_LBB74_56:
        cmp dword[game_d+4], 0
        jne sst_LBB74_4
        xor edi, edi
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_finish
        align 8
sst_LCPI75_0:
        dq 0x4024000000000000
sst_LCPI75_1:
        dq 0x3ff0000000000000
sst_LCPI75_2:
        dq 0x3fb999999999999a
sst_LCPI75_3:
        dq 0x3ffe8ec8a575c5d5
game_targetcheck:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        ucomisd xmm1, qword[sst_LCPI75_0]
        ja sst_LBB75_4
        movsd xmm2, qword[sst_LCPI75_1]
        ucomisd xmm2, xmm0
        ja sst_LBB75_4
        ucomisd xmm0, qword[sst_LCPI75_0]
        ja sst_LBB75_4
        ucomisd xmm2, xmm1
        ja sst_LBB75_4
        mov rbx, rdi
        cvtsi2sd xmm2, dword[game_a+44]
        subsd xmm1, xmm2
        movsd xmm3, qword[sst_LCPI75_2]
        mulsd xmm1, xmm3
        cvtsi2sd xmm2, dword[game_a+40]
        subsd xmm2, xmm0
        mulsd xmm2, xmm3
        xorpd xmm0, xmm0
        ucomisd xmm1, xmm0
        jne sst_LBB75_8
        jp sst_LBB75_8
        ucomisd xmm2, xmm0
        jne sst_LBB75_8
        jp sst_LBB75_8
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_899]
        call game_prout
        lea rdi, [sst_L_str_900]
        call game_prout
        lea rdi, [sst_L_str_901]
        call game_prout
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        jmp sst_LBB75_9
sst_LBB75_4:
        call game_huh
        push 1
        pop rbx
        jmp sst_LBB75_9
sst_LBB75_8:
        movapd xmm0, xmm1
        movapd xmm1, xmm2
        call atan2
        mulsd xmm0, qword[sst_LCPI75_3]
        movsd qword[rbx], xmm0
        xor ebx, ebx
sst_LBB75_9:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 8
sst_LCPI76_0:
        dq 0x4069000000000000
sst_LCPI76_1:
        dq 0xbf789374bc6a7efa
sst_LCPI76_3:
        dq 0x3feccccccccccccd
sst_LCPI76_4:
        dq 0x3fa999999999999a
sst_LCPI76_5:
        dq 0x3ff028f5c28f5c29
sst_LCPI76_6:
        dq 0x3ff0000000000000
sst_LCPI76_7:
        dq 0xc069000000000000
sst_LCPI76_8:
        dq 0x3f847ae147ae147b
sst_LCPI76_9:
        dq 0x3fefae147ae147ae
        align 16
sst_LCPI76_2:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
game_phasers:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        push 1
        pop r14
        mov edi, r14d
        call game_skip
        cmp dword[game_a+20], 68
        jne sst_LBB76_2
        lea rdi, [sst_L_str_326]
        jmp sst_LBB76_4
sst_LBB76_2:
        movsd xmm1, qword[game_damage+24]
        xorpd xmm0, xmm0
        ucomisd xmm1, xmm0
        jne sst_LBB76_3
        jnp sst_LBB76_7
sst_LBB76_3:
        lea rdi, [sst_L_str_327]
sst_LBB76_4:
        call game_prout
sst_LBB76_5:
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
sst_LBB76_6:
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB76_7:
        movsd xmm2, qword[game_damage+8]
        addsd xmm2, qword[game_damage+88]
        movsd xmm1, qword[game_a+328]
        movsd qword[rbp - 64], xmm1
        ucomisd xmm1, xmm0
        movsd qword[rbp - 112], xmm2
        jne sst_LBB76_34
        jp sst_LBB76_34
sst_LBB76_8:
        xorpd xmm0, xmm0
        xor ebx, ebx
        ucomisd xmm2, xmm0
        seta bl
        mov dword[game_a+84], 1
        xor ebx, 3
        mov dword[rbp - 52], 0
        push 2
        pop r13
        push 3
        pop r15
        lea r12, [sst_L_str_331]
        xor ecx, ecx
sst_LBB76_9:
        test ecx, ecx
        jne sst_LBB76_30
        call game_scan
        cmp eax, 2
        je sst_LBB76_15
        cmp eax, 1
        jne sst_LBB76_17
        mov rdi, r12
        call game_isit
        test eax, eax
        je sst_LBB76_20
        cmp dword[game_a+144], 0
        je sst_LBB76_26
        call game_scan
        mov edi, eax
        mov ecx, r14d
        jmp sst_LBB76_9
sst_LBB76_15:
        cmp dword[game_a+144], 0
        mov ecx, ebx
        mov edi, r13d
        jne sst_LBB76_9
        lea rdi, [sst_L_str_334]
        call game_prout
        mov ecx, r15d
        mov edi, r13d
        jmp sst_LBB76_9
sst_LBB76_17:
        cmp dword[game_a+144], 0
        movsd xmm0, qword[rbp - 112]
        je sst_LBB76_25
        xor edi, edi
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        mov ecx, r13d
        ja sst_LBB76_9
        lea rdi, [sst_L_str_335]
        call game_proutn
        xor ecx, ecx
        xor edi, edi
        jmp sst_LBB76_9
sst_LBB76_20:
        lea rdi, [sst_L_str_333]
        call game_isit
        test eax, eax
        je sst_LBB76_28
        movsd xmm0, qword[rbp - 112]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        seta dl
        mov eax, dword[game_a+144]
        test eax, eax
        setne sil
        mov ecx, r13d
        mov edi, r14d
        test dl, sil
        jne sst_LBB76_9
        test eax, eax
        jne sst_LBB76_24
        lea rdi, [sst_L_str_334]
        call game_prout
sst_LBB76_24:
        call game_scan
        mov edi, eax
        mov ecx, r15d
        jmp sst_LBB76_9
sst_LBB76_25:
        lea rdi, [sst_L_str_334]
        call game_prout
        jmp sst_LBB76_27
sst_LBB76_26:
        lea rdi, [sst_L_str_332]
        call game_prout
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
sst_LBB76_27:
        xor edi, edi
        mov ecx, r15d
        jmp sst_LBB76_9
sst_LBB76_28:
        lea rdi, [sst_L_str_147]
        call game_isit
        mov dword[rbp - 52], r14d
        mov ecx, 0
        mov edi, r14d
        test eax, eax
        jne sst_LBB76_9
sst_LBB76_29:
        call game_huh
        and dword[game_a+84], 0
        jmp sst_LBB76_6
sst_LBB76_30:
        cmp ecx, 1
        je sst_LBB76_43
        cmp ecx, 2
        jne sst_LBB76_36
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        movsd xmm0, qword[game_damage+88]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB76_33
        jnp sst_LBB76_41
sst_LBB76_33:
        lea rdi, [sst_L_str_343]
        call game_prout
        jmp sst_LBB76_42
sst_LBB76_34:
        movsd xmm0, qword[game_damage+104]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB76_35
        jnp sst_LBB76_39
sst_LBB76_35:
        lea rdi, [sst_L_str_328]
        jmp sst_LBB76_4
sst_LBB76_36:
        cmp edi, 1
        jne sst_LBB76_74
        lea rdi, [sst_L_str_147]
        call game_isit
        test eax, eax
        je sst_LBB76_73
        push 1
        pop rax
        mov dword[rbp - 52], eax
        call game_scan
        mov edi, eax
        jmp sst_LBB76_74
sst_LBB76_39:
        movsd xmm0, qword[sst_LCPI76_0]
        ucomisd xmm0, qword[game_a+312]
        jae sst_LBB76_72
        lea rdi, [sst_L_str_330]
        call game_prout
        movsd xmm2, qword[rbp - 112]
        jmp sst_LBB76_8
sst_LBB76_41:
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_344]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_345]
        call game_prout
        lea rdi, [sst_L_str_346]
        call game_prout
        lea rdi, [sst_L_str_347]
        call game_prout
        mov edi, ebx
        call game_skip
sst_LBB76_42:
        xor edi, edi
sst_LBB76_43:
        xorpd xmm0, xmm0
        movsd xmm1, qword[rbp - 64]
        cmpeqsd xmm1, xmm0
        movsd xmm0, qword[sst_LCPI76_0]
        movapd dqword[rbp - 144], xmm1
        andnpd xmm1, xmm0
        movapd dqword[rbp - 128], xmm1
        push 1
        pop rax
        mov dword[rbp - 96], 0
        xorpd xmm0, xmm0
        xor r15d, r15d
sst_LBB76_44:
        cmp eax, dword[game_a+144]
        jg sst_LBB76_65
        mov dword[rbp - 80], eax
        movsxd rbx, eax
        lea rax, [game_kx]
        movsxd r13, dword[rax + 4*rbx]
        lea rax, [game_ky]
        movsxd r12, dword[rax + 4*rbx]
        imul rax, r13, 11
        lea rcx, [game_quad]
        add rax, rcx
        movsx r14d, byte[r12 + rax]
        test r15b, 1
        jne sst_LBB76_47
        mov r15d, edi
        lea rdi, [sst_L_str_338]
        call game_proutn
        movsd xmm0, qword[game_a+312]
        addsd xmm0, qword[sst_LCPI76_1]
        subsd xmm0, qword[rbp - 128]
        xor edi, edi
        push 2
        pop rsi
        call game_cramf
        push 1
        pop rdi
        call game_skip
        mov edi, r15d
        xorpd xmm0, xmm0
sst_LBB76_47:
        movsd xmm1, qword[game_damage+8]
        xorpd xmm2, xmm2
        ucomisd xmm1, xmm2
        movsd qword[rbp - 48], xmm0
        jne sst_LBB76_48
        jnp sst_LBB76_52
sst_LBB76_48:
        mov eax, dword[game_a+40]
        sub eax, r13d
        mov ecx, eax
        neg ecx
        cmovs ecx, eax
        cmp ecx, 1
        jg sst_LBB76_50
        mov eax, dword[game_a+44]
        sub eax, r12d
        mov ecx, eax
        neg ecx
        cmovs ecx, eax
        cmp ecx, 2
        jl sst_LBB76_52
sst_LBB76_50:
        mov eax, r14d
        and al, -17
        cmp al, 67
        jne sst_LBB76_52
        mov edi, r14d
        call game_cramen
        lea rdi, [sst_L_str_348]
        call game_prout
        movsd xmm0, qword[rbp - 48]
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        and qword[rbp + 8*rbx - 320], 0
        mov byte[game_line], 0
        mov eax, dword[rbp - 80]
        inc eax
        xor edi, edi
        mov r15b, 1
        jmp sst_LBB76_44
sst_LBB76_52:
        test edi, edi
        jne sst_LBB76_56
        movsd xmm0, qword[rbp - 112]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        seta al
        and dword[game_linecount], 0
        lea rcx, [game_line]
        mov qword[game_linep], rcx
        mov byte[game_line], 0
        mov ecx, dword[rbp - 80]
        cmp ecx, dword[rbp - 96]
        setle cl
        or cl, al
        jne sst_LBB76_55
        lea rax, [game_kpower]
        movsd xmm0, qword[rax + 8*rbx]
        andps xmm0, dqword[sst_LCPI76_2]
        movaps dqword[rbp - 96], xmm0
        lea rax, [game_kdist]
        movsd xmm1, qword[rax + 8*rbx]
        movsd xmm0, qword[sst_LCPI76_3]
        call pow
        addsd xmm0, xmm0
        movapd xmm1, dqword[rbp - 96]
        divsd xmm1, xmm0
        movapd dqword[rbp - 96], xmm1
        call game_Rand
        mulsd xmm0, qword[sst_LCPI76_4]
        addsd xmm0, qword[sst_LCPI76_5]
        mulsd xmm0, qword[rbp - 96]
        addsd xmm0, qword[sst_LCPI76_6]
        cvttsd2si r15d, xmm0
        lea rdi, [sst_L_str_349]
        call game_proutn
        mov edi, r15d
        push 1
        pop rsi
        call game_crami
        lea rdi, [sst_L_str_350]
        call game_proutn
        mov eax, dword[rbp - 80]
        mov dword[rbp - 96], eax
sst_LBB76_55:
        lea rdi, [sst_L_str_351]
        call game_proutn
        xor edi, edi
        mov esi, r14d
        push 2
        pop rdx
        mov ecx, r13d
        mov r8d, r12d
        call game_crmena
        lea rdi, [sst_L_str_352]
        call game_proutn
        call game_scan
        mov edi, eax
        movsd xmm0, qword[rbp - 48]
sst_LBB76_56:
        test edi, edi
        je sst_LBB76_61
        cmp edi, 1
        je sst_LBB76_63
        movsd xmm1, qword[game_aaitem]
        xorpd xmm2, xmm2
        ucomisd xmm2, xmm1
        ja sst_LBB76_105
        movsd qword[rbp + 8*rbx - 320], xmm1
        addsd xmm0, xmm1
        movsd xmm3, qword[game_a+312]
        movapd xmm1, xmm3
        addsd xmm1, qword[sst_LCPI76_7]
        movapd xmm2, dqword[rbp - 144]
        andpd xmm3, xmm2
        andnpd xmm2, xmm1
        orpd xmm2, xmm3
        movsd qword[rbp - 48], xmm0
        ucomisd xmm0, xmm2
        jae sst_LBB76_62
        call game_scan
        mov edi, eax
        mov eax, dword[rbp - 80]
        inc eax
        mov r15b, 1
        movsd xmm0, qword[rbp - 48]
        jmp sst_LBB76_44
sst_LBB76_61:
        mov eax, dword[rbp - 80]
        cmp eax, 1
        setne r15b
        xor edi, edi
        jmp sst_LBB76_44
sst_LBB76_62:
        lea rdi, [sst_L_str_353]
        call game_prout
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        xor r15d, r15d
        push 1
        pop rax
        xor edi, edi
        movsd xmm0, qword[rbp - 48]
        jmp sst_LBB76_44
sst_LBB76_63:
        lea rdi, [sst_L_str_147]
        call game_isit
        test eax, eax
        je sst_LBB76_29
        mov r15b, 1
        call game_scan
        mov edi, eax
        push 1
        pop rax
        mov dword[rbp - 52], eax
        movsd xmm0, qword[rbp - 48]
        mov eax, dword[rbp - 80]
        jmp sst_LBB76_44
sst_LBB76_65:
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB76_66
        jnp sst_LBB76_105
sst_LBB76_66:
        cmp edi, 1
        movsd qword[rbp - 48], xmm0
        jne sst_LBB76_68
        lea rdi, [sst_L_str_147]
        call game_isit
        movsd xmm0, qword[rbp - 48]
        test eax, eax
        push 1
        pop rax
        mov ecx, dword[rbp - 52]
        cmovne ecx, eax
        mov dword[rbp - 52], ecx
sst_LBB76_68:
        and dword[game_linecount], 0
        xorpd xmm2, xmm2
        movsd xmm1, qword[rbp - 64]
        ucomisd xmm1, xmm2
        movsd xmm1, qword[game_a+312]
        subsd xmm1, xmm0
        movsd qword[game_a+312], xmm1
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        jne sst_LBB76_69
        jnp sst_LBB76_70
sst_LBB76_69:
        addsd xmm1, qword[sst_LCPI76_7]
        movsd qword[game_a+312], xmm1
        call game_checkshctrl
        test eax, eax
        jne sst_LBB76_6
sst_LBB76_70:
        lea rdi, [rbp - 320]
        call game_hittem
        mov dword[game_a+84], 1
        jmp sst_LBB76_71
sst_LBB76_72:
        lea rdi, [sst_L_str_329]
        jmp sst_LBB76_4
sst_LBB76_73:
        push 1
        pop rdi
sst_LBB76_74:
        cmp edi, 2
        je sst_LBB76_77
        cmp dword[game_a+144], 0
        je sst_LBB76_77
        mov ebx, edi
        lea rdi, [sst_L_str_336]
        call game_proutn
        movsd xmm1, qword[game_a+312]
        movsd xmm2, qword[sst_LCPI76_7]
        addsd xmm2, xmm1
        xorpd xmm0, xmm0
        cmpeqsd xmm0, qword[rbp - 64]
        andpd xmm1, xmm0
        andnpd xmm0, xmm2
        orpd xmm0, xmm1
        push 1
        pop r14
        push 2
        pop rsi
        mov edi, r14d
        call game_cramf
        mov edi, r14d
        call game_skip
        mov edi, ebx
sst_LBB76_77:
        movsd xmm4, qword[sst_LCPI76_7]
        xorpd xmm0, xmm0
        movsd xmm1, qword[rbp - 64]
        cmpeqsd xmm1, xmm0
        movapd dqword[rbp - 80], xmm1
        push 2
        pop r15
        lea r12, [sst_L_str_338]
        push 1
        pop r14
        lea r13, [sst_L_str_337]
sst_LBB76_78:
        cmp edi, 2
        jne sst_LBB76_81
        movsd xmm3, qword[game_aaitem]
        movsd xmm1, qword[game_a+312]
        movapd xmm2, xmm1
        addsd xmm2, xmm4
        movapd xmm0, dqword[rbp - 80]
        andpd xmm1, xmm0
        andnpd xmm0, xmm2
        orpd xmm0, xmm1
        ucomisd xmm3, xmm0
        jae sst_LBB76_82
        mov edi, r15d
        jmp sst_LBB76_90
sst_LBB76_81:
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        mov rdi, r13
        call game_proutn
        call game_scan
        movsd xmm4, qword[sst_LCPI76_7]
        mov edi, eax
        jmp sst_LBB76_78
sst_LBB76_82:
        movsd qword[rbp - 48], xmm3
        mov rdi, r12
        call game_proutn
        movsd xmm0, qword[rbp - 64]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        movsd xmm1, qword[game_a+312]
        movapd xmm0, xmm1
        addsd xmm0, qword[sst_LCPI76_7]
        jne sst_LBB76_85
        jp sst_LBB76_85
        movapd xmm0, xmm1
sst_LBB76_85:
        mov edi, r14d
        mov esi, r15d
        call game_cramf
        mov edi, r14d
        call game_skip
        movsd xmm0, qword[rbp - 64]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        movsd xmm1, qword[game_a+312]
        movapd xmm0, xmm1
        movsd xmm4, qword[sst_LCPI76_7]
        addsd xmm0, xmm4
        jne sst_LBB76_88
        movsd xmm3, qword[rbp - 48]
        jp sst_LBB76_89
        movapd xmm0, xmm1
        jmp sst_LBB76_89
sst_LBB76_88:
        movsd xmm3, qword[rbp - 48]
sst_LBB76_89:
        xor edi, edi
sst_LBB76_90:
        ucomisd xmm3, xmm0
        jae sst_LBB76_78
        xorpd xmm0, xmm0
        ucomisd xmm0, xmm3
        jae sst_LBB76_105
        movsd qword[rbp - 48], xmm3
        call game_scan
        cmp eax, 1
        jne sst_LBB76_94
        lea rdi, [sst_L_str_147]
        call game_isit
        test eax, eax
        push 1
        pop rax
        mov ecx, dword[rbp - 52]
        cmovne ecx, eax
        mov dword[rbp - 52], ecx
sst_LBB76_94:
        xorpd xmm0, xmm0
        movsd xmm1, qword[rbp - 64]
        ucomisd xmm1, xmm0
        movsd xmm0, qword[rbp - 48]
        jne sst_LBB76_95
        jnp sst_LBB76_96
sst_LBB76_95:
        movsd xmm1, qword[game_a+312]
        addsd xmm1, qword[sst_LCPI76_7]
        movsd qword[game_a+312], xmm1
        call game_checkshctrl
        movsd xmm0, qword[rbp - 48]
        test eax, eax
        jne sst_LBB76_6
sst_LBB76_96:
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        movsd xmm1, qword[game_a+312]
        subsd xmm1, xmm0
        movsd qword[game_a+312], xmm1
        mov eax, dword[game_a+144]
        movapd xmm2, xmm0
        test eax, eax
        je sst_LBB76_107
        xorpd xmm3, xmm3
        lea rbx, [game_kpower]
        lea r15, [game_kdist]
        movapd xmm2, xmm0
        xorpd xmm0, xmm0
sst_LBB76_98:
        cmp r14d, eax
        jg sst_LBB76_106
        movsxd r12, r14d
        and qword[rbp + 8*r12 - 320], 0
        ucomisd xmm3, xmm2
        jae sst_LBB76_104
        movapd dqword[rbp - 128], xmm0
        movsd xmm0, qword[rbx + 8*r12]
        andps xmm0, dqword[sst_LCPI76_2]
        movaps dqword[rbp - 80], xmm0
        movsd xmm1, qword[r15 + 8*r12]
        movsd xmm0, qword[sst_LCPI76_3]
        movapd dqword[rbp - 112], xmm2
        call pow
        addsd xmm0, xmm0
        movapd xmm1, dqword[rbp - 80]
        divsd xmm1, xmm0
        movapd dqword[rbp - 80], xmm1
        movsd qword[rbp + 8*r12 - 320], xmm1
        call game_Rand
        movapd xmm2, dqword[rbp - 112]
        xorpd xmm3, xmm3
        mulsd xmm0, qword[sst_LCPI76_4]
        addsd xmm0, qword[sst_LCPI76_8]
        movapd xmm1, dqword[rbp - 80]
        ucomisd xmm1, xmm2
        mulsd xmm0, xmm1
        addsd xmm1, xmm0
        movapd xmm4, xmm1
        movapd xmm1, xmm2
        subsd xmm1, xmm4
        jbe sst_LBB76_103
        ucomisd xmm3, xmm1
        jb sst_LBB76_103
        movsd qword[rbp + 8*r12 - 320], xmm2
sst_LBB76_103:
        mov eax, dword[game_a+144]
        movapd xmm2, xmm1
        cmplesd xmm2, xmm3
        andnpd xmm2, xmm0
        movapd xmm0, dqword[rbp - 128]
        addsd xmm0, xmm2
        movapd xmm2, xmm1
sst_LBB76_104:
        inc r14d
        jmp sst_LBB76_98
sst_LBB76_105:
        and dword[game_a+84], 0
        jmp sst_LBB76_5
sst_LBB76_106:
        xorpd xmm1, xmm1
        cmpltsd xmm1, xmm2
        addsd xmm2, xmm0
        andpd xmm2, xmm1
        andnpd xmm1, xmm0
        orpd xmm1, xmm2
        movapd dqword[rbp - 80], xmm1
        lea rdi, [rbp - 320]
        call game_hittem
        movapd xmm2, dqword[rbp - 80]
        movsd xmm0, qword[rbp - 48]
sst_LBB76_107:
        xorpd xmm1, xmm1
        ucomisd xmm2, xmm1
        seta cl
        mov eax, dword[game_a+100]
        test eax, eax
        sete dl
        and dl, cl
        cmp dl, 1
        jne sst_LBB76_113
        cmp dword[game_a+224], 0
        je sst_LBB76_118
        lea rdi, [sst_L_str_339]
        call game_proutn
        cmp dword[game_a+144], 0
        jle sst_LBB76_111
        lea rdi, [sst_L_str_340]
        call game_proutn
sst_LBB76_111:
        lea rdi, [sst_L_str_341]
        jmp sst_LBB76_112
sst_LBB76_118:
        push 2
        pop rsi
        movapd xmm0, xmm2
        xor edi, edi
        call game_cramf
        lea rdi, [sst_L_str_342]
sst_LBB76_112:
        call game_prout
sst_LBB76_71:
        mov eax, dword[game_a+100]
        movsd xmm0, qword[rbp - 48]
sst_LBB76_113:
        test eax, eax
        jne sst_LBB76_6
        xorpd xmm2, xmm2
        movsd xmm1, qword[rbp - 64]
        ucomisd xmm1, xmm2
        jne sst_LBB76_115
        jnp sst_LBB76_122
sst_LBB76_115:
        movsd qword[rbp - 48], xmm0
        push 1
        pop rdi
        call game_skip
        cmp dword[rbp - 52], 0
        jne sst_LBB76_120
        call game_Rand
        ucomisd xmm0, qword[sst_LCPI76_9]
        jae sst_LBB76_119
        lea rdi, [sst_L_str_251]
        call game_prout
        jmp sst_LBB76_121
sst_LBB76_119:
        lea rdi, [sst_L_str_354]
        call game_prout
        lea rdi, [sst_L_str_355]
        call game_proutn
        lea rdi, [sst_L_str_356]
        call game_prout
sst_LBB76_120:
        and qword[game_a+328], 0
sst_LBB76_121:
        movsd xmm0, qword[rbp - 48]
sst_LBB76_122:
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_overheat
        align 8
sst_LCPI77_0:
        dq 0x3fefef9db22d0e56
sst_LCPI77_1:
        dq 0x3fe999999999999a
sst_LCPI77_2:
        dq 0xbfc999999999999a
sst_LCPI77_3:
        dq 0x3f889374bc6a7efa
game_checkshctrl:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        movsd qword[rbp - 32], xmm0
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        call game_Rand
        movsd xmm1, qword[sst_LCPI77_0]
        ucomisd xmm1, xmm0
        jbe sst_LBB77_2
        lea rdi, [sst_L_str_254]
        call game_prout
        xor ebx, ebx
        jmp sst_LBB77_7
sst_LBB77_2:
        lea rdi, [sst_L_str_265]
        call game_proutn
        push 2
        pop rdi
        call game_skip
        movsd xmm0, qword[game_a+320]
        movsd xmm1, qword[rbp - 32]
        movapd xmm4, xmm1
        mulsd xmm4, xmm0
        divsd xmm4, qword[game_a+288]
        movsd xmm3, qword[sst_LCPI77_1]
        mulsd xmm3, xmm4
        addsd xmm1, xmm3
        movsd xmm2, qword[game_a+312]
        subsd xmm2, xmm1
        movsd qword[game_a+312], xmm2
        movsd xmm1, qword[sst_LCPI77_2]
        mulsd xmm1, xmm4
        addsd xmm1, xmm0
        movsd qword[game_a+320], xmm1
        xorpd xmm0, xmm0
        ucomisd xmm0, xmm2
        jae sst_LBB77_3
        lea rdi, [sst_L_str_903]
        movsd qword[rbp - 48], xmm3
        movsd qword[rbp - 40], xmm4
        call game_proutn
        push 2
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_904]
        call game_prout
        call game_Rand
        movsd xmm1, qword[rbp - 40]
        mulsd xmm1, xmm0
        mulsd xmm1, qword[sst_LCPI77_3]
        cvttsd2si r14d, xmm1
        mov edi, ebx
        call game_skip
        movsd xmm0, qword[rbp - 48]
        call game_fry
        test r14d, r14d
        je sst_LBB77_6
        push 1
        pop r15
        mov edi, r15d
        call game_skip
        lea rdi, [sst_L_str_905]
        call game_prout
        lea rdi, [sst_L_str_85]
        call game_proutn
        mov edi, r14d
        mov esi, r15d
        call game_crami
        lea rdi, [sst_L_str_906]
        call game_prout
        add dword[game_a+72], r14d
sst_LBB77_6:
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_907]
        call game_prout
        lea rdi, [sst_L_str_908]
        call game_prout
        movsd xmm0, qword[rbp - 32]
        call game_overheat
        jmp sst_LBB77_7
sst_LBB77_3:
        lea rdi, [sst_L_str_902]
        call game_proutn
        mov edi, ebx
        call game_skip
        call game_stars
        push 11
        pop rdi
        call game_finish
sst_LBB77_7:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 8
sst_LCPI78_0:
        dq 0x3f847ae147ae147b
sst_LCPI78_1:
        dq 0x3feccccccccccccd
sst_LCPI78_4:
        dq 0x3f747ae147ae147b
sst_LCPI78_5:
        dq 0x3fd999999999999a
        align 16
sst_LCPI78_2:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
sst_LCPI78_3:
        dq 0x8000000000000000
        dq 0x8000000000000000
game_hittem:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rdi
        mov r14d, dword[game_a+144]
        push 1
        pop r15
        mov edi, r15d
        call game_skip
        xorpd xmm0, xmm0
        mov r12d, r15d
        mov qword[rbp - 56], rbx
        mov dword[rbp - 48], r14d
sst_LBB78_1:
        cmp r15d, r14d
        jg sst_LBB78_18
        movsxd rax, r15d
        movsd xmm1, qword[rbx + 8*rax]
        ucomisd xmm1, xmm0
        jne sst_LBB78_3
        jnp sst_LBB78_17
sst_LBB78_3:
        movsd qword[rbp - 80], xmm1
        call game_Rand
        mulsd xmm0, qword[sst_LCPI78_0]
        addsd xmm0, qword[sst_LCPI78_1]
        mov dword[rbp - 44], r12d
        movsxd rbx, r12d
        lea rax, [game_kdist]
        movsd xmm1, qword[rax + 8*rbx]
        call pow
        movsd xmm4, qword[rbp - 80]
        mulsd xmm4, xmm0
        lea rax, [game_kpower]
        movsd xmm3, qword[rax + 8*rbx]
        movapd xmm0, xmm3
        andpd xmm0, dqword[sst_LCPI78_2]
        movapd xmm1, xmm4
        addsd xmm1, xmm4
        minsd xmm1, xmm0
        movapd xmm0, xmm3
        xorpd xmm2, xmm2
        cmpltsd xmm0, xmm2
        movapd xmm2, xmm0
        andnpd xmm2, xmm1
        xorpd xmm1, dqword[sst_LCPI78_3]
        andpd xmm1, xmm0
        orpd xmm1, xmm2
        movapd dqword[rbp - 96], xmm3
        movapd xmm0, xmm3
        subsd xmm0, xmm1
        movapd dqword[rbp - 80], xmm0
        movsd qword[rax + 8*rbx], xmm0
        lea rax, [game_kx]
        movsxd r13, dword[rax + 4*rbx]
        lea rax, [game_ky]
        movsxd r12, dword[rax + 4*rbx]
        ucomisd xmm4, qword[sst_LCPI78_4]
        lea rdi, [sst_L_str_358]
        jbe sst_LBB78_5
        movapd xmm0, xmm4
        xor edi, edi
        push 2
        pop rsi
        call game_cramf
        lea rdi, [sst_L_str_357]
sst_LBB78_5:
        call game_proutn
        imul rax, r13, 11
        lea rcx, [game_quad]
        add rax, rcx
        movsx r14d, byte[r12 + rax]
        xor edi, edi
        mov esi, r14d
        push 2
        pop rdx
        mov ecx, r13d
        mov r8d, r12d
        call game_crmena
        push 1
        pop rdi
        call game_skip
        xorpd xmm0, xmm0
        movapd xmm1, dqword[rbp - 80]
        ucomisd xmm1, xmm0
        jne sst_LBB78_10
        jp sst_LBB78_10
        mov edi, r13d
        mov esi, r12d
        mov edx, r14d
        mov ecx, r13d
        mov r8d, r12d
        call game_deadkl
        cmp dword[game_d+4], 0
        jne sst_LBB78_8
        xor edi, edi
        call game_finish
sst_LBB78_8:
        cmp dword[game_a+100], 0
        mov rbx, qword[rbp - 56]
        mov r14d, dword[rbp - 48]
        xorpd xmm0, xmm0
        mov r12d, dword[rbp - 44]
        jne sst_LBB78_18
        dec r12d
        jmp sst_LBB78_17
sst_LBB78_10:
        jbe sst_LBB78_11
        call game_Rand
        ucomisd xmm0, qword[sst_LCPI78_1]
        mov r14d, dword[rbp - 48]
        jb sst_LBB78_15
        call game_Rand
        movsd xmm1, qword[sst_LCPI78_5]
        mulsd xmm0, xmm1
        addsd xmm0, xmm1
        movapd xmm1, dqword[rbp - 96]
        mulsd xmm1, xmm0
        movapd xmm0, dqword[rbp - 80]
        ucomisd xmm1, xmm0
        jb sst_LBB78_15
        lea rdi, [sst_L_str_359]
        call game_proutn
        push 2
        pop rdi
        mov esi, r13d
        mov edx, r12d
        call game_cramlc
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_360]
        call game_prout
        movapd xmm0, dqword[rbp - 80]
        xorpd xmm0, dqword[sst_LCPI78_3]
        lea rax, [game_kpower]
        movlpd qword[rax + 8*rbx], xmm0
sst_LBB78_15:
        mov rbx, qword[rbp - 56]
        xorpd xmm0, xmm0
        jmp sst_LBB78_16
sst_LBB78_11:
        mov rbx, qword[rbp - 56]
        mov r14d, dword[rbp - 48]
sst_LBB78_16:
        mov r12d, dword[rbp - 44]
sst_LBB78_17:
        inc r15d
        inc r12d
        jmp sst_LBB78_1
sst_LBB78_18:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
sst_LCPI79_0:
        dq 0x4097700000000000
sst_LCPI79_1:
        dq 0xc097700000000000
sst_LCPI79_2:
        dq 0x3f38e757928e0c9e
sst_LCPI79_3:
        dq 0x3ff0000000000000
game_overheat:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        ucomisd xmm0, qword[sst_LCPI79_0]
        jbe sst_LBB79_3
        addsd xmm0, qword[sst_LCPI79_1]
        mulsd xmm0, qword[sst_LCPI79_2]
        movsd qword[rbp - 8], xmm0
        call game_Rand
        movsd xmm1, qword[rbp - 8]
        ucomisd xmm1, xmm0
        jb sst_LBB79_3
        lea rdi, [sst_L_str_909]
        call game_prout
        movsd xmm0, qword[game_a+400]
        movsd qword[rbp - 16], xmm0
        call game_Rand
        movsd xmm1, qword[sst_LCPI79_3]
        addsd xmm0, xmm1
        mulsd xmm0, qword[rbp - 16]
        movsd xmm2, qword[rbp - 8]
        addsd xmm2, xmm1
        mulsd xmm2, xmm0
        movsd qword[game_damage+24], xmm2
sst_LBB79_3:
        add rsp, 16
        pop rbp
        ret
        align 8
sst_LCPI80_0:
        dq 0x4004000000000000
sst_LCPI80_1:
        dq 0x4059000000000000
sst_LCPI80_2:
        dq 0x4069000000000000
game_capture:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        and dword[game_a+84], 0
        and qword[game_a+376], 0
        cmp dword[game_d+1068], 0
        je sst_LBB80_1
        cmp dword[game_a+20], 68
        setne al
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_damage+72]
        setb cl
        test al, cl
        jne sst_LBB80_5
        cmp dword[game_a+180], 0
        jne sst_LBB80_5
        movsd xmm0, qword[game_damage+96]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB80_7
        jnp sst_LBB80_8
sst_LBB80_7:
        lea rsi, [sst_L_str_363]
        jmp sst_LBB80_2
sst_LBB80_1:
        lea rsi, [sst_L_str_361]
        jmp sst_LBB80_2
sst_LBB80_5:
        lea rsi, [sst_L_str_362]
sst_LBB80_2:
        xor edi, edi
        xor eax, eax
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp game_fprintf
sst_LBB80_8:
        cmp dword[game_a+64], 0
        jle sst_LBB80_9
        call game_selectklingon
        mov rcx, 4587366580439587226
        mov qword[game_a+376], rcx
        mov dword[game_a+84], 1
        movsxd r14, eax
        lea rax, [game_kpower]
        cvtsi2sd xmm0, dword[game_a+144]
        mulsd xmm0, qword[rax + 8*r14]
        movsd xmm1, qword[game_a+312]
        divsd xmm1, xmm0
        mulsd xmm1, qword[sst_LCPI80_0]
        cvttpd2dq xmm0, xmm1
        cvtdq2pd xmm0, xmm0
        movapd dqword[rbp - 48], xmm0
        call game_Rand
        mulsd xmm0, qword[sst_LCPI80_1]
        movapd xmm1, dqword[rbp - 48]
        ucomisd xmm1, xmm0
        jbe sst_LBB80_17
        lea r15, [game_kx]
        mov edx, dword[r15 + 4*r14]
        lea r12, [game_ky]
        mov ecx, dword[r12 + 4*r14]
        lea rsi, [sst_L_str_365]
        xor edi, edi
        xor eax, eax
        call game_fprintf
        call game_Rand
        mulsd xmm0, qword[sst_LCPI80_2]
        cvttsd2si ebx, xmm0
        test ebx, ebx
        jle sst_LBB80_13
        mov edx, 200
        sub edx, ebx
        lea rsi, [sst_L_str_366]
        xor edi, edi
        xor eax, eax
        call game_fprintf
sst_LBB80_13:
        mov eax, dword[game_d+1068]
        mov edx, ebx
        sub edx, eax
        jle sst_LBB80_15
        lea rsi, [sst_L_str_367]
        xor edi, edi
        xor eax, eax
        call game_fprintf
        mov eax, dword[game_d+1068]
        mov ebx, eax
sst_LBB80_15:
        sub eax, ebx
        mov dword[game_d+1068], eax
        lea rsi, [sst_L_str_368]
        xor edi, edi
        mov edx, ebx
        xor eax, eax
        call game_fprintf
        movsxd rcx, dword[r15 + 4*r14]
        movsxd rsi, dword[r12 + 4*r14]
        imul rax, rcx, 11
        lea rdx, [game_quad]
        add rdx, rax
        movsx edx, byte[rsi + rdx]
        mov edi, ecx
        mov r8d, esi
        call game_deadkl
        cmp dword[game_d+4], 0
        je sst_LBB80_16
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB80_9:
        lea rsi, [sst_L_str_364]
        jmp sst_LBB80_2
sst_LBB80_17:
        lea rsi, [sst_L_str_369]
        jmp sst_LBB80_2
sst_LBB80_16:
        xor edi, edi
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp game_finish
        align 8
sst_LCPI81_0:
        dq 0x412e848000000000
game_selectklingon:
        movsxd rcx, dword[game_a+144]
        cmp rcx, 2
        jge sst_LBB81_3
        push 1
        pop rax
        ret
sst_LBB81_3:
        push rbp
        mov rbp, rsp
        movsd xmm0, qword[sst_LCPI81_0]
        push 1
        pop rdx
        lea rsi, [game_kx]
        lea rdi, [game_ky]
        lea r8, [game_quad]
        lea r9, [game_kpower]
sst_LBB81_4:
        cmp rdx, rcx
        ja sst_LBB81_9
        movsxd r10, dword[rsi + 4*rdx]
        movsxd r11, dword[rdi + 4*rdx]
        imul r10, r10, 11
        add r10, r8
        cmp byte[r11 + r10], 82
        je sst_LBB81_8
        movsd xmm1, qword[r9 + 8*rdx]
        ucomisd xmm0, xmm1
        jbe sst_LBB81_8
        mov eax, edx
        movapd xmm0, xmm1
sst_LBB81_8:
        inc rdx
        jmp sst_LBB81_4
sst_LBB81_9:
        pop rbp
        ret
        align 8
sst_LCPI82_0:
        dq 0x402e000000000000
sst_LCPI82_1:
        dq 0x3fe0c152454731ee
sst_LCPI82_4:
        dq 0x3ff8000000000000
sst_LCPI82_5:
        dq 0x3fb999999999999a
sst_LCPI82_6:
        dq 0x3ee4f8b588e368f1
sst_LCPI82_7:
        dq 0x4024000000000000
sst_LCPI82_8:
        dq 0x3fe0000000000000
sst_LCPI82_13:
        dq 0x4049000000000000
        align 16
sst_LCPI82_2:
        dq 0x8000000000000000
        dq 0x8000000000000000
sst_LCPI82_3:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
sst_LCPI82_9:
        dq 0x3fe0000000000000
        dq 0x3fe0000000000000
sst_LCPI82_10:
        dd 4294967285
        dd 4294967285
        dd 4294967285
        dd 4294967285
sst_LCPI82_11:
        dd 2147483648
        dd 2147483648
        dd 2147483648
        dd 2147483648
sst_LCPI82_12:
        dd 2147483637
        dd 2147483637
        dd 2147483637
        dd 2147483637
sst_LCPI82_14:
        dd 4294967286
        dd 4294967286
        db 4 dup 0
        db 4 dup 0
sst_LCPI82_15:
        dd 1
        dd 1
        db 4 dup 0
        db 4 dup 0
sst_LCPI82_16:
        dd 80
        dd 80
        db 4 dup 0
        db 4 dup 0
sst_LCPI82_17:
        dd 161
        dd 161
        db 4 dup 0
        db 4 dup 0
sst_LCPI82_18:
        dd 9
        dd 9
        db 4 dup 0
        db 4 dup 0
sst_LCPI82_19:
        dd 10
        dd 10
        db 4 dup 0
        db 4 dup 0
game_lmove:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        cmp dword[game_a+124], 0
        je sst_LBB82_2
        lea rdi, [sst_L_str_370]
        call game_prout
        and dword[game_a+124], 0
sst_LBB82_2:
        movsd xmm0, qword[sst_LCPI82_0]
        subsd xmm0, qword[game_a+368]
        mulsd xmm0, qword[sst_LCPI82_1]
        movsd qword[rbp - 64], xmm0
        call sin
        movapd dqword[rbp - 128], xmm0
        movsd xmm0, qword[rbp - 64]
        call cos
        movapd xmm7, dqword[rbp - 128]
        movapd xmm3, xmm0
        movapd xmm1, dqword[sst_LCPI82_3]
        movapd xmm11, xmm7
        andpd xmm11, xmm1
        cmp dword[game_a+180], 0
        andpd xmm1, xmm0
        movsd xmm0, qword[game_d+1072]
        movsd xmm13, qword[game_a+376]
        movsd xmm8, qword[game_future+16]
        je sst_LBB82_5
        movapd xmm2, xmm0
        addsd xmm2, xmm13
        ucomisd xmm2, xmm8
        jb sst_LBB82_5
        movsd xmm0, qword[game_a+272]
        mulsd xmm0, qword[sst_LCPI82_4]
        movapd dqword[rbp - 112], xmm1
        cvtsi2sd xmm1, dword[game_d+8]
        divsd xmm0, xmm1
        movapd dqword[rbp - 80], xmm11
        movapd dqword[rbp - 64], xmm3
        movsd qword[rbp - 96], xmm2
        call game_expran
        movapd xmm1, dqword[rbp - 112]
        movapd xmm3, dqword[rbp - 64]
        movapd xmm11, dqword[rbp - 80]
        movapd xmm7, dqword[rbp - 128]
        movsd xmm8, qword[rbp - 96]
        addsd xmm8, xmm0
        movsd qword[game_future+16], xmm8
        movsd xmm0, qword[game_d+1072]
        movsd xmm13, qword[game_a+376]
sst_LBB82_5:
        maxsd xmm11, xmm1
        movapd xmm10, xmm0
        addsd xmm10, xmm13
        ucomisd xmm10, xmm8
        movsd xmm12, qword[game_a+360]
        jb sst_LBB82_7
        mov dword[game_a+20], 82
        movapd xmm1, xmm8
        subsd xmm1, xmm0
        mulsd xmm12, xmm1
        divsd xmm12, xmm13
        addsd xmm12, qword[sst_LCPI82_5]
        movsd qword[game_a+360], xmm12
        addsd xmm1, qword[sst_LCPI82_6]
        movsd qword[game_a+376], xmm1
        movapd xmm13, xmm1
sst_LBB82_7:
        mov rcx, qword[game_a+40]
        movq xmm0, rcx
        pshufd xmm1, xmm0, 85
        movd eax, xmm1
        movsxd rdx, ecx
        movsxd rsi, eax
        imul rdx, rdx, 11
        lea r12, [game_quad]
        add rdx, r12
        mov byte[rsi + rdx], 46
        movsd xmm1, qword[sst_LCPI82_7]
        mulsd xmm1, xmm12
        mulsd xmm1, xmm11
        movsd xmm2, qword[sst_LCPI82_8]
        addsd xmm2, xmm1
        cvttsd2si edx, xmm2
        test edx, edx
        jle sst_LBB82_15
        xorpd xmm7, dqword[sst_LCPI82_2]
        unpcklpd xmm7, xmm3
        movapd xmm2, xmm11
        unpcklpd xmm2, xmm11
        divpd xmm7, xmm2
        cvtdq2pd xmm14, xmm0
        xor esi, esi
        movapd xmm2, dqword[sst_LCPI82_9]
        movdqa xmm3, dqword[sst_LCPI82_10]
        movdqa xmm4, dqword[sst_LCPI82_11]
        movdqa xmm5, dqword[sst_LCPI82_12]
sst_LBB82_9:
        inc esi
        cmp esi, edx
        jg sst_LBB82_16
        addpd xmm14, xmm7
        movapd xmm6, xmm14
        addpd xmm6, xmm2
        cvttpd2dq xmm9, xmm6
        pshufd xmm6, xmm9, 80
        paddd xmm6, xmm3
        pxor xmm6, xmm4
        pcmpgtd xmm6, xmm5
        movmskpd edi, xmm6
        xor edi, 3
        jne sst_LBB82_29
        movd r14d, xmm9
        pshufd xmm6, xmm9, 85
        movd ebx, xmm6
        imul rdi, r14, 11
        add rdi, r12
        movzx r15d, byte[rbx + rdi]
        cmp r15d, 46
        je sst_LBB82_9
        movapd dqword[rbp - 96], xmm14
        movapd dqword[rbp - 128], xmm7
        movaps dqword[rbp - 64], xmm9
        psubd xmm0, xmm9
        cvtdq2pd xmm1, xmm0
        mulpd xmm1, xmm1
        movapd xmm0, xmm1
        unpckhpd xmm0, xmm1
        addsd xmm0, xmm1
        movsd qword[rbp - 80], xmm12
        movsd qword[rbp - 112], xmm13
        call sqrt
        movsd xmm2, qword[rbp - 112]
        movsd xmm1, qword[rbp - 80]
        mulsd xmm0, qword[sst_LCPI82_5]
        movsd qword[game_a+360], xmm0
        lea eax, [r15 - 32]
        cmp eax, 52
        ja sst_LBB82_50
        mov rcx, 7890129800658944
        bt rcx, rax
        jae sst_LBB82_44
        movaps xmm0, dqword[rbp - 64]
        movlps qword[game_a+40], xmm0
        xor edi, edi
        mov esi, r15d
        mov edx, r14d
        mov ecx, ebx
        call game_ram
        movapd xmm2, dqword[rbp - 64]
        movsd xmm0, qword[game_a+40]
        jmp sst_LBB82_17
sst_LBB82_15:
        jmp sst_LBB82_17
sst_LBB82_16:
        sub ecx, r14d
        cvtsi2sd xmm1, ecx
        mulsd xmm1, xmm1
        sub eax, ebx
        cvtsi2sd xmm0, eax
        mulsd xmm0, xmm0
        addsd xmm0, xmm1
        movaps dqword[rbp - 64], xmm9
        call sqrt
        movapd xmm2, dqword[rbp - 64]
        mulsd xmm0, qword[sst_LCPI82_5]
        movsd qword[game_a+360], xmm0
        movlpd qword[game_a+40], xmm2
        movapd xmm0, xmm2
sst_LBB82_17:
        mov al, byte[game_a+28]
        movd ecx, xmm0
        movsxd rcx, ecx
        pshufd xmm0, xmm0, 85
        movd edx, xmm0
        movsxd rdx, edx
        imul rcx, rcx, 11
        add r12, rcx
        mov byte[rdx + r12], al
        mov eax, dword[game_a+144]
        test eax, eax
        je sst_LBB82_27
        push 1
        pop r15
        lea r13, [game_ky]
        lea rbx, [game_kdist]
        lea r14, [game_kavgd]
        movapd dqword[rbp - 64], xmm2
sst_LBB82_19:
        cmp r15d, eax
        jg sst_LBB82_21
        movsxd r12, r15d
        movd xmm0, dword[r13 + 4*r12]
        lea rax, [game_kx]
        movd xmm1, dword[rax + 4*r12]
        punpckldq xmm1, xmm0
        movapd xmm0, xmm2
        psubd xmm0, xmm1
        cvtdq2pd xmm1, xmm0
        mulpd xmm1, xmm1
        movapd xmm0, xmm1
        unpckhpd xmm0, xmm1
        addsd xmm0, xmm1
        call sqrt
        movapd xmm2, dqword[rbp - 64]
        movsd xmm1, qword[rbx + 8*r12]
        addsd xmm1, xmm0
        mulsd xmm1, qword[sst_LCPI82_8]
        movsd qword[r14 + 8*r12], xmm1
        movsd qword[rbx + 8*r12], xmm0
        inc r15d
        mov eax, dword[game_a+144]
        jmp sst_LBB82_19
sst_LBB82_21:
        call game_sortkl
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rax, rax, 36
        lea rdx, [game_d]
        add rdx, rax
        cmp dword[rdx + 4*rcx + 32], 1000
        je sst_LBB82_24
        cmp dword[game_a+200], 0
        jne sst_LBB82_24
        xor edi, edi
        call game_attack
sst_LBB82_24:
        movsxd rax, dword[game_a+144]
        push 1
        pop rcx
sst_LBB82_25:
        cmp rcx, rax
        jg sst_LBB82_27
        movq xmm0, qword[rbx + 8*rcx]
        movq qword[r14 + 8*rcx], xmm0
        inc rcx
        jmp sst_LBB82_25
sst_LBB82_27:
        call game_newcnd
        and dword[game_a+200], 0
sst_LBB82_28:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB82_29:
        cmp dword[game_a+144], 0
        je sst_LBB82_39
        cmp dword[game_a+200], 2
        je sst_LBB82_39
        cmp dword[game_a+180], 0
        jne sst_LBB82_39
        movapd dqword[rbp - 80], xmm11
        movsd qword[rbp - 96], xmm10
        movaps dqword[rbp - 64], xmm9
        movsd qword[rbp - 112], xmm8
        movapd dqword[rbp - 128], xmm7
        call game_newcnd
        push 1
        pop rbx
        lea r15, [game_ky]
        lea r13, [game_kdist]
        lea r12, [game_kavgd]
sst_LBB82_33:
        cmp ebx, dword[game_a+144]
        movdqa xmm2, dqword[rbp - 64]
        jg sst_LBB82_35
        movsxd r14, ebx
        movd xmm0, dword[r15 + 4*r14]
        lea rax, [game_kx]
        movd xmm1, dword[rax + 4*r14]
        punpckldq xmm1, xmm0
        movdqa xmm0, xmm2
        psubd xmm0, xmm1
        cvtdq2pd xmm1, xmm0
        mulpd xmm1, xmm1
        movapd xmm0, xmm1
        unpckhpd xmm0, xmm1
        addsd xmm0, xmm1
        call sqrt
        addsd xmm0, qword[r13 + 8*r14]
        mulsd xmm0, qword[sst_LCPI82_8]
        movsd qword[r12 + 8*r14], xmm0
        inc ebx
        jmp sst_LBB82_33
sst_LBB82_35:
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rax, rax, 36
        lea rdx, [game_d]
        add rdx, rax
        cmp dword[rdx + 4*rcx + 32], 1000
        je sst_LBB82_37
        xor edi, edi
        call game_attack
sst_LBB82_37:
        cmp dword[game_a+100], 0
        lea r12, [game_quad]
        jne sst_LBB82_28
        movq xmm0, qword[game_a+40]
        movsd xmm1, qword[game_a+360]
        mulsd xmm1, qword[sst_LCPI82_7]
        movapd xmm2, dqword[rbp - 80]
        mulsd xmm2, xmm1
        movapd xmm1, xmm2
        movapd xmm7, dqword[rbp - 128]
        movsd xmm8, qword[rbp - 112]
        movsd xmm10, qword[rbp - 96]
sst_LBB82_39:
        imul eax, dword[game_a+32], 10
        imul ecx, dword[game_a+36], 10
        movd xmm2, ecx
        movd xmm3, eax
        punpckldq xmm3, xmm2
        paddd xmm3, xmm0
        paddd xmm3, dqword[sst_LCPI82_14]
        cvtdq2pd xmm0, xmm3
        unpcklpd xmm1, xmm1
        mulpd xmm7, xmm1
        addpd xmm7, xmm0
        addpd xmm7, dqword[sst_LCPI82_9]
        cvttpd2dq xmm3, xmm7
        mov cl, 1
        movdqa xmm0, dqword[sst_LCPI82_15]
        movdqa xmm1, dqword[sst_LCPI82_16]
        movdqa xmm2, dqword[sst_LCPI82_17]
sst_LBB82_40:
        mov eax, ecx
        movdqa xmm4, xmm0
        pcmpgtd xmm4, xmm3
        movdqa xmm5, xmm0
        psubd xmm5, xmm3
        pand xmm5, xmm4
        movdqa xmm7, xmm4
        pandn xmm7, xmm3
        por xmm7, xmm5
        movdqa xmm5, xmm7
        pcmpgtd xmm5, xmm1
        movdqa xmm3, xmm2
        psubd xmm3, xmm7
        movdqa xmm6, xmm5
        pandn xmm6, xmm7
        pand xmm3, xmm5
        por xmm3, xmm6
        shufps xmm5, xmm4, 20
        movmskps edx, xmm5
        xor ecx, ecx
        test edx, edx
        jne sst_LBB82_40
        test al, 1
        jne sst_LBB82_47
        mov eax, dword[game_a+80]
        inc eax
        mov dword[game_a+80], eax
        cmp eax, 3
        jne sst_LBB82_46
        push 5
        jmp sst_LBB82_52
sst_LBB82_44:
        test rax, rax
        jne sst_LBB82_50
        push 1
        pop r15
        mov edi, r15d
        call game_skip
        lea rdi, [sst_L_str_265]
        call game_proutn
        mov edi, r15d
        call game_skip
        lea rdi, [sst_L_str_36]
        call game_proutn
        call game_crmshp
        lea rdi, [sst_L_str_374]
        call game_proutn
        push 2
        pop rdi
        mov esi, r14d
        mov edx, ebx
        call game_cramlc
        mov edi, r15d
        call game_skip
        push 20
        jmp sst_LBB82_52
sst_LBB82_46:
        lea rdi, [sst_L_str_371]
        movsd qword[rbp - 112], xmm8
        movsd qword[rbp - 96], xmm10
        movapd dqword[rbp - 64], xmm7
        call game_prout
        movapd xmm7, dqword[rbp - 64]
        movsd xmm10, qword[rbp - 96]
        movsd xmm8, qword[rbp - 112]
sst_LBB82_47:
        ucomisd xmm10, xmm8
        jae sst_LBB82_28
        movdqa xmm2, dqword[sst_LCPI82_18]
        paddd xmm2, xmm7
        pshufd xmm0, xmm2, 85
        movd eax, xmm0
        push 10
        pop rcx
        cdq
        idiv ecx
        movd xmm3, eax
        movd eax, xmm2
        cdq
        idiv ecx
        movd xmm0, eax
        movdqa xmm4, dqword[sst_LCPI82_14]
        movdqa xmm1, xmm0
        pmuludq xmm1, xmm4
        pmuludq xmm4, xmm3
        punpckldq xmm1, xmm4
        paddd xmm1, xmm7
        pshufd xmm4, xmm2, 255
        movd eax, xmm4
        cdq
        idiv ecx
        movd xmm4, eax
        pshufd xmm2, xmm2, 238
        movd eax, xmm2
        cdq
        idiv ecx
        movd xmm2, eax
        punpckldq xmm2, xmm4
        punpckldq xmm0, xmm3
        movdqa xmm3, xmm0
        paddd xmm1, dqword[sst_LCPI82_19]
        punpcklqdq xmm3, xmm2
        movq xmm2, qword[game_a+32]
        pcmpeqd xmm2, xmm3
        punpcklqdq xmm0, xmm1
        movdqu dqword[game_a+32], xmm0
        pshufd xmm0, xmm2, 80
        movmskpd eax, xmm0
        cmp eax, 3
        jne sst_LBB82_54
        lea rdi, [sst_L_str_373]
        call game_prout
        jmp sst_LBB82_55
sst_LBB82_50:
        mulsd xmm1, qword[sst_LCPI82_13]
        divsd xmm1, xmm2
        movsd qword[rbp - 80], xmm1
        push 1
        pop rdi
        call game_skip
        call game_crmshp
        cmp r15d, 35
        lea rax, [sst_L_str_375]
        lea rdi, [sst_L_str_376]
        cmove rdi, rax
        call game_proutn
        push 2
        pop r15
        mov edi, r15d
        mov esi, r14d
        mov edx, ebx
        call game_cramlc
        lea rdi, [sst_L_str_377]
        call game_prout
        lea rdi, [sst_L_str_378]
        call game_proutn
        movsd xmm0, qword[rbp - 80]
        xor edi, edi
        mov esi, r15d
        call game_cramf
        lea rdi, [sst_L_str_379]
        call game_prout
        movsd xmm1, qword[game_a+312]
        subsd xmm1, qword[rbp - 80]
        movsd qword[game_a+312], xmm1
        movapd xmm0, dqword[rbp - 96]
        subpd xmm0, dqword[rbp - 128]
        addpd xmm0, dqword[sst_LCPI82_9]
        cvttpd2dq xmm0, xmm0
        movlpd qword[game_a+40], xmm0
        xorpd xmm2, xmm2
        ucomisd xmm2, xmm1
        movapd xmm2, dqword[rbp - 64]
        jb sst_LBB82_17
        push 3
sst_LBB82_52:
        pop rdi
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_finish
sst_LBB82_54:
        lea rdi, [sst_L_str_372]
        call game_proutn
        mov esi, dword[game_a+32]
        mov edx, dword[game_a+36]
        push 1
        pop rdi
        call game_cramlc
sst_LBB82_55:
        push 1
        pop rdi
        call game_skip
        mov al, byte[game_a+28]
        movsxd rcx, dword[game_a+40]
        movsxd rdx, dword[game_a+44]
        imul rcx, rcx, 11
        add r12, rcx
        mov byte[rdx + r12], al
        xor edi, edi
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_newqad
        align 8
sst_LCPI83_0:
        dq 0x46293e5939a08cea
game_dock:
        push rbp
        mov rbp, rsp
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        cmp dword[game_a+20], 68
        jne sst_LBB83_3
        lea rdi, [sst_L_str_380]
        jmp sst_LBB83_2
sst_LBB83_3:
        cmp dword[game_a+124], 0
        je sst_LBB83_5
        lea rdi, [sst_L_str_381]
        jmp sst_LBB83_2
sst_LBB83_5:
        mov eax, dword[game_a+56]
        test eax, eax
        je sst_LBB83_8
        mov ecx, dword[game_a+40]
        sub ecx, eax
        mov eax, ecx
        neg eax
        cmovs eax, ecx
        cmp eax, 1
        jg sst_LBB83_8
        mov eax, dword[game_a+44]
        sub eax, dword[game_a+60]
        mov ecx, eax
        neg ecx
        cmovs ecx, eax
        cmp ecx, 2
        jl sst_LBB83_9
sst_LBB83_8:
        call game_crmshp
        lea rdi, [sst_L_str_382]
sst_LBB83_2:
        pop rbp
        jmp game_prout
sst_LBB83_9:
        cmp dword[game_a+180], 0
        je sst_LBB83_11
        lea rdi, [sst_L_str_383]
        jmp sst_LBB83_2
sst_LBB83_11:
        mov dword[game_a+20], 68
        lea rdi, [sst_L_str_384]
        call game_prout
        movsd xmm0, qword[game_a+280]
        ucomisd xmm0, qword[game_a+312]
        jbe sst_LBB83_13
        movsd qword[game_a+312], xmm0
sst_LBB83_13:
        movsd xmm0, qword[game_a+288]
        movsd qword[game_a+320], xmm0
        mov eax, dword[game_a+16]
        mov dword[game_a+24], eax
        movsd xmm0, qword[game_a+296]
        movsd qword[game_a+352], xmm0
        mov edx, dword[game_a+196]
        sub edx, dword[game_d+1068]
        test edx, edx
        jle sst_LBB83_15
        lea rsi, [sst_L_str_385]
        xor edi, edi
        xor eax, eax
        call game_fprintf
        mov eax, dword[game_a+196]
        mov ecx, eax
        sub ecx, dword[game_d+1068]
        add dword[game_d+1064], ecx
        mov dword[game_d+1068], eax
sst_LBB83_15:
        movsd xmm0, qword[game_a+408]
        ucomisd xmm0, qword[sst_LCPI83_0]
        jne sst_LBB83_16
        jnp sst_LBB83_19
sst_LBB83_16:
        movsd xmm0, qword[sst_LCPI83_0]
        ucomisd xmm0, qword[game_future+40]
        seta al
        cmp dword[game_a+172], 1
        sete cl
        or cl, al
        cmp cl, 1
        jne sst_LBB83_19
        cmp dword[game_a+236], 0
        jne sst_LBB83_19
        lea rdi, [sst_L_str_386]
        call game_prout
        call game_attakreport
        mov dword[game_a+236], 1
sst_LBB83_19:
        pop rbp
        ret
        align 8
sst_LCPI84_0:
        dq 0x403e000000000000
sst_LCPI84_1:
        dq 0xbff0000000000000
sst_LCPI84_2:
        dq 0x4059000000000000
sst_LCPI84_3:
        dq 0x4034000000000000
sst_LCPI84_4:
        dq 0xc034000000000000
sst_LCPI84_5:
        dq 0x3f847ae147ae147b
sst_LCPI84_6:
        dq 0xbfa999999999999a
sst_LCPI84_7:
        dq 0x3fb851eb851eb852
game_impuls:
        push rbp
        mov rbp, rsp
        and dword[game_a+84], 0
        movsd xmm0, qword[game_damage+56]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB84_15
        jnp sst_LBB84_1
sst_LBB84_15:
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_387]
        pop rbp
        jmp game_prout
sst_LBB84_1:
        movsd xmm1, qword[game_a+312]
        movsd xmm0, qword[sst_LCPI84_0]
        ucomisd xmm1, xmm0
        jbe sst_LBB84_4
        xor edi, edi
        xor esi, esi
        call game_getcd
        movsd xmm0, qword[game_a+368]
        ucomisd xmm0, qword[sst_LCPI84_1]
        jne sst_LBB84_3
        jnp sst_LBB84_14
sst_LBB84_3:
        movsd xmm0, qword[game_a+360]
        mulsd xmm0, qword[sst_LCPI84_2]
        addsd xmm0, qword[sst_LCPI84_3]
        movsd xmm1, qword[game_a+312]
sst_LBB84_4:
        ucomisd xmm0, xmm1
        jae sst_LBB84_5
        movsd xmm0, qword[game_a+360]
        divsd xmm0, qword[sst_LCPI84_7]
        movsd qword[game_a+376], xmm0
        ucomisd xmm0, qword[game_d+1088]
        jb sst_LBB84_12
        lea rdi, [sst_L_str_393]
        call game_prout
        lea rdi, [sst_L_str_394]
        call game_prout
        lea rdi, [sst_L_str_395]
        call game_prout
        call game_ja
        test eax, eax
        je sst_LBB84_11
sst_LBB84_12:
        call game_lmove
        mov dword[game_a+84], 1
        cmp dword[game_a+100], 0
        jne sst_LBB84_14
        movsd xmm0, qword[game_a+360]
        mulsd xmm0, qword[sst_LCPI84_2]
        addsd xmm0, qword[sst_LCPI84_3]
        movsd xmm1, qword[game_a+312]
        subsd xmm1, xmm0
        movsd qword[game_a+312], xmm1
        xorpd xmm0, xmm0
        ucomisd xmm0, xmm1
        jb sst_LBB84_14
        push 3
        pop rdi
        pop rbp
        jmp game_finish
sst_LBB84_5:
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_388]
        call game_prout
        lea rdi, [sst_L_str_389]
        call game_prout
        movsd xmm0, qword[game_a+312]
        ucomisd xmm0, qword[sst_LCPI84_0]
        jbe sst_LBB84_6
        lea rdi, [sst_L_str_390]
        call game_proutn
        movsd xmm0, qword[game_a+312]
        addsd xmm0, qword[sst_LCPI84_4]
        mulsd xmm0, qword[sst_LCPI84_5]
        addsd xmm0, qword[sst_LCPI84_6]
        push 1
        pop rsi
        xor edi, edi
        call game_cramf
        lea rdi, [sst_L_str_391]
        jmp sst_LBB84_8
sst_LBB84_6:
        lea rdi, [sst_L_str_392]
sst_LBB84_8:
        call game_prout
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
sst_LBB84_14:
        pop rbp
        ret
sst_LBB84_11:
        and qword[game_a+376], 0
        jmp sst_LBB84_14
        align 16
sst_LCPI85_0:
        dq 0x3fe0000000000000
        dq 0x3fe0000000000000
sst_LCPI85_1:
        db 4 dup 0
        db 4 dup 0
        dd 5
        dd 5
sst_LCPI85_2:
        dd 4294967287
        dd 4294967287
        dd 4294967285
        dd 4294967285
sst_LCPI85_3:
        dd 2147483648
        dd 2147483648
        dd 2147483648
        dd 2147483648
sst_LCPI85_4:
        dd 2147483639
        dd 2147483639
        dd 2147483637
        dd 2147483637
sst_LCPI85_6:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
sst_LCPI85_5:
        dq 0x3fb999999999999a
sst_LCPI85_7:
        dq 0x3ffe8ec8a575c5d5
sst_LCPI85_8:
        dq 0x4028000000000000
game_getcd:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14d, esi
        movsd xmm0, qword[game_a+32]
        mov rax, -4616189618054758400
        mov qword[game_a+368], rax
        mov dword[rbp - 44], edi
        test edi, edi
        jne sst_LBB85_2
        cmp dword[game_a+128], 1
        jne sst_LBB85_2
        lea rdi, [sst_L_str_910]
        call game_prout
        lea rdi, [sst_L_str_911]
        call game_proutn
        call game_crmshp
        lea rdi, [sst_L_str_116]
        call game_prout
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        jmp sst_LBB85_52
sst_LBB85_2:
        movapd dqword[rbp - 64], xmm0
        mov r13b, 1
        lea r12, [sst_L_str_914]
        lea rbx, [game_line]
sst_LBB85_3:
        movsd xmm0, qword[game_damage+88]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB85_4
        jp sst_LBB85_4
        cmp dword[rbp - 44], 0
        setne al
        cmp r14d, -1
        setne cl
        test al, cl
        je sst_LBB85_7
        mov r15d, r14d
        push -1
        pop r14
        jmp sst_LBB85_8
sst_LBB85_7:
        call game_scan
        mov r15d, eax
sst_LBB85_8:
        test r15d, r15d
        jne sst_LBB85_9
        mov rdi, r12
        call game_proutn
        and dword[game_linecount], 0
        mov qword[game_linep], rbx
        mov byte[game_line], 0
        xor r13d, r13d
        jmp sst_LBB85_3
sst_LBB85_9:
        cmp r15d, 1
        jne sst_LBB85_18
        lea rdi, [sst_L_str_331]
        call game_isit
        test eax, eax
        jne sst_LBB85_11
        lea rdi, [sst_L_str_333]
        call game_isit
        test eax, eax
        je sst_LBB85_17
        cmp dword[rbp - 44], 0
        lea rax, [sst_L_str_917]
        lea r14, [sst_L_str_918]
        cmovne r14, rax
sst_LBB85_14:
        call game_scan
        test eax, eax
        jne sst_LBB85_15
        mov rdi, r14
        call game_proutn
        and dword[game_linecount], 0
        mov qword[game_linep], rbx
        mov byte[game_line], 0
        xor r13d, r13d
        jmp sst_LBB85_14
sst_LBB85_4:
        cmp dword[rbp - 44], 0
        lea rax, [sst_L_str_912]
        lea rdi, [sst_L_str_913]
        cmovne rdi, rax
        call game_prout
        and dword[game_linecount], 0
        mov qword[game_linep], rbx
        mov byte[game_line], 0
        xor r15d, r15d
        jmp sst_LBB85_36
sst_LBB85_18:
        cmp dword[rbp - 44], 0
        je sst_LBB85_34
        lea rdi, [sst_L_str_915]
        jmp sst_LBB85_35
sst_LBB85_34:
        lea rdi, [sst_L_str_916]
sst_LBB85_35:
        call game_prout
        jmp sst_LBB85_36
sst_LBB85_15:
        cmp eax, 2
        jne sst_LBB85_16
        movsd xmm0, qword[game_aaitem]
        movaps dqword[rbp - 80], xmm0
        call game_scan
        cmp eax, 2
        jne sst_LBB85_16
        movsd xmm0, qword[game_aaitem]
        movaps dqword[rbp - 96], xmm0
        call game_scan
        mov r14d, eax
        cmp eax, 2
        jne sst_LBB85_25
        movsd xmm0, qword[game_aaitem]
        movaps dqword[rbp - 64], xmm0
        call game_scan
        cmp eax, 2
        jne sst_LBB85_16
        movsd xmm0, qword[game_aaitem]
        unpcklpd xmm0, dqword[rbp - 64]
        movapd xmm2, dqword[rbp - 96]
        unpcklpd xmm2, dqword[rbp - 80]
        movapd xmm1, dqword[sst_LCPI85_0]
        addpd xmm0, xmm1
        cvttpd2dq xmm0, xmm0
        addpd xmm2, xmm1
        cvttpd2dq xmm2, xmm2
        unpcklpd xmm2, xmm0
        jmp sst_LBB85_26
sst_LBB85_17:
        call game_huh
        jmp sst_LBB85_47
sst_LBB85_25:
        xor eax, eax
        cmp dword[rbp - 44], 0
        setne al
        movapd xmm0, dqword[rbp - 96]
        unpcklpd xmm0, dqword[rbp - 80]
        addpd xmm0, dqword[sst_LCPI85_0]
        cvttpd2dq xmm0, xmm0
        movd xmm1, eax
        pshufd xmm2, xmm1, 0
        pslld xmm2, 31
        movaps xmm1, dqword[rbp - 64]
        shufps xmm1, xmm0, 65
        shufpd xmm0, dqword[sst_LCPI85_1], 2
        psrad xmm2, 31
        andpd xmm0, xmm2
        andnpd xmm2, xmm1
        orpd xmm2, xmm0
sst_LBB85_26:
        movdqa xmm0, dqword[sst_LCPI85_2]
        paddd xmm0, xmm2
        pxor xmm0, dqword[sst_LCPI85_3]
        pcmpgtd xmm0, dqword[sst_LCPI85_4]
        movmskps eax, xmm0
        cmp eax, 15
        jne sst_LBB85_16
        push 1
        pop rdi
        movaps dqword[rbp - 64], xmm2
        call game_skip
        movdqa xmm2, dqword[rbp - 64]
        pshufd xmm1, xmm2, 238
        pshufd xmm4, xmm2, 255
        cmp dword[rbp - 44], 0
        jne sst_LBB85_33
        cmp r14d, 2
        jne sst_LBB85_30
        movdqa dqword[rbp - 96], xmm1
        movdqa dqword[rbp - 80], xmm4
        lea rdi, [sst_L_str_920]
        jmp sst_LBB85_32
sst_LBB85_30:
        test r13b, 1
        jne sst_LBB85_33
        lea rdi, [sst_L_str_919]
        movdqa dqword[rbp - 80], xmm4
        movdqa dqword[rbp - 96], xmm1
        call game_proutn
        movdqa xmm0, dqword[rbp - 96]
        movd edx, xmm0
        movdqa xmm0, dqword[rbp - 80]
        movd esi, xmm0
        push 2
        pop rdi
        call game_cramlc
        lea rdi, [sst_L_str_483]
sst_LBB85_32:
        call game_prout
        movdqa xmm2, dqword[rbp - 64]
        movdqa xmm4, dqword[rbp - 80]
        movdqa xmm1, dqword[rbp - 96]
sst_LBB85_33:
        movd eax, xmm2
        sub eax, dword[game_a+36]
        cvtsi2sd xmm0, eax
        movd eax, xmm1
        sub eax, dword[game_a+44]
        cvtsi2sd xmm3, eax
        movsd xmm1, qword[sst_LCPI85_5]
        mulsd xmm3, xmm1
        mov eax, dword[game_a+32]
        pshufd xmm2, xmm2, 85
        movd ecx, xmm2
        sub eax, ecx
        cvtsi2sd xmm2, eax
        mov eax, dword[game_a+40]
        movd ecx, xmm4
        sub eax, ecx
        cvtsi2sd xmm4, eax
        addsd xmm3, xmm0
        mulsd xmm4, xmm1
        addsd xmm4, xmm2
        mov al, 1
        jmp sst_LBB85_45
sst_LBB85_11:
        call game_scan
        mov r15d, eax
sst_LBB85_36:
        test r15d, r15d
        jne sst_LBB85_37
        lea rdi, [sst_L_str_921]
        call game_proutn
        and dword[game_linecount], 0
        mov qword[game_linep], rbx
        mov byte[game_line], 0
        jmp sst_LBB85_11
sst_LBB85_37:
        cmp r15d, 2
        jne sst_LBB85_16
        movsd xmm0, qword[game_aaitem]
        movapd dqword[rbp - 64], xmm0
        call game_scan
        test eax, eax
        je sst_LBB85_39
        cmp eax, 2
        jne sst_LBB85_16
        movsd xmm4, qword[game_aaitem]
        jmp sst_LBB85_42
sst_LBB85_16:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_huh
sst_LBB85_39:
        xorpd xmm4, xmm4
sst_LBB85_42:
        cmp dword[game_coordfixed], 0
        movapd xmm3, dqword[rbp - 64]
        je sst_LBB85_43
        xorpd xmm3, dqword[sst_LCPI85_6]
        xor eax, eax
        movapd xmm0, xmm3
        movapd xmm3, xmm4
        movapd xmm4, xmm0
        jmp sst_LBB85_45
sst_LBB85_43:
        xor eax, eax
sst_LBB85_45:
        xorpd xmm0, xmm0
        ucomisd xmm3, xmm0
        jne sst_LBB85_48
        jp sst_LBB85_48
        ucomisd xmm4, xmm0
        jne sst_LBB85_48
        jp sst_LBB85_48
sst_LBB85_47:
        and dword[game_linecount], 0
        jmp sst_LBB85_51
sst_LBB85_48:
        cmp dword[rbp - 44], 0
        setne cl
        or cl, al
        movapd dqword[rbp - 64], xmm3
        movsd qword[rbp - 80], xmm4
        jne sst_LBB85_50
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_922]
        call game_prout
        movsd xmm4, qword[rbp - 80]
        movapd xmm3, dqword[rbp - 64]
sst_LBB85_50:
        movapd xmm1, xmm3
        mulsd xmm1, xmm3
        movapd xmm0, xmm4
        mulsd xmm0, xmm4
        addsd xmm0, xmm1
        call sqrt
        movsd qword[game_a+360], xmm0
        movapd xmm0, dqword[rbp - 64]
        movsd xmm1, qword[rbp - 80]
        call atan2
        mulsd xmm0, qword[sst_LCPI85_7]
        movsd xmm1, qword[sst_LCPI85_8]
        addsd xmm1, xmm0
        xorpd xmm2, xmm2
        movapd xmm3, xmm0
        cmpltsd xmm3, xmm2
        andpd xmm1, xmm3
        andnpd xmm3, xmm0
        and dword[game_linecount], 0
        orpd xmm3, xmm1
        movlpd qword[game_a+368], xmm3
sst_LBB85_51:
        mov qword[game_linep], rbx
sst_LBB85_52:
        mov byte[game_line], 0
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
sst_LCPI86_0:
        dq 0x4024000000000000
sst_LCPI86_1:
        dq 0x4010000000000000
sst_LCPI86_2:
        dq 0xbff0000000000000
sst_LCPI86_3:
        dq 0x3fa999999999999a
sst_LCPI86_4:
        dq 0x3ff0000000000000
sst_LCPI86_5:
        dq 0x3fe0000000000000
sst_LCPI86_6:
        dq 0x3fd5555554f9b516
sst_LCPI86_7:
        dq 0x3fe999999999999a
sst_LCPI86_8:
        dq 0x4059000000000000
sst_LCPI86_9:
        dq 0x4018000000000000
sst_LCPI86_10:
        dq 0x4050aaaaaaa9f36a
sst_LCPI86_11:
        dq 0xc024000000000000
sst_LCPI86_12:
        dq 0x401c000000000000
sst_LCPI86_13:
        dq 0x402e000000000000
sst_LCPI86_14:
        dq 0x3fe0c1545e262604
sst_LCPI86_16:
        dq 0x4008000000000000
        align 16
sst_LCPI86_15:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
game_warp:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        cmp edi, 2
        jne sst_LBB86_1
sst_LBB86_22:
        movsd xmm0, qword[game_a+336]
        mov r14b, 1
        ucomisd xmm0, qword[sst_LCPI86_9]
        jbe sst_LBB86_23
        movsd xmm1, qword[sst_LCPI86_9]
        subsd xmm1, xmm0
        movsd xmm0, qword[game_a+360]
        mulsd xmm0, xmm1
        mulsd xmm0, xmm1
        divsd xmm0, qword[sst_LCPI86_10]
        movsd qword[rbp - 32], xmm0
        call game_Rand
        movsd qword[rbp - 64], xmm0
        movsd xmm1, qword[rbp - 32]
        ucomisd xmm1, xmm0
        jbe sst_LBB86_25
        call game_Rand
        mulsd xmm0, qword[game_a+360]
        movsd qword[rbp - 48], xmm0
        movsd qword[game_a+360], xmm0
        push 1
        pop rbx
        jmp sst_LBB86_27
sst_LBB86_1:
        and dword[game_a+84], 0
        cmp dword[game_a+180], 0
        je sst_LBB86_3
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_396]
        jmp sst_LBB86_14
sst_LBB86_23:
        mov r15b, 1
        jmp sst_LBB86_35
sst_LBB86_3:
        movsd xmm0, qword[game_damage+48]
        ucomisd xmm0, qword[sst_LCPI86_0]
        jbe sst_LBB86_5
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_397]
        jmp sst_LBB86_14
sst_LBB86_25:
        xor ebx, ebx
        movsd xmm0, qword[game_a+360]
        movsd qword[rbp - 48], xmm0
sst_LBB86_27:
        movsd xmm1, qword[game_a+336]
        addsd xmm1, qword[sst_LCPI86_11]
        movsd xmm0, qword[sst_LCPI86_12]
        call pow
        movsd qword[rbp - 56], xmm0
        call game_Rand
        movsd xmm1, qword[rbp - 32]
        ucomisd xmm1, qword[rbp - 64]
        movsd xmm1, qword[rbp - 48]
        mulsd xmm1, qword[sst_LCPI86_5]
        mulsd xmm1, qword[rbp - 56]
        ja sst_LBB86_29
        ucomisd xmm1, xmm0
        mov r15b, 1
        jbe sst_LBB86_35
sst_LBB86_29:
        xor r14d, r14d
        ucomisd xmm1, xmm0
        seta r14b
        movsd xmm0, qword[sst_LCPI86_13]
        subsd xmm0, qword[game_a+368]
        mulsd xmm0, qword[sst_LCPI86_14]
        movsd qword[rbp - 32], xmm0
        call sin
        movapd dqword[rbp - 48], xmm0
        movsd xmm0, qword[rbp - 32]
        call cos
        movapd xmm5, dqword[rbp - 48]
        movapd xmm1, dqword[sst_LCPI86_15]
        movapd xmm3, xmm5
        andpd xmm3, xmm1
        andpd xmm1, xmm0
        maxsd xmm3, xmm1
        divsd xmm0, xmm3
        movsd xmm1, qword[game_a+360]
        mulsd xmm1, qword[sst_LCPI86_0]
        mulsd xmm1, xmm3
        addsd xmm1, qword[sst_LCPI86_5]
        cvttsd2si eax, xmm1
        cvtdq2pd xmm2, qword[game_a+40]
        divsd xmm5, xmm3
        push 1
        pop rcx
        movsd xmm1, qword[sst_LCPI86_5]
        lea rdx, [game_quad]
        xor esi, esi
sst_LBB86_30:
        cmp ecx, eax
        jg sst_LBB86_34
        movapd xmm3, xmm2
        subsd xmm3, xmm5
        movapd xmm4, xmm3
        addsd xmm4, xmm1
        cvttsd2si edi, xmm4
        lea r8d, [rdi - 11]
        cmp r8d, -10
        jb sst_LBB86_34
        unpckhpd xmm2, xmm2
        addsd xmm2, xmm0
        movapd xmm4, xmm2
        addsd xmm4, xmm1
        cvttsd2si r8d, xmm4
        lea r9d, [r8 - 11]
        cmp r9d, -10
        jb sst_LBB86_34
        mov edi, edi
        mov r8d, r8d
        imul rdi, rdi, 11
        add rdi, rdx
        cmp byte[r8 + rdi], 46
        cmovne r14d, esi
        cmovne ebx, esi
        inc ecx
        unpcklpd xmm3, xmm2
        movapd xmm2, xmm3
        jmp sst_LBB86_30
sst_LBB86_34:
        test r14d, r14d
        sete r14b
        test ebx, ebx
        sete r15b
sst_LBB86_35:
        call game_lmove
        cmp dword[game_a+100], 0
        jne sst_LBB86_43
        movsd xmm0, qword[game_a+360]
        movsd xmm1, qword[game_a+336]
        movapd xmm2, xmm0
        mulsd xmm2, xmm1
        mulsd xmm2, xmm1
        movsd xmm3, qword[game_a+328]
        addsd xmm3, qword[sst_LCPI86_4]
        mulsd xmm2, xmm1
        mulsd xmm3, xmm2
        movsd xmm1, qword[game_a+312]
        subsd xmm1, xmm3
        movsd qword[game_a+312], xmm1
        xorpd xmm2, xmm2
        ucomisd xmm2, xmm1
        jb sst_LBB86_38
        push 3
        pop rdi
        call game_finish
        movsd xmm0, qword[game_a+360]
sst_LBB86_38:
        mulsd xmm0, qword[sst_LCPI86_0]
        divsd xmm0, qword[game_a+344]
        movsd qword[game_a+376], xmm0
        test r14b, r14b
        jne sst_LBB86_40
        call game_timwrp
sst_LBB86_40:
        test r15b, r15b
        jne sst_LBB86_42
        movsd xmm0, qword[game_a+400]
        movsd qword[rbp - 32], xmm0
        call game_Rand
        mulsd xmm0, qword[sst_LCPI86_16]
        addsd xmm0, qword[sst_LCPI86_4]
        mulsd xmm0, qword[rbp - 32]
        movsd qword[game_damage+48], xmm0
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_258]
        call game_prout
        lea rdi, [sst_L_str_408]
        call game_prout
        lea rdi, [sst_L_str_409]
        call game_prout
sst_LBB86_42:
        mov dword[game_a+84], 1
sst_LBB86_43:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB86_5:
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jbe sst_LBB86_8
        movsd xmm0, qword[game_a+336]
        ucomisd xmm0, qword[sst_LCPI86_1]
        jbe sst_LBB86_8
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_398]
        call game_prout
        lea rdi, [sst_L_str_399]
sst_LBB86_14:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp game_prout
sst_LBB86_8:
        xor edi, edi
        xor esi, esi
        call game_getcd
        movsd xmm0, qword[game_a+368]
        ucomisd xmm0, qword[sst_LCPI86_2]
        jne sst_LBB86_9
        jnp sst_LBB86_43
sst_LBB86_9:
        movsd xmm0, qword[game_a+360]
        movsd xmm1, qword[sst_LCPI86_3]
        addsd xmm1, xmm0
        movsd xmm2, qword[game_a+336]
        mulsd xmm1, xmm2
        mulsd xmm1, xmm2
        mulsd xmm1, xmm2
        movsd xmm2, qword[game_a+328]
        addsd xmm2, qword[sst_LCPI86_4]
        mulsd xmm2, xmm1
        ucomisd xmm2, qword[game_a+312]
        jae sst_LBB86_10
        mulsd xmm0, qword[sst_LCPI86_0]
        divsd xmm0, qword[game_a+344]
        movsd qword[game_a+376], xmm0
        movsd xmm1, qword[game_d+1088]
        mulsd xmm1, qword[sst_LCPI86_7]
        ucomisd xmm0, xmm1
        jb sst_LBB86_22
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_404]
        call game_prout
        lea rdi, [sst_L_str_405]
        call game_proutn
        movsd xmm0, qword[game_a+376]
        mulsd xmm0, qword[sst_LCPI86_8]
        divsd xmm0, qword[game_d+1088]
        push 2
        pop rsi
        xor edi, edi
        call game_cramf
        lea rdi, [sst_L_str_406]
        call game_prout
        lea rdi, [sst_L_str_407]
        call game_prout
        call game_ja
        test eax, eax
        jne sst_LBB86_22
        and qword[game_a+376], 0
        jmp sst_LBB86_43
sst_LBB86_10:
        movsd qword[rbp - 32], xmm2
        and dword[game_a+84], 0
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_258]
        call game_prout
        movsd xmm0, qword[game_a+328]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        movsd xmm0, qword[game_a+312]
        jne sst_LBB86_11
        jnp sst_LBB86_12
sst_LBB86_11:
        movsd xmm1, qword[rbp - 32]
        mulsd xmm1, qword[sst_LCPI86_5]
        ucomisd xmm1, xmm0
        ja sst_LBB86_12
        lea rdi, [sst_L_str_403]
        jmp sst_LBB86_14
sst_LBB86_12:
        movsd xmm1, qword[game_a+360]
        addsd xmm1, qword[sst_LCPI86_3]
        divsd xmm0, xmm1
        movsd xmm1, qword[sst_LCPI86_6]
        call pow
        cvttsd2si ebx, xmm0
        test ebx, ebx
        jle sst_LBB86_13
        lea rdi, [sst_L_str_401]
        call game_proutn
        push 1
        pop rsi
        mov edi, ebx
        call game_crami
        movsd xmm0, qword[game_a+328]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB86_16
        jnp sst_LBB86_17
sst_LBB86_16:
        lea rdi, [sst_L_str_402]
        jmp sst_LBB86_14
sst_LBB86_13:
        lea rdi, [sst_L_str_400]
        jmp sst_LBB86_14
sst_LBB86_17:
        lea rdi, [sst_L_str_116]
        jmp sst_LBB86_14
        align 8
sst_LCPI87_0:
        dq 0x3fe0000000000000
sst_LCPI87_1:
        dq 0x3fd3333333333333
sst_LCPI87_2:
        dq 0x3fd0000000000000
sst_LCPI87_3:
        dq 0xbfe0000000000000
game_timwrp:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        lea rdi, [sst_L_str_436]
        call game_prout
        cmp dword[game_d], 0
        je sst_LBB87_32
        call game_Rand
        movsd xmm1, qword[sst_LCPI87_0]
        ucomisd xmm1, xmm0
        jbe sst_LBB87_32
        lea rdi, [sst_L_str_437]
        call game_proutn
        lea rbx, [game_d]
        movsd xmm0, qword[game_d+1072]
        lea r14, [game_snapsht]
        subsd xmm0, qword[game_snapsht+1072]
        push 2
        pop rsi
        xor edi, edi
        call game_cramf
        lea rdi, [sst_L_str_438]
        call game_prout
        mov ecx, 1096
        mov rdi, rbx
        mov rsi, r14
        rep movsb
        and dword[game_d], 0
        mov eax, dword[game_d+8]
        test eax, eax
        je sst_LBB87_4
        movsd xmm0, qword[game_d+1072]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[game_a+272]
        cvtsi2sd xmm1, eax
        divsd xmm0, xmm1
        call game_expran
        addsd xmm0, qword[rbp - 40]
        movsd qword[game_future+16], xmm0
        movsd xmm0, qword[game_d+1072]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[game_a+272]
        mulsd xmm0, qword[sst_LCPI87_1]
        call game_expran
        addsd xmm0, qword[rbp - 40]
        movsd qword[game_future+32], xmm0
sst_LBB87_4:
        movsd xmm0, qword[game_d+1072]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[game_a+272]
        mulsd xmm0, qword[sst_LCPI87_0]
        call game_expran
        addsd xmm0, qword[rbp - 40]
        movsd qword[game_future+8], xmm0
        movsd xmm0, qword[game_d+1072]
        movsd qword[rbp - 40], xmm0
        movsd xmm0, qword[game_d+1088]
        mulsd xmm0, qword[sst_LCPI87_2]
        call game_expran
        addsd xmm0, qword[rbp - 40]
        movsd qword[game_future+24], xmm0
        cmp dword[game_d+824], 0
        je sst_LBB87_6
        mov rax, 4598674218383989067
        mov qword[game_future+48], rax
sst_LBB87_6:
        and dword[game_a+172], 0
        mov rax, 5055640609639927018
        mov qword[game_future+56], rax
        mov qword[game_future+40], rax
        and qword[game_a+216], 0
        xor ecx, ecx
        push 1
        pop r15
        mov eax, dword[game_a+140]
        lea r14, [sst_L_str_439]
        mov r12d, r15d
sst_LBB87_7:
        cmp r12d, eax
        jg sst_LBB87_14
        movsxd rdx, r12d
        imul rdx, rdx, 20
        cmp dword[rdx + rbx + 860], 2
        jne sst_LBB87_13
        cmp dword[game_a+168], 1
        jne sst_LBB87_12
        cmp dword[game_a+28], 69
        mov ecx, r15d
        jne sst_LBB87_13
        mov rdi, r14
        call game_prout
        and dword[game_a+168], 0
        mov eax, dword[game_a+140]
sst_LBB87_12:
        mov ecx, r15d
sst_LBB87_13:
        inc r12d
        jmp sst_LBB87_7
sst_LBB87_32:
        movsd xmm0, qword[game_a+272]
        mulsd xmm0, qword[sst_LCPI87_3]
        movsd qword[rbp - 40], xmm0
        call game_Rand
        call log
        mulsd xmm0, qword[rbp - 40]
        movsd qword[game_a+376], xmm0
        lea rdi, [sst_L_str_442]
        call game_proutn
        movsd xmm0, qword[game_a+376]
        push 1
        pop rdi
        push 2
        pop rsi
        call game_cramf
        lea rdi, [sst_L_str_438]
        call game_prout
        movsd xmm0, qword[game_a+376]
        movsd xmm1, qword[game_future+16]
        addsd xmm1, xmm0
        movsd qword[game_future+16], xmm1
        addsd xmm0, qword[game_damage+72]
        movsd qword[game_damage+72], xmm0
sst_LBB87_33:
        xor edi, edi
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp game_newqad
sst_LBB87_14:
        cmp dword[game_a+168], 0
        jne sst_LBB87_18
        test ecx, ecx
        jne sst_LBB87_18
        movsd xmm0, qword[game_damage+80]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jb sst_LBB87_18
        lea rdi, [sst_L_str_440]
        call game_prout
        mov dword[game_a+168], 1
sst_LBB87_18:
        movsd xmm0, qword[game_damage+72]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB87_19
        jnp sst_LBB87_20
sst_LBB87_19:
        movsd xmm2, qword[game_a+408]
        ucomisd xmm2, qword[game_d+1072]
        jbe sst_LBB87_33
sst_LBB87_20:
        push 1
        pop rax
        lea rcx, [game_starch+40]
        lea rdx, [game_d+72]
        push 1
        pop rsi
        mov edi, 1000
sst_LBB87_21:
        cmp rax, 9
        je sst_LBB87_30
        xor r8d, r8d
sst_LBB87_23:
        cmp r8, 8
        je sst_LBB87_29
        cmp dword[rcx + 4*r8], 2
        jl sst_LBB87_28
        ucomisd xmm0, xmm1
        mov r9d, esi
        jbe sst_LBB87_27
        mov r9d, dword[rdx + 4*r8]
        add r9d, edi
sst_LBB87_27:
        mov dword[rcx + 4*r8], r9d
sst_LBB87_28:
        inc r8
        jmp sst_LBB87_23
sst_LBB87_29:
        inc rax
        add rcx, 36
        add rdx, 36
        jmp sst_LBB87_21
sst_LBB87_30:
        lea rdi, [sst_L_str_441]
        call game_prout
        movsd xmm0, qword[game_damage+72]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jbe sst_LBB87_33
        movsd xmm0, qword[game_d+1072]
        movsd qword[game_a+408], xmm0
        jmp sst_LBB87_33
        align 8
sst_LCPI88_0:
        dq 0x4024000000000000
sst_LCPI88_1:
        dq 0x4010000000000000
sst_LCPI88_2:
        dq 0x3ff0000000000000
sst_LCPI88_3:
        dq 0x4018000000000000
sst_LCPI88_4:
        dq 0x4020000000000000
game_setwrp:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea r14, [game_line]
        lea rbx, [sst_L_str_410]
sst_LBB88_1:
        call game_scan
        and dword[game_linecount], 0
        mov qword[game_linep], r14
        mov byte[game_line], 0
        test eax, eax
        jne sst_LBB88_2
        mov rdi, rbx
        call game_proutn
        jmp sst_LBB88_1
sst_LBB88_2:
        cmp eax, 2
        jne sst_LBB88_22
        movsd xmm0, qword[game_damage+48]
        ucomisd xmm0, qword[sst_LCPI88_0]
        jbe sst_LBB88_6
        lea rdi, [sst_L_str_411]
        jmp sst_LBB88_5
sst_LBB88_22:
        pop rbx
        pop r14
        pop rbp
        jmp game_huh
sst_LBB88_6:
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        movsd xmm0, qword[game_aaitem]
        jbe sst_LBB88_9
        ucomisd xmm0, qword[sst_LCPI88_1]
        jbe sst_LBB88_9
        lea rdi, [sst_L_str_412]
        jmp sst_LBB88_5
sst_LBB88_9:
        ucomisd xmm0, qword[sst_LCPI88_0]
        jbe sst_LBB88_11
        lea rdi, [sst_L_str_413]
        jmp sst_LBB88_5
sst_LBB88_11:
        movsd xmm1, qword[sst_LCPI88_2]
        ucomisd xmm1, xmm0
        jbe sst_LBB88_13
        lea rdi, [sst_L_str_414]
        jmp sst_LBB88_5
sst_LBB88_13:
        movsd xmm1, qword[game_a+336]
        movsd qword[game_a+336], xmm0
        movapd xmm2, xmm0
        mulsd xmm2, xmm0
        movsd qword[game_a+344], xmm2
        movsd xmm2, qword[sst_LCPI88_3]
        ucomisd xmm2, xmm0
        jae sst_LBB88_15
        ucomisd xmm1, xmm0
        jae sst_LBB88_15
        movsd xmm1, qword[sst_LCPI88_4]
        ucomisd xmm1, xmm0
        jbe sst_LBB88_18
        lea rdi, [sst_L_str_417]
        jmp sst_LBB88_5
sst_LBB88_15:
        lea rdi, [sst_L_str_415]
        call game_proutn
        movsd xmm0, qword[game_a+336]
        push 1
        pop rsi
        xor edi, edi
        call game_cramf
        lea rdi, [sst_L_str_416]
        jmp sst_LBB88_5
sst_LBB88_18:
        ucomisd xmm0, qword[sst_LCPI88_0]
        jne sst_LBB88_20
        jp sst_LBB88_20
        lea rdi, [sst_L_str_418]
        jmp sst_LBB88_5
sst_LBB88_20:
        lea rdi, [sst_L_str_419]
sst_LBB88_5:
        pop rbx
        pop r14
        pop rbp
        jmp game_prout
        align 8
sst_LCPI89_0:
        dq 0x3fe0000000000000
sst_LCPI89_1:
        dq 0x3fd0000000000000
sst_LCPI89_2:
        dq 0x4018000000000000
sst_LCPI89_3:
        dq 0x3fe8000000000000
sst_LCPI89_4:
        dq 0x3ff0000000000000
sst_LCPI89_5:
        dq 0x3ff6a0902de00d1b
sst_LCPI89_6:
        dq 0x4024000000000000
sst_LCPI89_7:
        dq 0x4028000000000000
game_atover:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        cmp dword[game_a+128], 1
        jne sst_LBB89_11
        movsd xmm0, qword[game_damage+96]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB89_2
        jnp sst_LBB89_3
sst_LBB89_2:
        push 15
        pop r14
        jmp sst_LBB89_31
sst_LBB89_3:
        lea rdi, [sst_L_str_420]
        call game_prout
        movsd xmm0, qword[game_a+328]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB89_4
        jnp sst_LBB89_5
sst_LBB89_4:
        lea rdi, [sst_L_str_421]
        call game_prout
        push 15
        pop rdi
        call game_finish
sst_LBB89_5:
        lea rdi, [sst_L_str_422]
        call game_proutn
        call game_Rand
        movsd xmm1, qword[sst_LCPI89_0]
        ucomisd xmm1, xmm0
        jae sst_LBB89_6
        lea rdi, [sst_L_str_424]
        call game_prout
        cmp dword[game_a+136], 0
        je sst_LBB89_11
        and dword[game_a+136], 0
        lea rdi, [sst_L_str_425]
        call game_proutn
        call game_Rand
        movsd xmm1, qword[sst_LCPI89_1]
        ucomisd xmm1, xmm0
        jae sst_LBB89_9
        lea rdi, [sst_L_str_427]
        call game_prout
        mov dword[game_a+204], 1
        jmp sst_LBB89_11
sst_LBB89_6:
        push 15
        pop r14
        lea rbx, [sst_L_str_423]
        jmp sst_LBB89_22
sst_LBB89_9:
        lea rdi, [sst_L_str_426]
        call game_prout
sst_LBB89_11:
        test ebx, ebx
        jne sst_LBB89_32
        cmp dword[game_a+160], 0
        je sst_LBB89_14
        push 17
        pop rdi
        call game_finish
sst_LBB89_14:
        cmp dword[game_a+100], 0
        je sst_LBB89_15
sst_LBB89_32:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB89_15:
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        cmp dword[game_a+96], 0
        je sst_LBB89_17
sst_LBB89_16:
        lea rdi, [sst_L_str_265]
        call game_proutn
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_428]
        call game_proutn
        call game_crmshp
        lea rdi, [sst_L_str_429]
        call game_prout
        lea rdi, [sst_L_str_430]
        call game_proutn
        push 2
        pop rdi
        call game_skip
sst_LBB89_17:
        lea rdi, [sst_L_str_431]
        call game_proutn
        call game_crmshp
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_432]
        call game_prout
        movsd xmm1, qword[game_damage+72]
        xorpd xmm0, xmm0
        ucomisd xmm1, xmm0
        movsxd rcx, dword[game_a+32]
        movsxd rax, dword[game_a+36]
        lea r15, [game_d]
        mov edx, ebx
        jbe sst_LBB89_19
        imul rsi, rcx, 36
        add rsi, r15
        mov edx, 1000
        add edx, dword[rsi + 4*rax + 32]
sst_LBB89_19:
        imul rcx, rcx, 36
        lea rsi, [game_starch]
        add rsi, rcx
        mov dword[rsi + 4*rax], edx
        movsd xmm1, qword[game_damage+48]
        ucomisd xmm1, xmm0
        jne sst_LBB89_20
        jp sst_LBB89_20
        call game_Rand
        addsd xmm0, xmm0
        addsd xmm0, qword[sst_LCPI89_2]
        movsd qword[game_a+336], xmm0
        mulsd xmm0, xmm0
        movsd qword[game_a+344], xmm0
        lea rdi, [sst_L_str_434]
        call game_proutn
        movsd xmm0, qword[game_a+336]
        push 1
        pop r14
        mov edi, r14d
        mov esi, r14d
        call game_cramf
        mov edi, r14d
        call game_skip
        movsd xmm0, qword[game_a+312]
        mulsd xmm0, qword[sst_LCPI89_3]
        movsd xmm1, qword[game_a+336]
        movapd xmm2, xmm1
        mulsd xmm2, xmm1
        movsd xmm3, qword[game_a+328]
        addsd xmm3, qword[sst_LCPI89_4]
        mulsd xmm2, xmm1
        mulsd xmm3, xmm2
        divsd xmm0, xmm3
        movsd qword[game_a+360], xmm0
        call game_Rand
        addsd xmm0, qword[sst_LCPI89_5]
        movsd xmm1, qword[game_a+360]
        ucomisd xmm1, xmm0
        jbe sst_LBB89_25
        movsd qword[game_a+360], xmm0
        movapd xmm1, xmm0
sst_LBB89_25:
        mulsd xmm1, qword[sst_LCPI89_6]
        divsd xmm1, qword[game_a+344]
        movsd qword[game_a+376], xmm1
        call game_Rand
        mulsd xmm0, qword[sst_LCPI89_7]
        movsd qword[game_a+368], xmm0
        and dword[game_a+96], 0
        and dword[game_a+124], 0
        push 2
        pop rdi
        call game_warp
        xor eax, eax
        cmp dword[game_a+96], eax
        je sst_LBB89_26
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rax, rax, 36
        add r15, rax
        cmp dword[r15 + 4*rcx + 32], 1000
        je sst_LBB89_16
        cmp dword[game_d+4], 0
        jne sst_LBB89_32
        xor r14d, r14d
        jmp sst_LBB89_31
sst_LBB89_20:
        lea rbx, [sst_L_str_433]
        jmp sst_LBB89_21
sst_LBB89_26:
        cmp dword[game_a+100], 0
        jne sst_LBB89_32
        lea rbx, [sst_L_str_435]
sst_LBB89_21:
        push 1
        pop rdi
        call game_skip
        push 7
        pop r14
sst_LBB89_22:
        mov rdi, rbx
        call game_prout
sst_LBB89_31:
        mov edi, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp game_finish
        align 8
sst_LCPI90_0:
        dq 0x46293e5939a08cea
sst_LCPI90_1:
        dq 0xbff0000000000000
sst_LCPI90_2:
        dq 0x402e000000000000
sst_LCPI90_3:
        dq 0x3fe0c152454731ee
sst_LCPI90_6:
        dq 0x4024000000000000
sst_LCPI90_7:
        dq 0x3fe0000000000000
sst_LCPI90_8:
        dq 0x3f847ae147ae147b
        align 16
sst_LCPI90_4:
        dq 0x8000000000000000
        dq 0x8000000000000000
sst_LCPI90_5:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
game_probe:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        cmp dword[game_a+256], 0
        je sst_LBB90_3
        movsd xmm0, qword[game_damage+120]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB90_2
        jnp sst_LBB90_5
sst_LBB90_2:
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_445]
        jmp sst_LBB90_4
sst_LBB90_3:
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        push 1
        pop rdi
        call game_skip
        cmp dword[game_a+28], 69
        lea rax, [sst_L_str_443]
        lea rdi, [sst_L_str_444]
        cmove rdi, rax
sst_LBB90_4:
        add rsp, 16
        pop rbp
        jmp game_prout
sst_LBB90_5:
        movsd xmm0, qword[game_future+64]
        ucomisd xmm0, qword[sst_LCPI90_0]
        jne sst_LBB90_6
        jnp sst_LBB90_9
sst_LBB90_6:
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        push 1
        pop rdi
        call game_skip
        cmp dword[game_a+20], 68
        setne al
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_damage+72]
        setb cl
        test al, cl
        jne sst_LBB90_13
        cmp dword[game_a+180], 0
        jne sst_LBB90_13
        lea rdi, [sst_L_str_446]
        jmp sst_LBB90_4
sst_LBB90_9:
        call game_scan
        test eax, eax
        je sst_LBB90_14
        and dword[game_a+252], 0
        cmp eax, 1
        jne sst_LBB90_16
        lea rdi, [game_citem]
        lea rsi, [sst_L_str_452]
        call game_strcmp
        test eax, eax
        je sst_LBB90_18
        push 1
        jmp sst_LBB90_17
sst_LBB90_13:
        lea rdi, [sst_L_str_447]
        call game_prout
        lea rdi, [sst_L_str_448]
        jmp sst_LBB90_4
sst_LBB90_14:
        mov edi, dword[game_a+256]
        push 1
        pop rsi
        call game_crami
        cmp dword[game_a+256], 1
        lea rax, [sst_L_str_449]
        lea rdi, [sst_L_str_450]
        cmove rdi, rax
        call game_prout
        lea rdi, [sst_L_str_451]
        call game_proutn
        call game_ja
        test eax, eax
        je sst_LBB90_20
        and dword[game_a+252], 0
        lea rdi, [sst_L_str_453]
        call game_proutn
        call game_ja
        mov dword[game_a+252], eax
        xor esi, esi
        jmp sst_LBB90_19
sst_LBB90_16:
        push 2
sst_LBB90_17:
        pop rsi
sst_LBB90_19:
        push 1
        pop rdi
        call game_getcd
        movsd xmm1, qword[game_a+368]
        ucomisd xmm1, qword[sst_LCPI90_1]
        jne sst_LBB90_21
        jp sst_LBB90_21
sst_LBB90_20:
        add rsp, 16
        pop rbp
        ret
sst_LBB90_21:
        dec dword[game_a+256]
        movsd xmm0, qword[sst_LCPI90_2]
        subsd xmm0, xmm1
        mulsd xmm0, qword[sst_LCPI90_3]
        movsd qword[rbp - 8], xmm0
        call sin
        xorpd xmm0, dqword[sst_LCPI90_4]
        movlpd qword[game_a+440], xmm0
        movsd xmm0, qword[rbp - 8]
        call cos
        movapd xmm1, dqword[sst_LCPI90_5]
        movsd xmm2, qword[game_a+440]
        movapd xmm3, xmm2
        andpd xmm3, xmm1
        andpd xmm1, xmm0
        maxsd xmm3, xmm1
        unpcklpd xmm2, xmm0
        movapd xmm0, xmm3
        unpcklpd xmm0, xmm3
        divpd xmm2, xmm0
        movupd dqword[game_a+440], xmm2
        movsd xmm0, qword[game_a+360]
        mulsd xmm0, qword[sst_LCPI90_6]
        mulsd xmm0, xmm3
        addsd xmm0, qword[sst_LCPI90_7]
        cvttsd2si eax, xmm0
        mov dword[game_a+248], eax
        mov eax, dword[game_a+32]
        imul ecx, eax, 10
        mov edx, dword[game_a+40]
        add ecx, edx
        dec ecx
        cvtsi2sd xmm0, ecx
        movsd qword[game_a+424], xmm0
        mov ecx, dword[game_a+36]
        imul edx, ecx, 10
        mov esi, dword[game_a+44]
        add edx, esi
        dec edx
        cvtsi2sd xmm0, edx
        movsd qword[game_a+432], xmm0
        mov dword[game_a+240], eax
        mov dword[game_a+244], ecx
        movsd xmm0, qword[game_d+1072]
        addsd xmm0, qword[sst_LCPI90_8]
        movsd qword[game_future+64], xmm0
        lea rdi, [sst_L_str_454]
        jmp sst_LBB90_4
sst_LBB90_18:
        mov dword[game_a+252], 1
        call game_scan
        mov esi, eax
        jmp sst_LBB90_19
        align 8
sst_LCPI91_0:
        dq 0x46293e5939a08cea
sst_LCPI91_1:
        dq 0x4024000000000000
sst_LCPI91_2:
        dq 0x3fef5c28f5c28f5c
sst_LCPI91_3:
        dq 0x3ff0000000000000
sst_LCPI91_4:
        dq 0x3fd5555551c112da
        align 16
sst_LCPI91_5:
        dq 0x4008000000000000
        dq 0x4008000000000000
sst_LCPI91_6:
        dq 0xbff0000000000000
        dq 0xbff0000000000000
sst_LCPI91_7:
        dd 2147483648
        dd 2147483648
        dd 2147483648
        dd 2147483648
sst_LCPI91_8:
        dd 2147483657
        dd 2147483657
        dd 2147483657
        dd 2147483657
game_help:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        cmp dword[game_a+20], 68
        jne sst_LBB91_3
        lea rdi, [sst_L_str_455]
        jmp sst_LBB91_2
sst_LBB91_3:
        movsd xmm0, qword[game_damage+72]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB91_4
        jnp sst_LBB91_5
sst_LBB91_4:
        lea rdi, [sst_L_str_456]
sst_LBB91_2:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_prout
sst_LBB91_5:
        mov eax, dword[game_d+12]
        test eax, eax
        je sst_LBB91_6
        cmp dword[game_a+128], 1
        jne sst_LBB91_9
        lea rdi, [sst_L_str_458]
        call game_proutn
        call game_crmshp
        lea rdi, [sst_L_str_116]
        jmp sst_LBB91_2
sst_LBB91_6:
        lea rdi, [sst_L_str_457]
        jmp sst_LBB91_2
sst_LBB91_9:
        inc dword[game_a+76]
        mov ecx, dword[game_a+56]
        push 1
        pop rbx
        test ecx, ecx
        je sst_LBB91_10
        movq xmm0, qword[game_a+40]
        movd xmm1, ecx
        movd xmm2, dword[game_a+60]
        punpckldq xmm1, xmm2
        psubd xmm1, xmm0
        cvtdq2pd xmm1, xmm1
        mulpd xmm1, xmm1
        movapd xmm0, xmm1
        unpckhpd xmm0, xmm1
        addsd xmm0, xmm1
        call sqrt
        movsd qword[rbp - 64], xmm0
        jmp sst_LBB91_14
sst_LBB91_10:
        movsd xmm0, qword[sst_LCPI91_0]
        push 1
        pop r15
        lea r14, [game_d]
sst_LBB91_11:
        movsd qword[rbp - 64], xmm0
        cmp r15d, eax
        jg sst_LBB91_13
        movsxd rax, r15d
        movq xmm0, qword[game_a+32]
        movd xmm1, dword[r14 + 4*rax + 468]
        movd xmm2, dword[r14 + 4*rax + 444]
        punpckldq xmm2, xmm1
        psubd xmm2, xmm0
        cvtdq2pd xmm1, xmm2
        mulpd xmm1, xmm1
        movapd xmm0, xmm1
        unpckhpd xmm0, xmm1
        addsd xmm0, xmm1
        call sqrt
        mulsd xmm0, qword[sst_LCPI91_1]
        movsd xmm1, qword[rbp - 64]
        ucomisd xmm1, xmm0
        cmova r12d, r15d
        minsd xmm0, xmm1
        inc r15d
        mov eax, dword[game_d+12]
        jmp sst_LBB91_11
sst_LBB91_13:
        movsxd rax, r12d
        mov ecx, dword[r14 + 4*rax + 444]
        mov eax, dword[r14 + 4*rax + 468]
        mov dword[game_a+32], ecx
        mov dword[game_a+36], eax
        push 1
        pop rdi
        call game_newqad
sst_LBB91_14:
        movsxd rax, dword[game_a+40]
        movsxd rcx, dword[game_a+44]
        imul rax, rax, 11
        lea rdx, [game_quad]
        add rax, rdx
        mov byte[rcx + rax], 46
        lea rdi, [sst_L_str_459]
        call game_proutn
        mov esi, dword[game_a+32]
        mov edx, dword[game_a+36]
        mov edi, ebx
        call game_cramlc
        lea rdi, [sst_L_str_460]
        call game_proutn
        call game_crmshp
        lea rdi, [sst_L_str_461]
        call game_prout
        movsd xmm0, qword[sst_LCPI91_2]
        movsd xmm1, qword[rbp - 64]
        call pow
        movsd xmm2, qword[sst_LCPI91_3]
        subsd xmm2, xmm0
        movq xmm1, qword[sst_LCPI91_4]
        movapd xmm0, xmm2
        call pow
        movsd qword[rbp - 64], xmm0
        lea r13, [sst_L_str_462]
        lea r14, [sst_L_str_465]
        lea r15, [sst_L_str_466]
        lea r12, [sst_L_str_423]
sst_LBB91_15:
        mov rdi, r13
        cmp ebx, 1
        je sst_LBB91_22
        cmp ebx, 2
        je sst_LBB91_20
        cmp ebx, 3
        je sst_LBB91_21
        cmp ebx, 4
        je sst_LBB91_19
        jmp sst_LBB91_23
sst_LBB91_20:
        lea rdi, [sst_L_str_463]
        jmp sst_LBB91_22
sst_LBB91_21:
        lea rdi, [sst_L_str_464]
sst_LBB91_22:
        call game_proutn
sst_LBB91_23:
        mov rdi, r14
        call game_proutn
        call game_crmshp
        mov rdi, r15
        call game_proutn
        call game_Rand
        ucomisd xmm0, qword[rbp - 64]
        ja sst_LBB91_24
        mov rdi, r12
        call game_prout
        inc ebx
        jmp sst_LBB91_15
sst_LBB91_24:
        push 5
        pop rbx
        lea r15, [game_quad]
sst_LBB91_25:
        sub ebx, 1
        jb sst_LBB91_19
        movups xmm0, dqword[game_a+56]
        movaps dqword[rbp - 64], xmm0
        call game_Rand
        movaps dqword[rbp - 80], xmm0
        movss xmm0, dword[game_a+60]
        movaps xmm1, dqword[rbp - 64]
        unpcklps xmm1, xmm0
        cvtdq2pd xmm0, xmm1
        movapd dqword[rbp - 64], xmm0
        call game_Rand
        movapd xmm1, dqword[rbp - 80]
        unpcklpd xmm1, xmm0
        mulpd xmm1, dqword[sst_LCPI91_5]
        addpd xmm1, dqword[rbp - 64]
        addpd xmm1, dqword[sst_LCPI91_6]
        cvttpd2dq xmm2, xmm1
        pshufd xmm0, xmm2, 80
        pcmpeqd xmm1, xmm1
        paddd xmm0, xmm1
        pxor xmm0, dqword[sst_LCPI91_7]
        pcmpgtd xmm0, dqword[sst_LCPI91_8]
        movmskpd eax, xmm0
        xor eax, 3
        cmp eax, 3
        jne sst_LBB91_25
        movd ecx, xmm2
        pshufd xmm0, xmm2, 85
        movd eax, xmm0
        imul r14, rcx, 11
        add r14, r15
        cmp byte[rax + r14], 46
        jne sst_LBB91_25
        add r14, rax
        lea rdi, [sst_L_str_467]
        movapd dqword[rbp - 64], xmm2
        call game_prout
        movapd xmm0, dqword[rbp - 64]
        movlpd qword[game_a+40], xmm0
        mov al, byte[game_a+28]
        mov byte[r14], al
        call game_dock
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_468]
        jmp sst_LBB91_2
sst_LBB91_19:
        push 10
        pop rdi
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_finish
        align 8
sst_LCPI92_0:
        dq 0x46293e5939a08cea
sst_LCPI92_1:
        dq 0xc07f400000000000
sst_LCPI92_2:
        dq 0x3f847ae147ae147b
sst_LCPI92_8:
        dq 0x3fd1c5d63886594b
sst_LCPI92_9:
        dq 0x3ff0000000000000
sst_LCPI92_10:
        dq 0x4008000000000000
sst_LCPI92_11:
        dq 0x3fd3333333333333
sst_LCPI92_13:
        dq 0x3fe0000000000000
sst_LCPI92_14:
        dq 0x3ff8000000000000
sst_LCPI92_15:
        dq 0x409f400000000000
sst_LCPI92_16:
        dq 0x4093880000000000
sst_LCPI92_17:
        dq 0x40a3880000000000
sst_LCPI92_18:
        dq 0x3fc6c16c16c16c17
        align 16
sst_LCPI92_3:
        dq 0x4024000000000000
        dq 0x4024000000000000
sst_LCPI92_4:
        dq 0x3fa999999999999a
        dq 0x3fa999999999999a
sst_LCPI92_5:
        dd 4294967287
        dd 4294967287
        dd 4294967287
        dd 4294967287
sst_LCPI92_6:
        dd 2147483648
        dd 2147483648
        dd 2147483648
        dd 2147483648
sst_LCPI92_7:
        dd 2147483639
        dd 2147483639
        dd 2147483639
        dd 2147483639
sst_LCPI92_12:
        dq 0x46293e5939a08cea
        dq 0x46293e5939a08cea
game_events:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        and dword[rbp - 52], 0
        movsd xmm5, qword[game_d+1072]
        movsd xmm0, qword[game_a+408]
        ucomisd xmm0, qword[sst_LCPI92_0]
        jne sst_LBB92_3
        jp sst_LBB92_3
        cmp dword[game_a+20], 68
        setne al
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_damage+72]
        setb cl
        test al, cl
        jne sst_LBB92_182
        cmp dword[game_a+180], 0
        jne sst_LBB92_182
sst_LBB92_3:
        addsd xmm5, qword[game_a+376]
        push 9
        pop rax
        mov qword[rbp - 96], 0
        xorpd xmm4, xmm4
        lea r13, [game_d]
        lea r14, [game_damage]
        lea r12, [game_future]
        mov ebx, eax
        mov dword[rbp - 84], 0
sst_LBB92_4:
        cmp dword[game_a+100], 0
        jne sst_LBB92_197
        xor r15d, r15d
        push 1
        pop rax
        movapd xmm0, xmm5
sst_LBB92_6:
        cmp rax, 9
        je sst_LBB92_8
        movsd xmm1, qword[r12 + 8*rax]
        ucomisd xmm0, xmm1
        cmovae r15d, eax
        movapd xmm2, xmm1
        cmpnlesd xmm2, xmm0
        movapd xmm3, xmm2
        andnpd xmm3, xmm1
        andpd xmm2, xmm0
        orpd xmm2, xmm3
        inc rax
        movapd xmm0, xmm2
        jmp sst_LBB92_6
sst_LBB92_8:
        movapd xmm3, xmm0
        subsd xmm3, qword[game_d+1072]
        cmp dword[game_a+184], 0
        je sst_LBB92_10
        movapd xmm1, xmm3
        mulsd xmm1, qword[sst_LCPI92_1]
        addsd xmm1, qword[game_a+312]
        movsd qword[game_a+312], xmm1
        ucomisd xmm4, xmm1
        jae sst_LBB92_191
sst_LBB92_10:
        movsd qword[game_d+1072], xmm0
        mov eax, dword[game_d+8]
        shl eax, 2
        add eax, dword[game_d+4]
        cvtsi2sd xmm0, eax
        movapd xmm1, xmm3
        mulsd xmm1, xmm0
        movsd xmm2, qword[game_d+1080]
        subsd xmm2, xmm1
        movsd qword[game_d+1080], xmm2
        divsd xmm2, xmm0
        movsd qword[game_d+1088], xmm2
        ucomisd xmm4, xmm2
        jae sst_LBB92_190
        movsd xmm0, qword[game_damage+40]
        ucomisd xmm4, xmm0
        setp al
        setne cl
        or cl, al
        mov eax, dword[game_a+20]
        cmp eax, 68
        setne dl
        and dl, cl
        cmp dl, 1
        jne sst_LBB92_16
        movsd xmm1, qword[game_a+352]
        ucomisd xmm3, xmm1
        jbe sst_LBB92_14
        ucomisd xmm0, xmm1
        ja sst_LBB92_192
sst_LBB92_14:
        subsd xmm1, xmm3
        movsd qword[game_a+352], xmm1
        ucomisd xmm3, xmm0
        jb sst_LBB92_16
        movsd xmm0, qword[game_a+296]
        movsd qword[game_a+352], xmm0
sst_LBB92_16:
        movapd xmm0, xmm3
        cmp eax, 68
        jne sst_LBB92_18
        divsd xmm0, qword[game_a+384]
sst_LBB92_18:
        xor ecx, ecx
sst_LBB92_19:
        cmp rcx, 16
        je sst_LBB92_24
        cmp rcx, 13
        je sst_LBB92_23
        movsd xmm1, qword[r14 + 8*rcx + 8]
        ucomisd xmm1, xmm4
        jbe sst_LBB92_23
        movapd xmm2, xmm0
        minsd xmm2, xmm1
        subsd xmm1, xmm2
        movsd qword[r14 + 8*rcx + 8], xmm1
sst_LBB92_23:
        inc rcx
        jmp sst_LBB92_19
sst_LBB92_24:
        cmp eax, 68
        sete cl
        movsd xmm0, qword[game_damage+112]
        ucomisd xmm0, xmm4
        seta dl
        and dl, cl
        cmp dl, 1
        jne sst_LBB92_26
        movapd xmm1, xmm3
        cmpltsd xmm1, qword[game_damage+136]
        movapd xmm2, xmm1
        andpd xmm2, xmm3
        andnpd xmm1, xmm0
        orpd xmm1, xmm2
        subsd xmm0, xmm1
        movsd qword[game_damage+112], xmm0
sst_LBB92_26:
        movsd xmm0, qword[game_a+408]
        ucomisd xmm0, qword[sst_LCPI92_0]
        jne sst_LBB92_27
        jnp sst_LBB92_40
sst_LBB92_27:
        cmp eax, 68
        setne al
        ucomisd xmm4, qword[game_damage+72]
        setb cl
        test al, cl
        jne sst_LBB92_40
        cmp dword[game_a+180], 0
        jne sst_LBB92_40
        movapd dqword[rbp - 80], xmm3
        movsd qword[rbp - 48], xmm5
        mov rax, 5055640609639927018
        mov qword[game_a+408], rax
        lea rdi, [sst_L_str_469]
        call game_prout
        lea rdi, [sst_L_str_470]
        call game_prout
        push 1
        pop rdi
        call game_skip
        lea rax, [game_starch+40]
        push 1
        pop rcx
sst_LBB92_30:
        cmp rcx, 9
        je sst_LBB92_37
        xor edx, edx
sst_LBB92_32:
        cmp rdx, 8
        je sst_LBB92_36
        cmp dword[rax + 4*rdx], 1000
        jl sst_LBB92_35
        mov dword[rax + 4*rdx], 1
sst_LBB92_35:
        inc rdx
        jmp sst_LBB92_32
sst_LBB92_36:
        inc rcx
        add rax, 36
        jmp sst_LBB92_30
sst_LBB92_37:
        cmp dword[game_a+236], 0
        jne sst_LBB92_39
        call game_attakreport
        mov dword[game_a+236], 1
sst_LBB92_39:
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_471]
        call game_prout
        mov edi, ebx
        call game_skip
        push 9
        pop rax
        mov ebx, eax
        xorpd xmm4, xmm4
        movsd xmm5, qword[rbp - 48]
        movapd xmm3, dqword[rbp - 80]
sst_LBB92_40:
        movsd xmm0, qword[game_a+376]
        subsd xmm0, xmm3
        movsd qword[game_a+376], xmm0
        test r15d, r15d
        je sst_LBB92_65
        cmp r15d, 8
        je sst_LBB92_105
        cmp r15d, 2
        je sst_LBB92_92
        cmp r15d, 3
        je sst_LBB92_52
        cmp r15d, 4
        je sst_LBB92_63
        cmp r15d, 5
        je sst_LBB92_87
        cmp r15d, 6
        je sst_LBB92_82
        cmp r15d, 7
        je sst_LBB92_53
        cmp r15d, 1
        jne sst_LBB92_4
        movsd qword[rbp - 48], xmm5
        cmp dword[rbp - 52], 0
        jne sst_LBB92_51
        push 1
        pop rdi
        call game_pause
sst_LBB92_51:
        mov dword[rbp - 52], 1
        xor edi, edi
        xor esi, esi
        call game_snova
        movsd xmm0, qword[game_d+1072]
        movsd qword[rbp - 80], xmm0
        movsd xmm0, qword[game_a+272]
        mulsd xmm0, qword[sst_LCPI92_13]
        call game_expran
        addsd xmm0, qword[rbp - 80]
        movsd qword[game_future+8], xmm0
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rax, rax, 36
        add rax, r13
        cmp dword[rax + 4*rcx + 32], 1000
        xorpd xmm4, xmm4
        movsd xmm5, qword[rbp - 48]
        jne sst_LBB92_4
        jmp sst_LBB92_197
sst_LBB92_52:
        mov ecx, 1096
        lea rdi, [game_snapsht]
        mov rsi, r13
        rep movsb
        mov dword[game_d], 1
        movsd xmm0, qword[game_d+1072]
        movsd qword[rbp - 80], xmm0
        movsd xmm0, qword[game_a+272]
        mulsd xmm0, qword[sst_LCPI92_13]
        movsd qword[rbp - 48], xmm5
        call game_expran
        movsd xmm5, qword[rbp - 48]
        xorpd xmm4, xmm4
        addsd xmm0, qword[rbp - 80]
        movsd qword[game_future+24], xmm0
        jmp sst_LBB92_4
sst_LBB92_53:
        mov rax, 5055640609639927018
        mov qword[game_future+56], rax
        mov dword[game_a+172], 2
        mov esi, dword[game_d+816]
        movsxd rdi, esi
        mov ecx, dword[game_d+820]
        movsxd r8, ecx
        imul rax, rdi, 36
        add rax, r13
        mov eax, dword[rax + 4*r8 + 32]
        cdq
        push 100
        pop r9
        idiv r9d
        cmp edx, 10
        jl sst_LBB92_4
        movsd xmm0, qword[game_a+216]
        mov dword[game_a+216], esi
        mov dword[game_a+220], ecx
sst_LBB92_55:
        imul rax, rdi, 36
        lea rdx, [game_starch]
        add rax, rdx
        lea rax, [rax + 4*r8]
        mov edx, dword[rax]
        cmp edx, -1
        jne sst_LBB92_57
        and dword[rax], 0
        xor edx, edx
sst_LBB92_57:
        cmp esi, dword[game_a+32]
        movapd dqword[rbp - 112], xmm0
        jne sst_LBB92_136
        cmp ecx, dword[game_a+36]
        jne sst_LBB92_136
        movsd qword[rbp - 48], xmm5
        cmp edx, 1000
        jl sst_LBB92_61
        add edx, -10
        mov dword[rax], edx
sst_LBB92_61:
        movsxd rax, dword[game_a+56]
        movsxd rcx, dword[game_a+60]
        imul rax, rax, 11
        lea rdx, [game_quad]
        add rax, rdx
        mov byte[rcx + rax], 46
        and qword[game_a+56], 0
        call game_newcnd
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_485]
sst_LBB92_62:
        call game_prout
        xorpd xmm4, xmm4
        movapd xmm0, dqword[rbp - 112]
        movsd xmm5, qword[rbp - 48]
        jmp sst_LBB92_137
sst_LBB92_63:
        mov eax, dword[game_d+8]
        test eax, eax
        sete cl
        mov edx, dword[game_d+12]
        mov dword[rbp - 80], edx
        test edx, edx
        sete dl
        or dl, cl
        je sst_LBB92_115
        movapd xmm0, dqword[sst_LCPI92_12]
        movapd dqword[game_future+32], xmm0
        jmp sst_LBB92_4
sst_LBB92_65:
        cmp dword[game_d+824], 0
        je sst_LBB92_197
        cmp dword[game_a+180], 0
        jne sst_LBB92_197
        mov eax, dword[rbp - 84]
        add eax, dword[rbp - 96]
        jg sst_LBB92_197
        cmp dword[game_a+20], 68
        je sst_LBB92_197
        cmp dword[game_a+172], 1
        je sst_LBB92_197
        cmp dword[game_a+176], 1
        je sst_LBB92_197
        cmp dword[game_a+164], 0
        jne sst_LBB92_81
        movsd xmm0, qword[game_a+312]
        movsd xmm1, qword[sst_LCPI92_15]
        ucomisd xmm1, xmm0
        mov eax, dword[game_a+24]
        jbe sst_LBB92_75
        cmp eax, 3
        jg sst_LBB92_75
        movsd xmm1, qword[sst_LCPI92_16]
        ucomisd xmm1, qword[game_a+320]
        ja sst_LBB92_81
sst_LBB92_75:
        movsd xmm1, qword[game_damage+24]
        ucomisd xmm1, xmm4
        jbe sst_LBB92_77
        cmp eax, 4
        setl cl
        movsd xmm2, qword[game_damage+32]
        ucomisd xmm2, xmm4
        seta dl
        or dl, cl
        jne sst_LBB92_81
sst_LBB92_77:
        xorpd xmm2, xmm2
        cmpnltsd xmm2, xmm1
        cmpnltsd xmm0, qword[sst_LCPI92_17]
        andpd xmm0, xmm2
        movd ecx, xmm0
        test cl, 1
        jne sst_LBB92_197
        movsd xmm0, qword[game_damage+64]
        ucomisd xmm0, xmm4
        jbe sst_LBB92_197
        cmp eax, 5
        jl sst_LBB92_81
        movsd xmm0, qword[game_damage+32]
        ucomisd xmm0, xmm4
        jbe sst_LBB92_197
sst_LBB92_81:
        movq xmm0, qword[game_d+816]
        movq xmm1, qword[game_a+32]
        psubd xmm0, xmm1
        cvtdq2pd xmm1, xmm0
        mulpd xmm1, xmm1
        movapd xmm0, xmm1
        unpckhpd xmm0, xmm1
        addsd xmm0, xmm1
        push 1
        pop rax
        mov qword[rbp - 96], rax
        jmp sst_LBB92_98
sst_LBB92_82:
        movsd xmm0, qword[game_d+1072]
        addsd xmm0, qword[sst_LCPI92_8]
        movsd qword[game_future+48], xmm0
        mov eax, dword[game_a+164]
        add eax, dword[rbp - 96]
        jne sst_LBB92_4
        cmp dword[game_a+172], 1
        je sst_LBB92_4
        cmp dword[game_a+176], 1
        jne sst_LBB92_86
        cmp dword[game_a+96], 1
        jne sst_LBB92_4
sst_LBB92_86:
        lea rdi, [rbp - 52]
        movsd qword[rbp - 48], xmm5
        call game_scom
        movsd xmm5, qword[rbp - 48]
        xorpd xmm4, xmm4
        jmp sst_LBB92_4
sst_LBB92_87:
        mov rax, 5055640609639927018
        mov qword[game_future+40], rax
        mov eax, dword[game_d+8]
        mov esi, dword[game_a+216]
        movsxd rdi, esi
        mov ecx, dword[game_a+220]
        movsxd r8, ecx
        push 1
        pop rdx
        mov ebx, edx
sst_LBB92_88:
        cmp ebx, eax
        jg sst_LBB92_145
        movsxd rdx, ebx
        cmp dword[r13 + 4*rdx + 356], esi
        jne sst_LBB92_91
        cmp dword[r13 + 4*rdx + 400], ecx
        je sst_LBB92_132
sst_LBB92_91:
        inc ebx
        jmp sst_LBB92_88
sst_LBB92_92:
        cmp dword[game_d+8], 0
        je sst_LBB92_131
        movsd qword[rbp - 48], xmm5
        call game_Rand
        cvtsi2sd xmm1, dword[game_d+8]
        mulsd xmm0, xmm1
        addsd xmm0, qword[sst_LCPI92_9]
        cvttsd2si ebx, xmm0
        cmp dword[rbp - 96], 0
        jne sst_LBB92_135
        cmp dword[game_a+20], 68
        je sst_LBB92_135
        cmp dword[game_a+180], 0
        jne sst_LBB92_135
        movsxd rax, ebx
        movq xmm0, qword[game_a+32]
        movd xmm2, dword[r13 + 4*rax + 400]
        movd xmm3, dword[r13 + 4*rax + 356]
        punpckldq xmm3, xmm2
        psubd xmm3, xmm0
        cvtdq2pd xmm2, xmm3
        mulpd xmm2, xmm2
        movapd xmm0, xmm2
        unpckhpd xmm0, xmm2
        addsd xmm0, xmm2
        xorpd xmm2, xmm2
        ucomisd xmm0, xmm2
        jne sst_LBB92_97
        jnp sst_LBB92_135
sst_LBB92_97:
        mov qword[rbp - 96], 0
sst_LBB92_98:
        call sqrt
        cmp dword[rbp - 52], 0
        jne sst_LBB92_100
        push 1
        pop rdi
        movsd qword[rbp - 48], xmm0
        call game_pause
        movsd xmm0, qword[rbp - 48]
sst_LBB92_100:
        mov dword[rbp - 52], 1
        mulsd xmm0, qword[sst_LCPI92_18]
        movsd qword[game_a+376], xmm0
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_36]
        call game_proutn
        call game_crmshp
        lea rdi, [sst_L_str_472]
        call game_prout
        push 1
        pop rdi
        call game_atover
        cmp dword[game_a+100], 0
        jne sst_LBB92_197
        cmp dword[game_a+160], 1
        je sst_LBB92_195
        cmp dword[game_a+168], 0
        jne sst_LBB92_154
        push 1
        pop rdi
        call game_skip
        call game_Rand
        ucomisd xmm0, qword[sst_LCPI92_13]
        jbe sst_LBB92_153
        lea rdi, [sst_L_str_473]
        call game_prout
        lea rdi, [sst_L_str_474]
        call game_prout
        mov rax, -4601552919265804288
        mov qword[game_damage+80], rax
        or dword[game_a+168], -1
        jmp sst_LBB92_154
sst_LBB92_105:
        movsd xmm0, qword[game_d+1072]
        addsd xmm0, qword[sst_LCPI92_2]
        movsd qword[game_future+64], xmm0
        movupd xmm0, dqword[game_a+440]
        movupd xmm1, dqword[game_a+424]
        addpd xmm1, xmm0
        movupd dqword[game_a+424], xmm1
        divpd xmm1, dqword[sst_LCPI92_3]
        addpd xmm1, dqword[sst_LCPI92_4]
        cvttpd2dq xmm0, xmm1
        movq xmm1, qword[game_a+240]
        pcmpeqd xmm1, xmm0
        pshufd xmm1, xmm1, 80
        movmskpd eax, xmm1
        movd ebx, xmm0
        cmp eax, 3
        jne sst_LBB92_127
sst_LBB92_106:
        cmp dword[game_a+20], 68
        setne al
        movsd xmm0, qword[game_damage+72]
        ucomisd xmm4, xmm0
        setb cl
        test al, cl
        jne sst_LBB92_111
        cmp dword[game_a+180], 0
        jne sst_LBB92_111
        ucomisd xmm0, xmm4
        movsxd rcx, dword[game_a+240]
        movsxd rax, dword[game_a+244]
        push 1
        pop rdx
        jbe sst_LBB92_110
        imul rdx, rcx, 36
        add rdx, r13
        mov edx, dword[rdx + 4*rax + 32]
        mov esi, 1000
        add edx, esi
sst_LBB92_110:
        imul rcx, rcx, 36
        lea rsi, [game_starch]
        add rcx, rsi
        mov dword[rcx + 4*rax], edx
sst_LBB92_111:
        dec dword[game_a+248]
        jne sst_LBB92_4
        cmp dword[game_a+252], 0
        je sst_LBB92_4
        movsxd rax, dword[game_a+240]
        movsxd rcx, dword[game_a+244]
        imul rax, rax, 36
        add rax, r13
        mov eax, dword[rax + 4*rcx + 32]
        cdq
        push 10
        pop rcx
        idiv ecx
        test edx, edx
        jle sst_LBB92_4
        push 1
        pop rdi
        xor esi, esi
        movsd qword[rbp - 48], xmm5
        call game_snova
        movsd xmm5, qword[rbp - 48]
        xorpd xmm4, xmm4
        mov rax, 5055640609639927018
        mov qword[game_future+64], rax
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rax, rax, 36
        add rax, r13
        cmp dword[rax + 4*rcx + 32], 1000
        jne sst_LBB92_4
        jmp sst_LBB92_197
sst_LBB92_115:
        mov edx, dword[game_a+32]
        mov esi, dword[game_a+36]
        mov edi, dword[game_d+816]
        mov r8d, dword[game_d+820]
        push 1
        pop r9
        movsd qword[rbp - 48], xmm5
sst_LBB92_116:
        cmp r9d, dword[rbp - 80]
        jg sst_LBB92_181
        movsxd r10, r9d
        push 1
        pop r11
sst_LBB92_118:
        cmp r11d, eax
        jg sst_LBB92_126
        mov ebx, dword[r13 + 4*r10 + 444]
        movsxd rcx, r11d
        cmp ebx, dword[r13 + 4*rcx + 356]
        jne sst_LBB92_125
        mov r15d, dword[r13 + 4*r10 + 468]
        cmp r15d, dword[r13 + 4*rcx + 400]
        jne sst_LBB92_125
        cmp ebx, edx
        jne sst_LBB92_123
        cmp r15d, esi
        je sst_LBB92_125
sst_LBB92_123:
        cmp ebx, edi
        jne sst_LBB92_129
        cmp r15d, r8d
        jne sst_LBB92_129
sst_LBB92_125:
        inc r11d
        jmp sst_LBB92_118
sst_LBB92_126:
        inc r9d
        jmp sst_LBB92_116
sst_LBB92_127:
        movq qword[game_a+240], xmm0
        pshufd xmm1, xmm0, 80
        paddd xmm1, dqword[sst_LCPI92_5]
        pxor xmm1, dqword[sst_LCPI92_6]
        pcmpgtd xmm1, dqword[sst_LCPI92_7]
        movmskpd eax, xmm1
        xor eax, 3
        setne r15b
        je sst_LBB92_146
        mov ecx, dword[game_a+20]
        movsd xmm0, qword[game_damage+72]
        mov eax, dword[game_a+180]
        jmp sst_LBB92_147
sst_LBB92_129:
        mov dword[game_a+216], ebx
        mov dword[game_a+220], r15d
        movsd xmm0, qword[game_d+1072]
        addsd xmm0, qword[sst_LCPI92_9]
        movsd qword[rbp - 80], xmm0
        call game_Rand
        mulsd xmm0, qword[sst_LCPI92_10]
        addsd xmm0, qword[rbp - 80]
        movsd qword[game_future+40], xmm0
        cmp dword[game_a+172], 0
        je sst_LBB92_170
        movsd xmm1, qword[game_future+56]
        subsd xmm1, qword[game_d+1072]
        addsd xmm0, xmm1
        movsd qword[rbp - 80], xmm0
        movsd qword[game_future+40], xmm0
        jmp sst_LBB92_171
sst_LBB92_131:
        mov rax, 5055640609639927018
        mov qword[game_future+16], rax
        jmp sst_LBB92_4
sst_LBB92_132:
        cmp dword[game_d+12], 0
        je sst_LBB92_145
        imul rax, rdi, 36
        add rax, r13
        mov eax, dword[rax + 4*r8 + 32]
        cdq
        push 100
        pop r9
        idiv r9d
        cmp edx, 9
        jle sst_LBB92_145
        movapd xmm0, dqword[rbp - 112]
        jmp sst_LBB92_55
sst_LBB92_135:
        movsd xmm0, qword[game_d+1072]
        addsd xmm0, qword[game_a+376]
        movsd qword[rbp - 80], xmm0
        movsd xmm0, qword[game_a+272]
        mulsd xmm0, qword[sst_LCPI92_14]
        divsd xmm0, xmm1
        call game_expran
        addsd xmm0, qword[rbp - 80]
        movsd qword[game_future+16], xmm0
        xorpd xmm4, xmm4
        movsd xmm5, qword[rbp - 48]
        jmp sst_LBB92_4
sst_LBB92_136:
        cmp dword[game_d+12], 1
        jne sst_LBB92_165
sst_LBB92_137:
        movsxd rax, dword[game_a+216]
        movsxd rcx, dword[game_a+220]
        imul rdx, rax, 36
        add rdx, r13
        add dword[rdx + 4*rcx + 32], -10
        mov edx, dword[game_d+12]
        push 1
        pop rsi
        mov ebx, esi
sst_LBB92_138:
        cmp ebx, edx
        jg sst_LBB92_143
        movsxd rsi, ebx
        cmp dword[r13 + 4*rsi + 444], eax
        jne sst_LBB92_142
        cmp dword[r13 + 4*rsi + 468], ecx
        jne sst_LBB92_142
        movsxd rdx, edx
        mov edx, dword[r13 + 4*rdx + 444]
        mov dword[r13 + 4*rsi + 444], edx
        movsxd rdx, dword[game_d+12]
        mov edx, dword[r13 + 4*rdx + 468]
        mov dword[r13 + 4*rsi + 468], edx
        mov edx, dword[game_d+12]
sst_LBB92_142:
        inc ebx
        jmp sst_LBB92_138
sst_LBB92_143:
        dec edx
        mov dword[game_d+12], edx
        cmp dword[game_a+172], 2
        jne sst_LBB92_145
        movlpd qword[game_a+216], xmm0
        and dword[game_a+172], 0
        jmp sst_LBB92_4
sst_LBB92_145:
        and qword[game_a+216], 0
        jmp sst_LBB92_4
sst_LBB92_146:
        pshufd xmm0, xmm0, 85
        movd eax, xmm0
        imul rcx, rbx, 36
        add rcx, r13
        cmp dword[rcx + 4*rax + 32], 1000
        mov ecx, dword[game_a+20]
        movsd xmm0, qword[game_damage+72]
        mov eax, dword[game_a+180]
        jne sst_LBB92_177
sst_LBB92_147:
        cmp ecx, 68
        setne cl
        ucomisd xmm4, xmm0
        setb dl
        test cl, dl
        jne sst_LBB92_152
        test eax, eax
        jne sst_LBB92_152
        movsd qword[rbp - 48], xmm5
        cmp dword[rbp - 52], 0
        jne sst_LBB92_151
        push 1
        pop rdi
        call game_pause
sst_LBB92_151:
        mov dword[rbp - 52], 1
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_491]
        call game_proutn
        test r15b, r15b
        lea rdi, [sst_L_str_493]
        lea rax, [sst_L_str_492]
        cmovne rdi, rax
        call game_proutn
        lea rdi, [sst_L_str_483]
        call game_prout
        xorpd xmm4, xmm4
        movsd xmm5, qword[rbp - 48]
sst_LBB92_152:
        mov rax, 5055640609639927018
        mov qword[game_future+64], rax
        jmp sst_LBB92_4
sst_LBB92_153:
        lea rdi, [sst_L_str_475]
        call game_prout
sst_LBB92_154:
        test r15d, r15d
        movsxd rax, ebx
        lea rcx, [r13 + 4*rax + 356]
        lea rax, [r13 + 4*rax + 400]
        lea rdx, [game_d+816]
        cmove rcx, rdx
        lea rdx, [game_d+820]
        cmove rax, rdx
        mov ecx, dword[rcx]
        mov dword[game_a+32], ecx
        mov eax, dword[rax]
        mov dword[game_a+36], eax
        lea rdi, [game_a+40]
        lea rsi, [game_a+44]
        call game_iran10
        call game_crmshp
        lea rdi, [sst_L_str_476]
        call game_proutn
        mov esi, dword[game_a+32]
        mov edx, dword[game_a+36]
        push 1
        pop r15
        mov edi, r15d
        call game_cramlc
        lea rdi, [sst_L_str_477]
        call game_proutn
        mov esi, dword[game_a+40]
        mov edx, dword[game_a+44]
        push 2
        pop rdi
        call game_cramlc
        mov edi, r15d
        call game_skip
        movsd xmm0, qword[game_a+392]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB92_155
        jnp sst_LBB92_156
sst_LBB92_155:
        lea rdi, [sst_L_str_478]
        call game_prout
        xorpd xmm1, xmm1
        and qword[game_a+392], 0
sst_LBB92_156:
        movsd xmm0, qword[game_a+328]
        ucomisd xmm0, xmm1
        jne sst_LBB92_161
        jp sst_LBB92_161
        movsd xmm0, qword[game_damage+64]
        ucomisd xmm0, xmm1
        jne sst_LBB92_160
        jp sst_LBB92_160
        movsd xmm0, qword[game_a+320]
        ucomisd xmm0, xmm1
        jbe sst_LBB92_160
        push 2
        pop rdi
        call game_sheild
        and dword[game_a+104], 0
        jmp sst_LBB92_161
sst_LBB92_160:
        lea rdi, [sst_L_str_479]
        call game_prout
sst_LBB92_161:
        xor edi, edi
        call game_newqad
        movsd xmm5, qword[game_d+1072]
        addsd xmm5, qword[game_a+376]
        mov eax, dword[game_d+8]
        test eax, eax
        jle sst_LBB92_163
        movsd xmm0, qword[game_a+272]
        mulsd xmm0, qword[sst_LCPI92_14]
        cvtsi2sd xmm1, eax
        divsd xmm0, xmm1
        movsd qword[rbp - 48], xmm5
        call game_expran
        movsd xmm5, qword[rbp - 48]
        addsd xmm0, xmm5
        movsd qword[game_future+16], xmm0
        jmp sst_LBB92_164
sst_LBB92_163:
        mov rax, 5055640609639927018
        mov qword[game_future+16], rax
sst_LBB92_164:
        push 1
        pop rax
        mov dword[rbp - 84], eax
        xorpd xmm4, xmm4
        jmp sst_LBB92_4
sst_LBB92_165:
        cmp dword[game_a+20], 68
        setne al
        ucomisd xmm4, qword[game_damage+72]
        setb cl
        test al, cl
        jne sst_LBB92_137
        cmp dword[game_a+180], 0
        jne sst_LBB92_137
        movsd qword[rbp - 48], xmm5
        cmp dword[rbp - 52], 0
        jne sst_LBB92_169
        push 1
        pop rdi
        call game_pause
sst_LBB92_169:
        mov dword[rbp - 52], 1
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_486]
        call game_prout
        lea rdi, [sst_L_str_487]
        call game_proutn
        mov esi, dword[game_a+216]
        mov edx, dword[game_a+220]
        mov edi, ebx
        call game_cramlc
        lea rdi, [sst_L_str_488]
        call game_prout
        cmp dword[game_a+172], 2
        lea rdi, [sst_L_str_490]
        lea rax, [sst_L_str_489]
        cmove rdi, rax
        jmp sst_LBB92_62
sst_LBB92_170:
        movsd qword[rbp - 80], xmm0
sst_LBB92_171:
        movsd xmm0, qword[game_a+272]
        mulsd xmm0, qword[sst_LCPI92_11]
        call game_expran
        and dword[game_a+236], 0
        addsd xmm0, qword[rbp - 80]
        movsd qword[game_future+32], xmm0
        cmp dword[game_a+20], 68
        setne cl
        xorpd xmm4, xmm4
        ucomisd xmm4, qword[game_damage+72]
        setb dl
        mov eax, dword[game_a+180]
        push 1
        pop rsi
        mov ebx, esi
        test cl, dl
        movsd xmm5, qword[rbp - 48]
        jne sst_LBB92_4
        push 1
        pop rcx
        mov ebx, ecx
        test eax, eax
        jne sst_LBB92_4
        mov dword[game_a+236], 1
        cmp dword[rbp - 52], 0
        jne sst_LBB92_175
        push 1
        pop rdi
        call game_pause
sst_LBB92_175:
        mov dword[rbp - 52], 1
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_480]
        call game_proutn
        mov esi, dword[game_a+216]
        mov edx, dword[game_a+220]
        mov edi, ebx
        call game_cramlc
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_481]
        call game_prout
        lea rdi, [sst_L_str_482]
        call game_proutn
        movsd xmm0, qword[game_future+40]
        mov edi, ebx
        mov esi, ebx
        call game_cramf
        lea rdi, [sst_L_str_483]
        call game_prout
        movsd xmm0, qword[game_a+392]
        xorpd xmm4, xmm4
        ucomisd xmm0, xmm4
        movsd xmm5, qword[rbp - 48]
        jne sst_LBB92_176
        jnp sst_LBB92_4
sst_LBB92_176:
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_484]
        call game_proutn
        call game_ja
        movsd xmm5, qword[rbp - 48]
        xorpd xmm4, xmm4
        test eax, eax
        je sst_LBB92_4
        jmp sst_LBB92_196
sst_LBB92_177:
        cmp ecx, 68
        setne cl
        ucomisd xmm4, xmm0
        setb dl
        and dl, cl
        test eax, eax
        setne al
        or al, dl
        jne sst_LBB92_106
        movsd qword[rbp - 48], xmm5
        cmp dword[rbp - 52], 0
        jne sst_LBB92_180
        push 1
        pop rdi
        call game_pause
sst_LBB92_180:
        mov dword[rbp - 52], 1
        push 1
        pop r15
        mov edi, r15d
        call game_skip
        lea rdi, [sst_L_str_494]
        call game_proutn
        mov esi, dword[game_a+240]
        mov edx, dword[game_a+244]
        mov edi, r15d
        call game_cramlc
        lea rdi, [sst_L_str_483]
        call game_prout
        xorpd xmm4, xmm4
        movsd xmm5, qword[rbp - 48]
        jmp sst_LBB92_106
sst_LBB92_181:
        movsd xmm0, qword[game_d+1072]
        movsd qword[rbp - 80], xmm0
        movsd xmm0, qword[game_a+272]
        mulsd xmm0, qword[sst_LCPI92_11]
        call game_expran
        movsd xmm5, qword[rbp - 48]
        xorpd xmm4, xmm4
        addsd xmm0, qword[rbp - 80]
        movsd qword[game_future+32], xmm0
        mov rax, 5055640609639927018
        mov qword[game_future+40], rax
        xor ebx, ebx
        jmp sst_LBB92_4
sst_LBB92_182:
        movsd qword[game_a+408], xmm5
        push 1
        pop rax
        lea rcx, [game_starch+40]
        lea rdx, [game_d+72]
        mov esi, 1000
sst_LBB92_183:
        cmp rax, 9
        je sst_LBB92_3
        xor edi, edi
sst_LBB92_185:
        cmp rdi, 8
        je sst_LBB92_189
        cmp dword[rcx + 4*rdi], 1
        jne sst_LBB92_188
        mov r8d, dword[rdx + 4*rdi]
        add r8d, esi
        mov dword[rcx + 4*rdi], r8d
sst_LBB92_188:
        inc rdi
        jmp sst_LBB92_185
sst_LBB92_189:
        inc rax
        add rcx, 36
        add rdx, 36
        jmp sst_LBB92_183
sst_LBB92_190:
        push 1
        jmp sst_LBB92_193
sst_LBB92_191:
        push 3
        jmp sst_LBB92_193
sst_LBB92_192:
        push 2
sst_LBB92_193:
        pop rdi
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_finish
sst_LBB92_195:
        push 17
        jmp sst_LBB92_193
sst_LBB92_196:
        and qword[game_a+392], 0
        and qword[game_a+376], 0
sst_LBB92_197:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
sst_LCPI93_0:
        dq 0x3ff0000000000000
sst_LCPI93_1:
        dq 0x4000cccccccccccd
        align 16
sst_LCPI93_2:
        dq 0x46293e5939a08cea
        dq 0x46293e5939a08cea
game_snova:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r13d, esi
        push 10
        pop rbx
        mov dword[rbp - 44], edi
        mov r12d, edi
        test esi, esi
        je sst_LBB93_1
sst_LBB93_37:
        push 1
        pop r14
        mov edi, r14d
        call game_skip
        lea rdi, [sst_L_str_265]
        call game_proutn
        mov edi, r14d
        call game_skip
        lea rdi, [sst_L_str_508]
        call game_proutn
        push 2
        pop rdi
        mov esi, r12d
        mov edx, r13d
        call game_cramlc
        mov edi, r14d
        call game_skip
        mov r14d, dword[game_a+32]
        mov r15d, dword[game_a+36]
        sub r12d, dword[game_a+40]
        cvtsi2sd xmm0, r12d
        sub r13d, dword[game_a+44]
        mulsd xmm0, xmm0
        cvtsi2sd xmm1, r13d
        mulsd xmm1, xmm1
        addsd xmm1, xmm0
        movsd xmm0, qword[sst_LCPI93_1]
        ucomisd xmm0, xmm1
        jb sst_LBB93_39
        lea rdi, [sst_L_str_509]
        call game_proutn
        lea rdi, [sst_L_str_510]
        call game_proutn
        push 1
        pop rdi
        call game_skip
        call game_stars
        mov dword[game_a+100], 1
        jmp sst_LBB93_39
sst_LBB93_1:
        cmp dword[rbp - 44], 1
        jne sst_LBB93_2
        mov r14d, dword[game_a+240]
        mov r15d, dword[game_a+244]
        jmp sst_LBB93_19
sst_LBB93_2:
        push 1
        pop rcx
        xor r14d, r14d
        lea rsi, [game_d+72]
sst_LBB93_3:
        cmp rcx, 9
        je sst_LBB93_8
        xor edi, edi
sst_LBB93_5:
        cmp rdi, 8
        je sst_LBB93_7
        mov eax, dword[rsi + 4*rdi]
        cdq
        idiv ebx
        add r14d, edx
        inc rdi
        jmp sst_LBB93_5
sst_LBB93_7:
        inc rcx
        add rsi, 36
        jmp sst_LBB93_3
sst_LBB93_8:
        test r14d, r14d
        je sst_LBB93_77
        call game_Rand
        cvtsi2sd xmm1, r14d
        mulsd xmm1, xmm0
        addsd xmm1, qword[sst_LCPI93_0]
        cvttsd2si ecx, xmm1
        push 1
        pop r14
        lea rsi, [game_d+72]
        push 9
        pop r15
sst_LBB93_10:
        cmp r14, 9
        je sst_LBB93_11
        xor edi, edi
sst_LBB93_13:
        cmp rdi, 8
        je sst_LBB93_16
        mov eax, dword[rsi + 4*rdi]
        cdq
        idiv ebx
        sub ecx, edx
        test ecx, ecx
        jle sst_LBB93_18
        inc rdi
        jmp sst_LBB93_13
sst_LBB93_16:
        test ecx, ecx
        jle sst_LBB93_19
        inc r14
        add rsi, 36
        jmp sst_LBB93_10
sst_LBB93_18:
        inc edi
        mov r15d, edi
sst_LBB93_19:
        cmp r14d, dword[game_a+36]
        jne sst_LBB93_22
        cmp r15d, r14d
        jne sst_LBB93_22
        cmp dword[game_a+96], 0
        jne sst_LBB93_22
        call game_Rand
        movsxd rax, r15d
        imul rcx, rax, 36
        lea rdx, [game_d]
        add rdx, rcx
        mov eax, dword[rdx + 4*rax + 32]
        cdq
        idiv ebx
        cvtsi2sd xmm1, edx
        mulsd xmm1, xmm0
        addsd xmm1, qword[sst_LCPI93_0]
        cvttsd2si eax, xmm1
        xor r13d, r13d
        push 1
        pop r12
        lea rcx, [game_quad+12]
        push -9
        pop rdx
sst_LBB93_26:
        cmp r12, 10
        je sst_LBB93_27
        mov r13, rdx
sst_LBB93_29:
        test r13, r13
        je sst_LBB93_33
        cmp byte[rcx + r13 + 9], 42
        jne sst_LBB93_32
        dec eax
        je sst_LBB93_35
sst_LBB93_32:
        inc r13
        jmp sst_LBB93_29
sst_LBB93_33:
        test eax, eax
        je sst_LBB93_36
        inc r12
        add rcx, 11
        mov r13d, ebx
        jmp sst_LBB93_26
sst_LBB93_22:
        cmp dword[game_a+20], 68
        setne al
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_damage+72]
        setb cl
        test al, cl
        jne sst_LBB93_39
        cmp dword[game_a+180], 0
        jne sst_LBB93_39
        push 1
        pop r12
        mov edi, r12d
        call game_skip
        lea rdi, [sst_L_str_505]
        call game_proutn
        movsd xmm0, qword[game_d+1072]
        xor edi, edi
        mov esi, r12d
        call game_cramf
        mov edi, r12d
        call game_skip
        lea rdi, [sst_L_str_506]
        call game_proutn
        mov edi, r12d
        mov esi, r14d
        mov edx, r15d
        call game_cramlc
        lea rdi, [sst_L_str_507]
        call game_prout
sst_LBB93_39:
        movsxd rsi, r14d
        movsxd r8, r15d
        imul rdi, rsi, 36
        lea r10, [game_d]
        lea r13, [r10 + rdi]
        mov eax, dword[r13 + 4*r8 + 32]
        push 100
        pop r12
        cdq
        idiv r12d
        mov ecx, eax
        sub dword[game_d+4], eax
        cmp esi, dword[game_d+816]
        jne sst_LBB93_40
        mov r9d, 0
        cmp r15d, dword[game_d+820]
        jne sst_LBB93_43
        and qword[game_a+172], 0
        and qword[game_d+816], 0
        and dword[game_d+824], 0
        dec ecx
        movapd xmm0, dqword[sst_LCPI93_2]
        movapd dqword[game_future+48], xmm0
        push 1
        pop r9
        jmp sst_LBB93_43
sst_LBB93_40:
        xor r9d, r9d
sst_LBB93_43:
        movsxd rax, dword[game_d+8]
        test rax, rax
        mov qword[rbp - 56], rdi
        mov dword[rbp - 48], r9d
        je sst_LBB93_44
        push 1
        pop rdx
sst_LBB93_46:
        cmp edx, eax
        jg sst_LBB93_44
        movsxd rsi, edx
        cmp dword[r10 + 4*rsi + 356], r14d
        jne sst_LBB93_79
        cmp dword[r10 + 4*rsi + 400], r15d
        je sst_LBB93_49
sst_LBB93_79:
        inc edx
        jmp sst_LBB93_46
sst_LBB93_44:
        xor r9d, r9d
sst_LBB93_51:
        mov edi, dword[r13 + 4*r8 + 492]
        and dword[r13 + 4*r8 + 492], 0
        mov eax, edi
        cdq
        idiv ebx
        mov esi, eax
        sub dword[game_d+832], eax
        imul ebx, eax, -10
        add ebx, edi
        je sst_LBB93_58
        push 1
        pop rax
        mov edx, dword[game_a+140]
sst_LBB93_53:
        cmp eax, edx
        jg sst_LBB93_58
        movsxd rdi, eax
        imul rdi, rdi, 20
        cmp dword[rdi + r10 + 844], r14d
        jne sst_LBB93_57
        add rdi, r10
        add rdi, 844
        cmp dword[rdi + 4], r15d
        jne sst_LBB93_57
        mov r11d, dword[game_nulplanet+16]
        mov dword[rdi + 16], r11d
        movupd xmm0, dqword[game_nulplanet]
        movupd dqword[rdi], xmm0
sst_LBB93_57:
        inc eax
        jmp sst_LBB93_53
sst_LBB93_58:
        movsxd rax, dword[game_d+12]
        test rax, rax
        je sst_LBB93_64
        push 1
        pop rdx
sst_LBB93_60:
        cmp edx, eax
        jg sst_LBB93_64
        movsxd rdi, edx
        cmp dword[r10 + 4*rdi + 444], r14d
        jne sst_LBB93_80
        cmp dword[r10 + 4*rdi + 468], r15d
        je sst_LBB93_63
sst_LBB93_80:
        inc edx
        jmp sst_LBB93_60
sst_LBB93_49:
        mov eax, dword[r10 + 4*rax + 356]
        mov dword[r10 + 4*rsi + 356], eax
        movsxd rax, dword[game_d+8]
        mov eax, dword[r10 + 4*rax + 400]
        mov dword[r10 + 4*rsi + 400], eax
        movsxd rax, dword[game_d+8]
        and dword[r10 + 4*rax + 400], 0
        movsxd rax, dword[game_d+8]
        and dword[r10 + 4*rax + 356], 0
        dec ecx
        dec dword[game_d+8]
        push 1
        pop r9
        jne sst_LBB93_51
        mov rax, 5055640609639927018
        mov qword[game_future+16], rax
        jmp sst_LBB93_51
sst_LBB93_63:
        mov eax, dword[r10 + 4*rax + 444]
        mov dword[r10 + 4*rdi + 444], eax
        movsxd rax, dword[game_d+12]
        mov eax, dword[r10 + 4*rax + 468]
        mov dword[r10 + 4*rdi + 468], eax
        movsxd rax, dword[game_d+12]
        and dword[r10 + 4*rax + 468], 0
        movsxd rax, dword[game_d+12]
        and dword[r10 + 4*rax + 444], 0
        dec dword[game_d+12]
sst_LBB93_64:
        lea rdi, [4*r8 + 32]
        add rdi, r13
        mov r13d, dword[rbp - 44]
        test r13d, r13d
        je sst_LBB93_66
        mov eax, dword[rdi]
        cdq
        idiv r12d
        movsx eax, dl
        mov dl, 10
        idiv dl
        movsx edx, ah
        add dword[game_d+16], edx
        movsx eax, al
        add dword[game_d+20], eax
        add dword[game_d+24], ecx
        add dword[game_d+28], r9d
        add dword[game_d+828], esi
        add dword[game_d+840], ebx
        mov eax, dword[rbp - 48]
        add dword[game_d+836], eax
sst_LBB93_66:
        mov eax, dword[game_a+32]
        xor eax, r14d
        mov ecx, dword[game_a+36]
        xor ecx, r8d
        or ecx, eax
        sete al
        je sst_LBB93_69
        cmp dword[game_a+20], 68
        setne cl
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_damage+72]
        setb dl
        test cl, dl
        jne sst_LBB93_72
        cmp dword[game_a+180], 0
        jne sst_LBB93_72
sst_LBB93_69:
        lea rcx, [game_starch]
        add rcx, qword[rbp - 56]
        mov dword[rcx + 4*r8], 1
        mov dword[rdi], 1000
        cmp dword[game_d+4], 0
        setne cl
        or al, cl
        jne sst_LBB93_70
sst_LBB93_73:
        push 2
        pop rdi
        call game_skip
        test r13d, r13d
        jne sst_LBB93_75
        lea rdi, [sst_L_str_511]
        call game_prout
sst_LBB93_75:
        lea rdi, [sst_L_str_512]
        call game_proutn
        push 1
        pop rdi
        mov esi, r14d
        mov edx, r15d
        call game_cramlc
        lea rdi, [sst_L_str_513]
        call game_prout
        xor edi, edi
        jmp sst_LBB93_76
sst_LBB93_72:
        mov dword[rdi], 1000
        cmp dword[game_d+4], 0
        je sst_LBB93_73
sst_LBB93_70:
        cmp dword[game_a+100], 0
        je sst_LBB93_77
        push 7
        pop rdi
sst_LBB93_76:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_finish
sst_LBB93_77:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB93_35:
        add r13d, 10
        jmp sst_LBB93_37
sst_LBB93_11:
        mov r14d, r15d
        jmp sst_LBB93_19
sst_LBB93_27:
        mov r12d, ebx
        jmp sst_LBB93_37
sst_LBB93_36:
        push 10
        pop r13
        jmp sst_LBB93_37
        align 8
sst_LCPI94_0:
        dq 0x3f847ae147ae147b
sst_LCPI94_1:
        dq 0x3fb999999999999a
sst_LCPI94_2:
        dq 0x3ff0000000000000
sst_LCPI94_3:
        dq 0x4008000000000000
sst_LCPI94_4:
        dq 0x4000000000000000
sst_LCPI94_5:
        dq 0x3fc999999999999a
game_scom:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov eax, dword[game_d+24]
        add eax, dword[game_d+28]
        cvtsi2sd xmm0, eax
        movsd xmm1, qword[game_d+1072]
        movsd xmm2, qword[sst_LCPI94_0]
        addsd xmm2, xmm1
        movsd xmm3, qword[game_a+304]
        subsd xmm2, xmm3
        divsd xmm0, xmm2
        cvtsi2sd xmm2, dword[game_a+52]
        movsd xmm4, qword[sst_LCPI94_1]
        mulsd xmm4, xmm2
        addsd xmm2, qword[sst_LCPI94_2]
        mulsd xmm2, xmm4
        subsd xmm1, xmm3
        cmpltsd xmm0, xmm2
        cmpltsd xmm1, qword[sst_LCPI94_3]
        orpd xmm1, xmm0
        movq r14, xmm1
        cmp dword[game_a+176], 0
        jne sst_LBB94_4
        test r14b, 1
        je sst_LBB94_4
        mov qword[rbp - 48], rdi
        movq xmm1, qword[game_d+816]
        movq xmm0, qword[game_a+32]
        psubd xmm1, xmm0
        movdqa dqword[rbp - 80], xmm1
        cvtdq2pd xmm1, xmm1
        mulpd xmm1, xmm1
        movapd xmm0, xmm1
        unpckhpd xmm0, xmm1
        addsd xmm0, xmm1
        call sqrt
        ucomisd xmm0, qword[sst_LCPI94_4]
        mov r15d, dword[game_d+816]
        mov r12d, dword[game_d+820]
        jbe sst_LBB94_29
        mov r13d, r12d
        sub r13d, dword[game_a+36]
        mov ebx, dword[game_a+32]
        sub ebx, r15d
        jmp sst_LBB94_30
sst_LBB94_4:
        mov eax, dword[game_d+12]
        test eax, eax
        jle sst_LBB94_31
        mov qword[rbp - 56], r14
        mov qword[rbp - 48], rdi
        push 1
        pop rbx
        movsd xmm0, qword[game_d+816]
        movapd dqword[rbp - 80], xmm0
        lea r15, [game_d]
sst_LBB94_6:
        cmp ebx, eax
        jg sst_LBB94_8
        movsxd r14, ebx
        mov dword[rbp + 4*r14 - 112], ebx
        movd xmm0, dword[r15 + 4*r14 + 468]
        movd xmm1, dword[r15 + 4*r14 + 444]
        punpckldq xmm1, xmm0
        psubd xmm1, dqword[rbp - 80]
        cvtdq2pd xmm1, xmm1
        mulpd xmm1, xmm1
        movapd xmm0, xmm1
        unpckhpd xmm0, xmm1
        addsd xmm0, xmm1
        call sqrt
        movsd qword[rbp + 8*r14 - 160], xmm0
        inc ebx
        mov eax, dword[game_d+12]
        jmp sst_LBB94_6
sst_LBB94_8:
        cmp eax, 2
        jl sst_LBB94_14
        lea ecx, [rax - 1]
        xor r8d, r8d
        push 1
        pop rdx
        push 1
        pop rsi
        mov rdi, rdx
sst_LBB94_10:
        cmp rcx, rdi
        je sst_LBB94_13
        movsd xmm0, qword[rbp + 8*rdi - 160]
        movsd xmm1, qword[rbp + 8*rdi - 152]
        inc rdi
        ucomisd xmm0, xmm1
        jbe sst_LBB94_10
        movsd qword[rbp + 8*rdi - 168], xmm1
        movsd qword[rbp + 8*rdi - 160], xmm0
        movq xmm0, qword[rbp + 4*rdi - 116]
        pshufd xmm0, xmm0, 225
        movq qword[rbp + 4*rdi - 116], xmm0
        mov r8d, esi
        jmp sst_LBB94_10
sst_LBB94_13:
        mov rdi, rdx
        test r8d, r8d
        mov r8d, 0
        jne sst_LBB94_10
sst_LBB94_14:
        mov ecx, dword[game_a+32]
        mov edx, dword[game_a+36]
        mov esi, dword[game_a+216]
        mov edi, dword[game_a+220]
        push 1
        pop r12
        xor r9d, r9d
        mov r10d, dword[game_d+8]
        mov dword[rbp - 60], 0
        mov dword[rbp - 80], esi
sst_LBB94_15:
        cmp r12d, eax
        jg sst_LBB94_32
        movsxd r8, r12d
        movsxd r8, dword[rbp + 4*r8 - 112]
        mov r13d, dword[r15 + 4*r8 + 444]
        mov ebx, dword[r15 + 4*r8 + 468]
        cmp r13d, ecx
        jne sst_LBB94_18
        cmp ebx, edx
        je sst_LBB94_28
sst_LBB94_18:
        cmp r13d, esi
        jne sst_LBB94_20
        cmp ebx, edi
        je sst_LBB94_28
sst_LBB94_20:
        mov esi, edi
        movsxd r14, r13d
        movsxd r11, ebx
        imul r14, r14, 36
        add r14, r15
        cmp dword[r14 + 4*r11 + 32], 899
        jg sst_LBB94_27
        push 1
        pop r11
sst_LBB94_22:
        cmp r11d, r10d
        jg sst_LBB94_34
        movsxd r14, r11d
        cmp r13d, dword[r15 + 4*r14 + 356]
        jne sst_LBB94_25
        cmp r9d, 2
        setne dil
        cmp ebx, dword[r15 + 4*r14 + 400]
        sete r14b
        test r14b, dil
        jne sst_LBB94_26
sst_LBB94_25:
        inc r11d
        jmp sst_LBB94_22
sst_LBB94_26:
        push 2
        pop r9
        mov dword[rbp - 60], r8d
sst_LBB94_27:
        mov edi, esi
        mov esi, dword[rbp - 80]
sst_LBB94_28:
        inc r12d
        jmp sst_LBB94_15
sst_LBB94_29:
        movdqa xmm0, dqword[rbp - 80]
        movd r13d, xmm0
        pshufd xmm0, xmm0, 85
        movd ebx, xmm0
sst_LBB94_30:
        mov rdx, r14
        jmp sst_LBB94_35
sst_LBB94_31:
        mov rax, 5055640609639927018
        mov qword[game_future+48], rax
        jmp sst_LBB94_72
sst_LBB94_32:
        test r9d, r9d
        je sst_LBB94_72
        movsxd rax, dword[rbp - 60]
        mov r13d, dword[r15 + 4*rax + 444]
        mov ebx, dword[r15 + 4*rax + 468]
sst_LBB94_34:
        mov r15d, dword[game_d+816]
        sub r13d, r15d
        mov r12d, dword[game_d+820]
        sub ebx, r12d
        mov rdx, qword[rbp - 56]
sst_LBB94_35:
        and edx, 1
        test r13d, r13d
        sets al
        setg cl
        sub cl, al
        movsx eax, cl
        test ebx, ebx
        sets byte[rbp - 80]
        setg r14b
        add r15d, eax
        add r12d, eax
        mov edi, r15d
        mov esi, r12d
        mov qword[rbp - 56], rdx
        mov rcx, qword[rbp - 48]
        call game_checkdest
        test eax, eax
        je sst_LBB94_46
        test r13d, r13d
        je sst_LBB94_40
        test ebx, ebx
        je sst_LBB94_40
        mov esi, dword[game_d+820]
        mov edi, r15d
        mov rdx, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        call game_checkdest
        test eax, eax
        je sst_LBB94_46
        sub r14b, byte[rbp - 80]
        movsx esi, r14b
        add esi, dword[game_d+820]
        mov edi, dword[game_d+816]
        jmp sst_LBB94_45
sst_LBB94_40:
        test r13d, r13d
        mov rdx, qword[rbp - 56]
        je sst_LBB94_43
        mov esi, dword[game_d+820]
        inc esi
        mov edi, r15d
        mov rcx, qword[rbp - 48]
        call game_checkdest
        test eax, eax
        je sst_LBB94_46
        mov esi, dword[game_d+820]
        dec esi
        mov edi, r15d
        jmp sst_LBB94_45
sst_LBB94_43:
        mov edi, dword[game_d+816]
        inc edi
        mov esi, r12d
        mov rcx, qword[rbp - 48]
        call game_checkdest
        test eax, eax
        je sst_LBB94_46
        mov edi, dword[game_d+816]
        dec edi
        mov esi, r12d
sst_LBB94_45:
        mov rdx, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        call game_checkdest
sst_LBB94_46:
        mov eax, dword[game_d+12]
        test eax, eax
        je sst_LBB94_54
        mov ecx, dword[game_d+816]
        mov edx, dword[game_d+820]
        mov esi, dword[game_a+216]
        push 1
        pop rdi
        mov r8d, dword[game_a+220]
        lea r9, [game_d]
sst_LBB94_48:
        cmp edi, eax
        jg sst_LBB94_55
        movsxd r10, edi
        cmp dword[r9 + 4*r10 + 444], ecx
        jne sst_LBB94_53
        cmp dword[r9 + 4*r10 + 468], edx
        jne sst_LBB94_53
        cmp ecx, esi
        je sst_LBB94_53
        cmp edx, r8d
        jne sst_LBB94_62
sst_LBB94_53:
        inc edi
        jmp sst_LBB94_48
sst_LBB94_54:
        mov rax, 5055640609639927018
        mov qword[game_future+48], rax
sst_LBB94_55:
        call game_Rand
        ucomisd xmm0, qword[sst_LCPI94_5]
        ja sst_LBB94_72
        cmp dword[game_a+20], 68
        setne al
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_damage+72]
        setb cl
        test al, cl
        jne sst_LBB94_72
        cmp dword[game_a+180], 0
        jne sst_LBB94_72
        movsxd rax, dword[game_d+816]
        movsxd rcx, dword[game_d+820]
        imul rax, rax, 36
        lea rdx, [game_starch]
        add rdx, rax
        cmp dword[rdx + 4*rcx], 0
        jg sst_LBB94_72
        mov rbx, qword[rbp - 48]
        cmp dword[rbx], 0
        jne sst_LBB94_61
        push 1
        pop rdi
        call game_pause
sst_LBB94_61:
        mov dword[rbx], 1
        lea rdi, [sst_L_str_517]
        call game_prout
        lea rdi, [sst_L_str_518]
        call game_proutn
        mov esi, dword[game_d+816]
        mov edx, dword[game_d+820]
        push 1
        pop rdi
        call game_cramlc
        lea rdi, [sst_L_str_483]
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_prout
sst_LBB94_62:
        cmp dword[rbp - 56], 0
        jne sst_LBB94_72
        and dword[game_a+236], 0
        mov dword[game_a+172], 1
        movsd xmm0, qword[game_d+1072]
        addsd xmm0, qword[sst_LCPI94_2]
        movsd qword[rbp - 80], xmm0
        call game_Rand
        addsd xmm0, xmm0
        addsd xmm0, qword[rbp - 80]
        movsd qword[game_future+56], xmm0
        cmp dword[game_a+216], 0
        je sst_LBB94_65
        movsd xmm1, qword[game_future+40]
        subsd xmm1, qword[game_d+1072]
        addsd xmm0, xmm1
        movsd qword[game_future+56], xmm0
sst_LBB94_65:
        cmp dword[game_a+20], 68
        setne al
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_damage+72]
        setb cl
        test al, cl
        jne sst_LBB94_72
        cmp dword[game_a+180], 0
        jne sst_LBB94_72
        mov dword[game_a+236], 1
        mov rbx, qword[rbp - 48]
        cmp dword[rbx], 0
        jne sst_LBB94_69
        push 1
        pop rdi
        call game_pause
sst_LBB94_69:
        mov dword[rbx], 1
        lea rdi, [sst_L_str_480]
        call game_proutn
        mov esi, dword[game_d+816]
        mov edx, dword[game_d+820]
        push 1
        pop rbx
        mov edi, ebx
        call game_cramlc
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_514]
        call game_prout
        lea rdi, [sst_L_str_515]
        call game_proutn
        movsd xmm0, qword[game_future+56]
        xor edi, edi
        mov esi, ebx
        call game_cramf
        lea rdi, [sst_L_str_516]
        call game_prout
        movsd xmm0, qword[game_a+392]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB94_70
        jnp sst_LBB94_72
sst_LBB94_70:
        lea rdi, [sst_L_str_484]
        call game_prout
        call game_ja
        test eax, eax
        je sst_LBB94_72
        and qword[game_a+392], 0
        and qword[game_a+376], 0
sst_LBB94_72:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
sst_LCPI95_0:
        dq 0x3ff0000000000000
game_waiting:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        and dword[game_a+84], 0
        lea rbx, [sst_L_str_495]
sst_LBB95_1:
        call game_scan
        test eax, eax
        jne sst_LBB95_3
        mov rdi, rbx
        call game_proutn
        jmp sst_LBB95_1
sst_LBB95_3:
        and dword[game_linecount], 0
        lea rcx, [game_line]
        mov qword[game_linep], rcx
        mov byte[game_line], 0
        cmp eax, 2
        jne sst_LBB95_23
        movsd xmm1, qword[game_aaitem]
        xorpd xmm0, xmm0
        ucomisd xmm0, xmm1
        jae sst_LBB95_22
        ucomisd xmm1, qword[game_d+1088]
        jae sst_LBB95_7
        cmp dword[game_a+144], 0
        je sst_LBB95_8
sst_LBB95_7:
        lea rdi, [sst_L_str_496]
        movsd qword[rbp - 16], xmm1
        call game_prout
        call game_ja
        movsd xmm1, qword[rbp - 16]
        test eax, eax
        je sst_LBB95_22
sst_LBB95_8:
        mov rax, 4607182418800017408
        mov qword[game_a+392], rax
        xorpd xmm2, xmm2
        lea rbx, [game_d]
sst_LBB95_9:
        ucomisd xmm2, xmm1
        jae sst_LBB95_10
        movsd xmm0, qword[game_a+392]
        ucomisd xmm0, xmm2
        jne sst_LBB95_13
        jnp sst_LBB95_11
sst_LBB95_13:
        movsd qword[game_a+376], xmm1
        cmp dword[game_a+144], 0
        movsd qword[rbp - 24], xmm1
        movsd qword[rbp - 16], xmm1
        je sst_LBB95_17
        call game_Rand
        movsd xmm1, qword[rbp - 16]
        addsd xmm0, qword[sst_LCPI95_0]
        ucomisd xmm1, xmm0
        minsd xmm0, xmm1
        movsd qword[rbp - 24], xmm0
        movsd qword[game_a+376], xmm0
        jbe sst_LBB95_16
        xor edi, edi
        call game_attack
sst_LBB95_16:
        cmp dword[game_a+144], 0
        jne sst_LBB95_18
sst_LBB95_17:
        call game_movetho
sst_LBB95_18:
        cmp dword[game_a+100], 0
        jne sst_LBB95_22
        call game_events
        xorpd xmm2, xmm2
        movsd xmm1, qword[rbp - 16]
        mov dword[game_a+84], 1
        cmp dword[game_a+100], 0
        jne sst_LBB95_22
        subsd xmm1, qword[rbp - 24]
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rax, rax, 36
        add rax, rbx
        cmp dword[rax + 4*rcx + 32], 1000
        jne sst_LBB95_9
        and qword[game_a+392], 0
        and qword[game_a+376], 0
sst_LBB95_22:
        add rsp, 24
        pop rbx
        pop rbp
        ret
sst_LBB95_23:
        add rsp, 24
        pop rbx
        pop rbp
        jmp game_huh
sst_LBB95_10:
        and qword[game_a+392], 0
sst_LBB95_11:
        movsd xmm0, qword[game_d+1088]
        push 2
        pop rsi
        xor edi, edi
        call game_cramf
        lea rdi, [sst_L_str_497]
        add rsp, 24
        pop rbx
        pop rbp
        jmp game_prout
        align 8
sst_LCPI96_0:
        dq 0x3ff3ae147ae147ae
sst_LCPI96_1:
        dq 0x3ff8000000000000
sst_LCPI96_2:
        dq 0x3fe0000000000000
sst_LCPI96_3:
        dq 0x407f400000000000
sst_LCPI96_4:
        dq 0x4059000000000000
sst_LCPI96_5:
        dq 0x408f400000000000
sst_LCPI96_6:
        dq 0xc0a3880000000000
sst_LCPI96_7:
        dq 0xbfc999999999999a
sst_LCPI96_8:
        dq 0x4072c00000000000
sst_LCPI96_9:
        dq 0xc049000000000000
sst_LCPI96_10:
        dq 0x3ff0000000000000
sst_LCPI96_11:
        dq 0x4000000000000000
sst_LCPI96_12:
        dq 0x4069000000000000
sst_LCPI96_13:
        dq 0x4062c00000000000
sst_LCPI96_14:
        dq 0xc014000000000000
game_movebaddy:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov r8d, ecx
        mov dword[rbp - 60], edx
        mov dword[rbp - 48], esi
        mov dword[rbp - 52], edi
        mov eax, dword[game_a+148]
        add eax, dword[game_a+68]
        cmp dword[game_a+52], 4
        jl sst_LBB96_2
        add eax, eax
        cvtsi2sd xmm0, eax
        cvtsi2sd xmm1, dword[game_a+64]
        mulsd xmm1, qword[sst_LCPI96_0]
        cvtsi2sd xmm2, dword[game_a+156]
        addsd xmm1, xmm0
        mulsd xmm2, qword[sst_LCPI96_1]
        addsd xmm2, xmm1
        mulsd xmm2, qword[sst_LCPI96_2]
        cvttsd2si eax, xmm2
sst_LBB96_2:
        movsxd rdx, dword[rbp - 60]
        lea rcx, [game_kdist]
        movsd xmm0, qword[rcx + 8*rdx]
        movsd qword[rbp - 120], xmm0
        lea rcx, [game_kpower]
        mov qword[rbp - 160], rdx
        movsd xmm1, qword[rcx + 8*rdx]
        cmp r8d, 83
        mov dword[rbp - 44], r8d
        jne sst_LBB96_3
        push -10
        pop r10
        push 1
        pop rcx
        mov dword[rbp - 56], ecx
        movsd xmm0, qword[sst_LCPI96_3]
        ucomisd xmm0, xmm1
        jae sst_LBB96_27
        cmp dword[game_a+20], 68
        movsd xmm0, qword[game_damage+32]
        jne sst_LBB96_7
        xorpd xmm2, xmm2
        ucomisd xmm0, xmm2
        jne sst_LBB96_7
        jp sst_LBB96_7
        jmp sst_LBB96_27
sst_LBB96_3:
        movsd xmm0, qword[game_damage+32]
sst_LBB96_7:
        cvtsi2sd xmm2, dword[game_a+144]
        mulsd xmm2, qword[sst_LCPI96_4]
        addsd xmm1, xmm2
        imul eax, eax, 400
        add eax, -400
        cvtsi2sd xmm2, eax
        addsd xmm2, xmm1
        movsd xmm3, qword[sst_LCPI96_5]
        addsd xmm3, xmm2
        xorpd xmm1, xmm1
        movsd xmm5, qword[game_a+328]
        cmpeqsd xmm5, xmm1
        movapd xmm4, xmm5
        andnpd xmm4, xmm2
        andpd xmm5, xmm3
        orpd xmm5, xmm4
        movsd xmm2, qword[game_damage+24]
        ucomisd xmm2, xmm1
        jne sst_LBB96_8
        jnp sst_LBB96_9
sst_LBB96_8:
        ucomisd xmm0, xmm1
        jne sst_LBB96_15
        jnp sst_LBB96_9
sst_LBB96_15:
        addsd xmm5, qword[sst_LCPI96_5]
        jmp sst_LBB96_16
sst_LBB96_9:
        ucomisd xmm2, xmm1
        jne sst_LBB96_10
        jnp sst_LBB96_11
sst_LBB96_10:
        addsd xmm5, qword[sst_LCPI96_8]
        jmp sst_LBB96_12
sst_LBB96_11:
        movsd xmm1, qword[game_a+312]
        addsd xmm1, qword[sst_LCPI96_6]
        mulsd xmm1, qword[sst_LCPI96_7]
        addsd xmm5, xmm1
sst_LBB96_12:
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB96_13
        jnp sst_LBB96_14
sst_LBB96_13:
        addsd xmm5, qword[sst_LCPI96_8]
        jmp sst_LBB96_16
sst_LBB96_14:
        cvtsi2sd xmm0, dword[game_a+24]
        mulsd xmm0, qword[sst_LCPI96_9]
        addsd xmm5, xmm0
sst_LBB96_16:
        movsd xmm0, qword[sst_LCPI96_5]
        ucomisd xmm0, xmm5
        setae cl
        mov eax, dword[game_a+20]
        cmp eax, 68
        setne dl
        and dl, cl
        cmp dl, 1
        jne sst_LBB96_18
        movapd dqword[rbp - 112], xmm5
        call game_Rand
        mov r8d, dword[rbp - 44]
        mulsd xmm0, qword[sst_LCPI96_12]
        movapd xmm1, dqword[rbp - 112]
        addsd xmm1, xmm0
        divsd xmm1, qword[sst_LCPI96_13]
        addsd xmm1, qword[sst_LCPI96_14]
        cvttsd2si r10d, xmm1
        jmp sst_LBB96_24
sst_LBB96_18:
        ucomisd xmm5, qword[sst_LCPI96_5]
        jbe sst_LBB96_19
        call game_Rand
        mulsd xmm0, xmm0
        movsd xmm1, qword[sst_LCPI96_10]
        movapd xmm2, xmm1
        subsd xmm2, xmm0
        mulsd xmm2, qword[rbp - 120]
        addsd xmm2, xmm1
        cvttsd2si r10d, xmm2
        mov eax, dword[game_a+20]
        jmp sst_LBB96_21
sst_LBB96_19:
        xor r10d, r10d
sst_LBB96_21:
        cmp eax, 68
        jne sst_LBB96_23
        cvtsi2sd xmm0, dword[game_a+52]
        movsd qword[rbp - 112], xmm0
        mov ebx, r10d
        call game_Rand
        mulsd xmm0, xmm0
        movsd xmm1, qword[sst_LCPI96_11]
        subsd xmm1, xmm0
        cvtsi2sd xmm0, ebx
        mulsd xmm1, qword[rbp - 112]
        subsd xmm0, xmm1
        cvttsd2si r10d, xmm0
sst_LBB96_23:
        mov r8d, dword[rbp - 44]
sst_LBB96_24:
        test r10d, r10d
        je sst_LBB96_53
        mov ecx, r10d
        neg ecx
        cmovs ecx, r10d
        mov eax, dword[game_a+52]
        mov dword[rbp - 56], 0
        cmp ecx, eax
        jle sst_LBB96_27
        mov ecx, eax
        neg ecx
        test r10d, r10d
        cmovns ecx, eax
        mov r10d, ecx
sst_LBB96_27:
        movsd xmm0, qword[sst_LCPI96_2]
        addsd xmm0, qword[rbp - 120]
        cvttsd2si eax, xmm0
        mov ecx, r10d
        neg ecx
        cmovs ecx, r10d
        cmp ecx, eax
        cmovl eax, ecx
        test r10d, r10d
        cmovle eax, ecx
        push 1
        pop rcx
        cmp eax, 2
        mov dword[rbp - 76], ecx
        cmovl eax, ecx
        cmp eax, 10
        push 10
        pop r11
        cmovl r11d, eax
        mov ebx, dword[game_a+40]
        mov r9d, dword[rbp - 52]
        sub ebx, r9d
        mov r14d, dword[game_a+44]
        mov r12d, dword[rbp - 48]
        sub r14d, r12d
        mov eax, ebx
        neg eax
        cmovs eax, ebx
        cdqe
        lea rcx, [rax + rax]
        mov edx, r14d
        neg edx
        cmovs edx, r14d
        movsxd rdx, edx
        xor esi, esi
        cmp rcx, rdx
        cmovl ebx, esi
        add rdx, rdx
        cmp rdx, rax
        cmovl r14d, esi
        mov ecx, ebx
        imul ecx, r10d
        xor eax, eax
        test ecx, ecx
        sets al
        sar ecx, 31
        or ecx, 1
        test ebx, ebx
        cmove ecx, ebx
        mov qword[rbp - 128], rcx
        mov r15d, r14d
        imul r15d, r10d
        xor ecx, ecx
        test r15d, r15d
        sets cl
        sar r15d, 31
        or r15d, 1
        test r14d, r14d
        mov dword[rbp - 84], r14d
        cmove r15d, r14d
        movsxd rdx, r9d
        movsxd rsi, r12d
        imul rdx, rdx, 11
        lea r14, [game_quad]
        add rdx, r14
        mov byte[rsi + rdx], 46
        mov edx, ebx
        lea eax, [2*rax - 1]
        mov dword[rbp - 144], eax
        lea eax, [2*rcx - 1]
        mov dword[rbp - 140], eax
        inc r11d
        mov dword[rbp - 148], r11d
        mov edi, r9d
        mov r9, r15
        mov r14d, r12d
        mov dword[rbp - 92], r10d
        mov dword[rbp - 88], ebx
        mov qword[rbp - 168], r15
sst_LBB96_28:
        mov esi, r14d
        mov eax, edi
        mov qword[rbp - 72], rax
        mov eax, dword[rbp - 148]
        cmp dword[rbp - 76], eax
        mov qword[rbp - 136], rsi
        je sst_LBB96_49
        mov rax, qword[rbp - 72]
        mov rdi, qword[rbp - 128]
        lea ecx, [rax + rdi]
        lea r14d, [rsi + r9]
        xor r15d, r15d
        mov r11d, dword[rbp - 144]
        mov r13d, dword[rbp - 140]
sst_LBB96_30:
        mov qword[rbp - 112], rcx
        cmp dword[rbp - 84], 0
        sete al
        lea r12d, [rcx - 11]
        mov ecx, dword[rbp - 112]
        mov dword[rbp - 80], r11d
        cmp r11d, edi
        sete r11b
        or r11b, al
        imul rbx, rcx, 11
        mov rdi, qword[rbp - 112]
        lea rax, [game_quad]
        add rbx, rax
sst_LBB96_31:
        cmp r15d, 19
        ja sst_LBB96_48
        cmp r12d, -11
        jbe sst_LBB96_33
        lea eax, [r14 - 11]
        cmp eax, -11
        ja sst_LBB96_44
        test r10d, r10d
        jns sst_LBB96_41
        mov esi, r14d
        mov edx, r8d
        mov ecx, dword[rbp - 60]
        mov r8d, dword[rbp - 56]
        mov r14d, r11d
        call game_tryexit
        mov r11d, r14d
        mov rdi, qword[rbp - 112]
        mov r9, qword[rbp - 168]
        mov edx, dword[rbp - 88]
        mov rsi, qword[rbp - 136]
        mov r10d, dword[rbp - 92]
        mov r8d, dword[rbp - 44]
        test eax, eax
        jne sst_LBB96_53
        jmp sst_LBB96_41
sst_LBB96_44:
        mov eax, r14d
        movsx eax, byte[rax + rbx]
        cmp eax, 46
        je sst_LBB96_48
        cmp dword[game_a+28], eax
        jne sst_LBB96_47
        mov eax, r8d
        or eax, 16
        cmp eax, 83
        je sst_LBB96_54
sst_LBB96_47:
        test r11b, r11b
        je sst_LBB96_37
sst_LBB96_41:
        test edx, edx
        je sst_LBB96_49
        cmp r13d, r9d
        je sst_LBB96_49
        mov eax, r13d
        neg eax
        add r13d, esi
        inc r15d
        mov r14d, r13d
        mov r13d, eax
        jmp sst_LBB96_31
sst_LBB96_33:
        test r10d, r10d
        jns sst_LBB96_35
        mov esi, r14d
        mov edx, r8d
        mov ecx, dword[rbp - 60]
        mov r8d, dword[rbp - 56]
        call game_tryexit
        mov r9, qword[rbp - 168]
        mov edx, dword[rbp - 88]
        mov rsi, qword[rbp - 136]
        mov r10d, dword[rbp - 92]
        mov r8d, dword[rbp - 44]
        test eax, eax
        jne sst_LBB96_53
sst_LBB96_35:
        mov eax, dword[rbp - 80]
        cmp eax, dword[rbp - 128]
        je sst_LBB96_49
        cmp dword[rbp - 84], 0
        je sst_LBB96_49
sst_LBB96_37:
        mov ecx, dword[rbp - 80]
        mov eax, ecx
        neg eax
        add ecx, dword[rbp - 72]
        inc r15d
        mov r11d, eax
        mov rdi, qword[rbp - 128]
        jmp sst_LBB96_30
sst_LBB96_48:
        inc dword[rbp - 76]
        cmp r15d, 20
        jb sst_LBB96_28
sst_LBB96_49:
        movsxd rax, dword[rbp - 72]
        movsxd rcx, esi
        imul rdx, rax, 11
        lea rdi, [game_quad]
        add rdi, rdx
        mov byte[rcx + rdi], r8b
        cmp eax, dword[rbp - 52]
        jne sst_LBB96_51
        cmp esi, dword[rbp - 48]
        je sst_LBB96_53
sst_LBB96_51:
        lea rax, [game_kx]
        mov r14, qword[rbp - 160]
        mov rcx, qword[rbp - 72]
        mov dword[rax + 4*r14], ecx
        mov eax, dword[game_a+40]
        sub eax, ecx
        cvtsi2sd xmm1, eax
        lea rax, [game_ky]
        mov dword[rax + 4*r14], esi
        mulsd xmm1, xmm1
        mov eax, dword[game_a+44]
        sub eax, esi
        cvtsi2sd xmm0, eax
        mulsd xmm0, xmm0
        addsd xmm0, xmm1
        call sqrt
        mov rcx, qword[rbp - 136]
        mov ebx, dword[rbp - 44]
        lea rax, [game_kavgd]
        movsd qword[rax + 8*r14], xmm0
        lea rax, [game_kdist]
        movsd qword[rax + 8*r14], xmm0
        movsd xmm0, qword[game_damage+8]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB96_52
        jnp sst_LBB96_55
sst_LBB96_52:
        cmp dword[game_a+20], 68
        je sst_LBB96_55
sst_LBB96_53:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB96_54:
        push 1
        pop rdi
        mov esi, r8d
        mov edx, dword[rbp - 52]
        mov ecx, dword[rbp - 48]
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_ram
sst_LBB96_55:
        lea rdi, [sst_L_str_36]
        mov r14, rcx
        call game_proutn
        mov edi, ebx
        call game_cramen
        mov rax, qword[rbp - 160]
        lea rcx, [game_kdist]
        movsd xmm0, qword[rbp - 120]
        ucomisd xmm0, qword[rcx + 8*rax]
        lea rax, [sst_L_str_923]
        lea rdi, [sst_L_str_924]
        cmova rdi, rax
        call game_proutn
        push 2
        pop rdi
        mov rsi, qword[rbp - 72]
        mov edx, r14d
        call game_cramlc
        push 1
        pop rdi
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_skip
game_checkdest:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rcx
        push 1
        pop r14
        cmp edi, dword[game_a+32]
        jne sst_LBB97_3
        test edi, edi
        jle sst_LBB97_29
        cmp esi, dword[game_a+36]
        jne sst_LBB97_4
        jmp sst_LBB97_29
sst_LBB97_3:
        test edi, edi
        jle sst_LBB97_29
sst_LBB97_4:
        cmp edi, 9
        setae al
        lea ecx, [rsi - 9]
        cmp ecx, -8
        setb cl
        or cl, al
        jne sst_LBB97_29
        mov ecx, edi
        mov eax, esi
        imul rcx, rcx, 36
        lea r15, [game_d]
        add rcx, r15
        cmp dword[rcx + 4*rax + 32], 899
        jle sst_LBB97_6
sst_LBB97_29:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB97_6:
        test edx, edx
        je sst_LBB97_12
        mov edx, dword[game_d+12]
        mov r8d, r14d
sst_LBB97_8:
        cmp r8d, edx
        jg sst_LBB97_12
        movsxd r9, r8d
        cmp dword[r15 + 4*r9 + 444], edi
        jne sst_LBB97_11
        cmp dword[r15 + 4*r9 + 468], esi
        je sst_LBB97_29
sst_LBB97_11:
        inc r8d
        jmp sst_LBB97_8
sst_LBB97_12:
        lea rax, [rcx + 4*rax]
        add rax, 32
        movsxd rcx, dword[game_d+816]
        movsxd rdx, dword[game_d+820]
        imul rcx, rcx, 36
        add rcx, r15
        add dword[rcx + 4*rdx + 32], -100
        mov dword[game_d+816], edi
        mov dword[game_d+820], esi
        add dword[rax], 100
        cmp dword[game_a+176], 0
        je sst_LBB97_19
        and qword[game_a+172], 0
        and dword[game_a+148], 0
        and dword[game_a+164], 0
        mov rax, 5055640609639927018
        mov qword[game_future+56], rax
        movsxd rax, dword[game_a+144]
        push 1
        pop r8
        lea rdx, [game_kx]
        lea rcx, [game_ky]
        lea rdi, [game_quad]
sst_LBB97_14:
        movsxd rsi, r8d
        movsxd r9, dword[rdx + 4*rsi]
        cmp r8d, eax
        jg sst_LBB97_15
        movsxd r10, dword[rcx + 4*rsi]
        imul r11, r9, 11
        add r11, rdi
        cmp byte[r10 + r11], 83
        je sst_LBB97_16
        inc r8d
        jmp sst_LBB97_14
sst_LBB97_15:
        movsxd r10, dword[rcx + 4*rsi]
sst_LBB97_16:
        imul r8, r9, 11
        add rdi, r8
        mov byte[r10 + rdi], 46
        mov edi, dword[rdx + 4*rax]
        mov dword[rdx + 4*rsi], edi
        mov edx, dword[rcx + 4*rax]
        mov dword[rcx + 4*rsi], edx
        lea rcx, [game_kdist]
        movsd xmm0, qword[rcx + 8*rax]
        movsd qword[rcx + 8*rsi], xmm0
        lea rcx, [game_kavgd]
        movsd xmm0, qword[rcx + 8*rax]
        movsd qword[rcx + 8*rsi], xmm0
        lea rcx, [game_kpower]
        movsd xmm0, qword[rcx + 8*rax]
        movsd qword[rcx + 8*rsi], xmm0
        dec dword[game_a+64]
        dec eax
        mov dword[game_a+144], eax
        cmp dword[game_a+20], 68
        je sst_LBB97_18
        call game_newcnd
sst_LBB97_18:
        call game_sortkl
sst_LBB97_19:
        mov eax, dword[game_a+140]
        mov ecx, dword[game_d+816]
        push 1
        pop rdx
        mov esi, dword[game_d+820]
        xor r14d, r14d
sst_LBB97_20:
        cmp edx, eax
        jg sst_LBB97_29
        movsxd rdi, edx
        imul rdi, rdi, 20
        cmp dword[rdi + r15 + 844], ecx
        jne sst_LBB97_32
        add rdi, r15
        add rdi, 844
        cmp dword[rdi + 4], esi
        jne sst_LBB97_32
        cmp dword[rdi + 12], 1
        je sst_LBB97_24
sst_LBB97_32:
        inc edx
        jmp sst_LBB97_20
sst_LBB97_24:
        mov eax, dword[game_nulplanet+16]
        mov dword[rdi + 16], eax
        movupd xmm0, dqword[game_nulplanet]
        movupd dqword[rdi], xmm0
        movsxd rax, dword[game_d+816]
        movsxd rcx, dword[game_d+820]
        imul rax, rax, 36
        add r15, rax
        dec dword[r15 + 4*rcx + 492]
        cmp dword[game_a+20], 68
        setne al
        xorpd xmm0, xmm0
        ucomisd xmm0, qword[game_damage+72]
        setb cl
        test al, cl
        jne sst_LBB97_29
        cmp dword[game_a+180], 0
        jne sst_LBB97_29
        cmp dword[rbx], 0
        jne sst_LBB97_28
        push 1
        pop rdi
        call game_pause
sst_LBB97_28:
        mov dword[rbx], 1
        lea rdi, [sst_L_str_517]
        call game_prout
        lea rdi, [sst_L_str_927]
        call game_proutn
        mov esi, dword[game_d+816]
        mov edx, dword[game_d+820]
        push 1
        pop rdi
        call game_cramlc
        lea rdi, [sst_L_str_928]
        call game_prout
        lea rdi, [sst_L_str_929]
        call game_prout
        jmp sst_LBB97_29
game_preport:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 1
        pop r14
        mov edi, r14d
        call game_skip
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        lea rdi, [sst_L_str_520]
        call game_prout
        mov edi, r14d
        call game_skip
        xor eax, eax
        lea r12, [game_d]
        lea r13, [sst_L_str_523]
        mov ebx, r14d
sst_LBB98_1:
        cmp ebx, dword[game_a+140]
        jg sst_LBB98_8
        movsxd rcx, ebx
        imul rcx, rcx, 20
        cmp dword[rcx + r12 + 860], 0
        je sst_LBB98_7
        lea r15, [rcx + r12]
        add r15, 844
        mov esi, dword[r15]
        mov edx, dword[r15 + 4]
        mov edi, r14d
        call game_cramlc
        lea rdi, [sst_L_str_521]
        call game_proutn
        movsxd rax, dword[r15 + 8]
        lea rcx, [game_classes]
        lea rdi, [rcx + 2*rax]
        call game_proutn
        lea rdi, [sst_L_str_273]
        call game_proutn
        cmp dword[r15 + 12], 0
        jne sst_LBB98_5
        lea rdi, [sst_L_str_522]
        call game_proutn
sst_LBB98_5:
        mov rdi, r13
        call game_prout
        cmp dword[r15 + 16], 2
        mov eax, r14d
        jne sst_LBB98_7
        lea rdi, [sst_L_str_524]
        call game_prout
        mov eax, r14d
sst_LBB98_7:
        inc ebx
        jmp sst_LBB98_1
sst_LBB98_8:
        test eax, eax
        je sst_LBB98_10
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_LBB98_10:
        lea rdi, [sst_L_str_525]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_prout
        align 8
sst_LCPI99_0:
        dq 0x3f9eb851eb851eb8
sst_LCPI99_1:
        dq 0x3f947ae147ae147b
sst_LCPI99_2:
        dq 0x40bc200000000000
sst_LCPI99_3:
        dq 0x4095e00000000000
game_orbit:
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        call game_skip
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        and dword[game_a+84], 0
        mov byte[game_line], 0
        xor eax, eax
        cmp dword[game_a+124], eax
        je sst_LBB99_3
        lea rdi, [sst_L_str_526]
        jmp sst_LBB99_2
sst_LBB99_3:
        movsd xmm1, qword[game_damage+48]
        xorpd xmm0, xmm0
        ucomisd xmm1, xmm0
        jne sst_LBB99_4
        jnp sst_LBB99_6
sst_LBB99_4:
        movsd xmm1, qword[game_damage+56]
        ucomisd xmm1, xmm0
        jne sst_LBB99_5
        jnp sst_LBB99_6
sst_LBB99_5:
        lea rdi, [sst_L_str_527]
        jmp sst_LBB99_2
sst_LBB99_6:
        mov eax, dword[game_a+116]
        test eax, eax
        je sst_LBB99_9
        mov ecx, dword[game_a+40]
        sub ecx, eax
        mov eax, ecx
        neg eax
        cmovs eax, ecx
        cmp eax, 1
        jg sst_LBB99_9
        mov eax, dword[game_a+44]
        sub eax, dword[game_a+120]
        mov ecx, eax
        neg ecx
        cmovs ecx, eax
        cmp ecx, 2
        jl sst_LBB99_10
sst_LBB99_9:
        call game_crmshp
        lea rdi, [sst_L_str_528]
sst_LBB99_2:
        pop rbp
        jmp game_prout
sst_LBB99_10:
        call game_Rand
        mulsd xmm0, qword[sst_LCPI99_0]
        addsd xmm0, qword[sst_LCPI99_1]
        movsd qword[game_a+376], xmm0
        lea rdi, [sst_L_str_529]
        call game_prout
        call game_newcnd
        call game_consumeTime
        test eax, eax
        jne sst_LBB99_12
        lea rdi, [sst_L_str_530]
        call game_proutn
        call game_Rand
        mulsd xmm0, qword[sst_LCPI99_2]
        addsd xmm0, qword[sst_LCPI99_3]
        cvttsd2si eax, xmm0
        mov dword[game_height], eax
        cvttpd2dq xmm0, xmm0
        cvtdq2pd xmm0, xmm0
        push 2
        pop rsi
        xor edi, edi
        call game_cramf
        lea rdi, [sst_L_str_531]
        call game_prout
        mov dword[game_a+124], 1
sst_LBB99_12:
        pop rbp
        ret
game_consumeTime:
        push rbp
        mov rbp, rsp
        call game_events
        cmp dword[game_a+100], 0
        je sst_LBB100_2
        push 1
        pop rax
        jmp sst_LBB100_3
sst_LBB100_2:
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rax, rax, 36
        lea rdx, [game_d]
        add rdx, rax
        cmp dword[rdx + 4*rcx + 32], 1000
        sete al
        cmp dword[game_a+96], 0
        setne cl
        or cl, al
        movzx eax, cl
sst_LBB100_3:
        pop rbp
        ret
game_sensor:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rdi
        call game_skip
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        movsd xmm0, qword[game_damage+8]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB101_1
        jnp sst_LBB101_3
sst_LBB101_1:
        lea rdi, [sst_L_str_532]
sst_LBB101_2:
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_prout
sst_LBB101_3:
        cmp dword[game_a+116], 0
        je sst_LBB101_4
        lea rdi, [sst_L_str_534]
        call game_proutn
        mov esi, dword[game_a+32]
        mov edx, dword[game_a+36]
        push 1
        pop rbx
        mov edi, ebx
        call game_cramlc
        lea rdi, [sst_L_str_535]
        call game_prout
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_536]
        call game_proutn
        mov esi, dword[game_a+116]
        mov edx, dword[game_a+120]
        push 2
        pop rdi
        call game_cramlc
        lea rdi, [sst_L_str_537]
        call game_proutn
        movsxd rax, dword[game_a+132]
        imul rax, rax, 20
        lea rbx, [game_d]
        movsxd rax, dword[rax + rbx + 852]
        lea rcx, [game_classes]
        lea rdi, [rcx + 2*rax]
        call game_proutn
        lea rdi, [sst_L_str_116]
        call game_prout
        movsxd rax, dword[game_a+132]
        imul rax, rax, 20
        cmp dword[rax + rbx + 860], 2
        jne sst_LBB101_7
        lea rdi, [sst_L_str_538]
        call game_prout
sst_LBB101_7:
        lea rdi, [sst_L_str_539]
        call game_proutn
        movsxd rax, dword[game_a+132]
        imul rax, rax, 20
        cmp dword[rax + rbx + 856], 0
        jne sst_LBB101_9
        lea rdi, [sst_L_str_540]
        call game_proutn
sst_LBB101_9:
        lea rdi, [sst_L_str_541]
        call game_prout
        movsxd rax, dword[game_a+132]
        imul rax, rax, 20
        cmp dword[rax + rbx + 860], 0
        jne sst_LBB101_11
        mov dword[rax + rbx + 860], 1
sst_LBB101_11:
        add rsp, 8
        pop rbx
        pop rbp
        ret
sst_LBB101_4:
        lea rdi, [sst_L_str_533]
        jmp sst_LBB101_2
        align 8
sst_LCPI102_0:
        dq 0x3fef5c28f5c28f5c
game_beam:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        and dword[game_linecount], 0
        lea r14, [game_line]
        mov qword[game_linep], r14
        mov byte[game_line], 0
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        movsd xmm0, qword[game_damage+96]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB102_1
        jnp sst_LBB102_6
sst_LBB102_1:
        lea rdi, [sst_L_str_542]
        call game_prout
        movsd xmm0, qword[game_damage+80]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB102_30
        jp sst_LBB102_30
        movsxd rax, dword[game_a+132]
        imul rax, rax, 20
        lea rcx, [game_d]
        cmp dword[rax + rcx + 860], 2
        je sst_LBB102_4
        cmp dword[game_a+168], 1
        jne sst_LBB102_30
sst_LBB102_4:
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_543]
        call game_prout
        call game_ja
        test eax, eax
        je sst_LBB102_30
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp game_shuttle
sst_LBB102_6:
        cmp dword[game_a+124], 0
        je sst_LBB102_7
        movsd xmm0, qword[game_a+328]
        ucomisd xmm0, xmm1
        jne sst_LBB102_9
        jnp sst_LBB102_11
sst_LBB102_9:
        lea rdi, [sst_L_str_545]
        jmp sst_LBB102_10
sst_LBB102_7:
        call game_crmshp
        lea rdi, [sst_L_str_544]
sst_LBB102_10:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp game_prout
sst_LBB102_11:
        movsxd rax, dword[game_a+132]
        imul rax, rax, 20
        lea r15, [game_d]
        mov ecx, dword[rax + r15 + 860]
        test ecx, ecx
        je sst_LBB102_12
        cmp dword[game_a+128], 1
        jne sst_LBB102_19
        cmp ecx, 2
        jne sst_LBB102_18
        lea rdi, [sst_L_str_549]
        call game_proutn
        call game_ja
        test eax, eax
        jne sst_LBB102_16
        lea rdi, [sst_L_str_550]
        call game_prout
sst_LBB102_18:
        push 2
        pop rbx
        lea rdi, [sst_L_str_551]
        call game_prout
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_552]
        call game_prout
        lea rdi, [sst_L_str_553]
        call game_proutn
        lea r14, [sst_L_str_554]
        jmp sst_LBB102_22
sst_LBB102_12:
        lea rdi, [sst_L_str_546]
        call game_prout
        lea rdi, [sst_L_str_547]
        call game_prout
        lea rdi, [sst_L_str_548]
        jmp sst_LBB102_10
sst_LBB102_19:
        add rax, r15
        add rax, 844
        cmp dword[rax + 12], 0
        jne sst_LBB102_21
        lea rdi, [sst_L_str_555]
        call game_prout
        lea rdi, [sst_L_str_556]
        call game_prout
        lea rdi, [sst_L_str_557]
        call game_proutn
        call game_ja
        test eax, eax
        je sst_LBB102_16
sst_LBB102_21:
        lea rdi, [sst_L_str_558]
        call game_prout
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_559]
        call game_prout
        lea r14, [sst_L_str_560]
sst_LBB102_22:
        mov edi, ebx
        call game_skip
        mov rdi, r14
        call game_prout
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_561]
        call game_proutn
        push 2
        pop rdi
        call game_skip
        call game_Rand
        ucomisd xmm0, qword[sst_LCPI102_0]
        jbe sst_LBB102_23
        lea rdi, [sst_L_str_562]
        call game_proutn
        push 2
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_563]
        call game_prout
        push 12
        pop rdi
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp game_finish
sst_LBB102_23:
        lea rdi, [sst_L_str_564]
        call game_proutn
        push 2
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_565]
        call game_prout
        mov ecx, dword[game_a+128]
        mov eax, ecx
        neg eax
        mov dword[game_a+128], eax
        cmp ecx, -1
        jne sst_LBB102_26
        movsxd rax, dword[game_a+132]
        imul rax, rax, 20
        cmp dword[rax + r15 + 860], 2
        mov eax, ebx
        jne sst_LBB102_26
        lea rdi, [sst_L_str_566]
        call game_prout
        mov eax, dword[game_a+128]
sst_LBB102_26:
        cmp eax, 1
        je sst_LBB102_29
        cmp dword[game_a+136], 1
        jne sst_LBB102_29
        mov dword[game_a+204], 1
        mov rax, 4587366580439587226
        mov qword[game_a+416], rax
sst_LBB102_29:
        and dword[game_a+136], 0
        jmp sst_LBB102_30
sst_LBB102_16:
        and dword[game_linecount], 0
        mov qword[game_linep], r14
        mov byte[game_line], 0
sst_LBB102_30:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 8
sst_LCPI103_0:
        dq 0x3eff75104d551d69
sst_LCPI103_1:
        dq 0x3fe999999999999a
sst_LCPI103_2:
        dq 0x4059000000000000
sst_LCPI103_3:
        dq 0xbff0000000000000
game_shuttle:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        and dword[game_a+84], 0
        movsd xmm0, qword[game_damage+80]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB103_1
        jnp sst_LBB103_10
sst_LBB103_1:
        ucomisd xmm0, qword[sst_LCPI103_3]
        jne sst_LBB103_7
        jp sst_LBB103_7
        cmp dword[game_a+124], 0
        je sst_LBB103_6
        movsxd rax, dword[game_a+132]
        imul rax, rax, 20
        lea rcx, [game_d]
        cmp dword[rax + rcx + 860], 2
        jne sst_LBB103_6
        lea rdi, [sst_L_str_591]
        jmp sst_LBB103_5
sst_LBB103_10:
        cmp dword[game_a+124], 0
        je sst_LBB103_11
        movsxd rax, dword[game_a+132]
        imul rax, rax, 20
        lea r14, [game_d]
        mov ecx, dword[rax + r14 + 860]
        cmp ecx, 2
        je sst_LBB103_15
        cmp dword[game_a+168], 1
        je sst_LBB103_15
        lea rdi, [sst_L_str_67]
        jmp sst_LBB103_5
sst_LBB103_6:
        lea rdi, [sst_L_str_592]
        jmp sst_LBB103_5
sst_LBB103_7:
        ucomisd xmm0, xmm1
        jbe sst_LBB103_9
        lea rdi, [sst_L_str_593]
        jmp sst_LBB103_5
sst_LBB103_11:
        call game_crmshp
        lea rdi, [sst_L_str_544]
        jmp sst_LBB103_5
sst_LBB103_15:
        mov eax, dword[game_a+128]
        mov edx, eax
        not edx
        mov esi, ecx
        xor esi, 2
        or esi, edx
        jne sst_LBB103_17
        lea rdi, [sst_L_str_595]
        jmp sst_LBB103_5
sst_LBB103_9:
        lea rdi, [sst_L_str_594]
sst_LBB103_5:
        pop rbx
        pop r14
        pop rbp
        jmp game_prout
sst_LBB103_17:
        movsd xmm0, qword[game_a+328]
        ucomisd xmm0, xmm1
        jne sst_LBB103_19
        jp sst_LBB103_19
        cmp dword[game_a+20], 68
        je sst_LBB103_19
        test ecx, ecx
        je sst_LBB103_21
        cvtsi2sd xmm0, dword[game_height]
        mulsd xmm0, qword[sst_LCPI103_0]
        movsd qword[game_a+376], xmm0
        movsd xmm1, qword[game_d+1088]
        mulsd xmm1, qword[sst_LCPI103_1]
        ucomisd xmm0, xmm1
        jb sst_LBB103_25
        lea rdi, [sst_L_str_598]
        call game_prout
        lea rdi, [sst_L_str_599]
        call game_prout
        movsd xmm0, qword[game_a+376]
        mulsd xmm0, qword[sst_LCPI103_2]
        divsd xmm0, qword[game_d+1088]
        push 4
        pop rsi
        xor edi, edi
        call game_cramf
        lea rdi, [sst_L_str_600]
        call game_prout
        lea rdi, [sst_L_str_601]
        call game_prout
        lea rdi, [sst_L_str_602]
        call game_prout
        call game_ja
        test eax, eax
        je sst_LBB103_40
        mov eax, dword[game_a+128]
sst_LBB103_25:
        cmp eax, 1
        jne sst_LBB103_38
        cmp dword[game_a+168], 1
        jne sst_LBB103_33
        movsd xmm0, qword[game_damage+96]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB103_28
        jp sst_LBB103_28
        lea rdi, [sst_L_str_603]
        call game_proutn
        call game_ja
        test eax, eax
        je sst_LBB103_30
        pop rbx
        pop r14
        pop rbp
        jmp game_beam
sst_LBB103_19:
        lea rdi, [sst_L_str_596]
        jmp sst_LBB103_5
sst_LBB103_21:
        lea rdi, [sst_L_str_546]
        call game_prout
        lea rdi, [sst_L_str_547]
        call game_prout
        lea rdi, [sst_L_str_597]
        jmp sst_LBB103_5
sst_LBB103_38:
        lea rdi, [sst_L_str_611]
        call game_prout
        lea rdi, [sst_L_str_612]
        call game_prout
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_613]
        call game_proutn
        mov edi, ebx
        call game_skip
        mov dword[game_a+160], 1
        and dword[game_a+168], 0
        call game_consumeTime
        test eax, eax
        jne sst_LBB103_41
        movsxd rax, dword[game_a+132]
        mov dword[game_a+128], 1
        and dword[game_a+160], 0
        imul rax, rax, 20
        mov dword[rax + r14 + 860], 2
        lea rdi, [sst_L_str_614]
        jmp sst_LBB103_5
sst_LBB103_33:
        lea rdi, [sst_L_str_608]
        call game_prout
        lea rdi, [sst_L_str_609]
        call game_prout
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_610]
        call game_prout
        movsxd rax, dword[game_a+132]
        imul rax, rax, 20
        mov dword[rax + r14 + 860], ebx
        mov dword[game_a+160], ebx
        mov edi, ebx
        call game_skip
        or dword[game_a+128], -1
        call game_consumeTime
        test eax, eax
        jne sst_LBB103_41
        mov dword[game_a+168], 1
        and dword[game_a+160], 0
        cmp dword[game_a+136], 0
        je sst_LBB103_36
        mov dword[game_a+204], 1
        mov rax, 4587366580439587226
        mov qword[game_a+416], rax
sst_LBB103_36:
        and dword[game_a+136], 0
        jmp sst_LBB103_37
sst_LBB103_40:
        and qword[game_a+376], 0
        jmp sst_LBB103_41
sst_LBB103_28:
        lea rdi, [sst_L_str_605]
        jmp sst_LBB103_31
sst_LBB103_30:
        lea rdi, [sst_L_str_604]
sst_LBB103_31:
        call game_proutn
        lea rdi, [sst_L_str_606]
        call game_prout
        and dword[game_a+168], 0
        push 1
        pop rdi
        call game_skip
        call game_consumeTime
        test eax, eax
        je sst_LBB103_32
sst_LBB103_41:
        pop rbx
        pop r14
        pop rbp
        ret
sst_LBB103_32:
        movsxd rax, dword[game_a+132]
        imul rax, rax, 20
        mov dword[rax + r14 + 860], 2
sst_LBB103_37:
        lea rdi, [sst_L_str_607]
        jmp sst_LBB103_5
        align 8
sst_LCPI104_0:
        dq 0x3fa999999999999a
sst_LCPI104_1:
        dq 0x3fc999999999999a
sst_LCPI104_2:
        dq 0x3fb999999999999a
game_mine:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        and dword[game_a+84], 0
        push 1
        pop rdi
        call game_skip
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        cmp dword[game_a+128], 1
        jne sst_LBB104_1
        movsxd rax, dword[game_a+132]
        imul rax, rax, 20
        lea rbx, [game_d]
        cmp dword[rax + rbx + 856], 0
        je sst_LBB104_4
        cmp dword[game_a+136], 1
        jne sst_LBB104_7
        lea rdi, [sst_L_str_569]
        jmp sst_LBB104_2
sst_LBB104_1:
        lea rdi, [sst_L_str_567]
        jmp sst_LBB104_2
sst_LBB104_4:
        lea rdi, [sst_L_str_568]
        jmp sst_LBB104_2
sst_LBB104_7:
        cmp dword[game_a+204], 1
        jne sst_LBB104_10
        movsd xmm0, qword[game_a+416]
        ucomisd xmm0, qword[sst_LCPI104_0]
        jne sst_LBB104_10
        jp sst_LBB104_10
        lea rdi, [sst_L_str_570]
        call game_proutn
        call game_crmshp
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_571]
sst_LBB104_2:
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_prout
sst_LBB104_10:
        call game_Rand
        mulsd xmm0, qword[sst_LCPI104_1]
        addsd xmm0, qword[sst_LCPI104_2]
        movsxd rax, dword[game_a+132]
        imul rax, rax, 20
        cvtsi2sd xmm1, dword[rax + rbx + 852]
        mulsd xmm1, xmm0
        movsd qword[game_a+376], xmm1
        call game_consumeTime
        test eax, eax
        jne sst_LBB104_12
        lea rdi, [sst_L_str_572]
        call game_prout
        mov dword[game_a+136], 1
sst_LBB104_12:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 8
sst_LCPI105_0:
        dq 0x408f400000000000
sst_LCPI105_1:
        dq 0x3feccccccccccccd
sst_LCPI105_2:
        dq 0x3ff0000000000000
sst_LCPI105_3:
        dq 0x40b3880000000000
game_usecrystals:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rdi
        call game_skip
        and dword[game_linecount], 0
        lea rbx, [game_line]
        mov qword[game_linep], rbx
        mov byte[game_line], 0
        cmp dword[game_a+204], 1
        jne sst_LBB105_1
        movsd xmm0, qword[game_a+312]
        ucomisd xmm0, qword[sst_LCPI105_0]
        jae sst_LBB105_4
        lea rdi, [sst_L_str_576]
        call game_prout
        lea rdi, [sst_L_str_577]
        call game_prout
        lea rdi, [sst_L_str_578]
        call game_prout
        lea rdi, [sst_L_str_557]
        call game_proutn
        call game_ja
        test eax, eax
        je sst_LBB105_6
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_579]
        call game_prout
        lea rdi, [sst_L_str_580]
        call game_prout
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_581]
        call game_prout
        lea rdi, [sst_L_str_582]
        call game_prout
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_583]
        call game_proutn
        mov edi, ebx
        call game_skip
        call game_Rand
        movsd xmm1, qword[game_a+416]
        ucomisd xmm1, xmm0
        jae sst_LBB105_10
        call game_Rand
        mulsd xmm0, qword[sst_LCPI105_1]
        addsd xmm0, qword[sst_LCPI105_2]
        mulsd xmm0, qword[sst_LCPI105_3]
        addsd xmm0, qword[game_a+312]
        movsd qword[game_a+312], xmm0
        lea rdi, [sst_L_str_587]
        call game_proutn
        lea rdi, [sst_L_str_588]
        call game_prout
        lea rdi, [sst_L_str_589]
        call game_prout
        lea rdi, [sst_L_str_590]
        call game_prout
        movsd xmm0, qword[game_a+416]
        addsd xmm0, xmm0
        movsd qword[game_a+416], xmm0
        jmp sst_LBB105_9
sst_LBB105_1:
        lea rdi, [sst_L_str_573]
        jmp sst_LBB105_2
sst_LBB105_4:
        lea rdi, [sst_L_str_574]
        call game_prout
        lea rdi, [sst_L_str_575]
sst_LBB105_2:
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_prout
sst_LBB105_6:
        and dword[game_linecount], 0
        mov qword[game_linep], rbx
        mov byte[game_line], 0
sst_LBB105_9:
        add rsp, 8
        pop rbx
        pop rbp
        ret
sst_LBB105_10:
        lea rdi, [sst_L_str_584]
        call game_proutn
        push 2
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_585]
        call game_proutn
        mov edi, ebx
        call game_skip
        call game_stars
        lea rdi, [sst_L_str_586]
        call game_proutn
        mov edi, ebx
        call game_skip
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_kaboom
        align 8
sst_LCPI106_0:
        dq 0x4039000000000000
game_kaboom:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call game_stars
        cmp dword[game_a+28], 69
        jne sst_LBB106_2
        lea rdi, [sst_L_str_36]
        call game_proutn
sst_LBB106_2:
        lea rdi, [sst_L_str_670]
        call game_proutn
        call game_crmshp
        lea rdi, [sst_L_str_671]
        call game_proutn
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        call game_stars
        mov edi, ebx
        call game_skip
        mov eax, dword[game_a+144]
        test eax, eax
        je sst_LBB106_8
        movsd xmm1, qword[game_a+312]
        mulsd xmm1, qword[sst_LCPI106_0]
        lea r14, [game_kpower]
        lea r15, [game_kdist]
        lea r13, [game_ky]
        lea r12, [game_quad]
        movsd qword[rbp - 48], xmm1
sst_LBB106_4:
        cmp ebx, eax
        jg sst_LBB106_8
        movsxd rdx, ebx
        movsd xmm0, qword[r14 + 8*rdx]
        mulsd xmm0, qword[r15 + 8*rdx]
        ucomisd xmm1, xmm0
        jb sst_LBB106_7
        lea rax, [game_kx]
        movsxd rcx, dword[rax + 4*rdx]
        movsxd rsi, dword[r13 + 4*rdx]
        imul rax, rcx, 11
        add rax, r12
        movsx edx, byte[rsi + rax]
        mov edi, ecx
        mov r8d, esi
        call game_deadkl
        movsd xmm1, qword[rbp - 48]
        mov eax, dword[game_a+144]
sst_LBB106_7:
        inc ebx
        jmp sst_LBB106_4
sst_LBB106_8:
        push 9
        pop rdi
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_finish
        align 8
sst_LCPI107_0:
        dq 0x3fd3333333333333
sst_LCPI107_1:
        dq 0x3fe199999999999a
sst_LCPI107_2:
        dq 0x3fe8000000000000
sst_LCPI107_3:
        dq 0x3fa999999999999a
game_deathray:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call game_Rand
        movsd qword[rbp - 16], xmm0
        and dword[game_a+84], 0
        push 1
        pop rdi
        call game_skip
        and dword[game_linecount], 0
        lea rax, [game_line]
        mov qword[game_linep], rax
        mov byte[game_line], 0
        cmp dword[game_a+28], 69
        jne sst_LBB107_4
        cmp dword[game_a+144], 0
        je sst_LBB107_5
        movsd xmm0, qword[game_damage+112]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jbe sst_LBB107_7
        lea rdi, [sst_L_str_617]
        jmp sst_LBB107_6
sst_LBB107_4:
        lea rdi, [sst_L_str_615]
        jmp sst_LBB107_6
sst_LBB107_5:
        lea rdi, [sst_L_str_616]
sst_LBB107_6:
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_prout
sst_LBB107_7:
        lea rdi, [sst_L_str_618]
        call game_prout
        lea rdi, [sst_L_str_619]
        call game_prout
        lea rdi, [sst_L_str_620]
        call game_prout
        call game_ja
        test eax, eax
        je sst_LBB107_20
        lea rdi, [sst_L_str_621]
        call game_prout
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        mov dword[game_a+84], 1
        lea rdi, [sst_L_str_622]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_623]
        call game_prout
        lea rdi, [sst_L_str_624]
        call game_prout
        lea rdi, [sst_L_str_625]
        call game_prout
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_626]
        call game_prout
        lea rdi, [sst_L_str_627]
        call game_prout
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_628]
        call game_proutn
        mov edi, ebx
        call game_skip
        movsd xmm0, qword[rbp - 16]
        ucomisd xmm0, qword[sst_LCPI107_0]
        jbe sst_LBB107_12
        lea rdi, [sst_L_str_629]
        call game_proutn
        push 2
        pop rdi
        call game_skip
        lea rbx, [game_quad]
sst_LBB107_10:
        cmp dword[game_a+144], 0
        jle sst_LBB107_16
        movsxd rcx, dword[game_kx+4]
        movsxd rsi, dword[game_ky+4]
        imul rax, rcx, 11
        add rax, rbx
        movsx edx, byte[rsi + rax]
        mov edi, ecx
        mov r8d, esi
        call game_deadkl
        jmp sst_LBB107_10
sst_LBB107_12:
        call game_Rand
        movsd xmm1, qword[sst_LCPI107_0]
        ucomisd xmm1, xmm0
        jae sst_LBB107_21
        movsd xmm1, qword[sst_LCPI107_1]
        ucomisd xmm1, xmm0
        jae sst_LBB107_23
        movsd xmm1, qword[sst_LCPI107_2]
        ucomisd xmm1, xmm0
        jae sst_LBB107_26
        lea rdi, [sst_L_str_648]
        call game_proutn
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_649]
        call game_prout
        lea rdi, [sst_L_str_650]
        call game_prout
        push 19
        jmp sst_LBB107_24
sst_LBB107_16:
        lea rdi, [sst_L_str_630]
        call game_prout
        cmp dword[game_d+4], 0
        jne sst_LBB107_18
        xor edi, edi
        call game_finish
sst_LBB107_18:
        lea rdi, [sst_L_str_631]
        call game_prout
        call game_Rand
        movsd xmm1, qword[sst_LCPI107_3]
        ucomisd xmm1, xmm0
        jae sst_LBB107_22
        lea rdi, [sst_L_str_633]
        call game_prout
        mov rax, 4630819279969294746
        mov qword[game_damage+112], rax
sst_LBB107_20:
        add rsp, 8
        pop rbx
        pop rbp
        ret
sst_LBB107_21:
        lea rdi, [sst_L_str_629]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_265]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_634]
        call game_prout
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_585]
        call game_proutn
        mov edi, ebx
        call game_skip
        call game_stars
        lea rdi, [sst_L_str_586]
        call game_proutn
        mov edi, ebx
        call game_skip
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_kaboom
sst_LBB107_22:
        lea rdi, [sst_L_str_632]
        jmp sst_LBB107_6
sst_LBB107_23:
        lea rdi, [sst_L_str_635]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_636]
        call game_prout
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_637]
        call game_prout
        lea rdi, [sst_L_str_638]
        call game_prout
        lea rdi, [sst_L_str_639]
        call game_prout
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_640]
        call game_prout
        push 18
sst_LBB107_24:
        pop rdi
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_finish
sst_LBB107_26:
        lea rdi, [sst_L_str_641]
        call game_proutn
        push 2
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_642]
        call game_proutn
        lea rdi, [sst_L_str_643]
        call game_proutn
        lea rdi, [sst_L_str_644]
        call game_prout
        push 1
        pop rax
        lea rcx, [game_quad+12]
sst_LBB107_27:
        cmp rax, 11
        je sst_LBB107_34
        xor edx, edx
sst_LBB107_29:
        cmp rdx, 10
        je sst_LBB107_33
        cmp byte[rcx + rdx], 46
        jne sst_LBB107_32
        mov byte[rcx + rdx], 63
sst_LBB107_32:
        inc rdx
        jmp sst_LBB107_29
sst_LBB107_33:
        inc rax
        add rcx, 11
        jmp sst_LBB107_27
sst_LBB107_34:
        lea rdi, [sst_L_str_645]
        call game_prout
        lea rdi, [sst_L_str_646]
        call game_proutn
        push 1
        pop rdi
        call game_skip
        lea rdi, [sst_L_str_647]
        jmp sst_LBB107_6
        align 8
sst_LCPI108_0:
        dq 0x3fc3333333333333
game_dstrct:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        and dword[game_linecount], 0
        lea r14, [game_line]
        mov qword[game_linep], r14
        mov byte[game_line], 0
        movsd xmm0, qword[game_damage+88]
        xorpd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne sst_LBB108_5
        jnp sst_LBB108_1
sst_LBB108_5:
        lea rdi, [sst_L_str_651]
        pop rbx
        pop r14
        pop rbp
        jmp game_prout
sst_LBB108_1:
        push 1
        pop rbx
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_344]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_652]
        call game_prout
        lea rdi, [sst_L_str_653]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_654]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_655]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_656]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_657]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_658]
        call game_prout
        lea rdi, [sst_L_str_659]
        call game_prout
        lea rdi, [sst_L_str_660]
        call game_prout
        call game_scan
        and dword[game_linecount], 0
        mov qword[game_linep], r14
        mov byte[game_line], 0
        lea rdi, [game_passwd]
        lea rsi, [game_citem]
        call game_strcmp
        test eax, eax
        je sst_LBB108_2
        lea rdi, [sst_L_str_661]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_662]
        call game_prout
        mov edi, ebx
        pop rbx
        pop r14
        pop rbp
        jmp game_skip
sst_LBB108_2:
        lea rdi, [sst_L_str_663]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_664]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_665]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_666]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_667]
        call game_proutn
        mov edi, ebx
        call game_skip
        lea rdi, [sst_L_str_668]
        call game_proutn
        mov edi, ebx
        call game_skip
        call game_Rand
        movsd xmm1, qword[sst_LCPI108_0]
        ucomisd xmm1, xmm0
        jbe sst_LBB108_4
        lea rdi, [sst_L_str_669]
        call game_proutn
        push 1
        pop rdi
        call game_skip
sst_LBB108_4:
        push 2
        pop rdi
        call game_skip
        pop rbx
        pop r14
        pop rbp
        jmp game_kaboom
game_plaque:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        push 2
        pop rdi
        call game_skip
        lea r14, [sst_L_str_797]
        lea r15, [rbp - 176]
        lea r12, [sst_L_str_798]
        lea r13, [sst_L_str_799]
        xor ebx, ebx
sst_LBB109_1:
        test rbx, rbx
        jne sst_LBB109_4
        xor edi, edi
        mov rsi, r14
        xor eax, eax
        call game_fprintf
        mov rdi, r15
        mov esi, 128
        xor edx, edx
        call game_fgets
        mov rdi, r15
        call game_strlen
        dec eax
        cdqe
        mov byte[rbp + rax - 176], 0
        mov rdi, r15
        mov rsi, r12
        call game_fopen
        mov rbx, rax
        test rax, rax
        jne sst_LBB109_1
        xor edi, edi
        mov rsi, r13
        xor eax, eax
        call game_fprintf
        jmp sst_LBB109_1
sst_LBB109_4:
        lea rsi, [sst_L_str_800]
        xor r15d, r15d
        xor edi, edi
        xor eax, eax
        call game_fprintf
        lea r14, [rbp - 176]
        mov rdi, r14
        mov esi, 128
        xor edx, edx
        call game_fgets
        mov rdi, r14
        call game_strlen
        dec eax
        cdqe
        mov byte[rbp + rax - 176], r15b
        mov byte[r14 + 30], r15b
        mov rdi, r14
        call game_strlen
        push -2
        pop rcx
        cdq
        idiv ecx
        lea r15d, [rax + 64]
        lea r12, [sst_L_str_801]
        mov rdi, rbx
        mov rsi, r12
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_802]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_803]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_804]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_805]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_806]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_807]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_808]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_809]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_810]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_811]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_812]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_813]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_814]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_815]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_816]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_817]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_818]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_819]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        mov rdi, rbx
        mov rsi, r12
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_820]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea r12, [sst_L_str_821]
        mov rdi, rbx
        mov rsi, r12
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_822]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        mov rdi, rbx
        mov rsi, r12
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_823]
        lea rcx, [sst_L_str]
        mov rdi, rbx
        mov edx, r15d
        mov r8, r14
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_824]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_825]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        lea rsi, [sst_L_str_826]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        mov eax, dword[game_iskill]
        cmp eax, 5
        lea rcx, [sst_L_str_828]
        lea rdx, [sst_L_str_829]
        cmove rdx, rcx
        cmp eax, 4
        lea rsi, [sst_L_str_827]
        cmovne rsi, rdx
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        xor edi, edi
        call system_clock
        mov r14d, eax
        push 3
        pop rdi
        call system_clock
        mov r10d, eax
        mov eax, 255
        mov edx, r14d
        and edx, eax
        mov ecx, r14d
        shr ecx, 8
        and ecx, eax
        shr r14d, 16
        mov r9d, r10d
        shr r9d, 16
        mov r11d, r10d
        shr r11d, 8
        and r11d, eax
        and r10d, eax
        lea rsi, [sst_L_str_830]
        mov rdi, rbx
        mov r8d, r14d
        xor eax, eax
        push r10
        push r11
        call game_fprintf
        pop rax
        pop rcx
        mov edx, dword[game_iscore]
        lea rsi, [sst_L_str_831]
        mov rdi, rbx
        xor eax, eax
        call game_fprintf
        movsd xmm0, qword[game_perdate]
        lea rsi, [sst_L_str_832]
        mov rdi, rbx
        mov al, 1
        call game_fprintf
        mov rdi, rbx
        call game_fclose
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_run:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        movaps xmm0, dqword[sst_L__const_sst_run_argv+16]
        movaps dqword[rbp - 32], xmm0
        movaps xmm0, dqword[sst_L__const_sst_run_argv]
        movaps dqword[rbp - 48], xmm0
        test rdi, rdi
        je sst_LBB110_1
        mov r14, rdi
        lea rsi, [sst_L_str_17]
        push 2
        pop rbx
        mov edx, ebx
        call game_strncmp
        push 1
        pop rcx
        test eax, eax
        jne sst_LBB110_3
        movzx eax, byte[r14 + 2]
        test al, -33
        jne sst_LBB110_3
        add r14, 2
        jmp sst_LBB110_6
sst_LBB110_3:
        mov ebx, ecx
sst_LBB110_6:
        cmp byte[r14], 0
        je sst_LBB110_9
        mov rdi, r14
        call game_strlen
        cmp eax, 126
        ja sst_LBB110_9
        mov eax, ebx
        inc ebx
        mov qword[rbp + 8*rax - 48], r14
        jmp sst_LBB110_9
sst_LBB110_1:
        push 1
        pop rbx
sst_LBB110_9:
        lea rsi, [rbp - 48]
        mov edi, ebx
        call game_game_main
        xor eax, eax
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
game_listCommands:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        lea rdi, [sst_L_str_874]
        call game_prout
        lea rdi, [sst_L_str_273]
        call game_proutn
        lea rdi, [sst_L_str_875]
        call game_proutn
        lea rdi, [sst_L_str_876]
        call game_proutn
        lea rdi, [sst_L_str_877]
        call game_proutn
        test ebx, ebx
        je sst_LBB111_2
        lea rdi, [sst_L_str_878]
        call game_proutn
sst_LBB111_2:
        lea rdi, [sst_L_str]
        add rsp, 8
        pop rbx
        pop rbp
        jmp game_prout
        align 16
sst_LCPI112_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
        align 8
sst_LCPI112_1:
        dq 0x4024000000000000
sst_LCPI112_2:
        dq 0x3fe0000000000000
sst_LCPI112_3:
        dq 0x43e0000000000000
sst_LCPI112_4:
        dq 0x43e158e460913d00
game_format:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r12, rcx
        mov r13, rdx
        mov r9, rsi
        mov qword[rbp - 48], rdi
        movsd xmm2, qword[sst_LCPI112_1]
        xor r15d, r15d
        mov qword[rbp - 64], rsi
        mov qword[rbp - 56], r8
sst_LBB112_1:
        mov cl, byte[r12]
        test cl, cl
        je sst_LBB112_65
        lea rax, [r15 + 1]
        cmp rax, r13
        jae sst_LBB112_65
        cmp cl, 37
        jne sst_LBB112_7
        cmp byte[r12 + 1], 42
        jne sst_LBB112_9
        mov ecx, dword[r8]
        cmp rcx, 40
        ja sst_LBB112_10
        mov rax, rcx
        add rax, qword[r8 + 16]
        add ecx, 8
        mov dword[r8], ecx
        jmp sst_LBB112_11
sst_LBB112_7:
        mov byte[r9 + r15], cl
sst_LBB112_8:
        inc r12
        mov r15, rax
        jmp sst_LBB112_1
sst_LBB112_9:
        inc r12
        xor r14d, r14d
        jmp sst_LBB112_12
sst_LBB112_10:
        mov rax, qword[r8 + 8]
        lea rcx, [rax + 8]
        mov qword[r8 + 8], rcx
sst_LBB112_11:
        mov r14d, dword[rax]
        add r12, 2
sst_LBB112_12:
        inc r12
sst_LBB112_13:
        movsx ecx, byte[r12 - 1]
        lea eax, [rcx - 48]
        cmp eax, 9
        ja sst_LBB112_15
        imul ecx, r14d, 10
        add eax, ecx
        inc r12
        mov r14d, eax
        jmp sst_LBB112_13
sst_LBB112_15:
        cmp cl, 46
        jne sst_LBB112_19
        xor esi, esi
        cmp byte[r12], 42
        jne sst_LBB112_23
        mov ecx, dword[r8]
        cmp rcx, 40
        ja sst_LBB112_20
        mov rax, rcx
        add rax, qword[r8 + 16]
        add ecx, 8
        mov dword[r8], ecx
        jmp sst_LBB112_21
sst_LBB112_19:
        dec r12
        xor esi, esi
        jmp sst_LBB112_24
sst_LBB112_20:
        mov rax, qword[r8 + 8]
        lea rcx, [rax + 8]
        mov qword[r8 + 8], rcx
sst_LBB112_21:
        mov esi, dword[rax]
        inc r12
        jmp sst_LBB112_23
sst_LBB112_22:
        imul ecx, esi, 10
        inc r12
        add eax, ecx
        mov esi, eax
sst_LBB112_23:
        movsx eax, byte[r12]
        add eax, -48
        cmp eax, 9
        jbe sst_LBB112_22
sst_LBB112_24:
        mov byte[rbp - 73], 0
        movzx eax, byte[r12]
        cmp eax, 37
        je sst_LBB112_31
        cmp eax, 99
        je sst_LBB112_29
        cmp eax, 115
        jne sst_LBB112_33
        mov ecx, dword[r8]
        cmp rcx, 40
        ja sst_LBB112_38
        mov rax, rcx
        add rax, qword[r8 + 16]
        add ecx, 8
        mov dword[r8], ecx
        jmp sst_LBB112_39
sst_LBB112_29:
        mov ecx, dword[r8]
        cmp rcx, 40
        ja sst_LBB112_36
        mov rax, rcx
        add rax, qword[r8 + 16]
        add ecx, 8
        mov dword[r8], ecx
        jmp sst_LBB112_37
sst_LBB112_31:
        mov byte[rbp - 74], 37
        jmp sst_LBB112_32
sst_LBB112_33:
        mov ecx, eax
        and cl, -2
        cmp cl, 102
        push 10
        pop r10
        jne sst_LBB112_40
        mov edx, dword[r8 + 4]
        cmp rdx, 160
        ja sst_LBB112_42
        mov rcx, rdx
        add rcx, qword[r8 + 16]
        add edx, 16
        mov dword[r8 + 4], edx
        jmp sst_LBB112_43
sst_LBB112_36:
        mov rax, qword[r8 + 8]
        lea rcx, [rax + 8]
        mov qword[r8 + 8], rcx
sst_LBB112_37:
        mov al, byte[rax]
        mov byte[rbp - 74], al
sst_LBB112_32:
        lea rbx, [rbp - 74]
        jmp sst_LBB112_57
sst_LBB112_38:
        mov rax, qword[r8 + 8]
        lea rcx, [rax + 8]
        mov qword[r8 + 8], rcx
sst_LBB112_39:
        mov rbx, qword[rax]
        jmp sst_LBB112_57
sst_LBB112_40:
        mov edx, dword[r8]
        cmp rdx, 40
        ja sst_LBB112_44
        mov rcx, rdx
        add rcx, qword[r8 + 16]
        add edx, 8
        mov dword[r8], edx
        jmp sst_LBB112_45
sst_LBB112_42:
        mov rcx, qword[r8 + 8]
        lea rdx, [rcx + 8]
        mov qword[r8 + 8], rdx
sst_LBB112_43:
        movsd xmm0, qword[rcx]
        jmp sst_LBB112_46
sst_LBB112_44:
        mov rcx, qword[r8 + 8]
        lea rdx, [rcx + 8]
        mov qword[r8 + 8], rdx
sst_LBB112_45:
        cvtsi2sd xmm0, dword[rcx]
sst_LBB112_46:
        cmp esi, 8
        push 8
        pop rcx
        cmovge esi, ecx
        cmp al, 103
        push 3
        pop rax
        cmove esi, eax
        movapd xmm1, xmm0
        andpd xmm1, dqword[sst_LCPI112_0]
        test esi, esi
        mov eax, 0
        cmovg eax, esi
sst_LBB112_47:
        sub eax, 1
        jb sst_LBB112_49
        mulsd xmm1, xmm2
        jmp sst_LBB112_47
sst_LBB112_49:
        movapd xmm2, xmm1
        addsd xmm2, qword[sst_LCPI112_2]
        cvttsd2si rax, xmm2
        mov rdx, rax
        sar rdx, 63
        subsd xmm2, qword[sst_LCPI112_3]
        cvttsd2si rcx, xmm2
        and rcx, rdx
        or rcx, rax
        movsd xmm2, qword[sst_LCPI112_4]
        ucomisd xmm2, xmm1
        mov eax, 0
        cmovbe rcx, rax
        mov edi, esi
        neg edi
        push 1
        pop rdx
        lea rbx, [rbp - 73]
sst_LBB112_50:
        mov r8d, edx
        test esi, esi
        je sst_LBB112_53
        lea eax, [rdi + r8]
        cmp eax, 1
        jne sst_LBB112_53
        mov byte[rbx - 1], 46
        dec rbx
sst_LBB112_53:
        mov r9, rbx
        mov rax, rcx
        xor edx, edx
        div r10
        or dl, 48
        dec rbx
        mov byte[r9 - 1], dl
        lea edx, [r8 + 1]
        cmp rcx, 9
        mov rcx, rax
        ja sst_LBB112_50
        mov rcx, rax
        cmp r8d, esi
        jle sst_LBB112_50
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe sst_LBB112_57
        mov byte[r9 - 2], 45
        add r9, -2
        mov rbx, r9
sst_LBB112_57:
        mov rdi, rbx
        call game_strlen
        mov r9, qword[rbp - 64]
        mov r8, qword[rbp - 56]
        movsd xmm2, qword[sst_LCPI112_1]
sst_LBB112_58:
        cmp eax, r14d
        jge sst_LBB112_61
        lea rcx, [r15 + 1]
        cmp rcx, r13
        jae sst_LBB112_61
        mov byte[r9 + r15], 32
        inc eax
        mov r15, rcx
        jmp sst_LBB112_58
sst_LBB112_61:
        mov rax, r15
sst_LBB112_62:
        mov cl, byte[rbx]
        test cl, cl
        je sst_LBB112_8
        lea rdx, [rax + 1]
        cmp rdx, r13
        jae sst_LBB112_8
        inc rbx
        mov byte[r9 + rax], cl
        mov rax, rdx
        jmp sst_LBB112_62
sst_LBB112_65:
        mov byte[r9 + r15], 0
        mov rsi, qword[rbp - 48]
        test rsi, rsi
        je sst_LBB112_67
        mov rdi, r9
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp game_fputs
sst_LBB112_67:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
game_output:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
sst_LBB113_1:
        test rbx, rbx
        je sst_LBB113_4
        mov rdi, r14
        mov rsi, rbx
        call console_out
        test rax, rax
        jle sst_LBB113_5
        add r14, rax
        sub rbx, rax
        jmp sst_LBB113_1
sst_LBB113_4:
        pop rbx
        pop r14
        pop rbp
        ret
sst_LBB113_5:
        push 1
        pop rdi
        call game_exit
        align 8
sst_LCPI114_0:
        dq 0x408f400000000000
sst_LCPI114_1:
        dq 0x3fd1c5d63886594b
game_tryexit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r13d, edx
        mov r9d, dword[game_a+32]
        lea eax, [rdi + 9]
        push 10
        pop r11
        cdq
        idiv r11d
        mov edi, eax
        mov r10d, dword[game_a+36]
        lea eax, [rsi + 9]
        cdq
        idiv r11d
        mov ebx, eax
        add ebx, r10d
        lea eax, [r9 + rdi]
        add eax, -10
        cmp eax, -8
        setb dl
        lea eax, [rbx - 10]
        cmp eax, -8
        setb sil
        xor eax, eax
        or sil, dl
        jne sst_LBB114_28
        cmp r13d, 82
        je sst_LBB114_28
        lea r14d, [r9 + rdi]
        dec r14d
        dec ebx
        mov edx, r14d
        mov edi, ebx
        imul r15, rdx, 36
        lea r12, [game_d]
        add r15, r12
        cmp dword[r15 + 4*rdi + 32], 899
        jg sst_LBB114_28
        mov dword[rbp - 44], r13d
        movsxd r13, ecx
        test r8d, r8d
        je sst_LBB114_4
sst_LBB114_13:
        movsd xmm1, qword[game_damage+8]
        xorpd xmm0, xmm0
        ucomisd xmm1, xmm0
        jne sst_LBB114_14
        jnp sst_LBB114_17
sst_LBB114_14:
        movsd xmm1, qword[game_damage+16]
        ucomisd xmm1, xmm0
        jne sst_LBB114_15
        jnp sst_LBB114_17
sst_LBB114_15:
        cmp dword[game_a+20], 68
        je sst_LBB114_17
        xor eax, eax
        jmp sst_LBB114_18
sst_LBB114_17:
        mov qword[rbp - 56], rdi
        lea rdi, [sst_L_str_36]
        call game_proutn
        mov edi, dword[rbp - 44]
        call game_cramen
        lea rdi, [sst_L_str_925]
        call game_proutn
        push 1
        pop rdi
        mov esi, r14d
        mov edx, ebx
        call game_cramlc
        lea rdi, [sst_L_str_926]
        call game_prout
        mov rdi, qword[rbp - 56]
        cmp dword[game_a+20], 68
        sete al
sst_LBB114_18:
        lea r15, [r15 + 4*rdi]
        add r15, 32
        movsxd rcx, dword[game_a+144]
        lea rdx, [game_kx]
        mov esi, dword[rdx + 4*rcx]
        mov dword[rdx + 4*r13], esi
        lea rdx, [game_ky]
        mov esi, dword[rdx + 4*rcx]
        mov dword[rdx + 4*r13], esi
        lea rdx, [game_kavgd]
        movsd xmm0, qword[rdx + 8*rcx]
        movsd qword[rdx + 8*r13], xmm0
        lea rdx, [game_kpower]
        movsd xmm0, qword[rdx + 8*rcx]
        movsd qword[rdx + 8*r13], xmm0
        lea rdx, [game_kdist]
        movsd xmm0, qword[rdx + 8*rcx]
        dec dword[game_a+64]
        movsd qword[rdx + 8*r13], xmm0
        dec ecx
        mov dword[game_a+144], ecx
        test al, al
        jne sst_LBB114_20
        call game_newcnd
sst_LBB114_20:
        movsxd rax, dword[game_a+32]
        movsxd rcx, dword[game_a+36]
        imul rdx, rax, 36
        add rdx, r12
        add dword[rdx + 4*rcx + 32], -100
        add dword[r15], 100
        cmp dword[rbp - 44], 83
        jne sst_LBB114_21
        and dword[game_a+148], 0
        and dword[game_a+164], 0
        and qword[game_a+172], 0
        movsd xmm0, qword[game_d+1072]
        addsd xmm0, qword[sst_LCPI114_1]
        movsd qword[game_future+48], xmm0
        mov rax, 5055640609639927018
        mov qword[game_future+56], rax
        mov dword[game_d+816], r14d
        mov dword[game_d+820], ebx
        jmp sst_LBB114_27
sst_LBB114_21:
        push 1
        pop rdx
        mov esi, dword[game_d+8]
sst_LBB114_22:
        cmp edx, esi
        jg sst_LBB114_26
        movsxd rdi, edx
        cmp dword[r12 + 4*rdi + 356], eax
        jne sst_LBB114_30
        cmp dword[r12 + 4*rdi + 400], ecx
        je sst_LBB114_25
sst_LBB114_30:
        inc edx
        jmp sst_LBB114_22
sst_LBB114_4:
        cmp dword[rbp - 44], 67
        jne sst_LBB114_12
        push 1
        pop rcx
        mov edx, dword[game_d+8]
sst_LBB114_6:
        cmp ecx, edx
        jg sst_LBB114_10
        movsxd rsi, ecx
        cmp dword[r12 + 4*rsi + 356], r14d
        jne sst_LBB114_9
        cmp dword[r12 + 4*rsi + 400], ebx
        je sst_LBB114_28
sst_LBB114_9:
        inc ecx
        jmp sst_LBB114_6
sst_LBB114_10:
        cmp dword[game_a+216], r9d
        jne sst_LBB114_12
        cmp dword[game_a+220], r10d
        je sst_LBB114_28
sst_LBB114_12:
        lea rcx, [game_kpower]
        movsd xmm0, qword[rcx + 8*r13]
        ucomisd xmm0, qword[sst_LCPI114_0]
        jbe sst_LBB114_13
        jmp sst_LBB114_28
sst_LBB114_25:
        mov dword[r12 + 4*rdi + 356], r14d
        mov dword[r12 + 4*rdi + 400], ebx
sst_LBB114_26:
        and dword[game_a+68], 0
sst_LBB114_27:
        push 1
        pop rax
sst_LBB114_28:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sst_L_str:
        db 1 dup 0
sst_L_str_1:
        db 83,46,32,82,46,32,83,101,110,115,111,114,115,0
sst_L_str_2:
        db 76,46,32,82,46,32,83,101,110,115,111,114,115,0
sst_L_str_3:
        db 80,104,97,115,101,114,115,0
sst_L_str_4:
        db 80,104,111,116,111,110,32,84,117,98,101,115,0
sst_L_str_5:
        db 76,105,102,101,32,83,117,112,112,111,114,116,0
sst_L_str_6:
        db 87,97,114,112,32,69,110,103,105,110,101,115,0
sst_L_str_7:
        db 73,109,112,117,108,115,101,32,69,110,103,105,110,101,115,0
sst_L_str_8:
        db 83,104,105,101,108,100,115,0
sst_L_str_9:
        db 83,117,98,115,112,97,99,101,32,82,97,100,105,111,0
sst_L_str_10:
        db 83,104,117,116,116,108,101,32,67,114,97,102,116,0
sst_L_str_11:
        db 67,111,109,112,117,116,101,114,0
sst_L_str_12:
        db 84,114,97,110,115,112,111,114,116,101,114,0
sst_L_str_13:
        db 83,104,105,101,108,100,32,67,111,110,116,114,111,108,0
sst_L_str_14:
        db 68,101,97,116,104,32,82,97,121,0
sst_L_str_15:
        db 68,46,32,83,46,32,80,114,111,98,101,0
sst_L_str_16:
        db 67,108,111,97,107,105,110,103,32,68,101,118,105,99,101,0
sst_L_str_17:
        db 45,102,0
sst_L_str_18:
        db 32,0
sst_L_str_19:
        db 68,111,32,121,111,117,32,119,97,110,116,32,121,111,117,114,32,115,99,111,114,101,32,114,101,99,111,114,100,101,100,63,0
sst_L_str_20:
        db 68,111,32,121,111,117,32,119,97,110,116,32,116,111,32,112,108,97,121,32,97,103,97,105,110,63,0
sst_L_str_21:
        db 77,97,121,32,116,104,101,32,71,114,101,97,116,32,66,105,114,100,32,111,102,32,116,104,101,32,71,97,108,97,120,121,32,114,111,111,115,116,32,117,112,111,110,32,121,111,117,114,32,104,111,109,101,32,112,108,97,110,101,116,46,0
sst_L_str_22:
        db 82,111,109,117,108,97,110,0
sst_L_str_23:
        db 75,108,105,110,103,111,110,0
sst_L_str_24:
        db 67,111,109,109,97,110,100,101,114,0
sst_L_str_25:
        db 83,117,112,101,114,45,99,111,109,109,97,110,100,101,114,0
sst_L_str_26:
        db 83,116,97,114,0
sst_L_str_27:
        db 80,108,97,110,101,116,0
sst_L_str_28:
        db 83,116,97,114,98,97,115,101,0
sst_L_str_29:
        db 66,108,97,99,107,32,104,111,108,101,0
sst_L_str_30:
        db 84,104,111,108,101,97,110,0
sst_L_str_31:
        db 84,104,111,108,101,97,110,32,119,101,98,0
sst_L_str_32:
        db 85,110,107,110,111,119,110,63,63,0
sst_L_str_33:
        db 32,81,117,97,100,114,97,110,116,0
sst_L_str_34:
        db 32,83,101,99,116,111,114,0
sst_L_str_35:
        db 32,45,32,0
sst_L_str_36:
        db 42,42,42,0
sst_L_str_37:
        db 32,97,116,0
sst_L_str_38:
        db 69,110,116,101,114,112,114,105,115,101,0
sst_L_str_39:
        db 70,97,101,114,105,101,32,81,117,101,101,110,101,0
sst_L_str_40:
        db 83,104,105,112,63,63,63,0
sst_L_str_41:
        db 42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,0
sst_L_str_42:
        db 80,108,101,97,115,101,32,97,110,115,119,101,114,32,119,105,116,104,32,34,89,34,32,111,114,32,34,78,34,58,0
sst_L_str_43:
        db 37,42,46,42,102,0
sst_L_str_44:
        db 37,42,100,0
sst_L_str_45:
        db 91,65,78,78,79,85,78,67,69,77,69,78,84,32,65,82,82,73,86,73,78,71,46,46,46,93,0
sst_L_str_46:
        db 91,73,77,80,79,82,84,65,78,84,32,65,78,78,79,85,78,67,69,77,69,78,84,32,65,82,82,73,86,73,78,71,32,45,45,32,72,73,84,32,69,78,84,69,82,32,84,79,32,67,79,78,84,73,78,85,69,93,0
sst_L_str_47:
        db 91,67,79,78,84,73,78,85,69,63,93,0
sst_L_str_48:
        db 91,72,73,84,32,69,78,84,69,82,32,84,79,32,67,79,78,84,73,78,85,69,93,0
sst_L_str_49:
        db 13,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,13,0
sst_L_str_50:
        db 66,101,103,32,121,111,117,114,32,112,97,114,100,111,110,44,32,67,97,112,116,97,105,110,63,0
sst_L_str_51:
        db 45,83,85,80,69,82,45,32,83,84,65,82,32,84,82,69,75,0
sst_L_str_52:
        db 76,97,116,101,115,116,32,117,112,100,97,116,101,45,50,49,32,83,101,112,116,32,55,56,0
sst_L_str_53:
        db 101,109,115,97,118,101,46,116,114,107,0
sst_L_str_54:
        db 70,105,108,101,32,110,97,109,101,40,57,32,99,104,97,114,97,99,116,101,114,115,32,109,97,120,105,109,117,109,41,58,32,0
sst_L_str_55:
        db 46,116,114,107,0
sst_L_str_56:
        db 119,98,0
sst_L_str_57:
        db 67,97,110,39,116,32,102,114,101,101,122,101,32,103,97,109,101,32,97,115,32,102,105,108,101,32,0
sst_L_str_58:
        db 70,105,108,101,32,110,97,109,101,58,32,0
sst_L_str_59:
        db 114,98,0
sst_L_str_60:
        db 67,97,110,39,116,32,102,105,110,100,32,103,97,109,101,32,102,105,108,101,32,0
sst_L_str_61:
        db 73,110,118,97,108,105,100,32,111,114,32,100,97,109,97,103,101,100,32,103,97,109,101,32,102,105,108,101,46,0
sst_L_str_62:
        db 89,111,117,32,99,97,110,110,111,116,32,97,98,97,110,100,111,110,32,89,101,32,70,97,101,114,105,101,32,81,117,101,101,110,101,46,0
sst_L_str_63:
        db 89,101,32,70,97,101,114,105,101,32,81,117,101,101,110,101,32,104,97,115,32,110,111,32,115,104,117,116,116,108,101,32,99,114,97,102,116,46,0
sst_L_str_64:
        db 83,104,117,116,116,108,101,32,99,114,97,102,116,32,110,111,119,32,115,101,114,118,105,110,103,32,66,105,103,32,77,97,99,39,115,46,0
sst_L_str_65:
        db 83,104,117,116,116,108,101,32,99,114,97,102,116,32,100,97,109,97,103,101,100,46,0
sst_L_str_66:
        db 89,111,117,32,109,117,115,116,32,98,101,32,97,98,111,97,114,100,32,116,104,101,32,69,110,116,101,114,112,114,105,115,101,46,0
sst_L_str_67:
        db 83,104,117,116,116,108,101,32,99,114,97,102,116,32,110,111,116,32,99,117,114,114,101,110,116,108,121,32,97,118,97,105,108,97,98,108,101,46,0
sst_L_str_68:
        db 42,42,42,65,66,65,78,68,79,78,32,83,72,73,80,33,32,32,65,66,65,78,68,79,78,32,83,72,73,80,33,0
sst_L_str_69:
        db 42,42,42,65,76,76,32,72,65,78,68,83,32,65,66,65,78,68,79,78,32,83,72,73,80,33,0
sst_L_str_70:
        db 67,97,112,116,97,105,110,32,97,110,100,32,99,114,101,119,32,101,115,99,97,112,101,32,105,110,32,115,104,117,116,116,108,101,32,99,114,97,102,116,46,0
sst_L_str_71:
        db 82,101,109,97,105,110,100,101,114,32,111,102,32,115,104,105,112,39,115,32,99,111,109,112,108,101,109,101,110,116,32,98,101,97,109,32,100,111,119,110,0
sst_L_str_72:
        db 116,111,32,110,101,97,114,101,115,116,32,104,97,98,105,116,97,98,108,101,32,112,108,97,110,101,116,46,0
sst_L_str_73:
        db 89,111,117,32,97,114,101,32,99,97,112,116,117,114,101,100,32,98,121,32,75,108,105,110,103,111,110,115,32,97,110,100,32,114,101,108,101,97,115,101,100,32,116,111,0
sst_L_str_74:
        db 116,104,101,32,70,101,100,101,114,97,116,105,111,110,32,105,110,32,97,32,112,114,105,115,111,110,101,114,45,111,102,45,119,97,114,32,101,120,99,104,97,110,103,101,46,0
sst_L_str_75:
        db 83,116,97,114,102,108,101,101,116,32,112,117,116,115,32,121,111,117,32,105,110,32,99,111,109,109,97,110,100,32,111,102,32,97,110,111,116,104,101,114,32,115,104,105,112,44,0
sst_L_str_76:
        db 116,104,101,32,70,97,101,114,105,101,32,81,117,101,101,110,101,44,32,119,104,105,99,104,32,105,115,32,97,110,116,105,113,117,97,116,101,100,32,98,117,116,44,0
sst_L_str_77:
        db 115,116,105,108,108,32,117,115,101,97,98,108,101,46,0
sst_L_str_78:
        db 84,104,101,32,100,105,108,105,116,104,105,117,109,32,99,114,121,115,116,97,108,115,32,104,97,118,101,32,98,101,101,110,32,109,111,118,101,100,46,0
sst_L_str_79:
        db 73,116,32,105,115,32,115,116,97,114,100,97,116,101,32,37,100,46,32,84,104,101,32,70,101,100,101,114,97,116,105,111,110,32,105,115,32,98,101,105,110,103,32,97,116,116,97,99,107,101,100,32,98,121,10,0
sst_L_str_80:
        db 97,32,100,101,97,100,108,121,32,75,108,105,110,103,111,110,32,105,110,118,97,115,105,111,110,32,102,111,114,99,101,46,32,65,115,32,99,97,112,116,97,105,110,32,111,102,32,116,104,101,32,85,110,105,116,101,100,10,83,116,97,114,115,104,105,112,32,85,46,83,46,83,46,32,69,110,116,101,114,112,114,105,115,101,44,32,105,116,32,105,115,32,121,111,117,114,32,109,105,115,115,105,111,110,32,116,111,32,115,101,101,107,32,111,117,116,10,97,110,100,32,100,101,115,116,114,111,121,32,116,104,105,115,32,105,110,118,97,115,105,111,110,32,102,111,114,99,101,32,111,102,32,37,100,32,98,97,116,116,108,101,32,99,114,117,105,115,101,114,115,46,10,0
sst_L_str_81:
        db 89,111,117,32,104,97,118,101,32,97,110,32,105,110,105,116,105,97,108,32,97,108,108,111,116,109,101,110,116,32,111,102,32,37,100,32,115,116,97,114,100,97,116,101,115,32,116,111,32,99,111,109,112,108,101,116,101,10,121,111,117,114,32,109,105,115,115,105,111,110,46,32,32,65,115,32,121,111,117,32,112,114,111,99,101,101,100,32,121,111,117,32,109,97,121,32,98,101,32,103,105,118,101,110,32,109,111,114,101,32,116,105,109,101,46,10,10,89,111,117,32,119,105,108,108,32,104,97,118,101,32,37,100,32,115,117,112,112,111,114,116,105,110,103,32,115,116,97,114,98,97,115,101,115,46,10,83,116,97,114,98,97,115,101,32,108,111,99,97,116,105,111,110,115,45,32,32,0
sst_L_str_82:
        db 83,116,97,114,100,97,116,101,32,37,100,46,10,10,37,100,32,75,108,105,110,103,111,110,115,44,10,97,110,32,117,110,107,110,111,119,110,32,110,117,109,98,101,114,32,111,102,32,82,111,109,117,108,97,110,115,10,0
sst_L_str_83:
        db 97,110,100,32,111,110,101,32,40,71,85,76,80,41,32,83,117,112,101,114,45,67,111,109,109,97,110,100,101,114,46,10,0
sst_L_str_84:
        db 37,100,32,115,116,97,114,100,97,116,101,115,10,37,100,32,115,116,97,114,98,97,115,101,115,32,105,110,32,32,0
sst_L_str_85:
        db 32,32,0
sst_L_str_86:
        db 84,104,101,32,69,110,116,101,114,112,114,105,115,101,32,105,115,32,99,117,114,114,101,110,116,108,121,32,105,110,0
sst_L_str_87:
        db 71,111,111,100,32,76,117,99,107,33,0
sst_L_str_88:
        db 32,32,89,79,85,39,76,76,32,78,69,69,68,32,73,84,46,0
sst_L_str_89:
        db 87,111,117,108,100,32,121,111,117,32,108,105,107,101,32,97,32,114,101,103,117,108,97,114,44,32,116,111,117,114,110,97,109,101,110,116,44,32,111,114,32,102,114,111,122,101,110,32,103,97,109,101,63,0
sst_L_str_90:
        db 116,111,117,114,110,97,109,101,110,116,0
sst_L_str_91:
        db 84,121,112,101,32,105,110,32,116,111,117,114,110,97,109,101,110,116,32,110,117,109,98,101,114,45,0
sst_L_str_92:
        db 102,114,111,122,101,110,0
sst_L_str_93:
        db 114,101,103,117,108,97,114,0
sst_L_str_94:
        db 87,104,97,116,32,105,115,32,34,0
sst_L_str_95:
        db 34,63,0
sst_L_str_96:
        db 115,104,111,114,116,0
sst_L_str_97:
        db 109,101,100,105,117,109,0
sst_L_str_98:
        db 108,111,110,103,0
sst_L_str_99:
        db 110,111,118,105,99,101,0
sst_L_str_100:
        db 102,97,105,114,0
sst_L_str_101:
        db 103,111,111,100,0
sst_L_str_102:
        db 101,120,112,101,114,116,0
sst_L_str_103:
        db 101,109,101,114,105,116,117,115,0
sst_L_str_104:
        db 87,111,117,108,100,32,121,111,117,32,108,105,107,101,32,97,32,83,104,111,114,116,44,32,77,101,100,105,117,109,44,32,111,114,32,76,111,110,103,32,103,97,109,101,63,32,0
sst_L_str_105:
        db 65,114,101,32,121,111,117,32,97,32,78,111,118,105,99,101,44,32,70,97,105,114,44,32,71,111,111,100,44,32,69,120,112,101,114,116,44,32,111,114,32,69,109,101,114,105,116,117,115,32,112,108,97,121,101,114,63,0
sst_L_str_106:
        db 80,108,101,97,115,101,32,116,121,112,101,32,105,110,32,97,32,115,101,99,114,101,116,32,112,97,115,115,119,111,114,100,32,40,57,32,99,104,97,114,97,99,116,101,114,115,32,109,97,120,105,109,117,109,41,45,0
sst_L_str_107:
        db 76,84,46,32,85,72,85,82,65,45,32,34,67,97,112,116,97,105,110,44,32,97,110,32,117,114,103,101,110,116,32,109,101,115,115,97,103,101,46,0
sst_L_str_108:
        db 32,32,73,39,108,108,32,112,117,116,32,105,116,32,111,110,32,97,117,100,105,111,46,34,32,32,67,76,73,67,75,0
sst_L_str_109:
        db 73,78,84,82,85,68,69,82,33,32,89,79,85,32,72,65,86,69,32,86,73,79,76,65,84,69,68,32,84,72,69,32,82,79,77,85,76,65,78,32,78,69,85,84,82,65,76,32,90,79,78,69,46,0
sst_L_str_110:
        db 76,69,65,86,69,32,65,84,32,79,78,67,69,44,32,79,82,32,89,79,85,32,87,73,76,76,32,66,69,32,68,69,83,84,82,79,89,69,68,33,0
sst_L_str_111:
        db 77,82,46,32,83,80,79,67,75,45,32,34,67,97,112,116,97,105,110,44,32,116,104,105,115,32,105,115,32,109,111,115,116,32,117,110,117,115,117,97,108,46,0
sst_L_str_112:
        db 32,32,32,32,80,108,101,97,115,101,32,101,120,97,109,105,110,101,32,121,111,117,114,32,115,104,111,114,116,45,114,97,110,103,101,32,115,99,97,110,46,34,0
sst_L_str_113:
        db 83,116,97,114,98,97,115,101,32,105,110,32,0
sst_L_str_114:
        db 32,105,115,32,99,117,114,114,101,110,116,108,121,32,117,110,100,101,114,32,97,116,116,97,99,107,46,0
sst_L_str_115:
        db 73,116,32,99,97,110,32,104,111,108,100,32,111,117,116,32,117,110,116,105,108,32,83,116,97,114,100,97,116,101,32,0
sst_L_str_116:
        db 46,0
sst_L_str_117:
        db 32,105,115,32,117,110,100,101,114,32,83,117,112,101,114,45,99,111,109,109,97,110,100,101,114,32,97,116,116,97,99,107,46,0
sst_L_str_118:
        db 116,104,97,119,101,100,32,0
sst_L_str_119:
        db 117,110,107,110,111,119,110,32,108,101,110,103,116,104,0
sst_L_str_120:
        db 115,107,105,108,108,101,100,0
sst_L_str_121:
        db 10,89,111,117,32,37,115,32,112,108,97,121,105,110,103,32,97,32,37,115,37,115,32,37,115,32,103,97,109,101,46,10,0
sst_L_str_122:
        db 119,101,114,101,0
sst_L_str_123:
        db 97,114,101,32,110,111,119,0
sst_L_str_124:
        db 78,111,32,112,108,97,113,117,101,32,105,115,32,97,108,108,111,119,101,100,46,0
sst_L_str_125:
        db 84,104,105,115,32,105,115,32,116,111,117,114,110,97,109,101,110,116,32,103,97,109,101,32,37,100,46,10,0
sst_L_str_126:
        db 89,111,117,114,32,115,101,99,114,101,116,32,112,97,115,115,119,111,114,100,32,105,115,32,34,37,115,34,10,0
sst_L_str_127:
        db 37,100,32,111,102,32,37,100,32,75,108,105,110,103,111,110,32,115,104,105,112,115,32,104,97,118,101,32,98,101,101,110,32,100,101,115,116,114,111,121,101,100,0
sst_L_str_128:
        db 44,32,105,110,99,108,117,100,105,110,103,32,37,100,32,67,111,109,109,97,110,100,101,114,37,115,46,10,0
sst_L_str_129:
        db 115,0
sst_L_str_130:
        db 44,32,98,117,116,32,110,111,32,67,111,109,109,97,110,100,101,114,115,46,0
sst_L_str_131:
        db 84,104,101,32,83,117,112,101,114,32,67,111,109,109,97,110,100,101,114,32,104,97,115,32,37,115,98,101,101,110,32,100,101,115,116,114,111,121,101,100,46,10,0
sst_L_str_132:
        db 110,111,116,32,0
sst_L_str_133:
        db 84,104,101,114,101,32,0
sst_L_str_134:
        db 104,97,115,32,98,101,101,110,32,49,32,98,97,115,101,0
sst_L_str_135:
        db 104,97,118,101,32,98,101,101,110,32,0
sst_L_str_136:
        db 32,98,97,115,101,115,0
sst_L_str_137:
        db 32,100,101,115,116,114,111,121,101,100,44,32,0
sst_L_str_138:
        db 32,114,101,109,97,105,110,105,110,103,46,0
sst_L_str_139:
        db 84,104,101,114,101,32,97,114,101,32,37,100,32,98,97,115,101,115,46,10,0
sst_L_str_140:
        db 37,100,32,99,97,115,117,97,108,116,37,115,32,115,117,102,102,101,114,101,100,32,115,111,32,102,97,114,46,10,0
sst_L_str_141:
        db 121,0
sst_L_str_142:
        db 105,101,115,0
sst_L_str_143:
        db 37,100,32,75,108,105,110,103,111,110,37,115,32,105,110,32,98,114,105,103,46,10,0
sst_L_str_144:
        db 37,100,32,99,97,112,116,117,114,101,100,32,75,108,105,110,103,111,110,37,115,32,116,117,114,110,101,100,32,105,110,32,116,111,32,83,116,97,114,32,70,108,101,101,116,46,10,0
sst_L_str_145:
        db 84,104,101,114,101,32,119,101,114,101,32,37,100,32,99,97,108,108,37,115,32,102,111,114,32,104,101,108,112,46,10,0
sst_L_str_146:
        db 89,111,117,32,104,97,118,101,32,0
sst_L_str_147:
        db 110,111,0
sst_L_str_148:
        db 32,100,101,101,112,32,115,112,97,99,101,32,112,114,111,98,101,0
sst_L_str_149:
        db 65,110,32,97,114,109,101,100,32,100,101,101,112,32,115,112,97,99,101,32,112,114,111,98,101,32,105,115,32,105,110,0
sst_L_str_150:
        db 65,32,100,101,101,112,32,115,112,97,99,101,32,112,114,111,98,101,32,105,115,32,105,110,0
sst_L_str_151:
        db 68,105,108,105,116,104,105,117,109,32,99,114,121,115,116,97,108,115,32,97,98,111,97,114,100,32,115,104,105,112,46,46,46,110,111,116,32,121,101,116,32,117,115,101,100,46,0
sst_L_str_152:
        db 68,105,108,105,116,104,105,117,109,32,99,114,121,115,116,97,108,115,32,104,97,118,101,32,98,101,101,110,32,117,115,101,100,32,37,100,32,116,105,109,101,37,115,46,10,0
sst_L_str_153:
        db 76,79,78,71,45,82,65,78,71,69,32,83,69,78,83,79,82,83,32,68,65,77,65,71,69,68,46,0
sst_L_str_154:
        db 83,116,97,114,98,97,115,101,39,115,32,108,111,110,103,45,114,97,110,103,101,32,115,99,97,110,32,102,111,114,0
sst_L_str_155:
        db 76,111,110,103,45,114,97,110,103,101,32,115,99,97,110,32,102,111,114,0
sst_L_str_156:
        db 32,32,32,45,49,0
sst_L_str_157:
        db 37,53,100,0
sst_L_str_158:
        db 68,69,86,73,67,69,32,32,32,32,32,32,32,32,32,32,32,32,45,82,69,80,65,73,82,32,84,73,77,69,83,45,0
sst_L_str_159:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,73,78,32,70,76,73,71,72,84,32,32,32,68,79,67,75,69,68,0
sst_L_str_160:
        db 32,32,37,49,54,115,32,0
sst_L_str_161:
        db 65,108,108,32,100,101,118,105,99,101,115,32,102,117,110,99,116,105,111,110,97,108,46,0
sst_L_str_162:
        db 83,112,111,99,107,45,32,32,34,73,32,114,101,118,105,115,101,100,32,116,104,101,32,83,116,97,114,32,67,104,97,114,116,32,102,114,111,109,32,116,104,101,0
sst_L_str_163:
        db 32,32,115,116,97,114,98,97,115,101,39,115,32,114,101,99,111,114,100,115,46,34,0
sst_L_str_164:
        db 83,84,65,82,32,67,72,65,82,84,32,70,79,82,32,84,72,69,32,75,78,79,87,78,32,71,65,76,65,88,89,0
sst_L_str_165:
        db 40,76,97,115,116,32,115,117,114,118,101,105,108,108,97,110,99,101,32,117,112,100,97,116,101,32,0
sst_L_str_166:
        db 32,115,116,97,114,100,97,116,101,115,32,97,103,111,46,41,0
sst_L_str_167:
        db 32,32,32,32,32,32,49,32,32,32,32,50,32,32,32,32,51,32,32,32,32,52,32,32,32,32,53,32,32,32,32,54,32,32,32,32,55,32,32,32,32,56,0
sst_L_str_168:
        db 32,32,32,32,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,0
sst_L_str_169:
        db 32,32,45,0
sst_L_str_170:
        db 37,100,32,45,0
sst_L_str_171:
        db 32,32,46,49,46,0
sst_L_str_172:
        db 32,32,46,46,46,0
sst_L_str_173:
        db 32,105,115,32,99,117,114,114,101,110,116,108,121,32,105,110,0
sst_L_str_174:
        db 83,72,79,82,84,45,82,65,78,71,69,32,83,69,78,83,79,82,83,32,68,65,77,65,71,69,68,0
sst_L_str_175:
        db 91,85,115,105,110,103,32,115,116,97,114,98,97,115,101,39,115,32,115,101,110,115,111,114,115,93,0
sst_L_str_176:
        db 99,104,97,114,116,0
sst_L_str_177:
        db 10,32,32,32,32,49,32,50,32,51,32,52,32,53,32,54,32,55,32,56,32,57,32,49,48,0
sst_L_str_178:
        db 73,110,102,111,114,109,97,116,105,111,110,32,100,101,115,105,114,101,100,63,32,0
sst_L_str_179:
        db 85,78,82,69,67,79,71,78,73,90,69,68,32,82,69,81,85,69,83,84,46,32,76,101,103,97,108,32,114,101,113,117,101,115,116,115,32,97,114,101,58,10,32,32,100,97,116,101,44,32,99,111,110,100,105,116,105,111,110,44,32,112,111,115,105,116,105,111,110,44,32,108,115,117,112,112,111,114,116,44,32,119,97,114,112,102,97,99,116,111,114,44,10,32,32,101,110,101,114,103,121,44,32,116,111,114,112,101,100,111,101,115,44,32,115,104,105,101,108,100,115,44,32,107,108,105,110,103,111,110,115,44,32,116,105,109,101,46,0
sst_L_str_180:
        db 37,50,100,32,32,0
sst_L_str_181:
        db 37,99,32,0
sst_L_str_182:
        db 45,32,0
sst_L_str_183:
        db 32,83,116,97,114,100,97,116,101,32,32,32,32,32,32,37,46,49,102,0
sst_L_str_184:
        db 82,69,68,0
sst_L_str_185:
        db 71,82,69,69,78,0
sst_L_str_186:
        db 89,69,76,76,79,87,0
sst_L_str_187:
        db 68,79,67,75,69,68,0
sst_L_str_188:
        db 32,67,111,110,100,105,116,105,111,110,32,32,32,32,32,37,115,0
sst_L_str_189:
        db 44,32,67,76,79,65,75,69,68,0
sst_L_str_190:
        db 32,80,111,115,105,116,105,111,110,32,32,32,32,32,0
sst_L_str_191:
        db 32,76,105,102,101,32,83,117,112,112,111,114,116,32,32,0
sst_L_str_192:
        db 68,65,77,65,71,69,68,44,32,115,117,112,112,111,114,116,101,100,32,98,121,32,115,116,97,114,98,97,115,101,0
sst_L_str_193:
        db 68,65,77,65,71,69,68,44,32,114,101,115,101,114,118,101,115,61,37,52,46,50,102,0
sst_L_str_194:
        db 65,67,84,73,86,69,0
sst_L_str_195:
        db 32,87,97,114,112,32,70,97,99,116,111,114,32,32,32,37,46,49,102,0
sst_L_str_196:
        db 32,69,110,101,114,103,121,32,32,32,32,32,32,32,32,37,46,50,102,0
sst_L_str_197:
        db 32,84,111,114,112,101,100,111,101,115,32,32,32,32,32,37,100,0
sst_L_str_198:
        db 32,83,104,105,101,108,100,115,32,32,32,32,32,32,32,0
sst_L_str_199:
        db 68,65,77,65,71,69,68,44,0
sst_L_str_200:
        db 85,80,44,0
sst_L_str_201:
        db 68,79,87,78,44,0
sst_L_str_202:
        db 32,37,100,37,37,32,37,46,49,102,32,117,110,105,116,115,0
sst_L_str_203:
        db 32,75,108,105,110,103,111,110,115,32,76,101,102,116,32,37,100,0
sst_L_str_204:
        db 32,84,105,109,101,32,76,101,102,116,32,32,32,32,32,37,46,50,102,0
sst_L_str_205:
        db 67,79,77,80,85,84,69,82,32,68,65,77,65,71,69,68,44,32,85,83,69,32,65,32,80,79,67,75,69,84,32,67,65,76,67,85,76,65,84,79,82,46,0
sst_L_str_206:
        db 68,101,115,116,105,110,97,116,105,111,110,32,113,117,97,100,114,97,110,116,32,97,110,100,47,111,114,32,115,101,99,116,111,114,63,32,0
sst_L_str_207:
        db 65,110,115,119,101,114,32,34,110,111,34,32,105,102,32,121,111,117,32,100,111,110,39,116,32,107,110,111,119,32,116,104,101,32,118,97,108,117,101,58,0
sst_L_str_208:
        db 84,105,109,101,32,111,114,32,97,114,114,105,118,97,108,32,100,97,116,101,63,32,0
sst_L_str_209:
        db 87,101,39,108,108,32,110,101,118,101,114,32,109,97,107,101,32,105,116,44,32,115,105,114,46,0
sst_L_str_210:
        db 87,97,114,112,32,102,97,99,116,111,114,63,32,0
sst_L_str_211:
        db 67,97,112,116,97,105,110,44,32,99,101,114,116,97,105,110,108,121,32,121,111,117,32,99,97,110,32,103,105,118,101,32,109,101,32,111,110,101,32,111,102,32,116,104,101,115,101,46,0
sst_L_str_212:
        db 73,110,115,117,102,102,105,99,105,101,110,116,32,101,110,101,114,103,121,44,32,115,105,114,58,32,119,101,32,119,111,117,108,100,32,110,101,101,100,32,0
sst_L_str_213:
        db 32,117,110,105,116,115,46,0
sst_L_str_214:
        db 78,101,119,32,119,97,114,112,32,102,97,99,116,111,114,32,116,111,32,116,114,121,63,32,0
sst_L_str_215:
        db 66,117,116,32,105,102,32,121,111,117,32,108,111,119,101,114,32,121,111,117,114,32,115,104,105,101,108,100,115,44,0
sst_L_str_216:
        db 114,101,109,97,105,110,105,110,103,0
sst_L_str_217:
        db 82,101,109,97,105,110,105,110,103,0
sst_L_str_218:
        db 32,101,110,101,114,103,121,32,119,105,108,108,32,98,101,32,0
sst_L_str_219:
        db 65,110,100,32,119,101,32,119,105,108,108,32,97,114,114,105,118,101,32,97,116,32,115,116,97,114,100,97,116,101,32,0
sst_L_str_220:
        db 65,110,121,32,119,97,114,112,32,115,112,101,101,100,32,105,115,32,97,100,101,113,117,97,116,101,46,0
sst_L_str_221:
        db 77,105,110,105,109,117,109,32,119,97,114,112,32,110,101,101,100,101,100,32,105,115,32,0
sst_L_str_222:
        db 97,110,100,32,119,101,32,119,105,108,108,32,97,114,114,105,118,101,32,97,116,32,115,116,97,114,100,97,116,101,32,0
sst_L_str_223:
        db 85,110,102,111,114,116,117,110,97,116,101,108,121,44,32,116,104,101,32,70,101,100,101,114,97,116,105,111,110,32,119,105,108,108,32,98,101,32,100,101,115,116,114,111,121,101,100,32,98,121,32,116,104,101,110,46,0
sst_L_str_224:
        db 89,111,117,39,108,108,32,98,101,32,116,97,107,105,110,103,32,114,105,115,107,115,32,97,116,32,116,104,97,116,32,115,112,101,101,100,44,32,67,97,112,116,97,105,110,0
sst_L_str_225:
        db 84,104,101,32,115,116,97,114,98,97,115,101,32,116,104,101,114,101,32,119,105,108,108,32,98,101,32,100,101,115,116,114,111,121,101,100,32,98,121,32,116,104,101,110,46,0
sst_L_str_226:
        db 89,101,32,70,97,101,114,105,101,32,81,117,101,101,110,101,32,104,97,115,32,110,111,32,99,108,111,97,107,105,110,103,32,100,101,118,105,99,101,46,0
sst_L_str_227:
        db 111,110,0
sst_L_str_228:
        db 84,104,101,32,99,108,111,97,107,105,110,103,32,100,101,118,105,99,101,32,104,97,115,32,97,108,114,101,97,100,121,32,98,101,101,110,32,115,119,105,116,99,104,101,100,32,111,110,46,0
sst_L_str_229:
        db 111,102,102,0
sst_L_str_230:
        db 84,104,101,32,99,108,111,97,107,105,110,103,32,100,101,118,105,99,101,32,104,97,115,32,97,108,114,101,97,100,121,32,98,101,101,110,32,115,119,105,116,99,104,101,100,32,111,102,102,46,0
sst_L_str_231:
        db 83,119,105,116,99,104,32,99,108,111,97,107,105,110,103,32,100,101,118,105,99,101,32,111,110,63,0
sst_L_str_232:
        db 83,119,105,116,99,104,32,99,108,111,97,107,105,110,103,32,100,101,118,105,99,101,32,111,102,102,63,0
sst_L_str_233:
        db 83,112,111,99,107,45,32,34,67,97,112,116,97,105,110,44,32,116,104,101,32,84,114,101,97,116,121,32,111,102,32,65,108,103,101,114,111,110,32,105,115,32,105,110,32,101,102,102,101,99,116,46,10,32,32,32,65,114,101,32,121,111,117,32,115,117,114,101,32,116,104,105,115,32,105,115,32,119,105,115,101,63,34,0
sst_L_str_234:
        db 69,110,103,105,110,101,101,114,32,83,99,111,116,116,45,32,34,65,121,101,44,32,83,105,114,46,34,0
sst_L_str_235:
        db 84,104,101,32,82,111,109,117,108,97,110,32,115,104,105,112,32,100,105,115,99,111,118,101,114,115,32,121,111,117,32,97,114,101,32,98,114,101,97,107,105,110,103,32,116,104,101,32,84,114,101,97,116,121,32,111,102,32,65,108,103,101,114,111,110,33,0
sst_L_str_236:
        db 69,110,103,105,110,101,101,114,32,83,99,111,116,116,45,32,34,84,104,101,32,99,108,111,97,107,105,110,103,32,100,101,118,105,99,101,32,105,115,32,100,97,109,97,103,101,100,44,32,83,105,114,46,34,0
sst_L_str_237:
        db 89,111,117,32,99,97,110,110,111,116,32,99,108,111,97,107,32,119,104,105,108,101,32,100,111,99,107,101,100,46,0
sst_L_str_238:
        db 83,112,111,99,107,45,32,34,67,97,112,116,97,105,110,44,32,117,115,105,110,103,32,116,104,101,32,99,108,111,97,107,105,110,103,32,100,101,118,105,99,101,32,105,115,32,98,101,32,97,32,118,105,111,108,97,116,105,111,110,0
sst_L_str_239:
        db 32,32,111,102,32,116,104,101,32,84,114,101,97,116,121,32,111,102,32,65,108,103,101,114,111,110,46,32,67,111,110,115,105,100,101,114,105,110,103,32,116,104,101,32,97,108,116,101,114,110,97,116,105,118,101,115,44,0
sst_L_str_240:
        db 32,32,97,114,101,32,121,111,117,32,115,117,114,101,32,116,104,105,115,32,105,115,32,119,105,115,101,63,0
sst_L_str_241:
        db 69,110,103,105,110,101,101,114,32,83,99,111,116,116,45,32,34,84,104,101,32,99,108,111,97,107,105,110,103,32,100,101,118,105,99,101,32,104,97,115,32,98,101,101,110,32,101,110,103,97,103,101,100,44,32,83,105,114,46,34,0
sst_L_str_242:
        db 116,114,97,110,115,102,101,114,0
sst_L_str_243:
        db 83,104,105,101,108,100,115,32,100,97,109,97,103,101,100,32,97,110,100,32,100,111,119,110,46,0
sst_L_str_244:
        db 117,112,0
sst_L_str_245:
        db 100,111,119,110,0
sst_L_str_246:
        db 68,111,32,121,111,117,32,119,105,115,104,32,116,111,32,99,104,97,110,103,101,32,115,104,105,101,108,100,32,101,110,101,114,103,121,63,32,0
sst_L_str_247:
        db 69,110,101,114,103,121,32,116,111,32,116,114,97,110,115,102,101,114,32,116,111,32,115,104,105,101,108,100,115,45,32,0
sst_L_str_248:
        db 83,104,105,101,108,100,115,32,97,114,101,32,117,112,46,32,68,111,32,121,111,117,32,119,97,110,116,32,116,104,101,109,32,100,111,119,110,63,32,0
sst_L_str_249:
        db 83,104,105,101,108,100,115,32,97,114,101,32,100,111,119,110,46,32,68,111,32,121,111,117,32,119,97,110,116,32,116,104,101,109,32,117,112,63,32,0
sst_L_str_250:
        db 83,104,105,101,108,100,115,32,97,108,114,101,97,100,121,32,117,112,46,0
sst_L_str_251:
        db 83,104,105,101,108,100,115,32,114,97,105,115,101,100,46,0
sst_L_str_252:
        db 83,104,105,101,108,100,115,32,114,97,105,115,105,110,103,32,117,115,101,115,32,117,112,32,108,97,115,116,32,111,102,32,101,110,101,114,103,121,46,0
sst_L_str_253:
        db 83,104,105,101,108,100,115,32,97,108,114,101,97,100,121,32,100,111,119,110,46,0
sst_L_str_254:
        db 83,104,105,101,108,100,115,32,108,111,119,101,114,101,100,46,0
sst_L_str_255:
        db 73,110,115,117,102,102,105,99,105,101,110,116,32,115,104,105,112,32,101,110,101,114,103,121,46,0
sst_L_str_256:
        db 83,104,105,101,108,100,32,101,110,101,114,103,121,32,109,97,120,105,109,105,122,101,100,46,0
sst_L_str_257:
        db 69,120,99,101,115,115,32,101,110,101,114,103,121,32,114,101,113,117,101,115,116,101,100,32,114,101,116,117,114,110,101,100,32,116,111,32,115,104,105,112,32,101,110,101,114,103,121,0
sst_L_str_258:
        db 69,110,103,105,110,101,101,114,105,110,103,32,116,111,32,98,114,105,100,103,101,45,45,0
sst_L_str_259:
        db 32,32,83,99,111,116,116,32,104,101,114,101,46,32,80,111,119,101,114,32,99,105,114,99,117,105,116,32,112,114,111,98,108,101,109,44,32,67,97,112,116,97,105,110,46,0
sst_L_str_260:
        db 32,32,73,32,99,97,110,39,116,32,100,114,97,105,110,32,116,104,101,32,115,104,105,101,108,100,115,46,0
sst_L_str_261:
        db 65,108,108,32,115,104,105,101,108,100,32,101,110,101,114,103,121,32,116,114,97,110,115,102,101,114,114,101,100,32,116,111,32,115,104,105,112,46,0
sst_L_str_262:
        db 83,99,111,116,116,121,45,32,34,0
sst_L_str_263:
        db 84,114,97,110,115,102,101,114,114,105,110,103,32,101,110,101,114,103,121,32,116,111,32,115,104,105,101,108,100,115,46,34,0
sst_L_str_264:
        db 68,114,97,105,110,105,110,103,32,101,110,101,114,103,121,32,102,114,111,109,32,115,104,105,101,108,100,115,46,34,0
sst_L_str_265:
        db 42,42,42,82,69,68,32,65,76,69,82,84,33,32,32,82,69,68,32,65,76,69,82,84,33,0
sst_L_str_266:
        db 42,42,42,67,79,76,76,73,83,73,79,78,32,73,77,77,73,78,69,78,84,46,0
sst_L_str_267:
        db 32,114,97,109,109,101,100,32,98,121,32,0
sst_L_str_268:
        db 32,114,97,109,115,32,0
sst_L_str_269:
        db 32,40,111,114,105,103,105,110,97,108,32,112,111,115,105,116,105,111,110,41,0
sst_L_str_270:
        db 32,104,101,97,118,105,108,121,32,100,97,109,97,103,101,100,46,0
sst_L_str_271:
        db 42,42,42,83,105,99,107,98,97,121,32,114,101,112,111,114,116,115,32,0
sst_L_str_272:
        db 32,99,97,115,117,97,108,116,105,101,115,46,0
sst_L_str_273:
        db 32,32,32,0
sst_L_str_274:
        db 84,111,114,112,101,100,111,32,104,105,116,115,32,0
sst_L_str_275:
        db 32,117,115,101,115,32,97,110,116,105,45,112,104,111,116,111,110,32,100,101,118,105,99,101,59,0
sst_L_str_276:
        db 32,32,32,116,111,114,112,101,100,111,32,110,101,117,116,114,97,108,105,122,101,100,46,0
sst_L_str_277:
        db 32,100,97,109,97,103,101,100,32,98,117,116,32,110,111,116,32,100,101,115,116,114,111,121,101,100,46,0
sst_L_str_278:
        db 32,98,117,102,102,101,116,101,100,32,105,110,116,111,32,98,108,97,99,107,32,104,111,108,101,46,0
sst_L_str_279:
        db 32,100,97,109,97,103,101,100,45,45,0
sst_L_str_280:
        db 42,42,42,83,84,65,82,66,65,83,69,32,68,69,83,84,82,79,89,69,68,46,46,0
sst_L_str_281:
        db 32,100,101,115,116,114,111,121,101,100,46,0
sst_L_str_282:
        db 32,117,110,97,102,102,101,99,116,101,100,32,98,121,32,112,104,111,116,111,110,32,98,108,97,115,116,46,0
sst_L_str_283:
        db 65,65,65,65,73,73,73,73,69,69,69,69,69,69,69,69,65,65,65,65,65,65,65,65,85,85,85,85,85,71,71,71,71,71,72,72,72,72,72,72,72,72,72,72,72,72,33,33,33,0
sst_L_str_284:
        db 32,32,32,32,72,65,67,75,33,32,32,32,32,32,72,65,67,75,33,32,32,32,32,72,65,67,75,33,32,32,32,32,32,32,32,32,42,67,72,79,75,69,33,42,32,32,0
sst_L_str_285:
        db 77,114,46,32,83,112,111,99,107,45,0
sst_L_str_286:
        db 32,32,34,70,97,99,105,110,97,116,105,110,103,33,34,0
sst_L_str_287:
        db 32,115,119,97,108,108,111,119,115,32,116,111,114,112,101,100,111,46,0
sst_L_str_288:
        db 42,42,42,84,111,114,112,101,100,111,32,97,98,115,111,114,98,101,100,32,98,121,32,84,104,111,108,105,97,110,32,119,101,98,46,0
sst_L_str_289:
        db 32,115,117,114,118,105,118,101,115,32,112,104,111,116,111,110,32,98,108,97,115,116,46,0
sst_L_str_290:
        db 32,100,105,115,97,112,112,101,97,114,115,46,0
sst_L_str_291:
        db 68,111,110,39,116,32,107,110,111,119,32,104,111,119,32,116,111,32,104,97,110,100,108,101,32,99,111,108,108,105,115,105,111,110,32,119,105,116,104,32,0
sst_L_str_292:
        db 32,100,105,115,112,108,97,99,101,100,32,98,121,32,98,108,97,115,116,32,116,111,0
sst_L_str_293:
        db 84,111,114,112,101,100,111,32,109,105,115,115,101,100,46,0
sst_L_str_294:
        db 42,42,42,84,79,82,80,69,68,79,32,73,78,67,79,77,73,78,71,0
sst_L_str_295:
        db 32,70,114,111,109,32,0
sst_L_str_296:
        db 45,45,0
sst_L_str_297:
        db 32,117,110,105,116,32,104,105,116,0
sst_L_str_298:
        db 32,111,110,32,116,104,101,32,0
sst_L_str_299:
        db 32,102,114,111,109,32,0
sst_L_str_300:
        db 72,105,116,32,37,103,32,101,110,101,114,103,121,32,37,103,10,0
sst_L_str_301:
        db 42,42,42,69,110,101,109,105,101,115,32,100,101,99,105,100,101,32,97,103,97,105,110,115,116,32,97,116,116,97,99,107,105,110,103,32,121,111,117,114,32,115,104,105,112,46,0
sst_L_str_302:
        db 69,110,101,109,121,32,97,116,116,97,99,107,32,114,101,100,117,99,101,115,32,115,104,105,101,108,100,32,115,116,114,101,110,103,116,104,32,116,111,32,0
sst_L_str_303:
        db 69,110,101,114,103,121,32,108,101,102,116,32,0
sst_L_str_304:
        db 32,32,32,32,115,104,105,101,108,100,115,32,0
sst_L_str_305:
        db 117,112,44,32,0
sst_L_str_306:
        db 100,111,119,110,44,32,0
sst_L_str_307:
        db 100,97,109,97,103,101,100,44,32,0
sst_L_str_308:
        db 37,32,32,32,116,111,114,112,101,100,111,101,115,32,108,101,102,116,32,0
sst_L_str_309:
        db 77,99,32,67,111,121,45,32,32,34,83,105,99,107,98,97,121,32,116,111,32,98,114,105,100,103,101,46,32,32,87,101,32,115,117,102,102,101,114,101,100,32,0
sst_L_str_310:
        db 32,99,97,115,117,97,108,116,105,101,115,0
sst_L_str_311:
        db 32,32,32,105,110,32,116,104,97,116,32,108,97,115,116,32,97,116,116,97,99,107,46,34,0
sst_L_str_312:
        db 80,104,111,116,111,110,32,116,117,98,101,115,32,100,97,109,97,103,101,100,46,0
sst_L_str_313:
        db 78,111,32,116,111,114,112,101,100,111,101,115,32,108,101,102,116,46,0
sst_L_str_314:
        db 32,116,111,114,112,101,100,111,101,115,32,108,101,102,116,46,0
sst_L_str_315:
        db 78,117,109,98,101,114,32,111,102,32,116,111,114,112,101,100,111,101,115,32,116,111,32,102,105,114,101,45,32,0
sst_L_str_316:
        db 77,97,120,105,109,117,109,32,111,102,32,51,32,116,111,114,112,101,100,111,101,115,32,112,101,114,32,98,117,114,115,116,46,0
sst_L_str_317:
        db 84,97,114,103,101,116,32,115,101,99,116,111,114,32,102,111,114,32,116,111,114,112,101,100,111,32,110,117,109,98,101,114,0
sst_L_str_318:
        db 42,42,42,84,79,82,80,69,68,79,32,78,85,77,66,69,82,0
sst_L_str_319:
        db 32,77,73,83,70,73,82,69,83,46,0
sst_L_str_320:
        db 42,42,42,84,79,82,80,69,68,79,32,77,73,83,70,73,82,69,83,46,0
sst_L_str_321:
        db 32,32,82,101,109,97,105,110,100,101,114,32,111,102,32,98,117,114,115,116,32,97,98,111,114,116,101,100,46,0
sst_L_str_322:
        db 42,42,42,80,104,111,116,111,110,32,116,117,98,101,115,32,100,97,109,97,103,101,100,32,98,121,32,109,105,115,102,105,114,101,46,0
sst_L_str_323:
        db 84,114,97,99,107,32,102,111,114,32,116,111,114,112,101,100,111,32,110,117,109,98,101,114,0
sst_L_str_324:
        db 45,32,32,32,0
sst_L_str_325:
        db 84,111,114,112,101,100,111,32,116,114,97,99,107,45,32,0
sst_L_str_326:
        db 80,104,97,115,101,114,115,32,99,97,110,39,116,32,98,101,32,102,105,114,101,100,32,116,104,114,111,117,103,104,32,98,97,115,101,32,115,104,105,101,108,100,115,46,0
sst_L_str_327:
        db 80,104,97,115,101,114,32,99,111,110,116,114,111,108,32,100,97,109,97,103,101,100,46,0
sst_L_str_328:
        db 72,105,103,104,32,115,112,101,101,100,32,115,104,105,101,108,100,32,99,111,110,116,114,111,108,32,100,97,109,97,103,101,100,46,0
sst_L_str_329:
        db 73,110,115,117,102,102,105,99,105,101,110,116,32,101,110,101,114,103,121,32,116,111,32,97,99,116,105,118,97,116,101,32,104,105,103,104,45,115,112,101,101,100,32,115,104,105,101,108,100,32,99,111,110,116,114,111,108,46,0
sst_L_str_330:
        db 87,101,97,112,111,110,115,32,79,102,102,105,99,101,114,32,83,117,108,117,45,32,32,34,72,105,103,104,45,115,112,101,101,100,32,115,104,105,101,108,100,32,99,111,110,116,114,111,108,32,101,110,97,98,108,101,100,44,32,115,105,114,46,34,0
sst_L_str_331:
        db 109,97,110,117,97,108,0
sst_L_str_332:
        db 84,104,101,114,101,32,105,115,32,110,111,32,101,110,101,109,121,32,112,114,101,115,101,110,116,32,116,111,32,115,101,108,101,99,116,46,0
sst_L_str_333:
        db 97,117,116,111,109,97,116,105,99,0
sst_L_str_334:
        db 69,110,101,114,103,121,32,119,105,108,108,32,98,101,32,101,120,112,101,110,100,101,100,32,105,110,116,111,32,115,112,97,99,101,46,0
sst_L_str_335:
        db 77,97,110,117,97,108,32,111,114,32,97,117,116,111,109,97,116,105,99,63,32,0
sst_L_str_336:
        db 80,104,97,115,101,114,115,32,108,111,99,107,101,100,32,111,110,32,116,97,114,103,101,116,46,32,69,110,101,114,103,121,32,97,118,97,105,108,97,98,108,101,32,61,0
sst_L_str_337:
        db 85,110,105,116,115,32,116,111,32,102,105,114,101,61,0
sst_L_str_338:
        db 69,110,101,114,103,121,32,97,118,97,105,108,97,98,108,101,61,32,0
sst_L_str_339:
        db 42,42,42,32,84,104,111,108,105,97,110,32,119,101,98,32,97,98,115,111,114,98,115,32,0
sst_L_str_340:
        db 101,120,99,101,115,115,32,0
sst_L_str_341:
        db 112,104,97,115,101,114,32,101,110,101,114,103,121,46,0
sst_L_str_342:
        db 32,101,120,112,101,110,100,101,100,32,111,110,32,101,109,112,116,121,32,115,112,97,99,101,46,0
sst_L_str_343:
        db 66,97,116,116,108,101,32,99,111,109,112,117,116,101,114,32,100,97,109,97,103,101,100,44,32,109,97,110,117,97,108,32,102,105,108,101,32,111,110,108,121,46,0
sst_L_str_344:
        db 45,45,45,87,79,82,75,73,78,71,45,45,45,0
sst_L_str_345:
        db 83,104,111,114,116,45,114,97,110,103,101,45,115,101,110,115,111,114,115,45,100,97,109,97,103,101,100,0
sst_L_str_346:
        db 73,110,115,117,102,102,105,99,105,101,110,116,45,100,97,116,97,45,102,111,114,45,97,117,116,111,109,97,116,105,99,45,112,104,97,115,101,114,45,102,105,114,101,0
sst_L_str_347:
        db 77,97,110,117,97,108,45,102,105,114,101,45,109,117,115,116,45,98,101,45,117,115,101,100,0
sst_L_str_348:
        db 32,99,97,110,39,116,32,98,101,32,108,111,99,97,116,101,100,32,119,105,116,104,111,117,116,32,115,104,111,114,116,32,114,97,110,103,101,32,115,99,97,110,46,0
sst_L_str_349:
        db 40,0
sst_L_str_350:
        db 41,32,32,0
sst_L_str_351:
        db 117,110,105,116,115,32,116,111,32,102,105,114,101,32,97,116,32,0
sst_L_str_352:
        db 45,32,32,0
sst_L_str_353:
        db 65,118,97,105,108,97,98,108,101,32,101,110,101,114,103,121,32,101,120,99,101,101,100,101,100,32,45,45,32,116,114,121,32,97,103,97,105,110,46,0
sst_L_str_354:
        db 83,117,108,117,45,32,32,34,83,105,114,44,32,116,104,101,32,104,105,103,104,45,115,112,101,101,100,32,115,104,105,101,108,100,32,99,111,110,116,114,111,108,32,104,97,115,32,109,97,108,102,117,110,99,116,105,111,110,101,100,32,46,32,46,32,46,0
sst_L_str_355:
        db 32,32,32,32,32,32,32,32,32,67,76,73,67,75,32,32,32,67,76,73,67,75,32,32,32,80,79,80,32,32,46,32,46,32,46,0
sst_L_str_356:
        db 32,78,111,32,32,114,101,115,112,111,110,115,101,44,32,115,105,114,33,0
sst_L_str_357:
        db 32,117,110,105,116,32,104,105,116,32,111,110,32,0
sst_L_str_358:
        db 86,101,114,121,32,115,109,97,108,108,32,104,105,116,32,111,110,32,0
sst_L_str_359:
        db 42,42,42,77,114,46,32,83,112,111,99,107,45,32,32,34,67,97,112,116,97,105,110,44,32,116,104,101,32,118,101,115,115,101,108,32,97,116,0
sst_L_str_360:
        db 32,32,32,104,97,115,32,106,117,115,116,32,108,111,115,116,32,105,116,115,32,102,105,114,101,112,111,119,101,114,46,34,0
sst_L_str_361:
        db 83,101,99,117,114,105,116,121,32,114,101,112,111,114,116,115,32,116,104,101,32,98,114,105,103,32,105,115,32,97,108,114,101,97,100,121,32,102,117,108,108,46,10,0
sst_L_str_362:
        db 85,104,117,114,97,45,32,34,87,101,32,104,97,118,101,32,110,111,32,115,117,98,115,112,97,99,101,32,114,97,100,105,111,32,99,111,109,109,117,110,105,99,97,116,105,111,110,44,32,115,105,114,46,34,10,0
sst_L_str_363:
        db 83,99,111,116,116,121,45,32,34,84,114,97,110,115,112,111,114,116,101,114,32,100,97,109,97,103,101,100,44,32,115,105,114,46,34,10,0
sst_L_str_364:
        db 85,104,117,114,97,45,32,34,71,101,116,116,105,110,103,32,110,111,32,114,101,115,112,111,110,115,101,44,32,115,105,114,46,34,10,0
sst_L_str_365:
        db 75,108,105,110,103,111,110,32,99,97,112,116,97,105,110,32,97,116,32,37,100,44,37,100,32,115,117,114,114,101,110,100,101,114,115,10,0
sst_L_str_366:
        db 37,100,32,75,108,105,110,103,111,110,115,32,99,111,109,109,105,116,32,115,117,105,99,105,100,101,32,114,97,116,104,101,114,32,116,104,97,110,32,98,101,32,116,97,107,101,110,32,99,97,112,116,105,118,101,10,0
sst_L_str_367:
        db 37,100,32,75,108,105,110,103,111,110,115,32,100,105,101,32,98,101,99,97,117,115,101,32,116,104,101,114,101,32,105,115,32,110,111,32,114,111,111,109,32,102,111,114,32,116,104,101,109,32,105,110,32,116,104,101,32,98,114,105,103,46,10,0
sst_L_str_368:
        db 37,100,32,99,97,112,116,105,118,101,115,32,116,97,107,101,110,10,0
sst_L_str_369:
        db 70,97,116,32,99,104,97,110,99,101,44,32,99,97,112,116,97,105,110,10,0
sst_L_str_370:
        db 83,85,76,85,45,32,34,76,101,97,118,105,110,103,32,115,116,97,110,100,97,114,100,32,111,114,98,105,116,46,34,0
sst_L_str_371:
        db 10,89,79,85,32,72,65,86,69,32,65,84,84,69,77,80,84,69,68,32,84,79,32,67,82,79,83,83,32,84,72,69,32,78,69,71,65,84,73,86,69,32,69,78,69,82,71,89,32,66,65,82,82,73,69,82,10,65,84,32,84,72,69,32,69,68,71,69,32,79,70,32,84,72,69,32,71,65,76,65,88,89,46,32,32,84,72,69,32,84,72,73,82,68,32,84,73,77,69,32,89,79,85,32,84,82,89,32,84,72,73,83,44,10,89,79,85,32,87,73,76,76,32,66,69,32,68,69,83,84,82,79,89,69,68,46,10,0
sst_L_str_372:
        db 10,69,110,116,101,114,105,110,103,0
sst_L_str_373:
        db 40,78,101,103,97,116,105,118,101,32,101,110,101,114,103,121,32,98,97,114,114,105,101,114,32,100,105,115,116,117,114,98,115,32,113,117,97,100,114,97,110,116,46,41,0
sst_L_str_374:
        db 32,112,117,108,108,101,100,32,105,110,116,111,32,98,108,97,99,107,32,104,111,108,101,32,97,116,0
sst_L_str_375:
        db 32,101,110,99,111,117,110,116,101,114,115,32,84,104,111,108,105,97,110,32,119,101,98,32,97,116,0
sst_L_str_376:
        db 32,98,108,111,99,107,101,100,32,98,121,32,111,98,106,101,99,116,32,97,116,0
sst_L_str_377:
        db 59,0
sst_L_str_378:
        db 69,109,101,114,103,101,110,99,121,32,115,116,111,112,32,114,101,113,117,105,114,101,100,32,0
sst_L_str_379:
        db 32,117,110,105,116,115,32,111,102,32,101,110,101,114,103,121,46,0
sst_L_str_380:
        db 65,108,114,101,97,100,121,32,100,111,99,107,101,100,46,0
sst_L_str_381:
        db 89,111,117,32,109,117,115,116,32,102,105,114,115,116,32,108,101,97,118,101,32,115,116,97,110,100,97,114,100,32,111,114,98,105,116,46,0
sst_L_str_382:
        db 32,110,111,116,32,97,100,106,97,99,101,110,116,32,116,111,32,98,97,115,101,46,0
sst_L_str_383:
        db 89,111,117,32,99,97,110,110,111,116,32,100,111,99,107,32,119,104,105,108,101,32,99,108,111,97,107,101,100,46,0
sst_L_str_384:
        db 68,111,99,107,101,100,46,0
sst_L_str_385:
        db 37,100,32,99,97,112,116,117,114,101,100,32,75,108,105,110,103,111,110,115,32,116,114,97,110,115,102,101,114,114,101,100,32,116,111,32,98,97,115,101,46,10,0
sst_L_str_386:
        db 76,116,46,32,85,104,117,114,97,45,32,34,67,97,112,116,97,105,110,44,32,97,110,32,105,109,112,111,114,116,97,110,116,32,109,101,115,115,97,103,101,32,102,114,111,109,32,116,104,101,32,115,116,97,114,98,97,115,101,58,34,0
sst_L_str_387:
        db 69,110,103,105,110,101,101,114,32,83,99,111,116,116,45,32,34,84,104,101,32,105,109,112,117,108,115,101,32,101,110,103,105,110,101,115,32,97,114,101,32,100,97,109,97,103,101,100,44,32,83,105,114,46,34,0
sst_L_str_388:
        db 70,105,114,115,116,32,79,102,102,105,99,101,114,32,83,112,111,99,107,45,32,34,67,97,112,116,97,105,110,44,32,116,104,101,32,105,109,112,117,108,115,101,32,101,110,103,105,110,101,115,0
sst_L_str_389:
        db 114,101,113,117,105,114,101,32,50,48,46,48,32,117,110,105,116,115,32,116,111,32,101,110,103,97,103,101,44,32,112,108,117,115,32,49,48,48,46,48,32,117,110,105,116,115,32,112,101,114,0
sst_L_str_390:
        db 113,117,97,100,114,97,110,116,46,32,32,87,101,32,99,97,110,32,103,111,44,32,116,104,101,114,101,102,111,114,101,44,32,97,32,109,97,120,105,109,117,109,32,111,102,32,0
sst_L_str_391:
        db 32,113,117,97,100,114,97,110,116,115,46,34,0
sst_L_str_392:
        db 113,117,97,100,114,97,110,116,46,32,32,84,104,101,121,32,97,114,101,44,32,116,104,101,114,101,102,111,114,101,44,32,117,115,101,108,101,115,115,46,34,0
sst_L_str_393:
        db 70,105,114,115,116,32,79,102,102,105,99,101,114,32,83,112,111,99,107,45,32,34,67,97,112,116,97,105,110,44,32,111,117,114,32,115,112,101,101,100,32,117,110,100,101,114,32,105,109,112,117,108,115,101,0
sst_L_str_394:
        db 112,111,119,101,114,32,105,115,32,111,110,108,121,32,48,46,57,53,32,115,101,99,116,111,114,115,32,112,101,114,32,115,116,97,114,100,97,116,101,46,32,65,114,101,32,121,111,117,32,115,117,114,101,0
sst_L_str_395:
        db 119,101,32,100,97,114,101,32,115,112,101,110,100,32,116,104,101,32,116,105,109,101,63,34,0
sst_L_str_396:
        db 69,110,103,105,110,101,101,114,32,83,99,111,116,116,45,32,34,84,104,101,32,119,97,114,112,32,101,110,103,105,110,101,115,32,99,97,110,32,98,101,116,116,101,114,32,110,111,116,32,98,101,32,117,115,101,100,32,119,104,105,108,101,32,99,108,111,97,107,101,100,44,32,83,105,114,46,34,0
sst_L_str_397:
        db 69,110,103,105,110,101,101,114,32,83,99,111,116,116,45,32,34,84,104,101,32,119,97,114,112,32,101,110,103,105,110,101,115,32,97,114,101,32,100,97,109,97,103,101,100,44,32,83,105,114,46,34,0
sst_L_str_398:
        db 69,110,103,105,110,101,101,114,32,83,99,111,116,116,45,32,34,83,111,114,114,121,44,32,67,97,112,116,97,105,110,46,32,85,110,116,105,108,32,116,104,105,115,32,100,97,109,97,103,101,0
sst_L_str_399:
        db 32,32,105,115,32,114,101,112,97,105,114,101,100,44,32,73,32,99,97,110,32,111,110,108,121,32,103,105,118,101,32,121,111,117,32,119,97,114,112,32,52,46,34,0
sst_L_str_400:
        db 87,101,32,99,97,110,39,116,32,100,111,32,105,116,44,32,67,97,112,116,97,105,110,46,32,87,101,32,104,97,118,101,110,39,116,32,116,104,101,32,101,110,101,114,103,121,46,0
sst_L_str_401:
        db 87,101,32,104,97,118,101,110,39,116,32,116,104,101,32,101,110,101,114,103,121,44,32,98,117,116,32,119,101,32,99,111,117,108,100,32,100,111,32,105,116,32,97,116,32,119,97,114,112,32,0
sst_L_str_402:
        db 44,10,105,102,32,121,111,117,39,108,108,32,108,111,119,101,114,32,116,104,101,32,115,104,105,101,108,100,115,46,0
sst_L_str_403:
        db 87,101,32,104,97,118,101,110,39,116,32,116,104,101,32,101,110,101,114,103,121,32,116,111,32,103,111,32,116,104,97,116,32,102,97,114,32,119,105,116,104,32,116,104,101,32,115,104,105,101,108,100,115,32,117,112,46,0
sst_L_str_404:
        db 70,105,114,115,116,32,79,102,102,105,99,101,114,32,83,112,111,99,107,45,32,34,67,97,112,116,97,105,110,44,32,73,32,99,111,109,112,117,116,101,32,116,104,97,116,32,115,117,99,104,0
sst_L_str_405:
        db 32,32,97,32,116,114,105,112,32,119,111,117,108,100,32,114,101,113,117,105,114,101,32,97,112,112,114,111,120,105,109,97,116,101,108,121,32,0
sst_L_str_406:
        db 32,112,101,114,99,101,110,116,32,111,102,32,111,117,114,0
sst_L_str_407:
        db 32,32,114,101,109,97,105,110,105,110,103,32,116,105,109,101,46,32,32,65,114,101,32,121,111,117,32,115,117,114,101,32,116,104,105,115,32,105,115,32,119,105,115,101,63,34,0
sst_L_str_408:
        db 32,32,83,99,111,116,116,32,104,101,114,101,46,32,32,84,104,101,32,119,97,114,112,32,101,110,103,105,110,101,115,32,97,114,101,32,100,97,109,97,103,101,100,46,0
sst_L_str_409:
        db 32,32,87,101,39,108,108,32,104,97,118,101,32,116,111,32,114,101,100,117,99,101,32,115,112,101,101,100,32,116,111,32,119,97,114,112,32,52,46,0
sst_L_str_410:
        db 87,97,114,112,32,102,97,99,116,111,114,45,0
sst_L_str_411:
        db 87,97,114,112,32,101,110,103,105,110,101,115,32,105,110,111,112,101,114,97,116,105,118,101,46,0
sst_L_str_412:
        db 69,110,103,105,110,101,101,114,32,83,99,111,116,116,45,32,34,73,39,109,32,100,111,105,110,103,32,109,121,32,98,101,115,116,44,32,67,97,112,116,97,105,110,44,10,32,32,98,117,116,32,114,105,103,104,116,32,110,111,119,32,119,101,32,99,97,110,32,111,110,108,121,32,103,111,32,119,97,114,112,32,52,46,34,0
sst_L_str_413:
        db 72,101,108,109,115,109,97,110,32,83,117,108,117,45,32,34,79,117,114,32,116,111,112,32,115,112,101,101,100,32,105,115,32,119,97,114,112,32,49,48,44,32,67,97,112,116,97,105,110,46,34,0
sst_L_str_414:
        db 72,101,108,109,115,109,97,110,32,83,117,108,117,45,32,34,87,101,32,99,97,110,39,116,32,103,111,32,98,101,108,111,119,32,119,97,114,112,32,49,44,32,67,97,112,116,97,105,110,46,34,0
sst_L_str_415:
        db 72,101,108,109,115,109,97,110,32,83,117,108,117,45,32,34,87,97,114,112,32,102,97,99,116,111,114,32,0
sst_L_str_416:
        db 44,32,67,97,112,116,97,105,110,46,34,0
sst_L_str_417:
        db 69,110,103,105,110,101,101,114,32,83,99,111,116,116,45,32,34,65,121,101,44,32,98,117,116,32,111,117,114,32,109,97,120,105,109,117,109,32,115,97,102,101,32,115,112,101,101,100,32,105,115,32,119,97,114,112,32,54,46,34,0
sst_L_str_418:
        db 69,110,103,105,110,101,101,114,32,83,99,111,116,116,45,32,34,65,121,101,44,32,67,97,112,116,97,105,110,44,32,119,101,39,108,108,32,116,114,121,32,105,116,46,34,0
sst_L_str_419:
        db 69,110,103,105,110,101,101,114,32,83,99,111,116,116,45,32,34,65,121,101,44,32,67,97,112,116,97,105,110,44,32,98,117,116,32,111,117,114,32,101,110,103,105,110,101,115,32,109,97,121,32,110,111,116,32,116,97,107,101,32,105,116,46,34,0
sst_L_str_420:
        db 83,99,111,116,116,121,32,114,117,115,104,101,115,32,116,111,32,116,104,101,32,116,114,97,110,115,112,111,114,116,101,114,32,99,111,110,116,114,111,108,115,46,0
sst_L_str_421:
        db 66,117,116,32,119,105,116,104,32,116,104,101,32,115,104,105,101,108,100,115,32,117,112,32,105,116,39,115,32,104,111,112,101,108,101,115,115,46,0
sst_L_str_422:
        db 72,105,115,32,100,101,115,112,101,114,97,116,101,32,97,116,116,101,109,112,116,32,116,111,32,114,101,115,99,117,101,32,121,111,117,32,46,32,46,32,46,0
sst_L_str_423:
        db 102,97,105,108,115,46,0
sst_L_str_424:
        db 83,85,67,67,69,69,68,83,33,0
sst_L_str_425:
        db 84,104,101,32,99,114,121,115,116,97,108,115,32,109,105,110,101,100,32,119,101,114,101,32,0
sst_L_str_426:
        db 108,111,115,116,46,0
sst_L_str_427:
        db 115,97,118,101,100,46,0
sst_L_str_428:
        db 84,104,101,32,0
sst_L_str_429:
        db 32,104,97,115,32,115,116,111,112,112,101,100,32,105,110,32,97,32,113,117,97,100,114,97,110,116,32,99,111,110,116,97,105,110,105,110,103,0
sst_L_str_430:
        db 32,32,32,97,32,115,117,112,101,114,110,111,118,97,46,0
sst_L_str_431:
        db 42,42,42,69,109,101,114,103,101,110,99,121,32,97,117,116,111,109,97,116,105,99,32,111,118,101,114,114,105,100,101,32,97,116,116,101,109,112,116,115,32,116,111,32,104,117,114,108,32,0
sst_L_str_432:
        db 115,97,102,101,108,121,32,111,117,116,32,111,102,32,113,117,97,100,114,97,110,116,46,0
sst_L_str_433:
        db 87,97,114,112,32,101,110,103,105,110,101,115,32,100,97,109,97,103,101,100,46,0
sst_L_str_434:
        db 87,97,114,112,32,102,97,99,116,111,114,32,115,101,116,32,116,111,32,0
sst_L_str_435:
        db 73,110,115,117,102,102,105,99,105,101,110,116,32,101,110,101,114,103,121,32,116,111,32,108,101,97,118,101,32,113,117,97,100,114,97,110,116,46,0
sst_L_str_436:
        db 42,42,42,84,73,77,69,32,87,65,82,80,32,69,78,84,69,82,69,68,46,0
sst_L_str_437:
        db 89,111,117,32,97,114,101,32,116,114,97,118,101,108,105,110,103,32,98,97,99,107,119,97,114,100,115,32,105,110,32,116,105,109,101,32,0
sst_L_str_438:
        db 32,115,116,97,114,100,97,116,101,115,46,0
sst_L_str_439:
        db 67,104,101,99,107,111,118,45,32,32,34,83,101,99,117,114,105,116,121,32,114,101,112,111,114,116,115,32,116,104,101,32,71,97,108,105,108,101,111,32,104,97,115,32,100,105,115,97,112,112,101,97,114,101,100,44,32,83,105,114,33,0
sst_L_str_440:
        db 67,104,101,99,107,111,118,45,32,32,34,83,101,99,117,114,105,116,121,32,114,101,112,111,114,116,115,32,116,104,101,32,71,97,108,105,108,101,111,32,104,97,115,32,114,101,97,112,112,101,97,114,101,100,32,105,110,32,116,104,101,32,100,111,99,107,33,34,0
sst_L_str_441:
        db 83,112,111,99,107,32,104,97,115,32,114,101,99,111,110,115,116,114,117,99,116,101,100,32,97,32,99,111,114,114,101,99,116,32,115,116,97,114,32,99,104,97,114,116,32,102,114,111,109,32,109,101,109,111,114,121,0
sst_L_str_442:
        db 89,111,117,32,97,114,101,32,116,114,97,118,101,108,105,110,103,32,102,111,114,119,97,114,100,32,105,110,32,116,105,109,101,32,0
sst_L_str_443:
        db 69,110,103,105,110,101,101,114,32,83,99,111,116,116,45,32,34,87,101,32,104,97,118,101,32,110,111,32,109,111,114,101,32,100,101,101,112,32,115,112,97,99,101,32,112,114,111,98,101,115,44,32,83,105,114,46,34,0
sst_L_str_444:
        db 89,101,32,70,97,101,114,105,101,32,81,117,101,101,110,101,32,104,97,115,32,110,111,32,100,101,101,112,32,115,112,97,99,101,32,112,114,111,98,101,115,46,0
sst_L_str_445:
        db 69,110,103,105,110,101,101,114,32,83,99,111,116,116,45,32,34,84,104,101,32,112,114,111,98,101,32,108,97,117,110,99,104,101,114,32,105,115,32,100,97,109,97,103,101,100,44,32,83,105,114,46,34,0
sst_L_str_446:
        db 85,104,117,114,97,45,32,34,84,104,101,32,112,114,101,118,105,111,117,115,32,112,114,111,98,101,32,105,115,32,115,116,105,108,108,32,114,101,112,111,114,116,105,110,103,32,100,97,116,97,44,32,83,105,114,46,34,0
sst_L_str_447:
        db 83,112,111,99,107,45,32,32,34,82,101,99,111,114,100,115,32,115,104,111,119,32,116,104,101,32,112,114,101,118,105,111,117,115,32,112,114,111,98,101,32,104,97,115,32,110,111,116,32,121,101,116,0
sst_L_str_448:
        db 32,32,32,114,101,97,99,104,101,100,32,105,116,115,32,100,101,115,116,105,110,97,116,105,111,110,46,34,0
sst_L_str_449:
        db 32,112,114,111,98,101,32,108,101,102,116,46,0
sst_L_str_450:
        db 32,112,114,111,98,101,115,32,108,101,102,116,46,0
sst_L_str_451:
        db 65,114,101,32,121,111,117,32,115,117,114,101,32,121,111,117,32,119,97,110,116,32,116,111,32,102,105,114,101,32,97,32,112,114,111,98,101,63,32,0
sst_L_str_452:
        db 97,114,109,101,100,0
sst_L_str_453:
        db 65,114,109,32,78,79,86,65,77,65,88,32,119,97,114,104,101,97,100,63,0
sst_L_str_454:
        db 69,110,115,105,103,110,32,67,104,101,107,111,118,45,32,32,34,84,104,101,32,100,101,101,112,32,115,112,97,99,101,32,112,114,111,98,101,32,105,115,32,108,97,117,110,99,104,101,100,44,32,67,97,112,116,97,105,110,46,34,0
sst_L_str_455:
        db 76,116,46,32,85,104,117,114,97,45,32,32,34,66,117,116,32,67,97,112,116,97,105,110,44,32,119,101,39,114,101,32,97,108,114,101,97,100,121,32,100,111,99,107,101,100,46,34,0
sst_L_str_456:
        db 83,117,98,115,112,97,99,101,32,114,97,100,105,111,32,100,97,109,97,103,101,100,46,0
sst_L_str_457:
        db 76,116,46,32,85,104,117,114,97,45,32,32,34,67,97,112,116,97,105,110,44,32,73,39,109,32,110,111,116,32,103,101,116,116,105,110,103,32,97,110,121,32,114,101,115,112,111,110,115,101,32,102,114,111,109,32,83,116,97,114,98,97,115,101,46,34,0
sst_L_str_458:
        db 89,111,117,32,109,117,115,116,32,98,101,32,97,98,111,97,114,100,32,116,104,101,32,0
sst_L_str_459:
        db 83,116,97,114,98,97,115,101,32,105,110,0
sst_L_str_460:
        db 32,114,101,115,112,111,110,100,115,45,45,0
sst_L_str_461:
        db 32,100,101,109,97,116,101,114,105,97,108,105,122,101,115,46,0
sst_L_str_462:
        db 49,115,116,0
sst_L_str_463:
        db 50,110,100,0
sst_L_str_464:
        db 51,114,100,0
sst_L_str_465:
        db 32,97,116,116,101,109,112,116,32,116,111,32,114,101,45,109,97,116,101,114,105,97,108,105,122,101,32,0
sst_L_str_466:
        db 32,46,32,46,32,46,32,46,32,46,32,0
sst_L_str_467:
        db 115,117,99,99,101,101,100,115,46,0
sst_L_str_468:
        db 76,116,46,32,85,104,117,114,97,45,32,32,34,67,97,112,116,97,105,110,44,32,119,101,32,109,97,100,101,32,105,116,33,34,0
sst_L_str_469:
        db 76,116,46,32,85,104,117,114,97,45,32,34,67,97,112,116,97,105,110,44,32,116,104,101,32,115,117,98,45,115,112,97,99,101,32,114,97,100,105,111,32,105,115,32,119,111,114,107,105,110,103,32,97,110,100,0
sst_L_str_470:
        db 32,32,32,115,117,114,118,101,105,108,108,97,110,99,101,32,114,101,112,111,114,116,115,32,97,114,101,32,99,111,109,105,110,103,32,105,110,46,0
sst_L_str_471:
        db 32,32,32,84,104,101,32,115,116,97,114,32,99,104,97,114,116,32,105,115,32,110,111,119,32,117,112,32,116,111,32,100,97,116,101,46,34,0
sst_L_str_472:
        db 32,99,97,117,103,104,116,32,105,110,32,108,111,110,103,32,114,97,110,103,101,32,116,114,97,99,116,111,114,32,98,101,97,109,45,45,0
sst_L_str_473:
        db 71,97,108,105,108,101,111,44,32,108,101,102,116,32,111,110,32,116,104,101,32,112,108,97,110,101,116,32,115,117,114,102,97,99,101,44,32,105,115,32,99,97,112,116,117,114,101,100,0
sst_L_str_474:
        db 98,121,32,97,108,105,101,110,115,32,97,110,100,32,109,97,100,101,32,105,110,116,111,32,97,32,102,108,121,105,110,103,32,77,99,68,111,110,97,108,100,39,115,46,0
sst_L_str_475:
        db 71,97,108,105,108,101,111,44,32,108,101,102,116,32,111,110,32,116,104,101,32,112,108,97,110,101,116,32,115,117,114,102,97,99,101,44,32,105,115,32,119,101,108,108,32,104,105,100,100,101,110,46,0
sst_L_str_476:
        db 32,105,115,32,112,117,108,108,101,100,32,116,111,0
sst_L_str_477:
        db 44,32,0
sst_L_str_478:
        db 40,82,101,109,97,105,110,100,101,114,32,111,102,32,114,101,115,116,47,114,101,112,97,105,114,32,112,101,114,105,111,100,32,99,97,110,99,101,108,108,101,100,46,41,0
sst_L_str_479:
        db 40,83,104,105,101,108,100,115,32,110,111,116,32,99,117,114,114,101,110,116,108,121,32,117,115,101,97,98,108,101,46,41,0
sst_L_str_480:
        db 76,116,46,32,85,104,117,114,97,45,32,32,34,67,97,112,116,97,105,110,44,32,116,104,101,32,115,116,97,114,98,97,115,101,32,105,110,0
sst_L_str_481:
        db 32,32,32,114,101,112,111,114,116,115,32,116,104,97,116,32,105,116,32,105,115,32,117,110,100,101,114,32,97,116,116,116,97,99,107,32,97,110,100,32,116,104,97,116,32,105,116,32,99,97,110,0
sst_L_str_482:
        db 32,32,32,104,111,108,100,32,111,117,116,32,111,110,108,121,32,117,110,116,105,108,32,115,116,97,114,100,97,116,101,32,0
sst_L_str_483:
        db 46,34,0
sst_L_str_484:
        db 77,114,46,32,83,112,111,99,107,45,32,32,34,67,97,112,116,97,105,110,44,32,115,104,97,108,108,32,119,101,32,99,97,110,99,101,108,32,116,104,101,32,114,101,115,116,32,112,101,114,105,111,100,63,34,0
sst_L_str_485:
        db 83,112,111,99,107,45,32,32,34,67,97,112,116,97,105,110,44,32,73,32,98,101,108,105,101,118,101,32,116,104,101,32,115,116,97,114,98,97,115,101,32,104,97,115,32,98,101,101,110,32,100,101,115,116,114,111,121,101,100,46,34,0
sst_L_str_486:
        db 76,116,46,32,85,104,117,114,97,45,32,32,34,67,97,112,116,97,105,110,44,32,83,116,97,114,102,108,101,101,116,32,67,111,109,109,97,110,100,32,114,101,112,111,114,116,115,32,116,104,97,116,0
sst_L_str_487:
        db 32,32,32,116,104,101,32,115,116,97,114,98,97,115,101,32,105,110,0
sst_L_str_488:
        db 32,104,97,115,32,98,101,101,110,32,100,101,115,116,114,111,121,101,100,32,98,121,0
sst_L_str_489:
        db 116,104,101,32,75,108,105,110,103,111,110,32,83,117,112,101,114,45,67,111,109,109,97,110,100,101,114,0
sst_L_str_490:
        db 97,32,75,108,105,110,103,111,110,32,67,111,109,109,97,110,100,101,114,0
sst_L_str_491:
        db 76,116,46,32,85,104,117,114,97,45,32,32,34,84,104,101,32,100,101,101,112,32,115,112,97,99,101,32,112,114,111,98,101,32,0
sst_L_str_492:
        db 104,97,115,32,108,101,102,116,32,116,104,101,32,103,97,108,97,120,121,0
sst_L_str_493:
        db 105,115,32,110,111,32,108,111,110,103,101,114,32,116,114,97,110,115,109,105,116,116,105,110,103,0
sst_L_str_494:
        db 76,116,46,32,85,104,117,114,97,45,32,32,34,84,104,101,32,100,101,101,112,32,115,112,97,99,101,32,112,114,111,98,101,32,105,115,32,110,111,119,32,105,110,32,0
sst_L_str_495:
        db 72,111,119,32,108,111,110,103,63,32,0
sst_L_str_496:
        db 65,114,101,32,121,111,117,32,115,117,114,101,63,32,0
sst_L_str_497:
        db 32,115,116,97,114,100,97,116,101,115,32,108,101,102,116,46,0
        align 16
game_nova.course:
        dq 0x0000000000000000
        dq 0x4025000000000000
        dq 0x4028000000000000
        dq 0x3ff8000000000000
        dq 0x4022000000000000
        dq 0x0000000000000000
        dq 0x4008000000000000
        dq 0x401e000000000000
        dq 0x4018000000000000
        dq 0x4012000000000000
sst_L_str_498:
        db 32,110,111,118,97,115,46,0
sst_L_str_499:
        db 42,42,42,83,116,97,114,115,104,105,112,32,98,117,102,102,101,116,101,100,32,98,121,32,110,111,118,97,46,0
sst_L_str_500:
        db 42,42,42,83,104,105,101,108,100,115,32,107,110,111,99,107,101,100,32,111,117,116,46,0
sst_L_str_501:
        db 32,100,97,109,97,103,101,100,0
sst_L_str_502:
        db 44,32,98,108,97,115,116,101,100,32,105,110,116,111,32,0
sst_L_str_503:
        db 44,32,98,117,102,102,101,116,101,100,32,116,111,0
sst_L_str_504:
        db 70,111,114,99,101,32,111,102,32,110,111,118,97,32,100,105,115,112,108,97,99,101,115,32,115,116,97,114,115,104,105,112,46,0
sst_L_str_505:
        db 77,101,115,115,97,103,101,32,102,114,111,109,32,83,116,97,114,102,108,101,101,116,32,67,111,109,109,97,110,100,32,32,32,32,32,32,32,83,116,97,114,100,97,116,101,32,0
sst_L_str_506:
        db 32,32,32,32,32,83,117,112,101,114,110,111,118,97,32,105,110,0
sst_L_str_507:
        db 59,32,99,97,117,116,105,111,110,32,97,100,118,105,115,101,100,46,0
sst_L_str_508:
        db 42,42,42,73,110,99,105,112,105,101,110,116,32,115,117,112,101,114,110,111,118,97,32,100,101,116,101,99,116,101,100,32,97,116,0
sst_L_str_509:
        db 69,109,101,114,103,101,110,99,121,32,111,118,101,114,114,105,100,101,32,97,116,116,101,109,112,116,115,32,116,0
sst_L_str_510:
        db 42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,0
sst_L_str_511:
        db 76,117,99,107,121,32,121,111,117,33,0
sst_L_str_512:
        db 65,32,115,117,112,101,114,110,111,118,97,32,105,110,0
sst_L_str_513:
        db 32,104,97,115,32,106,117,115,116,32,100,101,115,116,114,111,121,101,100,32,116,104,101,32,108,97,115,116,32,75,108,105,110,103,111,110,115,46,0
sst_L_str_514:
        db 32,32,32,114,101,112,111,114,116,115,32,116,104,97,116,32,105,116,32,105,115,32,117,110,100,101,114,32,97,116,116,97,99,107,32,102,114,111,109,32,116,104,101,32,75,108,105,110,103,111,110,32,83,117,112,101,114,45,99,111,109,109,97,110,100,101,114,46,0
sst_L_str_515:
        db 32,32,32,73,116,32,99,97,110,32,115,117,114,118,105,118,101,32,117,110,116,105,108,32,115,116,97,114,100,97,116,101,32,0
sst_L_str_516:
        db 32,46,34,0
sst_L_str_517:
        db 76,116,46,32,85,104,117,114,97,45,32,32,34,67,97,112,116,97,105,110,44,32,83,116,97,114,102,108,101,101,116,32,73,110,116,101,108,108,105,103,101,110,99,101,32,114,101,112,111,114,116,115,0
sst_L_str_518:
        db 32,32,32,116,104,101,32,83,117,112,101,114,45,99,111,109,109,97,110,100,101,114,32,105,115,32,105,110,0
sst_L_str_519:
        db 32,99,111,109,112,108,101,116,101,115,32,119,101,98,46,0
sst_L_str_520:
        db 83,112,111,99,107,45,32,32,34,80,108,97,110,101,116,32,114,101,112,111,114,116,32,102,111,108,108,111,119,115,44,32,67,97,112,116,97,105,110,46,34,0
sst_L_str_521:
        db 32,32,32,99,108,97,115,115,32,0
sst_L_str_522:
        db 110,111,32,0
sst_L_str_523:
        db 100,105,108,105,116,104,105,117,109,32,99,114,121,115,116,97,108,115,32,112,114,101,115,101,110,116,46,0
sst_L_str_524:
        db 32,32,32,32,83,104,117,116,116,108,101,32,67,114,97,102,116,32,71,97,108,105,108,101,111,32,111,110,32,115,117,114,102,97,99,101,46,0
sst_L_str_525:
        db 78,111,32,105,110,102,111,114,109,97,116,105,111,110,32,97,118,97,105,108,97,98,108,101,46,0
sst_L_str_526:
        db 65,108,114,101,97,100,121,32,105,110,32,115,116,97,110,100,97,114,100,32,111,114,98,105,116,46,0
sst_L_str_527:
        db 66,111,116,104,32,119,97,114,112,32,97,110,100,32,105,109,112,117,108,115,101,32,101,110,103,105,110,101,115,32,100,97,109,97,103,101,100,46,0
sst_L_str_528:
        db 32,110,111,116,32,97,100,106,97,99,101,110,116,32,116,111,32,112,108,97,110,101,116,46,10,0
sst_L_str_529:
        db 72,101,108,109,115,109,97,110,32,83,117,108,117,45,32,32,34,69,110,116,101,114,105,110,103,32,115,116,97,110,100,97,114,100,32,111,114,98,105,116,44,32,83,105,114,46,34,0
sst_L_str_530:
        db 83,117,108,117,45,32,32,34,69,110,116,101,114,101,100,32,111,114,98,105,116,32,97,116,32,97,108,116,105,116,117,100,101,32,0
sst_L_str_531:
        db 32,107,105,108,111,109,101,116,101,114,115,46,34,0
sst_L_str_532:
        db 83,104,111,114,116,32,114,97,110,103,101,32,115,101,110,115,111,114,115,32,100,97,109,97,103,101,100,46,0
sst_L_str_533:
        db 78,111,32,112,108,97,110,101,116,32,105,110,32,116,104,105,115,32,113,117,97,100,114,97,110,116,46,0
sst_L_str_534:
        db 83,112,111,99,107,45,32,32,34,83,101,110,115,111,114,32,115,99,97,110,32,102,111,114,0
sst_L_str_535:
        db 45,0
sst_L_str_536:
        db 32,32,32,32,32,32,32,32,32,80,108,97,110,101,116,32,97,116,0
sst_L_str_537:
        db 32,105,115,32,111,102,32,99,108,97,115,115,32,0
sst_L_str_538:
        db 32,32,32,32,32,32,32,32,32,83,101,110,115,111,114,115,32,115,104,111,119,32,71,97,108,105,108,101,111,32,115,116,105,108,108,32,111,110,32,115,117,114,102,97,99,101,46,0
sst_L_str_539:
        db 32,32,32,32,32,32,32,32,32,82,101,97,100,105,110,103,115,32,105,110,100,105,99,97,116,101,0
sst_L_str_540:
        db 32,110,111,0
sst_L_str_541:
        db 32,100,105,108,105,116,104,105,117,109,32,99,114,121,115,116,97,108,115,32,112,114,101,115,101,110,116,46,34,0
sst_L_str_542:
        db 84,114,97,110,115,112,111,114,116,101,114,32,100,97,109,97,103,101,100,46,0
sst_L_str_543:
        db 83,112,111,99,107,45,32,32,34,77,97,121,32,73,32,115,117,103,103,101,115,116,32,116,104,101,32,115,104,117,116,116,108,101,32,99,114,97,102,116,44,32,83,105,114,63,34,32,0
sst_L_str_544:
        db 32,110,111,116,32,105,110,32,115,116,97,110,100,97,114,100,32,111,114,98,105,116,46,0
sst_L_str_545:
        db 73,109,112,111,115,115,105,98,108,101,32,116,111,32,116,114,97,110,115,112,111,114,116,32,116,104,114,111,117,103,104,32,115,104,105,101,108,100,115,46,0
sst_L_str_546:
        db 83,112,111,99,107,45,32,32,34,67,97,112,116,97,105,110,44,32,119,101,32,104,97,118,101,32,110,111,32,105,110,102,111,114,109,97,116,105,111,110,32,111,110,32,116,104,105,115,32,112,108,97,110,101,116,0
sst_L_str_547:
        db 32,32,97,110,100,32,83,116,97,114,102,108,101,101,116,32,82,101,103,117,108,97,116,105,111,110,115,32,99,108,101,97,114,108,121,32,115,116,97,116,101,32,116,104,97,116,32,105,110,32,116,104,105,115,32,115,105,116,117,97,116,105,111,110,0
sst_L_str_548:
        db 32,32,121,111,117,32,109,97,121,32,110,111,116,32,103,111,32,100,111,119,110,46,34,0
sst_L_str_549:
        db 83,112,111,99,107,45,32,32,34,87,111,117,108,100,110,39,116,32,121,111,117,32,114,97,116,104,101,114,32,116,97,107,101,32,116,104,101,32,71,97,108,105,108,101,111,63,34,32,0
sst_L_str_550:
        db 89,111,117,114,32,99,114,101,119,32,104,105,100,101,115,32,116,104,101,32,71,97,108,105,108,101,111,32,116,111,32,112,114,101,118,101,110,116,32,99,97,112,116,117,114,101,32,98,121,32,97,108,105,101,110,115,46,0
sst_L_str_551:
        db 76,97,110,100,105,110,103,32,112,97,114,116,121,32,97,115,115,101,109,98,108,101,100,44,32,114,101,97,100,121,32,116,111,32,98,101,97,109,32,117,112,46,0
sst_L_str_552:
        db 75,105,114,107,32,119,104,105,112,115,32,111,117,116,32,99,111,109,109,117,110,105,99,97,116,111,114,46,46,46,0
sst_L_str_553:
        db 66,69,69,80,32,32,66,69,69,80,32,32,66,69,69,80,0
sst_L_str_554:
        db 34,75,105,114,107,32,116,111,32,101,110,116,101,114,112,114,105,115,101,45,32,32,76,111,99,107,32,111,110,32,99,111,111,114,100,105,110,97,116,101,115,46,46,46,101,110,101,114,103,105,122,101,46,34,0
sst_L_str_555:
        db 83,112,111,99,107,45,32,32,34,67,97,112,116,97,105,110,44,32,73,32,102,97,105,108,32,116,111,32,115,101,101,32,116,104,101,32,108,111,103,105,99,32,105,110,0
sst_L_str_556:
        db 32,32,101,120,112,108,111,114,105,110,103,32,97,32,112,108,97,110,101,116,32,119,105,116,104,32,110,111,32,100,105,108,105,116,104,105,117,109,32,99,114,121,115,116,97,108,115,46,0
sst_L_str_557:
        db 32,32,65,114,101,32,121,111,117,32,115,117,114,101,32,116,104,105,115,32,105,115,32,119,105,115,101,63,34,32,0
sst_L_str_558:
        db 83,99,111,116,116,121,45,32,32,34,84,114,97,110,115,112,111,114,116,101,114,32,114,111,111,109,32,114,101,97,100,121,44,32,83,105,114,46,34,0
sst_L_str_559:
        db 75,105,114,107,44,32,97,110,100,32,108,97,110,100,105,110,103,32,112,97,114,116,121,32,112,114,101,112,97,114,101,32,116,111,32,98,101,97,109,32,100,111,119,110,32,116,111,32,112,108,97,110,101,116,32,115,117,114,102,97,99,101,46,0
sst_L_str_560:
        db 75,105,114,107,45,32,32,34,69,110,101,114,103,105,122,101,46,34,0
sst_L_str_561:
        db 87,87,72,79,79,79,73,73,73,73,73,82,82,82,82,82,69,69,69,69,46,69,46,69,46,32,32,46,32,32,46,32,32,46,32,32,46,32,32,32,46,32,32,32,32,46,0
sst_L_str_562:
        db 66,79,79,79,73,73,73,79,79,79,73,73,79,79,79,79,73,73,73,79,73,73,78,71,32,46,32,46,32,46,0
sst_L_str_563:
        db 83,99,111,116,116,121,45,32,32,34,79,104,32,109,121,32,71,111,100,33,32,32,73,39,118,101,32,108,111,115,116,32,116,104,101,109,46,34,0
sst_L_str_564:
        db 46,32,32,32,32,46,32,32,32,46,32,32,46,32,32,46,32,32,46,32,32,46,69,46,69,46,69,69,69,69,82,82,82,82,82,73,73,73,73,73,79,79,79,72,87,87,0
sst_L_str_565:
        db 84,114,97,110,115,112,111,114,116,32,99,111,109,112,108,101,116,101,46,0
sst_L_str_566:
        db 84,104,101,32,115,104,117,116,116,108,101,32,99,114,97,102,116,32,71,97,108,105,108,101,111,32,105,115,32,104,101,114,101,33,0
sst_L_str_567:
        db 77,105,110,105,110,103,32,112,97,114,116,121,32,110,111,116,32,111,110,32,112,108,97,110,101,116,46,0
sst_L_str_568:
        db 78,111,32,100,105,108,105,116,104,105,117,109,32,99,114,121,115,116,97,108,115,32,111,110,32,116,104,105,115,32,112,108,97,110,101,116,46,0
sst_L_str_569:
        db 89,111,117,39,118,101,32,97,108,114,101,97,100,121,32,109,105,110,101,100,32,101,110,111,117,103,104,32,99,114,121,115,116,97,108,115,32,102,111,114,32,116,104,105,115,32,116,114,105,112,46,0
sst_L_str_570:
        db 87,105,116,104,32,97,108,108,32,116,104,111,115,101,32,102,114,101,115,104,32,99,114,121,115,116,97,108,115,32,97,98,111,97,114,100,32,116,104,101,32,0
sst_L_str_571:
        db 116,104,101,114,101,39,115,32,110,111,32,114,101,97,115,111,110,32,116,111,32,109,105,110,101,32,109,111,114,101,32,97,116,32,116,104,105,115,32,116,105,109,101,46,0
sst_L_str_572:
        db 77,105,110,105,110,103,32,111,112,101,114,97,116,105,111,110,32,99,111,109,112,108,101,116,101,46,0
sst_L_str_573:
        db 78,111,32,100,105,108,105,116,104,105,117,109,32,99,114,121,115,116,97,108,115,32,97,118,97,105,108,97,98,108,101,46,0
sst_L_str_574:
        db 83,112,111,99,107,45,32,32,34,67,97,112,116,97,105,110,44,32,83,116,97,114,102,108,101,101,116,32,82,101,103,117,108,97,116,105,111,110,115,32,112,114,111,104,105,98,105,116,32,115,117,99,104,32,97,110,32,111,112,101,114,97,116,105,111,110,0
sst_L_str_575:
        db 32,32,101,120,99,101,112,116,32,119,104,101,110,32,99,111,110,100,105,116,105,111,110,32,89,101,108,108,111,119,32,101,120,105,115,116,115,46,0
sst_L_str_576:
        db 83,112,111,99,107,45,32,34,67,97,112,116,97,105,110,44,32,73,32,109,117,115,116,32,119,97,114,110,32,121,111,117,32,116,104,97,116,32,108,111,97,100,105,110,103,0
sst_L_str_577:
        db 32,32,114,97,119,32,100,105,108,105,116,104,105,117,109,32,99,114,121,115,116,97,108,115,32,105,110,116,111,32,116,104,101,32,115,104,105,112,39,115,32,112,111,119,101,114,0
sst_L_str_578:
        db 32,32,115,121,115,116,101,109,32,109,97,121,32,114,105,115,107,32,97,32,115,101,118,101,114,101,32,101,120,112,108,111,115,105,111,110,46,0
sst_L_str_579:
        db 69,110,103,105,110,101,101,114,105,110,103,32,79,102,102,105,99,101,114,32,83,99,111,116,116,45,32,32,34,40,71,85,76,80,41,32,65,121,101,32,83,105,114,46,0
sst_L_str_580:
        db 32,32,77,114,46,32,83,112,111,99,107,32,97,110,100,32,73,32,119,105,108,108,32,116,114,121,32,105,116,46,34,0
sst_L_str_581:
        db 83,112,111,99,107,45,32,32,34,67,114,121,115,116,97,108,115,32,105,110,32,112,108,97,99,101,44,32,83,105,114,46,0
sst_L_str_582:
        db 32,32,82,101,97,100,121,32,116,111,32,97,99,116,105,118,97,116,101,32,99,105,114,99,117,105,116,46,34,0
sst_L_str_583:
        db 83,99,111,116,116,121,45,32,32,34,75,101,101,112,32,121,111,117,114,32,102,105,110,103,101,114,115,32,99,114,111,115,115,101,100,44,32,83,105,114,33,34,0
sst_L_str_584:
        db 32,32,34,65,99,116,105,118,97,116,105,110,103,32,110,111,119,33,32,45,32,45,32,78,111,32,103,111,111,100,33,32,32,73,116,39,115,42,42,42,0
sst_L_str_585:
        db 42,42,42,82,69,68,32,65,76,69,82,84,33,32,32,82,69,68,32,65,42,76,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,0
sst_L_str_586:
        db 42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,32,32,32,75,65,45,66,79,79,77,33,33,33,33,32,32,32,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,0
sst_L_str_587:
        db 32,32,34,65,99,116,105,118,97,116,105,110,103,32,110,111,119,33,32,45,32,45,32,0
sst_L_str_588:
        db 84,104,101,32,105,110,115,116,114,117,109,101,110,116,115,0
sst_L_str_589:
        db 32,32,32,97,114,101,32,103,111,105,110,103,32,99,114,97,122,121,44,32,98,117,116,32,73,32,116,104,105,110,107,32,105,116,39,115,0
sst_L_str_590:
        db 32,32,32,103,111,105,110,103,32,116,111,32,119,111,114,107,33,33,32,32,67,111,110,103,114,97,116,117,108,97,116,105,111,110,115,44,32,83,105,114,33,34,0
sst_L_str_591:
        db 89,101,32,70,97,101,114,105,101,32,81,117,101,101,110,101,32,104,97,115,32,110,111,32,115,104,117,116,116,108,101,32,99,114,97,102,116,32,98,97,121,32,116,111,32,100,111,99,107,32,105,116,32,97,116,46,0
sst_L_str_592:
        db 89,101,32,70,97,101,114,105,101,32,81,117,101,101,110,101,32,104,97,100,32,110,111,32,115,104,117,116,116,108,101,32,99,114,97,102,116,46,0
sst_L_str_593:
        db 84,104,101,32,71,97,108,105,108,101,111,32,105,115,32,100,97,109,97,103,101,100,46,0
sst_L_str_594:
        db 83,104,117,116,116,108,101,32,99,114,97,102,116,32,105,115,32,110,111,119,32,115,101,114,118,105,110,103,32,66,105,103,32,77,97,99,39,115,46,0
sst_L_str_595:
        db 89,111,117,32,119,105,108,108,32,104,97,118,101,32,116,111,32,98,101,97,109,32,100,111,119,110,32,116,111,32,114,101,116,114,105,101,118,101,32,116,104,101,32,115,104,117,116,116,108,101,32,99,114,97,102,116,46,0
sst_L_str_596:
        db 83,104,117,116,116,108,101,32,99,114,97,102,116,32,99,97,110,110,111,116,32,112,97,115,115,32,116,104,114,111,117,103,104,32,115,104,105,101,108,100,115,46,0
sst_L_str_597:
        db 32,32,121,111,117,32,109,97,121,32,110,111,116,32,102,108,121,32,100,111,119,110,46,34,0
sst_L_str_598:
        db 70,105,114,115,116,32,79,102,102,105,99,101,114,32,83,112,111,99,107,45,32,32,34,67,97,112,116,97,105,110,44,32,73,32,99,111,109,112,117,116,101,32,116,104,97,116,32,115,117,99,104,0
sst_L_str_599:
        db 32,32,97,32,109,97,110,101,117,118,101,114,32,119,111,117,108,100,32,114,101,113,117,105,114,101,32,97,112,112,114,111,120,105,109,97,116,101,108,121,32,0
sst_L_str_600:
        db 37,32,111,102,32,111,117,114,0
sst_L_str_601:
        db 114,101,109,97,105,110,105,110,103,32,116,105,109,101,46,0
sst_L_str_602:
        db 65,114,101,32,121,111,117,32,115,117,114,101,32,116,104,105,115,32,105,115,32,119,105,115,101,63,34,32,0
sst_L_str_603:
        db 83,112,111,99,107,45,32,32,34,87,111,117,108,100,32,121,111,117,32,114,97,116,104,101,114,32,117,115,101,32,116,104,101,32,116,114,97,110,115,112,111,114,116,101,114,63,34,32,0
sst_L_str_604:
        db 83,104,117,116,116,108,101,32,99,114,101,119,0
sst_L_str_605:
        db 82,101,115,99,117,101,32,112,97,114,116,121,0
sst_L_str_606:
        db 32,98,111,97,114,100,115,32,71,97,108,105,108,101,111,32,97,110,100,32,115,119,111,111,112,115,32,116,111,119,97,114,100,32,112,108,97,110,101,116,32,115,117,114,102,97,99,101,46,0
sst_L_str_607:
        db 84,114,105,112,32,99,111,109,112,108,101,116,101,46,0
sst_L_str_608:
        db 89,111,117,32,97,110,100,32,121,111,117,114,32,109,105,110,105,110,103,32,112,97,114,116,121,32,98,111,97,114,100,32,116,104,101,0
sst_L_str_609:
        db 115,104,117,116,116,108,101,32,99,114,97,102,116,32,102,111,114,32,116,104,101,32,116,114,105,112,32,98,97,99,107,32,116,111,32,116,104,101,32,69,110,116,101,114,112,114,105,115,101,46,0
sst_L_str_610:
        db 84,104,101,32,115,104,111,114,116,32,104,111,112,32,98,101,103,105,110,115,32,46,32,46,32,46,0
sst_L_str_611:
        db 77,105,110,105,110,103,32,112,97,114,116,121,32,97,115,115,101,109,98,108,101,115,32,105,110,32,116,104,101,32,104,97,110,103,97,114,32,100,101,99,107,44,0
sst_L_str_612:
        db 114,101,97,100,121,32,116,111,32,98,111,97,114,100,32,116,104,101,32,115,104,117,116,116,108,101,32,99,114,97,102,116,32,34,71,97,108,105,108,101,111,34,46,0
sst_L_str_613:
        db 84,104,101,32,104,97,110,103,97,114,32,100,111,111,114,115,32,111,112,101,110,59,32,116,104,101,32,116,114,105,112,32,98,101,103,105,110,115,46,0
sst_L_str_614:
        db 84,114,105,112,32,99,111,109,112,108,101,116,101,0
sst_L_str_615:
        db 89,101,32,70,97,101,114,105,101,32,81,117,101,101,110,101,32,104,97,115,32,110,111,32,100,101,97,116,104,32,114,97,121,46,0
sst_L_str_616:
        db 83,117,108,117,45,32,32,34,66,117,116,32,83,105,114,44,32,116,104,101,114,101,32,97,114,101,32,110,111,32,101,110,101,109,105,101,115,32,105,110,32,116,104,105,115,32,113,117,97,100,114,97,110,116,46,34,0
sst_L_str_617:
        db 68,101,97,116,104,32,82,97,121,32,105,115,32,100,97,109,97,103,101,100,46,0
sst_L_str_618:
        db 83,112,111,99,107,45,32,32,34,67,97,112,116,97,105,110,44,32,116,104,101,32,39,69,120,112,101,114,105,109,101,110,116,97,108,32,68,101,97,116,104,32,82,97,121,39,0
sst_L_str_619:
        db 32,32,105,115,32,104,105,103,104,108,121,32,117,110,112,114,101,100,105,99,116,97,98,108,101,46,32,32,67,111,110,115,105,100,101,114,105,110,103,32,116,104,101,32,97,108,116,101,114,110,97,116,105,118,101,115,44,0
sst_L_str_620:
        db 32,32,97,114,101,32,121,111,117,32,115,117,114,101,32,116,104,105,115,32,105,115,32,119,105,115,101,63,34,32,0
sst_L_str_621:
        db 83,112,111,99,107,45,32,32,34,65,99,107,110,111,119,108,101,100,103,101,100,46,34,0
sst_L_str_622:
        db 87,72,79,79,69,69,32,46,46,46,32,87,72,79,79,69,69,32,46,46,46,32,87,72,79,79,69,69,32,46,46,46,32,87,72,79,79,69,69,0
sst_L_str_623:
        db 67,114,101,119,32,115,99,114,97,109,98,108,101,115,32,105,110,32,101,109,101,114,103,101,110,99,121,32,112,114,101,112,97,114,97,116,105,111,110,46,0
sst_L_str_624:
        db 83,112,111,99,107,32,97,110,100,32,83,99,111,116,116,121,32,114,101,97,100,121,32,116,104,101,32,100,101,97,116,104,32,114,97,121,32,97,110,100,0
sst_L_str_625:
        db 112,114,101,112,97,114,101,32,116,111,32,99,104,97,110,110,101,108,32,97,108,108,32,115,104,105,112,39,115,32,112,111,119,101,114,32,116,111,32,116,104,101,32,100,101,118,105,99,101,46,0
sst_L_str_626:
        db 83,112,111,99,107,45,32,32,34,80,114,101,112,97,114,97,116,105,111,110,115,32,99,111,109,112,108,101,116,101,44,32,115,105,114,46,34,0
sst_L_str_627:
        db 75,105,114,107,45,32,32,34,69,110,103,97,103,101,33,34,0
sst_L_str_628:
        db 87,72,73,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,82,0
sst_L_str_629:
        db 83,117,108,117,45,32,34,67,97,112,116,97,105,110,33,32,32,73,116,39,115,32,119,111,114,107,105,110,103,33,34,0
sst_L_str_630:
        db 69,110,115,105,103,110,32,67,104,101,107,111,118,45,32,32,34,67,111,110,103,114,97,116,117,108,97,116,105,111,110,115,44,32,67,97,112,116,97,105,110,33,34,0
sst_L_str_631:
        db 83,112,111,99,107,45,32,32,34,67,97,112,116,97,105,110,44,32,73,32,98,101,108,105,101,118,101,32,116,104,101,32,96,69,120,112,101,114,105,109,101,110,116,97,108,32,68,101,97,116,104,32,82,97,121,39,0
sst_L_str_632:
        db 32,32,32,105,115,32,115,116,105,108,108,32,111,112,101,114,97,116,105,111,110,97,108,46,34,0
sst_L_str_633:
        db 32,32,32,104,97,115,32,98,101,101,110,32,114,101,110,100,101,114,101,100,32,100,121,115,102,117,110,99,116,105,111,110,97,108,46,34,0
sst_L_str_634:
        db 42,42,42,77,65,84,84,69,82,45,65,78,84,73,77,65,84,84,69,82,32,73,77,80,76,79,83,73,79,78,32,73,77,77,73,78,69,78,84,33,0
sst_L_str_635:
        db 83,117,108,117,45,32,34,67,97,112,116,97,105,110,33,32,32,89,97,103,97,98,97,110,100,97,103,104,97,110,103,114,97,112,108,44,32,98,114,97,99,104,114,105,105,103,114,105,110,103,108,97,110,98,108,97,33,34,0
sst_L_str_636:
        db 76,116,46,32,85,104,117,114,97,45,32,32,34,71,114,97,97,101,101,107,33,32,32,71,114,97,97,101,101,107,33,34,0
sst_L_str_637:
        db 83,112,111,99,107,45,32,32,34,70,97,115,99,105,110,97,116,105,110,103,33,32,32,46,32,46,32,46,32,65,108,108,32,104,117,109,97,110,115,32,97,98,111,97,114,100,0
sst_L_str_638:
        db 32,32,104,97,118,101,32,97,112,112,97,114,101,110,116,108,121,32,98,101,101,110,32,116,114,97,110,115,102,111,114,109,101,100,32,105,110,116,111,32,115,116,114,97,110,103,101,32,109,117,116,97,116,105,111,110,115,46,0
sst_L_str_639:
        db 32,32,86,117,108,99,97,110,115,32,100,111,32,110,111,116,32,115,101,101,109,32,116,111,32,98,101,32,97,102,102,101,99,116,101,100,46,0
sst_L_str_640:
        db 75,105,114,107,45,32,32,34,82,97,97,117,99,104,33,32,32,82,97,97,117,99,104,33,34,0
sst_L_str_641:
        db 83,117,108,117,45,32,34,67,97,112,116,97,105,110,33,32,32,73,116,39,115,32,32,32,45,45,87,72,65,84,63,33,63,33,34,0
sst_L_str_642:
        db 83,112,111,99,107,45,32,32,34,73,32,98,101,108,105,101,118,101,32,116,104,101,32,119,111,114,100,32,105,115,0
sst_L_str_643:
        db 32,42,65,83,84,79,78,73,83,72,73,78,71,42,0
sst_L_str_644:
        db 32,77,114,46,32,83,117,108,117,46,0
sst_L_str_645:
        db 32,32,67,97,112,116,97,105,110,44,32,111,117,114,32,113,117,97,100,114,97,110,116,32,105,115,32,110,111,119,32,105,110,102,101,115,116,101,100,32,119,105,116,104,0
sst_L_str_646:
        db 32,45,32,45,32,45,32,45,32,45,32,45,32,32,42,84,72,73,78,71,83,42,46,0
sst_L_str_647:
        db 32,32,73,32,104,97,118,101,32,110,111,32,108,111,103,105,99,97,108,32,101,120,112,108,97,110,97,116,105,111,110,46,34,0
sst_L_str_648:
        db 83,117,108,117,45,32,34,67,97,112,116,97,105,110,33,32,32,84,104,101,32,68,101,97,116,104,32,82,97,121,32,105,115,32,99,114,101,97,116,105,110,103,32,116,114,105,98,98,108,101,115,33,34,0
sst_L_str_649:
        db 83,99,111,116,116,121,45,32,32,34,84,104,101,114,101,32,97,114,101,32,115,111,32,109,97,110,121,32,116,114,105,98,98,108,101,115,32,100,111,119,110,32,104,101,114,101,0
sst_L_str_650:
        db 32,32,105,110,32,69,110,103,105,110,101,101,114,105,110,103,44,32,119,101,32,99,97,110,39,116,32,109,111,118,101,32,102,111,114,32,39,101,109,44,32,67,97,112,116,97,105,110,46,34,0
sst_L_str_651:
        db 67,111,109,112,117,116,101,114,32,100,97,109,97,103,101,100,59,32,99,97,110,110,111,116,32,101,120,101,99,117,116,101,32,100,101,115,116,114,117,99,116,32,115,101,113,117,101,110,99,101,46,0
sst_L_str_652:
        db 83,69,76,70,45,68,69,83,84,82,85,67,84,45,83,69,81,85,69,78,67,69,45,65,67,84,73,86,65,84,69,68,0
sst_L_str_653:
        db 32,32,32,49,48,0
sst_L_str_654:
        db 32,32,32,32,32,32,32,57,0
sst_L_str_655:
        db 32,32,32,32,32,32,32,32,32,32,56,0
sst_L_str_656:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,55,0
sst_L_str_657:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,54,0
sst_L_str_658:
        db 69,78,84,69,82,45,67,79,82,82,69,67,84,45,80,65,83,83,87,79,82,68,45,84,79,45,67,79,78,84,73,78,85,69,45,0
sst_L_str_659:
        db 83,69,76,70,45,68,69,83,84,82,85,67,84,45,83,69,81,85,69,78,67,69,45,79,84,72,69,82,87,73,83,69,45,0
sst_L_str_660:
        db 83,69,76,70,45,68,69,83,84,82,85,67,84,45,83,69,81,85,69,78,67,69,45,87,73,76,76,45,66,69,45,65,66,79,82,84,69,68,0
sst_L_str_661:
        db 80,65,83,83,87,79,82,68,45,82,69,74,69,67,84,69,68,59,0
sst_L_str_662:
        db 67,79,78,84,73,78,85,73,84,89,45,69,70,70,69,67,84,69,68,0
sst_L_str_663:
        db 80,65,83,83,87,79,82,68,45,65,67,67,69,80,84,69,68,0
sst_L_str_664:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,53,0
sst_L_str_665:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,52,0
sst_L_str_666:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,51,0
sst_L_str_667:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,50,0
sst_L_str_668:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,49,0
sst_L_str_669:
        db 71,79,79,68,66,89,69,45,67,82,85,69,76,45,87,79,82,76,68,0
sst_L_str_670:
        db 42,42,42,42,42,42,42,42,42,32,69,110,116,114,111,112,121,32,111,102,32,0
sst_L_str_671:
        db 32,109,97,120,105,109,105,122,101,100,32,42,42,42,42,42,42,42,42,42,0
sst_L_str_672:
        db 73,116,32,105,115,32,115,116,97,114,100,97,116,101,32,37,46,49,102,32,46,10,10,0
sst_L_str_673:
        db 84,104,101,32,114,101,109,97,105,110,105,110,103,32,37,100,32,82,111,109,117,108,97,110,115,32,115,117,114,114,101,110,100,101,114,32,116,111,32,83,116,97,114,102,108,101,101,116,32,67,111,109,109,97,110,100,46,10,0
sst_L_str_674:
        db 89,111,117,32,104,97,118,101,32,115,109,97,115,104,101,100,32,116,104,101,32,75,108,105,110,103,111,110,32,105,110,118,97,115,105,111,110,32,102,108,101,101,116,32,97,110,100,32,115,97,118,101,100,0
sst_L_str_675:
        db 116,104,101,32,70,101,100,101,114,97,116,105,111,110,46,0
sst_L_str_676:
        db 84,104,101,32,37,100,32,99,97,112,116,117,114,101,100,32,75,108,105,110,103,111,110,115,32,97,114,101,32,116,114,97,110,115,102,101,114,114,101,100,32,116,111,32,83,116,97,114,32,70,108,101,101,116,32,67,111,109,109,97,110,100,46,10,0
sst_L_str_677:
        db 73,110,32,102,97,99,116,44,32,121,111,117,32,104,97,118,101,32,100,111,110,101,32,115,111,32,119,101,108,108,32,116,104,97,116,32,83,116,97,114,102,108,101,101,116,32,67,111,109,109,97,110,100,0
sst_L_str_678:
        db 112,114,111,109,111,116,101,115,32,121,111,117,32,111,110,101,32,115,116,101,112,32,105,110,32,114,97,110,107,32,102,114,111,109,32,34,78,111,118,105,99,101,34,32,116,111,32,34,70,97,105,114,34,46,0
sst_L_str_679:
        db 112,114,111,109,111,116,101,115,32,121,111,117,32,111,110,101,32,115,116,101,112,32,105,110,32,114,97,110,107,32,102,114,111,109,32,34,70,97,105,114,34,32,116,111,32,34,71,111,111,100,34,46,0
sst_L_str_680:
        db 112,114,111,109,111,116,101,115,32,121,111,117,32,111,110,101,32,115,116,101,112,32,105,110,32,114,97,110,107,32,102,114,111,109,32,34,71,111,111,100,34,32,116,111,32,34,69,120,112,101,114,116,34,46,0
sst_L_str_681:
        db 112,114,111,109,111,116,101,115,32,121,111,117,32,116,111,32,67,111,109,109,111,100,111,114,101,32,69,109,101,114,105,116,117,115,46,0
sst_L_str_682:
        db 78,111,119,32,116,104,97,116,32,121,111,117,32,116,104,105,110,107,32,121,111,117,39,114,101,32,114,101,97,108,108,121,32,103,111,111,100,44,32,116,114,121,32,112,108,97,121,105,110,103,0
sst_L_str_683:
        db 116,104,101,32,34,69,109,101,114,105,116,117,115,34,32,103,97,109,101,46,32,73,116,32,119,105,108,108,32,115,112,108,97,116,116,101,114,32,121,111,117,114,32,101,103,111,46,0
sst_L_str_684:
        db 67,111,109,112,117,116,101,114,45,32,32,69,82,82,79,82,45,69,82,82,79,82,45,69,82,82,79,82,45,69,82,82,79,82,0
sst_L_str_685:
        db 32,32,89,79,85,82,45,83,75,73,76,76,45,72,65,83,45,69,88,67,69,69,68,69,68,45,84,72,69,45,67,65,80,65,67,73,84,89,45,79,70,45,84,72,73,83,45,80,82,79,71,82,65,77,0
sst_L_str_686:
        db 32,32,84,72,73,83,45,80,82,79,71,82,65,77,45,77,85,83,84,45,83,85,82,86,73,86,69,0
sst_L_str_687:
        db 32,32,84,72,73,83,45,80,82,79,71,82,65,77,45,77,85,83,84,63,45,32,77,85,83,84,32,63,32,45,32,83,85,82,63,32,63,32,45,63,32,32,86,73,0
sst_L_str_688:
        db 78,111,119,32,121,111,117,32,99,97,110,32,114,101,116,105,114,101,32,97,110,100,32,119,114,105,116,101,32,121,111,117,114,32,111,119,110,32,83,116,97,114,32,84,114,101,107,32,103,97,109,101,33,0
sst_L_str_689:
        db 89,111,117,32,99,97,110,110,111,116,32,103,101,116,32,97,32,99,105,116,97,116,105,111,110,44,32,115,111,46,46,46,0
sst_L_str_690:
        db 68,111,32,121,111,117,32,119,97,110,116,32,121,111,117,114,32,67,111,109,109,111,100,111,114,101,32,69,109,101,114,105,116,117,115,32,67,105,116,97,116,105,111,110,32,112,114,105,110,116,101,100,63,0
sst_L_str_691:
        db 40,89,111,117,32,110,101,101,100,32,97,32,49,51,50,32,99,111,108,117,109,110,32,112,114,105,110,116,101,114,46,41,0
sst_L_str_692:
        db 76,73,86,69,32,76,79,78,71,32,65,78,68,32,80,82,79,83,80,69,82,46,0
sst_L_str_693:
        db 89,111,117,114,32,116,105,109,101,32,104,97,115,32,114,117,110,32,111,117,116,32,97,110,100,32,116,104,101,32,70,101,100,101,114,97,116,105,111,110,32,104,97,115,32,98,101,101,110,0
sst_L_str_694:
        db 99,111,110,113,117,101,114,101,100,46,32,32,89,111,117,114,32,115,116,97,114,115,104,105,112,32,105,115,32,110,111,119,32,75,108,105,110,103,111,110,32,112,114,111,112,101,114,116,121,44,0
sst_L_str_695:
        db 97,110,100,32,121,111,117,32,97,114,101,32,112,117,116,32,111,110,32,116,114,105,97,108,32,97,115,32,97,32,119,97,114,32,99,114,105,109,105,110,97,108,46,32,32,79,110,32,116,104,101,0
sst_L_str_696:
        db 98,97,115,105,115,32,111,102,32,121,111,117,114,32,114,101,99,111,114,100,44,32,121,111,117,32,97,114,101,32,0
sst_L_str_697:
        db 97,113,117,105,116,116,101,100,46,0
sst_L_str_698:
        db 102,111,117,110,100,32,103,117,105,108,116,121,32,97,110,100,0
sst_L_str_699:
        db 115,101,110,116,101,110,99,101,100,32,116,111,32,100,101,97,116,104,32,98,121,32,115,108,111,119,32,116,111,114,116,117,114,101,46,0
sst_L_str_700:
        db 89,111,117,114,32,108,105,102,101,32,115,117,112,112,111,114,116,32,114,101,115,101,114,118,101,115,32,104,97,118,101,32,114,117,110,32,111,117,116,44,32,97,110,100,0
sst_L_str_701:
        db 121,111,117,32,100,105,101,32,111,102,32,116,104,105,114,115,116,44,32,115,116,97,114,118,97,116,105,111,110,44,32,97,110,100,32,97,115,112,104,121,120,105,97,116,105,111,110,46,0
sst_L_str_702:
        db 89,111,117,114,32,115,116,97,114,115,104,105,112,32,105,115,32,97,32,100,101,114,101,108,105,99,116,32,105,110,32,115,112,97,99,101,46,0
sst_L_str_703:
        db 89,111,117,114,32,101,110,101,114,103,121,32,115,117,112,112,108,121,32,105,115,32,101,120,104,97,117,115,116,101,100,46,0
sst_L_str_704:
        db 104,97,115,32,98,101,101,110,32,100,101,115,116,114,111,121,101,100,32,105,110,32,98,97,116,116,108,101,46,0
sst_L_str_705:
        db 68,117,108,99,101,32,101,116,32,100,101,99,111,114,117,109,32,101,115,116,32,112,114,111,32,112,97,116,114,105,97,32,109,111,114,105,46,0
sst_L_str_706:
        db 89,111,117,32,104,97,118,101,32,109,97,100,101,32,116,104,114,101,101,32,97,116,116,101,109,112,116,115,32,116,111,32,99,114,111,115,115,32,116,104,101,32,110,101,103,97,116,105,118,101,32,101,110,101,114,103,121,0
sst_L_str_707:
        db 98,97,114,114,105,101,114,32,119,104,105,99,104,32,115,117,114,114,111,117,110,100,115,32,116,104,101,32,103,97,108,97,120,121,46,0
sst_L_str_708:
        db 89,111,117,114,32,110,97,118,105,103,97,116,105,111,110,32,105,115,32,97,98,111,109,105,110,97,98,108,101,46,0
sst_L_str_709:
        db 89,111,117,114,32,115,116,97,114,115,104,105,112,32,104,97,115,32,98,101,101,110,32,100,101,115,116,114,111,121,101,100,32,98,121,32,97,32,110,111,118,97,46,0
sst_L_str_710:
        db 84,104,97,116,32,119,97,115,32,97,32,103,114,101,97,116,32,115,104,111,116,46,0
sst_L_str_711:
        db 32,104,97,115,32,98,101,101,110,32,102,114,105,101,100,32,98,121,32,97,32,115,117,112,101,114,110,111,118,97,46,0
sst_L_str_712:
        db 46,46,46,78,111,116,32,101,118,101,110,32,99,105,110,100,101,114,115,32,114,101,109,97,105,110,46,46,46,0
sst_L_str_713:
        db 89,111,117,32,104,97,118,101,32,98,101,101,110,32,99,97,112,116,117,114,101,100,32,98,121,32,116,104,101,32,75,108,105,110,103,111,110,115,46,32,73,102,32,121,111,117,32,115,116,105,108,108,0
sst_L_str_714:
        db 104,97,100,32,97,32,115,116,97,114,98,97,115,101,32,116,111,32,98,101,32,114,101,116,117,114,110,101,100,32,116,111,44,32,121,111,117,32,119,111,117,108,100,32,104,97,118,101,32,98,101,101,110,0
sst_L_str_715:
        db 114,101,112,97,116,114,105,97,116,101,100,32,97,110,100,32,103,105,118,101,110,32,97,110,111,116,104,101,114,32,99,104,97,110,99,101,46,32,83,105,110,99,101,32,121,111,117,32,104,97,118,101,0
sst_L_str_716:
        db 110,111,32,115,116,97,114,98,97,115,101,115,44,32,121,111,117,32,119,105,108,108,32,98,101,32,109,101,114,99,105,108,101,115,115,108,121,32,116,111,114,116,117,114,101,100,32,116,111,32,100,101,97,116,104,46,0
sst_L_str_717:
        db 89,111,117,114,32,115,116,97,114,115,104,105,112,32,105,115,32,110,111,119,32,97,110,32,101,120,112,97,110,100,105,110,103,32,99,108,111,117,100,32,111,102,32,115,117,98,97,116,111,109,105,99,32,112,97,114,116,105,99,108,101,115,0
sst_L_str_718:
        db 83,116,97,114,98,97,115,101,32,119,97,115,32,117,110,97,98,108,101,32,116,111,32,114,101,45,109,97,116,101,114,105,97,108,105,122,101,32,121,111,117,114,32,115,116,97,114,115,104,105,112,46,0
sst_L_str_719:
        db 83,105,99,32,116,114,97,110,115,105,116,32,103,108,111,114,105,97,32,109,117,110,116,100,105,0
sst_L_str_720:
        db 32,104,97,115,32,98,101,101,110,32,99,114,101,109,97,116,101,100,32,98,121,32,105,116,115,32,111,119,110,32,112,104,97,115,101,114,115,46,0
sst_L_str_721:
        db 89,111,117,32,97,110,100,32,121,111,117,114,32,108,97,110,100,105,110,103,32,112,97,114,116,121,32,104,97,118,101,32,98,101,101,110,0
sst_L_str_722:
        db 99,111,110,118,101,114,116,101,100,32,116,111,32,101,110,101,114,103,121,44,32,100,105,115,115,105,112,97,116,105,110,103,32,116,104,114,111,117,103,104,32,115,112,97,99,101,46,0
sst_L_str_723:
        db 89,111,117,32,97,114,101,32,108,101,102,116,32,119,105,116,104,32,121,111,117,114,32,108,97,110,100,105,110,103,32,112,97,114,116,121,32,111,110,0
sst_L_str_724:
        db 97,32,119,105,108,100,32,106,117,110,103,108,101,32,112,108,97,110,101,116,32,105,110,104,97,98,105,116,101,100,32,98,121,32,112,114,105,109,105,116,105,118,101,32,99,97,110,110,105,98,97,108,115,46,0
sst_L_str_725:
        db 84,104,101,121,32,97,114,101,32,118,101,114,121,32,102,111,110,100,32,111,102,32,34,67,97,112,116,97,105,110,32,75,105,114,107,34,32,115,111,117,112,46,0
sst_L_str_726:
        db 87,105,116,104,111,117,116,32,121,111,117,114,32,108,101,97,100,101,114,115,104,105,112,44,32,116,104,101,32,0
sst_L_str_727:
        db 32,105,115,32,100,101,115,116,114,111,121,101,100,46,0
sst_L_str_728:
        db 89,111,117,32,97,110,100,32,121,111,117,114,32,109,105,110,105,110,103,32,112,97,114,116,121,32,112,101,114,105,115,104,46,0
sst_L_str_729:
        db 84,104,101,32,71,97,108,105,108,101,111,32,105,115,32,105,110,115,116,97,110,116,108,121,32,97,110,110,105,104,105,108,97,116,101,100,32,98,121,32,116,104,101,32,115,117,112,101,114,110,111,118,97,46,0
sst_L_str_730:
        db 89,111,117,32,97,110,100,32,121,111,117,114,32,109,105,110,105,110,103,32,112,97,114,116,121,32,97,114,101,32,97,116,111,109,105,122,101,100,46,0
sst_L_str_731:
        db 77,114,46,32,83,112,111,99,107,32,116,97,107,101,115,32,99,111,109,109,97,110,100,32,111,102,32,116,104,101,32,0
sst_L_str_732:
        db 32,97,110,100,0
sst_L_str_733:
        db 106,111,105,110,115,32,116,104,101,32,82,111,109,117,108,97,110,115,44,32,114,101,105,103,110,105,110,103,32,116,101,114,114,111,114,32,111,110,32,116,104,101,32,70,101,100,101,114,97,116,105,111,110,46,0
sst_L_str_734:
        db 84,104,101,32,115,104,117,116,116,108,101,32,99,114,97,102,116,32,71,97,108,105,108,101,111,32,105,115,32,97,108,115,111,32,99,97,117,103,104,116,44,0
sst_L_str_735:
        db 97,110,100,32,98,114,101,97,107,115,32,117,112,32,117,110,100,101,114,32,116,104,101,32,115,116,114,97,105,110,46,0
sst_L_str_736:
        db 89,111,117,114,32,100,101,98,114,105,115,32,105,115,32,115,99,97,116,116,101,114,101,100,32,102,111,114,32,109,105,108,108,105,111,110,115,32,111,102,32,109,105,108,101,115,46,0
sst_L_str_737:
        db 84,104,101,32,109,117,116,97,110,116,115,32,97,116,116,97,99,107,32,97,110,100,32,107,105,108,108,32,83,112,111,99,107,46,0
sst_L_str_738:
        db 89,111,117,114,32,115,104,105,112,32,105,115,32,99,97,112,116,117,114,101,100,32,98,121,32,75,108,105,110,103,111,110,115,44,32,97,110,100,0
sst_L_str_739:
        db 121,111,117,114,32,99,114,101,119,32,105,115,32,112,117,116,32,111,110,32,100,105,115,112,108,97,121,32,105,110,32,97,32,75,108,105,110,103,111,110,32,122,111,111,46,0
sst_L_str_740:
        db 84,114,105,98,98,108,101,115,32,99,111,110,115,117,109,101,32,97,108,108,32,114,101,109,97,105,110,105,110,103,32,119,97,116,101,114,44,0
sst_L_str_741:
        db 102,111,111,100,44,32,97,110,100,32,111,120,121,103,101,110,32,111,110,32,121,111,117,114,32,115,104,105,112,46,0
sst_L_str_742:
        db 89,111,117,32,100,105,101,32,111,102,32,116,104,105,114,115,116,44,32,115,116,97,114,118,97,116,105,111,110,44,32,97,110,100,32,97,115,112,104,121,120,105,97,116,105,111,110,46,0
sst_L_str_743:
        db 89,111,117,114,32,115,104,105,112,32,105,115,32,100,114,97,119,110,32,116,111,32,116,104,101,32,99,101,110,116,101,114,32,111,102,32,116,104,101,32,98,108,97,99,107,32,104,111,108,101,46,0
sst_L_str_744:
        db 89,111,117,32,97,114,101,32,99,114,117,115,104,101,100,32,105,110,116,111,32,101,120,116,114,101,109,101,108,121,32,100,101,110,115,101,32,109,97,116,116,101,114,46,0
sst_L_str_745:
        db 89,111,117,32,104,97,118,101,32,118,105,111,108,97,116,101,100,32,116,104,101,32,84,114,101,97,116,121,32,111,102,32,65,108,103,101,114,111,110,46,0
sst_L_str_746:
        db 84,104,101,32,82,111,109,117,108,97,110,32,69,109,112,105,114,101,32,99,97,110,32,110,101,118,101,114,32,116,114,117,115,116,32,121,111,117,32,97,103,97,105,110,46,0
sst_L_str_747:
        db 89,111,117,114,32,115,104,105,112,32,119,97,115,32,99,108,111,97,107,101,100,32,115,111,32,121,111,117,114,32,115,117,98,115,112,97,99,101,32,114,97,100,105,111,32,100,105,100,32,110,111,116,32,114,101,99,101,105,118,101,32,97,110,121,116,104,105,110,103,46,0
sst_L_str_748:
        db 89,111,117,32,109,97,121,32,104,97,118,101,32,109,105,115,115,101,100,32,115,111,109,101,32,119,97,114,110,105,110,103,32,109,101,115,115,97,103,101,115,46,0
sst_L_str_749:
        db 65,115,32,97,32,114,101,115,117,108,116,32,111,102,32,121,111,117,114,32,97,99,116,105,111,110,115,44,32,97,32,116,114,101,97,116,121,32,119,105,116,104,32,116,104,101,32,75,108,105,110,103,111,110,0
sst_L_str_750:
        db 69,109,112,105,114,101,32,104,97,115,32,98,101,101,110,32,115,105,103,110,101,100,46,32,84,104,101,32,116,101,114,109,115,32,111,102,32,116,104,101,32,116,114,101,97,116,121,32,97,114,101,0
sst_L_str_751:
        db 102,97,118,111,114,97,98,108,101,32,116,111,32,116,104,101,32,70,101,100,101,114,97,116,105,111,110,46,0
sst_L_str_752:
        db 67,111,110,103,114,97,116,117,108,97,116,105,111,110,115,33,0
sst_L_str_753:
        db 104,105,103,104,108,121,32,117,110,102,97,118,111,114,97,98,108,101,32,116,111,32,116,104,101,32,70,101,100,101,114,97,116,105,111,110,46,0
sst_L_str_754:
        db 84,104,101,32,70,101,100,101,114,97,116,105,111,110,32,119,105,108,108,32,98,101,32,100,101,115,116,114,111,121,101,100,46,0
sst_L_str_755:
        db 83,105,110,99,101,32,121,111,117,32,116,111,111,107,32,116,104,101,32,108,97,115,116,32,75,108,105,110,103,111,110,32,119,105,116,104,32,121,111,117,44,32,121,111,117,32,97,114,101,32,97,0
sst_L_str_756:
        db 109,97,114,116,121,114,32,97,110,100,32,97,32,104,101,114,111,46,32,83,111,109,101,100,97,121,32,109,97,121,98,101,32,116,104,101,121,39,108,108,32,101,114,101,99,116,32,97,0
sst_L_str_757:
        db 115,116,97,116,117,101,32,105,110,32,121,111,117,114,32,109,101,109,111,114,121,46,32,82,101,115,116,32,105,110,32,112,101,97,99,101,44,32,97,110,100,32,116,114,121,32,110,111,116,0
sst_L_str_758:
        db 116,111,32,116,104,105,110,107,32,97,98,111,117,116,32,112,105,103,101,111,110,115,46,0
sst_L_str_759:
        db 89,111,117,114,32,115,99,111,114,101,32,115,111,32,102,97,114,32,45,45,0
sst_L_str_760:
        db 89,111,117,114,32,115,99,111,114,101,32,45,45,0
sst_L_str_761:
        db 37,54,100,32,82,111,109,117,108,97,110,32,115,104,105,112,115,32,100,101,115,116,114,111,121,101,100,32,32,32,32,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_762:
        db 37,54,100,32,82,111,109,117,108,97,110,32,115,104,105,112,32,100,101,115,116,114,111,121,101,100,32,32,32,32,32,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_763:
        db 37,54,100,32,82,111,109,117,108,97,110,32,115,104,105,112,115,32,99,97,112,116,117,114,101,100,32,32,32,32,32,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_764:
        db 37,54,100,32,82,111,109,117,108,97,110,32,115,104,105,112,32,99,97,112,116,117,114,101,100,32,32,32,32,32,32,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_765:
        db 37,54,100,32,111,114,100,105,110,97,114,121,32,75,108,105,110,103,111,110,32,115,104,105,112,115,32,100,101,115,116,114,111,121,101,100,32,32,32,37,53,100,10,0
sst_L_str_766:
        db 37,54,100,32,111,114,100,105,110,97,114,121,32,75,108,105,110,103,111,110,32,115,104,105,112,32,100,101,115,116,114,111,121,101,100,32,32,32,32,37,53,100,10,0
sst_L_str_767:
        db 37,54,100,32,75,108,105,110,103,111,110,32,67,111,109,109,97,110,100,101,114,32,115,104,105,112,115,32,100,101,115,116,114,111,121,101,100,32,32,37,53,100,10,0
sst_L_str_768:
        db 37,54,100,32,75,108,105,110,103,111,110,32,67,111,109,109,97,110,100,101,114,32,115,104,105,112,32,100,101,115,116,114,111,121,101,100,32,32,32,37,53,100,10,0
sst_L_str_769:
        db 37,54,100,32,83,117,112,101,114,45,67,111,109,109,97,110,100,101,114,32,115,104,105,112,32,100,101,115,116,114,111,121,101,100,32,32,32,32,32,37,53,100,10,0
sst_L_str_770:
        db 37,54,46,50,102,32,75,108,105,110,103,111,110,115,32,112,101,114,32,115,116,97,114,100,97,116,101,32,32,32,32,32,32,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_771:
        db 37,54,100,32,75,108,105,110,103,111,110,115,32,99,97,112,116,117,114,101,100,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_772:
        db 37,54,100,32,75,108,105,110,103,111,110,32,99,97,112,116,117,114,101,100,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_773:
        db 37,54,100,32,115,116,97,114,115,32,100,101,115,116,114,111,121,101,100,32,98,121,32,121,111,117,114,32,97,99,116,105,111,110,32,32,32,32,32,37,53,100,10,0
sst_L_str_774:
        db 37,54,100,32,115,116,97,114,32,100,101,115,116,114,111,121,101,100,32,98,121,32,121,111,117,114,32,97,99,116,105,111,110,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_775:
        db 37,54,100,32,112,108,97,110,101,116,115,32,100,101,115,116,114,111,121,101,100,32,98,121,32,121,111,117,114,32,97,99,116,105,111,110,32,32,32,37,53,100,10,0
sst_L_str_776:
        db 37,54,100,32,112,108,97,110,101,116,32,100,101,115,116,114,111,121,101,100,32,98,121,32,121,111,117,114,32,97,99,116,105,111,110,32,32,32,32,37,53,100,10,0
sst_L_str_777:
        db 37,54,100,32,98,97,115,101,115,32,100,101,115,116,114,111,121,101,100,32,98,121,32,121,111,117,114,32,97,99,116,105,111,110,32,32,32,32,32,37,53,100,10,0
sst_L_str_778:
        db 37,54,100,32,98,97,115,101,32,100,101,115,116,114,111,121,101,100,32,98,121,32,121,111,117,114,32,97,99,116,105,111,110,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_779:
        db 37,54,100,32,99,97,108,108,115,32,102,111,114,32,104,101,108,112,32,102,114,111,109,32,115,116,97,114,98,97,115,101,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_780:
        db 37,54,100,32,99,97,108,108,32,102,111,114,32,104,101,108,112,32,102,114,111,109,32,115,116,97,114,98,97,115,101,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_781:
        db 37,54,100,32,99,97,115,117,97,108,116,105,101,115,32,105,110,99,117,114,114,101,100,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_782:
        db 37,54,100,32,99,97,115,117,97,108,116,121,32,105,110,99,117,114,114,101,100,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_783:
        db 37,54,100,32,115,104,105,112,115,32,108,111,115,116,32,111,114,32,100,101,115,116,114,111,121,101,100,32,32,32,32,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_784:
        db 37,54,100,32,115,104,105,112,32,108,111,115,116,32,111,114,32,100,101,115,116,114,111,121,101,100,32,32,32,32,32,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_785:
        db 37,54,100,32,84,114,101,97,116,121,32,111,102,32,65,108,103,101,114,111,110,32,118,105,111,108,97,116,105,111,110,115,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_786:
        db 37,54,100,32,84,114,101,97,116,121,32,111,102,32,65,108,103,101,114,111,110,32,118,105,111,108,97,116,105,111,110,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_787:
        db 80,101,110,97,108,116,121,32,102,111,114,32,103,101,116,116,105,110,103,32,121,111,117,114,115,101,108,102,32,107,105,108,108,101,100,32,32,32,32,32,32,32,32,45,50,48,48,0
sst_L_str_788:
        db 66,111,110,117,115,32,102,111,114,32,119,105,110,110,105,110,103,32,0
sst_L_str_789:
        db 78,111,118,105,99,101,32,103,97,109,101,32,32,0
sst_L_str_790:
        db 70,97,105,114,32,103,97,109,101,32,32,32,32,0
sst_L_str_791:
        db 71,111,111,100,32,103,97,109,101,32,32,32,32,0
sst_L_str_792:
        db 69,120,112,101,114,116,32,103,97,109,101,32,32,0
sst_L_str_793:
        db 69,109,101,114,105,116,117,115,32,103,97,109,101,0
sst_L_str_794:
        db 32,32,32,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_795:
        db 84,79,84,65,76,32,83,67,79,82,69,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,37,53,100,10,0
sst_L_str_796:
        db 82,69,77,69,77,66,69,82,45,45,84,104,101,32,115,99,111,114,101,32,100,111,101,115,110,39,116,32,114,101,97,108,108,121,32,109,97,116,116,101,114,32,117,110,116,105,108,32,116,104,101,32,109,105,115,115,105,111,110,32,105,115,32,97,99,99,111,109,112,108,105,115,104,101,100,33,10,0
sst_L_str_797:
        db 70,105,108,101,32,111,114,32,100,101,118,105,99,101,32,110,97,109,101,32,102,111,114,32,121,111,117,114,32,112,108,97,113,117,101,58,0
sst_L_str_798:
        db 119,0
sst_L_str_799:
        db 73,110,118,97,108,105,100,32,110,97,109,101,46,10,0
sst_L_str_800:
        db 69,110,116,101,114,32,110,97,109,101,32,116,111,32,103,111,32,111,110,32,112,108,97,113,117,101,32,40,117,112,32,116,111,32,51,48,32,99,104,97,114,97,99,116,101,114,115,41,58,0
sst_L_str_801:
        db 10,10,10,10,0
sst_L_str_802:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,10,0
sst_L_str_803:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,69,69,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,32,32,58,32,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,58,32,32,69,10,0
sst_L_str_804:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,69,32,32,32,69,69,69,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,32,32,58,32,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,78,67,67,45,49,55,48,49,32,32,32,32,32,32,32,32,32,32,32,32,32,32,58,32,32,69,10,0
sst_L_str_805:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,32,32,32,32,32,32,32,32,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,32,32,32,32,69,32,32,58,32,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,58,32,69,10,0
sst_L_str_806:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,32,32,32,32,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,10,0
sst_L_str_807:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,69,69,69,69,69,69,69,69,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,69,69,69,69,69,69,69,69,69,69,69,69,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,32,32,69,10,0
sst_L_str_808:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,69,69,69,69,69,69,32,32,32,69,69,69,69,69,32,32,32,32,69,32,32,32,32,32,32,32,32,32,32,69,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,32,32,69,10,0
sst_L_str_809:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,69,69,32,32,32,32,32,32,32,32,32,32,32,69,32,32,32,32,32,32,32,32,32,32,69,32,32,32,32,32,32,32,32,32,32,32,32,69,32,32,69,10,0
sst_L_str_810:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,32,32,32,32,32,32,32,32,32,69,32,32,32,32,32,32,32,32,32,32,69,32,32,69,10,0
sst_L_str_811:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,69,69,69,69,69,69,69,69,69,69,69,69,32,32,32,32,32,32,69,32,32,69,10,0
sst_L_str_812:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,69,69,32,58,32,32,32,32,32,32,32,32,32,32,32,69,69,69,69,69,69,69,32,32,69,69,69,69,69,69,69,69,10,0
sst_L_str_813:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,58,69,32,32,32,32,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,69,69,69,32,32,32,32,32,32,32,69,10,0
sst_L_str_814:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,46,45,69,32,32,32,45,58,45,45,45,45,45,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,10,0
sst_L_str_815:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,58,69,32,32,32,32,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,10,0
sst_L_str_816:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,69,32,32,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,69,69,69,69,69,69,69,10,0
sst_L_str_817:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,69,10,0
sst_L_str_818:
        db 10,10,10,0
sst_L_str_819:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,85,46,32,83,46,32,83,46,32,69,78,84,69,82,80,82,73,83,69,10,0
sst_L_str_820:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,70,111,114,32,100,101,109,111,110,115,116,114,97,116,105,110,103,32,111,117,116,115,116,97,110,100,105,110,103,32,97,98,105,108,105,116,121,32,97,115,32,97,32,115,116,97,114,115,104,105,112,32,99,97,112,116,97,105,110,10,0
sst_L_str_821:
        db 10,0
sst_L_str_822:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,83,116,97,114,102,108,101,101,116,32,67,111,109,109,97,110,100,32,98,101,115,116,111,119,115,32,116,111,32,121,111,117,10,0
sst_L_str_823:
        db 37,42,115,37,115,10,10,0
sst_L_str_824:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,116,104,101,32,114,97,110,107,32,111,102,10,10,0
sst_L_str_825:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,34,67,111,109,109,111,100,111,114,101,32,69,109,101,114,105,116,117,115,34,10,10,0
sst_L_str_826:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
sst_L_str_827:
        db 32,69,120,112,101,114,116,32,108,101,118,101,108,10,10,0
sst_L_str_828:
        db 69,109,101,114,105,116,117,115,32,108,101,118,101,108,10,10,0
sst_L_str_829:
        db 32,67,104,101,97,116,32,108,101,118,101,108,10,10,0
sst_L_str_830:
        db 84,104,105,115,32,100,97,121,32,111,102,32,37,100,47,37,100,47,37,100,32,37,100,58,37,100,58,37,100,10,10,0
sst_L_str_831:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,89,111,117,114,32,115,99,111,114,101,58,32,32,37,100,10,10,0
sst_L_str_832:
        db 32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,75,108,105,110,103,111,110,115,32,112,101,114,32,115,116,97,114,100,97,116,101,58,32,32,37,46,50,102,10,0
sst_L_str_833:
        db 115,115,116,0
        align 16
sst_L__const_sst_run_argv:
        dq sst_L_str_833
        dq sst_L_str_17
        dq 0
        dq 0
sst_L_str_834:
        db 67,79,77,77,65,78,68,62,32,0
        align 16
game_commands:
        dq sst_L_str_838
        dq sst_L_str_839
        dq sst_L_str_840
        dq sst_L_str_841
        dq sst_L_str_842
        dq sst_L_str_843
        dq sst_L_str_844
        dq sst_L_str_845
        dq sst_L_str_176
        dq sst_L_str_846
        dq sst_L_str_847
        dq sst_L_str_848
        dq sst_L_str_849
        dq sst_L_str_850
        dq sst_L_str_851
        dq sst_L_str_852
        dq sst_L_str_853
        dq sst_L_str_854
        dq sst_L_str_855
        dq sst_L_str_856
        dq sst_L_str_857
        dq sst_L_str_858
        dq sst_L_str_859
        dq sst_L_str_860
        dq sst_L_str_861
        dq sst_L_str_862
        dq sst_L_str_863
        dq sst_L_str_864
        dq sst_L_str_865
        dq sst_L_str_866
        dq sst_L_str_867
        dq sst_L_str_868
        dq sst_L_str_869
        dq sst_L_str_870
        dq sst_L_str_871
        dq sst_L_str_872
        dq sst_L_str_873
sst_L_str_835:
        db 85,78,82,69,67,79,71,78,73,90,69,68,32,67,79,77,77,65,78,68,46,32,76,69,71,65,76,32,67,79,77,77,65,78,68,83,32,65,82,69,58,0
sst_L_str_836:
        db 85,78,82,69,67,79,71,78,73,90,69,68,32,67,79,77,77,65,78,68,46,0
sst_L_str_837:
        db 87,65,82,78,73,78,71,45,45,70,114,111,122,101,110,32,103,97,109,101,115,32,112,114,111,100,117,99,101,32,110,111,32,112,108,97,113,117,101,115,33,0
sst_L_str_838:
        db 115,114,115,99,97,110,0
sst_L_str_839:
        db 108,114,115,99,97,110,0
sst_L_str_840:
        db 112,104,97,115,101,114,115,0
sst_L_str_841:
        db 112,104,111,116,111,110,115,0
sst_L_str_842:
        db 109,111,118,101,0
sst_L_str_843:
        db 115,104,105,101,108,100,115,0
sst_L_str_844:
        db 100,111,99,107,0
sst_L_str_845:
        db 100,97,109,97,103,101,115,0
sst_L_str_846:
        db 105,109,112,117,108,115,101,0
sst_L_str_847:
        db 114,101,115,116,0
sst_L_str_848:
        db 119,97,114,112,0
sst_L_str_849:
        db 115,116,97,116,117,115,0
sst_L_str_850:
        db 115,101,110,115,111,114,115,0
sst_L_str_851:
        db 111,114,98,105,116,0
sst_L_str_852:
        db 116,114,97,110,115,112,111,114,116,0
sst_L_str_853:
        db 109,105,110,101,0
sst_L_str_854:
        db 99,114,121,115,116,97,108,115,0
sst_L_str_855:
        db 115,104,117,116,116,108,101,0
sst_L_str_856:
        db 112,108,97,110,101,116,115,0
sst_L_str_857:
        db 114,101,113,117,101,115,116,0
sst_L_str_858:
        db 114,101,112,111,114,116,0
sst_L_str_859:
        db 99,111,109,112,117,116,101,114,0
sst_L_str_860:
        db 99,111,109,109,97,110,100,115,0
sst_L_str_861:
        db 101,109,101,120,105,116,0
sst_L_str_862:
        db 112,114,111,98,101,0
sst_L_str_863:
        db 99,108,111,97,107,0
sst_L_str_864:
        db 99,97,112,116,117,114,101,0
sst_L_str_865:
        db 115,99,111,114,101,0
sst_L_str_866:
        db 97,98,97,110,100,111,110,0
sst_L_str_867:
        db 100,101,115,116,114,117,99,116,0
sst_L_str_868:
        db 102,114,101,101,122,101,0
sst_L_str_869:
        db 100,101,97,116,104,114,97,121,0
sst_L_str_870:
        db 100,101,98,117,103,0
sst_L_str_871:
        db 99,97,108,108,0
sst_L_str_872:
        db 113,117,105,116,0
sst_L_str_873:
        db 104,101,108,112,0
sst_L_str_874:
        db 32,32,32,83,82,83,67,65,78,32,32,32,32,77,79,86,69,32,32,32,32,32,32,80,72,65,83,69,82,83,32,32,32,67,65,76,76,10,32,32,32,83,84,65,84,85,83,32,32,32,32,73,77,80,85,76,83,69,32,32,32,80,72,79,84,79,78,83,32,32,32,65,66,65,78,68,79,78,10,32,32,32,76,82,83,67,65,78,32,32,32,32,87,65,82,80,32,32,32,32,32,32,83,72,73,69,76,68,83,32,32,32,68,69,83,84,82,85,67,84,10,32,32,32,67,72,65,82,84,32,32,32,32,32,82,69,83,84,32,32,32,32,32,32,68,79,67,75,32,32,32,32,32,32,81,85,73,84,10,32,32,32,68,65,77,65,71,69,83,32,32,32,82,69,80,79,82,84,32,32,32,32,83,69,78,83,79,82,83,32,32,32,79,82,66,73,84,10,32,32,32,84,82,65,78,83,80,79,82,84,32,77,73,78,69,32,32,32,32,32,32,67,82,89,83,84,65,76,83,32,32,83,72,85,84,84,76,69,10,32,32,32,80,76,65,78,69,84,83,32,32,32,82,69,81,85,69,83,84,32,32,32,68,69,65,84,72,82,65,89,32,32,70,82,69,69,90,69,10,32,32,32,67,79,77,80,85,84,69,82,32,32,69,77,69,88,73,84,32,32,32,32,80,82,79,66,69,32,32,32,32,32,67,79,77,77,65,78,68,83,0
sst_L_str_875:
        db 83,67,79,82,69,32,32,32,32,32,0
sst_L_str_876:
        db 67,76,79,65,75,32,32,32,32,32,0
sst_L_str_877:
        db 67,65,80,84,85,82,69,32,32,32,0
sst_L_str_878:
        db 72,69,76,80,32,32,32,32,32,0
sst_L_str_879:
        db 72,101,108,112,32,111,110,32,119,104,97,116,32,99,111,109,109,97,110,100,63,0
sst_L_str_880:
        db 86,97,108,105,100,32,99,111,109,109,97,110,100,115,58,0
sst_L_str_881:
        db 32,65,66,66,82,69,86,0
sst_L_str_882:
        db 32,32,77,110,101,109,111,110,105,99,58,32,32,0
sst_L_str_883:
        db 115,115,116,46,100,111,99,0
sst_L_str_884:
        db 114,0
sst_L_str_885:
        db 83,112,111,99,107,45,32,32,34,67,97,112,116,97,105,110,44,32,116,104,97,116,32,105,110,102,111,114,109,97,116,105,111,110,32,105,115,32,109,105,115,115,105,110,103,32,102,114,111,109,32,116,104,101,0
sst_L_str_886:
        db 32,32,32,99,111,109,112,117,116,101,114,46,32,89,111,117,32,110,101,101,100,32,116,111,32,102,105,110,100,32,83,83,84,46,68,79,67,32,97,110,100,32,112,117,116,32,105,116,32,105,110,32,116,104,101,0
sst_L_str_887:
        db 32,32,32,99,117,114,114,101,110,116,32,100,105,114,101,99,116,111,114,121,46,34,0
sst_L_str_888:
        db 83,112,111,99,107,45,32,34,67,97,112,116,97,105,110,44,32,116,104,101,114,101,32,105,115,32,110,111,32,105,110,102,111,114,109,97,116,105,111,110,32,111,110,32,116,104,97,116,32,99,111,109,109,97,110,100,46,34,0
sst_L_str_889:
        db 83,112,111,99,107,45,32,34,67,97,112,116,97,105,110,44,32,73,39,118,101,32,102,111,117,110,100,32,116,104,101,32,102,111,108,108,111,119,105,110,103,32,105,110,102,111,114,109,97,116,105,111,110,58,34,0
sst_L_str_890:
        db 42,42,42,42,42,42,0
sst_L_str_891:
        db 8,32,8,0
sst_L_str_892:
        db 27,91,50,74,27,91,48,59,48,72,0
sst_L_str_893:
        db 70,105,108,101,32,119,114,105,116,101,32,102,97,105,108,101,100,46,10,0
sst_L_str_894:
        db 42,42,42,67,82,73,84,73,67,65,76,32,72,73,84,45,45,0
sst_L_str_895:
        db 32,97,110,100,32,0
sst_L_str_896:
        db 32,100,97,109,97,103,101,100,46,0
sst_L_str_897:
        db 42,42,42,83,104,105,101,108,100,115,32,107,110,111,99,107,101,100,32,100,111,119,110,46,0
sst_L_str_898:
        db 42,42,42,67,108,111,97,107,105,110,103,32,100,101,118,105,99,101,32,114,101,110,100,101,114,101,100,32,105,110,111,112,101,114,97,116,105,118,101,46,0
sst_L_str_899:
        db 83,112,111,99,107,45,32,32,34,66,114,105,100,103,101,32,116,111,32,115,105,99,107,98,97,121,46,32,32,68,114,46,32,77,99,67,111,121,44,0
sst_L_str_900:
        db 32,32,73,32,114,101,99,111,109,109,101,110,100,32,97,110,32,105,109,109,101,100,105,97,116,101,32,114,101,118,105,101,119,32,111,102,0
sst_L_str_901:
        db 32,32,116,104,101,32,67,97,112,116,97,105,110,39,115,32,112,115,121,99,104,111,108,111,103,105,99,97,108,32,112,114,111,102,105,108,101,46,0
sst_L_str_902:
        db 83,117,108,117,45,32,32,34,67,97,112,116,97,105,110,33,32,83,104,105,101,108,100,32,109,97,108,102,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,42,34,0
sst_L_str_903:
        db 83,117,108,117,45,32,32,34,67,97,112,116,97,105,110,33,32,83,104,105,101,108,100,32,109,97,108,102,117,110,99,116,105,111,110,33,32,80,104,97,115,101,114,32,102,105,114,101,32,99,111,110,116,97,105,110,101,100,33,34,0
sst_L_str_904:
        db 76,116,46,32,85,104,117,114,97,45,32,32,34,83,105,114,44,32,97,108,108,32,100,101,99,107,115,32,114,101,112,111,114,116,105,110,103,32,100,97,109,97,103,101,46,34,0
sst_L_str_905:
        db 77,99,67,111,121,32,116,111,32,98,114,105,100,103,101,45,32,34,83,101,118,101,114,101,32,114,97,100,105,97,116,105,111,110,32,98,117,114,110,115,44,32,74,105,109,46,0
sst_L_str_906:
        db 32,99,97,115,117,97,108,116,105,101,115,32,115,111,32,102,97,114,46,34,0
sst_L_str_907:
        db 80,104,97,115,101,114,32,101,110,101,114,103,121,32,100,105,115,112,101,114,115,101,100,32,98,121,32,115,104,105,101,108,100,115,46,0
sst_L_str_908:
        db 69,110,101,109,121,32,117,110,97,102,102,101,99,116,101,100,46,0
sst_L_str_909:
        db 87,101,97,112,111,110,115,32,111,102,102,105,99,101,114,32,83,117,108,117,45,32,32,34,80,104,97,115,101,114,115,32,111,118,101,114,104,101,97,116,101,100,44,32,115,105,114,46,34,0
sst_L_str_910:
        db 68,117,109,109,121,33,32,89,111,117,32,99,97,110,39,116,32,108,101,97,118,101,32,115,116,97,110,100,97,114,100,32,111,114,98,105,116,32,117,110,116,105,108,32,121,111,117,0
sst_L_str_911:
        db 97,114,101,32,98,97,99,107,32,97,98,111,97,114,100,32,116,104,101,32,0
sst_L_str_912:
        db 67,111,109,112,117,116,101,114,32,100,97,109,97,103,101,100,59,32,109,97,110,117,97,108,32,110,97,118,105,103,97,116,105,111,110,32,111,110,108,121,0
sst_L_str_913:
        db 67,111,109,112,117,116,101,114,32,100,97,109,97,103,101,100,59,32,109,97,110,117,97,108,32,109,111,118,101,109,101,110,116,32,111,110,108,121,0
sst_L_str_914:
        db 77,97,110,117,97,108,32,111,114,32,97,117,116,111,109,97,116,105,99,45,32,0
sst_L_str_915:
        db 40,77,97,110,117,97,108,32,110,97,118,105,103,97,116,105,111,110,32,97,115,115,117,109,101,100,46,41,0
sst_L_str_916:
        db 40,77,97,110,117,97,108,32,109,111,118,101,109,101,110,116,32,97,115,115,117,109,101,100,46,41,0
sst_L_str_917:
        db 84,97,114,103,101,116,32,113,117,97,100,114,97,110,116,32,111,114,32,113,117,97,100,114,97,110,116,38,115,101,99,116,111,114,45,32,0
sst_L_str_918:
        db 68,101,115,116,105,110,97,116,105,111,110,32,115,101,99,116,111,114,32,111,114,32,113,117,97,100,114,97,110,116,38,115,101,99,116,111,114,45,32,0
sst_L_str_919:
        db 72,101,108,109,115,109,97,110,32,83,117,108,117,45,32,34,67,111,117,114,115,101,32,108,111,99,107,101,100,32,105,110,32,102,111,114,0
sst_L_str_920:
        db 69,110,115,105,103,110,32,67,104,101,107,111,118,45,32,34,67,111,117,114,115,101,32,108,97,105,100,32,105,110,44,32,67,97,112,116,97,105,110,46,34,0
sst_L_str_921:
        db 88,32,97,110,100,32,89,32,100,105,115,112,108,97,99,101,109,101,110,116,115,45,32,0
sst_L_str_922:
        db 72,101,108,109,115,109,97,110,32,83,117,108,117,45,32,34,65,121,101,44,32,83,105,114,46,34,0
sst_L_str_923:
        db 32,97,100,118,97,110,99,101,115,32,116,111,0
sst_L_str_924:
        db 32,114,101,116,114,101,97,116,115,32,116,111,0
sst_L_str_925:
        db 32,101,115,99,97,112,101,115,32,116,111,0
sst_L_str_926:
        db 32,40,97,110,100,32,114,101,103,97,105,110,115,32,115,116,114,101,110,103,116,104,41,46,0
sst_L_str_927:
        db 32,32,32,97,32,112,108,97,110,101,116,32,105,110,0
sst_L_str_928:
        db 32,104,97,115,32,98,101,101,110,32,100,101,115,116,114,111,121,101,100,0
sst_L_str_929:
        db 32,32,32,98,121,32,116,104,101,32,83,117,112,101,114,45,99,111,109,109,97,110,100,101,114,46,34,0
align 16
sst_initial:
        align 16
        game_device = sst_rw + ($ - sst_initial)
        dq sst_L_str
        dq sst_L_str_1
        dq sst_L_str_2
        dq sst_L_str_3
        dq sst_L_str_4
        dq sst_L_str_5
        dq sst_L_str_6
        dq sst_L_str_7
        dq sst_L_str_8
        dq sst_L_str_9
        dq sst_L_str_10
        dq sst_L_str_11
        dq sst_L_str_12
        dq sst_L_str_13
        dq sst_L_str_14
        dq sst_L_str_15
        dq sst_L_str_16
        align 8
        game_linep = sst_rw + ($ - sst_initial)
        dq game_line
        align 16
        game_srscan.requests = sst_rw + ($ - sst_initial)
        db 3 dup 0
        db 100,97,0
        db 99,111,0
        db 112,111,0
        db 108,115,0
        db 119,97,0
        db 101,110,0
        db 116,111,0
        db 115,104,0
        db 107,108,0
        db 116,105,0
        game_classes = sst_rw + ($ - sst_initial)
        db 2 dup 0
        db 77,0
        db 78,0
        db 79,0
sst_initial_end:
align 8
sst_constructors:
sst_constructors_end:
virtual at tool_bss
        align 4
game_nulplanet:
        rb 20
        align 4
game_coordfixed:
        dd 0
        align 4
game_fromcommandline:
        dd 0
        align 16
game_line:
        rb 128
        align 8
game_a:
        rb 456
        align 4
game_linecount:
        rb 4
        align 8
game_aaitem:
        dq 0x0000000000000000
        align 16
game_citem:
        rb 24
        align 8
game_d:
        rb 1096
        align 8
game_snapsht:
        rb 1096
        align 16
game_quad:
        rb 121
        align 16
game_kx:
        rb 84
        align 16
game_ky:
        rb 84
        align 16
game_starch:
        rb 324
        align 16
game_kpower:
        rb 168
        align 16
game_kdist:
        rb 168
        align 16
game_kavgd:
        rb 168
        align 16
game_damage:
        rb 136
        align 16
game_future:
        rb 72
game_passwd:
        rb 10
        align 4
game_height:
        rb 4
        align 4
game_iskill:
        dd 0
        align 8
game_perdate:
        dq 0x0000000000000000
        align 4
game_iscore:
        dd 0
        align 4
game_seed:
        rb 4
        align 8
game_stream:
        rb 8336
align 16
sst_rw:
        rb sst_initial_end - sst_initial
end virtual
