; Generated native x86-64 assembly.
irc_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2600
        mov rbx, rdi
        lea rdi, [tabs]
        lea rdx, [irc_L_str]
        push 64
        pop r14
        mov esi, r14d
        call copy
        lea rdi, [nick]
        lea rdx, [irc_L_str_1]
        push 32
        pop rsi
        call copy
        lea rdi, [realname]
        lea rdx, [irc_L_str_2]
        mov esi, r14d
        call copy
        lea rdi, [irc_L_str_3]
        call info
        lea rdi, [irc_L_str_4]
        call info
        cmp byte[rbx], 0
        je irc_LBB0_2
        mov rdi, rbx
        call connect_to
irc_LBB0_2:
        lea r14, [rx_line]
        lea r13, [tabs]
irc_LBB0_3:
        mov eax, dword[phase]
        test eax, eax
        sete cl
        test byte[exit_after_quit], cl
        jne irc_LBB0_202
        cmp byte[dirty], 1
        jne irc_LBB0_18
        xor edi, edi
        xor esi, esi
        mov edx, 760
        mov ecx, 414
        mov r8d, 1582386
        call irc_box
        mov ebx, dword[active]
        mov eax, ebx
        xor edx, edx
        push 6
        pop rcx
        div ecx
        sub ebx, edx
        cmp ebx, 14
        push 14
        pop rcx
        cmovae ebx, ecx
        add ebx, 6
        imul r15, rax, 6
        imul r12, rax, 188736
        add r12, r13
        push 4
        pop rax
        mov r13d, eax
irc_LBB0_6:
        cmp r15, rbx
        jae irc_LBB0_10
        cmp byte[r12], 0
        je irc_LBB0_9
        lea r14, [rbp - 2640]
        mov rdi, r14
        push 15
        pop rsi
        mov rdx, r12
        call copy
        mov eax, dword[active]
        cmp r15, rax
        mov r8d, 2505548
        mov eax, 3561074
        cmove r8d, eax
        mov edi, r13d
        push 5
        pop rsi
        push 122
        pop rdx
        push 21
        pop rcx
        call irc_box
        lea edi, [r13 + 4]
        push 7
        pop rsi
        mov edx, 15330802
        mov rcx, r14
        call irc_text
irc_LBB0_9:
        inc r15
        add r13d, 125
        add r12, 31456
        jmp irc_LBB0_6
irc_LBB0_10:
        mov eax, dword[active]
        imul rcx, rax, 31456
        lea rax, [tabs]
        lea r15, [rcx + rax]
        add r15, 64
        cmp byte[r15], 0
        mov qword[rbp - 48], rcx
        lea r12, [rax + rcx]
        mov rdx, r15
        cmove rdx, r12
        lea rbx, [rbp - 2640]
        mov rdi, rbx
        push 93
        pop rsi
        call copy
        push 8
        pop rdi
        push 29
        pop rsi
        mov edx, 11397364
        mov rcx, rbx
        call irc_text
        mov edi, 588
        push 48
        pop rsi
        mov edx, 172
        mov ecx, 322
        mov r8d, 2505548
        call irc_box
        mov r13d, dword[r15 + 31364]
        sub r13d, dword[r15 + 31368]
        mov eax, 0
        cmovb r13d, eax
        mov r14d, r13d
        sub r14d, 20
        cmovb r14d, eax
        push 49
        pop rbx
irc_LBB0_11:
        cmp r14d, r13d
        jae irc_LBB0_13
        mov ecx, dword[r12 + 31424]
        lea eax, [rcx + r14]
        xor edx, edx
        push 96
        pop rsi
        div esi
        imul eax, eax, 96
        sub ecx, eax
        add ecx, r14d
        imul rax, rcx, 288
        lea rcx, [r15 + rax]
        add rcx, 3716
        mov edx, dword[rcx - 4]
        push 8
        pop rdi
        mov esi, ebx
        call irc_text
        inc r14d
        add ebx, 16
        jmp irc_LBB0_11
irc_LBB0_13:
        mov r15d, dword[r12 + 31448]
        imul rax, r15, 36
        mov rcx, qword[rbp - 48]
        add rcx, rax
        lea r14, [tabs]
        lea rbx, [r14 + rcx]
        add rbx, 320
        mov r13d, r15d
        shl r13d, 4
        add r13d, 49
        lea r14, [rx_line]
irc_LBB0_14:
        mov eax, dword[r12 + 31444]
        cmp r15, rax
        jae irc_LBB0_17
        mov eax, dword[r12 + 31448]
        lea ecx, [rax + 20]
        cmp r15, rcx
        jae irc_LBB0_17
        shl eax, 4
        mov esi, r13d
        sub esi, eax
        mov edi, 592
        mov edx, 15330802
        mov rcx, rbx
        call irc_text
        inc r15
        add rbx, 36
        add r13d, 16
        jmp irc_LBB0_14
irc_LBB0_17:
        push 4
        pop rdi
        mov esi, 380
        mov edx, 752
        push 28
        pop rcx
        mov r8d, 2505548
        call irc_box
        push 8
        pop rdi
        mov esi, 386
        mov edx, 11397364
        lea rcx, [irc_L_str_13]
        call irc_text
        mov ecx, dword[input_len]
        sub ecx, 90
        mov eax, 0
        cmovb ecx, eax
        lea rax, [input]
        add rcx, rax
        push 25
        pop rdi
        mov esi, 386
        mov edx, 15330802
        call irc_text
        mov edi, 760
        mov esi, 414
        call present
        mov byte[dirty], 0
        mov eax, dword[phase]
        lea r13, [tabs]
irc_LBB0_18:
        xor ecx, ecx
        cmp eax, 1
        setae cl
        lea rdx, [4*rcx - 1]
        push 15
        pop rdi
        push 3
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r15b, 1
        je irc_LBB0_60
        call key_event
        cmp eax, 256
        setb cl
        test ax, ax
        sets dl
        or dl, cl
        jne irc_LBB0_60
        mov ecx, eax
        shr ecx, 8
        cmp ecx, 1
        je irc_LBB0_51
        cmp ecx, 14
        je irc_LBB0_36
        mov ebx, dword[active]
        imul rsi, rbx, 31456
        add rsi, r13
        cmp ecx, 337
        je irc_LBB0_49
        cmp ecx, 28
        je irc_LBB0_40
        cmp ecx, 328
        je irc_LBB0_30
        cmp ecx, 329
        je irc_LBB0_34
        cmp ecx, 336
        je irc_LBB0_32
        cmp ecx, 15
        push 20
        pop rcx
        jne irc_LBB0_38
irc_LBB0_28:
        inc ebx
        mov eax, ebx
        xor edx, edx
        div ecx
        mov ebx, edx
        imul rax, rbx, 31456
        cmp byte[rax + r13], 0
        je irc_LBB0_28
        mov dword[active], ebx
        jmp irc_LBB0_59
irc_LBB0_30:
        mov eax, dword[rsi + 31448]
        test eax, eax
        je irc_LBB0_59
        dec eax
        mov dword[rsi + 31448], eax
        jmp irc_LBB0_59
irc_LBB0_32:
        mov eax, dword[rsi + 31448]
        lea ecx, [rax + 20]
        cmp ecx, dword[rsi + 31444]
        jae irc_LBB0_59
        inc eax
        mov dword[rsi + 31448], eax
        jmp irc_LBB0_59
irc_LBB0_34:
        mov eax, dword[rsi + 31432]
        lea ecx, [rax + 20]
        cmp ecx, dword[rsi + 31428]
        jae irc_LBB0_59
        inc eax
        mov dword[rsi + 31432], eax
        jmp irc_LBB0_59
irc_LBB0_36:
        mov eax, dword[input_len]
        test eax, eax
        je irc_LBB0_59
        dec eax
        mov dword[input_len], eax
        lea rcx, [input]
        mov byte[rax + rcx], 0
        jmp irc_LBB0_59
irc_LBB0_38:
        movzx ecx, al
        add ecx, -32
        cmp ecx, 95
        setb dl
        mov ecx, dword[input_len]
        cmp ecx, 400
        setb sil
        and sil, dl
        cmp sil, 1
        jne irc_LBB0_59
        mov ecx, ecx
        lea rdx, [rcx + 1]
        mov dword[input_len], edx
        lea rdx, [input]
        mov byte[rcx + rdx], al
        mov byte[rcx + rdx + 1], 0
        jmp irc_LBB0_59
irc_LBB0_40:
        cmp dword[input_len], 0
        je irc_LBB0_58
        cmp byte[input], 47
        jne irc_LBB0_52
        mov qword[rbp - 64], rsi
        mov qword[rbp - 48], r15
        lea r12, [rbp - 2640]
        mov rdi, r12
        mov esi, 401
        lea rdx, [input+1]
        call copy
        mov qword[rbp - 72], r12
        lea rdi, [rbp - 72]
        call next_word
        mov r15, rax
        mov r12, qword[rbp - 72]
        dec r12
irc_LBB0_43:
        movzx r13d, byte[r12 + 1]
        inc r12
        cmp r13d, 32
        je irc_LBB0_43
        mov qword[rbp - 72], r12
        mov rdi, r15
        lea rsi, [irc_L_str_17]
        call equal
        test eax, eax
        jne irc_LBB0_46
        mov rdi, r15
        lea rsi, [irc_L_str_18]
        call equal
        test eax, eax
        je irc_LBB0_132
irc_LBB0_46:
        mov rdi, r12
        call connect_to
irc_LBB0_47:
        lea r13, [tabs]
irc_LBB0_48:
        mov r15, qword[rbp - 48]
        jmp irc_LBB0_58
irc_LBB0_49:
        mov eax, dword[rsi + 31432]
        test eax, eax
        je irc_LBB0_59
        dec eax
        mov dword[rsi + 31432], eax
        jmp irc_LBB0_59
irc_LBB0_51:
        mov byte[exit_after_quit], 1
        lea rdi, [irc_L_str_5]
        call quit_session
        jmp irc_LBB0_59
irc_LBB0_52:
        test ebx, ebx
        je irc_LBB0_56
        cmp dword[rsi + 31436], 0
        je irc_LBB0_55
        cmp dword[rsi + 31440], 0
        je irc_LBB0_56
irc_LBB0_55:
        mov edi, ebx
        lea rdx, [input]
        xor ecx, ecx
        call say
        jmp irc_LBB0_58
irc_LBB0_56:
        lea rdi, [irc_L_str_16]
irc_LBB0_57:
        call info
irc_LBB0_58:
        and dword[input_len], 0
        mov byte[input], 0
irc_LBB0_59:
        mov byte[dirty], 1
irc_LBB0_60:
        test r15b, 2
        je irc_LBB0_69
        call click_event
        test eax, eax
        js irc_LBB0_69
        movzx edx, ax
        lea ecx, [rax - 327680]
        cmp ecx, 1376256
        setb sil
        lea ecx, [rdx - 4]
        cmp ecx, 750
        setb dil
        and dil, sil
        cmp dil, 1
        jne irc_LBB0_65
        mov esi, dword[active]
        mov eax, esi
        xor edx, edx
        push 6
        pop rdi
        div edi
        sub esi, edx
        mov eax, ecx
        xor edx, edx
        mov cx, 125
        div cx
        movzx eax, ax
        add eax, esi
        cmp eax, 19
        ja irc_LBB0_69
        mov ecx, eax
        imul rcx, rcx, 31456
        cmp byte[rcx + r13], 0
        jne irc_LBB0_68
        jmp irc_LBB0_69
