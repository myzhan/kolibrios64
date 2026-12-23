; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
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
        js kfm2_LBB0_437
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
        je kfm2_LBB0_437
        mov qword[panes], r14
        or dword[scroll_pane], -1
        lea rdi, [config_path]
        lea r14, [rbp - 192]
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
        lea r12, [rbp - 192]
kfm2_LBB0_4:
        cmp r15, 54
        je kfm2_LBB0_438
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
        cmp sil, byte[rbp + rdx - 192]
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
        call paint
        lea rbx, [idle_reload.scratch]
        push 8
        pop r12
kfm2_LBB0_18:
        mov eax, dword[dialog]
        movzx esi, byte[retry_resize]
        cmp dword[info], 0
        mov dword[rbp - 72], eax
        je kfm2_LBB0_20
        xor edx, edx
        jmp kfm2_LBB0_24
kfm2_LBB0_20:
        cmp eax, 14
        jne kfm2_LBB0_22
        xor eax, eax
        cmp dword[batch+4160], 0
        setne al
        lea rdx, [rax + 4*rax]
        jmp kfm2_LBB0_24
kfm2_LBB0_22:
        cmp dword[scroll_pane], 0
        push 1
        pop rdx
        jns kfm2_LBB0_24
        mov rax, qword[scans+4112]
        or rax, qword[scans]
        push 20
        pop rax
        cmove rdx, rax
kfm2_LBB0_24:
        xor esi, 1
        shl esi, 12
        or rsi, 527
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13, rax
        mov rax, -9223372036854775792
        test r13, rax
        jne kfm2_LBB0_437
        call update_media
        mov rdx, qword[worker_pid]
        xor r14d, r14d
        test rdx, rdx
        mov dword[rbp - 48], eax
        je kfm2_LBB0_29
        cmp dword[dialog], 0
        jne kfm2_LBB0_29
        xor r14d, r14d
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
        push 1
        pop rax
        mov r14d, eax
kfm2_LBB0_29:
        bt r13d, 12
        mov qword[rbp - 88], r13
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
        mov r15, rax
        movzx edx, r15w
        mov r12d, r15d
        shr r12d, 16
        mov rcx, qword[client_prefix]
        mov eax, dword[client_width]
        mov r13d, dword[client_height]
        imul r13, rax
        lea rsi, [4*r13]
        mov qword[rbp - 104], rdx
        lea eax, [4*rdx]
        mov rbx, r12
        imul rbx, rax
        mov qword[rbp - 96], rcx
        add rcx, rbx
        mov qword[rbp - 64], rsi
        cmp rbx, rsi
        mov qword[rbp - 56], rcx
        jbe kfm2_LBB0_34
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 56]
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
        mov r8, r15
        call native_call
        cmp rax, r15
        jne kfm2_LBB0_42
        mov rax, qword[rbp - 104]
        mov dword[client_width], eax
        mov dword[client_height], r12d
        cmp rbx, qword[rbp - 64]
        jae kfm2_LBB0_37
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm2_LBB0_37:
        mov r14, qword[panes]
        xor r15d, r15d
        push 8
        pop r12
        mov r13, qword[rbp - 88]
kfm2_LBB0_38:
        cmp r15, 1581152
        je kfm2_LBB0_64
        lea rbx, [r14 + r15]
        mov rdi, rbx
        call pane_track
        cmp dword[r14 + r15 + 4104], edx
        jbe kfm2_LBB0_41
        mov dword[r14 + r15 + 4104], edx
kfm2_LBB0_41:
        mov rdi, rbx
        xor esi, esi
        call move_selection
        add r15, 790576
        jmp kfm2_LBB0_38
kfm2_LBB0_42:
        cmp rbx, qword[rbp - 64]
        jbe kfm2_LBB0_44
        mov rax, qword[rbp - 96]
        lea rdx, [rax + 4*r13]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm2_LBB0_44:
        mov byte[retry_resize], 1
        lea rbx, [idle_reload.scratch]
        push 8
        pop r12
        mov r13, qword[rbp - 88]
kfm2_LBB0_45:
        mov eax, r13d
        and eax, 2048
        mov r15d, dword[rbp - 48]
        or r15d, eax
        or r15d, r14d
        je kfm2_LBB0_47
kfm2_LBB0_46:
        or dword[scroll_pane], -1
        jmp kfm2_LBB0_48
kfm2_LBB0_47:
        xor r15d, r15d
kfm2_LBB0_48:
        call kfm_modifiers
        push 1
        pop rcx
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
        push 1
        pop r15
kfm2_LBB0_53:
        test r13b, 1
        je kfm2_LBB0_70
        call kfm_key_event
        mov rcx, rax
        shr rcx, 32
        mov edi, ecx
        and edi, 65535
        sete dl
        test cl, cl
        sets sil
        or sil, dl
        jne kfm2_LBB0_70
        and qword[last_click], 0
        or dword[scroll_pane], -1
        mov rdx, rax
        shr rdx, 48
        mov esi, dword[dialog]
        test esi, esi
        je kfm2_LBB0_65
        cmp esi, 102
        jne kfm2_LBB0_69
        and ecx, 127
        cmp ecx, 80
        je kfm2_LBB0_163
        cmp ecx, 28
        je kfm2_LBB0_162
        cmp ecx, 71
        je kfm2_LBB0_159
        cmp ecx, 72
        je kfm2_LBB0_161
        cmp ecx, 79
        je kfm2_LBB0_160
        push 1
        pop r15
        cmp ecx, 1
        jne kfm2_LBB0_70
        and dword[dialog], 0
        jmp kfm2_LBB0_70
kfm2_LBB0_64:
        and qword[last_click], 0
        push 1
        pop r15
        lea rbx, [idle_reload.scratch]
        jmp kfm2_LBB0_46
kfm2_LBB0_65:
        cmp cx, 349
        je kfm2_LBB0_68
        movzx ecx, cx
        cmp ecx, 68
        jne kfm2_LBB0_69
        test dl, 3
        je kfm2_LBB0_69
kfm2_LBB0_68:
        mov rbx, qword[panes]
        mov r14d, dword[active]
        imul r15, r14, 790576
        lea rdi, [rbx + r15]
        xor esi, esi
        call move_selection
        mov edi, dword[client_width]
        shr edi, 1
        imul edi, r14d
        mov eax, dword[rbx + r15 + 4100]
        sub eax, dword[rbx + r15 + 4104]
        lea rbx, [idle_reload.scratch]
        add edi, 20
        cmp dword[large_icons], 0
        push 34
        pop rsi
        push 20
        pop rcx
        cmove esi, ecx
        imul esi, eax
        add esi, 61
        xor edx, edx
        call show_context
        jmp kfm2_LBB0_165
kfm2_LBB0_69:
        mov esi, eax
        call key_kfm2
        push 1
        pop r15
        test eax, eax
        jne kfm2_LBB0_437
        jmp kfm2_LBB0_70
kfm2_LBB0_159:
        and dword[command_row], 0
        jmp kfm2_LBB0_165
kfm2_LBB0_160:
        mov eax, dword[command_count]
        dec eax
        mov dword[command_row], eax
        jmp kfm2_LBB0_165
kfm2_LBB0_161:
        mov eax, dword[command_row]
        mov ecx, dword[command_count]
        add eax, ecx
        dec eax
        xor edx, edx
        div ecx
        jmp kfm2_LBB0_164
kfm2_LBB0_162:
        call run_command
        jmp kfm2_LBB0_165
kfm2_LBB0_163:
        mov eax, dword[command_row]
        inc eax
        xor edx, edx
        div dword[command_count]
kfm2_LBB0_164:
        mov dword[command_row], edx
kfm2_LBB0_165:
        push 1
        pop r15
kfm2_LBB0_70:
        mov dword[rbp - 48], r15d
        test r13b, 6
        jne kfm2_LBB0_105
        cmp dword[scroll_pane], 0
        jns kfm2_LBB0_105
kfm2_LBB0_72:
        xor r14d, r14d
        mov r13, qword[rbp - 88]
        mov r15d, dword[rbp - 48]
kfm2_LBB0_73:
        cmp r14d, 2
        je kfm2_LBB0_83
        test r14d, r14d
        mov eax, 512
        cmove eax, r12d
        test eax, r13d
        je kfm2_LBB0_82
        lea rdi, [rbp - 192]
        test r14d, r14d
        je kfm2_LBB0_77
        call kfm_hscroll
        jmp kfm2_LBB0_78
kfm2_LBB0_77:
        call kfm_scroll
kfm2_LBB0_78:
        mov esi, eax
        cmp dword[dialog], 0
        jne kfm2_LBB0_82
        mov r8d, dword[rbp - 192]
        movzx ecx, r8w
        mov edi, dword[client_width]
        cmp ecx, edi
        setge al
        cmp r8d, 3670016
        setb dl
        or dl, al
        jne kfm2_LBB0_82
        shr r8d, 16
        cmp dword[large_icons], 0
        mov r9d, dword[client_height]
        push 34
        pop r10
        push 20
        pop rax
        cmove r10d, eax
        lea eax, [r9 - 106]
        cdq
        idiv r10d
        neg edx
        lea eax, [r9 + rdx]
        add eax, -50
        cmp r8d, eax
        jge kfm2_LBB0_82
        mov rax, qword[panes]
        shr edi, 1
        xor edx, edx
        cmp ecx, edi
        setae dl
        imul rcx, rdx, 790576
        lea rdi, [rax + rcx]
        add esi, dword[rax + rcx + 4104]
        call scroll_to
        or r15d, eax
kfm2_LBB0_82:
        inc r14d
        jmp kfm2_LBB0_73
kfm2_LBB0_83:
        cmp dword[rbp - 72], 14
        jne kfm2_LBB0_126
        cmp dword[dialog], 14
        lea r14, [scans]
        jne kfm2_LBB0_335
        cmp dword[batch+4128], 0
        mov dword[rbp - 48], r15d
        je kfm2_LBB0_127
        call ft_revision
        cmp rax, qword[ft_seen]
        jne kfm2_LBB0_136
        mov rax, qword[batch+4176]
        cmp rax, qword[media_generation]
        jne kfm2_LBB0_141
        cmp qword[batch+4168], 0
        jne kfm2_LBB0_258
        cmp dword[batch+4156], 0
        jne kfm2_LBB0_258
        mov r14d, dword[batch+4136]
        mov dword[batch+4140], r14d
        mov ebx, dword[ft_used]
        mov esi, ebx
        sub esi, r14d
        setb al
        cmp esi, 17
        setb cl
        or cl, al
        lea r15, [kfm2_L_str_156]
        jne kfm2_LBB0_253
        mov eax, dword[active]
        imul rax, rax, 790576
        add rax, qword[panes]
        mov qword[rbp - 56], rax
        mov rax, qword[transfer]
        mov qword[rbp - 64], rax
        lea rdi, [rax + r14]
        add rdi, 16
        add esi, -16
        mov qword[rbp - 72], rdi
        call ft_name
        mov r13d, eax
        lea eax, [r13 - 4096]
        lea r15, [kfm2_L_str_180]
        cmp eax, -4095
        jb kfm2_LBB0_253
        mov eax, r13d
        and eax, 4088
        add eax, r14d
        add eax, 24
        lea r15, [kfm2_L_str_181]
        cmp eax, ebx
        ja kfm2_LBB0_253
        mov ebx, eax
        mov rax, qword[rbp - 64]
        lea rsi, [rax + 24]
        lea rdi, [ft_source]
        mov rdx, qword[rbp - 72]
        mov ecx, r13d
        call ft_join
        lea r15, [kfm2_L_str_181]
        test eax, eax
        je kfm2_LBB0_253
        lea rdi, [ft_target]
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rbp - 72]
        mov ecx, r13d
        call ft_join
        lea r15, [kfm2_L_str_181]
        test eax, eax
        je kfm2_LBB0_253
        lea rdi, [ft_source]
        lea rsi, [rbp - 192]
        call ft_stat
        lea r15, [kfm2_L_str_182]
        test rax, rax
        jne kfm2_LBB0_253
        mov rcx, qword[rbp - 64]
        add rcx, r14
        mov rax, qword[rbp - 192]
        lea r15, [kfm2_L_str_182]
        cmp rax, qword[rcx]
        jne kfm2_LBB0_253
        mov rdx, rcx
        mov rax, qword[rbp - 184]
        mov ecx, dword[rcx + 12]
        lea r15, [kfm2_L_str_182]
        cmp rax, rcx
        jne kfm2_LBB0_253
        mov ecx, dword[rdx + 8]
        lea r15, [kfm2_L_str_182]
        cmp ecx, dword[rbp - 176]
        jne kfm2_LBB0_253
        test al, 1
        je kfm2_LBB0_101
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea r15, [kfm2_L_str_183]
        je kfm2_LBB0_253
kfm2_LBB0_101:
        lea rdi, [ft_target]
        lea rsi, [rbp - 192]
        call ft_stat
        cmp rax, -3
        je kfm2_LBB0_103
        lea r15, [kfm2_L_str_128]
        test rax, rax
        jne kfm2_LBB0_253
kfm2_LBB0_103:
        mov dword[batch+4140], ebx
        mov eax, dword[batch+8]
        inc eax
        cmp eax, dword[batch+4]
        jne kfm2_LBB0_252
        cmp ebx, dword[ft_used]
        lea r15, [kfm2_L_str_156]
        mov eax, 0
        cmove r15, rax
        jmp kfm2_LBB0_253
kfm2_LBB0_105:
        call nav_pointer
        mov r15, rax
        test r15d, r15d
        sets al
        bt r15, 32
        setae cl
        or cl, al
        cmp cl, 1
        jne kfm2_LBB0_107
        or dword[scroll_pane], -1
kfm2_LBB0_107:
        mov rax, r15
        shr rax, 32
        test r15d, r15d
        sets cl
        bt eax, 9
        setae dl
        or dl, cl
        je kfm2_LBB0_114
        test r15d, r15d
        sets cl
        bt eax, 8
        setae al
        or al, cl
        je kfm2_LBB0_137
        movsxd rax, dword[scroll_pane]
        test rax, rax
        js kfm2_LBB0_72
        imul r13, rax, 790576
        add r13, qword[panes]
        sar r15d, 16
        sub r15d, dword[scroll_grab]
        add r15d, -56
        mov rdi, r13
        call pane_track
        xor esi, esi
        test r15d, r15d
        jle kfm2_LBB0_156
        mov rcx, rax
        shr rcx, 32
        je kfm2_LBB0_156
        cmp r15d, ecx
        jge kfm2_LBB0_155
        imul r15d, edx
        mov eax, ecx
        shr eax, 1
        add eax, r15d
        cdq
        idiv ecx
        mov esi, eax
        jmp kfm2_LBB0_156
kfm2_LBB0_114:
        mov eax, dword[dialog]
        test eax, eax
        je kfm2_LBB0_117
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp eax, 102
        jne kfm2_LBB0_72
        and dword[dialog], 0
kfm2_LBB0_117:
        movzx edi, r15w
        mov ecx, dword[client_width]
        cmp edi, ecx
        setge al
        cmp r15d, 3670016
        setb dl
        or dl, al
        push 1
        pop rax
        mov dword[rbp - 48], eax
        jne kfm2_LBB0_72
        shr r15d, 16
        mov r8d, dword[client_height]
        cmp dword[large_icons], 0
        lea eax, [r8 - 106]
        push 34
        pop rsi
        push 20
        pop rdx
        cmove esi, edx
        cdq
        idiv esi
        neg edx
        lea eax, [r8 + rdx]
        add eax, -50
        push 1
        pop rdx
        mov dword[rbp - 48], edx
        cmp r15d, eax
        jge kfm2_LBB0_72
        shr ecx, 1
        cmp edi, ecx
        mov eax, 0
        cmovae eax, ecx
        mov edx, edi
        sub edx, eax
        cmp edx, 4
        setge al
        lea r8d, [rcx - 18]
        cmp edx, r8d
        setl dl
        and dl, al
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp dl, 1
        jne kfm2_LBB0_72
        xor eax, eax
        cmp edi, ecx
        setae al
        mov dword[active], eax
        mov rbx, qword[panes]
        imul rcx, rax, 790576
        lea eax, [r15 - 56]
        xor edx, edx
        div esi
        mov r13d, eax
        add r13d, dword[rbx + rcx + 4104]
        mov r14d, dword[rbx + rcx + 4096]
        cmp r13d, r14d
        jae kfm2_LBB0_123
        add rbx, rcx
        mov dword[rbx + 4100], r13d
        mov dword[rbp - 48], edi
        call current
        mov edi, dword[rbp - 48]
        test byte[rax + 12], 4
        jne kfm2_LBB0_123
        mov rdi, rbx
        xor esi, esi
        call mark_items
        mov edi, dword[rbp - 48]
        mov r14d, dword[rbx + 4096]
kfm2_LBB0_123:
        xor edx, edx
        cmp r13d, r14d
        setae dl
        mov esi, r15d
        call show_context
kfm2_LBB0_124:
        push 1
        pop rax
        mov dword[rbp - 48], eax
kfm2_LBB0_125:
        lea rbx, [idle_reload.scratch]
        jmp kfm2_LBB0_72
kfm2_LBB0_126:
        lea r14, [scans]
        jmp kfm2_LBB0_335
kfm2_LBB0_127:
        mov rax, qword[batch+16]
        mov ecx, dword[batch+8]
        mov eax, dword[rax + 4*rcx]
        mov ecx, dword[active]
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        imul rax, rax, 24
        mov r8, qword[rax + rdi + 4144]
        mov ecx, dword[rax + rdi + 4152]
        mov dword[rbp - 56], ecx
        movzx r13d, byte[rax + rdi + 4157]
        cmp qword[batch+4168], 0
        jne kfm2_LBB0_259
        cmp dword[batch+4156], 0
        jne kfm2_LBB0_259
        mov qword[rbp - 72], r8
        lea r15, [rax + rdi]
        add r15, 4144
        mov rsi, r15
        call item_path
        test eax, eax
        je kfm2_LBB0_153
        mov rdi, r15
        call source_matches
        test eax, eax
        je kfm2_LBB0_154
        mov eax, dword[batch]
        cmp eax, 5
        mov r8, qword[rbp - 72]
        jne kfm2_LBB0_157
kfm2_LBB0_132:
        cmp byte[batch+32], 0
        lea rdx, [batch+32]
        jne kfm2_LBB0_134
        mov rdx, qword[r15 + 16]
kfm2_LBB0_134:
        mov eax, dword[active]
        xor rax, 1
        imul rsi, rax, 790576
        add rsi, qword[panes]
        lea rbx, [dest_path]
        mov rdi, rbx
        call child_path
        test eax, eax
        je kfm2_LBB0_167
        mov rdi, rbx
        lea rsi, [rbp - 192]
        call ft_stat
        cmp rax, -3
        lea r15, [kfm2_L_str_128]
        mov ecx, 0
        cmove r15, rcx
        test rax, rax
        lea rax, [kfm2_L_str_177]
        cmove r15, rax
        jmp kfm2_LBB0_168
kfm2_LBB0_136:
        xor r13d, r13d
        mov dword[rbp - 56], 0
        xor r8d, r8d
        lea r15, [kfm2_L_str_173]
        jmp kfm2_LBB0_260
kfm2_LBB0_137:
        or dword[scroll_pane], -1
        mov eax, dword[dialog]
        movzx r14d, r15w
        cmp eax, 102
        jne kfm2_LBB0_142
        sub r14d, dword[menu_x]
        shr r15d, 16
        cmp r14d, 216
        setb al
        sub r15d, dword[menu_y]
        setns cl
        and cl, al
        cmp cl, 1
        jne kfm2_LBB0_202
        mov eax, r15d
        xor edx, edx
        push 22
        pop rcx
        div ecx
        cmp eax, dword[command_count]
        jae kfm2_LBB0_202
        mov dword[command_row], eax
        call run_command
        jmp kfm2_LBB0_203
kfm2_LBB0_141:
        xor r13d, r13d
        mov dword[rbp - 56], 0
        xor r8d, r8d
        lea r15, [kfm2_L_str_154]
        jmp kfm2_LBB0_260
kfm2_LBB0_142:
        mov esi, dword[client_width]
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp r14d, esi
        jge kfm2_LBB0_72
        mov r8d, r15d
        shr r8d, 16
        mov ecx, dword[client_height]
        push 1
        pop rdx
        mov dword[rbp - 48], edx
        cmp r8d, ecx
        jge kfm2_LBB0_72
        cmp eax, 13
        ja kfm2_LBB0_182
        mov edx, 15384
        bt edx, eax
        jae kfm2_LBB0_174
        add esi, -576
        mov eax, esi
        cdq
        push -2
        pop rsi
        idiv esi
        mov edi, eax
        add ecx, -192
        mov eax, ecx
        cdq
        idiv esi
        mov r13d, eax
        lea r15d, [rdi + r14]
        add r15d, -16
        cmp r15d, 539
        ja kfm2_LBB0_171
        lea eax, [r8 + r13]
        add eax, -44
        cmp eax, 21
        ja kfm2_LBB0_171
        mov qword[rbp - 48], rdi
        mov qword[rbp - 64], r8
        shr r15d, 3
        mov ebx, dword[view_start]
kfm2_LBB0_149:
        mov dword[caret], ebx
        test r15d, r15d
        je kfm2_LBB0_170
        mov edi, ebx
        lea rax, [prompt]
        cmp byte[rdi + rax], 0
        je kfm2_LBB0_170
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        sub r15d, eax
        jb kfm2_LBB0_170
        mov edi, ebx
        call next_char
        mov ebx, eax
        jmp kfm2_LBB0_149
kfm2_LBB0_153:
        lea r15, [kfm2_L_str_135]
        jmp kfm2_LBB0_169
kfm2_LBB0_154:
        lea r15, [kfm2_L_str_127]
        jmp kfm2_LBB0_169
kfm2_LBB0_155:
        mov esi, edx
kfm2_LBB0_156:
        mov rdi, r13
        call scroll_to
        or dword[rbp - 48], eax
        jmp kfm2_LBB0_72
kfm2_LBB0_157:
        test byte[r15 + 13], 1
        jne kfm2_LBB0_166
        cmp eax, 7
        jne kfm2_LBB0_132
        jmp kfm2_LBB0_259
kfm2_LBB0_166:
        lea r15, [kfm2_L_str_184]
        jmp kfm2_LBB0_260
kfm2_LBB0_167:
        lea r15, [kfm2_L_str_185]
kfm2_LBB0_168:
        lea rbx, [idle_reload.scratch]
kfm2_LBB0_169:
        mov r8, qword[rbp - 72]
        jmp kfm2_LBB0_260
kfm2_LBB0_170:
        mov dword[anchor], ebx
        lea rbx, [idle_reload.scratch]
        mov r8, qword[rbp - 64]
        mov rdi, qword[rbp - 48]
kfm2_LBB0_171:
        add r13d, r8d
        add r13d, -134
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp r13d, 23
        ja kfm2_LBB0_72
        add edi, r14d
        lea eax, [rdi - 336]
        cmp eax, 97
        ja kfm2_LBB0_187
kfm2_LBB0_173:
        push 28
        pop rdi
        xor esi, esi
        call dialog_key
        jmp kfm2_LBB0_203
kfm2_LBB0_174:
        test eax, eax
        je kfm2_LBB0_189
        cmp eax, 2
        jne kfm2_LBB0_182
        add esi, -576
        mov eax, esi
        cdq
        push -2
        pop rdi
        idiv edi
        lea esi, [r14 + rax]
        add esi, -16
        add ecx, -192
        mov eax, ecx
        cdq
        idiv edi
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp esi, 147
        ja kfm2_LBB0_72
        add eax, r8d
        add eax, -41
        mov dword[rbp - 48], ecx
        cmp eax, 119
        ja kfm2_LBB0_72
        movzx eax, al
        mov cl, 24
        div cl
        movzx ecx, al
        add ecx, dword[volume_scroll]
        mov rax, qword[disk_choices]
        neg ecx
kfm2_LBB0_179:
        test ecx, ecx
        je kfm2_LBB0_210
        test rax, rax
        je kfm2_LBB0_210
        lea rdx, [rax - 1]
        and rax, rdx
        inc ecx
        jmp kfm2_LBB0_179
kfm2_LBB0_182:
        cmp eax, 101
        je kfm2_LBB0_196
        push 1
        pop rdx
        mov dword[rbp - 48], edx
        cmp eax, 100
        jne kfm2_LBB0_72
        add esi, -576
        mov eax, esi
        cdq
        push -2
        pop rdi
        idiv edi
        mov esi, eax
        add ecx, -192
        mov eax, ecx
        cdq
        idiv edi
        lea ecx, [rsi + r14]
        add ecx, -16
        cmp ecx, 543
        ja kfm2_LBB0_212
        lea ecx, [rax + r8]
        add ecx, -41
        cmp ecx, 77
        ja kfm2_LBB0_212
        movzx eax, cl
        mov cl, 26
        div cl
        movzx ecx, al
        mov dword[choice], ecx
        push 1
        pop rdx
        mov eax, edx
        shl eax, cl
        xor dword[pending], eax
        mov dword[rbp - 48], edx
        jmp kfm2_LBB0_72
kfm2_LBB0_187:
        add edi, -446
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp edi, 109
        ja kfm2_LBB0_72
        push 1
        pop rbx
        mov edi, ebx
        xor esi, esi
        call dialog_key
        mov dword[rbp - 48], ebx
        jmp kfm2_LBB0_125
kfm2_LBB0_189:
        cmp r15d, 3670016
        jb kfm2_LBB0_204
        lea eax, [rcx - 106]
        cmp dword[large_icons], 0
        push 34
        pop r13
        push 20
        pop rdx
        cmove r13d, edx
        cdq
        idiv r13d
        mov edi, ecx
        sub edi, edx
        add edi, -50
        cmp r8d, edi
        jge kfm2_LBB0_204
        mov dword[rbp - 104], eax
        shr esi, 1
        xor ecx, ecx
        cmp r14d, esi
        setae cl
        mov eax, 0
        cmovae eax, esi
        sub r14d, eax
        mov dword[active], ecx
        mov qword[rbp - 96], rcx
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        mov qword[rbp - 56], rdi
        mov qword[rbp - 64], r8
        mov r15, rsi
        call pane_track
        mov rdi, qword[rbp - 64]
        cmp r14d, 4
        setge cl
        lea esi, [r15 - 4]
        cmp r14d, esi
        setl sil
        and sil, cl
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp sil, 1
        jne kfm2_LBB0_72
        add r15d, -18
        cmp r14d, r15d
        jge kfm2_LBB0_230
        add edi, -56
        mov eax, edi
        xor edx, edx
        div r13d
        mov r13d, eax
        mov rcx, qword[rbp - 56]
        add r13d, dword[rcx + 4104]
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp r13d, dword[rcx + 4096]
        jae kfm2_LBB0_72
        call kfm_modifiers
        mov r14, qword[rbp - 56]
        mov ebx, dword[r14 + 4100]
        test al, 3
        je kfm2_LBB0_247
        mov rdi, r14
        mov esi, ebx
        mov edx, r13d
        call toggle_range
        jmp kfm2_LBB0_435
kfm2_LBB0_196:
        push -1
        pop rax
        cmp r15d, 2031616
        jb kfm2_LBB0_198
        add r8d, -31
        mov eax, r8d
        xor edx, edx
        push 20
        pop rcx
        div ecx
kfm2_LBB0_198:
        shr esi, 1
        mov ecx, dword[active]
        imul ecx, esi
        add ecx, 118
        cmp r14d, ecx
        jl kfm2_LBB0_202
        add ecx, esi
        add ecx, -122
        cmp r14d, ecx
        setl cl
        cmp eax, 8
        setb dl
        and dl, cl
        cmp dl, 1
        jne kfm2_LBB0_202
        add eax, dword[first_parent]
        cmp eax, dword[parents]
        jae kfm2_LBB0_202
        mov dword[choice], eax
        call choose_parent
        jmp kfm2_LBB0_203
