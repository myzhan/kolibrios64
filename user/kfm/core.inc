; Generated native x86-64 assembly.
kfm_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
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
        js kfm_LBB0_332
        mov r14, rax
        mov rax, qword[client_prefix]
        add rax, r14
        mov qword[frame], rax
        mov dword[client_width], 800
        mov dword[client_height], 440
        xor r12d, r12d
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
        je kfm_LBB0_332
        mov qword[rbp - 56], rbx
        mov qword[panes], r14
        or dword[scroll_pane], -1
        lea rdi, [kfm_L_str]
        lea r13, [read_icons.ini]
        mov edx, 8191
        mov rsi, r13
        call load_bounded
        test rax, rax
        cmovle rax, r12
        and dword[icon_count], 0
        mov byte[rax + r13], 0
        push 1
        pop rbx
        mov dword[rbp - 48], 0
kfm_LBB0_3:
        mov al, byte[r13]
        test al, al
        je kfm_LBB0_34
        mov r15, r13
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
        test r12d, r12d
        je kfm_LBB0_12
        mov rdi, r15
        lea rsi, [kfm_L_str_2]
        call compare_text
        test eax, eax
        je kfm_LBB0_33
        lea rax, [r15 + 2]
        xor ecx, ecx
        mov rsi, 4294967809
kfm_LBB0_15:
        movzx edx, byte[r15 + rcx]
        cmp rdx, 32
        ja kfm_LBB0_17
        bt rsi, rdx
        jb kfm_LBB0_18
kfm_LBB0_17:
        inc rcx
        inc r14
        inc rax
        jmp kfm_LBB0_15
kfm_LBB0_18:
        mov r12d, ebx
        test rcx, rcx
        je kfm_LBB0_3
        mov r12d, ebx
        test dl, dl
        je kfm_LBB0_3
        mov r12d, ebx
        cmp dword[rbp - 48], 256
        je kfm_LBB0_3
        mov byte[r15 + rcx], 0
kfm_LBB0_22:
        movzx edx, byte[r14]
        cmp edx, 9
        je kfm_LBB0_333
        cmp edx, 32
        jne kfm_LBB0_24
kfm_LBB0_333:
        inc r14
        inc rax
        jmp kfm_LBB0_22
kfm_LBB0_12:
        mov rdi, r15
        lea rsi, [kfm_L_str_1]
        call compare_text
        xor r12d, r12d
        test eax, eax
        sete r12b
        jmp kfm_LBB0_3
kfm_LBB0_24:
        xor ecx, ecx
        xor esi, esi
kfm_LBB0_25:
        cmp dl, 48
        jl kfm_LBB0_29
        cmp dl, 57
        ja kfm_LBB0_29
        cmp esi, 3
        ja kfm_LBB0_29
        imul edi, ecx, 10
        add dl, -48
        movzx ecx, dl
        add ecx, edi
        inc esi
        mov dl, byte[rax]
        inc rax
        jmp kfm_LBB0_25
kfm_LBB0_29:
        mov r12d, ebx
        test dl, dl
        jne kfm_LBB0_3
        mov r12d, ebx
        cmp esi, 4
        jne kfm_LBB0_3
        mov r12d, ebx
        cmp ecx, 17
        ja kfm_LBB0_3
        mov esi, dword[rbp - 48]
        mov eax, esi
        shl rax, 4
        lea rdx, [icon_rules]
        mov qword[rax + rdx], r15
        inc esi
        mov dword[rbp - 48], esi
        mov dword[rax + rdx + 8], ecx
        mov r12d, ebx
        jmp kfm_LBB0_3
kfm_LBB0_33:
        mov eax, dword[rbp - 48]
        mov dword[icon_count], eax
kfm_LBB0_34:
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
        mov rdx, qword[rbp - 56]
        mov al, byte[rdx]
        cmp al, 47
        jne kfm_LBB0_35
kfm_LBB0_37:
        mov r14, qword[panes]
        mov rdi, r14
        mov esi, 4096
        call copy_text
        mov ebx, eax
        mov dword[r14 + 4116], 1
        xor r15d, r15d
        mov r12, qword[volume_mask]
        push 1
        pop r13
        lea rdi, [rbp - 176]
kfm_LBB0_38:
        cmp r15, 54
        je kfm_LBB0_46
        bt r12, r15
        jae kfm_LBB0_50
        mov esi, r15d
        call volume_path
        mov ecx, eax
        xor edx, edx
kfm_LBB0_41:
        cmp rcx, rdx
        je kfm_LBB0_45
        mov sil, byte[r14 + rdx]
        cmp sil, byte[rbp + rdx - 176]
        jne kfm_LBB0_44
        inc rdx
        jmp kfm_LBB0_41
kfm_LBB0_44:
        cmp ecx, edx
        je kfm_LBB0_45
        lea rdi, [rbp - 176]
kfm_LBB0_50:
        inc r15
        jmp kfm_LBB0_38
kfm_LBB0_45:
        mov dword[r14 + 4112], r15d
        mov dword[r14 + 4116], eax
        mov r13d, eax
kfm_LBB0_46:
        cmp ebx, r13d
        jbe kfm_LBB0_51
        dec ebx
        cmp byte[r14 + rbx], 47
        jne kfm_LBB0_51
        mov byte[r14 + rbx], 0
        mov r13d, dword[r14 + 4116]
        jmp kfm_LBB0_46
kfm_LBB0_51:
        mov rdi, r14
        call load_pane
        jmp kfm_LBB0_52
kfm_LBB0_35:
        add al, -48
        cmp al, 5
        ja kfm_LBB0_52
        cmp byte[rdx + 1], 58
        je kfm_LBB0_37
kfm_LBB0_52:
        call paint
kfm_LBB0_53:
        mov eax, dword[dialog]
        cmp dword[info], 0
        mov dword[rbp - 48], eax
        je kfm_LBB0_55
        xor edx, edx
        jmp kfm_LBB0_58
kfm_LBB0_55:
        cmp eax, 14
        jne kfm_LBB0_57
        xor eax, eax
        cmp dword[batch+4160], 0
        setne al
        lea rdx, [rax + 4*rax]
        jmp kfm_LBB0_58
kfm_LBB0_57:
        cmp dword[scroll_pane], 0
        push 20
        pop rdx
        push 1
        pop rax
        cmovns rdx, rax
kfm_LBB0_58:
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
        js kfm_LBB0_332
        mov r13, rax
        call update_media
        mov ebx, eax
        bt r13d, 12
        jb kfm_LBB0_61
        test byte[retry_resize], 1
        je kfm_LBB0_68
kfm_LBB0_61:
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
        jle kfm_LBB0_68
        mov r14, rax
        mov dword[rbp - 72], ebx
        movzx edx, r14w
        mov ebx, r14d
        shr ebx, 16
        mov rcx, qword[client_prefix]
        mov eax, dword[client_width]
        mov r12d, dword[client_height]
        imul r12, rax
        lea rsi, [4*r12]
        mov qword[rbp - 80], rdx
        lea eax, [4*rdx]
        mov r15, rbx
        imul r15, rax
        mov qword[rbp - 88], rcx
        add rcx, r15
        mov qword[rbp - 56], rsi
        cmp r15, rsi
        mov qword[rbp - 64], rcx
        jbe kfm_LBB0_64
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 64]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm_LBB0_67
kfm_LBB0_64:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r14
        call native_call
        cmp rax, r14
        jne kfm_LBB0_65
        mov rax, qword[rbp - 80]
        mov dword[client_width], eax
        mov dword[client_height], ebx
        cmp r15, qword[rbp - 56]
        jae kfm_LBB0_72
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 64]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm_LBB0_72:
        mov r14, qword[panes]
        xor r15d, r15d
kfm_LBB0_73:
        cmp r15, 1581152
        je kfm_LBB0_74
        lea rbx, [r14 + r15]
        mov rdi, rbx
        call pane_track
        cmp dword[r14 + r15 + 4104], edx
        jbe kfm_LBB0_105
        mov dword[rbx + 4104], edx
kfm_LBB0_105:
        mov rdi, rbx
        xor esi, esi
        call move_selection
        add r15, 790576
        jmp kfm_LBB0_73
kfm_LBB0_65:
        cmp r15, qword[rbp - 56]
        jbe kfm_LBB0_67
        mov rax, qword[rbp - 88]
        lea rdx, [rax + 4*r12]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm_LBB0_67:
        mov byte[retry_resize], 1
        mov ebx, dword[rbp - 72]
kfm_LBB0_68:
        test ebx, ebx
        je kfm_LBB0_69
kfm_LBB0_75:
        or dword[scroll_pane], -1
        push 1
        pop rbx
        mov r15d, ebx
        jmp kfm_LBB0_76
kfm_LBB0_69:
        xor r15d, r15d
        push 1
        pop rbx
kfm_LBB0_76:
        call kfm_modifiers
        mov ecx, ebx
        test al, 3
        jne kfm_LBB0_79
        push 2
        pop rcx
        test al, 4
        jne kfm_LBB0_79
        shl eax, 28
        sar eax, 31
        and eax, 3
        mov ecx, eax
kfm_LBB0_79:
        cmp ecx, dword[modifier_row]
        je kfm_LBB0_81
        mov dword[modifier_row], ecx
        mov r15d, ebx
kfm_LBB0_81:
        test r13b, 1
        je kfm_LBB0_85
        call kfm_key_event
        mov rcx, rax
        shr rcx, 32
        mov edi, ecx
        and edi, 65535
        je kfm_LBB0_85
        and ecx, 128
        jne kfm_LBB0_85
        and qword[last_click], 0
        or dword[scroll_pane], -1
        mov rdx, rax
        shr rdx, 48
        mov esi, eax
        call on_key
        push 1
        pop r15
        test eax, eax
        jne kfm_LBB0_332
kfm_LBB0_85:
        test r13b, 2
        jne kfm_LBB0_87
        cmp dword[scroll_pane], 0
        js kfm_LBB0_186
kfm_LBB0_87:
        call nav_pointer
        mov r14, rax
        shr rax, 32
        test r14d, r14d
        js kfm_LBB0_89
        mov ecx, eax
        and ecx, 1
        jne kfm_LBB0_90
kfm_LBB0_89:
        or dword[scroll_pane], -1
kfm_LBB0_90:
        test r14d, r14d
        js kfm_LBB0_177
        and eax, 256
        je kfm_LBB0_177
        or dword[scroll_pane], -1
        movzx r12d, r14w
        mov ecx, dword[client_width]
        push 1
        pop r15
        cmp r12d, ecx
        jge kfm_LBB0_186
        mov eax, r14d
        shr eax, 16
        mov ebx, dword[client_height]
        cmp eax, ebx
        jge kfm_LBB0_186
        mov r15, rcx
        mov qword[rbp - 56], rax
        call name_dialog
        test eax, eax
        je kfm_LBB0_113
        mov rax, r15
        add eax, -576
        cdq
        push -2
        pop rcx
        idiv ecx
        mov r14d, eax
        add ebx, -192
        mov eax, ebx
        cdq
        idiv ecx
        mov ebx, eax
        add ebx, dword[rbp - 56]
        mov qword[rbp - 56], r12
        add r12d, r14d
        add r12d, -16
        cmp r12d, 539
        ja kfm_LBB0_107
        cmp ebx, 44
        jl kfm_LBB0_107
        cmp ebx, 65
        jg kfm_LBB0_107
        shr r12d, 3
        mov r15d, dword[view_start]
kfm_LBB0_99:
        mov dword[caret], r15d
        test r12d, r12d
        je kfm_LBB0_106
        mov edi, r15d
        lea rax, [prompt]
        cmp byte[rdi + rax], 0
        je kfm_LBB0_106
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        sub r12d, eax
        jb kfm_LBB0_106
        mov edi, r15d
        call next_char
        mov r15d, eax
        jmp kfm_LBB0_99
kfm_LBB0_177:
        mov eax, dword[scroll_pane]
        test eax, eax
        js kfm_LBB0_186
        imul rbx, rax, 790576
        add rbx, qword[panes]
        sar r14d, 16
        sub r14d, dword[scroll_grab]
        add r14d, -70
        mov rdi, rbx
        call pane_track
        xor esi, esi
        test r14d, r14d
        jle kfm_LBB0_183
        mov rcx, rax
        shr rcx, 32
        test ecx, ecx
        je kfm_LBB0_183
        cmp r14d, ecx
        jge kfm_LBB0_181
        imul r14d, edx
        mov eax, ecx
        shr eax, 1
        add eax, r14d
        cdq
        idiv ecx
        mov esi, eax
        jmp kfm_LBB0_183
kfm_LBB0_74:
        and qword[last_click], 0
        jmp kfm_LBB0_75
kfm_LBB0_113:
        mov eax, dword[dialog]
        test eax, eax
        mov r8, qword[rbp - 56]
        mov r9, r15
        je kfm_LBB0_124
        push 1
        pop r15
        cmp eax, 2
        jne kfm_LBB0_186
        add r9d, -576
        mov eax, r9d
        cdq
        push -2
        pop rsi
        idiv esi
        lea ecx, [r12 + rax]
        add ecx, -16
        add ebx, -192
        mov eax, ebx
        cdq
        idiv esi
        cmp ecx, 147
        ja kfm_LBB0_186
        add eax, r8d
        add eax, -41
        test eax, eax
        js kfm_LBB0_186
        cmp eax, 119
        jg kfm_LBB0_186
        movzx eax, al
        mov cl, 24
        div cl
        movzx ecx, al
        add ecx, dword[volume_scroll]
        mov rax, qword[disk_choices]
        neg ecx
kfm_LBB0_119:
        test ecx, ecx
        je kfm_LBB0_122
        test rax, rax
        je kfm_LBB0_122
        lea rdx, [rax - 1]
        and rax, rdx
        inc ecx
        jmp kfm_LBB0_119
kfm_LBB0_181:
        mov esi, edx
kfm_LBB0_183:
        mov rdi, rbx
        call scroll_to
        or r15d, eax
kfm_LBB0_186:
        push 2
        pop rax
        mov ebx, eax
        push 10
        pop r14
        lea r12, [rbp - 176]
kfm_LBB0_187:
        sub ebx, 1
        jb kfm_LBB0_188
        cmp eax, 2
        mov ecx, 512
        push 8
        pop rdx
        cmove ecx, edx
        test ecx, r13d
        je kfm_LBB0_202
        mov rdi, r12
        cmp eax, 2
        jne kfm_LBB0_195
        call kfm_scroll
        jmp kfm_LBB0_197
kfm_LBB0_195:
        call kfm_hscroll
kfm_LBB0_197:
        mov esi, eax
        cmp dword[dialog], 0
        je kfm_LBB0_198
kfm_LBB0_202:
        mov eax, ebx
        jmp kfm_LBB0_187
kfm_LBB0_198:
        mov r8d, dword[rbp - 176]
        cmp r8d, 4587520
        jb kfm_LBB0_202
        movzx ecx, r8w
        mov edi, dword[client_width]
        cmp ecx, edi
        jge kfm_LBB0_202
        shr r8d, 16
        mov r9d, dword[client_height]
        lea eax, [r9 - 120]
        cdq
        idiv r14d
        neg edx
        lea eax, [r9 + rdx]
        add eax, -50
        cmp r8d, eax
        jge kfm_LBB0_202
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
        jmp kfm_LBB0_202
kfm_LBB0_188:
        cmp dword[rbp - 48], 14
        jne kfm_LBB0_329
        cmp dword[dialog], 14
        jne kfm_LBB0_329
        cmp dword[batch+4128], 0
        je kfm_LBB0_231
        call ft_revision
        cmp rax, qword[ft_seen]
        jne kfm_LBB0_192
        mov rax, qword[batch+4176]
        cmp rax, qword[media_generation]
        jne kfm_LBB0_204
        cmp qword[batch+4168], 0
        jne kfm_LBB0_228
        cmp dword[batch+4156], 0
        jne kfm_LBB0_228
        mov ebx, dword[batch+4136]
        mov dword[batch+4140], ebx
        mov r12d, dword[ft_used]
        mov esi, r12d
        lea r13, [kfm_L_str_125]
        sub esi, ebx
        jb kfm_LBB0_225
        lea r13, [kfm_L_str_125]
        cmp esi, 17
        jb kfm_LBB0_225
        mov eax, dword[active]
        imul rax, rax, 790576
        add rax, qword[panes]
        mov qword[rbp - 64], rax
        mov rax, qword[transfer]
        mov qword[rbp - 56], rax
        lea rdi, [rax + rbx]
        add rdi, 16
        add esi, -16
        mov qword[rbp - 48], rdi
        call ft_name
        mov r14d, eax
        lea eax, [r14 - 4096]
        lea r13, [kfm_L_str_139]
        cmp eax, -4095
        jb kfm_LBB0_225
        mov eax, r14d
        and eax, 4088
        add eax, ebx
        add eax, 24
        lea r13, [kfm_L_str_140]
        cmp eax, r12d
        ja kfm_LBB0_225
        mov r12d, eax
        mov rax, qword[rbp - 56]
        lea rsi, [rax + 24]
        lea rdi, [ft_source]
        mov rdx, qword[rbp - 48]
        mov ecx, r14d
        call ft_join
        lea r13, [kfm_L_str_140]
        test eax, eax
        je kfm_LBB0_225
        lea rdi, [ft_target]
        mov rsi, qword[rbp - 64]
        mov rdx, qword[rbp - 48]
        mov ecx, r14d
        call ft_join
        lea r13, [kfm_L_str_140]
        test eax, eax
        je kfm_LBB0_225
        lea rdi, [ft_source]
        lea r14, [rbp - 176]
        mov rsi, r14
        call ft_stat
        lea r13, [kfm_L_str_141]
        test rax, rax
        jne kfm_LBB0_225
        mov rcx, qword[rbp - 56]
        add rcx, rbx
        mov rax, qword[rbp - 176]
        lea r13, [kfm_L_str_141]
        cmp rax, qword[rcx]
        jne kfm_LBB0_225
        mov rdx, rcx
        mov rax, qword[rbp - 168]
        mov ecx, dword[rcx + 12]
        lea r13, [kfm_L_str_141]
        cmp rax, rcx
        jne kfm_LBB0_225
        mov ecx, dword[rdx + 8]
        lea r13, [kfm_L_str_141]
        cmp ecx, dword[rbp - 160]
        jne kfm_LBB0_225
        test al, 1
        je kfm_LBB0_219
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea r13, [kfm_L_str_142]
        je kfm_LBB0_225
kfm_LBB0_219:
        lea rdi, [ft_target]
        mov rsi, r14
        call ft_stat
        cmp rax, -3
        je kfm_LBB0_222
        lea r13, [kfm_L_str_143]
        test rax, rax
        je kfm_LBB0_225
        lea r13, [kfm_L_str_106]
        jmp kfm_LBB0_225
