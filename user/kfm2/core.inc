; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov rbx, rdi
        movzx eax, byte[rdi]
        cmp eax, 45
        je kfm2_LBB0_6
        cmp eax, 92
        jne kfm2_LBB0_15
        cmp byte[rbx + 1], 115
        jne kfm2_LBB0_15
        movzx eax, byte[rbx + 2]
        test eax, eax
        je kfm2_LBB0_12
        cmp eax, 32
        jne kfm2_LBB0_15
        cmp byte[rbx + 3], 0
        lea rax, [rbx + 3]
        lea rdi, [kfm2_L_str]
        cmovne rdi, rax
        jmp kfm2_LBB0_13
kfm2_LBB0_6:
        movzx eax, byte[rbx + 1]
        cmp eax, 118
        je kfm2_LBB0_9
        cmp eax, 100
        jne kfm2_LBB0_15
        cmp byte[rbx + 2], 32
        je kfm2_LBB0_11
        jmp kfm2_LBB0_15
kfm2_LBB0_9:
        mov al, byte[rbx + 2]
        and al, -2
        cmp al, 48
        jne kfm2_LBB0_15
        cmp byte[rbx + 3], 32
        jne kfm2_LBB0_15
kfm2_LBB0_11:
        lea rdi, [kfm2_L_str_1]
        lea rsi, [kfm2_L_str_2]
        call installed_tool
        mov rdi, rax
        mov rsi, rbx
        call spawn_tool
        jmp kfm2_LBB0_14
kfm2_LBB0_12:
        lea rdi, [kfm2_L_str]
kfm2_LBB0_13:
        call search_directory
kfm2_LBB0_14:
        cmp qword[status], 0
        je kfm2_LBB0_449
kfm2_LBB0_15:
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
        js kfm2_LBB0_449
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
        je kfm2_LBB0_449
        mov qword[panes], r14
        or dword[scroll_pane], -1
        lea rdi, [config_path]
        lea r14, [rbp - 208]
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
        mov eax, 790576
        mov rdi, qword[panes]
        add rdi, rax
        mov esi, r14d
        call set_volume
        mov al, byte[rbx]
        test al, al
        je kfm2_LBB0_44
        cmp qword[status], 0
        jne kfm2_LBB0_44
        cmp al, 45
        jne kfm2_LBB0_22
        cmp byte[rbx + 1], 112
        jne kfm2_LBB0_22
        xor r13d, r13d
        cmp byte[rbx + 2], 32
        sete r13b
        lea rax, [2*r13]
        add rax, r13
        add rbx, rax
        jmp kfm2_LBB0_23
kfm2_LBB0_22:
        xor r13d, r13d
kfm2_LBB0_23:
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        test eax, -4097
        je kfm2_LBB0_31
        mov r14d, eax
        mov rdi, rbx
        mov esi, eax
        call ft_directory
        test eax, eax
        je kfm2_LBB0_31
        lea r15, [dest_path]
        mov rdi, r15
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        xor eax, eax
        cmp byte[rbx], 47
        setne al
        lea eax, [2*rax + 1]
        cmp r14d, eax
        jbe kfm2_LBB0_28
        mov ecx, r14d
        dec ecx
        cmp byte[rcx + r15], 47
        jne kfm2_LBB0_28
        mov byte[rcx + r15], 0
        mov r14d, ecx
kfm2_LBB0_28:
        cmp r14d, eax
        setne al
        or al, r13b
        je kfm2_LBB0_43
        lea r15, [dest_path]
        lea rsi, [rbp - 208]
        mov rdi, r15
        call ft_stat
        test rax, rax
        je kfm2_LBB0_32
        lea rax, [kfm2_L_str_12]
        mov qword[status], rax
        jmp kfm2_LBB0_44
kfm2_LBB0_31:
        lea rax, [kfm2_L_str_11]
        mov qword[status], rax
        jmp kfm2_LBB0_44
kfm2_LBB0_32:
        mov al, byte[rbp - 200]
        and al, 16
        shr al, 4
        mov ecx, r13d
        not cl
        test cl, al
        jne kfm2_LBB0_43
        push -1
        pop rax
        mov ecx, r14d
        inc rcx
kfm2_LBB0_34:
        cmp rcx, 1
        je kfm2_LBB0_450
        lea rdx, [rcx - 1]
        inc eax
        cmp byte[rcx + r15 - 2], 47
        mov rcx, rdx
        jne kfm2_LBB0_34
        test eax, eax
        je kfm2_LBB0_450
        mov ebx, edx
        lea rdx, [r15 + rbx]
        lea r12, [source_path]
        mov rdi, r12
        mov esi, 4096
        call copy_text
        mov byte[rbx + r15], 0
        mov rdi, qword[panes]
        call open_initial_directory
        mov rax, qword[panes]
        mov ecx, dword[rax + 4096]
        mov qword[rbp - 80], rax
        lea rbx, [rax + 4160]
        xor r15d, r15d
        mov qword[rbp - 48], rcx
        mov eax, ecx
        mov dword[rbp - 56], ecx
        mov dword[rbp - 64], 0
kfm2_LBB0_38:
        cmp qword[rbp - 48], r15
        je kfm2_LBB0_451
        mov r14, qword[rbx]
        mov rdi, r14
        mov rsi, r12
        call compare_text
        test eax, eax
        jne kfm2_LBB0_42
        mov rdi, r14
        mov rsi, r12
        call exact_name
        test eax, eax
        jne kfm2_LBB0_453
        inc dword[rbp - 64]
        mov eax, r15d
        mov dword[rbp - 56], r15d
kfm2_LBB0_42:
        inc r15
        add rbx, 24
        jmp kfm2_LBB0_38
kfm2_LBB0_43:
        mov rdi, qword[panes]
        call open_initial_directory
kfm2_LBB0_44:
        call paint
kfm2_LBB0_45:
        mov eax, dword[dialog]
        movzx esi, byte[retry_resize]
        cmp dword[info], 0
        mov dword[rbp - 64], eax
        je kfm2_LBB0_47
        xor edx, edx
        jmp kfm2_LBB0_52
kfm2_LBB0_47:
        cmp eax, 14
        jne kfm2_LBB0_49
        xor eax, eax
        cmp dword[batch+4160], 0
        setne al
        lea rdx, [rax + 4*rax]
        jmp kfm2_LBB0_52
kfm2_LBB0_49:
        cmp dword[scroll_pane], 0
        jns kfm2_LBB0_51
        mov rax, qword[scans]
        or rax, qword[scans+4112]
        push 20
        pop rdx
        je kfm2_LBB0_52
kfm2_LBB0_51:
        push 1
        pop rdx
kfm2_LBB0_52:
        xor esi, 1
        shl esi, 12
        or rsi, 527
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        mov rax, -9223372036854775792
        test rbx, rax
        push 8
        pop r14
        jne kfm2_LBB0_449
        call update_media
        mov r12d, eax
        mov rdx, qword[worker_pid]
        xor r13d, r13d
        test rdx, rdx
        je kfm2_LBB0_57
        cmp dword[dialog], 0
        jne kfm2_LBB0_57
        xor r13d, r13d
        push 10
        pop rdi
        push 5
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, -12
        je kfm2_LBB0_57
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
        mov r13d, eax
kfm2_LBB0_57:
        bt ebx, 12
        mov qword[rbp - 48], rbx
        jb kfm2_LBB0_59
        test byte[retry_resize], 1
        je kfm2_LBB0_73
kfm2_LBB0_59:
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
        jle kfm2_LBB0_73
        mov r15, rax
        mov dword[rbp - 56], r12d
        movzx edx, r15w
        mov r14d, r15d
        shr r14d, 16
        mov rcx, qword[client_prefix]
        mov eax, dword[client_width]
        mov r12d, dword[client_height]
        imul r12, rax
        lea rsi, [4*r12]
        mov qword[rbp - 112], rdx
        lea eax, [4*rdx]
        mov rbx, r14
        imul rbx, rax
        mov qword[rbp - 96], rcx
        add rcx, rbx
        mov qword[rbp - 80], rsi
        cmp rbx, rsi
        mov qword[rbp - 104], rcx
        jbe kfm2_LBB0_62
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 104]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm2_LBB0_72
kfm2_LBB0_62:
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
        jne kfm2_LBB0_70
        mov rax, qword[rbp - 112]
        mov dword[client_width], eax
        mov dword[client_height], r14d
        cmp rbx, qword[rbp - 80]
        jae kfm2_LBB0_65
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 104]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm2_LBB0_65:
        mov r14, qword[panes]
        xor r15d, r15d
kfm2_LBB0_66:
        cmp r15, 1581152
        je kfm2_LBB0_164
        lea rbx, [r14 + r15]
        mov rdi, rbx
        call pane_track
        cmp dword[r14 + r15 + 4104], edx
        jbe kfm2_LBB0_69
        mov dword[r14 + r15 + 4104], edx
kfm2_LBB0_69:
        mov rdi, rbx
        xor esi, esi
        call move_selection
        add r15, 790576
        jmp kfm2_LBB0_66
kfm2_LBB0_70:
        cmp rbx, qword[rbp - 80]
        jbe kfm2_LBB0_72
        mov rax, qword[rbp - 96]
        lea rdx, [rax + 4*r12]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm2_LBB0_72:
        mov byte[retry_resize], 1
        push 8
        pop r14
        mov rbx, qword[rbp - 48]
        mov r12d, dword[rbp - 56]
kfm2_LBB0_73:
        mov eax, ebx
        and eax, 2048
        or r12d, r13d
        or r12d, eax
        je kfm2_LBB0_75
kfm2_LBB0_74:
        or dword[scroll_pane], -1
        jmp kfm2_LBB0_76
kfm2_LBB0_75:
        xor r12d, r12d
kfm2_LBB0_76:
        call kfm_modifiers
        push 1
        pop rcx
        test al, 3
        jne kfm2_LBB0_79
        push 2
        pop rcx
        test al, 4
        jne kfm2_LBB0_79
        shl eax, 28
        sar eax, 31
        and eax, 3
        mov ecx, eax
kfm2_LBB0_79:
        cmp ecx, dword[modifier_row]
        je kfm2_LBB0_81
        mov dword[modifier_row], ecx
        push 1
        pop r12
kfm2_LBB0_81:
        test bl, 1
        jne kfm2_LBB0_119
kfm2_LBB0_82:
        test bl, 6
        jne kfm2_LBB0_130
        cmp dword[scroll_pane], 0
        jns kfm2_LBB0_130
kfm2_LBB0_84:
        xor r15d, r15d
        mov rbx, qword[rbp - 48]
kfm2_LBB0_85:
        cmp r15d, 2
        je kfm2_LBB0_96
        test r15d, r15d
        mov eax, 512
        cmove eax, r14d
        test eax, ebx
        je kfm2_LBB0_91
        lea rdi, [rbp - 208]
        test r15d, r15d
        je kfm2_LBB0_89
        call kfm_hscroll
        jmp kfm2_LBB0_90
kfm2_LBB0_89:
        call kfm_scroll
kfm2_LBB0_90:
        mov esi, eax
        cmp dword[dialog], 0
        je kfm2_LBB0_92
kfm2_LBB0_91:
        inc r15d
        jmp kfm2_LBB0_85
kfm2_LBB0_92:
        mov r8d, dword[rbp - 208]
        cmp r8d, 3670016
        jb kfm2_LBB0_91
        movzx ecx, r8w
        mov edi, dword[client_width]
        cmp ecx, edi
        jge kfm2_LBB0_91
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
        jge kfm2_LBB0_91
        mov rax, qword[panes]
        shr edi, 1
        xor edx, edx
        cmp ecx, edi
        setae dl
        imul rcx, rdx, 790576
        lea rdi, [rax + rcx]
        add esi, dword[rax + rcx + 4104]
        call scroll_to
        or r12d, eax
        jmp kfm2_LBB0_91
kfm2_LBB0_96:
        cmp dword[rbp - 64], 14
        lea r13, [scans]
        jne kfm2_LBB0_371
        cmp dword[dialog], 14
        jne kfm2_LBB0_371
        cmp dword[batch+4128], 0
        mov dword[rbp - 56], r12d
        je kfm2_LBB0_154
        call ft_revision
        cmp rax, qword[ft_seen]
        jne kfm2_LBB0_163
        mov rax, qword[batch+4176]
        cmp rax, qword[media_generation]
        jne kfm2_LBB0_175
        cmp qword[batch+4168], 0
        jne kfm2_LBB0_294
        cmp dword[batch+4156], 0
        jne kfm2_LBB0_294
        mov r15d, dword[batch+4136]
        mov dword[batch+4140], r15d
        mov ebx, dword[ft_used]
        mov esi, ebx
        lea r12, [kfm2_L_str_168]
        sub esi, r15d
        jb kfm2_LBB0_289
        lea r12, [kfm2_L_str_168]
        cmp esi, 17
        jb kfm2_LBB0_289
        mov eax, dword[active]
        imul rax, rax, 790576
        add rax, qword[panes]
        mov qword[rbp - 80], rax
        mov rax, qword[transfer]
        mov qword[rbp - 64], rax
        lea rdi, [rax + r15]
        add rdi, 16
        add esi, -16
        mov r14, rdi
        call ft_name
        mov r13d, eax
        lea eax, [r13 - 4096]
        lea r12, [kfm2_L_str_193]
        cmp eax, -4095
        jb kfm2_LBB0_289
        mov eax, r13d
        and eax, 4088
        add eax, r15d
        add eax, 24
        lea r12, [kfm2_L_str_194]
        cmp eax, ebx
        ja kfm2_LBB0_289
        mov ebx, eax
        mov rax, qword[rbp - 64]
        lea rsi, [rax + 24]
        lea rdi, [ft_source]
        mov rdx, r14
        mov ecx, r13d
        call ft_join
        lea r12, [kfm2_L_str_194]
        test eax, eax
        je kfm2_LBB0_289
        lea rdi, [ft_target]
        mov rsi, qword[rbp - 80]
        mov rdx, r14
        mov ecx, r13d
        call ft_join
        lea r12, [kfm2_L_str_194]
        test eax, eax
        je kfm2_LBB0_289
        lea rdi, [ft_source]
        lea rsi, [rbp - 208]
        call ft_stat
        lea r12, [kfm2_L_str_195]
        test rax, rax
        jne kfm2_LBB0_289
        mov r14, qword[rbp - 64]
        add r14, r15
        mov rax, qword[rbp - 208]
        lea r12, [kfm2_L_str_195]
        cmp rax, qword[r14]
        jne kfm2_LBB0_289
        mov rdx, r14
        mov rax, qword[rbp - 200]
        mov ecx, dword[r14 + 12]
        lea r12, [kfm2_L_str_195]
        cmp rax, rcx
        jne kfm2_LBB0_289
        mov ecx, dword[rdx + 8]
        lea r12, [kfm2_L_str_195]
        cmp ecx, dword[rbp - 192]
        jne kfm2_LBB0_289
        test al, 1
        je kfm2_LBB0_115
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea r12, [kfm2_L_str_196]
        je kfm2_LBB0_289
kfm2_LBB0_115:
        lea rdi, [ft_target]
        lea rsi, [rbp - 208]
        call ft_stat
        cmp rax, -3
        je kfm2_LBB0_117
        lea r12, [kfm2_L_str_141]
        test rax, rax
        jne kfm2_LBB0_289
kfm2_LBB0_117:
        mov dword[batch+4140], ebx
        mov eax, dword[batch+8]
        inc eax
        cmp eax, dword[batch+4]
        jne kfm2_LBB0_288
        cmp ebx, dword[ft_used]
        lea r12, [kfm2_L_str_168]
        mov eax, 0
        cmove r12, rax
        jmp kfm2_LBB0_289
kfm2_LBB0_119:
        call kfm_key_event
        mov rcx, rax
        shr rcx, 32
        mov edi, ecx
        and edi, 65535
        je kfm2_LBB0_82
        mov edx, ecx
        and edx, 128
        jne kfm2_LBB0_82
        and qword[last_click], 0
        or dword[scroll_pane], -1
        mov rdx, rax
        shr rdx, 48
        mov esi, dword[dialog]
        test esi, esi
        je kfm2_LBB0_170
        cmp esi, 102
        jne kfm2_LBB0_174
        and ecx, 127
        cmp ecx, 80
        je kfm2_LBB0_197
        cmp ecx, 28
        je kfm2_LBB0_196
        cmp ecx, 71
        je kfm2_LBB0_193
        cmp ecx, 72
        je kfm2_LBB0_195
        cmp ecx, 79
        je kfm2_LBB0_194
        push 1
        pop r12
        cmp ecx, 1
        jne kfm2_LBB0_82
        and dword[dialog], 0
        jmp kfm2_LBB0_82
kfm2_LBB0_130:
        call nav_pointer
        mov rbx, rax
        shr rax, 32
        test ebx, ebx
        js kfm2_LBB0_132
        mov ecx, eax
        and ecx, 1
        jne kfm2_LBB0_133
kfm2_LBB0_132:
        or dword[scroll_pane], -1
kfm2_LBB0_133:
        test ebx, ebx
        js kfm2_LBB0_147
        mov ecx, eax
        and ecx, 512
        je kfm2_LBB0_147
        mov eax, dword[dialog]
        test eax, eax
        je kfm2_LBB0_138
        push 1
        pop r12
        cmp eax, 102
        jne kfm2_LBB0_84
        and dword[dialog], 0
kfm2_LBB0_138:
        push 1
        pop r12
        cmp ebx, 3670016
        jb kfm2_LBB0_84
        movzx r15d, bx
        mov ecx, dword[client_width]
        cmp r15d, ecx
        jge kfm2_LBB0_84
        shr ebx, 16
        mov edi, dword[client_height]
        cmp dword[large_icons], 0
        lea eax, [rdi - 106]
        push 34
        pop rsi
        push 20
        pop rdx
        cmove esi, edx
        cdq
        idiv esi
        neg edx
        lea eax, [rdi + rdx]
        add eax, -50
        cmp ebx, eax
        jge kfm2_LBB0_84
        shr ecx, 1
        cmp r15d, ecx
        mov edx, 0
        cmovae edx, ecx
        mov eax, r15d
        sub eax, edx
        cmp eax, 4
        jl kfm2_LBB0_84
        lea edx, [rcx - 18]
        cmp eax, edx
        jge kfm2_LBB0_84
        xor eax, eax
        cmp r15d, ecx
        setae al
        mov dword[active], eax
        mov r14, qword[panes]
        imul r13, rax, 790576
        lea eax, [rbx - 56]
        xor edx, edx
        div esi
        mov r12d, eax
        add r12d, dword[r14 + r13 + 4104]
        mov eax, dword[r14 + r13 + 4096]
        cmp r12d, eax
        jae kfm2_LBB0_146
        mov dword[r14 + r13 + 4100], r12d
        mov dword[rbp - 56], eax
        call current
        test byte[rax + 12], 4
        mov eax, dword[rbp - 56]
        jne kfm2_LBB0_146
        lea rdi, [r14 + r13]
        add r14, r13
        add r14, 4096
        xor esi, esi
        call mark_items
        mov eax, dword[r14]
kfm2_LBB0_146:
        xor edx, edx
        cmp r12d, eax
        setae dl
        mov edi, r15d
        mov esi, ebx
        call show_context
        push 1
        pop r12
        push 8
        pop r14
        jmp kfm2_LBB0_84
kfm2_LBB0_147:
        test ebx, ebx
        js kfm2_LBB0_165
        and eax, 256
        je kfm2_LBB0_165
        or dword[scroll_pane], -1
        mov r13d, dword[dialog]
        movzx r15d, bx
        cmp r13d, 102
        jne kfm2_LBB0_176
        sub r15d, dword[menu_x]
        cmp r15d, 215
        ja kfm2_LBB0_185
        shr ebx, 16
        sub ebx, dword[menu_y]
        js kfm2_LBB0_185
        mov eax, ebx
        xor edx, edx
        push 22
        pop rcx
        div ecx
        cmp eax, dword[command_count]
        jae kfm2_LBB0_185
        mov dword[command_row], eax
        call run_command
        jmp kfm2_LBB0_186
kfm2_LBB0_154:
        mov rax, qword[batch+16]
        mov ecx, dword[batch+8]
        mov r15d, dword[rax + 4*rcx]
        lea rdi, [rbp - 232]
        mov esi, r15d
        call batch_entry
        cmp qword[batch+4168], 0
        jne kfm2_LBB0_191
        cmp dword[batch+4156], 0
        mov r12d, 0
        jne kfm2_LBB0_192
        mov r14, qword[panes]
        mov eax, dword[active]
        imul r13, rax, 790576
        lea rdi, [r14 + r13]
        imul rbx, r15, 24
        lea r15, [rbx + rdi]
        add r15, 4144
        mov rsi, r15
        call item_path
        lea r12, [kfm2_L_str_148]
        test eax, eax
        je kfm2_LBB0_192
        mov rdi, r15
        call source_matches
        lea r12, [kfm2_L_str_140]
        test eax, eax
        je kfm2_LBB0_192
        lea rax, [r14 + r13]
        add rax, 4144
        mov ecx, dword[batch]
        cmp ecx, 5
        jne kfm2_LBB0_189
kfm2_LBB0_159:
        cmp byte[batch+32], 0
        lea rdx, [batch+32]
        jne kfm2_LBB0_161
        mov rdx, qword[rax + rbx + 16]
kfm2_LBB0_161:
        lea rdi, [dest_path]
        lea rsi, [target_directory]
        call child_path
        lea r12, [kfm2_L_str_198]
        test eax, eax
        je kfm2_LBB0_192
        lea rdi, [dest_path]
        lea rsi, [rbp - 208]
        call ft_stat
        cmp rax, -3
        lea r12, [kfm2_L_str_141]
        mov ecx, 0
        cmove r12, rcx
        test rax, rax
        lea rax, [kfm2_L_str_190]
        cmove r12, rax
        jmp kfm2_LBB0_192
kfm2_LBB0_163:
        xor r14d, r14d
        xor edx, edx
        xor esi, esi
        lea r12, [kfm2_L_str_186]
        jmp kfm2_LBB0_295
kfm2_LBB0_164:
        and qword[last_click], 0
        push 1
        pop r12
        push 8
        pop r14
        mov rbx, qword[rbp - 48]
        jmp kfm2_LBB0_74
kfm2_LBB0_165:
        mov eax, dword[scroll_pane]
        test eax, eax
        js kfm2_LBB0_84
        imul r15, rax, 790576
        add r15, qword[panes]
        sar ebx, 16
        sub ebx, dword[scroll_grab]
        add ebx, -56
        mov rdi, r15
        call pane_track
        xor esi, esi
        test ebx, ebx
        jle kfm2_LBB0_188
        mov rcx, rax
        shr rcx, 32
        test ecx, ecx
        je kfm2_LBB0_188
        cmp ebx, ecx
        jge kfm2_LBB0_187
        imul ebx, edx
        mov eax, ecx
        shr eax, 1
        add eax, ebx
        cdq
        idiv ecx
        mov esi, eax
        jmp kfm2_LBB0_188
kfm2_LBB0_170:
        cmp cx, 349
        je kfm2_LBB0_173
        movzx ecx, cx
        cmp ecx, 68
        jne kfm2_LBB0_174
        test dl, 3
        je kfm2_LBB0_174
kfm2_LBB0_173:
        mov rbx, qword[panes]
        mov r14d, dword[active]
        imul r15, r14, 790576
        lea rdi, [rbx + r15]
        xor esi, esi
        call move_selection
        mov edi, dword[client_width]
        shr edi, 1
        imul edi, r14d
        push 8
        pop r14
        mov eax, dword[rbx + r15 + 4100]
        sub eax, dword[rbx + r15 + 4104]
        mov rbx, qword[rbp - 48]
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
        jmp kfm2_LBB0_199
kfm2_LBB0_174:
        mov esi, eax
        call key_kfm2
        push 1
        pop r12
        test eax, eax
        je kfm2_LBB0_82
        jmp kfm2_LBB0_449
kfm2_LBB0_175:
        xor r14d, r14d
        xor edx, edx
        xor esi, esi
        lea r12, [kfm2_L_str_166]
        jmp kfm2_LBB0_295
kfm2_LBB0_176:
        mov r9d, dword[client_width]
        push 1
        pop r12
        cmp r15d, r9d
        jge kfm2_LBB0_84
        mov edi, ebx
        shr edi, 16
        mov r8d, dword[client_height]
        cmp edi, r8d
        jge kfm2_LBB0_84
        test r13d, r13d
        je kfm2_LBB0_204
        cmp r13d, 101
        je kfm2_LBB0_200
        cmp r13d, 100
        jne kfm2_LBB0_206
        add r9d, -576
        mov eax, r9d
        cdq
        push -2
        pop rsi
        idiv esi
        mov ecx, eax
        add r8d, -192
        mov eax, r8d
        cdq
        idiv esi
        add eax, edi
        lea edx, [rcx + r15]
        add edx, -16
        cmp edx, 543
        ja kfm2_LBB0_227
        cmp eax, 41
        jl kfm2_LBB0_227
        cmp eax, 118
        jg kfm2_LBB0_227
        add al, -41
        movzx eax, al
        mov cl, 26
        div cl
        movzx ecx, al
        mov dword[choice], ecx
        mov eax, r12d
        shl eax, cl
        xor dword[pending], eax
        jmp kfm2_LBB0_84
kfm2_LBB0_185:
        and dword[dialog], 0
kfm2_LBB0_186:
        push 1
        pop r12
        jmp kfm2_LBB0_84
kfm2_LBB0_187:
        mov esi, edx
kfm2_LBB0_188:
        mov rdi, r15
        call scroll_to
        or r12d, eax
        jmp kfm2_LBB0_84
kfm2_LBB0_189:
        test byte[rax + rbx + 13], 1
        lea r12, [kfm2_L_str_197]
        jne kfm2_LBB0_192
        cmp ecx, 7
        jne kfm2_LBB0_159
kfm2_LBB0_191:
        xor r12d, r12d
kfm2_LBB0_192:
        mov rsi, qword[rbp - 232]
        mov edx, dword[rbp - 224]
        mov r14d, dword[rbp - 220]
        mov rbx, qword[rbp - 48]
        jmp kfm2_LBB0_295
kfm2_LBB0_193:
        and dword[command_row], 0
        jmp kfm2_LBB0_199
kfm2_LBB0_194:
        mov eax, dword[command_count]
        dec eax
        mov dword[command_row], eax
        jmp kfm2_LBB0_199
kfm2_LBB0_195:
        mov eax, dword[command_row]
        mov ecx, dword[command_count]
        add eax, ecx
        dec eax
        xor edx, edx
        div ecx
        jmp kfm2_LBB0_198
kfm2_LBB0_196:
        call run_command
        jmp kfm2_LBB0_199
kfm2_LBB0_197:
        mov eax, dword[command_row]
        inc eax
        xor edx, edx
        div dword[command_count]
kfm2_LBB0_198:
        mov dword[command_row], edx
kfm2_LBB0_199:
        push 1
        pop r12
        jmp kfm2_LBB0_82
kfm2_LBB0_200:
        push -1
        pop rax
        cmp ebx, 2031616
        jb kfm2_LBB0_202
        add edi, -31
        mov eax, edi
        xor edx, edx
        push 20
        pop rcx
        div ecx
kfm2_LBB0_202:
        shr r9d, 1
        mov ecx, dword[active]
        imul ecx, r9d
        add ecx, 118
        cmp r15d, ecx
        jge kfm2_LBB0_222
kfm2_LBB0_203:
        and dword[dialog], 0
        jmp kfm2_LBB0_84
kfm2_LBB0_204:
        cmp ebx, 3670016
        jb kfm2_LBB0_215
        cmp dword[large_icons], 0
        push 34
        pop rcx
        push 20
        pop rax
        cmove ecx, eax
        lea eax, [r8 - 106]
        cdq
        idiv ecx
        neg edx
        lea eax, [r8 + rdx]
        add eax, -50
        cmp edi, eax
        jge kfm2_LBB0_215
kfm2_LBB0_206:
        mov qword[rbp - 80], r8
        mov qword[rbp - 56], rdi
        mov r12, r9
        call name_dialog
        test eax, eax
        je kfm2_LBB0_230
        mov rax, r12
        add eax, -576
        cdq
        push -2
        pop rcx
        idiv ecx
        mov esi, eax
        mov rax, qword[rbp - 80]
        add eax, -192
        cdq
        idiv ecx
        mov ecx, eax
        add ecx, dword[rbp - 56]
        lea r13d, [rsi + r15]
        add r13d, -16
        cmp r13d, 539
        ja kfm2_LBB0_240
        cmp ecx, 44
        jl kfm2_LBB0_240
        cmp ecx, 65
        jg kfm2_LBB0_240
        mov dword[rbp - 56], ecx
        mov r12, rsi
        shr r13d, 3
        mov ebx, dword[view_start]
kfm2_LBB0_211:
        mov dword[caret], ebx
        test r13d, r13d
        je kfm2_LBB0_239
        mov edi, ebx
        lea rax, [prompt]
        cmp byte[rdi + rax], 0
        je kfm2_LBB0_239
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        sub r13d, eax
        jb kfm2_LBB0_239
        mov edi, ebx
        call next_char
        mov ebx, eax
        jmp kfm2_LBB0_211
kfm2_LBB0_215:
        and qword[last_click], 0
        lea eax, [r8 - 19]
        cmp edi, eax
        jl kfm2_LBB0_243
        add r8d, -2
        cmp edi, r8d
        jge kfm2_LBB0_243
        push 1
        pop rax
        mov ebx, eax
kfm2_LBB0_218:
        cmp ebx, 11
        je kfm2_LBB0_186
        lea edi, [rbx - 1]
        call function_x
        cmp r15d, eax
        jl kfm2_LBB0_221
        mov edi, ebx
        call function_x
        cmp r15d, eax
        jl kfm2_LBB0_263
kfm2_LBB0_221:
        inc ebx
        jmp kfm2_LBB0_218
kfm2_LBB0_222:
        add ecx, r9d
        add ecx, -122
        cmp r15d, ecx
        jge kfm2_LBB0_203
        test eax, eax
        js kfm2_LBB0_203
        cmp eax, 7
        jg kfm2_LBB0_203
        add eax, dword[first_parent]
        cmp eax, dword[parents]
        jae kfm2_LBB0_203
        mov dword[choice], eax
        call choose_parent
        jmp kfm2_LBB0_84
kfm2_LBB0_227:
        add eax, -134
        cmp eax, 25
        ja kfm2_LBB0_84
        add ecx, r15d
        lea eax, [rcx - 216]
        cmp eax, 147
        ja kfm2_LBB0_262
        call save_settings
        jmp kfm2_LBB0_84
kfm2_LBB0_230:
        test r13d, r13d
        mov r8, r12
        mov rdi, qword[rbp - 56]
        mov r9, qword[rbp - 80]
        je kfm2_LBB0_251
        push 1
        pop r12
        cmp r13d, 2
        jne kfm2_LBB0_84
        add r8d, -576
        mov eax, r8d
        cdq
        push -2
        pop rsi
        idiv esi
        lea ecx, [r15 + rax]
        add ecx, -16
        add r9d, -192
        mov eax, r9d
        cdq
        idiv esi
        cmp ecx, 147
        ja kfm2_LBB0_84
        add eax, edi
        add eax, -41
        test eax, eax
        js kfm2_LBB0_84
        cmp eax, 119
        jg kfm2_LBB0_84
        movzx eax, al
        mov cl, 24
        div cl
        movzx ecx, al
        add ecx, dword[volume_scroll]
        mov rax, qword[disk_choices]
        neg ecx
kfm2_LBB0_236:
        test ecx, ecx
        je kfm2_LBB0_271
        test rax, rax
        je kfm2_LBB0_271
        lea rdx, [rax - 1]
        and rax, rdx
        inc ecx
        jmp kfm2_LBB0_236
kfm2_LBB0_239:
        mov dword[anchor], ebx
        mov rsi, r12
        mov ecx, dword[rbp - 56]
kfm2_LBB0_240:
        add ecx, -134
        push 1
        pop r12
        cmp ecx, 23
        ja kfm2_LBB0_84
        add esi, r15d
        lea eax, [rsi - 336]
        cmp eax, 97
        ja kfm2_LBB0_248
kfm2_LBB0_242:
        push 28
        pop rdi
        jmp kfm2_LBB0_250
kfm2_LBB0_243:
        shr r9d, 1
        xor edi, edi
        cmp r15d, r9d
        setae dl
        mov eax, 0
        cmovae eax, r9d
        mov ecx, r15d
        sub ecx, eax
        cmp ecx, 4
        jl kfm2_LBB0_84
        lea esi, [r9 - 4]
        cmp ecx, esi
        jge kfm2_LBB0_84
        mov dil, dl
        lea edx, [rbx - 589824]
        cmp edx, 1441791
        ja kfm2_LBB0_264
        mov dword[active], edi
        cmp ecx, 113
        ja kfm2_LBB0_273
        call choose_disk
        jmp kfm2_LBB0_84
kfm2_LBB0_248:
        add esi, -446
        cmp esi, 109
        ja kfm2_LBB0_84
        mov edi, r12d
kfm2_LBB0_250:
        xor esi, esi
        call dialog_key
        jmp kfm2_LBB0_84