kfm2_LBB0_202:
        and dword[dialog], 0
kfm2_LBB0_203:
        push 1
        pop rax
kfm2_LBB0_221:
        mov dword[rbp - 48], eax
        jmp kfm2_LBB0_72
kfm2_LBB0_204:
        and qword[last_click], 0
        lea eax, [rcx - 19]
        cmp r8d, eax
        setge al
        add ecx, -2
        cmp r8d, ecx
        setl cl
        and cl, al
        cmp cl, 1
        jne kfm2_LBB0_215
        push 1
        pop rax
        mov ebx, eax
kfm2_LBB0_206:
        cmp ebx, 11
        je kfm2_LBB0_124
        lea edi, [rbx - 1]
        call function_x
        cmp r14d, eax
        jl kfm2_LBB0_209
        mov edi, ebx
        call function_x
        cmp r14d, eax
        jl kfm2_LBB0_222
kfm2_LBB0_209:
        inc ebx
        jmp kfm2_LBB0_206
kfm2_LBB0_210:
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        test rax, rax
        je kfm2_LBB0_72
        bsf rax, rax
        mov dword[volume_choice], eax
        jmp kfm2_LBB0_173
kfm2_LBB0_212:
        add eax, r8d
        add eax, -134
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp eax, 25
        ja kfm2_LBB0_72
        add esi, r14d
        lea eax, [rsi - 216]
        cmp eax, 147
        ja kfm2_LBB0_219
        call save_settings
        jmp kfm2_LBB0_203
kfm2_LBB0_215:
        shr esi, 1
        xor edi, edi
        cmp r14d, esi
        setae al
        mov ecx, 0
        cmovae ecx, esi
        mov r8d, r14d
        sub r8d, ecx
        cmp r8d, 4
        setge cl
        lea edx, [rsi - 4]
        mov dword[rbp - 64], r8d
        cmp r8d, edx
        setl dl
        and dl, cl
        push 1
        pop rcx
        mov dword[rbp - 48], ecx
        cmp dl, 1
        jne kfm2_LBB0_72
        mov dil, al
        lea eax, [r15 - 589824]
        cmp eax, 1441791
        ja kfm2_LBB0_223
        mov dword[active], edi
        mov ecx, dword[rbp - 64]
        cmp ecx, 113
        ja kfm2_LBB0_234
        call choose_disk
        jmp kfm2_LBB0_203
kfm2_LBB0_219:
        add esi, -382
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp esi, 152
        ja kfm2_LBB0_72
        and dword[dialog], 0
        jmp kfm2_LBB0_221
kfm2_LBB0_222:
        mov edi, ebx
        call function_key
        jmp kfm2_LBB0_124
kfm2_LBB0_223:
        lea eax, [r15 - 2228224]
        mov dword[rbp - 48], ecx
        cmp eax, 1310719
        ja kfm2_LBB0_72
        add dword[rbp - 64], -4
        xor eax, eax
        cmp r14d, esi
        setae al
        mov dword[active], edi
        imul rbx, rax, 790576
        add rbx, qword[panes]
        xor r15d, r15d
kfm2_LBB0_225:
        cmp r15d, 4
        je kfm2_LBB0_124
        mov edi, r15d
        call field_x
        lea r13d, [r15 + 1]
        mov r14d, dword[rbp - 64]
        cmp r14d, eax
        jl kfm2_LBB0_229
        mov edi, r13d
        call field_x
        cmp r14d, eax
        jge kfm2_LBB0_229
        mov rdi, rbx
        mov esi, r15d
        call sort_column
kfm2_LBB0_229:
        mov r15d, r13d
        jmp kfm2_LBB0_225
kfm2_LBB0_230:
        mov dword[rbp - 48], ecx
        test edx, edx
        je kfm2_LBB0_72
        shr rdx, 32
        sub edi, edx
        add edi, -56
        js kfm2_LBB0_245
        cmp edi, eax
        jge kfm2_LBB0_245
        mov rax, qword[rbp - 96]
        mov dword[scroll_pane], eax
        mov dword[scroll_grab], edi
        jmp kfm2_LBB0_246
kfm2_LBB0_234:
        push 1
        pop rax
        mov dword[rbp - 48], eax
        cmp ecx, 118
        jb kfm2_LBB0_72
        xor eax, eax
        cmp r14d, esi
        setae al
        mov rbx, qword[panes]
        imul r14, rax, 790576
        lea rdi, [rbx + r14]
        mov esi, 4096
        call ft_length
        and dword[parents], 0
        lea rcx, [rbx + r14]
        dec rcx
        mov edx, dword[rcx + 4117]
        xor esi, esi
kfm2_LBB0_236:
        cmp eax, edx
        jbe kfm2_LBB0_243
        cmp rsi, 2048
        ja kfm2_LBB0_243
        mov r8d, eax
        inc eax
kfm2_LBB0_239:
        mov rdi, r8
        cmp r8, rdx
        jbe kfm2_LBB0_241
        lea r8, [rdi - 1]
        dec eax
        cmp byte[rcx + rdi], 47
        jne kfm2_LBB0_239
        jmp kfm2_LBB0_242
kfm2_LBB0_241:
        mov eax, edx
kfm2_LBB0_242:
        cmp rdx, rdi
        sbb eax, 0
        lea rdi, [ends]
        mov dword[rdi + 4*rsi], eax
        inc rsi
        mov dword[parents], esi
        jmp kfm2_LBB0_236
kfm2_LBB0_243:
        push 1
        pop rax
        mov dword[rbp - 48], eax
        test rsi, rsi
        lea rbx, [idle_reload.scratch]
        je kfm2_LBB0_72
        and dword[choice], 0
        and dword[first_parent], 0
        mov dword[dialog], 101
        jmp kfm2_LBB0_221
kfm2_LBB0_245:
        mov eax, dword[rbp - 104]
        mov esi, eax
        neg esi
        test edi, edi
        cmovns esi, eax
        mov rdi, qword[rbp - 56]
        add esi, dword[rdi + 4104]
        call scroll_to
kfm2_LBB0_246:
        and qword[last_click], 0
        jmp kfm2_LBB0_203
kfm2_LBB0_247:
        test al, 4
        jne kfm2_LBB0_431
        mov dword[r14 + 4100], r13d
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
        jne kfm2_LBB0_436
        cmp dword[clicked_pane], ecx
        jne kfm2_LBB0_436
        cmp dword[clicked_row], r13d
        jne kfm2_LBB0_436
        and qword[last_click], 0
        xor edi, edi
        call open_item
        jmp kfm2_LBB0_124
kfm2_LBB0_252:
        xor r15d, r15d
kfm2_LBB0_253:
        test r15, r15
        jne kfm2_LBB0_256
        cmp dword[batch+12], 0
        je kfm2_LBB0_256
        lea rdi, [source_path]
        lea rsi, [ft_source]
        call ft_append
        lea rdi, [dest_path]
        lea rsi, [ft_target]
        call ft_append
        lea r14, [scans]
        lea rbx, [idle_reload.scratch]
        jmp kfm2_LBB0_258
kfm2_LBB0_256:
        test r15, r15
        lea r14, [scans]
        lea rbx, [idle_reload.scratch]
        je kfm2_LBB0_258
        xor r13d, r13d
        mov dword[rbp - 56], 0
        xor r8d, r8d
        jmp kfm2_LBB0_260
kfm2_LBB0_258:
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        mov r8, qword[rcx + rax]
        mov edx, dword[rcx + rax + 8]
        mov dword[rbp - 56], edx
        mov r13d, dword[rcx + rax + 12]
kfm2_LBB0_259:
        xor r15d, r15d
kfm2_LBB0_260:
        mov eax, dword[batch+12]
        mov qword[rbp - 64], r13
        and r13d, 16
        test r15, r15
        jne kfm2_LBB0_274
        test eax, eax
        lea r9, [dest_path]
        je kfm2_LBB0_276
        test r13d, r13d
        je kfm2_LBB0_276
        mov eax, dword[batch+4156]
        mov r14d, dword[batch]
        mov ecx, r14d
        xor ecx, 6
        or ecx, eax
        jne kfm2_LBB0_266
        mov qword[rbp - 72], r8
        call cross_volume
        test eax, eax
        je kfm2_LBB0_275
        mov r14d, dword[batch]
        mov eax, dword[batch+4156]
        lea r9, [dest_path]
kfm2_LBB0_266:
        xor edi, edi
        cmp r14d, 6
        setne dil
        add edi, 29
        cmp r14d, 5
        push 26
        pop rcx
        cmove edi, ecx
        cmp edi, 30
        mov r15, r9
        mov ecx, 0
        cmove r15, rcx
        mov rcx, qword[batch+4176]
        test eax, eax
        je kfm2_LBB0_268
        push 27
        pop rdi
        xor esi, esi
        xor edx, edx
        jmp kfm2_LBB0_269
kfm2_LBB0_268:
        lea rsi, [source_path]
        mov rdx, r15
kfm2_LBB0_269:
        call kfm_mutate
        mov r13, qword[rbp - 88]
        mov ecx, dword[batch+4156]
        test ecx, ecx
        jne kfm2_LBB0_272
        cmp rax, -16
        jne kfm2_LBB0_272
        xor eax, eax
        cmp dword[batch+4160], 0
        sete al
        mov dword[batch+4160], 1
        lea r14, [scans]
        jmp kfm2_LBB0_333
kfm2_LBB0_272:
        test rax, rax
        jle kfm2_LBB0_290
        dec rax
        cmp dword[batch+4160], 0
        mov qword[batch+4156], 1
        mov qword[batch+4144], rax
        push 1
        pop rax
        lea r14, [scans]
        mov r15d, dword[rbp - 48]
        jne kfm2_LBB0_334
        jmp kfm2_LBB0_319
kfm2_LBB0_274:
        lea r9, [dest_path]
        jmp kfm2_LBB0_276
kfm2_LBB0_275:
        mov eax, dword[batch+12]
        lea r9, [dest_path]
        lea r14, [scans]
        mov r8, qword[rbp - 72]
kfm2_LBB0_276:
        test r15, r15
        jne kfm2_LBB0_307
        test eax, eax
        je kfm2_LBB0_307
        test r13d, r13d
        jne kfm2_LBB0_307
        cmp r8, 16385
        jb kfm2_LBB0_307
        mov rsi, qword[batch+4168]
        test rsi, rsi
        setne al
        mov ecx, dword[batch]
        cmp ecx, 5
        sete dl
        or dl, al
        jne kfm2_LBB0_284
        push 1
        pop rax
        cmp ecx, 6
        jne kfm2_LBB0_307
        mov qword[rbp - 72], r8
        call cross_volume
        test eax, eax
        je kfm2_LBB0_306
        mov rsi, qword[batch+4168]
        mov r8, qword[rbp - 72]
kfm2_LBB0_284:
        test rsi, rsi
        je kfm2_LBB0_298
kfm2_LBB0_285:
        mov qword[rbp - 72], r8
        mov r13, r8
        sub r13, qword[batch+4144]
        mov eax, 16384
        cmp r13, rax
        cmovae r13, rax
        dec rsi
        push 5
        pop rdi
        lea rdx, [read_buffer]
        mov rcx, r13
        xor r8d, r8d
        call native_call
        lea r15, [kfm2_L_str_189]
        test rax, rax
        jle kfm2_LBB0_327
        lea r15, [kfm2_L_str_189]
        cmp rax, r13
        ja kfm2_LBB0_327
        mov rcx, qword[batch+4176]
        push 7
        pop rdi
        lea rsi, [read_buffer]
        mov rdx, rax
        mov r13, rax
        call kfm_stream
        lea r15, [kfm2_L_str_190]
        test rax, rax
        jne kfm2_LBB0_327
        mov rax, r13
        add rax, qword[batch+4144]
        mov qword[batch+4144], rax
        cmp rax, qword[rbp - 72]
        jae kfm2_LBB0_326
kfm2_LBB0_289:
        xor r15d, r15d
        jmp kfm2_LBB0_327
kfm2_LBB0_290:
        test ecx, ecx
        jne kfm2_LBB0_293
        cmp rax, -6
        jne kfm2_LBB0_293
        cmp r14d, 6
        push 10
        pop rdi
        push 3
        pop rax
        cmove edi, eax
        cmp r14d, 5
        push 4
        pop rax
        cmove edi, eax
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        mov rdx, r15
        call kfm_mutate
kfm2_LBB0_293:
        lea rcx, [rax + 15]
        cmp rcx, 1
        ja kfm2_LBB0_302
        cmp rax, -14
        mov dword[batch+4152], 1
        lea r15, [kfm2_L_str_175]
        lea rcx, [kfm2_L_str_174]
        cmove r15, rcx
        lea r14, [scans]
kfm2_LBB0_295:
        and dword[batch+4160], 0
        test rax, rax
        je kfm2_LBB0_297
        cmp dword[batch+4152], 0
        je kfm2_LBB0_330
kfm2_LBB0_297:
        and dword[batch+4156], 0
        and qword[batch+4144], 0
        jmp kfm2_LBB0_330
kfm2_LBB0_298:
        mov rax, r8
        shr rax, 32
        lea r15, [kfm2_L_str_186]
        jne kfm2_LBB0_327
        mov r13, r8
        push 4
        pop rdi
        lea rsi, [source_path]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r15, [kfm2_L_str_187]
        test rax, rax
        js kfm2_LBB0_327
        mov r15, rax
        mov rcx, qword[batch+4176]
        push 6
        pop rdi
        lea rsi, [dest_path]
        push 1
        pop rdx
        call kfm_stream
        test rax, rax
        je kfm2_LBB0_421
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r15, [kfm2_L_str_188]
        jmp kfm2_LBB0_327
kfm2_LBB0_302:
        lea r15, [kfm2_L_str_176]
        cmp rax, -12
        lea r14, [scans]
        je kfm2_LBB0_295
        test rax, rax
        je kfm2_LBB0_419
        cmp rax, -4
        jne kfm2_LBB0_420
        lea r15, [kfm2_L_str_177]
        jmp kfm2_LBB0_295
kfm2_LBB0_306:
        mov eax, dword[batch+12]
        lea r9, [dest_path]
kfm2_LBB0_307:
        test r15, r15
        jne kfm2_LBB0_330
        test eax, eax
        je kfm2_LBB0_330
        mov eax, dword[batch]
        push 4
        pop rdi
        cmp eax, 5
        je kfm2_LBB0_313
        cmp eax, 6
        jne kfm2_LBB0_312
        push 3
        pop rdi
        jmp kfm2_LBB0_313
kfm2_LBB0_312:
        shr r13d, 1
        or r13d, 2
        mov edi, r13d
kfm2_LBB0_313:
        cmp eax, 7
        mov rdx, r9
        mov eax, 0
        cmove rdx, rax
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        call kfm_mutate
        cmp rax, -4
        lea r15, [kfm2_L_str_179]
        lea rcx, [kfm2_L_str_177]
        cmove r15, rcx
        test rax, rax
        jne kfm2_LBB0_331
kfm2_LBB0_314:
        mov eax, dword[batch+4128]
        test eax, eax
        je kfm2_LBB0_316
        mov ecx, dword[batch+4140]
        mov dword[batch+4136], ecx
kfm2_LBB0_316:
        mov ecx, dword[batch+8]
        inc ecx
        mov dword[batch+8], ecx
        cmp ecx, dword[batch+4]
        mov r13, qword[rbp - 88]
        mov r15d, dword[rbp - 48]
        jne kfm2_LBB0_319
        cmp dword[batch+4132], 0
        je kfm2_LBB0_320
        mov dword[dialog], 9
        jmp kfm2_LBB0_325
kfm2_LBB0_319:
        call repaint_due
        jmp kfm2_LBB0_334
kfm2_LBB0_320:
        cmp dword[batch+12], 0
        je kfm2_LBB0_322
        xor edi, edi
        call end_batch
        jmp kfm2_LBB0_325
kfm2_LBB0_322:
        test eax, eax
        je kfm2_LBB0_324
        mov rax, qword[transfer]
        mov eax, dword[rax + 20]
        mov dword[batch+4136], eax
kfm2_LBB0_324:
        mov rax, 4294967296
        mov qword[batch+8], rax
        call clock_ticks
        mov qword[batch+4184], rax
kfm2_LBB0_325:
        push 1
        pop rax
        jmp kfm2_LBB0_334
kfm2_LBB0_326:
        mov rsi, qword[batch+4168]
        dec rsi
        push 5
        pop rdi
        lea rdx, [read_buffer]
        push 1
        pop rcx
        xor r8d, r8d
        call native_call
        lea r15, [kfm2_L_str_191]
        test rax, rax
        je kfm2_LBB0_422
kfm2_LBB0_327:
        test r15, r15
        jne kfm2_LBB0_330
        cmp qword[batch+4168], 0
        je kfm2_LBB0_330
        call repaint_due
        jmp kfm2_LBB0_332
kfm2_LBB0_330:
        test r15, r15
        je kfm2_LBB0_314
kfm2_LBB0_331:
        mov rdi, r15
        call end_batch
        push 1
        pop rax
kfm2_LBB0_332:
        mov r13, qword[rbp - 88]
kfm2_LBB0_333:
        mov r15d, dword[rbp - 48]
kfm2_LBB0_334:
        or r15d, eax
kfm2_LBB0_335:
        cmp dword[info], 0
        je kfm2_LBB0_337
        call advance_info
        or r15d, eax
kfm2_LBB0_337:
        call clock_ticks
        mov qword[rbp - 112], rax
        test r13, r13
        jne kfm2_LBB0_413
        test r15d, r15d
        jne kfm2_LBB0_413
        cmp dword[dialog], 0
        jne kfm2_LBB0_413
        cmp dword[scroll_pane], 0
        jns kfm2_LBB0_413
        cmp qword[worker_pid], 0
        jne kfm2_LBB0_413
        mov rax, qword[scans+4112]
        or rax, qword[scans]
        sete byte[rbp - 77]
        jne kfm2_LBB0_344
        mov rax, qword[rbp - 112]
        sub rax, qword[idle_refresh.last]
        cmp rax, 150
        jb kfm2_LBB0_18
kfm2_LBB0_344:
        xor r13d, r13d
        lea rax, [scans+12]
        mov qword[rbp - 104], rax
        xor ecx, ecx
kfm2_LBB0_345:
        cmp r13, 2
        je kfm2_LBB0_417
        cmp byte[rbp - 77], 0
        je kfm2_LBB0_349
        imul rax, r13, 4112
        lea rdx, [r14 + rax]
        imul r15, r13, 790576
        add r15, qword[panes]
        cmp qword[rax + r14], 0
        je kfm2_LBB0_377
        mov dword[rbp - 76], ecx
        jmp kfm2_LBB0_351
kfm2_LBB0_349:
        imul rdx, r13, 4112
        cmp qword[rdx + r14], 0
        je kfm2_LBB0_401
        mov dword[rbp - 76], ecx
        add rdx, r14
        imul r15, r13, 790576
        add r15, qword[panes]
kfm2_LBB0_351:
        lea rax, [r15 + 4144]
        mov qword[rbp - 88], rax
        imul rcx, r13, 4112
        mov qword[rbp - 72], rcx
        lea rax, [rcx + r14]
        add rax, 8
        mov qword[rbp - 64], rax
        xor eax, eax
        mov qword[rbp - 48], r15
        mov qword[rbp - 56], r13
        mov qword[rbp - 96], rdx
kfm2_LBB0_352:
        cmp eax, 8
        je kfm2_LBB0_409
        mov dword[rbp - 116], eax
        mov rdx, qword[rdx]
        dec rdx
        mov r8d, 16384
        push 13
        pop rdi
        push 105
        pop rsi
        lea rcx, [read_buffer]
        call native_call
        mov r12, rax
        dec rax
        cmp rax, 16383
        ja kfm2_LBB0_408
        mov eax, r12d
        and eax, 1023
        jne kfm2_LBB0_408
        shr r12, 10
        lea r13, [read_buffer+32]
kfm2_LBB0_356:
        sub r12, 1
        jb kfm2_LBB0_366
        mov qword[rbp - 176], r13
        cmp byte[r13], 0
        je kfm2_LBB0_359
        mov rdi, r13
        mov esi, 984
        call ft_length
        cmp eax, 984
        jne kfm2_LBB0_360
        jmp kfm2_LBB0_367
kfm2_LBB0_359:
        lea rsi, [r13 - 16]
        lea rbx, [rbp - 205]
        mov rdi, rbx
        call alias_name
        mov qword[rbp - 176], rbx
kfm2_LBB0_360:
        mov r15b, byte[r13 - 32]
        mov eax, r15d
        shr al, 4
        and al, 1
        mov byte[rbp - 180], al
        mov rbx, qword[r13 - 24]
        mov qword[rbp - 192], rbx
        mov r14d, dword[r13 - 4]
        mov dword[rbp - 184], r14d
        mov rdi, qword[rbp - 48]
        lea rsi, [rbp - 192]
        call idle_find
        test rax, rax
        je kfm2_LBB0_367
        cmp qword[rax], rbx
        jne kfm2_LBB0_367
        cmp dword[rax + 8], r14d
        jne kfm2_LBB0_367
        cmp byte[rax + 13], r15b
        jne kfm2_LBB0_367
        sub rax, qword[rbp - 88]
        cqo
        push 24
        pop rcx
        idiv rcx
        mov ecx, eax
        and cl, 7
        push 1
        pop rdx
        shl edx, cl
        mov ecx, eax
        shr ecx, 3
        lea rsi, [scans]
        mov rdi, qword[rbp - 72]
        add rdi, rsi
        movzx esi, byte[rcx + rdi + 12]
        and eax, 7
        bt esi, eax
        jb kfm2_LBB0_367
        lea rax, [rcx + rdi]
        add rax, 12
        or dl, sil
        mov byte[rax], dl
        mov rax, qword[rbp - 64]
        inc dword[rax]
        add r13, 1024
        mov r15, qword[rbp - 48]
        jmp kfm2_LBB0_356
kfm2_LBB0_366:
        mov eax, dword[rbp - 116]
        inc eax
        lea r14, [scans]
        lea rbx, [idle_reload.scratch]
        mov r13, qword[rbp - 56]
        mov rdx, qword[rbp - 96]
        jmp kfm2_LBB0_352
kfm2_LBB0_367:
        mov rdi, qword[rbp - 96]
        call idle_close
        lea rbx, [idle_reload.scratch]
        push 8
        pop r12
        mov r13, qword[rbp - 56]
        mov r15, qword[rbp - 48]
kfm2_LBB0_368:
        mov rdi, rbx
        mov esi, 4096
        mov rdx, r15
        call copy_text
        mov eax, dword[r15 + 4116]
        mov dword[idle_reload.scratch+4116], eax
        mov rax, qword[r15 + 4108]
        mov qword[idle_reload.scratch+4108], rax
        mov rdi, rbx
        call load_pane
        mov byte[idle_reload.scratch], 0
        mov eax, dword[idle_reload.scratch+4124]
        or eax, dword[idle_reload.scratch+4120]
        jne kfm2_LBB0_374
        mov eax, dword[r15 + 4100]
        cmp dword[r15 + 4096], 0
        mov qword[rbp - 88], rax
        je kfm2_LBB0_382
        imul r15, rax, 24
        mov r12d, dword[idle_reload.scratch+4096]
        lea r14, [idle_reload.scratch+4160]
        xor r13d, r13d
kfm2_LBB0_371:
        cmp r12, r13
        je kfm2_LBB0_381
        mov rax, qword[rbp - 48]
        mov rdi, qword[rax + r15 + 4160]
        mov rsi, qword[r14]
        call exact_name
        test eax, eax
        jne kfm2_LBB0_380
        inc r13
        add r14, 24
        jmp kfm2_LBB0_371
kfm2_LBB0_374:
        mov rdi, rbx
        mov ebx, r12d
        call release_names
        and dword[idle_reload.scratch+4096], 0
        call trim_names
kfm2_LBB0_375:
        lea r14, [scans]
kfm2_LBB0_376:
        mov ecx, dword[rbp - 76]
        jmp kfm2_LBB0_379
kfm2_LBB0_377:
        cmp dword[r15 + 4124], 0
        je kfm2_LBB0_402
        mov ebx, r12d
kfm2_LBB0_379:
        xor r12d, r12d
        jmp kfm2_LBB0_400
kfm2_LBB0_380:
        mov qword[rbp - 88], r13
kfm2_LBB0_381:
        mov r13, qword[rbp - 56]
        mov r15, qword[rbp - 48]
kfm2_LBB0_382:
        mov rdi, r15
        call marked_count
        test eax, eax
        lea r14, [scans]
        je kfm2_LBB0_389
        mov rdi, qword[rbp - 48]
        and dword[rdi + 4108], 0
        call arrange
        mov r12d, dword[idle_reload.scratch+4096]
        lea r15, [idle_reload.scratch+4144]
kfm2_LBB0_384:
        sub r12, 1
        jb kfm2_LBB0_389
        mov rdi, qword[rbp - 48]
        mov rsi, r15
        call idle_find
        test rax, rax
        je kfm2_LBB0_388
        test byte[rax + 12], 4
        je kfm2_LBB0_388
        or byte[r15 + 12], 4
kfm2_LBB0_388:
        add r15, 24
        jmp kfm2_LBB0_384
kfm2_LBB0_389:
        mov r15, qword[rbp - 48]
        mov rdi, r15
        call release_names
        mov ecx, dword[name_blocks]
        lea rax, [r15 + 4128]
        shl rcx, 3
        xor edx, edx
        lea rsi, [name_owner]
        lea rdi, [idle_reload.scratch+4128]
        push 8
        pop r12
kfm2_LBB0_390:
        cmp rcx, rdx
        je kfm2_LBB0_394
        cmp qword[rdx + rsi], rdi
        jne kfm2_LBB0_393
        mov qword[rdx + rsi], rax
kfm2_LBB0_393:
        add rdx, 8
        jmp kfm2_LBB0_390
kfm2_LBB0_394:
        movups xmm0, dqword[idle_reload.scratch+4128]
        movups dqword[rax], xmm0
        and dword[idle_reload.scratch+4136], 0
        mov eax, dword[idle_reload.scratch+4096]
        mov dword[r15 + 4096], eax
        mov ecx, dword[idle_reload.scratch+4108]
        mov dword[r15 + 4108], ecx
        and qword[r15 + 4120], 0
        imul rax, rax, 24
        xor ecx, ecx
kfm2_LBB0_395:
        cmp rax, rcx
        je kfm2_LBB0_397
        mov rdx, qword[rcx + rbx + 4160]
        mov qword[r15 + rcx + 4160], rdx
        movups xmm0, dqword[rcx + rbx + 4144]
        movups dqword[r15 + rcx + 4144], xmm0
        add rcx, 24
        jmp kfm2_LBB0_395
kfm2_LBB0_397:
        mov ebx, r12d
        and dword[idle_reload.scratch+4096], 0
        mov eax, dword[r15 + 4096]
        test eax, eax
        mov rcx, qword[rbp - 88]
        cmove ecx, eax
        mov dword[r15 + 4100], ecx
        mov rdi, r15
        call pane_track
        cmp dword[r15 + 4104], edx
        jbe kfm2_LBB0_399
        mov dword[r15 + 4104], edx
kfm2_LBB0_399:
        mov rdi, r15
        xor esi, esi
        call move_selection
        call trim_names
        and qword[last_click], 0
        push 1
        pop rax
        mov r12d, eax
        mov ecx, dword[rbp - 76]
kfm2_LBB0_400:
        or ecx, r12d
        mov r12d, ebx
        lea rbx, [idle_reload.scratch]
