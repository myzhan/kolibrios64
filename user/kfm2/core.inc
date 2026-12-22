; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov rbx, rdi
        mov qword[client_prefix], 1581152
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 2989152
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm2_LBB0_567
        mov r14, rax
        mov rax, qword[client_prefix]
        add rax, r14
        mov qword[frame], rax
        mov dword[client_width], 800
        mov dword[client_height], 440
        xor r15d, r15d
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 20972224
        xor ecx, ecx
        call native_call
        test r14, r14
        je kfm2_LBB0_567
        mov qword[panes], r14
        or dword[scroll_pane], -1
        lea rdi, [config_path]
        lea r14, [rbp - 160]
        push 8
        pop rdx
        mov rsi, r14
        call load_bounded
        mov edi, dword[r14 + 4]
        cmp edi, 8
        push 2
        pop rcx
        cmovae edi, ecx
        cmp dword[r14], 843925067
        cmovne edi, ecx
        cmp rax, 8
        cmovne edi, ecx
        call apply_settings
        lea rdi, [media_generation]
        call read_volumes
        mov qword[volume_mask], rax
        bsf r14, rax
        cmove r14d, r15d
        mov rdi, qword[panes]
        mov esi, r14d
        call set_volume
        mov edi, 790576
        add rdi, qword[panes]
        mov esi, r14d
        call set_volume
        mov al, byte[rbx]
        cmp al, 47
        jne kfm2_LBB0_15
kfm2_LBB0_3:
        mov r14, qword[panes]
        mov rdi, r14
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        mov ebx, eax
        mov dword[r14 + 4116], 1
        xor r15d, r15d
        mov r13, qword[volume_mask]
        lea r12, [rbp - 160]
kfm2_LBB0_4:
        cmp r15, 54
        je kfm2_LBB0_568
        bt r13, r15
        jae kfm2_LBB0_9
        mov rdi, r12
        mov esi, r15d
        call volume_path
        mov ecx, eax
        xor edx, edx
kfm2_LBB0_7:
        cmp rcx, rdx
        je kfm2_LBB0_10
        mov sil, byte[r14 + rdx]
        cmp sil, byte[rbp + rdx - 160]
        lea rdx, [rdx + 1]
        je kfm2_LBB0_7
kfm2_LBB0_9:
        inc r15
        jmp kfm2_LBB0_4
kfm2_LBB0_10:
        mov dword[r14 + 4112], r15d
        mov dword[r14 + 4116], eax
kfm2_LBB0_11:
        cmp ebx, eax
        jbe kfm2_LBB0_14
        dec ebx
        cmp byte[r14 + rbx], 47
        jne kfm2_LBB0_14
        mov byte[r14 + rbx], 0
        mov eax, dword[r14 + 4116]
        jmp kfm2_LBB0_11
kfm2_LBB0_14:
        mov rdi, r14
        call load_pane
        jmp kfm2_LBB0_17
kfm2_LBB0_15:
        add al, -48
        cmp al, 5
        ja kfm2_LBB0_17
        cmp byte[rbx + 1], 58
        je kfm2_LBB0_3
kfm2_LBB0_17:
        push 1
        pop rbx
kfm2_LBB0_18:
        call paint
kfm2_LBB0_19:
        mov eax, dword[dialog]
        movzx esi, byte[retry_resize]
        cmp dword[info], 0
        mov dword[rbp - 80], eax
        je kfm2_LBB0_21
        xor edx, edx
        jmp kfm2_LBB0_24
kfm2_LBB0_21:
        cmp eax, 14
        jne kfm2_LBB0_23
        xor eax, eax
        cmp dword[batch+4160], 0
        setne al
        lea rdx, [rax + 4*rax]
        jmp kfm2_LBB0_24
kfm2_LBB0_23:
        cmp dword[scroll_pane], 0
        push 20
        pop rdx
        push 1
        pop rax
        cmovns rdx, rax
kfm2_LBB0_24:
        xor esi, 1
        shl esi, 12
        or rsi, 523
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, rax
        mov rax, -9223372036854775792
        mov qword[rbp - 56], rcx
        test rcx, rax
        jne kfm2_LBB0_567
        call update_media
        mov r14d, eax
        mov rdx, qword[worker_pid]
        xor r15d, r15d
        test rdx, rdx
        je kfm2_LBB0_29
        cmp dword[dialog], 0
        jne kfm2_LBB0_29
        xor r15d, r15d
        push 10
        pop rdi
        push 5
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, -12
        je kfm2_LBB0_29
        and qword[worker_pid], 0
        and qword[status], 0
        mov rdi, qword[panes]
        call refresh_pane
        mov rdi, qword[panes]
        mov eax, 790576
        add rdi, rax
        call refresh_pane
        and qword[last_click], 0
        mov r15d, ebx
kfm2_LBB0_29:
        bt dword[rbp - 56], 12
        jb kfm2_LBB0_31
        test byte[retry_resize], 1
        je kfm2_LBB0_45
kfm2_LBB0_31:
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
        jle kfm2_LBB0_45
        mov r12, rax
        mov dword[rbp - 48], r14d
        movzx edx, r12w
        mov ebx, r12d
        shr ebx, 16
        mov rcx, qword[client_prefix]
        mov eax, dword[client_width]
        mov r14d, dword[client_height]
        imul r14, rax
        lea rsi, [4*r14]
        mov qword[rbp - 96], rdx
        lea eax, [4*rdx]
        mov r13, rbx
        imul r13, rax
        mov qword[rbp - 88], rcx
        add rcx, r13
        mov qword[rbp - 64], rsi
        cmp r13, rsi
        mov qword[rbp - 72], rcx
        jbe kfm2_LBB0_34
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 72]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm2_LBB0_44
kfm2_LBB0_34:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r12
        call native_call
        cmp rax, r12
        jne kfm2_LBB0_42
        mov rax, qword[rbp - 96]
        mov dword[client_width], eax
        mov dword[client_height], ebx
        cmp r13, qword[rbp - 64]
        jae kfm2_LBB0_37
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 72]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm2_LBB0_37:
        mov rbx, qword[panes]
        xor r15d, r15d
kfm2_LBB0_38:
        cmp r15, 1581152
        je kfm2_LBB0_62
        lea r14, [rbx + r15]
        mov rdi, r14
        call pane_track
        cmp dword[rbx + r15 + 4104], edx
        jbe kfm2_LBB0_41
        mov dword[rbx + r15 + 4104], edx
kfm2_LBB0_41:
        mov rdi, r14
        xor esi, esi
        call move_selection
        add r15, 790576
        jmp kfm2_LBB0_38
kfm2_LBB0_42:
        cmp r13, qword[rbp - 64]
        jbe kfm2_LBB0_44
        mov rax, qword[rbp - 88]
        lea rdx, [rax + 4*r14]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm2_LBB0_44:
        mov byte[retry_resize], 1
        push 1
        pop rbx
        mov r14d, dword[rbp - 48]
kfm2_LBB0_45:
        mov rax, qword[rbp - 56]
        and eax, 2048
        or r14d, eax
        or r14d, r15d
        je kfm2_LBB0_47
kfm2_LBB0_46:
        or dword[scroll_pane], -1
        jmp kfm2_LBB0_48
kfm2_LBB0_47:
        xor r14d, r14d
kfm2_LBB0_48:
        call kfm_modifiers
        mov ecx, ebx
        test al, 3
        jne kfm2_LBB0_51
        push 2
        pop rcx
        test al, 4
        jne kfm2_LBB0_51
        shl eax, 28
        sar eax, 31
        and eax, 3
        mov ecx, eax
kfm2_LBB0_51:
        cmp ecx, dword[modifier_row]
        je kfm2_LBB0_53
        mov dword[modifier_row], ecx
        mov r14d, ebx
kfm2_LBB0_53:
        test byte[rbp - 56], 1
        je kfm2_LBB0_159
        call kfm_key_event
        mov r12, rax
        mov rcx, rax
        shr rcx, 32
        mov r13d, ecx
        and r13d, 65535
        sete al
        test cl, cl
        sets dl
        or dl, al
        jne kfm2_LBB0_159
        and qword[last_click], 0
        or dword[scroll_pane], -1
        mov eax, dword[dialog]
        mov edx, eax
        and edx, -2
        cmp edx, 100
        jne kfm2_LBB0_63
        push 3
        pop rsi
        cmp eax, 100
        je kfm2_LBB0_58
        mov esi, dword[parents]
kfm2_LBB0_58:
        and ecx, 127
        cmp ecx, 80
        je kfm2_LBB0_92
        cmp ecx, 72
        je kfm2_LBB0_91
        cmp ecx, 1
        jne kfm2_LBB0_93
        and dword[dialog], 0
        jmp kfm2_LBB0_146
kfm2_LBB0_62:
        and qword[last_click], 0
        push 1
        pop rbx
        mov r14d, ebx
        jmp kfm2_LBB0_46
kfm2_LBB0_63:
        mov rdi, r12
        shr rdi, 48
        test eax, eax
        je kfm2_LBB0_77
kfm2_LBB0_64:
        cmp r13d, 284
        push 28
        pop rcx
        cmove r13d, ecx
        test eax, -3
        sete cl
        mov edx, r13d
        and edx, 65403
        cmp edx, 74
        je kfm2_LBB0_68
        test cl, cl
        je kfm2_LBB0_68
        lea ecx, [r13 - 71]
        cmp ecx, 12
        ja kfm2_LBB0_68
        mov ecx, r13d
        or ecx, 256
        cmp eax, 2
        cmovne r13d, ecx
        lea edx, [r12 - 48]
        cmp edx, 10
        cmovae r13d, ecx
kfm2_LBB0_68:
        test eax, eax
        je kfm2_LBB0_95
        cmp eax, 13
        ja kfm2_LBB0_76
        mov ecx, 15384
        bt ecx, eax
        jae kfm2_LBB0_76
        test dil, 4
        jne kfm2_LBB0_100
kfm2_LBB0_72:
        cmp eax, 13
        ja kfm2_LBB0_76
        mov ecx, 15384
        bt ecx, eax
        jae kfm2_LBB0_76
        test dil, 3
        je kfm2_LBB0_76
        mov edi, r13d
        mov esi, ebx
        call move_editor
        mov r14d, ebx
        test eax, eax
        jne kfm2_LBB0_159
kfm2_LBB0_76:
        mov edi, r13d
        mov esi, r12d
        call dialog_key
        jmp kfm2_LBB0_158
kfm2_LBB0_77:
        mov edx, dword[active]
        imul r15, rdx, 790576
        add r15, qword[panes]
        test dil, 3
        je kfm2_LBB0_104
        mov r14d, dword[r15 + 4100]
        mov edx, ecx
        and edx, 127
        cmp edx, 81
        je kfm2_LBB0_154
        cmp edx, 71
        je kfm2_LBB0_156
        cmp edx, 72
        je kfm2_LBB0_155
        cmp edx, 73
        je kfm2_LBB0_151
        cmp edx, 79
        je kfm2_LBB0_153
        cmp edx, 80
        je kfm2_LBB0_152
        cmp edx, 28
        jne kfm2_LBB0_104
        lea r14, [r15 + 4144]
        xor ebx, ebx
kfm2_LBB0_86:
        mov eax, dword[r15 + 4096]
        cmp rbx, rax
        jae kfm2_LBB0_103
        mov al, byte[r14 + 12]
        and al, 5
        cmp al, 4
        jne kfm2_LBB0_90
        mov rdi, r15
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm2_LBB0_305
        lea rdi, [source_path]
        call kfm_open
        test rax, rax
        js kfm2_LBB0_305
kfm2_LBB0_90:
        inc rbx
        add r14, 24
        jmp kfm2_LBB0_86
kfm2_LBB0_91:
        mov eax, dword[choice]
        test eax, eax
        cmovne esi, eax
        dec esi
        mov dword[choice], esi
        jmp kfm2_LBB0_146
kfm2_LBB0_92:
        mov eax, dword[choice]
        inc eax
        xor edx, edx
        div esi
        mov dword[choice], edx
        jmp kfm2_LBB0_146
kfm2_LBB0_93:
        mov edx, eax
        xor edx, 100
        mov esi, ecx
        xor esi, 57
        or esi, edx
        jne kfm2_LBB0_115
        mov cl, byte[choice]
        mov eax, ebx
        shl eax, cl
        xor dword[pending], eax
        jmp kfm2_LBB0_146
kfm2_LBB0_95:
        mov eax, dword[active]
        imul r12, rax, 790576
        add r12, qword[panes]
        and qword[status], 0
        test dil, 3
        je kfm2_LBB0_118
        cmp r13d, 63
        jne kfm2_LBB0_118
        call current
        mov r14d, ebx
        test rax, rax
        je kfm2_LBB0_159
        test byte[rax + 12], 2
        mov r14d, ebx
        jne kfm2_LBB0_159
        mov rsi, qword[rax + 16]
        push 13
        jmp kfm2_LBB0_123
kfm2_LBB0_100:
        cmp r13d, 30
        jne kfm2_LBB0_125
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov dword[caret], eax
        and dword[anchor], 0
kfm2_LBB0_102:
        and qword[edit_error], 0
kfm2_LBB0_103:
        push 1
        pop rbx
        jmp kfm2_LBB0_158
kfm2_LBB0_104:
        test dil, 4
        jne kfm2_LBB0_128
        test dil, 8
        sete cl
        cmp r13d, 23
        setne dl
        or dl, cl
        jne kfm2_LBB0_137
        call current
        mov r14d, ebx
        test rax, rax
        je kfm2_LBB0_159
        mov r12, rax
        test byte[rax + 12], 3
        mov r14d, ebx
        jne kfm2_LBB0_159
        mov rdi, qword[r12 + 16]
        call extension
        mov r14, rax
        mov rdi, rax
        lea rsi, [kfm2_L_str_159]
        call compare_text
        test eax, eax
        je kfm2_LBB0_111
        mov rdi, r14
        lea rsi, [kfm2_L_str_160]
        call compare_text
        test eax, eax
        je kfm2_LBB0_111
        mov rdi, r14
        lea rsi, [kfm2_L_str_161]
        call compare_text
        mov r14d, ebx
        test eax, eax
        jne kfm2_LBB0_159
kfm2_LBB0_111:
        mov rdi, r15
        mov rsi, r12
        call item_path
        test eax, eax
        je kfm2_LBB0_386
        lea rdi, [kfm2_L_str_158]
kfm2_LBB0_113:
        lea rsi, [source_path]
kfm2_LBB0_114:
        call spawn_tool
        jmp kfm2_LBB0_158
kfm2_LBB0_115:
        cmp ecx, 28
        jne kfm2_LBB0_146
        cmp eax, 100
        jne kfm2_LBB0_145
        call save_settings
        jmp kfm2_LBB0_146
kfm2_LBB0_118:
        test dil, 3
        je kfm2_LBB0_130
        cmp r13d, 64
        jne kfm2_LBB0_130
        call current
        mov r14d, ebx
        test rax, rax
        je kfm2_LBB0_159
        test byte[rax + 12], 2
        mov r14d, ebx
        jne kfm2_LBB0_159
        mov rsi, qword[rax + 16]
        push 10
kfm2_LBB0_123:
        pop rdi
        call begin_name
        jmp kfm2_LBB0_158
kfm2_LBB0_125:
        lea ecx, [r13 - 45]
        cmp ecx, 1
        ja kfm2_LBB0_134
        mov eax, dword[caret]
        mov r14d, dword[anchor]
        cmp eax, r14d
        jne kfm2_LBB0_281
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov r14d, eax
        xor ebx, ebx
        jmp kfm2_LBB0_282
kfm2_LBB0_128:
        mov edx, ecx
        and edx, 65406
        cmp edx, 2
        jne kfm2_LBB0_140
        add r13d, -2
        mov dword[active], r13d
        mov edi, r13d
        jmp kfm2_LBB0_133
kfm2_LBB0_130:
        lea ecx, [r13 - 59]
        test dil, 8
        je kfm2_LBB0_148
        cmp ecx, 1
        ja kfm2_LBB0_148
        xor edi, edi
        cmp r13d, 60
        sete dil
kfm2_LBB0_133:
        call choose_disk
        jmp kfm2_LBB0_158
kfm2_LBB0_134:
        cmp r13d, 47
        push 1
        pop rbx
        jne kfm2_LBB0_72
        mov esi, 4096
        lea r14, [name_shortcut.edit_scratch]
        mov rdi, r14
        call text_clip_read
        test rax, rax
        jle kfm2_LBB0_311
        mov rdi, r14
        mov esi, eax
        mov edx, ebx
        call replace_text
        jmp kfm2_LBB0_158
kfm2_LBB0_137:
        test dil, 8
        jne kfm2_LBB0_64
        lea ecx, [r13 - 59]
        cmp ecx, 9
        ja kfm2_LBB0_307
        add r13d, -58
        mov edi, r13d
        call function_key
        jmp kfm2_LBB0_158
kfm2_LBB0_140:
        lea edx, [r13 - 4]
        cmp edx, 7
        ja kfm2_LBB0_286
        add r13d, -2
        mov rax, qword[volume_mask]
kfm2_LBB0_142:
        add r13d, -1
        jae kfm2_LBB0_295
        test rax, rax
        je kfm2_LBB0_295
        lea rcx, [rax - 1]
        and rax, rcx
        jmp kfm2_LBB0_142
kfm2_LBB0_145:
        call choose_parent
kfm2_LBB0_146:
        mov ecx, dword[choice]
        mov eax, dword[first_parent]
        cmp ecx, eax
        setb sil
        cmovb eax, ecx
        lea edx, [rax + 8]
        cmp ecx, edx
        setae dil
        or dil, sil
        mov r14d, ebx
        je kfm2_LBB0_159
        lea esi, [rcx - 7]
        cmp ecx, edx
        cmovae eax, esi
        mov dword[first_parent], eax
        jmp kfm2_LBB0_158
kfm2_LBB0_148:
        test dil, 8
        je kfm2_LBB0_301
        cmp r13d, 28
        jne kfm2_LBB0_301
        call show_file_info
        jmp kfm2_LBB0_158
kfm2_LBB0_151:
        mov eax, dword[client_height]
        add eax, -106
        cmp dword[large_icons], 0
        push 34
        pop rcx
        push 20
        pop rdx
        cmove ecx, edx
        cdq
        idiv ecx
        mov esi, eax
        neg esi
        jmp kfm2_LBB0_157
kfm2_LBB0_152:
        mov esi, ebx
        jmp kfm2_LBB0_157
kfm2_LBB0_153:
        mov esi, 32768
        jmp kfm2_LBB0_157
kfm2_LBB0_154:
        mov eax, dword[client_height]
        add eax, -106
        cmp dword[large_icons], 0
        push 34
        pop rcx
        push 20
        pop rdx
        cmove ecx, edx
        cdq
        idiv ecx
        mov esi, eax
        jmp kfm2_LBB0_157
kfm2_LBB0_155:
        push -1
        pop rsi
        jmp kfm2_LBB0_157
kfm2_LBB0_156:
        mov esi, -32768
kfm2_LBB0_157:
        mov rdi, r15
        call move_selection
        mov edx, dword[r15 + 4100]
        mov rdi, r15
        mov esi, r14d
        call toggle_range
        and qword[last_click], 0
        and qword[status], 0
kfm2_LBB0_158:
        mov r14d, ebx
kfm2_LBB0_159:
        mov dword[rbp - 48], r14d
        test byte[rbp - 56], 2
        jne kfm2_LBB0_162
        cmp dword[scroll_pane], 0
        jns kfm2_LBB0_162
kfm2_LBB0_161:
        push 20
        pop r14
        jmp kfm2_LBB0_183
kfm2_LBB0_162:
        call nav_pointer
        mov r12, rax
        test r12d, r12d
        sets al
        bt r12, 32
        setae cl
        or cl, al
        cmp cl, 1
        push 20
        pop r14
        jne kfm2_LBB0_164
        or dword[scroll_pane], -1
kfm2_LBB0_164:
        mov rax, r12
        shr rax, 32
        test r12d, r12d
        sets cl
        bt eax, 8
        setae al
        or al, cl
        je kfm2_LBB0_170
        movsxd rax, dword[scroll_pane]
        test rax, rax
        js kfm2_LBB0_183
        imul r13, rax, 790576
        add r13, qword[panes]
        sar r12d, 16
        sub r12d, dword[scroll_grab]
        add r12d, -56
        mov rdi, r13
        call pane_track
        xor esi, esi
        test r12d, r12d
        jle kfm2_LBB0_182
        mov rcx, rax
        shr rcx, 32
        je kfm2_LBB0_182
        cmp r12d, ecx
        jge kfm2_LBB0_181
        imul r12d, edx
        mov eax, ecx
        shr eax, 1
        add eax, r12d
        cdq
        idiv ecx
        mov esi, eax
        jmp kfm2_LBB0_182
kfm2_LBB0_170:
        or dword[scroll_pane], -1
        movzx r8d, r12w
        mov r13d, dword[client_width]
        mov dword[rbp - 48], ebx
        cmp r8d, r13d
        jge kfm2_LBB0_183
        mov r9d, r12d
        shr r9d, 16
        mov ecx, dword[client_height]
        mov dword[rbp - 48], ebx
        cmp r9d, ecx
        jge kfm2_LBB0_183
        mov eax, dword[dialog]
        cmp eax, 13
        ja kfm2_LBB0_245
        mov edx, 15384
        bt edx, eax
        jae kfm2_LBB0_237
        add r13d, -576
        mov eax, r13d
        cdq
        push -2
        pop rsi
        idiv esi
        mov r12d, eax
        add ecx, -192
        mov eax, ecx
        cdq
        idiv esi
        mov r13d, eax
        lea r15d, [r12 + r8]
        add r15d, -16
        cmp r15d, 539
        ja kfm2_LBB0_234
        lea eax, [r9 + r13]
        add eax, -44
        cmp eax, 21
        ja kfm2_LBB0_234
        mov qword[rbp - 48], r9
        mov qword[rbp - 64], r8
        shr r15d, 3
        mov r14d, dword[view_start]
kfm2_LBB0_177:
        mov dword[caret], r14d
        test r15d, r15d
        je kfm2_LBB0_233
        mov edi, r14d
        lea rax, [prompt]
        cmp byte[rdi + rax], 0
        je kfm2_LBB0_233
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        sub r15d, eax
        jb kfm2_LBB0_233
        mov edi, r14d
        call next_char
        mov r14d, eax
        jmp kfm2_LBB0_177
kfm2_LBB0_181:
        mov esi, edx
kfm2_LBB0_182:
        mov rdi, r13
        call scroll_to
        or dword[rbp - 48], eax
kfm2_LBB0_183:
        xor r15d, r15d
        push 34
        pop r12
        lea r13, [rbp - 160]
kfm2_LBB0_184:
        cmp r15d, 2
        je kfm2_LBB0_194
        test r15d, r15d
        mov eax, 512
        push 8
        pop rcx
        cmove eax, ecx
        test dword[rbp - 56], eax
        je kfm2_LBB0_193
        mov rdi, r13
        test r15d, r15d
        je kfm2_LBB0_188
        call kfm_hscroll
        jmp kfm2_LBB0_189
kfm2_LBB0_188:
        call kfm_scroll
kfm2_LBB0_189:
        mov esi, eax
        cmp dword[dialog], 0
        jne kfm2_LBB0_193
        mov r8d, dword[rbp - 160]
        movzx ecx, r8w
        mov edi, dword[client_width]
        cmp ecx, edi
        setge al
        cmp r8d, 3670016
        setb dl
        or dl, al
        jne kfm2_LBB0_193
        shr r8d, 16
        cmp dword[large_icons], 0
        mov r9d, dword[client_height]
        mov r10d, r12d
        cmove r10d, r14d
        lea eax, [r9 - 106]
        cdq
        idiv r10d
        neg edx
        lea eax, [r9 + rdx]
        add eax, -50
        cmp r8d, eax
        jge kfm2_LBB0_193
        mov rax, qword[panes]
        shr edi, 1
        xor edx, edx
        cmp ecx, edi
        setae dl
        imul rcx, rdx, 790576
        lea rdi, [rax + rcx]
        add esi, dword[rax + rcx + 4104]
        call scroll_to
        or dword[rbp - 48], eax
kfm2_LBB0_193:
        inc r15d
        jmp kfm2_LBB0_184
kfm2_LBB0_194:
        cmp dword[rbp - 80], 14
        jne kfm2_LBB0_216
        cmp dword[dialog], 14
        mov r14d, dword[rbp - 48]
        jne kfm2_LBB0_511
        cmp dword[batch+4128], 0
        je kfm2_LBB0_217
        call ft_revision
        cmp rax, qword[ft_seen]
        jne kfm2_LBB0_226
        mov rax, qword[batch+4176]
        cmp rax, qword[media_generation]
        jne kfm2_LBB0_227
        cmp qword[batch+4168], 0
        jne kfm2_LBB0_437
        cmp dword[batch+4156], 0
        jne kfm2_LBB0_437
        mov r15d, dword[batch+4136]
        mov dword[batch+4140], r15d
        mov r14d, dword[ft_used]
        mov esi, r14d
        sub esi, r15d
        setb al
        cmp esi, 17
        setb cl
        or cl, al
        lea rbx, [kfm2_L_str_142]
        jne kfm2_LBB0_432
        mov eax, dword[active]
        imul r12, rax, 790576
        add r12, qword[panes]
        mov rax, qword[transfer]
        mov qword[rbp - 80], rax
        lea rdi, [rax + r15]
        add rdi, 16
        add esi, -16
        mov qword[rbp - 56], rdi
        call ft_name
        mov r13d, eax
        lea eax, [r13 - 4096]
        lea rbx, [kfm2_L_str_169]
        cmp eax, -4095
        jb kfm2_LBB0_432
        mov eax, r13d
        and eax, 4088
        add eax, r15d
        add eax, 24
        lea rbx, [kfm2_L_str_170]
        mov dword[rbp - 64], eax
        cmp eax, r14d
        ja kfm2_LBB0_432
        mov rax, qword[rbp - 80]
        lea rsi, [rax + 24]
        lea rdi, [ft_source]
        mov rdx, qword[rbp - 56]
        mov ecx, r13d
        call ft_join
        lea rbx, [kfm2_L_str_170]
        test eax, eax
        je kfm2_LBB0_432
        lea rdi, [ft_target]
        mov rsi, r12
        mov rdx, qword[rbp - 56]
        mov ecx, r13d
        call ft_join
        lea rbx, [kfm2_L_str_170]
        test eax, eax
        je kfm2_LBB0_432
        lea rdi, [ft_source]
        lea r14, [rbp - 160]
        mov rsi, r14
        call ft_stat
        lea rbx, [kfm2_L_str_171]
        test rax, rax
        jne kfm2_LBB0_432
        mov rcx, qword[rbp - 80]
        add rcx, r15
        mov rax, qword[rbp - 160]
        lea rbx, [kfm2_L_str_171]
        cmp rax, qword[rcx]
        jne kfm2_LBB0_432
        mov rdx, rcx
        mov rax, qword[rbp - 152]
        mov ecx, dword[rcx + 12]
        lea rbx, [kfm2_L_str_171]
        cmp rax, rcx
        jne kfm2_LBB0_432
        mov ecx, dword[rdx + 8]
        lea rbx, [kfm2_L_str_171]
        cmp ecx, dword[rbp - 144]
        jne kfm2_LBB0_432
        test al, 1
        je kfm2_LBB0_212
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea rbx, [kfm2_L_str_172]
        je kfm2_LBB0_432
kfm2_LBB0_212:
        lea rdi, [ft_target]
        mov rsi, r14
        call ft_stat
        cmp rax, -3
        je kfm2_LBB0_214
        lea rbx, [kfm2_L_str_114]
        test rax, rax
        jne kfm2_LBB0_432
kfm2_LBB0_214:
        mov ecx, dword[rbp - 64]
        mov dword[batch+4140], ecx
        mov eax, dword[batch+8]
        inc eax
        cmp eax, dword[batch+4]
        jne kfm2_LBB0_431
        cmp ecx, dword[ft_used]
        lea rbx, [kfm2_L_str_142]
        mov eax, 0
        cmove rbx, rax
        jmp kfm2_LBB0_432
kfm2_LBB0_216:
        mov r14d, dword[rbp - 48]
        jmp kfm2_LBB0_511
kfm2_LBB0_217:
        mov rax, qword[batch+16]
        mov ecx, dword[batch+8]
        mov eax, dword[rax + 4*rcx]
        mov ecx, dword[active]
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        imul rax, rax, 24
        mov rsi, qword[rax + rdi + 4144]
        mov ecx, dword[rax + rdi + 4152]
        mov dword[rbp - 56], ecx
        movzx r15d, byte[rax + rdi + 4157]
        cmp qword[batch+4168], 0
        jne kfm2_LBB0_232
        cmp dword[batch+4156], 0
        jne kfm2_LBB0_232
        mov r12, rsi
        lea rbx, [rax + rdi]
        add rbx, 4144
        mov rsi, rbx
        call item_path
        test eax, eax
        je kfm2_LBB0_228
        mov rdi, rbx
        call source_matches
        test eax, eax
        je kfm2_LBB0_229
        mov eax, dword[batch]
        cmp eax, 5
        jne kfm2_LBB0_230
kfm2_LBB0_222:
        cmp byte[batch+32], 0
        lea rdx, [batch+32]
        jne kfm2_LBB0_224
        mov rdx, qword[rbx + 16]
kfm2_LBB0_224:
        mov eax, dword[active]
        xor rax, 1
        imul rsi, rax, 790576
        add rsi, qword[panes]
        lea rbx, [dest_path]
        mov rdi, rbx
        call child_path
        test eax, eax
        je kfm2_LBB0_252
        mov rdi, rbx
        mov rsi, r13
        call ft_stat
        cmp rax, -3
        lea rbx, [kfm2_L_str_114]
        mov ecx, 0
        cmove rbx, rcx
        test rax, rax
        lea rax, [kfm2_L_str_166]
        cmove rbx, rax
        jmp kfm2_LBB0_253
kfm2_LBB0_226:
        xor r13d, r13d
        mov dword[rbp - 56], 0
        xor esi, esi
        lea rbx, [kfm2_L_str_162]
        jmp kfm2_LBB0_438
kfm2_LBB0_227:
        xor r13d, r13d
        mov dword[rbp - 56], 0
        xor esi, esi
        lea rbx, [kfm2_L_str_140]
        jmp kfm2_LBB0_438
kfm2_LBB0_228:
        lea rbx, [kfm2_L_str_121]
        jmp kfm2_LBB0_253
kfm2_LBB0_229:
        lea rbx, [kfm2_L_str_113]
        jmp kfm2_LBB0_253
kfm2_LBB0_230:
        mov rsi, r12
        test byte[rbx + 13], 1
        jne kfm2_LBB0_250
        cmp eax, 7
        jne kfm2_LBB0_222
kfm2_LBB0_232:
        xor ebx, ebx
kfm2_LBB0_251:
        mov r13, r15
        jmp kfm2_LBB0_438
kfm2_LBB0_233:
        mov dword[anchor], r14d
        push 20
        pop r14
        mov r8, qword[rbp - 64]
        mov r9, qword[rbp - 48]
kfm2_LBB0_234:
        add r13d, r9d
        add r13d, -134
        mov dword[rbp - 48], ebx
        cmp r13d, 23
        ja kfm2_LBB0_183
        add r12d, r8d
        lea eax, [r12 - 336]
        cmp eax, 97
        ja kfm2_LBB0_254
kfm2_LBB0_236:
        push 28
        pop rdi
        jmp kfm2_LBB0_256
kfm2_LBB0_237:
        test eax, eax
        je kfm2_LBB0_257
        cmp eax, 2
        jne kfm2_LBB0_245
        add r13d, -576
        mov eax, r13d
        cdq
        push -2
        pop rdi
        idiv edi
        lea esi, [r8 + rax]
        add esi, -16
        add ecx, -192
        mov eax, ecx
        cdq
        idiv edi
        mov dword[rbp - 48], ebx
        cmp esi, 147
        ja kfm2_LBB0_183
        add eax, r9d
        add eax, -41
        mov dword[rbp - 48], ebx
        cmp eax, 119
        ja kfm2_LBB0_183
        movzx eax, al
        mov cl, 24
        div cl
        movzx ecx, al
        add ecx, dword[volume_scroll]
        mov rax, qword[disk_choices]
        neg ecx
kfm2_LBB0_242:
        test ecx, ecx
        je kfm2_LBB0_276
        test rax, rax
        je kfm2_LBB0_276
        lea rdx, [rax - 1]
        and rax, rdx
        inc ecx
        jmp kfm2_LBB0_242
kfm2_LBB0_245:
        cmp eax, 101
        je kfm2_LBB0_264
        mov dword[rbp - 48], ebx
        cmp eax, 100
        jne kfm2_LBB0_183
        add r13d, -576
        mov eax, r13d
        cdq
        push -2
        pop rdi
        idiv edi
        mov esi, eax
        add ecx, -192
        mov eax, ecx
        cdq
        idiv edi
        lea ecx, [rsi + r8]
        add ecx, -16
        cmp ecx, 543
        ja kfm2_LBB0_278
        lea ecx, [rax + r9]
        add ecx, -41
        cmp ecx, 77
        ja kfm2_LBB0_278
        movzx eax, cl
        mov cl, 26
        div cl
        movzx ecx, al
        mov dword[choice], ecx
        mov eax, ebx
        shl eax, cl
        xor dword[pending], eax
        jmp kfm2_LBB0_318
