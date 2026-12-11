; Generated native x86-64 assembly.
pixie_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 488
        mov rbx, rdi
        xorps xmm0, xmm0
        movups dqword[rbp - 67], xmm0
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 96], xmm0
        movaps dqword[rbp - 112], xmm0
        movaps dqword[rbp - 128], xmm0
        movaps dqword[rbp - 144], xmm0
        movaps dqword[rbp - 160], xmm0
        or dword[queued], -1
        movaps dqword[rbp - 176], xmm0
        or dword[playing], -1
        call clock_ticks
        mov dword[random_state], eax
        mov rax, 3848290697316
        mov qword[window_x], rax
        mov rax, 2942052597850
        mov qword[window_y], rax
        lea rsi, [settings]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js pixie_LBB0_3
        mov r15, rax
        push 5
        pop rdi
        lea rdx, [rbp - 464]
        mov ecx, 253
        mov rsi, rax
        xor r8d, r8d
        call native_call
        mov r14, rax
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r14, r14
        jle pixie_LBB0_3
        lea rdx, [pixie_L_str_1]
        lea r15, [rbp - 464]
        lea rcx, [rbp - 176]
        push 125
        pop r8
        mov rdi, r15
        mov esi, r14d
        call pixie_setting
        lea rdx, [pixie_L_str_2]
        mov rdi, r15
        mov esi, r14d
        xor ecx, ecx
        call load_number
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov dword[compact], ecx
        mov ecx, dword[window_x]
        lea rdx, [pixie_L_str_3]
        mov rdi, r15
        mov esi, r14d
        call load_number
        mov dword[window_x], eax
        mov ecx, dword[window_y]
        lea rdx, [pixie_L_str_4]
        mov rdi, r15
        mov esi, r14d
        call load_number
        mov dword[window_y], eax
        mov ecx, dword[window_x+4]
        lea rdx, [pixie_L_str_5]
        mov rdi, r15
        mov esi, r14d
        call load_number
        mov dword[window_x+4], eax
        mov ecx, dword[window_y+4]
        lea rdx, [pixie_L_str_6]
        mov rdi, r15
        mov esi, r14d
        call load_number
        mov dword[window_y+4], eax
pixie_LBB0_3:
        lea rdx, [pixie_L_str]
        push 13
        pop r14
        push 35
        pop rsi
        push 11
        pop rcx
        mov rdi, r14
        xor r8d, r8d
        call native_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call place
        test rbx, rbx
        je pixie_LBB0_9
        mov r14b, byte[rbx]
        test r14b, r14b
        je pixie_LBB0_9
        mov rdi, rbx
        call length
        cmp eax, 2
        setb cl
        cmp r14b, 34
        setne dl
        or dl, cl
        jne pixie_LBB0_11
        lea ecx, [rax - 1]
        cmp byte[rbx + rcx], 34
        jne pixie_LBB0_11
        add eax, -2
        cmp eax, 124
        ja pixie_LBB0_11
        inc rbx
        mov r14d, eax
        lea r15, [rbp - 176]
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov byte[rbp + r14 - 176], 0
        mov rbx, r15
        jmp pixie_LBB0_11
pixie_LBB0_9:
        cmp byte[rbp - 176], 0
        je pixie_LBB0_12
        lea rbx, [rbp - 176]
pixie_LBB0_11:
        mov rdi, rbx
        call load_folder
pixie_LBB0_12:
        call draw
        push 15
        pop r15
        mov r12, -9223372036854775792
pixie_LBB0_13:
        call picked_file
        mov rbx, rax
        test rax, rax
        je pixie_LBB0_15
        mov rdi, rbx
        call load_folder
pixie_LBB0_15:
        mov rdi, qword[player]
        test rdi, rdi
        je pixie_LBB0_20
        call child_status
        cmp rax, -12
        je pixie_LBB0_21
        and qword[player], 0
        cmp byte[stop_requested], 0
        jne pixie_LBB0_27
        test rax, rax
        je pixie_LBB0_22
        lea rax, [pixie_L_str_22]
        mov qword[status], rax
        jmp pixie_LBB0_27
pixie_LBB0_20:
        mov edi, dword[queued]
        test edi, edi
        jns pixie_LBB0_28
pixie_LBB0_21:
        test rbx, rbx
        jne pixie_LBB0_35
        jmp pixie_LBB0_36
pixie_LBB0_22:
        cmp dword[repeat_track], 0
        je pixie_LBB0_24
        mov eax, dword[playing]
        jmp pixie_LBB0_25
pixie_LBB0_24:
        xor edi, edi
        call next_track
pixie_LBB0_25:
        cmp eax, dword[count]
        jae pixie_LBB0_27
        mov dword[queued], eax
pixie_LBB0_27:
        or dword[playing], -1
        mov byte[stop_requested], 0
        mov edi, dword[queued]
pixie_LBB0_28:
        test edi, edi
        js pixie_LBB0_34
        cmp edi, dword[count]
        jae pixie_LBB0_34
        xorps xmm0, xmm0
        movaps dqword[rbp - 464], xmm0
        movaps dqword[rbp - 352], xmm0
        movaps dqword[rbp - 368], xmm0
        movaps dqword[rbp - 384], xmm0
        movaps dqword[rbp - 400], xmm0
        movaps dqword[rbp - 416], xmm0
        movaps dqword[rbp - 432], xmm0
        movaps dqword[rbp - 448], xmm0
        mov word[rbp - 464], 26669
        mov byte[rbp - 462], 32
        lea rsi, [rbp - 461]
        call full_path
        push 10
        pop rdi
        push 26
        pop rsi
        lea rdx, [pixie_L_str_23]
        lea rcx, [rbp - 464]
        xor r8d, r8d
        call native_call
        mov qword[player], rax
        test rax, rax
        jle pixie_LBB0_32
        mov edi, dword[queued]
        mov dword[playing], edi
        call select_row
        xor eax, eax
        jmp pixie_LBB0_33
pixie_LBB0_32:
        and qword[player], 0
        lea rax, [pixie_L_str_24]
pixie_LBB0_33:
        mov qword[status], rax
pixie_LBB0_34:
        or dword[queued], -1
pixie_LBB0_35:
        call draw
pixie_LBB0_36:
        call picker_process
        xor ecx, ecx
        test rax, rax
        sete dl
        setne cl
        shl ecx, 6
        mov r8, qword[player]
        test r8, r8
        sete dil
        cmove r8, rax
        xor eax, eax
        test r8, r8
        setne al
        shl eax, 8
        lea esi, [rax + rcx]
        add esi, 59
        or dil, dl
        movzx edx, dil
        neg rdx
        or rdx, 10
        mov rdi, r15
        xor ecx, ecx
        call native_call
        test rax, r12
        jne pixie_LBB0_148
        mov r14, rax
        test r14b, 1
        je pixie_LBB0_44
        call key_event
        mov rbx, rax
        shr rbx, 8
        test bl, bl
        js pixie_LBB0_44
        call modifiers
        cmp byte[deleting], 1
        jne pixie_LBB0_51
        cmp ebx, 1
        je pixie_LBB0_43
        cmp ebx, 28
        jne pixie_LBB0_44
        push 1
        pop rdi
        call remove_entry
