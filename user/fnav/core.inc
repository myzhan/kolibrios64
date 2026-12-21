; Generated native x86-64 assembly.
nav_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov rbx, rdi
        mov qword[client_prefix], 1984592
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 3173456
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js nav_LBB0_397
        mov r14, rax
        mov rax, qword[client_prefix]
        add rax, r14
        mov qword[frame], rax
        mov dword[client_width], 688
        mov dword[client_height], 432
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 16777736
        xor ecx, ecx
        call native_call
        mov qword[nav_store], r14
        mov dword[nav_pages], 1
        lea rdi, [media_generation]
        call kfm_media
        call configure
        cmp byte[rbx], 0
        je nav_LBB0_3
        mov rdi, rbx
        xor esi, esi
        call nav_visit
        test eax, eax
        jne nav_LBB0_6
nav_LBB0_3:
        lea rdi, [nav_L_str]
        xor esi, esi
        call nav_visit
        test eax, eax
        je nav_LBB0_397
        cmp byte[rbx], 0
        je nav_LBB0_6
        lea rax, [nav_L_str_1]
        mov qword[status], rax
nav_LBB0_6:
        call nav_draw
        push 15
        pop r13
nav_LBB0_7:
        mov eax, dword[dialog]
        mov dword[rbp - 64], eax
        cmp eax, 8
        jne nav_LBB0_9
        movzx eax, byte[batch.14]
        lea rdx, [rax + 4*rax]
        jmp nav_LBB0_10
nav_LBB0_9:
        cmp dword[dragging], 0
        push 1
        pop rdx
        push 25
        pop rax
        cmove rdx, rax
nav_LBB0_10:
        movzx esi, byte[retry_resize]
        xor esi, 1
        shl esi, 12
        or rsi, 32783
        mov rdi, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js nav_LBB0_396
        mov r14, rax
        bt r14d, 12
        mov qword[rbp - 48], rax
        jb nav_LBB0_13
        xor r12d, r12d
        test byte[retry_resize], 1
        je nav_LBB0_23
nav_LBB0_13:
        xor r12d, r12d
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov byte[retry_resize], 0
        test rax, rax
        jle nav_LBB0_23
        mov rbx, rax
        movzx edx, bx
        mov r12d, ebx
        shr r12d, 16
        mov rcx, qword[client_prefix]
        mov eax, dword[client_width]
        mov r14d, dword[client_height]
        imul r14, rax
        lea rsi, [4*r14]
        mov qword[rbp - 80], rdx
        lea eax, [4*rdx]
        mov r13, r12
        imul r13, rax
        mov qword[rbp - 72], rcx
        lea r15, [rcx + r13]
        mov qword[rbp - 56], rsi
        cmp r13, rsi
        jbe nav_LBB0_16
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js nav_LBB0_22
nav_LBB0_16:
        mov qword[rbp - 96], r15
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, rbx
        call native_call
        cmp rax, rbx
        jne nav_LBB0_20
        mov rax, qword[rbp - 80]
        mov dword[client_width], eax
        mov dword[client_height], r12d
        cmp r13, qword[rbp - 56]
        mov r14, qword[rbp - 48]
        jae nav_LBB0_19
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 96]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
nav_LBB0_19:
        call cancel_drag
        mov rsi, qword[nav_list]
        mov edi, dword[rsi + 819224]
        mov ecx, dword[client_height]
        lea eax, [rcx - 71]
        cdq
        push -19
        pop r8
        idiv r8d
        add eax, dword[rsi + 819216]
        cmp edi, eax
        mov edx, eax
        cmovl edx, edi
        or eax, edi
        mov edi, 0
        cmovs edx, edi
        mov dword[rsi + 819224], edx
        mov eax, dword[menu_x]
        mov edx, dword[client_width]
        mov esi, -136
        add edx, esi
        cmp eax, edx
        mov esi, edx
        cmovl esi, eax
        or edx, eax
        cmovs esi, edi
        mov dword[menu_x], esi
        mov eax, dword[menu_y]
        add ecx, -204
        cmp eax, ecx
        mov edx, ecx
        cmovl edx, eax
        or ecx, eax
        cmovs edx, edi
        mov dword[menu_y], edx
        push 1
        pop r12
        push 15
        pop r13
        jmp nav_LBB0_23
nav_LBB0_20:
        cmp r13, qword[rbp - 56]
        jbe nav_LBB0_22
        mov rax, qword[rbp - 72]
        lea rdx, [rax + 4*r14]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
nav_LBB0_22:
        mov byte[retry_resize], 1
        push 15
        pop r13
        xor r12d, r12d
        mov r14, qword[rbp - 48]
nav_LBB0_23:
        lea rdi, [rbp - 88]
        call kfm_media
        mov rax, qword[rbp - 88]
        cmp rax, qword[media_generation]
        je nav_LBB0_29
        cmp dword[rbp - 64], 8
        jne nav_LBB0_26
        push 1
        pop rdi
        call close_stream
nav_LBB0_26:
        call cancel_drag
        and dword[dialog], 0
        mov rax, qword[rbp - 88]
        and dword[nav_page], 0
        mov qword[media_generation], rax
        mov dword[nav_pages], 1
        mov rdi, qword[nav_list]
        mov eax, 819236
        add rdi, rax
        xor esi, esi
        call nav_visit
        test eax, eax
        jne nav_LBB0_28
        lea rdi, [nav_L_str]
        xor esi, esi
        call nav_visit
        test eax, eax
        je nav_LBB0_397
nav_LBB0_28:
        lea rax, [nav_L_str_2]
        mov qword[status], rax
        push 1
        pop rax
        mov r12d, eax
nav_LBB0_29:
        test r14w, r14w
        jns nav_LBB0_34
        call kfm_side_press
        mov ecx, dword[dragging]
        or ecx, dword[dialog]
        jne nav_LBB0_34
        and eax, 24
        cmp eax, 16
        je nav_LBB0_33
        cmp eax, 8
        jne nav_LBB0_34
nav_LBB0_33:
        xor ecx, ecx
        cmp eax, 8
        setne cl
        and qword[last_click], 0
        lea edi, [2*rcx - 1]
        call history_move
        push 1
        pop rax
        mov r12d, eax
nav_LBB0_34:
        test r14b, 1
        je nav_LBB0_98
        call cancel_drag
        call kfm_key_event
        mov r14, rax
        mov rbx, rax
        shr rbx, 32
        mov eax, ebx
        and eax, 255
        sete cl
        test bl, bl
        sets dl
        or dl, cl
        push 1
        pop rcx
        mov r12d, ecx
        jne nav_LBB0_98
        and qword[last_click], 0
        and qword[status], 0
        mov edx, dword[dialog]
        cmp edx, 8
        jne nav_LBB0_39
        mov r12d, ecx
        cmp eax, 1
        jne nav_LBB0_98
        lea rdi, [nav_L_str_49]
        call end_batch
        jmp nav_LBB0_97
nav_LBB0_39:
        cmp eax, 1
        jne nav_LBB0_42
        test edx, edx
        je nav_LBB0_397
        and dword[dialog], 0
        jmp nav_LBB0_97
nav_LBB0_42:
        movzx edi, bx
        mov rcx, r14
        shr rcx, 48
        mov r15d, ecx
        and r15d, 3
        and ecx, 4
        test edx, edx
        je nav_LBB0_50
        cmp edx, 2
        je nav_LBB0_46
        cmp edx, 7
        jne nav_LBB0_56
        push 1
        pop rcx
        mov r12d, ecx
        cmp eax, 28
        je nav_LBB0_57
        jmp nav_LBB0_98
nav_LBB0_46:
        cmp eax, 28
        je nav_LBB0_80
        cmp eax, 80
        je nav_LBB0_49
        push 1
        pop rcx
        mov r12d, ecx
        cmp eax, 72
        jne nav_LBB0_98
nav_LBB0_49:
        xor ecx, ecx
        cmp eax, 72
        sete cl
        mov eax, dword[menu_at]
        lea eax, [rax + 8*rcx]
        inc eax
        xor edx, edx
        push 10
        pop rcx
        div ecx
        mov dword[menu_at], edx
        jmp nav_LBB0_97
nav_LBB0_50:
        cmp eax, 71
        je nav_LBB0_68
        cmp eax, 79
        je nav_LBB0_68
        and ebx, 126
        cmp ebx, 80
        je nav_LBB0_68
        cmp ebx, 72
        je nav_LBB0_68
        lea edx, [rdi - 361]
        cmp edx, 2
        jae nav_LBB0_71
nav_LBB0_55:
        cmp eax, 75
        sete al
        cmp edi, 362
        sete cl
        or cl, al
        movzx edi, cl
        neg edi
        or edi, 1
        call history_move
        jmp nav_LBB0_97
nav_LBB0_56:
        cmp eax, 28
        jne nav_LBB0_58
nav_LBB0_57:
        call nav_confirm
        jmp nav_LBB0_97
nav_LBB0_58:
        push 1
        pop rax
        mov r12d, eax
        cmp edx, 6
        je nav_LBB0_98
        test ecx, ecx
        jne nav_LBB0_82
nav_LBB0_60:
        test r15d, r15d
        je nav_LBB0_62
        push 1
        pop r15
        mov r12, rdi
        mov esi, r15d
        call move_editor
        mov rdi, r12
        mov r12d, r15d
        test eax, eax
        jne nav_LBB0_98
nav_LBB0_62:
        and qword[edit_error], 0
        mov r15, rdi
        xor esi, esi
        call move_editor
        push 1
        pop rcx
        mov r12d, ecx
        test eax, eax
        jne nav_LBB0_98
        mov rdx, r15
        cmp bx, 339
        je nav_LBB0_65
        movzx eax, bx
        cmp eax, 14
        jne nav_LBB0_238
nav_LBB0_65:
        mov edi, dword[caret]
        cmp edi, dword[anchor]
        jne nav_LBB0_256
        cmp edx, 14
        jne nav_LBB0_254
        call prev_char
        jmp nav_LBB0_255
nav_LBB0_68:
        xor edi, edi
        cmp eax, 71
        je nav_LBB0_96
        mov rdx, qword[nav_list]
        cmp eax, 79
        jne nav_LBB0_85
        mov edi, dword[rdx + 819216]
        dec edi
        jmp nav_LBB0_96
nav_LBB0_71:
        cmp eax, 14
        je nav_LBB0_221
        cmp eax, 28
        je nav_LBB0_222
        cmp eax, 75
        je nav_LBB0_55
        cmp eax, 93
        je nav_LBB0_79
        cmp eax, 82
        je nav_LBB0_219
        cmp eax, 83
        je nav_LBB0_217
        cmp eax, 77
        je nav_LBB0_55
        test r15d, r15d
        sete dl
        cmp eax, 68
        setne sil
        or sil, dl
        jne nav_LBB0_231
nav_LBB0_79:
        mov rax, qword[nav_list]
        mov ecx, dword[rax + 819220]
        sub ecx, dword[rax + 819224]
        imul esi, ecx, 19
        add esi, 49
        push 30
        pop rdi
        call nav_popup
        jmp nav_LBB0_97
nav_LBB0_80:
        mov edi, dword[menu_at]
nav_LBB0_81:
        call nav_invoke
        jmp nav_LBB0_97
nav_LBB0_82:
        cmp edi, 30
        jne nav_LBB0_88
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov dword[caret], eax
        and dword[anchor], 0
nav_LBB0_84:
        and qword[edit_error], 0
        jmp nav_LBB0_97
nav_LBB0_85:
        mov esi, dword[rdx + 819220]
        cmp eax, 81
        je nav_LBB0_91
        cmp eax, 73
        jne nav_LBB0_94
        mov eax, dword[client_height]
        add eax, -71
        cdq
        push -19
        jmp nav_LBB0_92
nav_LBB0_88:
        lea eax, [rdi - 45]
        cmp eax, 1
        ja nav_LBB0_223
        mov r15, rdi
        mov eax, dword[caret]
        mov ebx, dword[anchor]
        cmp eax, ebx
        jne nav_LBB0_233
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov ebx, eax
        xor r14d, r14d
        jmp nav_LBB0_234
nav_LBB0_91:
        mov eax, dword[client_height]
        add eax, -71
        cdq
        push 19
nav_LBB0_92:
        pop rdi
        idiv edi
        mov edi, eax
        jmp nav_LBB0_95
nav_LBB0_94:
        xor edx, edx
        cmp eax, 72
        setne dl
        lea edi, [2*rdx - 1]
nav_LBB0_95:
        add edi, esi
nav_LBB0_96:
        mov esi, r15d
        mov edx, ecx
        call choose
nav_LBB0_97:
        push 1
        pop rax
        mov r12d, eax
nav_LBB0_98:
        mov r14, qword[rbp - 48]
        test r14b, 6
        jne nav_LBB0_100
        cmp dword[dragging], 0
        je nav_LBB0_155
nav_LBB0_100:
        call nav_pointer
        cmp eax, -1
        jne nav_LBB0_102
        call cancel_drag
        xor esi, esi
        jmp nav_LBB0_154
nav_LBB0_102:
        movzx ebx, ax
        mov r15d, eax
        shr r15d, 16
        mov r14, rax
        shr r14, 32
        mov ecx, dword[dragging]
        test ecx, ecx
        je nav_LBB0_106
        cmp ecx, 2
        jne nav_LBB0_111
        test r14b, 1
        jne nav_LBB0_126
        call cancel_drag
        jmp nav_LBB0_125
nav_LBB0_106:
        test r14w, 1792
        je nav_LBB0_125
        and qword[status], 0
        mov edi, dword[dialog]
        cmp edi, 2
        jne nav_LBB0_129
        and dword[dialog], 0
        mov eax, dword[menu_x]
        push 1
        pop rsi
        cmp ebx, eax
        mov r14, qword[rbp - 48]
        jl nav_LBB0_154
        sub r15d, dword[menu_y]
        add r15d, -2
        add eax, 134
        cmp ebx, eax
        setl al
        cmp r15d, 200
        setb cl
        and cl, al
        cmp cl, 1
        jne nav_LBB0_154
        movzx eax, r15b
        mov cl, 20
        div cl
        movzx edi, al
        call nav_invoke
        jmp nav_LBB0_141
nav_LBB0_111:
        sub ebx, dword[start_x]
        sub r15d, dword[start_y]
        cmp r15d, -19
        jg nav_LBB0_114
        mov eax, r15d
        neg eax
        cmp ebx, eax
        jge nav_LBB0_114
        push 1
        pop rdi
        cmp ebx, r15d
        jg nav_LBB0_116
nav_LBB0_114:
        push 2
        pop rdi
        cmp ebx, 18
        jg nav_LBB0_116
        xor eax, eax
        cmp ebx, -18
        setl al
        lea edi, [rax + 2*rax]
nav_LBB0_116:
        cmp edi, dword[nav_direction]
        je nav_LBB0_118
        mov dword[nav_direction], edi
        call nav_cursor
nav_LBB0_118:
        test r14b, 4
        jne nav_LBB0_125
        and dword[dragging], 0
        push -1
        pop rdi
        call nav_cursor
        cmp dword[dialog], 0
        push 1
        pop rsi
        mov r14, qword[rbp - 48]
        jne nav_LBB0_154
        mov eax, dword[nav_direction]
        cmp eax, 1
        jne nav_LBB0_122
        call parent_dir
        mov eax, dword[nav_direction]
nav_LBB0_122:
        push 1
        pop rsi
        cmp eax, 2
        jl nav_LBB0_154
        sete al
        movzx eax, al
        lea edi, [2*rax - 1]
nav_LBB0_124:
        call history_move
        jmp nav_LBB0_141
nav_LBB0_125:
        xor esi, esi
nav_LBB0_153:
        mov r14, qword[rbp - 48]
        jmp nav_LBB0_154
nav_LBB0_126:
        call nav_track
        mov rcx, rax
        sub r15d, dword[start_y]
        add r15d, -49
        shr rcx, 32
        test r15d, r15d
        setg al
        test rcx, rcx
        setne dil
        and dil, al
        xor esi, esi
        mov eax, 0
        cmp dil, 1
        mov r14, qword[rbp - 48]
        jne nav_LBB0_139
        cmp r15d, ecx
        jge nav_LBB0_138
        imul r15d, edx
        mov eax, ecx
        shr eax, 1
        add eax, r15d
        cdq
        idiv ecx
        jmp nav_LBB0_139
nav_LBB0_129:
        cmp edi, 1
        sete cl
        lea edx, [rax - 262144]
        cmp edx, 1376256
        setb dl
        cmp ebx, 86
        setae sil
        and sil, dl
        and sil, cl
        cmp sil, 1
        jne nav_LBB0_133
        mov ecx, dword[client_width]
        lea edx, [rcx - 33]
        cmp ebx, edx
        jge nav_LBB0_147
        add ebx, -87
        mov eax, ebx
        cdq
        push 6
        pop rdi
        idiv edi
        mov esi, eax
        add ecx, -130
        mov eax, ecx
        cdq
        idiv edi
        cmp esi, eax
        mov edi, eax
        cmovl edi, esi
        or eax, esi
        mov eax, 0
        cmovs edi, eax
nav_LBB0_132:
        call place_caret
        jmp nav_LBB0_152
nav_LBB0_133:
        cmp edi, 8
        jne nav_LBB0_142
        mov eax, dword[client_width]
        mov ecx, -688
        add eax, ecx
        cdq
        push -2
        pop rsi
        idiv esi
        mov ecx, eax
        mov eax, dword[client_height]
        mov edx, -432
        add eax, edx
        cdq
        idiv esi
        bt r14d, 8
        push 1
        pop rsi
        mov r14, qword[rbp - 48]
        jae nav_LBB0_154
        add ecx, ebx
        add ecx, -411
        cmp ecx, 80
        ja nav_LBB0_154
        add eax, r15d
        add eax, -232
        cmp eax, 22
        ja nav_LBB0_154
        lea rdi, [nav_L_str_49]
        call end_batch
        jmp nav_LBB0_141
nav_LBB0_138:
        mov eax, edx
nav_LBB0_139:
        mov rcx, qword[nav_list]
        cmp eax, dword[rcx + 819224]
        je nav_LBB0_154
        mov dword[rcx + 819224], eax
nav_LBB0_141:
        push 1
        pop rsi
nav_LBB0_154:
        or r12d, esi
nav_LBB0_155:
        test r14b, 8
        jne nav_LBB0_157
        mov ecx, dword[dialog]
        jmp nav_LBB0_160
nav_LBB0_157:
        lea rdi, [rbp - 160]
        call kfm_scroll
        mov ecx, dword[dialog]
        test ecx, ecx
        jne nav_LBB0_159
        mov rsi, qword[nav_list]
        lea edi, [rax + 2*rax]
        add edi, dword[rsi + 819224]
        mov eax, dword[client_height]
        add eax, -71
        cdq
        push -19
        pop r8
        idiv r8d
        add eax, dword[rsi + 819216]
        cmp edi, eax
        mov edx, eax
        cmovl edx, edi
        or eax, edi
        mov eax, 0
        cmovs edx, eax
        mov dword[rsi + 819224], edx
nav_LBB0_159:
        push 1
        pop rax
        mov r12d, eax
nav_LBB0_160:
        cmp dword[rbp - 64], 8
        jne nav_LBB0_376
        cmp ecx, 8
        jne nav_LBB0_376
        cmp byte[batch.7], 1
        mov qword[rbp - 48], r12
        jne nav_LBB0_181
        call ft_revision
        cmp rax, qword[ft_seen]
        jne nav_LBB0_190
        mov rax, qword[batch.16]
        cmp rax, qword[media_generation]
        jne nav_LBB0_191
        cmp qword[batch.15], 0
        jne nav_LBB0_301
        test byte[batch.13], 1
        jne nav_LBB0_301
        mov r15d, dword[batch.9]
        mov dword[batch.10], r15d
        mov r13d, dword[ft_used]
        mov esi, r13d
        sub esi, r15d
        setb al
        cmp esi, 17
        setb cl
        or cl, al
        lea rbx, [nav_L_str_122]
        jne nav_LBB0_296
        mov r14, qword[nav_list]
        mov eax, 819236
        add r14, rax
        mov rax, qword[transfer]
        mov qword[rbp - 56], rax
        lea rdi, [rax + r15]
        add rdi, 16
        add esi, -16
        mov qword[rbp - 64], rdi
        call ft_name
        mov r12d, eax
        lea eax, [r12 - 4096]
        lea rbx, [nav_L_str_134]
        cmp eax, -4095
        jb nav_LBB0_296
        mov eax, r12d
        and eax, 4088
        add eax, r15d
        add eax, 24
        lea rbx, [nav_L_str_135]
        cmp eax, r13d
        ja nav_LBB0_296
        mov r13d, eax
        mov rax, qword[rbp - 56]
        lea rsi, [rax + 24]
        lea rdi, [ft_source]
        mov rdx, qword[rbp - 64]
        mov ecx, r12d
        call ft_join
        lea rbx, [nav_L_str_135]
        test eax, eax
        je nav_LBB0_296
        lea rdi, [ft_target]
        mov rsi, r14
        mov rdx, qword[rbp - 64]
        mov ecx, r12d
        call ft_join
        lea rbx, [nav_L_str_135]
        test eax, eax
        je nav_LBB0_296
        lea rdi, [ft_source]
        lea rsi, [rbp - 160]
        call ft_stat
        lea rbx, [nav_L_str_136]
        test rax, rax
        jne nav_LBB0_296
        mov rcx, qword[rbp - 56]
        add rcx, r15
        mov rax, qword[rbp - 160]
        lea rbx, [nav_L_str_136]
        cmp rax, qword[rcx]
        jne nav_LBB0_296
        mov rdx, rcx
        mov rax, qword[rbp - 152]
        mov ecx, dword[rcx + 12]
        lea rbx, [nav_L_str_136]
        cmp rax, rcx
        jne nav_LBB0_296
        mov ecx, dword[rdx + 8]
        lea rbx, [nav_L_str_136]
        cmp ecx, dword[rbp - 144]
        jne nav_LBB0_296
        test al, 1
        je nav_LBB0_178
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea rbx, [nav_L_str_137]
        je nav_LBB0_296
nav_LBB0_178:
        lea rdi, [ft_target]
        lea rsi, [rbp - 160]
        call ft_stat
        cmp rax, -3
        je nav_LBB0_291
        lea rbx, [nav_L_str_138]
        test rax, rax
        je nav_LBB0_296
        lea rbx, [nav_L_str_139]
        jmp nav_LBB0_296
