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
        lea rax, [midamp_L_str]
        mov qword[status], rax
        lea rdi, [playlist_file]
        lea r14, [serialized]
        mov edx, 5120
        mov rsi, r14
        call load_bounded
        test rax, rax
        jle midamp_LBB0_16
        mov byte[rax + r14], 0
        mov al, byte[serialized]
midamp_LBB0_2:
        test al, al
        je midamp_LBB0_15
        cmp dword[count], 39
        ja midamp_LBB0_15
        lea r15, [r14 + 1]
midamp_LBB0_5:
        test al, al
        je midamp_LBB0_10
        movzx eax, al
        cmp eax, 10
        je midamp_LBB0_9
        cmp eax, 13
        je midamp_LBB0_9
        mov al, byte[r15]
        inc r15
        jmp midamp_LBB0_5
midamp_LBB0_9:
        mov byte[r15 - 1], 0
        jmp midamp_LBB0_11
midamp_LBB0_10:
        dec r15
midamp_LBB0_11:
        mov rdi, r14
        call add_path
        mov r14, r15
midamp_LBB0_12:
        movzx eax, byte[r14]
        cmp eax, 13
        je midamp_LBB0_14
        cmp eax, 10
        jne midamp_LBB0_2
midamp_LBB0_14:
        inc r14
        jmp midamp_LBB0_12
midamp_LBB0_15:
        and dword[selected], 0
        and dword[first], 0
midamp_LBB0_16:
        mov al, byte[rbx]
        test al, al
        je midamp_LBB0_21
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
        je midamp_LBB0_21
        cmp r14b, 112
        je midamp_LBB0_20
        movzx eax, r14b
        cmp eax, 104
        jne midamp_LBB0_21
midamp_LBB0_20:
        xor eax, eax
        cmp r14b, 104
        sete al
        mov dword[auto_exit], eax
        call play
midamp_LBB0_21:
        mov byte[dirty], 1
        push 8
        pop r13
        push 23
        pop r12
        lea r14, [rbp - 208]
midamp_LBB0_22:
        cmp byte[exiting], 0
        jne midamp_LBB0_203
        cmp byte[dirty], 1
        jne midamp_LBB0_44
        xor edi, edi
        xor esi, esi
        mov edx, 440
        mov ecx, 300
        mov r8d, 1582386
        call midamp_box
        mov r15d, r13d
        xor ebx, ebx
midamp_LBB0_25:
        cmp rbx, 20
        je midamp_LBB0_27
        mov edi, r15d
        mov esi, r13d
        push 66
        pop rdx
        mov ecx, r12d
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
        jmp midamp_LBB0_25
midamp_LBB0_27:
        cmp dword[muted], 0
        mov r8d, 3561074
        mov eax, 2505548
        cmove r8d, eax
        mov edi, 360
        mov esi, r13d
        push 72
        pop rdx
        mov ecx, r12d
        call midamp_box
        mov edi, 370
        push 12
        pop rsi
        mov edx, 15330802
        lea rcx, [midamp_L_str_11]
        call midamp_text
        mov edi, r13d
        push 38
        pop rsi
        mov edx, 424
        push 6
        pop rcx
        mov r8d, 2505548
        call midamp_box
        cmp dword[loaded], 0
        js midamp_LBB0_31
        mov eax, dword[plan_slot]
        imul rax, rax, 65544
        lea rcx, [plans]
        mov ecx, dword[rax + rcx + 65540]
        test rcx, rcx
        je midamp_LBB0_31
        mov eax, dword[position]
        imul rax, rax, 424
        xor edx, edx
        div rcx
        test eax, eax
        je midamp_LBB0_31
        mov edi, r13d
        push 38
        pop rsi
        mov edx, eax
        push 6
        pop rcx
        mov r8d, 11397364
        call midamp_box
midamp_LBB0_31:
        mov rcx, qword[status]
        mov edi, r13d
        push 51
        pop rsi
        mov edx, 11397364
        call midamp_text
        movaps xmm0, dqword[midamp_L__const_paint_stats]
        movaps dqword[rbp - 96], xmm0
        movups xmm0, dqword[midamp_L__const_paint_stats+15]
        movups dqword[rbp - 81], xmm0
        mov esi, dword[position]
        mov eax, esi
        xor edx, edx
        push 100
        pop rdi
        div edi
        mov ecx, eax
        mov eax, esi
        xor edx, edx
        mov esi, 6000
        div esi
        xor edx, edx
        div edi
        movzx eax, dl
        mov sil, 10
        div sil
        movzx edx, ah
        or al, 48
        mov byte[rbp - 96], al
        or dl, 48
        mov byte[rbp - 95], dl
        mov eax, ecx
        xor edx, edx
        push 60
        pop rdi
        div edi
        movzx eax, dl
        div sil
        or al, 48
        mov byte[rbp - 93], al
        mov eax, ecx
        xor edx, edx
        push 10
        pop rsi
        div esi
        or dl, 48
        mov byte[rbp - 92], dl
        mov eax, dword[track]
        xor edx, edx
        div esi
        add al, 48
        mov byte[rbp - 85], al
        or dl, 48
        mov byte[rbp - 84], dl
        mov eax, dword[channel]
        xor edx, edx
        div esi
        add al, 48
        mov byte[rbp - 78], al
        or dl, 48
        mov byte[rbp - 77], dl
        mov ecx, dword[transpose]
        mov eax, ecx
        neg eax
        cmovs eax, ecx
        shr ecx, 31
        add cl, cl
        add cl, 43
        mov byte[rbp - 69], cl
        xor edx, edx
        div esi
        add al, 48
        mov byte[rbp - 68], al
        or dl, 48
        mov byte[rbp - 67], dl
        mov edi, r13d
        push 73
        pop rsi
        mov edx, 15330802
        lea rcx, [rbp - 96]
        call midamp_text
        mov eax, dword[first]
        mov rcx, rax
        shl rcx, 7
        lea rdx, [playlist]
        lea rbx, [rcx + rdx]
        inc rbx
        mov r12, rax
midamp_LBB0_32:
        mov ecx, dword[count]
        cmp r12, rcx
        jae midamp_LBB0_40
        lea ecx, [rax + 7]
        cmp r12, rcx
        jae midamp_LBB0_40
        mov ecx, r12d
        sub ecx, eax
        imul r15d, ecx, 21
        lea esi, [r15 + 96]
        mov eax, dword[selected]
        cmp r12, rax
        mov r8d, 2505548
        mov eax, 3561074
        cmove r8d, eax
        mov edi, r13d
        mov edx, 424
        push 19
        pop rcx
        call midamp_box
        mov rsi, r12
        shl rsi, 7
        lea rax, [playlist]
        add rsi, rax
        mov rax, rbx
midamp_LBB0_35:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je midamp_LBB0_37
        test ecx, ecx
        jne midamp_LBB0_38
        jmp midamp_LBB0_39
midamp_LBB0_37:
        mov rsi, rax
midamp_LBB0_38:
        inc rax
        jmp midamp_LBB0_35
midamp_LBB0_39:
        mov rdi, r14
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
        mov rcx, r14
        call midamp_text
        inc r12
        mov eax, dword[first]
        sub rbx, -128
        jmp midamp_LBB0_32
midamp_LBB0_40:
        cmp byte[editing], 0
        je midamp_LBB0_42
        mov edi, r13d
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
        lea rcx, [midamp_L_str_12]
        push 23
        pop r12
        jmp midamp_LBB0_43
