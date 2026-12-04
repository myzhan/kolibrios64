; Generated native x86-64 assembly.
        align 16
irc_LCPI0_0:
        dd 1
        dd 0
        dd 0
        dd 0
        align 4
irc_LCPI0_1:
        dd 1
irc_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1512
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
        lea rax, [tabs]
        add eax, 31808
        add rax, 4
        mov qword[rbp - 120], rax
irc_LBB0_3:
        mov eax, dword[phase]
        test eax, eax
        sete cl
        test byte[exit_after_quit], cl
        jne irc_LBB0_319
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
        imul r14, rax, 6
        imul r12, rax, 188736
        lea rax, [tabs]
        add r12, rax
        push 4
        pop rax
        mov r13d, eax
irc_LBB0_6:
        cmp r14, rbx
        jae irc_LBB0_10
        cmp byte[r12], 0
        je irc_LBB0_9
        lea r15, [rbp - 1552]
        mov rdi, r15
        push 15
        pop rsi
        mov rdx, r12
        call copy
        mov eax, dword[active]
        cmp r14, rax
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
        mov rcx, r15
        call irc_text
irc_LBB0_9:
        inc r14
        add r13d, 125
        add r12, 31456
        jmp irc_LBB0_6
irc_LBB0_10:
        mov eax, dword[active]
        imul rcx, rax, 31456
        lea rax, [tabs]
        lea r12, [rcx + rax]
        add r12, 64
        cmp byte[r12], 0
        mov qword[rbp - 48], rcx
        lea r14, [rax + rcx]
        mov rdx, r12
        cmove rdx, r14
        lea rbx, [rbp - 1552]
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
        mov r13d, dword[r12 + 31364]
        sub r13d, dword[r12 + 31368]
        mov eax, 0
        cmovb r13d, eax
        mov r15d, r13d
        sub r15d, 20
        cmovb r15d, eax
        push 49
        pop rbx
irc_LBB0_11:
        cmp r15d, r13d
        jae irc_LBB0_13
        mov ecx, dword[r14 + 31424]
        lea eax, [rcx + r15]
        xor edx, edx
        push 96
        pop rsi
        div esi
        imul eax, eax, 96
        sub ecx, eax
        add ecx, r15d
        imul rax, rcx, 288
        lea rcx, [r12 + rax]
        add rcx, 3716
        mov edx, dword[rcx - 4]
        push 8
        pop rdi
        mov esi, ebx
        call irc_text
        inc r15d
        add ebx, 16
        jmp irc_LBB0_11
irc_LBB0_13:
        mov r12d, dword[r14 + 31448]
        imul rax, r12, 36
        mov rcx, qword[rbp - 48]
        add rcx, rax
        lea rax, [tabs]
        lea rbx, [rax + rcx]
        add rbx, 320
        mov r15d, r12d
        shl r15d, 4
        add r15d, 49
irc_LBB0_14:
        mov eax, dword[r14 + 31444]
        cmp r12, rax
        jae irc_LBB0_17
        mov eax, dword[r14 + 31448]
        lea ecx, [rax + 20]
        cmp r12, rcx
        jae irc_LBB0_17
        shl eax, 4
        mov esi, r15d
        sub esi, eax
        mov edi, 592
        mov edx, 15330802
        mov rcx, rbx
        call irc_text
        inc r12
        add rbx, 36
        add r15d, 16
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
        mov r12, rax
        test r12b, 1
        lea rbx, [tabs]
        je irc_LBB0_58
        call key_event
        cmp eax, 256
        setb cl
        test ax, ax
        sets dl
        or dl, cl
        jne irc_LBB0_58
        mov ecx, eax
        shr ecx, 8
        cmp ecx, 1
        je irc_LBB0_50
        cmp ecx, 14
        je irc_LBB0_36
        mov r13d, dword[active]
        imul r15, r13, 31456
        add r15, rbx
        cmp ecx, 337
        je irc_LBB0_48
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
        inc r13d
        mov eax, r13d
        xor edx, edx
        div ecx
        mov r13d, edx
        imul rax, r13, 31456
        cmp byte[rax + rbx], 0
        je irc_LBB0_28
        mov dword[active], r13d
        jmp irc_LBB0_57
irc_LBB0_30:
        mov eax, dword[r15 + 31448]
        test eax, eax
        je irc_LBB0_57
        dec eax
        mov dword[r15 + 31448], eax
        jmp irc_LBB0_57
irc_LBB0_32:
        mov eax, dword[r15 + 31448]
        lea ecx, [rax + 20]
        cmp ecx, dword[r15 + 31444]
        jae irc_LBB0_57
        inc eax
        mov dword[r15 + 31448], eax
        jmp irc_LBB0_57
irc_LBB0_34:
        mov eax, dword[r15 + 31432]
        lea ecx, [rax + 20]
        cmp ecx, dword[r15 + 31428]
        jae irc_LBB0_57
        inc eax
        mov dword[r15 + 31432], eax
        jmp irc_LBB0_57
irc_LBB0_36:
        mov eax, dword[input_len]
        test eax, eax
        je irc_LBB0_57
        dec eax
        mov dword[input_len], eax
        lea rcx, [input]
        mov byte[rax + rcx], 0
        jmp irc_LBB0_57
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
        jne irc_LBB0_57
        mov ecx, ecx
        lea rdx, [rcx + 1]
        mov dword[input_len], edx
        lea rdx, [input]
        mov byte[rcx + rdx], al
        mov byte[rcx + rdx + 1], 0
        jmp irc_LBB0_57
irc_LBB0_40:
        cmp dword[input_len], 0
        je irc_LBB0_56
        cmp byte[input], 47
        jne irc_LBB0_51
        lea rbx, [rbp - 1552]
        mov rdi, rbx
        mov esi, 401
        lea rdx, [input+1]
        call copy
        mov qword[rbp - 64], rbx
        lea rdi, [rbp - 64]
        call next_word
        mov rbx, qword[rbp - 64]
        dec rbx
irc_LBB0_43:
        movzx r14d, byte[rbx + 1]
        inc rbx
        cmp r14d, 32
        je irc_LBB0_43
        mov qword[rbp - 64], rbx
        mov rdi, rax
        mov qword[rbp - 48], rax
        lea rsi, [irc_L_str_17]
        call equal
        test eax, eax
        jne irc_LBB0_46
        mov rdi, qword[rbp - 48]
        lea rsi, [irc_L_str_18]
        call equal
        test eax, eax
        je irc_LBB0_256
irc_LBB0_46:
        mov rdi, rbx
        call connect_to
irc_LBB0_47:
        lea rbx, [tabs]
        jmp irc_LBB0_56
irc_LBB0_48:
        mov eax, dword[r15 + 31432]
        test eax, eax
        je irc_LBB0_57
        dec eax
        mov dword[r15 + 31432], eax
        jmp irc_LBB0_57
irc_LBB0_50:
        mov byte[exit_after_quit], 1
        lea rdi, [irc_L_str_5]
        call quit_session
        jmp irc_LBB0_57