kfm2_LBB0_401:
        inc r13
        add qword[rbp - 104], 4112
        jmp kfm2_LBB0_345
kfm2_LBB0_402:
        mov ebx, r12d
        cmp byte[r15], 0
        je kfm2_LBB0_379
        cmp dword[r15 + 4112], 47
        mov r12d, 0
        ja kfm2_LBB0_400
        xor r12d, r12d
        mov qword[rbp - 96], rdx
        push 4
        pop rdi
        mov rsi, r15
        xor edx, edx
        mov dword[rbp - 76], ecx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdx, qword[rbp - 96]
        mov ecx, dword[rbp - 76]
        test rax, rax
        js kfm2_LBB0_400
        inc rax
        mov qword[rdx], rax
        mov eax, dword[r15 + 4116]
        xor ecx, ecx
        cmp byte[r15 + rax], 0
        setne cl
        mov dword[rdx + 8], ecx
        xor eax, eax
        lea rbx, [idle_reload.scratch]
kfm2_LBB0_406:
        mov ecx, dword[r15 + 4096]
        add ecx, 7
        shr ecx, 3
        cmp rax, rcx
        jae kfm2_LBB0_351
        mov rcx, qword[rbp - 104]
        mov byte[rcx + rax], 0
        inc rax
        jmp kfm2_LBB0_406
kfm2_LBB0_408:
        mov rdi, qword[rbp - 96]
        call idle_close
        test r12, r12
        je kfm2_LBB0_410
kfm2_LBB0_409:
        push 8
        pop rbx
        jmp kfm2_LBB0_376
kfm2_LBB0_410:
        cmp dword[r15 + 4120], 0
        push 8
        pop r12
        jne kfm2_LBB0_368
        mov rax, qword[rbp - 64]
        mov eax, dword[rax]
        cmp eax, dword[r15 + 4096]
        jne kfm2_LBB0_368
        mov ebx, r12d
        jmp kfm2_LBB0_375
kfm2_LBB0_413:
        xor ebx, ebx
kfm2_LBB0_414:
        cmp rbx, 8224
        je kfm2_LBB0_416
        lea rdi, [r14 + rbx]
        call idle_close
        add rbx, 4112
        jmp kfm2_LBB0_414
kfm2_LBB0_416:
        mov rax, qword[rbp - 112]
        mov qword[idle_refresh.last], rax
        test r15d, r15d
        lea rbx, [idle_reload.scratch]
        je kfm2_LBB0_18
        jmp kfm2_LBB0_418
kfm2_LBB0_417:
        mov rax, qword[rbp - 112]
        mov qword[idle_refresh.last], rax
        test ecx, ecx
        je kfm2_LBB0_18
kfm2_LBB0_418:
        call paint
        jmp kfm2_LBB0_18
kfm2_LBB0_419:
        xor r15d, r15d
        jmp kfm2_LBB0_295
kfm2_LBB0_420:
        lea r15, [kfm2_L_str_178]
        jmp kfm2_LBB0_295
kfm2_LBB0_421:
        mov rsi, r15
        inc rsi
        mov qword[batch+4168], rsi
        mov r8, r13
        jmp kfm2_LBB0_285
kfm2_LBB0_422:
        mov eax, dword[rbp - 56]
        shl rax, 8
        mov edx, dword[rbp - 64]
        or rdx, rax
        cmp dword[batch], 6
        jne kfm2_LBB0_426
        mov rax, qword[batch+4168]
        dec rax
        mov rcx, qword[batch+4176]
        lea rdi, [source_path]
        mov rsi, rdx
        mov rdx, rax
        call kfm_move_stream
        lea r15, [kfm2_L_str_177]
        cmp rax, -4
        je kfm2_LBB0_327
        cmp rax, -12
        jne kfm2_LBB0_429
        lea r15, [kfm2_L_str_192]
        jmp kfm2_LBB0_327
kfm2_LBB0_426:
        mov rcx, qword[batch+4176]
        push 24
        pop rdi
        lea rsi, [source_path]
        call kfm_stream
        test rax, rax
        je kfm2_LBB0_428
        cmp rax, -4
        lea r15, [kfm2_L_str_194]
        lea rax, [kfm2_L_str_177]
        cmove r15, rax
        jmp kfm2_LBB0_327
kfm2_LBB0_428:
        xor edi, edi
        call close_stream
        jmp kfm2_LBB0_289
kfm2_LBB0_429:
        lea r15, [kfm2_L_str_193]
        test rax, rax
        js kfm2_LBB0_327
        and qword[batch+4168], 0
        and qword[batch+4144], 0
        xor ecx, ecx
        test rax, rax
        setne cl
        mov dword[batch+4152], ecx
        lea rcx, [kfm2_L_str_174]
        cmovne rax, rcx
        mov r15, rax
        jmp kfm2_LBB0_327
kfm2_LBB0_431:
        cmp r13d, ebx
        je kfm2_LBB0_434
        mov rdi, r14
        call marked_count
        test eax, eax
        jne kfm2_LBB0_434
        mov rdi, r14
        mov esi, ebx
        call toggle_item
kfm2_LBB0_434:
        mov rdi, r14
        mov esi, r13d
        call toggle_item
kfm2_LBB0_435:
        mov dword[r14 + 4100], r13d
        and qword[last_click], 0
        and qword[status], 0
        jmp kfm2_LBB0_124
kfm2_LBB0_436:
        mov dword[clicked_pane], ecx
        mov dword[clicked_row], r13d
        mov qword[last_click], rax
        jmp kfm2_LBB0_124
kfm2_LBB0_437:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB0_438:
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
        call release_names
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
        mov qword[rbp - 48], rax
        test rax, rax
        js kfm2_LBB7_42
        mov eax, dword[rbx + 4116]
        cmp byte[rbx + rax], 0
        je kfm2_LBB7_3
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
kfm2_LBB7_3:
        lea rax, [rbx + 4128]
        mov qword[rbp - 56], rax
        lea rax, [rbx + 4144]
        mov qword[rbp - 64], rax
        lea r14, [read_buffer]
        push 13
        pop r15
        push 105
        pop r12
        mov qword[rbp - 72], rbx
kfm2_LBB7_4:
        mov r8d, 16384
        mov rdi, r15
        mov rsi, r12
        mov rdx, qword[rbp - 48]
        mov rcx, r14
        call native_call
        test rax, rax
        jle kfm2_LBB7_43
        shr eax, 10
        xor ecx, ecx
        mov qword[rbp - 80], rax
kfm2_LBB7_6:
        cmp eax, ecx
        jbe kfm2_LBB7_40
        cmp dword[rbx + 4096], 32768
        je kfm2_LBB7_8
        mov ecx, ecx
        mov qword[rbp - 88], rcx
        mov rax, rcx
        shl rax, 10
        lea r13, [r14 + rax]
        cmp byte[rax + r14 + 32], 0
        je kfm2_LBB7_11
        add r14, rax
        add r14, 32
        jmp kfm2_LBB7_12
kfm2_LBB7_11:
        lea rsi, [r13 + 16]
        lea r14, [rbp - 101]
        mov rdi, r14
        call alias_name
kfm2_LBB7_12:
        mov rdi, r14
        mov esi, 984
        call ft_length
        cmp eax, 984
        je kfm2_LBB7_8
        mov r15d, eax
        inc r15d
        cmp r15d, dword[rbx + 4136]
        jbe kfm2_LBB7_14
        mov r12d, dword[name_blocks]
        lea rcx, [name_owner]
        xor eax, eax
kfm2_LBB7_16:
        cmp r12, rax
        je kfm2_LBB7_20
        cmp qword[rcx], 0
        je kfm2_LBB7_19
        inc rax
        add rcx, 8
        jmp kfm2_LBB7_16
kfm2_LBB7_14:
        mov rax, qword[rbp - 56]
        mov r12, qword[rax]
        jmp kfm2_LBB7_24
kfm2_LBB7_20:
        cmp r12d, 1024
        je kfm2_LBB7_8
        lea edi, [r12 + 1]
        call resize_names
        test eax, eax
        je kfm2_LBB7_8
        mov rax, r12
        jmp kfm2_LBB7_23
kfm2_LBB7_19:
        mov r12d, eax
kfm2_LBB7_23:
        mov rcx, qword[rbp - 56]
        lea rdx, [name_owner]
        mov qword[rdx + 8*rax], rcx
        shl r12d, 16
        add r12, qword[name_base]
        mov qword[rbx + 4128], r12
        mov dword[rbx + 4136], 65536
kfm2_LBB7_24:
        mov eax, r15d
        xor ecx, ecx
kfm2_LBB7_25:
        cmp rax, rcx
        je kfm2_LBB7_27
        mov dl, byte[r14 + rcx]
        mov byte[r12 + rcx], dl
        inc rcx
        jmp kfm2_LBB7_25
kfm2_LBB7_27:
        add qword[rbx + 4128], rax
        sub dword[rbx + 4136], r15d
        test r12, r12
        je kfm2_LBB7_8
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
        jne kfm2_LBB7_39
        mov rdi, r12
        call extension
        cmp rax, r12
        je kfm2_LBB7_30
        mov r14, rax
        cmp byte[rax], 0
        je kfm2_LBB7_30
        mov ebx, 191
        push 3
        pop rax
        mov r12d, eax
kfm2_LBB7_33:
        cmp r12d, ebx
        jae kfm2_LBB7_34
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
        js kfm2_LBB7_37
        mov ecx, ebx
        mov r12d, edx
kfm2_LBB7_37:
        mov ebx, ecx
        jne kfm2_LBB7_33
        jmp kfm2_LBB7_38
kfm2_LBB7_30:
        xor r13d, r13d
        jmp kfm2_LBB7_39
kfm2_LBB7_34:
        xor r13d, r13d
kfm2_LBB7_38:
        mov rbx, qword[rbp - 72]
kfm2_LBB7_39:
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
        jmp kfm2_LBB7_6
kfm2_LBB7_40:
        cmp dword[rbx + 4124], 0
        je kfm2_LBB7_4
        jmp kfm2_LBB7_41
kfm2_LBB7_8:
        mov dword[rbx + 4124], 1
kfm2_LBB7_41:
        push 6
        pop rdi
        mov rsi, qword[rbp - 48]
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
kfm2_LBB7_42:
        mov dword[rbx + 4120], 1
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp trim_names
kfm2_LBB7_43:
        setne al
        movzx eax, al
        mov dword[rbx + 4120], eax
        jmp kfm2_LBB7_41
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
release_names:
        push rbp
        mov rbp, rsp
        lea rax, [rdi + 4128]
        mov ecx, dword[name_blocks]
        shl rcx, 3
        xor edx, edx
        lea rsi, [name_owner]
kfm2_LBB9_1:
        cmp rcx, rdx
        je kfm2_LBB9_5
        cmp qword[rdx + rsi], rax
        jne kfm2_LBB9_4
        and qword[rdx + rsi], 0
kfm2_LBB9_4:
        add rdx, 8
        jmp kfm2_LBB9_1
kfm2_LBB9_5:
        and dword[rdi + 4136], 0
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
kfm2_LBB10_1:
        cmp rax, rcx
        je kfm2_LBB10_4
        inc rcx
        cmp qword[rdx], 0
        lea rdx, [rdx - 8]
        je kfm2_LBB10_1
        mov edi, eax
        sub edi, ecx
        inc edi
kfm2_LBB10_4:
        cmp edi, eax
        jae kfm2_LBB10_5
        pop rbp
        jmp resize_names
kfm2_LBB10_5:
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
kfm2_LBB11_1:
        dec r14d
        cmp r14d, -1
        je kfm2_LBB11_2
        mov edx, dword[rbx + 4096]
        mov rdi, rbx
        mov esi, r14d
        call sift_down
        jmp kfm2_LBB11_1
kfm2_LBB11_2:
        mov r14d, dword[rbx + 4096]
        lea r15, [rbx + 4144]
kfm2_LBB11_3:
        cmp r14, 1
        jbe kfm2_LBB11_6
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
        jmp kfm2_LBB11_3
kfm2_LBB11_6:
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
        jle kfm2_LBB12_2
        add r15, 1581152
        lea rcx, [rax + 1581152]
        mov qword[name_base], rcx
        mov dword[name_blocks], ebx
        mov qword[client_prefix], r15
        add r15, rax
        mov qword[frame], r15
        push 1
        pop r14
kfm2_LBB12_2:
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
kfm2_LBB13_1:
        cmp rcx, 8
        je kfm2_LBB13_4
        mov dl, byte[rsi + rcx]
        cmp dl, 32
        je kfm2_LBB13_3
        mov byte[rdi + rcx], dl
        inc rcx
        jmp kfm2_LBB13_1
kfm2_LBB13_3:
        mov eax, ecx
kfm2_LBB13_4:
        cmp byte[rsi + 8], 32
        je kfm2_LBB13_10
        mov ecx, eax
        lea rdx, [rdi + rcx]
        inc rdx
        mov byte[rdx - 1], 46
        add eax, 4
        xor r8d, r8d
kfm2_LBB13_6:
        cmp r8, 3
        je kfm2_LBB13_10
        mov r9b, byte[rsi + r8 + 8]
        cmp r9b, 32
        je kfm2_LBB13_9
        mov byte[rdx + r8], r9b
        inc r8
        jmp kfm2_LBB13_6
kfm2_LBB13_9:
        lea eax, [rcx + r8]
        inc eax
kfm2_LBB13_10:
        mov eax, eax
        mov byte[rdi + rax], 0
        pop rbp
        ret
ft_length:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
kfm2_LBB14_1:
        cmp rcx, rax
        je kfm2_LBB14_4
        cmp byte[rdi + rax], 0
        je kfm2_LBB14_5
        inc rax
        jmp kfm2_LBB14_1
kfm2_LBB14_4:
        mov eax, ecx
kfm2_LBB14_5:
        pop rbp
        ret
extension:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
kfm2_LBB15_1:
        movzx edx, byte[rax]
        cmp edx, 46
        je kfm2_LBB15_4
        test edx, edx
        je kfm2_LBB15_3
        jmp kfm2_LBB15_5
kfm2_LBB15_4:
        lea rcx, [rax + 1]
kfm2_LBB15_5:
        inc rax
        jmp kfm2_LBB15_1
kfm2_LBB15_3:
        test rcx, rcx
        cmovne rax, rcx
        pop rbp
        ret
compare_text:
        push rbp
        mov rbp, rsp
        xor eax, eax
kfm2_LBB16_1:
        movzx edx, byte[rdi + rax]
        movzx ecx, byte[rsi + rax]
        test edx, edx
        je kfm2_LBB16_2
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
        jne kfm2_LBB16_3
        inc rax
        jmp kfm2_LBB16_1
kfm2_LBB16_2:
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
kfm2_LBB16_3:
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
kfm2_LBB17_1:
        lea ebx, [2*r15 + 1]
        cmp ebx, edx
        jae kfm2_LBB17_7
        lea r13d, [r15 + r15]
        add r13d, 2
        mov rax, qword[rbp - 56]
        mov r12d, dword[rax + 4108]
        cmp r13d, edx
        jae kfm2_LBB17_5
        mov eax, ebx
        imul rdi, rax, 24
        add rdi, r14
        mov eax, r13d
        imul rsi, rax, 24
        add rsi, r14
        mov edx, r12d
        call precedes
        test eax, eax
        je kfm2_LBB17_5
        mov ebx, r13d
kfm2_LBB17_5:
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
        je kfm2_LBB17_7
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
        jmp kfm2_LBB17_1
kfm2_LBB17_7:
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
        jne kfm2_LBB18_6
        and al, 1
        and cl, 1
        cmp al, cl
        jne kfm2_LBB18_6
        mov eax, edx
        and eax, 3
        test dl, 4
        mov r15, rdi
        cmove r15, rbx
        cmove eax, edx
        cmove rbx, rdi
        cmp eax, 1
        je kfm2_LBB18_11
        cmp eax, 3
        je kfm2_LBB18_9
        cmp eax, 2
        jne kfm2_LBB18_13
        mov rax, qword[r15]
        cmp qword[rbx], rax
        jne kfm2_LBB18_10
        jmp kfm2_LBB18_13
kfm2_LBB18_6:
        seta al
kfm2_LBB18_7:
        movzx eax, al
kfm2_LBB18_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB18_9:
        mov eax, dword[r15 + 8]
        cmp dword[rbx + 8], eax
        je kfm2_LBB18_13
kfm2_LBB18_10:
        setb al
        jmp kfm2_LBB18_7
kfm2_LBB18_11:
        test byte[rbx + 12], 1
        jne kfm2_LBB18_13
        mov rdi, qword[rbx + 16]
        call extension
        mov r14, rax
        mov rdi, qword[r15 + 16]
        call extension
        mov rdi, r14
        mov rsi, rax
        call compare_text
        test eax, eax
        jne kfm2_LBB18_14
kfm2_LBB18_13:
        mov rdi, qword[rbx + 16]
        mov rsi, qword[r15 + 16]
        call compare_text
kfm2_LBB18_14:
        shr eax, 31
        jmp kfm2_LBB18_8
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
        mov qword[rbp - 104], 0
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
        jne kfm2_LBB19_2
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
        mov qword[rbp - 104], rbx
kfm2_LBB19_2:
        push 1
        pop rbx
        xor r15d, r15d
        push 14
        pop rax
        mov dword[rbp - 76], eax
kfm2_LBB19_3:
        cmp rbx, 11
        je kfm2_LBB19_8
        lea edi, [rbx - 1]
        call function_x
        mov r13d, eax
        lea r12d, [r13 + 1]
        mov eax, dword[client_height]
        mov qword[rbp - 88], rax
        add eax, -19
        mov dword[rbp - 48], eax
        mov edi, ebx
        call function_x
        mov qword[rbp - 72], rbx
        mov ebx, eax
        sub ebx, r13d
        lea r14d, [rbx - 2]
        lea rax, [labels]
        mov qword[rbp - 56], r15
        mov rdi, qword[r15 + rax]
        mov qword[rbp - 64], rdi
        push 32
        pop rsi
        call ft_length
        mov dword[rbp - 44], eax
        mov rax, qword[rbp - 104]
        test rax, rax
        je kfm2_LBB19_6
        mov r8d, dword[rax + 36]
        mov edi, r12d
        mov esi, dword[rbp - 48]
        mov dword[rbp - 96], r14d
        mov edx, r14d
        push 17
        pop rcx
        mov r14, rax
        call kfm_box
        add r13d, 2
        mov r15, qword[rbp - 88]
        lea esi, [r15 - 18]
        add ebx, -4
        mov r8d, dword[r14 + 12]
        mov edi, r13d
        mov edx, ebx
        push 15
        pop rcx
        call kfm_box
        mov r8d, dword[rbp - 44]
        imul eax, r8d, -6
        add eax, dword[rbp - 96]
        cdq
        push 2
        pop rcx
        idiv ecx
        add r12d, eax
        add r15d, -14
        mov ecx, dword[r14 + 16]
        mov edi, r12d
        mov esi, r15d
        mov edx, r8d
        mov r8, qword[rbp - 64]
        jmp kfm2_LBB19_7
kfm2_LBB19_6:
        cmp qword[rbp - 56], 72
        push 12
        pop rax
        mov ecx, eax
        push 18
        pop rax
        cmove ecx, eax
        mov qword[rbp - 112], rcx
        lea rdi, [rbp - 80]
        mov rsi, qword[rbp - 72]
        call decimal
        mov edi, r12d
        mov esi, dword[rbp - 48]
        mov edx, r14d
        push 17
        pop rcx
        mov r8d, 10329501
        call kfm_box
        lea edi, [r13 + 2]
        mov r14, qword[rbp - 88]
        lea esi, [r14 - 18]
        lea edx, [rbx - 4]
        push 15
        pop rcx
        mov r8d, 9949588
        call kfm_box
        lea r15d, [r13 + 3]
        lea r12d, [r14 - 17]
        add ebx, -5
        mov edi, r15d
        mov esi, r12d
        mov edx, ebx
        push 14
        pop rcx
        mov r8d, 41216
        call kfm_box
        mov edi, r15d
        mov esi, r12d
        mov r15, qword[rbp - 112]
        mov edx, r15d
        push 14
        pop rcx
        mov r8d, 6316287
        call kfm_box
        mov rax, r15
        add r15d, r13d
        add r15d, 3
        sub ebx, eax
        mov edi, r15d
        mov esi, r12d
        mov edx, ebx
        push 13
        pop rcx
        mov r8d, 43520
        call kfm_box
        mov r12d, dword[rbp - 44]
        imul eax, r12d, -6
        add eax, ebx
        cdq
        push 2
        pop rcx
        idiv ecx
        mov edx, ecx
        mov qword[rbp - 96], rax
        add eax, r15d
        mov dword[rbp - 48], eax
        lea edi, [r13 + 7]
        lea ebx, [r14 - 13]
        mov esi, ebx
        mov ecx, 4473924
        lea r8, [rbp - 80]
        call small
        add r13d, 6
        add r14d, -14
        mov edi, r13d
        mov esi, r14d
        push 2
        pop rdx
        mov ecx, 16777215
        lea r8, [rbp - 80]
        call small
        mov rax, qword[rbp - 96]
        lea edi, [rax + r15]
        inc edi
        mov esi, ebx
        mov edx, r12d
        mov ecx, 4473924
        mov rbx, qword[rbp - 64]
        mov r8, rbx
        call small
        mov edi, dword[rbp - 48]
        mov esi, r14d
        mov edx, r12d
        mov ecx, 16777215
        mov r8, rbx
kfm2_LBB19_7:
        call small
        mov r15, qword[rbp - 56]
        add r15, 8
        mov rbx, qword[rbp - 72]
        inc rbx
        jmp kfm2_LBB19_3
kfm2_LBB19_8:
        mov ecx, dword[client_height]
        mov r15d, dword[client_width]
        lea eax, [rcx - 2]
        imul eax, r15d
        add eax, -3
        lea edx, [r15 + 2*r15]
        xor esi, esi
        push 3
        pop rdi
        mov r8, 33924950251325647
kfm2_LBB19_9:
        cmp esi, 3
        je kfm2_LBB19_14
        mov r9, qword[frame]
        mov r10, rdi
        mov r11d, eax
kfm2_LBB19_11:
        sub r10, 1
        jb kfm2_LBB19_13
        movsxd r11, r11d
        mov qword[r9 + 4*r11 - 4], r8
        add r11d, -3
        jmp kfm2_LBB19_11
kfm2_LBB19_13:
        inc esi
        dec rdi
        sub eax, edx
        jmp kfm2_LBB19_9
kfm2_LBB19_14:
        mov r12d, dword[dialog]
        test r12d, r12d
        je kfm2_LBB19_81
        cmp r12d, 100
        je kfm2_LBB19_31
        cmp r12d, 101
        je kfm2_LBB19_38
        cmp r12d, 102
        jne kfm2_LBB19_42
        mov eax, dword[command_count]
        imul edx, eax, 22
        mov esi, 216
        add esi, dword[menu_x]
        cmp esi, r15d
        jle kfm2_LBB19_20
        add r15d, -216
        mov dword[menu_x], r15d
kfm2_LBB19_20:
        mov esi, dword[menu_y]
        add esi, edx
        cmp esi, ecx
        jle kfm2_LBB19_22
        sub ecx, edx
        mov dword[menu_y], ecx
kfm2_LBB19_22:
        push 3
        pop r13
        xor ebx, ebx
kfm2_LBB19_23:
        cmp ebx, eax
        jae kfm2_LBB19_81
        mov r8d, 3561074
        cmp ebx, dword[command_row]
        je kfm2_LBB19_26
        mov r8d, 2505548
kfm2_LBB19_26:
        mov r14d, dword[menu_y]
        lea esi, [r14 + r13]
        add esi, -3
        mov r15d, dword[menu_x]
        mov edi, r15d
        mov edx, 216
        push 22
        pop rcx
        call kfm_box
        mov eax, dword[first_command]
        add rax, rbx
        mov rcx, rax
        shl rcx, 4
        lea rdx, [menu_items]
        mov r12, qword[rcx + rdx]
        cmp eax, 1
        je kfm2_LBB19_28
kfm2_LBB19_27:
        add r15d, 12
        add r14d, r13d
        mov edi, r15d
        mov esi, r14d
        mov edx, 15330802
        mov rcx, r12
        call kfm_text
        mov eax, dword[command_count]
        inc rbx
        add r13d, 22
        jmp kfm2_LBB19_23
kfm2_LBB19_28:
        call current
        test rax, rax
        je kfm2_LBB19_27
        test byte[rax + 12], 1
        je kfm2_LBB19_27
        lea r12, [kfm2_L_str_33]
        jmp kfm2_LBB19_27
kfm2_LBB19_31:
        add r15d, -576
        mov eax, r15d
        cdq
        push 2
        pop rsi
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
kfm2_LBB19_32:
        cmp r12, 3
        je kfm2_LBB19_37
        mov eax, dword[choice]
        cmp r12, rax
        jne kfm2_LBB19_35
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
        jmp kfm2_LBB19_36
kfm2_LBB19_35:
        imul r15d, r12d, 26
kfm2_LBB19_36:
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
        jmp kfm2_LBB19_32
kfm2_LBB19_37:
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
        jmp kfm2_LBB19_79
kfm2_LBB19_38:
        shr r15d, 1
        mov ecx, dword[active]
        imul ecx, r15d
        lea eax, [rcx + 118]
        mov dword[rbp - 72], eax
        lea eax, [r15 - 122]
        mov dword[rbp - 44], eax
        mov eax, dword[first_parent]
        add ecx, 124
        mov qword[rbp - 56], rcx
        add r15d, -134
        lea rcx, [ends]
        lea r13, [rcx + 4*rax]
        imul ebx, eax, 20
        add ebx, 37
        mov r14, rax
        mov qword[rbp - 64], r15
kfm2_LBB19_39:
        mov ecx, dword[parents]
        cmp r14, rcx
        jae kfm2_LBB19_81
        lea ecx, [rax + 8]
        cmp r14, rcx
        jae kfm2_LBB19_81
        imul eax, eax, -20
        lea r15d, [rbx + rax]
        lea esi, [rbx + rax]
        add esi, -6
        mov eax, dword[choice]
        xor r8d, r8d
        cmp r14, rax
        sete r8b
        mov edi, dword[rbp - 72]
        mov edx, dword[rbp - 44]
        push 20
        pop rcx
        call box_button
        mov esi, dword[r13]
        inc esi
        mov eax, dword[active]
        imul rdx, rax, 790576
        add rdx, qword[panes]
        lea r12, [draw_popup.ancestor]
        mov rdi, r12
        call copy_text
        mov rdi, qword[rbp - 56]
        mov esi, r15d
        mov r15, qword[rbp - 64]
        mov edx, r15d
        xor ecx, ecx
        mov r8, r12
        call panel_path
        inc r14
        mov eax, dword[first_parent]
        add r13, 4
        add ebx, 20
        jmp kfm2_LBB19_39
kfm2_LBB19_42:
        add r15d, -576
        mov eax, r15d
        cdq
        push 2
        pop rsi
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
        jb kfm2_LBB19_52
        lea eax, [r12 - 3]
        cmp eax, 2
        jb kfm2_LBB19_52
        cmp r12d, 14
        je kfm2_LBB19_82
        cmp r12d, 2
        je kfm2_LBB19_85
        cmp r12d, 8
        je kfm2_LBB19_100
        cmp r12d, 9
        je kfm2_LBB19_102
        cmp r12d, 1
        jne kfm2_LBB19_103
        xor r14d, r14d
        lea r15, [help.rel]
        push 16
        pop rbx
kfm2_LBB19_50:
        cmp r14, 32
        je kfm2_LBB19_81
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
        jmp kfm2_LBB19_50