kfm2_LBB0_251:
        cmp ebx, 3670016
        jb kfm2_LBB0_253
        cmp dword[large_icons], 0
        push 34
        pop rcx
        push 20
        pop rax
        cmove ecx, eax
        lea eax, [r9 - 106]
        cdq
        idiv ecx
        neg edx
        lea eax, [r9 + rdx]
        add eax, -50
        cmp edi, eax
        jl kfm2_LBB0_254
kfm2_LBB0_253:
        and qword[last_click], 0
kfm2_LBB0_254:
        shr r8d, 1
        xor r10d, r10d
        cmp r15d, r8d
        setae cl
        mov esi, 0
        cmovae esi, r8d
        push 1
        pop r12
        cmp ebx, 3670016
        jb kfm2_LBB0_84
        lea eax, [r9 - 106]
        cmp dword[large_icons], 0
        push 34
        pop r13
        push 20
        pop rdx
        cmove r13d, edx
        cdq
        idiv r13d
        sub r9d, edx
        add r9d, -50
        cmp edi, r9d
        jge kfm2_LBB0_84
        mov r11d, eax
        mov ebx, r15d
        sub ebx, esi
        mov r10b, cl
        mov dword[rbp - 80], r10d
        xor eax, eax
        cmp r15d, r8d
        setae al
        mov dword[active], r10d
        mov rcx, qword[panes]
        imul rax, rax, 790576
        mov qword[rbp - 104], rcx
        mov qword[rbp - 112], rax
        lea rdi, [rcx + rax]
        mov qword[rbp - 96], rdi
        mov r12, r8
        mov r15d, r11d
        call pane_track
        mov r9d, dword[rbp - 80]
        mov r8, qword[rbp - 56]
        mov rdi, r12
        push 1
        pop r12
        cmp ebx, 4
        jl kfm2_LBB0_84
        lea ecx, [rdi - 4]
        cmp ebx, ecx
        jge kfm2_LBB0_84
        add edi, -18
        cmp ebx, edi
        jge kfm2_LBB0_284
        add r8d, -56
        mov eax, r8d
        xor edx, edx
        div r13d
        mov r13d, eax
        mov rcx, qword[rbp - 104]
        mov rdx, qword[rbp - 112]
        add r13d, dword[rcx + rdx + 4104]
        cmp r13d, dword[rcx + rdx + 4096]
        jae kfm2_LBB0_84
        call kfm_modifiers
        mov rcx, qword[rbp - 104]
        mov rdx, qword[rbp - 112]
        lea r15, [rcx + rdx]
        add r15, 4100
        mov ebx, dword[r15]
        test al, 3
        je kfm2_LBB0_437
        mov rdi, qword[rbp - 96]
        mov esi, ebx
        mov edx, r13d
        call toggle_range
        jmp kfm2_LBB0_447
kfm2_LBB0_262:
        add ecx, -382
        cmp ecx, 152
        ja kfm2_LBB0_84
        jmp kfm2_LBB0_203
kfm2_LBB0_263:
        mov edi, ebx
        call function_key
        jmp kfm2_LBB0_186
kfm2_LBB0_264:
        lea ecx, [rbx - 2228224]
        cmp ecx, 1310719
        ja kfm2_LBB0_84
        neg eax
        lea r13d, [r15 + rax]
        add r13d, -4
        xor eax, eax
        cmp r15d, r9d
        setae al
        mov dword[active], edi
        imul rbx, rax, 790576
        add rbx, qword[panes]
        xor r15d, r15d
kfm2_LBB0_266:
        cmp r15d, 4
        je kfm2_LBB0_186
        mov edi, r15d
        call field_x
        lea r12d, [r15 + 1]
        cmp r13d, eax
        jl kfm2_LBB0_270
        mov edi, r12d
        call field_x
        cmp r13d, eax
        jge kfm2_LBB0_270
        mov rdi, rbx
        mov esi, r15d
        call sort_column
kfm2_LBB0_270:
        mov r15d, r12d
        jmp kfm2_LBB0_266
kfm2_LBB0_271:
        push 1
        pop r12
        test rax, rax
        je kfm2_LBB0_84
        bsf rax, rax
        mov dword[volume_choice], eax
        jmp kfm2_LBB0_242
kfm2_LBB0_273:
        cmp ecx, 118
        jb kfm2_LBB0_84
        xor eax, eax
        cmp r15d, r9d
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
kfm2_LBB0_275:
        cmp eax, edx
        jbe kfm2_LBB0_282
        cmp rsi, 2048
        ja kfm2_LBB0_282
        mov r8d, eax
        inc eax
kfm2_LBB0_278:
        mov rdi, r8
        cmp r8, rdx
        jbe kfm2_LBB0_280
        lea r8, [rdi - 1]
        dec eax
        cmp byte[rcx + rdi], 47
        jne kfm2_LBB0_278
        jmp kfm2_LBB0_281
kfm2_LBB0_280:
        mov eax, edx
kfm2_LBB0_281:
        cmp rdx, rdi
        sbb eax, 0
        lea rdi, [ends]
        mov dword[rdi + 4*rsi], eax
        inc rsi
        mov dword[parents], esi
        jmp kfm2_LBB0_275
kfm2_LBB0_282:
        push 1
        pop r12
        test esi, esi
        push 8
        pop r14
        je kfm2_LBB0_84
        and dword[choice], 0
        and dword[first_parent], 0
        mov dword[dialog], 101
        jmp kfm2_LBB0_84
kfm2_LBB0_284:
        test edx, edx
        je kfm2_LBB0_84
        shr rdx, 32
        sub r8d, edx
        add r8d, -56
        js kfm2_LBB0_435
        cmp r8d, eax
        jge kfm2_LBB0_435
        mov dword[scroll_pane], r9d
        mov dword[scroll_grab], r8d
        jmp kfm2_LBB0_436
kfm2_LBB0_288:
        xor r12d, r12d
kfm2_LBB0_289:
        test r12, r12
        jne kfm2_LBB0_292
        cmp dword[batch+12], 0
        je kfm2_LBB0_292
        lea rdi, [source_path]
        lea rsi, [ft_source]
        call ft_append
        lea rdi, [dest_path]
        lea rsi, [ft_target]
        call ft_append
        mov rbx, qword[rbp - 48]
        jmp kfm2_LBB0_294
kfm2_LBB0_292:
        test r12, r12
        mov rbx, qword[rbp - 48]
        je kfm2_LBB0_294
        xor r14d, r14d
        xor edx, edx
        xor esi, esi
        jmp kfm2_LBB0_295
kfm2_LBB0_294:
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        mov rsi, qword[rcx + rax]
        mov edx, dword[rcx + rax + 8]
        mov r14d, dword[rcx + rax + 12]
        xor r12d, r12d
kfm2_LBB0_295:
        mov eax, dword[batch+12]
        mov r13d, r14d
        and r13d, 16
        test r12, r12
        jne kfm2_LBB0_311
        test eax, eax
        je kfm2_LBB0_311
        test r13d, r13d
        je kfm2_LBB0_311
        mov eax, dword[batch+4156]
        mov r15d, dword[batch]
        test eax, eax
        jne kfm2_LBB0_302
        cmp r15d, 6
        jne kfm2_LBB0_302
        mov qword[rbp - 48], r14
        mov r14, rsi
        mov r15d, edx
        call cross_volume
        test eax, eax
        je kfm2_LBB0_310
        mov r15d, dword[batch]
        mov eax, dword[batch+4156]
kfm2_LBB0_302:
        xor edi, edi
        cmp r15d, 6
        setne dil
        add edi, 29
        cmp r15d, 5
        push 26
        pop rcx
        cmove edi, ecx
        cmp edi, 30
        lea r12, [dest_path]
        mov ecx, 0
        cmove r12, rcx
        mov rcx, qword[batch+4176]
        test eax, eax
        je kfm2_LBB0_304
        push 27
        pop rdi
        xor esi, esi
        xor edx, edx
        jmp kfm2_LBB0_305
kfm2_LBB0_304:
        lea rsi, [source_path]
        mov rdx, r12
kfm2_LBB0_305:
        call kfm_mutate
        lea r13, [scans]
        mov ecx, dword[batch+4156]
        test ecx, ecx
        jne kfm2_LBB0_308
        cmp rax, -16
        jne kfm2_LBB0_308
        xor eax, eax
        cmp dword[batch+4160], 0
        sete al
        mov dword[batch+4160], 1
        jmp kfm2_LBB0_369
kfm2_LBB0_308:
        test rax, rax
        jle kfm2_LBB0_326
        dec rax
        cmp dword[batch+4160], 0
        mov qword[batch+4156], 1
        mov qword[batch+4144], rax
        push 1
        pop rax
        mov r12d, dword[rbp - 56]
        jne kfm2_LBB0_370
        jmp kfm2_LBB0_355
kfm2_LBB0_310:
        mov eax, dword[batch+12]
        mov edx, r15d
        mov rsi, r14
        mov r14, qword[rbp - 48]
kfm2_LBB0_311:
        test r12, r12
        jne kfm2_LBB0_343
        test eax, eax
        je kfm2_LBB0_343
        test r13d, r13d
        jne kfm2_LBB0_343
        cmp rsi, 16385
        jb kfm2_LBB0_343
        mov r15, qword[batch+4168]
        test r15, r15
        mov dword[rbp - 64], edx
        jne kfm2_LBB0_320
        mov ecx, dword[batch]
        cmp ecx, 5
        je kfm2_LBB0_320
        push 1
        pop rax
        cmp ecx, 6
        jne kfm2_LBB0_343
        mov qword[rbp - 48], r14
        mov r14, rsi
        call cross_volume
        test eax, eax
        je kfm2_LBB0_342
        mov r15, qword[batch+4168]
        mov rsi, r14
        mov r14, qword[rbp - 48]
kfm2_LBB0_320:
        test r15, r15
        je kfm2_LBB0_334
kfm2_LBB0_321:
        mov qword[rbp - 48], rsi
        mov r13, rsi
        sub r13, qword[batch+4144]
        mov eax, 16384
        cmp r13, rax
        cmovae r13, rax
        dec r15
        push 5
        pop rdi
        mov rsi, r15
        lea rdx, [read_buffer]
        mov rcx, r13
        xor r8d, r8d
        call native_call
        lea r12, [kfm2_L_str_202]
        test rax, rax
        jle kfm2_LBB0_363
        mov r15, rax
        lea r12, [kfm2_L_str_202]
        cmp rax, r13
        ja kfm2_LBB0_363
        mov rcx, qword[batch+4176]
        push 7
        pop rdi
        lea rsi, [read_buffer]
        mov rdx, r15
        call kfm_stream
        lea r12, [kfm2_L_str_203]
        test rax, rax
        jne kfm2_LBB0_363
        add r15, qword[batch+4144]
        mov qword[batch+4144], r15
        cmp r15, qword[rbp - 48]
        jae kfm2_LBB0_362
kfm2_LBB0_325:
        xor r12d, r12d
        jmp kfm2_LBB0_363
kfm2_LBB0_326:
        test ecx, ecx
        jne kfm2_LBB0_329
        cmp rax, -6
        jne kfm2_LBB0_329
        cmp r15d, 6
        push 10
        pop rdi
        push 3
        pop rax
        cmove edi, eax
        cmp r15d, 5
        push 4
        pop rax
        cmove edi, eax
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        mov rdx, r12
        call kfm_mutate
kfm2_LBB0_329:
        lea rcx, [rax + 15]
        cmp rcx, 1
        ja kfm2_LBB0_338
        cmp rax, -14
        mov dword[batch+4152], 1
        lea r12, [kfm2_L_str_188]
        lea rcx, [kfm2_L_str_187]
        cmove r12, rcx
kfm2_LBB0_331:
        and dword[batch+4160], 0
        test rax, rax
        je kfm2_LBB0_333
        cmp dword[batch+4152], 0
        je kfm2_LBB0_366
kfm2_LBB0_333:
        and dword[batch+4156], 0
        and qword[batch+4144], 0
        jmp kfm2_LBB0_366
kfm2_LBB0_334:
        mov rax, rsi
        shr rax, 32
        lea r12, [kfm2_L_str_199]
        jne kfm2_LBB0_363
        mov r13, rsi
        push 4
        pop rdi
        lea rsi, [source_path]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r12, [kfm2_L_str_200]
        test rax, rax
        js kfm2_LBB0_363
        mov r15, rax
        mov rcx, qword[batch+4176]
        push 6
        pop rdi
        lea rsi, [dest_path]
        push 1
        pop rdx
        call kfm_stream
        test rax, rax
        je kfm2_LBB0_425
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r12, [kfm2_L_str_201]
        jmp kfm2_LBB0_363
kfm2_LBB0_338:
        lea r12, [kfm2_L_str_189]
        cmp rax, -12
        je kfm2_LBB0_331
        test rax, rax
        je kfm2_LBB0_423
        cmp rax, -4
        jne kfm2_LBB0_424
        lea r12, [kfm2_L_str_190]
        jmp kfm2_LBB0_331
kfm2_LBB0_342:
        mov eax, dword[batch+12]
kfm2_LBB0_343:
        test r12, r12
        jne kfm2_LBB0_366
        test eax, eax
        je kfm2_LBB0_366
        mov eax, dword[batch]
        push 4
        pop rdi
        cmp eax, 5
        je kfm2_LBB0_349
        cmp eax, 6
        jne kfm2_LBB0_348
        push 3
        pop rdi
        jmp kfm2_LBB0_349
kfm2_LBB0_348:
        shr r13d, 1
        or r13d, 2
        mov edi, r13d
kfm2_LBB0_349:
        cmp eax, 7
        lea rdx, [dest_path]
        mov eax, 0
        cmove rdx, rax
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        call kfm_mutate
        cmp rax, -4
        lea r12, [kfm2_L_str_192]
        lea rcx, [kfm2_L_str_190]
        cmove r12, rcx
        test rax, rax
        jne kfm2_LBB0_367
kfm2_LBB0_350:
        mov eax, dword[batch+4128]
        test eax, eax
        je kfm2_LBB0_352
        mov ecx, dword[batch+4140]
        mov dword[batch+4136], ecx
kfm2_LBB0_352:
        mov ecx, dword[batch+8]
        inc ecx
        mov dword[batch+8], ecx
        cmp ecx, dword[batch+4]
        lea r13, [scans]
        mov r12d, dword[rbp - 56]
        jne kfm2_LBB0_355
        cmp dword[batch+4132], 0
        je kfm2_LBB0_356
        mov dword[dialog], 9
        jmp kfm2_LBB0_361
kfm2_LBB0_355:
        call repaint_due
        jmp kfm2_LBB0_370
kfm2_LBB0_356:
        cmp dword[batch+12], 0
        je kfm2_LBB0_358
        xor edi, edi
        call end_batch
        jmp kfm2_LBB0_361
kfm2_LBB0_358:
        test eax, eax
        je kfm2_LBB0_360
        mov rax, qword[transfer]
        mov eax, dword[rax + 20]
        mov dword[batch+4136], eax
kfm2_LBB0_360:
        mov rax, 4294967296
        mov qword[batch+8], rax
        call clock_ticks
        mov qword[batch+4184], rax
kfm2_LBB0_361:
        push 1
        pop rax
        jmp kfm2_LBB0_370
kfm2_LBB0_362:
        mov rsi, qword[batch+4168]
        dec rsi
        push 5
        pop rdi
        lea rdx, [read_buffer]
        push 1
        pop rcx
        xor r8d, r8d
        call native_call
        lea r12, [kfm2_L_str_204]
        test rax, rax
        je kfm2_LBB0_426
kfm2_LBB0_363:
        test r12, r12
        jne kfm2_LBB0_366
        cmp qword[batch+4168], 0
        je kfm2_LBB0_366
        call repaint_due
        jmp kfm2_LBB0_368
kfm2_LBB0_366:
        test r12, r12
        je kfm2_LBB0_350
kfm2_LBB0_367:
        mov rdi, r12
        call end_batch
        push 1
        pop rax
kfm2_LBB0_368:
        lea r13, [scans]
kfm2_LBB0_369:
        mov r12d, dword[rbp - 56]
kfm2_LBB0_370:
        or r12d, eax
kfm2_LBB0_371:
        cmp dword[info], 0
        je kfm2_LBB0_373
        call advance_info
        or r12d, eax
kfm2_LBB0_373:
        call clock_ticks
        mov qword[rbp - 120], rax
        test rbx, rbx
        jne kfm2_LBB0_418
        test r12d, r12d
        jne kfm2_LBB0_418
        cmp dword[dialog], 0
        jne kfm2_LBB0_418
        cmp dword[scroll_pane], 0
        jns kfm2_LBB0_418
        cmp qword[worker_pid], 0
        jne kfm2_LBB0_418
        mov rax, qword[scans]
        or rax, qword[scans+4112]
        sete byte[rbp - 65]
        jne kfm2_LBB0_380
        mov rax, qword[rbp - 120]
        sub rax, qword[idle_refresh.last]
        cmp rax, 150
        jb kfm2_LBB0_45
kfm2_LBB0_380:
        xor ebx, ebx
        lea r14, [scans+12]
        xor esi, esi
kfm2_LBB0_381:
        cmp rbx, 2
        je kfm2_LBB0_422
        cmp byte[rbp - 65], 0
        je kfm2_LBB0_384
        imul rax, rbx, 4112
        mov rax, qword[rax + r13]
        jmp kfm2_LBB0_385
kfm2_LBB0_384:
        imul rax, rbx, 4112
        mov rax, qword[rax + r13]
        test rax, rax
        je kfm2_LBB0_406
kfm2_LBB0_385:
        mov r15, qword[panes]
        imul r8, rbx, 790576
        lea rcx, [r15 + r8]
        mov qword[rbp - 64], rcx
        imul r12, rbx, 4112
        lea rcx, [r12 + r13]
        mov qword[rbp - 48], rcx
        test rax, rax
        mov qword[rbp - 56], r15
        mov qword[rbp - 136], r8
        je kfm2_LBB0_403
kfm2_LBB0_386:
        mov dword[rbp - 84], esi
        lea rax, [r15 + r8]
        add rax, 4144
        mov qword[rbp - 80], rax
        lea rax, [r12 + r13]
        add rax, 8
        mov qword[rbp - 104], rax
        xor r13d, r13d
        mov qword[rbp - 112], rbx
        mov qword[rbp - 96], r14
kfm2_LBB0_387:
        cmp r13d, 8
        je kfm2_LBB0_414
        mov rax, qword[rbp - 48]
        mov rdx, qword[rax]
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
        ja kfm2_LBB0_413
        mov eax, r12d
        and eax, 1023
        jne kfm2_LBB0_413
        mov dword[rbp - 124], r13d
        shr r12, 10
        lea r13, [read_buffer+32]
kfm2_LBB0_391:
        sub r12, 1
        jb kfm2_LBB0_401
        mov qword[rbp - 192], r13
        cmp byte[r13], 0
        je kfm2_LBB0_394
        mov rdi, r13
        mov esi, 984
        call ft_length
        cmp eax, 984
        jne kfm2_LBB0_395
        jmp kfm2_LBB0_402
kfm2_LBB0_394:
        lea rsi, [r13 - 16]
        lea rbx, [rbp - 232]
        mov rdi, rbx
        call alias_name
        mov qword[rbp - 192], rbx
kfm2_LBB0_395:
        mov bl, byte[r13 - 32]
        mov eax, ebx
        shr al, 4
        and al, 1
        mov byte[rbp - 196], al
        mov r14, qword[r13 - 24]
        mov qword[rbp - 208], r14
        mov r15d, dword[r13 - 4]
        mov dword[rbp - 200], r15d
        mov rdi, qword[rbp - 64]
        lea rsi, [rbp - 208]
        call idle_find
        test rax, rax
        je kfm2_LBB0_402
        cmp qword[rax], r14
        jne kfm2_LBB0_402
        cmp dword[rax + 8], r15d
        jne kfm2_LBB0_402
        cmp byte[rax + 13], bl
        jne kfm2_LBB0_402
        sub rax, qword[rbp - 80]
        cqo
        push 24
        pop rcx
        idiv rcx
        mov ecx, eax
        and cl, 7
        push 1
        pop rdx
        shl edx, cl
        mov esi, eax
        shr esi, 3
        mov rcx, qword[rbp - 48]
        movzx ecx, byte[rsi + rcx + 12]
        and eax, 7
        bt ecx, eax
        jb kfm2_LBB0_402
        mov rax, qword[rbp - 48]
        add rax, rsi
        add rax, 12
        or dl, cl
        mov byte[rax], dl
        mov rax, qword[rbp - 104]
        inc dword[rax]
        add r13, 1024
        mov r15, qword[rbp - 56]
        jmp kfm2_LBB0_391
kfm2_LBB0_401:
        mov r13d, dword[rbp - 124]
        inc r13d
        mov rbx, qword[rbp - 112]
        mov r14, qword[rbp - 96]
        jmp kfm2_LBB0_387
kfm2_LBB0_402:
        mov rdi, qword[rbp - 48]
        call idle_close
        mov rdi, qword[rbp - 64]
        call idle_reload
        mov r13d, eax
        mov rbx, qword[rbp - 112]
        mov esi, dword[rbp - 84]
        mov r14, qword[rbp - 96]
        jmp kfm2_LBB0_405
kfm2_LBB0_403:
        cmp dword[r15 + r8 + 4124], 0
        je kfm2_LBB0_407
kfm2_LBB0_404:
        xor r13d, r13d
kfm2_LBB0_405:
        or esi, r13d
        lea r13, [scans]
kfm2_LBB0_406:
        inc rbx
        add r14, 4112
        jmp kfm2_LBB0_381
kfm2_LBB0_407:
        mov rax, qword[rbp - 64]
        cmp byte[rax], 0
        je kfm2_LBB0_404
        cmp dword[r15 + r8 + 4112], 47
        mov r13d, 0
        ja kfm2_LBB0_405
        xor r13d, r13d
        push 4
        pop rdi
        mov r15d, esi
        mov rsi, qword[rbp - 64]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r8, qword[rbp - 136]
        mov esi, r15d
        mov r15, qword[rbp - 56]
        test rax, rax
        js kfm2_LBB0_405
        inc rax
        mov rcx, qword[rbp - 48]
        mov qword[rcx], rax
        lea rax, [r15 + r8]
        add rax, 4096
        mov ecx, dword[rax + 20]
        xor edx, edx
        mov rdi, qword[rbp - 64]
        cmp byte[rdi + rcx], 0
        setne dl
        lea r13, [scans]
        mov dword[r12 + r13 + 8], edx
        xor ecx, ecx
kfm2_LBB0_411:
        mov edx, dword[rax]
        add edx, 7
        shr edx, 3
        cmp rcx, rdx
        jae kfm2_LBB0_386
        mov byte[r14 + rcx], 0
        inc rcx
        jmp kfm2_LBB0_411
kfm2_LBB0_413:
        mov rdi, qword[rbp - 48]
        call idle_close
        test r12, r12
        je kfm2_LBB0_415
kfm2_LBB0_414:
        mov esi, dword[rbp - 84]
        jmp kfm2_LBB0_404
kfm2_LBB0_415:
        mov rcx, qword[rbp - 136]
        cmp dword[r15 + rcx + 4120], 0
        mov esi, dword[rbp - 84]
        mov r13d, 0
        jne kfm2_LBB0_417
        mov rax, qword[rbp - 104]
        mov eax, dword[rax]
        cmp eax, dword[r15 + rcx + 4096]
        je kfm2_LBB0_405
kfm2_LBB0_417:
        mov rdi, qword[rbp - 64]
        call idle_reload
        mov esi, dword[rbp - 84]
        mov r13d, eax
        jmp kfm2_LBB0_405
kfm2_LBB0_418:
        xor ebx, ebx
kfm2_LBB0_419:
        cmp rbx, 8224
        je kfm2_LBB0_421
        lea rdi, [rbx + r13]
        call idle_close
        add rbx, 4112
        jmp kfm2_LBB0_419
kfm2_LBB0_421:
        mov rax, qword[rbp - 120]
        mov qword[idle_refresh.last], rax
        test r12d, r12d
        jne kfm2_LBB0_44
        jmp kfm2_LBB0_45
kfm2_LBB0_422:
        mov rax, qword[rbp - 120]
        mov qword[idle_refresh.last], rax
        test esi, esi
        jne kfm2_LBB0_44
        jmp kfm2_LBB0_45
kfm2_LBB0_423:
        xor r12d, r12d
        jmp kfm2_LBB0_331
kfm2_LBB0_424:
        lea r12, [kfm2_L_str_191]
        jmp kfm2_LBB0_331
kfm2_LBB0_425:
        inc r15
        mov qword[batch+4168], r15
        mov rsi, r13
        jmp kfm2_LBB0_321
kfm2_LBB0_426:
        mov eax, dword[rbp - 64]
        shl rax, 8
        mov edx, r14d
        or rdx, rax
        cmp dword[batch], 6
        jne kfm2_LBB0_430
        mov rax, qword[batch+4168]
        dec rax
        mov rcx, qword[batch+4176]
        lea rdi, [source_path]
        mov rsi, rdx
        mov rdx, rax
        call kfm_move_stream
        lea r12, [kfm2_L_str_190]
        cmp rax, -4
        je kfm2_LBB0_363
        cmp rax, -12
        jne kfm2_LBB0_433
        lea r12, [kfm2_L_str_205]
        jmp kfm2_LBB0_363
kfm2_LBB0_430:
        mov rcx, qword[batch+4176]
        push 24
        pop rdi
        lea rsi, [source_path]
        call kfm_stream
        test rax, rax
        je kfm2_LBB0_432
        cmp rax, -4
        lea r12, [kfm2_L_str_207]
        lea rax, [kfm2_L_str_190]
        cmove r12, rax
        jmp kfm2_LBB0_363
kfm2_LBB0_432:
        xor edi, edi
        call close_stream
        jmp kfm2_LBB0_325
kfm2_LBB0_433:
        lea r12, [kfm2_L_str_206]
        test rax, rax
        js kfm2_LBB0_363
        and qword[batch+4168], 0
        and qword[batch+4144], 0
        xor ecx, ecx
        test rax, rax
        setne cl
        mov dword[batch+4152], ecx
        lea rcx, [kfm2_L_str_187]
        cmovne rax, rcx
        mov r12, rax
        jmp kfm2_LBB0_363
kfm2_LBB0_435:
        mov esi, r15d
        neg esi
        test r8d, r8d
        cmovns esi, r15d
        mov rax, qword[rbp - 104]
        mov rcx, qword[rbp - 112]
        add esi, dword[rax + rcx + 4104]
        mov rdi, qword[rbp - 96]
        call scroll_to
kfm2_LBB0_436:
        and qword[last_click], 0
        jmp kfm2_LBB0_84
kfm2_LBB0_437:
        test al, 4
        jne kfm2_LBB0_443
        mov dword[r15], r13d
        call clock_ticks
        mov rdx, qword[last_click]
        mov ecx, dword[active]
        test rdx, rdx
        je kfm2_LBB0_448
        mov rsi, rax
        sub rsi, rdx
        cmp rsi, 35
        jg kfm2_LBB0_448
        cmp dword[clicked_pane], ecx
        jne kfm2_LBB0_448
        cmp dword[clicked_row], r13d
        jne kfm2_LBB0_448
        and qword[last_click], 0
        xor edi, edi
        call open_item
        jmp kfm2_LBB0_84
kfm2_LBB0_443:
        cmp ebx, r13d
        je kfm2_LBB0_446
        mov rdi, qword[rbp - 96]
        call marked_count
        test eax, eax
        jne kfm2_LBB0_446
        mov rdi, qword[rbp - 96]
        mov esi, ebx
        call toggle_item
kfm2_LBB0_446:
        mov rdi, qword[rbp - 96]
        mov esi, r13d
        call toggle_item
kfm2_LBB0_447:
        mov dword[r15], r13d
        and qword[last_click], 0
        and qword[status], 0
        jmp kfm2_LBB0_84
kfm2_LBB0_448:
        mov dword[clicked_pane], ecx
        mov dword[clicked_row], r13d
        mov qword[last_click], rax
        jmp kfm2_LBB0_84
kfm2_LBB0_449:
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB0_450:
        lea rax, [kfm2_L_str_13]
        mov qword[status], rax
        jmp kfm2_LBB0_44
kfm2_LBB0_451:
        cmp dword[rbp - 64], 1
        mov esi, dword[rbp - 56]
        je kfm2_LBB0_454
        lea rax, [kfm2_L_str_14]
        mov qword[status], rax
        jmp kfm2_LBB0_44
kfm2_LBB0_453:
        mov esi, r15d
kfm2_LBB0_454:
        mov rdi, qword[rbp - 80]
        call move_selection
        test r13b, r13b
        je kfm2_LBB0_44
        call show_file_info
        jmp kfm2_LBB0_44
search_directory:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov esi, 4096
        call ft_length
        test eax, -4097
        je kfm2_LBB1_7
        mov r14d, eax
        mov rdi, rbx
        mov esi, eax
        call ft_directory
        test eax, eax
        je kfm2_LBB1_7
        lea rdi, [kfm2_L_str_4]
        xor esi, esi
        call installed_tool
        test rax, rax
        je kfm2_LBB1_5
        lea rdi, [kfm2_L_str_4]
        mov rsi, rbx
        jmp kfm2_LBB1_4
kfm2_LBB1_5:
        cmp r14d, 4089
        jb kfm2_LBB1_6
kfm2_LBB1_7:
        lea rax, [kfm2_L_str_3]
        mov qword[status], rax
        pop rbx
        pop r14
        pop rbp
        ret
kfm2_LBB1_6:
        lea r14, [source_path]
        lea rsi, [search_directory.prefix]
        mov rdi, r14
        call ft_append
        mov rdi, rax
        mov rsi, rbx
        call ft_append
        lea rdi, [kfm2_L_str_5]
        mov rsi, r14
kfm2_LBB1_4:
        pop rbx
        pop r14
        pop rbp
        jmp spawn_tool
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
        jns kfm2_LBB2_2
        lea rax, [kfm2_L_str_6]
        mov qword[status], rax
kfm2_LBB2_2:
        pop rbp
        ret
installed_tool:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rsi
        mov r14, rdi
        lea rsi, [rbp - 80]
        call ft_stat
        cmp rax, -3
        cmovne rbx, r14
        mov rax, rbx
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
        ret
read_volumes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        call kfm_media
        mov r12d, eax
        xor r15d, r15d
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
        mov rdx, r14
        shl rdx, 6
        test r14, r14
        cmovle rdx, r15
        or rdx, r12
        mov rcx, rax
        shl rcx, 16
        test rax, rax
        cmovle rcx, r15
        or rcx, rdx
        mov rax, rcx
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
ft_length:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
kfm2_LBB6_1:
        cmp rcx, rax
        je kfm2_LBB6_4
        cmp byte[rdi + rax], 0
        je kfm2_LBB6_5
        inc rax
        jmp kfm2_LBB6_1
kfm2_LBB6_4:
        mov eax, ecx
kfm2_LBB6_5:
        pop rbp
        ret
ft_directory:
        xor eax, eax
        mov ecx, 0
        cmp esi, 3
        jb kfm2_LBB7_3
        mov dl, byte[rdi]
        add dl, -48
        mov ecx, 0
        cmp dl, 9
        ja kfm2_LBB7_3
        xor ecx, ecx
        cmp byte[rdi + 1], 58
        sete cl
        add ecx, ecx
kfm2_LBB7_3:
        cmp ecx, esi
        jae kfm2_LBB7_22
        mov edx, ecx
        cmp byte[rdi + rdx], 47
        jne kfm2_LBB7_22
        push rbp
        mov rbp, rsp
        push rbx
        mov edx, esi
        push 1
        pop r8
kfm2_LBB7_6:
        mov r9d, ecx
        lea r10d, [r9 + 1]
        cmp r10d, esi
        jae kfm2_LBB7_7
        mov r11d, r10d
        mov rcx, r11
kfm2_LBB7_9:
        cmp rdx, rcx
        je kfm2_LBB7_15
        movzx ebx, byte[rdi + rcx]
        cmp ebx, 47
        je kfm2_LBB7_16
        cmp ebx, 58
        je kfm2_LBB7_21
        cmp ebx, 92
        je kfm2_LBB7_21
        cmp bl, 32
        jb kfm2_LBB7_21
        inc rcx
        jmp kfm2_LBB7_9
kfm2_LBB7_15:
        mov ecx, edx
kfm2_LBB7_16:
        mov ebx, ecx
        sub ebx, r10d
        je kfm2_LBB7_21
        cmp byte[rdi + r11], 46
        jne kfm2_LBB7_6
        cmp ebx, 2
        je kfm2_LBB7_20
        cmp ebx, 1
        jne kfm2_LBB7_6
        jmp kfm2_LBB7_21
kfm2_LBB7_20:
        add r9d, 2
        cmp byte[rdi + r9], 46
        jne kfm2_LBB7_6
        jmp kfm2_LBB7_21
kfm2_LBB7_7:
        mov eax, r8d
kfm2_LBB7_21:
        pop rbx
        pop rbp
kfm2_LBB7_22:
        ret
ft_append:
        push rbp
        mov rbp, rsp
        mov rax, rdi
kfm2_LBB8_1:
        mov cl, byte[rsi]
        test cl, cl
        je kfm2_LBB8_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp kfm2_LBB8_1