irc_LBB0_51:
        test r13d, r13d
        je irc_LBB0_55
        cmp dword[r15 + 31436], 0
        je irc_LBB0_54
        cmp dword[r15 + 31440], 0
        je irc_LBB0_55
irc_LBB0_54:
        mov edi, r13d
        mov rsi, r15
        lea rdx, [input]
        xor ecx, ecx
        call say
        jmp irc_LBB0_56
irc_LBB0_55:
        lea rdi, [irc_L_str_16]
        call info
irc_LBB0_56:
        and dword[input_len], 0
        mov byte[input], 0
irc_LBB0_57:
        mov byte[dirty], 1
irc_LBB0_58:
        test r12b, 2
        lea r14, [rx_line]
        lea r15, [rbp - 64]
        je irc_LBB0_67
        call click_event
        test eax, eax
        js irc_LBB0_67
        movzx edx, ax
        lea ecx, [rax - 327680]
        cmp ecx, 1376256
        setb sil
        lea ecx, [rdx - 4]
        cmp ecx, 750
        setb dil
        and dil, sil
        cmp dil, 1
        jne irc_LBB0_63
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
        ja irc_LBB0_67
        mov ecx, eax
        imul rcx, rcx, 31456
        cmp byte[rcx + rbx], 0
        jne irc_LBB0_66
        jmp irc_LBB0_67
irc_LBB0_63:
        cmp edx, 592
        setb cl
        lea edx, [rax - 3211264]
        cmp edx, 20971520
        setae dl
        or dl, cl
        jne irc_LBB0_67
        shr eax, 16
        mov ecx, dword[active]
        imul rcx, rcx, 31456
        add eax, -49
        shr eax, 4
        add eax, dword[rcx + rbx + 31448]
        cmp eax, dword[rcx + rbx + 31444]
        jae irc_LBB0_67
        add rcx, rbx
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
        js irc_LBB0_67
irc_LBB0_66:
        mov dword[active], eax
        mov byte[dirty], 1
irc_LBB0_67:
        mov eax, dword[phase]
        test eax, eax
        je irc_LBB0_3
        cmp eax, 3
        je irc_LBB0_74
        cmp eax, 2
        je irc_LBB0_78
        cmp eax, 1
        jne irc_LBB0_75
        call resolve_poll
        test rax, rax
        js irc_LBB0_252
        je irc_LBB0_251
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
irc_LBB0_74:
        call clock_ticks
        cmp rax, qword[deadline]
        jge irc_LBB0_81
irc_LBB0_75:
        mov eax, dword[tx_start]
        mov ecx, dword[tx_end]
        sub ecx, eax
        je irc_LBB0_84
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
        jle irc_LBB0_82
        add eax, dword[tx_start]
        mov dword[tx_start], eax
        jmp irc_LBB0_84
irc_LBB0_78:
        push 13
        pop rdi
        push 51
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js irc_LBB0_254
        je irc_LBB0_253
        lea rdi, [irc_L_str_25]
        lea rbx, [nick]
        mov rsi, rbx
        lea rcx, [irc_L_str_5]
        mov rdx, rcx
        call send_parts
        lea rdi, [irc_L_str_51]
        mov rsi, rbx
        lea rdx, [irc_L_str_52]
        lea rcx, [realname]
        call send_parts
        mov dword[phase], 3
        call clock_ticks
        add rax, 4500
        mov qword[deadline], rax
        jmp irc_LBB0_3
irc_LBB0_81:
        lea rdi, [irc_L_str_53]
        call disconnect
        jmp irc_LBB0_3
irc_LBB0_82:
        cmp rax, -12
        jne irc_LBB0_255
        mov eax, dword[tx_start]
irc_LBB0_84:
        cmp eax, dword[tx_end]
        jne irc_LBB0_86
        and dword[tx_end], 0
        and dword[tx_start], 0
        cmp dword[phase], 5
        jne irc_LBB0_88
        jmp irc_LBB0_249
irc_LBB0_86:
        cmp dword[phase], 5
        jne irc_LBB0_88
        call clock_ticks
        cmp rax, qword[deadline]
        jge irc_LBB0_249
irc_LBB0_88:
        xor ebx, ebx
irc_LBB0_89:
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
        lea rdx, [rbp - 1552]
        xor r8d, r8d
        call native_call
        cmp rax, -12
        je irc_LBB0_3
        test rax, rax
        jle irc_LBB0_250
        mov dword[rbp - 104], ebx
        mov ebx, eax
        xor r13d, r13d
        mov qword[rbp - 48], rbx
irc_LBB0_94:
        cmp r13, rbx
        je irc_LBB0_248
        mov al, byte[rbp + r13 - 1552]
        cmp al, 10
        jne irc_LBB0_101
        cmp byte[rx_discard], 0
        jne irc_LBB0_139
        mov eax, dword[rx_len]
        test eax, eax
        je irc_LBB0_105
        lea ecx, [rax - 1]
        cmp byte[rcx + r14], 13
        jne irc_LBB0_100
        mov dword[rx_len], ecx
        mov eax, ecx
irc_LBB0_100:
        cmp eax, 510
        jbe irc_LBB0_106
        jmp irc_LBB0_139
irc_LBB0_101:
        test al, al
        sete dl
        mov ecx, dword[rx_len]
        cmp ecx, 511
        sete sil
        or sil, dl
        cmp sil, 1
        jne irc_LBB0_103
        mov byte[rx_discard], 1
        jmp irc_LBB0_140
irc_LBB0_103:
        cmp byte[rx_discard], 0
        jne irc_LBB0_140
        mov ecx, ecx
        lea edx, [rcx + 1]
        mov dword[rx_len], edx
        mov byte[rcx + r14], al
        jmp irc_LBB0_140
irc_LBB0_105:
        xor eax, eax
irc_LBB0_106:
        mov eax, eax
        mov byte[rax + r14], 0
        mov qword[rbp - 64], r14
        mov ecx, 144
        xor eax, eax
        lea rdi, [rbp - 528]
        rep stosb
        mov cl, byte[rx_line]
        mov rax, r14
        cmp cl, 64
        jne irc_LBB0_108
        mov rdi, r15
        call next_word
        mov rax, qword[rbp - 64]
        mov cl, byte[rax]
irc_LBB0_108:
        cmp cl, 58
        jne irc_LBB0_110
        inc rax
        mov qword[rbp - 64], rax
        mov rdi, r15
        call next_word
        mov rbx, rax
        mov qword[rbp - 528], rax
        jmp irc_LBB0_111
irc_LBB0_110:
        xor ebx, ebx
irc_LBB0_111:
        mov rdi, r15
        call next_word
        mov r12, rax
        mov qword[rbp - 520], rax
        xor r15d, r15d
irc_LBB0_112:
        mov rax, qword[rbp - 64]
        mov cl, byte[rax]
        test cl, cl
        je irc_LBB0_120
        cmp r15d, 14
        ja irc_LBB0_120
        jmp irc_LBB0_115
irc_LBB0_114:
        mov cl, byte[rax]