kfm_LBB0_231:
        mov rax, qword[batch+16]
        mov ecx, dword[batch+8]
        mov ebx, dword[rax + 4*rcx]
        lea rdi, [rbp - 112]
        mov esi, ebx
        call batch_entry
        cmp qword[batch+4168], 0
        jne kfm_LBB0_238
        cmp dword[batch+4156], 0
        mov r13d, 0
        jne kfm_LBB0_243
        mov r12, qword[panes]
        mov eax, dword[active]
        imul r14, rax, 790576
        lea rdi, [r12 + r14]
        imul rcx, rbx, 24
        mov qword[rbp - 48], rcx
        lea rbx, [rcx + rdi]
        add rbx, 4144
        mov rsi, rbx
        call item_path
        lea r13, [kfm_L_str_144]
        test eax, eax
        je kfm_LBB0_243
        mov rdi, rbx
        call source_matches
        lea r13, [kfm_L_str_105]
        test eax, eax
        je kfm_LBB0_243
        lea rax, [r12 + r14]
        add rax, 4144
        mov ecx, dword[batch]
        cmp ecx, 5
        jne kfm_LBB0_236
kfm_LBB0_239:
        cmp byte[batch+32], 0
        lea rdx, [batch+32]
        jne kfm_LBB0_241
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rax + rcx + 16]
kfm_LBB0_241:
        lea rdi, [dest_path]
        lea rsi, [target_directory]
        call child_path
        lea r13, [kfm_L_str_109]
        test eax, eax
        je kfm_LBB0_243
        lea rdi, [dest_path]
        lea rsi, [rbp - 176]
        call ft_stat
        cmp rax, -3
        lea r13, [kfm_L_str_106]
        mov ecx, 0
        cmove r13, rcx
        test rax, rax
        lea rax, [kfm_L_str_136]
        cmove r13, rax
        jmp kfm_LBB0_243
kfm_LBB0_192:
        xor ebx, ebx
        xor edx, edx
        xor esi, esi
        lea r13, [kfm_L_str_132]
        jmp kfm_LBB0_244
kfm_LBB0_204:
        xor ebx, ebx
        xor edx, edx
        xor esi, esi
        lea r13, [kfm_L_str_123]
        jmp kfm_LBB0_244
kfm_LBB0_106:
        mov dword[anchor], r15d
kfm_LBB0_107:
        add ebx, -134
        push 1
        pop r15
        cmp ebx, 23
        mov rax, qword[rbp - 56]
        ja kfm_LBB0_186
        add r14d, eax
        lea eax, [r14 - 336]
        cmp eax, 97
        ja kfm_LBB0_111
        push 28
        pop rdi
        jmp kfm_LBB0_110
kfm_LBB0_111:
        add r14d, -446
        cmp r14d, 109
        ja kfm_LBB0_186
        mov edi, r15d
kfm_LBB0_110:
        xor esi, esi
        call dialog_key
        jmp kfm_LBB0_186
kfm_LBB0_236:
        mov rdx, qword[rbp - 48]
        test byte[rax + rdx + 13], 1
        lea r13, [kfm_L_str_145]
        jne kfm_LBB0_243
        cmp ecx, 7
        jne kfm_LBB0_239
kfm_LBB0_238:
        xor r13d, r13d
kfm_LBB0_243:
        mov rsi, qword[rbp - 112]
        mov edx, dword[rbp - 104]
        mov ebx, dword[rbp - 100]
        jmp kfm_LBB0_244
kfm_LBB0_124:
        cmp r14d, 4587520
        jb kfm_LBB0_126
        lea eax, [rbx - 120]
        cdq
        push 10
        pop rcx
        idiv ecx
        neg edx
        lea eax, [rbx + rdx]
        add eax, -50
        cmp r8d, eax
        jl kfm_LBB0_127
kfm_LBB0_126:
        and qword[last_click], 0
kfm_LBB0_127:
        lea eax, [rbx - 20]
        cmp r8d, eax
        jge kfm_LBB0_128
        lea eax, [r14 - 1310720]
        cmp eax, 1048575
        ja kfm_LBB0_140
        cmp r12d, 15
        jb kfm_LBB0_140
        lea ecx, [r12 - 15]
        mov eax, ecx
        xor edx, edx
        mov si, 26
        div si
        push 1
        pop r15
        cmp ecx, 207
        ja kfm_LBB0_186
        cmp dx, 15
        ja kfm_LBB0_186
        movzx eax, ax
        lea rcx, [on_click.keys]
        mov edi, dword[rcx + 4*rax]
        lea eax, [r12 - 41]
        cmp eax, 26
        setb al
        lea ecx, [r12 - 145]
        cmp ecx, 26
        setb cl
        or cl, al
        add r12d, -171
        cmp r12d, 26
        setb al
        or al, cl
        movzx edx, al
        shl edx, 2
        xor esi, esi
        jmp kfm_LBB0_185
kfm_LBB0_122:
        test rax, rax
        je kfm_LBB0_186
        bsf rax, rax
        mov dword[volume_choice], eax
        push 28
        pop rdi
        xor esi, esi
        call dialog_key
        jmp kfm_LBB0_154
kfm_LBB0_128:
        add ebx, -5
        push 1
        pop r15
        cmp r8d, ebx
        jge kfm_LBB0_186
        add r9d, -8
        mov eax, dword[modifier_row]
        imul rdi, rax, 96
        xor ecx, ecx
        xor esi, esi
kfm_LBB0_130:
        cmp rsi, 12
        je kfm_LBB0_186
        mov eax, ecx
        xor edx, edx
        push 12
        pop r8
        div r8d
        add eax, 4
        cmp r12d, eax
        jb kfm_LBB0_134
        lea eax, [r9 + rcx]
        xor edx, edx
        div r8d
        add eax, 2
        cmp r12d, eax
        jae kfm_LBB0_134
        lea rax, [rdi + 8*rsi]
        lea rdx, [commands]
        mov rax, qword[rdx + rax]
        cmp byte[rax], 0
        jne kfm_LBB0_184
kfm_LBB0_134:
        add ecx, r9d
        inc rsi
        jmp kfm_LBB0_130
kfm_LBB0_140:
        lea eax, [r14 - 2621440]
        cmp eax, 851967
        ja kfm_LBB0_146
        cmp r12d, 4
        jb kfm_LBB0_146
        mov eax, r14d
        add eax, -4
        xor edx, edx
        mov cx, 60
        div cx
        mov esi, edx
        movzx edi, ax
        lea eax, [r9 - 8]
        cdq
        push 60
        pop rcx
        idiv ecx
        cmp eax, edi
        jbe kfm_LBB0_146
        mov ebx, esi
        call drive_at
        push 1
        pop r15
        cmp bx, 57
        ja kfm_LBB0_186
        cmp eax, 53
        ja kfm_LBB0_186
        mov ecx, dword[active]
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        mov esi, eax
        call set_volume
        and qword[status], 0
        jmp kfm_LBB0_186
kfm_LBB0_146:
        shr r9d, 1
        xor esi, esi
        cmp r12d, r9d
        setae sil
        mov eax, 0
        cmovae eax, r9d
        cmp r14d, 1245184
        jb kfm_LBB0_150
        mov ecx, r12d
        sub ecx, eax
        lea eax, [r14 - 3670016]
        cmp eax, 786431
        ja kfm_LBB0_151
        cmp ecx, 4
        jl kfm_LBB0_151
        cmp ecx, 63
        jg kfm_LBB0_151
kfm_LBB0_150:
        mov edi, esi
        call choose_disk
kfm_LBB0_154:
        push 1
        pop r15
        jmp kfm_LBB0_186
kfm_LBB0_184:
        lea eax, [rsi + 77]
        lea ebx, [rsi + 59]
        cmp esi, 10
        cmovae ebx, eax
        call kfm_modifiers
        mov edi, ebx
        xor esi, esi
        mov edx, eax
kfm_LBB0_185:
        call on_key
        test eax, eax
        je kfm_LBB0_186
        jmp kfm_LBB0_332
kfm_LBB0_151:
        mov dword[rbp - 64], ecx
        cmp eax, 786431
        ja kfm_LBB0_159
        xor eax, eax
        cmp r12d, r9d
        setae al
        imul rbx, rax, 790576
        add rbx, qword[panes]
        xor r14d, r14d
        mov r12d, dword[rbp - 64]
kfm_LBB0_153:
        cmp r14d, 4
        je kfm_LBB0_154
        mov edi, r14d
        call column_x
        add eax, 4
        lea r15d, [r14 + 1]
        cmp r12d, eax
        jl kfm_LBB0_158
        mov edi, r15d
        call column_x
        add eax, 2
        cmp r12d, eax
        jge kfm_LBB0_158
        mov rdi, rbx
        mov esi, r14d
        call sort_pane
kfm_LBB0_158:
        mov r14d, r15d
        jmp kfm_LBB0_153
kfm_LBB0_159:
        push 1
        pop r15
        cmp r14d, 4587520
        jb kfm_LBB0_186
        lea r14d, [rbx - 120]
        mov eax, r14d
        cdq
        push 10
        pop rcx
        idiv ecx
        neg edx
        lea eax, [rbx + rdx]
        add eax, -50
        cmp r8d, eax
        jge kfm_LBB0_186
        xor eax, eax
        cmp r12d, r9d
        setae al
        mov dword[active], esi
        mov rcx, qword[panes]
        imul rbx, rax, 790576
        mov qword[rbp - 72], rcx
        lea rdi, [rcx + rbx]
        mov qword[rbp - 80], rdi
        mov r15, r9
        mov r12d, esi
        call pane_track
        mov rdi, r15
        mov rsi, qword[rbp - 56]
        push 1
        pop r15
        cmp dword[rbp - 64], 4
        jl kfm_LBB0_186
        lea ecx, [rdi - 4]
        cmp dword[rbp - 64], ecx
        jge kfm_LBB0_186
        add edi, -18
        cmp dword[rbp - 64], edi
        jge kfm_LBB0_164
        add esi, -70
        mov eax, esi
        cwd
        mov cx, 10
        idiv cx
        movsx r14d, ax
        mov rax, qword[rbp - 72]
        add r14d, dword[rax + rbx + 4104]
        cmp r14d, dword[rax + rbx + 4096]
        jae kfm_LBB0_186
        mov rax, qword[rbp - 72]
        mov dword[rax + rbx + 4100], r14d
        call clock_ticks
        mov rdx, qword[last_click]
        mov ecx, dword[active]
        test rdx, rdx
        je kfm_LBB0_176
        mov rsi, rax
        sub rsi, rdx
        cmp rsi, 35
        jg kfm_LBB0_176
        cmp dword[clicked_pane], ecx
        jne kfm_LBB0_176
        cmp dword[clicked_row], r14d
        jne kfm_LBB0_176
        and qword[last_click], 0
        xor edi, edi
        call open_item
        jmp kfm_LBB0_186
kfm_LBB0_164:
        test edx, edx
        je kfm_LBB0_186
        shr rdx, 32
        sub esi, edx
        add esi, -70
        js kfm_LBB0_167
        cmp esi, eax
        jge kfm_LBB0_167
        mov dword[scroll_pane], r12d
        mov dword[scroll_grab], esi
        jmp kfm_LBB0_169
kfm_LBB0_222:
        mov dword[batch+4140], r12d
        mov eax, dword[batch+8]
        inc eax
        cmp eax, dword[batch+4]
        jne kfm_LBB0_223
        cmp r12d, dword[ft_used]
        lea r13, [kfm_L_str_125]
        mov eax, 0
        cmove r13, rax
        jmp kfm_LBB0_225
kfm_LBB0_176:
        mov dword[clicked_pane], ecx
        mov dword[clicked_row], r14d
        mov qword[last_click], rax
        jmp kfm_LBB0_186
kfm_LBB0_223:
        xor r13d, r13d
kfm_LBB0_225:
        test r13, r13
        jne kfm_LBB0_229
        cmp dword[batch+12], 0
        je kfm_LBB0_229
        lea rdi, [source_path]
        lea rsi, [ft_source]
        call ft_append
        lea rdi, [dest_path]
        lea rsi, [ft_target]
        call ft_append
        jmp kfm_LBB0_228
kfm_LBB0_229:
        test r13, r13
        je kfm_LBB0_228
        xor ebx, ebx
        xor edx, edx
        xor esi, esi
        jmp kfm_LBB0_244
kfm_LBB0_228:
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        mov rsi, qword[rcx + rax]
        mov edx, dword[rcx + rax + 8]
        mov ebx, dword[rcx + rax + 12]
        xor r13d, r13d
kfm_LBB0_244:
        mov eax, dword[batch+12]
        mov r14d, ebx
        and r14d, 16
        test r13, r13
        jne kfm_LBB0_251
        test eax, eax
        je kfm_LBB0_251
        test r14d, r14d
        je kfm_LBB0_251
        mov eax, dword[batch+4156]
        mov r12d, dword[batch]
        test eax, eax
        jne kfm_LBB0_266
        cmp r12d, 6
        jne kfm_LBB0_266
        mov qword[rbp - 48], rsi
        mov r12d, edx
        call cross_volume
        test eax, eax
        je kfm_LBB0_250
        mov r12d, dword[batch]
        mov eax, dword[batch+4156]
kfm_LBB0_266:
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
        je kfm_LBB0_268
        push 27
        pop rdi
        xor esi, esi
        xor edx, edx
        jmp kfm_LBB0_269
kfm_LBB0_268:
        lea rsi, [source_path]
        mov rdx, rbx
kfm_LBB0_269:
        call kfm_mutate
        push 1
        pop rdx
        push 10
        pop rdi
        mov ecx, dword[batch+4156]
        test ecx, ecx
        jne kfm_LBB0_272
        cmp rax, -16
        jne kfm_LBB0_272
        xor eax, eax
        cmp dword[batch+4160], 0
        sete al
        mov dword[batch+4160], 1
        jmp kfm_LBB0_328
kfm_LBB0_272:
        test rax, rax
        jle kfm_LBB0_275
        dec rax
        cmp dword[batch+4160], 0
        mov qword[batch+4156], 1
        mov qword[batch+4144], rax
        mov eax, edx
        jne kfm_LBB0_328
        jmp kfm_LBB0_274
kfm_LBB0_250:
        mov eax, dword[batch+12]
        mov edx, r12d
        mov rsi, qword[rbp - 48]
kfm_LBB0_251:
        test r13, r13
        jne kfm_LBB0_260
        test eax, eax
        je kfm_LBB0_260
        test r14d, r14d
        jne kfm_LBB0_260
        cmp rsi, 16385
        jb kfm_LBB0_260
        mov qword[rbp - 56], rbx
        mov rbx, qword[batch+4168]
        test rbx, rbx
        jne kfm_LBB0_296
        mov ecx, dword[batch]
        cmp ecx, 5
        je kfm_LBB0_296
        push 1
        pop rax
        cmp ecx, 6
        jne kfm_LBB0_260
        mov qword[rbp - 48], rsi
        mov r12d, edx
        call cross_volume
        test eax, eax
        je kfm_LBB0_259
        mov rbx, qword[batch+4168]
        mov edx, r12d
        mov rsi, qword[rbp - 48]
kfm_LBB0_296:
        mov dword[rbp - 64], edx
        test rbx, rbx
        je kfm_LBB0_297
kfm_LBB0_302:
        mov r12, rsi
        mov r14, rsi
        sub r14, qword[batch+4144]
        mov eax, 16384
        cmp r14, rax
        cmovae r14, rax
        dec rbx
        push 5
        pop rdi
        mov rsi, rbx
        lea rdx, [read_buffer]
        mov rcx, r14
        xor r8d, r8d
        call native_call
        lea r13, [kfm_L_str_149]
        test rax, rax
        jle kfm_LBB0_317
        mov rbx, rax
        lea r13, [kfm_L_str_149]
        cmp rax, r14
        ja kfm_LBB0_317
        mov rcx, qword[batch+4176]
        push 7
        pop rdi
        lea rsi, [read_buffer]
        mov rdx, rbx
        call kfm_stream
        lea r13, [kfm_L_str_150]
        test rax, rax
        jne kfm_LBB0_317
        add rbx, qword[batch+4144]
        mov qword[batch+4144], rbx
        cmp rbx, r12
        jae kfm_LBB0_306
kfm_LBB0_316:
        xor r13d, r13d
        jmp kfm_LBB0_317
kfm_LBB0_275:
        test ecx, ecx
        jne kfm_LBB0_278
        cmp rax, -6
        jne kfm_LBB0_278
        cmp r12d, 6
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
kfm_LBB0_278:
        lea rcx, [rax + 15]
        cmp rcx, 1
        ja kfm_LBB0_280
        cmp rax, -14
        mov dword[batch+4152], 1
        lea r13, [kfm_L_str_134]
        lea rcx, [kfm_L_str_133]
        cmove r13, rcx
kfm_LBB0_286:
        and dword[batch+4160], 0
        test rax, rax
        je kfm_LBB0_288
        cmp dword[batch+4152], 0
        je kfm_LBB0_289
kfm_LBB0_288:
        and dword[batch+4156], 0
        and qword[batch+4144], 0
        jmp kfm_LBB0_289
kfm_LBB0_297:
        mov rax, rsi
        shr rax, 32
        lea r13, [kfm_L_str_146]
        jne kfm_LBB0_317
        mov r14, rsi
        push 4
        pop rdi
        lea rsi, [source_path]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r13, [kfm_L_str_147]
        test rax, rax
        js kfm_LBB0_317
        mov rbx, rax
        mov rcx, qword[batch+4176]
        push 6
        pop rdi
        lea rsi, [dest_path]
        push 1
        pop rdx
        call kfm_stream
        test rax, rax
        je kfm_LBB0_301
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r13, [kfm_L_str_148]
        jmp kfm_LBB0_317
kfm_LBB0_280:
        lea r13, [kfm_L_str_135]
        cmp rax, -12
        je kfm_LBB0_286
        test rax, rax
        je kfm_LBB0_285
        cmp rax, -4
        jne kfm_LBB0_284
        lea r13, [kfm_L_str_136]
        jmp kfm_LBB0_286
kfm_LBB0_259:
        mov eax, dword[batch+12]
kfm_LBB0_260:
        test r13, r13
        jne kfm_LBB0_289
        test eax, eax
        je kfm_LBB0_289
        mov eax, dword[batch]
        push 4
        pop rdi
        cmp eax, 5
        je kfm_LBB0_320
        cmp eax, 6
        jne kfm_LBB0_264
        push 3
        pop rdi
        jmp kfm_LBB0_320
kfm_LBB0_264:
        shr r14d, 1
        or r14d, 2
        mov edi, r14d
kfm_LBB0_320:
        cmp eax, 7
        lea rdx, [dest_path]
        mov eax, 0
        cmove rdx, rax
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        call kfm_mutate
        cmp rax, -4
        lea r13, [kfm_L_str_138]
        lea rcx, [kfm_L_str_136]
        cmove r13, rcx
        test rax, rax
        jne kfm_LBB0_321
kfm_LBB0_290:
        mov eax, dword[batch+4128]
        test eax, eax
        push 1
        pop rbx
        je kfm_LBB0_292
        mov ecx, dword[batch+4140]
        mov dword[batch+4136], ecx