kfm2_LBB8_3:
        mov byte[rax], 0
        pop rbp
        ret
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
kfm2_LBB9_1:
        cmp r15, 1581152
        je kfm2_LBB9_5
        lea rbx, [r14 + r15]
        mov rdi, rbx
        call pane_track
        cmp dword[r14 + r15 + 4104], edx
        jbe kfm2_LBB9_4
        mov dword[rbx + 4104], edx
kfm2_LBB9_4:
        mov rdi, rbx
        xor esi, esi
        call move_selection
        add r15, 790576
        jmp kfm2_LBB9_1
kfm2_LBB9_5:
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
        xor edx, edx
        mov ecx, r8d
        sub ecx, eax
        jle kfm2_LBB10_1
        cmp esi, 11
        jl kfm2_LBB10_1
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
        jmp kfm2_LBB10_4
kfm2_LBB10_1:
        xor ecx, ecx
kfm2_LBB10_4:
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
        je kfm2_LBB11_5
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
        jae kfm2_LBB11_3
        mov dword[rdi + 4104], ecx
        mov esi, ecx
kfm2_LBB11_3:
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
        jb kfm2_LBB11_5
        sub ecx, eax
        inc ecx
        mov dword[rdi + 4104], ecx
kfm2_LBB11_5:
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
        ja kfm2_LBB12_2
        lea rdx, [kfm2_L_str_7]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        add byte[r14], bl
        push 3
        jmp kfm2_LBB12_5
kfm2_LBB12_2:
        cmp ebx, 15
        ja kfm2_LBB12_4
        lea rdx, [kfm2_L_str_8]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        add bl, byte[r14 + 4]
        add bl, -6
        mov byte[r14 + 4], bl
        push 6
        jmp kfm2_LBB12_5
kfm2_LBB12_4:
        lea r15d, [rbx + 1008]
        lea rdx, [kfm2_L_str_9]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        shr r15d, 2
        add byte[r14 + 3], r15b
        and bl, 3
        add byte[r14 + 5], bl
        push 7
kfm2_LBB12_5:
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
        sub rsp, 56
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
        js kfm2_LBB13_44
        mov eax, dword[rbx + 4116]
        cmp byte[rbx + rax], 0
        je kfm2_LBB13_3
        mov eax, dword[rbx + 4096]
        lea ecx, [rax + 1]
        mov dword[rbx + 4096], ecx
        imul rax, rax, 24
        mov cl, byte[rbx + rax + 4156]
        and cl, -8
        or cl, 3
        mov byte[rbx + rax + 4156], cl
        mov byte[rbx + rax + 4158], 1
        lea rcx, [kfm2_L_str_10]
        mov qword[rbx + rax + 4160], rcx
kfm2_LBB13_3:
        lea rax, [rbx + 4128]
        mov qword[rbp - 56], rax
        lea r14, [read_buffer]
        push 13
        pop r15
        push 105
        pop r12
        mov qword[rbp - 64], rbx
kfm2_LBB13_4:
        mov r8d, 16384
        mov rdi, r15
        mov rsi, r12
        mov rdx, qword[rbp - 48]
        mov rcx, r14
        call native_call
        test rax, rax
        jle kfm2_LBB13_45
        shr eax, 10
        xor ecx, ecx
        mov qword[rbp - 72], rax
kfm2_LBB13_6:
        cmp eax, ecx
        jbe kfm2_LBB13_42
        cmp dword[rbx + 4096], 32768
        je kfm2_LBB13_8
        mov ecx, ecx
        mov qword[rbp - 80], rcx
        mov r15, rcx
        shl r15, 10
        cmp byte[r15 + r14 + 32], 0
        je kfm2_LBB13_11
        add r14, r15
        add r14, 32
        jmp kfm2_LBB13_12
kfm2_LBB13_11:
        lea rsi, [r15 + r14]
        add rsi, 16
        lea r14, [rbp - 93]
        mov rdi, r14
        call alias_name
kfm2_LBB13_12:
        mov rdi, r14
        mov esi, 984
        call ft_length
        cmp eax, 984
        je kfm2_LBB13_8
        mov r13d, eax
        inc r13d
        cmp r13d, dword[rbx + 4136]
        jbe kfm2_LBB13_14
        mov r12d, dword[name_blocks]
        lea rcx, [name_owner]
        xor eax, eax
kfm2_LBB13_16:
        cmp r12, rax
        je kfm2_LBB13_21
        cmp qword[rcx], 0
        je kfm2_LBB13_19
        inc rax
        add rcx, 8
        jmp kfm2_LBB13_16
kfm2_LBB13_14:
        mov rax, qword[rbp - 56]
        mov r12, qword[rax]
        jmp kfm2_LBB13_25
kfm2_LBB13_19:
        cmp r12d, eax
        jne kfm2_LBB13_20
kfm2_LBB13_21:
        cmp r12d, 1024
        je kfm2_LBB13_8
        lea edi, [r12 + 1]
        call resize_names
        test eax, eax
        je kfm2_LBB13_8
        mov rax, r12
        jmp kfm2_LBB13_24
kfm2_LBB13_20:
        mov r12d, eax
kfm2_LBB13_24:
        mov rcx, qword[rbp - 56]
        lea rdx, [name_owner]
        mov qword[rdx + 8*rax], rcx
        shl r12d, 16
        add r12, qword[name_base]
        mov qword[rbx + 4128], r12
        mov dword[rbx + 4136], 65536
kfm2_LBB13_25:
        lea rax, [read_buffer]
        add rax, r15
        mov ecx, r13d
        xor edx, edx
kfm2_LBB13_26:
        cmp rcx, rdx
        je kfm2_LBB13_28
        mov sil, byte[r14 + rdx]
        mov byte[r12 + rdx], sil
        inc rdx
        jmp kfm2_LBB13_26
kfm2_LBB13_28:
        add qword[rbx + 4128], rcx
        sub dword[rbx + 4136], r13d
        test r12, r12
        je kfm2_LBB13_8
        mov ecx, dword[rbx + 4096]
        lea edx, [rcx + 1]
        mov dword[rbx + 4096], edx
        imul r13, rcx, 24
        mov qword[rbx + r13 + 4160], r12
        lea r14, [read_buffer]
        mov rcx, qword[r15 + r14 + 8]
        mov qword[rbx + r13 + 4144], rcx
        mov al, byte[rax]
        mov byte[rbx + r13 + 4157], al
        mov ecx, dword[r15 + r14 + 28]
        mov dword[rbx + r13 + 4152], ecx
        shr al, 4
        and al, 1
        mov cl, byte[rbx + r13 + 4156]
        and cl, -8
        or cl, al
        mov byte[rbx + r13 + 4156], cl
        mov r15b, 1
        test al, al
        jne kfm2_LBB13_41
        mov rdi, r12
        call extension
        cmp rax, r12
        je kfm2_LBB13_31
        mov r14, rax
        cmp byte[rax], 0
        je kfm2_LBB13_31
        mov ebx, 191
        push 3
        pop rax
        mov r12d, eax
kfm2_LBB13_34:
        cmp r12d, ebx
        jae kfm2_LBB13_35
        lea r15d, [r12 + rbx]
        shr r15d, 1
        imul rsi, r15, 10
        lea rax, [types]
        add rsi, rax
        mov rdi, r14
        call compare_text
        lea edx, [r15 + 1]
        mov ecx, r15d
        test eax, eax
        js kfm2_LBB13_38
        mov ecx, ebx
        mov r12d, edx
kfm2_LBB13_38:
        mov ebx, ecx
        jne kfm2_LBB13_34
        jmp kfm2_LBB13_39
kfm2_LBB13_31:
        xor r15d, r15d
        jmp kfm2_LBB13_40
kfm2_LBB13_35:
        xor r15d, r15d
kfm2_LBB13_39:
        mov rbx, qword[rbp - 64]
kfm2_LBB13_40:
        lea r14, [read_buffer]
kfm2_LBB13_41:
        mov byte[rbx + r13 + 4158], r15b
        mov rcx, qword[rbp - 80]
        inc ecx
        push 13
        pop r15
        push 105
        pop r12
        mov rax, qword[rbp - 72]
        jmp kfm2_LBB13_6
kfm2_LBB13_42:
        cmp dword[rbx + 4124], 0
        je kfm2_LBB13_4
        jmp kfm2_LBB13_43
kfm2_LBB13_8:
        mov dword[rbx + 4124], 1
kfm2_LBB13_43:
        push 6
        pop rdi
        mov rsi, qword[rbp - 48]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call trim_names
        mov rdi, rbx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp arrange
kfm2_LBB13_44:
        mov dword[rbx + 4120], 1
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp trim_names
kfm2_LBB13_45:
        setne al
        movzx eax, al
        mov dword[rbx + 4120], eax
        jmp kfm2_LBB13_43
copy_text:
        push rbp
        mov rbp, rsp
        xor eax, eax
kfm2_LBB14_1:
        lea ecx, [rax + 1]
        cmp ecx, esi
        jae kfm2_LBB14_4
        mov cl, byte[rdx + rax]
        test cl, cl
        je kfm2_LBB14_4
        mov byte[rdi + rax], cl
        inc rax
        jmp kfm2_LBB14_1
kfm2_LBB14_4:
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
kfm2_LBB15_1:
        cmp rcx, rdx
        je kfm2_LBB15_5
        cmp qword[rdx + rsi], rax
        jne kfm2_LBB15_4
        and qword[rdx + rsi], 0
kfm2_LBB15_4:
        add rdx, 8
        jmp kfm2_LBB15_1
kfm2_LBB15_5:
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
kfm2_LBB16_1:
        cmp rax, rcx
        je kfm2_LBB16_4
        inc rcx
        cmp qword[rdx], 0
        lea rdx, [rdx - 8]
        je kfm2_LBB16_1
        mov edi, eax
        sub edi, ecx
        inc edi
kfm2_LBB16_4:
        cmp edi, eax
        jae kfm2_LBB16_5
        pop rbp
        jmp resize_names
kfm2_LBB16_5:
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
kfm2_LBB17_1:
        dec r14d
        cmp r14d, -1
        je kfm2_LBB17_2
        mov edx, dword[rbx + 4096]
        mov rdi, rbx
        mov esi, r14d
        call sift_down
        jmp kfm2_LBB17_1
kfm2_LBB17_2:
        mov r14d, dword[rbx + 4096]
        lea r15, [rbx + 4144]
kfm2_LBB17_3:
        cmp r14, 1
        jbe kfm2_LBB17_6
        dec r14
        mov eax, r14d
        imul rax, rax, 24
        mov rcx, qword[r15 + 16]
        mov qword[rbp - 32], rcx
        movups xmm0, dqword[r15]
        movaps dqword[rbp - 48], xmm0
        mov rcx, qword[rbx + rax + 4160]
        mov qword[r15 + 16], rcx
        movups xmm0, dqword[rbx + rax + 4144]
        movups dqword[r15], xmm0
        mov rcx, qword[rbp - 32]
        mov qword[rbx + rax + 4160], rcx
        movaps xmm0, dqword[rbp - 48]
        movups dqword[rbx + rax + 4144], xmm0
        mov rdi, rbx
        xor esi, esi
        mov edx, r14d
        call sift_down
        jmp kfm2_LBB17_3
kfm2_LBB17_6:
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
        jle kfm2_LBB18_2
        add r15, 1581152
        lea rcx, [rax + 1581152]
        mov qword[name_base], rcx
        mov dword[name_blocks], ebx
        mov qword[client_prefix], r15
        add r15, rax
        mov qword[frame], r15
        push 1
        pop r14
kfm2_LBB18_2:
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
kfm2_LBB19_1:
        cmp rcx, 8
        je kfm2_LBB19_4
        mov dl, byte[rsi + rcx]
        cmp dl, 32
        je kfm2_LBB19_3
        mov byte[rdi + rcx], dl
        inc rcx
        jmp kfm2_LBB19_1
kfm2_LBB19_3:
        mov eax, ecx
kfm2_LBB19_4:
        cmp byte[rsi + 8], 32
        je kfm2_LBB19_10
        mov ecx, eax
        lea r8, [rdi + rcx]
        inc r8
        mov byte[r8 - 1], 46
        add eax, 4
        xor edx, edx
kfm2_LBB19_6:
        cmp rdx, 3
        je kfm2_LBB19_10
        mov r9b, byte[rsi + rdx + 8]
        cmp r9b, 32
        je kfm2_LBB19_9
        mov byte[r8 + rdx], r9b
        inc rdx
        jmp kfm2_LBB19_6
kfm2_LBB19_9:
        lea eax, [rcx + rdx]
        inc eax
kfm2_LBB19_10:
        mov eax, eax
        mov byte[rdi + rax], 0
        pop rbp
        ret
extension:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
kfm2_LBB20_1:
        movzx edx, byte[rax]
        cmp edx, 46
        je kfm2_LBB20_4
        test edx, edx
        jne kfm2_LBB20_5
        jmp kfm2_LBB20_3
kfm2_LBB20_4:
        lea rcx, [rax + 1]
kfm2_LBB20_5:
        inc rax
        jmp kfm2_LBB20_1
kfm2_LBB20_3:
        test rcx, rcx
        cmovne rax, rcx
        pop rbp
        ret
compare_text:
        push rbp
        mov rbp, rsp
        xor eax, eax
kfm2_LBB21_1:
        movzx edx, byte[rdi + rax]
        movzx ecx, byte[rsi + rax]
        test edx, edx
        je kfm2_LBB21_2
        lea r8d, [rdx - 65]
        lea r10d, [rdx + 32]
        cmp r8d, 26
        cmovae r10d, edx
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
        cmp r8d, 26
        mov r11d, ecx
        cmovb r11d, r9d
        cmp r10d, r11d
        jne kfm2_LBB21_3
        inc rax
        jmp kfm2_LBB21_1
kfm2_LBB21_2:
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
        xor edx, edx
kfm2_LBB21_3:
        lea esi, [rdx - 65]
        lea eax, [rdx + 32]
        cmp esi, 26
        cmovae eax, edx
        cmp r8d, 26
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
kfm2_LBB22_1:
        lea ebx, [2*r15 + 1]
        cmp ebx, edx
        jae kfm2_LBB22_7
        lea r13d, [r15 + r15]
        add r13d, 2
        mov rax, qword[rbp - 56]
        mov r12d, dword[rax + 4108]
        cmp r13d, edx
        jae kfm2_LBB22_5
        mov eax, ebx
        imul rdi, rax, 24
        add rdi, r14
        mov eax, r13d
        imul rsi, rax, 24
        add rsi, r14
        mov edx, r12d
        call precedes
        test eax, eax
        je kfm2_LBB22_5
        mov ebx, r13d
kfm2_LBB22_5:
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
        je kfm2_LBB22_7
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
        jmp kfm2_LBB22_1
kfm2_LBB22_7:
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
        jne kfm2_LBB23_6
        and al, 1
        and cl, 1
        cmp al, cl
        jne kfm2_LBB23_6
        mov eax, edx
        and eax, 3
        test dl, 4
        mov r15, rdi
        cmove r15, rbx
        cmove eax, edx
        cmove rbx, rdi
        cmp eax, 1
        je kfm2_LBB23_11
        cmp eax, 3
        je kfm2_LBB23_9
        cmp eax, 2
        jne kfm2_LBB23_13
        mov rax, qword[r15]
        cmp qword[rbx], rax
        jne kfm2_LBB23_10
        jmp kfm2_LBB23_13
kfm2_LBB23_6:
        seta al
kfm2_LBB23_7:
        movzx eax, al
kfm2_LBB23_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB23_9:
        mov eax, dword[r15 + 8]
        cmp dword[rbx + 8], eax
        je kfm2_LBB23_13
kfm2_LBB23_10:
        setb al
        jmp kfm2_LBB23_7
kfm2_LBB23_11:
        test byte[rbx + 12], 1
        jne kfm2_LBB23_13
        mov rdi, qword[rbx + 16]
        call extension
        mov r14, rax
        mov rdi, qword[r15 + 16]
        call extension
        mov rdi, r14
        mov rsi, rax
        call compare_text
        test eax, eax
        jne kfm2_LBB23_14
kfm2_LBB23_13:
        mov rdi, qword[rbx + 16]
        mov rsi, qword[r15 + 16]
        call compare_text
kfm2_LBB23_14:
        shr eax, 31
        jmp kfm2_LBB23_8
open_initial_directory:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        lea rdx, [dest_path]
        mov esi, 4096
        call copy_text
        mov r14d, eax
        mov dword[rbx + 4116], 1
        xor r15d, r15d
        mov r12, qword[volume_mask]
        push 1
        pop r13
        lea rdi, [rbp - 48]
kfm2_LBB24_1:
        cmp r15, 54
        je kfm2_LBB24_9
        bt r12, r15
        jae kfm2_LBB24_13
        mov esi, r15d
        call volume_path
        mov ecx, eax
        xor edx, edx
kfm2_LBB24_4:
        cmp rcx, rdx
        je kfm2_LBB24_8
        mov sil, byte[rbx + rdx]
        cmp sil, byte[rbp + rdx - 48]
        jne kfm2_LBB24_7
        inc rdx
        jmp kfm2_LBB24_4
kfm2_LBB24_7:
        cmp ecx, edx
        je kfm2_LBB24_8
        lea rdi, [rbp - 48]
kfm2_LBB24_13:
        inc r15
        jmp kfm2_LBB24_1
kfm2_LBB24_8:
        mov dword[rbx + 4112], r15d
        mov dword[rbx + 4116], eax
        mov r13d, eax
kfm2_LBB24_9:
        cmp r14d, r13d
        jbe kfm2_LBB24_14
        dec r14d
        cmp byte[rbx + r14], 47
        jne kfm2_LBB24_14
        mov byte[rbx + r14], 0
        mov r13d, dword[rbx + 4116]
        jmp kfm2_LBB24_9
kfm2_LBB24_14:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp load_pane
exact_name:
        push rbp
        mov rbp, rsp
        xor eax, eax
kfm2_LBB25_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je kfm2_LBB25_4
        cmp cl, dl
        jne kfm2_LBB25_4
        inc rax
        jmp kfm2_LBB25_1
kfm2_LBB25_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
show_file_info:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, qword[panes]
        mov eax, dword[active]
        imul r15, rax, 790576
        lea rbx, [r14 + r15]
        mov rdi, rbx
        call marked_count
        mov dword[info+4], eax
        test eax, eax
        je kfm2_LBB26_1
        xorps xmm0, xmm0
        movaps dqword[totals+16], xmm0
        movaps dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        xor eax, eax
kfm2_LBB26_5:
        mov dword[info+8], eax
        call clock_ticks
        mov qword[info+16], rax
        mov dword[info], 1
        mov dword[dialog], 8
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp advance_info
kfm2_LBB26_1:
        cmp dword[r14 + r15 + 4096], 0
        je kfm2_LBB26_6
        mov eax, dword[r14 + r15 + 4100]
        imul rax, rax, 24
        test byte[rax + rbx + 4156], 2
        jne kfm2_LBB26_6
        add r14, r15
        add r14, 4100
        xorps xmm0, xmm0
        movaps dqword[totals+16], xmm0
        movaps dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        mov eax, dword[r14]
        jmp kfm2_LBB26_5
kfm2_LBB26_6:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
marked_count:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 4096]
        imul rcx, rax, 24
        xor edx, edx
        xor eax, eax
kfm2_LBB27_1:
        cmp rcx, rdx
        je kfm2_LBB27_2
        bt dword[rdi + rdx + 4156], 2
        adc eax, 0
        add rdx, 24
        jmp kfm2_LBB27_1
kfm2_LBB27_2:
        pop rbp
        ret
        align 16
kfm2_LCPI28_0:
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
        sub rsp, 56
        mov rax, qword[panes]
        mov ecx, dword[active]
        imul rcx, rcx, 790576
        lea rdx, [rax + rcx]
        mov qword[rbp - 56], rdx
        add rax, rcx
        add rax, 4096
        mov qword[rbp - 48], rax
        xor r12d, r12d
        lea r15, [source_path]
        lea r13, [info]
kfm2_LBB28_1:
        cmp r12d, 16
        je kfm2_LBB28_41
        mov ebx, dword[info+12]
        test ebx, ebx
        je kfm2_LBB28_9
        dec ebx
        shl rbx, 4
        mov eax, dword[rbx + r13 + 24]
        mov byte[rax + r15], 0
        movsxd rdx, dword[rbx + r13 + 36]
        test rdx, rdx
        je kfm2_LBB28_13
        lea r14, [rbx + r13]
        add r14, 24
        dec rdx
        mov r8d, 1024
        push 13
        pop rdi
        push 105
        pop rsi
        lea rcx, [read_buffer]
        call native_call
        cmp rax, 1024
        je kfm2_LBB28_15
        test rax, rax
        jne kfm2_LBB28_7
        cmp dword[rbx + r13 + 32], 0
        je kfm2_LBB28_8
kfm2_LBB28_7:
        mov dword[totals+24], 1
kfm2_LBB28_8:
        mov rdi, r14
        call close_info_frame
        jmp kfm2_LBB28_18
kfm2_LBB28_9:
        mov eax, dword[info+8]
        mov rcx, qword[rbp - 48]
        cmp eax, dword[rcx]
        je kfm2_LBB28_43
        lea ecx, [rax + 1]
        mov dword[info+8], ecx
        imul rbx, rax, 24
        mov rcx, qword[rbp - 56]
        mov cl, byte[rbx + rcx + 4156]
        test cl, 2
        jne kfm2_LBB28_39
        cmp dword[info+4], 0
        je kfm2_LBB28_19
        test cl, 4
        jne kfm2_LBB28_20
        jmp kfm2_LBB28_39
kfm2_LBB28_13:
        push 4
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm2_LBB28_17
        lea rcx, [rbx + r13]
        add rcx, 36
        inc eax
        mov dword[rcx], eax
        mov eax, dword[rcx - 8]
        mov dword[rcx - 4], eax
        jmp kfm2_LBB28_39
kfm2_LBB28_15:
        mov eax, dword[rbx + r13 + 32]
        test eax, eax
        je kfm2_LBB28_25
        lea rcx, [rbx + r13]
        add rcx, 32
        dec eax
        mov dword[rcx], eax
        jmp kfm2_LBB28_39
kfm2_LBB28_17:
        mov dword[totals+24], 1
kfm2_LBB28_18:
        dec dword[info+12]
kfm2_LBB28_39:
        inc r12d
        jmp kfm2_LBB28_1
kfm2_LBB28_19:
        mov rcx, qword[rbp - 48]
        cmp eax, dword[rcx + 4]
        jne kfm2_LBB28_39
kfm2_LBB28_20:
        mov rdi, qword[rbp - 56]
        lea r14, [rbx + rdi]
        add r14, 4144
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm2_LBB28_38
        cmp dword[info+4], 0
        jne kfm2_LBB28_23
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, r15
        call copy_text
        mov rax, qword[rbp - 48]
        mov eax, dword[rax]
        mov dword[info+8], eax
kfm2_LBB28_23:
        mov rax, qword[rbp - 56]
        add rax, rbx
        add rax, 4156
        test byte[rax], 1
        jne kfm2_LBB28_28
        movaps xmm0, dqword[kfm2_LCPI28_0]
        movlps xmm0, qword[r14]
        jmp kfm2_LBB28_27
kfm2_LBB28_25:
        inc dword[rbx + r13 + 28]
        test byte[read_buffer], 16
        jne kfm2_LBB28_32
        movaps xmm0, dqword[kfm2_LCPI28_0]
        movlps xmm0, qword[read_buffer+8]
kfm2_LBB28_27:
        paddq xmm0, dqword[totals]
        movdqa dqword[totals], xmm0
        jmp kfm2_LBB28_39
kfm2_LBB28_28:
        inc qword[totals+16]
        push -1
        pop rax
        mov edi, eax
kfm2_LBB28_29:
        inc edi
        cmp byte[rdi + r15], 0
        jne kfm2_LBB28_29
kfm2_LBB28_31:
        call push_info
        jmp kfm2_LBB28_39
kfm2_LBB28_32:
        inc qword[totals+16]
        mov eax, dword[r14]
        lea ebx, [rax + 1]
        cmp ebx, 4095
        ja kfm2_LBB28_38
        cmp dword[info+12], 2048
        je kfm2_LBB28_38
        mov edi, ebx
        add rdi, r15
        mov r14d, 4095
        mov qword[rbp - 64], rax
        sub r14d, eax
        mov qword[rbp - 72], rdi
        mov esi, r14d
        lea rdx, [read_buffer+32]
        call copy_text
        test eax, eax
        je kfm2_LBB28_36
        mov ecx, eax
        lea rdx, [read_buffer]
        cmp byte[rcx + rdx + 32], 0
        je kfm2_LBB28_40
kfm2_LBB28_36:
        lea rdi, [rbp - 85]
        lea rsi, [read_buffer+16]
        call alias_name
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        lea rdx, [rbp - 85]
        call copy_text
        test eax, eax
        je kfm2_LBB28_38
        mov ecx, eax
        cmp byte[rbp + rcx - 85], 0
        je kfm2_LBB28_40
kfm2_LBB28_38:
        mov dword[totals+24], 1
        jmp kfm2_LBB28_39
kfm2_LBB28_40:
        mov rcx, qword[rbp - 64]
        mov byte[rcx + r15], 47
        add eax, ebx
        mov edi, eax
        jmp kfm2_LBB28_31
kfm2_LBB28_41:
        call clock_ticks
        mov rcx, rax
        mov rdx, rax
        sub rdx, qword[info+16]
        xor eax, eax
        cmp rdx, 5
        jb kfm2_LBB28_45
        mov qword[info+16], rcx
        jmp kfm2_LBB28_44
kfm2_LBB28_43:
        and dword[info], 0
kfm2_LBB28_44:
        push 1
        pop rax
kfm2_LBB28_45:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
item_path:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov rdx, qword[rsi + 16]
        lea rdi, [source_path]
        mov rsi, rax
        pop rbp
        jmp child_path
push_info:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        mov eax, dword[info+12]
        lea r14, [info]
        cmp eax, 8
        jb kfm2_LBB30_2
        add eax, -8
        shl rax, 4
        lea rdi, [rax + r14]
        add rdi, 24
        call close_info_frame
        mov eax, dword[info+12]
kfm2_LBB30_2:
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
close_info_frame:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        movsxd rsi, dword[rdi + 12]
        test rsi, rsi
        je kfm2_LBB31_2
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm2_LBB31_2:
        and dword[rbx + 12], 0
        add rsp, 8
        pop rbx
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
        jb kfm2_LBB32_5
        mov ecx, eax
        cmp byte[r15 + rcx - 1], 47
        je kfm2_LBB32_3
        inc eax
        mov byte[r15 + rcx], 47
        mov rcx, rax
kfm2_LBB32_3:
        add r15, rcx
        mov esi, 4096
        sub esi, eax
        mov rdi, r15
        mov rdx, rbx
        call copy_text
        test eax, eax
        je kfm2_LBB32_5
        mov eax, eax
        xor r14d, r14d
        cmp byte[rbx + rax], 0
        sete r14b
kfm2_LBB32_5:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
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
        lea rdx, [rbp - 384]
        push 40
        pop rcx
        xor r8d, r8d
        call native_call
        mov byte[rbp - 41], 1
        cmp rax, 40
        jne kfm2_LBB33_2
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
        cmp eax, 38025
        setae byte[rbp - 41]
kfm2_LBB33_2:
        push 1
        pop r12
        xor ebx, ebx
        push 14
        pop rax
        mov dword[rbp - 84], eax
kfm2_LBB33_3:
        cmp r12, 11
        je kfm2_LBB33_8
        lea edi, [r12 - 1]
        call function_x
        mov r13d, eax
        lea r14d, [r13 + 1]
        mov eax, dword[client_height]
        mov qword[rbp - 56], rax
        add eax, -19
        mov dword[rbp - 60], eax
        mov edi, r12d
        call function_x
        mov qword[rbp - 72], r12
        mov r12d, eax
        sub r12d, r13d
        lea r15d, [r12 - 2]
        lea rax, [labels]
        mov qword[rbp - 80], rbx
        mov rdi, qword[rbx + rax]
        mov qword[rbp - 104], rdi
        push 32
        pop rsi
        call ft_length
        mov dword[rbp - 88], eax
        cmp byte[rbp - 41], 0
        je kfm2_LBB33_6
        cmp qword[rbp - 80], 72
        push 12
        pop rax
        mov ebx, r15d
        mov r15d, eax
        push 18
        pop rax
        cmove r15d, eax
        lea rdi, [rbp - 92]
        mov rsi, qword[rbp - 72]
        call decimal
        mov edi, r14d
        mov esi, dword[rbp - 60]
        mov edx, ebx
        push 17
        pop rcx
        mov r8d, 10329501
        call kfm_box
        lea edi, [r13 + 2]
        mov rax, qword[rbp - 56]
        lea esi, [rax - 18]
        lea edx, [r12 - 4]
        push 15
        pop rcx
        mov r8d, 9949588
        call kfm_box
        lea r14d, [r13 + 3]
        mov rax, qword[rbp - 56]
        lea ebx, [rax - 17]
        add r12d, -5
        mov edi, r14d
        mov esi, ebx
        mov edx, r12d
        push 14
        pop rcx
        mov r8d, 41216
        call kfm_box
        mov edi, r14d
        mov esi, ebx
        mov edx, r15d
        push 14
        pop rcx
        mov r8d, 6316287
        call kfm_box
        lea r14d, [r15 + r13]
        add r14d, 3
        sub r12d, r15d
        mov edi, r14d
        mov esi, ebx
        mov edx, r12d
        push 13
        pop rcx
        mov r8d, 43520
        call kfm_box
        mov r15d, dword[rbp - 88]
        imul eax, r15d, -6
        add eax, r12d
        cdq
        push 2
        pop rcx
        idiv ecx
        mov qword[rbp - 112], rax
        add eax, r14d
        mov dword[rbp - 60], eax
        lea edi, [r13 + 7]
        mov r12, qword[rbp - 56]
        lea ebx, [r12 - 13]
        mov esi, ebx
        push 2
        pop rdx
        mov ecx, 4473924
        lea r8, [rbp - 92]
        call small
        add r13d, 6
        add r12d, -14
        mov edi, r13d
        mov esi, r12d
        push 2
        pop rdx
        mov ecx, 16777215
        lea r8, [rbp - 92]
        call small
        mov rax, qword[rbp - 112]
        lea edi, [rax + r14]
        inc edi
        mov esi, ebx
        mov edx, r15d
        mov ecx, 4473924
        mov rbx, qword[rbp - 104]
        mov r8, rbx
        call small
        mov edi, dword[rbp - 60]
        mov esi, r12d
        mov edx, r15d
        mov ecx, 16777215
        mov r8, rbx
        jmp kfm2_LBB33_7
kfm2_LBB33_6:
        mov r8d, dword[rbp - 348]
        mov edi, r14d
        mov esi, dword[rbp - 60]
        mov edx, r15d
        push 17
        pop rcx
        call kfm_box
        add r13d, 2
        mov rbx, qword[rbp - 56]
        lea esi, [rbx - 18]
        add r12d, -4
        mov r8d, dword[rbp - 372]
        mov edi, r13d
        mov edx, r12d
        push 15
        pop rcx
        call kfm_box
        mov r8d, dword[rbp - 88]
        imul eax, r8d, -6
        add eax, r15d
        cdq
        push 2
        pop rcx
        idiv ecx
        add r14d, eax
        add ebx, -14
        mov ecx, dword[rbp - 368]
        mov edi, r14d
        mov esi, ebx
        mov edx, r8d
        mov r8, qword[rbp - 104]
kfm2_LBB33_7:
        call small
        mov rbx, qword[rbp - 80]
        add rbx, 8
        mov r12, qword[rbp - 72]
        inc r12
        jmp kfm2_LBB33_3
kfm2_LBB33_8:
        mov ecx, dword[client_height]
        mov r15d, dword[client_width]
        lea eax, [rcx - 2]
        imul eax, r15d
        add eax, -3
        lea edx, [r15 + 2*r15]
        xor esi, esi
        mov rdi, 33924950251325647
kfm2_LBB33_9:
        cmp esi, 3
        je kfm2_LBB33_14
        mov r8d, esi
        xor r8d, 3
        mov r9, qword[frame]
        mov r10d, eax
kfm2_LBB33_11:
        sub r8, 1
        jb kfm2_LBB33_13
        movsxd r10, r10d
        mov qword[r9 + 4*r10 - 4], rdi
        add r10d, -3
        jmp kfm2_LBB33_11
kfm2_LBB33_13:
        inc esi
        sub eax, edx
        jmp kfm2_LBB33_9
kfm2_LBB33_14:
        mov eax, dword[dialog]
        test eax, eax
        je kfm2_LBB33_98
        cmp eax, 100
        je kfm2_LBB33_31
        cmp eax, 101
        je kfm2_LBB33_39
        cmp eax, 102
        jne kfm2_LBB33_43
        mov eax, dword[command_count]
        imul edx, eax, 22
        mov esi, 216
        add esi, dword[menu_x]
        cmp esi, r15d
        jle kfm2_LBB33_20
        add r15d, -216
        mov dword[menu_x], r15d