irc_LBB0_115:
        inc rax
        cmp cl, 32
        je irc_LBB0_114
        movzx ecx, cl
        test ecx, ecx
        je irc_LBB0_120
        mov r14d, r15d
        cmp ecx, 58
        je irc_LBB0_119
        dec rax
        mov qword[rbp - 64], rax
        lea rdi, [rbp - 64]
        call next_word
        inc r15d
        mov dword[rbp - 392], r15d
        mov qword[rbp + 8*r14 - 512], rax
        mov r15d, dword[rbp - 392]
        jmp irc_LBB0_112
irc_LBB0_119:
        inc r15d
        mov dword[rbp - 392], r15d
        mov qword[rbp + 8*r14 - 512], rax
irc_LBB0_120:
        cmp byte[r12], 0
        je irc_LBB0_138
        mov rdi, r12
        lea rsi, [irc_L_str_57]
        call equal
        test eax, eax
        je irc_LBB0_124
        test r15d, r15d
        je irc_LBB0_138
        mov rsi, qword[rbp - 512]
        lea rdi, [irc_L_str_58]
        lea rcx, [irc_L_str_5]
        mov rdx, rcx
        call send_parts
        jmp irc_LBB0_138
irc_LBB0_124:
        mov rdi, r12
        lea rsi, [irc_L_str_59]
        call equal
        test eax, eax
        je irc_LBB0_131
        mov dword[phase], 4
        test r15d, r15d
        je irc_LBB0_128
        mov rdx, qword[rbp - 512]
        cmp byte[rdx], 0
        je irc_LBB0_128
        lea rdi, [nick]
        push 32
        pop rsi
        call copy
irc_LBB0_128:
        lea rcx, [irc_L_str_5]
        cmp r15d, 2
        jb irc_LBB0_130
        mov rcx, qword[rbp - 504]
irc_LBB0_130:
        xor edi, edi
        mov esi, 11397364
        lea rdx, [irc_L_str_5]
        mov r8, rdx
        jmp irc_LBB0_136
irc_LBB0_131:
        mov rdi, r12
        lea rsi, [irc_L_str_60]
        call equal
        test eax, eax
        jne irc_LBB0_133
        mov rdi, r12
        lea rsi, [irc_L_str_61]
        call equal
        test eax, eax
        je irc_LBB0_141
irc_LBB0_133:
        lea rcx, [irc_L_str_5]
        cmp r15d, 3
        jb irc_LBB0_135
        mov rcx, qword[rbp - 496]
irc_LBB0_135:
        xor edi, edi
        mov esi, 16754080
        lea rdx, [irc_L_str_5]
        lea r8, [irc_L_str_62]
irc_LBB0_136:
        mov r9, rdx
irc_LBB0_137:
        call log_event
irc_LBB0_138:
        lea r14, [rx_line]
        lea r15, [rbp - 64]
        mov rbx, qword[rbp - 48]
irc_LBB0_139:
        and dword[rx_len], 0
        mov byte[rx_discard], 0
irc_LBB0_140:
        inc r13
        jmp irc_LBB0_94
irc_LBB0_141:
        lea r14, [irc_L_str_5]
        test rbx, rbx
        je irc_LBB0_149
        mov rax, rbx
irc_LBB0_143:
        movzx ecx, byte[rax]
        test ecx, ecx
        je irc_LBB0_148
        cmp ecx, 64
        je irc_LBB0_147
        cmp ecx, 33
        je irc_LBB0_147
        inc rax
        jmp irc_LBB0_143
irc_LBB0_147:
        mov byte[rax], 0
irc_LBB0_148:
        mov r14, rbx
irc_LBB0_149:
        test r15d, r15d
        mov rbx, qword[rbp - 512]
        mov rdx, qword[rbp - 504]
        mov rcx, rbx
        lea rax, [irc_L_str_5]
        cmove rcx, rax
        mov qword[rbp - 56], rcx
        cmp r15d, 2
        mov qword[rbp - 96], rdx
        cmovae rax, rdx
        mov qword[rbp - 80], rax
        mov rdi, r14
        lea rsi, [nick]
        call equal
        mov dword[rbp - 68], eax
        mov rdi, r12
        lea rsi, [irc_L_str_63]
        call equal
        test eax, eax
        jne irc_LBB0_151
        mov rdi, r12
        lea rsi, [irc_L_str_64]
        call equal
        test eax, eax
        je irc_LBB0_167
irc_LBB0_151:
        mov qword[rbp - 56], r14
        test r15d, r15d
        je irc_LBB0_138
        movzx r14d, byte[rbx]
        test r14d, r14d
        je irc_LBB0_138
        mov rdi, r12
        lea rsi, [irc_L_str_64]
        call equal
        mov r15d, eax
        cmp r14d, 43
        ja irc_LBB0_155
        mov al, 1
        mov ecx, r14d
        mov rdx, 9113920602112
        bt rdx, rcx
        jb irc_LBB0_156
irc_LBB0_155:
        xor eax, eax
irc_LBB0_156:
        cmp dword[rbp - 68], 0
        mov r14, qword[rbp - 56]
        mov rdi, r14
        cmovne rdi, rbx
        test al, al
        cmovne rdi, rbx
        xor esi, esi
        test r15d, r15d
        jne irc_LBB0_160
        movzx esi, byte[rdi]
        cmp rsi, 43
        ja irc_LBB0_190
        mov rax, 9113920602112
        bt rax, rsi
        jae irc_LBB0_189
        push 1
        pop rax
        mov esi, eax
irc_LBB0_160:
        call find_tab
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        mov r10, qword[rbp - 80]
        cmp byte[r10], 1
        jne irc_LBB0_165
        lea r9, [r10 + 8]
        xor ecx, ecx
        lea rsi, [irc_L_str_65]
irc_LBB0_162:
        cmp rcx, 8
        je irc_LBB0_180
        mov dl, byte[r10 + rcx]
        cmp dl, byte[rcx + rsi]
        jne irc_LBB0_184
        inc rcx
        jmp irc_LBB0_162
irc_LBB0_165:
        mov edi, eax
        test r15d, r15d
        je irc_LBB0_185
        mov esi, 11320525
        lea rdx, [irc_L_str_68]
        mov rcx, r14
        lea r8, [irc_L_str_69]
        jmp irc_LBB0_186
irc_LBB0_167:
        mov rdi, r12
        lea rsi, [irc_L_str_70]
        call equal
        test eax, eax
        je irc_LBB0_175
        cmp byte[r14], 0
        je irc_LBB0_175
        mov rax, qword[rbp - 56]
        movzx eax, byte[rax]
        cmp rax, 43
        ja irc_LBB0_175
        mov rcx, 9113920602112
        bt rcx, rax
        jae irc_LBB0_175
        mov rdi, qword[rbp - 56]
        mov esi, dword[rbp - 68]
        call find_tab
        test eax, eax
        js irc_LBB0_138
        mov ebx, eax
        mov eax, eax
        imul rdi, rax, 31456
        lea rax, [tabs]
        add rdi, rax
        cmp dword[rbp - 68], 0
        je irc_LBB0_174
        mov byte[rdi + 64], 0
        movss xmm0, dword[irc_LCPI0_1]
        movaps dqword[rdi + 31440], xmm0
        mov dword[active], ebx
