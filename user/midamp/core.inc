; Generated native x86-64 assembly.
midamp_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        or dword[loaded], -1
        and dword[state], 0
        mov rbx, rdi
        mov dword[click_row], 40
        lea rax, [midamp_L_str]
        mov qword[status], rax
        push 13
        pop r14
        push 99
        pop rsi
        push 5
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 57
        pop rsi
        mov edx, 327681
        mov rdi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle midamp_LBB0_249
        mov qword[playlist], rax
        add rax, 163840
        mov qword[serialized], rax
        lea rdi, [playlist_file]
        mov edx, 163840
        mov rsi, rax
        call load_bounded
        test rax, rax
        jle midamp_LBB0_18
        mov rdi, qword[serialized]
        mov byte[rdi + rax], 0
        mov al, byte[rdi]
midamp_LBB0_3:
        mov ecx, dword[count]
        test al, al
        je midamp_LBB0_16
        cmp ecx, 39
        ja midamp_LBB0_16
        lea r14, [rdi + 1]
midamp_LBB0_6:
        test al, al
        je midamp_LBB0_11
        movzx eax, al
        cmp eax, 10
        je midamp_LBB0_10
        cmp eax, 13
        je midamp_LBB0_10
        mov al, byte[r14]
        inc r14
        jmp midamp_LBB0_6
midamp_LBB0_10:
        mov byte[r14 - 1], 0
        jmp midamp_LBB0_12
midamp_LBB0_11:
        dec r14
midamp_LBB0_12:
        call add_path
        mov rdi, r14
midamp_LBB0_13:
        movzx eax, byte[rdi]
        cmp eax, 13
        je midamp_LBB0_15
        cmp eax, 10
        jne midamp_LBB0_3
midamp_LBB0_15:
        inc rdi
        jmp midamp_LBB0_13
midamp_LBB0_16:
        test ecx, ecx
        je midamp_LBB0_18
        xor edi, edi
        call select_item
midamp_LBB0_18:
        mov al, byte[rbx]
        test al, al
        je midamp_LBB0_26
        or al, 32
        xor ecx, ecx
        cmp byte[rbx + 1], 32
        movzx r14d, al
        cmovne r14d, ecx
        cmp r14b, 112
        sete al
        cmp r14b, 104
        sete cl
        cmp r14b, 119
        sete dl
        or dl, al
        or dl, cl
        movzx eax, dl
        lea rdi, [rbx + 2*rax]
        call add_path
        test eax, eax
        je midamp_LBB0_26
        mov edi, dword[selected]
        call prepare_track
        test eax, eax
        je midamp_LBB0_26
        cmp r14b, 104
        jne midamp_LBB0_23
        mov byte[auto_exit], 1
        push 13
        pop rdi
        push 99
        pop rsi
        push 6
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp midamp_LBB0_25
midamp_LBB0_23:
        cmp r14b, 112
        je midamp_LBB0_25
        movzx eax, r14b
        cmp eax, 104
        jne midamp_LBB0_250
midamp_LBB0_25:
        call play
midamp_LBB0_26:
        mov byte[dirty], 1
midamp_LBB0_27:
        push 8
        pop r12
        push 23
        pop r14
midamp_LBB0_28:
        cmp byte[exiting], 0
        jne midamp_LBB0_248
        cmp byte[dirty], 1
        jne midamp_LBB0_53
        xor edi, edi
        xor esi, esi
        mov edx, 440
        mov ecx, 300
        mov r8d, 1582386
        call midamp_box
        mov r15d, r12d
        xor ebx, ebx
midamp_LBB0_31:
        cmp rbx, 20
        je midamp_LBB0_33
        mov edi, r15d
        mov esi, r12d
        push 66
        pop rdx
        mov ecx, r14d
        mov r8d, 2505548
        call midamp_box
        lea rax, [paint.buttons.rel]
        movsxd rcx, dword[rbx + rax]
        add rcx, rax
        lea edi, [r15 + 6]
        push 12
        pop rsi
        mov edx, 15330802
        call midamp_text
        add rbx, 4
        add r15d, 70
        jmp midamp_LBB0_31
midamp_LBB0_33:
        cmp dword[muted], 0
        mov r8d, 3561074
        mov eax, 2505548
        cmove r8d, eax
        mov edi, 360
        mov esi, r12d
        push 72
        pop rdx
        mov ecx, r14d
        call midamp_box
        mov edi, 370
        push 12
        pop rsi
        mov edx, 15330802
        lea rcx, [midamp_L_str_12]
        call midamp_text
        mov edi, r12d
        push 38
        pop rsi
        mov edx, 424
        push 6
        pop rcx
        mov r8d, 2505548
        call midamp_box
        cmp dword[loaded], 0
        js midamp_LBB0_37
        mov eax, dword[plan_slot]
        imul rax, rax, 65544
        lea rcx, [plans]
        mov ecx, dword[rax + rcx + 65540]
        test rcx, rcx
        je midamp_LBB0_37
        mov eax, dword[position]
        imul rax, rax, 424
        xor edx, edx
        div rcx
        test eax, eax
        je midamp_LBB0_37
        mov edi, r12d
        push 38
        pop rsi
        mov edx, eax
        push 6
        pop rcx
        mov r8d, 11397364
        call midamp_box
midamp_LBB0_37:
        mov rcx, qword[status]
        mov edi, r12d
        push 51
        pop rsi
        mov edx, 11397364
        call midamp_text
        mov dword[rbp - 53], 3158074
        mov dword[rbp - 56], 976236589
        call displayed_seconds
        mov ecx, eax
        mov dword[shown_second], eax
        xor edx, edx
        push 60
        pop rsi
        div esi
        mov esi, edx
        xor edx, edx
        push 100
        pop rdi
        div edi
        movzx eax, dl
        mov dil, 10
        div dil
        movzx edx, ah
        or al, 48
        mov byte[rbp - 55], al
        or dl, 48
        mov byte[rbp - 54], dl
        movzx eax, sil
        div dil
        or al, 48
        mov byte[rbp - 52], al
        mov eax, ecx
        xor edx, edx
        push 10
        pop rbx
        div ebx
        or dl, 48
        cmp dword[remaining_time], 0
        mov byte[rbp - 51], dl
        lea rcx, [rbp - 56]
        lea rax, [rbp - 55]
        cmove rcx, rax
        mov edi, r12d
        push 73
        pop r14
        mov esi, r14d
        mov edx, 15330802
        call midamp_text
        movaps xmm0, dqword[midamp_L__const_paint_stats]
        movaps dqword[rbp - 96], xmm0
        mov rax, 13563760667356783
        mov qword[rbp - 80], rax
        mov eax, dword[track]
        xor edx, edx
        div ebx
        add al, 48
        mov byte[rbp - 92], al
        or dl, 48
        mov byte[rbp - 91], dl
        mov eax, dword[channel]
        xor edx, edx
        div ebx
        add al, 48
        mov byte[rbp - 85], al
        or dl, 48
        mov byte[rbp - 84], dl
        mov ecx, dword[transpose]
        mov eax, ecx
        neg eax
        cmovs eax, ecx
        shr ecx, 31
        add cl, cl
        add cl, 43
        mov byte[rbp - 76], cl
        xor edx, edx
        div ebx
        add al, 48
        mov byte[rbp - 75], al
        or dl, 48
        mov byte[rbp - 74], dl
        push 64
        pop rdi
        mov esi, r14d
        mov edx, 15330802
        lea rcx, [rbp - 96]
        call midamp_text
        mov eax, dword[first]
        mov r14, rax
        shl r14, 12
        inc r14
        mov r12, rax
midamp_LBB0_38:
        mov ecx, dword[count]
        cmp r12, rcx
        jae midamp_LBB0_49
        lea ecx, [rax + 7]
        cmp r12, rcx
        jae midamp_LBB0_49
        mov ecx, r12d
        sub ecx, eax
        imul r15d, ecx, 21
        lea r13d, [r15 + 96]
        mov rbx, qword[selection]
        bt rbx, r12
        mov r8d, 2505548
        mov eax, 3561074
        cmovb r8d, eax
        push 8
        pop rdi
        mov esi, r13d
        mov edx, 424
        push 19
        pop rcx
        call midamp_box
        bt rbx, r12
        jb midamp_LBB0_43
        mov eax, dword[selected]
        cmp r12, rax
        jne midamp_LBB0_43
        push 8
        pop rdi
        mov esi, r13d
        push 2
        pop rdx
        push 19
        pop rcx
        mov r8d, 15330802
        call midamp_box
midamp_LBB0_43:
        mov rax, qword[playlist]
        mov rsi, r12
        shl rsi, 12
        add rsi, rax
        add rax, r14
midamp_LBB0_44:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je midamp_LBB0_46
        test ecx, ecx
        jne midamp_LBB0_47
        jmp midamp_LBB0_48
midamp_LBB0_46:
        mov rsi, rax
midamp_LBB0_47:
        inc rax
        jmp midamp_LBB0_44
midamp_LBB0_48:
        lea rbx, [rbp - 208]
        mov rdi, rbx
        push 49
        pop rdx
        call copy
        add r15d, 98
        mov eax, dword[loaded]
        cmp r12, rax
        mov edx, 15330802
        mov eax, 11397364
        cmove edx, eax
        push 16
        pop rdi
        mov esi, r15d
        mov rcx, rbx
        call midamp_text
        inc r12
        mov eax, dword[first]
        add r14, 4096
        jmp midamp_LBB0_38
midamp_LBB0_49:
        cmp dword[editing], 0
        je midamp_LBB0_51
        push 8
        pop r12
        mov edi, r12d
        mov esi, 250
        mov edx, 424
        push 27
        pop rcx
        mov r8d, 3561074
        call midamp_box
        mov ecx, dword[length]
        sub ecx, 50
        mov eax, 0
        cmovb ecx, eax
        lea rax, [text_input]
        add rcx, rax
        push 14
        pop rdi
        mov esi, 255
        mov edx, 15330802
        call midamp_text
        cmp dword[editing], 2
        lea rcx, [midamp_L_str_14]
        lea rax, [midamp_L_str_13]
        cmove rcx, rax
        push 23
        pop r14
        jmp midamp_LBB0_52