kfm2_LBB0_250:
        lea rbx, [kfm2_L_str_173]
        jmp kfm2_LBB0_251
kfm2_LBB0_252:
        lea rbx, [kfm2_L_str_174]
kfm2_LBB0_253:
        mov r13, r15
        mov rsi, r12
        jmp kfm2_LBB0_438
kfm2_LBB0_254:
        add r12d, -446
        mov dword[rbp - 48], ebx
        cmp r12d, 109
        ja kfm2_LBB0_183
        mov edi, ebx
kfm2_LBB0_256:
        xor esi, esi
        call dialog_key
        jmp kfm2_LBB0_318
kfm2_LBB0_257:
        cmp r12d, 3670016
        jb kfm2_LBB0_270
        lea eax, [rcx - 106]
        cmp dword[large_icons], 0
        push 34
        pop r15
        cmove r15d, r14d
        cdq
        idiv r15d
        mov esi, ecx
        sub esi, edx
        add esi, -50
        cmp r9d, esi
        jge kfm2_LBB0_270
        mov dword[rbp - 96], eax
        shr r13d, 1
        xor ecx, ecx
        cmp r8d, r13d
        setae cl
        mov eax, 0
        cmovae eax, r13d
        sub r8d, eax
        mov qword[rbp - 64], r8
        mov dword[active], ecx
        mov qword[rbp - 88], rcx
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        mov qword[rbp - 72], rdi
        mov r12, r9
        call pane_track
        mov rdi, qword[rbp - 64]
        cmp edi, 4
        setge cl
        lea esi, [r13 - 4]
        cmp edi, esi
        setl sil
        and sil, cl
        mov dword[rbp - 48], ebx
        cmp sil, 1
        jne kfm2_LBB0_183
        add r13d, -18
        cmp edi, r13d
        jge kfm2_LBB0_351
        add r12d, -56
        mov eax, r12d
        xor edx, edx
        div r15d
        mov r13d, eax
        mov rax, qword[rbp - 72]
        add r13d, dword[rax + 4104]
        mov dword[rbp - 48], ebx
        cmp r13d, dword[rax + 4096]
        jae kfm2_LBB0_183
        call kfm_modifiers
        mov r15, qword[rbp - 72]
        mov r14d, dword[r15 + 4100]
        test al, 3
        je kfm2_LBB0_397
        mov rdi, r15
        mov esi, r14d
        mov edx, r13d
        call toggle_range
        jmp kfm2_LBB0_418
kfm2_LBB0_264:
        push -1
        pop rax
        cmp r12d, 2031616
        jb kfm2_LBB0_266
        add r9d, -31
        mov eax, r9d
        xor edx, edx
        div r14d
kfm2_LBB0_266:
        shr r13d, 1
        mov ecx, dword[active]
        imul ecx, r13d
        add ecx, 118
        cmp r8d, ecx
        jl kfm2_LBB0_317
        add ecx, r13d
        add ecx, -122
        cmp r8d, ecx
        setl cl
        cmp eax, 8
        setb dl
        and dl, cl
        cmp dl, 1
        jne kfm2_LBB0_317
        add eax, dword[first_parent]
        cmp eax, dword[parents]
        jae kfm2_LBB0_317
        mov dword[choice], eax
        call choose_parent
        jmp kfm2_LBB0_318
kfm2_LBB0_270:
        and qword[last_click], 0
        lea eax, [rcx - 19]
        cmp r9d, eax
        setge al
        add ecx, -2
        cmp r9d, ecx
        setl cl
        and cl, al
        cmp cl, 1
        jne kfm2_LBB0_297
        mov r14d, ebx
kfm2_LBB0_272:
        cmp r14d, 11
        je kfm2_LBB0_320
        lea edi, [r14 - 1]
        mov r15, r8
        call function_x
        mov r8, r15
        cmp r8d, eax
        jl kfm2_LBB0_275
        mov edi, r14d
        call function_x
        mov r8, r15
        cmp r8d, eax
        jl kfm2_LBB0_319
kfm2_LBB0_275:
        inc r14d
        jmp kfm2_LBB0_272
kfm2_LBB0_276:
        mov dword[rbp - 48], ebx
        test rax, rax
        je kfm2_LBB0_183
        bsf rax, rax
        mov dword[volume_choice], eax
        jmp kfm2_LBB0_236
kfm2_LBB0_278:
        add eax, r9d
        add eax, -134
        mov dword[rbp - 48], ebx
        cmp eax, 25
        ja kfm2_LBB0_183
        add esi, r8d
        lea eax, [rsi - 216]
        cmp eax, 147
        ja kfm2_LBB0_316
        call save_settings
        jmp kfm2_LBB0_318
kfm2_LBB0_281:
        mov ebx, r14d
        cmovb ebx, eax
        cmova r14d, eax
kfm2_LBB0_282:
        mov esi, r14d
        sub esi, ebx
        jbe kfm2_LBB0_284
        mov edi, ebx
        lea rax, [prompt]
        add rdi, rax
        call text_clip_push
        test rax, rax
        js kfm2_LBB0_312
kfm2_LBB0_284:
        cmp r13d, 45
        jne kfm2_LBB0_102
        mov dword[anchor], ebx
        mov dword[caret], r14d
        lea rdi, [kfm2_L_str_7]
        xor esi, esi
        xor edx, edx
        call replace_text
        jmp kfm2_LBB0_102
kfm2_LBB0_286:
        mov edx, ecx
        and edx, 127
        cmp edx, 28
        jne kfm2_LBB0_309
        call current
        mov r14d, ebx
        test rax, rax
        je kfm2_LBB0_159
        mov r12, rax
        test byte[rax + 12], 2
        mov r14d, ebx
        jne kfm2_LBB0_159
        mov rdi, r15
        mov rsi, r12
        call item_path
        test eax, eax
        je kfm2_LBB0_386
        test byte[r12 + 12], 1
        jne kfm2_LBB0_382
        lea rdi, [source_path]
        mov esi, 4096
        call ft_length
        cmp eax, 4095
        jae kfm2_LBB0_386
        inc eax
kfm2_LBB0_293:
        test rax, rax
        je kfm2_LBB0_402
        lea rcx, [rax - 1]
        mov edx, ecx
        lea rsi, [source_path]
        mov dl, byte[rdx + rsi]
        mov byte[rax + rsi], dl
        mov rax, rcx
        jmp kfm2_LBB0_293
kfm2_LBB0_295:
        bsf rsi, rax
        push 54
        pop rax
        cmove esi, eax
        mov r14d, ebx
        cmp esi, 53
        ja kfm2_LBB0_159
        mov rdi, r15
        call set_volume
        jmp kfm2_LBB0_158
kfm2_LBB0_297:
        shr r13d, 1
        xor edi, edi
        cmp r8d, r13d
        setae al
        mov ecx, 0
        cmovae ecx, r13d
        mov r15d, r8d
        sub r15d, ecx
        cmp r15d, 4
        setge cl
        lea edx, [r13 - 4]
        cmp r15d, edx
        setl dl
        and dl, cl
        mov dword[rbp - 48], ebx
        cmp dl, 1
        jne kfm2_LBB0_183
        mov dil, al
        lea eax, [r12 - 589824]
        cmp eax, 1441791
        ja kfm2_LBB0_336
        mov dword[active], edi
        cmp r15d, 113
        ja kfm2_LBB0_355
        call choose_disk
        jmp kfm2_LBB0_318
kfm2_LBB0_301:
        test dil, 7
        je kfm2_LBB0_313
        cmp r13d, 17
        jne kfm2_LBB0_313
        shr edi, 2
        and edi, 1
kfm2_LBB0_304:
        call set_wallpaper
        jmp kfm2_LBB0_158
kfm2_LBB0_305:
        lea rax, [kfm2_L_str_82]
kfm2_LBB0_306:
        mov qword[status], rax
        jmp kfm2_LBB0_103
kfm2_LBB0_307:
        cmp r13d, 57
        jne kfm2_LBB0_321
        mov esi, dword[r15 + 4100]
        mov rdi, r15
        call toggle_item
        jmp kfm2_LBB0_158
kfm2_LBB0_309:
        lea esi, [r13 - 59]
        cmp esi, 3
        ja kfm2_LBB0_328
        mov rdi, r15
        call sort_column
        jmp kfm2_LBB0_158
kfm2_LBB0_311:
        lea rax, [kfm2_L_str_92]
        mov qword[edit_error], rax
        jmp kfm2_LBB0_158
kfm2_LBB0_312:
        lea rax, [kfm2_L_str_91]
        mov qword[edit_error], rax
        jmp kfm2_LBB0_103
kfm2_LBB0_313:
        test dil, 4
        je kfm2_LBB0_343
        lea esi, [r13 - 61]
        cmp esi, 3
        ja kfm2_LBB0_343
        mov rdi, r12
        call sort_pane
        jmp kfm2_LBB0_158
kfm2_LBB0_316:
        add esi, -382
        mov dword[rbp - 48], ebx
        cmp esi, 152
        ja kfm2_LBB0_183
kfm2_LBB0_317:
        and dword[dialog], 0
kfm2_LBB0_318:
        mov dword[rbp - 48], ebx
        jmp kfm2_LBB0_183
kfm2_LBB0_319:
        mov edi, r14d
        call function_key
kfm2_LBB0_320:
        mov dword[rbp - 48], ebx
        jmp kfm2_LBB0_161
kfm2_LBB0_321:
        lea ecx, [r12 - 33]
        cmp ecx, 93
        ja kfm2_LBB0_64
        mov ecx, dword[r15 + 4096]
        test ecx, ecx
        je kfm2_LBB0_64
        lea eax, [r12 - 65]
        lea esi, [r12 + 32]
        cmp eax, 26
        cmovae esi, r12d
        mov edi, ebx
kfm2_LBB0_324:
        cmp edi, ecx
        ja kfm2_LBB0_158
        mov r8d, dword[r15 + 4100]
        lea eax, [rdi + r8]
        xor edx, edx
        div ecx
        imul rax, rdx, 24
        mov rax, qword[r15 + rax + 4160]
        movzx eax, byte[rax]
        lea r9d, [rax - 65]
        lea r10d, [rax + 32]
        cmp r9b, 26
        cmovae r10d, eax
        inc edi
        cmp r10d, esi
        jne kfm2_LBB0_324
        sub edx, r8d
        mov rdi, r15
        mov esi, edx
kfm2_LBB0_327:
        call move_selection
        jmp kfm2_LBB0_158
kfm2_LBB0_328:
        cmp cx, 20
        je kfm2_LBB0_364
        movzx ecx, cx
        cmp ecx, 22
        je kfm2_LBB0_391
        cmp ecx, 49
        je kfm2_LBB0_390
        cmp ecx, 31
        je kfm2_LBB0_364
        cmp ecx, 33
        je kfm2_LBB0_388
        cmp ecx, 34
        je kfm2_LBB0_385
        cmp ecx, 25
        jne kfm2_LBB0_64
        xor edi, edi
        call selected_path
        jmp kfm2_LBB0_158
kfm2_LBB0_336:
        lea eax, [r12 - 2228224]
        mov dword[rbp - 48], ebx
        cmp eax, 1310719
        ja kfm2_LBB0_183
        add r15d, -4
        xor eax, eax
        cmp r8d, r13d
        setae al
        mov dword[active], edi
        imul r14, rax, 790576
        add r14, qword[panes]
        xor r12d, r12d
kfm2_LBB0_338:
        cmp r12d, 4
        je kfm2_LBB0_320
        mov edi, r12d
        call field_x
        lea r13d, [r12 + 1]
        cmp r15d, eax
        jl kfm2_LBB0_342
        mov edi, r13d
        call field_x
        cmp r15d, eax
        jge kfm2_LBB0_342
        mov rdi, r14
        mov esi, r12d
        call sort_column
kfm2_LBB0_342:
        mov r12d, r13d
        jmp kfm2_LBB0_338
kfm2_LBB0_343:
        test dil, 15
        je kfm2_LBB0_345
        cmp ecx, 10
        setb cl
        lea edx, [r13 - 87]
        cmp edx, 2
        setb dl
        or dl, cl
        mov r14d, ebx
        jne kfm2_LBB0_159
kfm2_LBB0_345:
        test dil, 4
        je kfm2_LBB0_365
        lea ecx, [r13 - 45]
        cmp ecx, 1
        ja kfm2_LBB0_365
        xor esi, esi
        cmp r13d, 45
        setne sil
        add esi, 3
        mov rdi, r12
        call collect_file_list
        test rax, rax
        jne kfm2_LBB0_387
        mov rdi, qword[transfer]
        cmp dword[rdi + 16], 0
        lea rax, [kfm2_L_str_134]
        je kfm2_LBB0_387
        mov esi, dword[ft_used]
        call ft_push
        mov rcx, rax
        lea rax, [kfm2_L_str_135]
        test rcx, rcx
        jne kfm2_LBB0_387
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea rax, [kfm2_L_str_137]
        lea rcx, [kfm2_L_str_136]
        cmove rax, rcx
        jmp kfm2_LBB0_387
kfm2_LBB0_351:
        mov dword[rbp - 48], ebx
        test edx, edx
        je kfm2_LBB0_183
        shr rdx, 32
        sub r12d, edx
        add r12d, -56
        js kfm2_LBB0_383
        cmp r12d, eax
        jge kfm2_LBB0_383
        mov rax, qword[rbp - 88]
        mov dword[scroll_pane], eax
        mov dword[scroll_grab], r12d
        jmp kfm2_LBB0_384
kfm2_LBB0_355:
        mov dword[rbp - 48], ebx
        cmp r15d, 118
        jb kfm2_LBB0_183
        xor eax, eax
        cmp r8d, r13d
        setae al
        mov rbx, qword[panes]
        imul r14, rax, 790576
        lea rdi, [rbx + r14]
        mov esi, 4096
        call ft_length
        and dword[parents], 0
        lea rcx, [rbx + r14]
        dec rcx
        push 1
        pop rbx
        mov edx, dword[rcx + 4117]
        xor esi, esi
kfm2_LBB0_357:
        cmp eax, edx
        jbe kfm2_LBB0_380
        cmp rsi, 2048
        ja kfm2_LBB0_380
        mov r8d, eax
        inc eax
kfm2_LBB0_360:
        mov rdi, r8
        cmp r8, rdx
        jbe kfm2_LBB0_362
        lea r8, [rdi - 1]
        dec eax
        cmp byte[rcx + rdi], 47
        jne kfm2_LBB0_360
        jmp kfm2_LBB0_363
kfm2_LBB0_362:
        mov eax, edx
kfm2_LBB0_363:
        cmp rdx, rdi
        sbb eax, 0
        lea rdi, [ends]
        mov dword[rdi + 4*rsi], eax
        inc rsi
        mov dword[parents], esi
        jmp kfm2_LBB0_357
kfm2_LBB0_364:
        xor edi, edi
        cmp r13d, 20
        sete dil
        jmp kfm2_LBB0_304
kfm2_LBB0_365:
        test dil, 4
        je kfm2_LBB0_394
        cmp r13d, 47
        jne kfm2_LBB0_394
        mov r12, qword[media_generation]
        call ft_allocate
        lea rcx, [kfm2_L_str_138]
        test eax, eax
        je kfm2_LBB0_379
        mov rdi, qword[transfer]
        mov esi, 1048576
        lea rdx, [ft_seen]
        call ft_read
        mov r14, rax
        add rax, -1048577
        lea rcx, [kfm2_L_str_139]
        cmp rax, -1048552
        jb kfm2_LBB0_379
        mov r13, qword[transfer]
        cmp dword[r13], 826690635
        lea rcx, [kfm2_L_str_139]
        jne kfm2_LBB0_379
        mov r15d, dword[r13 + 4]
        lea eax, [r15 - 3]
        lea rcx, [kfm2_L_str_139]
        cmp eax, 1
        ja kfm2_LBB0_379
        mov eax, dword[r13 + 16]
        lea rcx, [kfm2_L_str_139]
        mov dword[rbp - 48], eax
        test eax, eax
        je kfm2_LBB0_379
        lea rcx, [kfm2_L_str_140]
        cmp qword[r13 + 8], r12
        jne kfm2_LBB0_379
        mov dword[ft_used], r14d
        lea esi, [r14 - 24]
        lea rdi, [r13 + 24]
        mov qword[rbp - 72], rdi
        mov dword[rbp - 64], esi
        call ft_length
        lea rcx, [kfm2_L_str_141]
        test eax, eax
        je kfm2_LBB0_379
        mov r12d, eax
        cmp eax, dword[rbp - 64]
        sete al
        cmp r12d, 4096
        setae cl
        or cl, al
        lea rcx, [kfm2_L_str_141]
        jne kfm2_LBB0_379
        mov rdi, qword[rbp - 72]
        mov esi, r12d
        call ft_directory
        lea rcx, [kfm2_L_str_141]
        test eax, eax
        je kfm2_LBB0_379
        and r12d, 4088
        add r12d, 32
        lea rcx, [kfm2_L_str_141]
        cmp r12d, dword[r13 + 20]
        jne kfm2_LBB0_379
        lea rcx, [kfm2_L_str_142]
        sub r14d, r12d
        jb kfm2_LBB0_379
        mov eax, r14d
        xor edx, edx
        push 24
        pop rcx
        div ecx
        lea rcx, [kfm2_L_str_142]
        cmp dword[rbp - 48], eax
        jbe kfm2_LBB0_560
kfm2_LBB0_379:
        mov qword[status], rcx
        jmp kfm2_LBB0_158
kfm2_LBB0_380:
        mov dword[rbp - 48], ebx
        test rsi, rsi
        push 20
        pop r14
        je kfm2_LBB0_183
        and dword[choice], 0
        and dword[first_parent], 0
        mov dword[dialog], 101
        jmp kfm2_LBB0_318
kfm2_LBB0_382:
        lea rdi, [kfm2_L_str_85]
        jmp kfm2_LBB0_113
kfm2_LBB0_383:
        mov eax, dword[rbp - 96]
        mov esi, eax
        neg esi
        test r12d, r12d
        cmovns esi, eax
        mov rdi, qword[rbp - 72]
        add esi, dword[rdi + 4104]
        call scroll_to
kfm2_LBB0_384:
        and qword[last_click], 0
        jmp kfm2_LBB0_318
kfm2_LBB0_385:
        mov rdi, r15
        mov esi, 4096
        call ft_length
        cmp eax, 4090
        jbe kfm2_LBB0_403
kfm2_LBB0_386:
        lea rax, [kfm2_L_str_86]
kfm2_LBB0_387:
        mov qword[status], rax
        jmp kfm2_LBB0_158
kfm2_LBB0_388:
        mov rdi, r15
        mov esi, 4096
        call ft_length
        dec eax
        cmp eax, 4088
        jae kfm2_LBB0_408
        lea r14, [source_path]
        mov rdi, r14
        mov esi, 4096
        lea rdx, [key_kfm2.prefix]
        call copy_text
        lea rdi, [source_path+7]
        mov esi, 4089
        mov rdx, r15
        call copy_text
        lea rdi, [kfm2_L_str_84]
        mov rsi, r14
        jmp kfm2_LBB0_114
kfm2_LBB0_390:
        lea rdi, [kfm2_L_str_85]
        mov rsi, r15
        jmp kfm2_LBB0_114
kfm2_LBB0_391:
        mov rdi, r15
kfm2_LBB0_392:
        xor esi, esi
kfm2_LBB0_393:
        call mark_items
        jmp kfm2_LBB0_158
kfm2_LBB0_394:
        test dil, 4
        je kfm2_LBB0_409
        cmp r13d, 19
        jne kfm2_LBB0_409
        mov rdi, r12
        call refresh_pane
        jmp kfm2_LBB0_158
kfm2_LBB0_397:
        test al, 4
        jne kfm2_LBB0_414
        mov dword[r15 + 4100], r13d
        call clock_ticks
        mov rcx, qword[last_click]
        test rcx, rcx
        setne dl
        mov rsi, rax
        sub rsi, rcx
        cmp rsi, 36
        setl sil
        and sil, dl
        mov ecx, dword[active]
        cmp sil, 1
        jne kfm2_LBB0_419
        cmp dword[clicked_pane], ecx
        jne kfm2_LBB0_419
        cmp dword[clicked_row], r13d
        jne kfm2_LBB0_419
        and qword[last_click], 0
        xor edi, edi
        call open_item
        jmp kfm2_LBB0_320
kfm2_LBB0_402:
        mov byte[source_path], 126
        lea rdi, [kfm2_L_str_150]
        jmp kfm2_LBB0_113
kfm2_LBB0_403:
        mov ebx, eax
        xor eax, eax
kfm2_LBB0_404:
        cmp rbx, rax
        je kfm2_LBB0_420
        mov cl, byte[r15 + rax]
        cmp cl, 32
        jb kfm2_LBB0_407
        inc rax
        cmp cl, 34
        jne kfm2_LBB0_404
kfm2_LBB0_407:
        lea rax, [kfm2_L_str_87]
        jmp kfm2_LBB0_306
kfm2_LBB0_408:
        lea rax, [kfm2_L_str_83]
        jmp kfm2_LBB0_387
kfm2_LBB0_409:
        test dil, 4
        je kfm2_LBB0_421
        cmp r13d, 78
        je kfm2_LBB0_413
        cmp r13d, 74
        je kfm2_LBB0_526
        cmp r13d, 30
        jne kfm2_LBB0_527
kfm2_LBB0_413:
        mov rdi, r12
        mov esi, ebx
        jmp kfm2_LBB0_393
kfm2_LBB0_414:
        cmp r13d, r14d
        je kfm2_LBB0_417
        mov rdi, r15
        call marked_count
        test eax, eax
        jne kfm2_LBB0_417
        mov rdi, r15
        mov esi, r14d
        call toggle_item
kfm2_LBB0_417:
        mov rdi, r15
        mov esi, r13d
        call toggle_item
kfm2_LBB0_418:
        mov dword[r15 + 4100], r13d
        and qword[last_click], 0
        and qword[status], 0
        jmp kfm2_LBB0_320
kfm2_LBB0_419:
        mov dword[clicked_pane], ecx
        mov dword[clicked_row], r13d
        mov qword[last_click], rax
        jmp kfm2_LBB0_320
kfm2_LBB0_420:
        lea r14, [source_path]
        mov rdi, r14
        mov esi, 4096
        lea rdx, [kfm2_L_str_88]
        call copy_text
        lea rdi, [source_path+4]
        mov esi, 4092
        mov rdx, r15
        call copy_text
        mov word[rbx + r14 + 4], 34
        lea rdi, [kfm2_L_str_89]
        mov rsi, r14
        call spawn_tool
        jmp kfm2_LBB0_103
kfm2_LBB0_421:
        mov ecx, r13d
        and ecx, 65279
kfm2_LBB0_422:
        cmp r13d, 14
        je kfm2_LBB0_541
        cmp r13d, 15
        je kfm2_LBB0_531
        cmp r13d, 327
        je kfm2_LBB0_542
        cmp r13d, 337
        je kfm2_LBB0_539
        cmp r13d, 329
        je kfm2_LBB0_529
        cmp r13d, 335
        je kfm2_LBB0_532
        cmp r13d, 336
        je kfm2_LBB0_530
        cmp r13d, 328
        jne kfm2_LBB0_533
        mov rdi, r12
        push -1
        pop rsi
        call move_selection
        jmp kfm2_LBB0_103
kfm2_LBB0_431:
        xor ebx, ebx
kfm2_LBB0_432:
        test rbx, rbx
        jne kfm2_LBB0_435
        cmp dword[batch+12], 0
        je kfm2_LBB0_435
        lea rdi, [source_path]
        lea rsi, [ft_source]
        call ft_append
        lea rdi, [dest_path]
        lea rsi, [ft_target]
        call ft_append
        mov r14d, dword[rbp - 48]
        jmp kfm2_LBB0_437
kfm2_LBB0_435:
        test rbx, rbx
        mov r14d, dword[rbp - 48]
        je kfm2_LBB0_437
        xor r13d, r13d
        mov dword[rbp - 56], 0
        xor esi, esi
        jmp kfm2_LBB0_438
kfm2_LBB0_437:
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        mov rsi, qword[rcx + rax]
        mov edx, dword[rcx + rax + 8]
        mov dword[rbp - 56], edx
        mov r13d, dword[rcx + rax + 12]
        xor ebx, ebx
kfm2_LBB0_438:
        mov eax, dword[batch+12]
        mov r15d, r13d
        and r15d, 16
        test rbx, rbx
        jne kfm2_LBB0_454
        test eax, eax
        je kfm2_LBB0_454
        test r15d, r15d
        je kfm2_LBB0_454
        mov eax, dword[batch+4156]
        mov r12d, dword[batch]
        mov ecx, r12d
        xor ecx, 6
        or ecx, eax
        jne kfm2_LBB0_444
        mov r12, rsi
        call cross_volume
        test eax, eax
        je kfm2_LBB0_453
        mov r12d, dword[batch]
        mov eax, dword[batch+4156]
kfm2_LBB0_444:
        xor edi, edi
        cmp r12d, 6
        setne dil
        add edi, 29
        cmp r12d, 5
        push 26
        pop rcx
        cmove edi, ecx
        cmp edi, 30
        lea rbx, [dest_path]
        mov ecx, 0
        cmove rbx, rcx
        mov rcx, qword[batch+4176]
        test eax, eax
        je kfm2_LBB0_446
        push 27
        pop rdi
        xor esi, esi
        xor edx, edx
        jmp kfm2_LBB0_447
kfm2_LBB0_446:
        lea rsi, [source_path]
        mov rdx, rbx
kfm2_LBB0_447:
        call kfm_mutate
        mov ecx, dword[batch+4156]
        test ecx, ecx
        jne kfm2_LBB0_451
        cmp rax, -16
        jne kfm2_LBB0_451
        xor eax, eax
        cmp dword[batch+4160], 0
        sete al
        mov dword[batch+4160], 1
        jmp kfm2_LBB0_450
kfm2_LBB0_451:
        test rax, rax
        jle kfm2_LBB0_468
        dec rax
        cmp dword[batch+4160], 0
        mov qword[batch+4156], 1
        mov qword[batch+4144], rax
        push 1
        pop rbx
        mov eax, ebx
        jne kfm2_LBB0_510
        jmp kfm2_LBB0_497
kfm2_LBB0_453:
        mov eax, dword[batch+12]
        mov rsi, r12
kfm2_LBB0_454:
        test rbx, rbx
        jne kfm2_LBB0_485
        test eax, eax
        je kfm2_LBB0_485
        test r15d, r15d
        jne kfm2_LBB0_485
        cmp rsi, 16385
        jb kfm2_LBB0_485
        mov r12, qword[batch+4168]
        test r12, r12
        setne al
        mov ecx, dword[batch]
        cmp ecx, 5
        sete dl
        or dl, al
        jne kfm2_LBB0_462
        push 1
        pop rax
        cmp ecx, 6
        jne kfm2_LBB0_485
        mov qword[rbp - 48], rsi
        call cross_volume
        test eax, eax
        je kfm2_LBB0_484
        mov r12, qword[batch+4168]
        mov rsi, qword[rbp - 48]
kfm2_LBB0_462:
        mov qword[rbp - 48], r13
        test r12, r12
        je kfm2_LBB0_476
kfm2_LBB0_463:
        mov r15, rsi
        mov r13, rsi
        sub r13, qword[batch+4144]
        mov eax, 16384
        cmp r13, rax
        cmovae r13, rax
        dec r12
        push 5
        pop rdi
        mov rsi, r12
        lea rdx, [read_buffer]
        mov rcx, r13
        xor r8d, r8d
        call native_call
        lea rbx, [kfm2_L_str_178]
        test rax, rax
        jle kfm2_LBB0_504
        mov r12, rax
        lea rbx, [kfm2_L_str_178]
        cmp rax, r13
        ja kfm2_LBB0_504
        mov rcx, qword[batch+4176]
        push 7
        pop rdi
        lea rsi, [read_buffer]
        mov rdx, r12
        call kfm_stream
        lea rbx, [kfm2_L_str_179]
        test rax, rax
        jne kfm2_LBB0_504
        add r12, qword[batch+4144]
        mov qword[batch+4144], r12
        cmp r12, r15
        jae kfm2_LBB0_503
kfm2_LBB0_467:
        xor ebx, ebx
        jmp kfm2_LBB0_504
kfm2_LBB0_468:
        test ecx, ecx
        jne kfm2_LBB0_471
        cmp rax, -6
        jne kfm2_LBB0_471
        cmp r12d, 6
        push 10
        pop rdi
        push 3
        pop rax
        cmove edi, eax
        cmp r12d, 5
        push 4
        pop rax
        cmove edi, eax
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        mov rdx, rbx
        call kfm_mutate
kfm2_LBB0_471:
        lea rcx, [rax + 15]
        cmp rcx, 1
        ja kfm2_LBB0_480
        cmp rax, -14
        mov dword[batch+4152], 1
        lea rbx, [kfm2_L_str_164]
        lea rcx, [kfm2_L_str_163]
        cmove rbx, rcx
kfm2_LBB0_473:
        and dword[batch+4160], 0
        test rax, rax
        je kfm2_LBB0_475
        cmp dword[batch+4152], 0
        je kfm2_LBB0_507
kfm2_LBB0_475:
        and dword[batch+4156], 0
        and qword[batch+4144], 0
        jmp kfm2_LBB0_507
kfm2_LBB0_476:
        mov rax, rsi
        shr rax, 32
        lea rbx, [kfm2_L_str_175]
        jne kfm2_LBB0_504
        mov r15, rsi
        push 4
        pop rdi
        lea rsi, [source_path]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rbx, [kfm2_L_str_176]
        test rax, rax
        js kfm2_LBB0_504
        mov r12, rax
        mov rcx, qword[batch+4176]
        push 6
        pop rdi
        lea rsi, [dest_path]
        push 1
        pop rdx
        call kfm_stream
        test rax, rax
        je kfm2_LBB0_516
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rbx, [kfm2_L_str_177]
        jmp kfm2_LBB0_504
kfm2_LBB0_480:
        lea rbx, [kfm2_L_str_165]
        cmp rax, -12
        je kfm2_LBB0_473
        test rax, rax
        je kfm2_LBB0_514
        cmp rax, -4
        jne kfm2_LBB0_515
        lea rbx, [kfm2_L_str_166]
        jmp kfm2_LBB0_473
kfm2_LBB0_484:
        mov eax, dword[batch+12]
kfm2_LBB0_485:
        test rbx, rbx
        jne kfm2_LBB0_507
        test eax, eax
        je kfm2_LBB0_507
        mov eax, dword[batch]
        push 4
        pop rdi
        cmp eax, 5
        lea rdx, [dest_path]
        je kfm2_LBB0_491
        cmp eax, 6
        jne kfm2_LBB0_490
        push 3
        pop rdi
        jmp kfm2_LBB0_491
kfm2_LBB0_490:
        shr r15d, 1
        or r15d, 2
        mov edi, r15d
kfm2_LBB0_491:
        cmp eax, 7
        mov eax, 0
        cmove rdx, rax
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        call kfm_mutate
        cmp rax, -4
        lea rbx, [kfm2_L_str_168]
        lea rcx, [kfm2_L_str_166]
        cmove rbx, rcx
        test rax, rax
        jne kfm2_LBB0_508
kfm2_LBB0_492:
        mov eax, dword[batch+4128]
        test eax, eax
        je kfm2_LBB0_494
        mov ecx, dword[batch+4140]
        mov dword[batch+4136], ecx
kfm2_LBB0_494:
        mov ecx, dword[batch+8]
        inc ecx
        mov dword[batch+8], ecx
        cmp ecx, dword[batch+4]
        push 1
        pop rbx
        jne kfm2_LBB0_497
        cmp dword[batch+4132], 0
        je kfm2_LBB0_498
        mov dword[dialog], 9
        jmp kfm2_LBB0_509
kfm2_LBB0_497:
        call repaint_due
        jmp kfm2_LBB0_510
kfm2_LBB0_498:
        cmp dword[batch+12], 0
        je kfm2_LBB0_500
        xor edi, edi
        call end_batch
        jmp kfm2_LBB0_509
kfm2_LBB0_500:
        test eax, eax
        je kfm2_LBB0_502
        mov rax, qword[transfer]
        mov eax, dword[rax + 20]
        mov dword[batch+4136], eax
kfm2_LBB0_502:
        mov rax, 4294967296
        mov qword[batch+8], rax
        call clock_ticks
        mov qword[batch+4184], rax
        jmp kfm2_LBB0_509
kfm2_LBB0_503:
        mov rsi, qword[batch+4168]
        dec rsi
        push 5
        pop rdi
        lea rdx, [read_buffer]
        push 1
        pop rcx
        xor r8d, r8d
        call native_call
        lea rbx, [kfm2_L_str_180]
        test rax, rax
        je kfm2_LBB0_517