irc_LBB0_174:
        mov rsi, r14
        call add_name
        mov edi, ebx
        mov esi, 11320525
        lea rdx, [irc_L_str_44]
        mov rcx, r14
        lea r8, [irc_L_str_71]
        jmp irc_LBB0_194
irc_LBB0_175:
        mov rdi, r12
        lea rsi, [irc_L_str_72]
        call equal
        test eax, eax
        jne irc_LBB0_177
        mov rdi, r12
        lea rsi, [irc_L_str_73]
        call equal
        test eax, eax
        je irc_LBB0_195
irc_LBB0_177:
        mov rdi, r12
        lea rsi, [irc_L_str_73]
        call equal
        mov r15d, eax
        mov rdi, qword[rbp - 56]
        xor esi, esi
        call find_tab
        test eax, eax
        js irc_LBB0_138
        mov r12d, eax
        mov eax, eax
        imul rbx, rax, 31456
        lea rax, [tabs]
        add rbx, rax
        mov dword[rbp - 68], r15d
        test r15d, r15d
        mov r15, qword[rbp - 80]
        cmove r15, r14
        mov rdi, r15
        lea rsi, [nick]
        call equal
        test eax, eax
        je irc_LBB0_191
        mov r14, r15
        xorps xmm0, xmm0
        movaps dqword[rbx + 31440], xmm0
        jmp irc_LBB0_193
irc_LBB0_180:
        mov rcx, r9
irc_LBB0_181:
        movzx edx, byte[rcx]
        test edx, edx
        je irc_LBB0_188
        cmp edx, 1
        je irc_LBB0_187
        inc rcx
        jmp irc_LBB0_181
irc_LBB0_184:
        inc r10
        mov edi, eax
        mov esi, 11320525
        lea rdx, [irc_L_str_66]
        mov rcx, r14
        lea r8, [irc_L_str_67]
        jmp irc_LBB0_186
irc_LBB0_185:
        mov esi, 15330802
        lea rdx, [irc_L_str_45]
        mov rcx, r14
        lea r8, [irc_L_str_46]
irc_LBB0_186:
        mov r9, r10
        jmp irc_LBB0_137
irc_LBB0_187:
        mov byte[rcx], 0
irc_LBB0_188:
        mov edi, eax
        mov esi, 11397364
        lea rdx, [irc_L_str_44]
        mov rcx, r14
        lea r8, [irc_L_str_39]
        jmp irc_LBB0_137
irc_LBB0_189:
        test rsi, rsi
        je irc_LBB0_160
irc_LBB0_190:
        xor esi, esi
        cmp byte[r14], 0
        setne sil
        jmp irc_LBB0_160
irc_LBB0_191:
        mov rdi, rbx
        mov r14, r15
        mov rsi, r15
        call lookup_name
        test eax, eax
        js irc_LBB0_193
        mov rdi, rbx
        mov esi, eax
        call remove_member
irc_LBB0_193:
        cmp dword[rbp - 68], 0
        lea r8, [irc_L_str_74]
        lea rax, [irc_L_str_75]
        cmove r8, rax
        mov edi, r12d
        mov esi, 11320525
        lea rdx, [irc_L_str_44]
        mov rcx, r14
irc_LBB0_194:
        mov r9, qword[rbp - 56]
        jmp irc_LBB0_137
irc_LBB0_195:
        mov rdi, r12
        lea rsi, [irc_L_str_76]
        call equal
        mov ebx, eax
        test eax, eax
        jne irc_LBB0_197
        mov rdi, r12
        lea rsi, [irc_L_str_77]
        call equal
        test eax, eax
        je irc_LBB0_219
irc_LBB0_197:
        mov dword[rbp - 84], ebx
        mov ecx, -31776
        lea rbx, [tabs]
        sub ecx, ebx
        xor r15d, r15d
        push 1
        pop rax
        mov dword[rbp - 96], eax
irc_LBB0_198:
        cmp r15, 597664
        je irc_LBB0_216
        cmp byte[r15 + rbx + 31456], 0
        je irc_LBB0_215
        mov qword[rbp - 80], rcx
        lea r12, [r15 + rbx]
        add r12, 31456
        mov rdi, r12
        mov rsi, r14
        call lookup_name
        mov rdi, r12
        mov r12d, eax
        cmp dword[rdi + 31436], 0
        mov qword[rbp - 112], rdi
        je irc_LBB0_202
        xor edx, edx
        jmp irc_LBB0_203
irc_LBB0_202:
        mov rsi, r14
        call equal
        mov edx, eax
irc_LBB0_203:
        test r12d, r12d
        mov rcx, qword[rbp - 80]
        jns irc_LBB0_205
        test dl, dl
        je irc_LBB0_215
irc_LBB0_205:
        test r12d, r12d
        js irc_LBB0_208
        cmp dword[rbp - 84], 0
        je irc_LBB0_213
        mov eax, r12d
        imul rbx, rax, 36
        add rbx, r15
        lea rcx, [tabs]
        mov eax, 31776
        lea rdi, [rcx + rax]
        add rdi, rbx
        mov dword[rbp - 100], edx
        call skip_prefix
        mov rcx, qword[rbp - 80]
        add ecx, eax
        imul esi, r12d, 36
        sub ecx, esi
        lea rdx, [tabs]
        add rbx, rdx
        mov edx, 31776
        add rbx, rdx
        add rbx, rcx
        sub esi, eax
        mov rax, qword[rbp - 120]
        add eax, r15d
        add esi, eax
        mov rdi, rbx
        mov rdx, qword[rbp - 56]
        call copy
        mov edx, dword[rbp - 100]
irc_LBB0_208:
        mov ecx, dword[rbp - 84]
        test ecx, ecx
        sete al
        xor dl, 1
        or dl, al
        jne irc_LBB0_211
        mov rdi, qword[rbp - 56]
        xor esi, esi
        call find_tab
        test eax, eax
        lea rbx, [tabs]
        jns irc_LBB0_212
        mov rdi, qword[rbp - 112]
        push 64
        pop rsi
        mov rdx, qword[rbp - 56]
        call copy
        jmp irc_LBB0_212
irc_LBB0_211:
        lea r8, [irc_L_str_79]
        test ecx, ecx
        lea rbx, [tabs]
        je irc_LBB0_214
irc_LBB0_212:
        lea r8, [irc_L_str_78]
        jmp irc_LBB0_214
irc_LBB0_213:
        mov rdi, qword[rbp - 112]
        mov esi, r12d
        call remove_member
        lea r8, [irc_L_str_79]
        lea rbx, [tabs]
irc_LBB0_214:
        mov edi, dword[rbp - 96]
        mov esi, 11320525
        lea rdx, [irc_L_str_44]
        mov rcx, r14
        mov r9, qword[rbp - 56]
        call log_event
        mov rcx, qword[rbp - 80]