midamp_LBB0_42:
        mov edi, r13d
        mov esi, 250
        push 92
        pop rbx
        mov edx, ebx
        push 23
        pop r12
        mov ecx, r12d
        mov r8d, 2505548
        call midamp_box
        push 106
        pop rdi
        mov esi, 250
        mov edx, ebx
        mov ecx, r12d
        mov r8d, 2505548
        call midamp_box
        cmp dword[loop_song], 0
        mov r8d, 3561074
        mov ebx, 2505548
        cmove r8d, ebx
        mov edi, 204
        mov esi, 250
        push 100
        pop rdx
        mov ecx, r12d
        call midamp_box
        cmp dword[shuffle], 0
        mov r8d, 3561074
        cmove r8d, ebx
        mov edi, 310
        mov esi, 250
        push 122
        pop rdx
        mov ecx, r12d
        call midamp_box
        push 14
        pop rdi
        mov esi, 253
        mov edx, 15330802
        lea rcx, [midamp_L_str_13]
        call midamp_text
        push 112
        pop rdi
        mov esi, 253
        mov edx, 15330802
        lea rcx, [midamp_L_str_14]
        call midamp_text
        mov edi, 210
        mov esi, 253
        mov edx, 15330802
        lea rcx, [midamp_L_str_15]
        call midamp_text
        mov edi, 316
        mov esi, 253
        mov edx, 15330802
        lea rcx, [midamp_L_str_16]
        call midamp_text
        lea rcx, [midamp_L_str_17]
midamp_LBB0_43:
        mov edi, r13d
        mov esi, 281
        mov edx, 11397364
        call midamp_text
        mov edi, 440
        mov esi, 300
        call present
        mov byte[dirty], 0
midamp_LBB0_44:
        call midamp_picker_pending
        mov r15d, eax
        xor edx, edx
        xor esi, esi
        test eax, eax
        sete dl
        setne sil
        shl esi, 6
        or rsi, 19
        neg rdx
        or rdx, 10
        cmp dword[state], 1
        push 1
        pop rax
        cmove rdx, rax
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        test bl, 16
        jne midamp_LBB0_203
        mov dword[rbp - 44], r15d
        test bl, 1
        je midamp_LBB0_80
        call key_event
        mov r15d, eax
        cmp eax, 256
        setb al
        test r15w, r15w
        sets cl
        or cl, al
        jne midamp_LBB0_80
        mov eax, r15d
        shr eax, 8
        movzx r8d, r15b
        mov byte[dirty], 1
        cmp byte[editing], 1
        jne midamp_LBB0_52
        cmp eax, 28
        je midamp_LBB0_72
        cmp eax, 1
        je midamp_LBB0_74
        cmp eax, 14
        sete cl
        mov edx, dword[length]
        mov eax, edx
        test edx, edx
        setne dl
        and dl, cl
        cmp dl, 1
        jne midamp_LBB0_133
        dec eax
        mov dword[length], eax
        lea rcx, [text_input]
        mov byte[rax + rcx], 0
        jmp midamp_LBB0_80
midamp_LBB0_52:
        mov ecx, dword[choice]
        test ecx, ecx
        setne dl
        lea esi, [r8 - 48]
        cmp esi, 10
        setb dil
        and dil, dl
        cmp dil, 1
        jne midamp_LBB0_58
        cmp ecx, 1
        jne midamp_LBB0_75
        cmp dword[loaded], 0
        js midamp_LBB0_75
        mov eax, dword[file_slot]
        imul rax, rax, 1552
        lea rcx, [songs]
        cmp esi, dword[rax + rcx + 1540]
        jae midamp_LBB0_78
        lea rcx, [songs]
        add rax, rcx
        mov ecx, esi
        imul rcx, rcx, 24
        mov eax, dword[rax + rcx + 16]
        test eax, eax
        je midamp_LBB0_78
        mov ecx, eax
        and ecx, -513
        cmove ecx, eax
        bsf eax, ecx
        mov edi, esi
        mov esi, eax
        jmp midamp_LBB0_77
midamp_LBB0_58:
        and dword[choice], 0
        cmp eax, 339
        je midamp_LBB0_172
        cmp eax, 14
        je midamp_LBB0_151
        cmp eax, 28
        je midamp_LBB0_146
        cmp eax, 57
        je midamp_LBB0_178
        cmp eax, 61
        je midamp_LBB0_152
        cmp eax, 62
        je midamp_LBB0_179
        cmp eax, 327
        je midamp_LBB0_155
        cmp eax, 328
        je midamp_LBB0_175
        cmp eax, 331
        je midamp_LBB0_164
        cmp eax, 333
        je midamp_LBB0_147
        cmp eax, 335
        je midamp_LBB0_154
        cmp eax, 336
        je midamp_LBB0_153
        cmp eax, 1
        jne midamp_LBB0_157
        mov byte[exiting], 1
        jmp midamp_LBB0_80
midamp_LBB0_72:
        cmp dword[length], 0
        je midamp_LBB0_74
        lea rdi, [text_input]
        call add_and_save
midamp_LBB0_74:
        mov byte[editing], 0
        jmp midamp_LBB0_80
midamp_LBB0_75:
        cmp ecx, 2
        jne midamp_LBB0_78
        mov edi, dword[track]
midamp_LBB0_77:
        call configure_voice
        jmp midamp_LBB0_79
midamp_LBB0_78:
        lea rax, [midamp_L_str_18]
        mov qword[status], rax
midamp_LBB0_79:
        and dword[choice], 0
midamp_LBB0_80:
        test bl, 2
        mov ebx, dword[rbp - 44]
        je midamp_LBB0_82
        call click_event
        movzx ecx, ax
        lea edx, [rcx - 432]
        cmp edx, -424
        setb dl
        or dl, byte[editing]
        test dl, 1
        je midamp_LBB0_95
midamp_LBB0_82:
        test ebx, ebx
        je midamp_LBB0_85
        call midamp_picker
        test rax, rax
        je midamp_LBB0_85
        mov rdi, rax
        call add_and_save
        mov byte[dirty], 1
midamp_LBB0_85:
        cmp dword[state], 1
        jne midamp_LBB0_22
        xor edi, edi
        call measure_batch
        mov edi, dword[position]
        mov eax, edi
        xor edx, edx
        push 100
        pop rcx
        div ecx
        cmp eax, dword[elapsed_second]
        je midamp_LBB0_88
        mov dword[elapsed_second], eax
        mov byte[dirty], 1
midamp_LBB0_88:
        cmp edi, dword[batch_end]
        jb midamp_LBB0_22
        mov eax, dword[plan_slot]
        imul rax, rax, 65544
        lea rcx, [plans]
        cmp edi, dword[rax + rcx + 65540]
        jae midamp_LBB0_103
        add rax, rcx
        mov r10d, dword[rax + 65536]
        xor ecx, ecx
        mov edx, r10d
midamp_LBB0_91:
        mov esi, edx
        sub esi, ecx
        jbe midamp_LBB0_105
        shr esi, 1
        lea r8d, [rsi + rcx]
        cmp dword[rax + 8*r8], edi
        ja midamp_LBB0_94
        add ecx, esi
        inc ecx
        jmp midamp_LBB0_91
midamp_LBB0_94:
        mov edx, r8d
        jmp midamp_LBB0_91