kfm2_LBB0_504:
        test rbx, rbx
        jne kfm2_LBB0_507
        cmp qword[batch+4168], 0
        je kfm2_LBB0_507
        call repaint_due
kfm2_LBB0_450:
        push 1
        pop rbx
        jmp kfm2_LBB0_510
kfm2_LBB0_507:
        test rbx, rbx
        je kfm2_LBB0_492
kfm2_LBB0_508:
        mov rdi, rbx
        call end_batch
        push 1
        pop rbx
kfm2_LBB0_509:
        mov eax, ebx
kfm2_LBB0_510:
        or r14d, eax
kfm2_LBB0_511:
        cmp dword[info], 0
        je kfm2_LBB0_513
        call advance_info
        or r14d, eax
kfm2_LBB0_513:
        test r14d, r14d
        jne kfm2_LBB0_18
        jmp kfm2_LBB0_19
kfm2_LBB0_514:
        xor ebx, ebx
        jmp kfm2_LBB0_473
kfm2_LBB0_515:
        lea rbx, [kfm2_L_str_167]
        jmp kfm2_LBB0_473
kfm2_LBB0_516:
        inc r12
        mov qword[batch+4168], r12
        mov rsi, r15
        jmp kfm2_LBB0_463
kfm2_LBB0_517:
        mov eax, dword[rbp - 56]
        shl rax, 8
        mov edx, dword[rbp - 48]
        or rdx, rax
        cmp dword[batch], 6
        jne kfm2_LBB0_521
        mov rax, qword[batch+4168]
        dec rax
        mov rcx, qword[batch+4176]
        lea rdi, [source_path]
        mov rsi, rdx
        mov rdx, rax
        call kfm_move_stream
        lea rbx, [kfm2_L_str_166]
        cmp rax, -4
        je kfm2_LBB0_504
        cmp rax, -12
        jne kfm2_LBB0_524
        lea rbx, [kfm2_L_str_181]
        jmp kfm2_LBB0_504
kfm2_LBB0_521:
        mov rcx, qword[batch+4176]
        push 24
        pop rdi
        lea rsi, [source_path]
        call kfm_stream
        test rax, rax
        je kfm2_LBB0_523
        cmp rax, -4
        lea rbx, [kfm2_L_str_183]
        lea rax, [kfm2_L_str_166]
        cmove rbx, rax
        jmp kfm2_LBB0_504
kfm2_LBB0_523:
        xor edi, edi
        call close_stream
        jmp kfm2_LBB0_467
kfm2_LBB0_524:
        lea rbx, [kfm2_L_str_182]
        test rax, rax
        js kfm2_LBB0_504
        and qword[batch+4168], 0
        and qword[batch+4144], 0
        xor ecx, ecx
        test rax, rax
        setne cl
        mov dword[batch+4152], ecx
        lea rcx, [kfm2_L_str_163]
        cmovne rax, rcx
        mov rbx, rax
        jmp kfm2_LBB0_504
kfm2_LBB0_526:
        mov rdi, r12
        jmp kfm2_LBB0_392
kfm2_LBB0_527:
        mov ecx, r13d
        and ecx, 65279
        cmp ecx, 55
        jne kfm2_LBB0_422
        mov rdi, r12
        push 2
        pop rsi
        jmp kfm2_LBB0_393
kfm2_LBB0_529:
        mov eax, dword[client_height]
        add eax, -106
        cmp dword[large_icons], 0
        push 34
        pop rcx
        push 20
        pop rdx
        cmove ecx, edx
        cdq
        idiv ecx
        neg eax
        jmp kfm2_LBB0_540
kfm2_LBB0_530:
        mov rdi, r12
        jmp kfm2_LBB0_538
kfm2_LBB0_531:
        xor eax, 1
        mov dword[active], eax
        jmp kfm2_LBB0_158
kfm2_LBB0_532:
        mov rdi, r12
        mov esi, 32768
        jmp kfm2_LBB0_327
kfm2_LBB0_533:
        cmp ecx, 82
        jne kfm2_LBB0_543
        call current
        test rax, rax
        je kfm2_LBB0_537
        mov cl, byte[rax + 12]
        test cl, 2
        jne kfm2_LBB0_537
        xor cl, 4
        mov byte[rax + 12], cl
kfm2_LBB0_537:
        mov rdi, r12
        push 1
        pop rbx
kfm2_LBB0_538:
        mov esi, ebx
        jmp kfm2_LBB0_327
kfm2_LBB0_539:
        mov eax, dword[client_height]
        add eax, -106
        cmp dword[large_icons], 0
        push 34
        pop rcx
        push 20
        pop rdx
        cmove ecx, edx
        cdq
        idiv ecx
kfm2_LBB0_540:
        mov rdi, r12
        mov esi, eax
        jmp kfm2_LBB0_327
kfm2_LBB0_541:
        mov rdi, r12
        call go_parent
        jmp kfm2_LBB0_158
kfm2_LBB0_542:
        mov rdi, r12
        mov esi, -32768
        jmp kfm2_LBB0_327
kfm2_LBB0_543:
        cmp r13d, 28
        je kfm2_LBB0_547
        cmp r13d, 59
        je kfm2_LBB0_548
        cmp r13d, 62
        je kfm2_LBB0_549
        cmp r13d, 61
        jne kfm2_LBB0_550
kfm2_LBB0_547:
        xor edi, edi
        call open_item
        jmp kfm2_LBB0_103
kfm2_LBB0_548:
        mov dword[dialog], 1
        jmp kfm2_LBB0_103
kfm2_LBB0_549:
        push 1
        pop rbx
        mov edi, ebx
        call open_item
        jmp kfm2_LBB0_158
kfm2_LBB0_550:
        cmp r13d, 63
        jne kfm2_LBB0_552
        push 5
        jmp kfm2_LBB0_563
kfm2_LBB0_552:
        cmp r13d, 64
        jne kfm2_LBB0_554
        push 6
        jmp kfm2_LBB0_563
kfm2_LBB0_554:
        cmp r13d, 65
        je kfm2_LBB0_562
        cmp r13d, 66
        je kfm2_LBB0_561
        cmp r13d, 67
        je kfm2_LBB0_565
        cmp r13d, 339
        je kfm2_LBB0_561
        cmp r13d, 1
        push 1
        pop rbx
        je kfm2_LBB0_567
        mov r14d, ebx
        cmp r13d, 88
        jne kfm2_LBB0_159
        jmp kfm2_LBB0_567
kfm2_LBB0_560:
        cmp r15d, 3
        lea rsi, [kfm2_L_str_144]
        lea rax, [kfm2_L_str_143]
        cmove rsi, rax
        lea rdi, [ft_message]
        call ft_append
        mov esi, dword[r13 + 16]
        mov rdi, rax
        call ft_number
        cmp dword[r13 + 16], 1
        lea rsi, [kfm2_L_str_146]
        lea rcx, [kfm2_L_str_145]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        and qword[status], 0
        mov byte[batch+32], 0
        mov rax, 4294967297
        mov qword[batch+4128], rax
        mov eax, dword[r13 + 16]
        mov dword[batch+4], eax
        mov eax, dword[r13 + 20]
        mov dword[batch+4136], eax
        and qword[batch+8], 0
        xor eax, eax
        cmp dword[r13 + 4], 3
        sete al
        add eax, 5
        mov dword[batch], eax
        and dword[batch+4160], 0
        and dword[batch+4152], 0
        mov rax, qword[r13 + 8]
        mov qword[batch+4176], rax
        call clock_ticks
        mov qword[batch+4184], rax
        mov dword[dialog], 14
        jmp kfm2_LBB0_158
kfm2_LBB0_561:
        push 7
        jmp kfm2_LBB0_563
kfm2_LBB0_562:
        push 3
kfm2_LBB0_563:
        pop rdi
        call begin_action
        jmp kfm2_LBB0_103
kfm2_LBB0_565:
        push 1
        pop rbx
        mov r14d, ebx
        test dil, 15
        jne kfm2_LBB0_159
        push 4
        pop rdi
        call begin_action
        jmp kfm2_LBB0_158
kfm2_LBB0_567:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB0_568:
        push 1
        pop rax
        jmp kfm2_LBB0_11
read_volumes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        call kfm_media
        mov r15d, eax
        xor r12d, r12d
        push 13
        pop rbx
        push 73
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        push 74
        pop rsi
        push 4
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r14, r14
        cmovle r14, r12
        shl r14, 6
        or r14, r15
        test rax, rax
        cmovle rax, r12
        shl rax, 16
        or rax, r14
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
set_volume:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov dword[rdi + 4112], esi
        call volume_path
        mov dword[rbx + 4116], eax
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp load_pane
apply_settings:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov dword[settings], edi
        and edi, 1
        mov dword[large_icons], edi
        mov r14, qword[panes]
        xor r15d, r15d
kfm2_LBB3_1:
        cmp r15, 1581152
        je kfm2_LBB3_5
        lea rbx, [r14 + r15]
        mov rdi, rbx
        call pane_track
        cmp dword[r14 + r15 + 4104], edx
        jbe kfm2_LBB3_4
        mov dword[r14 + r15 + 4104], edx
kfm2_LBB3_4:
        mov rdi, rbx
        xor esi, esi
        call move_selection
        add r15, 790576
        jmp kfm2_LBB3_1
kfm2_LBB3_5:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
pane_track:
        push rbp
        mov rbp, rsp
        mov eax, dword[client_height]
        add eax, -106
        cmp dword[large_icons], 0
        push 20
        pop rcx
        push 34
        pop rsi
        cmove esi, ecx
        cdq
        idiv esi
        imul esi, eax
        mov r8d, dword[rdi + 4096]
        mov ecx, r8d
        sub ecx, eax
        setle dl
        cmp esi, 11
        setl r9b
        or r9b, dl
        jne kfm2_LBB4_1
        imul eax, esi
        cdq
        idiv r8d
        cmp eax, 10
        push 9
        pop r8
        cmovge r8d, eax
        sub esi, r8d
        mov eax, dword[rdi + 4104]
        imul eax, esi
        cdq
        idiv ecx
        mov rdx, rsi
        shl rdx, 32
        shl rax, 32
        or rcx, rax
        mov esi, r8d
        jmp kfm2_LBB4_3
kfm2_LBB4_1:
        xor edx, edx
        xor ecx, ecx
kfm2_LBB4_3:
        mov eax, esi
        or rax, rdx
        mov rdx, rcx
        pop rbp
        ret
move_selection:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 4096]
        test eax, eax
        je kfm2_LBB5_5
        add esi, dword[rdi + 4100]
        xor edx, edx
        test esi, esi
        cmovg edx, esi
        lea ecx, [rax - 1]
        cmp edx, eax
        cmovb ecx, edx
        mov dword[rdi + 4100], ecx
        mov esi, dword[rdi + 4104]
        cmp ecx, esi
        jae kfm2_LBB5_3
        mov dword[rdi + 4104], ecx
        mov esi, ecx
kfm2_LBB5_3:
        mov eax, dword[client_height]
        add eax, -106
        cmp dword[large_icons], 0
        push 20
        pop rdx
        push 34
        pop r8
        cmove r8d, edx
        cdq
        idiv r8d
        add esi, eax
        cmp ecx, esi
        jb kfm2_LBB5_5
        sub ecx, eax
        inc ecx
        mov dword[rdi + 4104], ecx
kfm2_LBB5_5:
        pop rbp
        ret
volume_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        cmp esi, 5
        ja kfm2_LBB6_2
        lea rdx, [kfm2_L_str]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        add byte[r14], bl
        push 3
        jmp kfm2_LBB6_5
kfm2_LBB6_2:
        cmp ebx, 15
        ja kfm2_LBB6_4
        lea rdx, [kfm2_L_str_1]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        add bl, byte[r14 + 4]
        add bl, -6
        mov byte[r14 + 4], bl
        push 6
        jmp kfm2_LBB6_5
kfm2_LBB6_4:
        lea r15d, [rbx + 1008]
        lea rdx, [kfm2_L_str_2]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        shr r15d, 2
        add byte[r14 + 3], r15b
        and bl, 3
        add byte[r14 + 5], bl
        push 7
kfm2_LBB6_5:
        pop rax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
load_pane:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, rdi
        lea rdx, [rdi + 4128]
        mov eax, dword[name_blocks]
        shl rax, 3
        xor ecx, ecx
        lea rsi, [name_owner]
kfm2_LBB7_1:
        cmp rax, rcx
        je kfm2_LBB7_5
        cmp qword[rcx + rsi], rdx
        jne kfm2_LBB7_4
        and qword[rcx + rsi], 0
kfm2_LBB7_4:
        add rcx, 8
        jmp kfm2_LBB7_1
kfm2_LBB7_5:
        mov qword[rbp - 48], rdx
        and dword[rbx + 4136], 0
        and qword[rbx + 4120], 0
        and dword[rbx + 4104], 0
        and qword[rbx + 4096], 0
        push 4
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 56], rax
        test rax, rax
        js kfm2_LBB7_47
        mov eax, dword[rbx + 4116]
        cmp byte[rbx + rax], 0
        je kfm2_LBB7_8
        mov eax, dword[rbx + 4096]
        lea ecx, [rax + 1]
        mov dword[rbx + 4096], ecx
        imul rax, rax, 24
        mov cl, byte[rbx + rax + 4156]
        and cl, -8
        or cl, 3
        mov byte[rbx + rax + 4156], cl
        mov byte[rbx + rax + 4158], 1
        lea rcx, [kfm2_L_str_3]
        mov qword[rbx + rax + 4160], rcx
kfm2_LBB7_8:
        lea rax, [rbx + 4144]
        mov qword[rbp - 64], rax
        lea r14, [read_buffer]
        push 13
        pop r15
        push 105
        pop r12
        mov qword[rbp - 72], rbx
kfm2_LBB7_9:
        mov r8d, 16384
        mov rdi, r15
        mov rsi, r12
        mov rdx, qword[rbp - 56]
        mov rcx, r14
        call native_call
        test rax, rax
        jle kfm2_LBB7_48
        shr eax, 10
        xor ecx, ecx
        mov qword[rbp - 80], rax
kfm2_LBB7_11:
        cmp eax, ecx
        jbe kfm2_LBB7_45
        cmp dword[rbx + 4096], 32768
        je kfm2_LBB7_13
        mov ecx, ecx
        mov qword[rbp - 88], rcx
        mov rax, rcx
        shl rax, 10
        lea r13, [r14 + rax]
        cmp byte[rax + r14 + 32], 0
        je kfm2_LBB7_16
        add r14, rax
        add r14, 32
        jmp kfm2_LBB7_17
kfm2_LBB7_16:
        lea rsi, [r13 + 16]
        lea r14, [rbp - 101]
        mov rdi, r14
        call alias_name
kfm2_LBB7_17:
        mov rdi, r14
        mov esi, 984
        call ft_length
        cmp eax, 984
        je kfm2_LBB7_13
        mov r15d, eax
        inc r15d
        cmp r15d, dword[rbx + 4136]
        jbe kfm2_LBB7_19
        mov r12d, dword[name_blocks]
        lea rcx, [name_owner]
        xor eax, eax
        mov rdx, qword[rbp - 48]
kfm2_LBB7_21:
        cmp r12, rax
        je kfm2_LBB7_25
        cmp qword[rcx], 0
        je kfm2_LBB7_24
        inc rax
        add rcx, 8
        jmp kfm2_LBB7_21
kfm2_LBB7_19:
        mov rax, qword[rbp - 48]
        mov r12, qword[rax]
        jmp kfm2_LBB7_29
kfm2_LBB7_25:
        cmp r12d, 1024
        je kfm2_LBB7_13
        lea edi, [r12 + 1]
        call resize_names
        test eax, eax
        je kfm2_LBB7_13
        mov rax, r12
        mov rdx, qword[rbp - 48]
        jmp kfm2_LBB7_28
kfm2_LBB7_24:
        mov r12d, eax
kfm2_LBB7_28:
        lea rcx, [name_owner]
        mov qword[rcx + 8*rax], rdx
        shl r12d, 16
        add r12, qword[name_base]
        mov qword[rbx + 4128], r12
        mov dword[rbx + 4136], 65536
kfm2_LBB7_29:
        mov eax, r15d
        xor ecx, ecx
kfm2_LBB7_30:
        cmp rax, rcx
        je kfm2_LBB7_32
        mov dl, byte[r14 + rcx]
        mov byte[r12 + rcx], dl
        inc rcx
        jmp kfm2_LBB7_30
kfm2_LBB7_32:
        add qword[rbx + 4128], rax
        sub dword[rbx + 4136], r15d
        test r12, r12
        je kfm2_LBB7_13
        mov eax, dword[rbx + 4096]
        lea ecx, [rax + 1]
        mov dword[rbx + 4096], ecx
        imul r15, rax, 24
        mov rdx, qword[rbp - 64]
        mov qword[rdx + r15 + 16], r12
        mov rax, qword[r13 + 8]
        mov qword[rdx + r15], rax
        mov al, byte[r13]
        mov byte[rdx + r15 + 13], al
        mov ecx, dword[r13 + 28]
        mov dword[rdx + r15 + 8], ecx
        shr al, 4
        and al, 1
        mov cl, byte[rdx + r15 + 12]
        and cl, -8
        or cl, al
        mov byte[rdx + r15 + 12], cl
        mov r13b, 1
        test al, al
        jne kfm2_LBB7_44
        mov rdi, r12
        call extension
        cmp rax, r12
        je kfm2_LBB7_35
        mov r14, rax
        cmp byte[rax], 0
        je kfm2_LBB7_35
        mov ebx, 191
        push 3
        pop rax
        mov r12d, eax
kfm2_LBB7_38:
        cmp r12d, ebx
        jae kfm2_LBB7_39
        lea r13d, [r12 + rbx]
        shr r13d, 1
        imul rsi, r13, 10
        lea rax, [types]
        add rsi, rax
        mov rdi, r14
        call compare_text
        lea edx, [r13 + 1]
        mov ecx, r13d
        test eax, eax
        js kfm2_LBB7_42
        mov ecx, ebx
        mov r12d, edx
kfm2_LBB7_42:
        mov ebx, ecx
        jne kfm2_LBB7_38
        jmp kfm2_LBB7_43
kfm2_LBB7_35:
        xor r13d, r13d
        jmp kfm2_LBB7_44
kfm2_LBB7_39:
        xor r13d, r13d
kfm2_LBB7_43:
        mov rbx, qword[rbp - 72]
kfm2_LBB7_44:
        add r15, qword[rbp - 64]
        mov byte[r15 + 14], r13b
        mov rcx, qword[rbp - 88]
        inc ecx
        lea r14, [read_buffer]
        push 13
        pop r15
        push 105
        pop r12
        mov rax, qword[rbp - 80]
        jmp kfm2_LBB7_11
kfm2_LBB7_45:
        cmp dword[rbx + 4124], 0
        je kfm2_LBB7_9
        jmp kfm2_LBB7_46
kfm2_LBB7_13:
        mov dword[rbx + 4124], 1
kfm2_LBB7_46:
        push 6
        pop rdi
        mov rsi, qword[rbp - 56]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call trim_names
        mov rdi, rbx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp arrange
kfm2_LBB7_47:
        mov dword[rbx + 4120], 1
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp trim_names
kfm2_LBB7_48:
        setne al
        movzx eax, al
        mov dword[rbx + 4120], eax
        jmp kfm2_LBB7_46
copy_text:
        push rbp
        mov rbp, rsp
        xor eax, eax
kfm2_LBB8_1:
        lea ecx, [rax + 1]
        cmp ecx, esi
        jae kfm2_LBB8_4
        mov cl, byte[rdx + rax]
        test cl, cl
        je kfm2_LBB8_4
        mov byte[rdi + rax], cl
        inc rax
        jmp kfm2_LBB8_1
kfm2_LBB8_4:
        mov byte[rdi + rax], 0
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
kfm2_LBB9_1:
        cmp rax, rcx
        je kfm2_LBB9_4
        inc rcx
        cmp qword[rdx], 0
        lea rdx, [rdx - 8]
        je kfm2_LBB9_1
        mov edi, eax
        sub edi, ecx
        inc edi
kfm2_LBB9_4:
        cmp edi, eax
        jae kfm2_LBB9_5
        pop rbp
        jmp resize_names
kfm2_LBB9_5:
        pop rbp
        ret
arrange:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov r14d, dword[rdi + 4096]
        shr r14d, 1
kfm2_LBB10_1:
        dec r14d
        cmp r14d, -1
        je kfm2_LBB10_2
        mov edx, dword[rbx + 4096]
        mov rdi, rbx
        mov esi, r14d
        call sift_down
        jmp kfm2_LBB10_1
kfm2_LBB10_2:
        mov r14d, dword[rbx + 4096]
        lea r15, [rbx + 4144]
kfm2_LBB10_3:
        cmp r14, 1
        jbe kfm2_LBB10_6
        dec r14
        mov eax, r14d
        imul rax, rax, 24
        mov rcx, qword[r15 + 16]
        mov qword[rbp - 32], rcx
        movups xmm0, dqword[r15]
        movaps dqword[rbp - 48], xmm0
        mov rcx, qword[r15 + rax + 16]
        mov qword[r15 + 16], rcx
        movups xmm0, dqword[r15 + rax]
        movups dqword[r15], xmm0
        mov rcx, qword[rbp - 32]
        mov qword[r15 + rax + 16], rcx
        movaps xmm0, dqword[rbp - 48]
        movups dqword[r15 + rax], xmm0
        mov rdi, rbx
        xor esi, esi
        mov edx, r14d
        call sift_down
        jmp kfm2_LBB10_3
kfm2_LBB10_6:
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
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
        add rdx, 1581152
        xor r14d, r14d
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle kfm2_LBB11_2
        add r15, 1581152
        lea rcx, [rax + 1581152]
        mov qword[name_base], rcx
        mov dword[name_blocks], ebx
        mov qword[client_prefix], r15
        add r15, rax
        mov qword[frame], r15
        push 1
        pop r14
kfm2_LBB11_2:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
alias_name:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 8
        pop rax
kfm2_LBB12_1:
        cmp rcx, 8
        je kfm2_LBB12_4
        mov dl, byte[rsi + rcx]
        cmp dl, 32
        je kfm2_LBB12_3
        mov byte[rdi + rcx], dl
        inc rcx
        jmp kfm2_LBB12_1
kfm2_LBB12_3:
        mov eax, ecx
kfm2_LBB12_4:
        cmp byte[rsi + 8], 32
        je kfm2_LBB12_10
        mov ecx, eax
        lea rdx, [rdi + rcx]
        inc rdx
        mov byte[rdx - 1], 46
        add eax, 4
        xor r8d, r8d
kfm2_LBB12_6:
        cmp r8, 3
        je kfm2_LBB12_10
        mov r9b, byte[rsi + r8 + 8]
        cmp r9b, 32
        je kfm2_LBB12_9
        mov byte[rdx + r8], r9b
        inc r8
        jmp kfm2_LBB12_6
kfm2_LBB12_9:
        lea eax, [rcx + r8]
        inc eax
kfm2_LBB12_10:
        mov eax, eax
        mov byte[rdi + rax], 0
        pop rbp
        ret
ft_length:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
kfm2_LBB13_1:
        cmp rcx, rax
        je kfm2_LBB13_4
        cmp byte[rdi + rax], 0
        je kfm2_LBB13_5
        inc rax
        jmp kfm2_LBB13_1
kfm2_LBB13_4:
        mov eax, ecx
kfm2_LBB13_5:
        pop rbp
        ret
extension:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
kfm2_LBB14_1:
        movzx edx, byte[rax]
        cmp edx, 46
        je kfm2_LBB14_4
        test edx, edx
        je kfm2_LBB14_3
        jmp kfm2_LBB14_5
kfm2_LBB14_4:
        lea rcx, [rax + 1]
kfm2_LBB14_5:
        inc rax
        jmp kfm2_LBB14_1
kfm2_LBB14_3:
        test rcx, rcx
        cmovne rax, rcx
        pop rbp
        ret
compare_text:
        push rbp
        mov rbp, rsp
        xor eax, eax
kfm2_LBB15_1:
        movzx edx, byte[rdi + rax]
        movzx ecx, byte[rsi + rax]
        test edx, edx
        je kfm2_LBB15_2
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
        jne kfm2_LBB15_3
        inc rax
        jmp kfm2_LBB15_1
kfm2_LBB15_2:
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
kfm2_LBB15_3:
        lea esi, [rdx - 65]
        lea eax, [rdx + 32]
        cmp sil, 26
        cmovae eax, edx
        cmp r8b, 26
        cmovb ecx, r9d
        sub eax, ecx
        pop rbp
        ret
sift_down:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15d, esi
        mov qword[rbp - 56], rdi
        lea r14, [rdi + 4144]
        mov dword[rbp - 44], edx
kfm2_LBB16_1:
        lea ebx, [2*r15 + 1]
        cmp ebx, edx
        jae kfm2_LBB16_7
        lea r13d, [r15 + r15]
        add r13d, 2
        mov rax, qword[rbp - 56]
        mov r12d, dword[rax + 4108]
        cmp r13d, edx
        jae kfm2_LBB16_5
        mov eax, ebx
        imul rdi, rax, 24
        add rdi, r14
        mov eax, r13d
        imul rsi, rax, 24
        add rsi, r14
        mov edx, r12d
        call precedes
        test eax, eax
        je kfm2_LBB16_5
        mov ebx, r13d
kfm2_LBB16_5:
        mov eax, r15d
        imul r15, rax, 24
        add r15, r14
        mov eax, ebx
        imul r13, rax, 24
        add r13, r14
        mov rdi, r15
        mov rsi, r13
        mov edx, r12d
        call precedes
        test eax, eax
        mov edx, dword[rbp - 44]
        je kfm2_LBB16_7
        mov rax, qword[r15 + 16]
        mov qword[rbp - 64], rax
        movups xmm0, dqword[r15]
        movaps dqword[rbp - 80], xmm0
        mov rax, qword[r13 + 16]
        mov qword[r15 + 16], rax
        movups xmm0, dqword[r13]
        movups dqword[r15], xmm0
        mov rax, qword[rbp - 64]
        mov qword[r13 + 16], rax
        movaps xmm0, dqword[rbp - 80]
        movups dqword[r13], xmm0
        mov r15d, ebx
        jmp kfm2_LBB16_1
kfm2_LBB16_7:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
precedes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov al, byte[rdi + 12]
        mov esi, eax
        shr sil, 1
        and sil, 1
        mov cl, byte[rbx + 12]
        mov r8d, ecx
        shr r8b, 1
        and r8b, 1
        cmp sil, r8b
        jne kfm2_LBB17_6
        and al, 1
        and cl, 1
        cmp al, cl
        jne kfm2_LBB17_6
        mov eax, edx
        and eax, 3
        test dl, 4
        mov r15, rdi
        cmove r15, rbx
        cmove eax, edx
        cmove rbx, rdi
        cmp eax, 1
        je kfm2_LBB17_11
        cmp eax, 3
        je kfm2_LBB17_9
        cmp eax, 2
        jne kfm2_LBB17_13
        mov rax, qword[r15]
        cmp qword[rbx], rax
        jne kfm2_LBB17_10
        jmp kfm2_LBB17_13
kfm2_LBB17_6:
        seta al
kfm2_LBB17_7:
        movzx eax, al
kfm2_LBB17_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB17_9:
        mov eax, dword[r15 + 8]
        cmp dword[rbx + 8], eax
        je kfm2_LBB17_13
kfm2_LBB17_10:
        setb al
        jmp kfm2_LBB17_7
kfm2_LBB17_11:
        test byte[rbx + 12], 1
        jne kfm2_LBB17_13
        mov rdi, qword[rbx + 16]
        call extension
        mov r14, rax
        mov rdi, qword[r15 + 16]
        call extension
        mov rdi, r14
        mov rsi, rax
        call compare_text
        test eax, eax
        jne kfm2_LBB17_14
kfm2_LBB17_13:
        mov rdi, qword[rbx + 16]
        mov rsi, qword[r15 + 16]
        call compare_text
kfm2_LBB17_14:
        shr eax, 31
        jmp kfm2_LBB17_8
paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 344
        mov edx, dword[client_width]
        mov ecx, dword[client_height]
        mov qword[rbp - 96], 0
        xor edi, edi
        xor esi, esi
        mov r8d, 14538703
        call kfm_box
        xor edi, edi
        call draw_directory
        push 1
        pop rdi
        call draw_directory
        push 13
        pop rdi
        push 120
        pop rsi
        lea rbx, [rbp - 384]
        push 40
        pop rcx
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        cmp rax, 40
        jne kfm2_LBB18_2
        mov eax, dword[rbp - 364]
        mov ecx, eax
        shr ecx, 16
        mov edx, 255
        and ecx, edx
        mov esi, eax
        shr esi, 8
        and esi, edx
        and eax, edx
        imul ecx, ecx
        imul esi, esi
        imul eax, eax
        add eax, esi
        add eax, ecx
        xor ecx, ecx
        cmp eax, 38025
        cmovae rbx, rcx
        mov qword[rbp - 96], rbx
kfm2_LBB18_2:
        push 1
        pop r15
        xor ebx, ebx
        push 14
        pop rax
        mov dword[rbp - 76], eax
kfm2_LBB18_3:
        cmp r15, 11
        je kfm2_LBB18_8
        lea edi, [r15 - 1]
        call function_x
        mov r13d, eax
        lea r14d, [r13 + 1]
        mov eax, dword[client_height]
        mov qword[rbp - 72], rax
        add eax, -19
        mov dword[rbp - 48], eax
        mov edi, r15d
        call function_x
        mov r12d, eax
        sub r12d, r13d
        mov qword[rbp - 64], r15
        lea r15d, [r12 - 2]
        lea rax, [labels]
        mov qword[rbp - 56], rbx
        mov rdi, qword[rbx + rax]
        mov qword[rbp - 88], rdi
        push 32
        pop rsi
        call ft_length
        mov dword[rbp - 44], eax
        mov rax, qword[rbp - 96]
        test rax, rax
        je kfm2_LBB18_6
        mov r8d, dword[rax + 36]
        mov edi, r14d
        mov esi, dword[rbp - 48]
        mov edx, r15d
        push 17
        pop rcx
        mov dword[rbp - 48], r15d
        mov r15, rax
        call kfm_box
        add r13d, 2
        mov rbx, qword[rbp - 72]
        lea esi, [rbx - 18]
        add r12d, -4
        mov r8d, dword[r15 + 12]
        mov edi, r13d
        mov edx, r12d
        push 15
        pop rcx
        call kfm_box
        mov r8d, dword[rbp - 44]
        imul eax, r8d, -6
        add eax, dword[rbp - 48]
        cdq
        push 2
        pop rcx
        idiv ecx
        add r14d, eax
        add ebx, -14
        mov ecx, dword[r15 + 16]
        mov edi, r14d
        mov esi, ebx
        mov edx, r8d
        mov r8, qword[rbp - 88]
        jmp kfm2_LBB18_7
kfm2_LBB18_6:
        cmp qword[rbp - 56], 72
        push 12
        pop rax
        mov ecx, eax
        push 18
        pop rax
        cmove ecx, eax
        mov qword[rbp - 104], rcx
        lea rdi, [rbp - 80]
        mov rsi, qword[rbp - 64]
        call decimal
        mov edi, r14d
        mov esi, dword[rbp - 48]
        mov edx, r15d
        push 17
        pop rcx
        mov r8d, 10329501
        call kfm_box
        lea edi, [r13 + 2]
        mov rbx, qword[rbp - 72]
        lea esi, [rbx - 18]
        lea edx, [r12 - 4]
        push 15
        pop rcx
        mov r8d, 9949588
        call kfm_box
        lea r14d, [r13 + 3]
        lea r15d, [rbx - 17]
        add r12d, -5
        mov edi, r14d
        mov esi, r15d
        mov edx, r12d
        push 14
        pop rcx
        mov r8d, 41216
        call kfm_box
        mov edi, r14d
        mov esi, r15d
        mov r14, qword[rbp - 104]
        mov edx, r14d
        push 14
        pop rcx
        mov r8d, 6316287
        call kfm_box
        mov rax, r14
        add r14d, r13d
        add r14d, 3
        sub r12d, eax
        mov edi, r14d
        mov esi, r15d
        mov edx, r12d
        push 13
        pop rcx
        mov r8d, 43520
        call kfm_box
        imul eax, dword[rbp - 44], -6
        add eax, r12d
        cdq
        push 2
        pop rcx
        idiv ecx
        mov edx, ecx
        mov r12d, eax
        lea eax, [r12 + r14]
        mov dword[rbp - 48], eax
        lea edi, [r13 + 7]
        lea r15d, [rbx - 13]
        mov esi, r15d
        mov ecx, 4473924
        lea r8, [rbp - 80]
        call small
        add r13d, 6
        add ebx, -14
        mov edi, r13d
        mov esi, ebx
        push 2
        pop rdx
        mov ecx, 16777215
        lea r8, [rbp - 80]
        call small
        lea edi, [r12 + r14]
        inc edi
        mov esi, r15d
        mov r15d, dword[rbp - 44]
        mov edx, r15d
        mov ecx, 4473924
        mov r14, qword[rbp - 88]
        mov r8, r14
        call small
        mov edi, dword[rbp - 48]
        mov esi, ebx
        mov edx, r15d
        mov ecx, 16777215
        mov r8, r14
