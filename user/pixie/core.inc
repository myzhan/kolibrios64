; Generated native x86-64 assembly.
pixie_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 8408
        mov rbx, rdi
        or dword[queued], -1
        mov byte[rbp - 8448], 0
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
        lea rdx, [rbp - 4352]
        mov ecx, 4224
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
        lea r15, [rbp - 4352]
        lea rcx, [rbp - 8448]
        mov rdi, r15
        mov esi, r14d
        mov r8d, 4096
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
        cmp eax, 4095
        ja pixie_LBB0_11
        inc rbx
        mov r14d, eax
        lea r15, [rbp - 8448]
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov byte[rbp + r14 - 8448], 0
        mov rbx, r15
        jmp pixie_LBB0_11
pixie_LBB0_9:
        cmp byte[rbp - 8448], 0
        je pixie_LBB0_12
        lea rbx, [rbp - 8448]
pixie_LBB0_11:
        mov rdi, rbx
        call load_folder
pixie_LBB0_12:
        call draw
        push 15
        pop r15
        mov rbx, -9223372036854775792
pixie_LBB0_13:
        call picked_file
        mov r14, rax
        test rax, rax
        je pixie_LBB0_15
        mov rdi, r14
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
        lea rax, [pixie_L_str_24]
        mov qword[status], rax
        jmp pixie_LBB0_27
pixie_LBB0_20:
        mov eax, dword[queued]
        test eax, eax
        jns pixie_LBB0_28
pixie_LBB0_21:
        test r14, r14
        jne pixie_LBB0_37
        jmp pixie_LBB0_38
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
        mov eax, dword[queued]
pixie_LBB0_28:
        test eax, eax
        js pixie_LBB0_36
        cmp eax, dword[count]
        jae pixie_LBB0_36
        lea r14, [rbp - 4352]
        mov rdi, r14
        lea rsi, [pixie_L_str_25]
        push 3
        pop rdx
        call memcpy
        mov edi, dword[queued]
        lea rsi, [rbp - 4349]
        call full_path
        add eax, -4093
        cmp eax, -4096
        jae pixie_LBB0_32
        lea rax, [pixie_L_str_26]
        jmp pixie_LBB0_35
pixie_LBB0_32:
        push 10
        pop rdi
        push 26
        pop rsi
        lea rdx, [pixie_L_str_27]
        mov rcx, r14
        xor r8d, r8d
        call native_call
        mov qword[player], rax
        test rax, rax
        jle pixie_LBB0_34
        mov edi, dword[queued]
        mov dword[playing], edi
        call select_row
        xor eax, eax
        jmp pixie_LBB0_35
pixie_LBB0_34:
        and qword[player], 0
        lea rax, [pixie_L_str_28]
pixie_LBB0_35:
        mov qword[status], rax
pixie_LBB0_36:
        or dword[queued], -1
pixie_LBB0_37:
        call draw
pixie_LBB0_38:
        call picker_process
        mov r8, qword[player]
        test r8, r8
        cmove r8, rax
        setne cl
        xor esi, esi
        test r8, r8
        setne sil
        shl esi, 8
        or rsi, 59
        test rax, rax
        setne al
        and al, cl
        movzx edx, al
        dec rdx
        or rdx, 10
        mov rdi, r15
        xor ecx, ecx
        call native_call
        test rax, rbx
        jne pixie_LBB0_150
        mov r14, rax
        test r14b, 1
        je pixie_LBB0_46
        call key_event
        mov r13, rax
        shr r13, 8
        test r13b, r13b
        js pixie_LBB0_46
        call modifiers
        cmp byte[deleting], 1
        jne pixie_LBB0_53
        cmp r13d, 1
        je pixie_LBB0_45
        cmp r13d, 28
        jne pixie_LBB0_46
        push 1
        pop rdi
        call remove_entry
pixie_LBB0_45:
        mov byte[deleting], 0
pixie_LBB0_46:
        test r14b, 2
        je pixie_LBB0_137
        call click_event
        cmp byte[deleting], 0
        jne pixie_LBB0_137
        mov r12d, eax
        mov r13d, eax
        shr r13d, 16
        call height
        cmp r13d, eax
        jae pixie_LBB0_137
        movzx edx, r12w
        mov ecx, dword[compact]
        test ecx, ecx
        mov esi, 128
        mov edi, 322
        cmove esi, edi
        cmp edx, esi
        jae pixie_LBB0_137
        test ecx, ecx
        je pixie_LBB0_73
        lea eax, [rdx - 106]
        cmp eax, 19
        ja pixie_LBB0_76
        cmp r12d, 983040
        jae pixie_LBB0_75
        jmp pixie_LBB0_149