midamp_LBB0_95:
        mov byte[dirty], 1
        lea edx, [rax - 524288]
        cmp edx, 1507327
        ja midamp_LBB0_117
        add eax, -8
        xor edx, edx
        mov cx, 70
        div cx
        cmp ax, 4
        je midamp_LBB0_132
        movzx eax, ax
        cmp eax, 1
        je midamp_LBB0_128
        cmp eax, 2
        je midamp_LBB0_130
        cmp eax, 3
        je midamp_LBB0_129
        test eax, eax
        jne midamp_LBB0_131
        xor edi, edi
        jmp midamp_LBB0_102
midamp_LBB0_103:
        cmp dword[auto_exit], 0
        je midamp_LBB0_126
        mov byte[exiting], 1
        jmp midamp_LBB0_143
midamp_LBB0_105:
        lea r8d, [rdi + 40]
        mov edx, dword[muted]
        mov dword[rbp - 44], edx
        mov edx, dword[transpose]
        mov dword[rbp - 56], edx
        mov r11d, ecx
        lea r15, [rax + 8*r11]
        add r15, 4
        lea rbx, [rbp - 206]
        xor esi, esi
midamp_LBB0_106:
        mov r12d, edi
        lea rax, [r11 + rsi]
        cmp rax, r10
        jae midamp_LBB0_120
        cmp r12d, r8d
        jae midamp_LBB0_120
        cmp rsi, 32
        jae midamp_LBB0_120
        mov edi, dword[r15 + 8*rsi - 4]
        mov ecx, dword[r15 + 8*rsi]
        cmp edi, r8d
        cmovae edi, r8d
        xor edx, edx
        test ecx, ecx
        js midamp_LBB0_116
        cmp dword[rbp - 44], 0
        jne midamp_LBB0_116
        mov r9d, r13d
        mov r13, r14
        add ecx, dword[rbp - 56]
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
        lea r14, [pitch_divisor.octave]
        movzx edx, word[r14 + 2*rdx]
        cmp ecx, 36
        jl midamp_LBB0_113
        add al, -3
        mov ecx, eax
        shr edx, cl
        jmp midamp_LBB0_115
midamp_LBB0_113:
        mov cl, 3
        sub cl, al
        shl edx, cl
        mov eax, 65535
        cmp edx, eax
        jb midamp_LBB0_115
        mov edx, 65535
midamp_LBB0_115:
        mov r14, r13
        mov r13d, r9d
midamp_LBB0_116:
        mov eax, edi
        sub eax, r12d
        mov byte[rbx - 2], al
        mov byte[rbx - 1], dl
        mov byte[rbx], dh
        inc rsi
        add rbx, 3
        jmp midamp_LBB0_106
midamp_LBB0_117:
        lea edx, [rax - 6291456]
        cmp edx, 9633791
        ja midamp_LBB0_123
        shr eax, 16
        add eax, -96
        xor edx, edx
        push 21
        pop rcx
        div ecx
        add eax, dword[first]
        cmp eax, dword[count]
        jae midamp_LBB0_82
        mov edi, eax
        call select_item
        jmp midamp_LBB0_82
midamp_LBB0_120:
        mov rdi, r14
        call midamp_speaker
        test rax, rax
        jne midamp_LBB0_122
        mov dword[batch_end], r12d
midamp_LBB0_122:
        push 23
        pop r12
        jmp midamp_LBB0_22
midamp_LBB0_123:
        add eax, -16384000
        cmp eax, 1507327
        ja midamp_LBB0_82
        cmp ecx, 99
        ja midamp_LBB0_140
        call browse
        jmp midamp_LBB0_82
midamp_LBB0_126:
        cmp dword[loop_song], 0
        je midamp_LBB0_136
        and dword[batch_end], 0
        and dword[position], 0
        jmp midamp_LBB0_143
midamp_LBB0_128:
        call play
        jmp midamp_LBB0_82
midamp_LBB0_129:
        call stop_playback
        lea rax, [midamp_L_str]
        mov qword[status], rax
        jmp midamp_LBB0_82
midamp_LBB0_130:
        call pause_resume
        jmp midamp_LBB0_82
midamp_LBB0_131:
        push 1
        pop rdi
        call measure_batch
        xor eax, eax
        cmp dword[muted], 0
        sete al
        mov dword[muted], eax
        jmp midamp_LBB0_82
midamp_LBB0_132:
        push 1
        pop rdi
midamp_LBB0_102:
        call move_track
        jmp midamp_LBB0_82
midamp_LBB0_133:
        add r8d, -32
        cmp r8d, 94
        ja midamp_LBB0_80
        lea ecx, [rax + 1]
        cmp ecx, 127
        ja midamp_LBB0_80
        mov dword[length], ecx
        lea rdx, [text_input]
        mov byte[rax + rdx], r15b
        mov eax, ecx
        mov byte[rax + rdx], 0
        jmp midamp_LBB0_80
midamp_LBB0_136:
        mov eax, dword[count]
        cmp eax, 2
        jb midamp_LBB0_142
        cmp dword[shuffle], 0
        jne midamp_LBB0_139
        mov ecx, dword[loaded]
        inc ecx
        cmp ecx, eax
        jae midamp_LBB0_142
midamp_LBB0_139:
        push 1
        pop rdi
        call move_track
        jmp midamp_LBB0_143
midamp_LBB0_140:
        cmp ecx, 197
        ja midamp_LBB0_144
        mov byte[editing], 1
        and dword[length], 0
        mov byte[text_input], 0
        jmp midamp_LBB0_82
midamp_LBB0_142:
        and dword[state], 0
        lea rax, [midamp_L_str_27]
        mov qword[status], rax
midamp_LBB0_143:
        mov byte[dirty], 1
        jmp midamp_LBB0_22
midamp_LBB0_144:
        xor eax, eax
        cmp ecx, 303
        ja midamp_LBB0_180
        cmp dword[loop_song], 0
        sete al
        mov dword[loop_song], eax
        jmp midamp_LBB0_82
midamp_LBB0_146:
        call play
        jmp midamp_LBB0_80
midamp_LBB0_147:
        cmp dword[loaded], 0
        js midamp_LBB0_80
        mov eax, dword[file_slot]
        imul rax, rax, 1552
        lea rcx, [songs]
        add rax, rcx
        mov edi, dword[track]
        imul rcx, rdi, 24
        mov eax, dword[rcx + rax + 16]
        mov esi, dword[channel]
midamp_LBB0_149:
        inc esi
        and esi, 15
        bt eax, esi
        jae midamp_LBB0_149
        jmp midamp_LBB0_171
midamp_LBB0_151:
        call rewind_song
        jmp midamp_LBB0_80
midamp_LBB0_152:
        call browse
        jmp midamp_LBB0_80
midamp_LBB0_153:
        mov edi, dword[selected]
        inc edi
        cmp edi, dword[count]
        jae midamp_LBB0_80
        jmp midamp_LBB0_177
midamp_LBB0_154:
        push -1
        jmp midamp_LBB0_156
midamp_LBB0_155:
        push 1
midamp_LBB0_156:
        pop rdi
        call shift_pitch
        jmp midamp_LBB0_80
midamp_LBB0_157:
        mov eax, r15d
        or al, 32
        cmp al, 98
        mov qword[rbp - 56], r8
        je midamp_LBB0_195
        movzx eax, al
        cmp eax, 99
        je midamp_LBB0_194
        cmp eax, 109
        je midamp_LBB0_191
        cmp eax, 118
        je midamp_LBB0_193
        cmp eax, 120
        je midamp_LBB0_192
        cmp eax, 122
        jne midamp_LBB0_197
        xor edi, edi
        jmp midamp_LBB0_196