kfm2_LBB18_7:
        call small
        mov r15, qword[rbp - 64]
        mov rbx, qword[rbp - 56]
        add rbx, 8
        inc r15
        jmp kfm2_LBB18_3
kfm2_LBB18_8:
        mov ecx, dword[client_height]
        mov edx, dword[client_width]
        lea eax, [rcx - 2]
        imul eax, edx
        add eax, -3
        mov rbx, rdx
        lea edx, [rdx + 2*rdx]
        xor esi, esi
        push 3
        pop rdi
        mov r8, 33924950251325647
kfm2_LBB18_9:
        cmp esi, 3
        je kfm2_LBB18_14
        mov r9, qword[frame]
        mov r10, rdi
        mov r11d, eax
kfm2_LBB18_11:
        sub r10, 1
        jb kfm2_LBB18_13
        movsxd r11, r11d
        mov qword[r9 + 4*r11 - 4], r8
        add r11d, -3
        jmp kfm2_LBB18_11
kfm2_LBB18_13:
        inc esi
        dec rdi
        sub eax, edx
        jmp kfm2_LBB18_9
kfm2_LBB18_14:
        mov r12d, dword[dialog]
        test r12d, r12d
        je kfm2_LBB18_67
        cmp r12d, 101
        je kfm2_LBB18_23
        mov rax, rbx
        add eax, -576
        cdq
        push 2
        pop rsi
        cmp r12d, 100
        jne kfm2_LBB18_27
        idiv esi
        mov edi, eax
        add ecx, -192
        mov eax, ecx
        cdq
        idiv esi
        mov esi, eax
        mov edx, 576
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        lea rcx, [kfm2_L_str_27]
        push 16
        pop rdi
        push 12
        pop rsi
        mov edx, 11397364
        call dialog_text
        lea r14, [option_labels.rel]
        push 41
        pop r13
        xor r12d, r12d
        push 22
        pop rbx
kfm2_LBB18_18:
        cmp r12, 3
        je kfm2_LBB18_37
        mov eax, dword[choice]
        cmp r12, rax
        jne kfm2_LBB18_21
        mov eax, dword[client_width]
        mov ecx, -576
        add eax, ecx
        cdq
        push 2
        pop rcx
        idiv ecx
        lea edi, [rax + 16]
        mov eax, dword[client_height]
        mov edx, -192
        add eax, edx
        cdq
        idiv ecx
        lea r15d, [r13 - 41]
        lea esi, [rax + r13]
        mov edx, 544
        mov ecx, ebx
        mov r8d, 3561074
        call kfm_box
        jmp kfm2_LBB18_22
kfm2_LBB18_21:
        imul r15d, r12d, 26
kfm2_LBB18_22:
        mov eax, dword[pending]
        bt eax, r12d
        lea rcx, [kfm2_L_str_28]
        lea rax, [kfm2_L_str_29]
        cmovae rcx, rax
        add r15d, 44
        mov edi, ebx
        mov esi, r15d
        mov edx, 16766604
        call dialog_text
        movsxd rcx, dword[r14]
        lea rax, [option_labels.rel]
        add rcx, rax
        push 58
        pop rdi
        mov esi, r15d
        mov edx, 15330802
        call dialog_text
        inc r12
        add r14, 4
        add r13d, 26
        jmp kfm2_LBB18_18
kfm2_LBB18_23:
        shr ebx, 1
        mov ecx, dword[active]
        imul ecx, ebx
        lea eax, [rcx + 118]
        mov dword[rbp - 44], eax
        lea eax, [rbx - 122]
        mov dword[rbp - 72], eax
        mov eax, dword[first_parent]
        add ecx, 124
        mov qword[rbp - 64], rcx
        add ebx, -134
        mov qword[rbp - 56], rbx
        lea rcx, [ends]
        lea r12, [rcx + 4*rax]
        imul ebx, eax, 20
        add ebx, 37
        lea r13, [draw_popup.ancestor]
        mov r14, rax
kfm2_LBB18_24:
        mov ecx, dword[parents]
        cmp r14, rcx
        jae kfm2_LBB18_67
        lea ecx, [rax + 8]
        cmp r14, rcx
        jae kfm2_LBB18_67
        imul eax, eax, -20
        lea r15d, [rbx + rax]
        lea esi, [rbx + rax]
        add esi, -6
        mov eax, dword[choice]
        xor r8d, r8d
        cmp r14, rax
        sete r8b
        mov edi, dword[rbp - 44]
        mov edx, dword[rbp - 72]
        push 20
        pop rcx
        call box_button
        mov esi, dword[r12]
        inc esi
        mov eax, dword[active]
        imul rdx, rax, 790576
        add rdx, qword[panes]
        mov rdi, r13
        call copy_text
        mov rdi, qword[rbp - 64]
        mov esi, r15d
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        mov r8, r13
        call panel_path
        inc r14
        mov eax, dword[first_parent]
        add r12, 4
        add ebx, 20
        jmp kfm2_LBB18_24
kfm2_LBB18_27:
        idiv esi
        mov edi, eax
        add ecx, -192
        mov eax, ecx
        cdq
        idiv esi
        mov esi, eax
        mov edx, 576
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        lea eax, [r12 - 10]
        cmp eax, 4
        jb kfm2_LBB18_38
        lea eax, [r12 - 3]
        cmp eax, 2
        jb kfm2_LBB18_38
        cmp r12d, 14
        je kfm2_LBB18_68
        cmp r12d, 2
        je kfm2_LBB18_71
        cmp r12d, 8
        je kfm2_LBB18_86
        cmp r12d, 9
        je kfm2_LBB18_88
        cmp r12d, 1
        jne kfm2_LBB18_89
        xor r14d, r14d
        lea r15, [help.rel]
        push 16
        pop rbx
kfm2_LBB18_35:
        cmp r14, 32
        je kfm2_LBB18_67
        movsxd rcx, dword[r14 + r15]
        add rcx, r15
        mov edi, ebx
        mov r12d, dword[rbp - 76]
        mov esi, r12d
        mov edx, 15330802
        call dialog_text
        add r14, 4
        add r12d, 20
        mov dword[rbp - 76], r12d
        jmp kfm2_LBB18_35
kfm2_LBB18_37:
        lea rcx, [kfm2_L_str_30]
        push 22
        pop rdi
        mov esi, 139
        mov edx, 11397364
        call dialog_text
        mov eax, -576
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        mov ebx, eax
        lea edi, [rbx + 216]
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ecx
        lea r14d, [rax + 134]
        push 26
        pop r15
        mov esi, r14d
        mov edx, 148
        mov ecx, r15d
        mov r8d, 3561074
        call kfm_box
        add ebx, 382
        mov edi, ebx
        mov esi, r14d
        mov edx, 153
        mov ecx, r15d
        mov r8d, 3561074
        call kfm_box
        lea rcx, [kfm2_L_str_31]
        mov edi, 228
        mov esi, 139
        mov edx, 15330802
        call dialog_text
        lea rcx, [kfm2_L_str_32]
        mov edi, 394
        mov esi, 139
        jmp kfm2_LBB18_65
kfm2_LBB18_38:
        mov ebx, dword[view_start]
        mov r13d, dword[caret]
        cmp ebx, r13d
        jbe kfm2_LBB18_40
        and dword[view_start], 0
        xor ebx, ebx
kfm2_LBB18_40:
        xor r15d, r15d
        mov r14d, ebx
kfm2_LBB18_41:
        cmp r14d, r13d
        jae kfm2_LBB18_44
        mov edi, r14d
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        add r15d, eax
        mov edi, r14d
        call next_char
        mov r14d, eax
        jmp kfm2_LBB18_41
kfm2_LBB18_43:
        mov rdi, rsi
        call name_cells
        sub r15d, eax
        mov edi, ebx
        call next_char
        mov ebx, eax
        mov dword[view_start], eax
kfm2_LBB18_44:
        mov esi, ebx
        lea rax, [prompt]
        add rsi, rax
        cmp r15d, 67
        jae kfm2_LBB18_43
        lea rdi, [rbp - 384]
        push 66
        pop rdx
        call clipped
        cmp r12d, 10
        je kfm2_LBB18_52
        cmp r12d, 11
        je kfm2_LBB18_50
        cmp r12d, 12
        je kfm2_LBB18_51
        cmp r12d, 13
        jne kfm2_LBB18_53
        lea rcx, [kfm2_L_str_74]
        jmp kfm2_LBB18_54
kfm2_LBB18_50:
        lea rcx, [kfm2_L_str_56]
        jmp kfm2_LBB18_54
kfm2_LBB18_51:
        lea rcx, [kfm2_L_str_57]
        jmp kfm2_LBB18_54
kfm2_LBB18_52:
        lea rcx, [kfm2_L_str_75]
        jmp kfm2_LBB18_54
kfm2_LBB18_53:
        cmp r12d, 4
        lea rax, [kfm2_L_str_76]
        lea rcx, [kfm2_L_str_77]
        cmove rcx, rax
kfm2_LBB18_54:
        add r12d, -11
        cmp r12d, 3
        push 20
        pop rax
        push 14
        pop rsi
        cmovb esi, eax
        push 16
        pop rdi
        mov edx, 11397364
        call dialog_text
        mov eax, -576
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        mov qword[rbp - 72], rax
        lea edi, [rax + 16]
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ecx
        add eax, 44
        push 22
        pop rcx
        mov dword[rbp - 88], eax
        mov esi, eax
        mov edx, 540
        mov r8d, 1582386
        call kfm_box
        mov eax, dword[caret]
        mov ecx, dword[anchor]
        cmp eax, ecx
        mov edx, ecx
        cmova edx, eax
        mov dword[rbp - 64], edx
        cmovb ecx, eax
        mov dword[rbp - 44], ecx
        mov r12d, dword[view_start]
        mov qword[rbp - 56], 0
        xor r14d, r14d
        xor ebx, ebx
kfm2_LBB18_55:
        cmp r12d, dword[rbp - 64]
        jae kfm2_LBB18_58
        mov edi, r12d
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        mov r13d, eax
        add r13d, ebx
        cmp r13d, 66
        ja kfm2_LBB18_58
        mov edi, r12d
        call next_char
        mov r12d, eax
        cmp eax, dword[rbp - 44]
        mov rax, qword[rbp - 56]
        cmovbe eax, r13d
        mov qword[rbp - 56], rax
        cmovbe r14d, r13d
        mov ebx, r13d
        jmp kfm2_LBB18_55
kfm2_LBB18_58:
        sub ebx, r14d
        je kfm2_LBB18_60
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 56]
        lea edi, [rax + 8*rcx]
        add edi, 20
        shl ebx, 3
        push 22
        pop rcx
        mov esi, dword[rbp - 88]
        mov edx, ebx
        mov r8d, 3561074
        call kfm_box
kfm2_LBB18_60:
        push 20
        pop rdi
        push 47
        pop rsi
        lea rcx, [rbp - 384]
        mov edx, 15330802
        call dialog_text
        mov eax, dword[anchor]
        cmp eax, dword[caret]
        jne kfm2_LBB18_62
        mov eax, -576
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        lea edi, [rax + 8*r15]
        add edi, 20
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ecx
        lea esi, [rax + 47]
        push 1
        pop rdx
        push 16
        pop rcx
        mov r8d, 11397364
        call kfm_box
kfm2_LBB18_62:
        mov eax, dword[dialog]
        lea ecx, [rax - 11]
        cmp ecx, 2
        ja kfm2_LBB18_64
        xor ecx, ecx
        cmp eax, 13
        setne cl
        xor ecx, dword[active]
        imul rsi, rcx, 790576
        add rsi, qword[panes]
        lea rbx, [rbp - 384]
        push 66
        pop rdx
        mov rdi, rbx
        call clipped
        push 16
        pop rdi
        push 76
        pop rsi
        mov edx, 11320525
        mov rcx, rbx
        call dialog_text
kfm2_LBB18_64:
        mov rax, qword[edit_error]
        test rax, rax
        mov ecx, 11320525
        mov edx, 16766604
        cmove edx, ecx
        lea rcx, [kfm2_L_str_78]
        cmovne rcx, rax
        push 16
        pop rdi
        push 106
        pop rsi
        call dialog_text
        mov eax, -576
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        mov ebx, eax
        lea edi, [rbx + 336]
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ecx
        lea r14d, [rax + 134]
        push 98
        pop rdx
        push 24
        pop r15
        mov esi, r14d
        mov ecx, r15d
        mov r8d, 3561074
        call kfm_box
        add ebx, 446
        push 110
        pop rdx
        mov edi, ebx
        mov esi, r14d
        mov ecx, r15d
        mov r8d, 1582386
        call kfm_box
        lea rcx, [kfm2_L_str_79]
        mov edi, 370
        mov esi, 138
        mov edx, 15330802
        call dialog_text
        lea rcx, [kfm2_L_str_80]
        mov edi, 476
        mov esi, 138
kfm2_LBB18_65:
        mov edx, 15330802
kfm2_LBB18_66:
        call dialog_text
kfm2_LBB18_67:
        mov edi, dword[client_width]
        mov esi, dword[client_height]
        call present
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB18_68:
        cmp dword[batch+12], 0
        je kfm2_LBB18_90
        mov eax, dword[batch]
        cmp eax, 5
        jne kfm2_LBB18_93
        lea rsi, [kfm2_L_str_37]
        jmp kfm2_LBB18_94
kfm2_LBB18_71:
        cmp dword[dialog_pane], 0
        lea rax, [kfm2_L_str_53]
        lea rcx, [kfm2_L_str_52]
        cmove rcx, rax
        push 16
        pop rdi
        push 14
        pop rsi
        mov edx, 11397364
        call dialog_text
        xor r14d, r14d
        push 41
        pop r12
        lea r15, [rbp - 384]
        push 28
        pop r13
        xor eax, eax
kfm2_LBB18_72:
        cmp r14, 53
        ja kfm2_LBB18_84
        cmp r12d, 161
        jge kfm2_LBB18_84
        mov rcx, qword[disk_choices]
        bt rcx, r14
        jae kfm2_LBB18_78
        lea ebx, [rax + 1]
        cmp eax, dword[volume_scroll]
        jb kfm2_LBB18_83
        mov rdi, r15
        cmp r14, 47
        ja kfm2_LBB18_79
        mov esi, r14d
        call volume_path
        jmp kfm2_LBB18_80
kfm2_LBB18_78:
        mov ebx, eax
        jmp kfm2_LBB18_83
kfm2_LBB18_79:
        push 16
        pop rsi
        lea rdx, [kfm2_L_str_54]
        call copy_text
        movzx eax, byte[rbp - 370]
        add eax, r14d
        add al, -48
        mov byte[rbp - 370], al
kfm2_LBB18_80:
        mov eax, dword[volume_choice]
        cmp r14, rax
        jne kfm2_LBB18_82
        mov eax, dword[client_width]
        mov ecx, -576
        add eax, ecx
        cdq
        push 2
        pop rcx
        idiv ecx
        lea edi, [rax + 16]
        mov eax, dword[client_height]
        mov edx, -192
        add eax, edx
        cdq
        idiv ecx
        lea esi, [rax + r12]
        mov edx, 148
        push 22
        pop rcx
        mov r8d, 3561074
        call kfm_box
kfm2_LBB18_82:
        lea esi, [r12 + 3]
        mov edi, r13d
        mov edx, 15330802
        mov rcx, r15
        call dialog_text
        add r12d, 24
kfm2_LBB18_83:
        inc r14
        mov eax, ebx
        jmp kfm2_LBB18_72
kfm2_LBB18_84:
        mov edi, dword[volume_choice]
        call optical_drive
        test eax, eax
        js kfm2_LBB18_67
        lea rcx, [kfm2_L_str_55]
        push 41
        pop rsi
        mov edi, 188
        jmp kfm2_LBB18_100
kfm2_LBB18_86:
        lea rsi, [info_path]
        lea rbx, [rbp - 384]
        push 66
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [kfm2_L_str_68]
        push 16
        pop r14
        push 14
        pop rsi
        mov edi, r14d
        mov edx, 11397364
        call dialog_text
        push 39
        pop rsi
        mov edi, r14d
        mov edx, 15330802
        mov rcx, rbx
        call dialog_text
        lea rcx, [kfm2_L_str_69]
        push 67
        pop r15
        mov edi, r14d
        mov esi, r15d
        mov edx, 11320525
        call dialog_text
        mov rsi, qword[totals+8]
        mov rdi, rbx
        call decimal
        mov edi, 148
        mov esi, r15d
        mov edx, 15330802
        mov rcx, rbx
        call dialog_text
        lea rcx, [kfm2_L_str_70]
        push 89
        pop r15
        mov edi, r14d
        mov esi, r15d
        mov edx, 11320525
        call dialog_text
        mov rsi, qword[totals+16]
        mov rdi, rbx
        call decimal
        mov edi, 148
        mov esi, r15d
        mov edx, 15330802
        mov rcx, rbx
        call dialog_text
        lea rcx, [kfm2_L_str_71]
        push 111
        pop r15
        mov edi, r14d
        mov esi, r15d
        mov edx, 11320525
        call dialog_text
        mov rsi, qword[totals]
        mov rdi, rbx
        call decimal
        mov edi, 148
        mov esi, r15d
        mov edx, 15330802
        mov rcx, rbx
        call dialog_text
        cmp dword[info], 0
        je kfm2_LBB18_91
        lea rcx, [kfm2_L_str_72]
        push 16
        pop rdi
        mov esi, 140
        jmp kfm2_LBB18_100
kfm2_LBB18_88:
        lea rcx, [ft_message]
        push 16
        pop rbx
        push 20
        pop rsi
        mov edi, ebx
        mov edx, 11397364
        call dialog_text
        mov rsi, qword[transfer]
        add rsi, 24
        lea r14, [rbp - 384]
        push 65
        pop r15
        mov rdi, r14
        mov edx, r15d
        call clipped
        push 43
        pop rsi
        mov edi, ebx
        mov edx, 11320525
        mov rcx, r14
        call dialog_text
        mov rax, qword[transfer]
        mov ecx, dword[rax + 20]
        lea rsi, [rax + rcx]
        add rsi, 16
        mov rdi, r14
        mov edx, r15d
        call clipped
        mov edi, ebx
        mov esi, r15d
        mov edx, 15330802
        mov rcx, r14
        call dialog_text
        lea rcx, [kfm2_L_str_50]
        push 89
        pop rsi
        mov edi, ebx
        mov edx, 11320525
        call dialog_text
        mov eax, dword[active]
        imul rsi, rax, 790576
        add rsi, qword[panes]
        mov rdi, r14
        mov edx, r15d
        call clipped
        push 111
        pop rsi
        mov edi, ebx
        mov edx, 15330802
        mov rcx, r14
        call dialog_text
        lea rcx, [kfm2_L_str_51]
        mov edi, ebx
        mov esi, 144
        jmp kfm2_LBB18_100
kfm2_LBB18_89:
        cmp r12d, 6
        lea rax, [kfm2_L_str_57]
        lea rdx, [kfm2_L_str_58]
        cmove rdx, rax
        cmp r12d, 5
        lea rcx, [kfm2_L_str_56]
        cmovne rcx, rdx
        push 16
        pop rbx
        push 20
        pop rsi
        mov edi, ebx
        mov edx, 11397364
        call dialog_text
        lea rcx, [kfm2_L_str_51]
        push 68
        pop rsi
        mov edi, ebx
        jmp kfm2_LBB18_100
kfm2_LBB18_90:
        lea rsi, [kfm2_L_str_36]
        jmp kfm2_LBB18_94
kfm2_LBB18_91:
        cmp dword[totals+24], 0
        je kfm2_LBB18_67
        lea rcx, [kfm2_L_str_73]
        push 16
        pop rdi
        mov esi, 140
        mov edx, 16766604
        jmp kfm2_LBB18_66
kfm2_LBB18_93:
        cmp eax, 6
        lea rax, [kfm2_L_str_38]
        lea rsi, [kfm2_L_str_39]
        cmove rsi, rax
kfm2_LBB18_94:
        lea rbx, [rbp - 384]
        mov rdi, rbx
        call ft_append
        lea rsi, [kfm2_L_str_40]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+8]
        inc esi
        mov rdi, rax
        call ft_number
        lea rsi, [kfm2_L_str_41]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+4]
        mov rdi, rax
        call ft_number
        push 16
        pop r14
        mov edi, r14d
        mov esi, r14d
        mov edx, 11397364
        mov rcx, rbx
        call dialog_text
        call progress_name
        push 66
        pop rdx
        mov rdi, rbx
        mov rsi, rax
        call clipped
        push 46
        pop rsi
        mov edi, r14d
        mov edx, 15330802
        mov rcx, rbx
        call dialog_text
        cmp byte[batch+32], 0
        je kfm2_LBB18_97
        call progress_name
        lea rdi, [batch+32]
        mov rsi, rax
        call compare_text
        test eax, eax
        je kfm2_LBB18_97
        lea rsi, [batch+32]
        push 62
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [kfm2_L_str_42]
        push 16
        pop rdi
        push 64
        pop r14
        mov esi, r14d
        mov edx, 11320525
        call dialog_text
        push 48
        pop rdi
        mov esi, r14d
        mov edx, 15330802
        mov rcx, rbx
        call dialog_text
kfm2_LBB18_97:
        mov eax, -576
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        mov ebx, eax
        add ebx, 16
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ecx
        mov r14d, eax
        lea r15d, [r14 + 82]
        push 15
        pop r12
        mov edi, ebx
        mov esi, r15d
        mov edx, 544
        mov ecx, r12d
        mov r8d, 65280
        call kfm_box
        imul eax, dword[batch+8], 544
        xor edx, edx
        div dword[batch+4]
        cmp dword[batch], 5
        mov ecx, 16742144
        mov edx, 16711680
        cmove edx, ecx
        cmp dword[batch+12], 0
        mov r8d, 6316287
        cmovne r8d, edx
        mov edi, ebx
        mov esi, r15d
        mov edx, eax
        mov ecx, r12d
        call kfm_box
        cmp dword[batch+4160], 0
        je kfm2_LBB18_101
        lea rcx, [kfm2_L_str_43]
        push 16
        pop rdi
        push 126
kfm2_LBB18_99:
        pop rsi
kfm2_LBB18_100:
        mov edx, 11320525
        jmp kfm2_LBB18_66
kfm2_LBB18_101:
        cmp dword[batch+4156], 0
        je kfm2_LBB18_103
        mov rsi, qword[batch+4144]
        lea rbx, [rbp - 384]
        mov rdi, rbx
        call decimal
        push 24
        pop rsi
        mov rdi, rbx
        call ft_length
        mov eax, eax
        lea rdi, [rax + rbp]
        add rdi, -384
        cmp dword[batch], 7
        lea rax, [kfm2_L_str_44]
        lea rsi, [kfm2_L_str_45]
        cmove rsi, rax
        jmp kfm2_LBB18_109
kfm2_LBB18_103:
        cmp qword[batch+4168], 0
        je kfm2_LBB18_106
        cmp dword[batch+4128], 0
        je kfm2_LBB18_107
        mov eax, dword[batch+4136]
        add rax, qword[transfer]
        jmp kfm2_LBB18_108
kfm2_LBB18_106:
        lea rcx, [kfm2_L_str_49]
        push 16
        pop rdi
        push 122
        jmp kfm2_LBB18_99
kfm2_LBB18_107:
        mov eax, dword[active]
        mov rcx, qword[batch+16]
        mov edx, dword[batch+8]
        mov ecx, dword[rcx + 4*rdx]
        imul rcx, rcx, 24
        imul rax, rax, 790576
        add rax, qword[panes]
        add rax, rcx
        add rax, 4144
kfm2_LBB18_108:
        mov r15, qword[rax]
        add r14d, 105
        push 10
        pop r12
        mov edi, ebx
        mov esi, r14d
        mov edx, 544
        mov ecx, r12d
        mov r8d, 1582386
        call kfm_box
        imul rax, qword[batch+4144], 544
        xor edx, edx
        div r15
        cmp dword[batch], 6
        mov ecx, 16711680
        mov r8d, 16742144
        cmove r8d, ecx
        mov edi, ebx
        mov esi, r14d
        mov edx, eax
        mov ecx, r12d
        call kfm_box
        mov esi, dword[batch+4144]
        lea rbx, [rbp - 384]
        mov rdi, rbx
        call ft_number
        lea rsi, [kfm2_L_str_46]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, r15d
        call ft_number
        cmp dword[batch], 6
        lea rcx, [kfm2_L_str_47]
        lea rsi, [kfm2_L_str_48]
        cmove rsi, rcx
        mov rdi, rax
kfm2_LBB18_109:
        call ft_append
        push 16
        pop rdi
        push 126
        pop rsi
        mov edx, 11320525
        mov rcx, rbx
        jmp kfm2_LBB18_66
update_media:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea r14, [rbp - 48]
        and qword[r14], 0
        mov rdi, r14
        call read_volumes
        mov rbx, rax
        mov rax, qword[r14]
        cmp rax, qword[media_generation]
        jne kfm2_LBB19_2
        xor eax, eax
        cmp rbx, qword[volume_mask]
        je kfm2_LBB19_9
kfm2_LBB19_2:
        mov eax, dword[dialog]
        cmp eax, 14
        jne kfm2_LBB19_4
        push 1
        pop rdi
        call close_stream
        lea rax, [kfm2_L_str_81]
        mov qword[status], rax
        mov eax, dword[dialog]
kfm2_LBB19_4:
        cmp eax, 8
        jne kfm2_LBB19_6
        call stop_info
kfm2_LBB19_6:
        mov rax, qword[rbp - 48]
        mov qword[media_generation], rax
        and dword[dialog], 0
        mov qword[volume_mask], rbx
        and qword[last_click], 0
        bsf r12, rbx
        xor r13d, r13d
kfm2_LBB19_7:
        cmp r13, 1581152
        je kfm2_LBB19_8
        mov r14, qword[panes]
        lea r15, [r14 + r13]
        mov cl, byte[r14 + r13 + 4112]
        push 1
        pop rax
        shl rax, cl
        test rbx, rbx
        je kfm2_LBB19_12
        mov esi, r12d
        and rax, rbx
        je kfm2_LBB19_15
kfm2_LBB19_12:
        mov rdi, r15
        call load_pane
        cmp dword[r14 + r13 + 4120], 0
        je kfm2_LBB19_16
        mov eax, dword[r14 + r13 + 4116]
        cmp byte[rax + r15], 0
        je kfm2_LBB19_16
        mov esi, dword[r15 + 4112]
kfm2_LBB19_15:
        mov rdi, r15
        call set_volume
kfm2_LBB19_16:
        add r13, 790576
        jmp kfm2_LBB19_7
kfm2_LBB19_8:
        push 1
        pop rax
kfm2_LBB19_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
scroll_to:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        call pane_track
        cmp r14d, edx
        cmovl edx, r14d
        xor eax, eax
        test edx, edx
        cmovle edx, eax
        mov ecx, edx
        sub ecx, dword[rbx + 4104]
        je kfm2_LBB20_2
        add dword[rbx + 4100], ecx
        mov dword[rbx + 4104], edx
        and qword[last_click], 0
        push 1
        pop rax
kfm2_LBB20_2:
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
kfm2_LCPI21_0:
        db 8 dup 0
        dq 1
advance_info:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rax, qword[panes]
        mov ecx, dword[active]
        imul rcx, rcx, 790576
        lea rbx, [rax + rcx]
        lea r13, [rax + rcx]
        add r13, 4144
        xor r12d, r12d
        lea r15, [source_path]
kfm2_LBB21_1:
        cmp r12d, 16
        je kfm2_LBB21_42
        mov eax, dword[info+12]
        test eax, eax
        je kfm2_LBB21_9
        dec eax
        shl rax, 4
        lea rcx, [info]
        lea r14, [rax + rcx]
        add r14, 24
        mov eax, dword[r14]
        mov byte[rax + r15], 0
        movsxd rdx, dword[r14 + 12]
        test rdx, rdx
        je kfm2_LBB21_13
        dec rdx
        mov r8d, 1024
        push 13
        pop rdi
        push 105
        pop rsi
        lea rcx, [read_buffer]
        call native_call
        cmp rax, 1024
        je kfm2_LBB21_15
        test rax, rax
        jne kfm2_LBB21_7
        cmp dword[r14 + 8], 0
        je kfm2_LBB21_8
kfm2_LBB21_7:
        mov dword[totals+24], 1
kfm2_LBB21_8:
        mov rdi, r14
        call close_info_frame
        jmp kfm2_LBB21_19
kfm2_LBB21_9:
        mov eax, dword[info+8]
        cmp eax, dword[rbx + 4096]
        je kfm2_LBB21_44
        lea ecx, [rax + 1]
        mov dword[info+8], ecx
        imul r14, rax, 24
        mov cl, byte[r13 + r14 + 12]
        test cl, 2
        jne kfm2_LBB21_40
        cmp dword[info+4], 0
        je kfm2_LBB21_20
        test cl, 4
        jne kfm2_LBB21_21
        jmp kfm2_LBB21_40
kfm2_LBB21_13:
        push 4
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm2_LBB21_18
        inc eax
        mov dword[r14 + 12], eax
        mov eax, dword[r14 + 4]
        jmp kfm2_LBB21_17
kfm2_LBB21_15:
        mov eax, dword[r14 + 8]
        test eax, eax
        je kfm2_LBB21_26
        dec eax
kfm2_LBB21_17:
        mov dword[r14 + 8], eax
        jmp kfm2_LBB21_40
kfm2_LBB21_18:
        mov dword[totals+24], 1
kfm2_LBB21_19:
        dec dword[info+12]
kfm2_LBB21_40:
        inc r12d
        jmp kfm2_LBB21_1
kfm2_LBB21_20:
        cmp eax, dword[rbx + 4100]
        jne kfm2_LBB21_40
kfm2_LBB21_21:
        add r14, r13
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm2_LBB21_39
        cmp dword[info+4], 0
        jne kfm2_LBB21_24
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, r15
        call copy_text
        mov eax, dword[rbx + 4096]
        mov dword[info+8], eax
kfm2_LBB21_24:
        test byte[r14 + 12], 1
        jne kfm2_LBB21_29
        movaps xmm0, dqword[kfm2_LCPI21_0]
        movlps xmm0, qword[r14]
        jmp kfm2_LBB21_28
kfm2_LBB21_26:
        inc dword[r14 + 4]
        test byte[read_buffer], 16
        jne kfm2_LBB21_33
        movaps xmm0, dqword[kfm2_LCPI21_0]
        movlps xmm0, qword[read_buffer+8]
kfm2_LBB21_28:
        paddq xmm0, dqword[totals]
        movdqa dqword[totals], xmm0
        jmp kfm2_LBB21_40
kfm2_LBB21_29:
        inc qword[totals+16]
        push -1
        pop rax
        mov edi, eax
kfm2_LBB21_30:
        inc edi
        cmp byte[rdi + r15], 0
        jne kfm2_LBB21_30
kfm2_LBB21_32:
        call push_info
        jmp kfm2_LBB21_40
kfm2_LBB21_33:
        inc qword[totals+16]
        mov eax, dword[r14]
        lea ecx, [rax + 1]
        cmp ecx, 4095
        ja kfm2_LBB21_39
        cmp dword[info+12], 2048
        je kfm2_LBB21_39
        mov dword[rbp - 44], ecx
        mov edi, ecx
        add rdi, r15
        mov r14d, 4095
        mov qword[rbp - 56], rax
        sub r14d, eax
        mov qword[rbp - 64], rdi
        mov esi, r14d
        lea rdx, [read_buffer+32]
        call copy_text
        test eax, eax
        je kfm2_LBB21_37
        mov ecx, eax
        lea rdx, [read_buffer]
        cmp byte[rcx + rdx + 32], 0
        je kfm2_LBB21_41
kfm2_LBB21_37:
        lea rdi, [rbp - 77]
        lea rsi, [read_buffer+16]
        call alias_name
        mov rdi, qword[rbp - 64]
        mov esi, r14d
        lea rdx, [rbp - 77]
        call copy_text
        test eax, eax
        je kfm2_LBB21_39
        mov ecx, eax
        cmp byte[rbp + rcx - 77], 0
        je kfm2_LBB21_41
kfm2_LBB21_39:
        mov dword[totals+24], 1
        jmp kfm2_LBB21_40
kfm2_LBB21_41:
        mov rcx, qword[rbp - 56]
        mov byte[rcx + r15], 47
        add eax, dword[rbp - 44]
        mov edi, eax
        jmp kfm2_LBB21_32
kfm2_LBB21_42:
        call clock_ticks
        mov rcx, rax
        mov rdx, rax
        sub rdx, qword[info+16]
        xor eax, eax
        cmp rdx, 5
        jb kfm2_LBB21_46
        mov qword[info+16], rcx
        jmp kfm2_LBB21_45
kfm2_LBB21_44:
        and dword[info], 0