kfm_LBB0_292:
        mov ecx, dword[batch+8]
        inc ecx
        mov dword[batch+8], ecx
        cmp ecx, dword[batch+4]
        jne kfm_LBB0_274
        cmp dword[batch+4132], 0
        je kfm_LBB0_322
        mov dword[dialog], 9
        jmp kfm_LBB0_327
kfm_LBB0_322:
        cmp dword[batch+12], 0
        je kfm_LBB0_324
        xor edi, edi
        call end_batch
        jmp kfm_LBB0_327
kfm_LBB0_324:
        test eax, eax
        je kfm_LBB0_326
        mov rax, qword[transfer]
        mov eax, dword[rax + 20]
        mov dword[batch+4136], eax
kfm_LBB0_326:
        mov rax, 4294967296
        mov qword[batch+8], rax
        call clock_ticks
        mov qword[batch+4184], rax
kfm_LBB0_327:
        mov eax, ebx
        jmp kfm_LBB0_328
kfm_LBB0_306:
        mov rsi, qword[batch+4168]
        dec rsi
        push 5
        pop rdi
        lea rdx, [read_buffer]
        push 1
        pop rcx
        xor r8d, r8d
        call native_call
        lea r13, [kfm_L_str_151]
        test rax, rax
        je kfm_LBB0_307
kfm_LBB0_317:
        test r13, r13
        jne kfm_LBB0_289
        cmp qword[batch+4168], 0
        je kfm_LBB0_289
kfm_LBB0_274:
        call repaint_due
        jmp kfm_LBB0_328
kfm_LBB0_289:
        test r13, r13
        je kfm_LBB0_290
kfm_LBB0_321:
        mov rdi, r13
        call end_batch
        push 1
        pop rax
kfm_LBB0_328:
        or r15d, eax
kfm_LBB0_329:
        cmp dword[info], 0
        je kfm_LBB0_331
        call advance_info
        or r15d, eax
kfm_LBB0_331:
        test r15d, r15d
        jne kfm_LBB0_52
        jmp kfm_LBB0_53
kfm_LBB0_285:
        xor r13d, r13d
        jmp kfm_LBB0_286
kfm_LBB0_284:
        lea r13, [kfm_L_str_137]
        jmp kfm_LBB0_286
kfm_LBB0_301:
        inc rbx
        mov qword[batch+4168], rbx
        mov rsi, r14
        jmp kfm_LBB0_302
kfm_LBB0_307:
        mov eax, dword[rbp - 64]
        shl rax, 8
        mov edx, dword[rbp - 56]
        or rdx, rax
        cmp dword[batch], 6
        jne kfm_LBB0_313
        mov rax, qword[batch+4168]
        dec rax
        mov rcx, qword[batch+4176]
        lea rdi, [source_path]
        mov rsi, rdx
        mov rdx, rax
        call kfm_move_stream
        lea r13, [kfm_L_str_136]
        cmp rax, -4
        je kfm_LBB0_317
        cmp rax, -12
        jne kfm_LBB0_311
        lea r13, [kfm_L_str_152]
        jmp kfm_LBB0_317
kfm_LBB0_313:
        mov rcx, qword[batch+4176]
        push 24
        pop rdi
        lea rsi, [source_path]
        call kfm_stream
        test rax, rax
        je kfm_LBB0_315
        cmp rax, -4
        lea r13, [kfm_L_str_154]
        lea rax, [kfm_L_str_136]
        cmove r13, rax
        jmp kfm_LBB0_317
kfm_LBB0_315:
        xor edi, edi
        call close_stream
        jmp kfm_LBB0_316
kfm_LBB0_311:
        lea r13, [kfm_L_str_153]
        test rax, rax
        js kfm_LBB0_317
        and qword[batch+4168], 0
        and qword[batch+4144], 0
        xor ecx, ecx
        test rax, rax
        setne cl
        mov dword[batch+4152], ecx
        lea rcx, [kfm_L_str_133]
        cmovne rax, rcx
        mov r13, rax
        jmp kfm_LBB0_317
kfm_LBB0_167:
        test esi, esi
        push -10
        pop rcx
        push 10
        pop rax
        cmovns ecx, eax
        mov eax, r14d
        cdq
        idiv ecx
        mov rcx, qword[rbp - 72]
        add eax, dword[rcx + rbx + 4104]
        mov rdi, qword[rbp - 80]
        mov esi, eax
        call scroll_to
kfm_LBB0_169:
        and qword[last_click], 0
        jmp kfm_LBB0_186
kfm_LBB0_332:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 296
        mov edx, dword[client_width]
        mov ecx, dword[client_height]
        xor ebx, ebx
        xor edi, edi
        xor esi, esi
        mov r8d, 13421772
        call kfm_box
        mov edx, dword[client_width]
        add edx, -8
        push 4
        pop rdi
        push 19
        pop rsi
        push 18
        pop rcx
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
        lea r15, [rbp - 336]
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
        xor edi, edi
        call paint_pane
        push 1
        pop rdi
        call paint_pane
        mov r13, qword[panes]
        mov eax, dword[active]
        imul rbx, rax, 790576
        lea r14, [rbx + r13]
        cmp dword[r13 + rbx + 4120], 0
        je kfm_LBB3_6
        lea r12, [kfm_L_str_7]
        jmp kfm_LBB3_9
kfm_LBB3_6:
        cmp dword[r13 + rbx + 4124], 0
        je kfm_LBB3_8
        cmp dword[r13 + rbx + 4096], 32768
        lea rax, [kfm_L_str_8]
        lea r12, [kfm_L_str_9]
        cmove r12, rax
        jmp kfm_LBB3_9
kfm_LBB3_8:
        mov r12, qword[status]
kfm_LBB3_9:
        xor ecx, ecx
        test r12, r12
        cmove r12, r14
        mov esi, dword[client_height]
        mov edx, dword[client_width]
        mov eax, 16777164
        mov r8d, 1582386
        cmove r8d, eax
        mov r15d, 16766604
        cmove r15d, ecx
        add esi, -50
        add edx, -8
        push 4
        pop rdi
        push 16
        pop rcx
        call kfm_box
        mov esi, dword[client_height]
        add esi, -50
        push 12
        pop rdi
        mov edx, r15d
        mov rcx, r12
        call kfm_text
        mov rdi, r14
        call marked_count
        mov esi, eax
        lea r14, [rbp - 336]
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
        mov esi, dword[r13 + rbx + 4096]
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
        xor edi, edi
        lea rbx, [commands]
kfm_LBB3_10:
        cmp rdi, 12
        je kfm_LBB3_12
        mov ecx, dword[client_width]
        add ecx, -8
        mov eax, edi
        imul eax, ecx
        xor edx, edx
        push 12
        pop rsi
        div esi
        mov r13d, eax
        lea r12d, [r13 + 4]
        lea rax, [rdi + 1]
        mov qword[rbp - 64], rax
        imul eax, ecx
        xor edx, edx
        div esi
        mov r15d, eax
        sub r15d, r13d
        lea edx, [r15 - 2]
        mov qword[rbp - 56], rbx
        xor ebx, ebx
        xor r14d, r14d
        cmp rdi, 9
        setb bl
        setae r14b
        lea eax, [8*r14 + 10]
        mov dword[rbp - 44], eax
        mov esi, dword[client_height]
        add esi, -20
        mov edi, r12d
        push 15
        pop rcx
        mov r8d, 43520
        call kfm_box
        mov esi, dword[client_height]
        add esi, -20
        mov edi, r12d
        mov edx, dword[rbp - 44]
        push 15
        pop rcx
        mov r8d, 6316287
        call kfm_box
        lea rdi, [rbp - 336]
        mov r12, qword[rbp - 64]
        mov rsi, r12
        call decimal
        lea edi, [r13 + 6]
        mov esi, dword[client_height]
        add esi, -17
        push 2
        pop rdx
        mov ecx, 16777215
        lea r8, [rbp - 336]
        call small
        lea edi, [r13 + 8*r14 + 17]
        mov esi, dword[client_height]
        add esi, -17
        lea eax, [r15 + 8*rbx]
        add eax, -23
        mov rbx, qword[rbp - 56]
        cdq
        push 6
        pop rcx
        idiv ecx
        mov ecx, dword[modifier_row]
        imul rcx, rcx, 96
        mov r8, qword[rbx + rcx]
        mov edx, eax
        mov ecx, 16777215
        call small
        add rbx, 8
        mov rdi, r12
        jmp kfm_LBB3_10
kfm_LBB3_12:
        mov ecx, dword[client_height]
        mov eax, dword[client_width]
        lea edx, [rcx - 2]
        imul edx, eax
        add edx, -3
        lea esi, [rax + 2*rax]
        xor edi, edi
        mov r8, 33924950251325647
        push 2
        pop r13
kfm_LBB3_13:
        cmp edi, 3
        je kfm_LBB3_18
        mov r9d, edi
        xor r9d, 3
        mov r10, qword[frame]
        mov r11d, edx
kfm_LBB3_15:
        sub r9, 1
        jb kfm_LBB3_17
        movsxd r11, r11d
        mov qword[r10 + 4*r11 - 4], r8
        add r11d, -3
        jmp kfm_LBB3_15
kfm_LBB3_17:
        inc edi
        sub edx, esi
        jmp kfm_LBB3_13
kfm_LBB3_18:
        cmp dword[dialog], 0
        je kfm_LBB3_74
        add eax, -576
        cdq
        idiv r13d
        mov edi, eax
        add ecx, -192
        mov eax, ecx
        cdq
        idiv r13d
        mov esi, eax
        mov edx, 576
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        mov r15d, dword[dialog]
        cmp r15d, 14
        je kfm_LBB3_58
        cmp r15d, 2
        je kfm_LBB3_27
        cmp r15d, 8
        je kfm_LBB3_43
        cmp r15d, 9
        je kfm_LBB3_42
        cmp r15d, 1
        jne kfm_LBB3_45
        push 14
        pop rbx
        xor r15d, r15d
        lea r12, [reltable.paint]
        push 16
        pop r14
kfm_LBB3_25:
        cmp r15, 32
        je kfm_LBB3_74
        movsxd rcx, dword[r15 + r12]
        add rcx, r12
        mov edi, r14d
        mov esi, ebx
        mov edx, 15330802
        call dialog_text
        add r15, 4
        add ebx, 20
        jmp kfm_LBB3_25
kfm_LBB3_27:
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
        lea r12, [rbp - 336]
        push 28
        pop r13
        xor eax, eax
kfm_LBB3_28:
        cmp r15, 53
        ja kfm_LBB3_40
        cmp ebx, 161
        jge kfm_LBB3_40
        mov rcx, qword[disk_choices]
        bt rcx, r15
        jae kfm_LBB3_34
        lea r14d, [rax + 1]
        cmp eax, dword[volume_scroll]
        jb kfm_LBB3_39
        mov rdi, r12
        cmp r15, 47
        ja kfm_LBB3_35
        mov esi, r15d
        call volume_path
        jmp kfm_LBB3_36
kfm_LBB3_34:
        mov r14d, eax
        jmp kfm_LBB3_39
kfm_LBB3_35:
        push 16
        pop rsi
        lea rdx, [kfm_L_str_50]
        call copy_text
        movzx eax, byte[rbp - 322]
        add eax, r15d
        add al, -48
        mov byte[rbp - 322], al
kfm_LBB3_36:
        mov eax, dword[volume_choice]
        cmp r15, rax
        jne kfm_LBB3_38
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
kfm_LBB3_38:
        lea esi, [rbx + 3]
        mov edi, r13d
        mov edx, 15330802
        mov rcx, r12
        call dialog_text
        add ebx, 24
kfm_LBB3_39:
        inc r15
        mov eax, r14d
        jmp kfm_LBB3_28
kfm_LBB3_40:
        mov edi, dword[volume_choice]
        call optical_drive
        test eax, eax
        js kfm_LBB3_74
        lea rcx, [kfm_L_str_51]
        push 41
        pop rsi
        mov edi, 188
        jmp kfm_LBB3_72
kfm_LBB3_42:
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
        lea r14, [rbp - 336]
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
        jmp kfm_LBB3_72
kfm_LBB3_43:
        lea rsi, [info_path]
        lea rbx, [rbp - 336]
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
        je kfm_LBB3_61
        lea rcx, [kfm_L_str_68]
        push 16
        pop rdi
        mov esi, 140
        jmp kfm_LBB3_72
kfm_LBB3_45:
        call name_dialog
        test eax, eax
        je kfm_LBB3_63
        mov ebx, dword[view_start]
        mov r13d, dword[caret]
        cmp ebx, r13d
        jbe kfm_LBB3_48
        and dword[view_start], 0
        xor ebx, ebx
kfm_LBB3_48:
        xor r12d, r12d
        mov r14d, ebx
kfm_LBB3_49:
        cmp r14d, r13d
        jae kfm_LBB3_52
        mov edi, r14d
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        add r12d, eax
        mov edi, r14d
        call next_char
        mov r14d, eax
        jmp kfm_LBB3_49
kfm_LBB3_51:
        mov rdi, rsi
        call name_cells
        sub r12d, eax
        mov edi, ebx
        call next_char
        mov ebx, eax
        mov dword[view_start], eax
kfm_LBB3_52:
        mov esi, ebx
        lea rax, [prompt]
        add rsi, rax
        cmp r12d, 67
        jae kfm_LBB3_51
        lea rdi, [rbp - 336]
        push 66
        pop rdx
        call clipped
        cmp r15d, 10
        je kfm_LBB3_82
        cmp r15d, 11
        je kfm_LBB3_80
        cmp r15d, 12
        je kfm_LBB3_81
        cmp r15d, 13
        jne kfm_LBB3_83
        mov eax, dword[active]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        call marked_count
        lea rcx, [kfm_L_str_72]
        jmp kfm_LBB3_84
kfm_LBB3_58:
        cmp dword[batch+12], 0
        je kfm_LBB3_64
        mov eax, dword[batch]
        cmp eax, 5
        jne kfm_LBB3_65
        lea rsi, [kfm_L_str_33]
        jmp kfm_LBB3_66
kfm_LBB3_61:
        cmp dword[totals+24], 0
        je kfm_LBB3_74
        lea rcx, [kfm_L_str_69]
        push 16
        pop rdi
        mov esi, 140
        mov edx, 16766604
        jmp kfm_LBB3_73
kfm_LBB3_63:
        cmp r15d, 6
        lea rax, [kfm_L_str_53]
        lea rdx, [kfm_L_str_54]
        cmove rdx, rax
        cmp r15d, 5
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
        jmp kfm_LBB3_72
kfm_LBB3_64:
        lea rsi, [kfm_L_str_32]
        jmp kfm_LBB3_66
kfm_LBB3_65:
        cmp eax, 6
        lea rax, [kfm_L_str_34]
        lea rsi, [kfm_L_str_35]
        cmove rsi, rax
kfm_LBB3_66:
        lea rbx, [rbp - 336]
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
        je kfm_LBB3_69
        call progress_name
        lea rdi, [batch+32]
        mov rsi, rax
        call compare_text
        test eax, eax
        je kfm_LBB3_69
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
kfm_LBB3_69:
        mov r14d, -576
        mov eax, dword[client_width]
        add eax, r14d
        cdq
        idiv r13d
        lea edi, [rax + 16]
        mov r15d, -192
        mov eax, dword[client_height]
        add eax, r15d
        cdq
        idiv r13d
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
        idiv r13d
        add r15d, dword[client_height]
        lea edi, [rax + 16]
        mov eax, r15d
        cdq
        idiv r13d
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
        je kfm_LBB3_75
        lea rcx, [kfm_L_str_39]
        push 16
        pop rdi
        push 126
kfm_LBB3_71:
        pop rsi
kfm_LBB3_72:
        mov edx, 11320525
kfm_LBB3_73:
        call dialog_text
kfm_LBB3_74:
        mov edi, dword[client_width]
        mov esi, dword[client_height]
        call present
        add rsp, 296
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB3_75:
        cmp dword[batch+4156], 0
        je kfm_LBB3_77
        mov rsi, qword[batch+4144]
        lea rbx, [rbp - 336]
        mov rdi, rbx
        call decimal
        push 24
        pop rsi
        mov rdi, rbx
        call ft_length
        mov eax, eax
        lea rdi, [rax + rbp]
        add rdi, -336
        cmp dword[batch], 7
        lea rax, [kfm_L_str_40]
        lea rsi, [kfm_L_str_41]
        cmove rsi, rax
        call ft_append
        push 16
        pop rdi
        push 126
        pop rsi
        mov edx, 11320525
        mov rcx, rbx
        jmp kfm_LBB3_73
kfm_LBB3_77:
        cmp qword[batch+4168], 0
        je kfm_LBB3_96
        cmp dword[batch+4128], 0
        je kfm_LBB3_97
        mov eax, dword[batch+4136]
        add rax, qword[transfer]
        jmp kfm_LBB3_98
kfm_LBB3_80:
        lea rcx, [kfm_L_str_52]
        jmp kfm_LBB3_84
kfm_LBB3_81:
        lea rcx, [kfm_L_str_53]
        jmp kfm_LBB3_84
kfm_LBB3_82:
        lea rcx, [kfm_L_str_73]
        jmp kfm_LBB3_84
kfm_LBB3_83:
        cmp r15d, 4
        lea rax, [kfm_L_str_74]
        lea rcx, [kfm_L_str_75]
        cmove rcx, rax
kfm_LBB3_84:
        add r15d, -14
        cmp r15d, -3
        push 14
        pop rax
        push 20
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
        lea edi, [rax + 16]
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ecx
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
        mov dword[rbp - 64], edx
        cmovb ecx, eax
        mov dword[rbp - 44], ecx
        mov r14d, dword[view_start]
        xor eax, eax
        mov qword[rbp - 56], rax
        xor r13d, r13d
        xor ebx, ebx
kfm_LBB3_85:
        cmp r14d, dword[rbp - 64]
        jae kfm_LBB3_88
        mov edi, r14d
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        mov r15d, eax
        add r15d, ebx
        cmp r15d, 66
        ja kfm_LBB3_88
        mov edi, r14d
        call next_char
        mov r14d, eax
        cmp eax, dword[rbp - 44]
        mov rax, qword[rbp - 56]
        cmovbe eax, r15d
        mov qword[rbp - 56], rax
        cmovbe r13d, r15d
        mov ebx, r15d
        jmp kfm_LBB3_85
kfm_LBB3_88:
        sub ebx, r13d
        je kfm_LBB3_90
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
kfm_LBB3_90:
        push 20
        pop rdi
        push 47
        pop rsi
        lea rcx, [rbp - 336]
        mov edx, 15330802
        call dialog_text
        mov eax, dword[anchor]
        cmp eax, dword[caret]
        jne kfm_LBB3_92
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
kfm_LBB3_92:
        mov eax, dword[dialog]
        lea ecx, [rax - 14]
        cmp ecx, -3
        jae kfm_LBB3_94
        lea rcx, [kfm_L_str_79]
        jmp kfm_LBB3_95