nav_LBB0_181:
        mov rax, qword[batch.4]
        mov ecx, dword[batch.2]
        mov eax, dword[rax + 4*rcx]
        mov rsi, qword[nav_list]
        imul rax, rax, 24
        mov rdi, qword[rsi + rax + 24]
        mov r12d, dword[rsi + rax + 16]
        mov r13d, dword[rsi + rax + 20]
        cmp qword[batch.15], 0
        jne nav_LBB0_302
        test byte[batch.13], 1
        jne nav_LBB0_302
        mov r15, rdi
        lea r14, [rsi + rax]
        add r14, 16
        add rsi, 819236
        mov rdx, qword[r14 + 16]
        lea rdi, [source_path]
        call nav_join
        lea rbx, [nav_L_str_140]
        test eax, eax
        je nav_LBB0_189
        lea rdi, [source_path]
        lea rsi, [rbp - 160]
        call ft_stat
        lea rbx, [nav_L_str_141]
        test rax, rax
        jne nav_LBB0_189
        mov rax, qword[rbp - 160]
        lea rbx, [nav_L_str_141]
        cmp rax, qword[r14 + 8]
        jne nav_LBB0_189
        mov eax, dword[r14]
        lea rbx, [nav_L_str_141]
        cmp qword[rbp - 152], rax
        jne nav_LBB0_189
        mov ecx, dword[r14 + 4]
        lea rbx, [nav_L_str_141]
        cmp ecx, dword[rbp - 144]
        jne nav_LBB0_189
        test al, 1
        lea rbx, [nav_L_str_142]
        mov eax, 0
        cmove rbx, rax
nav_LBB0_189:
        mov rdi, r15
        jmp nav_LBB0_303
nav_LBB0_190:
        xor r12d, r12d
        xor r13d, r13d
        xor edi, edi
        lea rbx, [nav_L_str_127]
        jmp nav_LBB0_303
nav_LBB0_191:
        xor r12d, r12d
        xor r13d, r13d
        xor edi, edi
        lea rbx, [nav_L_str_120]
        jmp nav_LBB0_303
nav_LBB0_142:
        cmp edi, 3
        jl nav_LBB0_147
        mov eax, dword[client_width]
        mov ecx, -688
        add eax, ecx
        cdq
        push -2
        pop r8
        idiv r8d
        mov esi, eax
        lea ecx, [rsi + rbx]
        mov eax, dword[client_height]
        mov edx, -432
        add eax, edx
        cdq
        idiv r8d
        cmp edi, 5
        ja nav_LBB0_199
        lea edx, [rsi + rbx]
        add edx, -190
        cmp edx, 307
        ja nav_LBB0_199
        lea edx, [rax + r15]
        add edx, -199
        cmp edx, 20
        ja nav_LBB0_199
        add ecx, -191
        mov eax, ecx
        cwd
        mov cx, 6
        idiv cx
        cmp ax, 50
        push 50
        pop rcx
        cmovb ecx, eax
        movzx edi, cx
        jmp nav_LBB0_132
nav_LBB0_147:
        and dword[dialog], 0
        bt r14d, 10
        jb nav_LBB0_151
        cmp eax, 1900543
        ja nav_LBB0_192
        cmp ebx, 27
        mov r14, qword[rbp - 48]
        ja nav_LBB0_202
        push -1
        pop rdi
        jmp nav_LBB0_124
nav_LBB0_151:
        and dword[nav_direction], 0
        mov dword[dragging], 1
        mov dword[start_x], ebx
        mov dword[start_y], r15d
        xor edi, edi
        call nav_cursor
nav_LBB0_152:
        push 1
        pop rsi
        jmp nav_LBB0_153
nav_LBB0_192:
        cmp eax, 3211263
        ja nav_LBB0_205
        xor edi, edi
        cmp ebx, 24
        jb nav_LBB0_198
        mov eax, dword[client_width]
        lea ecx, [rax - 331]
        push 1
        pop rdi
        cmp ebx, ecx
        jl nav_LBB0_198
        lea ecx, [rax - 270]
        push 2
        pop rdi
        cmp ebx, ecx
        jl nav_LBB0_198
        lea ecx, [rax - 184]
        push 3
        pop rdi
        cmp ebx, ecx
        jl nav_LBB0_198
        add eax, -67
        xor edi, edi
        cmp ebx, eax
        setl dil
        xor edi, 5
nav_LBB0_198:
        call nav_order
        jmp nav_LBB0_152
nav_LBB0_199:
        add eax, r15d
        add eax, -232
        push 1
        pop rsi
        cmp eax, 22
        mov r14, qword[rbp - 48]
        ja nav_LBB0_154
        lea eax, [rcx - 323]
        cmp eax, 76
        ja nav_LBB0_227
        call nav_confirm
        jmp nav_LBB0_141
nav_LBB0_202:
        cmp ebx, 54
        ja nav_LBB0_215
        push 1
        pop rbx
        mov edi, ebx
        call history_move
nav_LBB0_204:
        mov esi, ebx
        jmp nav_LBB0_154
nav_LBB0_205:
        mov eax, dword[client_width]
        add eax, -16
        cmp ebx, eax
        jl nav_LBB0_210
        mov ecx, dword[client_height]
        lea edi, [rcx - 71]
        mov eax, edi
        cdq
        push 19
        pop rsi
        idiv esi
        sub ecx, edx
        add ecx, -22
        cmp r15d, ecx
        jge nav_LBB0_210
        mov ebx, edi
        mov dword[rbp - 56], eax
        call nav_track
        mov rcx, rdx
        test ecx, ecx
        sete dl
        bt r14d, 8
        setae sil
        or sil, dl
        mov r14, qword[rbp - 48]
        jne nav_LBB0_268
        mov rdx, rcx
        shr rdx, 32
        sub r15d, edx
        add r15d, -49
        setns dl
        cmp r15d, eax
        setl al
        test dl, al
        je nav_LBB0_267
        mov dword[dragging], 2
        mov dword[start_y], r15d
        jmp nav_LBB0_268
nav_LBB0_210:
        mov rcx, qword[nav_list]
        movsxd rsi, dword[rcx + 819224]
        lea eax, [r15 - 49]
        xor edx, edx
        push 19
        pop rdi
        div edi
        mov edi, eax
        add rdi, rsi
        cmp edi, dword[rcx + 819216]
        jge nav_LBB0_265
        mov ecx, dword[client_height]
        lea eax, [rcx - 71]
        cdq
        push 19
        pop rsi
        idiv esi
        neg edx
        lea eax, [rcx + rdx]
        add eax, -22
        cmp r15d, eax
        jge nav_LBB0_265
        mov qword[rbp - 56], rdi
        call kfm_modifiers
        mov rdi, qword[rbp - 56]
        bt r14d, 9
        jae nav_LBB0_245
        mov rcx, qword[nav_list]
        cmp byte[rcx + rdi + 786448], 0
        je nav_LBB0_245
        mov dword[rcx + 819220], edi
        jmp nav_LBB0_262
nav_LBB0_215:
        cmp ebx, 81
        ja nav_LBB0_229
        call parent_dir
        jmp nav_LBB0_141
nav_LBB0_217:
        push 6
nav_LBB0_218:
        pop rdi
        jmp nav_LBB0_220
nav_LBB0_219:
        cmp r15d, 1
        push 4
        pop rdi
        sbb edi, 0
nav_LBB0_220:
        call nav_start_edit
        jmp nav_LBB0_97
nav_LBB0_221:
        call parent_dir
        jmp nav_LBB0_97
nav_LBB0_222:
        call open_current
        jmp nav_LBB0_97
nav_LBB0_223:
        cmp edi, 47
        jne nav_LBB0_60
        mov esi, 4096
        lea rbx, [name_shortcut.edit_scratch]
        mov rdi, rbx
        call text_clip_read
        test rax, rax
        jle nav_LBB0_251
        mov rdi, rbx
        mov esi, eax
        push 1
        pop rbx
        mov edx, ebx
        call replace_text
nav_LBB0_226:
        mov r12d, ebx
        jmp nav_LBB0_98
nav_LBB0_227:
        add ecx, -411
        cmp ecx, 80
        ja nav_LBB0_154
        and dword[dialog], 0
        jmp nav_LBB0_154
nav_LBB0_229:
        mov eax, dword[client_width]
        add eax, -33
        cmp ebx, eax
        jge nav_LBB0_247
        push 1
        pop rbx
        mov edi, ebx
        call nav_start_edit
        jmp nav_LBB0_204
nav_LBB0_231:
        test ecx, ecx
        setne dl
        lea edi, [rax - 60]
        cmp edi, 6
        setb sil
        and sil, dl
        cmp sil, 1
        jne nav_LBB0_248
        call nav_order
        jmp nav_LBB0_97
nav_LBB0_233:
        mov r14d, ebx
        cmovb r14d, eax
        cmova ebx, eax
nav_LBB0_234:
        mov esi, ebx
        sub esi, r14d
        jbe nav_LBB0_236
        mov edi, r14d
        lea rax, [prompt]
        add rdi, rax
        call text_clip_push
        test rax, rax
        js nav_LBB0_252
nav_LBB0_236:
        cmp r15d, 45
        jne nav_LBB0_84
        mov dword[anchor], r14d
        mov dword[caret], ebx
        lea rdi, [nav_L_str_8]
        xor esi, esi
        xor edx, edx
        call replace_text
        jmp nav_LBB0_84
nav_LBB0_238:
        lea eax, [r14 - 32]
        cmp eax, 1114080
        setb al
        lea ecx, [r14 - 57344]
        cmp ecx, -2048
        setb cl
        and cl, al
        push 1
        pop rax
        mov r12d, eax
        cmp cl, 1
        jne nav_LBB0_98
        cmp r14d, 128
        jb nav_LBB0_242
        push 2
        pop rax
        cmp r14d, 2048
        jb nav_LBB0_242
        cmp r14d, 65536
        push 4
        pop rax
        sbb eax, 0
nav_LBB0_242:
        mov esi, eax
        mov rax, rsi
nav_LBB0_243:
        cmp rax, 1
        jbe nav_LBB0_258
        mov ecx, r14d
        and cl, 63
        or cl, -128
        mov byte[rbp + rax - 161], cl
        dec rax
        shr r14d, 6
        jmp nav_LBB0_243
nav_LBB0_245:
        test al, 4
        jne nav_LBB0_261
        and eax, 3
        mov esi, eax
        xor edx, edx
        call choose
        jmp nav_LBB0_262
nav_LBB0_247:
        call nav_refresh
        jmp nav_LBB0_141
nav_LBB0_248:
        cmp eax, 59
        je nav_LBB0_269
        cmp eax, 63
        jne nav_LBB0_270
        call nav_refresh
        jmp nav_LBB0_97
nav_LBB0_251:
        lea rax, [nav_L_str_67]
        jmp nav_LBB0_253
nav_LBB0_252:
        lea rax, [nav_L_str_66]
nav_LBB0_253:
        mov qword[edit_error], rax
        jmp nav_LBB0_97
nav_LBB0_254:
        call next_char
nav_LBB0_255:
        mov dword[anchor], eax
nav_LBB0_256:
        lea rdi, [nav_L_str_8]
        xor esi, esi
nav_LBB0_257:
        xor edx, edx
        call replace_text
        jmp nav_LBB0_97
nav_LBB0_258:
        cmp rsi, 1
        je nav_LBB0_277
        cmp esi, 2
        jne nav_LBB0_278
        mov eax, 192
        jmp nav_LBB0_279
nav_LBB0_261:
        mov rax, qword[nav_list]
        xor byte[rax + rdi + 786448], 1
        mov dword[rax + 819228], edi
        mov dword[rax + 819220], edi
nav_LBB0_262:
        call clock_ticks
        mov ecx, r14d
        shr ecx, 8
        mov rdx, qword[last_click]
        test rdx, rdx
        setne sil
        and sil, cl
        mov r8, qword[rbp - 56]
        cmp dword[last_row], r8d
        sete cl
        mov rdi, rax
        sub rdi, rdx
        cmp rdi, 45
        setl dl
        and dl, sil
        and dl, cl
        cmp dl, 1
        jne nav_LBB0_264
        and qword[last_click], 0
        call open_current
        jmp nav_LBB0_265
nav_LBB0_264:
        mov rcx, r8
        mov qword[last_click], rax
        mov dword[last_row], ecx
nav_LBB0_265:
        bt r14d, 9
        push 1
        pop rsi
        mov r14, qword[rbp - 48]
        jae nav_LBB0_154
        and qword[last_click], 0
        mov edi, ebx
        mov esi, r15d
        call nav_popup
        jmp nav_LBB0_141
nav_LBB0_267:
        mov eax, ebx
        cdq
        push -19
        pop rsi
        idiv esi
        test r15d, r15d
        mov rdx, qword[nav_list]
        cmovns eax, dword[rbp - 56]
        add eax, dword[rdx + 819224]
        cmp eax, ecx
        mov esi, ecx
        cmovl esi, eax
        or eax, ecx
        mov eax, 0
        cmovs esi, eax
        mov dword[rdx + 819224], esi
nav_LBB0_268:
        and qword[last_click], 0
        jmp nav_LBB0_141
nav_LBB0_269:
        push 9
        pop rdi
        jmp nav_LBB0_81
nav_LBB0_270:
        test ecx, ecx
        sete cl
        lea edx, [r14 - 1]
        cmp edx, 26
        setae dl
        test dl, cl
        jne nav_LBB0_280
        cmp eax, 19
        je nav_LBB0_391
        cmp eax, 38
        je nav_LBB0_390
        cmp eax, 30
        jne nav_LBB0_293
        mov rcx, qword[nav_list]
        xor edx, edx
nav_LBB0_275:
        movsxd rsi, dword[rcx + 819216]
        cmp rdx, rsi
        jge nav_LBB0_293
        mov byte[rcx + rdx + 786448], 1
        inc rdx
        jmp nav_LBB0_275
nav_LBB0_277:
        xor eax, eax
        jmp nav_LBB0_279
nav_LBB0_278:
        xor eax, eax
        cmp esi, 3
        setne al
        or eax, 14
        shl eax, 4
nav_LBB0_279:
        or eax, r14d
        mov byte[rbp - 160], al
        lea rdi, [rbp - 160]
        jmp nav_LBB0_257
nav_LBB0_280:
        cmp r14d, 32
        setb al
        cmp r14d, 127
        sete cl
        or cl, al
        push 1
        pop rax
        mov r12d, eax
        jne nav_LBB0_98
        mov edi, r14d
        call nav_fold
        mov dword[rbp - 56], eax
        mov rax, qword[nav_list]
        mov ebx, dword[rax + 819216]
        mov qword[rbp - 80], rax
        mov r14d, dword[rax + 819220]
        lea ecx, [rbx - 1]
        test r15d, r15d
        push 1
        pop rax
        cmove ecx, eax
        mov dword[rbp - 72], ecx
        xor r15d, r15d
        test ebx, ebx
        mov r13d, 0
        cmovg r13d, ebx
        push 63
        pop r12
nav_LBB0_282:
        cmp r15d, r13d
        je nav_LBB0_395
        add r14d, dword[rbp - 72]
        mov eax, r14d
        cdq
        idiv ebx
        mov r14d, edx
        movsxd rax, edx
        imul rax, rax, 24
        mov rcx, qword[rbp - 80]
        mov rax, qword[rcx + rax + 32]
        movzx edi, byte[rax]
        test dil, dil
        jns nav_LBB0_286
        lea ecx, [rdi + 11]
        cmp cl, -51
        jae nav_LBB0_287
nav_LBB0_285:
        xor edi, edi
nav_LBB0_286:
        call nav_fold
        inc r15d
        cmp eax, dword[rbp - 56]
        jne nav_LBB0_282
        jmp nav_LBB0_394
nav_LBB0_287:
        cmp dil, -16
        push 3
        pop rcx
        sbb ecx, 0
        cmp dil, -32
        push 1
        pop rdx
        cmovb ecx, edx
        mov esi, r12d
        shr esi, cl
        and esi, edi
        xor edx, edx
        mov edi, esi
nav_LBB0_288:
        cmp ecx, edx
        je nav_LBB0_286
        movzx esi, byte[rax + rdx + 1]
        mov r8d, esi
        and r8d, -64
        cmp r8d, 128
        jne nav_LBB0_285
        shl edi, 6
        and esi, 63
        or edi, esi
        inc rdx
        jmp nav_LBB0_288
nav_LBB0_291:
        mov dword[batch.10], r13d
        mov eax, dword[batch.2]
        inc eax
        cmp eax, dword[batch.1]
        jne nav_LBB0_295
        cmp r13d, dword[ft_used]
        lea rbx, [nav_L_str_122]
        mov eax, 0
        cmove rbx, rax
        jmp nav_LBB0_296
nav_LBB0_293:
        lea ecx, [rax - 45]
        cmp ecx, 1
        ja nav_LBB0_392
        xor edi, edi
        cmp eax, 45
        sete dil
        call nav_stage
        push 1
        pop r12
        jmp nav_LBB0_98
nav_LBB0_295:
        xor ebx, ebx
nav_LBB0_296:
        test rbx, rbx
        jne nav_LBB0_299
        test byte[batch.3], 1
        je nav_LBB0_299
        lea rdi, [source_path]
        lea rsi, [ft_source]
        call ft_append
        lea rdi, [dest_path]
        lea rsi, [ft_target]
        call ft_append
        jmp nav_LBB0_301
nav_LBB0_299:
        test rbx, rbx
        je nav_LBB0_301
        xor r12d, r12d
        xor r13d, r13d
        xor edi, edi
        jmp nav_LBB0_303
nav_LBB0_301:
        mov eax, dword[batch.9]
        mov rcx, qword[transfer]
        mov rdi, qword[rcx + rax]
        mov r13d, dword[rcx + rax + 8]
        mov r12d, dword[rcx + rax + 12]
nav_LBB0_302:
        xor ebx, ebx
nav_LBB0_303:
        mov al, byte[batch.3]
        mov r15d, r12d
        and r15d, 16
        test rbx, rbx
        jne nav_LBB0_318
        test al, 1
        je nav_LBB0_318
        test r15d, r15d
        je nav_LBB0_318
        mov al, byte[batch.13]
        mov r14d, dword[batch.0]
        cmp r14d, 10
        setne cl
        or cl, al
        test cl, 1
        jne nav_LBB0_309
        mov r14, rdi
        call cross_volume
        test eax, eax
        je nav_LBB0_317
        mov r14d, dword[batch.0]
        mov al, byte[batch.13]
nav_LBB0_309:
        xor edi, edi
        cmp r14d, 10
        setne dil
        add edi, 29
        cmp r14d, 2
        push 26
        pop rcx
        cmove edi, ecx
        cmp edi, 30
        lea rbx, [dest_path]
        mov ecx, 0
        cmove rbx, rcx
        mov rcx, qword[batch.16]
        test al, 1
        je nav_LBB0_311
        push 27
        pop rdi
        xor esi, esi
        xor edx, edx
        jmp nav_LBB0_312
nav_LBB0_311:
        lea rsi, [source_path]
        mov rdx, rbx
nav_LBB0_312:
        call kfm_mutate
        mov r12, qword[rbp - 48]
        push 15
        pop r13
        mov cl, byte[batch.13]
        test cl, cl
        jne nav_LBB0_315
        cmp rax, -16
        jne nav_LBB0_315
        movzx eax, byte[batch.14]
        xor eax, 1
        mov byte[batch.14], 1
        jmp nav_LBB0_375
nav_LBB0_315:
        test rax, rax
        jle nav_LBB0_332
        dec rax
        cmp byte[batch.14], 0
        mov byte[batch.14], 0
        mov byte[batch.13], 1
        mov qword[batch.11], rax
        push 1
        pop rax
        jne nav_LBB0_375
        jmp nav_LBB0_360
nav_LBB0_317:
        mov al, byte[batch.3]
        mov rdi, r14
nav_LBB0_318:
        test rbx, rbx
        jne nav_LBB0_348
        test al, 1
        je nav_LBB0_348
        test r15d, r15d
        jne nav_LBB0_348
        cmp rdi, 16385
        jb nav_LBB0_348
        mov r14, qword[batch.15]
        test r14, r14
        setne al
        mov ecx, dword[batch.0]
        cmp ecx, 2
        sete dl
        or dl, al
        jne nav_LBB0_326
        mov al, 1
        cmp ecx, 10
        jne nav_LBB0_348
        mov qword[rbp - 64], rdi
        call cross_volume
        test eax, eax
        je nav_LBB0_347
        mov r14, qword[batch.15]
        mov rdi, qword[rbp - 64]
nav_LBB0_326:
        test r14, r14
        je nav_LBB0_339
nav_LBB0_327:
        mov qword[rbp - 64], rdi
        mov r15, rdi
        sub r15, qword[batch.11]
        mov eax, 16384
        cmp r15, rax
        cmovae r15, rax
        dec r14
        push 5
        pop rdi
        mov rsi, r14
        lea rdx, [read_buffer]
        mov rcx, r15
        xor r8d, r8d
        call native_call
        lea rbx, [nav_L_str_146]
        test rax, rax
        jle nav_LBB0_368
        mov r14, rax
        lea rbx, [nav_L_str_146]
        cmp rax, r15
        ja nav_LBB0_368
        mov rcx, qword[batch.16]
        push 7
        pop rdi
        lea rsi, [read_buffer]
        mov rdx, r14
        call kfm_stream
        lea rbx, [nav_L_str_147]
        test rax, rax
        jne nav_LBB0_368
        add r14, qword[batch.11]
        mov qword[batch.11], r14
        cmp r14, qword[rbp - 64]
        jae nav_LBB0_367
nav_LBB0_331:
        xor ebx, ebx
        jmp nav_LBB0_368
nav_LBB0_332:
        cmp rax, -6
        setne dl
        or cl, dl
        jne nav_LBB0_334
        cmp r14d, 10
        push 10
        pop rdi
        push 3
        pop rax
        cmove edi, eax
        cmp r14d, 2
        push 4
        pop rax
        cmove edi, eax
        mov rcx, qword[batch.16]
        lea rsi, [source_path]
        mov rdx, rbx
        call kfm_mutate
nav_LBB0_334:
        lea rcx, [rax + 15]
        cmp rcx, 1
        ja nav_LBB0_343
        cmp rax, -14
        mov dword[batch.12], 1
        lea rbx, [nav_L_str_129]
        lea rcx, [nav_L_str_128]
        cmove rbx, rcx
nav_LBB0_336:
        mov byte[batch.14], 0
        test rax, rax
        je nav_LBB0_338
        cmp dword[batch.12], 0
        je nav_LBB0_372
nav_LBB0_338:
        mov byte[batch.13], 0
        and qword[batch.11], 0
        jmp nav_LBB0_372
nav_LBB0_339:
        mov rax, rdi
        shr rax, 32
        lea rbx, [nav_L_str_143]
        jne nav_LBB0_368
        mov r15, rdi
        push 4
        pop rdi
        lea rsi, [source_path]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rbx, [nav_L_str_144]
        test rax, rax
        js nav_LBB0_368
        mov r14, rax
        mov rcx, qword[batch.16]
        push 6
        pop rdi
        lea rsi, [dest_path]
        push 1
        pop rdx
        call kfm_stream
        test rax, rax
        je nav_LBB0_380
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rbx, [nav_L_str_145]
        jmp nav_LBB0_368
