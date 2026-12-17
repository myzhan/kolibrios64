; Generated native x86-64 assembly.
kfm_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov r15, rdi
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
        js kfm_LBB0_322
        mov r14, rax
        mov rax, qword[client_prefix]
        add rax, r14
        mov qword[frame], rax
        mov dword[client_width], 800
        mov dword[client_height], 440
        xor ebx, ebx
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
        je kfm_LBB0_322
        mov qword[rbp - 64], r15
        mov qword[panes], r14
        or dword[scroll_pane], -1
        lea rdi, [kfm_L_str]
        lea r13, [read_icons.ini]
        mov edx, 8191
        mov rsi, r13
        call load_bounded
        test rax, rax
        cmovle rax, rbx
        mov byte[rax + r13], 0
        and dword[icon_count], 0
        mov cl, 1
        mov r15, 4294967809
kfm_LBB0_3:
        mov al, byte[r13]
        test al, al
        je kfm_LBB0_33
        mov r12, r13
        lea r14, [r13 + 1]
        mov r13, r14
kfm_LBB0_5:
        test al, al
        je kfm_LBB0_10
        movzx eax, al
        cmp eax, 10
        je kfm_LBB0_9
        cmp eax, 13
        je kfm_LBB0_9
        mov al, byte[r13]
        inc r13
        jmp kfm_LBB0_5
kfm_LBB0_9:
        mov byte[r13 - 1], 0
        jmp kfm_LBB0_11
kfm_LBB0_10:
        dec r13
kfm_LBB0_11:
        test cl, 1
        je kfm_LBB0_13
        mov rdi, r12
        lea rsi, [kfm_L_str_1]
        call compare_text
        test eax, eax
        setne cl
        jmp kfm_LBB0_3
kfm_LBB0_13:
        mov rdi, r12
        lea rsi, [kfm_L_str_2]
        call compare_text
        test eax, eax
        je kfm_LBB0_32
        lea rax, [r12 + 2]
        xor edx, edx
kfm_LBB0_15:
        movzx esi, byte[r12 + rdx]
        cmp rsi, 32
        ja kfm_LBB0_17
        bt r15, rsi
        jb kfm_LBB0_18
kfm_LBB0_17:
        inc rdx
        inc r14
        inc rax
        jmp kfm_LBB0_15
kfm_LBB0_18:
        xor ecx, ecx
        test rdx, rdx
        je kfm_LBB0_3
        test sil, sil
        je kfm_LBB0_3
        cmp ebx, 256
        je kfm_LBB0_3
        mov byte[r12 + rdx], 0
kfm_LBB0_22:
        movzx ecx, byte[r14]
        cmp ecx, 9
        je kfm_LBB0_24
        cmp ecx, 32
        jne kfm_LBB0_25
kfm_LBB0_24:
        inc r14
        inc rax
        jmp kfm_LBB0_22
kfm_LBB0_25:
        xor edx, edx
        xor esi, esi
kfm_LBB0_26:
        cmp cl, 48
        jl kfm_LBB0_30
        cmp cl, 57
        ja kfm_LBB0_30
        cmp esi, 3
        ja kfm_LBB0_30
        imul edi, edx, 10
        add cl, -48
        movzx edx, cl
        add edx, edi
        inc esi
        mov cl, byte[rax]
        inc rax
        jmp kfm_LBB0_26
kfm_LBB0_30:
        test cl, cl
        setne al
        cmp esi, 4
        setne sil
        or sil, al
        cmp edx, 18
        setae al
        xor ecx, ecx
        or al, sil
        jne kfm_LBB0_3
        mov eax, ebx
        shl rax, 4
        lea rcx, [icon_rules]
        mov qword[rax + rcx], r12
        inc ebx
        mov dword[rax + rcx + 8], edx
        xor ecx, ecx
        jmp kfm_LBB0_3
kfm_LBB0_32:
        mov dword[icon_count], ebx
kfm_LBB0_33:
        lea rdi, [media_generation]
        call read_volumes
        mov qword[volume_mask], rax
        xor ecx, ecx
        bsf r14, rax
        cmove r14d, ecx
        mov rdi, qword[panes]
        mov esi, r14d
        call set_volume
        mov edi, 790576
        add rdi, qword[panes]
        mov esi, r14d
        call set_volume
        mov rdx, qword[rbp - 64]
        mov al, byte[rdx]
        cmp al, 47
        jne kfm_LBB0_46
kfm_LBB0_34:
        mov r14, qword[panes]
        mov rdi, r14
        mov esi, 4096
        call copy_text
        mov ebx, eax
        mov dword[r14 + 4116], 1
        xor r15d, r15d
        mov r13, qword[volume_mask]
        lea r12, [rbp - 160]
kfm_LBB0_35:
        cmp r15, 54
        je kfm_LBB0_323
        bt r13, r15
        jae kfm_LBB0_40
        mov rdi, r12
        mov esi, r15d
        call volume_path
        mov ecx, eax
        xor edx, edx
kfm_LBB0_38:
        cmp rcx, rdx
        je kfm_LBB0_41
        mov sil, byte[r14 + rdx]
        cmp sil, byte[rbp + rdx - 160]
        lea rdx, [rdx + 1]
        je kfm_LBB0_38
kfm_LBB0_40:
        inc r15
        jmp kfm_LBB0_35
kfm_LBB0_41:
        mov dword[r14 + 4112], r15d
        mov dword[r14 + 4116], eax
kfm_LBB0_42:
        cmp ebx, eax
        jbe kfm_LBB0_45
        dec ebx
        cmp byte[r14 + rbx], 47
        jne kfm_LBB0_45
        mov byte[r14 + rbx], 0
        mov eax, dword[r14 + 4116]
        jmp kfm_LBB0_42
kfm_LBB0_45:
        mov rdi, r14
        call load_pane
        jmp kfm_LBB0_48
kfm_LBB0_46:
        add al, -48
        cmp al, 5
        ja kfm_LBB0_48
        cmp byte[rdx + 1], 58
        je kfm_LBB0_34
kfm_LBB0_48:
        push 1
        pop r13
kfm_LBB0_49:
        call paint
kfm_LBB0_50:
        mov eax, dword[dialog]
        cmp dword[info], 0
        mov dword[rbp - 64], eax
        je kfm_LBB0_52
        xor edx, edx
        jmp kfm_LBB0_55
kfm_LBB0_52:
        cmp eax, 14
        jne kfm_LBB0_54
        xor eax, eax
        cmp dword[batch+4160], 0
        setne al
        lea rdx, [rax + 4*rax]
        jmp kfm_LBB0_55
kfm_LBB0_54:
        cmp dword[scroll_pane], 0
        push 20
        pop rdx
        push 1
        pop rax
        cmovns rdx, rax
kfm_LBB0_55:
        movzx esi, byte[retry_resize]
        xor esi, 1
        shl esi, 12
        or rsi, 523
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm_LBB0_322
        mov r14, rax
        call update_media
        mov ebx, eax
        bt r14d, 12
        jb kfm_LBB0_58
        test byte[retry_resize], 1
        je kfm_LBB0_72
kfm_LBB0_58:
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
        jle kfm_LBB0_72
        mov r15, rax
        mov dword[rbp - 80], ebx
        movzx edx, r15w
        mov ebx, r15d
        shr ebx, 16
        mov rcx, qword[client_prefix]
        mov eax, dword[client_width]
        mov r13d, dword[client_height]
        imul r13, rax
        lea rsi, [4*r13]
        mov qword[rbp - 72], rdx
        lea eax, [4*rdx]
        mov r12, rbx
        imul r12, rax
        mov qword[rbp - 88], rcx
        add rcx, r12
        mov qword[rbp - 48], rsi
        cmp r12, rsi
        mov qword[rbp - 56], rcx
        jbe kfm_LBB0_61
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm_LBB0_71
kfm_LBB0_61:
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
        jne kfm_LBB0_69
        mov rax, qword[rbp - 72]
        mov dword[client_width], eax
        mov dword[client_height], ebx
        cmp r12, qword[rbp - 48]
        jae kfm_LBB0_64
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm_LBB0_64:
        mov r15, qword[panes]
        xor r12d, r12d
        push 1
        pop r13
kfm_LBB0_65:
        cmp r12, 1581152
        je kfm_LBB0_103
        lea rbx, [r15 + r12]
        mov rdi, rbx
        call pane_track
        cmp dword[r15 + r12 + 4104], edx
        jbe kfm_LBB0_68
        mov dword[rbx + 4104], edx
kfm_LBB0_68:
        mov rdi, rbx
        xor esi, esi
        call move_selection
        add r12, 790576
        jmp kfm_LBB0_65
kfm_LBB0_69:
        cmp r12, qword[rbp - 48]
        jbe kfm_LBB0_71
        mov rax, qword[rbp - 88]
        lea rdx, [rax + 4*r13]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm_LBB0_71:
        mov byte[retry_resize], 1
        push 1
        pop r13
        mov ebx, dword[rbp - 80]
kfm_LBB0_72:
        test ebx, ebx
        je kfm_LBB0_74
kfm_LBB0_73:
        or dword[scroll_pane], -1
        mov r12d, r13d
        jmp kfm_LBB0_75
kfm_LBB0_74:
        xor r12d, r12d
kfm_LBB0_75:
        call kfm_modifiers
        mov ecx, r13d
        test al, 3
        jne kfm_LBB0_78
        push 2
        pop rcx
        test al, 4
        jne kfm_LBB0_78
        shl eax, 28
        sar eax, 31
        and eax, 3
        mov ecx, eax
kfm_LBB0_78:
        cmp ecx, dword[modifier_row]
        je kfm_LBB0_80
        mov dword[modifier_row], ecx
        mov r12d, r13d
kfm_LBB0_80:
        test r14b, 1
        je kfm_LBB0_83
        call text_key_event
        mov rbx, rax
        mov r15, rax
        shr r15, 32
        setne al
        test r15b, r15b
        setns cl
        and cl, al
        cmp cl, 1
        jne kfm_LBB0_83
        and qword[last_click], 0
        or dword[scroll_pane], -1
        call kfm_modifiers
        mov edi, r15d
        mov esi, ebx
        mov edx, eax
        call on_key
        mov r12d, r13d
        test eax, eax
        jne kfm_LBB0_322
kfm_LBB0_83:
        test r14b, 2
        jne kfm_LBB0_85
        cmp dword[scroll_pane], 0
        js kfm_LBB0_122
kfm_LBB0_85:
        call nav_pointer
        mov r15, rax
        test r15d, r15d
        sets al
        bt r15, 32
        setae cl
        or cl, al
        cmp cl, 1
        jne kfm_LBB0_87
        or dword[scroll_pane], -1
kfm_LBB0_87:
        mov rax, r15
        shr rax, 32
        test r15d, r15d
        sets cl
        bt eax, 8
        setae al
        or al, cl
        je kfm_LBB0_93
        movsxd rax, dword[scroll_pane]
        test rax, rax
        js kfm_LBB0_122
        imul rbx, rax, 790576
        add rbx, qword[panes]
        sar r15d, 16
        sub r15d, dword[scroll_grab]
        add r15d, -70
        mov rdi, rbx
        call pane_track
        xor esi, esi
        test r15d, r15d
        jle kfm_LBB0_109
        mov rcx, rax
        shr rcx, 32
        je kfm_LBB0_109
        cmp r15d, ecx
        jge kfm_LBB0_108
        imul r15d, edx
        mov eax, ecx
        shr eax, 1
        add eax, r15d
        cdq
        idiv ecx
        mov esi, eax
        jmp kfm_LBB0_109
kfm_LBB0_93:
        or dword[scroll_pane], -1
        movzx r10d, r15w
        mov r8d, r15d
        shr r8d, 16
        mov ebx, dword[client_width]
        cmp r10d, ebx
        setge al
        mov ecx, dword[client_height]
        cmp r8d, ecx
        setge dl
        or dl, al
        mov r12d, r13d
        jne kfm_LBB0_122
        mov eax, dword[dialog]
        mov r12d, r13d
        cmp eax, 13
        ja kfm_LBB0_122
        mov edx, 15384
        bt edx, eax
        jae kfm_LBB0_110
        add ebx, -576
        mov eax, ebx
        cdq
        push -2
        pop rsi
        idiv esi
        mov edi, eax
        add ecx, -192
        mov eax, ecx
        cdq
        idiv esi
        mov ebx, eax
        lea r12d, [rdi + r10]
        add r12d, -16
        cmp r12d, 539
        ja kfm_LBB0_105
        lea eax, [rbx + r8]
        add eax, -44
        cmp eax, 21
        ja kfm_LBB0_105
        mov qword[rbp - 80], rdi
        mov qword[rbp - 56], r8
        mov qword[rbp - 48], r10
        shr r12d, 3
        mov r15d, dword[view_start]
kfm_LBB0_99:
        mov dword[caret], r15d
        test r12d, r12d
        je kfm_LBB0_104
        mov edi, r15d
        lea rax, [prompt]
        cmp byte[rdi + rax], 0
        je kfm_LBB0_104
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        sub r12d, eax
        jb kfm_LBB0_104
        mov edi, r15d
        call next_char
        mov r15d, eax
        jmp kfm_LBB0_99
kfm_LBB0_103:
        and qword[last_click], 0
        jmp kfm_LBB0_73
kfm_LBB0_104:
        mov dword[anchor], r15d
        mov r10, qword[rbp - 48]
        mov r8, qword[rbp - 56]
        mov rdi, qword[rbp - 80]
kfm_LBB0_105:
        add ebx, r8d
        add ebx, -134
        mov r12d, r13d
        cmp ebx, 23
        ja kfm_LBB0_122
        add edi, r10d
        lea eax, [rdi - 336]
        cmp eax, 97
        ja kfm_LBB0_118
kfm_LBB0_107:
        push 28
        pop rdi
        jmp kfm_LBB0_120
kfm_LBB0_108:
        mov esi, edx
kfm_LBB0_109:
        mov rdi, rbx
        call scroll_to
        or r12d, eax
        jmp kfm_LBB0_122
kfm_LBB0_110:
        test eax, eax
        je kfm_LBB0_170
        mov r12d, r13d
        cmp eax, 2
        jne kfm_LBB0_122
        add ebx, -576
        mov eax, ebx
        cdq
        push -2
        pop rdi
        idiv edi
        lea esi, [r10 + rax]
        add esi, -16
        add ecx, -192
        mov eax, ecx
        cdq
        idiv edi
        mov r12d, r13d
        cmp esi, 147
        ja kfm_LBB0_122
        add eax, r8d
        add eax, -41
        mov r12d, r13d
        cmp eax, 119
        ja kfm_LBB0_122
        movzx eax, al
        mov cl, 24
        div cl
        movzx ecx, al
        add ecx, dword[volume_scroll]
        mov rax, qword[disk_choices]
        neg ecx
kfm_LBB0_115:
        test ecx, ecx
        je kfm_LBB0_189
        test rax, rax
        je kfm_LBB0_189
        lea rdx, [rax - 1]
        and rax, rdx
        inc ecx
        jmp kfm_LBB0_115
kfm_LBB0_118:
        add edi, -446
        mov r12d, r13d
        cmp edi, 109
        ja kfm_LBB0_122
        mov edi, r13d
kfm_LBB0_120:
        xor esi, esi
        call dialog_key
kfm_LBB0_121:
        mov r12d, r13d
kfm_LBB0_122:
        push 2
        pop rax
        mov ebx, eax
        lea r15, [rbp - 160]
kfm_LBB0_123:
        sub ebx, 1
        jb kfm_LBB0_133
        cmp eax, 2
        mov ecx, 512
        push 8
        pop rdx
        cmove ecx, edx
        test ecx, r14d
        je kfm_LBB0_132
        mov rdi, r15
        cmp eax, 2
        jne kfm_LBB0_127
        call kfm_scroll
        jmp kfm_LBB0_128
kfm_LBB0_127:
        call kfm_hscroll
kfm_LBB0_128:
        mov esi, eax
        cmp dword[dialog], 0
        jne kfm_LBB0_132
        mov r8d, dword[rbp - 160]
        movzx ecx, r8w
        mov edi, dword[client_width]
        cmp ecx, edi
        setge al
        cmp r8d, 4587520
        setb dl
        or dl, al
        jne kfm_LBB0_132
        shr r8d, 16
        mov r9d, dword[client_height]
        lea eax, [r9 - 120]
        cdq
        push 10
        pop r10
        idiv r10d
        neg edx
        lea eax, [r9 + rdx]
        add eax, -50
        cmp r8d, eax
        jge kfm_LBB0_132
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
kfm_LBB0_132:
        mov eax, ebx
        jmp kfm_LBB0_123
kfm_LBB0_133:
        cmp dword[rbp - 64], 14
        jne kfm_LBB0_305
        cmp dword[dialog], 14
        jne kfm_LBB0_305
        cmp dword[batch+4128], 0
        je kfm_LBB0_154
        call ft_revision
        cmp rax, qword[ft_seen]
        jne kfm_LBB0_163
        mov rax, qword[batch+4176]
        cmp rax, qword[media_generation]
        jne kfm_LBB0_164
        cmp qword[batch+4168], 0
        jne kfm_LBB0_231
        cmp dword[batch+4156], 0
        jne kfm_LBB0_231
        mov ebx, dword[batch+4136]
        mov dword[batch+4140], ebx
        mov r13d, dword[ft_used]
        mov esi, r13d
        sub esi, ebx
        setb al
        cmp esi, 17
        setb cl
        or cl, al
        lea r14, [kfm_L_str_118]
        jne kfm_LBB0_226
        mov eax, dword[active]
        imul rax, rax, 790576
        add rax, qword[panes]
        mov qword[rbp - 56], rax
        mov rax, qword[transfer]
        mov qword[rbp - 48], rax
        lea rdi, [rax + rbx]
        add rdi, 16
        add esi, -16
        mov qword[rbp - 64], rdi
        call ft_name
        mov r15d, eax
        lea eax, [r15 - 4096]
        lea r14, [kfm_L_str_132]
        cmp eax, -4095
        jb kfm_LBB0_226
        mov eax, r15d
        and eax, 4088
        add eax, ebx
        add eax, 24
        lea r14, [kfm_L_str_133]
        cmp eax, r13d
        ja kfm_LBB0_226
        mov r13d, eax
        mov rax, qword[rbp - 48]
        lea rsi, [rax + 24]
        lea rdi, [ft_source]
        mov rdx, qword[rbp - 64]
        mov ecx, r15d
        call ft_join
        lea r14, [kfm_L_str_133]
        test eax, eax
        je kfm_LBB0_226
        lea rdi, [ft_target]
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rbp - 64]
        mov ecx, r15d
        call ft_join
        lea r14, [kfm_L_str_133]
        test eax, eax
        je kfm_LBB0_226
        lea rdi, [ft_source]
        lea r15, [rbp - 160]
        mov rsi, r15
        call ft_stat
        lea r14, [kfm_L_str_134]
        test rax, rax
        jne kfm_LBB0_226
        mov rcx, qword[rbp - 48]
        add rcx, rbx
        mov rax, qword[rbp - 160]
        lea r14, [kfm_L_str_134]
        cmp rax, qword[rcx]
        jne kfm_LBB0_226
        mov rdx, rcx
        mov rax, qword[rbp - 152]
        mov ecx, dword[rcx + 12]
        lea r14, [kfm_L_str_134]
        cmp rax, rcx
        jne kfm_LBB0_226
        mov ecx, dword[rdx + 8]
        lea r14, [kfm_L_str_134]
        cmp ecx, dword[rbp - 144]
        jne kfm_LBB0_226
        test al, 1
        je kfm_LBB0_151
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea r14, [kfm_L_str_135]
        je kfm_LBB0_226
kfm_LBB0_151:
        lea rdi, [ft_target]
        mov rsi, r15
        call ft_stat
        cmp rax, -3
        je kfm_LBB0_222
        lea r14, [kfm_L_str_136]
        test rax, rax
        je kfm_LBB0_226
        lea r14, [kfm_L_str_101]
        jmp kfm_LBB0_226
kfm_LBB0_154:
        mov rax, qword[batch+16]
        mov ecx, dword[batch+8]
        mov eax, dword[rax + 4*rcx]
        mov ecx, dword[active]
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        imul rax, rax, 24
        mov rsi, qword[rax + rdi + 4144]
        mov ecx, dword[rax + rdi + 4152]
        mov dword[rbp - 64], ecx
        movzx ebx, byte[rax + rdi + 4157]
        cmp qword[batch+4168], 0
        jne kfm_LBB0_232
        cmp dword[batch+4156], 0
        jne kfm_LBB0_232
        mov r15, rsi
        mov qword[rbp - 48], rbx
        lea rbx, [rax + rdi]
        add rbx, 4144
        mov rsi, rbx
        call item_path
        test eax, eax
        je kfm_LBB0_165
        mov rdi, rbx
        call source_matches
        test eax, eax
        je kfm_LBB0_166
        mov eax, dword[batch]
        cmp eax, 5
        jne kfm_LBB0_167
kfm_LBB0_159:
        cmp byte[batch+32], 0
        lea rdx, [batch+32]
        lea r14, [rbp - 160]
        jne kfm_LBB0_161
        mov rdx, qword[rbx + 16]
kfm_LBB0_161:
        xor eax, eax
        cmp dword[copy_here], 0
        sete al
        xor eax, dword[active]
        imul rsi, rax, 790576
        add rsi, qword[panes]
        lea rbx, [dest_path]
        mov rdi, rbx
        call child_path
        test eax, eax
        je kfm_LBB0_180
        mov rdi, rbx
        mov rsi, r14
        call ft_stat
        cmp rax, -3
        lea r14, [kfm_L_str_101]
        mov ecx, 0
        cmove r14, rcx
        test rax, rax
        lea rax, [kfm_L_str_129]
        cmove r14, rax
        jmp kfm_LBB0_181
kfm_LBB0_163:
        xor ebx, ebx
        mov dword[rbp - 64], 0
        xor esi, esi
        lea r14, [kfm_L_str_125]
        jmp kfm_LBB0_233
kfm_LBB0_164:
        xor ebx, ebx
        mov dword[rbp - 64], 0
        xor esi, esi
        lea r14, [kfm_L_str_116]
        jmp kfm_LBB0_233
kfm_LBB0_165:
        lea r14, [kfm_L_str_137]
        jmp kfm_LBB0_181
kfm_LBB0_166:
        lea r14, [kfm_L_str_100]
        jmp kfm_LBB0_181
kfm_LBB0_167:
        mov rsi, r15
        test byte[rbx + 13], 1
        jne kfm_LBB0_178
        cmp eax, 7
        jne kfm_LBB0_159
        xor r14d, r14d
        jmp kfm_LBB0_179