pixie_LBB0_53:
        cmp r13d, 19
        je pixie_LBB0_101
        cmp r13d, 23
        je pixie_LBB0_87
        cmp r13d, 24
        je pixie_LBB0_80
        cmp r13d, 25
        je pixie_LBB0_83
        cmp r13d, 28
        je pixie_LBB0_107
        cmp r13d, 31
        je pixie_LBB0_109
        cmp r13d, 50
        je pixie_LBB0_92
        cmp r13d, 57
        je pixie_LBB0_83
        cmp r13d, 59
        je pixie_LBB0_106
        cmp r13d, 60
        je pixie_LBB0_117
        cmp r13d, 61
        je pixie_LBB0_80
        cmp r13d, 62
        je pixie_LBB0_100
        cmp r13d, 327
        je pixie_LBB0_94
        cmp r13d, 328
        je pixie_LBB0_98
        cmp r13d, 331
        je pixie_LBB0_81
        cmp r13d, 333
        je pixie_LBB0_81
        cmp r13d, 335
        je pixie_LBB0_102
        cmp r13d, 336
        je pixie_LBB0_95
        cmp r13d, 339
        je pixie_LBB0_96
        cmp r13d, 1
        jne pixie_LBB0_46
        jmp pixie_LBB0_150
pixie_LBB0_73:
        cmp r12d, 1179648
        setb cl
        cmp edx, 237
        setae sil
        and sil, cl
        cmp sil, 1
        jne pixie_LBB0_84
        cmp edx, 265
        ja pixie_LBB0_110
pixie_LBB0_75:
        call switch_mode
        jmp pixie_LBB0_137
pixie_LBB0_76:
        add r12d, -393216
        cmp r12d, 1245183
        ja pixie_LBB0_137
        lea eax, [rdx - 20]
        cmp eax, 25
        jbe pixie_LBB0_86
        lea eax, [rdx - 46]
        cmp eax, 25
        jbe pixie_LBB0_119
        add edx, -72
        cmp edx, 25
        jbe pixie_LBB0_124
        jmp pixie_LBB0_137
pixie_LBB0_80:
        call open_file_dialog
        jmp pixie_LBB0_46
pixie_LBB0_81:
        test al, 4
        jne pixie_LBB0_99
        xor edx, edx
        cmp r13d, 331
        sete dl
        or rdx, 2
        push 13
        pop rdi
        push 80
        pop rsi
        jmp pixie_LBB0_93
pixie_LBB0_83:
        call toggle
        jmp pixie_LBB0_46
pixie_LBB0_84:
        lea ecx, [r12 - 3014656]
        cmp ecx, 1376255
        ja pixie_LBB0_113
        lea eax, [rdx - 7]
        cmp eax, 38
        ja pixie_LBB0_118
pixie_LBB0_86:
        push 1
        pop rdi
pixie_LBB0_125:
        call step
        jmp pixie_LBB0_137
pixie_LBB0_87:
        cmp dword[count], 0
        je pixie_LBB0_46
        mov edi, dword[cursor]
        lea rax, [order]
        movzx eax, word[rax + 2*rdi]
        imul r12, rax, 984
        add r12, qword[names]
        lea rsi, [rbp - 4352]
        call full_path
        mov rdi, r12
        call length
        cmp eax, 4
        jb pixie_LBB0_90
        mov eax, eax
        lea rdi, [r12 + rax]
        add rdi, -4
        lea rsi, [pixie_L_str_16]
        call compare
        test eax, eax
        je pixie_LBB0_134
pixie_LBB0_90:
        push 8
        pop rdi
        lea rsi, [rbp - 4352]
        lea rdx, [rbp - 128]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je pixie_LBB0_126
        lea rax, [pixie_L_str_31]
        mov qword[status], rax
        jmp pixie_LBB0_46
pixie_LBB0_92:
        push 13
        pop rdi
        push 80
        pop rsi
        push 4
        pop rdx
pixie_LBB0_93:
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp pixie_LBB0_46
pixie_LBB0_94:
        xor edi, edi
        jmp pixie_LBB0_105
pixie_LBB0_95:
        mov edi, dword[cursor]
        inc edi
        jmp pixie_LBB0_105