pixie_LBB0_43:
        mov byte[deleting], 0
pixie_LBB0_44:
        test r14b, 2
        je pixie_LBB0_135
        call click_event
        cmp byte[deleting], 0
        jne pixie_LBB0_135
        mov r13d, eax
        mov ebx, eax
        shr ebx, 16
        call height
        cmp ebx, eax
        jae pixie_LBB0_135
        movzx edx, r13w
        mov ecx, dword[compact]
        test ecx, ecx
        mov esi, 128
        mov edi, 322
        cmove esi, edi
        cmp edx, esi
        jae pixie_LBB0_135
        test ecx, ecx
        je pixie_LBB0_71
        lea eax, [rdx - 106]
        cmp eax, 19
        ja pixie_LBB0_74
        cmp r13d, 983040
        jae pixie_LBB0_73
        jmp pixie_LBB0_147
pixie_LBB0_51:
        cmp ebx, 19
        je pixie_LBB0_99
        cmp ebx, 23
        je pixie_LBB0_85
        cmp ebx, 24
        je pixie_LBB0_78
        cmp ebx, 25
        je pixie_LBB0_81
        cmp ebx, 28
        je pixie_LBB0_105
        cmp ebx, 31
        je pixie_LBB0_107
        cmp ebx, 50
        je pixie_LBB0_90
        cmp ebx, 57
        je pixie_LBB0_81
        cmp ebx, 59
        je pixie_LBB0_104
        cmp ebx, 60
        je pixie_LBB0_115
        cmp ebx, 61
        je pixie_LBB0_78
        cmp ebx, 62
        je pixie_LBB0_98
        cmp ebx, 327
        je pixie_LBB0_92
        cmp ebx, 328
        je pixie_LBB0_96
        cmp ebx, 331
        je pixie_LBB0_79
        cmp ebx, 333
        je pixie_LBB0_79
        cmp ebx, 335
        je pixie_LBB0_100
        cmp ebx, 336
        je pixie_LBB0_93
        cmp ebx, 339
        je pixie_LBB0_94
        cmp ebx, 1
        jne pixie_LBB0_44
        jmp pixie_LBB0_148
pixie_LBB0_71:
        cmp r13d, 1179648
        setb cl
        cmp edx, 237
        setae sil
        and sil, cl
        cmp sil, 1
        jne pixie_LBB0_82
        cmp edx, 265
        ja pixie_LBB0_108
pixie_LBB0_73:
        call switch_mode
        jmp pixie_LBB0_135
pixie_LBB0_74:
        add r13d, -393216
        cmp r13d, 1245183
        ja pixie_LBB0_135
        lea eax, [rdx - 20]
        cmp eax, 25
        jbe pixie_LBB0_84
        lea eax, [rdx - 46]
        cmp eax, 25
        jbe pixie_LBB0_117
        add edx, -72
        cmp edx, 25
        jbe pixie_LBB0_122
        jmp pixie_LBB0_135
pixie_LBB0_78:
        call open_file_dialog
        jmp pixie_LBB0_44
pixie_LBB0_79:
        test al, 4
        jne pixie_LBB0_97
        xor edx, edx
        cmp ebx, 331
        sete dl
        or rdx, 2
        push 13
        pop rdi
        push 80
        pop rsi
        jmp pixie_LBB0_91
pixie_LBB0_81:
        call toggle
        jmp pixie_LBB0_44
pixie_LBB0_82:
        lea ecx, [r13 - 3014656]
        cmp ecx, 1376255
        ja pixie_LBB0_111
        lea eax, [rdx - 7]
        cmp eax, 38
        ja pixie_LBB0_116
pixie_LBB0_84:
        push 1
        pop rdi
pixie_LBB0_123:
        call step
        jmp pixie_LBB0_135
pixie_LBB0_85:
        cmp dword[count], 0
        je pixie_LBB0_44
        mov edi, dword[cursor]
        lea rax, [order]
        movzx eax, word[rax + 2*rdi]
        imul rbx, rax, 125
        lea rax, [names]
        add rbx, rax
        lea rsi, [rbp - 464]
        call full_path
        mov rdi, rbx
        call length
        cmp eax, 4
        jb pixie_LBB0_88
        mov eax, eax
        lea rdi, [rbx + rax]
        add rdi, -4
        lea rsi, [pixie_L_str_14]
        call compare
        test eax, eax
        je pixie_LBB0_132
pixie_LBB0_88:
        push 8
        pop rdi
        lea rsi, [rbp - 464]
        lea rdx, [rbp - 528]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je pixie_LBB0_124
        lea rax, [pixie_L_str_27]
        mov qword[status], rax
        jmp pixie_LBB0_44
pixie_LBB0_90:
        push 13
        pop rdi
        push 80
        pop rsi
        push 4
        pop rdx
pixie_LBB0_91:
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp pixie_LBB0_44
pixie_LBB0_92:
        xor edi, edi
        jmp pixie_LBB0_103
pixie_LBB0_93:
        mov edi, dword[cursor]
        inc edi
        jmp pixie_LBB0_103
pixie_LBB0_94:
        cmp dword[count], 0
        sete cl
        test al, 3
        sete al
        or al, cl
        je pixie_LBB0_114
        xor edi, edi
        call remove_entry
        jmp pixie_LBB0_44
pixie_LBB0_96:
        mov edi, dword[cursor]
        jmp pixie_LBB0_101
pixie_LBB0_97:
        xor edi, edi
        cmp ebx, 331
        sete dil
        call step
        jmp pixie_LBB0_44
pixie_LBB0_98:
        call open_folder_dialog
        jmp pixie_LBB0_44
pixie_LBB0_99:
        xor eax, eax
        cmp dword[repeat_track], 0
        sete al
        mov dword[repeat_track], eax
        jmp pixie_LBB0_44
pixie_LBB0_100:
        mov edi, dword[count]
pixie_LBB0_101:
        test edi, edi
        je pixie_LBB0_44
        dec edi
pixie_LBB0_103:
        call select_row
        jmp pixie_LBB0_44
pixie_LBB0_104:
        xor eax, eax
        cmp dword[help], 0
        sete al
        mov dword[help], eax
        jmp pixie_LBB0_44
pixie_LBB0_105:
        cmp dword[count], 0
        je pixie_LBB0_44
        mov edi, dword[cursor]
        call queue_track
        jmp pixie_LBB0_44
pixie_LBB0_107:
        xor eax, eax
        cmp dword[shuffle], 0
        sete al
        mov dword[shuffle], eax
        jmp pixie_LBB0_44
pixie_LBB0_108:
        cmp edx, 293
        ja pixie_LBB0_147
        push 13
        pop rdi
        mov rsi, r15
        push 1
        pop rdx