kfm_LBB0_170:
        cmp r15d, 4587520
        jb kfm_LBB0_172
        lea eax, [rcx - 120]
        cdq
        push 10
        pop rsi
        idiv esi
        neg edx
        lea eax, [rcx + rdx]
        add eax, -50
        cmp r8d, eax
        jl kfm_LBB0_173
kfm_LBB0_172:
        and qword[last_click], 0
kfm_LBB0_173:
        lea eax, [rcx - 20]
        cmp r8d, eax
        jge kfm_LBB0_182
        lea eax, [r15 - 1310720]
        cmp eax, 1048576
        setb al
        cmp r10d, 15
        setae dl
        and dl, al
        cmp dl, 1
        jne kfm_LBB0_191
        lea edx, [r10 - 15]
        movzx eax, dl
        mov cl, 26
        div cl
        movzx ecx, ah
        mov r12d, r13d
        cmp edx, 207
        ja kfm_LBB0_122
        mov r12d, r13d
        cmp cl, 15
        ja kfm_LBB0_122
        movzx eax, al
        lea rcx, [on_click.keys]
        mov edi, dword[rcx + 4*rax]
        lea eax, [r10 - 41]
        cmp eax, 26
        setb al
        lea ecx, [r10 - 145]
        cmp ecx, 26
        setb cl
        or cl, al
        add r10d, -171
        cmp r10d, 26
        setb al
        or al, cl
        movzx edx, al
        shl edx, 2
        xor esi, esi
        jmp kfm_LBB0_201
kfm_LBB0_178:
        lea r14, [kfm_L_str_138]
kfm_LBB0_179:
        mov rbx, qword[rbp - 48]
        jmp kfm_LBB0_233
kfm_LBB0_180:
        lea r14, [kfm_L_str_139]
kfm_LBB0_181:
        mov rbx, qword[rbp - 48]
        mov rsi, r15
        jmp kfm_LBB0_233
kfm_LBB0_182:
        add ecx, -5
        mov r12d, r13d
        cmp r8d, ecx
        jge kfm_LBB0_122
        add ebx, -8
        lea esi, [r10 - 2]
        mov eax, dword[modifier_row]
        imul r8, rax, 96
        xor ecx, ecx
        xor edi, edi
kfm_LBB0_184:
        cmp rdi, 12
        je kfm_LBB0_121
        mov eax, ecx
        xor edx, edx
        push 12
        pop r9
        div r9d
        add eax, 4
        cmp r10d, eax
        jb kfm_LBB0_188
        lea eax, [rbx + rcx]
        xor edx, edx
        div r9d
        cmp eax, esi
        jbe kfm_LBB0_188
        lea rax, [r8 + 8*rdi]
        lea rdx, [commands]
        mov rax, qword[rdx + rax]
        cmp byte[rax], 0
        jne kfm_LBB0_200
kfm_LBB0_188:
        add ecx, ebx
        inc rdi
        jmp kfm_LBB0_184
kfm_LBB0_189:
        mov r12d, r13d
        test rax, rax
        je kfm_LBB0_122
        bsf rax, rax
        mov dword[volume_choice], eax
        jmp kfm_LBB0_107
kfm_LBB0_191:
        lea eax, [r15 - 2621440]
        cmp eax, 851968
        setb al
        cmp r10d, 4
        setae dl
        and dl, al
        cmp dl, 1
        jne kfm_LBB0_196
        mov eax, r15d
        add eax, -4
        xor edx, edx
        mov si, 60
        div si
        mov r9d, edx
        movzx edi, ax
        lea eax, [rbx - 8]
        cdq
        push 60
        pop rsi
        idiv esi
        cmp eax, edi
        jbe kfm_LBB0_196
        mov ebx, r9d
        call drive_at
        mov r12d, r13d
        cmp eax, 53
        ja kfm_LBB0_122
        mov r12d, r13d
        cmp bx, 57
        ja kfm_LBB0_122
        mov ecx, dword[active]
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        mov esi, eax
        call set_volume
        and qword[status], 0
        jmp kfm_LBB0_121
kfm_LBB0_196:
        shr ebx, 1
        xor r9d, r9d
        cmp r10d, ebx
        setae r9b
        mov eax, 0
        cmovae eax, ebx
        cmp r15d, 1245184
        jb kfm_LBB0_199
        mov esi, r10d
        sub esi, eax
        lea eax, [r15 - 3670016]
        cmp eax, 786431
        ja kfm_LBB0_202
        lea edx, [rsi - 4]
        cmp edx, 59
        ja kfm_LBB0_202
kfm_LBB0_199:
        mov edi, r9d
        call choose_disk
        jmp kfm_LBB0_121
kfm_LBB0_200:
        lea eax, [rdi + 77]
        lea ebx, [rdi + 59]
        cmp rdi, 10
        cmovae ebx, eax
        call kfm_modifiers
        mov edi, ebx
        xor esi, esi
        mov edx, eax
kfm_LBB0_201:
        call on_key
        mov r12d, r13d
        test eax, eax
        je kfm_LBB0_122
        jmp kfm_LBB0_322
kfm_LBB0_202:
        cmp eax, 786431
        mov qword[rbp - 48], rsi
        ja kfm_LBB0_209
        xor eax, eax
        cmp r10d, ebx
        setae al
        imul rbx, rax, 790576
        add rbx, qword[panes]
        xor r15d, r15d
kfm_LBB0_204:
        cmp r15d, 4
        je kfm_LBB0_121
        mov edi, r15d
        call column_x
        add eax, 4
        lea r12d, [r15 + 1]
        cmp dword[rbp - 48], eax
        jl kfm_LBB0_208
        mov edi, r12d
        call column_x
        add eax, 2
        cmp dword[rbp - 48], eax
        jge kfm_LBB0_208
        mov rdi, rbx
        mov esi, r15d
        call sort_pane
kfm_LBB0_208:
        mov r15d, r12d
        jmp kfm_LBB0_204
kfm_LBB0_209:
        mov r12d, r13d
        cmp r15d, 4587520
        jb kfm_LBB0_122
        lea r11d, [rcx - 120]
        mov eax, r11d
        cdq
        push 10
        pop rsi
        idiv esi
        sub ecx, edx
        add ecx, -50
        mov r12d, r13d
        cmp r8d, ecx
        jge kfm_LBB0_122
        xor ecx, ecx
        cmp r10d, ebx
        setae cl
        mov dword[active], r9d
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        mov qword[rbp - 72], rdi
        mov r12, r8
        mov r15d, r9d
        mov dword[rbp - 56], eax
        mov dword[rbp - 80], r11d
        call pane_track
        mov r10d, dword[rbp - 80]
        mov r8, qword[rbp - 48]
        mov rdi, r12
        cmp r8d, 4
        setge cl
        lea esi, [rbx - 4]
        cmp r8d, esi
        setl sil
        and sil, cl
        mov r12d, r13d
        cmp sil, 1
        mov esi, dword[rbp - 56]
        jne kfm_LBB0_122
        add ebx, -18
        cmp r8d, ebx
        jge kfm_LBB0_218
        add edi, -70
        mov eax, edi
        cwd
        mov cx, 10
        idiv cx
        movsx ebx, ax
        mov rax, qword[rbp - 72]
        add ebx, dword[rax + 4104]
        mov r12d, r13d
        cmp ebx, dword[rax + 4096]
        jae kfm_LBB0_122
        mov rax, qword[rbp - 72]
        mov dword[rax + 4100], ebx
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
        jne kfm_LBB0_224
        cmp dword[clicked_pane], ecx
        jne kfm_LBB0_224
        cmp dword[clicked_row], ebx
        jne kfm_LBB0_224
        and qword[last_click], 0
        xor edi, edi
        call open_item
        jmp kfm_LBB0_121
kfm_LBB0_218:
        mov r12d, r13d
        test edx, edx
        je kfm_LBB0_122
        shr rdx, 32
        sub edi, edx
        add edi, -70
        js kfm_LBB0_320
        cmp edi, eax
        jge kfm_LBB0_320
        mov dword[scroll_pane], r15d
        mov dword[scroll_grab], edi
        jmp kfm_LBB0_321
kfm_LBB0_222:
        mov dword[batch+4140], r13d
        mov eax, dword[batch+8]
        inc eax
        cmp eax, dword[batch+4]
        jne kfm_LBB0_225
        cmp r13d, dword[ft_used]
        lea r14, [kfm_L_str_118]
        mov eax, 0
        cmove r14, rax
        jmp kfm_LBB0_226
kfm_LBB0_224:
        mov dword[clicked_pane], ecx
        mov dword[clicked_row], ebx
        mov qword[last_click], rax
        jmp kfm_LBB0_121
kfm_LBB0_225:
        xor r14d, r14d
kfm_LBB0_226:
        test r14, r14
        jne kfm_LBB0_229
        cmp dword[batch+12], 0
        je kfm_LBB0_229
        lea rdi, [source_path]
        lea rsi, [ft_source]
        call ft_append
        lea rdi, [dest_path]
        lea rsi, [ft_target]
        call ft_append
        push 1
        pop r13
        jmp kfm_LBB0_231
kfm_LBB0_229:
        test r14, r14
        push 1
        pop r13
        je kfm_LBB0_231
        xor ebx, ebx
        mov dword[rbp - 64], 0
        xor esi, esi
        jmp kfm_LBB0_233
kfm_LBB0_231:
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        mov rsi, qword[rcx + rax]
        mov edx, dword[rcx + rax + 8]
        mov dword[rbp - 64], edx
        mov ebx, dword[rcx + rax + 12]
kfm_LBB0_232:
        xor r14d, r14d
kfm_LBB0_233:
        mov eax, dword[batch+12]
        mov r15d, ebx
        and r15d, 16
        test r14, r14
        jne kfm_LBB0_248
        test eax, eax
        je kfm_LBB0_248
        test r15d, r15d
        je kfm_LBB0_248
        mov eax, dword[batch+4156]
        mov r13d, dword[batch]
        mov ecx, r13d
        xor ecx, 6
        or ecx, eax
        jne kfm_LBB0_239
        mov qword[rbp - 56], rsi
        call cross_volume
        test eax, eax
        je kfm_LBB0_247
        mov r13d, dword[batch]
        mov eax, dword[batch+4156]
kfm_LBB0_239:
        xor edi, edi
        cmp r13d, 6
        setne dil
        add edi, 29
        cmp r13d, 5
        push 26
        pop rcx
        cmove edi, ecx
        cmp edi, 30
        lea rbx, [dest_path]
        mov ecx, 0
        cmove rbx, rcx
        mov rcx, qword[batch+4176]
        test eax, eax
        je kfm_LBB0_241
        push 27
        pop rdi
        xor esi, esi
        xor edx, edx
        jmp kfm_LBB0_242
kfm_LBB0_241:
        lea rsi, [source_path]
        mov rdx, rbx
kfm_LBB0_242:
        call kfm_mutate
        mov ecx, dword[batch+4156]
        test ecx, ecx
        jne kfm_LBB0_245
        cmp rax, -16
        jne kfm_LBB0_245
        xor eax, eax
        cmp dword[batch+4160], 0
        sete al
        mov dword[batch+4160], 1
        push 1
        pop r13
        jmp kfm_LBB0_304
kfm_LBB0_245:
        test rax, rax
        jle kfm_LBB0_262
        dec rax
        cmp dword[batch+4160], 0
        mov qword[batch+4156], 1
        mov qword[batch+4144], rax
        push 1
        pop r13
        mov eax, r13d
        je kfm_LBB0_299
        jmp kfm_LBB0_304
kfm_LBB0_247:
        mov eax, dword[batch+12]
        push 1
        pop r13
        mov rsi, qword[rbp - 56]
kfm_LBB0_248:
        test r14, r14
        jne kfm_LBB0_279
        test eax, eax
        je kfm_LBB0_279
        test r15d, r15d
        jne kfm_LBB0_279
        cmp rsi, 16385
        jb kfm_LBB0_279
        mov qword[rbp - 48], rbx
        mov rbx, qword[batch+4168]
        test rbx, rbx
        setne al
        mov ecx, dword[batch]
        cmp ecx, 5
        sete dl
        or dl, al
        jne kfm_LBB0_256
        mov eax, r13d
        cmp ecx, 6
        jne kfm_LBB0_279
        mov qword[rbp - 56], rsi
        call cross_volume
        test eax, eax
        je kfm_LBB0_278
        mov rbx, qword[batch+4168]
        mov rsi, qword[rbp - 56]
kfm_LBB0_256:
        test rbx, rbx
        je kfm_LBB0_270
kfm_LBB0_257:
        mov qword[rbp - 56], rsi
        mov r15, rsi
        sub r15, qword[batch+4144]
        mov eax, 16384
        cmp r15, rax
        cmovae r15, rax
        dec rbx
        push 5
        pop rdi
        mov rsi, rbx
        lea rdx, [read_buffer]
        mov rcx, r15
        xor r8d, r8d
        call native_call
        lea r14, [kfm_L_str_143]
        test rax, rax
        jle kfm_LBB0_297
        mov rbx, rax
        lea r14, [kfm_L_str_143]
        cmp rax, r15
        ja kfm_LBB0_297
        mov rcx, qword[batch+4176]
        push 7
        pop rdi
        lea rsi, [read_buffer]
        mov rdx, rbx
        call kfm_stream
        lea r14, [kfm_L_str_144]
        test rax, rax
        jne kfm_LBB0_297
        add rbx, qword[batch+4144]
        mov qword[batch+4144], rbx
        cmp rbx, qword[rbp - 56]
        jae kfm_LBB0_296
kfm_LBB0_261:
        xor r14d, r14d
        jmp kfm_LBB0_297
kfm_LBB0_262:
        test ecx, ecx
        jne kfm_LBB0_265
        cmp rax, -6
        jne kfm_LBB0_265
        cmp r13d, 6
        push 10
        pop rdi
        push 3
        pop rax
        cmove edi, eax
        cmp r13d, 5
        push 4
        pop rax
        cmove edi, eax
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        mov rdx, rbx
        call kfm_mutate
kfm_LBB0_265:
        lea rcx, [rax + 15]
        cmp rcx, 1
        ja kfm_LBB0_274
        cmp rax, -14
        mov dword[batch+4152], 1
        lea r14, [kfm_L_str_127]
        lea rcx, [kfm_L_str_126]
        cmove r14, rcx
        push 1
        pop r13
kfm_LBB0_267:
        and dword[batch+4160], 0
        test rax, rax
        je kfm_LBB0_269
        cmp dword[batch+4152], 0
        je kfm_LBB0_300
kfm_LBB0_269:
        and dword[batch+4156], 0
        and qword[batch+4144], 0
        jmp kfm_LBB0_300
kfm_LBB0_270:
        mov rax, rsi
        shr rax, 32
        lea r14, [kfm_L_str_140]
        jne kfm_LBB0_297
        mov r15, rsi
        push 4
        pop rdi
        lea rsi, [source_path]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r14, [kfm_L_str_141]
        test rax, rax
        js kfm_LBB0_297
        mov rbx, rax
        mov rcx, qword[batch+4176]
        push 6
        pop rdi
        lea rsi, [dest_path]
        push 1
        pop rdx
        call kfm_stream
        test rax, rax
        je kfm_LBB0_310
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r14, [kfm_L_str_142]
        jmp kfm_LBB0_297
kfm_LBB0_274:
        lea r14, [kfm_L_str_128]
        cmp rax, -12
        push 1
        pop r13
        je kfm_LBB0_267
        test rax, rax
        je kfm_LBB0_308
        cmp rax, -4
        jne kfm_LBB0_309
        lea r14, [kfm_L_str_129]
        jmp kfm_LBB0_267
kfm_LBB0_278:
        mov eax, dword[batch+12]
kfm_LBB0_279:
        test r14, r14
        jne kfm_LBB0_300
        test eax, eax
        je kfm_LBB0_300
        mov eax, dword[batch]
        push 4
        pop rdi
        cmp eax, 5
        je kfm_LBB0_285
        cmp eax, 6
        jne kfm_LBB0_284
        push 3
        pop rdi
        jmp kfm_LBB0_285
kfm_LBB0_284:
        shr r15d, 1
        or r15d, 2
        mov edi, r15d
kfm_LBB0_285:
        cmp eax, 7
        lea rdx, [dest_path]
        mov eax, 0
        cmove rdx, rax
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        call kfm_mutate
        cmp rax, -4
        lea r14, [kfm_L_str_131]
        lea rcx, [kfm_L_str_129]
        cmove r14, rcx
        test rax, rax
        jne kfm_LBB0_301
kfm_LBB0_286:
        mov eax, dword[batch+4128]
        test eax, eax
        je kfm_LBB0_288
        mov ecx, dword[batch+4140]
        mov dword[batch+4136], ecx
kfm_LBB0_288:
        mov ecx, dword[batch+8]
        inc ecx
        mov dword[batch+8], ecx
        cmp ecx, dword[batch+4]
        jne kfm_LBB0_299
        cmp dword[batch+4132], 0
        je kfm_LBB0_291
        mov dword[dialog], 9
        jmp kfm_LBB0_303
kfm_LBB0_291:
        cmp dword[batch+12], 0
        je kfm_LBB0_293
        xor edi, edi
        jmp kfm_LBB0_302
kfm_LBB0_293:
        test eax, eax
        je kfm_LBB0_295
        mov rax, qword[transfer]
        mov eax, dword[rax + 20]
        mov dword[batch+4136], eax
kfm_LBB0_295:
        mov rax, 4294967296
        mov qword[batch+8], rax
        call clock_ticks
        mov qword[batch+4184], rax
        jmp kfm_LBB0_303
kfm_LBB0_296:
        mov rsi, qword[batch+4168]
        dec rsi
        push 5
        pop rdi
        lea rdx, [read_buffer]
        push 1
        pop rcx
        xor r8d, r8d
        call native_call
        lea r14, [kfm_L_str_145]
        test rax, rax
        je kfm_LBB0_311
kfm_LBB0_297:
        test r14, r14
        jne kfm_LBB0_300
        cmp qword[batch+4168], 0
        je kfm_LBB0_300
kfm_LBB0_299:
        call repaint_due
        jmp kfm_LBB0_304
kfm_LBB0_300:
        test r14, r14
        je kfm_LBB0_286
kfm_LBB0_301:
        mov rdi, r14
kfm_LBB0_302:
        call end_batch
kfm_LBB0_303:
        mov eax, r13d
kfm_LBB0_304:
        or r12d, eax
kfm_LBB0_305:
        cmp dword[info], 0
        je kfm_LBB0_307
        call advance_info
        or r12d, eax
kfm_LBB0_307:
        test r12d, r12d
        jne kfm_LBB0_49
        jmp kfm_LBB0_50
kfm_LBB0_308:
        xor r14d, r14d
        jmp kfm_LBB0_267
kfm_LBB0_309:
        lea r14, [kfm_L_str_130]
        jmp kfm_LBB0_267
kfm_LBB0_310:
        inc rbx
        mov qword[batch+4168], rbx
        mov rsi, r15
        jmp kfm_LBB0_257
kfm_LBB0_311:
        mov eax, dword[rbp - 64]
        shl rax, 8
        mov edx, dword[rbp - 48]
        or rdx, rax
        cmp dword[batch], 6
        jne kfm_LBB0_315
        mov rax, qword[batch+4168]
        dec rax
        mov rcx, qword[batch+4176]
        lea rdi, [source_path]
        mov rsi, rdx
        mov rdx, rax
        call kfm_move_stream
        lea r14, [kfm_L_str_129]
        cmp rax, -4
        je kfm_LBB0_297
        cmp rax, -12
        jne kfm_LBB0_318
        lea r14, [kfm_L_str_146]
        jmp kfm_LBB0_297
kfm_LBB0_315:
        mov rcx, qword[batch+4176]
        push 24
        pop rdi
        lea rsi, [source_path]
        call kfm_stream
        test rax, rax
        je kfm_LBB0_317
        cmp rax, -4
        lea r14, [kfm_L_str_148]
        lea rax, [kfm_L_str_129]
        cmove r14, rax
        jmp kfm_LBB0_297
kfm_LBB0_317:
        xor edi, edi
        call close_stream
        jmp kfm_LBB0_261
kfm_LBB0_318:
        lea r14, [kfm_L_str_147]
        test rax, rax
        js kfm_LBB0_297
        and qword[batch+4168], 0
        and qword[batch+4144], 0
        xor ecx, ecx
        test rax, rax
        setne cl
        mov dword[batch+4152], ecx
        lea rcx, [kfm_L_str_126]
        cmovne rax, rcx
        mov r14, rax
        jmp kfm_LBB0_297
kfm_LBB0_320:
        mov eax, r10d
        cdq
        push -10
        pop rcx
        idiv ecx
        test edi, edi
        cmovs esi, eax
        mov rdi, qword[rbp - 72]
        add esi, dword[rdi + 4104]
        call scroll_to
kfm_LBB0_321:
        and qword[last_click], 0
        jmp kfm_LBB0_121
kfm_LBB0_322:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB0_323:
        push 1
        pop rax
        jmp kfm_LBB0_42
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
paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 312
        mov r14d, dword[client_width]
        mov ecx, dword[client_height]
        xor ebx, ebx
        xor edi, edi
        xor esi, esi
        mov edx, r14d
        mov r8d, 13421772
        call kfm_box
        add r14d, -8
        push 4
        pop rdi
        push 19
        pop rsi
        push 18
        pop rcx
        mov edx, r14d
        mov r8d, 16777215
        call kfm_box
        call kfm_toolbar
        push 15
        pop rdi
        push 20
        pop rsi
        push 16
        pop rcx
        mov edx, 198
        mov r8, rax
        call bitmap
        push 7
        pop r14
        lea r15, [rbp - 352]
        push 8
        pop r12
kfm_LBB3_1:
        mov eax, dword[client_width]
        add eax, -8
        xor edx, edx
        push 60
        pop rcx
        div ecx
        cmp ebx, eax
        jae kfm_LBB3_4
        mov edi, ebx
        call drive_at
        cmp eax, 54
        je kfm_LBB3_4
        mov r13d, eax
        mov rdi, r15
        mov esi, eax
        call volume_path
        mov rax, qword[panes]
        mov ecx, dword[active]
        imul rcx, rcx, 790576
        cmp dword[rax + rcx + 4112], r13d
        lea edi, [r14 - 3]
        mov r8d, 34816
        mov eax, 6316287
        cmove r8d, eax
        push 40
        pop rsi
        push 58
        pop rdx
        push 13
        pop rcx
        call kfm_box
        mov edi, r14d
        push 42
        pop rsi
        mov edx, r12d
        mov ecx, 16777215
        mov r8, r15
        call small
        inc ebx
        add r14d, 60
        jmp kfm_LBB3_1