pixie_LBB0_96:
        cmp dword[count], 0
        sete cl
        test al, 3
        sete al
        or al, cl
        je pixie_LBB0_116
        xor edi, edi
        call remove_entry
        jmp pixie_LBB0_46
pixie_LBB0_98:
        mov edi, dword[cursor]
        jmp pixie_LBB0_103
pixie_LBB0_99:
        xor edi, edi
        cmp r13d, 331
        sete dil
        call step
        jmp pixie_LBB0_46
pixie_LBB0_100:
        call open_folder_dialog
        jmp pixie_LBB0_46
pixie_LBB0_101:
        xor eax, eax
        cmp dword[repeat_track], 0
        sete al
        mov dword[repeat_track], eax
        jmp pixie_LBB0_46
pixie_LBB0_102:
        mov edi, dword[count]
pixie_LBB0_103:
        test edi, edi
        je pixie_LBB0_46
        dec edi
pixie_LBB0_105:
        call select_row
        jmp pixie_LBB0_46
pixie_LBB0_106:
        xor eax, eax
        cmp dword[help], 0
        sete al
        mov dword[help], eax
        jmp pixie_LBB0_46
pixie_LBB0_107:
        cmp dword[count], 0
        je pixie_LBB0_46
        mov edi, dword[cursor]
        call queue_track
        jmp pixie_LBB0_46
pixie_LBB0_109:
        xor eax, eax
        cmp dword[shuffle], 0
        sete al
        mov dword[shuffle], eax
        jmp pixie_LBB0_46
pixie_LBB0_110:
        cmp edx, 293
        ja pixie_LBB0_149
        push 13
        pop rdi
        mov rsi, r15
        push 1
        pop rdx
pixie_LBB0_112:
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp pixie_LBB0_137
pixie_LBB0_113:
        cmp r12d, 4915200
        setae cl
        add eax, -20
        cmp r13d, eax
        setb al
        and al, cl
        cmp al, 1
        jne pixie_LBB0_137
        mov ecx, dword[count]
        cmp ecx, 23
        setae al
        cmp edx, 313
        setae dl
        and dl, al
        add r13d, -75
        cmp dl, 1
        jne pixie_LBB0_120
        add ecx, -22
        imul ecx, r13d
        mov eax, ecx
        xor edx, edx
        mov ecx, 329
        div ecx
        mov dword[first], eax
        jmp pixie_LBB0_137
pixie_LBB0_116:
        mov edi, dword[cursor]
        lea rsi, [remove_path]
        call full_path
        mov byte[deleting], 1
        cmp dword[compact], 0
        je pixie_LBB0_46
pixie_LBB0_117:
        call switch_mode
        jmp pixie_LBB0_46
pixie_LBB0_118:
        lea eax, [rdx - 47]
        cmp eax, 40
        ja pixie_LBB0_123
pixie_LBB0_119:
        call toggle
pixie_LBB0_137:
        cmp byte[close_requested], 0
        jne pixie_LBB0_150
        test r14b, 8
        je pixie_LBB0_141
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
        jne pixie_LBB0_141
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
pixie_LBB0_141:
        test r14b, 43
        je pixie_LBB0_13
        call draw
        jmp pixie_LBB0_13
pixie_LBB0_120:
        mov eax, r13d
        xor edx, edx
        push 15
        pop rsi
        div esi
        mov r12d, eax
        add r12d, dword[first]
        cmp r12d, ecx
        jae pixie_LBB0_137
        call clock_ticks
        cmp r12d, dword[cursor]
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
        mov edi, r12d
        cmp cl, 1
        jne pixie_LBB0_135
        call queue_track
        xor r13d, r13d
        jmp pixie_LBB0_136
pixie_LBB0_123:
        lea eax, [rdx - 88]
        cmp eax, 38
        ja pixie_LBB0_132
pixie_LBB0_124:
        xor edi, edi
        jmp pixie_LBB0_125
pixie_LBB0_126:
        xor esi, esi
        mov rcx, qword[rbp - 128]
        push 1
        pop r9
        push 10
        pop r10
pixie_LBB0_127:
        mov rax, rcx
        xor edx, edx
        div r10
        mov edi, esi
        mov r8d, r9d
        or dl, 48
        lea esi, [rdi + 1]
        mov r9d, edi
        mov byte[rbp + r9 - 64], dl
        lea r9d, [r8 + 1]
        cmp rcx, 9
        mov rcx, rax
        ja pixie_LBB0_127
        mov eax, r8d
        xor ecx, ecx
        lea r8, [detail]