midamp_LBB0_51:
        push 8
        pop r12
        mov edi, r12d
        mov esi, 250
        push 74
        pop rdx
        push 23
        pop r14
        mov ecx, r14d
        mov r8d, 2505548
        call midamp_box
        push 88
        pop rdi
        mov esi, 250
        push 76
        pop rdx
        mov ecx, r14d
        mov r8d, 2505548
        call midamp_box
        mov edi, 170
        mov esi, 250
        push 94
        pop r15
        mov edx, r15d
        mov ecx, r14d
        mov r8d, 2505548
        call midamp_box
        cmp dword[loop_song], 0
        mov r8d, 3561074
        mov ebx, 2505548
        cmove r8d, ebx
        mov edi, 270
        mov esi, 250
        push 72
        pop rdx
        mov ecx, r14d
        call midamp_box
        cmp dword[shuffle], 0
        mov r8d, 3561074
        cmove r8d, ebx
        mov edi, 348
        mov esi, 250
        push 84
        pop rdx
        mov ecx, r14d
        call midamp_box
        push 14
        pop rdi
        mov esi, 253
        mov edx, 15330802
        lea rcx, [midamp_L_str_15]
        call midamp_text
        mov edi, r15d
        mov esi, 253
        mov edx, 15330802
        lea rcx, [midamp_L_str_16]
        call midamp_text
        mov edi, 176
        mov esi, 253
        mov edx, 15330802
        lea rcx, [midamp_L_str_17]
        call midamp_text
        mov edi, 276
        mov esi, 253
        mov edx, 15330802
        lea rcx, [midamp_L_str_18]
        call midamp_text
        mov edi, 354
        mov esi, 253
        mov edx, 15330802
        lea rcx, [midamp_L_str_19]
        call midamp_text
        lea rcx, [midamp_L_str_20]
midamp_LBB0_52:
        mov edi, r12d
        mov esi, 281
        mov edx, 11397364
        call midamp_text
        mov edi, 440
        mov esi, 300
        call present
        mov byte[dirty], 0
midamp_LBB0_53:
        call midamp_picker_pid
        mov rbx, rax
        xor esi, esi
        test rax, rax
        setne sil
        shl esi, 8
        or rsi, 19
        xor eax, eax
        cmp dword[state], 1
        sete al
        lea rdx, [2*rax - 1]
        push 15
        pop rdi
        xor ecx, ecx
        mov r8, rbx
        call native_call
        mov r15, rax
        mov rax, -9223372036854775792
        test r15, rax
        jne midamp_LBB0_248
        test r15b, 1
        je midamp_LBB0_98
        call key_event
        mov r13d, eax
        cmp eax, 256
        setb al
        test r13w, r13w
        sets cl
        or cl, al
        jne midamp_LBB0_98
        mov eax, r13d
        shr eax, 8
        movzx r8d, r13b
        mov dword[click_row], 40
        mov byte[dirty], 1
        mov esi, dword[editing]
        test esi, esi
        je midamp_LBB0_61
        cmp eax, 28
        je midamp_LBB0_67
        cmp eax, 1
        je midamp_LBB0_69
        cmp eax, 14
        sete cl
        mov edx, dword[length]
        mov eax, edx
        test edx, edx
        setne dl
        and dl, cl
        cmp dl, 1
        jne midamp_LBB0_90
        dec eax
        mov dword[length], eax
        lea rcx, [text_input]
        mov byte[rax + rcx], 0
        jmp midamp_LBB0_98
midamp_LBB0_61:
        mov ecx, dword[choice]
        test ecx, ecx
        setne dl
        lea esi, [r8 - 48]
        cmp esi, 10
        setb dil
        and dil, dl
        cmp dil, 1
        jne midamp_LBB0_70
        cmp ecx, 1
        jne midamp_LBB0_93
        cmp dword[loaded], 0
        js midamp_LBB0_93
        mov eax, dword[file_slot]
        imul rax, rax, 1552
        lea rcx, [songs]
        cmp esi, dword[rax + rcx + 1540]
        jae midamp_LBB0_96
        lea rcx, [songs]
        add rax, rcx
        mov ecx, esi
        imul rcx, rcx, 24
        mov eax, dword[rax + rcx + 16]
        test eax, eax
        je midamp_LBB0_96
        mov ecx, eax
        and ecx, -513
        cmove ecx, eax
        bsf eax, ecx
        mov edi, esi
        mov esi, eax
        jmp midamp_LBB0_95
midamp_LBB0_67:
        cmp dword[length], 0
        je midamp_LBB0_69
        lea rdi, [text_input]
        call add_selection
midamp_LBB0_69:
        and dword[editing], 0
        jmp midamp_LBB0_98
midamp_LBB0_70:
        and dword[choice], 0
        cmp eax, 339
        je midamp_LBB0_199
        cmp eax, 14
        je midamp_LBB0_194
        cmp eax, 28
        je midamp_LBB0_170
        cmp eax, 30
        je midamp_LBB0_158
        cmp eax, 57
        je midamp_LBB0_169
        cmp eax, 61
        je midamp_LBB0_160
        cmp eax, 62
        je midamp_LBB0_190
        cmp eax, 63
        je midamp_LBB0_167
        cmp eax, 272
        je midamp_LBB0_162
        cmp eax, 281
        je midamp_LBB0_195
        cmp eax, 290
        je midamp_LBB0_168
        cmp eax, 292
        je midamp_LBB0_197
        cmp eax, 327
        je midamp_LBB0_173
        cmp eax, 328
        je midamp_LBB0_191
        cmp eax, 331
        je midamp_LBB0_182
        cmp eax, 333
        je midamp_LBB0_163
        cmp eax, 335
        je midamp_LBB0_172
        cmp eax, 336
        je midamp_LBB0_171
        cmp eax, 1
        jne midamp_LBB0_175
        mov byte[exiting], 1
        jmp midamp_LBB0_98
midamp_LBB0_90:
        add r8d, -32
        cmp r8d, 94
        ja midamp_LBB0_98
        lea ecx, [rax + 1]
        cmp ecx, 4095
        ja midamp_LBB0_98
        mov dword[length], ecx
        lea rdx, [text_input]
        mov byte[rax + rdx], r13b
        mov eax, ecx
        mov byte[rax + rdx], 0
        jmp midamp_LBB0_98
midamp_LBB0_93:
        cmp ecx, 2
        jne midamp_LBB0_96
        mov edi, dword[track]
midamp_LBB0_95:
        call configure_voice
        jmp midamp_LBB0_97
midamp_LBB0_96:
        lea rax, [midamp_L_str_21]
        mov qword[status], rax
midamp_LBB0_97:
        and dword[choice], 0
midamp_LBB0_98:
        test r15b, 2
        je midamp_LBB0_100
        lea rdi, [rbp - 208]
        call midamp_click
        mov r15d, eax
        movzx esi, r15w
        cmp dword[editing], 0
        setne al
        lea ecx, [rsi - 432]
        cmp ecx, -424
        setb cl
        or cl, al
        je midamp_LBB0_110
midamp_LBB0_100:
        test rbx, rbx
        je midamp_LBB0_103
        call midamp_picker
        test rax, rax
        je midamp_LBB0_103
        mov esi, dword[picker_mode]
        mov rdi, rax
        call add_selection
        mov byte[dirty], 1
midamp_LBB0_103:
        cmp dword[state], 1
        jne midamp_LBB0_28
        xor edi, edi
        call measure_batch
        call displayed_seconds
        cmp eax, dword[shown_second]
        je midamp_LBB0_106
        mov dword[shown_second], eax
        mov byte[dirty], 1
midamp_LBB0_106:
        mov edi, dword[position]
        cmp edi, dword[batch_end]
        jb midamp_LBB0_28
        mov eax, dword[plan_slot]
        imul rax, rax, 65544
        lea rcx, [plans]
        cmp edi, dword[rax + rcx + 65540]
        jb midamp_LBB0_230
        cmp byte[auto_exit], 1
        jne midamp_LBB0_129
        mov byte[exiting], 1
        jmp midamp_LBB0_147
midamp_LBB0_110:
        mov qword[rbp - 48], rbx
        mov edi, dword[rbp - 208]
        mov byte[dirty], 1
        lea eax, [r15 - 6291456]
        cmp eax, 9633791
        ja midamp_LBB0_115
        mov r14d, r15d
        shr r14d, 16
        lea eax, [r14 - 96]
        xor edx, edx
        push 21
        pop rcx
        div ecx
        add eax, dword[first]
        cmp eax, dword[count]
        jae midamp_LBB0_122
        cmp edx, 19
        jae midamp_LBB0_122
        mov dword[rbp - 60], edi
        mov qword[rbp - 72], rsi
        mov ebx, eax
        call midamp_modifiers
        mov r13d, eax
        mov esi, eax
        and esi, 7
        mov edi, ebx
        call extend_selection
        and r13d, 7
        je midamp_LBB0_135
        mov dword[click_row], 40
        jmp midamp_LBB0_143
midamp_LBB0_115:
        mov dword[click_row], 40
        lea eax, [r15 - 524288]
        cmp eax, 1507327
        ja midamp_LBB0_123
        add r15d, -8
        mov eax, r15d
        xor edx, edx
        mov cx, 70
        div cx
        cmp ax, 4
        mov rbx, qword[rbp - 48]
        je midamp_LBB0_152
        movzx eax, ax
        cmp eax, 1
        je midamp_LBB0_148
        cmp eax, 2
        je midamp_LBB0_150
        cmp eax, 3
        je midamp_LBB0_149
        test eax, eax
        jne midamp_LBB0_151
        xor edi, edi
        jmp midamp_LBB0_153
midamp_LBB0_122:
        mov dword[click_row], 40
        push 23
        pop r14
midamp_LBB0_123:
        cmp esi, 56
        setae al
        lea ecx, [r15 - 4784128]
        cmp ecx, 1048576
        setae cl
        or cl, al
        mov rbx, qword[rbp - 48]
        jne midamp_LBB0_125
        xor eax, eax
        cmp dword[remaining_time], 0
        sete al
        mov dword[remaining_time], eax
        jmp midamp_LBB0_100
midamp_LBB0_125:
        add r15d, -16384000
        cmp r15d, 1507327
        ja midamp_LBB0_100
        cmp esi, 81
        ja midamp_LBB0_144
        push 1
midamp_LBB0_128:
        pop rdi
        call browse
        jmp midamp_LBB0_100
midamp_LBB0_129:
        cmp dword[loop_song], 0
        je midamp_LBB0_131
        and dword[batch_end], 0
        and dword[position], 0
        jmp midamp_LBB0_147