pixie_LBB0_110:
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp pixie_LBB0_135
pixie_LBB0_111:
        cmp r13d, 4915200
        setae cl
        add eax, -20
        cmp ebx, eax
        setb al
        and al, cl
        cmp al, 1
        jne pixie_LBB0_135
        mov ecx, dword[count]
        cmp ecx, 23
        setae al
        cmp edx, 313
        setae dl
        and dl, al
        add ebx, -75
        cmp dl, 1
        jne pixie_LBB0_118
        add ecx, -22
        imul ecx, ebx
        mov eax, ecx
        xor edx, edx
        mov ecx, 329
        div ecx
        mov dword[first], eax
        jmp pixie_LBB0_135
pixie_LBB0_114:
        mov edi, dword[cursor]
        lea rsi, [remove_path]
        call full_path
        mov byte[deleting], 1
        cmp dword[compact], 0
        je pixie_LBB0_44
pixie_LBB0_115:
        call switch_mode
        jmp pixie_LBB0_44
pixie_LBB0_116:
        lea eax, [rdx - 47]
        cmp eax, 40
        ja pixie_LBB0_121
pixie_LBB0_117:
        call toggle
pixie_LBB0_135:
        cmp byte[close_requested], 0
        jne pixie_LBB0_148
        test r14b, 8
        je pixie_LBB0_139
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov dl, byte[deleting]
        cmp dword[compact], 0
        sete cl
        not dl
        and dl, cl
        mov ecx, dword[count]
        test ecx, ecx
        setne sil
        and sil, dl
        cmp sil, 1
        jne pixie_LBB0_139
        mov ecx, ecx
        mov edx, dword[cursor]
        sub rdx, rax
        lea eax, [rcx - 1]
        cmp rdx, rcx
        mov edi, edx
        cmovge edi, eax
        test rdx, rdx
        mov eax, 0
        cmovs edi, eax
        call select_row
pixie_LBB0_139:
        test r14b, 43
        je pixie_LBB0_13
        call draw
        jmp pixie_LBB0_13
pixie_LBB0_118:
        mov eax, ebx
        xor edx, edx
        push 15
        pop rsi
        div esi
        mov ebx, eax
        add ebx, dword[first]
        cmp ebx, ecx
        jae pixie_LBB0_135
        call clock_ticks
        cmp ebx, dword[cursor]
        mov r13, rax
        sete al
        mov rcx, qword[last_click]
        test rcx, rcx
        setne dl
        mov rsi, r13
        sub rsi, rcx
        cmp rsi, 36
        setl cl
        and cl, dl
        and cl, al
        mov edi, ebx
        cmp cl, 1
        jne pixie_LBB0_133
        call queue_track
        xor r13d, r13d
        jmp pixie_LBB0_134
pixie_LBB0_121:
        lea eax, [rdx - 88]
        cmp eax, 38
        ja pixie_LBB0_130
pixie_LBB0_122:
        xor edi, edi
        jmp pixie_LBB0_123
pixie_LBB0_124:
        xor esi, esi
        mov rcx, qword[rbp - 528]
        push 1
        pop r9
        push 10
        pop r10
pixie_LBB0_125:
        mov rax, rcx
        xor edx, edx
        div r10
        mov edi, esi
        mov r8d, r9d
        or dl, 48
        lea esi, [rdi + 1]
        mov r9d, edi
        mov byte[rbp + r9 - 208], dl
        lea r9d, [r8 + 1]
        cmp rcx, 9
        mov rcx, rax
        ja pixie_LBB0_125
        mov eax, r8d
        xor ecx, ecx
        lea rbx, [detail]
pixie_LBB0_127:
        cmp rax, rcx
        je pixie_LBB0_129
        mov edx, edi
        mov dl, byte[rbp + rdx - 208]
        mov byte[rcx + rbx], dl
        inc rcx
        dec edi
        jmp pixie_LBB0_127
pixie_LBB0_129:
        mov edi, esi
        add rdi, rbx
        lea rsi, [pixie_L_str_28]
        push 7
        pop rdx
        call memcpy
        mov qword[status], rbx
        jmp pixie_LBB0_44
pixie_LBB0_130:
        lea eax, [rdx - 184]
        cmp eax, 22
        ja pixie_LBB0_141
        xor eax, eax
        cmp dword[repeat_track], 0
        sete al
        mov dword[repeat_track], eax
        jmp pixie_LBB0_135
pixie_LBB0_132:
        push 10
        pop rdi
        push 26
        pop rsi
        lea rdx, [pixie_L_str_26]
        lea rcx, [rbp - 464]
        xor r8d, r8d
        call native_call
        test rax, rax
        jg pixie_LBB0_44
        jmp pixie_LBB0_88
pixie_LBB0_133:
        call select_row
pixie_LBB0_134:
        mov qword[last_click], r13
        jmp pixie_LBB0_135
pixie_LBB0_141:
        lea eax, [rdx - 207]
        cmp eax, 23
        ja pixie_LBB0_143
        xor eax, eax
        cmp dword[shuffle], 0
        sete al
        mov dword[shuffle], eax
        jmp pixie_LBB0_135
pixie_LBB0_143:
        lea eax, [rdx - 258]
        cmp eax, 21
        ja pixie_LBB0_145
        call open_file_dialog
        jmp pixie_LBB0_135
pixie_LBB0_145:
        add edx, -288
        cmp edx, 21
        ja pixie_LBB0_135
        push 10
        pop rdi
        push 26
        pop rsi
        lea rdx, [pixie_L_str_29]
        jmp pixie_LBB0_110
pixie_LBB0_147:
        mov byte[close_requested], 1
pixie_LBB0_148:
        call stop_player
        call picker_process
        test rax, rax
        je pixie_LBB0_150
        push 13
        pop rdi
        push 2
        pop rsi
        mov rdx, rax
        xor ecx, ecx
        xor r8d, r8d
        call native_call
pixie_LBB0_150:
        lea rbx, [directory]
        mov rdi, rbx
        call length
        mov r14d, eax
        call remember_position
        lea rsi, [settings_prefix]
        push 20
        pop rdx
        lea r15, [rbp - 464]
        mov rdi, r15
        call memcpy
        lea rdi, [rbp - 444]
        mov edx, r14d
        mov rsi, rbx
        call memcpy
        lea eax, [r14 + 20]
        add r14d, 21
        mov byte[rbp + rax - 464], 10
        lea rdi, [r14 + rbp]
        add rdi, -464
        mov edx, dword[compact]
        lea rsi, [pixie_L_str_30]
        call store_number
        mov edx, dword[window_x]
        lea rsi, [pixie_L_str_31]
        mov rdi, rax
        call store_number
        mov edx, dword[window_y]
        lea rsi, [pixie_L_str_32]
        mov rdi, rax
        call store_number
        mov edx, dword[window_x+4]
        lea rsi, [pixie_L_str_33]
        mov rdi, rax
        call store_number
        mov edx, dword[window_y+4]
        lea rsi, [pixie_L_str_34]
        mov rdi, rax
        call store_number
        sub rax, r15
        lea rdx, [settings]
        push 11
        pop rdi
        xor esi, esi
        mov rcx, r15
        mov r8, rax
        call native_call
        xor eax, eax
        add rsp, 488
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
place:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, dword[compact]
        test r14, r14
        mov eax, 322
        mov r15d, 128
        cmove r15d, eax
        call height
        mov ebx, eax
        lea rax, [window_x]
        mov eax, dword[rax + 4*r14]
        lea rcx, [window_y]
        mov edx, dword[rcx + 4*r14]
        mov esi, 1024
        sub esi, r15d
        cmp eax, esi
        cmovb esi, eax
        mov ecx, 716
        sub ecx, ebx
        cmp edx, ecx
        cmovb ecx, edx
        shl ebx, 16
        or ebx, r15d
        shl ecx, 16
        or ecx, esi
        push 13
        pop rdi
        push 31
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne pixie_LBB1_2
        mov dword[placed_size], ebx