midamp_LBB0_164:
        cmp dword[loaded], 0
        js midamp_LBB0_80
        mov eax, dword[file_slot]
        imul rax, rax, 1552
        lea rsi, [songs]
        lea rcx, [rsi + rax]
        mov edx, dword[track]
        mov esi, dword[rax + rsi + 1540]
        lea edi, [rsi - 1]
        push -1
        pop r8
midamp_LBB0_166:
        inc r8d
        cmp esi, r8d
        je midamp_LBB0_80
        add edx, edi
        mov eax, edx
        cdq
        idiv esi
        movsxd rax, edx
        imul rax, rax, 24
        mov eax, dword[rcx + rax + 16]
        test eax, eax
        je midamp_LBB0_166
        mov esi, dword[channel]
        bt eax, esi
        jb midamp_LBB0_170
        mov ecx, eax
        and ecx, -513
        cmove ecx, eax
        bsf esi, ecx
midamp_LBB0_170:
        mov edi, edx
midamp_LBB0_171:
        call configure_voice
        jmp midamp_LBB0_80
midamp_LBB0_172:
        mov edi, dword[count]
        test edi, edi
        je midamp_LBB0_80
        mov eax, dword[loaded]
        mov ecx, dword[selected]
        cmp eax, ecx
        jne midamp_LBB0_181
        call stop_playback
        or dword[loaded], -1
        lea rax, [midamp_L_str]
        mov qword[status], rax
        mov ecx, dword[selected]
        mov edi, dword[count]
        jmp midamp_LBB0_183
midamp_LBB0_175:
        mov edi, dword[selected]
        test edi, edi
        je midamp_LBB0_80
        dec edi
midamp_LBB0_177:
        call select_item
        jmp midamp_LBB0_80
midamp_LBB0_178:
        call pause_resume
        jmp midamp_LBB0_80
midamp_LBB0_179:
        mov byte[editing], 1
        and dword[length], 0
        mov byte[text_input], 0
        jmp midamp_LBB0_80
midamp_LBB0_180:
        cmp dword[shuffle], 0
        sete al
        mov dword[shuffle], eax
        jmp midamp_LBB0_82
midamp_LBB0_181:
        jle midamp_LBB0_183
        dec eax
        mov dword[loaded], eax
midamp_LBB0_183:
        lea r15d, [rcx + 1]
        shl r15, 7
        lea rax, [playlist]
        add r15, rax
        mov qword[rbp - 104], rcx
        mov eax, ecx
        mov qword[rbp - 56], rdi
midamp_LBB0_184:
        lea r12d, [rax + 1]
        cmp r12d, edi
        jae midamp_LBB0_186
        mov edi, eax
        shl rdi, 7
        lea rax, [playlist]
        add rdi, rax
        mov rsi, r15
        mov edx, 128
        call copy
        mov rdi, qword[rbp - 56]
        sub r15, -128
        mov eax, r12d
        jmp midamp_LBB0_184
midamp_LBB0_186:
        lea eax, [rdi - 1]
        mov dword[count], eax
        add edi, -2
        cmp edi, dword[rbp - 104]
        jae midamp_LBB0_188
        call select_item
        push 23
        pop r12
        jmp midamp_LBB0_190
midamp_LBB0_188:
        test eax, eax
        push 23
        pop r12
        jne midamp_LBB0_190
        and dword[first], 0
        and dword[selected], 0
midamp_LBB0_190:
        call save_playlist
        jmp midamp_LBB0_80
midamp_LBB0_191:
        push 1
        pop rdi
        call measure_batch
        xor eax, eax
        cmp dword[muted], 0
        sete al
        mov dword[muted], eax
        jmp midamp_LBB0_197
midamp_LBB0_192:
        call play
        jmp midamp_LBB0_197
midamp_LBB0_193:
        call stop_playback
        lea rax, [midamp_L_str]
        mov qword[status], rax
        jmp midamp_LBB0_197
midamp_LBB0_194:
        call pause_resume
        jmp midamp_LBB0_197
midamp_LBB0_195:
        push 1
        pop rdi
midamp_LBB0_196:
        call move_track
midamp_LBB0_197:
        cmp r15b, 93
        je midamp_LBB0_199
        movzx eax, r15b
        cmp eax, 91
        jne midamp_LBB0_200
midamp_LBB0_199:
        xor eax, eax
        cmp dword[rbp - 56], 91
        lea rcx, [midamp_L_str_20]
        lea rdx, [midamp_L_str_19]
        cmove rcx, rdx
        setne al
        inc eax
        mov dword[choice], eax
        mov qword[status], rcx
        jmp midamp_LBB0_80
midamp_LBB0_200:
        cmp dword[rbp - 56], 92
        sete al
        mov r15d, dword[loaded]
        test r15d, r15d
        setns cl
        and cl, al
        cmp cl, 1
        jne midamp_LBB0_80
        call stop_playback
        mov edi, r15d
        call prepare_track
        test eax, eax
        je midamp_LBB0_80
        lea rax, [midamp_L_str_21]
        mov qword[status], rax
        jmp midamp_LBB0_80
midamp_LBB0_203:
        call stop_playback
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
add_path:
        mov rsi, rdi
        xor eax, eax
        mov edx, 9217
        xor ecx, ecx
midamp_LBB1_1:
        cmp rcx, 128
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
        test ecx, 2147483519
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
        mov rax, rbx
        shl rax, 7
        lea rdi, [playlist]
        add rdi, rax
        mov edx, 128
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
play:
        push rbp
        mov rbp, rsp
        cmp dword[count], 0
        je midamp_LBB2_1
        call stop_playback
        mov edi, dword[selected]
        cmp dword[loaded], edi
        je midamp_LBB2_4
        call prepare_track
        test eax, eax
        je midamp_LBB2_6
midamp_LBB2_4:
        mov dword[state], 1
        lea rax, [midamp_L_str_2]
        jmp midamp_LBB2_5
midamp_LBB2_1:
        lea rax, [midamp_L_str_1]
midamp_LBB2_5:
        mov qword[status], rax
midamp_LBB2_6:
        pop rbp
        ret
add_and_save:
        push rbp
        mov rbp, rsp
        call add_path
        test eax, eax
        je midamp_LBB3_1
        lea rax, [midamp_L_str_26]
        mov qword[status], rax
        pop rbp
        jmp save_playlist
midamp_LBB3_1:
        lea rax, [midamp_L_str_25]
        mov qword[status], rax
        pop rbp
        ret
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
copy:
        push rbp
        mov rbp, rsp
        mov eax, edx
        mov edx, edx
        dec eax
        dec rdx
        xor ecx, ecx
midamp_LBB5_1:
        cmp edx, ecx
        je midamp_LBB5_2
        mov r8b, byte[rsi + rcx]
        test r8b, r8b
        je midamp_LBB5_5
        mov byte[rdi + rcx], r8b
        inc rcx
        jmp midamp_LBB5_1
midamp_LBB5_2:
        mov ecx, eax
        jmp midamp_LBB5_6
midamp_LBB5_5:
        mov eax, ecx
midamp_LBB5_6:
        mov byte[rdi + rcx], 0
        pop rbp
        ret