kfm2_LBB33_20:
        mov esi, dword[menu_y]
        add esi, edx
        cmp esi, ecx
        jle kfm2_LBB33_22
        sub ecx, edx
        mov dword[menu_y], ecx
kfm2_LBB33_22:
        push 3
        pop r12
        xor r13d, r13d
        push 22
        pop rbx
kfm2_LBB33_23:
        cmp r13d, eax
        jae kfm2_LBB33_98
        mov r8d, 3561074
        cmp r13d, dword[command_row]
        je kfm2_LBB33_26
        mov r8d, 2505548
kfm2_LBB33_26:
        mov r14d, dword[menu_y]
        lea esi, [r12 + r14]
        add esi, -3
        mov edi, dword[menu_x]
        mov edx, 216
        mov ecx, ebx
        call kfm_box
        mov eax, dword[first_command]
        add rax, r13
        mov rcx, rax
        shl rcx, 4
        lea rdx, [menu_items]
        mov r15, qword[rcx + rdx]
        cmp eax, 1
        je kfm2_LBB33_28
kfm2_LBB33_27:
        mov edi, dword[menu_x]
        add edi, 12
        add r14d, r12d
        mov esi, r14d
        mov edx, 15330802
        mov rcx, r15
        call kfm_text
        mov eax, dword[command_count]
        inc r13
        add r12d, 22
        jmp kfm2_LBB33_23
kfm2_LBB33_28:
        call current
        test rax, rax
        je kfm2_LBB33_27
        test byte[rax + 12], 1
        je kfm2_LBB33_27
        lea r15, [kfm2_L_str_44]
        jmp kfm2_LBB33_27
kfm2_LBB33_31:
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
        lea rcx, [kfm2_L_str_38]
        push 16
        pop rdi
        push 12
        pop rsi
        mov edx, 11397364
        call dialog_text
        lea r14, [reltable.paint]
        push 41
        pop r13
        xor r12d, r12d
        push 22
        pop rbx
kfm2_LBB33_32:
        cmp r12, 3
        je kfm2_LBB33_37
        mov eax, dword[choice]
        cmp r12, rax
        jne kfm2_LBB33_35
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
        jmp kfm2_LBB33_36
kfm2_LBB33_35:
        imul r15d, r12d, 26
kfm2_LBB33_36:
        mov eax, dword[pending]
        bt eax, r12d
        lea rcx, [kfm2_L_str_39]
        lea rax, [kfm2_L_str_40]
        cmovae rcx, rax
        add r15d, 44
        mov edi, ebx
        mov esi, r15d
        mov edx, 16766604
        call dialog_text
        movsxd rcx, dword[r14]
        lea rax, [reltable.paint]
        add rcx, rax
        push 58
        pop rdi
        mov esi, r15d
        mov edx, 15330802
        call dialog_text
        inc r12
        add r14, 4
        add r13d, 26
        jmp kfm2_LBB33_32
kfm2_LBB33_37:
        lea rcx, [kfm2_L_str_41]
        push 22
        pop rdi
        mov esi, 139
        mov edx, 11397364
        call dialog_text
        mov ebx, -576
        mov eax, dword[client_width]
        add eax, ebx
        cdq
        push 2
        pop r13
        idiv r13d
        lea edi, [rax + 216]
        mov r14d, -192
        mov eax, dword[client_height]
        add eax, r14d
        cdq
        idiv r13d
        mov r15d, 134
        lea esi, [rax + r15]
        push 26
        pop r12
        mov edx, 148
        mov ecx, r12d
        mov r8d, 3561074
        call kfm_box
        add ebx, dword[client_width]
        mov eax, ebx
        cdq
        idiv r13d
        lea edi, [rax + 382]
        add r14d, dword[client_height]
        mov eax, r14d
        cdq
        idiv r13d
        add r15d, eax
        mov esi, r15d
        mov edx, 153
        mov ecx, r12d
        mov r8d, 3561074
        call kfm_box
        lea rcx, [kfm2_L_str_42]
        mov edi, 228
        mov esi, 139
        mov edx, 15330802
        call dialog_text
        lea rcx, [kfm2_L_str_43]
        mov edi, 394
        mov esi, 139
kfm2_LBB33_38:
        mov edx, 15330802
        jmp kfm2_LBB33_97
kfm2_LBB33_39:
        shr r15d, 1
        mov ecx, dword[active]
        imul ecx, r15d
        lea eax, [rcx + 118]
        mov dword[rbp - 80], eax
        lea eax, [r15 - 122]
        mov dword[rbp - 72], eax
        mov eax, dword[first_parent]
        add ecx, 124
        mov qword[rbp - 56], rcx
        add r15d, -134
        lea rcx, [ends]
        lea r13, [rcx + 4*rax]
        imul ebx, eax, 20
        add ebx, 37
        mov r14, rax
        mov qword[rbp - 104], r15
kfm2_LBB33_40:
        mov ecx, dword[parents]
        cmp r14, rcx
        jae kfm2_LBB33_98
        lea ecx, [rax + 8]
        cmp r14, rcx
        jae kfm2_LBB33_98
        imul eax, eax, -20
        lea r15d, [rbx + rax]
        lea esi, [rbx + rax]
        add esi, -6
        mov eax, dword[choice]
        xor r8d, r8d
        cmp r14, rax
        sete r8b
        mov edi, dword[rbp - 80]
        mov edx, dword[rbp - 72]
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
        mov r15, qword[rbp - 104]
        mov edx, r15d
        xor ecx, ecx
        mov r8, r12
        call panel_path
        inc r14
        mov eax, dword[first_parent]
        add r13, 4
        add ebx, 20
        jmp kfm2_LBB33_40
kfm2_LBB33_43:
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
        mov r15d, dword[dialog]
        cmp r15d, 14
        je kfm2_LBB33_82
        cmp r15d, 2
        je kfm2_LBB33_51
        cmp r15d, 8
        je kfm2_LBB33_67
        cmp r15d, 9
        je kfm2_LBB33_66
        cmp r15d, 1
        jne kfm2_LBB33_69
        xor r14d, r14d
        lea r15, [reltable.paint.208]
        push 16
        pop rbx
kfm2_LBB33_49:
        cmp r14, 32
        je kfm2_LBB33_98
        movsxd rcx, dword[r14 + r15]
        add rcx, r15
        mov edi, ebx
        mov r12d, dword[rbp - 84]
        mov esi, r12d
        mov edx, 15330802
        call dialog_text
        add r14, 4
        add r12d, 20
        mov dword[rbp - 84], r12d
        jmp kfm2_LBB33_49
kfm2_LBB33_51:
        cmp dword[dialog_pane], 0
        lea rax, [kfm2_L_str_75]
        lea rcx, [kfm2_L_str_74]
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
kfm2_LBB33_52:
        cmp r14, 53
        ja kfm2_LBB33_64
        cmp r12d, 161
        jge kfm2_LBB33_64
        mov rcx, qword[disk_choices]
        bt rcx, r14
        jae kfm2_LBB33_58
        lea ebx, [rax + 1]
        cmp eax, dword[volume_scroll]
        jb kfm2_LBB33_63
        mov rdi, r15
        cmp r14, 47
        ja kfm2_LBB33_59
        mov esi, r14d
        call volume_path
        jmp kfm2_LBB33_60
kfm2_LBB33_58:
        mov ebx, eax
        jmp kfm2_LBB33_63
kfm2_LBB33_59:
        push 16
        pop rsi
        lea rdx, [kfm2_L_str_76]
        call copy_text
        movzx eax, byte[rbp - 370]
        add eax, r14d
        add al, -48
        mov byte[rbp - 370], al
kfm2_LBB33_60:
        mov eax, dword[volume_choice]
        cmp r14, rax
        jne kfm2_LBB33_62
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
kfm2_LBB33_62:
        lea esi, [r12 + 3]
        mov edi, r13d
        mov edx, 15330802
        mov rcx, r15
        call dialog_text
        add r12d, 24
kfm2_LBB33_63:
        inc r14
        mov eax, ebx
        jmp kfm2_LBB33_52
kfm2_LBB33_64:
        mov edi, dword[volume_choice]
        call optical_drive
        test eax, eax
        js kfm2_LBB33_98
        lea rcx, [kfm2_L_str_77]
        push 41
        pop rsi
        mov edi, 188
        jmp kfm2_LBB33_96
kfm2_LBB33_66:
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
        lea rcx, [kfm2_L_str_72]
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
        lea rcx, [kfm2_L_str_73]
        mov edi, ebx
        mov esi, 144
        jmp kfm2_LBB33_96
kfm2_LBB33_67:
        lea rsi, [info_path]
        lea rbx, [rbp - 384]
        push 66
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [kfm2_L_str_90]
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
        lea rcx, [kfm2_L_str_91]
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
        lea rcx, [kfm2_L_str_92]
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
        lea rcx, [kfm2_L_str_93]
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
        je kfm2_LBB33_85
        lea rcx, [kfm2_L_str_94]
        push 16
        pop rdi
        mov esi, 140
        jmp kfm2_LBB33_96
kfm2_LBB33_69:
        call name_dialog
        test eax, eax
        je kfm2_LBB33_87
        mov ebx, dword[view_start]
        mov r13d, dword[caret]
        cmp ebx, r13d
        jbe kfm2_LBB33_72
        and dword[view_start], 0
        xor ebx, ebx
kfm2_LBB33_72:
        xor r12d, r12d
        mov r14d, ebx
kfm2_LBB33_73:
        cmp r14d, r13d
        jae kfm2_LBB33_76
        mov edi, r14d
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        add r12d, eax
        mov edi, r14d
        call next_char
        mov r14d, eax
        jmp kfm2_LBB33_73
kfm2_LBB33_75:
        mov rdi, rsi
        call name_cells
        sub r12d, eax
        mov edi, ebx
        call next_char
        mov ebx, eax
        mov dword[view_start], eax
kfm2_LBB33_76:
        mov esi, ebx
        lea rax, [prompt]
        add rsi, rax
        cmp r12d, 67
        jae kfm2_LBB33_75
        lea rdi, [rbp - 384]
        push 66
        pop rdx
        call clipped
        cmp r15d, 10
        je kfm2_LBB33_106
        cmp r15d, 11
        push 2
        pop rbx
        je kfm2_LBB33_104
        cmp r15d, 12
        je kfm2_LBB33_105
        cmp r15d, 13
        jne kfm2_LBB33_107
        mov eax, dword[active]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        call marked_count
        lea rcx, [kfm2_L_str_98]
        jmp kfm2_LBB33_108
kfm2_LBB33_82:
        cmp dword[batch+12], 0
        je kfm2_LBB33_88
        mov eax, dword[batch]
        cmp eax, 5
        jne kfm2_LBB33_89
        lea rsi, [kfm2_L_str_59]
        jmp kfm2_LBB33_90
kfm2_LBB33_85:
        cmp dword[totals+24], 0
        je kfm2_LBB33_98
        lea rcx, [kfm2_L_str_95]
        push 16
        pop rdi
        mov esi, 140
        mov edx, 16766604
        jmp kfm2_LBB33_97
kfm2_LBB33_87:
        cmp r15d, 6
        lea rax, [kfm2_L_str_79]
        lea rdx, [kfm2_L_str_80]
        cmove rdx, rax
        cmp r15d, 5
        lea rcx, [kfm2_L_str_78]
        cmovne rcx, rdx
        push 16
        pop rbx
        push 20
        pop rsi
        mov edi, ebx
        mov edx, 11397364
        call dialog_text
        lea rcx, [kfm2_L_str_73]
        push 68
        pop rsi
        mov edi, ebx
        jmp kfm2_LBB33_96
kfm2_LBB33_88:
        lea rsi, [kfm2_L_str_58]
        jmp kfm2_LBB33_90
kfm2_LBB33_89:
        cmp eax, 6
        lea rax, [kfm2_L_str_60]
        lea rsi, [kfm2_L_str_61]
        cmove rsi, rax
kfm2_LBB33_90:
        lea rbx, [rbp - 384]
        mov rdi, rbx
        call ft_append
        lea rsi, [kfm2_L_str_62]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+8]
        inc esi
        mov rdi, rax
        call ft_number
        lea rsi, [kfm2_L_str_63]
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
        je kfm2_LBB33_93
        call progress_name
        lea rdi, [batch+32]
        mov rsi, rax
        call compare_text
        test eax, eax
        je kfm2_LBB33_93
        lea rsi, [batch+32]
        push 62
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [kfm2_L_str_64]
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
kfm2_LBB33_93:
        mov r14d, -576
        mov eax, dword[client_width]
        add eax, r14d
        cdq
        push 2
        pop r12
        idiv r12d
        lea edi, [rax + 16]
        mov r15d, -192
        mov eax, dword[client_height]
        add eax, r15d
        cdq
        idiv r12d
        lea esi, [rax + 82]
        push 15
        pop rbx
        mov edx, 544
        mov ecx, ebx
        mov r8d, 65280
        call kfm_box
        add r14d, dword[client_width]
        mov eax, r14d
        cdq
        idiv r12d
        add r15d, dword[client_height]
        lea edi, [rax + 16]
        mov eax, r15d
        cdq
        idiv r12d
        lea esi, [rax + 82]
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
        mov edx, eax
        mov ecx, ebx
        call kfm_box
        cmp dword[batch+4160], 0
        je kfm2_LBB33_99
        lea rcx, [kfm2_L_str_65]
        push 16
        pop rdi
        push 126
kfm2_LBB33_95:
        pop rsi
kfm2_LBB33_96:
        mov edx, 11320525
kfm2_LBB33_97:
        call dialog_text
kfm2_LBB33_98:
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
kfm2_LBB33_99:
        cmp dword[batch+4156], 0
        je kfm2_LBB33_101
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
        lea rax, [kfm2_L_str_66]
        lea rsi, [kfm2_L_str_67]
        cmove rsi, rax
        call ft_append
        push 16
        pop rdi
        push 126
        pop rsi
        mov edx, 11320525
        mov rcx, rbx
        jmp kfm2_LBB33_97
kfm2_LBB33_101:
        cmp qword[batch+4168], 0
        je kfm2_LBB33_120
        cmp dword[batch+4128], 0
        je kfm2_LBB33_121
        mov eax, dword[batch+4136]
        add rax, qword[transfer]
        jmp kfm2_LBB33_122
kfm2_LBB33_104:
        lea rcx, [kfm2_L_str_78]
        jmp kfm2_LBB33_108
kfm2_LBB33_105:
        lea rcx, [kfm2_L_str_79]
        jmp kfm2_LBB33_108
kfm2_LBB33_106:
        lea rcx, [kfm2_L_str_99]
        push 2
        pop rbx
        jmp kfm2_LBB33_108
kfm2_LBB33_107:
        cmp r15d, 4
        lea rax, [kfm2_L_str_100]
        lea rcx, [kfm2_L_str_101]
        cmove rcx, rax
kfm2_LBB33_108:
        add r15d, -14
        cmp r15d, -3
        push 20
        pop rsi
        push 14
        pop rax
        cmovb esi, eax
        push 16
        pop rdi
        mov edx, 11397364
        call dialog_text
        mov eax, -576
        add eax, dword[client_width]
        cdq
        idiv ebx
        lea edi, [rax + 16]
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ebx
        lea esi, [rax + 44]
        push 22
        pop rcx
        mov edx, 540
        mov r8d, 1582386
        call kfm_box
        mov eax, dword[caret]
        mov ecx, dword[anchor]
        cmp eax, ecx
        mov edx, ecx
        cmova edx, eax
        mov dword[rbp - 80], edx
        cmovb ecx, eax
        mov dword[rbp - 72], ecx
        mov r14d, dword[view_start]
        xor eax, eax
        mov qword[rbp - 56], rax
        xor r13d, r13d
        xor ebx, ebx
kfm2_LBB33_109:
        cmp r14d, dword[rbp - 80]
        jae kfm2_LBB33_112
        mov edi, r14d
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        mov r15d, eax
        add r15d, ebx
        cmp r15d, 66
        ja kfm2_LBB33_112
        mov edi, r14d
        call next_char
        mov r14d, eax
        cmp eax, dword[rbp - 72]
        mov rax, qword[rbp - 56]
        cmovbe eax, r15d
        mov qword[rbp - 56], rax
        cmovbe r13d, r15d
        mov ebx, r15d
        jmp kfm2_LBB33_109
kfm2_LBB33_112:
        sub ebx, r13d
        je kfm2_LBB33_114
        mov eax, -576
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        mov rdx, qword[rbp - 56]
        lea edi, [rax + 8*rdx]
        add edi, 20
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ecx
        lea esi, [rax + 44]
        shl ebx, 3
        push 22
        pop rcx
        mov edx, ebx
        mov r8d, 3561074
        call kfm_box
kfm2_LBB33_114:
        push 20
        pop rdi
        push 47
        pop rsi
        lea rcx, [rbp - 384]
        mov edx, 15330802
        call dialog_text
        mov eax, dword[anchor]
        cmp eax, dword[caret]
        jne kfm2_LBB33_116
        mov eax, -576
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        lea edi, [rax + 8*r12]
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
kfm2_LBB33_116:
        mov eax, dword[dialog]
        lea ecx, [rax - 14]
        cmp ecx, -3
        jae kfm2_LBB33_118
        lea rcx, [kfm2_L_str_105]
        jmp kfm2_LBB33_119
kfm2_LBB33_118:
        xor ecx, ecx
        cmp eax, 13
        setne cl
        xor ecx, dword[active]
        imul rsi, rcx, 790576
        add rsi, qword[panes]
        lea rbx, [rbp - 384]
        push 53
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [kfm2_L_str_102]
        push 16
        pop rdi
        push 76
        pop r14
        mov esi, r14d
        mov edx, 11320525
        call dialog_text
        push 112
        pop rdi
        mov esi, r14d
        mov edx, 11320525
        mov rcx, rbx
        call dialog_text
        mov eax, dword[dialog]
        add eax, -14
        cmp eax, -3
        lea rax, [kfm2_L_str_105]
        lea rcx, [kfm2_L_str_104]
        cmovb rcx, rax
kfm2_LBB33_119:
        mov rax, qword[edit_error]
        test rax, rax
        mov esi, 11320525
        mov edx, 16766604
        cmove edx, esi
        cmovne rcx, rax
        push 16
        pop rdi
        push 106
        pop rsi
        call dialog_text
        mov ebx, -576
        mov eax, dword[client_width]
        add eax, ebx
        cdq
        push 2
        pop r13
        idiv r13d
        lea edi, [rax + 336]
        mov r15d, -192
        mov eax, dword[client_height]
        add eax, r15d
        cdq
        idiv r13d
        mov r14d, 134
        lea esi, [rax + r14]
        push 98
        pop rdx
        push 24
        pop r12
        mov ecx, r12d
        mov r8d, 3561074
        call kfm_box
        add ebx, dword[client_width]
        mov eax, ebx
        cdq
        idiv r13d
        lea edi, [rax + 446]
        add r15d, dword[client_height]
        mov eax, r15d
        cdq
        idiv r13d
        add r14d, eax
        push 110
        pop rdx
        mov esi, r14d
        mov ecx, r12d
        mov r8d, 1582386
        call kfm_box
        lea rcx, [kfm2_L_str_106]
        mov edi, 370
        mov esi, 138
        mov edx, 15330802
        call dialog_text
        lea rcx, [kfm2_L_str_107]
        mov edi, 476
        mov esi, 138
        jmp kfm2_LBB33_38
kfm2_LBB33_120:
        lea rcx, [kfm2_L_str_71]
        push 16
        pop rdi
        push 122
        jmp kfm2_LBB33_95
kfm2_LBB33_121:
        mov eax, dword[active]
        mov rcx, qword[batch+16]
        mov edx, dword[batch+8]
        mov ecx, dword[rcx + 4*rdx]
        imul rcx, rcx, 24
        imul rax, rax, 790576
        add rax, qword[panes]
        add rax, rcx
        add rax, 4144
kfm2_LBB33_122:
        mov rbx, qword[rax]
        mov r15d, -576
        mov eax, dword[client_width]
        add eax, r15d
        cdq
        push 2
        pop r13
        idiv r13d
        lea edi, [rax + 16]
        mov r12d, -192
        mov eax, dword[client_height]
        add eax, r12d
        cdq
        idiv r13d
        lea esi, [rax + 105]
        push 10
        pop r14
        mov edx, 544
        mov ecx, r14d
        mov r8d, 1582386
        call kfm_box
        add r15d, dword[client_width]
        mov eax, r15d
        cdq
        idiv r13d
        lea edi, [rax + 16]
        add r12d, dword[client_height]
        mov eax, r12d
        cdq
        idiv r13d
        lea esi, [rax + 105]
        imul rax, qword[batch+4144], 544
        xor edx, edx
        div rbx
        cmp dword[batch], 6
        mov ecx, 16711680
        mov r8d, 16742144
        cmove r8d, ecx
        mov edx, eax
        mov ecx, r14d
        call kfm_box
        mov esi, dword[batch+4144]
        lea r14, [rbp - 384]
        mov rdi, r14
        call ft_number
        lea rsi, [kfm2_L_str_68]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        cmp dword[batch], 6
        lea rcx, [kfm2_L_str_69]
        lea rsi, [kfm2_L_str_70]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        push 16
        pop rdi
        push 126
        pop rsi
        mov edx, 11320525
        mov rcx, r14
        jmp kfm2_LBB33_97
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
        jne kfm2_LBB34_2
        xor eax, eax
        cmp rbx, qword[volume_mask]
        je kfm2_LBB34_9
kfm2_LBB34_2:
        mov eax, dword[dialog]
        cmp eax, 14
        jne kfm2_LBB34_4
        push 1
        pop rdi
        call close_stream
        lea rax, [kfm2_L_str_108]
        mov qword[status], rax
        mov eax, dword[dialog]
kfm2_LBB34_4:
        cmp eax, 8
        jne kfm2_LBB34_6
        call stop_info
kfm2_LBB34_6:
        mov rax, qword[rbp - 48]
        mov qword[media_generation], rax
        and dword[dialog], 0
        mov qword[volume_mask], rbx
        and qword[last_click], 0
        bsf r12, rbx
        xor r13d, r13d
kfm2_LBB34_7:
        cmp r13, 1581152
        je kfm2_LBB34_8
        mov r14, qword[panes]
        lea r15, [r14 + r13]
        mov cl, byte[r14 + r13 + 4112]
        push 1
        pop rax
        shl rax, cl
        test rbx, rbx
        je kfm2_LBB34_12
        mov esi, r12d
        and rax, rbx
        je kfm2_LBB34_15
kfm2_LBB34_12:
        mov rdi, r15
        call load_pane
        cmp dword[r14 + r13 + 4120], 0
        je kfm2_LBB34_16
        mov eax, dword[r14 + r13 + 4116]
        cmp byte[rax + r15], 0
        je kfm2_LBB34_16
        mov esi, dword[r15 + 4112]
kfm2_LBB34_15:
        mov rdi, r15
        call set_volume
kfm2_LBB34_16:
        add r13, 790576
        jmp kfm2_LBB34_7
kfm2_LBB34_8:
        push 1
        pop rax
kfm2_LBB34_9:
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
        mov ebx, esi
        mov r14, rdi
        call pane_track
        cmp edx, ebx
        cmovl ebx, edx
        xor eax, eax
        test ebx, ebx
        cmovle ebx, eax
        mov ecx, ebx
        sub ecx, dword[r14 + 4104]
        je kfm2_LBB35_2
        add dword[r14 + 4100], ecx
        mov dword[r14 + 4104], ebx
        and qword[last_click], 0
        push 1
        pop rax
kfm2_LBB35_2:
        pop rbx
        pop r14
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
kfm2_LBB36_1:
        cmp r9d, ecx
        je kfm2_LBB36_6
        mov rdi, qword[frame]
        mov r10d, esi
        mov r11, rdx
kfm2_LBB36_3:
        sub r11, 1
        jb kfm2_LBB36_4
        movsxd r10, r10d
        mov dword[rdi + 4*r10], r8d
        inc r10d
        jmp kfm2_LBB36_3
kfm2_LBB36_4:
        inc r9d
        add esi, eax
        jmp kfm2_LBB36_1
kfm2_LBB36_6:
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
        sub rsp, 184
        mov r15, qword[panes]
        mov r14d, edi
        mov r12d, dword[client_width]
        shr r12d, 1
        mov qword[rbp - 120], r12
        mov dword[rbp - 60], edi
        imul r12d, edi
        lea edi, [r12 + 4]
        push 9
        pop rsi
        push 110
        pop rdx
        push 22
        pop rcx
        xor ebx, ebx
        mov qword[rbp - 80], rdi
        xor r8d, r8d
        call box_button
        lea edi, [r12 + 5]
        push 10
        pop rsi
        push 90
        pop rdx
        push 20
        pop rcx
        mov r8d, 16777215
        call kfm_box
        imul rax, r14, 790576
        mov qword[rbp - 112], r15
        mov qword[rbp - 104], rax
        lea r14, [r15 + rax]
        add r14, 4112
        mov eax, dword[r14]
        cmp eax, 16
        mov ecx, 4590
        mov edx, 6426
        cmovb rdx, rcx
        cmp eax, 6
        mov r15d, 3672
        cmovae r15, rdx
        call kfm2_devices
        add rax, r15
        mov rcx, qword[frame]
        mov edx, dword[client_width]
        imul esi, edx, 12
        mov qword[rbp - 96], r12
        add esi, r12d
        add esi, 9
kfm2_LBB37_1:
        cmp ebx, 17
        je kfm2_LBB37_6
        xor edi, edi
kfm2_LBB37_3:
        cmp rdi, 18
        je kfm2_LBB37_4
        movzx r8d, word[rax]
        movzx r9d, byte[rax + 2]
        shl r9d, 16
        or r9d, r8d
        lea r8d, [rsi + rdi]
        movsxd r8, r8d
        mov dword[rcx + 4*r8], r9d
        inc rdi
        add rax, 3
        jmp kfm2_LBB37_3
kfm2_LBB37_4:
        inc ebx
        add rsi, rdx
        jmp kfm2_LBB37_1
kfm2_LBB37_6:
        mov rcx, qword[rbp - 104]
        mov rax, qword[rbp - 112]
        lea r13, [rax + rcx]
        mov esi, dword[r14]
        lea r15, [rbp - 192]
        mov rdi, r15
        call volume_path
        mov r12, qword[rbp - 96]
        lea edi, [r12 + 29]
        push 16
        pop r14
        push 9
        pop rbx
        mov esi, r14d
        mov edx, ebx
        xor ecx, ecx
        mov r8, r15
        call small
        lea edi, [r12 + 101]
        lea r8, [kfm2_L_str_15]
        push 1
        pop rdx
        mov esi, r14d
        xor ecx, ecx
        call small
        lea edi, [r12 + 118]
        mov edx, dword[client_width]
        shr edx, 1
        add edx, -122
        push 22
        pop rcx
        mov esi, ebx
        xor r8d, r8d
        call box_button
        lea edi, [r12 + 119]
        mov edx, dword[client_width]
        shr edx, 1
        add edx, -143
        mov r15d, dword[rbp - 60]
        cmp dword[active], r15d
        mov r8d, 92572
        mov ebx, 16777215
        cmovne r8d, ebx
        push 10
        pop rsi
        push 20
        pop rcx
        call kfm_box
        lea edi, [r12 + 123]
        mov edx, dword[client_width]
        shr edx, 1
        add edx, -150
        cmp dword[active], r15d
        mov eax, 0
        cmovne ebx, eax
        mov esi, r14d
        mov ecx, ebx
        xor ebx, ebx
        mov qword[rbp - 208], r13
        mov r8, r13
        call panel_path
        mov eax, dword[client_width]
        shr eax, 1
        lea edi, [r12 + rax]
        add edi, -17
        mov esi, r14d
        push 1
        pop rdx
        xor ecx, ecx
        lea r8, [kfm2_L_str_15]
        call small
        mov rax, qword[rbp - 104]
        mov rcx, qword[rbp - 112]
        add rax, rcx
        add rax, 4108
        mov qword[rbp - 56], rax
        lea eax, [r12 - 6]
        mov dword[rbp - 128], eax
        xor r15d, r15d
        mov r14, qword[rbp - 80]
kfm2_LBB37_7:
        cmp rbx, 16
        je kfm2_LBB37_8
        mov edi, r15d
        call field_x
        mov qword[rbp - 48], rbx
        mov ebx, eax
        lea rdi, [r15 + 1]
        mov qword[rbp - 72], rdi
        call field_x
        mov r12d, eax
        mov edx, eax
        sub edx, ebx
        mov rax, qword[rbp - 56]
        mov r13d, dword[rax]
        and r13d, 3
        xor r8d, r8d
        cmp r15, r13
        sete r8b
        lea edi, [rbx + r14]
        push 34
        pop rsi
        push 20
        pop rcx
        call box_button
        lea edi, [rbx + r14]
        add edi, 4
        mov rbx, qword[rbp - 48]
        lea rax, [reltable.draw_directory]
        movsxd r8, dword[rbx + rax]
        add r8, rax
        push 40
        pop rsi
        push 4
        pop rdx
        xor ecx, ecx
        call small
        cmp r15, r13
        jne kfm2_LBB37_15
        add r12d, dword[rbp - 128]
        mov rax, qword[rbp - 56]
        test byte[rax], 4
        lea r8, [kfm2_L_str_15]
        lea rax, [kfm2_L_str_16]
        cmove r8, rax
        mov edi, r12d
        push 40
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        call small
kfm2_LBB37_15:
        add rbx, 4
        mov r15, qword[rbp - 72]
        jmp kfm2_LBB37_7
kfm2_LBB37_8:
        mov r8, qword[rbp - 120]
        add r8d, -22
        mov ecx, dword[client_height]
        add ecx, -106
        cmp dword[large_icons], 0
        push 34
        pop rsi
        push 20
        pop rax
        cmove esi, eax
        mov eax, ecx
        cdq
        idiv esi
        sub ecx, edx
        push 56
        pop rsi
        mov rdi, qword[rbp - 80]
        mov qword[rbp - 120], r8
        mov edx, r8d
        mov r8d, 16777215
        call kfm_box
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 104]
        lea rsi, [rax + rcx]
        add rsi, 4104
        mov r15d, dword[rsi]
        lea rax, [rax + rcx + 4144]
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 96]
        lea ecx, [rax - 178]
        mov dword[rbp - 140], ecx
        lea ecx, [rax - 134]
        mov dword[rbp - 136], ecx
        lea ecx, [rax - 82]
        mov dword[rbp - 132], ecx
        add eax, 6
        mov dword[rbp - 144], eax
        mov qword[rbp - 200], rsi
kfm2_LBB37_9:
        mov eax, dword[rsi - 8]
        mov ebx, dword[client_height]
        mov r12d, dword[large_icons]
        cmp r15, rax
        mov rdi, qword[rbp - 208]
        jae kfm2_LBB37_11
        mov r9d, dword[rsi]
        lea eax, [rbx - 106]
        test r12d, r12d
        push 34
        pop rcx
        mov r13d, ecx
        push 20
        pop rcx
        cmove r13d, ecx
        cdq
        idiv r13d
        add eax, r9d
        cmp r15, rax
        jae kfm2_LBB37_11
        imul r14, r15, 24
        mov eax, dword[rsi - 4]
        cmp r15, rax
        jne kfm2_LBB37_17
        mov r8d, 14805486
        mov eax, dword[rbp - 60]
        cmp dword[active], eax
        mov r12, qword[rbp - 48]
        jne kfm2_LBB37_18
        test byte[r12 + r14 + 12], 4
        mov ecx, 16772464
        mov eax, 16777215
        cmove ecx, eax
        mov dword[rbp - 84], ecx
        mov r8d, 92572
        jmp kfm2_LBB37_21
kfm2_LBB37_17:
        test byte[settings], 2
        mov r8d, 16777215
        mov eax, 15988988
        cmovne r8d, eax
        test r15b, 1
        mov eax, 16777215
        cmove r8d, eax
        mov r12, qword[rbp - 48]
kfm2_LBB37_18:
        test byte[r12 + r14 + 12], 4
        mov ecx, 13379328
        mov eax, 0
        cmove ecx, eax
        mov dword[rbp - 84], ecx
kfm2_LBB37_21:
        mov qword[rbp - 128], r15
        mov dword[rbp - 148], r9d
        sub r15d, r9d
        imul r15d, r13d
        lea esi, [r15 + 56]
        mov rdi, qword[rbp - 80]
        mov rdx, qword[rbp - 120]
        mov ecx, r13d
        call kfm_box
        mov al, byte[r12 + r14 + 12]
        push 2
        pop rbx
        test al, 2
        jne kfm2_LBB37_24
        push 1
        pop rbx
        test al, 1
        jne kfm2_LBB37_24
        mov al, byte[r12 + r14 + 14]
        cmp al, -65
        movzx eax, al
        mov ecx, 0
        cmovae eax, ecx
        movzx ebx, al
kfm2_LBB37_24:
        mov qword[rbp - 72], r14
        cmp dword[large_icons], 0
        push 32
        pop r12
        push 18
        pop rax
        cmove r12d, eax
        je kfm2_LBB37_26
        call kfm2_large_icons
        imul rcx, rbx, 10
        lea rdx, [types]
        movzx ecx, byte[rcx + rdx + 9]
        shl ecx, 12
        jmp kfm2_LBB37_27