irc_LBB0_65:
        cmp edx, 592
        setb cl
        lea edx, [rax - 3211264]
        cmp edx, 20971520
        setae dl
        or dl, cl
        jne irc_LBB0_69
        shr eax, 16
        mov ecx, dword[active]
        imul rcx, rcx, 31456
        add eax, -49
        shr eax, 4
        add eax, dword[rcx + r13 + 31448]
        cmp eax, dword[rcx + r13 + 31444]
        jae irc_LBB0_69
        add rcx, r13
        mov eax, eax
        imul rax, rax, 36
        lea rdi, [rcx + rax]
        add rdi, 320
        call skip_prefix
        mov rdi, rax
        push 1
        pop rsi
        call find_tab
        test eax, eax
        js irc_LBB0_69
irc_LBB0_68:
        mov dword[active], eax
        mov byte[dirty], 1
irc_LBB0_69:
        mov eax, dword[phase]
        test eax, eax
        je irc_LBB0_3
        cmp eax, 3
        je irc_LBB0_76
        cmp eax, 2
        je irc_LBB0_80
        cmp eax, 1
        jne irc_LBB0_77
        call resolve_poll
        test rax, rax
        js irc_LBB0_128
        je irc_LBB0_127
        mov rbx, rax
        push 13
        pop rdi
        push 24
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov edi, ebx
        call begin_tcp
        jmp irc_LBB0_3
irc_LBB0_76:
        call clock_ticks
        cmp rax, qword[deadline]
        jge irc_LBB0_83
irc_LBB0_77:
        mov eax, dword[tx_start]
        mov ecx, dword[tx_end]
        sub ecx, eax
        je irc_LBB0_86
        lea rdx, [tx]
        add rax, rdx
        push 13
        pop rdi
        push 46
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call native_call
        test rax, rax
        jle irc_LBB0_84
        add eax, dword[tx_start]
        mov dword[tx_start], eax
        jmp irc_LBB0_86
irc_LBB0_80:
        push 13
        pop rdi
        push 51
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js irc_LBB0_130
        je irc_LBB0_129
        lea rdi, [irc_L_str_26]
        lea rbx, [nick]
        mov rsi, rbx
        lea rcx, [irc_L_str_5]
        mov rdx, rcx
        call send_parts
        lea rdi, [irc_L_str_62]
        mov rsi, rbx
        lea rdx, [irc_L_str_63]
        lea rcx, [realname]
        call send_parts
        mov dword[phase], 3
        call clock_ticks
        add rax, 4500
        mov qword[deadline], rax
        jmp irc_LBB0_3
irc_LBB0_83:
        lea rdi, [irc_L_str_64]
        call disconnect
        jmp irc_LBB0_3
irc_LBB0_84:
        cmp rax, -12
        jne irc_LBB0_131
        mov eax, dword[tx_start]
irc_LBB0_86:
        cmp eax, dword[tx_end]
        jne irc_LBB0_88
        and dword[tx_end], 0
        and dword[tx_start], 0
        cmp dword[phase], 5
        jne irc_LBB0_90
        jmp irc_LBB0_125
irc_LBB0_88:
        cmp dword[phase], 5
        jne irc_LBB0_90
        call clock_ticks
        cmp rax, qword[deadline]
        jge irc_LBB0_125
irc_LBB0_90:
        xor ebx, ebx
irc_LBB0_91:
        cmp ebx, 3
        ja irc_LBB0_3
        mov eax, dword[tx_end]
        sub eax, dword[tx_start]
        cmp eax, 6143
        ja irc_LBB0_3
        mov ecx, 1024
        push 13
        pop rdi
        push 47
        pop rsi
        lea rdx, [rbp - 1104]
        xor r8d, r8d
        call native_call
        cmp rax, -12
        je irc_LBB0_3
        test rax, rax
        jle irc_LBB0_126
        mov r15, r13
        mov r12d, eax
        xor r13d, r13d
irc_LBB0_96:
        cmp r13, r12
        je irc_LBB0_124
        mov al, byte[rbp + r13 - 1104]
        cmp al, 10
        jne irc_LBB0_103
        cmp byte[rx_discard], 0
        jne irc_LBB0_122
        mov eax, dword[rx_len]
        test eax, eax
        je irc_LBB0_107
        lea ecx, [rax - 1]
        cmp byte[rcx + r14], 13
        jne irc_LBB0_102
        mov dword[rx_len], ecx
        mov eax, ecx
irc_LBB0_102:
        cmp eax, 510
        jbe irc_LBB0_108
        jmp irc_LBB0_122
irc_LBB0_103:
        test al, al
        sete dl
        mov ecx, dword[rx_len]
        cmp ecx, 511
        sete sil
        or sil, dl
        cmp sil, 1
        jne irc_LBB0_105
        mov byte[rx_discard], 1
        jmp irc_LBB0_123
irc_LBB0_105:
        cmp byte[rx_discard], 0
        jne irc_LBB0_123
        mov ecx, ecx
        lea edx, [rcx + 1]
        mov dword[rx_len], edx
        mov byte[rcx + r14], al
        jmp irc_LBB0_123
irc_LBB0_107:
        xor eax, eax
irc_LBB0_108:
        mov eax, eax
        mov byte[rax + r14], 0
        mov ecx, dword[wire_encoding]
        test ecx, ecx
        je irc_LBB0_120
        cmp ecx, 1
        lea rcx, [irc_cp1251]
        lea rdx, [irc_cp866]
        cmove rcx, rdx
        add rcx, -256
        xor edx, edx
        lea rsi, [rbp - 2640]
irc_LBB0_110:
        cmp rax, rdx
        je irc_LBB0_119
        mov dil, byte[rdx + r14]
        test dil, dil
        jns irc_LBB0_113
        movzx edi, dil
        movzx edi, word[rcx + 2*rdi]
        cmp di, 127
        ja irc_LBB0_115
irc_LBB0_113:
        mov byte[rsi], dil
irc_LBB0_114:
        inc rsi
        inc rdx
        jmp irc_LBB0_110
irc_LBB0_115:
        cmp di, 2047
        ja irc_LBB0_117
        lea r9, [rsi + 1]
        mov r8d, edi
        shr r8d, 6
        or r8b, -64
        jmp irc_LBB0_118
irc_LBB0_117:
        movzx r10d, di
        mov r8d, r10d
        shr r8d, 12
        or r8b, -32
        shr r10d, 6
        and r10b, 63
        or r10b, -128
        lea r9, [rsi + 2]
        mov byte[rsi + 1], r10b
irc_LBB0_118:
        mov byte[rsi], r8b
        and dil, 63
        or dil, -128
        mov byte[r9], dil
        mov rsi, r9
        jmp irc_LBB0_114
irc_LBB0_119:
        mov byte[rsi], 0
        lea rdi, [rbp - 2640]
        jmp irc_LBB0_121
irc_LBB0_120:
        mov rdi, r14
irc_LBB0_121:
        call receive_message
irc_LBB0_122:
        and dword[rx_len], 0
        mov byte[rx_discard], 0
irc_LBB0_123:
        inc r13
        jmp irc_LBB0_96
irc_LBB0_124:
        inc ebx
        mov r13, r15
        jmp irc_LBB0_91
irc_LBB0_125:
        lea rdi, [irc_L_str_15]
        call disconnect
        jmp irc_LBB0_3
irc_LBB0_126:
        lea rdi, [irc_L_str_66]
        lea rax, [irc_L_str_67]
        cmove rdi, rax
        call disconnect
        jmp irc_LBB0_3
irc_LBB0_127:
        call clock_ticks
        cmp rax, qword[deadline]
        jl irc_LBB0_3
irc_LBB0_128:
        lea rdi, [irc_L_str_11]
        call disconnect
        jmp irc_LBB0_3
irc_LBB0_129:
        call clock_ticks
        cmp rax, qword[deadline]
        jl irc_LBB0_3
irc_LBB0_130:
        lea rdi, [irc_L_str_61]
        call disconnect
        jmp irc_LBB0_3
irc_LBB0_131:
        lea rdi, [irc_L_str_65]
        call disconnect
        jmp irc_LBB0_3
irc_LBB0_132:
        mov rdi, r15
        lea rsi, [irc_L_str_19]
        call equal
        test eax, eax
        je irc_LBB0_135
        lea rdi, [irc_L_str_48]
        call info
        lea rdi, [irc_L_str_49]
        call info
        lea rdi, [irc_L_str_50]
        call info
        lea rdi, [irc_L_str_51]
irc_LBB0_134:
        call info
        jmp irc_LBB0_47
irc_LBB0_135:
        mov rdi, r15
        lea rsi, [irc_L_str_20]
        call equal
        test eax, eax
        je irc_LBB0_142
        mov rdi, r12
        lea rsi, [irc_L_str_52]
        call equal
        push 1
        pop rcx
        push 1
        pop rdx
        test eax, eax
        lea r13, [tabs]
        mov r15, qword[rbp - 48]
        jne irc_LBB0_141
        mov rdi, r12
        lea rsi, [irc_L_str_53]
        call equal
        push 2
        pop rcx
        push 2
        pop rdx
        test eax, eax
        jne irc_LBB0_141
        mov rdi, r12
        lea rsi, [irc_L_str_54]
        call equal
        test eax, eax
        jne irc_LBB0_140
        mov rdi, r12
        lea rsi, [irc_L_str_55]
        call equal
        test eax, eax
        je irc_LBB0_158
irc_LBB0_140:
        xor ecx, ecx
        xor edx, edx
irc_LBB0_141:
        mov dword[wire_encoding], ecx
        lea rax, [change_codepage.labels.rel]
        movsxd rcx, dword[rax + 4*rdx]
        add rcx, rax
        mov edi, ebx
        mov esi, 11320525
        lea rdx, [irc_L_str_60]
        lea r8, [irc_L_str_5]
        mov r9, r8
        call log_event
        jmp irc_LBB0_58
irc_LBB0_142:
        mov rdi, r15
        lea rsi, [irc_L_str_21]
        call equal
        test eax, eax
        je irc_LBB0_144
        mov rdi, r12
        call quit_session
        jmp irc_LBB0_47
irc_LBB0_144:
        mov rdi, r15
        lea rsi, [irc_L_str_22]
        call equal
        test eax, eax
        je irc_LBB0_149
        test ebx, ebx
        lea r13, [tabs]
        mov r15, qword[rbp - 48]
        je irc_LBB0_58
        mov rsi, qword[rbp - 64]
        cmp dword[rsi + 31436], 0
        je irc_LBB0_154
        cmp dword[rsi + 31440], 0
        je irc_LBB0_154
        lea rdi, [irc_L_str_23]
        lea rcx, [irc_L_str_5]
        mov rdx, rcx
        call send_parts
        jmp irc_LBB0_58
