; Generated native x86-64 assembly.
synergy_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea rdi, [syn_L_str]
        lea r12, [ini]
        mov edx, 4096
        mov rsi, r12
        call load_bounded
        xor r13d, r13d
        test rax, rax
        cmovle rax, r13
        mov byte[rax + r12], 0
        lea rsi, [syn_L_str_3]
        xor edi, edi
        call set_field
        lea rsi, [syn_L_str_4]
        push 1
        pop rdi
        call set_field
        lea rsi, [syn_L_str_5]
        push 2
        pop rdi
        call set_field
syn_LBB0_1:
        mov al, byte[r12]
        test al, al
        je syn_LBB0_30
        lea rbx, [r12 + 1]
syn_LBB0_3:
        test al, al
        je syn_LBB0_8
        movzx eax, al
        cmp eax, 10
        je syn_LBB0_7
        cmp eax, 13
        je syn_LBB0_7
        mov al, byte[rbx]
        inc rbx
        jmp syn_LBB0_3
syn_LBB0_7:
        mov byte[rbx - 1], 0
        jmp syn_LBB0_9
syn_LBB0_8:
        dec rbx
syn_LBB0_9:
        mov rdi, r12
        call trim
        mov r14, rax
        movzx eax, byte[rax]
        mov r12, rbx
        test eax, eax
        je syn_LBB0_1
        mov r12, rbx
        cmp eax, 35
        je syn_LBB0_1
        mov r12, rbx
        cmp eax, 59
        je syn_LBB0_1
        cmp eax, 91
        jne syn_LBB0_16
        mov rdi, r14
        lea rsi, [syn_L_str_6]
        call same
        mov r12, rbx
        push 1
        pop rcx
        mov r13d, ecx
        test eax, eax
        jne syn_LBB0_1
        mov rdi, r14
        lea rsi, [syn_L_str_7]
        call same
        mov r13d, eax
        add r13d, r13d
syn_LBB0_15:
        mov r12, rbx
        jmp syn_LBB0_1
syn_LBB0_16:
        mov r12, r14
syn_LBB0_17:
        inc r12
        movzx eax, al
        test al, al
        je syn_LBB0_15
        cmp eax, 61
        je syn_LBB0_20
        mov al, byte[r12]
        jmp syn_LBB0_17
syn_LBB0_20:
        mov byte[r12 - 1], 0
        mov rdi, r14
        call trim
        mov r15, rax
        mov rdi, r12
        call trim
        mov r14, rax
        cmp r13d, 2
        je syn_LBB0_26
        mov r12, rbx
        cmp r13d, 1
        jne syn_LBB0_1
        mov rdi, r15
        lea rsi, [syn_L_str_8]
        call same
        test eax, eax
        je syn_LBB0_24
        xor edi, edi
        mov rsi, r14
        call set_field
syn_LBB0_24:
        mov rdi, r15
        lea rsi, [syn_L_str_9]
        call same
        mov r12, rbx
        push 1
        pop rcx
        mov r13d, ecx
        test eax, eax
        je syn_LBB0_1
        push 1
        jmp syn_LBB0_28
syn_LBB0_26:
        mov rdi, r15
        lea rsi, [syn_L_str_10]
        call same
        mov r12, rbx
        push 2
        pop rcx
        mov r13d, ecx
        test eax, eax
        je syn_LBB0_1
        push 2
syn_LBB0_28:
        pop r15
        mov edi, r15d
        mov rsi, r14
        call set_field
        mov r12, rbx
        mov r13d, r15d
        jmp syn_LBB0_1
syn_LBB0_30:
        and dword[selected], 0
        lea rdi, [fields]
        call length
        mov dword[caret], eax
        lea rax, [syn_L_str_1]
        push 20
        pop r13
syn_LBB0_31:
        mov qword[status], rax
        mov byte[dirty], 1
syn_LBB0_32:
        xor edi, edi
        xor esi, esi
        mov edx, 608
        mov ecx, 300
        mov r8d, 1582386
        call box
        mov edi, r13d
        push 16
        pop rsi
        mov edx, 11397364
        lea rcx, [syn_L_str_11]
        call draw_text
        lea rbx, [fields]
        push -36
        pop r15
        xor r12d, r12d
syn_LBB0_33:
        cmp r15, 72
        je syn_LBB0_38
        test r15, r15
        lea rcx, [syn_L_str_14]
        lea rax, [syn_L_str_13]
        cmove rcx, rax
        cmp r15, -36
        lea rax, [syn_L_str_12]
        cmove rcx, rax
        lea r14d, [r15 + 95]
        mov edi, r13d
        mov esi, r14d
        mov edx, 15330802
        call draw_text
        lea esi, [r15 + 89]
        mov edi, 132
        mov edx, 456
        push 28
        pop rcx
        mov r8d, 2505548
        call box
        mov edi, 138
        mov esi, r14d
        mov edx, 15330802
        mov rcx, rbx
        call draw_text
        cmp dword[phase], 0
        jne syn_LBB0_37
        mov eax, dword[selected]
        cmp r12, rax
        jne syn_LBB0_37
        mov eax, dword[caret]
        lea edi, [8*rax + 138]
        lea esi, [r15 + 94]
        push 1
        pop rdx
        push 18
        pop rcx
        mov r8d, 11397364
        call box
syn_LBB0_37:
        inc r12
        add r15, 36
        add rbx, 56
        jmp syn_LBB0_33