kfm2_LBB37_26:
        call kfm2_icons
        imul rcx, rbx, 10
        lea rdx, [types]
        movzx ecx, byte[rcx + rdx + 8]
        imul ecx, ecx, 1296
kfm2_LBB37_27:
        add rcx, rax
        mov rdx, qword[rbp - 48]
        mov rsi, qword[rbp - 72]
        lea rax, [rdx + rsi]
        mov qword[rbp - 216], rax
        lea eax, [r13 - 9]
        shr eax, 1
        add eax, r15d
        add eax, 56
        mov dword[rbp - 56], eax
        lea rax, [rdx + rsi + 12]
        mov qword[rbp - 224], rax
        mov edx, dword[large_icons]
        mov eax, dword[client_width]
        mov rsi, qword[rbp - 128]
        sub esi, dword[rbp - 148]
        mov edi, r12d
        imul esi, r13d
        add esi, 57
        imul esi, eax
        add esi, dword[rbp - 144]
        xor r8d, r8d
        mov r13d, dword[rbp - 84]
kfm2_LBB37_28:
        cmp r8d, r12d
        je kfm2_LBB37_37
        mov r9, qword[frame]
        mov r10, rdi
        mov r11d, esi
kfm2_LBB37_30:
        sub r10, 1
        jb kfm2_LBB37_31
        mov ebx, dword[rcx]
        test edx, edx
        je kfm2_LBB37_34
        test ebx, ebx
        jns kfm2_LBB37_36
kfm2_LBB37_35:
        and ebx, 16777215
        movsxd r14, r11d
        mov dword[r9 + 4*r14], ebx
kfm2_LBB37_36:
        add rcx, 4
        inc r11d
        jmp kfm2_LBB37_30
kfm2_LBB37_34:
        cmp ebx, 16777214
        jbe kfm2_LBB37_35
        jmp kfm2_LBB37_36
kfm2_LBB37_31:
        inc r8d
        add esi, eax
        jmp kfm2_LBB37_28
kfm2_LBB37_37:
        shr eax, 1
        lea ecx, [rax - 38]
        add eax, -24
        mov rdi, qword[rbp - 80]
        lea esi, [rdi + 38]
        lea r14d, [rdi + 24]
        test edx, edx
        cmovne eax, ecx
        cmovne r14d, esi
        add eax, -186
        cdq
        push 6
        pop rcx
        idiv ecx
        mov r12d, eax
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 72]
        lea r15, [rax + rcx]
        add r15, 16
        mov r8, qword[r15]
        mov edi, r14d
        mov esi, dword[rbp - 56]
        mov edx, r12d
        mov ecx, r13d
        call small
        test byte[settings], 4
        je kfm2_LBB37_39
        inc r14d
        mov r8, qword[r15]
        mov edi, r14d
        mov esi, dword[rbp - 56]
        mov edx, r12d
        mov ecx, r13d
        call small
kfm2_LBB37_39:
        mov r12, qword[rbp - 224]
        mov bl, byte[r12]
        test bl, 2
        jne kfm2_LBB37_50
        mov r14, qword[r15]
        mov rdi, r14
        call extension
        mov edi, dword[client_width]
        shr edi, 1
        add edi, dword[rbp - 140]
        cmp rax, r14
        lea rcx, [kfm2_L_str_18]
        cmove rax, rcx
        test bl, 1
        lea rcx, [kfm2_L_str_17]
        cmovne rax, rcx
        mov esi, dword[rbp - 56]
        push 6
        pop rdx
        mov ecx, r13d
        mov r8, rax
        call small
        test byte[r12], 1
        mov rbx, qword[rbp - 48]
        jne kfm2_LBB37_48
        mov rax, qword[rbp - 216]
        mov rsi, qword[rax]
        xor r14d, r14d
kfm2_LBB37_42:
        cmp rsi, 100000
        jb kfm2_LBB37_45
        cmp r14d, 5
        ja kfm2_LBB37_45
        shr rsi, 10
        inc r14
        jmp kfm2_LBB37_42
kfm2_LBB37_45:
        lea rdi, [rbp - 192]
        call decimal
        xor eax, eax
kfm2_LBB37_46:
        mov ecx, eax
        inc eax
        cmp byte[rbp + rcx - 192], 0
        jne kfm2_LBB37_46
        lea rdx, [kfm2_L_str_27]
        mov dl, byte[r14 + rdx]
        mov byte[rbp + rcx - 192], dl
        mov eax, eax
        mov byte[rbp + rax - 192], 0
        mov edi, dword[client_width]
        shr edi, 1
        add edi, dword[rbp - 136]
        mov esi, dword[rbp - 56]
        push 8
        pop rdx
        mov ecx, r13d
        lea r8, [rbp - 192]
        call small
kfm2_LBB37_48:
        mov rax, qword[rbp - 72]
        mov eax, dword[rbx + rax + 8]
        cmp rax, 65536
        jb kfm2_LBB37_50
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
        mov byte[rbp - 192], al
        or dl, 48
        mov byte[rbp - 191], dl
        mov dil, 46
        mov byte[rbp - 190], dil
        lea eax, [rcx - 10]
        cmp ecx, 10
        setae dl
        movzx eax, al
        cmovb eax, ecx
        or dl, 48
        mov byte[rbp - 189], dl
        or al, 48
        mov byte[rbp - 188], al
        mov byte[rbp - 187], dil
        lea rdi, [rbp - 186]
        call decimal
        mov edi, dword[client_width]
        shr edi, 1
        add edi, dword[rbp - 132]
        mov esi, dword[rbp - 56]
        push 10
        pop rdx
        mov ecx, r13d
        lea r8, [rbp - 192]
        call small
kfm2_LBB37_50:
        mov r15, qword[rbp - 128]
        inc r15
        mov rsi, qword[rbp - 200]
        jmp kfm2_LBB37_9
kfm2_LBB37_11:
        call pane_track
        mov qword[rbp - 48], rax
        mov r15, rdx
        mov r13, qword[rbp - 120]
        mov r14, qword[rbp - 80]
        lea edi, [r14 + r13]
        add ebx, -106
        test r12d, r12d
        push 20
        pop rax
        push 34
        pop rcx
        cmove ecx, eax
        mov eax, ebx
        cdq
        idiv ecx
        sub ebx, edx
        push 56
        pop rsi
        push 14
        pop rdx
        mov ecx, ebx
        mov r8d, 16053492
        call kfm_box
        lea edi, [r14 + r13]
        inc edi
        mov rsi, r15
        shr rsi, 32
        add esi, 56
        test r15d, r15d
        mov eax, 13421772
        mov r8d, 10329501
        cmove r8d, eax
        push 12
        pop rdx
        mov rcx, qword[rbp - 48]
        call kfm_box
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 104]
        cmp dword[rax + rcx + 4120], 0
        je kfm2_LBB37_51
        lea r8, [kfm2_L_str_19]
        jmp kfm2_LBB37_55
kfm2_LBB37_51:
        cmp dword[rax + rcx + 4124], 0
        je kfm2_LBB37_53
        lea r8, [kfm2_L_str_20]
        jmp kfm2_LBB37_55
kfm2_LBB37_53:
        mov eax, dword[rbp - 60]
        cmp dword[active], eax
        jne kfm2_LBB37_57
        mov r8, qword[status]
        test r8, r8
        je kfm2_LBB37_57
kfm2_LBB37_55:
        mov rdi, qword[rbp - 96]
        add edi, 7
        mov esi, dword[client_height]
        add esi, -39
        mov eax, dword[client_width]
        shr eax, 1
        add eax, -16
        cdq
        push 6
        pop rcx
        idiv ecx
        mov edx, eax
        mov ecx, 10485760
kfm2_LBB37_56:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp small
kfm2_LBB37_57:
        mov rax, qword[rbp - 200]
        mov esi, dword[rax - 8]
        lea rbx, [rbp - 192]
        mov rdi, rbx
        call decimal
        mov r15, qword[rbp - 96]
        lea edi, [r15 + 7]
        mov esi, dword[client_height]
        add esi, -39
        push 6
        pop r14
        mov edx, r14d
        xor ecx, ecx
        mov r8, rbx
        call small
        lea edi, [r15 + 50]
        mov esi, dword[client_height]
        add esi, -39
        lea r8, [kfm2_L_str_21]
        push 5
        pop rdx
        xor ecx, ecx
        call small
        mov rdi, qword[rbp - 208]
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
        lea r8, [kfm2_L_str_22]
        push 8
        pop rdx
        mov edi, r15d
        xor ecx, ecx
        jmp kfm2_LBB37_56
field_x:
        push rbp
        mov rbp, rsp
        mov eax, edi
        test edi, edi
        je kfm2_LBB38_7
        mov ecx, dword[client_width]
        shr ecx, 1
        cmp eax, 2
        je kfm2_LBB38_4
        cmp eax, 1
        jne kfm2_LBB38_5
        add ecx, -184
        jmp kfm2_LBB38_6
kfm2_LBB38_4:
        add ecx, -140
        jmp kfm2_LBB38_6
kfm2_LBB38_5:
        lea edx, [rcx - 22]
        add ecx, -88
        cmp eax, 3
        cmovne ecx, edx
kfm2_LBB38_6:
        mov eax, ecx
kfm2_LBB38_7:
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
        mov qword[rbp - 56], rsi
        mov eax, esi
        mov dword[rbp - 44], edi
        or eax, edi
        js kfm2_LBB40_58
        mov rax, qword[rbp - 56]
        add eax, 9
        cmp eax, dword[client_height]
        jg kfm2_LBB40_58
        mov eax, dword[client_width]
        sub eax, dword[rbp - 44]
        jle kfm2_LBB40_58
        mov r14, r8
        mov ebx, ecx
        mov r8d, edx
        push 6
        pop rcx
        cdq
        idiv ecx
        cmp eax, r8d
        cmovl r8d, eax
        mov dword[rbp - 48], r8d
        call glyphs
        mov r12, rax
        mov r15b, 12
kfm2_LBB40_4:
        movzx r13d, byte[r14]
        test r13d, r13d
        je kfm2_LBB40_58
        cmp dword[rbp - 48], 0
        jle kfm2_LBB40_58
        mov rdi, r14
        call name_cells
        cmp eax, 2
        jne kfm2_LBB40_20
        cmp dword[rbp - 48], 1
        je kfm2_LBB40_58
        and r13d, 15
        shl r13d, 12
        movzx eax, byte[r14 + 1]
        and eax, 63
        shl eax, 6
        or eax, r13d
        movzx edi, byte[r14 + 2]
        and edi, 63
        or edi, eax
        call text_cjk_glyph
        add dword[rbp - 48], -2
        test rax, rax
        je kfm2_LBB40_22
        mov rsi, rax
        mov qword[rbp - 72], r14
        mov ecx, dword[client_width]
        mov rax, qword[rbp - 56]
        mov r9d, eax
        mov dword[rbp - 60], ecx
        imul r9d, ecx
        add r9d, dword[rbp - 44]
        xor r8d, r8d
        xor r10d, r10d
kfm2_LBB40_10:
        cmp r10d, 9
        je kfm2_LBB40_21
        xor r11d, r11d
        mov rax, r8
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
        pop rdi
        div edi
kfm2_LBB40_12:
        cmp rcx, rax
        jae kfm2_LBB40_14
        movzx edx, word[rsi + 2*rcx]
        rol dx, 8
        movzx edx, dx
        or r11d, edx
        inc rcx
        jmp kfm2_LBB40_12
kfm2_LBB40_14:
        mov qword[rbp - 80], r8
        mov r13, qword[frame]
        xor r8d, r8d
        mov r14d, r9d
kfm2_LBB40_15:
        cmp r8, 192
        je kfm2_LBB40_19
        movzx edx, r8b
        mov eax, edx
        div r15b
        mov edi, 65535
        mov ecx, eax
        shr edi, cl
        add dl, 16
        movzx eax, dl
        div r15b
        mov edx, 65535
        mov ecx, eax
        shr edx, cl
        xor edx, edi
        test edx, r11d
        je kfm2_LBB40_18
        mov eax, r9d
        mov dword[r13 + 4*rax], ebx
kfm2_LBB40_18:
        inc r9d
        add r8, 16
        jmp kfm2_LBB40_15
kfm2_LBB40_19:
        mov r8, qword[rbp - 80]
        add r8, 16
        mov r9d, r14d
        add r9d, dword[rbp - 60]
        jmp kfm2_LBB40_10
kfm2_LBB40_20:
        dec dword[rbp - 48]
        jmp kfm2_LBB40_23
kfm2_LBB40_21:
        add dword[rbp - 44], 12
        mov r14, qword[rbp - 72]
        add r14, 3
        jmp kfm2_LBB40_4
kfm2_LBB40_22:
        add dword[rbp - 44], 6
        mov r13b, byte[r14]
kfm2_LBB40_23:
        lea rcx, [r14 + 1]
        movzx eax, r13b
        test al, al
        js kfm2_LBB40_25
        mov r14, rcx
        jmp kfm2_LBB40_32
kfm2_LBB40_25:
        add r13b, 62
        cmp r13b, 30
        jae kfm2_LBB40_30
        movzx ecx, byte[rcx]
        mov edx, ecx
        and edx, -64
        cmp edx, 128
        jne kfm2_LBB40_30
        and eax, 31
        shl eax, 6
        add r14, 2
        and ecx, 63
        mov edi, ecx
        or edi, eax
        add eax, ecx
        add eax, -1040
        cmp eax, 47
        ja kfm2_LBB40_40
        add edi, -912
        jmp kfm2_LBB40_29
kfm2_LBB40_30:
        mov al, byte[r14 + 1]
        inc r14
        and al, -64
        cmp al, -128
        je kfm2_LBB40_30
kfm2_LBB40_31:
        push 63
        pop rax
kfm2_LBB40_32:
        lea eax, [rax + 8*rax]
        mov ecx, dword[client_width]
        mov rdx, qword[rbp - 56]
        imul edx, ecx
        add edx, dword[rbp - 44]
        xor esi, esi
kfm2_LBB40_33:
        cmp rsi, 9
        je kfm2_LBB40_57
        lea edi, [rax + rsi]
        mov r8, qword[frame]
        xor r9d, r9d
kfm2_LBB40_35:
        cmp r9, 5
        je kfm2_LBB40_39
        movzx r10d, byte[r12 + rdi]
        bt r10d, r9d
        jae kfm2_LBB40_38
        lea r10d, [rdx + r9]
        movsxd r10, r10d
        mov dword[r8 + 4*r10], ebx
kfm2_LBB40_38:
        inc r9
        jmp kfm2_LBB40_35
kfm2_LBB40_39:
        inc rsi
        add rdx, rcx
        jmp kfm2_LBB40_33
kfm2_LBB40_40:
        mov eax, edi
        and eax, -16
        cmp eax, 1088
        jne kfm2_LBB40_42
        add edi, -864
kfm2_LBB40_29:
        mov eax, edi
        jmp kfm2_LBB40_32
kfm2_LBB40_42:
        cmp edi, 1105
        je kfm2_LBB40_44
        cmp edi, 1025
        jne kfm2_LBB40_45
kfm2_LBB40_44:
        xor eax, eax
        cmp edi, 1025
        sete al
        xor eax, 241
        jmp kfm2_LBB40_32
kfm2_LBB40_45:
        call compact_unicode_glyph
        test rax, rax
        je kfm2_LBB40_31
        mov rdx, rax
        mov esi, dword[client_width]
        mov rdi, qword[rbp - 56]
        imul edi, esi
        add edi, dword[rbp - 44]
        xor r8d, r8d
        xor r9d, r9d
kfm2_LBB40_47:
        cmp r9d, 9
        je kfm2_LBB40_56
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
        jb kfm2_LBB40_50
        or cl, byte[rdx + r10]
kfm2_LBB40_50:
        movzx eax, cl
        mov r10, qword[frame]
        xor ecx, ecx
kfm2_LBB40_51:
        cmp rcx, 6
        je kfm2_LBB40_55
        mov r11d, eax
        shr r11d, cl
        test r11b, 2
        je kfm2_LBB40_54
        lea r11d, [rdi + rcx]
        mov dword[r10 + 4*r11], ebx
kfm2_LBB40_54:
        inc rcx
        jmp kfm2_LBB40_51
kfm2_LBB40_55:
        or r8d, eax
        add rdi, rsi
        jmp kfm2_LBB40_47
kfm2_LBB40_56:
        push 63
        pop rax
        test r8d, r8d
        je kfm2_LBB40_32
kfm2_LBB40_57:
        add dword[rbp - 44], 6
        jmp kfm2_LBB40_4
kfm2_LBB40_58:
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
        mov r13, r8
        mov eax, edx
        push 6
        pop r8
        cdq
        idiv r8d
        mov dword[rbp - 44], eax
        test r13, r13
        je kfm2_LBB41_35
        mov r15d, edx
        mov dword[rbp - 48], edi
        mov dword[rbp - 52], esi
        mov dword[rbp - 68], ecx
        mov cl, byte[r13]
        xor r14d, r14d
        xor ebx, ebx
kfm2_LBB41_2:
        mov r9d, r14d
        test cl, cl
        je kfm2_LBB41_6
        add r9, r13
        mov rdi, r9
        call name_cells
kfm2_LBB41_4:
        inc r14d
        mov cl, byte[r13 + r14]
        mov edx, ecx
        and dl, -64
        cmp dl, -128
        je kfm2_LBB41_4
        add ebx, eax
        jmp kfm2_LBB41_2
kfm2_LBB41_6:
        cmp r14d, 4095
        ja kfm2_LBB41_12
        cmp ebx, dword[rbp - 44]
        ja kfm2_LBB41_12
        xor eax, eax
        mov qword[rbp - 64], rax
        cmp dword[rbp - 44], 10
        jb kfm2_LBB41_9
        test r15d, r15d
        jne kfm2_LBB41_9
        mov r12d, r14d
        mov r15d, r14d
        cmp ebx, dword[rbp - 44]
        jne kfm2_LBB41_26
kfm2_LBB41_12:
        xor eax, eax
        mov ecx, dword[rbp - 44]
        cmp ecx, 4
        setae al
        lea eax, [rax + 2*rax]
        mov qword[rbp - 64], rax
        xor r12d, r12d
        cmp ebx, ecx
        push 6
        pop rbx
        cmovb ebx, r12d
        cmp ecx, 10
        cmovb ebx, r12d
        xor ecx, ecx
        mov qword[rbp - 80], r9
kfm2_LBB41_13:
        mov eax, r12d
        mov qword[rbp - 88], rax
        cmp r12d, r14d
        jae kfm2_LBB41_18
        cmp ecx, ebx
        jae kfm2_LBB41_18
        mov rax, qword[rbp - 88]
        lea rdi, [rax + r13]
        mov r15d, ecx
        call name_cells
        mov ecx, r15d
        mov r9, qword[rbp - 80]
        add eax, r15d
        cmp eax, ebx
        ja kfm2_LBB41_18
kfm2_LBB41_16:
        inc r12d
        mov cl, byte[r13 + r12]
        and cl, -64
        cmp cl, -128
        je kfm2_LBB41_16
        mov ecx, eax
        jmp kfm2_LBB41_13
kfm2_LBB41_18:
        add ecx, dword[rbp - 64]
        mov ebx, r14d
kfm2_LBB41_19:
        mov r15d, ebx
        cmp ebx, r12d
        jbe kfm2_LBB41_26
        cmp ecx, dword[rbp - 44]
        jae kfm2_LBB41_26
        mov dword[rbp - 72], ecx
        mov eax, r15d
        dec rax
        mov ebx, r15d
kfm2_LBB41_22:
        dec ebx
        cmp r12d, ebx
        jae kfm2_LBB41_23
        mov edi, eax
        mov cl, byte[r13 + rdi]
        and cl, -64
        dec rax
        cmp cl, -128
        je kfm2_LBB41_22
        jmp kfm2_LBB41_25
kfm2_LBB41_23:
        mov rdi, qword[rbp - 88]
        mov ebx, r12d
kfm2_LBB41_25:
        add rdi, r13
        call name_cells
        mov ecx, dword[rbp - 72]
        add ecx, eax
        cmp ecx, dword[rbp - 44]
        mov r9, qword[rbp - 80]
        jbe kfm2_LBB41_19
        jmp kfm2_LBB41_26
kfm2_LBB41_9:
        mov r12d, r14d
        mov r15d, r14d
kfm2_LBB41_26:
        mov r10, qword[rbp - 64]
        lea eax, [r10 + r14]
        mov ecx, r12d
        sub ecx, r15d
        add ecx, eax
        cmp ecx, 4096
        jb kfm2_LBB41_27
        mov esi, dword[rbp - 52]
        mov edi, dword[rbp - 48]
kfm2_LBB41_37:
        xor r12d, r12d
        cmp r15d, r14d
        jae kfm2_LBB41_28
        mov ecx, eax
        sub ecx, r15d
        cmp ecx, 4096
        jb kfm2_LBB41_28
kfm2_LBB41_39:
        inc r15d
        mov cl, byte[r13 + r15]
        and cl, -64
        cmp cl, -128
        je kfm2_LBB41_39
        jmp kfm2_LBB41_37
kfm2_LBB41_27:
        mov esi, dword[rbp - 52]
        mov edi, dword[rbp - 48]
kfm2_LBB41_28:
        mov ecx, r12d
        xor edx, edx
kfm2_LBB41_29:
        cmp rcx, rdx
        je kfm2_LBB41_30
        mov r8b, byte[r13 + rdx]
        mov byte[rbp + rdx - 4192], r8b
        inc rdx
        jmp kfm2_LBB41_29
kfm2_LBB41_30:
        mov ecx, r10d
        mov edx, r12d
kfm2_LBB41_31:
        sub rcx, 1
        jb kfm2_LBB41_32
        mov r8d, edx
        mov byte[rbp + r8 - 4192], 46
        inc edx
        jmp kfm2_LBB41_31
kfm2_LBB41_32:
        add r10d, r12d
        mov ecx, r15d
kfm2_LBB41_33:
        cmp rcx, r9
        jae kfm2_LBB41_34
        mov dl, byte[r13 + rcx]
        mov r8d, r10d
        mov byte[rbp + r8 - 4192], dl
        inc rcx
        inc r10d
        jmp kfm2_LBB41_33
kfm2_LBB41_34:
        add r12d, eax
        sub r12d, r15d
        mov byte[rbp + r12 - 4192], 0
        mov ecx, dword[rbp - 68]
kfm2_LBB41_35:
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
kfm2_LBB42_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rdi + r9], dl
        cmp rsi, 9
        mov rsi, rax
        ja kfm2_LBB42_1
        mov eax, ecx
        shr eax, 1
        lea edx, [rcx - 1]
        xor esi, esi
kfm2_LBB42_3:
        cmp rax, rsi
        je kfm2_LBB42_4
        mov r8b, byte[rdi + rsi]
        mov r9d, edx
        mov r10b, byte[rdi + r9]
        mov byte[rdi + rsi], r10b
        mov byte[rdi + r9], r8b
        inc rsi
        dec edx
        jmp kfm2_LBB42_3
kfm2_LBB42_4:
        mov eax, ecx
        mov byte[rdi + rax], 0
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
        ja kfm2_LBB43_3
        mov cl, byte[rdi + 1]
        and cl, -64
        cmp cl, -128
        jne kfm2_LBB43_3
        mov cl, byte[rdi + 2]
        and cl, -64
        xor eax, eax
        cmp cl, -128
        sete al
        inc eax
kfm2_LBB43_3:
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
kfm2_LBB44_1:
        cmp r10, 10
        je kfm2_LBB44_5
        mov rbx, qword[rsi + 8*r10]
        mov r11d, r9d
kfm2_LBB44_3:
        add r11d, 6
        cmp byte[rbx], 0
        lea rbx, [rbx + 1]
        jne kfm2_LBB44_3
        add r8d, r11d
        cmp r10, rax
        cmovge r11d, edx
        add ecx, r11d
        inc r10
        jmp kfm2_LBB44_1
kfm2_LBB44_5:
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
        je kfm2_LBB46_1
        lea rdx, [rax + rcx]
        mov eax, dword[rax + rcx + 4100]
        imul rax, rax, 24
        add rax, rdx
        add rax, 4144
        jmp kfm2_LBB46_3
kfm2_LBB46_1:
        xor eax, eax
kfm2_LBB46_3:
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
        jb kfm2_LBB47_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call ft_number
        mov rdi, rax
kfm2_LBB47_2:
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
kfm2_LBB48_2:
        mov r12b, byte[r15]
        mov r13d, edi
        test r12b, r12b
        je kfm2_LBB48_9
        test r14d, r14d
        je kfm2_LBB48_9
        mov qword[rbp - 48], rdi
        mov rdi, r15
        call name_cells
        mov rdi, qword[rbp - 48]
        sub r14d, eax
        jb kfm2_LBB48_9
        mov byte[rbx + r13], r12b
        lea ecx, [rdi + 1]
        xor eax, eax
kfm2_LBB48_6:
        cmp eax, 3
        je kfm2_LBB48_1
        mov r8b, byte[r15 + rax + 1]
        mov esi, r8d
        and sil, -64
        cmp sil, -128
        jne kfm2_LBB48_1
        lea rsi, [rcx + rax]
        mov esi, esi
        mov byte[rbx + rsi], r8b
        inc rax
        jmp kfm2_LBB48_6
kfm2_LBB48_1:
        add edi, eax
        inc edi
        add r15, rax
        inc r15
        jmp kfm2_LBB48_2
kfm2_LBB48_9:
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
        je kfm2_LBB49_2
        lea rax, [kfm2_L_str_81]
        ret
kfm2_LBB49_2:
        cmp dword[batch+4128], 0
        je kfm2_LBB49_4
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        add rax, rcx
        add rax, 16
        ret
kfm2_LBB49_4:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov rax, qword[batch+16]
        mov ecx, dword[batch+8]
        mov esi, dword[rax + 4*rcx]
        lea rbx, [rbp - 32]
        mov rdi, rbx
        call batch_entry
        mov rax, qword[rbx + 16]
        add rsp, 24
        pop rbx
        pop rbp
        ret
optical_drive:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp edi, 48
        jb kfm2_LBB50_2
        add edi, -48
        mov ebx, edi
        jmp kfm2_LBB50_5
kfm2_LBB50_2:
        push -1
        pop rbx
        cmp edi, 5
        ja kfm2_LBB50_5
        mov edx, edi
        push 12
        pop rdi
        mov esi, 843337046
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 5
        ja kfm2_LBB50_5
        mov ecx, dword[optical_drives]
        bt ecx, eax
        cmovb ebx, eax
kfm2_LBB50_5:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
name_dialog:
        push rbp
        mov rbp, rsp
        mov ecx, dword[dialog]
        cmp ecx, 10
        ja kfm2_LBB51_3
        mov eax, 1048
        bt eax, ecx
        jae kfm2_LBB51_3
        push 1
        pop rax
        jmp kfm2_LBB51_4
kfm2_LBB51_3:
        add ecx, -11
        xor eax, eax
        cmp ecx, 3
        setb al
kfm2_LBB51_4:
        pop rbp
        ret
batch_entry:
        push rbp
        mov rbp, rsp
        mov eax, dword[active]
        imul rcx, rax, 790576
        add rcx, qword[panes]
        mov rax, rdi
        mov edx, esi
        imul rdx, rdx, 24
        mov rsi, qword[rdx + rcx + 4144]
        mov qword[rdi], rsi
        mov esi, dword[rdx + rcx + 4152]
        mov dword[rdi + 8], esi
        movzx esi, byte[rdx + rcx + 4157]
        mov dword[rdi + 12], esi
        mov rcx, qword[rdx + rcx + 4160]
        mov qword[rdi + 16], rcx
        pop rbp
        ret
next_char:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov edx, edi
        lea rcx, [prompt]
        cmp byte[rdx + rcx], 0
        je kfm2_LBB53_2
kfm2_LBB53_1:
        inc eax
        mov dl, byte[rax + rcx]
        and dl, -64
        cmp dl, -128
        je kfm2_LBB53_1
kfm2_LBB53_2:
        pop rbp
        ret
close_stream:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp dword[batch+4156], 0
        je kfm2_LBB54_2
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
kfm2_LBB54_2:
        mov rsi, qword[batch+4168]
        test rsi, rsi
        je kfm2_LBB54_6
        test ebx, ebx
        je kfm2_LBB54_5
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, qword[batch+4168]
kfm2_LBB54_5:
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[batch+4168], 0
        and qword[batch+4144], 0
kfm2_LBB54_6:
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
kfm2_LBB55_1:
        mov eax, dword[info+12]
        test eax, eax
        je kfm2_LBB55_3
        dec eax
        mov dword[info+12], eax
        shl rax, 4
        lea rdi, [rax + rbx]
        add rdi, 24
        call close_info_frame
        jmp kfm2_LBB55_1
kfm2_LBB55_3:
        and dword[info], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
refresh_pane:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 4096], 0
        je kfm2_LBB56_2
        mov edx, dword[rdi + 4100]
        imul rax, rdx, 24
        mov rsi, qword[rdi + rax + 4160]
        pop rbp
        jmp reload_at
kfm2_LBB56_2:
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
kfm2_LBB57_1:
        cmp eax, ecx
        je kfm2_LBB57_7
        mov edx, eax
        imul rdx, rdx, 24
        mov rdx, qword[r14 + rdx + 4160]
        xor esi, esi
kfm2_LBB57_3:
        mov r8d, esi
        mov dil, byte[r8 + r15]
        mov r8b, byte[rdx + r8]
        test dil, dil
        je kfm2_LBB57_5
        inc esi
        cmp r8b, dil
        je kfm2_LBB57_3
kfm2_LBB57_5:
        cmp r8b, dil
        je kfm2_LBB57_6
        inc eax
        jmp kfm2_LBB57_1
kfm2_LBB57_6:
        mov ebx, eax
kfm2_LBB57_7:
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
        je kfm2_LBB59_1
kfm2_LBB59_4:
        mov dword[first_command], 5
kfm2_LBB59_5:
        push 1
        pop rax
kfm2_LBB59_6:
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
kfm2_LBB59_1:
        call current
        test rax, rax
        je kfm2_LBB59_4
        mov al, byte[rax + 12]
        and al, 2
        shr al, 1
        movzx eax, al
        lea ecx, [rax + 4*rax]
        mov dword[first_command], ecx
        test al, al
        jne kfm2_LBB59_5
        call jpeg_selected
        add eax, 9
        jmp kfm2_LBB59_6
key_kfm2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov eax, dword[dialog]
        mov ecx, eax
        and ecx, -2
        cmp ecx, 100
        jne kfm2_LBB60_3
        cmp eax, 100
        je kfm2_LBB60_5
        mov ecx, dword[parents]
        jmp kfm2_LBB60_6
kfm2_LBB60_3:
        test eax, eax
        je kfm2_LBB60_10
kfm2_LBB60_4:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp on_key
kfm2_LBB60_5:
        push 3
        pop rcx
kfm2_LBB60_6:
        and edi, 127
        cmp edi, 80
        je kfm2_LBB60_25
        cmp edi, 72
        je kfm2_LBB60_24
        cmp edi, 1
        jne kfm2_LBB60_26
        and dword[dialog], 0
        jmp kfm2_LBB60_51
kfm2_LBB60_10:
        mov rcx, qword[panes]
        mov eax, dword[active]
        imul r8, rax, 790576
        lea rbx, [rcx + r8]
        test dl, 3
        je kfm2_LBB60_29
        mov r14d, dword[rcx + r8 + 4100]
        mov eax, edi
        and eax, 127
        cmp eax, 81
        je kfm2_LBB60_57
        cmp eax, 71
        je kfm2_LBB60_60
        cmp eax, 72
        je kfm2_LBB60_58
        cmp eax, 73
        je kfm2_LBB60_54
        cmp eax, 79
        je kfm2_LBB60_56
        cmp eax, 80
        je kfm2_LBB60_55
        cmp eax, 28
        jne kfm2_LBB60_29
        lea r12, [rcx + r8]
        add r12, 4096
        lea r14, [rcx + r8]
        add r14, 4144
        xor r13d, r13d
        lea r15, [source_path]
kfm2_LBB60_19:
        mov eax, dword[r12]
        cmp r13, rax
        jae kfm2_LBB60_62
        mov al, byte[r14 + 12]
        and al, 5
        cmp al, 4
        jne kfm2_LBB60_23
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm2_LBB60_71
        mov rdi, r15
        call kfm_open
        test rax, rax
        js kfm2_LBB60_71
kfm2_LBB60_23:
        inc r13
        add r14, 24
        jmp kfm2_LBB60_19
kfm2_LBB60_24:
        mov eax, dword[choice]
        test eax, eax
        cmovne ecx, eax
        dec ecx
        mov dword[choice], ecx
        jmp kfm2_LBB60_51
kfm2_LBB60_25:
        mov eax, dword[choice]
        inc eax
        xor edx, edx
        div ecx
        mov dword[choice], edx
        jmp kfm2_LBB60_51
kfm2_LBB60_26:
        cmp edi, 57
        jne kfm2_LBB60_37
        cmp eax, 100
        jne kfm2_LBB60_37
        mov cl, byte[choice]
        push 1
        pop rax
        shl eax, cl
        xor dword[pending], eax
        jmp kfm2_LBB60_51