irc_LBB0_149:
        mov rdi, r15
        lea rsi, [irc_L_str_24]
        call equal
        test eax, eax
        je irc_LBB0_155
        mov rdi, r12
        push 31
        pop rsi
        call token
        test eax, eax
        je irc_LBB0_159
        mov eax, dword[phase]
        add eax, -3
        cmp eax, 1
        lea r13, [tabs]
        ja irc_LBB0_160
        lea rdi, [irc_L_str_26]
        mov rsi, r12
        lea rcx, [irc_L_str_5]
        mov rdx, rcx
        call send_parts
        test eax, eax
        mov r15, qword[rbp - 48]
        jne irc_LBB0_58
        lea rdi, [irc_L_str_27]
        jmp irc_LBB0_57
irc_LBB0_154:
        mov byte[rsi], 0
        and dword[active], 0
        jmp irc_LBB0_58
irc_LBB0_155:
        mov qword[rbp - 56], r15
        mov rdi, r15
        lea rsi, [irc_L_str_28]
        call equal
        mov ecx, dword[phase]
        test eax, eax
        je irc_LBB0_161
        test ecx, ecx
        je irc_LBB0_170
        lea rdi, [irc_L_str_29]
        jmp irc_LBB0_134
irc_LBB0_158:
        lea rdi, [irc_L_str_56]
        jmp irc_LBB0_57
irc_LBB0_159:
        lea rdi, [irc_L_str_25]
        jmp irc_LBB0_134
irc_LBB0_160:
        lea rdi, [nick]
        push 32
        pop rsi
        mov rdx, r12
        call copy
        jmp irc_LBB0_48
irc_LBB0_161:
        cmp ecx, 4
        jne irc_LBB0_172
        mov rdi, qword[rbp - 56]
        lea rsi, [irc_L_str_31]
        call equal
        test eax, eax
        jne irc_LBB0_165
        mov rdi, qword[rbp - 56]
        lea rsi, [irc_L_str_32]
        call equal
        test eax, eax
        jne irc_LBB0_165
        mov rdi, qword[rbp - 56]
        lea rsi, [irc_L_str_33]
        call equal
        test eax, eax
        je irc_LBB0_182
irc_LBB0_165:
        lea rdi, [rbp - 72]
        call next_word
        mov r15, rax
        mov r12, qword[rbp - 72]
        dec r12
irc_LBB0_166:
        cmp byte[r12 + 1], 32
        lea r12, [r12 + 1]
        je irc_LBB0_166
        mov rdi, r15
        push 1
        pop rsi
        call find_tab
        test eax, eax
        js irc_LBB0_173
        mov ebx, eax
        mov rdi, qword[rbp - 56]
        lea rsi, [irc_L_str_31]
        call equal
        test eax, eax
        je irc_LBB0_175
        mov dword[active], ebx
        jmp irc_LBB0_181
irc_LBB0_170:
        test r13d, r13d
        lea r13, [tabs]
        mov r15, qword[rbp - 48]
        je irc_LBB0_58
        lea rdi, [realname]
        push 64
        pop rsi
        mov rdx, r12
        call copy
        jmp irc_LBB0_58
irc_LBB0_172:
        lea rdi, [irc_L_str_30]
        jmp irc_LBB0_134
irc_LBB0_173:
        lea rdi, [irc_L_str_34]
irc_LBB0_174:
        call info
        jmp irc_LBB0_181
irc_LBB0_175:
        mov rdi, qword[rbp - 56]
        lea rsi, [irc_L_str_33]
        call equal
        test eax, eax
        je irc_LBB0_178
        lea rdi, [rbp - 1104]
        mov esi, 401
        lea r14, [irc_L_str_35]
        mov rdx, r14
        call copy
        mov r13d, eax
        mov eax, eax
        lea rdi, [rax + rbp]
        add rdi, -1104
        mov esi, 401
        sub esi, r13d
        mov rdx, r12
        call copy
        add eax, r13d
        lea rdi, [rax + rbp]
        add rdi, -1104
        mov esi, 401
        sub esi, eax
        mov rdx, r14
        call copy
        cmp byte[r12], 0
        je irc_LBB0_181
        mov edi, ebx
        mov rsi, r15
        lea rdx, [rbp - 1104]
        jmp irc_LBB0_179
irc_LBB0_178:
        mov edi, ebx
        mov rsi, r15
        mov rdx, r12
irc_LBB0_179:
        xor ecx, ecx
irc_LBB0_180:
        call say
irc_LBB0_181:
        lea r13, [tabs]
        lea r14, [rx_line]
        jmp irc_LBB0_48
irc_LBB0_182:
        mov rdi, qword[rbp - 56]
        lea rsi, [irc_L_str_36]
        call equal
        test eax, eax
        je irc_LBB0_187
        test ebx, ebx
        je irc_LBB0_196
        mov rax, qword[rbp - 64]
        cmp dword[rax + 31436], 0
        je irc_LBB0_186
        mov rax, qword[rbp - 64]
        cmp dword[rax + 31440], 0
        je irc_LBB0_196
irc_LBB0_186:
        mov edi, ebx
        mov rsi, qword[rbp - 64]
        mov rdx, r12
        push 1
        pop rcx
        jmp irc_LBB0_180
irc_LBB0_187:
        mov rdi, qword[rbp - 56]
        lea rsi, [irc_L_str_37]
        call equal
        test eax, eax
        je irc_LBB0_191
        test r13d, r13d
        je irc_LBB0_199
        cmp r13d, 43
        ja irc_LBB0_199
        mov eax, r13d
        mov rcx, 9113920602112
        bt rcx, rax
        jae irc_LBB0_199
irc_LBB0_191:
        lea rax, [rbp - 2640]
irc_LBB0_192:
        mov cl, byte[rax]
        test cl, cl
        je irc_LBB0_197
        lea edx, [rcx - 97]
        cmp dl, 25
        ja irc_LBB0_195
        add cl, -32
        mov byte[rax], cl
irc_LBB0_195:
        inc rax
        jmp irc_LBB0_192
irc_LBB0_196:
        lea rdi, [irc_L_str_16]
        jmp irc_LBB0_174
irc_LBB0_197:
        cmp byte[r12], 0
        lea rsi, [irc_L_str_40]
        lea rcx, [irc_L_str_5]
        cmove rsi, rcx
        lea rdi, [rbp - 2640]
        mov rdx, r12
        call send_parts
        test eax, eax
        lea r13, [tabs]
        lea r14, [rx_line]
        mov r15, qword[rbp - 48]
        jne irc_LBB0_58
        lea rdi, [irc_L_str_41]
        jmp irc_LBB0_57
irc_LBB0_199:
        mov rax, qword[rbp - 64]
        cmp dword[rax + 31440], 0
        je irc_LBB0_201
        test r13d, r13d
        lea rdx, [irc_L_str_38]
        lea rax, [irc_L_str_5]
        cmove rdx, rax
        lea rdi, [irc_L_str_23]
        mov rsi, qword[rbp - 64]
        mov rcx, r12
        call send_parts
        jmp irc_LBB0_181
irc_LBB0_201:
        lea rdi, [irc_L_str_39]
        jmp irc_LBB0_174
irc_LBB0_202:
        add rsp, 2600
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        xor eax, eax
irc_LBB1_1:
        lea ecx, [rax + 1]
        cmp ecx, esi
        jae irc_LBB1_4
        mov cl, byte[rdx + rax]
        test cl, cl
        je irc_LBB1_4
        mov byte[rdi + rax], cl
        inc rax
        jmp irc_LBB1_1
irc_LBB1_4:
        mov byte[rdi + rax], 0
        pop rbp
        ret
info:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        mov edi, dword[active]
        lea rcx, [irc_L_str_5]
        mov esi, 11320525
        mov r8, rcx
        mov r9, rcx
        pop rbp
        jmp log_event
connect_to:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rdi
        xor ebx, ebx
        mov rcx, 288230380446679041
irc_LBB3_1:
        mov ebx, ebx
        movzx eax, byte[r14 + rbx]
        cmp rax, 58
        ja irc_LBB3_3
        bt rcx, rax
        jb irc_LBB3_4
irc_LBB3_3:
        inc ebx
        jmp irc_LBB3_1
irc_LBB3_4:
        mov ecx, -254
        lea edx, [rbx + rcx]
        cmp edx, ecx
        jbe irc_LBB3_5
        test eax, eax
        je irc_LBB3_8
        cmp eax, 58
        jne irc_LBB3_5
        lea rax, [r14 + rbx]
        inc rax
        xor r12d, r12d
irc_LBB3_15:
        mov cl, byte[rax]
        cmp cl, 48
        jl irc_LBB3_19
        cmp cl, 57
        ja irc_LBB3_19
        cmp r12d, 65535
        ja irc_LBB3_19
        imul edx, r12d, 10
        add cl, -48
        movzx r12d, cl
        add r12d, edx
        inc rax
        jmp irc_LBB3_15
irc_LBB3_5:
        lea rdi, [irc_L_str_6]
irc_LBB3_6:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp info
irc_LBB3_19:
        test cl, cl
        jne irc_LBB3_21
        lea eax, [r12 - 1]
        cmp eax, 65535
        jb irc_LBB3_9
irc_LBB3_21:
        lea rdi, [irc_L_str_7]
        jmp irc_LBB3_6
irc_LBB3_8:
        mov r12d, 6667
irc_LBB3_9:
        cmp dword[phase], 0
        je irc_LBB3_11
        lea rdi, [irc_L_str_8]
        call disconnect
irc_LBB3_11:
        lea r15, [server]
        mov rdi, r15
        mov rsi, r14
        mov rdx, rbx
        call memcpy
        mov byte[rbx + r15], 0
        mov dword[port], r12d
        and dword[active], 0
        lea rdx, [irc_L_str_9]
        lea r8, [irc_L_str_10]
        lea r9, [irc_L_str_5]
        xor edi, edi
        mov esi, 11397364
        mov rcx, r15
        call log_event
        mov rdi, r15
        call resolve_start
        mov dword[phase], 1
        test rax, rax
        js irc_LBB3_12
        je irc_LBB3_23
        mov rbx, rax
        push 13
        pop rdi
        push 24
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov edi, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp begin_tcp
irc_LBB3_12:
        lea rdi, [irc_L_str_11]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp disconnect
irc_LBB3_23:
        call clock_ticks
        add rax, 800
        mov qword[deadline], rax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
log_event:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 552
        mov ebx, esi
        mov qword[rbp - 80], rdx
        mov qword[rbp - 72], rcx
        mov qword[rbp - 64], r8
        mov qword[rbp - 56], r9
        xor eax, eax
        xor r14d, r14d
irc_LBB4_1:
        cmp rax, 4
        je irc_LBB4_2
        mov rcx, qword[rbp + 8*rax - 80]
irc_LBB4_8:
        mov dl, byte[rcx]
        test dl, dl
        je irc_LBB4_10
        cmp r14d, 512
        jae irc_LBB4_10
        cmp dl, 32
        setb sil
        cmp dl, 127
        sete r8b
        or r8b, sil
        jne irc_LBB4_13
        mov esi, r14d
        inc r14d
        mov byte[rbp + rsi - 592], dl
irc_LBB4_13:
        inc rcx
        jmp irc_LBB4_8
irc_LBB4_10:
        inc rax
        jmp irc_LBB4_1