midamp_LBB0_131:
        mov eax, dword[count]
        cmp eax, 2
        jb midamp_LBB0_146
        cmp dword[shuffle], 0
        jne midamp_LBB0_134
        mov ecx, dword[loaded]
        inc ecx
        cmp ecx, eax
        jae midamp_LBB0_146
midamp_LBB0_134:
        push 1
        pop rdi
        mov esi, edi
        call move_track
        jmp midamp_LBB0_147
midamp_LBB0_135:
        cmp ebx, dword[click_row]
        mov r13d, dword[rbp - 60]
        jne midamp_LBB0_141
        mov r12d, dword[click_point]
        push 13
        pop rdi
        push 49
        pop rsi
        push 2
        pop rdx
        push -1
        pop rcx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle midamp_LBB0_141
        mov ecx, r13d
        sub ecx, dword[click_tick]
        cmp rax, rcx
        jb midamp_LBB0_141
        movzx eax, r12w
        mov rcx, qword[rbp - 72]
        sub ecx, eax
        add ecx, 4
        cmp ecx, 8
        ja midamp_LBB0_141
        shr r12d, 16
        sub r14d, r12d
        add r14d, 4
        cmp r14d, 8
        ja midamp_LBB0_141
        mov dword[click_row], 40
        call play
        jmp midamp_LBB0_142
midamp_LBB0_141:
        mov dword[click_row], ebx
        mov dword[click_point], r15d
        mov dword[click_tick], r13d
midamp_LBB0_142:
        push 8
        pop r12
midamp_LBB0_143:
        push 23
        pop r14
        mov rbx, qword[rbp - 48]
        jmp midamp_LBB0_100
midamp_LBB0_144:
        lea eax, [rsi - 88]
        cmp eax, 75
        ja midamp_LBB0_154
        mov dword[editing], 1
        and dword[length], 0
        mov byte[text_input], 0
        jmp midamp_LBB0_100
midamp_LBB0_146:
        and dword[state], 0
        lea rax, [midamp_L_str_37]
        mov qword[status], rax
midamp_LBB0_147:
        mov byte[dirty], 1
        jmp midamp_LBB0_28
midamp_LBB0_148:
        call play
        jmp midamp_LBB0_100
midamp_LBB0_149:
        call stop_playback
        lea rax, [midamp_L_str]
        mov qword[status], rax
        jmp midamp_LBB0_100
midamp_LBB0_150:
        call pause_resume
        jmp midamp_LBB0_100
midamp_LBB0_151:
        push 1
        pop rdi
        call measure_batch
        xor eax, eax
        cmp dword[muted], 0
        sete al
        mov dword[muted], eax
        jmp midamp_LBB0_100
midamp_LBB0_152:
        push 1
        pop rdi
midamp_LBB0_153:
        xor esi, esi
        call move_track
        jmp midamp_LBB0_100
midamp_LBB0_154:
        lea eax, [rsi - 170]
        cmp eax, 93
        ja midamp_LBB0_156
        push 2
        jmp midamp_LBB0_128
midamp_LBB0_156:
        lea eax, [rsi - 270]
        cmp eax, 71
        ja midamp_LBB0_207
        xor eax, eax
        cmp dword[loop_song], 0
        sete al
        mov dword[loop_song], eax
        jmp midamp_LBB0_100
midamp_LBB0_158:
        call midamp_modifiers
        test al, 4
        je midamp_LBB0_98
        mov cl, byte[count]
        push -1
        pop rax
        shl rax, cl
        not rax
        mov qword[selection], rax
        jmp midamp_LBB0_98
midamp_LBB0_160:
        push 1
        jmp midamp_LBB0_161
midamp_LBB0_162:
        xor edi, edi
        jmp midamp_LBB0_196
midamp_LBB0_163:
        cmp dword[loaded], 0
        js midamp_LBB0_98
        mov eax, dword[file_slot]
        imul rax, rax, 1552
        lea rcx, [songs]
        add rax, rcx
        mov edi, dword[track]
        imul rcx, rdi, 24
        mov eax, dword[rcx + rax + 16]
        mov esi, dword[channel]
midamp_LBB0_165:
        inc esi
        and esi, 15
        bt eax, esi
        jae midamp_LBB0_165
        jmp midamp_LBB0_189
midamp_LBB0_167:
        push 2
midamp_LBB0_161:
        pop rdi
        call browse
        jmp midamp_LBB0_98
midamp_LBB0_168:
        cmp dword[state], 0
        je midamp_LBB0_170
midamp_LBB0_169:
        call pause_resume
        jmp midamp_LBB0_98
midamp_LBB0_170:
        call play
        jmp midamp_LBB0_98
midamp_LBB0_171:
        mov r13d, dword[selected]
        inc r13d
        cmp r13d, dword[count]
        jae midamp_LBB0_98
        jmp midamp_LBB0_193
midamp_LBB0_172:
        push -1
        jmp midamp_LBB0_174
midamp_LBB0_173:
        push 1
midamp_LBB0_174:
        pop rdi
        call shift_pitch
        jmp midamp_LBB0_98
midamp_LBB0_175:
        mov eax, r13d
        or al, 32
        cmp al, 98
        mov qword[rbp - 48], r8
        je midamp_LBB0_222
        movzx eax, al
        cmp eax, 99
        je midamp_LBB0_221
        cmp eax, 109
        je midamp_LBB0_218
        cmp eax, 118
        je midamp_LBB0_220
        cmp eax, 120
        je midamp_LBB0_219
        cmp eax, 122
        jne midamp_LBB0_224
        xor edi, edi
        jmp midamp_LBB0_223
midamp_LBB0_182:
        cmp dword[loaded], 0
        js midamp_LBB0_98
        mov eax, dword[file_slot]
        imul rax, rax, 1552
        lea rsi, [songs]
        lea rcx, [rsi + rax]
        mov edx, dword[track]
        mov esi, dword[rax + rsi + 1540]
        lea edi, [rsi - 1]
        push -1
        pop r8
midamp_LBB0_184:
        inc r8d
        cmp esi, r8d
        je midamp_LBB0_98
        add edx, edi
        mov eax, edx
        cdq
        idiv esi
        movsxd rax, edx
        imul rax, rax, 24
        mov eax, dword[rcx + rax + 16]
        test eax, eax
        je midamp_LBB0_184
        mov esi, dword[channel]
        bt eax, esi
        jb midamp_LBB0_188
        mov ecx, eax
        and ecx, -513
        cmove ecx, eax
        bsf esi, ecx
midamp_LBB0_188:
        mov edi, edx
midamp_LBB0_189:
        call configure_voice
        jmp midamp_LBB0_98
midamp_LBB0_190:
        mov dword[editing], 1
        and dword[length], 0
        mov byte[text_input], 0
        jmp midamp_LBB0_98
midamp_LBB0_191:
        mov r13d, dword[selected]
        test r13d, r13d
        je midamp_LBB0_98
        dec r13d
midamp_LBB0_193:
        call midamp_modifiers
        and eax, 3
        mov edi, r13d
        mov esi, eax
        call extend_selection
        jmp midamp_LBB0_98
midamp_LBB0_194:
        call rewind_song
        jmp midamp_LBB0_98
midamp_LBB0_195:
        push 1
        pop rdi
midamp_LBB0_196:
        xor esi, esi
        call move_track
        jmp midamp_LBB0_98
midamp_LBB0_197:
        call stop_playback
        lea rax, [midamp_L_str]
midamp_LBB0_198:
        mov qword[status], rax
        jmp midamp_LBB0_98
midamp_LBB0_199:
        mov rdx, qword[selection]
        test rdx, rdx
        je midamp_LBB0_98
        mov qword[rbp - 48], rbx
        mov esi, dword[count]
        mov ecx, dword[loaded]
        mov r13, qword[playlist]
        xor r14d, r14d
        mov qword[rbp - 104], r13
        push -1
        pop r12
        xor ebx, ebx
        mov qword[rbp - 72], rdx
        mov qword[rbp - 112], rsi
midamp_LBB0_201:
        cmp rsi, r14
        je midamp_LBB0_209
        bt rdx, r14
        jb midamp_LBB0_206
        cmp rcx, r14
        cmove r12d, ebx
        mov edi, ebx
        cmp r14, rdi
        je midamp_LBB0_205
        shl rdi, 12
        add rdi, qword[rbp - 104]
        mov rsi, r13
        mov dword[rbp - 60], r12d
        mov edx, 4096
        mov r12, rcx
        call copy
        mov rsi, qword[rbp - 112]
        mov rcx, r12
        mov rdx, qword[rbp - 72]
        mov r12d, dword[rbp - 60]
midamp_LBB0_205:
        inc ebx
midamp_LBB0_206:
        inc r14
        add r13, 4096
        jmp midamp_LBB0_201
midamp_LBB0_207:
        cmp esi, 348
        jb midamp_LBB0_100
        xor eax, eax
        cmp dword[shuffle], 0
        sete al
        mov dword[shuffle], eax
        jmp midamp_LBB0_100
midamp_LBB0_209:
        test ecx, ecx
        js midamp_LBB0_212
        test r12d, r12d
        jns midamp_LBB0_212
        mov r14, rdx
        call stop_playback
        mov rdx, r14
        and dword[channel], 0
        and dword[track], 0
        lea rax, [midamp_L_str]
        mov qword[status], rax
midamp_LBB0_212:
        mov dword[loaded], r12d
        mov dword[count], ebx
        mov eax, ebx
        sub eax, 7
        mov ecx, 0
        cmovb eax, ecx
        cmp dword[first], eax
        push 8
        pop r12
        push 23
        pop r14
        jbe midamp_LBB0_214
        mov dword[first], eax
midamp_LBB0_214:
        test ebx, ebx
        je midamp_LBB0_216
        bsf rax, rdx
        lea edi, [rbx - 1]
        cmp ebx, eax
        cmova edi, eax
        call select_item
        jmp midamp_LBB0_217
midamp_LBB0_216:
        and dword[anchor], 0
        and dword[selected], 0
        and qword[selection], 0
midamp_LBB0_217:
        mov rbx, qword[rbp - 48]
        call save_playlist
        jmp midamp_LBB0_98
midamp_LBB0_218:
        push 1
        pop rdi
        call measure_batch
        xor eax, eax
        cmp dword[muted], 0
        sete al
        mov dword[muted], eax
        jmp midamp_LBB0_224
midamp_LBB0_219:
        call play
        jmp midamp_LBB0_224