syn_LBB0_38:
        mov edi, r13d
        mov esi, 171
        mov edx, 16765838
        lea rcx, [syn_L_str_15]
        call draw_text
        mov edi, r13d
        mov esi, 193
        mov edx, 15330802
        lea rcx, [syn_L_str_16]
        call draw_text
        mov rcx, qword[status]
        mov edi, r13d
        mov esi, 218
        mov edx, 11397364
        call draw_text
        cmp dword[phase], 0
        lea rcx, [syn_L_str_18]
        lea rax, [syn_L_str_17]
        cmove rcx, rax
        mov edi, r13d
        mov esi, 257
        mov edx, 15330802
        call draw_text
        cmp dword[phase], 0
        mov r8d, 9783086
        mov eax, 2387303
        cmove r8d, eax
        lea rbx, [syn_L_str_20]
        lea rax, [syn_L_str_19]
        cmove rbx, rax
        mov edi, 384
        mov esi, 248
        mov edx, 204
        push 34
        pop rcx
        call box
        mov edi, 404
        mov esi, 257
        mov edx, 16777215
        mov rcx, rbx
        call draw_text
        call present_canvas
        mov byte[dirty], 0
syn_LBB0_39:
        xor eax, eax
        cmp dword[phase], 1
        setae al
        lea rdx, [rax + rax - 1]
        push 15
        pop rdi
        push 3
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js syn_LBB0_202
        mov r12, rax
        call clock_ticks
        mov r14, rax
        test r12b, 1
        je syn_LBB0_56
        call key_event
        mov r15d, eax
        and eax, 32768
        or eax, dword[phase]
        jne syn_LBB0_56
        mov qword[rbp - 56], r14
        mov r14d, r13d
        mov r13d, r15d
        shr r13d, 8
        mov ebx, r13d
        mov eax, 255
        and ebx, eax
        cmp ebx, 1
        je syn_LBB0_203
        mov ecx, dword[selected]
        mov qword[rbp - 48], rcx
        imul rcx, rcx, 56
        lea rax, [fields]
        mov qword[rbp - 72], rcx
        lea rdi, [rax + rcx]
        mov qword[rbp - 80], rdi
        call length
        cmp r13b, 15
        je syn_LBB0_48
        mov edx, eax
        movzx eax, r13b
        cmp eax, 71
        je syn_LBB0_49
        cmp eax, 80
        je syn_LBB0_48
        cmp eax, 79
        je syn_LBB0_50
        cmp eax, 72
        jne syn_LBB0_51
syn_LBB0_48:
        xor eax, eax
        cmp ebx, 72
        sete al
        mov rcx, qword[rbp - 48]
        add eax, ecx
        inc eax
        xor edx, edx
        push 3
        pop rcx
        div ecx
        mov dword[selected], edx
        imul rdi, rdx, 56
        lea rax, [fields]
        add rdi, rax
        call length
        mov dword[caret], eax
        jmp syn_LBB0_53
syn_LBB0_49:
        and dword[caret], 0
        jmp syn_LBB0_53
syn_LBB0_50:
        mov dword[caret], edx
        jmp syn_LBB0_53
syn_LBB0_51:
        cmp ebx, 75
        sete al
        mov esi, dword[caret]
        test esi, esi
        setne cl
        and cl, al
        cmp cl, 1
        jne syn_LBB0_77
        dec esi
        mov dword[caret], esi
syn_LBB0_53:
        mov r13d, r14d
syn_LBB0_54:
        mov r14, qword[rbp - 56]
syn_LBB0_55:
        mov byte[dirty], 1
syn_LBB0_56:
        test r12b, 2
        je syn_LBB0_85
        call click_event
        test eax, eax
        js syn_LBB0_85
        mov ecx, eax
        movzx ebx, cx
        lea eax, [rbx - 384]
        cmp eax, 204
        setae dl
        lea eax, [rcx - 16252928]
        cmp eax, 2228224
        setae sil
        mov eax, dword[phase]
        or sil, dl
        jne syn_LBB0_61
        test eax, eax
        je syn_LBB0_67
        lea rdi, [syn_L_str_21]
        call disconnect
        jmp syn_LBB0_85
syn_LBB0_61:
        cmp ecx, 3473408
        jb syn_LBB0_85
        test eax, eax
        jne syn_LBB0_85
        lea eax, [rbx - 588]
        cmp eax, -456
        jb syn_LBB0_85
        shr ecx, 16
        add ecx, -53
        movzx eax, cl
        mov dl, 36
        div dl
        movzx edx, ah
        cmp ecx, 107
        ja syn_LBB0_85
        cmp dl, 27
        ja syn_LBB0_85
        movzx eax, al
        mov dword[selected], eax
        mov r15, r14
        lea r14d, [rbx - 134]
        shr r14d, 3
        imul rdi, rax, 56
        lea rax, [fields]
        add rdi, rax
        call length
        cmp r14d, eax
        cmovae r14d, eax
        cmp ebx, 138
        mov eax, 0
        cmovb r14d, eax
        mov dword[caret], r14d
        mov r14, r15
        jmp syn_LBB0_84
syn_LBB0_67:
        and dword[port], 0
        xor eax, eax
        lea rcx, [fields+56]
syn_LBB0_68:
        movsx edx, byte[rcx]
        test edx, edx
        je syn_LBB0_70
        imul eax, eax, 10
        add eax, edx
        add eax, -48
        mov dword[port], eax
        inc rcx
        jmp syn_LBB0_68
syn_LBB0_70:
        cmp byte[fields], 0
        je syn_LBB0_76
        cmp byte[fields+112], 0
        je syn_LBB0_76
        add eax, -65536
        cmp eax, -65535
        jb syn_LBB0_76
        push 1
        pop rdi
        xor esi, esi
        xor edx, edx
        call input_session
        test rax, rax
        js syn_LBB0_79
        mov edx, 16384
        push 10
        pop rdi
        push 45
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle syn_LBB0_82
        mov qword[rx], rax
        mov dword[phase], 1
        lea rax, [r14 + 1500]
        mov qword[deadline], rax
        lea rax, [syn_L_str_25]
        mov qword[status], rax
        mov byte[dirty], 1
        lea rdi, [fields]
        call resolve_start
        mov rdi, rax
        call dial
        jmp syn_LBB0_85