kfm2_LBB19_52:
        mov ebx, dword[view_start]
        mov r13d, dword[caret]
        cmp ebx, r13d
        jbe kfm2_LBB19_54
        and dword[view_start], 0
        xor ebx, ebx
kfm2_LBB19_54:
        xor r15d, r15d
        mov r14d, ebx
kfm2_LBB19_55:
        cmp r14d, r13d
        jae kfm2_LBB19_58
        mov edi, r14d
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        add r15d, eax
        mov edi, r14d
        call next_char
        mov r14d, eax
        jmp kfm2_LBB19_55
kfm2_LBB19_57:
        mov rdi, rsi
        call name_cells
        sub r15d, eax
        mov edi, ebx
        call next_char
        mov ebx, eax
        mov dword[view_start], eax
kfm2_LBB19_58:
        mov esi, ebx
        lea rax, [prompt]
        add rsi, rax
        cmp r15d, 67
        jae kfm2_LBB19_57
        lea rdi, [rbp - 384]
        push 66
        pop rdx
        call clipped
        cmp r12d, 10
        je kfm2_LBB19_66
        cmp r12d, 11
        je kfm2_LBB19_64
        cmp r12d, 12
        je kfm2_LBB19_65
        cmp r12d, 13
        jne kfm2_LBB19_67
        lea rcx, [kfm2_L_str_85]
        jmp kfm2_LBB19_68
kfm2_LBB19_64:
        lea rcx, [kfm2_L_str_67]
        jmp kfm2_LBB19_68
kfm2_LBB19_65:
        lea rcx, [kfm2_L_str_68]
        jmp kfm2_LBB19_68
kfm2_LBB19_66:
        lea rcx, [kfm2_L_str_86]
        jmp kfm2_LBB19_68
kfm2_LBB19_67:
        cmp r12d, 4
        lea rax, [kfm2_L_str_87]
        lea rcx, [kfm2_L_str_88]
        cmove rcx, rax
kfm2_LBB19_68:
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
        mov qword[rbp - 64], rax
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
        mov dword[rbp - 72], edx
        cmovb ecx, eax
        mov dword[rbp - 44], ecx
        mov r12d, dword[view_start]
        mov qword[rbp - 56], 0
        xor r14d, r14d
        xor ebx, ebx
kfm2_LBB19_69:
        cmp r12d, dword[rbp - 72]
        jae kfm2_LBB19_72
        mov edi, r12d
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        mov r13d, eax
        add r13d, ebx
        cmp r13d, 66
        ja kfm2_LBB19_72
        mov edi, r12d
        call next_char
        mov r12d, eax
        cmp eax, dword[rbp - 44]
        mov rax, qword[rbp - 56]
        cmovbe eax, r13d
        mov qword[rbp - 56], rax
        cmovbe r14d, r13d
        mov ebx, r13d
        jmp kfm2_LBB19_69
kfm2_LBB19_72:
        sub ebx, r14d
        je kfm2_LBB19_74
        mov rax, qword[rbp - 64]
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
kfm2_LBB19_74:
        push 20
        pop rdi
        push 47
        pop rsi
        lea rcx, [rbp - 384]
        mov edx, 15330802
        call dialog_text
        mov eax, dword[anchor]
        cmp eax, dword[caret]
        jne kfm2_LBB19_76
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
kfm2_LBB19_76:
        mov eax, dword[dialog]
        lea ecx, [rax - 11]
        cmp ecx, 2
        ja kfm2_LBB19_78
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
kfm2_LBB19_78:
        mov rax, qword[edit_error]
        test rax, rax
        mov ecx, 11320525
        mov edx, 16766604
        cmove edx, ecx
        lea rcx, [kfm2_L_str_89]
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
        lea rcx, [kfm2_L_str_90]
        mov edi, 370
        mov esi, 138
        mov edx, 15330802
        call dialog_text
        lea rcx, [kfm2_L_str_91]
        mov edi, 476
        mov esi, 138
kfm2_LBB19_79:
        mov edx, 15330802
kfm2_LBB19_80:
        call dialog_text
kfm2_LBB19_81:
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
kfm2_LBB19_82:
        cmp dword[batch+12], 0
        je kfm2_LBB19_104
        mov eax, dword[batch]
        cmp eax, 5
        jne kfm2_LBB19_107
        lea rsi, [kfm2_L_str_48]
        jmp kfm2_LBB19_108
kfm2_LBB19_85:
        cmp dword[dialog_pane], 0
        lea rax, [kfm2_L_str_64]
        lea rcx, [kfm2_L_str_63]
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
kfm2_LBB19_86:
        cmp r14, 53
        ja kfm2_LBB19_98
        cmp r12d, 161
        jge kfm2_LBB19_98
        mov rcx, qword[disk_choices]
        bt rcx, r14
        jae kfm2_LBB19_92
        lea ebx, [rax + 1]
        cmp eax, dword[volume_scroll]
        jb kfm2_LBB19_97
        mov rdi, r15
        cmp r14, 47
        ja kfm2_LBB19_93
        mov esi, r14d
        call volume_path
        jmp kfm2_LBB19_94
kfm2_LBB19_92:
        mov ebx, eax
        jmp kfm2_LBB19_97
kfm2_LBB19_93:
        push 16
        pop rsi
        lea rdx, [kfm2_L_str_65]
        call copy_text
        movzx eax, byte[rbp - 370]
        add eax, r14d
        add al, -48
        mov byte[rbp - 370], al
kfm2_LBB19_94:
        mov eax, dword[volume_choice]
        cmp r14, rax
        jne kfm2_LBB19_96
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
kfm2_LBB19_96:
        lea esi, [r12 + 3]
        mov edi, r13d
        mov edx, 15330802
        mov rcx, r15
        call dialog_text
        add r12d, 24
kfm2_LBB19_97:
        inc r14
        mov eax, ebx
        jmp kfm2_LBB19_86
kfm2_LBB19_98:
        mov edi, dword[volume_choice]
        call optical_drive
        test eax, eax
        js kfm2_LBB19_81
        lea rcx, [kfm2_L_str_66]
        push 41
        pop rsi
        mov edi, 188
        jmp kfm2_LBB19_114
kfm2_LBB19_100:
        lea rsi, [info_path]
        lea rbx, [rbp - 384]
        push 66
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [kfm2_L_str_79]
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
        lea rcx, [kfm2_L_str_80]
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
        lea rcx, [kfm2_L_str_81]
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
        lea rcx, [kfm2_L_str_82]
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
        je kfm2_LBB19_105
        lea rcx, [kfm2_L_str_83]
        push 16
        pop rdi
        mov esi, 140
        jmp kfm2_LBB19_114
kfm2_LBB19_102:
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
        lea rcx, [kfm2_L_str_61]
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
        lea rcx, [kfm2_L_str_62]
        mov edi, ebx
        mov esi, 144
        jmp kfm2_LBB19_114
kfm2_LBB19_103:
        cmp r12d, 6
        lea rax, [kfm2_L_str_68]
        lea rdx, [kfm2_L_str_69]
        cmove rdx, rax
        cmp r12d, 5
        lea rcx, [kfm2_L_str_67]
        cmovne rcx, rdx
        push 16
        pop rbx
        push 20
        pop rsi
        mov edi, ebx
        mov edx, 11397364
        call dialog_text
        lea rcx, [kfm2_L_str_62]
        push 68
        pop rsi
        mov edi, ebx
        jmp kfm2_LBB19_114
kfm2_LBB19_104:
        lea rsi, [kfm2_L_str_47]
        jmp kfm2_LBB19_108
kfm2_LBB19_105:
        cmp dword[totals+24], 0
        je kfm2_LBB19_81
        lea rcx, [kfm2_L_str_84]
        push 16
        pop rdi
        mov esi, 140
        mov edx, 16766604
        jmp kfm2_LBB19_80
kfm2_LBB19_107:
        cmp eax, 6
        lea rax, [kfm2_L_str_49]
        lea rsi, [kfm2_L_str_50]
        cmove rsi, rax
kfm2_LBB19_108:
        lea rbx, [rbp - 384]
        mov rdi, rbx
        call ft_append
        lea rsi, [kfm2_L_str_51]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+8]
        inc esi
        mov rdi, rax
        call ft_number
        lea rsi, [kfm2_L_str_52]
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
        je kfm2_LBB19_111
        call progress_name
        lea rdi, [batch+32]
        mov rsi, rax
        call compare_text
        test eax, eax
        je kfm2_LBB19_111
        lea rsi, [batch+32]
        push 62
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [kfm2_L_str_53]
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
kfm2_LBB19_111:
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
        je kfm2_LBB19_115
        lea rcx, [kfm2_L_str_54]
        push 16
        pop rdi
        push 126
kfm2_LBB19_113:
        pop rsi
kfm2_LBB19_114:
        mov edx, 11320525
        jmp kfm2_LBB19_80
kfm2_LBB19_115:
        cmp dword[batch+4156], 0
        je kfm2_LBB19_117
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
        lea rax, [kfm2_L_str_55]
        lea rsi, [kfm2_L_str_56]
        cmove rsi, rax
        jmp kfm2_LBB19_123
kfm2_LBB19_117:
        cmp qword[batch+4168], 0
        je kfm2_LBB19_120
        cmp dword[batch+4128], 0
        je kfm2_LBB19_121
        mov eax, dword[batch+4136]
        add rax, qword[transfer]
        jmp kfm2_LBB19_122
kfm2_LBB19_120:
        lea rcx, [kfm2_L_str_60]
        push 16
        pop rdi
        push 122
        jmp kfm2_LBB19_113
kfm2_LBB19_121:
        mov eax, dword[active]
        mov rcx, qword[batch+16]
        mov edx, dword[batch+8]
        mov ecx, dword[rcx + 4*rdx]
        imul rcx, rcx, 24
        imul rax, rax, 790576
        add rax, qword[panes]
        add rax, rcx
        add rax, 4144
kfm2_LBB19_122:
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
        lea rsi, [kfm2_L_str_57]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, r15d
        call ft_number
        cmp dword[batch], 6
        lea rcx, [kfm2_L_str_58]
        lea rsi, [kfm2_L_str_59]
        cmove rsi, rcx
        mov rdi, rax
kfm2_LBB19_123:
        call ft_append
        push 16
        pop rdi
        push 126
        pop rsi
        mov edx, 11320525
        mov rcx, rbx
        jmp kfm2_LBB19_80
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
        jne kfm2_LBB20_2
        xor eax, eax
        cmp rbx, qword[volume_mask]
        je kfm2_LBB20_9
kfm2_LBB20_2:
        mov eax, dword[dialog]
        cmp eax, 14
        jne kfm2_LBB20_4
        push 1
        pop rdi
        call close_stream
        lea rax, [kfm2_L_str_92]
        mov qword[status], rax
        mov eax, dword[dialog]
kfm2_LBB20_4:
        cmp eax, 8
        jne kfm2_LBB20_6
        call stop_info
kfm2_LBB20_6:
        mov rax, qword[rbp - 48]
        mov qword[media_generation], rax
        and dword[dialog], 0
        mov qword[volume_mask], rbx
        and qword[last_click], 0
        bsf r12, rbx
        xor r13d, r13d
kfm2_LBB20_7:
        cmp r13, 1581152
        je kfm2_LBB20_8
        mov r14, qword[panes]
        lea r15, [r14 + r13]
        mov cl, byte[r14 + r13 + 4112]
        push 1
        pop rax
        shl rax, cl
        test rbx, rbx
        je kfm2_LBB20_12
        mov esi, r12d
        and rax, rbx
        je kfm2_LBB20_15
kfm2_LBB20_12:
        mov rdi, r15
        call load_pane
        cmp dword[r14 + r13 + 4120], 0
        je kfm2_LBB20_16
        mov eax, dword[r14 + r13 + 4116]
        cmp byte[rax + r15], 0
        je kfm2_LBB20_16
        mov esi, dword[r15 + 4112]
kfm2_LBB20_15:
        mov rdi, r15
        call set_volume
kfm2_LBB20_16:
        add r13, 790576
        jmp kfm2_LBB20_7
kfm2_LBB20_8:
        push 1
        pop rax
kfm2_LBB20_9:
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
        je kfm2_LBB21_2
        add dword[rbx + 4100], ecx
        mov dword[rbx + 4104], edx
        and qword[last_click], 0
        push 1
        pop rax
kfm2_LBB21_2:
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
kfm2_LCPI22_0:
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
kfm2_LBB22_1:
        cmp r12d, 16
        je kfm2_LBB22_42
        mov eax, dword[info+12]
        test eax, eax
        je kfm2_LBB22_9
        dec eax
        shl rax, 4
        lea rcx, [info]
        lea r14, [rax + rcx]
        add r14, 24
        mov eax, dword[r14]
        mov byte[rax + r15], 0
        movsxd rdx, dword[r14 + 12]
        test rdx, rdx
        je kfm2_LBB22_13
        dec rdx
        mov r8d, 1024
        push 13
        pop rdi
        push 105
        pop rsi
        lea rcx, [read_buffer]
        call native_call
        cmp rax, 1024
        je kfm2_LBB22_15
        test rax, rax
        jne kfm2_LBB22_7
        cmp dword[r14 + 8], 0
        je kfm2_LBB22_8
kfm2_LBB22_7:
        mov dword[totals+24], 1
kfm2_LBB22_8:
        mov rdi, r14
        call close_info_frame
        jmp kfm2_LBB22_19
kfm2_LBB22_9:
        mov eax, dword[info+8]
        cmp eax, dword[rbx + 4096]
        je kfm2_LBB22_44
        lea ecx, [rax + 1]
        mov dword[info+8], ecx
        imul r14, rax, 24
        mov cl, byte[r13 + r14 + 12]
        test cl, 2
        jne kfm2_LBB22_40
        cmp dword[info+4], 0
        je kfm2_LBB22_20
        test cl, 4
        jne kfm2_LBB22_21
        jmp kfm2_LBB22_40
kfm2_LBB22_13:
        push 4
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm2_LBB22_18
        inc eax
        mov dword[r14 + 12], eax
        mov eax, dword[r14 + 4]
        jmp kfm2_LBB22_17
kfm2_LBB22_15:
        mov eax, dword[r14 + 8]
        test eax, eax
        je kfm2_LBB22_26
        dec eax
kfm2_LBB22_17:
        mov dword[r14 + 8], eax
        jmp kfm2_LBB22_40
kfm2_LBB22_18:
        mov dword[totals+24], 1
kfm2_LBB22_19:
        dec dword[info+12]
kfm2_LBB22_40:
        inc r12d
        jmp kfm2_LBB22_1
kfm2_LBB22_20:
        cmp eax, dword[rbx + 4100]
        jne kfm2_LBB22_40
kfm2_LBB22_21:
        add r14, r13
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm2_LBB22_39
        cmp dword[info+4], 0
        jne kfm2_LBB22_24
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, r15
        call copy_text
        mov eax, dword[rbx + 4096]
        mov dword[info+8], eax
kfm2_LBB22_24:
        test byte[r14 + 12], 1
        jne kfm2_LBB22_29
        movaps xmm0, dqword[kfm2_LCPI22_0]
        movlps xmm0, qword[r14]
        jmp kfm2_LBB22_28
kfm2_LBB22_26:
        inc dword[r14 + 4]
        test byte[read_buffer], 16
        jne kfm2_LBB22_33
        movaps xmm0, dqword[kfm2_LCPI22_0]
        movlps xmm0, qword[read_buffer+8]
kfm2_LBB22_28:
        paddq xmm0, dqword[totals]
        movdqa dqword[totals], xmm0
        jmp kfm2_LBB22_40
kfm2_LBB22_29:
        inc qword[totals+16]
        push -1
        pop rax
        mov edi, eax
kfm2_LBB22_30:
        inc edi
        cmp byte[rdi + r15], 0
        jne kfm2_LBB22_30
kfm2_LBB22_32:
        call push_info
        jmp kfm2_LBB22_40
kfm2_LBB22_33:
        inc qword[totals+16]
        mov eax, dword[r14]
        lea ecx, [rax + 1]
        cmp ecx, 4095
        ja kfm2_LBB22_39
        cmp dword[info+12], 2048
        je kfm2_LBB22_39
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
        je kfm2_LBB22_37
        mov ecx, eax
        lea rdx, [read_buffer]
        cmp byte[rcx + rdx + 32], 0
        je kfm2_LBB22_41
kfm2_LBB22_37:
        lea rdi, [rbp - 77]
        lea rsi, [read_buffer+16]
        call alias_name
        mov rdi, qword[rbp - 64]
        mov esi, r14d
        lea rdx, [rbp - 77]
        call copy_text
        test eax, eax
        je kfm2_LBB22_39
        mov ecx, eax
        cmp byte[rbp + rcx - 77], 0
        je kfm2_LBB22_41
kfm2_LBB22_39:
        mov dword[totals+24], 1
        jmp kfm2_LBB22_40
kfm2_LBB22_41:
        mov rcx, qword[rbp - 56]
        mov byte[rcx + r15], 47
        add eax, dword[rbp - 44]
        mov edi, eax
        jmp kfm2_LBB22_32
kfm2_LBB22_42:
        call clock_ticks
        mov rcx, rax
        mov rdx, rax
        sub rdx, qword[info+16]
        xor eax, eax
        cmp rdx, 5
        jb kfm2_LBB22_46
        mov qword[info+16], rcx
        jmp kfm2_LBB22_45
kfm2_LBB22_44:
        and dword[info], 0
kfm2_LBB22_45:
        push 1
        pop rax
kfm2_LBB22_46:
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
kfm2_LBB23_1:
        cmp r9d, ecx
        je kfm2_LBB23_6
        mov rdi, qword[frame]
        mov r10d, esi
        mov r11, rdx
kfm2_LBB23_3:
        sub r11, 1
        jb kfm2_LBB23_4
        movsxd r10, r10d
        mov dword[rdi + 4*r10], r8d
        inc r10d
        jmp kfm2_LBB23_3
kfm2_LBB23_4:
        inc r9d
        add esi, eax
        jmp kfm2_LBB23_1
kfm2_LBB23_6:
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
kfm2_LBB24_1:
        cmp ebx, 17
        je kfm2_LBB24_6
        xor edi, edi
kfm2_LBB24_3:
        cmp rdi, 18
        je kfm2_LBB24_4
        movzx r8d, word[rax]
        movzx r9d, byte[rax + 2]
        shl r9d, 16
        or r9d, r8d
        lea r8d, [rsi + rdi]
        movsxd r8, r8d
        mov dword[rcx + 4*r8], r9d
        inc rdi
        add rax, 3
        jmp kfm2_LBB24_3
kfm2_LBB24_4:
        inc ebx
        add rsi, rdx
        jmp kfm2_LBB24_1
kfm2_LBB24_6:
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
kfm2_LBB24_7:
        cmp rbx, 16
        je kfm2_LBB24_8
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
        jne kfm2_LBB24_15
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
kfm2_LBB24_15:
        mov rbx, qword[rbp - 48]
        add rbx, 4
        mov r12, qword[rbp - 80]
        jmp kfm2_LBB24_7
kfm2_LBB24_8:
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
kfm2_LBB24_9:
        mov eax, dword[rcx + 4096]
        cmp r15, rax
        jae kfm2_LBB24_11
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
        jae kfm2_LBB24_11
        imul rax, r15, 24
        add rax, qword[rbp - 184]
        mov qword[rbp - 80], rax
        mov eax, dword[rcx + 4100]
        cmp r15, rax
        jne kfm2_LBB24_17
        mov r8d, 14805486
        mov eax, dword[rbp - 68]
        cmp eax, dword[active]
        jne kfm2_LBB24_18
        mov r12, qword[rbp - 80]
        test byte[r12 + 12], 4
        mov ecx, 16772464
        mov eax, 16777215
        cmove ecx, eax
        mov dword[rbp - 52], ecx
        mov r8d, 92572
        jmp kfm2_LBB24_21
kfm2_LBB24_17:
        test byte[settings], 2
        mov r8d, 16777215
        mov eax, 15988988
        cmovne r8d, eax
        test r15b, 1
        mov eax, 16777215
        cmove r8d, eax
kfm2_LBB24_18:
        mov r12, qword[rbp - 80]
        test byte[r12 + 12], 4
        mov ecx, 13379328
        mov eax, 0
        cmove ecx, eax
        mov dword[rbp - 52], ecx
kfm2_LBB24_21:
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
        jne kfm2_LBB24_24
        push 1
        pop r12
        test al, 1
        jne kfm2_LBB24_24
        mov rax, qword[rbp - 80]
        mov al, byte[rax + 14]
        cmp al, -65
        movzx eax, al
        mov ecx, 0
        cmovae eax, ecx
        movzx r12d, al
kfm2_LBB24_24:
        test ebx, ebx
        push 32
        pop rbx
        push 18
        pop rax
        cmove ebx, eax
        je kfm2_LBB24_26
        call kfm2_large_icons
        imul rcx, r12, 10
        lea rdx, [types]
        movzx ecx, byte[rcx + rdx + 9]
        shl ecx, 12
        jmp kfm2_LBB24_27
kfm2_LBB24_26:
        call kfm2_icons
        imul rcx, r12, 10
        lea rdx, [types]
        movzx ecx, byte[rcx + rdx + 8]
        imul rcx, rcx, 1296
kfm2_LBB24_27:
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
kfm2_LBB24_28:
        cmp r8d, ebx
        je kfm2_LBB24_37
        mov r9, qword[frame]
        mov r10, rsi
        mov r11d, edi
kfm2_LBB24_30:
        sub r10, 1
        jb kfm2_LBB24_31
        mov r14d, dword[rcx]
        test edx, edx
        je kfm2_LBB24_34
        test r14d, r14d
        jns kfm2_LBB24_36
kfm2_LBB24_35:
        and r14d, 16777215
        movsxd r15, r11d
        mov dword[r9 + 4*r15], r14d
kfm2_LBB24_36:
        add rcx, 4
        inc r11d
        jmp kfm2_LBB24_30
kfm2_LBB24_34:
        cmp r14d, 16777214
        jbe kfm2_LBB24_35
        jmp kfm2_LBB24_36
kfm2_LBB24_31:
        inc r8d
        add edi, eax
        jmp kfm2_LBB24_28
kfm2_LBB24_37:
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
        je kfm2_LBB24_39
        add ebx, dword[rbp - 128]
        mov r8, qword[r13 + 16]
        mov edi, ebx
        mov esi, dword[rbp - 48]
        mov edx, r14d
        mov ecx, r12d
        call small
kfm2_LBB24_39:
        mov r14b, byte[r13 + 12]
        test r14b, 2
        jne kfm2_LBB24_50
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
        jne kfm2_LBB24_48
        mov rsi, qword[r13]
        xor ebx, ebx
kfm2_LBB24_42:
        cmp rsi, 100000
        jb kfm2_LBB24_45
        cmp ebx, 5
        ja kfm2_LBB24_45
        shr rsi, 10
        inc rbx
        jmp kfm2_LBB24_42
kfm2_LBB24_45:
        lea rdi, [rbp - 176]
        call decimal
        xor eax, eax
kfm2_LBB24_46:
        mov ecx, eax
        inc eax
        cmp byte[rbp + rcx - 176], 0
        jne kfm2_LBB24_46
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
kfm2_LBB24_48:
        mov eax, dword[r13 + 8]
        cmp rax, 65536
        jb kfm2_LBB24_50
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
kfm2_LBB24_50:
        mov r15, qword[rbp - 112]
        inc r15
        mov r12d, dword[client_height]
        mov ebx, dword[large_icons]
        mov rcx, qword[rbp - 64]
        jmp kfm2_LBB24_9
kfm2_LBB24_11:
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
        je kfm2_LBB24_51
        lea r8, [kfm2_L_str_8]
        jmp kfm2_LBB24_54
kfm2_LBB24_51:
        cmp dword[r13 + 4124], 0
        je kfm2_LBB24_53
        lea r8, [kfm2_L_str_9]
        jmp kfm2_LBB24_54
kfm2_LBB24_53:
        mov eax, dword[rbp - 68]
        cmp eax, dword[active]
        setne al
        mov r8, qword[status]
        test r8, r8
        sete cl
        or cl, al
        je kfm2_LBB24_54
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
        jmp kfm2_LBB24_55
kfm2_LBB24_54:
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
kfm2_LBB24_55:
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
        je kfm2_LBB25_7
        mov ecx, dword[client_width]
        shr ecx, 1
        cmp eax, 2
        je kfm2_LBB25_4
        cmp eax, 1
        jne kfm2_LBB25_5
        add ecx, -184
        jmp kfm2_LBB25_6
kfm2_LBB25_4:
        add ecx, -140
        jmp kfm2_LBB25_6
kfm2_LBB25_5:
        lea edx, [rcx - 22]
        add ecx, -88
        cmp eax, 3
        cmovne ecx, edx
kfm2_LBB25_6:
        mov eax, ecx
kfm2_LBB25_7:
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
        js kfm2_LBB27_61
        mov r12d, esi
        lea eax, [r12 + 9]
        cmp eax, dword[client_height]
        jg kfm2_LBB27_61
        mov eax, dword[client_width]
        sub eax, dword[rbp - 44]
        jle kfm2_LBB27_61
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
kfm2_LBB27_4:
        movzx r14d, byte[rdi]
        test r14d, r14d
        je kfm2_LBB27_61
        cmp dword[rbp - 48], 0
        jle kfm2_LBB27_61
        mov qword[rbp - 56], rdi
        call name_cells
        cmp eax, 2
        jne kfm2_LBB27_20
        cmp dword[rbp - 48], 1
        mov rcx, qword[rbp - 56]
        je kfm2_LBB27_61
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
        je kfm2_LBB27_22
        mov rsi, rax
        mov eax, dword[client_width]
        mov dword[rbp - 60], eax
        imul r12d, eax
        add r12d, dword[rbp - 44]
        xor edi, edi
        xor r10d, r10d
kfm2_LBB27_10:
        cmp r10d, 9
        je kfm2_LBB27_21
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
kfm2_LBB27_12:
        cmp rcx, rax
        jae kfm2_LBB27_14
        movzx edx, word[rsi + 2*rcx]
        rol dx, 8
        movzx edx, dx
        or r11d, edx
        inc rcx
        jmp kfm2_LBB27_12
kfm2_LBB27_14:
        mov r14, qword[frame]
        xor r13d, r13d
        mov r9d, r12d
kfm2_LBB27_15:
        cmp r13, 192
        je kfm2_LBB27_19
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
        je kfm2_LBB27_18
        mov eax, r9d
        mov dword[r14 + 4*rax], ebx
kfm2_LBB27_18:
        inc r9d
        add r13, 16
        jmp kfm2_LBB27_15
kfm2_LBB27_19:
        add rdi, 16
        add r12d, dword[rbp - 60]
        jmp kfm2_LBB27_10
kfm2_LBB27_20:
        dec dword[rbp - 48]
        mov r10d, dword[rbp - 44]
        mov rdx, qword[rbp - 56]
        jmp kfm2_LBB27_23
kfm2_LBB27_21:
        add dword[rbp - 44], 12
        mov rdi, qword[rbp - 56]
        add rdi, 3
        mov r12, qword[rbp - 72]
        jmp kfm2_LBB27_4
kfm2_LBB27_22:
        mov r10d, dword[rbp - 44]
        add r10d, 6
        mov r14b, byte[r13]
        mov rdx, r13
kfm2_LBB27_23:
        lea rcx, [rdx + 1]
        movzx eax, r14b
        test al, al
        js kfm2_LBB27_25
        mov r13, rcx
        jmp kfm2_LBB27_33