kfm_LBB3_4:
        xor ebx, ebx
        xor edi, edi
        call paint_pane
        push 1
        pop rdi
        call paint_pane
        mov rax, qword[panes]
        mov ecx, dword[active]
        imul rcx, rcx, 790576
        lea r13, [rax + rcx]
        cmp dword[rax + rcx + 4120], 0
        je kfm_LBB3_6
        lea r14, [kfm_L_str_7]
        jmp kfm_LBB3_9
kfm_LBB3_6:
        cmp dword[r13 + 4124], 0
        je kfm_LBB3_8
        cmp dword[r13 + 4096], 32768
        lea rax, [kfm_L_str_8]
        lea r14, [kfm_L_str_9]
        cmove r14, rax
        jmp kfm_LBB3_9
kfm_LBB3_8:
        mov r14, qword[status]
kfm_LBB3_9:
        test r14, r14
        cmove r14, r13
        mov r15d, dword[client_height]
        mov edx, dword[client_width]
        mov eax, 16777164
        mov r8d, 1582386
        cmove r8d, eax
        mov r12d, 16766604
        cmove r12d, ebx
        add r15d, -50
        add edx, -8
        push 4
        pop rdi
        push 16
        pop rcx
        mov esi, r15d
        call kfm_box
        push 12
        pop rdi
        mov esi, r15d
        mov edx, r12d
        mov rcx, r14
        call kfm_text
        mov rdi, r13
        call marked_count
        mov esi, eax
        lea r14, [rbp - 352]
        mov rdi, r14
        call decimal
        mov esi, dword[client_height]
        add esi, -32
        lea r8, [kfm_L_str_10]
        push 8
        pop rdi
        push 9
        pop rdx
        xor ecx, ecx
        call small
        mov esi, dword[client_height]
        add esi, -32
        push 68
        pop rdi
        push 6
        pop r15
        mov edx, r15d
        xor ecx, ecx
        mov r8, r14
        call small
        mov esi, dword[r13 + 4096]
        mov rdi, r14
        call decimal
        mov esi, dword[client_height]
        add esi, -32
        lea r8, [kfm_L_str_11]
        push 110
        pop rdi
        mov edx, r15d
        xor ecx, ecx
        call small
        mov esi, dword[client_height]
        add esi, -32
        mov edi, 152
        mov edx, r15d
        xor ecx, ecx
        mov r8, r14
        call small
        lea r14, [commands]
kfm_LBB3_10:
        cmp rbx, 12
        je kfm_LBB3_12
        mov ecx, dword[client_width]
        add ecx, -8
        mov eax, ebx
        imul eax, ecx
        xor edx, edx
        push 12
        pop rsi
        div esi
        lea r13d, [rax + 4]
        mov r8, rax
        mov qword[rbp - 64], rax
        lea rax, [rbx + 1]
        mov qword[rbp - 72], rax
        imul eax, ecx
        xor edx, edx
        div esi
        mov r15d, eax
        sub r15d, r8d
        lea edx, [r15 - 2]
        xor eax, eax
        xor r12d, r12d
        cmp rbx, 9
        setb al
        mov qword[rbp - 80], rax
        setae r12b
        lea eax, [8*r12 + 10]
        mov dword[rbp - 44], eax
        mov qword[rbp - 56], r14
        mov r14d, dword[client_height]
        lea ebx, [r14 - 20]
        mov edi, r13d
        mov esi, ebx
        push 15
        pop rcx
        mov r8d, 43520
        call kfm_box
        mov edi, r13d
        mov esi, ebx
        mov edx, dword[rbp - 44]
        push 15
        pop rcx
        mov r8d, 6316287
        call kfm_box
        lea rdi, [rbp - 352]
        mov rbx, qword[rbp - 72]
        mov rsi, rbx
        call decimal
        mov r13, qword[rbp - 64]
        lea edi, [r13 + 6]
        add r14d, -17
        mov esi, r14d
        mov r14, qword[rbp - 56]
        push 2
        pop rdx
        mov ecx, 16777215
        lea r8, [rbp - 352]
        call small
        lea edi, [r13 + 8*r12 + 17]
        mov esi, dword[client_height]
        add esi, -17
        mov rax, qword[rbp - 80]
        lea eax, [r15 + 8*rax]
        add eax, -23
        cdq
        push 6
        pop rcx
        idiv ecx
        mov ecx, dword[modifier_row]
        imul rcx, rcx, 96
        mov r8, qword[r14 + rcx]
        mov edx, eax
        mov ecx, 16777215
        call small
        add r14, 8
        jmp kfm_LBB3_10
kfm_LBB3_12:
        mov ecx, dword[client_height]
        mov eax, dword[client_width]
        lea edx, [rcx - 2]
        imul edx, eax
        add edx, -3
        lea esi, [rax + 2*rax]
        xor edi, edi
        push 3
        pop r8
        mov r9, 33924950251325647
kfm_LBB3_13:
        cmp edi, 3
        je kfm_LBB3_18
        mov r10, qword[frame]
        mov r11, r8
        mov ebx, edx
kfm_LBB3_15:
        sub r11, 1
        jb kfm_LBB3_17
        movsxd rbx, ebx
        mov qword[r10 + 4*rbx - 4], r9
        add ebx, -3
        jmp kfm_LBB3_15
kfm_LBB3_17:
        inc edi
        dec r8
        sub edx, esi
        jmp kfm_LBB3_13
kfm_LBB3_18:
        mov r12d, dword[dialog]
        test r12d, r12d
        je kfm_LBB3_90
        add eax, -576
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
        jb kfm_LBB3_29
        lea eax, [r12 - 3]
        cmp eax, 2
        jb kfm_LBB3_29
        cmp r12d, 14
        je kfm_LBB3_56
        cmp r12d, 2
        je kfm_LBB3_59
        cmp r12d, 8
        je kfm_LBB3_74
        cmp r12d, 9
        je kfm_LBB3_76
        cmp r12d, 1
        jne kfm_LBB3_77
        push 14
        pop rbx
        xor r15d, r15d
        lea r12, [help.rel]
        push 16
        pop r14
kfm_LBB3_27:
        cmp r15, 32
        je kfm_LBB3_90
        movsxd rcx, dword[r15 + r12]
        add rcx, r12
        mov edi, r14d
        mov esi, ebx
        mov edx, 15330802
        call dialog_text
        add r15, 4
        add ebx, 20
        jmp kfm_LBB3_27
kfm_LBB3_29:
        mov ebx, dword[view_start]
        mov r13d, dword[caret]
        cmp ebx, r13d
        jbe kfm_LBB3_31
        and dword[view_start], 0
        xor ebx, ebx
kfm_LBB3_31:
        xor r15d, r15d
        mov r14d, ebx
kfm_LBB3_32:
        cmp r14d, r13d
        jae kfm_LBB3_35
        mov edi, r14d
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        add r15d, eax
        mov edi, r14d
        call next_char
        mov r14d, eax
        jmp kfm_LBB3_32
kfm_LBB3_34:
        mov rdi, rsi
        call name_cells
        sub r15d, eax
        mov edi, ebx
        call next_char
        mov ebx, eax
        mov dword[view_start], eax
kfm_LBB3_35:
        mov esi, ebx
        lea rax, [prompt]
        add rsi, rax
        cmp r15d, 67
        jae kfm_LBB3_34
        lea rdi, [rbp - 352]
        push 66
        pop rdx
        call clipped
        cmp r12d, 10
        je kfm_LBB3_43
        cmp r12d, 11
        push 20
        pop rdx
        je kfm_LBB3_41
        cmp r12d, 12
        je kfm_LBB3_42
        cmp r12d, 13
        jne kfm_LBB3_44
        lea rcx, [kfm_L_str_70]
        jmp kfm_LBB3_45
kfm_LBB3_41:
        lea rcx, [kfm_L_str_52]
        jmp kfm_LBB3_45
kfm_LBB3_42:
        lea rcx, [kfm_L_str_53]
        jmp kfm_LBB3_45
kfm_LBB3_43:
        lea rcx, [kfm_L_str_71]
        push 20
        pop rdx
        jmp kfm_LBB3_45
kfm_LBB3_44:
        cmp r12d, 4
        lea rax, [kfm_L_str_72]
        lea rcx, [kfm_L_str_73]
        cmove rcx, rax
kfm_LBB3_45:
        add r12d, -11
        cmp r12d, 3
        push 14
        pop rsi
        cmovb esi, edx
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
        mov dword[rbp - 44], eax
        mov esi, eax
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
        mov r12d, dword[view_start]
        mov qword[rbp - 56], 0
        xor r14d, r14d
        xor ebx, ebx
kfm_LBB3_46:
        cmp r12d, dword[rbp - 80]
        jae kfm_LBB3_49
        mov edi, r12d
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        mov r13d, eax
        add r13d, ebx
        cmp r13d, 66
        ja kfm_LBB3_49
        mov edi, r12d
        call next_char
        mov r12d, eax
        cmp eax, dword[rbp - 72]
        mov rax, qword[rbp - 56]
        cmovbe eax, r13d
        mov qword[rbp - 56], rax
        cmovbe r14d, r13d
        mov ebx, r13d
        jmp kfm_LBB3_46
kfm_LBB3_49:
        sub ebx, r14d
        je kfm_LBB3_51
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        lea edi, [rax + 8*rcx]
        add edi, 20
        shl ebx, 3
        push 22
        pop rcx
        mov esi, dword[rbp - 44]
        mov edx, ebx
        mov r8d, 3561074
        call kfm_box
kfm_LBB3_51:
        push 20
        pop rdi
        push 47
        pop rsi
        lea rcx, [rbp - 352]
        mov edx, 15330802
        call dialog_text
        mov eax, dword[anchor]
        cmp eax, dword[caret]
        jne kfm_LBB3_53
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
kfm_LBB3_53:
        mov eax, dword[dialog]
        lea ecx, [rax - 11]
        cmp ecx, 2
        ja kfm_LBB3_55
        xor ecx, ecx
        cmp eax, 13
        setne cl
        xor ecx, dword[active]
        imul rsi, rcx, 790576
        add rsi, qword[panes]
        lea rbx, [rbp - 352]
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
kfm_LBB3_55:
        mov rax, qword[edit_error]
        test rax, rax
        mov ecx, 11320525
        mov edx, 16766604
        cmove edx, ecx
        lea rcx, [kfm_L_str_74]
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
        lea rcx, [kfm_L_str_75]
        mov edi, 370
        mov esi, 138
        mov edx, 15330802
        call dialog_text
        lea rcx, [kfm_L_str_76]
        mov edi, 476
        mov esi, 138
        mov edx, 15330802
        jmp kfm_LBB3_89
kfm_LBB3_56:
        cmp dword[batch+12], 0
        je kfm_LBB3_78
        mov eax, dword[batch]
        cmp eax, 5
        jne kfm_LBB3_81
        lea rsi, [kfm_L_str_33]
        jmp kfm_LBB3_82
kfm_LBB3_59:
        cmp dword[dialog_pane], 0
        lea rax, [kfm_L_str_49]
        lea rcx, [kfm_L_str_48]
        cmove rcx, rax
        push 16
        pop rdi
        push 14
        pop rsi
        mov edx, 11397364
        call dialog_text
        xor r15d, r15d
        push 41
        pop rbx
        lea r12, [rbp - 352]
        push 28
        pop r13
        xor eax, eax
kfm_LBB3_60:
        cmp r15, 53
        ja kfm_LBB3_72
        cmp ebx, 161
        jge kfm_LBB3_72
        mov rcx, qword[disk_choices]
        bt rcx, r15
        jae kfm_LBB3_66
        lea r14d, [rax + 1]
        cmp eax, dword[volume_scroll]
        jb kfm_LBB3_71
        mov rdi, r12
        cmp r15, 47
        ja kfm_LBB3_67
        mov esi, r15d
        call volume_path
        jmp kfm_LBB3_68
kfm_LBB3_66:
        mov r14d, eax
        jmp kfm_LBB3_71
kfm_LBB3_67:
        push 16
        pop rsi
        lea rdx, [kfm_L_str_50]
        call copy_text
        movzx eax, byte[rbp - 338]
        add eax, r15d
        add al, -48
        mov byte[rbp - 338], al
kfm_LBB3_68:
        mov eax, dword[volume_choice]
        cmp r15, rax
        jne kfm_LBB3_70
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
        lea esi, [rax + rbx]
        mov edx, 148
        push 22
        pop rcx
        mov r8d, 3561074
        call kfm_box
kfm_LBB3_70:
        lea esi, [rbx + 3]
        mov edi, r13d
        mov edx, 15330802
        mov rcx, r12
        call dialog_text
        add ebx, 24
kfm_LBB3_71:
        inc r15
        mov eax, r14d
        jmp kfm_LBB3_60
kfm_LBB3_72:
        mov edi, dword[volume_choice]
        call optical_drive
        test eax, eax
        js kfm_LBB3_90
        lea rcx, [kfm_L_str_51]
        push 41
        pop rsi
        mov edi, 188
        jmp kfm_LBB3_88
kfm_LBB3_74:
        lea rsi, [info_path]
        lea rbx, [rbp - 352]
        push 66
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [kfm_L_str_64]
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
        lea rcx, [kfm_L_str_65]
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
        lea rcx, [kfm_L_str_66]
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
        lea rcx, [kfm_L_str_67]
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
        je kfm_LBB3_79
        lea rcx, [kfm_L_str_68]
        push 16
        pop rdi
        mov esi, 140
        jmp kfm_LBB3_88
kfm_LBB3_76:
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
        lea r14, [rbp - 352]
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
        lea rcx, [kfm_L_str_46]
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
        lea rcx, [kfm_L_str_47]
        mov edi, ebx
        mov esi, 144
        jmp kfm_LBB3_88
kfm_LBB3_77:
        cmp r12d, 6
        lea rax, [kfm_L_str_53]
        lea rdx, [kfm_L_str_54]
        cmove rdx, rax
        cmp r12d, 5
        lea rcx, [kfm_L_str_52]
        cmovne rcx, rdx
        push 16
        pop rbx
        push 20
        pop rsi
        mov edi, ebx
        mov edx, 11397364
        call dialog_text
        lea rcx, [kfm_L_str_47]
        push 68
        pop rsi
        mov edi, ebx
        jmp kfm_LBB3_88
kfm_LBB3_78:
        lea rsi, [kfm_L_str_32]
        jmp kfm_LBB3_82
kfm_LBB3_79:
        cmp dword[totals+24], 0
        je kfm_LBB3_90
        lea rcx, [kfm_L_str_69]
        push 16
        pop rdi
        mov esi, 140
        mov edx, 16766604
        jmp kfm_LBB3_89
kfm_LBB3_81:
        cmp eax, 6
        lea rax, [kfm_L_str_34]
        lea rsi, [kfm_L_str_35]
        cmove rsi, rax
kfm_LBB3_82:
        lea rbx, [rbp - 352]
        mov rdi, rbx
        call ft_append
        lea rsi, [kfm_L_str_36]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+8]
        inc esi
        mov rdi, rax
        call ft_number
        lea rsi, [kfm_L_str_37]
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
        je kfm_LBB3_85
        call progress_name
        lea rdi, [batch+32]
        mov rsi, rax
        call compare_text
        test eax, eax
        je kfm_LBB3_85
        lea rsi, [batch+32]
        push 62
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [kfm_L_str_38]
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
kfm_LBB3_85:
        mov eax, -576
        add eax, dword[client_width]
        cdq
        push 2
        pop rcx
        idiv ecx
        mov r14d, eax
        add r14d, 16
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ecx
        mov ebx, eax
        lea r15d, [rbx + 82]
        push 15
        pop r12
        mov edi, r14d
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
        mov edi, r14d
        mov esi, r15d
        mov edx, eax
        mov ecx, r12d
        call kfm_box
        cmp dword[batch+4160], 0
        je kfm_LBB3_91
        lea rcx, [kfm_L_str_39]
        push 16
        pop rdi
        push 126
kfm_LBB3_87:
        pop rsi
kfm_LBB3_88:
        mov edx, 11320525
kfm_LBB3_89:
        call dialog_text
kfm_LBB3_90:
        mov edi, dword[client_width]
        mov esi, dword[client_height]
        call present
        add rsp, 312
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB3_91:
        cmp dword[batch+4156], 0
        je kfm_LBB3_93
        mov rsi, qword[batch+4144]
        lea rbx, [rbp - 352]
        mov rdi, rbx
        call decimal
        push 24
        pop rsi
        mov rdi, rbx
        call ft_length
        mov eax, eax
        lea rdi, [rax + rbp]
        add rdi, -352
        cmp dword[batch], 7
        lea rax, [kfm_L_str_40]
        lea rsi, [kfm_L_str_41]
        cmove rsi, rax
        jmp kfm_LBB3_99
kfm_LBB3_93:
        cmp qword[batch+4168], 0
        je kfm_LBB3_96
        cmp dword[batch+4128], 0
        je kfm_LBB3_97
        mov eax, dword[batch+4136]
        add rax, qword[transfer]
        jmp kfm_LBB3_98
kfm_LBB3_96:
        lea rcx, [kfm_L_str_45]
        push 16
        pop rdi
        push 122
        jmp kfm_LBB3_87
kfm_LBB3_97:
        mov eax, dword[active]
        mov rcx, qword[batch+16]
        mov edx, dword[batch+8]
        mov ecx, dword[rcx + 4*rdx]
        imul rcx, rcx, 24
        imul rax, rax, 790576
        add rax, qword[panes]
        add rax, rcx
        add rax, 4144
kfm_LBB3_98:
        mov r15, qword[rax]
        add ebx, 105
        push 10
        pop r12
        mov edi, r14d
        mov esi, ebx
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
        mov edi, r14d
        mov esi, ebx
        mov edx, eax
        mov ecx, r12d
        call kfm_box
        mov esi, dword[batch+4144]
        lea rbx, [rbp - 352]
        mov rdi, rbx
        call ft_number
        lea rsi, [kfm_L_str_42]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, r15d
        call ft_number
        cmp dword[batch], 6
        lea rcx, [kfm_L_str_43]
        lea rsi, [kfm_L_str_44]
        cmove rsi, rcx
        mov rdi, rax
kfm_LBB3_99:
        call ft_append
        push 16
        pop rdi
        push 126
        pop rsi
        mov edx, 11320525
        mov rcx, rbx
        jmp kfm_LBB3_89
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
        jne kfm_LBB4_2
        xor eax, eax
        cmp rbx, qword[volume_mask]
        je kfm_LBB4_9
kfm_LBB4_2:
        mov eax, dword[dialog]
        cmp eax, 14
        jne kfm_LBB4_4
        push 1
        pop rdi
        call close_stream
        lea rax, [kfm_L_str_77]
        mov qword[status], rax
        mov eax, dword[dialog]
kfm_LBB4_4:
        cmp eax, 8
        jne kfm_LBB4_6
        call stop_info
kfm_LBB4_6:
        mov rax, qword[rbp - 48]
        mov qword[media_generation], rax
        and dword[dialog], 0
        mov qword[volume_mask], rbx
        and qword[last_click], 0
        bsf r12, rbx
        xor r13d, r13d
kfm_LBB4_7:
        cmp r13, 1581152
        je kfm_LBB4_8
        mov r14, qword[panes]
        lea r15, [r14 + r13]
        mov cl, byte[r14 + r13 + 4112]
        push 1
        pop rax
        shl rax, cl
        test rbx, rbx
        je kfm_LBB4_12
        mov esi, r12d
        and rax, rbx
        je kfm_LBB4_15
kfm_LBB4_12:
        mov rdi, r15
        call load_pane
        cmp dword[r14 + r13 + 4120], 0
        je kfm_LBB4_16
        mov eax, dword[r14 + r13 + 4116]
        cmp byte[rax + r15], 0
        je kfm_LBB4_16
        mov esi, dword[r15 + 4112]
kfm_LBB4_15:
        mov rdi, r15
        call set_volume
kfm_LBB4_16:
        add r13, 790576
        jmp kfm_LBB4_7
kfm_LBB4_8:
        push 1
        pop rax
kfm_LBB4_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
pane_track:
        push rbp
        mov rbp, rsp
        mov r9d, dword[client_height]
        lea eax, [r9 - 120]
        push 10
        pop rcx
        cdq
        idiv ecx
        imul esi, eax, 10
        mov r8d, dword[rdi + 4096]
        mov ecx, r8d
        sub ecx, eax
        setle dl
        cmp r9d, 140
        setl r9b
        or r9b, dl
        jne kfm_LBB5_1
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
        jmp kfm_LBB5_3
kfm_LBB5_1:
        xor edx, edx
        xor ecx, ecx
kfm_LBB5_3:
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
        je kfm_LBB6_5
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
        jae kfm_LBB6_3
        mov dword[rdi + 4104], ecx
        mov esi, ecx
kfm_LBB6_3:
        mov eax, dword[client_height]
        add eax, -120
        push 10
        pop r8
        cdq
        idiv r8d
        add esi, eax
        cmp ecx, esi
        jb kfm_LBB6_5
        sub ecx, eax
        inc ecx
        mov dword[rdi + 4104], ecx
kfm_LBB6_5:
        pop rbp
        ret
on_key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r15d, edx
        mov ebx, esi
        cmp edi, 284
        push 28
        pop r14
        cmovne r14d, edi
        mov eax, dword[dialog]
        test eax, -3
        sete cl
        mov edx, r14d
        and edx, -5
        cmp edx, 74
        je kfm_LBB7_4
        lea edx, [r14 - 71]
        cmp edx, 12
        ja kfm_LBB7_4
        test cl, cl
        je kfm_LBB7_4
        mov ecx, r14d
        or ecx, 256
        cmp eax, 2
        cmovne r14d, ecx
        lea edx, [rbx - 48]
        cmp edx, 10
        cmovae r14d, ecx
kfm_LBB7_4:
        test eax, eax
        je kfm_LBB7_13
        cmp eax, 13
        ja kfm_LBB7_12
        mov ecx, 15384
        bt ecx, eax
        jae kfm_LBB7_12
        test r15b, 4
        jne kfm_LBB7_19
kfm_LBB7_8:
        cmp eax, 13
        ja kfm_LBB7_12
        mov ecx, 15384
        bt ecx, eax
        jae kfm_LBB7_12
        test r15b, 3
        je kfm_LBB7_12
        push 1
        pop rsi
        mov edi, r14d
        call move_editor
        test eax, eax
        jne kfm_LBB7_22
kfm_LBB7_12:
        mov edi, r14d
        mov esi, ebx
        call dialog_key
        jmp kfm_LBB7_22
kfm_LBB7_13:
        mov eax, dword[active]
        imul rbx, rax, 790576
        add rbx, qword[panes]
        and qword[status], 0
        test r15b, 3
        je kfm_LBB7_24
        cmp r14d, 63
        jne kfm_LBB7_24
        call current
        test rax, rax
        je kfm_LBB7_22
        test byte[rax + 12], 2
        jne kfm_LBB7_22
        mov rsi, qword[rax + 16]
        push 13
        jmp kfm_LBB7_18