syn_LBB0_76:
        lea rax, [syn_L_str_22]
        jmp syn_LBB0_83
syn_LBB0_77:
        cmp ebx, 77
        sete al
        cmp esi, edx
        setb cl
        and cl, al
        cmp cl, 1
        mov r13d, r14d
        jne syn_LBB0_80
        inc esi
        mov dword[caret], esi
        jmp syn_LBB0_54
syn_LBB0_79:
        lea rax, [syn_L_str_23]
        jmp syn_LBB0_83
syn_LBB0_80:
        test esi, esi
        setne al
        cmp ebx, 14
        sete cl
        test cl, al
        je syn_LBB0_191
        dec esi
        mov dword[caret], esi
        mov r14, qword[rbp - 56]
        jmp syn_LBB0_192
syn_LBB0_82:
        xor edi, edi
        xor esi, esi
        xor edx, edx
        call input_session
        lea rax, [syn_L_str_24]
syn_LBB0_83:
        mov qword[status], rax
syn_LBB0_84:
        mov byte[dirty], 1
syn_LBB0_85:
        cmp dword[phase], 0
        je syn_LBB0_94
        push 6
        pop rdi
        xor esi, esi
        xor edx, edx
        call input_session
        test rax, rax
        js syn_LBB0_91
        cmp r14, qword[deadline]
        jae syn_LBB0_92
        mov eax, dword[phase]
        cmp eax, 2
        je syn_LBB0_95
        cmp eax, 1
        jne syn_LBB0_97
        call resolve_poll
        mov rdi, rax
        call dial
        jmp syn_LBB0_94
syn_LBB0_91:
        lea rdi, [syn_L_str_29]
        jmp syn_LBB0_93
syn_LBB0_92:
        lea rdi, [syn_L_str_30]
syn_LBB0_93:
        call disconnect
syn_LBB0_94:
        cmp byte[dirty], 0
        jne syn_LBB0_32
        jmp syn_LBB0_39
syn_LBB0_95:
        push 13
        pop rdi
        push 51
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js syn_LBB0_184
        cmp rax, 1
        jne syn_LBB0_94
        jmp syn_LBB0_201
syn_LBB0_97:
        call flush_queue
        test eax, eax
        je syn_LBB0_190
        mov edx, dword[used]
        cmp edx, 16384
        je syn_LBB0_102
        mov ebx, 16384
        sub ebx, edx
        add edx, dword[head]
        and edx, 16383
        add rdx, qword[rx]
        push 13
        pop rdi
        push 47
        pop rsi
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        cmp rax, -12
        je syn_LBB0_102
        test rax, rax
        setle cl
        cmp rax, rbx
        seta dl
        or dl, cl
        jne syn_LBB0_190
        add dword[used], eax
syn_LBB0_102:
        add r14, 3000
        mov qword[rbp - 56], r14
        xor r15d, r15d
syn_LBB0_103:
        cmp r15d, 127
        ja syn_LBB0_185
        cmp dword[queued], 4016
        ja syn_LBB0_185
        mov r14d, dword[used]
        mov eax, dword[skip]
        test eax, eax
        je syn_LBB0_107
        cmp eax, r14d
        mov ecx, r14d
        cmovb ecx, eax
        mov edx, dword[head]
        add edx, ecx
        and edx, 16383
        mov esi, r14d
        sub esi, ecx
        mov edi, eax
        sub edi, ecx
        mov dword[head], edx
        mov dword[used], esi
        mov dword[skip], edi
        cmp eax, r14d
        jbe syn_LBB0_147
        jmp syn_LBB0_185
syn_LBB0_107:
        cmp r14d, 4
        jb syn_LBB0_185
        mov r12, qword[rx]
        mov r13d, dword[head]
        mov ebx, dword[r12 + r13]
        bswap ebx
        lea eax, [rbx - 16777217]
        cmp eax, -16777213
        jb syn_LBB0_183
        mov eax, dword[phase]
        cmp eax, 3
        sete cl
        cmp ebx, 11
        setne dl
        test dl, cl
        jne syn_LBB0_183
        add r12, r13
        cmp ebx, 16381
        jb syn_LBB0_114
        cmp r14d, 8
        jb syn_LBB0_185
        add r12, 4
        mov rdi, r12
        lea rsi, [syn_L_str_35]
        call tag
        test eax, eax
        je syn_LBB0_183
        lea eax, [r13 + 4]
        and eax, 16383
        mov dword[head], eax
        add r14d, -4
        mov dword[used], r14d
        mov dword[skip], ebx
        jmp syn_LBB0_147