irc_LBB0_215:
        inc dword[rbp - 96]
        add r15, 31456
        add ecx, -31456
        jmp irc_LBB0_198
irc_LBB0_216:
        cmp dword[rbp - 84], 0
        setne al
        test byte[rbp - 68], al
        je irc_LBB0_138
        mov rax, qword[rbp - 56]
        cmp byte[rax], 0
        je irc_LBB0_138
        lea rdi, [nick]
        push 32
        pop rsi
        mov rdx, qword[rbp - 56]
        call copy
        jmp irc_LBB0_138
irc_LBB0_219:
        mov rdi, r12
        lea rsi, [irc_L_str_80]
        call equal
        test eax, eax
        je irc_LBB0_229
        cmp r15d, 4
        jne irc_LBB0_229
        mov rdi, qword[rbp - 496]
        xor esi, esi
        call find_tab
        test eax, eax
        js irc_LBB0_138
        mov eax, eax
        imul rcx, rax, 31456
        lea rdx, [tabs]
        lea rbx, [rdx + rcx]
        mov rax, qword[rbp - 488]
        mov qword[rbp - 64], rax
        cmp dword[rcx + rdx + 31452], 0
        jne irc_LBB0_224
        and qword[rbx + 31444], 0
        mov dword[rbx + 31452], 1
irc_LBB0_224:
        lea r14, [rbp - 64]
irc_LBB0_225:
        cmp byte[rax], 0
        je irc_LBB0_233
        mov rdi, r14
        call next_word
        cmp byte[rax], 0
        je irc_LBB0_228
        mov rdi, rbx
        mov rsi, rax
        call add_name
irc_LBB0_228:
        mov rax, qword[rbp - 64]
        jmp irc_LBB0_225
irc_LBB0_229:
        mov rdi, r12
        lea rsi, [irc_L_str_81]
        call equal
        test eax, eax
        je irc_LBB0_234
        cmp r15d, 2
        jb irc_LBB0_234
        mov rdi, qword[rbp - 96]
        xor esi, esi
        call find_tab
        test eax, eax
        js irc_LBB0_138
        mov eax, eax
        imul rax, rax, 31456
        lea rcx, [tabs]
        and dword[rax + rcx + 31452], 0
        jmp irc_LBB0_138
irc_LBB0_233:
        mov byte[dirty], 1
        jmp irc_LBB0_138
irc_LBB0_234:
        mov rdi, r12
        lea rsi, [irc_L_str_82]
        call equal
        mov r14d, eax
        test eax, eax
        mov rdi, qword[rbp - 80]
        jne irc_LBB0_237
        mov rdi, r12
        lea rsi, [irc_L_str_83]
        call equal
        test eax, eax
        je irc_LBB0_242
        mov rdi, qword[rbp - 56]
irc_LBB0_237:
        xor esi, esi
        call find_tab
        test eax, eax
        js irc_LBB0_138
        mov ebx, eax
        cmp r14d, 1
        push 2
        pop rax
        sbb eax, 0
        lea r12, [irc_L_str_5]
        cmp eax, r15d
        jae irc_LBB0_240
        mov eax, eax
        mov r12, qword[rbp + 8*rax - 512]
irc_LBB0_240:
        mov eax, ebx
        imul rax, rax, 31456
        lea rcx, [tabs]
        lea rdi, [rax + rcx]
        add rdi, 64
        mov esi, 256
        mov rdx, r12
        call copy
        mov edi, ebx
        mov esi, 11320525
        lea rdx, [irc_L_str_84]
        mov rcx, r12
irc_LBB0_241:
        lea r8, [irc_L_str_5]
        mov r9, r8
        jmp irc_LBB0_137
irc_LBB0_242:
        mov rdi, r12
        lea rsi, [irc_L_str_85]
        call equal
        test eax, eax
        je irc_LBB0_244
        xor edi, edi
        mov esi, 16754080
        lea rdx, [irc_L_str_86]
        mov rcx, qword[rbp - 56]
        jmp irc_LBB0_241
irc_LBB0_244:
        cmp r15d, 2
        jb irc_LBB0_246
        dec r15d
        mov r8, qword[rbp + 8*r15 - 512]
        xor edi, edi
        mov esi, 11320525
        mov rdx, r12
        lea rcx, [irc_L_str_39]
        jmp irc_LBB0_247
irc_LBB0_246:
        xor edi, edi
        mov esi, 11320525
        mov rdx, r12
        lea rcx, [irc_L_str_39]
        mov r8, qword[rbp - 56]
irc_LBB0_247:
        lea r9, [irc_L_str_5]
        jmp irc_LBB0_137
irc_LBB0_248:
        mov ebx, dword[rbp - 104]
        inc ebx
        jmp irc_LBB0_89
irc_LBB0_249:
        lea rdi, [irc_L_str_15]
        call disconnect
        jmp irc_LBB0_3
irc_LBB0_250:
        lea rdi, [irc_L_str_55]
        lea rax, [irc_L_str_56]
        cmove rdi, rax
        call disconnect
        jmp irc_LBB0_3
irc_LBB0_251:
        call clock_ticks
        cmp rax, qword[deadline]
        jl irc_LBB0_3
irc_LBB0_252:
        lea rdi, [irc_L_str_11]
        call disconnect
        jmp irc_LBB0_3
irc_LBB0_253:
        call clock_ticks
        cmp rax, qword[deadline]
        jl irc_LBB0_3
irc_LBB0_254:
        lea rdi, [irc_L_str_50]
        call disconnect
        jmp irc_LBB0_3
irc_LBB0_255:
        lea rdi, [irc_L_str_54]
        call disconnect
        jmp irc_LBB0_3
irc_LBB0_256:
        mov rdi, qword[rbp - 48]
        lea rsi, [irc_L_str_19]
        call equal
        test eax, eax
        je irc_LBB0_259
        lea rdi, [irc_L_str_47]
        call info
        lea rdi, [irc_L_str_48]
        call info
        lea rdi, [irc_L_str_49]
irc_LBB0_258:
        call info
        jmp irc_LBB0_47
irc_LBB0_259:
        mov rdi, qword[rbp - 48]
        lea rsi, [irc_L_str_20]
        call equal
        test eax, eax
        je irc_LBB0_261
        mov rdi, rbx
        call quit_session
        jmp irc_LBB0_47
irc_LBB0_261:
        mov rdi, qword[rbp - 48]
        lea rsi, [irc_L_str_21]
        call equal
        test eax, eax
        je irc_LBB0_267
        test r13d, r13d
        je irc_LBB0_47
        cmp dword[r15 + 31436], 0
        je irc_LBB0_272
        cmp dword[r15 + 31440], 0
        je irc_LBB0_272
        lea rdi, [irc_L_str_22]
        mov rsi, r15
        lea rcx, [irc_L_str_5]
        mov rdx, rcx
irc_LBB0_266:
        call send_parts
        jmp irc_LBB0_47