kfm_LBB3_94:
        xor ecx, ecx
        cmp eax, 13
        setne cl
        xor ecx, dword[active]
        imul rsi, rcx, 790576
        add rsi, qword[panes]
        lea rbx, [rbp - 336]
        push 53
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [kfm_L_str_76]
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
        lea rax, [kfm_L_str_79]
        lea rcx, [kfm_L_str_78]
        cmovb rcx, rax
kfm_LBB3_95:
        push 2
        pop r12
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
        idiv r12d
        lea edi, [rax + 336]
        mov r15d, -192
        mov eax, dword[client_height]
        add eax, r15d
        cdq
        idiv r12d
        mov r14d, 134
        lea esi, [rax + r14]
        push 98
        pop rdx
        mov r13d, r12d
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
        lea rcx, [kfm_L_str_80]
        mov edi, 370
        mov esi, 138
        mov edx, 15330802
        call dialog_text
        lea rcx, [kfm_L_str_81]
        mov edi, 476
        mov esi, 138
        mov edx, 15330802
        jmp kfm_LBB3_73
kfm_LBB3_96:
        lea rcx, [kfm_L_str_45]
        push 16
        pop rdi
        push 122
        jmp kfm_LBB3_71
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
        mov rbx, qword[rax]
        mov r15d, -576
        mov eax, dword[client_width]
        add eax, r15d
        cdq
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
        lea r14, [rbp - 336]
        mov rdi, r14
        call ft_number
        lea rsi, [kfm_L_str_42]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        cmp dword[batch], 6
        lea rcx, [kfm_L_str_43]
        lea rsi, [kfm_L_str_44]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        push 16
        pop rdi
        push 126
        pop rsi
        mov edx, 11320525
        mov rcx, r14
        jmp kfm_LBB3_73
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
        lea rax, [kfm_L_str_82]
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
        mov ecx, dword[client_height]
        lea eax, [rcx - 120]
        push 10
        pop rsi
        cdq
        idiv esi
        imul esi, eax, 10
        xor edx, edx
        cmp ecx, 140
        jl kfm_LBB5_1
        mov r8d, dword[rdi + 4096]
        mov ecx, r8d
        sub ecx, eax
        jle kfm_LBB5_1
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
        jmp kfm_LBB5_4
kfm_LBB5_1:
        xor ecx, ecx
kfm_LBB5_4:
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
        sub rsp, 72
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
        je kfm_LBB7_10
        call name_dialog
        test r15b, 4
        je kfm_LBB7_30
        test eax, eax
        je kfm_LBB7_30
        cmp r14d, 30
        jne kfm_LBB7_21
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov dword[caret], eax
        and dword[anchor], 0
kfm_LBB7_9:
        and qword[edit_error], 0
        jmp kfm_LBB7_34
kfm_LBB7_10:
        mov r12, qword[panes]
        mov ecx, dword[active]
        and qword[status], 0
        test r15b, 3
        je kfm_LBB7_16
        cmp r14d, 63
        jne kfm_LBB7_16
        call current
        test rax, rax
        je kfm_LBB7_34
        test byte[rax + 12], 2
        jne kfm_LBB7_34
        mov rsi, qword[rax + 16]
        push 13
        jmp kfm_LBB7_15
kfm_LBB7_16:
        test r15b, 3
        je kfm_LBB7_24
        cmp r14d, 64
        jne kfm_LBB7_24
        call current
        test rax, rax
        je kfm_LBB7_34
        test byte[rax + 12], 2
        jne kfm_LBB7_34
        mov rsi, qword[rax + 16]
        push 10
kfm_LBB7_15:
        pop rdi
        call begin_name
        jmp kfm_LBB7_34
kfm_LBB7_21:
        lea ecx, [r14 - 45]
        cmp ecx, 1
        ja kfm_LBB7_27
        mov eax, dword[caret]
        mov ebx, dword[anchor]
        cmp eax, ebx
        jne kfm_LBB7_41
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov ebx, eax
        xor r15d, r15d
        jmp kfm_LBB7_42
kfm_LBB7_24:
        lea edx, [r14 - 59]
        test r15b, 8
        je kfm_LBB7_36
        cmp edx, 1
        ja kfm_LBB7_36
        xor edi, edi
        cmp r14d, 60
        sete dil
        call choose_disk
        jmp kfm_LBB7_34
kfm_LBB7_27:
        cmp r14d, 47
        jne kfm_LBB7_30
        lea rdi, [name_shortcut.edit_scratch]
        mov esi, 4096
        call text_clip_read
        test rax, rax
        jle kfm_LBB7_53
        lea rdi, [name_shortcut.edit_scratch]
        push 1
        pop rdx
        mov esi, eax
        call replace_text
        jmp kfm_LBB7_34
kfm_LBB7_30:
        test r15b, 3
        je kfm_LBB7_33
        test eax, eax
        je kfm_LBB7_33
        push 1
        pop rsi
        mov edi, r14d
        call move_editor
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        jne kfm_LBB7_35
kfm_LBB7_33:
        mov edi, r14d
        mov esi, ebx
        call dialog_key
kfm_LBB7_34:
        xor eax, eax
kfm_LBB7_35:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB7_36:
        imul r13, rcx, 790576
        lea rbx, [r12 + r13]
        test r15b, 8
        je kfm_LBB7_46
        cmp r14d, 28
        jne kfm_LBB7_46
        mov rdi, rbx
        call marked_count
        mov dword[info+4], eax
        test eax, eax
        je kfm_LBB7_59
        xorps xmm0, xmm0
        movaps dqword[totals+16], xmm0
        movaps dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        xor eax, eax
kfm_LBB7_40:
        mov dword[info+8], eax
        call clock_ticks
        mov qword[info+16], rax
        mov dword[info], 1
        mov dword[dialog], 8
        call advance_info
        jmp kfm_LBB7_34
kfm_LBB7_41:
        mov r15d, ebx
        cmovb r15d, eax
        cmova ebx, eax
kfm_LBB7_42:
        mov esi, ebx
        sub esi, r15d
        jbe kfm_LBB7_44
        mov eax, r15d
        lea rdi, [prompt]
        add rdi, rax
        call text_clip_push
        test rax, rax
        js kfm_LBB7_54
kfm_LBB7_44:
        cmp r14d, 45
        jne kfm_LBB7_9
        mov dword[anchor], r15d
        mov dword[caret], ebx
        lea rdi, [kfm_L_str_14]
        xor esi, esi
        xor edx, edx
        call replace_text
        jmp kfm_LBB7_9
kfm_LBB7_46:
        test r15b, 7
        je kfm_LBB7_56
        cmp r14d, 17
        jne kfm_LBB7_56
        call current
        test rax, rax
        je kfm_LBB7_34
        test byte[rax + 12], 1
        jne kfm_LBB7_34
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
        lea r14, [kfm_L_str_113]
        cmp byte[rax + rbx], 0
        jne kfm_LBB7_93
        lea rdx, [kfm_L_str_112]
        lea rcx, [set_wallpaper.argument]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns kfm_LBB7_34
        jmp kfm_LBB7_93
kfm_LBB7_53:
        lea rax, [kfm_L_str_84]
        jmp kfm_LBB7_55
kfm_LBB7_54:
        lea rax, [kfm_L_str_83]
kfm_LBB7_55:
        mov qword[edit_error], rax
        jmp kfm_LBB7_34
kfm_LBB7_56:
        test r15b, 4
        je kfm_LBB7_62
        lea esi, [r14 - 61]
        cmp esi, 3
        ja kfm_LBB7_62
        mov rdi, rbx
        call sort_pane
        jmp kfm_LBB7_34
kfm_LBB7_59:
        cmp dword[r12 + r13 + 4096], 0
        je kfm_LBB7_34
        mov eax, dword[r12 + r13 + 4100]
        imul rax, rax, 24
        test byte[rax + rbx + 4156], 2
        jne kfm_LBB7_34
        lea r14, [r12 + r13]
        add r14, 4100
        xorps xmm0, xmm0
        movaps dqword[totals+16], xmm0
        movaps dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        mov eax, dword[r14]
        jmp kfm_LBB7_40
kfm_LBB7_62:
        test r15b, 15
        je kfm_LBB7_65
        xor eax, eax
        cmp edx, 10
        jb kfm_LBB7_35
        lea edx, [r14 - 87]
        cmp edx, 2
        jb kfm_LBB7_35
kfm_LBB7_65:
        test r15b, 4
        je kfm_LBB7_76
        lea eax, [r14 - 45]
        cmp eax, 1
        ja kfm_LBB7_76
        cmp r14d, 45
        setne r15b
        mov r14, qword[media_generation]
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        mov esi, eax
        lea eax, [rsi - 4096]
        lea rcx, [kfm_L_str_114]
        cmp eax, -4095
        jb kfm_LBB7_147
        mov rdi, rbx
        mov qword[rbp - 56], rsi
        call ft_directory
        test eax, eax
        je kfm_LBB7_125
        call ft_allocate
        test eax, eax
        lea rcx, [kfm_L_str_114]
        je kfm_LBB7_147
        xor eax, eax
        mov al, r15b
        add eax, 3
        mov r15, qword[transfer]
        mov dword[r15], 826690635
        mov qword[r15 + 8], r14
        mov dword[r15 + 4], eax
        and dword[r15 + 16], 0
        mov r8, qword[rbp - 56]
        mov eax, r8d
        and r8d, 4088
        lea ecx, [r8 + 8]
        add r8d, 32
        mov dword[ft_used], r8d
        mov dword[r15 + 20], r8d
        xor edx, edx
kfm_LBB7_71:
        cmp rcx, rdx
        je kfm_LBB7_106
        cmp rdx, rax
        jae kfm_LBB7_74
        mov sil, byte[rbx + rdx]
        jmp kfm_LBB7_75
kfm_LBB7_74:
        xor esi, esi
kfm_LBB7_75:
        mov byte[r15 + rdx + 24], sil
        inc rdx
        jmp kfm_LBB7_71
kfm_LBB7_76:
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
        lea r15, [kfm_L_str_122]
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
        mov dword[rbp - 56], eax
        test eax, eax
        je kfm_LBB7_124
        cmp qword[r13 + 8], r14
        jne kfm_LBB7_164
        mov dword[ft_used], ebx
        lea esi, [rbx - 24]
        lea rdi, [r13 + 24]
        mov qword[rbp - 64], rdi
        mov dword[rbp - 44], esi
        call ft_length
        lea r15, [kfm_L_str_124]
        test eax, eax
        je kfm_LBB7_124
        mov r14d, eax
        cmp eax, dword[rbp - 44]
        je kfm_LBB7_124
        cmp r14d, 4095
        ja kfm_LBB7_124
        mov rdi, qword[rbp - 64]
        mov esi, r14d
        call ft_directory
        test eax, eax
        je kfm_LBB7_124
        and r14d, -8
        add r14, 32
        mov eax, dword[r13 + 20]
        cmp r14, rax
        jne kfm_LBB7_124
        lea r15, [kfm_L_str_125]
        sub ebx, eax
        jb kfm_LBB7_124
        push 24
        pop rcx
        mov eax, ebx
        xor edx, edx
        div ecx
        cmp dword[rbp - 56], eax
        ja kfm_LBB7_124
        cmp r12d, 3
        lea rax, [kfm_L_str_126]
        lea rsi, [kfm_L_str_127]
        cmove rsi, rax
        lea rdi, [ft_message]
        call ft_append
        mov esi, dword[r13 + 16]
        mov rdi, rax
        call ft_number
        cmp dword[r13 + 16], 1
        lea rcx, [kfm_L_str_128]
        lea rsi, [kfm_L_str_129]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        and qword[status], 0
        push 1
        pop rdi
        call paste_pass
        jmp kfm_LBB7_34
kfm_LBB7_92:
        lea r14, [kfm_L_str_111]
kfm_LBB7_93:
        mov qword[status], r14
        jmp kfm_LBB7_34
kfm_LBB7_94:
        test r15b, 4
        je kfm_LBB7_98
        cmp r14d, 19
        jne kfm_LBB7_98
        cmp dword[r12 + r13 + 4096], 0
        je kfm_LBB7_139
        mov edx, dword[r12 + r13 + 4100]
        imul rax, rdx, 24
        mov rsi, qword[rax + rbx + 4160]
        mov rdi, rbx
        call reload_at
        jmp kfm_LBB7_34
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
        lea r8, [r12 + r13]
        add r8, 4096
        lea rcx, [r15 + 24]
        mov qword[rbp - 104], rcx
        lea rcx, [r15 + 16]
        mov qword[rbp - 80], rcx
        xor edi, edi
        xor r14d, r14d
        mov qword[rbp - 96], r15
        mov dword[rbp - 68], eax
        mov qword[rbp - 88], r8
kfm_LBB7_107:
        mov ecx, dword[r8]
        cmp r14, rcx
        jae kfm_LBB7_136
        imul rcx, r14, 24
        mov dl, byte[rcx + rbx + 4156]
        test dl, 2
        jne kfm_LBB7_122
        test eax, eax
        je kfm_LBB7_111
        test dl, 4
        jne kfm_LBB7_112
        jmp kfm_LBB7_122
kfm_LBB7_111:
        mov edx, dword[r8 + 4]
        cmp r14, rdx
        jne kfm_LBB7_122
kfm_LBB7_112:
        mov r15, rsi
        lea rax, [rcx + rbx]
        add rax, 4144
        mov r13, qword[rax + 16]
        mov rcx, qword[rax]
        mov qword[rbp - 56], rcx
        mov ecx, dword[rax + 8]
        mov dword[rbp - 44], ecx
        movzx eax, byte[rax + 13]
        mov dword[rbp - 64], eax
        mov rdi, r13
        mov esi, 4096
        call ft_name
        test eax, eax
        je kfm_LBB7_140
        mov r12d, eax
        lea rdi, [ft_source]
        mov rsi, qword[rbp - 104]
        mov rdx, r13
        mov ecx, eax
        call ft_join
        test eax, eax
        je kfm_LBB7_140
        mov eax, r12d
        and eax, -8
        lea ecx, [rax + 24]
        mov edx, 1048576
        mov rsi, r15
        sub edx, esi
        cmp ecx, edx
        ja kfm_LBB7_146
        add eax, 8
        mov edx, esi
        mov r15, qword[rbp - 96]
        mov rdi, qword[rbp - 56]
        mov qword[r15 + rdx], rdi
        mov edi, dword[rbp - 44]
        mov dword[r15 + rdx + 8], edi
        mov edi, dword[rbp - 64]
        mov dword[r15 + rdx + 12], edi
        mov r9d, r12d
        add rdx, qword[rbp - 80]
        xor edi, edi
kfm_LBB7_116:
        cmp rax, rdi
        je kfm_LBB7_121
        cmp rdi, r9
        jae kfm_LBB7_119
        mov r8b, byte[r13 + rdi]
        jmp kfm_LBB7_120
kfm_LBB7_119:
        xor r8d, r8d
kfm_LBB7_120:
        mov byte[rdx + rdi], r8b
        inc rdi
        jmp kfm_LBB7_116
kfm_LBB7_121:
        add esi, ecx
        mov dword[ft_used], esi
        mov edi, dword[r15 + 16]
        inc edi
        mov dword[r15 + 16], edi
        mov eax, dword[rbp - 68]
        mov r8, qword[rbp - 88]
kfm_LBB7_122:
        inc r14
        jmp kfm_LBB7_107
kfm_LBB7_123:
        lea r15, [kfm_L_str_121]
kfm_LBB7_124:
        mov qword[status], r15
        jmp kfm_LBB7_34
kfm_LBB7_125:
        lea rcx, [kfm_L_str_114]
        jmp kfm_LBB7_147
kfm_LBB7_126:
        mov eax, r14d
        and eax, -257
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
        lea rcx, [kfm_L_str_118]
        jmp kfm_LBB7_147
kfm_LBB7_139:
        mov rdi, rbx
        call load_pane
        jmp kfm_LBB7_34
kfm_LBB7_140:
        lea rcx, [kfm_L_str_115]
        jmp kfm_LBB7_147
kfm_LBB7_141:
        lea rcx, [kfm_L_str_117]
        jmp kfm_LBB7_147
kfm_LBB7_142:
        mov rdi, rbx
        xor esi, esi
kfm_LBB7_105:
        call mark_items
        jmp kfm_LBB7_34
kfm_LBB7_143:
        mov eax, r14d
        and eax, -257
        cmp eax, 55
        jne kfm_LBB7_127
        push 2
        jmp kfm_LBB7_103
kfm_LBB7_145:
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea rax, [kfm_L_str_119]
        lea rcx, [kfm_L_str_120]
        cmove rcx, rax
        jmp kfm_LBB7_147
kfm_LBB7_146:
        lea rcx, [kfm_L_str_116]
kfm_LBB7_147:
        mov qword[status], rcx
        jmp kfm_LBB7_34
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
        xor ecx, 1
        mov dword[active], ecx
        jmp kfm_LBB7_34
kfm_LBB7_151:
        cmp eax, 82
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
        jmp kfm_LBB7_34
kfm_LBB7_163:
        mov rdi, rbx
        call go_parent
        jmp kfm_LBB7_34
kfm_LBB7_164:
        lea r15, [kfm_L_str_123]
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
        jmp kfm_LBB7_34
kfm_LBB7_172:
        push 1
        pop rdi
kfm_LBB7_170:
        call open_item
        jmp kfm_LBB7_34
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
        je kfm_LBB7_35
        cmp r14d, 339
        je kfm_LBB7_184
        cmp r14d, 66
        je kfm_LBB7_184
        cmp r14d, 67
        je kfm_LBB7_187
        cmp r14d, 88
        je kfm_LBB7_35
        cmp r14d, 65
        jne kfm_LBB7_34
        push 3
        jmp kfm_LBB7_185
kfm_LBB7_184:
        push 7
kfm_LBB7_185:
        pop rdi
        call begin_action
        jmp kfm_LBB7_34
kfm_LBB7_187:
        xor eax, eax
        test r15b, 15
        jne kfm_LBB7_35
        push 4
        jmp kfm_LBB7_185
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
        je kfm_LBB8_2
        add dword[r14 + 4100], ecx
        mov dword[r14 + 4104], ebx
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
kfm_LBB9_1:
        cmp r12d, 16
        je kfm_LBB9_41
        mov ebx, dword[info+12]
        test ebx, ebx
        je kfm_LBB9_9
        dec ebx
        shl rbx, 4
        mov eax, dword[rbx + r13 + 24]
        mov byte[rax + r15], 0
        movsxd rdx, dword[rbx + r13 + 36]
        test rdx, rdx
        je kfm_LBB9_13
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
        je kfm_LBB9_15
        test rax, rax
        jne kfm_LBB9_7
        cmp dword[rbx + r13 + 32], 0
        je kfm_LBB9_8
kfm_LBB9_7:
        mov dword[totals+24], 1
kfm_LBB9_8:
        mov rdi, r14
        call close_info_frame
        jmp kfm_LBB9_18