kfm2_LBB60_29:
        test dl, 4
        jne kfm2_LBB60_40
        cmp edi, 23
        jne kfm2_LBB60_42
        mov eax, edx
        and eax, 8
        je kfm2_LBB60_42
        call jpeg_selected
        test eax, eax
        je kfm2_LBB60_62
        call current
        mov rdi, rbx
        mov rsi, rax
        call item_path
        test eax, eax
        je kfm2_LBB60_100
        lea rdi, [kfm2_L_str_185]
kfm2_LBB60_35:
        lea rsi, [source_path]
kfm2_LBB60_36:
        call spawn_tool
        jmp kfm2_LBB60_62
kfm2_LBB60_37:
        cmp edi, 28
        jne kfm2_LBB60_51
        cmp eax, 100
        jne kfm2_LBB60_50
        call save_settings
        jmp kfm2_LBB60_51
kfm2_LBB60_40:
        mov eax, edi
        and eax, -2
        cmp eax, 2
        jne kfm2_LBB60_45
        add edi, -2
        mov dword[active], edi
        call choose_disk
        jmp kfm2_LBB60_62
kfm2_LBB60_42:
        test dl, 8
        jne kfm2_LBB60_4
        lea eax, [rdi - 59]
        cmp eax, 9
        ja kfm2_LBB60_73
        add edi, -58
        call function_key
        jmp kfm2_LBB60_62
kfm2_LBB60_45:
        lea eax, [rdi - 4]
        cmp eax, 7
        ja kfm2_LBB60_63
        add edi, -2
        mov rax, qword[volume_mask]
kfm2_LBB60_47:
        add edi, -1
        jae kfm2_LBB60_69
        test rax, rax
        je kfm2_LBB60_69
        lea rcx, [rax - 1]
        and rax, rcx
        jmp kfm2_LBB60_47
kfm2_LBB60_50:
        call choose_parent
kfm2_LBB60_51:
        mov ecx, dword[choice]
        mov esi, dword[first_parent]
        cmp ecx, esi
        mov eax, esi
        cmovb eax, ecx
        lea edx, [rax + 8]
        cmp ecx, esi
        jb kfm2_LBB60_53
        cmp ecx, edx
        jb kfm2_LBB60_62
kfm2_LBB60_53:
        lea esi, [rcx - 7]
        cmp ecx, edx
        cmovae eax, esi
        mov dword[first_parent], eax
        jmp kfm2_LBB60_62
kfm2_LBB60_54:
        mov eax, dword[client_height]
        add eax, -106
        cmp dword[large_icons], 0
        push 20
        pop rdx
        push 34
        pop rsi
        cmove esi, edx
        cdq
        idiv esi
        mov esi, eax
        neg esi
        jmp kfm2_LBB60_61
kfm2_LBB60_55:
        push 1
        jmp kfm2_LBB60_59
kfm2_LBB60_56:
        mov esi, 32768
        jmp kfm2_LBB60_61
kfm2_LBB60_57:
        mov eax, dword[client_height]
        add eax, -106
        cmp dword[large_icons], 0
        push 20
        pop rdx
        push 34
        pop rsi
        cmove esi, edx
        cdq
        idiv esi
        mov esi, eax
        jmp kfm2_LBB60_61
kfm2_LBB60_58:
        push -1
kfm2_LBB60_59:
        pop rsi
        jmp kfm2_LBB60_61
kfm2_LBB60_60:
        mov esi, -32768
kfm2_LBB60_61:
        lea r15, [rcx + r8]
        add r15, 4100
        mov rdi, rbx
        call move_selection
        mov edx, dword[r15]
        mov rdi, rbx
        mov esi, r14d
        call toggle_range
        and qword[last_click], 0
        and qword[status], 0
kfm2_LBB60_62:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB60_63:
        mov eax, edi
        and eax, 127
        cmp eax, 28
        jne kfm2_LBB60_75
        call current
        test rax, rax
        je kfm2_LBB60_62
        mov r14, rax
        mov al, byte[rax + 12]
        mov ecx, eax
        and cl, 3
        cmp cl, 1
        jne kfm2_LBB60_91
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm2_LBB60_100
        lea rdi, [source_path]
        jmp kfm2_LBB60_68
kfm2_LBB60_69:
        bsf rax, rax
        push 54
        pop rsi
        cmovne esi, eax
        cmp esi, 53
        ja kfm2_LBB60_62
        mov rdi, rbx
        call set_volume
        jmp kfm2_LBB60_62
kfm2_LBB60_71:
        lea rax, [kfm2_L_str_112]
        jmp kfm2_LBB60_72
kfm2_LBB60_73:
        cmp edi, 57
        jne kfm2_LBB60_77
        mov esi, dword[rcx + r8 + 4100]
        mov rdi, rbx
        call toggle_item
        jmp kfm2_LBB60_62
kfm2_LBB60_75:
        lea eax, [rdi - 59]
        cmp eax, 3
        ja kfm2_LBB60_83
        mov rdi, rbx
        mov esi, eax
        call sort_column
        jmp kfm2_LBB60_62
kfm2_LBB60_77:
        lea eax, [rsi - 33]
        cmp eax, 93
        ja kfm2_LBB60_4
        mov r9d, dword[rcx + r8 + 4096]
        test r9d, r9d
        je kfm2_LBB60_4
        add rcx, r8
        add rcx, 4100
        lea eax, [rsi - 65]
        lea edi, [rsi + 32]
        cmp eax, 26
        cmovae edi, esi
        push 1
        pop rsi
kfm2_LBB60_80:
        cmp esi, r9d
        ja kfm2_LBB60_62
        mov r8d, dword[rcx]
        lea eax, [rsi + r8]
        xor edx, edx
        div r9d
        imul rax, rdx, 24
        mov rax, qword[rax + rbx + 4160]
        movzx eax, byte[rax]
        lea r10d, [rax - 65]
        lea r11d, [rax + 32]
        cmp r10d, 26
        cmovae r11d, eax
        inc esi
        cmp r11d, edi
        jne kfm2_LBB60_80
        sub edx, r8d
        mov rdi, rbx
        mov esi, edx
        call move_selection
        jmp kfm2_LBB60_62
kfm2_LBB60_83:
        cmp edi, 20
        je kfm2_LBB60_98
        cmp edi, 22
        je kfm2_LBB60_103
        cmp edi, 49
        je kfm2_LBB60_102
        cmp edi, 31
        je kfm2_LBB60_98
        cmp edi, 33
        je kfm2_LBB60_101
        cmp edi, 34
        je kfm2_LBB60_99
        cmp edi, 25
        jne kfm2_LBB60_4
        xor edi, edi
        call selected_path
        jmp kfm2_LBB60_62
kfm2_LBB60_91:
        test al, 2
        jne kfm2_LBB60_62
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm2_LBB60_100
        test byte[r14 + 12], 1
        jne kfm2_LBB60_104
        lea rbx, [source_path]
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        cmp eax, 4095
        jae kfm2_LBB60_100
        inc eax
kfm2_LBB60_96:
        test rax, rax
        je kfm2_LBB60_110
        lea rcx, [rax - 1]
        mov edx, ecx
        mov dl, byte[rdx + rbx]
        mov byte[rax + rbx], dl
        mov rax, rcx
        jmp kfm2_LBB60_96
kfm2_LBB60_98:
        xor eax, eax
        cmp edi, 20
        sete al
        mov edi, eax
        call set_wallpaper
        jmp kfm2_LBB60_62
kfm2_LBB60_99:
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        cmp eax, 4090
        jbe kfm2_LBB60_105
kfm2_LBB60_100:
        lea rax, [kfm2_L_str_113]
kfm2_LBB60_72:
        mov qword[status], rax
        jmp kfm2_LBB60_62
kfm2_LBB60_101:
        mov rdi, rbx
        call search_directory
        jmp kfm2_LBB60_62
kfm2_LBB60_102:
        mov rdi, rbx
kfm2_LBB60_68:
        call new_window
        jmp kfm2_LBB60_62
kfm2_LBB60_103:
        mov rdi, rbx
        xor esi, esi
        call mark_items
        jmp kfm2_LBB60_62
kfm2_LBB60_104:
        lea rdi, [kfm2_L_str_177]
        jmp kfm2_LBB60_35
kfm2_LBB60_105:
        mov r15d, eax
        xor eax, eax
kfm2_LBB60_106:
        cmp r15, rax
        je kfm2_LBB60_111
        mov cl, byte[rbx + rax]
        cmp cl, 32
        jb kfm2_LBB60_109
        inc rax
        cmp cl, 34
        jne kfm2_LBB60_106
kfm2_LBB60_109:
        lea rax, [kfm2_L_str_114]
        jmp kfm2_LBB60_72
kfm2_LBB60_110:
        mov byte[source_path], 126
        lea rsi, [source_path]
        lea rdi, [kfm2_L_str_178]
        jmp kfm2_LBB60_36
kfm2_LBB60_111:
        lea r14, [source_path]
        lea rdx, [kfm2_L_str_115]
        mov rdi, r14
        mov esi, 4096
        call copy_text
        lea rdi, [source_path+4]
        mov esi, 4092
        mov rdx, rbx
        call copy_text
        mov word[r15 + r14 + 4], 34
        lea rdi, [kfm2_L_str_116]
        mov rsi, r14
        jmp kfm2_LBB60_36
jpeg_selected:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call current
        xor ebx, ebx
        test rax, rax
        je kfm2_LBB61_5
        test byte[rax + 12], 3
        je kfm2_LBB61_2
kfm2_LBB61_5:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
kfm2_LBB61_2:
        mov rdi, qword[rax + 16]
        call extension
        mov r14, rax
        lea rsi, [kfm2_L_str_109]
        mov rdi, rax
        call compare_text
        push 1
        pop rbx
        test eax, eax
        je kfm2_LBB61_5
        lea rsi, [kfm2_L_str_110]
        mov rdi, r14
        call compare_text
        test eax, eax
        je kfm2_LBB61_5
        lea rsi, [kfm2_L_str_111]
        mov rdi, r14
        call compare_text
        xor ebx, ebx
        test eax, eax
        sete bl
        jmp kfm2_LBB61_5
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
        jns kfm2_LBB62_2
        lea rax, [kfm2_L_str_117]
        mov qword[status], rax
kfm2_LBB62_2:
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
        mov r14d, edx
        mov r15d, esi
        cmp edi, 284
        push 28
        pop rbx
        cmovne ebx, edi
        mov eax, dword[dialog]
        test eax, -3
        sete cl
        mov edx, ebx
        and edx, -5
        cmp edx, 74
        je kfm2_LBB64_4
        lea edx, [rbx - 71]
        cmp edx, 12
        ja kfm2_LBB64_4
        test cl, cl
        je kfm2_LBB64_4
        mov ecx, ebx
        or ecx, 256
        cmp eax, 2
        cmovne ebx, ecx
        lea edx, [r15 - 48]
        cmp edx, 10
        cmovae ebx, ecx
kfm2_LBB64_4:
        test eax, eax
        je kfm2_LBB64_10
        call name_dialog
        test r14b, 4
        je kfm2_LBB64_30
        test eax, eax
        je kfm2_LBB64_30
        cmp ebx, 30
        jne kfm2_LBB64_21
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov dword[caret], eax
        and dword[anchor], 0
kfm2_LBB64_9:
        and qword[edit_error], 0
        jmp kfm2_LBB64_34
kfm2_LBB64_10:
        mov ecx, dword[active]
        imul r15, rcx, 790576
        add r15, qword[panes]
        and qword[status], 0
        test r14b, 3
        je kfm2_LBB64_16
        cmp ebx, 63
        jne kfm2_LBB64_16
        call current
        test rax, rax
        je kfm2_LBB64_34
        test byte[rax + 12], 2
        jne kfm2_LBB64_34
        mov rsi, qword[rax + 16]
        push 13
        jmp kfm2_LBB64_15
kfm2_LBB64_16:
        test r14b, 3
        je kfm2_LBB64_24
        cmp ebx, 64
        jne kfm2_LBB64_24
        call current
        test rax, rax
        je kfm2_LBB64_34
        test byte[rax + 12], 2
        jne kfm2_LBB64_34
        mov rsi, qword[rax + 16]
        push 10
kfm2_LBB64_15:
        pop rdi
        call begin_name
        jmp kfm2_LBB64_34
kfm2_LBB64_21:
        lea ecx, [rbx - 45]
        cmp ecx, 1
        ja kfm2_LBB64_27
        mov eax, dword[caret]
        mov r14d, dword[anchor]
        cmp eax, r14d
        jne kfm2_LBB64_39
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov r14d, eax
        xor r15d, r15d
        jmp kfm2_LBB64_40
kfm2_LBB64_24:
        lea edx, [rbx - 59]
        test r14b, 8
        je kfm2_LBB64_36
        cmp edx, 1
        ja kfm2_LBB64_36
        xor edi, edi
        cmp ebx, 60
        sete dil
        call choose_disk
        jmp kfm2_LBB64_34
kfm2_LBB64_27:
        cmp ebx, 47
        jne kfm2_LBB64_30
        lea rdi, [name_shortcut.edit_scratch]
        mov esi, 4096
        call text_clip_read
        test rax, rax
        jle kfm2_LBB64_47
        lea rdi, [name_shortcut.edit_scratch]
        push 1
        pop rdx
        mov esi, eax
        call replace_text
        jmp kfm2_LBB64_34
kfm2_LBB64_30:
        test r14b, 3
        je kfm2_LBB64_33
        test eax, eax
        je kfm2_LBB64_33
        push 1
        pop rsi
        mov edi, ebx
        call move_editor
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        jne kfm2_LBB64_35
kfm2_LBB64_33:
        mov edi, ebx
        mov esi, r15d
        call dialog_key
kfm2_LBB64_34:
        xor eax, eax
kfm2_LBB64_35:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB64_36:
        test r14b, 8
        je kfm2_LBB64_44
        cmp ebx, 28
        jne kfm2_LBB64_44
        call show_file_info
        jmp kfm2_LBB64_34
kfm2_LBB64_39:
        mov r15d, r14d
        cmovb r15d, eax
        cmova r14d, eax
kfm2_LBB64_40:
        mov esi, r14d
        sub esi, r15d
        jbe kfm2_LBB64_42
        mov eax, r15d
        lea rdi, [prompt]
        add rdi, rax
        call text_clip_push
        test rax, rax
        js kfm2_LBB64_48
kfm2_LBB64_42:
        cmp ebx, 45
        jne kfm2_LBB64_9
        mov dword[anchor], r15d
        mov dword[caret], r14d
        lea rdi, [kfm2_L_str_18]
        xor esi, esi
        xor edx, edx
        call replace_text
        jmp kfm2_LBB64_9
kfm2_LBB64_44:
        test r14b, 7
        je kfm2_LBB64_50
        cmp ebx, 17
        jne kfm2_LBB64_50
        shr r14d, 2
        and r14d, 1
        mov edi, r14d
        call set_wallpaper
        jmp kfm2_LBB64_34
kfm2_LBB64_47:
        lea rax, [kfm2_L_str_119]
        jmp kfm2_LBB64_49
kfm2_LBB64_48:
        lea rax, [kfm2_L_str_118]
kfm2_LBB64_49:
        mov qword[edit_error], rax
        jmp kfm2_LBB64_34
kfm2_LBB64_50:
        test r14b, 4
        je kfm2_LBB64_53
        lea esi, [rbx - 61]
        cmp esi, 3
        ja kfm2_LBB64_53
        mov rdi, r15
        call sort_pane
        jmp kfm2_LBB64_34
kfm2_LBB64_53:
        test r14b, 15
        je kfm2_LBB64_56
        xor eax, eax
        cmp edx, 10
        jb kfm2_LBB64_35
        lea edx, [rbx - 87]
        cmp edx, 2
        jb kfm2_LBB64_35
kfm2_LBB64_56:
        test r14b, 4
        je kfm2_LBB64_60
        lea eax, [rbx - 45]
        cmp eax, 1
        ja kfm2_LBB64_60
        xor esi, esi
        cmp ebx, 45
        setne sil
        add esi, 3
        mov rdi, r15
        call collect_file_list
        test rax, rax
        je kfm2_LBB64_79
kfm2_LBB64_59:
        mov qword[status], rax
        jmp kfm2_LBB64_34
kfm2_LBB64_60:
        test r14b, 4
        je kfm2_LBB64_76
        cmp ebx, 47
        jne kfm2_LBB64_76
        mov r14, qword[media_generation]
        call ft_allocate
        test eax, eax
        je kfm2_LBB64_90
        mov rdi, qword[transfer]
        lea rdx, [ft_seen]
        mov esi, 1048576
        call ft_read
        mov rbx, rax
        add rax, -1048577
        lea r15, [kfm2_L_str_165]
        cmp rax, -1048552
        jb kfm2_LBB64_91
        mov r13, qword[transfer]
        cmp dword[r13], 826690635
        jne kfm2_LBB64_91
        mov r12d, dword[r13 + 4]
        lea eax, [r12 - 3]
        cmp eax, 1
        ja kfm2_LBB64_91
        mov eax, dword[r13 + 16]
        mov dword[rbp - 48], eax
        test eax, eax
        je kfm2_LBB64_91
        cmp qword[r13 + 8], r14
        jne kfm2_LBB64_122
        mov dword[ft_used], ebx
        lea esi, [rbx - 24]
        lea rdi, [r13 + 24]
        mov qword[rbp - 56], rdi
        mov dword[rbp - 44], esi
        call ft_length
        lea r15, [kfm2_L_str_167]
        test eax, eax
        je kfm2_LBB64_91
        mov r14d, eax
        cmp eax, dword[rbp - 44]
        je kfm2_LBB64_91
        cmp r14d, 4095
        ja kfm2_LBB64_91
        mov rdi, qword[rbp - 56]
        mov esi, r14d
        call ft_directory
        test eax, eax
        je kfm2_LBB64_91
        and r14d, -8
        add r14, 32
        mov eax, dword[r13 + 20]
        cmp r14, rax
        jne kfm2_LBB64_91
        lea r15, [kfm2_L_str_168]
        sub ebx, eax
        jb kfm2_LBB64_91
        push 24
        pop rcx
        mov eax, ebx
        xor edx, edx
        div ecx
        cmp dword[rbp - 48], eax
        ja kfm2_LBB64_91
        cmp r12d, 3
        lea rax, [kfm2_L_str_169]
        lea rsi, [kfm2_L_str_170]
        cmove rsi, rax
        lea rdi, [ft_message]
        call ft_append
        mov esi, dword[r13 + 16]
        mov rdi, rax
        call ft_number
        cmp dword[r13 + 16], 1
        lea rcx, [kfm2_L_str_171]
        lea rsi, [kfm2_L_str_172]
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
        jmp kfm2_LBB64_34
kfm2_LBB64_76:
        test r14b, 4
        je kfm2_LBB64_82
        cmp ebx, 19
        jne kfm2_LBB64_82
        mov rdi, r15
        call refresh_pane
        jmp kfm2_LBB64_34
kfm2_LBB64_79:
        mov rdi, qword[transfer]
        cmp dword[rdi + 16], 0
        je kfm2_LBB64_92
        mov esi, dword[ft_used]
        call ft_push
        test rax, rax
        je kfm2_LBB64_103
        lea rax, [kfm2_L_str_161]
        jmp kfm2_LBB64_59
kfm2_LBB64_82:
        test r14b, 4
        je kfm2_LBB64_93
        cmp ebx, 78
        je kfm2_LBB64_86
        cmp ebx, 74
        je kfm2_LBB64_104
        cmp ebx, 30
        jne kfm2_LBB64_105
kfm2_LBB64_86:
        push 1
kfm2_LBB64_87:
        pop rsi
        mov rdi, r15
        jmp kfm2_LBB64_89
kfm2_LBB64_90:
        lea r15, [kfm2_L_str_164]
kfm2_LBB64_91:
        mov qword[status], r15
        jmp kfm2_LBB64_34
kfm2_LBB64_92:
        lea rax, [kfm2_L_str_160]
        jmp kfm2_LBB64_59
kfm2_LBB64_93:
        mov eax, ebx
        and eax, -257
kfm2_LBB64_94:
        cmp ebx, 14
        je kfm2_LBB64_121
        cmp ebx, 15
        je kfm2_LBB64_109
        cmp ebx, 327
        je kfm2_LBB64_120
        cmp ebx, 337
        je kfm2_LBB64_118
        cmp ebx, 329
        je kfm2_LBB64_107
        cmp ebx, 335
        je kfm2_LBB64_108
        cmp ebx, 336
        je kfm2_LBB64_114
        cmp ebx, 328
        jne kfm2_LBB64_110
        push -1
        jmp kfm2_LBB64_115
kfm2_LBB64_103:
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea rcx, [kfm2_L_str_162]
        lea rax, [kfm2_L_str_163]
        cmove rax, rcx
        jmp kfm2_LBB64_59
kfm2_LBB64_104:
        mov rdi, r15
        xor esi, esi
kfm2_LBB64_89:
        call mark_items
        jmp kfm2_LBB64_34
kfm2_LBB64_105:
        mov eax, ebx
        and eax, -257
        cmp eax, 55
        jne kfm2_LBB64_94
        push 2
        jmp kfm2_LBB64_87
kfm2_LBB64_107:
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
        jmp kfm2_LBB64_119
kfm2_LBB64_108:
        mov rdi, r15
        mov esi, 32768
        jmp kfm2_LBB64_117
kfm2_LBB64_109:
        xor ecx, 1
        mov dword[active], ecx
        jmp kfm2_LBB64_34
kfm2_LBB64_110:
        cmp eax, 82
        jne kfm2_LBB64_123
        call current
        test rax, rax
        je kfm2_LBB64_114
        mov cl, byte[rax + 12]
        test cl, 2
        jne kfm2_LBB64_114
        xor cl, 4
        mov byte[rax + 12], cl
kfm2_LBB64_114:
        push 1
kfm2_LBB64_115:
        pop rsi
        mov rdi, r15
        jmp kfm2_LBB64_117
kfm2_LBB64_118:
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
kfm2_LBB64_119:
        mov rdi, r15
        mov esi, eax
        jmp kfm2_LBB64_117
kfm2_LBB64_120:
        mov rdi, r15
        mov esi, -32768
kfm2_LBB64_117:
        call move_selection
        jmp kfm2_LBB64_34
kfm2_LBB64_121:
        mov rdi, r15
        call go_parent
        jmp kfm2_LBB64_34
kfm2_LBB64_122:
        lea r15, [kfm2_L_str_166]
        jmp kfm2_LBB64_91
kfm2_LBB64_123:
        cmp ebx, 28
        je kfm2_LBB64_127
        cmp ebx, 59
        je kfm2_LBB64_129
        cmp ebx, 62
        je kfm2_LBB64_130
        cmp ebx, 61
        jne kfm2_LBB64_131
kfm2_LBB64_127:
        xor edi, edi
        jmp kfm2_LBB64_128
kfm2_LBB64_129:
        mov dword[dialog], 1
        jmp kfm2_LBB64_34
kfm2_LBB64_130:
        push 1
        pop rdi
kfm2_LBB64_128:
        call open_item
        jmp kfm2_LBB64_34
kfm2_LBB64_131:
        cmp ebx, 63
        jne kfm2_LBB64_133
        push 5
        jmp kfm2_LBB64_143
kfm2_LBB64_133:
        cmp ebx, 64
        jne kfm2_LBB64_135
        push 6
        jmp kfm2_LBB64_143
kfm2_LBB64_135:
        push 1
        pop rax
        cmp ebx, 1
        je kfm2_LBB64_35
        cmp ebx, 339
        je kfm2_LBB64_142
        cmp ebx, 66
        je kfm2_LBB64_142
        cmp ebx, 67
        je kfm2_LBB64_145
        cmp ebx, 88
        je kfm2_LBB64_35
        cmp ebx, 65
        jne kfm2_LBB64_34
        push 3
        jmp kfm2_LBB64_143
kfm2_LBB64_142:
        push 7
kfm2_LBB64_143:
        pop rdi
        call begin_action
        jmp kfm2_LBB64_34
kfm2_LBB64_145:
        xor eax, eax
        test r14b, 15
        jne kfm2_LBB64_35
        push 4
        jmp kfm2_LBB64_143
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
new_window:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rdi, [kfm2_L_str_176]
        lea rsi, [kfm2_L_str_177]
        call installed_tool
        mov rdi, rax
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp spawn_tool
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
        je kfm2_LBB68_8
        mov cl, byte[rax + 12]
        test cl, 2
        jne kfm2_LBB68_8
        test ebx, ebx
        je kfm2_LBB68_4
        and cl, 1
        jne kfm2_LBB68_8
kfm2_LBB68_4:
        mov ecx, dword[active]
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        mov rsi, rax
        call item_path
        test eax, eax
        je kfm2_LBB68_5
        test ebx, ebx
        je kfm2_LBB68_7
        cmp ebx, 3
        lea rax, [kfm2_L_str_181]
        lea rdi, [kfm2_L_str_182]
        cmove rdi, rax
        lea rsi, [source_path]
        add rsp, 8
        pop rbx
        pop rbp
        jmp spawn_tool
kfm2_LBB68_5:
        lea rax, [kfm2_L_str_113]
        mov qword[status], rax
        jmp kfm2_LBB68_8
kfm2_LBB68_7:
        lea rbx, [source_path]
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        mov esi, eax
        mov rdi, rbx
        call text_clip_push
        test rax, rax
        lea rax, [kfm2_L_str_179]
        lea rcx, [kfm2_L_str_180]
        cmovs rcx, rax
        mov qword[status], rcx
kfm2_LBB68_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
mark_items:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 4096]
        imul rax, rax, 24
        xor ecx, ecx
kfm2_LBB69_1:
        cmp rax, rcx
        je kfm2_LBB69_5
        mov dl, byte[rdi + rcx + 4156]
        test dl, 2
        jne kfm2_LBB69_4
        xor r8d, r8d
        test dl, 4
        sete r8b
        cmp esi, 2
        cmovne r8d, esi
        shl r8b, 2
        and r8b, 4
        and dl, -7
        or dl, r8b
        mov byte[rdi + rcx + 4156], dl
kfm2_LBB69_4:
        add rcx, 24
        jmp kfm2_LBB69_1
kfm2_LBB69_5:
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
        je kfm2_LBB70_7
        test byte[rax + 12], 1
        jne kfm2_LBB70_7
        mov ecx, dword[active]
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        mov rsi, rax
        call item_path
        test eax, eax
        je kfm2_LBB70_3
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
        lea r14, [kfm2_L_str_184]
        cmp byte[rax + rbx], 0
        jne kfm2_LBB70_6
        lea rdx, [kfm2_L_str_183]
        lea rcx, [set_wallpaper.argument]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns kfm2_LBB70_7
        jmp kfm2_LBB70_6
kfm2_LBB70_3:
        lea r14, [kfm2_L_str_173]
kfm2_LBB70_6:
        mov qword[status], r14
kfm2_LBB70_7:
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
        jb kfm2_LBB71_10
        cmp edi, 10
        je kfm2_LBB71_20
        cmp edi, 2
        je kfm2_LBB71_14
        cmp edi, 5
        je kfm2_LBB71_18
        cmp edi, 6
        je kfm2_LBB71_17
        cmp edi, 7
        je kfm2_LBB71_11
        cmp edi, 8
        je kfm2_LBB71_13
        cmp edi, 9
        je kfm2_LBB71_12
        cmp edi, 1
        jne kfm2_LBB71_21
        pop rbp
        jmp show_file_info
kfm2_LBB71_10:
        pop rbp
        jmp selected_path
kfm2_LBB71_11:
        push 3
        jmp kfm2_LBB71_19
kfm2_LBB71_12:
        push 4
        jmp kfm2_LBB71_19
kfm2_LBB71_13:
        push 7
        jmp kfm2_LBB71_19
kfm2_LBB71_14:
        call current
        test rax, rax
        je kfm2_LBB71_21
        test byte[rax + 12], 2
        jne kfm2_LBB71_21
        mov rsi, qword[rax + 16]
        push 10
        pop rdi
        pop rbp
        jmp begin_name
kfm2_LBB71_17:
        push 6
        jmp kfm2_LBB71_19
kfm2_LBB71_18:
        push 5
kfm2_LBB71_19:
        pop rdi
        pop rbp
        jmp begin_action
kfm2_LBB71_20:
        and dword[choice], 0
        mov eax, dword[settings]
        mov dword[pending], eax
        mov dword[dialog], 100
kfm2_LBB71_21:
        pop rbp
        ret
toggle_item:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 4096], esi
        jbe kfm2_LBB72_3
        mov eax, esi
        imul rcx, rax, 24
        mov al, byte[rdi + rcx + 4156]
        test al, 2
        jne kfm2_LBB72_3
        add rcx, rdi
        add rcx, 4156
        xor al, 4
        mov byte[rcx], al
kfm2_LBB72_3:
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
        je kfm2_LBB73_13
        cmp edi, 331
        je kfm2_LBB73_5
        cmp edi, 333
        je kfm2_LBB73_9
        cmp edi, 335
        jne kfm2_LBB73_16
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        jmp kfm2_LBB73_13
kfm2_LBB73_5:
        mov edi, dword[caret]
        test ebx, ebx
        jne kfm2_LBB73_8
        mov eax, dword[anchor]
        cmp eax, edi
        jne kfm2_LBB73_7
kfm2_LBB73_8:
        call prev_char
        jmp kfm2_LBB73_13
kfm2_LBB73_9:
        mov edi, dword[caret]
        test ebx, ebx
        jne kfm2_LBB73_12
        mov eax, dword[anchor]
        cmp eax, edi
        jne kfm2_LBB73_11
kfm2_LBB73_12:
        call next_char
kfm2_LBB73_13:
        mov dword[caret], eax
        test ebx, ebx
        jne kfm2_LBB73_15
        mov dword[anchor], eax
kfm2_LBB73_15:
        and qword[edit_error], 0
        push 1
        pop rax
kfm2_LBB73_16:
        add rsp, 8
        pop rbx
        pop rbp
        ret
kfm2_LBB73_7:
        cmova eax, edi
        jmp kfm2_LBB73_13
kfm2_LBB73_11:
        cmovb eax, edi
        jmp kfm2_LBB73_13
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
        jne kfm2_LBB74_3
        cmp ebx, 1
        jne kfm2_LBB74_18
        lea rdi, [kfm2_L_str_123]
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp end_batch
kfm2_LBB74_3:
        cmp ebx, 1
        je kfm2_LBB74_15
        cmp r15d, 1
        je kfm2_LBB74_15
        mov r14d, esi
        cmp ebx, 28
        jne kfm2_LBB74_7
        cmp r15d, 8
        je kfm2_LBB74_16
kfm2_LBB74_7:
        cmp r15d, 8
        je kfm2_LBB74_18
        cmp r15d, 2
        jne kfm2_LBB74_19
        cmp ebx, 328
        je kfm2_LBB74_11
        cmp ebx, 336
        jne kfm2_LBB74_42
kfm2_LBB74_11:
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
kfm2_LBB74_12:
        dec edx
        je kfm2_LBB74_14
        add ecx, eax
        cmovs ecx, esi
        cmp ecx, 54
        cmovge ecx, edi
        mov dword[volume_choice], ecx
        bt r15, rcx
        jae kfm2_LBB74_12
kfm2_LBB74_14:
        call reveal_disk
        jmp kfm2_LBB74_43
kfm2_LBB74_15:
        cmp r15d, 8
        jne kfm2_LBB74_17
kfm2_LBB74_16:
        call stop_info
kfm2_LBB74_17:
        and dword[dialog], 0
kfm2_LBB74_18:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB74_19:
        call name_dialog
        cmp ebx, 28
        je kfm2_LBB74_27
        test eax, eax
        je kfm2_LBB74_27
        and qword[edit_error], 0
        mov edi, ebx
        xor esi, esi
        call move_editor
        test eax, eax
        jne kfm2_LBB74_18
        cmp ebx, 339
        je kfm2_LBB74_24
        cmp ebx, 14
        jne kfm2_LBB74_74
kfm2_LBB74_24:
        mov edi, dword[caret]
        cmp edi, dword[anchor]
        jne kfm2_LBB74_85
        cmp ebx, 14
        jne kfm2_LBB74_83
        call prev_char
        jmp kfm2_LBB74_84
kfm2_LBB74_27:
        cmp ebx, 28
        jne kfm2_LBB74_18
        lea ecx, [r15 - 14]
        cmp ecx, -4
        ja kfm2_LBB74_31
        test eax, eax
        je kfm2_LBB74_31
        lea rdi, [prompt]
        mov esi, 4096
        call ft_name
        test eax, eax
        je kfm2_LBB74_79