irc_LBB0_267:
        mov rdi, qword[rbp - 48]
        lea rsi, [irc_L_str_23]
        call equal
        test eax, eax
        je irc_LBB0_273
        mov rdi, rbx
        push 31
        pop rsi
        call token
        test eax, eax
        je irc_LBB0_276
        mov eax, dword[phase]
        add eax, -3
        cmp eax, 1
        ja irc_LBB0_277
        lea rdi, [irc_L_str_25]
        mov rsi, rbx
        lea rcx, [irc_L_str_5]
        mov rdx, rcx
        call send_parts
        test eax, eax
        jne irc_LBB0_47
        lea rdi, [irc_L_str_26]
        jmp irc_LBB0_258
irc_LBB0_272:
        mov byte[r15], 0
        and dword[active], 0
        jmp irc_LBB0_47
irc_LBB0_273:
        mov rdi, qword[rbp - 48]
        lea rsi, [irc_L_str_27]
        call equal
        mov ecx, dword[phase]
        test eax, eax
        je irc_LBB0_278
        test ecx, ecx
        je irc_LBB0_287
        lea rdi, [irc_L_str_28]
        jmp irc_LBB0_258
irc_LBB0_276:
        lea rdi, [irc_L_str_24]
        jmp irc_LBB0_258
irc_LBB0_277:
        lea rdi, [nick]
        push 32
        jmp irc_LBB0_289
irc_LBB0_278:
        cmp ecx, 4
        jne irc_LBB0_291
        mov rdi, qword[rbp - 48]
        lea rsi, [irc_L_str_30]
        call equal
        test eax, eax
        jne irc_LBB0_282
        mov rdi, qword[rbp - 48]
        lea rsi, [irc_L_str_31]
        call equal
        test eax, eax
        jne irc_LBB0_282
        mov rdi, qword[rbp - 48]
        lea rsi, [irc_L_str_32]
        call equal
        test eax, eax
        je irc_LBB0_299
irc_LBB0_282:
        lea rdi, [rbp - 64]
        call next_word
        mov r15, rax
        mov r13, qword[rbp - 64]
        dec r13
irc_LBB0_283:
        cmp byte[r13 + 1], 32
        lea r13, [r13 + 1]
        je irc_LBB0_283
        mov rdi, r15
        push 1
        pop rsi
        call find_tab
        test eax, eax
        js irc_LBB0_292
        mov ebx, eax
        mov rdi, qword[rbp - 48]
        lea rsi, [irc_L_str_30]
        call equal
        test eax, eax
        je irc_LBB0_293
        mov dword[active], ebx
        jmp irc_LBB0_47
irc_LBB0_287:
        test r14d, r14d
        je irc_LBB0_47
        lea rdi, [realname]
        push 64
irc_LBB0_289:
        pop rsi
        mov rdx, rbx
        call copy
        jmp irc_LBB0_47
irc_LBB0_291:
        lea rdi, [irc_L_str_29]
        jmp irc_LBB0_258
irc_LBB0_292:
        lea rdi, [irc_L_str_33]
        jmp irc_LBB0_258
irc_LBB0_293:
        mov rdi, qword[rbp - 48]
        lea rsi, [irc_L_str_32]
        call equal
        test eax, eax
        je irc_LBB0_296
        lea rdi, [rbp - 528]
        mov esi, 401
        lea rdx, [irc_L_str_34]
        call copy
        mov r14d, eax
        mov ecx, eax
        lea rdi, [rcx + rbp]
        add rdi, -528
        mov esi, 401
        sub esi, eax
        mov rdx, r13
        call copy
        add eax, r14d
        lea rdi, [rax + rbp]
        add rdi, -528
        mov esi, 401
        sub esi, eax
        lea rdx, [irc_L_str_34]
        call copy
        cmp byte[r13], 0
        je irc_LBB0_47
        mov edi, ebx
        mov rsi, r15
        lea rdx, [rbp - 528]
        jmp irc_LBB0_297
irc_LBB0_296:
        mov edi, ebx
        mov rsi, r15
        mov rdx, r13
irc_LBB0_297:
        xor ecx, ecx
irc_LBB0_298:
        call say
        jmp irc_LBB0_47
irc_LBB0_299:
        mov rdi, qword[rbp - 48]
        lea rsi, [irc_L_str_35]
        call equal
        test eax, eax
        je irc_LBB0_304
        test r13d, r13d
        je irc_LBB0_313
        cmp dword[r15 + 31436], 0
        je irc_LBB0_303
        cmp dword[r15 + 31440], 0
        je irc_LBB0_313
irc_LBB0_303:
        mov edi, r13d
        mov rsi, r15
        mov rdx, rbx
        push 1
        pop rcx
        jmp irc_LBB0_298
irc_LBB0_304:
        mov rdi, qword[rbp - 48]
        lea rsi, [irc_L_str_36]
        call equal
        test eax, eax
        je irc_LBB0_308
        test r14d, r14d
        je irc_LBB0_316
        cmp r14d, 43
        ja irc_LBB0_316
        mov eax, r14d
        mov rcx, 9113920602112
        bt rcx, rax
        jae irc_LBB0_316
irc_LBB0_308:
        lea rax, [rbp - 1552]
irc_LBB0_309:
        mov cl, byte[rax]
        test cl, cl
        je irc_LBB0_314
        lea edx, [rcx - 97]
        cmp dl, 25
        ja irc_LBB0_312
        add cl, -32
        mov byte[rax], cl
irc_LBB0_312:
        inc rax
        jmp irc_LBB0_309
irc_LBB0_313:
        lea rdi, [irc_L_str_16]
        jmp irc_LBB0_258
irc_LBB0_314:
        cmp byte[rbx], 0
        lea rsi, [irc_L_str_39]
        lea rcx, [irc_L_str_5]
        cmove rsi, rcx
        lea rdi, [rbp - 1552]
        mov rdx, rbx
        call send_parts
        test eax, eax
        jne irc_LBB0_47
        lea rdi, [irc_L_str_40]
        jmp irc_LBB0_258
irc_LBB0_316:
        cmp dword[r15 + 31440], 0
        je irc_LBB0_318
        test r14d, r14d
        lea rdx, [irc_L_str_37]
        lea rax, [irc_L_str_5]
        cmove rdx, rax
        lea rdi, [irc_L_str_22]
        mov rsi, r15
        mov rcx, rbx
        jmp irc_LBB0_266
irc_LBB0_318:
        lea rdi, [irc_L_str_38]
        jmp irc_LBB0_258
irc_LBB0_319:
        add rsp, 1512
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
        push r12
        push rbx
        sub rsp, 32
        mov r14, rcx
        mov rbx, rdx
        mov r15, rsi
        mov qword[rbp - 64], rdi
        mov qword[rbp - 56], rsi
        mov qword[rbp - 48], rdx
        mov qword[rbp - 40], rcx
        call str_length
        mov r12d, eax
        mov rdi, r15
        call str_length
        mov r15d, eax
        add r15d, r12d
        mov rdi, rbx
        call str_length
        mov ebx, eax
        add ebx, r15d
        mov rdi, r14
        call str_length
        mov ecx, eax
        lea edx, [rcx + rbx]
        add edx, -511
        xor eax, eax
        cmp edx, -510
        jb irc_LBB9_6
        add ebx, ecx
        lea edi, [rbx + 2]
        mov ecx, dword[tx_end]
        mov esi, dword[tx_start]
        mov edx, ecx
        sub edx, esi
        mov r8d, 8192
        sub r8d, edx
        cmp edi, r8d
        ja irc_LBB9_6
        lea eax, [rbx + rcx]
        add eax, -8191
        cmp eax, -8193
        jae irc_LBB9_3
        mov eax, edx
        xor ecx, ecx
        lea rdi, [tx]