kfm_LBB9_9:
        mov eax, dword[info+8]
        mov rcx, qword[rbp - 48]
        cmp eax, dword[rcx]
        je kfm_LBB9_43
        lea ecx, [rax + 1]
        mov dword[info+8], ecx
        imul rbx, rax, 24
        mov rcx, qword[rbp - 56]
        mov cl, byte[rbx + rcx + 4156]
        test cl, 2
        jne kfm_LBB9_39
        cmp dword[info+4], 0
        je kfm_LBB9_19
        test cl, 4
        jne kfm_LBB9_20
        jmp kfm_LBB9_39
kfm_LBB9_13:
        push 4
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kfm_LBB9_17
        lea rcx, [rbx + r13]
        add rcx, 36
        inc eax
        mov dword[rcx], eax
        mov eax, dword[rcx - 8]
        mov dword[rcx - 4], eax
        jmp kfm_LBB9_39
kfm_LBB9_15:
        mov eax, dword[rbx + r13 + 32]
        test eax, eax
        je kfm_LBB9_25
        lea rcx, [rbx + r13]
        add rcx, 32
        dec eax
        mov dword[rcx], eax
        jmp kfm_LBB9_39
kfm_LBB9_17:
        mov dword[totals+24], 1
kfm_LBB9_18:
        dec dword[info+12]
kfm_LBB9_39:
        inc r12d
        jmp kfm_LBB9_1
kfm_LBB9_19:
        mov rcx, qword[rbp - 48]
        cmp eax, dword[rcx + 4]
        jne kfm_LBB9_39
kfm_LBB9_20:
        mov rdi, qword[rbp - 56]
        lea r14, [rbx + rdi]
        add r14, 4144
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm_LBB9_38
        cmp dword[info+4], 0
        jne kfm_LBB9_23
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, r15
        call copy_text
        mov rax, qword[rbp - 48]
        mov eax, dword[rax]
        mov dword[info+8], eax
kfm_LBB9_23:
        mov rax, qword[rbp - 56]
        add rax, rbx
        add rax, 4156
        test byte[rax], 1
        jne kfm_LBB9_28
        movaps xmm0, dqword[kfm_LCPI9_0]
        movlps xmm0, qword[r14]
        jmp kfm_LBB9_27
kfm_LBB9_25:
        inc dword[rbx + r13 + 28]
        test byte[read_buffer], 16
        jne kfm_LBB9_32
        movaps xmm0, dqword[kfm_LCPI9_0]
        movlps xmm0, qword[read_buffer+8]
kfm_LBB9_27:
        paddq xmm0, dqword[totals]
        movdqa dqword[totals], xmm0
        jmp kfm_LBB9_39
kfm_LBB9_28:
        inc qword[totals+16]
        push -1
        pop rax
        mov edi, eax
kfm_LBB9_29:
        inc edi
        cmp byte[rdi + r15], 0
        jne kfm_LBB9_29
kfm_LBB9_31:
        call push_info
        jmp kfm_LBB9_39
kfm_LBB9_32:
        inc qword[totals+16]
        mov eax, dword[r14]
        lea ebx, [rax + 1]
        cmp ebx, 4095
        ja kfm_LBB9_38
        cmp dword[info+12], 2048
        je kfm_LBB9_38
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
        je kfm_LBB9_36
        mov ecx, eax
        lea rdx, [read_buffer]
        cmp byte[rcx + rdx + 32], 0
        je kfm_LBB9_40
kfm_LBB9_36:
        lea rdi, [rbp - 85]
        lea rsi, [read_buffer+16]
        call alias_name
        mov rdi, qword[rbp - 72]
        mov esi, r14d
        lea rdx, [rbp - 85]
        call copy_text
        test eax, eax
        je kfm_LBB9_38
        mov ecx, eax
        cmp byte[rbp + rcx - 85], 0
        je kfm_LBB9_40
kfm_LBB9_38:
        mov dword[totals+24], 1
        jmp kfm_LBB9_39
kfm_LBB9_40:
        mov rcx, qword[rbp - 64]
        mov byte[rcx + r15], 47
        add eax, ebx
        mov edi, eax
        jmp kfm_LBB9_31
kfm_LBB9_41:
        call clock_ticks
        mov rcx, rax
        mov rdx, rax
        sub rdx, qword[info+16]
        xor eax, eax
        cmp rdx, 5
        jb kfm_LBB9_45
        mov qword[info+16], rcx
        jmp kfm_LBB9_44
kfm_LBB9_43:
        and dword[info], 0
kfm_LBB9_44:
        push 1
        pop rax
kfm_LBB9_45:
        add rsp, 56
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
        cmp r8d, 26
        cmovae r10d, edx
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
        cmp r8d, 26
        mov r11d, ecx
        cmovb r11d, r9d
        cmp r10d, r11d
        jne kfm_LBB10_3
        inc rax
        jmp kfm_LBB10_1
kfm_LBB10_2:
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
        xor edx, edx
kfm_LBB10_3:
        lea esi, [rdx - 65]
        lea eax, [rdx + 32]
        cmp esi, 26
        cmovae eax, edx
        cmp r8d, 26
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
        sub rsp, 56
        mov rbx, rdi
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
        js kfm_LBB12_46
        mov eax, dword[rbx + 4116]
        cmp byte[rbx + rax], 0
        je kfm_LBB12_8
        mov eax, dword[rbx + 4096]
        lea ecx, [rax + 1]
        mov dword[rbx + 4096], ecx
        imul rax, rax, 24
        mov cl, byte[rbx + rax + 4156]
        and cl, -8
        or cl, 3
        mov byte[rbx + rax + 4156], cl
        mov byte[rbx + rax + 4158], 1
        lea rcx, [kfm_L_str_6]
        mov qword[rbx + rax + 4160], rcx
kfm_LBB12_8:
        lea r14, [read_buffer]
        push 13
        pop r15
        push 105
        pop r12
kfm_LBB12_9:
        mov r8d, 16384
        mov rdi, r15
        mov rsi, r12
        mov rdx, qword[rbp - 56]
        mov rcx, r14
        call native_call
        test rax, rax
        jle kfm_LBB12_47
        shr eax, 10
        xor ecx, ecx
        mov qword[rbp - 64], rax
kfm_LBB12_11:
        cmp eax, ecx
        jbe kfm_LBB12_44
        cmp dword[rbx + 4096], 32768
        je kfm_LBB12_13
        mov ecx, ecx
        mov r15, rcx
        shl r15, 10
        cmp byte[r15 + r14 + 32], 0
        mov qword[rbp - 72], rcx
        je kfm_LBB12_16
        add r14, r15
        add r14, 32
        jmp kfm_LBB12_17
kfm_LBB12_16:
        lea rsi, [r15 + r14]
        add rsi, 16
        lea r14, [rbp - 85]
        mov rdi, r14
        call alias_name
kfm_LBB12_17:
        mov rdi, r14
        mov esi, 984
        call ft_length
        cmp eax, 984
        je kfm_LBB12_13
        mov r13d, eax
        inc r13d
        cmp r13d, dword[rbx + 4136]
        jbe kfm_LBB12_19
        mov r12d, dword[name_blocks]
        lea rsi, [name_owner]
        mov rcx, rsi
        xor eax, eax
        mov rdx, qword[rbp - 48]
kfm_LBB12_21:
        cmp r12, rax
        je kfm_LBB12_26
        cmp qword[rcx], 0
        je kfm_LBB12_24
        inc rax
        add rcx, 8
        jmp kfm_LBB12_21
kfm_LBB12_19:
        mov rax, qword[rbp - 48]
        mov r12, qword[rax]
        jmp kfm_LBB12_30
kfm_LBB12_24:
        cmp r12d, eax
        jne kfm_LBB12_25
kfm_LBB12_26:
        cmp r12d, 1024
        je kfm_LBB12_13
        lea edi, [r12 + 1]
        call resize_names
        test eax, eax
        je kfm_LBB12_13
        mov rax, r12
        mov rdx, qword[rbp - 48]
        lea rsi, [name_owner]
        jmp kfm_LBB12_29
kfm_LBB12_25:
        mov r12d, eax
kfm_LBB12_29:
        mov qword[rsi + 8*rax], rdx
        shl r12d, 16
        add r12, qword[name_base]
        mov qword[rbx + 4128], r12
        mov dword[rbx + 4136], 65536
kfm_LBB12_30:
        lea rax, [read_buffer]
        add rax, r15
        mov ecx, r13d
        xor edx, edx
kfm_LBB12_31:
        cmp rcx, rdx
        je kfm_LBB12_33
        mov sil, byte[r14 + rdx]
        mov byte[r12 + rdx], sil
        inc rdx
        jmp kfm_LBB12_31
kfm_LBB12_33:
        add qword[rbx + 4128], rcx
        sub dword[rbx + 4136], r13d
        test r12, r12
        je kfm_LBB12_13
        mov ecx, dword[rbx + 4096]
        lea edx, [rcx + 1]
        mov dword[rbx + 4096], edx
        imul r13, rcx, 24
        mov qword[rbx + r13 + 4160], r12
        lea rdx, [read_buffer]
        mov rcx, qword[r15 + rdx + 8]
        mov qword[rbx + r13 + 4144], rcx
        mov al, byte[rax]
        mov byte[rbx + r13 + 4157], al
        mov ecx, dword[r15 + rdx + 28]
        mov dword[rbx + r13 + 4152], ecx
        shr al, 4
        and al, 1
        mov cl, byte[rbx + r13 + 4156]
        and cl, -8
        or cl, al
        mov byte[rbx + r13 + 4156], cl
        test al, al
        jne kfm_LBB12_35
        mov rdi, r12
        call extension
        mov r14, rax
        mov al, 2
        cmp r14, r12
        je kfm_LBB12_43
        cmp byte[r14], 0
        je kfm_LBB12_43
        mov r15d, dword[icon_count]
        shl r15, 4
        add r15, 16
        xor ecx, ecx
kfm_LBB12_39:
        lea r12, [rcx + 16]
        cmp r15, r12
        je kfm_LBB12_40
        lea rax, [icon_rules]
        mov rsi, qword[rcx + rax]
        mov rdi, r14
        call compare_text
        mov rcx, r12
        test eax, eax
        jne kfm_LBB12_39
        lea rax, [icon_rules]
        mov eax, dword[r12 + rax - 8]
        jmp kfm_LBB12_43
kfm_LBB12_35:
        xor eax, eax
kfm_LBB12_43:
        mov byte[rbx + r13 + 4158], al
        mov rcx, qword[rbp - 72]
        inc ecx
        lea r14, [read_buffer]
        push 13
        pop r15
        push 105
        pop r12
        mov rax, qword[rbp - 64]
        jmp kfm_LBB12_11
kfm_LBB12_40:
        push 2
        pop rax
        jmp kfm_LBB12_43
kfm_LBB12_44:
        cmp dword[rbx + 4124], 0
        je kfm_LBB12_9
        jmp kfm_LBB12_45
kfm_LBB12_13:
        mov dword[rbx + 4124], 1
kfm_LBB12_45:
        push 6
        pop rdi
        mov rsi, qword[rbp - 56]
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
kfm_LBB12_46:
        mov dword[rbx + 4120], 1
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp trim_names
kfm_LBB12_47:
        setne al
        movzx eax, al
        mov dword[rbx + 4120], eax
        jmp kfm_LBB12_45
copy_text:
        push rbp
        mov rbp, rsp
        xor eax, eax
kfm_LBB13_1:
        lea ecx, [rax + 1]
        cmp ecx, esi
        jae kfm_LBB13_4
        mov cl, byte[rdx + rax]
        test cl, cl
        je kfm_LBB13_4
        mov byte[rdi + rax], cl
        inc rax
        jmp kfm_LBB13_1
kfm_LBB13_4:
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
        lea r8, [rdi + rcx]
        inc r8
        mov byte[r8 - 1], 46
        add eax, 4
        xor edx, edx
kfm_LBB17_6:
        cmp rdx, 3
        je kfm_LBB17_10
        mov r9b, byte[rsi + rdx + 8]
        cmp r9b, 32
        je kfm_LBB17_9
        mov byte[r8 + rdx], r9b
        inc rdx
        jmp kfm_LBB17_6
kfm_LBB17_9:
        lea eax, [rcx + rdx]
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
        jne kfm_LBB19_5
        jmp kfm_LBB19_3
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
        mov eax, dword[client_width]
        xor r9d, r9d
        test edx, edx
        cmovle edx, r9d
        test ecx, ecx
        cmovle ecx, r9d
        imul esi, eax
        add esi, edi
kfm_LBB23_1:
        cmp r9d, ecx
        je kfm_LBB23_6
        mov rdi, qword[frame]
        mov r10d, esi
        mov r11, rdx
kfm_LBB23_3:
        sub r11, 1
        jb kfm_LBB23_4
        movzx ebx, word[r8]
        movzx r14d, byte[r8 + 2]
        shl r14d, 16
        or r14d, ebx
        movsxd r10, r10d
        mov dword[rdi + 4*r10], r14d
        add r8, 3
        inc r10d
        jmp kfm_LBB23_3
kfm_LBB23_4:
        inc r9d
        add esi, eax
        jmp kfm_LBB23_1
kfm_LBB23_6:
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
        mov qword[rbp - 56], rsi
        mov eax, esi
        mov dword[rbp - 44], edi
        or eax, edi
        js kfm_LBB25_58
        mov rax, qword[rbp - 56]
        add eax, 9
        cmp eax, dword[client_height]
        jg kfm_LBB25_58
        mov eax, dword[client_width]
        sub eax, dword[rbp - 44]
        jle kfm_LBB25_58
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
kfm_LBB25_4:
        movzx r13d, byte[r14]
        test r13d, r13d
        je kfm_LBB25_58
        cmp dword[rbp - 48], 0
        jle kfm_LBB25_58
        mov rdi, r14
        call name_cells
        cmp eax, 2
        jne kfm_LBB25_20
        cmp dword[rbp - 48], 1
        je kfm_LBB25_58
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
        je kfm_LBB25_22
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
kfm_LBB25_10:
        cmp r10d, 9
        je kfm_LBB25_21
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
        mov qword[rbp - 80], r8
        mov r13, qword[frame]
        xor r8d, r8d
        mov r14d, r9d
kfm_LBB25_15:
        cmp r8, 192
        je kfm_LBB25_19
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
        je kfm_LBB25_18
        mov eax, r9d
        mov dword[r13 + 4*rax], ebx
kfm_LBB25_18:
        inc r9d
        add r8, 16
        jmp kfm_LBB25_15
kfm_LBB25_19:
        mov r8, qword[rbp - 80]
        add r8, 16
        mov r9d, r14d
        add r9d, dword[rbp - 60]
        jmp kfm_LBB25_10
kfm_LBB25_20:
        dec dword[rbp - 48]
        jmp kfm_LBB25_23
kfm_LBB25_21:
        add dword[rbp - 44], 12
        mov r14, qword[rbp - 72]
        add r14, 3
        jmp kfm_LBB25_4
kfm_LBB25_22:
        add dword[rbp - 44], 6
        mov r13b, byte[r14]
kfm_LBB25_23:
        lea rcx, [r14 + 1]
        movzx eax, r13b
        test al, al
        js kfm_LBB25_25
        mov r14, rcx
        jmp kfm_LBB25_32
kfm_LBB25_25:
        add r13b, 62
        cmp r13b, 30
        jae kfm_LBB25_30
        movzx ecx, byte[rcx]
        mov edx, ecx
        and edx, -64
        cmp edx, 128
        jne kfm_LBB25_30
        and eax, 31
        shl eax, 6
        add r14, 2
        and ecx, 63
        mov edi, ecx
        or edi, eax
        add eax, ecx
        add eax, -1040
        cmp eax, 47
        ja kfm_LBB25_40
        add edi, -912
        jmp kfm_LBB25_29
kfm_LBB25_30:
        mov al, byte[r14 + 1]
        inc r14
        and al, -64
        cmp al, -128
        je kfm_LBB25_30
kfm_LBB25_31:
        push 63
        pop rax
kfm_LBB25_32:
        lea eax, [rax + 8*rax]
        mov ecx, dword[client_width]
        mov rdx, qword[rbp - 56]
        imul edx, ecx
        add edx, dword[rbp - 44]
        xor esi, esi
kfm_LBB25_33:
        cmp rsi, 9
        je kfm_LBB25_57
        lea edi, [rax + rsi]
        mov r8, qword[frame]
        xor r9d, r9d
kfm_LBB25_35:
        cmp r9, 5
        je kfm_LBB25_39
        movzx r10d, byte[r12 + rdi]
        bt r10d, r9d
        jae kfm_LBB25_38
        lea r10d, [rdx + r9]
        movsxd r10, r10d
        mov dword[r8 + 4*r10], ebx
kfm_LBB25_38:
        inc r9
        jmp kfm_LBB25_35
kfm_LBB25_39:
        inc rsi
        add rdx, rcx
        jmp kfm_LBB25_33
kfm_LBB25_40:
        mov eax, edi
        and eax, -16
        cmp eax, 1088
        jne kfm_LBB25_42
        add edi, -864
kfm_LBB25_29:
        mov eax, edi
        jmp kfm_LBB25_32
kfm_LBB25_42:
        cmp edi, 1105
        je kfm_LBB25_44
        cmp edi, 1025
        jne kfm_LBB25_45
kfm_LBB25_44:
        xor eax, eax
        cmp edi, 1025
        sete al
        xor eax, 241
        jmp kfm_LBB25_32
kfm_LBB25_45:
        call compact_unicode_glyph
        test rax, rax
        je kfm_LBB25_31
        mov rdx, rax
        mov esi, dword[client_width]
        mov rdi, qword[rbp - 56]
        imul edi, esi
        add edi, dword[rbp - 44]
        xor r8d, r8d
        xor r9d, r9d
kfm_LBB25_47:
        cmp r9d, 9
        je kfm_LBB25_56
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
        jb kfm_LBB25_50
        or cl, byte[rdx + r10]
kfm_LBB25_50:
        movzx eax, cl
        mov r10, qword[frame]
        xor ecx, ecx
kfm_LBB25_51:
        cmp rcx, 6
        je kfm_LBB25_55
        mov r11d, eax
        shr r11d, cl
        test r11b, 2
        je kfm_LBB25_54
        lea r11d, [rdi + rcx]
        mov dword[r10 + 4*r11], ebx
kfm_LBB25_54:
        inc rcx
        jmp kfm_LBB25_51
kfm_LBB25_55:
        or r8d, eax
        add rdi, rsi
        jmp kfm_LBB25_47
kfm_LBB25_56:
        push 63
        pop rax
        test r8d, r8d
        je kfm_LBB25_32
kfm_LBB25_57:
        add dword[rbp - 44], 6
        jmp kfm_LBB25_4