kfm_LBB7_19:
        cmp r14d, 30
        jne kfm_LBB7_29
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov dword[caret], eax
        and dword[anchor], 0
kfm_LBB7_21:
        and qword[edit_error], 0
        jmp kfm_LBB7_22
kfm_LBB7_24:
        test r15b, 3
        je kfm_LBB7_32
        cmp r14d, 64
        jne kfm_LBB7_32
        call current
        test rax, rax
        je kfm_LBB7_22
        test byte[rax + 12], 2
        jne kfm_LBB7_22
        mov rsi, qword[rax + 16]
        push 10
kfm_LBB7_18:
        pop rdi
        call begin_name
        jmp kfm_LBB7_22
kfm_LBB7_29:
        lea ecx, [r14 - 45]
        cmp ecx, 1
        ja kfm_LBB7_35
        mov eax, dword[caret]
        mov ebx, dword[anchor]
        cmp eax, ebx
        jne kfm_LBB7_43
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov ebx, eax
        xor r15d, r15d
        jmp kfm_LBB7_44
kfm_LBB7_32:
        lea ecx, [r14 - 59]
        test r15b, 8
        je kfm_LBB7_38
        cmp ecx, 1
        ja kfm_LBB7_38
        xor edi, edi
        cmp r14d, 60
        sete dil
        call choose_disk
        jmp kfm_LBB7_22
kfm_LBB7_35:
        cmp r14d, 47
        jne kfm_LBB7_8
        lea rdi, [name_shortcut.edit_scratch]
        mov esi, 4096
        call text_clip_read
        test rax, rax
        jle kfm_LBB7_55
        lea rdi, [name_shortcut.edit_scratch]
        push 1
        pop rdx
        mov esi, eax
        call replace_text
        jmp kfm_LBB7_22
kfm_LBB7_38:
        test r15b, 8
        je kfm_LBB7_48
        cmp r14d, 28
        jne kfm_LBB7_48
        mov rdi, rbx
        call marked_count
        mov dword[info+4], eax
        test eax, eax
        je kfm_LBB7_61
        xorps xmm0, xmm0
        movaps dqword[totals+16], xmm0
        movaps dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        xor eax, eax
kfm_LBB7_42:
        mov dword[info+8], eax
        call clock_ticks
        mov qword[info+16], rax
        mov dword[info], 1
        mov dword[dialog], 8
        call advance_info
        jmp kfm_LBB7_22
kfm_LBB7_43:
        mov r15d, ebx
        cmovb r15d, eax
        cmova ebx, eax
kfm_LBB7_44:
        mov esi, ebx
        sub esi, r15d
        jbe kfm_LBB7_46
        mov eax, r15d
        lea rdi, [prompt]
        add rdi, rax
        call text_clip_push
        test rax, rax
        js kfm_LBB7_56
kfm_LBB7_46:
        cmp r14d, 45
        jne kfm_LBB7_21
        mov dword[anchor], r15d
        mov dword[caret], ebx
        lea rdi, [kfm_L_str_14]
        xor esi, esi
        xor edx, edx
        call replace_text
        jmp kfm_LBB7_21
kfm_LBB7_48:
        test r15b, 7
        je kfm_LBB7_58
        cmp r14d, 17
        jne kfm_LBB7_58
        call current
        test rax, rax
        je kfm_LBB7_22
        test byte[rax + 12], 1
        jne kfm_LBB7_22
        mov rdi, rbx
        mov rsi, rax
        call item_path
        test eax, eax
        je kfm_LBB7_92
        mov byte[set_wallpaper.argument], 92
        and r15d, 4
        xor eax, eax
        cmp r15d, 1
        adc al, 115
        mov byte[set_wallpaper.argument+1], al
        mov byte[set_wallpaper.argument+2], 32
        lea rdi, [set_wallpaper.argument+3]
        lea rbx, [source_path]
        mov esi, 4093
        mov rdx, rbx
        call copy_text
        mov eax, eax
        lea r14, [kfm_L_str_106]
        cmp byte[rax + rbx], 0
        jne kfm_LBB7_93
        lea rdx, [kfm_L_str_105]
        lea rcx, [set_wallpaper.argument]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns kfm_LBB7_22
        jmp kfm_LBB7_93
kfm_LBB7_55:
        lea rax, [kfm_L_str_79]
        jmp kfm_LBB7_57
kfm_LBB7_56:
        lea rax, [kfm_L_str_78]
kfm_LBB7_57:
        mov qword[edit_error], rax
kfm_LBB7_22:
        xor eax, eax
kfm_LBB7_23:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB7_58:
        test r15b, 4
        je kfm_LBB7_64
        lea esi, [r14 - 61]
        cmp esi, 3
        ja kfm_LBB7_64
        mov rdi, rbx
        call sort_pane
        jmp kfm_LBB7_22
kfm_LBB7_61:
        cmp dword[rbx + 4096], 0
        je kfm_LBB7_22
        mov eax, dword[rbx + 4100]
        imul rax, rax, 24
        test byte[rbx + rax + 4156], 2
        jne kfm_LBB7_22
        xorps xmm0, xmm0
        movaps dqword[totals+16], xmm0
        movaps dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        mov eax, dword[rbx + 4100]
        jmp kfm_LBB7_42
kfm_LBB7_64:
        test r15b, 15
        je kfm_LBB7_66
        cmp ecx, 10
        setb cl
        lea edx, [r14 - 87]
        cmp edx, 2
        setb dl
        or dl, cl
        jne kfm_LBB7_22
kfm_LBB7_66:
        test r15b, 4
        je kfm_LBB7_77
        lea ecx, [r14 - 45]
        cmp ecx, 1
        ja kfm_LBB7_77
        xor r12d, r12d
        cmp r14d, 45
        setne r15b
        mov r14, qword[media_generation]
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        mov esi, eax
        lea eax, [rsi - 4096]
        lea rcx, [kfm_L_str_107]
        cmp eax, -4095
        jb kfm_LBB7_147
        mov rdi, rbx
        mov r13, rsi
        call ft_directory
        test eax, eax
        je kfm_LBB7_125
        call ft_allocate
        test eax, eax
        lea rcx, [kfm_L_str_107]
        je kfm_LBB7_147
        mov r12b, r15b
        add r12d, 3
        mov r15, qword[transfer]
        mov dword[r15], 826690635
        mov qword[r15 + 8], r14
        mov dword[r15 + 4], r12d
        and dword[r15 + 16], 0
        mov r8, r13
        mov eax, r8d
        and r8d, 4088
        lea ecx, [r8 + 8]
        add r8d, 32
        mov dword[ft_used], r8d
        mov dword[r15 + 20], r8d
        lea rdx, [r15 + 24]
        mov qword[rbp - 96], rdx
        xor edx, edx
kfm_LBB7_72:
        cmp rcx, rdx
        je kfm_LBB7_106
        cmp rdx, rax
        jae kfm_LBB7_75
        mov sil, byte[rbx + rdx]
        jmp kfm_LBB7_76
kfm_LBB7_75:
        xor esi, esi
kfm_LBB7_76:
        mov byte[r15 + rdx + 24], sil
        inc rdx
        jmp kfm_LBB7_72
kfm_LBB7_77:
        test r15b, 4
        je kfm_LBB7_94
        cmp r14d, 47
        jne kfm_LBB7_94
        mov r14, qword[media_generation]
        call ft_allocate
        test eax, eax
        je kfm_LBB7_123
        mov rdi, qword[transfer]
        lea rdx, [ft_seen]
        mov esi, 1048576
        call ft_read
        mov rbx, rax
        add rax, -1048577
        lea r15, [kfm_L_str_115]
        cmp rax, -1048552
        jb kfm_LBB7_124
        mov r13, qword[transfer]
        cmp dword[r13], 826690635
        jne kfm_LBB7_124
        mov r12d, dword[r13 + 4]
        lea eax, [r12 - 3]
        cmp eax, 1
        ja kfm_LBB7_124
        mov eax, dword[r13 + 16]
        mov dword[rbp - 64], eax
        test eax, eax
        je kfm_LBB7_124
        cmp qword[r13 + 8], r14
        jne kfm_LBB7_164
        mov dword[ft_used], ebx
        lea esi, [rbx - 24]
        lea rdi, [r13 + 24]
        mov qword[rbp - 56], rdi
        mov dword[rbp - 44], esi
        call ft_length
        lea r15, [kfm_L_str_117]
        test eax, eax
        je kfm_LBB7_124
        mov r14d, eax
        cmp eax, dword[rbp - 44]
        sete al
        cmp r14d, 4096
        setae cl
        or cl, al
        jne kfm_LBB7_124
        mov rdi, qword[rbp - 56]
        mov esi, r14d
        call ft_directory
        test eax, eax
        je kfm_LBB7_124
        and r14d, 4088
        add r14d, 32
        cmp r14d, dword[r13 + 20]
        jne kfm_LBB7_124
        lea r15, [kfm_L_str_118]
        sub ebx, r14d
        jb kfm_LBB7_124
        push 24
        pop rcx
        mov eax, ebx
        xor edx, edx
        div ecx
        cmp dword[rbp - 64], eax
        ja kfm_LBB7_124
        cmp r12d, 3
        lea rax, [kfm_L_str_119]
        lea rsi, [kfm_L_str_120]
        cmove rsi, rax
        lea rdi, [ft_message]
        call ft_append
        mov esi, dword[r13 + 16]
        mov rdi, rax
        call ft_number
        cmp dword[r13 + 16], 1
        lea rcx, [kfm_L_str_121]
        lea rsi, [kfm_L_str_122]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        and qword[status], 0
        push 1
        pop rdi
        call paste_pass
        jmp kfm_LBB7_22
kfm_LBB7_92:
        lea r14, [kfm_L_str_104]
kfm_LBB7_93:
        mov qword[status], r14
        jmp kfm_LBB7_22
kfm_LBB7_94:
        test r15b, 4
        je kfm_LBB7_98
        cmp r14d, 19
        jne kfm_LBB7_98
        cmp dword[rbx + 4096], 0
        je kfm_LBB7_139
        mov edx, dword[rbx + 4100]
        imul rax, rdx, 24
        mov rsi, qword[rbx + rax + 4160]
        mov rdi, rbx
        call reload_at
        jmp kfm_LBB7_22
kfm_LBB7_98:
        test r15b, 4
        je kfm_LBB7_126
        cmp r14d, 78
        je kfm_LBB7_102
        cmp r14d, 74
        je kfm_LBB7_142
        cmp r14d, 30
        jne kfm_LBB7_143
kfm_LBB7_102:
        push 1
kfm_LBB7_103:
        pop rsi
        mov rdi, rbx
        jmp kfm_LBB7_105
kfm_LBB7_106:
        mov rdi, rbx
        mov r14, r8
        call marked_count
        mov rsi, r14
        lea r8, [rbx + 4144]
        xor edi, edi
        xor r14d, r14d
        mov qword[rbp - 88], r15
        mov dword[rbp - 68], eax
        mov qword[rbp - 80], r8
kfm_LBB7_107:
        mov ecx, dword[rbx + 4096]
        cmp r14, rcx
        jae kfm_LBB7_136
        imul rcx, r14, 24
        mov dl, byte[r8 + rcx + 12]
        test dl, 2
        jne kfm_LBB7_122
        test eax, eax
        je kfm_LBB7_111
        test dl, 4
        jne kfm_LBB7_112
        jmp kfm_LBB7_122
kfm_LBB7_111:
        mov edx, dword[rbx + 4100]
        cmp r14, rdx
        jne kfm_LBB7_122
kfm_LBB7_112:
        mov r15, rsi
        add rcx, r8
        mov r12, qword[rcx + 16]
        mov rax, qword[rcx]
        mov qword[rbp - 64], rax
        mov eax, dword[rcx + 8]
        mov dword[rbp - 44], eax
        movzx eax, byte[rcx + 13]
        mov dword[rbp - 56], eax
        mov rdi, r12
        mov esi, 4096
        call ft_name
        test eax, eax
        je kfm_LBB7_140
        mov r13d, eax
        lea rdi, [ft_source]
        mov rsi, qword[rbp - 96]
        mov rdx, r12
        mov ecx, eax
        call ft_join
        test eax, eax
        je kfm_LBB7_140
        mov eax, r13d
        and eax, -8
        lea ecx, [rax + 24]
        mov edx, 1048576
        mov rsi, r15
        sub edx, esi
        cmp ecx, edx
        ja kfm_LBB7_146
        add eax, 8
        mov edi, esi
        mov r15, qword[rbp - 88]
        lea rdx, [r15 + rdi]
        mov r8, qword[rbp - 64]
        mov qword[r15 + rdi], r8
        mov r8d, dword[rbp - 44]
        mov dword[r15 + rdi + 8], r8d
        mov r8d, dword[rbp - 56]
        mov dword[r15 + rdi + 12], r8d
        mov r9d, r13d
        xor edi, edi
kfm_LBB7_116:
        cmp rax, rdi
        je kfm_LBB7_121
        cmp rdi, r9
        jae kfm_LBB7_119
        mov r8b, byte[r12 + rdi]
        jmp kfm_LBB7_120
kfm_LBB7_119:
        xor r8d, r8d
kfm_LBB7_120:
        mov byte[rdx + rdi + 16], r8b
        inc rdi
        jmp kfm_LBB7_116
kfm_LBB7_121:
        add esi, ecx
        mov dword[ft_used], esi
        mov edi, dword[r15 + 16]
        inc edi
        mov dword[r15 + 16], edi
        mov eax, dword[rbp - 68]
        mov r8, qword[rbp - 80]
kfm_LBB7_122:
        inc r14
        jmp kfm_LBB7_107
kfm_LBB7_123:
        lea r15, [kfm_L_str_114]
kfm_LBB7_124:
        mov qword[status], r15
        jmp kfm_LBB7_22
kfm_LBB7_125:
        lea rcx, [kfm_L_str_107]
        jmp kfm_LBB7_147
kfm_LBB7_126:
        mov ecx, r14d
        and ecx, -257
kfm_LBB7_127:
        cmp r14d, 14
        je kfm_LBB7_163
        cmp r14d, 15
        je kfm_LBB7_150
        cmp r14d, 327
        je kfm_LBB7_162
        cmp r14d, 337
        je kfm_LBB7_159
        cmp r14d, 329
        je kfm_LBB7_148
        cmp r14d, 335
        je kfm_LBB7_149
        cmp r14d, 336
        je kfm_LBB7_155
        cmp r14d, 328
        jne kfm_LBB7_151
        push -1
        jmp kfm_LBB7_156
kfm_LBB7_136:
        test edi, edi
        je kfm_LBB7_141
        mov rdi, r15
        call ft_push
        test rax, rax
        je kfm_LBB7_145
        lea rcx, [kfm_L_str_111]
        jmp kfm_LBB7_147
kfm_LBB7_139:
        mov rdi, rbx
        call load_pane
        jmp kfm_LBB7_22
kfm_LBB7_140:
        lea rcx, [kfm_L_str_108]
        jmp kfm_LBB7_147
kfm_LBB7_141:
        lea rcx, [kfm_L_str_110]
        jmp kfm_LBB7_147
kfm_LBB7_142:
        mov rdi, rbx
        xor esi, esi
kfm_LBB7_105:
        call mark_items
        jmp kfm_LBB7_22
kfm_LBB7_143:
        mov ecx, r14d
        and ecx, -257
        cmp ecx, 55
        jne kfm_LBB7_127
        push 2
        jmp kfm_LBB7_103
kfm_LBB7_145:
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea rax, [kfm_L_str_112]
        lea rcx, [kfm_L_str_113]
        cmove rcx, rax
        jmp kfm_LBB7_147
kfm_LBB7_146:
        lea rcx, [kfm_L_str_109]
kfm_LBB7_147:
        mov qword[status], rcx
        jmp kfm_LBB7_22
kfm_LBB7_148:
        mov eax, dword[client_height]
        add eax, -120
        push -10
        jmp kfm_LBB7_160
kfm_LBB7_149:
        mov rdi, rbx
        mov esi, 32768
        jmp kfm_LBB7_158
kfm_LBB7_150:
        xor eax, 1
        mov dword[active], eax
        jmp kfm_LBB7_22
kfm_LBB7_151:
        cmp ecx, 82
        jne kfm_LBB7_165
        call current
        test rax, rax
        je kfm_LBB7_155
        mov cl, byte[rax + 12]
        test cl, 2
        jne kfm_LBB7_155
        xor cl, 4
        mov byte[rax + 12], cl
kfm_LBB7_155:
        push 1
kfm_LBB7_156:
        pop rsi
        mov rdi, rbx
        jmp kfm_LBB7_158
kfm_LBB7_159:
        mov eax, dword[client_height]
        add eax, -120
        push 10
kfm_LBB7_160:
        pop rcx
        cdq
        idiv ecx
        mov rdi, rbx
        mov esi, eax
        jmp kfm_LBB7_158
kfm_LBB7_162:
        mov rdi, rbx
        mov esi, -32768
kfm_LBB7_158:
        call move_selection
        jmp kfm_LBB7_22
kfm_LBB7_163:
        mov rdi, rbx
        call go_parent
        jmp kfm_LBB7_22
kfm_LBB7_164:
        lea r15, [kfm_L_str_116]
        jmp kfm_LBB7_124
kfm_LBB7_165:
        cmp r14d, 28
        je kfm_LBB7_169
        cmp r14d, 59
        je kfm_LBB7_171
        cmp r14d, 62
        je kfm_LBB7_172
        cmp r14d, 61
        jne kfm_LBB7_173
kfm_LBB7_169:
        xor edi, edi
        jmp kfm_LBB7_170
kfm_LBB7_171:
        mov dword[dialog], 1
        jmp kfm_LBB7_22
kfm_LBB7_172:
        push 1
        pop rdi
kfm_LBB7_170:
        call open_item
        jmp kfm_LBB7_22
kfm_LBB7_173:
        cmp r14d, 63
        jne kfm_LBB7_175
        push 5
        jmp kfm_LBB7_185
kfm_LBB7_175:
        cmp r14d, 64
        jne kfm_LBB7_177
        push 6
        jmp kfm_LBB7_185
kfm_LBB7_177:
        push 1
        pop rax
        cmp r14d, 1
        je kfm_LBB7_23
        cmp r14d, 339
        je kfm_LBB7_184
        cmp r14d, 66
        je kfm_LBB7_184
        cmp r14d, 67
        je kfm_LBB7_187
        cmp r14d, 88
        je kfm_LBB7_23
        cmp r14d, 65
        jne kfm_LBB7_22
        push 3
        jmp kfm_LBB7_185
kfm_LBB7_184:
        push 7
kfm_LBB7_185:
        pop rdi
        call begin_action
        jmp kfm_LBB7_22
kfm_LBB7_187:
        test r15b, 15
        jne kfm_LBB7_22
        push 4
        jmp kfm_LBB7_185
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
        je kfm_LBB8_2
        add dword[rbx + 4100], ecx
        mov dword[rbx + 4104], edx
        and qword[last_click], 0
        push 1
        pop rax
kfm_LBB8_2:
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
kfm_LCPI9_0:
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
kfm_LBB9_1:
        cmp r12d, 16
        je kfm_LBB9_42
        mov eax, dword[info+12]
        test eax, eax
        je kfm_LBB9_9
        dec eax
        shl rax, 4
        lea rcx, [info]
        lea r14, [rax + rcx]
        add r14, 24
        mov eax, dword[r14]
        mov byte[rax + r15], 0
        movsxd rdx, dword[r14 + 12]
        test rdx, rdx
        je kfm_LBB9_13
        dec rdx
        mov r8d, 1024
        push 13
        pop rdi
        push 105
        pop rsi
        lea rcx, [read_buffer]
        call native_call
        cmp rax, 1024
        je kfm_LBB9_15
        test rax, rax
        jne kfm_LBB9_7
        cmp dword[r14 + 8], 0
        je kfm_LBB9_8
kfm_LBB9_7:
        mov dword[totals+24], 1
kfm_LBB9_8:
        mov rdi, r14
        call close_info_frame
        jmp kfm_LBB9_19
kfm_LBB9_9:
        mov eax, dword[info+8]
        cmp eax, dword[rbx + 4096]
        je kfm_LBB9_44
        lea ecx, [rax + 1]
        mov dword[info+8], ecx
        imul r14, rax, 24
        mov cl, byte[r13 + r14 + 12]
        test cl, 2
        jne kfm_LBB9_40
        cmp dword[info+4], 0
        je kfm_LBB9_20
        test cl, 4
        jne kfm_LBB9_21
        jmp kfm_LBB9_40
kfm_LBB9_13:
        push 4
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm_LBB9_18
        inc eax
        mov dword[r14 + 12], eax
        mov eax, dword[r14 + 4]
        jmp kfm_LBB9_17
kfm_LBB9_15:
        mov eax, dword[r14 + 8]
        test eax, eax
        je kfm_LBB9_26
        dec eax
kfm_LBB9_17:
        mov dword[r14 + 8], eax
        jmp kfm_LBB9_40
kfm_LBB9_18:
        mov dword[totals+24], 1
kfm_LBB9_19:
        dec dword[info+12]
kfm_LBB9_40:
        inc r12d
        jmp kfm_LBB9_1
kfm_LBB9_20:
        cmp eax, dword[rbx + 4100]
        jne kfm_LBB9_40
kfm_LBB9_21:
        add r14, r13
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm_LBB9_39
        cmp dword[info+4], 0
        jne kfm_LBB9_24
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, r15
        call copy_text
        mov eax, dword[rbx + 4096]
        mov dword[info+8], eax
kfm_LBB9_24:
        test byte[r14 + 12], 1
        jne kfm_LBB9_29
        movaps xmm0, dqword[kfm_LCPI9_0]
        movlps xmm0, qword[r14]
        jmp kfm_LBB9_28
kfm_LBB9_26:
        inc dword[r14 + 4]
        test byte[read_buffer], 16
        jne kfm_LBB9_33
        movaps xmm0, dqword[kfm_LCPI9_0]
        movlps xmm0, qword[read_buffer+8]
kfm_LBB9_28:
        paddq xmm0, dqword[totals]
        movdqa dqword[totals], xmm0
        jmp kfm_LBB9_40
kfm_LBB9_29:
        inc qword[totals+16]
        push -1
        pop rax
        mov edi, eax
kfm_LBB9_30:
        inc edi
        cmp byte[rdi + r15], 0
        jne kfm_LBB9_30
kfm_LBB9_32:
        call push_info
        jmp kfm_LBB9_40