irc_LBB9_8:
        cmp rax, rcx
        je irc_LBB9_9
        lea r8d, [rsi + rcx]
        mov r8b, byte[r8 + rdi]
        mov byte[rcx + rdi], r8b
        inc rcx
        jmp irc_LBB9_8
irc_LBB9_9:
        and dword[tx_start], 0
        mov dword[tx_end], edx
        mov ecx, edx
irc_LBB9_3:
        xor edx, edx
        lea rax, [tx]
        mov esi, ecx
irc_LBB9_4:
        cmp rdx, 4
        je irc_LBB9_5
        mov rdi, qword[rbp + 8*rdx - 64]
irc_LBB9_12:
        mov r8b, byte[rdi]
        test r8b, r8b
        je irc_LBB9_13
        lea ecx, [rsi + 1]
        mov dword[tx_end], ecx
        mov esi, esi
        mov byte[rsi + rax], r8b
        inc rdi
        mov esi, ecx
        jmp irc_LBB9_12
irc_LBB9_13:
        inc rdx
        jmp irc_LBB9_4
irc_LBB9_5:
        lea edx, [rcx + 1]
        mov esi, ecx
        mov byte[rsi + rax], 13
        add ecx, 2
        mov dword[tx_end], ecx
        mov byte[rdx + rax], 10
        push 1
        pop rax
irc_LBB9_6:
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
str_length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
irc_LBB10_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne irc_LBB10_1
        pop rbp
        ret
say:
        cmp dword[phase], 4
        jne irc_LBB11_6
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
        je irc_LBB11_5
        mov r15d, ecx
        mov r12, rsi
        mov dword[rbp - 44], edi
        lea rdx, [irc_L_str_41]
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
        lea rax, [irc_L_str_37]
        lea rdx, [irc_L_str_42]
        cmove rdx, rax
        lea r14, [irc_L_str_5]
        lea r12, [irc_L_str_34]
        cmove r12, r14
        mov esi, r13d
        call copy
        lea rdi, [rbp - 144]
        mov rsi, rbx
        mov rdx, r12
        mov rcx, r14
        call send_parts
        test eax, eax
        je irc_LBB11_3
        test r15d, r15d
        mov eax, 15330802
        mov esi, 11397364
        cmove esi, eax
        lea rax, [irc_L_str_45]
        lea rdx, [irc_L_str_44]
        cmove rdx, rax
        lea rax, [irc_L_str_46]
        lea r8, [irc_L_str_39]
        cmove r8, rax
        lea rcx, [nick]
        mov edi, dword[rbp - 44]
        mov r9, rbx
        call log_event
        jmp irc_LBB11_5
irc_LBB11_6:
        lea rdi, [irc_L_str_29]
        jmp info
irc_LBB11_3:
        lea rdi, [irc_L_str_43]
        call info
irc_LBB11_5:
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
irc_LBB12_1:
        mov dl, byte[rax]
        cmp dl, 32
        jne irc_LBB12_2
        inc rax
        mov qword[rdi], rax
        jmp irc_LBB12_1
irc_LBB12_2:
        lea rcx, [rax + 1]
irc_LBB12_3:
        test dl, dl
        je irc_LBB12_7
        movzx edx, dl
        cmp edx, 32
        je irc_LBB12_6
        mov qword[rdi], rcx
        mov dl, byte[rcx]
        inc rcx
        jmp irc_LBB12_3
irc_LBB12_6:
        mov qword[rdi], rcx
        mov byte[rcx - 1], 0
irc_LBB12_7:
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
irc_LBB13_1:
        mov al, byte[r15 + r14]
        movzx ebx, al
        mov rcx, qword[rbp - 48]
        movzx r12d, byte[rcx + r14]
        test al, al
        je irc_LBB13_2
        mov edi, ebx
        call fold
        mov r13d, eax
        mov edi, r12d
        call fold
        cmp r13b, al
        jne irc_LBB13_4
        inc r14
        jmp irc_LBB13_1
irc_LBB13_2:
        mov edi, r12d
        call fold
irc_LBB13_4:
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
        je irc_LBB14_8
        cmp ecx, 58
        je irc_LBB14_8
        mov eax, esi
        xor ecx, ecx
irc_LBB14_3:
        mov dl, byte[rdi + rcx]
        test dl, dl
        je irc_LBB14_7
        cmp dl, 44
        je irc_LBB14_7
        cmp rcx, rax
        jae irc_LBB14_7
        inc rcx
        cmp dl, 32
        ja irc_LBB14_3
irc_LBB14_7:
        xor eax, eax
        test dl, dl
        sete al
irc_LBB14_8:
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
        je irc_LBB15_1
        push -1
        pop r13
        push -19
        pop r14
        lea r12, [tabs+31456]
irc_LBB15_3:
        test r14, r14
        je irc_LBB15_8
        cmp byte[r12], 0
        je irc_LBB15_5
        mov rdi, r12
        mov rsi, rbx
        call equal
        test eax, eax
        jne irc_LBB15_15
        jmp irc_LBB15_7
irc_LBB15_5:
        lea eax, [r14 + 20]
        test r13d, r13d
        cmovs r13d, eax
irc_LBB15_7:
        inc r14
        add r12, 31456
        jmp irc_LBB15_3
irc_LBB15_8:
        push -1
        pop r14
        test r15d, r15d
        je irc_LBB15_16
        test r13d, r13d
        js irc_LBB15_16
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
        ja irc_LBB15_13
        mov rcx, 9105330667520
        bt rcx, rax
        jae irc_LBB15_13
        push 1
        pop rcx
        jmp irc_LBB15_14
irc_LBB15_1:
        push -1
        pop r14
        jmp irc_LBB15_16
irc_LBB15_15:
        add r14d, 20
        jmp irc_LBB15_16
irc_LBB15_13:
        xor ecx, ecx
        cmp al, 33
        sete cl
irc_LBB15_14:
        mov dword[r14 + 31436], ecx
        mov byte[dirty], 1
        mov r14d, r13d
irc_LBB15_16:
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
        ja irc_LBB16_2
        or al, 32
        jmp irc_LBB16_3
irc_LBB16_2:
        lea ecx, [rax - 91]
        movzx edx, al
        or al, 32
        cmp cl, 4
        movzx eax, al
        cmovae eax, edx
irc_LBB16_3:
        pop rbp
        ret
skip_prefix:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, 134217795
irc_LBB17_1:
        movzx edx, byte[rax]
        lea esi, [rdx - 37]
        cmp esi, 27
        ja irc_LBB17_2
        bt ecx, esi
        jb irc_LBB17_5