syn_LBB0_114:
        lea ecx, [rbx + 4]
        sub r14d, ecx
        jb syn_LBB0_185
        mov dword[rbp - 48], r15d
        lea r15, [r12 + 4]
        add ecx, r13d
        and ecx, 16383
        mov dword[head], ecx
        mov dword[used], r14d
        cmp eax, 3
        jne syn_LBB0_124
        cmp ebx, 11
        mov r13, r15
        mov r15d, dword[rbp - 48]
        jne syn_LBB0_183
        mov rdi, r13
        lea rsi, [syn_L_str_36]
        call tag
        test eax, eax
        je syn_LBB0_183
        cmp byte[r12 + 8], 114
        jne syn_LBB0_183
        cmp byte[r12 + 9], 103
        jne syn_LBB0_183
        cmp byte[r12 + 10], 121
        jne syn_LBB0_183
        movzx eax, word[r12 + 11]
        rol ax, 8
        cmp ax, 1
        jne syn_LBB0_183
        mov al, byte[r12 + 14]
        or al, byte[r12 + 13]
        je syn_LBB0_183
        lea r12, [fields+112]
        mov rdi, r12
        call length
        mov ebx, eax
        lea esi, [rbx + 15]
        lea rdi, [syn_L_str_36]
        call reply
        mov r14, rax
        mov rdi, rax
        mov rsi, r13
        push 11
        pop rdx
        call memcpy
        mov edx, ebx
        bswap ebx
        mov dword[r14 + 11], ebx
        add r14, 15
        mov rdi, r14
        mov rsi, r12
        call memcpy
        mov dword[phase], 4
        lea rax, [syn_L_str_37]
        mov qword[status], rax
        mov byte[dirty], 1
        jmp syn_LBB0_146
syn_LBB0_124:
        mov rdi, r15
        lea rsi, [syn_L_str_38]
        call tag
        test eax, eax
        je syn_LBB0_127
        cmp ebx, 4
        mov r15d, dword[rbp - 48]
        jne syn_LBB0_183
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov edi, eax
        call screen_info
        jmp syn_LBB0_145
syn_LBB0_127:
        mov r13, r15
        mov rdi, r15
        lea rsi, [syn_L_str_39]
        call tag
        test eax, eax
        mov r15d, dword[rbp - 48]
        je syn_LBB0_130
        cmp ebx, 4
        jne syn_LBB0_183
        lea rdi, [syn_L_str_39]
        push 4
        pop rbx
        mov esi, ebx
        call reply
        lea rdi, [syn_L_str_40]
        mov esi, ebx
syn_LBB0_161:
        call reply
        jmp syn_LBB0_145
syn_LBB0_130:
        mov rdi, r13
        lea rsi, [syn_L_str_41]
        call tag
        test eax, eax
        je syn_LBB0_135
        cmp ebx, 14
        jne syn_LBB0_183
        push 7
        pop rdi
        xor esi, esi
        xor edx, edx
        call input_session
        test rax, rax
        js syn_LBB0_183
        and dword[buttons], 0
        mov byte[inside], 0
        and dword[wheel_y], 0
        and dword[wheel_x], 0
        add r12, 8
        mov rdi, r12
        call position
        test eax, eax
        je syn_LBB0_183
        mov al, 1
        mov byte[inside], al
        lea rcx, [syn_L_str_42]
        mov qword[status], rcx
        mov byte[dirty], al
        jmp syn_LBB0_145
syn_LBB0_135:
        mov rdi, r13
        lea rsi, [syn_L_str_43]
        call tag
        test eax, eax
        je syn_LBB0_139
        cmp ebx, 4
        jne syn_LBB0_183
        push 7
        pop rdi
        xor esi, esi
        xor edx, edx
        call input_session
        test rax, rax
        js syn_LBB0_183
        and dword[buttons], 0
        and dword[wheel_y], 0
        and dword[wheel_x], 0
        mov byte[inside], 0
        lea rax, [syn_L_str_44]
        mov qword[status], rax
        mov byte[dirty], 1
        jmp syn_LBB0_145
syn_LBB0_139:
        mov rdi, r13
        lea rsi, [syn_L_str_45]
        call tag
        test eax, eax
        jne syn_LBB0_144
        mov rdi, r13
        lea rsi, [syn_L_str_46]
        call tag
        test eax, eax
        jne syn_LBB0_144
        mov rdi, r13
        lea rsi, [syn_L_str_47]
        call tag
        test eax, eax
        jne syn_LBB0_144
        mov rdi, r13
        lea rsi, [syn_L_str_48]
        call tag
        test eax, eax
        jne syn_LBB0_144
        mov rdi, r13
        lea rsi, [syn_L_str_49]
        call tag
        test eax, eax
        je syn_LBB0_148
syn_LBB0_144:
        lea rdi, [syn_L_str_50]
        call disconnect
syn_LBB0_145:
        cmp dword[phase], 0
        je syn_LBB0_185
syn_LBB0_146:
        mov rax, qword[rbp - 56]
        mov qword[deadline], rax
syn_LBB0_147:
        inc r15d
        jmp syn_LBB0_103
syn_LBB0_148:
        cmp byte[inside], 1
        jne syn_LBB0_145
        mov r14, r13
        mov rdi, r13
        lea rsi, [syn_L_str_51]
        call tag
        test eax, eax
        je syn_LBB0_152
        cmp ebx, 8
        mov r15d, dword[rbp - 48]
        jne syn_LBB0_183
        add r12, 8
        mov rdi, r12
        call position
        test eax, eax
        je syn_LBB0_183
        jmp syn_LBB0_160
syn_LBB0_152:
        mov rdi, r14
        lea rsi, [syn_L_str_52]
        call tag
        test eax, eax
        jne syn_LBB0_154
        mov rdi, r14
        lea rsi, [syn_L_str_53]
        call tag
        test eax, eax
        je syn_LBB0_162
syn_LBB0_154:
        cmp ebx, 5
        mov r15d, dword[rbp - 48]
        jne syn_LBB0_183
        movzx eax, byte[r12 + 8]
        lea ecx, [rax - 1]
        cmp cl, 4
        ja syn_LBB0_160
        lea rcx, [dispatch.mousecodes]
        movzx eax, byte[rax + rcx]
        cmp byte[r12 + 6], 68
        jne syn_LBB0_158
        or eax, dword[buttons]
        jmp syn_LBB0_159
syn_LBB0_158:
        not eax
        and eax, dword[buttons]