midamp_LBB0_220:
        call stop_playback
        lea rax, [midamp_L_str]
        mov qword[status], rax
        jmp midamp_LBB0_224
midamp_LBB0_221:
        call pause_resume
        jmp midamp_LBB0_224
midamp_LBB0_222:
        push 1
        pop rdi
midamp_LBB0_223:
        xor esi, esi
        call move_track
midamp_LBB0_224:
        cmp r13b, 93
        je midamp_LBB0_226
        movzx eax, r13b
        cmp eax, 91
        jne midamp_LBB0_227
midamp_LBB0_226:
        xor eax, eax
        cmp dword[rbp - 48], 91
        lea rcx, [midamp_L_str_23]
        lea rdx, [midamp_L_str_22]
        cmove rcx, rdx
        setne al
        inc eax
        mov dword[choice], eax
        mov qword[status], rcx
        jmp midamp_LBB0_98
midamp_LBB0_227:
        cmp dword[rbp - 48], 92
        sete al
        mov r13d, dword[loaded]
        test r13d, r13d
        setns cl
        and cl, al
        cmp cl, 1
        jne midamp_LBB0_98
        call stop_playback
        mov edi, r13d
        call prepare_track
        test eax, eax
        je midamp_LBB0_98
        lea rax, [midamp_L_str_24]
        jmp midamp_LBB0_198
midamp_LBB0_230:
        add rax, rcx
        mov r12d, dword[rax + 65536]
        xor ecx, ecx
        mov edx, r12d
midamp_LBB0_231:
        mov esi, edx
        sub esi, ecx
        jbe midamp_LBB0_235
        shr esi, 1
        lea r8d, [rsi + rcx]
        cmp dword[rax + 8*r8], edi
        ja midamp_LBB0_234
        add ecx, esi
        inc ecx
        jmp midamp_LBB0_231
midamp_LBB0_234:
        mov edx, r8d
        jmp midamp_LBB0_231
midamp_LBB0_235:
        lea r8d, [rdi + 40]
        mov r9d, dword[muted]
        mov r10d, dword[transpose]
        mov r11d, ecx
        lea r14, [rax + 8*r11]
        add r14, 4
        lea rbx, [rbp - 206]
        xor esi, esi
midamp_LBB0_236:
        mov r15d, edi
        lea rax, [r11 + rsi]
        cmp rax, r12
        jae midamp_LBB0_246
        cmp r15d, r8d
        jae midamp_LBB0_246
        cmp rsi, 32
        jae midamp_LBB0_246
        mov edi, dword[r14 + 8*rsi - 4]
        mov ecx, dword[r14 + 8*rsi]
        cmp edi, r8d
        cmovae edi, r8d
        xor edx, edx
        test ecx, ecx
        js midamp_LBB0_245
        test r9d, r9d
        jne midamp_LBB0_245
        add ecx, r10d
        test ecx, ecx
        mov eax, 0
        cmovg eax, ecx
        cmp eax, 127
        push 127
        pop rdx
        cmovge eax, edx
        movzx eax, al
        mov dl, 12
        div dl
        movzx edx, ah
        lea r13, [pitch_divisor.octave]
        movzx edx, word[r13 + 2*rdx]
        cmp ecx, 36
        jl midamp_LBB0_243
        add al, -3
        mov ecx, eax
        shr edx, cl
        jmp midamp_LBB0_245
midamp_LBB0_243:
        mov cl, 3
        sub cl, al
        shl edx, cl
        mov eax, 65535
        cmp edx, eax
        jb midamp_LBB0_245
        mov edx, 65535
midamp_LBB0_245:
        mov eax, edi
        sub eax, r15d
        mov byte[rbx - 2], al
        mov byte[rbx - 1], dl
        mov byte[rbx], dh
        inc rsi
        add rbx, 3
        jmp midamp_LBB0_236
midamp_LBB0_246:
        lea rdi, [rbp - 208]
        call midamp_speaker
        test rax, rax
        jne midamp_LBB0_27
        mov dword[batch_end], r15d
        jmp midamp_LBB0_27
midamp_LBB0_248:
        call stop_playback
midamp_LBB0_249:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
midamp_LBB0_250:
        lea rax, [midamp_L_str_1]
        mov qword[status], rax
        jmp midamp_LBB0_26
add_path:
        mov rsi, rdi
        xor eax, eax
        mov edx, 9217
        xor ecx, ecx
midamp_LBB1_1:
        cmp rcx, 4096
        je midamp_LBB1_8
        movzx edi, byte[rsi + rcx]
        cmp edi, 13
        ja midamp_LBB1_4
        bt edx, edi
        jb midamp_LBB1_5
midamp_LBB1_4:
        inc rcx
        jmp midamp_LBB1_1
midamp_LBB1_5:
        test ecx, 2147479551
        je midamp_LBB1_8
        cmp byte[rsi + rcx], 0
        setne dl
        mov ecx, dword[count]
        cmp ecx, 40
        sete dil
        or dil, dl
        jne midamp_LBB1_8
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, ecx
        lea eax, [rbx + 1]
        mov dword[count], eax
        mov rdi, rbx
        shl rdi, 12
        add rdi, qword[playlist]
        mov edx, 4096
        call copy
        mov edi, ebx
        call select_item
        push 1
        pop rax
        add rsp, 8
        pop rbx
        pop rbp
midamp_LBB1_8:
        ret
prepare_track:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov ebx, dword[file_slot]
        xor rbx, 1
        mov eax, dword[plan_slot]
        mov qword[rbp - 88], rax
        mov dword[rbp - 68], edi
        mov edi, edi
        shl rdi, 12
        add rdi, qword[playlist]
        mov rax, rbx
        shl rax, 19
        lea r12, [files]
        add r12, rax
        mov edx, 524288
        mov rsi, r12
        call load_bounded
        test rax, rax
        jle midamp_LBB2_35
        mov r13, rax
        cmp r13d, 14
        jb midamp_LBB2_35
        push 4
        pop rsi
        mov rdi, r12
        call be
        cmp eax, 1297377380
        jne midamp_LBB2_35
        lea rdi, [r12 + 4]
        push 4
        pop rsi
        call be
        cmp eax, 6
        jb midamp_LBB2_35
        lea ecx, [r13 - 8]
        cmp eax, ecx
        ja midamp_LBB2_35
        imul rdx, rbx, 1552
        lea rcx, [songs]
        mov qword[rbp - 96], rdx
        mov dword[rbp - 44], eax
        lea r15, [rcx + rdx]
        lea rdi, [r12 + 8]
        push 2
        pop rsi
        call be
        mov r14d, eax
        mov dword[r15 + 1536], eax
        lea rdi, [r12 + 10]
        push 2
        pop rsi
        call be
        mov qword[rbp - 56], r15
        mov dword[r15 + 1540], eax
        mov r15d, dword[rbp - 44]
        cmp r14d, 3
        setae dl
        mov qword[rbp - 64], rax
        lea ecx, [rax - 65]
        cmp ecx, -64
        setb cl
        or cl, dl
        jne midamp_LBB2_35
        test r14d, r14d
        setne al
        cmp dword[rbp - 64], 1
        sete cl
        or cl, al
        cmp cl, 1
        jne midamp_LBB2_35
        lea rdi, [r12 + 12]
        push 2
        pop rsi
        call be
        test ax, ax
        js midamp_LBB2_8
        imul ecx, eax, 10000
        mov rdx, qword[rbp - 56]
        mov dword[rdx + 1544], ecx
        and dword[rdx + 1548], 0
        test eax, eax
        jne midamp_LBB2_15
        jmp midamp_LBB2_35
midamp_LBB2_8:
        mov ecx, eax
        and ecx, 255
        je midamp_LBB2_35
        shr eax, 8
        lea edx, [rax - 231]
        cmp edx, 2
        jb midamp_LBB2_12
        cmp eax, 227
        je midamp_LBB2_13
        cmp eax, 226
        jne midamp_LBB2_35
midamp_LBB2_12:
        mov edx, 256
        sub edx, eax
        imul edx, ecx
        push 100
        pop rax
        jmp midamp_LBB2_14
midamp_LBB2_13:
        imul edx, ecx, 30000
        mov eax, 100100
midamp_LBB2_14:
        mov rcx, qword[rbp - 56]
        mov dword[rcx + 1544], edx
        mov dword[rcx + 1548], eax
midamp_LBB2_15:
        xor qword[rbp - 88], 1
        mov eax, r15d
        lea r15, [r12 + rax]
        add r15, 8
        mov edx, r13d
        add rdx, r12
        mov dword[rbp - 44], 0
        lea r13, [rbp - 168]
        lea r12, [rbp - 128]
        mov qword[rbp - 80], rdx
midamp_LBB2_16:
        mov eax, dword[rbp - 44]
        cmp eax, dword[rbp - 64]
        jae midamp_LBB2_29
        mov rax, rdx
        sub rax, r15
        cmp rax, 8
        jl midamp_LBB2_29
        mov rdi, r15
        push 4
        pop rsi
        call be
        mov r14d, eax
        lea rdi, [r15 + 4]
        push 4
        pop rsi
        call be
        mov rdx, qword[rbp - 80]
        add r15, 8
        mov rcx, rdx
        sub rcx, r15
        mov esi, eax
        cmp rcx, rsi
        jb midamp_LBB2_35
        cmp r14d, 1297379947
        jne midamp_LBB2_28
        mov eax, dword[rbp - 44]
        imul rax, rax, 24
        mov qword[rbp - 112], rsi
        lea rcx, [r15 + rsi]
        mov rdx, qword[rbp - 56]
        mov qword[rdx + rax], r15
        mov qword[rdx + rax + 8], rcx
        and qword[rdx + rax + 16], 0
        mov qword[rbp - 168], r15
        mov qword[rbp - 160], rcx
        and qword[rbp - 152], 0
        add rax, rdx
        mov qword[rbp - 104], rax
        xorps xmm0, xmm0
        movups dqword[rbp - 144], xmm0
        xor r14d, r14d
midamp_LBB2_21:
        mov rdi, r13
        mov rsi, r12
        call next
        test eax, eax
        je midamp_LBB2_25
        mov eax, dword[rbp - 128]
        mov ecx, eax
        and ecx, -16
        cmp ecx, 144
        jne midamp_LBB2_21
        cmp dword[rbp - 120], 0
        je midamp_LBB2_21
        and al, 15
        bts r14d, eax
        mov rax, qword[rbp - 104]
        mov dword[rax + 16], r14d
        jmp midamp_LBB2_21