pixie_LBB1_2:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
pixie_LBB2_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne pixie_LBB2_1
        pop rbp
        ret
load_folder:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 472
        mov rbx, rdi
        call length
        mov r14d, eax
        lea eax, [r14 - 125]
        cmp eax, -125
        ja pixie_LBB3_3
        lea rax, [pixie_L_str_7]
        jmp pixie_LBB3_2
pixie_LBB3_3:
        push 8
        pop rdi
        lea rdx, [rbp - 256]
        mov rsi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je pixie_LBB3_5
        lea rax, [pixie_L_str_8]
pixie_LBB3_2:
        mov qword[status], rax
pixie_LBB3_40:
        add rsp, 472
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pixie_LBB3_5:
        mov al, 1
        mov dword[rbp - 44], eax
        test byte[rbp - 248], 16
        jne pixie_LBB3_10
        mov rdi, rbx
        call basename
        test rax, rax
        je pixie_LBB3_10
        mov r15, rax
        mov rdi, rax
        call supported
        test eax, eax
        je pixie_LBB3_41
        mov r14d, r15d
        sub r14d, ebx
        je pixie_LBB3_42
        mov dword[rbp - 44], 0
        jmp pixie_LBB3_11
pixie_LBB3_10:
        xor r15d, r15d
pixie_LBB3_11:
        mov edx, r14d
        lea rdi, [rbp - 192]
        mov rsi, rbx
        call memcpy
        cmp r14d, 1
        jne pixie_LBB3_13
        push 1
        pop r14
        jmp pixie_LBB3_15
pixie_LBB3_13:
        lea eax, [r14 - 1]
        cmp byte[rbp + rax - 192], 47
        jne pixie_LBB3_15
        lea ecx, [r14 - 2]
        cmp byte[rbp + rcx - 192], 58
        cmove eax, r14d
        mov r14d, eax
pixie_LBB3_15:
        mov eax, r14d
        mov byte[rbp + rax - 192], 0
        call media_generation
        mov rbx, rax
        push 4
        pop rdi
        lea rsi, [rbp - 192]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js pixie_LBB3_31
        mov r12, rax
        call remember_position
        or dword[queued], -1
        call stop_player
        or dword[playing], -1
        and dword[first], 0
        and dword[cursor], 0
        and dword[count], 0
        mov qword[folder_generation], rbx
        and qword[status], 0
        lea edx, [r14 + 1]
        lea rdi, [directory]
        lea rsi, [rbp - 192]
        call memcpy
        cmp byte[rbp - 44], 0
        jne pixie_LBB3_18
        mov rdi, r15
        call length
        mov rdi, r15
        mov esi, eax
        call add_entry
pixie_LBB3_18:
        mov qword[rbp - 56], r15
        lea r13, [rbp - 480]
        lea eax, [r14 - 1]
        mov qword[rbp - 64], rax
        xor r15d, r15d
pixie_LBB3_19:
        cmp dword[count], 1999
        ja pixie_LBB3_28
        mov r8d, 256
        push 13
        pop rdi
        push 30
        pop rsi
        mov rdx, r12
        lea rcx, [rbp - 512]
        call native_call
        mov r15, rax
        test rax, rax
        jle pixie_LBB3_28
        mov rdi, r13
        call length
        test byte[rbp - 512], 16
        jne pixie_LBB3_19
        mov ebx, eax
        mov rdi, r13
        call supported
        test eax, eax
        je pixie_LBB3_19
        xor eax, eax
        mov rcx, qword[rbp - 64]
        cmp byte[rbp + rcx - 192], 47
        lea ecx, [rbx + r14]
        setne al
        add eax, ecx
        cmp eax, 124
        ja pixie_LBB3_19
        cmp byte[rbp - 44], 0
        jne pixie_LBB3_26
        mov rdi, qword[rbp - 56]
        mov rsi, r13
        call compare
        test eax, eax
        je pixie_LBB3_27
pixie_LBB3_26:
        mov rdi, r13
        mov esi, ebx
        call add_entry
        jmp pixie_LBB3_19
pixie_LBB3_27:
        inc ebx
        lea rdi, [names]
        mov rsi, r13
        mov rdx, rbx
        call memcpy
        jmp pixie_LBB3_19
pixie_LBB3_28:
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r15, r15
        js pixie_LBB3_32
        cmp dword[count], 0
        mov r13, qword[rbp - 56]
        jne pixie_LBB3_34
        lea rax, [pixie_L_str_13]
        jmp pixie_LBB3_33
pixie_LBB3_31:
        lea rax, [pixie_L_str_11]
        jmp pixie_LBB3_2
pixie_LBB3_32:
        lea rax, [pixie_L_str_12]
        mov r13, qword[rbp - 56]
pixie_LBB3_33:
        mov qword[status], rax
pixie_LBB3_34:
        cmp byte[rbp - 44], 0
        jne pixie_LBB3_39
        mov r14d, dword[count]
        add r14, r14
        xor ebx, ebx
        lea r12, [order]
pixie_LBB3_36:
        cmp r14, rbx
        je pixie_LBB3_39
        movzx r15d, word[rbx + r12]
        imul rsi, r15, 125
        lea rax, [names]
        add rsi, rax
        mov rdi, r13
        call compare
        add rbx, 2
        test eax, eax
        jne pixie_LBB3_36
        add rbx, -2
        lea rdi, [order+2]
        lea rsi, [order]
        mov rdx, rbx
        call memmove
        mov word[order], r15w
        and dword[queued], 0
pixie_LBB3_39:
        call place
        jmp pixie_LBB3_40
pixie_LBB3_41:
        lea rax, [pixie_L_str_9]
        jmp pixie_LBB3_2
pixie_LBB3_42:
        lea rax, [pixie_L_str_10]
        jmp pixie_LBB3_2
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        cmp qword[player], 0
        sete bl
        or bl, byte[stop_requested]
        cmp dword[compact], 0
        je pixie_LBB4_10
        lea rax, [pixels+504]
        xor ecx, ecx
pixie_LBB4_2:
        cmp rcx, 31
        je pixie_LBB4_7
        xor edx, edx
pixie_LBB4_4:
        cmp rdx, 2
        je pixie_LBB4_5
        mov dword[rax + 4*rdx], 1184274
        inc rdx
        jmp pixie_LBB4_4
pixie_LBB4_5:
        inc rcx
        add rax, 512
        jmp pixie_LBB4_2