pixie_LBB0_129:
        cmp rax, rcx
        je pixie_LBB0_131
        mov edx, edi
        mov dl, byte[rbp + rdx - 64]
        mov byte[rcx + r8], dl
        inc rcx
        dec edi
        jmp pixie_LBB0_129
pixie_LBB0_131:
        mov edi, esi
        add rdi, r8
        lea rsi, [pixie_L_str_32]
        push 7
        pop rdx
        mov r12, r8
        call memcpy
        mov qword[status], r12
        jmp pixie_LBB0_46
pixie_LBB0_132:
        lea eax, [rdx - 184]
        cmp eax, 22
        ja pixie_LBB0_143
        xor eax, eax
        cmp dword[repeat_track], 0
        sete al
        mov dword[repeat_track], eax
        jmp pixie_LBB0_137
pixie_LBB0_134:
        push 10
        pop rdi
        push 26
        pop rsi
        lea rdx, [pixie_L_str_30]
        lea rcx, [rbp - 4352]
        xor r8d, r8d
        call native_call
        test rax, rax
        jg pixie_LBB0_46
        jmp pixie_LBB0_90
pixie_LBB0_135:
        call select_row
pixie_LBB0_136:
        mov qword[last_click], r13
        jmp pixie_LBB0_137
pixie_LBB0_143:
        lea eax, [rdx - 207]
        cmp eax, 23
        ja pixie_LBB0_145
        xor eax, eax
        cmp dword[shuffle], 0
        sete al
        mov dword[shuffle], eax
        jmp pixie_LBB0_137
pixie_LBB0_145:
        lea eax, [rdx - 258]
        cmp eax, 21
        ja pixie_LBB0_147
        call open_file_dialog
        jmp pixie_LBB0_137
pixie_LBB0_147:
        add edx, -288
        cmp edx, 21
        ja pixie_LBB0_137
        push 10
        pop rdi
        push 26
        pop rsi
        lea rdx, [pixie_L_str_33]
        jmp pixie_LBB0_112
pixie_LBB0_149:
        mov byte[close_requested], 1
pixie_LBB0_150:
        call stop_player
        call picker_process
        test rax, rax
        je pixie_LBB0_152
        push 13
        pop rdi
        push 2
        pop rsi
        mov rdx, rax
        xor ecx, ecx
        xor r8d, r8d
        call native_call
pixie_LBB0_152:
        lea r14, [directory]
        mov rdi, r14
        call length
        mov r15d, eax
        call remember_position
        lea rsi, [settings_prefix]
        push 20
        pop rdx
        lea rbx, [rbp - 4352]
        mov rdi, rbx
        call memcpy
        lea rdi, [rbp - 4332]
        mov edx, r15d
        mov rsi, r14
        call memcpy
        lea eax, [r15 + 20]
        add r15d, 21
        mov byte[rbp + rax - 4352], 10
        lea rdi, [r15 + rbp]
        add rdi, -4352
        mov edx, dword[compact]
        lea rsi, [pixie_L_str_34]
        call store_number
        mov edx, dword[window_x]
        lea rsi, [pixie_L_str_35]
        mov rdi, rax
        call store_number
        mov edx, dword[window_y]
        lea rsi, [pixie_L_str_36]
        mov rdi, rax
        call store_number
        mov edx, dword[window_x+4]
        lea rsi, [pixie_L_str_37]
        mov rdi, rax
        call store_number
        mov edx, dword[window_y+4]
        lea rsi, [pixie_L_str_38]
        mov rdi, rax
        call store_number
        sub rax, rbx
        lea rdx, [settings]
        push 11
        pop rdi
        xor esi, esi
        mov rcx, rbx
        mov r8, rax
        call native_call
        xor eax, eax
        add rsp, 8408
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
        sub rsp, 5224
        mov rbx, rdi
        call length
        mov r14d, eax
        mov eax, -4096
        lea ecx, [r14 + rax]
        cmp ecx, eax
        ja pixie_LBB3_3
        lea rax, [pixie_L_str_7]
        jmp pixie_LBB3_2
pixie_LBB3_3:
        push 8
        pop rdi
        lea rdx, [rbp - 144]
        mov rsi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je pixie_LBB3_5
        lea rax, [pixie_L_str_8]