midamp_LBB2_25:
        cmp dword[rbp - 136], 0
        mov rdx, qword[rbp - 80]
        mov rsi, qword[rbp - 112]
        jne midamp_LBB2_35
        cmp dword[rbp - 140], 0
        je midamp_LBB2_35
        inc dword[rbp - 44]
midamp_LBB2_28:
        add r15, rsi
        jmp midamp_LBB2_16
midamp_LBB2_29:
        mov eax, dword[rbp - 44]
        cmp eax, dword[rbp - 64]
        jne midamp_LBB2_35
        mov ecx, dword[rbp - 64]
        mov rax, qword[rbp - 96]
        lea rdx, [songs]
        add rax, rdx
        add rax, 16
        xor r15d, r15d
        mov r14, qword[rbp - 88]
midamp_LBB2_31:
        cmp rcx, r15
        je midamp_LBB2_38
        cmp dword[rax], 0
        jne midamp_LBB2_37
        inc r15
        add rax, 24
        jmp midamp_LBB2_31
midamp_LBB2_35:
        lea rax, [midamp_L_str_2]
midamp_LBB2_36:
        mov qword[status], rax
        xor eax, eax
midamp_LBB2_42:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
midamp_LBB2_37:
        cmp ecx, r15d
        jne midamp_LBB2_39
midamp_LBB2_38:
        lea rax, [midamp_L_str_3]
        jmp midamp_LBB2_36
midamp_LBB2_39:
        mov eax, dword[rax]
        mov ecx, eax
        and ecx, -513
        cmove ecx, eax
        bsf r12d, ecx
        imul rax, r14, 65544
        lea rdi, [plans]
        add rdi, rax
        mov rsi, qword[rbp - 56]
        mov edx, r15d
        mov ecx, r12d
        call plan_song
        test eax, eax
        je midamp_LBB2_40
        mov dword[file_slot], ebx
        mov dword[plan_slot], r14d
        mov eax, dword[rbp - 68]
        mov dword[loaded], eax
        mov dword[track], r15d
        mov dword[channel], r12d
        and dword[batch_end], 0
        and dword[position], 0
        push 1
        pop rax
        jmp midamp_LBB2_42
midamp_LBB2_40:
        lea rax, [midamp_L_str_4]
        jmp midamp_LBB2_36
play:
        push rbp
        mov rbp, rsp
        cmp dword[count], 0
        je midamp_LBB3_1
        mov edi, dword[selected]
        pop rbp
        jmp play_track
midamp_LBB3_1:
        lea rax, [midamp_L_str_5]
        mov qword[status], rax
        pop rbp
        ret
add_selection:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 5160
        mov rbx, rdi
        cmp esi, 2
        jne midamp_LBB4_5
        lea rdi, [rbp - 5200]
        mov rsi, rbx
        mov edx, 4096
        call copy
        test eax, eax
        je midamp_LBB4_4
        mov r14d, eax
        mov r15d, eax
        cmp byte[rbx + r15], 0
        jne midamp_LBB4_4
        lea r12d, [r14 + 1]
        cmp r12d, 4096
        jb midamp_LBB4_10
midamp_LBB4_4:
        lea rax, [midamp_L_str_28]
        jmp midamp_LBB4_8
midamp_LBB4_5:
        mov rdi, rbx
        call add_path
        test eax, eax
        je midamp_LBB4_7
        lea rax, [midamp_L_str_36]
        mov qword[status], rax
        add rsp, 5160
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp save_playlist
midamp_LBB4_7:
        lea rax, [midamp_L_str_35]
midamp_LBB4_8:
        mov qword[status], rax
midamp_LBB4_9:
        add rsp, 5160
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
midamp_LBB4_10:
        cmp dword[count], 40
        jne midamp_LBB4_12
        lea rax, [midamp_L_str_29]
        jmp midamp_LBB4_8
midamp_LBB4_12:
        push 4
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js midamp_LBB4_15
        mov rbx, rax
        mov eax, r14d
        dec eax
        cmp byte[rbp + rax - 5200], 47
        jne midamp_LBB4_16
        mov r12d, r14d
        jmp midamp_LBB4_17
midamp_LBB4_15:
        lea rax, [midamp_L_str_30]
        jmp midamp_LBB4_8
midamp_LBB4_16:
        mov byte[rbp + r15 - 5200], 47
        mov r15d, r12d
midamp_LBB4_17:
        mov eax, dword[count]
        lea rcx, [r15 + rbp]
        add rcx, -5200
        mov qword[rbp - 72], rcx
        mov r15d, 4096
        sub r15d, r12d
        xor r12d, r12d
        push 105
        pop r13
        lea r14, [rbp - 1104]
        mov dword[rbp - 44], eax
midamp_LBB4_18:
        cmp eax, 39
        ja midamp_LBB4_52
        mov r8d, 1024
        push 13
        pop rdi
        mov rsi, r13
        mov rdx, rbx
        mov rcx, r14
        call native_call
        cmp rax, 1024
        jne midamp_LBB4_51
        test byte[rbp - 1104], 24
        jne midamp_LBB4_35
        cmp byte[rbp - 1072], 0
        lea r12, [rbp - 1072]
        jne midamp_LBB4_34
        xor eax, eax
midamp_LBB4_23:
        cmp rax, 8
        je midamp_LBB4_26
        mov cl, byte[rbp + rax - 1088]
        cmp cl, 32
        je midamp_LBB4_27
        mov byte[rbp + rax - 57], cl
        inc rax
        jmp midamp_LBB4_23
midamp_LBB4_26:
        push 8
        pop rax
midamp_LBB4_27:
        cmp byte[rbp - 1080], 32
        je midamp_LBB4_33
        mov ecx, eax
        lea rdx, [rcx + rbp]
        add rdx, -56
        mov byte[rdx - 1], 46
        add eax, 4
        xor esi, esi
midamp_LBB4_29:
        cmp rsi, 3
        je midamp_LBB4_33
        mov dil, byte[rbp + rsi - 1080]
        cmp dil, 32
        je midamp_LBB4_32
        mov byte[rdx + rsi], dil
        inc rsi
        jmp midamp_LBB4_29
midamp_LBB4_32:
        lea eax, [rcx + rsi]
        inc eax
midamp_LBB4_33:
        mov eax, eax
        mov byte[rbp + rax - 57], 0
        lea r12, [rbp - 57]
midamp_LBB4_34:
        mov rdi, qword[rbp - 72]
        mov rsi, r12
        mov edx, r15d
        call copy
        mov ecx, eax
        cmp byte[r12 + rcx], 0
        je midamp_LBB4_36
midamp_LBB4_35:
        mov r12d, 1024
        mov eax, dword[count]
        jmp midamp_LBB4_18
midamp_LBB4_36:
        cmp eax, 6
        jb midamp_LBB4_42
        lea ecx, [rax - 5]
        cmp byte[r12 + rcx], 46
        jne midamp_LBB4_43
        lea ecx, [rax - 4]
        mov cl, byte[r12 + rcx]
        and cl, -33
        cmp cl, 77
        jne midamp_LBB4_43
        lea ecx, [rax - 3]
        mov cl, byte[r12 + rcx]
        and cl, -33
        cmp cl, 73
        jne midamp_LBB4_43
        lea ecx, [rax - 2]
        mov cl, byte[r12 + rcx]
        and cl, -33
        cmp cl, 68
        jne midamp_LBB4_43
        lea ecx, [rax - 1]
        mov cl, byte[r12 + rcx]
        and cl, -33
        cmp cl, 73
        jne midamp_LBB4_43
        jmp midamp_LBB4_50
midamp_LBB4_42:
        cmp eax, 5
        jne midamp_LBB4_35
midamp_LBB4_43:
        lea ecx, [rax - 4]
        cmp byte[r12 + rcx], 46
        jne midamp_LBB4_35
        lea ecx, [rax - 3]
        mov cl, byte[r12 + rcx]
        or cl, 32
        lea edx, [rax - 2]
        mov dl, byte[r12 + rdx]
        or dl, 32
        dec eax
        mov al, byte[r12 + rax]
        or al, 32
        cmp cl, 109
        jne midamp_LBB4_47
        cmp dl, 105
        jne midamp_LBB4_47
        cmp al, 100
        je midamp_LBB4_50
midamp_LBB4_47:
        cmp cl, 107
        jne midamp_LBB4_35
        cmp dl, 97
        jne midamp_LBB4_35
        cmp al, 114
        jne midamp_LBB4_35
midamp_LBB4_50:
        lea rdi, [rbp - 5200]
        call add_path
        jmp midamp_LBB4_35
midamp_LBB4_51:
        mov r12, rax
midamp_LBB4_52:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov eax, dword[count]
        cmp eax, dword[rbp - 44]
        jne midamp_LBB4_54
        test r12, r12
        lea rax, [midamp_L_str_31]
        lea rcx, [midamp_L_str_32]
        cmovs rcx, rax
        mov qword[status], rcx
        jmp midamp_LBB4_9
midamp_LBB4_54:
        cmp eax, 40
        lea rax, [midamp_L_str_29]
        lea rcx, [midamp_L_str_34]
        cmove rcx, rax
        test r12, r12
        lea rax, [midamp_L_str_33]
        cmovns rax, rcx
        mov qword[status], rax
        call save_playlist
        jmp midamp_LBB4_9
stop_playback:
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        call measure_batch
        and dword[batch_end], 0
        and dword[position], 0
        and dword[state], 0
        pop rbp
        ret
select_item:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call focus_item
        mov dword[anchor], ebx
        push 1
        pop rax
        mov ecx, ebx
        shl rax, cl
        mov qword[selection], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
focus_item:
        push rbp
        mov rbp, rsp
        mov dword[selected], edi
        mov eax, dword[first]
        cmp edi, eax
        setae dl
        cmovb eax, edi
        lea ecx, [rax + 7]
        cmp edi, ecx
        setb sil
        test dl, sil
        jne midamp_LBB7_2
        lea edx, [rdi - 6]
        cmp edi, ecx
        cmovae eax, edx
        mov dword[first], eax
midamp_LBB7_2:
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        xor eax, eax
midamp_LBB8_1:
        lea ecx, [rax + 1]
        cmp ecx, edx
        jae midamp_LBB8_4
        mov cl, byte[rsi + rax]
        test cl, cl
        je midamp_LBB8_4
        mov byte[rdi + rax], cl
        inc rax
        jmp midamp_LBB8_1