pixie_LBB4_7:
        push 126
        pop rdx
        push 31
        pop rcx
        xor edi, edi
        xor esi, esi
        mov r8d, 321
        xor r9d, r9d
        call skin_piece
        test bl, 1
        jne pixie_LBB4_9
        push 46
        pop rdi
        push 6
        pop rsi
        push 27
        pop rdx
        push 19
        pop rcx
        push 32
        pop r9
        mov r8d, 405
        call skin_piece
pixie_LBB4_9:
        push 31
        pop rsi
        mov edi, 128
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
pixie_LBB4_10:
        call height
        mov qword[rbp - 72], rax
        lea ecx, [rax - 75]
        push 75
        pop r14
        xor edi, edi
        mov esi, r14d
        mov edx, 322
        mov r8d, 3223601
        call box
        xor edi, edi
        xor esi, esi
        mov edx, 322
        mov ecx, r14d
        xor r8d, r8d
        xor r9d, r9d
        call skin_piece
        test bl, 1
        jne pixie_LBB4_12
        push 47
        pop rdi
        push 46
        pop rsi
        push 41
        pop rdx
        push 21
        pop rcx
        push 32
        pop r9
        mov r8d, 323
        call skin_piece
pixie_LBB4_12:
        cmp dword[repeat_track], 0
        je pixie_LBB4_14
        push 51
        pop rsi
        push 14
        pop rcx
        push 34
        pop r9
        mov edi, 189
        mov edx, ecx
        mov r8d, 366
        call skin_piece
pixie_LBB4_14:
        cmp dword[shuffle], 0
        je pixie_LBB4_16
        push 51
        pop rsi
        push 14
        pop rcx
        push 34
        pop r9
        mov edi, 212
        mov edx, ecx
        mov r8d, 381
        call skin_piece
pixie_LBB4_16:
        lea rbx, [directory]
        mov rdi, rbx
        call basename
        cmp byte[directory], 0
        lea rcx, [pixie_L_str_17]
        cmovne rcx, rbx
        cmp byte[rax], 0
        cmovne rcx, rax
        push 8
        pop rdi
        push 4
        pop rsi
        push 28
        pop r8
        mov edx, 15658734
        xor r9d, r9d
        call draw_label
        mov rax, qword[status]
        mov edx, dword[playing]
        mov rcx, rax
        test rax, rax
        jne pixie_LBB4_19
        test edx, edx
        js pixie_LBB4_20
        lea rcx, [order]
        movzx ecx, word[rcx + 2*rdx]
        imul rsi, rcx, 125
        lea rcx, [names]
        add rcx, rsi
pixie_LBB4_19:
        test edx, edx
        mov edx, 1549004
        mov esi, 11382445
        cmovs edx, esi
        xor r9d, r9d
        test rax, rax
        sete r9b
        cmovne edx, esi
        push 8
        pop rdi
        push 23
        pop rsi
        push 38
        pop r8
        call draw_label
pixie_LBB4_22:
        xor eax, eax
        cmp dword[count], 23
        setb al
        lea eax, [rax + 8*rax]
        add eax, 313
        mov dword[rbp - 44], eax
        xor r15d, r15d
        push 1
        pop rbx
pixie_LBB4_23:
        cmp r14d, 405
        je pixie_LBB4_30
        mov r13d, dword[first]
        add r13d, r15d
        mov r12d, dword[count]
        cmp r13d, r12d
        jae pixie_LBB4_31
        cmp r13d, dword[cursor]
        jne pixie_LBB4_27
        xor edi, edi
        mov esi, r14d
        mov edx, dword[rbp - 44]
        push 15
        pop rcx
        mov r8d, 4408131
        call box
pixie_LBB4_27:
        mov eax, dword[playing]
        cmp r13d, eax
        jne pixie_LBB4_29
        push 6
        pop rdi
        mov esi, r14d
        mov edx, 15658734
        lea rcx, [pixie_L_str_18]
        call draw_text
        mov eax, dword[playing]
pixie_LBB4_29:
        cmp r13d, eax
        mov edx, 11382445
        mov eax, 1549004
        cmove edx, eax
        mov eax, r13d
        lea rcx, [order]
        movzx eax, word[rcx + 2*rax]
        imul rcx, rax, 125
        lea rax, [names]
        add rcx, rax
        push 20
        pop rdi
        mov esi, r14d
        push 36
        pop r8
        mov r9d, ebx
        call draw_label
        inc r15d
        add r14d, 15
        jmp pixie_LBB4_23
pixie_LBB4_30:
        mov r12d, dword[count]
pixie_LBB4_31:
        cmp r12d, 22
        jbe pixie_LBB4_33
        mov eax, 7172
        xor edx, edx
        div r12d
        cmp eax, 13
        push 12
        pop rbx
        cmovae ebx, eax
        push 75
        pop rsi
        push 9
        pop rdx
        mov r14d, dword[rbp - 44]
        mov edi, r14d
        mov ecx, 330
        mov r8d, 1184274
        call box
        add r14d, 2
        mov eax, 326
        sub eax, ebx
        imul eax, dword[first]
        add r12d, -22
        xor edx, edx
        div r12d
        lea esi, [rax + 77]
        push 5
        pop rdx
        mov edi, r14d
        mov ecx, ebx
        mov r8d, 12303291
        call box
pixie_LBB4_33:
        mov rbx, qword[rbp - 72]
        lea esi, [rbx - 20]
        push 20
        pop rcx
        xor edi, edi
        mov edx, 322
        mov r8d, 1184274
        call box
        push 13
        pop rdi
        push 80
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, rax
        mov rax, 13564877623795813
        mov qword[rbp - 59], rax
        mov rax, 3467883233871163222
        mov qword[rbp - 64], rax
        test rcx, rcx
        js pixie_LBB4_35
        push 10
        pop rsi
        mov eax, ecx
        cdq
        idiv esi
        add al, 48
        mov byte[rbp - 57], al
        add dl, 48
        mov byte[rbp - 56], dl
pixie_LBB4_35:
        cmp byte[deleting], 0
        je pixie_LBB4_37
        lea rcx, [pixie_L_str_19]
        jmp pixie_LBB4_40
pixie_LBB4_37:
        cmp dword[help], 0
        je pixie_LBB4_39
        lea rcx, [pixie_L_str_20]
        jmp pixie_LBB4_40
pixie_LBB4_39:
        mov eax, 4294967295
        cmp rcx, rax
        lea rax, [pixie_L_str_21]
        lea rcx, [rbp - 64]
        cmovg rcx, rax
pixie_LBB4_40:
        mov esi, ebx
        add esi, -18
        push 8
        pop rdi
        mov edx, 11382445
        call draw_text
        mov edi, 322
        mov esi, ebx
        call present
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pixie_LBB4_20:
        cmp dword[count], 0
        jne pixie_LBB4_22
        lea rcx, [pixie_L_str_9]
        push 8
        pop rdi
        push 23
        pop rsi
        mov edx, 11382445
        call draw_text
        jmp pixie_LBB4_22
select_row:
        push rbp
        mov rbp, rsp
        cmp edi, dword[count]
        jae pixie_LBB5_5
        mov dword[cursor], edi
        mov eax, dword[first]
        cmp edi, eax
        jb pixie_LBB5_4
        add eax, 22
        cmp edi, eax
        jb pixie_LBB5_5
        add edi, -21