pixie_LBB3_2:
        mov qword[status], rax
pixie_LBB3_57:
        add rsp, 5224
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
        test byte[rbp - 136], 16
        jne pixie_LBB3_10
        mov rdi, rbx
        call basename
        test rax, rax
        je pixie_LBB3_10
        mov r12, rax
        mov rdi, rax
        call supported
        test eax, eax
        je pixie_LBB3_52
        mov rdi, r12
        call length
        cmp eax, 984
        jb pixie_LBB3_53
        lea rax, [pixie_L_str_10]
        jmp pixie_LBB3_2
pixie_LBB3_10:
        xor r12d, r12d
pixie_LBB3_11:
        mov edx, r14d
        lea rdi, [rbp - 5264]
        mov rsi, rbx
        call memcpy
        cmp r14d, 1
        jne pixie_LBB3_13
        push 1
        pop r14
        jmp pixie_LBB3_15
pixie_LBB3_13:
        lea eax, [r14 - 1]
        cmp byte[rbp + rax - 5264], 47
        jne pixie_LBB3_15
        lea ecx, [r14 - 2]
        cmp byte[rbp + rcx - 5264], 58
        cmove eax, r14d
        mov r14d, eax
pixie_LBB3_15:
        mov eax, r14d
        mov byte[rbp + rax - 5264], 0
        call media_generation
        mov rbx, rax
        push 4
        pop rdi
        lea rsi, [rbp - 5264]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js pixie_LBB3_44
        mov r15, rax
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
        lea rsi, [rbp - 5264]
        call memcpy
        cmp byte[rbp - 44], 0
        jne pixie_LBB3_18
        mov rdi, r12
        call length
        mov rdi, r12
        mov esi, eax
        call add_entry
        test eax, eax
        je pixie_LBB3_55
pixie_LBB3_18:
        mov qword[rbp - 56], r12
        lea eax, [r14 - 1]
        mov qword[rbp - 80], rax
        xor r12d, r12d
pixie_LBB3_19:
        cmp dword[count], 1999
        ja pixie_LBB3_41
        mov r8d, 1024
        push 13
        pop rdi
        push 105
        pop rsi
        mov rdx, r15
        lea rcx, [rbp - 1168]
        call native_call
        mov r12, rax
        test rax, rax
        jle pixie_LBB3_41
        cmp byte[rbp - 1136], 0
        lea rbx, [rbp - 1136]
        jne pixie_LBB3_34
        xor eax, eax
pixie_LBB3_23:
        cmp rax, 8
        je pixie_LBB3_26
        mov cl, byte[rbp + rax - 1152]
        cmp cl, 32
        je pixie_LBB3_27
        mov byte[rbp + rax - 69], cl
        inc rax
        jmp pixie_LBB3_23
pixie_LBB3_26:
        push 8
        pop rax
pixie_LBB3_27:
        cmp byte[rbp - 1144], 32
        je pixie_LBB3_33
        mov ecx, eax
        lea rdx, [rcx + rbp]
        add rdx, -68
        mov byte[rdx - 1], 46
        add eax, 4
        xor esi, esi
pixie_LBB3_29:
        cmp rsi, 3
        je pixie_LBB3_33
        mov dil, byte[rbp + rsi - 1144]
        cmp dil, 32
        je pixie_LBB3_32
        mov byte[rdx + rsi], dil
        inc rsi
        jmp pixie_LBB3_29
pixie_LBB3_32:
        lea eax, [rcx + rsi]
        inc eax
pixie_LBB3_33:
        mov eax, eax
        mov byte[rbp + rax - 69], 0
        lea rbx, [rbp - 69]
pixie_LBB3_34:
        mov rdi, rbx
        call length
        test byte[rbp - 1168], 16
        jne pixie_LBB3_19
        mov r13d, eax
        mov rdi, rbx
        call supported
        test eax, eax
        je pixie_LBB3_19
        xor eax, eax
        mov rcx, qword[rbp - 80]
        cmp byte[rbp + rcx - 5264], 47
        lea ecx, [r13 + r14]
        setne al
        add eax, ecx
        cmp eax, 4095
        ja pixie_LBB3_19
        cmp byte[rbp - 44], 0
        jne pixie_LBB3_39
        mov rdi, qword[rbp - 56]
        mov rsi, rbx
        call compare
        test eax, eax
        je pixie_LBB3_40