irc_LBB4_2:
        mov eax, edi
        imul rax, rax, 31456
        lea r15, [tabs]
        add r15, rax
        mov r12d, r14d
        xor r13d, r13d
        xor eax, eax
        xor edx, edx
irc_LBB4_3:
        mov esi, eax
        cmp r12, r13
        je irc_LBB4_4
        cmp byte[rbp + r13 - 592], -64
        jge irc_LBB4_15
        mov ecx, r13d
        sub ecx, eax
        cmp ecx, 280
        jne irc_LBB4_21
        lea rdx, [rsi + rbp]
        add rdx, -592
        mov rdi, r15
        mov esi, ebx
        mov ecx, 280
        call push_row
        xor edx, edx
        mov eax, r13d
        jmp irc_LBB4_21
irc_LBB4_15:
        mov ecx, eax
        neg ecx
        add rcx, r13
        cmp edx, 70
        je irc_LBB4_17
        cmp ecx, 276
        jb irc_LBB4_18
irc_LBB4_17:
        lea rdx, [rsi + rbp]
        add rdx, -592
        mov rdi, r15
        mov esi, ebx
        call push_row
        xor edx, edx
        mov eax, r13d
irc_LBB4_18:
        inc edx
irc_LBB4_21:
        inc r13
        jmp irc_LBB4_3
irc_LBB4_4:
        cmp r12d, eax
        jbe irc_LBB4_6
        lea rdx, [rsi + rbp]
        add rdx, -592
        sub r14d, eax
        mov rdi, r15
        mov esi, ebx
        mov ecx, r14d
        call push_row
irc_LBB4_6:
        mov byte[dirty], 1
        add rsp, 552
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
push_row:
        mov r8, rdx
        mov r11d, dword[rdi + 31424]
        mov r9d, dword[rdi + 31428]
        push 96
        pop r10
        cmp r9d, 96
        jne irc_LBB5_2
        lea eax, [r11 + 1]
        xor edx, edx
        div r10d
        mov dword[rdi + 31424], edx
        mov edx, r10d
        jmp irc_LBB5_3
irc_LBB5_2:
        lea edx, [r9 + 1]
        mov dword[rdi + 31428], edx
irc_LBB5_3:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, dword[rdi + 31432]
        test eax, eax
        sete bl
        lea r14d, [rax + 20]
        cmp r14d, edx
        setae dl
        or dl, bl
        jne irc_LBB5_5
        inc eax
        mov dword[rdi + 31432], eax
irc_LBB5_5:
        add r9d, r11d
        mov eax, r9d
        xor edx, edx
        div r10d
        imul rax, rdx, 288
        lea r14, [rdi + rax]
        add rdi, rax
        add rdi, 3780
        mov dword[rdi - 4], esi
        mov ebx, ecx
        mov rsi, r8
        mov rdx, rbx
        call memcpy
        mov byte[rbx + r14 + 3780], 0
        pop rbx
        pop r14
        pop rbp
        ret
disconnect:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[phase]
        test eax, eax
        je irc_LBB6_6
        cmp eax, 1
        jne irc_LBB6_3
        push 24
        jmp irc_LBB6_4
irc_LBB6_3:
        push 48
irc_LBB6_4:
        pop rsi
        push 13
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
irc_LBB6_6:
        and dword[phase], 0
        and dword[rx_len], 0
        mov byte[rx_discard], 0
        and dword[tx_end], 0
        and dword[tx_start], 0
        mov r12d, 62896
        push 1
        pop r14
        lea r13, [tabs]
        lea r15, [irc_L_str_5]
irc_LBB6_7:
        cmp r12, 660560
        je irc_LBB6_12
        cmp byte[r12 + r13 - 31440], 0
        je irc_LBB6_11
        xorps xmm0, xmm0
        movaps dqword[r12 + r13], xmm0
        cmp byte[rbx], 0
        je irc_LBB6_11
        mov edi, r14d
        mov esi, 11320525
        mov rdx, rbx
        mov rcx, r15
        mov r8, r15
        mov r9, r15
        call log_event
irc_LBB6_11:
        add r12, 31456
        inc r14d
        jmp irc_LBB6_7
irc_LBB6_12:
        cmp byte[rbx], 0
        je irc_LBB6_14
        lea rcx, [irc_L_str_5]
        xor edi, edi
        mov esi, 11320525
        mov rdx, rbx
        mov r8, rcx
        mov r9, rcx
        call log_event
irc_LBB6_14:
        mov byte[dirty], 1
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
begin_tcp:
        push rbp
        mov rbp, rsp
        mov edx, edi
        mov ecx, dword[port]
        push 13
        pop rdi
        push 45
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js irc_LBB7_2
        mov dword[phase], 2
        call clock_ticks
        add rax, 1500
        mov qword[deadline], rax
        pop rbp
        ret
irc_LBB7_2:
        lea rdi, [irc_L_str_12]
        pop rbp
        jmp disconnect
quit_session:
        mov eax, dword[phase]
        lea ecx, [rax - 3]
        cmp ecx, 1
        ja irc_LBB8_2
        push rbp
        mov rbp, rsp
        cmp byte[rdi], 0
        lea rsi, [irc_L_str_2]
        cmovne rsi, rdi
        lea rdi, [irc_L_str_14]
        lea rcx, [irc_L_str_5]
        mov rdx, rcx
        call send_parts
        mov dword[phase], 5
        call clock_ticks
        add rax, 350
        mov qword[deadline], rax
        pop rbp
        ret
irc_LBB8_2:
        cmp eax, 5
        jne irc_LBB8_4
        ret
irc_LBB8_4:
        lea rdi, [irc_L_str_15]
        jmp disconnect
send_parts:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 552
        mov qword[rbp - 80], rdi
        mov qword[rbp - 72], rsi
        mov qword[rbp - 64], rdx
        mov qword[rbp - 56], rcx
        mov edx, dword[wire_encoding]
        cmp edx, 1
        lea rax, [irc_cp866]
        lea rsi, [irc_cp1251]
        cmove rsi, rax
        xor eax, eax
        mov r8d, 2048
        mov r9d, 128
        push 63
        pop r11
        xor r14d, r14d
irc_LBB9_1:
        cmp rax, 4
        je irc_LBB9_6
        mov r15, qword[rbp + 8*rax - 80]
irc_LBB9_3:
        movzx r12d, byte[r15]
        test r12d, r12d
        je irc_LBB9_31
        cmp r14d, 510
        je irc_LBB9_5
        test edx, edx
        sete cl
        lea r13, [r15 + 1]
        test r12b, r12b
        setns r10b
        or r10b, cl
        je irc_LBB9_17
        mov r15, r13
        jmp irc_LBB9_16
irc_LBB9_17:
        lea ecx, [r12 + 11]
        cmp cl, -51
        jae irc_LBB9_19
irc_LBB9_18:
        mov r15, r13
irc_LBB9_24:
        mov r12b, 63
irc_LBB9_16:
        mov ecx, r14d
        inc r14d
        mov byte[rbp + rcx - 592], r12b
        jmp irc_LBB9_3
irc_LBB9_19:
        cmp r12b, -16
        push 3
        pop rcx
        sbb ecx, 0
        mov r10d, r12d
        and r10b, -16
        cmp r10b, -32
        mov ebx, 65536
        cmove ebx, r8d
        cmp r12b, -32
        push 1
        pop rdi
        cmovb ecx, edi
        cmovb ebx, r9d
        mov r10d, r11d
        shr r10d, cl
        and r10d, r12d
        add r15, rcx
        inc r15
irc_LBB9_20:
        sub ecx, 1
        jb irc_LBB9_23
        movzx edi, byte[r13]
        mov r12d, edi
        and r12d, -64
        cmp r12d, 128
        jne irc_LBB9_18
        shl r10d, 6
        inc r13
        and edi, 63
        or r10d, edi
        jmp irc_LBB9_20
irc_LBB9_23:
        cmp r10d, 65533
        je irc_LBB9_24
        cmp r10d, ebx
        jb irc_LBB9_24
        cmp r10d, 65535
        ja irc_LBB9_24
        push -128
        pop r12
irc_LBB9_28:
        test r12, r12
        je irc_LBB9_24
        movzx ecx, word[rsi + 2*r12 + 256]
        cmp r10d, ecx
        je irc_LBB9_16
        inc r12
        jmp irc_LBB9_28
irc_LBB9_31:
        inc rax
        jmp irc_LBB9_1
irc_LBB9_5:
        mov r14d, 510
irc_LBB9_6:
        cmp rax, 4
        setb cl
        test r14d, r14d
        sete dl
        xor eax, eax
        or dl, cl
        jne irc_LBB9_13
        lea esi, [r14 + 2]
        mov edi, dword[tx_end]
        mov ecx, dword[tx_start]
        mov edx, edi
        sub edx, ecx
        mov r8d, 8192
        sub r8d, edx
        cmp esi, r8d
        ja irc_LBB9_13
        lea eax, [r14 + rdi]
        add eax, -8191
        cmp eax, -8193
        jae irc_LBB9_12
        mov edi, edx
        xor eax, eax
        lea rsi, [tx]
irc_LBB9_10:
        cmp rdi, rax
        je irc_LBB9_11
        lea r8d, [rcx + rax]
        mov r8b, byte[r8 + rsi]
        mov byte[rax + rsi], r8b
        inc rax
        jmp irc_LBB9_10
irc_LBB9_11:
        and dword[tx_start], 0
        mov dword[tx_end], edx
irc_LBB9_12:
        lea rbx, [tx]
        add rdi, rbx
        mov edx, r14d
        lea rsi, [rbp - 592]
        call memcpy
        mov eax, dword[tx_end]
        lea ecx, [rax + r14]
        lea edx, [rax + r14]
        inc edx
        mov byte[rcx + rbx], 13
        lea eax, [rax + r14 + 2]
        mov dword[tx_end], eax
        mov byte[rdx + rbx], 10
        push 1
        pop rax
irc_LBB9_13:
        add rsp, 552
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
say:
        cmp dword[phase], 4
        jne irc_LBB10_6
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov rbx, rdx
        cmp byte[rdx], 0
        je irc_LBB10_5
        mov r15d, ecx
        mov r12, rsi
        mov dword[rbp - 44], edi
        lea rdx, [irc_L_str_42]
        lea rdi, [rbp - 144]
        push 96
        pop r13
        mov esi, r13d
        call copy
        mov r14d, eax
        mov eax, eax
        lea rdi, [rax + rbp]
        add rdi, -144
        mov esi, r13d
        sub esi, r14d
        mov rdx, r12
        call copy
        add eax, r14d
        lea rdi, [rax + rbp]
        add rdi, -144
        sub r13d, eax
        test r15d, r15d
        lea rax, [irc_L_str_38]
        lea rdx, [irc_L_str_43]
        cmove rdx, rax
        lea r14, [irc_L_str_5]
        lea r12, [irc_L_str_35]
        cmove r12, r14
        mov esi, r13d
        call copy
        lea rdi, [rbp - 144]
        mov rsi, rbx
        mov rdx, r12
        mov rcx, r14
        call send_parts
        test eax, eax
        je irc_LBB10_3
        test r15d, r15d
        mov eax, 15330802
        mov esi, 11397364
        cmove esi, eax
        lea rax, [irc_L_str_46]
        lea rdx, [irc_L_str_45]
        cmove rdx, rax
        lea rax, [irc_L_str_47]
        lea r8, [irc_L_str_40]
        cmove r8, rax
        lea rcx, [nick]
        mov edi, dword[rbp - 44]
        mov r9, rbx
        call log_event
        jmp irc_LBB10_5