kfm2_LBB27_25:
        add r14b, 62
        cmp r14b, 30
        jae kfm2_LBB27_31
        movzx edi, byte[rcx]
        mov ecx, edi
        and ecx, -64
        cmp ecx, 128
        jne kfm2_LBB27_31
        and eax, 31
        shl eax, 6
        add rdx, 2
        and edi, 63
        or edi, eax
        cmp edi, 1040
        jb kfm2_LBB27_41
        cmp eax, 1087
        ja kfm2_LBB27_41
        mov r13, rdx
        add edi, -912
        jmp kfm2_LBB27_30
kfm2_LBB27_31:
        cmp byte[rdx + 1], -64
        lea rdx, [rdx + 1]
        jl kfm2_LBB27_31
        mov r13, rdx
        push 63
        pop rax
kfm2_LBB27_33:
        mov eax, eax
        lea rax, [rax + 8*rax]
        mov ecx, dword[client_width]
        add rax, qword[rbp - 80]
        mov edx, r12d
        imul edx, ecx
        add edx, r10d
        xor esi, esi
kfm2_LBB27_34:
        cmp rsi, 9
        je kfm2_LBB27_59
        mov rdi, qword[frame]
        xor r8d, r8d
kfm2_LBB27_36:
        cmp r8, 5
        je kfm2_LBB27_40
        movzx r9d, byte[rax + rsi]
        bt r9d, r8d
        jae kfm2_LBB27_39
        lea r9d, [rdx + r8]
        movsxd r9, r9d
        mov dword[rdi + 4*r9], ebx
kfm2_LBB27_39:
        inc r8
        jmp kfm2_LBB27_36
kfm2_LBB27_40:
        inc rsi
        add rdx, rcx
        jmp kfm2_LBB27_34
kfm2_LBB27_41:
        cmp eax, 1088
        jb kfm2_LBB27_44
        cmp edi, 1103
        ja kfm2_LBB27_44
        mov r13, rdx
        add edi, -864
kfm2_LBB27_30:
        mov eax, edi
        jmp kfm2_LBB27_33
kfm2_LBB27_44:
        mov r13, rdx
        cmp edi, 1105
        je kfm2_LBB27_46
        cmp edi, 1025
        jne kfm2_LBB27_47
kfm2_LBB27_46:
        xor eax, eax
        cmp edi, 1025
        sete al
        xor eax, 241
        jmp kfm2_LBB27_33
kfm2_LBB27_47:
        mov r14d, r10d
        call compact_unicode_glyph
        test rax, rax
        je kfm2_LBB27_60
        mov rdx, rax
        mov esi, dword[client_width]
        mov edi, r12d
        imul edi, esi
        mov r10d, r14d
        add edi, r14d
        xor r8d, r8d
        xor r9d, r9d
kfm2_LBB27_49:
        cmp r9d, 9
        je kfm2_LBB27_58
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
        jb kfm2_LBB27_52
        or cl, byte[rdx + r10]
kfm2_LBB27_52:
        movzx eax, cl
        mov r10, qword[frame]
        xor ecx, ecx
kfm2_LBB27_53:
        cmp rcx, 6
        je kfm2_LBB27_57
        mov r11d, eax
        shr r11d, cl
        test r11b, 2
        je kfm2_LBB27_56
        lea r11d, [rdi + rcx]
        mov dword[r10 + 4*r11], ebx
kfm2_LBB27_56:
        inc rcx
        jmp kfm2_LBB27_53
kfm2_LBB27_57:
        or r8d, eax
        add rdi, rsi
        mov r10d, r14d
        jmp kfm2_LBB27_49
kfm2_LBB27_58:
        push 63
        pop rax
        test r8d, r8d
        je kfm2_LBB27_33
kfm2_LBB27_59:
        add r10d, 6
        mov dword[rbp - 44], r10d
        mov rdi, r13
        jmp kfm2_LBB27_4
kfm2_LBB27_60:
        push 63
        pop rax
        mov r10d, r14d
        jmp kfm2_LBB27_33
kfm2_LBB27_61:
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
        je kfm2_LBB28_35
        mov r14d, edx
        mov dword[rbp - 48], edi
        mov dword[rbp - 52], esi
        mov dword[rbp - 56], ecx
        mov cl, byte[r12]
        xor r15d, r15d
        xor ebx, ebx
kfm2_LBB28_2:
        mov r10d, r15d
        test cl, cl
        je kfm2_LBB28_6
        add r10, r12
        mov rdi, r10
        call name_cells
kfm2_LBB28_4:
        inc r15d
        mov cl, byte[r12 + r15]
        cmp cl, -64
        jl kfm2_LBB28_4
        add ebx, eax
        jmp kfm2_LBB28_2
kfm2_LBB28_6:
        cmp r15d, 4095
        ja kfm2_LBB28_12
        cmp ebx, dword[rbp - 44]
        ja kfm2_LBB28_12
        mov qword[rbp - 64], 0
        cmp r13w, 10
        jb kfm2_LBB28_9
        test r14w, r14w
        jne kfm2_LBB28_9
        mov r13d, r15d
        mov r14d, r15d
        cmp ebx, dword[rbp - 44]
        jne kfm2_LBB28_26
kfm2_LBB28_12:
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
kfm2_LBB28_13:
        mov eax, r13d
        mov qword[rbp - 88], rax
        cmp r13d, r15d
        jae kfm2_LBB28_18
        cmp ecx, r14d
        jae kfm2_LBB28_18
        mov rax, qword[rbp - 88]
        lea rdi, [r12 + rax]
        mov ebx, ecx
        call name_cells
        mov ecx, ebx
        mov r10, qword[rbp - 80]
        add eax, ebx
        cmp eax, r14d
        ja kfm2_LBB28_18
kfm2_LBB28_16:
        inc r13d
        cmp byte[r12 + r13], -64
        jl kfm2_LBB28_16
        mov ecx, eax
        jmp kfm2_LBB28_13
kfm2_LBB28_18:
        add ecx, dword[rbp - 64]
        mov ebx, r15d
kfm2_LBB28_19:
        mov r14d, ebx
        cmp ebx, r13d
        jbe kfm2_LBB28_26
        cmp ecx, dword[rbp - 44]
        jae kfm2_LBB28_26
        mov dword[rbp - 68], ecx
        mov eax, r14d
        dec rax
        mov ebx, r14d
kfm2_LBB28_22:
        dec ebx
        cmp r13d, ebx
        jae kfm2_LBB28_23
        mov edi, eax
        dec rax
        cmp byte[r12 + rdi], -64
        jl kfm2_LBB28_22
        jmp kfm2_LBB28_25
kfm2_LBB28_23:
        mov rdi, qword[rbp - 88]
        mov ebx, r13d
kfm2_LBB28_25:
        add rdi, r12
        call name_cells
        mov ecx, dword[rbp - 68]
        add ecx, eax
        cmp ecx, dword[rbp - 44]
        mov r10, qword[rbp - 80]
        jbe kfm2_LBB28_19
        jmp kfm2_LBB28_26
kfm2_LBB28_9:
        mov r13d, r15d
        mov r14d, r15d
kfm2_LBB28_26:
        mov r11, qword[rbp - 64]
        lea eax, [r11 + r15]
        mov ecx, r13d
        sub ecx, r14d
        add ecx, eax
        cmp ecx, 4096
        jb kfm2_LBB28_27
        mov ecx, dword[rbp - 56]
        mov esi, dword[rbp - 52]
        mov edi, dword[rbp - 48]
kfm2_LBB28_37:
        xor r13d, r13d
        cmp r14d, r15d
        jae kfm2_LBB28_28
        mov edx, eax
        sub edx, r14d
        cmp edx, 4096
        jb kfm2_LBB28_28
kfm2_LBB28_39:
        inc r14d
        cmp byte[r12 + r14], -64
        jl kfm2_LBB28_39
        jmp kfm2_LBB28_37
kfm2_LBB28_27:
        mov ecx, dword[rbp - 56]
        mov esi, dword[rbp - 52]
        mov edi, dword[rbp - 48]
kfm2_LBB28_28:
        mov r9d, r13d
        xor edx, edx
kfm2_LBB28_29:
        cmp r9, rdx
        je kfm2_LBB28_30
        mov r8b, byte[r12 + rdx]
        mov byte[rbp + rdx - 4192], r8b
        inc rdx
        jmp kfm2_LBB28_29
kfm2_LBB28_30:
        mov r9d, r11d
        mov edx, r13d
kfm2_LBB28_31:
        sub r9, 1
        jb kfm2_LBB28_32
        mov r8d, edx
        mov byte[rbp + r8 - 4192], 46
        inc edx
        jmp kfm2_LBB28_31
kfm2_LBB28_32:
        add r11d, r13d
        mov r9d, r14d
kfm2_LBB28_33:
        cmp r9, r10
        jae kfm2_LBB28_34
        mov dl, byte[r12 + r9]
        mov r8d, r11d
        mov byte[rbp + r8 - 4192], dl
        inc r9
        inc r11d
        jmp kfm2_LBB28_33
kfm2_LBB28_34:
        add r13d, eax
        sub r13d, r14d
        mov byte[rbp + r13 - 4192], 0
kfm2_LBB28_35:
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
kfm2_LBB29_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rdi + r9], dl
        cmp rsi, 9
        mov rsi, rax
        ja kfm2_LBB29_1
        mov eax, ecx
        shr eax, 1
        lea edx, [rcx - 1]
        xor esi, esi
kfm2_LBB29_3:
        cmp rax, rsi
        je kfm2_LBB29_4
        mov r8b, byte[rdi + rsi]
        mov r9d, edx
        mov r10b, byte[rdi + r9]
        mov byte[rdi + rsi], r10b
        mov byte[rdi + r9], r8b
        inc rsi
        dec edx
        jmp kfm2_LBB29_3
kfm2_LBB29_4:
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
kfm2_LBB30_1:
        cmp rcx, rdx
        je kfm2_LBB30_2
        bt dword[rdi + rdx + 4156], 2
        adc eax, 0
        add rdx, 24
        jmp kfm2_LBB30_1
kfm2_LBB30_2:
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
        ja kfm2_LBB31_3
        cmp byte[rdi + 1], -65
        jg kfm2_LBB31_3
        xor eax, eax
        cmp byte[rdi + 2], -64
        setl al
        inc eax
kfm2_LBB31_3:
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
kfm2_LBB32_1:
        cmp r10, 10
        je kfm2_LBB32_5
        mov rbx, qword[rsi + 8*r10]
        mov r11d, r9d
kfm2_LBB32_3:
        add r11d, 6
        cmp byte[rbx], 0
        lea rbx, [rbx + 1]
        jne kfm2_LBB32_3
        add r8d, r11d
        cmp r10, rax
        cmovge r11d, edx
        add ecx, r11d
        inc r10
        jmp kfm2_LBB32_1
kfm2_LBB32_5:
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
current:
        push rbp
        mov rbp, rsp
        mov rax, qword[panes]
        mov ecx, dword[active]
        imul rcx, rcx, 790576
        cmp dword[rax + rcx + 4096], 0
        je kfm2_LBB34_1
        add rax, rcx
        mov ecx, dword[rax + 4100]
        imul rcx, rcx, 24
        add rax, rcx
        add rax, 4144
        jmp kfm2_LBB34_3
kfm2_LBB34_1:
        xor eax, eax
kfm2_LBB34_3:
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
        jb kfm2_LBB35_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call ft_number
        mov rdi, rax
kfm2_LBB35_2:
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
kfm2_LBB36_1:
        mov cl, byte[rsi]
        test cl, cl
        je kfm2_LBB36_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp kfm2_LBB36_1
kfm2_LBB36_3:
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
kfm2_LBB37_2:
        mov r12b, byte[r15]
        mov r13d, edi
        test r12b, r12b
        je kfm2_LBB37_9
        test r14d, r14d
        je kfm2_LBB37_9
        mov qword[rbp - 48], rdi
        mov rdi, r15
        call name_cells
        mov rdi, qword[rbp - 48]
        sub r14d, eax
        jb kfm2_LBB37_9
        mov byte[rbx + r13], r12b
        lea ecx, [rdi + 1]
        xor eax, eax
kfm2_LBB37_6:
        cmp eax, 3
        je kfm2_LBB37_1
        mov dl, byte[r15 + rax + 1]
        cmp dl, -65
        jg kfm2_LBB37_1
        lea rsi, [rcx + rax]
        mov esi, esi
        mov byte[rbx + rsi], dl
        inc rax
        jmp kfm2_LBB37_6
kfm2_LBB37_1:
        add edi, eax
        inc edi
        add r15, rax
        inc r15
        jmp kfm2_LBB37_2
kfm2_LBB37_9:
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
        je kfm2_LBB38_2
        lea rax, [kfm2_L_str_70]
        ret
kfm2_LBB38_2:
        cmp dword[batch+4128], 0
        je kfm2_LBB38_5
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        add rax, rcx
        add rax, 16
        ret
kfm2_LBB38_5:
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
        jb kfm2_LBB39_2
        add edi, -48
        mov ebx, edi
        jmp kfm2_LBB39_5
kfm2_LBB39_2:
        push -1
        pop rbx
        cmp edi, 5
        ja kfm2_LBB39_5
        mov edx, edi
        push 12
        pop rdi
        mov esi, 843337046
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 5
        ja kfm2_LBB39_5
        mov ecx, dword[optical_drives]
        bt ecx, eax
        cmovb ebx, eax
kfm2_LBB39_5:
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
        je kfm2_LBB40_2
kfm2_LBB40_1:
        inc eax
        cmp byte[rax + rcx], -64
        jl kfm2_LBB40_1
kfm2_LBB40_2:
        pop rbp
        ret
close_stream:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp dword[batch+4156], 0
        je kfm2_LBB41_2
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
kfm2_LBB41_2:
        mov rsi, qword[batch+4168]
        test rsi, rsi
        je kfm2_LBB41_6
        test ebx, ebx
        je kfm2_LBB41_5
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, qword[batch+4168]
kfm2_LBB41_5:
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[batch+4168], 0
        and qword[batch+4144], 0
kfm2_LBB41_6:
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
kfm2_LBB42_1:
        mov eax, dword[info+12]
        test eax, eax
        je kfm2_LBB42_3
        dec eax
        mov dword[info+12], eax
        shl rax, 4
        lea rdi, [rax + rbx]
        add rdi, 24
        call close_info_frame
        jmp kfm2_LBB42_1
kfm2_LBB42_3:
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
        je kfm2_LBB43_2
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm2_LBB43_2:
        and dword[rbx + 12], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
refresh_pane:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 4096], 0
        je kfm2_LBB44_2
        mov edx, dword[rdi + 4100]
        imul rax, rdx, 24
        mov rsi, qword[rdi + rax + 4160]
        pop rbp
        jmp reload_at
kfm2_LBB44_2:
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
kfm2_LBB45_1:
        cmp eax, ecx
        je kfm2_LBB45_7
        mov edx, eax
        imul rdx, rdx, 24
        mov rdx, qword[r14 + rdx + 4160]
        xor esi, esi
kfm2_LBB45_3:
        mov r8d, esi
        mov dil, byte[r8 + r15]
        mov r8b, byte[rdx + r8]
        test dil, dil
        je kfm2_LBB45_5
        inc esi
        cmp r8b, dil
        je kfm2_LBB45_3
kfm2_LBB45_5:
        cmp r8b, dil
        je kfm2_LBB45_6
        inc eax
        jmp kfm2_LBB45_1
kfm2_LBB45_6:
        mov ebx, eax
kfm2_LBB45_7:
        mov rdi, r14
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp move_selection
run_command:
        push rbp
        mov rbp, rsp
        mov eax, dword[command_row]
        add eax, dword[first_command]
        and dword[dialog], 0
        shl rax, 4
        lea rcx, [menu_items]
        mov edi, dword[rax + rcx + 8]
        mov edx, dword[rax + rcx + 12]
        xor esi, esi
        pop rbp
        jmp key_kfm2
show_context:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14d, edi
        test edx, edx
        jne kfm2_LBB47_4
        call current
        test rax, rax
        je kfm2_LBB47_4
        mov al, byte[rax + 12]
        and al, 2
        shr al, 1
        movzx eax, al
        lea ecx, [rax + 4*rax]
        mov dword[first_command], ecx
        test al, al
        jne kfm2_LBB47_5
        call jpeg_selected
        add eax, 9
        jmp kfm2_LBB47_6
kfm2_LBB47_4:
        mov dword[first_command], 5
kfm2_LBB47_5:
        push 1
        pop rax
kfm2_LBB47_6:
        mov dword[command_count], eax
        and dword[command_row], 0
        mov dword[menu_x], r14d
        and qword[status], 0
        mov dword[menu_y], ebx
        and qword[last_click], 0
        or dword[scroll_pane], -1
        mov dword[dialog], 102
        pop rbx
        pop r14
        pop rbp
        ret
key_kfm2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov eax, dword[dialog]
        mov ecx, eax
        and ecx, -2
        cmp ecx, 100
        jne kfm2_LBB48_3
        cmp eax, 100
        je kfm2_LBB48_5
        mov ecx, dword[parents]
        jmp kfm2_LBB48_6
kfm2_LBB48_3:
        test eax, eax
        je kfm2_LBB48_10
kfm2_LBB48_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp on_key
kfm2_LBB48_5:
        push 3
        pop rcx
kfm2_LBB48_6:
        and edi, 127
        cmp edi, 80
        je kfm2_LBB48_25
        cmp edi, 72
        je kfm2_LBB48_24
        cmp edi, 1
        jne kfm2_LBB48_26
        and dword[dialog], 0
        jmp kfm2_LBB48_49
kfm2_LBB48_10:
        mov eax, dword[active]
        imul rbx, rax, 790576
        add rbx, qword[panes]
        test dl, 3
        je kfm2_LBB48_28
        mov r14d, dword[rbx + 4100]
        mov eax, edi
        and eax, 127
        cmp eax, 81
        je kfm2_LBB48_54
        cmp eax, 71
        je kfm2_LBB48_57
        cmp eax, 72
        je kfm2_LBB48_55
        cmp eax, 73
        je kfm2_LBB48_51
        cmp eax, 79
        je kfm2_LBB48_53
        cmp eax, 80
        je kfm2_LBB48_52
        cmp eax, 28
        jne kfm2_LBB48_28
        lea r14, [rbx + 4144]
        xor r12d, r12d
        lea r15, [source_path]
kfm2_LBB48_19:
        mov eax, dword[rbx + 4096]
        cmp r12, rax
        jae kfm2_LBB48_59
        mov al, byte[r14 + 12]
        and al, 5
        cmp al, 4
        jne kfm2_LBB48_23
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm2_LBB48_71
        mov rdi, r15
        call kfm_open
        test rax, rax
        js kfm2_LBB48_71
kfm2_LBB48_23:
        inc r12
        add r14, 24
        jmp kfm2_LBB48_19
kfm2_LBB48_24:
        mov eax, dword[choice]
        test eax, eax
        cmovne ecx, eax
        dec ecx
        mov dword[choice], ecx
        jmp kfm2_LBB48_49
kfm2_LBB48_25:
        mov eax, dword[choice]
        inc eax
        xor edx, edx
        div ecx
        mov dword[choice], edx
        jmp kfm2_LBB48_49
kfm2_LBB48_26:
        mov ecx, eax
        xor ecx, 100
        mov edx, edi
        xor edx, 57
        or edx, ecx
        jne kfm2_LBB48_35
        mov cl, byte[choice]
        push 1
        pop rax
        shl eax, cl
        xor dword[pending], eax
        jmp kfm2_LBB48_49
kfm2_LBB48_28:
        test dl, 4
        jne kfm2_LBB48_38
        test dl, 8
        sete al
        cmp edi, 23
        setne cl
        or cl, al
        jne kfm2_LBB48_40
        call jpeg_selected
        test eax, eax
        je kfm2_LBB48_59
        call current
        mov rdi, rbx
        mov rsi, rax
        call item_path
        test eax, eax
        je kfm2_LBB48_94
        lea rdi, [kfm2_L_str_172]
kfm2_LBB48_33:
        lea rsi, [source_path]
kfm2_LBB48_34:
        call spawn_tool
        jmp kfm2_LBB48_59
kfm2_LBB48_35:
        cmp edi, 28
        jne kfm2_LBB48_49
        cmp eax, 100
        jne kfm2_LBB48_48
        call save_settings
        jmp kfm2_LBB48_49
kfm2_LBB48_38:
        mov eax, edi
        and eax, -2
        cmp eax, 2
        jne kfm2_LBB48_43
        add edi, -2
        mov dword[active], edi
        call choose_disk
        jmp kfm2_LBB48_59
kfm2_LBB48_40:
        test dl, 8
        jne kfm2_LBB48_4
        lea eax, [rdi - 59]
        cmp eax, 9
        ja kfm2_LBB48_73
        add edi, -58
        call function_key
        jmp kfm2_LBB48_59
kfm2_LBB48_43:
        lea eax, [rdi - 4]
        cmp eax, 7
        ja kfm2_LBB48_60
        add edi, -2
        mov rax, qword[volume_mask]
kfm2_LBB48_45:
        add edi, -1
        jae kfm2_LBB48_69
        test rax, rax
        je kfm2_LBB48_69
        lea rcx, [rax - 1]
        and rax, rcx
        jmp kfm2_LBB48_45
kfm2_LBB48_48:
        call choose_parent
kfm2_LBB48_49:
        mov ecx, dword[choice]
        mov eax, dword[first_parent]
        cmp ecx, eax
        setb sil
        cmovb eax, ecx
        lea edx, [rax + 8]
        cmp ecx, edx
        setae dil
        or dil, sil
        je kfm2_LBB48_59
        lea esi, [rcx - 7]
        cmp ecx, edx
        cmovae eax, esi
        mov dword[first_parent], eax
        jmp kfm2_LBB48_59
kfm2_LBB48_51:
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
        mov esi, eax
        neg esi
        jmp kfm2_LBB48_58
kfm2_LBB48_52:
        push 1
        jmp kfm2_LBB48_56
kfm2_LBB48_53:
        mov esi, 32768
        jmp kfm2_LBB48_58
kfm2_LBB48_54:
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
        mov esi, eax
        jmp kfm2_LBB48_58
kfm2_LBB48_55:
        push -1
kfm2_LBB48_56:
        pop rsi
        jmp kfm2_LBB48_58
kfm2_LBB48_57:
        mov esi, -32768
kfm2_LBB48_58:
        mov rdi, rbx
        call move_selection
        mov edx, dword[rbx + 4100]
        mov rdi, rbx
        mov esi, r14d
        call toggle_range
        and qword[last_click], 0
        and qword[status], 0
kfm2_LBB48_59:
        xor eax, eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB48_60:
        mov eax, edi
        and eax, 127
        cmp eax, 28
        jne kfm2_LBB48_75
        call current
        test rax, rax
        je kfm2_LBB48_59
        mov r14, rax
        test byte[rax + 12], 2
        jne kfm2_LBB48_59
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm2_LBB48_94
        test byte[r14 + 12], 1
        jne kfm2_LBB48_92
        lea rbx, [source_path]
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        cmp eax, 4095
        jae kfm2_LBB48_94
        inc eax
kfm2_LBB48_67:
        test rax, rax
        je kfm2_LBB48_99
        lea rcx, [rax - 1]
        mov edx, ecx
        mov dl, byte[rdx + rbx]
        mov byte[rax + rbx], dl
        mov rax, rcx
        jmp kfm2_LBB48_67
kfm2_LBB48_69:
        bsf rax, rax
        push 54
        pop rsi
        cmovne esi, eax
        cmp esi, 53
        ja kfm2_LBB48_59
        mov rdi, rbx
        call set_volume
        jmp kfm2_LBB48_59
kfm2_LBB48_71:
        lea rax, [kfm2_L_str_96]
        jmp kfm2_LBB48_72
kfm2_LBB48_73:
        cmp edi, 57
        jne kfm2_LBB48_77
        mov esi, dword[rbx + 4100]
        mov rdi, rbx
        call toggle_item
        jmp kfm2_LBB48_59
kfm2_LBB48_75:
        lea eax, [rdi - 59]
        cmp eax, 3
        ja kfm2_LBB48_83
        mov rdi, rbx
        mov esi, eax
        call sort_column
        jmp kfm2_LBB48_59
kfm2_LBB48_77:
        lea eax, [rsi - 33]
        cmp eax, 93
        ja kfm2_LBB48_4
        mov ecx, dword[rbx + 4096]
        test ecx, ecx
        je kfm2_LBB48_4
        lea eax, [rsi - 65]
        lea edi, [rsi + 32]
        cmp eax, 26
        cmovae edi, esi
        push 1
        pop rsi
kfm2_LBB48_80:
        cmp esi, ecx
        ja kfm2_LBB48_59
        mov r8d, dword[rbx + 4100]
        lea eax, [rsi + r8]
        xor edx, edx
        div ecx
        imul rax, rdx, 24
        mov rax, qword[rbx + rax + 4160]
        movzx eax, byte[rax]
        lea r9d, [rax - 65]
        lea r10d, [rax + 32]
        cmp r9b, 26
        cmovae r10d, eax
        inc esi
        cmp r10d, edi
        jne kfm2_LBB48_80
        sub edx, r8d
        mov rdi, rbx
        mov esi, edx
        call move_selection
        jmp kfm2_LBB48_59
kfm2_LBB48_83:
        cmp edi, 20
        je kfm2_LBB48_91
        cmp edi, 22
        je kfm2_LBB48_98
        cmp edi, 49
        je kfm2_LBB48_97
        cmp edi, 31
        je kfm2_LBB48_91
        cmp edi, 33
        je kfm2_LBB48_95
        cmp edi, 34
        je kfm2_LBB48_93
        cmp edi, 25
        jne kfm2_LBB48_4
        xor edi, edi
        call selected_path
        jmp kfm2_LBB48_59
kfm2_LBB48_91:
        xor eax, eax
        cmp edi, 20
        sete al
        mov edi, eax
        call set_wallpaper
        jmp kfm2_LBB48_59
kfm2_LBB48_92:
        lea rdi, [kfm2_L_str_99]
        jmp kfm2_LBB48_33
kfm2_LBB48_93:
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        cmp eax, 4090
        jbe kfm2_LBB48_100
kfm2_LBB48_94:
        lea rax, [kfm2_L_str_100]
kfm2_LBB48_72:
        mov qword[status], rax
        jmp kfm2_LBB48_59
kfm2_LBB48_95:
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        dec eax
        cmp eax, 4088
        jae kfm2_LBB48_105
        lea r14, [source_path]
        lea rdx, [key_kfm2.prefix]
        mov rdi, r14
        mov esi, 4096
        call copy_text
        lea rdi, [source_path+7]
        mov esi, 4089
        mov rdx, rbx
        call copy_text
        lea rdi, [kfm2_L_str_98]
        jmp kfm2_LBB48_107
kfm2_LBB48_97:
        lea rdi, [kfm2_L_str_99]
        mov rsi, rbx
        jmp kfm2_LBB48_34
kfm2_LBB48_98:
        mov rdi, rbx
        xor esi, esi
        call mark_items
        jmp kfm2_LBB48_59
kfm2_LBB48_99:
        mov byte[source_path], 126
        lea rsi, [source_path]
        lea rdi, [kfm2_L_str_164]
        jmp kfm2_LBB48_34
kfm2_LBB48_100:
        mov r15d, eax
        xor eax, eax
kfm2_LBB48_101:
        cmp r15, rax
        je kfm2_LBB48_106
        mov cl, byte[rbx + rax]
        cmp cl, 32
        jb kfm2_LBB48_104
        inc rax
        cmp cl, 34
        jne kfm2_LBB48_101
kfm2_LBB48_104:
        lea rax, [kfm2_L_str_101]
        jmp kfm2_LBB48_72
kfm2_LBB48_105:
        lea rax, [kfm2_L_str_97]
        jmp kfm2_LBB48_72