nav_LBB0_343:
        lea rbx, [nav_L_str_130]
        cmp rax, -12
        je nav_LBB0_336
        test rax, rax
        je nav_LBB0_378
        cmp rax, -4
        jne nav_LBB0_379
        lea rbx, [nav_L_str_131]
        jmp nav_LBB0_336
nav_LBB0_347:
        mov al, byte[batch.3]
nav_LBB0_348:
        test rbx, rbx
        jne nav_LBB0_371
        test al, 1
        push 15
        pop r13
        je nav_LBB0_372
        mov eax, dword[batch.0]
        push 4
        pop rdi
        cmp eax, 2
        je nav_LBB0_354
        cmp eax, 10
        jne nav_LBB0_353
        push 3
        pop rdi
        jmp nav_LBB0_354
nav_LBB0_353:
        shr r15d, 1
        or r15d, 2
        mov edi, r15d
nav_LBB0_354:
        cmp eax, 11
        lea rdx, [dest_path]
        mov eax, 0
        cmove rdx, rax
        mov rcx, qword[batch.16]
        lea rsi, [source_path]
        call kfm_mutate
        cmp rax, -4
        lea rbx, [nav_L_str_133]
        lea rcx, [nav_L_str_131]
        cmove rbx, rcx
        test rax, rax
        jne nav_LBB0_373
nav_LBB0_355:
        mov al, byte[batch.7]
        cmp al, 1
        jne nav_LBB0_357
        mov ecx, dword[batch.10]
        mov dword[batch.9], ecx
nav_LBB0_357:
        mov ecx, dword[batch.2]
        inc ecx
        mov dword[batch.2], ecx
        cmp ecx, dword[batch.1]
        mov r12, qword[rbp - 48]
        jne nav_LBB0_360
        cmp dword[batch.8], 0
        je nav_LBB0_361
        mov dword[dialog], 7
        jmp nav_LBB0_366
nav_LBB0_360:
        call repaint_due
        jmp nav_LBB0_375
nav_LBB0_361:
        cmp byte[batch.3], 1
        jne nav_LBB0_363
        xor edi, edi
        call end_batch
        jmp nav_LBB0_366
nav_LBB0_363:
        test al, al
        je nav_LBB0_365
        mov rax, qword[transfer]
        mov eax, dword[rax + 20]
        mov dword[batch.9], eax
nav_LBB0_365:
        mov byte[batch.3], 1
        and dword[batch.2], 0
        call clock_ticks
        mov qword[batch.17], rax
nav_LBB0_366:
        push 1
        pop rax
        jmp nav_LBB0_375
nav_LBB0_367:
        mov rsi, qword[batch.15]
        dec rsi
        push 5
        pop rdi
        lea rdx, [read_buffer]
        push 1
        pop rcx
        xor r8d, r8d
        call native_call
        lea rbx, [nav_L_str_148]
        test rax, rax
        je nav_LBB0_381
nav_LBB0_368:
        test rbx, rbx
        jne nav_LBB0_371
        cmp qword[batch.15], 0
        push 15
        pop r13
        je nav_LBB0_372
        call repaint_due
        jmp nav_LBB0_374
nav_LBB0_371:
        push 15
        pop r13
nav_LBB0_372:
        test rbx, rbx
        je nav_LBB0_355
nav_LBB0_373:
        mov rdi, rbx
        call end_batch
        push 1
        pop rax
nav_LBB0_374:
        mov r12, qword[rbp - 48]
nav_LBB0_375:
        or r12d, eax
nav_LBB0_376:
        test r12d, r12d
        je nav_LBB0_7
        call nav_draw
        jmp nav_LBB0_7
nav_LBB0_378:
        xor ebx, ebx
        jmp nav_LBB0_336
nav_LBB0_379:
        lea rbx, [nav_L_str_132]
        jmp nav_LBB0_336
nav_LBB0_380:
        inc r14
        mov qword[batch.15], r14
        mov rdi, r15
        jmp nav_LBB0_327
nav_LBB0_381:
        mov eax, r13d
        shl rax, 8
        mov edx, r12d
        or rdx, rax
        cmp dword[batch.0], 10
        jne nav_LBB0_385
        mov rax, qword[batch.15]
        dec rax
        mov rcx, qword[batch.16]
        lea rdi, [source_path]
        mov rsi, rdx
        mov rdx, rax
        call kfm_move_stream
        lea rbx, [nav_L_str_131]
        cmp rax, -4
        je nav_LBB0_368
        cmp rax, -12
        jne nav_LBB0_388
        lea rbx, [nav_L_str_149]
        jmp nav_LBB0_368
nav_LBB0_385:
        mov rcx, qword[batch.16]
        push 24
        pop rdi
        lea rsi, [source_path]
        call kfm_stream
        test rax, rax
        je nav_LBB0_387
        cmp rax, -4
        lea rbx, [nav_L_str_151]
        lea rax, [nav_L_str_131]
        cmove rbx, rax
        jmp nav_LBB0_368
nav_LBB0_387:
        xor edi, edi
        call close_stream
        jmp nav_LBB0_331
nav_LBB0_388:
        lea rbx, [nav_L_str_150]
        test rax, rax
        js nav_LBB0_368
        and qword[batch.15], 0
        and qword[batch.11], 0
        xor ecx, ecx
        test rax, rax
        setne cl
        mov dword[batch.12], ecx
        lea rcx, [nav_L_str_128]
        cmovne rax, rcx
        mov rbx, rax
        jmp nav_LBB0_368
nav_LBB0_390:
        push 1
        pop rbx
        mov edi, ebx
        call nav_start_edit
        jmp nav_LBB0_226
nav_LBB0_391:
        push 5
        jmp nav_LBB0_218
nav_LBB0_392:
        push 1
        pop r12
        cmp eax, 47
        jne nav_LBB0_98
        call begin_paste
        jmp nav_LBB0_97
nav_LBB0_394:
        mov edi, r14d
        xor esi, esi
        xor edx, edx
        call choose
nav_LBB0_395:
        push 1
        pop rax
        mov r12d, eax
        push 15
        pop r13
        jmp nav_LBB0_98
nav_LBB0_396:
        push 1
        pop rdi
        call close_stream
nav_LBB0_397:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
configure:
        push rbp
        mov rbp, rsp
        mov edi, 1972304
        add rdi, qword[nav_store]
        lea rsi, [nav_L_str_3]
        mov edx, 4096
        call config
        mov edi, 1976400
        add rdi, qword[nav_store]
        lea rsi, [nav_L_str_4]
        mov edx, 8192
        pop rbp
        jmp config
nav_visit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov r12, qword[nav_store]
        xor r13d, r13d
        cmp qword[nav_list], r12
        sete cl
        movzx r15d, byte[rdi]
        lea rbx, [nav_L_str_5]
        test r15d, r15d
        je nav_LBB2_99
        mov r14, rdi
        cmp r15d, 47
        jne nav_LBB2_2
nav_LBB2_5:
        mov byte[rbp - 80], cl
        mov dword[rbp - 52], esi
        mov rdi, r14
        call nav_length
        xor r15d, r15d
        cmp eax, 4095
        jg nav_LBB2_99
        mov al, byte[rbp - 80]
        mov r13b, al
        imul rbx, r13, 823336
        lea rax, [r12 + rbx]
        mov qword[rbp - 48], rax
        lea r15, [rax + 819236]
        mov rdi, r15
        mov rsi, r14
        call copy_path
        mov qword[rbp - 64], r15
        mov rdi, r15
        call nav_length
        mov eax, eax
        lea rcx, [rbx + r12]
        add rcx, 819235
nav_LBB2_7:
        cmp eax, 2
        jl nav_LBB2_11
        cmp byte[rcx + rax], 47
        jne nav_LBB2_11
        cmp byte[rcx + rax - 1], 58
        je nav_LBB2_11
        mov byte[rcx + rax], 0
        dec rax
        jmp nav_LBB2_7
nav_LBB2_2:
        mov eax, r15d
        and al, -4
        xor r15d, r15d
        cmp al, 48
        jne nav_LBB2_99
        cmp byte[r14 + 1], 58
        jne nav_LBB2_99
        cmp byte[r14 + 2], 47
        je nav_LBB2_5
        jmp nav_LBB2_99
nav_LBB2_11:
        xor r15d, r15d
        push 4
        pop rdi
        mov rsi, qword[rbp - 64]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 72], rax
        test rax, rax
        js nav_LBB2_12
        mov rbx, qword[rbp - 48]
        mov rdi, rbx
        call release_pool
        and dword[rbx + 819232], 0
        and dword[rbx + 819216], 0
        lea rax, [rbx + 16]
        mov qword[rbp - 104], rax
        xor eax, eax
        lea r14, [read_buffer]
nav_LBB2_15:
        test eax, eax
        jne nav_LBB2_55
        mov r8d, 16384
        push 13
        pop rdi
        push 105
        pop rsi
        mov rdx, qword[rbp - 72]
        mov rcx, r14
        call native_call
        cmp rax, 16384
        ja nav_LBB2_18
        mov rcx, rax
        and eax, 1023
        jne nav_LBB2_18
        test rcx, rcx
        je nav_LBB2_55
        shr rcx, 10
        xor r15d, r15d
        lea r9, [read_buffer+24]
        lea rbx, [read_buffer+16]
        mov r8, qword[rbp - 48]
        mov qword[rbp - 112], rcx
nav_LBB2_21:
        cmp r15d, ecx
        jae nav_LBB2_14
        cmp dword[r8 + 819216], 32768
        je nav_LBB2_23
        mov r15d, r15d
        mov rax, r15
        shl rax, 10
        lea r8, [r14 + rax]
        cmp byte[rax + r14 + 32], 0
        mov qword[rbp - 80], r9
        mov qword[rbp - 120], r8
        je nav_LBB2_26
        add r14, rax
        add r14, 32
        jmp nav_LBB2_37
nav_LBB2_26:
        xor eax, eax
nav_LBB2_27:
        cmp rax, 8
        je nav_LBB2_28
        mov cl, byte[rbx + rax]
        cmp cl, 32
        je nav_LBB2_30
        mov byte[rbp + rax - 93], cl
        inc rax
        jmp nav_LBB2_27
nav_LBB2_28:
        push 8
        pop rax
nav_LBB2_30:
        cmp byte[r8 + 24], 32
        je nav_LBB2_36
        mov ecx, eax
        lea rdx, [rcx + rbp]
        add rdx, -92
        mov byte[rdx - 1], 46
        add eax, 4
        xor esi, esi
nav_LBB2_32:
        cmp rsi, 3
        je nav_LBB2_36
        mov dil, byte[r9 + rsi]
        cmp dil, 32
        je nav_LBB2_35
        mov byte[rdx + rsi], dil
        inc rsi
        jmp nav_LBB2_32
nav_LBB2_35:
        lea eax, [rcx + rsi]
        inc eax
nav_LBB2_36:
        mov eax, eax
        mov byte[rbp + rax - 93], 0
        lea r14, [rbp - 93]
nav_LBB2_37:
        mov rdi, r14
        mov esi, 984
        call ft_length
        cmp eax, 984
        mov r8, qword[rbp - 48]
        je nav_LBB2_53
        mov r12d, eax
        inc r12d
        cmp r12d, dword[r8 + 8]
        jbe nav_LBB2_39
        mov r13d, dword[name_blocks]
        lea rcx, [name_owner]
        xor eax, eax
nav_LBB2_41:
        cmp r13, rax
        je nav_LBB2_45
        cmp qword[rcx], 0
        je nav_LBB2_44
        inc rax
        add rcx, 8
        jmp nav_LBB2_41
nav_LBB2_39:
        mov r13, qword[r8]
        jmp nav_LBB2_49
nav_LBB2_45:
        cmp r13d, 1024
        je nav_LBB2_53
        lea edi, [r13 + 1]
        call resize_names
        mov r8, qword[rbp - 48]
        test eax, eax
        je nav_LBB2_53
        mov rax, r13
        jmp nav_LBB2_48
nav_LBB2_44:
        mov r13d, eax
nav_LBB2_48:
        lea rcx, [name_owner]
        mov qword[rcx + 8*rax], r8
        shl r13d, 16
        add r13, qword[name_base]
        mov qword[r8], r13
        mov dword[r8 + 8], 65536
nav_LBB2_49:
        mov eax, r12d
        xor ecx, ecx
nav_LBB2_50:
        cmp rax, rcx
        je nav_LBB2_52
        mov dl, byte[r14 + rcx]
        mov byte[r13 + rcx], dl
        inc rcx
        jmp nav_LBB2_50
nav_LBB2_52:
        add qword[r8], rax
        sub dword[r8 + 8], r12d
        test r13, r13
        je nav_LBB2_53
        movsxd rax, dword[r8 + 819216]
        imul rcx, rax, 24
        mov rdi, qword[rbp - 120]
        mov edx, dword[rdi]
        mov esi, dword[rdi + 28]
        mov rdi, qword[rdi + 8]
        mov r9, qword[rbp - 104]
        mov dword[r9 + rcx], edx
        mov dword[r9 + rcx + 4], esi
        mov qword[r9 + rcx + 8], rdi
        mov qword[r9 + rcx + 16], r13
        lea ecx, [rax + 1]
        mov dword[r8 + 819216], ecx
        mov byte[r8 + rax + 786448], 0
        inc r15d
        mov eax, 1024
        add rbx, rax
        mov r9, qword[rbp - 80]
        add r9, rax
        lea r14, [read_buffer]
        mov rcx, qword[rbp - 112]
        jmp nav_LBB2_21
nav_LBB2_53:
        mov dword[r8 + 819232], 1
        push 1
        pop rax
        lea r14, [read_buffer]
        jmp nav_LBB2_15
nav_LBB2_14:
        mov eax, dword[r8 + 819232]
        jmp nav_LBB2_15
nav_LBB2_23:
        mov dword[r8 + 819232], 1
        push 1
        pop rax
        jmp nav_LBB2_15
nav_LBB2_55:
        xor r15d, r15d
        push 6
        pop rdi
        mov rsi, qword[rbp - 72]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, qword[rbp - 48]
        cmp dword[rdi + 819232], 0
        je nav_LBB2_58
        cmp dword[rdi + 819216], 0
        sete al
        mov r14, qword[nav_list]
        test r14, r14
        setne cl
        test al, cl
        je nav_LBB2_59
        lea rbx, [nav_L_str_7]
        jmp nav_LBB2_99
nav_LBB2_12:
        lea rbx, [nav_L_str_1]
        jmp nav_LBB2_99
nav_LBB2_18:
        xor r15d, r15d
        push 6
        pop rdi
        mov rsi, qword[rbp - 72]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, qword[rbp - 48]
        call release_pool
        call trim_names
        lea rbx, [nav_L_str_6]
        jmp nav_LBB2_99
nav_LBB2_58:
        mov r14, qword[nav_list]
nav_LBB2_59:
        call arrange
        test r14, r14
        sete al
        mov r11d, dword[rbp - 52]
        test r11d, r11d
        sete cl
        or cl, al
        jne nav_LBB2_67
        mov rax, qword[nav_store]
        movsxd rcx, dword[nav_page]
        imul rcx, rcx, 5088
        lea r15, [rax + rcx]
        add r15, 1646672
        lea rsi, [r14 + 819236]
        mov rdi, r15
        call copy_path
        mov rcx, qword[r14 + 819220]
        movsxd rax, dword[r14 + 819220]
        mov qword[r15 + 5080], rcx
        cmp dword[r14 + 819216], 0
        je nav_LBB2_61
        imul rax, rax, 24
        mov rax, qword[r14 + rax + 32]
        jmp nav_LBB2_63
nav_LBB2_61:
        lea rax, [nav_L_str_8]
nav_LBB2_63:
        xor ecx, ecx
        mov r11d, dword[rbp - 52]
nav_LBB2_64:
        mov dl, byte[rax + rcx]
        test dl, dl
        je nav_LBB2_66
        mov byte[r15 + rcx + 4096], dl
        inc rcx
        jmp nav_LBB2_64
nav_LBB2_66:
        mov byte[r15 + rcx + 4096], 0
nav_LBB2_67:
        test r14, r14
        sete al
        test r11d, r11d
        setle cl
        or cl, al
        jne nav_LBB2_75
        lea rdi, [r14 + 819236]
        mov rsi, qword[rbp - 64]
        call nav_cmp
        mov r11d, dword[rbp - 52]
        test eax, eax
        je nav_LBB2_75
        mov eax, dword[nav_page]
        cmp eax, 63
        jne nav_LBB2_73
        mov edx, 1646672
        add rdx, qword[nav_store]
        xor r8d, r8d
        push 64
        pop rax
        mov r9d, 5088
nav_LBB2_71:
        cmp r8, 320544
        je nav_LBB2_74
        lea rdi, [rdx + r8]
        lea rsi, [rdi + r9]
        mov ecx, 5088
        rep movsb
        add r8, r9
        jmp nav_LBB2_71
nav_LBB2_73:
        lea ecx, [rax + 1]
        mov dword[nav_page], ecx
        add eax, 2
nav_LBB2_74:
        mov dword[nav_pages], eax
nav_LBB2_75:
        test r14, r14
        sete al
        mov r10, qword[rbp - 48]
        and qword[r10 + 819220], 0
        test r11d, r11d
        setne cl
        or cl, al
        jne nav_LBB2_82
        lea rdi, [r14 + 819236]
        mov rsi, qword[rbp - 64]
        call nav_cmp
        mov rdx, qword[rbp - 48]
        test eax, eax
        jne nav_LBB2_81
        mov rcx, qword[r14 + 819220]
        movsxd rax, dword[r14 + 819220]
        mov qword[rdx + 819220], rcx
        cmp dword[r14 + 819216], 0
        je nav_LBB2_81
        imul rax, rax, 24
        mov rdi, qword[r14 + rax + 32]
        mov qword[nav_list], rdx
        test rdi, rdi
        je nav_LBB2_79
        call nav_find
        mov r15d, eax
        jmp nav_LBB2_83
nav_LBB2_82:
        mov qword[nav_list], r10
        push -1
        pop r15
        test r14, r14
        jne nav_LBB2_83
        jmp nav_LBB2_84
nav_LBB2_81:
        mov qword[nav_list], rdx
nav_LBB2_79:
        push -1
        pop r15
nav_LBB2_83:
        mov rdi, r14
        call release_pool
        mov r10, qword[rbp - 48]
nav_LBB2_84:
        mov eax, dword[name_blocks]
        shl rax, 16
        lea rcx, [name_owner]
        xor edx, edx
nav_LBB2_85:
        cmp rax, rdx
        je nav_LBB2_96
        cmp qword[rcx], 0
        jne nav_LBB2_88
        add rdx, 65536
        add rcx, 8
        jmp nav_LBB2_85
nav_LBB2_88:
        test rdx, rdx
        je nav_LBB2_96
        mov rcx, qword[r10]
        mov rsi, qword[name_base]
        sub rcx, rsi
        sub rcx, rdx
        xor edi, edi
        test rcx, rcx
        mov r8d, 0
        cmovg r8, rcx
nav_LBB2_90:
        cmp r8, rdi
        je nav_LBB2_91
        mov r9b, byte[rsi + rdx]
        mov byte[rsi], r9b
        inc rdi
        inc rsi
        jmp nav_LBB2_90
nav_LBB2_91:
        mov edi, dword[r10 + 819216]
        xor esi, esi
        test edi, edi
        cmovle edi, esi
        imul rdi, rdi, 24
        mov r8, rdx
        neg r8
nav_LBB2_92:
        cmp rdi, rsi
        je nav_LBB2_93
        add qword[r10 + rsi + 32], r8
        add rsi, 24
        jmp nav_LBB2_92
nav_LBB2_93:
        sub qword[r10], rdx
        lea rdx, [name_owner]
        xor esi, esi
nav_LBB2_94:
        cmp rax, rsi
        je nav_LBB2_96
        mov edi, esi
        and edi, -65536
        cmp rcx, rdi
        mov edi, 0
        cmovg rdi, r10
        mov qword[rdx], rdi
        add rdx, 8
        add rsi, 65536
        jmp nav_LBB2_94
nav_LBB2_96:
        call trim_names
        test r15d, r15d
        jns nav_LBB2_98
        mov rax, qword[rbp - 48]
        mov r15d, dword[rax + 819220]
nav_LBB2_98:
        xor ebx, ebx
        mov edi, r15d
        xor esi, esi
        xor edx, edx
        call choose
        and qword[last_click], 0
        push 1
        pop r15
nav_LBB2_99:
        mov qword[status], rbx
        mov eax, r15d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
nav_LCPI3_0:
        dd 4294966966
        dd 4294967027
        dd 4294967113
        dd 4294967230
nav_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rax, 107374182403
        mov qword[rbp - 80], rax
        mov edx, dword[client_width]
        movd xmm0, edx
        pshufd xmm0, xmm0, 0
        paddd xmm0, dqword[nav_LCPI3_0]
        movdqu dqword[rbp - 72], xmm0
        mov ecx, dword[client_height]
        xor r13d, r13d
        xor edi, edi
        xor esi, esi
        mov r8d, 15527148
        call rect
        push 7
        pop rbx
        lea r14, [nav_L_str_8]
        push 4
        pop r15
        push 25
        pop r12
nav_LBB3_1:
        cmp ebx, 88
        je nav_LBB3_2
        lea edi, [rbx - 4]
        mov esi, r15d
        mov edx, r12d
        mov rcx, r14
        call nav_button
        lea edx, [r13 + 2]
        mov edi, ebx
        push 6
        pop rsi
        call nav_icon
        inc r13d
        add ebx, 27
        jmp nav_LBB3_1
nav_LBB3_2:
        mov eax, -130
        add eax, dword[client_width]
        cdq
        push 6
        pop rcx
        idiv ecx
        mov edx, 819236
        add rdx, qword[nav_list]
        xor r8d, r8d
        cmp dword[dialog], 1
        sete r8b
        lea rcx, [prompt]
        cmovne rcx, rdx
        push 86
        pop rdi
        push 4
        pop rbx
        mov esi, ebx
        mov edx, eax
        call nav_entry_box
        mov edi, dword[client_width]
        add edi, -33
        lea rcx, [nav_L_str_15]
        push 30
        pop rdx
        mov esi, ebx
        call nav_button
        mov edx, dword[client_width]
        xor r15d, r15d
        push 29
        pop rsi
        push 20
        pop rcx
        xor edi, edi
        mov r8d, 14280175
        call rect
        lea r13, [nav_draw.labels.rel]
        push 35
        pop r12
nav_LBB3_3:
        cmp r15, 6
        je nav_LBB3_4
        cmp r15, 5
        jne nav_LBB3_15
        mov ebx, dword[client_width]
        add ebx, -16
        jmp nav_LBB3_16
nav_LBB3_15:
        mov ebx, dword[rbp + 4*r15 - 76]