pixie_LBB5_4:
        mov dword[first], edi
pixie_LBB5_5:
        pop rbp
        ret
stop_player:
        mov rdx, qword[player]
        test rdx, rdx
        je pixie_LBB6_3
        test byte[stop_requested], 1
        jne pixie_LBB6_3
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 2
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov byte[stop_requested], 1
        pop rbp
pixie_LBB6_3:
        ret
load_number:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, ecx
        lea rcx, [rbp - 13]
        push 5
        pop r8
        call pixie_setting
        test eax, eax
        jle pixie_LBB7_4
        mov eax, eax
        xor ecx, ecx
        xor edx, edx
pixie_LBB7_2:
        cmp rax, rcx
        je pixie_LBB7_3
        movsx esi, byte[rbp + rcx - 13]
        add esi, -48
        cmp esi, 9
        ja pixie_LBB7_4
        imul edx, edx, 10
        add esi, edx
        inc rcx
        mov edx, esi
        jmp pixie_LBB7_2
pixie_LBB7_3:
        mov ebx, edx
pixie_LBB7_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
height:
        push rbp
        mov rbp, rsp
        mov eax, dword[count]
        cmp eax, 22
        push 22
        pop rcx
        cmovb ecx, eax
        imul ecx, ecx, 15
        add ecx, 95
        cmp dword[compact], 0
        push 31
        pop rax
        cmove eax, ecx
        pop rbp
        ret
basename:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        lea rcx, [rdi + 1]
pixie_LBB9_1:
        movzx edx, byte[rcx - 1]
        cmp edx, 47
        je pixie_LBB9_4
        test edx, edx
        je pixie_LBB9_3
        jmp pixie_LBB9_5
pixie_LBB9_4:
        mov rax, rcx
pixie_LBB9_5:
        inc rcx
        jmp pixie_LBB9_1
pixie_LBB9_3:
        pop rbp
        ret
supported:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
pixie_LBB10_1:
        movzx eax, byte[rdi]
        cmp eax, 46
        je pixie_LBB10_5
        test eax, eax
        je pixie_LBB10_3
        jmp pixie_LBB10_6
pixie_LBB10_5:
        mov rbx, rdi
pixie_LBB10_6:
        inc rdi
        jmp pixie_LBB10_1
pixie_LBB10_3:
        test rbx, rbx
        je pixie_LBB10_4
        lea rsi, [pixie_L_str_14]
        mov rdi, rbx
        call compare
        push 1
        pop r14
        test eax, eax
        je pixie_LBB10_10
        lea rsi, [pixie_L_str_15]
        mov rdi, rbx
        call compare
        test eax, eax
        je pixie_LBB10_10
        lea rsi, [pixie_L_str_16]
        mov rdi, rbx
        call compare
        xor r14d, r14d
        test eax, eax
        sete r14b
        jmp pixie_LBB10_10
pixie_LBB10_4:
        xor r14d, r14d
pixie_LBB10_10:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
remember_position:
        mov edi, dword[placed_size]
        test edi, edi
        je pixie_LBB11_4
        push rbp
        mov rbp, rsp
        call window_origin
        test rax, rax
        pop rbp
        js pixie_LBB11_4
        mov rcx, rax
        shr rcx, 16
        cmp ecx, 24
        jb pixie_LBB11_4
        movzx eax, ax
        mov edx, dword[compact]
        lea rsi, [window_x]
        mov dword[rsi + 4*rdx], eax
        add ecx, -24
        lea rax, [window_y]
        mov dword[rax + 4*rdx], ecx
pixie_LBB11_4:
        ret
queue_track:
        mov dword[queued], edi
        test edi, edi
        js stop_player
        push rbp
        mov rbp, rsp
        call select_row
        pop rbp
        jmp stop_player
add_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], rsi
        mov r14, rdi
        mov r13d, dword[count]
        lea rax, [order]
        lea rbx, [rax + 2*r13]
        lea r15, [names]
        mov qword[rbp - 48], r13
pixie_LBB13_1:
        test r13, r13
        je pixie_LBB13_4
        lea eax, [r13 - 1]
        lea rcx, [order]
        movzx r12d, word[rcx + 2*rax]
        imul rsi, r12, 125
        add rsi, r15
        mov rdi, r14
        call compare
        test eax, eax
        jns pixie_LBB13_4
        mov word[rbx], r12w
        add rbx, -2
        dec r13
        jmp pixie_LBB13_1
pixie_LBB13_4:
        imul rax, qword[rbp - 48], 125
        add r15, rax
        mov rdx, qword[rbp - 56]
        inc edx
        mov rdi, r15
        mov rsi, r14
        call memcpy
        mov eax, dword[count]
        lea ecx, [rax + 1]
        mov dword[count], ecx
        mov ecx, r13d
        lea rdx, [order]
        mov word[rdx + 2*rcx], ax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
compare:
        push rbp
        mov rbp, rsp
        xor eax, eax
pixie_LBB14_1:
        movzx edx, byte[rdi + rax]
        movzx ecx, byte[rsi + rax]
        test edx, edx
        je pixie_LBB14_2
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
        jne pixie_LBB14_3
        inc rax
        jmp pixie_LBB14_1
pixie_LBB14_2:
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
pixie_LBB14_3:
        lea esi, [rdx - 65]
        lea eax, [rdx + 32]
        cmp sil, 26
        cmovae eax, edx
        cmp r8b, 26
        cmovb ecx, r9d
        sub eax, ecx
        pop rbp
        ret
skin_piece:
        push rbp
        mov rbp, rsp
        cmp dword[compact], 0
        mov r10d, 322
        mov eax, 128
        cmove rax, r10
        mov r8d, r8d
        mov r10d, esi
        mov r11d, edi
        mov esi, r9d
        mov ecx, ecx
        mov edx, edx
        imul rdi, rsi, 447
        add rdi, r8
        lea rsi, [pixie_skin]
        add rdi, rsi
        add rdi, 1024
        imul r10, rax
        shl r11, 2
        lea r9, [r11 + 4*r10]
        lea r8, [pixels]
        add r8, r9
        shl eax, 2
        xor r9d, r9d
pixie_LBB15_1:
        cmp r9, rcx
        je pixie_LBB15_6
        xor r10d, r10d
pixie_LBB15_3:
        cmp rdx, r10
        je pixie_LBB15_4
        movzx r11d, byte[rdi + r10]
        mov r11d, dword[rsi + 4*r11]
        mov dword[r8 + 4*r10], r11d
        inc r10
        jmp pixie_LBB15_3
pixie_LBB15_4:
        inc r9
        add rdi, 447
        add r8, rax
        jmp pixie_LBB15_1
pixie_LBB15_6:
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        imul edi, esi, 322
        lea r9, [pixels]
pixie_LBB16_1:
        mov r10, rax
        cmp esi, ecx
        jae pixie_LBB16_5
        jmp pixie_LBB16_2
pixie_LBB16_4:
        lea r11d, [rdi + r10]
        mov dword[r9 + 4*r11], r8d
        inc r10