kfm2_LBB48_106:
        lea r14, [source_path]
        lea rdx, [kfm2_L_str_102]
        mov rdi, r14
        mov esi, 4096
        call copy_text
        lea rdi, [source_path+4]
        mov esi, 4092
        mov rdx, rbx
        call copy_text
        mov word[r15 + r14 + 4], 34
        lea rdi, [kfm2_L_str_103]
kfm2_LBB48_107:
        mov rsi, r14
        jmp kfm2_LBB48_34
jpeg_selected:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call current
        xor ebx, ebx
        test rax, rax
        je kfm2_LBB49_5
        test byte[rax + 12], 3
        je kfm2_LBB49_2
kfm2_LBB49_5:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
kfm2_LBB49_2:
        mov rdi, qword[rax + 16]
        call extension
        mov r14, rax
        lea rsi, [kfm2_L_str_93]
        mov rdi, rax
        call compare_text
        push 1
        pop rbx
        test eax, eax
        je kfm2_LBB49_5
        lea rsi, [kfm2_L_str_94]
        mov rdi, r14
        call compare_text
        test eax, eax
        je kfm2_LBB49_5
        lea rsi, [kfm2_L_str_95]
        mov rdi, r14
        call compare_text
        xor ebx, ebx
        test eax, eax
        sete bl
        jmp kfm2_LBB49_5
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
        jns kfm2_LBB50_2
        lea rax, [kfm2_L_str_104]
        mov qword[status], rax
kfm2_LBB50_2:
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
on_key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, esi
        cmp edi, 284
        push 28
        pop rbx
        cmovne ebx, edi
        mov eax, dword[dialog]
        test eax, -3
        sete cl
        mov esi, ebx
        and esi, -5
        cmp esi, 74
        je kfm2_LBB52_4
        lea esi, [rbx - 71]
        cmp esi, 12
        ja kfm2_LBB52_4
        test cl, cl
        je kfm2_LBB52_4
        mov ecx, ebx
        or ecx, 256
        cmp eax, 2
        cmovne ebx, ecx
        lea esi, [r14 - 48]
        cmp esi, 10
        cmovae ebx, ecx
kfm2_LBB52_4:
        test eax, eax
        je kfm2_LBB52_13
        cmp eax, 13
        ja kfm2_LBB52_12
        mov ecx, 15384
        bt ecx, eax
        jae kfm2_LBB52_12
        test dl, 4
        jne kfm2_LBB52_19
kfm2_LBB52_8:
        cmp eax, 13
        ja kfm2_LBB52_12
        mov ecx, 15384
        bt ecx, eax
        jae kfm2_LBB52_12
        test dl, 3
        je kfm2_LBB52_12
        push 1
        pop rsi
        mov edi, ebx
        call move_editor
        test eax, eax
        jne kfm2_LBB52_22
kfm2_LBB52_12:
        mov edi, ebx
        mov esi, r14d
        call dialog_key
        jmp kfm2_LBB52_22
kfm2_LBB52_13:
        mov eax, dword[active]
        imul r14, rax, 790576
        add r14, qword[panes]
        and qword[status], 0
        test dl, 3
        je kfm2_LBB52_24
        cmp ebx, 63
        jne kfm2_LBB52_24
        call current
        test rax, rax
        je kfm2_LBB52_22
        test byte[rax + 12], 2
        jne kfm2_LBB52_22
        mov rsi, qword[rax + 16]
        push 13
        jmp kfm2_LBB52_18
kfm2_LBB52_19:
        cmp ebx, 30
        jne kfm2_LBB52_29
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov dword[caret], eax
        and dword[anchor], 0
kfm2_LBB52_21:
        and qword[edit_error], 0
        jmp kfm2_LBB52_22
kfm2_LBB52_24:
        test dl, 3
        je kfm2_LBB52_32
        cmp ebx, 64
        jne kfm2_LBB52_32
        call current
        test rax, rax
        je kfm2_LBB52_22
        test byte[rax + 12], 2
        jne kfm2_LBB52_22
        mov rsi, qword[rax + 16]
        push 10
kfm2_LBB52_18:
        pop rdi
        call begin_name
        jmp kfm2_LBB52_22
kfm2_LBB52_29:
        lea ecx, [rbx - 45]
        cmp ecx, 1
        ja kfm2_LBB52_35
        mov eax, dword[caret]
        mov r14d, dword[anchor]
        cmp eax, r14d
        jne kfm2_LBB52_41
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov r14d, eax
        xor r15d, r15d
        jmp kfm2_LBB52_42
kfm2_LBB52_32:
        lea ecx, [rbx - 59]
        test dl, 8
        je kfm2_LBB52_38
        cmp ecx, 1
        ja kfm2_LBB52_38
        xor edi, edi
        cmp ebx, 60
        sete dil
        call choose_disk
        jmp kfm2_LBB52_22
kfm2_LBB52_35:
        cmp ebx, 47
        jne kfm2_LBB52_8
        lea rdi, [name_shortcut.edit_scratch]
        mov esi, 4096
        call text_clip_read
        test rax, rax
        jle kfm2_LBB52_49
        lea rdi, [name_shortcut.edit_scratch]
        push 1
        pop rdx
        mov esi, eax
        call replace_text
        jmp kfm2_LBB52_22
kfm2_LBB52_38:
        test dl, 8
        je kfm2_LBB52_46
        cmp ebx, 28
        jne kfm2_LBB52_46
        call show_file_info
        jmp kfm2_LBB52_22
kfm2_LBB52_41:
        mov r15d, r14d
        cmovb r15d, eax
        cmova r14d, eax
kfm2_LBB52_42:
        mov esi, r14d
        sub esi, r15d
        jbe kfm2_LBB52_44
        mov eax, r15d
        lea rdi, [prompt]
        add rdi, rax
        call text_clip_push
        test rax, rax
        js kfm2_LBB52_50
kfm2_LBB52_44:
        cmp ebx, 45
        jne kfm2_LBB52_21
        mov dword[anchor], r15d
        mov dword[caret], r14d
        lea rdi, [kfm2_L_str_7]
        xor esi, esi
        xor edx, edx
        call replace_text
        jmp kfm2_LBB52_21
kfm2_LBB52_46:
        test dl, 7
        je kfm2_LBB52_52
        cmp ebx, 17
        jne kfm2_LBB52_52
        shr edx, 2
        and edx, 1
        mov edi, edx
        call set_wallpaper
        jmp kfm2_LBB52_22
kfm2_LBB52_49:
        lea rax, [kfm2_L_str_106]
        jmp kfm2_LBB52_51
kfm2_LBB52_50:
        lea rax, [kfm2_L_str_105]
kfm2_LBB52_51:
        mov qword[edit_error], rax
kfm2_LBB52_22:
        xor eax, eax
kfm2_LBB52_23:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB52_52:
        test dl, 4
        je kfm2_LBB52_55
        lea esi, [rbx - 61]
        cmp esi, 3
        ja kfm2_LBB52_55
        mov rdi, r14
        call sort_pane
        jmp kfm2_LBB52_22
kfm2_LBB52_55:
        test dl, 15
        je kfm2_LBB52_57
        cmp ecx, 10
        setb cl
        lea esi, [rbx - 87]
        cmp esi, 2
        setb sil
        or sil, cl
        jne kfm2_LBB52_22
kfm2_LBB52_57:
        test dl, 4
        je kfm2_LBB52_61
        lea ecx, [rbx - 45]
        cmp ecx, 1
        ja kfm2_LBB52_61
        xor esi, esi
        cmp ebx, 45
        setne sil
        add esi, 3
        mov rdi, r14
        call collect_file_list
        test rax, rax
        je kfm2_LBB52_79
kfm2_LBB52_60:
        mov qword[status], rax
        jmp kfm2_LBB52_22
kfm2_LBB52_61:
        test dl, 4
        je kfm2_LBB52_76
        cmp ebx, 47
        jne kfm2_LBB52_76
        mov r14, qword[media_generation]
        call ft_allocate
        test eax, eax
        je kfm2_LBB52_90
        mov rdi, qword[transfer]
        lea rdx, [ft_seen]
        mov esi, 1048576
        call ft_read
        mov rbx, rax
        add rax, -1048577
        lea r15, [kfm2_L_str_153]
        cmp rax, -1048552
        jb kfm2_LBB52_91
        mov r13, qword[transfer]
        cmp dword[r13], 826690635
        jne kfm2_LBB52_91
        mov r12d, dword[r13 + 4]
        lea eax, [r12 - 3]
        cmp eax, 1
        ja kfm2_LBB52_91
        mov eax, dword[r13 + 16]
        mov dword[rbp - 48], eax
        test eax, eax
        je kfm2_LBB52_91
        cmp qword[r13 + 8], r14
        jne kfm2_LBB52_122
        mov dword[ft_used], ebx
        lea esi, [rbx - 24]
        lea rdi, [r13 + 24]
        mov qword[rbp - 56], rdi
        mov dword[rbp - 44], esi
        call ft_length
        lea r15, [kfm2_L_str_155]
        test eax, eax
        je kfm2_LBB52_91
        mov r14d, eax
        cmp eax, dword[rbp - 44]
        sete al
        cmp r14d, 4096
        setae cl
        or cl, al
        jne kfm2_LBB52_91
        mov rdi, qword[rbp - 56]
        mov esi, r14d
        call ft_directory
        test eax, eax
        je kfm2_LBB52_91
        and r14d, 4088
        add r14d, 32
        cmp r14d, dword[r13 + 20]
        jne kfm2_LBB52_91
        lea r15, [kfm2_L_str_156]
        sub ebx, r14d
        jb kfm2_LBB52_91
        push 24
        pop rcx
        mov eax, ebx
        xor edx, edx
        div ecx
        cmp dword[rbp - 48], eax
        ja kfm2_LBB52_91
        cmp r12d, 3
        lea rax, [kfm2_L_str_157]
        lea rsi, [kfm2_L_str_158]
        cmove rsi, rax
        lea rdi, [ft_message]
        call ft_append
        mov esi, dword[r13 + 16]
        mov rdi, rax
        call ft_number
        cmp dword[r13 + 16], 1
        lea rcx, [kfm2_L_str_159]
        lea rsi, [kfm2_L_str_160]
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
        jmp kfm2_LBB52_22
kfm2_LBB52_76:
        test dl, 4
        je kfm2_LBB52_82
        cmp ebx, 19
        jne kfm2_LBB52_82
        mov rdi, r14
        call refresh_pane
        jmp kfm2_LBB52_22
kfm2_LBB52_79:
        mov rdi, qword[transfer]
        cmp dword[rdi + 16], 0
        je kfm2_LBB52_92
        mov esi, dword[ft_used]
        call ft_push
        test rax, rax
        je kfm2_LBB52_103
        lea rax, [kfm2_L_str_149]
        jmp kfm2_LBB52_60
kfm2_LBB52_82:
        test dl, 4
        je kfm2_LBB52_93
        cmp ebx, 78
        je kfm2_LBB52_86
        cmp ebx, 74
        je kfm2_LBB52_104
        cmp ebx, 30
        jne kfm2_LBB52_105
kfm2_LBB52_86:
        push 1
kfm2_LBB52_87:
        pop rsi
        mov rdi, r14
        jmp kfm2_LBB52_89
kfm2_LBB52_90:
        lea r15, [kfm2_L_str_152]
kfm2_LBB52_91:
        mov qword[status], r15
        jmp kfm2_LBB52_22
kfm2_LBB52_92:
        lea rax, [kfm2_L_str_148]
        jmp kfm2_LBB52_60
kfm2_LBB52_93:
        mov ecx, ebx
        and ecx, -257
kfm2_LBB52_94:
        cmp ebx, 14
        je kfm2_LBB52_121
        cmp ebx, 15
        je kfm2_LBB52_109
        cmp ebx, 327
        je kfm2_LBB52_120
        cmp ebx, 337
        je kfm2_LBB52_118
        cmp ebx, 329
        je kfm2_LBB52_107
        cmp ebx, 335
        je kfm2_LBB52_108
        cmp ebx, 336
        je kfm2_LBB52_114
        cmp ebx, 328
        jne kfm2_LBB52_110
        push -1
        jmp kfm2_LBB52_115
kfm2_LBB52_103:
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea rcx, [kfm2_L_str_150]
        lea rax, [kfm2_L_str_151]
        cmove rax, rcx
        jmp kfm2_LBB52_60
kfm2_LBB52_104:
        mov rdi, r14
        xor esi, esi
kfm2_LBB52_89:
        call mark_items
        jmp kfm2_LBB52_22
kfm2_LBB52_105:
        mov ecx, ebx
        and ecx, -257
        cmp ecx, 55
        jne kfm2_LBB52_94
        push 2
        jmp kfm2_LBB52_87
kfm2_LBB52_107:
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
        neg eax
        jmp kfm2_LBB52_119
kfm2_LBB52_108:
        mov rdi, r14
        mov esi, 32768
        jmp kfm2_LBB52_117
kfm2_LBB52_109:
        xor eax, 1
        mov dword[active], eax
        jmp kfm2_LBB52_22
kfm2_LBB52_110:
        cmp ecx, 82
        jne kfm2_LBB52_123
        call current
        test rax, rax
        je kfm2_LBB52_114
        mov cl, byte[rax + 12]
        test cl, 2
        jne kfm2_LBB52_114
        xor cl, 4
        mov byte[rax + 12], cl
kfm2_LBB52_114:
        push 1
kfm2_LBB52_115:
        pop rsi
        mov rdi, r14
        jmp kfm2_LBB52_117
kfm2_LBB52_118:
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
kfm2_LBB52_119:
        mov rdi, r14
        mov esi, eax
        jmp kfm2_LBB52_117
kfm2_LBB52_120:
        mov rdi, r14
        mov esi, -32768
kfm2_LBB52_117:
        call move_selection
        jmp kfm2_LBB52_22
kfm2_LBB52_121:
        mov rdi, r14
        call go_parent
        jmp kfm2_LBB52_22
kfm2_LBB52_122:
        lea r15, [kfm2_L_str_154]
        jmp kfm2_LBB52_91
kfm2_LBB52_123:
        cmp ebx, 28
        je kfm2_LBB52_127
        cmp ebx, 59
        je kfm2_LBB52_129
        cmp ebx, 62
        je kfm2_LBB52_130
        cmp ebx, 61
        jne kfm2_LBB52_131
kfm2_LBB52_127:
        xor edi, edi
        jmp kfm2_LBB52_128
kfm2_LBB52_129:
        mov dword[dialog], 1
        jmp kfm2_LBB52_22
kfm2_LBB52_130:
        push 1
        pop rdi
kfm2_LBB52_128:
        call open_item
        jmp kfm2_LBB52_22
kfm2_LBB52_131:
        cmp ebx, 63
        jne kfm2_LBB52_133
        push 5
        jmp kfm2_LBB52_143
kfm2_LBB52_133:
        cmp ebx, 64
        jne kfm2_LBB52_135
        push 6
        jmp kfm2_LBB52_143
kfm2_LBB52_135:
        push 1
        pop rax
        cmp ebx, 1
        je kfm2_LBB52_23
        cmp ebx, 339
        je kfm2_LBB52_142
        cmp ebx, 66
        je kfm2_LBB52_142
        cmp ebx, 67
        je kfm2_LBB52_145
        cmp ebx, 88
        je kfm2_LBB52_23
        cmp ebx, 65
        jne kfm2_LBB52_22
        push 3
        jmp kfm2_LBB52_143
kfm2_LBB52_142:
        push 7
kfm2_LBB52_143:
        pop rdi
        call begin_action
        jmp kfm2_LBB52_22
kfm2_LBB52_145:
        test dl, 15
        jne kfm2_LBB52_22
        push 4
        jmp kfm2_LBB52_143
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
        je kfm2_LBB56_7
        mov cl, byte[rax + 12]
        test cl, 2
        jne kfm2_LBB56_7
        test ebx, ebx
        setne dl
        test dl, cl
        jne kfm2_LBB56_7
        mov ecx, dword[active]
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        mov rsi, rax
        call item_path
        test eax, eax
        je kfm2_LBB56_4
        test ebx, ebx
        je kfm2_LBB56_6
        cmp ebx, 3
        lea rax, [kfm2_L_str_167]
        lea rdi, [kfm2_L_str_168]
        cmove rdi, rax
        lea rsi, [source_path]
        add rsp, 8
        pop rbx
        pop rbp
        jmp spawn_tool
kfm2_LBB56_4:
        lea rax, [kfm2_L_str_100]
        mov qword[status], rax
        jmp kfm2_LBB56_7
kfm2_LBB56_6:
        lea rbx, [source_path]
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        mov esi, eax
        mov rdi, rbx
        call text_clip_push
        test rax, rax
        lea rax, [kfm2_L_str_165]
        lea rcx, [kfm2_L_str_166]
        cmovs rcx, rax
        mov qword[status], rcx
kfm2_LBB56_7:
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
kfm2_LBB57_1:
        cmp rcx, rax
        jae kfm2_LBB57_5
        mov dl, byte[rdi]
        test dl, 2
        jne kfm2_LBB57_4
        xor r8d, r8d
        test dl, 4
        sete r8b
        cmp esi, 2
        cmovne r8d, esi
        shl r8b, 2
        and dl, -7
        or dl, r8b
        mov byte[rdi], dl
kfm2_LBB57_4:
        inc rcx
        add rdi, 24
        jmp kfm2_LBB57_1
kfm2_LBB57_5:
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
        jns kfm2_LBB58_2
        lea rax, [kfm2_L_str_169]
        mov qword[status], rax
kfm2_LBB58_2:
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
        je kfm2_LBB59_7
        test byte[rax + 12], 1
        jne kfm2_LBB59_7
        mov ecx, dword[active]
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        mov rsi, rax
        call item_path
        test eax, eax
        je kfm2_LBB59_3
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
        lea r14, [kfm2_L_str_171]
        cmp byte[rax + rbx], 0
        jne kfm2_LBB59_6
        lea rdx, [kfm2_L_str_170]
        lea rcx, [set_wallpaper.argument]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm2_LBB59_6
        jmp kfm2_LBB59_7
kfm2_LBB59_3:
        lea r14, [kfm2_L_str_161]
kfm2_LBB59_6:
        mov qword[status], r14
kfm2_LBB59_7:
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
        jb kfm2_LBB60_10
        cmp edi, 10
        je kfm2_LBB60_20
        cmp edi, 2
        je kfm2_LBB60_14
        cmp edi, 5
        je kfm2_LBB60_18
        cmp edi, 6
        je kfm2_LBB60_17
        cmp edi, 7
        je kfm2_LBB60_11
        cmp edi, 8
        je kfm2_LBB60_13
        cmp edi, 9
        je kfm2_LBB60_12
        cmp edi, 1
        jne kfm2_LBB60_21
        pop rbp
        jmp show_file_info
kfm2_LBB60_10:
        pop rbp
        jmp selected_path
kfm2_LBB60_11:
        push 3
        jmp kfm2_LBB60_19
kfm2_LBB60_12:
        push 4
        jmp kfm2_LBB60_19
kfm2_LBB60_13:
        push 7
        jmp kfm2_LBB60_19
kfm2_LBB60_14:
        call current
        test rax, rax
        je kfm2_LBB60_21
        test byte[rax + 12], 2
        jne kfm2_LBB60_21
        mov rsi, qword[rax + 16]
        push 10
        pop rdi
        pop rbp
        jmp begin_name
kfm2_LBB60_17:
        push 6
        jmp kfm2_LBB60_19
kfm2_LBB60_18:
        push 5
kfm2_LBB60_19:
        pop rdi
        pop rbp
        jmp begin_action
kfm2_LBB60_20:
        and dword[choice], 0
        mov eax, dword[settings]
        mov dword[pending], eax
        mov dword[dialog], 100
kfm2_LBB60_21:
        pop rbp
        ret
toggle_item:
        push rbp
        mov rbp, rsp
        cmp esi, dword[rdi + 4096]
        jae kfm2_LBB61_3
        mov eax, esi
        imul rax, rax, 24
        mov cl, byte[rdi + rax + 4156]
        test cl, 2
        jne kfm2_LBB61_3
        xor cl, 4
        mov byte[rdi + rax + 4156], cl
kfm2_LBB61_3:
        pop rbp
        ret
move_editor:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, esi
        xor eax, eax
        cmp edi, 327
        je kfm2_LBB62_13
        cmp edi, 331
        je kfm2_LBB62_5
        cmp edi, 333
        je kfm2_LBB62_9
        cmp edi, 335
        jne kfm2_LBB62_16
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        jmp kfm2_LBB62_13
kfm2_LBB62_5:
        mov edi, dword[caret]
        test ebx, ebx
        jne kfm2_LBB62_8
        mov eax, dword[anchor]
        cmp eax, edi
        jne kfm2_LBB62_7
kfm2_LBB62_8:
        call prev_char
        jmp kfm2_LBB62_13
kfm2_LBB62_9:
        mov edi, dword[caret]
        test ebx, ebx
        jne kfm2_LBB62_12
        mov eax, dword[anchor]
        cmp eax, edi
        jne kfm2_LBB62_11
kfm2_LBB62_12:
        call next_char
kfm2_LBB62_13:
        mov dword[caret], eax
        test ebx, ebx
        jne kfm2_LBB62_15
        mov dword[anchor], eax
kfm2_LBB62_15:
        and qword[edit_error], 0
        push 1
        pop rax
kfm2_LBB62_16:
        add rsp, 8
        pop rbx
        pop rbp
        ret
kfm2_LBB62_7:
        cmova eax, edi
        jmp kfm2_LBB62_13
kfm2_LBB62_11:
        cmovb eax, edi
        jmp kfm2_LBB62_13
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
        jne kfm2_LBB63_3
        cmp ebx, 1
        jne kfm2_LBB63_8
        lea rdi, [kfm2_L_str_110]
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp end_batch
kfm2_LBB63_3:
        cmp ebx, 1
        sete al
        cmp r15d, 1
        sete cl
        or cl, al
        je kfm2_LBB63_5
        cmp r15d, 8
        je kfm2_LBB63_6
        jmp kfm2_LBB63_7
kfm2_LBB63_5:
        mov eax, r15d
        xor eax, 8
        mov ecx, ebx
        xor ecx, 28
        or ecx, eax
        jne kfm2_LBB63_9
kfm2_LBB63_6:
        call stop_info
kfm2_LBB63_7:
        and dword[dialog], 0
kfm2_LBB63_8:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB63_9:
        cmp r15d, 8
        je kfm2_LBB63_8
        cmp r15d, 13
        ja kfm2_LBB63_42
        mov r14d, esi
        mov eax, 15384
        bt eax, r15d
        jae kfm2_LBB63_33
        cmp ebx, 28
        jne kfm2_LBB63_27
kfm2_LBB63_13:
        cmp r15d, 13
        ja kfm2_LBB63_16
        mov eax, 15384
        bt eax, r15d
        jae kfm2_LBB63_16
        lea rdi, [prompt]
        mov esi, 4096
        call ft_name
        test eax, eax
        je kfm2_LBB63_40
kfm2_LBB63_16:
        and dword[dialog], 0
        cmp r15d, 9
        je kfm2_LBB63_43
        cmp r15d, 10
        jne kfm2_LBB63_44
        mov eax, dword[active]
        imul rbx, rax, 790576
        add rbx, qword[panes]
        call current
        test rax, rax
        je kfm2_LBB63_41
        mov r14, rax
        test byte[rax + 12], 2
        jne kfm2_LBB63_41
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm2_LBB63_41
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je kfm2_LBB63_41
        mov rdi, qword[r14 + 16]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je kfm2_LBB63_8
        mov rdi, r14
        call source_matches
        test eax, eax
        je kfm2_LBB63_101
        lea rdi, [dest_path]
        lea rsi, [rbp - 112]
        call ft_stat
        cmp rax, -3
        jne kfm2_LBB63_102
        mov rcx, qword[media_generation]
        lea rsi, [source_path]
        lea rdx, [dest_path]
        push 3
        pop rdi
        call kfm_mutate
        test rax, rax
        je kfm2_LBB63_105
        cmp rax, -4
        lea rax, [kfm2_L_str_112]
        lea r12, [kfm2_L_str_129]
        jmp kfm2_LBB63_103
kfm2_LBB63_27:
        and qword[edit_error], 0
        mov edi, ebx
        xor esi, esi
        call move_editor
        test eax, eax
        jne kfm2_LBB63_8
        cmp ebx, 339
        je kfm2_LBB63_30
        cmp ebx, 14
        jne kfm2_LBB63_49
kfm2_LBB63_30:
        mov edi, dword[caret]
        cmp edi, dword[anchor]
        jne kfm2_LBB63_62
        cmp ebx, 14
        jne kfm2_LBB63_60
        call prev_char
        jmp kfm2_LBB63_61
kfm2_LBB63_33:
        cmp r15d, 2
        jne kfm2_LBB63_42
        cmp ebx, 328
        je kfm2_LBB63_36
        cmp ebx, 336
        jne kfm2_LBB63_53
kfm2_LBB63_36:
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
kfm2_LBB63_37:
        dec edx
        je kfm2_LBB63_39
        add ecx, eax
        cmovs ecx, esi
        cmp ecx, 54
        cmovge ecx, edi
        mov dword[volume_choice], ecx
        bt r15, rcx
        jae kfm2_LBB63_37
kfm2_LBB63_39:
        call reveal_disk
        jmp kfm2_LBB63_54
kfm2_LBB63_40:
        and dword[dialog], 0
kfm2_LBB63_41:
        lea rax, [kfm2_L_str_111]
        mov qword[status], rax
        jmp kfm2_LBB63_8
kfm2_LBB63_42:
        cmp ebx, 28
        jne kfm2_LBB63_8
        jmp kfm2_LBB63_13
kfm2_LBB63_43:
        push 9
        pop rdi
        jmp kfm2_LBB63_48
kfm2_LBB63_44:
        lea eax, [r15 - 3]
        cmp eax, 1
        ja kfm2_LBB63_47
        mov eax, dword[active]
        imul rbx, rax, 790576
        add rbx, qword[panes]
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je kfm2_LBB63_84
        xor eax, eax
        cmp r15d, 4
        sete al
        lea edi, [4*rax + 1]
        mov rcx, qword[media_generation]
        lea rsi, [dest_path]
        xor edx, edx
        call kfm_mutate
        jmp kfm2_LBB63_85
kfm2_LBB63_47:
        mov edi, r15d
kfm2_LBB63_48:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp launch_worker
kfm2_LBB63_49:
        lea eax, [r14 - 32]
        cmp eax, 1114080
        setb al
        lea ecx, [r14 - 57344]
        cmp ecx, -2048
        setb cl
        and cl, al
        cmp cl, 1
        jne kfm2_LBB63_8
        cmp r14d, 128
        jae kfm2_LBB63_89
        push 1
        jmp kfm2_LBB63_52
kfm2_LBB63_53:
        mov r15, qword[disk_choices]
kfm2_LBB63_54:
        test r15, r15
        je kfm2_LBB63_65
        lea eax, [rbx - 327]
        ror eax, 1
        cmp eax, 5
        ja kfm2_LBB63_65
        push 51
        pop rcx
        bt ecx, eax
        jae kfm2_LBB63_65
        cmp ebx, 329
        je kfm2_LBB63_59
        cmp ebx, 327
        jne kfm2_LBB63_63
kfm2_LBB63_59:
        bsf rax, r15
        jmp kfm2_LBB63_64
kfm2_LBB63_60:
        call next_char
kfm2_LBB63_61:
        mov dword[anchor], eax
kfm2_LBB63_62:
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
kfm2_LBB63_63:
        bsr rax, r15
kfm2_LBB63_64:
        mov dword[volume_choice], eax
        call reveal_disk