syn_LBB0_159:
        mov dword[buttons], eax
        mov esi, eax
        push 3
        pop rdi
        xor edx, edx
        call input_session
        test rax, rax
        mov r15d, dword[rbp - 48]
        js syn_LBB0_183
syn_LBB0_160:
        lea rdi, [syn_L_str_40]
        push 4
        pop rsi
        jmp syn_LBB0_161
syn_LBB0_162:
        mov rdi, r14
        lea rsi, [syn_L_str_54]
        call tag
        test eax, eax
        jne syn_LBB0_165
        mov rdi, r14
        lea rsi, [syn_L_str_55]
        call tag
        test eax, eax
        jne syn_LBB0_165
        mov rdi, r14
        lea rsi, [syn_L_str_56]
        call tag
        test eax, eax
        je syn_LBB0_169
syn_LBB0_165:
        mov al, byte[r12 + 6]
        xor ecx, ecx
        cmp al, 82
        sete cl
        lea ecx, [2*rcx + 10]
        cmp ebx, ecx
        mov r15d, dword[rbp - 48]
        jne syn_LBB0_183
        xor ecx, ecx
        cmp al, 82
        sete cl
        movzx edx, byte[r14 + 2*rcx + 9]
        test dl, 127
        je syn_LBB0_145
        movzx ecx, byte[r14 + 2*rcx + 8]
        shl ecx, 8
        or ecx, edx
        mov edx, ecx
        and edx, 65152
        jne syn_LBB0_145
        mov esi, ecx
        or esi, 128
        cmp al, 85
        cmovne esi, ecx
        push 4
        pop rdi
        xor edx, edx
        call input_session
        test rax, rax
        js syn_LBB0_183
        jmp syn_LBB0_145
syn_LBB0_169:
        mov rdi, r14
        lea rsi, [syn_L_str_57]
        call tag
        test eax, eax
        mov r15d, dword[rbp - 48]
        je syn_LBB0_145
        xor ecx, ecx
        cmp ebx, 6
        je syn_LBB0_176
        cmp ebx, 8
        jne syn_LBB0_183
        movzx ecx, byte[r12 + 8]
        movzx eax, byte[r12 + 9]
        shl ecx, 24
        shl eax, 16
        or eax, ecx
        sar eax, 16
        add eax, dword[wheel_x]
        cdq
        push 120
        pop rcx
        idiv ecx
        mov ecx, eax
        mov dword[wheel_x], edx
        cmp eax, -126
        jge syn_LBB0_174
        push -127
        pop rcx
syn_LBB0_174:
        cmp ecx, 127
        jl syn_LBB0_176
        push 127
        pop rcx
syn_LBB0_176:
        movzx eax, byte[r14 + rbx - 2]
        movzx esi, byte[r14 + rbx - 1]
        shl eax, 24
        shl esi, 16
        or esi, eax
        sar esi, 16
        mov edi, dword[wheel_y]
        lea eax, [rsi + rdi]
        cdq
        push 120
        pop r8
        idiv r8d
        mov dword[wheel_y], edx
        test ecx, ecx
        mov r15d, dword[rbp - 48]
        jne syn_LBB0_178
        lea edx, [rsi + rdi]
        add edx, -120
        cmp edx, -240
        ja syn_LBB0_145
syn_LBB0_178:
        cmp eax, -126
        jge syn_LBB0_180
        push -127
        pop rax
syn_LBB0_180:
        cmp eax, 127
        jl syn_LBB0_182
        push 127
        pop rax
syn_LBB0_182:
        movsxd rsi, eax
        movsxd rdx, ecx
        push 5
        pop rdi
        call input_session
        test rax, rax
        mov r15d, dword[rbp - 48]
        jns syn_LBB0_145
syn_LBB0_183:
        lea rdi, [syn_L_str_34]
        call disconnect
        push 20
        pop r13
        jmp syn_LBB0_94
syn_LBB0_184:
        lea rdi, [syn_L_str_31]
        jmp syn_LBB0_93
syn_LBB0_185:
        mov ebx, dword[geometry]
        test ebx, ebx
        push 20
        pop r13
        je syn_LBB0_189
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp ebx, eax
        je syn_LBB0_189
        cmp dword[queued], 4074
        ja syn_LBB0_189
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov edi, eax
        call screen_info
syn_LBB0_189:
        call flush_queue
        test eax, eax
        jne syn_LBB0_94
syn_LBB0_190:
        lea rdi, [syn_L_str_33]
        jmp syn_LBB0_93
syn_LBB0_191:
        cmp esi, edx
        setb al
        cmp ebx, 83
        sete cl
        test cl, al
        mov r14, qword[rbp - 56]
        je syn_LBB0_195
syn_LBB0_192:
        mov eax, esi
        mov ecx, edx
        lea rdx, [fields]
        mov rsi, qword[rbp - 72]
        add rdx, rsi
        inc rdx
syn_LBB0_193:
        cmp rax, rcx
        jae syn_LBB0_55
        mov sil, byte[rdx + rax]
        mov byte[rdx + rax - 1], sil
        inc rax
        jmp syn_LBB0_193
syn_LBB0_195:
        mov dword[rbp - 60], esi
        mov esi, r15d
        mov eax, 255
        and esi, eax
        mov rdi, qword[rbp - 48]
        mov rbx, rdx
        call valid
        test eax, eax
        mov rdi, qword[rbp - 72]
        je syn_LBB0_55
        mov r8, rbx
        cmp dword[rbp - 48], 1
        push 55
        pop rax
        push 5
        pop rcx
        cmove eax, ecx
        cmp r8d, eax
        jae syn_LBB0_55
        mov r10d, dword[rbp - 60]
        mov eax, r10d
        inc r8d
        mov r9, qword[rbp - 80]