select_item:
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
        jne midamp_LBB6_2
        lea edx, [rdi - 6]
        cmp edi, ecx
        cmovae eax, edx
        mov dword[first], eax
midamp_LBB6_2:
        pop rbp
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
        mov ecx, dword[file_slot]
        xor rcx, 1
        mov eax, dword[plan_slot]
        mov qword[rbp - 80], rax
        mov dword[rbp - 60], edi
        mov eax, edi
        shl rax, 7
        lea rdi, [playlist]
        add rdi, rax
        mov qword[rbp - 88], rcx
        mov rax, rcx
        shl rax, 19
        lea r13, [files]
        add r13, rax
        mov edx, 524288
        mov rsi, r13
        call load_bounded
        test rax, rax
        jle midamp_LBB7_26
        mov r15, rax
        cmp r15d, 14
        jb midamp_LBB7_26
        push 4
        pop rsi
        mov rdi, r13
        call be
        cmp eax, 1297377380
        jne midamp_LBB7_26
        lea rdi, [r13 + 4]
        push 4
        pop rsi
        call be
        cmp eax, 6
        jb midamp_LBB7_26
        lea ecx, [r15 - 8]
        cmp eax, ecx
        ja midamp_LBB7_26
        imul rdx, qword[rbp - 88], 1552
        lea rcx, [songs]
        mov qword[rbp - 96], rdx
        lea rbx, [rcx + rdx]
        lea rdi, [r13 + 8]
        push 2
        pop r12
        mov dword[rbp - 44], eax
        mov esi, r12d
        call be
        mov r14d, eax
        mov dword[rbx + 1536], eax
        lea rdi, [r13 + 10]
        mov esi, r12d
        call be
        mov r12d, eax
        mov dword[rbx + 1540], eax
        lea rdi, [r13 + 12]
        push 2
        pop rsi
        call be
        mov esi, dword[rbp - 44]
        mov qword[rbp - 72], rbx
        mov dword[rbx + 1544], eax
        cmp r14d, 3
        setae cl
        mov qword[rbp - 56], r12
        lea edx, [r12 - 65]
        cmp edx, -64
        setb dl
        or dl, cl
        jne midamp_LBB7_26
        test r14d, r14d
        sete cl
        cmp dword[rbp - 56], 1
        setne dl
        and dl, cl
        add eax, -32768
        cmp eax, -32767
        setb al
        or al, dl
        je midamp_LBB7_7
midamp_LBB7_26:
        lea rax, [midamp_L_str_3]
midamp_LBB7_27:
        mov qword[status], rax
        xor eax, eax
midamp_LBB7_33:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
midamp_LBB7_7:
        xor qword[rbp - 80], 1
        mov eax, esi
        lea r12, [rax + r13]
        add r12, 8
        mov ebx, r15d
        add rbx, r13
        mov dword[rbp - 44], 0
        lea r13, [rbp - 168]
        lea r15, [rbp - 128]
        mov qword[rbp - 112], rbx
midamp_LBB7_8:
        mov eax, dword[rbp - 44]
        cmp eax, dword[rbp - 56]
        jae midamp_LBB7_21
        mov rax, rbx
        sub rax, r12
        cmp rax, 8
        jl midamp_LBB7_21
        mov rdi, r12
        push 4
        pop rsi
        call be
        mov r14d, eax
        lea rdi, [r12 + 4]
        push 4
        pop rsi
        call be
        add r12, 8
        mov rcx, rbx
        sub rcx, r12
        mov ebx, eax
        cmp rcx, rbx
        jb midamp_LBB7_26
        cmp r14d, 1297379947
        jne midamp_LBB7_20
        mov eax, dword[rbp - 44]
        imul rax, rax, 24
        lea rcx, [r12 + rbx]
        mov rdx, qword[rbp - 72]
        mov qword[rdx + rax], r12
        mov qword[rdx + rax + 8], rcx
        and qword[rdx + rax + 16], 0
        mov qword[rbp - 168], r12
        mov qword[rbp - 160], rcx
        and qword[rbp - 152], 0
        add rax, rdx
        mov qword[rbp - 104], rax
        xorps xmm0, xmm0
        movups dqword[rbp - 144], xmm0
        xor r14d, r14d
midamp_LBB7_13:
        mov rdi, r13
        mov rsi, r15
        call next
        test eax, eax
        je midamp_LBB7_17
        mov eax, dword[rbp - 128]
        mov ecx, eax
        and ecx, -16
        cmp ecx, 144
        jne midamp_LBB7_13
        cmp dword[rbp - 120], 0
        je midamp_LBB7_13
        and al, 15
        bts r14d, eax
        mov rax, qword[rbp - 104]
        mov dword[rax + 16], r14d
        jmp midamp_LBB7_13
midamp_LBB7_17:
        cmp dword[rbp - 136], 0
        jne midamp_LBB7_26
        cmp dword[rbp - 140], 0
        je midamp_LBB7_26
        inc dword[rbp - 44]
midamp_LBB7_20:
        add r12, rbx
        mov rbx, qword[rbp - 112]
        jmp midamp_LBB7_8
midamp_LBB7_21:
        mov eax, dword[rbp - 44]
        cmp eax, dword[rbp - 56]
        jne midamp_LBB7_26
        mov ecx, dword[rbp - 56]
        mov rax, qword[rbp - 96]
        lea rdx, [songs]
        add rax, rdx
        add rax, 16
        xor r15d, r15d
        mov rbx, qword[rbp - 80]
midamp_LBB7_23:
        cmp rcx, r15
        je midamp_LBB7_29
        cmp dword[rax], 0
        jne midamp_LBB7_28
        inc r15
        add rax, 24
        jmp midamp_LBB7_23
midamp_LBB7_28:
        cmp ecx, r15d
        jne midamp_LBB7_30
midamp_LBB7_29:
        lea rax, [midamp_L_str_4]
        jmp midamp_LBB7_27
midamp_LBB7_30:
        mov eax, dword[rax]
        mov ecx, eax
        and ecx, -513
        cmove ecx, eax
        bsf r14d, ecx
        imul rax, rbx, 65544
        lea rdi, [plans]
        add rdi, rax
        mov rsi, qword[rbp - 72]
        mov edx, r15d
        mov ecx, r14d
        call plan_song
        test eax, eax
        je midamp_LBB7_31
        mov rax, qword[rbp - 88]
        mov dword[file_slot], eax
        mov dword[plan_slot], ebx
        mov eax, dword[rbp - 60]
        mov dword[loaded], eax
        mov dword[track], r15d
        mov dword[channel], r14d
        and dword[batch_end], 0
        and dword[position], 0
        push 1
        pop rax
        jmp midamp_LBB7_33
midamp_LBB7_31:
        lea rax, [midamp_L_str_5]
        jmp midamp_LBB7_27
plan_song:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 776
        mov dword[rbp - 60], ecx
        mov r12d, edx
        mov r15, rsi
        mov qword[rbp - 72], rdi
        xor eax, eax
        cmp dword[rsi + 1536], 1
        cmovne eax, edx
        imul rax, rax, 24
        and qword[tempo_map], 0
        mov qword[tempo_map+8], 500000
        movups xmm0, dqword[rsi + rax]
        lea r13, [rbp - 816]
        movaps dqword[r13], xmm0
        and qword[r13 + 16], 0
        xorps xmm0, xmm0
        movups dqword[r13 + 24], xmm0
        push 1
        pop rsi
        lea rax, [tempo_map]
        lea rbx, [rbp - 304]