kfm_LBB9_33:
        inc qword[totals+16]
        mov eax, dword[r14]
        lea ecx, [rax + 1]
        cmp ecx, 4095
        ja kfm_LBB9_39
        cmp dword[info+12], 2048
        je kfm_LBB9_39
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
        je kfm_LBB9_37
        mov ecx, eax
        lea rdx, [read_buffer]
        cmp byte[rcx + rdx + 32], 0
        je kfm_LBB9_41
kfm_LBB9_37:
        lea rdi, [rbp - 77]
        lea rsi, [read_buffer+16]
        call alias_name
        mov rdi, qword[rbp - 64]
        mov esi, r14d
        lea rdx, [rbp - 77]
        call copy_text
        test eax, eax
        je kfm_LBB9_39
        mov ecx, eax
        cmp byte[rbp + rcx - 77], 0
        je kfm_LBB9_41
kfm_LBB9_39:
        mov dword[totals+24], 1
        jmp kfm_LBB9_40
kfm_LBB9_41:
        mov rcx, qword[rbp - 56]
        mov byte[rcx + r15], 47
        add eax, dword[rbp - 44]
        mov edi, eax
        jmp kfm_LBB9_32
kfm_LBB9_42:
        call clock_ticks
        mov rcx, rax
        mov rdx, rax
        sub rdx, qword[info+16]
        xor eax, eax
        cmp rdx, 5
        jb kfm_LBB9_46
        mov qword[info+16], rcx
        jmp kfm_LBB9_45
kfm_LBB9_44:
        and dword[info], 0
kfm_LBB9_45:
        push 1
        pop rax
kfm_LBB9_46:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
compare_text:
        push rbp
        mov rbp, rsp
        xor eax, eax
kfm_LBB10_1:
        movzx edx, byte[rdi + rax]
        movzx ecx, byte[rsi + rax]
        test edx, edx
        je kfm_LBB10_2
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
        jne kfm_LBB10_3
        inc rax
        jmp kfm_LBB10_1
kfm_LBB10_2:
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
kfm_LBB10_3:
        lea esi, [rdx - 65]
        lea eax, [rdx + 32]
        cmp sil, 26
        cmovae eax, edx
        cmp r8b, 26
        cmovb ecx, r9d
        sub eax, ecx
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
        ja kfm_LBB11_2
        lea rdx, [kfm_L_str_3]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        add byte[r14], bl
        push 3
        jmp kfm_LBB11_5
kfm_LBB11_2:
        cmp ebx, 15
        ja kfm_LBB11_4
        lea rdx, [kfm_L_str_4]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        add bl, byte[r14 + 4]
        add bl, -6
        mov byte[r14 + 4], bl
        push 6
        jmp kfm_LBB11_5
kfm_LBB11_4:
        lea r15d, [rbx + 1008]
        lea rdx, [kfm_L_str_5]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        shr r15d, 2
        add byte[r14 + 3], r15b
        and bl, 3
        add byte[r14 + 5], bl
        push 7
kfm_LBB11_5:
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
        mov r13, rdi
        lea rdx, [rdi + 4128]
        mov eax, dword[name_blocks]
        shl rax, 3
        xor ecx, ecx
        lea rsi, [name_owner]
kfm_LBB12_1:
        cmp rax, rcx
        je kfm_LBB12_5
        cmp qword[rcx + rsi], rdx
        jne kfm_LBB12_4
        and qword[rcx + rsi], 0
kfm_LBB12_4:
        add rcx, 8
        jmp kfm_LBB12_1
kfm_LBB12_5:
        mov qword[rbp - 48], rdx
        and dword[r13 + 4136], 0
        and qword[r13 + 4120], 0
        and dword[r13 + 4104], 0
        and qword[r13 + 4096], 0
        push 4
        pop rdi
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 64], rax
        test rax, rax
        js kfm_LBB12_45
        mov eax, dword[r13 + 4116]
        cmp byte[r13 + rax], 0
        je kfm_LBB12_8
        mov eax, dword[r13 + 4096]
        lea ecx, [rax + 1]
        mov dword[r13 + 4096], ecx
        imul rax, rax, 24
        mov cl, byte[r13 + rax + 4156]
        and cl, -8
        or cl, 3
        mov byte[r13 + rax + 4156], cl
        mov byte[r13 + rax + 4158], 1
        lea rcx, [kfm_L_str_6]
        mov qword[r13 + rax + 4160], rcx
kfm_LBB12_8:
        lea rax, [r13 + 4144]
        mov qword[rbp - 72], rax
        lea r14, [read_buffer]
        push 13
        pop rbx
        push 105
        pop r15
        mov qword[rbp - 56], r13
kfm_LBB12_9:
        mov r8d, 16384
        mov rdi, rbx
        mov rsi, r15
        mov rdx, qword[rbp - 64]
        mov rcx, r14
        call native_call
        test rax, rax
        jle kfm_LBB12_46
        shr eax, 10
        xor ecx, ecx
        mov qword[rbp - 80], rax
kfm_LBB12_11:
        cmp eax, ecx
        jbe kfm_LBB12_43
        cmp dword[r13 + 4096], 32768
        je kfm_LBB12_13
        mov ecx, ecx
        mov qword[rbp - 88], rcx
        mov rax, rcx
        shl rax, 10
        lea rbx, [r14 + rax]
        cmp byte[rax + r14 + 32], 0
        je kfm_LBB12_16
        add r14, rax
        add r14, 32
        jmp kfm_LBB12_17
kfm_LBB12_16:
        lea rsi, [rbx + 16]
        lea r14, [rbp - 101]
        mov rdi, r14
        call alias_name
kfm_LBB12_17:
        mov rdi, r14
        mov esi, 984
        call ft_length
        cmp eax, 984
        je kfm_LBB12_13
        mov r15d, eax
        inc r15d
        cmp r15d, dword[r13 + 4136]
        jbe kfm_LBB12_19
        mov r12d, dword[name_blocks]
        lea rcx, [name_owner]
        xor eax, eax
        mov rdx, qword[rbp - 48]
kfm_LBB12_21:
        cmp r12, rax
        je kfm_LBB12_25
        cmp qword[rcx], 0
        je kfm_LBB12_24
        inc rax
        add rcx, 8
        jmp kfm_LBB12_21
kfm_LBB12_19:
        mov rax, qword[rbp - 48]
        mov r12, qword[rax]
        jmp kfm_LBB12_29
kfm_LBB12_25:
        cmp r12d, 1024
        je kfm_LBB12_13
        lea edi, [r12 + 1]
        call resize_names
        test eax, eax
        je kfm_LBB12_13
        mov rax, r12
        mov rdx, qword[rbp - 48]
        jmp kfm_LBB12_28
kfm_LBB12_24:
        mov r12d, eax
kfm_LBB12_28:
        lea rcx, [name_owner]
        mov qword[rcx + 8*rax], rdx
        shl r12d, 16
        add r12, qword[name_base]
        mov qword[r13 + 4128], r12
        mov dword[r13 + 4136], 65536
kfm_LBB12_29:
        mov eax, r15d
        xor ecx, ecx
kfm_LBB12_30:
        cmp rax, rcx
        je kfm_LBB12_32
        mov dl, byte[r14 + rcx]
        mov byte[r12 + rcx], dl
        inc rcx
        jmp kfm_LBB12_30
kfm_LBB12_32:
        add qword[r13 + 4128], rax
        sub dword[r13 + 4136], r15d
        test r12, r12
        je kfm_LBB12_13
        mov eax, dword[r13 + 4096]
        lea ecx, [rax + 1]
        mov dword[r13 + 4096], ecx
        imul r15, rax, 24
        mov rdx, qword[rbp - 72]
        mov qword[rdx + r15 + 16], r12
        mov rax, qword[rbx + 8]
        mov qword[rdx + r15], rax
        mov al, byte[rbx]
        mov byte[rdx + r15 + 13], al
        mov ecx, dword[rbx + 28]
        mov dword[rdx + r15 + 8], ecx
        shr al, 4
        and al, 1
        mov cl, byte[rdx + r15 + 12]
        and cl, -8
        or cl, al
        mov byte[rdx + r15 + 12], cl
        test al, al
        jne kfm_LBB12_34
        mov rdi, r12
        call extension
        mov bl, 2
        cmp rax, r12
        je kfm_LBB12_42
        mov r14, rax
        cmp byte[rax], 0
        je kfm_LBB12_42
        mov r12d, dword[icon_count]
        shl r12, 4
        add r12, 16
        xor ecx, ecx
kfm_LBB12_38:
        lea r13, [rcx + 16]
        cmp r12, r13
        je kfm_LBB12_41
        lea rax, [icon_rules]
        mov rsi, qword[rcx + rax]
        mov rdi, r14
        call compare_text
        mov rcx, r13
        test eax, eax
        jne kfm_LBB12_38
        lea rax, [icon_rules]
        mov bl, byte[r13 + rax - 8]
kfm_LBB12_41:
        mov r13, qword[rbp - 56]
        jmp kfm_LBB12_42
kfm_LBB12_34:
        xor ebx, ebx
kfm_LBB12_42:
        add r15, qword[rbp - 72]
        mov byte[r15 + 14], bl
        mov rcx, qword[rbp - 88]
        inc ecx
        lea r14, [read_buffer]
        push 13
        pop rbx
        push 105
        pop r15
        mov rax, qword[rbp - 80]
        jmp kfm_LBB12_11
kfm_LBB12_43:
        cmp dword[r13 + 4124], 0
        je kfm_LBB12_9
        jmp kfm_LBB12_44
kfm_LBB12_13:
        mov dword[r13 + 4124], 1
kfm_LBB12_44:
        push 6
        pop rdi
        mov rsi, qword[rbp - 64]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call trim_names
        mov rdi, r13
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp arrange
kfm_LBB12_45:
        mov dword[r13 + 4120], 1
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp trim_names
kfm_LBB12_46:
        setne al
        movzx eax, al
        mov dword[r13 + 4120], eax
        jmp kfm_LBB12_44
copy_text:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov esi, esi
        dec eax
        dec rsi
        xor ecx, ecx
kfm_LBB13_1:
        cmp esi, ecx
        je kfm_LBB13_2
        mov r8b, byte[rdx + rcx]
        test r8b, r8b
        je kfm_LBB13_5
        mov byte[rdi + rcx], r8b
        inc rcx
        jmp kfm_LBB13_1
kfm_LBB13_2:
        mov ecx, eax
        jmp kfm_LBB13_6
kfm_LBB13_5:
        mov eax, ecx
kfm_LBB13_6:
        mov byte[rdi + rcx], 0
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
kfm_LBB14_1:
        cmp rax, rcx
        je kfm_LBB14_4
        inc rcx
        cmp qword[rdx], 0
        lea rdx, [rdx - 8]
        je kfm_LBB14_1
        mov edi, eax
        sub edi, ecx
        inc edi
kfm_LBB14_4:
        cmp edi, eax
        jae kfm_LBB14_5
        pop rbp
        jmp resize_names
kfm_LBB14_5:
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
kfm_LBB15_1:
        dec r14d
        cmp r14d, -1
        je kfm_LBB15_2
        mov edx, dword[rbx + 4096]
        mov rdi, rbx
        mov esi, r14d
        call sift_down
        jmp kfm_LBB15_1
kfm_LBB15_2:
        mov r14d, dword[rbx + 4096]
        lea r15, [rbx + 4144]
kfm_LBB15_3:
        cmp r14, 1
        jbe kfm_LBB15_6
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
        jmp kfm_LBB15_3
kfm_LBB15_6:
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
        jle kfm_LBB16_2
        add r15, 1581152
        lea rcx, [rax + 1581152]
        mov qword[name_base], rcx
        mov dword[name_blocks], ebx
        mov qword[client_prefix], r15
        add r15, rax
        mov qword[frame], r15
        push 1
        pop r14
kfm_LBB16_2:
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
kfm_LBB17_1:
        cmp rcx, 8
        je kfm_LBB17_4
        mov dl, byte[rsi + rcx]
        cmp dl, 32
        je kfm_LBB17_3
        mov byte[rdi + rcx], dl
        inc rcx
        jmp kfm_LBB17_1
kfm_LBB17_3:
        mov eax, ecx
kfm_LBB17_4:
        cmp byte[rsi + 8], 32
        je kfm_LBB17_10
        mov ecx, eax
        lea rdx, [rdi + rcx]
        inc rdx
        mov byte[rdx - 1], 46
        add eax, 4
        xor r8d, r8d
kfm_LBB17_6:
        cmp r8, 3
        je kfm_LBB17_10
        mov r9b, byte[rsi + r8 + 8]
        cmp r9b, 32
        je kfm_LBB17_9
        mov byte[rdx + r8], r9b
        inc r8
        jmp kfm_LBB17_6
kfm_LBB17_9:
        lea eax, [rcx + r8]
        inc eax
kfm_LBB17_10:
        mov eax, eax
        mov byte[rdi + rax], 0
        pop rbp
        ret
ft_length:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
kfm_LBB18_1:
        cmp rcx, rax
        je kfm_LBB18_4
        cmp byte[rdi + rax], 0
        je kfm_LBB18_5
        inc rax
        jmp kfm_LBB18_1
kfm_LBB18_4:
        mov eax, ecx
kfm_LBB18_5:
        pop rbp
        ret
extension:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
kfm_LBB19_1:
        movzx edx, byte[rax]
        cmp edx, 46
        je kfm_LBB19_4
        test edx, edx
        je kfm_LBB19_3
        jmp kfm_LBB19_5
kfm_LBB19_4:
        lea rcx, [rax + 1]
kfm_LBB19_5:
        inc rax
        jmp kfm_LBB19_1
kfm_LBB19_3:
        test rcx, rcx
        cmovne rax, rcx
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
kfm_LBB20_1:
        lea ebx, [2*r15 + 1]
        cmp ebx, edx
        jae kfm_LBB20_7
        lea r13d, [r15 + r15]
        add r13d, 2
        mov rax, qword[rbp - 56]
        mov r12d, dword[rax + 4108]
        cmp r13d, edx
        jae kfm_LBB20_5
        mov eax, ebx
        imul rdi, rax, 24
        add rdi, r14
        mov eax, r13d
        imul rsi, rax, 24
        add rsi, r14
        mov edx, r12d
        call precedes
        test eax, eax
        je kfm_LBB20_5
        mov ebx, r13d
kfm_LBB20_5:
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
        je kfm_LBB20_7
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
        jmp kfm_LBB20_1
kfm_LBB20_7:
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
        mov r14, rdi
        mov al, byte[rdi + 12]
        mov esi, eax
        shr sil, 1
        and sil, 1
        mov cl, byte[rbx + 12]
        mov edi, ecx
        shr dil, 1
        and dil, 1
        cmp sil, dil
        jne kfm_LBB21_6
        and al, 1
        and cl, 1
        cmp al, cl
        jne kfm_LBB21_6
        cmp edx, 1
        je kfm_LBB21_11
        cmp edx, 3
        je kfm_LBB21_9
        cmp edx, 2
        jne kfm_LBB21_13
        mov rax, qword[rbx]
        cmp qword[r14], rax
        jne kfm_LBB21_10
        jmp kfm_LBB21_13
kfm_LBB21_6:
        seta al
kfm_LBB21_7:
        movzx eax, al
kfm_LBB21_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB21_9:
        mov eax, dword[rbx + 8]
        cmp dword[r14 + 8], eax
        je kfm_LBB21_13
kfm_LBB21_10:
        setb al
        jmp kfm_LBB21_7
kfm_LBB21_11:
        test al, al
        jne kfm_LBB21_13
        mov rdi, qword[r14 + 16]
        call extension
        mov r15, rax
        mov rdi, qword[rbx + 16]
        call extension
        mov rdi, r15
        mov rsi, rax
        call compare_text
        test eax, eax
        jne kfm_LBB21_14
kfm_LBB21_13:
        mov rdi, qword[r14 + 16]
        mov rsi, qword[rbx + 16]
        call compare_text
kfm_LBB21_14:
        shr eax, 31
        jmp kfm_LBB21_8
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
kfm_LBB22_1:
        cmp r9d, ecx
        je kfm_LBB22_6
        mov rdi, qword[frame]
        mov r10d, esi
        mov r11, rdx
kfm_LBB22_3:
        sub r11, 1
        jb kfm_LBB22_4
        movsxd r10, r10d
        mov dword[rdi + 4*r10], r8d
        inc r10d
        jmp kfm_LBB22_3
kfm_LBB22_4:
        inc r9d
        add esi, eax
        jmp kfm_LBB22_1
kfm_LBB22_6:
        pop rbp
        ret
bitmap:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rax, qword[frame]
        mov r9d, dword[client_width]
        mov edx, edx
        imul esi, r9d
        add esi, edi
        xor edi, edi
kfm_LBB23_1:
        mov r10d, esi
        mov r11, rdx
        cmp edi, ecx
        je kfm_LBB23_5
kfm_LBB23_2:
        sub r11, 1
        jb kfm_LBB23_3
        movzx ebx, word[r8]
        movzx r14d, byte[r8 + 2]
        shl r14d, 16
        or r14d, ebx
        movsxd r10, r10d
        mov dword[rax + 4*r10], r14d
        add r8, 3
        inc r10d
        jmp kfm_LBB23_2
kfm_LBB23_3:
        inc edi
        add esi, r9d
        jmp kfm_LBB23_1
kfm_LBB23_5:
        pop rbx
        pop r14
        pop rbp
        ret
drive_at:
        push rbp
        mov rbp, rsp
        mov rax, qword[volume_mask]
kfm_LBB24_1:
        add edi, -1
        jae kfm_LBB24_4
        test rax, rax
        je kfm_LBB24_4
        lea rcx, [rax - 1]
        and rax, rcx
        jmp kfm_LBB24_1
kfm_LBB24_4:
        bsf rcx, rax
        push 54
        pop rax
        cmovne eax, ecx
        pop rbp
        ret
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
        js kfm_LBB25_61
        mov r12d, esi
        lea eax, [r12 + 9]
        cmp eax, dword[client_height]
        jg kfm_LBB25_61
        mov eax, dword[client_width]
        sub eax, dword[rbp - 44]
        jle kfm_LBB25_61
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
kfm_LBB25_4:
        movzx r14d, byte[rdi]
        test r14d, r14d
        je kfm_LBB25_61
        cmp dword[rbp - 48], 0
        jle kfm_LBB25_61
        mov qword[rbp - 56], rdi
        call name_cells
        cmp eax, 2
        jne kfm_LBB25_20
        cmp dword[rbp - 48], 1
        mov rcx, qword[rbp - 56]
        je kfm_LBB25_61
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
        je kfm_LBB25_22
        mov rsi, rax
        mov eax, dword[client_width]
        mov dword[rbp - 60], eax
        imul r12d, eax
        add r12d, dword[rbp - 44]
        xor edi, edi
        xor r10d, r10d
kfm_LBB25_10:
        cmp r10d, 9
        je kfm_LBB25_21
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
kfm_LBB25_12:
        cmp rcx, rax
        jae kfm_LBB25_14
        movzx edx, word[rsi + 2*rcx]
        rol dx, 8
        movzx edx, dx
        or r11d, edx
        inc rcx
        jmp kfm_LBB25_12
kfm_LBB25_14:
        mov r14, qword[frame]
        xor r13d, r13d
        mov r9d, r12d
kfm_LBB25_15:
        cmp r13, 192
        je kfm_LBB25_19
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
        je kfm_LBB25_18
        mov eax, r9d
        mov dword[r14 + 4*rax], ebx
kfm_LBB25_18:
        inc r9d
        add r13, 16
        jmp kfm_LBB25_15
kfm_LBB25_19:
        add rdi, 16
        add r12d, dword[rbp - 60]
        jmp kfm_LBB25_10
kfm_LBB25_20:
        dec dword[rbp - 48]
        mov r10d, dword[rbp - 44]
        mov rdx, qword[rbp - 56]
        jmp kfm_LBB25_23
kfm_LBB25_21:
        add dword[rbp - 44], 12
        mov rdi, qword[rbp - 56]
        add rdi, 3
        mov r12, qword[rbp - 72]
        jmp kfm_LBB25_4
kfm_LBB25_22:
        mov r10d, dword[rbp - 44]
        add r10d, 6
        mov r14b, byte[r13]
        mov rdx, r13
kfm_LBB25_23:
        lea rcx, [rdx + 1]
        movzx eax, r14b
        test al, al
        js kfm_LBB25_25
        mov r13, rcx
        jmp kfm_LBB25_33
kfm_LBB25_25:
        add r14b, 62
        cmp r14b, 30
        jae kfm_LBB25_31
        movzx edi, byte[rcx]
        mov ecx, edi
        and ecx, -64
        cmp ecx, 128
        jne kfm_LBB25_31
        and eax, 31
        shl eax, 6
        add rdx, 2
        and edi, 63
        or edi, eax
        cmp edi, 1040
        jb kfm_LBB25_41
        cmp eax, 1087
        ja kfm_LBB25_41
        mov r13, rdx
        add edi, -912
        jmp kfm_LBB25_30
kfm_LBB25_31:
        cmp byte[rdx + 1], -64
        lea rdx, [rdx + 1]
        jl kfm_LBB25_31
        mov r13, rdx
        push 63
        pop rax
kfm_LBB25_33:
        mov eax, eax
        lea rax, [rax + 8*rax]
        mov ecx, dword[client_width]
        add rax, qword[rbp - 80]
        mov edx, r12d
        imul edx, ecx
        add edx, r10d
        xor esi, esi
kfm_LBB25_34:
        cmp rsi, 9
        je kfm_LBB25_59
        mov rdi, qword[frame]
        xor r8d, r8d
kfm_LBB25_36:
        cmp r8, 5
        je kfm_LBB25_40
        movzx r9d, byte[rax + rsi]
        bt r9d, r8d
        jae kfm_LBB25_39
        lea r9d, [rdx + r8]
        movsxd r9, r9d
        mov dword[rdi + 4*r9], ebx
kfm_LBB25_39:
        inc r8
        jmp kfm_LBB25_36
kfm_LBB25_40:
        inc rsi
        add rdx, rcx
        jmp kfm_LBB25_34
kfm_LBB25_41:
        cmp eax, 1088
        jb kfm_LBB25_44
        cmp edi, 1103
        ja kfm_LBB25_44
        mov r13, rdx
        add edi, -864
kfm_LBB25_30:
        mov eax, edi
        jmp kfm_LBB25_33
kfm_LBB25_44:
        mov r13, rdx
        cmp edi, 1105
        je kfm_LBB25_46
        cmp edi, 1025
        jne kfm_LBB25_47
kfm_LBB25_46:
        xor eax, eax
        cmp edi, 1025
        sete al
        xor eax, 241
        jmp kfm_LBB25_33