syn_LBB0_198:
        cmp r8, rax
        jbe syn_LBB0_200
        lea rcx, [r8 - 1]
        mov edx, ecx
        mov dl, byte[r9 + rdx]
        add r8, rdi
        lea rsi, [fields]
        mov byte[rsi + r8], dl
        mov r8, rcx
        jmp syn_LBB0_198
syn_LBB0_200:
        inc r10d
        mov dword[caret], r10d
        mov byte[r9 + rax], r15b
        jmp syn_LBB0_55
syn_LBB0_201:
        mov dword[phase], 3
        lea rax, [syn_L_str_32]
        jmp syn_LBB0_31
syn_LBB0_202:
        lea rdi, [syn_L_str_2]
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp disconnect
syn_LBB0_203:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
disconnect:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp dword[phase], 0
        je syn_LBB1_5
        xor edi, edi
        xor esi, esi
        xor edx, edx
        call input_session
        mov eax, dword[phase]
        cmp eax, 1
        jne syn_LBB1_3
        push 13
        pop rdi
        push 24
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov eax, dword[phase]
syn_LBB1_3:
        cmp eax, 2
        jb syn_LBB1_5
        push 13
        pop rdi
        push 48
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
syn_LBB1_5:
        mov rdx, qword[rx]
        test rdx, rdx
        je syn_LBB1_7
        push 10
        pop rdi
        push 46
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[rx], 0
syn_LBB1_7:
        and dword[phase], 0
        and dword[geometry], 0
        and dword[skip], 0
        and dword[queued], 0
        and dword[used], 0
        and dword[head], 0
        and dword[buttons], 0
        and dword[wheel_y], 0
        and dword[wheel_x], 0
        mov byte[inside], 0
        mov qword[status], rbx
        mov byte[dirty], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
set_field:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r15d, edi
        mov rdi, rsi
        call length
        mov r14d, eax
        cmp r15d, 1
        push 5
        pop rax
        push 55
        pop rcx
        cmove ecx, eax
        cmp r14d, ecx
        ja syn_LBB2_4
        mov r12d, r14d
        xor r13d, r13d
syn_LBB2_2:
        cmp r12, r13
        je syn_LBB2_5
        movzx esi, byte[rbx + r13]
        mov edi, r15d
        call valid
        inc r13
        test eax, eax
        jne syn_LBB2_2
syn_LBB2_4:
        mov eax, r15d
        imul rax, rax, 56
        lea rcx, [fields]
        mov byte[rax + rcx], 0
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
syn_LBB2_5:
        mov eax, r15d
        imul rax, rax, 56
        lea rdi, [fields]
        add rdi, rax
        inc r14d
        mov rsi, rbx
        mov rdx, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp memcpy
trim:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
syn_LBB3_1:
        movzx eax, byte[rbx]
        cmp eax, 32
        je syn_LBB3_3
        cmp eax, 9
        jne syn_LBB3_4
syn_LBB3_3:
        inc rbx
        jmp syn_LBB3_1
syn_LBB3_4:
        mov rdi, rbx
        call length
        mov eax, eax
syn_LBB3_5:
        lea rcx, [rbx + rax]
        cmp rcx, rbx
        jbe syn_LBB3_9
        movzx ecx, byte[rbx + rax - 1]
        cmp ecx, 32
        je syn_LBB3_8
        cmp ecx, 9
        jne syn_LBB3_9
syn_LBB3_8:
        mov byte[rbx + rax - 1], 0
        dec rax
        jmp syn_LBB3_5
syn_LBB3_9:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
syn_LBB4_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je syn_LBB4_4
        cmp cl, dl
        jne syn_LBB4_4
        inc rax
        jmp syn_LBB4_1
syn_LBB4_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
syn_LBB5_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne syn_LBB5_1
        pop rbp
        ret
valid:
        push rbp
        mov rbp, rsp
        cmp edi, 2
        je syn_LBB6_4
        cmp edi, 1
        jne syn_LBB6_5
        add esi, -48
        cmp esi, 10
        jmp syn_LBB6_3
syn_LBB6_4:
        add esi, -32
        cmp esi, 95
syn_LBB6_3:
        setb al
syn_LBB6_7:
        movzx eax, al
        pop rbp
        ret
syn_LBB6_5:
        mov ecx, esi
        and ecx, 223
        add ecx, -65
        mov al, 1
        cmp ecx, 26
        jb syn_LBB6_7
        lea eax, [rsi - 48]
        cmp eax, 10
        setb cl
        add esi, -45
        cmp esi, 2
        setb al
        or al, cl
        jmp syn_LBB6_7
box:
        push rbp
        mov rbp, rsp
        mov esi, esi
        movsxd rdi, edi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 2432
        lea rsi, [rdx + 4*rdi]
        lea rdx, [frame]
        add rdx, rsi
        xor esi, esi
syn_LBB7_1:
        cmp rsi, rax
        je syn_LBB7_6
        xor edi, edi
syn_LBB7_3:
        cmp rcx, rdi
        je syn_LBB7_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp syn_LBB7_3
syn_LBB7_4:
        inc rsi
        add rdx, 2432
        jmp syn_LBB7_1
syn_LBB7_6:
        pop rbp
        ret
dial:
        test rdi, rdi
        js syn_LBB8_5
        je syn_LBB8_4
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        push 13
        pop r14
        push 24
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, dword[port]
        push 45
        pop rsi
        mov rdi, r14
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        pop rbx
        pop r14
        pop rbp
        js syn_LBB8_6
        mov dword[phase], 2
        lea rax, [syn_L_str_28]
        mov qword[status], rax
        mov byte[dirty], 1