midamp_LBB8_4:
        mov byte[rdi + rax], 0
        pop rbp
        ret
plan_song:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 776
        mov eax, edx
        imul rbx, rax, 24
        mov eax, dword[rsi + rbx + 16]
        mov dword[rbp - 76], ecx
        bt eax, ecx
        jae midamp_LBB9_1
        mov r15, rsi
        mov eax, dword[rsi + 1548]
        push 1
        pop rcx
        test eax, eax
        mov qword[rbp - 72], rdi
        je midamp_LBB9_4
        and qword[tempo_map], 0
        mov dword[tempo_map+8], eax
        and dword[tempo_map+12], 0
        mov eax, ecx
midamp_LBB9_14:
        mov qword[rbp - 64], rax
        and qword[rdi + 65536], 0
        add rbx, r15
        mov eax, dword[r15 + 1544]
        mov qword[rbp - 128], rax
        imul rax, rax, 2160000
        mov qword[rbp - 96], rax
        lea rdi, [rbp - 816]
        mov ecx, 128
        xor eax, eax
        rep stosd
        xorps xmm0, xmm0
        movaps dqword[rbp - 192], xmm0
        movaps dqword[rbp - 208], xmm0
        movaps dqword[rbp - 224], xmm0
        movaps dqword[rbp - 240], xmm0
        movaps dqword[rbp - 256], xmm0
        movaps dqword[rbp - 272], xmm0
        movaps dqword[rbp - 288], xmm0
        movaps dqword[rbp - 304], xmm0
        movups xmm1, dqword[rbx]
        lea rax, [rbp - 176]
        movaps dqword[rax], xmm1
        and qword[rax + 16], 0
        mov qword[rbp - 88], 0
        movups dqword[rax + 24], xmm0
        push -1
        pop rax
        xor r8d, r8d
        xor r12d, r12d
        xor r13d, r13d
        xor ebx, ebx
        xor ecx, ecx
        mov dword[rbp - 48], 0
midamp_LBB9_15:
        mov qword[rbp - 56], rax
midamp_LBB9_16:
        mov dword[rbp - 44], ecx
        mov r14d, r8d
        mov r15, r13
midamp_LBB9_17:
        lea rdi, [rbp - 176]
        lea rsi, [rbp - 112]
        call next
        test eax, eax
        je midamp_LBB9_53
        mov r13, qword[rbp - 160]
        mov rsi, r12
        mov r11, qword[rbp - 64]
midamp_LBB9_19:
        lea rdx, [tempo_map]
        lea edi, [rbx + 1]
        mov eax, ebx
        cmp edi, r11d
        jae midamp_LBB9_23
        mov ecx, edi
        shl rcx, 4
        mov r8, qword[rcx + rdx]
        cmp r8, r13
        ja midamp_LBB9_23
        mov r9, r8
        sub r9, r15
        shl rax, 4
        mov r10d, dword[rax + rdx + 8]
        mov rax, qword[rbp - 96]
        sub rax, rsi
        xor ecx, ecx
        xor edx, edx
        div r10
        cmp r9, rax
        ja midamp_LBB9_56
        imul r9, r10
        add rsi, r9
        mov r15, r8
        mov ebx, edi
        jmp midamp_LBB9_19
midamp_LBB9_23:
        mov r12, r13
        sub r12, r15
        shl rax, 4
        mov edi, dword[rax + rdx + 8]
        mov rax, qword[rbp - 96]
        sub rax, rsi
        xor ecx, ecx
        xor edx, edx
        div rdi
        cmp r12, rax
        ja midamp_LBB9_56
        imul r12, rdi
        add r12, rsi
        mov rax, r12
        xor edx, edx
        div qword[rbp - 128]
        mov r8, rax
        cmp r14d, r8d
        je midamp_LBB9_31
        mov rax, qword[rbp - 72]
        mov eax, dword[rax + 65536]
        test rax, rax
        je midamp_LBB9_29
        lea edx, [rax - 1]
        mov rsi, qword[rbp - 72]
        mov rdi, qword[rbp - 56]
        cmp dword[rsi + 8*rdx + 4], edi
        jne midamp_LBB9_28
        mov dword[rsi + 8*rdx], r8d
        jmp midamp_LBB9_30
midamp_LBB9_28:
        cmp eax, 8192
        je midamp_LBB9_56
midamp_LBB9_29:
        lea ecx, [rax + 1]
        mov rsi, qword[rbp - 72]
        mov dword[rsi + 65536], ecx
        mov dword[rsi + 8*rax], r8d
        mov rcx, qword[rbp - 56]
        mov dword[rsi + 8*rax + 4], ecx
midamp_LBB9_30:
        mov dword[rsi + 65540], r8d
        mov eax, r8d
        mov qword[rbp - 88], rax
midamp_LBB9_31:
        mov edx, dword[rbp - 112]
        mov eax, edx
        and eax, 15
        mov r14d, r8d
        mov r15, r13
        cmp eax, dword[rbp - 76]
        jne midamp_LBB9_17
        mov ecx, edx
        shr ecx, 4
        cmp ecx, 9
        sete sil
        mov eax, dword[rbp - 104]
        test eax, eax
        setne dil
        and dil, sil
        cmp dil, 1
        mov esi, dword[rbp - 44]
        jne midamp_LBB9_34
        mov eax, dword[rbp - 108]
        mov byte[rbp + rax - 304], 1
        inc esi
        mov qword[rbp - 56], rax
        mov dword[rbp + 4*rax - 816], esi
        mov ecx, esi
        jmp midamp_LBB9_16
midamp_LBB9_34:
        and edx, -32
        cmp edx, 128
        jne midamp_LBB9_38
        mov eax, dword[rbp - 108]
        mov byte[rbp + rax - 304], 0
        cmp dword[rbp - 48], 0
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        mov ecx, dword[rbp - 44]
        jne midamp_LBB9_16
        and dword[rbp + 4*rax - 816], 0
        mov dword[rbp - 48], 0
        cmp dword[rbp - 56], eax
        jne midamp_LBB9_16
        jmp midamp_LBB9_37
midamp_LBB9_38:
        mov esi, ecx
        xor esi, 11
        mov edx, dword[rbp - 108]
        mov edi, edx
        xor edi, 64
        or edi, esi
        jne midamp_LBB9_46
        xor r15d, r15d
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp eax, 64
        setae r15b
        mov ecx, dword[rbp - 44]
        jae midamp_LBB9_16
        xor eax, eax
midamp_LBB9_41:
        cmp rax, 128
        je midamp_LBB9_42
        cmp byte[rbp + rax - 304], 0
        jne midamp_LBB9_45
        and dword[rbp + 4*rax - 816], 0
midamp_LBB9_45:
        inc rax
        jmp midamp_LBB9_41
midamp_LBB9_46:
        cmp ecx, 11
        mov ecx, dword[rbp - 44]
        jne midamp_LBB9_16
        cmp edx, 123
        je midamp_LBB9_49
        cmp edx, 120
        jne midamp_LBB9_16
        jmp midamp_LBB9_49
midamp_LBB9_42:
        lea rdi, [rbp - 816]
        mov qword[rbp - 120], r8
        call latest_note
        mov r8, qword[rbp - 120]
        mov ecx, dword[rbp - 44]
        mov qword[rbp - 56], rax
        mov dword[rbp - 48], r15d
        jmp midamp_LBB9_16
midamp_LBB9_37:
        lea rdi, [rbp - 816]
        mov r15, r8
        call latest_note
        mov r8, r15
        mov ecx, dword[rbp - 44]
        jmp midamp_LBB9_15
midamp_LBB9_49:
        xor eax, eax
midamp_LBB9_50:
        cmp rax, 128
        je midamp_LBB9_51
        and dword[rbp + 4*rax - 816], 0
        mov byte[rbp + rax - 304], 0
        inc rax
        jmp midamp_LBB9_50
midamp_LBB9_51:
        push -1
        pop rax
        jmp midamp_LBB9_15
midamp_LBB9_4:
        xor eax, eax
        cmp dword[r15 + 1536], 1
        cmove edx, eax
        imul rax, rdx, 24
        and qword[tempo_map], 0
        mov qword[tempo_map+8], 500000
        movups xmm0, dqword[r15 + rax]
        lea r12, [rbp - 816]
        movaps dqword[r12], xmm0
        and qword[r12 + 16], 0
        xorps xmm0, xmm0
        movups dqword[r12 + 24], xmm0
        push 1
        pop rsi
        lea rcx, [tempo_map]
        lea r13, [rbp - 304]
midamp_LBB9_5:
        mov qword[rbp - 64], rsi
        lea r14d, [rsi - 1]
        shl r14, 4
        add r14, rcx
midamp_LBB9_6:
        mov rdi, r12
        mov rsi, r13
        call next
        test eax, eax
        je midamp_LBB9_12
        mov eax, dword[rbp - 292]
        test eax, eax
        je midamp_LBB9_6
        mov rcx, qword[rbp - 800]
        cmp qword[r14], rcx
        jne midamp_LBB9_10
        mov dword[r14 + 8], eax
        jmp midamp_LBB9_6
midamp_LBB9_10:
        cmp dword[rbp - 64], 1024
        je midamp_LBB9_1
        mov rsi, qword[rbp - 64]
        mov edx, esi
        inc esi
        shl rdx, 4
        lea rdi, [tempo_map]
        mov qword[rdx + rdi], rcx
        mov rcx, rdi
        mov dword[rdx + rdi + 8], eax
        and dword[rdx + rdi + 12], 0
        jmp midamp_LBB9_5
midamp_LBB9_12:
        cmp dword[rbp - 784], 0
        je midamp_LBB9_13
midamp_LBB9_1:
        xor ecx, ecx
midamp_LBB9_56:
        mov eax, ecx
        add rsp, 776
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
midamp_LBB9_13:
        mov rax, qword[rbp - 64]
        test eax, eax
        mov rdi, qword[rbp - 72]
        jne midamp_LBB9_14
        jmp midamp_LBB9_1
midamp_LBB9_53:
        xor ecx, ecx
        cmp dword[rbp - 144], 0
        jne midamp_LBB9_56
        cmp dword[rbp - 148], 0
        je midamp_LBB9_56
        xor ecx, ecx
        cmp dword[rbp - 88], 0
        setne cl
        jmp midamp_LBB9_56
be:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor edx, edx
        xor eax, eax