kfm2_LBB21_45:
        push 1
        pop rax
kfm2_LBB21_46:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm_box:
        push rbp
        mov rbp, rsp
        mov eax, dword[client_width]
        xor r9d, r9d
        test edx, edx
        cmovle edx, r9d
        test ecx, ecx
        cmovle ecx, r9d
        imul esi, eax
        add esi, edi
kfm2_LBB22_1:
        cmp r9d, ecx
        je kfm2_LBB22_6
        mov rdi, qword[frame]
        mov r10d, esi
        mov r11, rdx
kfm2_LBB22_3:
        sub r11, 1
        jb kfm2_LBB22_4
        movsxd r10, r10d
        mov dword[rdi + 4*r10], r8d
        inc r10d
        jmp kfm2_LBB22_3
kfm2_LBB22_4:
        inc r9d
        add esi, eax
        jmp kfm2_LBB22_1
kfm2_LBB22_6:
        pop rbp
        ret
draw_directory:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov r14, qword[panes]
        mov eax, edi
        imul r15, rax, 790576
        lea rax, [r14 + r15]
        mov qword[rbp - 64], rax
        mov r12d, dword[client_width]
        shr r12d, 1
        mov qword[rbp - 104], r12
        mov dword[rbp - 68], edi
        imul r12d, edi
        lea edi, [r12 + 4]
        push 9
        pop rsi
        push 110
        pop rdx
        push 22
        pop rcx
        xor ebx, ebx
        mov qword[rbp - 88], rdi
        xor r8d, r8d
        call box_button
        lea edi, [r12 + 5]
        push 10
        pop rsi
        push 90
        pop rdx
        push 20
        pop rcx
        mov dword[rbp - 128], edi
        mov r8d, 16777215
        call kfm_box
        mov eax, dword[r14 + r15 + 4112]
        cmp eax, 16
        mov ecx, 4590
        mov edx, 6426
        cmovb rdx, rcx
        cmp eax, 6
        mov r14d, 3672
        cmovae r14, rdx
        call kfm2_devices
        add rax, r14
        mov rcx, qword[frame]
        mov edx, dword[client_width]
        imul esi, edx, 12
        mov qword[rbp - 96], r12
        add esi, r12d
        add esi, 9
kfm2_LBB23_1:
        cmp ebx, 17
        je kfm2_LBB23_6
        xor edi, edi
kfm2_LBB23_3:
        cmp rdi, 18
        je kfm2_LBB23_4
        movzx r8d, word[rax]
        movzx r9d, byte[rax + 2]
        shl r9d, 16
        or r9d, r8d
        lea r8d, [rsi + rdi]
        movsxd r8, r8d
        mov dword[rcx + 4*r8], r9d
        inc rdi
        add rax, 3
        jmp kfm2_LBB23_3
kfm2_LBB23_4:
        inc ebx
        add rsi, rdx
        jmp kfm2_LBB23_1
kfm2_LBB23_6:
        mov r13, qword[rbp - 64]
        mov esi, dword[r13 + 4112]
        lea r14, [rbp - 176]
        mov rdi, r14
        call volume_path
        mov r12, qword[rbp - 96]
        lea edi, [r12 + 29]
        push 16
        pop rbx
        push 9
        pop r15
        mov esi, ebx
        mov edx, r15d
        xor ecx, ecx
        mov r8, r14
        call small
        lea edi, [r12 + 101]
        lea r8, [kfm2_L_str_4]
        push 1
        pop rdx
        mov esi, ebx
        xor ecx, ecx
        call small
        lea edi, [r12 + 118]
        mov r14d, dword[client_width]
        shr r14d, 1
        lea edx, [r14 - 122]
        push 22
        pop rcx
        mov esi, r15d
        xor r8d, r8d
        call box_button
        lea edi, [r12 + 119]
        lea edx, [r14 - 143]
        mov eax, dword[rbp - 68]
        cmp eax, dword[active]
        mov r8d, 92572
        mov r15d, 16777215
        cmovne r8d, r15d
        mov eax, 0
        cmovne r15d, eax
        push 10
        pop rsi
        push 20
        pop rcx
        call kfm_box
        lea edi, [r12 + 123]
        add r14d, -150
        mov esi, ebx
        mov edx, r14d
        mov ecx, r15d
        mov r8, r13
        call panel_path
        mov eax, dword[client_width]
        shr eax, 1
        lea edi, [r12 + rax]
        add edi, -17
        mov esi, ebx
        push 1
        pop rdx
        xor ecx, ecx
        lea r8, [kfm2_L_str_4]
        call small
        xor ebx, ebx
        lea eax, [r12 + 8]
        mov dword[rbp - 112], eax
        lea eax, [r12 - 6]
        mov dword[rbp - 52], eax
        xor r12d, r12d
kfm2_LBB23_7:
        cmp rbx, 16
        je kfm2_LBB23_8
        mov edi, r12d
        call field_x
        mov r15d, eax
        lea rdi, [r12 + 1]
        mov qword[rbp - 80], rdi
        call field_x
        mov r14d, eax
        mov edx, eax
        sub edx, r15d
        mov rax, qword[rbp - 64]
        mov r13d, dword[rax + 4108]
        and r13d, 3
        xor r8d, r8d
        cmp r12, r13
        sete r8b
        mov rax, qword[rbp - 88]
        lea edi, [r15 + rax]
        push 34
        pop rsi
        push 20
        pop rcx
        call box_button
        add r15d, dword[rbp - 112]
        mov qword[rbp - 48], rbx
        lea rax, [sorts.rel]
        movsxd r8, dword[rbx + rax]
        add r8, rax
        mov edi, r15d
        push 40
        pop rsi
        push 4
        pop rdx
        xor ecx, ecx
        call small
        cmp r12, r13
        jne kfm2_LBB23_15
        add r14d, dword[rbp - 52]
        mov rax, qword[rbp - 64]
        test byte[rax + 4108], 4
        lea r8, [kfm2_L_str_4]
        lea rax, [kfm2_L_str_5]
        cmove r8, rax
        mov edi, r14d
        push 40
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        call small
kfm2_LBB23_15:
        mov rbx, qword[rbp - 48]
        add rbx, 4
        mov r12, qword[rbp - 80]
        jmp kfm2_LBB23_7
kfm2_LBB23_8:
        mov r8, qword[rbp - 104]
        add r8d, -22
        mov r12d, dword[client_height]
        lea eax, [r12 - 106]
        mov ebx, dword[large_icons]
        test ebx, ebx
        push 34
        pop rcx
        push 20
        pop rdx
        cmove ecx, edx
        cdq
        idiv ecx
        neg edx
        lea ecx, [r12 + rdx]
        add ecx, -106
        push 56
        pop rsi
        mov rdi, qword[rbp - 88]
        mov qword[rbp - 104], r8
        mov edx, r8d
        mov r8d, 16777215
        call kfm_box
        mov rcx, qword[rbp - 64]
        mov r15d, dword[rcx + 4104]
        lea rax, [rcx + 4144]
        mov qword[rbp - 184], rax
        mov rax, qword[rbp - 96]
        lea edx, [rax - 178]
        mov dword[rbp - 124], edx
        lea edx, [rax - 134]
        mov dword[rbp - 120], edx
        lea edx, [rax - 82]
        mov dword[rbp - 116], edx
        add eax, 6
        mov dword[rbp - 132], eax
kfm2_LBB23_9:
        mov eax, dword[rcx + 4096]
        cmp r15, rax
        jae kfm2_LBB23_11
        mov r14d, dword[rcx + 4104]
        lea eax, [r12 - 106]
        test ebx, ebx
        push 34
        pop rdx
        mov r13d, edx
        push 20
        pop rdx
        cmove r13d, edx
        cdq
        idiv r13d
        add eax, r14d
        cmp r15, rax
        jae kfm2_LBB23_11
        imul rax, r15, 24
        add rax, qword[rbp - 184]
        mov qword[rbp - 80], rax
        mov eax, dword[rcx + 4100]
        cmp r15, rax
        jne kfm2_LBB23_17
        mov r8d, 14805486
        mov eax, dword[rbp - 68]
        cmp eax, dword[active]
        jne kfm2_LBB23_18
        mov r12, qword[rbp - 80]
        test byte[r12 + 12], 4
        mov ecx, 16772464
        mov eax, 16777215
        cmove ecx, eax
        mov dword[rbp - 52], ecx
        mov r8d, 92572
        jmp kfm2_LBB23_21
kfm2_LBB23_17:
        test byte[settings], 2
        mov r8d, 16777215
        mov eax, 15988988
        cmovne r8d, eax
        test r15b, 1
        mov eax, 16777215
        cmove r8d, eax
kfm2_LBB23_18:
        mov r12, qword[rbp - 80]
        test byte[r12 + 12], 4
        mov ecx, 13379328
        mov eax, 0
        cmove ecx, eax
        mov dword[rbp - 52], ecx
kfm2_LBB23_21:
        mov qword[rbp - 112], r15
        sub r15d, r14d
        imul r15d, r13d
        lea esi, [r15 + 56]
        mov rdi, qword[rbp - 88]
        mov rdx, qword[rbp - 104]
        mov ecx, r13d
        call kfm_box
        mov al, byte[r12 + 12]
        push 2
        pop r12
        test al, 2
        jne kfm2_LBB23_24
        push 1
        pop r12
        test al, 1
        jne kfm2_LBB23_24
        mov rax, qword[rbp - 80]
        mov al, byte[rax + 14]
        cmp al, -65
        movzx eax, al
        mov ecx, 0
        cmovae eax, ecx
        movzx r12d, al
kfm2_LBB23_24:
        test ebx, ebx
        push 32
        pop rbx
        push 18
        pop rax
        cmove ebx, eax
        je kfm2_LBB23_26
        call kfm2_large_icons
        imul rcx, r12, 10
        lea rdx, [types]
        movzx ecx, byte[rcx + rdx + 9]
        shl ecx, 12
        jmp kfm2_LBB23_27
kfm2_LBB23_26:
        call kfm2_icons
        imul rcx, r12, 10
        lea rdx, [types]
        movzx ecx, byte[rcx + rdx + 8]
        imul rcx, rcx, 1296
kfm2_LBB23_27:
        add rcx, rax
        lea eax, [r13 - 9]
        shr eax, 1
        add eax, r15d
        add eax, 56
        mov dword[rbp - 48], eax
        mov edx, dword[large_icons]
        mov eax, dword[client_width]
        mov esi, ebx
        mov rdi, qword[rbp - 112]
        sub edi, r14d
        imul edi, r13d
        add edi, 57
        imul edi, eax
        add edi, dword[rbp - 132]
        xor r8d, r8d
        mov r12d, dword[rbp - 52]
        mov r13, qword[rbp - 80]
kfm2_LBB23_28:
        cmp r8d, ebx
        je kfm2_LBB23_37
        mov r9, qword[frame]
        mov r10, rsi
        mov r11d, edi
kfm2_LBB23_30:
        sub r10, 1
        jb kfm2_LBB23_31
        mov r14d, dword[rcx]
        test edx, edx
        je kfm2_LBB23_34
        test r14d, r14d
        jns kfm2_LBB23_36
kfm2_LBB23_35:
        and r14d, 16777215
        movsxd r15, r11d
        mov dword[r9 + 4*r15], r14d
kfm2_LBB23_36:
        add rcx, 4
        inc r11d
        jmp kfm2_LBB23_30
kfm2_LBB23_34:
        cmp r14d, 16777214
        jbe kfm2_LBB23_35
        jmp kfm2_LBB23_36
kfm2_LBB23_31:
        inc r8d
        add edi, eax
        jmp kfm2_LBB23_28
kfm2_LBB23_37:
        shr eax, 1
        lea ecx, [rax - 38]
        add eax, -24
        test edx, edx
        push 38
        pop rdx
        mov ebx, edx
        push 24
        pop rdx
        cmove ebx, edx
        cmovne eax, ecx
        add eax, -186
        cdq
        push 6
        pop rcx
        idiv ecx
        mov r14d, eax
        mov rax, qword[rbp - 88]
        lea edi, [rbx + rax]
        mov r8, qword[r13 + 16]
        mov esi, dword[rbp - 48]
        mov edx, r14d
        mov ecx, r12d
        call small
        test byte[settings], 4
        je kfm2_LBB23_39
        add ebx, dword[rbp - 128]
        mov r8, qword[r13 + 16]
        mov edi, ebx
        mov esi, dword[rbp - 48]
        mov edx, r14d
        mov ecx, r12d
        call small
kfm2_LBB23_39:
        mov r14b, byte[r13 + 12]
        test r14b, 2
        jne kfm2_LBB23_50
        mov rbx, qword[r13 + 16]
        mov rdi, rbx
        call extension
        mov edi, dword[client_width]
        shr edi, 1
        add edi, dword[rbp - 124]
        cmp rax, rbx
        lea rcx, [kfm2_L_str_7]
        cmove rax, rcx
        test r14b, 1
        lea rcx, [kfm2_L_str_6]
        cmovne rax, rcx
        mov esi, dword[rbp - 48]
        push 6
        pop rdx
        mov ecx, r12d
        mov r8, rax
        call small
        test byte[r13 + 12], 1
        jne kfm2_LBB23_48
        mov rsi, qword[r13]
        xor ebx, ebx
kfm2_LBB23_42:
        cmp rsi, 100000
        jb kfm2_LBB23_45
        cmp ebx, 5
        ja kfm2_LBB23_45
        shr rsi, 10
        inc rbx
        jmp kfm2_LBB23_42
kfm2_LBB23_45:
        lea rdi, [rbp - 176]
        call decimal
        xor eax, eax
kfm2_LBB23_46:
        mov ecx, eax
        inc eax
        cmp byte[rbp + rcx - 176], 0
        jne kfm2_LBB23_46
        lea rdx, [kfm2_L_str_16]
        mov dl, byte[rbx + rdx]
        mov byte[rbp + rcx - 176], dl
        mov eax, eax
        mov byte[rbp + rax - 176], 0
        mov edi, dword[client_width]
        shr edi, 1
        add edi, dword[rbp - 120]
        mov esi, dword[rbp - 48]
        push 8
        pop rdx
        mov ecx, r12d
        lea r8, [rbp - 176]
        call small
kfm2_LBB23_48:
        mov eax, dword[r13 + 8]
        cmp rax, 65536
        jb kfm2_LBB23_50
        mov esi, eax
        mov ecx, eax
        shr eax, 16
        and al, 31
        movzx eax, al
        mov dl, 10
        div dl
        shr esi, 25
        add rsi, 1980
        shr ecx, 21
        and ecx, 15
        movzx edx, ah
        or al, 48
        mov byte[rbp - 176], al
        or dl, 48
        mov byte[rbp - 175], dl
        mov dil, 46
        mov byte[rbp - 174], dil
        lea eax, [rcx - 10]
        cmp ecx, 10
        setae dl
        movzx eax, al
        cmovb eax, ecx
        or dl, 48
        mov byte[rbp - 173], dl
        or al, 48
        mov byte[rbp - 172], al
        mov byte[rbp - 171], dil
        lea rdi, [rbp - 170]
        call decimal
        mov edi, dword[client_width]
        shr edi, 1
        add edi, dword[rbp - 116]
        mov esi, dword[rbp - 48]
        push 10
        pop rdx
        mov ecx, r12d
        lea r8, [rbp - 176]
        call small
kfm2_LBB23_50:
        mov r15, qword[rbp - 112]
        inc r15
        mov r12d, dword[client_height]
        mov ebx, dword[large_icons]
        mov rcx, qword[rbp - 64]
        jmp kfm2_LBB23_9
kfm2_LBB23_11:
        mov rdi, qword[rbp - 64]
        call pane_track
        mov qword[rbp - 48], rax
        mov r14, rdx
        mov r13, qword[rbp - 104]
        mov r15, qword[rbp - 88]
        lea edi, [r15 + r13]
        lea ecx, [r12 - 106]
        test ebx, ebx
        push 20
        pop rax
        push 34
        pop rsi
        cmove esi, eax
        mov eax, ecx
        cdq
        idiv esi
        sub ecx, edx
        push 56
        pop rsi
        push 14
        pop rdx
        mov r8d, 16053492
        call kfm_box
        lea edi, [r15 + r13]
        inc edi
        mov rsi, r14
        shr rsi, 32
        add esi, 56
        test r14d, r14d
        mov eax, 13421772
        mov r8d, 10329501
        cmove r8d, eax
        push 12
        pop rdx
        mov rcx, qword[rbp - 48]
        call kfm_box
        mov r13, qword[rbp - 64]
        cmp dword[r13 + 4120], 0
        je kfm2_LBB23_51
        lea r8, [kfm2_L_str_8]
        jmp kfm2_LBB23_54
kfm2_LBB23_51:
        cmp dword[r13 + 4124], 0
        je kfm2_LBB23_53
        lea r8, [kfm2_L_str_9]
        jmp kfm2_LBB23_54
kfm2_LBB23_53:
        mov eax, dword[rbp - 68]
        cmp eax, dword[active]
        setne al
        mov r8, qword[status]
        test r8, r8
        sete cl
        or cl, al
        je kfm2_LBB23_54
        mov esi, dword[r13 + 4096]
        lea rbx, [rbp - 176]
        mov rdi, rbx
        call decimal
        mov r15, qword[rbp - 96]
        lea edi, [r15 + 7]
        add r12d, -39
        push 6
        pop r14
        mov esi, r12d
        mov edx, r14d
        xor ecx, ecx
        mov r8, rbx
        call small
        lea edi, [r15 + 50]
        mov esi, dword[client_height]
        add esi, -39
        lea r8, [kfm2_L_str_10]
        push 5
        pop rdx
        xor ecx, ecx
        call small
        mov rdi, r13
        call marked_count
        mov esi, eax
        mov rdi, rbx
        call decimal
        lea edi, [r15 + 98]
        mov esi, dword[client_height]
        add esi, -39
        mov edx, r14d
        xor ecx, ecx
        mov r8, rbx
        call small
        add r15d, 142
        mov esi, dword[client_height]
        add esi, -39
        lea r8, [kfm2_L_str_11]
        push 8
        pop rdx
        mov edi, r15d
        xor ecx, ecx
        jmp kfm2_LBB23_55
kfm2_LBB23_54:
        mov rdi, qword[rbp - 96]
        add edi, 7
        add r12d, -39
        mov eax, dword[client_width]
        shr eax, 1
        add eax, -16
        cdq
        push 6
        pop rcx
        idiv ecx
        mov esi, r12d
        mov edx, eax
        mov ecx, 10485760
kfm2_LBB23_55:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp small
field_x:
        push rbp
        mov rbp, rsp
        mov eax, edi
        test edi, edi
        je kfm2_LBB24_7
        mov ecx, dword[client_width]
        shr ecx, 1
        cmp eax, 2
        je kfm2_LBB24_4
        cmp eax, 1
        jne kfm2_LBB24_5
        add ecx, -184
        jmp kfm2_LBB24_6
kfm2_LBB24_4:
        add ecx, -140
        jmp kfm2_LBB24_6
kfm2_LBB24_5:
        lea edx, [rcx - 22]
        add ecx, -88
        cmp eax, 3
        cmovne ecx, edx
kfm2_LBB24_6:
        mov eax, ecx
kfm2_LBB24_7:
        pop rbp
        ret
box_button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        mov r8d, 10329501
        call kfm_box
        inc r13d
        inc r12d
        add r15d, -2
        add r14d, -2
        test ebx, ebx
        mov eax, 15986665
        mov r8d, 11917805
        cmove r8d, eax
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp kfm_box
small:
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
        js kfm2_LBB26_61
        mov r12d, esi
        lea eax, [r12 + 9]
        cmp eax, dword[client_height]
        jg kfm2_LBB26_61
        mov eax, dword[client_width]
        sub eax, dword[rbp - 44]
        jle kfm2_LBB26_61
        mov ebx, ecx
        mov ecx, edx
        mov r14, r8
        push 6
        pop rsi
        xor edx, edx
        div esi
        cmp ecx, eax
        cmovl eax, ecx
        mov dword[rbp - 48], eax
        call glyphs
        mov rdi, r14
        mov qword[rbp - 80], rax
        mov r15b, 12
        mov qword[rbp - 72], r12
kfm2_LBB26_4:
        movzx r14d, byte[rdi]
        test r14d, r14d
        je kfm2_LBB26_61
        cmp dword[rbp - 48], 0
        jle kfm2_LBB26_61
        mov qword[rbp - 56], rdi
        call name_cells
        cmp eax, 2
        jne kfm2_LBB26_20
        cmp dword[rbp - 48], 1
        mov rcx, qword[rbp - 56]
        je kfm2_LBB26_61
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
        je kfm2_LBB26_22
        mov rsi, rax
        mov eax, dword[client_width]
        mov dword[rbp - 60], eax
        imul r12d, eax
        add r12d, dword[rbp - 44]
        xor edi, edi
        xor r10d, r10d
kfm2_LBB26_10:
        cmp r10d, 9
        je kfm2_LBB26_21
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
kfm2_LBB26_12:
        cmp rcx, rax
        jae kfm2_LBB26_14
        movzx edx, word[rsi + 2*rcx]
        rol dx, 8
        movzx edx, dx
        or r11d, edx
        inc rcx
        jmp kfm2_LBB26_12
kfm2_LBB26_14:
        mov r14, qword[frame]
        xor r13d, r13d
        mov r9d, r12d
kfm2_LBB26_15:
        cmp r13, 192
        je kfm2_LBB26_19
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
        je kfm2_LBB26_18
        mov eax, r9d
        mov dword[r14 + 4*rax], ebx
kfm2_LBB26_18:
        inc r9d
        add r13, 16
        jmp kfm2_LBB26_15
kfm2_LBB26_19:
        add rdi, 16
        add r12d, dword[rbp - 60]
        jmp kfm2_LBB26_10
kfm2_LBB26_20:
        dec dword[rbp - 48]
        mov r10d, dword[rbp - 44]
        mov rdx, qword[rbp - 56]
        jmp kfm2_LBB26_23
kfm2_LBB26_21:
        add dword[rbp - 44], 12
        mov rdi, qword[rbp - 56]
        add rdi, 3
        mov r12, qword[rbp - 72]
        jmp kfm2_LBB26_4
kfm2_LBB26_22:
        mov r10d, dword[rbp - 44]
        add r10d, 6
        mov r14b, byte[r13]
        mov rdx, r13
kfm2_LBB26_23:
        lea rcx, [rdx + 1]
        movzx eax, r14b
        test al, al
        js kfm2_LBB26_25
        mov r13, rcx
        jmp kfm2_LBB26_33
kfm2_LBB26_25:
        add r14b, 62
        cmp r14b, 30
        jae kfm2_LBB26_31
        movzx edi, byte[rcx]
        mov ecx, edi
        and ecx, -64
        cmp ecx, 128
        jne kfm2_LBB26_31
        and eax, 31
        shl eax, 6
        add rdx, 2
        and edi, 63
        or edi, eax
        cmp edi, 1040
        jb kfm2_LBB26_41
        cmp eax, 1087
        ja kfm2_LBB26_41
        mov r13, rdx
        add edi, -912
        jmp kfm2_LBB26_30
kfm2_LBB26_31:
        cmp byte[rdx + 1], -64
        lea rdx, [rdx + 1]
        jl kfm2_LBB26_31
        mov r13, rdx
        push 63
        pop rax
kfm2_LBB26_33:
        mov eax, eax
        lea rax, [rax + 8*rax]
        mov ecx, dword[client_width]
        add rax, qword[rbp - 80]
        mov edx, r12d
        imul edx, ecx
        add edx, r10d
        xor esi, esi
kfm2_LBB26_34:
        cmp rsi, 9
        je kfm2_LBB26_59
        mov rdi, qword[frame]
        xor r8d, r8d
kfm2_LBB26_36:
        cmp r8, 5
        je kfm2_LBB26_40
        movzx r9d, byte[rax + rsi]
        bt r9d, r8d
        jae kfm2_LBB26_39
        lea r9d, [rdx + r8]
        movsxd r9, r9d
        mov dword[rdi + 4*r9], ebx
kfm2_LBB26_39:
        inc r8
        jmp kfm2_LBB26_36
kfm2_LBB26_40:
        inc rsi
        add rdx, rcx
        jmp kfm2_LBB26_34
kfm2_LBB26_41:
        cmp eax, 1088
        jb kfm2_LBB26_44
        cmp edi, 1103
        ja kfm2_LBB26_44
        mov r13, rdx
        add edi, -864
kfm2_LBB26_30:
        mov eax, edi
        jmp kfm2_LBB26_33
kfm2_LBB26_44:
        mov r13, rdx
        cmp edi, 1105
        je kfm2_LBB26_46
        cmp edi, 1025
        jne kfm2_LBB26_47
kfm2_LBB26_46:
        xor eax, eax
        cmp edi, 1025
        sete al
        xor eax, 241
        jmp kfm2_LBB26_33
kfm2_LBB26_47:
        mov r14d, r10d
        call compact_unicode_glyph
        test rax, rax
        je kfm2_LBB26_60
        mov rdx, rax
        mov esi, dword[client_width]
        mov edi, r12d
        imul edi, esi
        mov r10d, r14d
        add edi, r14d
        xor r8d, r8d
        xor r9d, r9d
kfm2_LBB26_49:
        cmp r9d, 9
        je kfm2_LBB26_58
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
        jb kfm2_LBB26_52
        or cl, byte[rdx + r10]
kfm2_LBB26_52:
        movzx eax, cl
        mov r10, qword[frame]
        xor ecx, ecx
kfm2_LBB26_53:
        cmp rcx, 6
        je kfm2_LBB26_57
        mov r11d, eax
        shr r11d, cl
        test r11b, 2
        je kfm2_LBB26_56
        lea r11d, [rdi + rcx]
        mov dword[r10 + 4*r11], ebx
kfm2_LBB26_56:
        inc rcx
        jmp kfm2_LBB26_53
kfm2_LBB26_57:
        or r8d, eax
        add rdi, rsi
        mov r10d, r14d
        jmp kfm2_LBB26_49
kfm2_LBB26_58:
        push 63
        pop rax
        test r8d, r8d
        je kfm2_LBB26_33
kfm2_LBB26_59:
        add r10d, 6
        mov dword[rbp - 44], r10d
        mov rdi, r13
        jmp kfm2_LBB26_4
kfm2_LBB26_60:
        push 63
        pop rax
        mov r10d, r14d
        jmp kfm2_LBB26_33
kfm2_LBB26_61:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
panel_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4152
        mov r12, r8
        mov eax, edx
        mov r8w, 6
        cwd
        idiv r8w
        mov r13d, eax
        cwde
        mov dword[rbp - 44], eax
        test r12, r12
        je kfm2_LBB27_35
        mov r14d, edx
        mov dword[rbp - 48], edi
        mov dword[rbp - 52], esi
        mov dword[rbp - 56], ecx
        mov cl, byte[r12]
        xor r15d, r15d
        xor ebx, ebx
kfm2_LBB27_2:
        mov r10d, r15d
        test cl, cl
        je kfm2_LBB27_6
        add r10, r12
        mov rdi, r10
        call name_cells
kfm2_LBB27_4:
        inc r15d
        mov cl, byte[r12 + r15]
        cmp cl, -64
        jl kfm2_LBB27_4
        add ebx, eax
        jmp kfm2_LBB27_2
kfm2_LBB27_6:
        cmp r15d, 4095
        ja kfm2_LBB27_12
        cmp ebx, dword[rbp - 44]
        ja kfm2_LBB27_12
        mov qword[rbp - 64], 0
        cmp r13w, 10
        jb kfm2_LBB27_9
        test r14w, r14w
        jne kfm2_LBB27_9
        mov r13d, r15d
        mov r14d, r15d
        cmp ebx, dword[rbp - 44]
        jne kfm2_LBB27_26
kfm2_LBB27_12:
        xor eax, eax
        mov ecx, dword[rbp - 44]
        cmp cx, 4
        setae al
        lea eax, [rax + 2*rax]
        mov qword[rbp - 64], rax
        xor r13d, r13d
        cmp ebx, ecx
        push 6
        pop r14
        cmovb r14d, r13d
        cmp cx, 10
        cmovb r14d, r13d
        xor ecx, ecx
        mov qword[rbp - 80], r10
kfm2_LBB27_13:
        mov eax, r13d
        mov qword[rbp - 88], rax
        cmp r13d, r15d
        jae kfm2_LBB27_18
        cmp ecx, r14d
        jae kfm2_LBB27_18
        mov rax, qword[rbp - 88]
        lea rdi, [r12 + rax]
        mov ebx, ecx
        call name_cells
        mov ecx, ebx
        mov r10, qword[rbp - 80]
        add eax, ebx
        cmp eax, r14d
        ja kfm2_LBB27_18
kfm2_LBB27_16:
        inc r13d
        cmp byte[r12 + r13], -64
        jl kfm2_LBB27_16
        mov ecx, eax
        jmp kfm2_LBB27_13
kfm2_LBB27_18:
        add ecx, dword[rbp - 64]
        mov ebx, r15d
kfm2_LBB27_19:
        mov r14d, ebx
        cmp ebx, r13d
        jbe kfm2_LBB27_26
        cmp ecx, dword[rbp - 44]
        jae kfm2_LBB27_26
        mov dword[rbp - 68], ecx
        mov eax, r14d
        dec rax
        mov ebx, r14d
kfm2_LBB27_22:
        dec ebx
        cmp r13d, ebx
        jae kfm2_LBB27_23
        mov edi, eax
        dec rax
        cmp byte[r12 + rdi], -64
        jl kfm2_LBB27_22
        jmp kfm2_LBB27_25
kfm2_LBB27_23:
        mov rdi, qword[rbp - 88]
        mov ebx, r13d
kfm2_LBB27_25:
        add rdi, r12
        call name_cells
        mov ecx, dword[rbp - 68]
        add ecx, eax
        cmp ecx, dword[rbp - 44]
        mov r10, qword[rbp - 80]
        jbe kfm2_LBB27_19
        jmp kfm2_LBB27_26
kfm2_LBB27_9:
        mov r13d, r15d
        mov r14d, r15d
kfm2_LBB27_26:
        mov r11, qword[rbp - 64]
        lea eax, [r11 + r15]
        mov ecx, r13d
        sub ecx, r14d
        add ecx, eax
        cmp ecx, 4096
        jb kfm2_LBB27_27
        mov ecx, dword[rbp - 56]
        mov esi, dword[rbp - 52]
        mov edi, dword[rbp - 48]
kfm2_LBB27_37:
        xor r13d, r13d
        cmp r14d, r15d
        jae kfm2_LBB27_28
        mov edx, eax
        sub edx, r14d
        cmp edx, 4096
        jb kfm2_LBB27_28
kfm2_LBB27_39:
        inc r14d
        cmp byte[r12 + r14], -64
        jl kfm2_LBB27_39
        jmp kfm2_LBB27_37
kfm2_LBB27_27:
        mov ecx, dword[rbp - 56]
        mov esi, dword[rbp - 52]
        mov edi, dword[rbp - 48]
kfm2_LBB27_28:
        mov r9d, r13d
        xor edx, edx
kfm2_LBB27_29:
        cmp r9, rdx
        je kfm2_LBB27_30
        mov r8b, byte[r12 + rdx]
        mov byte[rbp + rdx - 4192], r8b
        inc rdx
        jmp kfm2_LBB27_29
kfm2_LBB27_30:
        mov r9d, r11d
        mov edx, r13d
kfm2_LBB27_31:
        sub r9, 1
        jb kfm2_LBB27_32
        mov r8d, edx
        mov byte[rbp + r8 - 4192], 46
        inc edx
        jmp kfm2_LBB27_31
kfm2_LBB27_32:
        add r11d, r13d
        mov r9d, r14d
kfm2_LBB27_33:
        cmp r9, r10
        jae kfm2_LBB27_34
        mov dl, byte[r12 + r9]
        mov r8d, r11d
        mov byte[rbp + r8 - 4192], dl
        inc r9
        inc r11d
        jmp kfm2_LBB27_33
kfm2_LBB27_34:
        add r13d, eax
        sub r13d, r14d
        mov byte[rbp + r13 - 4192], 0
kfm2_LBB27_35:
        lea r8, [rbp - 4192]
        mov edx, dword[rbp - 44]
        call small
        add rsp, 4152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
decimal:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 10
        pop r8
kfm2_LBB28_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rdi + r9], dl
        cmp rsi, 9
        mov rsi, rax
        ja kfm2_LBB28_1
        mov eax, ecx
        shr eax, 1
        lea edx, [rcx - 1]
        xor esi, esi
kfm2_LBB28_3:
        cmp rax, rsi
        je kfm2_LBB28_4
        mov r8b, byte[rdi + rsi]
        mov r9d, edx
        mov r10b, byte[rdi + r9]
        mov byte[rdi + rsi], r10b
        mov byte[rdi + r9], r8b
        inc rsi
        dec edx
        jmp kfm2_LBB28_3
kfm2_LBB28_4:
        mov eax, ecx
        mov byte[rdi + rax], 0
        pop rbp
        ret
marked_count:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 4096]
        imul rcx, rax, 24
        xor edx, edx
        xor eax, eax