syn_LBB8_4:
        ret
syn_LBB8_5:
        lea rdi, [syn_L_str_26]
        jmp disconnect
syn_LBB8_6:
        lea rdi, [syn_L_str_27]
        jmp disconnect
flush_queue:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ecx, dword[queued]
        push 1
        pop r15
        test rcx, rcx
        je syn_LBB9_1
        lea rbx, [tx]
        xor r14d, r14d
        push 13
        pop rdi
        push 46
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        cmp rax, -12
        jne syn_LBB9_4
syn_LBB9_1:
        mov r14d, r15d
syn_LBB9_2:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
syn_LBB9_4:
        test rax, rax
        jle syn_LBB9_2
        mov ecx, dword[queued]
        cmp rax, rcx
        ja syn_LBB9_2
        sub ecx, eax
        mov dword[queued], ecx
        xor edx, edx
syn_LBB9_7:
        cmp rcx, rdx
        je syn_LBB9_1
        lea rsi, [rax + rdx]
        mov sil, byte[rbx + rsi]
        mov byte[rdx + rbx], sil
        inc rdx
        jmp syn_LBB9_7
screen_info:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        push 13
        pop rdi
        push 11
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        mov dword[geometry], ebx
        lea rdi, [syn_L_str_58]
        push 18
        pop rsi
        call reply
        and dword[rax + 4], 0
        mov byte[rax + 8], bh
        mov byte[rax + 9], bl
        mov ecx, ebx
        shr ecx, 16
        shr ebx, 24
        mov byte[rax + 10], bl
        mov byte[rax + 11], cl
        and word[rax + 12], 0
        mov rdx, r14
        mov byte[rax + 14], dh
        mov byte[rax + 15], dl
        mov ecx, edx
        shr ecx, 24
        mov byte[rax + 16], cl
        shr edx, 16
        mov byte[rax + 17], dl
        pop rbx
        pop r14
        pop rbp
        ret
tag:
        push rbp
        mov rbp, rsp
        movzx ecx, byte[rdi]
        movsx edx, byte[rsi]
        xor eax, eax
        cmp ecx, edx
        jne syn_LBB11_4
        movzx ecx, byte[rdi + 1]
        movsx edx, byte[rsi + 1]
        cmp ecx, edx
        jne syn_LBB11_4
        movzx ecx, byte[rdi + 2]
        movsx edx, byte[rsi + 2]
        cmp ecx, edx
        jne syn_LBB11_4
        movzx ecx, byte[rdi + 3]
        movsx edx, byte[rsi + 3]
        xor eax, eax
        cmp ecx, edx
        sete al
syn_LBB11_4:
        pop rbp
        ret
reply:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov rsi, rdi
        mov eax, dword[queued]
        lea rcx, [tx]
        mov edx, ebx
        bswap edx
        lea r14, [rax + rcx + 4]
        mov dword[r14 - 4], edx
        push 4
        pop rdx
        mov rdi, r14
        call memcpy
        mov eax, dword[queued]
        add eax, ebx
        add eax, 4
        mov dword[queued], eax
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
position:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi]
        movzx ecx, word[rdi + 2]
        rol ax, 8
        movzx esi, ax
        rol cx, 8
        movzx edx, cx
        push 2
        pop rdi
        call input_session
        xor ecx, ecx
        test rax, rax
        sete cl
        mov eax, ecx
        pop rbp
        ret
syn_L_str:
        db 47,83,89,83,47,78,69,84,87,79,82,75,47,83,89,78,69,82,71,89,67,46,73,78,73,0
syn_L_str_1:
        db 78,111,116,32,99,111,110,110,101,99,116,101,100,46,0
syn_L_str_2:
        db 87,105,110,100,111,119,32,99,108,111,115,101,100,46,0
syn_L_str_3:
        db 1 dup 0
syn_L_str_4:
        db 50,52,56,48,48,0
syn_L_str_5:
        db 107,111,108,105,98,114,105,111,115,0
syn_L_str_6:
        db 91,114,101,109,111,116,101,93,0
syn_L_str_7:
        db 91,108,111,99,97,108,93,0
syn_L_str_8:
        db 105,112,0
syn_L_str_9:
        db 112,111,114,116,0
syn_L_str_10:
        db 110,97,109,101,0
syn_L_str_11:
        db 83,121,110,101,114,103,121,32,49,46,120,32,32,32,32,75,101,121,98,111,97,114,100,32,97,110,100,32,109,111,117,115,101,32,115,104,97,114,105,110,103,0
syn_L_str_12:
        db 83,101,114,118,101,114,0
syn_L_str_13:
        db 80,111,114,116,0
syn_L_str_14:
        db 83,99,114,101,101,110,32,110,97,109,101,0
syn_L_str_15:
        db 85,115,101,32,97,32,116,114,117,115,116,101,100,32,110,101,116,119,111,114,107,46,32,84,104,105,115,32,99,111,110,110,101,99,116,105,111,110,32,104,97,115,32,110,111,32,101,110,99,114,121,112,116,105,111,110,46,0
syn_L_str_16:
        db 84,104,101,32,115,101,114,118,101,114,32,99,97,110,32,99,111,110,116,114,111,108,32,121,111,117,114,32,107,101,121,98,111,97,114,100,32,97,110,100,32,109,111,117,115,101,46,0
syn_L_str_17:
        db 84,97,98,32,99,104,97,110,103,101,115,32,102,105,101,108,100,46,32,69,115,99,32,101,120,105,116,115,46,0
syn_L_str_18:
        db 80,104,121,115,105,99,97,108,32,69,115,99,32,115,116,111,112,115,32,115,104,97,114,105,110,103,46,0