midamp_LBB10_1:
        cmp ecx, edx
        je midamp_LBB10_3
        shl eax, 8
        movzx esi, byte[rdi + rdx]
        or eax, esi
        inc rdx
        jmp midamp_LBB10_1
midamp_LBB10_3:
        pop rbp
        ret
next:
        xor eax, eax
        cmp dword[rdi + 28], 0
        je midamp_LBB11_1
        ret
midamp_LBB11_1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        cmp dword[rdi + 32], 0
        jne midamp_LBB11_31
        mov r14, rsi
        lea rsi, [rbp - 48]
        mov rdi, rbx
        call vlq
        test eax, eax
        je midamp_LBB11_24
        mov rax, qword[rbx]
        mov rcx, qword[rbx + 8]
        cmp rax, rcx
        je midamp_LBB11_24
        mov edx, dword[rbp - 48]
        add qword[rbx + 16], rdx
        movzx r12d, byte[rax]
        test r12b, r12b
        js midamp_LBB11_5
        mov r12d, dword[rbx + 24]
        jmp midamp_LBB11_7
midamp_LBB11_5:
        inc rax
        mov qword[rbx], rax
midamp_LBB11_7:
        mov dword[r14], r12d
        and dword[r14 + 12], 0
        lea edx, [r12 - 128]
        cmp edx, 111
        ja midamp_LBB11_13
        mov edx, r12d
        and edx, 224
        xor esi, esi
        cmp edx, 192
        setne sil
        inc rsi
        sub rcx, rax
        cmp rcx, rsi
        jb midamp_LBB11_24
        cmp byte[rax], 0
        js midamp_LBB11_24
        lea rcx, [rax + 1]
        mov qword[rbx], rcx
        movzx ecx, byte[rax]
        and dword[r14 + 8], 0
        mov dword[r14 + 4], ecx
        cmp edx, 192
        je midamp_LBB11_12
        lea rcx, [rax + 2]
        mov qword[rbx], rcx
        movzx eax, byte[rax + 1]
        mov dword[r14 + 8], eax
        test al, al
        js midamp_LBB11_24
midamp_LBB11_12:
        mov dword[rbx + 24], r12d
        jmp midamp_LBB11_30
midamp_LBB11_13:
        and dword[rbx + 24], 0
        lea edx, [r12 - 240]
        cmp edx, 15
        ja midamp_LBB11_24
        mov esi, 32897
        bt esi, edx
        jae midamp_LBB11_24
        xor r13d, r13d
        cmp r12d, 255
        jne midamp_LBB11_18
        cmp rax, rcx
        je midamp_LBB11_24
        lea rcx, [rax + 1]
        mov qword[rbx], rcx
        movzx r13d, byte[rax]
midamp_LBB11_18:
        lea rsi, [rbp - 44]
        mov rdi, rbx
        call vlq
        test eax, eax
        je midamp_LBB11_24
        mov r15, qword[rbx]
        mov rax, qword[rbx + 8]
        sub rax, r15
        mov ecx, dword[rbp - 44]
        cmp rax, rcx
        jae midamp_LBB11_20
midamp_LBB11_24:
        mov dword[rbx + 32], 1
        xor eax, eax
midamp_LBB11_31:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
midamp_LBB11_20:
        cmp r12d, 255
        jne midamp_LBB11_25
        cmp r13d, 81
        jne midamp_LBB11_25
        cmp ecx, 3
        jne midamp_LBB11_24
        push 3
        pop rsi
        mov rdi, r15
        mov r12, rcx
        call be
        mov rcx, r12
        mov dword[r14 + 12], eax
        test eax, eax
        je midamp_LBB11_24
        jmp midamp_LBB11_29
midamp_LBB11_25:
        cmp r12d, 255
        jne midamp_LBB11_29
        cmp r13d, 47
        jne midamp_LBB11_29
        test rcx, rcx
        jne midamp_LBB11_24
        mov dword[rbx + 28], 1
midamp_LBB11_29:
        add r15, rcx
        mov qword[rbx], r15
midamp_LBB11_30:
        push 1
        pop rax
        jmp midamp_LBB11_31
vlq:
        push rbp
        mov rbp, rsp
        xor eax, eax
        push 5
        pop rcx
        xor edx, edx
midamp_LBB12_1:
        dec ecx
        je midamp_LBB12_5
        mov r8, qword[rdi]
        cmp r8, qword[rdi + 8]
        jae midamp_LBB12_5
        lea r9, [r8 + 1]
        mov qword[rdi], r9
        movzx r8d, byte[r8]
        mov r9d, edx
        shl r9d, 7
        mov edx, r8d
        and edx, 127
        or edx, r9d
        test r8b, r8b
        js midamp_LBB12_1
        mov dword[rsi], edx
        push 1
        pop rax
midamp_LBB12_5:
        pop rbp
        ret
latest_note:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
        xor ecx, ecx
        xor edx, edx
midamp_LBB13_1:
        cmp rcx, 128
        je midamp_LBB13_2
        mov esi, dword[rdi + 4*rcx]
        cmp esi, edx
        cmova edx, esi
        cmova eax, ecx
        inc rcx
        jmp midamp_LBB13_1
midamp_LBB13_2:
        pop rbp
        ret
play_track:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call stop_playback
        cmp dword[loaded], ebx
        je midamp_LBB14_2
        mov edi, ebx
        call prepare_track
        test eax, eax
        je midamp_LBB14_3
midamp_LBB14_2:
        mov dword[state], 1
        lea rax, [midamp_L_str_6]
        mov qword[status], rax
midamp_LBB14_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
displayed_seconds:
        push rbp
        mov rbp, rsp
        cmp dword[remaining_time], 0
        je midamp_LBB15_4
        cmp dword[loaded], 0
        js midamp_LBB15_2
        mov eax, dword[plan_slot]
        imul rax, rax, 65544
        lea rcx, [plans]
        mov eax, dword[rax + rcx + 65540]
        sub eax, dword[position]
        jmp midamp_LBB15_5
midamp_LBB15_4:
        mov eax, dword[position]
midamp_LBB15_5:
        push 100
        pop rcx
        xor edx, edx
        div ecx
        jmp midamp_LBB15_6
midamp_LBB15_2:
        xor eax, eax
midamp_LBB15_6:
        pop rbp
        ret
configure_voice:
        cmp dword[loaded], 0
        js midamp_LBB16_5
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14d, edi
        mov eax, dword[file_slot]
        imul rax, rax, 1552
        lea rsi, [songs]
        cmp edi, dword[rax + rsi + 1540]
        setae cl
        cmp ebx, 16
        setae dl
        or dl, cl
        lea r15, [midamp_L_str_25]
        jne midamp_LBB16_4
        add rsi, rax
        mov eax, dword[plan_slot]
        xor rax, 1
        imul rax, rax, 65544
        lea rdi, [plans]
        add rdi, rax
        mov edx, r14d
        mov ecx, ebx
        call plan_song
        test eax, eax
        je midamp_LBB16_4
        mov r15d, dword[state]
        call stop_playback
        xor byte[plan_slot], 1
        mov dword[state], r15d
        mov dword[track], r14d
        mov dword[channel], ebx
        cmp r15d, 2
        lea rax, [midamp_L_str_26]
        lea rcx, [midamp_L_str]
        cmove rcx, rax
        cmp r15d, 1
        lea r15, [midamp_L_str_6]
        cmovne r15, rcx
midamp_LBB16_4:
        mov qword[status], r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
midamp_LBB16_5:
        ret
extend_selection:
        push rbp
        mov rbp, rsp
        test sil, 3
        je midamp_LBB17_5
        mov ecx, dword[anchor]
        cmp edi, ecx
        mov eax, ecx
        cmovb eax, edi
        cmova ecx, edi
        inc cl
        push -1
        pop rdx
        mov r8, rdx
        shl r8, cl
        mov ecx, eax
        shl rdx, cl
        xor rdx, r8
        cmp esi, 4
        jb midamp_LBB17_2
        mov rax, qword[selection]
        jmp midamp_LBB17_4
midamp_LBB17_5:
        test esi, esi
        je midamp_LBB17_8
        push 1
        pop rax
        mov ecx, edi
        shl rax, cl
        xor qword[selection], rax
        mov dword[anchor], edi
        jmp midamp_LBB17_7
midamp_LBB17_2:
        xor eax, eax
midamp_LBB17_4:
        or rax, rdx
        mov qword[selection], rax
midamp_LBB17_7:
        pop rbp
        jmp focus_item
midamp_LBB17_8:
        pop rbp
        jmp select_item
move_track:
        mov ecx, dword[count]
        test ecx, ecx
        je midamp_LBB18_9
        mov eax, dword[loaded]
        test eax, eax
        jns midamp_LBB18_3
        mov eax, dword[selected]
midamp_LBB18_3:
        lea r8d, [rax + 1]
        test edi, edi
        lea eax, [rcx + rax - 1]
        cmovne eax, r8d
        cmp ecx, 1
        je midamp_LBB18_6
        cmp dword[shuffle], 0
        je midamp_LBB18_6
        lea edi, [rcx - 1]
        imul eax, dword[random_seed], 1664525
        add eax, 1013904223
        mov dword[random_seed], eax
        shr eax, 8
        xor edx, edx
        div edi
        mov eax, edx
        add eax, r8d
midamp_LBB18_6:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor edx, edx
        div ecx
        mov ebx, edx
        test esi, esi
        jne midamp_LBB18_8
        mov edi, ebx
        call select_item
midamp_LBB18_8:
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp play_track
midamp_LBB18_9:
        ret
pause_resume:
        mov eax, dword[state]
        cmp eax, 2
        je midamp_LBB19_1
        cmp eax, 1
        jne midamp_LBB19_5
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        call measure_batch
        lea rax, [midamp_L_str_26]
        push 2
        pop rcx
        pop rbp
        jmp midamp_LBB19_4
midamp_LBB19_1:
        lea rax, [midamp_L_str_6]
        push 1
        pop rcx
midamp_LBB19_4:
        mov dword[state], ecx
        mov qword[status], rax
midamp_LBB19_5:
        ret
browse:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call midamp_picker_pid
        test rax, rax
        jne midamp_LBB20_7
        cmp ebx, 2
        jne midamp_LBB20_3
        call open_folder_dialog
        jmp midamp_LBB20_4
midamp_LBB20_3:
        call open_file_dialog
midamp_LBB20_4:
        test eax, eax
        js midamp_LBB20_5
        mov dword[picker_mode], ebx
        jmp midamp_LBB20_7