kfm2_LBB63_65:
        add r14d, -48
        cmp r14d, 5
        ja kfm2_LBB63_68
        mov rax, qword[volume_mask]
        bt rax, r14
        jae kfm2_LBB63_68
        mov dword[volume_choice], r14d
        call reveal_disk
kfm2_LBB63_68:
        cmp ebx, 28
        jne kfm2_LBB63_78
        mov r14d, dword[volume_choice]
        bt r15, r14
        jae kfm2_LBB63_8
        cmp r14d, 48
        jb kfm2_LBB63_76
        push 2
        pop r12
        mov edi, r14d
        call optical_drive
        mov r15d, eax
        call refresh_disk_choices
        xor r14d, r14d
        lea r13, [kfm2_L_str_123]
kfm2_LBB63_72:
        cmp r14, 6
        je kfm2_LBB63_77
        mov rax, qword[volume_mask]
        bt rax, r14
        jae kfm2_LBB63_75
        mov edi, r14d
        call optical_drive
        cmp eax, r15d
        je kfm2_LBB63_76
kfm2_LBB63_75:
        inc r14
        jmp kfm2_LBB63_72
kfm2_LBB63_76:
        mov eax, dword[dialog_pane]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        mov esi, r14d
        call set_volume
        mov eax, dword[dialog_pane]
        mov dword[active], eax
        xor r13d, r13d
        xor r12d, r12d
kfm2_LBB63_77:
        mov qword[status], r13
        mov dword[dialog], r12d
kfm2_LBB63_78:
        cmp ebx, 339
        je kfm2_LBB63_81
        cmp ebx, 338
        jne kfm2_LBB63_8
        push 2
        jmp kfm2_LBB63_82
kfm2_LBB63_81:
        push 1
kfm2_LBB63_82:
        pop rdi
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp change_tray
kfm2_LBB63_84:
        push -1
        pop rax
kfm2_LBB63_85:
        cmp r15d, 4
        jne kfm2_LBB63_87
        test rax, rax
        lea rcx, [kfm2_L_str_114]
        lea rdx, [kfm2_L_str_113]
        cmove rdx, rcx
        cmp rax, -4
        lea rcx, [kfm2_L_str_112]
        cmovne rcx, rdx
        mov qword[status], rcx
        test rax, rax
        jne kfm2_LBB63_8
        jmp kfm2_LBB63_88
kfm2_LBB63_87:
        test rax, rax
        lea rax, [kfm2_L_str_116]
        lea rcx, [kfm2_L_str_115]
        cmove rcx, rax
        mov qword[status], rcx
kfm2_LBB63_88:
        mov rdi, rbx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp load_pane
kfm2_LBB63_89:
        cmp r14d, 2048
        jae kfm2_LBB63_91
        push 2
kfm2_LBB63_52:
        pop rax
        jmp kfm2_LBB63_92
kfm2_LBB63_91:
        cmp r14d, 65536
        push 4
        pop rax
        sbb eax, 0
kfm2_LBB63_92:
        mov esi, eax
        mov rax, rsi
kfm2_LBB63_93:
        cmp rax, 1
        jbe kfm2_LBB63_95
        mov ecx, r14d
        and cl, 63
        or cl, -128
        mov byte[rbp + rax - 113], cl
        dec rax
        shr r14d, 6
        jmp kfm2_LBB63_93
kfm2_LBB63_95:
        cmp rsi, 1
        je kfm2_LBB63_98
        cmp esi, 2
        jne kfm2_LBB63_99
        mov eax, 192
        jmp kfm2_LBB63_100
kfm2_LBB63_98:
        xor eax, eax
        jmp kfm2_LBB63_100
kfm2_LBB63_99:
        xor eax, eax
        cmp esi, 3
        setne al
        or eax, 14
        shl eax, 4
kfm2_LBB63_100:
        or eax, r14d
        lea rdi, [rbp - 112]
        mov byte[rdi], al
        xor edx, edx
        call replace_text
        jmp kfm2_LBB63_8
kfm2_LBB63_101:
        lea r12, [kfm2_L_str_127]
        jmp kfm2_LBB63_104
kfm2_LBB63_102:
        test rax, rax
        lea rax, [kfm2_L_str_112]
        lea r12, [kfm2_L_str_128]
kfm2_LBB63_103:
        cmove r12, rax
kfm2_LBB63_104:
        mov qword[status], r12
        jmp kfm2_LBB63_8
kfm2_LBB63_105:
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
        jne kfm2_LBB63_107
        mov rdi, r14
        call load_pane
kfm2_LBB63_107:
        mov r13d, dword[rbx + 4096]
        lea r15, [rbx + 4160]
        xor r14d, r14d
        lea r12, [kfm2_L_str_130]
kfm2_LBB63_108:
        cmp r13, r14
        je kfm2_LBB63_104
        mov rdi, qword[r15]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je kfm2_LBB63_111
        inc r14
        add r15, 24
        jmp kfm2_LBB63_108
kfm2_LBB63_111:
        mov rdi, rbx
        mov esi, r14d
        call move_selection
        jmp kfm2_LBB63_104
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
kfm2_LBB64_1:
        cmp rax, rcx
        je kfm2_LBB64_3
        mov sil, byte[r14 + rcx]
        mov byte[rcx + rdx], sil
        inc rcx
        jmp kfm2_LBB64_1
kfm2_LBB64_3:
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
        je kfm2_LBB65_1
        xorps xmm0, xmm0
        movaps dqword[totals+16], xmm0
        movaps dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        xor eax, eax
kfm2_LBB65_5:
        mov dword[info+8], eax
        call clock_ticks
        mov qword[info+16], rax
        mov dword[info], 1
        mov dword[dialog], 8
        add rsp, 8
        pop rbx
        pop rbp
        jmp advance_info
kfm2_LBB65_1:
        cmp dword[rbx + 4096], 0
        je kfm2_LBB65_6
        mov eax, dword[rbx + 4100]
        imul rax, rax, 24
        test byte[rbx + rax + 4156], 2
        jne kfm2_LBB65_6
        xorps xmm0, xmm0
        movaps dqword[totals+16], xmm0
        movaps dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        mov eax, dword[rbx + 4100]
        jmp kfm2_LBB65_5
kfm2_LBB65_6:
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
        je kfm2_LBB66_5
        mov rbx, rdi
        mov eax, dword[rdi + 4100]
        imul rax, rax, 24
        mov r14, qword[rdi + rax + 4160]
        call arrange
        mov eax, dword[rbx + 4096]
        lea rdx, [rbx + 4160]
        xor ecx, ecx
kfm2_LBB66_2:
        cmp rax, rcx
        je kfm2_LBB66_5
        cmp qword[rdx], r14
        je kfm2_LBB66_6
        inc rcx
        add rdx, 24
        jmp kfm2_LBB66_2
kfm2_LBB66_5:
        pop rbx
        pop r14
        pop rbp
        ret
kfm2_LBB66_6:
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
        je kfm2_LBB67_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        xor r15d, r15d
kfm2_LBB67_2:
        mov ecx, r15d
        inc r15d
        cmp byte[rbx + rcx], 0
        jne kfm2_LBB67_2
        lea edx, [r15 - 1]
        cmp eax, edx
        cmovb edx, eax
kfm2_LBB67_4:
        cmp rcx, rax
        jbe kfm2_LBB67_5
        dec r15d
        cmp byte[rbx + rcx - 1], 47
        lea rcx, [rcx - 1]
        jne kfm2_LBB67_4
        jmp kfm2_LBB67_7
kfm2_LBB67_8:
        ret
kfm2_LBB67_5:
        mov r15d, edx
kfm2_LBB67_7:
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
        je kfm2_LBB68_11
        mov r14, rax
        test ebx, ebx
        sete cl
        mov al, byte[rax + 12]
        test al, 1
        sete dl
        or dl, cl
        cmp dl, 1
        jne kfm2_LBB68_11
        mov ecx, dword[active]
        imul r15, rcx, 790576
        add r15, qword[panes]
        test al, 2
        jne kfm2_LBB68_12
        mov rdi, r15
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm2_LBB68_4
        test byte[r14 + 12], 1
        jne kfm2_LBB68_13
        test ebx, ebx
        jne kfm2_LBB68_8
        lea rdi, [source_path]
        call kfm_open
        test rax, rax
        jns kfm2_LBB68_11
kfm2_LBB68_8:
        lea rdx, [kfm2_L_str_162]
        lea rcx, [source_path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns kfm2_LBB68_11
        lea rax, [kfm2_L_str_163]
        jmp kfm2_LBB68_10
kfm2_LBB68_12:
        mov rdi, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp go_parent
kfm2_LBB68_4:
        lea rax, [kfm2_L_str_161]
kfm2_LBB68_10:
        mov qword[status], rax
kfm2_LBB68_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB68_13:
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
        ja kfm2_LBB69_3
        lea rsi, [kfm2_L_str_7]
        mov edi, ebx
kfm2_LBB69_2:
        pop rbx
        pop r14
        pop rbp
        jmp begin_name
kfm2_LBB69_3:
        call current
        mov r14, rax
        mov eax, dword[active]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        call marked_count
        test eax, eax
        je kfm2_LBB69_5
        mov dword[dialog], ebx
kfm2_LBB69_10:
        pop rbx
        pop r14
        pop rbp
        ret
kfm2_LBB69_5:
        test r14, r14
        je kfm2_LBB69_10
        test byte[r14 + 12], 2
        jne kfm2_LBB69_10
        lea eax, [rbx - 5]
        cmp eax, 1
        ja kfm2_LBB69_9
        xor edi, edi
        cmp ebx, 5
        setne dil
        add edi, 11
        mov rsi, qword[r14 + 16]
        jmp kfm2_LBB69_2
kfm2_LBB69_9:
        mov dword[dialog], 7
        jmp kfm2_LBB69_10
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
        jbe kfm2_LBB70_1
        test r12d, r12d
        setne r10b
        mov r9b, byte[single_component]
        and r10b, r9b
        xor r11d, r11d
        mov r12, 35184372090881
kfm2_LBB70_3:
        cmp rsi, r11
        je kfm2_LBB70_12
        movzx r13d, byte[rbx + r11]
        cmp r13d, 32
        jb kfm2_LBB70_9
        cmp r13b, 127
        je kfm2_LBB70_9
        test r10b, r10b
        je kfm2_LBB70_11
        add r13d, -47
        cmp r13d, 45
        ja kfm2_LBB70_11
        bt r12, r13
        jb kfm2_LBB70_9
kfm2_LBB70_11:
        inc r11
        jmp kfm2_LBB70_3
kfm2_LBB70_1:
        lea rax, [kfm2_L_str_107]
        jmp kfm2_LBB70_10
kfm2_LBB70_9:
        lea rcx, [kfm2_L_str_108]
        lea rax, [kfm2_L_str_109]
        test r9b, 1
        cmovne rax, rcx
        jmp kfm2_LBB70_10
kfm2_LBB70_12:
        lea r9d, [rdx + r15]
        cmp r9d, r8d
        jbe kfm2_LBB70_16
        lea r10d, [rax + 1]
        mov r11d, r8d
        add r15d, eax
        add r15d, edx
        sub r15d, r8d
kfm2_LBB70_14:
        cmp r10, r11
        jbe kfm2_LBB70_17
        mov al, byte[r10 + r14 - 1]
        dec r10
        mov r8d, r15d
        mov byte[r8 + r14], al
        dec r15d
        jmp kfm2_LBB70_14
kfm2_LBB70_16:
        jae kfm2_LBB70_17
        mov r10d, r9d
kfm2_LBB70_23:
        cmp r8d, eax
        ja kfm2_LBB70_17
        mov r11d, r8d
        mov r11b, byte[r11 + r14]
        mov r15d, r10d
        mov byte[r15 + r14], r11b
        inc r8d
        inc r10d
        jmp kfm2_LBB70_23
kfm2_LBB70_17:
        cmp rdi, rcx
        cmovb rcx, rdi
        xor eax, eax
kfm2_LBB70_18:
        cmp rsi, rax
        je kfm2_LBB70_19
        mov dil, byte[rbx + rax]
        lea r8d, [rcx + rax]
        mov byte[r8 + r14], dil
        inc rax
        jmp kfm2_LBB70_18
kfm2_LBB70_19:
        cmp dword[view_start], edx
        jbe kfm2_LBB70_21
        mov dword[view_start], edx
kfm2_LBB70_21:
        mov dword[anchor], r9d
        mov dword[caret], r9d
        xor eax, eax
kfm2_LBB70_10:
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
        je kfm2_LBB71_1
        mov eax, edi
        mov ecx, edi
        dec rcx
        lea rdx, [prompt]
kfm2_LBB71_3:
        test ecx, ecx
        je kfm2_LBB71_1
        mov esi, ecx
        dec rcx
        dec eax
        cmp byte[rsi + rdx], -64
        jl kfm2_LBB71_3
        jmp kfm2_LBB71_5
kfm2_LBB71_1:
        xor eax, eax
kfm2_LBB71_5:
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
        je kfm2_LBB72_2
        mov ebx, dword[batch+8]
kfm2_LBB72_2:
        test r14, r14
        setne r12b
        lea rsi, [kfm2_L_str_117]
        cmovne rsi, r14
        lea r15, [batch_message]
        mov rdi, r15
        call ft_append
        lea rsi, [kfm2_L_str_51]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        lea rsi, [kfm2_L_str_52]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+4]
        mov rdi, rax
        call ft_number
        lea rsi, [kfm2_L_str_118]
        mov rdi, rax
        call ft_append
        and dword[dialog], 0
        mov qword[status], r15
        mov eax, dword[batch+4128]
        test eax, eax
        sete cl
        or cl, r12b
        je kfm2_LBB72_3
        test eax, eax
        sete cl
        mov eax, dword[batch+4152]
        mov edx, eax
        or edx, ebx
        setne dl
        or dl, cl
        jne kfm2_LBB72_9
        mov qword[status], r14
        xor eax, eax
        jmp kfm2_LBB72_9
kfm2_LBB72_3:
        cmp dword[batch], 6
        jne kfm2_LBB72_4
        mov rdi, qword[ft_seen]
        call ft_pop_at
        cmp dword[batch], 6
        lea rax, [kfm2_L_str_119]
        lea rsi, [kfm2_L_str_120]
        cmove rsi, rax
        jmp kfm2_LBB72_6
kfm2_LBB72_4:
        lea rsi, [kfm2_L_str_120]
kfm2_LBB72_6:
        lea rdi, [batch_message]
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        cmp ebx, 1
        lea rcx, [kfm2_L_str_121]
        lea rsi, [kfm2_L_str_122]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        mov eax, dword[batch+4152]
kfm2_LBB72_9:
        or ebx, eax
        je kfm2_LBB72_10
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
kfm2_LBB72_10:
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
kfm2_LBB73_1:
        cmp rcx, rsi
        je kfm2_LBB73_2
        bt rdx, rsi
        adc eax, 0
        inc rsi
        jmp kfm2_LBB73_1
kfm2_LBB73_2:
        mov ecx, dword[volume_scroll]
        cmp eax, ecx
        jb kfm2_LBB73_5
        add ecx, 5
        cmp eax, ecx
        jb kfm2_LBB73_6
        add eax, -4
kfm2_LBB73_5:
        mov dword[volume_scroll], eax
kfm2_LBB73_6:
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
        js kfm2_LBB74_5
        mov edx, ebx
        mov ecx, eax
        push 13
        pop rdi
        push 75
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        je kfm2_LBB74_3
        lea rax, [kfm2_L_str_126]
        jmp kfm2_LBB74_4
kfm2_LBB74_3:
        call refresh_disk_choices
        mov dword[dialog], 2
        cmp ebx, 2
        lea rcx, [kfm2_L_str_124]
        lea rax, [kfm2_L_str_125]
        cmove rax, rcx
kfm2_LBB74_4:
        mov qword[status], rax
kfm2_LBB74_5:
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
        je kfm2_LBB75_1
kfm2_LBB75_11:
        mov eax, ecx
        pop rbx
        pop r14
        pop rbp
        ret
kfm2_LBB75_1:
        cmp byte[rbx], 46
        jne kfm2_LBB75_5
        cmp eax, 1
        je kfm2_LBB75_11
        cmp eax, 2
        jne kfm2_LBB75_5
        cmp byte[rbx + 1], 46
        je kfm2_LBB75_11
kfm2_LBB75_5:
        mov edx, eax
        xor esi, esi
        mov rdi, 35184372090881
kfm2_LBB75_6:
        cmp rdx, rsi
        je kfm2_LBB75_7
        movzx r8d, byte[rbx + rsi]
        xor ecx, ecx
        lea r9d, [r8 - 47]
        cmp r9d, 45
        ja kfm2_LBB75_10
        bt rdi, r9
        jb kfm2_LBB75_11
kfm2_LBB75_10:
        inc rsi
        cmp r8b, 31
        ja kfm2_LBB75_6
        jmp kfm2_LBB75_11
kfm2_LBB75_7:
        mov ecx, eax
        jmp kfm2_LBB75_11
launch_worker:
        cmp qword[worker_pid], 0
        je kfm2_LBB76_3
        lea rax, [kfm2_L_str_131]
        mov qword[status], rax
        ret
kfm2_LBB76_3:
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
        jne kfm2_LBB76_5
        mov r13, qword[ft_seen]
        push 9
        pop r12
        mov r15, rbx
kfm2_LBB76_26:
        call ft_revision
        cmp r13, rax
        jne kfm2_LBB76_27
        mov dword[rbp - 44], r12d
        mov rsi, r13
        lea r13, [rbp - 80]
        mov rdi, r13
        mov qword[rbp - 56], rsi
        call decimal
        mov rax, qword[transfer]
        mov eax, dword[rax + 4]
        cmp eax, 5066582
        lea rcx, [kfm2_L_str_139]
        lea rdx, [kfm2_L_str_140]
        cmove rdx, rcx
        cmp eax, 3
        cmove rdx, rcx
        cmp r14d, 7
        lea rsi, [kfm2_L_str_138]
        cmovne rsi, rdx
        lea rdi, [dest_path]
        call ft_append
        mov rdi, rax
        mov rsi, r13
        call ft_append
        lea rsi, [kfm2_L_str_51]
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
        jle kfm2_LBB76_30
        lea rax, [kfm2_L_str_141]
        mov edx, dword[rbp - 44]
        jmp kfm2_LBB76_32
kfm2_LBB76_5:
        lea eax, [r14 - 11]
        mov cl, 1
        mov edx, r14d
        cmp eax, 1
        ja kfm2_LBB76_12
        call current
        test rax, rax
        je kfm2_LBB76_36
        test byte[rax + 12], 2
        jne kfm2_LBB76_36
        mov rax, qword[rax + 16]
        xor ecx, ecx
        lea rdx, [prompt]
kfm2_LBB76_9:
        mov edi, ecx
        mov sil, byte[rdi + rdx]
        mov dil, byte[rax + rdi]
        test sil, sil
        je kfm2_LBB76_11
        inc ecx
        cmp sil, dil
        je kfm2_LBB76_9
kfm2_LBB76_11:
        cmp sil, dil
        sete cl
        xor edx, edx
        cmp r14d, 11
        setne dl
        add edx, 5
kfm2_LBB76_12:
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
        jne kfm2_LBB76_38
        mov dword[rbp - 44], r12d
        mov rax, qword[transfer]
        mov r12d, dword[rax + 16]
        test r12d, r12d
        je kfm2_LBB76_14
        cmp byte[rbp - 56], 0
        je kfm2_LBB76_16
kfm2_LBB76_21:
        cmp r14d, 7
        jne kfm2_LBB76_24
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
        je kfm2_LBB76_23
kfm2_LBB76_24:
        call ft_revision
        mov r13, rax
        mov rdi, qword[transfer]
        mov esi, dword[ft_used]
        call ft_push
        test rax, rax
        je kfm2_LBB76_25
        lea rax, [kfm2_L_str_136]
        jmp kfm2_LBB76_37
kfm2_LBB76_27:
        lea rax, [kfm2_L_str_137]
        jmp kfm2_LBB76_37
kfm2_LBB76_36:
        lea rax, [kfm2_L_str_132]
        jmp kfm2_LBB76_37