nav_LBB3_16:
        mov r14d, dword[rbp + 4*r15 - 80]
        lea edi, [rbx - 2]
        push 29
        pop rsi
        push 1
        pop rdx
        push 20
        pop rcx
        mov r8d, 11581631
        call rect
        movsxd rcx, dword[r13]
        lea rax, [nav_draw.labels.rel]
        add rcx, rax
        mov edi, r14d
        mov esi, r12d
        push 10
        pop rdx
        mov r8d, 2107440
        call nav_text
        mov eax, dword[sorting]
        cmp r15, rax
        jne nav_LBB3_18
        add ebx, -10
        cmp dword[nav_reverse], 0
        lea rcx, [nav_L_str_16]
        lea rax, [nav_L_str_17]
        cmove rcx, rax
        mov edi, ebx
        mov esi, r12d
        push 1
        pop rdx
        mov r8d, 14720
        call nav_text
nav_LBB3_18:
        inc r15
        add r13, 4
        jmp nav_LBB3_3
nav_LBB3_4:
        mov r8d, dword[client_width]
        add r8d, -16
        mov r12d, dword[client_height]
        lea eax, [r12 - 71]
        push 19
        pop rcx
        cdq
        idiv ecx
        neg edx
        lea ecx, [r12 + rdx]
        add ecx, -71
        xor ebx, ebx
        push 49
        pop rsi
        xor edi, edi
        mov edx, r8d
        mov r8d, 16777215
        call rect
        mov rax, qword[nav_list]
        mov ecx, dword[rax + 819216]
        test ecx, ecx
        cmovle ecx, ebx
        imul rcx, rcx, 24
        xor edx, edx
nav_LBB3_5:
        cmp rcx, rbx
        je nav_LBB3_6
        bt dword[rax + rbx + 16], 4
        adc edx, 0
        add rbx, 24
        jmp nav_LBB3_5
nav_LBB3_6:
        mov dword[rbp - 48], edx
        xor esi, esi
nav_LBB3_7:
        lea eax, [r12 - 71]
        cdq
        push 19
        pop rcx
        idiv ecx
        cmp esi, eax
        jge nav_LBB3_9
        mov r15, qword[nav_list]
        movsxd rax, dword[r15 + 819224]
        movsxd rbx, esi
        add rbx, rax
        cmp ebx, dword[r15 + 819216]
        jge nav_LBB3_9
        mov qword[rbp - 56], rsi
        imul r13d, esi, 19
        cmp byte[r15 + rbx + 786448], 0
        lea r14d, [r13 + 49]
        mov r12d, 16777215
        mov eax, 1382686
        cmove r12d, eax
        je nav_LBB3_22
        mov edx, dword[client_width]
        add edx, -16
        xor edi, edi
        mov esi, r14d
        mov r8d, 3303841
        call rect
nav_LBB3_22:
        cmp ebx, dword[r15 + 819220]
        jne nav_LBB3_24
        mov esi, r14d
        mov r14d, dword[client_width]
        add r14d, -16
        xor edi, edi
        mov edx, r14d
        push 1
        pop rcx
        mov r8d, 1587031
        call rect
        lea esi, [r13 + 67]
        xor edi, edi
        mov edx, r14d
        push 1
        pop rcx
        mov r8d, 1587031
        call rect
nav_LBB3_24:
        imul rax, rbx, 24
        lea r14, [r15 + rax]
        add r14, 16
        xor edx, edx
        test byte[r14], 16
        jne nav_LBB3_34
        mov rbx, qword[nav_store]
        mov eax, 1972304
        add rbx, rax
        mov rdi, qword[r14 + 16]
        call extension
        mov rdi, rbx
        mov rsi, rax
        lea rdx, [type_icon.value]
        call nav_mapping
        push 1
        pop rdx
        test eax, eax
        je nav_LBB3_34
        xor edx, edx
        lea rax, [type_icon.value]
nav_LBB3_27:
        movsx ecx, byte[rax]
        test ecx, ecx
        je nav_LBB3_33
        cmp cl, 48
        jl nav_LBB3_29
        cmp cl, 57
        ja nav_LBB3_29
        cmp edx, 11
        jg nav_LBB3_29
        imul edx, edx, 10
        add edx, ecx
        add edx, -48
        inc rax
        jmp nav_LBB3_27
nav_LBB3_29:
        push 1
        pop rdx
        jmp nav_LBB3_34
nav_LBB3_33:
        cmp edx, 12
        push 1
        pop rax
        cmovge edx, eax
nav_LBB3_34:
        lea esi, [r13 + 50]
        push 3
        pop rdi
        call nav_icon
        add r13d, 54
        mov eax, dword[client_width]
        mov ecx, -364
        add eax, ecx
        cdq
        push 6
        pop rcx
        idiv ecx
        mov rcx, qword[r14 + 16]
        push 25
        pop rdi
        mov esi, r13d
        mov edx, eax
        mov r8d, r12d
        call nav_text
        mov eax, dword[r14]
        test al, 16
        jne nav_LBB3_36
        mov ebx, dword[client_width]
        mov eax, -330
        add ebx, eax
        mov rdi, qword[r14 + 16]
        call extension
        mov edi, ebx
        mov esi, r13d
        push 9
        pop rdx
        mov rcx, rax
        mov r8d, r12d
        call nav_text
        mov eax, dword[r14]
nav_LBB3_36:
        mov edi, dword[client_width]
        mov ecx, -269
        add edi, ecx
        test al, 16
        jne nav_LBB3_37
        mov rdx, qword[r14 + 8]
        mov esi, r13d
        push 1
        pop rcx
        mov r8d, r12d
        call nav_number
        jmp nav_LBB3_39
nav_LBB3_37:
        mov esi, r13d
        push 12
        pop rdx
        lea rcx, [nav_L_str_18]
        mov r8d, r12d
        call nav_text
nav_LBB3_39:
        mov ebx, dword[r14 + 4]
        test rbx, rbx
        je nav_LBB3_41
        mov edi, dword[client_width]
        mov eax, -183
        add edi, eax
        mov edx, ebx
        shr edx, 25
        add rdx, 1980
        mov esi, r13d
        push 4
        pop rcx
        mov r8d, r12d
        call nav_number
        mov edi, dword[client_width]
        mov eax, -159
        add edi, eax
        mov esi, r13d
        push 12
        pop rdx
        lea rcx, [nav_L_str_19]
        mov r8d, r12d
        call nav_text
        mov edi, dword[client_width]
        mov eax, -153
        add edi, eax
        mov edx, ebx
        shr edx, 21
        and edx, 15
        mov esi, r13d
        push 2
        pop r15
        mov ecx, r15d
        mov r8d, r12d
        call nav_number
        mov edi, dword[client_width]
        mov eax, -135
        add edi, eax
        mov edx, ebx
        shr edx, 16
        and edx, 31
        mov esi, r13d
        mov ecx, r15d
        mov r8d, r12d
        call nav_number
        mov edi, dword[client_width]
        add edi, -117
        mov edx, ebx
        shr edx, 11
        and edx, 31
        mov esi, r13d
        mov ecx, r15d
        mov r8d, r12d
        call nav_number
        mov edi, dword[client_width]
        add edi, -99
        shr ebx, 5
        and ebx, 63
        mov esi, r13d
        mov rdx, rbx
        mov ecx, r15d
        mov r8d, r12d
        call nav_number
nav_LBB3_41:
        push -66
        pop rbx
        xor r15d, r15d
nav_LBB3_42:
        cmp r15, 6
        je nav_LBB3_43
        mov eax, dword[r14]
        bt eax, r15d
        jae nav_LBB3_46
        mov edi, dword[client_width]
        add edi, ebx
        lea rax, [nav_L_str_20]
        lea rcx, [rax + r15]
        mov esi, r13d
        push 1
        pop rdx
        mov r8d, r12d
        call nav_text
nav_LBB3_46:
        inc r15
        add ebx, 6
        jmp nav_LBB3_42
nav_LBB3_43:
        mov rsi, qword[rbp - 56]
        inc esi
        mov r12d, dword[client_height]
        jmp nav_LBB3_7
nav_LBB3_9:
        call nav_track
        mov edi, dword[client_width]
        add edi, -14
        shr rdx, 32
        lea esi, [rdx + 49]
        push 12
        pop rdx
        mov ecx, eax
        mov r8d, 10202559
        call rect
        add r12d, -14
        lea rcx, [nav_L_str_21]
        push 7
        pop r15
        push 8
        pop r13
        mov edi, r15d
        mov esi, r12d
        mov edx, r13d
        xor r8d, r8d
        call nav_text
        mov esi, dword[client_height]
        add esi, -14
        mov rax, qword[nav_list]
        movsxd rdx, dword[rax + 819216]
        mov r14d, dword[rbp - 48]
        movsxd rax, r14d
        sub rdx, rax
        push 50
        pop rdi
        push 1
        pop rbx
        mov ecx, ebx
        xor r8d, r8d
        call nav_number
        mov esi, dword[client_height]
        add esi, -14
        lea rcx, [nav_L_str_22]
        push 93
        pop rdi
        mov edx, r13d
        xor r8d, r8d
        call nav_text
        mov esi, dword[client_height]
        add esi, -14
        mov edx, r14d
        mov edi, 131
        mov ecx, ebx
        xor r8d, r8d
        call nav_number
        mov esi, dword[client_height]
        add esi, -14
        lea rcx, [nav_L_str_23]
        push 10
        pop rdx
        mov edi, 169
        xor r8d, r8d
        call nav_text
        mov r12d, dword[client_height]
        add r12d, -14
        call marked
        movsxd rdx, eax
        mov edi, 230
        mov esi, r12d
        mov ecx, ebx
        xor r8d, r8d
        call nav_number
        mov rcx, qword[edit_error]
        test rcx, rcx
        je nav_LBB3_47
        mov eax, dword[dialog]
        cmp eax, 5
        ja nav_LBB3_47
        push 58
        pop rdx
        bt edx, eax
        jae nav_LBB3_47
        mov esi, dword[client_height]
        add esi, -14
        mov eax, -290
        add eax, dword[client_width]
        cdq
        push 6
        pop rdi
        idiv edi
        mov edi, 277
        mov edx, eax
        mov r8d, 10035232
        jmp nav_LBB3_52
nav_LBB3_47:
        mov esi, dword[client_height]
        add esi, -14
        mov eax, -290
        add eax, dword[client_width]
        cdq
        push 6
        pop rcx
        idiv ecx
        mov rcx, qword[status]
        test rcx, rcx
        jne nav_LBB3_51
        mov rcx, qword[nav_list]
        cmp dword[rcx + 819232], 0
        je nav_LBB3_49
        cmp dword[rcx + 819216], 32768
        lea rdx, [nav_L_str_24]
        lea rcx, [nav_L_str_25]
        cmove rcx, rdx
        jmp nav_LBB3_51
nav_LBB3_49:
        lea rcx, [nav_L_str_26]
nav_LBB3_51:
        mov edi, 277
        mov edx, eax
        mov r8d, 1587031
nav_LBB3_52:
        call nav_text
        mov r12d, dword[dialog]
        cmp r12d, 8
        je nav_LBB3_57
        cmp r12d, 2
        jne nav_LBB3_74
        mov r12, r15
        mov edi, dword[menu_x]
        mov esi, dword[menu_y]
        mov edx, 136
        mov ecx, 204
        mov r8d, 4545642
        call rect
        lea r15, [options.rel]
        xor edx, edx
nav_LBB3_55:
        cmp rdx, 10
        je nav_LBB3_96
        mov eax, dword[menu_y]
        lea esi, [r12 + rax]
        mov dword[rbp - 48], esi
        lea esi, [r12 + rax]
        add esi, -5
        mov r13d, dword[menu_x]
        lea edi, [r13 + 2]
        mov eax, dword[menu_at]
        cmp rdx, rax
        mov r8d, 16777215
        mov eax, 3303841
        cmove r8d, eax
        movsxd rbx, dword[r15]
        mov r14d, 0
        mov eax, 16777215
        cmove r14d, eax
        mov qword[rbp - 56], rdx
        mov edx, 132
        push 20
        pop rcx
        call rect
        add r13d, 10
        lea rax, [options.rel]
        add rbx, rax
        mov edi, r13d
        mov esi, dword[rbp - 48]
        push 18
        pop rdx
        mov rcx, rbx
        mov r8d, r14d
        call nav_text
        mov rdx, qword[rbp - 56]
        inc rdx
        add r15, 4
        add r12d, 20
        jmp nav_LBB3_55
nav_LBB3_57:
        mov eax, -336
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        mov ebx, eax
        mov eax, -432
        add eax, dword[client_height]
        cdq
        idiv ecx
        mov r14d, eax
        lea esi, [r14 + 166]
        push 103
        pop rcx
        mov edi, ebx
        mov edx, 336
        mov r8d, 5400446
        call rect
        lea edi, [rbx + 1]
        lea esi, [r14 + 167]
        push 101
        pop rcx
        mov edx, 334
        mov r8d, 15527148
        call rect
        cmp byte[batch.14], 0
        je nav_LBB3_59
        lea rcx, [nav_L_str_27]
        jmp nav_LBB3_64
nav_LBB3_74:
        jle nav_LBB3_96
        mov eax, -688
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        mov ebx, eax
        mov eax, -432
        add eax, dword[client_height]
        cdq
        idiv ecx
        mov r14d, eax
        lea edi, [rbx + 176]
        lea esi, [r14 + 166]
        push 103
        pop rcx
        mov edx, 336
        mov r8d, 5400446
        call rect
        lea edi, [rbx + 177]
        lea esi, [r14 + 167]
        push 101
        pop rcx
        mov edx, 334
        mov r8d, 15527148
        call rect
        lea r15d, [rbx + 190]
        lea esi, [r14 + 178]
        cmp r12d, 3
        je nav_LBB3_80
        cmp r12d, 4
        je nav_LBB3_81
        cmp r12d, 7
        jne nav_LBB3_79
        lea rcx, [ft_message]
        jmp nav_LBB3_82
nav_LBB3_59:
        cmp byte[batch.3], 1
        jne nav_LBB3_60
        mov eax, dword[batch.0]
        cmp eax, 11
        jne nav_LBB3_63
        lea rcx, [nav_L_str_29]
        jmp nav_LBB3_64
nav_LBB3_60:
        lea rcx, [nav_L_str_28]
        jmp nav_LBB3_64
nav_LBB3_63:
        cmp eax, 10
        lea rax, [nav_L_str_30]
        lea rcx, [nav_L_str_31]
        cmove rcx, rax
nav_LBB3_64:
        lea r15d, [rbx + 14]
        lea r12d, [r14 + 178]
        push 28
        pop rdx
        mov edi, r15d
        mov esi, r12d
        xor r8d, r8d
        call nav_text
        lea edi, [rbx + 205]
        mov edx, dword[batch.2]
        push 1
        pop r13
        mov esi, r12d
        mov ecx, r13d
        xor r8d, r8d
        call nav_number
        lea edi, [rbx + 247]
        lea rcx, [nav_L_str]
        mov esi, r12d
        mov edx, r13d
        xor r8d, r8d
        call nav_text
        lea edi, [rbx + 259]
        mov edx, dword[batch.1]
        mov esi, r12d
        mov ecx, r13d
        xor r8d, r8d
        call nav_number
        lea esi, [r14 + 197]
        cmp dword[batch.8], 0
        je nav_LBB3_66
        lea rcx, [nav_L_str_48]
        jmp nav_LBB3_69
nav_LBB3_66:
        cmp byte[batch.7], 1
        jne nav_LBB3_68
        mov eax, dword[batch.9]
        mov rcx, qword[transfer]
        add rcx, rax
        add rcx, 16
        jmp nav_LBB3_69
nav_LBB3_68:
        mov rax, qword[batch.4]
        mov ecx, dword[batch.2]
        mov eax, dword[rax + 4*rcx]
        mov rcx, qword[nav_list]
        imul rax, rax, 24
        mov rcx, qword[rcx + rax + 32]
nav_LBB3_69:
        push 50
        pop rdx
        mov edi, r15d
        mov r8d, 1587031
        call nav_text
        lea r12d, [r14 + 216]
        push 7
        pop r13
        mov edi, r15d
        mov esi, r12d
        mov edx, 308
        mov ecx, r13d
        mov r8d, 13489114
        call rect
        imul eax, dword[batch.2], 308
        xor edx, edx
        div dword[batch.1]
        mov edi, r15d
        mov esi, r12d
        mov edx, eax
        mov ecx, r13d
        mov r8d, 3303841
        call rect
        lea r12d, [r14 + 240]
        cmp qword[batch.15], 0
        jne nav_LBB3_71
        test byte[batch.13], 1
        jne nav_LBB3_71
        lea rcx, [nav_L_str_33]
        push 32
        pop rdx
        mov edi, r15d
        jmp nav_LBB3_73
nav_LBB3_71:
        mov rdx, qword[batch.11]
        push 1
        pop rcx
        mov edi, r15d
        mov esi, r12d
        xor r8d, r8d
        call nav_number
        lea edi, [rbx + 150]
        lea rcx, [nav_L_str_32]
        push 10
        pop rdx
nav_LBB3_73:
        mov esi, r12d
        xor r8d, r8d
        call nav_text
        add ebx, 235
        add r14d, 232
        jmp nav_LBB3_95
nav_LBB3_81:
        lea rcx, [nav_L_str_36]
        jmp nav_LBB3_82
nav_LBB3_80:
        lea rcx, [nav_L_str_35]
        jmp nav_LBB3_82
nav_LBB3_79:
        cmp r12d, 5
        lea rax, [nav_L_str_37]
        lea rcx, [nav_L_str_38]
        cmove rcx, rax
nav_LBB3_82:
        push 50
        pop rdx
        mov edi, r15d
        xor r8d, r8d
        call nav_text
        mov eax, dword[dialog]
        cmp eax, 6
        mov qword[rbp - 48], rbx
        je nav_LBB3_85
        cmp eax, 7
        jne nav_LBB3_93
        lea esi, [r14 + 195]
        mov rcx, qword[transfer]
        add rcx, 24
        push 50
        pop r12
        mov edi, r15d
        mov edx, r12d
        mov r8d, 1587031
        call nav_text
        lea esi, [r14 + 210]
        mov rax, qword[transfer]
        mov ecx, dword[rax + 20]
        add rcx, rax
        add rcx, 16
        mov edi, r15d
        mov edx, r12d
        xor r8d, r8d
        call nav_text
        jmp nav_LBB3_94
nav_LBB3_85:
        call marked
        mov r12d, eax
        cmp eax, 1
        jle nav_LBB3_86
        lea r13d, [r14 + 206]
        lea rcx, [nav_L_str_39]
        push 40
        pop rdx
        mov edi, r15d
        mov esi, r13d
        xor r8d, r8d
        call nav_text
        lea edi, [rbx + 440]
        mov edx, r12d
        push 1
        pop rcx
        mov esi, r13d
        xor r8d, r8d
        call nav_number
        jmp nav_LBB3_94
nav_LBB3_93:
        lea esi, [r14 + 199]
        lea rcx, [prompt]
        push 50
        pop rdx
        push 1
        pop r8
        mov edi, r15d
        call nav_entry_box
nav_LBB3_94:
        mov rbx, qword[rbp - 48]
        lea edi, [rbx + 323]
        add r14d, 232
        cmp dword[dialog], 6
        lea rax, [nav_L_str_40]
        lea rcx, [nav_L_str_41]
        cmove rcx, rax
        push 77
        pop rdx
        mov esi, r14d
        call nav_button
        add ebx, 411
nav_LBB3_95:
        lea rcx, [nav_L_str_34]
        push 81
        pop rdx
        mov edi, ebx
        mov esi, r14d
        call nav_button
nav_LBB3_96:
        mov esi, dword[client_height]
        mov edi, dword[client_width]
        lea eax, [rsi - 2]
        imul eax, edi
        add eax, -3
        lea ecx, [rdi + 2*rdi]
        xor edx, edx
        push 3
        pop r8
        mov r9, 33924950251325647
nav_LBB3_97:
        cmp edx, 3
        je nav_LBB3_102
        mov r10, qword[frame]
        mov r11, r8
        mov ebx, eax
nav_LBB3_99:
        sub r11, 1
        jb nav_LBB3_100
        movsxd rbx, ebx
        mov qword[r10 + 4*rbx - 4], r9
        add ebx, -3
        jmp nav_LBB3_99
nav_LBB3_100:
        inc edx
        dec r8
        sub eax, ecx
        jmp nav_LBB3_97
nav_LBB3_102:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
nav_LBB3_86:
        mov dword[rbp - 56], r12d
        lea r13d, [r14 + 206]
        push 32
        pop r12
        mov rax, qword[nav_list]
        xor ebx, ebx
nav_LBB3_87:
        movsxd rcx, dword[rax + 819216]
        cmp rbx, rcx
        jge nav_LBB3_94
        cmp byte[rax + rbx + 786448], 0
        je nav_LBB3_89
nav_LBB3_91:
        mov rcx, qword[rax + r12]
        mov edi, r15d
        mov esi, r13d
        push 50
        pop rdx
        xor r8d, r8d
        call nav_text
        mov rax, qword[nav_list]
        jmp nav_LBB3_92
nav_LBB3_89:
        cmp dword[rbp - 56], 0
        jne nav_LBB3_92
        mov ecx, dword[rax + 819220]
        cmp rbx, rcx
        je nav_LBB3_91
nav_LBB3_92:
        inc rbx
        add r12, 24
        jmp nav_LBB3_87
close_stream:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp byte[batch.13], 1
        jne nav_LBB4_2
        push 11
        pop rdi
        push 28
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov byte[batch.13], 0
        and qword[batch.11], 0
nav_LBB4_2:
        mov rsi, qword[batch.15]
        test rsi, rsi
        je nav_LBB4_6
        test ebx, ebx
        je nav_LBB4_5
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, qword[batch.15]
nav_LBB4_5:
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[batch.15], 0
        and qword[batch.11], 0
nav_LBB4_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cancel_drag:
        cmp dword[dragging], 1
        jne nav_LBB5_2
        push rbp
        mov rbp, rsp
        push -1
        pop rdi
        call nav_cursor
        pop rbp
nav_LBB5_2:
        and dword[dragging], 0
        ret
history_move:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, edi
        add r14d, dword[nav_page]
        js nav_LBB6_6
        cmp r14d, dword[nav_pages]
        jge nav_LBB6_6
        mov rax, qword[nav_store]
        mov ecx, r14d
        imul rcx, rcx, 5088
        lea rbx, [rax + rcx]
        add rbx, 1646672
        push -1
        pop rsi
        mov rdi, rbx
        call nav_visit
        test eax, eax
        je nav_LBB6_6
        mov dword[nav_page], r14d
        mov eax, dword[rbx + 5084]
        mov rcx, qword[nav_list]
        mov dword[rcx + 819224], eax
        lea rdi, [rbx + 4096]
        call nav_find
        test eax, eax
        jns nav_LBB6_5
        mov eax, dword[rbx + 5080]