midamp_LBB8_1:
        mov qword[rbp - 80], rsi
        lea r14d, [rsi - 1]
        shl r14, 4
        add r14, rax
midamp_LBB8_2:
        mov rdi, r13
        mov rsi, rbx
        call next
        test eax, eax
        je midamp_LBB8_8
        mov eax, dword[rbp - 292]
        test eax, eax
        je midamp_LBB8_2
        mov rcx, qword[rbp - 800]
        cmp qword[r14], rcx
        jne midamp_LBB8_6
        mov dword[r14 + 8], eax
        jmp midamp_LBB8_2
midamp_LBB8_6:
        mov rsi, qword[rbp - 80]
        cmp esi, 1024
        je midamp_LBB8_9
        mov edx, esi
        inc esi
        shl rdx, 4
        lea rdi, [tempo_map]
        mov qword[rdx + rdi], rcx
        mov dword[rdx + rdi + 8], eax
        and dword[rdx + rdi + 12], 0
        mov rax, rdi
        jmp midamp_LBB8_1
midamp_LBB8_8:
        cmp dword[rbp - 784], 0
        mov rax, qword[rbp - 80]
        je midamp_LBB8_10
midamp_LBB8_9:
        xor ecx, ecx
midamp_LBB8_54:
        mov eax, ecx
        add rsp, 776
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
midamp_LBB8_10:
        xor ecx, ecx
        test eax, eax
        je midamp_LBB8_54
        mov eax, r12d
        imul rdx, rax, 24
        mov eax, dword[r15 + rdx + 16]
        mov esi, dword[rbp - 60]
        bt eax, esi
        jae midamp_LBB8_54
        add rdx, r15
        mov rax, qword[rbp - 72]
        and qword[rax + 65536], 0
        mov eax, dword[r15 + 1544]
        imul rcx, rax, 10000
        mov qword[rbp - 128], rcx
        mov rcx, 21600000000
        imul rcx, rax
        mov qword[rbp - 96], rcx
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
        movups xmm1, dqword[rdx]
        lea rax, [rbp - 176]
        movaps dqword[rax], xmm1
        and qword[rax + 16], 0
        mov qword[rbp - 88], 0
        movups dqword[rax + 24], xmm0
        push -1
        pop rax
        xor r8d, r8d
        xor ebx, ebx
        xor r12d, r12d
        xor r13d, r13d
        xor ecx, ecx
        mov dword[rbp - 48], 0
midamp_LBB8_13:
        mov qword[rbp - 56], rax
midamp_LBB8_14:
        mov dword[rbp - 44], ecx
        mov r14d, r8d
        mov r15, r12
midamp_LBB8_15:
        lea rdi, [rbp - 176]
        lea rsi, [rbp - 112]
        call next
        test eax, eax
        je midamp_LBB8_51
        mov r12, qword[rbp - 160]
        mov rsi, rbx
        mov r11, qword[rbp - 80]
midamp_LBB8_17:
        lea edi, [r13 + 1]
        mov eax, r13d
        cmp edi, r11d
        lea rdx, [tempo_map]
        jae midamp_LBB8_21
        mov ecx, edi
        shl rcx, 4
        mov r8, qword[rcx + rdx]
        cmp r8, r12
        ja midamp_LBB8_21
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
        ja midamp_LBB8_54
        imul r9, r10
        add rsi, r9
        mov r15, r8
        mov r13d, edi
        jmp midamp_LBB8_17
midamp_LBB8_21:
        mov rbx, r12
        sub rbx, r15
        shl rax, 4
        mov edi, dword[rax + rdx + 8]
        mov rax, qword[rbp - 96]
        sub rax, rsi
        xor ecx, ecx
        xor edx, edx
        div rdi
        cmp rbx, rax
        ja midamp_LBB8_54
        imul rbx, rdi
        add rbx, rsi
        mov rax, rbx
        xor edx, edx
        div qword[rbp - 128]
        mov r8, rax
        cmp r14d, r8d
        je midamp_LBB8_29
        mov rax, qword[rbp - 72]
        mov eax, dword[rax + 65536]
        test rax, rax
        je midamp_LBB8_27
        lea edx, [rax - 1]
        mov rsi, qword[rbp - 72]
        mov rdi, qword[rbp - 56]
        cmp dword[rsi + 8*rdx + 4], edi
        jne midamp_LBB8_26
        mov dword[rsi + 8*rdx], r8d
        jmp midamp_LBB8_28
midamp_LBB8_26:
        cmp eax, 8192
        je midamp_LBB8_54
midamp_LBB8_27:
        lea ecx, [rax + 1]
        mov rsi, qword[rbp - 72]
        mov dword[rsi + 65536], ecx
        mov dword[rsi + 8*rax], r8d
        mov rcx, qword[rbp - 56]
        mov dword[rsi + 8*rax + 4], ecx
midamp_LBB8_28:
        mov dword[rsi + 65540], r8d
        mov eax, r8d
        mov qword[rbp - 88], rax
midamp_LBB8_29:
        mov edx, dword[rbp - 112]
        mov eax, edx
        and eax, 15
        mov r14d, r8d
        mov r15, r12
        cmp eax, dword[rbp - 60]
        jne midamp_LBB8_15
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
        jne midamp_LBB8_32
        mov eax, dword[rbp - 108]
        mov byte[rbp + rax - 304], 1
        inc esi
        mov qword[rbp - 56], rax
        mov dword[rbp + 4*rax - 816], esi
        mov ecx, esi
        jmp midamp_LBB8_14
midamp_LBB8_32:
        and edx, -32
        cmp edx, 128
        jne midamp_LBB8_36
        mov eax, dword[rbp - 108]
        mov byte[rbp + rax - 304], 0
        cmp dword[rbp - 48], 0
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        mov ecx, dword[rbp - 44]
        jne midamp_LBB8_14
        and dword[rbp + 4*rax - 816], 0
        mov dword[rbp - 48], 0
        cmp dword[rbp - 56], eax
        jne midamp_LBB8_14
        jmp midamp_LBB8_35
midamp_LBB8_36:
        mov esi, ecx
        xor esi, 11
        mov edx, dword[rbp - 108]
        mov edi, edx
        xor edi, 64
        or edi, esi
        jne midamp_LBB8_44
        xor r15d, r15d
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp eax, 64
        setae r15b
        mov ecx, dword[rbp - 44]
        jae midamp_LBB8_14
        xor eax, eax
midamp_LBB8_39:
        cmp rax, 128
        je midamp_LBB8_40
        cmp byte[rbp + rax - 304], 0
        jne midamp_LBB8_43
        and dword[rbp + 4*rax - 816], 0
midamp_LBB8_43:
        inc rax
        jmp midamp_LBB8_39
midamp_LBB8_44:
        cmp ecx, 11
        mov ecx, dword[rbp - 44]
        jne midamp_LBB8_14
        cmp edx, 123
        je midamp_LBB8_47
        cmp edx, 120
        jne midamp_LBB8_14
        jmp midamp_LBB8_47
midamp_LBB8_40:
        lea rdi, [rbp - 816]
        mov qword[rbp - 120], r8
        call latest_note
        mov r8, qword[rbp - 120]
        mov ecx, dword[rbp - 44]
        mov qword[rbp - 56], rax
        mov dword[rbp - 48], r15d
        jmp midamp_LBB8_14