kfm2_LBB76_30:
        mov rdi, r12
        mov rsi, r15
        call ft_append
        lea rdx, [kfm2_L_str_142]
        lea rcx, [dest_path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        mov edx, dword[rbp - 44]
        jle kfm2_LBB76_31
        cmp r14d, 7
        setne cl
        mov qword[worker_pid], rax
        lea rax, [kfm2_L_str_144]
        mov qword[status], rax
        cmp edx, 6
        setne al
        test cl, al
        jne kfm2_LBB76_38
        mov rdi, rbx
        xor esi, esi
        call mark_items
        jmp kfm2_LBB76_38
kfm2_LBB76_31:
        lea rax, [kfm2_L_str_143]
kfm2_LBB76_32:
        mov qword[status], rax
        cmp edx, 9
        mov rdi, qword[rbp - 56]
        je kfm2_LBB76_38
        call ft_pop_at
        jmp kfm2_LBB76_38
kfm2_LBB76_14:
        lea rax, [kfm2_L_str_133]
        jmp kfm2_LBB76_37
kfm2_LBB76_16:
        mov qword[rbp - 56], rax
        lea rdi, [prompt]
        mov esi, 4096
        call ft_name
        test eax, eax
        sete dl
        cmp r12d, 1
        setne cl
        or cl, dl
        jne kfm2_LBB76_19
        lea rdi, [ft_target]
        lea rdx, [prompt]
        mov rsi, r13
        mov ecx, eax
        mov r12, rax
        call ft_join
        test eax, eax
        je kfm2_LBB76_19
        mov rdx, r12
        mov edi, dword[ft_used]
        mov eax, 1048576
        sub eax, edi
        cmp edx, eax
        jae kfm2_LBB76_19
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
        jmp kfm2_LBB76_21
kfm2_LBB76_19:
        lea rax, [kfm2_L_str_134]
        jmp kfm2_LBB76_37
kfm2_LBB76_25:
        inc r13
        mov r12d, dword[rbp - 44]
        jmp kfm2_LBB76_26
kfm2_LBB76_23:
        lea rax, [kfm2_L_str_135]
kfm2_LBB76_37:
        mov qword[status], rax
kfm2_LBB76_38:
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
        jb kfm2_LBB77_5
        mov ecx, eax
        cmp byte[r15 + rcx - 1], 47
        je kfm2_LBB77_3
        inc eax
        mov byte[r15 + rcx], 47
        mov rcx, rax
kfm2_LBB77_3:
        add r15, rcx
        mov esi, 4096
        sub esi, eax
        mov rdi, r15
        mov rdx, rbx
        call copy_text
        test eax, eax
        je kfm2_LBB77_5
        mov eax, eax
        xor r14d, r14d
        cmp byte[rbx + rax], 0
        sete r14b
kfm2_LBB77_5:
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
        jne kfm2_LBB79_4
        mov rcx, qword[rbp - 80]
        cmp rcx, qword[rbx]
        jne kfm2_LBB79_4
        movzx ecx, byte[rbx + 13]
        cmp qword[rbp - 72], rcx
        jne kfm2_LBB79_4
        mov ecx, dword[rbx + 8]
        xor eax, eax
        cmp ecx, dword[rbp - 64]
        sete al
kfm2_LBB79_4:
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
        lea rax, [kfm2_L_str_145]
        cmp ecx, -4095
        jb kfm2_LBB80_13
        mov r13, rax
        mov rdi, r12
        mov r14, rsi
        call ft_directory
        test eax, eax
        je kfm2_LBB80_2
        call ft_allocate
        test eax, eax
        mov rax, r13
        je kfm2_LBB80_13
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
kfm2_LBB80_5:
        cmp rcx, rdx
        je kfm2_LBB80_10
        cmp rdx, rax
        jae kfm2_LBB80_7
        mov sil, byte[r12 + rdx]
        jmp kfm2_LBB80_9
kfm2_LBB80_7:
        xor esi, esi
kfm2_LBB80_9:
        mov byte[rdi + rdx], sil
        inc rdx
        jmp kfm2_LBB80_5
kfm2_LBB80_10:
        mov qword[rbp - 88], rdi
        mov rdi, r12
        call marked_count
        lea rsi, [r12 + 4144]
        xor r14d, r14d
        mov qword[rbp - 80], r12
        mov dword[rbp - 44], eax
        mov qword[rbp - 72], rsi
kfm2_LBB80_11:
        mov ecx, dword[r12 + 4096]
        cmp r14, rcx
        jae kfm2_LBB80_12
        imul rdx, r14, 24
        mov cl, byte[rsi + rdx + 12]
        test cl, 2
        jne kfm2_LBB80_30
        test eax, eax
        je kfm2_LBB80_17
        test cl, 4
        jne kfm2_LBB80_18
        jmp kfm2_LBB80_30
kfm2_LBB80_17:
        mov ecx, dword[r12 + 4100]
        cmp r14, rcx
        jne kfm2_LBB80_30
kfm2_LBB80_18:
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
        je kfm2_LBB80_19
        mov r13d, eax
        lea rdi, [ft_source]
        mov rsi, qword[rbp - 88]
        mov rdx, r15
        mov ecx, eax
        call ft_join
        test eax, eax
        je kfm2_LBB80_19
        mov eax, r13d
        and eax, -8
        lea ecx, [rax + 24]
        mov edx, 1048576
        sub edx, ebx
        cmp ecx, edx
        ja kfm2_LBB80_22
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
kfm2_LBB80_24:
        cmp rax, rdi
        je kfm2_LBB80_29
        cmp rdi, rsi
        jae kfm2_LBB80_26
        mov r8b, byte[r15 + rdi]
        jmp kfm2_LBB80_28
kfm2_LBB80_26:
        xor r8d, r8d
kfm2_LBB80_28:
        mov byte[rdx + rdi + 16], r8b
        inc rdi
        jmp kfm2_LBB80_24
kfm2_LBB80_29:
        add ebx, ecx
        mov dword[ft_used], ebx
        mov rax, qword[rbp - 64]
        inc dword[rax + 16]
        mov eax, dword[rbp - 44]
        mov rsi, qword[rbp - 72]
kfm2_LBB80_30:
        inc r14
        jmp kfm2_LBB80_11
kfm2_LBB80_2:
        mov rax, r13
        jmp kfm2_LBB80_13
kfm2_LBB80_12:
        xor eax, eax
        jmp kfm2_LBB80_13
kfm2_LBB80_19:
        lea rax, [kfm2_L_str_146]
        jmp kfm2_LBB80_13
kfm2_LBB80_22:
        lea rax, [kfm2_L_str_147]
kfm2_LBB80_13:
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
        jb kfm2_LBB81_1
        mov ecx, eax
        xor edx, edx
kfm2_LBB81_4:
        cmp rcx, rdx
        je kfm2_LBB81_5
        mov sil, byte[r12 + rdx]
        mov byte[r15 + rdx], sil
        inc rdx
        jmp kfm2_LBB81_4
kfm2_LBB81_5:
        cmp byte[r15 + rcx - 1], 47
        je kfm2_LBB81_7
        inc eax
        mov byte[r15 + rcx], 47
kfm2_LBB81_7:
        lea ecx, [rax + rbx]
        cmp ecx, 4095
        jbe kfm2_LBB81_8
kfm2_LBB81_1:
        xor eax, eax
kfm2_LBB81_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB81_8:
        inc ebx
        mov ecx, eax
        xor edx, edx
        push 1
        pop rax
kfm2_LBB81_9:
        cmp rbx, rdx
        je kfm2_LBB81_2
        mov sil, byte[r14 + rdx]
        lea edi, [rcx + rdx]
        mov byte[r15 + rdi], sil
        inc rdx
        jmp kfm2_LBB81_9
ft_directory:
        xor eax, eax
        mov ecx, 0
        cmp esi, 3
        jb kfm2_LBB82_3
        mov dl, byte[rdi]
        add dl, -48
        mov ecx, 0
        cmp dl, 9
        ja kfm2_LBB82_3
        xor ecx, ecx
        cmp byte[rdi + 1], 58
        sete cl
        add ecx, ecx
kfm2_LBB82_3:
        mov edx, ecx
        cmp byte[rdi + rdx], 47
        jne kfm2_LBB82_21
        push rbp
        mov rbp, rsp
        push rbx
        mov edx, esi
        push 1
        pop r8
kfm2_LBB82_5:
        mov r9d, ecx
        lea r10d, [r9 + 1]
        cmp r10d, esi
        jae kfm2_LBB82_6
        mov r11d, r10d
        mov rcx, r11
kfm2_LBB82_8:
        cmp rdx, rcx
        je kfm2_LBB82_14
        movzx ebx, byte[rdi + rcx]
        cmp ebx, 47
        je kfm2_LBB82_15
        cmp ebx, 58
        je kfm2_LBB82_20
        cmp ebx, 92
        je kfm2_LBB82_20
        cmp bl, 32
        jb kfm2_LBB82_20
        inc rcx
        jmp kfm2_LBB82_8
kfm2_LBB82_14:
        mov ecx, edx
kfm2_LBB82_15:
        mov ebx, ecx
        sub ebx, r10d
        je kfm2_LBB82_20
        cmp byte[rdi + r11], 46
        jne kfm2_LBB82_5
        cmp ebx, 2
        je kfm2_LBB82_19
        cmp ebx, 1
        jne kfm2_LBB82_5
        jmp kfm2_LBB82_20
kfm2_LBB82_19:
        add r9d, 2
        cmp byte[rdi + r9], 46
        jne kfm2_LBB82_5
        jmp kfm2_LBB82_20
kfm2_LBB82_6:
        mov eax, r8d
kfm2_LBB82_20:
        pop rbx
        pop rbp
kfm2_LBB82_21:
        ret
ft_allocate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        cmp qword[transfer], 0
        jne kfm2_LBB83_4
        mov edi, 1048576
        call ft_workspace
        test rax, rax
        jle kfm2_LBB83_2
        mov qword[transfer], rax
        jmp kfm2_LBB83_4
kfm2_LBB83_2:
        xor ebx, ebx
kfm2_LBB83_4:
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
kfm2_LBB84_1:
        cmp r15d, ebx
        je kfm2_LBB84_4
        cmp ebx, dword[r14 + 4096]
        jae kfm2_LBB84_4
        mov rdi, r14
        mov esi, ebx
        call toggle_item
        inc ebx
        jmp kfm2_LBB84_1
kfm2_LBB84_4:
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
        jb kfm2_LBB86_2
        mov qword[batch+4184], rax
        push 1
        pop rcx
kfm2_LBB86_2:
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
        jb kfm2_LBB87_2
        add eax, -8
        shl rax, 4
        lea rdi, [rax + r14]
        add rdi, 24
        call close_info_frame
        mov eax, dword[info+12]
kfm2_LBB87_2:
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
idle_close:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rsi, qword[rdi]
        test rsi, rsi
        je kfm2_LBB88_2
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm2_LBB88_2:
        and qword[rbx], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
exact_name:
        push rbp
        mov rbp, rsp
        xor eax, eax
kfm2_LBB89_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je kfm2_LBB89_4
        cmp cl, dl
        jne kfm2_LBB89_4
        inc rax
        jmp kfm2_LBB89_1
kfm2_LBB89_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
idle_find:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rsi
        mov r12d, dword[rdi + 4096]
        mov qword[rbp - 48], rdi
        lea r15, [rdi + 4144]
        xor r14d, r14d
        mov qword[rbp - 56], r12
kfm2_LBB90_1:
        cmp r14d, r12d
        jae kfm2_LBB90_2
        lea r13d, [r12 + r14]
        shr r13d, 1
        imul rdi, r13, 24
        add rdi, r15
        mov rax, qword[rbp - 48]
        mov edx, dword[rax + 4108]
        mov rsi, rbx
        call precedes
        test eax, eax
        je kfm2_LBB90_6
        inc r13d
        mov r14d, r13d
        jmp kfm2_LBB90_1
kfm2_LBB90_6:
        mov r12d, r13d
        jmp kfm2_LBB90_1
kfm2_LBB90_2:
        mov r13d, r14d
        imul rax, r13, 24
        mov rcx, qword[rbp - 48]
        lea r15, [rcx + rax]
        add r15, 4120
        dec r13
        mov r14, qword[rbp - 56]
kfm2_LBB90_3:
        inc r13
        cmp r13, r14
        jae kfm2_LBB90_4
        lea rsi, [r15 + 24]
        mov rax, qword[rbp - 48]
        mov edx, dword[rax + 4108]
        mov rdi, rbx
        call precedes
        test eax, eax
        jne kfm2_LBB90_4
        mov rdi, qword[rbx + 16]
        mov rsi, qword[r15 + 40]
        add r15, 24
        call exact_name
        test eax, eax
        je kfm2_LBB90_3
        jmp kfm2_LBB90_10
kfm2_LBB90_4:
        xor r15d, r15d
kfm2_LBB90_10:
        mov rax, r15
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        dd kfm2_L_str_44-option_labels.rel
        dd kfm2_L_str_45-option_labels.rel
        dd kfm2_L_str_46-option_labels.rel
kfm2_L_str_30:
        db 83,112,97,99,101,32,116,111,103,103,108,101,115,0
kfm2_L_str_31:
        db 83,97,118,101,32,32,40,69,110,116,101,114,41,0
kfm2_L_str_32:
        db 67,97,110,99,101,108,32,32,40,69,115,99,41,0
        align 16
menu_items:
        dq kfm2_L_str_34
        dd 28
        dd 0
        dq kfm2_L_str_35
        dd 28
        dd 4
        dq kfm2_L_str_36
        dd 25
        dd 4
        dq kfm2_L_str_37
        dd 46
        dd 4
        dq kfm2_L_str_38
        dd 45
        dd 4
        dq kfm2_L_str_39
        dd 47
        dd 4
        dq kfm2_L_str_40
        dd 60
        dd 0
        dq kfm2_L_str_41
        dd 339
        dd 0
        dq kfm2_L_str_42
        dd 59
        dd 0
        dq kfm2_L_str_43
        dd 23
        dd 8
kfm2_L_str_33:
        db 78,101,119,32,119,105,110,100,111,119,32,32,32,32,32,67,116,114,108,43,69,110,116,0
kfm2_L_str_34:
        db 79,112,101,110,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,110,116,101,114,0
kfm2_L_str_35:
        db 79,112,101,110,32,119,105,116,104,46,46,46,32,32,32,67,116,114,108,43,69,110,116,0
kfm2_L_str_36:
        db 67,111,112,121,32,112,97,116,104,32,32,32,32,32,32,32,32,67,116,114,108,43,80,0
kfm2_L_str_37:
        db 67,111,112,121,32,32,32,32,32,32,32,32,32,32,32,32,32,67,116,114,108,43,67,0
kfm2_L_str_38:
        db 67,117,116,32,32,32,32,32,32,32,32,32,32,32,32,32,32,67,116,114,108,43,88,0
kfm2_L_str_39:
        db 80,97,115,116,101,32,32,32,32,32,32,32,32,32,32,32,32,67,116,114,108,43,86,0
kfm2_L_str_40:
        db 82,101,110,97,109,101,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,70,50,0
kfm2_L_str_41:
        db 68,101,108,101,116,101,32,32,32,32,32,32,32,32,32,32,32,32,32,32,68,101,108,0
kfm2_L_str_42:
        db 80,114,111,112,101,114,116,105,101,115,32,32,32,32,32,32,32,32,32,32,32,70,49,0
kfm2_L_str_43:
        db 69,88,73,70,32,109,101,116,97,100,97,116,97,32,32,32,32,32,65,108,116,43,73,0
kfm2_L_str_44:
        db 76,97,114,103,101,32,105,99,111,110,115,0
kfm2_L_str_45:
        db 72,105,103,104,108,105,103,104,116,32,101,118,101,110,32,108,105,110,101,115,32,105,110,32,108,105,115,116,0
kfm2_L_str_46:
        db 66,111,108,100,32,102,105,108,101,32,110,97,109,101,115,0
kfm2_L_str_47:
        db 67,104,101,99,107,105,110,103,0
kfm2_L_str_48:
        db 67,111,112,121,105,110,103,0
kfm2_L_str_49:
        db 77,111,118,105,110,103,0
kfm2_L_str_50:
        db 68,101,108,101,116,105,110,103,0
kfm2_L_str_51:
        db 32,0
kfm2_L_str_52:
        db 32,111,102,32,0
kfm2_L_str_53:
        db 84,111,0
kfm2_L_str_54:
        db 87,97,105,116,105,110,103,32,102,111,114,32,97,110,111,116,104,101,114,32,100,105,115,107,32,111,112,101,114,97,116,105,111,110,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfm2_L_str_55:
        db 32,98,121,116,101,115,32,99,104,101,99,107,101,100,46,32,69,115,99,32,99,97,110,99,101,108,115,32,100,101,108,101,116,105,111,110,46,0
kfm2_L_str_56:
        db 32,98,121,116,101,115,32,115,116,97,103,101,100,46,32,69,115,99,32,99,97,110,99,101,108,115,32,116,104,105,115,32,102,111,108,100,101,114,46,0
kfm2_L_str_57:
        db 32,47,32,0
kfm2_L_str_58:
        db 32,98,121,116,101,115,46,32,69,115,99,32,99,97,110,99,101,108,115,32,116,104,105,115,32,109,111,118,101,46,0
kfm2_L_str_59:
        db 32,98,121,116,101,115,46,32,69,115,99,32,100,105,115,99,97,114,100,115,32,116,104,105,115,32,99,111,112,121,46,0
kfm2_L_str_60:
        db 69,115,99,32,115,116,111,112,115,32,97,102,116,101,114,32,116,104,101,32,99,117,114,114,101,110,116,32,105,116,101,109,46,0
kfm2_L_str_61:
        db 68,101,115,116,105,110,97,116,105,111,110,0
kfm2_L_str_62:
        db 69,110,116,101,114,32,99,111,110,102,105,114,109,115,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
        align 4
help.rel:
        dd kfm2_L_str_71-help.rel
        dd kfm2_L_str_72-help.rel
        dd kfm2_L_str_73-help.rel
        dd kfm2_L_str_74-help.rel
        dd kfm2_L_str_75-help.rel
        dd kfm2_L_str_76-help.rel
        dd kfm2_L_str_77-help.rel
        dd kfm2_L_str_78-help.rel
kfm2_L_str_63:
        db 82,105,103,104,116,32,118,111,108,117,109,101,0
kfm2_L_str_64:
        db 76,101,102,116,32,118,111,108,117,109,101,0
kfm2_L_str_65:
        db 79,112,116,105,99,97,108,32,100,114,105,118,101,32,48,0
kfm2_L_str_66:
        db 73,110,115,32,108,111,97,100,115,32,116,104,101,32,116,114,97,121,46,32,68,101,108,32,101,106,101,99,116,115,46,0
kfm2_L_str_67:
        db 67,111,112,121,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,63,0
kfm2_L_str_68:
        db 77,111,118,101,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,63,0
kfm2_L_str_69:
        db 68,101,108,101,116,101,32,116,104,101,32,115,101,108,101,99,116,101,100,32,101,110,116,114,105,101,115,63,0
kfm2_L_str_70:
        db 67,104,101,99,107,105,110,103,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,46,46,0
kfm2_L_str_71:
        db 84,97,98,32,115,101,108,101,99,116,115,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,46,32,69,110,116,101,114,32,111,112,101,110,115,32,116,104,101,32,99,117,114,114,101,110,116,32,105,116,101,109,46,0
kfm2_L_str_72:
        db 65,108,116,43,70,49,32,97,110,100,32,65,108,116,43,70,50,32,115,101,108,101,99,116,32,116,104,101,32,108,101,102,116,32,97,110,100,32,114,105,103,104,116,32,118,111,108,117,109,101,46,0
kfm2_L_str_73:
        db 67,116,114,108,43,70,51,32,116,104,114,111,117,103,104,32,67,116,114,108,43,70,54,32,115,111,114,116,32,98,121,32,110,97,109,101,44,32,116,121,112,101,44,32,115,105,122,101,32,97,110,100,32,100,97,116,101,46,0
kfm2_L_str_74:
        db 73,110,115,101,114,116,32,109,97,114,107,115,32,111,110,101,32,105,116,101,109,46,32,67,116,114,108,43,65,32,109,97,114,107,115,32,97,108,108,46,32,67,116,114,108,43,75,80,45,32,99,108,101,97,114,115,32,109,97,114,107,115,46,0
kfm2_L_str_75:
        db 70,53,32,99,111,112,105,101,115,44,32,70,54,32,109,111,118,101,115,46,32,69,100,105,116,32,116,104,101,32,110,97,109,101,32,102,111,114,32,97,32,115,105,110,103,108,101,32,117,110,109,97,114,107,101,100,32,105,116,101,109,46,0
kfm2_L_str_76:
        db 83,104,105,102,116,43,70,54,32,114,101,110,97,109,101,115,46,32,70,55,32,99,114,101,97,116,101,115,32,97,32,102,111,108,100,101,114,46,32,70,57,32,99,114,101,97,116,101,115,32,97,32,102,105,108,101,46,0
kfm2_L_str_77:
        db 65,108,116,43,69,110,116,101,114,32,115,104,111,119,115,32,116,111,116,97,108,115,46,32,83,104,105,102,116,43,87,32,116,105,108,101,115,44,32,67,116,114,108,43,87,32,115,116,114,101,116,99,104,101,115,32,119,97,108,108,112,97,112,101,114,46,0
kfm2_L_str_78:
        db 67,116,114,108,43,67,32,67,111,112,121,32,32,32,67,116,114,108,43,88,32,67,117,116,32,32,32,67,116,114,108,43,86,32,80,97,115,116,101,32,104,101,114,101,32,32,32,69,115,99,32,66,97,99,107,0
kfm2_L_str_79:
        db 70,105,108,101,32,105,110,102,111,114,109,97,116,105,111,110,0
kfm2_L_str_80:
        db 70,105,108,101,115,0
kfm2_L_str_81:
        db 70,111,108,100,101,114,115,0
kfm2_L_str_82:
        db 66,121,116,101,115,0
kfm2_L_str_83:
        db 67,111,117,110,116,105,110,103,46,46,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfm2_L_str_84:
        db 83,111,109,101,32,101,110,116,114,105,101,115,32,99,111,117,108,100,32,110,111,116,32,98,101,32,99,111,117,110,116,101,100,46,0
kfm2_L_str_85:
        db 67,111,112,121,32,117,110,100,101,114,32,97,32,110,101,119,32,110,97,109,101,32,105,110,32,116,104,105,115,32,102,111,108,100,101,114,0
kfm2_L_str_86:
        db 82,101,110,97,109,101,32,115,101,108,101,99,116,101,100,32,105,116,101,109,0
kfm2_L_str_87:
        db 67,114,101,97,116,101,32,102,105,108,101,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
kfm2_L_str_88:
        db 67,114,101,97,116,101,32,102,111,108,100,101,114,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
kfm2_L_str_89:
        db 67,116,114,108,43,67,47,88,32,99,111,112,105,101,115,32,111,114,32,99,117,116,115,32,116,104,101,32,110,97,109,101,46,32,67,116,114,108,43,86,32,112,97,115,116,101,115,32,116,101,120,116,46,0
kfm2_L_str_90:
        db 79,75,0
kfm2_L_str_91:
        db 67,97,110,99,101,108,0
kfm2_L_str_92:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,79,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
kfm2_L_str_93:
        db 106,112,103,0
kfm2_L_str_94:
        db 106,112,101,103,0
kfm2_L_str_95:
        db 106,112,101,0
kfm2_L_str_96:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,115,101,108,101,99,116,101,100,32,102,105,108,101,46,0
key_kfm2.prefix:
        db 45,45,114,111,111,116,32,0
kfm2_L_str_97:
        db 73,110,118,97,108,105,100,32,115,101,97,114,99,104,32,112,97,116,104,46,0
kfm2_L_str_98:
        db 47,80,82,79,71,82,65,77,83,47,83,69,65,82,67,72,46,66,73,78,0
kfm2_L_str_99:
        db 47,80,82,79,71,82,65,77,83,47,75,70,77,50,46,66,73,78,0
kfm2_L_str_100:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_101:
        db 80,97,116,104,32,99,97,110,110,111,116,32,98,101,32,112,97,115,115,101,100,32,116,111,32,116,104,101,32,115,104,101,108,108,46,0
kfm2_L_str_102:
        db 99,100,32,34,0
kfm2_L_str_103:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
kfm2_L_str_104:
        db 83,101,116,116,105,110,103,115,32,97,112,112,108,105,101,100,32,102,111,114,32,116,104,105,115,32,115,101,115,115,105,111,110,32,111,110,108,121,46,0
kfm2_L_str_105:
        db 67,111,117,108,100,32,110,111,116,32,99,111,112,121,32,116,104,101,32,116,101,120,116,46,0
kfm2_L_str_106:
        db 67,97,110,110,111,116,32,112,97,115,116,101,32,116,104,105,115,32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,97,115,32,116,101,120,116,46,0
kfm2_L_str_107:
        db 84,101,120,116,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_108:
        db 69,110,116,101,114,32,97,32,115,105,110,103,108,101,32,110,97,109,101,32,119,105,116,104,111,117,116,32,115,101,112,97,114,97,116,111,114,115,46,0
kfm2_L_str_109:
        db 79,110,108,121,32,115,105,110,103,108,101,45,108,105,110,101,32,116,101,120,116,32,105,115,32,97,108,108,111,119,101,100,46,0
kfm2_L_str_110:
        db 67,97,110,99,101,108,108,101,100,46,0
kfm2_L_str_111:
        db 73,110,118,97,108,105,100,32,110,97,109,101,46,0
kfm2_L_str_112:
        db 70,105,108,101,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
kfm2_L_str_113:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,105,108,101,46,0
kfm2_L_str_114:
        db 70,105,108,101,32,99,114,101,97,116,101,100,46,0
kfm2_L_str_115:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,111,108,100,101,114,46,0
kfm2_L_str_116:
        db 70,111,108,100,101,114,32,99,114,101,97,116,101,100,46,0
kfm2_L_str_117:
        db 68,111,110,101,46,0
kfm2_L_str_118:
        db 32,99,111,109,112,108,101,116,101,100,46,0
kfm2_L_str_119:
        db 77,111,118,101,100,32,0
kfm2_L_str_120:
        db 67,111,112,105,101,100,32,0
kfm2_L_str_121:
        db 32,105,116,101,109,46,0
kfm2_L_str_122:
        db 32,105,116,101,109,115,46,0
kfm2_L_str_123:
        db 78,111,32,114,101,97,100,97,98,108,101,32,100,105,115,99,32,105,110,32,116,104,105,115,32,100,114,105,118,101,46,0
kfm2_L_str_124:
        db 84,114,97,121,32,99,108,111,115,101,100,46,0
kfm2_L_str_125:
        db 68,105,115,99,32,101,106,101,99,116,101,100,46,0
kfm2_L_str_126:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,114,97,116,101,32,116,104,101,32,111,112,116,105,99,97,108,32,116,114,97,121,46,0
kfm2_L_str_127:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,82,101,102,114,101,115,104,32,116,104,101,32,100,105,114,101,99,116,111,114,121,46,0
kfm2_L_str_128:
        db 67,97,110,110,111,116,32,99,104,101,99,107,32,100,101,115,116,105,110,97,116,105,111,110,46,0
kfm2_L_str_129:
        db 67,111,117,108,100,32,110,111,116,32,114,101,110,97,109,101,32,116,104,101,32,105,116,101,109,46,0
kfm2_L_str_130:
        db 82,101,110,97,109,101,100,46,0
kfm2_L_str_131:
        db 65,110,111,116,104,101,114,32,102,105,108,101,32,111,112,101,114,97,116,105,111,110,32,105,115,32,114,117,110,110,105,110,103,46,0
kfm2_L_str_132:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,0
kfm2_L_str_133:
        db 83,101,108,101,99,116,32,97,32,102,105,108,101,32,111,114,32,102,111,108,100,101,114,46,0
kfm2_L_str_134:
        db 73,110,118,97,108,105,100,32,111,114,32,111,118,101,114,108,111,110,103,32,100,101,115,116,105,110,97,116,105,111,110,32,110,97,109,101,46,0
kfm2_L_str_135:
        db 83,111,117,114,99,101,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_136:
        db 67,97,110,110,111,116,32,112,117,98,108,105,115,104,32,115,101,108,101,99,116,105,111,110,46,0
kfm2_L_str_137:
        db 67,108,105,112,98,111,97,114,100,32,99,104,97,110,103,101,100,46,32,84,114,121,32,97,103,97,105,110,46,0
kfm2_L_str_138:
        db 45,100,64,0
kfm2_L_str_139:
        db 45,118,49,64,0
kfm2_L_str_140:
        db 45,118,48,64,0
kfm2_L_str_141:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,32,102,111,114,32,98,97,99,107,103,114,111,117,110,100,32,111,112,101,114,97,116,105,111,110,46,0
kfm2_L_str_142:
        db 47,80,82,79,71,82,65,77,83,47,69,79,76,73,84,69,46,66,73,78,0
kfm2_L_str_143:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,102,105,108,101,32,111,112,101,114,97,116,105,111,110,46,0
kfm2_L_str_144:
        db 66,97,99,107,103,114,111,117,110,100,32,102,105,108,101,32,111,112,101,114,97,116,105,111,110,32,115,116,97,114,116,101,100,46,0
kfm2_L_str_145:
        db 67,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,99,108,105,112,98,111,97,114,100,32,108,105,115,116,46,0
kfm2_L_str_146:
        db 73,110,118,97,108,105,100,32,115,111,117,114,99,101,32,112,97,116,104,46,0
kfm2_L_str_147:
        db 70,105,108,101,32,108,105,115,116,32,116,111,111,32,108,97,114,103,101,46,32,83,101,108,101,99,116,32,102,101,119,101,114,32,101,110,116,114,105,101,115,46,0
kfm2_L_str_148:
        db 83,101,108,101,99,116,32,102,105,108,101,115,32,111,114,32,102,111,108,100,101,114,115,32,102,105,114,115,116,46,0
kfm2_L_str_149:
        db 67,97,110,110,111,116,32,112,117,116,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
kfm2_L_str_150:
        db 67,117,116,32,115,101,108,101,99,116,101,100,32,105,116,101,109,115,46,32,67,116,114,108,43,86,32,116,111,32,109,111,118,101,46,0
kfm2_L_str_151:
        db 67,111,112,105,101,100,32,102,105,108,101,32,108,105,115,116,46,32,67,116,114,108,43,86,32,116,111,32,112,97,115,116,101,46,0
kfm2_L_str_152:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,99,108,105,112,98,111,97,114,100,46,0
kfm2_L_str_153:
        db 78,111,32,117,115,97,98,108,101,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
kfm2_L_str_154:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
kfm2_L_str_155:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,111,108,100,101,114,46,0
kfm2_L_str_156:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,0
kfm2_L_str_157:
        db 77,111,118,101,32,0
kfm2_L_str_158:
        db 67,111,112,121,32,0
kfm2_L_str_159:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,104,101,114,101,63,0
kfm2_L_str_160:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,115,32,104,101,114,101,63,0
kfm2_L_str_161:
        db 70,105,108,101,32,112,97,116,104,32,105,115,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_162:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
kfm2_L_str_163:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,115,101,108,101,99,116,101,100,32,102,105,108,101,46,0
kfm2_L_str_164:
        db 47,80,82,79,71,82,65,77,83,47,70,73,76,69,83,46,66,73,78,0
kfm2_L_str_165:
        db 67,97,110,110,111,116,32,99,111,112,121,32,112,97,116,104,46,0
kfm2_L_str_166:
        db 80,97,116,104,32,99,111,112,105,101,100,46,0
kfm2_L_str_167:
        db 47,80,82,79,71,82,65,77,83,47,72,69,69,68,46,66,73,78,0
kfm2_L_str_168:
        db 47,80,82,79,71,82,65,77,83,47,67,69,68,73,84,46,66,73,78,0
kfm2_L_str_169:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,97,112,112,108,105,99,97,116,105,111,110,46,0
kfm2_L_str_170:
        db 47,80,82,79,71,82,65,77,83,47,75,73,86,46,66,73,78,0
kfm2_L_str_171:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,105,109,97,103,101,32,102,111,114,32,119,97,108,108,112,97,112,101,114,46,0
kfm2_L_str_172:
        db 47,80,82,79,71,82,65,77,83,47,69,88,73,70,46,66,73,78,0
kfm2_L_str_173:
        db 67,108,105,112,98,111,97,114,100,32,99,104,97,110,103,101,100,46,32,80,97,115,116,101,32,97,103,97,105,110,46,0
kfm2_L_str_174:
        db 84,97,114,103,101,116,32,115,97,118,101,100,46,32,67,104,101,99,107,32,115,111,117,114,99,101,46,0
kfm2_L_str_175:
        db 70,111,108,100,101,114,32,114,101,109,111,118,101,100,46,32,67,104,101,99,107,32,100,105,115,107,32,115,112,97,99,101,46,0
kfm2_L_str_176:
        db 70,111,108,100,101,114,32,111,114,32,116,114,97,110,115,102,101,114,32,105,115,32,105,110,32,117,115,101,46,0
kfm2_L_str_177:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
kfm2_L_str_178:
        db 70,111,108,100,101,114,32,111,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
kfm2_L_str_179:
        db 79,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,46,0
kfm2_L_str_180:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,110,97,109,101,46,0
kfm2_L_str_181:
        db 73,110,118,97,108,105,100,32,102,105,108,101,32,112,97,116,104,46,0
kfm2_L_str_182:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
kfm2_L_str_183:
        db 67,97,110,110,111,116,32,109,111,118,101,32,97,32,114,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
kfm2_L_str_184:
        db 82,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
kfm2_L_str_185:
        db 84,97,114,103,101,116,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_186:
        db 70,105,108,101,32,101,120,99,101,101,100,115,32,70,65,84,51,50,32,115,105,122,101,32,108,105,109,105,116,46,0
kfm2_L_str_187:
        db 67,97,110,110,111,116,32,111,112,101,110,32,115,111,117,114,99,101,46,0
kfm2_L_str_188:
        db 67,97,110,110,111,116,32,115,116,97,103,101,32,99,111,112,121,46,0
kfm2_L_str_189:
        db 83,111,117,114,99,101,32,114,101,97,100,32,102,97,105,108,101,100,46,0
kfm2_L_str_190:
        db 67,111,112,121,32,119,114,105,116,101,32,102,97,105,108,101,100,46,0
kfm2_L_str_191:
        db 83,111,117,114,99,101,32,108,101,110,103,116,104,32,99,104,97,110,103,101,100,46,0
kfm2_L_str_192:
        db 83,111,117,114,99,101,32,105,115,32,105,110,32,117,115,101,46,0
kfm2_L_str_193:
        db 67,97,110,110,111,116,32,99,111,109,109,105,116,32,109,111,118,101,46,0
kfm2_L_str_194:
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
        align 4
command_count:
        rb 4
        align 4
menu_x:
        rb 4
        align 4
menu_y:
        rb 4
        align 4
command_row:
        rb 4
        align 4
first_command:
        rb 4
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
        align 16
scans:
        rb 8224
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
        align 8
idle_refresh.last:
        rb 8
        align 8
idle_reload.scratch:
        rb 790576
assert $ <= 0x1007ef000
end virtual