pixie_LBB3_39:
        mov rdi, rbx
        mov esi, r13d
        call add_entry
        test eax, eax
        jne pixie_LBB3_19
        jmp pixie_LBB3_59
pixie_LBB3_40:
        mov rdi, qword[names]
        inc r13d
        mov rsi, rbx
        mov rdx, r13
        call memcpy
        jmp pixie_LBB3_19
pixie_LBB3_41:
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r12, r12
        js pixie_LBB3_45
pixie_LBB3_42:
        cmp dword[count], 0
        jne pixie_LBB3_47
        lea rax, [pixie_L_str_15]
        jmp pixie_LBB3_46
pixie_LBB3_44:
        lea rax, [pixie_L_str_12]
        jmp pixie_LBB3_2
pixie_LBB3_45:
        lea rax, [pixie_L_str_14]
pixie_LBB3_46:
        mov qword[status], rax
pixie_LBB3_47:
        cmp byte[rbp - 44], 0
        jne pixie_LBB3_56
        mov r14d, dword[count]
        mov r15, qword[names]
        add r14, r14
        xor ebx, ebx
        lea r13, [order]
pixie_LBB3_49:
        cmp r14, rbx
        je pixie_LBB3_56
        movzx r12d, word[rbx + r13]
        imul rsi, r12, 984
        add rsi, r15
        mov rdi, qword[rbp - 56]
        call compare
        add rbx, 2
        test eax, eax
        jne pixie_LBB3_49
        add rbx, -2
        lea rdi, [order+2]
        lea rsi, [order]
        mov rdx, rbx
        call memmove
        mov word[order], r12w
        and dword[queued], 0
        jmp pixie_LBB3_56
pixie_LBB3_52:
        lea rax, [pixie_L_str_9]
        jmp pixie_LBB3_2
pixie_LBB3_53:
        mov r14d, r12d
        sub r14d, ebx
        je pixie_LBB3_58
        mov dword[rbp - 44], 0
        jmp pixie_LBB3_11
pixie_LBB3_55:
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rax, [pixie_L_str_13]
        mov qword[status], rax
pixie_LBB3_56:
        call place
        jmp pixie_LBB3_57
pixie_LBB3_58:
        lea rax, [pixie_L_str_11]
        jmp pixie_LBB3_2
pixie_LBB3_59:
        lea rax, [pixie_L_str_13]
        mov qword[status], rax
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp pixie_LBB3_42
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
        lea rcx, [pixie_L_str_19]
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
        je pixie_LBB4_17
pixie_LBB4_20:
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
pixie_LBB4_23:
        xor eax, eax
        cmp dword[count], 23
        setb al
        lea eax, [rax + 8*rax]
        add eax, 313
        mov dword[rbp - 44], eax
        xor r15d, r15d
        push 1
        pop rbx
pixie_LBB4_24:
        cmp r14d, 405
        je pixie_LBB4_31
        mov r13d, dword[first]
        add r13d, r15d
        mov r12d, dword[count]
        cmp r13d, r12d
        jae pixie_LBB4_32
        cmp r13d, dword[cursor]
        jne pixie_LBB4_28
        xor edi, edi
        mov esi, r14d
        mov edx, dword[rbp - 44]
        push 15
        pop rcx
        mov r8d, 4408131
        call box
pixie_LBB4_28:
        mov eax, dword[playing]
        cmp r13d, eax
        jne pixie_LBB4_30
        push 6
        pop rdi
        mov esi, r14d
        mov edx, 15658734
        lea rcx, [pixie_L_str_20]
        call draw_text
        mov eax, dword[playing]
pixie_LBB4_30:
        cmp r13d, eax
        mov edx, 11382445
        mov eax, 1549004
        cmove edx, eax
        mov eax, r13d
        lea rcx, [order]
        movzx eax, word[rcx + 2*rax]
        imul rcx, rax, 984
        add rcx, qword[names]
        push 20
        pop rdi
        mov esi, r14d
        push 36
        pop r8
        mov r9d, ebx
        call draw_label
        inc r15d
        add r14d, 15
        jmp pixie_LBB4_24
pixie_LBB4_31:
        mov r12d, dword[count]
pixie_LBB4_32:
        cmp r12d, 22
        jbe pixie_LBB4_34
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
pixie_LBB4_34:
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
        js pixie_LBB4_36
        push 10
        pop rsi
        mov eax, ecx
        cdq
        idiv esi
        add al, 48
        mov byte[rbp - 57], al
        add dl, 48
        mov byte[rbp - 56], dl