syn_L_str_19:
        db 67,111,110,110,101,99,116,32,97,110,100,32,101,110,97,98,108,101,0
syn_L_str_20:
        db 68,105,115,99,111,110,110,101,99,116,0
syn_L_str_21:
        db 68,105,115,99,111,110,110,101,99,116,101,100,46,0
syn_L_str_22:
        db 69,110,116,101,114,32,97,32,115,101,114,118,101,114,44,32,97,32,112,111,114,116,32,40,49,45,54,53,53,51,53,41,32,97,110,100,32,97,32,115,99,114,101,101,110,32,110,97,109,101,46,0
syn_L_str_23:
        db 73,110,112,117,116,32,115,101,115,115,105,111,110,32,117,110,97,118,97,105,108,97,98,108,101,46,32,70,111,99,117,115,32,116,104,105,115,32,119,105,110,100,111,119,32,97,110,100,32,99,108,105,99,107,32,97,103,97,105,110,46,0
syn_L_str_24:
        db 67,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,84,67,80,32,114,101,99,101,105,118,101,32,98,117,102,102,101,114,46,0
syn_L_str_25:
        db 82,101,115,111,108,118,105,110,103,32,115,101,114,118,101,114,46,46,46,0
syn_L_str_26:
        db 67,97,110,110,111,116,32,114,101,115,111,108,118,101,32,115,101,114,118,101,114,46,0
syn_L_str_27:
        db 67,97,110,110,111,116,32,111,112,101,110,32,84,67,80,32,99,111,110,110,101,99,116,105,111,110,46,0
syn_L_str_28:
        db 67,111,110,110,101,99,116,105,110,103,46,46,46,0
syn_L_str_29:
        db 83,104,97,114,105,110,103,32,115,116,111,112,112,101,100,32,108,111,99,97,108,108,121,46,0
syn_L_str_30:
        db 67,111,110,110,101,99,116,105,111,110,32,116,105,109,101,100,32,111,117,116,46,0
syn_L_str_31:
        db 84,67,80,32,99,111,110,110,101,99,116,105,111,110,32,102,97,105,108,101,100,46,0
syn_L_str_32:
        db 67,111,110,110,101,99,116,101,100,46,32,87,97,105,116,105,110,103,32,102,111,114,32,104,97,110,100,115,104,97,107,101,46,46,46,0
syn_L_str_33:
        db 83,101,114,118,101,114,32,100,105,115,99,111,110,110,101,99,116,101,100,46,0
syn_L_str_34:
        db 73,110,118,97,108,105,100,32,109,101,115,115,97,103,101,32,111,114,32,105,110,112,117,116,32,114,101,106,101,99,116,101,100,46,32,83,104,97,114,105,110,103,32,115,116,111,112,112,101,100,46,0
syn_L_str_35:
        db 68,67,76,80,0
syn_L_str_36:
        db 83,121,110,101,0
syn_L_str_37:
        db 67,111,110,110,101,99,116,101,100,46,32,87,97,105,116,105,110,103,32,102,111,114,32,115,99,114,101,101,110,32,101,110,116,114,121,46,0
syn_L_str_38:
        db 81,73,78,70,0
syn_L_str_39:
        db 67,65,76,86,0
syn_L_str_40:
        db 67,78,79,80,0
syn_L_str_41:
        db 67,73,78,78,0
syn_L_str_42:
        db 83,104,97,114,105,110,103,32,107,101,121,98,111,97,114,100,32,97,110,100,32,112,111,105,110,116,101,114,46,32,80,114,101,115,115,32,112,104,121,115,105,99,97,108,32,69,115,99,32,116,111,32,115,116,111,112,46,0
syn_L_str_43:
        db 67,79,85,84,0
syn_L_str_44:
        db 67,111,110,110,101,99,116,101,100,46,32,83,101,114,118,101,114,32,108,101,102,116,32,116,104,105,115,32,115,99,114,101,101,110,46,0
syn_L_str_45:
        db 67,66,89,69,0
syn_L_str_46:
        db 69,85,78,75,0
syn_L_str_47:
        db 69,66,83,89,0
syn_L_str_48:
        db 69,73,67,86,0
syn_L_str_49:
        db 69,66,65,68,0
syn_L_str_50:
        db 83,101,114,118,101,114,32,101,110,100,101,100,32,111,114,32,114,101,102,117,115,101,100,32,116,104,101,32,115,101,115,115,105,111,110,46,0
syn_L_str_51:
        db 68,77,77,86,0
syn_L_str_52:
        db 68,77,68,78,0
syn_L_str_53:
        db 68,77,85,80,0
dispatch.mousecodes:
        db 0,1,4,2,8,16
syn_L_str_54:
        db 68,75,68,78,0
syn_L_str_55:
        db 68,75,85,80,0
syn_L_str_56:
        db 68,75,82,80,0
syn_L_str_57:
        db 68,77,87,77,0
syn_L_str_58:
        db 68,73,78,70,0
virtual at synergy_bss
        align 16
ini:
        rb 4097
        align 4
dirty:
        rb 1
        align 4
phase:
        rb 4
        align 4
selected:
        rb 4
        align 16
fields:
        rb 168
        align 4
caret:
        rb 4
        align 8
status:
        rb 8
        align 8
rx:
        rb 8
        align 4
geometry:
        rb 4
        align 4
skip:
        rb 4
        align 4
queued:
        rb 4
        align 4
used:
        rb 4
        align 4
head:
        rb 4
        align 4
inside:
        rb 1
        align 4
buttons:
        rb 4
        align 4
wheel_y:
        rb 4
        align 4
wheel_x:
        rb 4
        align 4
port:
        rb 4
        align 8
deadline:
        rb 8
        align 16
tx:
        rb 4096
end virtual