irc_LBB10_6:
        lea rdi, [irc_L_str_30]
        jmp info
irc_LBB10_3:
        lea rdi, [irc_L_str_44]
        call info
irc_LBB10_5:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
next_word:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
irc_LBB11_1:
        mov dl, byte[rax]
        cmp dl, 32
        jne irc_LBB11_2
        inc rax
        mov qword[rdi], rax
        jmp irc_LBB11_1
irc_LBB11_2:
        lea rcx, [rax + 1]
irc_LBB11_3:
        test dl, dl
        je irc_LBB11_7
        movzx edx, dl
        cmp edx, 32
        je irc_LBB11_6
        mov qword[rdi], rcx
        mov dl, byte[rcx]
        inc rcx
        jmp irc_LBB11_3
irc_LBB11_6:
        mov qword[rdi], rcx
        mov byte[rcx - 1], 0
irc_LBB11_7:
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov qword[rbp - 48], rsi
        mov r15, rdi
        xor r14d, r14d
irc_LBB12_1:
        mov al, byte[r15 + r14]
        movzx ebx, al
        mov rcx, qword[rbp - 48]
        movzx r12d, byte[rcx + r14]
        test al, al
        je irc_LBB12_2
        mov edi, ebx
        call fold
        mov r13d, eax
        mov edi, r12d
        call fold
        cmp r13b, al
        jne irc_LBB12_4
        inc r14
        jmp irc_LBB12_1
irc_LBB12_2:
        mov edi, r12d
        call fold
irc_LBB12_4:
        mov r12d, eax
        mov edi, ebx
        call fold
        xor ecx, ecx
        cmp al, r12b
        sete cl
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
token:
        push rbp
        mov rbp, rsp
        movzx ecx, byte[rdi]
        xor eax, eax
        test ecx, ecx
        je irc_LBB13_8
        cmp ecx, 58
        je irc_LBB13_8
        mov eax, esi
        xor ecx, ecx
irc_LBB13_3:
        mov dl, byte[rdi + rcx]
        test dl, dl
        je irc_LBB13_7
        cmp dl, 44
        je irc_LBB13_7
        cmp rcx, rax
        jae irc_LBB13_7
        inc rcx
        cmp dl, 32
        ja irc_LBB13_3
irc_LBB13_7:
        xor eax, eax
        test dl, dl
        sete al
irc_LBB13_8:
        pop rbp
        ret
find_tab:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, esi
        mov rbx, rdi
        push 63
        pop rsi
        call token
        test eax, eax
        je irc_LBB14_1
        push -1
        pop r13
        push -19
        pop r14
        lea r12, [tabs+31456]
irc_LBB14_3:
        test r14, r14
        je irc_LBB14_8
        cmp byte[r12], 0
        je irc_LBB14_5
        mov rdi, r12
        mov rsi, rbx
        call equal
        test eax, eax
        jne irc_LBB14_15
        jmp irc_LBB14_7
irc_LBB14_5:
        lea eax, [r14 + 20]
        test r13d, r13d
        cmovs r13d, eax
irc_LBB14_7:
        inc r14
        add r12, 31456
        jmp irc_LBB14_3
irc_LBB14_8:
        push -1
        pop r14
        test r15d, r15d
        je irc_LBB14_16
        test r13d, r13d
        js irc_LBB14_16
        mov eax, r13d
        imul rax, rax, 31456
        lea r14, [tabs]
        add r14, rax
        mov edx, 31456
        mov rdi, r14
        xor esi, esi
        call memset
        push 64
        pop rsi
        mov rdi, r14
        mov rdx, rbx
        call copy
        movzx eax, byte[rbx]
        cmp rax, 43
        ja irc_LBB14_13
        mov rcx, 9105330667520
        bt rcx, rax
        jae irc_LBB14_13
        push 1
        pop rcx
        jmp irc_LBB14_14
irc_LBB14_1:
        push -1
        pop r14
        jmp irc_LBB14_16
irc_LBB14_15:
        add r14d, 20
        jmp irc_LBB14_16
irc_LBB14_13:
        xor ecx, ecx
        cmp al, 33
        sete cl
irc_LBB14_14:
        mov dword[r14 + 31436], ecx
        mov byte[dirty], 1
        mov r14d, r13d
irc_LBB14_16:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fold:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea ecx, [rax - 65]
        cmp cl, 25
        ja irc_LBB15_2
        or al, 32
        jmp irc_LBB15_3
irc_LBB15_2:
        lea ecx, [rax - 91]
        movzx edx, al
        or al, 32
        cmp cl, 4
        movzx eax, al
        cmovae eax, edx
irc_LBB15_3:
        pop rbp
        ret
skip_prefix:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, 134217795
irc_LBB16_1:
        movzx edx, byte[rax]
        lea esi, [rdx - 37]
        cmp esi, 27
        ja irc_LBB16_2
        bt ecx, esi
        jb irc_LBB16_5
irc_LBB16_2:
        cmp edx, 126
        jne irc_LBB16_3
irc_LBB16_5:
        inc rax
        jmp irc_LBB16_1
irc_LBB16_3:
        pop rbp
        ret
        align 16
irc_LCPI17_0:
        dd 1
        dd 0
        dd 0
        dd 0
        align 4
irc_LCPI17_1:
        dd 1
receive_message:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        mov rdx, rdi
        mov qword[rbp - 88], rdi
        lea rdi, [rbp - 264]
        mov ecx, 144
        xor eax, eax
        rep stosb
        mov al, byte[rdx]
        cmp al, 64
        jne irc_LBB17_2
        lea rbx, [rbp - 88]
        mov rdi, rbx
        call next_word
        mov rdx, qword[rbx]
        mov al, byte[rdx]
irc_LBB17_2:
        xor r15d, r15d
        cmp al, 58
        jne irc_LBB17_3
        inc rdx
        lea rdi, [rbp - 88]
        mov qword[rdi], rdx
        call next_word
        mov r14, rax
        mov qword[rbp - 264], rax
        jmp irc_LBB17_5
irc_LBB17_3:
        xor r14d, r14d
irc_LBB17_5:
        lea rbx, [rbp - 88]
        mov rdi, rbx
        call next_word
        mov r12, rax
        mov qword[rbp - 256], rax
irc_LBB17_6:
        mov rax, qword[rbp - 88]
        mov cl, byte[rax]
        test cl, cl
        je irc_LBB17_12
        cmp r15d, 14
        ja irc_LBB17_12
        jmp irc_LBB17_8
irc_LBB17_150:
        mov cl, byte[rax]
irc_LBB17_8:
        inc rax
        cmp cl, 32
        je irc_LBB17_150
        movzx ecx, cl
        test ecx, ecx
        je irc_LBB17_12
        mov r13d, r15d
        cmp ecx, 58
        je irc_LBB17_11
        dec rax
        mov qword[rbp - 88], rax
        mov rdi, rbx
        call next_word
        inc r15d
        mov dword[rbp - 128], r15d
        mov qword[rbp + 8*r13 - 248], rax
        mov r15d, dword[rbp - 128]
        jmp irc_LBB17_6
irc_LBB17_11:
        inc r15d
        mov dword[rbp - 128], r15d
        mov qword[rbp + 8*r13 - 248], rax
irc_LBB17_12:
        cmp byte[r12], 0
        je irc_LBB17_149
        lea rsi, [irc_L_str_68]
        mov rdi, r12
        call equal
        test eax, eax
        je irc_LBB17_17
        test r15d, r15d
        je irc_LBB17_149
        mov rsi, qword[rbp - 248]
        lea rdi, [irc_L_str_69]
        lea rcx, [irc_L_str_5]
        mov rdx, rcx
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp send_parts
irc_LBB17_17:
        lea rsi, [irc_L_str_70]
        mov rdi, r12
        call equal
        test eax, eax
        je irc_LBB17_26
        mov dword[phase], 4
        test r15d, r15d
        je irc_LBB17_21
        mov rdx, qword[rbp - 248]
        cmp byte[rdx], 0
        je irc_LBB17_21
        lea rdi, [nick]
        push 32
        pop rsi
        call copy
irc_LBB17_21:
        lea rdx, [irc_L_str_5]
        mov rcx, rdx
        cmp r15d, 2
        jb irc_LBB17_23
        mov rcx, qword[rbp - 240]
irc_LBB17_23:
        xor edi, edi
        mov esi, 11397364
        mov r8, rdx
        jmp irc_LBB17_24
irc_LBB17_26:
        lea rsi, [irc_L_str_71]
        mov rdi, r12
        call equal
        test eax, eax
        jne irc_LBB17_28
        lea rsi, [irc_L_str_72]
        mov rdi, r12
        call equal
        test eax, eax
        je irc_LBB17_31
irc_LBB17_28:
        lea rdx, [irc_L_str_5]
        mov rcx, rdx
        cmp r15d, 3
        jb irc_LBB17_30
        mov rcx, qword[rbp - 232]
irc_LBB17_30:
        lea r8, [irc_L_str_73]
        xor edi, edi
        mov esi, 16754080
irc_LBB17_24:
        mov r9, rdx
irc_LBB17_25:
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp log_event
irc_LBB17_31:
        lea r13, [irc_L_str_5]
        mov rax, r13
        test r14, r14
        je irc_LBB17_38
        mov rax, r14
irc_LBB17_33:
        movzx ecx, byte[rax]
        test ecx, ecx
        je irc_LBB17_37
        cmp ecx, 64
        je irc_LBB17_36
        cmp ecx, 33
        je irc_LBB17_36
        inc rax
        jmp irc_LBB17_33
irc_LBB17_36:
        mov byte[rax], 0
irc_LBB17_37:
        mov rax, r14
irc_LBB17_38:
        test r15d, r15d
        mov r14, qword[rbp - 248]
        mov rcx, r14
        cmove rcx, r13
        mov qword[rbp - 48], rcx
        mov rbx, qword[rbp - 240]
        cmp r15d, 2
        cmovae r13, rbx
        lea rsi, [nick]
        mov qword[rbp - 64], rax
        mov rdi, rax
        call equal
        mov dword[rbp - 52], eax
        lea rsi, [irc_L_str_74]
        mov rdi, r12
        call equal
        test eax, eax
        jne irc_LBB17_40
        lea rsi, [irc_L_str_75]
        mov rdi, r12
        call equal
        test eax, eax
        je irc_LBB17_80
irc_LBB17_40:
        test r15d, r15d
        je irc_LBB17_149
        movzx r15d, byte[r14]
        test r15d, r15d
        je irc_LBB17_149
        lea rsi, [irc_L_str_75]
        mov rdi, r12
        call equal
        mov r12d, eax
        cmp r15d, 43
        ja irc_LBB17_44
        mov al, 1
        mov ecx, r15d
        mov rdx, 9113920602112
        bt rdx, rcx
        jb irc_LBB17_45