kfm2_LBB29_1:
        cmp rcx, rdx
        je kfm2_LBB29_2
        bt dword[rdi + rdx + 4156], 2
        adc eax, 0
        add rdx, 24
        jmp kfm2_LBB29_1
kfm2_LBB29_2:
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
        ja kfm2_LBB30_3
        cmp byte[rdi + 1], -65
        jg kfm2_LBB30_3
        xor eax, eax
        cmp byte[rdi + 2], -64
        setl al
        inc eax
kfm2_LBB30_3:
        pop rbp
        ret
function_x:
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rax, edi
        xor edx, edx
        lea rsi, [labels]
        push -6
        pop r9
        xor r10d, r10d
        xor ecx, ecx
        xor r8d, r8d
kfm2_LBB31_1:
        cmp r10, 10
        je kfm2_LBB31_5
        mov rbx, qword[rsi + 8*r10]
        mov r11d, r9d
kfm2_LBB31_3:
        add r11d, 6
        cmp byte[rbx], 0
        lea rbx, [rbx + 1]
        jne kfm2_LBB31_3
        add r8d, r11d
        cmp r10, rax
        cmovge r11d, edx
        add ecx, r11d
        inc r10
        jmp kfm2_LBB31_1
kfm2_LBB31_5:
        mov eax, dword[client_width]
        sub eax, r8d
        imul eax, edi
        push 10
        pop rsi
        cdq
        idiv esi
        add eax, ecx
        pop rbx
        pop rbp
        ret
dialog_text:
        push rbp
        mov rbp, rsp
        mov r8d, edx
        mov eax, -576
        add eax, dword[client_width]
        push 2
        pop r9
        cdq
        idiv r9d
        add edi, eax
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv r9d
        add esi, eax
        mov edx, r8d
        pop rbp
        jmp kfm_text
ft_number:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        push 10
        pop r14
        cmp esi, 10
        jb kfm2_LBB33_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call ft_number
        mov rdi, rax
kfm2_LBB33_2:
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
ft_append:
        push rbp
        mov rbp, rsp
        mov rax, rdi
kfm2_LBB34_1:
        mov cl, byte[rsi]
        test cl, cl
        je kfm2_LBB34_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp kfm2_LBB34_1
kfm2_LBB34_3:
        mov byte[rax], 0
        pop rbp
        ret
clipped:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, edx
        mov r15, rsi
        mov rbx, rdi
        xor edi, edi
kfm2_LBB35_2:
        mov r12b, byte[r15]
        mov r13d, edi
        test r12b, r12b
        je kfm2_LBB35_9
        test r14d, r14d
        je kfm2_LBB35_9
        mov qword[rbp - 48], rdi
        mov rdi, r15
        call name_cells
        mov rdi, qword[rbp - 48]
        sub r14d, eax
        jb kfm2_LBB35_9
        mov byte[rbx + r13], r12b
        lea ecx, [rdi + 1]
        xor eax, eax
kfm2_LBB35_6:
        cmp eax, 3
        je kfm2_LBB35_1
        mov dl, byte[r15 + rax + 1]
        cmp dl, -65
        jg kfm2_LBB35_1
        lea rsi, [rcx + rax]
        mov esi, esi
        mov byte[rbx + rsi], dl
        inc rax
        jmp kfm2_LBB35_6
kfm2_LBB35_1:
        add edi, eax
        inc edi
        add r15, rax
        inc r15
        jmp kfm2_LBB35_2
kfm2_LBB35_9:
        mov byte[rbx + r13], 0
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
progress_name:
        cmp dword[batch+4132], 0
        je kfm2_LBB36_2
        lea rax, [kfm2_L_str_59]
        ret
kfm2_LBB36_2:
        cmp dword[batch+4128], 0
        je kfm2_LBB36_5
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        add rax, rcx
        add rax, 16
        ret
kfm2_LBB36_5:
        push rbp
        mov rbp, rsp
        mov rax, qword[batch+16]
        mov ecx, dword[batch+8]
        mov eax, dword[rax + 4*rcx]
        mov ecx, dword[active]
        imul rcx, rcx, 790576
        add rcx, qword[panes]
        imul rax, rax, 24
        mov rax, qword[rax + rcx + 4160]
        pop rbp
        ret
optical_drive:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp edi, 48
        jb kfm2_LBB37_2
        add edi, -48
        mov ebx, edi
        jmp kfm2_LBB37_5
kfm2_LBB37_2:
        push -1
        pop rbx
        cmp edi, 5
        ja kfm2_LBB37_5
        mov edx, edi
        push 12
        pop rdi
        mov esi, 843337046
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 5
        ja kfm2_LBB37_5
        mov ecx, dword[optical_drives]
        bt ecx, eax
        cmovb ebx, eax
kfm2_LBB37_5:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
next_char:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov edx, edi
        lea rcx, [prompt]
        cmp byte[rdx + rcx], 0
        je kfm2_LBB38_2
kfm2_LBB38_1:
        inc eax
        cmp byte[rax + rcx], -64
        jl kfm2_LBB38_1
kfm2_LBB38_2:
        pop rbp
        ret
close_stream:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp dword[batch+4156], 0
        je kfm2_LBB39_2
        push 11
        pop rdi
        push 28
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and dword[batch+4156], 0
        and qword[batch+4144], 0
kfm2_LBB39_2:
        mov rsi, qword[batch+4168]
        test rsi, rsi
        je kfm2_LBB39_6
        test ebx, ebx
        je kfm2_LBB39_5
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, qword[batch+4168]
kfm2_LBB39_5:
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[batch+4168], 0
        and qword[batch+4144], 0
kfm2_LBB39_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
stop_info:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [info]
kfm2_LBB40_1:
        mov eax, dword[info+12]
        test eax, eax
        je kfm2_LBB40_3
        dec eax
        mov dword[info+12], eax
        shl rax, 4
        lea rdi, [rax + rbx]
        add rdi, 24
        call close_info_frame
        jmp kfm2_LBB40_1
kfm2_LBB40_3:
        and dword[info], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
close_info_frame:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        movsxd rsi, dword[rdi + 12]
        test rsi, rsi
        je kfm2_LBB41_2
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm2_LBB41_2:
        and dword[rbx + 12], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
refresh_pane:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 4096], 0
        je kfm2_LBB42_2
        mov edx, dword[rdi + 4100]
        imul rax, rdx, 24
        mov rsi, qword[rdi + rax + 4160]
        pop rbp
        jmp reload_at
kfm2_LBB42_2:
        pop rbp
        jmp load_pane
reload_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov rdx, rsi
        mov r14, rdi
        lea r15, [reload_at.saved]
        mov rdi, r15
        mov esi, 4096
        call copy_text
        mov rdi, r14
        call load_pane
        mov ecx, dword[r14 + 4096]
        xor eax, eax
kfm2_LBB43_1:
        cmp eax, ecx
        je kfm2_LBB43_7
        mov edx, eax
        imul rdx, rdx, 24
        mov rdx, qword[r14 + rdx + 4160]
        xor esi, esi
kfm2_LBB43_3:
        mov r8d, esi
        mov dil, byte[r8 + r15]
        mov r8b, byte[rdx + r8]
        test dil, dil
        je kfm2_LBB43_5
        inc esi
        cmp r8b, dil
        je kfm2_LBB43_3
kfm2_LBB43_5:
        cmp r8b, dil
        je kfm2_LBB43_6
        inc eax
        jmp kfm2_LBB43_1
kfm2_LBB43_6:
        mov ebx, eax
kfm2_LBB43_7:
        mov rdi, r14
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp move_selection
save_settings:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [rbp - 16]
        mov dword[rbx], 843925067
        mov edi, dword[pending]
        mov dword[rbx + 4], edi
        call apply_settings
        lea rdx, [config_path]
        push 11
        pop rdi
        push 8
        pop r8
        xor esi, esi
        mov rcx, rbx
        call native_call
        test rax, rax
        jns kfm2_LBB44_2
        lea rax, [kfm2_L_str_90]
        mov qword[status], rax
kfm2_LBB44_2:
        and dword[dialog], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
choose_parent:
        push rbp
        mov rbp, rsp
        mov eax, dword[active]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        mov eax, dword[choice]
        lea rcx, [ends]
        mov eax, dword[rcx + 4*rax]
        mov byte[rax + rdi], 0
        and dword[dialog], 0
        pop rbp
        jmp load_pane
item_path:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov rdx, qword[rsi + 16]
        lea rdi, [source_path]
        mov rsi, rax
        pop rbp
        jmp child_path
choose_disk:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call refresh_disk_choices
        mov dword[dialog], 2
        mov dword[dialog_pane], ebx
        mov rax, qword[panes]
        mov ecx, ebx
        imul rcx, rcx, 790576
        mov eax, dword[rax + rcx + 4112]
        mov dword[volume_choice], eax
        and dword[volume_scroll], 0
        add rsp, 8
        pop rbx
        pop rbp
        jmp reveal_disk
sort_column:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 4108]
        mov ecx, eax
        and ecx, 3
        xor eax, 4
        cmp ecx, esi
        cmove esi, eax
        pop rbp
        jmp sort_pane
selected_path:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call current
        test rax, rax
        je kfm2_LBB49_7
        mov cl, byte[rax + 12]
        test cl, 2
        jne kfm2_LBB49_7
        test ebx, ebx
        setne dl
        test dl, cl
        jne kfm2_LBB49_7
        mov ecx, dword[active]
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        mov rsi, rax
        call item_path
        test eax, eax
        je kfm2_LBB49_4
        test ebx, ebx
        je kfm2_LBB49_6
        cmp ebx, 3
        lea rax, [kfm2_L_str_153]
        lea rdi, [kfm2_L_str_154]
        cmove rdi, rax
        lea rsi, [source_path]
        add rsp, 8
        pop rbx
        pop rbp
        jmp spawn_tool
kfm2_LBB49_4:
        lea rax, [kfm2_L_str_86]
        mov qword[status], rax
        jmp kfm2_LBB49_7
kfm2_LBB49_6:
        lea rbx, [source_path]
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        mov esi, eax
        mov rdi, rbx
        call text_clip_push
        test rax, rax
        lea rax, [kfm2_L_str_151]
        lea rcx, [kfm2_L_str_152]
        cmovs rcx, rax
        mov qword[status], rcx
kfm2_LBB49_7:
        add rsp, 8
        pop rbx
        pop rbp
        ret
mark_items:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 4096]
        add rdi, 4156
        xor ecx, ecx
kfm2_LBB50_1:
        cmp rcx, rax
        jae kfm2_LBB50_5
        mov dl, byte[rdi]
        test dl, 2
        jne kfm2_LBB50_4
        xor r8d, r8d
        test dl, 4
        sete r8b
        cmp esi, 2
        cmovne r8d, esi
        shl r8b, 2
        and dl, -7
        or dl, r8b
        mov byte[rdi], dl
kfm2_LBB50_4:
        inc rcx
        add rdi, 24
        jmp kfm2_LBB50_1
kfm2_LBB50_5:
        pop rbp
        ret
spawn_tool:
        push rbp
        mov rbp, rsp
        mov rcx, rsi
        mov rdx, rdi
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns kfm2_LBB51_2
        lea rax, [kfm2_L_str_155]
        mov qword[status], rax
kfm2_LBB51_2:
        pop rbp
        ret
set_wallpaper:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        call current
        test rax, rax
        je kfm2_LBB52_7
        test byte[rax + 12], 1
        jne kfm2_LBB52_7
        mov ecx, dword[active]
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        mov rsi, rax
        call item_path
        test eax, eax
        je kfm2_LBB52_3
        mov byte[set_wallpaper.argument], 92
        xor eax, eax
        cmp ebx, 1
        adc al, 115
        mov byte[set_wallpaper.argument+1], al
        mov byte[set_wallpaper.argument+2], 32
        lea rdi, [set_wallpaper.argument+3]
        lea rbx, [source_path]
        mov esi, 4093
        mov rdx, rbx
        call copy_text
        mov eax, eax
        lea r14, [kfm2_L_str_157]
        cmp byte[rax + rbx], 0
        jne kfm2_LBB52_6
        lea rdx, [kfm2_L_str_156]
        lea rcx, [set_wallpaper.argument]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm2_LBB52_6
        jmp kfm2_LBB52_7
kfm2_LBB52_3:
        lea r14, [kfm2_L_str_147]
kfm2_LBB52_6:
        mov qword[status], r14
kfm2_LBB52_7:
        pop rbx
        pop r14
        pop rbp
        ret
function_key:
        push rbp
        mov rbp, rsp
        and qword[status], 0
        lea eax, [rdi - 3]
        cmp eax, 2
        jb kfm2_LBB53_10
        cmp edi, 10
        je kfm2_LBB53_20
        cmp edi, 2
        je kfm2_LBB53_14
        cmp edi, 5
        je kfm2_LBB53_18
        cmp edi, 6
        je kfm2_LBB53_17
        cmp edi, 7
        je kfm2_LBB53_11
        cmp edi, 8
        je kfm2_LBB53_13
        cmp edi, 9
        je kfm2_LBB53_12
        cmp edi, 1
        jne kfm2_LBB53_21
        pop rbp
        jmp show_file_info
kfm2_LBB53_10:
        pop rbp
        jmp selected_path
kfm2_LBB53_11:
        push 3
        jmp kfm2_LBB53_19
kfm2_LBB53_12:
        push 4
        jmp kfm2_LBB53_19
kfm2_LBB53_13:
        push 7
        jmp kfm2_LBB53_19
kfm2_LBB53_14:
        call current
        test rax, rax
        je kfm2_LBB53_21
        test byte[rax + 12], 2
        jne kfm2_LBB53_21
        mov rsi, qword[rax + 16]
        push 10
        pop rdi
        pop rbp
        jmp begin_name
kfm2_LBB53_17:
        push 6
        jmp kfm2_LBB53_19
kfm2_LBB53_18:
        push 5
kfm2_LBB53_19:
        pop rdi
        pop rbp
        jmp begin_action
kfm2_LBB53_20:
        and dword[choice], 0
        mov eax, dword[settings]
        mov dword[pending], eax
        mov dword[dialog], 100
kfm2_LBB53_21:
        pop rbp
        ret
toggle_item:
        push rbp
        mov rbp, rsp
        cmp esi, dword[rdi + 4096]
        jae kfm2_LBB54_3
        mov eax, esi
        imul rax, rax, 24
        mov cl, byte[rdi + rax + 4156]
        test cl, 2
        jne kfm2_LBB54_3
        xor cl, 4
        mov byte[rdi + rax + 4156], cl
kfm2_LBB54_3:
        pop rbp
        ret
move_editor:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, esi
        xor eax, eax
        cmp di, 327
        je kfm2_LBB55_13
        cmp edi, 331
        je kfm2_LBB55_5
        cmp edi, 333
        je kfm2_LBB55_9
        cmp edi, 335
        jne kfm2_LBB55_16
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        jmp kfm2_LBB55_13
kfm2_LBB55_5:
        mov edi, dword[caret]
        test ebx, ebx
        jne kfm2_LBB55_8
        mov eax, dword[anchor]
        cmp eax, edi
        jne kfm2_LBB55_7
kfm2_LBB55_8:
        call prev_char
        jmp kfm2_LBB55_13
kfm2_LBB55_9:
        mov edi, dword[caret]
        test ebx, ebx
        jne kfm2_LBB55_12
        mov eax, dword[anchor]
        cmp eax, edi
        jne kfm2_LBB55_11
kfm2_LBB55_12:
        call next_char
kfm2_LBB55_13:
        mov dword[caret], eax
        test ebx, ebx
        jne kfm2_LBB55_15
        mov dword[anchor], eax
kfm2_LBB55_15:
        and qword[edit_error], 0
        push 1
        pop rax
kfm2_LBB55_16:
        add rsp, 8
        pop rbx
        pop rbp
        ret
kfm2_LBB55_7:
        cmova eax, edi
        jmp kfm2_LBB55_13
kfm2_LBB55_11:
        cmovb eax, edi
        jmp kfm2_LBB55_13
dialog_key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov ebx, edi
        mov r15d, dword[dialog]
        cmp r15d, 14
        jne kfm2_LBB56_3
        cmp ebx, 1
        jne kfm2_LBB56_8
        lea rdi, [kfm2_L_str_96]
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp end_batch
kfm2_LBB56_3:
        cmp ebx, 1
        sete al
        cmp r15d, 1
        sete cl
        or cl, al
        je kfm2_LBB56_5
        cmp r15d, 8
        je kfm2_LBB56_6
        jmp kfm2_LBB56_7
kfm2_LBB56_5:
        mov eax, r15d
        xor eax, 8
        mov ecx, ebx
        xor ecx, 28
        or ecx, eax
        jne kfm2_LBB56_9
kfm2_LBB56_6:
        call stop_info
kfm2_LBB56_7:
        and dword[dialog], 0
kfm2_LBB56_8:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB56_9:
        cmp r15d, 8
        je kfm2_LBB56_8
        cmp r15d, 13
        ja kfm2_LBB56_42
        mov r14d, esi
        mov eax, 15384
        bt eax, r15d
        jae kfm2_LBB56_33
        cmp ebx, 28
        jne kfm2_LBB56_27
kfm2_LBB56_13:
        cmp r15d, 13
        ja kfm2_LBB56_16
        mov eax, 15384
        bt eax, r15d
        jae kfm2_LBB56_16
        lea rdi, [prompt]
        mov esi, 4096
        call ft_name
        test eax, eax
        je kfm2_LBB56_40
kfm2_LBB56_16:
        and dword[dialog], 0
        cmp r15d, 9
        je kfm2_LBB56_43
        cmp r15d, 10
        jne kfm2_LBB56_44
        mov eax, dword[active]
        imul rbx, rax, 790576
        add rbx, qword[panes]
        call current
        test rax, rax
        je kfm2_LBB56_41
        mov r14, rax
        test byte[rax + 12], 2
        jne kfm2_LBB56_41
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm2_LBB56_41
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je kfm2_LBB56_41
        mov rdi, qword[r14 + 16]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je kfm2_LBB56_8
        mov rdi, r14
        call source_matches
        test eax, eax
        je kfm2_LBB56_102
        lea rdi, [dest_path]
        lea rsi, [rbp - 112]
        call ft_stat
        cmp rax, -3
        jne kfm2_LBB56_103
        mov rcx, qword[media_generation]
        lea rsi, [source_path]
        lea rdx, [dest_path]
        push 3
        pop rdi
        call kfm_mutate
        test rax, rax
        je kfm2_LBB56_106
        cmp rax, -4
        lea rax, [kfm2_L_str_98]
        lea r12, [kfm2_L_str_115]
        jmp kfm2_LBB56_104
kfm2_LBB56_27:
        and qword[edit_error], 0
        mov edi, ebx
        xor esi, esi
        call move_editor
        test eax, eax
        jne kfm2_LBB56_8
        cmp bx, 339
        je kfm2_LBB56_30
        cmp ebx, 14
        jne kfm2_LBB56_49
kfm2_LBB56_30:
        mov edi, dword[caret]
        cmp edi, dword[anchor]
        jne kfm2_LBB56_62
        cmp ebx, 14
        jne kfm2_LBB56_60
        call prev_char
        jmp kfm2_LBB56_61
kfm2_LBB56_33:
        cmp r15d, 2
        jne kfm2_LBB56_42
        cmp bx, 328
        je kfm2_LBB56_36
        cmp ebx, 336
        jne kfm2_LBB56_53
kfm2_LBB56_36:
        xor eax, eax
        cmp ebx, 336
        sete al
        lea eax, [rax + rax - 1]
        mov ecx, dword[volume_choice]
        push 55
        pop rdx
        mov r15, qword[disk_choices]
        push 53
        pop rsi
        xor edi, edi
kfm2_LBB56_37:
        dec edx
        je kfm2_LBB56_39
        add ecx, eax
        cmovs ecx, esi
        cmp ecx, 54
        cmovge ecx, edi
        mov dword[volume_choice], ecx
        bt r15, rcx
        jae kfm2_LBB56_37
kfm2_LBB56_39:
        call reveal_disk
        jmp kfm2_LBB56_54
kfm2_LBB56_40:
        and dword[dialog], 0
kfm2_LBB56_41:
        lea rax, [kfm2_L_str_97]
        mov qword[status], rax
        jmp kfm2_LBB56_8
kfm2_LBB56_42:
        cmp ebx, 28
        jne kfm2_LBB56_8
        jmp kfm2_LBB56_13
kfm2_LBB56_43:
        push 9
        pop rdi
        jmp kfm2_LBB56_48
kfm2_LBB56_44:
        lea eax, [r15 - 3]
        cmp eax, 1
        ja kfm2_LBB56_47
        mov eax, dword[active]
        imul rbx, rax, 790576
        add rbx, qword[panes]
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je kfm2_LBB56_77
        xor eax, eax
        cmp r15d, 4
        sete al
        lea edi, [4*rax + 1]
        mov rcx, qword[media_generation]
        lea rsi, [dest_path]
        xor edx, edx
        call kfm_mutate
        jmp kfm2_LBB56_78
kfm2_LBB56_47:
        mov edi, r15d
kfm2_LBB56_48:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp launch_worker
kfm2_LBB56_49:
        lea eax, [r14 - 32]
        cmp eax, 1114080
        setb al
        lea ecx, [r14 - 57344]
        cmp ecx, -2048
        setb cl
        and cl, al
        cmp cl, 1
        jne kfm2_LBB56_8
        cmp r14d, 128
        jae kfm2_LBB56_90
        push 1
        jmp kfm2_LBB56_52
kfm2_LBB56_53:
        mov r15, qword[disk_choices]
kfm2_LBB56_54:
        movzx r12d, bx
        test r15, r15
        je kfm2_LBB56_65
        lea eax, [rbx - 327]
        ror eax, 1
        cmp eax, 5
        ja kfm2_LBB56_65
        push 51
        pop rcx
        bt ecx, eax
        jae kfm2_LBB56_65
        cmp bx, 329
        je kfm2_LBB56_59
        cmp r12d, 327
        jne kfm2_LBB56_63
kfm2_LBB56_59:
        bsf rax, r15
        jmp kfm2_LBB56_64
kfm2_LBB56_60:
        call next_char
kfm2_LBB56_61:
        mov dword[anchor], eax
kfm2_LBB56_62:
        lea rdi, [kfm2_L_str_7]
        xor esi, esi
        xor edx, edx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp replace_text
kfm2_LBB56_63:
        bsr rax, r15
kfm2_LBB56_64:
        mov dword[volume_choice], eax
        call reveal_disk
kfm2_LBB56_65:
        add r14d, -48
        cmp r14d, 5
        ja kfm2_LBB56_68
        mov rax, qword[volume_mask]
        bt rax, r14
        jae kfm2_LBB56_68
        mov dword[volume_choice], r14d
        call reveal_disk
kfm2_LBB56_68:
        cmp ebx, 28
        jne kfm2_LBB56_84
        mov r14d, dword[volume_choice]
        bt r15, r14
        jae kfm2_LBB56_8
        cmp r14d, 48
        jb kfm2_LBB56_76
        mov edi, r14d
        call optical_drive
        mov r15d, eax
        call refresh_disk_choices
        xor r14d, r14d
        lea r13, [kfm2_L_str_109]
kfm2_LBB56_72:
        cmp r14, 6
        je kfm2_LBB56_82
        mov rax, qword[volume_mask]
        bt rax, r14
        jae kfm2_LBB56_75
        mov edi, r14d
        call optical_drive
        cmp eax, r15d
        je kfm2_LBB56_76
kfm2_LBB56_75:
        inc r14
        jmp kfm2_LBB56_72
kfm2_LBB56_76:
        mov eax, dword[dialog_pane]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        mov esi, r14d
        call set_volume
        mov eax, dword[dialog_pane]
        mov dword[active], eax
        xor r13d, r13d
        xor eax, eax
        jmp kfm2_LBB56_83
kfm2_LBB56_77:
        push -1
        pop rax
kfm2_LBB56_78:
        cmp r15d, 4
        jne kfm2_LBB56_80
        test rax, rax
        lea rcx, [kfm2_L_str_100]
        lea rdx, [kfm2_L_str_99]
        cmove rdx, rcx
        cmp rax, -4
        lea rcx, [kfm2_L_str_98]
        cmovne rcx, rdx
        mov qword[status], rcx
        test rax, rax
        jne kfm2_LBB56_8
        jmp kfm2_LBB56_81
kfm2_LBB56_80:
        test rax, rax
        lea rax, [kfm2_L_str_102]
        lea rcx, [kfm2_L_str_101]
        cmove rcx, rax
        mov qword[status], rcx
kfm2_LBB56_81:
        mov rdi, rbx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp load_pane
kfm2_LBB56_82:
        push 2
        pop rax
kfm2_LBB56_83:
        mov qword[status], r13
        mov dword[dialog], eax
kfm2_LBB56_84:
        cmp bx, 339
        je kfm2_LBB56_87
        cmp r12d, 338
        jne kfm2_LBB56_8
        push 2
        jmp kfm2_LBB56_88
kfm2_LBB56_87:
        push 1
kfm2_LBB56_88:
        pop rdi
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp change_tray
kfm2_LBB56_90:
        cmp r14d, 2048
        jae kfm2_LBB56_92
        push 2
kfm2_LBB56_52:
        pop rax
        jmp kfm2_LBB56_93
kfm2_LBB56_92:
        cmp r14d, 65536
        push 4
        pop rax
        sbb eax, 0
kfm2_LBB56_93:
        mov esi, eax
        mov rax, rsi
kfm2_LBB56_94:
        cmp rax, 1
        jbe kfm2_LBB56_96
        mov ecx, r14d
        and cl, 63
        or cl, -128
        mov byte[rbp + rax - 113], cl
        dec rax
        shr r14d, 6
        jmp kfm2_LBB56_94
kfm2_LBB56_96:
        cmp rsi, 1
        je kfm2_LBB56_99
        cmp esi, 2
        jne kfm2_LBB56_100
        mov eax, 192
        jmp kfm2_LBB56_101
kfm2_LBB56_99:
        xor eax, eax
        jmp kfm2_LBB56_101
kfm2_LBB56_100:
        xor eax, eax
        cmp esi, 3
        setne al
        or eax, 14
        shl eax, 4
kfm2_LBB56_101:
        or eax, r14d
        lea rdi, [rbp - 112]
        mov byte[rdi], al
        xor edx, edx
        call replace_text
        jmp kfm2_LBB56_8
kfm2_LBB56_102:
        lea r12, [kfm2_L_str_113]
        jmp kfm2_LBB56_105
kfm2_LBB56_103:
        test rax, rax
        lea rax, [kfm2_L_str_98]
        lea r12, [kfm2_L_str_114]
kfm2_LBB56_104:
        cmove r12, rax
kfm2_LBB56_105:
        mov qword[status], r12
        jmp kfm2_LBB56_8
kfm2_LBB56_106:
        mov rdi, rbx
        call load_pane
        mov eax, dword[active]
        xor rax, 1
        imul r14, rax, 790576
        add r14, qword[panes]
        mov rdi, rbx
        mov rsi, r14
        call compare_text
        test eax, eax
        jne kfm2_LBB56_108
        mov rdi, r14
        call load_pane
kfm2_LBB56_108:
        mov r13d, dword[rbx + 4096]
        lea r15, [rbx + 4160]
        xor r14d, r14d
        lea r12, [kfm2_L_str_116]
kfm2_LBB56_109:
        cmp r13, r14
        je kfm2_LBB56_105
        mov rdi, qword[r15]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je kfm2_LBB56_112
        inc r14
        add r15, 24
        jmp kfm2_LBB56_109
kfm2_LBB56_112:
        mov rdi, rbx
        mov esi, r14d
        call move_selection
        jmp kfm2_LBB56_105
current:
        push rbp
        mov rbp, rsp
        mov rax, qword[panes]
        mov ecx, dword[active]
        imul rcx, rcx, 790576
        cmp dword[rax + rcx + 4096], 0
        je kfm2_LBB57_1
        add rax, rcx
        mov ecx, dword[rax + 4100]
        imul rcx, rcx, 24
        add rax, rcx
        add rax, 4144
        jmp kfm2_LBB57_3
kfm2_LBB57_1:
        xor eax, eax
kfm2_LBB57_3:
        pop rbp
        ret
begin_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov ebx, edi
        mov rdi, rsi
        mov esi, 4096
        call ft_length
        xor ecx, ecx
        cmp eax, 4096
        cmove eax, ecx
        lea rdx, [prompt]
kfm2_LBB58_1:
        cmp rax, rcx
        je kfm2_LBB58_3
        mov sil, byte[r14 + rcx]
        mov byte[rcx + rdx], sil
        inc rcx
        jmp kfm2_LBB58_1
kfm2_LBB58_3:
        mov byte[rax + rdx], 0
        mov dword[caret], eax
        and dword[view_start], 0
        and dword[anchor], 0
        mov byte[single_component], 1
        and qword[edit_error], 0
        mov dword[dialog], ebx
        pop rbx
        pop r14
        pop rbp
        ret
show_file_info:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[active]
        imul rbx, rax, 790576
        add rbx, qword[panes]
        mov rdi, rbx
        call marked_count
        mov dword[info+4], eax
        test eax, eax
        je kfm2_LBB59_1
        xorps xmm0, xmm0
        movaps dqword[totals+16], xmm0
        movaps dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        xor eax, eax
kfm2_LBB59_5:
        mov dword[info+8], eax
        call clock_ticks
        mov qword[info+16], rax
        mov dword[info], 1
        mov dword[dialog], 8
        add rsp, 8
        pop rbx
        pop rbp
        jmp advance_info
kfm2_LBB59_1:
        cmp dword[rbx + 4096], 0
        je kfm2_LBB59_6
        mov eax, dword[rbx + 4100]
        imul rax, rax, 24
        test byte[rbx + rax + 4156], 2
        jne kfm2_LBB59_6
        xorps xmm0, xmm0
        movaps dqword[totals+16], xmm0
        movaps dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        mov eax, dword[rbx + 4100]
        jmp kfm2_LBB59_5
kfm2_LBB59_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
sort_pane:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov dword[rdi + 4108], esi
        cmp dword[rdi + 4096], 0
        je kfm2_LBB60_5
        mov rbx, rdi
        mov eax, dword[rdi + 4100]
        imul rax, rax, 24
        mov r14, qword[rdi + rax + 4160]
        call arrange
        mov eax, dword[rbx + 4096]
        lea rdx, [rbx + 4160]
        xor ecx, ecx
kfm2_LBB60_2:
        cmp rax, rcx
        je kfm2_LBB60_5
        cmp qword[rdx], r14
        je kfm2_LBB60_6
        inc rcx
        add rdx, 24
        jmp kfm2_LBB60_2
kfm2_LBB60_5:
        pop rbx
        pop r14
        pop rbp
        ret
kfm2_LBB60_6:
        mov dword[rbx + 4100], ecx
        mov rdi, rbx
        xor esi, esi
        pop rbx
        pop r14
        pop rbp
        jmp move_selection
go_parent:
        mov eax, dword[rdi + 4116]
        cmp byte[rdi + rax], 0
        je kfm2_LBB61_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        xor r15d, r15d
kfm2_LBB61_2:
        mov ecx, r15d
        inc r15d
        cmp byte[rbx + rcx], 0
        jne kfm2_LBB61_2
        lea edx, [r15 - 1]
        cmp eax, edx
        cmovb edx, eax
kfm2_LBB61_4:
        cmp rcx, rax
        jbe kfm2_LBB61_5
        dec r15d
        cmp byte[rbx + rcx - 1], 47
        lea rcx, [rcx - 1]
        jne kfm2_LBB61_4
        jmp kfm2_LBB61_7
kfm2_LBB61_8:
        ret
kfm2_LBB61_5:
        mov r15d, edx
kfm2_LBB61_7:
        mov edx, r15d
        add rdx, rbx
        lea r14, [source_path]
        mov rdi, r14
        mov esi, 4096
        call copy_text
        cmp dword[rbx + 4116], r15d
        sbb r15d, 0
        mov byte[rbx + r15], 0
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp reload_at
open_item:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        call current
        test rax, rax
        je kfm2_LBB62_11
        mov r14, rax
        test ebx, ebx
        sete cl
        mov al, byte[rax + 12]
        test al, 1
        sete dl
        or dl, cl
        cmp dl, 1
        jne kfm2_LBB62_11
        mov ecx, dword[active]
        imul r15, rcx, 790576
        add r15, qword[panes]
        test al, 2
        jne kfm2_LBB62_12
        mov rdi, r15
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm2_LBB62_4
        test byte[r14 + 12], 1
        jne kfm2_LBB62_13
        test ebx, ebx
        jne kfm2_LBB62_8
        lea rdi, [source_path]
        call kfm_open
        test rax, rax
        jns kfm2_LBB62_11