kfm_LBB25_58:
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
        sub rsp, 152
        mov r12, qword[panes]
        mov eax, edi
        imul r13, rax, 790576
        lea r14, [r12 + r13]
        mov eax, dword[client_width]
        shr eax, 1
        mov r15d, eax
        imul r15d, edi
        lea ebx, [r15 + 4]
        mov qword[rbp - 72], rax
        lea edx, [rax - 8]
        mov dword[rbp - 120], edi
        cmp dword[active], edi
        mov r8d, 12312063
        mov eax, 16777215
        cmovne r8d, eax
        push 2
        pop rsi
        push 15
        pop rcx
        mov edi, ebx
        call kfm_box
        lea edi, [r15 + 8]
        mov eax, dword[client_width]
        shr eax, 1
        add eax, -16
        push 6
        pop rcx
        cdq
        idiv ecx
        push 5
        pop rsi
        mov edx, eax
        xor ecx, ecx
        mov qword[rbp - 168], r14
        mov r8, r14
        xor r14d, r14d
        call small
        push 56
        pop rsi
        push 60
        pop rdx
        push 12
        pop rcx
        mov qword[rbp - 88], rbx
        mov edi, ebx
        mov r8d, 16777215
        call kfm_box
        mov qword[rbp - 104], r12
        mov qword[rbp - 80], r13
        lea rax, [r12 + r13]
        add rax, 4108
        mov qword[rbp - 56], rax
        mov esi, dword[rax + 4]
        lea rbx, [rbp - 160]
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
        push 56
        pop rsi
        push 12
        pop rcx
        mov r8d, 6316287
        call kfm_box
        mov qword[rbp - 96], r15
        lea edi, [r15 + 56]
        lea r8, [kfm_L_str_12]
        push 1
        pop rdx
        mov esi, r12d
        mov ecx, 16777215
        call small
        xor ebx, ebx
        mov r13, qword[rbp - 88]
kfm_LBB26_1:
        cmp r14, 16
        je kfm_LBB26_2
        mov edi, ebx
        call column_x
        mov qword[rbp - 48], r14
        mov r14d, eax
        lea r12d, [r14 + r13]
        lea r15, [rbx + 1]
        mov edi, r15d
        call column_x
        sub eax, r14d
        lea edx, [rax - 2]
        mov rax, qword[rbp - 56]
        mov eax, dword[rax]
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
        lea edi, [r14 + r13]
        add edi, 3
        mov r14, qword[rbp - 48]
        lea rax, [reltable.paint_pane]
        movsxd r8, dword[r14 + rax]
        add r8, rax
        push 58
        pop rsi
        push 4
        pop rdx
        xor ecx, ecx
        call small
        add r14, 4
        mov rbx, r15
        jmp kfm_LBB26_1
kfm_LBB26_2:
        mov r8, qword[rbp - 72]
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
        mov rdi, qword[rbp - 88]
        mov qword[rbp - 72], r8
        mov edx, r8d
        mov r8d, 16777215
        call kfm_box
        call kfm_icons
        mov qword[rbp - 184], rax
        mov rax, qword[rbp - 104]
        mov rcx, qword[rbp - 80]
        lea r15, [rax + rcx]
        add r15, 4104
        mov r12d, dword[r15]
        lea rdi, [rax + rcx + 4144]
        mov rax, qword[rbp - 96]
        lea r14d, [rax + 5]
        lea ecx, [rax + 17]
        mov dword[rbp - 116], ecx
        lea ecx, [rax - 163]
        mov dword[rbp - 112], ecx
        lea ecx, [rax - 125]
        mov dword[rbp - 108], ecx
        add eax, -79
        mov qword[rbp - 96], rax
        mov qword[rbp - 48], rdi
        mov qword[rbp - 176], r15
        mov dword[rbp - 60], r14d
kfm_LBB26_3:
        mov eax, dword[r15 - 8]
        mov ebx, dword[client_height]
        cmp r12, rax
        jae kfm_LBB26_21
        mov ecx, dword[r15]
        lea eax, [rbx - 120]
        cdq
        push 10
        pop rsi
        idiv esi
        add eax, ecx
        cmp r12, rax
        jae kfm_LBB26_21
        imul rdx, r12, 24
        test byte[rdi + rdx + 12], 4
        mov ebx, 16711680
        mov eax, 0
        cmove ebx, eax
        mov eax, r12d
        sub eax, ecx
        imul r13d, eax, 10
        mov eax, dword[rbp - 120]
        cmp dword[active], eax
        jne kfm_LBB26_8
        mov eax, dword[r15 - 4]
        cmp r12, rax
        jne kfm_LBB26_8
        lea esi, [r13 + 70]
        mov rdi, qword[rbp - 88]
        mov r14, rdx
        mov rdx, qword[rbp - 72]
        push 10
        pop rcx
        mov r8d, 12312063
        call kfm_box
        mov rdx, r14
        mov r14d, dword[rbp - 60]
        mov rdi, qword[rbp - 48]
kfm_LBB26_8:
        mov qword[rbp - 56], rdx
        mov qword[rbp - 104], r12
        lea r12, [rdi + rdx]
        add r12, 12
        add r13d, 71
        movzx eax, byte[r12 + 2]
        imul r8, rax, 270
        add r8, qword[rbp - 184]
        mov edi, r14d
        mov esi, r13d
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
        mov r8, qword[r12 + 4]
        mov edi, dword[rbp - 116]
        mov esi, r13d
        mov edx, eax
        mov ecx, ebx
        call small
        mov rdi, qword[rbp - 48]
        mov r15b, byte[r12]
        test r15b, 2
        jne kfm_LBB26_19
        mov rax, qword[rbp - 56]
        add rax, rdi
        add rax, 16
        mov r14, qword[rax]
        mov rdi, r14
        call extension
        mov edi, dword[client_width]
        shr edi, 1
        add edi, dword[rbp - 112]
        cmp rax, r14
        lea rcx, [kfm_L_str_14]
        cmove rax, rcx
        test r15b, 1
        lea rcx, [kfm_L_str_13]
        cmovne rax, rcx
        mov qword[rbp - 80], r13
        mov esi, r13d
        push 6
        pop rdx
        mov ecx, ebx
        mov r8, rax
        call small
        mov rdi, qword[rbp - 48]
        test byte[r12], 1
        jne kfm_LBB26_17
        mov rax, qword[rbp - 56]
        add rax, rdi
        mov rsi, qword[rax]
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
        lea rdi, [rbp - 160]
        call decimal
        xor eax, eax
kfm_LBB26_15:
        mov ecx, eax
        inc eax
        cmp byte[rbp + rcx - 160], 0
        jne kfm_LBB26_15
        lea rdx, [kfm_L_str_19]
        mov dl, byte[r14 + rdx]
        mov byte[rbp + rcx - 160], dl
        mov eax, eax
        mov byte[rbp + rax - 160], 0
        mov edi, dword[client_width]
        shr edi, 1
        add edi, dword[rbp - 108]
        mov rsi, qword[rbp - 80]
        push 7
        pop rdx
        mov ecx, ebx
        lea r8, [rbp - 160]
        call small
        mov rdi, qword[rbp - 48]
kfm_LBB26_17:
        mov rax, qword[rbp - 56]
        mov eax, dword[rdi + rax + 8]
        cmp rax, 65536
        mov r14d, dword[rbp - 60]
        mov r15d, ebx
        mov rbx, qword[rbp - 80]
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
        mov byte[rbp - 160], al
        or dl, 48
        mov byte[rbp - 159], dl
        mov dil, 46
        mov byte[rbp - 158], dil
        lea eax, [rcx - 10]
        cmp ecx, 10
        setae dl
        movzx eax, al
        cmovb eax, ecx
        or dl, 48
        mov byte[rbp - 157], dl
        or al, 48
        mov byte[rbp - 156], al
        mov byte[rbp - 155], dil
        lea rdi, [rbp - 154]
        call decimal
        mov edi, dword[client_width]
        shr edi, 1
        add edi, dword[rbp - 96]
        mov esi, ebx
        push 10
        pop rdx
        mov ecx, r15d
        lea r8, [rbp - 160]
        call small
        mov rdi, qword[rbp - 48]
kfm_LBB26_19:
        mov r12, qword[rbp - 104]
        inc r12
        mov r15, qword[rbp - 176]
        jmp kfm_LBB26_3
kfm_LBB26_21:
        mov rdi, qword[rbp - 168]
        call pane_track
        mov r15, rax
        mov r12, rdx
        mov r14, qword[rbp - 72]
        mov r13, qword[rbp - 88]
        lea edi, [r14 + r13]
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
        lea edi, [r14 + r13]
        inc edi
        mov rsi, r12
        shr rsi, 32
        add esi, 70
        test r12d, r12d
        mov eax, 13421772
        mov r8d, 9474192
        cmove r8d, eax
        push 12
        pop rdx
        mov ecx, r15d
        add rsp, 152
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
        mov cl, byte[rdi + 1]
        and cl, -64
        cmp cl, -128
        jne kfm_LBB29_3
        mov cl, byte[rdi + 2]
        and cl, -64
        xor eax, eax
        cmp cl, -128
        sete al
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
        mov r8b, byte[r15 + rax + 1]
        mov esi, r8d
        and sil, -64
        cmp sil, -128
        jne kfm_LBB34_1
        lea rsi, [rcx + rax]
        mov esi, esi
        mov byte[rbx + rsi], r8b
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
        je kfm_LBB35_4
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        add rax, rcx
        add rax, 16
        ret
kfm_LBB35_4:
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
name_dialog:
        push rbp
        mov rbp, rsp
        mov ecx, dword[dialog]
        cmp ecx, 10
        ja kfm_LBB37_3
        mov eax, 1048
        bt eax, ecx
        jae kfm_LBB37_3
        push 1
        pop rax
        jmp kfm_LBB37_4
kfm_LBB37_3:
        add ecx, -11
        xor eax, eax
        cmp ecx, 3
        setb al
kfm_LBB37_4:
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
        je kfm_LBB39_2
kfm_LBB39_1:
        inc eax
        mov dl, byte[rax + rcx]
        and dl, -64
        cmp dl, -128
        je kfm_LBB39_1
kfm_LBB39_2:
        pop rbp
        ret
close_stream:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp dword[batch+4156], 0
        je kfm_LBB40_2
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
kfm_LBB40_2:
        mov rsi, qword[batch+4168]
        test rsi, rsi
        je kfm_LBB40_6
        test ebx, ebx
        je kfm_LBB40_5
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, qword[batch+4168]
kfm_LBB40_5:
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[batch+4168], 0
        and qword[batch+4144], 0
kfm_LBB40_6:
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
kfm_LBB41_1:
        mov eax, dword[info+12]
        test eax, eax
        je kfm_LBB41_3
        dec eax
        mov dword[info+12], eax
        shl rax, 4
        lea rdi, [rax + rbx]
        add rdi, 24
        call close_info_frame
        jmp kfm_LBB41_1
kfm_LBB41_3:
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
        je kfm_LBB42_2
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
kfm_LBB42_2:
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
        je kfm_LBB43_13
        cmp edi, 331
        je kfm_LBB43_5
        cmp edi, 333
        je kfm_LBB43_9
        cmp edi, 335
        jne kfm_LBB43_16
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        jmp kfm_LBB43_13
kfm_LBB43_5:
        mov edi, dword[caret]
        test ebx, ebx
        jne kfm_LBB43_8
        mov eax, dword[anchor]
        cmp eax, edi
        jne kfm_LBB43_7
kfm_LBB43_8:
        call prev_char
        jmp kfm_LBB43_13
kfm_LBB43_9:
        mov edi, dword[caret]
        test ebx, ebx
        jne kfm_LBB43_12
        mov eax, dword[anchor]
        cmp eax, edi
        jne kfm_LBB43_11
kfm_LBB43_12:
        call next_char
kfm_LBB43_13:
        mov dword[caret], eax
        test ebx, ebx
        jne kfm_LBB43_15
        mov dword[anchor], eax
kfm_LBB43_15:
        and qword[edit_error], 0
        push 1
        pop rax
kfm_LBB43_16:
        add rsp, 8
        pop rbx
        pop rbp
        ret
kfm_LBB43_7:
        cmova eax, edi
        jmp kfm_LBB43_13
kfm_LBB43_11:
        cmovb eax, edi
        jmp kfm_LBB43_13
dialog_key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov ebx, edi
        mov r13d, dword[dialog]
        cmp r13d, 14
        jne kfm_LBB44_3
        cmp ebx, 1
        jne kfm_LBB44_18
        lea rdi, [kfm_L_str_88]
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp end_batch
kfm_LBB44_3:
        cmp ebx, 1
        je kfm_LBB44_15
        cmp r13d, 1
        je kfm_LBB44_15
        mov r14d, esi
        cmp ebx, 28
        jne kfm_LBB44_7
        cmp r13d, 8
        je kfm_LBB44_16
kfm_LBB44_7:
        cmp r13d, 8
        je kfm_LBB44_18
        cmp r13d, 2
        jne kfm_LBB44_19
        cmp ebx, 328
        je kfm_LBB44_11
        cmp ebx, 336
        jne kfm_LBB44_42
kfm_LBB44_11:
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
kfm_LBB44_12:
        dec edx
        je kfm_LBB44_14
        add ecx, eax
        cmovs ecx, esi
        cmp ecx, 54
        cmovge ecx, edi
        mov dword[volume_choice], ecx
        bt r15, rcx
        jae kfm_LBB44_12
kfm_LBB44_14:
        call reveal_disk
        jmp kfm_LBB44_43
kfm_LBB44_15:
        cmp r13d, 8
        jne kfm_LBB44_17
kfm_LBB44_16:
        call stop_info
kfm_LBB44_17:
        and dword[dialog], 0
kfm_LBB44_18:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB44_19:
        call name_dialog
        cmp ebx, 28
        je kfm_LBB44_27
        test eax, eax
        je kfm_LBB44_27
        and qword[edit_error], 0
        mov edi, ebx
        xor esi, esi
        call move_editor
        test eax, eax
        jne kfm_LBB44_18
        cmp ebx, 339
        je kfm_LBB44_24
        cmp ebx, 14
        jne kfm_LBB44_74
kfm_LBB44_24:
        mov edi, dword[caret]
        cmp edi, dword[anchor]
        jne kfm_LBB44_86
        cmp ebx, 14
        jne kfm_LBB44_84
        call prev_char
        jmp kfm_LBB44_85
kfm_LBB44_27:
        cmp ebx, 28
        jne kfm_LBB44_18
        lea r14d, [r13 - 14]
        cmp r14d, -4
        ja kfm_LBB44_31
        test eax, eax
        je kfm_LBB44_31
        lea rdi, [prompt]
        mov esi, 4096
        call ft_name
        test eax, eax
        je kfm_LBB44_79
kfm_LBB44_31:
        and dword[dialog], 0
        cmp r13d, 9
        je kfm_LBB44_70
        cmp r13d, 10
        jne kfm_LBB44_71
        mov r15, qword[panes]
        mov ebx, dword[active]
        call current
        test rax, rax
        je kfm_LBB44_80
        mov r14, rax
        test byte[rax + 12], 2
        jne kfm_LBB44_80
        imul r12, rbx, 790576
        lea rbx, [r15 + r12]
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je kfm_LBB44_80
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je kfm_LBB44_80
        mov rdi, qword[r14 + 16]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je kfm_LBB44_18
        mov rdi, r14
        call source_matches
        test eax, eax
        je kfm_LBB44_118
        lea rdi, [dest_path]
        lea rsi, [rbp - 144]
        call ft_stat
        cmp rax, -3
        jne kfm_LBB44_119
        mov rcx, qword[media_generation]
        lea rsi, [source_path]
        lea rdx, [dest_path]
        push 3
        pop rdi
        call kfm_mutate
        test rax, rax
        je kfm_LBB44_133
        cmp rax, -4
        lea rax, [kfm_L_str_90]
        lea r12, [kfm_L_str_107]
        jmp kfm_LBB44_120
kfm_LBB44_42:
        mov r15, qword[disk_choices]
kfm_LBB44_43:
        test r15, r15
        je kfm_LBB44_51
        lea eax, [rbx - 327]
        ror eax, 1
        cmp eax, 5
        ja kfm_LBB44_51
        push 51
        pop rcx
        bt ecx, eax
        jae kfm_LBB44_51
        cmp ebx, 329
        je kfm_LBB44_48
        cmp ebx, 327
        jne kfm_LBB44_49
kfm_LBB44_48:
        bsf rax, r15
        jmp kfm_LBB44_50
kfm_LBB44_49:
        bsr rax, r15
kfm_LBB44_50:
        mov dword[volume_choice], eax
        call reveal_disk
kfm_LBB44_51:
        add r14d, -48
        cmp r14d, 5
        ja kfm_LBB44_54
        mov rax, qword[volume_mask]
        bt rax, r14
        jae kfm_LBB44_54
        mov dword[volume_choice], r14d
        call reveal_disk
kfm_LBB44_54:
        cmp ebx, 28
        jne kfm_LBB44_64
        mov r14d, dword[volume_choice]
        bt r15, r14
        jae kfm_LBB44_18
        cmp r14d, 48
        jb kfm_LBB44_62
        mov edi, r14d
        call optical_drive
        mov r15d, eax
        call refresh_disk_choices
        xor r14d, r14d
        push 2
        pop r13
        lea r12, [kfm_L_str_101]
kfm_LBB44_58:
        cmp r14, 6
        je kfm_LBB44_63
        mov rax, qword[volume_mask]
        bt rax, r14
        jae kfm_LBB44_61
        mov edi, r14d
        call optical_drive
        cmp eax, r15d
        je kfm_LBB44_62
kfm_LBB44_61:
        inc r14
        jmp kfm_LBB44_58
kfm_LBB44_62:
        mov eax, dword[dialog_pane]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        mov esi, r14d
        call set_volume
        mov eax, dword[dialog_pane]
        mov dword[active], eax
        xor r12d, r12d
        xor r13d, r13d
kfm_LBB44_63:
        mov qword[status], r12
        mov dword[dialog], r13d
kfm_LBB44_64:
        cmp ebx, 339
        je kfm_LBB44_67
        cmp ebx, 338
        jne kfm_LBB44_18
        push 2
        jmp kfm_LBB44_68
kfm_LBB44_67:
        push 1
kfm_LBB44_68:
        pop rdi
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp change_tray
kfm_LBB44_70:
        xor edi, edi
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp paste_pass
kfm_LBB44_71:
        lea eax, [r13 - 3]
        cmp eax, 1
        ja kfm_LBB44_81
        mov eax, dword[active]
        imul rbx, rax, 790576
        add rbx, qword[panes]
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je kfm_LBB44_100
        xor eax, eax
        cmp r13d, 4
        sete al
        lea edi, [4*rax + 1]
        mov rcx, qword[media_generation]
        lea rsi, [dest_path]
        xor edx, edx
        call kfm_mutate
        jmp kfm_LBB44_101
kfm_LBB44_74:
        lea eax, [r14 - 32]
        cmp eax, 1114079
        ja kfm_LBB44_18
        lea eax, [r14 - 57344]
        cmp eax, -2049
        ja kfm_LBB44_18
        cmp r14d, 128
        jae kfm_LBB44_98
        push 1
        jmp kfm_LBB44_78