irc_LBB17_44:
        xor eax, eax
irc_LBB17_45:
        cmp dword[rbp - 52], 0
        mov rdi, qword[rbp - 64]
        cmovne rdi, r14
        test al, al
        cmovne rdi, r14
        xor r15d, r15d
        mov esi, 0
        test r12d, r12d
        jne irc_LBB17_51
        movzx esi, byte[rdi]
        cmp rsi, 43
        ja irc_LBB17_49
        mov rax, 9113920602112
        bt rax, rsi
        jae irc_LBB17_48
        push 1
        pop rsi
irc_LBB17_51:
        call find_tab
        test eax, eax
        cmovg r15d, eax
        cmp byte[r13], 1
        jne irc_LBB17_76
        mov r13b, 1
        or r12d, dword[rbp - 52]
        jne irc_LBB17_54
        lea rsi, [nick]
        mov rdi, r14
        call equal
        test eax, eax
        sete r13b
irc_LBB17_54:
        lea r14, [rbx + 1]
        mov rax, r14
irc_LBB17_55:
        cmp byte[rax], 1
        lea rax, [rax + 1]
        ja irc_LBB17_55
        jne irc_LBB17_149
        cmp byte[rax], 0
        jne irc_LBB17_149
        mov byte[rax - 1], 0
        add rbx, 2
irc_LBB17_59:
        movzx r12d, byte[rbx - 1]
        test r12b, -33
        je irc_LBB17_61
        inc rbx
        jmp irc_LBB17_59
irc_LBB17_76:
        test r12d, r12d
        je irc_LBB17_79
        lea rdx, [irc_L_str_76]
        lea r8, [irc_L_str_77]
        mov edi, r15d
        mov esi, 11320525
        jmp irc_LBB17_78
irc_LBB17_80:
        lea rsi, [irc_L_str_78]
        mov rdi, r12
        call equal
        test eax, eax
        je irc_LBB17_88
        mov rax, qword[rbp - 64]
        cmp byte[rax], 0
        je irc_LBB17_88
        mov rax, qword[rbp - 48]
        movzx eax, byte[rax]
        cmp rax, 43
        ja irc_LBB17_88
        mov rcx, 9113920602112
        bt rcx, rax
        jae irc_LBB17_88
        mov rdi, qword[rbp - 48]
        mov esi, dword[rbp - 52]
        call find_tab
        test eax, eax
        js irc_LBB17_149
        mov r14d, eax
        mov eax, eax
        imul rax, rax, 31456
        lea rdi, [tabs]
        add rdi, rax
        cmp dword[rbp - 52], 0
        je irc_LBB17_87
        mov byte[rdi + 64], 0
        movss xmm0, dword[irc_LCPI17_1]
        movaps dqword[rdi + 31440], xmm0
        mov dword[active], r14d
irc_LBB17_87:
        mov rbx, qword[rbp - 64]
        mov rsi, rbx
        call add_name
        lea rdx, [irc_L_str_45]
        lea r8, [irc_L_str_79]
        mov edi, r14d
        mov esi, 11320525
        mov rcx, rbx
        jmp irc_LBB17_96
irc_LBB17_88:
        lea rsi, [irc_L_str_80]
        mov rdi, r12
        call equal
        test eax, eax
        jne irc_LBB17_90
        lea rsi, [irc_L_str_81]
        mov rdi, r12
        call equal
        test eax, eax
        je irc_LBB17_97
irc_LBB17_90:
        lea rsi, [irc_L_str_81]
        mov rdi, r12
        call equal
        mov r15d, eax
        mov rdi, qword[rbp - 48]
        xor esi, esi
        call find_tab
        test eax, eax
        js irc_LBB17_149
        mov r14d, eax
        mov eax, eax
        imul rax, rax, 31456
        lea r12, [tabs]
        add r12, rax
        test r15d, r15d
        cmove r13, qword[rbp - 64]
        lea rsi, [nick]
        mov rdi, r13
        call equal
        test eax, eax
        je irc_LBB17_93
        xorps xmm0, xmm0
        movaps dqword[r12 + 31440], xmm0
        jmp irc_LBB17_95
irc_LBB17_79:
        lea rdx, [irc_L_str_46]
        lea r8, [irc_L_str_47]
        mov edi, r15d
        mov esi, 15330802
irc_LBB17_78:
        mov rcx, qword[rbp - 64]
        mov r9, r13
        jmp irc_LBB17_25
irc_LBB17_61:
        mov byte[rbx - 1], 0
        lea rsi, [irc_L_str_95]
        mov rdi, r14
        call equal
        test r12b, r12b
        je irc_LBB17_64
        test eax, eax
        je irc_LBB17_64
        lea rdx, [irc_L_str_45]
        lea r8, [irc_L_str_40]
        mov edi, r15d
        mov esi, 11397364
        mov rcx, qword[rbp - 64]
        mov r9, rbx
        jmp irc_LBB17_25
irc_LBB17_48:
        test rsi, rsi
        je irc_LBB17_51
irc_LBB17_49:
        xor esi, esi
        mov rax, qword[rbp - 64]
        cmp byte[rax], 0
        setne sil
        jmp irc_LBB17_51
irc_LBB17_93:
        mov rdi, r12
        mov rsi, r13
        call lookup_name
        test eax, eax
        js irc_LBB17_95
        mov rdi, r12
        mov esi, eax
        call remove_member
irc_LBB17_95:
        test r15d, r15d
        lea rax, [irc_L_str_83]
        lea r8, [irc_L_str_82]
        cmove r8, rax
        lea rdx, [irc_L_str_45]
        mov edi, r14d
        mov esi, 11320525
        mov rcx, r13
irc_LBB17_96:
        mov r9, qword[rbp - 48]
        jmp irc_LBB17_25
irc_LBB17_64:
        lea rsi, [irc_L_str_68]
        mov rdi, r14
        call equal
        mov dword[rbp - 52], eax
        lea rsi, [irc_L_str_96]
        mov rdi, r14
        call equal
        mov dword[rbp - 48], eax
        lea rsi, [irc_L_str_97]
        mov rdi, r14
        call equal
        mov dword[rbp - 96], eax
        mov byte[rbx - 1], r12b
        lea rdx, [irc_L_str_98]
        lea r8, [irc_L_str_99]
        mov edi, r15d
        mov esi, 11320525
        mov rcx, qword[rbp - 64]
        mov r9, r14
        call log_event
        test r13b, r13b
        jne irc_LBB17_149
        cmp dword[rbp - 52], 0
        je irc_LBB17_68
        mov rdi, qword[rbp - 64]
        mov rsi, r14
        jmp irc_LBB17_67
irc_LBB17_97:
        lea rsi, [irc_L_str_84]
        mov rdi, r12
        call equal
        mov dword[rbp - 68], eax
        test eax, eax
        jne irc_LBB17_99
        lea rsi, [irc_L_str_85]
        mov rdi, r12
        call equal
        test eax, eax
        je irc_LBB17_120
irc_LBB17_99:
        lea r15, [tabs]
        lea eax, [r15 + 31808]
        mov ecx, -31776
        sub ecx, r15d
        add rax, 4
        mov qword[rbp - 120], rax
        push 1
        pop rax
        mov dword[rbp - 100], eax
        xor ebx, ebx
        mov eax, 31776
        add rax, r15
        mov qword[rbp - 112], rax
irc_LBB17_100:
        cmp rbx, 597664
        je irc_LBB17_101
        cmp byte[rbx + r15 + 31456], 0
        je irc_LBB17_119
        mov qword[rbp - 96], rcx
        lea r14, [rbx + r15]
        add r14, 31456
        mov rdi, r14
        mov r15, qword[rbp - 64]
        mov rsi, r15
        call lookup_name
        mov r12d, eax
        cmp dword[r14 + 31436], 0
        je irc_LBB17_107
        xor r13d, r13d
        jmp irc_LBB17_108
irc_LBB17_107:
        mov rdi, r14
        mov rsi, r15
        call equal
        mov r13d, eax
irc_LBB17_108:
        test r12d, r12d
        lea r15, [tabs]
        mov rcx, qword[rbp - 96]
        jns irc_LBB17_110
        test r13b, r13b
        je irc_LBB17_119
irc_LBB17_110:
        test r12d, r12d
        js irc_LBB17_113
        cmp dword[rbp - 68], 0
        je irc_LBB17_152
        mov eax, r12d
        imul r15, rax, 36
        add r15, rbx
        mov rax, qword[rbp - 112]
        lea rdi, [rax + r15]
        call skip_prefix
        mov rcx, qword[rbp - 96]
        add ecx, eax
        imul esi, r12d, 36
        sub ecx, esi
        lea rdx, [tabs]
        add r15, rdx
        mov edx, 31776
        add r15, rdx
        add r15, rcx
        sub esi, eax
        mov rax, qword[rbp - 120]
        add eax, ebx
        add esi, eax
        mov rdi, r15
        lea r15, [tabs]
        mov rdx, qword[rbp - 48]
        call copy
irc_LBB17_113:
        mov ecx, dword[rbp - 68]
        test ecx, ecx
        sete al
        xor r13b, 1
        or r13b, al
        jne irc_LBB17_116
        mov rdi, qword[rbp - 48]
        xor esi, esi
        call find_tab
        test eax, eax
        jns irc_LBB17_117
        mov rdi, r14
        push 64
        pop rsi
        mov rdx, qword[rbp - 48]
        call copy
        jmp irc_LBB17_117
irc_LBB17_116:
        lea r8, [irc_L_str_87]
        test ecx, ecx
        je irc_LBB17_118
irc_LBB17_117:
        lea r8, [irc_L_str_86]
        jmp irc_LBB17_118
irc_LBB17_152:
        mov rdi, r14
        mov esi, r12d
        call remove_member
        lea r8, [irc_L_str_87]
irc_LBB17_118:
        mov edi, dword[rbp - 100]
        mov esi, 11320525
        lea rdx, [irc_L_str_45]
        mov rcx, qword[rbp - 64]
        mov r9, qword[rbp - 48]
        call log_event
        mov rcx, qword[rbp - 96]
irc_LBB17_119:
        add rbx, 31456
        add ecx, -31456
        inc dword[rbp - 100]
        jmp irc_LBB17_100
irc_LBB17_101:
        cmp dword[rbp - 68], 0
        setne al
        test byte[rbp - 52], al
        je irc_LBB17_149
        mov rax, qword[rbp - 48]
        cmp byte[rax], 0
        je irc_LBB17_149
        lea rdi, [nick]
        push 32
        pop rsi
        mov rdx, qword[rbp - 48]
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp copy
irc_LBB17_68:
        cmp dword[rbp - 48], 0
        je irc_LBB17_70
        lea rsi, [irc_L_str_100]
        mov rdi, qword[rbp - 64]
irc_LBB17_67:
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp send_ctcp_reply
irc_LBB17_120:
        lea rsi, [irc_L_str_88]
        mov rdi, r12
        call equal
        test eax, eax
        je irc_LBB17_130
        cmp r15d, 4
        jne irc_LBB17_130
        mov rdi, qword[rbp - 232]
        xor esi, esi
        call find_tab
        test eax, eax
        js irc_LBB17_149
        mov eax, eax
        imul rcx, rax, 31456
        lea rdx, [tabs]
        lea rbx, [rdx + rcx]
        mov rax, qword[rbp - 224]
        mov qword[rbp - 88], rax
        cmp dword[rcx + rdx + 31452], 0
        jne irc_LBB17_125
        and qword[rbx + 31444], 0
        mov dword[rbx + 31452], 1