midamp_LBB8_35:
        lea rdi, [rbp - 816]
        mov r15, r8
        call latest_note
        mov r8, r15
        mov ecx, dword[rbp - 44]
        jmp midamp_LBB8_13
midamp_LBB8_47:
        xor eax, eax
midamp_LBB8_48:
        cmp rax, 128
        je midamp_LBB8_49
        and dword[rbp + 4*rax - 816], 0
        mov byte[rbp + rax - 304], 0
        inc rax
        jmp midamp_LBB8_48
midamp_LBB8_49:
        push -1
        pop rax
        jmp midamp_LBB8_13
midamp_LBB8_51:
        xor ecx, ecx
        cmp dword[rbp - 144], 0
        jne midamp_LBB8_54
        cmp dword[rbp - 148], 0
        je midamp_LBB8_54
        xor ecx, ecx
        cmp dword[rbp - 88], 0
        setne cl
        jmp midamp_LBB8_54
be:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor edx, edx
        xor eax, eax
midamp_LBB9_1:
        cmp ecx, edx
        je midamp_LBB9_3
        shl eax, 8
        movzx esi, byte[rdi + rdx]
        or eax, esi
        inc rdx
        jmp midamp_LBB9_1
midamp_LBB9_3:
        pop rbp
        ret
next:
        xor eax, eax
        cmp dword[rdi + 28], 0
        je midamp_LBB10_1
        ret
midamp_LBB10_1:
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
        jne midamp_LBB10_31
        mov r14, rsi
        lea rsi, [rbp - 48]
        mov rdi, rbx
        call vlq
        test eax, eax
        je midamp_LBB10_24
        mov rax, qword[rbx]
        mov rcx, qword[rbx + 8]
        cmp rax, rcx
        je midamp_LBB10_24
        mov edx, dword[rbp - 48]
        add qword[rbx + 16], rdx
        movzx r12d, byte[rax]
        test r12b, r12b
        js midamp_LBB10_5
        mov r12d, dword[rbx + 24]
        jmp midamp_LBB10_7
midamp_LBB10_5:
        inc rax
        mov qword[rbx], rax
midamp_LBB10_7:
        mov dword[r14], r12d
        and dword[r14 + 12], 0
        lea edx, [r12 - 128]
        cmp edx, 111
        ja midamp_LBB10_13
        mov edx, r12d
        and edx, 224
        xor esi, esi
        cmp edx, 192
        setne sil
        inc rsi
        sub rcx, rax
        cmp rcx, rsi
        jb midamp_LBB10_24
        cmp byte[rax], 0
        js midamp_LBB10_24
        lea rcx, [rax + 1]
        mov qword[rbx], rcx
        movzx ecx, byte[rax]
        and dword[r14 + 8], 0
        mov dword[r14 + 4], ecx
        cmp edx, 192
        je midamp_LBB10_12
        lea rcx, [rax + 2]
        mov qword[rbx], rcx
        movzx eax, byte[rax + 1]
        mov dword[r14 + 8], eax
        test al, al
        js midamp_LBB10_24
midamp_LBB10_12:
        mov dword[rbx + 24], r12d
        jmp midamp_LBB10_30
midamp_LBB10_13:
        and dword[rbx + 24], 0
        lea edx, [r12 - 240]
        cmp edx, 15
        ja midamp_LBB10_24
        mov esi, 32897
        bt esi, edx
        jae midamp_LBB10_24
        xor r13d, r13d
        cmp r12d, 255
        jne midamp_LBB10_18
        cmp rax, rcx
        je midamp_LBB10_24
        lea rcx, [rax + 1]
        mov qword[rbx], rcx
        movzx r13d, byte[rax]
midamp_LBB10_18:
        lea rsi, [rbp - 44]
        mov rdi, rbx
        call vlq
        test eax, eax
        je midamp_LBB10_24
        mov r15, qword[rbx]
        mov rax, qword[rbx + 8]
        sub rax, r15
        mov ecx, dword[rbp - 44]
        cmp rax, rcx
        jae midamp_LBB10_20
midamp_LBB10_24:
        mov dword[rbx + 32], 1
        xor eax, eax
midamp_LBB10_31:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
midamp_LBB10_20:
        cmp r12d, 255
        jne midamp_LBB10_25
        cmp r13d, 81
        jne midamp_LBB10_25
        cmp ecx, 3
        jne midamp_LBB10_24
        push 3
        pop rsi
        mov rdi, r15
        mov r12, rcx
        call be
        mov rcx, r12
        mov dword[r14 + 12], eax
        test eax, eax
        je midamp_LBB10_24
        jmp midamp_LBB10_29
midamp_LBB10_25:
        cmp r12d, 255
        jne midamp_LBB10_29
        cmp r13d, 47
        jne midamp_LBB10_29
        test rcx, rcx
        jne midamp_LBB10_24
        mov dword[rbx + 28], 1
midamp_LBB10_29:
        add r15, rcx
        mov qword[rbx], r15
midamp_LBB10_30:
        push 1
        pop rax
        jmp midamp_LBB10_31
vlq:
        push rbp
        mov rbp, rsp
        xor eax, eax
        push 5
        pop rcx
        xor edx, edx
midamp_LBB11_1:
        dec ecx
        je midamp_LBB11_5
        mov r8, qword[rdi]
        cmp r8, qword[rdi + 8]
        jae midamp_LBB11_5
        lea r9, [r8 + 1]
        mov qword[rdi], r9
        movzx r8d, byte[r8]
        mov r9d, edx
        shl r9d, 7
        mov edx, r8d
        and edx, 127
        or edx, r9d
        test r8b, r8b
        js midamp_LBB11_1
        mov dword[rsi], edx
        push 1
        pop rax
midamp_LBB11_5:
        pop rbp
        ret
latest_note:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
        xor ecx, ecx
        xor edx, edx
midamp_LBB12_1:
        cmp rcx, 128
        je midamp_LBB12_2
        mov esi, dword[rdi + 4*rcx]
        cmp esi, edx
        cmova edx, esi
        cmova eax, ecx
        inc rcx
        jmp midamp_LBB12_1
midamp_LBB12_2:
        pop rbp
        ret
configure_voice:
        cmp dword[loaded], 0
        js midamp_LBB13_5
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
        lea r15, [midamp_L_str_22]
        jne midamp_LBB13_4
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
        je midamp_LBB13_4
        mov r15d, dword[state]
        call stop_playback
        xor byte[plan_slot], 1
        mov dword[state], r15d
        mov dword[track], r14d
        mov dword[channel], ebx
        cmp r15d, 2
        lea rax, [midamp_L_str_23]
        lea rcx, [midamp_L_str]
        cmove rcx, rax
        cmp r15d, 1
        lea r15, [midamp_L_str_2]
        cmovne r15, rcx
midamp_LBB13_4:
        mov qword[status], r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
midamp_LBB13_5:
        ret
pause_resume:
        mov eax, dword[state]
        cmp eax, 2
        je midamp_LBB14_1
        cmp eax, 1
        jne midamp_LBB14_5
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        call measure_batch
        lea rax, [midamp_L_str_23]
        push 2
        pop rcx
        pop rbp
        jmp midamp_LBB14_4
midamp_LBB14_1:
        lea rax, [midamp_L_str_2]
        push 1
        pop rcx
midamp_LBB14_4:
        mov dword[state], ecx
        mov qword[status], rax
midamp_LBB14_5:
        ret