kfm2_LBB62_8:
        lea rdx, [kfm2_L_str_148]
        lea rcx, [source_path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns kfm2_LBB62_11
        lea rax, [kfm2_L_str_149]
        jmp kfm2_LBB62_10
kfm2_LBB62_12:
        mov rdi, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp go_parent
kfm2_LBB62_4:
        lea rax, [kfm2_L_str_147]
kfm2_LBB62_10:
        mov qword[status], rax
kfm2_LBB62_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB62_13:
        lea rdx, [source_path]
        mov rdi, r15
        mov esi, 4096
        call copy_text
        mov rdi, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp load_pane
begin_action:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        cmp edi, 4
        ja kfm2_LBB63_3
        lea rsi, [kfm2_L_str_7]
        mov edi, ebx
kfm2_LBB63_2:
        pop rbx
        pop r14
        pop rbp
        jmp begin_name
kfm2_LBB63_3:
        call current
        mov r14, rax
        mov eax, dword[active]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        call marked_count
        test eax, eax
        je kfm2_LBB63_5
        mov dword[dialog], ebx
kfm2_LBB63_10:
        pop rbx
        pop r14
        pop rbp
        ret
kfm2_LBB63_5:
        test r14, r14
        je kfm2_LBB63_10
        test byte[r14 + 12], 2
        jne kfm2_LBB63_10
        lea eax, [rbx - 5]
        cmp eax, 1
        ja kfm2_LBB63_9
        xor edi, edi
        cmp ebx, 5
        setne dil
        add edi, 11
        mov rsi, qword[r14 + 16]
        jmp kfm2_LBB63_2
kfm2_LBB63_9:
        mov dword[dialog], 7
        jmp kfm2_LBB63_10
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
        jbe kfm2_LBB64_1
        test r12d, r12d
        setne r10b
        mov r9b, byte[single_component]
        and r10b, r9b
        xor r11d, r11d
        mov r12, 35184372090881
kfm2_LBB64_3:
        cmp rsi, r11
        je kfm2_LBB64_12
        movzx r13d, byte[rbx + r11]
        cmp r13d, 32
        jb kfm2_LBB64_9
        cmp r13b, 127
        je kfm2_LBB64_9
        test r10b, r10b
        je kfm2_LBB64_11
        add r13d, -47
        cmp r13d, 45
        ja kfm2_LBB64_11
        bt r12, r13
        jb kfm2_LBB64_9
kfm2_LBB64_11:
        inc r11
        jmp kfm2_LBB64_3
kfm2_LBB64_1:
        lea rax, [kfm2_L_str_93]
        jmp kfm2_LBB64_10
kfm2_LBB64_9:
        lea rcx, [kfm2_L_str_94]
        lea rax, [kfm2_L_str_95]
        test r9b, 1
        cmovne rax, rcx
        jmp kfm2_LBB64_10
kfm2_LBB64_12:
        lea r9d, [rdx + r15]
        cmp r9d, r8d
        jbe kfm2_LBB64_16
        lea r10d, [rax + 1]
        mov r11d, r8d
        add r15d, eax
        add r15d, edx
        sub r15d, r8d
kfm2_LBB64_14:
        cmp r10, r11
        jbe kfm2_LBB64_17
        mov al, byte[r10 + r14 - 1]
        dec r10
        mov r8d, r15d
        mov byte[r8 + r14], al
        dec r15d
        jmp kfm2_LBB64_14
kfm2_LBB64_16:
        jae kfm2_LBB64_17
        mov r10d, r9d
kfm2_LBB64_23:
        cmp r8d, eax
        ja kfm2_LBB64_17
        mov r11d, r8d
        mov r11b, byte[r11 + r14]
        mov r15d, r10d
        mov byte[r15 + r14], r11b
        inc r8d
        inc r10d
        jmp kfm2_LBB64_23
kfm2_LBB64_17:
        cmp rdi, rcx
        cmovb rcx, rdi
        xor eax, eax
kfm2_LBB64_18:
        cmp rsi, rax
        je kfm2_LBB64_19
        mov dil, byte[rbx + rax]
        lea r8d, [rcx + rax]
        mov byte[r8 + r14], dil
        inc rax
        jmp kfm2_LBB64_18
kfm2_LBB64_19:
        cmp dword[view_start], edx
        jbe kfm2_LBB64_21
        mov dword[view_start], edx
kfm2_LBB64_21:
        mov dword[anchor], r9d
        mov dword[caret], r9d
        xor eax, eax
kfm2_LBB64_10:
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
        je kfm2_LBB65_1
        mov eax, edi
        mov ecx, edi
        dec rcx
        lea rdx, [prompt]
kfm2_LBB65_3:
        test ecx, ecx
        je kfm2_LBB65_1
        mov esi, ecx
        dec rcx
        dec eax
        cmp byte[rsi + rdx], -64
        jl kfm2_LBB65_3
        jmp kfm2_LBB65_5
kfm2_LBB65_1:
        xor eax, eax
kfm2_LBB65_5:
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
        mov qword[batch+24], rdi
        and dword[batch+4160], 0
        push 1
        pop rdi
        call close_stream
        mov ebx, dword[batch+12]
        test ebx, ebx
        je kfm2_LBB66_2
        mov ebx, dword[batch+8]
kfm2_LBB66_2:
        test r14, r14
        setne r12b
        lea rsi, [kfm2_L_str_103]
        cmovne rsi, r14
        lea r15, [batch_message]
        mov rdi, r15
        call ft_append
        lea rsi, [kfm2_L_str_40]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        lea rsi, [kfm2_L_str_41]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+4]
        mov rdi, rax
        call ft_number
        lea rsi, [kfm2_L_str_104]
        mov rdi, rax
        call ft_append
        and dword[dialog], 0
        mov qword[status], r15
        mov eax, dword[batch+4128]
        test eax, eax
        sete cl
        or cl, r12b
        je kfm2_LBB66_3
        test eax, eax
        sete cl
        mov eax, dword[batch+4152]
        mov edx, eax
        or edx, ebx
        setne dl
        or dl, cl
        jne kfm2_LBB66_9
        mov qword[status], r14
        xor eax, eax
        jmp kfm2_LBB66_9
kfm2_LBB66_3:
        cmp dword[batch], 6
        jne kfm2_LBB66_4
        mov rdi, qword[ft_seen]
        call ft_pop_at
        cmp dword[batch], 6
        lea rax, [kfm2_L_str_105]
        lea rsi, [kfm2_L_str_106]
        cmove rsi, rax
        jmp kfm2_LBB66_6
kfm2_LBB66_4:
        lea rsi, [kfm2_L_str_106]
kfm2_LBB66_6:
        lea rdi, [batch_message]
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        cmp ebx, 1
        lea rcx, [kfm2_L_str_107]
        lea rsi, [kfm2_L_str_108]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        mov eax, dword[batch+4152]
kfm2_LBB66_9:
        or ebx, eax
        je kfm2_LBB66_10
        mov rdi, qword[panes]
        call load_pane
        mov edi, 790576
        add rdi, qword[panes]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp load_pane
kfm2_LBB66_10:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
reveal_disk:
        push rbp
        mov rbp, rsp
        mov ecx, dword[volume_choice]
        mov rdx, qword[disk_choices]
        xor esi, esi
        xor eax, eax
kfm2_LBB67_1:
        cmp rcx, rsi
        je kfm2_LBB67_2
        bt rdx, rsi
        adc eax, 0
        inc rsi
        jmp kfm2_LBB67_1
kfm2_LBB67_2:
        mov ecx, dword[volume_scroll]
        cmp eax, ecx
        jb kfm2_LBB67_5
        add ecx, 5
        cmp eax, ecx
        jb kfm2_LBB67_6
        add eax, -4
kfm2_LBB67_5:
        mov dword[volume_scroll], eax
kfm2_LBB67_6:
        pop rbp
        ret
change_tray:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        mov edi, dword[volume_choice]
        call optical_drive
        test eax, eax
        js kfm2_LBB68_5
        mov edx, ebx
        mov ecx, eax
        push 13
        pop rdi
        push 75
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        je kfm2_LBB68_3
        lea rax, [kfm2_L_str_112]
        jmp kfm2_LBB68_4
kfm2_LBB68_3:
        call refresh_disk_choices
        mov dword[dialog], 2
        cmp ebx, 2
        lea rcx, [kfm2_L_str_110]
        lea rax, [kfm2_L_str_111]
        cmove rax, rcx
kfm2_LBB68_4:
        mov qword[status], rax
kfm2_LBB68_5:
        add rsp, 8
        pop rbx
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
        je kfm2_LBB69_1
kfm2_LBB69_11:
        mov eax, ecx
        pop rbx
        pop r14
        pop rbp
        ret
kfm2_LBB69_1:
        cmp byte[rbx], 46
        jne kfm2_LBB69_5
        cmp eax, 1
        je kfm2_LBB69_11
        cmp eax, 2
        jne kfm2_LBB69_5
        cmp byte[rbx + 1], 46
        je kfm2_LBB69_11
kfm2_LBB69_5:
        mov edx, eax
        xor esi, esi
        mov rdi, 35184372090881
kfm2_LBB69_6:
        cmp rdx, rsi
        je kfm2_LBB69_7
        movzx r8d, byte[rbx + rsi]
        xor ecx, ecx
        lea r9d, [r8 - 47]
        cmp r9d, 45
        ja kfm2_LBB69_10
        bt rdi, r9
        jb kfm2_LBB69_11
kfm2_LBB69_10:
        inc rsi
        cmp r8b, 31
        ja kfm2_LBB69_6
        jmp kfm2_LBB69_11
kfm2_LBB69_7:
        mov ecx, eax
        jmp kfm2_LBB69_11
launch_worker:
        cmp qword[worker_pid], 0
        je kfm2_LBB70_3
        lea rax, [kfm2_L_str_117]
        mov qword[status], rax
        ret
kfm2_LBB70_3:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14d, edi
        mov r15, qword[panes]
        mov r12d, dword[active]
        imul rbx, r12, 790576
        add rbx, r15
        cmp edi, 9
        jne kfm2_LBB70_5
        mov r13, qword[ft_seen]
        push 9
        pop r12
        mov r15, rbx
kfm2_LBB70_26:
        call ft_revision
        cmp r13, rax
        jne kfm2_LBB70_27
        mov dword[rbp - 44], r12d
        mov rsi, r13
        lea r13, [rbp - 80]
        mov rdi, r13
        mov qword[rbp - 56], rsi
        call decimal
        mov rax, qword[transfer]
        mov eax, dword[rax + 4]
        cmp eax, 5066582
        lea rcx, [kfm2_L_str_125]
        lea rdx, [kfm2_L_str_126]
        cmove rdx, rcx
        cmp eax, 3
        cmove rdx, rcx
        cmp r14d, 7
        lea rsi, [kfm2_L_str_124]
        cmovne rsi, rdx
        lea rdi, [dest_path]
        call ft_append
        mov rdi, rax
        mov rsi, r13
        call ft_append
        lea rsi, [kfm2_L_str_40]
        mov rdi, rax
        call ft_append
        mov r12, rax
        mov r13, rax
        lea rax, [dest_path]
        sub r13, rax
        mov rdi, r15
        mov esi, 4096
        call ft_length
        mov eax, eax
        add rax, r13
        cmp rax, 4095
        jle kfm2_LBB70_30
        lea rax, [kfm2_L_str_127]
        mov edx, dword[rbp - 44]
        jmp kfm2_LBB70_32
kfm2_LBB70_5:
        lea eax, [r14 - 11]
        mov cl, 1
        mov edx, r14d
        cmp eax, 1
        ja kfm2_LBB70_12
        call current
        test rax, rax
        je kfm2_LBB70_36
        test byte[rax + 12], 2
        jne kfm2_LBB70_36
        mov rax, qword[rax + 16]
        xor ecx, ecx
        lea rdx, [prompt]
kfm2_LBB70_9:
        mov edi, ecx
        mov sil, byte[rdi + rdx]
        mov dil, byte[rax + rdi]
        test sil, sil
        je kfm2_LBB70_11
        inc ecx
        cmp sil, dil
        je kfm2_LBB70_9
kfm2_LBB70_11:
        cmp sil, dil
        sete cl
        xor edx, edx
        cmp r14d, 11
        setne dl
        add edx, 5
kfm2_LBB70_12:
        mov byte[rbp - 56], cl
        xor eax, eax
        cmp edx, 6
        setne al
        add eax, 3
        xor r12, 1
        imul rcx, r12, 790576
        add r15, rcx
        cmp r14d, 7
        mov esi, 4474188
        cmovne esi, eax
        mov r12d, edx
        mov r13, r15
        cmove r13, rbx
        mov rdi, rbx
        call collect_file_list
        mov qword[status], rax
        test rax, rax
        jne kfm2_LBB70_38
        mov dword[rbp - 44], r12d
        mov rax, qword[transfer]
        mov r12d, dword[rax + 16]
        test r12d, r12d
        je kfm2_LBB70_14
        cmp byte[rbp - 56], 0
        je kfm2_LBB70_16
kfm2_LBB70_21:
        cmp r14d, 7
        jne kfm2_LBB70_24
        mov r12, qword[transfer]
        mov eax, dword[r12 + 20]
        lea r13, [r12 + rax]
        add r13, 16
        add r12, 24
        mov rdi, r13
        mov esi, 4096
        call ft_length
        lea r15, [ft_source]
        mov rdi, r15
        mov rsi, r12
        mov rdx, r13
        mov ecx, eax
        call ft_join
        test eax, eax
        je kfm2_LBB70_23
kfm2_LBB70_24:
        call ft_revision
        mov r13, rax
        mov rdi, qword[transfer]
        mov esi, dword[ft_used]
        call ft_push
        test rax, rax
        je kfm2_LBB70_25
        lea rax, [kfm2_L_str_122]
        jmp kfm2_LBB70_37
kfm2_LBB70_27:
        lea rax, [kfm2_L_str_123]
        jmp kfm2_LBB70_37
kfm2_LBB70_36:
        lea rax, [kfm2_L_str_118]
        jmp kfm2_LBB70_37