nav_LBB6_5:
        mov edi, eax
        xor esi, esi
        xor edx, edx
        pop rbx
        pop r14
        pop rbp
        jmp choose
nav_LBB6_6:
        pop rbx
        pop r14
        pop rbp
        ret
config:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        dec edx
        mov rdi, rsi
        mov rsi, rbx
        call load_bounded
        xor ecx, ecx
        test rax, rax
        cmovg rcx, rax
        mov byte[rbx + rcx], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
nav_length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
nav_LBB8_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne nav_LBB8_1
        pop rbp
        ret
copy_path:
        push rbp
        mov rbp, rsp
        xor eax, eax
nav_LBB9_1:
        mov cl, byte[rsi + rax]
        test cl, cl
        je nav_LBB9_4
        cmp rax, 4094
        ja nav_LBB9_4
        mov byte[rdi + rax], cl
        inc rax
        jmp nav_LBB9_1
nav_LBB9_4:
        mov byte[rdi + rax], 0
        pop rbp
        ret
release_pool:
        push rbp
        mov rbp, rsp
        mov eax, dword[name_blocks]
        lea rcx, [name_owner]
        xor edx, edx
nav_LBB10_1:
        cmp rdx, rax
        jae nav_LBB10_5
        cmp qword[rcx], rdi
        jne nav_LBB10_4
        and qword[rcx], 0
nav_LBB10_4:
        inc rdx
        add rcx, 8
        jmp nav_LBB10_1
nav_LBB10_5:
        and dword[rdi + 8], 0
        pop rbp
        ret
trim_names:
        push rbp
        mov rbp, rsp
        mov eax, dword[name_blocks]
        lea rcx, [name_owner]
        lea rdx, [rcx + 8*rax]
        add rdx, -8
        xor edi, edi
        xor ecx, ecx
nav_LBB11_1:
        cmp rax, rcx
        je nav_LBB11_4
        inc rcx
        cmp qword[rdx], 0
        lea rdx, [rdx - 8]
        je nav_LBB11_1
        mov edi, eax
        sub edi, ecx
        inc edi
nav_LBB11_4:
        cmp edi, eax
        jae nav_LBB11_5
        pop rbp
        jmp resize_names
nav_LBB11_5:
        pop rbp
        ret
arrange:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov eax, dword[rdi + 819216]
        push 2
        pop rcx
        cdq
        idiv ecx
        mov r14d, eax
nav_LBB12_1:
        test r14d, r14d
        jle nav_LBB12_2
        dec r14d
        mov edx, dword[rbx + 819216]
        mov rdi, rbx
        mov esi, r14d
        call sift
        jmp nav_LBB12_1
nav_LBB12_2:
        mov r14d, dword[rbx + 819216]
nav_LBB12_3:
        cmp r14d, 1
        jle nav_LBB12_6
        dec r14d
        mov rdi, rbx
        xor esi, esi
        mov edx, r14d
        call exchange
        mov rdi, rbx
        xor esi, esi
        mov edx, r14d
        call sift
        jmp nav_LBB12_3
nav_LBB12_6:
        pop rbx
        pop r14
        pop rbp
        ret
nav_cmp:
        push rbp
        mov rbp, rsp
        xor eax, eax
nav_LBB13_1:
        movzx edx, byte[rdi + rax]
        movzx ecx, byte[rsi + rax]
        test edx, edx
        je nav_LBB13_2
        lea r8d, [rdx - 65]
        lea r10d, [rdx + 32]
        cmp r8b, 26
        cmovae r10d, edx
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
        cmp r8b, 26
        mov r11d, ecx
        cmovb r11d, r9d
        cmp r10d, r11d
        jne nav_LBB13_3
        inc rax
        jmp nav_LBB13_1
nav_LBB13_2:
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
nav_LBB13_3:
        lea esi, [rdx - 65]
        lea eax, [rdx + 32]
        cmp sil, 26
        cmovae eax, edx
        cmp r8b, 26
        cmovb ecx, r9d
        sub eax, ecx
        pop rbp
        ret
nav_find:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov r15, qword[nav_list]
        movsxd r12, dword[r15 + 819216]
        add r15, 32
        xor r13d, r13d
        push -1
        pop r14
nav_LBB14_1:
        cmp r13, r12
        jge nav_LBB14_5
        mov rsi, qword[r15]
        mov rdi, rbx
        call nav_cmp
        test eax, eax
        je nav_LBB14_4
        inc r13
        add r15, 24
        jmp nav_LBB14_1
nav_LBB14_4:
        mov r14d, r13d
nav_LBB14_5:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
choose:
        mov rax, qword[nav_list]
        mov ecx, dword[rax + 819216]
        test ecx, ecx
        je nav_LBB15_9
        lea r9d, [rcx - 1]
        cmp edi, r9d
        mov r10d, r9d
        cmovl r10d, edi
        xor r8d, r8d
        or r9d, edi
        cmovns r8d, r10d
        mov dword[rax + 819220], r8d
        test esi, esi
        je nav_LBB15_3
        mov esi, dword[rax + 819228]
        jmp nav_LBB15_4
nav_LBB15_9:
        and dword[rax + 819228], 0
        and qword[rax + 819220], 0
        ret
nav_LBB15_3:
        mov dword[rax + 819228], r8d
        mov esi, r8d
nav_LBB15_4:
        push rbp
        mov rbp, rsp
        test edx, edx
        je nav_LBB15_5
nav_LBB15_8:
        pop rbp
        jmp reveal
nav_LBB15_5:
        movsxd rdx, esi
        movsxd rsi, r8d
        xor edi, edi
nav_LBB15_6:
        movsxd rcx, ecx
        cmp rdi, rcx
        jge nav_LBB15_8
        cmp rdi, rdx
        setge cl
        setle r8b
        cmp rdi, rsi
        setle r9b
        setge r10b
        and r9b, cl
        and r10b, r8b
        or r10b, r9b
        mov byte[rax + rdi + 786448], r10b
        inc rdi
        mov ecx, dword[rax + 819216]
        jmp nav_LBB15_6
resize_names:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        mov r15d, edi
        shl r15d, 16
        mov eax, dword[client_width]
        mov ecx, dword[client_height]
        imul rcx, rax
        lea rdx, [r15 + 4*rcx]
        add rdx, 1984592
        xor r14d, r14d
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle nav_LBB16_2
        add r15, 1984592
        lea rcx, [rax + 1984592]
        mov qword[name_base], rcx
        mov dword[name_blocks], ebx
        mov qword[client_prefix], r15
        add r15, rax
        mov qword[frame], r15
        push 1
        pop r14
nav_LBB16_2:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ft_length:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
nav_LBB17_1:
        cmp rcx, rax
        je nav_LBB17_4
        cmp byte[rdi + rax], 0
        je nav_LBB17_5
        inc rax
        jmp nav_LBB17_1
nav_LBB17_4:
        mov eax, ecx
nav_LBB17_5:
        pop rbp
        ret
sift:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r15d, esi
        mov qword[rbp - 48], rdi
        lea r13, [rdi + 16]
nav_LBB18_1:
        lea r14d, [2*r15 + 1]
        cmp r14d, ebx
        jge nav_LBB18_7
        lea r12d, [r15 + r15]
        add r12d, 2
        cmp r12d, ebx
        jge nav_LBB18_5
        mov eax, r14d
        imul rax, rax, 24
        lea rdi, [rax + r13]
        lea rsi, [rax + r13]
        add rsi, 24
        call nav_before
        test eax, eax
        je nav_LBB18_5
        mov r14d, r12d
nav_LBB18_5:
        mov eax, r15d
        imul rdi, rax, 24
        add rdi, r13
        mov eax, r14d
        imul rsi, rax, 24
        add rsi, r13
        call nav_before
        test eax, eax
        je nav_LBB18_7
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        mov edx, r14d
        call exchange
        mov r15d, r14d
        jmp nav_LBB18_1
nav_LBB18_7:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
exchange:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        movsxd rax, esi
        imul rcx, rax, 24
        mov rsi, qword[rdi + rcx + 32]
        mov qword[rbp - 16], rsi
        movups xmm0, dqword[rdi + rcx + 16]
        movaps dqword[rbp - 32], xmm0
        movsxd rdx, edx
        imul rsi, rdx, 24
        mov r8, qword[rdi + rsi + 32]
        mov qword[rdi + rcx + 32], r8
        movups xmm0, dqword[rdi + rsi + 16]
        movups dqword[rdi + rcx + 16], xmm0
        movaps xmm0, dqword[rbp - 32]
        movups dqword[rdi + rsi + 16], xmm0
        mov rcx, qword[rbp - 16]
        mov qword[rdi + rsi + 32], rcx
        mov cl, byte[rdi + rax + 786448]
        mov sil, byte[rdi + rdx + 786448]
        mov byte[rdi + rax + 786448], sil
        mov byte[rdi + rdx + 786448], cl
        add rsp, 32
        pop rbp
        ret
nav_before:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov eax, dword[sorting]
        cmp eax, 5
        je nav_LBB20_9
        cmp eax, 2
        je nav_LBB20_6
        cmp eax, 3
        je nav_LBB20_7
        cmp eax, 4
        je nav_LBB20_8
        test eax, eax
        jne nav_LBB20_12
        mov eax, dword[r14]
        shl eax, 27
        sar eax, 31
        bt dword[rbx], 4
        adc eax, 0
        jmp nav_LBB20_11
nav_LBB20_6:
        mov rdi, qword[r14 + 16]
        call extension
        mov r15, rax
        mov rdi, qword[rbx + 16]
        call extension
        mov rdi, r15
        mov rsi, rax
        call nav_cmp
        jmp nav_LBB20_11
nav_LBB20_8:
        mov eax, dword[r14 + 4]
        cmp eax, dword[rbx + 4]
        jmp nav_LBB20_10
nav_LBB20_7:
        mov rax, qword[r14 + 8]
        cmp rax, qword[rbx + 8]
        jmp nav_LBB20_10
nav_LBB20_9:
        mov eax, dword[r14]
        cmp eax, dword[rbx]
nav_LBB20_10:
        seta al
        sbb al, 0
        movsx eax, al
nav_LBB20_11:
        test eax, eax
        jne nav_LBB20_13
nav_LBB20_12:
        mov rdi, qword[r14 + 16]
        mov rsi, qword[rbx + 16]
        call nav_cmp
nav_LBB20_13:
        xor ecx, ecx
        test eax, eax
        setg cl
        shr eax, 31
        cmp dword[nav_reverse], 0
        cmove ecx, eax
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
extension:
        push rbp
        mov rbp, rsp
        inc rdi
        lea rax, [nav_L_str_8]
nav_LBB21_1:
        movzx ecx, byte[rdi - 1]
        cmp ecx, 46
        je nav_LBB21_4
        test ecx, ecx
        je nav_LBB21_3
        jmp nav_LBB21_5
nav_LBB21_4:
        mov rax, rdi
nav_LBB21_5:
        inc rdi
        jmp nav_LBB21_1
nav_LBB21_3:
        pop rbp
        ret
reveal:
        push rbp
        mov rbp, rsp
        mov rsi, qword[nav_list]
        mov r8d, dword[rsi + 819216]
        mov eax, dword[rsi + 819220]
        lea ecx, [r8 - 1]
        cmp eax, ecx
        mov edi, ecx
        cmovl edi, eax
        xor r9d, r9d
        or ecx, eax
        cmovs edi, r9d
        mov dword[rsi + 819220], edi
        mov r10d, dword[rsi + 819224]
        mov ecx, dword[client_height]
        add ecx, -71
        push -19
        pop r11
        mov eax, ecx
        cdq
        idiv r11d
        add eax, r8d
        cmp r10d, eax
        mov r8d, eax
        cmovl r8d, r10d
        or eax, r10d
        cmovs r8d, r9d
        cmp edi, r8d
        cmovl r8d, edi
        push 19
        pop r9
        mov eax, ecx
        cdq
        idiv r9d
        lea ecx, [r8 + rax]
        mov edx, edi
        sub edx, eax
        inc edx
        cmp edi, ecx
        cmovl edx, r8d
        mov dword[rsi + 819224], edx
        pop rbp
        ret
rect:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        movsxd rax, dword[client_width]
        movsxd rdi, edi
        movsxd rdx, edx
        movsxd rsi, esi
        movsxd rcx, ecx
        mov r9, rax
        imul r9, rsi
        shl r9, 2
        shl rax, 2
nav_LBB23_1:
        cmp rsi, rcx
        jge nav_LBB23_6
        mov r10, qword[frame]
        add r10, r9
        mov r11, rdi
nav_LBB23_3:
        cmp r11, rdx
        jge nav_LBB23_4
        mov dword[r10 + 4*r11], r8d
        inc r11
        jmp nav_LBB23_3
nav_LBB23_4:
        inc rsi
        add r9, rax
        jmp nav_LBB23_1
nav_LBB23_6:
        pop rbp
        ret
nav_button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rcx
        mov r12d, edx
        mov r14d, esi
        mov r15d, edi
        push 21
        pop rcx
        mov r8d, 9476512
        call rect
        lea edi, [r15 + 1]
        lea esi, [r14 + 1]
        lea edx, [r12 - 2]
        push 19
        pop rcx
        mov r8d, 16448250
        call rect
        add r15d, 6
        add r14d, 6
        movzx eax, r12b
        mov cl, 6
        div cl
        movzx edx, al
        add edx, -2
        mov edi, r15d
        mov esi, r14d
        mov rcx, rbx
        xor r8d, r8d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp nav_text
nav_icon:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, edx
        mov ebx, esi
        mov r15d, edi
        call nav_icons
        imul ecx, r14d, 289
        movsxd rcx, ecx
        lea rax, [rax + 4*rcx]
        mov ecx, dword[client_width]
        imul ebx, ecx
        add ebx, r15d
        xor edx, edx
        mov esi, 16777215
nav_LBB25_1:
        cmp rdx, 17
        je nav_LBB25_8
        mov rdi, qword[frame]
        xor r8d, r8d
nav_LBB25_3:
        cmp r8, 17
        je nav_LBB25_4
        mov r9d, dword[rax + 4*r8]
        and r9d, esi
        cmp r9d, esi
        je nav_LBB25_7
        lea r10d, [rbx + r8]
        movsxd r10, r10d
        mov dword[rdi + 4*r10], r9d
nav_LBB25_7:
        inc r8
        jmp nav_LBB25_3
nav_LBB25_4:
        inc rdx
        add rax, 68
        add rbx, rcx
        jmp nav_LBB25_1
nav_LBB25_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
nav_entry_box:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 64], r8d
        mov r12, rcx
        mov r15d, edx
        mov r13d, esi
        mov r14d, edi
        imul ebx, edx, 6
        lea edx, [rbx + 8]
        test r8d, r8d
        mov eax, 10132122
        mov r8d, 2121115
        cmove r8d, eax
        push 21
        pop rcx
        call rect
        mov qword[rbp - 88], r14
        lea edi, [r14 + 1]
        mov qword[rbp - 96], r13
        lea esi, [r13 + 1]
        add ebx, 6
        push 19
        pop rcx
        mov edx, ebx
        mov r8d, 16777215
        call rect
        cmp dword[rbp - 64], 0
        je nav_LBB26_1
        mov r13d, dword[view_start]
        mov eax, dword[caret]
        mov dword[rbp - 44], eax
        cmp r13d, eax
        jbe nav_LBB26_13
        and dword[view_start], 0
        xor r13d, r13d
nav_LBB26_13:
        xor ebx, ebx
        lea r12, [prompt]
        mov r14d, r13d
nav_LBB26_14:
        cmp r14d, dword[rbp - 44]
        jae nav_LBB26_15
        mov edi, r14d
        add rdi, r12
        call name_cells
        add ebx, eax
        mov edi, r14d
        call next_char
        mov r14d, eax
        jmp nav_LBB26_14
nav_LBB26_15:
        mov ecx, dword[dialog]
        mov eax, -130
        add eax, dword[client_width]
        push 6
        pop rsi
        cdq
        idiv esi
        cmp ecx, 1
        push 50
        pop rcx
        cmove ecx, eax
        mov dword[rbp - 64], ecx
nav_LBB26_16:
        mov r14d, r13d
        cmp ebx, dword[rbp - 64]
        jbe nav_LBB26_18
        add r14, r12
        mov rdi, r14
        call name_cells
        sub ebx, eax
        mov edi, r13d
        call next_char
        mov r13d, eax
        mov dword[view_start], eax
        jmp nav_LBB26_16
nav_LBB26_18:
        mov dword[rbp - 68], ebx
        mov ecx, dword[anchor]
        mov eax, dword[rbp - 44]
        cmp eax, ecx
        mov edx, ecx
        cmova edx, eax
        mov dword[rbp - 76], edx
        cmovb ecx, eax
        mov dword[rbp - 72], ecx
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        xor eax, eax
nav_LBB26_19:
        cmp r13d, dword[rbp - 76]
        mov dword[rbp - 44], eax
        jae nav_LBB26_22
        mov edi, r13d
        add rdi, r12
        call name_cells
        mov ebx, eax
        mov eax, dword[rbp - 44]
        add ebx, eax
        cmp ebx, dword[rbp - 64]
        ja nav_LBB26_22
        mov edi, r13d
        call next_char
        mov r13d, eax
        cmp eax, dword[rbp - 72]
        mov eax, dword[rbp - 48]
        cmovbe eax, ebx
        mov dword[rbp - 48], eax
        mov eax, dword[rbp - 52]
        cmovbe eax, ebx
        mov dword[rbp - 52], eax
        mov eax, ebx
        jmp nav_LBB26_19
nav_LBB26_22:
        add r12, r14
        xor r8d, r8d
        lea rcx, [nav_entry_box.visible]
        mov r14d, r15d
nav_LBB26_24:
        mov r13b, byte[r12]
        mov ebx, r8d
        test r13b, r13b
        je nav_LBB26_31
        test r14d, r14d
        je nav_LBB26_31
        mov rdi, r12
        mov qword[rbp - 64], r8
        call name_cells
        mov r8, qword[rbp - 64]
        lea rcx, [nav_entry_box.visible]
        sub r14d, eax
        jb nav_LBB26_31
        mov byte[rbx + rcx], r13b
        lea edi, [r8 + 1]
        xor eax, eax
nav_LBB26_28:
        cmp eax, 3
        je nav_LBB26_23
        mov dl, byte[r12 + rax + 1]
        cmp dl, -65
        jg nav_LBB26_23
        lea rsi, [rdi + rax]
        mov esi, esi
        mov byte[rsi + rcx], dl
        inc rax
        jmp nav_LBB26_28
nav_LBB26_23:
        add r8d, eax
        inc r8d
        add r12, rax
        inc r12
        jmp nav_LBB26_24
nav_LBB26_31:
        mov byte[rbx + rcx], 0
        mov r12, qword[rbp - 88]
        lea ebx, [r12 + 4]
        mov r14, qword[rbp - 96]
        lea esi, [r14 + 6]
        mov edi, ebx
        mov edx, r15d
        xor r8d, r8d
        call nav_text
        mov esi, dword[rbp - 52]
        mov eax, dword[rbp - 44]
        cmp eax, esi
        jne nav_LBB26_32
        imul edi, dword[rbp - 68], 6
        add edi, ebx
        add r14d, 4
        push 1
        pop rdx
        push 13
        pop rcx
        mov esi, r14d
        mov r8d, 2113664
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rect
nav_LBB26_1:
        mov r14b, byte[r12]
        xor ebx, ebx
        mov r13, r12
nav_LBB26_2:
        test r14b, r14b
        je nav_LBB26_10
        mov rdi, r12
        call name_cells
nav_LBB26_4:
        mov r14b, byte[r12 + 1]
        inc r12
        cmp r14b, -64
        jl nav_LBB26_4
        add ebx, eax
nav_LBB26_6:
        cmp ebx, r15d
        jbe nav_LBB26_2
        mov rdi, r13
        call name_cells
nav_LBB26_8:
        cmp byte[r13 + 1], -64
        lea r13, [r13 + 1]
        jl nav_LBB26_8
        sub ebx, eax
        jmp nav_LBB26_6
nav_LBB26_10:
        mov rdi, qword[rbp - 88]
        add edi, 4
        mov rsi, qword[rbp - 96]
        add esi, 6
        mov edx, r15d
        mov rcx, r13
        xor r8d, r8d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp nav_text
nav_LBB26_32:
        mov edi, eax
        lea eax, [r14 + 18]
        mov edx, dword[rbp - 48]
        imul ecx, edx, 6
        sub edx, esi
        add edx, edi
        imul edx, edx, 6
        movsxd rsi, dword[client_width]
        movsxd r8, r12d
        add r14d, 3
        movsxd rdi, r14d
        mov r9, rdi
        imul r9, rsi
        shl r8, 2
        lea r8, [r8 + 4*r9]
        lea r8, [r8 + 4*rcx]
        add r8, 16
        shl rsi, 2
        mov r9d, 16777215
nav_LBB26_33:
        cmp rdi, rax
        je nav_LBB26_39
        mov r10, qword[frame]
        add r10, r8
        mov r11, rcx
nav_LBB26_35:
        cmp r11, rdx
        jae nav_LBB26_36
        cmp dword[r10], 0
        mov ebx, 2645384
        cmove ebx, r9d
        mov dword[r10], ebx
        inc r11
        add r10, 4
        jmp nav_LBB26_35
nav_LBB26_36:
        inc rdi
        add r8, rsi
        jmp nav_LBB26_33
nav_LBB26_39:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
nav_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov eax, esi
        mov dword[rbp - 44], edi
        or eax, edi
        js nav_LBB27_61
        mov r12d, esi
        lea eax, [r12 + 9]
        cmp eax, dword[client_height]
        jg nav_LBB27_61
        mov eax, dword[client_width]
        sub eax, dword[rbp - 44]
        jle nav_LBB27_61
        mov ebx, r8d
        mov r8d, edx
        mov r14, rcx
        push 6
        pop rsi
        xor edx, edx
        div esi
        cmp r8d, eax
        cmovl eax, r8d
        mov dword[rbp - 48], eax
        call glyphs
        mov rdi, r14
        mov qword[rbp - 80], rax
        mov r15b, 12
        mov qword[rbp - 72], r12
nav_LBB27_4:
        movzx r14d, byte[rdi]
        test r14d, r14d
        je nav_LBB27_61
        cmp dword[rbp - 48], 0
        jle nav_LBB27_61
        mov qword[rbp - 56], rdi
        call name_cells
        cmp eax, 2
        jne nav_LBB27_20
        cmp dword[rbp - 48], 1
        mov rcx, qword[rbp - 56]
        je nav_LBB27_61
        and r14d, 15
        shl r14d, 12
        movzx eax, byte[rcx + 1]
        and eax, 63
        shl eax, 6
        or eax, r14d
        movzx edi, byte[rcx + 2]
        and edi, 63
        or edi, eax
        mov r13, rcx
        call text_cjk_glyph
        add dword[rbp - 48], -2
        test rax, rax
        je nav_LBB27_22
        mov rsi, rax
        mov eax, dword[client_width]
        mov dword[rbp - 60], eax
        imul r12d, eax
        add r12d, dword[rbp - 44]
        xor edi, edi
        xor r10d, r10d