pixie_LBB4_36:
        cmp byte[deleting], 0
        je pixie_LBB4_38
        lea rcx, [pixie_L_str_21]
        jmp pixie_LBB4_41
pixie_LBB4_38:
        cmp dword[help], 0
        je pixie_LBB4_40
        lea rcx, [pixie_L_str_22]
        jmp pixie_LBB4_41
pixie_LBB4_17:
        test edx, edx
        js pixie_LBB4_21
        mov rcx, qword[names]
        test rcx, rcx
        je pixie_LBB4_21
        lea rsi, [order]
        movzx esi, word[rsi + 2*rdx]
        imul rsi, rsi, 984
        add rcx, rsi
        jmp pixie_LBB4_20
pixie_LBB4_21:
        cmp dword[count], 0
        jne pixie_LBB4_23
        lea rcx, [pixie_L_str_9]
        push 8
        pop rdi
        push 23
        pop rsi
        mov edx, 11382445
        call draw_text
        jmp pixie_LBB4_23
pixie_LBB4_40:
        mov eax, 4294967295
        cmp rcx, rax
        lea rax, [pixie_L_str_23]
        lea rcx, [rbp - 64]
        cmovg rcx, rax
pixie_LBB4_41:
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
        lea rsi, [pixie_L_str_16]
        mov rdi, rbx
        call compare
        push 1
        pop r14
        test eax, eax
        je pixie_LBB10_10
        lea rsi, [pixie_L_str_17]
        mov rdi, rbx
        call compare
        test eax, eax
        je pixie_LBB10_10
        lea rsi, [pixie_L_str_18]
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
        mov r13d, esi
        mov r14, rdi
        mov eax, dword[count]
        cmp eax, dword[add_entry.slots]
        jne pixie_LBB13_1
        lea ecx, [rax + rax]
        mov edx, 2000
        cmp ecx, edx
        cmovb edx, ecx
        test eax, eax
        push 32
        pop rbx
        cmovne ebx, edx
        imul edx, ebx, 984
        xor r12d, r12d
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle pixie_LBB13_9
        mov r15, rax
        mov qword[rbp - 48], r13
        mov qword[names], rax
        mov dword[add_entry.slots], ebx
        mov eax, dword[count]
        jmp pixie_LBB13_4
pixie_LBB13_1:
        mov qword[rbp - 48], r13
        mov r15, qword[names]
pixie_LBB13_4:
        mov r13d, eax
        lea rax, [order]
        lea rbx, [rax + 2*r13]
        mov qword[rbp - 56], r13
pixie_LBB13_5:
        test r13, r13
        je pixie_LBB13_8
        lea eax, [r13 - 1]
        lea rcx, [order]
        movzx r12d, word[rcx + 2*rax]
        imul rsi, r12, 984
        add rsi, r15
        mov rdi, r14
        call compare
        test eax, eax
        jns pixie_LBB13_8
        mov word[rbx], r12w
        add rbx, -2
        dec r13
        jmp pixie_LBB13_5
pixie_LBB13_8:
        imul rax, qword[rbp - 56], 984
        add r15, rax
        mov rdx, qword[rbp - 48]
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
        push 1
        pop r12
pixie_LBB13_9:
        mov eax, r12d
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
        sub rsp, 200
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
        cmp r8d, 192
        ja pixie_LBB17_15
        mov r10b, byte[r13]
        inc r13
        mov r11, r13
pixie_LBB17_11:
        mov r9d, ecx
        mov r13, r11
        mov ecx, ecx
        mov byte[rbp + rcx - 240], r10b
        cmp r11, rax
        jae pixie_LBB17_14
        mov r10b, byte[r13]
        cmp r10b, -65
        jg pixie_LBB17_14
        lea r8d, [r9 + 2]
        lea ecx, [r9 + 1]
        lea r11, [r13 + 1]
        cmp r8d, 193
        jb pixie_LBB17_11
pixie_LBB17_14:
        inc r9d
        mov ecx, r9d
        jmp pixie_LBB17_7
pixie_LBB17_15:
        mov eax, ecx
        mov byte[rbp + rax - 240], 0
        lea rcx, [rbp - 240]
        call draw_text
        add rsp, 200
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
        mov r14, rsi
        mov r12d, edi
        lea r13, [directory]
        mov rdi, r13
        call length
        mov ebx, eax
        mov r15d, eax
        mov rdi, r14
        mov rsi, r13
        mov rdx, r15
        call memcpy
        lea eax, [rbx - 1]
        cmp byte[r14 + rax], 47
        je pixie_LBB19_2
        inc ebx
        mov byte[r14 + r15], 47
        mov r15, rbx