kfm_LBB44_79:
        and dword[dialog], 0
kfm_LBB44_80:
        lea rax, [kfm_L_str_89]
        mov qword[status], rax
        jmp kfm_LBB44_18
kfm_LBB44_81:
        xor eax, eax
        cmp r13d, 13
        sete al
        mov dword[rbp - 44], eax
        mov dword[copy_here], eax
        lea r12, [start_batch.selected_rows]
        mov qword[batch+16], r12
        mov rax, qword[panes]
        mov r15d, dword[active]
        imul rcx, r15, 790576
        mov qword[rbp - 56], rax
        mov qword[rbp - 72], rcx
        lea rdi, [rax + rcx]
        call marked_count
        and dword[batch+12], 0
        and qword[batch+4], 0
        mov ebx, eax
        mov byte[batch+32], 0
        cmp r14d, -3
        jae kfm_LBB44_87
        cmp r13d, 7
        jne kfm_LBB44_105
        push 7
        pop r13
        mov r14, qword[rbp - 56]
        jmp kfm_LBB44_141
kfm_LBB44_84:
        call next_char
kfm_LBB44_85:
        mov dword[anchor], eax
kfm_LBB44_86:
        lea rdi, [kfm_L_str_14]
        xor esi, esi
        xor edx, edx
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp replace_text
kfm_LBB44_87:
        xor r14d, r14d
        cmp r13d, 13
        setne r12b
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        lea rcx, [kfm_L_str_89]
        test eax, -4097
        je kfm_LBB44_132
        mov r14b, r12b
        xor r14d, r15d
        imul rsi, r14, 790576
        mov r14, qword[rbp - 56]
        add rsi, r14
        cmp byte[prompt], 47
        mov qword[rbp - 64], rsi
        je kfm_LBB44_92
        cmp eax, 3
        jb kfm_LBB44_116
        cmp byte[prompt+1], 58
        jne kfm_LBB44_116
        cmp byte[prompt+2], 47
        jne kfm_LBB44_116
kfm_LBB44_92:
        lea rdi, [target_directory]
        lea rdx, [prompt]
        mov esi, 4096
        call copy_text
kfm_LBB44_93:
        lea r15, [target_directory]
        mov rdi, r15
        mov esi, 4096
        call ft_length
        mov r12d, eax
        mov rdi, r15
        mov esi, eax
        call ft_directory
        test eax, eax
        lea rcx, [kfm_L_str_89]
        je kfm_LBB44_132
        lea eax, [r12 - 1]
        cmp byte[rax + r15], 47
        je kfm_LBB44_124
        mov eax, r12d
        inc r12d
        mov rcx, rax
kfm_LBB44_96:
        sub rcx, 1
        jb kfm_LBB44_122
        dec r12d
        cmp byte[rax + r15 - 1], 47
        mov rax, rcx
        jne kfm_LBB44_96
        jmp kfm_LBB44_123
kfm_LBB44_98:
        cmp r14d, 2048
        jae kfm_LBB44_106
        push 2
kfm_LBB44_78:
        pop rax
        jmp kfm_LBB44_107
kfm_LBB44_100:
        push -1
        pop rax
kfm_LBB44_101:
        cmp r13d, 4
        jne kfm_LBB44_103
        test rax, rax
        lea rcx, [kfm_L_str_92]
        lea rdx, [kfm_L_str_91]
        cmove rdx, rcx
        cmp rax, -4
        lea rcx, [kfm_L_str_90]
        cmovne rcx, rdx
        mov qword[status], rcx
        test rax, rax
        jne kfm_LBB44_18
        jmp kfm_LBB44_104
kfm_LBB44_103:
        test rax, rax
        lea rax, [kfm_L_str_94]
        lea rcx, [kfm_L_str_93]
        cmove rcx, rax
        mov qword[status], rcx
kfm_LBB44_104:
        mov rdi, rbx
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp load_pane
kfm_LBB44_105:
        xor r15d, 1
        imul rdx, r15, 790576
        mov r14, qword[rbp - 56]
        add rdx, r14
        lea rdi, [target_directory]
        mov esi, 4096
        call copy_text
        jmp kfm_LBB44_141
kfm_LBB44_106:
        cmp r14d, 65536
        push 4
        pop rax
        sbb eax, 0
kfm_LBB44_107:
        mov esi, eax
        mov rax, rsi
kfm_LBB44_108:
        cmp rax, 1
        jbe kfm_LBB44_110
        mov ecx, r14d
        and cl, 63
        or cl, -128
        mov byte[rbp + rax - 145], cl
        dec rax
        shr r14d, 6
        jmp kfm_LBB44_108
kfm_LBB44_110:
        cmp rsi, 1
        je kfm_LBB44_113
        cmp esi, 2
        jne kfm_LBB44_114
        mov eax, 192
        jmp kfm_LBB44_115
kfm_LBB44_113:
        xor eax, eax
        jmp kfm_LBB44_115
kfm_LBB44_114:
        xor eax, eax
        cmp esi, 3
        setne al
        or eax, 14
        shl eax, 4
kfm_LBB44_115:
        or eax, r14d
        lea rdi, [rbp - 144]
        mov byte[rdi], al
        xor edx, edx
        call replace_text
        jmp kfm_LBB44_18
kfm_LBB44_116:
        lea rdi, [target_directory]
        lea rdx, [prompt]
        mov ecx, eax
        call ft_join
        test eax, eax
        jne kfm_LBB44_93
        lea rcx, [kfm_L_str_109]
        jmp kfm_LBB44_132
kfm_LBB44_118:
        lea r12, [kfm_L_str_105]
        jmp kfm_LBB44_121
kfm_LBB44_119:
        test rax, rax
        lea rax, [kfm_L_str_90]
        lea r12, [kfm_L_str_106]
kfm_LBB44_120:
        cmove r12, rax
kfm_LBB44_121:
        mov qword[status], r12
        jmp kfm_LBB44_18
kfm_LBB44_122:
        xor r12d, r12d
kfm_LBB44_123:
        mov edx, r12d
        add rdx, r15
        lea rdi, [batch+32]
        mov esi, 4096
        call copy_text
kfm_LBB44_124:
        cmp r12d, 2
        jb kfm_LBB44_127
        lea eax, [r12 - 1]
        cmp byte[rax + r15], 47
        jne kfm_LBB44_127
        cmp byte[target_directory+1], 58
        push 3
        pop rcx
        cmovne ecx, eax
        cmp r12d, 3
        cmovne ecx, eax
        mov r12d, ecx
kfm_LBB44_127:
        mov eax, r12d
        mov byte[rax + r15], 0
        dec r12d
        cmp byte[r12 + r15], 47
        je kfm_LBB44_140
        lea rsi, [target_directory]
        mov rdi, qword[rbp - 64]
        call compare_text
        test eax, eax
        je kfm_LBB44_140
        lea rdi, [target_directory]
        lea rsi, [rbp - 144]
        call ft_stat
        test rax, rax
        jne kfm_LBB44_131
        test byte[rbp - 136], 16
        jne kfm_LBB44_139
kfm_LBB44_131:
        lea rcx, [kfm_L_str_110]
kfm_LBB44_132:
        mov qword[status], rcx
        jmp kfm_LBB44_18
kfm_LBB44_133:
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
        jne kfm_LBB44_135
        mov rdi, r14
        call load_pane
kfm_LBB44_135:
        lea r13, [r15 + r12]
        add r13, 4160
        mov r15d, dword[r13 - 64]
        xor r14d, r14d
        lea r12, [kfm_L_str_108]
kfm_LBB44_136:
        cmp r15, r14
        je kfm_LBB44_121
        mov rdi, qword[r13]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je kfm_LBB44_151
        inc r14
        add r13, 24
        jmp kfm_LBB44_136
kfm_LBB44_139:
        mov eax, dword[copy_here]
        mov dword[rbp - 44], eax
        mov r14, qword[rbp - 56]
kfm_LBB44_140:
        xor eax, eax
        cmp dword[rbp - 44], 0
        cmovne ebx, eax
        cmp r13d, 12
        sete al
        cmp r13d, 6
        sete cl
        or cl, al
        movzx r13d, cl
        add r13d, 5
        mov r12, qword[batch+16]
kfm_LBB44_141:
        mov dword[batch], r13d
        and qword[batch+4128], 0
        and dword[batch+4160], 0
        and dword[batch+4152], 0
        mov rax, qword[media_generation]
        mov qword[batch+4176], rax
        mov rcx, qword[rbp - 72]
        lea rax, [r14 + rcx]
        add rax, 4096
        add rcx, r14
        add rcx, 4156
        xor edx, edx
kfm_LBB44_142:
        mov esi, dword[rax]
        cmp rdx, rsi
        jae kfm_LBB44_149
        mov sil, byte[rcx]
        test sil, 2
        jne kfm_LBB44_147
        test ebx, ebx
        je kfm_LBB44_148
        test sil, 4
        je kfm_LBB44_147
kfm_LBB44_146:
        mov esi, dword[batch+4]
        lea edi, [rsi + 1]
        mov dword[batch+4], edi
        mov dword[r12 + 4*rsi], edx
kfm_LBB44_147:
        inc rdx
        add rcx, 24
        jmp kfm_LBB44_142
kfm_LBB44_148:
        mov esi, dword[rax + 4]
        cmp rdx, rsi
        je kfm_LBB44_146
        jmp kfm_LBB44_147
kfm_LBB44_149:
        cmp dword[batch+4], 0
        je kfm_LBB44_18
        mov dword[dialog], 14
        call clock_ticks
        mov qword[batch+4184], rax
        jmp kfm_LBB44_18
kfm_LBB44_151:
        mov rdi, rbx
        mov esi, r14d
        call move_selection
        jmp kfm_LBB44_121
current:
        push rbp
        mov rbp, rsp
        mov rax, qword[panes]
        mov ecx, dword[active]
        imul rcx, rcx, 790576
        cmp dword[rax + rcx + 4096], 0
        je kfm_LBB45_1
        lea rdx, [rax + rcx]
        mov eax, dword[rax + rcx + 4100]
        imul rax, rax, 24
        add rax, rdx
        add rax, 4144
        jmp kfm_LBB45_3
kfm_LBB45_1:
        xor eax, eax
kfm_LBB45_3:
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
        xor edx, edx
        cmp eax, 4096
        cmove eax, edx
        lea rcx, [prompt]
kfm_LBB46_1:
        cmp rax, rdx
        je kfm_LBB46_3
        mov sil, byte[r14 + rdx]
        mov byte[rdx + rcx], sil
        inc rdx
        jmp kfm_LBB46_1
kfm_LBB46_3:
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
        je kfm_LBB48_5
        mov rbx, rdi
        mov eax, dword[rdi + 4100]
        imul rax, rax, 24
        mov r14, qword[rdi + rax + 4160]
        call arrange
        mov eax, dword[rbx + 4096]
        lea rdx, [rbx + 4160]
        xor ecx, ecx
kfm_LBB48_2:
        cmp rax, rcx
        je kfm_LBB48_5
        cmp qword[rdx], r14
        je kfm_LBB48_6
        inc rcx
        add rdx, 24
        jmp kfm_LBB48_2
kfm_LBB48_5:
        pop rbx
        pop r14
        pop rbp
        ret
kfm_LBB48_6:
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
        imul rax, rax, 24
        xor ecx, ecx
kfm_LBB49_1:
        cmp rax, rcx
        je kfm_LBB49_5
        mov dl, byte[rdi + rcx + 4156]
        test dl, 2
        jne kfm_LBB49_4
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
kfm_LBB49_4:
        add rcx, 24
        jmp kfm_LBB49_1
kfm_LBB49_5:
        pop rbp
        ret
go_parent:
        mov eax, dword[rdi + 4116]
        cmp byte[rdi + rax], 0
        je kfm_LBB50_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        xor r15d, r15d
kfm_LBB50_2:
        mov ecx, r15d
        inc r15d
        cmp byte[rbx + rcx], 0
        jne kfm_LBB50_2
        lea edx, [r15 - 1]
        cmp eax, edx
        cmovb edx, eax
kfm_LBB50_4:
        cmp rcx, rax
        jbe kfm_LBB50_5
        dec r15d
        cmp byte[rbx + rcx - 1], 47
        lea rcx, [rcx - 1]
        jne kfm_LBB50_4
        jmp kfm_LBB50_7
kfm_LBB50_8:
        ret
kfm_LBB50_5:
        mov r15d, edx
kfm_LBB50_7:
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
        je kfm_LBB51_12
        mov r15, rax
        mov eax, dword[active]
        imul r14, rax, 790576
        add r14, qword[panes]
        mov al, byte[r15 + 12]
        test ebx, ebx
        je kfm_LBB51_3
        mov ecx, eax
        and cl, 1
        je kfm_LBB51_3
kfm_LBB51_12:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB51_3:
        test al, 2
        jne kfm_LBB51_13
        mov rdi, r14
        mov rsi, r15
        call item_path
        test eax, eax
        je kfm_LBB51_5
        test byte[r15 + 12], 1
        jne kfm_LBB51_14
        test ebx, ebx
        je kfm_LBB51_8