kfm2_LBB74_31:
        and dword[dialog], 0
        cmp r15d, 9
        je kfm2_LBB74_70
        cmp r15d, 10
        jne kfm2_LBB74_71
        mov r15, qword[panes]
        mov ebx, dword[active]
        call current
        test rax, rax
        je kfm2_LBB74_80
        mov r14, rax
        test byte[rax + 12], 2
        jne kfm2_LBB74_80
        imul r12, rbx, 790576
        lea rbx, [r15 + r12]
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm2_LBB74_80
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je kfm2_LBB74_80
        mov rdi, qword[r14 + 16]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je kfm2_LBB74_18
        mov rdi, r14
        call source_matches
        test eax, eax
        je kfm2_LBB74_103
        lea rdi, [dest_path]
        lea rsi, [rbp - 112]
        call ft_stat
        cmp rax, -3
        jne kfm2_LBB74_104
        mov rcx, qword[media_generation]
        lea rsi, [source_path]
        lea rdx, [dest_path]
        push 3
        pop rdi
        call kfm_mutate
        test rax, rax
        je kfm2_LBB74_107
        cmp rax, -4
        lea rax, [kfm2_L_str_125]
        lea r12, [kfm2_L_str_142]
        jmp kfm2_LBB74_105
kfm2_LBB74_42:
        mov r15, qword[disk_choices]
kfm2_LBB74_43:
        test r15, r15
        je kfm2_LBB74_51
        lea eax, [rbx - 327]
        ror eax, 1
        cmp eax, 5
        ja kfm2_LBB74_51
        push 51
        pop rcx
        bt ecx, eax
        jae kfm2_LBB74_51
        cmp ebx, 329
        je kfm2_LBB74_48
        cmp ebx, 327
        jne kfm2_LBB74_49
kfm2_LBB74_48:
        bsf rax, r15
        jmp kfm2_LBB74_50
kfm2_LBB74_49:
        bsr rax, r15
kfm2_LBB74_50:
        mov dword[volume_choice], eax
        call reveal_disk
kfm2_LBB74_51:
        add r14d, -48
        cmp r14d, 5
        ja kfm2_LBB74_54
        mov rax, qword[volume_mask]
        bt rax, r14
        jae kfm2_LBB74_54
        mov dword[volume_choice], r14d
        call reveal_disk
kfm2_LBB74_54:
        cmp ebx, 28
        jne kfm2_LBB74_64
        mov r14d, dword[volume_choice]
        bt r15, r14
        jae kfm2_LBB74_18
        cmp r14d, 48
        jb kfm2_LBB74_62
        mov edi, r14d
        call optical_drive
        mov r15d, eax
        call refresh_disk_choices
        xor r14d, r14d
        push 2
        pop r13
        lea r12, [kfm2_L_str_136]
kfm2_LBB74_58:
        cmp r14, 6
        je kfm2_LBB74_63
        mov rax, qword[volume_mask]
        bt rax, r14
        jae kfm2_LBB74_61
        mov edi, r14d
        call optical_drive
        cmp eax, r15d
        je kfm2_LBB74_62
kfm2_LBB74_61:
        inc r14
        jmp kfm2_LBB74_58
kfm2_LBB74_62:
        mov eax, dword[dialog_pane]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        mov esi, r14d
        call set_volume
        mov eax, dword[dialog_pane]
        mov dword[active], eax
        xor r12d, r12d
        xor r13d, r13d
kfm2_LBB74_63:
        mov qword[status], r12
        mov dword[dialog], r13d
kfm2_LBB74_64:
        cmp ebx, 339
        je kfm2_LBB74_67
        cmp ebx, 338
        jne kfm2_LBB74_18
        push 2
        jmp kfm2_LBB74_68
kfm2_LBB74_67:
        push 1
kfm2_LBB74_68:
        pop rdi
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp change_tray
kfm2_LBB74_70:
        push 9
        pop rdi
        jmp kfm2_LBB74_82
kfm2_LBB74_71:
        lea eax, [r15 - 3]
        cmp eax, 1
        ja kfm2_LBB74_81
        mov eax, dword[active]
        imul rbx, rax, 790576
        add rbx, qword[panes]
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je kfm2_LBB74_88
        xor eax, eax
        cmp r15d, 4
        sete al
        lea edi, [4*rax + 1]
        mov rcx, qword[media_generation]
        lea rsi, [dest_path]
        xor edx, edx
        call kfm_mutate
        jmp kfm2_LBB74_89
kfm2_LBB74_74:
        lea eax, [r14 - 32]
        cmp eax, 1114079
        ja kfm2_LBB74_18
        lea eax, [r14 - 57344]
        cmp eax, -2049
        ja kfm2_LBB74_18
        cmp r14d, 128
        jae kfm2_LBB74_86
        push 1
        jmp kfm2_LBB74_78
kfm2_LBB74_79:
        and dword[dialog], 0
kfm2_LBB74_80:
        lea rax, [kfm2_L_str_124]
        mov qword[status], rax
        jmp kfm2_LBB74_18
kfm2_LBB74_81:
        mov edi, r15d
kfm2_LBB74_82:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp launch_worker
kfm2_LBB74_83:
        call next_char
kfm2_LBB74_84:
        mov dword[anchor], eax
kfm2_LBB74_85:
        lea rdi, [kfm2_L_str_18]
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
kfm2_LBB74_86:
        cmp r14d, 2048
        jae kfm2_LBB74_93
        push 2
kfm2_LBB74_78:
        pop rax
        jmp kfm2_LBB74_94
kfm2_LBB74_88:
        push -1
        pop rax
kfm2_LBB74_89:
        cmp r15d, 4
        jne kfm2_LBB74_91
        test rax, rax
        lea rcx, [kfm2_L_str_127]
        lea rdx, [kfm2_L_str_126]
        cmove rdx, rcx
        cmp rax, -4
        lea rcx, [kfm2_L_str_125]
        cmovne rcx, rdx
        mov qword[status], rcx
        test rax, rax
        jne kfm2_LBB74_18
        jmp kfm2_LBB74_92
kfm2_LBB74_91:
        test rax, rax
        lea rax, [kfm2_L_str_129]
        lea rcx, [kfm2_L_str_128]
        cmove rcx, rax
        mov qword[status], rcx
kfm2_LBB74_92:
        mov rdi, rbx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp load_pane
kfm2_LBB74_93:
        cmp r14d, 65536
        push 4
        pop rax
        sbb eax, 0
kfm2_LBB74_94:
        mov esi, eax
        mov rax, rsi
kfm2_LBB74_95:
        cmp rax, 1
        jbe kfm2_LBB74_97
        mov ecx, r14d
        and cl, 63
        or cl, -128
        mov byte[rbp + rax - 113], cl
        dec rax
        shr r14d, 6
        jmp kfm2_LBB74_95
kfm2_LBB74_97:
        cmp rsi, 1
        je kfm2_LBB74_100
        cmp esi, 2
        jne kfm2_LBB74_101
        mov eax, 192
        jmp kfm2_LBB74_102
kfm2_LBB74_100:
        xor eax, eax
        jmp kfm2_LBB74_102
kfm2_LBB74_101:
        xor eax, eax
        cmp esi, 3
        setne al
        or eax, 14
        shl eax, 4
kfm2_LBB74_102:
        or eax, r14d
        lea rdi, [rbp - 112]
        mov byte[rdi], al
        xor edx, edx
        call replace_text
        jmp kfm2_LBB74_18
kfm2_LBB74_103:
        lea r12, [kfm2_L_str_140]
        jmp kfm2_LBB74_106
kfm2_LBB74_104:
        test rax, rax
        lea rax, [kfm2_L_str_125]
        lea r12, [kfm2_L_str_141]
kfm2_LBB74_105:
        cmove r12, rax
kfm2_LBB74_106:
        mov qword[status], r12
        jmp kfm2_LBB74_18
kfm2_LBB74_107:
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
        jne kfm2_LBB74_109
        mov rdi, r14
        call load_pane
kfm2_LBB74_109:
        lea r13, [r15 + r12]
        add r13, 4160
        mov r15d, dword[r13 - 64]
        xor r14d, r14d
        lea r12, [kfm2_L_str_143]
kfm2_LBB74_110:
        cmp r15, r14
        je kfm2_LBB74_106
        mov rdi, qword[r13]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je kfm2_LBB74_113
        inc r14
        add r13, 24
        jmp kfm2_LBB74_110
kfm2_LBB74_113:
        mov rdi, rbx
        mov esi, r14d
        call move_selection
        jmp kfm2_LBB74_106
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
        xor edx, edx
        cmp eax, 4096
        cmove eax, edx
        lea rcx, [prompt]
kfm2_LBB75_1:
        cmp rax, rdx
        je kfm2_LBB75_3
        mov sil, byte[r14 + rdx]
        mov byte[rdx + rcx], sil
        inc rdx
        jmp kfm2_LBB75_1
kfm2_LBB75_3:
        lea edx, [rbx - 14]
        xor esi, esi
        cmp edx, -3
        setb sil
        mov byte[rax + rcx], 0
        mov dword[caret], eax
        and dword[view_start], 0
        and dword[anchor], 0
        mov dword[single_component], esi
        and qword[edit_error], 0
        mov dword[dialog], ebx
        pop rbx
        pop r14
        pop rbp
        ret
sort_pane:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov dword[rdi + 4108], esi
        cmp dword[rdi + 4096], 0
        je kfm2_LBB76_5
        mov rbx, rdi
        mov eax, dword[rdi + 4100]
        imul rax, rax, 24
        mov r14, qword[rdi + rax + 4160]
        call arrange
        mov eax, dword[rbx + 4096]
        lea rdx, [rbx + 4160]
        xor ecx, ecx
kfm2_LBB76_2:
        cmp rax, rcx
        je kfm2_LBB76_5
        cmp qword[rdx], r14
        je kfm2_LBB76_6
        inc rcx
        add rdx, 24
        jmp kfm2_LBB76_2
kfm2_LBB76_5:
        pop rbx
        pop r14
        pop rbp
        ret
kfm2_LBB76_6:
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
        je kfm2_LBB77_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        xor r15d, r15d
kfm2_LBB77_2:
        mov ecx, r15d
        inc r15d
        cmp byte[rbx + rcx], 0
        jne kfm2_LBB77_2
        lea edx, [r15 - 1]
        cmp eax, edx
        cmovb edx, eax
kfm2_LBB77_4:
        cmp rcx, rax
        jbe kfm2_LBB77_5
        dec r15d
        cmp byte[rbx + rcx - 1], 47
        lea rcx, [rcx - 1]
        jne kfm2_LBB77_4
        jmp kfm2_LBB77_7
kfm2_LBB77_8:
        ret
kfm2_LBB77_5:
        mov r15d, edx
kfm2_LBB77_7:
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
        je kfm2_LBB78_12
        mov r15, rax
        mov eax, dword[active]
        imul r14, rax, 790576
        add r14, qword[panes]
        mov al, byte[r15 + 12]
        test ebx, ebx
        je kfm2_LBB78_3
        mov ecx, eax
        and cl, 1
        je kfm2_LBB78_3
kfm2_LBB78_12:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB78_3:
        test al, 2
        jne kfm2_LBB78_13
        mov rdi, r14
        mov rsi, r15
        call item_path
        test eax, eax
        je kfm2_LBB78_5
        test byte[r15 + 12], 1
        jne kfm2_LBB78_14
        test ebx, ebx
        je kfm2_LBB78_8
kfm2_LBB78_9:
        lea rdx, [kfm2_L_str_174]
        lea rcx, [source_path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns kfm2_LBB78_12
        lea rax, [kfm2_L_str_175]
        jmp kfm2_LBB78_11
kfm2_LBB78_13:
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp go_parent
kfm2_LBB78_5:
        lea rax, [kfm2_L_str_173]
kfm2_LBB78_11:
        mov qword[status], rax
        jmp kfm2_LBB78_12
kfm2_LBB78_14:
        lea rdx, [source_path]
        mov rdi, r14
        mov esi, 4096
        call copy_text
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp load_pane
kfm2_LBB78_8:
        lea rdi, [source_path]
        call kfm_open
        test rax, rax
        jns kfm2_LBB78_12
        jmp kfm2_LBB78_9
begin_action:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        lea eax, [rbx - 3]
        cmp eax, 1
        ja kfm2_LBB79_3
        lea rsi, [kfm2_L_str_18]
        mov edi, ebx
kfm2_LBB79_2:
        pop rbx
        pop r14
        pop rbp
        jmp begin_name
kfm2_LBB79_3:
        call current
        mov r14, rax
        mov eax, dword[active]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        call marked_count
        test eax, eax
        je kfm2_LBB79_5
        mov dword[dialog], ebx
kfm2_LBB79_10:
        pop rbx
        pop r14
        pop rbp
        ret
kfm2_LBB79_5:
        test r14, r14
        je kfm2_LBB79_10
        test byte[r14 + 12], 2
        jne kfm2_LBB79_10
        lea eax, [rbx - 5]
        cmp eax, 1
        ja kfm2_LBB79_9
        xor edi, edi
        cmp ebx, 5
        setne dil
        add edi, 11
        mov rsi, qword[r14 + 16]
        jmp kfm2_LBB79_2
kfm2_LBB79_9:
        mov dword[dialog], 7
        jmp kfm2_LBB79_10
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
        jbe kfm2_LBB80_1
        test r12d, r12d
        setne r11b
        mov r9d, dword[single_component]
        test r9d, r9d
        setne r10b
        and r10b, r11b
        xor r11d, r11d
        mov r12, 35184372090881
kfm2_LBB80_3:
        cmp rsi, r11
        je kfm2_LBB80_12
        movzx r13d, byte[rbx + r11]
        cmp r13d, 32
        jb kfm2_LBB80_9
        cmp r13b, 127
        je kfm2_LBB80_9
        test r10b, r10b
        je kfm2_LBB80_11
        add r13d, -47
        cmp r13d, 45
        ja kfm2_LBB80_11
        bt r12, r13
        jb kfm2_LBB80_9
kfm2_LBB80_11:
        inc r11
        jmp kfm2_LBB80_3
kfm2_LBB80_1:
        lea rax, [kfm2_L_str_120]
        jmp kfm2_LBB80_10
kfm2_LBB80_9:
        test r9d, r9d
        lea rcx, [kfm2_L_str_122]
        lea rax, [kfm2_L_str_121]
        cmove rax, rcx
        jmp kfm2_LBB80_10
kfm2_LBB80_12:
        lea r9d, [rdx + r15]
        cmp r9d, r8d
        jbe kfm2_LBB80_16
        lea r10d, [rax + 1]
        mov r11d, r8d
        add r15d, eax
        add r15d, edx
        sub r15d, r8d
kfm2_LBB80_14:
        cmp r10, r11
        jbe kfm2_LBB80_17
        mov al, byte[r10 + r14 - 1]
        dec r10
        mov r8d, r15d
        mov byte[r8 + r14], al
        dec r15d
        jmp kfm2_LBB80_14
kfm2_LBB80_16:
        jae kfm2_LBB80_17
        mov r10d, r9d
kfm2_LBB80_23:
        cmp r8d, eax
        ja kfm2_LBB80_17
        mov r11d, r8d
        mov r11b, byte[r11 + r14]
        mov r15d, r10d
        mov byte[r15 + r14], r11b
        inc r8d
        inc r10d
        jmp kfm2_LBB80_23
kfm2_LBB80_17:
        cmp rdi, rcx
        cmovb rcx, rdi
        xor eax, eax
kfm2_LBB80_18:
        cmp rsi, rax
        je kfm2_LBB80_19
        mov dil, byte[rbx + rax]
        lea r8d, [rcx + rax]
        mov byte[r8 + r14], dil
        inc rax
        jmp kfm2_LBB80_18
kfm2_LBB80_19:
        cmp dword[view_start], edx
        jbe kfm2_LBB80_21
        mov dword[view_start], edx
kfm2_LBB80_21:
        mov dword[anchor], r9d
        mov dword[caret], r9d
        xor eax, eax
kfm2_LBB80_10:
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
        je kfm2_LBB81_1
        mov eax, edi
        mov ecx, edi
        dec rcx
        lea rdx, [prompt]
kfm2_LBB81_3:
        test ecx, ecx
        je kfm2_LBB81_1
        mov esi, ecx
        mov sil, byte[rsi + rdx]
        and sil, -64
        dec rcx
        dec eax
        cmp sil, -128
        je kfm2_LBB81_3
        jmp kfm2_LBB81_5
kfm2_LBB81_1:
        xor eax, eax
kfm2_LBB81_5:
        pop rbp
        ret
end_batch:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        mov qword[batch+24], rdi
        and dword[batch+4160], 0
        push 1
        pop rdi
        call close_stream
        mov ebx, dword[batch+12]
        test ebx, ebx
        je kfm2_LBB82_2
        mov ebx, dword[batch+8]
kfm2_LBB82_2:
        test r14, r14
        lea rsi, [kfm2_L_str_130]
        cmovne rsi, r14
        lea r15, [batch_message]
        mov rdi, r15
        call ft_append
        lea rsi, [kfm2_L_str_62]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        lea rsi, [kfm2_L_str_63]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+4]
        mov rdi, rax
        call ft_number
        lea rsi, [kfm2_L_str_131]
        mov rdi, rax
        call ft_append
        and dword[dialog], 0
        mov qword[status], r15
        mov ecx, dword[batch+4128]
        test r14, r14
        jne kfm2_LBB82_8
        test ecx, ecx
        je kfm2_LBB82_8
        cmp dword[batch], 6
        jne kfm2_LBB82_5
        mov rdi, qword[ft_seen]
        call ft_pop_at
        cmp dword[batch], 6
        lea rax, [kfm2_L_str_132]
        lea rsi, [kfm2_L_str_133]
        cmove rsi, rax
        jmp kfm2_LBB82_7
kfm2_LBB82_8:
        mov eax, dword[batch+4152]
        test ecx, ecx
        je kfm2_LBB82_12
        test ebx, ebx
        jne kfm2_LBB82_12
        test eax, eax
        jne kfm2_LBB82_12
        mov qword[status], r14
        xor eax, eax
        jmp kfm2_LBB82_12
kfm2_LBB82_5:
        lea rsi, [kfm2_L_str_133]
kfm2_LBB82_7:
        lea rdi, [batch_message]
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        cmp ebx, 1
        lea rcx, [kfm2_L_str_134]
        lea rsi, [kfm2_L_str_135]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        mov eax, dword[batch+4152]
kfm2_LBB82_12:
        or ebx, eax
        je kfm2_LBB82_13
        mov rdi, qword[panes]
        call load_pane
        mov edi, 790576
        add rdi, qword[panes]
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp load_pane
kfm2_LBB82_13:
        add rsp, 8
        pop rbx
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
kfm2_LBB83_1:
        cmp rcx, rsi
        je kfm2_LBB83_2
        bt rdx, rsi
        adc eax, 0
        inc rsi
        jmp kfm2_LBB83_1
kfm2_LBB83_2:
        mov ecx, dword[volume_scroll]
        cmp eax, ecx
        jb kfm2_LBB83_5
        add ecx, 5
        cmp eax, ecx
        jb kfm2_LBB83_6
        add eax, -4
kfm2_LBB83_5:
        mov dword[volume_scroll], eax
kfm2_LBB83_6:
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
        js kfm2_LBB84_5
        mov edx, ebx
        mov ecx, eax
        push 13
        pop rdi
        push 75
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        je kfm2_LBB84_3
        lea rax, [kfm2_L_str_139]
        jmp kfm2_LBB84_4
kfm2_LBB84_3:
        call refresh_disk_choices
        mov dword[dialog], 2
        cmp ebx, 2
        lea rcx, [kfm2_L_str_137]
        lea rax, [kfm2_L_str_138]
        cmove rax, rcx
kfm2_LBB84_4:
        mov qword[status], rax
kfm2_LBB84_5:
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
        xor ecx, ecx
        test eax, eax
        je kfm2_LBB85_12
        cmp eax, r14d
        je kfm2_LBB85_12
        cmp byte[rbx], 46
        jne kfm2_LBB85_6
        cmp eax, 1
        je kfm2_LBB85_12
        cmp eax, 2
        jne kfm2_LBB85_6
        cmp byte[rbx + 1], 46
        je kfm2_LBB85_12
kfm2_LBB85_6:
        mov edx, eax
        xor esi, esi
        mov rdi, 35184372090881
        xor ecx, ecx
kfm2_LBB85_7:
        cmp rdx, rsi
        je kfm2_LBB85_8
        movzx r8d, byte[rbx + rsi]
        lea r9d, [r8 - 47]
        cmp r9d, 45
        ja kfm2_LBB85_11
        bt rdi, r9
        jb kfm2_LBB85_12
kfm2_LBB85_11:
        inc rsi
        cmp r8b, 31
        ja kfm2_LBB85_7
        jmp kfm2_LBB85_12
kfm2_LBB85_8:
        mov ecx, eax
kfm2_LBB85_12:
        mov eax, ecx
        pop rbx
        pop r14
        pop rbp
        ret
launch_worker:
        cmp qword[worker_pid], 0
        je kfm2_LBB86_3
        lea rax, [kfm2_L_str_144]
        mov qword[status], rax
        ret
kfm2_LBB86_3:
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
        jne kfm2_LBB86_5
        mov r13, qword[ft_seen]
        push 9
        pop r12
        mov r15, rbx
kfm2_LBB86_27:
        call ft_revision
        cmp r13, rax
        jne kfm2_LBB86_28
        mov dword[rbp - 44], r12d
        mov rsi, r13
        lea r13, [rbp - 80]
        mov rdi, r13
        mov qword[rbp - 56], rsi
        call decimal
        mov rax, qword[transfer]
        mov eax, dword[rax + 4]
        cmp eax, 5066582
        lea rcx, [kfm2_L_str_152]
        lea rdx, [kfm2_L_str_153]
        cmove rdx, rcx
        cmp eax, 3
        cmove rdx, rcx
        cmp r14d, 7
        lea rsi, [kfm2_L_str_151]
        cmovne rsi, rdx
        lea rdi, [dest_path]
        call ft_append
        mov rdi, rax
        mov rsi, r13
        call ft_append
        lea rsi, [kfm2_L_str_62]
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
        jle kfm2_LBB86_31
        lea rax, [kfm2_L_str_154]
        mov ecx, dword[rbp - 44]
        jmp kfm2_LBB86_33
kfm2_LBB86_5:
        lea eax, [r14 - 11]
        mov cl, 1
        mov edx, r14d
        cmp eax, 1
        ja kfm2_LBB86_12
        call current
        test rax, rax
        je kfm2_LBB86_38
        test byte[rax + 12], 2
        jne kfm2_LBB86_38
        mov rax, qword[rax + 16]
        xor ecx, ecx
        lea rdx, [prompt]
kfm2_LBB86_9:
        mov edi, ecx
        mov sil, byte[rdi + rdx]
        mov dil, byte[rax + rdi]
        test sil, sil
        je kfm2_LBB86_11
        inc ecx
        cmp sil, dil
        je kfm2_LBB86_9
kfm2_LBB86_11:
        cmp sil, dil
        sete cl
        xor edx, edx
        cmp r14d, 11
        setne dl
        add edx, 5
kfm2_LBB86_12:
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
        jne kfm2_LBB86_40
        mov dword[rbp - 44], r12d
        mov rax, qword[transfer]
        mov r12d, dword[rax + 16]
        test r12d, r12d
        je kfm2_LBB86_14
        cmp byte[rbp - 56], 0
        je kfm2_LBB86_16
kfm2_LBB86_22:
        cmp r14d, 7
        jne kfm2_LBB86_25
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
        je kfm2_LBB86_24
kfm2_LBB86_25:
        call ft_revision
        mov r13, rax
        mov rdi, qword[transfer]
        mov esi, dword[ft_used]
        call ft_push
        test rax, rax
        je kfm2_LBB86_26
        lea rax, [kfm2_L_str_149]
        jmp kfm2_LBB86_39
kfm2_LBB86_28:
        lea rax, [kfm2_L_str_150]
        jmp kfm2_LBB86_39
kfm2_LBB86_38:
        lea rax, [kfm2_L_str_145]
        jmp kfm2_LBB86_39