pixie_LBB19_2:
        mov eax, r12d
        lea rcx, [order]
        movzx eax, word[rcx + 2*rax]
        imul r12, rax, 984
        add r12, qword[names]
        mov rdi, r12
        call length
        mov r13d, eax
        add r14, r15
        lea edx, [r13 + 1]
        mov rdi, r14
        mov rsi, r12
        call memcpy
        add ebx, r13d
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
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
        lea rax, [pixie_L_str_29]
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
        mov rcx, qword[names]
        imul rdi, r14, 984
        add rdi, rcx
        imul rsi, rax, 984
        add rsi, rcx
        mov edx, 984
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
        db 70,105,108,101,32,110,97,109,101,32,105,115,32,116,111,111,32,108,111,110,103,0
pixie_L_str_11:
        db 85,115,101,32,97,110,32,97,98,115,111,108,117,116,101,32,102,105,108,101,32,112,97,116,104,0
pixie_L_str_12:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,102,111,108,100,101,114,0
pixie_L_str_13:
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,0
pixie_L_str_14:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,101,118,101,114,121,32,101,110,116,114,121,0
pixie_L_str_15:
        db 78,111,32,115,117,112,112,111,114,116,101,100,32,97,117,100,105,111,32,102,105,108,101,115,0
pixie_L_str_16:
        db 46,109,112,51,0
pixie_L_str_17:
        db 46,119,97,118,0
pixie_L_str_18:
        db 46,120,109,0
pixie_L_str_19:
        db 80,105,120,105,101,0
pixie_L_str_20:
        db 62,0
pixie_L__const_draw_level:
        db 86,111,108,117,109,101,32,48,48,47,49,48,0
pixie_L_str_21:
        db 68,101,108,101,116,101,32,102,105,108,101,63,32,69,110,116,101,114,32,47,32,69,115,99,0
pixie_L_str_22:
        db 79,32,79,112,101,110,32,47,32,80,32,80,108,97,121,32,47,32,82,32,82,101,112,101,97,116,32,47,32,83,32,83,104,117,102,102,108,101,0
pixie_L_str_23:
        db 77,117,116,101,100,0
pixie_L_str_24:
        db 67,111,117,108,100,32,110,111,116,32,112,108,97,121,32,116,104,105,115,32,102,105,108,101,0
pixie_L_str_25:
        db 45,104,32,0
pixie_L_str_26:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,32,102,111,114,32,65,67,57,55,115,110,100,0
pixie_L_str_27:
        db 47,80,82,79,71,82,65,77,83,47,65,67,57,55,83,78,68,46,66,73,78,0
pixie_L_str_28:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,65,67,57,55,115,110,100,0
pixie_L_str_29:
        db 67,111,117,108,100,32,110,111,116,32,100,101,108,101,116,101,32,102,105,108,101,0
pixie_L_str_30:
        db 47,80,82,79,71,82,65,77,83,47,77,80,51,73,78,70,79,46,66,73,78,0
pixie_L_str_31:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,102,105,108,101,32,105,110,102,111,114,109,97,116,105,111,110,0
pixie_L_str_32:
        db 32,98,121,116,101,115,0
pixie_L_str_33:
        db 47,80,82,79,71,82,65,77,83,47,86,79,76,85,77,69,46,66,73,78,0
        align 16
settings_prefix:
        db 91,80,105,120,105,101,93,10,108,97,115,116,95,102,111,108,100,101,114,61,0
pixie_L_str_34:
        db 99,111,109,112,97,99,116,61,0
pixie_L_str_35:
        db 119,105,110,95,120,95,110,111,114,109,97,108,61,0
pixie_L_str_36:
        db 119,105,110,95,121,95,110,111,114,109,97,108,61,0
pixie_L_str_37:
        db 119,105,110,95,120,95,115,109,97,108,108,61,0
pixie_L_str_38:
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
        rb 4096
        align 8
names:
        rb 8
        align 16
order:
        rb 4000
        align 4
add_entry.slots:
        rb 4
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
        rb 4096
        align 16
detail:
        rb 40
        align 8
last_click:
        rb 8
end virtual