kfm_LBB51_9:
        lea rdx, [kfm_L_str_130]
        lea rcx, [source_path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns kfm_LBB51_12
        lea rax, [kfm_L_str_131]
        jmp kfm_LBB51_11
kfm_LBB51_13:
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp go_parent
kfm_LBB51_5:
        lea rax, [kfm_L_str_111]
kfm_LBB51_11:
        mov qword[status], rax
        jmp kfm_LBB51_12
kfm_LBB51_14:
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
kfm_LBB51_8:
        lea rdi, [source_path]
        call kfm_open
        test rax, rax
        jns kfm_LBB51_12
        jmp kfm_LBB51_9
begin_action:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        lea eax, [rbx - 3]
        cmp eax, 1
        ja kfm_LBB52_3
        lea rsi, [kfm_L_str_14]
        mov edi, ebx
kfm_LBB52_2:
        pop rbx
        pop r14
        pop rbp
        jmp begin_name
kfm_LBB52_3:
        call current
        mov r14, rax
        mov eax, dword[active]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        call marked_count
        test eax, eax
        je kfm_LBB52_5
        mov dword[dialog], ebx
kfm_LBB52_10:
        pop rbx
        pop r14
        pop rbp
        ret
kfm_LBB52_5:
        test r14, r14
        je kfm_LBB52_10
        test byte[r14 + 12], 2
        jne kfm_LBB52_10
        lea eax, [rbx - 5]
        cmp eax, 1
        ja kfm_LBB52_9
        xor edi, edi
        cmp ebx, 5
        setne dil
        add edi, 11
        mov rsi, qword[r14 + 16]
        jmp kfm_LBB52_2
kfm_LBB52_9:
        mov dword[dialog], 7
        jmp kfm_LBB52_10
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
        jbe kfm_LBB53_1
        test r12d, r12d
        setne r11b
        mov r9d, dword[single_component]
        test r9d, r9d
        setne r10b
        and r10b, r11b
        xor r11d, r11d
        mov r12, 35184372090881
kfm_LBB53_3:
        cmp rsi, r11
        je kfm_LBB53_12
        movzx r13d, byte[rbx + r11]
        cmp r13d, 32
        jb kfm_LBB53_9
        cmp r13b, 127
        je kfm_LBB53_9
        test r10b, r10b
        je kfm_LBB53_11
        add r13d, -47
        cmp r13d, 45
        ja kfm_LBB53_11
        bt r12, r13
        jb kfm_LBB53_9
kfm_LBB53_11:
        inc r11
        jmp kfm_LBB53_3
kfm_LBB53_1:
        lea rax, [kfm_L_str_85]
        jmp kfm_LBB53_10
kfm_LBB53_9:
        test r9d, r9d
        lea rcx, [kfm_L_str_87]
        lea rax, [kfm_L_str_86]
        cmove rax, rcx
        jmp kfm_LBB53_10
kfm_LBB53_12:
        lea r9d, [rdx + r15]
        cmp r9d, r8d
        jbe kfm_LBB53_16
        lea r10d, [rax + 1]
        mov r11d, r8d
        add r15d, eax
        add r15d, edx
        sub r15d, r8d
kfm_LBB53_14:
        cmp r10, r11
        jbe kfm_LBB53_17
        mov al, byte[r10 + r14 - 1]
        dec r10
        mov r8d, r15d
        mov byte[r8 + r14], al
        dec r15d
        jmp kfm_LBB53_14
kfm_LBB53_16:
        jae kfm_LBB53_17
        mov r10d, r9d
kfm_LBB53_23:
        cmp r8d, eax
        ja kfm_LBB53_17
        mov r11d, r8d
        mov r11b, byte[r11 + r14]
        mov r15d, r10d
        mov byte[r15 + r14], r11b
        inc r8d
        inc r10d
        jmp kfm_LBB53_23
kfm_LBB53_17:
        cmp rdi, rcx
        cmovb rcx, rdi
        xor eax, eax
kfm_LBB53_18:
        cmp rsi, rax
        je kfm_LBB53_19
        mov dil, byte[rbx + rax]
        lea r8d, [rcx + rax]
        mov byte[r8 + r14], dil
        inc rax
        jmp kfm_LBB53_18
kfm_LBB53_19:
        cmp dword[view_start], edx
        jbe kfm_LBB53_21
        mov dword[view_start], edx
kfm_LBB53_21:
        mov dword[anchor], r9d
        mov dword[caret], r9d
        xor eax, eax
kfm_LBB53_10:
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
        je kfm_LBB54_1
        mov eax, edi
        mov ecx, edi
        dec rcx
        lea rdx, [prompt]
kfm_LBB54_3:
        test ecx, ecx
        je kfm_LBB54_1
        mov esi, ecx
        mov sil, byte[rsi + rdx]
        and sil, -64
        dec rcx
        dec eax
        cmp sil, -128
        je kfm_LBB54_3
        jmp kfm_LBB54_5
kfm_LBB54_1:
        xor eax, eax
kfm_LBB54_5:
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
        je kfm_LBB55_2
        mov ebx, dword[batch+8]
kfm_LBB55_2:
        test r14, r14
        lea rsi, [kfm_L_str_95]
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
        lea rsi, [kfm_L_str_96]
        mov rdi, rax
        call ft_append
        and dword[dialog], 0
        mov qword[status], r15
        mov ecx, dword[batch+4128]
        test r14, r14
        jne kfm_LBB55_8
        test ecx, ecx
        je kfm_LBB55_8
        cmp dword[batch], 6
        jne kfm_LBB55_5
        mov rdi, qword[ft_seen]
        call ft_pop_at
        cmp dword[batch], 6
        lea rax, [kfm_L_str_97]
        lea rsi, [kfm_L_str_98]
        cmove rsi, rax
        jmp kfm_LBB55_7
kfm_LBB55_8:
        mov eax, dword[batch+4152]
        test ecx, ecx
        je kfm_LBB55_12
        test ebx, ebx
        jne kfm_LBB55_12
        test eax, eax
        jne kfm_LBB55_12
        mov qword[status], r14
        xor eax, eax
        jmp kfm_LBB55_12
kfm_LBB55_5:
        lea rsi, [kfm_L_str_98]
kfm_LBB55_7:
        lea rdi, [batch_message]
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        cmp ebx, 1
        lea rcx, [kfm_L_str_99]
        lea rsi, [kfm_L_str_100]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        mov eax, dword[batch+4152]
kfm_LBB55_12:
        or ebx, eax
        je kfm_LBB55_13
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
kfm_LBB55_13:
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
kfm_LBB56_1:
        cmp rcx, rsi
        je kfm_LBB56_2
        bt rdx, rsi
        adc eax, 0
        inc rsi
        jmp kfm_LBB56_1
kfm_LBB56_2:
        mov ecx, dword[volume_scroll]
        cmp eax, ecx
        jb kfm_LBB56_5
        add ecx, 5
        cmp eax, ecx
        jb kfm_LBB56_6
        add eax, -4
kfm_LBB56_5:
        mov dword[volume_scroll], eax
kfm_LBB56_6:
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
        js kfm_LBB57_5
        mov edx, ebx
        mov ecx, eax
        push 13
        pop rdi
        push 75
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        je kfm_LBB57_3
        lea rax, [kfm_L_str_104]
        jmp kfm_LBB57_4
kfm_LBB57_3:
        call refresh_disk_choices
        mov dword[dialog], 2
        cmp ebx, 2
        lea rcx, [kfm_L_str_102]
        lea rax, [kfm_L_str_103]
        cmove rax, rcx
kfm_LBB57_4:
        mov qword[status], rax
kfm_LBB57_5:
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
        je kfm_LBB58_12
        cmp eax, r14d
        je kfm_LBB58_12
        cmp byte[rbx], 46
        jne kfm_LBB58_6
        cmp eax, 1
        je kfm_LBB58_12
        cmp eax, 2
        jne kfm_LBB58_6
        cmp byte[rbx + 1], 46
        je kfm_LBB58_12
kfm_LBB58_6:
        mov edx, eax
        xor esi, esi
        mov rdi, 35184372090881
        xor ecx, ecx
kfm_LBB58_7:
        cmp rdx, rsi
        je kfm_LBB58_8
        movzx r8d, byte[rbx + rsi]
        lea r9d, [r8 - 47]
        cmp r9d, 45
        ja kfm_LBB58_11
        bt rdi, r9
        jb kfm_LBB58_12
kfm_LBB58_11:
        inc rsi
        cmp r8b, 31
        ja kfm_LBB58_7
        jmp kfm_LBB58_12
kfm_LBB58_8:
        mov ecx, eax
kfm_LBB58_12:
        mov eax, ecx
        pop rbx
        pop r14
        pop rbp
        ret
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
        jb kfm_LBB60_5
        mov ecx, eax
        cmp byte[r15 + rcx - 1], 47
        je kfm_LBB60_3
        inc eax
        mov byte[r15 + rcx], 47
        mov rcx, rax
kfm_LBB60_3:
        add r15, rcx
        mov esi, 4096
        sub esi, eax
        mov rdi, r15
        mov rdx, rbx
        call copy_text
        test eax, eax
        je kfm_LBB60_5
        mov eax, eax
        xor r14d, r14d
        cmp byte[rbx + rax], 0
        sete r14b
kfm_LBB60_5:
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
        jne kfm_LBB63_4
        mov rcx, qword[rbp - 80]
        cmp rcx, qword[rbx]
        jne kfm_LBB63_4
        movzx ecx, byte[rbx + 13]
        cmp qword[rbp - 72], rcx
        jne kfm_LBB63_4
        mov ecx, dword[rbx + 8]
        xor eax, eax
        cmp ecx, dword[rbp - 64]
        sete al
kfm_LBB63_4:
        add rsp, 72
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
        lea edx, [rax - 4096]
        xor ecx, ecx
        cmp edx, -4095
        jb kfm_LBB64_9
        mov ecx, eax
        xor edx, edx
kfm_LBB64_2:
        cmp rcx, rdx
        je kfm_LBB64_3
        mov sil, byte[r12 + rdx]
        mov byte[r15 + rdx], sil
        inc rdx
        jmp kfm_LBB64_2
kfm_LBB64_3:
        cmp byte[r15 + rcx - 1], 47
        je kfm_LBB64_5
        inc eax
        mov byte[r15 + rcx], 47
kfm_LBB64_5:
        lea edx, [rax + rbx]
        xor ecx, ecx
        cmp edx, 4095
        jbe kfm_LBB64_6
kfm_LBB64_9:
        mov eax, ecx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
kfm_LBB64_6:
        inc ebx
        mov eax, eax
        xor edx, edx
        push 1
        pop rcx
kfm_LBB64_7:
        cmp rbx, rdx
        je kfm_LBB64_9
        mov sil, byte[r14 + rdx]
        lea edi, [rax + rdx]
        mov byte[r15 + rdi], sil
        inc rdx
        jmp kfm_LBB64_7
ft_directory:
        xor eax, eax
        mov ecx, 0
        cmp esi, 3
        jb kfm_LBB65_3
        mov dl, byte[rdi]
        add dl, -48
        mov ecx, 0
        cmp dl, 9
        ja kfm_LBB65_3
        xor ecx, ecx
        cmp byte[rdi + 1], 58
        sete cl
        add ecx, ecx
kfm_LBB65_3:
        cmp ecx, esi
        jae kfm_LBB65_22
        mov edx, ecx
        cmp byte[rdi + rdx], 47
        jne kfm_LBB65_22
        push rbp
        mov rbp, rsp
        push rbx
        mov edx, esi
        push 1
        pop r8
kfm_LBB65_6:
        mov r9d, ecx
        lea r10d, [r9 + 1]
        cmp r10d, esi
        jae kfm_LBB65_7
        mov r11d, r10d
        mov rcx, r11
kfm_LBB65_9:
        cmp rdx, rcx
        je kfm_LBB65_15
        movzx ebx, byte[rdi + rcx]
        cmp ebx, 47
        je kfm_LBB65_16
        cmp ebx, 58
        je kfm_LBB65_21
        cmp ebx, 92
        je kfm_LBB65_21
        cmp bl, 32
        jb kfm_LBB65_21
        inc rcx
        jmp kfm_LBB65_9
kfm_LBB65_15:
        mov ecx, edx
kfm_LBB65_16:
        mov ebx, ecx
        sub ebx, r10d
        je kfm_LBB65_21
        cmp byte[rdi + r11], 46
        jne kfm_LBB65_6
        cmp ebx, 2
        je kfm_LBB65_20
        cmp ebx, 1
        jne kfm_LBB65_6
        jmp kfm_LBB65_21
kfm_LBB65_20:
        add r9d, 2
        cmp byte[rdi + r9], 46
        jne kfm_LBB65_6
        jmp kfm_LBB65_21
kfm_LBB65_7:
        mov eax, r8d
kfm_LBB65_21:
        pop rbx
        pop rbp
kfm_LBB65_22:
        ret
ft_allocate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        cmp qword[transfer], 0
        jne kfm_LBB66_4
        mov edi, 1048576
        call ft_workspace
        test rax, rax
        jle kfm_LBB66_2
        mov qword[transfer], rax
        jmp kfm_LBB66_4
kfm_LBB66_2:
        xor ebx, ebx
kfm_LBB66_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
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
kfm_LBB67_1:
        cmp eax, ecx
        je kfm_LBB67_7
        mov edx, eax
        imul rdx, rdx, 24
        mov rdx, qword[r14 + rdx + 4160]
        xor esi, esi
kfm_LBB67_3:
        mov r8d, esi
        mov dil, byte[r8 + r15]
        mov r8b, byte[rdx + r8]
        test dil, dil
        je kfm_LBB67_5
        inc esi
        cmp r8b, dil
        je kfm_LBB67_3
kfm_LBB67_5:
        cmp r8b, dil
        je kfm_LBB67_6
        inc eax
        jmp kfm_LBB67_1
kfm_LBB67_6:
        mov ebx, eax
kfm_LBB67_7:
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
        jb kfm_LBB69_2
        mov qword[batch+4184], rax
        push 1
        pop rcx
kfm_LBB69_2:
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
        jb kfm_LBB70_2
        add eax, -8
        shl rax, 4
        lea rdi, [rax + r14]
        add rdi, 24
        call close_info_frame
        mov eax, dword[info+12]
kfm_LBB70_2:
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
reltable.paint_pane:
        dd kfm_L_str_15-reltable.paint_pane
        dd kfm_L_str_16-reltable.paint_pane
        dd kfm_L_str_17-reltable.paint_pane
        dd kfm_L_str_18-reltable.paint_pane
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
reltable.paint:
        dd kfm_L_str_56-reltable.paint
        dd kfm_L_str_57-reltable.paint
        dd kfm_L_str_58-reltable.paint
        dd kfm_L_str_59-reltable.paint
        dd kfm_L_str_60-reltable.paint
        dd kfm_L_str_61-reltable.paint
        dd kfm_L_str_62-reltable.paint
        dd kfm_L_str_63-reltable.paint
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
        db 70,53,32,99,111,112,105,101,115,44,32,70,54,32,109,111,118,101,115,46,32,85,115,101,32,102,111,108,100,101,114,47,110,97,109,101,32,111,114,32,102,111,108,100,101,114,47,32,116,111,32,107,101,101,112,32,116,104,101,32,110,97,109,101,46,0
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
kfm_L_str_72:
        db 67,111,112,121,32,117,110,100,101,114,32,97,32,110,101,119,32,110,97,109,101,32,105,110,32,116,104,105,115,32,102,111,108,100,101,114,0
kfm_L_str_73:
        db 82,101,110,97,109,101,32,115,101,108,101,99,116,101,100,32,105,116,101,109,0
kfm_L_str_74:
        db 67,114,101,97,116,101,32,102,105,108,101,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
kfm_L_str_75:
        db 67,114,101,97,116,101,32,102,111,108,100,101,114,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
kfm_L_str_76:
        db 82,101,108,97,116,105,118,101,32,116,111,0
kfm_L_str_78:
        db 85,115,101,32,102,111,108,100,101,114,47,110,97,109,101,32,111,114,32,101,110,100,32,119,105,116,104,32,47,32,116,111,32,107,101,101,112,32,116,104,101,32,111,114,105,103,105,110,97,108,32,110,97,109,101,46,0
kfm_L_str_79:
        db 67,116,114,108,43,67,47,88,32,99,111,112,105,101,115,32,111,114,32,99,117,116,115,32,116,104,101,32,110,97,109,101,46,32,67,116,114,108,43,86,32,112,97,115,116,101,115,32,116,101,120,116,46,0
kfm_L_str_80:
        db 79,75,0
kfm_L_str_81:
        db 67,97,110,99,101,108,0
kfm_L_str_82:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,79,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
kfm_L_str_83:
        db 67,111,117,108,100,32,110,111,116,32,99,111,112,121,32,116,104,101,32,116,101,120,116,46,0
kfm_L_str_84:
        db 67,97,110,110,111,116,32,112,97,115,116,101,32,116,104,105,115,32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,97,115,32,116,101,120,116,46,0
kfm_L_str_85:
        db 84,101,120,116,32,116,111,111,32,108,111,110,103,46,0
kfm_L_str_86:
        db 69,110,116,101,114,32,97,32,115,105,110,103,108,101,32,110,97,109,101,32,119,105,116,104,111,117,116,32,115,101,112,97,114,97,116,111,114,115,46,0
kfm_L_str_87:
        db 79,110,108,121,32,115,105,110,103,108,101,45,108,105,110,101,32,116,101,120,116,32,105,115,32,97,108,108,111,119,101,100,46,0
kfm_L_str_88:
        db 67,97,110,99,101,108,108,101,100,46,0
kfm_L_str_89:
        db 73,110,118,97,108,105,100,32,110,97,109,101,46,0
kfm_L_str_90:
        db 70,105,108,101,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
kfm_L_str_91:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,105,108,101,46,0
kfm_L_str_92:
        db 70,105,108,101,32,99,114,101,97,116,101,100,46,0
kfm_L_str_93:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,111,108,100,101,114,46,0
kfm_L_str_94:
        db 70,111,108,100,101,114,32,99,114,101,97,116,101,100,46,0
kfm_L_str_95:
        db 68,111,110,101,46,0
kfm_L_str_96:
        db 32,99,111,109,112,108,101,116,101,100,46,0
kfm_L_str_97:
        db 77,111,118,101,100,32,0
kfm_L_str_98:
        db 67,111,112,105,101,100,32,0
kfm_L_str_99:
        db 32,105,116,101,109,46,0
kfm_L_str_100:
        db 32,105,116,101,109,115,46,0
kfm_L_str_101:
        db 78,111,32,114,101,97,100,97,98,108,101,32,100,105,115,99,32,105,110,32,116,104,105,115,32,100,114,105,118,101,46,0
kfm_L_str_102:
        db 84,114,97,121,32,99,108,111,115,101,100,46,0
kfm_L_str_103:
        db 68,105,115,99,32,101,106,101,99,116,101,100,46,0
kfm_L_str_104:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,114,97,116,101,32,116,104,101,32,111,112,116,105,99,97,108,32,116,114,97,121,46,0
kfm_L_str_105:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,82,101,102,114,101,115,104,32,116,104,101,32,100,105,114,101,99,116,111,114,121,46,0
kfm_L_str_106:
        db 67,97,110,110,111,116,32,99,104,101,99,107,32,100,101,115,116,105,110,97,116,105,111,110,46,0
kfm_L_str_107:
        db 67,111,117,108,100,32,110,111,116,32,114,101,110,97,109,101,32,116,104,101,32,105,116,101,109,46,0
kfm_L_str_108:
        db 82,101,110,97,109,101,100,46,0
kfm_L_str_109:
        db 84,97,114,103,101,116,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfm_L_str_110:
        db 68,101,115,116,105,110,97,116,105,111,110,32,102,111,108,100,101,114,32,110,111,116,32,102,111,117,110,100,46,0
kfm_L_str_111:
        db 70,105,108,101,32,112,97,116,104,32,105,115,32,116,111,111,32,108,111,110,103,46,0
kfm_L_str_112:
        db 47,80,82,79,71,82,65,77,83,47,75,73,86,46,66,73,78,0
kfm_L_str_113:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,105,109,97,103,101,32,102,111,114,32,119,97,108,108,112,97,112,101,114,46,0
kfm_L_str_114:
        db 67,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,99,108,105,112,98,111,97,114,100,32,108,105,115,116,46,0
kfm_L_str_115:
        db 73,110,118,97,108,105,100,32,115,111,117,114,99,101,32,112,97,116,104,46,0
kfm_L_str_116:
        db 70,105,108,101,32,108,105,115,116,32,116,111,111,32,108,97,114,103,101,46,32,83,101,108,101,99,116,32,102,101,119,101,114,32,101,110,116,114,105,101,115,46,0
kfm_L_str_117:
        db 83,101,108,101,99,116,32,102,105,108,101,115,32,111,114,32,102,111,108,100,101,114,115,32,102,105,114,115,116,46,0
kfm_L_str_118:
        db 67,97,110,110,111,116,32,112,117,116,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
kfm_L_str_119:
        db 67,117,116,32,115,101,108,101,99,116,101,100,32,105,116,101,109,115,46,32,67,116,114,108,43,86,32,116,111,32,109,111,118,101,46,0
kfm_L_str_120:
        db 67,111,112,105,101,100,32,102,105,108,101,32,108,105,115,116,46,32,67,116,114,108,43,86,32,116,111,32,112,97,115,116,101,46,0
kfm_L_str_121:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,99,108,105,112,98,111,97,114,100,46,0
kfm_L_str_122:
        db 78,111,32,117,115,97,98,108,101,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
kfm_L_str_123:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
kfm_L_str_124:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,111,108,100,101,114,46,0
kfm_L_str_125:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,0
kfm_L_str_126:
        db 77,111,118,101,32,0
kfm_L_str_127:
        db 67,111,112,121,32,0
kfm_L_str_128:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,104,101,114,101,63,0
kfm_L_str_129:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,115,32,104,101,114,101,63,0
kfm_L_str_130:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
kfm_L_str_131:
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
kfm_L_str_132:
        db 67,108,105,112,98,111,97,114,100,32,99,104,97,110,103,101,100,46,32,80,97,115,116,101,32,97,103,97,105,110,46,0
kfm_L_str_133:
        db 84,97,114,103,101,116,32,115,97,118,101,100,46,32,67,104,101,99,107,32,115,111,117,114,99,101,46,0
kfm_L_str_134:
        db 70,111,108,100,101,114,32,114,101,109,111,118,101,100,46,32,67,104,101,99,107,32,100,105,115,107,32,115,112,97,99,101,46,0
kfm_L_str_135:
        db 70,111,108,100,101,114,32,111,114,32,116,114,97,110,115,102,101,114,32,105,115,32,105,110,32,117,115,101,46,0
kfm_L_str_136:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
kfm_L_str_137:
        db 70,111,108,100,101,114,32,111,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
kfm_L_str_138:
        db 79,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,46,0
kfm_L_str_139:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,110,97,109,101,46,0
kfm_L_str_140:
        db 73,110,118,97,108,105,100,32,102,105,108,101,32,112,97,116,104,46,0
kfm_L_str_141:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
kfm_L_str_142:
        db 67,97,110,110,111,116,32,109,111,118,101,32,97,32,114,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
kfm_L_str_143:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,32,78,111,32,102,105,108,101,115,32,111,118,101,114,119,114,105,116,116,101,110,46,0
kfm_L_str_144:
        db 83,111,117,114,99,101,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
kfm_L_str_145:
        db 82,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
kfm_L_str_146:
        db 70,105,108,101,32,101,120,99,101,101,100,115,32,70,65,84,51,50,32,115,105,122,101,32,108,105,109,105,116,46,0
kfm_L_str_147:
        db 67,97,110,110,111,116,32,111,112,101,110,32,115,111,117,114,99,101,46,0
kfm_L_str_148:
        db 67,97,110,110,111,116,32,115,116,97,103,101,32,99,111,112,121,46,0
kfm_L_str_149:
        db 83,111,117,114,99,101,32,114,101,97,100,32,102,97,105,108,101,100,46,0
kfm_L_str_150:
        db 67,111,112,121,32,119,114,105,116,101,32,102,97,105,108,101,100,46,0
kfm_L_str_151:
        db 83,111,117,114,99,101,32,108,101,110,103,116,104,32,99,104,97,110,103,101,100,46,0
kfm_L_str_152:
        db 83,111,117,114,99,101,32,105,115,32,105,110,32,117,115,101,46,0
kfm_L_str_153:
        db 67,97,110,110,111,116,32,99,111,109,109,105,116,32,109,111,118,101,46,0
kfm_L_str_154:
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
        rb 4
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
target_directory:
        rb 4096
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