kfm_LBB25_47:
        mov r14d, r10d
        call compact_unicode_glyph
        test rax, rax
        je kfm_LBB25_60
        mov rdx, rax
        mov esi, dword[client_width]
        mov edi, r12d
        imul edi, esi
        mov r10d, r14d
        add edi, r14d
        xor r8d, r8d
        xor r9d, r9d
kfm_LBB25_49:
        cmp r9d, 9
        je kfm_LBB25_58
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
        jb kfm_LBB25_52
        or cl, byte[rdx + r10]
kfm_LBB25_52:
        movzx eax, cl
        mov r10, qword[frame]
        xor ecx, ecx
kfm_LBB25_53:
        cmp rcx, 6
        je kfm_LBB25_57
        mov r11d, eax
        shr r11d, cl
        test r11b, 2
        je kfm_LBB25_56
        lea r11d, [rdi + rcx]
        mov dword[r10 + 4*r11], ebx
kfm_LBB25_56:
        inc rcx
        jmp kfm_LBB25_53
kfm_LBB25_57:
        or r8d, eax
        add rdi, rsi
        mov r10d, r14d
        jmp kfm_LBB25_49
kfm_LBB25_58:
        push 63
        pop rax
        test r8d, r8d
        je kfm_LBB25_33
kfm_LBB25_59:
        add r10d, 6
        mov dword[rbp - 44], r10d
        mov rdi, r13
        jmp kfm_LBB25_4
kfm_LBB25_60:
        push 63
        pop rax
        mov r10d, r14d
        jmp kfm_LBB25_33
kfm_LBB25_61:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
paint_pane:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov rcx, qword[panes]
        mov qword[rbp - 48], rcx
        mov eax, edi
        imul rbx, rax, 790576
        lea r13, [rcx + rbx]
        mov r14d, dword[client_width]
        shr r14d, 1
        mov r15d, r14d
        imul r15d, edi
        lea r12d, [r15 + 4]
        lea edx, [r14 - 8]
        mov dword[rbp - 100], edi
        cmp dword[active], edi
        mov r8d, 12312063
        mov eax, 16777215
        cmovne r8d, eax
        push 2
        pop rsi
        push 15
        pop rcx
        mov edi, r12d
        call kfm_box
        lea edi, [r15 + 8]
        mov qword[rbp - 56], r14
        lea eax, [r14 - 16]
        push 6
        pop rcx
        cdq
        idiv ecx
        push 5
        pop rsi
        xor r14d, r14d
        mov edx, eax
        xor ecx, ecx
        mov qword[rbp - 80], r13
        mov r8, r13
        call small
        push 56
        pop r13
        push 60
        pop rdx
        push 12
        pop rcx
        mov qword[rbp - 64], r12
        mov edi, r12d
        mov esi, r13d
        mov r8d, 16777215
        call kfm_box
        mov rax, qword[rbp - 48]
        mov esi, dword[rax + rbx + 4112]
        lea rbx, [rbp - 144]
        mov rdi, rbx
        call volume_path
        lea edi, [r15 + 6]
        push 58
        pop r12
        push 8
        pop rdx
        mov esi, r12d
        xor ecx, ecx
        mov r8, rbx
        call small
        lea edi, [r15 + 54]
        push 10
        pop rdx
        mov esi, r13d
        push 12
        pop rcx
        mov r8d, 6316287
        call kfm_box
        lea edi, [r15 + 56]
        lea r8, [kfm_L_str_12]
        push 1
        pop rdx
        mov esi, r12d
        mov ecx, 16777215
        call small
        mov qword[rbp - 72], r15
        lea eax, [r15 + 7]
        mov dword[rbp - 48], eax
        xor ebx, ebx
kfm_LBB26_1:
        cmp r14, 16
        je kfm_LBB26_2
        mov edi, ebx
        call column_x
        mov r15d, eax
        mov rax, qword[rbp - 64]
        lea r12d, [r15 + rax]
        lea r13, [rbx + 1]
        mov edi, r13d
        call column_x
        sub eax, r15d
        lea edx, [rax - 2]
        mov rax, qword[rbp - 80]
        mov eax, dword[rax + 4108]
        cmp rbx, rax
        mov r8d, 16777215
        mov eax, 13421823
        cmove r8d, eax
        mov edi, r12d
        push 56
        pop rsi
        push 12
        pop rcx
        call kfm_box
        add r15d, dword[rbp - 48]
        lea rax, [sorts.rel]
        movsxd r8, dword[r14 + rax]
        add r8, rax
        mov edi, r15d
        push 58
        pop rsi
        push 4
        pop rdx
        xor ecx, ecx
        call small
        add r14, 4
        mov rbx, r13
        jmp kfm_LBB26_1
kfm_LBB26_2:
        mov r8, qword[rbp - 56]
        add r8d, -22
        mov ecx, dword[client_height]
        add ecx, -120
        mov eax, ecx
        cdq
        push 10
        pop rsi
        idiv esi
        sub ecx, edx
        push 70
        pop rsi
        mov rdi, qword[rbp - 64]
        mov qword[rbp - 56], r8
        mov edx, r8d
        mov r8d, 16777215
        call kfm_box
        call kfm_icons
        mov qword[rbp - 152], rax
        mov r14, qword[rbp - 80]
        mov r12d, dword[r14 + 4104]
        lea rax, [r14 + 4144]
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 72]
        lea ecx, [rax + 5]
        mov dword[rbp - 96], ecx
        lea ecx, [rax + 17]
        mov dword[rbp - 92], ecx
        lea ecx, [rax - 163]
        mov dword[rbp - 88], ecx
        lea ecx, [rax - 125]
        mov dword[rbp - 84], ecx
        add eax, -79
        mov qword[rbp - 72], rax
kfm_LBB26_3:
        mov eax, dword[r14 + 4096]
        mov ebx, dword[client_height]
        cmp r12, rax
        jae kfm_LBB26_21
        mov ecx, dword[r14 + 4104]
        lea eax, [rbx - 120]
        cdq
        push 10
        pop rsi
        idiv esi
        add eax, ecx
        cmp r12, rax
        jae kfm_LBB26_21
        imul r13, r12, 24
        mov rax, qword[rbp - 48]
        test byte[rax + r13 + 12], 4
        mov ebx, 16711680
        mov eax, 0
        cmove ebx, eax
        mov eax, r12d
        sub eax, ecx
        imul r15d, eax, 10
        mov eax, dword[rbp - 100]
        cmp eax, dword[active]
        jne kfm_LBB26_8
        mov eax, dword[r14 + 4100]
        cmp r12, rax
        jne kfm_LBB26_8
        lea esi, [r15 + 70]
        mov rdi, qword[rbp - 64]
        mov rdx, qword[rbp - 56]
        push 10
        pop rcx
        mov r8d, 12312063
        call kfm_box
kfm_LBB26_8:
        mov qword[rbp - 160], r12
        add r13, qword[rbp - 48]
        add r15d, 71
        movzx eax, byte[r13 + 14]
        imul r8, rax, 270
        add r8, qword[rbp - 152]
        mov edi, dword[rbp - 96]
        mov esi, r15d
        push 10
        pop rdx
        push 9
        pop rcx
        call bitmap
        mov eax, dword[client_width]
        shr eax, 1
        add eax, -183
        cdq
        push 6
        pop rcx
        idiv ecx
        mov r8, qword[r13 + 16]
        mov edi, dword[rbp - 92]
        mov esi, r15d
        mov edx, eax
        mov ecx, ebx
        call small
        mov r12d, ebx
        mov bl, byte[r13 + 12]
        test bl, 2
        jne kfm_LBB26_19
        mov r14, qword[r13 + 16]
        mov rdi, r14
        call extension
        mov edi, dword[client_width]
        shr edi, 1
        add edi, dword[rbp - 88]
        cmp rax, r14
        lea rcx, [kfm_L_str_14]
        cmove rax, rcx
        test bl, 1
        lea rcx, [kfm_L_str_13]
        cmovne rax, rcx
        mov esi, r15d
        push 6
        pop rdx
        mov ecx, r12d
        mov r8, rax
        call small
        test byte[r13 + 12], 1
        jne kfm_LBB26_17
        mov rsi, qword[r13]
        xor r14d, r14d
kfm_LBB26_11:
        cmp rsi, 100000
        jb kfm_LBB26_14
        cmp r14d, 5
        ja kfm_LBB26_14
        shr rsi, 10
        inc r14
        jmp kfm_LBB26_11
kfm_LBB26_14:
        lea rdi, [rbp - 144]
        call decimal
        xor eax, eax
kfm_LBB26_15:
        mov ecx, eax
        inc eax
        cmp byte[rbp + rcx - 144], 0
        jne kfm_LBB26_15
        lea rdx, [kfm_L_str_19]
        mov dl, byte[r14 + rdx]
        mov byte[rbp + rcx - 144], dl
        mov eax, eax
        mov byte[rbp + rax - 144], 0
        mov edi, dword[client_width]
        shr edi, 1
        add edi, dword[rbp - 84]
        mov esi, r15d
        push 7
        pop rdx
        mov ecx, r12d
        lea r8, [rbp - 144]
        call small
kfm_LBB26_17:
        mov eax, dword[r13 + 8]
        cmp rax, 65536
        mov r14, qword[rbp - 80]
        jb kfm_LBB26_19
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
        mov byte[rbp - 144], al
        or dl, 48
        mov byte[rbp - 143], dl
        mov dil, 46
        mov byte[rbp - 142], dil
        lea eax, [rcx - 10]
        cmp ecx, 10
        setae dl
        movzx eax, al
        cmovb eax, ecx
        or dl, 48
        mov byte[rbp - 141], dl
        or al, 48
        mov byte[rbp - 140], al
        mov byte[rbp - 139], dil
        lea rdi, [rbp - 138]
        call decimal
        mov edi, dword[client_width]
        shr edi, 1
        add edi, dword[rbp - 72]
        mov esi, r15d
        push 10
        pop rdx
        mov ecx, r12d
        lea r8, [rbp - 144]
        call small
kfm_LBB26_19:
        mov r12, qword[rbp - 160]
        inc r12
        jmp kfm_LBB26_3
kfm_LBB26_21:
        mov rdi, r14
        call pane_track
        mov r14, rax
        mov r15, rdx
        mov r12, qword[rbp - 56]
        mov r13, qword[rbp - 64]
        lea edi, [r12 + r13]
        add ebx, -120
        mov eax, ebx
        cdq
        push 10
        pop rcx
        idiv ecx
        sub ebx, edx
        push 70
        pop rsi
        push 14
        pop rdx
        mov ecx, ebx
        mov r8d, 15658734
        call kfm_box
        lea edi, [r12 + r13]
        inc edi
        mov rsi, r15
        shr rsi, 32
        add esi, 70
        test r15d, r15d
        mov eax, 13421772
        mov r8d, 9474192
        cmove r8d, eax
        push 12
        pop rdx
        mov ecx, r14d
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp kfm_box
decimal:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 10
        pop r8
kfm_LBB27_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rdi + r9], dl
        cmp rsi, 9
        mov rsi, rax
        ja kfm_LBB27_1
        mov eax, ecx
        shr eax, 1
        lea edx, [rcx - 1]
        xor esi, esi
kfm_LBB27_3:
        cmp rax, rsi
        je kfm_LBB27_4
        mov r8b, byte[rdi + rsi]
        mov r9d, edx
        mov r10b, byte[rdi + r9]
        mov byte[rdi + rsi], r10b
        mov byte[rdi + r9], r8b
        inc rsi
        dec edx
        jmp kfm_LBB27_3
kfm_LBB27_4:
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
kfm_LBB28_1:
        cmp rcx, rdx
        je kfm_LBB28_2
        bt dword[rdi + rdx + 4156], 2
        adc eax, 0
        add rdx, 24
        jmp kfm_LBB28_1
kfm_LBB28_2:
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
        ja kfm_LBB29_3
        cmp byte[rdi + 1], -65
        jg kfm_LBB29_3
        xor eax, eax
        cmp byte[rdi + 2], -64
        setl al
        inc eax
kfm_LBB29_3:
        pop rbp
        ret
column_x:
        push rbp
        mov rbp, rsp
        test edi, edi
        je kfm_LBB30_1
        mov eax, dword[client_width]
        shr eax, 1
        cmp edi, 2
        je kfm_LBB30_5
        cmp edi, 1
        jne kfm_LBB30_6
        add eax, -168
        jmp kfm_LBB30_7
kfm_LBB30_5:
        add eax, -130
        jmp kfm_LBB30_7
kfm_LBB30_1:
        push 62
        pop rax
        jmp kfm_LBB30_7
kfm_LBB30_6:
        lea ecx, [rax - 22]
        add eax, -84
        cmp edi, 3
        cmovne eax, ecx
kfm_LBB30_7:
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
        jb kfm_LBB31_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call ft_number
        mov rdi, rax
kfm_LBB31_2:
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
kfm_LBB32_1:
        mov cl, byte[rsi]
        test cl, cl
        je kfm_LBB32_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp kfm_LBB32_1
kfm_LBB32_3:
        mov byte[rax], 0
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
kfm_LBB34_2:
        mov r12b, byte[r15]
        mov r13d, edi
        test r12b, r12b
        je kfm_LBB34_9
        test r14d, r14d
        je kfm_LBB34_9
        mov qword[rbp - 48], rdi
        mov rdi, r15
        call name_cells
        mov rdi, qword[rbp - 48]
        sub r14d, eax
        jb kfm_LBB34_9
        mov byte[rbx + r13], r12b
        lea ecx, [rdi + 1]
        xor eax, eax
kfm_LBB34_6:
        cmp eax, 3
        je kfm_LBB34_1
        mov dl, byte[r15 + rax + 1]
        cmp dl, -65
        jg kfm_LBB34_1
        lea rsi, [rcx + rax]
        mov esi, esi
        mov byte[rbx + rsi], dl
        inc rax
        jmp kfm_LBB34_6
kfm_LBB34_1:
        add edi, eax
        inc edi
        add r15, rax
        inc r15
        jmp kfm_LBB34_2
kfm_LBB34_9:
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
        je kfm_LBB35_2
        lea rax, [kfm_L_str_55]
        ret
kfm_LBB35_2:
        cmp dword[batch+4128], 0
        je kfm_LBB35_5
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        add rax, rcx
        add rax, 16
        ret
kfm_LBB35_5:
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
        jb kfm_LBB36_2
        add edi, -48
        mov ebx, edi
        jmp kfm_LBB36_5
kfm_LBB36_2:
        push -1
        pop rbx
        cmp edi, 5
        ja kfm_LBB36_5
        mov edx, edi
        push 12
        pop rdi
        mov esi, 843337046
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 5
        ja kfm_LBB36_5
        mov ecx, dword[optical_drives]
        bt ecx, eax
        cmovb ebx, eax
kfm_LBB36_5:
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
        je kfm_LBB37_2
kfm_LBB37_1:
        inc eax
        cmp byte[rax + rcx], -64
        jl kfm_LBB37_1
kfm_LBB37_2:
        pop rbp
        ret
close_stream:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp dword[batch+4156], 0
        je kfm_LBB38_2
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
kfm_LBB38_2:
        mov rsi, qword[batch+4168]
        test rsi, rsi
        je kfm_LBB38_6
        test ebx, ebx
        je kfm_LBB38_5
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, qword[batch+4168]
kfm_LBB38_5:
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[batch+4168], 0
        and qword[batch+4144], 0
kfm_LBB38_6:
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
kfm_LBB39_1:
        mov eax, dword[info+12]
        test eax, eax
        je kfm_LBB39_3
        dec eax
        mov dword[info+12], eax
        shl rax, 4
        lea rdi, [rax + rbx]
        add rdi, 24
        call close_info_frame
        jmp kfm_LBB39_1
kfm_LBB39_3:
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
        je kfm_LBB40_2
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm_LBB40_2:
        and dword[rbx + 12], 0
        add rsp, 8
        pop rbx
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
        je kfm_LBB41_13
        cmp edi, 331
        je kfm_LBB41_5
        cmp edi, 333
        je kfm_LBB41_9
        cmp edi, 335
        jne kfm_LBB41_16
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        jmp kfm_LBB41_13
kfm_LBB41_5:
        mov edi, dword[caret]
        test ebx, ebx
        jne kfm_LBB41_8
        mov eax, dword[anchor]
        cmp eax, edi
        jne kfm_LBB41_7
kfm_LBB41_8:
        call prev_char
        jmp kfm_LBB41_13
kfm_LBB41_9:
        mov edi, dword[caret]
        test ebx, ebx
        jne kfm_LBB41_12
        mov eax, dword[anchor]
        cmp eax, edi
        jne kfm_LBB41_11
kfm_LBB41_12:
        call next_char
kfm_LBB41_13:
        mov dword[caret], eax
        test ebx, ebx
        jne kfm_LBB41_15
        mov dword[anchor], eax
kfm_LBB41_15:
        and qword[edit_error], 0
        push 1
        pop rax
kfm_LBB41_16:
        add rsp, 8
        pop rbx
        pop rbp
        ret
kfm_LBB41_7:
        cmova eax, edi
        jmp kfm_LBB41_13
kfm_LBB41_11:
        cmovb eax, edi
        jmp kfm_LBB41_13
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
        jne kfm_LBB42_3
        cmp ebx, 1
        jne kfm_LBB42_8
        lea rdi, [kfm_L_str_83]
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp end_batch
kfm_LBB42_3:
        cmp ebx, 1
        sete al
        cmp r15d, 1
        sete cl
        or cl, al
        je kfm_LBB42_5
        cmp r15d, 8
        je kfm_LBB42_6
        jmp kfm_LBB42_7
kfm_LBB42_5:
        mov eax, r15d
        xor eax, 8
        mov ecx, ebx
        xor ecx, 28
        or ecx, eax
        jne kfm_LBB42_9
kfm_LBB42_6:
        call stop_info
kfm_LBB42_7:
        and dword[dialog], 0
kfm_LBB42_8:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB42_9:
        cmp r15d, 8
        je kfm_LBB42_8
        cmp r15d, 13
        ja kfm_LBB42_42
        mov r14d, esi
        mov eax, 15384
        bt eax, r15d
        jae kfm_LBB42_33
        cmp ebx, 28
        jne kfm_LBB42_27
kfm_LBB42_13:
        cmp r15d, 13
        ja kfm_LBB42_16
        mov eax, 15384
        bt eax, r15d
        jae kfm_LBB42_16
        lea rdi, [prompt]
        mov esi, 4096
        call ft_name
        test eax, eax
        je kfm_LBB42_40
kfm_LBB42_16:
        and dword[dialog], 0
        cmp r15d, 9
        je kfm_LBB42_43
        cmp r15d, 10
        jne kfm_LBB42_44
        mov eax, dword[active]
        imul rbx, rax, 790576
        add rbx, qword[panes]
        call current
        test rax, rax
        je kfm_LBB42_41
        mov r14, rax
        test byte[rax + 12], 2
        jne kfm_LBB42_41
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm_LBB42_41
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je kfm_LBB42_41
        mov rdi, qword[r14 + 16]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je kfm_LBB42_8
        mov rdi, r14
        call source_matches
        test eax, eax
        je kfm_LBB42_113
        lea rdi, [dest_path]
        lea rsi, [rbp - 112]
        call ft_stat
        cmp rax, -3
        jne kfm_LBB42_114
        mov rcx, qword[media_generation]
        lea rsi, [source_path]
        lea rdx, [dest_path]
        push 3
        pop rdi
        call kfm_mutate
        test rax, rax
        je kfm_LBB42_117
        cmp rax, -4
        lea rax, [kfm_L_str_85]
        lea r12, [kfm_L_str_102]
        jmp kfm_LBB42_115
kfm_LBB42_27:
        and qword[edit_error], 0
        mov edi, ebx
        xor esi, esi
        call move_editor
        test eax, eax
        jne kfm_LBB42_8
        cmp ebx, 339
        je kfm_LBB42_30
        cmp ebx, 14
        jne kfm_LBB42_61
kfm_LBB42_30:
        mov edi, dword[caret]
        cmp edi, dword[anchor]
        jne kfm_LBB42_74
        cmp ebx, 14
        jne kfm_LBB42_72
        call prev_char
        jmp kfm_LBB42_73
kfm_LBB42_33:
        cmp r15d, 2
        jne kfm_LBB42_42
        cmp ebx, 328
        je kfm_LBB42_36
        cmp ebx, 336
        jne kfm_LBB42_65
kfm_LBB42_36:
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
kfm_LBB42_37:
        dec edx
        je kfm_LBB42_39
        add ecx, eax
        cmovs ecx, esi
        cmp ecx, 54
        cmovge ecx, edi
        mov dword[volume_choice], ecx
        bt r15, rcx
        jae kfm_LBB42_37
kfm_LBB42_39:
        call reveal_disk
        jmp kfm_LBB42_66
kfm_LBB42_40:
        and dword[dialog], 0
kfm_LBB42_41:
        lea rax, [kfm_L_str_84]
        mov qword[status], rax
        jmp kfm_LBB42_8
kfm_LBB42_42:
        cmp ebx, 28
        jne kfm_LBB42_8
        jmp kfm_LBB42_13
kfm_LBB42_43:
        xor edi, edi
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp paste_pass
kfm_LBB42_44:
        lea eax, [r15 - 3]
        cmp eax, 1
        ja kfm_LBB42_47
        mov eax, dword[active]
        imul rbx, rax, 790576
        add rbx, qword[panes]
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je kfm_LBB42_96
        xor eax, eax
        cmp r15d, 4
        sete al
        lea edi, [4*rax + 1]
        mov rcx, qword[media_generation]
        lea rsi, [dest_path]
        xor edx, edx
        call kfm_mutate
        jmp kfm_LBB42_97
kfm_LBB42_47:
        mov eax, dword[active]
        imul rbx, rax, 790576
        add rbx, qword[panes]
        xor eax, eax
        lea r12, [start_batch.selected_rows]
        mov qword[batch+16], r12
        mov r14b, 1
        cmp r15d, 13
        sete al
        mov dword[copy_here], eax
        push 11
        pop r13
        cmovne r13d, r15d
        je kfm_LBB42_49
        mov rdi, rbx
        call marked_count
        test eax, eax
        sete r14b
kfm_LBB42_49:
        and dword[batch+12], 0
        and qword[batch+4], 0
        mov byte[batch+32], 0
        lea eax, [r13 - 11]
        cmp eax, 1
        ja kfm_LBB42_51
        lea rdi, [batch+32]
        lea rdx, [prompt]
        mov esi, 4096
        call copy_text
        xor r15d, r15d
        cmp r13d, 11
        setne r15b
        add r15d, 5
        mov r12, qword[batch+16]
