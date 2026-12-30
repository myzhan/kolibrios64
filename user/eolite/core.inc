; Generated native x86-64 assembly.
eolite_exit:
        push rbp
        mov rbp, rsp
        cmp qword[panes], 0
        je eolite_LBB0_1
        xor edi, edi
        pop rbp
        jmp persist
eolite_LBB0_1:
        pop rbp
        ret
persist:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov ebx, edi
        xor r15d, r15d
        push 13
        pop rdi
        push 40
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, dword[win_x]
        mov r12, rax
        shr r12, 16
        add r12d, -24
        cmp rax, 1572864
        movzx r13d, ax
        cmovl r13d, ecx
        mov eax, dword[win_y]
        cmovl r12d, eax
        mov dword[rbp - 44], ebx
        test ebx, ebx
        jne eolite_LBB1_6
        cmp r13d, ecx
        jne eolite_LBB1_6
        cmp r12d, eax
        jne eolite_LBB1_6
        mov eax, dword[client_width]
        cmp eax, dword[win_w]
        jne eolite_LBB1_6
        mov eax, dword[client_height]
        cmp eax, dword[win_h]
        jne eolite_LBB1_6
        push 1
        pop r15
        jmp eolite_LBB1_26
eolite_LBB1_6:
        lea rdi, [config_path]
        lea rsi, [config]
        mov edx, 65536
        call load_bounded
        mov rbx, rax
        cmp ebx, -3
        cmove ebx, r15d
        test ebx, ebx
        js eolite_LBB1_26
        mov eax, dword[settings]
        mov ecx, eax
        and ecx, 1
        mov edx, eax
        shr edx, 1
        and edx, 1
        mov esi, eax
        shr esi, 2
        and esi, 1
        shr eax, 3
        and eax, 1
        xor r14d, r14d
        cmp dword[rbp - 44], 0
        mov dword[rbp - 96], ecx
        mov dword[rbp - 92], edx
        mov dword[rbp - 88], esi
        mov dword[rbp - 84], eax
        mov eax, dword[font_size]
        mov dword[rbp - 80], eax
        mov eax, dword[line_height]
        mov dword[rbp - 76], eax
        mov dword[rbp - 48], r13d
        mov dword[rbp - 72], r13d
        mov qword[rbp - 104], r12
        mov dword[rbp - 68], r12d
        mov eax, dword[client_width]
        mov dword[rbp - 64], eax
        mov eax, dword[client_height]
        mov dword[rbp - 60], eax
        push 6
        pop r12
        cmovne r12, r14
        push 10
        pop r13
        sub r13, r12
        lea rax, [4*r12 - 96]
        add rax, rbp
        mov qword[rbp - 112], rax
        shl r12d, 3
        lea r15, [rbp - 128]
eolite_LBB1_8:
        cmp r13, r14
        je eolite_LBB1_11
        mov rax, qword[rbp - 112]
        mov esi, dword[rax + 4*r14]
        mov rdi, r15
        call ft_number
        lea rax, [r12 + 8*r14]
        lea rcx, [option_keys]
        mov rdx, qword[rcx + rax]
        lea rdi, [config]
        lea rsi, [eolite_L_str]
        mov ecx, ebx
        mov r8, r15
        mov r9d, 65536
        call ini_store
        mov ebx, eax
        inc r14
        test eax, eax
        jns eolite_LBB1_8
eolite_LBB1_10:
        xor r15d, r15d
eolite_LBB1_26:
        mov eax, r15d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB1_11:
        cmp dword[rbp - 44], 0
        je eolite_LBB1_24
        lea r15, [default_path]
        mov rdi, r15
        mov esi, 4096
        call ft_length
        test eax, -4097
        je eolite_LBB1_10
        mov r12d, eax
        mov r13d, eax
        xor eax, eax
eolite_LBB1_14:
        cmp r13, rax
        je eolite_LBB1_16
        cmp byte[rax + r15], 32
        lea rax, [rax + 1]
        jae eolite_LBB1_14
        jmp eolite_LBB1_10
eolite_LBB1_16:
        lea rdi, [config]
        lea rsi, [eolite_L_str]
        lea rdx, [eolite_L_str_11]
        lea r8, [eolite_L_str_12]
        mov ecx, ebx
        mov r9d, 65536
        call ini_store
        xor r15d, r15d
        test eax, eax
        jle eolite_LBB1_26
        mov r14d, eax
        lea ebx, [r14 + r12]
        dec ebx
        cmp ebx, 65536
        ja eolite_LBB1_26
        lea rdi, [config]
        lea rsi, [eolite_L_str]
        lea rdx, [eolite_L_str_11]
        mov ecx, r14d
        call ini_position
        test rax, rax
        je eolite_LBB1_26
        cmp byte[rax], 46
        jne eolite_LBB1_26
        dec r12d
        mov edx, r14d
        mov ecx, r12d
        lea rsi, [config]
        add rdx, rsi
        dec rdx
eolite_LBB1_21:
        cmp rdx, rax
        jbe eolite_LBB1_23
        mov sil, byte[rdx]
        mov byte[rdx + rcx], sil
        dec rdx
        jmp eolite_LBB1_21
eolite_LBB1_23:
        lea rsi, [default_path]
        mov rdi, rax
        mov rdx, r13
        call memcpy
eolite_LBB1_24:
        mov r8d, ebx
        lea rdx, [config_path]
        lea rcx, [config]
        xor r15d, r15d
        push 11
        pop rdi
        xor esi, esi
        call native_call
        test rax, rax
        js eolite_LBB1_26
        mov eax, dword[rbp - 48]
        mov dword[win_x], eax
        mov rax, qword[rbp - 104]
        mov dword[win_y], eax
        mov eax, dword[client_width]
        mov dword[win_w], eax
        mov eax, dword[client_height]
        mov dword[win_h], eax
        push 1
        pop rax
        mov r15d, eax
        jmp eolite_LBB1_26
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
        cmp byte[rdi], 45
        jne eolite_LBB2_14
        movzx eax, byte[rbx + 1]
        cmp eax, 118
        je eolite_LBB2_3
        cmp eax, 100
        jne eolite_LBB2_14
eolite_LBB2_3:
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 12583462
        mov ecx, 15597800
        xor r8d, r8d
        call native_call
        test rax, rax
        js eolite_LBB2_392
        push 13
        pop r14
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 57
        pop rsi
        mov edx, 422400
        mov rdi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle eolite_LBB2_392
        mov qword[frame], rax
        mov dword[client_width], 550
        mov dword[client_height], 192
        lea rdi, [media_generation]
        call read_volumes
        and dword[remembered], 0
        and dword[skipped], 0
        and dword[resolution], 0
        and qword[worker_name], 0
        mov qword[volume_mask], rax
        and dword[private_op], 0
        mov byte[conflict_cancelled], 0
        mov r15b, byte[rbx + 1]
        lea r14, [rbx + 2]
        xor eax, eax
        mov edi, 4474188
        cmp r15b, 100
        sete al
        mov dword[deleting], eax
        je eolite_LBB2_8
        mov r12b, byte[r14]
        mov eax, r12d
        and al, -2
        xor edi, edi
        cmp al, 48
        jne eolite_LBB2_9
        add rbx, 3
        xor edi, edi
        cmp r12b, 48
        sete dil
        add edi, 3
        mov r14, rbx
eolite_LBB2_8:
        mov r12b, byte[r14]
eolite_LBB2_9:
        cmp r12b, 64
        jne eolite_LBB2_337
        mov al, byte[r14 + 1]
        add al, -58
        lea rbx, [eolite_L_str_15]
        cmp al, -10
        jb eolite_LBB2_375
        push 10
        pop rcx
        inc r14
        xor r13d, r13d
eolite_LBB2_12:
        mov al, byte[r14]
        lea edx, [rax - 48]
        cmp dl, 9
        ja eolite_LBB2_338
        inc r14
        movzx eax, dl
        imul rsi, r13, 10
        add rsi, rax
        not rax
        xor edx, edx
        div rcx
        cmp r13, rax
        mov r13, rsi
        jbe eolite_LBB2_12
        jmp eolite_LBB2_375
eolite_LBB2_14:
        lea rdi, [eolite_L_str_114]
        lea rsi, [config]
        mov edx, 65536
        call load_bounded
        cmp eax, -3
        jne eolite_LBB2_16
        lea rdi, [eolite_L_str_115]
        lea rsi, [config]
        mov edx, 65536
        call load_bounded
eolite_LBB2_16:
        push 1
        pop r14
        test eax, eax
        jle eolite_LBB2_19
        lea rdi, [eolite_L_str_116]
        lea rsi, [eolite_L_str_117]
        lea rdx, [config]
        lea r8, [rbp - 128]
        push 16
        pop r9
        mov ecx, eax
        call get_setting
        test eax, eax
        je eolite_LBB2_19
        lea rsi, [eolite_L_str_118]
        lea rdi, [rbp - 128]
        call compare_text
        xor r14d, r14d
        test eax, eax
        setne r14b
eolite_LBB2_19:
        mov dword[smoothing], r14d
        lea rdi, [config_path]
        lea rsi, [config]
        mov edx, 65536
        call load_bounded
        and dword[settings], 0
        mov r14, rax
        xor r15d, r15d
eolite_LBB2_20:
        cmp r15d, 4
        je eolite_LBB2_22
        mov r8d, r15d
        and r8d, 1
        mov edi, r14d
        mov esi, r15d
        xor edx, edx
        push 1
        pop rcx
        call number_setting
        mov ecx, r15d
        shl eax, cl
        or dword[settings], eax
        inc r15d
        jmp eolite_LBB2_20
eolite_LBB2_22:
        push 4
        pop rsi
        push 9
        pop r15
        push 22
        pop rcx
        push 13
        pop r8
        mov edi, r14d
        mov edx, r15d
        call number_setting
        mov dword[font_size], eax
        push 5
        pop rsi
        push 18
        pop rdx
        push 64
        pop rcx
        push 19
        pop r8
        mov edi, r14d
        call number_setting
        mov dword[line_height], eax
        push 6
        pop rsi
        push 100
        pop r8
        mov edi, r14d
        xor edx, edx
        mov ecx, 32767
        call number_setting
        mov dword[win_x], eax
        push 7
        pop rsi
        push 30
        pop r8
        mov edi, r14d
        xor edx, edx
        mov ecx, 32767
        call number_setting
        mov dword[win_y], eax
        push 8
        pop rsi
        mov edi, r14d
        mov edx, 550
        mov ecx, 32767
        mov r8d, 550
        call number_setting
        mov dword[win_w], eax
        mov edi, r14d
        mov esi, r15d
        mov edx, 320
        mov ecx, 32767
        mov r8d, 517
        call number_setting
        mov dword[win_h], eax
        test r14d, r14d
        jle eolite_LBB2_25
        lea rdi, [eolite_L_str]
        lea rsi, [eolite_L_str_11]
        lea rdx, [config]
        lea r8, [default_path]
        mov ecx, r14d
        mov r9d, 4096
        call get_setting
        test eax, eax
        je eolite_LBB2_25
        cmp byte[default_path], 0
        jne eolite_LBB2_26
eolite_LBB2_25:
        lea rdi, [default_path]
        lea rdx, [eolite_L_str_119]
        mov esi, 4096
        call copy_text
eolite_LBB2_26:
        mov eax, dword[win_h]
        shl eax, 16
        or eax, dword[win_w]
        movsxd rdx, eax
        mov eax, dword[win_y]
        shl eax, 16
        or eax, dword[win_x]
        movsxd rcx, eax
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns eolite_LBB2_28
        mov dword[win_x], 100
        mov dword[win_y], 30
        mov dword[win_w], 550
        mov dword[win_h], 517
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 33882662
        mov ecx, 1966180
        xor r8d, r8d
        call native_call
eolite_LBB2_28:
        push 13
        pop r14
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        movsxd r15, dword[win_w]
        movsxd r12, dword[win_h]
        mov eax, 1581152
        mov qword[client_prefix], rax
        mov rdx, r15
        imul rdx, r12
        shl rdx, 2
        add rdx, rax
        push 57
        pop rsi
        mov rdi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js eolite_LBB2_392
        mov r14, rax
        mov rax, qword[client_prefix]
        add rax, r14
        mov qword[frame], rax
        mov dword[client_width], r15d
        mov dword[client_height], r12d
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 20972070
        xor ecx, ecx
        call native_call
        test r14, r14
        je eolite_LBB2_392
        mov qword[panes], r14
        mov byte[scroll_pane], 1
        mov edi, dword[settings]
        call apply_settings
        lea rdi, [media_generation]
        call read_volumes
        mov qword[volume_mask], rax
        mov rdi, qword[panes]
        bsf rsi, rax
        mov eax, 0
        cmove esi, eax
        call set_volume
        mov rdi, rbx
        call open_argument
eolite_LBB2_31:
        call paint
eolite_LBB2_32:
        mov eax, dword[dialog]
        movzx esi, byte[retry_resize]
        cmp dword[info], 0
        mov dword[rbp - 64], eax
        je eolite_LBB2_34
        xor edx, edx
        jmp eolite_LBB2_37
eolite_LBB2_34:
        cmp eax, 14
        jne eolite_LBB2_36
        xor eax, eax
        cmp dword[batch+4160], 0
        setne al
        lea rdx, [rax + 4*rax]
        jmp eolite_LBB2_37
eolite_LBB2_36:
        movzx eax, byte[scroll_pane]
        xor eax, 1
        or eax, dword[middle_down]
        cmp qword[scans], 0
        push 1
        pop rcx
        mov rdx, rcx
        push 20
        pop rdi
        cmove rdx, rdi
        test eax, eax
        cmovne rdx, rcx
eolite_LBB2_37:
        xor esi, 1
        shl esi, 12
        or rsi, 2591
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        mov rax, -9223372036854775792
        test r14, rax
        jne eolite_LBB2_392
        call update_media
        mov r12d, eax
        mov rdx, qword[worker_pid]
        xor ebx, ebx
        test rdx, rdx
        je eolite_LBB2_42
        cmp dword[dialog], 0
        jne eolite_LBB2_42
        xor ebx, ebx
        push 10
        pop rdi
        push 5
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, -12
        je eolite_LBB2_42
        and qword[worker_pid], 0
        and qword[status], 0
        mov rdi, qword[panes]
        call refresh_pane
        and qword[last_click], 0
        push 1
        pop rax
        mov ebx, eax
eolite_LBB2_42:
        bt r14d, 12
        jb eolite_LBB2_44
        test byte[retry_resize], 1
        je eolite_LBB2_56
eolite_LBB2_44:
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
        jle eolite_LBB2_56
        mov r15, rax
        mov qword[rbp - 96], rbx
        mov dword[rbp - 44], r12d
        movzx edx, r15w
        mov ebx, r15d
        shr ebx, 16
        mov rcx, qword[client_prefix]
        movsxd rax, dword[client_width]
        movsxd r13, dword[client_height]
        imul r13, rax
        lea rsi, [4*r13]
        mov qword[rbp - 72], rdx
        lea eax, [4*rdx]
        mov r12, rbx
        imul r12, rax
        mov qword[rbp - 88], rcx
        add rcx, r12
        mov qword[rbp - 56], rsi
        cmp r12, rsi
        mov qword[rbp - 80], rcx
        jle eolite_LBB2_47
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 80]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js eolite_LBB2_55
eolite_LBB2_47:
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
        jne eolite_LBB2_53
        mov rax, qword[rbp - 72]
        mov dword[client_width], eax
        mov dword[client_height], ebx
        cmp r12, qword[rbp - 56]
        jge eolite_LBB2_50
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 80]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
eolite_LBB2_50:
        mov r15, qword[panes]
        mov rdi, r15
        call pane_track
        cmp dword[r15 + 4104], edx
        jbe eolite_LBB2_52
        mov dword[r15 + 4104], edx
eolite_LBB2_52:
        mov rdi, r15
        xor esi, esi
        call move_selection
        and qword[last_click], 0
        push 1
        pop r12
        jmp eolite_LBB2_57
eolite_LBB2_53:
        cmp r12, qword[rbp - 56]
        jle eolite_LBB2_55
        mov rax, qword[rbp - 88]
        lea rdx, [rax + 4*r13]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
eolite_LBB2_55:
        mov byte[retry_resize], 1
        mov r12d, dword[rbp - 44]
        mov rbx, qword[rbp - 96]
eolite_LBB2_56:
        mov eax, r14d
        and eax, 2048
        or r12d, ebx
        or r12d, eax
        je eolite_LBB2_58
eolite_LBB2_57:
        mov byte[scroll_pane], 1
        jmp eolite_LBB2_59
eolite_LBB2_58:
        xor r12d, r12d
eolite_LBB2_59:
        call kfm_modifiers
        push 1
        pop rcx
        test al, 3
        jne eolite_LBB2_62
        push 2
        pop rcx
        test al, 4
        jne eolite_LBB2_62
        shl eax, 28
        sar eax, 31
        and eax, 3
        mov ecx, eax
eolite_LBB2_62:
        cmp ecx, dword[modifier_row]
        je eolite_LBB2_64
        mov dword[modifier_row], ecx
        push 1
        pop r12
eolite_LBB2_64:
        test r14b, 1
        je eolite_LBB2_65
        call kfm_key_event
        mov r15, rax
        shr rax, 32
        mov r13d, eax
        and r13d, 65535
        je eolite_LBB2_65
        mov ecx, eax
        and ecx, 128
        jne eolite_LBB2_65
        and qword[last_click], 0
        mov byte[scroll_pane], 1
        mov ecx, dword[dialog]
        cmp ecx, 113
        je eolite_LBB2_100
        mov rbx, r15
        shr rbx, 48
        cmp ecx, 100
        je eolite_LBB2_87
        cmp ecx, 110
        je eolite_LBB2_94
        cmp ecx, 8
        jne eolite_LBB2_98
        mov edi, r13d
        call property_key
        jmp eolite_LBB2_101
eolite_LBB2_87:
        and eax, 127
        cmp eax, 72
        je eolite_LBB2_92
        cmp eax, 28
        je eolite_LBB2_204
        cmp eax, 1
        je eolite_LBB2_100
        cmp eax, 15
        jne eolite_LBB2_229
        mov ecx, ebx
        and ecx, 3
        je eolite_LBB2_229
eolite_LBB2_92:
        mov eax, dword[choice]
        add eax, 8
eolite_LBB2_93:
        xor edx, edx
        push 9
        pop rcx
        div ecx
        mov dword[choice], edx
        jmp eolite_LBB2_101
eolite_LBB2_94:
        cmp r13d, 1
        je eolite_LBB2_100
        and eax, 127
        cmp eax, 28
        jne eolite_LBB2_249
        and dword[dialog], 0
        and qword[status], 0
        cmp byte[prompt], 0
        push 1
        pop r12
        je eolite_LBB2_65
        lea rdi, [prompt]
        call open_argument
        jmp eolite_LBB2_65
eolite_LBB2_98:
        lea edx, [rcx - 111]
        cmp edx, 1
        ja eolite_LBB2_202
        cmp r13d, 1
        jne eolite_LBB2_205
eolite_LBB2_100:
        and dword[dialog], 0
eolite_LBB2_101:
        push 1
        pop r12
eolite_LBB2_65:
        test r14b, 6
        setne al
        mov cl, byte[scroll_pane]
        not cl
        or cl, al
        movzx eax, cl
        and eax, 1
        or eax, dword[middle_down]
        je eolite_LBB2_137
        call nav_pointer
        mov r13, rax
        mov rbx, rax
        shr rbx, 32
        test r13d, r13d
        js eolite_LBB2_68
        mov eax, ebx
        and eax, 1
        jne eolite_LBB2_69
eolite_LBB2_68:
        mov byte[scroll_pane], 1
eolite_LBB2_69:
        mov eax, dword[dialog]
        test r13d, r13d
        js eolite_LBB2_85
        mov ecx, ebx
        and ecx, 771
        or ecx, eax
        jne eolite_LBB2_85
        movzx edx, r13w
        mov esi, r13d
        shr esi, 16
        bt ebx, 10
        jb eolite_LBB2_86
        xor ecx, ecx
        cmp dword[middle_down], 0
        je eolite_LBB2_105
        test bl, 4
        jne eolite_LBB2_75
        and dword[middle_down], 0
eolite_LBB2_75:
        sub edx, dword[middle_gesture.middle_x]
        sub esi, dword[middle_gesture.middle_y]
        mov edi, edx
        neg edi
        cmovs edi, edx
        mov r8d, esi
        neg r8d
        cmovs r8d, esi
        cmp edi, r8d
        jbe eolite_LBB2_102
        cmp edi, 151
        jb eolite_LBB2_105
        xor edi, edi
        test edx, edx
        setg dil
        call history_go
        jmp eolite_LBB2_104
eolite_LBB2_85:
        and dword[middle_down], 0
        test r13d, r13d
        jns eolite_LBB2_106
        jmp eolite_LBB2_119
eolite_LBB2_86:
        mov dword[middle_gesture.middle_x], edx
        mov dword[middle_gesture.middle_y], esi
        mov ecx, ebx
        shr ecx, 2
        and ecx, 1
        mov dword[middle_down], ecx
        mov byte[scroll_pane], 1
        and qword[last_click], 0
        xor ecx, ecx
        jmp eolite_LBB2_105
eolite_LBB2_102:
        cmp esi, -101
        jg eolite_LBB2_105
        mov rdi, qword[panes]
        call go_parent
eolite_LBB2_104:
        and dword[middle_down], 0
        mov eax, dword[dialog]
        push 1
        pop rcx
eolite_LBB2_105:
        or r12d, ecx
eolite_LBB2_106:
        bt ebx, 9
        jae eolite_LBB2_118
        test eax, eax
        jne eolite_LBB2_118
        and qword[last_click], 0
        mov byte[scroll_pane], 1
        movzx r15d, r13w
        push 1
        pop r8
        cmp r15d, 192
        jb eolite_LBB2_138
        cmp r13d, 3735552
        jb eolite_LBB2_138
        mov eax, dword[client_width]
        add eax, -16
        cmp r15d, eax
        jge eolite_LBB2_138
        shr r13d, 16
        mov esi, dword[client_height]
        lea eax, [rsi - 75]
        mov ecx, dword[row_height]
        cdq
        idiv ecx
        neg edx
        lea eax, [rsi + rdx]
        add eax, -18
        cmp r13d, eax
        jge eolite_LBB2_138
        mov rsi, qword[panes]
        lea eax, [r13 - 57]
        cdq
        idiv ecx
        mov r12d, eax
        add r12d, dword[rsi + 4104]
        mov ebx, dword[rsi + 4096]
        cmp r12d, ebx
        jae eolite_LBB2_115
        mov qword[rbp - 56], rsi
        mov dword[rsi + 4100], r12d
        call current
        test byte[rax + 12], 4
        jne eolite_LBB2_115
        mov rbx, qword[rbp - 56]
        mov rdi, rbx
        xor esi, esi
        call mark_items
        mov ebx, dword[rbx + 4096]
eolite_LBB2_115:
        xor ecx, ecx
        cmp r12d, ebx
        setae cl
        push 112
        pop rdi
        mov esi, r15d
        mov edx, r13d
eolite_LBB2_116:
        call begin_menu
eolite_LBB2_117:
        push 1
        pop r8
        jmp eolite_LBB2_138
eolite_LBB2_118:
        bt ebx, 8
        jb eolite_LBB2_124
eolite_LBB2_119:
        cmp byte[scroll_pane], 0
        jne eolite_LBB2_137
        mov r15, qword[panes]
        sar r13d, 16
        sub r13d, dword[scroll_grab]
        add r13d, -57
        mov rdi, r15
        call pane_track
        xor esi, esi
        test r13d, r13d
        jle eolite_LBB2_136
        mov rcx, rax
        shr rcx, 32
        test ecx, ecx
        je eolite_LBB2_136
        cmp r13d, ecx
        jge eolite_LBB2_135
        imul r13d, edx
        mov eax, ecx
        shr eax, 1
        add eax, r13d
        cdq
        idiv ecx
        mov esi, eax
        jmp eolite_LBB2_136
eolite_LBB2_124:
        mov byte[scroll_pane], 1
        movzx ebx, r13w
        mov esi, dword[client_width]
        push 1
        pop r8
        cmp ebx, esi
        jge eolite_LBB2_138
        mov ecx, r13d
        shr ecx, 16
        mov edi, dword[client_height]
        cmp ecx, edi
        jge eolite_LBB2_138
        cmp eax, 113
        je eolite_LBB2_256
        cmp eax, 100
        je eolite_LBB2_213
        cmp eax, 110
        je eolite_LBB2_217
        cmp eax, 8
        jne eolite_LBB2_223
        add esi, -544
        mov eax, esi
        cdq
        push -2
        pop rsi
        idiv esi
        mov r15d, eax
        add r15d, ebx
        add edi, -192
        mov eax, edi
        cdq
        idiv esi
        mov r12d, eax
        add r12d, ecx
        cmp byte[attrs.6], 1
        je eolite_LBB2_273
        cmp r15d, 320
        jl eolite_LBB2_273
        cmp r15d, 527
        jg eolite_LBB2_273
        lea eax, [r12 - 10]
        cmp eax, 23
        ja eolite_LBB2_257
        xor edi, edi
        call copy_property_path
        jmp eolite_LBB2_117
eolite_LBB2_135:
        mov esi, edx
eolite_LBB2_136:
        mov rdi, r15
        call scroll_to
        or r12d, eax
eolite_LBB2_137:
        mov r8d, r12d
eolite_LBB2_138:
        xor ebx, ebx
        push 8
        pop r15
        mov r12d, r8d
eolite_LBB2_139:
        cmp ebx, 2
        je eolite_LBB2_151
        test ebx, ebx
        mov eax, 512
        cmove eax, r15d
        test eax, r14d
        je eolite_LBB2_150
        lea rdi, [rbp - 128]
        test ebx, ebx
        je eolite_LBB2_143
        call kfm_hscroll
        jmp eolite_LBB2_144
eolite_LBB2_143:
        call kfm_scroll
eolite_LBB2_144:
        mov esi, eax
        cmp dword[dialog], 0
        jne eolite_LBB2_150
        mov ecx, dword[rbp - 128]
        movzx eax, cx
        cmp eax, 192
        jb eolite_LBB2_150
        cmp ecx, 3735552
        jb eolite_LBB2_150
        cmp eax, dword[client_width]
        jge eolite_LBB2_150
        shr ecx, 16
        mov edi, dword[client_height]
        lea eax, [rdi - 75]
        cdq
        idiv dword[row_height]
        neg edx
        lea eax, [rdi + rdx]
        add eax, -18
        cmp ecx, eax
        jge eolite_LBB2_150
        mov rdi, qword[panes]
        add esi, dword[rdi + 4104]
        call scroll_to
        or r12d, eax
eolite_LBB2_150:
        inc ebx
        jmp eolite_LBB2_139
eolite_LBB2_151:
        cmp dword[rbp - 64], 14
        jne eolite_LBB2_154
        cmp dword[dialog], 14
        jne eolite_LBB2_154
        call advance_batch
        or r12d, eax
eolite_LBB2_154:
        cmp dword[info], 0
        je eolite_LBB2_159
        call advance_info
        mov r15d, eax
        cmp byte[attrs.6], 1
        jne eolite_LBB2_158
        cmp dword[info], 0
        jne eolite_LBB2_158
        cmp dword[totals+24], 0
        lea rdi, [eolite_L_str_314]
        lea rax, [eolite_L_str_315]
        cmove rdi, rax
        call finish_properties
eolite_LBB2_158:
        or r12d, r15d
eolite_LBB2_159:
        test r14, r14
        setne al
        test r12d, r12d
        setne cl
        or cl, al
        movzx ebx, cl
        call clock_ticks
        or ebx, dword[middle_down]
        jne eolite_LBB2_199
        cmp dword[dialog], 0
        jne eolite_LBB2_199
        test byte[scroll_pane], 1
        je eolite_LBB2_199
        cmp qword[worker_pid], 0
        jne eolite_LBB2_199
        mov rcx, qword[scans]
        mov qword[rbp - 88], rcx
        test rcx, rcx
        jne eolite_LBB2_165
        mov rcx, rax
        sub rcx, qword[idle_refresh.last]
        cmp rcx, 150
        jb eolite_LBB2_200
eolite_LBB2_165:
        mov qword[rbp - 136], rax
        mov al, 1
        xor ebx, ebx
        mov dword[rbp - 44], r12d
eolite_LBB2_166:
        cmp qword[rbp - 88], 0
        setne dl
        mov rcx, qword[scans]
        test rcx, rcx
        sete sil
        test al, 1
        je eolite_LBB2_201
        and dl, sil
        jne eolite_LBB2_201
        mov r14, qword[panes]
        test rcx, rcx
        je eolite_LBB2_186
eolite_LBB2_169:
        lea rax, [r14 + 4144]
        mov qword[rbp - 80], rax
        xor r15d, r15d
        xor r13d, r13d
        mov dword[rbp - 72], ebx
        mov qword[rbp - 56], r14
eolite_LBB2_170:
        cmp r13d, 8
        je eolite_LBB2_187
        mov rdx, qword[scans]
        dec rdx
        mov r8d, 16384
        push 13
        pop rdi
        push 105
        pop rsi
        lea rcx, [read_buffer]
        call native_call
        lea rcx, [rax - 1]
        cmp rcx, 16383
        ja eolite_LBB2_194
        mov ecx, eax
        and ecx, 1023
        jne eolite_LBB2_194
        shr rax, 10
        mov r12d, dword[scans+8]
        inc r12d
        lea r15, [read_buffer+32]
        mov dword[rbp - 96], r13d
eolite_LBB2_174:
        sub rax, 1
        jb eolite_LBB2_184
        mov qword[rbp - 64], rax
        mov qword[rbp - 112], r15
        cmp byte[r15], 0
        je eolite_LBB2_177
        mov rdi, r15
        mov esi, 984
        call ft_length
        cmp eax, 984
        jne eolite_LBB2_178
        jmp eolite_LBB2_185
eolite_LBB2_177:
        lea rsi, [r15 - 16]
        lea rbx, [rbp - 149]
        mov rdi, rbx
        call alias_name
        mov qword[rbp - 112], rbx
eolite_LBB2_178:
        mov bl, byte[r15 - 32]
        mov eax, ebx
        shr al, 4
        and al, 1
        mov byte[rbp - 116], al
        mov r14, qword[r15 - 24]
        mov qword[rbp - 128], r14
        mov r13d, dword[r15 - 4]
        mov dword[rbp - 120], r13d
        mov rdi, qword[rbp - 56]
        lea rsi, [rbp - 128]
        call idle_find
        test rax, rax
        je eolite_LBB2_185
        cmp qword[rax], r14
        jne eolite_LBB2_185
        cmp dword[rax + 8], r13d
        jne eolite_LBB2_185
        cmp byte[rax + 13], bl
        jne eolite_LBB2_185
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
        mov ecx, eax
        shr ecx, 3
        lea rsi, [scans]
        movzx esi, byte[rcx + rsi + 12]
        and eax, 7
        bt esi, eax
        jb eolite_LBB2_185
        or dl, sil
        lea rax, [scans]
        mov byte[rcx + rax + 12], dl
        mov dword[scans+8], r12d
        add r15, 1024
        inc r12d
        mov r13d, dword[rbp - 96]
        mov rax, qword[rbp - 64]
        jmp eolite_LBB2_174
eolite_LBB2_184:
        inc r13d
        mov r12d, dword[rbp - 44]
        mov ebx, dword[rbp - 72]
        mov r14, qword[rbp - 56]
        xor r15d, r15d
        jmp eolite_LBB2_170
eolite_LBB2_185:
        call idle_close
        mov rdi, qword[rbp - 56]
        call idle_reload
        mov r15d, eax
        mov r12d, dword[rbp - 44]
        mov ebx, dword[rbp - 72]
        jmp eolite_LBB2_187
eolite_LBB2_186:
        xor r15d, r15d
        cmp dword[r14 + 4124], 0
        je eolite_LBB2_188
eolite_LBB2_187:
        or ebx, r15d
        xor eax, eax
        jmp eolite_LBB2_166
eolite_LBB2_188:
        cmp byte[r14], 0
        je eolite_LBB2_187
        cmp dword[r14 + 4112], 47
        ja eolite_LBB2_187
        xor r15d, r15d
        push 4
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js eolite_LBB2_187
        inc rax
        mov qword[scans], rax
        mov eax, dword[r14 + 4116]
        xor ecx, ecx
        cmp byte[r14 + rax], 0
        setne cl
        mov dword[scans+8], ecx
        mov eax, dword[r14 + 4096]
        add eax, 7
        shr eax, 3
        xor ecx, ecx
eolite_LBB2_192:
        cmp rcx, rax
        jae eolite_LBB2_169
        lea rdx, [scans]
        mov byte[rcx + rdx + 12], 0
        inc rcx
        jmp eolite_LBB2_192
eolite_LBB2_194:
        mov r12, rax
        call idle_close
        test r12, r12
        je eolite_LBB2_196
        mov r12d, dword[rbp - 44]
        jmp eolite_LBB2_187
eolite_LBB2_196:
        cmp dword[r14 + 4120], 0
        mov r12d, dword[rbp - 44]
        jne eolite_LBB2_198
        mov eax, dword[scans+8]
        cmp eax, dword[r14 + 4096]
        je eolite_LBB2_187
eolite_LBB2_198:
        mov rdi, r14
        call idle_reload
        mov r15d, eax
        jmp eolite_LBB2_187
eolite_LBB2_199:
        mov rbx, rax
        call idle_close
        mov qword[idle_refresh.last], rbx
eolite_LBB2_200:
        test r12d, r12d
        jne eolite_LBB2_31
        jmp eolite_LBB2_32
eolite_LBB2_201:
        mov rax, qword[rbp - 136]
        mov qword[idle_refresh.last], rax
        or ebx, r12d
        jne eolite_LBB2_31
        jmp eolite_LBB2_32
eolite_LBB2_202:
        test ecx, ecx
        je eolite_LBB2_209
eolite_LBB2_203:
        mov edi, r13d
        mov esi, r15d
        mov edx, ebx
        call key_kfm2
        push 1
        pop r12
        test eax, eax
        je eolite_LBB2_65
        jmp eolite_LBB2_392
eolite_LBB2_204:
        call save_options
        jmp eolite_LBB2_101
eolite_LBB2_205:
        and eax, 127
        cmp eax, 80
        je eolite_LBB2_243
        cmp eax, 72
        je eolite_LBB2_242
        push 1
        pop r12
        cmp eax, 28
        jne eolite_LBB2_65
        call menu_command
        jmp eolite_LBB2_65
eolite_LBB2_209:
        and qword[status], 0
        push 1
        pop r12
        cmp r13d, 15
        je eolite_LBB2_65
        test bl, 4
        je eolite_LBB2_245
        lea edi, [r13 - 2]
        cmp edi, 9
        ja eolite_LBB2_245
        call open_device
        jmp eolite_LBB2_65
eolite_LBB2_213:
        add esi, -544
        mov eax, esi
        cdq
        push -2
        pop r8
        idiv r8d
        mov esi, eax
        add edi, -274
        mov eax, edi
        cdq
        idiv r8d
        mov edx, eax
        lea eax, [rsi + rbx]
        add eax, -528
        push 1
        pop r8
        cmp eax, -512
        jb eolite_LBB2_138
        add esi, ebx
        add edx, ecx
        lea eax, [rdx - 32]
        cmp eax, 197
        ja eolite_LBB2_254
        movzx eax, al
        mov cl, 22
        div cl
        movzx eax, al
        mov dword[choice], eax
        add edx, -164
        cmp edx, 21
        ja eolite_LBB2_269
        lea edi, [rsi - 20]
        shr edi, 3
        cmp esi, 21
        mov eax, 0
        cmovb edi, eax
        jmp eolite_LBB2_222
eolite_LBB2_217:
        add esi, -544
        mov eax, esi
        cdq
        push 2
        pop rsi
        idiv esi
        mov esi, eax
        lea eax, [rsi + 16]
        cmp ebx, eax
        jl eolite_LBB2_256
        lea eax, [rsi + 526]
        cmp ebx, eax
        jae eolite_LBB2_256
        add edi, -192
        mov eax, edi
        cdq
        push 2
        pop rdi
        idiv edi
        lea edx, [rax + 44]
        cmp ecx, edx
        jl eolite_LBB2_256
        add eax, 66
        cmp ecx, eax
        jge eolite_LBB2_256
        sub ebx, esi
        lea edi, [rbx - 20]
        shr edi, 3
        cmp ebx, 21
        mov eax, 0
        cmovl edi, eax
eolite_LBB2_222:
        call place_caret
        jmp eolite_LBB2_117
eolite_LBB2_223:
        lea edx, [rax - 111]
        cmp edx, 1
        ja eolite_LBB2_232
        mov eax, dword[menu_left]
        cmp ebx, eax
        jl eolite_LBB2_256
        add eax, 196
        cmp ebx, eax
        jge eolite_LBB2_256
        mov edx, dword[menu_top]
        mov eax, ecx
        sub eax, edx
        jl eolite_LBB2_256
        imul esi, dword[menu_rows], 20
        add esi, edx
        cmp ecx, esi
        jge eolite_LBB2_256
        cdq
        push 20
        pop rcx
        idiv ecx
        mov dword[menu_row], eax
        call menu_command
        jmp eolite_LBB2_117
eolite_LBB2_229:
        cmp eax, 80
        je eolite_LBB2_231
        cmp eax, 15
        jne eolite_LBB2_248
eolite_LBB2_231:
        mov eax, dword[choice]
        inc eax
        jmp eolite_LBB2_93
eolite_LBB2_232:
        test eax, eax
        je eolite_LBB2_262
        cmp eax, 101
        jne eolite_LBB2_265
        push -1
        pop rax
        cmp r13d, 2031616
        jb eolite_LBB2_236
        add ecx, -31
        mov eax, ecx
        xor edx, edx
        push 20
        pop rcx
        div ecx
eolite_LBB2_236:
        cmp ebx, 246
        jb eolite_LBB2_256
        add esi, -32
        cmp ebx, esi
        jge eolite_LBB2_256
        test eax, eax
        js eolite_LBB2_256
        cmp eax, 7
        jg eolite_LBB2_256
        add eax, dword[first_parent]
        cmp eax, dword[parents]
        jae eolite_LBB2_256
        mov dword[choice], eax
        call choose_parent
        jmp eolite_LBB2_117
eolite_LBB2_242:
        mov eax, dword[menu_row]
        mov ecx, dword[menu_rows]
        add eax, ecx
        dec eax
        xor edx, edx
        div ecx
        jmp eolite_LBB2_244
eolite_LBB2_243:
        mov eax, dword[menu_row]
        inc eax
        xor edx, edx
        div dword[menu_rows]
eolite_LBB2_244:
        mov dword[menu_row], edx
        jmp eolite_LBB2_101
eolite_LBB2_245:
        cmp r13d, 38
        jne eolite_LBB2_259
        mov ecx, ebx
        and ecx, 4
        je eolite_LBB2_259
        call begin_path
        jmp eolite_LBB2_65
eolite_LBB2_248:
        cmp dword[choice], 6
        jne eolite_LBB2_266
eolite_LBB2_249:
        test bl, 4
        je eolite_LBB2_251
        mov edi, r13d
        call name_shortcut
        push 1
        pop r12
        test eax, eax
        jne eolite_LBB2_65
eolite_LBB2_251:
        test bl, 3
        je eolite_LBB2_253
        mov edi, r13d
        push 1
        pop r12
        mov esi, r12d
        call move_editor
        test eax, eax
        jne eolite_LBB2_65
eolite_LBB2_253:
        mov edi, r13d
        mov esi, r15d
        call edit_name
        jmp eolite_LBB2_101
eolite_LBB2_254:
        add edx, -236
        cmp edx, 25
        ja eolite_LBB2_138
        cmp esi, 382
        jb eolite_LBB2_287
eolite_LBB2_256:
        and dword[dialog], 0
        jmp eolite_LBB2_138
eolite_LBB2_257:
        lea eax, [r12 - 174]
        cmp eax, 23
        ja eolite_LBB2_270
        push 1
        pop rdi
        call copy_property_path
        jmp eolite_LBB2_271
eolite_LBB2_259:
        mov ecx, eax
        and ecx, 127
        cmp ecx, 28
        jne eolite_LBB2_284
        mov ecx, ebx
        and ecx, 7
        cmp ecx, 4
        jne eolite_LBB2_284
        call eolite_open_with
        jmp eolite_LBB2_65
eolite_LBB2_262:
        cmp r13d, 3735552
        jb eolite_LBB2_278
        cmp ebx, 192
        jb eolite_LBB2_278
        lea eax, [rdi - 75]
        cdq
        idiv dword[row_height]
        neg edx
        lea eax, [rdi + rdx]
        add eax, -18
        cmp ecx, eax
        jge eolite_LBB2_278
eolite_LBB2_265:
        mov edi, r13d
        call on_click
        jmp eolite_LBB2_117
eolite_LBB2_266:
        lea ecx, [rax - 57]
        push 1
        pop r12
        cmp ecx, 20
        ja eolite_LBB2_65
        mov edx, 1310721
        bt edx, ecx
        jae eolite_LBB2_65
        xor ecx, ecx
        cmp eax, 75
        setne cl
        lea edi, [2*rcx - 1]
        call change_option
        jmp eolite_LBB2_65
eolite_LBB2_269:
        cmp esi, 430
        mov edi, 0
        sbb edi, edi
        or edi, 1
        call change_option
        jmp eolite_LBB2_117
eolite_LBB2_270:
        cmp r12d, 60
        jl eolite_LBB2_138
eolite_LBB2_271:
        lea eax, [r12 - 60]
        xor edx, edx
        mov cx, 18
        div cx
        movzx ecx, ax
        mov eax, dword[attrs.5]
        add eax, 3
        cmp eax, ecx
        jbe eolite_LBB2_273
        push 1
        pop rdi
        shl edi, cl
        call attributes_toggle
eolite_LBB2_273:
        add r12d, -136
        push 1
        pop r8
        cmp r12d, 23
        ja eolite_LBB2_138
        lea eax, [r15 - 308]
        cmp eax, 111
        ja eolite_LBB2_276
        push 28
        pop rdi
        call property_key
        jmp eolite_LBB2_117
eolite_LBB2_276:
        add r15d, -426
        cmp r15d, 105
        ja eolite_LBB2_138
        push 1
        pop rbx
        mov edi, ebx
        call property_key
        mov r8d, ebx
        jmp eolite_LBB2_138
eolite_LBB2_278:
        and qword[last_click], 0
        and qword[status], 0
        lea eax, [r13 - 327680]
        cmp eax, 1900543
        ja eolite_LBB2_289
        lea ecx, [rbx - 31]
        lea rdx, [toolbar_x]
        xor eax, eax
eolite_LBB2_280:
        cmp rax, -6
        je eolite_LBB2_300
        mov edi, dword[rdx]
        cmp ebx, edi
        jl eolite_LBB2_283
        cmp edi, ecx
        jg eolite_LBB2_315
eolite_LBB2_283:
        dec rax
        add rdx, 4
        jmp eolite_LBB2_280
eolite_LBB2_284:
        test bl, 8
        jne eolite_LBB2_297
eolite_LBB2_285:
        cmp r13d, 349
        jne eolite_LBB2_203
        mov rax, qword[panes]
        mov edx, dword[rax + 4100]
        sub edx, dword[rax + 4104]
        imul edx, dword[row_height]
        add edx, 57
        push 112
        pop rdi
        mov esi, 206
        xor ecx, ecx
        call begin_menu
        jmp eolite_LBB2_65
eolite_LBB2_287:
        cmp esi, 216
        jb eolite_LBB2_138
        call save_options
        jmp eolite_LBB2_117
eolite_LBB2_289:
        cmp ebx, 192
        jb eolite_LBB2_311
        lea eax, [r13 - 2621440]
        cmp eax, 1114111
        ja eolite_LBB2_311
        xor r15d, r15d
        mov r13, qword[panes]
eolite_LBB2_292:
        cmp r15d, 3
        je eolite_LBB2_117
        mov edi, r15d
        call field_edge
        lea r12d, [r15 + 1]
        cmp ebx, eax
        jl eolite_LBB2_296
        mov edi, r12d
        call field_edge
        cmp ebx, eax
        jge eolite_LBB2_296
        mov rdi, r13
        mov esi, r15d
        call sort_column
eolite_LBB2_296:
        mov r15d, r12d
        jmp eolite_LBB2_292
eolite_LBB2_297:
        cmp ax, 333
        je eolite_LBB2_299
        movzx eax, ax
        cmp eax, 331
        jne eolite_LBB2_318
eolite_LBB2_299:
        xor edi, edi
        cmp r13d, 333
        sete dil
        call history_go
        jmp eolite_LBB2_65
eolite_LBB2_300:
        lea eax, [rsi - 26]
        cmp ebx, eax
        jge eolite_LBB2_317
        lea eax, [rsi - 50]
        cmp ebx, eax
        jl eolite_LBB2_325
        add esi, -32
        cmp ebx, esi
        jge eolite_LBB2_325
        mov rbx, qword[panes]
        mov eax, dword[active]
        imul r15, rax, 790576
        lea rdi, [rbx + r15]
        mov esi, 4096
        call ft_length
        and dword[parents], 0
        lea rcx, [rbx + r15]
        dec rcx
        mov edx, dword[rcx + 4117]
        xor esi, esi
eolite_LBB2_304:
        cmp eax, edx
        jbe eolite_LBB2_328
        cmp rsi, 2048
        ja eolite_LBB2_328
        mov r8d, eax
        inc eax
eolite_LBB2_307:
        mov rdi, r8
        cmp r8, rdx
        jbe eolite_LBB2_309
        lea r8, [rdi - 1]
        dec eax
        cmp byte[rcx + rdi], 47
        jne eolite_LBB2_307
        jmp eolite_LBB2_310
eolite_LBB2_309:
        mov eax, edx
eolite_LBB2_310:
        cmp rdx, rdi
        sbb eax, 0
        lea rdi, [ends]
        mov dword[rdi + 4*rsi], eax
        inc rsi
        mov dword[parents], esi
        jmp eolite_LBB2_304
eolite_LBB2_311:
        add ebx, -17
        cmp ebx, 159
        ja eolite_LBB2_138
        cmp r13d, 4980736
        jb eolite_LBB2_322
        imul eax, dword[device_rows], 18
        add eax, 76
        cmp ecx, eax
        jge eolite_LBB2_322
        add ecx, -76
        mov eax, ecx
        xor edx, edx
        push 18
        pop rcx
        div ecx
        add eax, dword[device_first]
        mov edi, eax
        call open_device
        jmp eolite_LBB2_117
eolite_LBB2_315:
        mov rdi, rax
        neg rdi
        cmp edi, 1
        ja eolite_LBB2_320
        call history_go
        jmp eolite_LBB2_117
eolite_LBB2_317:
        add esi, -196
        push 111
        pop rdi
        push 34
        pop rdx
        xor ecx, ecx
        jmp eolite_LBB2_116
eolite_LBB2_318:
        lea eax, [r13 - 59]
        cmp eax, 1
        ja eolite_LBB2_285
        xor edi, edi
        call choose_disk
        jmp eolite_LBB2_65
eolite_LBB2_320:
        cmp eax, -2
        jne eolite_LBB2_330
        mov rdi, qword[panes]
        call go_parent
        jmp eolite_LBB2_117
eolite_LBB2_322:
        mov edx, dword[actions_y]
        mov eax, ecx
        sub eax, edx
        jl eolite_LBB2_332
        add edx, 54
        cmp ecx, edx
        jge eolite_LBB2_332
        cdq
        push 18
        pop rcx
        idiv ecx
        cdqe
        lea rcx, [actions]
        mov edi, dword[rcx + 4*rax]
        call function_key
        jmp eolite_LBB2_117
eolite_LBB2_325:
        push 1
        pop r8
        cmp ebx, 246
        jb eolite_LBB2_138
        cmp ebx, eax
        jge eolite_LBB2_138
        call begin_path
        jmp eolite_LBB2_117
eolite_LBB2_328:
        push 1
        pop r8
        test esi, esi
        je eolite_LBB2_138
        and dword[choice], 0
        and dword[first_parent], 0
        mov dword[dialog], 101
        jmp eolite_LBB2_138
eolite_LBB2_330:
        push -3
        pop rcx
        sub ecx, eax
        cmp ecx, 1
        ja eolite_LBB2_335
        xor esi, esi
        cmp eax, -3
        mov rdi, qword[panes]
        setne sil
        add esi, 3
        call copy_file_list
        mov qword[status], rax
        jmp eolite_LBB2_117
eolite_LBB2_332:
        lea eax, [r13 - 3670016]
        cmp eax, 1179647
        ja eolite_LBB2_138
        mov ecx, dword[device_count]
        mov eax, dword[device_rows]
        cmp ecx, eax
        jbe eolite_LBB2_336
        add eax, dword[device_first]
        cmp eax, ecx
        mov ecx, 0
        cmovae eax, ecx
        mov dword[device_first], eax
        jmp eolite_LBB2_138
eolite_LBB2_335:
        call begin_paste
        jmp eolite_LBB2_117
eolite_LBB2_336:
        xor edi, edi
        call choose_disk
        jmp eolite_LBB2_117
eolite_LBB2_337:
        xor r13d, r13d
        mov eax, r12d
eolite_LBB2_338:
        lea rbx, [eolite_L_str_16]
        cmp al, 32
        jne eolite_LBB2_375
        cmp byte[r14 + 1], 0
        je eolite_LBB2_375
        mov dword[rbp - 64], edi
        inc r14
        mov rdi, r14
        mov esi, 4096
        call ft_length
        lea rbx, [eolite_L_str_17]
        cmp eax, 4096
        je eolite_LBB2_375
        mov rdi, r14
        mov esi, eax
        call ft_directory
        test eax, eax
        mov eax, dword[rbp - 64]
        je eolite_LBB2_375
        cmp r12b, 64
        jne eolite_LBB2_346
        cmp r15b, 100
        je eolite_LBB2_346
        test eax, eax
        je eolite_LBB2_346
        cmp eax, 3
        mov eax, 5066582
        mov ecx, 4411481
        cmove ecx, eax
        mov dword[private_op], ecx
eolite_LBB2_346:
        mov rdi, qword[media_generation]
        call ft_snapshot
        mov ecx, dword[rbp - 64]
        mov rbx, rax
        test rax, rax
        jne eolite_LBB2_375
        cmp r12b, 64
        jne eolite_LBB2_350
        cmp r13, qword[ft_seen]
        je eolite_LBB2_350
        lea rbx, [eolite_L_str_18]
        jmp eolite_LBB2_375
eolite_LBB2_350:
        mov eax, dword[private_op]
        test eax, eax
        je eolite_LBB2_359
        mov r13, qword[transfer]
        cmp dword[r13 + 4], eax
        jne eolite_LBB2_359
        lea rbx, [eolite_L_str_30]
        cmp dword[r13 + 16], 1
        jne eolite_LBB2_375
        mov r15d, dword[ft_used]
        mov r12d, dword[r13 + 20]
        mov eax, r15d
        sub eax, r12d
        cmp eax, 17
        jb eolite_LBB2_375
        lea rdi, [r12 + r13]
        add rdi, 16
        mov esi, r15d
        sub esi, r12d
        add esi, -16
        call ft_name
        lea ecx, [rax - 4096]
        cmp ecx, -4095
        jb eolite_LBB2_375
        and eax, 4088
        add r12d, eax
        add r12d, 24
        sub r15d, r12d
        jbe eolite_LBB2_375
        mov edi, r12d
        add rdi, r13
        mov qword[rbp - 56], rdi
        mov esi, r15d
        call ft_name
        lea ecx, [rax - 1]
        cmp ecx, 4094
        ja eolite_LBB2_375
        inc eax
        cmp eax, r15d
        mov ecx, dword[rbp - 64]
        jne eolite_LBB2_375
        mov rax, qword[rbp - 56]
        mov qword[worker_name], rax
        mov dword[ft_used], r12d
        mov dword[r13 + 4], ecx
eolite_LBB2_359:
        test ecx, ecx
        je eolite_LBB2_361
        mov rax, qword[transfer]
        cmp ecx, dword[rax + 4]
        jne eolite_LBB2_368
eolite_LBB2_361:
        cmp dword[deleting], 0
        je eolite_LBB2_369
        mov rax, qword[transfer]
        add rax, 24
        mov qword[worker_path], rax
        mov qword[delete_anchor], r14
eolite_LBB2_363:
        xor edi, edi
        call paste_pass
        mov rdx, qword[worker_name]
        test rdx, rdx
        je eolite_LBB2_365
        lea rdi, [batch+32]
        mov esi, 4096
        call copy_text
eolite_LBB2_365:
        cmp dword[deleting], 0
        je eolite_LBB2_367
        mov dword[batch], 7
eolite_LBB2_367:
        xor ebx, ebx
        jmp eolite_LBB2_375
eolite_LBB2_368:
        lea rbx, [eolite_L_str_19]
        jmp eolite_LBB2_375
eolite_LBB2_369:
        mov rdi, r14
        call stat_path
        cmp eax, 1
        jne eolite_LBB2_374
        mov qword[worker_path], r14
        cmp qword[worker_name], 0
        jne eolite_LBB2_363
        mov rdi, qword[transfer]
        cmp dword[rdi + 4], 3
        jne eolite_LBB2_363
        add rdi, 24
        mov rsi, r14
        call compare_text
        test eax, eax
        jne eolite_LBB2_363
        mov rdi, qword[ft_seen]
        call ft_pop_at
        jmp eolite_LBB2_367
eolite_LBB2_374:
        lea rbx, [eolite_L_str_20]
eolite_LBB2_375:
        push 1
        pop rax
        mov r14d, dword[dialog]
        mov ecx, r14d
eolite_LBB2_376:
        cmp ecx, 14
        jne eolite_LBB2_383
        test eax, eax
        je eolite_LBB2_379
        xor edi, edi
        xor esi, esi
        xor edx, edx
        call draw_operation
eolite_LBB2_379:
        xor eax, eax
        cmp dword[batch+4160], 0
        setne al
        lea edi, [rax + 4*rax]
        call stop_worker
        test eax, eax
        jne eolite_LBB2_382
        call advance_batch
        mov ecx, dword[dialog]
        cmp ecx, 14
        je eolite_LBB2_376
        mov rbx, qword[batch+24]
        jmp eolite_LBB2_376
eolite_LBB2_382:
        push 1
        pop rdi
        call close_stream
eolite_LBB2_383:
        cmp r14d, 14
        sete al
        cmp dword[deleting], 0
        setne cl
        test cl, al
        jne eolite_LBB2_385
        cmp qword[worker_name], 0
        je eolite_LBB2_387
eolite_LBB2_385:
        call ft_revision
        cmp rax, qword[ft_seen]
        jne eolite_LBB2_387
        mov rdi, rax
        call ft_pop_at
eolite_LBB2_387:
        and qword[worker_name], 0
        and dword[private_op], 0
        test rbx, rbx
        je eolite_LBB2_392
        test byte[conflict_cancelled], 1
        jne eolite_LBB2_392
        mov edx, dword[client_width]
        mov ecx, dword[client_height]
        xor edi, edi
        xor esi, esi
        mov r8d, 2505548
        call kfm_box
        lea rcx, [eolite_L_str_13]
        push 16
        pop r14
        push 32
        pop rsi
        mov edi, r14d
        mov edx, 11397364
        call kfm_text
        push 74
        pop rsi
        mov edi, r14d
        mov edx, 15330802
        mov rcx, rbx
        call kfm_text
        lea rcx, [eolite_L_str_14]
        mov edi, r14d
        mov esi, 130
        mov edx, 11320525
        call kfm_text
        mov edi, dword[client_width]
        mov esi, dword[client_height]
        call present
        push 15
        pop rdi
        push 17
        pop rsi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle eolite_LBB2_392
        and eax, 1
        je eolite_LBB2_392
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp text_key_event
eolite_LBB2_392:
        add rsp, 120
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
open_argument:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        call build_devices
        mov r14b, byte[rbx]
        cmp r14b, 45
        jne eolite_LBB5_1
        cmp byte[rbx + 1], 112
        jne eolite_LBB5_3
        xor r12d, r12d
        cmp byte[rbx + 2], 32
        sete r12b
        lea rax, [r12 + 2*r12]
        mov r14b, byte[rbx + rax]
        add rbx, rax
        jmp eolite_LBB5_11
eolite_LBB5_1:
        xor r12d, r12d
eolite_LBB5_11:
        test r14b, r14b
        jne eolite_LBB5_4
        lea rdi, [default_path]
        call stat_path
        cmp eax, 1
        jne eolite_LBB5_15
        lea rdi, [default_path]
        jmp eolite_LBB5_14
eolite_LBB5_3:
        mov r14b, 45
        xor r12d, r12d
eolite_LBB5_4:
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        cmp eax, 4096
        jne eolite_LBB5_5
eolite_LBB5_9:
        lea rax, [eolite_L_str_121]
eolite_LBB5_38:
        mov qword[status], rax
eolite_LBB5_39:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB5_5:
        mov r15d, eax
        cmp r14b, 47
        jne eolite_LBB5_6
eolite_LBB5_17:
        mov rdi, rbx
        call stat_path
        test eax, eax
        js eolite_LBB5_18
        sete al
        or al, r12b
        je eolite_LBB5_20
        lea r14, [open_argument.path]
        mov rdi, r14
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        mov ecx, r15d
        xor eax, eax
        test r15d, r15d
        setne al
eolite_LBB5_22:
        cmp rcx, 2
        jb eolite_LBB5_26
        cmp byte[rcx + r14 - 1], 47
        jne eolite_LBB5_25
        mov byte[rcx + r14 - 1], 0
        dec rcx
        jmp eolite_LBB5_22
eolite_LBB5_6:
        cmp r15d, 3
        jb eolite_LBB5_9
        cmp byte[rbx + 1], 58
        jne eolite_LBB5_9
        cmp byte[rbx + 2], 47
        jne eolite_LBB5_9
        jmp eolite_LBB5_17
eolite_LBB5_15:
        cmp dword[device_count], 0
        je eolite_LBB5_39
        lea rdi, [devices_path]
        jmp eolite_LBB5_14
eolite_LBB5_18:
        lea rax, [eolite_L_str_122]
        jmp eolite_LBB5_38
eolite_LBB5_20:
        mov rdi, rbx
eolite_LBB5_14:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp eolite_open
eolite_LBB5_25:
        mov eax, ecx
eolite_LBB5_26:
        mov eax, eax
        inc rax
        push -1
        pop rcx
eolite_LBB5_27:
        cmp rax, 1
        je eolite_LBB5_30
        lea rdx, [rax - 1]
        inc ecx
        cmp byte[rax + r14 - 2], 47
        mov rax, rdx
        jne eolite_LBB5_27
        test ecx, ecx
        je eolite_LBB5_30
        mov r15d, edx
        lea rdx, [r14 + r15]
        lea rbx, [dest_path]
        mov rdi, rbx
        mov esi, 4096
        call copy_text
        mov byte[r15 + r14], 0
        mov rdi, r14
        call eolite_open
        mov rax, qword[panes]
        mov r13d, dword[rax + 4096]
        mov qword[rbp - 48], rax
        lea r14, [rax + 4160]
        xor r15d, r15d
eolite_LBB5_32:
        cmp r13, r15
        je eolite_LBB5_37
        mov rdi, qword[r14]
        mov rsi, rbx
        call compare_text
        test eax, eax
        je eolite_LBB5_34
        inc r15
        add r14, 24
        jmp eolite_LBB5_32
eolite_LBB5_30:
        lea rax, [eolite_L_str_123]
        jmp eolite_LBB5_38
eolite_LBB5_37:
        lea rax, [eolite_L_str_124]
        jmp eolite_LBB5_38
eolite_LBB5_34:
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        call move_selection
        test r12b, r12b
        je eolite_LBB5_39
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp show_file_info
ft_number:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        push 10
        pop r14
        cmp esi, 10
        jb eolite_LBB6_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call ft_number
        mov rdi, rax
eolite_LBB6_2:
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
ft_length:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
eolite_LBB7_1:
        cmp rcx, rax
        je eolite_LBB7_4
        cmp byte[rdi + rax], 0
        je eolite_LBB7_5
        inc rax
        jmp eolite_LBB7_1
eolite_LBB7_4:
        mov eax, ecx
eolite_LBB7_5:
        pop rbp
        ret
draw_operation:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        mov r13, rdx
        mov r15d, esi
        mov r14, rdi
        cmp dword[batch+12], 0
        je eolite_LBB8_1
        test r14, r14
        je eolite_LBB8_4
        lea rbx, [eolite_L_str_32]
        jmp eolite_LBB8_7
eolite_LBB8_1:
        lea rbx, [eolite_L_str_31]
        jmp eolite_LBB8_7
eolite_LBB8_4:
        mov eax, dword[batch]
        cmp eax, 7
        jne eolite_LBB8_6
        lea rbx, [eolite_L_str_33]
        jmp eolite_LBB8_7
eolite_LBB8_6:
        cmp eax, 6
        lea rax, [eolite_L_str_34]
        lea rbx, [eolite_L_str_35]
        cmove rbx, rax
eolite_LBB8_7:
        mov edx, dword[client_width]
        mov ecx, dword[client_height]
        xor edi, edi
        xor esi, esi
        mov r8d, 2505548
        call kfm_box
        lea rdi, [rbp - 320]
        mov rsi, rbx
        call ft_append
        lea rsi, [eolite_L_str_36]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+8]
        inc esi
        mov rdi, rax
        call ft_number
        lea rsi, [eolite_L_str_37]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+4]
        mov rdi, rax
        call ft_number
        mov ebx, dword[skipped]
        test ebx, ebx
        je eolite_LBB8_9
        lea rsi, [eolite_L_str_38]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        lea rsi, [eolite_L_str_39]
        mov rdi, rax
        call ft_append
eolite_LBB8_9:
        push 18
        pop rdi
        push 14
        pop rsi
        lea rcx, [rbp - 320]
        mov edx, 11397364
        call kfm_text
        cmp dword[batch+12], 0
        je eolite_LBB8_10
        mov r12, r14
        test r14, r14
        jne eolite_LBB8_13
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        lea r12, [rcx + rax]
        add r12, 16
        jmp eolite_LBB8_13
eolite_LBB8_10:
        lea r12, [eolite_L_str_40]
eolite_LBB8_13:
        lea rbx, [rbp - 320]
        push 64
        pop rcx
        mov rdi, rbx
        mov esi, 257
        mov rdx, r12
        xor r8d, r8d
        call path_show_format
        push 18
        pop rdi
        push 40
        pop rsi
        mov edx, 15330802
        mov rcx, rbx
        call kfm_text
        test r14, r14
        je eolite_LBB8_15
        mov rdi, rbx
        mov esi, r15d
        call ft_number
        lea rsi, [eolite_L_str_41]
        mov rdi, rax
        call ft_append
        push 18
        pop rdi
        push 61
        pop rsi
        mov edx, 11320525
eolite_LBB8_19:
        mov rcx, rbx
        call kfm_text
eolite_LBB8_20:
        cmp dword[batch], 7
        mov eax, 15825509
        mov r15d, 65280
        cmove r15d, eax
        push 18
        pop rdi
        push 84
        pop rsi
        push 17
        pop rcx
        mov edx, 514
        mov r8d, 11320525
        call kfm_box
        push 19
        pop rdi
        push 85
        pop rsi
        push 15
        pop rcx
        mov edx, 512
        mov r8d, 16777215
        call kfm_box
        mov edi, dword[batch+8]
        mov esi, dword[batch+4]
        call progress_width
        test eax, eax
        je eolite_LBB8_22
        push 19
        pop rdi
        push 85
        pop rsi
        push 15
        pop rcx
        mov edx, eax
        mov r8d, r15d
        call kfm_box
eolite_LBB8_22:
        cmp dword[batch+4160], 0
        je eolite_LBB8_24
        lea r12, [eolite_L_str_43]
        jmp eolite_LBB8_33
eolite_LBB8_15:
        cmp dword[batch+12], 0
        je eolite_LBB8_20
        cmp byte[batch+32], 0
        je eolite_LBB8_20
        lea rdi, [batch+32]
        mov rsi, r12
        call compare_text
        test eax, eax
        je eolite_LBB8_20
        lea rdx, [batch+32]
        push 60
        pop rcx
        mov rdi, rbx
        mov esi, 257
        xor r8d, r8d
        call path_show_format
        lea rcx, [eolite_L_str_42]
        push 18
        pop rdi
        push 61
        pop r15
        mov esi, r15d
        mov edx, 11320525
        call kfm_text
        push 50
        pop rdi
        mov esi, r15d
        mov edx, 15330802
        jmp eolite_LBB8_19
eolite_LBB8_24:
        cmp dword[batch+4156], 0
        mov rbx, qword[batch+4168]
        jne eolite_LBB8_26
        test rbx, rbx
        je eolite_LBB8_34
eolite_LBB8_26:
        mov qword[rbp - 48], r13
        mov rsi, qword[batch+4144]
        lea r12, [rbp - 320]
        mov rdi, r12
        mov qword[rbp - 56], rsi
        call decimal
        push 24
        pop rsi
        mov rdi, r12
        call ft_length
        mov eax, eax
        lea r13, [rax + rbp]
        add r13, -320
        test rbx, rbx
        je eolite_LBB8_32
        test r14, r14
        jne eolite_LBB8_29
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        mov rax, qword[rcx + rax]
        mov qword[rbp - 48], rax
eolite_LBB8_29:
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 48]
        call progress_width
        mov ebx, eax
        push 19
        pop rdi
        push 109
        pop rsi
        push 8
        pop rcx
        mov edx, 512
        mov r8d, 1582386
        call kfm_box
        test ebx, ebx
        je eolite_LBB8_31
        push 19
        pop rdi
        push 109
        pop rsi
        push 8
        pop rcx
        mov edx, ebx
        mov r8d, r15d
        call kfm_box
eolite_LBB8_31:
        lea rsi, [eolite_L_str_37]
        mov rdi, r13
        call ft_append
        mov rbx, rax
        mov rdi, rax
        mov rsi, qword[rbp - 48]
        call decimal
        push 24
        pop rsi
        mov rdi, rbx
        call ft_length
        mov r13d, eax
        add r13, rbx
eolite_LBB8_32:
        cmp dword[batch], 7
        lea rax, [eolite_L_str_44]
        lea rsi, [eolite_L_str_45]
        cmove rsi, rax
        mov rdi, r13
        call ft_append
eolite_LBB8_33:
        push 18
        pop rdi
        push 125
        pop rsi
        mov edx, 11320525
        mov rcx, r12
        call kfm_text
eolite_LBB8_34:
        push 100
        pop rdx
        push 26
        pop rcx
        mov edi, 429
        mov esi, 154
        mov r8d, 3561074
        call kfm_box
        lea rcx, [eolite_L_str_46]
        mov edi, 450
        mov esi, 159
        mov edx, 15330802
        call kfm_text
        mov edi, dword[client_width]
        mov esi, dword[client_height]
        call present
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
stop_worker:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov edx, edi
        push 15
        pop rdi
        push 19
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        mov rax, -9223372036854775792
        test rbx, rax
        setne r14b
        test bl, 1
        je eolite_LBB9_2
        test rbx, rax
        setne r15b
        call text_key_event
        shr rax, 32
        cmp eax, 1
        sete r14b
        or r14b, r15b
eolite_LBB9_2:
        test bl, 2
        je eolite_LBB9_5
        call nav_pointer
        bt rax, 40
        jae eolite_LBB9_5
        movzx ecx, ax
        add ecx, -429
        cmp ecx, 100
        setb cl
        add eax, -10092544
        cmp eax, 1703936
        setb al
        and al, cl
        or r14b, al
eolite_LBB9_5:
        movzx eax, r14b
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
close_stream:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp dword[batch+4156], 0
        je eolite_LBB10_2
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
eolite_LBB10_2:
        mov rsi, qword[batch+4168]
        test rsi, rsi
        je eolite_LBB10_6
        test ebx, ebx
        je eolite_LBB10_5
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, qword[batch+4168]
eolite_LBB10_5:
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[batch+4168], 0
        and qword[batch+4144], 0
eolite_LBB10_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
advance_batch:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        cmp dword[batch+4128], 0
        je eolite_LBB11_7
        call ft_revision
        cmp rax, qword[ft_seen]
        jne eolite_LBB11_14
        mov rax, qword[batch+4176]
        cmp rax, qword[media_generation]
        jne eolite_LBB11_15
        cmp qword[batch+4168], 0
        jne eolite_LBB11_43
        cmp dword[batch+4156], 0
        jne eolite_LBB11_43
        mov r15d, dword[batch+4136]
        mov dword[batch+4140], r15d
        mov r12, qword[panes]
        test r12, r12
        jne eolite_LBB11_19
        mov r12, qword[worker_path]
        jmp eolite_LBB11_20
eolite_LBB11_7:
        mov rax, qword[batch+16]
        mov ecx, dword[batch+8]
        mov r14d, dword[rax + 4*rcx]
        lea rdi, [rbp - 88]
        mov esi, r14d
        call batch_entry
        xor ebx, ebx
        cmp qword[batch+4168], 0
        jne eolite_LBB11_49
        cmp dword[batch+4156], 0
        jne eolite_LBB11_49
        mov r15, qword[panes]
        mov eax, dword[active]
        imul r12, rax, 790576
        lea rdi, [r15 + r12]
        imul r14, r14, 24
        lea rbx, [r14 + rdi]
        add rbx, 4144
        mov rsi, rbx
        call item_path
        test eax, eax
        je eolite_LBB11_17
        mov rdi, rbx
        call source_matches
        test eax, eax
        je eolite_LBB11_18
        lea rax, [r15 + r12]
        add rax, 4144
        mov ecx, dword[batch]
        cmp ecx, 5
        jne eolite_LBB11_24
eolite_LBB11_12:
        cmp byte[batch+32], 0
        je eolite_LBB11_45
        lea rdx, [batch+32]
        jmp eolite_LBB11_46
eolite_LBB11_14:
        lea rbx, [eolite_L_str_47]
        jmp eolite_LBB11_16
eolite_LBB11_15:
        lea rbx, [eolite_L_str_23]
eolite_LBB11_16:
        xor r14d, r14d
        xor r12d, r12d
        xor r13d, r13d
        jmp eolite_LBB11_50
eolite_LBB11_17:
        lea rbx, [eolite_L_str_78]
        jmp eolite_LBB11_49
eolite_LBB11_18:
        lea rbx, [eolite_L_str_79]
        jmp eolite_LBB11_49
eolite_LBB11_19:
        mov eax, dword[active]
        imul rax, rax, 790576
        add r12, rax
eolite_LBB11_20:
        mov ebx, dword[ft_used]
        mov esi, ebx
        lea r14, [eolite_L_str_25]
        sub esi, r15d
        jb eolite_LBB11_39
        cmp esi, 17
        jb eolite_LBB11_39
        mov r14, qword[transfer]
        lea rdi, [r14 + r15]
        add rdi, 16
        add esi, -16
        mov qword[rbp - 48], rdi
        call ft_name
        mov r13d, eax
        lea eax, [r13 - 4096]
        cmp eax, -4095
        jae eolite_LBB11_27
        lea r14, [eolite_L_str_54]
        jmp eolite_LBB11_39
eolite_LBB11_24:
        test byte[rax + r14 + 13], 1
        jne eolite_LBB11_44
        cmp ecx, 7
        jne eolite_LBB11_12
        xor ebx, ebx
        jmp eolite_LBB11_49
eolite_LBB11_27:
        mov qword[rbp - 64], r14
        mov eax, r13d
        and eax, 4088
        add eax, r15d
        add eax, 24
        lea r14, [eolite_L_str_55]
        cmp eax, ebx
        ja eolite_LBB11_39
        mov dword[rbp - 52], eax
        mov rax, qword[rbp - 64]
        lea rsi, [rax + 24]
        lea rdi, [ft_source]
        mov rbx, qword[rbp - 48]
        mov rdx, rbx
        mov ecx, r13d
        call ft_join
        test eax, eax
        je eolite_LBB11_39
        mov rdi, qword[worker_name]
        mov rax, rbx
        mov rbx, rdi
        test rdi, rdi
        cmove rbx, rax
        je eolite_LBB11_31
        mov esi, 4096
        call ft_length
        mov r13d, eax
eolite_LBB11_31:
        lea rdi, [ft_target]
        mov rsi, r12
        mov rdx, rbx
        mov ecx, r13d
        call ft_join
        test eax, eax
        je eolite_LBB11_39
        lea r12, [ft_source]
        lea rsi, [rbp - 160]
        mov rdi, r12
        call ft_stat
        lea r14, [eolite_L_str_56]
        test rax, rax
        jne eolite_LBB11_39
        mov rdx, qword[rbp - 64]
        add rdx, r15
        mov rax, qword[rbp - 160]
        cmp rax, qword[rdx]
        jne eolite_LBB11_39
        mov rcx, qword[rbp - 152]
        mov ebx, dword[rdx + 12]
        cmp rcx, rbx
        jne eolite_LBB11_39
        mov eax, dword[rdx + 8]
        cmp eax, dword[rbp - 144]
        jne eolite_LBB11_39
        mov r15, rdx
        mov rax, qword[transfer]
        test cl, 1
        je eolite_LBB11_214
        cmp dword[rax + 4], 3
        jne eolite_LBB11_214
        lea r14, [eolite_L_str_57]
eolite_LBB11_39:
        mov rbx, r14
        test r14, r14
        jne eolite_LBB11_42
        cmp dword[batch+12], 0
        je eolite_LBB11_42
        lea rdi, [source_path]
        lea rsi, [ft_source]
        call ft_append
        lea rdi, [dest_path]
        lea rsi, [ft_target]
        call ft_append
        jmp eolite_LBB11_43
eolite_LBB11_42:
        test rbx, rbx
        jne eolite_LBB11_16
eolite_LBB11_43:
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        mov r13, qword[rcx + rax]
        mov r12d, dword[rcx + rax + 8]
        mov r14d, dword[rcx + rax + 12]
        xor ebx, ebx
        jmp eolite_LBB11_50
eolite_LBB11_44:
        lea rbx, [eolite_L_str_80]
        jmp eolite_LBB11_49
eolite_LBB11_45:
        mov rdx, qword[rax + r14 + 16]
eolite_LBB11_46:
        lea rdi, [dest_path]
        lea rsi, [target_directory]
        call child_path
        test eax, eax
        je eolite_LBB11_48
        lea rdi, [dest_path]
        lea rsi, [rbp - 160]
        call ft_stat
        xor ecx, ecx
        cmp rax, -3
        lea rdx, [eolite_L_str_58]
        cmovne rcx, rdx
        test rax, rax
        lea rbx, [eolite_L_str_51]
        cmovne rbx, rcx
        jmp eolite_LBB11_49
eolite_LBB11_48:
        lea rbx, [eolite_L_str_63]
eolite_LBB11_49:
        mov r13, qword[rbp - 88]
        mov r12d, dword[rbp - 80]
        mov r14d, dword[rbp - 76]
eolite_LBB11_50:
        test rbx, rbx
        sete dl
        mov eax, dword[batch+12]
        test eax, eax
        setne cl
        and cl, dl
        push 26
        pop rsi
        cmp cl, 1
        jne eolite_LBB11_66
        cmp dword[batch+4128], 0
        je eolite_LBB11_66
        mov edx, dword[resolution]
        test edx, edx
        je eolite_LBB11_66
        cmp edx, 1
        je eolite_LBB11_183
        cmp edx, 3
        jne eolite_LBB11_74
        lea r13, [source_path]
        push 12
        pop rbx
        mov esi, 844123478
        mov rdi, rbx
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        lea r15, [dest_path]
        mov esi, 844123478
        mov rdi, rbx
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rbx, [eolite_L_str_81]
        cmp r12, 53
        ja eolite_LBB11_210
        test rax, rax
        js eolite_LBB11_210
        cmp rax, 53
        jg eolite_LBB11_210
        cmp r12, rax
        jne eolite_LBB11_118
        lea rdi, [source_path]
        lea r15, [separate_folders.src]
        mov rsi, r12
        mov rdx, r15
        call directory_key
        test eax, eax
        je eolite_LBB11_210
        lea rdi, [dest_path]
        lea r13, [separate_folders.dst]
        mov rsi, r12
        mov rdx, r13
        call directory_key
        test eax, eax
        je eolite_LBB11_210
        xor ecx, ecx
eolite_LBB11_62:
        mov ecx, ecx
        movzx eax, byte[rcx + r15]
        test eax, eax
        je eolite_LBB11_116
        lea edx, [rax - 65]
        lea esi, [rax + 32]
        cmp edx, 26
        cmovae esi, eax
        movzx edx, byte[rcx + r13]
        lea edi, [rdx - 65]
        lea r8d, [rdx + 32]
        cmp edi, 26
        cmovae r8d, edx
        inc ecx
        cmp esi, r8d
        je eolite_LBB11_62
        cmp eax, 47
        lea r13, [source_path]
        lea r15, [dest_path]
        jne eolite_LBB11_118
        test dl, dl
        je eolite_LBB11_210
        jmp eolite_LBB11_118
eolite_LBB11_66:
        mov r15d, r14d
        and r15d, 16
        test cl, cl
        je eolite_LBB11_82
        test r15d, r15d
        je eolite_LBB11_82
        mov qword[rbp - 48], rbx
        mov eax, dword[batch+4156]
        mov ebx, dword[batch]
        test eax, eax
        jne eolite_LBB11_72
        cmp ebx, 6
        jne eolite_LBB11_72
        call cross_volume
        test eax, eax
        je eolite_LBB11_81
        mov ebx, dword[batch]
        mov eax, dword[batch+4156]
        push 26
        pop rsi
eolite_LBB11_72:
        xor edi, edi
        cmp ebx, 6
        setne dil
        add edi, 29
        cmp ebx, 5
        cmove edi, esi
        xor r14d, r14d
        cmp edi, 30
        lea rcx, [dest_path]
        cmovne r14, rcx
        mov rcx, qword[batch+4176]
        test eax, eax
        je eolite_LBB11_75
        push 27
        pop rdi
        xor esi, esi
        xor edx, edx
        jmp eolite_LBB11_76
eolite_LBB11_74:
        call replace_file
        mov rbx, rax
        jmp eolite_LBB11_111
eolite_LBB11_75:
        lea rsi, [source_path]
        mov rdx, r14
eolite_LBB11_76:
        call kfm_mutate
        mov ecx, dword[batch+4156]
        test ecx, ecx
        jne eolite_LBB11_79
        cmp rax, -16
        jne eolite_LBB11_79
        xor eax, eax
        cmp dword[batch+4160], 0
        sete al
        mov dword[batch+4160], 1
        jmp eolite_LBB11_213
eolite_LBB11_79:
        test rax, rax
        jle eolite_LBB11_92
        dec rax
        cmp dword[batch+4160], 0
        mov qword[batch+4156], 1
        mov qword[batch+4144], rax
        jne eolite_LBB11_212
        jmp eolite_LBB11_189
eolite_LBB11_81:
        mov eax, dword[batch+12]
        mov rbx, qword[rbp - 48]
eolite_LBB11_82:
        test rbx, rbx
        jne eolite_LBB11_106
        test eax, eax
        je eolite_LBB11_106
        test r15d, r15d
        jne eolite_LBB11_106
        cmp r13, 16385
        jb eolite_LBB11_106
        cmp qword[batch+4168], 0
        jne eolite_LBB11_90
        mov eax, dword[batch]
        cmp eax, 5
        je eolite_LBB11_90
        cmp eax, 6
        jne eolite_LBB11_100
        call cross_volume
        test eax, eax
        je eolite_LBB11_105
eolite_LBB11_90:
        mov rdi, r13
        mov esi, r12d
        mov edx, r14d
        call copy_block
        mov rbx, rax
        test rax, rax
        jne eolite_LBB11_111
        cmp qword[batch+4168], 0
        jne eolite_LBB11_189
        jmp eolite_LBB11_111
eolite_LBB11_92:
        test ecx, ecx
        jne eolite_LBB11_95
        cmp rax, -6
        jne eolite_LBB11_95
        cmp ebx, 6
        push 3
        pop rax
        push 10
        pop rcx
        cmove ecx, eax
        cmp ebx, 5
        push 4
        pop rdi
        cmovne edi, ecx
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        mov rdx, r14
        call kfm_mutate
eolite_LBB11_95:
        lea rcx, [rax + 15]
        cmp rcx, 1
        ja eolite_LBB11_101
        cmp rax, -14
        mov dword[batch+4152], 1
        lea rcx, [eolite_L_str_48]
        lea rbx, [eolite_L_str_49]
        cmove rbx, rcx
eolite_LBB11_97:
        and dword[batch+4160], 0
        test rax, rax
        je eolite_LBB11_99
        cmp dword[batch+4152], 0
        je eolite_LBB11_111
eolite_LBB11_99:
        and dword[batch+4156], 0
        and qword[batch+4144], 0
        jmp eolite_LBB11_111
eolite_LBB11_100:
        push 1
        pop rax
        jmp eolite_LBB11_106
eolite_LBB11_101:
        cmp rax, -12
        je eolite_LBB11_198
        test rax, rax
        je eolite_LBB11_197
        cmp rax, -4
        jne eolite_LBB11_199
        lea rbx, [eolite_L_str_51]
        jmp eolite_LBB11_97
eolite_LBB11_105:
        mov eax, dword[batch+12]
eolite_LBB11_106:
        test rbx, rbx
        jne eolite_LBB11_111
        test eax, eax
        je eolite_LBB11_111
        mov eax, dword[batch]
        cmp eax, 5
        je eolite_LBB11_112
        cmp eax, 6
        jne eolite_LBB11_114
        push 3
        jmp eolite_LBB11_113
eolite_LBB11_111:
        test rbx, rbx
        jne eolite_LBB11_210
        jmp eolite_LBB11_184
eolite_LBB11_112:
        push 4
eolite_LBB11_113:
        pop r15
        jmp eolite_LBB11_115
eolite_LBB11_114:
        shr r15d, 1
        or r15d, 2
eolite_LBB11_115:
        xor edx, edx
        cmp eax, 7
        lea rax, [dest_path]
        cmovne rdx, rax
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        mov edi, r15d
        call kfm_mutate
        cmp rax, -4
        lea rcx, [eolite_L_str_51]
        lea rbx, [eolite_L_str_53]
        cmove rbx, rcx
        test rax, rax
        jne eolite_LBB11_210
        jmp eolite_LBB11_184
eolite_LBB11_116:
        movzx eax, byte[rcx + r13]
        test eax, eax
        lea r15, [dest_path]
        je eolite_LBB11_210
        cmp eax, 47
        lea r13, [source_path]
        je eolite_LBB11_210
eolite_LBB11_118:
        and dword[merged_items], 0
        call push_merge
        xor r12d, r12d
        lea rbx, [eolite_L_str_85]
eolite_LBB11_119:
        cmp dword[info+12], 0
        je eolite_LBB11_182
        xor edi, edi
        xor esi, esi
        call merge_poll
        test rax, rax
        jne eolite_LBB11_208
        mov r14d, dword[info+12]
        dec r14d
        lea rax, [merge_stack]
        mov ecx, dword[rax + 8*r14]
        shl r14, 4
        lea rax, [info]
        mov edx, dword[r14 + rax + 24]
        mov eax, dword[r14 + rax + 36]
        mov byte[rdx + r13], r12b
        mov byte[rcx + r15], r12b
        test eax, eax
        jne eolite_LBB11_124
        push 4
        pop rdi
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js eolite_LBB11_209
        lea rcx, [info]
        add rcx, r14
        add rcx, 36
        inc eax
        mov dword[rcx], eax
        mov edx, dword[rcx - 8]
        mov dword[rcx - 4], edx
eolite_LBB11_124:
        dec eax
        movsxd rdx, eax
        mov r8d, 1024
        push 13
        pop rdi
        push 105
        pop rsi
        lea rcx, [read_buffer]
        call native_call
        cmp rax, 1024
        je eolite_LBB11_131
        test rax, rax
        lea rax, [info]
        jne eolite_LBB11_195
        cmp dword[r14 + rax + 32], 0
        jne eolite_LBB11_196
        lea rdi, [r14 + rax]
        add rdi, 24
        call close_info_frame
        mov eax, dword[info+12]
        lea ecx, [rax - 1]
        mov dword[info+12], ecx
        cmp dword[batch], 6
        jne eolite_LBB11_119
        mov edx, ecx
        lea rsi, [merge_stack]
        cmp dword[rsi + 8*rdx + 4], 0
        je eolite_LBB11_144
        test ecx, ecx
        je eolite_LBB11_119
        add eax, -2
        lea rcx, [merge_stack]
        mov dword[rcx + 8*rax + 4], 1
        jmp eolite_LBB11_119
eolite_LBB11_131:
        lea rcx, [info]
        mov eax, dword[r14 + rcx + 32]
        test eax, eax
        je eolite_LBB11_133
        add rcx, r14
        add rcx, 32
        dec eax
        mov dword[rcx], eax
        jmp eolite_LBB11_119
eolite_LBB11_133:
        inc dword[r14 + rcx + 28]
        lea rdi, [read_buffer]
        lea rsi, [rbp - 176]
        call entry_name
        test rax, rax
        je eolite_LBB11_200
        mov r15, rax
        mov rdi, rax
        mov esi, 4096
        call ft_name
        test eax, eax
        je eolite_LBB11_200
        lea rdi, [ft_source]
        mov rsi, r13
        mov rdx, r15
        call child_path
        test eax, eax
        je eolite_LBB11_201
        lea rdi, [ft_target]
        lea rsi, [dest_path]
        mov rdx, r15
        call child_path
        test eax, eax
        je eolite_LBB11_201
        mov r12, qword[read_buffer+8]
        mov qword[rbp - 88], r12
        mov r13d, dword[read_buffer+28]
        mov dword[rbp - 80], r13d
        mov r15d, dword[read_buffer]
        mov dword[rbp - 76], r15d
        lea rdi, [ft_source]
        lea rsi, [rbp - 160]
        call ft_stat
        test rax, rax
        jne eolite_LBB11_202
        cmp qword[rbp - 152], r15
        jne eolite_LBB11_202
        cmp qword[rbp - 160], r12
        jne eolite_LBB11_202
        cmp r13d, dword[rbp - 144]
        jne eolite_LBB11_202
        test r15b, 1
        je eolite_LBB11_147
        cmp dword[batch], 6
        jne eolite_LBB11_147
eolite_LBB11_143:
        mov eax, dword[info+12]
        dec eax
        lea rcx, [merge_stack]
        mov dword[rcx + 8*rax + 4], 1
        lea r13, [source_path]
        lea r15, [dest_path]
        xor r12d, r12d
        jmp eolite_LBB11_119
eolite_LBB11_144:
        mov rcx, qword[batch+4176]
        push 15
        pop rdi
        mov rsi, r13
        xor edx, edx
        call kfm_mutate
        test rax, rax
        jne eolite_LBB11_204
        mov eax, dword[info+12]
        test eax, eax
        je eolite_LBB11_178
        dec eax
        shl rax, 4
        lea rcx, [info]
        dec dword[rax + rcx + 28]
        jmp eolite_LBB11_178
eolite_LBB11_147:
        lea rdi, [source_path]
        mov esi, 4096
        lea rdx, [ft_source]
        call copy_text
        lea rdi, [dest_path]
        mov esi, 4096
        lea rdx, [ft_target]
        call copy_text
        lea rdi, [dest_path]
        lea rsi, [rbp - 160]
        call ft_stat
        cmp rax, -3
        je eolite_LBB11_154
        test rax, rax
        jne eolite_LBB11_205
        lea rdi, [rbp - 88]
        lea rsi, [rbp - 160]
        call worker_conflict
        test rax, rax
        jne eolite_LBB11_208
        mov eax, dword[resolution]
        cmp eax, 3
        je eolite_LBB11_179
        cmp eax, 1
        je eolite_LBB11_143
        call replace_file
eolite_LBB11_153:
        test rax, rax
        lea r13, [source_path]
        lea r15, [dest_path]
        mov r12d, 0
        lea rcx, [info]
        je eolite_LBB11_176
        jmp eolite_LBB11_208
eolite_LBB11_154:
        mov ecx, dword[batch]
        test r15b, 16
        push 26
        pop rax
        mov dword[rbp - 48], ecx
        jne eolite_LBB11_161
        cmp r12, 16385
        jb eolite_LBB11_175
        cmp ecx, 6
        jne eolite_LBB11_158
        call cross_volume
        mov ecx, dword[rbp - 48]
        test eax, eax
        je eolite_LBB11_175
eolite_LBB11_158:
        mov rdi, r12
        mov esi, r13d
        mov edx, r15d
        call copy_block
        test rax, rax
        jne eolite_LBB11_153
        cmp qword[batch+4168], 0
        je eolite_LBB11_153
        xor edi, edi
        mov rsi, r12
        call merge_poll
        test rax, rax
        je eolite_LBB11_158
        jmp eolite_LBB11_208
eolite_LBB11_161:
        mov r15d, eax
        cmp ecx, 6
        jne eolite_LBB11_163
        call cross_volume
        mov ecx, dword[rbp - 48]
        push 29
        pop r15
        test eax, eax
        je eolite_LBB11_175
eolite_LBB11_163:
        lea rsi, [source_path]
eolite_LBB11_164:
        cmp dword[batch+4156], 0
        mov rcx, qword[batch+4176]
        je eolite_LBB11_166
        push 27
        pop rdi
        xor esi, esi
        xor edx, edx
        jmp eolite_LBB11_167
eolite_LBB11_166:
        mov edi, r15d
        lea rdx, [dest_path]
eolite_LBB11_167:
        call kfm_mutate
        cmp rax, -6
        mov ecx, dword[rbp - 48]
        jne eolite_LBB11_169
        cmp dword[batch+4156], 0
        je eolite_LBB11_175
eolite_LBB11_169:
        test rax, rax
        je eolite_LBB11_181
        jns eolite_LBB11_172
        cmp rax, -16
        jne eolite_LBB11_203
eolite_LBB11_172:
        test rax, rax
        jle eolite_LBB11_174
        mov dword[batch+4156], 1
        lea rcx, [rax - 1]
        mov qword[batch+4144], rcx
eolite_LBB11_174:
        xor ecx, ecx
        cmp rax, -16
        sete cl
        lea edi, [rcx + 4*rcx]
        xor esi, esi
        call merge_poll
        test rax, rax
        lea rsi, [source_path]
        je eolite_LBB11_164
        jmp eolite_LBB11_208
eolite_LBB11_175:
        xor edi, edi
        cmp ecx, 6
        setne dil
        add edi, 3
        mov rcx, qword[batch+4176]
        lea r13, [source_path]
        mov rsi, r13
        lea r15, [dest_path]
        mov rdx, r15
        call kfm_mutate
        test rax, rax
        mov r12d, 0
        lea rcx, [info]
        jne eolite_LBB11_206
eolite_LBB11_176:
        cmp dword[batch], 6
        jne eolite_LBB11_178
        lea rax, [r14 + rcx]
        add rax, 28
        dec dword[rax]
eolite_LBB11_178:
        inc dword[merged_items]
        jmp eolite_LBB11_119
eolite_LBB11_179:
        cmp dword[info+12], 2047
        lea r13, [source_path]
        lea r15, [dest_path]
        mov r12d, 0
        ja eolite_LBB11_207
        call push_merge
        jmp eolite_LBB11_119
eolite_LBB11_181:
        and dword[batch+4156], 0
        and qword[batch+4144], 0
        lea r13, [source_path]
        lea r15, [dest_path]
        xor r12d, r12d
        lea rcx, [info]
        jmp eolite_LBB11_176
eolite_LBB11_182:
        cmp dword[merged_items], 0
        jne eolite_LBB11_184
eolite_LBB11_183:
        inc dword[skipped]
eolite_LBB11_184:
        mov eax, dword[batch+4128]
        test eax, eax
        je eolite_LBB11_186
        mov ecx, dword[batch+4140]
        mov dword[batch+4136], ecx
eolite_LBB11_186:
        mov ecx, dword[batch+8]
        inc ecx
        mov dword[batch+8], ecx
        cmp ecx, dword[batch+4]
        jne eolite_LBB11_189
        cmp dword[batch+4132], 0
        je eolite_LBB11_190
        mov dword[dialog], 9
        jmp eolite_LBB11_212
eolite_LBB11_189:
        call repaint_due
        jmp eolite_LBB11_213
eolite_LBB11_190:
        cmp dword[batch+12], 0
        je eolite_LBB11_192
        xor edi, edi
        jmp eolite_LBB11_211
eolite_LBB11_192:
        test eax, eax
        je eolite_LBB11_194
        mov rax, qword[transfer]
        mov eax, dword[rax + 20]
        mov dword[batch+4136], eax
eolite_LBB11_194:
        mov rax, 4294967296
        mov qword[batch+8], rax
        call clock_ticks
        mov qword[batch+4184], rax
        jmp eolite_LBB11_212
eolite_LBB11_195:
        lea rbx, [eolite_L_str_88]
        jmp eolite_LBB11_209
eolite_LBB11_196:
        lea rbx, [eolite_L_str_86]
        jmp eolite_LBB11_209
eolite_LBB11_197:
        xor ebx, ebx
        jmp eolite_LBB11_97
eolite_LBB11_198:
        lea rbx, [eolite_L_str_50]
        jmp eolite_LBB11_97
eolite_LBB11_199:
        lea rbx, [eolite_L_str_52]
        jmp eolite_LBB11_97
eolite_LBB11_200:
        lea rbx, [eolite_L_str_89]
        jmp eolite_LBB11_209
eolite_LBB11_201:
        lea rbx, [eolite_L_str_90]
        jmp eolite_LBB11_209
eolite_LBB11_202:
        lea rax, [eolite_L_str_91]
        jmp eolite_LBB11_208
eolite_LBB11_203:
        lea rax, [eolite_L_str_93]
        jmp eolite_LBB11_208
eolite_LBB11_204:
        lea rbx, [eolite_L_str_87]
        jmp eolite_LBB11_209
eolite_LBB11_205:
        lea rax, [eolite_L_str_58]
        jmp eolite_LBB11_208
eolite_LBB11_206:
        lea rax, [eolite_L_str_94]
        jmp eolite_LBB11_208
eolite_LBB11_207:
        lea rax, [eolite_L_str_92]
eolite_LBB11_208:
        mov rbx, rax
eolite_LBB11_209:
        call stop_info
eolite_LBB11_210:
        mov rdi, rbx
eolite_LBB11_211:
        call end_batch
eolite_LBB11_212:
        push 1
        pop rax
eolite_LBB11_213:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB11_214:
        and dword[resolution], 0
        cmp dword[deleting], 0
        je eolite_LBB11_220
        mov ecx, dword[batch+4140]
        cmp ecx, dword[rax + 20]
        jne eolite_LBB11_218
        mov rdi, qword[delete_anchor]
        lea rsi, [ft_source]
        call compare_text
        test eax, eax
        je eolite_LBB11_218
        lea r14, [eolite_L_str_59]
        jmp eolite_LBB11_39
eolite_LBB11_218:
        test bl, 1
        jne eolite_LBB11_225
eolite_LBB11_219:
        mov eax, dword[rbp - 52]
        mov dword[batch+4140], eax
        jmp eolite_LBB11_231
eolite_LBB11_220:
        lea rbx, [rbp - 88]
        mov qword[rbx], r12
        lea r14, [rbp - 176]
        lea rax, [ft_target]
        mov qword[r14], rax
        mov rdi, rbx
        mov rsi, r14
        call normalize_pair
        mov r12, qword[rbx]
        mov rbx, qword[r14]
        mov rdi, r12
        mov rsi, rbx
        call compare_text
        test eax, eax
        je eolite_LBB11_226
eolite_LBB11_221:
        test byte[r15 + 12], 16
        je eolite_LBB11_230
        xor eax, eax
eolite_LBB11_223:
        mov eax, eax
        movzx ecx, byte[r12 + rax]
        test ecx, ecx
        je eolite_LBB11_228
        lea edx, [rcx - 65]
        lea esi, [rcx + 32]
        cmp edx, 26
        cmovae esi, ecx
        movzx ecx, byte[rbx + rax]
        lea edx, [rcx - 65]
        lea edi, [rcx + 32]
        cmp edx, 26
        cmovae edi, ecx
        inc eax
        cmp esi, edi
        je eolite_LBB11_223
        jmp eolite_LBB11_230
eolite_LBB11_225:
        lea r14, [eolite_L_str_60]
        jmp eolite_LBB11_39
eolite_LBB11_226:
        cmp qword[worker_name], 0
        je eolite_LBB11_237
        lea r14, [eolite_L_str_61]
        jmp eolite_LBB11_39
eolite_LBB11_228:
        cmp byte[rbx + rax], 47
        jne eolite_LBB11_230
        lea r14, [eolite_L_str_65]
        jmp eolite_LBB11_39
eolite_LBB11_230:
        cmp dword[deleting], 0
        je eolite_LBB11_234
eolite_LBB11_231:
        mov eax, dword[batch+8]
        inc eax
        cmp eax, dword[batch+4]
        jne eolite_LBB11_233
        mov eax, dword[batch+4140]
        xor r14d, r14d
        cmp eax, dword[ft_used]
        lea rax, [eolite_L_str_25]
        cmovne r14, rax
        jmp eolite_LBB11_39
eolite_LBB11_233:
        xor r14d, r14d
        jmp eolite_LBB11_39
eolite_LBB11_234:
        lea rdi, [ft_target]
        lea rsi, [rbp - 160]
        call ft_stat
        cmp rax, -3
        je eolite_LBB11_219
        test rax, rax
        jne eolite_LBB11_240
        lea rsi, [rbp - 160]
        mov rdi, r15
        call worker_conflict
        mov r14, rax
        test rax, rax
        jne eolite_LBB11_39
        jmp eolite_LBB11_219
eolite_LBB11_237:
        mov rax, qword[transfer]
        cmp dword[rax + 4], 4
        jne eolite_LBB11_241
        lea r13, [ft_target]
        mov rdi, r13
        mov esi, 4096
        call ft_length
        mov r14d, eax
        mov rdi, qword[rbp - 48]
        mov esi, 4096
        call ft_length
        lea ecx, [r14 + 4]
        cmp ecx, 4095
        ja eolite_LBB11_242
        mov ecx, r14d
        add r13, rcx
        mov eax, eax
        sub r13, rax
        lea rsi, [eolite_L_str_64]
        mov rdi, r13
        call ft_append
        mov rdi, rax
        mov rsi, qword[rbp - 48]
        call ft_append
        jmp eolite_LBB11_221
eolite_LBB11_240:
        lea r14, [eolite_L_str_58]
        jmp eolite_LBB11_39
eolite_LBB11_241:
        lea r14, [eolite_L_str_62]
        jmp eolite_LBB11_39
eolite_LBB11_242:
        lea r14, [eolite_L_str_63]
        jmp eolite_LBB11_39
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
eolite_LBB12_1:
        cmp r9d, ecx
        je eolite_LBB12_6
        mov rdi, qword[frame]
        mov r10d, esi
        mov r11, rdx
eolite_LBB12_3:
        sub r11, 1
        jb eolite_LBB12_4
        movsxd r10, r10d
        mov dword[rdi + 4*r10], r8d
        inc r10d
        jmp eolite_LBB12_3
eolite_LBB12_4:
        inc r9d
        add esi, eax
        jmp eolite_LBB12_1
eolite_LBB12_6:
        pop rbp
        ret
ft_directory:
        xor eax, eax
        mov ecx, 0
        cmp esi, 3
        jb eolite_LBB13_3
        mov dl, byte[rdi]
        add dl, -48
        mov ecx, 0
        cmp dl, 9
        ja eolite_LBB13_3
        xor ecx, ecx
        cmp byte[rdi + 1], 58
        sete cl
        add ecx, ecx
eolite_LBB13_3:
        cmp ecx, esi
        jae eolite_LBB13_22
        mov edx, ecx
        cmp byte[rdi + rdx], 47
        jne eolite_LBB13_22
        push rbp
        mov rbp, rsp
        push rbx
        mov edx, esi
        push 1
        pop r8
eolite_LBB13_6:
        mov r9d, ecx
        lea r10d, [r9 + 1]
        cmp r10d, esi
        jae eolite_LBB13_7
        mov r11d, r10d
        mov rcx, r11
eolite_LBB13_9:
        cmp rdx, rcx
        je eolite_LBB13_15
        movzx ebx, byte[rdi + rcx]
        cmp ebx, 47
        je eolite_LBB13_16
        cmp ebx, 58
        je eolite_LBB13_21
        cmp ebx, 92
        je eolite_LBB13_21
        cmp bl, 32
        jb eolite_LBB13_21
        inc rcx
        jmp eolite_LBB13_9
eolite_LBB13_15:
        mov ecx, edx
eolite_LBB13_16:
        mov ebx, ecx
        sub ebx, r10d
        je eolite_LBB13_21
        cmp byte[rdi + r11], 46
        jne eolite_LBB13_6
        cmp ebx, 2
        je eolite_LBB13_20
        cmp ebx, 1
        jne eolite_LBB13_6
        jmp eolite_LBB13_21
eolite_LBB13_20:
        add r9d, 2
        cmp byte[rdi + r9], 46
        jne eolite_LBB13_6
        jmp eolite_LBB13_21
eolite_LBB13_7:
        mov eax, r8d
eolite_LBB13_21:
        pop rbx
        pop rbp
eolite_LBB13_22:
        ret
ft_snapshot:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15, rdi
        call ft_allocate
        test eax, eax
        je eolite_LBB14_1
        mov rdi, qword[transfer]
        lea rdx, [ft_seen]
        mov esi, 1048576
        call ft_read
        mov r14, rax
        add rax, -1048577
        lea rbx, [eolite_L_str_22]
        cmp rax, -1048552
        jb eolite_LBB14_20
        mov r12, qword[transfer]
        cmp dword[r12], 826690635
        jne eolite_LBB14_20
        cmp dword[deleting], 0
        mov r13d, dword[r12 + 4]
        je eolite_LBB14_6
        cmp r13d, 4474188
        mov r13d, 4474188
        jne eolite_LBB14_20
        jmp eolite_LBB14_9
eolite_LBB14_1:
        lea rbx, [eolite_L_str_21]
eolite_LBB14_20:
        mov rax, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB14_6:
        lea eax, [r13 - 3]
        cmp eax, 2
        jb eolite_LBB14_9
        mov eax, dword[private_op]
        test eax, eax
        je eolite_LBB14_20
        cmp r13d, eax
        jne eolite_LBB14_20
eolite_LBB14_9:
        mov eax, dword[r12 + 16]
        test eax, eax
        je eolite_LBB14_20
        cmp qword[r12 + 8], r15
        jne eolite_LBB14_11
        mov dword[rbp - 44], eax
        mov dword[ft_used], r14d
        lea esi, [r14 - 24]
        lea rdi, [r12 + 24]
        mov qword[rbp - 56], rdi
        mov dword[rbp - 48], esi
        call ft_length
        lea rbx, [eolite_L_str_24]
        test eax, eax
        je eolite_LBB14_20
        mov r15d, eax
        cmp eax, dword[rbp - 48]
        je eolite_LBB14_20
        cmp r15d, 4095
        ja eolite_LBB14_20
        mov rdi, qword[rbp - 56]
        mov esi, r15d
        call ft_directory
        test eax, eax
        je eolite_LBB14_20
        and r15d, -8
        add r15, 32
        mov eax, dword[r12 + 20]
        cmp r15, rax
        mov esi, dword[rbp - 44]
        jne eolite_LBB14_20
        lea rbx, [eolite_L_str_25]
        sub r14d, eax
        jb eolite_LBB14_20
        push 24
        pop rcx
        mov eax, r14d
        xor edx, edx
        div ecx
        cmp esi, eax
        ja eolite_LBB14_20
        cmp r13d, 3
        lea rax, [eolite_L_str_26]
        lea rsi, [eolite_L_str_27]
        cmove rsi, rax
        lea rdi, [ft_message]
        call ft_append
        mov esi, dword[r12 + 16]
        mov rdi, rax
        call ft_number
        cmp dword[r12 + 16], 1
        lea rcx, [eolite_L_str_28]
        lea rsi, [eolite_L_str_29]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        xor ebx, ebx
        jmp eolite_LBB14_20
eolite_LBB14_11:
        lea rbx, [eolite_L_str_23]
        jmp eolite_LBB14_20
stat_path:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 72
        lea rbx, [rbp - 80]
        mov rsi, rbx
        call ft_stat
        mov edx, dword[rbx + 8]
        shr edx, 4
        and edx, 1
        xor ecx, ecx
        neg rax
        sbb ecx, ecx
        or ecx, edx
        mov eax, ecx
        add rsp, 72
        pop rbx
        pop rbp
        ret
compare_text:
        push rbp
        mov rbp, rsp
        xor eax, eax
eolite_LBB16_1:
        movzx edx, byte[rdi + rax]
        movzx ecx, byte[rsi + rax]
        test edx, edx
        je eolite_LBB16_2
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
        jne eolite_LBB16_3
        inc rax
        jmp eolite_LBB16_1
eolite_LBB16_2:
        lea r8d, [rcx - 65]
        lea r9d, [rcx + 32]
        xor edx, edx
eolite_LBB16_3:
        lea esi, [rdx - 65]
        lea eax, [rdx + 32]
        cmp esi, 26
        cmovae eax, edx
        cmp r8d, 26
        cmovb ecx, r9d
        sub eax, ecx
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
copy_text:
        push rbp
        mov rbp, rsp
        xor eax, eax
eolite_LBB18_1:
        lea ecx, [rax + 1]
        cmp ecx, esi
        jae eolite_LBB18_4
        mov cl, byte[rdx + rax]
        test cl, cl
        je eolite_LBB18_4
        mov byte[rdi + rax], cl
        inc rax
        jmp eolite_LBB18_1
eolite_LBB18_4:
        mov byte[rdi + rax], 0
        pop rbp
        ret
ft_allocate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        cmp qword[transfer], 0
        jne eolite_LBB19_4
        mov edi, 1048576
        call ft_workspace
        test rax, rax
        jle eolite_LBB19_2
        mov qword[transfer], rax
        jmp eolite_LBB19_4
eolite_LBB19_2:
        xor ebx, ebx
eolite_LBB19_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ft_append:
        push rbp
        mov rbp, rsp
        mov rax, rdi
eolite_LBB20_1:
        mov cl, byte[rsi]
        test cl, cl
        je eolite_LBB20_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp eolite_LBB20_1
eolite_LBB20_3:
        mov byte[rax], 0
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
        je eolite_LBB21_12
        cmp eax, r14d
        je eolite_LBB21_12
        cmp byte[rbx], 46
        jne eolite_LBB21_6
        cmp eax, 1
        je eolite_LBB21_12
        cmp eax, 2
        jne eolite_LBB21_6
        cmp byte[rbx + 1], 46
        je eolite_LBB21_12
eolite_LBB21_6:
        mov edx, eax
        xor esi, esi
        mov rdi, 35184372090881
        xor ecx, ecx
eolite_LBB21_7:
        cmp rdx, rsi
        je eolite_LBB21_8
        movzx r8d, byte[rbx + rsi]
        lea r9d, [r8 - 47]
        cmp r9d, 45
        ja eolite_LBB21_11
        bt rdi, r9
        jb eolite_LBB21_12
eolite_LBB21_11:
        inc rsi
        cmp r8b, 31
        ja eolite_LBB21_7
        jmp eolite_LBB21_12
eolite_LBB21_8:
        mov ecx, eax
eolite_LBB21_12:
        mov eax, ecx
        pop rbx
        pop r14
        pop rbp
        ret
path_show_format:
        test rdx, rdx
        je eolite_LBB22_35
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov ebx, r8d
        mov r14, rdx
        mov dword[rbp - 44], ecx
        mov dword[rbp - 48], esi
        mov qword[rbp - 72], rdi
        mov cl, byte[rdx]
        xor r13d, r13d
        xor r15d, r15d
eolite_LBB22_2:
        mov edi, r13d
        test cl, cl
        je eolite_LBB22_6
        add rdi, r14
        call name_cells
eolite_LBB22_4:
        inc r13d
        mov cl, byte[r14 + r13]
        mov edx, ecx
        and dl, -64
        cmp dl, -128
        je eolite_LBB22_4
        add r15d, eax
        jmp eolite_LBB22_2
eolite_LBB22_6:
        cmp r13d, dword[rbp - 48]
        mov ecx, dword[rbp - 44]
        jae eolite_LBB22_12
        cmp r15d, ecx
        ja eolite_LBB22_12
        xor eax, eax
        mov qword[rbp - 56], rax
        cmp ecx, 10
        jb eolite_LBB22_9
        test ebx, ebx
        je eolite_LBB22_9
        mov ebx, r13d
        mov r12d, r13d
        cmp r15d, ecx
        jne eolite_LBB22_26
eolite_LBB22_12:
        xor eax, eax
        cmp ecx, 4
        setae al
        lea eax, [rax + 2*rax]
        mov qword[rbp - 56], rax
        xor ebx, ebx
        cmp r15d, ecx
        push 6
        pop r12
        cmovb r12d, ebx
        cmp ecx, 10
        cmovb r12d, ebx
        xor ecx, ecx
        mov qword[rbp - 80], rdi
eolite_LBB22_13:
        mov eax, ebx
        mov qword[rbp - 88], rax
        cmp ebx, r13d
        jae eolite_LBB22_18
        cmp ecx, r12d
        jae eolite_LBB22_18
        mov rax, qword[rbp - 88]
        lea rdi, [r14 + rax]
        mov r15d, ecx
        call name_cells
        mov ecx, r15d
        mov rdi, qword[rbp - 80]
        add eax, r15d
        cmp eax, r12d
        ja eolite_LBB22_18
eolite_LBB22_16:
        inc ebx
        mov cl, byte[r14 + rbx]
        and cl, -64
        cmp cl, -128
        je eolite_LBB22_16
        mov ecx, eax
        jmp eolite_LBB22_13
eolite_LBB22_18:
        add ecx, dword[rbp - 56]
        mov r15d, r13d
        mov eax, dword[rbp - 44]
eolite_LBB22_19:
        mov r12d, r15d
        cmp r15d, ebx
        jbe eolite_LBB22_26
        cmp ecx, eax
        jae eolite_LBB22_26
        mov dword[rbp - 60], ecx
        mov eax, r12d
        dec rax
        mov r15d, r12d
eolite_LBB22_22:
        dec r15d
        cmp ebx, r15d
        jae eolite_LBB22_23
        mov edi, eax
        mov cl, byte[r14 + rdi]
        and cl, -64
        dec rax
        cmp cl, -128
        je eolite_LBB22_22
        jmp eolite_LBB22_25
eolite_LBB22_23:
        mov rdi, qword[rbp - 88]
        mov r15d, ebx
eolite_LBB22_25:
        add rdi, r14
        call name_cells
        mov ecx, dword[rbp - 60]
        add ecx, eax
        mov eax, dword[rbp - 44]
        cmp ecx, eax
        mov rdi, qword[rbp - 80]
        jbe eolite_LBB22_19
        jmp eolite_LBB22_26
eolite_LBB22_9:
        mov ebx, r13d
        mov r12d, r13d
eolite_LBB22_26:
        mov r9, qword[rbp - 56]
        lea eax, [r9 + r13]
        lea ecx, [rax + rbx]
        sub ecx, r12d
        mov edx, dword[rbp - 48]
        cmp ecx, edx
        jae eolite_LBB22_36
        mov r8, qword[rbp - 72]
eolite_LBB22_28:
        mov ecx, ebx
        xor edx, edx
eolite_LBB22_29:
        cmp rcx, rdx
        je eolite_LBB22_30
        mov sil, byte[r14 + rdx]
        mov byte[r8 + rdx], sil
        inc rdx
        jmp eolite_LBB22_29
eolite_LBB22_30:
        mov ecx, r9d
        mov edx, ebx
eolite_LBB22_31:
        sub rcx, 1
        jb eolite_LBB22_32
        mov esi, edx
        mov byte[r8 + rsi], 46
        inc edx
        jmp eolite_LBB22_31
eolite_LBB22_32:
        add r9d, ebx
        mov ecx, r12d
eolite_LBB22_33:
        cmp rcx, rdi
        jae eolite_LBB22_34
        mov dl, byte[r14 + rcx]
        mov esi, r9d
        mov byte[r8 + rsi], dl
        inc rcx
        inc r9d
        jmp eolite_LBB22_33
eolite_LBB22_34:
        add eax, ebx
        sub eax, r12d
        mov byte[r8 + rax], 0
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
eolite_LBB22_35:
        ret
eolite_LBB22_36:
        mov r8, qword[rbp - 72]
eolite_LBB22_37:
        xor ebx, ebx
        cmp r12d, r13d
        jae eolite_LBB22_28
        mov ecx, eax
        sub ecx, r12d
        cmp ecx, edx
        jb eolite_LBB22_28
eolite_LBB22_39:
        inc r12d
        mov cl, byte[r14 + r12]
        and cl, -64
        cmp cl, -128
        je eolite_LBB22_39
        jmp eolite_LBB22_37
name_cells:
        push rbp
        mov rbp, rsp
        mov cl, byte[rdi]
        add cl, 29
        push 1
        pop rax
        cmp cl, 6
        ja eolite_LBB23_3
        mov cl, byte[rdi + 1]
        and cl, -64
        cmp cl, -128
        jne eolite_LBB23_3
        mov cl, byte[rdi + 2]
        and cl, -64
        xor eax, eax
        cmp cl, -128
        sete al
        inc eax
eolite_LBB23_3:
        pop rbp
        ret
progress_width:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je eolite_LBB24_1
        mov eax, 512
        cmp rdi, rsi
        jae eolite_LBB24_6
eolite_LBB24_3:
        mov rax, rsi
        shr rax, 55
        je eolite_LBB24_5
        shr rsi, 1
        shr rdi, 1
        jmp eolite_LBB24_3
eolite_LBB24_1:
        xor eax, eax
        jmp eolite_LBB24_6
eolite_LBB24_5:
        shl rdi, 9
        mov rax, rdi
        xor edx, edx
        div rsi
eolite_LBB24_6:
        pop rbp
        ret
decimal:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 10
        pop r8
eolite_LBB25_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rdi + r9], dl
        cmp rsi, 9
        mov rsi, rax
        ja eolite_LBB25_1
        mov eax, ecx
        shr eax, 1
        lea edx, [rcx - 1]
        xor esi, esi
eolite_LBB25_3:
        cmp rax, rsi
        je eolite_LBB25_4
        mov r8b, byte[rdi + rsi]
        mov r9d, edx
        mov r10b, byte[rdi + r9]
        mov byte[rdi + rsi], r10b
        mov byte[rdi + r9], r8b
        inc rsi
        dec edx
        jmp eolite_LBB25_3
eolite_LBB25_4:
        mov eax, ecx
        mov byte[rdi + rax], 0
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
        jb eolite_LBB28_2
        mov qword[batch+4184], rax
        push 1
        pop rcx
eolite_LBB28_2:
        mov eax, ecx
        pop rbp
        ret
copy_block:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, edx
        mov r14d, esi
        mov rbx, rdi
        mov r12, qword[batch+4168]
        test r12, r12
        je eolite_LBB29_5
eolite_LBB29_1:
        mov dword[rbp - 44], r15d
        mov r15, rbx
        sub r15, qword[batch+4144]
        mov eax, 16384
        cmp r15, rax
        cmovae r15, rax
        dec r12
        lea rdx, [read_buffer]
        push 5
        pop rdi
        mov rsi, r12
        mov rcx, r15
        xor r8d, r8d
        call native_call
        lea r12, [eolite_L_str_100]
        test rax, rax
        jle eolite_LBB29_15
        mov r13, rax
        cmp rax, r15
        ja eolite_LBB29_15
        mov rcx, qword[batch+4176]
        lea rsi, [read_buffer]
        push 7
        pop rdi
        mov rdx, r13
        call kfm_stream
        test rax, rax
        je eolite_LBB29_10
        lea r12, [eolite_L_str_101]
        jmp eolite_LBB29_15
eolite_LBB29_5:
        mov rax, rbx
        shr rax, 32
        je eolite_LBB29_7
        lea r12, [eolite_L_str_97]
        jmp eolite_LBB29_15
eolite_LBB29_7:
        lea rsi, [source_path]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js eolite_LBB29_12
        mov r12, rax
        mov rcx, qword[batch+4176]
        lea rsi, [dest_path]
        push 6
        pop rdi
        push 1
        pop rdx
        call kfm_stream
        test rax, rax
        je eolite_LBB29_16
        push 6
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r12, [eolite_L_str_99]
        jmp eolite_LBB29_15
eolite_LBB29_10:
        add r13, qword[batch+4144]
        mov qword[batch+4144], r13
        cmp r13, rbx
        jae eolite_LBB29_13
        xor r12d, r12d
        jmp eolite_LBB29_15
eolite_LBB29_12:
        lea r12, [eolite_L_str_98]
        jmp eolite_LBB29_15
eolite_LBB29_13:
        mov rsi, qword[batch+4168]
        dec rsi
        lea rdx, [read_buffer]
        push 5
        pop rdi
        push 1
        pop rcx
        xor r8d, r8d
        call native_call
        test rax, rax
        je eolite_LBB29_17
        lea r12, [eolite_L_str_102]
eolite_LBB29_15:
        mov rax, r12
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB29_16:
        inc r12
        mov qword[batch+4168], r12
        jmp eolite_LBB29_1
eolite_LBB29_17:
        mov eax, r14d
        shl rax, 8
        mov edx, dword[rbp - 44]
        or rdx, rax
        cmp dword[batch], 6
        jne eolite_LBB29_21
        mov rax, qword[batch+4168]
        dec rax
        mov rcx, qword[batch+4176]
        lea rdi, [source_path]
        mov rsi, rdx
        mov rdx, rax
        call kfm_move_stream
        cmp rax, -4
        je eolite_LBB29_25
        cmp rax, -12
        jne eolite_LBB29_26
        lea r12, [eolite_L_str_103]
        jmp eolite_LBB29_15
eolite_LBB29_21:
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        push 24
        pop rdi
        call kfm_stream
        test rax, rax
        je eolite_LBB29_24
        cmp rax, -4
        lea rax, [eolite_L_str_51]
        lea r12, [eolite_L_str_105]
        jmp eolite_LBB29_23
eolite_LBB29_24:
        xor r12d, r12d
        xor edi, edi
        call close_stream
        jmp eolite_LBB29_15
eolite_LBB29_25:
        lea r12, [eolite_L_str_51]
        jmp eolite_LBB29_15
eolite_LBB29_26:
        test rax, rax
        js eolite_LBB29_28
        and qword[batch+4168], 0
        and qword[batch+4144], 0
        xor ecx, ecx
        test rax, rax
        setne cl
        mov dword[batch+4152], ecx
        lea r12, [eolite_L_str_48]
eolite_LBB29_23:
        cmove r12, rax
        jmp eolite_LBB29_15
eolite_LBB29_28:
        lea r12, [eolite_L_str_104]
        jmp eolite_LBB29_15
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
        je eolite_LBB30_2
        mov ebx, dword[batch+8]
eolite_LBB30_2:
        test r14, r14
        lea rsi, [eolite_L_str_106]
        cmovne rsi, r14
        lea r15, [batch_message]
        mov rdi, r15
        call ft_append
        lea rsi, [eolite_L_str_36]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        lea rsi, [eolite_L_str_107]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+4]
        mov rdi, rax
        call ft_number
        lea rsi, [eolite_L_str_108]
        mov rdi, rax
        call ft_append
        and dword[dialog], 0
        mov qword[status], r15
        mov ecx, dword[batch+4128]
        test r14, r14
        jne eolite_LBB30_10
        test ecx, ecx
        je eolite_LBB30_10
        cmp dword[batch], 6
        jne eolite_LBB30_5
        mov eax, dword[skipped]
        cmp eax, dword[batch+4]
        jae eolite_LBB30_7
        mov rdi, qword[ft_seen]
        call ft_pop_at
        cmp dword[batch], 6
        lea rax, [eolite_L_str_109]
        lea rsi, [eolite_L_str_110]
        cmove rsi, rax
        jmp eolite_LBB30_9
eolite_LBB30_10:
        mov eax, dword[batch+4152]
        test ecx, ecx
        je eolite_LBB30_14
        test ebx, ebx
        jne eolite_LBB30_14
        test eax, eax
        jne eolite_LBB30_14
        mov qword[status], r14
        xor eax, eax
        jmp eolite_LBB30_14
eolite_LBB30_5:
        lea rsi, [eolite_L_str_110]
        jmp eolite_LBB30_9
eolite_LBB30_7:
        lea rsi, [eolite_L_str_109]
eolite_LBB30_9:
        lea rdi, [batch_message]
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        cmp ebx, 1
        lea rcx, [eolite_L_str_111]
        lea rsi, [eolite_L_str_112]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        mov eax, dword[batch+4152]
eolite_LBB30_14:
        or ebx, eax
        je eolite_LBB30_16
        mov rdi, qword[panes]
        test rdi, rdi
        je eolite_LBB30_16
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp load_pane
eolite_LBB30_16:
        add rsp, 8
        pop rbx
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
        jb eolite_LBB31_9
        mov ecx, eax
        xor edx, edx
eolite_LBB31_2:
        cmp rcx, rdx
        je eolite_LBB31_3
        mov sil, byte[r12 + rdx]
        mov byte[r15 + rdx], sil
        inc rdx
        jmp eolite_LBB31_2
eolite_LBB31_3:
        cmp byte[r15 + rcx - 1], 47
        je eolite_LBB31_5
        inc eax
        mov byte[r15 + rcx], 47
eolite_LBB31_5:
        lea edx, [rax + rbx]
        xor ecx, ecx
        cmp edx, 4095
        jbe eolite_LBB31_6
eolite_LBB31_9:
        mov eax, ecx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB31_6:
        inc ebx
        mov eax, eax
        xor edx, edx
        push 1
        pop rcx
eolite_LBB31_7:
        cmp rbx, rdx
        je eolite_LBB31_9
        mov sil, byte[r14 + rdx]
        lea edi, [rax + rdx]
        mov byte[r15 + rdi], sil
        inc rdx
        jmp eolite_LBB31_7
worker_conflict:
        xor eax, eax
        cmp qword[panes], 0
        jne eolite_LBB32_62
        cmp dword[batch+12], 0
        je eolite_LBB32_62
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 328
        mov rbx, rsi
        mov r14, rdi
        cmp dword[info+12], 0
        je eolite_LBB32_4
        xor r15d, r15d
        jmp eolite_LBB32_12
eolite_LBB32_4:
        mov qword[rbp - 64], r14
        mov qword[rbp - 72], rbx
        lea rax, [ft_source]
        lea rcx, [ft_target]
        lea rbx, [rbp - 368]
        mov qword[rbx], rax
        lea rsi, [rbp - 96]
        mov qword[rsi], rcx
        mov rdi, rbx
        call normalize_pair
        mov r14, qword[rbx]
        mov rdi, r14
        mov esi, 4096
        call ft_length
        mov eax, eax
eolite_LBB32_5:
        mov rcx, rax
        sub rax, 1
        jb eolite_LBB32_7
        cmp byte[r14 + rcx - 1], 47
        jne eolite_LBB32_5
eolite_LBB32_7:
        mov rbx, qword[rbp - 96]
        mov eax, ecx
        xor ecx, ecx
eolite_LBB32_8:
        cmp rax, rcx
        je eolite_LBB32_54
        movzx edx, byte[r14 + rcx]
        lea esi, [rdx - 65]
        lea edi, [rdx + 32]
        cmp esi, 26
        cmovae edi, edx
        movzx edx, byte[rbx + rcx]
        lea esi, [rdx - 65]
        lea r8d, [rdx + 32]
        cmp esi, 26
        cmovae r8d, edx
        inc rcx
        cmp edi, r8d
        je eolite_LBB32_8
        xor r15d, r15d
eolite_LBB32_11:
        mov rbx, qword[rbp - 72]
        mov r14, qword[rbp - 64]
eolite_LBB32_12:
        mov rax, qword[rbx + 8]
        test al, 16
        je eolite_LBB32_15
        test byte[r14 + 12], 16
        je eolite_LBB32_15
        mov ecx, r15d
        or cl, al
        test cl, 1
        je eolite_LBB32_59
eolite_LBB32_15:
        test r15b, r15b
        je eolite_LBB32_17
        lea r12, [eolite_L_str_66]
        jmp eolite_LBB32_19
eolite_LBB32_17:
        test al, 1
        lea rcx, [eolite_L_str_68]
        lea r12, [eolite_L_str_67]
        cmove r12, rcx
        test al, 17
        jne eolite_LBB32_19
        xor eax, eax
        test byte[r14 + 12], 16
        cmove rcx, rax
        mov r12, rcx
eolite_LBB32_19:
        mov eax, dword[remembered]
        cmp eax, 1
        jne eolite_LBB32_22
        push 1
        jmp eolite_LBB32_21
eolite_LBB32_22:
        test r12, r12
        jne eolite_LBB32_25
        cmp eax, 2
        jne eolite_LBB32_25
        push 2
eolite_LBB32_21:
        pop rdx
eolite_LBB32_43:
        mov dword[resolution], edx
        call ft_revision
        cmp rax, qword[ft_seen]
        jne eolite_LBB32_53
        cmp dword[resolution], 1
        je eolite_LBB32_60
        lea rdi, [ft_source]
        lea rsi, [rbp - 368]
        call ft_stat
        mov rcx, rax
        lea rax, [eolite_L_str_56]
        test rcx, rcx
        jne eolite_LBB32_61
        mov rcx, qword[rbp - 368]
        cmp rcx, qword[r14]
        jne eolite_LBB32_61
        mov ecx, dword[r14 + 12]
        cmp qword[rbp - 360], rcx
        jne eolite_LBB32_61
        mov ecx, dword[r14 + 8]
        cmp ecx, dword[rbp - 352]
        jne eolite_LBB32_61
        lea rdi, [ft_target]
        lea rsi, [rbp - 368]
        call ft_stat
        mov rcx, rax
        lea rax, [eolite_L_str_70]
        test rcx, rcx
        jne eolite_LBB32_61
        mov rcx, qword[rbp - 368]
        cmp rcx, qword[rbx]
        jne eolite_LBB32_61
        mov rcx, qword[rbp - 360]
        cmp rcx, qword[rbx + 8]
        jne eolite_LBB32_61
        mov rcx, qword[rbp - 352]
        xor eax, eax
        cmp rcx, qword[rbx + 16]
        lea rcx, [eolite_L_str_70]
        cmovne rax, rcx
        jmp eolite_LBB32_61
eolite_LBB32_53:
        lea rax, [eolite_L_str_47]
        jmp eolite_LBB32_61
eolite_LBB32_25:
        mov qword[rbp - 64], r14
        mov qword[rbp - 72], rbx
        lea rdx, [ft_target]
        lea rdi, [rbp - 368]
        push 64
        pop rcx
        mov esi, 257
        xor r8d, r8d
        call path_show_format
        test r12, r12
        lea rax, [eolite_L_str_72]
        cmovne rax, r12
        mov qword[rbp - 88], rax
        mov ecx, 11320525
        mov eax, 15330802
        cmove ecx, eax
        mov dword[rbp - 76], ecx
        mov r13d, 1582386
        mov ebx, 3561074
        push 30
        pop r15
        mov dword[rbp - 48], 0
eolite_LBB32_26:
        mov edx, dword[client_width]
        mov ecx, dword[client_height]
        xor edi, edi
        xor esi, esi
        mov r8d, 2505548
        call kfm_box
        push 18
        pop r14
        mov edi, r14d
        push 15
        pop rsi
        mov edx, 11397364
        lea rcx, [eolite_L_str_71]
        call kfm_text
        mov edi, r14d
        push 44
        pop rsi
        mov edx, 15330802
        lea rcx, [rbp - 368]
        call kfm_text
        mov edi, r14d
        push 75
        pop rsi
        mov edx, 16766604
        mov rcx, qword[rbp - 88]
        call kfm_text
        cmp dword[rbp - 48], 0
        lea rcx, [eolite_L_str_73]
        lea rax, [eolite_L_str_74]
        cmove rcx, rax
        mov edi, r14d
        push 106
        pop rsi
        mov edx, 15330802
        call kfm_text
eolite_LBB32_27:
        cmp r14d, 534
        je eolite_LBB32_29
        cmp r14d, 18
        mov r8d, 3561074
        cmove r8d, r13d
        test r12, r12
        cmove r8d, ebx
        mov edi, r14d
        mov esi, 141
        mov edx, 164
        mov ecx, r15d
        call kfm_box
        add r14d, 172
        jmp eolite_LBB32_27
eolite_LBB32_29:
        push 36
        pop rdi
        mov esi, 148
        mov edx, dword[rbp - 76]
        lea rcx, [eolite_L_str_75]
        call kfm_text
        mov edi, 218
        mov esi, 148
        mov edx, 15330802
        lea rcx, [eolite_L_str_76]
        call kfm_text
        mov edi, 383
        mov esi, 148
        mov edx, 15330802
        lea rcx, [eolite_L_str_77]
        call kfm_text
        mov edi, dword[client_width]
        mov esi, dword[client_height]
        call present
        push 15
        pop rdi
        push 19
        pop rsi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        mov rax, -9223372036854775792
        test r14, rax
        jne eolite_LBB32_58
        xor edx, edx
        test r14b, 1
        jne eolite_LBB32_32
        mov esi, dword[rbp - 48]
        jmp eolite_LBB32_34
eolite_LBB32_32:
        call text_key_event
        shr rax, 32
        cmp rax, 1
        je eolite_LBB32_58
        xor esi, esi
        mov ecx, dword[rbp - 48]
        test ecx, ecx
        sete sil
        xor edx, edx
        cmp eax, 19
        sete dl
        cmp eax, 57
        cmovne esi, ecx
        add edx, edx
        test r12, r12
        mov ecx, 0
        cmovne edx, ecx
        cmp eax, 31
        push 1
        pop rax
        cmove edx, eax
eolite_LBB32_34:
        test r14b, 2
        jne eolite_LBB32_36
        mov dword[rbp - 48], esi
        jmp eolite_LBB32_41
eolite_LBB32_36:
        mov r14d, esi
        mov dword[rbp - 52], edx
        call nav_pointer
        bt rax, 40
        jb eolite_LBB32_38
        mov dword[rbp - 48], r14d
        jmp eolite_LBB32_40
eolite_LBB32_38:
        movzx ecx, ax
        lea edx, [rcx - 18]
        lea esi, [rax - 6684672]
        xor edi, edi
        test r14d, r14d
        sete dil
        cmp edx, 222
        cmovae edi, r14d
        cmp esi, 1703936
        cmovae edi, r14d
        mov dword[rbp - 48], edi
        add eax, -9240576
        cmp eax, 1966079
        ja eolite_LBB32_40
        lea eax, [rcx - 182]
        cmp eax, -164
        push 2
        pop rax
        mov r14d, dword[rbp - 52]
        cmovb eax, r14d
        test r12, r12
        cmovne eax, r14d
        lea edx, [rcx - 190]
        cmp edx, 164
        push 1
        pop rdx
        cmovb eax, edx
        add ecx, -526
        mov edx, eax
        cmp ecx, -165
        jbe eolite_LBB32_41
        jmp eolite_LBB32_58
eolite_LBB32_40:
        mov edx, dword[rbp - 52]
eolite_LBB32_41:
        test edx, edx
        je eolite_LBB32_26
        mov eax, dword[rbp - 48]
        test eax, eax
        cmovne eax, edx
        mov dword[remembered], eax
        mov rbx, qword[rbp - 72]
        mov r14, qword[rbp - 64]
        jmp eolite_LBB32_43
eolite_LBB32_54:
        mov rcx, qword[transfer]
        mov r13d, dword[rcx + 16]
        mov r12d, dword[rcx + 20]
        add rcx, 16
        mov qword[rbp - 48], rcx
        add rbx, rax
eolite_LBB32_55:
        add r13d, -1
        setb r15b
        jae eolite_LBB32_11
        mov r14d, r12d
        add r14, qword[rbp - 48]
        mov rdi, r14
        mov rsi, rbx
        call compare_text
        test eax, eax
        je eolite_LBB32_11
        mov rdi, r14
        mov esi, 4096
        call ft_length
        and eax, -8
        add r12d, eax
        add r12d, 24
        jmp eolite_LBB32_55
eolite_LBB32_58:
        and dword[resolution], 0
        mov byte[conflict_cancelled], 1
        lea rax, [eolite_L_str_69]
        jmp eolite_LBB32_61
eolite_LBB32_59:
        mov dword[resolution], 3
eolite_LBB32_60:
        xor eax, eax
eolite_LBB32_61:
        add rsp, 328
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
eolite_LBB32_62:
        ret
normalize_pair:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdx, qword[rdi]
        cmp byte[rdx + 1], 58
        je eolite_LBB33_2
        mov rax, qword[rbx]
        cmp byte[rax + 1], 58
        jne eolite_LBB33_8
eolite_LBB33_2:
        push 12
        pop r12
        mov esi, 844123478
        mov rdi, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        mov rdx, qword[rbx]
        mov esi, 844123478
        mov rdi, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r15, r15
        js eolite_LBB33_8
        cmp r15, rax
        jne eolite_LBB33_8
        mov rax, qword[r14]
        cmp byte[rax + 1], 58
        jne eolite_LBB33_6
        add rax, 2
        mov qword[r14], rax
eolite_LBB33_6:
        mov rax, qword[rbx]
        cmp byte[rax + 1], 58
        jne eolite_LBB33_8
        add rax, 2
        mov qword[rbx], rax
eolite_LBB33_8:
        pop rbx
        pop r12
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
        jne eolite_LBB35_4
        mov rcx, qword[rbp - 80]
        cmp rcx, qword[rbx]
        jne eolite_LBB35_4
        movzx ecx, byte[rbx + 13]
        cmp qword[rbp - 72], rcx
        jne eolite_LBB35_4
        mov ecx, dword[rbx + 8]
        xor eax, eax
        cmp ecx, dword[rbp - 64]
        sete al
eolite_LBB35_4:
        add rsp, 72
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
        jb eolite_LBB36_5
        mov ecx, eax
        cmp byte[r15 + rcx - 1], 47
        je eolite_LBB36_3
        inc eax
        mov byte[r15 + rcx], 47
        mov rcx, rax
eolite_LBB36_3:
        add r15, rcx
        mov esi, 4096
        sub esi, eax
        mov rdi, r15
        mov rdx, rbx
        call copy_text
        test eax, eax
        je eolite_LBB36_5
        mov eax, eax
        xor r14d, r14d
        cmp byte[rbx + rax], 0
        sete r14b
eolite_LBB36_5:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
replace_file:
        push rbp
        mov rbp, rsp
        xor edi, edi
        cmp dword[batch], 6
        sete dil
        or edi, 22
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        lea rdx, [dest_path]
        call kfm_mutate
        test rax, rax
        lea rcx, [eolite_L_str_96]
        cmove rcx, rax
        cmp rax, -14
        lea rax, [eolite_L_str_95]
        cmovne rax, rcx
        pop rbp
        ret
push_merge:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[info+12]
        lea rdi, [dest_path]
        mov esi, 4096
        call ft_length
        lea rcx, [merge_stack]
        mov dword[rcx + 8*rbx], eax
        and dword[rcx + 8*rbx + 4], 0
        lea rdi, [source_path]
        mov esi, 4096
        call ft_length
        mov edi, eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp push_info
merge_poll:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        call stop_worker
        test eax, eax
        je eolite_LBB39_2
        mov byte[conflict_cancelled], 1
        lea rax, [eolite_L_str_69]
        jmp eolite_LBB39_7
eolite_LBB39_2:
        call ft_revision
        cmp rax, qword[ft_seen]
        jne eolite_LBB39_3
        call repaint_due
        test eax, eax
        je eolite_LBB39_6
        mov esi, dword[merged_items]
        lea rdi, [source_path]
        mov rdx, rbx
        call draw_operation
eolite_LBB39_6:
        xor eax, eax
        jmp eolite_LBB39_7
eolite_LBB39_3:
        lea rax, [eolite_L_str_47]
eolite_LBB39_7:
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
eolite_LBB40_1:
        mov eax, dword[info+12]
        test eax, eax
        je eolite_LBB40_3
        dec eax
        mov dword[info+12], eax
        shl rax, 4
        lea rdi, [rax + rbx]
        add rdi, 24
        call close_info_frame
        jmp eolite_LBB40_1
eolite_LBB40_3:
        and dword[info], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
directory_key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov qword[rbp - 96], rdx
        mov rbx, rsi
        mov r15, rdi
        lea rdi, [rbp - 117]
        call volume_path
        mov r12d, eax
        cmp rbx, 5
        jg eolite_LBB41_2
        cmp byte[r15], 47
        push 1
        pop rax
        cmove r12d, eax
eolite_LBB41_2:
        lea rbx, [directory_key.partial]
        mov rdi, rbx
        mov esi, 4096
        mov rdx, r15
        call copy_text
        xor r14d, r14d
        cmp eax, r12d
        jbe eolite_LBB41_33
        mov qword[rbp - 72], r15
        lea ecx, [r12 - 1]
        cmp byte[rcx + rbx], 47
        jne eolite_LBB41_33
        mov eax, eax
        xor ecx, ecx
        push 4
        pop rdi
        mov qword[rbp - 80], rax
eolite_LBB41_5:
        cmp r12d, eax
        jae eolite_LBB41_6
        mov qword[rbp - 48], rcx
        mov r15d, r12d
        mov r12, r15
eolite_LBB41_8:
        cmp rax, r12
        je eolite_LBB41_11
        cmp byte[r12 + rbx], 47
        je eolite_LBB41_12
        inc r12
        jmp eolite_LBB41_8
eolite_LBB41_11:
        mov r12d, eax
eolite_LBB41_12:
        mov byte[r15 + rbx], 0
        xor r14d, r14d
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, rax
        mov rax, qword[rbp - 72]
        mov al, byte[rax + r15]
        mov byte[r15 + rbx], al
        mov qword[rbp - 64], rcx
        test rcx, rcx
        js eolite_LBB41_33
        add r15, rbx
        mov eax, r12d
        mov qword[rbp - 88], rax
        mov byte[rax + rbx], 0
        xor ecx, ecx
        mov qword[rbp - 56], r12
eolite_LBB41_14:
        test ecx, ecx
        jne eolite_LBB41_31
        mov r8d, 16384
        push 13
        pop rdi
        push 105
        pop rsi
        mov rdx, qword[rbp - 64]
        lea rcx, [read_buffer]
        call native_call
        mov r13, rax
        dec rax
        cmp rax, 16383
        ja eolite_LBB41_32
        mov eax, r13d
        and eax, 1023
        jne eolite_LBB41_32
        shr r13, 10
        lea r12, [read_buffer]
        xor ebx, ebx
eolite_LBB41_18:
        cmp ebx, r13d
        jae eolite_LBB41_19
        test byte[r12], 16
        je eolite_LBB41_30
        lea rsi, [r12 + 16]
        lea r14, [rbp - 109]
        mov rdi, r14
        call alias_name
        mov rdi, r12
        mov rsi, r14
        call entry_name
        test rax, rax
        je eolite_LBB41_30
        mov r14, rax
        mov rdi, rax
        mov rsi, r15
        call compare_text
        test eax, eax
        je eolite_LBB41_24
        lea rdi, [rbp - 109]
        mov rsi, r15
        call compare_text
        test eax, eax
        je eolite_LBB41_24
eolite_LBB41_30:
        inc ebx
        add r12, 1024
        jmp eolite_LBB41_18
eolite_LBB41_19:
        mov r12, qword[rbp - 56]
        lea rbx, [directory_key.partial]
        xor ecx, ecx
        jmp eolite_LBB41_14
eolite_LBB41_24:
        mov rdi, r14
        mov esi, 4096
        call ft_name
        xor ecx, ecx
        test eax, eax
        je eolite_LBB41_25
        mov r8, qword[rbp - 48]
        lea ebx, [rax + r8]
        inc ebx
        cmp ebx, 4095
        mov r12, qword[rbp - 56]
        jbe eolite_LBB41_28
        mov ebx, r8d
        jmp eolite_LBB41_29
eolite_LBB41_25:
        mov rax, qword[rbp - 48]
        mov ebx, eax
        mov r12, qword[rbp - 56]
        jmp eolite_LBB41_29
eolite_LBB41_28:
        lea eax, [r8 + 1]
        mov ecx, r8d
        mov rdx, qword[rbp - 96]
        mov byte[rdx + rcx], 47
        mov edi, eax
        add rdi, rdx
        mov esi, 4095
        sub esi, r8d
        mov rdx, r14
        call copy_text
        push 1
        pop rcx
eolite_LBB41_29:
        mov eax, ebx
        mov qword[rbp - 48], rax
        lea rbx, [directory_key.partial]
        jmp eolite_LBB41_14
eolite_LBB41_31:
        push 6
        pop rdi
        mov rsi, qword[rbp - 64]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 88]
        mov al, byte[rax + rcx]
        mov byte[rcx + rbx], al
        inc r12d
        mov rax, qword[rbp - 80]
        push 4
        pop rdi
        mov rcx, qword[rbp - 48]
        jmp eolite_LBB41_5
eolite_LBB41_32:
        xor r14d, r14d
        push 6
        pop rdi
        mov rsi, qword[rbp - 64]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
eolite_LBB41_33:
        mov eax, r14d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB41_6:
        push 1
        pop rax
        mov r14d, eax
        jmp eolite_LBB41_33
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
        ja eolite_LBB42_2
        lea rdx, [eolite_L_str_82]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        add byte[r14], bl
        push 3
        jmp eolite_LBB42_5
eolite_LBB42_2:
        cmp ebx, 15
        ja eolite_LBB42_4
        lea rdx, [eolite_L_str_83]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        add bl, byte[r14 + 4]
        add bl, -6
        mov byte[r14 + 4], bl
        push 6
        jmp eolite_LBB42_5
eolite_LBB42_4:
        lea r15d, [rbx + 1008]
        lea rdx, [eolite_L_str_84]
        push 8
        pop rsi
        mov rdi, r14
        call copy_text
        shr r15d, 2
        add byte[r14 + 3], r15b
        and bl, 3
        add byte[r14 + 5], bl
        push 7
eolite_LBB42_5:
        pop rax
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
eolite_LBB43_1:
        cmp rcx, 8
        je eolite_LBB43_4
        mov dl, byte[rsi + rcx]
        cmp dl, 32
        je eolite_LBB43_3
        mov byte[rdi + rcx], dl
        inc rcx
        jmp eolite_LBB43_1
eolite_LBB43_3:
        mov eax, ecx
eolite_LBB43_4:
        cmp byte[rsi + 8], 32
        je eolite_LBB43_10
        mov ecx, eax
        lea r8, [rdi + rcx]
        inc r8
        mov byte[r8 - 1], 46
        add eax, 4
        xor edx, edx
eolite_LBB43_6:
        cmp rdx, 3
        je eolite_LBB43_10
        mov r9b, byte[rsi + rdx + 8]
        cmp r9b, 32
        je eolite_LBB43_9
        mov byte[r8 + rdx], r9b
        inc rdx
        jmp eolite_LBB43_6
eolite_LBB43_9:
        lea eax, [rcx + rdx]
        inc eax
eolite_LBB43_10:
        mov eax, eax
        mov byte[rdi + rax], 0
        pop rbp
        ret
entry_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rdi
        cmp byte[rdi + 32], 0
        je eolite_LBB44_2
        add r14, 32
        mov rdi, r14
        mov esi, 984
        call ft_length
        xor ebx, ebx
        cmp eax, 984
        cmovb rbx, r14
        jmp eolite_LBB44_3
eolite_LBB44_2:
        mov rbx, rsi
        add r14, 16
        mov rdi, rsi
        mov rsi, r14
        call alias_name
eolite_LBB44_3:
        mov rax, rbx
        pop rbx
        pop r14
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
        jb eolite_LBB45_2
        add eax, -8
        shl rax, 4
        lea rdi, [rax + r14]
        add rdi, 24
        call close_info_frame
        mov eax, dword[info+12]
eolite_LBB45_2:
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
        je eolite_LBB46_2
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
eolite_LBB46_2:
        and dword[rbx + 12], 0
        add rsp, 8
        pop rbx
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
        js eolite_LBB47_44
        mov eax, dword[rbx + 4116]
        cmp byte[rbx + rax], 0
        je eolite_LBB47_3
        mov eax, dword[rbx + 4096]
        lea ecx, [rax + 1]
        mov dword[rbx + 4096], ecx
        imul rax, rax, 24
        mov cl, byte[rbx + rax + 4156]
        and cl, -8
        or cl, 3
        mov byte[rbx + rax + 4156], cl
        mov byte[rbx + rax + 4158], 1
        lea rcx, [eolite_L_str_113]
        mov qword[rbx + rax + 4160], rcx
eolite_LBB47_3:
        lea rax, [rbx + 4128]
        mov qword[rbp - 56], rax
        lea r14, [read_buffer]
        push 13
        pop r15
        push 105
        pop r12
        mov qword[rbp - 64], rbx
eolite_LBB47_4:
        mov r8d, 16384
        mov rdi, r15
        mov rsi, r12
        mov rdx, qword[rbp - 48]
        mov rcx, r14
        call native_call
        test rax, rax
        jle eolite_LBB47_45
        shr eax, 10
        xor ecx, ecx
        mov qword[rbp - 72], rax
eolite_LBB47_6:
        cmp eax, ecx
        jbe eolite_LBB47_42
        cmp dword[rbx + 4096], 32768
        je eolite_LBB47_8
        mov ecx, ecx
        mov qword[rbp - 80], rcx
        mov r15, rcx
        shl r15, 10
        cmp byte[r15 + r14 + 32], 0
        je eolite_LBB47_11
        add r14, r15
        add r14, 32
        jmp eolite_LBB47_12
eolite_LBB47_11:
        lea rsi, [r15 + r14]
        add rsi, 16
        lea r14, [rbp - 93]
        mov rdi, r14
        call alias_name
eolite_LBB47_12:
        mov rdi, r14
        mov esi, 984
        call ft_length
        cmp eax, 984
        je eolite_LBB47_8
        mov r13d, eax
        inc r13d
        cmp r13d, dword[rbx + 4136]
        jbe eolite_LBB47_14
        mov r12d, dword[name_blocks]
        lea rcx, [name_owner]
        xor eax, eax
eolite_LBB47_16:
        cmp r12, rax
        je eolite_LBB47_21
        cmp qword[rcx], 0
        je eolite_LBB47_19
        inc rax
        add rcx, 8
        jmp eolite_LBB47_16
eolite_LBB47_14:
        mov rax, qword[rbp - 56]
        mov r12, qword[rax]
        jmp eolite_LBB47_25
eolite_LBB47_19:
        cmp r12d, eax
        jne eolite_LBB47_20
eolite_LBB47_21:
        cmp r12d, 1024
        je eolite_LBB47_8
        lea edi, [r12 + 1]
        call resize_names
        test eax, eax
        je eolite_LBB47_8
        mov rax, r12
        jmp eolite_LBB47_24
eolite_LBB47_20:
        mov r12d, eax
eolite_LBB47_24:
        mov rcx, qword[rbp - 56]
        lea rdx, [name_owner]
        mov qword[rdx + 8*rax], rcx
        shl r12d, 16
        add r12, qword[name_base]
        mov qword[rbx + 4128], r12
        mov dword[rbx + 4136], 65536
eolite_LBB47_25:
        lea rax, [read_buffer]
        add rax, r15
        mov ecx, r13d
        xor edx, edx
eolite_LBB47_26:
        cmp rcx, rdx
        je eolite_LBB47_28
        mov sil, byte[r14 + rdx]
        mov byte[r12 + rdx], sil
        inc rdx
        jmp eolite_LBB47_26
eolite_LBB47_28:
        add qword[rbx + 4128], rcx
        sub dword[rbx + 4136], r13d
        test r12, r12
        je eolite_LBB47_8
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
        jne eolite_LBB47_41
        mov rdi, r12
        call extension
        cmp rax, r12
        je eolite_LBB47_31
        mov r14, rax
        cmp byte[rax], 0
        je eolite_LBB47_31
        mov ebx, 191
        push 3
        pop rax
        mov r12d, eax
eolite_LBB47_34:
        cmp r12d, ebx
        jae eolite_LBB47_35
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
        js eolite_LBB47_38
        mov ecx, ebx
        mov r12d, edx
eolite_LBB47_38:
        mov ebx, ecx
        jne eolite_LBB47_34
        jmp eolite_LBB47_39
eolite_LBB47_31:
        xor r15d, r15d
        jmp eolite_LBB47_40
eolite_LBB47_35:
        xor r15d, r15d
eolite_LBB47_39:
        mov rbx, qword[rbp - 64]
eolite_LBB47_40:
        lea r14, [read_buffer]
eolite_LBB47_41:
        mov byte[rbx + r13 + 4158], r15b
        mov rcx, qword[rbp - 80]
        inc ecx
        push 13
        pop r15
        push 105
        pop r12
        mov rax, qword[rbp - 72]
        jmp eolite_LBB47_6
eolite_LBB47_42:
        cmp dword[rbx + 4124], 0
        je eolite_LBB47_4
        jmp eolite_LBB47_43
eolite_LBB47_8:
        mov dword[rbx + 4124], 1
eolite_LBB47_43:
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
eolite_LBB47_44:
        mov dword[rbx + 4120], 1
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp trim_names
eolite_LBB47_45:
        setne al
        movzx eax, al
        mov dword[rbx + 4120], eax
        jmp eolite_LBB47_43
release_names:
        push rbp
        mov rbp, rsp
        lea rax, [rdi + 4128]
        mov ecx, dword[name_blocks]
        shl rcx, 3
        xor edx, edx
        lea rsi, [name_owner]
eolite_LBB48_1:
        cmp rcx, rdx
        je eolite_LBB48_5
        cmp qword[rdx + rsi], rax
        jne eolite_LBB48_4
        and qword[rdx + rsi], 0
eolite_LBB48_4:
        add rdx, 8
        jmp eolite_LBB48_1
eolite_LBB48_5:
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
eolite_LBB49_1:
        cmp rax, rcx
        je eolite_LBB49_4
        inc rcx
        cmp qword[rdx], 0
        lea rdx, [rdx - 8]
        je eolite_LBB49_1
        mov edi, eax
        sub edi, ecx
        inc edi
eolite_LBB49_4:
        cmp edi, eax
        jae eolite_LBB49_5
        pop rbp
        jmp resize_names
eolite_LBB49_5:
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
eolite_LBB50_1:
        dec r14d
        cmp r14d, -1
        je eolite_LBB50_2
        mov edx, dword[rbx + 4096]
        mov rdi, rbx
        mov esi, r14d
        call sift_down
        jmp eolite_LBB50_1
eolite_LBB50_2:
        mov r14d, dword[rbx + 4096]
        lea r15, [rbx + 4144]
eolite_LBB50_3:
        cmp r14, 1
        jbe eolite_LBB50_6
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
        jmp eolite_LBB50_3
eolite_LBB50_6:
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
        movsxd rax, dword[client_width]
        movsxd rcx, dword[client_height]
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
        jle eolite_LBB51_2
        add r15, 1581152
        lea rcx, [rax + 1581152]
        mov qword[name_base], rcx
        mov dword[name_blocks], ebx
        mov qword[client_prefix], r15
        add r15, rax
        mov qword[frame], r15
        push 1
        pop r14
eolite_LBB51_2:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
extension:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
eolite_LBB52_1:
        movzx edx, byte[rax]
        cmp edx, 46
        je eolite_LBB52_4
        test edx, edx
        jne eolite_LBB52_5
        jmp eolite_LBB52_3
eolite_LBB52_4:
        lea rcx, [rax + 1]
eolite_LBB52_5:
        inc rax
        jmp eolite_LBB52_1
eolite_LBB52_3:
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
eolite_LBB53_1:
        lea ebx, [2*r15 + 1]
        cmp ebx, edx
        jae eolite_LBB53_7
        lea r13d, [r15 + r15]
        add r13d, 2
        mov rax, qword[rbp - 56]
        mov r12d, dword[rax + 4108]
        cmp r13d, edx
        jae eolite_LBB53_5
        mov eax, ebx
        imul rdi, rax, 24
        add rdi, r14
        mov eax, r13d
        imul rsi, rax, 24
        add rsi, r14
        mov edx, r12d
        call precedes
        test eax, eax
        je eolite_LBB53_5
        mov ebx, r13d
eolite_LBB53_5:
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
        je eolite_LBB53_7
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
        jmp eolite_LBB53_1
eolite_LBB53_7:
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
        jne eolite_LBB54_6
        and al, 1
        and cl, 1
        cmp al, cl
        jne eolite_LBB54_6
        mov eax, edx
        and eax, 3
        test dl, 4
        mov r15, rdi
        cmove r15, rbx
        cmove eax, edx
        cmove rbx, rdi
        cmp eax, 1
        je eolite_LBB54_11
        cmp eax, 3
        je eolite_LBB54_9
        cmp eax, 2
        jne eolite_LBB54_13
        mov rax, qword[r15]
        cmp qword[rbx], rax
        jne eolite_LBB54_10
        jmp eolite_LBB54_13
eolite_LBB54_6:
        seta al
eolite_LBB54_7:
        movzx eax, al
eolite_LBB54_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB54_9:
        mov eax, dword[r15 + 8]
        cmp dword[rbx + 8], eax
        je eolite_LBB54_13
eolite_LBB54_10:
        setb al
        jmp eolite_LBB54_7
eolite_LBB54_11:
        test byte[rbx + 12], 1
        jne eolite_LBB54_13
        mov rdi, qword[rbx + 16]
        call extension
        mov r14, rax
        mov rdi, qword[r15 + 16]
        call extension
        mov rdi, r14
        mov rsi, rax
        call compare_text
        test eax, eax
        jne eolite_LBB54_14
eolite_LBB54_13:
        mov rdi, qword[rbx + 16]
        mov rsi, qword[r15 + 16]
        call compare_text
eolite_LBB54_14:
        shr eax, 31
        jmp eolite_LBB54_8
number_setting:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov ebx, r8d
        test edi, edi
        jle eolite_LBB55_7
        mov r15d, ecx
        mov r14d, edx
        mov ecx, edi
        movsxd rax, esi
        lea rdx, [option_keys]
        mov rsi, qword[rdx + 8*rax]
        lea rdi, [eolite_L_str]
        lea rdx, [config]
        lea r12, [rbp - 48]
        push 16
        pop r9
        mov r8, r12
        call get_setting
        test eax, eax
        je eolite_LBB55_7
        cmp byte[rbp - 48], 0
        je eolite_LBB55_7
        xor eax, eax
eolite_LBB55_4:
        mov cl, byte[r12]
        lea edx, [rcx - 58]
        cmp dl, -10
        jb eolite_LBB55_6
        imul edx, eax, 10
        lea eax, [rcx - 48]
        movzx eax, al
        add eax, edx
        inc r12
        cmp eax, r15d
        jbe eolite_LBB55_4
eolite_LBB55_6:
        cmp eax, r14d
        cmovb eax, ebx
        test cl, cl
        cmove ebx, eax
eolite_LBB55_7:
        mov eax, ebx
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
apply_settings:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[settings], edi
        and edi, 1
        mov dword[large_icons], edi
        mov eax, dword[line_height]
        push 18
        pop rcx
        push 32
        pop rdx
        cmove edx, ecx
        cmp eax, edx
        cmovg edx, eax
        mov ecx, dword[font_size]
        cmp edx, ecx
        cmovle edx, ecx
        mov dword[row_height], edx
        and dword[glyph_height], 0
        cmp ecx, 9
        jne eolite_LBB56_1
eolite_LBB56_24:
        mov rbx, qword[panes]
        mov rdi, rbx
        call pane_track
        cmp dword[rbx + 4104], edx
        jbe eolite_LBB56_26
        mov dword[rbx + 4104], edx
eolite_LBB56_26:
        mov rdi, rbx
        xor esi, esi
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp move_selection
eolite_LBB56_1:
        mov eax, dword[kf_size]
        test eax, eax
        jg eolite_LBB56_3
        lea rdi, [eolite_L_str_120]
        lea rsi, [kf]
        mov edx, 262144
        call load_bounded
        mov dword[kf_size], eax
        mov ecx, dword[font_size]
eolite_LBB56_3:
        cmp eax, 162
        jl eolite_LBB56_24
        cmp ecx, 10
        jb eolite_LBB56_24
        cmp ecx, 22
        ja eolite_LBB56_24
        mov ecx, ecx
        lea rdx, [kf]
        mov edi, dword[rdx + 4*rcx - 32]
        lea ecx, [rax - 162]
        cmp edi, ecx
        ja eolite_LBB56_24
        mov esi, dword[rdi + rdx + 156]
        cmp esi, 6
        jb eolite_LBB56_24
        sub eax, edi
        add eax, -156
        cmp esi, eax
        ja eolite_LBB56_24
        lea ecx, [rsi - 6]
        test cl, cl
        jne eolite_LBB56_24
        add rdx, rdi
        add rdx, 156
        lea eax, [rsi - 2]
        movzx r8d, byte[rdx + rax]
        lea eax, [r8 - 64]
        cmp al, -63
        jb eolite_LBB56_24
        dec esi
        mov al, byte[rdx + rsi]
        test al, al
        je eolite_LBB56_24
        cmp al, 32
        ja eolite_LBB56_24
        movzx r9d, al
        mov eax, ecx
        shr eax, 5
        mov esi, r9d
        imul esi, r8d
        cmp eax, esi
        jb eolite_LBB56_24
        shr ecx, 8
        mov dword[glyph_height], r9d
        add rdx, 4
        mov eax, dword[smoothing]
        mov dword[rbp - 48], eax
        movzx eax, r8b
        mov dil, 3
        div dil
        movzx eax, al
        mov dword[rbp - 44], eax
        mov eax, ecx
        mov qword[rbp - 56], rax
        mov r8d, r8d
        mov eax, r9d
        mov qword[rbp - 72], rax
        xor r10d, r10d
        push 1
        pop rsi
eolite_LBB56_15:
        cmp r10, 256
        je eolite_LBB56_24
        xor r12d, r12d
        mov qword[rbp - 64], r10
        shl r10, 8
        lea rax, [rows_kf]
        lea rbx, [rax + r10]
        lea rax, [edges_kf]
        add r10, rax
        xor r14d, r14d
        xor r9d, r9d
eolite_LBB56_17:
        cmp r14, qword[rbp - 72]
        je eolite_LBB56_27
        xor ecx, ecx
        xor eax, eax
eolite_LBB56_19:
        cmp r8, rcx
        je eolite_LBB56_20
        lea edi, [r12 + rcx]
        mov r11d, edi
        shr r11d, 3
        movzx r11d, byte[rdx + r11]
        and edi, 7
        mov r15, rsi
        shl r15, cl
        cmp ecx, r9d
        mov r13d, r9d
        cmova r13d, ecx
        bt r11d, edi
        cmovb r9d, r13d
        mov edi, 0
        cmovb rdi, r15
        or rax, rdi
        inc rcx
        jmp eolite_LBB56_19
eolite_LBB56_20:
        mov qword[rbx + 8*r14], rax
        and qword[r10 + 8*r14], 0
        test r14, r14
        je eolite_LBB56_23
        cmp dword[rbp - 48], 0
        je eolite_LBB56_23
        lea rcx, [r10 + 8*r14]
        mov rdi, qword[rbx + 8*r14 - 8]
        mov r11, rax
        not r11
        and r11, rdi
        not rdi
        and rdi, rax
        mov rax, rdi
        shr rax, 1
        lea r15, [rdi + rdi]
        or r15, rax
        and r15, r11
        mov qword[rcx], r15
        mov rax, r11
        shr rax, 1
        add r11, r11
        or r11, rax
        and r11, rdi
        or qword[rcx - 8], r11
eolite_LBB56_23:
        inc r14
        add r12, r8
        jmp eolite_LBB56_17
eolite_LBB56_27:
        test r9d, r9d
        cmove r9d, dword[rbp - 44]
        add r9b, 2
        mov r10, qword[rbp - 64]
        lea rax, [advances]
        mov byte[r10 + rax], r9b
        inc r10
        add rdx, qword[rbp - 56]
        jmp eolite_LBB56_15
pane_track:
        push rbp
        mov rbp, rsp
        mov eax, dword[client_height]
        add eax, -75
        mov esi, dword[row_height]
        cdq
        idiv esi
        imul esi, eax
        xor edx, edx
        cmp esi, 11
        jl eolite_LBB57_1
        mov r8d, dword[rdi + 4096]
        mov ecx, r8d
        sub ecx, eax
        jle eolite_LBB57_1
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
        jmp eolite_LBB57_4
eolite_LBB57_1:
        xor ecx, ecx
eolite_LBB57_4:
        mov eax, esi
        or rax, rdx
        mov rdx, rcx
        pop rbp
        ret
move_selection:
        mov eax, dword[rdi + 4096]
        test eax, eax
        je eolite_LBB58_6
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
        jae eolite_LBB58_3
        mov dword[rdi + 4104], ecx
        mov esi, ecx
eolite_LBB58_3:
        push rbp
        mov rbp, rsp
        mov eax, dword[client_height]
        add eax, -75
        cdq
        idiv dword[row_height]
        add esi, eax
        cmp ecx, esi
        jb eolite_LBB58_5
        sub ecx, eax
        inc ecx
        mov dword[rdi + 4104], ecx
eolite_LBB58_5:
        pop rbp
eolite_LBB58_6:
        ret
build_devices:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        lea rdi, [eolite_L_str_119]
        call stat_path
        xor r14d, r14d
        cmp eax, 1
        jne eolite_LBB59_2
        lea rdi, [devices_path]
        lea rdx, [eolite_L_str_119]
        push 24
        pop rsi
        call copy_text
        push 1
        pop r14
eolite_LBB59_2:
        lea rdi, [eolite_L_str_125]
        call stat_path
        cmp eax, 1
        jne eolite_LBB59_4
        mov eax, r14d
        inc r14d
        imul rax, rax, 24
        lea rdi, [devices_path]
        add rdi, rax
        lea rdx, [eolite_L_str_125]
        push 24
        pop rsi
        call copy_text
eolite_LBB59_4:
        mov r15, qword[volume_mask]
        xor ebx, ebx
        lea r12, [devices_path]
eolite_LBB59_5:
        cmp rbx, 48
        je eolite_LBB59_9
        bt r15, rbx
        jae eolite_LBB59_8
        mov eax, r14d
        inc r14d
        imul rdi, rax, 24
        add rdi, r12
        mov esi, ebx
        call volume_path
eolite_LBB59_8:
        inc rbx
        jmp eolite_LBB59_5
eolite_LBB59_9:
        mov dword[device_count], r14d
        and dword[device_first], 0
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
eolite_open:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rdx, rdi
        mov rbx, qword[panes]
        mov rdi, rbx
        mov esi, 4096
        call copy_text
        mov r14d, eax
        mov dword[rbx + 4116], 1
        xor r15d, r15d
        mov r12, qword[volume_mask]
        push 1
        pop r13
        lea rdi, [rbp - 48]
eolite_LBB60_1:
        cmp r15, 54
        je eolite_LBB60_9
        bt r12, r15
        jae eolite_LBB60_13
        mov esi, r15d
        call volume_path
        mov ecx, eax
        xor edx, edx
eolite_LBB60_4:
        cmp rcx, rdx
        je eolite_LBB60_8
        mov sil, byte[rbx + rdx]
        cmp sil, byte[rbp + rdx - 48]
        jne eolite_LBB60_7
        inc rdx
        jmp eolite_LBB60_4
eolite_LBB60_7:
        cmp ecx, edx
        je eolite_LBB60_8
        lea rdi, [rbp - 48]
eolite_LBB60_13:
        inc r15
        jmp eolite_LBB60_1
eolite_LBB60_8:
        mov dword[rbx + 4112], r15d
        mov dword[rbx + 4116], eax
        mov r13d, eax
eolite_LBB60_9:
        cmp r14d, r13d
        jbe eolite_LBB60_14
        dec r14d
        cmp byte[rbx + r14], 47
        jne eolite_LBB60_14
        mov byte[rbx + r14], 0
        mov r13d, dword[rbx + 4116]
        jmp eolite_LBB60_9
eolite_LBB60_14:
        mov rdi, rbx
        call load_pane
        mov rdx, qword[panes]
        cmp dword[rdx + 4116], 1
        jne eolite_LBB60_17
        push 12
        pop rdi
        mov esi, 844123478
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 5
        ja eolite_LBB60_17
        mov rcx, qword[panes]
        mov dword[rcx + 4112], eax
eolite_LBB60_17:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
show_file_info:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15, qword[panes]
        mov eax, dword[active]
        imul r12, rax, 790576
        lea rbx, [r15 + r12]
        mov rdi, rbx
        call marked_count
        mov r14d, eax
        mov dword[info+4], eax
        xor eax, eax
        lea r13, [property_record]
eolite_LBB61_1:
        cmp rax, 16
        je eolite_LBB61_2
        and dword[rax + r13], 0
        add rax, 4
        jmp eolite_LBB61_1
eolite_LBB61_2:
        test r14d, r14d
        jne eolite_LBB61_13
        mov eax, dword[r15 + r12 + 4100]
        cmp eax, dword[r15 + r12 + 4096]
        jae eolite_LBB61_13
        imul rax, rax, 24
        test byte[rax + rbx + 4156], 2
        jne eolite_LBB61_13
        lea rcx, [r15 + r12]
        add rcx, 4144
        mov qword[rbp - 56], rcx
        test byte[rcx + rax + 13], 64
        jne eolite_LBB61_13
        lea rsi, [rax + rbx]
        add rsi, 4144
        mov rdi, rbx
        mov qword[rbp - 48], rax
        call item_path
        test eax, eax
        je eolite_LBB61_13
        xorps xmm0, xmm0
        lea rcx, [rbp - 80]
        movaps dqword[rcx], xmm0
        lea rdx, [source_path]
        push 11
        pop rdi
        push 13
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js eolite_LBB61_13
        mov eax, dword[rbp - 80]
        test al, 64
        jne eolite_LBB61_13
        mov rcx, qword[rbp - 48]
        mov rdx, qword[rbp - 56]
        add rcx, rdx
        add rcx, 13
        movzx ecx, byte[rcx]
        xor eax, ecx
        test al, 16
        jne eolite_LBB61_13
        xor eax, eax
eolite_LBB61_11:
        cmp rax, 16
        je eolite_LBB61_13
        mov ecx, dword[rbp + rax - 80]
        mov dword[rax + r13], ecx
        add rax, 4
        jmp eolite_LBB61_11
eolite_LBB61_13:
        lea r13, [r15 + r12]
        add r13, 4100
        mov eax, dword[r13 - 4]
        lea rsi, [r15 + r12]
        add rsi, 4157
        push 7
        pop rdx
        xor edi, edi
        xor ecx, ecx
eolite_LBB61_14:
        cmp rax, rdi
        je eolite_LBB61_21
        mov r8b, byte[rsi - 1]
        test r8b, 2
        jne eolite_LBB61_20
        test r14d, r14d
        je eolite_LBB61_18
        test r8b, 4
        je eolite_LBB61_20
eolite_LBB61_19:
        movzx r8d, byte[rsi]
        and edx, r8d
        or ecx, r8d
eolite_LBB61_20:
        inc rdi
        add rsi, 24
        jmp eolite_LBB61_14
eolite_LBB61_18:
        mov r8d, dword[r13]
        cmp rdi, r8
        je eolite_LBB61_19
        jmp eolite_LBB61_20
eolite_LBB61_21:
        mov dword[attrs.1], edx
        mov dword[attrs.0], edx
        xor edx, ecx
        and edx, 7
        mov dword[attrs.2], edx
        shr ecx, 4
        and ecx, 1
        and dword[attrs.4], 0
        mov dword[attrs.5], ecx
        and dword[attrs.3], 0
        mov byte[attrs.6], 0
        xor r14d, r14d
        cmp dword[info+4], r14d
        je eolite_LBB61_22
        xorps xmm0, xmm0
        movaps dqword[totals+16], xmm0
        movaps dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, rbx
        call copy_text
eolite_LBB61_26:
        mov dword[info+8], r14d
        call clock_ticks
        mov qword[info+16], rax
        mov dword[info], 1
        mov dword[dialog], 8
        call advance_info
eolite_LBB61_27:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB61_22:
        test rax, rax
        je eolite_LBB61_27
        mov eax, dword[r13]
        imul rax, rax, 24
        test byte[rax + rbx + 4156], 2
        jne eolite_LBB61_27
        xorps xmm0, xmm0
        movaps dqword[totals+16], xmm0
        movaps dqword[totals], xmm0
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        mov r14d, dword[r13]
        jmp eolite_LBB61_26
marked_count:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 4096]
        imul rcx, rax, 24
        xor edx, edx
        xor eax, eax
eolite_LBB62_1:
        cmp rcx, rdx
        je eolite_LBB62_2
        bt dword[rdi + rdx + 4156], 2
        adc eax, 0
        add rdx, 24
        jmp eolite_LBB62_1
eolite_LBB62_2:
        pop rbp
        ret
        align 16
eolite_LCPI63_0:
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
        mov qword[rbp - 48], rdx
        add rax, rcx
        add rax, 4096
        mov qword[rbp - 56], rax
        xor r12d, r12d
        lea r15, [source_path]
        lea r13, [info]
eolite_LBB63_1:
        cmp r12d, 16
        je eolite_LBB63_48
        mov ebx, dword[info+12]
        test ebx, ebx
        je eolite_LBB63_9
        dec ebx
        shl rbx, 4
        mov eax, dword[rbx + r13 + 24]
        mov byte[rax + r15], 0
        movsxd rdx, dword[rbx + r13 + 36]
        test rdx, rdx
        je eolite_LBB63_13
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
        je eolite_LBB63_15
        test rax, rax
        jne eolite_LBB63_7
        cmp dword[rbx + r13 + 32], 0
        je eolite_LBB63_8
eolite_LBB63_7:
        mov dword[totals+24], 1
eolite_LBB63_8:
        mov rdi, r14
        call close_info_frame
        jmp eolite_LBB63_18
eolite_LBB63_9:
        mov eax, dword[info+8]
        mov rcx, qword[rbp - 56]
        cmp eax, dword[rcx]
        je eolite_LBB63_50
        lea ecx, [rax + 1]
        mov dword[info+8], ecx
        imul rbx, rax, 24
        mov rcx, qword[rbp - 48]
        mov cl, byte[rbx + rcx + 4156]
        test cl, 2
        jne eolite_LBB63_46
        cmp dword[info+4], 0
        je eolite_LBB63_19
        test cl, 4
        jne eolite_LBB63_20
        jmp eolite_LBB63_46
eolite_LBB63_13:
        push 4
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js eolite_LBB63_17
        lea rcx, [rbx + r13]
        add rcx, 36
        inc eax
        mov dword[rcx], eax
        mov eax, dword[rcx - 8]
        mov dword[rcx - 4], eax
        jmp eolite_LBB63_46
eolite_LBB63_15:
        mov eax, dword[rbx + r13 + 32]
        test eax, eax
        je eolite_LBB63_28
        lea rcx, [rbx + r13]
        add rcx, 32
        dec eax
        mov dword[rcx], eax
        jmp eolite_LBB63_46
eolite_LBB63_17:
        mov dword[totals+24], 1
eolite_LBB63_18:
        dec dword[info+12]
eolite_LBB63_46:
        inc r12d
        jmp eolite_LBB63_1
eolite_LBB63_19:
        mov rcx, qword[rbp - 56]
        cmp eax, dword[rcx + 4]
        jne eolite_LBB63_46
eolite_LBB63_20:
        mov rdi, qword[rbp - 48]
        lea r14, [rbx + rdi]
        add r14, 4144
        mov rsi, r14
        call item_path
        test eax, eax
        je eolite_LBB63_45
        cmp dword[info+4], 0
        jne eolite_LBB63_23
        lea rdi, [info_path]
        mov esi, 4096
        mov rdx, r15
        call copy_text
        mov rax, qword[rbp - 56]
        mov eax, dword[rax]
        mov dword[info+8], eax
eolite_LBB63_23:
        cmp byte[attrs.6], 1
        jne eolite_LBB63_26
        mov rax, qword[rbp - 48]
        movzx esi, byte[rbx + rax + 4157]
        mov rdi, r15
        call attributes_write
        test eax, eax
        je eolite_LBB63_45
        cmp dword[attrs.4], 0
        je eolite_LBB63_46
eolite_LBB63_26:
        mov rax, qword[rbp - 48]
        add rax, rbx
        add rax, 4156
        test byte[rax], 1
        jne eolite_LBB63_35
        movaps xmm0, dqword[eolite_LCPI63_0]
        movlps xmm0, qword[r14]
        jmp eolite_LBB63_34
eolite_LBB63_28:
        inc dword[rbx + r13 + 28]
        cmp byte[attrs.6], 1
        jne eolite_LBB63_32
        lea rdi, [dest_path]
        mov rsi, r15
        lea rdx, [read_buffer+32]
        call child_path
        test eax, eax
        jne eolite_LBB63_31
        lea rbx, [rbp - 69]
        mov rdi, rbx
        lea rsi, [read_buffer+16]
        call alias_name
        lea rdi, [dest_path]
        mov rsi, r15
        mov rdx, rbx
        call child_path
        test eax, eax
        je eolite_LBB63_45
eolite_LBB63_31:
        mov esi, dword[read_buffer]
        lea rdi, [dest_path]
        call attributes_write
        test eax, eax
        je eolite_LBB63_45
eolite_LBB63_32:
        test byte[read_buffer], 16
        jne eolite_LBB63_39
        movaps xmm0, dqword[eolite_LCPI63_0]
        movlps xmm0, qword[read_buffer+8]
eolite_LBB63_34:
        paddq xmm0, dqword[totals]
        movdqa dqword[totals], xmm0
        jmp eolite_LBB63_46
eolite_LBB63_35:
        inc qword[totals+16]
        push -1
        pop rax
        mov edi, eax
eolite_LBB63_36:
        inc edi
        cmp byte[rdi + r15], 0
        jne eolite_LBB63_36
eolite_LBB63_38:
        call push_info
        jmp eolite_LBB63_46
eolite_LBB63_39:
        inc qword[totals+16]
        mov eax, dword[r14]
        lea ebx, [rax + 1]
        cmp ebx, 4095
        ja eolite_LBB63_45
        cmp dword[info+12], 2048
        je eolite_LBB63_45
        mov edi, ebx
        add rdi, r15
        mov r14d, 4095
        mov qword[rbp - 80], rax
        sub r14d, eax
        mov qword[rbp - 88], rdi
        mov esi, r14d
        lea rdx, [read_buffer+32]
        call copy_text
        test eax, eax
        je eolite_LBB63_43
        mov ecx, eax
        lea rdx, [read_buffer]
        cmp byte[rcx + rdx + 32], 0
        je eolite_LBB63_47
eolite_LBB63_43:
        lea rdi, [rbp - 69]
        lea rsi, [read_buffer+16]
        call alias_name
        mov rdi, qword[rbp - 88]
        mov esi, r14d
        lea rdx, [rbp - 69]
        call copy_text
        test eax, eax
        je eolite_LBB63_45
        mov ecx, eax
        cmp byte[rbp + rcx - 69], 0
        je eolite_LBB63_47
eolite_LBB63_45:
        mov dword[totals+24], 1
        jmp eolite_LBB63_46
eolite_LBB63_47:
        mov rcx, qword[rbp - 80]
        mov byte[rcx + r15], 47
        add eax, ebx
        mov edi, eax
        jmp eolite_LBB63_38
eolite_LBB63_48:
        call clock_ticks
        mov rcx, rax
        mov rdx, rax
        sub rdx, qword[info+16]
        xor eax, eax
        cmp rdx, 5
        jb eolite_LBB63_52
        mov qword[info+16], rcx
        jmp eolite_LBB63_51
eolite_LBB63_50:
        and dword[info], 0
eolite_LBB63_51:
        push 1
        pop rax
eolite_LBB63_52:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
attributes_write:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov r15d, esi
        xor r14d, r14d
        test r15b, 64
        jne eolite_LBB64_8
        mov rbx, rdi
        push 11
        pop rdi
        push 19
        pop rsi
        lea rcx, [rbp - 26]
        push 2
        pop r8
        mov rdx, rbx
        call native_call
        xor r14d, r14d
        test rax, rax
        js eolite_LBB64_2
eolite_LBB64_8:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB64_2:
        xor r14d, r14d
        push 11
        pop rdi
        push 13
        pop rsi
        lea rcx, [rbp - 48]
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        js eolite_LBB64_8
        mov eax, dword[rbp - 48]
        test al, 64
        jne eolite_LBB64_8
        xor r15d, eax
        test r15b, 16
        jne eolite_LBB64_8
        mov edx, dword[attrs.0]
        xor edx, eax
        and edx, dword[attrs.3]
        xor edx, eax
        cmp edx, eax
        jne eolite_LBB64_7
        push 1
        pop r14
        jmp eolite_LBB64_8
eolite_LBB64_7:
        lea rcx, [rbp - 48]
        mov dword[rcx], edx
        push 11
        pop rdi
        push 12
        pop rsi
        push 1
        pop r8
        mov rdx, rbx
        call native_call
        xor r14d, r14d
        test rax, rax
        sete r14b
        jmp eolite_LBB64_8
paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 552
        mov eax, 14538703
        mov dword[colors.0], eax
        mov dword[colors.3], 10329501
        mov dword[colors.4], 11917805
        and dword[colors.2], 0
        mov dword[colors.5], 15986665
        mov dword[colors.1], 16777215
        mov dword[colors.6], 27036
        mov dword[colors.7], 9613785
        and dword[colors.8], 0
        mov dword[colors.9], 16053749
        mov dword[colors.10], eax
        mov dword[colors.11], 13488079
        mov dword[colors.12], 12433585
        mov byte[colors.13], 0
        push 13
        pop rdi
        push 120
        pop rsi
        lea rdx, [rbp - 592]
        push 40
        pop rcx
        xor r8d, r8d
        call native_call
        cmp rax, 40
        jne eolite_LBB65_3
        mov ebx, dword[rbp - 572]
        mov r14d, ebx
        shr r14d, 16
        mov r15d, 255
        and r14d, r15d
        mov r12d, ebx
        shr r12d, 8
        and r12d, r15d
        and r15d, ebx
        mov dword[colors.0], ebx
        push 35
        pop rdx
        xor edi, edi
        mov esi, ebx
        call mix
        mov dword[colors.12], eax
        imul r14d, r14d
        imul r12d, r12d
        imul r15d, r15d
        add r15d, r12d
        add r15d, r14d
        cmp r15d, 38024
        ja eolite_LBB65_3
        mov byte[colors.13], 1
        mov dword[colors.1], ebx
        mov eax, dword[rbp - 560]
        mov r14d, dword[rbp - 556]
        mov dword[colors.2], eax
        mov dword[colors.3], r14d
        mov dword[colors.10], r14d
        push 65
        pop rdx
        mov edi, r14d
        mov esi, ebx
        call mix
        mov dword[colors.6], eax
        mov edi, dword[rbp - 580]
        mov eax, dword[rbp - 568]
        cmp eax, ebx
        cmove eax, r14d
        mov dword[colors.7], eax
        mov dword[colors.4], eax
        push 55
        pop rdx
        mov esi, ebx
        call mix
        mov dword[colors.5], eax
        mov eax, dword[rbp - 564]
        mov dword[colors.8], eax
        push 15
        pop rdx
        mov edi, 16777215
        mov esi, ebx
        call mix
        mov dword[colors.9], eax
        push 35
        pop rdx
        mov edi, 13553872
        mov esi, ebx
        call mix
        mov dword[colors.11], eax
eolite_LBB65_3:
        mov rax, qword[media_generation]
        cmp qword[history_generation], rax
        je eolite_LBB65_7
        cmp dword[visit_count], 0
        je eolite_LBB65_6
        call build_devices
        mov rax, qword[media_generation]
eolite_LBB65_6:
        and dword[slot], 0
        and dword[visit_count], 0
        mov qword[history_generation], rax
        and dword[visit_base], 0
eolite_LBB65_7:
        mov rbx, qword[panes]
        cmp dword[rbx + 4120], 0
        jne eolite_LBB65_19
        cmp byte[rbx], 0
        je eolite_LBB65_19
        push 48
        pop r12
        cmp dword[visit_count], 0
        mov r13d, dword[slot]
        mov r14d, dword[visit_base]
        je eolite_LBB65_14
        lea eax, [r14 + r13]
        xor edx, edx
        div r12d
        mov r15d, edx
        imul rax, r15, 5084
        lea rsi, [visits]
        add rsi, rax
        mov rdi, rbx
        call compare_text
        test eax, eax
        je eolite_LBB65_15
        cmp r13d, 47
        jne eolite_LBB65_13
        push 47
        pop r13
        inc r14d
        mov eax, r14d
        xor edx, edx
        div r12d
        mov r14d, edx
        mov dword[visit_base], edx
        jmp eolite_LBB65_14
eolite_LBB65_13:
        inc r13d
        mov dword[slot], r13d
eolite_LBB65_14:
        lea eax, [r13 + 1]
        mov dword[visit_count], eax
        add r14d, r13d
        mov eax, r14d
        xor edx, edx
        div r12d
        mov r15d, edx
        imul rax, r15, 5084
        lea rdi, [visits]
        add rdi, rax
        mov esi, 4096
        mov rdx, rbx
        call copy_text
eolite_LBB65_15:
        mov eax, dword[rbx + 4100]
        imul rcx, r15, 5084
        lea rdx, [visits]
        lea rbx, [rcx + rdx]
        add rbx, 4096
        mov dword[rbx + 984], eax
        call current
        test rax, rax
        je eolite_LBB65_17
        mov rdx, qword[rax + 16]
        jmp eolite_LBB65_18
eolite_LBB65_17:
        lea rdx, [eolite_L_str_129]
eolite_LBB65_18:
        mov rdi, rbx
        mov esi, 984
        call copy_text
eolite_LBB65_19:
        mov edx, dword[client_width]
        mov ecx, dword[client_height]
        mov r8d, dword[colors.0]
        xor ebx, ebx
        xor edi, edi
        xor esi, esi
        call kfm_box
        call eolite_assets
        mov rcx, qword[frame]
        movsxd rdx, dword[client_width]
        shl rdx, 2
        lea rsi, [colors.0]
        lea rdi, [colors.12]
        lea r8, [toolbar_pal]
eolite_LBB65_20:
        cmp rbx, 34
        je eolite_LBB65_29
        xor r9d, r9d
eolite_LBB65_22:
        cmp r9, 246
        je eolite_LBB65_28
        movzx r10d, byte[rax + r9]
        mov r11, rsi
        test r10d, r10d
        je eolite_LBB65_27
        cmp r10d, 1
        jne eolite_LBB65_26
        mov r11, rdi
        jmp eolite_LBB65_27
eolite_LBB65_26:
        lea r11, [r8 + 4*r10]
eolite_LBB65_27:
        mov r10d, dword[r11]
        mov dword[rcx + 4*r9], r10d
        inc r9
        jmp eolite_LBB65_22
eolite_LBB65_28:
        inc rbx
        add rcx, rdx
        add rax, r9
        jmp eolite_LBB65_20
eolite_LBB65_29:
        mov r8d, dword[colors.3]
        push 127
        pop rdi
        push 8
        pop rsi
        push 1
        pop r14
        push 25
        pop rcx
        mov edx, r14d
        call kfm_box
        mov edx, -296
        add edx, dword[client_width]
        mov r8d, dword[colors.3]
        push 10
        pop r12
        push 21
        pop r15
        mov edi, 246
        mov esi, r12d
        mov ecx, r15d
        call kfm_box
        mov edx, -298
        add edx, dword[client_width]
        mov r8d, dword[colors.9]
        push 11
        pop rsi
        push 19
        pop rcx
        mov edi, 247
        call kfm_box
        mov edx, -306
        add edx, dword[client_width]
        mov ecx, dword[colors.2]
        mov r8, qword[panes]
        push 16
        pop r13
        mov edi, 250
        mov esi, r13d
        call panel_path
        mov edi, dword[client_width]
        add edi, -50
        push 18
        pop rbx
        mov esi, r12d
        mov edx, ebx
        mov ecx, r15d
        xor r8d, r8d
        call box_button
        mov edi, dword[client_width]
        add edi, -44
        mov ecx, dword[colors.2]
        lea r8, [eolite_L_str_126]
        mov esi, r13d
        mov edx, r14d
        call small
        push 12
        pop r14
        push 3
        pop r15
eolite_LBB65_30:
        mov edx, dword[client_width]
        cmp r14d, 30
        je eolite_LBB65_34
        cmp byte[colors.13], 0
        mov r8d, 5525579
        je eolite_LBB65_33
        mov r8d, dword[colors.2]
eolite_LBB65_33:
        add edx, -17
        mov edi, edx
        mov esi, r14d
        mov edx, r15d
        mov ecx, r15d
        call kfm_box
        add r14d, 6
        jmp eolite_LBB65_30
eolite_LBB65_34:
        add edx, -3
        mov ecx, dword[client_height]
        add ecx, -57
        mov r8d, dword[colors.3]
        push 1
        pop rdi
        push 40
        pop rsi
        call kfm_box
        call eolite_assets
        mov r13, rax
        mov ecx, dword[client_height]
        add ecx, -59
        mov r8d, dword[colors.6]
        push 2
        pop rdi
        push 41
        pop rsi
        mov edx, 190
        call kfm_box
        mov eax, -188
        add eax, dword[client_height]
        cdq
        idiv ebx
        mov edx, dword[device_first]
        mov ecx, dword[device_count]
        cmp edx, ecx
        jb eolite_LBB65_36
        and dword[device_first], 0
        xor edx, edx
eolite_LBB65_36:
        lea rsi, [r13 + 8364]
        mov qword[rbp - 48], rsi
        add r13, 10002
        mov ebx, ecx
        sub ebx, edx
        add edx, eax
        cmp edx, ecx
        cmovbe ebx, eax
        mov dword[device_rows], ebx
        lea rsi, [eolite_L_str_135]
        push 56
        pop rdi
        call side_heading
        mov ecx, dword[colors.2]
        cmp dword[device_count], ebx
        lea r8, [eolite_L_str_136]
        lea rax, [eolite_L_str_126]
        cmovbe r8, rax
        push 61
        pop rsi
        push 2
        pop rdx
        mov edi, 161
        mov dword[rbp - 108], esi
        call small
        imul eax, ebx, 18
        mov qword[rbp - 104], rax
        lea ecx, [rax + 4]
        mov r8d, dword[colors.1]
        push 17
        pop rdi
        push 74
        pop rsi
        mov edx, 160
        call kfm_box
        xor r12d, r12d
        test ebx, ebx
        cmovle ebx, r12d
        mov dword[rbp - 80], ebx
        lea r14, [devices_path]
eolite_LBB65_37:
        cmp r12d, dword[rbp - 80]
        je eolite_LBB65_63
        imul eax, r12d, 18
        mov qword[rbp - 56], rax
        add eax, 76
        mov dword[rbp - 88], eax
        mov eax, dword[device_first]
        add eax, r12d
        imul r15, rax, 24
        lea rbx, [r14 + r15]
        mov rdi, rbx
        push 24
        pop rsi
        call ft_length
        mov rcx, qword[panes]
        mov eax, eax
        xor edx, edx
        mov qword[rbp - 64], r12
eolite_LBB65_39:
        cmp rax, rdx
        je eolite_LBB65_42
        movzx esi, byte[rcx + rdx]
        lea edi, [rsi - 65]
        lea r8d, [rsi + 32]
        cmp edi, 26
        cmovae r8d, esi
        lea rsi, [r15 + rdx]
        movzx esi, byte[r14 + rsi]
        lea edi, [rsi - 65]
        lea r9d, [rsi + 32]
        cmp edi, 26
        cmovae r9d, esi
        inc rdx
        cmp r8d, r9d
        je eolite_LBB65_39
eolite_LBB65_41:
        xor r15d, r15d
        mov cl, 1
        jmp eolite_LBB65_47
eolite_LBB65_42:
        lea edx, [rax - 1]
        cmp byte[rbx + rdx], 47
        jne eolite_LBB65_44
        xor ecx, ecx
        jmp eolite_LBB65_46
eolite_LBB65_44:
        movzx eax, byte[rcx + rax]
        xor ecx, ecx
        test eax, eax
        je eolite_LBB65_46
        push 8
        pop r15
        cmp eax, 47
        je eolite_LBB65_47
        jmp eolite_LBB65_41
eolite_LBB65_46:
        push 8
        pop r15
eolite_LBB65_47:
        cmp byte[rbx], 47
        push 4
        pop r12
        jne eolite_LBB65_52
        movzx eax, byte[rbx + 1]
        push 5
        pop r12
        cmp eax, 116
        je eolite_LBB65_52
        cmp eax, 118
        jne eolite_LBB65_51
        push 7
        pop r12
        jmp eolite_LBB65_52
eolite_LBB65_51:
        xor r12d, r12d
        cmp al, 107
        sete r12b
eolite_LBB65_52:
        mov dword[rbp - 72], ecx
        call kfm2_devices
        or r15d, r12d
        imul ecx, r15d, 918
        add rcx, rax
        mov edi, dword[rbp - 88]
        push 18
        pop rsi
        push 17
        pop rdx
        call bitmap
        test byte[settings], 8
        je eolite_LBB65_60
        lea rsi, [eolite_L_str_137]
        cmp r12d, 4
        je eolite_LBB65_59
        cmp r12d, 5
        je eolite_LBB65_57
        cmp r12d, 7
        jne eolite_LBB65_58
        lea rsi, [eolite_L_str_139]
        jmp eolite_LBB65_59
eolite_LBB65_57:
        lea rsi, [eolite_L_str_138]
        jmp eolite_LBB65_59
eolite_LBB65_58:
        cmp r12d, 1
        lea rsi, [eolite_L_str_141]
        lea rax, [eolite_L_str_140]
        cmove rsi, rax
eolite_LBB65_59:
        lea r15, [rbp - 592]
        mov rdi, r15
        call ft_append
        mov rdi, rax
        mov rsi, rbx
        call ft_append
        mov rbx, r15
eolite_LBB65_60:
        mov r15, qword[rbp - 56]
        add r15d, 81
        mov ecx, dword[colors.2]
        push 46
        pop rdi
        mov esi, r15d
        push 21
        pop rdx
        mov r8, rbx
        call small
        cmp byte[rbp - 72], 0
        mov r12, qword[rbp - 64]
        jne eolite_LBB65_62
        mov ecx, dword[colors.2]
        push 47
        pop rdi
        mov esi, r15d
        push 21
        pop rdx
        mov r8, rbx
        call small
eolite_LBB65_62:
        inc r12d
        jmp eolite_LBB65_37
eolite_LBB65_63:
        mov rdi, qword[rbp - 104]
        lea eax, [rdi + 113]
        mov dword[actions_y], eax
        add edi, 95
        lea rsi, [eolite_L_str_142]
        call side_heading
        push 5
        pop r15
        xor r14d, r14d
eolite_LBB65_64:
        mov r12d, dword[actions_y]
        cmp r14, 12
        je eolite_LBB65_66
        lea ebx, [r15 + r12]
        lea esi, [r15 + r12]
        add esi, -5
        mov r8d, dword[colors.1]
        push 17
        pop rdi
        mov edx, 160
        push 18
        pop rcx
        call kfm_box
        lea edi, [r15 + r12]
        add edi, -3
        push 14
        pop rsi
        push 13
        pop rdx
        mov r12, qword[rbp - 48]
        mov rcx, r12
        call bitmap
        mov ecx, dword[colors.2]
        lea rax, [reltable.paint.316]
        movsxd r8, dword[r14 + rax]
        add r8, rax
        push 45
        pop rdi
        mov esi, ebx
        push 16
        pop rdx
        call small
        lea rax, [reltable.paint.317]
        movsxd r8, dword[r14 + rax]
        add r8, rax
        mov edi, 151
        mov esi, ebx
        push 3
        pop rdx
        mov ecx, 10066329
        call small
        add r14, 4
        add r12, 546
        mov qword[rbp - 48], r12
        add r15d, 18
        jmp eolite_LBB65_64
eolite_LBB65_66:
        mov eax, dword[client_height]
        mov dword[rbp - 56], eax
        sub eax, r12d
        add eax, -72
        mov dword[rbp - 64], eax
        mov r15b, byte[colors.13]
        mov eax, dword[colors.6]
        mov dword[rbp - 48], eax
        xor r14d, r14d
        lea rbx, [blue_hl_pal]
eolite_LBB65_67:
        cmp r14, 400
        je eolite_LBB65_71
        mov eax, dword[r14 + rbx]
        test r15b, 1
        je eolite_LBB65_70
        mov edi, dword[rbp - 48]
        mov esi, eax
        mov edx, 180
        call mix
eolite_LBB65_70:
        mov dword[rbp + r14 - 592], eax
        add r14, 4
        jmp eolite_LBB65_67
eolite_LBB65_71:
        mov eax, dword[rbp - 56]
        add eax, -286
        add r12d, 54
        mov ecx, dword[rbp - 64]
        cmp ecx, 269
        cmovge r12d, eax
        mov eax, 268
        cmp ecx, eax
        cmovl eax, ecx
        mov rsi, qword[frame]
        movsxd rdx, dword[client_width]
        movsxd rdi, r12d
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        mov qword[rbp - 136], rdx
        shl rdx, 2
        imul rdi, rdx
        add rsi, rdi
        add rsi, 8
eolite_LBB65_72:
        cmp rcx, rax
        je eolite_LBB65_77
        xor edi, edi
eolite_LBB65_74:
        cmp rdi, 190
        je eolite_LBB65_76
        movzx r8d, byte[r13 + rdi]
        mov r8d, dword[rbp + 4*r8 - 592]
        mov dword[rsi + 4*rdi], r8d
        inc rdi
        jmp eolite_LBB65_74
eolite_LBB65_76:
        inc rcx
        add rsi, rdx
        add r13, 190
        jmp eolite_LBB65_72
eolite_LBB65_77:
        xor r14d, r14d
        xor r13d, r13d
eolite_LBB65_78:
        cmp r14, 12
        je eolite_LBB65_82
        mov edi, r13d
        call field_edge
        mov r12d, eax
        lea rdi, [r13 + 1]
        mov qword[rbp - 64], rdi
        call field_edge
        mov r15d, eax
        mov qword[rbp - 48], r14
        mov r14d, eax
        sub r14d, r12d
        mov rax, qword[panes]
        mov ebx, dword[rax + 4108]
        and ebx, 3
        xor r8d, r8d
        cmp r13, rbx
        sete r8b
        mov edi, r12d
        push 40
        pop rsi
        mov edx, r14d
        push 17
        pop rcx
        call box_button
        mov eax, r14d
        mov r14, qword[rbp - 48]
        cdq
        push 2
        pop rcx
        idiv ecx
        lea edi, [r12 + rax]
        add edi, -12
        mov ecx, dword[colors.2]
        lea rax, [reltable.paint]
        movsxd r8, dword[r14 + rax]
        add r8, rax
        push 44
        pop rsi
        push 4
        pop rdx
        call small
        cmp r13, rbx
        jne eolite_LBB65_81
        add r15d, -12
        mov rax, qword[panes]
        test byte[rax + 4108], 4
        mov ecx, dword[colors.2]
        lea r8, [eolite_L_str_126]
        lea rax, [eolite_L_str_127]
        cmove r8, rax
        mov edi, r15d
        push 44
        pop rsi
        push 1
        pop rdx
        call small
eolite_LBB65_81:
        add r14, 4
        mov r13, qword[rbp - 64]
        jmp eolite_LBB65_78
eolite_LBB65_82:
        mov edx, -194
        add edx, dword[client_width]
        mov rbx, qword[rbp - 136]
        lea eax, [rbx - 16]
        mov dword[rbp - 124], eax
        mov ecx, dword[client_height]
        add ecx, -75
        mov r8d, dword[colors.1]
        push 57
        pop rsi
        mov edi, 192
        call kfm_box
        mov rsi, qword[panes]
        mov r14d, dword[rsi + 4104]
        lea eax, [rbx - 208]
        mov dword[rbp - 128], eax
eolite_LBB65_83:
        push 2
        pop r13
        mov eax, dword[rsi + 4096]
        cmp r14, rax
        jae eolite_LBB65_154
        mov edi, dword[rsi + 4104]
        mov eax, dword[client_height]
        add eax, -75
        mov r12d, dword[row_height]
        cdq
        idiv r12d
        add eax, edi
        cmp r14, rax
        jae eolite_LBB65_154
        lea eax, [r12 - 9]
        cdq
        idiv r13d
        mov qword[rbp - 88], rax
        mov eax, dword[rsi + 4100]
        lea rcx, [colors.7]
        cmp r14, rax
        je eolite_LBB65_89
        test r14b, 1
        je eolite_LBB65_88
        test byte[settings], 2
        lea rcx, [colors.9]
        jne eolite_LBB65_89
eolite_LBB65_88:
        lea rcx, [colors.1]
eolite_LBB65_89:
        lea rbx, [rsi + 4144]
        imul rdx, r14, 24
        mov ecx, dword[rcx]
        mov dword[rbp - 48], ecx
        mov qword[rbp - 96], rdx
        mov cl, byte[rbx + rdx + 12]
        test cl, 4
        mov qword[rbp - 64], rsi
        jne eolite_LBB65_93
        test cl, 2
        jne eolite_LBB65_92
        mov rcx, qword[rbp - 96]
        mov cl, byte[rbx + rcx + 13]
        mov r15d, 10921655
        and cl, 2
        jne eolite_LBB65_94
eolite_LBB65_92:
        cmp r14, rax
        lea rax, [colors.2]
        lea rcx, [colors.8]
        cmove rax, rcx
        mov r15d, dword[rax]
        jmp eolite_LBB65_94
eolite_LBB65_93:
        cmp byte[colors.13], 0
        mov r15d, 11534336
        mov eax, 16748688
        cmovne r15d, eax
eolite_LBB65_94:
        mov qword[rbp - 152], r14
        mov dword[rbp - 72], edi
        sub r14d, edi
        imul r14d, r12d
        lea esi, [r14 + 57]
        mov rax, qword[rbp - 96]
        lea r13, [rbx + rax]
        add r13, 12
        mov edi, 192
        mov dword[rbp - 56], esi
        mov edx, dword[rbp - 128]
        mov ecx, r12d
        mov r8d, dword[rbp - 48]
        call kfm_box
        mov ecx, dword[large_icons]
        test ecx, ecx
        push -32
        pop rax
        push -18
        pop rdx
        cmove eax, edx
        add eax, dword[row_height]
        cdq
        push 2
        pop rsi
        idiv esi
        mov qword[rbp - 80], rax
        mov qword[rbp - 192], r13
        mov al, byte[r13]
        push 2
        pop r13
        test al, 2
        jne eolite_LBB65_97
        push 1
        pop r13
        test al, 1
        jne eolite_LBB65_97
        mov rax, qword[rbp - 96]
        mov al, byte[rbx + rax + 14]
        cmp al, -65
        movzx eax, al
        mov edx, 0
        cmovae eax, edx
        movzx r13d, al
eolite_LBB65_97:
        mov qword[rbp - 144], rbx
        push 32
        pop rbx
        test ecx, ecx
        push 18
        pop rax
        cmove ebx, eax
        je eolite_LBB65_99
        call kfm2_large_icons
        imul rcx, r13, 10
        lea rdx, [types]
        movzx edx, byte[rcx + rdx + 9]
        shl edx, 12
        jmp eolite_LBB65_100
eolite_LBB65_99:
        call kfm2_icons
        imul rcx, r13, 10
        lea rdx, [types]
        movzx ecx, byte[rcx + rdx + 8]
        imul edx, ecx, 1296
eolite_LBB65_100:
        add rdx, rax
        mov rax, qword[rbp - 96]
        mov rcx, qword[rbp - 64]
        add rax, rcx
        add rax, 4144
        mov qword[rbp - 184], rax
        mov rax, qword[rbp - 88]
        lea eax, [r14 + rax + 57]
        mov dword[rbp - 112], eax
        mov ecx, dword[large_icons]
        mov r14d, dword[client_width]
        mov eax, ebx
        mov rsi, qword[rbp - 152]
        sub esi, dword[rbp - 72]
        imul r12d, esi
        mov rsi, qword[rbp - 80]
        add esi, r12d
        add esi, 57
        imul esi, r14d
        add esi, 194
        xor edi, edi
        push 2
        pop r13
eolite_LBB65_101:
        cmp edi, ebx
        je eolite_LBB65_110
        mov r8, qword[frame]
        mov r9, rax
        mov r10d, esi
eolite_LBB65_103:
        sub r9, 1
        jb eolite_LBB65_109
        mov r11d, dword[rdx]
        test ecx, ecx
        je eolite_LBB65_108
        test r11d, r11d
        jns eolite_LBB65_107
eolite_LBB65_106:
        and r11d, 16777215
        movsxd r12, r10d
        mov dword[r8 + 4*r12], r11d
eolite_LBB65_107:
        add rdx, 4
        inc r10d
        jmp eolite_LBB65_103
eolite_LBB65_108:
        cmp r11d, 16777214
        jbe eolite_LBB65_106
        jmp eolite_LBB65_107
eolite_LBB65_109:
        inc edi
        add esi, r14d
        jmp eolite_LBB65_101
eolite_LBB65_110:
        test ecx, ecx
        mov r12d, 230
        mov eax, 216
        cmove r12d, eax
        add r14d, -159
        mov rax, qword[rbp - 144]
        mov rdx, qword[rbp - 96]
        mov r8, qword[rax + rdx + 16]
        mov eax, dword[settings]
        and eax, 4
        mov dword[rbp - 88], eax
        mov esi, eax
        shr esi, 2
        mov edi, dword[row_height]
        lea eax, [rdi - 9]
        cdq
        idiv r13d
        mov r9d, eax
        mov eax, dword[rbp - 56]
        add r9d, eax
        mov edx, dword[glyph_height]
        test edx, edx
        je eolite_LBB65_142
        mov qword[rbp - 104], rsi
        mov r13, rdi
        mov edi, r15d
        mov esi, dword[rbp - 48]
        mov dword[rbp - 48], edx
        push 57
        pop rdx
        mov rbx, r8
        mov dword[rbp - 120], r9d
        call mix
        mov rdi, rbx
        mov rsi, qword[rbp - 104]
        mov ebx, eax
        sub r13d, dword[rbp - 48]
        mov eax, r13d
        cdq
        push 2
        pop rcx
        idiv ecx
        mov ecx, dword[rbp - 56]
        add eax, ecx
        cdqe
        mov qword[rbp - 64], rax
        movsxd rax, ecx
        mov qword[rbp - 48], rax
eolite_LBB65_112:
        movzx eax, byte[rdi]
        test eax, eax
        je eolite_LBB65_144
        cmp r12d, r14d
        jge eolite_LBB65_144
        lea rcx, [rdi + 1]
        test al, al
        js eolite_LBB65_128
        mov r13, rcx
eolite_LBB65_116:
        mov ecx, eax
        lea rax, [advances]
        mov qword[rbp - 56], rcx
        movzx ecx, byte[rcx + rax]
        lea eax, [r12 + rsi]
        add eax, ecx
        cmp eax, r14d
        jg eolite_LBB65_144
        mov dword[rbp - 80], ecx
        mov ecx, dword[glyph_height]
        movsxd rdx, dword[row_height]
        add rdx, qword[rbp - 48]
        mov eax, dword[client_width]
        mov dword[rbp - 72], eax
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        xor edi, edi
eolite_LBB65_118:
        cmp rdi, rcx
        je eolite_LBB65_127
        mov rax, qword[rbp - 64]
        lea r8, [rdi + rax]
        cmp r8, qword[rbp - 48]
        jl eolite_LBB65_126
        cmp r8, rdx
        jge eolite_LBB65_126
        mov rax, qword[rbp - 56]
        shl rax, 8
        lea rsi, [rows_kf]
        add rsi, rax
        mov rsi, qword[rsi + 8*rdi]
        lea r9, [edges_kf]
        add rax, r9
        mov rax, qword[rax + 8*rdi]
        lea r9, [rsi + rsi]
        cmp dword[rbp - 88], 0
        mov r11d, 0
        cmove r9, r11
        lea r10, [rax + rax]
        cmove r10, r11
        or r9, rsi
        or r10, rax
        or r10, r9
        mov r11, qword[frame]
        imul r8d, dword[rbp - 72]
eolite_LBB65_122:
        test r10, r10
        je eolite_LBB65_126
        bsf rax, r10
        lea esi, [r12 + rax]
        cmp esi, r14d
        jge eolite_LBB65_125
        bt r9, rax
        mov eax, r15d
        cmovae eax, ebx
        add esi, r8d
        movsxd rsi, esi
        mov dword[r11 + 4*rsi], eax
eolite_LBB65_125:
        lea rax, [r10 - 1]
        and r10, rax
        jmp eolite_LBB65_122
eolite_LBB65_126:
        inc rdi
        jmp eolite_LBB65_118
eolite_LBB65_127:
        mov rsi, qword[rbp - 104]
        mov eax, dword[rbp - 80]
        add eax, esi
        jmp eolite_LBB65_137
eolite_LBB65_128:
        lea edx, [rax + 62]
        mov r13, rdi
        cmp dl, 29
        ja eolite_LBB65_132
        movzx ecx, byte[rcx]
        mov edx, ecx
        and edx, -64
        mov r13, rdi
        cmp edx, 128
        jne eolite_LBB65_132
        and eax, 31
        shl eax, 6
        and ecx, 63
        lea r13, [rdi + 2]
        mov edx, ecx
        or edx, eax
        add eax, ecx
        add eax, -1040
        cmp eax, 63
        ja eolite_LBB65_138
        add edx, -848
        mov eax, edx
        jmp eolite_LBB65_116
eolite_LBB65_132:
        mov al, byte[r13 + 1]
        inc r13
        and al, -64
        cmp al, -128
        je eolite_LBB65_132
eolite_LBB65_133:
        mov qword[rbp - 56], rdi
        call name_cells
        mov r8, qword[rbp - 56]
        mov edx, eax
        imul ecx, eax, 6
        mov rax, qword[rbp - 104]
        add eax, r12d
        add eax, ecx
        cmp eax, r14d
        mov esi, dword[rbp - 120]
        jg eolite_LBB65_144
        mov dword[rbp - 80], ecx
        mov edi, r12d
        mov dword[rbp - 72], edx
        mov ecx, r15d
        call small
        cmp dword[rbp - 88], 0
        je eolite_LBB65_136
        lea edi, [r12 + 1]
        mov esi, dword[rbp - 120]
        mov edx, dword[rbp - 72]
        mov ecx, r15d
        mov r8, qword[rbp - 56]
        call small
eolite_LBB65_136:
        mov rsi, qword[rbp - 104]
        mov eax, dword[rbp - 80]
        or eax, esi
eolite_LBB65_137:
        add eax, r12d
        mov rdi, r13
        mov r12d, eax
        jmp eolite_LBB65_112
eolite_LBB65_138:
        cmp edx, 1025
        je eolite_LBB65_141
        cmp edx, 1105
        jne eolite_LBB65_133
        mov eax, 184
        jmp eolite_LBB65_116
eolite_LBB65_141:
        mov eax, 168
        jmp eolite_LBB65_116
eolite_LBB65_142:
        lea eax, [r14 - 230]
        add r14d, -216
        test ecx, ecx
        cmovne r14d, eax
        sub r14d, esi
        mov eax, r14d
        cdq
        push 6
        pop rcx
        idiv ecx
        mov ebx, eax
        mov edi, r12d
        mov esi, r9d
        mov edx, eax
        mov ecx, r15d
        mov r14, r8
        mov r13d, r9d
        call small
        cmp dword[rbp - 88], 0
        je eolite_LBB65_144
        mov esi, r13d
        or r12d, 1
        mov edi, r12d
        mov edx, ebx
        mov ecx, r15d
        mov r8, r14
        call small
eolite_LBB65_144:
        mov r12, qword[rbp - 192]
        mov r14b, byte[r12]
        test r14b, 2
        jne eolite_LBB65_153
        mov rax, qword[rbp - 144]
        mov rcx, qword[rbp - 96]
        add rax, rcx
        add rax, 16
        mov rbx, qword[rax]
        mov rdi, rbx
        call extension
        mov edi, dword[client_width]
        mov ecx, -153
        add edi, ecx
        cmp rax, rbx
        lea rcx, [eolite_L_str_129]
        cmove rax, rcx
        test r14b, 1
        lea rcx, [eolite_L_str_128]
        cmovne rax, rcx
        mov esi, dword[rbp - 112]
        push 10
        pop rdx
        mov ecx, r15d
        mov r8, rax
        call small
        test byte[r12], 1
        jne eolite_LBB65_153
        mov rax, qword[rbp - 184]
        mov rsi, qword[rax]
        xor ebx, ebx
eolite_LBB65_147:
        cmp rsi, 100000
        jb eolite_LBB65_150
        cmp ebx, 5
        ja eolite_LBB65_150
        shr rsi, 10
        inc rbx
        jmp eolite_LBB65_147
eolite_LBB65_150:
        lea rdi, [rbp - 592]
        call decimal
        xor eax, eax
eolite_LBB65_151:
        mov ecx, eax
        inc eax
        cmp byte[rbp + rcx - 592], 0
        jne eolite_LBB65_151
        lea rdx, [eolite_L_str_153]
        mov dl, byte[rbx + rdx]
        mov byte[rbp + rcx - 592], dl
        mov eax, eax
        mov byte[rbp + rax - 592], 0
        mov edi, dword[client_width]
        add edi, -80
        mov esi, dword[rbp - 112]
        push 10
        pop rdx
        mov ecx, r15d
        lea r8, [rbp - 592]
        call small
eolite_LBB65_153:
        mov r14, qword[rbp - 152]
        inc r14
        mov rsi, qword[panes]
        jmp eolite_LBB65_83
eolite_LBB65_154:
        push 57
        pop rbx
        push 1
        pop r14
eolite_LBB65_155:
        cmp r14d, 3
        je eolite_LBB65_157
        mov edi, r14d
        call field_edge
        mov edi, eax
        mov ecx, dword[client_height]
        add ecx, -75
        mov eax, ecx
        cdq
        idiv dword[row_height]
        sub ecx, edx
        mov r8d, dword[colors.10]
        mov esi, ebx
        push 1
        pop rdx
        call kfm_box
        inc r14d
        jmp eolite_LBB65_155
eolite_LBB65_157:
        mov rdi, qword[panes]
        call pane_track
        mov r14, rax
        mov r15, rdx
        mov ecx, dword[client_height]
        add ecx, -75
        mov eax, ecx
        cdq
        idiv dword[row_height]
        sub ecx, edx
        mov r8d, dword[colors.11]
        push 57
        pop rsi
        push 14
        pop rbx
        mov edi, dword[rbp - 124]
        mov edx, ebx
        call kfm_box
        mov rax, qword[rbp - 136]
        lea edi, [rax - 15]
        mov rsi, r15
        shr rsi, 32
        add esi, 57
        mov r8d, 13421772
        test r15d, r15d
        je eolite_LBB65_159
        mov r8d, dword[colors.3]
eolite_LBB65_159:
        push 12
        pop rdx
        mov ecx, r14d
        call kfm_box
        mov rax, qword[panes]
        cmp dword[rax + 4120], 0
        je eolite_LBB65_161
        lea r8, [eolite_L_str_130]
        jmp eolite_LBB65_164
eolite_LBB65_161:
        cmp dword[rax + 4124], 0
        je eolite_LBB65_163
        lea r8, [eolite_L_str_131]
        jmp eolite_LBB65_164
eolite_LBB65_163:
        mov r8, qword[status]
        test r8, r8
        je eolite_LBB65_206
eolite_LBB65_164:
        mov esi, dword[client_height]
        add esi, -13
        mov eax, dword[client_width]
        add eax, -12
        cdq
        push 6
        pop rdi
        idiv edi
        mov edx, eax
        mov ecx, 10158080
eolite_LBB65_165:
        call small
eolite_LBB65_166:
        mov ecx, dword[client_height]
        mov edx, dword[client_width]
        lea eax, [rcx - 2]
        imul eax, edx
        add eax, -3
        mov r11, rdx
        lea edx, [rdx + 2*rdx]
        xor esi, esi
        mov rdi, 33924950251325647
eolite_LBB65_167:
        cmp esi, 3
        je eolite_LBB65_172
        mov r8d, esi
        xor r8d, 3
        mov r9, qword[frame]
        mov r10d, eax
eolite_LBB65_169:
        sub r8, 1
        jb eolite_LBB65_171
        movsxd r10, r10d
        mov qword[r9 + 4*r10 - 4], rdi
        add r10d, -3
        jmp eolite_LBB65_169
eolite_LBB65_171:
        inc esi
        sub eax, edx
        jmp eolite_LBB65_167
eolite_LBB65_172:
        mov eax, dword[dialog]
        cmp eax, 100
        jne eolite_LBB65_191
        mov rax, r11
        add eax, -544
        cdq
        idiv r13d
        mov r14d, eax
        add ecx, -274
        mov eax, ecx
        cdq
        idiv r13d
        mov ebx, eax
        mov edi, r14d
        mov esi, eax
        mov edx, 544
        mov ecx, 274
        mov r8d, 2505548
        call kfm_box
        lea edi, [r14 + 16]
        lea esi, [rbx + 8]
        lea rcx, [eolite_L_str_158]
        mov dword[rbp - 64], edi
        mov edx, 11397364
        call kfm_text
        mov qword[rbp - 96], rbx
        lea r12d, [rbx + 32]
        lea eax, [r14 + 22]
        mov dword[rbp - 88], eax
        lea eax, [r14 + 390]
        mov dword[rbp - 104], eax
        lea eax, [r14 + 420]
        mov dword[rbp - 80], eax
        mov qword[rbp - 120], r14
        lea eax, [r14 + 20]
        mov qword[rbp - 56], rax
        lea r13, [reltable.paint.318]
        xor r15d, r15d
        push 21
        pop r14
eolite_LBB65_174:
        cmp r15, 9
        je eolite_LBB65_197
        mov eax, dword[choice]
        cmp r15, rax
        jne eolite_LBB65_177
        mov edi, dword[rbp - 64]
        mov esi, r12d
        mov edx, 512
        mov ecx, r14d
        mov r8d, 3561074
        call kfm_box
eolite_LBB65_177:
        cmp r15, 6
        jne eolite_LBB65_185
        mov qword[rbp - 48], r13
        call caret_column
        mov qword[rbp - 72], rax
        lea rdi, [rbp - 176]
        call selection_columns
        mov r13d, eax
        mov edi, dword[rbp - 64]
        mov esi, r12d
        mov edx, 508
        mov ecx, r14d
        mov r8d, 1582386
        call kfm_box
        cmp dword[choice], 6
        jne eolite_LBB65_181
        test r13d, r13d
        je eolite_LBB65_181
        mov eax, dword[rbp - 176]
        mov rcx, qword[rbp - 56]
        lea edi, [rcx + 8*rax]
        lea edx, [8*r13]
        mov esi, r12d
        mov ecx, r14d
        mov r8d, 3561074
        call kfm_box
eolite_LBB65_181:
        mov esi, dword[view_start]
        lea rax, [prompt]
        add rsi, rax
        lea rbx, [rbp - 592]
        mov rdi, rbx
        push 62
        pop rdx
        call clipped
        lea r14d, [r12 + 3]
        mov rdi, qword[rbp - 56]
        mov esi, r14d
        mov edx, 15330802
        mov rcx, rbx
        call kfm_text
        cmp dword[choice], 6
        jne eolite_LBB65_184
        test r13d, r13d
        jne eolite_LBB65_184
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 72]
        lea edi, [rax + 8*rcx]
        mov esi, r14d
        push 1
        pop rdx
        push 16
        pop rcx
        mov r8d, 11397364
        call kfm_box
eolite_LBB65_184:
        push 21
        pop r14
        mov r13, qword[rbp - 48]
        jmp eolite_LBB65_190
eolite_LBB65_185:
        movsxd rcx, dword[r13]
        lea rax, [reltable.paint.318]
        add rcx, rax
        lea ebx, [r12 + 3]
        mov edi, dword[rbp - 88]
        mov esi, ebx
        mov edx, 15330802
        call kfm_text
        cmp r15, 3
        ja eolite_LBB65_187
        mov eax, dword[pending]
        bt eax, r15d
        lea rcx, [eolite_L_str_159]
        lea rax, [eolite_L_str_160]
        cmovae rcx, rax
        mov edi, dword[rbp - 80]
        mov esi, ebx
        mov edx, 16766604
        jmp eolite_LBB65_189
eolite_LBB65_187:
        cmp r15, 5
        ja eolite_LBB65_190
        cmp r15, 4
        lea rax, [new_height]
        lea rcx, [new_font]
        cmove rax, rcx
        mov esi, dword[rax]
        mov qword[rbp - 48], r13
        lea r13, [rbp - 592]
        mov rdi, r13
        call ft_number
        mov edi, dword[rbp - 104]
        mov esi, ebx
        mov edx, 16766604
        lea rcx, [eolite_L_str_161]
        call kfm_text
        mov edi, dword[rbp - 80]
        mov esi, ebx
        mov edx, 11397364
        mov rcx, r13
        mov r13, qword[rbp - 48]
eolite_LBB65_189:
        call kfm_text
eolite_LBB65_190:
        inc r15
        add r13, 4
        add r12d, 22
        jmp eolite_LBB65_174
eolite_LBB65_191:
        lea edx, [rax - 111]
        cmp edx, 1
        ja eolite_LBB65_198
        cmp dword[paste_only], 0
        lea rcx, [files]
        lea rdx, [files+40]
        cmove rdx, rcx
        cmp eax, 111
        lea r12, [burger]
        cmovne r12, rdx
        push 5
        pop r13
        xor ebx, ebx
        push 29
        pop r14
eolite_LBB65_193:
        mov eax, dword[menu_rows]
        cmp rbx, rax
        jae eolite_LBB65_233
        mov eax, dword[menu_row]
        mov r8d, 92572
        cmp rbx, rax
        je eolite_LBB65_196
        mov r8d, dword[colors.1]
eolite_LBB65_196:
        mov eax, dword[menu_top]
        lea r15d, [rax + r13]
        lea esi, [rax + r13]
        add esi, -5
        mov edi, dword[menu_left]
        mov edx, 196
        push 20
        pop rcx
        call kfm_box
        mov edi, dword[menu_left]
        add edi, 8
        mov eax, dword[menu_row]
        cmp rbx, rax
        lea rax, [colors.2]
        lea rcx, [colors.1]
        cmove rax, rcx
        mov ecx, dword[rax]
        mov r8, qword[r12 + 8*rbx]
        mov esi, r15d
        mov edx, r14d
        call small
        inc rbx
        add r13d, 20
        jmp eolite_LBB65_193
eolite_LBB65_197:
        mov r12, qword[rbp - 120]
        lea edi, [r12 + 216]
        mov r15, qword[rbp - 96]
        lea ebx, [r15 + 236]
        push 26
        pop r14
        mov esi, ebx
        mov edx, 148
        mov ecx, r14d
        mov r8d, 3561074
        call kfm_box
        lea edi, [r12 + 382]
        mov esi, ebx
        mov edx, 146
        mov ecx, r14d
        mov r8d, 3561074
        call kfm_box
        lea edi, [r12 + 228]
        lea ebx, [r15 + 241]
        lea rcx, [eolite_L_str_162]
        mov esi, ebx
        mov edx, 15330802
        call kfm_text
        add r12d, 394
        lea rcx, [eolite_L_str_163]
        mov edi, r12d
        mov esi, ebx
        mov edx, 15330802
        call kfm_text
        mov rax, qword[edit_error]
        cmp dword[choice], 6
        lea rcx, [eolite_L_str_164]
        lea r8, [eolite_L_str_165]
        cmove r8, rcx
        test rax, rax
        cmovne r8, rax
        add r15d, 244
        push 32
        pop rdx
        mov edi, dword[rbp - 64]
        mov esi, r15d
        mov ecx, 11320525
        call small
        jmp eolite_LBB65_233
eolite_LBB65_198:
        test eax, eax
        je eolite_LBB65_233
        cmp eax, 101
        je eolite_LBB65_214
        cmp eax, 113
        je eolite_LBB65_202
        cmp eax, 110
        jne eolite_LBB65_220
eolite_LBB65_202:
        mov rax, r11
        add eax, -544
        cdq
        idiv r13d
        mov edi, eax
        add ecx, -192
        mov eax, ecx
        cdq
        idiv r13d
        mov esi, eax
        mov edx, 544
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        cmp dword[dialog], 113
        jne eolite_LBB65_218
        lea rcx, [eolite_L_str_154]
        push 18
        pop rbx
        push 30
        pop rsi
        mov edi, ebx
        mov edx, 11397364
        call dialog_text
        lea rcx, [eolite_L_str_155]
        push 64
        pop rsi
        mov edi, ebx
        mov edx, 15330802
        call dialog_text
        lea rcx, [eolite_L_str_14]
        push 110
eolite_LBB65_204:
        pop rsi
        mov edi, ebx
        jmp eolite_LBB65_231
eolite_LBB65_206:
        mov ecx, dword[rax + 4096]
        imul rcx, rcx, 24
        xor edx, edx
        xor esi, esi
        xor r14d, r14d
eolite_LBB65_207:
        cmp rcx, rdx
        je eolite_LBB65_212
        mov dil, byte[rax + rdx + 4156]
        test dil, 1
        jne eolite_LBB65_210
        inc r14d
        jmp eolite_LBB65_211
eolite_LBB65_210:
        and dil, 2
        cmp dil, 1
        adc esi, 0
eolite_LBB65_211:
        add rdx, 24
        jmp eolite_LBB65_207
eolite_LBB65_212:
        lea r15, [rbp - 592]
        mov rdi, r15
        call ft_number
        lea rsi, [eolite_L_str_132]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, r14d
        call ft_number
        lea rsi, [eolite_L_str_133]
        mov rdi, rax
        call ft_append
        mov esi, dword[client_height]
        add esi, -13
        mov ecx, dword[colors.2]
        push 6
        pop rdi
        push 45
        pop rdx
        mov r8, r15
        call small
        mov rdi, qword[panes]
        call marked_count
        test eax, eax
        je eolite_LBB65_166
        lea r14, [rbp - 592]
        mov rdi, r14
        mov esi, eax
        call ft_number
        lea rsi, [eolite_L_str_134]
        mov rdi, rax
        call ft_append
        mov r15d, dword[client_width]
        push 80
        pop rsi
        mov rdi, r14
        call ft_length
        imul eax, eax, -6
        lea edi, [r15 + rax]
        add edi, -6
        mov esi, dword[client_height]
        add esi, -13
        mov ecx, dword[colors.2]
        push 16
        pop rdx
        mov r8, r14
        jmp eolite_LBB65_165
eolite_LBB65_214:
        lea eax, [r11 - 278]
        mov dword[rbp - 48], eax
        mov eax, dword[first_parent]
        add r11d, -290
        mov qword[rbp - 64], r11
        lea rcx, [ends]
        lea r15, [rcx + 4*rax]
        imul ebx, eax, 20
        add ebx, 37
        mov r12, rax
eolite_LBB65_215:
        mov ecx, dword[parents]
        cmp r12, rcx
        jae eolite_LBB65_233
        lea ecx, [rax + 8]
        cmp r12, rcx
        jae eolite_LBB65_233
        imul eax, eax, -20
        lea r13d, [rbx + rax]
        lea esi, [rbx + rax]
        add esi, -6
        mov eax, dword[choice]
        xor r8d, r8d
        cmp r12, rax
        sete r8b
        mov edi, 246
        mov edx, dword[rbp - 48]
        push 20
        pop rcx
        call box_button
        mov esi, dword[r15]
        inc esi
        mov eax, dword[active]
        imul rdx, rax, 790576
        add rdx, qword[panes]
        lea r14, [draw_popup.ancestor]
        mov rdi, r14
        call copy_text
        mov edi, 252
        mov esi, r13d
        mov rdx, qword[rbp - 64]
        xor ecx, ecx
        mov r8, r14
        call panel_path
        inc r12
        mov eax, dword[first_parent]
        add r15, 4
        add ebx, 20
        jmp eolite_LBB65_215
eolite_LBB65_218:
        call caret_column
        mov ebx, eax
        lea rdi, [rbp - 176]
        call selection_columns
        mov r15d, eax
        lea rcx, [eolite_L_str_156]
        push 16
        pop rdi
        mov esi, edi
        mov edx, 11397364
        call dialog_text
        mov r12d, -544
        mov eax, dword[client_width]
        add eax, r12d
        cdq
        idiv r13d
        lea edi, [rax + 16]
        mov r14d, -192
        mov eax, dword[client_height]
        add eax, r14d
        cdq
        idiv r13d
        lea esi, [rax + 44]
        push 22
        pop rcx
        mov edx, 508
        mov r8d, 1582386
        call kfm_box
        test r15d, r15d
        je eolite_LBB65_228
        add r12d, dword[client_width]
        mov eax, r12d
        cdq
        idiv r13d
        mov ecx, dword[rbp - 176]
        lea edi, [rax + 8*rcx]
        add edi, 20
        add r14d, dword[client_height]
        mov eax, r14d
        cdq
        idiv r13d
        lea esi, [rax + 44]
        shl r15d, 3
        push 22
        pop rcx
        mov edx, r15d
        mov r8d, 3561074
        call kfm_box
        mov eax, dword[view_start]
        lea rsi, [prompt]
        add rsi, rax
        lea rbx, [rbp - 592]
        push 62
        pop rdx
        mov rdi, rbx
        call clipped
        push 20
        pop rdi
        push 47
        pop rsi
        mov edx, 15330802
        mov rcx, rbx
        call dialog_text
        jmp eolite_LBB65_229
eolite_LBB65_220:
        mov rax, r11
        add eax, -544
        cdq
        idiv r13d
        mov edi, eax
        add ecx, -192
        mov eax, ecx
        cdq
        idiv r13d
        mov esi, eax
        mov edx, 544
        mov ecx, 176
        mov r8d, 2505548
        call kfm_box
        mov r15d, dword[dialog]
        cmp r15d, 14
        je eolite_LBB65_275
        cmp r15d, 2
        je eolite_LBB65_234
        cmp r15d, 8
        je eolite_LBB65_250
        cmp r15d, 9
        je eolite_LBB65_249
        cmp r15d, 1
        jne eolite_LBB65_269
        xor r15d, r15d
        lea r12, [reltable.paint.319]
        push 16
        pop r14
eolite_LBB65_226:
        cmp r15, 32
        je eolite_LBB65_233
        movsxd rcx, dword[r15 + r12]
        add rcx, r12
        mov edi, r14d
        mov esi, ebx
        mov edx, 15330802
        call dialog_text
        add r15, 4
        add ebx, 20
        jmp eolite_LBB65_226
eolite_LBB65_228:
        mov eax, dword[view_start]
        lea rsi, [prompt]
        add rsi, rax
        lea r15, [rbp - 592]
        push 62
        pop rdx
        mov rdi, r15
        call clipped
        push 20
        pop rdi
        push 47
        pop rsi
        mov edx, 15330802
        mov rcx, r15
        call dialog_text
        add r12d, dword[client_width]
        mov eax, r12d
        cdq
        idiv r13d
        lea edi, [rax + 8*rbx]
        add edi, 20
        add r14d, dword[client_height]
        mov eax, r14d
        cdq
        idiv r13d
        lea esi, [rax + 47]
        push 1
        pop rdx
        push 16
        pop rcx
        mov r8d, 11397364
        call kfm_box
eolite_LBB65_229:
        mov rax, qword[edit_error]
        test rax, rax
        lea rcx, [eolite_L_str_157]
        cmovne rcx, rax
        push 16
        pop rdi
        push 100
eolite_LBB65_230:
        pop rsi
eolite_LBB65_231:
        mov edx, 11320525
eolite_LBB65_232:
        call dialog_text
eolite_LBB65_233:
        mov edi, dword[client_width]
        mov esi, dword[client_height]
        call present
        add rsp, 552
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB65_234:
        cmp dword[dialog_pane], 0
        lea rax, [eolite_L_str_198]
        lea rcx, [eolite_L_str_197]
        cmove rcx, rax
        push 16
        pop rdi
        push 14
        pop rsi
        mov edx, 11397364
        call dialog_text
        xor r14d, r14d
        lea r15, [rbp - 592]
        push 28
        pop r13
        xor eax, eax
        push 41
        pop rbx
eolite_LBB65_235:
        cmp r14, 53
        ja eolite_LBB65_247
        cmp ebx, 161
        jge eolite_LBB65_247
        mov rcx, qword[disk_choices]
        bt rcx, r14
        jae eolite_LBB65_241
        lea r12d, [rax + 1]
        cmp eax, dword[volume_scroll]
        jb eolite_LBB65_246
        mov rdi, r15
        cmp r14, 47
        ja eolite_LBB65_242
        mov esi, r14d
        call volume_path
        jmp eolite_LBB65_243
eolite_LBB65_241:
        mov r12d, eax
        jmp eolite_LBB65_246
eolite_LBB65_242:
        push 16
        pop rsi
        lea rdx, [eolite_L_str_199]
        call copy_text
        movzx eax, byte[rbp - 578]
        add eax, r14d
        add al, -48
        mov byte[rbp - 578], al
eolite_LBB65_243:
        mov eax, dword[volume_choice]
        cmp r14, rax
        jne eolite_LBB65_245
        mov eax, dword[client_width]
        mov ecx, -544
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
eolite_LBB65_245:
        lea esi, [rbx + 3]
        mov edi, r13d
        mov edx, 15330802
        mov rcx, r15
        call dialog_text
        add ebx, 24
eolite_LBB65_246:
        inc r14
        mov eax, r12d
        jmp eolite_LBB65_235
eolite_LBB65_247:
        mov edi, dword[volume_choice]
        call optical_drive
        test eax, eax
        js eolite_LBB65_233
        lea rcx, [eolite_L_str_200]
        push 41
        pop rsi
        mov edi, 188
        jmp eolite_LBB65_231
eolite_LBB65_249:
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
        lea r14, [rbp - 592]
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
        lea rcx, [eolite_L_str_195]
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
        lea rcx, [eolite_L_str_196]
        mov edi, ebx
        mov esi, 144
        jmp eolite_LBB65_231
eolite_LBB65_250:
        lea rsi, [info_path]
        lea rbx, [rbp - 592]
        push 66
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [eolite_L_str_212]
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
        lea rcx, [eolite_L_str_213]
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
        lea rcx, [eolite_L_str_214]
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
        lea rcx, [eolite_L_str_215]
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
        cmp dword[info+4], 0
        jne eolite_LBB65_280
        mov eax, -544
        add eax, dword[client_width]
        cdq
        idiv r13d
        mov edi, eax
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv r13d
        lea esi, [rax + 176]
        push 64
        pop rcx
        mov edx, 544
        mov r8d, 2505548
        call kfm_box
        mov ebx, 176
        lea r12, [rbp - 176]
        xor r13d, r13d
eolite_LBB65_252:
        cmp r13, 12
        je eolite_LBB65_278
        mov rdi, r12
        mov dword[rbp - 48], ebx
        lea rax, [property_record]
        mov r15d, dword[r13 + rax + 4]
        mov ebx, r15d
        shr ebx, 16
        cmp r13, 4
        movzx r8d, r15w
        cmove ebx, r8d
        xor eax, eax
        test r13, r13
        movzx r14d, byte[property_record+10]
        cmovne r14d, eax
        mov esi, ebx
        shr esi, 9
        add esi, 1980
        test bx, 1536
        jne eolite_LBB65_256
        mov eax, esi
        xor edx, edx
        mov cx, 100
        div cx
        mov al, 1
        test dx, dx
        jne eolite_LBB65_256
        mov eax, esi
        xor edx, edx
        mov cx, 400
        div cx
        test dx, dx
        sete al
eolite_LBB65_256:
        mov r12d, ebx
        and r12d, 31
        je eolite_LBB65_259
        shr ebx, 5
        and ebx, 15
        lea ecx, [rbx - 1]
        cmp ecx, 11
        ja eolite_LBB65_259
        mov ecx, ecx
        lea rdx, [property_timestamp.days]
        movzx ecx, byte[rcx + rdx]
        cmp ebx, 2
        sete dl
        and dl, al
        movzx eax, dl
        add eax, ecx
        cmp r12d, eax
        jbe eolite_LBB65_261
eolite_LBB65_259:
        mov r12, rdi
        lea rsi, [eolite_L_str_233]
        call ft_append
        mov ebx, dword[rbp - 48]
eolite_LBB65_260:
        lea rax, [reltable.paint.321]
        movsxd rcx, dword[r13 + rax]
        add rcx, rax
        push 16
        pop rdi
        mov esi, ebx
        mov edx, 11320525
        call dialog_text
        push 116
        pop rdi
        mov esi, ebx
        mov edx, 15330802
        mov rcx, r12
        call dialog_text
        add r13, 4
        add ebx, 18
        jmp eolite_LBB65_252
eolite_LBB65_261:
        mov ecx, r15d
        shr ecx, 5
        and ecx, 63
        lea eax, [r8 + r8]
        and eax, 62
        cmp r13, 4
        je eolite_LBB65_266
        cmp r14d, 199
        ja eolite_LBB65_259
        cmp eax, 59
        ja eolite_LBB65_259
        cmp r8d, 49151
        ja eolite_LBB65_259
        cmp ecx, 60
        jae eolite_LBB65_259
eolite_LBB65_266:
        mov dword[rbp - 72], ecx
        mov dword[rbp - 56], eax
        mov qword[rbp - 64], r8
        call ft_number
        mov rcx, rax
        lea eax, [rbx - 10]
        cmp ebx, 10
        setae sil
        movzx edi, al
        cmovb edi, ebx
        movzx eax, r12b
        lea r12, [rbp - 176]
        mov dl, 10
        div dl
        or sil, 48
        or dil, 48
        movzx edx, ah
        or al, 48
        or dl, 48
        mov r8b, 45
        mov byte[rcx], r8b
        mov byte[rcx + 1], sil
        mov byte[rcx + 2], dil
        mov byte[rcx + 3], r8b
        mov byte[rcx + 4], al
        mov byte[rcx + 5], dl
        mov byte[rcx + 6], 0
        cmp r13, 4
        mov ebx, dword[rbp - 48]
        je eolite_LBB65_260
        mov rdi, qword[rbp - 64]
        shr edi, 11
        mov byte[rcx + 6], 32
        mov eax, r15d
        xor edx, edx
        mov si, 20480
        div si
        or al, 48
        mov byte[rcx + 7], al
        movzx eax, dil
        mov sil, 10
        div sil
        movzx eax, ah
        or al, 48
        mov byte[rcx + 8], al
        mov dil, 58
        mov byte[rcx + 9], dil
        movzx eax, byte[rbp - 72]
        div sil
        movzx edx, ah
        or al, 48
        mov byte[rcx + 10], al
        or dl, 48
        mov byte[rcx + 11], dl
        mov byte[rcx + 12], dil
        movzx eax, r14b
        mov dl, 100
        div dl
        movzx edx, ah
        add al, byte[rbp - 56]
        movzx eax, al
        div sil
        movzx esi, ah
        or al, 48
        mov byte[rcx + 13], al
        or sil, 48
        mov byte[rcx + 14], sil
        mov byte[rcx + 15], 0
        test dl, dl
        je eolite_LBB65_260
        mov byte[rcx + 15], 46
        movzx eax, dl
        mov dl, 10
        div dl
        movzx edx, ah
        or al, 48
        mov byte[rcx + 16], al
        or dl, 48
        mov byte[rcx + 17], dl
        mov byte[rcx + 18], 0
        jmp eolite_LBB65_260
eolite_LBB65_269:
        call name_dialog
        test eax, eax
        je eolite_LBB65_298
        call caret_column
        mov r14d, eax
        mov eax, dword[view_start]
        lea rsi, [prompt]
        add rsi, rax
        lea rdi, [rbp - 592]
        push 62
        pop rdx
        call clipped
        cmp r15d, 10
        je eolite_LBB65_316
        cmp r15d, 11
        je eolite_LBB65_317
        cmp r15d, 12
        je eolite_LBB65_318
        cmp r15d, 13
        jne eolite_LBB65_319
        mov eax, dword[active]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        call marked_count
        lea rcx, [eolite_L_str_236]
        jmp eolite_LBB65_320
eolite_LBB65_275:
        cmp dword[batch+12], 0
        je eolite_LBB65_299
        mov eax, dword[batch]
        cmp eax, 5
        jne eolite_LBB65_300
        lea rsi, [eolite_L_str_35]
        jmp eolite_LBB65_301
eolite_LBB65_278:
        cmp byte[attrs.6], 0
        push 2
        pop r13
        jne eolite_LBB65_280
        mov eax, -544
        add eax, dword[client_width]
        cdq
        idiv r13d
        lea edi, [rax + 320]
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv r13d
        lea esi, [rax + 174]
        push 24
        pop rcx
        mov edx, 208
        mov r8d, 3561074
        call kfm_box
        lea rcx, [eolite_L_str_232]
        mov edi, 326
        mov esi, 178
        mov edx, 15330802
        call dialog_text
eolite_LBB65_280:
        cmp byte[attrs.6], 0
        jne eolite_LBB65_283
        mov eax, -544
        add eax, dword[client_width]
        cdq
        idiv r13d
        lea edi, [rax + 320]
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv r13d
        lea esi, [rax + 10]
        push 24
        pop rcx
        mov edx, 208
        mov r8d, 3561074
        call kfm_box
        cmp dword[info+4], 0
        lea rax, [eolite_L_str_221]
        lea rcx, [eolite_L_str_220]
        cmove rcx, rax
        push 14
        pop rsi
        mov edi, 326
        mov edx, 15330802
        call dialog_text
        mov rcx, qword[property_copy_notice]
        test rcx, rcx
        je eolite_LBB65_283
        push 14
        pop rsi
        mov edi, 208
        mov edx, 11320525
        call dialog_text
eolite_LBB65_283:
        lea r13, [reltable.paint.320]
        xor ebx, ebx
        lea r12, [eolite_L_str_222]
        mov r14, r13
eolite_LBB65_284:
        mov eax, dword[attrs.5]
        add eax, 3
        cmp rbx, rax
        jae eolite_LBB65_294
        push 1
        pop rax
        mov ecx, ebx
        shl eax, cl
        mov esi, dword[attrs.3]
        mov ecx, esi
        not ecx
        and ecx, dword[attrs.2]
        bt ecx, ebx
        mov rcx, r12
        jb eolite_LBB65_291
        cmp rbx, 3
        jne eolite_LBB65_288
        mov edx, dword[attrs.4]
        jmp eolite_LBB65_289
eolite_LBB65_288:
        mov edx, dword[attrs.0]
        and edx, eax
eolite_LBB65_289:
        lea rcx, [eolite_L_str_160]
        test edx, edx
        je eolite_LBB65_291
        lea rcx, [eolite_L_str_159]
eolite_LBB65_291:
        mov edx, 11397364
        test esi, eax
        je eolite_LBB65_293
        mov edx, 16766604
eolite_LBB65_293:
        mov edi, 320
        mov r15d, dword[rbp - 108]
        mov esi, r15d
        call dialog_text
        movsxd rcx, dword[r14]
        add rcx, r13
        mov edi, 352
        mov esi, r15d
        mov edx, 15330802
        call dialog_text
        inc rbx
        add r14, 4
        add r15d, 18
        mov dword[rbp - 108], r15d
        jmp eolite_LBB65_284
eolite_LBB65_294:
        cmp byte[attrs.6], 0
        je eolite_LBB65_296
        lea rcx, [eolite_L_str_223]
        push 16
        pop rdi
        mov esi, 140
        mov edx, 11320525
        call dialog_text
        push 2
        pop rbx
        jmp eolite_LBB65_312
eolite_LBB65_296:
        cmp dword[info], 0
        push 2
        pop rbx
        je eolite_LBB65_308
        lea rcx, [eolite_L_str_224]
        push 16
        pop rdi
        mov esi, 140
        mov edx, 11320525
        jmp eolite_LBB65_310
eolite_LBB65_298:
        cmp r15d, 6
        lea rax, [eolite_L_str_202]
        lea rdx, [eolite_L_str_203]
        cmove rdx, rax
        cmp r15d, 5
        lea rcx, [eolite_L_str_201]
        cmovne rcx, rdx
        push 16
        pop rbx
        push 20
        pop rsi
        mov edi, ebx
        mov edx, 11397364
        call dialog_text
        lea rcx, [eolite_L_str_196]
        push 68
        jmp eolite_LBB65_204
eolite_LBB65_299:
        lea rsi, [eolite_L_str_31]
        jmp eolite_LBB65_301
eolite_LBB65_300:
        cmp eax, 6
        lea rax, [eolite_L_str_34]
        lea rsi, [eolite_L_str_33]
        cmove rsi, rax
eolite_LBB65_301:
        lea rbx, [rbp - 592]
        mov rdi, rbx
        call ft_append
        lea rsi, [eolite_L_str_36]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+8]
        inc esi
        mov rdi, rax
        call ft_number
        lea rsi, [eolite_L_str_107]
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
        je eolite_LBB65_304
        call progress_name
        lea rdi, [batch+32]
        mov rsi, rax
        call compare_text
        test eax, eax
        je eolite_LBB65_304
        lea rsi, [batch+32]
        push 62
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [eolite_L_str_42]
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
eolite_LBB65_304:
        mov r14d, -544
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
        mov edx, 512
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
        mov eax, dword[batch+8]
        shl eax, 9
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
        je eolite_LBB65_306
        lea rcx, [eolite_L_str_189]
        push 16
        pop rdi
        push 126
        jmp eolite_LBB65_230
eolite_LBB65_306:
        cmp dword[batch+4156], 0
        je eolite_LBB65_313
        mov rsi, qword[batch+4144]
        lea rbx, [rbp - 592]
        mov rdi, rbx
        call decimal
        push 24
        pop rsi
        mov rdi, rbx
        call ft_length
        mov eax, eax
        lea rdi, [rax + rbp]
        add rdi, -592
        cmp dword[batch], 7
        lea rax, [eolite_L_str_190]
        lea rsi, [eolite_L_str_191]
        cmove rsi, rax
        call ft_append
        push 16
        pop rdi
        push 126
        pop rsi
        mov edx, 11320525
        mov rcx, rbx
        jmp eolite_LBB65_232
eolite_LBB65_308:
        cmp dword[totals+24], 0
        je eolite_LBB65_311
        lea rcx, [eolite_L_str_225]
        push 16
        pop rdi
        mov esi, 140
        mov edx, 16766604
eolite_LBB65_310:
        call dialog_text
eolite_LBB65_311:
        mov eax, -544
        add eax, dword[client_width]
        cdq
        idiv ebx
        lea edi, [rax + 308]
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ebx
        lea esi, [rax + 136]
        push 112
        pop rdx
        push 24
        pop rcx
        mov r8d, 3561074
        call kfm_box
        cmp dword[attrs.3], 0
        lea rax, [eolite_L_str_227]
        lea rcx, [eolite_L_str_226]
        cmove rcx, rax
        mov edi, 312
        mov esi, 140
        mov edx, 15330802
        call dialog_text
eolite_LBB65_312:
        mov eax, -544
        add eax, dword[client_width]
        cdq
        idiv ebx
        lea edi, [rax + 426]
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv ebx
        lea esi, [rax + 136]
        push 106
        pop rdx
        push 24
        pop rcx
        mov r8d, 3561074
        call kfm_box
        lea rax, [eolite_L_str_228]
        lea rcx, [eolite_L_str_77]
        cmp byte[attrs.6], 0
        cmovne rcx, rax
        mov edi, 430
        mov esi, 140
        jmp eolite_LBB65_328
eolite_LBB65_313:
        cmp qword[batch+4168], 0
        je eolite_LBB65_329
        cmp dword[batch+4128], 0
        je eolite_LBB65_330
        mov eax, dword[batch+4136]
        add rax, qword[transfer]
        jmp eolite_LBB65_331
eolite_LBB65_316:
        lea rcx, [eolite_L_str_237]
        jmp eolite_LBB65_320
eolite_LBB65_317:
        lea rcx, [eolite_L_str_201]
        jmp eolite_LBB65_320
eolite_LBB65_318:
        lea rcx, [eolite_L_str_202]
        jmp eolite_LBB65_320
eolite_LBB65_319:
        cmp r15d, 4
        lea rax, [eolite_L_str_238]
        lea rcx, [eolite_L_str_239]
        cmove rcx, rax
eolite_LBB65_320:
        add r15d, -14
        cmp r15d, -3
        push 20
        pop rsi
        cmovb esi, ebx
        push 16
        pop rdi
        mov edx, 11397364
        call dialog_text
        mov r15d, -544
        mov eax, dword[client_width]
        add eax, r15d
        cdq
        idiv r13d
        lea edi, [rax + 16]
        mov ebx, -192
        mov eax, dword[client_height]
        add eax, ebx
        cdq
        idiv r13d
        lea esi, [rax + 44]
        push 22
        pop rcx
        mov edx, 508
        mov r8d, 1582386
        call kfm_box
        lea rdi, [rbp - 176]
        call selection_columns
        test eax, eax
        je eolite_LBB65_322
        mov r8d, eax
        add r15d, dword[client_width]
        mov eax, r15d
        cdq
        idiv r13d
        mov ecx, dword[rbp - 176]
        lea edi, [rax + 8*rcx]
        add edi, 20
        add ebx, dword[client_height]
        mov eax, ebx
        cdq
        idiv r13d
        lea esi, [rax + 44]
        shl r8d, 3
        push 22
        pop rcx
        mov edx, r8d
        mov r8d, 3561074
        call kfm_box
eolite_LBB65_322:
        push 20
        pop rdi
        push 47
        pop rsi
        lea rcx, [rbp - 592]
        mov edx, 15330802
        call dialog_text
        mov eax, dword[anchor]
        cmp eax, dword[caret]
        jne eolite_LBB65_324
        mov eax, -544
        add eax, dword[client_width]
        cdq
        idiv r13d
        lea edi, [rax + 8*r14]
        add edi, 20
        mov eax, -192
        add eax, dword[client_height]
        cdq
        idiv r13d
        lea esi, [rax + 47]
        push 1
        pop rdx
        push 16
        pop rcx
        mov r8d, 11397364
        call kfm_box
eolite_LBB65_324:
        mov eax, dword[dialog]
        lea ecx, [rax - 14]
        cmp ecx, -3
        jae eolite_LBB65_326
        lea rcx, [eolite_L_str_243]
        jmp eolite_LBB65_327
eolite_LBB65_326:
        xor ecx, ecx
        cmp eax, 13
        setne cl
        xor ecx, dword[active]
        imul rsi, rcx, 790576
        add rsi, qword[panes]
        lea rbx, [rbp - 592]
        push 49
        pop rdx
        mov rdi, rbx
        call clipped
        lea rcx, [eolite_L_str_240]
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
        lea rax, [eolite_L_str_243]
        lea rcx, [eolite_L_str_242]
        cmovb rcx, rax
eolite_LBB65_327:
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
        mov ebx, -544
        mov eax, dword[client_width]
        add eax, ebx
        cdq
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
        lea edi, [rax + 436]
        add r15d, dword[client_height]
        mov eax, r15d
        cdq
        idiv r13d
        add r14d, eax
        push 90
        pop rdx
        mov esi, r14d
        mov ecx, r12d
        mov r8d, 1582386
        call kfm_box
        lea rcx, [eolite_L_str_244]
        mov edi, 370
        mov esi, 138
        mov edx, 15330802
        call dialog_text
        lea rcx, [eolite_L_str_46]
        mov edi, 457
        mov esi, 138
eolite_LBB65_328:
        mov edx, 15330802
        jmp eolite_LBB65_232
eolite_LBB65_329:
        lea rcx, [eolite_L_str_194]
        push 16
        pop rdi
        push 122
        jmp eolite_LBB65_230
eolite_LBB65_330:
        mov eax, dword[active]
        mov rcx, qword[batch+16]
        mov edx, dword[batch+8]
        mov ecx, dword[rcx + 4*rdx]
        imul rcx, rcx, 24
        imul rax, rax, 790576
        add rax, qword[panes]
        add rax, rcx
        add rax, 4144
eolite_LBB65_331:
        mov rbx, qword[rax]
        mov r15d, -544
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
        mov edx, 512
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
        mov rax, qword[batch+4144]
        shl rax, 9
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
        lea r14, [rbp - 592]
        mov rdi, r14
        call ft_number
        lea rsi, [eolite_L_str_37]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        cmp dword[batch], 6
        lea rcx, [eolite_L_str_192]
        lea rsi, [eolite_L_str_193]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        push 16
        pop rdi
        push 126
        pop rsi
        mov edx, 11320525
        mov rcx, r14
        jmp eolite_LBB65_232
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
        jne eolite_LBB66_2
        xor eax, eax
        cmp rbx, qword[volume_mask]
        je eolite_LBB66_9
eolite_LBB66_2:
        mov eax, dword[dialog]
        cmp eax, 14
        jne eolite_LBB66_4
        push 1
        pop rdi
        call close_stream
        lea rax, [eolite_L_str_245]
        mov qword[status], rax
        mov eax, dword[dialog]
eolite_LBB66_4:
        cmp eax, 8
        jne eolite_LBB66_6
        call stop_info
eolite_LBB66_6:
        mov rax, qword[rbp - 48]
        mov qword[media_generation], rax
        and dword[dialog], 0
        mov qword[volume_mask], rbx
        and qword[last_click], 0
        bsf r12, rbx
        xor r13d, r13d
eolite_LBB66_7:
        cmp r13, 1581152
        je eolite_LBB66_8
        mov r14, qword[panes]
        lea r15, [r14 + r13]
        mov cl, byte[r14 + r13 + 4112]
        push 1
        pop rax
        shl rax, cl
        test rbx, rbx
        je eolite_LBB66_12
        mov esi, r12d
        and rax, rbx
        je eolite_LBB66_15
eolite_LBB66_12:
        mov rdi, r15
        call load_pane
        cmp dword[r14 + r13 + 4120], 0
        je eolite_LBB66_16
        mov eax, dword[r14 + r13 + 4116]
        cmp byte[rax + r15], 0
        je eolite_LBB66_16
        mov esi, dword[r15 + 4112]
eolite_LBB66_15:
        mov rdi, r15
        call set_volume
eolite_LBB66_16:
        add r13, 790576
        jmp eolite_LBB66_7
eolite_LBB66_8:
        push 1
        pop rax
eolite_LBB66_9:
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
        je eolite_LBB67_2
        add dword[r14 + 4100], ecx
        mov dword[r14 + 4104], ebx
        and qword[last_click], 0
        push 1
        pop rax
eolite_LBB67_2:
        pop rbx
        pop r14
        pop rbp
        ret
field_edge:
        push rbp
        mov rbp, rsp
        test edi, edi
        je eolite_LBB68_1
        mov eax, dword[client_width]
        cmp edi, 1
        jne eolite_LBB68_4
        add eax, -157
        jmp eolite_LBB68_5
eolite_LBB68_1:
        mov eax, 192
        jmp eolite_LBB68_5
eolite_LBB68_4:
        lea ecx, [rax - 16]
        add eax, -84
        cmp edi, 2
        cmovne eax, ecx
eolite_LBB68_5:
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
        mov r14d, r8d
        mov ebx, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        mov r8d, dword[colors.3]
        call kfm_box
        inc r13d
        inc r12d
        add r15d, -2
        add ebx, -2
        test r14d, r14d
        lea rax, [colors.4]
        lea rcx, [colors.5]
        cmovne rcx, rax
        mov r8d, dword[rcx]
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, ebx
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
        js eolite_LBB70_58
        mov rax, qword[rbp - 56]
        add eax, 9
        cmp eax, dword[client_height]
        jg eolite_LBB70_58
        mov eax, dword[client_width]
        sub eax, dword[rbp - 44]
        jle eolite_LBB70_58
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
eolite_LBB70_4:
        movzx r13d, byte[r14]
        test r13d, r13d
        je eolite_LBB70_58
        cmp dword[rbp - 48], 0
        jle eolite_LBB70_58
        mov rdi, r14
        call name_cells
        cmp eax, 2
        jne eolite_LBB70_20
        cmp dword[rbp - 48], 1
        je eolite_LBB70_58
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
        je eolite_LBB70_22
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
eolite_LBB70_10:
        cmp r10d, 9
        je eolite_LBB70_21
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
eolite_LBB70_12:
        cmp rcx, rax
        jae eolite_LBB70_14
        movzx edx, word[rsi + 2*rcx]
        rol dx, 8
        movzx edx, dx
        or r11d, edx
        inc rcx
        jmp eolite_LBB70_12
eolite_LBB70_14:
        mov qword[rbp - 80], r8
        mov r13, qword[frame]
        xor r8d, r8d
        mov r14d, r9d
eolite_LBB70_15:
        cmp r8, 192
        je eolite_LBB70_19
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
        je eolite_LBB70_18
        mov eax, r9d
        mov dword[r13 + 4*rax], ebx
eolite_LBB70_18:
        inc r9d
        add r8, 16
        jmp eolite_LBB70_15
eolite_LBB70_19:
        mov r8, qword[rbp - 80]
        add r8, 16
        mov r9d, r14d
        add r9d, dword[rbp - 60]
        jmp eolite_LBB70_10
eolite_LBB70_20:
        dec dword[rbp - 48]
        jmp eolite_LBB70_23
eolite_LBB70_21:
        add dword[rbp - 44], 12
        mov r14, qword[rbp - 72]
        add r14, 3
        jmp eolite_LBB70_4
eolite_LBB70_22:
        add dword[rbp - 44], 6
        mov r13b, byte[r14]
eolite_LBB70_23:
        lea rcx, [r14 + 1]
        movzx eax, r13b
        test al, al
        js eolite_LBB70_25
        mov r14, rcx
        jmp eolite_LBB70_32
eolite_LBB70_25:
        add r13b, 62
        cmp r13b, 30
        jae eolite_LBB70_30
        movzx ecx, byte[rcx]
        mov edx, ecx
        and edx, -64
        cmp edx, 128
        jne eolite_LBB70_30
        and eax, 31
        shl eax, 6
        add r14, 2
        and ecx, 63
        mov edi, ecx
        or edi, eax
        add eax, ecx
        add eax, -1040
        cmp eax, 47
        ja eolite_LBB70_40
        add edi, -912
        jmp eolite_LBB70_29
eolite_LBB70_30:
        mov al, byte[r14 + 1]
        inc r14
        and al, -64
        cmp al, -128
        je eolite_LBB70_30
eolite_LBB70_31:
        push 63
        pop rax
eolite_LBB70_32:
        lea eax, [rax + 8*rax]
        mov ecx, dword[client_width]
        mov rdx, qword[rbp - 56]
        imul edx, ecx
        add edx, dword[rbp - 44]
        xor esi, esi
eolite_LBB70_33:
        cmp rsi, 9
        je eolite_LBB70_57
        lea edi, [rax + rsi]
        mov r8, qword[frame]
        xor r9d, r9d
eolite_LBB70_35:
        cmp r9, 5
        je eolite_LBB70_39
        movzx r10d, byte[r12 + rdi]
        bt r10d, r9d
        jae eolite_LBB70_38
        lea r10d, [rdx + r9]
        movsxd r10, r10d
        mov dword[r8 + 4*r10], ebx
eolite_LBB70_38:
        inc r9
        jmp eolite_LBB70_35
eolite_LBB70_39:
        inc rsi
        add rdx, rcx
        jmp eolite_LBB70_33
eolite_LBB70_40:
        mov eax, edi
        and eax, -16
        cmp eax, 1088
        jne eolite_LBB70_42
        add edi, -864
eolite_LBB70_29:
        mov eax, edi
        jmp eolite_LBB70_32
eolite_LBB70_42:
        cmp edi, 1105
        je eolite_LBB70_44
        cmp edi, 1025
        jne eolite_LBB70_45
eolite_LBB70_44:
        xor eax, eax
        cmp edi, 1025
        sete al
        xor eax, 241
        jmp eolite_LBB70_32
eolite_LBB70_45:
        call compact_unicode_glyph
        test rax, rax
        je eolite_LBB70_31
        mov rdx, rax
        mov esi, dword[client_width]
        mov rdi, qword[rbp - 56]
        imul edi, esi
        add edi, dword[rbp - 44]
        xor r8d, r8d
        xor r9d, r9d
eolite_LBB70_47:
        cmp r9d, 9
        je eolite_LBB70_56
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
        jb eolite_LBB70_50
        or cl, byte[rdx + r10]
eolite_LBB70_50:
        movzx eax, cl
        mov r10, qword[frame]
        xor ecx, ecx
eolite_LBB70_51:
        cmp rcx, 6
        je eolite_LBB70_55
        mov r11d, eax
        shr r11d, cl
        test r11b, 2
        je eolite_LBB70_54
        lea r11d, [rdi + rcx]
        mov dword[r10 + 4*r11], ebx
eolite_LBB70_54:
        inc rcx
        jmp eolite_LBB70_51
eolite_LBB70_55:
        or r8d, eax
        add rdi, rsi
        jmp eolite_LBB70_47
eolite_LBB70_56:
        push 63
        pop rax
        test r8d, r8d
        je eolite_LBB70_32
eolite_LBB70_57:
        add dword[rbp - 44], 6
        jmp eolite_LBB70_4
eolite_LBB70_58:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mix:
        push rbp
        mov rbp, rsp
        mov r8d, edx
        mov r10d, 255
        mov r11d, 255
        sub r11d, edx
        xor r9d, r9d
        xor ecx, ecx
eolite_LBB71_1:
        cmp ecx, 24
        jae eolite_LBB71_2
        mov eax, edi
        shr eax, cl
        and eax, r10d
        mov edx, esi
        shr edx, cl
        imul eax, r8d
        and edx, r10d
        imul edx, r11d
        add eax, edx
        add eax, 127
        xor edx, edx
        div r10d
        shl eax, cl
        or r9d, eax
        add ecx, 8
        jmp eolite_LBB71_1
eolite_LBB71_2:
        mov eax, r9d
        pop rbp
        ret
current:
        push rbp
        mov rbp, rsp
        mov rax, qword[panes]
        mov ecx, dword[active]
        imul rcx, rcx, 790576
        cmp dword[rax + rcx + 4096], 0
        je eolite_LBB72_1
        lea rdx, [rax + rcx]
        mov eax, dword[rax + rcx + 4100]
        imul rax, rax, 24
        add rax, rdx
        add rax, 4144
        jmp eolite_LBB72_3
eolite_LBB72_1:
        xor eax, eax
eolite_LBB72_3:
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
        sub rsp, 4104
        mov r9, r8
        mov ebx, ecx
        mov eax, edx
        mov r14d, esi
        mov r15d, edi
        push 6
        pop rcx
        cdq
        idiv ecx
        mov r12d, eax
        xor r8d, r8d
        test edx, edx
        sete r8b
        lea r13, [rbp - 4144]
        mov rdi, r13
        mov esi, 4096
        mov rdx, r9
        mov ecx, eax
        call path_show_format
        mov edi, r15d
        mov esi, r14d
        mov edx, r12d
        mov ecx, ebx
        mov r8, r13
        call small
        add rsp, 4104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
side_heading:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14d, edi
        push 17
        pop rdi
        push 18
        pop rcx
        mov esi, r14d
        mov edx, 160
        xor r8d, r8d
        call box_button
        add r14d, 5
        mov ecx, dword[colors.2]
        push 25
        pop rdi
        push 20
        pop rdx
        mov esi, r14d
        mov r8, rbx
        pop rbx
        pop r14
        pop rbp
        jmp small
bitmap:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, dword[client_width]
        xor r8d, r8d
        test esi, esi
        cmovle esi, r8d
        test edx, edx
        cmovle edx, r8d
        imul edi, eax
        add edi, 23
eolite_LBB75_1:
        cmp r8d, edx
        je eolite_LBB75_6
        mov r9, qword[frame]
        mov r10, rsi
        mov r11d, edi
eolite_LBB75_3:
        sub r10, 1
        jb eolite_LBB75_4
        movzx ebx, word[rcx]
        movzx r14d, byte[rcx + 2]
        shl r14d, 16
        or r14d, ebx
        movsxd r11, r11d
        mov dword[r9 + 4*r11], r14d
        add rcx, 3
        inc r11d
        jmp eolite_LBB75_3
eolite_LBB75_4:
        inc r8d
        add edi, eax
        jmp eolite_LBB75_1
eolite_LBB75_6:
        pop rbx
        pop r14
        pop rbp
        ret
dialog_text:
        push rbp
        mov rbp, rsp
        mov r8d, edx
        mov eax, -544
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
caret_column:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, dword[view_start]
        mov r13d, dword[caret]
        cmp ebx, r13d
        jbe eolite_LBB77_2
        and dword[view_start], 0
        xor ebx, ebx
eolite_LBB77_2:
        xor r14d, r14d
        lea r12, [prompt]
        mov r15d, ebx
eolite_LBB77_3:
        cmp r15d, r13d
        jae eolite_LBB77_5
        mov edi, r15d
        add rdi, r12
        call name_cells
        add r14d, eax
        mov edi, r15d
        call next_char
        mov r15d, eax
        jmp eolite_LBB77_3
eolite_LBB77_6:
        mov edi, ebx
        add rdi, r12
        call name_cells
        sub r14d, eax
        mov edi, ebx
        call next_char
        mov ebx, eax
        mov dword[view_start], eax
eolite_LBB77_5:
        cmp r14d, 63
        jae eolite_LBB77_6
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
selection_columns:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, dword[view_start]
        mov qword[rbp - 56], rdi
        and dword[rdi], 0
        mov eax, dword[caret]
        mov r13d, dword[anchor]
        cmp eax, r13d
        mov ebx, r13d
        cmova ebx, eax
        cmovb r13d, eax
        xor r15d, r15d
eolite_LBB78_1:
        mov dword[rbp - 44], r15d
eolite_LBB78_2:
        cmp r14d, ebx
        jae eolite_LBB78_6
        mov edi, r14d
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        mov r12d, eax
        add r12d, r15d
        cmp r12d, 62
        ja eolite_LBB78_6
        mov edi, r14d
        call next_char
        mov r14d, eax
        mov r15d, r12d
        cmp eax, r13d
        ja eolite_LBB78_2
        mov rax, qword[rbp - 56]
        mov dword[rax], r12d
        mov r15d, r12d
        jmp eolite_LBB78_1
eolite_LBB78_6:
        sub r15d, dword[rbp - 44]
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
eolite_LBB79_2:
        mov r12b, byte[r15]
        mov r13d, edi
        test r12b, r12b
        je eolite_LBB79_9
        test r14d, r14d
        je eolite_LBB79_9
        mov qword[rbp - 48], rdi
        mov rdi, r15
        call name_cells
        mov rdi, qword[rbp - 48]
        sub r14d, eax
        jb eolite_LBB79_9
        mov byte[rbx + r13], r12b
        lea ecx, [rdi + 1]
        xor eax, eax
eolite_LBB79_6:
        cmp eax, 3
        je eolite_LBB79_1
        mov r8b, byte[r15 + rax + 1]
        mov esi, r8d
        and sil, -64
        cmp sil, -128
        jne eolite_LBB79_1
        lea rsi, [rcx + rax]
        mov esi, esi
        mov byte[rbx + rsi], r8b
        inc rax
        jmp eolite_LBB79_6
eolite_LBB79_1:
        add edi, eax
        inc edi
        add r15, rax
        inc r15
        jmp eolite_LBB79_2
eolite_LBB79_9:
        mov byte[rbx + r13], 0
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
next_char:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov edx, edi
        lea rcx, [prompt]
        cmp byte[rdx + rcx], 0
        je eolite_LBB80_2
eolite_LBB80_1:
        inc eax
        mov dl, byte[rax + rcx]
        and dl, -64
        cmp dl, -128
        je eolite_LBB80_1
eolite_LBB80_2:
        pop rbp
        ret
progress_name:
        cmp dword[batch+4132], 0
        je eolite_LBB81_2
        lea rax, [eolite_L_str_40]
        ret
eolite_LBB81_2:
        cmp dword[batch+4128], 0
        je eolite_LBB81_4
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        add rax, rcx
        add rax, 16
        ret
eolite_LBB81_4:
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
        jb eolite_LBB82_2
        add edi, -48
        mov ebx, edi
        jmp eolite_LBB82_5
eolite_LBB82_2:
        push -1
        pop rbx
        cmp edi, 5
        ja eolite_LBB82_5
        mov edx, edi
        push 12
        pop rdi
        mov esi, 843337046
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 5
        ja eolite_LBB82_5
        mov ecx, dword[optical_drives]
        bt ecx, eax
        cmovb ebx, eax
eolite_LBB82_5:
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
        ja eolite_LBB83_3
        mov eax, 1048
        bt eax, ecx
        jae eolite_LBB83_3
        push 1
        pop rax
        jmp eolite_LBB83_4
eolite_LBB83_3:
        add ecx, -11
        xor eax, eax
        cmp ecx, 3
        setb al
eolite_LBB83_4:
        pop rbp
        ret
refresh_pane:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 4096], 0
        je eolite_LBB84_2
        mov edx, dword[rdi + 4100]
        imul rax, rdx, 24
        mov rsi, qword[rdi + rax + 4160]
        pop rbp
        jmp reload_at
eolite_LBB84_2:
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
eolite_LBB85_1:
        cmp eax, ecx
        je eolite_LBB85_7
        mov edx, eax
        imul rdx, rdx, 24
        mov rdx, qword[r14 + rdx + 4160]
        xor esi, esi
eolite_LBB85_3:
        mov r8d, esi
        mov dil, byte[r8 + r15]
        mov r8b, byte[rdx + r8]
        test dil, dil
        je eolite_LBB85_5
        inc esi
        cmp r8b, dil
        je eolite_LBB85_3
eolite_LBB85_5:
        cmp r8b, dil
        je eolite_LBB85_6
        inc eax
        jmp eolite_LBB85_1
eolite_LBB85_6:
        mov ebx, eax
eolite_LBB85_7:
        mov rdi, r14
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp move_selection
property_key:
        push rbp
        mov rbp, rsp
        mov al, byte[attrs.6]
        cmp edi, 1
        jne eolite_LBB86_2
        lea rcx, [eolite_L_str_246]
        xor edi, edi
        test al, 1
        cmovne rdi, rcx
eolite_LBB86_23:
        pop rbp
        jmp finish_properties
eolite_LBB86_2:
        test al, 1
        je eolite_LBB86_4
eolite_LBB86_3:
        pop rbp
        ret
eolite_LBB86_4:
        cmp edi, 19
        je eolite_LBB86_20
        cmp edi, 23
        je eolite_LBB86_18
        cmp edi, 31
        je eolite_LBB86_11
        cmp edi, 35
        je eolite_LBB86_12
        cmp edi, 49
        je eolite_LBB86_10
        cmp edi, 46
        jne eolite_LBB86_13
eolite_LBB86_10:
        xor eax, eax
        cmp edi, 49
        sete al
        mov edi, eax
        pop rbp
        jmp copy_property_path
eolite_LBB86_11:
        push 4
        jmp eolite_LBB86_21
eolite_LBB86_12:
        push 2
        jmp eolite_LBB86_21
eolite_LBB86_13:
        and edi, 127
        cmp edi, 28
        jne eolite_LBB86_3
        call stop_info
        cmp dword[attrs.3], 0
        je eolite_LBB86_22
        mov byte[attrs.6], 1
        xor eax, eax
        cmp dword[info+4], 0
        jne eolite_LBB86_17
        mov rax, qword[panes]
        mov eax, dword[rax + 4100]
eolite_LBB86_17:
        mov dword[info+8], eax
        mov dword[info], 1
        xorps xmm0, xmm0
        movaps dqword[totals], xmm0
        movaps dqword[totals+16], xmm0
        jmp eolite_LBB86_3
eolite_LBB86_18:
        cmp dword[attrs.5], 0
        je eolite_LBB86_3
        xor byte[attrs.4], 1
        jmp eolite_LBB86_3
eolite_LBB86_20:
        push 1
eolite_LBB86_21:
        pop rdi
        pop rbp
        jmp attributes_toggle
eolite_LBB86_22:
        xor edi, edi
        jmp eolite_LBB86_23
name_shortcut:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp edi, 30
        jne eolite_LBB87_2
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov dword[caret], eax
        and dword[anchor], 0
eolite_LBB87_10:
        and qword[edit_error], 0
eolite_LBB87_11:
        push 1
        pop r14
eolite_LBB87_18:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB87_2:
        mov ebx, edi
        lea eax, [rbx - 45]
        cmp eax, 1
        ja eolite_LBB87_14
        mov eax, dword[caret]
        mov r14d, dword[anchor]
        cmp eax, r14d
        jne eolite_LBB87_5
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov r14d, eax
        xor r15d, r15d
        jmp eolite_LBB87_6
eolite_LBB87_14:
        xor r14d, r14d
        cmp ebx, 47
        jne eolite_LBB87_18
        lea rdi, [name_shortcut.edit_scratch]
        mov esi, 4096
        call text_clip_read
        test rax, rax
        jle eolite_LBB87_16
        lea rdi, [name_shortcut.edit_scratch]
        push 1
        pop r14
        mov esi, eax
        mov edx, r14d
        call replace_text
        jmp eolite_LBB87_18
eolite_LBB87_5:
        mov r15d, r14d
        cmovb r15d, eax
        cmova r14d, eax
eolite_LBB87_6:
        mov esi, r14d
        sub esi, r15d
        jbe eolite_LBB87_8
        mov eax, r15d
        lea rdi, [prompt]
        add rdi, rax
        call text_clip_push
        test rax, rax
        js eolite_LBB87_12
eolite_LBB87_8:
        cmp ebx, 45
        jne eolite_LBB87_10
        mov dword[anchor], r15d
        mov dword[caret], r14d
        lea rdi, [eolite_L_str_129]
        xor esi, esi
        xor edx, edx
        call replace_text
        jmp eolite_LBB87_10
eolite_LBB87_16:
        lea rax, [eolite_L_str_256]
        jmp eolite_LBB87_13
eolite_LBB87_12:
        lea rax, [eolite_L_str_255]
eolite_LBB87_13:
        mov qword[edit_error], rax
        jmp eolite_LBB87_11
move_editor:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, esi
        xor eax, eax
        cmp edi, 327
        je eolite_LBB88_13
        cmp edi, 331
        je eolite_LBB88_5
        cmp edi, 333
        je eolite_LBB88_9
        cmp edi, 335
        jne eolite_LBB88_16
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        jmp eolite_LBB88_13
eolite_LBB88_5:
        mov edi, dword[caret]
        test ebx, ebx
        jne eolite_LBB88_8
        mov eax, dword[anchor]
        cmp eax, edi
        jne eolite_LBB88_7
eolite_LBB88_8:
        call prev_char
        jmp eolite_LBB88_13
eolite_LBB88_9:
        mov edi, dword[caret]
        test ebx, ebx
        jne eolite_LBB88_12
        mov eax, dword[anchor]
        cmp eax, edi
        jne eolite_LBB88_11
eolite_LBB88_12:
        call next_char
eolite_LBB88_13:
        mov dword[caret], eax
        test ebx, ebx
        jne eolite_LBB88_15
        mov dword[anchor], eax
eolite_LBB88_15:
        and qword[edit_error], 0
        push 1
        pop rax
eolite_LBB88_16:
        add rsp, 8
        pop rbx
        pop rbp
        ret
eolite_LBB88_7:
        cmova eax, edi
        jmp eolite_LBB88_13
eolite_LBB88_11:
        cmovb eax, edi
        jmp eolite_LBB88_13
edit_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov ebx, esi
        mov r14d, edi
        and qword[edit_error], 0
        xor esi, esi
        call move_editor
        test eax, eax
        je eolite_LBB89_2
eolite_LBB89_1:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
eolite_LBB89_2:
        cmp r14d, 339
        je eolite_LBB89_4
        cmp r14d, 14
        jne eolite_LBB89_7
eolite_LBB89_4:
        mov edi, dword[caret]
        cmp edi, dword[anchor]
        jne eolite_LBB89_14
        cmp r14d, 14
        jne eolite_LBB89_12
        call prev_char
        jmp eolite_LBB89_13
eolite_LBB89_7:
        lea eax, [rbx - 32]
        cmp eax, 1114079
        ja eolite_LBB89_1
        lea eax, [rbx - 57344]
        cmp eax, -2049
        ja eolite_LBB89_1
        cmp ebx, 128
        jae eolite_LBB89_15
        push 1
        jmp eolite_LBB89_11
eolite_LBB89_12:
        call next_char
eolite_LBB89_13:
        mov dword[anchor], eax
eolite_LBB89_14:
        lea rdi, [eolite_L_str_129]
        xor esi, esi
        xor edx, edx
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp replace_text
eolite_LBB89_15:
        cmp ebx, 2048
        jae eolite_LBB89_17
        push 2
eolite_LBB89_11:
        pop rax
        jmp eolite_LBB89_18
eolite_LBB89_17:
        cmp ebx, 65536
        push 4
        pop rax
        sbb eax, 0
eolite_LBB89_18:
        mov esi, eax
        mov rax, rsi
eolite_LBB89_19:
        cmp rax, 1
        jbe eolite_LBB89_21
        mov ecx, ebx
        and cl, 63
        or cl, -128
        mov byte[rbp + rax - 21], cl
        dec rax
        shr ebx, 6
        jmp eolite_LBB89_19
eolite_LBB89_21:
        cmp rsi, 1
        je eolite_LBB89_24
        cmp esi, 2
        jne eolite_LBB89_25
        mov eax, 192
        jmp eolite_LBB89_26
eolite_LBB89_24:
        xor eax, eax
        jmp eolite_LBB89_26
eolite_LBB89_25:
        xor eax, eax
        cmp esi, 3
        setne al
        or eax, 14
        shl eax, 4
eolite_LBB89_26:
        or eax, ebx
        lea rdi, [rbp - 20]
        mov byte[rdi], al
        xor edx, edx
        call replace_text
        jmp eolite_LBB89_1
menu_command:
        push rbp
        mov rbp, rsp
        mov eax, dword[dialog]
        and dword[dialog], 0
        cmp eax, 111
        jne eolite_LBB90_6
        mov eax, dword[menu_row]
        cmp rax, 2
        ja eolite_LBB90_4
        lea rcx, [menu_command.keys]
        mov edi, dword[rcx + 4*rax]
        push 4
        pop rdx
eolite_LBB90_3:
        xor esi, esi
        pop rbp
        jmp key_kfm2
eolite_LBB90_6:
        cmp dword[paste_only], 0
        je eolite_LBB90_7
        pop rbp
        jmp begin_paste
eolite_LBB90_4:
        cmp eax, 3
        jne eolite_LBB90_5
        push 10
        pop rdi
        pop rbp
        jmp function_key
eolite_LBB90_7:
        mov eax, dword[menu_row]
        cmp rax, 9
        je eolite_LBB90_10
        cmp eax, 1
        jne eolite_LBB90_11
        pop rbp
        jmp eolite_open_with
eolite_LBB90_5:
        mov dword[dialog], 113
        pop rbp
        ret
eolite_LBB90_10:
        pop rbp
        jmp show_exif
eolite_LBB90_11:
        lea rcx, [menu_command.keys.260]
        mov edi, dword[rcx + 4*rax]
        dec eax
        xor edx, edx
        cmp eax, 5
        setb dl
        shl edx, 2
        jmp eolite_LBB90_3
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
        test eax, eax
        je eolite_LBB91_7
        cmp eax, 101
        jne eolite_LBB91_34
        mov ecx, dword[parents]
        and edi, 127
        cmp edi, 80
        je eolite_LBB91_29
        cmp edi, 28
        je eolite_LBB91_27
        cmp edi, 72
        je eolite_LBB91_28
        cmp edi, 1
        jne eolite_LBB91_30
        and dword[dialog], 0
        jmp eolite_LBB91_30
eolite_LBB91_7:
        mov rcx, qword[panes]
        mov eax, dword[active]
        imul r8, rax, 790576
        lea rbx, [rcx + r8]
        test dl, 3
        je eolite_LBB91_21
        mov r14d, dword[rcx + r8 + 4100]
        mov eax, edi
        and eax, 127
        cmp eax, 81
        je eolite_LBB91_43
        cmp eax, 71
        je eolite_LBB91_46
        cmp eax, 72
        je eolite_LBB91_44
        cmp eax, 73
        je eolite_LBB91_40
        cmp eax, 79
        je eolite_LBB91_42
        cmp eax, 80
        je eolite_LBB91_41
        cmp eax, 28
        jne eolite_LBB91_21
        lea r12, [rcx + r8]
        add r12, 4096
        lea r14, [rcx + r8]
        add r14, 4144
        xor r13d, r13d
        lea r15, [source_path]
eolite_LBB91_16:
        mov eax, dword[r12]
        cmp r13, rax
        jae eolite_LBB91_48
        mov al, byte[r14 + 12]
        and al, 5
        cmp al, 4
        jne eolite_LBB91_20
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je eolite_LBB91_55
        mov rdi, r15
        call kfm_open
        test rax, rax
        js eolite_LBB91_55
eolite_LBB91_20:
        inc r13
        add r14, 24
        jmp eolite_LBB91_16
eolite_LBB91_21:
        test dl, 4
        jne eolite_LBB91_25
        cmp edi, 23
        jne eolite_LBB91_33
        mov eax, edx
        and eax, 8
        je eolite_LBB91_33
        call show_exif
        jmp eolite_LBB91_48
eolite_LBB91_25:
        mov eax, edi
        and eax, -2
        cmp eax, 2
        jne eolite_LBB91_35
        add edi, -2
        mov dword[active], edi
        call choose_disk
        jmp eolite_LBB91_48
eolite_LBB91_27:
        call choose_parent
        jmp eolite_LBB91_30
eolite_LBB91_28:
        mov eax, dword[choice]
        test eax, eax
        cmovne ecx, eax
        dec ecx
        mov dword[choice], ecx
        jmp eolite_LBB91_30
eolite_LBB91_29:
        mov eax, dword[choice]
        inc eax
        xor edx, edx
        div ecx
        mov dword[choice], edx
eolite_LBB91_30:
        mov ecx, dword[choice]
        mov esi, dword[first_parent]
        cmp ecx, esi
        mov eax, esi
        cmovb eax, ecx
        lea edx, [rax + 8]
        cmp ecx, esi
        jb eolite_LBB91_32
        cmp ecx, edx
        jb eolite_LBB91_48
eolite_LBB91_32:
        lea esi, [rcx - 7]
        cmp ecx, edx
        cmovae eax, esi
        mov dword[first_parent], eax
        jmp eolite_LBB91_48
eolite_LBB91_33:
        test dl, 8
        je eolite_LBB91_49
eolite_LBB91_34:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp on_key
eolite_LBB91_35:
        lea eax, [rdi - 4]
        cmp eax, 7
        ja eolite_LBB91_51
        add edi, -2
        mov rax, qword[volume_mask]
eolite_LBB91_37:
        add edi, -1
        jae eolite_LBB91_53
        test rax, rax
        je eolite_LBB91_53
        lea rcx, [rax - 1]
        and rax, rcx
        jmp eolite_LBB91_37
eolite_LBB91_40:
        mov eax, dword[client_height]
        add eax, -75
        cdq
        idiv dword[row_height]
        mov esi, eax
        neg esi
        jmp eolite_LBB91_47
eolite_LBB91_41:
        push 1
        jmp eolite_LBB91_45
eolite_LBB91_42:
        mov esi, 32768
        jmp eolite_LBB91_47
eolite_LBB91_43:
        mov eax, dword[client_height]
        add eax, -75
        cdq
        idiv dword[row_height]
        mov esi, eax
        jmp eolite_LBB91_47
eolite_LBB91_44:
        push -1
eolite_LBB91_45:
        pop rsi
        jmp eolite_LBB91_47
eolite_LBB91_46:
        mov esi, -32768
eolite_LBB91_47:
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
eolite_LBB91_48:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB91_49:
        lea eax, [rdi - 59]
        cmp eax, 9
        ja eolite_LBB91_57
        add edi, -58
        call function_key
        jmp eolite_LBB91_48
eolite_LBB91_51:
        mov eax, edi
        and eax, 127
        cmp eax, 28
        jne eolite_LBB91_59
        call open_with
        jmp eolite_LBB91_48
eolite_LBB91_53:
        bsf rax, rax
        push 54
        pop rsi
        cmovne esi, eax
        cmp esi, 53
        ja eolite_LBB91_48
        mov rdi, rbx
        call set_volume
        jmp eolite_LBB91_48
eolite_LBB91_55:
        lea rax, [eolite_L_str_269]
eolite_LBB91_56:
        mov qword[status], rax
        jmp eolite_LBB91_48
eolite_LBB91_57:
        cmp edi, 57
        jne eolite_LBB91_61
        mov esi, dword[rcx + r8 + 4100]
        mov rdi, rbx
        call toggle_item
        jmp eolite_LBB91_48
eolite_LBB91_59:
        lea eax, [rdi - 59]
        cmp eax, 3
        ja eolite_LBB91_67
        mov rdi, rbx
        mov esi, eax
        call sort_column
        jmp eolite_LBB91_48
eolite_LBB91_61:
        lea eax, [rsi - 33]
        cmp eax, 93
        ja eolite_LBB91_34
        mov r9d, dword[rcx + r8 + 4096]
        test r9d, r9d
        je eolite_LBB91_34
        add rcx, r8
        add rcx, 4100
        lea eax, [rsi - 65]
        lea edi, [rsi + 32]
        cmp eax, 26
        cmovae edi, esi
        push 1
        pop rsi
eolite_LBB91_64:
        cmp esi, r9d
        ja eolite_LBB91_48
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
        jne eolite_LBB91_64
        sub edx, r8d
        mov rdi, rbx
        mov esi, edx
        call move_selection
        jmp eolite_LBB91_48
eolite_LBB91_67:
        cmp edi, 20
        je eolite_LBB91_75
        cmp edi, 22
        je eolite_LBB91_81
        cmp edi, 49
        je eolite_LBB91_80
        cmp edi, 31
        je eolite_LBB91_75
        cmp edi, 33
        je eolite_LBB91_78
        cmp edi, 34
        je eolite_LBB91_76
        cmp edi, 25
        jne eolite_LBB91_34
        xor edi, edi
        call selected_path
        jmp eolite_LBB91_48
eolite_LBB91_75:
        xor eax, eax
        cmp edi, 20
        sete al
        mov edi, eax
        call set_wallpaper
        jmp eolite_LBB91_48
eolite_LBB91_76:
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        cmp eax, 4090
        jbe eolite_LBB91_82
        lea rax, [eolite_L_str_261]
        jmp eolite_LBB91_56
eolite_LBB91_78:
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        dec eax
        cmp eax, 4088
        jae eolite_LBB91_87
        lea r14, [source_path]
        lea rdx, [key_kfm2.prefix]
        mov rdi, r14
        mov esi, 4096
        call copy_text
        lea rdi, [source_path+7]
        mov esi, 4089
        mov rdx, rbx
        call copy_text
        lea rdi, [eolite_L_str_271]
        jmp eolite_LBB91_89
eolite_LBB91_80:
        lea rdi, [eolite_L_str_272]
        mov rsi, rbx
        jmp eolite_LBB91_90
eolite_LBB91_81:
        mov rdi, rbx
        xor esi, esi
        call mark_items
        jmp eolite_LBB91_48
eolite_LBB91_82:
        mov r15d, eax
        xor eax, eax
eolite_LBB91_83:
        cmp r15, rax
        je eolite_LBB91_88
        mov cl, byte[rbx + rax]
        cmp cl, 32
        jb eolite_LBB91_86
        inc rax
        cmp cl, 34
        jne eolite_LBB91_83
eolite_LBB91_86:
        lea rax, [eolite_L_str_273]
        jmp eolite_LBB91_56
eolite_LBB91_87:
        lea rax, [eolite_L_str_270]
        jmp eolite_LBB91_56
eolite_LBB91_88:
        lea r14, [source_path]
        lea rdx, [eolite_L_str_274]
        mov rdi, r14
        mov esi, 4096
        call copy_text
        lea rdi, [source_path+4]
        mov esi, 4092
        mov rdx, rbx
        call copy_text
        mov word[r15 + r14 + 4], 34
        lea rdi, [eolite_L_str_275]
eolite_LBB91_89:
        mov rsi, r14
eolite_LBB91_90:
        call spawn_tool
        jmp eolite_LBB91_48
open_device:
        cmp dword[device_count], edi
        jbe eolite_LBB92_7
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        and qword[status], 0
        mov eax, edi
        imul rax, rax, 24
        lea rdi, [devices_path]
        add rdi, rax
        call eolite_open
        mov eax, dword[device_first]
        cmp eax, ebx
        jbe eolite_LBB92_3
        mov dword[device_first], ebx
        mov eax, ebx
eolite_LBB92_3:
        mov ecx, dword[device_rows]
        test ecx, ecx
        je eolite_LBB92_6
        add eax, ecx
        cmp eax, ebx
        ja eolite_LBB92_6
        sub ebx, ecx
        inc ebx
        mov dword[device_first], ebx
eolite_LBB92_6:
        add rsp, 8
        pop rbx
        pop rbp
eolite_LBB92_7:
        ret
begin_path:
        push rbp
        mov rbp, rsp
        mov rdi, qword[panes]
        xor esi, esi
        call begin_edit
        mov dword[dialog], 110
        pop rbp
        ret
eolite_open_with:
        push rbp
        mov rbp, rsp
        call current
        test rax, rax
        je eolite_LBB94_5
        mov cl, byte[rax + 12]
        test cl, 2
        jne eolite_LBB94_5
        test cl, 1
        jne eolite_LBB94_3
        pop rbp
        jmp open_with
eolite_LBB94_3:
        mov rdi, qword[panes]
        mov rsi, rax
        call item_path
        test eax, eax
        je eolite_LBB94_4
        lea rdi, [eolite_L_str_272]
        lea rsi, [source_path]
        pop rbp
        jmp spawn_tool
eolite_LBB94_4:
        lea rax, [eolite_L_str_261]
        mov qword[status], rax
eolite_LBB94_5:
        pop rbp
        ret
history_go:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov eax, dword[visit_count]
        test eax, eax
        je eolite_LBB95_13
        mov r14d, dword[slot]
        test edi, edi
        je eolite_LBB95_4
        lea ecx, [r14 + 1]
        cmp ecx, eax
        jae eolite_LBB95_13
        push 1
        jmp eolite_LBB95_6
eolite_LBB95_4:
        test r14d, r14d
        je eolite_LBB95_13
        push -1
eolite_LBB95_6:
        pop rax
        add r14d, eax
        mov eax, dword[visit_base]
        add eax, r14d
        push 48
        pop rcx
        xor edx, edx
        div ecx
        imul r15, rdx, 5084
        lea r12, [visits]
        lea rbx, [r12 + r15]
        mov rdi, rbx
        call stat_path
        cmp eax, 1
        jne eolite_LBB95_12
        mov dword[slot], r14d
        mov rdi, rbx
        call eolite_open
        add r15, r12
        add r15, 4096
        mov eax, dword[r15 + 984]
        mov dword[rbp - 44], eax
        mov rbx, qword[panes]
        mov r12d, dword[rbx + 4096]
        lea r14, [rbx + 4160]
        xor r13d, r13d
eolite_LBB95_9:
        cmp r12, r13
        je eolite_LBB95_14
        mov rsi, qword[r14]
        mov rdi, r15
        call compare_text
        test eax, eax
        je eolite_LBB95_15
        inc r13
        add r14, 24
        jmp eolite_LBB95_9
eolite_LBB95_12:
        lea rax, [eolite_L_str_313]
        mov qword[status], rax
eolite_LBB95_13:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB95_14:
        mov esi, dword[rbp - 44]
        jmp eolite_LBB95_16
eolite_LBB95_15:
        mov esi, r13d
eolite_LBB95_16:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp move_selection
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
begin_menu:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, edx
        mov r15d, esi
        mov ebx, edi
        cmp edi, 112
        jne eolite_LBB97_1
        mov r12b, 1
        test ecx, ecx
        jne eolite_LBB97_5
        call current
        test rax, rax
        je eolite_LBB97_5
        mov r12b, byte[rax + 12]
        and r12b, 2
        shr r12b, 1
        jmp eolite_LBB97_5
eolite_LBB97_1:
        xor r12d, r12d
eolite_LBB97_5:
        movzx eax, r12b
        mov dword[paste_only], eax
        xor eax, eax
        cmp ebx, 111
        sete al
        lea eax, [4*rax + 1]
        je eolite_LBB97_8
        test r12b, r12b
        jne eolite_LBB97_8
        call jpeg_selected
        add eax, 9
eolite_LBB97_8:
        and dword[menu_row], 0
        lea ecx, [r15 + 196]
        mov edx, dword[client_width]
        lea esi, [rdx - 196]
        cmp ecx, edx
        cmovle esi, r15d
        mov dword[menu_rows], eax
        mov dword[menu_left], esi
        imul eax, eax, 20
        mov ecx, dword[client_height]
        mov edx, ecx
        sub edx, eax
        add eax, r14d
        cmp eax, ecx
        cmovle edx, r14d
        mov dword[menu_top], edx
        mov dword[dialog], ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
finish_properties:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        and qword[property_copy_notice], 0
        call stop_info
        and dword[dialog], 0
        cmp byte[attrs.6], 1
        jne eolite_LBB98_2
        mov rdi, qword[panes]
        call refresh_pane
eolite_LBB98_2:
        mov byte[attrs.6], 0
        and qword[last_click], 0
        mov qword[status], rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
copy_property_path:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        test edi, edi
        je eolite_LBB99_1
        cmp dword[info+4], 0
        jne eolite_LBB99_12
        lea rbx, [info_path]
        lea rax, [info_path+1]
eolite_LBB99_6:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je eolite_LBB99_8
        test ecx, ecx
        jne eolite_LBB99_9
        jmp eolite_LBB99_2
eolite_LBB99_8:
        mov rbx, rax
eolite_LBB99_9:
        inc rax
        jmp eolite_LBB99_6
eolite_LBB99_1:
        lea rbx, [info_path]
eolite_LBB99_2:
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        test eax, -4097
        je eolite_LBB99_3
        mov esi, eax
        mov rdi, rbx
        call text_clip_push
        test rax, rax
        lea rcx, [eolite_L_str_247]
        lea rax, [eolite_L_str_248]
        cmovs rax, rcx
        jmp eolite_LBB99_11
eolite_LBB99_3:
        lea rax, [eolite_L_str_247]
eolite_LBB99_11:
        mov qword[property_copy_notice], rax
eolite_LBB99_12:
        add rsp, 8
        pop rbx
        pop rbp
        ret
attributes_toggle:
        push rbp
        mov rbp, rsp
        cmp edi, 8
        jne eolite_LBB100_3
        cmp dword[attrs.5], 0
        je eolite_LBB100_9
        xor byte[attrs.4], 1
        jmp eolite_LBB100_9
eolite_LBB100_3:
        mov eax, dword[attrs.2]
        test eax, edi
        je eolite_LBB100_4
        mov ecx, dword[attrs.3]
        mov edx, dword[attrs.0]
        test ecx, edi
        je eolite_LBB100_5
        mov esi, edx
        and esi, edi
        jne eolite_LBB100_5
        not edi
        and ecx, edi
        mov dword[attrs.3], ecx
        jmp eolite_LBB100_9
eolite_LBB100_4:
        mov edx, dword[attrs.0]
        mov ecx, dword[attrs.3]
eolite_LBB100_5:
        xor edx, edi
        mov dword[attrs.0], edx
        xor edx, dword[attrs.1]
        or ecx, edi
        or edx, eax
        and edx, ecx
        mov dword[attrs.3], edx
eolite_LBB100_9:
        pop rbp
        ret
save_options:
        push rbp
        mov rbp, rsp
        lea rdi, [default_path]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je eolite_LBB101_3
        lea rdi, [prompt]
        call stat_path
        cmp eax, 1
        jne eolite_LBB101_2
eolite_LBB101_3:
        lea rdi, [default_path]
        lea rdx, [prompt]
        mov esi, 4096
        call copy_text
        mov eax, dword[new_font]
        mov dword[font_size], eax
        mov eax, dword[new_height]
        mov dword[line_height], eax
        mov edi, dword[pending]
        call apply_settings
        push 1
        pop rdi
        call persist
        xor ecx, ecx
        test eax, eax
        lea rax, [eolite_L_str_250]
        cmove rcx, rax
        mov qword[status], rcx
        and dword[dialog], 0
        jmp eolite_LBB101_4
eolite_LBB101_2:
        lea rax, [eolite_L_str_249]
        mov qword[edit_error], rax
        mov dword[choice], 6
eolite_LBB101_4:
        pop rbp
        ret
change_option:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 72
        mov ecx, dword[choice]
        cmp ecx, 4
        jb eolite_LBB102_6
        je eolite_LBB102_7
        cmp ecx, 5
        je eolite_LBB102_9
        cmp ecx, 7
        je eolite_LBB102_11
        cmp ecx, 8
        jne eolite_LBB102_12
        lea rbx, [eolite_L_str_251]
        lea rsi, [rbp - 80]
        mov rdi, rbx
        call ft_stat
        cmp rax, -3
        lea rsi, [eolite_L_str_252]
        cmovne rsi, rbx
        lea rdi, [eolite_L_str_253]
        call spawn_tool
        jmp eolite_LBB102_12
eolite_LBB102_6:
        push 1
        pop rax
        shl eax, cl
        xor dword[pending], eax
eolite_LBB102_12:
        test dword[choice], -5
        jne eolite_LBB102_14
        test byte[pending], 1
        push 21
        pop rax
        push 35
        pop rcx
        cmove ecx, eax
        mov eax, dword[new_font]
        add eax, 4
        cmp eax, ecx
        cmovbe eax, ecx
        mov dword[new_height], eax
eolite_LBB102_14:
        add rsp, 72
        pop rbx
        pop rbp
        ret
eolite_LBB102_7:
        mov eax, dword[new_font]
        lea ecx, [rax + rdi]
        add ecx, -9
        cmp ecx, 13
        ja eolite_LBB102_12
        add eax, edi
        mov dword[new_font], eax
        jmp eolite_LBB102_12
eolite_LBB102_11:
        mov rdi, qword[panes]
        xor esi, esi
        call begin_edit
        jmp eolite_LBB102_12
eolite_LBB102_9:
        mov eax, dword[new_height]
        lea ecx, [rax + rdi]
        add ecx, -18
        cmp ecx, 46
        ja eolite_LBB102_12
        add eax, edi
        mov dword[new_height], eax
        jmp eolite_LBB102_12
begin_edit:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        mov esi, 4096
        call ft_length
        xor ecx, ecx
        cmp eax, 4096
        cmove eax, ecx
        lea rdx, [prompt]
eolite_LBB103_1:
        cmp rax, rcx
        je eolite_LBB103_2
        mov sil, byte[r14 + rcx]
        mov byte[rcx + rdx], sil
        inc rcx
        jmp eolite_LBB103_1
eolite_LBB103_2:
        mov byte[rax + rdx], 0
        and dword[view_start], 0
        mov dword[caret], eax
        and dword[anchor], 0
        mov dword[single_component], ebx
        and qword[edit_error], 0
        pop rbx
        pop r14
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
        jns eolite_LBB104_2
        lea rax, [eolite_L_str_254]
        mov qword[status], rax
eolite_LBB104_2:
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
        jbe eolite_LBB105_1
        test r12d, r12d
        setne r11b
        mov r9d, dword[single_component]
        test r9d, r9d
        setne r10b
        and r10b, r11b
        xor r11d, r11d
        mov r12, 35184372090881
eolite_LBB105_3:
        cmp rsi, r11
        je eolite_LBB105_12
        movzx r13d, byte[rbx + r11]
        cmp r13d, 32
        jb eolite_LBB105_9
        cmp r13b, 127
        je eolite_LBB105_9
        test r10b, r10b
        je eolite_LBB105_11
        add r13d, -47
        cmp r13d, 45
        ja eolite_LBB105_11
        bt r12, r13
        jb eolite_LBB105_9
eolite_LBB105_11:
        inc r11
        jmp eolite_LBB105_3
eolite_LBB105_1:
        lea rax, [eolite_L_str_257]
        jmp eolite_LBB105_10
eolite_LBB105_9:
        test r9d, r9d
        lea rcx, [eolite_L_str_259]
        lea rax, [eolite_L_str_258]
        cmove rax, rcx
        jmp eolite_LBB105_10
eolite_LBB105_12:
        lea r9d, [rdx + r15]
        cmp r9d, r8d
        jbe eolite_LBB105_16
        lea r10d, [rax + 1]
        mov r11d, r8d
        add r15d, eax
        add r15d, edx
        sub r15d, r8d
eolite_LBB105_14:
        cmp r10, r11
        jbe eolite_LBB105_17
        mov al, byte[r10 + r14 - 1]
        dec r10
        mov r8d, r15d
        mov byte[r8 + r14], al
        dec r15d
        jmp eolite_LBB105_14
eolite_LBB105_16:
        jae eolite_LBB105_17
        mov r10d, r9d
eolite_LBB105_23:
        cmp r8d, eax
        ja eolite_LBB105_17
        mov r11d, r8d
        mov r11b, byte[r11 + r14]
        mov r15d, r10d
        mov byte[r15 + r14], r11b
        inc r8d
        inc r10d
        jmp eolite_LBB105_23
eolite_LBB105_17:
        cmp rdi, rcx
        cmovb rcx, rdi
        xor eax, eax
eolite_LBB105_18:
        cmp rsi, rax
        je eolite_LBB105_19
        mov dil, byte[rbx + rax]
        lea r8d, [rcx + rax]
        mov byte[r8 + r14], dil
        inc rax
        jmp eolite_LBB105_18
eolite_LBB105_19:
        cmp dword[view_start], edx
        jbe eolite_LBB105_21
        mov dword[view_start], edx
eolite_LBB105_21:
        mov dword[anchor], r9d
        mov dword[caret], r9d
        xor eax, eax
eolite_LBB105_10:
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
        je eolite_LBB106_1
        mov eax, edi
        mov ecx, edi
        dec rcx
        lea rdx, [prompt]
eolite_LBB106_3:
        test ecx, ecx
        je eolite_LBB106_1
        mov esi, ecx
        mov sil, byte[rsi + rdx]
        and sil, -64
        dec rcx
        dec eax
        cmp sil, -128
        je eolite_LBB106_3
        jmp eolite_LBB106_5
eolite_LBB106_1:
        xor eax, eax
eolite_LBB106_5:
        pop rbp
        ret
function_key:
        push rbp
        mov rbp, rsp
        and qword[status], 0
        lea eax, [rdi - 3]
        cmp eax, 2
        jb eolite_LBB107_9
        cmp edi, 10
        je eolite_LBB107_18
        cmp edi, 2
        je eolite_LBB107_10
        cmp edi, 5
        je eolite_LBB107_14
        cmp edi, 7
        je eolite_LBB107_16
        cmp edi, 8
        je eolite_LBB107_15
        cmp edi, 9
        je eolite_LBB107_13
        cmp edi, 1
        jne eolite_LBB107_19
        pop rbp
        jmp show_file_info
eolite_LBB107_9:
        pop rbp
        jmp selected_path
eolite_LBB107_10:
        call current
        test rax, rax
        je eolite_LBB107_19
        test byte[rax + 12], 2
        jne eolite_LBB107_19
        mov rsi, qword[rax + 16]
        push 10
        pop rdi
        pop rbp
        jmp begin_name
eolite_LBB107_13:
        push 4
        jmp eolite_LBB107_17
eolite_LBB107_14:
        mov rdi, qword[panes]
        pop rbp
        jmp refresh_pane
eolite_LBB107_15:
        push 7
        jmp eolite_LBB107_17
eolite_LBB107_16:
        push 3
eolite_LBB107_17:
        pop rdi
        pop rbp
        jmp begin_action
eolite_LBB107_18:
        and dword[choice], 0
        mov eax, dword[settings]
        mov dword[pending], eax
        mov eax, dword[font_size]
        mov dword[new_font], eax
        mov eax, dword[line_height]
        mov dword[new_height], eax
        lea rdi, [default_path]
        xor esi, esi
        call begin_edit
        mov dword[dialog], 100
eolite_LBB107_19:
        pop rbp
        ret
begin_paste:
        push rbp
        mov rbp, rsp
        mov rdi, qword[media_generation]
        call ft_snapshot
        mov qword[status], rax
        test rax, rax
        je eolite_LBB108_2
        pop rbp
        ret
eolite_LBB108_2:
        push 1
        pop rdi
        pop rbp
        jmp paste_pass
show_exif:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call jpeg_selected
        test eax, eax
        je eolite_LBB109_3
        mov eax, dword[active]
        imul rbx, rax, 790576
        add rbx, qword[panes]
        call current
        mov rdi, rbx
        mov rsi, rax
        call item_path
        test eax, eax
        je eolite_LBB109_2
        lea rdi, [eolite_L_str_265]
        lea rsi, [source_path]
        add rsp, 8
        pop rbx
        pop rbp
        jmp spawn_tool
eolite_LBB109_2:
        lea rax, [eolite_L_str_261]
        mov qword[status], rax
eolite_LBB109_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
begin_name:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rax, rsi
        mov ebx, edi
        lea ecx, [rbx - 14]
        xor esi, esi
        cmp ecx, -3
        setb sil
        mov rdi, rax
        call begin_edit
        mov dword[dialog], ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
selected_path:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call current
        test rax, rax
        je eolite_LBB111_8
        mov cl, byte[rax + 12]
        test cl, 2
        jne eolite_LBB111_8
        test ebx, ebx
        je eolite_LBB111_4
        and cl, 1
        jne eolite_LBB111_8
eolite_LBB111_4:
        mov ecx, dword[active]
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        mov rsi, rax
        call item_path
        test eax, eax
        je eolite_LBB111_5
        test ebx, ebx
        je eolite_LBB111_7
        cmp ebx, 3
        lea rax, [eolite_L_str_264]
        lea rdi, [eolite_L_str_253]
        cmove rdi, rax
        lea rsi, [source_path]
        add rsp, 8
        pop rbx
        pop rbp
        jmp spawn_tool
eolite_LBB111_5:
        lea rax, [eolite_L_str_261]
        mov qword[status], rax
        jmp eolite_LBB111_8
eolite_LBB111_7:
        lea rbx, [source_path]
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        mov esi, eax
        mov rdi, rbx
        call text_clip_push
        test rax, rax
        lea rax, [eolite_L_str_262]
        lea rcx, [eolite_L_str_263]
        cmovs rcx, rax
        mov qword[status], rcx
eolite_LBB111_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
begin_action:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        lea eax, [rbx - 3]
        cmp eax, 1
        ja eolite_LBB112_3
        lea rsi, [eolite_L_str_129]
        mov edi, ebx
eolite_LBB112_2:
        pop rbx
        pop r14
        pop rbp
        jmp begin_name
eolite_LBB112_3:
        call current
        mov r14, rax
        mov eax, dword[active]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        call marked_count
        test eax, eax
        je eolite_LBB112_5
        mov dword[dialog], ebx
eolite_LBB112_10:
        pop rbx
        pop r14
        pop rbp
        ret
eolite_LBB112_5:
        test r14, r14
        je eolite_LBB112_10
        test byte[r14 + 12], 2
        jne eolite_LBB112_10
        lea eax, [rbx - 5]
        cmp eax, 1
        ja eolite_LBB112_9
        xor edi, edi
        cmp ebx, 5
        setne dil
        add edi, 11
        mov rsi, qword[r14 + 16]
        jmp eolite_LBB112_2
eolite_LBB112_9:
        mov dword[dialog], 7
        jmp eolite_LBB112_10
jpeg_selected:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call current
        xor ebx, ebx
        test rax, rax
        je eolite_LBB113_5
        test byte[rax + 12], 3
        je eolite_LBB113_2
eolite_LBB113_5:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
eolite_LBB113_2:
        mov rdi, qword[rax + 16]
        call extension
        mov r14, rax
        lea rsi, [eolite_L_str_266]
        mov rdi, rax
        call compare_text
        push 1
        pop rbx
        test eax, eax
        je eolite_LBB113_5
        lea rsi, [eolite_L_str_267]
        mov rdi, r14
        call compare_text
        test eax, eax
        je eolite_LBB113_5
        lea rsi, [eolite_L_str_268]
        mov rdi, r14
        call compare_text
        xor ebx, ebx
        test eax, eax
        sete bl
        jmp eolite_LBB113_5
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
        push rbx
        push rax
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
        je eolite_LBB115_4
        lea edx, [rbx - 71]
        cmp edx, 12
        ja eolite_LBB115_4
        test cl, cl
        je eolite_LBB115_4
        mov ecx, ebx
        or ecx, 256
        cmp eax, 2
        cmovne ebx, ecx
        lea edx, [r15 - 48]
        cmp edx, 10
        cmovae ebx, ecx
eolite_LBB115_4:
        test eax, eax
        je eolite_LBB115_14
        call name_dialog
        test r14b, 4
        je eolite_LBB115_8
        test eax, eax
        je eolite_LBB115_8
        mov edi, ebx
        call name_shortcut
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        jne eolite_LBB115_13
eolite_LBB115_8:
        call name_dialog
        test r14b, 3
        je eolite_LBB115_11
        test eax, eax
        je eolite_LBB115_11
        push 1
        pop rsi
        mov edi, ebx
        call move_editor
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        jne eolite_LBB115_13
eolite_LBB115_11:
        mov edi, ebx
        mov esi, r15d
        call dialog_key
        jmp eolite_LBB115_12
eolite_LBB115_14:
        mov ecx, dword[active]
        imul r15, rcx, 790576
        add r15, qword[panes]
        and qword[status], 0
        test r14b, 3
        je eolite_LBB115_20
        cmp ebx, 63
        jne eolite_LBB115_20
        call current
        test rax, rax
        je eolite_LBB115_12
        test byte[rax + 12], 2
        jne eolite_LBB115_12
        mov rsi, qword[rax + 16]
        push 13
        jmp eolite_LBB115_19
eolite_LBB115_20:
        test r14b, 3
        je eolite_LBB115_25
        cmp ebx, 64
        jne eolite_LBB115_25
        call current
        test rax, rax
        je eolite_LBB115_12
        test byte[rax + 12], 2
        jne eolite_LBB115_12
        mov rsi, qword[rax + 16]
        push 10
eolite_LBB115_19:
        pop rdi
        call begin_name
        jmp eolite_LBB115_12
eolite_LBB115_25:
        lea edx, [rbx - 59]
        test r14b, 8
        je eolite_LBB115_28
        cmp edx, 1
        ja eolite_LBB115_28
        xor edi, edi
        cmp ebx, 60
        sete dil
        call choose_disk
        jmp eolite_LBB115_12
eolite_LBB115_28:
        test r14b, 8
        je eolite_LBB115_31
        cmp ebx, 28
        jne eolite_LBB115_31
        call show_file_info
        jmp eolite_LBB115_12
eolite_LBB115_31:
        test r14b, 7
        je eolite_LBB115_34
        cmp ebx, 17
        jne eolite_LBB115_34
        shr r14d, 2
        and r14d, 1
        mov edi, r14d
        call set_wallpaper
        jmp eolite_LBB115_12
eolite_LBB115_34:
        test r14b, 4
        je eolite_LBB115_37
        lea esi, [rbx - 61]
        cmp esi, 3
        ja eolite_LBB115_37
        mov rdi, r15
        call sort_pane
        jmp eolite_LBB115_12
eolite_LBB115_37:
        test r14b, 15
        je eolite_LBB115_40
        xor eax, eax
        cmp edx, 10
        jb eolite_LBB115_13
        lea edx, [rbx - 87]
        cmp edx, 2
        jb eolite_LBB115_13
eolite_LBB115_40:
        test r14b, 4
        je eolite_LBB115_43
        lea eax, [rbx - 45]
        cmp eax, 1
        ja eolite_LBB115_43
        xor esi, esi
        cmp ebx, 45
        setne sil
        add esi, 3
        mov rdi, r15
        call copy_file_list
        mov qword[status], rax
        jmp eolite_LBB115_12
eolite_LBB115_43:
        test r14b, 4
        je eolite_LBB115_46
        cmp ebx, 47
        jne eolite_LBB115_46
        call begin_paste
        jmp eolite_LBB115_12
eolite_LBB115_46:
        test r14b, 4
        je eolite_LBB115_49
        cmp ebx, 19
        jne eolite_LBB115_49
        mov rdi, r15
        call refresh_pane
        jmp eolite_LBB115_12
eolite_LBB115_49:
        test r14b, 4
        je eolite_LBB115_57
        cmp ebx, 78
        je eolite_LBB115_53
        cmp ebx, 74
        je eolite_LBB115_67
        cmp ebx, 30
        jne eolite_LBB115_68
eolite_LBB115_53:
        push 1
eolite_LBB115_54:
        pop rsi
        mov rdi, r15
        jmp eolite_LBB115_56
eolite_LBB115_57:
        mov eax, ebx
        and eax, -257
eolite_LBB115_58:
        cmp ebx, 14
        je eolite_LBB115_84
        cmp ebx, 15
        je eolite_LBB115_72
        cmp ebx, 327
        je eolite_LBB115_83
        cmp ebx, 337
        je eolite_LBB115_81
        cmp ebx, 329
        je eolite_LBB115_70
        cmp ebx, 335
        je eolite_LBB115_71
        cmp ebx, 336
        je eolite_LBB115_77
        cmp ebx, 328
        jne eolite_LBB115_73
        push -1
        jmp eolite_LBB115_78
eolite_LBB115_67:
        mov rdi, r15
        xor esi, esi
eolite_LBB115_56:
        call mark_items
        jmp eolite_LBB115_12
eolite_LBB115_68:
        mov eax, ebx
        and eax, -257
        cmp eax, 55
        jne eolite_LBB115_58
        push 2
        jmp eolite_LBB115_54
eolite_LBB115_70:
        mov eax, dword[client_height]
        add eax, -75
        cdq
        idiv dword[row_height]
        neg eax
        jmp eolite_LBB115_82
eolite_LBB115_71:
        mov rdi, r15
        mov esi, 32768
        jmp eolite_LBB115_80
eolite_LBB115_72:
        xor ecx, 1
        mov dword[active], ecx
        jmp eolite_LBB115_12
eolite_LBB115_73:
        cmp eax, 82
        jne eolite_LBB115_85
        call current
        test rax, rax
        je eolite_LBB115_77
        mov cl, byte[rax + 12]
        test cl, 2
        jne eolite_LBB115_77
        xor cl, 4
        mov byte[rax + 12], cl
eolite_LBB115_77:
        push 1
eolite_LBB115_78:
        pop rsi
        mov rdi, r15
        jmp eolite_LBB115_80
eolite_LBB115_81:
        mov eax, dword[client_height]
        add eax, -75
        cdq
        idiv dword[row_height]
eolite_LBB115_82:
        mov rdi, r15
        mov esi, eax
        jmp eolite_LBB115_80
eolite_LBB115_83:
        mov rdi, r15
        mov esi, -32768
eolite_LBB115_80:
        call move_selection
eolite_LBB115_12:
        xor eax, eax
eolite_LBB115_13:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB115_84:
        mov rdi, r15
        call go_parent
        jmp eolite_LBB115_12
eolite_LBB115_85:
        cmp ebx, 28
        je eolite_LBB115_89
        cmp ebx, 59
        je eolite_LBB115_91
        cmp ebx, 62
        je eolite_LBB115_92
        cmp ebx, 61
        jne eolite_LBB115_93
eolite_LBB115_89:
        xor edi, edi
        jmp eolite_LBB115_90
eolite_LBB115_91:
        mov dword[dialog], 1
        jmp eolite_LBB115_12
eolite_LBB115_92:
        push 1
        pop rdi
eolite_LBB115_90:
        call open_item
        jmp eolite_LBB115_12
eolite_LBB115_93:
        cmp ebx, 63
        jne eolite_LBB115_95
        push 5
        jmp eolite_LBB115_105
eolite_LBB115_95:
        cmp ebx, 64
        jne eolite_LBB115_97
        push 6
        jmp eolite_LBB115_105
eolite_LBB115_97:
        push 1
        pop rax
        cmp ebx, 1
        je eolite_LBB115_13
        cmp ebx, 339
        je eolite_LBB115_104
        cmp ebx, 66
        je eolite_LBB115_104
        cmp ebx, 67
        je eolite_LBB115_107
        cmp ebx, 88
        je eolite_LBB115_13
        cmp ebx, 65
        jne eolite_LBB115_12
        push 3
        jmp eolite_LBB115_105
eolite_LBB115_104:
        push 7
eolite_LBB115_105:
        pop rdi
        call begin_action
        jmp eolite_LBB115_12
eolite_LBB115_107:
        xor eax, eax
        test r14b, 15
        jne eolite_LBB115_13
        push 4
        jmp eolite_LBB115_105
open_with:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call current
        test rax, rax
        je eolite_LBB116_4
        mov rbx, rax
        test byte[rax + 12], 2
        jne eolite_LBB116_4
        mov eax, dword[active]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        mov rsi, rbx
        call item_path
        test eax, eax
        je eolite_LBB116_3
        test byte[rbx + 12], 1
        jne eolite_LBB116_6
        lea rbx, [source_path]
        mov rdi, rbx
        mov esi, 4096
        call ft_length
        cmp eax, 4095
        jb eolite_LBB116_9
eolite_LBB116_3:
        lea rax, [eolite_L_str_261]
        mov qword[status], rax
eolite_LBB116_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
eolite_LBB116_6:
        lea rdi, [eolite_L_str_309]
        lea rsi, [source_path]
        jmp eolite_LBB116_7
eolite_LBB116_9:
        inc eax
eolite_LBB116_10:
        test rax, rax
        je eolite_LBB116_11
        lea rcx, [rax - 1]
        mov edx, ecx
        mov dl, byte[rdx + rbx]
        mov byte[rax + rbx], dl
        mov rax, rcx
        jmp eolite_LBB116_10
eolite_LBB116_11:
        mov byte[source_path], 126
        lea rsi, [source_path]
        lea rdi, [eolite_L_str_310]
eolite_LBB116_7:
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
mark_items:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 4096]
        imul rax, rax, 24
        xor ecx, ecx
eolite_LBB118_1:
        cmp rax, rcx
        je eolite_LBB118_5
        mov dl, byte[rdi + rcx + 4156]
        test dl, 2
        jne eolite_LBB118_4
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
eolite_LBB118_4:
        add rcx, 24
        jmp eolite_LBB118_1
eolite_LBB118_5:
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
        je eolite_LBB119_7
        test byte[rax + 12], 1
        jne eolite_LBB119_7
        mov ecx, dword[active]
        imul rdi, rcx, 790576
        add rdi, qword[panes]
        mov rsi, rax
        call item_path
        test eax, eax
        je eolite_LBB119_3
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
        lea r14, [eolite_L_str_312]
        cmp byte[rax + rbx], 0
        jne eolite_LBB119_6
        lea rdx, [eolite_L_str_311]
        lea rcx, [set_wallpaper.argument]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns eolite_LBB119_7
        jmp eolite_LBB119_6
eolite_LBB119_3:
        lea r14, [eolite_L_str_306]
eolite_LBB119_6:
        mov qword[status], r14
eolite_LBB119_7:
        pop rbx
        pop r14
        pop rbp
        ret
toggle_item:
        push rbp
        mov rbp, rsp
        cmp dword[rdi + 4096], esi
        jbe eolite_LBB120_3
        mov eax, esi
        imul rcx, rax, 24
        mov al, byte[rdi + rcx + 4156]
        test al, 2
        jne eolite_LBB120_3
        add rcx, rdi
        add rcx, 4156
        xor al, 4
        mov byte[rcx], al
eolite_LBB120_3:
        pop rbp
        ret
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
        jne eolite_LBB121_3
        cmp ebx, 1
        jne eolite_LBB121_18
        lea rdi, [eolite_L_str_69]
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp end_batch
eolite_LBB121_3:
        cmp ebx, 1
        je eolite_LBB121_15
        cmp r15d, 1
        je eolite_LBB121_15
        mov r14d, esi
        cmp ebx, 28
        jne eolite_LBB121_7
        cmp r15d, 8
        je eolite_LBB121_16
eolite_LBB121_7:
        cmp r15d, 8
        je eolite_LBB121_18
        cmp r15d, 2
        jne eolite_LBB121_19
        cmp ebx, 328
        je eolite_LBB121_11
        cmp ebx, 336
        jne eolite_LBB121_37
eolite_LBB121_11:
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
eolite_LBB121_12:
        dec edx
        je eolite_LBB121_14
        add ecx, eax
        cmovs ecx, esi
        cmp ecx, 54
        cmovge ecx, edi
        mov dword[volume_choice], ecx
        bt r15, rcx
        jae eolite_LBB121_12
eolite_LBB121_14:
        call reveal_disk
        jmp eolite_LBB121_38
eolite_LBB121_15:
        cmp r15d, 8
        jne eolite_LBB121_17
eolite_LBB121_16:
        call stop_info
eolite_LBB121_17:
        and dword[dialog], 0
eolite_LBB121_18:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB121_19:
        call name_dialog
        cmp ebx, 28
        je eolite_LBB121_22
        test eax, eax
        je eolite_LBB121_22
        mov edi, ebx
        mov esi, r14d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp edit_name
eolite_LBB121_22:
        cmp ebx, 28
        jne eolite_LBB121_18
        lea ecx, [r15 - 14]
        cmp ecx, -4
        ja eolite_LBB121_26
        test eax, eax
        je eolite_LBB121_26
        lea rdi, [prompt]
        mov esi, 4096
        call ft_name
        test eax, eax
        je eolite_LBB121_69
eolite_LBB121_26:
        and dword[dialog], 0
        cmp r15d, 9
        je eolite_LBB121_65
        cmp r15d, 10
        jne eolite_LBB121_66
        mov r15, qword[panes]
        mov ebx, dword[active]
        call current
        test rax, rax
        je eolite_LBB121_70
        mov r14, rax
        test byte[rax + 12], 2
        jne eolite_LBB121_70
        imul r12, rbx, 790576
        lea rbx, [r15 + r12]
        mov rdi, rbx
        mov rsi, r14
        call item_path
        test eax, eax
        je eolite_LBB121_70
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je eolite_LBB121_70
        mov rdi, qword[r14 + 16]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je eolite_LBB121_18
        mov rdi, r14
        call source_matches
        test eax, eax
        je eolite_LBB121_78
        lea rdi, [dest_path]
        lea rsi, [rbp - 112]
        call ft_stat
        cmp rax, -3
        jne eolite_LBB121_79
        mov rcx, qword[media_generation]
        lea rsi, [source_path]
        lea rdx, [dest_path]
        push 3
        pop rdi
        call kfm_mutate
        test rax, rax
        je eolite_LBB121_82
        cmp rax, -4
        lea rax, [eolite_L_str_277]
        lea r12, [eolite_L_str_286]
        jmp eolite_LBB121_80
eolite_LBB121_37:
        mov r15, qword[disk_choices]
eolite_LBB121_38:
        test r15, r15
        je eolite_LBB121_46
        lea eax, [rbx - 327]
        ror eax, 1
        cmp eax, 5
        ja eolite_LBB121_46
        push 51
        pop rcx
        bt ecx, eax
        jae eolite_LBB121_46
        cmp ebx, 329
        je eolite_LBB121_43
        cmp ebx, 327
        jne eolite_LBB121_44
eolite_LBB121_43:
        bsf rax, r15
        jmp eolite_LBB121_45
eolite_LBB121_44:
        bsr rax, r15
eolite_LBB121_45:
        mov dword[volume_choice], eax
        call reveal_disk
eolite_LBB121_46:
        add r14d, -48
        cmp r14d, 5
        ja eolite_LBB121_49
        mov rax, qword[volume_mask]
        bt rax, r14
        jae eolite_LBB121_49
        mov dword[volume_choice], r14d
        call reveal_disk
eolite_LBB121_49:
        cmp ebx, 28
        jne eolite_LBB121_59
        mov r14d, dword[volume_choice]
        bt r15, r14
        jae eolite_LBB121_18
        cmp r14d, 48
        jb eolite_LBB121_57
        push 2
        pop r12
        mov edi, r14d
        call optical_drive
        mov r15d, eax
        call refresh_disk_choices
        xor r14d, r14d
        lea r13, [eolite_L_str_282]
eolite_LBB121_53:
        cmp r14, 6
        je eolite_LBB121_58
        mov rax, qword[volume_mask]
        bt rax, r14
        jae eolite_LBB121_56
        mov edi, r14d
        call optical_drive
        cmp eax, r15d
        je eolite_LBB121_57
eolite_LBB121_56:
        inc r14
        jmp eolite_LBB121_53
eolite_LBB121_57:
        mov eax, dword[dialog_pane]
        imul rdi, rax, 790576
        add rdi, qword[panes]
        mov esi, r14d
        call set_volume
        mov eax, dword[dialog_pane]
        mov dword[active], eax
        xor r13d, r13d
        xor r12d, r12d
eolite_LBB121_58:
        mov qword[status], r13
        mov dword[dialog], r12d
eolite_LBB121_59:
        cmp ebx, 339
        je eolite_LBB121_62
        cmp ebx, 338
        jne eolite_LBB121_18
        push 2
        jmp eolite_LBB121_63
eolite_LBB121_62:
        push 1
eolite_LBB121_63:
        pop rdi
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp change_tray
eolite_LBB121_65:
        push 9
        pop rdi
        jmp eolite_LBB121_72
eolite_LBB121_66:
        lea eax, [r15 - 3]
        cmp eax, 1
        ja eolite_LBB121_71
        mov eax, dword[active]
        imul rbx, rax, 790576
        add rbx, qword[panes]
        lea rdi, [dest_path]
        lea rdx, [prompt]
        mov rsi, rbx
        call child_path
        test eax, eax
        je eolite_LBB121_73
        xor eax, eax
        cmp r15d, 4
        sete al
        lea edi, [4*rax + 1]
        mov rcx, qword[media_generation]
        lea rsi, [dest_path]
        xor edx, edx
        call kfm_mutate
        jmp eolite_LBB121_74
eolite_LBB121_69:
        and dword[dialog], 0
eolite_LBB121_70:
        lea rax, [eolite_L_str_276]
        mov qword[status], rax
        jmp eolite_LBB121_18
eolite_LBB121_71:
        mov edi, r15d
eolite_LBB121_72:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp launch_worker
eolite_LBB121_73:
        push -1
        pop rax
eolite_LBB121_74:
        cmp r15d, 4
        jne eolite_LBB121_76
        test rax, rax
        lea rcx, [eolite_L_str_279]
        lea rdx, [eolite_L_str_278]
        cmove rdx, rcx
        cmp rax, -4
        lea rcx, [eolite_L_str_277]
        cmovne rcx, rdx
        mov qword[status], rcx
        test rax, rax
        jne eolite_LBB121_18
        jmp eolite_LBB121_77
eolite_LBB121_76:
        test rax, rax
        lea rax, [eolite_L_str_281]
        lea rcx, [eolite_L_str_280]
        cmove rcx, rax
        mov qword[status], rcx
eolite_LBB121_77:
        mov rdi, rbx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp load_pane
eolite_LBB121_78:
        lea r12, [eolite_L_str_79]
        jmp eolite_LBB121_81
eolite_LBB121_79:
        test rax, rax
        lea rax, [eolite_L_str_277]
        lea r12, [eolite_L_str_58]
eolite_LBB121_80:
        cmove r12, rax
eolite_LBB121_81:
        mov qword[status], r12
        jmp eolite_LBB121_18
eolite_LBB121_82:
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
        jne eolite_LBB121_84
        mov rdi, r14
        call load_pane
eolite_LBB121_84:
        lea r13, [r15 + r12]
        add r13, 4160
        mov r15d, dword[r13 - 64]
        xor r14d, r14d
        lea r12, [eolite_L_str_287]
eolite_LBB121_85:
        cmp r15, r14
        je eolite_LBB121_81
        mov rdi, qword[r13]
        lea rsi, [prompt]
        call compare_text
        test eax, eax
        je eolite_LBB121_88
        inc r14
        add r13, 24
        jmp eolite_LBB121_85
eolite_LBB121_88:
        mov rdi, rbx
        mov esi, r14d
        call move_selection
        jmp eolite_LBB121_81
sort_pane:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov dword[rdi + 4108], esi
        cmp dword[rdi + 4096], 0
        je eolite_LBB122_5
        mov rbx, rdi
        mov eax, dword[rdi + 4100]
        imul rax, rax, 24
        mov r14, qword[rdi + rax + 4160]
        call arrange
        mov eax, dword[rbx + 4096]
        lea rdx, [rbx + 4160]
        xor ecx, ecx
eolite_LBB122_2:
        cmp rax, rcx
        je eolite_LBB122_5
        cmp qword[rdx], r14
        je eolite_LBB122_6
        inc rcx
        add rdx, 24
        jmp eolite_LBB122_2
eolite_LBB122_5:
        pop rbx
        pop r14
        pop rbp
        ret
eolite_LBB122_6:
        mov dword[rbx + 4100], ecx
        mov rdi, rbx
        xor esi, esi
        pop rbx
        pop r14
        pop rbp
        jmp move_selection
copy_file_list:
        push rbp
        mov rbp, rsp
        call collect_file_list
        test rax, rax
        je eolite_LBB123_1
eolite_LBB123_6:
        pop rbp
        ret
eolite_LBB123_1:
        mov rdi, qword[transfer]
        cmp dword[rdi + 16], 0
        je eolite_LBB123_2
        mov esi, dword[ft_used]
        call ft_push
        test rax, rax
        je eolite_LBB123_5
        lea rax, [eolite_L_str_303]
        jmp eolite_LBB123_6
eolite_LBB123_2:
        lea rax, [eolite_L_str_302]
        jmp eolite_LBB123_6
eolite_LBB123_5:
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea rcx, [eolite_L_str_304]
        lea rax, [eolite_L_str_305]
        cmove rax, rcx
        jmp eolite_LBB123_6
go_parent:
        mov eax, dword[rdi + 4116]
        cmp byte[rdi + rax], 0
        je eolite_LBB124_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        xor r15d, r15d
eolite_LBB124_2:
        mov ecx, r15d
        inc r15d
        cmp byte[rbx + rcx], 0
        jne eolite_LBB124_2
        lea edx, [r15 - 1]
        cmp eax, edx
        cmovb edx, eax
eolite_LBB124_4:
        cmp rcx, rax
        jbe eolite_LBB124_5
        dec r15d
        cmp byte[rbx + rcx - 1], 47
        lea rcx, [rcx - 1]
        jne eolite_LBB124_4
        jmp eolite_LBB124_7
eolite_LBB124_8:
        ret
eolite_LBB124_5:
        mov r15d, edx
eolite_LBB124_7:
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
        je eolite_LBB125_12
        mov r15, rax
        mov eax, dword[active]
        imul r14, rax, 790576
        add r14, qword[panes]
        mov al, byte[r15 + 12]
        test ebx, ebx
        je eolite_LBB125_3
        mov ecx, eax
        and cl, 1
        je eolite_LBB125_3
eolite_LBB125_12:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB125_3:
        test al, 2
        jne eolite_LBB125_13
        mov rdi, r14
        mov rsi, r15
        call item_path
        test eax, eax
        je eolite_LBB125_5
        test byte[r15 + 12], 1
        jne eolite_LBB125_14
        test ebx, ebx
        je eolite_LBB125_8
eolite_LBB125_9:
        lea rdx, [eolite_L_str_307]
        lea rcx, [source_path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns eolite_LBB125_12
        lea rax, [eolite_L_str_308]
        jmp eolite_LBB125_11
eolite_LBB125_13:
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp go_parent
eolite_LBB125_5:
        lea rax, [eolite_L_str_306]
eolite_LBB125_11:
        mov qword[status], rax
        jmp eolite_LBB125_12
eolite_LBB125_14:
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
eolite_LBB125_8:
        lea rdi, [source_path]
        call kfm_open
        test rax, rax
        jns eolite_LBB125_12
        jmp eolite_LBB125_9
reveal_disk:
        push rbp
        mov rbp, rsp
        mov ecx, dword[volume_choice]
        mov rdx, qword[disk_choices]
        xor esi, esi
        xor eax, eax
eolite_LBB126_1:
        cmp rcx, rsi
        je eolite_LBB126_2
        bt rdx, rsi
        adc eax, 0
        inc rsi
        jmp eolite_LBB126_1
eolite_LBB126_2:
        mov ecx, dword[volume_scroll]
        cmp eax, ecx
        jb eolite_LBB126_5
        add ecx, 5
        cmp eax, ecx
        jb eolite_LBB126_6
        add eax, -4
eolite_LBB126_5:
        mov dword[volume_scroll], eax
eolite_LBB126_6:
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
        js eolite_LBB127_5
        mov edx, ebx
        mov ecx, eax
        push 13
        pop rdi
        push 75
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        je eolite_LBB127_3
        lea rax, [eolite_L_str_285]
        jmp eolite_LBB127_4
eolite_LBB127_3:
        call refresh_disk_choices
        mov dword[dialog], 2
        cmp ebx, 2
        lea rcx, [eolite_L_str_283]
        lea rax, [eolite_L_str_284]
        cmove rax, rcx
eolite_LBB127_4:
        mov qword[status], rax
eolite_LBB127_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
launch_worker:
        cmp qword[worker_pid], 0
        je eolite_LBB128_3
        lea rax, [eolite_L_str_288]
        mov qword[status], rax
        ret
eolite_LBB128_3:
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
        jne eolite_LBB128_5
        mov r13, qword[ft_seen]
        push 9
        pop r12
        mov r15, rbx
eolite_LBB128_27:
        call ft_revision
        cmp r13, rax
        jne eolite_LBB128_28
        mov dword[rbp - 44], r12d
        mov rsi, r13
        lea r13, [rbp - 80]
        mov rdi, r13
        mov qword[rbp - 56], rsi
        call decimal
        mov rax, qword[transfer]
        mov eax, dword[rax + 4]
        cmp eax, 5066582
        lea rcx, [eolite_L_str_294]
        lea rdx, [eolite_L_str_295]
        cmove rdx, rcx
        cmp eax, 3
        cmove rdx, rcx
        cmp r14d, 7
        lea rsi, [eolite_L_str_293]
        cmovne rsi, rdx
        lea rdi, [dest_path]
        call ft_append
        mov rdi, rax
        mov rsi, r13
        call ft_append
        lea rsi, [eolite_L_str_36]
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
        jle eolite_LBB128_31
        lea rax, [eolite_L_str_296]
        mov ecx, dword[rbp - 44]
        jmp eolite_LBB128_33
eolite_LBB128_5:
        lea eax, [r14 - 11]
        mov cl, 1
        mov edx, r14d
        cmp eax, 1
        ja eolite_LBB128_12
        call current
        test rax, rax
        je eolite_LBB128_38
        test byte[rax + 12], 2
        jne eolite_LBB128_38
        mov rax, qword[rax + 16]
        xor ecx, ecx
        lea rdx, [prompt]
eolite_LBB128_9:
        mov edi, ecx
        mov sil, byte[rdi + rdx]
        mov dil, byte[rax + rdi]
        test sil, sil
        je eolite_LBB128_11
        inc ecx
        cmp sil, dil
        je eolite_LBB128_9
eolite_LBB128_11:
        cmp sil, dil
        sete cl
        xor edx, edx
        cmp r14d, 11
        setne dl
        add edx, 5
eolite_LBB128_12:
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
        jne eolite_LBB128_40
        mov dword[rbp - 44], r12d
        mov rax, qword[transfer]
        mov r12d, dword[rax + 16]
        test r12d, r12d
        je eolite_LBB128_14
        cmp byte[rbp - 56], 0
        je eolite_LBB128_16
eolite_LBB128_22:
        cmp r14d, 7
        jne eolite_LBB128_25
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
        je eolite_LBB128_24
eolite_LBB128_25:
        call ft_revision
        mov r13, rax
        mov rdi, qword[transfer]
        mov esi, dword[ft_used]
        call ft_push
        test rax, rax
        je eolite_LBB128_26
        lea rax, [eolite_L_str_292]
        jmp eolite_LBB128_39
eolite_LBB128_28:
        lea rax, [eolite_L_str_18]
        jmp eolite_LBB128_39
eolite_LBB128_38:
        lea rax, [eolite_L_str_289]
        jmp eolite_LBB128_39
eolite_LBB128_31:
        mov rdi, r12
        mov rsi, r15
        call ft_append
        lea rdx, [eolite_L_str_272]
        lea rcx, [dest_path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        mov ecx, dword[rbp - 44]
        jle eolite_LBB128_32
        mov qword[worker_pid], rax
        lea rax, [eolite_L_str_298]
        mov qword[status], rax
        cmp r14d, 7
        je eolite_LBB128_37
        cmp ecx, 6
        jne eolite_LBB128_40
eolite_LBB128_37:
        mov rdi, rbx
        xor esi, esi
        call mark_items
        jmp eolite_LBB128_40
eolite_LBB128_32:
        lea rax, [eolite_L_str_297]
eolite_LBB128_33:
        mov qword[status], rax
        cmp ecx, 9
        mov rdi, qword[rbp - 56]
        je eolite_LBB128_40
        call ft_pop_at
        jmp eolite_LBB128_40
eolite_LBB128_14:
        lea rax, [eolite_L_str_290]
        jmp eolite_LBB128_39
eolite_LBB128_16:
        mov qword[rbp - 56], rax
        lea rdi, [prompt]
        mov esi, 4096
        call ft_name
        cmp r12d, 1
        jne eolite_LBB128_20
        test eax, eax
        je eolite_LBB128_20
        lea rdi, [ft_target]
        lea rdx, [prompt]
        mov rsi, r13
        mov ecx, eax
        mov r12, rax
        call ft_join
        test eax, eax
        je eolite_LBB128_20
        mov rdx, r12
        mov edi, dword[ft_used]
        mov eax, 1048576
        sub eax, edi
        cmp edx, eax
        jae eolite_LBB128_20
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
        jmp eolite_LBB128_22
eolite_LBB128_20:
        lea rax, [eolite_L_str_291]
        jmp eolite_LBB128_39
eolite_LBB128_26:
        inc r13
        mov r12d, dword[rbp - 44]
        jmp eolite_LBB128_27
eolite_LBB128_24:
        lea rax, [eolite_L_str_78]
eolite_LBB128_39:
        mov qword[status], rax
eolite_LBB128_40:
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
        lea rax, [eolite_L_str_299]
        cmp ecx, -4095
        jb eolite_LBB130_13
        mov r13, rax
        mov rdi, rbx
        mov r12, rsi
        call ft_directory
        test eax, eax
        je eolite_LBB130_2
        call ft_allocate
        test eax, eax
        mov rax, r13
        je eolite_LBB130_13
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
eolite_LBB130_5:
        cmp rcx, rdx
        je eolite_LBB130_10
        cmp rdx, rax
        jae eolite_LBB130_7
        mov sil, byte[rbx + rdx]
        jmp eolite_LBB130_9
eolite_LBB130_7:
        xor esi, esi
eolite_LBB130_9:
        mov byte[r12 + rdx + 24], sil
        inc rdx
        jmp eolite_LBB130_5
eolite_LBB130_10:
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
eolite_LBB130_11:
        mov ecx, dword[rbx + 4096]
        cmp r14, rcx
        jae eolite_LBB130_12
        imul rdx, r14, 24
        mov cl, byte[rbx + rdx + 4156]
        test cl, 2
        jne eolite_LBB130_30
        test eax, eax
        je eolite_LBB130_17
        test cl, 4
        jne eolite_LBB130_18
        jmp eolite_LBB130_30
eolite_LBB130_17:
        mov ecx, dword[rbx + 4100]
        cmp r14, rcx
        jne eolite_LBB130_30
eolite_LBB130_18:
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
        je eolite_LBB130_19
        mov r15d, eax
        lea rdi, [ft_source]
        mov rsi, qword[rbp - 80]
        mov rdx, r13
        mov ecx, eax
        call ft_join
        test eax, eax
        je eolite_LBB130_19
        mov eax, r15d
        and eax, -8
        lea ecx, [rax + 24]
        mov edx, 1048576
        mov r9, r12
        sub edx, r9d
        cmp ecx, edx
        ja eolite_LBB130_22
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
eolite_LBB130_24:
        cmp rax, rdi
        je eolite_LBB130_29
        cmp rdi, rsi
        jae eolite_LBB130_26
        mov r8b, byte[r13 + rdi]
        jmp eolite_LBB130_28
eolite_LBB130_26:
        xor r8d, r8d
eolite_LBB130_28:
        mov byte[rdx + rdi], r8b
        inc rdi
        jmp eolite_LBB130_24
eolite_LBB130_29:
        add r9d, ecx
        mov dword[ft_used], r9d
        inc dword[r12 + 16]
        mov eax, dword[rbp - 44]
eolite_LBB130_30:
        inc r14
        jmp eolite_LBB130_11
eolite_LBB130_2:
        mov rax, r13
        jmp eolite_LBB130_13
eolite_LBB130_12:
        xor eax, eax
        jmp eolite_LBB130_13
eolite_LBB130_19:
        lea rax, [eolite_L_str_300]
        jmp eolite_LBB130_13
eolite_LBB130_22:
        lea rax, [eolite_L_str_301]
eolite_LBB130_13:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
eolite_LBB131_1:
        cmp r15d, ebx
        je eolite_LBB131_4
        cmp ebx, dword[r14 + 4096]
        jae eolite_LBB131_4
        mov rdi, r14
        mov esi, ebx
        call toggle_item
        inc ebx
        jmp eolite_LBB131_1
eolite_LBB131_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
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
eolite_LBB132_1:
        mov dword[caret], r14d
        test ebx, ebx
        je eolite_LBB132_5
        mov edi, r14d
        cmp byte[rdi + r15], 0
        je eolite_LBB132_5
        add rdi, r15
        call name_cells
        sub ebx, eax
        jb eolite_LBB132_5
        mov edi, r14d
        call next_char
        mov r14d, eax
        jmp eolite_LBB132_1
eolite_LBB132_5:
        mov dword[anchor], r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
on_click:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, edi
        movzx r13d, r12w
        mov r15d, dword[client_width]
        cmp r13d, r15d
        jge eolite_LBB133_39
        mov ebx, r12d
        shr ebx, 16
        mov r14d, dword[client_height]
        cmp ebx, r14d
        jge eolite_LBB133_39
        call name_dialog
        test eax, eax
        je eolite_LBB133_7
        add r15d, -544
        push -2
        pop rsi
        mov eax, r15d
        cdq
        idiv esi
        mov ecx, eax
        add r14d, -192
        mov eax, r14d
        cdq
        idiv esi
        add eax, ebx
        lea edi, [rcx + r13]
        add edi, -16
        cmp edi, 507
        ja eolite_LBB133_16
        cmp eax, 44
        jl eolite_LBB133_16
        cmp eax, 65
        jg eolite_LBB133_16
        shr edi, 3
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp place_caret
eolite_LBB133_7:
        mov eax, dword[dialog]
        test eax, eax
        je eolite_LBB133_20
        cmp eax, 2
        jne eolite_LBB133_39
        add r15d, -544
        push -2
        pop rcx
        mov eax, r15d
        cdq
        idiv ecx
        lea esi, [rax + r13]
        add esi, -16
        add r14d, -192
        mov eax, r14d
        cdq
        idiv ecx
        cmp esi, 147
        ja eolite_LBB133_39
        add eax, ebx
        add eax, -41
        test eax, eax
        js eolite_LBB133_39
        cmp eax, 119
        jg eolite_LBB133_39
        movzx eax, al
        mov cl, 24
        div cl
        movzx ecx, al
        add ecx, dword[volume_scroll]
        mov rax, qword[disk_choices]
        neg ecx
eolite_LBB133_13:
        test ecx, ecx
        je eolite_LBB133_28
        test rax, rax
        je eolite_LBB133_28
        lea rdx, [rax - 1]
        and rax, rdx
        inc ecx
        jmp eolite_LBB133_13
eolite_LBB133_16:
        add eax, -134
        cmp eax, 23
        ja eolite_LBB133_39
        add ecx, r13d
        lea eax, [rcx - 336]
        cmp eax, 97
        jbe eolite_LBB133_30
        add ecx, -436
        cmp ecx, 89
        ja eolite_LBB133_39
        push 1
        jmp eolite_LBB133_31
eolite_LBB133_20:
        cmp r12d, 3735551
        jbe eolite_LBB133_38
        lea eax, [r14 - 75]
        mov r12d, dword[row_height]
        cdq
        idiv r12d
        sub r14d, edx
        add r14d, -18
        cmp ebx, r14d
        jge eolite_LBB133_38
        mov dword[rbp - 44], eax
        and dword[active], 0
        mov r14, qword[panes]
        mov rdi, r14
        call pane_track
        cmp r13d, 192
        jb eolite_LBB133_39
        lea ecx, [r15 - 2]
        cmp r13d, ecx
        jge eolite_LBB133_39
        add r15d, -16
        cmp r13d, r15d
        jae eolite_LBB133_33
        add ebx, -57
        mov eax, ebx
        cdq
        idiv r12d
        mov ebx, eax
        add ebx, dword[r14 + 4104]
        cmp ebx, dword[r14 + 4096]
        jae eolite_LBB133_39
        call kfm_modifiers
        mov r15d, dword[r14 + 4100]
        test al, 3
        je eolite_LBB133_40
        mov rdi, r14
        mov esi, r15d
        mov edx, ebx
        call toggle_range
        jmp eolite_LBB133_50
eolite_LBB133_28:
        test rax, rax
        je eolite_LBB133_39
        bsf rax, rax
        mov dword[volume_choice], eax
eolite_LBB133_30:
        push 28
eolite_LBB133_31:
        pop rdi
        xor esi, esi
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp dialog_key
eolite_LBB133_33:
        test edx, edx
        je eolite_LBB133_39
        shr rdx, 32
        sub ebx, edx
        add ebx, -57
        js eolite_LBB133_37
        cmp ebx, eax
        jge eolite_LBB133_37
        mov byte[scroll_pane], 0
        mov dword[scroll_grab], ebx
        jmp eolite_LBB133_38
eolite_LBB133_37:
        mov eax, dword[rbp - 44]
        mov esi, eax
        neg esi
        test ebx, ebx
        cmovns esi, eax
        add esi, dword[r14 + 4104]
        mov rdi, r14
        call scroll_to
eolite_LBB133_38:
        and qword[last_click], 0
eolite_LBB133_39:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB133_40:
        test al, 4
        jne eolite_LBB133_46
        mov dword[r14 + 4100], ebx
        call clock_ticks
        mov rdx, qword[last_click]
        mov ecx, dword[active]
        test rdx, rdx
        je eolite_LBB133_51
        mov rsi, rax
        sub rsi, rdx
        cmp rsi, 35
        jg eolite_LBB133_51
        cmp dword[clicked_pane], ecx
        jne eolite_LBB133_51
        cmp dword[clicked_row], ebx
        jne eolite_LBB133_51
        and qword[last_click], 0
        xor edi, edi
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp open_item
eolite_LBB133_46:
        cmp r15d, ebx
        je eolite_LBB133_49
        mov rdi, r14
        call marked_count
        test eax, eax
        jne eolite_LBB133_49
        mov rdi, r14
        mov esi, r15d
        call toggle_item
eolite_LBB133_49:
        mov rdi, r14
        mov esi, ebx
        call toggle_item
eolite_LBB133_50:
        mov dword[r14 + 4100], ebx
        and qword[last_click], 0
        and qword[status], 0
        jmp eolite_LBB133_39
eolite_LBB133_51:
        mov dword[clicked_pane], ecx
        mov dword[clicked_row], ebx
        mov qword[last_click], rax
        jmp eolite_LBB133_39
idle_close:
        mov rsi, qword[scans]
        test rsi, rsi
        je eolite_LBB134_2
        push rbp
        mov rbp, rsp
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        pop rbp
eolite_LBB134_2:
        and qword[scans], 0
        ret
idle_reload:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov r15, qword[panes]
        lea r14, [r15 + 790576]
        mov rdi, r14
        mov esi, 4096
        mov rdx, rbx
        call copy_text
        mov eax, dword[rbx + 4116]
        mov dword[r15 + 794692], eax
        mov rax, qword[rbx + 4108]
        mov qword[r15 + 794684], rax
        mov rdi, r14
        call load_pane
        mov byte[r15 + 790576], 0
        cmp dword[r15 + 794696], 0
        jne eolite_LBB135_2
        cmp dword[r15 + 794700], 0
        je eolite_LBB135_4
eolite_LBB135_2:
        mov rdi, r14
        call release_names
        and dword[r15 + 794672], 0
        call trim_names
        xor eax, eax
eolite_LBB135_3:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
eolite_LBB135_4:
        mov eax, dword[rbx + 4100]
        cmp dword[rbx + 4096], 0
        mov qword[rbp - 48], rax
        je eolite_LBB135_10
        imul rax, rax, 24
        add rax, rbx
        add rax, 4160
        mov qword[rbp - 56], rax
        mov r12d, dword[r15 + 794672]
        lea r14, [r15 + 794736]
        xor r13d, r13d
eolite_LBB135_6:
        cmp r12, r13
        je eolite_LBB135_10
        mov rax, qword[rbp - 56]
        mov rdi, qword[rax]
        mov rsi, qword[r14]
        call exact_name
        test eax, eax
        jne eolite_LBB135_9
        inc r13
        add r14, 24
        jmp eolite_LBB135_6
eolite_LBB135_9:
        mov qword[rbp - 48], r13
eolite_LBB135_10:
        mov rdi, rbx
        call marked_count
        test eax, eax
        je eolite_LBB135_17
        and dword[rbx + 4108], 0
        mov rdi, rbx
        call arrange
        lea r14, [r15 + 794720]
        mov r13d, dword[r15 + 794672]
        xor r12d, r12d
eolite_LBB135_12:
        cmp r12, r13
        jae eolite_LBB135_17
        mov rdi, rbx
        mov rsi, r14
        call idle_find
        test rax, rax
        je eolite_LBB135_16
        test byte[rax + 12], 4
        je eolite_LBB135_16
        or byte[r14 + 12], 4
eolite_LBB135_16:
        inc r12
        add r14, 24
        jmp eolite_LBB135_12
eolite_LBB135_17:
        mov rdi, rbx
        call release_names
        mov eax, dword[name_blocks]
        lea rcx, [r15 + 794704]
        lea rdx, [rbx + 4128]
        shl rax, 3
        xor esi, esi
        lea rdi, [name_owner]
eolite_LBB135_18:
        cmp rax, rsi
        je eolite_LBB135_19
        cmp qword[rsi + rdi], rcx
        jne eolite_LBB135_26
        mov qword[rsi + rdi], rdx
eolite_LBB135_26:
        add rsi, 8
        jmp eolite_LBB135_18
eolite_LBB135_19:
        movups xmm0, dqword[rcx]
        movups dqword[rdx], xmm0
        and dword[r15 + 794712], 0
        mov eax, dword[r15 + 794672]
        mov dword[rbx + 4096], eax
        mov ecx, dword[r15 + 794684]
        mov dword[rbx + 4108], ecx
        and qword[rbx + 4120], 0
        imul rax, rax, 24
        lea rcx, [r15 + 794720]
        xor edx, edx
        mov rdi, qword[rbp - 48]
eolite_LBB135_20:
        cmp rax, rdx
        je eolite_LBB135_21
        mov rsi, qword[rcx + rdx + 16]
        mov qword[rbx + rdx + 4160], rsi
        movups xmm0, dqword[rcx + rdx]
        movups dqword[rbx + rdx + 4144], xmm0
        add rdx, 24
        jmp eolite_LBB135_20
eolite_LBB135_21:
        and dword[r15 + 794672], 0
        mov eax, dword[rbx + 4096]
        test eax, eax
        cmove edi, eax
        mov dword[rbx + 4100], edi
        mov rdi, rbx
        call pane_track
        cmp dword[rbx + 4104], edx
        jbe eolite_LBB135_23
        mov dword[rbx + 4104], edx
eolite_LBB135_23:
        mov rdi, rbx
        xor esi, esi
        call move_selection
        call trim_names
        and qword[last_click], 0
        push 1
        pop rax
        jmp eolite_LBB135_3
exact_name:
        push rbp
        mov rbp, rsp
        xor eax, eax
eolite_LBB136_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je eolite_LBB136_4
        cmp cl, dl
        jne eolite_LBB136_4
        inc rax
        jmp eolite_LBB136_1
eolite_LBB136_4:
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
eolite_LBB137_1:
        cmp r14d, r12d
        jae eolite_LBB137_2
        lea r13d, [r12 + r14]
        shr r13d, 1
        imul rdi, r13, 24
        add rdi, r15
        mov rax, qword[rbp - 48]
        mov edx, dword[rax + 4108]
        mov rsi, rbx
        call precedes
        test eax, eax
        je eolite_LBB137_6
        inc r13d
        mov r14d, r13d
        jmp eolite_LBB137_1
eolite_LBB137_6:
        mov r12d, r13d
        jmp eolite_LBB137_1
eolite_LBB137_2:
        mov r13d, r14d
        imul rax, r13, 24
        mov rcx, qword[rbp - 48]
        lea r15, [rcx + rax]
        add r15, 4120
        dec r13
        mov r14, qword[rbp - 56]
eolite_LBB137_3:
        inc r13
        cmp r13, r14
        jae eolite_LBB137_4
        lea rsi, [r15 + 24]
        mov rax, qword[rbp - 48]
        mov edx, dword[rax + 4108]
        mov rdi, rbx
        call precedes
        test eax, eax
        jne eolite_LBB137_4
        mov rdi, qword[rbx + 16]
        mov rsi, qword[r15 + 40]
        add r15, 24
        call exact_name
        test eax, eax
        je eolite_LBB137_3
        jmp eolite_LBB137_10
eolite_LBB137_4:
        xor r15d, r15d
eolite_LBB137_10:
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
        db 47,83,69,84,84,73,78,71,83,47,65,80,80,46,73,78,73,0
eolite_L_str:
        db 69,111,108,105,116,101,0
        align 16
option_keys:
        dq eolite_L_str_1
        dq eolite_L_str_2
        dq eolite_L_str_3
        dq eolite_L_str_4
        dq eolite_L_str_5
        dq eolite_L_str_6
        dq eolite_L_str_7
        dq eolite_L_str_8
        dq eolite_L_str_9
        dq eolite_L_str_10
eolite_L_str_1:
        db 66,105,103,73,99,111,110,115,0
eolite_L_str_2:
        db 67,111,108,111,114,101,100,76,105,110,101,115,0
eolite_L_str_3:
        db 66,111,108,100,70,111,110,116,0
eolite_L_str_4:
        db 83,104,111,119,68,101,118,105,99,101,78,97,109,101,0
eolite_L_str_5:
        db 70,111,110,116,83,105,122,101,0
eolite_L_str_6:
        db 76,105,110,101,72,101,105,103,104,116,0
eolite_L_str_7:
        db 87,105,110,88,0
eolite_L_str_8:
        db 87,105,110,89,0
eolite_L_str_9:
        db 87,105,110,87,0
eolite_L_str_10:
        db 87,105,110,72,0
eolite_L_str_11:
        db 68,101,102,97,117,108,116,80,97,116,104,0
eolite_L_str_12:
        db 46,0
eolite_L_str_13:
        db 69,111,108,105,116,101,32,32,32,32,70,105,108,101,32,111,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,0
eolite_L_str_14:
        db 80,114,101,115,115,32,97,32,107,101,121,32,116,111,32,99,108,111,115,101,46,0
eolite_L_str_15:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,114,101,118,105,115,105,111,110,46,0
eolite_L_str_16:
        db 69,120,112,101,99,116,101,100,32,97,110,32,97,98,115,111,108,117,116,101,32,112,97,116,104,46,0
eolite_L_str_17:
        db 73,110,118,97,108,105,100,32,111,112,101,114,97,116,105,111,110,32,112,97,116,104,46,0
eolite_L_str_18:
        db 67,108,105,112,98,111,97,114,100,32,99,104,97,110,103,101,100,46,32,84,114,121,32,97,103,97,105,110,46,0
eolite_L_str_19:
        db 67,108,105,112,98,111,97,114,100,32,111,112,101,114,97,116,105,111,110,32,100,111,101,115,32,110,111,116,32,109,97,116,99,104,46,0
eolite_L_str_20:
        db 84,97,114,103,101,116,32,102,111,108,100,101,114,32,110,111,116,32,102,111,117,110,100,46,0
eolite_L_str_21:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,99,108,105,112,98,111,97,114,100,46,0
eolite_L_str_22:
        db 78,111,32,117,115,97,98,108,101,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
eolite_L_str_23:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
eolite_L_str_24:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,111,108,100,101,114,46,0
eolite_L_str_25:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,0
eolite_L_str_26:
        db 77,111,118,101,32,0
eolite_L_str_27:
        db 67,111,112,121,32,0
eolite_L_str_28:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,104,101,114,101,63,0
eolite_L_str_29:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,115,32,104,101,114,101,63,0
eolite_L_str_30:
        db 73,110,118,97,108,105,100,32,110,97,109,101,100,32,116,114,97,110,115,102,101,114,46,0
eolite_L_str_31:
        db 67,104,101,99,107,105,110,103,0
eolite_L_str_32:
        db 77,101,114,103,105,110,103,32,102,111,108,100,101,114,115,0
eolite_L_str_33:
        db 68,101,108,101,116,105,110,103,0
eolite_L_str_34:
        db 77,111,118,105,110,103,0
eolite_L_str_35:
        db 67,111,112,121,105,110,103,0
eolite_L_str_36:
        db 32,0
eolite_L_str_37:
        db 32,47,32,0
eolite_L_str_38:
        db 32,32,32,32,0
eolite_L_str_39:
        db 32,115,107,105,112,112,101,100,0
eolite_L_str_40:
        db 67,104,101,99,107,105,110,103,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,46,46,0
eolite_L_str_41:
        db 32,101,110,116,114,105,101,115,32,116,114,97,110,115,102,101,114,114,101,100,0
eolite_L_str_42:
        db 84,111,0
eolite_L_str_43:
        db 87,97,105,116,105,110,103,32,102,111,114,32,97,110,111,116,104,101,114,32,100,105,115,107,32,111,112,101,114,97,116,105,111,110,46,0
eolite_L_str_44:
        db 32,98,121,116,101,115,32,99,104,101,99,107,101,100,0
eolite_L_str_45:
        db 32,98,121,116,101,115,32,115,116,97,103,101,100,0
eolite_L_str_46:
        db 67,97,110,99,101,108,0
eolite_L_str_47:
        db 67,108,105,112,98,111,97,114,100,32,99,104,97,110,103,101,100,46,32,80,97,115,116,101,32,97,103,97,105,110,46,0
eolite_L_str_48:
        db 84,97,114,103,101,116,32,115,97,118,101,100,46,32,67,104,101,99,107,32,115,111,117,114,99,101,46,0
eolite_L_str_49:
        db 70,111,108,100,101,114,32,114,101,109,111,118,101,100,46,32,67,104,101,99,107,32,100,105,115,107,32,115,112,97,99,101,46,0
eolite_L_str_50:
        db 70,111,108,100,101,114,32,111,114,32,116,114,97,110,115,102,101,114,32,105,115,32,105,110,32,117,115,101,46,0
eolite_L_str_51:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
eolite_L_str_52:
        db 70,111,108,100,101,114,32,111,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
eolite_L_str_53:
        db 79,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,46,0
eolite_L_str_54:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,110,97,109,101,46,0
eolite_L_str_55:
        db 73,110,118,97,108,105,100,32,102,105,108,101,32,112,97,116,104,46,0
eolite_L_str_56:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
eolite_L_str_57:
        db 67,97,110,110,111,116,32,109,111,118,101,32,97,32,114,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
eolite_L_str_58:
        db 67,97,110,110,111,116,32,99,104,101,99,107,32,100,101,115,116,105,110,97,116,105,111,110,46,0
eolite_L_str_59:
        db 68,101,108,101,116,101,32,115,101,108,101,99,116,105,111,110,32,99,104,97,110,103,101,100,46,0
eolite_L_str_60:
        db 67,97,110,110,111,116,32,100,101,108,101,116,101,32,97,32,114,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
eolite_L_str_61:
        db 84,104,101,32,100,101,115,116,105,110,97,116,105,111,110,32,105,115,32,116,104,101,32,115,111,117,114,99,101,46,0
eolite_L_str_62:
        db 67,97,110,110,111,116,32,109,111,118,101,32,97,110,32,105,116,101,109,32,111,110,116,111,32,105,116,115,101,108,102,46,0
eolite_L_str_63:
        db 84,97,114,103,101,116,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
eolite_L_str_64:
        db 78,69,87,95,0
eolite_L_str_65:
        db 67,97,110,110,111,116,32,99,111,112,121,32,97,32,102,111,108,100,101,114,32,105,110,116,111,32,105,116,115,101,108,102,46,0
eolite_L_str_66:
        db 84,104,101,32,100,101,115,116,105,110,97,116,105,111,110,32,105,115,32,97,108,115,111,32,97,32,115,101,108,101,99,116,101,100,32,115,111,117,114,99,101,46,0
eolite_L_str_67:
        db 84,104,101,32,100,101,115,116,105,110,97,116,105,111,110,32,105,115,32,114,101,97,100,45,111,110,108,121,46,0
eolite_L_str_68:
        db 70,111,108,100,101,114,115,32,99,97,110,110,111,116,32,98,101,32,114,101,112,108,97,99,101,100,46,0
eolite_L_str_69:
        db 67,97,110,99,101,108,108,101,100,46,0
eolite_L_str_70:
        db 68,101,115,116,105,110,97,116,105,111,110,32,99,104,97,110,103,101,100,46,32,80,97,115,116,101,32,97,103,97,105,110,46,0
eolite_L_str_71:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,0
eolite_L_str_72:
        db 82,101,112,108,97,99,101,32,116,104,105,115,32,102,105,108,101,63,0
eolite_L_str_73:
        db 91,120,93,32,82,101,109,101,109,98,101,114,32,99,104,111,105,99,101,32,40,83,112,97,99,101,41,0
eolite_L_str_74:
        db 91,32,93,32,82,101,109,101,109,98,101,114,32,99,104,111,105,99,101,32,40,83,112,97,99,101,41,0
eolite_L_str_75:
        db 82,101,112,108,97,99,101,32,40,82,41,0
eolite_L_str_76:
        db 83,107,105,112,32,40,83,41,0
eolite_L_str_77:
        db 67,97,110,99,101,108,32,40,69,115,99,41,0
eolite_L_str_78:
        db 83,111,117,114,99,101,32,112,97,116,104,32,116,111,111,32,108,111,110,103,46,0
eolite_L_str_79:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,82,101,102,114,101,115,104,32,116,104,101,32,100,105,114,101,99,116,111,114,121,46,0
eolite_L_str_80:
        db 82,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
eolite_L_str_81:
        db 67,97,110,110,111,116,32,109,101,114,103,101,32,111,118,101,114,108,97,112,112,105,110,103,32,111,114,32,117,110,114,101,115,111,108,118,101,100,32,100,105,114,101,99,116,111,114,105,101,115,46,0
eolite_L_str_82:
        db 48,58,47,0
eolite_L_str_83:
        db 47,116,109,112,48,47,0
eolite_L_str_84:
        db 47,118,100,48,47,49,47,0
eolite_L_str_85:
        db 67,97,110,110,111,116,32,114,101,97,100,32,115,111,117,114,99,101,32,100,105,114,101,99,116,111,114,121,46,0
eolite_L_str_86:
        db 68,105,114,101,99,116,111,114,121,32,99,104,97,110,103,101,100,32,100,117,114,105,110,103,32,109,101,114,103,101,46,0
eolite_L_str_87:
        db 70,105,108,101,115,32,109,111,118,101,100,46,32,83,111,117,114,99,101,32,100,105,114,101,99,116,111,114,121,32,105,115,32,110,111,116,32,101,109,112,116,121,32,111,114,32,98,117,115,121,46,0
eolite_L_str_88:
        db 68,105,114,101,99,116,111,114,121,32,114,101,97,100,32,102,97,105,108,101,100,46,0
eolite_L_str_89:
        db 73,110,118,97,108,105,100,32,100,105,114,101,99,116,111,114,121,32,101,110,116,114,121,46,0
eolite_L_str_90:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,32,102,111,114,32,102,111,108,100,101,114,32,109,101,114,103,101,46,0
eolite_L_str_91:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,32,100,117,114,105,110,103,32,109,101,114,103,101,46,0
eolite_L_str_92:
        db 68,105,114,101,99,116,111,114,121,32,110,101,115,116,105,110,103,32,108,105,109,105,116,32,114,101,97,99,104,101,100,46,0
eolite_L_str_93:
        db 67,111,117,108,100,32,110,111,116,32,116,114,97,110,115,102,101,114,32,97,32,115,117,98,102,111,108,100,101,114,46,0
eolite_L_str_94:
        db 67,111,117,108,100,32,110,111,116,32,116,114,97,110,115,102,101,114,32,97,32,102,111,108,100,101,114,32,101,110,116,114,121,46,0
eolite_L_str_95:
        db 68,101,115,116,105,110,97,116,105,111,110,32,115,97,118,101,100,46,32,67,104,101,99,107,32,115,111,117,114,99,101,46,0
eolite_L_str_96:
        db 67,111,117,108,100,32,110,111,116,32,114,101,112,108,97,99,101,32,116,104,101,32,100,101,115,116,105,110,97,116,105,111,110,46,0
eolite_L_str_97:
        db 70,105,108,101,32,101,120,99,101,101,100,115,32,70,65,84,51,50,32,115,105,122,101,32,108,105,109,105,116,46,0
eolite_L_str_98:
        db 67,97,110,110,111,116,32,111,112,101,110,32,115,111,117,114,99,101,46,0
eolite_L_str_99:
        db 67,97,110,110,111,116,32,115,116,97,103,101,32,99,111,112,121,46,0
eolite_L_str_100:
        db 83,111,117,114,99,101,32,114,101,97,100,32,102,97,105,108,101,100,46,0
eolite_L_str_101:
        db 67,111,112,121,32,119,114,105,116,101,32,102,97,105,108,101,100,46,0
eolite_L_str_102:
        db 83,111,117,114,99,101,32,108,101,110,103,116,104,32,99,104,97,110,103,101,100,46,0
eolite_L_str_103:
        db 83,111,117,114,99,101,32,105,115,32,105,110,32,117,115,101,46,0
eolite_L_str_104:
        db 67,97,110,110,111,116,32,99,111,109,109,105,116,32,109,111,118,101,46,0
eolite_L_str_105:
        db 67,97,110,110,111,116,32,112,117,98,108,105,115,104,32,99,111,112,121,46,0
eolite_L_str_106:
        db 68,111,110,101,46,0
eolite_L_str_107:
        db 32,111,102,32,0
eolite_L_str_108:
        db 32,99,111,109,112,108,101,116,101,100,46,0
eolite_L_str_109:
        db 77,111,118,101,100,32,0
eolite_L_str_110:
        db 67,111,112,105,101,100,32,0
eolite_L_str_111:
        db 32,105,116,101,109,46,0
eolite_L_str_112:
        db 32,105,116,101,109,115,46,0
eolite_L_str_113:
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
eolite_L_str_114:
        db 47,83,89,83,47,83,69,84,84,73,78,71,83,47,83,89,83,84,69,77,46,73,78,73,0
eolite_L_str_115:
        db 47,83,69,84,84,73,78,71,83,47,83,89,83,84,69,77,46,73,78,73,0
eolite_L_str_116:
        db 115,121,115,116,101,109,0
eolite_L_str_117:
        db 102,111,110,116,32,115,109,111,111,116,104,105,110,103,0
eolite_L_str_118:
        db 111,102,102,0
eolite_L_str_119:
        db 47,115,121,115,0
eolite_L_str_120:
        db 47,83,89,83,47,70,79,78,84,83,47,84,65,72,79,77,65,46,75,70,0
eolite_L_str_121:
        db 69,110,116,101,114,32,97,110,32,97,98,115,111,108,117,116,101,32,102,105,108,101,32,111,114,32,102,111,108,100,101,114,32,112,97,116,104,46,0
eolite_L_str_122:
        db 80,97,116,104,32,110,111,116,32,102,111,117,110,100,46,0
eolite_L_str_123:
        db 67,104,111,111,115,101,32,97,32,102,105,108,101,32,111,114,32,102,111,108,100,101,114,46,0
eolite_L_str_124:
        db 73,116,101,109,32,110,111,116,32,102,111,117,110,100,46,0
eolite_L_str_125:
        db 47,107,111,108,105,98,114,105,111,115,0
        align 4
reltable.paint:
        dd eolite_L_str_149-reltable.paint
        dd eolite_L_str_150-reltable.paint
        dd eolite_L_str_151-reltable.paint
        dd eolite_L_str_152-reltable.paint
eolite_L_str_126:
        db 118,0
eolite_L_str_127:
        db 94,0
eolite_L_str_128:
        db 60,68,73,82,62,0
eolite_L_str_129:
        db 1 dup 0
eolite_L_str_130:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,100,105,114,101,99,116,111,114,121,46,0
eolite_L_str_131:
        db 68,105,114,101,99,116,111,114,121,32,116,114,117,110,99,97,116,101,100,46,0
eolite_L_str_132:
        db 32,102,111,108,100,101,114,115,44,32,0
eolite_L_str_133:
        db 32,102,105,108,101,115,0
eolite_L_str_134:
        db 32,115,101,108,101,99,116,101,100,0
        align 16
toolbar_pal:
        dd 56576
        dd 15597823
        dd 8104382
        dd 8429130
        dd 7236718
        dd 9078921
        dd 5279395
        dd 14807288
        dd 16316671
        dd 6326050
        dd 15658222
        dd 16579839
        dd 13750738
        dd 8412958
        dd 16119284
        dd 9417669
        dd 7968162
        dd 12570532
        dd 9152094
        dd 12358465
        dd 16314046
        dd 16317425
        dd 15066340
        dd 15726048
        dd 11381677
        dd 9804193
        dd 5921370
        dd 16311206
        dd 6262690
        dd 13821933
        dd 14805453
        dd 12638691
        dd 13033449
        dd 13622711
        dd 7837754
        dd 11784155
        dd 16374163
        dd 1863827
        dd 6659507
        dd 11913614
        dd 10142162
        dd 1272974
        dd 4360096
        dd 16307074
        dd 6588446
        dd 10730102
        dd 7114538
        dd 1139588
        dd 16239209
        dd 5930776
        dd 2587550
        dd 14988889
        dd 481144
        dd 5405456
        dd 5667746
        dd 2454935
        dd 8895214
        dd 8039904
        dd 4024464
        dd 6986960
        dd 1203068
        dd 4550144
eolite_L_str_135:
        db 68,101,118,105,99,101,115,0
eolite_L_str_136:
        db 62,0
eolite_L_str_137:
        db 68,105,115,107,32,0
eolite_L_str_138:
        db 82,65,77,32,100,105,115,107,32,0
eolite_L_str_139:
        db 73,109,97,103,101,32,0
eolite_L_str_140:
        db 66,111,111,116,32,0
eolite_L_str_141:
        db 83,121,115,116,101,109,32,0
eolite_L_str_142:
        db 65,99,116,105,111,110,115,0
        align 4
reltable.paint.316:
        dd eolite_L_str_143-reltable.paint.316
        dd eolite_L_str_144-reltable.paint.316
        dd eolite_L_str_145-reltable.paint.316
        align 4
reltable.paint.317:
        dd eolite_L_str_146-reltable.paint.317
        dd eolite_L_str_147-reltable.paint.317
        dd eolite_L_str_148-reltable.paint.317
        align 16
blue_hl_pal:
        dd 92572
        dd 27036
        dd 158364
        dd 158108
        dd 223900
        dd 289692
        dd 289436
        dd 355229
        dd 289693
        dd 421021
        dd 421022
        dd 355485
        dd 486814
        dd 552607
        dd 421278
        dd 552350
        dd 618143
        dd 486558
        dd 683936
        dd 749472
        dd 683679
        dd 749729
        dd 618399
        dd 683935
        dd 815265
        dd 749728
        dd 881057
        dd 815521
        dd 881058
        dd 946594
        dd 552351
        dd 1012386
        dd 946850
        dd 1077922
        dd 1143458
        dd 815264
        dd 1209250
        dd 1274786
        dd 1275042
        dd 1340579
        dd 1340835
        dd 1340578
        dd 1208994
        dd 1406371
        dd 1472164
        dd 1406627
        dd 1406628
        dd 1537956
        dd 1537957
        dd 1603749
        dd 1603493
        dd 1537700
        dd 1471907
        dd 1669286
        dd 1669285
        dd 1734822
        dd 1800358
        dd 1472163
        dd 880801
        dd 1734566
        dd 1669029
        dd 1669030
        dd 1603236
        dd 1603237
        dd 1537701
        dd 1471908
        dd 1537444
        dd 1406115
        dd 1406114
        dd 1340322
        dd 946593
        dd 1537443
        dd 1471651
        dd 1735078
        dd 1800615
        dd 1800614
        dd 1734821
        dd 1866407
        dd 1866151
        dd 1734565
        dd 1931944
        dd 1931943
        dd 1143714
        dd 1997736
        dd 1932200
        dd 1669028
        dd 2063528
        dd 2063272
        dd 1997480
        dd 1866150
        dd 1406372
        dd 2129064
        dd 1997479
        dd 1931687
        dd 1668772
        dd 2194600
        dd 2260136
        dd 2128808
        dd 1668773
        dd 1340323
eolite_L_str_143:
        db 78,101,119,32,102,105,108,101,0
eolite_L_str_144:
        db 78,101,119,32,102,111,108,100,101,114,0
eolite_L_str_145:
        db 83,101,116,116,105,110,103,115,0
eolite_L_str_146:
        db 70,57,0
eolite_L_str_147:
        db 70,55,0
eolite_L_str_148:
        db 70,49,48,0
eolite_L_str_149:
        db 78,97,109,101,0
eolite_L_str_150:
        db 84,121,112,101,0
eolite_L_str_151:
        db 83,105,122,101,0
eolite_L_str_152:
        db 68,97,116,101,0
eolite_L_str_153:
        db 98,75,77,71,84,80,69,0
        align 16
burger:
        dq eolite_L_str_174
        dq eolite_L_str_175
        dq eolite_L_str_176
        dq eolite_L_str_177
        dq eolite_L_str_178
        align 16
files:
        dq eolite_L_str_179
        dq eolite_L_str_180
        dq eolite_L_str_181
        dq eolite_L_str_182
        dq eolite_L_str_183
        dq eolite_L_str_184
        dq eolite_L_str_185
        dq eolite_L_str_186
        dq eolite_L_str_187
        dq eolite_L_str_188
eolite_L_str_154:
        db 69,111,108,105,116,101,32,70,105,108,101,32,77,97,110,97,103,101,114,32,53,46,51,52,0
eolite_L_str_155:
        db 75,111,108,105,98,114,105,79,83,54,52,32,32,32,32,83,105,110,103,108,101,32,112,97,110,101,108,0
eolite_L_str_156:
        db 79,112,101,110,32,112,97,116,104,0
eolite_L_str_157:
        db 69,110,116,101,114,32,111,112,101,110,115,32,97,32,102,111,108,100,101,114,32,111,114,32,115,101,108,101,99,116,115,32,97,32,102,105,108,101,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
eolite_L_str_158:
        db 69,111,108,105,116,101,32,32,32,83,101,116,116,105,110,103,115,0
        align 4
reltable.paint.318:
        dd eolite_L_str_166-reltable.paint.318
        dd eolite_L_str_167-reltable.paint.318
        dd eolite_L_str_168-reltable.paint.318
        dd eolite_L_str_169-reltable.paint.318
        dd eolite_L_str_170-reltable.paint.318
        dd eolite_L_str_171-reltable.paint.318
        dd eolite_L_str_164-reltable.paint.318
        dd eolite_L_str_172-reltable.paint.318
        dd eolite_L_str_173-reltable.paint.318
eolite_L_str_159:
        db 91,120,93,0
eolite_L_str_160:
        db 91,32,93,0
eolite_L_str_161:
        db 60,32,32,32,32,32,32,32,62,0
eolite_L_str_162:
        db 83,97,118,101,32,32,40,69,110,116,101,114,41,0
eolite_L_str_163:
        db 67,97,110,99,101,108,32,32,40,69,115,99,41,0
eolite_L_str_164:
        db 68,101,102,97,117,108,116,32,112,97,116,104,0
eolite_L_str_165:
        db 83,112,97,99,101,32,47,32,76,101,102,116,32,47,32,82,105,103,104,116,0
eolite_L_str_166:
        db 76,97,114,103,101,32,105,99,111,110,115,0
eolite_L_str_167:
        db 72,105,103,104,108,105,103,104,116,32,101,118,101,110,32,108,105,110,101,115,0
eolite_L_str_168:
        db 66,111,108,100,32,102,105,108,101,32,110,97,109,101,115,0
eolite_L_str_169:
        db 83,104,111,119,32,100,101,118,105,99,101,32,99,108,97,115,115,0
eolite_L_str_170:
        db 70,111,110,116,32,115,105,122,101,0
eolite_L_str_171:
        db 76,105,110,101,32,104,101,105,103,104,116,0
eolite_L_str_172:
        db 85,115,101,32,99,117,114,114,101,110,116,32,100,105,114,101,99,116,111,114,121,0
eolite_L_str_173:
        db 69,100,105,116,32,102,105,108,101,32,97,115,115,111,99,105,97,116,105,111,110,115,0
eolite_L_str_174:
        db 78,101,119,32,119,105,110,100,111,119,32,32,32,32,32,32,32,67,116,114,108,43,78,0
eolite_L_str_175:
        db 79,112,101,110,32,99,111,110,115,111,108,101,32,104,101,114,101,32,67,116,114,108,43,71,0
eolite_L_str_176:
        db 83,101,97,114,99,104,32,32,32,32,32,32,32,32,32,32,32,67,116,114,108,43,70,0
eolite_L_str_177:
        db 83,101,116,116,105,110,103,115,32,32,32,32,32,32,32,32,32,32,32,32,70,49,48,0
eolite_L_str_178:
        db 65,98,111,117,116,0
eolite_L_str_179:
        db 79,112,101,110,32,32,32,32,32,32,32,32,32,32,32,32,32,32,69,110,116,101,114,0
eolite_L_str_180:
        db 79,112,101,110,32,119,105,116,104,46,46,46,32,32,32,67,116,114,108,43,69,110,116,0
eolite_L_str_181:
        db 67,111,112,121,32,112,97,116,104,32,32,32,32,32,32,32,32,67,116,114,108,43,80,0
eolite_L_str_182:
        db 67,111,112,121,32,32,32,32,32,32,32,32,32,32,32,32,32,67,116,114,108,43,67,0
eolite_L_str_183:
        db 67,117,116,32,32,32,32,32,32,32,32,32,32,32,32,32,32,67,116,114,108,43,88,0
eolite_L_str_184:
        db 80,97,115,116,101,32,32,32,32,32,32,32,32,32,32,32,32,67,116,114,108,43,86,0
eolite_L_str_185:
        db 82,101,110,97,109,101,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,70,50,0
eolite_L_str_186:
        db 68,101,108,101,116,101,32,32,32,32,32,32,32,32,32,32,32,32,32,32,68,101,108,0
eolite_L_str_187:
        db 80,114,111,112,101,114,116,105,101,115,32,32,32,32,32,32,32,32,32,32,32,70,49,0
eolite_L_str_188:
        db 69,88,73,70,32,109,101,116,97,100,97,116,97,32,32,32,32,32,65,108,116,43,73,0
eolite_L_str_189:
        db 87,97,105,116,105,110,103,32,102,111,114,32,97,110,111,116,104,101,114,32,100,105,115,107,32,111,112,101,114,97,116,105,111,110,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
eolite_L_str_190:
        db 32,98,121,116,101,115,32,99,104,101,99,107,101,100,46,32,69,115,99,32,99,97,110,99,101,108,115,32,100,101,108,101,116,105,111,110,46,0
eolite_L_str_191:
        db 32,98,121,116,101,115,32,115,116,97,103,101,100,46,32,69,115,99,32,99,97,110,99,101,108,115,32,116,104,105,115,32,102,111,108,100,101,114,46,0
eolite_L_str_192:
        db 32,98,121,116,101,115,46,32,69,115,99,32,99,97,110,99,101,108,115,32,116,104,105,115,32,109,111,118,101,46,0
eolite_L_str_193:
        db 32,98,121,116,101,115,46,32,69,115,99,32,100,105,115,99,97,114,100,115,32,116,104,105,115,32,99,111,112,121,46,0
eolite_L_str_194:
        db 69,115,99,32,115,116,111,112,115,32,97,102,116,101,114,32,116,104,101,32,99,117,114,114,101,110,116,32,105,116,101,109,46,0
eolite_L_str_195:
        db 68,101,115,116,105,110,97,116,105,111,110,0
eolite_L_str_196:
        db 69,110,116,101,114,32,99,111,110,102,105,114,109,115,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
        align 4
reltable.paint.319:
        dd eolite_L_str_204-reltable.paint.319
        dd eolite_L_str_205-reltable.paint.319
        dd eolite_L_str_206-reltable.paint.319
        dd eolite_L_str_207-reltable.paint.319
        dd eolite_L_str_208-reltable.paint.319
        dd eolite_L_str_209-reltable.paint.319
        dd eolite_L_str_210-reltable.paint.319
        dd eolite_L_str_211-reltable.paint.319
eolite_L_str_197:
        db 82,105,103,104,116,32,118,111,108,117,109,101,0
eolite_L_str_198:
        db 76,101,102,116,32,118,111,108,117,109,101,0
eolite_L_str_199:
        db 79,112,116,105,99,97,108,32,100,114,105,118,101,32,48,0
eolite_L_str_200:
        db 73,110,115,32,108,111,97,100,115,32,116,104,101,32,116,114,97,121,46,32,68,101,108,32,101,106,101,99,116,115,46,0
eolite_L_str_201:
        db 67,111,112,121,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,63,0
eolite_L_str_202:
        db 77,111,118,101,32,116,111,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,63,0
eolite_L_str_203:
        db 68,101,108,101,116,101,32,116,104,101,32,115,101,108,101,99,116,101,100,32,101,110,116,114,105,101,115,63,0
eolite_L_str_204:
        db 84,97,98,32,115,101,108,101,99,116,115,32,116,104,101,32,111,116,104,101,114,32,112,97,110,101,46,32,69,110,116,101,114,32,111,112,101,110,115,32,116,104,101,32,99,117,114,114,101,110,116,32,105,116,101,109,46,0
eolite_L_str_205:
        db 65,108,116,43,70,49,32,97,110,100,32,65,108,116,43,70,50,32,115,101,108,101,99,116,32,116,104,101,32,108,101,102,116,32,97,110,100,32,114,105,103,104,116,32,118,111,108,117,109,101,46,0
eolite_L_str_206:
        db 67,116,114,108,43,70,51,32,116,104,114,111,117,103,104,32,67,116,114,108,43,70,54,32,115,111,114,116,32,98,121,32,110,97,109,101,44,32,116,121,112,101,44,32,115,105,122,101,32,97,110,100,32,100,97,116,101,46,0
eolite_L_str_207:
        db 73,110,115,101,114,116,32,109,97,114,107,115,32,111,110,101,32,105,116,101,109,46,32,67,116,114,108,43,65,32,109,97,114,107,115,32,97,108,108,46,32,67,116,114,108,43,75,80,45,32,99,108,101,97,114,115,32,109,97,114,107,115,46,0
eolite_L_str_208:
        db 70,53,32,99,111,112,105,101,115,44,32,70,54,32,109,111,118,101,115,46,32,85,115,101,32,102,111,108,100,101,114,47,110,97,109,101,32,111,114,32,102,111,108,100,101,114,47,32,116,111,32,107,101,101,112,32,116,104,101,32,110,97,109,101,46,0
eolite_L_str_209:
        db 83,104,105,102,116,43,70,54,32,114,101,110,97,109,101,115,46,32,70,55,32,99,114,101,97,116,101,115,32,97,32,102,111,108,100,101,114,46,32,70,57,32,99,114,101,97,116,101,115,32,97,32,102,105,108,101,46,0
eolite_L_str_210:
        db 65,108,116,43,69,110,116,101,114,32,115,104,111,119,115,32,116,111,116,97,108,115,46,32,83,104,105,102,116,43,87,32,116,105,108,101,115,44,32,67,116,114,108,43,87,32,115,116,114,101,116,99,104,101,115,32,119,97,108,108,112,97,112,101,114,46,0
eolite_L_str_211:
        db 67,116,114,108,43,67,32,67,111,112,121,32,32,32,67,116,114,108,43,88,32,67,117,116,32,32,32,67,116,114,108,43,86,32,80,97,115,116,101,32,104,101,114,101,32,32,32,69,115,99,32,66,97,99,107,0
eolite_L_str_212:
        db 70,105,108,101,32,105,110,102,111,114,109,97,116,105,111,110,0
eolite_L_str_213:
        db 70,105,108,101,115,0
eolite_L_str_214:
        db 70,111,108,100,101,114,115,0
eolite_L_str_215:
        db 66,121,116,101,115,0
        align 4
reltable.paint.320:
        dd eolite_L_str_216-reltable.paint.320
        dd eolite_L_str_217-reltable.paint.320
        dd eolite_L_str_218-reltable.paint.320
        dd eolite_L_str_219-reltable.paint.320
eolite_L_str_216:
        db 82,101,97,100,32,111,110,108,121,32,32,40,82,41,0
eolite_L_str_217:
        db 72,105,100,100,101,110,32,32,32,32,32,40,72,41,0
eolite_L_str_218:
        db 83,121,115,116,101,109,32,32,32,32,32,40,83,41,0
eolite_L_str_219:
        db 73,110,99,108,117,100,101,32,99,111,110,116,101,110,116,115,32,40,73,41,0
eolite_L_str_220:
        db 67,111,112,121,32,102,111,108,100,101,114,32,112,97,116,104,32,40,67,41,0
eolite_L_str_221:
        db 67,111,112,121,32,112,97,116,104,32,40,67,41,0
eolite_L_str_222:
        db 91,45,93,0
eolite_L_str_223:
        db 65,112,112,108,121,105,110,103,32,97,116,116,114,105,98,117,116,101,115,46,46,46,0
eolite_L_str_224:
        db 67,111,117,110,116,105,110,103,46,46,46,0
eolite_L_str_225:
        db 73,110,99,111,109,112,108,101,116,101,32,99,111,117,110,116,46,0
eolite_L_str_226:
        db 65,112,112,108,121,32,40,69,110,116,101,114,41,0
eolite_L_str_227:
        db 79,75,32,40,69,110,116,101,114,41,0
eolite_L_str_228:
        db 83,116,111,112,32,40,69,115,99,41,0
        align 4
reltable.paint.321:
        dd eolite_L_str_229-reltable.paint.321
        dd eolite_L_str_230-reltable.paint.321
        dd eolite_L_str_231-reltable.paint.321
eolite_L_str_229:
        db 67,114,101,97,116,101,100,0
eolite_L_str_230:
        db 65,99,99,101,115,115,101,100,0
eolite_L_str_231:
        db 77,111,100,105,102,105,101,100,0
eolite_L_str_232:
        db 67,111,112,121,32,110,97,109,101,32,40,78,41,0
property_timestamp.days:
        db 31,28,31,30,31,30,31,31,30,31,30,31
eolite_L_str_233:
        db 78,47,65,0
eolite_L_str_236:
        db 67,111,112,121,32,117,110,100,101,114,32,97,32,110,101,119,32,110,97,109,101,32,105,110,32,116,104,105,115,32,102,111,108,100,101,114,0
eolite_L_str_237:
        db 82,101,110,97,109,101,32,115,101,108,101,99,116,101,100,32,105,116,101,109,0
eolite_L_str_238:
        db 67,114,101,97,116,101,32,102,105,108,101,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
eolite_L_str_239:
        db 67,114,101,97,116,101,32,102,111,108,100,101,114,32,105,110,32,116,104,101,32,97,99,116,105,118,101,32,112,97,110,101,0
eolite_L_str_240:
        db 82,101,108,97,116,105,118,101,32,116,111,0
eolite_L_str_242:
        db 85,115,101,32,102,111,108,100,101,114,47,110,97,109,101,32,111,114,32,101,110,100,32,119,105,116,104,32,47,32,116,111,32,107,101,101,112,32,116,104,101,32,111,114,105,103,105,110,97,108,32,110,97,109,101,46,0
eolite_L_str_243:
        db 67,116,114,108,43,67,47,88,32,99,111,112,105,101,115,32,111,114,32,99,117,116,115,32,116,104,101,32,110,97,109,101,46,32,67,116,114,108,43,86,32,112,97,115,116,101,115,32,116,101,120,116,46,0
eolite_L_str_244:
        db 79,75,0
eolite_L_str_245:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,79,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
eolite_L_str_246:
        db 83,116,111,112,112,101,100,46,32,67,111,109,112,108,101,116,101,100,32,99,104,97,110,103,101,115,32,107,101,112,116,46,0
eolite_L_str_247:
        db 67,111,112,121,32,102,97,105,108,101,100,0
eolite_L_str_248:
        db 67,111,112,105,101,100,0
eolite_L_str_249:
        db 67,104,111,111,115,101,32,97,110,32,101,120,105,115,116,105,110,103,32,102,111,108,100,101,114,46,0
eolite_L_str_250:
        db 83,101,116,116,105,110,103,115,32,97,112,112,108,105,101,100,32,102,111,114,32,116,104,105,115,32,115,101,115,115,105,111,110,32,111,110,108,121,46,0
eolite_L_str_251:
        db 47,83,89,83,47,83,69,84,84,73,78,71,83,47,65,83,83,79,67,46,73,78,73,0
eolite_L_str_252:
        db 47,83,69,84,84,73,78,71,83,47,65,83,83,79,67,46,73,78,73,0
eolite_L_str_253:
        db 47,80,82,79,71,82,65,77,83,47,67,69,68,73,84,46,66,73,78,0
eolite_L_str_254:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,97,112,112,108,105,99,97,116,105,111,110,46,0
eolite_L_str_255:
        db 67,111,117,108,100,32,110,111,116,32,99,111,112,121,32,116,104,101,32,116,101,120,116,46,0
eolite_L_str_256:
        db 67,97,110,110,111,116,32,112,97,115,116,101,32,116,104,105,115,32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,97,115,32,116,101,120,116,46,0
eolite_L_str_257:
        db 84,101,120,116,32,116,111,111,32,108,111,110,103,46,0
eolite_L_str_258:
        db 69,110,116,101,114,32,97,32,115,105,110,103,108,101,32,110,97,109,101,32,119,105,116,104,111,117,116,32,115,101,112,97,114,97,116,111,114,115,46,0
eolite_L_str_259:
        db 79,110,108,121,32,115,105,110,103,108,101,45,108,105,110,101,32,116,101,120,116,32,105,115,32,97,108,108,111,119,101,100,46,0
        align 4
menu_command.keys:
        dd 49
        dd 34
        dd 33
        align 16
menu_command.keys.260:
        dd 28
        dd 28
        dd 25
        dd 46
        dd 45
        dd 47
        dd 60
        dd 339
        dd 59
eolite_L_str_261:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,46,0
eolite_L_str_262:
        db 67,97,110,110,111,116,32,99,111,112,121,32,112,97,116,104,46,0
eolite_L_str_263:
        db 80,97,116,104,32,99,111,112,105,101,100,46,0
eolite_L_str_264:
        db 47,80,82,79,71,82,65,77,83,47,72,69,69,68,46,66,73,78,0
eolite_L_str_265:
        db 47,80,82,79,71,82,65,77,83,47,69,88,73,70,46,66,73,78,0
eolite_L_str_266:
        db 106,112,103,0
eolite_L_str_267:
        db 106,112,101,103,0
eolite_L_str_268:
        db 106,112,101,0
eolite_L_str_269:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,115,101,108,101,99,116,101,100,32,102,105,108,101,46,0
key_kfm2.prefix:
        db 45,45,114,111,111,116,32,0
eolite_L_str_270:
        db 73,110,118,97,108,105,100,32,115,101,97,114,99,104,32,112,97,116,104,46,0
eolite_L_str_271:
        db 47,80,82,79,71,82,65,77,83,47,83,69,65,82,67,72,46,66,73,78,0
eolite_L_str_272:
        db 47,80,82,79,71,82,65,77,83,47,69,79,76,73,84,69,46,66,73,78,0
eolite_L_str_273:
        db 80,97,116,104,32,99,97,110,110,111,116,32,98,101,32,112,97,115,115,101,100,32,116,111,32,116,104,101,32,115,104,101,108,108,46,0
eolite_L_str_274:
        db 99,100,32,34,0
eolite_L_str_275:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
eolite_L_str_276:
        db 73,110,118,97,108,105,100,32,110,97,109,101,46,0
eolite_L_str_277:
        db 70,105,108,101,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
eolite_L_str_278:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,105,108,101,46,0
eolite_L_str_279:
        db 70,105,108,101,32,99,114,101,97,116,101,100,46,0
eolite_L_str_280:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,102,111,108,100,101,114,46,0
eolite_L_str_281:
        db 70,111,108,100,101,114,32,99,114,101,97,116,101,100,46,0
eolite_L_str_282:
        db 78,111,32,114,101,97,100,97,98,108,101,32,100,105,115,99,32,105,110,32,116,104,105,115,32,100,114,105,118,101,46,0
eolite_L_str_283:
        db 84,114,97,121,32,99,108,111,115,101,100,46,0
eolite_L_str_284:
        db 68,105,115,99,32,101,106,101,99,116,101,100,46,0
eolite_L_str_285:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,114,97,116,101,32,116,104,101,32,111,112,116,105,99,97,108,32,116,114,97,121,46,0
eolite_L_str_286:
        db 67,111,117,108,100,32,110,111,116,32,114,101,110,97,109,101,32,116,104,101,32,105,116,101,109,46,0
eolite_L_str_287:
        db 82,101,110,97,109,101,100,46,0
eolite_L_str_288:
        db 65,110,111,116,104,101,114,32,102,105,108,101,32,111,112,101,114,97,116,105,111,110,32,105,115,32,114,117,110,110,105,110,103,46,0
eolite_L_str_289:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,0
eolite_L_str_290:
        db 83,101,108,101,99,116,32,97,32,102,105,108,101,32,111,114,32,102,111,108,100,101,114,46,0
eolite_L_str_291:
        db 73,110,118,97,108,105,100,32,111,114,32,111,118,101,114,108,111,110,103,32,100,101,115,116,105,110,97,116,105,111,110,32,110,97,109,101,46,0
eolite_L_str_292:
        db 67,97,110,110,111,116,32,112,117,98,108,105,115,104,32,115,101,108,101,99,116,105,111,110,46,0
eolite_L_str_293:
        db 45,100,64,0
eolite_L_str_294:
        db 45,118,49,64,0
eolite_L_str_295:
        db 45,118,48,64,0
eolite_L_str_296:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,32,102,111,114,32,98,97,99,107,103,114,111,117,110,100,32,111,112,101,114,97,116,105,111,110,46,0
eolite_L_str_297:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,102,105,108,101,32,111,112,101,114,97,116,105,111,110,46,0
eolite_L_str_298:
        db 66,97,99,107,103,114,111,117,110,100,32,102,105,108,101,32,111,112,101,114,97,116,105,111,110,32,115,116,97,114,116,101,100,46,0
eolite_L_str_299:
        db 67,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,99,108,105,112,98,111,97,114,100,32,108,105,115,116,46,0
eolite_L_str_300:
        db 73,110,118,97,108,105,100,32,115,111,117,114,99,101,32,112,97,116,104,46,0
eolite_L_str_301:
        db 70,105,108,101,32,108,105,115,116,32,116,111,111,32,108,97,114,103,101,46,32,83,101,108,101,99,116,32,102,101,119,101,114,32,101,110,116,114,105,101,115,46,0
eolite_L_str_302:
        db 83,101,108,101,99,116,32,102,105,108,101,115,32,111,114,32,102,111,108,100,101,114,115,32,102,105,114,115,116,46,0
eolite_L_str_303:
        db 67,97,110,110,111,116,32,112,117,116,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
eolite_L_str_304:
        db 67,117,116,32,115,101,108,101,99,116,101,100,32,105,116,101,109,115,46,32,67,116,114,108,43,86,32,116,111,32,109,111,118,101,46,0
eolite_L_str_305:
        db 67,111,112,105,101,100,32,102,105,108,101,32,108,105,115,116,46,32,67,116,114,108,43,86,32,116,111,32,112,97,115,116,101,46,0
eolite_L_str_306:
        db 70,105,108,101,32,112,97,116,104,32,105,115,32,116,111,111,32,108,111,110,103,46,0
eolite_L_str_307:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
eolite_L_str_308:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,115,101,108,101,99,116,101,100,32,102,105,108,101,46,0
eolite_L_str_309:
        db 47,80,82,79,71,82,65,77,83,47,75,70,77,50,46,66,73,78,0
eolite_L_str_310:
        db 47,80,82,79,71,82,65,77,83,47,70,73,76,69,83,46,66,73,78,0
eolite_L_str_311:
        db 47,80,82,79,71,82,65,77,83,47,75,73,86,46,66,73,78,0
eolite_L_str_312:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,105,109,97,103,101,32,102,111,114,32,119,97,108,108,112,97,112,101,114,46,0
eolite_L_str_313:
        db 70,111,108,100,101,114,32,110,111,32,108,111,110,103,101,114,32,97,118,97,105,108,97,98,108,101,46,0
        align 16
toolbar_x:
        dd 9
        dd 46
        dd 85
        dd 134
        dd 167
        dd 203
        align 4
actions:
        dd 9
        dd 7
        dd 10
eolite_L_str_314:
        db 83,111,109,101,32,97,116,116,114,105,98,117,116,101,115,32,99,111,117,108,100,32,110,111,116,32,98,101,32,99,104,97,110,103,101,100,46,0
eolite_L_str_315:
        db 65,116,116,114,105,98,117,116,101,115,32,117,112,100,97,116,101,100,46,0
virtual at kfm_bss
        align 8
panes:
        rb 8
        align 4
win_w:
        rb 4
        align 4
win_h:
        rb 4
        align 4
scroll_pane:
        rb 1
        align 8
media_generation:
        rb 8
        align 8
volume_mask:
        rb 8
        align 8
frame:
        dq 0
        align 4
win_x:
        rb 4
        align 4
win_y:
        rb 4
        align 4
client_width:
        rb 4
        align 4
client_height:
        rb 4
        align 16
config:
        rb 65536
        align 4
settings:
        rb 4
        align 4
font_size:
        rb 4
        align 4
line_height:
        rb 4
        align 16
default_path:
        rb 4096
        align 4
dialog:
        rb 4
        align 8
batch:
        rb 4192
        align 4
deleting:
        rb 4
        align 8
worker_name:
        rb 8
        align 8
ft_seen:
        rb 8
        align 4
private_op:
        rb 4
        align 4
conflict_cancelled:
        rb 1
        align 4
remembered:
        rb 4
        align 4
skipped:
        rb 4
        align 4
resolution:
        rb 4
        align 8
transfer:
        rb 8
        align 8
worker_path:
        rb 8
        align 8
delete_anchor:
        rb 8
        align 4
ft_used:
        rb 4
        align 16
ft_message:
        rb 96
        align 16
source_path:
        rb 4096
        align 16
ft_source:
        rb 4096
        align 16
dest_path:
        rb 4096
        align 16
ft_target:
        rb 4096
        align 8
info:
        rb 32792
        align 4
active:
        rb 4
        align 16
target_directory:
        rb 4096
        align 4
merged_items:
        rb 4
        align 16
separate_folders.src:
        rb 4096
        align 16
separate_folders.dst:
        rb 4096
        align 16
directory_key.partial:
        rb 4096
        align 16
read_buffer:
        rb 16384
        align 16
merge_stack:
        rb 16384
        align 16
batch_message:
        rb 128
        align 8
status:
        rb 8
        align 4
name_blocks:
        rb 4
        align 16
name_owner:
        rb 8192
        align 8
name_base:
        rb 8
        align 8
client_prefix:
        rb 8
        align 4
smoothing:
        rb 4
        align 4
large_icons:
        rb 4
        align 4
row_height:
        rb 4
        align 4
glyph_height:
        rb 4
        align 4
kf_size:
        rb 4
        align 16
kf:
        rb 262144
        align 16
rows_kf:
        rb 65536
        align 16
edges_kf:
        rb 65536
        align 16
advances:
        rb 256
        align 4
device_count:
        rb 4
        align 16
devices_path:
        rb 1344
        align 16
open_argument.path:
        rb 4096
        align 4
device_first:
        rb 4
        align 16
totals:
        rb 32
        align 16
info_path:
        rb 4096
        align 4
attrs.0:
        rb 4
        align 4
attrs.1:
        rb 4
        align 4
attrs.2:
        rb 4
        align 4
attrs.3:
        rb 4
        align 4
attrs.4:
        rb 4
        align 4
attrs.5:
        rb 4
        align 4
attrs.6:
        rb 1
        align 16
property_record:
        rb 16
        align 4
middle_down:
        rb 4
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
colors.0:
        rb 4
        align 4
colors.1:
        rb 4
        align 4
colors.2:
        rb 4
        align 4
colors.3:
        rb 4
        align 4
colors.4:
        rb 4
        align 4
colors.5:
        rb 4
        align 4
colors.6:
        rb 4
        align 4
colors.7:
        rb 4
        align 4
colors.8:
        rb 4
        align 4
colors.9:
        rb 4
        align 4
colors.10:
        rb 4
        align 4
colors.11:
        rb 4
        align 4
colors.12:
        rb 4
        align 4
colors.13:
        rb 1
        align 8
history_generation:
        rb 8
        align 4
visit_count:
        rb 4
        align 4
slot:
        rb 4
        align 4
visit_base:
        rb 4
        align 16
visits:
        rb 244032
        align 4
device_rows:
        rb 4
        align 4
actions_y:
        rb 4
        align 4
paste_only:
        rb 4
        align 4
menu_rows:
        rb 4
        align 4
menu_top:
        rb 4
        align 4
menu_left:
        rb 4
        align 4
menu_row:
        rb 4
        align 16
prompt:
        rb 4096
        align 4
view_start:
        rb 4
        align 8
edit_error:
        rb 8
        align 4
choice:
        rb 4
        align 4
pending:
        rb 4
        align 4
new_font:
        rb 4
        align 4
new_height:
        rb 4
        align 4
caret:
        rb 4
        align 4
anchor:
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
        align 8
property_copy_notice:
        rb 8
        align 16
scans:
        rb 4112
        align 8
worker_pid:
        rb 8
        align 16
reload_at.saved:
        rb 4096
        align 4
single_component:
        rb 4
        align 16
name_shortcut.edit_scratch:
        rb 8192
        align 16
set_wallpaper.argument:
        rb 4096
        align 4
middle_gesture.middle_x:
        rb 4
        align 4
middle_gesture.middle_y:
        rb 4
        align 4
clicked_pane:
        rb 4
        align 4
clicked_row:
        rb 4
        align 8
idle_refresh.last:
        rb 8
assert $ <= 0x1007ef000
end virtual