kfm2_LBB70_30:
        mov rdi, r12
        mov rsi, r15
        call ft_append
        lea rdx, [kfm2_L_str_128]
        lea rcx, [dest_path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        mov edx, dword[rbp - 44]
        jle kfm2_LBB70_31
        cmp r14d, 7
        setne cl
        mov qword[worker_pid], rax
        lea rax, [kfm2_L_str_130]
        mov qword[status], rax
        cmp edx, 6
        setne al
        test cl, al
        jne kfm2_LBB70_38
        mov rdi, rbx
        xor esi, esi
        call mark_items
        jmp kfm2_LBB70_38
kfm2_LBB70_31:
        lea rax, [kfm2_L_str_129]
kfm2_LBB70_32:
        mov qword[status], rax
        cmp edx, 9
        mov rdi, qword[rbp - 56]
        je kfm2_LBB70_38
        call ft_pop_at
        jmp kfm2_LBB70_38
kfm2_LBB70_14:
        lea rax, [kfm2_L_str_119]
        jmp kfm2_LBB70_37
kfm2_LBB70_16:
        mov qword[rbp - 56], rax
        lea rdi, [prompt]
        mov esi, 4096
        call ft_name
        test eax, eax
        sete dl
        cmp r12d, 1
        setne cl
        or cl, dl
        jne kfm2_LBB70_19
        lea rdi, [ft_target]
        lea rdx, [prompt]
        mov rsi, r13
        mov ecx, eax
        mov r12, rax
        call ft_join
        test eax, eax
        je kfm2_LBB70_19
        mov rdx, r12
        mov edi, dword[ft_used]
        mov eax, 1048576
        sub eax, edi
        cmp edx, eax
        jae kfm2_LBB70_19
        cmp dword[rbp - 44], 6
        mov eax, 4411481
        mov ecx, 5066582
        cmovne ecx, eax
        cmp r14d, 7
        cmove ecx, eax
        mov rax, qword[rbp - 56]
        mov dword[rax + 4], ecx
        add rdi, rax
        inc edx
        lea rsi, [prompt]
        mov r12, rdx
        call memcpy
        add dword[ft_used], r12d
        jmp kfm2_LBB70_21
kfm2_LBB70_19:
        lea rax, [kfm2_L_str_120]
        jmp kfm2_LBB70_37
kfm2_LBB70_25:
        inc r13
        mov r12d, dword[rbp - 44]
        jmp kfm2_LBB70_26
kfm2_LBB70_23:
        lea rax, [kfm2_L_str_121]
kfm2_LBB70_37:
        mov qword[status], rax
kfm2_LBB70_38:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
child_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov rdx, rsi
        mov r15, rdi
        mov esi, 4096
        call copy_text
        lea ecx, [rax - 4095]
        xor r14d, r14d
        cmp ecx, -4094
        jb kfm2_LBB71_5
        mov ecx, eax
        cmp byte[r15 + rcx - 1], 47
        je kfm2_LBB71_3
        inc eax
        mov byte[r15 + rcx], 47
        mov rcx, rax
kfm2_LBB71_3:
        add r15, rcx
        mov esi, 4096
        sub esi, eax
        mov rdi, r15
        mov rdx, rbx
        call copy_text
        test eax, eax
        je kfm2_LBB71_5
        mov eax, eax
        xor r14d, r14d
        cmp byte[rbx + rax], 0
        sete r14b
kfm2_LBB71_5:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
refresh_disk_choices:
        push rbp
        mov rbp, rsp
        push 12
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call update_media
        push 13
        pop rdi
        push 75
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov dword[optical_drives], eax
        shl rax, 48
        or rax, qword[volume_mask]
        mov qword[disk_choices], rax
        pop rbp
        ret
source_matches:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 72
        mov rbx, rdi
        lea rdi, [source_path]
        lea rsi, [rbp - 80]
        call ft_stat
        mov rcx, rax
        xor eax, eax
        test rcx, rcx
        jne kfm2_LBB73_4
        mov rcx, qword[rbp - 80]
        cmp rcx, qword[rbx]
        jne kfm2_LBB73_4
        movzx ecx, byte[rbx + 13]
        cmp qword[rbp - 72], rcx
        jne kfm2_LBB73_4
        mov ecx, dword[rbx + 8]
        xor eax, eax
        cmp ecx, dword[rbp - 64]
        sete al
kfm2_LBB73_4:
        add rsp, 72
        pop rbx
        pop rbp
        ret
collect_file_list:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r15d, esi
        mov r12, rdi
        mov rbx, qword[media_generation]
        mov esi, 4096
        call ft_length
        mov esi, eax
        lea ecx, [rsi - 4096]
        lea rax, [kfm2_L_str_131]
        cmp ecx, -4095
        jb kfm2_LBB74_13
        mov r13, rax
        mov rdi, r12
        mov r14, rsi
        call ft_directory
        test eax, eax
        je kfm2_LBB74_2
        call ft_allocate
        test eax, eax
        mov rax, r13
        je kfm2_LBB74_13
        mov rdx, qword[transfer]
        mov dword[rdx], 826690635
        mov qword[rdx + 8], rbx
        mov dword[rdx + 4], r15d
        and dword[rdx + 16], 0
        mov rbx, r14
        mov eax, ebx
        and ebx, 4088
        lea ecx, [rbx + 8]
        add ebx, 32
        mov dword[ft_used], ebx
        mov dword[rdx + 20], ebx
        mov qword[rbp - 64], rdx
        lea rdi, [rdx + 24]
        xor edx, edx
kfm2_LBB74_5:
        cmp rcx, rdx
        je kfm2_LBB74_10
        cmp rdx, rax
        jae kfm2_LBB74_7
        mov sil, byte[r12 + rdx]
        jmp kfm2_LBB74_9
kfm2_LBB74_7:
        xor esi, esi
kfm2_LBB74_9:
        mov byte[rdi + rdx], sil
        inc rdx
        jmp kfm2_LBB74_5
kfm2_LBB74_10:
        mov qword[rbp - 88], rdi
        mov rdi, r12
        call marked_count
        lea rsi, [r12 + 4144]
        xor r14d, r14d
        mov qword[rbp - 80], r12
        mov dword[rbp - 44], eax
        mov qword[rbp - 72], rsi
kfm2_LBB74_11:
        mov ecx, dword[r12 + 4096]
        cmp r14, rcx
        jae kfm2_LBB74_12
        imul rdx, r14, 24
        mov cl, byte[rsi + rdx + 12]
        test cl, 2
        jne kfm2_LBB74_30
        test eax, eax
        je kfm2_LBB74_17
        test cl, 4
        jne kfm2_LBB74_18
        jmp kfm2_LBB74_30
kfm2_LBB74_17:
        mov ecx, dword[r12 + 4100]
        cmp r14, rcx
        jne kfm2_LBB74_30
kfm2_LBB74_18:
        add rdx, rsi
        mov r15, qword[rdx + 16]
        mov r12, qword[rdx]
        mov eax, dword[rdx + 8]
        mov dword[rbp - 52], eax
        movzx eax, byte[rdx + 13]
        mov dword[rbp - 48], eax
        mov rdi, r15
        mov esi, 4096
        call ft_name
        test eax, eax
        je kfm2_LBB74_19
        mov r13d, eax
        lea rdi, [ft_source]
        mov rsi, qword[rbp - 88]
        mov rdx, r15
        mov ecx, eax
        call ft_join
        test eax, eax
        je kfm2_LBB74_19
        mov eax, r13d
        and eax, -8
        lea ecx, [rax + 24]
        mov edx, 1048576
        sub edx, ebx
        cmp ecx, edx
        ja kfm2_LBB74_22
        add eax, 8
        mov esi, ebx
        mov rdi, qword[rbp - 64]
        lea rdx, [rdi + rsi]
        mov qword[rdi + rsi], r12
        mov r8d, dword[rbp - 52]
        mov dword[rdi + rsi + 8], r8d
        mov r8d, dword[rbp - 48]
        mov dword[rdi + rsi + 12], r8d
        mov esi, r13d
        xor edi, edi
        mov r12, qword[rbp - 80]
kfm2_LBB74_24:
        cmp rax, rdi
        je kfm2_LBB74_29
        cmp rdi, rsi
        jae kfm2_LBB74_26
        mov r8b, byte[r15 + rdi]
        jmp kfm2_LBB74_28
kfm2_LBB74_26:
        xor r8d, r8d
kfm2_LBB74_28:
        mov byte[rdx + rdi + 16], r8b
        inc rdi
        jmp kfm2_LBB74_24
kfm2_LBB74_29:
        add ebx, ecx
        mov dword[ft_used], ebx
        mov rax, qword[rbp - 64]
        inc dword[rax + 16]
        mov eax, dword[rbp - 44]
        mov rsi, qword[rbp - 72]
kfm2_LBB74_30:
        inc r14
        jmp kfm2_LBB74_11
kfm2_LBB74_2:
        mov rax, r13
        jmp kfm2_LBB74_13
kfm2_LBB74_12:
        xor eax, eax
        jmp kfm2_LBB74_13
kfm2_LBB74_19:
        lea rax, [kfm2_L_str_132]
        jmp kfm2_LBB74_13
kfm2_LBB74_22:
        lea rax, [kfm2_L_str_133]
kfm2_LBB74_13:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        jb kfm2_LBB75_1
        mov ecx, eax
        xor edx, edx
kfm2_LBB75_4:
        cmp rcx, rdx
        je kfm2_LBB75_5
        mov sil, byte[r12 + rdx]
        mov byte[r15 + rdx], sil
        inc rdx
        jmp kfm2_LBB75_4
kfm2_LBB75_5:
        cmp byte[r15 + rcx - 1], 47
        je kfm2_LBB75_7
        inc eax
        mov byte[r15 + rcx], 47
kfm2_LBB75_7:
        lea ecx, [rax + rbx]
        cmp ecx, 4095
        jbe kfm2_LBB75_8
kfm2_LBB75_1:
        xor eax, eax
kfm2_LBB75_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB75_8:
        inc ebx
        mov ecx, eax
        xor edx, edx
        push 1
        pop rax
kfm2_LBB75_9:
        cmp rbx, rdx
        je kfm2_LBB75_2
        mov sil, byte[r14 + rdx]
        lea edi, [rcx + rdx]
        mov byte[r15 + rdi], sil
        inc rdx
        jmp kfm2_LBB75_9
ft_directory:
        xor eax, eax
        mov ecx, 0
        cmp esi, 3
        jb kfm2_LBB76_3
        mov dl, byte[rdi]
        add dl, -48
        mov ecx, 0
        cmp dl, 9
        ja kfm2_LBB76_3
        xor ecx, ecx
        cmp byte[rdi + 1], 58
        sete cl
        add ecx, ecx
kfm2_LBB76_3:
        mov edx, ecx
        cmp byte[rdi + rdx], 47
        jne kfm2_LBB76_21
        push rbp
        mov rbp, rsp
        push rbx
        mov edx, esi
        push 1
        pop r8
kfm2_LBB76_5:
        mov r9d, ecx
        lea r10d, [r9 + 1]
        cmp r10d, esi
        jae kfm2_LBB76_6
        mov r11d, r10d
        mov rcx, r11
kfm2_LBB76_8:
        cmp rdx, rcx
        je kfm2_LBB76_14
        movzx ebx, byte[rdi + rcx]
        cmp ebx, 47
        je kfm2_LBB76_15
        cmp ebx, 58
        je kfm2_LBB76_20
        cmp ebx, 92
        je kfm2_LBB76_20
        cmp bl, 32
        jb kfm2_LBB76_20
        inc rcx
        jmp kfm2_LBB76_8
kfm2_LBB76_14:
        mov ecx, edx
kfm2_LBB76_15:
        mov ebx, ecx
        sub ebx, r10d
        je kfm2_LBB76_20
        cmp byte[rdi + r11], 46
        jne kfm2_LBB76_5
        cmp ebx, 2
        je kfm2_LBB76_19
        cmp ebx, 1
        jne kfm2_LBB76_5
        jmp kfm2_LBB76_20
kfm2_LBB76_19:
        add r9d, 2
        cmp byte[rdi + r9], 46
        jne kfm2_LBB76_5
        jmp kfm2_LBB76_20
kfm2_LBB76_6:
        mov eax, r8d
kfm2_LBB76_20:
        pop rbx
        pop rbp
kfm2_LBB76_21:
        ret
ft_allocate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        cmp qword[transfer], 0
        jne kfm2_LBB77_4
        mov edi, 1048576
        call ft_workspace
        test rax, rax
        jle kfm2_LBB77_2
        mov qword[transfer], rax
        jmp kfm2_LBB77_4
kfm2_LBB77_2:
        xor ebx, ebx
kfm2_LBB77_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
toggle_range:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        cmp esi, edx
        mov r15d, edx
        cmova r15d, esi
        mov r14, rdi
        cmovb ebx, esi
kfm2_LBB78_1:
        cmp r15d, ebx
        je kfm2_LBB78_4
        cmp ebx, dword[r14 + 4096]
        jae kfm2_LBB78_4
        mov rdi, r14
        mov esi, ebx
        call toggle_item
        inc ebx
        jmp kfm2_LBB78_1
kfm2_LBB78_4:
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
        sub rdx, qword[batch+4184]
        xor ecx, ecx
        cmp rdx, 5
        jb kfm2_LBB80_2
        mov qword[batch+4184], rax
        push 1
        pop rcx
kfm2_LBB80_2:
        mov eax, ecx
        pop rbp
        ret
push_info:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        mov eax, dword[info+12]
        lea r14, [info]
        cmp eax, 8
        jb kfm2_LBB81_2
        add eax, -8
        shl rax, 4
        lea rdi, [rax + r14]
        add rdi, 24
        call close_info_frame
        mov eax, dword[info+12]
kfm2_LBB81_2:
        lea ecx, [rax + 1]
        mov dword[info+12], ecx
        mov eax, eax
        shl rax, 4
        mov dword[rax + r14 + 24], ebx
        and qword[rax + r14 + 28], 0
        and dword[rax + r14 + 36], 0
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
config_path:
        db 47,83,69,84,84,73,78,71,83,47,75,70,77,50,46,67,70,71,0
kfm2_L_str:
        db 48,58,47,0
kfm2_L_str_1:
        db 47,116,109,112,48,47,0
kfm2_L_str_2:
        db 47,118,100,48,47,49,47,0
kfm2_L_str_3:
        db 46,46,0
        align 16
types:
        db 8 dup 0
        db 2
        db 23
        db 60,100,105,114,62,0,0,0
        db 0
        db 11
        db 60,117,112,62,0,0,0,0
        db 1
        db 11
        db 51,100,115,0,0,0,0,0
        db 15
        db 18
        db 51,103,112,0,0,0,0,0
        db 11
        db 9
        db 55,122,0,0,0,0,0,0
        db 9
        db 21
        db 60,108,111,116,62,0,0,0
        db 20
        db 13
        db 97,0,0,0,0,0,0,0
        db 9
        db 23
        db 97,105,102,0,0,0,0,0
        db 7
        db 23
        db 97,105,102,99,0,0,0,0
        db 7
        db 23
        db 97,105,102,102,0,0,0,0
        db 7
        db 23
        db 97,110,105,0,0,0,0,0
        db 6
        db 23
        db 97,114,106,0,0,0,0,0
        db 9
        db 23
        db 97,115,99,0,0,0,0,0
        db 15
        db 23
        db 97,115,109,0,0,0,0,0
        db 27
        db 12
        db 97,117,0,0,0,0,0,0
        db 7
        db 23
        db 97,118,105,0,0,0,0,0
        db 11
        db 9
        db 98,97,115,0,0,0,0,0
        db 28
        db 23
        db 98,97,116,0,0,0,0,0
        db 24
        db 0
        db 98,106,115,0,0,0,0,0
        db 15
        db 23
        db 98,109,112,0,0,0,0,0
        db 6
        db 15
        db 98,119,122,0,0,0,0,0
        db 5
        db 23
        db 98,122,0,0,0,0,0,0
        db 9
        db 23
        db 98,122,50,0,0,0,0,0
        db 9
        db 23
        db 99,0,0,0,0,0,0,0
        db 14
        db 23
        db 99,97,98,0,0,0,0,0
        db 9
        db 23
        db 99,102,103,0,0,0,0,0
        db 60
        db 23
        db 99,104,56,0,0,0,0,0
        db 48
        db 23
        db 99,104,114,0,0,0,0,0
        db 59
        db 23
        db 99,111,109,0,0,0,0,0
        db 8
        db 0
        db 99,112,112,0,0,0,0,0
        db 14
        db 23
        db 99,114,50,0,0,0,0,0
        db 6
        db 23
        db 99,114,119,0,0,0,0,0
        db 6
        db 23
        db 99,115,115,0,0,0,0,0
        db 52
        db 23
        db 99,115,118,0,0,0,0,0
        db 21
        db 5
        db 99,117,101,0,0,0,0,0
        db 19
        db 23
        db 99,117,114,0,0,0,0,0
        db 6
        db 23
        db 100,99,114,0,0,0,0,0
        db 6
        db 23
        db 100,99,120,0,0,0,0,0
        db 6
        db 23
        db 100,105,98,0,0,0,0,0
        db 6
        db 23
        db 100,105,99,0,0,0,0,0
        db 3
        db 23
        db 100,106,118,0,0,0,0,0
        db 6
        db 23
        db 100,106,118,117,0,0,0,0
        db 6
        db 23
        db 100,108,108,0,0,0,0,0
        db 18
        db 22
        db 100,111,99,0,0,0,0,0
        db 3
        db 23
        db 100,111,99,120,0,0,0,0
        db 3
        db 26
        db 100,114,118,0,0,0,0,0
        db 18
        db 23
        db 100,115,107,0,0,0,0,0
        db 5
        db 23
        db 100,116,112,0,0,0,0,0
        db 52
        db 23
        db 101,109,108,0,0,0,0,0
        db 12
        db 23
        db 101,120,99,0,0,0,0,0
        db 3
        db 23
        db 101,120,101,0,0,0,0,0
        db 8
        db 1
        db 102,98,50,0,0,0,0,0
        db 29
        db 10
        db 102,108,118,0,0,0,0,0
        db 11
        db 9
        db 102,112,120,0,0,0,0,0
        db 6
        db 23
        db 103,105,102,0,0,0,0,0
        db 6
        db 15
        db 103,114,102,0,0,0,0,0
        db 47
        db 23
        db 103,122,0,0,0,0,0,0
        db 9
        db 23
        db 104,0,0,0,0,0,0,0
        db 27
        db 23
        db 104,116,109,0,0,0,0,0
        db 12
        db 7
        db 104,116,109,108,0,0,0,0
        db 12
        db 7
        db 105,99,101,0,0,0,0,0
        db 9
        db 23
        db 105,99,111,0,0,0,0,0
        db 6
        db 23
        db 105,102,102,0,0,0,0,0
        db 6
        db 23
        db 105,108,98,109,0,0,0,0
        db 6
        db 23
        db 105,109,97,0,0,0,0,0
        db 5
        db 23
        db 105,109,103,0,0,0,0,0
        db 5
        db 2
        db 105,109,122,0,0,0,0,0
        db 5
        db 23
        db 105,110,99,0,0,0,0,0
        db 4
        db 23
        db 105,110,102,0,0,0,0,0
        db 3
        db 23
        db 105,110,105,0,0,0,0,0
        db 10
        db 3
        db 105,115,111,0,0,0,0,0
        db 19
        db 23
        db 105,119,52,0,0,0,0,0
        db 6
        db 23
        db 106,50,99,0,0,0,0,0
        db 6
        db 23
        db 106,50,107,0,0,0,0,0
        db 6
        db 23
        db 106,97,118,97,0,0,0,0
        db 27
        db 23
        db 106,102,105,102,0,0,0,0
        db 6
        db 23
        db 106,105,102,0,0,0,0,0
        db 6
        db 23
        db 106,112,50,0,0,0,0,0
        db 6
        db 23
        db 106,112,99,0,0,0,0,0
        db 6
        db 23
        db 106,112,101,0,0,0,0,0
        db 6
        db 23
        db 106,112,101,103,0,0,0,0
        db 6
        db 15
        db 106,112,103,0,0,0,0,0
        db 6
        db 15
        db 106,112,107,0,0,0,0,0
        db 6
        db 23
        db 106,112,120,0,0,0,0,0
        db 6
        db 23
        db 106,115,0,0,0,0,0,0
        db 14
        db 23
        db 106,115,111,110,0,0,0,0
        db 14
        db 23
        db 107,101,120,0,0,0,0,0
        db 16
        db 20
        db 107,102,0,0,0,0,0,0
        db 59
        db 24
        db 108,98,109,0,0,0,0,0
        db 6
        db 23
        db 108,104,97,0,0,0,0,0
        db 9
        db 23
        db 108,105,102,0,0,0,0,0
        db 15
        db 4
        db 108,111,103,0,0,0,0,0
        db 3
        db 12
        db 108,122,104,0,0,0,0,0
        db 9
        db 23
        db 109,100,102,0,0,0,0,0
        db 19
        db 23
        db 109,103,98,0,0,0,0,0
        db 47
        db 25
        db 109,104,116,0,0,0,0,0
        db 12
        db 7
        db 109,105,100,0,0,0,0,0
        db 22
        db 17
        db 109,105,100,105,0,0,0,0
        db 22
        db 17
        db 109,105,110,0,0,0,0,0
        db 23
        db 23
        db 109,107,118,0,0,0,0,0
        db 11
        db 9
        db 109,111,118,0,0,0,0,0
        db 11
        db 9
        db 109,112,51,0,0,0,0,0
        db 7
        db 14
        db 109,112,52,0,0,0,0,0
        db 11
        db 9
        db 109,112,101,0,0,0,0,0
        db 11
        db 9
        db 109,112,101,103,0,0,0,0
        db 11
        db 9
        db 109,112,103,0,0,0,0,0
        db 11
        db 9
        db 109,114,119,0,0,0,0,0
        db 6
        db 23
        db 109,116,0,0,0,0,0,0
        db 59
        db 23
        db 110,101,102,0,0,0,0,0
        db 6
        db 23
        db 110,101,115,0,0,0,0,0
        db 23
        db 23
        db 111,0,0,0,0,0,0,0
        db 15
        db 23
        db 111,98,48,55,0,0,0,0
        db 3
        db 23
        db 111,98,55,0,0,0,0,0
        db 29
        db 23
        db 111,98,106,0,0,0,0,0
        db 18
        db 22
        db 111,99,120,0,0,0,0,0
        db 18
        db 23
        db 111,100,116,0,0,0,0,0
        db 3
        db 23
        db 111,114,102,0,0,0,0,0
        db 6
        db 23
        db 112,97,108,0,0,0,0,0
        db 52
        db 23
        db 112,97,115,0,0,0,0,0
        db 27
        db 23
        db 112,98,109,0,0,0,0,0
        db 6
        db 23
        db 112,99,100,0,0,0,0,0
        db 6
        db 23
        db 112,99,116,0,0,0,0,0
        db 6
        db 23
        db 112,99,120,0,0,0,0,0
        db 6
        db 15
        db 112,100,102,0,0,0,0,0
        db 26
        db 16
        db 112,101,102,0,0,0,0,0
        db 6
        db 23
        db 112,103,109,0,0,0,0,0
        db 6
        db 23
        db 112,105,99,0,0,0,0,0
        db 6
        db 23
        db 112,105,99,116,0,0,0,0
        db 6
        db 23
        db 112,105,120,0,0,0,0,0
        db 6
        db 23
        db 112,110,103,0,0,0,0,0
        db 6
        db 15
        db 112,110,109,0,0,0,0,0
        db 6
        db 23
        db 112,112,0,0,0,0,0,0
        db 27
        db 23
        db 112,112,109,0,0,0,0,0
        db 6
        db 23
        db 112,115,100,0,0,0,0,0
        db 6
        db 23
        db 112,115,112,0,0,0,0,0
        db 6
        db 23
        db 114,97,102,0,0,0,0,0
        db 6
        db 23
        db 114,97,114,0,0,0,0,0
        db 9
        db 23
        db 114,97,115,0,0,0,0,0
        db 6
        db 23
        db 114,97,119,0,0,0,0,0
        db 6
        db 23
        db 114,108,101,0,0,0,0,0
        db 6
        db 23
        db 114,111,109,0,0,0,0,0
        db 23
        db 23
        db 114,116,102,0,0,0,0,0
        db 3
        db 26
        db 115,99,114,0,0,0,0,0
        db 61
        db 23
        db 115,104,0,0,0,0,0,0
        db 24
        db 12
        db 115,107,110,0,0,0,0,0
        db 17
        db 19
        db 115,110,97,0,0,0,0,0
        db 23
        db 23
        db 115,110,100,0,0,0,0,0
        db 7
        db 23
        db 115,110,101,115,0,0,0,0
        db 23
        db 23
        db 115,111,0,0,0,0,0,0
        db 18
        db 23
        db 115,116,108,0,0,0,0,0
        db 15
        db 18
        db 115,121,115,0,0,0,0,0
        db 25
        db 8
        db 116,97,114,0,0,0,0,0
        db 9
        db 23
        db 116,97,122,0,0,0,0,0
        db 9
        db 23
        db 116,98,122,0,0,0,0,0
        db 9
        db 23
        db 116,98,122,50,0,0,0,0
        db 9
        db 23
        db 116,103,97,0,0,0,0,0
        db 6
        db 23
        db 116,103,122,0,0,0,0,0
        db 9
        db 23
        db 116,105,102,0,0,0,0,0
        db 6
        db 23
        db 116,105,102,102,0,0,0,0
        db 6
        db 23
        db 116,116,99,0,0,0,0,0
        db 59
        db 23
        db 116,116,102,0,0,0,0,0
        db 59
        db 23
        db 116,120,116,0,0,0,0,0
        db 3
        db 26
        db 117,114,108,0,0,0,0,0
        db 12
        db 7
        db 117,117,0,0,0,0,0,0
        db 9
        db 23
        db 117,117,101,0,0,0,0,0
        db 9
        db 23
        db 118,102,100,0,0,0,0,0
        db 5
        db 23
        db 118,111,98,0,0,0,0,0
        db 11
        db 9
        db 118,111,120,0,0,0,0,0
        db 74
        db 6
        db 119,97,118,0,0,0,0,0
        db 7
        db 14
        db 119,98,109,0,0,0,0,0
        db 6
        db 23
        db 119,98,109,112,0,0,0,0
        db 6
        db 23
        db 119,101,98,109,0,0,0,0
        db 11
        db 9
        db 119,105,108,0,0,0,0,0
        db 5
        db 23
        db 119,108,122,0,0,0,0,0
        db 5
        db 23
        db 119,109,0,0,0,0,0,0
        db 7
        db 23
        db 119,109,97,0,0,0,0,0
        db 7
        db 23
        db 119,109,118,0,0,0,0,0
        db 11
        db 9
        db 119,116,120,0,0,0,0,0
        db 3
        db 23
        db 120,51,102,0,0,0,0,0
        db 6
        db 23
        db 120,98,109,0,0,0,0,0
        db 6
        db 23
        db 120,99,102,0,0,0,0,0
        db 6
        db 23
        db 120,105,102,0,0,0,0,0
        db 6
        db 23
        db 120,108,115,0,0,0,0,0
        db 21
        db 5
        db 120,108,115,120,0,0,0,0
        db 21
        db 5
        db 120,109,0,0,0,0,0,0
        db 7
        db 14
        db 120,109,108,0,0,0,0,0
        db 27
        db 23
        db 120,112,109,0,0,0,0,0
        db 6
        db 23
        db 120,120,101,0,0,0,0,0
        db 9
        db 23
        db 122,0,0,0,0,0,0,0
        db 9
        db 23
        db 122,105,112,0,0,0,0,0
        db 9
        db 21
kfm2_L_str_4:
        db 118,0
        align 4
sorts.rel:
        dd kfm2_L_str_12-sorts.rel
        dd kfm2_L_str_13-sorts.rel
        dd kfm2_L_str_14-sorts.rel
        dd kfm2_L_str_15-sorts.rel
kfm2_L_str_5:
        db 94,0
kfm2_L_str_6:
        db 60,68,73,82,62,0
kfm2_L_str_7:
        db 1 dup 0
kfm2_L_str_8:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,100,105,114,101,99,116,111,114,121,46,0
kfm2_L_str_9:
        db 68,105,114,101,99,116,111,114,121,32,116,114,117,110,99,97,116,101,100,46,0
kfm2_L_str_10:
        db 105,116,101,109,115,0
kfm2_L_str_11:
        db 115,101,108,101,99,116,101,100,0
kfm2_L_str_12:
        db 78,97,109,101,0
kfm2_L_str_13:
        db 84,121,112,101,0
kfm2_L_str_14:
        db 83,105,122,101,0
kfm2_L_str_15:
        db 68,97,116,101,0
kfm2_L_str_16:
        db 98,75,77,71,84,80,69,0
        align 16
labels:
        dq kfm2_L_str_17
        dq kfm2_L_str_18
        dq kfm2_L_str_19
        dq kfm2_L_str_20
        dq kfm2_L_str_21
        dq kfm2_L_str_22
        dq kfm2_L_str_23
        dq kfm2_L_str_24
        dq kfm2_L_str_25
        dq kfm2_L_str_26
kfm2_L_str_17:
        db 73,110,102,111,0
kfm2_L_str_18:
        db 82,101,110,97,109,101,0
kfm2_L_str_19:
        db 72,69,88,32,86,105,101,119,0
kfm2_L_str_20:
        db 69,100,105,116,0
kfm2_L_str_21:
        db 67,111,112,121,0
kfm2_L_str_22:
        db 77,111,118,101,0
kfm2_L_str_23:
        db 70,111,108,100,101,114,0
kfm2_L_str_24:
        db 68,101,108,101,116,101,0
kfm2_L_str_25:
        db 70,105,108,101,0
kfm2_L_str_26:
        db 83,101,116,116,105,110,103,115,0
kfm2_L_str_27:
        db 75,111,108,105,98,114,105,32,70,105,108,101,32,77,97,110,97,103,101,114,32,50,46,51,52,32,32,32,32,83,101,116,116,105,110,103,115,0
kfm2_L_str_28:
        db 91,120,93,0
kfm2_L_str_29:
        db 91,32,93,0
        align 4
option_labels.rel:
        dd kfm2_L_str_33-option_labels.rel
        dd kfm2_L_str_34-option_labels.rel
        dd kfm2_L_str_35-option_labels.rel
kfm2_L_str_30:
        db 83,112,97,99,101,32,116,111,103,103,108,101,115,0
kfm2_L_str_31:
        db 83,97,118,101,32,32,40,69,110,116,101,114,41,0
kfm2_L_str_32:
        db 67,97,110,99,101,108,32,32,40,69,115,99,41,0
kfm2_L_str_33:
        db 76,97,114,103,101,32,105,99,111,110,115,0
kfm2_L_str_34:
        db 72,105,103,104,108,105,103,104,116,32,101,118,101,110,32,108,105,110,101,115,32,105,110,32,108,105,115,116,0
kfm2_L_str_35:
        db 66,111,108,100,32,102,105,108,101,32,110,97,109,101,115,0
kfm2_L_str_36:
        db 67,104,101,99,107,105,110,103,0
kfm2_L_str_37:
        db 67,111,112,121,105,110,103,0
kfm2_L_str_38:
        db 77,111,118,105,110,103,0
kfm2_L_str_39:
        db 68,101,108,101,116,105,110,103,0
kfm2_L_str_40:
        db 32,0
kfm2_L_str_41:
        db 32,111,102,32,0
kfm2_L_str_42:
        db 84,111,0
kfm2_L_str_43:
        db 87,97,105,116,105,110,103,32,102,111,114,32,97,110,111,116,104,101,114,32,100,105,115,107,32,111,112,101,114,97,116,105,111,110,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfm2_L_str_44:
        db 32,98,121,116,101,115,32,99,104,101,99,107,101,100,46,32,69,115,99,32,99,97,110,99,101,108,115,32,100,101,108,101,116,105,111,110,46,0
kfm2_L_str_45:
        db 32,98,121,116,101,115,32,115,116,97,103,101,100,46,32,69,115,99,32,99,97,110,99,101,108,115,32,116,104,105,115,32,102,111,108,100,101,114,46,0
kfm2_L_str_46:
        db 32,47,32,0
kfm2_L_str_47:
        db 32,98,121,116,101,115,46,32,69,115,99,32,99,97,110,99,101,108,115,32,116,104,105,115,32,109,111,118,101,46,0
kfm2_L_str_48:
        db 32,98,121,116,101,115,46,32,69,115,99,32,100,105,115,99,97,114,100,115,32,116,104,105,115,32,99,111,112,121,46,0
kfm2_L_str_49:
        db 69,115,99,32,115,116,111,112,115,32,97,102,116,101,114,32,116,104,101,32,99,117,114,114,101,110,116,32,105,116,101,109,46,0
kfm2_L_str_50:
        db 68,101,115,116,105,110,97,116,105,111,110,0
kfm2_L_str_51:
        db 69,110,116,101,114,32,99,111,110,102,105,114,109,115,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
        align 4
help.rel:
        dd kfm2_L_str_60-help.rel
        dd kfm2_L_str_61-help.rel
        dd kfm2_L_str_62-help.rel
        dd kfm2_L_str_63-help.rel
        dd kfm2_L_str_64-help.rel
        dd kfm2_L_str_65-help.rel
        dd kfm2_L_str_66-help.rel
        dd kfm2_L_str_67-help.rel
kfm2_L_str_52:
        db 82,105,103,104,116,32,118,111,108,117,109,101,0
kfm2_L_str_53:
        db 76,101,102,116,32,118,111,108,117,109,101,0
kfm2_L_str_54:
        db 79,112,116,105,99,97,108,32,100,114,105,118,101,32,48,0
kfm2_L_str_55:
        db 73,110,115,32,108,111,97,100,115,32,116,104,101,32,116,114,97,121,46,32,68,101,108,32,101,106,101,99,116,115,46,0
kfm2_L_str_56:
        db 67,111,112,121,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,63,0
kfm2_L_str_57:
        db 77,111,118,101,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,63,0
kfm2_L_str_58:
        db 68,101,108,101,116,101,32,116,104,101,32,115,101,108,101,99,116,101,100,32,101,110,116,114,105,101,115,63,0
kfm2_L_str_59:
        db 67,104,101,99,107,105,110,103,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,46,46,0
kfm2_L_str_60:
        db 84,97,98,32,115,101,108,101,99,116,115,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,46,32,69,110,116,101,114,32,111,112,101,110,115,32,116,104,101,32,99,117,114,114,101,110,116,32,105,116,101,109,46,0
kfm2_L_str_61:
        db 65,108,116,43,70,49,32,97,110,100,32,65,108,116,43,70,50,32,115,101,108,101,99,116,32,116,104,101,32,108,101,102,116,32,97,110,100,32,114,105,103,104,116,32,118,111,108,117,109,101,46,0
kfm2_L_str_62:
        db 67,116,114,108,43,70,51,32,116,104,114,111,117,103,104,32,67,116,114,108,43,70,54,32,115,111,114,116,32,98,121,32,110,97,109,101,44,32,116,121,112,101,44,32,115,105,122,101,32,97,110,100,32,100,97,116,101,46,0
kfm2_L_str_63:
        db 73,110,115,101,114,116,32,109,97,114,107,115,32,111,110,101,32,105,116,101,109,46,32,67,116,114,108,43,65,32,109,97,114,107,115,32,97,108,108,46,32,67,116,114,108,43,75,80,45,32,99,108,101,97,114,115,32,109,97,114,107,115,46,0
kfm2_L_str_64:
        db 70,53,32,99,111,112,105,101,115,44,32,70,54,32,109,111,118,101,115,46,32,69,100,105,116,32,116,104,101,32,110,97,109,101,32,102,111,114,32,97,32,115,105,110,103,108,101,32,117,110,109,97,114,107,101,100,32,105,116,101,109,46,0
kfm2_L_str_65:
        db 83,104,105,102,116,43,70,54,32,114,101,110,97,109,101,115,46,32,70,55,32,99,114,101,97,116,101,115,32,97,32,102,111,108,100,101,114,46,32,70,57,32,99,114,101,97,116,101,115,32,97,32,102,105,108,101,46,0
kfm2_L_str_66:
        db 65,108,116,43,69,110,116,101,114,32,115,104,111,119,115,32,116,111,116,97,108,115,46,32,83,104,105,102,116,43,87,32,116,105,108,101,115,44,32,67,116,114,108,43,87,32,115,116,114,101,116,99,104,101,115,32,119,97,108,108,112,97,112,101,114,46,0
kfm2_L_str_67:
        db 67,116,114,108,43,67,32,67,111,112,121,32,32,32,67,116,114,108,43,88,32,67,117,116,32,32,32,67,116,114,108,43,86,32,80,97,115,116,101,32,104,101,114,101,32,32,32,69,115,99,32,66,97,99,107,0
kfm2_L_str_68:
        db 70,105,108,101,32,105,110,102,111,114,109,97,116,105,111,110,0
kfm2_L_str_69:
        db 70,105,108,101,115,0
kfm2_L_str_70:
        db 70,111,108,100,101,114,115,0
kfm2_L_str_71:
        db 66,121,116,101,115,0
kfm2_L_str_72:
        db 67,111,117,110,116,105,110,103,46,46,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfm2_L_str_73:
        db 83,111,109,101,32,101,110,116,114,105,101,115,32,99,111,117,108,100,32,110,111,116,32,98,101,32,99,111,117,110,116,101,100,46,0
kfm2_L_str_74:
        db 67,111,112,121,32,117,110,100,101,114,32,97,32,110,101,119,32,110,97,109,101,32,105,110,32,116,104,105,115,32,102,111,108,100,101,114,0
kfm2_L_str_75:
        db 82,101,110,97,109,101,32,115,101,108,101,99,116,101,100,32,105,116,101,109,0
kfm2_L_str_76:
        db 67,114,101,97,116,101,32,102,105,108,101,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
kfm2_L_str_77:
        db 67,114,101,97,116,101,32,102,111,108,100,101,114,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
kfm2_L_str_78:
        db 67,116,114,108,43,67,47,88,32,99,111,112,105,101,115,32,111,114,32,99,117,116,115,32,116,104,101,32,110,97,109,101,46,32,67,116,114,108,43,86,32,112,97,115,116,101,115,32,116,101,120,116,46,0
kfm2_L_str_79:
        db 79,75,0
kfm2_L_str_80:
        db 67,97,110,99,101,108,0
kfm2_L_str_81:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,79,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
kfm2_L_str_82:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,115,101,108,101,99,116,101,100,32,102,105,108,101,46,0
key_kfm2.prefix:
        db 45,45,114,111,111,116,32,0
kfm2_L_str_83:
        db 73,110,118,97,108,105,100,32,115,101,97,114,99,104,32,112,97,116,104,46,0
kfm2_L_str_84:
        db 47,80,82,79,71,82,65,77,83,47,83,69,65,82,67,72,46,66,73,78,0
kfm2_L_str_85:
        db 47,80,82,79,71,82,65,77,83,47,75,70,77,50,46,66,73,78,0
kfm2_L_str_86:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_87:
        db 80,97,116,104,32,99,97,110,110,111,116,32,98,101,32,112,97,115,115,101,100,32,116,111,32,116,104,101,32,115,104,101,108,108,46,0
kfm2_L_str_88:
        db 99,100,32,34,0
kfm2_L_str_89:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
kfm2_L_str_90:
        db 83,101,116,116,105,110,103,115,32,97,112,112,108,105,101,100,32,102,111,114,32,116,104,105,115,32,115,101,115,115,105,111,110,32,111,110,108,121,46,0
kfm2_L_str_91:
        db 67,111,117,108,100,32,110,111,116,32,99,111,112,121,32,116,104,101,32,116,101,120,116,46,0
kfm2_L_str_92:
        db 67,97,110,110,111,116,32,112,97,115,116,101,32,116,104,105,115,32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,97,115,32,116,101,120,116,46,0
kfm2_L_str_93:
        db 84,101,120,116,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_94:
        db 69,110,116,101,114,32,97,32,115,105,110,103,108,101,32,110,97,109,101,32,119,105,116,104,111,117,116,32,115,101,112,97,114,97,116,111,114,115,46,0
kfm2_L_str_95:
        db 79,110,108,121,32,115,105,110,103,108,101,45,108,105,110,101,32,116,101,120,116,32,105,115,32,97,108,108,111,119,101,100,46,0
kfm2_L_str_96:
        db 67,97,110,99,101,108,108,101,100,46,0
kfm2_L_str_97:
        db 73,110,118,97,108,105,100,32,110,97,109,101,46,0
kfm2_L_str_98:
        db 70,105,108,101,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
kfm2_L_str_99:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,105,108,101,46,0
kfm2_L_str_100:
        db 70,105,108,101,32,99,114,101,97,116,101,100,46,0
kfm2_L_str_101:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,111,108,100,101,114,46,0
kfm2_L_str_102:
        db 70,111,108,100,101,114,32,99,114,101,97,116,101,100,46,0
kfm2_L_str_103:
        db 68,111,110,101,46,0
kfm2_L_str_104:
        db 32,99,111,109,112,108,101,116,101,100,46,0
kfm2_L_str_105:
        db 77,111,118,101,100,32,0
kfm2_L_str_106:
        db 67,111,112,105,101,100,32,0
kfm2_L_str_107:
        db 32,105,116,101,109,46,0
kfm2_L_str_108:
        db 32,105,116,101,109,115,46,0
kfm2_L_str_109:
        db 78,111,32,114,101,97,100,97,98,108,101,32,100,105,115,99,32,105,110,32,116,104,105,115,32,100,114,105,118,101,46,0
kfm2_L_str_110:
        db 84,114,97,121,32,99,108,111,115,101,100,46,0
kfm2_L_str_111:
        db 68,105,115,99,32,101,106,101,99,116,101,100,46,0
kfm2_L_str_112:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,114,97,116,101,32,116,104,101,32,111,112,116,105,99,97,108,32,116,114,97,121,46,0
kfm2_L_str_113:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,82,101,102,114,101,115,104,32,116,104,101,32,100,105,114,101,99,116,111,114,121,46,0
kfm2_L_str_114:
        db 67,97,110,110,111,116,32,99,104,101,99,107,32,100,101,115,116,105,110,97,116,105,111,110,46,0
kfm2_L_str_115:
        db 67,111,117,108,100,32,110,111,116,32,114,101,110,97,109,101,32,116,104,101,32,105,116,101,109,46,0
kfm2_L_str_116:
        db 82,101,110,97,109,101,100,46,0
kfm2_L_str_117:
        db 65,110,111,116,104,101,114,32,102,105,108,101,32,111,112,101,114,97,116,105,111,110,32,105,115,32,114,117,110,110,105,110,103,46,0
kfm2_L_str_118:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,0
kfm2_L_str_119:
        db 83,101,108,101,99,116,32,97,32,102,105,108,101,32,111,114,32,102,111,108,100,101,114,46,0
kfm2_L_str_120:
        db 73,110,118,97,108,105,100,32,111,114,32,111,118,101,114,108,111,110,103,32,100,101,115,116,105,110,97,116,105,111,110,32,110,97,109,101,46,0
kfm2_L_str_121:
        db 83,111,117,114,99,101,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_122:
        db 67,97,110,110,111,116,32,112,117,98,108,105,115,104,32,115,101,108,101,99,116,105,111,110,46,0
kfm2_L_str_123:
        db 67,108,105,112,98,111,97,114,100,32,99,104,97,110,103,101,100,46,32,84,114,121,32,97,103,97,105,110,46,0
kfm2_L_str_124:
        db 45,100,64,0
kfm2_L_str_125:
        db 45,118,49,64,0
kfm2_L_str_126:
        db 45,118,48,64,0
kfm2_L_str_127:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,32,102,111,114,32,98,97,99,107,103,114,111,117,110,100,32,111,112,101,114,97,116,105,111,110,46,0
kfm2_L_str_128:
        db 47,80,82,79,71,82,65,77,83,47,69,79,76,73,84,69,46,66,73,78,0
kfm2_L_str_129:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,102,105,108,101,32,111,112,101,114,97,116,105,111,110,46,0
kfm2_L_str_130:
        db 66,97,99,107,103,114,111,117,110,100,32,102,105,108,101,32,111,112,101,114,97,116,105,111,110,32,115,116,97,114,116,101,100,46,0
kfm2_L_str_131:
        db 67,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,99,108,105,112,98,111,97,114,100,32,108,105,115,116,46,0
kfm2_L_str_132:
        db 73,110,118,97,108,105,100,32,115,111,117,114,99,101,32,112,97,116,104,46,0
kfm2_L_str_133:
        db 70,105,108,101,32,108,105,115,116,32,116,111,111,32,108,97,114,103,101,46,32,83,101,108,101,99,116,32,102,101,119,101,114,32,101,110,116,114,105,101,115,46,0
kfm2_L_str_134:
        db 83,101,108,101,99,116,32,102,105,108,101,115,32,111,114,32,102,111,108,100,101,114,115,32,102,105,114,115,116,46,0
kfm2_L_str_135:
        db 67,97,110,110,111,116,32,112,117,116,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
kfm2_L_str_136:
        db 67,117,116,32,115,101,108,101,99,116,101,100,32,105,116,101,109,115,46,32,67,116,114,108,43,86,32,116,111,32,109,111,118,101,46,0
kfm2_L_str_137:
        db 67,111,112,105,101,100,32,102,105,108,101,32,108,105,115,116,46,32,67,116,114,108,43,86,32,116,111,32,112,97,115,116,101,46,0
kfm2_L_str_138:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,99,108,105,112,98,111,97,114,100,46,0
kfm2_L_str_139:
        db 78,111,32,117,115,97,98,108,101,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
kfm2_L_str_140:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
kfm2_L_str_141:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,111,108,100,101,114,46,0
kfm2_L_str_142:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,0
kfm2_L_str_143:
        db 77,111,118,101,32,0
kfm2_L_str_144:
        db 67,111,112,121,32,0
kfm2_L_str_145:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,104,101,114,101,63,0
kfm2_L_str_146:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,115,32,104,101,114,101,63,0
kfm2_L_str_147:
        db 70,105,108,101,32,112,97,116,104,32,105,115,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_148:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
kfm2_L_str_149:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,115,101,108,101,99,116,101,100,32,102,105,108,101,46,0
kfm2_L_str_150:
        db 47,80,82,79,71,82,65,77,83,47,70,73,76,69,83,46,66,73,78,0
kfm2_L_str_151:
        db 67,97,110,110,111,116,32,99,111,112,121,32,112,97,116,104,46,0
kfm2_L_str_152:
        db 80,97,116,104,32,99,111,112,105,101,100,46,0
kfm2_L_str_153:
        db 47,80,82,79,71,82,65,77,83,47,72,69,69,68,46,66,73,78,0
kfm2_L_str_154:
        db 47,80,82,79,71,82,65,77,83,47,67,69,68,73,84,46,66,73,78,0
kfm2_L_str_155:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,97,112,112,108,105,99,97,116,105,111,110,46,0
kfm2_L_str_156:
        db 47,80,82,79,71,82,65,77,83,47,75,73,86,46,66,73,78,0
kfm2_L_str_157:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,105,109,97,103,101,32,102,111,114,32,119,97,108,108,112,97,112,101,114,46,0
kfm2_L_str_158:
        db 47,80,82,79,71,82,65,77,83,47,69,88,73,70,46,66,73,78,0
kfm2_L_str_159:
        db 106,112,103,0
kfm2_L_str_160:
        db 106,112,101,103,0
kfm2_L_str_161:
        db 106,112,101,0
kfm2_L_str_162:
        db 67,108,105,112,98,111,97,114,100,32,99,104,97,110,103,101,100,46,32,80,97,115,116,101,32,97,103,97,105,110,46,0
kfm2_L_str_163:
        db 84,97,114,103,101,116,32,115,97,118,101,100,46,32,67,104,101,99,107,32,115,111,117,114,99,101,46,0
kfm2_L_str_164:
        db 70,111,108,100,101,114,32,114,101,109,111,118,101,100,46,32,67,104,101,99,107,32,100,105,115,107,32,115,112,97,99,101,46,0
kfm2_L_str_165:
        db 70,111,108,100,101,114,32,111,114,32,116,114,97,110,115,102,101,114,32,105,115,32,105,110,32,117,115,101,46,0
kfm2_L_str_166:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
kfm2_L_str_167:
        db 70,111,108,100,101,114,32,111,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
kfm2_L_str_168:
        db 79,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,46,0
kfm2_L_str_169:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,110,97,109,101,46,0
kfm2_L_str_170:
        db 73,110,118,97,108,105,100,32,102,105,108,101,32,112,97,116,104,46,0
kfm2_L_str_171:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
kfm2_L_str_172:
        db 67,97,110,110,111,116,32,109,111,118,101,32,97,32,114,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
kfm2_L_str_173:
        db 82,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
kfm2_L_str_174:
        db 84,97,114,103,101,116,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_175:
        db 70,105,108,101,32,101,120,99,101,101,100,115,32,70,65,84,51,50,32,115,105,122,101,32,108,105,109,105,116,46,0
kfm2_L_str_176:
        db 67,97,110,110,111,116,32,111,112,101,110,32,115,111,117,114,99,101,46,0
kfm2_L_str_177:
        db 67,97,110,110,111,116,32,115,116,97,103,101,32,99,111,112,121,46,0
kfm2_L_str_178:
        db 83,111,117,114,99,101,32,114,101,97,100,32,102,97,105,108,101,100,46,0
kfm2_L_str_179:
        db 67,111,112,121,32,119,114,105,116,101,32,102,97,105,108,101,100,46,0
kfm2_L_str_180:
        db 83,111,117,114,99,101,32,108,101,110,103,116,104,32,99,104,97,110,103,101,100,46,0
kfm2_L_str_181:
        db 83,111,117,114,99,101,32,105,115,32,105,110,32,117,115,101,46,0
kfm2_L_str_182:
        db 67,97,110,110,111,116,32,99,111,109,109,105,116,32,109,111,118,101,46,0
kfm2_L_str_183:
        db 67,97,110,110,111,116,32,112,117,98,108,105,115,104,32,99,111,112,121,46,0
virtual at kfm_bss
        align 8
panes:
        rb 8
        align 4
scroll_pane:
        rb 4
        align 8
media_generation:
        rb 8
        align 8
volume_mask:
        rb 8
        align 8
frame:
        dq 0
        align 8
client_prefix:
        rb 8
        align 4
client_width:
        rb 4
        align 4
client_height:
        rb 4
        align 4
settings:
        rb 4
        align 4
large_icons:
        rb 4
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
dialog:
        rb 4
        align 4
retry_resize:
        rb 1
        align 8
info:
        rb 32792
        align 8
batch:
        rb 4192
        align 8
last_click:
        rb 8
        align 4
modifier_row:
        rb 4
        align 4
scroll_grab:
        rb 4
        align 4
active:
        rb 4
        align 8
status:
        rb 8
        align 4
choice:
        rb 4
        align 4
pending:
        rb 4
        align 16
draw_popup.ancestor:
        rb 4096
        align 4
first_parent:
        rb 4
        align 4
parents:
        rb 4
        align 16
ends:
        rb 8196
        align 16
ft_message:
        rb 96
        align 8
transfer:
        rb 8
        align 4
dialog_pane:
        rb 4
        align 8
disk_choices:
        rb 8
        align 4
volume_scroll:
        rb 4
        align 4
volume_choice:
        rb 4
        align 4
optical_drives:
        rb 4
        align 16
info_path:
        rb 4096
        align 16
totals:
        rb 32
        align 16
prompt:
        rb 4096
        align 4
view_start:
        rb 4
        align 4
anchor:
        rb 4
        align 4
caret:
        rb 4
        align 8
edit_error:
        rb 8
        align 8
worker_pid:
        rb 8
        align 16
reload_at.saved:
        rb 4096
        align 16
source_path:
        rb 4096
        align 16
name_shortcut.edit_scratch:
        rb 8192
        align 4
single_component:
        rb 1
        align 16
dest_path:
        rb 4096
        align 16
batch_message:
        rb 128
        align 8
ft_seen:
        rb 8
        align 16
ft_target:
        rb 4096
        align 4
ft_used:
        rb 4
        align 16
ft_source:
        rb 4096
        align 16
set_wallpaper.argument:
        rb 4096
        align 4
clicked_pane:
        rb 4
        align 4
clicked_row:
        rb 4
assert $ <= 0x1007ef000
end virtual