nav_LBB27_10:
        cmp r10d, 9
        je nav_LBB27_21
        xor r11d, r11d
        mov rax, rdi
        xor edx, edx
        push 9
        pop rcx
        div rcx
        mov rcx, rax
        inc r10d
        mov eax, r10d
        shl eax, 4
        xor edx, edx
        push 9
        pop r8
        div r8d
nav_LBB27_12:
        cmp rcx, rax
        jae nav_LBB27_14
        movzx edx, word[rsi + 2*rcx]
        rol dx, 8
        movzx edx, dx
        or r11d, edx
        inc rcx
        jmp nav_LBB27_12
nav_LBB27_14:
        mov r14, qword[frame]
        xor r13d, r13d
        mov r9d, r12d
nav_LBB27_15:
        cmp r13, 192
        je nav_LBB27_19
        movzx edx, r13b
        mov eax, edx
        div r15b
        mov r8d, 65535
        mov ecx, eax
        shr r8d, cl
        add dl, 16
        movzx eax, dl
        div r15b
        mov edx, 65535
        mov ecx, eax
        shr edx, cl
        xor edx, r8d
        test edx, r11d
        je nav_LBB27_18
        mov eax, r9d
        mov dword[r14 + 4*rax], ebx
nav_LBB27_18:
        inc r9d
        add r13, 16
        jmp nav_LBB27_15
nav_LBB27_19:
        add rdi, 16
        add r12d, dword[rbp - 60]
        jmp nav_LBB27_10
nav_LBB27_20:
        dec dword[rbp - 48]
        mov r10d, dword[rbp - 44]
        mov rdx, qword[rbp - 56]
        jmp nav_LBB27_23
nav_LBB27_21:
        add dword[rbp - 44], 12
        mov rdi, qword[rbp - 56]
        add rdi, 3
        mov r12, qword[rbp - 72]
        jmp nav_LBB27_4
nav_LBB27_22:
        mov r10d, dword[rbp - 44]
        add r10d, 6
        mov r14b, byte[r13]
        mov rdx, r13
nav_LBB27_23:
        lea rcx, [rdx + 1]
        movzx eax, r14b
        test al, al
        js nav_LBB27_25
        mov r13, rcx
        jmp nav_LBB27_33
nav_LBB27_25:
        add r14b, 62
        cmp r14b, 30
        jae nav_LBB27_31
        movzx edi, byte[rcx]
        mov ecx, edi
        and ecx, -64
        cmp ecx, 128
        jne nav_LBB27_31
        and eax, 31
        shl eax, 6
        add rdx, 2
        and edi, 63
        or edi, eax
        cmp edi, 1040
        jb nav_LBB27_41
        cmp eax, 1087
        ja nav_LBB27_41
        mov r13, rdx
        add edi, -912
        jmp nav_LBB27_30
nav_LBB27_31:
        cmp byte[rdx + 1], -64
        lea rdx, [rdx + 1]
        jl nav_LBB27_31
        mov r13, rdx
        push 63
        pop rax
nav_LBB27_33:
        mov eax, eax
        lea rax, [rax + 8*rax]
        mov ecx, dword[client_width]
        add rax, qword[rbp - 80]
        mov edx, r12d
        imul edx, ecx
        add edx, r10d
        xor esi, esi
nav_LBB27_34:
        cmp rsi, 9
        je nav_LBB27_59
        mov rdi, qword[frame]
        xor r8d, r8d
nav_LBB27_36:
        cmp r8, 6
        je nav_LBB27_40
        movzx r9d, byte[rax + rsi]
        bt r9d, r8d
        jae nav_LBB27_39
        lea r9d, [rdx + r8]
        movsxd r9, r9d
        mov dword[rdi + 4*r9], ebx
nav_LBB27_39:
        inc r8
        jmp nav_LBB27_36
nav_LBB27_40:
        inc rsi
        add rdx, rcx
        jmp nav_LBB27_34
nav_LBB27_41:
        cmp eax, 1088
        jb nav_LBB27_44
        cmp edi, 1103
        ja nav_LBB27_44
        mov r13, rdx
        add edi, -864
nav_LBB27_30:
        mov eax, edi
        jmp nav_LBB27_33
nav_LBB27_44:
        mov r13, rdx
        cmp edi, 1105
        je nav_LBB27_46
        cmp edi, 1025
        jne nav_LBB27_47
nav_LBB27_46:
        xor eax, eax
        cmp edi, 1025
        sete al
        xor eax, 241
        jmp nav_LBB27_33
nav_LBB27_47:
        mov r14d, r10d
        call compact_unicode_glyph
        test rax, rax
        je nav_LBB27_60
        mov rdx, rax
        mov esi, dword[client_width]
        mov edi, r12d
        imul edi, esi
        mov r10d, r14d
        add edi, r14d
        xor r8d, r8d
        xor r9d, r9d
nav_LBB27_49:
        cmp r9d, 9
        je nav_LBB27_58
        imul eax, r9d, 14
        movzx eax, al
        mov r10b, 9
        div r10b
        mov ecx, eax
        inc r9d
        imul eax, r9d, 14
        movzx eax, al
        div r10b
        movzx r10d, cl
        mov cl, byte[rdx + r10 + 1]
        add r10, 2
        cmp al, r10b
        jb nav_LBB27_52
        or cl, byte[rdx + r10]
nav_LBB27_52:
        movzx eax, cl
        mov r10, qword[frame]
        xor ecx, ecx
nav_LBB27_53:
        cmp rcx, 6
        je nav_LBB27_57
        mov r11d, eax
        shr r11d, cl
        test r11b, 2
        je nav_LBB27_56
        lea r11d, [rdi + rcx]
        mov dword[r10 + 4*r11], ebx
nav_LBB27_56:
        inc rcx
        jmp nav_LBB27_53
nav_LBB27_57:
        or r8d, eax
        add rdi, rsi
        mov r10d, r14d
        jmp nav_LBB27_49
nav_LBB27_58:
        push 63
        pop rax
        test r8d, r8d
        je nav_LBB27_33
nav_LBB27_59:
        add r10d, 6
        mov dword[rbp - 44], r10d
        mov rdi, r13
        jmp nav_LBB27_4
nav_LBB27_60:
        push 63
        pop rax
        mov r10d, r14d
        jmp nav_LBB27_33
nav_LBB27_61:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
nav_number:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        mov r9d, ecx
        mov r10, rdx
        lea rcx, [rbp - 9]
        mov byte[rcx], 0
        push 10
        pop r11
nav_LBB28_1:
        mov rax, r10
        xor edx, edx
        div r11
        or dl, 48
        mov byte[rcx - 1], dl
        dec rcx
        cmp r10, 10
        setae dl
        cmp r9d, 2
        lea r9d, [r9 - 1]
        setge r10b
        or r10b, dl
        mov r10, rax
        jne nav_LBB28_1
        push 20
        pop rdx
        call nav_text
        add rsp, 32
        pop rbp
        ret
nav_track:
        push rbp
        mov rbp, rsp
        mov r9d, dword[client_height]
        lea eax, [r9 - 71]
        push 19
        pop rcx
        cdq
        idiv ecx
        imul esi, eax, 19
        mov rdi, qword[nav_list]
        mov r8d, dword[rdi + 819216]
        mov ecx, r8d
        sub ecx, eax
        setle dl
        cmp r9d, 90
        setl r9b
        or r9b, dl
        jne nav_LBB29_1
        imul eax, esi
        cdq
        idiv r8d
        cmp eax, 10
        push 9
        pop r8
        cmovge r8d, eax
        sub esi, r8d
        mov eax, dword[rdi + 819224]
        imul eax, esi
        cdq
        idiv ecx
        mov rdx, rsi
        shl rdx, 32
        shl rax, 32
        or rcx, rax
        mov esi, r8d
        jmp nav_LBB29_3
nav_LBB29_1:
        xor edx, edx
        xor ecx, ecx
nav_LBB29_3:
        mov eax, esi
        or rax, rdx
        mov rdx, rcx
        pop rbp
        ret
marked:
        push rbp
        mov rbp, rsp
        mov rcx, qword[nav_list]
        mov edx, dword[rcx + 819216]
        xor esi, esi
        test edx, edx
        cmovle edx, esi
        xor eax, eax
nav_LBB30_1:
        cmp rdx, rsi
        je nav_LBB30_2
        movzx edi, byte[rcx + rsi + 786448]
        add eax, edi
        inc rsi
        jmp nav_LBB30_1
nav_LBB30_2:
        pop rbp
        ret
name_cells:
        push rbp
        mov rbp, rsp
        mov cl, byte[rdi]
        add cl, 29
        push 1
        pop rax
        cmp cl, 6
        ja nav_LBB31_3
        cmp byte[rdi + 1], -65
        jg nav_LBB31_3
        xor eax, eax
        cmp byte[rdi + 2], -64
        setl al
        inc eax
nav_LBB31_3:
        pop rbp
        ret
next_char:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov edx, edi
        lea rcx, [prompt]
        cmp byte[rdx + rcx], 0
        je nav_LBB32_2
nav_LBB32_1:
        inc eax
        cmp byte[rax + rcx], -64
        jl nav_LBB32_1
nav_LBB32_2:
        pop rbp
        ret
nav_mapping:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        mov qword[rbp - 56], rsi
        cmp byte[rsi], 0
        je nav_LBB33_1
        mov qword[rbp - 48], rdx
        mov r9, 17596481021441
        mov r10, 17596481012224
nav_LBB33_3:
        mov r12b, byte[rdi]
        test r12b, r12b
        je nav_LBB33_1
        mov rbx, rdi
        inc rdi
        xor r14d, r14d
        xor r15d, r15d
        mov rcx, 4294967296
        mov rdx, 288230376151720961
nav_LBB33_5:
        cmp r12b, 58
        ja nav_LBB33_7
        movzx eax, r12b
        bt rdx, rax
        jb nav_LBB33_8
nav_LBB33_7:
        mov r12b, byte[rdi]
        inc r15d
        inc rdi
        add r14, rcx
        jmp nav_LBB33_5
nav_LBB33_8:
        cmp r12b, 58
        jne nav_LBB33_9
        test r15d, r15d
        sete al
        cmp r15d, 4096
        setge r8b
        or r8b, al
        jne nav_LBB33_3
nav_LBB33_14:
        movzx r12d, byte[rdi]
        cmp r12, 44
        ja nav_LBB33_17
        bt r10, r12
        jae nav_LBB33_16
        inc rdi
        jmp nav_LBB33_14
nav_LBB33_16:
        mov eax, 9217
        bt rax, r12
        jb nav_LBB33_10
nav_LBB33_17:
        xor r11d, r11d
        mov r13, rdi
nav_LBB33_18:
        cmp r12b, 44
        ja nav_LBB33_32
        movzx eax, r12b
        bt r9, rax
        jb nav_LBB33_20
nav_LBB33_32:
        mov r12b, byte[r13 + 1]
        inc r13
        inc r11
        jmp nav_LBB33_18
nav_LBB33_20:
        mov r12, qword[rbp - 56]
nav_LBB33_21:
        mov r8, r12
        mov rax, r11
        cmp rdi, r13
        jae nav_LBB33_24
        movsx r11d, byte[r8]
        test r11d, r11d
        je nav_LBB33_24
        movsx r12d, byte[rdi]
        lea edx, [r12 - 65]
        lea esi, [r12 + 32]
        cmp edx, 26
        cmovae esi, r12d
        lea edx, [r11 - 65]
        lea ecx, [r11 + 32]
        cmp edx, 26
        cmovae ecx, r11d
        lea r12, [r8 + 1]
        lea r11, [rax - 1]
        inc rdi
        cmp esi, ecx
        je nav_LBB33_21
nav_LBB33_24:
        mov rdi, r13
        test rax, rax
        jne nav_LBB33_14
        cmp byte[r8], 0
        mov rdi, r13
        jne nav_LBB33_14
        jmp nav_LBB33_26
nav_LBB33_9:
        dec rdi
        jmp nav_LBB33_10
nav_LBB33_12:
        mov r12b, byte[rdi + 1]
        inc rdi
nav_LBB33_10:
        cmp r12b, 13
        je nav_LBB33_12
        movzx eax, r12b
        cmp eax, 10
        jne nav_LBB33_3
        jmp nav_LBB33_12
nav_LBB33_1:
        xor eax, eax
        jmp nav_LBB33_30
nav_LBB33_26:
        xor eax, eax
        test r15d, r15d
        cmovle r15d, eax
        mov rdx, qword[rbp - 48]
nav_LBB33_27:
        cmp r15, rax
        je nav_LBB33_29
        mov cl, byte[rbx + rax]
        mov byte[rdx + rax], cl
        inc rax
        jmp nav_LBB33_27
nav_LBB33_29:
        sar r14, 32
        mov byte[rdx + r14], 0
        push 1
        pop rax
nav_LBB33_30:
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
end_batch:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rdi
        mov qword[batch.5], rdi
        mov byte[batch.14], 0
        push 1
        pop rdi
        call close_stream
        xor ebx, ebx
        cmp byte[batch.3], 0
        je nav_LBB34_2
        mov ebx, dword[batch.2]
nav_LBB34_2:
        test r14, r14
        sete r12b
        lea rsi, [nav_L_str_50]
        cmovne rsi, r14
        lea r15, [batch_message]
        mov rdi, r15
        call ft_append
        lea rsi, [nav_L_str_51]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        lea rsi, [nav_L_str_52]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch.1]
        mov rdi, rax
        call ft_number
        lea rsi, [nav_L_str_53]
        mov rdi, rax
        call ft_append
        and dword[dialog], 0
        mov qword[status], r15
        mov cl, byte[batch.7]
        and r12b, cl
        cmp r12b, 1
        jne nav_LBB34_7
        cmp dword[batch.0], 10
        jne nav_LBB34_4
        mov rdi, qword[ft_seen]
        call ft_pop_at
        cmp dword[batch.0], 10
        lea rax, [nav_L_str_54]
        lea rsi, [nav_L_str_55]
        cmove rsi, rax
        jmp nav_LBB34_6
nav_LBB34_7:
        not cl
        test ebx, ebx
        setne dl
        mov eax, dword[batch.12]
        test eax, eax
        setne sil
        or sil, cl
        or sil, dl
        test sil, 1
        jne nav_LBB34_9
        mov qword[status], r14
        xor eax, eax
        jmp nav_LBB34_9
nav_LBB34_4:
        lea rsi, [nav_L_str_55]
nav_LBB34_6:
        lea rdi, [batch_message]
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        cmp ebx, 1
        lea rcx, [nav_L_str_56]
        lea rsi, [nav_L_str_57]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        mov eax, dword[batch.12]
nav_LBB34_9:
        or ebx, eax
        je nav_LBB34_12
        mov rbx, qword[status]
        mov edi, 819236
        add rdi, qword[nav_list]
        xor esi, esi
        call nav_visit
        test eax, eax
        je nav_LBB34_12
        mov qword[status], rbx
nav_LBB34_12:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
nav_confirm:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, dword[dialog]
        and dword[dialog], 0
        cmp r14d, 7
        je nav_LBB35_4
        cmp r14d, 6
        je nav_LBB35_5
        lea rdi, [prompt]
        cmp r14d, 1
        jne nav_LBB35_12
        push 1
        pop rsi
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp nav_visit
nav_LBB35_5:
        lea r15, [erase_marked.selected_rows]
        mov qword[batch.4], r15
        call marked
        mov ebx, eax
        xor r12d, r12d
        mov byte[batch.3], r12b
        and dword[batch.2], 0
        and dword[batch.1], 0
        mov byte[batch.14], r12b
        and dword[batch.12], 0
        mov byte[batch.7], r12b
        and dword[batch.8], 0
        mov dword[batch.0], 11
        mov rax, qword[media_generation]
        mov qword[batch.16], rax
        mov r13, qword[nav_list]
        xor r14d, r14d
nav_LBB35_6:
        cmp r14d, dword[r13 + 819216]
        jge nav_LBB35_7
        mov edi, r14d
        mov esi, ebx
        call picked
        test eax, eax
        je nav_LBB35_11
        mov eax, r12d
        lea ecx, [r12 + 1]
        mov dword[batch.1], ecx
        mov dword[r15 + 4*rax], r14d
        mov r12d, ecx
nav_LBB35_11:
        inc r14d
        jmp nav_LBB35_6
nav_LBB35_7:
        test r12d, r12d
        je nav_LBB35_24
        call clock_ticks
        mov qword[batch.17], rax
        mov dword[dialog], 8
        jmp nav_LBB35_24
nav_LBB35_4:
        xor edi, edi
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp paste_pass
nav_LBB35_12:
        mov esi, 4096
        call ft_name
        test eax, eax
        je nav_LBB35_14
        mov r15, qword[nav_list]
        lea rbx, [r15 + 819236]
        lea rdi, [nav_confirm.path]
        lea rdx, [prompt]
        mov rsi, rbx
        call nav_join
        test eax, eax
        je nav_LBB35_14
        cmp r14d, 5
        jne nav_LBB35_19
        movsxd rax, dword[r15 + 819220]
        imul rax, rax, 24
        mov rdx, qword[r15 + rax + 32]
        lea rdi, [nav_confirm.old]
        mov rsi, rbx
        call nav_join
        test eax, eax
        je nav_LBB35_17
        mov rcx, qword[media_generation]
        lea rsi, [nav_confirm.old]
        lea rdx, [nav_confirm.path]
        push 3
        pop rdi
        jmp nav_LBB35_20
nav_LBB35_14:
        lea rax, [nav_L_str_58]
nav_LBB35_23:
        mov qword[status], rax
nav_LBB35_24:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
nav_LBB35_19:
        xor eax, eax
        cmp r14d, 4
        setne al
        lea edi, [4*rax + 1]
        mov rcx, qword[media_generation]
        lea rsi, [nav_confirm.path]
        xor edx, edx
nav_LBB35_20:
        call kfm_mutate
        test rax, rax
        je nav_LBB35_22
        cmp rax, -4
        lea rax, [nav_L_str_60]
        lea rcx, [nav_L_str_61]
        cmove rcx, rax
        mov qword[status], rcx
        jmp nav_LBB35_24
nav_LBB35_22:
        call nav_refresh
        lea rdi, [prompt]
        call nav_find
        mov edi, eax
        xor esi, esi
        xor edx, edx
        call choose
        lea rax, [nav_L_str_62]
        jmp nav_LBB35_23
nav_LBB35_17:
        lea rax, [nav_L_str_59]
        jmp nav_LBB35_23
nav_invoke:
        and dword[dialog], 0
        cmp edi, 9
        je nav_LBB36_15
        cmp edi, 1
        je nav_LBB36_18
        cmp edi, 2
        je nav_LBB36_17
        cmp edi, 3
        je begin_paste
        cmp edi, 4
        je nav_LBB36_11
        cmp edi, 5
        je nav_LBB36_14
        cmp edi, 6
        je nav_LBB36_13
        cmp edi, 7
        je nav_LBB36_10
        cmp edi, 8
        je nav_refresh
        jmp open_current
nav_LBB36_10:
        push 4
        jmp nav_LBB36_12
nav_LBB36_11:
        push 5
        jmp nav_LBB36_12
nav_LBB36_13:
        push 3
        jmp nav_LBB36_12
nav_LBB36_14:
        push 6
nav_LBB36_12:
        pop rdi
        jmp nav_start_edit
nav_LBB36_15:
        push rbp
        mov rbp, rsp
        lea rdx, [nav_L_str_63]
        lea rcx, [nav_L_str_64]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        pop rbp
        js nav_LBB36_19
        ret
nav_LBB36_17:
        xor edi, edi
        jmp nav_stage
nav_LBB36_18:
        push 1
        pop rdi
        jmp nav_stage
nav_LBB36_19:
        lea rax, [nav_L_str_65]
        mov qword[status], rax
        ret
move_editor:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, esi
        xor eax, eax
        cmp di, 327
        je nav_LBB37_13
        cmp edi, 331
        je nav_LBB37_5
        cmp edi, 333
        je nav_LBB37_9
        cmp edi, 335
        jne nav_LBB37_16
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        jmp nav_LBB37_13
nav_LBB37_5:
        mov edi, dword[caret]
        test ebx, ebx
        jne nav_LBB37_8
        mov eax, dword[anchor]
        cmp eax, edi
        jne nav_LBB37_7
nav_LBB37_8:
        call prev_char
        jmp nav_LBB37_13
nav_LBB37_9:
        mov edi, dword[caret]
        test ebx, ebx
        jne nav_LBB37_12
        mov eax, dword[anchor]
        cmp eax, edi
        jne nav_LBB37_11
nav_LBB37_12:
        call next_char
nav_LBB37_13:
        mov dword[caret], eax
        test ebx, ebx
        jne nav_LBB37_15
        mov dword[anchor], eax
nav_LBB37_15:
        and qword[edit_error], 0
        push 1
        pop rax
nav_LBB37_16:
        add rsp, 8
        pop rbx
        pop rbp
        ret
nav_LBB37_7:
        cmova eax, edi
        jmp nav_LBB37_13
nav_LBB37_11:
        cmovb eax, edi
        jmp nav_LBB37_13
parent_dir:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, 819236
        add rbx, qword[nav_list]
        lea r14, [parent_dir.path]
        mov rdi, r14
        mov rsi, rbx
        call copy_path
        mov rdi, r14
        call nav_length
        xor ecx, ecx
        cmp byte[parent_dir.path], 47
        mov r15d, eax
        setne cl
        lea eax, [2*rcx + 1]
        cmp r15d, eax
        jle nav_LBB38_6
        mov ecx, r15d
        inc r15d
nav_LBB38_2:
        mov edx, ecx
        cmp eax, ecx
        jge nav_LBB38_3
        dec r15d
        cmp byte[rcx + r14 - 1], 47
        lea rcx, [rcx - 1]
        jne nav_LBB38_2
        jmp nav_LBB38_5
nav_LBB38_3:
        mov r15d, eax
nav_LBB38_5:
        xor ecx, ecx
        cmp eax, edx
        setl cl
        mov eax, r15d
        sub eax, ecx
        mov byte[rax + r14], 0
        push 1
        pop rsi
        mov rdi, r14
        call nav_visit
        test eax, eax
        je nav_LBB38_6
        mov eax, r15d
        add rbx, rax
        mov rdi, rbx
        call nav_find
        mov edi, eax
        xor esi, esi
        xor edx, edx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp choose