pixie_LBB16_2:
        cmp r10, rdx
        jb pixie_LBB16_4
        inc esi
        add rdi, 322
        jmp pixie_LBB16_1
pixie_LBB16_5:
        pop rbp
        ret
draw_label:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov ebx, r9d
        mov r12d, r8d
        mov r13, rcx
        mov dword[rbp - 44], edx
        mov r15d, esi
        mov r14d, edi
        mov rdi, rcx
        call length
        mov ecx, eax
        lea rax, [rcx + r13]
        test ebx, ebx
        je pixie_LBB17_1
        mov edx, dword[rbp - 44]
        mov esi, r15d
        mov edi, r14d
pixie_LBB17_3:
        test rcx, rcx
        je pixie_LBB17_6
        lea r8, [rcx - 1]
        cmp byte[r13 + rcx - 1], 46
        mov rcx, r8
        jne pixie_LBB17_3
        add r8, r13
        mov rax, r8
        jmp pixie_LBB17_6
pixie_LBB17_1:
        mov edx, dword[rbp - 44]
        mov esi, r15d
        mov edi, r14d
pixie_LBB17_6:
        xor ecx, ecx
pixie_LBB17_7:
        add r12d, -1
        setb r8b
        cmp r13, rax
        jae pixie_LBB17_15
        test r8b, r8b
        je pixie_LBB17_15
        lea r8d, [rcx + 4]
        cmp r8d, 124
        ja pixie_LBB17_15
        mov r10b, byte[r13]
        inc r13
        mov r11, r13
pixie_LBB17_11:
        mov r9d, ecx
        mov r13, r11
        mov ecx, ecx
        mov byte[rbp + rcx - 176], r10b
        cmp r11, rax
        jae pixie_LBB17_14
        mov r10b, byte[r13]
        cmp r10b, -65
        jg pixie_LBB17_14
        lea r8d, [r9 + 2]
        lea ecx, [r9 + 1]
        lea r11, [r13 + 1]
        cmp r8d, 125
        jb pixie_LBB17_11
pixie_LBB17_14:
        inc r9d
        mov ecx, r9d
        jmp pixie_LBB17_7
pixie_LBB17_15:
        mov eax, ecx
        mov byte[rbp + rax - 176], 0
        lea rcx, [rbp - 176]
        call draw_text
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
next_track:
        push rbp
        mov rbp, rsp
        cmp dword[shuffle], 0
        setne al
        mov ecx, dword[count]
        cmp ecx, 2
        setae dl
        and dl, al
        cmp dl, 1
        jne pixie_LBB18_4
        imul eax, dword[random_state], 1664525
        add eax, 1013904223
        mov dword[random_state], eax
        shr eax, 8
        dec ecx
        xor edx, edx
        div ecx
        mov eax, edx
        mov ecx, dword[playing]
        test ecx, ecx
        jns pixie_LBB18_3
        mov ecx, dword[cursor]
pixie_LBB18_3:
        cmp eax, ecx
        sbb eax, -1
        jmp pixie_LBB18_7
pixie_LBB18_4:
        mov eax, dword[playing]
        test eax, eax
        jns pixie_LBB18_6
        mov eax, dword[cursor]
pixie_LBB18_6:
        xor ecx, ecx
        neg edi
        setae cl
        lea eax, [rax + 2*rcx]
        dec eax
pixie_LBB18_7:
        pop rbp
        ret
full_path:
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
        lea r12, [directory]
        mov rdi, r12
        call length
        mov r13d, eax
        mov r14d, eax
        mov rdi, rbx
        mov rsi, r12
        mov rdx, r14
        call memcpy
        dec r13d
        cmp byte[rbx + r13], 47
        je pixie_LBB19_2
        mov byte[rbx + r14], 47
        inc r14d
pixie_LBB19_2:
        mov eax, r15d
        lea rcx, [order]
        movzx eax, word[rcx + 2*rax]
        imul rax, rax, 125
        lea r15, [names]
        add r15, rax
        mov rdi, r15
        call length
        add rbx, r14
        lea edx, [rax + 1]
        mov rdi, rbx
        mov rsi, r15
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp memcpy
remove_entry:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        cmp dword[count], 0
        je pixie_LBB20_7
        test edi, edi
        je pixie_LBB20_8
        cmp qword[player], 0
        je pixie_LBB20_5
        mov eax, dword[playing]
        cmp eax, dword[cursor]
        jne pixie_LBB20_5
        or dword[queued], -1
        call stop_player
        mov rdx, qword[player]
        push 10
        pop rdi
        push 11
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[player], 0
        or dword[playing], -1
        mov byte[stop_requested], 0
pixie_LBB20_5:
        mov rsi, qword[folder_generation]
        lea rdi, [remove_path]
        call delete_file
        test rax, rax
        je pixie_LBB20_8
        lea rax, [pixie_L_str_25]
        mov qword[status], rax
pixie_LBB20_7:
        pop rbx
        pop r14
        pop rbp
        ret
pixie_LBB20_8:
        mov ecx, dword[playing]
        mov eax, dword[cursor]
        cmp ecx, eax
        jne pixie_LBB20_10
        or dword[queued], -1
        call stop_player
        or dword[playing], -1
        mov eax, dword[cursor]
        jmp pixie_LBB20_12
pixie_LBB20_10:
        jle pixie_LBB20_12
        dec ecx
        mov dword[playing], ecx
pixie_LBB20_12:
        mov ecx, dword[queued]
        cmp ecx, eax
        jne pixie_LBB20_14
        push -1
        pop rcx
        jmp pixie_LBB20_16
pixie_LBB20_14:
        jle pixie_LBB20_17
        dec ecx
pixie_LBB20_16:
        mov dword[queued], ecx
pixie_LBB20_17:
        call remember_position
        mov eax, dword[cursor]
        lea rbx, [order]
        lea rdi, [rbx + 2*rax]
        movzx r14d, word[rdi]
        mov edx, dword[count]
        dec edx
        mov dword[count], edx
        lea rsi, [rbx + 2*rax]
        add rsi, 2
        sub edx, eax
        add rdx, rdx
        call memmove
        mov eax, dword[count]
        cmp eax, r14d
        jbe pixie_LBB20_22
        imul rdi, r14, 125
        lea rcx, [names]
        add rdi, rcx
        imul rsi, rax, 125
        add rsi, rcx
        push 125
        pop rdx
        call memcpy
        mov eax, dword[count]
        xor ecx, ecx
pixie_LBB20_19:
        cmp rax, rcx
        je pixie_LBB20_22
        movzx edx, word[rbx + 2*rcx]
        inc rcx
        cmp eax, edx
        jne pixie_LBB20_19
        mov word[rbx + 2*rcx - 2], r14w
pixie_LBB20_22:
        cmp dword[cursor], eax
        jb pixie_LBB20_24
        xor ecx, ecx
        mov edx, eax
        sub edx, 1
        cmovb edx, ecx
        mov dword[cursor], edx
pixie_LBB20_24:
        xor ecx, ecx
        sub eax, 22
        cmovb eax, ecx
        cmp dword[first], eax
        jbe pixie_LBB20_26
        mov dword[first], eax