kfm_LBB42_51:
        mov dword[batch], r15d
        and qword[batch+4128], 0
        and dword[batch+4160], 0
        and dword[batch+4152], 0
        mov rax, qword[media_generation]
        mov qword[batch+4176], rax
        lea rax, [rbx + 4156]
        xor ecx, ecx
kfm_LBB42_52:
        mov edx, dword[rbx + 4096]
        cmp rcx, rdx
        jae kfm_LBB42_59
        mov dl, byte[rax]
        test dl, 2
        jne kfm_LBB42_58
        test r14b, r14b
        je kfm_LBB42_56
        mov edx, dword[rbx + 4100]
        cmp rcx, rdx
        je kfm_LBB42_57
        jmp kfm_LBB42_58
kfm_LBB42_56:
        test dl, 4
        je kfm_LBB42_58
kfm_LBB42_57:
        mov edx, dword[batch+4]
        lea esi, [rdx + 1]
        mov dword[batch+4], esi
        mov dword[r12 + 4*rdx], ecx
kfm_LBB42_58:
        inc rcx
        add rax, 24
        jmp kfm_LBB42_52
kfm_LBB42_59:
        cmp dword[batch+4], 0
        je kfm_LBB42_8
        mov dword[dialog], 14
        call clock_ticks
        mov qword[batch+4184], rax
        jmp kfm_LBB42_8
kfm_LBB42_61:
        lea eax, [r14 - 32]
        cmp eax, 1114080
        setb al
        lea ecx, [r14 - 57344]
        cmp ecx, -2048
        setb cl
        and cl, al
        cmp cl, 1
        jne kfm_LBB42_8
        cmp r14d, 128
        jae kfm_LBB42_101
        push 1
        jmp kfm_LBB42_64
kfm_LBB42_65:
        mov r15, qword[disk_choices]
kfm_LBB42_66:
        test r15, r15
        je kfm_LBB42_77
        lea eax, [rbx - 327]
        ror eax, 1
        cmp eax, 5
        ja kfm_LBB42_77
        push 51
        pop rcx
        bt ecx, eax
        jae kfm_LBB42_77
        cmp ebx, 329
        je kfm_LBB42_71
        cmp ebx, 327
        jne kfm_LBB42_75
kfm_LBB42_71:
        bsf rax, r15
        jmp kfm_LBB42_76
kfm_LBB42_72:
        call next_char
kfm_LBB42_73:
        mov dword[anchor], eax
kfm_LBB42_74:
        lea rdi, [kfm_L_str_14]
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
kfm_LBB42_75:
        bsr rax, r15
kfm_LBB42_76:
        mov dword[volume_choice], eax
        call reveal_disk
kfm_LBB42_77:
        add r14d, -48
        cmp r14d, 5
        ja kfm_LBB42_80
        mov rax, qword[volume_mask]
        bt rax, r14
        jae kfm_LBB42_80
        mov dword[volume_choice], r14d
        call reveal_disk
kfm_LBB42_80:
        cmp ebx, 28
        jne kfm_LBB42_90
        mov r14d, dword[volume_choice]
        bt r15, r14
        jae kfm_LBB42_8
        cmp r14d, 48
        jb kfm_LBB42_88
        push 2
        pop r12
        mov edi, r14d
        call optical_drive
        mov r15d, eax
        call refresh_disk_choices
        xor r14d, r14d
        lea r13, [kfm_L_str_96]
kfm_LBB42_84:
        cmp r14, 6
        je kfm_LBB42_89
        mov rax, qword[volume_mask]
        bt rax, r14
        jae kfm_LBB42_87
        mov edi, r14d
        call optical_drive
        cmp eax, r15d
        je kfm_LBB42_88
kfm_LBB42_87:
        inc r14
        jmp kfm_LBB42_84
kfm_LBB42_88:
        mov eax, dword[dialog_pane]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        mov esi, r14d
        call set_volume
        mov eax, dword[dialog_pane]
        mov dword[active], eax
        xor r13d, r13d
        xor r12d, r12d
kfm_LBB42_89:
        mov qword[status], r13
        mov dword[dialog], r12d
kfm_LBB42_90:
        cmp ebx, 339
        je kfm_LBB42_93
        cmp ebx, 338
        jne kfm_LBB42_8
        push 2
        jmp kfm_LBB42_94
kfm_LBB42_93:
        push 1
kfm_LBB42_94:
        pop rdi
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp change_tray
kfm_LBB42_96:
        push -1
        pop rax
kfm_LBB42_97:
        cmp r15d, 4
        jne kfm_LBB42_99
        test rax, rax
        lea rcx, [kfm_L_str_87]
        lea rdx, [kfm_L_str_86]
        cmove rdx, rcx
        cmp rax, -4
        lea rcx, [kfm_L_str_85]
        cmovne rcx, rdx
        mov qword[status], rcx
        test rax, rax
        jne kfm_LBB42_8
        jmp kfm_LBB42_100
kfm_LBB42_99:
        test rax, rax
        lea rax, [kfm_L_str_89]
        lea rcx, [kfm_L_str_88]
        cmove rcx, rax
        mov qword[status], rcx
kfm_LBB42_100:
        mov rdi, rbx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp load_pane
kfm_LBB42_101:
        cmp r14d, 2048
        jae kfm_LBB42_103
        push 2
kfm_LBB42_64:
        pop rax
        jmp kfm_LBB42_104
kfm_LBB42_103:
        cmp r14d, 65536
        push 4
        pop rax
        sbb eax, 0
kfm_LBB42_104:
        mov esi, eax
        mov rax, rsi
kfm_LBB42_105:
        cmp rax, 1
        jbe kfm_LBB42_107
        mov ecx, r14d
        and cl, 63
        or cl, -128
        mov byte[rbp + rax - 113], cl
        dec rax
        shr r14d, 6
        jmp kfm_LBB42_105
kfm_LBB42_107:
        cmp rsi, 1
        je kfm_LBB42_110
        cmp esi, 2
        jne kfm_LBB42_111
        mov eax, 192
        jmp kfm_LBB42_112
kfm_LBB42_110:
        xor eax, eax
        jmp kfm_LBB42_112
kfm_LBB42_111:
        xor eax, eax
        cmp esi, 3
        setne al
        or eax, 14
        shl eax, 4
kfm_LBB42_112:
        or eax, r14d
        lea rdi, [rbp - 112]
        mov byte[rdi], al
        xor edx, edx
        call replace_text
        jmp kfm_LBB42_8
kfm_LBB42_113:
        lea r12, [kfm_L_str_100]
        jmp kfm_LBB42_116
kfm_LBB42_114:
        test rax, rax
        lea rax, [kfm_L_str_85]
        lea r12, [kfm_L_str_101]
kfm_LBB42_115:
        cmove r12, rax
kfm_LBB42_116:
        mov qword[status], r12
        jmp kfm_LBB42_8
kfm_LBB42_117:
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
        jne kfm_LBB42_119
        mov rdi, r14
        call load_pane
kfm_LBB42_119:
        mov r13d, dword[rbx + 4096]
        lea r15, [rbx + 4160]
        xor r14d, r14d
        lea r12, [kfm_L_str_103]
kfm_LBB42_120:
        cmp r13, r14
        je kfm_LBB42_116
        mov rdi, qword[r15]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je kfm_LBB42_123
        inc r14
        add r15, 24
        jmp kfm_LBB42_120
kfm_LBB42_123:
        mov rdi, rbx
        mov esi, r14d
        call move_selection
        jmp kfm_LBB42_116
current:
        push rbp
        mov rbp, rsp
        mov rax, qword[panes]
        mov ecx, dword[active]
        imul rcx, rcx, 790576
        cmp dword[rax + rcx + 4096], 0
        je kfm_LBB43_1
        add rax, rcx
        mov ecx, dword[rax + 4100]
        imul rcx, rcx, 24
        add rax, rcx
        add rax, 4144
        jmp kfm_LBB43_3
kfm_LBB43_1:
        xor eax, eax
kfm_LBB43_3:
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
kfm_LBB44_1:
        cmp rax, rcx
        je kfm_LBB44_3
        mov sil, byte[r14 + rcx]
        mov byte[rcx + rdx], sil
        inc rcx
        jmp kfm_LBB44_1
kfm_LBB44_3:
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
sort_pane:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov dword[rdi + 4108], esi
        cmp dword[rdi + 4096], 0
        je kfm_LBB46_5
        mov rbx, rdi
        mov eax, dword[rdi + 4100]
        imul rax, rax, 24
        mov r14, qword[rdi + rax + 4160]
        call arrange
        mov eax, dword[rbx + 4096]
        lea rdx, [rbx + 4160]
        xor ecx, ecx
kfm_LBB46_2:
        cmp rax, rcx
        je kfm_LBB46_5
        cmp qword[rdx], r14
        je kfm_LBB46_6
        inc rcx
        add rdx, 24
        jmp kfm_LBB46_2
kfm_LBB46_5:
        pop rbx
        pop r14
        pop rbp
        ret
kfm_LBB46_6:
        mov dword[rbx + 4100], ecx
        mov rdi, rbx
        xor esi, esi
        pop rbx
        pop r14
        pop rbp
        jmp move_selection
mark_items:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 4096]
        add rdi, 4156
        xor ecx, ecx
kfm_LBB47_1:
        cmp rcx, rax
        jae kfm_LBB47_5
        mov dl, byte[rdi]
        test dl, 2
        jne kfm_LBB47_4
        xor r8d, r8d
        test dl, 4
        sete r8b
        cmp esi, 2
        cmovne r8d, esi
        shl r8b, 2
        and dl, -7
        or dl, r8b
        mov byte[rdi], dl
kfm_LBB47_4:
        inc rcx
        add rdi, 24
        jmp kfm_LBB47_1
kfm_LBB47_5:
        pop rbp
        ret
go_parent:
        mov eax, dword[rdi + 4116]
        cmp byte[rdi + rax], 0
        je kfm_LBB48_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        xor r15d, r15d
kfm_LBB48_2:
        mov ecx, r15d
        inc r15d
        cmp byte[rbx + rcx], 0
        jne kfm_LBB48_2
        lea edx, [r15 - 1]
        cmp eax, edx
        cmovb edx, eax
kfm_LBB48_4:
        cmp rcx, rax
        jbe kfm_LBB48_5
        dec r15d
        cmp byte[rbx + rcx - 1], 47
        lea rcx, [rcx - 1]
        jne kfm_LBB48_4
        jmp kfm_LBB48_7
kfm_LBB48_8:
        ret
kfm_LBB48_5:
        mov r15d, edx
kfm_LBB48_7:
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
        je kfm_LBB49_11
        mov r14, rax
        test ebx, ebx
        sete cl
        mov al, byte[rax + 12]
        test al, 1
        sete dl
        or dl, cl
        cmp dl, 1
        jne kfm_LBB49_11
        mov ecx, dword[active]
        imul r15, rcx, 790576
        add r15, qword[panes]
        test al, 2
        jne kfm_LBB49_12
        mov rdi, r15
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm_LBB49_4
        test byte[r14 + 12], 1
        jne kfm_LBB49_13
        test ebx, ebx
        jne kfm_LBB49_8
        lea rdi, [source_path]
        call kfm_open
        test rax, rax
        jns kfm_LBB49_11
kfm_LBB49_8:
        lea rdx, [kfm_L_str_123]
        lea rcx, [source_path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns kfm_LBB49_11
        lea rax, [kfm_L_str_124]
        jmp kfm_LBB49_10
kfm_LBB49_12:
        mov rdi, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp go_parent
kfm_LBB49_4:
        lea rax, [kfm_L_str_104]
kfm_LBB49_10:
        mov qword[status], rax
kfm_LBB49_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB49_13:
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
        ja kfm_LBB50_3
        lea rsi, [kfm_L_str_14]
        mov edi, ebx
kfm_LBB50_2:
        pop rbx
        pop r14
        pop rbp
        jmp begin_name
kfm_LBB50_3:
        call current
        mov r14, rax
        mov eax, dword[active]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        call marked_count
        test eax, eax
        je kfm_LBB50_5
        mov dword[dialog], ebx
kfm_LBB50_10:
        pop rbx
        pop r14
        pop rbp
        ret
kfm_LBB50_5:
        test r14, r14
        je kfm_LBB50_10
        test byte[r14 + 12], 2
        jne kfm_LBB50_10
        lea eax, [rbx - 5]
        cmp eax, 1
        ja kfm_LBB50_9
        xor edi, edi
        cmp ebx, 5
        setne dil
        add edi, 11
        mov rsi, qword[r14 + 16]
        jmp kfm_LBB50_2
kfm_LBB50_9:
        mov dword[dialog], 7
        jmp kfm_LBB50_10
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
        jbe kfm_LBB51_1
        test r12d, r12d
        setne r10b
        mov r9b, byte[single_component]
        and r10b, r9b
        xor r11d, r11d
        mov r12, 35184372090881
kfm_LBB51_3:
        cmp rsi, r11
        je kfm_LBB51_12
        movzx r13d, byte[rbx + r11]
        cmp r13d, 32
        jb kfm_LBB51_9
        cmp r13b, 127
        je kfm_LBB51_9
        test r10b, r10b
        je kfm_LBB51_11
        add r13d, -47
        cmp r13d, 45
        ja kfm_LBB51_11
        bt r12, r13
        jb kfm_LBB51_9
kfm_LBB51_11:
        inc r11
        jmp kfm_LBB51_3
kfm_LBB51_1:
        lea rax, [kfm_L_str_80]
        jmp kfm_LBB51_10
kfm_LBB51_9:
        lea rcx, [kfm_L_str_81]
        lea rax, [kfm_L_str_82]
        test r9b, 1
        cmovne rax, rcx
        jmp kfm_LBB51_10
kfm_LBB51_12:
        lea r9d, [rdx + r15]
        cmp r9d, r8d
        jbe kfm_LBB51_16
        lea r10d, [rax + 1]
        mov r11d, r8d
        add r15d, eax
        add r15d, edx
        sub r15d, r8d
kfm_LBB51_14:
        cmp r10, r11
        jbe kfm_LBB51_17
        mov al, byte[r10 + r14 - 1]
        dec r10
        mov r8d, r15d
        mov byte[r8 + r14], al
        dec r15d
        jmp kfm_LBB51_14
kfm_LBB51_16:
        jae kfm_LBB51_17
        mov r10d, r9d
kfm_LBB51_23:
        cmp r8d, eax
        ja kfm_LBB51_17
        mov r11d, r8d
        mov r11b, byte[r11 + r14]
        mov r15d, r10d
        mov byte[r15 + r14], r11b
        inc r8d
        inc r10d
        jmp kfm_LBB51_23
kfm_LBB51_17:
        cmp rdi, rcx
        cmovb rcx, rdi
        xor eax, eax
kfm_LBB51_18:
        cmp rsi, rax
        je kfm_LBB51_19
        mov dil, byte[rbx + rax]
        lea r8d, [rcx + rax]
        mov byte[r8 + r14], dil
        inc rax
        jmp kfm_LBB51_18
kfm_LBB51_19:
        cmp dword[view_start], edx
        jbe kfm_LBB51_21
        mov dword[view_start], edx
kfm_LBB51_21:
        mov dword[anchor], r9d
        mov dword[caret], r9d
        xor eax, eax
kfm_LBB51_10:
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
        je kfm_LBB52_1
        mov eax, edi
        mov ecx, edi
        dec rcx
        lea rdx, [prompt]
kfm_LBB52_3:
        test ecx, ecx
        je kfm_LBB52_1
        mov esi, ecx
        dec rcx
        dec eax
        cmp byte[rsi + rdx], -64
        jl kfm_LBB52_3
        jmp kfm_LBB52_5
kfm_LBB52_1:
        xor eax, eax
kfm_LBB52_5:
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
        je kfm_LBB53_2
        mov ebx, dword[batch+8]
kfm_LBB53_2:
        test r14, r14
        setne r12b
        lea rsi, [kfm_L_str_90]
        cmovne rsi, r14
        lea r15, [batch_message]
        mov rdi, r15
        call ft_append
        lea rsi, [kfm_L_str_36]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        lea rsi, [kfm_L_str_37]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+4]
        mov rdi, rax
        call ft_number
        lea rsi, [kfm_L_str_91]
        mov rdi, rax
        call ft_append
        and dword[dialog], 0
        mov qword[status], r15
        mov eax, dword[batch+4128]
        test eax, eax
        sete cl
        or cl, r12b
        je kfm_LBB53_3
        test eax, eax
        sete cl
        mov eax, dword[batch+4152]
        mov edx, eax
        or edx, ebx
        setne dl
        or dl, cl
        jne kfm_LBB53_9
        mov qword[status], r14
        xor eax, eax
        jmp kfm_LBB53_9
kfm_LBB53_3:
        cmp dword[batch], 6
        jne kfm_LBB53_4
        mov rdi, qword[ft_seen]
        call ft_pop_at
        cmp dword[batch], 6
        lea rax, [kfm_L_str_92]
        lea rsi, [kfm_L_str_93]
        cmove rsi, rax
        jmp kfm_LBB53_6
kfm_LBB53_4:
        lea rsi, [kfm_L_str_93]
kfm_LBB53_6:
        lea rdi, [batch_message]
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        cmp ebx, 1
        lea rcx, [kfm_L_str_94]
        lea rsi, [kfm_L_str_95]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        mov eax, dword[batch+4152]
kfm_LBB53_9:
        or ebx, eax
        je kfm_LBB53_10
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
kfm_LBB53_10:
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
kfm_LBB54_1:
        cmp rcx, rsi
        je kfm_LBB54_2
        bt rdx, rsi
        adc eax, 0
        inc rsi
        jmp kfm_LBB54_1
kfm_LBB54_2:
        mov ecx, dword[volume_scroll]
        cmp eax, ecx
        jb kfm_LBB54_5
        add ecx, 5
        cmp eax, ecx
        jb kfm_LBB54_6
        add eax, -4
kfm_LBB54_5:
        mov dword[volume_scroll], eax
kfm_LBB54_6:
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
        js kfm_LBB55_5
        mov edx, ebx
        mov ecx, eax
        push 13
        pop rdi
        push 75
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        je kfm_LBB55_3
        lea rax, [kfm_L_str_99]
        jmp kfm_LBB55_4
kfm_LBB55_3:
        call refresh_disk_choices
        mov dword[dialog], 2
        cmp ebx, 2
        lea rcx, [kfm_L_str_97]
        lea rax, [kfm_L_str_98]
        cmove rax, rcx
kfm_LBB55_4:
        mov qword[status], rax
kfm_LBB55_5:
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
        je kfm_LBB56_1
kfm_LBB56_11:
        mov eax, ecx
        pop rbx
        pop r14
        pop rbp
        ret
kfm_LBB56_1:
        cmp byte[rbx], 46
        jne kfm_LBB56_5
        cmp eax, 1
        je kfm_LBB56_11
        cmp eax, 2
        jne kfm_LBB56_5
        cmp byte[rbx + 1], 46
        je kfm_LBB56_11
kfm_LBB56_5:
        mov edx, eax
        xor esi, esi
        mov rdi, 35184372090881
kfm_LBB56_6:
        cmp rdx, rsi
        je kfm_LBB56_7
        movzx r8d, byte[rbx + rsi]
        xor ecx, ecx
        lea r9d, [r8 - 47]
        cmp r9d, 45
        ja kfm_LBB56_10
        bt rdi, r9
        jb kfm_LBB56_11
kfm_LBB56_10:
        inc rsi
        cmp r8b, 31
        ja kfm_LBB56_6
        jmp kfm_LBB56_11
kfm_LBB56_7:
        mov ecx, eax
        jmp kfm_LBB56_11
paste_pass:
        push rbp
        mov rbp, rsp
        mov byte[batch+32], 0
        mov dword[batch+4128], 1
        mov dword[batch+4132], edi
        mov rax, qword[transfer]
        mov ecx, dword[rax + 16]
        mov dword[batch+4], ecx
        mov ecx, dword[rax + 20]
        mov dword[batch+4136], ecx
        and qword[batch+8], 0
        xor ecx, ecx
        cmp dword[rax + 4], 3
        sete cl
        add ecx, 5
        mov dword[batch], ecx
        and dword[batch+4160], 0
        and dword[batch+4152], 0
        mov rax, qword[rax + 8]
        mov qword[batch+4176], rax
        call clock_ticks
        mov qword[batch+4184], rax
        mov dword[dialog], 14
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
        jb kfm_LBB58_5
        mov ecx, eax
        cmp byte[r15 + rcx - 1], 47
        je kfm_LBB58_3
        inc eax
        mov byte[r15 + rcx], 47
        mov rcx, rax
kfm_LBB58_3:
        add r15, rcx
        mov esi, 4096
        sub esi, eax
        mov rdi, r15
        mov rdx, rbx
        call copy_text
        test eax, eax
        je kfm_LBB58_5
        mov eax, eax
        xor r14d, r14d
        cmp byte[rbx + rax], 0
        sete r14b
kfm_LBB58_5:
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
item_path:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov rdx, qword[rsi + 16]
        lea rdi, [source_path]
        mov rsi, rax
        pop rbp
        jmp child_path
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
        jne kfm_LBB61_4
        mov rcx, qword[rbp - 80]
        cmp rcx, qword[rbx]
        jne kfm_LBB61_4
        movzx ecx, byte[rbx + 13]
        cmp qword[rbp - 72], rcx
        jne kfm_LBB61_4
        mov ecx, dword[rbx + 8]
        xor eax, eax
        cmp ecx, dword[rbp - 64]
        sete al
kfm_LBB61_4:
        add rsp, 72
        pop rbx
        pop rbp
        ret
ft_directory:
        xor eax, eax
        mov ecx, 0
        cmp esi, 3
        jb kfm_LBB62_3
        mov dl, byte[rdi]
        add dl, -48
        mov ecx, 0
        cmp dl, 9
        ja kfm_LBB62_3
        xor ecx, ecx
        cmp byte[rdi + 1], 58
        sete cl
        add ecx, ecx
kfm_LBB62_3:
        mov edx, ecx
        cmp byte[rdi + rdx], 47
        jne kfm_LBB62_21
        push rbp
        mov rbp, rsp
        push rbx
        mov edx, esi
        push 1
        pop r8
kfm_LBB62_5:
        mov r9d, ecx
        lea r10d, [r9 + 1]
        cmp r10d, esi
        jae kfm_LBB62_6
        mov r11d, r10d
        mov rcx, r11
kfm_LBB62_8:
        cmp rdx, rcx
        je kfm_LBB62_14
        movzx ebx, byte[rdi + rcx]
        cmp ebx, 47
        je kfm_LBB62_15
        cmp ebx, 58
        je kfm_LBB62_20
        cmp ebx, 92
        je kfm_LBB62_20
        cmp bl, 32
        jb kfm_LBB62_20
        inc rcx
        jmp kfm_LBB62_8
kfm_LBB62_14:
        mov ecx, edx