browse:
        push rbp
        mov rbp, rsp
        call open_file_dialog
        test eax, eax
        jns midamp_LBB15_2
        mov byte[editing], 1
        and dword[length], 0
        mov byte[text_input], 0
midamp_LBB15_2:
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
        jb midamp_LBB17_2
        call rewind_song
        add dword[transpose], ebx
midamp_LBB17_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
move_track:
        mov ecx, dword[count]
        test ecx, ecx
        je midamp_LBB18_7
        mov eax, dword[loaded]
        test eax, eax
        jns midamp_LBB18_3
        mov eax, dword[selected]
midamp_LBB18_3:
        lea esi, [rax + 1]
        test edi, edi
        lea eax, [rcx + rax - 1]
        cmovne eax, esi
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
        add eax, esi
midamp_LBB18_6:
        push rbp
        mov rbp, rsp
        xor edx, edx
        div ecx
        mov edi, edx
        call select_item
        pop rbp
        jmp play
midamp_LBB18_7:
        ret
measure_batch:
        mov eax, dword[batch_end]
        cmp eax, dword[position]
        jbe midamp_LBB19_7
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
        js midamp_LBB19_5
        mov edx, dword[batch_end]
        mov esi, edx
        sub esi, ecx
        cmp esi, eax
        jb midamp_LBB19_4
        sub edx, eax
        mov dword[position], edx
        mov ecx, edx
midamp_LBB19_4:
        test ebx, ebx
        je midamp_LBB19_6
midamp_LBB19_5:
        mov dword[batch_end], ecx
midamp_LBB19_6:
        add rsp, 8
        pop rbx
        pop rbp
midamp_LBB19_7:
        ret
save_playlist:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15d, dword[count]
        xor eax, eax
        lea rbx, [playlist]
        lea r12, [serialized]
midamp_LBB20_1:
        mov r14d, eax
        sub r15, 1
        jb midamp_LBB20_2
        lea rdi, [r12 + r14]
        mov rsi, rbx
        mov edx, 128
        call copy
        lea ecx, [r14 + rax]
        add eax, r14d
        inc eax
        mov byte[rcx + r12], 10
        sub rbx, -128
        jmp midamp_LBB20_1
midamp_LBB20_2:
        lea rdx, [playlist_file]
        lea rcx, [serialized]
        push 11
        pop rdi
        xor esi, esi
        mov r8, r14
        call native_call
        test rax, rax
        jns midamp_LBB20_4
        lea rax, [midamp_L_str_24]
        mov qword[status], rax
midamp_LBB20_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
midamp_L_str:
        db 83,116,111,112,112,101,100,0
        align 16
playlist_file:
        db 47,83,69,84,84,73,78,71,83,47,77,73,68,65,77,80,46,76,83,84,0
midamp_L_str_1:
        db 65,100,100,32,97,32,77,73,68,73,32,102,105,108,101,32,119,105,116,104,32,70,51,32,111,114,32,70,52,46,0
midamp_L_str_2:
        db 80,108,97,121,105,110,103,0
midamp_L_str_3:
        db 67,97,110,110,111,116,32,114,101,97,100,32,116,104,105,115,32,77,73,68,73,32,102,105,108,101,46,0
midamp_L_str_4:
        db 84,104,101,32,77,73,68,73,32,102,105,108,101,32,99,111,110,116,97,105,110,115,32,110,111,32,110,111,116,101,115,46,0
midamp_L_str_5:
        db 77,73,68,73,32,116,105,109,105,110,103,32,101,120,99,101,101,100,115,32,116,104,101,32,112,108,97,121,98,97,99,107,32,108,105,109,105,116,115,46,0
        align 4
paint.buttons.rel:
        dd midamp_L_str_6-paint.buttons.rel
        dd midamp_L_str_7-paint.buttons.rel
        dd midamp_L_str_8-paint.buttons.rel
        dd midamp_L_str_9-paint.buttons.rel
        dd midamp_L_str_10-paint.buttons.rel
midamp_L_str_6:
        db 80,114,101,118,0
midamp_L_str_7:
        db 80,108,97,121,0
midamp_L_str_8:
        db 80,97,117,115,101,0
midamp_L_str_9:
        db 83,116,111,112,0
midamp_L_str_10:
        db 78,101,120,116,0
midamp_L_str_11:
        db 77,117,116,101,0
        align 16
midamp_L__const_paint_stats:
        db 48,48,58,48,48,32,32,84,114,107,32,48,48,32,32,67,104,32,48,48,32,32,84,111,110,101,32,43,48,48,0
midamp_L_str_12:
        db 84,121,112,101,32,112,97,116,104,44,32,69,110,116,101,114,32,116,111,32,97,100,100,44,32,69,115,99,32,116,111,32,99,97,110,99,101,108,46,0
midamp_L_str_13:
        db 65,100,100,32,70,51,0
midamp_L_str_14:
        db 80,97,116,104,32,70,52,0
midamp_L_str_15:
        db 82,101,112,101,97,116,0
midamp_L_str_16:
        db 83,104,117,102,102,108,101,0
midamp_L_str_17:
        db 68,101,108,32,114,101,109,111,118,101,32,32,32,91,32,93,32,115,101,108,101,99,116,32,118,111,105,99,101,32,32,32,72,111,109,101,47,69,110,100,32,116,111,110,101,0
midamp_L_str_18:
        db 78,111,32,112,108,97,121,97,98,108,101,32,110,111,116,101,115,32,111,110,32,116,104,97,116,32,116,114,97,99,107,46,0
midamp_L_str_19:
        db 84,121,112,101,32,116,114,97,99,107,32,110,117,109,98,101,114,32,40,48,45,57,41,46,0
midamp_L_str_20:
        db 84,121,112,101,32,99,104,97,110,110,101,108,32,110,117,109,98,101,114,32,40,48,45,57,41,46,0
midamp_L_str_21:
        db 68,101,102,97,117,108,116,32,118,111,105,99,101,32,115,101,108,101,99,116,101,100,46,0
midamp_L_str_22:
        db 78,111,32,112,108,97,121,97,98,108,101,32,110,111,116,101,115,32,105,110,32,116,104,97,116,32,116,114,97,99,107,32,97,110,100,32,99,104,97,110,110,101,108,46,0
midamp_L_str_23:
        db 80,97,117,115,101,100,0
midamp_L_str_24:
        db 80,108,97,121,108,105,115,116,32,99,111,117,108,100,32,110,111,116,32,98,101,32,115,97,118,101,100,46,0
midamp_L_str_25:
        db 80,97,116,104,32,105,115,32,105,110,118,97,108,105,100,32,111,114,32,112,108,97,121,108,105,115,116,32,105,115,32,102,117,108,108,46,0
midamp_L_str_26:
        db 70,105,108,101,32,97,100,100,101,100,46,0
midamp_L_str_27:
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
state:
        rb 4
        align 8
status:
        rb 8
        align 4
auto_exit:
        rb 4
        align 4
dirty:
        rb 1
        align 4
exiting:
        rb 1
        align 16
serialized:
        rb 5121
        align 4
count:
        rb 4
        align 4
selected:
        rb 4
        align 4
first:
        rb 4
        align 16
playlist:
        rb 5120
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
transpose:
        rb 4
        align 4
editing:
        rb 1
        align 4
length:
        rb 4
        align 16
text_input:
        rb 128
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
elapsed_second:
        rb 4
midamp_bss_end = $
end virtual