irc_LBB17_2:
        cmp edx, 126
        jne irc_LBB17_3
irc_LBB17_5:
        inc rax
        jmp irc_LBB17_1
irc_LBB17_3:
        pop rbp
        ret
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
irc_L_str_16:
        db 74,111,105,110,32,97,32,99,104,97,110,110,101,108,32,111,114,32,111,112,101,110,32,47,113,117,101,114,121,32,102,105,114,115,116,46,0
irc_L_str_17:
        db 115,101,114,118,101,114,0
irc_L_str_18:
        db 115,101,114,118,0
irc_L_str_19:
        db 104,101,108,112,0
irc_L_str_20:
        db 113,117,105,116,0
irc_L_str_21:
        db 99,108,111,115,101,0
irc_L_str_22:
        db 80,65,82,84,32,0
irc_L_str_23:
        db 110,105,99,107,0
irc_L_str_24:
        db 85,115,101,32,47,110,105,99,107,32,110,97,109,101,46,0
irc_L_str_25:
        db 78,73,67,75,32,0
irc_L_str_26:
        db 83,101,110,100,32,113,117,101,117,101,32,102,117,108,108,46,0
irc_L_str_27:
        db 114,101,97,108,0
irc_L_str_28:
        db 83,101,116,32,47,114,101,97,108,32,98,101,102,111,114,101,32,99,111,110,110,101,99,116,105,110,103,46,0
irc_L_str_29:
        db 87,97,105,116,32,117,110,116,105,108,32,108,111,103,103,101,100,32,105,110,46,0
irc_L_str_30:
        db 113,117,101,114,121,0
irc_L_str_31:
        db 109,115,103,0
irc_L_str_32:
        db 99,116,99,112,0
irc_L_str_33:
        db 73,110,118,97,108,105,100,32,116,97,114,103,101,116,32,111,114,32,110,111,32,102,114,101,101,32,116,97,98,115,46,0
irc_L_str_34:
        db 1,0
irc_L_str_35:
        db 109,101,0
irc_L_str_36:
        db 112,97,114,116,0
irc_L_str_37:
        db 32,58,0
irc_L_str_38:
        db 67,104,111,111,115,101,32,97,32,106,111,105,110,101,100,32,99,104,97,110,110,101,108,46,0
irc_L_str_39:
        db 32,0
irc_L_str_40:
        db 73,110,118,97,108,105,100,32,99,111,109,109,97,110,100,32,111,114,32,115,101,110,100,32,113,117,101,117,101,32,102,117,108,108,46,0
irc_L_str_41:
        db 80,82,73,86,77,83,71,32,0
irc_L_str_42:
        db 32,58,1,65,67,84,73,79,78,32,0
irc_L_str_43:
        db 77,101,115,115,97,103,101,32,116,111,111,32,108,111,110,103,32,111,114,32,115,101,110,100,32,113,117,101,117,101,32,102,117,108,108,46,0
irc_L_str_44:
        db 42,32,0
irc_L_str_45:
        db 60,0
irc_L_str_46:
        db 62,32,0
irc_L_str_47:
        db 47,115,101,114,118,101,114,32,104,111,115,116,91,58,112,111,114,116,93,32,47,110,105,99,107,32,110,97,109,101,32,47,114,101,97,108,32,110,97,109,101,32,47,106,111,105,110,32,35,114,111,111,109,32,47,112,97,114,116,0
irc_L_str_48:
        db 47,113,117,101,114,121,32,110,105,99,107,32,47,109,115,103,32,110,105,99,107,32,116,101,120,116,32,47,109,101,32,97,99,116,105,111,110,32,47,99,116,99,112,32,110,105,99,107,32,114,101,113,117,101,115,116,0
irc_L_str_49:
        db 47,113,117,105,116,32,91,114,101,97,115,111,110,93,32,47,99,108,111,115,101,32,47,104,101,108,112,32,46,32,84,97,98,32,115,119,105,116,99,104,101,115,32,116,97,98,115,46,0
irc_L_str_50:
        db 67,111,117,108,100,32,110,111,116,32,99,111,110,110,101,99,116,32,116,111,32,115,101,114,118,101,114,46,0
irc_L_str_51:
        db 85,83,69,82,32,0
irc_L_str_52:
        db 32,48,32,42,32,58,0
irc_L_str_53:
        db 73,82,67,32,114,101,103,105,115,116,114,97,116,105,111,110,32,116,105,109,101,100,32,111,117,116,46,0
irc_L_str_54:
        db 73,82,67,32,119,114,105,116,101,32,102,97,105,108,101,100,46,0
irc_L_str_55:
        db 73,82,67,32,114,101,97,100,32,102,97,105,108,101,100,46,0
irc_L_str_56:
        db 83,101,114,118,101,114,32,99,108,111,115,101,100,32,116,104,101,32,99,111,110,110,101,99,116,105,111,110,46,0
irc_L_str_57:
        db 80,73,78,71,0
irc_L_str_58:
        db 80,79,78,71,32,58,0
irc_L_str_59:
        db 48,48,49,0
irc_L_str_60:
        db 52,51,51,0
irc_L_str_61:
        db 52,51,50,0
irc_L_str_62:
        db 32,84,114,121,32,47,110,105,99,107,32,60,110,101,119,45,110,97,109,101,62,46,0
irc_L_str_63:
        db 80,82,73,86,77,83,71,0
irc_L_str_64:
        db 78,79,84,73,67,69,0
irc_L_str_65:
        db 1,65,67,84,73,79,78,32,0
irc_L_str_66:
        db 67,84,67,80,32,102,114,111,109,32,0
irc_L_str_67:
        db 58,32,0
irc_L_str_68:
        db 45,0
irc_L_str_69:
        db 45,32,0
irc_L_str_70:
        db 74,79,73,78,0
irc_L_str_71:
        db 32,106,111,105,110,101,100,32,0
irc_L_str_72:
        db 80,65,82,84,0
irc_L_str_73:
        db 75,73,67,75,0
irc_L_str_74:
        db 32,119,97,115,32,107,105,99,107,101,100,32,102,114,111,109,32,0
irc_L_str_75:
        db 32,108,101,102,116,32,0
irc_L_str_76:
        db 78,73,67,75,0
irc_L_str_77:
        db 81,85,73,84,0
irc_L_str_78:
        db 32,105,115,32,110,111,119,32,0
irc_L_str_79:
        db 32,113,117,105,116,58,32,0
irc_L_str_80:
        db 51,53,51,0
irc_L_str_81:
        db 51,54,54,0
irc_L_str_82:
        db 51,51,50,0
irc_L_str_83:
        db 84,79,80,73,67,0
irc_L_str_84:
        db 84,111,112,105,99,58,32,0
irc_L_str_85:
        db 69,82,82,79,82,0
irc_L_str_86:
        db 83,101,114,118,101,114,32,101,114,114,111,114,58,32,0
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
        align 16
rx_line:
        rb 512
end virtual