irc_LBB17_125:
        lea r14, [rbp - 88]
irc_LBB17_126:
        cmp byte[rax], 0
        je irc_LBB17_148
        mov rdi, r14
        call next_word
        cmp byte[rax], 0
        je irc_LBB17_129
        mov rdi, rbx
        mov rsi, rax
        call add_name
irc_LBB17_129:
        mov rax, qword[rbp - 88]
        jmp irc_LBB17_126
irc_LBB17_70:
        cmp dword[rbp - 96], 0
        je irc_LBB17_149
        push 13
        pop rdi
        push 3
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js irc_LBB17_149
        mov rdx, rax
        mov rax, 13563825356814896
        lea rsi, [rbp - 82]
        mov qword[rsi], rax
        mov rax, 4192904168241711444
        mov qword[rsi - 6], rax
        push 16
        pop rcx
        mov dil, 10
irc_LBB17_73:
        cmp rcx, -8
        je irc_LBB17_74
        mov rax, rdx
        shr rax, cl
        movzx eax, al
        div dil
        add byte[rsi - 1], al
        movzx eax, ah
        add byte[rsi], al
        add rsi, 3
        add rcx, -8
        jmp irc_LBB17_73
irc_LBB17_130:
        lea rsi, [irc_L_str_89]
        mov rdi, r12
        call equal
        test eax, eax
        je irc_LBB17_134
        cmp r15d, 2
        jb irc_LBB17_134
        mov rdi, rbx
        xor esi, esi
        call find_tab
        test eax, eax
        js irc_LBB17_149
        mov eax, eax
        imul rax, rax, 31456
        lea rcx, [tabs]
        and dword[rax + rcx + 31452], 0
        jmp irc_LBB17_149
irc_LBB17_148:
        mov byte[dirty], 1
        jmp irc_LBB17_149
irc_LBB17_134:
        lea rsi, [irc_L_str_90]
        mov rdi, r12
        call equal
        mov r14d, eax
        test eax, eax
        jne irc_LBB17_137
        lea rsi, [irc_L_str_91]
        mov rdi, r12
        call equal
        test eax, eax
        je irc_LBB17_142
        mov r13, qword[rbp - 48]
irc_LBB17_137:
        mov rdi, r13
        xor esi, esi
        call find_tab
        test eax, eax
        js irc_LBB17_149
        mov ebx, eax
        cmp r14d, 1
        push 2
        pop rax
        sbb eax, 0
        cmp eax, r15d
        jae irc_LBB17_139
        mov eax, eax
        mov r14, qword[rbp + 8*rax - 248]
        jmp irc_LBB17_141
irc_LBB17_74:
        lea rsi, [rbp - 88]
        mov rdi, qword[rbp - 64]
        call send_ctcp_reply
irc_LBB17_149:
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
irc_LBB17_139:
        lea r14, [irc_L_str_5]
irc_LBB17_141:
        mov eax, ebx
        imul rax, rax, 31456
        lea rcx, [tabs]
        lea rdi, [rax + rcx]
        add rdi, 64
        mov esi, 256
        mov rdx, r14
        call copy
        lea rdx, [irc_L_str_92]
        lea r8, [irc_L_str_5]
        mov edi, ebx
        mov esi, 11320525
        mov rcx, r14
irc_LBB17_144:
        mov r9, r8
        jmp irc_LBB17_25
irc_LBB17_142:
        lea rsi, [irc_L_str_93]
        mov rdi, r12
        call equal
        test eax, eax
        je irc_LBB17_145
        lea rdx, [irc_L_str_94]
        lea r8, [irc_L_str_5]
        xor edi, edi
        mov esi, 16754080
        mov rcx, qword[rbp - 48]
        jmp irc_LBB17_144
irc_LBB17_145:
        cmp r15d, 2
        jb irc_LBB17_147
        dec r15d
        mov r8, qword[rbp + 8*r15 - 248]
        lea rcx, [irc_L_str_40]
        lea r9, [irc_L_str_5]
        xor edi, edi
        mov esi, 11320525
        mov rdx, r12
        jmp irc_LBB17_25
irc_LBB17_147:
        lea rcx, [irc_L_str_40]
        lea r9, [irc_L_str_5]
        xor edi, edi
        mov esi, 11320525
        mov rdx, r12
        mov r8, qword[rbp - 48]
        jmp irc_LBB17_25
add_name:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call skip_prefix
        mov r15, rax
        push 31
        pop rsi
        mov rdi, rax
        call token
        test eax, eax
        je irc_LBB18_3
        mov rdi, r14
        mov rsi, r15
        call lookup_name
        test eax, eax
        js irc_LBB18_4
        cmp rbx, r15
        jne irc_LBB18_6
        jmp irc_LBB18_3
irc_LBB18_4:
        mov eax, dword[r14 + 31444]
        cmp eax, 95
        ja irc_LBB18_3
        lea ecx, [rax + 1]
        mov dword[r14 + 31444], ecx
irc_LBB18_6:
        mov eax, eax
        imul rax, rax, 36
        lea rdi, [r14 + rax]
        add rdi, 320
        push 36
        pop rsi
        mov rdx, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp copy
irc_LBB18_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
lookup_name:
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
        mov r12d, dword[rdi + 31444]
        add r14, 320
        xor r13d, r13d
        push -1
        pop r15
irc_LBB19_1:
        cmp r12, r13
        je irc_LBB19_5
        mov rdi, r14
        call skip_prefix
        mov rdi, rax
        mov rsi, rbx
        call equal
        test eax, eax
        jne irc_LBB19_4
        inc r13
        add r14, 36
        jmp irc_LBB19_1
irc_LBB19_4:
        mov r15d, r13d
irc_LBB19_5:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
remove_member:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, dword[rdi + 31444]
        dec eax
        mov dword[rdi + 31444], eax
        cmp esi, eax
        je irc_LBB20_2
        mov ecx, esi
        imul rcx, rcx, 36
        lea rdi, [rbx + rcx]
        add rdi, 320
        mov eax, eax
        imul rax, rax, 36
        lea rdx, [rbx + rax]
        add rdx, 320
        push 36
        pop rsi
        call copy
irc_LBB20_2:
        mov eax, dword[rbx + 31448]
        test eax, eax
        je irc_LBB20_5
        lea ecx, [rax + 20]
        cmp ecx, dword[rbx + 31444]
        jbe irc_LBB20_5
        dec eax
        mov dword[rbx + 31448], eax
irc_LBB20_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
send_ctcp_reply:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rbx, rsi
        mov r15, rdi
        push 63
        pop rsi
        call token
        test eax, eax
        je irc_LBB21_2
        lea rdx, [irc_L_str_101]
        lea r14, [rbp - 128]
        push 76
        pop r12
        mov rdi, r14
        mov esi, r12d
        call copy
        mov r13d, eax
        mov eax, eax
        lea rdi, [rax + rbp]
        add rdi, -128
        mov esi, r12d
        sub esi, r13d
        mov rdx, r15
        call copy
        add eax, r13d
        lea rdi, [rax + rbp]
        add rdi, -128
        sub r12d, eax
        lea rdx, [irc_L_str_102]
        mov esi, r12d
        call copy
        lea rdx, [irc_L_str_35]
        lea rcx, [irc_L_str_5]
        mov rdi, r14
        mov rsi, rbx
        call send_parts
irc_LBB21_2:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
irc_L_str:
        db 83,101,114,118,101,114,0
irc_L_str_1:
        db 107,111,108,105,98,114,105,95,117,115,101,114,0
irc_L_str_2:
        db 75,111,108,105,98,114,105,79,83,0
irc_L_str_3:
        db 73,82,67,32,102,111,114,32,75,111,108,105,98,114,105,79,83,0
irc_L_str_4:
        db 85,115,101,32,47,115,101,114,118,101,114,32,104,111,115,116,91,58,112,111,114,116,93,32,116,111,32,99,111,110,110,101,99,116,46,32,47,104,101,108,112,32,108,105,115,116,115,32,108,111,99,97,108,32,99,111,109,109,97,110,100,115,46,0
irc_L_str_5:
        db 1 dup 0
irc_L_str_6:
        db 85,115,101,32,47,115,101,114,118,101,114,32,104,111,115,116,91,58,112,111,114,116,93,46,0
irc_L_str_7:
        db 73,110,118,97,108,105,100,32,73,82,67,32,112,111,114,116,46,0
irc_L_str_8:
        db 80,114,101,118,105,111,117,115,32,99,111,110,110,101,99,116,105,111,110,32,99,108,111,115,101,100,46,0
irc_L_str_9:
        db 67,111,110,110,101,99,116,105,110,103,32,116,111,32,0
irc_L_str_10:
        db 46,46,46,0
irc_L_str_11:
        db 67,111,117,108,100,32,110,111,116,32,114,101,115,111,108,118,101,32,115,101,114,118,101,114,46,0
irc_L_str_12:
        db 67,97,110,110,111,116,32,99,111,110,110,101,99,116,32,116,111,32,115,101,114,118,101,114,46,0
irc_L_str_13:
        db 62,0
irc_L_str_14:
        db 81,85,73,84,32,58,0
irc_L_str_15:
        db 67,111,110,110,101,99,116,105,111,110,32,99,108,111,115,101,100,46,0
        align 16
irc_cp866:
        dw 1040
        dw 1041
        dw 1042
        dw 1043
        dw 1044
        dw 1045
        dw 1046
        dw 1047
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1060
        dw 1061
        dw 1062
        dw 1063
        dw 1064
        dw 1065
        dw 1066
        dw 1067
        dw 1068
        dw 1069
        dw 1070
        dw 1071
        dw 1072
        dw 1073
        dw 1074
        dw 1075
        dw 1076
        dw 1077
        dw 1078
        dw 1079
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 9617
        dw 9618
        dw 9619
        dw 9474
        dw 9508
        dw 9569
        dw 9570
        dw 9558
        dw 9557
        dw 9571
        dw 9553
        dw 9559
        dw 9565
        dw 9564
        dw 9563
        dw 9488
        dw 9492
        dw 9524
        dw 9516
        dw 9500
        dw 9472
        dw 9532
        dw 9566
        dw 9567
        dw 9562
        dw 9556
        dw 9577
        dw 9574
        dw 9568
        dw 9552
        dw 9580
        dw 9575
        dw 9576
        dw 9572
        dw 9573
        dw 9561
        dw 9560
        dw 9554
        dw 9555
        dw 9579
        dw 9578
        dw 9496
        dw 9484
        dw 9608
        dw 9604
        dw 9612
        dw 9616
        dw 9600
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1092
        dw 1093
        dw 1094
        dw 1095
        dw 1096
        dw 1097
        dw 1098
        dw 1099
        dw 1100
        dw 1101
        dw 1102
        dw 1103
        dw 1025
        dw 1105
        dw 1028
        dw 1108
        dw 1031
        dw 1111
        dw 1038
        dw 1118
        dw 176
        dw 8729
        dw 183
        dw 8730
        dw 8470
        dw 164
        dw 9632
        dw 160
        align 16