midamp_LBB20_5:
        mov dword[editing], ebx
        and dword[length], 0
        mov byte[text_input], 0
midamp_LBB20_7:
        add rsp, 8
        pop rbx
        pop rbp
        ret
rewind_song:
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        call measure_batch
        and dword[batch_end], 0
        and dword[position], 0
        pop rbp
        ret
shift_pitch:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        mov eax, dword[transpose]
        add eax, ebx
        add eax, -25
        cmp eax, -49
        jb midamp_LBB22_2
        call rewind_song
        add dword[transpose], ebx
midamp_LBB22_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
measure_batch:
        mov eax, dword[batch_end]
        cmp eax, dword[position]
        jbe midamp_LBB23_7
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        mov edx, edi
        push 13
        pop rdi
        push 83
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, dword[position]
        test rax, rax
        js midamp_LBB23_5
        mov edx, dword[batch_end]
        mov esi, edx
        sub esi, ecx
        cmp esi, eax
        jb midamp_LBB23_4
        sub edx, eax
        mov dword[position], edx
        mov ecx, edx
midamp_LBB23_4:
        test ebx, ebx
        je midamp_LBB23_6
midamp_LBB23_5:
        mov dword[batch_end], ecx
midamp_LBB23_6:
        add rsp, 8
        pop rbx
        pop rbp
midamp_LBB23_7:
        ret
save_playlist:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, dword[count]
        mov r15, qword[serialized]
        mov rbx, qword[playlist]
        xor r12d, r12d
midamp_LBB24_1:
        sub r14, 1
        jb midamp_LBB24_2
        mov edi, r12d
        add rdi, r15
        mov rsi, rbx
        mov edx, 4096
        call copy
        lea ecx, [rax + r12]
        add r12d, eax
        inc r12d
        mov byte[r15 + rcx], 10
        add rbx, 4096
        jmp midamp_LBB24_1
midamp_LBB24_2:
        lea rdx, [playlist_file]
        xor ebx, ebx
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js midamp_LBB24_9
        mov r13d, 32768
        push 7
        pop r15
midamp_LBB24_4:
        mov r14d, ebx
        mov ebx, r12d
        sub ebx, r14d
        jbe midamp_LBB24_6
        cmp ebx, r13d
        cmovae ebx, r13d
        mov edx, r14d
        add rdx, qword[serialized]
        push 11
        pop rdi
        mov rsi, r15
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        add ebx, r14d
        test rax, rax
        jns midamp_LBB24_4
midamp_LBB24_6:
        cmp r12d, r14d
        jne midamp_LBB24_8
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jns midamp_LBB24_10
midamp_LBB24_8:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
midamp_LBB24_9:
        lea rax, [midamp_L_str_27]
        mov qword[status], rax
midamp_LBB24_10:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
midamp_L_str:
        db 83,116,111,112,112,101,100,0
midamp_L_str_1:
        db 82,101,97,100,121,0
        align 16
playlist_file:
        db 47,83,69,84,84,73,78,71,83,47,77,73,68,65,77,80,46,76,83,84,0
midamp_L_str_2:
        db 67,97,110,110,111,116,32,114,101,97,100,32,116,104,105,115,32,77,73,68,73,32,102,105,108,101,46,0
midamp_L_str_3:
        db 84,104,101,32,77,73,68,73,32,102,105,108,101,32,99,111,110,116,97,105,110,115,32,110,111,32,110,111,116,101,115,46,0
midamp_L_str_4:
        db 77,73,68,73,32,116,105,109,105,110,103,32,101,120,99,101,101,100,115,32,116,104,101,32,112,108,97,121,98,97,99,107,32,108,105,109,105,116,115,46,0
midamp_L_str_5:
        db 65,100,100,32,97,32,77,73,68,73,32,102,105,108,101,32,119,105,116,104,32,70,51,32,111,114,32,70,52,46,0
midamp_L_str_6:
        db 80,108,97,121,105,110,103,0
        align 4
paint.buttons.rel:
        dd midamp_L_str_7-paint.buttons.rel
        dd midamp_L_str_8-paint.buttons.rel
        dd midamp_L_str_9-paint.buttons.rel
        dd midamp_L_str_10-paint.buttons.rel
        dd midamp_L_str_11-paint.buttons.rel
midamp_L_str_7:
        db 80,114,101,118,0
midamp_L_str_8:
        db 80,108,97,121,0
midamp_L_str_9:
        db 80,97,117,115,101,0
midamp_L_str_10:
        db 83,116,111,112,0
midamp_L_str_11:
        db 78,101,120,116,0
midamp_L_str_12:
        db 77,117,116,101,0
midamp_L__const_paint_time_text:
        db 45,48,48,58,48,48,0
        align 16
midamp_L__const_paint_stats:
        db 84,114,107,32,48,48,32,32,67,104,32,48,48,32,32,84,111,110,101,32,43,48,48,0
midamp_L_str_13:
        db 84,121,112,101,32,102,111,108,100,101,114,32,112,97,116,104,44,32,69,110,116,101,114,32,116,111,32,97,100,100,44,32,69,115,99,32,116,111,32,99,97,110,99,101,108,46,0
midamp_L_str_14:
        db 84,121,112,101,32,112,97,116,104,44,32,69,110,116,101,114,32,116,111,32,97,100,100,44,32,69,115,99,32,116,111,32,99,97,110,99,101,108,46,0
midamp_L_str_15:
        db 65,100,100,32,70,51,0
midamp_L_str_16:
        db 80,97,116,104,32,70,52,0
midamp_L_str_17:
        db 65,100,100,32,68,105,114,32,70,53,0
midamp_L_str_18:
        db 82,101,112,101,97,116,0
midamp_L_str_19:
        db 83,104,117,102,102,108,101,0
midamp_L_str_20:
        db 68,101,108,32,114,101,109,111,118,101,32,32,32,91,32,93,32,115,101,108,101,99,116,32,118,111,105,99,101,32,32,32,72,111,109,101,47,69,110,100,32,116,111,110,101,0
midamp_L_str_21:
        db 78,111,32,112,108,97,121,97,98,108,101,32,110,111,116,101,115,32,111,110,32,116,104,97,116,32,116,114,97,99,107,46,0
midamp_L_str_22:
        db 84,121,112,101,32,116,114,97,99,107,32,110,117,109,98,101,114,32,40,48,45,57,41,46,0
midamp_L_str_23:
        db 84,121,112,101,32,99,104,97,110,110,101,108,32,110,117,109,98,101,114,32,40,48,45,57,41,46,0
midamp_L_str_24:
        db 68,101,102,97,117,108,116,32,118,111,105,99,101,32,115,101,108,101,99,116,101,100,46,0
midamp_L_str_25:
        db 78,111,32,112,108,97,121,97,98,108,101,32,110,111,116,101,115,32,105,110,32,116,104,97,116,32,116,114,97,99,107,32,97,110,100,32,99,104,97,110,110,101,108,46,0
midamp_L_str_26:
        db 80,97,117,115,101,100,0
midamp_L_str_27:
        db 80,108,97,121,108,105,115,116,32,99,111,117,108,100,32,110,111,116,32,98,101,32,115,97,118,101,100,46,0
midamp_L_str_28:
        db 70,111,108,100,101,114,32,112,97,116,104,32,105,115,32,116,111,111,32,108,111,110,103,46,0
midamp_L_str_29:
        db 80,108,97,121,108,105,115,116,32,105,115,32,102,117,108,108,46,0
midamp_L_str_30:
        db 67,97,110,110,111,116,32,111,112,101,110,32,116,104,105,115,32,102,111,108,100,101,114,46,0
midamp_L_str_31:
        db 67,97,110,110,111,116,32,114,101,97,100,32,116,104,105,115,32,102,111,108,100,101,114,46,0
midamp_L_str_32:
        db 78,111,32,77,73,68,73,32,102,105,108,101,115,32,116,111,32,97,100,100,46,0
midamp_L_str_33:
        db 70,111,108,100,101,114,32,114,101,97,100,32,115,116,111,112,112,101,100,46,32,65,100,100,101,100,32,102,105,108,101,115,32,107,101,112,116,46,0
midamp_L_str_34:
        db 70,111,108,100,101,114,32,97,100,100,101,100,46,0
midamp_L_str_35:
        db 80,97,116,104,32,105,115,32,105,110,118,97,108,105,100,32,111,114,32,112,108,97,121,108,105,115,116,32,105,115,32,102,117,108,108,46,0
midamp_L_str_36:
        db 70,105,108,101,32,97,100,100,101,100,46,0
midamp_L_str_37:
        db 70,105,110,105,115,104,101,100,0
        align 16
pitch_divisor.octave:
        dw 18242
        dw 17218
        dw 16252
        dw 15340
        dw 14479
        dw 13666
        dw 12899
        dw 12175
        dw 11492
        dw 10847
        dw 10238
        dw 9664
virtual at midamp_bss
        align 4
loaded:
        rb 4
        align 4
click_row:
        rb 4
        align 4
state:
        rb 4
        align 8
status:
        rb 8
        align 8
playlist:
        rb 8
        align 8
serialized:
        rb 8
        align 4
selected:
        rb 4
        align 4
auto_exit:
        rb 1
        align 4
dirty:
        rb 1
        align 4
exiting:
        rb 1
        align 4
picker_mode:
        rb 4
        align 4
count:
        rb 4
        align 4
anchor:
        rb 4
        align 8
selection:
        rb 8
        align 4
first:
        rb 4
        align 4
file_slot:
        rb 4
        align 4
plan_slot:
        rb 4
        align 16
files:
        rb 1048576
        align 16
songs:
        rb 3104
        align 16
plans:
        rb 131088
        align 4
track:
        rb 4
        align 4
channel:
        rb 4
        align 4
batch_end:
        rb 4
        align 4
position:
        rb 4
        align 16
tempo_map:
        rb 16384
        align 4
muted:
        rb 4
        align 4
shown_second:
        rb 4
        align 4
remaining_time:
        rb 4
        align 4
transpose:
        rb 4
        align 4
editing:
        rb 4
        align 4
length:
        rb 4
        align 16
text_input:
        rb 4096
        align 4
loop_song:
        rb 4
        align 4
shuffle:
        rb 4
        align 4
choice:
        rb 4
        align 4
random_seed:
        rb 4
        align 4
click_point:
        rb 4
        align 4
click_tick:
        rb 4
midamp_bss_end = $
end virtual