kfm2_LBB86_31:
        mov rdi, r12
        mov rsi, r15
        call ft_append
        lea rdx, [kfm2_L_str_2]
        lea rcx, [dest_path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        mov ecx, dword[rbp - 44]
        jle kfm2_LBB86_32
        mov qword[worker_pid], rax
        lea rax, [kfm2_L_str_156]
        mov qword[status], rax
        cmp r14d, 7
        je kfm2_LBB86_37
        cmp ecx, 6
        jne kfm2_LBB86_40
kfm2_LBB86_37:
        mov rdi, rbx
        xor esi, esi
        call mark_items
        jmp kfm2_LBB86_40
kfm2_LBB86_32:
        lea rax, [kfm2_L_str_155]
kfm2_LBB86_33:
        mov qword[status], rax
        cmp ecx, 9
        mov rdi, qword[rbp - 56]
        je kfm2_LBB86_40
        call ft_pop_at
        jmp kfm2_LBB86_40
kfm2_LBB86_14:
        lea rax, [kfm2_L_str_146]
        jmp kfm2_LBB86_39
kfm2_LBB86_16:
        mov qword[rbp - 56], rax
        lea rdi, [prompt]
        mov esi, 4096
        call ft_name
        cmp r12d, 1
        jne kfm2_LBB86_20
        test eax, eax
        je kfm2_LBB86_20
        lea rdi, [ft_target]
        lea rdx, [prompt]
        mov rsi, r13
        mov ecx, eax
        mov r12, rax
        call ft_join
        test eax, eax
        je kfm2_LBB86_20
        mov rdx, r12
        mov edi, dword[ft_used]
        mov eax, 1048576
        sub eax, edi
        cmp edx, eax
        jae kfm2_LBB86_20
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
        jmp kfm2_LBB86_22
kfm2_LBB86_20:
        lea rax, [kfm2_L_str_147]
        jmp kfm2_LBB86_39
kfm2_LBB86_26:
        inc r13
        mov r12d, dword[rbp - 44]
        jmp kfm2_LBB86_27
kfm2_LBB86_24:
        lea rax, [kfm2_L_str_148]
kfm2_LBB86_39:
        mov qword[status], rax
kfm2_LBB86_40:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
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
        jne kfm2_LBB88_4
        mov rcx, qword[rbp - 80]
        cmp rcx, qword[rbx]
        jne kfm2_LBB88_4
        movzx ecx, byte[rbx + 13]
        cmp qword[rbp - 72], rcx
        jne kfm2_LBB88_4
        mov ecx, dword[rbx + 8]
        xor eax, eax
        cmp ecx, dword[rbp - 64]
        sete al
kfm2_LBB88_4:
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
        mov rbx, rdi
        mov r14, qword[media_generation]
        mov esi, 4096
        call ft_length
        mov esi, eax
        lea ecx, [rsi - 4096]
        lea rax, [kfm2_L_str_157]
        cmp ecx, -4095
        jb kfm2_LBB89_13
        mov r13, rax
        mov rdi, rbx
        mov r12, rsi
        call ft_directory
        test eax, eax
        je kfm2_LBB89_2
        call ft_allocate
        test eax, eax
        mov rax, r13
        je kfm2_LBB89_13
        mov rax, qword[transfer]
        mov dword[rax], 826690635
        mov qword[rax + 8], r14
        mov dword[rax + 4], r15d
        and dword[rax + 16], 0
        mov r8, r12
        mov r12, rax
        mov eax, r8d
        and r8d, 4088
        lea ecx, [r8 + 8]
        add r8d, 32
        mov dword[ft_used], r8d
        mov dword[r12 + 20], r8d
        xor edx, edx
kfm2_LBB89_5:
        cmp rcx, rdx
        je kfm2_LBB89_10
        cmp rdx, rax
        jae kfm2_LBB89_7
        mov sil, byte[rbx + rdx]
        jmp kfm2_LBB89_9
kfm2_LBB89_7:
        xor esi, esi
kfm2_LBB89_9:
        mov byte[r12 + rdx + 24], sil
        inc rdx
        jmp kfm2_LBB89_5
kfm2_LBB89_10:
        mov rdi, rbx
        mov r14, r8
        call marked_count
        mov r9, r14
        lea rcx, [r12 + 24]
        mov qword[rbp - 80], rcx
        lea rcx, [r12 + 16]
        mov qword[rbp - 64], rcx
        xor r14d, r14d
        mov qword[rbp - 72], r12
        mov dword[rbp - 44], eax
kfm2_LBB89_11:
        mov ecx, dword[rbx + 4096]
        cmp r14, rcx
        jae kfm2_LBB89_12
        imul rdx, r14, 24
        mov cl, byte[rbx + rdx + 4156]
        test cl, 2
        jne kfm2_LBB89_30
        test eax, eax
        je kfm2_LBB89_17
        test cl, 4
        jne kfm2_LBB89_18
        jmp kfm2_LBB89_30
kfm2_LBB89_17:
        mov ecx, dword[rbx + 4100]
        cmp r14, rcx
        jne kfm2_LBB89_30
kfm2_LBB89_18:
        mov r12, r9
        lea rax, [rbx + rdx]
        add rax, 4144
        mov r13, qword[rax + 16]
        mov rcx, qword[rax]
        mov qword[rbp - 88], rcx
        mov ecx, dword[rax + 8]
        mov dword[rbp - 52], ecx
        movzx eax, byte[rax + 13]
        mov dword[rbp - 48], eax
        mov rdi, r13
        mov esi, 4096
        call ft_name
        test eax, eax
        je kfm2_LBB89_19
        mov r15d, eax
        lea rdi, [ft_source]
        mov rsi, qword[rbp - 80]
        mov rdx, r13
        mov ecx, eax
        call ft_join
        test eax, eax
        je kfm2_LBB89_19
        mov eax, r15d
        and eax, -8
        lea ecx, [rax + 24]
        mov edx, 1048576
        mov r9, r12
        sub edx, r9d
        cmp ecx, edx
        ja kfm2_LBB89_22
        add eax, 8
        mov edx, r9d
        mov r12, qword[rbp - 72]
        mov rsi, qword[rbp - 88]
        mov qword[r12 + rdx], rsi
        mov esi, dword[rbp - 52]
        mov dword[r12 + rdx + 8], esi
        mov esi, dword[rbp - 48]
        mov dword[r12 + rdx + 12], esi
        mov esi, r15d
        add rdx, qword[rbp - 64]
        xor edi, edi
kfm2_LBB89_24:
        cmp rax, rdi
        je kfm2_LBB89_29
        cmp rdi, rsi
        jae kfm2_LBB89_26
        mov r8b, byte[r13 + rdi]
        jmp kfm2_LBB89_28
kfm2_LBB89_26:
        xor r8d, r8d
kfm2_LBB89_28:
        mov byte[rdx + rdi], r8b
        inc rdi
        jmp kfm2_LBB89_24
kfm2_LBB89_29:
        add r9d, ecx
        mov dword[ft_used], r9d
        inc dword[r12 + 16]
        mov eax, dword[rbp - 44]
kfm2_LBB89_30:
        inc r14
        jmp kfm2_LBB89_11
kfm2_LBB89_2:
        mov rax, r13
        jmp kfm2_LBB89_13
kfm2_LBB89_12:
        xor eax, eax
        jmp kfm2_LBB89_13
kfm2_LBB89_19:
        lea rax, [kfm2_L_str_158]
        jmp kfm2_LBB89_13
kfm2_LBB89_22:
        lea rax, [kfm2_L_str_159]
kfm2_LBB89_13:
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
        lea edx, [rax - 4096]
        xor ecx, ecx
        cmp edx, -4095
        jb kfm2_LBB90_9
        mov ecx, eax
        xor edx, edx
kfm2_LBB90_2:
        cmp rcx, rdx
        je kfm2_LBB90_3
        mov sil, byte[r12 + rdx]
        mov byte[r15 + rdx], sil
        inc rdx
        jmp kfm2_LBB90_2
kfm2_LBB90_3:
        cmp byte[r15 + rcx - 1], 47
        je kfm2_LBB90_5
        inc eax
        mov byte[r15 + rcx], 47
kfm2_LBB90_5:
        lea edx, [rax + rbx]
        xor ecx, ecx
        cmp edx, 4095
        jbe kfm2_LBB90_6
kfm2_LBB90_9:
        mov eax, ecx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
kfm2_LBB90_6:
        inc ebx
        mov eax, eax
        xor edx, edx
        push 1
        pop rcx
kfm2_LBB90_7:
        cmp rbx, rdx
        je kfm2_LBB90_9
        mov sil, byte[r14 + rdx]
        lea edi, [rax + rdx]
        mov byte[r15 + rdi], sil
        inc rdx
        jmp kfm2_LBB90_7
ft_allocate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        cmp qword[transfer], 0
        jne kfm2_LBB91_4
        mov edi, 1048576
        call ft_workspace
        test rax, rax
        jle kfm2_LBB91_2
        mov qword[transfer], rax
        jmp kfm2_LBB91_4
kfm2_LBB91_2:
        xor ebx, ebx
kfm2_LBB91_4:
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
kfm2_LBB92_1:
        cmp r15d, ebx
        je kfm2_LBB92_4
        cmp ebx, dword[r14 + 4096]
        jae kfm2_LBB92_4
        mov rdi, r14
        mov esi, ebx
        call toggle_item
        inc ebx
        jmp kfm2_LBB92_1
kfm2_LBB92_4:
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
        jb kfm2_LBB94_2
        mov qword[batch+4184], rax
        push 1
        pop rcx
kfm2_LBB94_2:
        mov eax, ecx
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
        je kfm2_LBB95_2
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm2_LBB95_2:
        and qword[rbx], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
idle_reload:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        lea r14, [idle_reload.scratch]
        mov rdi, r14
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        mov eax, dword[rbx + 4116]
        mov dword[idle_reload.scratch+4116], eax
        mov rax, qword[rbx + 4108]
        mov qword[idle_reload.scratch+4108], rax
        mov rdi, r14
        call load_pane
        mov byte[idle_reload.scratch], 0
        mov eax, dword[idle_reload.scratch+4120]
        or eax, dword[idle_reload.scratch+4124]
        jne kfm2_LBB96_1
        mov r12d, dword[rbx + 4100]
        cmp dword[rbx + 4096], 0
        je kfm2_LBB96_10
        mov qword[rbp - 48], r12
        imul r15, r12, 24
        mov r13d, 4160
        add r15, rbx
        add r15, r13
        mov r12d, dword[idle_reload.scratch+4096]
        add r13, r14
        xor r14d, r14d
kfm2_LBB96_5:
        cmp r12, r14
        je kfm2_LBB96_6
        mov rdi, qword[r15]
        mov rsi, qword[r13]
        call exact_name
        test eax, eax
        jne kfm2_LBB96_9
        inc r14
        add r13, 24
        jmp kfm2_LBB96_5
kfm2_LBB96_1:
        lea rdi, [idle_reload.scratch]
        call release_names
        and dword[idle_reload.scratch+4096], 0
        call trim_names
        xor eax, eax
        jmp kfm2_LBB96_2
kfm2_LBB96_6:
        lea r14, [idle_reload.scratch]
        mov r12, qword[rbp - 48]
        jmp kfm2_LBB96_10
kfm2_LBB96_9:
        mov r12d, r14d
        lea r14, [idle_reload.scratch]
kfm2_LBB96_10:
        mov rdi, rbx
        call marked_count
        test eax, eax
        je kfm2_LBB96_17
        and dword[rbx + 4108], 0
        mov rdi, rbx
        call arrange
        mov r13d, dword[idle_reload.scratch+4096]
        lea r15, [idle_reload.scratch+4144]
kfm2_LBB96_12:
        sub r13, 1
        jb kfm2_LBB96_17
        mov rdi, rbx
        mov rsi, r15
        call idle_find
        test rax, rax
        je kfm2_LBB96_16
        test byte[rax + 12], 4
        je kfm2_LBB96_16
        or byte[r15 + 12], 4
kfm2_LBB96_16:
        add r15, 24
        jmp kfm2_LBB96_12
kfm2_LBB96_17:
        mov rdi, rbx
        call release_names
        mov ecx, dword[name_blocks]
        lea rax, [rbx + 4128]
        shl rcx, 3
        xor edx, edx
        lea rsi, [name_owner]
        lea rdi, [idle_reload.scratch+4128]
kfm2_LBB96_18:
        cmp rcx, rdx
        je kfm2_LBB96_19
        cmp qword[rdx + rsi], rdi
        jne kfm2_LBB96_26
        mov qword[rdx + rsi], rax
kfm2_LBB96_26:
        add rdx, 8
        jmp kfm2_LBB96_18
kfm2_LBB96_19:
        movups xmm0, dqword[idle_reload.scratch+4128]
        movups dqword[rax], xmm0
        and dword[idle_reload.scratch+4136], 0
        mov eax, dword[idle_reload.scratch+4096]
        mov dword[rbx + 4096], eax
        mov ecx, dword[idle_reload.scratch+4108]
        mov dword[rbx + 4108], ecx
        and qword[rbx + 4120], 0
        imul rax, rax, 24
        xor ecx, ecx
kfm2_LBB96_20:
        cmp rax, rcx
        je kfm2_LBB96_21
        mov rdx, qword[rcx + r14 + 4160]
        mov qword[rbx + rcx + 4160], rdx
        movups xmm0, dqword[rcx + r14 + 4144]
        movups dqword[rbx + rcx + 4144], xmm0
        add rcx, 24
        jmp kfm2_LBB96_20
kfm2_LBB96_21:
        and dword[idle_reload.scratch+4096], 0
        mov eax, dword[rbx + 4096]
        test eax, eax
        cmove r12d, eax
        mov dword[rbx + 4100], r12d
        mov rdi, rbx
        call pane_track
        cmp dword[rbx + 4104], edx
        jbe kfm2_LBB96_23
        mov dword[rbx + 4104], edx
kfm2_LBB96_23:
        mov rdi, rbx
        xor esi, esi
        call move_selection
        call trim_names
        and qword[last_click], 0
        push 1
        pop rax
kfm2_LBB96_2:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
kfm2_LBB97_1:
        cmp r14d, r12d
        jae kfm2_LBB97_2
        lea r13d, [r12 + r14]
        shr r13d, 1
        imul rdi, r13, 24
        add rdi, r15
        mov rax, qword[rbp - 48]
        mov edx, dword[rax + 4108]
        mov rsi, rbx
        call precedes
        test eax, eax
        je kfm2_LBB97_6
        inc r13d
        mov r14d, r13d
        jmp kfm2_LBB97_1
kfm2_LBB97_6:
        mov r12d, r13d
        jmp kfm2_LBB97_1
kfm2_LBB97_2:
        mov r13d, r14d
        imul rax, r13, 24
        mov rcx, qword[rbp - 48]
        lea r15, [rcx + rax]
        add r15, 4120
        dec r13
        mov r14, qword[rbp - 56]
kfm2_LBB97_3:
        inc r13
        cmp r13, r14
        jae kfm2_LBB97_4
        lea rsi, [r15 + 24]
        mov rax, qword[rbp - 48]
        mov edx, dword[rax + 4108]
        mov rdi, rbx
        call precedes
        test eax, eax
        jne kfm2_LBB97_4
        mov rdi, qword[rbx + 16]
        mov rsi, qword[r15 + 40]
        add r15, 24
        call exact_name
        test eax, eax
        je kfm2_LBB97_3
        jmp kfm2_LBB97_10
kfm2_LBB97_4:
        xor r15d, r15d
kfm2_LBB97_10:
        mov rax, r15
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm2_L_str:
        db 47,115,121,115,0
kfm2_L_str_1:
        db 47,83,89,83,47,70,73,76,69,32,77,65,78,65,71,69,82,83,47,69,79,76,73,84,69,0
kfm2_L_str_2:
        db 47,80,82,79,71,82,65,77,83,47,69,79,76,73,84,69,46,66,73,78,0
kfm2_L_str_3:
        db 73,110,118,97,108,105,100,32,115,101,97,114,99,104,32,112,97,116,104,46,0
kfm2_L_str_4:
        db 47,83,89,83,47,83,69,65,82,67,72,0
search_directory.prefix:
        db 45,45,114,111,111,116,32,0
kfm2_L_str_5:
        db 47,80,82,79,71,82,65,77,83,47,83,69,65,82,67,72,46,66,73,78,0
kfm2_L_str_6:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,97,112,112,108,105,99,97,116,105,111,110,46,0
        align 16
config_path:
        db 47,83,69,84,84,73,78,71,83,47,75,70,77,50,46,67,70,71,0
kfm2_L_str_7:
        db 48,58,47,0
kfm2_L_str_8:
        db 47,116,109,112,48,47,0
kfm2_L_str_9:
        db 47,118,100,48,47,49,47,0
kfm2_L_str_10:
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
kfm2_L_str_11:
        db 69,110,116,101,114,32,97,110,32,97,98,115,111,108,117,116,101,32,102,105,108,101,32,111,114,32,102,111,108,100,101,114,32,112,97,116,104,46,0
kfm2_L_str_12:
        db 80,97,116,104,32,110,111,116,32,102,111,117,110,100,46,0
kfm2_L_str_13:
        db 67,104,111,111,115,101,32,97,32,102,105,108,101,32,111,114,32,102,111,108,100,101,114,46,0
kfm2_L_str_14:
        db 73,116,101,109,32,110,111,116,32,102,111,117,110,100,46,0
kfm2_L_str_15:
        db 118,0
        align 4
reltable.draw_directory:
        dd kfm2_L_str_23-reltable.draw_directory
        dd kfm2_L_str_24-reltable.draw_directory
        dd kfm2_L_str_25-reltable.draw_directory
        dd kfm2_L_str_26-reltable.draw_directory
kfm2_L_str_16:
        db 94,0
kfm2_L_str_17:
        db 60,68,73,82,62,0
kfm2_L_str_18:
        db 1 dup 0
kfm2_L_str_19:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,100,105,114,101,99,116,111,114,121,46,0
kfm2_L_str_20:
        db 68,105,114,101,99,116,111,114,121,32,116,114,117,110,99,97,116,101,100,46,0
kfm2_L_str_21:
        db 105,116,101,109,115,0
kfm2_L_str_22:
        db 115,101,108,101,99,116,101,100,0
kfm2_L_str_23:
        db 78,97,109,101,0
kfm2_L_str_24:
        db 84,121,112,101,0
kfm2_L_str_25:
        db 83,105,122,101,0
kfm2_L_str_26:
        db 68,97,116,101,0
kfm2_L_str_27:
        db 98,75,77,71,84,80,69,0
        align 16
labels:
        dq kfm2_L_str_28
        dq kfm2_L_str_29
        dq kfm2_L_str_30
        dq kfm2_L_str_31
        dq kfm2_L_str_32
        dq kfm2_L_str_33
        dq kfm2_L_str_34
        dq kfm2_L_str_35
        dq kfm2_L_str_36
        dq kfm2_L_str_37
kfm2_L_str_28:
        db 73,110,102,111,0
kfm2_L_str_29:
        db 82,101,110,97,109,101,0
kfm2_L_str_30:
        db 72,69,88,32,86,105,101,119,0
kfm2_L_str_31:
        db 69,100,105,116,0
kfm2_L_str_32:
        db 67,111,112,121,0
kfm2_L_str_33:
        db 77,111,118,101,0
kfm2_L_str_34:
        db 70,111,108,100,101,114,0
kfm2_L_str_35:
        db 68,101,108,101,116,101,0
kfm2_L_str_36:
        db 70,105,108,101,0
kfm2_L_str_37:
        db 83,101,116,116,105,110,103,115,0
kfm2_L_str_38:
        db 75,111,108,105,98,114,105,32,70,105,108,101,32,77,97,110,97,103,101,114,32,50,46,51,52,32,32,32,32,83,101,116,116,105,110,103,115,0
kfm2_L_str_39:
        db 91,120,93,0
kfm2_L_str_40:
        db 91,32,93,0
        align 4
reltable.paint:
        dd kfm2_L_str_55-reltable.paint
        dd kfm2_L_str_56-reltable.paint
        dd kfm2_L_str_57-reltable.paint
kfm2_L_str_41:
        db 83,112,97,99,101,32,116,111,103,103,108,101,115,0
kfm2_L_str_42:
        db 83,97,118,101,32,32,40,69,110,116,101,114,41,0
kfm2_L_str_43:
        db 67,97,110,99,101,108,32,32,40,69,115,99,41,0
        align 16
menu_items:
        dq kfm2_L_str_45
        dd 28
        dd 0
        dq kfm2_L_str_46
        dd 28
        dd 4
        dq kfm2_L_str_47
        dd 25
        dd 4
        dq kfm2_L_str_48
        dd 46
        dd 4
        dq kfm2_L_str_49
        dd 45
        dd 4
        dq kfm2_L_str_50
        dd 47
        dd 4
        dq kfm2_L_str_51
        dd 60
        dd 0
        dq kfm2_L_str_52
        dd 339
        dd 0
        dq kfm2_L_str_53
        dd 59
        dd 0
        dq kfm2_L_str_54
        dd 23
        dd 8
kfm2_L_str_44:
        db 78,101,119,32,119,105,110,100,111,119,32,32,32,32,32,67,116,114,108,43,69,110,116,0
kfm2_L_str_45:
        db 79,112,101,110,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,110,116,101,114,0
kfm2_L_str_46:
        db 79,112,101,110,32,119,105,116,104,46,46,46,32,32,32,67,116,114,108,43,69,110,116,0
kfm2_L_str_47:
        db 67,111,112,121,32,112,97,116,104,32,32,32,32,32,32,32,32,67,116,114,108,43,80,0
kfm2_L_str_48:
        db 67,111,112,121,32,32,32,32,32,32,32,32,32,32,32,32,32,67,116,114,108,43,67,0
kfm2_L_str_49:
        db 67,117,116,32,32,32,32,32,32,32,32,32,32,32,32,32,32,67,116,114,108,43,88,0
kfm2_L_str_50:
        db 80,97,115,116,101,32,32,32,32,32,32,32,32,32,32,32,32,67,116,114,108,43,86,0
kfm2_L_str_51:
        db 82,101,110,97,109,101,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,70,50,0
kfm2_L_str_52:
        db 68,101,108,101,116,101,32,32,32,32,32,32,32,32,32,32,32,32,32,32,68,101,108,0
kfm2_L_str_53:
        db 80,114,111,112,101,114,116,105,101,115,32,32,32,32,32,32,32,32,32,32,32,70,49,0
kfm2_L_str_54:
        db 69,88,73,70,32,109,101,116,97,100,97,116,97,32,32,32,32,32,65,108,116,43,73,0
kfm2_L_str_55:
        db 76,97,114,103,101,32,105,99,111,110,115,0
kfm2_L_str_56:
        db 72,105,103,104,108,105,103,104,116,32,101,118,101,110,32,108,105,110,101,115,32,105,110,32,108,105,115,116,0
kfm2_L_str_57:
        db 66,111,108,100,32,102,105,108,101,32,110,97,109,101,115,0
kfm2_L_str_58:
        db 67,104,101,99,107,105,110,103,0
kfm2_L_str_59:
        db 67,111,112,121,105,110,103,0
kfm2_L_str_60:
        db 77,111,118,105,110,103,0
kfm2_L_str_61:
        db 68,101,108,101,116,105,110,103,0
kfm2_L_str_62:
        db 32,0
kfm2_L_str_63:
        db 32,111,102,32,0
kfm2_L_str_64:
        db 84,111,0
kfm2_L_str_65:
        db 87,97,105,116,105,110,103,32,102,111,114,32,97,110,111,116,104,101,114,32,100,105,115,107,32,111,112,101,114,97,116,105,111,110,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfm2_L_str_66:
        db 32,98,121,116,101,115,32,99,104,101,99,107,101,100,46,32,69,115,99,32,99,97,110,99,101,108,115,32,100,101,108,101,116,105,111,110,46,0
kfm2_L_str_67:
        db 32,98,121,116,101,115,32,115,116,97,103,101,100,46,32,69,115,99,32,99,97,110,99,101,108,115,32,116,104,105,115,32,102,111,108,100,101,114,46,0
kfm2_L_str_68:
        db 32,47,32,0
kfm2_L_str_69:
        db 32,98,121,116,101,115,46,32,69,115,99,32,99,97,110,99,101,108,115,32,116,104,105,115,32,109,111,118,101,46,0
kfm2_L_str_70:
        db 32,98,121,116,101,115,46,32,69,115,99,32,100,105,115,99,97,114,100,115,32,116,104,105,115,32,99,111,112,121,46,0
kfm2_L_str_71:
        db 69,115,99,32,115,116,111,112,115,32,97,102,116,101,114,32,116,104,101,32,99,117,114,114,101,110,116,32,105,116,101,109,46,0
kfm2_L_str_72:
        db 68,101,115,116,105,110,97,116,105,111,110,0
kfm2_L_str_73:
        db 69,110,116,101,114,32,99,111,110,102,105,114,109,115,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
        align 4
reltable.paint.208:
        dd kfm2_L_str_82-reltable.paint.208
        dd kfm2_L_str_83-reltable.paint.208
        dd kfm2_L_str_84-reltable.paint.208
        dd kfm2_L_str_85-reltable.paint.208
        dd kfm2_L_str_86-reltable.paint.208
        dd kfm2_L_str_87-reltable.paint.208
        dd kfm2_L_str_88-reltable.paint.208
        dd kfm2_L_str_89-reltable.paint.208
kfm2_L_str_74:
        db 82,105,103,104,116,32,118,111,108,117,109,101,0
kfm2_L_str_75:
        db 76,101,102,116,32,118,111,108,117,109,101,0
kfm2_L_str_76:
        db 79,112,116,105,99,97,108,32,100,114,105,118,101,32,48,0
kfm2_L_str_77:
        db 73,110,115,32,108,111,97,100,115,32,116,104,101,32,116,114,97,121,46,32,68,101,108,32,101,106,101,99,116,115,46,0
kfm2_L_str_78:
        db 67,111,112,121,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,63,0
kfm2_L_str_79:
        db 77,111,118,101,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,63,0
kfm2_L_str_80:
        db 68,101,108,101,116,101,32,116,104,101,32,115,101,108,101,99,116,101,100,32,101,110,116,114,105,101,115,63,0
kfm2_L_str_81:
        db 67,104,101,99,107,105,110,103,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,46,46,0
kfm2_L_str_82:
        db 84,97,98,32,115,101,108,101,99,116,115,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,46,32,69,110,116,101,114,32,111,112,101,110,115,32,116,104,101,32,99,117,114,114,101,110,116,32,105,116,101,109,46,0
kfm2_L_str_83:
        db 65,108,116,43,70,49,32,97,110,100,32,65,108,116,43,70,50,32,115,101,108,101,99,116,32,116,104,101,32,108,101,102,116,32,97,110,100,32,114,105,103,104,116,32,118,111,108,117,109,101,46,0
kfm2_L_str_84:
        db 67,116,114,108,43,70,51,32,116,104,114,111,117,103,104,32,67,116,114,108,43,70,54,32,115,111,114,116,32,98,121,32,110,97,109,101,44,32,116,121,112,101,44,32,115,105,122,101,32,97,110,100,32,100,97,116,101,46,0
kfm2_L_str_85:
        db 73,110,115,101,114,116,32,109,97,114,107,115,32,111,110,101,32,105,116,101,109,46,32,67,116,114,108,43,65,32,109,97,114,107,115,32,97,108,108,46,32,67,116,114,108,43,75,80,45,32,99,108,101,97,114,115,32,109,97,114,107,115,46,0
kfm2_L_str_86:
        db 70,53,32,99,111,112,105,101,115,44,32,70,54,32,109,111,118,101,115,46,32,85,115,101,32,102,111,108,100,101,114,47,110,97,109,101,32,111,114,32,102,111,108,100,101,114,47,32,116,111,32,107,101,101,112,32,116,104,101,32,110,97,109,101,46,0
kfm2_L_str_87:
        db 83,104,105,102,116,43,70,54,32,114,101,110,97,109,101,115,46,32,70,55,32,99,114,101,97,116,101,115,32,97,32,102,111,108,100,101,114,46,32,70,57,32,99,114,101,97,116,101,115,32,97,32,102,105,108,101,46,0
kfm2_L_str_88:
        db 65,108,116,43,69,110,116,101,114,32,115,104,111,119,115,32,116,111,116,97,108,115,46,32,83,104,105,102,116,43,87,32,116,105,108,101,115,44,32,67,116,114,108,43,87,32,115,116,114,101,116,99,104,101,115,32,119,97,108,108,112,97,112,101,114,46,0
kfm2_L_str_89:
        db 67,116,114,108,43,67,32,67,111,112,121,32,32,32,67,116,114,108,43,88,32,67,117,116,32,32,32,67,116,114,108,43,86,32,80,97,115,116,101,32,104,101,114,101,32,32,32,69,115,99,32,66,97,99,107,0
kfm2_L_str_90:
        db 70,105,108,101,32,105,110,102,111,114,109,97,116,105,111,110,0
kfm2_L_str_91:
        db 70,105,108,101,115,0
kfm2_L_str_92:
        db 70,111,108,100,101,114,115,0
kfm2_L_str_93:
        db 66,121,116,101,115,0
kfm2_L_str_94:
        db 67,111,117,110,116,105,110,103,46,46,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfm2_L_str_95:
        db 83,111,109,101,32,101,110,116,114,105,101,115,32,99,111,117,108,100,32,110,111,116,32,98,101,32,99,111,117,110,116,101,100,46,0
kfm2_L_str_98:
        db 67,111,112,121,32,117,110,100,101,114,32,97,32,110,101,119,32,110,97,109,101,32,105,110,32,116,104,105,115,32,102,111,108,100,101,114,0
kfm2_L_str_99:
        db 82,101,110,97,109,101,32,115,101,108,101,99,116,101,100,32,105,116,101,109,0
kfm2_L_str_100:
        db 67,114,101,97,116,101,32,102,105,108,101,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
kfm2_L_str_101:
        db 67,114,101,97,116,101,32,102,111,108,100,101,114,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
kfm2_L_str_102:
        db 82,101,108,97,116,105,118,101,32,116,111,0
kfm2_L_str_104:
        db 85,115,101,32,102,111,108,100,101,114,47,110,97,109,101,32,111,114,32,101,110,100,32,119,105,116,104,32,47,32,116,111,32,107,101,101,112,32,116,104,101,32,111,114,105,103,105,110,97,108,32,110,97,109,101,46,0
kfm2_L_str_105:
        db 67,116,114,108,43,67,47,88,32,99,111,112,105,101,115,32,111,114,32,99,117,116,115,32,116,104,101,32,110,97,109,101,46,32,67,116,114,108,43,86,32,112,97,115,116,101,115,32,116,101,120,116,46,0
kfm2_L_str_106:
        db 79,75,0
kfm2_L_str_107:
        db 67,97,110,99,101,108,0
kfm2_L_str_108:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,79,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
kfm2_L_str_109:
        db 106,112,103,0
kfm2_L_str_110:
        db 106,112,101,103,0
kfm2_L_str_111:
        db 106,112,101,0
kfm2_L_str_112:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,115,101,108,101,99,116,101,100,32,102,105,108,101,46,0
kfm2_L_str_113:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_114:
        db 80,97,116,104,32,99,97,110,110,111,116,32,98,101,32,112,97,115,115,101,100,32,116,111,32,116,104,101,32,115,104,101,108,108,46,0
kfm2_L_str_115:
        db 99,100,32,34,0
kfm2_L_str_116:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
kfm2_L_str_117:
        db 83,101,116,116,105,110,103,115,32,97,112,112,108,105,101,100,32,102,111,114,32,116,104,105,115,32,115,101,115,115,105,111,110,32,111,110,108,121,46,0
kfm2_L_str_118:
        db 67,111,117,108,100,32,110,111,116,32,99,111,112,121,32,116,104,101,32,116,101,120,116,46,0
kfm2_L_str_119:
        db 67,97,110,110,111,116,32,112,97,115,116,101,32,116,104,105,115,32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,97,115,32,116,101,120,116,46,0
kfm2_L_str_120:
        db 84,101,120,116,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_121:
        db 69,110,116,101,114,32,97,32,115,105,110,103,108,101,32,110,97,109,101,32,119,105,116,104,111,117,116,32,115,101,112,97,114,97,116,111,114,115,46,0
kfm2_L_str_122:
        db 79,110,108,121,32,115,105,110,103,108,101,45,108,105,110,101,32,116,101,120,116,32,105,115,32,97,108,108,111,119,101,100,46,0
kfm2_L_str_123:
        db 67,97,110,99,101,108,108,101,100,46,0
kfm2_L_str_124:
        db 73,110,118,97,108,105,100,32,110,97,109,101,46,0
kfm2_L_str_125:
        db 70,105,108,101,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
kfm2_L_str_126:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,105,108,101,46,0
kfm2_L_str_127:
        db 70,105,108,101,32,99,114,101,97,116,101,100,46,0
kfm2_L_str_128:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,111,108,100,101,114,46,0
kfm2_L_str_129:
        db 70,111,108,100,101,114,32,99,114,101,97,116,101,100,46,0
kfm2_L_str_130:
        db 68,111,110,101,46,0
kfm2_L_str_131:
        db 32,99,111,109,112,108,101,116,101,100,46,0
kfm2_L_str_132:
        db 77,111,118,101,100,32,0
kfm2_L_str_133:
        db 67,111,112,105,101,100,32,0
kfm2_L_str_134:
        db 32,105,116,101,109,46,0
kfm2_L_str_135:
        db 32,105,116,101,109,115,46,0
kfm2_L_str_136:
        db 78,111,32,114,101,97,100,97,98,108,101,32,100,105,115,99,32,105,110,32,116,104,105,115,32,100,114,105,118,101,46,0
kfm2_L_str_137:
        db 84,114,97,121,32,99,108,111,115,101,100,46,0
kfm2_L_str_138:
        db 68,105,115,99,32,101,106,101,99,116,101,100,46,0
kfm2_L_str_139:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,114,97,116,101,32,116,104,101,32,111,112,116,105,99,97,108,32,116,114,97,121,46,0
kfm2_L_str_140:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,82,101,102,114,101,115,104,32,116,104,101,32,100,105,114,101,99,116,111,114,121,46,0
kfm2_L_str_141:
        db 67,97,110,110,111,116,32,99,104,101,99,107,32,100,101,115,116,105,110,97,116,105,111,110,46,0
kfm2_L_str_142:
        db 67,111,117,108,100,32,110,111,116,32,114,101,110,97,109,101,32,116,104,101,32,105,116,101,109,46,0
kfm2_L_str_143:
        db 82,101,110,97,109,101,100,46,0
kfm2_L_str_144:
        db 65,110,111,116,104,101,114,32,102,105,108,101,32,111,112,101,114,97,116,105,111,110,32,105,115,32,114,117,110,110,105,110,103,46,0
kfm2_L_str_145:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,0
kfm2_L_str_146:
        db 83,101,108,101,99,116,32,97,32,102,105,108,101,32,111,114,32,102,111,108,100,101,114,46,0
kfm2_L_str_147:
        db 73,110,118,97,108,105,100,32,111,114,32,111,118,101,114,108,111,110,103,32,100,101,115,116,105,110,97,116,105,111,110,32,110,97,109,101,46,0
kfm2_L_str_148:
        db 83,111,117,114,99,101,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_149:
        db 67,97,110,110,111,116,32,112,117,98,108,105,115,104,32,115,101,108,101,99,116,105,111,110,46,0
kfm2_L_str_150:
        db 67,108,105,112,98,111,97,114,100,32,99,104,97,110,103,101,100,46,32,84,114,121,32,97,103,97,105,110,46,0
kfm2_L_str_151:
        db 45,100,64,0
kfm2_L_str_152:
        db 45,118,49,64,0
kfm2_L_str_153:
        db 45,118,48,64,0
kfm2_L_str_154:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,32,102,111,114,32,98,97,99,107,103,114,111,117,110,100,32,111,112,101,114,97,116,105,111,110,46,0
kfm2_L_str_155:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,102,105,108,101,32,111,112,101,114,97,116,105,111,110,46,0
kfm2_L_str_156:
        db 66,97,99,107,103,114,111,117,110,100,32,102,105,108,101,32,111,112,101,114,97,116,105,111,110,32,115,116,97,114,116,101,100,46,0
kfm2_L_str_157:
        db 67,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,99,108,105,112,98,111,97,114,100,32,108,105,115,116,46,0
kfm2_L_str_158:
        db 73,110,118,97,108,105,100,32,115,111,117,114,99,101,32,112,97,116,104,46,0
kfm2_L_str_159:
        db 70,105,108,101,32,108,105,115,116,32,116,111,111,32,108,97,114,103,101,46,32,83,101,108,101,99,116,32,102,101,119,101,114,32,101,110,116,114,105,101,115,46,0
kfm2_L_str_160:
        db 83,101,108,101,99,116,32,102,105,108,101,115,32,111,114,32,102,111,108,100,101,114,115,32,102,105,114,115,116,46,0
kfm2_L_str_161:
        db 67,97,110,110,111,116,32,112,117,116,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
kfm2_L_str_162:
        db 67,117,116,32,115,101,108,101,99,116,101,100,32,105,116,101,109,115,46,32,67,116,114,108,43,86,32,116,111,32,109,111,118,101,46,0
kfm2_L_str_163:
        db 67,111,112,105,101,100,32,102,105,108,101,32,108,105,115,116,46,32,67,116,114,108,43,86,32,116,111,32,112,97,115,116,101,46,0
kfm2_L_str_164:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,99,108,105,112,98,111,97,114,100,46,0
kfm2_L_str_165:
        db 78,111,32,117,115,97,98,108,101,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
kfm2_L_str_166:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
kfm2_L_str_167:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,111,108,100,101,114,46,0
kfm2_L_str_168:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,0
kfm2_L_str_169:
        db 77,111,118,101,32,0
kfm2_L_str_170:
        db 67,111,112,121,32,0
kfm2_L_str_171:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,104,101,114,101,63,0
kfm2_L_str_172:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,115,32,104,101,114,101,63,0
kfm2_L_str_173:
        db 70,105,108,101,32,112,97,116,104,32,105,115,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_174:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
kfm2_L_str_175:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,115,101,108,101,99,116,101,100,32,102,105,108,101,46,0
kfm2_L_str_176:
        db 47,83,89,83,47,70,73,76,69,32,77,65,78,65,71,69,82,83,47,75,70,77,50,0
kfm2_L_str_177:
        db 47,80,82,79,71,82,65,77,83,47,75,70,77,50,46,66,73,78,0
kfm2_L_str_178:
        db 47,80,82,79,71,82,65,77,83,47,70,73,76,69,83,46,66,73,78,0
kfm2_L_str_179:
        db 67,97,110,110,111,116,32,99,111,112,121,32,112,97,116,104,46,0
kfm2_L_str_180:
        db 80,97,116,104,32,99,111,112,105,101,100,46,0
kfm2_L_str_181:
        db 47,80,82,79,71,82,65,77,83,47,72,69,69,68,46,66,73,78,0
kfm2_L_str_182:
        db 47,80,82,79,71,82,65,77,83,47,67,69,68,73,84,46,66,73,78,0
kfm2_L_str_183:
        db 47,80,82,79,71,82,65,77,83,47,75,73,86,46,66,73,78,0
kfm2_L_str_184:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,105,109,97,103,101,32,102,111,114,32,119,97,108,108,112,97,112,101,114,46,0
kfm2_L_str_185:
        db 47,80,82,79,71,82,65,77,83,47,69,88,73,70,46,66,73,78,0
kfm2_L_str_186:
        db 67,108,105,112,98,111,97,114,100,32,99,104,97,110,103,101,100,46,32,80,97,115,116,101,32,97,103,97,105,110,46,0
kfm2_L_str_187:
        db 84,97,114,103,101,116,32,115,97,118,101,100,46,32,67,104,101,99,107,32,115,111,117,114,99,101,46,0
kfm2_L_str_188:
        db 70,111,108,100,101,114,32,114,101,109,111,118,101,100,46,32,67,104,101,99,107,32,100,105,115,107,32,115,112,97,99,101,46,0
kfm2_L_str_189:
        db 70,111,108,100,101,114,32,111,114,32,116,114,97,110,115,102,101,114,32,105,115,32,105,110,32,117,115,101,46,0
kfm2_L_str_190:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
kfm2_L_str_191:
        db 70,111,108,100,101,114,32,111,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
kfm2_L_str_192:
        db 79,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,46,0
kfm2_L_str_193:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,110,97,109,101,46,0
kfm2_L_str_194:
        db 73,110,118,97,108,105,100,32,102,105,108,101,32,112,97,116,104,46,0
kfm2_L_str_195:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
kfm2_L_str_196:
        db 67,97,110,110,111,116,32,109,111,118,101,32,97,32,114,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
kfm2_L_str_197:
        db 82,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
kfm2_L_str_198:
        db 84,97,114,103,101,116,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfm2_L_str_199:
        db 70,105,108,101,32,101,120,99,101,101,100,115,32,70,65,84,51,50,32,115,105,122,101,32,108,105,109,105,116,46,0
kfm2_L_str_200:
        db 67,97,110,110,111,116,32,111,112,101,110,32,115,111,117,114,99,101,46,0
kfm2_L_str_201:
        db 67,97,110,110,111,116,32,115,116,97,103,101,32,99,111,112,121,46,0
kfm2_L_str_202:
        db 83,111,117,114,99,101,32,114,101,97,100,32,102,97,105,108,101,100,46,0
kfm2_L_str_203:
        db 67,111,112,121,32,119,114,105,116,101,32,102,97,105,108,101,100,46,0
kfm2_L_str_204:
        db 83,111,117,114,99,101,32,108,101,110,103,116,104,32,99,104,97,110,103,101,100,46,0
kfm2_L_str_205:
        db 83,111,117,114,99,101,32,105,115,32,105,110,32,117,115,101,46,0
kfm2_L_str_206:
        db 67,97,110,110,111,116,32,99,111,109,109,105,116,32,109,111,118,101,46,0
kfm2_L_str_207:
        db 67,97,110,110,111,116,32,112,117,98,108,105,115,104,32,99,111,112,121,46,0
virtual at kfm_bss
        align 8
status:
        rb 8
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
        align 16
source_path:
        rb 4096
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
        align 16
dest_path:
        rb 4096
        align 4
active:
        rb 4
        align 8
info:
        rb 32792
        align 16
totals:
        rb 32
        align 16
info_path:
        rb 4096
        align 4
dialog:
        rb 4
        align 4
retry_resize:
        rb 1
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
name_shortcut.edit_scratch:
        rb 8192
        align 4
single_component:
        rb 4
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
        align 16
target_directory:
        rb 4096
        align 8
idle_refresh.last:
        rb 8
        align 8
idle_reload.scratch:
        rb 790576
assert $ <= 0x1007ef000
end virtual