kfm_LBB62_15:
        mov ebx, ecx
        sub ebx, r10d
        je kfm_LBB62_20
        cmp byte[rdi + r11], 46
        jne kfm_LBB62_5
        cmp ebx, 2
        je kfm_LBB62_19
        cmp ebx, 1
        jne kfm_LBB62_5
        jmp kfm_LBB62_20
kfm_LBB62_19:
        add r9d, 2
        cmp byte[rdi + r9], 46
        jne kfm_LBB62_5
        jmp kfm_LBB62_20
kfm_LBB62_6:
        mov eax, r8d
kfm_LBB62_20:
        pop rbx
        pop rbp
kfm_LBB62_21:
        ret
ft_allocate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        cmp qword[transfer], 0
        jne kfm_LBB63_4
        mov edi, 1048576
        call ft_workspace
        test rax, rax
        jle kfm_LBB63_2
        mov qword[transfer], rax
        jmp kfm_LBB63_4
kfm_LBB63_2:
        xor ebx, ebx
kfm_LBB63_4:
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
        jb kfm_LBB64_1
        mov ecx, eax
        xor edx, edx
kfm_LBB64_4:
        cmp rcx, rdx
        je kfm_LBB64_5
        mov sil, byte[r12 + rdx]
        mov byte[r15 + rdx], sil
        inc rdx
        jmp kfm_LBB64_4
kfm_LBB64_5:
        cmp byte[r15 + rcx - 1], 47
        je kfm_LBB64_7
        inc eax
        mov byte[r15 + rcx], 47
kfm_LBB64_7:
        lea ecx, [rax + rbx]
        cmp ecx, 4095
        jbe kfm_LBB64_8
kfm_LBB64_1:
        xor eax, eax
kfm_LBB64_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB64_8:
        inc ebx
        mov ecx, eax
        xor edx, edx
        push 1
        pop rax
kfm_LBB64_9:
        cmp rbx, rdx
        je kfm_LBB64_2
        mov sil, byte[r14 + rdx]
        lea edi, [rcx + rdx]
        mov byte[r15 + rdi], sil
        inc rdx
        jmp kfm_LBB64_9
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
kfm_LBB65_1:
        cmp eax, ecx
        je kfm_LBB65_7
        mov edx, eax
        imul rdx, rdx, 24
        mov rdx, qword[r14 + rdx + 4160]
        xor esi, esi
kfm_LBB65_3:
        mov r8d, esi
        mov dil, byte[r8 + r15]
        mov r8b, byte[rdx + r8]
        test dil, dil
        je kfm_LBB65_5
        inc esi
        cmp r8b, dil
        je kfm_LBB65_3
kfm_LBB65_5:
        cmp r8b, dil
        je kfm_LBB65_6
        inc eax
        jmp kfm_LBB65_1
kfm_LBB65_6:
        mov ebx, eax
kfm_LBB65_7:
        mov rdi, r14
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp move_selection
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
        jb kfm_LBB67_2
        mov qword[batch+4184], rax
        push 1
        pop rcx
kfm_LBB67_2:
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
        jb kfm_LBB68_2
        add eax, -8
        shl rax, 4
        lea rdi, [rax + r14]
        add rdi, 24
        call close_info_frame
        mov eax, dword[info+12]
kfm_LBB68_2:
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
kfm_L_str:
        db 47,75,79,76,73,66,82,73,79,83,47,85,84,73,76,83,47,75,70,77,47,75,70,77,46,73,78,73,0
kfm_L_str_1:
        db 60,62,105,99,111,110,115,95,97,115,115,111,99,105,97,116,105,111,110,115,0
kfm_L_str_2:
        db 60,62,101,110,100,0
kfm_L_str_3:
        db 48,58,47,0
kfm_L_str_4:
        db 47,116,109,112,48,47,0
kfm_L_str_5:
        db 47,118,100,48,47,49,47,0
kfm_L_str_6:
        db 46,46,0
kfm_L_str_7:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,116,104,101,32,100,105,114,101,99,116,111,114,121,46,0
kfm_L_str_8:
        db 83,104,111,119,105,110,103,32,116,104,101,32,102,105,114,115,116,32,51,50,55,54,56,32,101,110,116,114,105,101,115,46,0
kfm_L_str_9:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,116,111,32,100,105,115,112,108,97,121,32,97,108,108,32,101,110,116,114,105,101,115,46,0
kfm_L_str_10:
        db 83,101,108,101,99,116,101,100,58,0
kfm_L_str_11:
        db 73,116,101,109,115,58,0
        align 16
commands:
        dq kfm_L_str_20
        dq kfm_L_str_14
        dq kfm_L_str_21
        dq kfm_L_str_22
        dq kfm_L_str_23
        dq kfm_L_str_24
        dq kfm_L_str_25
        dq kfm_L_str_26
        dq kfm_L_str_27
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_28
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_29
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_15
        dq kfm_L_str_16
        dq kfm_L_str_17
        dq kfm_L_str_18
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_30
        dq kfm_L_str_31
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
        dq kfm_L_str_14
kfm_L_str_12:
        db 47,0
        align 4
sorts.rel:
        dd kfm_L_str_15-sorts.rel
        dd kfm_L_str_16-sorts.rel
        dd kfm_L_str_17-sorts.rel
        dd kfm_L_str_18-sorts.rel
kfm_L_str_13:
        db 60,68,73,82,62,0
kfm_L_str_14:
        db 1 dup 0
kfm_L_str_15:
        db 78,97,109,101,0
kfm_L_str_16:
        db 84,121,112,101,0
kfm_L_str_17:
        db 83,105,122,101,0
kfm_L_str_18:
        db 68,97,116,101,0
kfm_L_str_19:
        db 98,75,77,71,84,80,69,0
kfm_L_str_20:
        db 72,101,108,112,0
kfm_L_str_21:
        db 86,105,101,119,0
kfm_L_str_22:
        db 69,100,105,116,0
kfm_L_str_23:
        db 67,111,112,121,0
kfm_L_str_24:
        db 77,111,118,101,0
kfm_L_str_25:
        db 68,105,114,0
kfm_L_str_26:
        db 68,101,108,0
kfm_L_str_27:
        db 70,105,108,101,0
kfm_L_str_28:
        db 69,120,105,116,0
kfm_L_str_29:
        db 82,101,110,0
kfm_L_str_30:
        db 76,101,102,116,0
kfm_L_str_31:
        db 82,105,103,104,116,0
kfm_L_str_32:
        db 67,104,101,99,107,105,110,103,0
kfm_L_str_33:
        db 67,111,112,121,105,110,103,0
kfm_L_str_34:
        db 77,111,118,105,110,103,0
kfm_L_str_35:
        db 68,101,108,101,116,105,110,103,0
kfm_L_str_36:
        db 32,0
kfm_L_str_37:
        db 32,111,102,32,0
kfm_L_str_38:
        db 84,111,0
kfm_L_str_39:
        db 87,97,105,116,105,110,103,32,102,111,114,32,97,110,111,116,104,101,114,32,100,105,115,107,32,111,112,101,114,97,116,105,111,110,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfm_L_str_40:
        db 32,98,121,116,101,115,32,99,104,101,99,107,101,100,46,32,69,115,99,32,99,97,110,99,101,108,115,32,100,101,108,101,116,105,111,110,46,0
kfm_L_str_41:
        db 32,98,121,116,101,115,32,115,116,97,103,101,100,46,32,69,115,99,32,99,97,110,99,101,108,115,32,116,104,105,115,32,102,111,108,100,101,114,46,0
kfm_L_str_42:
        db 32,47,32,0
kfm_L_str_43:
        db 32,98,121,116,101,115,46,32,69,115,99,32,99,97,110,99,101,108,115,32,116,104,105,115,32,109,111,118,101,46,0
kfm_L_str_44:
        db 32,98,121,116,101,115,46,32,69,115,99,32,100,105,115,99,97,114,100,115,32,116,104,105,115,32,99,111,112,121,46,0
kfm_L_str_45:
        db 69,115,99,32,115,116,111,112,115,32,97,102,116,101,114,32,116,104,101,32,99,117,114,114,101,110,116,32,105,116,101,109,46,0
kfm_L_str_46:
        db 68,101,115,116,105,110,97,116,105,111,110,0
kfm_L_str_47:
        db 69,110,116,101,114,32,99,111,110,102,105,114,109,115,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
        align 4
help.rel:
        dd kfm_L_str_56-help.rel
        dd kfm_L_str_57-help.rel
        dd kfm_L_str_58-help.rel
        dd kfm_L_str_59-help.rel
        dd kfm_L_str_60-help.rel
        dd kfm_L_str_61-help.rel
        dd kfm_L_str_62-help.rel
        dd kfm_L_str_63-help.rel
kfm_L_str_48:
        db 82,105,103,104,116,32,118,111,108,117,109,101,0
kfm_L_str_49:
        db 76,101,102,116,32,118,111,108,117,109,101,0
kfm_L_str_50:
        db 79,112,116,105,99,97,108,32,100,114,105,118,101,32,48,0
kfm_L_str_51:
        db 73,110,115,32,108,111,97,100,115,32,116,104,101,32,116,114,97,121,46,32,68,101,108,32,101,106,101,99,116,115,46,0
kfm_L_str_52:
        db 67,111,112,121,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,63,0
kfm_L_str_53:
        db 77,111,118,101,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,63,0
kfm_L_str_54:
        db 68,101,108,101,116,101,32,116,104,101,32,115,101,108,101,99,116,101,100,32,101,110,116,114,105,101,115,63,0
kfm_L_str_55:
        db 67,104,101,99,107,105,110,103,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,46,46,0
kfm_L_str_56:
        db 84,97,98,32,115,101,108,101,99,116,115,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,46,32,69,110,116,101,114,32,111,112,101,110,115,32,116,104,101,32,99,117,114,114,101,110,116,32,105,116,101,109,46,0
kfm_L_str_57:
        db 65,108,116,43,70,49,32,97,110,100,32,65,108,116,43,70,50,32,115,101,108,101,99,116,32,116,104,101,32,108,101,102,116,32,97,110,100,32,114,105,103,104,116,32,118,111,108,117,109,101,46,0
kfm_L_str_58:
        db 67,116,114,108,43,70,51,32,116,104,114,111,117,103,104,32,67,116,114,108,43,70,54,32,115,111,114,116,32,98,121,32,110,97,109,101,44,32,116,121,112,101,44,32,115,105,122,101,32,97,110,100,32,100,97,116,101,46,0
kfm_L_str_59:
        db 73,110,115,101,114,116,32,109,97,114,107,115,32,111,110,101,32,105,116,101,109,46,32,67,116,114,108,43,65,32,109,97,114,107,115,32,97,108,108,46,32,67,116,114,108,43,75,80,45,32,99,108,101,97,114,115,32,109,97,114,107,115,46,0
kfm_L_str_60:
        db 70,53,32,99,111,112,105,101,115,44,32,70,54,32,109,111,118,101,115,46,32,69,100,105,116,32,116,104,101,32,110,97,109,101,32,102,111,114,32,97,32,115,105,110,103,108,101,32,117,110,109,97,114,107,101,100,32,105,116,101,109,46,0
kfm_L_str_61:
        db 83,104,105,102,116,43,70,54,32,114,101,110,97,109,101,115,46,32,70,55,32,99,114,101,97,116,101,115,32,97,32,102,111,108,100,101,114,46,32,70,57,32,99,114,101,97,116,101,115,32,97,32,102,105,108,101,46,0
kfm_L_str_62:
        db 65,108,116,43,69,110,116,101,114,32,115,104,111,119,115,32,116,111,116,97,108,115,46,32,83,104,105,102,116,43,87,32,116,105,108,101,115,44,32,67,116,114,108,43,87,32,115,116,114,101,116,99,104,101,115,32,119,97,108,108,112,97,112,101,114,46,0
kfm_L_str_63:
        db 67,116,114,108,43,67,32,67,111,112,121,32,32,32,67,116,114,108,43,88,32,67,117,116,32,32,32,67,116,114,108,43,86,32,80,97,115,116,101,32,104,101,114,101,32,32,32,69,115,99,32,66,97,99,107,0
kfm_L_str_64:
        db 70,105,108,101,32,105,110,102,111,114,109,97,116,105,111,110,0
kfm_L_str_65:
        db 70,105,108,101,115,0
kfm_L_str_66:
        db 70,111,108,100,101,114,115,0
kfm_L_str_67:
        db 66,121,116,101,115,0
kfm_L_str_68:
        db 67,111,117,110,116,105,110,103,46,46,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
kfm_L_str_69:
        db 83,111,109,101,32,101,110,116,114,105,101,115,32,99,111,117,108,100,32,110,111,116,32,98,101,32,99,111,117,110,116,101,100,46,0
kfm_L_str_70:
        db 67,111,112,121,32,117,110,100,101,114,32,97,32,110,101,119,32,110,97,109,101,32,105,110,32,116,104,105,115,32,102,111,108,100,101,114,0
kfm_L_str_71:
        db 82,101,110,97,109,101,32,115,101,108,101,99,116,101,100,32,105,116,101,109,0
kfm_L_str_72:
        db 67,114,101,97,116,101,32,102,105,108,101,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
kfm_L_str_73:
        db 67,114,101,97,116,101,32,102,111,108,100,101,114,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
kfm_L_str_74:
        db 67,116,114,108,43,67,47,88,32,99,111,112,105,101,115,32,111,114,32,99,117,116,115,32,116,104,101,32,110,97,109,101,46,32,67,116,114,108,43,86,32,112,97,115,116,101,115,32,116,101,120,116,46,0
kfm_L_str_75:
        db 79,75,0
kfm_L_str_76:
        db 67,97,110,99,101,108,0
kfm_L_str_77:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,79,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
kfm_L_str_78:
        db 67,111,117,108,100,32,110,111,116,32,99,111,112,121,32,116,104,101,32,116,101,120,116,46,0
kfm_L_str_79:
        db 67,97,110,110,111,116,32,112,97,115,116,101,32,116,104,105,115,32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,97,115,32,116,101,120,116,46,0
kfm_L_str_80:
        db 84,101,120,116,32,116,111,111,32,108,111,110,103,46,0
kfm_L_str_81:
        db 69,110,116,101,114,32,97,32,115,105,110,103,108,101,32,110,97,109,101,32,119,105,116,104,111,117,116,32,115,101,112,97,114,97,116,111,114,115,46,0
kfm_L_str_82:
        db 79,110,108,121,32,115,105,110,103,108,101,45,108,105,110,101,32,116,101,120,116,32,105,115,32,97,108,108,111,119,101,100,46,0
kfm_L_str_83:
        db 67,97,110,99,101,108,108,101,100,46,0
kfm_L_str_84:
        db 73,110,118,97,108,105,100,32,110,97,109,101,46,0
kfm_L_str_85:
        db 70,105,108,101,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
kfm_L_str_86:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,105,108,101,46,0
kfm_L_str_87:
        db 70,105,108,101,32,99,114,101,97,116,101,100,46,0
kfm_L_str_88:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,111,108,100,101,114,46,0
kfm_L_str_89:
        db 70,111,108,100,101,114,32,99,114,101,97,116,101,100,46,0
kfm_L_str_90:
        db 68,111,110,101,46,0
kfm_L_str_91:
        db 32,99,111,109,112,108,101,116,101,100,46,0
kfm_L_str_92:
        db 77,111,118,101,100,32,0
kfm_L_str_93:
        db 67,111,112,105,101,100,32,0
kfm_L_str_94:
        db 32,105,116,101,109,46,0
kfm_L_str_95:
        db 32,105,116,101,109,115,46,0
kfm_L_str_96:
        db 78,111,32,114,101,97,100,97,98,108,101,32,100,105,115,99,32,105,110,32,116,104,105,115,32,100,114,105,118,101,46,0
kfm_L_str_97:
        db 84,114,97,121,32,99,108,111,115,101,100,46,0
kfm_L_str_98:
        db 68,105,115,99,32,101,106,101,99,116,101,100,46,0
kfm_L_str_99:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,114,97,116,101,32,116,104,101,32,111,112,116,105,99,97,108,32,116,114,97,121,46,0
kfm_L_str_100:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,82,101,102,114,101,115,104,32,116,104,101,32,100,105,114,101,99,116,111,114,121,46,0
kfm_L_str_101:
        db 67,97,110,110,111,116,32,99,104,101,99,107,32,100,101,115,116,105,110,97,116,105,111,110,46,0
kfm_L_str_102:
        db 67,111,117,108,100,32,110,111,116,32,114,101,110,97,109,101,32,116,104,101,32,105,116,101,109,46,0
kfm_L_str_103:
        db 82,101,110,97,109,101,100,46,0
kfm_L_str_104:
        db 70,105,108,101,32,112,97,116,104,32,105,115,32,116,111,111,32,108,111,110,103,46,0
kfm_L_str_105:
        db 47,80,82,79,71,82,65,77,83,47,75,73,86,46,66,73,78,0
kfm_L_str_106:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,105,109,97,103,101,32,102,111,114,32,119,97,108,108,112,97,112,101,114,46,0
kfm_L_str_107:
        db 67,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,99,108,105,112,98,111,97,114,100,32,108,105,115,116,46,0
kfm_L_str_108:
        db 73,110,118,97,108,105,100,32,115,111,117,114,99,101,32,112,97,116,104,46,0
kfm_L_str_109:
        db 70,105,108,101,32,108,105,115,116,32,116,111,111,32,108,97,114,103,101,46,32,83,101,108,101,99,116,32,102,101,119,101,114,32,101,110,116,114,105,101,115,46,0
kfm_L_str_110:
        db 83,101,108,101,99,116,32,102,105,108,101,115,32,111,114,32,102,111,108,100,101,114,115,32,102,105,114,115,116,46,0
kfm_L_str_111:
        db 67,97,110,110,111,116,32,112,117,116,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
kfm_L_str_112:
        db 67,117,116,32,115,101,108,101,99,116,101,100,32,105,116,101,109,115,46,32,67,116,114,108,43,86,32,116,111,32,109,111,118,101,46,0
kfm_L_str_113:
        db 67,111,112,105,101,100,32,102,105,108,101,32,108,105,115,116,46,32,67,116,114,108,43,86,32,116,111,32,112,97,115,116,101,46,0
kfm_L_str_114:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,99,108,105,112,98,111,97,114,100,46,0
kfm_L_str_115:
        db 78,111,32,117,115,97,98,108,101,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
kfm_L_str_116:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
kfm_L_str_117:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,111,108,100,101,114,46,0
kfm_L_str_118:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,0
kfm_L_str_119:
        db 77,111,118,101,32,0
kfm_L_str_120:
        db 67,111,112,121,32,0
kfm_L_str_121:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,104,101,114,101,63,0
kfm_L_str_122:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,115,32,104,101,114,101,63,0
kfm_L_str_123:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
kfm_L_str_124:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,115,101,108,101,99,116,101,100,32,102,105,108,101,46,0
        align 16
on_click.keys:
        dd 14
        dd 19
        dd 65
        dd 63
        dd 64
        dd 45
        dd 47
        dd 66
kfm_L_str_125:
        db 67,108,105,112,98,111,97,114,100,32,99,104,97,110,103,101,100,46,32,80,97,115,116,101,32,97,103,97,105,110,46,0
kfm_L_str_126:
        db 84,97,114,103,101,116,32,115,97,118,101,100,46,32,67,104,101,99,107,32,115,111,117,114,99,101,46,0
kfm_L_str_127:
        db 70,111,108,100,101,114,32,114,101,109,111,118,101,100,46,32,67,104,101,99,107,32,100,105,115,107,32,115,112,97,99,101,46,0
kfm_L_str_128:
        db 70,111,108,100,101,114,32,111,114,32,116,114,97,110,115,102,101,114,32,105,115,32,105,110,32,117,115,101,46,0
kfm_L_str_129:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
kfm_L_str_130:
        db 70,111,108,100,101,114,32,111,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
kfm_L_str_131:
        db 79,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,46,0
kfm_L_str_132:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,110,97,109,101,46,0
kfm_L_str_133:
        db 73,110,118,97,108,105,100,32,102,105,108,101,32,112,97,116,104,46,0
kfm_L_str_134:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
kfm_L_str_135:
        db 67,97,110,110,111,116,32,109,111,118,101,32,97,32,114,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
kfm_L_str_136:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,32,78,111,32,102,105,108,101,115,32,111,118,101,114,119,114,105,116,116,101,110,46,0
kfm_L_str_137:
        db 83,111,117,114,99,101,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfm_L_str_138:
        db 82,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
kfm_L_str_139:
        db 84,97,114,103,101,116,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfm_L_str_140:
        db 70,105,108,101,32,101,120,99,101,101,100,115,32,70,65,84,51,50,32,115,105,122,101,32,108,105,109,105,116,46,0
kfm_L_str_141:
        db 67,97,110,110,111,116,32,111,112,101,110,32,115,111,117,114,99,101,46,0
kfm_L_str_142:
        db 67,97,110,110,111,116,32,115,116,97,103,101,32,99,111,112,121,46,0
kfm_L_str_143:
        db 83,111,117,114,99,101,32,114,101,97,100,32,102,97,105,108,101,100,46,0
kfm_L_str_144:
        db 67,111,112,121,32,119,114,105,116,101,32,102,97,105,108,101,100,46,0
kfm_L_str_145:
        db 83,111,117,114,99,101,32,108,101,110,103,116,104,32,99,104,97,110,103,101,100,46,0
kfm_L_str_146:
        db 83,111,117,114,99,101,32,105,115,32,105,110,32,117,115,101,46,0
kfm_L_str_147:
        db 67,97,110,110,111,116,32,99,111,109,109,105,116,32,109,111,118,101,46,0
kfm_L_str_148:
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
        align 4
dialog:
        rb 4
        align 8
info:
        rb 32792
        align 8
batch:
        rb 4192
        align 4
retry_resize:
        rb 1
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
client_width:
        rb 4
        align 4
client_height:
        rb 4
        align 8
frame:
        dq 0
        align 8
client_prefix:
        rb 8
        align 16
read_icons.ini:
        rb 8192
        align 4
icon_count:
        rb 4
        align 16
icon_rules:
        rb 4096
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
active:
        rb 4
        align 8
status:
        rb 8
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
source_path:
        rb 4096
        align 4
copy_here:
        rb 4
        align 16
start_batch.selected_rows:
        rb 131072
        align 16
set_wallpaper.argument:
        rb 4096
        align 4
ft_used:
        rb 4
        align 16
ft_source:
        rb 4096
        align 16
reload_at.saved:
        rb 4096
        align 4
clicked_pane:
        rb 4
        align 4
clicked_row:
        rb 4
        align 16
ft_target:
        rb 4096
assert $ <= 0x1007ef000
end virtual