nav_LBB38_6:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
open_current:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, qword[nav_list]
        cmp dword[rbx + 819216], 0
        je nav_LBB39_13
        movsxd rax, dword[rbx + 819220]
        imul r14, rax, 24
        lea rsi, [rbx + 819236]
        mov rdx, qword[rbx + r14 + 32]
        lea rdi, [open_current.path]
        call nav_join
        test eax, eax
        je nav_LBB39_2
        lea rax, [rbx + r14]
        add rax, 16
        test byte[rax], 16
        jne nav_LBB39_14
        mov ebx, 1976400
        add rbx, qword[nav_store]
        mov rdi, qword[rax + 16]
        call extension
        lea rdx, [open_current.app]
        mov rdi, rbx
        mov rsi, rax
        call nav_mapping
        test eax, eax
        je nav_LBB39_10
        xor ecx, ecx
        lea r14, [open_current.aliases]
        lea rbx, [open_current.app]
nav_LBB39_6:
        lea r15, [rcx + 16]
        cmp r15, 304
        je nav_LBB39_9
        mov rsi, qword[rcx + r14]
        mov rdi, rbx
        call nav_cmp
        mov rcx, r15
        test eax, eax
        jne nav_LBB39_6
        mov rdx, qword[r15 + r14 - 8]
        lea rsi, [nav_L_str_107]
        mov rdi, rbx
        call nav_join
        mov rdi, rbx
        call nav_length
        movsxd rdi, eax
        add rdi, rbx
        lea rsi, [nav_L_str_108]
        call copy_path