irc_cp1251:
        dw 1026
        dw 1027
        dw 8218
        dw 1107
        dw 8222
        dw 8230
        dw 8224
        dw 8225
        dw 8364
        dw 8240
        dw 1033
        dw 8249
        dw 1034
        dw 1036
        dw 1035
        dw 1039
        dw 1106
        dw 8216
        dw 8217
        dw 8220
        dw 8221
        dw 8226
        dw 8211
        dw 8212
        dw 65533
        dw 8482
        dw 1113
        dw 8250
        dw 1114
        dw 1116
        dw 1115
        dw 1119
        dw 160
        dw 1038
        dw 1118
        dw 1032
        dw 164
        dw 1168
        dw 166
        dw 167
        dw 1025
        dw 169
        dw 1028
        dw 171
        dw 172
        dw 173
        dw 174
        dw 1031
        dw 176
        dw 177
        dw 1030
        dw 1110
        dw 1169
        dw 181
        dw 182
        dw 183
        dw 1105
        dw 8470
        dw 1108
        dw 187
        dw 1112
        dw 1029
        dw 1109
        dw 1111
        dw 1040
        dw 1041
        dw 1042
        dw 1043
        dw 1044
        dw 1045
        dw 1046
        dw 1047
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1060
        dw 1061
        dw 1062
        dw 1063
        dw 1064
        dw 1065
        dw 1066
        dw 1067
        dw 1068
        dw 1069
        dw 1070
        dw 1071
        dw 1072
        dw 1073
        dw 1074
        dw 1075
        dw 1076
        dw 1077
        dw 1078
        dw 1079
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1092
        dw 1093
        dw 1094
        dw 1095
        dw 1096
        dw 1097
        dw 1098
        dw 1099
        dw 1100
        dw 1101
        dw 1102
        dw 1103
irc_L_str_16:
        db 74,111,105,110,32,97,32,99,104,97,110,110,101,108,32,111,114,32,111,112,101,110,32,47,113,117,101,114,121,32,102,105,114,115,116,46,0
irc_L_str_17:
        db 115,101,114,118,101,114,0
irc_L_str_18:
        db 115,101,114,118,0
irc_L_str_19:
        db 104,101,108,112,0
irc_L_str_20:
        db 99,111,100,101,0
irc_L_str_21:
        db 113,117,105,116,0
irc_L_str_22:
        db 99,108,111,115,101,0
irc_L_str_23:
        db 80,65,82,84,32,0
irc_L_str_24:
        db 110,105,99,107,0
irc_L_str_25:
        db 85,115,101,32,47,110,105,99,107,32,110,97,109,101,46,0
irc_L_str_26:
        db 78,73,67,75,32,0
irc_L_str_27:
        db 83,101,110,100,32,113,117,101,117,101,32,102,117,108,108,46,0
irc_L_str_28:
        db 114,101,97,108,0
irc_L_str_29:
        db 83,101,116,32,47,114,101,97,108,32,98,101,102,111,114,101,32,99,111,110,110,101,99,116,105,110,103,46,0
irc_L_str_30:
        db 87,97,105,116,32,117,110,116,105,108,32,108,111,103,103,101,100,32,105,110,46,0
irc_L_str_31:
        db 113,117,101,114,121,0
irc_L_str_32:
        db 109,115,103,0
irc_L_str_33:
        db 99,116,99,112,0
irc_L_str_34:
        db 73,110,118,97,108,105,100,32,116,97,114,103,101,116,32,111,114,32,110,111,32,102,114,101,101,32,116,97,98,115,46,0
irc_L_str_35:
        db 1,0
irc_L_str_36:
        db 109,101,0
irc_L_str_37:
        db 112,97,114,116,0
irc_L_str_38:
        db 32,58,0
irc_L_str_39:
        db 67,104,111,111,115,101,32,97,32,106,111,105,110,101,100,32,99,104,97,110,110,101,108,46,0
irc_L_str_40:
        db 32,0
irc_L_str_41:
        db 73,110,118,97,108,105,100,32,99,111,109,109,97,110,100,32,111,114,32,115,101,110,100,32,113,117,101,117,101,32,102,117,108,108,46,0
irc_L_str_42:
        db 80,82,73,86,77,83,71,32,0
irc_L_str_43:
        db 32,58,1,65,67,84,73,79,78,32,0
irc_L_str_44:
        db 77,101,115,115,97,103,101,32,116,111,111,32,108,111,110,103,32,111,114,32,115,101,110,100,32,113,117,101,117,101,32,102,117,108,108,46,0
irc_L_str_45:
        db 42,32,0
irc_L_str_46:
        db 60,0
irc_L_str_47:
        db 62,32,0
irc_L_str_48:
        db 47,115,101,114,118,101,114,32,104,111,115,116,91,58,112,111,114,116,93,32,47,110,105,99,107,32,110,97,109,101,32,47,114,101,97,108,32,110,97,109,101,32,47,106,111,105,110,32,35,114,111,111,109,32,47,112,97,114,116,0
irc_L_str_49:
        db 47,113,117,101,114,121,32,110,105,99,107,32,47,109,115,103,32,110,105,99,107,32,116,101,120,116,32,47,109,101,32,97,99,116,105,111,110,32,47,99,116,99,112,32,110,105,99,107,32,114,101,113,117,101,115,116,0
irc_L_str_50:
        db 47,113,117,105,116,32,91,114,101,97,115,111,110,93,32,47,99,108,111,115,101,32,47,104,101,108,112,32,46,32,84,97,98,32,115,119,105,116,99,104,101,115,32,116,97,98,115,46,0
irc_L_str_51:
        db 47,99,111,100,101,32,99,112,56,54,54,124,99,112,49,50,53,49,124,117,116,102,56,32,46,32,67,104,97,110,103,101,32,116,104,101,32,115,101,114,118,101,114,32,99,111,100,101,32,112,97,103,101,46,0
irc_L_str_52:
        db 99,112,56,54,54,0
irc_L_str_53:
        db 99,112,49,50,53,49,0
irc_L_str_54:
        db 117,116,102,56,0
irc_L_str_55:
        db 117,116,102,45,56,0
irc_L_str_56:
        db 85,115,101,32,47,99,111,100,101,32,99,112,56,54,54,44,32,99,112,49,50,53,49,32,111,114,32,117,116,102,56,46,0
        align 4
change_codepage.labels.rel:
        dd irc_L_str_57-change_codepage.labels.rel
        dd irc_L_str_58-change_codepage.labels.rel
        dd irc_L_str_59-change_codepage.labels.rel
irc_L_str_57:
        db 85,84,70,45,56,0
irc_L_str_58:
        db 67,80,56,54,54,0
irc_L_str_59:
        db 67,80,49,50,53,49,0
irc_L_str_60:
        db 67,111,100,101,32,112,97,103,101,58,32,0
irc_L_str_61:
        db 67,111,117,108,100,32,110,111,116,32,99,111,110,110,101,99,116,32,116,111,32,115,101,114,118,101,114,46,0
irc_L_str_62:
        db 85,83,69,82,32,0
irc_L_str_63:
        db 32,48,32,42,32,58,0
irc_L_str_64:
        db 73,82,67,32,114,101,103,105,115,116,114,97,116,105,111,110,32,116,105,109,101,100,32,111,117,116,46,0
irc_L_str_65:
        db 73,82,67,32,119,114,105,116,101,32,102,97,105,108,101,100,46,0
irc_L_str_66:
        db 73,82,67,32,114,101,97,100,32,102,97,105,108,101,100,46,0
irc_L_str_67:
        db 83,101,114,118,101,114,32,99,108,111,115,101,100,32,116,104,101,32,99,111,110,110,101,99,116,105,111,110,46,0
irc_L_str_68:
        db 80,73,78,71,0
irc_L_str_69:
        db 80,79,78,71,32,58,0
irc_L_str_70:
        db 48,48,49,0
irc_L_str_71:
        db 52,51,51,0
irc_L_str_72:
        db 52,51,50,0
irc_L_str_73:
        db 32,84,114,121,32,47,110,105,99,107,32,60,110,101,119,45,110,97,109,101,62,46,0
irc_L_str_74:
        db 80,82,73,86,77,83,71,0
irc_L_str_75:
        db 78,79,84,73,67,69,0
irc_L_str_76:
        db 45,0
irc_L_str_77:
        db 45,32,0
irc_L_str_78:
        db 74,79,73,78,0
irc_L_str_79:
        db 32,106,111,105,110,101,100,32,0
irc_L_str_80:
        db 80,65,82,84,0
irc_L_str_81:
        db 75,73,67,75,0
irc_L_str_82:
        db 32,119,97,115,32,107,105,99,107,101,100,32,102,114,111,109,32,0
irc_L_str_83:
        db 32,108,101,102,116,32,0
irc_L_str_84:
        db 78,73,67,75,0
irc_L_str_85:
        db 81,85,73,84,0
irc_L_str_86:
        db 32,105,115,32,110,111,119,32,0
irc_L_str_87:
        db 32,113,117,105,116,58,32,0
irc_L_str_88:
        db 51,53,51,0
irc_L_str_89:
        db 51,54,54,0
irc_L_str_90:
        db 51,51,50,0
irc_L_str_91:
        db 84,79,80,73,67,0
irc_L_str_92:
        db 84,111,112,105,99,58,32,0
irc_L_str_93:
        db 69,82,82,79,82,0
irc_L_str_94:
        db 83,101,114,118,101,114,32,101,114,114,111,114,58,32,0
irc_L_str_95:
        db 65,67,84,73,79,78,0
irc_L_str_96:
        db 86,69,82,83,73,79,78,0
irc_L_str_97:
        db 84,73,77,69,0
irc_L_str_98:
        db 67,84,67,80,32,102,114,111,109,32,0
irc_L_str_99:
        db 58,32,0
irc_L_str_100:
        db 86,69,82,83,73,79,78,32,73,82,67,67,32,102,111,114,32,75,111,108,105,98,114,105,79,83,54,52,0
irc_L__const_receive_ctcp_clock:
        db 84,73,77,69,32,48,48,58,48,48,58,48,48,0
irc_L_str_101:
        db 78,79,84,73,67,69,32,0
irc_L_str_102:
        db 32,58,1,0
virtual at irc_bss
        align 16
tabs:
        rb 629120
        align 16
nick:
        rb 32
        align 16
realname:
        rb 64
        align 4
exit_after_quit:
        rb 1
        align 4
phase:
        rb 4
        align 4
dirty:
        rb 1
        align 4
active:
        rb 4
        align 16
server:
        rb 254
        align 4
port:
        rb 4
        align 8
deadline:
        rb 8
        align 4
rx_discard:
        rb 1
        align 4
rx_len:
        rb 4
        align 4
tx_end:
        rb 4
        align 4
tx_start:
        rb 4
        align 16
input:
        rb 401
        align 4
input_len:
        rb 4
        align 16
tx:
        rb 8192
        align 4
wire_encoding:
        rb 4
        align 16
rx_line:
        rb 512
end virtual