pixie_LBB20_26:
        pop rbx
        pop r14
        pop rbp
        jmp place
switch_mode:
        push rbp
        mov rbp, rsp
        call remember_position
        xor eax, eax
        cmp dword[compact], 0
        sete al
        mov dword[compact], eax
        pop rbp
        jmp place
toggle:
        push rbp
        mov rbp, rsp
        cmp qword[player], 0
        je pixie_LBB22_2
        test byte[stop_requested], 1
        jne pixie_LBB22_2
        or dword[queued], -1
        pop rbp
        jmp stop_player
pixie_LBB22_2:
        cmp dword[count], 0
        je pixie_LBB22_3
        mov edi, dword[cursor]
        pop rbp
        jmp queue_track
pixie_LBB22_3:
        pop rbp
        ret
step:
        push rbp
        mov rbp, rsp
        call next_track
        cmp eax, dword[count]
        jae pixie_LBB23_1
        mov edi, eax
        pop rbp
        jmp queue_track
pixie_LBB23_1:
        pop rbp
        ret
store_number:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r14d, edx
        mov r12, rsi
        mov rbx, rdi
        mov rdi, rsi
        call length
        mov r15d, eax
        mov rdi, rbx
        mov rsi, r12
        mov rdx, r15
        call memcpy
        xor ecx, ecx
        push 10
        pop rsi
pixie_LBB24_1:
        mov eax, r14d
        xor edx, edx
        div esi
        or dl, 48
        mov edi, ecx
        inc ecx
        mov byte[rbp + rdi - 42], dl
        cmp r14d, 9
        mov r14d, eax
        ja pixie_LBB24_1
        mov edx, ecx
        lea rax, [r15 + rbx]
        inc rax
        mov rcx, rdx
pixie_LBB24_3:
        sub rcx, 1
        jb pixie_LBB24_5
        mov dl, byte[rbp + rdx - 43]
        mov byte[rax - 1], dl
        inc rax
        mov rdx, rcx
        jmp pixie_LBB24_3
pixie_LBB24_5:
        mov byte[rax - 1], 10
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
pixie_L_str:
        db 80,105,120,105,101,32,65,117,100,105,111,0
        align 16
settings:
        db 47,83,69,84,84,73,78,71,83,47,80,73,88,73,69,46,73,78,73,0
pixie_L_str_1:
        db 108,97,115,116,95,102,111,108,100,101,114,0
pixie_L_str_2:
        db 99,111,109,112,97,99,116,0
pixie_L_str_3:
        db 119,105,110,95,120,95,110,111,114,109,97,108,0
pixie_L_str_4:
        db 119,105,110,95,121,95,110,111,114,109,97,108,0
pixie_L_str_5:
        db 119,105,110,95,120,95,115,109,97,108,108,0
pixie_L_str_6:
        db 119,105,110,95,121,95,115,109,97,108,108,0
pixie_L_str_7:
        db 80,97,116,104,32,105,115,32,116,111,111,32,108,111,110,103,0
pixie_L_str_8:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,112,97,116,104,0
pixie_L_str_9:
        db 79,112,101,110,32,97,110,32,77,80,51,44,32,87,65,86,32,111,114,32,88,77,32,102,105,108,101,0
pixie_L_str_10:
        db 85,115,101,32,97,110,32,97,98,115,111,108,117,116,101,32,102,105,108,101,32,112,97,116,104,0
pixie_L_str_11:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,102,111,108,100,101,114,0
pixie_L_str_12:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,101,118,101,114,121,32,101,110,116,114,121,0
pixie_L_str_13:
        db 78,111,32,115,117,112,112,111,114,116,101,100,32,97,117,100,105,111,32,102,105,108,101,115,0
pixie_L_str_14:
        db 46,109,112,51,0
pixie_L_str_15:
        db 46,119,97,118,0
pixie_L_str_16:
        db 46,120,109,0
pixie_L_str_17:
        db 80,105,120,105,101,0
pixie_L_str_18:
        db 62,0
pixie_L__const_draw_level:
        db 86,111,108,117,109,101,32,48,48,47,49,48,0
pixie_L_str_19:
        db 68,101,108,101,116,101,32,102,105,108,101,63,32,69,110,116,101,114,32,47,32,69,115,99,0
pixie_L_str_20:
        db 79,32,79,112,101,110,32,47,32,80,32,80,108,97,121,32,47,32,82,32,82,101,112,101,97,116,32,47,32,83,32,83,104,117,102,102,108,101,0
pixie_L_str_21:
        db 77,117,116,101,100,0
pixie_L_str_22:
        db 67,111,117,108,100,32,110,111,116,32,112,108,97,121,32,116,104,105,115,32,102,105,108,101,0
pixie_L_str_23:
        db 47,80,82,79,71,82,65,77,83,47,65,67,57,55,83,78,68,46,66,73,78,0
pixie_L_str_24:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,65,67,57,55,115,110,100,0
pixie_L_str_25:
        db 67,111,117,108,100,32,110,111,116,32,100,101,108,101,116,101,32,102,105,108,101,0
pixie_L_str_26:
        db 47,80,82,79,71,82,65,77,83,47,77,80,51,73,78,70,79,46,66,73,78,0
pixie_L_str_27:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,102,105,108,101,32,105,110,102,111,114,109,97,116,105,111,110,0
pixie_L_str_28:
        db 32,98,121,116,101,115,0
pixie_L_str_29:
        db 47,80,82,79,71,82,65,77,83,47,86,79,76,85,77,69,46,66,73,78,0
        align 16
settings_prefix:
        db 91,80,105,120,105,101,93,10,108,97,115,116,95,102,111,108,100,101,114,61,0
pixie_L_str_30:
        db 99,111,109,112,97,99,116,61,0
pixie_L_str_31:
        db 119,105,110,95,120,95,110,111,114,109,97,108,61,0
pixie_L_str_32:
        db 119,105,110,95,121,95,110,111,114,109,97,108,61,0
pixie_L_str_33:
        db 119,105,110,95,120,95,115,109,97,108,108,61,0
pixie_L_str_34:
        db 119,105,110,95,121,95,115,109,97,108,108,61,0
virtual at pixie_bss
        align 4
queued:
        rb 4
        align 4
playing:
        rb 4
        align 4
random_state:
        rb 4
        align 8
player:
        rb 8
        align 4
close_requested:
        rb 1
        align 4
deleting:
        rb 1
        align 4
compact:
        rb 4
        align 4
count:
        rb 4
        align 4
cursor:
        rb 4
        align 4
window_x:
        rb 8
        align 4
window_y:
        rb 8
        align 4
placed_size:
        rb 4
        align 8
status:
        rb 8
        align 4
first:
        rb 4
        align 8
folder_generation:
        rb 8
        align 16
directory:
        rb 125
        align 16
names:
        rb 250000
        align 16
order:
        rb 4000
        align 4
stop_requested:
        rb 1
        align 4
repeat_track:
        rb 4
        align 4
shuffle:
        rb 4
        align 4
help:
        rb 4
        align 16
remove_path:
        rb 125
        align 16
detail:
        rb 40
        align 8
last_click:
        rb 8
end virtual