nav_LBB39_9:
        lea rdx, [open_current.app]
        lea rcx, [open_current.path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns nav_LBB39_13
nav_LBB39_10:
        lea rdi, [open_current.path]
        call kfm_open
        test rax, rax
        jns nav_LBB39_13
        lea rax, [nav_L_str_109]
        jmp nav_LBB39_12
nav_LBB39_2:
        lea rax, [nav_L_str_59]
nav_LBB39_12:
        mov qword[status], rax
nav_LBB39_13:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
nav_LBB39_14:
        lea rdi, [open_current.path]
        push 1
        pop rsi
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp nav_visit
nav_start_edit:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        lea eax, [rbx - 5]
        cmp eax, 1
        ja nav_LBB40_2
        mov rax, qword[nav_list]
        cmp dword[rax + 819216], 0
        je nav_LBB40_11
nav_LBB40_2:
        mov dword[dialog], ebx
        cmp ebx, 5
        je nav_LBB40_6
        cmp ebx, 1
        jne nav_LBB40_4
        mov r14d, 819236
        add r14, qword[nav_list]
        jmp nav_LBB40_7
nav_LBB40_6:
        mov rax, qword[nav_list]
        movsxd rcx, dword[rax + 819220]
        imul rcx, rcx, 24
        mov r14, qword[rax + rcx + 32]
        jmp nav_LBB40_7
nav_LBB40_4:
        lea r14, [nav_L_str_8]
nav_LBB40_7:
        mov rdi, r14
        mov esi, 4096
        call ft_length
        xor edx, edx
        cmp eax, 4096
        cmove eax, edx
        lea rcx, [prompt]
nav_LBB40_8:
        cmp rax, rdx
        je nav_LBB40_10
        mov sil, byte[r14 + rdx]
        mov byte[rdx + rcx], sil
        inc rdx
        jmp nav_LBB40_8
nav_LBB40_10:
        xor edx, edx
        cmp ebx, 1
        setne dl
        mov byte[rax + rcx], 0
        and dword[view_start], 0
        mov dword[caret], eax
        and dword[anchor], 0
        mov dword[single_component], edx
        and qword[edit_error], 0
nav_LBB40_11:
        pop rbx
        pop r14
        pop rbp
        ret
nav_popup:
        push rbp
        mov rbp, rsp
        mov eax, dword[client_width]
        lea ecx, [rax - 136]
        cmp edi, ecx
        cmovl ecx, edi
        xor edx, edx
        cmp eax, 136
        cmovl ecx, edx
        mov dword[menu_x], ecx
        mov eax, -204
        add eax, dword[client_height]
        cmp esi, eax
        mov ecx, eax
        cmovl ecx, esi
        or eax, esi
        cmovs ecx, edx
        mov dword[menu_y], ecx
        and dword[menu_at], 0
        mov dword[dialog], 2
        pop rbp
        ret
nav_order:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, qword[nav_list]
        cmp dword[rbx + 819216], 0
        je nav_LBB42_1
        movsxd rax, dword[rbx + 819220]
        imul rax, rax, 24
        mov r14, qword[rbx + rax + 32]
        jmp nav_LBB42_3
nav_LBB42_1:
        lea r14, [nav_L_str_8]
nav_LBB42_3:
        mov eax, dword[sorting]
        xor eax, edi
        xor ecx, ecx
        or eax, dword[nav_reverse]
        sete cl
        mov dword[nav_reverse], ecx
        mov dword[sorting], edi
        mov rdi, rbx
        call arrange
        mov ecx, dword[rbx + 819216]
        lea rdx, [rbx + 32]
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
nav_LBB42_4:
        cmp rcx, rax
        je nav_LBB42_7
        cmp qword[rdx], r14
        je nav_LBB42_8
        inc rax
        add rdx, 24
        jmp nav_LBB42_4
nav_LBB42_7:
        pop rbx
        pop r14
        pop rbp
        ret
nav_LBB42_8:
        mov dword[rbx + 819220], eax
        mov dword[rbx + 819228], eax
        pop rbx
        pop r14
        pop rbp
        jmp reveal
nav_refresh:
        push rbp
        mov rbp, rsp
        call configure
        mov edi, 819236
        add rdi, qword[nav_list]
        xor esi, esi
        call nav_visit
        test eax, eax
        jne nav_LBB43_2
        lea rax, [nav_L_str_110]
        mov qword[status], rax
nav_LBB43_2:
        pop rbp
        ret
nav_stage:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r12d, 819236
        add r12, qword[nav_list]
        xor r15d, r15d
        cmp edi, 1
        adc r15d, 3
        mov rbx, qword[media_generation]
        mov rdi, r12
        mov esi, 4096
        call ft_length
        mov esi, eax
        lea eax, [rsi - 4096]
        lea r14, [nav_L_str_111]
        cmp eax, -4095
        jb nav_LBB44_31
        mov rdi, r12
        mov r13, rsi
        call ft_directory
        test eax, eax
        je nav_LBB44_31
        call ft_allocate
        test eax, eax
        je nav_LBB44_31
        mov r14, qword[transfer]
        mov dword[r14], 826690635
        mov qword[r14 + 8], rbx
        mov dword[r14 + 4], r15d
        and dword[r14 + 16], 0
        mov rdi, r13
        mov eax, edi
        and edi, 4088
        lea ecx, [rdi + 8]
        add edi, 32
        mov dword[ft_used], edi
        mov dword[r14 + 20], edi
        lea rdx, [r14 + 24]
        mov qword[rbp - 64], rdx
        xor edx, edx
nav_LBB44_4:
        cmp rcx, rdx
        je nav_LBB44_9
        cmp rdx, rax
        jae nav_LBB44_6
        mov sil, byte[r12 + rdx]
        jmp nav_LBB44_8
nav_LBB44_6:
        xor esi, esi
nav_LBB44_8:
        mov byte[r14 + rdx + 24], sil
        inc rdx
        jmp nav_LBB44_4
nav_LBB44_9:
        mov rbx, rdi
        call marked
        mov rsi, rbx
        mov dword[rbp - 44], eax
        mov rax, qword[nav_list]
        mov qword[rbp - 80], rax
        add rax, 16
        mov qword[rbp - 72], rax
        xor r15d, r15d
        xor r13d, r13d
nav_LBB44_10:
        mov rax, qword[rbp - 80]
        movsxd rax, dword[rax + 819216]
        cmp r13, rax
        jge nav_LBB44_26
        mov qword[rbp - 56], rsi
        mov edi, r13d
        mov esi, dword[rbp - 44]
        call picked
        test eax, eax
        je nav_LBB44_12
        imul rax, r13, 24
        mov rcx, qword[rbp - 72]
        mov rbx, qword[rcx + rax + 8]
        mov r15, qword[rcx + rax + 16]
        movsd xmm0, qword[rcx + rax]
        movaps dqword[rbp - 96], xmm0
        mov rdi, r15
        mov esi, 4096
        call ft_name
        test eax, eax
        je nav_LBB44_14
        mov r12d, eax
        lea rdi, [ft_source]
        mov rsi, qword[rbp - 64]
        mov rdx, r15
        mov ecx, eax
        call ft_join
        test eax, eax
        je nav_LBB44_14
        mov eax, r12d
        and eax, -8
        lea ecx, [rax + 24]
        mov edx, 1048576
        mov rsi, qword[rbp - 56]
        sub edx, esi
        cmp ecx, edx
        ja nav_LBB44_17
        add eax, 8
        mov edi, esi
        lea rdx, [r14 + rdi]
        mov qword[r14 + rdi], rbx
        pshufd xmm0, dqword[rbp - 96], 225
        movq qword[r14 + rdi + 8], xmm0
        mov r9d, r12d
        xor edi, edi
nav_LBB44_19:
        cmp rax, rdi
        je nav_LBB44_24
        cmp rdi, r9
        jae nav_LBB44_21
        mov r8b, byte[r15 + rdi]
        jmp nav_LBB44_23
nav_LBB44_21:
        xor r8d, r8d
nav_LBB44_23:
        mov byte[rdx + rdi + 16], r8b
        inc rdi
        jmp nav_LBB44_19
nav_LBB44_24:
        add esi, ecx
        mov dword[ft_used], esi
        mov r15d, dword[r14 + 16]
        inc r15d
        mov dword[r14 + 16], r15d
        and qword[status], 0
        jmp nav_LBB44_25
nav_LBB44_12:
        mov rsi, qword[rbp - 56]
nav_LBB44_25:
        inc r13
        jmp nav_LBB44_10
nav_LBB44_14:
        lea r14, [nav_L_str_112]
        jmp nav_LBB44_31
nav_LBB44_26:
        test r15d, r15d
        je nav_LBB44_27
        mov rdi, r14
        call ft_push
        test rax, rax
        je nav_LBB44_30
        lea r14, [nav_L_str_115]
        jmp nav_LBB44_31
nav_LBB44_17:
        lea r14, [nav_L_str_113]
        jmp nav_LBB44_31
nav_LBB44_27:
        lea r14, [nav_L_str_114]
        jmp nav_LBB44_31
nav_LBB44_30:
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea rax, [nav_L_str_116]
        lea r14, [nav_L_str_117]
        cmove r14, rax
nav_LBB44_31:
        mov qword[status], r14
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
begin_paste:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, qword[media_generation]
        call ft_allocate
        test eax, eax
        je nav_LBB45_1
        mov rdi, qword[transfer]
        lea rdx, [ft_seen]
        mov esi, 1048576
        call ft_read
        mov rbx, rax
        add rax, -1048577
        lea r15, [nav_L_str_119]
        cmp rax, -1048552
        jb nav_LBB45_14
        mov r13, qword[transfer]
        cmp dword[r13], 826690635
        jne nav_LBB45_14
        mov r12d, dword[r13 + 4]
        lea eax, [r12 - 3]
        cmp eax, 1
        ja nav_LBB45_14
        mov eax, dword[r13 + 16]
        test eax, eax
        je nav_LBB45_14
        cmp qword[r13 + 8], r14
        jne nav_LBB45_7
        mov dword[rbp - 44], eax
        mov dword[ft_used], ebx
        lea esi, [rbx - 24]
        lea rdi, [r13 + 24]
        mov qword[rbp - 56], rdi
        mov dword[rbp - 48], esi
        call ft_length
        lea r15, [nav_L_str_121]
        test eax, eax
        je nav_LBB45_14
        mov r14d, eax
        cmp eax, dword[rbp - 48]
        sete al
        cmp r14d, 4096
        setae cl
        or cl, al
        jne nav_LBB45_14
        mov rdi, qword[rbp - 56]
        mov esi, r14d
        call ft_directory
        test eax, eax
        je nav_LBB45_14
        and r14d, 4088
        add r14d, 32
        cmp r14d, dword[r13 + 20]
        mov esi, dword[rbp - 44]
        jne nav_LBB45_14
        lea r15, [nav_L_str_122]
        sub ebx, r14d
        jb nav_LBB45_14
        push 24
        pop rcx
        mov eax, ebx
        xor edx, edx
        div ecx
        cmp esi, eax
        ja nav_LBB45_14
        cmp r12d, 3
        lea rax, [nav_L_str_123]
        lea rsi, [nav_L_str_124]
        cmove rsi, rax
        lea rdi, [ft_message]
        call ft_append
        mov esi, dword[r13 + 16]
        mov rdi, rax
        call ft_number
        cmp dword[r13 + 16], 1
        lea rcx, [nav_L_str_125]
        lea rsi, [nav_L_str_126]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        and qword[status], 0
        push 1
        pop rdi
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp paste_pass
nav_LBB45_1:
        lea r15, [nav_L_str_118]
nav_LBB45_14:
        mov qword[status], r15
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
nav_LBB45_7:
        lea r15, [nav_L_str_120]
        jmp nav_LBB45_14
ft_append:
        push rbp
        mov rbp, rsp
        mov rax, rdi
nav_LBB46_1:
        mov cl, byte[rsi]
        test cl, cl
        je nav_LBB46_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp nav_LBB46_1
nav_LBB46_3:
        mov byte[rax], 0
        pop rbp
        ret
ft_number:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        push 10
        pop r14
        cmp esi, 10
        jb nav_LBB47_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call ft_number
        mov rdi, rax
nav_LBB47_2:
        mov eax, ebx
        xor edx, edx
        div r14d
        or dl, 48
        lea rax, [rdi + 1]
        mov byte[rdi], dl
        mov byte[rdi + 1], 0
        pop rbx
        pop r14
        pop rbp
        ret
paste_pass:
        push rbp
        mov rbp, rsp
        mov byte[batch.7], 1
        mov dword[batch.8], edi
        mov rax, qword[transfer]
        mov ecx, dword[rax + 16]
        mov dword[batch.1], ecx
        mov ecx, dword[rax + 20]
        mov dword[batch.9], ecx
        xor ecx, ecx
        mov byte[batch.3], cl
        and dword[batch.2], 0
        xor edx, edx
        cmp dword[rax + 4], 3
        sete dl
        lea edx, [8*rdx + 2]
        and dword[batch.12], 0
        mov dword[batch.0], edx
        mov byte[batch.14], cl
        mov rax, qword[rax + 8]
        mov qword[batch.16], rax
        call clock_ticks
        mov qword[batch.17], rax
        mov dword[dialog], 8
        pop rbp
        ret
ft_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        call ft_length
        test eax, eax
        sete dl
        cmp eax, r14d
        sete sil
        xor ecx, ecx
        or sil, dl
        je nav_LBB49_1
nav_LBB49_11:
        mov eax, ecx
        pop rbx
        pop r14
        pop rbp
        ret
nav_LBB49_1:
        cmp byte[rbx], 46
        jne nav_LBB49_5
        cmp eax, 1
        je nav_LBB49_11
        cmp eax, 2
        jne nav_LBB49_5
        cmp byte[rbx + 1], 46
        je nav_LBB49_11
nav_LBB49_5:
        mov edx, eax
        xor esi, esi
        mov rdi, 35184372090881
nav_LBB49_6:
        cmp rdx, rsi
        je nav_LBB49_7
        movzx r8d, byte[rbx + rsi]
        xor ecx, ecx
        lea r9d, [r8 - 47]
        cmp r9d, 45
        ja nav_LBB49_10
        bt rdi, r9
        jb nav_LBB49_11
nav_LBB49_10:
        inc rsi
        cmp r8b, 31
        ja nav_LBB49_6
        jmp nav_LBB49_11
nav_LBB49_7:
        mov ecx, eax
        jmp nav_LBB49_11
nav_join:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r12, rsi
        mov r14, rdi
        mov rdi, rsi
        call nav_length
        mov r15d, eax
        mov rdi, rbx
        call nav_length
        mov ecx, eax
        test eax, eax
        setne al
        test r15d, r15d
        setne dl
        and dl, al
        xor eax, eax
        cmp dl, 1
        jne nav_LBB50_5
        movsxd r13, r15d
        xor edx, edx
        cmp byte[r13 + r12 - 1], 47
        setne dl
        add ecx, r15d
        add ecx, edx
        cmp ecx, 4095
        jg nav_LBB50_5
        mov rdi, r14
        mov rsi, r12
        call copy_path
        cmp byte[r14 + r13 - 1], 47
        je nav_LBB50_4
        inc r15d
        mov byte[r14 + r13], 47
        mov r13d, r15d
nav_LBB50_4:
        movsxd rax, r13d
        add r14, rax
        mov rdi, r14
        mov rsi, rbx
        call copy_path
        push 1
        pop rax
nav_LBB50_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
picked:
        push rbp
        mov rbp, rsp
        mov rax, qword[nav_list]
        movsxd rcx, edi
        cmp byte[rax + rcx + 786448], 0
        je nav_LBB51_2
        push 1
        pop rax
        jmp nav_LBB51_3
nav_LBB51_2:
        xor edi, dword[rax + 819220]
        xor eax, eax
        or esi, edi
        sete al
nav_LBB51_3:
        pop rbp
        ret
replace_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, edx
        mov r15d, esi
        mov rbx, rdi
        lea r14, [prompt]
        mov rdi, r14
        mov esi, 4096
        call ft_length
        mov ecx, dword[caret]
        mov edi, dword[anchor]
        cmp ecx, edi
        mov edx, edi
        cmovb edx, ecx
        mov r8d, edi
        cmova r8d, ecx
        mov esi, r15d
        mov r9d, eax
        sub r9d, r8d
        add r9d, edx
        mov r10d, 4096
        sub r10, r9
        cmp r10, rsi
        jbe nav_LBB52_1
        test r12d, r12d
        setne r11b
        mov r9d, dword[single_component]
        test r9d, r9d
        setne r10b
        and r10b, r11b
        xor r11d, r11d
        mov r12, 35184372090881
nav_LBB52_3:
        cmp rsi, r11
        je nav_LBB52_12
        movzx r13d, byte[rbx + r11]
        cmp r13d, 32
        jb nav_LBB52_9
        cmp r13b, 127
        je nav_LBB52_9
        test r10b, r10b
        je nav_LBB52_11
        add r13d, -47
        cmp r13d, 45
        ja nav_LBB52_11
        bt r12, r13
        jb nav_LBB52_9
nav_LBB52_11:
        inc r11
        jmp nav_LBB52_3
nav_LBB52_1:
        lea rax, [nav_L_str_68]
        jmp nav_LBB52_10
nav_LBB52_9:
        test r9d, r9d
        lea rcx, [nav_L_str_70]
        lea rax, [nav_L_str_69]
        cmove rax, rcx
        jmp nav_LBB52_10
nav_LBB52_12:
        lea r9d, [rdx + r15]
        cmp r9d, r8d
        jbe nav_LBB52_16
        lea r10d, [rax + 1]
        mov r11d, r8d
        add r15d, eax
        add r15d, edx
        sub r15d, r8d
nav_LBB52_14:
        cmp r10, r11
        jbe nav_LBB52_17
        mov al, byte[r10 + r14 - 1]
        dec r10
        mov r8d, r15d
        mov byte[r8 + r14], al
        dec r15d
        jmp nav_LBB52_14
nav_LBB52_16:
        jae nav_LBB52_17
        mov r10d, r9d
nav_LBB52_23:
        cmp r8d, eax
        ja nav_LBB52_17
        mov r11d, r8d
        mov r11b, byte[r11 + r14]
        mov r15d, r10d
        mov byte[r15 + r14], r11b
        inc r8d
        inc r10d
        jmp nav_LBB52_23
nav_LBB52_17:
        cmp rdi, rcx
        cmovb rcx, rdi
        xor eax, eax
nav_LBB52_18:
        cmp rsi, rax
        je nav_LBB52_19
        mov dil, byte[rbx + rax]
        lea r8d, [rcx + rax]
        mov byte[r8 + r14], dil
        inc rax
        jmp nav_LBB52_18
nav_LBB52_19:
        cmp dword[view_start], edx
        jbe nav_LBB52_21
        mov dword[view_start], edx
nav_LBB52_21:
        mov dword[anchor], r9d
        mov dword[caret], r9d
        xor eax, eax
nav_LBB52_10:
        mov qword[edit_error], rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
prev_char:
        push rbp
        mov rbp, rsp
        test edi, edi
        je nav_LBB53_1
        mov eax, edi
        mov ecx, edi
        dec rcx
        lea rdx, [prompt]
nav_LBB53_3:
        test ecx, ecx
        je nav_LBB53_1
        mov esi, ecx
        dec rcx
        dec eax
        cmp byte[rsi + rdx], -64
        jl nav_LBB53_3
        jmp nav_LBB53_5
nav_LBB53_1:
        xor eax, eax
nav_LBB53_5:
        pop rbp
        ret
ft_directory:
        xor eax, eax
        mov ecx, 0
        cmp esi, 3
        jb nav_LBB54_3
        mov dl, byte[rdi]
        add dl, -48
        mov ecx, 0
        cmp dl, 9
        ja nav_LBB54_3
        xor ecx, ecx
        cmp byte[rdi + 1], 58
        sete cl
        add ecx, ecx
nav_LBB54_3:
        mov edx, ecx
        cmp byte[rdi + rdx], 47
        jne nav_LBB54_21
        push rbp
        mov rbp, rsp
        push rbx
        mov edx, esi
        push 1
        pop r8
nav_LBB54_5:
        mov r9d, ecx
        lea r10d, [r9 + 1]
        cmp r10d, esi
        jae nav_LBB54_6
        mov r11d, r10d
        mov rcx, r11
nav_LBB54_8:
        cmp rdx, rcx
        je nav_LBB54_14
        movzx ebx, byte[rdi + rcx]
        cmp ebx, 47
        je nav_LBB54_15
        cmp ebx, 58
        je nav_LBB54_20
        cmp ebx, 92
        je nav_LBB54_20
        cmp bl, 32
        jb nav_LBB54_20
        inc rcx
        jmp nav_LBB54_8
nav_LBB54_14:
        mov ecx, edx
nav_LBB54_15:
        mov ebx, ecx
        sub ebx, r10d
        je nav_LBB54_20
        cmp byte[rdi + r11], 46
        jne nav_LBB54_5
        cmp ebx, 2
        je nav_LBB54_19
        cmp ebx, 1
        jne nav_LBB54_5
        jmp nav_LBB54_20
nav_LBB54_19:
        add r9d, 2
        cmp byte[rdi + r9], 46
        jne nav_LBB54_5
        jmp nav_LBB54_20
nav_LBB54_6:
        mov eax, r8d
nav_LBB54_20:
        pop rbx
        pop rbp
nav_LBB54_21:
        ret
ft_allocate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        cmp qword[transfer], 0
        jne nav_LBB55_4
        mov edi, 1048576
        call ft_workspace
        test rax, rax
        jle nav_LBB55_2
        mov qword[transfer], rax
        jmp nav_LBB55_4
nav_LBB55_2:
        xor ebx, ebx
nav_LBB55_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ft_join:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdx
        mov r12, rsi
        mov r15, rdi
        mov rdi, rsi
        mov esi, 4096
        call ft_length
        lea ecx, [rax - 4096]
        cmp ecx, -4095
        jb nav_LBB56_1
        mov ecx, eax
        xor edx, edx
nav_LBB56_4:
        cmp rcx, rdx
        je nav_LBB56_5
        mov sil, byte[r12 + rdx]
        mov byte[r15 + rdx], sil
        inc rdx
        jmp nav_LBB56_4
nav_LBB56_5:
        cmp byte[r15 + rcx - 1], 47
        je nav_LBB56_7
        inc eax
        mov byte[r15 + rcx], 47
nav_LBB56_7:
        lea ecx, [rax + rbx]
        cmp ecx, 4095
        jbe nav_LBB56_8
nav_LBB56_1:
        xor eax, eax
nav_LBB56_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
nav_LBB56_8:
        inc ebx
        mov ecx, eax
        xor edx, edx
        push 1
        pop rax
nav_LBB56_9:
        cmp rbx, rdx
        je nav_LBB56_2
        mov sil, byte[r14 + rdx]
        lea edi, [rcx + rdx]
        mov byte[r15 + rdi], sil
        inc rdx
        jmp nav_LBB56_9
nav_fold:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea ecx, [rax - 65]
        cmp ecx, 26
        jae nav_LBB57_1
nav_LBB57_3:
        add eax, 32
nav_LBB57_7:
        pop rbp
        ret
nav_LBB57_1:
        lea ecx, [rax - 192]
        cmp ecx, 31
        setb cl
        cmp eax, 215
        setne dl
        lea esi, [rax - 1040]
        cmp esi, 32
        jb nav_LBB57_3
        and dl, cl
        jne nav_LBB57_3
        mov ecx, eax
        and ecx, -16
        cmp ecx, 1024
        jne nav_LBB57_6
        or eax, 80
        jmp nav_LBB57_7
nav_LBB57_6:
        cmp eax, 1168
        mov ecx, 1169
        cmovne ecx, eax
        mov eax, ecx
        jmp nav_LBB57_7
place_caret:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        mov r14d, dword[view_start]
        lea r15, [prompt]
nav_LBB58_1:
        mov dword[caret], r14d
        test ebx, ebx
        je nav_LBB58_5
        mov edi, r14d
        cmp byte[rdi + r15], 0
        je nav_LBB58_5
        add rdi, r15
        call name_cells
        sub ebx, eax
        jb nav_LBB58_5
        mov edi, r14d
        call next_char
        mov r14d, eax
        jmp nav_LBB58_1
nav_LBB58_5:
        mov dword[anchor], r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cross_volume:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rdx, [source_path]
        push 12
        pop rbx
        mov esi, 844123478
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        lea rdx, [dest_path]
        mov esi, 844123478
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, r14
        or rcx, rax
        setns cl
        cmp r14, rax
        setne al
        and al, cl
        movzx eax, al
        pop rbx
        pop r14
        pop rbp
        ret
repaint_due:
        push rbp
        mov rbp, rsp
        call clock_ticks
        mov rdx, rax
        sub rdx, qword[batch.17]
        xor ecx, ecx
        cmp rdx, 5
        jb nav_LBB60_2
        mov qword[batch.17], rax
        push 1
        pop rcx
nav_LBB60_2:
        mov eax, ecx
        pop rbp
        ret
nav_L_str:
        db 47,0
nav_L_str_1:
        db 80,97,116,104,32,110,111,116,32,97,118,97,105,108,97,98,108,101,0
nav_L_str_2:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,0
nav_L_str_3:
        db 47,75,79,76,73,66,82,73,79,83,47,85,84,73,76,83,47,70,78,65,86,47,70,78,65,86,46,69,88,84,0
nav_L_str_4:
        db 47,75,79,76,73,66,82,73,79,83,47,85,84,73,76,83,47,70,78,65,86,47,70,78,65,86,46,83,69,84,0
nav_L_str_5:
        db 73,110,118,97,108,105,100,32,112,97,116,104,0
nav_L_str_6:
        db 67,97,110,110,111,116,32,114,101,97,100,32,100,105,114,101,99,116,111,114,121,0
nav_L_str_7:
        db 67,97,110,110,111,116,32,108,111,97,100,32,100,105,114,101,99,116,111,114,121,32,110,97,109,101,115,0
nav_L_str_8:
        db 1 dup 0
        align 4
nav_draw.labels.rel:
        dd nav_L_str_9-nav_draw.labels.rel
        dd nav_L_str_10-nav_draw.labels.rel
        dd nav_L_str_11-nav_draw.labels.rel
        dd nav_L_str_12-nav_draw.labels.rel
        dd nav_L_str_13-nav_draw.labels.rel
        dd nav_L_str_14-nav_draw.labels.rel
nav_L_str_9:
        db 84,0
nav_L_str_10:
        db 78,97,109,101,0
nav_L_str_11:
        db 69,120,116,0
nav_L_str_12:
        db 83,105,122,101,0
nav_L_str_13:
        db 77,111,100,105,102,105,101,100,0
nav_L_str_14:
        db 65,116,116,114,0
nav_L_str_15:
        db 70,53,0
nav_L_str_16:
        db 118,0
nav_L_str_17:
        db 94,0
nav_L_str_18:
        db 60,68,73,82,62,0
nav_L_str_19:
        db 45,32,32,45,32,32,32,32,32,58,0
nav_L_str_20:
        db 82,72,83,86,68,65,0
nav_L_str_21:
        db 70,105,108,101,115,58,0
nav_L_str_22:
        db 68,105,114,115,58,0
nav_L_str_23:
        db 83,101,108,101,99,116,101,100,58,0
nav_L_str_24:
        db 83,104,111,119,105,110,103,32,116,104,101,32,102,105,114,115,116,32,51,50,55,54,56,32,101,110,116,114,105,101,115,0
nav_L_str_25:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,116,104,101,32,102,117,108,108,32,108,105,115,116,0
nav_L_str_26:
        db 70,49,32,72,101,108,112,32,32,32,32,67,116,114,108,43,76,32,65,100,100,114,101,115,115,32,32,32,32,73,110,115,101,114,116,32,78,101,119,32,32,32,32,70,53,32,82,101,102,114,101,115,104,0
        align 4
options.rel:
        dd nav_L_str_42-options.rel
        dd nav_L_str_43-options.rel
        dd nav_L_str_44-options.rel
        dd nav_L_str_45-options.rel
        dd nav_L_str_37-options.rel
        dd nav_L_str_40-options.rel
        dd nav_L_str_35-options.rel
        dd nav_L_str_36-options.rel
        dd nav_L_str_46-options.rel
        dd nav_L_str_47-options.rel
nav_L_str_27:
        db 87,97,105,116,105,110,103,32,102,111,114,32,100,105,115,107,0
nav_L_str_28:
        db 67,104,101,99,107,105,110,103,0
nav_L_str_29:
        db 68,101,108,101,116,105,110,103,0
nav_L_str_30:
        db 77,111,118,105,110,103,0
nav_L_str_31:
        db 67,111,112,121,105,110,103,0
nav_L_str_32:
        db 98,121,116,101,115,0
nav_L_str_33:
        db 69,115,99,32,116,111,32,99,97,110,99,101,108,0
nav_L_str_34:
        db 67,97,110,99,101,108,0
nav_L_str_35:
        db 78,101,119,32,102,105,108,101,0
nav_L_str_36:
        db 78,101,119,32,100,105,114,0
nav_L_str_37:
        db 82,101,110,97,109,101,0
nav_L_str_38:
        db 68,101,108,101,116,101,32,115,101,108,101,99,116,101,100,32,105,116,101,109,115,63,0
nav_L_str_39:
        db 73,116,101,109,115,32,116,111,32,100,101,108,101,116,101,32,40,105,110,99,108,117,100,105,110,103,32,115,117,98,102,111,108,100,101,114,115,41,58,0
nav_L_str_40:
        db 68,101,108,101,116,101,0
nav_L_str_41:
        db 79,75,0
nav_L_str_42:
        db 79,112,101,110,0
nav_L_str_43:
        db 67,117,116,0
nav_L_str_44:
        db 67,111,112,121,0
nav_L_str_45:
        db 80,97,115,116,101,0
nav_L_str_46:
        db 82,101,102,114,101,115,104,0
nav_L_str_47:
        db 65,98,111,117,116,32,102,78,97,118,0
nav_L_str_48:
        db 67,104,101,99,107,105,110,103,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,46,46,0
nav_L_str_49:
        db 67,97,110,99,101,108,108,101,100,46,0
nav_L_str_50:
        db 68,111,110,101,46,0
nav_L_str_51:
        db 32,0
nav_L_str_52:
        db 32,111,102,32,0
nav_L_str_53:
        db 32,99,111,109,112,108,101,116,101,100,46,0
nav_L_str_54:
        db 77,111,118,101,100,32,0
nav_L_str_55:
        db 67,111,112,105,101,100,32,0
nav_L_str_56:
        db 32,105,116,101,109,46,0
nav_L_str_57:
        db 32,105,116,101,109,115,46,0
nav_L_str_58:
        db 73,110,118,97,108,105,100,32,110,97,109,101,0
nav_L_str_59:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,0
nav_L_str_60:
        db 78,97,109,101,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,0
nav_L_str_61:
        db 79,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,0
nav_L_str_62:
        db 68,111,110,101,0
nav_L_str_63:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
nav_L_str_64:
        db 47,75,79,76,73,66,82,73,79,83,47,85,84,73,76,83,47,70,78,65,86,47,65,66,79,85,84,46,84,88,84,0
nav_L_str_65:
        db 67,97,110,110,111,116,32,111,112,101,110,32,104,101,108,112,0
nav_L_str_66:
        db 67,111,117,108,100,32,110,111,116,32,99,111,112,121,32,116,104,101,32,116,101,120,116,46,0
nav_L_str_67:
        db 67,97,110,110,111,116,32,112,97,115,116,101,32,116,104,105,115,32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,97,115,32,116,101,120,116,46,0
nav_L_str_68:
        db 84,101,120,116,32,116,111,111,32,108,111,110,103,46,0
nav_L_str_69:
        db 69,110,116,101,114,32,97,32,115,105,110,103,108,101,32,110,97,109,101,32,119,105,116,104,111,117,116,32,115,101,112,97,114,97,116,111,114,115,46,0
nav_L_str_70:
        db 79,110,108,121,32,115,105,110,103,108,101,45,108,105,110,101,32,116,101,120,116,32,105,115,32,97,108,108,111,119,101,100,46,0
        align 16
open_current.aliases:
        dq nav_L_str_71
        dq nav_L_str_72
        dq nav_L_str_73
        dq nav_L_str_74
        dq nav_L_str_75
        dq nav_L_str_76
        dq nav_L_str_77
        dq nav_L_str_78
        dq nav_L_str_79
        dq nav_L_str_80
        dq nav_L_str_81
        dq nav_L_str_82
        dq nav_L_str_83
        dq nav_L_str_84
        dq nav_L_str_85
        dq nav_L_str_86
        dq nav_L_str_87
        dq nav_L_str_88
        dq nav_L_str_89
        dq nav_L_str_90
        dq nav_L_str_91
        dq nav_L_str_92
        dq nav_L_str_93
        dq nav_L_str_94
        dq nav_L_str_95
        dq nav_L_str_96
        dq nav_L_str_97
        dq nav_L_str_98
        dq nav_L_str_99
        dq nav_L_str_100
        dq nav_L_str_101
        dq nav_L_str_102
        dq nav_L_str_103
        dq nav_L_str_104
        dq nav_L_str_105
        dq nav_L_str_106
nav_L_str_71:
        db 47,115,121,115,47,116,105,110,121,112,97,100,0
nav_L_str_72:
        db 84,73,78,89,80,65,68,0
nav_L_str_73:
        db 47,115,121,115,47,109,101,100,105,97,47,107,105,118,0
nav_L_str_74:
        db 75,73,86,0
nav_L_str_75:
        db 47,115,121,115,47,110,101,116,119,111,114,107,47,119,101,98,118,105,101,119,0
nav_L_str_76:
        db 87,69,66,86,73,69,87,0
nav_L_str_77:
        db 47,115,121,115,47,102,98,50,114,101,97,100,0
nav_L_str_78:
        db 70,66,50,82,69,65,68,0
nav_L_str_79:
        db 47,115,121,115,47,100,101,118,101,108,111,112,47,99,111,98,106,0
nav_L_str_80:
        db 67,79,66,74,0
nav_L_str_81:
        db 47,115,121,115,47,115,107,105,110,99,102,103,0
nav_L_str_82:
        db 83,75,73,78,67,70,71,0
nav_L_str_83:
        db 47,115,121,115,47,114,116,102,114,101,97,100,0
nav_L_str_84:
        db 82,84,70,82,69,65,68,0
nav_L_str_85:
        db 47,115,121,115,47,100,101,118,101,108,111,112,47,99,101,100,105,116,0
nav_L_str_86:
        db 67,69,68,73,84,0
nav_L_str_87:
        db 47,115,121,115,47,109,101,100,105,97,47,112,105,120,105,101,0
nav_L_str_88:
        db 80,73,88,73,69,0
nav_L_str_89:
        db 47,115,121,115,47,109,101,100,105,97,47,109,105,100,97,109,112,0
nav_L_str_90:
        db 77,73,68,65,77,80,0
nav_L_str_91:
        db 47,115,121,115,47,109,101,100,105,97,47,108,105,115,116,112,108,97,121,0
nav_L_str_92:
        db 76,73,83,84,80,76,65,89,0
nav_L_str_93:
        db 47,115,121,115,47,115,104,101,108,108,0
nav_L_str_94:
        db 83,72,69,76,76,0
nav_L_str_95:
        db 47,115,121,115,47,51,100,47,118,105,101,119,51,100,115,0
nav_L_str_96:
        db 86,73,69,87,51,68,83,0
nav_L_str_97:
        db 47,115,121,115,47,103,114,97,112,104,0
nav_L_str_98:
        db 71,82,65,80,72,0
nav_L_str_99:
        db 47,115,121,115,47,117,110,122,0
nav_L_str_100:
        db 85,78,90,0
nav_L_str_101:
        db 47,115,121,115,47,116,97,98,108,101,0
nav_L_str_102:
        db 84,65,66,76,69,0
nav_L_str_103:
        db 47,107,111,108,105,98,114,105,111,115,47,109,101,100,105,97,47,102,112,108,97,121,0
nav_L_str_104:
        db 70,80,76,65,89,0
nav_L_str_105:
        db 47,107,111,108,105,98,114,105,111,115,47,101,109,117,108,47,101,56,48,47,101,56,48,0
nav_L_str_106:
        db 69,56,48,0
nav_L_str_107:
        db 47,80,82,79,71,82,65,77,83,0
nav_L_str_108:
        db 46,66,73,78,0
nav_L_str_109:
        db 67,97,110,110,111,116,32,111,112,101,110,32,102,105,108,101,0
nav_L_str_110:
        db 82,101,102,114,101,115,104,32,102,97,105,108,101,100,0
nav_L_str_111:
        db 67,97,110,110,111,116,32,112,114,101,112,97,114,101,32,102,105,108,101,32,108,105,115,116,46,0
nav_L_str_112:
        db 73,110,118,97,108,105,100,32,115,111,117,114,99,101,32,112,97,116,104,46,0
nav_L_str_113:
        db 70,105,108,101,32,108,105,115,116,32,116,111,111,32,108,97,114,103,101,46,32,83,101,108,101,99,116,32,102,101,119,101,114,32,101,110,116,114,105,101,115,46,0
nav_L_str_114:
        db 83,101,108,101,99,116,32,102,105,108,101,115,32,111,114,32,102,111,108,100,101,114,115,32,102,105,114,115,116,46,0
nav_L_str_115:
        db 67,97,110,110,111,116,32,112,117,116,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
nav_L_str_116:
        db 67,117,116,32,115,101,108,101,99,116,101,100,32,105,116,101,109,115,46,32,67,116,114,108,43,86,32,116,111,32,109,111,118,101,46,0
nav_L_str_117:
        db 67,111,112,105,101,100,32,102,105,108,101,32,108,105,115,116,46,32,67,116,114,108,43,86,32,116,111,32,112,97,115,116,101,46,0
nav_L_str_118:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,99,108,105,112,98,111,97,114,100,46,0
nav_L_str_119:
        db 78,111,32,117,115,97,98,108,101,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
nav_L_str_120:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
nav_L_str_121:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,111,108,100,101,114,46,0
nav_L_str_122:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,0
nav_L_str_123:
        db 77,111,118,101,32,0
nav_L_str_124:
        db 67,111,112,121,32,0
nav_L_str_125:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,104,101,114,101,63,0
nav_L_str_126:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,115,32,104,101,114,101,63,0
nav_L_str_127:
        db 67,108,105,112,98,111,97,114,100,32,99,104,97,110,103,101,100,46,32,80,97,115,116,101,32,97,103,97,105,110,46,0
nav_L_str_128:
        db 84,97,114,103,101,116,32,115,97,118,101,100,46,32,67,104,101,99,107,32,115,111,117,114,99,101,46,0
nav_L_str_129:
        db 70,111,108,100,101,114,32,114,101,109,111,118,101,100,46,32,67,104,101,99,107,32,100,105,115,107,32,115,112,97,99,101,46,0
nav_L_str_130:
        db 70,111,108,100,101,114,32,111,114,32,116,114,97,110,115,102,101,114,32,105,115,32,105,110,32,117,115,101,46,0
nav_L_str_131:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
nav_L_str_132:
        db 70,111,108,100,101,114,32,111,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
nav_L_str_133:
        db 79,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,46,0
nav_L_str_134:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,110,97,109,101,46,0
nav_L_str_135:
        db 73,110,118,97,108,105,100,32,102,105,108,101,32,112,97,116,104,46,0
nav_L_str_136:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
nav_L_str_137:
        db 67,97,110,110,111,116,32,109,111,118,101,32,97,32,114,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
nav_L_str_138:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,32,78,111,32,102,105,108,101,115,32,111,118,101,114,119,114,105,116,116,101,110,46,0
nav_L_str_139:
        db 67,97,110,110,111,116,32,99,104,101,99,107,32,100,101,115,116,105,110,97,116,105,111,110,46,0
nav_L_str_140:
        db 83,111,117,114,99,101,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
nav_L_str_141:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,82,101,102,114,101,115,104,32,116,104,101,32,100,105,114,101,99,116,111,114,121,46,0
nav_L_str_142:
        db 82,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
nav_L_str_143:
        db 70,105,108,101,32,101,120,99,101,101,100,115,32,70,65,84,51,50,32,115,105,122,101,32,108,105,109,105,116,46,0
nav_L_str_144:
        db 67,97,110,110,111,116,32,111,112,101,110,32,115,111,117,114,99,101,46,0
nav_L_str_145:
        db 67,97,110,110,111,116,32,115,116,97,103,101,32,99,111,112,121,46,0
nav_L_str_146:
        db 83,111,117,114,99,101,32,114,101,97,100,32,102,97,105,108,101,100,46,0
nav_L_str_147:
        db 67,111,112,121,32,119,114,105,116,101,32,102,97,105,108,101,100,46,0
nav_L_str_148:
        db 83,111,117,114,99,101,32,108,101,110,103,116,104,32,99,104,97,110,103,101,100,46,0
nav_L_str_149:
        db 83,111,117,114,99,101,32,105,115,32,105,110,32,117,115,101,46,0
nav_L_str_150:
        db 67,97,110,110,111,116,32,99,111,109,109,105,116,32,109,111,118,101,46,0
nav_L_str_151:
        db 67,97,110,110,111,116,32,112,117,98,108,105,115,104,32,99,111,112,121,46,0
virtual at nav_bss
        align 8
nav_store:
        rb 8
        align 4
nav_pages:
        rb 4
        align 8
media_generation:
        rb 8
        align 8
status:
        rb 8
        align 4
dialog:
        rb 4
        align 8
batch.0:
        rb 4
        align 4
batch.1:
        rb 4
        align 8
batch.2:
        rb 4
        align 4
batch.3:
        rb 1
        align 8
batch.4:
        rb 8
        align 8
batch.5:
        rb 8
        align 8
batch.7:
        rb 1
        align 4
batch.8:
        rb 4
        align 8
batch.9:
        rb 4
        align 4
batch.10:
        rb 4
        align 8
batch.11:
        rb 8
        align 8
batch.12:
        rb 4
        align 4
batch.13:
        rb 1
        align 8
batch.14:
        rb 1
        align 8
batch.15:
        rb 8
        align 8
batch.16:
        rb 8
        align 8
batch.17:
        rb 8
        align 4
dragging:
        rb 4
        align 4
retry_resize:
        rb 1
        align 8
nav_list:
        rb 8
        align 4
client_height:
        rb 4
        align 4
menu_x:
        rb 4
        align 4
client_width:
        rb 4
        align 4
menu_y:
        rb 4
        align 4
nav_page:
        rb 4
        align 8
last_click:
        rb 8
        align 8
frame:
        dq 0
        align 8
client_prefix:
        rb 8
        align 16
read_buffer:
        rb 16384
        align 4
name_blocks:
        rb 4
        align 16
name_owner:
        rb 8192
        align 8
name_base:
        rb 8
        align 4
sorting:
        rb 4
        align 4
nav_reverse:
        rb 4
        align 16
prompt:
        rb 4096
        align 8
edit_error:
        rb 8
        align 4
menu_at:
        rb 4
        align 16
ft_message:
        rb 96
        align 8
transfer:
        rb 8
        align 16
nav_entry_box.visible:
        rb 4096
        align 4
view_start:
        rb 4
        align 4
caret:
        rb 4
        align 4
anchor:
        rb 4
        align 16
type_icon.value:
        rb 4096
        align 16
batch_message:
        rb 128
        align 8
ft_seen:
        rb 8
        align 16
nav_confirm.path:
        rb 4096
        align 16
nav_confirm.old:
        rb 4096
        align 16
erase_marked.selected_rows:
        rb 131072
        align 16
name_shortcut.edit_scratch:
        rb 8192
        align 4
single_component:
        rb 4
        align 16
parent_dir.path:
        rb 4096
        align 16
open_current.path:
        rb 4096
        align 16
open_current.app:
        rb 4096
        align 4
ft_used:
        rb 4
        align 16
ft_source:
        rb 4096
        align 4
start_y:
        rb 4
        align 4
start_x:
        rb 4
        align 4
nav_direction:
        rb 4
        align 4
last_row:
        rb 4
        align 16
source_path:
        rb 4096
        align 16
dest_path:
        rb 4096
        align 16
ft_target:
        rb 4096
assert $ <= 0x1007ef000
end virtual
